"""Every number the C gives to a state, a step or a phase, against the cases of the switches that choose by it. Nothing is run.

    values_given.py [--c FOLDER] [--try N]

A switch took the place of a table of code addresses, whose length is in symbols.txt (count=). Where the original's state goes past the end of
its table, into the next one, the table's length has to say so or the switch has no case for it: goon_jump_or_run leaves step 4 in a table of 4,
and the next frame goes to the first routine of the table after it. For each switch on a field or a variable (or on a parameter that every
caller gives from the same one) this takes what is put there by the functions its cases go to, and those they call: X->state = N, a call of a
function that puts its parameter there, and the ++ of a case's own function. A number with no case is said, with who gives it.

--try N takes N cases out, one at a time, of those whose number is given, and says how many this sees.
What it does not see is said at the end: the numbers read from data or worked out, and the switches on something else."""
import argparse, random, re, sys
from collections import defaultdict
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
from check_against_verified import CLEAN, ROOT, constants, functions_of, names, number

CALL = r"\b{}\(((?:[^()]|\((?:[^()]|\([^()]*\))*\))*)\)"
SWITCH = re.compile(r"\n(\t+)switch \(([^\n]*)\)\n\1\{\n(.*?)\n\1\}", re.S)


def arguments(text):
    out, depth, word = [], 0, ""
    for ch in text:
        if ch == "," and not depth:
            out.append(word.strip()); word = ""; continue
        depth += (ch == "(") - (ch == ")"); word += ch
    return out + [word.strip()]


class Given:
    def __init__(self, folder):
        folder = Path(folder)
        heads = CLEAN("\n".join(p.read_text(encoding="utf-8") for p in sorted(folder.rglob("*.h"))))
        self.constants = constants(CLEAN((ROOT / "runtime/include/game/support.h").read_text(encoding="utf-8")) + heads)
        self.body, self.parameters = {}, {}
        for p in sorted(folder.rglob("*.c")):
            if p.parent.name not in ("sound", "board"):
                for name, parameters, body, _ in functions_of(CLEAN(p.read_text(encoding="utf-8"))):
                    self.body[name], self.parameters[name] = f"\n{body}\n", names(parameters)
        self.calls = {n: {w for w in re.findall(r"\b(\w+)\(", b) if w in self.body and w != n} for n, b in self.body.items()}
        self.callers = defaultdict(set)
        for n, called in self.calls.items():
            for g in called:
                self.callers[g].add(n)
        self.setters = self.those_that_set()

    def value(self, text):
        text = re.sub(r"\b(0[xX][0-9a-fA-F]+|\d+)[uU]?\b", r"\1", text.strip()).replace("/", "//")
        try:
            return number(text, self.constants)
        except ValueError:
            return None

    def those_that_set(self):
        """The functions that put one of their parameters in a field: {function: [(field, the parameter's number)]}"""
        out = defaultdict(list)
        for n, body in self.body.items():
            for m in re.finditer(r"(?:(ram\.)|\w+->)([\w.]+) = (\w+);", body):
                if m[3] in self.parameters[n]:
                    out[n].append(((m[1] or "") + m[2], self.parameters[n].index(m[3])))
        for _ in range(3):                      # (and those that hand it to one of them)
            for g, fields in list(out.items()):
                for n in self.callers[g]:
                    for given in self.given_to(n, g):
                        for field, i in fields:
                            if i < len(given) and given[i] in self.parameters[n] and (new := (field, self.parameters[n].index(given[i]))) not in out[n]:
                                out[n].append(new)
        return out

    def given_to(self, caller, called):
        return [arguments(m[1]) for m in re.finditer(CALL.format(called), self.body[caller])]

    def reached(self, functions, but):
        seen, todo = set(), list(functions)
        while todo:
            f = todo.pop()
            if f not in seen and f != but:
                seen.add(f); todo += self.calls.get(f, ())
        return seen

    def place(self, f, text, depth=0):
        """The field or variable a value of a function comes from, or None"""
        text = re.sub(r" & 0x7F$", "", re.sub(r"^(\+\+|--)", "", text.strip()))
        if m := re.match(r"(?:(ram\.)|\w+->)([\w.]+)$", text):
            return (m[1] or "") + m[2]
        if not re.match(r"\w+$", text) or depth > 4:
            return None
        if m := re.search(rf"\b{text} = ([^;]+);", self.body[f]):
            return self.place(f, m[1], depth + 1)
        if text not in self.parameters[f]:
            return None
        i = self.parameters[f].index(text)
        found = {self.place(g, a[i], depth + 1) for g in self.callers[f] for a in self.given_to(g, f) if i < len(a)} - {None}
        return found.pop() if len(found) == 1 else None

    @staticmethod
    def written(field):
        return r"\bram\." + re.escape(field[4:]) if field.startswith("ram.") else r"\w+->" + re.escape(field)

    def gives(self, f, field):
        """What a function puts in a field: numbers, or the text of what is none"""
        out, body = set(), self.body[f]
        for m in re.finditer(rf"{self.written(field)} = ([^;=]+);", body):
            some = m[1].split("?")[1].split(":") if "?" in m[1] else [m[1]]
            out |= {t.strip() if (v := self.value(t)) is None else v for t in some}
        for g in self.calls[f]:
            for at, i in self.setters.get(g, ()):
                if at == field:
                    out |= {a[i] if (v := self.value(a[i])) is None else v for a in self.given_to(f, g) if i < len(a)}
        return out

    def goes_up(self, f, field):
        return re.search(rf"{self.written(field)}\+\+|\+\+{self.written(field)}\b", self.body[f])

    def switches(self):
        """(function, field, the bits looked at, {case: the functions it calls}), and those that switch on something else"""
        found, other = [], []
        for f, body in sorted(self.body.items()):
            for indent, what, inside in SWITCH.findall(body):
                field = self.place(f, re.sub(r"^(.*?)( & 0x7F)?$", r"\1", what))
                if not field:
                    other.append(f"{f} ({what})"); continue
                cases, labels = {}, []
                for line in inside.splitlines():
                    if m := re.match(rf"{indent}case (.*?):", line):
                        labels.append(self.value(m[1])); cases.setdefault(labels[-1], set()); continue
                    for v in labels:
                        cases[v] |= {g for g in re.findall(r"\b(\w+)\(", line) if g in self.body}
                        if re.search(rf"{self.written(field)}\+\+;", line):
                            cases[v].add(f)
                    if re.match(rf"{indent}\t(break|return)", line):
                        labels = []
                found.append((f, field, 0x7F if "0x7F" in what else 0xFF, cases))
        return found, other

    def look(self, f, field, mask, cases):
        """What is given to a switch: {number: who gives it}, and what is no number"""
        numbers, texts = defaultdict(set), set()
        for g in self.reached({g for called in cases.values() for g in called}, f) | {f}:
            for v in self.gives(g, field):
                if isinstance(v, int):
                    numbers[v & mask].add(g)
                else:
                    texts.add((field, g, v))
        for v, called in cases.items():
            for g in called:
                if v is not None and self.goes_up(g, field):
                    numbers[v + 1 & mask].add(g)
        return numbers, texts

    @staticmethod
    def without(numbers, cases, mask):
        held = {c & mask for c in cases if c is not None}
        return {v: who for v, who in numbers.items() if v not in held}


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--c", type=Path, default=ROOT / "src")
    parser.add_argument("--try", type=int, dest="tries", help="takes so many cases out, one at a time, and says how many are seen")
    o = parser.parse_args()
    given = Given(o.c)
    switches, other = given.switches()
    looked = [(s, *given.look(*s)) for s in switches]
    odd, texts = defaultdict(list), set()
    for (f, field, mask, cases), numbers, some in looked:
        texts |= some
        for v, who in given.without(numbers, cases, mask).items():
            odd[field, v, tuple(sorted(who))].append(f)
    for (field, v, who), where in sorted(odd.items()):
        print(f"{field} {v}, that {' '.join(who[:4])} gives, has no case in {len(where)}: {' '.join(where[:4])}")
    print(f"{len(switches)} switches on a field or a variable, {sum(len(n) for _, n, _ in looked)} numbers given to them; {len(odd)} with no case")
    within = defaultdict(set)
    for f, field, _, cases in switches:
        within[field] |= given.reached({g for called in cases.values() for g in called}, None) | {f}
    outside = sorted(((field, f, v) for field in within for f in set(given.body) - within[field] for v in given.gives(f, field) if v != 0), key=str)
    held = {(field, c & mask) for _, field, mask, cases in switches for c in cases if c is not None}
    wide = {field for _, field, mask, _ in switches if mask == 0x7F}
    alone = [(field, f, v) for field, f, v in outside if isinstance(v, int) and (field, v & 0x7F if field in wide else v) not in held]
    print(f"{len(outside)} are put from outside the switch's own functions (another object's field, or its start): this says which have no case in ANY "
          f"switch on that field: {len(alone)} ({'; '.join(f'{f}: {field} {v}' for field, f, v in alone)})")
    print(f"not seen here: {len(texts)} values that are no number ({'; '.join(f'{f}: {v}' for _, f, v in sorted(texts) if len(v) < 60)}); "
          f"{len(other)} switches on something else ({'; '.join(other)})")
    if o.tries:
        some = [(s, v, numbers) for s, numbers, _ in looked for v in s[3] if v is not None and v & s[2] in numbers
                and sum(c is not None and c & s[2] == v & s[2] for c in s[3]) == 1]
        random.Random(1).shuffle(some)
        seen = 0
        for (f, field, mask, cases), v, _ in some[:o.tries]:
            left = {c: called for c, called in cases.items() if c != v}
            # (its own function is no longer called from there either: what only that one gives is not seen)
            seen += v & mask in given.without(given.look(f, field, mask, left)[0], left, mask)
        every = sum(v is not None for s, *_ in looked for v in s[3])
        print(f"taken out: {min(o.tries, len(some))} cases of the {len(some)} whose number is given (of {every} in all); {seen} seen")


if __name__ == "__main__":
    main()
