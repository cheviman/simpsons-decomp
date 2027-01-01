# license:BSD-3-Clause
# copyright-holders:Sebastian Toyos
"""
Name:        loaded_assets.py
Description: the game's data as the runtime loads them (runtime/src/assets.c, run in tools/c_model.py), for the tools that run the C
Version:     0.1.0
Created:     30-12-2026
Modified:    30-12-2026
Author:      Sebastian Toyos

loaded() gives what assets.c makes of assets/data: the stretches, each its bytes and its links, and where each piece is. It is kept in
build/ until the assets, or assets.c, change.

Made(folder, big_endian) is what runtime/src/program_data.c makes of them for the C of a folder: its tables, at the same place of any
model's memory (BASE), which places of the data the C reads as records of each kind, and where in the assets a pointer of the C is. Kept
in build/ too: the loader takes a minute in the model. A C that has the state by its places finds an object or a variable that the data name
by its place too: it is given those (at_places).
"""
import bisect
import hashlib
import pickle
import re
import struct
import time
from collections import defaultdict
from pathlib import Path

import c_model
import data_assets
import data_names

ROOT = Path(__file__).resolve().parent.parent
BASE, ROOM = 0x600000, 0x1000000    # Made's bytes in a model's memory, and the room kept for them
KEPT = ROOT / "build" / "loaded_assets.pickle"
# game/assets.h: GAME_DATA_SLACK, _SET, _AFTER_SET, _NUMBER, _LAST_SET
SLACK, SET, AFTER_SET, NUMBER, LAST_SET = 256, 0x2000, 0x10000, 0xFFFFFFFF, "fixed_program_start"
OF_THE_TOOL = """#include "{source}"
int load_data(const char *folder) {{ return read_program_data(folder); }}
const char *said(void) {{ return g_problem; }}
const char *name_of(uint32_t index, uint32_t *place)
{{
	if (index >= g_name_count)
		return 0;
	place[0] = g_names[index].stretch;
	place[1] = g_names[index].at;
	return g_names[index].name;
}}
"""


def headers_of(folder):
    """Where a version's headers are: those of its own time, if it comes with them, or the runtime's. One that has the state by its places
    reads it with tools/placed's, which go first"""
    folder = Path(folder)
    own = [one for one in (folder / "headers", folder.parent / "runtime/include") if one.exists()]
    placed = [] if (folder / "state_places.c").exists() else [ROOT / "tools/placed"]
    return [*placed, *(own[:1] or [ROOT / "runtime/include"])]


def loaded(folder=None):
    """([(bytes, [(at, stretch, to)], [a piece's end])], {name: (stretch, at, length)})"""
    folder = folder or ROOT / "assets"
    source = ROOT / "runtime/src/assets.c"
    files = sorted((folder / "data").glob("*.txt")) + [source, ROOT / "runtime/include/game/assets.h",
                                                       ROOT / "runtime/include/game/data_names.h"]
    stamp = hashlib.sha1(b"".join(path.name.encode() + path.read_bytes() for path in files)).hexdigest()
    if KEPT.exists():
        kept, *data = pickle.loads(KEPT.read_bytes())
        if kept == stamp:
            return data
    model = c_model.Program(include=[ROOT / "runtime/include", source.parent], unaligned=True, host={}, define={"GAME_BIG_ENDIAN": 0})
    extra = ROOT / "build" / "loaded_assets.c"
    extra.write_text(OF_THE_TOOL.format(source=source.as_posix()), encoding="ascii")
    model.add(extra)
    for name in model.functions:
        if name not in model.defined and name not in c_model.File.LIBRARY:
            model.host[name] = None                 # (the sheets', the sound's: not asked for)
    module = model.link(1 << 27)
    M = module.M
    if not module.call("load_data", module.new(str(folder).encode() + b"\0")):
        raise SystemExit("assets.c: " + module.text(module.call("said")))
    where = module.malloc(16)
    first = module.call("game_assets_data", where)
    count, = struct.unpack_from("<I", M, where)
    stretches = []
    for index in range(count):                      # (the model's pointers are 4 bytes)
        at, size, links, many = struct.unpack_from("<4I", M, first + 24 * index)
        ends, pieces = struct.unpack_from("<2I", M, first + 24 * index + 16)
        stretches.append((bytes(M[at:at + size]), [struct.unpack_from("<i2I", M, links + 12 * number) for number in range(many)],
                          list(struct.unpack_from(f"<{pieces}I", M, ends))))
    names, index = {}, 0
    while name := module.call("name_of", index, where):
        names[module.text(name)] = struct.unpack_from("<2I", M, where)
        index += 1
    lengths = {}
    for line in (folder / "data/layout.txt").read_text(encoding="ascii").splitlines():
        if line.strip() and not line.startswith("- "):
            lengths[line.split()[0]] = int(line.split()[1])
    names = {name: (*place, lengths[name]) for name, place in names.items()}
    KEPT.write_bytes(pickle.dumps((stamp, stretches, names)))
    return [stretches, names]


def named_words(folder=None):
    """[(a piece, where in it, "object", "name" or "unread", what the assets say)]: the words of the data that say an object or a variable of
    the game's (tools/data_names.py)"""
    folder, found = (folder or ROOT / "assets") / "data", []
    layouts = data_assets.Layouts.written(folder)
    # (a line gives as many bytes wherever what it names is)
    places = defaultdict(int)
    for path in sorted(folder.glob("*.txt")):
        if path.name in ("layout.txt", data_assets.STRUCTURES):
            continue
        name, at = None, 0
        for line in path.read_text(encoding="ascii").splitlines():
            kind, *items = line.split() or [""]
            if line.startswith("["):
                name, at = line[1:line.index("]")], 0
                continue
            if kind in data_assets.NAMED:
                found.append((name, at, kind, items[0]))
            elif kind == "record":
                inside = at
                for (value, _), item in zip(layouts.structs[items[0]], items[1:]):
                    if value in data_assets.NAMED:
                        found.append((name, inside, value, item))
                    inside += data_assets.TYPE_SIZES[value]
            at += len(data_assets.parse_lines([line], places, layouts))
    return found


def at_places(data, names):
    """The data with the original's place of each object and each variable that they name"""
    held = [bytearray(one) for one, _, _ in data]
    for piece, at, kind, text in named_words():
        stretch, first, _ = names[piece]
        held[stretch][first + at:first + at + 2] = data_names.word_of(kind, text).to_bytes(2, "big")
    return [(bytes(one), links, ends) for one, (_, links, ends) in zip(held, data)]


class Made:
    """The tables of a folder's C (src/), as the loader makes them, in a model's memory from BASE on: bytes, and the tables' pointers.
    A kind of record is (its name, its bytes in the assets, in the C, its parts: (in the C's, in the assets', bytes, leads to, past,
    mask, value))"""

    def __init__(self, folder, big_endian=False):
        self.order = "big" if big_endian else "little"
        self.data, self.names = loaded()
        if not (Path(folder) / "state_places.c").exists():
            self.data = at_places(self.data, self.names)
        host = dict(game_assets_data=self.game_assets_data, game_assets_piece=self.game_assets_piece)
        program = c_model.Program(include=[*headers_of(folder), folder], unaligned=True, big_endian=big_endian, host=host,
                                  define={"GAME_BIG_ENDIAN": int(big_endian)})
        for path in (ROOT / "runtime/src/program_data.c", Path(folder) / "table.c"):
            program.add(path)
        for name in program.functions:
            if name not in program.defined and name not in c_model.File.LIBRARY:
                program.host.setdefault(name, None)
        for name in ("game", "game_memory", "game_screen", "nobody_object"):     # (the state's: the loader has none of it)
            program.places.setdefault(name, 0)
        self.model = program.link(BASE + ROOM + 0x100000)
        self.model.heap = BASE
        stamp = hashlib.sha1(repr((sorted(program.data.items()), self.model.source, self.data, sorted(self.names.items()))).encode())
        kept = ROOT / "build" / f"made_data.{stamp.hexdigest()[:12]}.pickle"
        if not kept.exists():
            started = time.time()
            problem = self.model.call("game_data_load")
            if problem:
                raise SystemExit("program_data.c: " + self.model.text(problem))
            made = bytes(self.model.M[BASE:self.model.heap])
            assert len(made) <= ROOM, "more data than the room there is for them"
            kept.write_bytes(pickle.dumps((made, [self.word(self.first + 24 * index) for index in range(len(self.data))],
                                           *self.kinds_and_tables(), self.all_views())))
            print(f"the data of {folder} made in {time.time() - started:.0f} s", flush=True)
        self.bytes, self.starts, self.kinds, tables, self.views = pickle.loads(kept.read_bytes())
        self.model = None
        self.tables = {name: pointer for name, pointer, _ in tables}
        self.numbers = {kind[0]: number for number, kind in enumerate(self.kinds)}
        # (every place a pointer can be: a stretch's bytes and the views' records)
        self.spans = [(start, start + len(data) + 1, stretch, 0, 1, 1)
                      for stretch, (start, (data, _, _)) in enumerate(zip(self.starts, self.data))]
        self.by_kind = defaultdict(list)
        for kind, stretch, first, end, records in self.views:
            size, there = self.kinds[kind][1:3]
            self.spans.append((records, records + (end - first) // size * there, stretch, first, size, there))
            self.by_kind[self.same(kind)].append((stretch, first, end, records))
        self.spans.sort()
        self.span_starts = [span[0] for span in self.spans]
        self.pools = self.find_pools(tables)

    # ---- the loader's run ----

    def word(self, place, size=4):
        return int.from_bytes(self.model.M[place:place + size], self.order)

    def put(self, place, value):
        self.model.M[place:place + 4] = value.to_bytes(4, self.order)

    def words(self, values):
        return self.model.new(b"".join((value & 0xFFFFFFFF).to_bytes(4, self.order) for value in values) or bytes(4))

    def game_assets_data(self, count):
        self.first = self.model.malloc(24 * len(self.data))
        for index, (held, links, ends) in enumerate(self.data):
            row = (self.model.new(bytes(SLACK) + held + self.after(index)) + SLACK, len(held),
                   self.words([value for link in links for value in link]), len(links), self.words(ends), len(ends))
            for number, value in enumerate(row):
                self.put(self.first + 24 * index + 4 * number, value)
        self.put(count, len(self.data))
        return self.first

    def after(self, stretch):
        """The bytes there are after a stretch's (assets.c's put_after_sets)"""
        last = self.names[LAST_SET][0]
        return self.data[last][0].ljust(AFTER_SET, b"\0") if stretch != last and len(self.data[stretch][0]) == SET else bytes(SLACK)

    def game_assets_piece(self, name, stretch, at):
        found = self.names.get(self.model.text(name))
        if found is None:
            return 0
        self.put(stretch, found[0])
        self.put(at, found[1])
        return 1

    def kinds_and_tables(self):
        """([a kind of record], [(a table's name, its pointer, its kind)])"""
        kinds, tables, place = [], [], self.model.address("game_records")
        for number in range(self.word(self.model.address("game_record_count"))):
            row = place + 16 * number
            parts, count = self.word(row + 8), self.word(row + 12, 2)
            kinds.append((self.model.text(self.word(row)), self.word(row + 4, 2), self.word(row + 6, 2), [
                (self.word(at, 2), self.model.M[at + 2], self.model.M[at + 3], self.word(at + 4, 2),
                 int.from_bytes(self.model.M[at + 6:at + 7], "big", signed=True), self.model.M[at + 7], self.model.M[at + 8])
                for at in range(parts, parts + 10 * count, 10)]))
        place = self.model.address("game_tables")
        for row in range(place, place + 12 * self.word(self.model.address("game_table_count")), 12):
            tables.append((self.model.text(self.word(row)), self.word(self.word(row + 4)), self.word(row + 8, 2)))
        return kinds, tables

    def all_views(self):
        """[(kind, stretch, its first record's place there, where its last one ends, the records)]"""
        def signed(place):
            return (self.word(place) ^ 0x80000000) - 0x80000000
        found, views = [], self.word(self.model.address("g_views__program_data"))
        for kind in range(self.word(self.model.address("game_record_count"))):
            first, count = self.word(views + 12 * kind), self.word(views + 12 * kind + 4)
            found += [(kind, self.word(at), signed(at + 4), signed(at + 8), self.word(at + 20)) for at in range(first, first + 24 * count, 24)]
        return found

    # ---- what is read as what ----

    def same(self, kind):
        """The first kind of the same bytes, where it has no parts (program_data.c's find_same)"""
        if self.kinds[kind][3]:
            return kind
        return next(number for number, other in enumerate(self.kinds) if not other[3] and other[1] == self.kinds[kind][1])

    def find_pools(self, tables):
        """{a kind's name: [(stretch, at, records)]}: the places the C is led to as records of the kind, by a table or from one, and how
        many there are from there to the end of the piece"""
        ends = [links for _, _, links in self.data]
        links = [{at: (stretch, to) for at, stretch, to in held if stretch != NUMBER} for _, held, _ in self.data]
        pools, seen = defaultdict(list), set()
        waiting = [(*self.names[name][:2], kind) for name, _, kind in tables]
        while waiting:
            stretch, at, number = one = waiting.pop()
            if one in seen or not 0 <= at < len(self.data[stretch][0]):
                continue
            seen.add(one)
            name, size, _, parts = self.kinds[number]
            held, end = self.data[stretch][0], ends[stretch][bisect.bisect_right(ends[stretch], at)]
            pools[name].append((stretch, at, max((end - at) // size, 1)))
            for start in range(at, max(end - size, at) + 1, size) if parts else ():
                for _, inside, bytes_, to, past, mask, value in parts:
                    if bytes_ == 0xFF:
                        waiting.append((stretch, start + past, to))
                    elif not bytes_ and start < len(held) and held[start] & mask == value and start + inside in links[stretch]:
                        leads = links[stretch][start + inside]
                        waiting.append((leads[0], leads[1] + past, to))
        return {name: sorted(places) for name, places in pools.items()}

    def pointer(self, name, stretch, at):
        """The C's pointer to a place of the data as a kind of record, None if nothing leads to it as one"""
        number = self.numbers[name]
        size, there = self.kinds[number][1:3]
        if size == 1:
            return self.starts[stretch] + at
        for of, first, end, records in self.by_kind[self.same(number)]:
            if of == stretch and first <= at < end and (at - first) % size == 0:
                return records + (at - first) // size * there
        return None

    def place(self, pointer):
        """(stretch, at) of a pointer the C has, None if it is none of the data's"""
        index = bisect.bisect_right(self.span_starts, pointer) - 1
        if index < 0 or pointer >= self.spans[index][1]:
            return None
        records, _, stretch, first, size, there = self.spans[index]
        return stretch, first + (pointer - records) // there * size + (pointer - records) % there

    def linked(self, pointer):
        """data_link: what the link at a pointer to bytes leads to"""
        stretch, at = self.place(pointer)
        found = next(((of, to) for where, of, to in self.data[stretch][1] if where == at), None)
        return self.starts[found[0]] + found[1] if found else 0
