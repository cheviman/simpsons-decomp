"""The C whose state is struct game against the verified version (main's 9053c56c), with no compiler, in the states tools/check_against_verified.py
looked for and kept: each case is the call of one function, the pads and the whole state it was called in. Both versions are put in that state
(tools/state_side.py), run the same function, and all they leave is compared: the work RAM, the tiles and the layers, the sprites, the palettes,
the settings, the sounds asked for.

  replay_cases.py CASES...              compares them; --part K/N the Kth of N parts, --keep FILE what was found, for --join
  replay_cases.py --join FILE...        the parts together: what was run, what differs and why
  replay_cases.py --again FILE...       the cases found different, again: with which impossible value put right they are the same
  replay_cases.py --why FILE...         of those that are left, the innermost function where each starts, and what it was given
  replay_cases.py --nulls CASES...      each function with each link it follows at 0, in cases where it was the same: the original goes on at its
                                        place 0, the colours of the text, as if an object were there; --states FILE... says how often the plays
                                        have that link at 0 in an object of that type
  replay_cases.py --faults N CASES...   N faults planted in the C, one at a time: how many the cases see

  --src DIR (src), --name NAME: another C, with its runtime, its tools and its symbols.txt beside it

CASES: {"cases": [(root, pads, state, functions)], "roots": {root: (the verified function, what it is given, our function's address, (object's
slot, numbers) or None, what ours is given, the place that says its bank)}}. All these files are pickles that these tools write: read none that
comes from anywhere else.

What is left apart, and is counted: a case where the verified version itself stops; one where it reads, or this C does, through a link the state
has to no object (a state of the game has none); a place of the original's the C has no member for. A place that several kinds of record use for
things of their own is one byte there and several members here: it differs only if none of them has the original's value"""
import argparse, ctypes, importlib.util, pickle, random, re, shutil, sys, threading, time, types, zlib
from collections import Counter, defaultdict
from pathlib import Path
ROOT = Path(__file__).resolve().parent.parent
sys.path[:0] = [str(ROOT / "tools")]
import both_versions as T
import check_against_verified as K
import state_side

FIRST, SIZE = K.OBJECTS, K.OBJECT_SIZE
# the original's memory that has something of the game's (the rest of the tiles' is never read)
KEPT = lambda a: a < 0x1900 or 0x2000 <= a < 0x3180 or 0x3840 <= a < 0x3880 or 0x3C00 <= a < 0x3E00 or a >= 0x4000
# the tiles' memory nothing compares: what the verified version writes there is told
GAPS = ((0x1800, 0x180C), (0x180D, 0x1840), (0x1900, 0x1A00), (0x1C00, 0x2000), (0x3800, 0x380C), (0x380D, 0x3840), (0x3880, 0x3A00), (0x3A02, 0x3C00), (0x3E00, 0x4000))
# the steps of the game's modes, scenes and stages, all under 80
GAME_STEPS = (0x4801, 0x4802, 0x4803, 0x4804, 0x4805, 0x4806, 0x1840, 0x18E0, 0x18E1, 0x18E2, 0x4878, 0x4879)


class Pair(K.Pair):
    def __init__(self, folder, name):
        folder = Path(folder).resolve()
        data, held = T.rom_data(), T.data_places()
        self.v, self.b = T.Verified(ROOT / "build/verified", data, held), state_side.StateBranch(folder, data, held, name)
        self.v.own, self.b.own = K.own_functions(T.KEEP / "verified_c/all.c"), K.own_functions(T.KEEP / f"{name}_c/all.c")
        for s in (self.v, self.b):
            s.call("start"); s.call("game_reset", 0, 0); s.said.clear(); s.asked.clear()
            s.clean = s.keep()
        self.watch = T.Watch()
        self.old, self.new = K.by_address(ROOT / "build/verified/symbols.txt"), K.by_address(folder.parent / "symbols.txt")
        self.ours = {a: n for n, a in self.new.items() if n in self.b.own}
        self.same = {n: self.ours[a] for n, a in self.old.items() if n in self.v.own and a in self.ours}
        self.has_not = [a for a in range(0x1800, 0x6000) if a not in self.b.has and KEPT(a)]
        self.unread, self.forgiven, says = None, Counter(), folder.parent / "tools/left_out.py"
        if says.exists():
            spec = importlib.util.spec_from_file_location("left_out", says); module = importlib.util.module_from_spec(spec)
            spec.loader.exec_module(module); self.unread = module.places
        self.astray, shadow = set(), self.v.space["f_simpsons_shadow_at"]

        def shadow_at(address, size):
            if not (0x2000 <= address < 0x3180 or 0x3840 <= address < 0x3880 or 0x3C00 <= address < 0x3E00):
                self.astray.add(address)
            return shadow(address, size)
        self.v.space["f_simpsons_shadow_at"] = shadow_at

    def step(self, root):
        """The call of each version, or None if this C has not the function, or not with the same parameters"""
        name, given, address, slot, ours, place = root
        x = address in self.ours and self.b.find(self.ours[address])
        head = x and (self.b.m.program.heads.get(x) or self.b.m.program.heads.get(self.ours[address]))
        if not head:
            return None
        ours = [self.b.pointer(FIRST + SIZE * slot[0], 0)] + slot[1] if slot else list(ours)
        return (name, given, x, tuple(ours), place) if len(head[0]) == len(ours) else None

    def start(self, state, pads, put=()):
        """Both in a kept state, with these bytes of it changed"""
        if put:
            self.v.set_image(state)
            for a, x in put:
                if 0x2000 <= a < 0x3000:        # (the sprites' memory, whatever the board has there now)
                    self.v.M[self.v.b + self.v.fields("sprite_ram")[0] + a - 0x2000] = x
                else:
                    self.v.poke(a, x)
            self.b.take(self.v)
        else:
            self.set_image(state)
        if pads:
            self.v.controls(0xFF, 0xFF, pads); self.b.controls(0xFF, 0xFF, pads)

    def left_out(self):
        """What this C has no place for, taken from the verified version so that it is not compared: the places it changed"""
        v, b = self.v, self.b
        image, q, m = bytearray(b.projected()), v.parts(), bytearray(0x6000)
        m[0x1840:0x1900], m[0x3840:0x3880], m[0x3C00:0x3E00], m[0x2000:0x3000], m[0x3000:0x3180] = q["spare"], q["names"], q["jobs"], q["sprite_ram"], q["rows"]
        m[0x4000:] = v.work_ram()[::-1]
        changed = [a for a in self.has_not if m[a] != image[a]]
        for a in changed:
            image[a] = m[a]
        b.last = b.last[0], bytes(image)
        return changed

    def judged(self):
        """What no name of the C explains: (the work RAM's places, the other parts)"""
        d, q = self.differs()
        d = [a for a in d if self.v.byte(a) not in self.b.said_by(a)]
        if d and self.unread:               # (what the original writes in an object and nobody reads, as this C's state.h says it)
            nobodys = self.unread(bytes(0x4000) + self.v.work_ram()[::-1])
            self.forgiven.update(a if a < FIRST else (self.v.byte(a - (a - FIRST) % SIZE + 1) & 0x7F, (a - FIRST) % SIZE) for a in d if a in nobodys)
            d = [a for a in d if a not in nobodys]
        if any(k in q for k in ("jobs", "spare", "names")):
            t, m = self.v.at("tile_ram"), self.b.projected()
            for k, x, y in (("jobs", 0x3C00, 0x3E00), ("spare", 0x1840, 0x1900), ("names", 0x3840, 0x3880)):
                if k in q and not any(t[a] != m[a] and t[a] not in self.b.said_by(a) for a in range(x, y)):
                    del q[k]
        return d, q

    def compare(self, step, seconds=4):
        """How both end, the places only the original has that changed, and what differs"""
        self.astray.clear()
        a, b = self.run(step, seconds)
        if a[0] not in ("returned", "frame"):
            return a, b, (), (), {}
        only = self.left_out()
        return a, b, only, *self.judged()


class OutOfMemory(Exception):
    pass


def memory():
    """The MB this process has"""
    class Counters(ctypes.Structure):
        _fields_ = [("size", ctypes.c_ulong), ("faults", ctypes.c_ulong)] + [(f"n{i}", ctypes.c_size_t) for i in range(8)]
    c, kernel = Counters(), ctypes.windll.kernel32
    c.size = ctypes.sizeof(c); kernel.GetCurrentProcess.restype = ctypes.c_void_p
    kernel.K32GetProcessMemoryInfo(ctypes.c_void_p(kernel.GetCurrentProcess()), ctypes.byref(c), c.size)
    return max(c.n1, c.n7) >> 20


MOST_MEMORY = 1200


def within(what):
    """Stops the job when it has more memory than it is given, and says where it was"""
    if memory() > MOST_MEMORY:
        raise OutOfMemory(f"{memory()} MB at {what}")


def load(paths):
    """The cases of several files, each once, and their roots"""
    cases, roots, has = [], {}, set()
    for path in paths:
        d = pickle.loads(Path(path).read_bytes())
        roots |= d["roots"]
        for c in d["cases"]:
            if (c[0], c[2]) not in has:
                has.add((c[0], c[2])); cases.append(c)
    return cases, roots


def spied(p):
    """The set each function of this C puts its name in when it runs"""
    ran = set()

    def spy(name, f):
        def g(*a, **k):
            ran.add(name)
            return f(*a, **k)
        return g
    for name in p.b.own:
        if x := p.b.find(name):
            p.b.space["f_" + x] = spy(name, p.b.space["f_" + x])
    return ran


def compare(p, cases, roots, part, parts, keep):
    n, found, compared, only, gaps, nowhere, uncalled, runs = Counter(), {}, Counter(), Counter(), Counter(), Counter(), Counter(), {}
    ran, told = spied(p), time.time()

    def save():
        if keep:
            Path(keep).write_bytes(pickle.dumps(dict(n=n, found=found, compared=compared, only=only, gaps=gaps, nowhere=nowhere, uncalled=uncalled, runs=runs)))
    for i, (root, pads, packed, _) in enumerate(cases):
        if i % parts != part:
            continue
        step = p.step(roots[root]) if root in roots else None
        if not step:
            uncalled[root] += 1; continue
        p.start(pickle.loads(zlib.decompress(packed)), pads)
        before = p.v.at("tile_ram"); ran.clear()
        a, b, changed, d, q = p.compare(step)
        if a[0] not in ("returned", "frame"):
            n["the verified version stops"] += 1; continue
        n["compared"] += 1; compared.update(ran); only.update(changed); runs[i] = frozenset(ran)
        after = p.v.at("tile_ram")
        gaps.update((step[0], x) for x, y in GAPS if after[x:y] != before[x:y])
        if a[0] == b[0] and not d and not q:
            n["the same"] += 1; continue
        del runs[i]
        if p.astray or b[0] == "stopped" and str(b[1]).startswith("no record at"):
            n["through a link of the state to nothing"] += 1; nowhere[step[0]] += 1; continue
        n["different"] += 1
        said = f"{b[1]} in {'%s:%s' % p.b.stopped_at}" if b[0] == "stopped" and str(b[1]).startswith("no link") else str(b[1])[:90]
        key = step[0], b[0] if b[0] != "returned" else "", said if b[0] in ("stopped", "broke") else "", tuple(sorted(q)), tuple(d[:6])
        found.setdefault(key, [0, (roots[root], pads, packed), [(a_, p.v.byte(a_), p.b.byte(a_)) for a_ in d[:12]]])[0] += 1
        if time.time() - told > 60:
            told = time.time(); save(); print(time.strftime("%H:%M:%S"), i, dict(n), len(found), "|", memory(), "MB", flush=True); within(f"case {i}")
    save()
    return dict(n=n, found=found, compared=compared, only=only, gaps=gaps, nowhere=nowhere, uncalled=uncalled, runs=runs)


def joined(paths):
    whole = None
    for path in paths:
        d = pickle.loads(Path(path).read_bytes())
        if whole is None:
            whole = d; continue
        for k, x in d.items():
            if k == "found":
                for key, (count, *rest) in x.items():
                    whole[k].setdefault(key, [0, *rest])[0] += count
            else:
                whole[k].update(x)
    return whole


def tell(d, own):
    print("cases:", ", ".join(f"{k} {c:,}" for k, c in d["n"].most_common()))
    print(f"functions compared: {len(d['compared']):,} of {len(own):,}; 40 times or more {sum(c >= 40 for c in d['compared'].values()):,}, under 5 {sum(c < 5 for c in d['compared'].values())}")
    print("never:", " ".join(sorted(own - set(d["compared"]))))
    print("not called alone (their parameters are not the original's):", len(d["uncalled"]), "roots,", sum(d["uncalled"].values()), "cases")
    print("the verified version changed places this C has not:", " ".join(f"{a:04X}:{c}" for a, c in d["only"].most_common(30)))
    print("and places nothing compares:", Counter(f"{x:04X}" for _, x in d["gaps"]))
    print("links to nothing:", len(d["nowhere"]), "functions", d["nowhere"].most_common(12))
    print(len(d["found"]), "different differences:")
    for key, (count, _, z) in sorted(d["found"].items(), key=lambda x: -x[1][0])[:60]:
        print(f"  {count} {key[0]} {key[1]} {key[2]} {' '.join(key[3])} " + " ".join(f"{a:04X}={x:02X}/{y:02X}" for a, x, y in z[:6]))


# ---- the values a state of the game can not have ----

class Impossible:
    """What the random changes of the states put in and the game never does: [(what, what to put right)]. That none of these is ever there was
    measured in the 2,597 states of the plays and in what the C and the records of the ROM put in each place (docs: r31-checker.md)"""

    def __init__(self, p):
        self.records = K.records(T.rom_data()["program"])
        self.links = sorted({t[3] for t in p.b.things if t[2] == "LINK"})
        self.floors = sorted({(t[3], t[2]) for t in p.b.things if t[2] in ("FLOOR_CELL", "FLOOR_ROW")})
        self.all = [("the step of an action with its top bit", self.each(self.action)), ("the state of an object with its top bit", self.each(self.state)),
                    ("a step of the game with its top bit", self.steps), ("a parameter no record of the ROM gives", self.each(self.parameter)),
                    ("a player holding what can not be held", self.held), ("a link to what is no object", self.link), ("an object on no floor", self.floor),
                    ("a floor higher than there are", self.each(lambda w, o, i: [(o + 0x5C, 0)] if w[o + 0x5C] else []))]

    @staticmethod
    def each(f):
        return lambda w: [x for i in range(6, 33) for x in f(w, FIRST + SIZE * i, i)]

    def action(self, w, o, i):
        return [(o + x, w[o + x] ^ 0x80) for x in (0x28, 0x29) if 0x60 <= w[o + x] < 0xA0]

    def state(self, w, o, i):
        return [(o + 2, w[o + 2] ^ 0x80)] if 0x60 <= w[o + 2] < 0xA0 or 0xA0 < w[o + 2] < 0xF0 else []

    def steps(self, w):
        return [(a, w[a] & 0x7F) for a in GAME_STEPS if w[a] >= 0x80]

    def parameter(self, w, o, i):
        list_ = next(l for l, (_, first, end) in K.LISTS.items() if first <= i < end) if i >= 8 else None
        known = {s for _, s in self.records.get((list_, w[o + 1] & 0x7F), ())}
        return [(o + 3, max(known))] if known and w[o + 3] > max(known) else []

    @staticmethod
    def object_at(w, a):
        x = w[a] << 8 | w[a + 1]
        return x if FIRST <= x < FIRST + SIZE * 33 and (x - FIRST) % SIZE == 0 else 0

    def held(self, w):
        out = []
        for i in range(0, 8, 2):
            h = self.object_at(w, FIRST + SIZE * i + 0x3F)
            out += [(h + 4, 4)] if h and w[h + 4] not in (3, 4, 5) else []
        return out

    def link(self, w):
        return [x for a in self.links if w[a] | w[a + 1] and not self.object_at(w, a) for x in ((a, 0x4A), (a + 1, 0x40))]

    def floor(self, w):
        return [x for a, what in self.floors if not 0x4000 <= w[a] << 8 | w[a + 1] < 0x4800 for x in ((a, 0x44), (a + 1, 0 if what == "FLOOR_ROW" else 0x14))]


def again(p, found, part, parts, keep):
    """Each difference with one thing put right at a time, and then with more of them together"""
    wrong, why, left = Impossible(p), Counter(), {}
    who = defaultdict(Counter)

    def differs(root, pads, state, rights):
        p.v.set_image(state)
        w = p.v.at("tile_ram")[:0x4000] + p.v.work_ram()[::-1]
        put = {a: x for right in rights for a, x in right(w) if a >= 0x4000}
        if rights and not put:
            return None
        p.start(state, pads, list(put.items()))
        a, b, _, d, q = p.compare(p.step(root))
        if a[0] not in ("returned", "frame"):
            return None
        return a[0] != b[0] or bool(d) or bool(q)
    for i, (key, (count, (root, pads, packed), z)) in enumerate(sorted(found.items(), key=lambda x: str(x[0]))):
        if i % parts != part:
            continue
        state = pickle.loads(zlib.decompress(packed))
        reason = "nothing: it is the same now" if differs(root, pads, state, []) is False else None
        reason = reason or next((name for name, right in wrong.all if differs(root, pads, state, [right]) is False), None)
        reason = reason or next((", ".join(name for name, _ in wrong.all[:j]) for j in range(2, len(wrong.all) + 1)
                                 if differs(root, pads, state, [right for _, right in wrong.all[:j]]) is False), None)
        why[reason] += 1; who[reason][key[0]] += 1
        if not reason:
            left[key] = [count, (root, pads, packed), z]
    for reason, count in why.most_common():
        print(count, reason or "LEFT", dict(who[reason].most_common(200 if not reason else 8)), flush=True)
    if keep:
        Path(keep).write_bytes(pickle.dumps(dict(n=why, found=left)))


# ---- the links at 0 ----

def followed(p, folder, dirs):
    """{function of these folders: the links of the state its body names, by itself or by the inline functions of the headers}: (record, member)"""
    folder = Path(folder)
    named = [(s, path, re.compile(rf"\bgame\.{re.escape(path)}\b" if s == "game" else rf"->{re.escape(path)}\b"))
             for s, path in sorted({(t[5][0] if type(t[5]) is tuple else "game", re.sub(r"\[\d+\]$", "", t[7].split(".", 1)[1])) for t in p.b.things if t[2] in ("LINK", "DATA_LINK")})]
    of = lambda body: {(s, path) for s, path, x in named if x.search(body)}
    heads = {f[1]: of(f[3]) for h in folder.rglob("*.h") for f in K.FUNCTION.finditer(h.read_text(encoding="utf-8"))}
    out = {}
    for path in sorted(folder.rglob("*.c")):
        if not dirs or path.relative_to(folder).parts[0] in dirs:
            for f in K.FUNCTION.finditer(path.read_text(encoding="utf-8")):
                some = of(f[3]).union(*(heads[w] for w in set(re.findall(r"\b(\w+)\(", f[3])) & heads.keys()))
                if some:
                    out[f[1]] = sorted(some)
    return out


def zeros(p, states):
    """How many times the plays have each link of an object at 0 and not: {(type, its place in the object): [at 0, not]}, by what list its slot is of"""
    out = defaultdict(lambda: [0, 0])
    places = sorted({t[3] - FIRST for t in p.b.things if t[2] in ("LINK", "DATA_LINK") and type(t[5]) is tuple and t[5][0] == "object" and t[6] == 0})
    for path in states:
        for *_, state in pickle.loads(Path(path).read_bytes()):
            p.v.set_image(pickle.loads(zlib.decompress(state))); w = p.v.work_ram()[::-1]
            for i in range(33):
                o = FIRST - 0x4000 + SIZE * i
                if w[o] > 2:
                    who = "player" if i < 8 else f"{next(l for l, (_, a, b) in K.LISTS.items() if a <= i < b)}:{w[o + 1] & 0x7F:02X}"
                    for x in places:
                        out[who, x][bool(w[o + x] | w[o + x + 1])] += 1
    return dict(out)


def nulls(p, folder, dirs, cases, roots, d, part, parts, keep, many=3):
    links, by, told = followed(p, folder, dirs), defaultdict(list), time.time()
    for i, ran in d["runs"].items():
        for f in ran:
            if f in links:
                by[f].append(i)
    r, n, found, untried = random.Random(5), Counter(), {}, []
    where = defaultdict(list)           # (record, member) -> its places
    for t in p.b.things:
        if t[2] in ("LINK", "DATA_LINK"):
            where[t[5][0] if type(t[5]) is tuple else "game", re.sub(r"\[\d+\]$", "", t[7].split(".", 1)[1])].append((t[3], t[6]))
    for turn, f in enumerate(sorted(links)):
        if turn % parts != part:
            continue
        x, given = p.b.find(f), []
        if not x or not by[f]:
            untried.append(f); continue
        plain = p.b.space["f_" + x]

        def noted(*a):
            given.append(a)
            return plain(*a)
        for i in r.sample(by[f], min(many, len(by[f]))):
            root, pads, packed, _ = cases[i]
            state, step = pickle.loads(zlib.decompress(packed)), p.step(roots[root])
            given.clear(); p.b.space["f_" + x] = noted
            try:
                p.start(state, pads); p.compare(step)
            finally:
                p.b.space["f_" + x] = plain
            slots = {(p.b.place_of(a) - FIRST) // SIZE for some in given[:4] for a in some if isinstance(a, int) and p.b.game <= a < p.b.game + p.b.game_size}
            p.v.set_image(state); w = p.v.at("tile_ram")[:0x4000] + p.v.work_ram()[::-1]
            for link in links[f]:
                # (the sprites' lenders, all at once: whose block of 8 goes on in none)
                tries = [where[link]] if link[0] == "sprite_entry" else [[x] for x in where[link] if link[0] == "game" or link[0] == "object" and x[1] in slots]
                for places in tries:
                    place = places[0][0]
                    if link[0] != "sprite_entry" and not w[place] | w[place + 1]:
                        n["already 0"] += 1; continue
                    p.start(state, pads, [(x + k, 0) for x, _ in places for k in (0, 1)])
                    a, b, _, d_, q = p.compare(step)
                    if a[0] not in ("returned", "frame"):
                        n["the verified version stops"] += 1; continue
                    if a[0] == b[0] and not d_ and not q:
                        n["the same"] += 1; continue
                    at = p.b.stopped_at if b[0] == "stopped" and str(b[1]).startswith("no link") else None
                    n["this C follows a link to nothing" if at else "different"] += 1
                    object_ = f"{w[place - (place - FIRST) % SIZE + 1]:02X}/{w[place - (place - FIRST) % SIZE + 2]:02X}" if link[0] == "object" else ""
                    key = f, ".".join(link), at or (b[0], str(b[1])[:60] if b[0] != "returned" else "", tuple(d_[:4]), tuple(sorted(q)))
                    found.setdefault(key, [0, (roots[root], pads, packed), (place, object_), [(a_, p.v.byte(a_), p.b.byte(a_)) for a_ in d_[:8]]])[0] += 1
        if time.time() - told > 60:
            told = time.time(); print(time.strftime("%H:%M:%S"), turn, "of", len(links), dict(n), len(found), "|", memory(), "MB", flush=True); within(f)
    if keep:
        Path(keep).write_bytes(pickle.dumps(dict(n=n, found=found, untried=untried, links=links)))
    print(len(links), "functions follow a link;", len(untried), "of this part in no case:", " ".join(untried)); print(dict(n))


def tell_nulls(p_own, files, zero, all_c):
    n, found, untried = Counter(), {}, []
    for path in files:
        d = pickle.loads(Path(path).read_bytes()); n += d["n"]; untried += d["untried"]
        for k, x in d["found"].items():
            found.setdefault(k, [0, *x[1:]])[0] += x[0]
    lines, by = Path(all_c).read_text(encoding="utf-8").split("\n"), defaultdict(list)
    print(dict(n), "| in no case:", len(untried))
    for (f, link, at), x in found.items():
        by[link, at if len(at) == 2 else (f, at[0] + " " + at[1])].append((f, x, at))
    for (link, at), some in sorted(by.items(), key=lambda x: (x[0][0], str(x[0][1]))):
        types_ = sorted({x[2][1] for _, x, _ in some})
        offset = (some[0][1][2][0] - FIRST) % SIZE
        plays = {who: tuple(c) for (who, o), c in zero.items() if o == offset and c[0] and any(ty and who.endswith(":%02X" % (int(ty[:2], 16) & 0x7F)) or who == "player" and some[0][1][2][0] < FIRST + 8 * SIZE for ty in types_)}
        code = lines[at[1] - 1].strip()[:120] if isinstance(at[1], int) and at[1] else " ".join(f"{a:04X}={v:02X}/{b:02X}" for a, v, b in some[0][1][3][:5])
        print(f"{link} | {at[0]} {at[1]} | {code} | {sum(x[0] for _, x, _ in some)} from {' '.join(sorted({f for f, _, _ in some})[:4])} | type/state {' '.join(types_[:6])} | at 0 in the plays: {plays or 'never'}")


# ---- where a difference starts ----

def traced(p, side, run, look):
    """What each of the functions both have finds and leaves"""
    log, kept, depth, crc = [], {}, [0], zlib.crc32

    def memory():
        if side is p.v:
            return bytes(look(side.at("tile_ram")[:0x4000] + side.work_ram()[::-1]))
        return bytes(look(bytes(side.M[side.memory:side.memory + 0x1800]) + side.projected()[0x1800:]))

    def wrap(f, key):
        def g(*given):
            side.settle(); before = crc(memory()); i = len(log); log.append(None); depth[0] += 1
            done = None
            try:
                done = f(*given)
                return done
            finally:
                depth[0] -= 1; side.settle(); m = memory()
                log[i] = (key, before, crc(m), len(log), given, done, m)
        return g
    for old, new in p.same.items():
        if x := side.find(old if side is p.v else new):
            kept["f_" + x] = side.space["f_" + x]; side.space["f_" + x] = wrap(side.space["f_" + x], new)
    try:
        end = run()
    finally:
        side.space.update(kept)
    return end, [x for x in log if x]


def why(p, found, part, parts, only):
    import operator
    look = [a for a in (*range(0, 0x1800), *range(0x1840, 0x1900), *range(0x3840, 0x3880), *range(0x3C00, 0x3E00), *range(0x4000, 0x6000))
            if (a in p.b.has or a < 0x1800) and not 0x5D80 <= a < 0x5E00 and a not in T.LEFT_OUT]
    take = operator.itemgetter(*look)

    def name_of(a):
        return next((f"{t[7]}#{t[6]}" for t in p.b.things if t[3] <= a < t[3] + max(state_side.WIDTH[t[2]], 1)), f"{a:04X}") if a >= 0x1800 else f"{a:04X}"
    for i, (key, (count, (root, pads, packed), z)) in enumerate(sorted(found.items(), key=lambda x: str(x[0]))):
        if i % parts != part or only and key[0] not in only:
            continue
        step = p.step(root); p.start(pickle.loads(zlib.decompress(packed)), pads)
        start = p.v.at("tile_ram")[:0x4000] + p.v.work_ram()[::-1]
        if step[0] == "irq_handler":
            p.next_picture()
        else:
            p.inside(step[4] >> 13)
        a, ours_of = traced(p, p.v, lambda: T.ends(p.v, p.watch, 20, *step[:2]), take)
        b, theirs = traced(p, p.b, lambda: T.ends(p.b, p.watch, 20, *step[2:4]), take)
        left = defaultdict(list)
        for x in theirs:
            left[x[:2]].append(x)
        guilty = [(x[3] - j, j, x) for j, x in enumerate(ours_of) if x[:2] in left and all(x[2] != y[2] for y in left[x[:2]])]
        end = f"{b[0]} {str(b[1])[:60] if b[0] != 'returned' else ''}"
        if not guilty:
            only_, more = Counter(x[0] for x in ours_of), Counter(x[0] for x in theirs)
            print("??", key[0], count, end, "| only the verified one calls", dict(only_ - more), "| only this one", dict(more - only_)); continue
        x = min(guilty, key=lambda g: g[:2])[2]; y = left[x[:2]][0]
        d = [j for j in range(len(look)) if x[6][j] != y[6][j]]
        print(f"** {x[0]} | in {key[0]} {count} | {end} |", " ".join(f"{look[j]:04X}:{name_of(look[j])}={x[6][j]:02X}/{y[6][j]:02X}(was {start[look[j]]:02X})" for j in d[:5]),
              len(d), "| given", " ".join(f"{g:X}" if isinstance(g, int) else str(g) for g in x[4][:5]))
        at = {(a_ - FIRST) // SIZE for a_, _, _ in z if FIRST <= a_ < FIRST + 33 * SIZE} | {(g - FIRST) // SIZE for g in x[4][:1] if isinstance(g, int) and FIRST <= g < FIRST + 33 * SIZE}
        for n in sorted(at)[:3]:
            o = FIRST + SIZE * n
            print(f"     object {n}:", " ".join(start[o + j:o + j + 8].hex() for j in range(0, SIZE, 8)))


# ---- its own faults ----

def faults(p, folder, many, cases, roots, d):
    """Faults of tools/check_against_verified.py's kinds, one at a time, in the cases that ran the function of each and were the same without it"""
    folder, by = Path(folder).resolve(), defaultdict(list)
    for i, ran in d["runs"].items():
        for f in ran:
            by[f].append(i)
    files = {}
    for path in folder.rglob("*.c"):
        for f in K.FUNCTION.finditer(path.read_text(encoding="utf-8")):
            files[f[1]] = path.relative_to(folder).as_posix()
    planted = T.KEEP / "planted_state"
    shutil.rmtree(planted, ignore_errors=True)
    for n in ("runtime", "tools", "build"):
        if n != "build":
            shutil.copytree(folder.parent / n, planted / n, ignore=shutil.ignore_patterns("__pycache__"))
    (planted / "build").mkdir()
    for n in ("data_places.txt", "loaded_assets.pickle"):
        shutil.copy(folder.parent / "build" / n, planted / "build" / n)
    shutil.copytree(folder.parent / "assets/data", planted / "assets/data")
    asked = types.SimpleNamespace(cases=[(0, 0, 0, {("Branch", f) for f in by})], s=types.SimpleNamespace(file=files), KINDS=K.Explorer.KINDS)
    done = K.Explorer.plant(asked, folder, planted / "src", many)
    other = None
    while not other:
        try:
            other = state_side.StateBranch(planted / "src", T.rom_data(), T.data_places(), "planted_state")
        except T.c_model.CError as e:           # (a member the structure does not have: that fault is taken back)
            line = int(re.match(r"\S*?:(\d+)", str(e))[1])
            whole = "\n".join((T.KEEP / "planted_state_c/all.c").read_text(encoding="utf-8").split("\n")[:line]) + "\n}\n"
            name = [f[1] for f in K.FUNCTION.finditer(whole)][-1]
            bad = next(x for x in done if x[0] == name); done.remove(bad)
            path = planted / "src" / files[name]; text = path.read_text(encoding="utf-8")
            f = next(f for f in K.FUNCTION.finditer(text) if f[1] == name)
            body = f[3].replace(bad[3], bad[2], 1); assert body != f[3], bad
            path.write_text(text[:f.start(3)] + body + text[f.end(3):], encoding="utf-8")
            print("not a fault of the language's, taken back:", *bad, flush=True)
    print(len(done), "faults planted", flush=True)

    def functions(side):
        return {m[1]: m[0] for m in re.finditer(r"^def (f_\w+)\(.*?(?=^\S|\Z)", side.m.source, re.S | re.M)}
    here, there, seen, missed, tried = functions(p.b), functions(other), Counter(), [], 0
    r = random.Random(many)
    for name, kind, was, now in done:
        changed = [n for n in (f"f_{name}", f"f_{name}__all") if n in there and re.sub(r"#=\d+", "", there[n]) != re.sub(r"#=\d+", "", here.get(n, ""))]
        caught, some = False, r.sample(by[name], min(60, len(by[name]))) if changed else []
        for i in some:
            root, pads, packed, _ = cases[i]
            real = {n: p.b.space[n] for n in changed}
            for n in changed:
                exec(there[n], p.b.space)
            try:
                p.start(pickle.loads(zlib.decompress(packed)), pads)
                a, b, _, d_, q = p.compare(p.step(roots[root]))
            finally:
                p.b.space.update(real)
            tried += 1
            if a[0] != b[0] or d_ or q:
                caught = True; break
        seen[kind, caught] += 1
        if not caught:
            missed.append((name, len(some), "" if changed else "the same in Python", was, now))
    print(f"{len(done)} faults, one at a time: {sum(c for (_, k), c in seen.items() if k)} caught, in {tried} runs")
    for kind in K.Explorer.KINDS:
        if seen[kind, True] + seen[kind, False]:
            print(f"  {kind}: {seen[kind, True]} of {seen[kind, True] + seen[kind, False]}")
    for name, looked, why_, was, now in missed:
        print(f"NOT CAUGHT {name} ({looked} cases {why_}): {was}  ->  {now}")


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("files", nargs="+")
    ap.add_argument("--src", default=str(ROOT / "src")); ap.add_argument("--name", default="state")
    ap.add_argument("--part", default="0/1"); ap.add_argument("--keep"); ap.add_argument("--only", nargs="*", default=())
    ap.add_argument("--nulls", action="store_true"); ap.add_argument("--dirs", nargs="*", default=()); ap.add_argument("--states", nargs="*", default=())
    ap.add_argument("--join", action="store_true"); ap.add_argument("--again", action="store_true"); ap.add_argument("--why", action="store_true")
    ap.add_argument("--faults", type=int); ap.add_argument("--runs", nargs="*", default=(), help="with --faults and --nulls: what the comparison of the same CASES kept")
    o = ap.parse_args(); part, parts = map(int, o.part.split("/"))

    def work():
        t0 = time.time()
        if o.join:
            path = T.KEEP / f"{o.name}_c/all.c"
            return tell(joined(o.files), K.own_functions(path))
        if o.nulls and o.states:            # (the parts' files, and the states of the plays)
            p = Pair(o.src, o.name)
            return tell_nulls(p.b.own, o.files, zeros(p, o.states), T.KEEP / f"{o.name}_c/all.c")
        p = Pair(o.src, o.name); print("both loaded in", round(time.time() - t0), "s", flush=True)
        if o.again:
            again(p, joined(o.files)["found"], part, parts, o.keep)
        elif o.why:
            why(p, joined(o.files)["found"], part, parts, o.only)
        elif o.nulls:
            cases, roots = load(o.files); nulls(p, o.src, set(o.dirs), cases, roots, joined(o.runs), part, parts, o.keep)
        elif o.faults:
            cases, roots = load(o.files); faults(p, o.src, o.faults, cases, roots, joined(o.runs))
        else:
            cases, roots = load(o.files); print(len(cases), "cases", flush=True)
            tell(compare(p, cases, roots, part, parts, o.keep), p.b.own)
        if p and p.forgiven:
            print("written by the original where nobody reads (an object's type and byte, or the place), and not compared:", dict(p.forgiven))
        print(round(time.time() - t0), "s,", memory(), "MB")
    sys.setrecursionlimit(60000); threading.stack_size(255 << 20)
    t = threading.Thread(target=work); t.start(); t.join()


if __name__ == "__main__":
    main()
