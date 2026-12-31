"""Every function of this checkout's C against the verified version's (main's 9053c56c), with no compiler: both in tools/c_model.py,
the same state of the game in both, the same function called, and all it leaves compared: the work RAM, the tiles and the layers, the
sprites, the palettes, the settings, the sounds asked for. The verified version runs on the model of the arcade's board, this one on its own
runtime; a function whose parameters changed is called from inside a caller that did not (an object's type from its list, a game's step).
One that takes an object and no more is called by itself too, with an object of the types that come to it: the ones before it work out again
the distances and directions a state gives.

  build/verified/      the verified version (git show 9053c56c, whole); its symbols.txt says which function here is which of its own
  --states FILE...     real states of plays (pickles of [(play, frame, state)]), changed in the fields that choose what runs. What each line
                       needs is read from its conditions (tools/ways_in.py); the values are the ones real states have there, or what the
                       data says (plain_rules/indexes.py, the ROM's records). What no condition asks for is changed too, half of the times:
                       else it has one value in all the few states that come so far down, and a fault that needs another is never seen
  --seconds, --keep    looks for lines not run yet, and keeps what was run and found; --also goes on from what other runs kept
  --deep N             each function in N runs of its own, with the values it compares at their limits
  --replay K/N         the kept cases again: after a change of the C, this alone; --after F runs F whole frames more from each, and says the
                       states a frame hands to the next that no case has (tools/values_given.py reads the same, and runs nothing)
  --faults N           plants N faults one at a time and says how many the kept cases see
  --switches           runs nothing: each case of each switch, and each entry of the ROM's tables of code, goes to the same function in both
  --left FILE          what no run entered, by file

A state the original could never have proves nothing. It is told apart by the verified version itself: it stops, or has no case for it; the
function to blame reads past a table's end; or a link the STATE holds leads to no object, and with it led to one, and nothing else changed,
both are the same. Those print as APART, with the reason. An APART is still a difference that was seen: read the list. The game's own code
passes places of its data as objects (stage_7_boss_charging) and reads past its tables (the map of stage 6), and neither is an excuse"""
import argparse, ast, hashlib, operator, pickle, random, re, shutil, sys, threading, time, zlib
from collections import Counter, defaultdict
from pathlib import Path
ROOT = Path(__file__).resolve().parent.parent
sys.path[:0] = [str(ROOT / "tools")]
import both_versions as T
from plain_rules import indexes
import ways_in

BOARD_CONTROL = 0x1FC2              # (its two low bits: what is at 2000-3FFF)
OBJECT_SIZE, OBJECTS = 0x60, 0x4A40
LAST_COUNTERS = 0x4A15              # what gauges_count_delays, run before the game's mode in every frame, leaves in the register Y
LISTS = {0: ("run_enemies", 14, 22), 1: ("run_list_1_objects", 22, 32), 2: ("run_child_objects", 8, 14), 3: ("run_stage_event", 32, 33)}
CLEAN = lambda t: re.sub(r"/\*.*?\*/", lambda m: "\n" * m[0].count("\n"), t, flags=re.S)
FUNCTION = re.compile(r"^(?:static |inline )*[a-z][^\n;=]*?\b(\w+)\(([^\n;]*)\)\n\{\n(.*?)^\}", re.S | re.M)


def functions_of(text):
    """[(name, parameters, body, line)] of the C's functions, kept from one run to the next"""
    path = T.KEEP / (hashlib.sha1(text.encode()).hexdigest()[:20] + ".functions")
    if path.exists():
        return pickle.loads(path.read_bytes())
    clean = CLEAN(text)
    found = [(f[1], f[2], f[3], clean.count("\n", 0, f.start()) + 1) for f in FUNCTION.finditer(clean)]
    path.write_bytes(pickle.dumps(found))
    return found


class Source:
    """What this checkout's C says: its functions, their lines, the places of its fields"""

    def __init__(self, side, folder):
        self.side, m = side, side.m
        heads = CLEAN("\n".join(p.read_text(encoding="utf-8") for p in sorted(Path(folder).rglob("*.h"))))
        self.constants = constants(CLEAN((ROOT / "runtime/include/game/support.h").read_text(encoding="utf-8")) + heads)
        # X_NUMBER(n): its struct and where the first is; X_of(record): its struct and the field that links to it
        self.numbered = {m[0]: (m[1].lower(), m[2]) for m in re.findall(r"^#define (\w+)_NUMBER\(n\) AFTER\((\w+)\(ADDRESS\(&ram\.(\w+)\)\), \(n\)\)", heads, re.M)}
        self.links = {m[1]: (m[0], m[2].split("*")[-1] if "*" in m[2] else None, m[3]) for m in re.findall(
            r"^static inline (?:const )?struct (\w+) \*(\w+)\(([^)]*)\)\n\{\n\treturn \w+\(((?:ram\.|\w+->)[\w.]+)\);\n\}", heads, re.M)}
        self.structs = [s for s, _ in self.numbered.values()]
        self.body, self.parameters, self.line, self.file = {}, {}, {}, {}
        for name, parameters, body, line in functions_of((side.work / "all.c").read_text(encoding="utf-8")):
            self.body[name], self.parameters[name], self.line[name] = body, parameters, line
        for p in Path(folder).rglob("*.c"):
            for name in re.findall(r"^(?:static |inline )*[a-z][^\n;=]*?\b(\w+)\([^\n;]*\)\n\{$", p.read_text(encoding="utf-8"), re.M):
                self.file[name] = p.relative_to(folder).as_posix()
        self.calls = {n: {w for w in re.findall(r"\b(\w+)\(", b) if w in self.body and w != n} for n, b in self.body.items()}

    def value(self, text):
        text = re.sub(r"\b(0[xX][0-9a-fA-F]+|\d+)[uU]?[lL]*\b", r"\1", text.strip()).replace("/", "//")
        try:
            return number(text, self.constants)
        except Exception:
            return None

    def place(self, struct, path):
        """A field's place in its record, and its size"""
        try:
            o, n, _ = self.side.m.field(struct, path)
        except (KeyError, AttributeError, TypeError, ValueError):
            return None
        whole = self.side.m.type(struct).size
        return (whole - o - n, n) if n <= 2 else None

    def offset(self, struct, path):
        """Where a field starts, of any size"""
        o, n, _ = self.side.m.field(struct, path)
        return self.side.m.type(struct).size - o - n

    def kind_of(self, place):
        """The bytes of a place of the state (ram.x, object->x) and whether it has a sign"""
        if place.startswith("ram."):
            struct, path = "work_ram", place[4:]
        else:
            path = place.rsplit("->", 1)[1]
            struct = "object"
        for struct in (struct, "player_values", *self.structs):
            try:
                o, n, signed = self.side.m.field(struct, path)
                break
            except (KeyError, AttributeError, TypeError, ValueError):
                continue
        else:
            return None, None
        return (n, bool(signed)) if n in (1, 2) else (None, None)

    def reached(self, roots):
        seen, todo = set(), list(roots)
        if wrong := set(todo) - self.calls.keys():
            raise ValueError(f"no function of this C: {wrong}")       # (a name changed: what hangs from it would go without being called)
        while todo:
            f = todo.pop()
            if f not in seen:
                seen.add(f); todo += self.calls[f]
        return seen

    def handlers(self):
        """The function each type of object of each list goes to"""
        out = {}
        for l, (f, _, _) in LISTS.items():
            for t, called in self.switched(f).items():
                out.setdefault((l, t & 0x7F), set()).update(called)
        return out

    def switched(self, f):
        """What a function with one switch calls for each value"""
        out, labels = {}, []
        for line in self.body[f].splitlines():
            if m := re.match(r"\s*case (\w+):", line):
                labels.append(self.value(m[1])); continue
            for m in re.finditer(r"\b(\w+)\(", line):
                if m[1] in self.body:
                    for t in labels:
                        out.setdefault(t, set()).add(m[1])
            if "break;" in line or "return;" in line:
                labels = []
        return out


TWO = {ast.Add: operator.add, ast.Sub: operator.sub, ast.Mult: operator.mul, ast.FloorDiv: operator.floordiv, ast.Mod: operator.mod,
       ast.LShift: operator.lshift, ast.RShift: operator.rshift, ast.BitAnd: operator.and_, ast.BitOr: operator.or_, ast.BitXor: operator.xor}
ONE = {ast.USub: operator.neg, ast.UAdd: operator.pos, ast.Invert: operator.invert}


def number(text, known):
    """What a sum of numbers, constants and the heads' macros of numbers comes to; ValueError if it is anything else"""
    def of(node):
        if isinstance(node, ast.Constant) and type(node.value) is int:
            return node.value
        if isinstance(node, ast.Name) and type(known.get(node.id)) is int:
            return known[node.id]
        if isinstance(node, ast.UnaryOp) and type(node.op) in ONE:
            return ONE[type(node.op)](of(node.operand))
        if isinstance(node, ast.BinOp) and type(node.op) in TWO:
            return TWO[type(node.op)](of(node.left), of(node.right))
        if isinstance(node, ast.Call) and isinstance(node.func, ast.Name) and callable(known.get(node.func.id)) and not node.keywords:
            return known[node.func.id](*map(of, node.args))
        raise ValueError(text)
    try:
        return of(ast.parse(text.strip(), mode="eval").body)
    except (SyntaxError, ZeroDivisionError, TypeError) as error:
        raise ValueError(text) from error


def macro(parameters, text, known):
    ast.parse(text.strip(), mode="eval")        # (SyntaxError here, not at the first use)
    return lambda *given: number(text, {**known, **dict(zip(parameters, given, strict=True))})


def constants(heads):
    found = {"PIXELS": lambda n: n << 8, "SCREEN_LEFT": 0x40, "SCREEN_RIGHT": 0x180}
    for m in re.finditer(r"^#define (\w+)\s+(0x[0-9A-Fa-f]+|\d+)u?\s*$", heads, re.M):
        found[m[1]] = int(m[2], 0)
    for m in re.finditer(r"^#define (\w+)\((\w+(?:, \w+)*)\) +(.+)$", heads, re.M):
        if not re.search(r"->|&(?!&)|\*\)|\bram\b|AFTER|sizeof|struct", m[3]):
            try:
                found.setdefault(m[1], macro(m[2].split(", "), re.sub(r"(?<=[0-9A-Fa-f])u", "", m[3]), found))
            except SyntaxError:
                pass
    for m in re.finditer(r"enum\s*\w*\s*\{(.*?)\}", heads, re.S):
        v = -1
        for item in m[1].split(","):
            if item := item.strip():
                n, _, e = item.partition("=")
                try:
                    v = number(e.strip().rstrip("u"), found) if e else v + 1
                except Exception:
                    continue
                found[n.strip()] = v
    return found


class Lines:
    """The lines of the C each side has run"""

    def __init__(self, sides):
        self.of, self.left, self.new, self.undone = {}, {}, [], 0
        self.total = {}
        mon = sys.monitoring
        self.tool = mon.COVERAGE_ID
        mon.use_tool_id(self.tool, "against")
        for side in sides:
            name = type(side).__name__
            text = side.m.source.split("\n")
            starts = {}
            for number, line in enumerate(text, 1):
                if m := re.match(r"def f_(\w+)__all\(|def f_(\w+)\(", line):
                    starts[number] = m[1] or m[2]
            self.total[name] = defaultdict(set)
            for n, f in side.space.items():
                code = getattr(f, "__code__", None)
                if not n.startswith("f_") or code is None or code.co_filename != "c_model" or n.endswith(("__rt_", )):
                    continue
                f_name = n[2:]
                if "__" in f_name and not f_name.endswith("__all"):
                    continue
                f_name = f_name.removesuffix("__all")
                if f_name not in side.own:
                    continue
                at = {}
                for _, _, l in code.co_lines():
                    if l and l != code.co_firstlineno and (m := re.search(r"#=(\d+)$", text[l - 1])):
                        at[l] = int(m[1])
                self.of[code] = (name, f_name, at)
                self.total[name][f_name] = set(at.values())
                mon.set_local_events(self.tool, code, mon.events.LINE)
        self.left = {name: {f: set(l) for f, l in t.items()} for name, t in self.total.items()}
        self.entered = {name: set() for name in self.total}
        mon.register_callback(self.tool, mon.events.LINE, self.line)

    def line(self, code, number):
        name, f, at = self.of[code]
        self.entered[name].add(f)
        c = at.get(number)
        if c in self.left[name][f]:
            self.left[name][f].discard(c)
            self.new.append((name, f, c))
        return sys.monitoring.DISABLE

    def by_function(self):
        """From here on only which functions a run enters is watched, not their lines"""
        mon, self.now = sys.monitoring, set()

        def start(code, _):
            self.now.add(self.of[code][:2])
            return mon.DISABLE
        mon.register_callback(self.tool, mon.events.PY_START, start)
        for code in self.of:
            mon.set_local_events(self.tool, code, mon.events.PY_START)

    def taken(self):
        new, self.new = self.new, []
        return new

    def again(self, new, before):
        """A run that compared nothing entered these: they are still to be run"""
        for name, f, c in new:
            self.left[name][f].add(c)
        self.entered = {name: set(fs) for name, fs in before.items()}
        self.undone += len(new)
        if self.undone > 2000:
            self.undone = 0; sys.monitoring.restart_events()

    def said(self):
        out = {}
        for name, t in self.total.items():
            all_, left = sum(map(len, t.values())), sum(map(len, self.left[name].values()))
            out[name] = (len(self.entered[name]), len(t), all_ - left, all_)
        return out


def own_functions(path):
    return {f[0] for f in functions_of(path.read_text(encoding="utf-8"))}


def by_address(path):
    return {m[2]: m[1] for m in re.finditer(r"^([0-9A-F]{6})\s+func\s+(\w+)", Path(path).read_text(encoding="utf-8"), re.M)}


class Pair:
    def __init__(self, verified, folder, name="branch"):
        data, held = T.rom_data(), T.data_places()
        self.v, self.b = T.Verified(verified, data, held), T.Branch(folder, data, held, name)
        self.v.own, self.b.own = own_functions(T.KEEP / "verified_c/all.c"), own_functions(T.KEEP / f"{name}_c/all.c")
        for s in (self.v, self.b):
            s.call("start"); s.call("game_reset", 0, 0); s.said.clear(); s.asked.clear()
            s.clean = s.keep()
        self.watch = T.Watch()
        old, new = by_address(Path(verified) / "symbols.txt"), by_address(ROOT / "symbols.txt")
        names = {a: n for n, a in new.items() if n in self.b.own}
        self.same = {n: names[a] for n, a in old.items() if n in self.v.own and a in names}     # verified's name -> this one's
        self.old, self.new, self.verified = old, new, Path(verified)

    def set_image(self, image):
        self.v.set_image(image); self.b.take(self.v)

    def poke(self, place, data):
        for i, x in enumerate(data):
            self.v.poke(place + i, x); self.b.poke(place + i, x)

    def differs(self):
        d, p = T.ram_differs(self.v, self.b), T.parts_differ(self.v, self.b)
        if self.v.asked != self.b.asked:
            p["asked"] = (list(self.v.asked), list(self.b.asked))
        return d, p

    def next_picture(self):
        """What both boards do between two frames, where a state has it still to do: the sprites are taken, the interrupt comes"""
        if not self.v.value("firq_due"):
            self.v.call("simpsons_frame_vblank", 0)
            self.b.call("take_sprites"); self.b.call("cabinet_next_frame"); self.b.call("game_sprites_taken")

    def inside(self, bank):
        """The verified board's windows as its frame's routine has them when it calls the game's: its video RAM's, and the ROM's bank"""
        v = self.v
        if bank < 0x3C:
            v.poke(0x480E, bank); v.call("simpsons_set_lines", bank)
        before = v.byte(0x480F)
        v.set("firq_due", [0]); v.set("firq", [0]); v.set("irq", [0])              # (the picture's interrupt is the whole frame's: no function of the game waits for it)
        at = v.m.address("leftover_y"); v.M[at:at + 2] = LAST_COUNTERS.to_bytes(2, "little")
        self.control(before & ~3)
        return before

    def control(self, value):
        self.v.poke(0x480F, value); self.v.call("simpsons_write", BOARD_CONTROL, value); self.v.settle()

    def run(self, step, seconds=1.2):
        """A step from a state between two frames, to another"""
        name, given, other, given_other, place = step
        if name == "irq_handler":
            self.next_picture()
            return self.one(step[:4], seconds)
        kept = self.inside(place >> 13)
        ends = self.one(step[:4], seconds)
        self.control(kept)
        return ends

    def one(self, step, seconds=1.5):
        name, given, other, given_other = step
        a = T.ends(self.v, self.watch, seconds, name, given)
        if a[0] not in ("returned", "frame"):       # (a state the verified version itself does not go through: nothing to compare)
            return a, a
        return a, T.ends(self.b, self.watch, seconds, other, given_other)

    def kept(self):
        return self.v.keep(), self.b.keep()

    def back(self, kept):
        """Both as they were. What was kept with another C has only the verified version's side: this one takes the game's state from it"""
        self.v.back(kept[0])
        if kept[1] is None:
            self.b.take(self.v)
        else:
            self.b.back(kept[1])

    # ---- where a difference comes from ----

    def trace(self, side, run):
        """What each of the functions both versions have finds and leaves"""
        log, kept, depth = [], {}, [0]
        crc, M = zlib.crc32, side.M
        base = side.ram if side is self.v else side.memory
        spans = [(base + 0x6000 - y, base + 0x6000 - x) for x, y in T.RANGES]
        if side is self.v:
            o = side.b + side.fields("tile_ram")[0] + 0x3C00
            jobs = lambda: M[o:o + 0x200]
        else:
            jobs = lambda: M[base + 0x2200:base + 0x2400][::-1]

        def state():
            side.settle()
            c = crc(jobs())
            for x, y in spans:
                c = crc(M[x:y], c)
            return c

        def wrap(f, key):
            def g(*given):
                before = state(); index = len(log); log.append(None); depth[0] += 1
                done = None
                try:
                    done = f(*given)
                    return done
                finally:
                    depth[0] -= 1
                    log[index] = (key, before, state(), len(log), depth[0], given, done)
            return g
        for old, new in self.same.items():
            n = side.find(old if side is self.v else new)
            if n:
                kept["f_" + n] = side.space["f_" + n]
                side.space["f_" + n] = wrap(side.space["f_" + n], new)
        try:
            end = run()
        finally:
            side.space.update(kept)
        return end, log

    def both_logs(self, kept, step, seconds=6):
        name, given, other, given_other, place = step
        self.back(kept)
        if name == "irq_handler":
            self.next_picture()
        else:
            self.inside(place >> 13)
        a, x = self.trace(self.v, lambda: T.ends(self.v, self.watch, seconds, name, given))
        b, y = self.trace(self.b, lambda: T.ends(self.b, self.watch, seconds, other, given_other))
        self.back(kept)
        return a, list(filter(None, x)), b, list(filter(None, y))

    def blame(self, kept, step):
        """The innermost function that finds the same and leaves another thing"""
        _, a, _, b = self.both_logs(kept, step)
        left = defaultdict(list)
        for key, before, after, *_ in b:
            left[key, before].append(after)
        guilty = [(size - i, key) for i, (key, before, after, size, *_) in enumerate(a) if (key, before) in left and after not in left[key, before]]
        if guilty:
            return min(guilty)[1]
        # (none: one that only one of them calls, or calls from another state)
        only = Counter(k for k, *_ in a); only.subtract(Counter(k for k, *_ in b))
        return "calls " + " ".join(f"{k}{n:+}" for k, n in only.items() if n)[:200]

    def show(self, kept, step, around=14):
        """The calls of both, side by side, about the first that does not find or leave the same"""
        a, x, b, y = self.both_logs(kept, step)
        print("verified:", a, len(x), "calls; this:", b, len(y), "calls")
        i = 0
        rows = []
        import difflib
        match = difflib.SequenceMatcher(None, [k[0] for k in x], [k[0] for k in y], autojunk=False)
        shown = 0
        for op, a0, a1, b0, b1 in match.get_opcodes():
            for i in range(max(a1 - a0, b1 - b0)):
                p, q = x[a0 + i] if a0 + i < a1 else None, y[b0 + i] if b0 + i < b1 else None
                mark = "  " if p and q and p[0] == q[0] and p[1:3] == q[1:3] else "> " if p and q and p[0] == q[0] and p[1] == q[1] else "! "
                rows.append((mark, p, q))
        first = next((i for i, r in enumerate(rows) if r[0] != "  "), 0)
        inner = min((r[1][3] - i, i) for i, r in enumerate(rows) if r[0] == "> ")[1] if any(r[0] == "> " for r in rows) else first
        def said(p):
            return "-" if p is None else "  " * p[4] + p[0] + "(" + ", ".join(f"{g:X}" if isinstance(g, int) else str(g) for g in p[5]) + f")={p[6]}"
        if rows and rows[inner][1] and rows[inner][1][5]:
            a = rows[inner][1][5][0]
            if OBJECTS <= a < OBJECTS + 33 * OBJECT_SIZE:
                self.back(kept)
                o = [self.v.byte(a + i) for i in range(OBJECT_SIZE)]
                print(f"object {(a - OBJECTS) // OBJECT_SIZE} at the start:", " ".join(f"{i:02X}:{bytes(o[i:i + 8]).hex()}" for i in range(0, OBJECT_SIZE, 8)))
        for i in sorted({*range(max(0, first - 2), first + around), *range(max(0, inner - 3), inner + around)}):
            if i < len(rows):
                m, p, q = rows[i]
                print(m, said(p)[:78].ljust(78), "|", said(q)[:78])


# ---- the states ----

def records(program):
    """What the data's records put an object in with (assets/data: spawns, children, doors): (list, type's low 7 bits) -> (type, state)"""
    A = ROOT / "assets/data"
    place = {m[2]: int(m[1], 16) for m in re.finditer(r"^([0-9A-F]{6})\s+\w+\s+(\w+)", (ROOT / "symbols.txt").read_text(encoding="utf-8"), re.M)}
    place.update({name: at for name, (at, _) in T.pieces().items()})
    sections, out = {}, defaultdict(set)
    for p in sorted(A.glob("*.txt")):
        for line in p.read_text(encoding="utf-8").splitlines():
            if m := re.match(r"\[(\w+)\] (.*)", line):
                sections[m[1]] = [m[2], []]; last = sections[m[1]][1]
            elif line.strip() and sections:
                last.append(line.split())

    def child(at):
        *_, l, st, k = program[at:at + 8]
        out[l & 3, k & 0x7F].add((k, st))
    for name, (form, lines) in sections.items():
        size = sum(len(w) - 1 if w[0] == "u8" else 2 if w[0] == "ref" else 0 for w in lines)
        if name not in place or name.startswith("unused"):
            continue
        at = place[name]
        if form == "spawn list" or any(w[:2] == ["record", "spawn"] for w in lines):
            for _ in range(400):
                if program[at] == 0xFF:
                    break
                r = program[at:at + 8]
                fl, st = (r[5], r[6]) if name.startswith("enemy_wave_spawn_lists") else (r[4], r[5])
                out[(fl & 0xC) >> 2, r[7] & 0x7F].add((r[7], st)); at += 8
        elif form == "child object" or any(w[:2] == ["record", "child_object"] for w in lines):
            count = sum(w[:2] == ["record", "child_object"] for w in lines)
            if size == 6 and not count:     # (spawn_list_2_child's: neither a list nor a state, and its type in the list's place)
                out[2, program[at + 5] & 0x7F].add((program[at + 5], 0)); continue
            for i in range(max(1, size // 8, count)):
                child(at + 8 * i)
        elif name == "krustyland_door_releases":
            for i in range(size - 24, size, 8):         # (its three lists, and then the three children they are of)
                child(at + i)
        elif name in ("door_spawn_lists", "police_car_door_lists") or name.endswith("_enemy_lists") and name.startswith("door_"):
            for i in range(0, size or 2 * sum(w[0] == "ref" for w in lines), 2):      # (each a list's address in its bank: the fewest players, a child's record, 7F at the end)
                to = (at & ~0x1FFF) + ((program[at + i] << 8 | program[at + i + 1]) & 0x1FFF)
                while program[to] != 0x7F:
                    child(to + 1); to += 9
    return out


def names(parameters):
    return [w.group(1) for x in parameters.split(",") if (w := re.search(r"(\w+)\s*$", x.strip())) and x.strip() != "void"]


class Explorer:
    """Takes a line of this C that has not run, a function the game calls that comes to it, and a state in which it would: runs
    the same function of both versions there, and compares all they leave"""

    def __init__(self, pair, source, lines, states, seed):
        self.p, self.s, self.l, self.r = pair, source, lines, random.Random(seed)
        self.w = ways_in.Ways(source, self.r)
        self.states = states                    # [(name, frame, packed image)]
        self.records = records(T.rom_data()["program"])
        self.scripts = ways_in.script_places(T.rom_data()["program"])
        self.pool = defaultdict(list)           # root -> [(object's number, packed image)]
        self.compared = Counter()               # function -> the runs that entered it and were compared (deepen)
        self.cases = []                         # [(root, the players' buttons, packed image, the functions with new lines)]: what replay runs
        self.found = {}                         # who is to blame -> [(root, what, step, state)]
        self.runs, self.why, self.tries = Counter(), Counter(), Counter()
        self.by_run, self.has = {}, set()
        self.loaded, self.signs, self.spent, self.slow = {}, {}, Counter(), Counter()
        self.switch, self.old = {}, {n: a for n, a in pair.old.items()}
        for line in pair.v.m.source.split("\n"):
            if m := re.match(r"def f_(\w+)\(", line):
                now = m[1]
            elif m := re.search(r"= (K_\w+)\.get\(", line):
                self.switch[m[1]] = now.removesuffix("__all")
        self.halted_at = Counter()
        self.switch_b, self.uncased, self.uncased_at, self.halted, self.elsewhere, self.elsewhere_at = {}, Counter(), {}, Counter(), Counter(), {}
        for line in pair.b.m.source.split("\n"):
            if m := re.match(r"def f_(\w+)\(", line):
                now = m[1]
            elif m := re.search(r"= (K_\w+)\.get\(", line):
                self.switch_b[m[1]] = now.removesuffix("__all")
        self.object = source.place("object", "sprites")[0]
        self.at = {n: source.place("object", n)[0] for n in ("flags", "type", "state", "parameter", "x", "y", "z", "floor_z", "x_speed", "zoom_x", "zoom_y",
                   "vitality", "attributes", "hit", "hit_by", "action", "action_step", "timer", "animation_flags")}
        self.random_places = [0x1840 + at[0] for n in ("random_number", "enemy_random_number") if (at := source.place("work_ram", n))]
        self.types = defaultdict(set)
        for body in source.body.values():
            for v in re.findall(r"->type = ([^;]+);", body):
                if (v := source.value(v)) is not None:
                    self.types[v & 0x7F].add(v & 0xFF)
        self.buttons = source.place("object", "player.controls")[0], source.place("object", "player.controls_pressed")[0]
        self.controls, self.playing = (0x1840 + source.offset("work_ram", n) for n in ("player_controls", "players_playing"))
        self.scratch = pair.v.m.new(bytes(64))
        self.callers = defaultdict(set)
        for f, called in source.calls.items():
            for g in called:
                self.callers[g].add(f)
        self.verified = {n: v for v, n in pair.same.items()}
        self.heads = {f[0]: f[1] for f in functions_of((T.KEEP / "verified_c/all.c").read_text(encoding="utf-8"))}
        self.roots = {}                         # root -> (its function in this C, the step)
        for (l, kind), functions in source.handlers().items():
            for f in functions:
                self.roots[f"{LISTS[l][0]} {kind:02X} {f}"] = (f, (l, kind))
        # (the ones that draw, which the frame calls with the board's windows on other chips, go by the whole frame; so do those
        # whose verified C reads what the code before it left in Y, which is no parameter)
        frame, bodies = source.reached(["run_frame"]), {f[0]: f[2] for f in functions_of((T.KEEP / "verified_c/all.c").read_text(encoding="utf-8"))}
        drawing = source.reached(["update_sprites", "draw_scrolled_layer_edges", "run_palette_jobs", "read_controls"])
        others = source.reached(["game_mode_frame", "attract", "test_mode"])
        for f in source.body:
            if source.parameters[f] == "void" and f in self.verified and f not in drawing - others and f not in ("run_frame", "boot") \
                    and not re.search(r"\bleftover_y\b(?! = )", bodies[self.verified[f]]) \
                    and not (self.callers[f] and re.search(r"= (?:\(\w+\))?\*p_\w+;", bodies[self.verified[f]])):
                self.roots[f] = (f, None)
        # (the ones nothing calls, by themselves: with an object, and a number where they take one)
        for f in source.body:
            v = self.verified.get(f)
            if (f.startswith("unused_") or f in self.UNCALLED) and v and source.parameters[f].startswith("struct object *"):
                mine, its = (len([x for x in given.split(",") if "*" not in x and "struct" not in x]) for given in (source.parameters[f], self.heads[v]))
                if mine <= 1 and its > mine:
                    for n in (0, 2) if f in self.UNCALLED else (1, 14, 24):
                        for number in range(5 if mine else 1):
                            self.roots[f"object {n} {number} {f}"] = (f, ("object", n, (number,) * mine))
        # (and each that takes an object and no more, by itself too, with an object of the types that come to it: what the ones before it
        # work out again, a distance or a direction, is then what the state says. One of the fixed bank has in the window the bank of its
        # object's type, as the lists' runners put it)
        self.types_of = defaultdict(set)
        for l, kind in {where for _, where in self.roots.values() if where and where[0] != "object"}:
            for f in source.reached([f for f, where in self.roots.values() if where == (l, kind)]):
                self.types_of[f].add((l, kind))
        players, names_at = source.reached(["player_run_all"]), {name: int(at, 16) for name, at in self.old.items()}
        program = T.rom_data()["program"]
        banks = {l: int(re.search(rf"^(\w+)  table  {name}\[", (self.p.verified / "symbols.txt").read_text(encoding="utf-8"), re.M)[1], 16) for l, name in self.BANKS.items()}
        for f in source.body:
            v = self.verified.get(f)
            if not v or not re.fullmatch(r"struct object \*\w+", source.parameters[f]) or f in drawing or not self.takes_an_object(v, bodies):
                continue
            of = defaultdict(list)
            for l, kind in sorted(self.types_of[f]):
                # (its whole type, 80 and all, is what the table goes by)
                whole = {t for t, _ in self.records.get((l, kind), ())} or self.types.get(kind) or {kind | (0x80 if kind >= 0x40 else 0)}
                of[l, program[banks[l] + (min(whole) ^ 0x80) - 0x80] if names_at[v] >= 0x78000 else None].append(kind)
            for (l, bank), kinds in of.items():
                if bank is not None and bank >= 0x3C:       # (FF: a type that has no data of its own)
                    continue
                n = LISTS[l][1]
                self.roots[f"alone {n} {f}" if bank is None else f"alone {n} {f} {bank:02X}"] = (f, ("object", n, (), kinds, bank))
            if f in players and source.parameters[f].endswith("*player"):
                self.roots[f"alone 0 {f}"] = (f, ("object", 0, (), None, self.s.constants["PLAYERS_DATA"] if names_at[v] >= 0x78000 else None))
        # (the player's states that come to a function: by itself, it is run in one of them)
        self.player_states = defaultdict(set)
        for state, called in source.switched("player_run_state").items():
            for f in source.reached(called):
                self.player_states[f].add(state)
        self.roots["run_frame"], self.roots["main loop"] = ("run_frame", None), ("run_jobs", None)
        self.root_of = defaultdict(set)
        for r, (f, _) in self.roots.items():
            self.root_of[f].add(r)
        self.cost = {}                          # root -> the seconds its last calls took
        self.sort_states()

    BANKS = {0: "enemy_banks", 1: "object_list_1_banks", 2: "child_object_banks", 3: "stage_event_banks"}

    def takes_an_object(self, v, bodies):
        """Whether a verified function asks for an object and nothing else: any other parameter is a place for a result, or a value that
        nobody uses, left in a register"""
        first, *rest = [x.strip() for x in self.heads[v].split(",")]
        return re.fullmatch(r"uint16_t (?!fields)\w+", first) and not re.search(r"\bleftover_y\b(?! = )", bodies[v]) \
            and not (rest and re.search(r"= (?:\(\w+\))?\*p_\w+;", bodies[v])) and all("*" in x or self.unused(v, i + 1, bodies) for i, x in enumerate(rest))

    def unused(self, v, i, bodies, asked=()):
        """Whether the verified function v does nothing with its parameter i but to hand it on"""
        if (v, i) in asked:
            return True
        name, body = self.heads[v].split(",")[i].split()[-1], bodies[v]
        body = re.sub(rf"^\t+return {name};$", "", body, flags=re.M)
        body = re.sub(rf"^(\t+){name} = ", r"\1", body, flags=re.M)
        for m in re.finditer(rf"\b{name}\b", body):
            call = re.search(r"(\w+)\(([^()]*)$", body[:m.start()])
            if not call or call[1] not in bodies or not re.match(r"\s*[,)]", body[m.end():]) or call[2].rpartition(",")[2].strip() \
                    or not self.unused(call[1], call[2].count(","), bodies, (*asked, (v, i))):
                return False
        return True

    def sort_states(self):
        """Which states a root is run from: the ones of the game's modes and steps that come to it"""
        s, v = self.s, self.p.v
        when = defaultdict(set)
        for mode, called in s.switched("run_frame").items():
            for f in s.reached(called):
                when[f].add((mode, None))
        self.steps = s.switched("game_run_step")
        for step, called in self.steps.items():
            for f in s.reached(called):
                when[f].add((s.constants["MODE_GAME"], step))
        mode_at, step_at = (0x1840 + s.place("work_ram", n)[0] for n in ("game_mode", "game_step"))
        off = v.fields("work_ram")[0]
        kinds = defaultdict(list)
        for state in self.states:
            board = pickle.loads(zlib.decompress(state[2]))[0]
            kinds[board[off + 0x5FFF - mode_at] & 0x7F, board[off + 0x5FFF - step_at]].append(state)
        self.kinds, self.near = kinds, {}
        self.images = [pickle.loads(zlib.decompress(state[2]))[0][off + 0x5FFF - 0x5FFF:off + 0x5FFF - 0x1840 + 1][::-1] for state in self.states]
        self.handler_states, self.reads = {}, {}
        self.real = defaultdict(set)            # (list, type) -> the objects of that type the real states have
        for image in self.images:
            for l, (_, first, end) in LISTS.items():
                for n in range(first, end):
                    if (o := image[self.slot(n) - 0x1840:][:OBJECT_SIZE])[0]:
                        self.real[l, o[1] & 0x7F].add(o)
        self.real = {k: sorted(some) for k, some in self.real.items()}
        self.known_values, self.w.vocabulary = {}, self.vocabulary
        self.kinds_at, self.under = defaultdict(list), {}
        for i, state in enumerate(self.states):
            self.kinds_at[self.images[i][mode_at - 0x1840] & 0x7F, self.images[i][step_at - 0x1840]].append((state, i))
        self.stage_lists = [(f, s.place("work_ram", n)[0]) for f, n in (("spawn_stage_objects", "spawn_next"), ("camera_update", "stage_record_entry"))]
        for root, (f, where) in self.roots.items():
            if where is None and root not in ("run_frame", "main loop"):
                steps = {b for a, b in when[f] if b is not None}
                modes = {a for a, b in when[f]}
                fit = [k for k in kinds if k[0] in modes and (k[0] != s.constants["MODE_GAME"] or not steps or k[1] in steps)]
                if fit:
                    self.near[root] = fit

    def states_of(self, root):
        """The states a list's handler goes by: the cases of its switch"""
        f = self.roots[root][0]
        if f not in self.handler_states:
            named = re.search(r"switch \((?:\w+->state|state)(?: & 0x7F)?\)\n\t\{\n((?:.*\n)*?)\t\}", self.s.body[f] + "\n")
            some = {self.s.value(x) for x in re.findall(r"^\tcase (.+):$", named[1], re.M)} if named else set()
            self.handler_states[f] = {v & 0xFF for v in some if v is not None} or None
        return self.handler_states[f]

    def vocabulary(self, f, place):
        """The values a place has in the real states: a variable's, or a field's in every record that may have it"""
        if place not in self.known_values:
            where, size = [], 0
            if place.startswith("ram."):
                if at := self.s.place("work_ram", place[4:]):
                    where, size = [at[0]], at[1]
            elif "->" in place:
                path = place.rsplit("->", 1)[1]
                if at := self.s.place("object", path):
                    mine = path.startswith("player.") or bool(self.PLAYERS.search(place.split("->")[0]))
                    where = [self.slot(n) - 0x1840 + at[0] for n in (self.PLAYER_OBJECTS if mine else range(8, 33))]
                    size = at[1]
                elif at := self.s.place("player_values", path):
                    base = 0x1840 + self.s.offset("work_ram", self.s.numbered["PLAYER_VALUES"][1])
                    where, size = [base - 0x1840 + n * self.sized("player_values") + at[0] for n in range(4)], at[1]
            self.known_values[place] = {int.from_bytes(image[a:a + size], "big") for image in self.images for a in where}
        return self.known_values[place]

    def state_for(self, root):
        lists = [at for f, at in self.stage_lists if f in self.under.setdefault(self.roots[root][0], self.s.reached([self.roots[root][0]]))]
        if lists and self.r.random() < .97 and root != "run_frame":
            some = [k for k in self.near.get(root) or self.kinds]
            some = [s for k in some for s, i in self.kinds_at[k] if all(self.images[i][at] | self.images[i][at + 1] for at in lists)]
            if some:
                return self.r.choice(some)
        fit = self.near.get(root)
        if fit and self.r.random() < .97:
            return self.r.choice(self.kinds[self.r.choice(fit)])
        return self.r.choice(self.states)

    # ---- the calls ----

    def step(self, root):
        """The call of each version that runs a root"""
        f, where = self.roots[root]
        if root == "run_frame":
            return self.FRAME
        if root == "main loop":
            return "main_loop", (), self.p.b.find("run_jobs"), (), 0x78000
        v = self.verified[f]
        if where and where[0] == "object":
            at, rest = self.slot(where[1]), self.heads[v].split(",")[1 + len(where[2]):]
            bank = where[4] if len(where) > 4 else None
            return self.p.v.find(v), (at, *where[2], *(self.scratch if "*" in x else 0 for x in rest)), self.p.b.find(f), (self.p.b.pointer(at, OBJECT_SIZE), *where[2]), \
                int(self.old[v], 16) if bank is None else bank << 13
        if where:
            f = LISTS[where[0]][0]; v = self.verified[f]
        given = tuple(self.scratch if "*" in x else 0 for x in self.heads[v].split(",") if x.strip() != "void")
        return self.p.v.find(v), given, self.p.b.find(f), (), int(self.old[v], 16)

    FRAME = ("irq_handler", (), "run_frame", (), 0x78F43)

    def slot(self, n):
        return OBJECTS + OBJECT_SIZE * n

    def load(self, packed):
        kept = self.loaded.get(packed)
        if kept is None:
            self.p.set_image(pickle.loads(zlib.decompress(packed)))
            if len(self.loaded) > 250:
                self.loaded.pop(next(iter(self.loaded)))
            self.loaded[packed] = self.p.kept()
        else:
            self.p.back(kept)

    def pack(self):
        return zlib.compress(pickle.dumps(self.p.v.image()), 1)

    def pack_kept(self, kept):
        return zlib.compress(pickle.dumps(kept), 1)

    def word(self, place):
        return self.p.v.byte(place) << 8 | self.p.v.byte(place + 1)

    def spawn(self, l, kind, n=None):
        """An object of a type put in as the game puts it in: a free place of its list cleared, its type, its parameter, its place"""
        r, p = self.r, self.p
        first, end = LISTS[l][1:]
        if n is None:
            free = [n for n in range(first, end) if p.v.byte(self.slot(n)) == 0] or [first]
            n = r.choice(free[:3])
        a = self.slot(n)
        if r.random() < .5:
            for k in range(8, 33):
                if k != n:
                    p.poke(self.slot(k), [0])
        for i in range(OBJECT_SIZE):
            if i not in (self.object, self.object + 1):
                p.poke(a + i, [0])
        known = sorted(self.records.get((l, kind), ()))
        if not known:                   # (one the code puts in, which says its type; and one nothing says)
            known = [(k, st) for k in self.types.get(kind, ()) for st in (0, 0, 1)] or [(kind | (0x80 if kind >= 0x40 else 0), 0)]
        raw, first_state = r.choice(known)
        player = self.slot(r.choice(self.PLAYER_OBJECTS))
        x, y = r.choice((r.randrange(64, 384), 0x180, (self.word(player + self.at["x"]) + r.randrange(-60, 60)) & 0xFFFF)), self.word(player + self.at["y"])
        z = self.word(player + self.at["floor_z"])
        for name, v, size in (("flags", 4, 1), ("type", raw, 1), ("parameter", first_state, 1),
                              ("x", x, 2), ("y", (y + r.randrange(-24, 24)) & 0xFFFF, 2), ("z", z, 2), ("floor_z", z, 2), ("zoom_x", 0x40, 1), ("zoom_y", 0x40, 1)):
            p.poke(a + self.at[name], v.to_bytes(size, "big"))
        return n

    # ---- the way to a line ----

    def way(self, f, number):
        """A root and the calls from it to a line of f: (root, [(function, line, what the next one is given)])"""
        r, self.scene = self.r, None
        if f in self.SCENES and r.random() < .7:
            root, self.scene = self.SCENES[f]
            return root, ()
        seen, todo, ends = {f}, [(f, ((f, number, None),))], []
        while todo and len(ends) < 12:
            g, chain = todo.pop(0)
            for root in self.root_of.get(g, ()):
                ends.append((root, chain))
            callers = [c for c in self.callers[g] if c not in seen]
            r.shuffle(callers)
            for c in callers:
                places = self.w.of[c].calls.get(g)
                if places:
                    seen.add(c)
                    line, given = r.choice(places)
                    todo.append((c, ((c, line, given),) + chain))
        if not ends:
            return None
        # (rather a short way, and one that takes little time)
        lists = {f for f, _, _ in LISTS.values()}
        ends = [e for e in ends if not any(g in lists for g, *_ in e[1])] or ends
        weights = [(4 if e[0].startswith("run_") else 1) * (2 if e[0].startswith("alone ") else 1) / (self.cost.get(e[0], .02) + .004) / (1 + i / 4) for i, e in enumerate(ends)]
        return r.choices(ends, weights)[0]

    PLAYERS = re.compile(r"player|target|team|partner|thrower|hitter|who|nearest")
    PLAYER_OBJECTS = (0, 2, 4, 6)       # (each one's second sprite is the next)

    def pointer(self, f, text, seen, depth=0):
        """[(address, its struct)] of what an expression of f points at"""
        text = ways_in.stripped(re.sub(r"^\(\s*(?:const )?struct \w+ \*\)\s*", "", ways_in.stripped(text)))
        if depth > 6:
            return []
        if text in seen:
            return seen[text]
        if m := re.fullmatch(r"AFTER\((.+), (-?\d+)\)", text):
            return [(a + int(m[2]) * self.sized(s), s) for a, s in self.pointer(f, m[1], seen, depth + 1)]
        if m := re.fullmatch(r"OBJECT_NUMBER\((\d+)\)", text):
            return [(self.slot(int(m[1])), "object")]
        if (m := re.fullmatch(r"(\w+)_NUMBER\((\d+)\)", text)) and m[1] in self.s.numbered:
            struct, path = self.s.numbered[m[1]]
            return [(0x1840 + self.s.offset("work_ram", path) + int(m[2]) * self.sized(struct), struct)]
        if (m := re.fullmatch(r"(\w+)\((.*)\)", text)) and m[1] in self.s.links:
            struct, parameter, path = self.s.links[m[1]]
            if parameter:
                path = re.sub(rf"\b{parameter}\b(?=->)", lambda _: m[2], path)
            return [(self.word(at), struct) for at, size in self.place(f, path, seen, depth + 1) if size == 2 and 0x1840 <= self.word(at) < 0x6000]
        if re.fullmatch(r"\w+", text):
            local = self.w.of[f].local.get(text)
            if local and local != text and (found := self.pointer(f, local, seen, depth + 1)):
                return found
            if self.PLAYERS.search(text):
                return [(self.slot(n), "object") for n in (self.PLAYER_OBJECTS if self.r.random() < .5 else [self.r.choice(self.PLAYER_OBJECTS)])]
        return []

    def sized(self, struct):
        return self.s.side.m.type(struct).size

    def place(self, f, text, seen, depth=0):
        """[(address, size)] of an expression of f"""
        s = self.s
        text = ways_in.stripped(re.sub(r"^\((?:u?int\d+_t|bool)\)\s*", "", text))
        if text.startswith("ram."):
            at = s.place("work_ram", text[4:])
            return [(0x1840 + at[0], at[1])] if at else []
        if "->" in text:
            who, path = text.rsplit("->", 1)
            return [(a + at[0], at[1]) for a, struct in self.pointer(f, who, seen, depth) if (at := s.place(struct, path)) and 0x1840 <= a + at[0] < 0x5FFF]
        return []

    def seen_by(self, chain, n):
        """What the pointers of each function of the chain are"""
        out = []
        for i, (f, line, given) in enumerate(chain):
            mine = names(self.s.parameters[f])
            if i == 0:
                out.append({mine[0]: [(self.slot(n), "object")]} if n is not None and mine else {})
                continue
            before, texts, now = chain[i - 1][0], chain[i - 1][2] or [], {}
            for p, x in zip(mine, texts):
                if re.search(rf"\*{p}\b", self.s.parameters[f]) and (found := self.pointer(before, x, out[-1])):
                    now[p] = found
            out.append(now)
        return out

    def settle(self, chain, seen):
        """The links the functions of a chain follow, where the state has none yet: to one of the objects there are"""
        for (f, *_), known in zip(chain, seen):
            for name, given in set(re.findall(r"\b(\w+)\((\w*)\)", self.s.body[f])):
                if name in self.s.links and self.s.links[name][0] == "object" and name != "object_in":
                    struct, parameter, path = self.s.links[name]
                    if parameter:
                        path = re.sub(rf"\b{parameter}\b(?=->)", lambda _: given, path)
                    for at, size in self.place(f, path, known):
                        now = self.word(at)
                        if size == 2 and not (OBJECTS <= now < OBJECTS + 33 * OBJECT_SIZE and (now - OBJECTS) % OBJECT_SIZE == 0):
                            there = [n for n in range(33) if self.p.v.byte(self.slot(n))]
                            some = [n for n in there if (n in self.PLAYER_OBJECTS) == bool(self.PLAYERS.search(name))] or there
                            if some and (now or self.r.random() < .9):
                                self.put(at, 2, self.slot(self.r.choice(some)))

    def link(self, f, text, seen, value):
        """A link of the state to another object, set to one (value: true) or to none"""
        for _ in range(4):
            text = ways_in.stripped(text)
            if re.fullmatch(r"\w+", text) and text in self.w.of[f].local:
                text = self.w.of[f].local[text]
        m = re.fullmatch(r"(\w+)\((.*)\)", text)
        if not m or m[1] not in self.s.links:
            return
        struct, parameter, path = self.s.links[m[1]]
        if parameter:
            path = re.sub(rf"\b{parameter}\b(?=->)", lambda _: m[2], path)
        for at, size in self.place(f, path, seen):
            now = [n for n in range(33) if self.p.v.byte(self.slot(n))]
            to = [n for n in now if n >= 8] or [22]
            if size == 2:
                self.put(at, 2, self.slot(self.r.choice(now if self.PLAYERS.search(m[1]) and now else to)) if value else 0)

    def meet(self, chain, i, wants, seen, depth=0):
        """Sets what the wants of the i-th function of a chain ask"""
        f, p, r = chain[i][0], self.p, self.r
        for w in wants:
            if w[0] == "set":
                holds = self.holds(f, w[1])
                for at, size in self.place(f, w[1], seen[i]):
                    v = w[2]
                    if w[3] is not None:
                        now = int.from_bytes(bytes(p.v.byte(at + k) for k in range(size)), "big")
                        v = now & ~w[3] | w[2] & w[3]
                    if holds and not holds[0] <= (v & (0xFF if size == 1 else 0xFFFF) & ~(holds[3] if len(holds) > 3 else 0)) <= holds[1]:
                        v = r.randint(*holds[:2])       # (what the rules of the C say it never holds, each shown from what writes it)
                    self.put(at, size, v)
            elif w[0] == "script":
                # (the object goes on with its script from a place of the ROM's scripts with that command)
                places = [at for c, some in self.scripts[w[1]].items() if c & (w[3] or 0xFF) == w[2] & (w[3] or 0xFF) for at in some]
                off = self.s.place("object", w[1] + ".script")
                for a, _ in seen[i].get("object") or seen[i].get("actor") or ([(self.slot(self.runner[1]), 0)] if self.runner else []):
                    if places:
                        self.put(a + off[0], 2, r.choice(places))
            elif w[0] == "given" and i == 0 and self.runner:
                # (what a list's runner gives a handler after the object: its state, or its type's high bit)
                runner, n = self.runner
                mine = names(self.s.parameters[f]); places = self.w.of[runner].calls.get(f)
                if places and w[1] in mine and mine.index(w[1]):
                    text = places[0][1][mine.index(w[1])]
                    if text == "state":
                        now = p.v.byte(self.slot(n) + self.at["state"])
                        self.put(self.slot(n) + self.at["state"], 1, w[2] if w[3] is None else now & ~w[3] | w[2] & w[3])
                    elif text == "type_high_bit":
                        now = p.v.byte(self.slot(n) + self.at["type"])
                        self.put(self.slot(n) + self.at["type"], 1, now & 0x7F | (0x80 if w[2] & 0xFF else 0))
            elif w[0] == "given" and i and depth < 6:
                mine = names(self.s.parameters[f]); texts = chain[i - 1][2] or []
                if w[1] in mine and mine.index(w[1]) < len(texts):
                    self.meet(chain, i - 1, self.w.give(chain[i - 1][0], texts[mine.index(w[1])], w[2], 0, w[3]), seen, depth + 1)
            elif w[0] == "result" and depth < 3:
                g, given = w[1], ways_in.split(w[4], ",")
                o, answers = self.w.of[g], []
                for line in o.needs:
                    if m := re.match(r"\t*return (.+);$", o.lines[line - o.first]):
                        k = self.s.value({"true": "1", "false": "0"}.get(m[1], m[1]))
                        if k is None or (k & (w[3] or 0xFFFF) == w[2] & (w[3] or 0xFFFF) if w[2] in (0,) or w[3] else k != 0):
                            answers.append((line, None if k is not None else m[1]))
                if answers:
                    line, text = r.choice(answers)
                    longer = chain[:i] + ((f, chain[i][1], given), (g, line, None))
                    known = self.seen_by(longer, None)[-1] if i else {}
                    mine = names(self.s.parameters[g])
                    known = {q: self.pointer(f, x, seen[i]) for q, x in zip(mine, given)}
                    wants_ = self.w.line(g, line) + (self.w.give(g, text, w[2], 0, w[3]) if text else [])
                    self.meet(longer, i + 1, wants_, seen[:i + 1] + [{q: k for q, k in known.items() if k}], depth + 1)
            elif w[0] == "both" and re.fullmatch(r"NO_OBJECT|NULL", w[3]):
                self.link(f, w[1], seen[i], w[2] == "!=")
            elif w[0] == "both":
                a, b = self.place(f, w[1], seen[i]), self.place(f, w[3], seen[i])
                k = self.s.value(w[3])
                if a and b:
                    v = int.from_bytes(bytes(p.v.byte(b[0][0] + k) for k in range(b[0][1])), "big")
                    v = self.w.pick(w[2], v, True)
                    for at, size in a:
                        self.put(at, size, v)

    def holds(self, f, text):
        """The least and the most a place of f ever holds, by plain_rules/indexes.py"""
        known = indexes.IN.get(f, {}).get(text) or indexes.HOLDS.get(text)
        return known or (indexes.HOLDS.get("object." + text.split("->", 1)[1]) if "->" in text else None)

    def put(self, at, size, v):
        """A field set; an object's two sizes stay the same where they were (the C that makes it smaller has them as one word)"""
        p, o = self.p, (at - OBJECTS) % OBJECT_SIZE
        zoom = self.at["zoom_x"]
        if at >= OBJECTS and size == 1 and o in (zoom, zoom + 1) and p.v.byte(at) == p.v.byte(at ^ 1 if zoom % 2 == 0 else at + (1 if o == zoom else -1)):
            for k in (zoom, zoom + 1):
                p.poke(at - o + k, [v & 0xFF])
            return
        p.poke(at, (v & (0xFF if size == 1 else 0xFFFF)).to_bytes(size, "big"))
        # (a player's buttons are put there each frame from the controls read before)
        n, now, pressed = (at - OBJECTS) // OBJECT_SIZE, *self.buttons
        if n in self.PLAYER_OBJECTS and o in (now, pressed):
            p.poke(self.controls + 2 * n + (0 if o == now else 2), [v & 0xFF])

    def shake(self, n):
        """What is by chance in a game: where the object is by a player, the random numbers"""
        r, p = self.r, self.p
        if n is not None and r.random() < .5:
            player, a = self.slot(r.choice(self.PLAYER_OBJECTS)), self.slot(n)
            for name, near in (("x", r.choice((8, 40, 160))), ("y", r.choice((4, 12, 48)))):
                p.poke(a + self.at[name], ((self.word(player + self.at[name]) + r.randrange(-near, near)) & 0xFFFF).to_bytes(2, "big"))
            if r.random() < .5:
                p.poke(a + self.at["z"], self.word(a + self.at["floor_z"]).to_bytes(2, "big"))
        for a in self.random_places:
            p.poke(a, [r.randrange(256)])
        if r.random() < .2:
            p.poke(self.playing, [r.choice((15, 15, 3, 5, 14))])

    def set_field(self, struct, path, record, value):
        """A field of a record of the state, set"""
        o, size = self.s.place(struct, path)
        self.put(record + o, size, value)

    def held(self, known):
        """A player with a weapon, by its number, and not another object"""
        for a, _ in known.get("player", ()):
            self.set_field("object", "player.held", a, 4 + self.r.randrange(5))

    def under_way(self, known):
        """The player's part of the game under way, for what comes after it"""
        r = self.r
        self.p.poke(self.playing, [15])
        for a, _ in known.get("record", ()):
            self.set_field("player_values", "entry_status", a, 2)
        for a, _ in known.get("player", ()):
            self.set_field("object", "player.teamed", a, 0)
        self.put(0x1840 + self.s.place("work_ram", "players_stop_request")[0], 1, 0)

    def coin(self, known):
        """A coin let go in one of the slots: seen in the last picture and not in this"""
        ram = lambda n: 0x1840 + self.s.place("work_ram", n)[0]
        self.p.poke(ram("coin_inputs_last"), [0xFF]); self.p.poke(ram("coin_inputs"), [0])
        self.p.poke(ram("four_coin_slots"), [self.r.randrange(2)])

    def joining(self, known):
        """One of the four players in one of the states of who plays"""
        program = T.rom_data()["program"]
        table = 0x7E819 + 2 * self.r.randrange(4)           # (player_records)
        record = 0x70000 + (program[table] << 8 | program[table + 1])
        o = self.s.offset("player", "state")
        self.p.poke(program[record + o] << 8 | program[record + o + 1], [self.r.randrange(6)])

    def queued(self, known):
        """A job for the main loop"""
        read = self.word(0x1840 + self.s.place("work_ram", "job_queue_read")[0])
        kind = self.r.randrange(11)
        if 0x4000 <= read < 0x6000:
            self.put(read, 2, kind << 8 | self.r.randrange(4 if kind == 0 else 2))

    def palette_job(self, known):
        """One of the 64 palette jobs, of any kind; an effect, at one of the commands of the ROM's effects"""
        r, kind = self.r, self.r.choice((2, 2, 4, 5, 6, 7))
        at = 0x3C00 + r.randrange(64) * self.sized("palette_job")
        tiles = self.p.v.b + self.p.v.fields("tile_ram")[0]

        def put(path, value):                               # (the jobs are in the tiles' memory)
            o, size = self.s.place("palette_job", path)
            for i, x in enumerate((value & (0xFF if size == 1 else 0xFFFF)).to_bytes(size, "big")):
                self.p.v.M[tiles + at + o + i] = x; self.p.b.poke(at + o + i, x)
        put("kind", kind)
        if kind == 2:
            effects = self.effects(); command = r.choice(sorted({c for c, *_ in effects}))
            _, effect, step = r.choice([one for one in effects if one[0] == command])
            put("effect.step", step); put("effect.delay", 0); put("effect.frames_waited", 0); put("effect.direction", r.randrange(2))
            put("effect.extra_colours", effect); put("effect.repeats", r.randrange(3))
        elif kind in (4, 5):
            put("fade.ranges", r.randrange(0x10000)); put("fade.ranges_left", r.randrange(0x10000)); put("fade.frames_left", r.randrange(20)); put("fade.range", r.randrange(17))
        elif kind == 6:
            put("flash.frames_left", r.randrange(1, 4)); put("flash.background_sprites_text", r.randrange(256)); put("flash.layers_a_b", r.randrange(256))
        else:
            put("clearing.ranges", r.randrange(16))

    def effects(self):
        """[(the command, colours after the first, its place)] of the ROM's 73 palette effects: a step whose address is negative"""
        if not hasattr(self, "_effects"):
            program, self._effects = T.rom_data()["program"], []
            word = lambda a: program[0x5C000 + a - 0x6000] << 8 | program[0x5C000 + a - 0x6000 + 1]
            for n in range(73):
                record = word(0x6000 + 2 * n); step = record + 4
                while 0x6000 <= step < 0x7FFC and word(step) < 0x8000:
                    step += 4
                self._effects.append((word(step) >> 8, word(record + 2) >> 8, step))
        return self._effects

    def lob_time(self, known):
        """Mr. Burns' robot in the middle, long after its last bombs"""
        for a, _ in known.get("robot", ()):
            target = self.slot(self.r.choice(self.PLAYER_OBJECTS))
            self.set_field("object", "burns_robot.lob_frames", a, 0x7000); self.put(a + self.at["x"], 2, self.r.randrange(100, 300))
            self.set_field("object", "burns_robot.target_player", a, target); self.put(target + self.at["x"], 2, self.r.randrange(301, 330))
            self.put(a + self.at["attributes"], 1, self.p.v.byte(a + self.at["attributes"]) & ~self.s.constants["OBJECT_FACES_LEFT"])

    def on_screen(self, known):
        """An object on the screen, on or above its floor; half of the times where the floor's height changes"""
        r, states = self.r, sorted(v for v in self.w.states or () if v)
        for a, _ in known.get("object", ()):
            if states and r.random() < .8:                  # (rather thrown than about to be put in)
                self.put(a + self.at["state"], 1, r.choice(states))
            self.put(a, 1, 0xC0); self.put(a + self.at["x"], 2, r.randrange(80, 300)); self.put(a + self.at["y"], 2, r.randrange(100, 200))
            self.put(a + self.at["z"], 2, r.choice((0, 0, 8, 24, 60, 100))); self.set_field("object", "blocked", a, 0); self.set_field("object", "carried", a, 0)
            if r.random() < .5:
                self.at_a_step(a)

    def at_a_step(self, a):
        """An object put, if the picture has one, where the floor before it is of another height"""
        b, o = self.p.b, self.at["x_speed"]
        speed = self.r.choice((-1, 1)) * self.r.randrange(4, 8) << 8
        self.put(a + o, 2, speed)
        found = []
        for _ in range(60):
            x, y = self.r.randrange(60, 330), self.r.randrange(90, 220)
            for n, v in (("x", x), ("y", y)):
                b.poke(a + self.at[n], v >> 8); b.poke(a + self.at[n] + 1, v & 0xFF)
            one = b.pointer(a, OBJECT_SIZE)
            here, ahead = b.call("floor_at_offset", one, 0) & 0xFF, b.call("floor_ahead", one) & 0xFF
            if here != ahead and here < 0x80 and ahead < 0x80:
                found.append((x, y)); break
        x, y = found[0] if found else (self.r.randrange(80, 300), 150)
        self.put(a + self.at["x"], 2, x); self.put(a + self.at["y"], 2, y)
        for place in range(0x4800, 0x4A40):                 # (what the floor's functions wrote in one of the two)
            b.poke(place, self.p.v.byte(place))

    def touched(self, known=None):
        """A player that touches a thing to pick up, in a state that takes touches with the button pressed too, or standing"""
        r, state = self.r, self.r.choice((self.s.constants["PLAYER_THROW_WEAPON_AWAY"], self.s.constants["PLAYER_THROW_WEAPON_AWAY"], 0))
        if not known:
            known = {"player": [(self.slot(n), "object") for n in self.PLAYER_OBJECTS]}
            self.under_way({"record": [(0x1840 + self.s.offset("work_ram", "player_variables") + n * self.sized("player_values"), "") for n in range(4)]})
        for a, _ in known.get("player", ()):
            thing = self.slot(r.randrange(22, 32))
            self.put(a, 1, 0xE0)                            # (shown, takes hits, was hit)
            self.put(a + self.at["hit"], 1, r.randrange(-12, -3)); self.put(a + self.at["hit_by"], 2, thing)
            self.put(a + self.at["animation_flags"], 1, 0); self.put(a + self.at["z"], 2, self.word(a + self.at["floor_z"]))
            self.put(thing, 1, 0xC0); self.put(thing + self.at["state"], 1, 1)
            for path, value in (("blink_frames", 0), ("held", r.choice((0, 0, 4))), ("teamed", 0), ("player_state", state)):
                self.set_field("object", "player." + path, a, value)
        controls = 0x1840 + self.s.offset("work_ram", "player_controls")
        self.p.poke(controls, [r.choice((0x10, 0x30)) if state else 0 for _ in range(16)])

    def idle_doors(self, known):
        """The boss of stage 7 with its helpers waiting, and its time to send them"""
        for a, _ in known.get("object", ()):
            for n in range(4):
                helper = self.slot(17 + n)
                self.put(helper + self.at["state"], 1, self.s.constants["STAGE_7_BOSS_DOOR_IDLE"]); self.put(helper, 1, 0xC0)
            o = min(self.s.place("object", f"stage_7_boss.door_{n}")[0] for n in range(1, 5))
            for n in range(4):
                self.put(a + o + 2 * n, 2, self.slot(17 + n))
            self.set_field("object", "stage_7_boss.ninja_wait", a, 0x7F00 if self.s.place("object", "stage_7_boss.ninja_wait")[1] == 2 else 0xFE); self.put(a + self.at["vitality"], 1, 20)
            self.put(0x1840 + self.s.place("work_ram", "enemies_present_last_frame")[0], 1, 1)

    def chain_at_its_end(self):
        """Stage 7's scene: the six links of the chain and their pairs, with the last of them at its place"""
        ram, o = (lambda n: 0x1840 + self.s.place("work_ram", n)[0]), self.s.place("object", "stage_7_link.next_link")[0]
        first, camera, spacing = self.r.randrange(8, 20), self.r.randrange(0, 0x200), self.r.choice((0x808, 0x40, 0x80))
        for i in range(6):
            link, pair = self.slot(first + 2 * i), self.slot(first + 2 * i + 1)
            for one in (link, pair):
                self.put(one, 1, 0x80); self.put(one + self.at["x_speed"], 2, 0x200)
            self.put(link + o, 2, self.slot(first + 2 * ((i + 1) % 6))); self.put(link + self.s.place("object", "stage_7_link.pair")[0], 2, pair)
        lead = self.slot(first + 2 * self.r.randrange(6))
        self.put(ram("camera_x"), 2, camera); self.put(ram("chain_spacing"), 2, spacing); self.put(ram("chain_lead_link"), 2, lead)
        self.put(ram("chain_end_link"), 2, lead if self.r.random() < .5 else self.slot(first)); self.put(ram("chain_links_moved"), 1, 5)
        self.put(lead + self.at["x"], 2, (self.r.choice((96 + spacing, 2536)) + 64 - camera) & 0xFFFF)

    # whole states made for a function: (what to call, what makes it)
    SCENES = {**dict.fromkeys(("player_take_touches", "player_pick_up_item", "player_pick_up_weapon", "player_eat_food", "player_bend_to_pick_up",
                               "player_stop_held"), ("player_run_all", touched)),
              "stage_7_scene_stop_chain": ("stage_7_scene_move_chain", chain_at_its_end)}

    # two of the players' states that no code puts them in, and the verified version's switch has not: called by themselves
    UNCALLED = ("player_next_state_at_animation_end", "player_land_at_animation_end")

    # what a function asks of the state that its conditions do not say in one place
    RECIPES = {"player_use_held": held, "player_take_touches": touched, "carried_obstacle_check_floor": on_screen, "player_run": under_way, "take_coins": coin, "update_players": joining,
               **dict.fromkeys(("obstacle_update", "throwable_update", "heavy_obstacle_update", "timed_throwable_update", "robot_scrap_update"), on_screen),
               "run_jobs": queued, "run_palette_jobs": palette_job, "burns_robot_decide_form_0": lob_time, "burns_robot_decide_late_forms": lob_time,
               "burns_robot_decide_form_1": lob_time, "stage_7_boss_order_ninjas": idle_doors}

    # ---- a run of both ----

    def strangers(self, before, step):
        """The places where no object is that the verified version takes for an object's because a link of the state leads there. One that no
        link holds is the program's own doing (stage 7's boss takes the end of a list of the ROM for its target): that is the game's, and a
        difference there is a real one"""
        found = self.taken_for_objects(before, step)
        if not found:
            return found
        self.p.back(before)
        held = {self.word(at) for at, _ in self.link_places()}
        return Counter({a: n for a, n in found.items() if any((a - k * OBJECT_SIZE & 0xFFFF) in held for k in range(-1, 9))})

    def link_places(self):
        """Where the state links to an object: the variables', and those of each object there is"""
        if not hasattr(self, "_link_places"):
            ram, own = {}, {}
            for name, (struct, parameter, path) in self.s.links.items():
                if struct == "object" and path.startswith("ram."):
                    ram[0x1840 + self.s.place("work_ram", path[4:])[0]] = name
                elif struct == "object" and parameter and (at := self.s.place("object", path.split("->", 1)[1])):
                    own[at[0]] = name
            self._link_places = ram, own
        ram, own = self._link_places
        return [*ram.items(), *((self.slot(n) + o, name) for n in range(33) if self.p.v.byte(self.slot(n)) for o, name in own.items())]

    def taken_for_objects(self, before, step):
        """The places the verified version takes for an object's where no object is"""
        found, p = Counter(), self.p
        names = [n for n in p.v.space if n.startswith("f_simpsons_work_ram_at")]
        space, real = p.v.space, {n: p.v.space[n] for n in names}

        def at(address, size):
            if size == OBJECT_SIZE and not (OBJECTS <= address < OBJECTS + 33 * OBJECT_SIZE and (address - OBJECTS) % OBJECT_SIZE == 0):
                found[address] += 1
            return real[names[0]](address, size)
        space.update({n: at for n in names})
        try:
            p.back(before); p.run(step)
        finally:
            space.update(real)
        return found

    def unspawned(self, root, before, step):
        """The value of an object's parameter, where the difference goes with any the game's records have for its kind"""
        p, v = self.p, self.p.v
        where = self.roots.get(root, (0, None))[1]
        if not where or where[0] == "object":
            return {}
        l, kind = where
        p.back(before)
        for n in range(*LISTS[l][1:]):
            at = self.slot(n)
            known = {st for k in self.records.get((l, kind), ()) for st in (k[1],)}
            has = v.byte(at + self.at["parameter"])
            if v.byte(at + self.at["type"]) & 0x7F != kind or has in known or not known or kind in self.set_parameter:
                continue
            for st in sorted(known):
                p.back(before); p.poke(at + self.at["parameter"], [st]); p.run(step)
                if T.ram_differs(p.v, p.b) or T.parts_differ(p.v, p.b):
                    break
            else:
                return {f"parameter {has:02X}, no record's": 1}
        return {}

    set_parameter = ()

    LOOK = re.compile(r"\(M\[\(t_ := (\d+)\) \+ 3\] << 24 \| M\[t_ \+ 2\] << 16 \| M\[t_ \+ 1\] << 8 \| M\[t_\]\) \+ ")

    def tables(self):
        """The verified version's pointer to each table: its name and its bytes, by that version's symbols.txt"""
        if not hasattr(self, "_tables"):
            self._tables, sizes = {}, {"u8": 1, "s8": 1, "u16": 2, "s16": 2}
            for name, counts, kind in re.findall(r"^[0-9A-F]{6} +table +(\w+)((?:\[\d+\])+) +(\w+)", (ROOT / "build/verified/symbols.txt").read_text(encoding="utf-8"), re.M):
                size = sizes.get(kind)
                if size is None:
                    try:
                        size = self.p.v.m.type(kind).size
                    except Exception:
                        continue
                for n in re.findall(r"\d+", counts):
                    size *= int(n)
                if name + "_data" in self.p.v.m.program.places:
                    self._tables[self.p.v.m.address(name + "_data")] = name, size
        return self._tables

    def beyond(self, before, step, who):
        """The tables the verified version reads past the end of (or before their start) in a run: an index none of the game's. Only those that
        the function that differs reads, or one it calls, or one that calls it: the game itself reads past the end of a table in stage 8
        (rank_step_times), each frame, and that says nothing of what the others do"""
        p, v, found = self.p, self.p.v, Counter()
        calls = self.verified_calls()
        own = next((old for old, new in p.same.items() if new == who), None)
        near = self.closure(calls, own) if own else None
        tables, M = self.tables(), v.M

        def look(f, at, offset):
            base = int.from_bytes(M[at:at + 4], "little")
            table = tables.get(at)
            if table and near is not None and f not in near and own not in self.closure(calls, f):
                table = None
            if table and not (-128 if table[0].endswith("_banks") else 0) <= offset < table[1]:
                found[f"{table[0]}[{offset} of {table[1]}]"] += 1
            return base + offset
        real = {}
        try:
            for name, text in self.looked().items():
                real[name] = v.space[name]
                v.space["_look"] = look
                exec(text, v.space)
            p.back(before); p.run(step)
        finally:
            v.space.update(real)
        return found

    def verified_calls(self):
        """The functions each of the verified version's calls"""
        if not hasattr(self, "_calls"):
            text = {m[1]: part for part in re.split(r"^(?=def )", self.p.v.m.source, flags=re.M) if (m := re.match(r"def f_(\w+)\(", part))}
            self._calls, self._closures = {f: {c for c in re.findall(r"\bf_(\w+)\(", part) if c in text and c != f} for f, part in text.items()}, {}
        return self._calls

    def closure(self, calls, f):
        if f not in self._closures:
            seen, todo = set(), [f]
            while todo:
                if (g := todo.pop()) not in seen:
                    seen.add(g); todo += calls.get(g, ())
            self._closures[f] = seen
        return self._closures[f]

    def reads_low(self, before, step, address):
        """Whether the verified version reads its program's data there too, where the processor has no ROM"""
        p, space, found = self.p, self.p.v.space, []
        names = [n for n in space if re.match(r"f_(data_at|data_record|mem_read8|mem_read16|simpsons_shadow_at)(__|$)", n)]
        real = {n: space[n] for n in names}

        def watched(f):
            def g(at, *size):
                found.append(at & 0xFFFF)
                return f(at, *size)
            return g
        space.update({n: watched(f) for n, f in real.items()})
        try:
            p.back(before); p.run(step)
        finally:
            space.update(real)
        return any(at - 0x100 <= address <= at + 0x100 for at in found if at < 0x6000)

    def looked(self):
        """The verified functions that read a table, compiled so that each index is looked at"""
        if not hasattr(self, "_looked"):
            self._looked = {}
            for part in re.split(r"^(?=def )", self.p.v.m.source, flags=re.M):
                m = re.match(r"def (f_\w+)\(", part)
                if not m or not self.LOOK.search(part) or m[1] not in self.p.v.space:
                    continue
                out, i = [], 0
                for m_ in self.LOOK.finditer(part):
                    if m_.start() < i or part[m_.start() - 1] != "(":
                        continue
                    depth, end = 1, m_.end()
                    while depth:
                        depth += (part[end] == "(") - (part[end] == ")"); end += 1
                    out += [part[i:m_.start() - 1], f"_look('{m[1][2:]}', {m_[1]}, ", part[m_.end():end]]; i = end
                self._looked[m[1]] = compile("".join(out) + part[i:], "looked", "exec")
        return self._looked

    def odd(self):
        """Why the verified version says the state is none of the game's"""
        for name, key, default in self.p.v.missed:
            if default == -1:
                return f"no case {key} in {self.switch.get(name, name)}"
        return None

    def pads(self):
        r = self.r
        return [0xFF & ~(r.choice((0, 0, 1, 2, 4, 8, 6, 10)) | r.choice((0, 0, 0, 16, 32, 48))) for _ in range(4)]

    def go(self, step, pads):
        """A step of both: None, "stop" where the state is none of the game's, or what differs"""
        p = self.p
        if pads:                        # (else those the state has)
            p.v.controls(0xFF, 0xFF, pads); p.b.controls(0xFF, 0xFF, pads)
        t0 = time.perf_counter(); before, seen = p.kept(), (p.v.video(), p.b.video()); t1 = time.perf_counter()
        a, b = p.run(step)
        t2 = time.perf_counter(); self.spent["keep"] += t1 - t0; self.spent["run"] += t2 - t1; self.took = t2 - t1
        self.runs["calls"] += 1
        odd = self.odd()
        self.unhandled = [(self.switch.get(n, n), key, "the verified version") for n, key, default in p.v.missed if default == -1] if odd else []
        if a[0] == "too long":
            self.slow[step[0]] += 1
        if a[0] not in ("returned", "frame") or odd:
            self.runs["not the game's state"] += 1
            self.why[odd or (f"too long in {step[0]}" if a[0] == "too long" else str(a[1])[:110])] += 1
            return "stop"
        uncased = [(self.switch_b.get(name, name), key) for name, key, default in p.b.missed if default == -1]
        d = T.ram_differs(p.v, p.b)
        q = {} if (p.v.video(), p.b.video()) == seen else T.parts_differ(p.v, p.b)
        if p.v.asked != p.b.asked:
            q["asked"] = (list(p.v.asked), list(p.b.asked))
        if a[0] == b[0] and not d and not q:
            return None
        for case in uncased:            # (the verified version's switch has it: the table of jumps goes on into the next one)
            self.uncased[case] += 1
            self.uncased_at.setdefault(case, (step, self.pack_kept(before)))
        if uncased:
            self.unhandled = [(f, key, "this one") for f, key in uncased]
            return "stop"
        if b[0] == "stopped" and (m := re.search(r"stopped: (.*?) \(frame", b[1])):
            self.halted[m[1]] += 1
            self.halted_at[m[1], p.b.where] += 1
            if self.halted_at[m[1], p.b.where] > 1:
                return "stop"
        return before, a, b, d, q

    def name_of(self, place):
        if OBJECTS <= place < OBJECTS + 33 * OBJECT_SIZE:
            n, o = divmod(place - OBJECTS, OBJECT_SIZE)
            return f"object[{n}].{self.field(o)}"
        return self.variable(place)

    def field(self, o):
        if not hasattr(self, "_fields"):
            t = self.p.b.m.type("object"); self._fields = {}
            for n, (off, ty) in t.fields.items():
                if ty.kind != "struct":
                    for i in range(ty.size):
                        self._fields.setdefault(t.size - off - ty.size + i, n)
        return f"{self._fields.get(o, '?')}({o:02X})"

    def variable(self, place):
        if not hasattr(self, "_names"):
            t = self.p.b.m.type("work_ram"); self._names = {}
            for n, (off, ty) in t.fields.items():
                a = 0x1840 + t.size - off - ty.size
                for i in range(ty.size):
                    self._names.setdefault(a + i, n)
        return f"{self._names.get(place, '?')}({place:04X})"

    def mended(self, root, before, step, strangers):
        """The same difference from the same state with an object where a link had none, if it is still there"""
        bad, self.mending = {int(a, 16) for a in strangers if re.fullmatch(r"[0-9A-F]{4}", a)}, "not a link"
        if not bad:
            return None
        paths = {(name, self.s.links[name][2]) for f in self.s.reached([self.roots[root][0]]) for name in re.findall(r"\b(\w+)\(", self.s.body[f])
                 if name in self.s.links and self.s.links[name][0] == "object"}
        ram, own = {}, {}
        for name, path in paths:
            if path.startswith("ram."):
                at = self.s.place("work_ram", path[4:]); ram[0x1840 + at[0]] = name
            elif self.s.links[name][1] == "object" or path.startswith("player->"):
                if at := self.s.place("object", path.split("->", 1)[1]):
                    own[at[0]] = own.get(at[0], "") + " " + name
        for players in (True, False):
            self.p.back(before)
            there = [n for n in range(33) if self.p.v.byte(self.slot(n))]
            where = [(a, n) for a, n in ram.items()] + [(self.slot(n) + o, name) for n in there for o, name in own.items()]
            some = [n for n in there if (n in self.PLAYER_OBJECTS) == players and (players or n >= 8)]
            if not some:
                continue
            given = [at for at, _ in where if self.word(at) in bad]
            for i, at in enumerate(given):
                self.put(at, 2, self.slot(some[i % len(some)]))
            if not given:
                continue
            try:
                case = self.go(step, None)
            except T.TooLong:
                case = "stop"
            if case is None:
                self.mending = "the same with an object there"; return None
            if case != "stop" and not self.strangers(case[0], step):
                return case
            self.mending = "still"
        return None

    def report(self, root, case, step, again=False):
        before, a, b, d, q = case
        self.p.back(before)
        sign = (root, tuple(d[:3]), tuple(q))
        who = self.signs.get(sign)
        if who:
            self.found[who].append((root, "again")); return who
        if b[0] == "stopped" and (m := re.search(r"a list where it has none, at 00([0-5]\w{3})", b[1])):
            # (the game's lists are all in its ROM, which its processor has from 6000 up: the verified version has to go there too)
            # by a link to nothing, 0 and what is near it. Another place there is the program's own: a map read past its end
            strangers = {f"a list at {m[1]}": 1} if int(m[1], 16) < 0x200 and self.reads_low(before, step, int(m[1], 16)) else {}
        else:
            strangers = {f"{a:04X}": n for a, n in self.strangers(before, step).items()} or self.beyond(before, step, self.p.blame(before, step)) \
                or self.unspawned(root, before, step)
        self.mending = ""
        if strangers and not again and (other := self.mended(root, before, step, strangers)):
            return self.report(root, other, step, True)
        if strangers:                   # (none of the game's states: said apart, by the function that differs there)
            who = self.p.blame(before, step)
            self.p.back(before); self.p.run(step)
            sign_ = who, tuple(strangers)[:2]
            self.elsewhere[sign_] += 1
            if sign_ not in self.elsewhere_at:
                self.elsewhere_at[sign_] = step, zlib.compress(pickle.dumps(before), 1), root
                print(f"APART {who} | {root} | {' '.join(sign_[1])} | {'' if again else self.mending}: {self.what(a, b, d, q)[:200]}", flush=True)
            return None
        t = time.time()
        who = self.signs[sign] = self.p.blame(before, step)
        self.spent["blame"] += time.time() - t
        self.p.back(before); self.p.run(step)
        what = self.what(a, b, d, q)
        known = self.found.setdefault(who, [])
        if len(known) < 3:
            print(f"DIFFERS {who} | {root} | {what[:300]}", flush=True)
            known.append((root, what, step, zlib.compress(pickle.dumps(before), 1)))
        elif len(known) < 50:
            known.append((root, what))
        return who

    def what(self, a, b, d, q):
        """What a run left different in the two, which are as it left them"""
        value = lambda side, x: f"{side.byte(x):02X}"
        what = f"{a} / {b} " if a[0] != b[0] else ""
        what += " ".join(f"{self.name_of(x)}={value(self.p.v, x)}/{value(self.p.b, x)}" for x in d[:6]) + (f" ... {len(d)}" if len(d) > 6 else "")
        for part, (x, y) in ((n, z) for n, z in q.items() if n != "asked"):
            where = [i for i in range(min(len(x), len(y))) if x[i] != y[i]]
            what += f" {part}[" + " ".join(f"{i:X}={x[i]}/{y[i]}" for i in where[:3]) + (f" ... {len(where)}" if len(where) > 3 else "") + f"] of {len(x)}/{len(y)}"
        if "asked" in q:
            what += f" sounds {q['asked']}"
        return what

    # ---- the search ----

    def missing(self):
        return [(f, n) for f, left in self.l.left["Branch"].items() for n in left if f in self.w.of and n in self.w.of[f].needs]

    def prepare(self, root, chain):
        """A state to go down a chain from: a real one, with what each function of the chain asks set in it. Gives the object's number, if any"""
        pool, n, r = self.pool[root], None, self.r
        where = self.roots[root][1]
        if pool and r.random() < .6:
            n, packed = r.choice(pool[-40:]); self.load(packed)
        else:
            self.load(self.state_for(root)[2])
            if where and len(where) > 3 and where[3]:
                n, kind = where[1], r.choice(where[3])
                l = next(k for k, (_, a, b) in LISTS.items() if a <= n < b)
                if (l, kind) in self.real and r.random() < .6:
                    self.p.poke(self.slot(n), r.choice(self.real[l, kind]))
                else:
                    self.spawn(l, kind, n)
            elif where and where[0] == "object":
                n = where[1]
                l = next((k for k, (_, a, b) in LISTS.items() if a <= n < b), None)
                if l is not None and self.p.v.byte(self.slot(n)) == 0:
                    self.spawn(l, r.choice([k for m, k in self.records if m == l]), n)
                if root.startswith("alone 0 ") and (states := self.player_states.get(self.roots[root][0])):
                    self.set_field("object", "player.player_state", self.slot(n), r.choice(sorted(states)))
            elif where:
                n = self.spawn(*where)
        self.runner = (LISTS[where[0]][0], n) if where and where[0] != "object" else None
        # (an object's parameter is what its record gives, and once in the game what its code sets: 0 to 3)
        self.w.parameters = {st for _, st in self.records.get(where, ())} | {0, 1, 2, 3} if self.runner else None
        self.w.states = self.states_of(root) if self.runner else None
        seen = self.seen_by(chain, n)
        self.shake(n)
        self.settle(chain, seen)
        if chain and r.random() < .5:
            self.mix(chain, n, seen)
        for i, (g, line, _) in enumerate(chain):
            self.meet(chain, i, self.w.line(g, line), seen)
        for (g, *_), known in zip(chain, seen):
            if g in self.RECIPES and r.random() < .8:
                self.RECIPES[g](self, known)
        if self.scene:
            self.scene(self)
        return n

    def mix(self, chain, n, seen):
        """Some of what the last function of a chain and the ones it calls read, at other values of the real states: few states come
        so far down, one made from another, and what no condition of the way asks for has the same value in all of them"""
        f, r = chain[-1][0], self.r
        if f not in self.reads:
            # (not what says which object it is)
            read = lambda g: sorted({x for x in re.findall(ways_in.LV, self.s.body[g]) if x.rsplit("->", 1)[-1] not in ("kind", "type", "flags")})
            self.reads[f] = [(f, None, x) for x in read(f)] + [(g, given, x) for g, places in self.w.of[f].calls.items() if g in self.s.body
                                                                for _, given in places[:1] for x in read(g)]
        for g, given, text in r.sample(self.reads[f], min(len(self.reads[f]), r.choice((1, 2, 4)))):
            known = seen[-1] if g == f else self.seen_by(chain[:-1] + ((f, chain[-1][1], given), (g, None, None)), n)[-1]
            some, holds = sorted(self.vocabulary(g, text)), self.holds(g, text)
            if some:
                for at, size in self.place(g, text, known):
                    v = r.choice(some)
                    if not holds or holds[0] <= v <= holds[1]:
                        self.put(at, size, v)

    EDGE = re.compile(rf"({ways_in.LV}) (<=?|>=?) ([^&|()]+(?:\([^()]*\))?)")
    BITS = re.compile(rf"({ways_in.LV}) \|= ([^;]+);")

    def edges(self, chain, seen):
        """What a function compares with a limit, put at the limit or next to it; and the bits it sets, set already"""
        f, r = chain[-1][0], self.r
        some = [(m[1], k) for m in self.EDGE.finditer(self.s.body[f]) if (k := self.s.value(m[3].rstrip(";"))) is not None]
        if some and r.random() < .5:
            text, k = r.choice(some)
            holds = self.holds(f, text)
            v = k + r.choice((-1, 0, 0, 1))
            if not holds or holds[0] <= v <= holds[1]:
                for at, size in self.place(f, text, seen[-1]):
                    self.put(at, size, v)
        some = [(m[1], k) for m in self.BITS.finditer(self.s.body[f]) if (k := self.s.value(m[2])) is not None]
        if some and r.random() < .25:
            text, k = r.choice(some)
            for at, size in self.place(f, text, seen[-1]):
                self.put(at, size, int.from_bytes(bytes(self.p.v.byte(at + i) for i in range(size)), "big") | k)

    def deepen(self, seconds, many, only=None):
        """Each function compared in so many runs, each from a state of its own: a line run once says little of what it does with other values"""
        r, start, told = self.r, time.time(), time.time()
        self.l.by_function()
        functions = [f for f in self.w.of if f in self.l.entered["Branch"] and (not only or any(o in self.s.file.get(f, "") + ":" + f for o in only))]
        targets = []
        while time.time() - start < seconds:
            if not targets:
                targets = sorted((f for f in functions if self.compared[f] < many and self.tries[f, "deep"] < 6 * many), key=lambda f: (self.tries[f, "deep"], r.random()))[:300]
                if not targets:
                    break
                r.shuffle(targets)
            f = targets.pop()
            self.tries[f, "deep"] += 1
            lines = [n for n, _ in self.w.of[f].needs.items()]
            way = self.way(f, r.choice(lines) if lines else self.s.line[f] + 2)
            if not way:
                self.tries[f, "deep"] += many; continue
            root, chain = way
            step = self.step(root)
            if self.slow[step[0]] > 2 and r.random() < .95 or r.random() > .05 / self.cost.get(root, .05):
                self.tries[f, "deep"] -= r.random() < .9; continue
            n = self.prepare(root, chain)
            if chain:
                self.edges(chain, self.seen_by(chain, n))
            packed, pads = self.pack(), self.pads()
            self.l.now = set(); sys.monitoring.restart_events()
            try:
                case = self.go(step, pads)
            except T.TooLong:
                case = "stop"
            entered = {g for side, g in self.l.now if side == "Branch"}
            self.cost[root] = self.took if root not in self.cost else .7 * self.cost[root] + .3 * self.took
            if case != "stop":
                few = sorted(("Branch", g) for g in entered if self.compared[g] < many)
                self.compared.update(entered)
                if case:
                    self.report(root, case, step)
                elif few:
                    self.cases.append((root, pads, packed, few))
            if time.time() - told > 20:
                told = time.time()
                have = [self.compared[g] for g in functions]
                print(time.strftime("%H:%M:%S"), dict(self.all("runs")), "| functions compared", many, "times or more:", sum(x >= many for x in have), "of", len(have),
                      "| never here:", sum(not x for x in have), "| differ:", len(self.found), "| cases", len(self.cases), flush=True)
        have = [self.compared[g] for g in functions]
        print("functions compared", many, "times or more:", sum(x >= many for x in have), "of", len(have), "| never here:", sum(not x for x in have), "| cases", len(self.cases))

    def explore(self, seconds, only=None):
        r, start = self.r, time.time()
        end, told, targets, hits = start + seconds, start, [], 0
        while time.time() < end:
            if not targets:
                targets = [t for t in self.missing() if not only or any(o in self.s.file.get(t[0], "") + ":" + t[0] for o in only)]
                r.shuffle(targets)
                first = {}                      # (the first line of the functions no run has entered before the others)
                for f, n in targets:
                    if f not in self.l.entered["Branch"]:
                        first[f] = min(n, first.get(f, n))
                targets.sort(key=lambda t: (-self.tries[t], first.get(t[0]) == t[1]), reverse=True)
                targets = targets[:400][::-1]
                if not targets:
                    break
            f, number = targets.pop()
            if number not in self.l.left["Branch"][f]:
                continue
            self.tries[f, number] += 1
            way = self.way(f, number)
            if not way:
                self.tries[f, number] += 1000
                continue
            root, chain = way
            where = self.roots[root][1]
            step = self.step(root)
            if self.slow[step[0]] > 2 and r.random() < .95 or r.random() > .008 / self.cost.get(root, .008):
                continue                        # (one that takes long is run now and then)
            for _ in range(3):
                pool, t0 = self.pool[root], time.perf_counter()
                n = self.prepare(root, chain)
                self.l.taken()
                self.spent["states"] += time.perf_counter() - t0
                for k in range(4):
                    whole = k and r.random() < .03 and root != "main loop"
                    t0 = time.perf_counter(); packed, pads = self.pack(), self.pads(); self.spent["pack"] += time.perf_counter() - t0
                    entered = {name: set(fs) for name, fs in self.l.entered.items()}
                    try:
                        case = self.go(self.FRAME if whole else step, pads)
                    except T.TooLong:
                        case = "stop"
                    new = self.l.taken()
                    if not whole:
                        self.cost[root] = self.took if root not in self.cost else .7 * self.cost[root] + .3 * self.took
                    if case != "stop" and new:
                        self.cases.append(("run_frame" if whole else root, pads, packed, sorted({(side, f) for side, f, _ in new})))
                    if case == "stop":
                        self.l.again(new, entered); break
                    if case:
                        self.report("run_frame" if whole else root, case, self.FRAME if whole else step); break
                    if not new:
                        break
                    if any(side == "Branch" for side, *_ in new):
                        t0 = time.perf_counter(); pool.append((n, self.pack())); self.spent["pack"] += time.perf_counter() - t0
                if number not in self.l.left["Branch"][f]:
                    hits += 1; break
                if self.cost.get(root, 0) > .1:
                    break
            if time.time() - told > 20:
                told = time.time(); self.say()
        self.say()

    def replay(self, part, parts):
        """Every kept case again, with whatever C is loaded: what it differs in"""
        told = time.time()
        for i, (root, pads, packed, _) in enumerate(self.cases):
            if i % parts != part or root not in self.roots:
                continue
            step = self.step(root)
            self.p.set_image(pickle.loads(zlib.decompress(packed)))
            try:
                case = self.go(step, pads)
            except T.TooLong:
                continue
            if case not in (None, "stop"):
                self.report(root, case, step)
            if time.time() - told > 20:
                told = time.time(); self.say()
        self.say()

    def follow(self, part, parts, frames):
        """Every kept case and the frames that come after it: a state that a frame leaves and the next one has no case for is one the game's own
        code makes, whatever the first was. So this says which of the values set apart ("no case") are real, by what the code does with them"""
        told, handed = time.time(), {}
        for i, (root, pads, packed, _) in enumerate(self.cases):
            if i % parts != part or root not in self.roots:
                continue
            self.p.set_image(pickle.loads(zlib.decompress(packed)))
            step, clean = self.step(root), 0
            for k in range(frames + 1):
                self.unhandled = []
                try:
                    case = self.go(self.FRAME if k else step, pads if k < 2 else self.pads())
                except T.TooLong:
                    break
                if case == "stop" and clean > 1:
                    for what in self.unhandled:
                        handed.setdefault(what, []).append((root, k))
                        if len(handed[what]) == 1:
                            print(f"HANDED ON {what[0]} {what[1]}: {what[2]} has no case | {root}, frame {k}", flush=True)
                elif case not in (None, "stop"):
                    self.report("run_frame" if k else root, case, self.FRAME if k else step)
                if case is not None:
                    break
                clean += 1
                self.runs[f"frames after, {k}"] += 1
            if time.time() - told > 20:
                told = time.time(); self.say()
        self.say()
        print("values handed on that a version has no case for:", {f"{f} {key} ({who})": len(some) for (f, key, who), some in handed.items()})

    # ---- its own faults ----

    KINDS = {
        "a number one off": (r"([+-]) (\d+)\b(?!\.)", lambda m: f"{m[1]} {int(m[2]) + 1}"),
        "a number stored changed": (r" = (\d+);", lambda m: f" = {int(m[1]) ^ 1};"),
        "a name stored for a number": (r" = ([A-Z][A-Z0-9_]+);", lambda m: f" = {m[1]} + 1;"),
        "equal for different": (r" == ", lambda m: " != "),
        "different for equal": (r" != ", lambda m: " == "),
        "a limit one off": (r" (<|>=) (?=[\w(])", lambda m: " <= " if m[1] == "<" else " > "),
        "a call left out": (r"(?m)^(\t+)\w+\([^;\n]*\);$", lambda m: m[1] + ";"),
        "a bit turned for set": (r"\|= ", lambda m: "^= "),
        "bits kept for taken": (r"&= ~", lambda m: "|= "),
        "x for y": (r"->([xyz])(_speed)?\b(?! *\()", lambda m: "->" + {"x": "y", "y": "x", "z": "x"}[m[1]] + (m[2] or "")),
        "and for or": (r" (&&|\|\|) ", lambda m: " || " if m[1] == "&&" else " && "),
        "a sign lost": (r"\(int8_t\)", lambda m: "(uint8_t)"),
        "one more or less": (r"(\+\+|--);", lambda m: "--;" if m[1] == "++" else "++;"),
        "a condition turned": (r"(?m)^(\t+)if \(!?([\w.>-]+(?:\([^()\n]*\))?)\)$", lambda m: m[1] + ("if (" if "(!" in m[0] else "if (!") + m[2] + ")"),
    }

    def plant(self, folder, to, many):
        """A copy of the C with a fault in each of so many functions, the kinds in turn: [(function, its kind, the text before, the text after)]"""
        r, texts = random.Random(many), {}
        for path in Path(folder).rglob("*"):
            if path.is_file():
                texts[path.relative_to(folder)] = path.read_text(encoding="utf-8")
        entered = {f for *_, some in self.cases for side, f in some if side == "Branch"}
        able, done = defaultdict(list), []
        for path, text in sorted(texts.items(), key=str):
            if path.suffix == ".c":
                for f in FUNCTION.finditer(text):
                    if f[1] in entered and self.s.file.get(f[1]) == path.as_posix():
                        for kind, (pattern, _) in self.KINDS.items():
                            if re.search(pattern, f[3]):
                                able[kind].append((path, f[1]))
        taken = set()
        while len(done) < many and any(able.values()):
            for kind, some in able.items():
                some = able[kind] = [x for x in some if x[1] not in taken]
                if not some or len(done) >= many:
                    continue
                path, name = r.choice(some)
                f = next(f for f in FUNCTION.finditer(texts[path]) if f[1] == name)
                pattern, change = self.KINDS[kind]
                m = r.choice(list(re.finditer(pattern, f[3])))
                a, b = f.start(3) + m.start(), f.start(3) + m.end()
                taken.add(name)
                line = texts[path][:a].rpartition("\n")[2] + "%s" + texts[path][b:].partition("\n")[0]
                done.append((name, kind, (line % m[0]).strip(), (line % change(m)).strip()))
                texts[path] = texts[path][:a] + change(m) + texts[path][b:]
        for path, text in texts.items():
            T.write(Path(to) / path, text)
        return done

    def faults(self, folder, many, data, held):
        """How many of its own faults this check sees: each one alone, in the kept cases that ran new lines of its function"""
        runtime = T.KEEP / "planted/runtime"
        shutil.rmtree(runtime, ignore_errors=True)
        if (Path(folder).parent / "runtime").is_dir():
            shutil.copytree(Path(folder).parent / "runtime", runtime)
        done = self.plant(folder, T.KEEP / "planted/src", many)
        print(len(done), "faults planted", flush=True)
        other = T.Branch(T.KEEP / "planted/src", data, held, "planted")
        def functions(side):
            return {m[1]: m[0] for m in re.finditer(r"^def (f_\w+)\(.*?(?=^\S|\Z)", side.m.source, re.S | re.M)}
        here, there, by = functions(self.p.b), functions(other), defaultdict(list)
        for case in self.cases:
            for side, f in case[3]:
                if side == "Branch" and case[0] in self.roots:
                    by[f].append(case)
        self.found.clear()
        seen, missed, ran, told = Counter(), [], 0, time.time()
        for name, kind, was, now in done:
            inside = [n for n in there if n in (f"f_{name}", f"f_{name}__all")]
            changed = [n for n in inside if re.sub(r"#=\d+", "", there[n]) != re.sub(r"#=\d+", "", here[n])]
            caught, looked = False, 0
            for root, pads, packed, _ in by[name][:60] if changed else ():
                step, image = self.step(root), pickle.loads(zlib.decompress(packed))
                ends = []
                for planted in (False, True):
                    real = {n: self.p.b.space[n] for n in changed}
                    if planted:
                        for n in changed:
                            exec(there[n], self.p.b.space)
                    try:
                        self.p.set_image(image)
                        self.p.v.controls(0xFF, 0xFF, pads); self.p.b.controls(0xFF, 0xFF, pads)
                        a, b = self.p.run(step)
                        ends.append(a[0] == b[0] and not any(self.p.differs()))
                    except T.TooLong:
                        ends.append(False)
                    finally:
                        self.p.b.space.update(real)
                    if not ends[0]:
                        break               # (a case that differs with no fault says nothing)
                ran += 1; looked += len(ends) == 2
                if ends == [True, False]:
                    caught = True; break
            seen[kind, caught] += 1
            if not caught:
                missed.append((name, kind, was, now, looked, "the same in Python" if not changed else ""))
            if time.time() - told > 20:
                told = time.time(); print(time.strftime("%H:%M:%S"), sum(seen.values()), "tried,", sum(n for (_, c), n in seen.items() if c), "caught", flush=True)
        print(f"{len(done)} faults, one at a time: {sum(n for (_, c), n in seen.items() if c)} caught, in {ran} runs of kept cases")
        for kind in self.KINDS:
            if seen[kind, True] + seen[kind, False]:
                print(f"  {kind}: {seen[kind, True]} of {seen[kind, True] + seen[kind, False]}")
        for name, kind, was, now, looked, why in missed:
            print(f"NOT CAUGHT {name} ({looked} cases{', ' + why if why else ''}): {was}  ->  {now}")

    COUNTS = ("runs", "why", "uncased", "halted", "elsewhere")

    def all(self, name):
        """What this run counted and what the ones it goes on from did"""
        return sum((c[name] for c in self.by_run.values()), Counter()) + getattr(self, name)

    def say(self):
        c = self.l.said()
        print(time.strftime("%H:%M:%S"), dict(self.all("runs")), "| functions, of, lines, of:", c, "| differ:", len(self.found), "| states kept", sum(map(len, self.pool.values())), "|",
              {n: round(x, 1) for n, x in self.spent.items()}, flush=True)


def switch_cases(source, lines):
    """[(function, case, its first line)] of this C's switches"""
    out = []
    for f, body in source.body.items():
        have, first, waiting = lines.total["Branch"].get(f, ()), source.line[f] + 2, []
        for i, line in enumerate(body.split("\n")):
            if m := re.match(r"\s*(?:case (.+)|default):$", line):
                waiting.append(m[1] or "default"); continue
            if waiting and first + i in have:
                out += [(f, c, first + i) for c in waiting]; waiting = []
    return out


class Switches:
    """Read, not run: the function each case of each switch goes to, in both versions. A case no state enters is seen here at least"""

    def __init__(self, pair, source, folder):
        self.source, self.pair = source, pair
        self.v = {f[0]: f[2] for f in functions_of((T.KEEP / "verified_c/all.c").read_text(encoding="utf-8"))}
        self.b = {}
        for path in sorted(Path(folder).rglob("*.c")):
            self.b.update({f[0]: f[2] for f in functions_of(path.read_text(encoding="utf-8"))})

    def real(self, name, depth=0):
        """The name here of a function of the verified version; its jumps between banks are the function they go to"""
        if name.startswith("vector_") and name in self.v and depth < 6:
            called = {x for x in re.findall(r"\b(\w+)\(", self.v[name]) if x in self.v and x != name}
            if len(called) == 1:
                return self.real(called.pop(), depth + 1)
        return self.pair.same.get(name, name)

    def cases(self, body, own, name=lambda n: n):
        """{what is switched on: {value: the functions called}}. A case that only leaves the switch has what comes after it"""
        out, open_, waiting = defaultdict(dict), [], []
        lines = body.splitlines()
        for i, line in enumerate(lines):
            s, depth = line.strip(), len(line) - len(line.lstrip("\t"))
            if not s or s in "{}":
                continue
            while open_ and depth < open_[-1][0]:
                open_.pop()
            if m := re.match(r"switch \((.*)\)$", s):
                open_.append([depth, m[1], [], False]); continue
            if not open_:
                continue
            top = open_[-1]
            if m := re.match(r"case (.+):$", s):
                if top[3]:
                    top[2], top[3] = [], False
                v = self.source.value(m[1])
                top[2].append(v if v is not None else m[1]); out[top[1]].setdefault(top[2][-1], [])
                continue
            if s.startswith("default:"):
                top[2], top[3] = [], True; continue
            if s == "break;" and not top[3] and top[2]:
                waiting.append((i, top[0], top[1], list(top[2])))
            top[3] = True
            for m in re.finditer(r"\b(\w+)\(", s):
                if m[1] in own:
                    for v in top[2]:
                        out[top[1]][v].append(name(m[1]))
        for i, depth, what, labels in waiting:
            after = next((j for j in range(i + 1, len(lines)) if lines[j] == "\t" * depth + "}"), len(lines))
            called = [name(m[1]) for m in re.finditer(r"\b(\w+)\(", "\n".join(lines[after:])) if m[1] in own]
            for v in labels:
                out[what][v] += called
        return out

    def against(self, keys, theirs, doubled):
        """The cases that go elsewhere, reading the verified version's values as twice the case (its tables are of words) or as they are"""
        best = None
        for scale in (2, 1):
            table = {v // scale & 0x7F: called for v, called in theirs.items() if isinstance(v, int) and v % scale == 0}
            for own in (2, 1) if doubled else (1,):
                bad = []
                for v, called in keys.items():
                    its = table.get(v // own & 0x7F) if isinstance(v, int) else None
                    if its is None or not (set(called) & set(its) or not called and not its):
                        bad.append((v, its, called))
                if best is None or len(bad) < len(best):
                    best = bad
        return best

    def tables(self):
        """The ROM's tables of code addresses against the switches that took their place: each entry's function is in the case of its number.
        The tables of the lists of objects have addresses of other banks, that are not in the table: those are judged by what is run"""
        text, rom = (ROOT / "symbols.txt").read_text(encoding="utf-8"), T.rom_data()["program"]
        by = {int(a, 16): n for n, a in self.pair.old.items()}
        switches = {}
        for f, body in self.b.items():
            for what, keys in self.cases(body, self.b).items():
                switches[f, what] = {v & 0x7F: called for v, called in keys.items() if isinstance(v, int)}
        count, entries, right, far, odd, none = 0, 0, 0, 0, [], []
        for m in re.finditer(r"^([0-9A-F]{6})\s+data\s+(\w+)\s+(.*record=2 .*code=0.*)$", text, re.M):
            at, options = int(m[1], 16), dict(x.split("=") for x in m[3].split() if "=" in x)
            table = {}
            for i in range(int(options.get("first", "0")), int(options["count"])):
                word = rom[at + 2 * i] << 8 | rom[at + 2 * i + 1]
                name = by.get(0x70000 + word if word >= 0x8000 else (at & ~0x1FFF) + word - 0x6000)
                if word:                                       # (a 0: there is no such state)
                    table[i & 0x7F] = self.real(name) if name else None
            count += 1
            if sum(f is None for f in table.values()) > 3:
                far += 1; continue
            best = max(switches, key=lambda s: (sum(f in switches[s].get(i, ()) for i, f in table.items()), -len(switches[s])))
            wrong = [(i, f) for i, f in table.items() if f not in switches[best].get(i, ())]
            if len(wrong) * 2 > len(table):
                none.append(m[2]); continue
            entries += len(table); right += len(table) - len(wrong)
            odd += [(m[2], best[0], i - 128 if i > 63 else i, f, switches[best].get(i)) for i, f in wrong]
        print(f"{count} tables of code of the ROM, {far} of them of other banks: {entries} entries, {right} in the case that calls the same function; "
              f"{len(none)} tables with no switch like them ({' '.join(none)}); {len(odd)} entries to look at:")
        for table, f, i, name, called in odd:
            print(f"  {table} entry {i}: {name}; {f} has {' '.join(called[:3]) if called else 'nothing' if called is not None else 'no such case'}")

    def say(self, not_run):
        self.tables()
        looked = whole = 0
        odd = []
        for theirs, ours in sorted(self.pair.same.items(), key=lambda x: x[1]):
            if ours not in self.b or theirs not in self.v:
                continue
            here = self.cases(self.b[ours], self.b)
            there = self.cases(self.v[theirs], self.v, self.real) if here else {}
            for what, keys in here.items():
                looked += len(keys)
                some = [self.against(keys, t, "<< 1" in what or "& 0x7F" not in what) for t in there.values()]
                bad = min(some, key=len) if some else [(v, None, called) for v, called in keys.items()]
                whole += len(keys) - len(bad)
                odd += [(ours, what, *x) for x in bad]
        alone = sorted(f for f in set(self.b) - set(self.pair.same.values()) if self.cases(self.b[f], self.b))
        print(f"functions with a switch that the verified version has not as such, judged only by what they do when run: {' '.join(alone)}")
        print(f"{looked} cases of switches read, {whole} go to the same function as the verified version's, {len(odd)} to look at:")
        for f, what, v, its, called in odd:
            where = "no case found for it" if its is None else " ".join(its[:3]) or "nothing"
            print(f"  {f} switch ({what}) case {v}: {' '.join(called[:3]) or 'nothing'}; there {where}{'; NOT RUN' if f in not_run else ''}")


def left_out(path, source, lines, explorer):
    entered, left, by, out = lines.entered["Branch"], lines.left["Branch"], defaultdict(list), []
    for f in lines.total["Branch"]:
        by[source.file.get(f, "?")].append(f)
    cases = defaultdict(list)
    for f, c, line in switch_cases(source, lines):
        cases[f].append((c, line not in left[f]))
    folders = defaultdict(Counter)
    for file, functions in sorted(by.items()):
        k = folders[file.rpartition("/")[0]]
        for f in functions:
            k["functions"] += 1; k["run"] += f in entered
            k["lines"] += len(lines.total["Branch"][f]); k["lines run"] += len(lines.total["Branch"][f]) - len(left[f])
            k["cases"] += len(cases[f]); k["cases run"] += sum(ran for _, ran in cases[f])
            if f not in entered:
                out.append(f"{file} {f}")
            elif missing := [c for c, ran in cases[f] if not ran]:
                out.append(f"{file} {f}: cases {' '.join(missing)}")
    text = [f"{n or '.':12} functions {k['run']} of {k['functions']}, lines {k['lines run']} of {k['lines']}, cases {k['cases run']} of {k['cases']}"
            for n, k in folders.items()]
    whole = sum(folders.values(), Counter())
    text.append(f"{'all':12} functions {whole['run']} of {whole['functions']}, lines {whole['lines run']} of {whole['lines']}, cases {whole['cases run']} of {whole['cases']}")
    print("\n".join(text), flush=True)
    path.write_text("\n".join(text + [""] + out) + "\n", encoding="utf-8")


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--verified", type=Path, default=ROOT / "build/verified")
    parser.add_argument("--c", type=Path, default=ROOT / "src")
    parser.add_argument("--name", default="branch")
    parser.add_argument("--states", type=Path, nargs="+")
    parser.add_argument("--seconds", type=int, default=60)
    parser.add_argument("--seed", type=int, default=1)
    parser.add_argument("--only", nargs="+")
    parser.add_argument("--show", nargs="+", help="the kept differences to show, by the function to blame")
    parser.add_argument("--keep", type=Path, help="where what was found and run is kept, to go on from")
    parser.add_argument("--also", type=Path, nargs="+", default=[], help="what other runs kept")
    parser.add_argument("--replay", metavar="PART/PARTS", help="runs again the cases kept by --keep and --also, and no more")
    parser.add_argument("--after", type=int, help="with --replay: runs so many frames after each case too, and says the states they hand on that no case has")
    parser.add_argument("--deep", type=int, help="compares each function in so many runs instead of looking for lines not run yet")
    parser.add_argument("--faults", type=int, help="plants so many faults in a copy of the C and says how many the kept cases see")
    parser.add_argument("--left", type=Path, help="writes the list of what no run entered, by file")
    parser.add_argument("--switches", action="store_true", help="reads where each case of each switch goes in both, and runs nothing")
    o = parser.parse_args()
    t = time.time()
    pair = Pair(o.verified, o.c.resolve(), o.name)
    print("pair", round(time.time() - t, 1)); source = Source(pair.b, o.c.resolve())
    print("source", round(time.time() - t, 1)); lines = Lines((pair.v, pair.b))
    print("lines", round(time.time() - t, 1))
    print("loaded", round(time.time() - t, 1), "s;", len(pair.same), "functions in both", flush=True)
    states = [s for f in o.states or () for s in pickle.load(open(f, "rb"))]
    e = Explorer(pair, source, lines, states, o.seed)
    print("explorer", round(time.time() - t, 1), flush=True)
    for path in ([o.keep] if o.keep and o.keep.exists() else []) + o.also:
        kept = pickle.load(open(path, "rb"))
        for name in lines.left if not o.replay else ():        # (what a replay runs is counted afresh)
            for f in lines.left[name]:
                if f in kept["ran"][name]:
                    lines.left[name][f] -= {source_line for source_line in kept["ran"][name][f]}
            lines.entered[name] |= kept["entered"][name]
        e.tries.update(kept["tries"]); e.compared |= Counter(kept.get("compared", ())); e.cost.update(kept.get("cost", {}))
        e.by_run.update(kept.get("by_run") or {Path(path).name: {n: kept[n] for n in e.COUNTS}})
        e.uncased_at.update(kept["uncased_at"]); e.elsewhere_at.update(kept["elsewhere_at"])
        # (files that go on from the same one have its cases each)
        e.cases += [c for c in kept["cases"] if (c[0], c[2]) not in e.has]
        e.has.update((c[0], c[2]) for c in kept["cases"])
        for root, some in kept["pool"].items():
            e.pool[root] += [s for s in some if s not in e.pool[root]][-40:]
        for who, some in ((w, [c for c in some if c[0] in e.roots]) for w, some in kept["found"].items()):
            if not some:
                continue
            if len(some[0]) > 2 or who not in e.found:
                e.found.setdefault(who, []).extend(some[:3])
    if o.left:
        left_out(o.left, source, lines, e)
        e.say(); return
    if o.switches:
        Switches(pair, source, o.c.resolve()).say({f for f, _, line in switch_cases(source, lines) if line in lines.left["Branch"][f]})
        return
    if o.faults:
        e.faults(o.c.resolve(), o.faults, T.rom_data(), T.data_places())
        return
    if o.show:
        for who, cases in e.found.items():
            if any(s in who + str(cases[0][0]) for s in o.show):
                for root, what, *rest in cases[:1]:
                    print("=====", who, "|", root, "|", what[:600])
                    pair.show((pickle.loads(zlib.decompress(rest[1]))[0], None), rest[0])
        return
    if o.replay:
        print(len(e.cases), "cases kept", flush=True)
        e.found.clear(); e.by_run.clear()
        e.follow(*map(int, o.replay.split("/")), o.after) if o.after else e.replay(*map(int, o.replay.split("/")))
        print("BLAMED", *sorted(e.found))
    else:
        e.deepen(o.seconds, o.deep, o.only) if o.deep else e.explore(o.seconds, o.only)
    print("why not the game's:", e.all("why").most_common(12))
    print("cases of the verified version this one has not:", {f"{f} {k}": n for (f, k), n in e.all("uncased").most_common(40)})
    print("this one stops:", e.all("halted").most_common(20))
    print("states none of the game's, by what differs there:", {f"{f} {' '.join(k)}": n for (f, k), n in e.all("elsewhere").most_common(40)})
    if o.keep and not o.replay:
        ran = {n: {f: lines.total[n][f] - lines.left[n][f] for f in lines.total[n]} for n in lines.total}
        with open(o.keep, "wb") as f:
            pickle.dump({"ran": ran, "entered": lines.entered, "pool": {root: some[-40:] for root, some in e.pool.items()}, "cases": e.cases, "found": e.found,
                         "tries": e.tries, "compared": e.compared, "cost": e.cost, "by_run": {**e.by_run, f"{o.seed} {time.time()}": {n: getattr(e, n) for n in e.COUNTS}},
                         "uncased_at": e.uncased_at, "elsewhere_at": e.elsewhere_at}, f)


if __name__ == "__main__":
    sys.setrecursionlimit(60000)
    threading.stack_size(255 << 20)
    failed = []

    def work():
        try:
            main()
        except BaseException:
            failed.append(1); raise
    worker = threading.Thread(target=work)
    worker.start(); worker.join()
    sys.exit(bool(failed))
