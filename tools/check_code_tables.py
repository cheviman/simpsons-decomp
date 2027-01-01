# license:BSD-3-Clause
# copyright-holders:Sebastian Toyos
"""
Name:        check_code_tables.py
Description: every table of code addresses of the ROM against the switch that took its place in a C, this checkout's or an older one:
             the entries that have code in the ROM and no case in the C
Version:     1.0.0
Created:     31-12-2026
Modified:    31-12-2026
Author:      Sebastian Toyos

Usage: python tools/check_code_tables.py [--src DIR] [--symbols FILE] [--faults N]
  --src      the C to look at (src by default); its headers' enums give the cases that go by name
  --symbols  the symbols.txt that C was written with (this checkout's by default): its functions' names
  --faults   takes one case out of N tables, one each, and says how many are seen

The tables are the 'data' lines of this checkout's symbols.txt with code=0: their first and last entry were read from the code that jumps
through them. The switch of a table is the one that calls the most of its handlers, each in the case of its entry; a case is the entry, twice
the entry (the older C), or the entry of a byte without sign or of a type without its high bit. An entry of 0000 is no handler.
Exit code 1 if an entry has code and no case.

What it cannot see: an index that goes past its table, and a case that calls the right handler with something else. The tables it finds no
switch for are named: those of one or two entries, and the ones whose handlers are in another bank.
"""
import argparse
import ast
import operator
import random
import re
import sys
from bisect import bisect_right
from collections import Counter, defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path[:0] = [str(ROOT / "tools")]
import simpsons_rom  # noqa: E402

BANK = 0x2000
FIXED, FIXED_CPU, WINDOW_CPU = 0x78000, 0x8000, 0x6000
OPERATORS = {ast.Add: operator.add, ast.Sub: operator.sub, ast.Mult: operator.mul, ast.LShift: operator.lshift, ast.RShift: operator.rshift,
             ast.BitOr: operator.or_, ast.BitAnd: operator.and_, ast.BitXor: operator.xor, ast.USub: operator.neg, ast.UAdd: operator.pos,
             ast.Invert: operator.invert}
TEST_PAGES = "test_pages"               # (the test menu has fewer pages on purpose)


def functions_of(symbols):
    """{address: name} of the functions of a symbols.txt"""
    found = {}
    for line in Path(symbols).read_text(encoding="utf-8").splitlines():
        words = line.split()
        if len(words) > 2 and words[1] == "func":
            found.setdefault(int(words[0], 16), words[2])
    return found


def tables_of(symbols, program):
    """[(name, {entry: the places its address can be})] of the tables of code; an entry of 0000 has none"""
    found = []
    for line in Path(symbols).read_text(encoding="utf-8").splitlines():
        match = re.match(r"([0-9A-F]{6})\s+data\s+(\w+)\s+(.*record=2 .*code=0.*)", line)
        if not match:
            continue
        at, options = int(match[1], 16), dict(word.split("=") for word in match[3].split() if "=" in word)
        entries = {}
        for i in range(int(options.get("first", 0)), int(options["count"])):
            word = int.from_bytes(program[at + 2 * i:at + 2 * i + 2], "big")
            if word >= FIXED_CPU:
                entries[i] = [FIXED - FIXED_CPU + word]
            else:                       # (its own bank, or the other half of a window of 16 KB)
                bank = at // BANK
                entries[i] = [one * BANK + word - WINDOW_CPU for one in dict.fromkeys((bank, bank & ~1, bank | 1))] if word else []
        found.append((match[2], entries))
    return found


def number_of(text, numbers):
    """The number a constant of the C says: numbers, the names given and their sums, shifts and bits. None for anything else"""
    def said(node):
        if isinstance(node, ast.Constant) and type(node.value) is int:
            return node.value
        if isinstance(node, ast.Name):
            return numbers[node.id]
        if isinstance(node, ast.UnaryOp):
            return OPERATORS[type(node.op)](said(node.operand))
        if isinstance(node, ast.BinOp):
            return OPERATORS[type(node.op)](said(node.left), said(node.right))
        raise KeyError(type(node))

    plain = re.sub(r"\((?:u?int\d+_t)\)|(?<=[\dA-Fa-f])[uU]\b", "", text).strip()
    try:
        return said(ast.parse(plain, mode="eval").body)
    except (KeyError, SyntaxError):
        return None


def numbers_of(folder):
    """{name: value} of the enums of a C's headers"""
    found = {}
    for header in sorted(Path(folder).rglob("*.h")):
        text = re.sub(r"/\*.*?\*/", "", header.read_text(encoding="utf-8"), flags=re.S)
        for body in re.findall(r"\benum\b[^{;]*\{(.*?)\}", text, re.S):
            last = -1
            for one in filter(str.strip, body.split(",")):
                name, _, value = one.partition("=")
                last = number_of(value, found) if value.strip() else last + 1
                if last is None:
                    break               # (made of something that is no number here)
                found[name.strip()] = last
    return found


def end_of(text, at):
    """The place after the brace that closes the one at 'at'"""
    depth = 0
    for place in range(at, len(text)):
        depth += (text[place] == "{") - (text[place] == "}")
        if not depth:
            return place + 1
    raise ValueError("a brace that nothing closes")


def cases_of(inner, numbers):
    """{case: the functions its lines call} of a switch's text"""
    found, labels, open_, depth = {}, [], False, 0
    for line in inner.split("\n"):
        label = re.match(r"\s*(?:case (.+?)|default):\s*$", line) if not depth else None
        if label:
            if open_:
                labels, open_ = [], False
            labels.append(label[1])
            found[label[1]] = found[labels[0]] if len(labels) > 1 else set()
        elif line.strip():
            open_ = True
            if labels:
                found[labels[0]].update(re.findall(r"\b(\w+)\(", line))
        depth += line.count("{") - line.count("}")
    cases = {}
    for label, called in found.items():
        number = number_of(label, numbers) if label is not None else None
        if number is not None:          # (or it is an address by its name: no entry of a table)
            cases[number] = called
    return cases


def switches_of(folder):
    """[(function, what it looks at, {case: the functions called})] of a C"""
    numbers, found = numbers_of(folder), []
    for file in sorted(Path(folder).rglob("*.c")):
        if file.parent.name == "sound":
            continue
        text = file.read_text(encoding="utf-8")
        heads = [(match.start(), match[1]) for match in re.finditer(r"^\w[\w *]*?(\w+)\([^;{]*\)\n\{", text, re.M)]
        for match in re.finditer(r"\bswitch \((.*)\)\n\s*\{", text):
            before = bisect_right(heads, (match.start(), "")) - 1
            found.append((heads[before][1], match[1], cases_of(text[match.end():end_of(text, match.end() - 1) - 1], numbers)))
    return found


def case_of(entry, scale, cases):
    """The case of a table's entry, or None"""
    return next((case for case in (entry * scale, entry + 0x100, entry + 0x80)
                 if case in cases and (case == entry * scale or entry < 0 and scale == 1)), None)


def likeness(one, entries, switches):
    """How like a table a switch is: the handlers called where they should, the entries that have a case, the fewest cases besides"""
    (number, scale), count = one
    cases = switches[number][2]
    return count, sum(case_of(entry, scale, cases) is not None for entry in entries), -len(cases), -number


def compare(tables, switches, names):
    """{table: (function, what it looks at, scale, its cases)} of the tables whose switch was found"""
    calls = defaultdict(set)
    for number, (_, _, cases) in enumerate(switches):
        for case, called in cases.items():
            for name in called:
                calls[name].add((number, case))
    found = {}
    for table, entries in tables:
        agree = Counter()
        for entry, places in entries.items():
            named = {names[place] for place in places if place in names}
            for name in named | {name.removeprefix("vector_") for name in named}:
                for number, case in calls[name]:
                    for scale in (1, 2):
                        if case_of(entry, scale, switches[number][2]) == case:
                            agree[number, scale] += 1
        if agree:
            (number, scale), count = max(agree.items(), key=lambda one: likeness(one, entries, switches))
            if count > 1 or len(entries) <= 2:
                found[table] = (*switches[number][:2], scale, switches[number][2])
    return found


def missing(tables, found, names, out=frozenset()):
    """[(table, entry, its handler, function, what it looks at)] of the entries that have code and no case"""
    lack = []
    for table, entries in tables:
        if table not in found or table == TEST_PAGES:
            continue
        function, looks, scale, cases = found[table]
        for entry, places in entries.items():
            case = case_of(entry, scale, cases)
            if places and (case is None or (table, entry) in out):
                handler = next((names[place] for place in places if place in names), f"the code at {places[0]:06X}")
                lack.append((table, entry, handler, function, looks))
    return lack


def main():
    parser = argparse.ArgumentParser(description="The ROM's tables of code against a C's switches")
    parser.add_argument("--src", type=Path, default=ROOT / "src")
    parser.add_argument("--symbols", type=Path, default=ROOT / "symbols.txt")
    parser.add_argument("--rom", type=Path, default=ROOT / "rom")
    parser.add_argument("--faults", type=int, default=0)
    options = parser.parse_args()
    program = simpsons_rom.build_program(simpsons_rom.load_set(options.rom))
    names, tables, switches = functions_of(options.symbols), tables_of(ROOT / "symbols.txt", program), switches_of(options.src)
    found = compare(tables, switches, names)
    alone = [table for table, entries in tables if table not in found and entries]
    lack = missing(tables, found, names)
    entries = sum(len([one for one in entries.values() if one]) for table, entries in tables if table in found)
    print(f"{len(tables)} tables of code, {len(switches)} switches: {len(found)} tables with theirs, {entries} entries with code, "
          f"{len(lack)} of them with no case; {len(alone)} tables with no switch like them: {' '.join(alone)}")
    for table, entry, handler, function, looks in lack:
        print(f"  {table} entry {entry}: {handler}; {function} switch ({looks}) has no such case")
    if options.faults:
        chance = random.Random(options.faults)
        whole = [(table, [entry for entry, places in entries.items() if places]) for table, entries in tables
                 if table in found and table != TEST_PAGES and table not in {one[0] for one in lack}]
        out = {(table, chance.choice(some)) for table, some in chance.sample(whole, min(options.faults, len(whole)))}
        seen = out & {one[:2] for one in missing(tables, found, names, out)}
        print(f"{len(out)} cases taken out, one of a table each: {len(seen)} seen")
    return 1 if lack else 0


if __name__ == "__main__":
    sys.exit(main())
