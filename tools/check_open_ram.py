# license:BSD-3-Clause
# copyright-holders:Sebastian Toyos
"""
Name:        check_open_ram.py
Description: proves that the C written with the work RAM as a structure and the records as pointers says the same as
             the C written without that step. Usage: python tools/check_open_ram.py OLD_DIR NEW_DIR
Version:     0.1.0
Created:     29-12-2026
Modified:    29-12-2026
Author:      Sebastian Toyos

Both texts of every function are brought to one tree in which a record pointer is its 16-bit address, and the trees
must be equal, statement by statement. Nothing here comes from decompiler/open_ram.py: the rules are what the C means,
and what each name stands for is read from each side's own ram.h.

Treated as equal, and why:
- parentheses; a literal written in decimal or hex (the same value and suffix).
- ram.NAME and NAME: ram.h is checked to have the field at the variable's address, in both byte orders, with its width
  and sign. ELEMENT(ram.NAME, i) and NAME(i): the same bytes; both take i modulo 65536.
- ACROSS16(v, b) and AT16(v, sizeof v - b - 2), sizeof v from the declared type.
- v->f and M(v)->f, M the macro that ram.h defines as a struct T * at a work RAM address, T the declared type of v.
  M(e) as a value is (uint16_t)(e). Macros that read the program's data (data_record) are no pointers: kept as text.
- AFTER(v, n) and v + n * sizeof(struct T), ADDRESS(p) and p's 16 bits, ADDRESS(&ram.NAME) and NAME_ADDRESS,
  OBJECT_NUMBER(n) and OBJECT_ADDRESS(n) (its size and place are checked against ram.h).
- In a 16-bit place (what is stored into a uint16_t, int16_t or pointer; a uint16_t or pointer argument, result or
  initial value; the argument of a RAM pointer macro, an index of ELEMENT) only the value modulo 65536 is kept: the
  outermost (uint16_t) cast goes, a chain of + and - is a sum with its constants folded, v += e, v -= e, ++v and v++ as
  a statement are v = v + e. Elsewhere a (uint16_t) cast goes only over what already has the type uint16_t.
- As a uint32_t argument of the bus functions, or added to an unsigned number, an address constant is its value:
  NAME_ADDRESS is unsigned and ADDRESS() a uint16_t, and both come to the same number there.
- == and != (and the order comparisons of numbers) between two values of 0..65535: the constants by their value,
  whatever their type: the comparison gives the same as signed or unsigned.
- Declarations in any grouping and order, names and constant starting values equal (NULL and OBJECT(0u) are 0);
  a starting value that is no constant, or of a declaration in a block, stays in its place among the statements.
- A dummy renamed: &a for &b where neither is ever read (only assigned, or passed to a parameter whose incoming value
  the callee never reads, followed through the callees).
Proved, not assumed:
- A variable that starts as NULL holds no address: its value, or a copy of it (through variables, results and
  uint16_t ** parameters), must be set before it is read (ADDRESS, ->, AFTER, a comparison, any use but a copy).
  The analysis follows the statements and does not know which conditions go together: it may report what cannot run.
- Pointers are used only where a pointer of their type can be: never as numbers or truth values, no arithmetic and
  no order between them (a little-endian host has the RAM backwards).
- The same functions in the same files, the same comments and # lines, game.h's prototypes as the definitions.

Not proved: what a compiler makes of the new C, the runtime (ADDRESS, the copies outside the work RAM, two pointers to
one address comparing equal there), src/sound, table.c and ram_places.c.
"""
import difflib
import os
import re
import sys
import time
from concurrent.futures import ProcessPoolExecutor, ThreadPoolExecutor

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "core", "decompiler"))
import c_text  # noqa: E402
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import game_profile  # noqa: E402

SKIPPED_FILES = {"table.c", "ram_places.c"}
SKIPPED_FOLDERS = {"sound"}
WIDTHS = {"uint8_t": 1, "int8_t": 1, "uint16_t": 2, "int16_t": 2, "uint32_t": 4, "int32_t": 4, "bool": 1}
SHORT = {"uint8_t": "u8", "int8_t": "s8", "uint16_t": "u16", "int16_t": "s16", "uint32_t": "u32", "int32_t": "s32",
         "bool": "bool", "int": "s32"}
UNSIGNED16 = {"u8", "u16", "bool"}    # types whose values are 0..65535
NORETURN = {"invalid_jump", "lost_stack", "unreachable"}
RUNTIME_RESULTS = {"mem_read8": "u32", "mem_read16": "u32", "data8": "u32", "data16": "u32"}


# support.h: every parameter of these is a uint32_t
RUNTIME_WIDE = {f"{bus}_{way}{bits}" for bus in ("mem", "io") for way in ("read", "write") for bits in (8, 16)} \
    | {"copy_bytes", "fill_bytes", "fill_words"}
for board in game_profile.BOARD_PLACES.values():
    RUNTIME_WIDE |= set(board.values())
    RUNTIME_RESULTS.update({name: "u32" for (way, _), name in board.items() if way == "read"})


# ---- reading the C ----

class Reader(c_text.Reader):
    """c_text's reader, which does not take a function that returns a pointer: the '*' are set aside first"""

    def function(self):
        at = self.at
        while self.tokens[at][1] != "(":
            at += 1
        name = at - 1
        stars = 0
        while self.tokens[name - 1 - stars][1] == "*":
            stars += 1
        del self.tokens[name - stars:name]
        node = super().function()
        node.type += " " + "*" * stars if stars else ""
        return node


def parse(text):
    reader = Reader(text)
    found = []
    while reader.at < len(reader.tokens):
        found.append(reader.function())
    return found


def parse_file(path):
    with open(path, encoding="utf-8") as file:
        text = file.read()
    try:
        return text, parse(text), None
    except c_text.CTextError as error:
        return text, [], str(error)


def strip_comments(text):
    return re.sub(r"/\*.*?\*/|//[^\n]*", " ", text, flags=re.S)


def comments_of(text):
    return [c for c in re.findall(r'"(?:[^"\\\n]|\\.)*"|(/\*.*?\*/|//[^\n]*)', text, flags=re.S) if c]


def directives_of(text):
    text = strip_comments(text).replace("\\\n", " ")
    return [" ".join(line.split()) for line in text.split("\n") if line.lstrip().startswith("#")]


# ---- what ram.h says ----

class Header:
    def __init__(self, path):
        with open(path, encoding="utf-8") as file:
            raw = file.read()
        self.text = strip_comments(raw)
        t = self.text
        self.addresses = {n: int(v, 16) for n, v in re.findall(r"^#define (\w+)_ADDRESS (0x[0-9A-Fa-f]+)u?\b", t, re.M)}
        pattern = r"^#define (\w+)\(address\) \(\(struct (\w+) \*\)ram(?:_at)?\(\(address\), sizeof\(struct \2\)\)\)"
        self.record_macros = dict(re.findall(pattern, t, re.M))
        self.tables = {n: SHORT.get(k, "other")
                       for n, k in re.findall(r"^#define (\w+) \(\(const (\w+) \*\)\1_data\)", t, re.M)}
        # the old variables: name -> (type, is an array)
        self.variables = {}
        for name, index, kind, signed, rest in re.findall(
                r"^#define (\w+)(\(index\))? RAM(8|16)(S?)\(\1_ADDRESS(.*)\)\s*$", t, re.M):
            step = "" if kind == "8" else " * 2u"
            if rest != (f" + (index){step}" if index else ""):
                raise SystemExit(f"{path}: {name} is defined in a way this check does not know")
            self.variables[name] = (("s" if signed else "u") + kind, bool(index))
        self.struct_texts, self.structs, self.sizes = {}, {}, {}
        for name, body in re.findall(r"^struct (?:WORK_RAM_RECORD\(\w+\) )?(\w+)\s*\n\{(.*?)^\};", t, re.M | re.S):
            self.struct_texts[name] = " ".join(body.split())
        for name in list(self.struct_texts):
            self.layout(name)
        self.asserted = {n: int(v, 0) for n, v in re.findall(r"_Static_assert\(sizeof\(struct (\w+)\) == (\w+)", t)}

    def layout(self, name, big=True):
        """{field path: (offset, type, size of an element, is an array, bytes)} and the size of struct 'name', packed"""
        key = (name, big)
        if key in self.structs:
            return self.structs[key], self.sizes[key]
        body = self.struct_texts[name]
        body = re.sub(r"#if GAME_BIG_ENDIAN(.*?)#else(.*?)#endif", lambda m: m.group(1 if big else 2), body)
        tokens = re.findall(r"\w+|[{}\[\];*]", body)
        fields, at = {}, [0]

        def members(start, union):
            offset, size = start, 0
            while at[0] < len(tokens) and tokens[at[0]] != "}":
                word = tokens[at[0]]
                at[0] += 1
                if word == "const":
                    continue
                inner = None
                if word in ("union", "struct") and tokens[at[0]] == "{":
                    at[0] += 1
                    before = set(fields)
                    length = members(offset, word == "union")
                    at[0] += 1
                    if tokens[at[0]] != ";":    # a named one: its fields go under its name
                        label = tokens[at[0]]
                        at[0] += 1
                        for path in set(fields) - before:
                            fields[f"{label}.{path}"] = fields.pop(path)
                        fields[label] = (offset, "other", length, False, length)
                    at[0] += 1
                else:
                    if word == "struct":
                        inner = tokens[at[0]]
                        at[0] += 1
                        length = self.layout(inner, big)[1]
                        kind = "other"
                    else:
                        length, kind = WIDTHS[word], SHORT[word]
                    element, count = length, None
                    stars = 0
                    while tokens[at[0]] == "*":
                        at[0] += 1
                        stars += 1
                    label = tokens[at[0]]
                    at[0] += 1
                    while tokens[at[0]] == "[":
                        count = (count or 1) * int(tokens[at[0] + 1].rstrip("uU"), 0)
                        at[0] += 3
                    at[0] += 1
                    length = element * (count or 1)
                    fields[label] = (offset, kind, element, count is not None, length)
                    if inner:
                        for path, (o, *rest) in self.layout(inner, big)[0].items():
                            fields[f"{label}.{path}"] = (offset + o, *rest)
                if union:
                    size = max(size, length)
                else:
                    offset += length
                    size = offset - start
            return size

        total = members(0, False)
        self.structs[key], self.sizes[key] = fields, total
        return fields, total


# the game's RAMs, one after another in struct work_ram: the work RAM, and the spare part of the K052109's (1840-18FF)
RAMS = ((0x4000, 0x2000), (0x1840, 0xC0))
RAMS_SIZE = sum(size for _, size in RAMS)


def ram_offset(address):
    """Where an address is in struct work_ram, in the board's order"""
    before = 0
    for start, size in RAMS:
        if start <= address < start + size:
            return before + address - start
        before += size
    raise ValueError(f"{address:04X} is in none of the game's RAMs")


def check_headers(old, new, report):
    if "work_ram" not in new.struct_texts:
        report("ram.h", "no struct work_ram")
        return
    big, total = new.layout("work_ram")
    little, total_little = new.layout("work_ram", False)
    if (total, total_little) != (RAMS_SIZE, RAMS_SIZE):
        report("ram.h", f"struct work_ram is {total:#x} / {total_little:#x} bytes, not {RAMS_SIZE:#x}")
    for name, (kind, array) in old.variables.items():
        offset = ram_offset(old.addresses[name])
        for fields, order in ((big, "big"), (little, "little")):
            if name not in fields:
                report("ram.h", f"{name}: no field in struct work_ram ({order} endian)")
                continue
            at, field_kind, _, is_array, length = fields[name]
            wanted = offset if order == "big" else RAMS_SIZE - offset - length
            if at != wanted or field_kind != kind or is_array != array:
                report("ram.h", f"{name} ({order} endian): {field_kind} at {at:#x} (array {is_array}), the macro is "
                                f"{kind} at {wanted:#x} (array {array})")
    for name in old.struct_texts:    # the old C is a little-endian host's; the new also declares the board's order
        if name not in new.struct_texts:
            report("ram.h", f"struct {name} is gone")
            continue
        was, size = old.layout(name)
        little, little_size = new.layout(name, False)
        records, big_size = new.layout(name)
        if (was, size) != (little, little_size) or size != big_size:
            unlike = sorted(set(was.items()) ^ set(little.items()))[:4]
            report("ram.h", f"struct {name} differs on a little-endian host: {unlike}")
        if "#if GAME_BIG_ENDIAN" in new.struct_texts[name]:

            def fields(layout):    # (the padding and a nested structure's own entry are no field the C reaches)
                return {f for f in layout if not f.split(".")[-1].startswith("pad_")
                        and not any(other.startswith(f + ".") for other in layout)}

            unlike = [f for f in sorted(fields(little) & set(records))
                      if records[f] != (size - little[f][0] - little[f][4], *little[f][1:])]
            if unlike or fields(records) != fields(little):
                report("ram.h", f"struct {name}: the byte orders are no mirror: {unlike[:6]} "
                                f"{sorted(fields(records) ^ fields(little))[:6]}")
    for header in (old, new):
        for name, size in header.asserted.items():
            if name != "work_ram" and header.layout(name)[1] != size:
                report("ram.h", f"struct {name}: {header.layout(name)[1]} bytes computed, {size} asserted")
    if "OBJECT_ADDRESS" in old.text:
        found = re.search(r"#define OBJECT_ADDRESS\(n\) \((\w+?)u \+ \(n\) \* (\w+?)u\)", old.text)
        objects = big.get("objects")
        if not found or not objects or objects[0] + 0x4000 != int(found[1], 16) or objects[2] != int(found[2], 16) \
                or "#define OBJECT_NUMBER(n) (&ELEMENT(ram.objects, (n)))" not in new.text:
            report("ram.h", "OBJECT_NUMBER is not OBJECT_ADDRESS")
    if old.record_macros != new.record_macros:
        report("ram.h", f"RAM pointer macros differ: {set(old.record_macros.items()) ^ set(new.record_macros.items())}")
    if old.tables != new.tables:
        report("ram.h", "the tables differ")
    for name, value in old.addresses.items():
        if name not in old.variables and new.addresses.get(name) != value:
            report("ram.h", f"{name}_ADDRESS differs")

    def others(header):
        return {d for d in directives_of(header.text)
                if d.startswith("#define") and not re.match(r"#define \w+(_ADDRESS\b| RAM|\(index\) RAM)", d)}

    for line in sorted(others(old) - others(new)):
        if line.replace("ram((address)", "ram_at((address)") not in others(new) and "OBJECT_ADDRESS" not in line:
            report("ram.h", f"only in the old: {line}")


# ---- signatures ----

def pointer_type(words, stars):
    """('ptr', T), ('pp', T), 'p16', 'u16'..."""
    words = words.replace("const ", "").replace("static ", "")
    if words.startswith("struct "):
        return ("ptr" if stars == 1 else "pp", words.split()[1]) if stars else "other"
    short = SHORT.get(words, "other")
    return "p" + short[1:] if stars == 1 else "other" if stars else short


def old_type(words, stars):
    """the type as the old C has it: a record's pointer is a uint16_t"""
    words = words.replace("*", "").strip()
    if words.startswith("struct "):
        return "uint16_t" + "*" * (stars - 1)
    return words + "*" * stars


def signature(function):
    stars = function.type.count("*")
    return (pointer_type(function.type.replace("*", "").strip(), stars),
            [pointer_type(k, s) for k, s, *_ in function.params])


def plain_signature(function):
    return (old_type(function.type, function.type.count("*")),
            [(old_type(k, s), n) for k, s, n, *_ in function.params])


def is_pointer(kind):
    return isinstance(kind, tuple) and kind[0] == "ptr"


def bare(e):
    while e.kind == "paren":
        e = e.parts[0]
    return e


def called(e):
    return bare(e.parts[0]).value if e.kind == "call" and bare(e.parts[0]).kind == "name" else None


def for_conditions(text, node):
    """how many of a for's expressions are its condition (1, or 0 where it has only a step): a ';' comes before and
    after a condition"""
    if not node.expressions or not text[node.start:node.expressions[0].start].rstrip().endswith(";"):
        return 0
    if len(node.expressions) == 1 and not text[node.expressions[0].end:node.body[0].start].lstrip().startswith(";"):
        return 0    # (for (a; ; step))
    return 1


# ---- the canonical tree: a value is (tree, type) ----

def number_of(tree):
    """the value of a constant tree, or None"""
    if tree[0] in ("num", "k", "addr"):
        return tree[1]
    return None


def converted32(tree):
    """'tree' where it ends as a uint32_t: in a chain of + and - an address constant counts the same signed or not"""
    if tree[0] == "addr":
        return ("k", tree[1])
    if tree[0] == "bin" and tree[1] in ("+", "-"):
        return ("bin", tree[1], converted32(tree[2]), converted32(tree[3]))
    return tree


def reduce16(tree):
    """'tree' where only its value modulo 65536 matters"""
    if tree[0] == "cast" and tree[1] == "uint16_t":
        tree = tree[2]
    terms, total = [], [0]

    def add(node, sign):
        value = number_of(node)
        if value is not None:
            total[0] += sign * value
        elif node[0] == "bin" and node[1] in "+-" and len(node[1]) == 1:
            add(node[2], sign)
            add(node[3], sign if node[1] == "+" else -sign)
        elif node[0] == "un" and node[1] == "-":
            add(node[2], -sign)
        elif node[0] == "sum":
            total[0] += sign * node[2]
            for s, term in node[1]:
                add(term, sign * s)
        elif node[0] == "objaddr":
            total[0] += sign * 0x4A40
            terms.append((sign, ("bin", "*", node[1], ("num", 0x60, True))))
        else:
            terms.append((sign, node))

    add(tree, 1)
    constant = total[0] & 0xFFFF
    if not terms:
        return ("k", constant)
    if constant == 0 and len(terms) == 1 and terms[0][0] == 1:
        only = terms[0][1]
        return ("ternary", only[1], reduce16(only[2]), reduce16(only[3])) if only[0] == "ternary" else only
    return ("sum", tuple(terms), constant)


class Canon:
    def __init__(self, side, function, problem):
        self.side, self.new, self.function, self.problem = side, side.new, function, problem
        self.header = side.header
        self.types, self.constants, self.ordered = {}, {}, []
        for kind, stars, name, *_ in function.params:
            self.types[name] = pointer_type(kind, stars)
        for statement in (s for top in function.body for s in top.walk()):
            if statement.kind == "declare":
                for name, stars, _ in statement.names:
                    kind = pointer_type(statement.type, stars)
                    if self.types.get(name, kind) != kind:
                        self.fail(statement, f"{name} declared twice with two types")
                    self.types[name] = kind
        self.declared = {}

    def fail(self, node, what):
        if self.new:
            self.problem(what, self.side.text_of(self.function, node))

    def number(self, e):
        text = e.value
        return ("num", int(text.rstrip("uUlL"), 0), "u" in text.lower())

    def evaluate(self, e):
        tree, _ = self.value(e)
        tree = reduce16(tree)
        if tree[0] != "k":
            return None
        return tree[1] - 0x10000 if tree[1] >= 0x8000 else tree[1]

    def word(self, e, wanted=None):
        """'e' stored in a 16-bit place of type 'wanted' (u16, s16 or a pointer's)"""
        tree, kind = self.value(e)
        if wanted is not None:
            self.expect(e, kind, wanted)
        return reduce16(tree)

    def expect(self, node, kind, wanted):
        if not self.new:
            return
        if isinstance(wanted, tuple) or wanted in ("p16", "p32", "p8"):
            if kind != wanted and kind != "null":
                self.fail(node, f"{kind} where {wanted} is wanted")
        elif isinstance(kind, tuple) or kind == "null":
            self.fail(node, f"a pointer where a 16-bit number is wanted ({kind}, {wanted})")

    def plain(self, e):
        tree, kind = self.value(e)
        if isinstance(kind, tuple) and kind[0] == "ptr" or kind == "null":
            self.fail(e, "a pointer used as a number or a truth value")
        return tree

    def address_of(self, e):
        """the address of the lvalue 'e' (new side: ADDRESS(&e))"""
        e = bare(e)
        tree, _ = self.value(e)
        if tree[0] == "ram":
            return ("addr", self.header_old().addresses[tree[1]], "u16")
        if tree[0] == "elem":
            size = 1 if self.header_old().variables[tree[1]][0].endswith("8") else 2
            return reduce16(("bin", "+", ("k", self.header_old().addresses[tree[1]]),
                             ("bin", "*", tree[2], ("num", size, True))))
        self.fail(e, "the address of something this check does not know")
        return ("address of", tree)

    def header_old(self):
        return self.side.old_header

    def ram_variable(self, node, name):
        if name not in self.header_old().variables:
            self.fail(node, f"ram.{name} is no variable of the old ram.h")
            return ("unknown ram", name), "other"
        return ("ram", name), self.header_old().variables[name][0]

    def value(self, e):
        e = bare(e)
        kind = e.kind
        if kind == "number":
            return self.number(e), "num"
        if kind == "text":
            return ("text", e.value), "other"
        if kind == "name":
            return self.name(e)
        if kind == "member":
            return self.member(e)
        if kind == "call":
            return self.call(e)
        if kind == "index":
            array, index = bare(e.parts[0]), e.parts[1]
            tree, array_kind = self.value(array)
            element = self.header.tables.get(array.value, "other") if array.kind == "name" else "other"
            return ("index", tree, self.plain(index)), element
        if kind == "unary":
            return self.unary(e)
        if kind == "postfix":
            tree, operand = self.value(e.parts[0])
            if is_pointer(operand):
                self.fail(e, "arithmetic on a pointer")
            return ("post", e.value, tree), operand
        if kind == "cast":
            tree, operand = self.value(e.parts[0])
            if isinstance(operand, tuple) or operand == "null":
                self.fail(e, "a cast of a pointer")
            if e.value == "uint16_t" and (operand == "u16" or tree[0] == "addr" and tree[2] == "u16"):
                return tree, operand
            return ("cast", e.value, tree), SHORT.get(e.value, "other")
        if kind == "binary":
            return self.binary(e)
        if kind == "ternary":
            condition = self.plain(e.parts[0])
            one, k1 = self.value(e.parts[1])
            other, k2 = self.value(e.parts[2])
            if (is_pointer(k1) or is_pointer(k2)) and k1 != k2:
                self.fail(e, f"a ?: of {k1} and {k2}")
            return ("ternary", condition, one, other), k1 if k1 == k2 else "other"
        return self.assign(e), self.value(e.parts[0])[1]

    def name(self, e):
        name = e.value
        if name in self.types:
            return ("var", name), self.types[name]
        if name == "NULL":
            return ("null",), "null"
        old = self.header_old()
        if not self.new and name in old.variables:
            return ("ram", name), old.variables[name][0]
        if name.endswith("_ADDRESS") and name[:-8] in old.variables:
            if self.new:
                self.fail(e, f"{name} is no longer defined")
            return ("addr", old.addresses[name[:-8]], "u32"), "other"
        if self.new and name in old.variables:
            self.fail(e, f"{name} is no longer defined")
        if name in self.side.globals:
            return ("name", name), self.side.globals[name]
        return ("name", name), "other"

    def field(self, struct, address, path):
        fields = self.header.layout(struct)[0]
        if path not in fields:
            return ("field", struct, address, path), "other"
        _, kind, _, array, _ = fields[path]
        return ("field", struct, address, path), "other" if array else kind

    def data_kind(self, macro, path):
        """The type of a field of a record of the program's data, from the structure ram.h's macro points at"""
        found = re.search(rf"#define {macro}\(address\) \(\(const struct (\w+) \*\)", self.header.text)
        if not found:
            return "other"
        _, kind, _, array, _ = self.header.layout(found[1])[0].get(path, (0, "other", 0, False, 0))
        return "other" if array else kind

    def member(self, e):
        base, mark = bare(e.parts[0]), e.value
        if mark.startswith("."):
            if base.kind == "name" and base.value == "ram" and self.new and "ram" not in self.types:
                return self.ram_variable(e, mark[1:])
            tree, _ = self.value(base)
            if tree[0] == "field":
                return self.field(tree[1], tree[2], f"{tree[3]}.{mark[1:]}")
            if tree[0] == "rec":
                return ("rec", tree[1], tree[2], tree[3] + mark), "other"
            return ("member", tree, mark), "other"
        macro = called(base)
        if macro is not None and macro not in self.header.record_macros and macro != "AFTER" \
                and macro != "OBJECT_NUMBER" and macro not in self.side.signatures:
            return ("rec", macro, tuple(self.plain(a) for a in base.parts[1:]), mark[2:]), self.data_kind(macro, mark[2:])
        if macro in self.header.record_macros:
            return self.field(self.header.record_macros[macro], self.word(base.parts[1], "u16"), mark[2:])
        tree, kind = self.value(base)
        if self.new and is_pointer(kind):
            return self.field(kind[1], reduce16(tree), mark[2:])
        self.fail(e, f"-> on {kind}")
        return ("member", tree, mark), "other"

    def call(self, e):
        name, arguments = called(e), e.parts[1:]
        old = self.header_old()
        if name is None:
            return ("call", self.value(e.parts[0])[0], tuple(self.plain(a) for a in arguments)), "other"
        if not self.new:
            if name in old.variables:
                return ("elem", name, self.word(arguments[0])), old.variables[name][0]
            if name == "OBJECT_ADDRESS":
                return self.object_address(arguments[0], "u32"), "other"
            if name == "AT16":
                return ("at16", self.value(arguments[0])[0], self.evaluate(arguments[1])), "u16"
        else:
            if name == "ELEMENT":
                array = bare(arguments[0])
                if array.kind == "member" and array.value.startswith(".") and bare(array.parts[0]).value == "ram":
                    variable = array.value[1:]
                    if variable in old.variables and old.variables[variable][1]:
                        return ("elem", variable, self.word(arguments[1], "u16")), old.variables[variable][0]
                self.fail(e, "ELEMENT of what is no array")
            if name == "OBJECT_NUMBER":
                return self.object_address(arguments[0], "u16"), ("ptr", "object")
            if name == "ADDRESS":
                inner = bare(arguments[0])
                if inner.kind == "unary" and inner.value == "&":
                    target = bare(inner.parts[0])
                    if not (target.kind == "name" and target.value in self.types):
                        return self.address_of(target), "u16"
                tree, kind = self.value(inner)
                if not is_pointer(kind):
                    self.fail(e, f"ADDRESS of {kind}")
                if tree[0] == "objaddr":
                    tree = ("addr", tree[1], "u16") if isinstance(tree[1], int) else tree
                return tree, "u16"
            if name == "AFTER":
                tree, kind = self.value(arguments[0])
                if not is_pointer(kind):
                    self.fail(e, f"AFTER of {kind}")
                    return ("after", tree, self.value(arguments[1])[0]), kind
                size = self.header.layout(kind[1])[1]
                count = self.evaluate(arguments[1])
                if count is None:
                    step = ("bin", "*", self.plain(arguments[1]), ("num", size, True))
                else:
                    step = ("k", count * size & 0xFFFF)
                return reduce16(("bin", "+", reduce16(tree), step)), kind
            if name == "ACROSS16":
                tree, kind = self.value(arguments[0])
                size = {"u8": 1, "s8": 1, "u16": 2, "s16": 2, "u32": 4, "s32": 4}.get(kind)
                back = self.evaluate(arguments[1])
                if size is None or back is None:
                    self.fail(e, "ACROSS16 of an unknown size or place")
                    return ("across", tree, back), "u16"
                return ("at16", tree, size - back - 2), "u16"
        if name in self.header.record_macros:    # the macro as a value: the address, cut to 16 bits
            if not self.new:
                return ("pointer", name, self.word(arguments[0])), "other"
            return self.word(arguments[0], "u16"), ("ptr", self.header.record_macros[name])
        known = self.side.signatures.get(name)
        if known is None:
            found = tuple(self.plain(a) for a in arguments)
            if name in RUNTIME_WIDE:
                found = tuple(converted32(a) for a in found)
            return ("call", name, found), RUNTIME_RESULTS.get(name, "other")
        result, params = known
        if len(params) != len(arguments):
            self.fail(e, "the number of arguments")
        found = []
        for argument, param in zip(arguments, params):
            if param in ("u16", "s16") or is_pointer(param):
                found.append(self.word(argument, param))
            else:
                tree, kind = self.value(argument)
                self.expect(argument, kind, param)
                found.append(tree)
        found.extend(self.plain(a) for a in arguments[len(params):])
        return ("call", name, tuple(found)), result

    def object_address(self, argument, width):
        count = self.evaluate(argument)
        if count is not None:
            return ("addr", 0x4A40 + count * 0x60, width)
        return ("objaddr", self.plain(argument), width)

    def unary(self, e):
        mark = e.value
        if mark == "&":
            tree, kind = self.value(e.parts[0])
            if is_pointer(kind):
                pointed = ("pp", kind[1])
            else:
                pointed = "p" + kind[1:] if kind in ("u8", "u16", "u32") else "other"
            return ("addrof", tree), pointed
        tree, kind = self.value(e.parts[0])
        if mark == "*":
            if isinstance(kind, tuple) and kind[0] == "pp":
                return ("deref", tree), ("ptr", kind[1])
            if isinstance(kind, tuple):
                self.fail(e, "a record read through '*'")
            return ("deref", tree), "u" + kind[1:] if kind in ("p8", "p16", "p32") else "other"
        if isinstance(kind, tuple) and kind[0] == "ptr" or kind == "null":
            self.fail(e, f"'{mark}' on a pointer")
        if mark in ("++", "--"):
            return ("pre", mark, tree), kind
        return ("un", mark, tree), "bool" if mark == "!" else "other"

    def binary(self, e):
        mark = e.value
        one, k1 = self.value(e.parts[0])
        other, k2 = self.value(e.parts[1])
        pointers = [k for k in (k1, k2) if is_pointer(k) or k == "null"]
        compared = mark in ("==", "!=", "<", ">", "<=", ">=")
        if pointers:
            if mark not in ("==", "!=") or k1 != k2 and "null" not in (k1, k2):
                self.fail(e, f"'{mark}' between {k1} and {k2}")
        if compared:

            def short(tree, kind):
                if kind == "other" and tree[0] in ("addr", "k"):
                    return True
                if kind == "num":
                    return 0 <= tree[1] <= 0xFFFF
                return kind in UNSIGNED16 or is_pointer(kind)

            if short(one, k1) and short(other, k2):
                one, other = [("k", number_of(t) & 0xFFFF) if number_of(t) is not None else t for t in (one, other)]
        kind = "bool" if compared or mark in ("&&", "||") else "other"
        if mark in ("+", "-") and any(t[0] == "num" and t[2] or t[0] == "addr" and t[2] == "u32" for t in (one, other)):
            one, other = converted32(one), converted32(other)    # (with an unsigned operand the sum is unsigned)
        return ("bin", mark, one, other), kind

    def assign(self, e, statement=False):
        mark = e.value
        target, kind = self.value(e.parts[0])
        wide = kind in ("u16", "s16") or is_pointer(kind)
        if is_pointer(kind) and mark != "=":
            self.fail(e, "arithmetic on a pointer")
        if wide and mark == "=":
            return ("assign", "=", target, self.word(e.parts[1], kind))
        if wide and mark in ("+=", "-="):
            return ("assign", "=", target, reduce16(("bin", mark[0], target, self.plain(e.parts[1]))))
        value, value_kind = self.value(e.parts[1])
        self.expect(e, value_kind, kind if kind != "other" else "u32")
        return ("assign", mark, target, value)

    def effect(self, e):
        """an expression whose value nobody takes"""
        inner = bare(e)
        if inner.kind == "assign":
            return self.assign(inner)
        if inner.kind in ("postfix", "unary") and inner.value in ("++", "--"):
            target, kind = self.value(inner.parts[0])
            if is_pointer(kind):
                self.fail(e, "arithmetic on a pointer")
            if kind in ("u16", "s16"):
                return ("assign", "=", target, reduce16(("bin", inner.value[0], target, ("k", 1))))
            return ("step", inner.value, target)
        return self.value(inner)[0]

    # ---- statements: (kind, trees, statements, the node) ----

    def statements(self, nodes):
        found = []
        for node in nodes:
            made = self.statement(node)
            found.extend(made)
        return tuple(found)

    def statement(self, node):
        kind = node.kind
        if kind == "declare":
            found = []
            for name, stars, value in node.names:
                declared = old_type(node.type, stars)
                start = None
                if value is not None:
                    tree, value_kind = self.value(value)
                    wanted = self.types[name]
                    wide = wanted in ("u16", "s16") or is_pointer(wanted)
                    self.expect(value, value_kind, wanted)
                    if value_kind == "null":
                        start = 0
                    elif wide and reduce16(tree)[0] == "k":
                        start = reduce16(tree)[1]
                    elif tree[0] == "num":
                        start = tree[1]
                    else:
                        found.append(("init", (name, reduce16(tree) if wide else tree), (), node))
                        start = "in order"
                if isinstance(start, int) and node not in self.function.body:
                    found.append(("init", (name, start), (), node))    # (in a block: it starts anew each time)
                if name in self.declared:
                    self.fail(node, f"{name} declared twice")
                self.declared[name] = (declared, start)
            return found
        if kind == "expression":
            return [("expression", (self.effect(node.expressions[0]),), (), node)]
        if kind == "return":
            if not node.expressions:
                return [("return", (), (), node)]
            result = signature(self.function)[0]
            if result in ("u16", "s16") or is_pointer(result):
                return [("return", (self.word(node.expressions[0], result),), (), node)]
            tree, value_kind = self.value(node.expressions[0])
            self.expect(node, value_kind, result)
            return [("return", (tree,), (), node)]
        if kind == "jump":
            if node.value == "goto":
                self.fail(node, "a goto, which the NULL analysis does not follow")
            return [("jump", (node.value,), (), node)]
        if kind == "case":
            return [("case", tuple(self.plain(x) for x in node.expressions), (), node)]
        if kind == "block":
            return [("block", (), self.statements(node.body), node)]
        if kind == "for":
            start = self.statements(node.other)
            trees = []
            conditions = for_conditions(self.side.source(self.function), node)
            for place, x in enumerate(node.expressions):
                trees.append(("condition", self.plain(x)) if place < conditions else ("step", self.effect(x)))
            return [("for", tuple(trees), (("block", (), start, node),
                                           ("block", (), self.statements(node.body), node)), node)]
        trees = tuple(self.plain(x) for x in node.expressions)
        parts = [("block", (), self.statements(node.body), node)]
        if node.other:
            parts.append(("block", (), self.statements(node.other), node))
        return [(kind, trees, tuple(parts), node)]


# ---- what is read before it is set (NULL), and which incoming values are read ----

class Flow:
    """A variable's state is where its value may come from: ('N', where) a NULL start, ('E', i) parameter i as it came
    in; empty: set. 'mark' records the use of a value"""

    def __init__(self, function, summaries, signatures, text):
        self.function, self.summaries, self.signatures, self.text = function, summaries, signatures, text
        self.observed, self.out, self.result, self.bad = set(), {}, frozenset(), []
        self.pointed, self.locals = {}, set()
        state = {}
        for i, (_, stars, name, *_) in enumerate(function.params):
            self.locals.add(name)
            if stars and name.startswith("p_"):
                self.pointed[name] = i
                state["*" + name] = frozenset([("E", i)])
            else:
                state[name] = frozenset([("E", i)])
        for statement in (s for top in function.body for s in top.walk()):
            if statement.kind == "declare":
                self.locals.update(name for name, *_ in statement.names)
        self.breaks, self.continues = [], []
        end = self.run(function.body, state)
        if end is not None:
            self.leave(end)

    def leave(self, state):
        for name, i in self.pointed.items():
            self.out[i] = self.out.get(i, frozenset()) | state.get("*" + name, frozenset())

    def mark(self, origins, node):
        for origin in origins:
            if origin[0] == "N":
                self.bad.append((node, origin[1]))
            else:
                self.observed.add(origin[1])

    def place(self, e):
        """the key of the variable or *p_x that 'e' is, or None"""
        e = bare(e)
        if e.kind == "name" and e.value in self.locals:
            return e.value
        if e.kind == "unary" and e.value == "*":
            inner = bare(e.parts[0])
            if inner.kind == "name" and inner.value in self.pointed:
                return "*" + inner.value
        return None

    def value(self, e, state):
        """where the value of 'e' comes from when it is only copied"""
        e = bare(e)
        place = self.place(e)
        if place is not None:
            return state.get(place, frozenset())
        if e.kind == "assign":
            return self.assign(e, state)
        if e.kind == "call":
            return self.call(e, state)
        if e.kind == "ternary":
            self.use(e.parts[0], state)
            return self.value(e.parts[1], state) | self.value(e.parts[2], state)
        for part in e.parts:
            if e.kind == "unary" and e.value == "&":
                key = self.place(part)
                if key is not None:    # its address taken other than for a call: read
                    self.mark(state.get(key, frozenset()), e)
                    state[key] = frozenset()
                    continue
            self.use(part, state)
        return frozenset()

    def use(self, e, state):
        self.mark(self.value(e, state), e)

    def assign(self, e, state):
        target = self.place(e.parts[0])
        if e.value == "=":
            origins = self.value(e.parts[1], state)
            if target is None:
                self.use_inside(e.parts[0], state)
                self.mark(origins, e)
                return frozenset()
            state[target] = origins
            return origins
        self.use(e.parts[0], state)
        self.use(e.parts[1], state)
        return frozenset()

    def use_inside(self, target, state):
        target = bare(target)
        for part in target.parts:
            self.use(part, state)

    def call(self, e, state):
        name, arguments = called(e), e.parts[1:]
        if name not in self.summaries:
            if name is None:
                self.use(e.parts[0], state)
            for argument in arguments:
                self.use(argument, state)
            return frozenset()
        observed, out, result = self.summaries[name]
        params = self.signatures[name][1]
        before, places = {}, {}
        for i, argument in enumerate(arguments):
            inner = bare(argument)
            by_address = i < len(params) and (params[i] in ("p8", "p16", "p32")
                                              or isinstance(params[i], tuple) and params[i][0] == "pp")
            key = None
            if by_address and inner.kind == "unary" and inner.value == "&":
                key = self.place(inner.parts[0])
            elif by_address and inner.kind == "name" and inner.value in self.pointed:
                key = "*" + inner.value
            if key is not None:
                places[i], before[i] = key, state.get(key, frozenset())
            else:
                before[i] = self.value(argument, state)
            if i in observed:
                self.mark(before[i], e)

        def followed(origins):
            found = set()
            for origin in origins:
                if origin[0] == "N":
                    found.add(origin)
                else:
                    found |= before.get(origin[1], frozenset())
            return frozenset(found)

        written = {}
        for i, key in places.items():
            written[key] = written.get(key, frozenset()) | followed(out.get(i, frozenset()))
        state.update(written)
        return followed(result)

    @staticmethod
    def join(*states):
        found = None
        for state in states:
            if state is None:
                continue
            if found is None:
                found = dict(state)
            else:
                for key, origins in state.items():
                    found[key] = found.get(key, frozenset()) | origins
        return found

    def run(self, nodes, state):
        for node in nodes:
            if state is None and node.kind not in ("case", "block"):
                continue
            state = self.step(node, state)
        return state

    def step(self, node, state):
        kind = node.kind
        if kind == "declare":
            for name, stars, value in node.names:
                unset = frozenset([("N", f"{self.function.name}'s {name}")])
                if value is None:
                    state[name] = unset if stars else frozenset()
                else:
                    inner = bare(value)
                    null = inner.kind == "name" and inner.value == "NULL"
                    state[name] = unset if null else self.value(value, state)
        elif kind == "expression":
            self.value(node.expressions[0], state)
            if called(bare(node.expressions[0])) in NORETURN:
                return None
        elif kind == "return":
            if node.expressions:
                self.result |= self.value(node.expressions[0], state)
            self.leave(state)
            return None
        elif kind == "block":
            return self.run(node.body, state)
        elif kind == "if":
            self.use(node.expressions[0], state)
            one = self.run(node.body, dict(state))
            other = self.run(node.other, dict(state))
            return self.join(one, other)
        elif kind == "switch":
            self.use(node.expressions[0], state)
            self.breaks.append([])
            body = node.body[0].body if node.body and node.body[0].kind == "block" else node.body
            current, default = None, False
            for inner in body:
                if inner.kind == "case":
                    current = self.join(current, state)
                    default = default or not inner.expressions
                elif current is not None or inner.kind == "block":
                    current = self.step(inner, current)
            found = self.breaks.pop()
            return self.join(current, *found, None if default else state)
        elif kind in ("while", "for", "do"):
            return self.loop(node, state)
        elif kind == "jump":
            if node.value == "break" and self.breaks:
                self.breaks[-1].append(state)
                return None
            if node.value == "continue" and self.continues:
                self.continues[-1].append(state)
                return None
        return state

    def loop(self, node, state):
        conditions, steps = [], []
        if node.kind == "for":
            for inner in node.other:
                state = self.step(inner, state)
            # (which of the two a single expression is does not change what may be read)
            conditions = node.expressions[:for_conditions(self.text, node)]
            steps = node.expressions[len(conditions):]
        else:
            conditions = node.expressions
        head = dict(state)
        while True:
            self.breaks.append([])
            self.continues.append([])
            entry = dict(head)
            if node.kind != "do":
                for c in conditions:
                    self.use(c, entry)
            left = dict(entry) if conditions else None    # (for (;;) ends only at a break)
            end = self.run(node.body, entry)
            end = self.join(end, *self.continues.pop())
            if end is not None:
                for x in steps:
                    self.value(x, end)
                if node.kind == "do":
                    for c in conditions:
                        self.use(c, end)
                    left = dict(end)
            elif node.kind == "do":
                left = None
            breaks = self.breaks.pop()
            again = self.join(head, end)
            if again == head:
                return self.join(left, *breaks)
            head = again


def summarize(functions, signatures, sources):
    """name -> (the parameters whose incoming value is used, the origins each uint16_t * parameter leaves, the
    result's origins), followed through the calls until nothing changes"""
    summaries = {name: (frozenset(), {}, frozenset()) for name in functions}
    callers = {name: set() for name in functions}
    for name, function in functions.items():
        for statement in (s for top in function.body for s in top.walk()):
            for x in statement.expressions + [v for _, _, v in statement.names if v is not None]:
                for node in x.walk():
                    if called(node) in callers:
                        callers[called(node)].add(name)
    waiting, bad = dict.fromkeys(functions), {}
    while waiting:
        name = next(iter(waiting))
        del waiting[name]
        flow = Flow(functions[name], summaries, signatures, sources(functions[name]))
        bad[name] = flow.bad
        found = (frozenset(flow.observed), flow.out, flow.result)
        if found != summaries[name]:
            summaries[name] = found
            waiting.update(dict.fromkeys(callers[name]))
    return summaries, bad


# ---- a side: the old C or the new ----

class Side:
    def __init__(self, folder, new, old_header, pool):
        self.folder, self.new = folder, new
        self.header = Header(os.path.join(folder, "ram.h"))
        self.old_header = old_header or self.header
        paths = []
        for root, folders, files in os.walk(folder):
            folders[:] = sorted(f for f in folders if f not in SKIPPED_FOLDERS)
            paths += [os.path.join(root, f) for f in sorted(files) if f.endswith(".c") and f not in SKIPPED_FILES]
        self.names = [os.path.relpath(p, folder).replace("\\", "/") for p in paths]
        self.texts, self.functions, self.files, self.failures = {}, {}, {}, []
        for name, (text, functions, error) in zip(self.names, pool.map(parse_file, paths)):
            self.texts[name], self.files[name] = text, []
            if error:
                self.failures.append((name, error))
            for function in functions:
                if function.body is None:
                    continue
                key = re.sub(r"^\w+_ORIGINAL\((\w+)\)$", r"\1", function.name)
                if key in self.functions:
                    self.failures.append((name, f"{key} defined twice"))
                self.functions[key] = function
                self.files[name].append(key)
        self.home = {key: name for name, keys in self.files.items() for key in keys}
        self.signatures = {key: signature(f) for key, f in self.functions.items()}
        with open(os.path.join(folder, "game.h"), encoding="utf-8") as file:
            self.game = file.read()
        self.prototypes, self.globals, self.other_lines = {}, {}, []
        for line in strip_comments(self.game).split("\n"):
            line = line.strip()
            if re.match(r"extern (const )?\w+ \w+;$", line):
                words = line.rstrip(";").split()
                self.globals[words[-1]] = SHORT.get(words[-2], "other")
            if line.endswith(");") and not line.startswith(("#", "extern")):
                function = parse(line)[0]
                self.prototypes[function.name] = function
            elif line and not line.startswith("#") and not re.match(r"struct \w+;$", line):
                self.other_lines.append(line)
        for key, function in self.prototypes.items():
            self.signatures.setdefault(key, signature(function))

    def source(self, function):
        return self.texts[self.home[re.sub(r"^\w+_ORIGINAL\((\w+)\)$", r"\1", function.name)]]

    def text_of(self, function, node):
        text = " ".join(self.source(function)[node.start:node.end].split())
        return text if len(text) <= 240 else text[:240] + " ..."


def dead_locals(function, summaries, signatures):
    """the locals that are never read: only assigned, or passed by address to parameters whose incoming value the
    callee does not use"""
    names = {n for top in function.body for s in top.walk() if s.kind == "declare" for n, *_ in s.names}
    live = set()

    def look(e):
        e = bare(e)
        if e.kind == "name":
            live.add(e.value)
            return
        if e.kind == "assign" and e.value == "=" and bare(e.parts[0]).kind == "name":
            look(e.parts[1])
            return
        if e.kind == "call" and called(e) in summaries:
            observed = summaries[called(e)][0]
            for i, argument in enumerate(e.parts[1:]):
                inner = bare(argument)
                if not (inner.kind == "unary" and inner.value == "&" and bare(inner.parts[0]).kind == "name"
                        and i not in observed):
                    look(argument)
            return
        for part in e.parts:
            look(part)

    for top in function.body:
        for statement in top.walk():
            if statement.kind == "declare":
                for _, _, value in statement.names:
                    if value is not None:
                        look(value)
            else:
                for x in statement.expressions:
                    look(x)
    return names - live


def equal(a, b, dead, renamed):
    """'a' (old) and 'b' (new) the same tree, but for dead dummies passed by address"""
    if a == b:
        return True
    if not (isinstance(a, tuple) and isinstance(b, tuple)) or len(a) != len(b):
        return False
    if len(a) == 2 and a[0] == b[0] == "addrof" and a[1][0] == b[1][0] == "var" \
            and a[1][1] in dead[0] and b[1][1] in dead[1]:
        renamed[0].add(a[1][1])
        renamed[1].add(b[1][1])
        return True
    return all(equal(x, y, dead, renamed) for x, y in zip(a, b))


def differ(old, new, dead, renamed):
    """the first pair of statements that differ, deepest first: (old node, new node, old tree, new tree) or None"""
    for i in range(max(len(old), len(new))):
        if i >= len(old):
            return None, new[i][3], None, new[i][1]
        if i >= len(new):
            return old[i][3], None, old[i][1], None
        a, b = old[i], new[i]
        if a[0] != b[0] or not equal(a[1], b[1], dead, renamed):
            return a[3], b[3], (a[0], a[1]), (b[0], b[1])
        if len(a[2]) != len(b[2]) and a[0] != "block":
            return a[3], b[3], a[0], b[0]
        inner = differ(a[2], b[2], dead, renamed)
        if inner is not None:
            return inner
    return None


def first_difference(a, b):
    """the smallest pair of trees in which 'a' and 'b' differ"""
    while isinstance(a, tuple) and isinstance(b, tuple) and len(a) == len(b):
        unlike = [(x, y) for x, y in zip(a, b) if x != y]
        if len(unlike) != 1 or not all(isinstance(t, tuple) for t in unlike[0]):
            break
        a, b = unlike[0]
    return a, b


def compare_files(old, new, report):
    if old.names != new.names:
        report("files", f"only old: {sorted(set(old.names) - set(new.names))}, "
                        f"only new: {sorted(set(new.names) - set(old.names))}")
    texts = [(n, old.texts[n], new.texts[n]) for n in old.names if n in new.texts]
    texts.append(("game.h", old.game, new.game))
    for name, a, b in texts:
        for what, of in (("comments", comments_of), ("# lines", directives_of)):
            one, other = of(a), of(b)
            if one != other:
                lines = list(difflib.unified_diff(one, other, lineterm="", n=0))[2:8]
                report(name, f"the {what} differ: {lines}")
    for name in old.names:
        if name in new.files and old.files[name] != new.files[name]:
            report(name, f"functions differ: only old {sorted(set(old.files[name]) - set(new.files[name]))}, only new "
                         f"{sorted(set(new.files[name]) - set(old.files[name]))}, or their order")
    if old.other_lines != new.other_lines:
        report("game.h", f"other lines differ: {list(difflib.unified_diff(old.other_lines, new.other_lines))[2:8]}")
    if set(old.prototypes) != set(new.prototypes):
        report("game.h", f"prototypes only old or only new: {sorted(set(old.prototypes) ^ set(new.prototypes))}")
    for side, label in ((old, "old"), (new, "new")):
        for key, prototype in side.prototypes.items():
            function = side.functions.get(key)
            if function is not None:
                stars = [(k, s, n) for k, s, n, *_ in function.params]
                if prototype.type != function.type or [(k, s, n) for k, s, n, *_ in prototype.params] != stars:
                    report("game.h", f"{label}: the prototype of {key} is not its definition")
    for key, prototype in old.prototypes.items():
        if key in new.prototypes and plain_signature(prototype) != plain_signature(new.prototypes[key]):
            report("game.h", f"{key}: old {plain_signature(prototype)}, new {plain_signature(new.prototypes[key])}")


def main():
    if len(sys.argv) != 3:
        raise SystemExit("Usage: python tools/check_open_ram.py OLD_DIR NEW_DIR")
    started = stage = time.time()

    def lap(what):
        nonlocal stage
        print(f"{what}: {time.time() - stage:.1f} s", file=sys.stderr, flush=True)
        stage = time.time()

    problems = []
    free_threaded = not getattr(sys, "_is_gil_enabled", lambda: True)()
    with (ThreadPoolExecutor if free_threaded else ProcessPoolExecutor)(max_workers=4) as pool:
        old = Side(sys.argv[1], False, None, pool)
        new = Side(sys.argv[2], True, old.header, pool)
    lap("parse")

    def report(where, what):
        problems.append((where, "", what))

    for side in (old, new):
        for name, error in side.failures:
            report(name, f"{side.folder}: {error}")
    check_headers(old.header, new.header, report)
    compare_files(old, new, report)
    old_summaries, _ = summarize(old.functions, old.signatures, old.source)
    new_summaries, unset = summarize(new.functions, new.signatures, new.source)
    lap("flow")

    compared = dummies = 0
    for key, first in old.functions.items():
        second = new.functions.get(key)
        if second is None:
            continue
        compared += 1
        where = old.home[key]
        found = []

        def problem(what, text):
            if (what, text) not in found:
                found.append((what, text))

        one, two = Canon(old, first, problem), Canon(new, second, problem)
        try:
            a, b = one.statements(first.body), two.statements(second.body)
        except (KeyError, IndexError, AttributeError, TypeError) as error:
            problems.append((where, key, f"the check cannot read this function: {error!r}"))
            continue
        for what, text in found:
            problems.append((where, key, f"{what}\n      new: {text}"))
        reads = {}
        for node, origin in unset.get(key, []):
            reads.setdefault(origin, []).append(node)
        for origin, nodes in sorted(reads.items()):
            problems.append((where, key, f"a NULL start ({origin}) may be read before it is set\n      new: "
                                         f"{new.text_of(second, nodes[0])} (and {len(set(nodes)) - 1} more places)"))
        if plain_signature(first) != plain_signature(second):
            problems.append((where, key, f"signature: old {plain_signature(first)}, new {plain_signature(second)}"))
        dead = (dead_locals(first, old_summaries, old.signatures), dead_locals(second, new_summaries, new.signatures))
        renamed = (set(), set())
        difference = differ(a, b, dead, renamed)
        if difference is not None:
            x, y, tree_x, tree_y = difference
            small = first_difference(tree_x, tree_y)
            problems.append((where, key, "statements differ\n      old: "
                             f"{old.text_of(first, x) if x else '(nothing)'}\n      new: "
                             f"{new.text_of(second, y) if y else '(nothing)'}\n      trees: {str(small[0])[:200]}  |  "
                             f"{str(small[1])[:200]}"))
        dummies += len(renamed[1] - renamed[0])
        # declarations, after the statements have said which dummies are renamed
        for name in sorted(set(one.declared) | set(two.declared)):
            p, q = one.declared.get(name), two.declared.get(name)
            if p is not None and q is not None:
                if p == q:
                    continue
            elif p is None and name in renamed[1] and q[1] in (0, None):
                continue
            elif q is None and name in renamed[0] and p[1] in (0, None):
                continue
            problems.append((where, key, f"declaration of {name}: old {p}, new {q} (type, start)"))
    lap("compare")

    for where, key, what in problems:
        print(f"{where}: {key}{': ' if key else ''}{what}")
    functions = len({k for _, k, _ in problems if k})
    total = time.time() - started
    if problems:
        print(f"check_open_ram: {len(problems)} differences ({functions} functions) in {compared} compared functions, "
              f"{total:.0f} s")
        sys.exit(1)
    print(f"check_open_ram: {compared} functions in {len(new.names)} files say the same ({dummies} dummies renamed), "
          f"{total:.0f} s")


if __name__ == "__main__":
    main()
