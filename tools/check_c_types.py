"""
Name:        check_c_types.py
Description: stands in for the C compiler this machine lacks, over a whole generated program (DIR, default src): the
             types of its C (names declared, fields that exist, pointers and integers never mixed, calls and
             prototypes, names a macro of the headers would replace) and the layout of struct work_ram and of its
             records in both byte orders, against the program's own _Static_assert lines, symbols.txt and
             ram_places.c; or, where the state is a structure of C's own (struct game: decompiler/native.py), what
             state_places.c says the original's place of each thing of it is, against symbols.txt and the rules. It reads the C the decompiler writes (decompiler/c_text.py), not C in general, and it does
             not replace a compiler. Usage: python tools/check_c_types.py [DIR]
Version:     0.1.0
Created:     29-12-2026
Modified:    30-12-2026
Author:      Sebastian Toyos
"""
import re
import sys
import time
from collections import Counter
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
ROOT = TOOLS.parent
INCLUDE = ROOT / "runtime" / "include"
sys.path[:0] = [str(TOOLS / "core"), str(TOOLS)]

import data_records  # noqa: E402
import game_profile  # noqa: E402
from decompiler import c_text  # noqa: E402

# the stretches of the game's memory struct work_ram has, one after another (the profile's RAM_STRUCTURE): (start, size)
RAMS = tuple((start, end - start) for start, end in game_profile.RAM_STRUCTURE)
RAMS_SIZE = sum(size for _, size in RAMS)


def ram_offset(address):
    """Where an address is in struct work_ram, in the board's order, or None"""
    before = 0
    for start, size in RAMS:
        if start <= address < start + size:
            return before + address - start
        before += size
    return None


# ---- types ----

class Type:
    """kind: int (bits, signed, name for bool), void, null (NULL), struct (name), ptr (base), array (base, count),
    func (base: what it returns, params, None where they are not known), unknown (already reported)"""

    def __init__(self, kind, base=None, bits=0, signed=False, name=None, count=None, params=None, const=False):
        self.kind, self.base, self.bits, self.signed = kind, base, bits, signed
        self.name, self.count, self.params, self.const = name, count, params, const

    def with_const(self):
        found = Type(self.kind, self.base, self.bits, self.signed, self.name, self.count, self.params, True)
        return found

    def __str__(self):
        const = "const " if self.const else ""
        if self.kind == "int":
            return const + (self.name or f"{'' if self.signed else 'u'}int{self.bits}_t")
        if self.kind == "struct":
            return f"{const}struct {self.name}"
        if self.kind == "ptr":
            return f"{self.base} *{'const' if self.const else ''}"
        if self.kind == "array":
            return f"{self.base}[{self.count}]"
        if self.kind == "func":
            return f"function returning {self.base}"
        return const + self.kind


def pointer(base):
    return Type("ptr", base)


INT = Type("int", bits=32, signed=True)
UINT = Type("int", bits=32)
ZERO = Type("int", bits=32, signed=True, name="int")    # the literal 0, which may be a null pointer
VOID = Type("void")
NULL = Type("null")
UNKNOWN = Type("unknown")
NAMED_TYPES = {f"{sign}int{bits}_t": Type("int", bits=bits, signed=not sign)
               for sign in ("", "u") for bits in (8, 16, 32, 64)}
NAMED_TYPES.update({"int": INT, "unsigned": UINT, "char": Type("int", bits=8, signed=True, name="char"),
                    "bool": Type("int", bits=8, name="bool"), "size_t": UINT, "uintptr_t": UINT, "intptr_t": INT,
                    "void": VOID})


def same(one, other):
    """Two types a compiler takes for the same, leaving the qualifiers out"""
    if one.kind != other.kind:
        return False
    if one.kind == "int":
        return (one.bits, one.signed) == (other.bits, other.signed) and (one.name == "bool") == (other.name == "bool")
    if one.kind == "struct":
        return one.name == other.name
    if one.kind == "ptr":
        return same(one.base, other.base) and one.base.const == other.base.const
    if one.kind == "array":
        return one.count == other.count and same(one.base, other.base)
    return True


def decay(kind):
    return pointer(kind.base) if kind.kind == "array" else kind


# ---- the preprocessor, as far as the headers need it ----

class Macro:
    def __init__(self, name, params, body, where):
        self.name, self.params, self.body, self.where = name, params, body.strip(), where
        self.tree = None


def strip_comments(text):
    return re.sub(r'/\*.*?\*/|//[^\n]*|("(?:[^"\\\n]|\\.)*"|\'(?:[^\'\\\n]|\\.)*\')',
                  lambda found: found.group(1) or " " + "\n" * found.group().count("\n"), text, flags=re.S)


class Preprocessor:
    """The headers of the program for one byte order: 'code' (the active lines, pack pragmas as tokens) and 'macros'"""

    def __init__(self, folder, big_endian, report):
        self.folder, self.report = folder, report
        self.macros, self.code, self.seen = {}, [], set()
        self.predefined = {"GAME_BIG_ENDIAN": str(big_endian), "_MSC_VER": "1944"}

    def include(self, name):
        path = next((path for path in (self.folder / name, INCLUDE / name) if path.is_file()), None)
        if path is None:
            if name not in ("stdbool.h", "stddef.h", "stdint.h", "string.h"):
                self.report(name, "", "#include " + name, "no such header")
            return
        if path in self.seen:
            return
        self.seen.add(path)
        text = strip_comments(path.read_text(encoding="utf-8")).replace("\\\r\n", " ").replace("\\\n", " ")
        state = []    # [(this branch is active, one has been taken, the outer level is active)]
        for line in text.split("\n"):
            directive = re.match(r"\s*#\s*(\w+)\s*(.*)", line)
            active = not state or state[-1][0]
            if directive is None:
                if active:
                    self.code.append(line)
                continue
            word, rest = directive.group(1), directive.group(2).strip()
            if word in ("if", "ifdef", "ifndef"):
                value = active and (self.condition(rest) if word == "if" else
                                    (rest.split()[0] in self.macros or rest.split()[0] in self.predefined)
                                    == (word == "ifdef"))
                state.append((bool(value), bool(value), active))
            elif word == "elif":
                _, taken, outer = state.pop()
                value = outer and not taken and bool(self.condition(rest))
                state.append((value, taken or value, outer))
            elif word == "else":
                _, taken, outer = state.pop()
                state.append((outer and not taken, True, outer))
            elif word == "endif":
                state.pop()
            elif not active:
                continue
            elif word == "include":
                self.include(rest.strip('"<>'))
            elif word == "define":
                found = re.match(r"(\w+)(\(([^)]*)\))?\s*(.*)", rest, re.S)
                params = None if found.group(2) is None else [p.strip() for p in found.group(3).split(",") if p.strip()]
                macro = Macro(found.group(1), params, found.group(4), path.name)
                old = self.macros.get(macro.name)
                if old is not None and (old.params, old.body) != (macro.params, macro.body):
                    self.report(path.name, "", line.strip(), f"macro {macro.name} defined twice, differently")
                self.macros[macro.name] = macro
            elif word == "undef":
                self.macros.pop(rest, None)
            elif word == "pragma" and rest.startswith("pack"):
                self.code.append("__pack_push;" if "push" in rest else "__pack_pop;")

    def condition(self, text):
        def defined(found):
            return "1" if found.group(1) in self.macros or found.group(1) in self.predefined else "0"

        def value(found):
            name = found.group()
            if name in self.predefined:
                return self.predefined[name]
            macro = self.macros.get(name)
            return f"({self.condition_text(macro.body)})" if macro is not None and macro.params is None else "0"
        self.condition_text = lambda body: re.sub(r"\b[A-Za-z_]\w*\b", value, body) or "0"
        text = re.sub(r"\bdefined\s*\(?\s*(\w+)\s*\)?", defined, text)
        text = self.condition_text(text).replace("&&", " and ").replace("||", " or ")
        text = re.sub(r"!(?!=)", " not ", text)
        # (the headers are the project's own; anything but a number's expression is refused)
        text = re.sub(r"(\d)[uUlL]+\b", r"\1", text).strip()
        if not re.fullmatch(r"(?:\d|\s|and|or|not|[()+\-*<>=!&|])+", text):
            raise ValueError(f"#if not read: {text!r}")
        return eval(text, {"__builtins__": {}})


# ---- the declarations of the headers ----

class Record:
    """A struct or a union: 'members' [(name or None for an anonymous one, type, record or None)]"""

    def __init__(self, name, union, packed, where):
        self.name, self.union, self.packed, self.where = name, union, packed, where
        self.members = []


class Declarations:
    """What the headers declare: records {name: Record}, functions {name: Type}, globals {name: Type}, constants,
    typedefs, asserts [(text)]"""

    def __init__(self, unit, report):
        self.macros, self.report = unit.macros, report
        self.records, self.functions, self.globals, self.constants, self.asserts = {}, {}, {}, {}, []
        self.typedefs = dict(NAMED_TYPES)
        self.tokens = re.findall(r'"(?:[^"\\]|\\.)*"|\w+|<<|>>|->|==|!=|&&|\|\||\.\.\.|\S', "\n".join(unit.code))
        self.at, self.packed, self.anonymous = 0, 0, 0
        self.kinds = ()         # the kinds of record of the game's data (table.c's game_records)
        while self.at < len(self.tokens):
            start = self.at
            try:
                self.top()
            except (IndexError, KeyError, ValueError) as error:
                found = " ".join(self.tokens[start:start + 20])
                self.report("headers", "", found, f"a declaration not read ({error!r})")
                break

    def peek(self, ahead=0):
        return self.tokens[self.at + ahead] if self.at + ahead < len(self.tokens) else ""

    def take(self, wanted=None):
        token = self.tokens[self.at]
        if wanted is not None and token != wanted:
            raise ValueError(f"expected {wanted!r}, found {token!r}")
        self.at += 1
        return token

    def skip(self, opening, closing):
        """Past a balanced group that starts here; the tokens inside"""
        self.take(opening)
        start, depth = self.at, 1
        while depth:
            token = self.take()
            depth += (token == opening) - (token == closing)
        return self.tokens[start:self.at - 1]

    def top(self):
        token = self.peek()
        if token in ("__pack_push", "__pack_pop"):
            self.packed += 1 if token == "__pack_push" else -1
            self.at += 2
        elif token == ";":
            self.take()
        elif token == "_Static_assert":
            self.take()
            self.asserts.append(self.skip("(", ")"))
            self.take(";")
        elif token == "typedef":
            self.take()
            base = self.specifiers()
            name, kind = self.declarator(base)
            self.typedefs[name] = kind
            if base.kind == "struct" and base.name.startswith("__anon") and kind is base:
                base.name = name
                self.records[name] = self.records.pop(next(k for k, v in self.records.items() if v.name is base)
                                                      ) if False else self.records.get(name, self.last_record)
                self.records[name].name = name
            self.take(";")
        else:
            static = token == "static"
            base = self.specifiers()
            if self.peek() == ";":
                self.take()
                return
            while True:
                name, kind = self.declarator(base)
                if kind.kind == "func":
                    old = self.functions.get(name)
                    self.functions[name] = kind
                    if old is not None and signature(old) != signature(kind):
                        self.report("headers", name, signature(kind), "declared twice with different types")
                else:
                    self.globals[name] = kind
                if self.peek() == "{":
                    self.skip("{", "}")    # (a static inline function's body)
                    return
                if self.peek() == "=":
                    while self.peek() not in (";", ","):
                        self.skip("{", "}") if self.peek() == "{" else self.take()
                if self.take() == ";":
                    return
            del static

    def specifiers(self):
        const, base, words = False, None, []
        while True:
            token = self.peek()
            if token in ("const", "volatile"):
                const = const or token == "const"
                self.take()
            elif token in ("static", "inline", "extern", "_Noreturn", "__extension__", "signed"):
                self.take()
            elif token in ("__declspec", "__attribute__", "_Alignas", "WORK_RAM_RECORD", "GAME_ALIGN4"):
                self.take()
                if self.peek() == "(":
                    self.skip("(", ")")
            elif token == "GAME_NORETURN":
                self.take()
            elif token in ("struct", "union") and base is None:
                self.take()
                while self.peek() in ("WORK_RAM_RECORD", "__attribute__"):
                    self.take()
                    self.skip("(", ")")
                name = self.take() if self.peek() != "{" else None
                if self.peek() == "{":
                    record = self.body(name, token == "union")
                    if name is None:
                        self.anonymous += 1
                        name = record.name = f"__anon{self.anonymous}"
                    elif name in self.records:
                        self.report("headers", "", f"struct {name}", "defined twice")
                    self.records[name] = self.last_record = record
                base = Type("struct", name=name)
            elif token == "enum" and base is None:
                self.take()
                if self.peek() != "{":
                    self.take()
                if self.peek() == "{":
                    value = 0
                    for group in " ".join(self.skip("{", "}")).split(","):
                        name, _, given = group.partition("=")
                        if name.strip():
                            value = self.evaluate(given) if given.strip() else value
                            self.constants[name.strip()] = value
                            value += 1
                base = INT
            elif token == "unsigned" and base is None:
                self.take()
                base = UINT
                if self.peek() in ("int", "char"):
                    base = NAMED_TYPES["uint8_t"] if self.take() == "char" else UINT
            elif base is None and token in self.typedefs:
                base = self.typedefs[self.take()]
            else:
                break
        if base is None:
            raise ValueError(f"no type at {token!r}")
        return base.with_const() if const else base

    def declarator(self, base):
        """(name, type) of one declarator over 'base'"""
        kind = base
        while self.peek() in ("*", "const"):
            if self.take() == "*":
                kind = pointer(kind)
            else:
                kind = kind.with_const()
        nested = False
        if self.peek() == "(":    # (*name)(params)
            self.take()
            self.take("*")
            name = self.take()
            self.take(")")
            nested = True
        else:
            name = self.take() if re.match(r"[A-Za-z_]", self.peek()) else None
            if name == "BOARD_ORIGINAL":
                name = f"original_{self.skip('(', ')')[0]}"
        sizes = []
        while True:
            if self.peek() == "[":
                text = " ".join(self.skip("[", "]"))
                sizes.append(self.evaluate(text) if text else None)
            elif self.peek() == "(":
                self.take()
                params = []
                while self.peek() != ")":
                    if self.peek() == "...":
                        self.take()
                        params = None
                        break
                    _, param = self.declarator(self.specifiers())
                    if param.kind != "void":
                        params.append(decay(param))
                    if self.peek() == ",":
                        self.take()
                self.take(")")
                kind = Type("func", kind, params=params)
                if nested:
                    kind = pointer(kind)
            elif self.peek() in ("__attribute__",):
                self.take()
                self.skip("(", ")")
            else:
                break
        for size in reversed(sizes):
            kind = Type("array", kind, count=size)
        return name, kind

    def body(self, name, union):
        record = Record(name, union, self.packed > 0, "headers")
        self.take("{")
        while self.peek() != "}":
            if self.peek() in ("__pack_push", "__pack_pop"):
                self.packed += 1 if self.peek() == "__pack_push" else -1
                self.at += 2
                continue
            base = self.specifiers()
            inner = self.records.get(base.name) if base.kind == "struct" and base.name.startswith("__anon") else None
            if self.peek() == ";":
                self.take()
                record.members.append((None, base, inner))
                continue
            while True:
                member, kind = self.declarator(base)
                record.members.append((member, kind, inner))
                if self.take() == ";":
                    break
        self.take("}")
        return record

    def evaluate(self, text, seen=()):
        """The value of a constant expression of the headers"""
        def value(found):
            name = found.group()
            if name in self.constants:
                return str(self.constants[name])
            macro = self.macros.get(name)
            if macro is None or macro.params is not None or name in seen:
                raise ValueError(f"{name} is no constant")
            return f"({self.evaluate(macro.body, seen + (name,))})"

        def expanded(found):
            """A macro that takes something, with what it is given"""
            macro = self.macros.get(found.group(1))
            if macro is None or macro.params is None:
                return found.group()
            given = dict(zip(macro.params, found.group(2).split(",")))
            return "(" + re.sub(r"\b[A-Za-z_]\w*\b", lambda name: f"({given.get(name.group(), name.group())})", macro.body) + ")"
        text = re.sub(r"\b([A-Za-z_]\w*)\(([^()]*)\)", expanded, str(text))
        text = re.sub(r"\b(0[xX][0-9A-Fa-f]+|\d+)[uUlL]*\b", lambda found: str(int(found.group(1), 0)), str(text))
        text = re.sub(r"\b[A-Za-z_]\w*\b", value, text)
        if not re.fullmatch(r"[\d\s()+\-*/%<>&|^~]+", text):
            raise ValueError(f"no constant expression: {text!r}")
        # (only digits and operators are left: the fullmatch above)
        return int(eval(text.replace("/", "//"), {"__builtins__": {}}))


def signature(kind):
    params = "?" if kind.params is None else ", ".join(str(p) for p in kind.params) or "void"
    return f"{kind.base} ({params})"


# ---- reading the program's C ----

class Reader(c_text.Reader):
    """c_text's, plus what it does not read: a function that returns a pointer ("struct object *name("), and in the
    headers' macros casts to types it has no name for"""

    def cast_type(self):
        if self.peek() == "(" and self.peek(1) in ("uintptr_t", "intptr_t", "char", "__typeof__"):
            self.take()
            words = []
            while self.peek() != ")":
                words.append(self.take()[1])
            self.take()
            return " ".join(words)
        return super().cast_type()

    def function(self):
        node = c_text.Function()
        node.start = self.tokens[self.at][2]
        words = [self.type_words()]
        while self.peek() == "*":
            words.append(self.take()[1])
        node.type = " ".join(words)
        node.name = self.take()[1]
        if re.fullmatch(r"[A-Z]+_ORIGINAL", node.name):
            self.take("(")
            node.name = f"{node.name}({self.take()[1]})"
            self.take(")")
        self.take("(")
        while self.peek() != ")":
            start = self.tokens[self.at][2]
            kind, stars = self.type_words(), 0
            while self.peek() == "*":
                self.take()
                stars += 1
            if kind == "void" and not stars:
                break
            name = self.take()
            node.params.append((kind, stars, name[1], start, name[3]))
            if self.peek() == ",":
                self.take()
        self.take(")")
        if self.peek() == ";":
            self.take()
        else:
            node.body = self.block()
        node.end = self.tokens[self.at - 1][3]
        return node


def parse_functions(text):
    reader = Reader(text)
    found = []
    while reader.at < len(reader.tokens):
        found.append(reader.function())
    return found


# ---- the types of the C ----

class Scope(dict):
    def __init__(self, outer=None):
        super().__init__()
        self.outer = outer

    def find(self, name):
        scope = self
        while scope is not None:
            if name in scope:
                return scope[name]
            scope = scope.outer
        return None


class Checker:
    def __init__(self, declarations, report):
        self.d, self.report_to, self.macros = declarations, report, declarations.macros
        self.where, self.text, self.node_text = ("", ""), "", ""
        self.macro_types, self.expanding, self.in_macro = {}, set(), 0

    def report(self, node, reason):
        # (in a macro's body, what is shown is the program's text that uses it)
        text = self.node_text if node is None or self.in_macro else self.text[node.start:node.end]
        self.report_to(*self.where, " ".join(text.split())[:160], reason)

    def type_from_words(self, words, stars=0):
        """The type of a declaration's words ("const struct player", with "*"s) and 'stars' more"""
        parts, const, kind, at = words.split(), False, None, 0
        while at < len(parts):
            word = parts[at]
            if word == "const" and kind is None:
                const = True
            elif word == "const":
                kind = kind.with_const()
            elif word == "struct":
                at += 1
                if parts[at] not in self.d.records:
                    self.report(None, f"no struct {parts[at]}")
                kind = Type("struct", name=parts[at])
            elif word == "*":
                kind = pointer(kind.with_const() if const else kind)
                const = False
            elif word != "static":
                kind = self.d.typedefs.get(word)
                if kind is None:
                    self.report(None, f"no type {word}")
                    return UNKNOWN
            at += 1
        if const:
            kind = kind.with_const()
        for _ in range(stars):
            kind = pointer(kind)
        return kind

    # ---- conversions ----

    def convert(self, wanted, found, node, what):
        """Reports a value of type 'found' that does not go where a 'wanted' does"""
        found = decay(found)
        if wanted.kind == "unknown" or found.kind == "unknown":
            return
        if wanted.kind == "int":
            if found.kind != "int":
                self.report(node, f"{what}: {found} to the integer {wanted}")
            elif wanted.name != "bool" and found.bits > 32 > wanted.bits:
                self.report(node, f"{what}: {found} cut to {wanted}")
        elif wanted.kind == "ptr":
            if found.kind == "null" or found is ZERO:
                return
            if found.kind != "ptr":
                self.report(node, f"{what}: {found} to the pointer {wanted}")
                return
            one, other = wanted.base, found.base
            if other.const and not one.const:
                self.report(node, f"{what}: {found} to {wanted} discards const")
            if one.kind != "void" and other.kind != "void" and not same(one, other):
                self.report(node, f"{what}: {found} to {wanted}")
        elif wanted.kind == "struct":
            if found.kind != "struct" or found.name != wanted.name:
                self.report(node, f"{what}: {found} to {wanted}")
        else:
            self.report(node, f"{what}: nothing can be given to a {wanted}")

    def is_data(self, kind):
        """A pointer to the program's data, whose records follow one another as the C has them: those of the memory, in the
        order of the board, do not (AFTER)"""
        kind = decay(kind)
        if kind.kind == "ptr" and kind.base.kind == "ptr":
            return self.is_data(kind.base)      # (a table of pointers to them)
        if kind.kind == "ptr" and kind.base.kind == "int" and "game" in self.d.native:      # (the state's arrays are C's)
            return True
        if kind.kind == "ptr" and kind.base.kind == "struct" and kind.base.name in self.d.native:
            return True                         # (the state's own: decompiler/native.py)
        return kind.kind == "ptr" and kind.base.const and (kind.base.kind == "int" or kind.base.kind == "struct" and any(
            kind.base.name in kinds for kinds in (data_records.RECORDS, data_records.BYTES, self.d.kinds)))

    def number(self, kind, node, what):
        kind = decay(kind)
        if kind.kind not in ("int", "unknown"):
            self.report(node, f"{what} on {'a pointer' if kind.kind in ('ptr', 'null') else str(kind)} ({kind})")
            return False
        return True

    # ---- expressions: (type, lvalue) ----

    def expression(self, node, scope, macro=False):
        """'macro': the node is a header macro's body, where casts make the pointers"""
        kind = node.kind
        if kind == "name":
            return self.name(node, scope)
        if kind == "number":
            return (ZERO if node.value.rstrip("uUlL") in ("0", "0x0") else
                    UINT if "u" in node.value.lower() else INT), False
        if kind == "text" and node.value.startswith("'"):    # (a letter)
            return INT, False
        if kind == "text":
            return pointer(NAMED_TYPES["char"].with_const()), False
        if kind == "paren":
            return self.expression(node.parts[0], scope, macro)
        if kind == "call":
            return self.call(node, scope, macro)
        if kind == "member":
            base, lvalue = self.expression(node.parts[0], scope, macro)
            mark, field = ("->", node.value[2:]) if node.value.startswith("->") else (".", node.value[1:])
            if mark == "->":
                base = decay(base)
                if base.kind != "ptr" or base.base.kind != "struct":
                    if base.kind != "unknown":
                        self.report(node, f"'->' on {base}, no pointer to a structure")
                    return UNKNOWN, True
                base, lvalue = base.base, True
            if base.kind != "struct":
                if base.kind != "unknown":
                    self.report(node, f"'.' on {base}, no structure")
                return UNKNOWN, True
            found = self.fields(base.name).get(field)
            if found is None:
                self.report(node, f"struct {base.name} has no member {field}")
                return UNKNOWN, True
            macro_of = self.macros.get(field)
            if macro_of is not None and macro_of.params is None:
                self.report(node, f"the field {field} is a macro of {macro_of.where}")
            return (found.with_const() if base.const else found), lvalue
        if kind == "index":
            base, _ = self.expression(node.parts[0], scope, macro)
            self.number(self.expression(node.parts[1], scope, macro)[0], node, "an index")
            if base.kind == "ptr" and base.base.kind == "struct" and node.parts[0].kind == "name" \
                    and scope.find(node.parts[0].value) is not None and not self.is_data(base):
                self.report(node, "arithmetic ([]) on a record's pointer")
            base = decay(base)
            if base.kind != "ptr":
                if base.kind != "unknown":
                    self.report(node, f"[] on {base}")
                return UNKNOWN, True
            return base.base, True
        if kind == "unary":
            operand, lvalue = self.expression(node.parts[0], scope, macro)
            if node.value == "&":
                if not lvalue and operand.kind != "func":
                    self.report(node, "& of what is no lvalue")
                return pointer(operand), False
            if node.value == "*":
                operand = decay(operand)
                if operand.kind != "ptr" or operand.base.kind == "void":
                    if operand.kind != "unknown":
                        self.report(node, f"* on {operand}")
                    return UNKNOWN, True
                return operand.base, True
            if node.value in ("++", "--"):
                if not self.is_data(operand):
                    self.number(operand, node, node.value)
                self.assignable(operand, lvalue, node)
                return operand, False
            self.number(operand, node, f"'{node.value}'")
            return INT, False
        if kind == "postfix":
            operand, lvalue = self.expression(node.parts[0], scope, macro)
            if not self.is_data(operand):
                self.number(operand, node, node.value)
            self.assignable(operand, lvalue, node)
            return operand, False
        if kind == "cast":
            operand, _ = self.expression(node.parts[0], scope, macro)
            wanted = self.type_from_words(node.value.replace("*", " * "))
            # (in a macro, casts make its pointers; a pointer it is given and takes as a number is a mistake)
            if macro and wanted.kind == "int" and decay(operand).kind == "ptr":
                self.report(node, f"a cast of {decay(operand)} to {wanted}")
            if not macro:
                operand = decay(operand)
                if operand.kind in ("ptr", "null", "struct"):
                    self.report(node, f"a cast of {operand}")
                if wanted.kind == "ptr":
                    self.report(node, f"a cast to {wanted}")
            return wanted, False
        if kind == "binary":
            one = self.expression(node.parts[0], scope, macro)[0]
            other = self.expression(node.parts[1], scope, macro)[0]
            if node.value in ("==", "!="):
                one, other = decay(one), decay(other)
                if "unknown" not in (one.kind, other.kind):
                    pointing = [side.kind in ("ptr", "null") for side in (one, other)]
                    if all(pointing):
                        if one.kind == other.kind == "ptr" and not same(one.base, other.base):
                            self.report(node, f"compares {one} with {other}")
                    elif any(pointing):
                        rest = other if pointing[0] else one
                        if rest is not ZERO:
                            self.report(node, f"compares a pointer with {rest}")
                    else:
                        self.number(one, node, node.value)
                        self.number(other, node, node.value)
                return INT, False
            if node.value == "-" and self.is_data(one) and self.is_data(other) and \
                    str(decay(one).base).replace("const ", "") == str(decay(other).base).replace("const ", ""):
                return INT, False
            if node.value in ("+", "-") and self.is_data(one) and decay(other).kind == "int":
                return decay(one), False
            self.number(one, node, f"'{node.value}'")
            self.number(other, node, f"'{node.value}'")
            if node.value in ("<", ">", "<=", ">=", "&&", "||"):
                return INT, False
            wide = max((one, other), key=lambda side: side.bits)
            return (wide if wide.bits > 32 else
                    UINT if any(side.bits == 32 and not side.signed for side in (one, other)) else INT), False
        if kind == "ternary":
            self.number(self.expression(node.parts[0], scope, macro)[0], node, "a condition of ?:")
            one = decay(self.expression(node.parts[1], scope, macro)[0])
            other = decay(self.expression(node.parts[2], scope, macro)[0])
            if one.kind == "ptr":
                self.convert(one, other, node, "a side of ?:")
                return one, False
            if other.kind == "ptr":
                self.convert(other, one, node, "a side of ?:")
                return other, False
            if "unknown" in (one.kind, other.kind):
                return UNKNOWN, False
            if one.kind != other.kind:
                self.report(node, f"the sides of ?: are {one} and {other}")
            return (INT if one.kind == "int" else one), False
        if kind == "assign":
            left, lvalue = self.expression(node.parts[0], scope, macro)
            right = self.expression(node.parts[1], scope, macro)[0]
            self.assignable(left, lvalue, node)
            if node.value == "=":
                self.convert(left, right, node, "assignment")
            else:
                if not (node.value in ("+=", "-=") and self.is_data(left)):
                    self.number(left, node, node.value)
                self.number(right, node, node.value)
            return left, False
        self.report(node, f"an expression not known: {kind}")
        return UNKNOWN, False

    def assignable(self, kind, lvalue, node):
        if kind.kind == "unknown":
            return
        if not lvalue:
            self.report(node, "assigns to what is no lvalue")
        elif kind.kind == "array":
            self.report(node, "assigns to an array")
        elif kind.const:
            self.report(node, "assigns to a const")

    def fields(self, name):
        """{member: type} of a record, the anonymous ones' members with them"""
        record = self.d.records.get(name)
        return {} if record is None else members_of(record)

    def name(self, node, scope):
        name = node.value
        macro = self.macros.get(name)
        if macro is not None and macro.params is None:
            return self.object_macro(macro, node)
        local = scope.find(name)
        if local is not None:
            return local, True
        if name in self.d.globals:
            return self.d.globals[name], True
        if name in self.d.functions:
            return self.d.functions[name], False
        if name in self.d.constants:
            return INT, False
        if name == "NULL":
            return NULL, False
        if name in ("true", "false"):
            return INT, False
        self.report(node, f"{name} is not declared")
        return UNKNOWN, True

    def object_macro(self, macro, node):
        if macro.name not in self.macro_types:
            if macro.name in self.expanding:
                return UNKNOWN, True
            self.expanding.add(macro.name)
            self.macro_types[macro.name] = self.body(macro, Scope(), node)
            self.expanding.discard(macro.name)
        return self.macro_types[macro.name]

    def body(self, macro, scope, node):
        """The type of a macro's body, its parameters in 'scope'"""
        if macro.tree is None:
            text = re.sub(r"\bsizeof\s*\((?:[^()]|\((?:[^()]|\([^()]*\))*\))*\)", "1u", macro.body)
            try:
                reader = Reader(text)
                macro.tree = text, reader.expression()
                if reader.at != len(reader.tokens):
                    raise c_text.CTextError("more than one expression")
            except (c_text.CTextError, IndexError) as error:
                self.report(node, f"the macro {macro.name} is no expression this reads: {error}")
                return UNKNOWN, True
        text, tree = macro.tree
        kept, kept_text = self.text, self.node_text
        if not self.in_macro:
            self.node_text = " ".join((kept[node.start:node.end] + "  [" + macro.name + "]").split())
        self.text = text
        self.in_macro += 1
        found = self.expression(tree, scope, True)
        self.in_macro -= 1
        self.text, self.node_text = kept, kept_text
        return found

    def call(self, node, scope, macro_body):
        head, args = node.parts[0], node.parts[1:]
        name = head.value if head.kind == "name" else None
        macro = self.macros.get(name)

        def arg(at):
            return self.expression(args[at], scope, macro_body)

        def count(wanted):
            if len(args) != wanted:
                self.report(node, f"{name} takes {wanted} arguments, not {len(args)}")
                return False
            return True
        width = re.fullmatch(r"(?:RAM|AS|AT)(8|16|32)(S?)", name or "")
        if name == "ADDRESS" and macro is not None:
            if count(1):
                found = arg(0)[0]
                if found.kind != "ptr" or found.base.kind == "void":
                    self.report(node, f"ADDRESS of {found}, no pointer")
            return NAMED_TYPES["uint16_t"], False
        if name == "AFTER" and macro is not None:
            if not count(2):
                return UNKNOWN, False
            found = arg(0)[0]
            self.number(arg(1)[0], node, "AFTER's count")
            if found.kind != "ptr" or found.base.kind != "struct":
                self.report(node, f"AFTER of {found}, no pointer to a record")
                return UNKNOWN, False
            return found, False
        if name == "ELEMENT" and macro is not None:
            if not count(2):
                return UNKNOWN, True
            found = arg(0)[0]
            self.number(arg(1)[0], node, "ELEMENT's index")
            if found.kind != "array":
                self.report(node, f"ELEMENT of {found}, no array")
                return UNKNOWN, True
            return found.base, True
        if name == "ACROSS16" and macro is not None:
            if count(2):
                if not arg(0)[1]:
                    self.report(node, "ACROSS16 of what is no lvalue")
                self.number(arg(1)[0], node, "ACROSS16's byte")
            return NAMED_TYPES["uint16_t"], True
        if width is not None and (macro is not None or name.startswith("RAM")) and name not in self.d.functions:
            if count(2 if name.startswith("AT") else 1):
                if name.startswith("RAM"):
                    self.number(arg(0)[0], node, f"{name}'s address")
                elif not arg(0)[1]:
                    self.report(node, f"{name} of what is no lvalue")
            return NAMED_TYPES[f"{'' if width.group(2) else 'u'}int{width.group(1)}_t"], True
        if name == "ram" and (macro is None or macro.params is not None) and name not in self.d.functions:
            if count(2):
                self.number(arg(0)[0], node, "ram()'s address")
                self.number(arg(1)[0], node, "ram()'s size")
            return pointer(VOID), False
        if name == "unreachable":
            count(0)
            return VOID, False
        if name == "sizeof":
            if count(1):
                arg(0)
            return UINT, False
        if name == "memcpy" and name not in self.d.functions:
            if count(3):
                for at in (0, 1):
                    if decay(arg(at)[0]).kind != "ptr":
                        self.report(node, f"memcpy with {arg(at)[0]}, no pointer")
                self.number(arg(2)[0], node, "memcpy's size")
            return VOID, False
        if name == "memset" and name not in self.d.functions:
            if count(3):
                self.cleared(node, args, arg, scope)
            return VOID, False
        if name in ("ADDRESS", "AFTER") and macro is not None and args:
            found = decay(arg(0)[0])
            if found.kind == "ptr" and found.base.kind == "struct" and found.base.name in self.d.native:
                self.report(node, f"{name} of a record the state has as C does, which has no place in the memory")
        if name == "CLEAR_FROM" and macro is not None:
            if count(2) and decay(arg(0)[0]).kind == "ptr":
                self.field_of(node, decay(arg(0)[0]).base, args[1])
            return VOID, False
        if name in ("CLEAR_FIELDS", "COPY_FIELDS") and macro is not None:
            if count(len(macro.params)):
                records = [arg(at)[0] for at in range(len(args) - 2)]
                for at, found in enumerate(records):
                    if found.kind != "ptr" or found.base.kind != "struct" or str(found.base) != str(records[0].base):
                        self.report(node, f"{name} of {found}, no pointer to a record, or to one of another kind")
                    elif at == 0 and found.base.const:
                        self.report(node, f"{name} writes a const record")
                    else:
                        for field in args[-2:]:
                            self.field_of(node, found.base, field)
            return VOID, False
        if macro is not None and macro.params is not None:
            if not count(len(macro.params)) or macro.name in self.expanding:
                return UNKNOWN, False
            inner = Scope()
            for param, value in zip(macro.params, args):
                inner[param] = self.expression(value, scope, macro_body)[0]
            self.expanding.add(macro.name)
            found = self.body(macro, inner, node)
            self.expanding.discard(macro.name)
            return found
        found = self.expression(head, scope, macro_body)[0]
        if found.kind == "ptr" and found.base.kind == "func":
            found = found.base
        if found.kind != "func":
            if found.kind != "unknown":
                self.report(node, f"calls {found}, no function")
            for value in args:
                self.expression(value, scope, macro_body)
            return UNKNOWN, False
        given = [self.expression(value, scope, macro_body)[0] for value in args]
        if found.params is not None:
            if len(given) != len(found.params):
                self.report(node, f"{name} takes {len(found.params)} arguments, not {len(given)}")
            for number, (wanted, value) in enumerate(zip(found.params, given), 1):
                self.convert(wanted, value, node, f"argument {number} of {name}")
        return found.base, False

    def cleared(self, node, args, arg, scope):
        """memset(what, a byte, sizeof what): the size is of what is cleared, all of it"""
        place = arg(0)[0]
        self.number(arg(1)[0], node, "memset's byte")
        self.number(arg(2)[0], node, "memset's size")
        whole = place if place.kind == "array" else place.base if place.kind == "ptr" else None
        if whole is None or whole.const:
            self.report(node, f"memset of {place}")
        elif args[2].kind == "call" and args[2].parts[0].value == "sizeof":
            kind = self.expression(args[2].parts[1], scope, False)[0]
            if str(kind) != str(whole):
                self.report(node, f"memset of {whole} with the size of {kind}")

    def field_of(self, node, record, field):
        """The type of a record's field, said as a.b"""
        if field.kind == "member" and field.value.startswith("."):
            record, name = self.field_of(node, record, field.parts[0]), field.value[1:]
        else:
            name = field.value
        found = self.fields(record.name).get(name) if record.kind == "struct" else None
        if found is None and record.kind != "unknown":
            self.report(node, f"{record} has no member {name}")
        return found or UNKNOWN

    # ---- statements ----

    def function(self, function, kind):
        scope = Scope()
        for (words, stars, name, _, _), param in zip(function.params, kind.params):
            self.declared_name(name, scope)
            if param.kind == "struct":
                self.report(None, f"the parameter {name} is a structure by value (a missing '*'?)")
            scope[name] = param
        self.labels = {s.value for top in function.body for s in top.walk()
                       if s.kind == "jump" and s.value not in (None, "break", "continue", "goto", ";")}
        for statement in function.body:
            self.statement(statement, scope, kind.base, ())

    def declared_name(self, name, scope):
        macro = self.macros.get(name)
        if macro is not None and macro.params is None or name in ("NULL", "true", "false"):
            self.report(None, f"{name} is declared, and is a macro"
                              + (f" of {macro.where}" if macro is not None else ""))
        if name in scope:
            self.report(None, f"{name} is declared twice in one scope")

    def condition(self, node, scope, what):
        self.number(self.expression(node, scope)[0], node, what)

    def statement(self, statement, scope, result, inside):
        """'inside': the loops and switches it is in, a switch as the set of its cases' values"""
        kind = statement.kind
        self.node_text = " ".join(self.text[statement.start:statement.end].split())[:160]
        if kind == "declare":
            for name, stars, value in statement.names:
                declared = self.type_from_words(statement.type, stars)
                self.declared_name(name, scope)
                outer = scope.find(name)
                if name not in scope and outer is not None and not same(outer, declared):
                    self.report(None, f"{name} hides another of another type")
                if declared.kind == "void":
                    self.report(None, f"{name} is declared as {declared} (a missing '*'?)")
                if value is not None:
                    scope[name] = declared
                    self.convert(declared, self.expression(value, scope)[0], value, f"the initial value of {name}")
                scope[name] = declared
            return
        if kind == "expression":
            for node in statement.expressions:
                self.expression(node, scope)
        elif kind == "block":
            inner = Scope(scope)
            for child in statement.body:
                self.statement(child, inner, result, inside)
        elif kind in ("if", "while", "do"):
            self.condition(statement.expressions[0], scope, f"the condition of {kind}")
            after = inside if kind == "if" else inside + ("loop",)
            for child in statement.body + statement.other:
                self.statement(child, Scope(scope), result, after)
        elif kind == "for":
            inner = Scope(scope)
            for child in statement.other:
                self.statement(child, inner, result, inside)
            if len(statement.expressions) == 2:
                self.condition(statement.expressions[0], inner, "the condition of for")
                self.expression(statement.expressions[1], inner)
            else:
                for node in statement.expressions:
                    self.expression(node, inner)
            for child in statement.body:
                self.statement(child, Scope(inner), result, inside + ("loop",))
        elif kind == "switch":
            self.condition(statement.expressions[0], scope, "switch")
            for child in statement.body:
                self.statement(child, Scope(scope), result, inside + (set(),))
        elif kind == "case":
            cases = next((level for level in reversed(inside) if level != "loop"), None)
            if cases is None:
                self.report(None, "a case outside a switch")
                return
            value = "default"
            if statement.expressions:
                node = statement.expressions[0]
                self.number(self.expression(node, scope)[0], node, "case")
                try:
                    value = self.d.evaluate(self.text[node.start:node.end].replace("(uint8_t)", "")
                                            .replace("(uint16_t)", ""))
                except (ValueError, SyntaxError):
                    self.report(node, "a case that is no constant")
                    return
            if value in cases:
                self.report(None, f"case {value} twice in one switch")
            cases.add(value)
        elif kind == "return":
            if statement.expressions:
                node = statement.expressions[0]
                found = self.expression(node, scope)[0]
                if result.kind == "void":
                    self.report(node, "a void function returns a value")
                else:
                    self.convert(result, found, node, "return")
            elif result.kind != "void":
                self.report(None, "return with no value in a function that returns one")
        elif kind == "jump":
            if statement.value == "break" and not inside:
                self.report(None, "break outside a loop or switch")
            elif statement.value == "continue" and "loop" not in inside:
                self.report(None, "continue outside a loop")
            elif statement.value == "goto":
                found = re.search(r"goto\s+(\w+)", self.text[statement.start:statement.end])
                if found is None or found.group(1) not in self.labels:
                    self.report(None, "goto a label the function has not")


def members_of(record, report=None, seen=None):
    found = {} if seen is None else seen
    for name, kind, inner in record.members:
        if name is None and inner is not None:
            members_of(inner, report, found)
        else:
            if name in found and report is not None:
                report(name)
            found[name] = kind
    return found


# ---- the layout ----

class Leaf:
    """A member with a name: 'path' ("bear.phase"), its place and type; 'unions' [(union, which member)] down to it"""

    def __init__(self, path, offset, size, kind, unions):
        self.path, self.offset, self.size, self.kind, self.unions = path, offset, size, kind, unions


class Layout:
    def __init__(self, declarations):
        self.d, self.sizes = declarations, {}

    def size_of(self, kind, inner=None):
        if kind.kind == "int":
            return kind.bits // 8
        if kind.kind == "ptr":
            return 8
        if kind.kind == "array":
            return (kind.count or 0) * self.size_of(kind.base, inner)
        record = inner or self.d.records[kind.name]
        if id(record) not in self.sizes:
            sizes = [self.size_of(member, found) for _, member, found in record.members]
            self.sizes[id(record)] = max(sizes, default=0) if record.union else sum(sizes)
        return self.sizes[id(record)]

    def leaves(self, record, base=0, prefix="", unions=()):
        offset = base
        for number, (name, kind, inner) in enumerate(record.members):
            size = self.size_of(kind, inner)
            here = unions + ((id(record), number),) if record.union else unions
            if kind.kind == "struct" and inner is not None:
                yield from self.leaves(inner, offset, prefix + (f"{name}." if name else ""), here)
            elif name is not None and not name.startswith("pad_"):
                yield Leaf(prefix + name, offset, size, kind, here)
            if not record.union:
                offset += size


def native_places(folder):
    """{structure: {path: (place, what it is, how many, the path of a cell's row or "")}} of the records the state has as C does (decompiler/native.py), as
    state_places.c says them for the projection"""
    path, found = Path(folder) / "state_places.c", {}
    if path.is_file():
        found = places_said(without_nobodys(path.read_text(encoding="ascii"))[0])
    return found


def places_said(text):
    """The places that lines of state_places.c say. A number that the original keeps in decimal digits is as wide as they are (the rules'
    DIGITS: decimals)"""
    from plain_rules import native
    found = {}
    for struct, name, place, what, count, of, row in re.findall(
            r"\{ offsetof\(struct (\w+), ([\w.]+)\), 0x([0-9A-F]+), STATE_(\w+), (\d+)(?:, offsetof\(struct (\w+), ([\w.]+)\))? \}", text):
        if (name if struct == "game" else f"{struct}.{name}") in native.DIGITS:
            what = {"DIGITS": "BYTE", "DIGITS_WORD": "WORD"}.get(what, f"{what} and not its digits")
        found.setdefault(struct, {})[name] = (int(place, 16), what, int(count), row if of in ("", struct) else f"{of}?")
    return found


def without_nobodys(text):
    """state_places.c without the tables of what there is where a link leads to none (the rules' NOBODY), and {its name: its table}"""
    from plain_rules import native
    tables = {}
    for name, *_ in getattr(native, "NOBODY", ()):
        found = re.search(rf"^static const struct state_place k_{name}\[\] =\n\{{\n.*?^\}};\n", text, re.S | re.M)
        if found:
            tables[name], text = found[0], text.replace(found[0], "")
    return text, tables


def check_nobodys(folder, report):
    """What there is where a link leads to none is of the state's structures, each field at the place its structure has it"""
    from plain_rules import native
    path = Path(folder) / "state_places.c"
    text, tables = without_nobodys(path.read_text(encoding="ascii")) if path.is_file() else ("", {})
    own = places_said(text)
    for name, struct, _, wanted in getattr(native, "NOBODY", ()) if text else ():
        said = places_said(tables.get(name, "")).get(struct, {})
        if set(said) != set(wanted):
            report("state_places.c", "struct game", name, f"its fields are not the rules': {', '.join(sorted(set(said) ^ set(wanted)))}")
        for field, one in said.items():
            other = own.get(struct, {}).get(field)
            if other is not None and other[:3] != one[:3]:
                report("state_places.c", f"struct {struct}", field, f"at {one} for {name}, and at {other} for the others")


def cell_rules(places):
    """{structure: {path: (place, what it is, the path of its row)}} of the cells the state has by column and row (the rules of
    native.py where the C says the screen by its cells), and the variables that are more there; nothing where it does not"""
    if not any(what.endswith(CELL_KINDS) for table in places.values() for _, what, *_ in table.values()):
        return {}, {}
    from plain_rules import native
    return native.AFTER_CELLS["CELLS"], native.AFTER_CELLS["MORE"]


CELL_KINDS = ("_CELL", "_ROW", "FLOOR_BYTE")


def native_rules():
    """{structure: {path: (place, bytes, how many, whether it is a link)}}: the fields the rules of decompiler/native.py add"""
    from plain_rules import native
    added = {}
    for struct, fields in getattr(native, "ARRAYS", {}).items():
        for path, (kind, place, count, _) in fields.items():
            added.setdefault(struct, {})[path] = (place, 2 if kind.startswith("struct ") else int(re.search(r"\d+", kind)[0]) // 8, count,
                                                      kind.startswith("struct "))
    for struct, path, (kind, place) in [(struct, path, said) for table in (getattr(native, "FIELDS", {}), native.AFTER_CELLS["FIELDS"])
                                        for struct, fields in table.items() for path, said in fields.items()]:
        link = kind.startswith("struct ")
        added.setdefault(struct, {})[path] = (place, 2 if link else int(re.search(r"\d+", kind)[0]) // 8, 1, link)
    for struct, fields in native.LOW_BYTES.items():         # (of a link to the data, the low byte alone)
        added.setdefault(struct, {}).update({path: (place, 1, 1, True) for path, (_, place) in fields.items()})
    return added


def each_ones(text):
    """The first and the last place of the bytes whose names are variables of each function that uses them, where nothing goes
    from one to another (decompiler/scratch.py): one that is no field is no variable of the work RAM, and nothing says "ram." of it"""
    from plain_rules import scratch
    first, last = scratch.PLACES
    said = set(re.findall(r"\b(?:ram|game)\.(\w+)", text))
    return lambda name, address: first <= address <= last and name not in said


def scalar(kind):
    """(bits, signed, count) of a leaf's type, bits None where it is no number"""
    count = None
    if kind.kind == "array":
        kind, count = kind.base, kind.count
    return (kind.bits, kind.signed, count) if kind.kind == "int" else (None, None, count)


def in_two(lines, fields, size, reverse):
    """The lines of a structure of the program's data as the C declares it: a word symbols.txt has one line for, and the C
    two bytes in its place (decompiler/fields.py takes it apart), is a line for each of the two"""
    bytes_at = {leaf.offset: leaf for path, leaf in fields.items() if "." not in path and scalar(leaf.kind)[0] == 8
                and scalar(leaf.kind)[2] is None}
    found = {}
    for name, places in lines.items():
        for offset, kind, count in places:
            two = [bytes_at.get(size - at - 1 if reverse else at) for at in (offset, offset + 1)]
            whole = name in fields and scalar(fields[name].kind)[0] == 16
            if kind not in ("u16", "s16") or count or whole or None in two:
                found.setdefault(name, []).append((offset, kind, count))
                continue
            for at, leaf in enumerate(two):
                found.setdefault(leaf.path, []).append((offset + at, "s8" if scalar(leaf.kind)[1] else "u8", None))
    return found


def load_symbols(report):
    import pathlib

    import disassemble
    import game_profile
    from konami_cpu import function as functions
    registers = {name: index for index, name in functions.KONAMI.register_names.items()}
    names = disassemble.load_names(pathlib.Path(ROOT / "symbols.txt"), registers)
    return names, getattr(game_profile, "STRUCT_ARRAYS", {})


def named_stretches():
    """{name: (address, kind, count)}: the fields of struct work_ram that the plain C's rules add"""
    try:
        from plain_rules import board
    except ImportError:
        return {}
    return getattr(board, "VARIABLES", {})


def check_layout(orders, folder, report):
    """'orders': {big_endian: Declarations}"""
    names, arrays = load_symbols(report)
    layouts, members = {}, {}
    native, added = native_places(folder), native_rules()
    check_nobodys(folder, report)
    ram_names = None
    for big, declarations in orders.items():
        layout = layouts[big] = Layout(declarations)
        order = "big endian" if big else "little endian"
        for name, record in declarations.records.items():
            if name.startswith("__anon"):
                continue
            members_of(record, lambda member, name=name: report(
                "ram.h", f"struct {name}", member, f"a member named twice ({order})"))
        for tokens in declarations.asserts:
            text = " ".join(tokens)
            found = re.match(r"sizeof \( struct (\w+) \) == (\w+) ,", text)
            if found is None:
                if not text.startswith("offsetof ("):
                    report("headers", "", text[:120], "a _Static_assert this does not read")
                continue
            struct, wanted = found.group(1), declarations.evaluate(found.group(2))
            got = layout.size_of(Type("struct", name=struct))
            if got != wanted:
                report("ram.h", f"struct {struct}", text[:120], f"size 0x{got:X}, not 0x{wanted:X} ({order})")
        for name, record in declarations.records.items():
            if name in data_records.RECORDS or name in data_records.BYTES:
                continue        # (the loader's: they have pointers, or are bytes in the assets' order)
            if name in names.structs or name in ("work_ram", "game"):
                if name in native:
                    if record.packed:
                        report("ram.h", f"struct {name}", name, "a record of the state's own under #pragma pack(1)")
                elif not record.packed:
                    report("ram.h", f"struct {name}", name, "not under #pragma pack(1)")
                members[big, name] = {leaf.path: leaf for leaf in layout.leaves(record)}
                for name_, kind_ in ((leaf.path, leaf.kind) for leaf in members[big, name].values()):
                    for part in name_.split("."):
                        macro = declarations.macros.get(part)
                        if macro is not None and macro.params is None:
                            report("ram.h", f"struct {name}", name_, f"a member is a macro of {macro.where}")
    for key in sorted({name for _, name in members}):
        one, other = members.get((0, key), {}), members.get((1, key), {})
        for path in sorted(set(one) ^ set(other)):
            report("ram.h", f"struct {key}", path, f"only in the {'little' if path in one else 'big'} endian branch")
        for path in sorted(set(one) & set(other)):
            if str(one[path].kind) != str(other[path].kind):
                report("ram.h", f"struct {key}", path, f"{one[path].kind} in little endian, {other[path].kind} in big")

    def check(struct, leaf, offset, size, kind, count, big, reverse):
        """A leaf against a line of symbols.txt: 'offset' from the record's (or the RAM's) start on the board"""
        order = "big endian" if big else "little endian"
        width = int(kind[1:])
        length = width // 8 * (count or 1)
        wanted = size - offset - length if reverse else offset
        if leaf.offset != wanted:
            report("ram.h", f"struct {struct}", leaf.path,
                   f"at 0x{leaf.offset:X}, not 0x{wanted:X} (symbols.txt: 0x{offset:X} on the board; {order})")
        bits, signed, found = scalar(leaf.kind)
        # (one symbols.txt has as unsigned may be signed: decompiler/casts.py signs what the game only uses so)
        if (bits, signed or kind[0] == "s", found) != (width, signed, count):
            report("ram.h", f"struct {struct}", leaf.path,
                   f"is {leaf.kind}, symbols.txt says {kind}{f'[{count}]' if count else ''} ({order})")

    # the work RAM's variables (but the ones only the functions of board/ read: the profile's BOARD_CALLS)
    # (the variables only the functions apart have: board/board.h names them)
    board = Path(folder) / "board" / "board.h"
    gone = set(re.findall(r"^#define (\w+) \(.*\b(?:memory_(?:byte|at)|board_memory)\(", board.read_text(encoding="ascii"), re.M)
               if board.exists() else ())
    wanted = {}    # name -> (address, kind, count)
    def variable(name, address, kind, count=None):
        if ram_offset(address) is not None:
            old = wanted.setdefault(name, (address, kind, count))
            if old != (address, kind, count):
                report("symbols.txt", "", name, f"two places of the work RAM by one name: {old}, {(address, kind)}")
    for address, (name, kind) in names.variables.items():
        variable(name, address, kind, names.counts.get(address))
    for (struct, address, _), (name, kind) in names.overlays.items():
        if struct == "global":
            variable(name, address, kind)
    for table in (names.scoped, names.scoped_overlays):
        for (struct, family), found in table.items():
            if struct != "global":
                continue
            for key, (name, kind) in found.items():
                address = key[0] if isinstance(key, tuple) else key
                variable(name, address, kind, names.scoped_arrays.get((struct, family, address)))
    if (1, "work_ram") in members or (0, "work_ram") in members:
        for struct, (first, count) in arrays.items():
            wanted[f"{struct}s_place" if struct in native else f"{struct}s"] = (first, ("struct", struct), count)
        # (the stretches of variables the game clears together: tools/plain_rules/board.py names them, not symbols.txt)
        wanted.update(named_stretches())
        own, owned = each_ones("\n".join(path.read_text(encoding="ascii") for path in Path(folder).rglob("*.c"))), set()
        for big in orders:
            fields = members.get((big, "work_ram"), {})
            order = "big endian" if big else "little endian"
            for name, (address, kind, count) in sorted(wanted.items()):
                leaf = fields.get(name)
                if leaf is None:
                    if own(name, address):
                        owned.add(name)
                    elif not name.startswith("unk_") and name not in gone:
                        report("ram.h", "struct work_ram", name, f"symbols.txt's variable is no field ({order})")
                    continue
                if isinstance(kind, tuple):
                    size = names.structs[kind[1]] * count
                    offset = ram_offset(address)
                    place = offset if big else RAMS_SIZE - offset - size
                    if (leaf.offset, leaf.size) != (place, size):
                        report("ram.h", "struct work_ram", name, f"at 0x{leaf.offset:X} of 0x{leaf.size:X} bytes, "
                               f"not 0x{place:X} of 0x{size:X} ({order})")
                    continue
                check("work_ram", leaf, ram_offset(address), RAMS_SIZE, kind, count, big, not big)
            for name, leaf in sorted(fields.items()):
                if name in wanted:
                    continue
                unnamed = re.fullmatch(r"unk_([0-9A-F]{4})", name)
                if unnamed is None:
                    report("ram.h", "struct work_ram", name, f"a field symbols.txt has no variable for ({order})")
                    continue
                offset = ram_offset(int(unnamed.group(1), 16))
                place = offset if big else RAMS_SIZE - offset - leaf.size
                if leaf.offset != place:
                    report("ram.h", "struct work_ram", name, f"at 0x{leaf.offset:X}, not 0x{place:X} ({order})")
            # (two variables on the same bytes must be in different members of a union)
            ordered = sorted(fields.values(), key=lambda leaf: leaf.offset)
            for at, one in enumerate(ordered):
                for other in ordered[at + 1:]:
                    if other.offset >= one.offset + one.size:
                        break
                    first, second = dict(one.unions), dict(other.unions)
                    if not any(first[union] != second[union] for union in first.keys() & second.keys()):
                        report("ram.h", "struct work_ram", f"{one.path} / {other.path}", f"overlap ({order})")
        ram_names = set(members.get((1, "work_ram"), {})) | set(members.get((0, "work_ram"), {}))
        check_places(folder, ram_names, wanted, report)
    else:
        owned = set()

    owned, variables = set() if "game" in native else owned, None
    if "game" in native:
        variables = check_state(folder, names, arrays, members[0, "game"], native["game"], wanted, gone, report)
        many = check_data_links(None, members[0, "game"], report) + sum(
            check_data_links(struct, members[0, struct], report) for struct in sorted(native) if struct != "game")
        variables += f", {many} links to the program's data"

    # the records' fields
    checked = set()
    for struct, size in sorted(names.structs.items()):
        if (0, struct) not in members and (1, struct) not in members:
            continue
        if struct in data_records.RECORDS or struct in data_records.BYTES:
            continue            # (the loader makes them of the assets', by the parts table.c gives: game/program_data.h)
        lines = {}    # path -> [(offset, kind, count)]
        for (owner, offset), (name, kind) in names.fields.items():
            if owner == struct:
                count = names.field_arrays.get((owner, offset), False)
                if count is not None:
                    lines.setdefault(name, []).append((offset, kind, count or None))
        for (owner, offset, _), (name, kind) in names.overlays.items():
            if owner == struct:
                lines.setdefault(name, []).append((offset, kind, None))
        families = {}    # family -> {name: (offset, kind, count)}
        for table in (names.scoped, names.scoped_overlays):
            for (owner, family), found in table.items():
                if owner != struct:
                    continue
                for key, (name, kind) in found.items():
                    offset = key[0] if isinstance(key, tuple) else key
                    families.setdefault(family, {})[name] = (offset, kind, names.scoped_arrays.get((owner, family,
                                                                                                  offset)))
        if struct in native:
            checked |= check_native(struct, size, members[0, struct], native[struct], lines, families, added.get(struct, {}), report)
            continue
        rom, said_lines = struct in names.rom_structs, lines
        for big, declarations in orders.items():
            fields = members.get((big, struct))
            if fields is None:
                report("ram.h", f"struct {struct}", struct, "declared in one branch only")
                continue
            order = "big endian" if big else "little endian"
            got = layouts[big].size_of(Type("struct", name=struct))
            if got != size:
                report("ram.h", f"struct {struct}", struct, f"size 0x{got:X}, symbols.txt says 0x{size:X} ({order})")
            reverse = not big
            lines = in_two(said_lines, fields, size, reverse) if rom else said_lines
            for path, leaf in fields.items():
                view, _, name = path.rpartition(".")
                if view:
                    # (a view takes its family's fields and those of the families its name extends)
                    family = view if view in families else re.sub(r"_view$", "", view)
                    above = [parent for parent in sorted(families, key=len, reverse=True)
                             if family == parent or family.startswith(parent + "_")]
                    found = next((families[parent][name] for parent in above if name in families[parent]), None)
                    options = [found] if found else []
                else:
                    options = lines.get(name, [])
                if not options:
                    unnamed = re.fullmatch(r"(?:unk|per_kind)_([0-9A-F]+)", name)
                    bits = scalar(leaf.kind)[0]
                    if unnamed and bits:
                        options = [(int(unnamed.group(1), 16), f"{'s' if scalar(leaf.kind)[1] else 'u'}{bits}",
                                    scalar(leaf.kind)[2])]
                    else:
                        report("ram.h", f"struct {struct}", path, f"a field symbols.txt has no line for ({order})")
                        continue
                offset, kind, count = options[0]
                # (an array of a program's record that runs backwards is declared as its first element alone:
                # pointers.py's REVERSED does not lay arrays out, and the C does not reach them by name)
                if rom and count and leaf.kind.kind != "array":
                    count = None
                check(struct, leaf, offset, size, kind, count, big, reverse)
                checked.add((struct, path))
            for name in sorted(set(lines) - set(fields)):
                report("ram.h", f"struct {struct}", name, f"symbols.txt's field is no member ({order})")
            for family, found in sorted(families.items()):
                view = family if any(path.startswith(family + ".") for path in fields) else family + "_view"
                for name in sorted(found):
                    if f"{view}.{name}" not in fields:
                        report("ram.h", f"struct {struct}", f"{family}.{name}",
                               f"symbols.txt's scoped field is no member ({order})")
    return variables or f"{len(wanted) - len(owned)} work RAM variables ({len(owned)} more are of each function that uses them)", len(checked)


def width_of(kind):
    """What state_places.c says a storage of a type is"""
    if kind.kind == "ptr":
        return "DATA_LINK" if kind.base.const else "LINK"
    return {8: "BYTE", 16: "WORD"}.get(kind.bits)


def check_data_links(struct, fields, report):
    """The links to the program's data of a record, or of the variables (None): a pointer to what by_name.py's rules say each leads to"""
    from plain_rules import by_name, native
    kinds = {"u8": "uint8_t", "u16": "uint16_t"}
    said = {path: kind for of, path, kind, *_ in by_name.LINKS if of == struct}
    said.update({path: link.rpartition(" ")[2] for path, (link, _) in native.LOW_BYTES.get(struct, {}).items()})
    for path, leaf in fields.items():
        kind = leaf.kind.base if leaf.kind.kind == "array" else leaf.kind
        to = f"const {kinds.get(said[path], 'struct ' + said[path])}" if path in said else None
        if to != (str(kind.base) if width_of(kind) == "DATA_LINK" else None):
            report("ram.h", f"struct {struct or 'game'}", path, f"is {leaf.kind}, and by the rules " + (f"leads to {to}" if to else "no link to the data"))
    return len(said.keys() & fields.keys())


def check_state(folder, names, arrays, fields, places, wanted, gone, report):
    """The state (struct game): each variable of it is one of symbols.txt, or of the rules, of its width, sign and count; each
    storage has one line of state_places.c, at the place symbols.txt has it; the storages go in the order of their places; and the
    arrays of records are where the profile or symbols.txt has the first. What it looked at, in words"""
    from plain_rules import native
    where = ("state_places.c", "struct game")
    first, last = native.SCRATCH
    of_rules = {name: (place, int(re.search(r"\d+", kind)[0]), many) for name, (kind, place, many, _) in native.ROWS.items()}
    more = {**native.MORE, **cell_rules(native_places(folder))[1]}
    of_rules.update({name: (place, int(re.search(r"\d+", kind)[0]), None) for name, (kind, place) in more.items()})
    of_rules.update({array: (rule[2], 8, many) for struct, (array, many) in native.NUMBERED.items()
                     for rule in [(None, None, wanted[array][0])] if array in wanted})
    rows = {name: (struct, int(many), int(place, 16), int(size, 16)) for name, struct, many, place, size in re.findall(
        r"^\t\{ offsetof\(struct game, (\w+)\), sizeof\(struct (\w+)\), (\d+), 0x([0-9A-F]+), 0x([0-9A-F]+), k_",
        (Path(folder) / "state_places.c").read_text(encoding="ascii"), re.M)}
    storage, seen, scratch, found, of_records = {}, {}, set(), set(), set()
    for name, (*said, row) in places.items():
        leaf, said = fields.get(name), tuple(said)
        if row or said[1].endswith(CELL_KINDS):
            report(*where, name, "a variable said as a cell, and there is none")
        if leaf is None:
            report(*where, name, "no field of it")
            continue
        if leaf.offset in storage:
            report(*where, name, "a storage with two lines")
        if said in seen:
            report(*where, f"{name} / {seen[said]}", "two storages of one place, width and count")
        storage[leaf.offset], seen[said] = said, name
    for name, leaf in fields.items():
        kind = leaf.kind.base if leaf.kind.kind == "array" else leaf.kind
        count = leaf.kind.count if leaf.kind.kind == "array" else None
        if name in {one[0]: one[1] for one in getattr(native, "NOBODY", ())}:       # (check_nobodys)
            continue
        if kind.kind == "struct":
            row = rows.get(name)
            rule = native.RECORDS.get(kind.name)
            at = arrays.get(kind.name) or next(((address, count) for address, (one, _) in names.variables.items() if one == name), None)
            if row is None or rule is None or row != (kind.name, count, rule[2], names.structs[kind.name]) or rule[:2] != (name, count):
                report(*where, name, f"an array of {count} struct {kind.name}, said {row}, and by the rules {rule}")
            elif at is not None and at[0] != row[2]:
                report(*where, name, f"at 0x{row[2]:X}, and in the profile or symbols.txt at 0x{at[0]:X}")
            of_records.add(name)
            storage[leaf.offset] = (rule[2] if rule else 0,)
            continue
        if name in of_rules:
            place, width, many = of_rules[name]
            signed = False
        elif name in wanted:
            place, said, many = wanted[name]
            width, signed = int(said[1:]), said[0] == "s"
            many = native.COUNTS.get(name, many)
        else:
            report("ram.h", "struct game", name, "a variable neither symbols.txt nor the rules have")
            continue
        what = width_of(kind)
        if kind.kind == "ptr" and width != 16 or kind.kind != "ptr" and (kind.bits != width or signed and not kind.signed) or count != many:
            report("ram.h", "struct game", name, f"is {leaf.kind}, and in the original {width} bits, {many or 1} of them")
        found.add(name)
        if first <= place <= last:
            scratch.add(name)
            if leaf.offset in storage:
                report(*where, name, "a place for one of the bytes any routine takes")
        elif storage.get(leaf.offset) != (place, what, count or 1):
            report(*where, name, f"its storage is said {storage.get(leaf.offset)}, and symbols.txt or the rules have it at 0x{place:X}")
    order = [storage[offset][0] for offset in sorted(storage)]
    if order != sorted(order):
        at = next(index for index in range(1, len(order)) if order[index] < order[index - 1])
        report("ram.h", "struct game", f"0x{order[at]:X} after 0x{order[at - 1]:X}", "not in the order of the places: a stretch is cleared by it")
    for name in sorted(set(rows) - of_records):
        report(*where, name, "an array of records that is no field")
    inside = [range(place, place + many * size) for _, many, place, size in rows.values()]
    inside += [range(place, place + many * width // 8) for place, width, many in of_rules.values() if many]
    text = "\n".join(path.read_text(encoding="ascii") for path in Path(folder).rglob("*.c") if "board" not in path.parts)
    unsaid = 0
    for name, (place, *_) in sorted(wanted.items()):
        if name in found or name in gone or name in native.READS or first <= place <= last or name.startswith("unk_") \
                or any(place in one for one in inside):
            continue
        unsaid += 1
        if re.search(rf"\b{name}\b", strip_comments(text)):
            report("ram.h", "struct game", name, "symbols.txt's variable is no field, and the C has the name")
    bytes_ = {place + at for place, what, count in seen if what == "BYTE" for at in range(count)}
    apart = sum(1 for place, what, _ in seen if what != "BYTE" and bytes_ & {place, place + 1})
    return (f"{len(found)} variables of struct game ({len(scratch)} that pass from a routine to another; {unsaid} of symbols.txt that "
            f"nothing uses; {apart} words over bytes of another's), {len(of_records)} arrays of records")


def check_native(struct, size, fields, places, lines, families, added, report):
    """A record the state has as C does: what state_places.c says the original's place of each storage is, against
    symbols.txt. Each name's storage has a line there, of the place, the width and the count symbols.txt has for the name,
    and no two storages have the same place and width"""
    from plain_rules import native
    storage, seen, checked, plain = {}, {}, set(), set(getattr(native, "PLAIN", {}).get(struct, ()))
    # (the cells: a column and a row for each number symbols.txt has there)
    cells = cell_rules({struct: places})[0].get(struct, {})
    number = {"TEXT_CELL": "u16", "FLOOR_CELL": "u16", "FLOOR_ROW": "u16", "FLOOR_BYTE": "u8"}
    of_cells, at_cell, apart = {}, {}, native.AFTER_CELLS["APART"].get(struct, ())
    for path, (place, what, count, row) in places.items():
        if not what.endswith(CELL_KINDS):
            if row:
                report("state_places.c", f"struct {struct}", path, "the row of what is no cell")
            continue
        rule, leaf, of_row = cells.get(path), fields.get(path), fields.get(row) if row else None
        if rule is None or (place, f"STATE_{what}", row) != (rule[0], rule[1], rule[2] or "") or count != 1:
            report("state_places.c", f"struct {struct}", path, f"a cell said {(place, what, count, row)}, and by the rules {rule}")
        # (two storages for one number are two kinds' that the rules say apart: else one says it where the other is what was set)
        other = at_cell.setdefault((place, what), path)
        if other != path and not {path, other} & set(apart):
            report("state_places.c", f"struct {struct}", f"{path} / {other}", "two storages of one cell")
        if leaf is None or leaf.kind.kind != "int" or leaf.kind.bits != 8 or row and (of_row is None or of_row.kind.bits != 8):
            report("ram.h", f"struct {struct}", path, "a cell's column or row is no byte")
            continue
        view, _, name = path.rpartition(".")
        said = next((families[one][name] for one in sorted(families, key=len, reverse=True)
                     if (view == one or view.startswith(one + "_")) and name in families[one]), None)
        if said is not None and (said[0], said[1]) != (place, number[what]) or said is None and what != "TEXT_CELL":
            report("state_places.c", f"struct {struct}", path, f"a cell at 0x{place:X}, and symbols.txt has {said}")
        if of_cells.setdefault(leaf.offset, (place, what)) != (place, what):
            report("state_places.c", f"struct {struct}", path, "a storage of two cells")
    checked |= {(struct, path) for path in fields if path in cells}
    storage = dict(of_cells)
    for path in sorted(cells.keys() & fields.keys()):       # (every kind's: its storage is the one that has the line)
        place, what, row = cells[path]
        if what is not None and of_cells.get(fields[path].offset) != (place, what.removeprefix("STATE_")):
            report("state_places.c", f"struct {struct}", path, "a cell with no line")
    places = {path: said[:3] for path, said in places.items() if path not in cells}
    for path, said in places.items():
        leaf = fields.get(path)
        if leaf is None:
            report("state_places.c", f"struct {struct}", path, "no field of it")
            continue
        if leaf.offset in storage:
            report("state_places.c", f"struct {struct}", path, "a storage with two lines")
        storage[leaf.offset] = said
        if said in seen and not {path, seen[said]} & {*plain, *native.OVER.get(struct, ())}:
            report("state_places.c", f"struct {struct}", f"{path} / {seen[said]}", "two storages of one place and width")
        seen[said] = path
    for path, leaf in fields.items():
        if path in cells:
            continue
        view, _, name = path.rpartition(".")
        kind = leaf.kind.base if leaf.kind.kind == "array" else leaf.kind
        count = leaf.kind.count if leaf.kind.kind == "array" else 1
        what = width_of(kind)
        if path in added and added[path][0] is not None:       # (without a place: symbols.txt's own, another type)
            place, width, wanted, link = added[path]
            signed = kind.kind == "int" and kind.signed
        else:
            if view:
                above = [parent for parent in sorted(families, key=len, reverse=True) if view == parent or view.startswith(parent + "_")]
                found = next((families[parent][name] for parent in above if name in families[parent]), None)
            else:
                found = lines.get(name, [None])[0]
            if found is None:
                report("ram.h", f"struct {struct}", path, "a field symbols.txt has no line for")
                continue
            place, said, wanted = found
            width, wanted, link, signed = int(said[1:]) // 8, wanted or 1, kind.kind == "ptr" and said == "u16", said[0] == "s"
        if (kind.kind == "ptr") != bool(link) or not link and what != {1: "BYTE", 2: "WORD"}[width] or count != wanted or not link and signed and not kind.signed:
            report("ram.h", f"struct {struct}", path, f"is {leaf.kind}, and in the original {width} bytes, {wanted} of them")
        got = storage.get(leaf.offset)
        if link and width == 1:
            what = "DATA_LINK_LOW"
        if got != (place, what, count):
            report("state_places.c", f"struct {struct}", path, f"its storage is said {got}, and symbols.txt has it at 0x{place:X}")
        if place + width * wanted > size:
            report("ram.h", f"struct {struct}", path, "past the original's record")
        checked.add((struct, path))
    return checked


def check_places(folder, fields, wanted, report):
    path = folder / "ram_places.c"
    if not path.is_file():
        report("ram_places.c", "", str(path), "missing")
        return
    lines = re.findall(r"^WORK_RAM_PLACE\((\w+), (0x[0-9A-Fa-f]+)u?\);", strip_comments(path.read_text()), re.M)
    count = Counter(name for name, _ in lines)
    for name in sorted(fields - set(count)):
        report("ram_places.c", "", name, "no WORK_RAM_PLACE line")
    for name, found in sorted(count.items()):
        if name not in fields or found > 1:
            report("ram_places.c", "", name, "no field of struct work_ram" if name not in fields else f"{found} lines")
    for name, address in lines:
        expected = wanted.get(name, (None,))[0]
        unnamed = re.fullmatch(r"unk_([0-9A-F]{4})", name)
        if expected is None and unnamed:
            expected = int(unnamed.group(1), 16)
        if expected is not None and int(address, 16) != expected:
            report("ram_places.c", "", f"WORK_RAM_PLACE({name}, {address})", f"its address is 0x{expected:04X}")


# ---- the program ----

def main():
    started = time.time()
    folder = Path(sys.argv[1] if len(sys.argv) > 1 else ROOT / "src").resolve()
    problems = {}    # (file, function, text, reason), once each, in the order found

    def report(file, function, text, reason):
        problems[file, function, text, reason] = None

    orders = {}
    for big in (0, 1):
        unit = Preprocessor(folder, big, report)
        unit.include("game.h")
        orders[big] = Declarations(unit, report)
        orders[big].kinds = set(re.findall(r'^\t\{ "(\w+)", \d+, ', (Path(folder) / "table.c").read_text(encoding="ascii"), re.M))
    declarations = orders[0]
    for unit in orders.values():
        unit.native = native_places(folder)
    checker = Checker(declarations, report)

    # game.h's prototypes, by c_text too: the names it declares must all be defined
    game_h = strip_comments((folder / "game.h").read_text(encoding="utf-8"))
    game_h = re.sub(r"\bBOARD_ORIGINAL\((\w+)\)", r"original_\1", game_h)
    prototypes = set(re.findall(r"^[A-Za-z_][\w \t\*]*?\b(\w+)\([^;{}]*\);", game_h, re.M))
    for name, kind in declarations.functions.items():
        macro = declarations.macros.get(name)
        if name in prototypes and (macro is not None or name in declarations.globals):
            report("game.h", name, name, "a function named as a macro or a global")
    for name, record in declarations.records.items():
        for member in members_of(record):
            macro = declarations.macros.get(member)
            if macro is not None and macro.params is None and not name.startswith("__anon"):
                report("ram.h", f"struct {name}", member, f"a member is a macro of {macro.where}")

    # (board/: the functions only the arcade's board needs, for reading, no part of what is built)
    files = sorted(path for path in folder.rglob("*.c")
                   if path.relative_to(folder).parts[0] not in ("sound", "board") and path.name not in ("ram_places.c", "state_places.c"))
    defined, functions = {}, 0
    for path in files:
        file = path.relative_to(folder).as_posix()
        text = path.read_text(encoding="utf-8")
        if path.name == "table.c":
            # (its functions; the registry after them is data)
            text = "".join(found + "\n" for found in re.findall(r"^void \w+\(void\)\n\{.*?^\}", text, re.M | re.S))
        else:
            for line in re.findall(r"^[ \t]*#.*", strip_comments(text), re.M):
                if not line.strip().startswith("#include"):
                    report(file, "", line.strip(), "a directive this does not follow")
            if not re.search(r'^#include "game\.h"', text, re.M):
                report(file, "", file, "does not include game.h")
        try:
            found = parse_functions(text)
        except (c_text.CTextError, IndexError) as error:
            report(file, "", str(error)[:160], "not parsed")
            continue
        checker.text = text
        for function in found:
            name = re.sub(r"^BOARD_ORIGINAL\((\w+)\)$", r"original_\1", function.name)
            board = name != function.name
            checker.where = (file, name)
            checker.node_text = " ".join(text[function.start:function.end].split("{")[0].split())
            result = checker.type_from_words(function.type)
            params = [checker.type_from_words(words, stars) for words, stars, *_ in function.params]
            kind = Type("func", result, params=params)
            declared = declarations.functions.get(name[len("original_"):] if board else name)
            if declared is not None and signature(declared) != signature(kind):
                report(file, name, signature(kind), f"does not agree with the prototype {signature(declared)}")
            static = "static" in function.type.split()
            if declared is None and not static:
                report(file, name, checker.node_text, "no prototype in game.h")
            if function.body is None:
                continue
            if name in defined:
                report(file, name, checker.node_text, f"defined twice (also in {defined[name]})")
            defined[name] = file
            if declarations.macros.get(name) is not None or name in declarations.globals:
                report(file, name, name, "a function named as a macro or a global")
            declarations.functions.setdefault(name, kind)
            functions += 1
            checker.function(function, kind)
    # (what ram.h's own functions call and read, when it is not there, is only found where they are compiled)
    of_header = 0
    if native_places(folder):
        header = (folder / "ram.h").read_text(encoding="utf-8")
        for found in re.finditer(r"^static inline ([a-z][^;\n]*\([^;{}]*\)\n\{\n.*?^\}\n)", header, re.M | re.S):
            checker.text = found[1]
            try:
                (function,) = parse_functions(found[1])
            except (c_text.CTextError, IndexError, ValueError) as error:
                report("ram.h", "", str(error)[:160], "not parsed")
                continue
            checker.where = ("ram.h", function.name)
            checker.node_text = found[1].split("\n")[0]
            params = [checker.type_from_words(words, stars) for words, stars, *_ in function.params]
            checker.function(function, Type("func", checker.type_from_words(function.type, function.stars), params=params))
            of_header += 1
    for name in sorted(prototypes - set(defined)):
        if f"original_{name}" not in defined:
            report("game.h", name, name, "a prototype with no definition")

    variables, records = "0 work RAM variables", 0
    if "work_ram" in declarations.records or "game" in native_places(folder):
        variables, records = check_layout(orders, folder, report)
        layout = f"{variables} and {records} record fields placed in both byte orders"
    else:
        layout = "no struct work_ram: layout not checked"

    for file, function, text, reason in problems:
        print(f"{file}: {function or '-'}: {reason}\n    {text}")
    elapsed = time.time() - started
    layout += f"; {of_header} functions of ram.h's own" if of_header else ""
    if problems:
        print(f"{folder}: {len(problems)} problems ({functions} functions in {len(files)} files; {layout}; "
              f"{elapsed:.0f} s)")
        return 1
    print(f"{folder}: ok, {functions} functions in {len(files)} files; {layout}; {elapsed:.0f} s")
    return 0


if __name__ == "__main__":
    sys.exit(main())
