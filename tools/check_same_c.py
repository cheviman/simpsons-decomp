# Name:        check_same_c.py
# Description: runs each function that two versions of the game's C write in two ways, and compares what it does
# Version:     0.1.0
# Created:     29-12-2026
# Modified:    29-12-2026
# Author:      Sebastian Toyos
"""python tools/check_same_c.py BEFORE AFTER [--runs N] [--parts N] [--big-endian] [--only NAME...]

BEFORE and AFTER are two folders of the generated C (src/), each with its own headers: a change of the generator, or of
the names and types it is given, that only says the same in another way. Every function whose C differs runs in both versions (tools/c_model.py: the C itself, in
Python) from the same random work RAM, data and arguments; what it calls answers at random, the same in both. It has to
call the same functions with the same arguments, in the same order, after leaving the same bytes, and end with the same
memory and result. A loop that does not end stops after the same number of rounds: a run both leave there is compared by
its calls, and counted apart. The bus reads and writes a memory of
its own, whatever the function calls it by (mem_write8, put_tile, fill_bytes, a structure's field, a table by name): what
it is left with, and what the chips' registers were told and asked, in which order, have to be the same too.

A place one version is given as an address and the other as a pointer to a structure is the same place, and is compared by
its address.

What a variable handed over to be written held before is compared too, unless the routine that gets it never reads it: the
routine itself says so, run twice from the same place with two values there, which has to leave the same.

The random bytes are the game's kind more often than not (small numbers, FF, FE), so that the states' cases run. How
much of the changed functions' code ran is said at the end: it is a check of what ran, no proof. The parts run at the
same time, each its share of the functions.
"""
import argparse
import os
import re
import subprocess
import sys
import time
import zlib
from pathlib import Path

import c_model

ROOT = Path(__file__).resolve().parent.parent
FUNCTION = re.compile(r"^(?!typedef|extern|const |#)[A-Za-z][\w \t*()]*?\b(\w+)\)?\((?:[^;{}()]|\([^()]*\))*\)\n\{\n.*?^\}\n",
                      re.S | re.M)
ROUNDS = 3000               # a run's loops, all together
PAGE = 0x10000
TABLE = 0x400               # the bytes a table has from its place on
DATA = 0x40000              # the room for the tables one function reads
SELF = {"simpsons_shadow_at", "simpsons_shadow_address_of", "data_at", "data_record"}


class Astray(Exception):
    """A random address no pointer of the game has: a structure across the end of a memory, or among the chips' registers,
    whose order the check could not follow. The run is left out"""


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


def to_structure(type_):
    """The structure a pointer, or a pointer to one, leads to; None for a number"""
    while type_.kind == "ptr":
        type_ = type_.to
    return type_ if type_.kind == "struct" else None


class Version:
    """One version's functions, each apart from the others: what it calls is the check's"""

    def __init__(self, folder, texts, big_endian, part):
        self.log, self.left, self.random, self.bus = [], 0, None, 0
        self.held = None            # (a parameter, what the variable it points at holds as a run starts)
        table = (folder / "table.c").read_text(encoding="ascii")
        self.tables = re.findall(r"^const void \*(\w+);$", table, re.M)
        rows = re.findall(r'\{ "\w+", 0x(\w+)u, &(\w+)_data, (\d+) \}', table)
        self.elements = {name: (int(place, 16), int(size)) for place, name, size in rows}
        self.words = {name: set(re.findall(r"\w+", text)) for name, text in texts.items()}
        body = ["#include \"game.h\"", "simpsons_machine simpsons_board;", "bool simpsons_shadow_pending;",
                "uint16_t leftover_y;", *(f"const void *{name};" for name in self.tables), *texts.values()]
        path = ROOT / "build" / f"check_same_{part}_{zlib.crc32(str(folder).encode()):08X}_{os.getpid()}.c"
        path.parent.mkdir(exist_ok=True)
        path.write_text("\n".join(body), encoding="ascii")
        self.program = program = c_model.Program(
            include=[ROOT / "runtime/include", folder], unaligned=True, big_endian=big_endian, host={},
            define={"SIMPSONS_BIG_ENDIAN": int(big_endian)})
        program.add(path)
        path.unlink()
        self.outside = {name for name in program.functions
                        if name not in program.defined and name not in c_model.File.LIBRARY} | set(texts)
        for name in self.outside:
            program.host[name] = self.answer(name, program.functions[name])
        program.host.update(simpsons_shadow_at=self.structure_at, simpsons_shadow_address_of=self.address_of,
                            data_at=lambda address: self.structure_at(address, 1), data_record=self.structure_at,
                            simpsons_read=self.bus_read, simpsons_write=self.bus_write)
        program.used["tick"] = self.tick
        # (the functions' own C keeps another name: a call of one of them is the check's to answer, as any other)
        text = "\n".join(program.lines)
        for name in texts:
            text = text.replace(f"def f_{name}(", f"def own_{name}(", 1)
        program.lines = text.split("\n")
        self.module = module = Model(program, 1 << 21)
        self.ram = module.address("simpsons_board") + program.typedefs["simpsons_machine"].fields["work_ram"][0]
        self.ram_size = program.typedefs["simpsons_machine"].fields["work_ram"][1].size
        self.scratch = module.malloc(0x1000)
        self.shadow = module.malloc(PAGE + 0x400) + 0x200
        self.data = module.malloc(DATA)
        self.table_places = {name: module.address(name) for name in self.tables}
        self.watched = [(self.ram, self.ram_size), (self.scratch, 0x1000), (self.shadow - 0x200, PAGE + 0x400),
                        (module.address("leftover_y"), 2)]

    # ---- what the functions reach ----

    def tick(self):
        self.left -= 1
        if self.left < 0:
            raise Ended
        return True

    def shadow_at(self, address, size):
        address &= 0xFFFF
        return self.shadow + (address if self.program.big_endian else PAGE - size - address)

    def structure_at(self, address, size):
        if (address & 0xFFFF) + size > 0x1C00 and (address & 0xFFFF) < 0x2000:
            raise Astray
        return self.place(address, size)

    def address_of(self, pointer, size):
        if not self.shadow - 0x200 <= pointer < self.shadow + PAGE + 0x200:
            self.log.append(("no address", pointer, size))
            return pointer & 0xFFFF
        offset = pointer - self.shadow
        return (offset if self.program.big_endian else PAGE - size - offset) & 0xFFFF

    def place(self, address, size):
        """Where the 'size' bytes from 'address' are: the work RAM's, or one copy of all the rest (the board's memories
        and the program's data), which a structure, a byte's address and a table (tables_filled) all read"""
        address &= 0xFFFF
        end = address + size
        offset = address - 0x4000 if 0x4000 <= address and end <= 0x6000 else \
            0x2000 + address - 0x1840 if 0x1840 <= address and end <= 0x1900 else None
        if offset is None:
            if size > 1 and any(address < edge < end for edge in (0x1840, 0x1900, 0x4000, 0x6000, PAGE)):
                raise Astray
            return self.shadow_at(address, size)
        return self.ram + (offset if self.program.big_endian else self.ram_size - size - offset)

    def tables_filled(self, name):
        """Gives the tables the function names what the memory has at their addresses, each element in the host's order"""
        M, slot = self.module.M, self.data
        for table, (place, size) in self.elements.items():
            if table not in self.words[name]:
                continue
            address = place - 0x70000 if place >= 0x78000 else 0x6000 + place % 0x2000
            before = 0x80 - 0x80 % size
            first, end = address - before, min(address + TABLE, PAGE)
            end -= (end - first) % size
            if self.program.big_endian:
                copy = bytearray(M[self.shadow + first:self.shadow + end])
            else:
                memory = M[self.shadow + PAGE - end:self.shadow + PAGE - first][::-1]
                copy = bytearray(len(memory))
                for byte in range(size):
                    copy[byte::size] = memory[size - 1 - byte::size]
            if slot + len(copy) > self.data + DATA:
                raise SystemExit(f"{name}: more tables than the check has room for")
            M[slot:slot + len(copy)] = copy
            self.put(self.table_places[f"{table}_data"], slot + before, 4)
            slot += len(copy) + 7 & ~7

    def bus_read(self, address):
        if 0x1F80 <= address < 0x2000:      # (the ports and the chips' registers: a read may do something)
            self.bus = zlib.crc32(b"r%d" % address, self.bus)
        return self.module.M[self.place(address, 1)]

    def bus_write(self, address, value):
        if 0x1C00 <= address < 0x2000:      # (what the chips are told, in its order; the memories: what they are left with)
            self.bus = zlib.crc32(b"w%d %d" % (address, value), self.bus)
        self.module.M[self.place(address, 1)] = value

    def sample(self):
        """A byte, of the kinds the game keeps"""
        kind = self.random.next() & 7
        value = self.random.next()
        return value & 7 if kind < 4 else 0xF8 | value & 7 if kind == 4 else value & 0xFF

    def place_in_ram(self, size):
        """A pointer to a structure in the work RAM"""
        return self.ram + self.random.next() % (self.ram_size - max(size, 1))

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
        return zlib.crc32(M[self.shadow:self.shadow + PAGE], zlib.crc32(M[self.ram:self.ram + self.ram_size], self.bus))

    def address(self, pointer, size):
        """The address of a structure the version has by its pointer"""
        if self.ram <= pointer < self.ram + self.ram_size:
            offset = pointer - self.ram if self.program.big_endian else self.ram_size - size - pointer + self.ram
            return offset + 0x4000 if offset < 0x2000 else offset - 0x2000 + 0x1840
        if self.shadow - 0x200 <= pointer < self.shadow + PAGE + 0x200:
            offset = pointer - self.shadow
            return (offset if self.program.big_endian else PAGE - size - offset) & 0xFFFF
        return pointer

    def said(self, given, type_):
        """An argument as both versions can say it: a structure by its address, another pointer by what it points at (a
        local's place is each version's own)"""
        if type_.kind != "ptr":
            return given
        to, size = type_.to, type_.to.size or 1
        if to.kind == "struct":
            return self.address(given, size)
        if to.kind in ("void", "func"):
            return given
        return self.said(int.from_bytes(self.module.M[given:given + size], self.module.order), to)

    def value(self, name, index, slot):
        """The value of a parameter of 'name': a place the other version has as a pointer, by its address; 0 or 1 for a
        32-bit one, which in the game's functions is always a flag (left_caller, on_screen, action_high_bit)"""
        own, other = self.program.functions[name].params[index], self.other[name].params[index]
        if to_structure(own) == to_structure(other):
            value = self.number(own, slot)
            return value & 1 if own.kind != "ptr" and own.size == 4 else value
        size = (to_structure(own) or to_structure(other)).size
        place = self.place_in_ram(size)
        address = self.address(place, size)
        if address < 0x4000 and address + size > 0x1900 or address < 0x6000 < address + size:
            raise Astray
        value = place if to_structure(own) else address
        if own.kind != "ptr" or own.to.kind == "struct":
            return value
        at = self.scratch + 0x10 * (slot % 0x100)
        self.put(at, 0, 4)
        self.put(at, value, own.to.size)
        self.mixed.append((at, own.to))
        return at

    def settle(self):
        """Leaves the places the versions keep in two ways in one: by their addresses"""
        for at, type_ in self.mixed:
            value = int.from_bytes(self.module.M[at:at + type_.size], self.module.order)
            self.put(at, self.said(value, type_), 4)

    def answer(self, name, type_):
        """The function a call of 'name' runs: it keeps what it was given and what it found, leaves a byte or two of the
        work RAM and what its pointers point at changed, and gives a number"""
        def called(*given):
            said = tuple(self.said(each, parameter) for each, parameter in zip(given, type_.params))
            self.log.append((name, said, self.seen()))
            if len(self.log) > 400:
                raise Ended
            random, M = self.random, self.module.M
            for index, (each, parameter) in enumerate(zip(given, type_.params)):
                other = self.other[name].params[index]
                if parameter.kind == "ptr" and parameter.to.kind != "struct":
                    if to_structure(parameter) != to_structure(other):
                        size = (to_structure(parameter) or to_structure(other)).size
                        place = self.place_in_ram(size)
                        self.put(each, place if to_structure(parameter) else self.address(place, size), parameter.to.size)
                    elif parameter.to.kind == "ptr":
                        self.put(each, self.number(parameter.to, len(self.log) + 0x40), 4)
                    elif parameter.to.kind != "void":
                        self.put(each, self.sample() | self.sample() << 8 | random.next() << 16, parameter.to.size)
            for _ in range(random.next() & 3):
                M[self.ram + random.next() % self.ram_size] = self.sample()
            if type_.ret.kind == "void":
                return None
            if to_structure(type_.ret) != to_structure(self.other[name].ret):
                size = (to_structure(type_.ret) or to_structure(self.other[name].ret)).size
                place = self.place_in_ram(size)
                return place if to_structure(type_.ret) else self.address(place, size)
            return self.number(type_.ret, len(self.log))
        return called

    # ---- a run ----

    def run(self, name, seed, start, rounds=ROUNDS):
        """What a run of a function leaves: (its calls, how it ended, the memory)"""
        module, M = self.module, self.module.M
        for (place, size), image in zip(self.watched, start):
            M[place:place + size] = image
        self.random = random = Random(seed)
        self.tables_filled(name)
        self.log, self.left, self.bus, self.mixed = [], rounds, 0, []
        module.stack[0] = len(M) - 0x40000
        try:
            given = [self.value(name, index, index) for index in range(len(self.program.functions[name].params))]
            if self.held is not None:
                index, held = self.held
                self.put(given[index], held, self.program.functions[name].params[index].to.size)
            value, type_ = module.space[f"own_{name}"](*given), self.program.functions[name].ret
            ended = "returned", value if value is None else self.said(value, type_) if to_structure(type_) else value
        except Ended:
            ended = "its rounds are over",
        except Astray:
            return None
        except c_model.CError as error:
            ended = "stopped", str(error)
        except IndexError:
            ended = "stopped", "a place outside the memory"
        self.settle()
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
    return bytes(tables[random.next() & 7][random.next() & 0xFF] for _ in range(2 * PAGE + 0x400))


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
        version.other = version.program.functions
        to = version.program.functions[name].params[index].to
        kinds, ran = pool(), 0
        for number in range(max(self.options.runs, 60)):
            seed = zlib.crc32(name.encode()) + number * 7919
            start, results = images(version, kinds, seed), []
            for held in (0, 0xA5A5A5A5):
                version.held = (index, held & (1 << 8 * to.size) - 1)
                results.append(version.run(name, seed, start))
            if None in results:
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
                    if type_.kind != "ptr" or type_.to.kind in ("struct", "void", "func", "ptr") \
                            or not self(name, index):
                        return False
        return True


def compare_part(before, after, options, part, parts):
    old, new = functions_of(before), functions_of(after)
    changed = sorted(name for name in new if name in old and old[name] != new[name])
    if options.only:
        changed = [name for name in changed if name in options.only]
    mine = changed[part::parts]
    if not mine:
        return 0
    versions = [Version(folder, {name: texts[name] for name in mine}, options.big_endian, part)
                for folder, texts in ((before, old), (after, new))]
    for one, other in (versions, versions[::-1]):
        one.other = other.program.functions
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
            if results[0] != results[1] and all(result[1][0] == "its rounds are over" for result in results):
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
    parser.add_argument("--only", nargs="+")
    options = parser.parse_args()
    sys.setrecursionlimit(20000)
    before, after = options.before.resolve(), options.after.resolve()
    if options.part is not None:
        return 1 if compare_part(before, after, options, options.part, options.parts) else 0
    started = time.time()
    old, new = functions_of(before), functions_of(after)
    if set(old) != set(new):
        sys.exit(f"functions in one of them only: {', '.join(sorted(set(old) ^ set(new))[:20])}")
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
    changed = sum(old[name] != new[name] for name in new)
    if stopped:
        sys.exit(f"check_same_c: {stopped} of the {options.parts} parts did not finish ({differ} differ in the others)")
    print(f"check_same_c: {changed} functions of {len(new)} are written in two ways; {options.runs} runs of each: "
          f"{differ} differ; {100 * ran / max(lines, 1):.0f} % of their lines ran; "
          f"{astray} runs at impossible places left out, {endless} endless ones compared by their calls; {time.time() - started:.0f} s")
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main())
