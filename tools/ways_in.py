"""What leads to each line of the C: the conditions round it, and values of the state that meet them (for check_against_verified.py)"""
import re
from collections import defaultdict

LV = r"(?:ram|\w+)(?:(?:->|\.)\w+)+"


def split(text, operator):
    """A condition's parts at its own level"""
    out, depth, last, i = [], 0, 0, 0
    while i < len(text):
        c = text[i]
        depth += (c in "([") - (c in ")]")
        if depth == 0 and text.startswith(operator, i):
            out.append(text[last:i].strip()); i += len(operator); last = i
            continue
        i += 1
    return out + [text[last:].strip()]


def stripped(text):
    text = text.strip()
    while text.startswith("(") and text.endswith(")"):
        depth = 0
        for i, c in enumerate(text):
            depth += (c == "(") - (c == ")")
            if depth == 0:
                break
        if i != len(text) - 1:
            break
        text = text[1:-1].strip()
    return text


# what runs a script of the ROM's: its table of scripts and the bytes each command takes after its own (None: it ends there)
SCRIPTS = {
    "scripted_object": (0x3D8B5, 10, (1, 1, None, 2, 1, 6, 6, 6, 0, 1, 1, 2, 1, 1, 0, 2)),
    "story_actor": (0x3F078, 108, (2, 1, 6, 6, 6, 4, 8, 1, 4, 8, 3, 2, 0, 1, 0, 2, 2, 0, 3, 2, 2, 1, 8, 2, 3, 0, 4, 2, 5, 0, 2, 1, 3, 8, 0, 0, 2, 0)),
}


def script_places(program):
    """{whose: {command: the addresses of the ROM's scripts that have it}}, each script gone through from its start"""
    out = {}
    for whose, (table, count, lengths) in SCRIPTS.items():
        bank, found = table & ~0x1FFF, defaultdict(set)
        for n in range(count):
            at = program[table + 2 * n] << 8 | program[table + 2 * n + 1]
            while (command := program[bank + at - 0x6000]) < len(lengths) and at not in found[command]:
                found[command].add(at)
                if lengths[command] is None:
                    break
                at += 1 + lengths[command]
        out[whose] = {c: sorted(places) for c, places in found.items()}
    return out


class Function:
    """Each line's conditions: [(kind, text, what it has to be)], from the outside in; and the calls of each line"""

    def __init__(self, body, first, known):
        self.lines, self.first = body.split("\n"), first
        self.needs, self.calls, self.local, self.pointer = {}, defaultdict(list), {}, {}
        self.known = known
        self.block(0, 1, [])
        for name, value in re.findall(r"^\t+(?:[\w ]+? \*?)?(\w+) = ([^;]+);", body, re.M):
            self.local.setdefault(name, value)
        self.narrow = {name: kind for kind, name in re.findall(r"^\t+(u?int8_t) (\w+)\b", body, re.M)}

    def tabs(self, i):
        line = self.lines[i]
        return len(line) - len(line.lstrip("\t"))

    def block(self, i, level, needs):
        """The statements of one level from line i: where they end, and whether the last one goes away"""
        needs, gone = list(needs), False
        while i < len(self.lines):
            line = self.lines[i]
            if not line.strip():
                i += 1; continue
            if self.tabs(i) < level:
                return i, gone
            text = line.strip()
            while text.count("(") > text.count(")") and i + 1 < len(self.lines):
                self.note(i, needs); i += 1; text += " " + self.lines[i].strip()
            self.note(i, needs, text)
            gone = bool(re.match(r"(return|break|continue|goto|unreachable)\b", text))
            if m := re.match(r"if \((.*)\)$", text):
                before, otherwise, always = list(needs), [], True
                condition = m[1]
                i, went = self.under(i + 1, level, needs + [("if", condition, True)])
                if went:
                    otherwise.append(("if", condition, False))
                always = went
                passed = [("if", condition, False)]
                while i < len(self.lines) and self.tabs(i) == level and (e := re.match(r"else(?: if \((.*)\))?$", self.lines[i].strip())):
                    self.note(i, needs + passed)
                    here = needs + passed + ([("if", e[1], True)] if e[1] else [])
                    i, went = self.under(i + 1, level, here)
                    if e[1]:
                        if went:
                            otherwise.append(("if", e[1], False))
                        passed.append(("if", e[1], False))
                    elif went and not always:
                        otherwise = [("if", condition, True)]
                needs += otherwise
                gone = False
                continue
            if m := re.match(r"switch \((.*)\)$", text):
                i = self.switch(i + 1, level, m[1], needs); continue
            if re.match(r"(for|while) \(|do$", text):
                i, _ = self.under(i + 1, level, needs)
                if i < len(self.lines) and re.match(r"\} while|while \(.*\);", self.lines[i].strip()):
                    i += 1
                continue
            if text == "{":
                i, _ = self.block(i + 1, level + 1, needs)
                i += 1; continue
            i += 1
        return i, gone

    def under(self, i, level, needs):
        """What a condition or a loop governs: a block, or one statement"""
        if i < len(self.lines) and self.lines[i].strip() == "{":
            i, gone = self.block(i + 1, level + 1, needs)
            if i < len(self.lines) and self.lines[i].strip() == "}":
                i += 1
            return i, gone
        return self.block(i, level + 1, needs)

    def switch(self, i, level, value, needs):
        i += 1
        labels, every = [], []
        for line in self.lines[i:]:
            if len(line) - len(line.lstrip("\t")) < level:
                break
            if (m := re.match(r"\t{%d}case (.*):$" % level, line)):
                every.append(m[1])
            if line == "\t" * level + "}":
                break
        while self.lines[i] != "\t" * level + "}":
            m = re.match(r"\t{%d}(?:case (.*)|(default)):$" % level, self.lines[i])
            if m:
                labels.append(m[1]); self.note(i, needs); i += 1
                continue
            kind = ("default", value, every) if None in labels else ("case", value, list(labels))
            at = i
            i, _ = self.block(i, level + 1, needs + [kind])
            i += i == at
            labels = []
        return i + 1

    def note(self, i, needs, text=None):
        self.needs[self.first + i] = tuple(needs)
        text = text or self.lines[i]
        for m in re.finditer(r"\b(\w+)\(", text):
            if m[1] in self.known:
                depth, end = 0, m.end() - 1
                while end < len(text):
                    depth += (text[end] in "([") - (text[end] in ")]")
                    if depth == 0:
                        break
                    end += 1
                self.calls[m[1]].append((self.first + i, split(text[m.end():end], ",")))


class Ways:
    def __init__(self, source, random):
        """source: check_against_verified.Source"""
        self.s, self.r = source, random
        self.of = {n: Function(b, source.line[n] + 2, source.body) for n, b in source.body.items()}

    def pick(self, op, c, signed):
        """A value v so that v op c"""
        r = self.r
        return {"==": lambda: c, "!=": lambda: r.choice((c + 1, c - 1, 0 if c else 1)), "<": lambda: r.choice((c - 1, c - 1, c - 2, c // 2 - 1 if c > 1 else c - 1)),
                "<=": lambda: r.choice((c, c, c - 1)), ">": lambda: r.choice((c + 1, c + 1, c + 2, c * 2 + 1)), ">=": lambda: r.choice((c, c, c + 1, c * 2))}[op]()

    NOT = {"==": "!=", "!=": "==", "<": ">=", ">=": "<", ">": "<=", "<=": ">"}

    def want(self, f, text, truth, depth=0):
        """[(place expression, value, mask)] that make a condition of function f so"""
        text = stripped(text)
        if depth > 6:
            return []
        parts = split(text, "||")
        if len(parts) > 1:
            if truth:
                return self.want(f, self.r.choice(parts), True, depth + 1)
            return [w for p in parts for w in self.want(f, p, False, depth + 1)]
        parts = split(text, "&&")
        if len(parts) > 1:
            if truth:
                return [w for p in parts for w in self.want(f, p, True, depth + 1)]
            return self.want(f, self.r.choice(parts), False, depth + 1)
        if text.startswith("!") and not text.startswith("!="):
            return self.want(f, text[1:], not truth, depth + 1)
        for op in ("==", "!=", "<=", ">=", "<", ">"):
            sides = split(text, f" {op} ")
            if len(sides) == 2:
                a, b = sides
                c, d = self.s.value(a), self.s.value(b)
                if c is not None and d is None:
                    a, b, c, d = b, a, d, c
                    op = {"<": ">", ">": "<", "<=": ">=", ">=": "<="}.get(op, op)
                if not truth:
                    op = self.NOT[op]
                if d is None:       # (two values of the state: one of them set to what meets it is not known here)
                    return [("both", a, op, b)]
                return self.give(f, a, self.pick(op, d, True), depth)
        if m := re.fullmatch(r"(.+) & ([^&|]+)", text):
            mask = self.s.value(m[2])
            if mask:
                bits = [1 << i for i in range(16) if mask >> i & 1]
                return self.give(f, m[1], self.r.choice(bits) if truth else 0, depth, mask)
        return self.give(f, text, self.r.choice((1, 1, 0xFF)) if truth else 0, depth)

    @staticmethod
    def script_of(f):
        """Whose script a function runs the next command of"""
        return next((n for n in SCRIPTS if f.startswith(n)), None)

    def give(self, f, text, value, depth, mask=None):
        """[(place, value, mask)] so that an expression has a value"""
        text = stripped(text)
        text = stripped(re.sub(r"^\((?:u?int\d+_t|bool)\)\s*", "", text))
        if depth > 6:
            return []
        if m := re.fullmatch(rf"--({LV})", text):
            return [("set", m[1], value + 1, None)]
        if m := re.fullmatch(rf"\+\+({LV})", text):
            return [("set", m[1], value - 1, None)]
        if m := re.fullmatch(rf"({LV})(?:--|\+\+)?", text):
            return [("set", m[1], value, mask)]
        if (m := re.fullmatch(r"(.+) & ([^&|]+)", text)) and (k := self.s.value(m[2])) is not None:
            return self.give(f, m[1], value & k, depth + 1, k if mask is None else k & mask)
        if (m := re.fullmatch(r"(.+) ([-+]) ([^-+]+)", text)) and (k := self.s.value(m[3])) is not None and mask is None:
            return self.give(f, m[1], value - k if m[2] == "+" else value + k, depth + 1)
        if (m := re.fullmatch(r"(.+) >> ([^>]+)", text)) and (k := self.s.value(m[2])) is not None:
            return self.give(f, m[1], value << k | self.r.randrange(1 << k), depth + 1, None if mask is None else mask << k)
        if re.fullmatch(r"\w+", text):
            local = self.of[f].local.get(text)
            if local and local != text:
                return self.give(f, local, value, depth + 1, mask)
            return [("given", text, value, mask)]
        if text == "*script" and self.script_of(f):
            return [("script", self.script_of(f), value, mask)]
        if (m := re.fullmatch(r"(\w+)\((.*)\)", text)) and m[1] in self.of:
            return [("result", m[1], value, mask, m[2])]
        return []

    # ---- the conditions on one place of the state, met together ----

    CAST = re.compile(r"\((u?int(?:8|16|32)_t|bool)\)\s*")

    def python(self, text):
        """An expression of the C as one of Python: its casts as functions"""
        while m := self.CAST.search(text):
            i = m.end()
            while i < len(text) and text[i] in "-~!+":
                i += 1
            if i < len(text) and text[i] == "(":
                depth = 0
                while True:
                    depth += (text[i] == "(") - (text[i] == ")"); i += 1
                    if depth == 0:
                        break
            else:
                i = re.compile(r"[\w.>\-]*?(?=[^\w.>\-]|-[^>]|$)").match(text, i).end()
                if i < len(text) and text[i] == "(":
                    depth = 0
                    while True:
                        depth += (text[i] == "(") - (text[i] == ")"); i += 1
                        if depth == 0:
                            break
            text = f"{text[:m.start()]}_{m[1]}({text[m.end():i]}){text[i:]}"
        return re.sub(r"!(?!=)", " not ", text.replace("&&", " and ").replace("||", " or ")).replace("/", "//")

    def typed(self, f, name):
        """What a variable of one byte leaves of the value it is given"""
        kind = self.of[f].narrow.get(name)
        return f"({kind})" if kind else ""

    def whole(self, f, text, depth=0):
        """An expression of f with its variables as what they were given"""
        local = self.of[f].local
        if depth > 4:
            return text
        return re.sub(r"(?<![\w.>])([a-z]\w*)\b(?!\s*(?:\(|->|\.))", lambda m: f"({self.typed(f, m[1])}({self.whole(f, local[m[1]], depth + 1)}))"
                      if m[1] in local and local[m[1]] != m[1] and not re.search(rf"(?<![\w.>]){m[1]}\b", local[m[1]]) else m[0], text)

    def atoms(self, text, truth):
        """The conditions a condition comes to, one of the ways it can"""
        text = stripped(text)
        for op, all_of in (("||", False), ("&&", True)):
            parts = split(text, op)
            if len(parts) > 1:
                if truth == all_of:
                    return [a for p in parts for a in self.atoms(p, truth)]
                k = self.r.randrange(len(parts))        # (the ones before it do not settle it)
                return [a for p in parts[:k] for a in self.atoms(p, not truth)] * (self.r.random() < .5) + self.atoms(parts[k], truth)
        if text.startswith("!") and not text.startswith("!="):
            return self.atoms(text[1:], not truth)
        return [(text, truth)]

    def together(self, f, needs):
        """[("set", place, value, None)] that meet every condition on a place at once, and the conditions that are not on one place"""
        places, rest = defaultdict(list), []
        for need in needs:
            kind, text, wanted = need
            for text, truth in self.atoms(text, wanted) if kind == "if" else [(text, None)]:
                other = (kind, text, truth) if kind == "if" else need
                if re.search(r"(?:--|\+\+)", text):
                    rest.append(other); continue
                full = self.whole(f, text)
                found = set(re.findall(rf"(?<![\w.>])(?:AFTER\(\w+, \d+\)->\w+(?:\.\w+)*|{LV})(?!\s*\()", full))
                if len(found) != 1:
                    rest.append(other); continue
                place, = found
                code = self.python(full.replace(place, "_v"))
                if kind == "if":
                    test = (code, None, truth)
                else:
                    values = {self.s.value(w) for w in wanted if w is not None}
                    test = (code, values, True) if kind == "case" else (code, {self.s.value(w) for w in need[2] if w is not None}, False)
                try:
                    compiled = compile(code, "need", "eval")
                    eval(compiled, self.names(), {"_v": 1})
                except Exception:
                    rest.append(other); continue
                places[place].append((compiled, test[1], test[2], other, code))
        out = []
        for place, tests in places.items():
            size, signed = self.s.kind_of(place)
            if size is None:
                rest += [t[3] for t in tests]; continue
            many = 1 << 8 * size
            if size == 1:
                tried = range(256)
            else:
                near = {k + d for *_, code in tests for n in re.findall(r"\b\d\w*\b", code) if (k := self.s.value(n)) is not None for d in (-1, 0, 1)}
                near |= {k + d for *_, code in tests for n in re.findall(r"\b[A-Z]\w+(?:\(-?\w+\))?", code) if (k := self.s.value(n)) is not None for d in (-1, 0, 1)}
                near |= {k + d for t in tests for k in t[1] or () if k is not None for d in (-1, 0, 1)}
                near |= {k << 8 for k in near if 0 <= k < 256} | {-k for k in near}
                tried = [k % many for k in near] + [self.r.randrange(many) for _ in range(60)] + [self.r.randrange(256) for _ in range(30)]
            if self.parameters and place.endswith("->parameter") and "(" not in place:
                tried = [v for v in tried if v in self.parameters]
            if self.states and re.fullmatch(r"(?:object|boss|robot|goon|enemy)->state", place):
                tried = [v for v in tried if v in self.states or v & 0x7F in self.states]
            good, names = [], self.names()
            for v in tried:
                w = v - many if signed and v >= many >> 1 else v
                try:
                    for compiled, values, truth, *_ in tests:
                        got = eval(compiled, names, {"_v": w})
                        if (bool(got) if values is None else got in values) != truth:
                            break
                    else:
                        good.append(v)
                except Exception:
                    break
            if good:
                low = [v for v in good if v < 0x80] if any(t[1] for t in tests) else None
                known = self.vocabulary(f, place) if self.vocabulary and self.r.random() < .85 else ()
                out.append(("set", place, self.r.choice([v for v in low or good if v in known] or low or good), None))        # (a number of a switch, without the bit it does not look at)
            elif not (self.parameters and place.endswith("->parameter") and "(" not in place):
                rest += [t[3] for t in tests]
        return out, rest

    vocabulary = None                   # (function, place) -> the values the place has in real states
    states = None                       # the states of the handler on trial, if it goes by them
    parameters = None                   # what an object's parameter may be in the function on trial, if anything says

    def names(self):
        if not hasattr(self, "_names"):
            cast = lambda bits, signed: (lambda v: ((int(v) & (1 << bits) - 1) ^ (1 << bits - 1)) - (1 << bits - 1) if signed else int(v) & (1 << bits) - 1)
            self._names = {**self.s.constants, "__builtins__": {}, "_bool": bool, **{f"_{u}int{b}_t": cast(b, not u) for u in ("", "u") for b in (8, 16, 32)}}
        return self._names

    def line(self, f, number):
        """What a line of f needs"""
        out, rest = self.together(f, self.of[f].needs.get(number, ()))
        for kind, text, wanted in rest:
            if kind == "if":
                out += self.want(f, text, wanted)
            elif kind == "case" and wanted:
                c = self.s.value(self.r.choice(wanted))
                if c is not None:
                    v, mask = text, None
                    out += self.give(f, v, c, 0)
            elif kind == "default":
                known = {self.s.value(w) for w in wanted}
                free = [v for v in range(8) if v not in known]
                if free:
                    out += self.give(f, text, self.r.choice(free), 0)
        return out
