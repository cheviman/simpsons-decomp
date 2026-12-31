# Name:        check_same_c.py
# Description: runs each function that two versions of the game's C write in two ways, and compares what it does
# Version:     0.1.0
# Created:     29-12-2026
# Modified:    30-12-2026
# Author:      Sebastian Toyos
"""python tools/check_same_c.py BEFORE AFTER [--runs N] [--parts N] [--big-endian] [--below VARIABLE=N...]
[--only NAME...] [--inside NAME...] [--gone NAME...] [--joined FUNCTION:PARAMETER=HIGH,LOW...]
[--put FUNCTION:VARIABLE_OR_PARAMETER=N...]

BEFORE and AFTER are two folders of the generated C (src/), each with its own headers: a change of the generator, or of
the names and types it is given, that only says the same in another way. Every function whose C differs runs in both versions (tools/c_model.py: the C itself, in
Python) from the same random memory, screen and arguments; what it calls answers at random, the same in both. It has to
call the same functions with the same arguments, in the same order, after leaving the same bytes, and end with the same
memory and result. A loop that does not end stops after the same number of rounds: a run both leave there is compared by
its calls, and counted apart. The memory by its places (game/memory.h) and the screen are the runtime's own (game/support.h),
whatever the function reaches them by (put_byte, put_tile, fill_bytes, a structure's field): what they are left with has to be
the same too.

The game's data are the real ones: the tables each version declares, as the runtime's loader makes them of the assets
(loaded_assets.py's Made). A pointer to a kind of record of them (const struct camera_entry *) that a function is given, gets
of what it calls or finds in a field of the state is one the game has: to something its tables lead to as that kind. The two
versions' are the same if they lead to the same byte of the assets.

A place one version is given as an address and the other as a pointer to a structure is the same place, and is compared by
its address. A number one has with a sign and the other
without is compared by its bits. What is a bool in one version and a number in the other is given as 0 or 1 to both, by an argument,
an answer or a variable. A parameter only one version has is not compared.

A call that only one version has inside a function is no call to compare: the function that has it runs for real there, with
what that one calls that the other version's does not (a stretch several functions had, now a function of its own; a function
that now calls another whose body it had). A function only AFTER has is checked so, by the ones that call it.

--inside names functions whose calls are not compared as calls: they run for real in both versions wherever they are called,
and what they do is compared (a function that takes over something its callers did). --gone names the functions only BEFORE
has: what they did is checked by those that called them, for which they run for real. --joined says of a 16-bit parameter
BEFORE has that AFTER has it as two of eight bits: they are given its two bytes, and a call's are compared with them.
--put says what a variable of the work RAM (a byte) holds when a function starts, which its callers saw to and now it does
itself: a number, or the name of the parameter AFTER has for it. Or it says what a parameter only BEFORE has is always
given: it holds it, and every call of the function is compared with it.

A run in which the first version comes to a place it says is never reached (unreachable(): a number a switch has no case
for) is compared up to there.

What a variable handed over to be written held before is compared too, unless the routine that gets it never reads it: the
routine itself says so, run twice from the same place with two values there, which has to leave the same.

The random bytes are the game's kind more often than not (small numbers, FF, FE), so that the states' cases run. How
much of the changed functions' code ran is said at the end: it is a check of what ran, no proof. The parts run at the
same time, each its share of the functions.
"""
import argparse
import functools
import os
import re
import subprocess
import sys
import time
import zlib
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

import c_model
import loaded_assets

ROOT = Path(__file__).resolve().parent.parent
FUNCTION = re.compile(r"^(?!typedef|extern|#)[A-Za-z][\w \t*()]*?\b(\w+)\)?\((?:[^;{}()]|\([^()]*\))*\)\n\{\n.*?^\}\n",
                      re.S | re.M)
ROUNDS = 3000               # a run's loops, all together
PAGE = 0x10000
VARIABLES, VARIABLES_END = 0x4000, 0x6000    # game/memory.h: the variables the runs' records are among
NUMBERS = {"uint8_t": ("u8", "list_bytes"), "int8_t": ("u8", "list_bytes"), "uint16_t": ("u16", "list_words"),
           "int16_t": ("u16", "list_words")}     # (the kinds of record table.c has of the C's numbers, and of lists of them)


UNREACHED = "a place the program says it does not reach"      # (what c_model.py stops an unreachable() with)
OUTSIDE = "a place outside the memory"


class Astray(Exception):
    """A random address no pointer of the game has: a structure across the end of the memory. The run is left out"""


class Ended(Exception):
    """The run's rounds are over"""


class Model(c_model.Module):
    """A module whose loops count their rounds"""

    def resolve(self, text):
        return super().resolve(re.sub(r"^(\t*)while (.*):$", r"\1while tick() and (\2):", text, flags=re.M))


def functions_of(folder):
    """{name: its C, from its head to its closing brace} of a folder of the game's C"""
    found = {}
    for path in sorted(folder.rglob("*.c")):
        if "sound" in path.parts or path.name in ("ram_places.c", "state_places.c", "table.c"):
            continue
        for match in FUNCTION.finditer(path.read_text(encoding="ascii")):
            # (one the board puts its own in place of keeps its C under another name: game/support.h)
            board = "BOARD_ORIGINAL(" in match.group(0).split("\n", 1)[0]
            found["original_" * board + match.group(1)] = match.group(0)
    return found


def data_kind(given):
    """(1 if a parameter or a result, as the C declares it, points at the program's data, 2 at a variable that does, the kind of record
    there)"""
    found = re.match(r"\s*const (struct )?(\w+) (\*+|\*const \*)(\w+)", given)
    if not found:
        return 0, None
    struct, word, stars, name = found.groups()
    kind, listed = (word, f"list_{word}") if struct else NUMBERS.get(word, (word, word))
    if stars == "*":
        return 1, kind
    return (2, kind) if name.startswith("p_") else (1, listed)


def heads_of(folder):
    """{name: its parameters, each (its name, data_kind's two), and its result's} of a folder's prototypes, and of the functions
    only a file has"""
    found = {}
    for head, name, given in re.findall(r"^((?!typedef|#|static)\w[\w \t*]*?\b(\w+))\(([^()]*)\);", "\n".join([
            (folder / "game.h").read_text(encoding="ascii"), *(line.removeprefix("static ") for line in statics(folder).values())]), re.M):
        found[name] = [(re.search(r"(\w+)\W*$", each)[1], *data_kind(each)) for each in given.split(",") if each.strip() != "void"], \
            data_kind(head)
    return found


@functools.lru_cache(None)
def links_of(folder):
    """{a function that gives what a field of the state leads to in the data: the kind of record}, which ram.h has inline"""
    return {name: NUMBERS.get(word, (word,))[0] for word, name in re.findall(
        r"^static inline const (?:struct )?(\w+) \*(\w+)\([^()]*\)\n\{\n\treturn [^\n]*\bkept_link\(",
        (folder / "ram.h").read_text(encoding="ascii"), re.M)}


@functools.lru_cache(None)
def made_of(folder, big_endian):
    return loaded_assets.Made(folder, big_endian)


def in_common(own, other):
    """The parameters of a function in two versions: [(its index in one, in the other)], None where it has it not, in an
    order that is the same from both sides"""
    if len(own) == len(other):
        return [(index, index) for index in range(len(own))]
    names, others = [name for name, *_ in own], [name for name, *_ in other]
    both = [(names.index(name), others.index(name)) for name in names if name in others]
    left = [index for index in range(len(own)) if index not in [one for one, _ in both]]
    over = [index for index in range(len(other)) if index not in [two for _, two in both]]
    # (renamed ones: the ones left in each, in their order, of the same kind)
    for index in list(left):
        same = next((two for two in over if own[index][1] or other[two][1]), None)
        if same is not None:
            both.append((index, same))
            left.remove(index)
            over.remove(same)
    return sorted(both, key=lambda pair: min(names[pair[0]], others[pair[1]])) + [(index, None) for index in left] \
        + [(None, index) for index in over]


def joined_apart(name, own, other, joined):
    """[(a parameter's index, (its high byte's, its low one's) in the other version)] of those of --joined, or the other way
    round, and the indexes of both that are in them"""
    names, others = [each[0] for each in own], [each[0] for each in other]
    found = []
    for whole, *halves in joined.get(name, ()):
        if whole in names and set(halves) <= set(others):
            found.append((names.index(whole), tuple(map(others.index, halves))))
        elif whole in others and set(halves) <= set(names):
            found.append((tuple(map(names.index, halves)), others.index(whole)))
    return found


def to_structure(type_):
    """The structure a pointer, or a pointer to one, leads to; None for a number"""
    while type_.kind == "ptr":
        type_ = type_.to
    return type_ if type_.kind == "struct" else None


@functools.lru_cache(None)
def statics(folder):
    """{a function only its file has: its prototype}, which game.h does not have"""
    return {found[2]: found[1] + ";" for path in sorted(folder.rglob("*.c"))
            for found in re.finditer(r"^static (\w[\w \t*]*?\b(\w+)\([^;{]*\))\n\{", path.read_text(encoding="ascii"), re.M)}


class Version:
    """One version's functions, each apart from the others: what it calls is the check's"""

    def __init__(self, folder, texts, big_endian, part, real=None):
        self.log, self.left, self.random, self.bus = [], 0, None, 0
        self.real, self.inside = real or {}, frozenset()    # (name: the functions that run for real while it does)
        self.made, self.kept, self.wanted = made_of(folder, big_endian), {}, None
        heads = heads_of(folder)
        self.heads = {name: given for name, (given, _) in heads.items()}
        self.results = {name: result for name, (_, result) in heads.items()}
        self.spans, self.slot = [], 0
        self.joined = {}            # (--joined: {function: [(a parameter of BEFORE, its two in AFTER)]})
        self.below = []             # (--below: the address of a variable, how many values it has)
        self.given = {}             # (--put: {(function, a parameter only BEFORE has): what it is always given})
        self.put_first = {}         # (--put: {function: [(a variable's address, a number or a parameter's name)]})
        self.held = None            # (a parameter, what the variable it points at holds as a run starts)
        table = (folder / "table.c").read_text(encoding="ascii")
        self.tables = re.findall(r"^const void \*(\w+);$", table, re.M)
        body = ["#include \"game.h\"", "uint8_t game_memory[MEMORY_SIZE];", "struct screen game_screen;",
                "uint16_t leftover_y;", *(f"const void *{name};" for name in self.tables),
                *(re.match(r"static (.*)\n", text)[1] + ";" for text in texts.values() if text.startswith("static ")),
                *(line for name, line in statics(folder).items() if name not in texts and any(
                    re.search(rf"\b{name}\(", text) for text in texts.values())),
                *(text.removeprefix("static ") for text in texts.values())]
        path = ROOT / "build" / f"check_same_{part}_{zlib.crc32(str(folder).encode()):08X}_{os.getpid()}.c"
        path.parent.mkdir(exist_ok=True)
        path.write_text("\n".join(body), encoding="ascii")
        self.program = program = c_model.Program(
            include=[*loaded_assets.headers_of(folder), folder], unaligned=True, big_endian=big_endian, host={},
            define={"GAME_BIG_ENDIAN": int(big_endian)})
        program.add(path)
        path.unlink()
        self.outside = {name for name in program.functions
                        if name not in program.defined and name not in c_model.File.LIBRARY} | set(texts)
        for name in self.outside:
            program.host[name] = self.answer(name, program.functions[name])
        program.host.update(memory_take_data=lambda place, size: None, screen_choose_colours=self.colours,
                            keep_link=self.keep_link, kept_link=self.kept_link, data_link=self.made.linked)
        # (a division is worked out, however each version writes it)
        program.host["konami_divx"] = lambda value, by: value // by & 0xFFFF if by else 0
        program.used["tick"] = self.tick
        # (the functions' own C keeps another name: a call of one of them is the check's to answer, as any other)
        text = "\n".join(program.lines)
        for name in texts:
            text = text.replace(f"def f_{name}(", f"def own_{name}(", 1)
        program.lines = text.split("\n")
        self.module = module = Model(program, loaded_assets.BASE + loaded_assets.ROOM + 0x80000)
        assert module.heap < loaded_assets.BASE - 0x10000, "the functions' own places reach the data's"
        module.M[loaded_assets.BASE:loaded_assets.BASE + len(self.made.bytes)] = self.made.bytes
        for name in self.tables:
            module.M[module.address(name):module.address(name) + 4] = self.made.tables[name.removesuffix("_data")].to_bytes(
                4, module.order)
        # (which kind of record a link followed leads to: what follows it says)
        for name, kind in links_of(folder).items():
            for inline in [each for each in module.space if re.fullmatch(rf"f_{name}(?:__\w+)?", each)]:
                module.space[inline] = self.following(module.space[inline], kind)
        self.memory = module.address("game_memory")
        self.memory_size = program.globals["game_memory"].size
        self.scratch = module.malloc(0x1000)
        self.screen = module.address("game_screen"), program.globals["game_screen"].size
        self.watched = [(self.memory, self.memory_size), self.screen, (self.scratch, 0x1000),
                        (module.address("leftover_y"), 2)]

    # ---- what the functions reach ----

    def tick(self):
        self.left -= 1
        if self.left < 0:
            raise Ended
        return True

    def colours(self, screen, *given):
        self.bus = zlib.crc32(b"colours %d %d" % given, self.bus)

    def place(self, address, size):
        """Where the 'size' bytes from 'address' are in the memory, as memory_at says"""
        address &= 0xFFFF
        if address + size > PAGE:
            raise Astray
        return self.memory + (address if self.program.big_endian else self.memory_size - size - address)

    def meet(self, other):
        """What the check needs of the other version"""
        self.other, self.pairs = other.program.functions, {}
        for name, own in self.heads.items():
            if name in other.heads:
                apart = joined_apart(name, own, other.heads[name], self.joined)
                mine, theirs = ({at for pair in apart for at in (pair[side] if isinstance(pair[side], tuple) else pair[side:side + 1])}
                                for side in (0, 1))
                left, over = ([index for index in range(len(head)) if index not in gone]
                              for head, gone in ((own, mine), (other.heads[name], theirs)))
                self.pairs[name] = apart + [(one if one is None else left[one], two if two is None else over[two]) for one, two in
                                            in_common([own[index] for index in left], [other.heads[name][index] for index in over])]
        self.other_heads, self.other_results, self.other_made = other.heads, other.results, other.made
        self.pools = {}

    # ---- the game's data ----

    def following(self, run, kind):
        def follow(*given):
            self.wanted = kind
            return run(*given)
        return follow

    def keep_link(self, field, data):
        """The number a field of the state keeps of a pointer to the data: one the two versions have the same"""
        if not data:
            return 0
        number = 1 + zlib.crc32(repr(self.made.place(data)).encode()) % 0xFFFF
        self.kept[field] = number, data
        return number

    def kept_link(self, field, number):
        """What a field's number leads to: the last pointer kept there or, for one a run found there, any the game may have"""
        known, data = self.kept.get(field, (0, 0))
        return data if known == number else self.chosen(self.wanted, self.wanted, number * 0x9E3779B1 >> 4)

    def chosen(self, own, other, number):
        """A pointer to a place of the data the game has one to, as records of the kind 'own' here and 'other' in the other version:
        the same place in both for the same number"""
        if (own, other) not in self.pools:
            # (the kind of a structure says more than one of numbers)
            kind = min(sorted((own, other)), key=lambda name: name in ("u8", "u16"))
            both = [made.pools[kind] for made in (self.made, self.other_made) if kind in made.pools]
            size = next((made.kinds[made.numbers[kind]][1] for made in (self.made, self.other_made) if kind in made.numbers), 1)
            self.pools[own, other] = size, sorted(set(both[0]).intersection(*both)) if both else []
        size, places = self.pools[own, other]
        if not places:
            raise Astray
        stretch, at, many = places[number % len(places)]
        at += size * ((number >> 13) % many) if number >> 12 & 1 else 0
        pointer = self.made.pointer(own, stretch, at)
        if pointer is None or self.other_made.pointer(other, stretch, at) is None:
            raise Astray
        return pointer

    @staticmethod
    def by_value(own, other):
        """True for a value that one version is given and the other by a pointer to its variable"""
        return (own.kind == "ptr") != (other.kind == "ptr") and to_structure(own) is None and to_structure(other) is None

    @staticmethod
    def yes_or_no(own, other):
        """True for what either version has as a bool, or points at one: the other's number only ever is 0 or 1"""
        while own.kind == "ptr":
            own = own.to
        while other.kind == "ptr":
            other = other.to
        return "bool" in (own.kind, other.kind)

    def gives_data(self, name):
        """True for a function that hands back a pointer to the program's data"""
        return bool(self.results.get(name, (0,))[0] and self.other_results.get(name, (0,))[0])

    def is_data(self, name, index, other=False):
        """data_kind's 1 or 2 of a parameter, 0 for what is none of the data's (a record of the state no one writes)"""
        head = (self.other_heads if other else self.heads).get(name)
        return head[index][1] if head and head[index][2] in (self.other_made if other else self.made).numbers else 0

    def kinds_of(self, name, index, other):
        """What a parameter that is the data's in both versions leads to in each"""
        return self.heads[name][index][2], self.other_heads[name][other][2]

    def started(self, name):
        """(what check_same_state.py makes of the memory a run starts from)"""

    def keep_below(self):
        """The variables that never hold more than so much (--below) do not here either"""
        for address, most in self.below:
            M, place = self.module.M, self.place(address, 1)
            M[place] %= most

    def sample(self):
        """A byte, of the kinds the game keeps"""
        kind = self.random.next() & 7
        value = self.random.next()
        return value & 7 if kind < 4 else 0xF8 | value & 7 if kind == 4 else value & 0xFF

    def place_in_ram(self, size, struct=None):
        """A pointer to a structure among the variables"""
        return self.place(VARIABLES + self.random.next() % (VARIABLES_END - VARIABLES - max(size, 1)), max(size, 1))

    def number(self, type_, slot):
        """A value of a type for an argument or an answer; a pointer to a value has its own place"""
        if type_.kind == "ptr":
            to = type_.to
            if to.kind == "struct" and not (to.name or "").startswith("struct game"):
                return self.place_in_ram(to.size or 0x80, to.name)
            place = self.scratch + 0x10 * (slot % 0x100)
            if to.kind == "ptr":
                self.put(place, self.number(to, slot + 0x80), 4)
            else:
                self.put(place, self.random.next(), 4)
            return place
        value = self.sample() | (self.sample() << 8) | self.random.next() << 16
        value &= (1 << 8 * type_.size) - 1
        return value - (1 << 8 * type_.size) if type_.signed and value > type_.high else value

    def put(self, place, value, size):
        self.module.M[place:place + size] = (value & (1 << 8 * size) - 1).to_bytes(size, self.module.order)

    def seen(self):
        M = self.module.M
        start, size = self.screen
        return zlib.crc32(M[self.memory:self.memory + self.memory_size], zlib.crc32(M[start:start + size], self.bus))

    def address(self, pointer, size):
        """The address of a structure the version has by its pointer; of the data, the place in the assets"""
        offset = pointer - self.memory
        if 0 <= offset < self.memory_size:
            return (offset if self.program.big_endian else self.memory_size - size - offset) & 0xFFFF
        found = self.made.place(pointer)
        return pointer if found is None else 1 << 31 | found[0] << 20 | found[1]

    def said(self, given, type_, data=False):
        """An argument as both versions can say it: a structure by its address, another pointer by what it points at (a
        local's place is each version's own)"""
        if type_.kind != "ptr" or data == 1:
            return self.address(given, 1) if data else given
        to, size = type_.to, type_.to.size or 1
        if to.kind == "struct":
            return self.address(given, size)
        if to.kind in ("void", "func"):
            return given
        return self.said(int.from_bytes(self.module.M[given:given + size], self.module.order), to, max(data - 1, 0))

    def value(self, name, index, other, slot):
        """The value of a parameter of 'name', 'other' in the other version: a place the other version has as a pointer, by
        its address; 0 or 1 for a 32-bit one, which in the game's functions is always a flag (left_caller, on_screen)"""
        if index is None:
            value = self.number(self.other[name].params[other], slot)
            for address, what in self.put_first.get(name, ()):
                if what == self.other_heads[name][other][0]:
                    self.module.M[self.place(address, 1)] = value & 0xFF
            return None
        if isinstance(index, tuple):
            return self.number(self.other[name].params[other], slot)
        if isinstance(other, tuple):
            return self.number(self.program.functions[name].params[index], slot)
        own = self.program.functions[name].params[index]
        if other is None:
            value = self.number(own, slot)
            if (name, self.heads[name][index][0]) in self.given:
                return self.given[name, self.heads[name][index][0]]
            return value & 1 if own.kind != "ptr" and own.size == 4 else value
        if 2 in (self.is_data(name, index), self.is_data(name, other, True)):
            at = self.scratch + 0x10 * (slot % 0x100)
            self.put(at, 0, 4)
            self.put(at, self.a_pointer(name, index, other), 4)
            self.mixed.append((at, own.to, max(self.is_data(name, index) - 1, 0)))
            return at
        if self.is_data(name, index) or self.is_data(name, other, True):
            return self.a_pointer(name, index, other)
        flag = self.yes_or_no(own, self.other[name].params[other])
        if self.by_value(own, self.other[name].params[other]):
            value = self.number(own if own.kind != "ptr" else own.to, slot)
            value = value & 1 if flag else value
            if own.kind != "ptr":
                return value
            self.put(self.scratch + 0x10 * slot, value, own.to.size)
            return self.scratch + 0x10 * slot
        if to_structure(own) == to_structure(self.other[name].params[other]):
            value = self.number(own, slot)
            if flag and own.kind == "ptr":
                bit = int.from_bytes(self.module.M[value:value + 4], self.module.order) & 1
                self.put(value, 0, 4)
                self.put(value, bit, own.to.size)
                self.mixed.append((value, own.to, 0))
            return value & 1 if own.kind != "ptr" and (own.size == 4 or flag) else value
        found = to_structure(own) or to_structure(self.other[name].params[other])
        size = found.size
        place = self.place_in_ram(size, found.name)
        address = self.address(place, size)
        value = place if to_structure(own) else address
        if own.kind != "ptr" or own.to.kind == "struct":
            return value
        at = self.scratch + 0x10 * (slot % 0x100)
        self.put(at, 0, 4)
        self.put(at, value, own.to.size)
        self.mixed.append((at, own.to, 0))
        return at

    def a_pointer(self, name, index, other):
        """A pointer to the program's data for a parameter of 'name', 'other' in the other version"""
        if not (self.is_data(name, index) and self.is_data(name, other, True)):
            raise SystemExit(f"{name}: its parameter {index + 1} is the game's data in one version and not in the other")
        return self.chosen(*self.kinds_of(name, index, other), self.random.next())

    def settle(self):
        """Leaves the places the versions keep in two ways in one: by their addresses"""
        for at, type_, data in self.mixed:
            value = int.from_bytes(self.module.M[at:at + type_.size], self.module.order)
            self.put(at, self.said(value, type_, data), 4)

    @staticmethod
    def bits(value, own, other):
        """A number, by its bits where one version has it with a sign and the other without"""
        if own.kind == other.kind == "int" and own.size == other.size and own.signed != other.signed:
            return value & (1 << 8 * own.size) - 1
        return value

    def answer(self, name, type_):
        """The function a call of 'name' runs: it keeps what it was given and what it found, leaves a byte or two of the
        variables and what its pointers point at changed, and gives a number"""
        def called(*given):
            if name in self.inside:
                return self.module.space[f"own_{name}"](*given)
            pairs = self.pairs.get(name) or [(index, index) for index in range(len(type_.params))]
            said = tuple(self.bits(self.said(given[own], type_.params[own], self.is_data(name, own)), type_.params[own],
                                   self.other[name].params[other])
                         for own, other in pairs if own is not None and other is not None and tuple not in (type(own), type(other)))
            said += tuple((given[own[0]] & 0xFF, given[own[1]] & 0xFF) if isinstance(own, tuple) else (given[own] >> 8 & 0xFF, given[own] & 0xFF)
                          for own, other in pairs if tuple in (type(own), type(other)))
            said += tuple((own if own is not None else always,) for (one, parameter), always in self.given.items() if one == name
                          for own in (next((given[at] for at, head in enumerate(self.heads[name]) if head[0] == parameter), None),))
            self.log.append((name, said, self.seen()))
            if len(self.log) > 400:
                raise Ended
            random, M = self.random, self.module.M
            for own, index in pairs:
                if tuple in (type(own), type(index)):
                    continue
                parameter = type_.params[own] if own is not None else self.other[name].params[index]
                each = given[own] if own is not None else self.scratch + 0xFF0
                other = self.other[name].params[index] if index is not None else parameter
                kinds = (self.is_data(name, own) if own is not None else 0,
                         self.is_data(name, index, True) if index is not None else 0)
                if 2 in kinds:
                    self.put(each, self.a_pointer(name, own, index), 4)
                if any(kinds):
                    continue
                if self.by_value(parameter, other):
                    continue
                if parameter.kind == "ptr" and parameter.to.kind != "struct":
                    if to_structure(parameter) != to_structure(other):
                        found = to_structure(parameter) or to_structure(other)
                        size = found.size
                        place = self.place_in_ram(size, found.name)
                        self.put(each, place if to_structure(parameter) else self.address(place, size), parameter.to.size)
                    elif parameter.to.kind == "ptr":
                        self.put(each, self.number(parameter.to, len(self.log) + 0x40), 4)
                    elif parameter.to.kind != "void":
                        left = self.sample() | self.sample() << 8 | random.next() << 16
                        self.put(each, left & 1 if self.yes_or_no(parameter, other) else left, parameter.to.size)
            for _ in range(random.next() & 3):
                M[self.place(VARIABLES + random.next() % (VARIABLES_END - VARIABLES), 1)] = self.sample()
            self.keep_below()
            if type_.ret.kind == "void":
                return None
            if to_structure(type_.ret) != to_structure(self.other[name].ret):
                found = to_structure(type_.ret) or to_structure(self.other[name].ret)
                size = found.size
                place = self.place_in_ram(size, found.name)
                return place if to_structure(type_.ret) else self.address(place, size)
            if self.gives_data(name):
                return self.chosen(self.results[name][1], self.other_results[name][1], random.next())
            value = self.number(type_.ret, len(self.log))
            return value & 1 if self.yes_or_no(type_.ret, self.other[name].ret) and type_.ret.kind != "ptr" else value
        return called

    # ---- a run ----

    def run(self, name, seed, start, rounds=ROUNDS):
        """What a run of a function leaves: (its calls, how it ended, the memory)"""
        module, M = self.module, self.module.M
        self.inside = self.real.get(name, frozenset())
        for (place, size), image in zip(self.watched, start):
            M[place:place + size] = image
        self.random = random = Random(seed)
        self.keep_below()
        for address, what in self.put_first.get(name, ()):
            if what.isdecimal():
                self.module.M[self.place(address, 1)] = int(what)
        self.kept = {}
        self.started(name)
        self.log, self.left, self.bus, self.mixed = [], rounds, 0, []
        module.stack[0], type_ = len(M) - 0x40000, None
        try:
            given = [None] * len(self.program.functions[name].params)
            for slot, (index, other) in enumerate(self.pairs[name]):
                value = self.value(name, index, other, slot)
                if isinstance(index, tuple):
                    given[index[0]], given[index[1]] = value >> 8 & 0xFF, value & 0xFF
                elif index is not None:
                    given[index] = value
            self.put(self.scratch + 0xFF0, 0, 4)
            if self.held is not None:
                index, held = self.held
                self.put(given[index], held, self.program.functions[name].params[index].to.size)
            value, type_ = module.space[f"own_{name}"](*given), self.program.functions[name].ret
            ended = "returned", value if value is None else self.said(value, type_) if to_structure(type_) else \
                self.said(value, type_, 1) if self.gives_data(name) else \
                self.bits(value, type_, self.other[name].ret)
        except (Ended, RecursionError):
            ended = "its rounds are over",
        except Astray:
            return None
        except c_model.CError as error:
            ended = "stopped", str(error)
        except ZeroDivisionError:
            ended = "stopped", "a division by 0"
        except IndexError:
            ended = "stopped", OUTSIDE
        if type_ is not None and "void" in (type_.kind, self.other[name].ret.kind):
            ended = ended[0], None
        self.settle()
        # (what a variable only one version is handed holds in the end is no one's)
        for place in [self.scratch + 0xFF0] + [self.scratch + 0x10 * slot for slot, pair in enumerate(self.pairs[name])
                                               if None in pair or tuple in map(type, pair) or self.by_value(
                                                   self.program.functions[name].params[pair[0]],
                                                   self.other[name].params[pair[1]])]:
            self.put(place, 0, 4)
        return self.log, ended, [self.bus] + [bytes(M[place:place + size]) for place, size in self.watched]


class Random:
    """The same numbers for the same seed (xorshift: the runs ask for many)"""

    def __init__(self, seed):
        self.state = (seed * 0x9E3779B1 + 0x7F4A7C15 & 0xFFFFFFFF) or 1

    def next(self):
        x = self.state
        x ^= x << 13 & 0xFFFFFFFF
        x ^= x >> 17
        x ^= x << 5 & 0xFFFFFFFF
        self.state = x
        return x >> 4


def pool():
    """The bytes the runs' memory is taken from, of the kinds the game keeps: each run starts at another place of it"""
    random = Random(0x5A5A5A)
    small, minus = bytes(range(8)) * 32, bytes(range(0xF8, 0x100)) * 32
    tables = [small] * 4 + [minus] + [bytes(range(0x100))] * 3
    return bytes(tables[random.next() & 7][random.next() & 0xFF] for _ in range(3 * PAGE + 0x400))


def images(version, bytes_, seed):
    """The memory a run starts from"""
    random = Random(seed ^ 0x3C3C3C)
    return [bytes_[start:start + size] for _, size in version.watched for start in (random.next() % PAGE,)]


class Unread:
    """Which parameters that point at a variable to write are never read by the routine they are handed to: it is run
    twice from the same place, with two values in that variable, and has to leave the same"""

    def __init__(self, folder, texts, options, part):
        self.folder, self.texts, self.options, self.part = folder, texts, options, part
        self.known = {}

    def __call__(self, name, index):
        if name not in self.texts:
            return False
        if (name, index) not in self.known:
            self.known[name, index] = False    # (while it is worked out: a routine that calls itself)
            self.known[name, index] = self.find(name, index)
        return self.known[name, index]

    def find(self, name, index):
        version = Version(self.folder, {name: self.texts[name]}, self.options.big_endian, f"{self.part}u")
        version.meet(version)
        version.below = self.options.below
        to = version.program.functions[name].params[index].to
        kinds, ran, wanted = pool(), 0, max(self.options.runs, 60)
        # (some routines seldom get to their end from any place at all: more runs of those)
        for number in range(20 * wanted):
            if ran >= wanted // 4 and number >= wanted:
                break
            seed = zlib.crc32(name.encode()) + number * 7919
            start, results = images(version, kinds, seed), []
            for held in (0, 0xA5A5A5A5):
                version.held = (index, held & (1 if to.kind == "bool" else (1 << 8 * to.size) - 1))
                results.append(version.run(name, seed, start))
            if None in results or all(result[1][0] == "stopped" for result in results):
                # (one that goes out of the memory never gets to what sets it)
                continue
            ran += 1
            if not self.same(results, version):
                return False
        return ran > 0

    def same(self, results, version):
        """True if two runs do the same but for what such variables held when they were handed over"""
        (one, *rest), (other, *others) = results
        if len(one) != len(other) or rest != others:
            return False
        for (name, given, seen), (called, taken, left) in zip(one, other):
            if name != called or seen != left or len(given) != len(taken):
                return False
            for index, (a, b) in enumerate(zip(given, taken)):
                if a != b:
                    if isinstance(a, tuple):
                        # (a parameter one of them has as two, or not at all: no variable to write)
                        return False
                    type_ = version.program.functions[name].params[index]
                    if type_.kind != "ptr" or type_.to.kind in ("struct", "void", "func") \
                            or not self(name, index):
                        return False
        return True


def calls_of(text):
    """The functions a function calls"""
    return set(re.findall(r"\b\w+(?=\()", text.split("\n", 1)[1]))


def run_inside(name, own, known):
    """(the functions that run for real while 'name' does in one version, those that are answered): real are those that
    'known', what the other version's calls, does not have"""
    real, answered, pending = set(), set(), [name]
    while pending:
        calls = calls_of(own[pending.pop()])
        answered |= calls - (own.keys() - known)
        more = (calls & own.keys()) - known - real
        real |= more
        pending += more
    return frozenset(real), answered


def compare_part(before, after, options, part, parts):
    old, new = functions_of(before), functions_of(after)
    changed = sorted(name for name in new if name in old and old[name] != new[name])
    within = set(options.inside + options.gone)
    if options.only:
        changed = [name for name in changed if name in options.only]
    mine = changed[part::parts]
    if not mine:
        return 0
    versions = []
    inside = {name: run_inside(name, new, calls_of(old[name]) - within) for name in mine}
    for folder, texts, real in ((before, old, {name: run_inside(name, old, inside[name][1] - within)[0] for name in mine}),
                                (after, new, {name: inside[name][0] for name in mine})):
        needed = [*mine, *sorted(set().union(*real.values()) - set(mine))]
        versions.append(Version(folder, {name: texts[name] for name in needed}, options.big_endian, part, real))
    for one, other in (versions, versions[::-1]):
        for each in options.joined:
            name, whole, high, low = re.fullmatch(r"(\w+):(\w+)=(\w+),(\w+)", each).groups()
            one.joined.setdefault(name, []).append((whole, high, low))
        one.meet(other)
        one.below = options.below
        for name, address, what in options.put:
            if isinstance(address, int):
                one.put_first.setdefault(name, []).append((address, what))
            else:
                one.given[name, address] = int(what)
    kinds = pool()
    unread = Unread(after, new, options, part)
    # (which lines of the new version's functions ran)
    codes = {versions[1].module.space[f"own_{name}"].__code__: name for name in mine}
    ran, monitoring = set(), sys.monitoring
    monitoring.use_tool_id(monitoring.COVERAGE_ID, "check_same_c")

    def line(code, number):
        ran.add((code, number))
        return monitoring.DISABLE
    monitoring.register_callback(monitoring.COVERAGE_ID, monitoring.events.LINE, line)
    for code in codes:
        monitoring.set_local_events(monitoring.COVERAGE_ID, code, monitoring.events.LINE)
    wrong = astray = endless = 0
    for name in mine:
        for number in range(options.runs):
            seed = zlib.crc32(name.encode()) + number * 7919
            start = images(versions[0], kinds, seed)
            results = [version.run(name, seed, start) for version in versions]
            if None not in results and len({result[1][0] for result in results}) > 1:
                # (a loop one of them says without one: more rounds)
                results = [version.run(name, seed, start, 20 * ROUNDS) for version in versions]
            if None in results:
                astray += 1
                continue
            if results[0] != results[1] and results[0][1] in (("stopped", UNREACHED), ("stopped", OUTSIDE)):
                # (the first says the game never comes there, or a place by chance is not one the game has: the second has
                #  to have done the same until then)
                astray += 1
                shared = len(results[0][0])
                results = [(result[0][:shared], None, None) for result in results]
            if results[0] != results[1] and all(result[1] and result[1][0] == "its rounds are over" for result in results):
                shared = min(len(result[0]) for result in results)
                endless += 1
                results = [(result[0][:shared], result[1], None) for result in results]
            if results[0] != results[1] and not unread.same(results, versions[1]):
                wrong += 1
                calls = next((index for index, (a, b) in enumerate(zip(results[0][0], results[1][0])) if a != b), None)
                where = f"call {calls}: {results[0][0][calls]} / {results[1][0][calls]}" if calls is not None else \
                    f"{len(results[0][0])} / {len(results[1][0])} calls" if len(results[0][0]) != len(results[1][0]) else \
                    f"{results[0][1]} / {results[1][1]}" if results[0][1] != results[1][1] else "the memory it leaves"
                print(f"{name}: differs in run {number}: {where}")
                break
    lines = sum(len({n for _, _, n in code.co_lines() if n is not None and n != code.co_firstlineno}) for code in codes)
    known = sorted(f"{name} {index + 1}" for (name, index), said in unread.known.items() if said)
    if known:
        print("never read by the routine they are handed to: " + ", ".join(known))
    print(f"part {part}: {len(mine)} functions, {wrong} differ, {len(ran)} lines of {lines} ran; "
          f"{astray} runs left out, {endless} compared by their calls")
    return wrong


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("before", type=Path)
    parser.add_argument("after", type=Path)
    parser.add_argument("--runs", type=int, default=60)
    parser.add_argument("--parts", type=int, default=6)
    parser.add_argument("--at-once", type=int, help="how many of the parts run at once (all, unless it says)")
    parser.add_argument("--part", type=int, help=argparse.SUPPRESS)
    parser.add_argument("--big-endian", action="store_true")
    parser.add_argument("--below", nargs="+", default=[], metavar="VARIABLE=N",
                        help="variables of the work RAM (ram.VARIABLE, a byte) that never hold N or more")
    parser.add_argument("--only", nargs="+")
    parser.add_argument("--inside", nargs="+", default=[], metavar="NAME", help="functions that run for real in both wherever they are called")
    parser.add_argument("--gone", nargs="+", default=[], metavar="NAME", help="functions only BEFORE has")
    parser.add_argument("--joined", nargs="+", default=[], metavar="FUNCTION:PARAMETER=HIGH,LOW",
                        help="a 16-bit parameter of BEFORE that AFTER has as two")
    parser.add_argument("--put", nargs="+", default=[], metavar="FUNCTION:VARIABLE_OR_PARAMETER=N",
                        help="what a variable of the work RAM (a byte) holds when a function starts, a number or a parameter of AFTER; "
                             "what a parameter only BEFORE has is always given")
    options = parser.parse_args()
    places = options.before / "ram_places.c"
    places = dict(re.findall(r"^WORK_RAM_PLACE\((\w+), 0x(\w+)u\);$", places.read_text(encoding="ascii"), re.M)) if places.exists() else {}
    options.below = [(int(places[name], 16), int(most)) for name, most in (each.split("=") for each in options.below)]
    options.put = [(name, int(places[variable], 16) if variable in places else variable, what) for name, variable, what in (re.split("[:=]", each) for each in options.put)]
    sys.setrecursionlimit(20000)
    before, after = options.before.resolve(), options.after.resolve()
    if options.part is not None:
        return 1 if compare_part(before, after, options, options.part, options.parts) else 0
    started = time.time()
    old, new = functions_of(before), functions_of(after)
    if set(old) - set(new) != set(options.gone):
        sys.exit(f"functions in the first of them only: {', '.join(sorted(set(old) - set(new))[:20]) or 'none'}")
    for folder in (before, after):
        made_of(folder, options.big_endian)     # (once, for all the parts: the loader takes its time)

    def run_part(part):
        return subprocess.run([sys.executable, __file__, *sys.argv[1:], "--part", str(part)], stdout=subprocess.PIPE,
                              stderr=subprocess.STDOUT, text=True)

    failed, stopped, looked, ran, lines, differ, astray, endless = False, 0, 0, 0, 0, 0, 0, 0
    with ThreadPoolExecutor(options.at_once or options.parts) as pool_:
        runs = list(pool_.map(run_part, range(options.parts)))
    for run in runs:
        said = run.stdout
        match = re.search(r"part \d+: (\d+) functions, (\d+) differ, (\d+) lines of (\d+) ran; (\d+) runs left out, (\d+) ",
                          said)
        if match:
            looked, differ = looked + int(match[1]), differ + int(match[2])
            ran, lines = ran + int(match[3]), lines + int(match[4])
            astray, endless = astray + int(match[5]), endless + int(match[6])
        if run.returncode or not match and said.strip():
            failed = True
            stopped += not match
            print(said.rstrip())
    changed = sum(old[name] != new[name] for name in old if name in new)
    if stopped:
        sys.exit(f"check_same_c: {stopped} of the {options.parts} parts did not finish ({differ} differ in the others)")
    print(f"check_same_c: {changed} functions of {len(new)} are written in two ways; {looked} looked at, {options.runs} runs of each: "
          f"{differ} differ; {100 * ran / max(lines, 1):.0f} % of their lines ran; "
          f"{astray} runs at impossible places left out, {endless} endless ones compared by their calls; {time.time() - started:.0f} s")
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main())
