# Name:        check_same_c.py
# Description: runs each function that two versions of the game's C write in two ways, and compares what it does
# Version:     0.1.0
# Created:     29-12-2026
# Modified:    30-12-2026
# Author:      Sebastian Toyos
"""python tools/check_same_c.py BEFORE AFTER [--runs N] [--parts N] [--big-endian] [--below VARIABLE=N...]
[--only NAME...]

BEFORE and AFTER are two folders of the generated C (src/), each with its own headers: a change of the generator, or of
the names and types it is given, that only says the same in another way. Every function whose C differs runs in both versions (tools/c_model.py: the C itself, in
Python) from the same random memory, screen and arguments; what it calls answers at random, the same in both. It has to
call the same functions with the same arguments, in the same order, after leaving the same bytes, and end with the same
memory and result. A loop that does not end stops after the same number of rounds: a run both leave there is compared by
its calls, and counted apart. The memory by its places (game/memory.h: the
variables, and the program's data after them) and the screen are the runtime's own (game/support.h), whatever the function
reaches them by (put_byte, put_tile, fill_bytes, a structure's field, a table by name): what they are left with has to be
the same too.

A place one version is given as an address and the other as a pointer to a structure, or to a list of the program's data
(const uint8_t *), is the same place, and is compared by its address. A number one has with a sign and the other
without is compared by its bits. What is a bool in one version and a number in the other is given as 0 or 1 to both, by an argument,
an answer or a variable. A parameter only one version has is not compared.

A call that only one version has inside a function is no call to compare: the function that has it runs for real there, with
what that one calls that the other version's does not (a stretch several functions had, now a function of its own; a function
that now calls another whose body it had). A function only AFTER has is checked so, by the ones that call it.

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
from pathlib import Path

import c_model

ROOT = Path(__file__).resolve().parent.parent
FUNCTION = re.compile(r"^(?!typedef|extern|#)[A-Za-z][\w \t*()]*?\b(\w+)\)?\((?:[^;{}()]|\([^()]*\))*\)\n\{\n.*?^\}\n",
                      re.S | re.M)
ROUNDS = 3000               # a run's loops, all together
PAGE = 0x10000
TABLE = 0x1100              # the bytes a table has from its place on (16 times a byte, and a byte with its sign)
LIST = 0x2000               # ... and a list the C finds by its address
DATA = 0x80000              # the room for the tables and the lists one run reads
POINTERS_BEFORE, POINTERS_FROM = 64, 128  # runtime/src/game_program.c: the entries a table of pointers has around its place
VARIABLES, DATA_PLACES = 0x4000, 0x6000    # game/memory.h: the variables the runs' records are among


UNREACHED = "a place the program says it does not reach"      # (what c_model.py stops an unreachable() with)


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
        if "sound" in path.parts or path.name in ("ram_places.c", "table.c"):
            continue
        for match in FUNCTION.finditer(path.read_text(encoding="ascii")):
            # (one the board puts its own in place of keeps its C under another name: game/support.h)
            board = "BOARD_ORIGINAL(" in match.group(0).split("\n", 1)[0]
            found["original_" * board + match.group(1)] = match.group(0)
    return found


def heads_of(folder):
    """{name: its parameters, each (its name, 1 if it points at the program's data, 2 at a pointer to it)} of a folder's
    prototypes, and of the functions only a file has"""
    found = {}
    for name, given in re.findall(r"^(?!typedef|#|static)\w[\w \t*]*?\b(\w+)\(([^()]*)\);", "\n".join([
            (folder / "game.h").read_text(encoding="ascii"), *(line.removeprefix("static ") for line in statics(folder).values())]), re.M):
        stars = [re.fullmatch(r"\s*const [\w ]+ (\*+)\w+", each) for each in given.split(",")]
        found[name] = [(re.search(r"(\w+)\W*$", each)[1], len(star[1]) if star else 0)
                       for each, star in zip(given.split(","), stars) if each.strip() != "void"]
    return found


def in_common(own, other):
    """The parameters of a function in two versions: [(its index in one, in the other)], None where it has it not, in an
    order that is the same from both sides"""
    if len(own) == len(other):
        return [(index, index) for index in range(len(own))]
    names, others = [name for name, _ in own], [name for name, _ in other]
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
        self.heads, self.spans, self.slot = heads_of(folder), [], 0
        self.below = []             # (--below: the address of a variable, how many values it has)
        self.held = None            # (a parameter, what the variable it points at holds as a run starts)
        table = (folder / "table.c").read_text(encoding="ascii")
        self.tables = re.findall(r"^const void \*(\w+);$", table, re.M)
        rows = re.findall(r'\{ "\w+", 0x(\w+)u, &(\w+)_data, (\d+)(?:, \d+)? \}', table)
        self.elements = {name: (int(place, 16), int(size)) for place, name, size in rows}
        # (the tables of places the C has as pointers: the bytes of what each leads to, and whether others follow)
        self.pointers = {name: (int(place, 16), int(size), many == "true") for place, name, size, many in re.findall(
            r'\{ "\w+", 0x(\w+)u, &(\w+)_data, \w+, (\d+), (true|false) \}', table)}
        self.words = {name: set(re.findall(r"\w+", text)).union(*(re.findall(r"\w+", texts[one]) for one in
                                                                 self.real.get(name, ()))) for name, text in texts.items()}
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
            include=[ROOT / "runtime/include", folder], unaligned=True, big_endian=big_endian, host={},
            define={"GAME_BIG_ENDIAN": int(big_endian)})
        program.add(path)
        path.unlink()
        self.outside = {name for name in program.functions
                        if name not in program.defined and name not in c_model.File.LIBRARY} | set(texts)
        for name in self.outside:
            program.host[name] = self.answer(name, program.functions[name])
        program.host.update(memory_take_data=lambda place, size: None, screen_choose_colours=self.colours,
                            data_at=lambda address: self.place(address, 1), data_record=self.place, data_list=self.listed,
                            # (which bank's data a read says is no matter here: there is one of everything)
                            data_record_of=lambda data, address, size: self.place(address, size),
                            data_list_of=lambda data, address, size: self.listed(address, size),
                            data_record_beside=lambda pointer, address, size: self.place(address, size),
                            data_record_at=lambda pointer, size: self.place(self.address(pointer, 1), size),
                            data_place=lambda pointer: self.address(pointer, 1),
                            program_data=lambda address: self.place(address, 1))
        program.used["tick"] = self.tick
        # (the functions' own C keeps another name: a call of one of them is the check's to answer, as any other)
        text = "\n".join(program.lines)
        for name in texts:
            text = text.replace(f"def f_{name}(", f"def own_{name}(", 1)
        program.lines = text.split("\n")
        self.module = module = Model(program, 1 << 21)
        self.memory = module.address("game_memory")
        self.memory_size = program.globals["game_memory"].size
        self.scratch = module.malloc(0x1000)
        self.data = module.malloc(DATA)
        self.table_places = {name: module.address(name) for name in self.tables}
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
                self.pairs[name] = in_common(own, other.heads[name])
        self.other_heads = other.heads
        # (the tables that are places in one version and pointers in the other, and the words that hold a table's own place)
        self.other_words, self.places = other.words, {**other.pointers, **self.pointers}
        self.known = {name: row[0] for one in (other, self) for name, row in {**one.elements, **one.pointers}.items()}

    def names_in(self, name):
        """What a function names in either version"""
        return self.words[name] | self.other_words.get(name, frozenset())

    @staticmethod
    def seen_at(place):
        """The address the program has a place of its at"""
        return place - 0x70000 if place >= 0x78000 else 0x6000 + place % 0x2000

    def places_told(self, name):
        """The tables of places have places of the data, as the program's do, and a word that is a table's own place has it:
        what either version finds by them is something"""
        names = self.names_in(name)
        for table in sorted(names & self.places.keys()):
            address = self.seen_at(self.places[table][0])
            for at in range(address - 2 * POINTERS_BEFORE, address + 2 * POINTERS_FROM, 2):
                if 0 <= at < PAGE - 1:
                    place = self.memory_word(at)
                    if not DATA_PLACES <= place <= PAGE - LIST:
                        self.memory_word(at, DATA_PLACES + place % (PAGE - LIST - DATA_PLACES))
        for word in sorted(names & self.known.keys()):
            table = word.removesuffix("_address")
            if table != word and table in self.known:
                self.memory_word(self.seen_at(self.known[word]), self.seen_at(self.known[table]))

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
        """True for a function that hands back a list of the program's data in one version and its address in the other"""
        own, other = self.program.functions[name].ret, self.other[name].ret
        return "void" not in (own.kind, other.kind) and self.by_value(own, other)

    def is_data(self, name, index, other=False):
        return (self.other_heads if other else self.heads).get(name, [("", 0)] * (index + 1))[index][1]

    def copied(self, address, size, after):
        """A copy of what the memory has around an address, each element of 'size' bytes in the host's order"""
        M = self.module.M
        before = min(0x80 - 0x80 % size, address - address % size if address < 0x80 else address)
        first, end = address - before, min(address + after, PAGE)
        end -= (end - first) % size
        if self.program.big_endian:
            copy = bytearray(M[self.memory + first:self.memory + end])
        else:
            last = self.memory + self.memory_size
            memory = M[last - end:last - first][::-1]
            copy = bytearray(len(memory))
            for byte in range(size):
                copy[byte::size] = memory[size - 1 - byte::size]
        if after == TABLE:
            copy += bytes(address + after - end)     # (past the memory's end: the same in both versions)
        slot = self.slot
        if slot + len(copy) > self.data + DATA:
            raise Astray
        M[slot:slot + len(copy)] = copy
        self.slot += len(copy) + 7 & ~7
        self.spans.append((slot, slot + len(copy), first))
        return slot + before

    def listed(self, address, size):
        """data_list: a list of the program's data, from an address on"""
        address &= 0xFFFF
        if not DATA_PLACES <= address <= PAGE - LIST:
            raise Astray
        if (address, size) not in self.lists:
            self.lists[address, size] = self.copied(address, size, LIST)
        return self.lists[address, size]

    def tables_filled(self, name):
        """Gives the tables the function names what the memory has at their addresses, each element in the host's order"""
        self.spans, self.slot, self.lists = [], self.data, {}
        self.places_told(name)
        for table, (place, size) in self.elements.items():
            if table in self.words[name]:
                self.put(self.table_places[f"{table}_data"], self.copied(self.seen_at(place), size, TABLE), 4)
        for table, (place, size, many) in self.pointers.items():
            if table in self.words[name]:
                self.pointers_filled(table, self.seen_at(place), size, many)

    def pointers_filled(self, table, address, size, many):
        """A table of places as the loader makes it: a pointer to what each entry is the place of, none where the other
        version would find nothing there"""
        first = max(address - 2 * POINTERS_BEFORE, address % 2)
        count = min(POINTERS_BEFORE + POINTERS_FROM, (PAGE - first) // 2)
        slot, self.slot = self.slot, self.slot + 4 * count
        if self.slot > self.data + DATA:
            raise Astray
        M, order = self.module.M, self.module.order
        for number in range(count):
            place = self.memory_word(first + 2 * number)
            if many:
                pointer = self.everything(size, place) if DATA_PLACES <= place <= PAGE - LIST else 0
            else:
                pointer = self.place(place, size) if place + size <= PAGE else 0
            M[slot + 4 * number:slot + 4 * number + 4] = pointer.to_bytes(4, order)
        self.put(self.table_places[f"{table}_data"], slot + 2 * (address - first), 4)

    def memory_word(self, address, value=None):
        """The word the program has at an address, its high byte first; 'value' puts one there"""
        M, big = self.module.M, self.program.big_endian
        high, low = ((self.memory + (address + byte if big else self.memory_size - 1 - address - byte)) for byte in (0, 1))
        if value is not None:
            M[high], M[low] = value >> 8, value & 0xFF
        return M[high] << 8 | M[low]

    def everything(self, size, place):
        """Where a place is in a copy of all the program's data in elements of 'size' bytes that fall as it does"""
        phase = place % size
        if ("all", size, phase) not in self.lists:
            start = DATA_PLACES + (phase - DATA_PLACES) % size
            self.lists["all", size, phase] = self.copied(start, size, PAGE), start
        slot, start = self.lists["all", size, phase]
        return slot + place - start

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

    def place_in_ram(self, size):
        """A pointer to a structure among the variables"""
        return self.place(VARIABLES + self.random.next() % (DATA_PLACES - VARIABLES - max(size, 1)), max(size, 1))

    def number(self, type_, slot):
        """A value of a type for an argument or an answer; a pointer to a value has its own place"""
        if type_.kind == "ptr":
            to = type_.to
            if to.kind == "struct" and not (to.name or "").startswith("struct game"):
                return self.place_in_ram(to.size or 0x80)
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
        """The address of a structure the version has by its pointer"""
        offset = pointer - self.memory
        if 0 <= offset < self.memory_size:
            return (offset if self.program.big_endian else self.memory_size - size - offset) & 0xFFFF
        for start, end, first in self.spans:
            if start <= pointer < end:
                return first + pointer - start
        return pointer

    def said(self, given, type_, data=False):
        """An argument as both versions can say it: a structure by its address, another pointer by what it points at (a
        local's place is each version's own)"""
        if type_.kind != "ptr":
            return given
        to, size = type_.to, type_.to.size or 1
        if to.kind == "struct" or data == 1:
            return self.address(given, size)
        if to.kind in ("void", "func"):
            return given
        return self.said(int.from_bytes(self.module.M[given:given + size], self.module.order), to, max(data - 1, 0))

    def value(self, name, index, other, slot):
        """The value of a parameter of 'name', 'other' in the other version: a place the other version has as a pointer, by
        its address; 0 or 1 for a 32-bit one, which in the game's functions is always a flag (left_caller, on_screen)"""
        if index is None:
            self.number(self.other[name].params[other], slot)
            return None
        own = self.program.functions[name].params[index]
        if other is None:
            value = self.number(own, slot)
            return value & 1 if own.kind != "ptr" and own.size == 4 else value
        if 2 in (self.is_data(name, index), self.is_data(name, other, True)):
            at = self.scratch + 0x10 * (slot % 0x100)
            self.put(at, 0, 4)
            self.data_in(at, own, self.is_data(name, index))
            self.mixed.append((at, own.to, max(self.is_data(name, index) - 1, 0)))
            return at
        if self.is_data(name, index) or self.is_data(name, other, True):
            # (the program's data: what one version has by its address and the other by a pointer that goes on)
            address = DATA_PLACES + self.random.next() % (PAGE - LIST - DATA_PLACES)
            return self.listed(address, own.to.size) if own.kind == "ptr" else address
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
        size = (to_structure(own) or to_structure(self.other[name].params[other])).size
        place = self.place_in_ram(size)
        address = self.address(place, size)
        value = place if to_structure(own) else address
        if own.kind != "ptr" or own.to.kind == "struct":
            return value
        at = self.scratch + 0x10 * (slot % 0x100)
        self.put(at, 0, 4)
        self.put(at, value, own.to.size)
        self.mixed.append((at, own.to, 0))
        return at

    def data_in(self, at, type_, data):
        """Puts a place of the program's data in a variable: its address, or a pointer to it ('data' 2)"""
        address = DATA_PLACES + self.random.next() % (PAGE - LIST - DATA_PLACES)
        self.put(at, self.listed(address, type_.to.to.size) if data == 2 else address, type_.to.size)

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
                         for own, other in pairs if own is not None and other is not None)
            self.log.append((name, said, self.seen()))
            if len(self.log) > 400:
                raise Ended
            random, M = self.random, self.module.M
            for own, index in pairs:
                parameter = type_.params[own] if own is not None else self.other[name].params[index]
                each = given[own] if own is not None else self.scratch + 0xFF0
                other = self.other[name].params[index] if index is not None else parameter
                kinds = (self.is_data(name, own) if own is not None else 0,
                         self.is_data(name, index, True) if index is not None else 0)
                if 2 in kinds:
                    self.data_in(each, parameter, kinds[0])
                if any(kinds):
                    continue
                if self.by_value(parameter, other):
                    continue
                if parameter.kind == "ptr" and parameter.to.kind != "struct":
                    if to_structure(parameter) != to_structure(other):
                        size = (to_structure(parameter) or to_structure(other)).size
                        place = self.place_in_ram(size)
                        self.put(each, place if to_structure(parameter) else self.address(place, size), parameter.to.size)
                    elif parameter.to.kind == "ptr":
                        self.put(each, self.number(parameter.to, len(self.log) + 0x40), 4)
                    elif parameter.to.kind != "void":
                        left = self.sample() | self.sample() << 8 | random.next() << 16
                        self.put(each, left & 1 if self.yes_or_no(parameter, other) else left, parameter.to.size)
            for _ in range(random.next() & 3):
                M[self.place(VARIABLES + random.next() % (DATA_PLACES - VARIABLES), 1)] = self.sample()
            self.keep_below()
            if type_.ret.kind == "void":
                return None
            if to_structure(type_.ret) != to_structure(self.other[name].ret):
                size = (to_structure(type_.ret) or to_structure(self.other[name].ret)).size
                place = self.place_in_ram(size)
                return place if to_structure(type_.ret) else self.address(place, size)
            if self.gives_data(name):
                address = DATA_PLACES + random.next() % (PAGE - LIST - DATA_PLACES)
                return self.listed(address, type_.ret.to.size) if type_.ret.kind == "ptr" else address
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
        self.tables_filled(name)
        self.log, self.left, self.bus, self.mixed = [], rounds, 0, []
        module.stack[0], type_ = len(M) - 0x40000, None
        try:
            given = [None] * len(self.program.functions[name].params)
            for slot, (index, other) in enumerate(self.pairs[name]):
                value = self.value(name, index, other, slot)
                if index is not None:
                    given[index] = value
            self.put(self.scratch + 0xFF0, 0, 4)
            if self.held is not None:
                index, held = self.held
                self.put(given[index], held, self.program.functions[name].params[index].to.size)
            value, type_ = module.space[f"own_{name}"](*given), self.program.functions[name].ret
            ended = "returned", value if value is None else self.said(value, type_) if to_structure(type_) else \
                self.said(value, type_, 1) if self.gives_data(name) else \
                self.bits(value, type_, self.other[name].ret)
        except Ended:
            ended = "its rounds are over",
        except Astray:
            return None
        except c_model.CError as error:
            ended = "stopped", str(error)
        except IndexError:
            ended = "stopped", "a place outside the memory"
        if type_ is not None and "void" in (type_.kind, self.other[name].ret.kind):
            ended = ended[0], None
        self.settle()
        # (what a variable only one version is handed holds in the end is no one's)
        for place in [self.scratch + 0xFF0] + [self.scratch + 0x10 * slot for slot, pair in enumerate(self.pairs[name])
                                               if None in pair or self.by_value(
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
    if options.only:
        changed = [name for name in changed if name in options.only]
    mine = changed[part::parts]
    if not mine:
        return 0
    versions = []
    inside = {name: run_inside(name, new, calls_of(old[name])) for name in mine}
    for folder, texts, real in ((before, old, {name: run_inside(name, old, inside[name][1])[0] for name in mine}),
                                (after, new, {name: inside[name][0] for name in mine})):
        needed = [*mine, *sorted(set().union(*real.values()) - set(mine))]
        versions.append(Version(folder, {name: texts[name] for name in needed}, options.big_endian, part, real))
    for one, other in (versions, versions[::-1]):
        one.meet(other)
        one.below = options.below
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
            if results[0] != results[1] and results[0][1] == ("stopped", UNREACHED):
                # (the first says the game never comes there: the second has to have done the same until then)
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
    parser.add_argument("--part", type=int, help=argparse.SUPPRESS)
    parser.add_argument("--big-endian", action="store_true")
    parser.add_argument("--below", nargs="+", default=[], metavar="VARIABLE=N",
                        help="variables of the work RAM (ram.VARIABLE, a byte) that never hold N or more")
    parser.add_argument("--only", nargs="+")
    options = parser.parse_args()
    places = dict(re.findall(r"^WORK_RAM_PLACE\((\w+), 0x(\w+)u\);$",
                             (options.after / "ram_places.c").read_text(encoding="ascii"), re.M))
    options.below = [(int(places[name], 16), int(most)) for name, most in (each.split("=") for each in options.below)]
    sys.setrecursionlimit(20000)
    before, after = options.before.resolve(), options.after.resolve()
    if options.part is not None:
        return 1 if compare_part(before, after, options, options.part, options.parts) else 0
    started = time.time()
    old, new = functions_of(before), functions_of(after)
    if set(old) - set(new):
        sys.exit(f"functions in the first of them only: {', '.join(sorted(set(old) - set(new))[:20])}")
    runs = [subprocess.Popen([sys.executable, __file__, *sys.argv[1:], "--part", str(part)], stdout=subprocess.PIPE,
                             stderr=subprocess.STDOUT, text=True) for part in range(options.parts)]
    failed, stopped, ran, lines, differ, astray, endless = False, 0, 0, 0, 0, 0, 0
    for run in runs:
        said = run.communicate()[0]
        match = re.search(r"part \d+: \d+ functions, (\d+) differ, (\d+) lines of (\d+) ran; (\d+) runs left out, (\d+) ",
                          said)
        if match:
            differ, ran, lines = differ + int(match[1]), ran + int(match[2]), lines + int(match[3])
            astray, endless = astray + int(match[4]), endless + int(match[5])
        if run.returncode or not match and said.strip():
            failed = True
            stopped += not match
            print(said.rstrip())
    changed = sum(old[name] != new[name] for name in old)
    if stopped:
        sys.exit(f"check_same_c: {stopped} of the {options.parts} parts did not finish ({differ} differ in the others)")
    print(f"check_same_c: {changed} functions of {len(new)} are written in two ways; {options.runs} runs of each: "
          f"{differ} differ; {100 * ran / max(lines, 1):.0f} % of their lines ran; "
          f"{astray} runs at impossible places left out, {endless} endless ones compared by their calls; {time.time() - started:.0f} s")
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main())
