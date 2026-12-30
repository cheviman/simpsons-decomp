# Name:        check_same_c.py
# Description: runs each function that two versions of the game's C write in two ways, and compares what it does
# Version:     0.1.0
# Created:     29-12-2026
# Modified:    29-12-2026
# Author:      Sebastian Toyos
"""python tools/check_same_c.py BEFORE AFTER [--runs N] [--parts N] [--big-endian] [--only NAME...]

BEFORE and AFTER are two folders of the generated C (src/) with the same headers: a change of the generator that only
says the same in another way. Every function whose C differs runs in both versions (tools/c_model.py: the C itself, in
Python) from the same random work RAM, data and arguments; what it calls answers at random, the same in both. It has to
call the same functions with the same arguments, in the same order, after leaving the same bytes, and end with the same
memory and result. A loop that does not end stops after the same number of rounds.

The random bytes are the game's kind more often than not (small numbers, FF, FE), so that the states' cases run. How
much of the changed functions' code ran is said at the end: it is a check of what ran, no proof. The parts run at the
same time, each its share of the functions.
"""
import argparse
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
SELF = {"simpsons_shadow_at", "simpsons_shadow_address_of", "data_at", "data_record"}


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


class Version:
    """One version's functions, each apart from the others: what it calls is the check's"""

    def __init__(self, folder, texts, big_endian, part):
        self.log, self.left, self.random = [], 0, None
        table = (folder / "table.c").read_text(encoding="ascii")
        self.tables = re.findall(r"^const void \*(\w+);$", table, re.M)
        body = ["#include \"game.h\"", "simpsons_machine simpsons_board;", "bool simpsons_shadow_pending;",
                "uint16_t leftover_y;", *(f"const void *{name};" for name in self.tables), *texts.values()]
        path = ROOT / "build" / f"check_same_{part}_{zlib.crc32(str(folder).encode()):08X}.c"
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
        program.host.update(simpsons_shadow_at=self.shadow_at, simpsons_shadow_address_of=self.address_of,
                            data_at=lambda address: self.data + 0x100 + (address & 0xFFFF),
                            data_record=lambda address, size: self.records + 0x100 + PAGE - size - (address & 0xFFFF))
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
        self.data = module.malloc(PAGE + 0x400)
        self.records = module.malloc(PAGE + 0x400)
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

    def address_of(self, pointer, size):
        if not self.shadow - 0x200 <= pointer < self.shadow + PAGE + 0x200:
            self.log.append(("no address", pointer, size))
            return pointer & 0xFFFF
        offset = pointer - self.shadow
        return (offset if self.program.big_endian else PAGE - size - offset) & 0xFFFF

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
        return zlib.crc32(self.module.M[self.ram:self.ram + self.ram_size])

    def answer(self, name, type_):
        """The function a call of 'name' runs: it keeps what it was given and what it found, leaves a byte or two of the
        work RAM and what its pointers point at changed, and gives a number"""
        def called(*given):
            self.log.append((name, given, self.seen()))
            if len(self.log) > 400:
                raise Ended
            random, M = self.random, self.module.M
            if name in ("simpsons_read",):
                return self.sample()
            for each, parameter in zip(given, type_.params):
                if parameter.kind == "ptr" and parameter.to.kind != "struct":
                    if parameter.to.kind == "ptr":
                        self.put(each, self.number(parameter.to, len(self.log) + 0x40), 4)
                    elif parameter.to.kind != "void":
                        self.put(each, self.sample() | self.sample() << 8 | random.next() << 16, parameter.to.size)
            for _ in range(random.next() & 3):
                M[self.ram + random.next() % self.ram_size] = self.sample()
            return None if type_.ret.kind == "void" else self.number(type_.ret, len(self.log))
        return called

    # ---- a run ----

    def run(self, name, seed, start):
        """What a run of a function leaves: (its calls, how it ended, the memory)"""
        module, M = self.module, self.module.M
        for (place, size), image in zip(self.watched, start):
            M[place:place + size] = image
        self.random = random = Random(seed)
        for each in self.table_places.values():
            self.put(each, self.data + 0x100 + (random.next() & 0x7FFF), 4)
        self.log, self.left = [], ROUNDS
        module.stack[0] = len(M) - 0x40000
        type_ = self.program.functions[name]
        given = [self.number(each, index) for index, each in enumerate(type_.params)]
        try:
            ended = "returned", module.space[f"own_{name}"](*given)
        except Ended:
            ended = "its rounds are over",
        except c_model.CError as error:
            ended = "stopped", str(error)
        except IndexError:
            ended = "stopped", "a place outside the memory"
        return self.log, ended, [bytes(M[place:place + size]) for place, size in self.watched]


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
    kinds = pool()
    for version in versions:
        for place in (version.data, version.records):
            image = kinds[0x357:0x357 + PAGE + 0x400]
            version.module.M[place:place + len(image)] = image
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
    wrong = 0
    for name in mine:
        for number in range(options.runs):
            seed = zlib.crc32(name.encode()) + number * 7919
            start = images(versions[0], kinds, seed)
            results = [version.run(name, seed, start) for version in versions]
            if results[0] != results[1]:
                wrong += 1
                calls = next((index for index, (a, b) in enumerate(zip(results[0][0], results[1][0])) if a != b), None)
                where = f"call {calls}: {results[0][0][calls]} / {results[1][0][calls]}" if calls is not None else \
                    f"{len(results[0][0])} / {len(results[1][0])} calls" if len(results[0][0]) != len(results[1][0]) else \
                    f"{results[0][1]} / {results[1][1]}" if results[0][1] != results[1][1] else "the memory it leaves"
                print(f"{name}: differs in run {number}: {where}")
                break
    lines = sum(len({n for _, _, n in code.co_lines() if n is not None and n != code.co_firstlineno}) for code in codes)
    print(f"part {part}: {len(mine)} functions, {wrong} differ, {len(ran)} lines of {lines} ran")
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
    for name in ("game.h", "ram.h", "table.c"):
        dates = re.compile(r"\*    (Created|Modified):.*")
        texts = [dates.sub("", (folder / name).read_text(encoding="ascii")) for folder in (before, after)]
        if texts[0] != texts[1]:
            sys.exit(f"{name} is not the same in both: this compares functions with the same declarations")
    old, new = functions_of(before), functions_of(after)
    if set(old) != set(new):
        sys.exit(f"functions in one of them only: {', '.join(sorted(set(old) ^ set(new))[:20])}")
    runs = [subprocess.Popen([sys.executable, __file__, *sys.argv[1:], "--part", str(part)], stdout=subprocess.PIPE,
                             stderr=subprocess.STDOUT, text=True) for part in range(options.parts)]
    failed, stopped, ran, lines, differ = False, 0, 0, 0, 0
    for run in runs:
        said = run.communicate()[0]
        match = re.search(r"part \d+: \d+ functions, (\d+) differ, (\d+) lines of (\d+) ran", said)
        if match:
            differ, ran, lines = differ + int(match[1]), ran + int(match[2]), lines + int(match[3])
        if run.returncode or not match and said.strip():
            failed = True
            stopped += not match
            print(said.rstrip())
    changed = sum(old[name] != new[name] for name in new)
    if stopped:
        sys.exit(f"check_same_c: {stopped} of the {options.parts} parts did not finish ({differ} differ in the others)")
    print(f"check_same_c: {changed} functions of {len(new)} are written in two ways; {options.runs} runs of each: "
          f"{differ} differ; {100 * ran / max(lines, 1):.0f} % of their lines ran; {time.time() - started:.0f} s")
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main())
