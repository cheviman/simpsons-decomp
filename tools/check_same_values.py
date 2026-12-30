# Name:        check_same_values.py
# Description: takes each expression two versions of the game's C write in two ways alone, and compares what C gives for both
# Version:     0.1.0
# Created:     30-12-2026
# Modified:    30-12-2026
# Author:      Sebastian Toyos
"""python tools/check_same_values.py BEFORE AFTER [--parts N] [--tries N]

BEFORE and AFTER are two folders of the generated C whose functions have the same statements (decompiler/literals.py: numbers
without their "u", tests of bits, parentheses). Every pair of expressions that is not the same is worked out in both, by C's
rules for an int of 32 bits written here and nowhere else (casts.py's, which the change was made by, are not used), over the
limits of what it reads: each variable, field, element and result at the least and the most its type has, at 0 and around it,
and around every number the two expressions have; all of them together where they are few, and random ones of them where not.
Compared: what is stored and where, what every call and every element is given, what a condition says, which case a switch
takes, what is returned. Told too: a sum that leaves an int, or a shift C leaves undefined or to the compiler, that was not
there before.

One that differs only for values a variable cannot have (casts.py's ranges: what is put in it, plain_rules' RANGES) is counted
apart. The parts run at the same time.
"""
import argparse
import itertools
import random
import re
import runpy
import subprocess
import sys
import zlib
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path[:0] = [str(ROOT / "tools"), str(ROOT / "tools" / "core")]
sys.setrecursionlimit(20000)

from check_same_c import functions_of  # noqa: E402
from decompiler import c_text  # noqa: E402
from decompiler.leftovers import Unit  # noqa: E402
from decompiler.literals import Declared, Same  # noqa: E402  (what the C declares only: the type of each name and field)

TOP, MOST = 1 << 32, (1 << 31) - 1
COMPARED = {"<": int.__lt__, "<=": int.__le__, ">": int.__gt__, ">=": int.__ge__, "==": int.__eq__, "!=": int.__ne__}
# the runtime's macros that are no plain expression: how many low bits of each of its numbers it takes (0: the number itself)
GIVEN = {"ELEMENT": (None, 16), "AFTER": (None, 16), "ADDRESS": (None,), "ACROSS16": (None, 0), "TABLE8": (None, 32),
         "TABLE16": (None, 32), "DATA_LIST": (None, 32), "DATA_AT": (None, None)}


class Unknown(Exception):
    """An expression this check cannot work out"""


class Undefined(Exception):
    """A division by 0: no value to compare"""


class State:
    def __init__(self, values):
        self.values, self.events, self.undefined, self.compilers = dict(values), [], False, False


def key_of(node):
    """What an expression reads, by its text without parentheses and suffixes"""
    while node.kind == "paren":
        node = node.parts[0]
    if node.kind == "number":
        return str(int(node.value.rstrip("uUlL"), 0))
    return f"{node.kind}:{node.value}({','.join(map(key_of, node.parts))})" if node.parts else str(node.value)


def as_type(number, kind):
    """A number converted to a type: what a place of it holds"""
    if kind == ("bool",):
        return int(number != 0)
    if kind is None or kind[0] != "int":
        return number % TOP
    number %= 1 << kind[1]
    return number - (1 << kind[1]) if kind[2] and number >> kind[1] - 1 else number


class Version:
    """A function of one version: its expressions as functions of what they read"""

    def __init__(self, text, types):
        self.types, self.body = types, Same(Unit(text), types)
        self.trees = {}

    def kind(self, node):
        return self.body.kind(node)

    def macro(self, node):
        """What a macro stands for where it is, or None"""
        name = node.value if node.kind == "name" else node.parts[0].value if node.parts[0].kind == "name" else None
        macro = self.types.macros.get(name)
        if macro is None or name in GIVEN or name in self.body.names or (macro[0] is None) != (node.kind == "name"):
            return None
        tree = self.types.body(name)
        if tree is None:
            raise Unknown(name)
        given = dict(zip(macro[0] or (), node.parts[1:]))

        def visit(one):
            if one.kind == "name" and one.value in given:
                return c_text.Expression("paren", None, [given[one.value]], 0, 0)
            value = one.value
            if one.kind == "cast":              # (a type the macro is given)
                value = re.sub(r"\w+", lambda word: str(given[word[0]].value) if word[0] in given else word[0], value)
            return c_text.Expression(one.kind, value, [visit(part) for part in one.parts], 0, 0)
        self.held = getattr(self, "held", [])
        self.held.append(visit(tree))           # (Body.kind keeps what it knows by a node's number: they stay)
        return self.held[-1]

    # ---- an expression: a function of a State that gives (signed, number) ----

    def read(self, node, reads):
        """What a place holds"""
        kind, key = self.kind(node), key_of(node)
        if kind is None and node.kind == "name" and node.value.endswith("_data"):
            kind = "pointer", None
        if kind is None and node.kind == "name":    # (several of a type in one line)
            found = re.search(rf"^extern (\w+) [\w, ]*\b{node.value}\b[\w, ]*;", self.types.text, re.M)
            kind = found and self.types.kind(found[1])
        if kind is None:
            raise Unknown(f"the type of {key}")
        if kind[0] == "int" and kind[1] > 32 or kind[0] in ("struct", "void"):
            raise Unknown(f"{key} is {kind}")
        reads.setdefault(key, (kind, node))
        number = kind[0] in ("int", "bool")
        signed = number and (kind[0] == "bool" or kind[1] < 32 or kind[2])
        return lambda state: (signed, state.values[key])

    def place(self, node, reads):
        """What finding a place works out: the indexes and what the calls on the way are given"""
        while node.kind == "paren":
            node = node.parts[0]
        if node.kind == "member":
            return self.place(node.parts[0], reads)
        if node.kind == "name":
            macro = self.macro(node)
            return self.place(macro, reads) if macro is not None else lambda state: None
        if node.kind == "index":
            base, index = self.place(node.parts[0], reads), self.compile(node.parts[1], reads)

            def indexed(state):
                base(state)
                state.events.append(("element", index(state)[1]))
            return indexed
        if node.kind == "unary" and node.value in ("*", "&"):
            return self.place(node.parts[0], reads)
        inner = self.compile(node, reads)
        return lambda state: inner(state) and None

    def compile(self, node, reads):
        kind, mark, parts = node.kind, node.value, node.parts
        if kind == "paren":
            return self.compile(parts[0], reads)
        if kind == "number":
            number = int(mark.rstrip("uUlL"), 0)
            signed = "u" not in mark.lower() and number <= MOST
            if number >= TOP:
                raise Unknown(mark)
            return lambda state: (signed, number)
        if kind in ("name", "call"):
            macro = self.macro(node)
            if macro is not None:
                return self.compile(macro, reads)
        if kind == "name":
            if mark in self.types.constants and mark not in self.body.names:
                constant = self.types.constants[mark]
                return lambda state: (True, constant)
            if mark in ("true", "false", "NULL"):
                return lambda state: (True, int(mark == "true"))
            if mark.endswith("_ADDRESS") and self.kind(node) is None:
                self.body.names[mark] = ("int", 16, False)
            return self.read(node, reads)
        if kind == "call":
            return self.call(node, reads)
        if kind in ("member", "index") or kind == "unary" and mark == "*":
            place, value = self.place(node, reads), self.read(node, reads)

            def held(state):
                place(state)
                return value(state)
            return held
        if kind == "unary" and mark == "&":
            place, key = self.place(parts[0], reads), key_of(node)
            return lambda state: (place(state), (False, zlib.crc32(key.encode()) | 1))[1]
        if kind == "cast":
            into, inner = self.types.kind(mark), self.compile(parts[0], reads)
            if into is None and "*" not in mark or into and into[0] == "int" and into[1] > 32:
                raise Unknown(mark)
            signed = into is not None and (into[0] == "bool" or into[0] == "int" and (into[1] < 32 or into[2]))
            return lambda state: (signed, as_type(inner(state)[1], into))
        if kind == "assign" or kind in ("unary", "postfix") and mark in ("++", "--"):
            return self.assign(node, reads)
        if kind == "unary":
            return self.unary(mark, self.compile(parts[0], reads))
        if kind == "ternary":
            asked, one, other = (self.compile(part, reads) for part in parts)
            # (the type is both sides', whichever is taken)
            signed = [self.signed(part) for part in parts[1:]]

            def chosen(state):
                number = (one if asked(state)[1] else other)(state)[1]
                return all(signed), number if all(signed) else number % TOP
            return chosen
        if kind == "binary":
            if mark in ("&&", "||"):
                one, other = (self.compile(part, reads) for part in parts)
                if mark == "&&":
                    return lambda state: (True, int(bool(one(state)[1]) and bool(other(state)[1])))
                return lambda state: (True, int(bool(one(state)[1]) or bool(other(state)[1])))
            return self.binary(mark, *(self.compile(part, reads) for part in parts))
        raise Unknown(kind)

    def signed(self, node):
        """Whether what an expression gives is an int, whatever it reads"""
        reads = {}
        given = self.compile(node, reads)
        for number in (1, 2, 3, 0):
            try:
                return given(State({key: number for key in reads}))[0]
            except Undefined:
                continue
        raise Unknown("the type of a side of ?:")

    @staticmethod
    def unary(mark, inner):
        def worked(state):
            signed, number = inner(state)
            if mark == "!":
                return True, int(not number)
            if mark == "+":
                return signed, number
            number = -number if mark == "-" else ~number
            if not signed:
                return False, number % TOP
            if number > MOST:
                state.undefined = True
            return True, as_type(number, ("int", 32, True))
        return worked

    @staticmethod
    def binary(mark, left, right):
        def worked(state):
            (one_signed, one), (other_signed, other) = left(state), right(state)
            if mark in ("<<", ">>"):
                if not 0 <= other <= 31:
                    state.undefined = True
                    other %= 32
                if mark == ">>":
                    state.compilers |= one < 0
                    return one_signed, one >> other
                number = one << other
                if one_signed and not 0 <= number <= MOST:
                    state.undefined = True
                return one_signed, as_type(number, ("int", 32, one_signed))
            signed = one_signed and other_signed
            if not signed:
                one, other = one % TOP, other % TOP
            if mark in COMPARED:
                return True, int(COMPARED[mark](one, other))
            if mark in ("/", "%"):
                if other == 0:
                    raise Undefined
                size = abs(one) // abs(other)
                number = size if (one < 0) == (other < 0) else -size
                number = number if mark == "/" else one - number * other
            else:
                number = {"+": int.__add__, "-": int.__sub__, "*": int.__mul__, "&": int.__and__, "|": int.__or__,
                          "^": int.__xor__}[mark](one, other)
            if signed and not -MOST - 1 <= number <= MOST:
                state.undefined = True
            return signed, as_type(number, ("int", 32, signed))
        return worked

    def assign(self, node, reads):
        target, mark = node.parts[0], node.value
        while target.kind == "paren":
            target = target.parts[0]
        kind, key = self.kind(target), key_of(target)
        place = self.place(target, reads)
        if mark == "=":
            given, before = self.compile(node.parts[1], reads), None
        else:
            by = self.compile(node.parts[1], reads) if node.kind == "assign" else lambda state: (True, 1)
            before = self.read(target, reads)
            given = self.binary(mark[:-1] if node.kind == "assign" else mark[0], before, by)
        signed = bool(kind) and (kind[0] == "bool" or kind[0] == "int" and (kind[1] < 32 or kind[2]))
        after = node.kind == "postfix"

        def done(state):
            place(state)
            old = before(state)[1] if before and after else None
            number = as_type(given(state)[1], kind)
            state.events.append((key, number))
            state.values[key] = number
            return signed, old if after else number
        return done

    def call(self, node, reads):
        name = node.parts[0].value if node.parts[0].kind == "name" else None
        if name in GIVEN:
            takes = [("int", bits, False) if bits else bits for bits in GIVEN[name]]
        elif name in self.types.functions:
            takes = self.types.functions[name][1]
        else:
            raise Unknown(f"a call of {name}")
        args = []
        for part, into in zip(node.parts[1:], takes):
            if into is None or into and into[0] in ("pointer", "array", "struct"):
                if not (part.kind == "name" and (part.value.startswith("struct ") or part.value in c_text.TYPES)):
                    args.append((self.place(part, reads), None))
            else:
                args.append((self.compile(part, reads), into))
        gives = self.kind(node)
        value = self.read(node, reads) if gives and gives[0] in ("int", "bool", "pointer") else None

        def called(state):
            for arg, into in args:
                given = arg(state)
                if into is not None and name != "memory_at":    # (which only finds a place)
                    state.events.append((name, given[1] if into == 0 else as_type(given[1], into)))
            return value(state) if value else (True, 0)
        return called

    # ---- what a statement does with it ----

    def whole(self, statement, at, reads):
        """An expression of a statement, with what the statement takes of it"""
        kind, node = statement.kind, statement.expressions[at]
        if kind == "case":
            return None                         # (its switch has it)
        given = self.compile(node, reads)
        if kind == "expression" or kind == "for" and at == 1:
            return given
        if kind in ("if", "while", "do", "for"):
            use = bool
        elif kind == "return":
            into = self.types.kind(self.body.function.type, self.body.function.stars)
            def use(number): return as_type(number, into)
        elif kind == "declare":
            stars = [name for name in statement.names if name[2] is not None][at][1]
            into = self.types.kind(statement.type, stars)
            def use(number): return as_type(number, into)
        elif kind == "switch":
            cases = [self.compile(one, {}) for one in cases_of(statement)]
            numbers = [one(State({}))[1] for one in cases]

            def use(number):                    # (a case is of the type of what the switch is of)
                return next((at for at, one in enumerate(numbers) if one % TOP == number % TOP), None)
        else:
            raise Unknown(kind)

        def told(state):
            state.events.append((kind, use(given(state)[1])))
        return told


def cases_of(statement):
    def visit(statements):
        for inner in statements:
            if inner.kind == "case":
                yield from inner.expressions
            elif inner.kind != "switch":
                yield from visit(inner.body + inner.other)
    return list(visit(statement.body))


# ---- the comparison ----

def limits(kind, numbers, ends=None):
    """The values of a type worth a try: its ends, 0, and what is around each number of the expressions"""
    if kind[0] == "pointer":
        return [0, 0x12345678]
    low, high = (0, 1) if kind[0] == "bool" else (-(1 << kind[1] - 1), (1 << kind[1] - 1) - 1) if kind[2] else (0, (1 << kind[1]) - 1)
    if ends:
        low, high = max(low, ends[0]), min(high, ends[1])
    tried = {low, low + 1, high, high - 1, 0, 1, -1, (low + high) // 2}
    for number in numbers:
        tried |= {sign * number + step for sign in (1, -1) for step in (-1, 0, 1)}
    if kind[0] == "int" and kind[1] >= 16:
        tried |= {0x7F, 0x80, 0xFF, 0x100, 0x7FFF, 0x8000, -0x80, -0x81, -0x100}
    return sorted(value for value in tried if low <= value <= high)


def numbers_in(version, node, found):
    for one in node.walk():
        if one.kind == "number":
            found.add(int(one.value.rstrip("uUlL"), 0))
        elif one.kind in ("name", "call"):
            macro = version.macro(one)
            if macro is not None:
                numbers_in(version, macro, found)


def differs(one, other, reads, numbers, tries, chance, ranges):
    """What two expressions give that is not the same, for some values of what they read; and how many were tried"""
    keys = sorted(reads)
    sets = [limits(reads[key][0], numbers, ranges.get(key)) for key in keys]
    size = 1
    for tried in sets:
        size *= max(len(tried), 1)
    rows = itertools.product(*sets) if size <= tries else ([chance.choice(tried) for tried in sets] for _ in range(tries))
    count = 0
    for row in rows:
        values = dict(zip(keys, row))
        old, new = State(values), State(values)
        try:
            one(old)
        except Undefined:
            continue
        count += 1
        if old.undefined:
            continue
        other(new)
        what = "undefined now" if new.undefined else "the compiler's now" if new.compilers and not old.compilers \
            else f"{old.events[-1:]} and {new.events[-1:]}" if old.events != new.events else None
        if what:
            return f"{what} with {values}", count
    return None, count


def headers_of(folder, rules):
    return [*(file.read_text(encoding="utf-8") for file in rules["HEADERS"]),
            *((folder / name).read_text(encoding="ascii") for name in ("ram.h", "game.h"))]


def types_of(folder, functions, rules, ranges=None):
    """What a folder's headers and its functions declare, and the numbers of the headers' enums"""
    headers = headers_of(folder, rules)
    types = Declared(headers, {"RANGES": ranges or {}})
    types.constants, types.text = {}, "\n".join(headers)
    for body in re.findall(r"^enum\s*\{(.*?)\};", re.sub(r"/\*.*?\*/", "", "\n".join(headers), flags=re.S), re.M | re.S):
        number = -1
        for name, value in re.findall(r"(\w+)(?:\s*=\s*(-?\w+))?\s*(?:,|$)", body.strip()):
            number = int(value, 0) if value else number + 1
            types.constants[name] = number
    for text in functions.values():             # (one that only its file has is in no header)
        types.add(Unit(text).function)
    return types


def check(before, after, tries, part, parts):
    rules = runpy.run_path(str(ROOT / "tools" / "plain_rules" / "literals.py"))
    folders = [functions_of(before), functions_of(after)]
    types = [types_of(*one, rules) for one in zip((before, after), folders)]
    ranged = types_of(before, folders[0], rules, rules["RANGES"])
    chance, count, done = random.Random(part), Counter(), {}
    # (a macro with other numbers is another expression wherever it is, though the function's text is the same)
    macros = {name for name in types[0].macros if types[0].macros[name] != types[1].macros.get(name)}
    for number, name in enumerate(sorted(set(folders[0]) & set(folders[1]))):
        texts = [folder[name] for folder in folders]
        if number % parts != part or texts[0] == texts[1] and not macros & set(re.findall(r"\w+", texts[0])):
            continue
        versions = [Version(text, one) for text, one in zip(texts, types)]
        count["functions"] += 1
        tops = [list(version.body.tops()) for version in versions]
        if [(statement.kind, at) for statement, _, at in tops[0]] != [(statement.kind, at) for statement, _, at in tops[1]]:
            print(f"{name}: its statements are others")
            count["not compared"] += 1
            continue
        known = None
        for (old, top, at), (new, other, _) in zip(*tops):
            said = [text_of(top), text_of(other)]
            if old.kind == "switch":
                said = [text + "".join(map(text_of, cases_of(one))) for text, one in zip(said, (old, new))]
            if said[0] == said[1] and not macros & set(re.findall(r"\w+", said[0])):
                continue
            count["expressions"] += 1
            reads, numbers = {}, set()
            try:
                works = [version.whole(statement, at, reads) for version, statement in zip(versions, (old, new))]
                if works[0] is None:
                    continue
                for version, node in zip(versions, (top, other)):
                    numbers_in(version, node, numbers)
                same = (*said, old.kind, tuple(sorted((key, kind) for key, (kind, _) in reads.items())),
                        versions[0].body.function.type if old.kind == "return" else old.type)
                if same not in done:
                    what, tried = differs(*works, reads, numbers, tries, chance, {})
                    count["values"] += tried
                    done[same] = what
                what = done[same]
                if what:
                    known = known or Same(Unit(texts[0]), ranged)
                    ranges = {}
                    for key, (_, node) in reads.items():
                        value = known.value(node)
                        if value is not None:
                            ranges[key] = value.low, value.high
                    if differs(*works, reads, numbers, tries, chance, ranges)[0] is None:
                        count["same by the ranges"] += 1
                        print(f"ranges: {name}: {said[0]}  |  {said[1]}")
                        continue
                    count["different"] += 1
                    print(f"DIFFERS: {name}: {said[0]}  |  {said[1]}: {what}")
            except Unknown as error:
                count["not compared"] += 1
                print(f"not compared: {name}: {said[0]}: {error}")
    print("part: " + ", ".join(f"{number} {what}" for what, number in count.items()))


def text_of(node):
    from decompiler.copies import said
    return said(node)


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("before", type=Path)
    parser.add_argument("after", type=Path)
    parser.add_argument("--parts", type=int, default=1)
    parser.add_argument("--part", type=int)
    parser.add_argument("--tries", type=int, default=600)
    given = parser.parse_args()
    if given.part is not None or given.parts == 1:
        check(given.before, given.after, given.tries, given.part or 0, given.parts)
        return
    running = [subprocess.Popen([sys.executable, __file__, str(given.before), str(given.after), "--parts", str(given.parts), "--part",
                                 str(part), "--tries", str(given.tries)], stdout=subprocess.PIPE, text=True) for part in range(given.parts)]
    count = Counter()
    for process in running:
        for line in process.communicate()[0].splitlines():
            if line.startswith("part: "):
                count.update({what: int(number) for number, what in (one.split(" ", 1) for one in line[6:].split(", "))})
            else:
                print(line)
        if process.returncode:
            sys.exit(f"a part ended with {process.returncode}")
    print(", ".join(f"{count[what]} {what}" for what in ("functions", "expressions", "values", "different", "same by the ranges",
                                                         "not compared")))
    sys.exit(bool(count["different"] or count["not compared"]))


if __name__ == "__main__":
    main()
