"""This checkout's side of the comparison with the verified version (tools/both_versions.py), where the C's state is struct game: src/state_places.c
says where the original has each thing, and by it a state goes from the original's bytes to the C's members and back. The links become pointers:
of the state's, to the member that is there; of the program's data, by the bank the original has chosen when it reads them. A link that leads
to nothing the C has is kept as a number no memory has, and a function that reads through it stops. replay_cases.py runs it"""
import bisect, operator, re, struct, sys
from pathlib import Path
import both_versions as T

NO_RECORD = 0xE0000000            # (a link the state has that leads to no record: these and its 16 bits)
WIDTH = dict(BYTE=1, WORD=2, LINK=2, DATA_LINK=2, TEXT_CELL=2, FLOOR_CELL=2, FLOOR_ROW=2, FLOOR_BYTE=1, DATA_LINK_LOW=0, DIGITS=1, DIGITS_WORD=2)
SIZE = dict(BYTE=1, WORD=2, LINK=4, DATA_LINK=4, DATA_LINK_LOW=4, DIGITS_WORD=2)


def in_digits(number):
    """A number as the original keeps it, in decimal digits of four bits (projection.c's)"""
    return number // 1000 % 10 << 12 | number // 100 % 10 << 8 | number // 10 % 10 << 4 | number % 10


def from_digits(digits):
    return (digits >> 12) * 1000 + (digits >> 8 & 15) * 100 + (digits >> 4 & 15) * 10 + (digits & 15)


# the data each link of the state leads to: a kind of record and its bank (None: that of the object's type)
LEADS = {0x4873: ("spawn", 0x1B), 0x48A4: ("camera_entry", 0x13), 0x590D: ("u8", 0x2F), ("palette_job", 2): ("palette_effect_step", 0x2E),
         ("palette_job", 3): ("palette_effect_step", 0x2E), ("object", 0x2A): ("u8", None), ("object", 0x2C): ("path_step", 0x1A),
         ("object", 0x2E): ("u8", 0x1F), ("object", 0x32): ("u8", 0x1E), ("object", 0x38): ("child_object", 0x15), ("object", 0x3E): ("u8", 0x16),
         ("object", 0x43): ("u8", 0x10), ("object", 0x48): ("hit_box", None), ("demo_playback", 0): ("demo_input", 0x2C)}
# (what the link at 2A leads to in the objects of list 1, and in the stage's event, that are none of the enemies': by the type)
LEADS_2A = {(True, 0x29): "bystander_animation_set", (True, 0x7D): "door_release", (False, 0x01): "timed_spawn"}

EXTRA = '''#include <stdint.h>
uint8_t game_eeprom[128]; const uint8_t *game_assets_factory_settings(void){return game_eeprom;}
#include "game/game.h"
#include "game/support.h"
#include "game/program_data.h"
void port_frame(void); uint16_t data_number(const void *data);
void start(void){game_frame_done=port_frame;game_data_number=data_number;}
'''


class StateBranch(T.Branch):
    """A C whose state is struct game, on the runtime beside it"""

    def __init__(self, folder, data, held, name="state"):
        S = Path(folder); RT = S.parent
        work = self.work = T.KEEP / f"{name}_c"
        self.asked, self.numbers, self.rom = [], {}, data["program"]
        sys.path.insert(1, str(RT / "tools"))
        import loaded_assets
        self.loaded_assets = loaded_assets
        self.data, self.names = loaded_assets.loaded(RT / "assets" if (RT / "assets/data").exists() else None)
        where = {n: int(p, 16) for n, p in map(str.split, (RT / "build/data_places.txt").read_text().splitlines())}
        self.base = {s: where[n] - at for n, (s, at, _) in self.names.items()}
        self.by_place = sorted((b, s) for s, b in self.base.items())
        quiet = ("native_sound_ask", "native_sound_request", "native_sound_fade_out", "native_sound_stop_samples", "native_sound_reset", "native_sound_render",
                 "native_sound_load", "native_sound_playing", "native_sound_song", "native_sound_state_hash", "game_assets_load")
        host = {n: (lambda *a: 0) for n in quiet}
        host.update(native_sound_rate=lambda: 48000, port_frame=self.frame, game_assets_data=self.stretches, game_assets_piece=self.piece, data_number=self.number)
        extra = T.write(work / "extra.c", EXTRA)
        names = [n for n in ("memory", "projection", "cabinet", "game_program", "konami_ops", "native_calls", "game", "program_data", "game_sound",
                 "screen", "pictures", "state") if (RT / f"runtime/src/{n}.c").exists()]
        sources = [T.renamed(RT / f"runtime/src/{n}.c", work, "nrt_") for n in names] + [extra]
        sources.append(T.together([p for p in sorted(S.rglob("*.c")) if p.parent.name not in ("sound", "board")], work / "all.c"))
        self.start(T.program_of(name, sources, list((RT / "runtime").rglob("*.h")) + list(S.rglob("*.h")), host,
                   include=[RT / "runtime/include", RT / "runtime/src", S], unaligned=True, checked=True), 1 << 26)
        m = self.m
        self.follow_links()
        self.space["f_game_sound_command"] = lambda command, argument, now: (self.asked.append((command & 255, argument & 255)), 0)[1]
        self.put("game_eeprom", data["eeprom"])
        self.s = m.address("game_screen")
        caches = re.compile(r"g_(records|record_\w+|stretches|stretch_\w+|tables_loaded|picture|samples|views|same)$")
        self.changing = self.spans(0x40000, lambda n: caches.match(n.split("__")[0]))
        self.memory = self.call("memory_byte", 0)
        self.on_frame = None
        self.screen_fields()
        self.layout(S)
        self.starts = None

    def follow_links(self):
        """A read or a write through a link to nothing, or through one the state has that leads to no record, stops, and says at what line"""
        M, end = self.M, len(self.M)
        lines, self.stopped_at = self.m.source.split("\n"), None

        def stop(place, what):
            at = sys._getframe(2)
            line = re.search(r"#=(\d+)$", lines[at.f_lineno - 1]) if at.f_code.co_filename == "c_model" else None
            self.stopped_at = at.f_code.co_name.removeprefix("f_").removesuffix("__all"), int(line[1]) if line else 0
            raise T.c_model.CError(f"{'no link' if place < 0x1000 else 'no record at %04X' % (place & 0xFFFF)}: {what}")

        def load(place, size, signed):
            if 0x1000 <= place < end:
                return int.from_bytes(M[place:place + size], "little", signed=signed)
            stop(place, "read")

        def store(place, value, size):
            if not 0x1000 <= place < end:
                stop(place, "written")
            M[place:place + size] = (value & (1 << 8 * size) - 1).to_bytes(size, "little")
        self.space.update(ck_load=load, ck_store=store, ck_fits=lambda value, size: value, ck_shift=lambda shift, size: shift, ck_index=lambda index, count: index)

    def screen_fields(self):
        m = self.m
        F = lambda n: m.field("screen", n)[:2]
        self.layers = [{n: F(f"layer[{i}].{n}") for n in ("tile", "scroll_x", "scroll_y", "depth", "colours")} for i in range(3)]
        self.screen = {n: F(n) for n in ("line_scroll", "scroll_by_lines", "tile_page", "flipped", "sprites_flipped", "sprites_x",
                       "sprites_y", "background_colours", "sprite_colours", "colour", "sprite", "sprites")}
        self.sprite = {n: m.field("screen", f"sprite[0].{n}")[0] - self.screen["sprite"][0] for n in ("order", "picture", "y", "x",
                       "zoom_y", "zoom_x", "columns", "rows", "flip_x", "flip_y", "mirror_x", "mirror_y", "depth", "colours", "shadow")}
        self.sprite_size, self.screen_size = m.field("screen", "sprite[0]")[1], m.type("screen").size

    # ---- the program's data, as the runtime's loader asks for them ----

    def stretches(self, count):
        M = self.M
        if not hasattr(self, "first"):
            slack, last = self.loaded_assets.SLACK, self.names[self.loaded_assets.LAST_SET][0]
            self.first = self.m.malloc(24 * len(self.data)); rows = b""
            for i, (held, links, ends) in enumerate(self.data):
                after = self.data[last][0].ljust(self.loaded_assets.AFTER_SET, b"\0") if i != last and len(held) == self.loaded_assets.SET else bytes(slack)
                at = self.m.new(bytes(slack) + held + after) + slack
                rows += struct.pack("<6I", at, len(held), self.m.new(b"".join(struct.pack("<iII", *x) for x in links) or bytes(4)), len(links),
                                    self.m.new(struct.pack(f"<{len(ends)}I", *ends) or bytes(4)), len(ends))
            M[self.first:self.first + len(rows)] = rows
        M[count:count + 4] = len(self.data).to_bytes(4, "little")
        return self.first

    def piece(self, name, stretch, at):
        found = self.names.get(self.m.text(name))
        if found is None:
            return 0
        self.M[stretch:stretch + 4], self.M[at:at + 4] = (n.to_bytes(4, "little") for n in found[:2])
        return 1

    def place_in_program(self, pointer):
        w = self.w16 = getattr(self, "w16", 0) or self.m.malloc(16)
        if not self.call("game_data_find", pointer, w, w + 4):
            return None
        stretch, at = struct.unpack_from("<II", self.M, w)
        return self.base[stretch] + at

    def number(self, pointer):
        if pointer >= NO_RECORD:
            return pointer & 0xFFFF
        if pointer not in self.numbers:
            place = self.place_in_program(pointer) if pointer else None
            self.numbers[pointer] = 0 if place is None else place & 0xFFFF if place >= 0x78000 else 0x6000 | place & 0x1FFF
        return self.numbers[pointer]

    def data_at(self, kind, place):
        """The C's pointer to a place of the program as a kind of record, 0 if the C has none there"""
        i = bisect.bisect_right(self.by_place, (place, 1 << 30)) - 1
        base, stretch = self.by_place[i]
        if i < 0 or place > base + len(self.data[stretch][0]):
            return 0
        return self.call("data_as", stretch, place - base, self.kinds[kind])

    # ---- the state ----

    def layout(self, S):
        """Where each thing of the state is, and where the original has it"""
        m, text = self.m, (S / "state_places.c").read_text(encoding="utf-8")
        self.game = m.address("game"); self.game_size = m.type("game").size
        tables = {n: re.findall(r"\{ offsetof\(struct \w+, ([\w.\[\]]+)\), 0x(\w+), STATE_(\w+), (\d+)(?:, offsetof\(struct \w+, ([\w.\[\]]+)\))? \}", t)
                  for n, t in re.findall(r"^static const struct state_place (\w+)\[\] =\n\{(.*?)^\};", text, re.M | re.S)}
        rows = re.findall(r"^\t\{ (?:0|offsetof\(struct game, (\w+)\)), sizeof\(struct (\w+)\), (\d+), (\w+), (\w+), (\w+),", text, re.M)
        count = lambda t: sum(1 for _ in re.finditer(r"\{ offsetof", t))
        assert sum(map(len, tables.values())) == sum(count(t) for _, t in re.findall(r"^static const struct state_place (\w+)\[\] =\n\{(.*?)^\};", text, re.M | re.S))
        self.things, self.arrays = [], []          # (where it is, its bytes, what, its place, where its row is, whose, its name)
        for array, struct_, many, first, size, table in rows:
            many, first, size = int(many), int(first, 16) if first.startswith("0x") else int(first), int(size, 0)
            start, step = (m.field("game", array)[0], m.type(struct_).size) if array else (0, 0)
            if array:
                self.arrays.append((start, step, many, first, size, struct_))
            known = [(path, int(place, 16), what, int(n), m.field(struct_, path)[0], row and m.field(struct_, row)[0]) for path, place, what, n, row in tables[table]]
            for number in range(many):
                for path, place, what, n, offset, row in known:
                    each = SIZE.get(what, 1)
                    for e in range(n):
                        self.things.append((start + number * step + offset + e * each, each, what, first + number * size + place + e * WIDTH[what],
                                            start + number * step + row if row != "" else None, (struct_, place) if array else place, number, f"{struct_}.{path}" + (f"[{e}]" if n > 1 else "")))
        n = self.game_size; sources = [0x6000] * n; self.at_byte = {}
        for i, (at, each, what, place, *_) in enumerate(self.things):
            if what == "BYTE":
                assert sources[at] in (0x6000, place), "two places for one byte"
                sources[at] = place
            elif what == "WORD":
                sources[at], sources[at + 1] = place + 1, place
            for b in range(each):
                self.at_byte.setdefault(at + b, []).append(i)
        self.taker = operator.itemgetter(*sources)
        self.links = [t for t in self.things if t[2] == "LINK"]
        self.data_links = [t for t in self.things if t[2] == "DATA_LINK"]
        self.digits = [t for t in self.things if t[2] in ("DIGITS", "DIGITS_WORD")]
        self.cells = [t for t in self.things if t[2] in ("TEXT_CELL", "FLOOR_CELL", "FLOOR_ROW", "FLOOR_BYTE")]
        self.cells.sort(key=lambda t: ("FLOOR_ROW", "FLOOR_BYTE", "TEXT_CELL", "FLOOR_CELL").index(t[2]))
        self.taken = {t[0]: t[4] for t in self.cells if t[2] == "FLOOR_ROW" and t[4] is not None}     # {where a row is: where it is said whether there is one}
        self.has = {p + b for t in self.things for p in [t[3]] for b in range(max(WIDTH[t[2]], 1))} | set(range(0x1800))
        self.link_to = {}
        for start, step, many, first, size, _ in self.arrays:
            for k in range(many):
                self.link_to[first + k * size] = self.game + start + k * step
        for t in self.things:
            if t[2] == "BYTE" and type(t[5]) is int:
                self.link_to.setdefault(t[3], self.game + t[0])
        self.place_of_link = {p: a for a, p in self.link_to.items()}
        held, weapon, size = m.field("object", "player.held")[0], m.field("object", "player.weapon")[0], m.type("object").size
        objects = next(start for start, _, _, first, _, _ in self.arrays if first == 0x4A40)
        self.hands = [(objects + n * size + held, objects + n * size + weapon) for n in (0, 2, 4, 6)]
        self.link_at = {t[0]: i for i, t in enumerate(self.things) if t[2] == "LINK"}
        self.kinds, self.found = {}, {}
        for k in range(int.from_bytes(self.M[(a := m.address("game_record_count")):a + 4], "little")):
            a = m.address("game_records") + k * m.type("game_record").size
            self.kinds[m.text(int.from_bytes(self.M[a:a + 4], "little"))] = k

    def object_banks(self, n, type_):
        """The banks the data of an object may be in, by its type: that of the list its slot is of first"""
        tables = {0: "enemy_banks", 1: "object_list_1_banks", 2: "child_object_banks", 3: "stage_event_banks"}
        if not hasattr(self, "bank_tables"):
            symbols = (T.ROOT / "build/verified/symbols.txt").read_text(encoding="utf-8")
            self.bank_tables = [int(re.search(rf"^(\w+)  table  {t}\[", symbols, re.M)[1], 16) for t in tables.values()]
        own = 2 if 8 <= n < 14 else 0 if n < 22 else 1 if n < 32 else 3
        return [b for t in [self.bank_tables[own]] + self.bank_tables if (b := self.rom[t + (type_ ^ 0x80) - 0x80]) < 0x3C]

    def data_link(self, thing, word, image):
        """The pointer a link to the program's data is, by its 16 bits; 0 where they lead to no record of its kind"""
        kind, bank = LEADS[thing[5]]
        type_ = image[0x4A41 + 0x60 * thing[6]] if bank is None else 0
        if thing[5] == ("object", 0x2A):
            kind = LEADS_2A.get((22 <= thing[6] < 32, type_ & 0x7F) if thing[6] >= 22 else None, kind)
        key = kind, bank, word, type_, thing[6] if bank is None else 0
        if key not in self.found:
            pointer = 0
            for b in [None] if word >= 0x8000 else [bank] if bank is not None else self.object_banks(thing[6], type_) + list(range(0x10, 0x3C)):
                pointer = self.data_at(kind, 0x70000 + word if b is None else b * 0x2000 + word - 0x6000) if word >= 0x6000 else 0
                if pointer and self.number(pointer) == word:
                    break
                pointer = 0
            self.found[key] = pointer
        return self.found[key]

    def put_state(self, image):
        """The state as the original's bytes say it is"""
        made = bytearray(self.taker(image + b"\0"))
        for at, _, _, place, *_ in self.links:
            word = image[place] << 8 | image[place + 1]
            made[at:at + 4] = self.link_to.get(word, word and NO_RECORD | word).to_bytes(4, "little")
        for t in self.data_links:
            at, place = t[0], t[3]; word = image[place] << 8 | image[place + 1]
            made[at:at + 4] = ((self.data_link(t, word, image) if word >= 0x6000 else 0) or word and NO_RECORD | word).to_bytes(4, "little")
        for at, each, _, place, *_ in self.digits:
            made[at:at + each] = (from_digits(int.from_bytes(image[place:place + each], "big")) & (1 << 8 * each) - 1).to_bytes(each, "little")
        for at, _, what, place, row, *_ in self.cells:
            word = image[place] << 8 | image[place + 1]
            if what == "FLOOR_BYTE":
                made[at] = image[place] - made[row] * 64 & 0xFF if made[self.taken.get(row, row)] else 0
            else:
                cell = word - (0x2000 if what == "TEXT_CELL" else 0x4000); none = not 0 <= cell < 0x800
                if what == "FLOOR_ROW":
                    made[at] = 0 if none or cell % 64 else cell // 64
                    if row is not None:                     # (whether there is one, where the record says it apart)
                        made[row] = not none and cell % 64 == 0
                else:
                    made[at] = 0 if none else cell % 64
                    if what == "TEXT_CELL":
                        made[row] = 0 if none else cell // 64
                    elif none:
                        made[row] = 0
        for at, armed in self.hands:       # (two bytes of the original's, and two things here: the object a player holds, or its weapon's number)
            word = image[(place := self.things[self.link_at[at]][3])] << 8 | image[place + 1]
            if word < 0x100:
                made[at:at + 4] = bytes(4)
            elif word in self.link_to:
                made[armed] = 0
        self.M[self.game:self.game + self.game_size] = made
        self.start_image, self.start_state, self.last = bytes(image), bytes(made), None

    def cell_number(self, what, column, row):
        if not column and not row and what != "FLOOR_ROW":
            return 0
        if what == "FLOOR_ROW":
            return 0x4000 + column % 32 * 64 if (column if row is None else row) else 0
        cell = (row * 64 + column) % 0x800
        return 0x2000 + cell if what == "TEXT_CELL" else 0x4000 + cell if what == "FLOOR_CELL" else row * 64 + column & 0xFF

    def projected(self):
        """The original's bytes of the state: those of the start, with every thing that is another now written over them"""
        now = bytes(self.M[self.game:self.game + self.game_size])
        if self.last and self.last[0] == now:
            return self.last[1]
        before, image, changed = self.start_state, bytearray(self.start_image), {}
        if now != before:
            for a in range(0, self.game_size, 64):
                if now[a:a + 64] != before[a:a + 64]:
                    for b in range(a, min(a + 64, self.game_size)):
                        if now[b] != before[b]:
                            for i in self.at_byte.get(b, ()):
                                changed[i] = 1
            for at, _, what, place, row, *rest in self.cells:       # (a cell changes with its row)
                if row is not None and now[row] != before[row]:
                    changed[self.index_of(at)] = 1
            written = []
            for i in changed:
                at, each, what, place, row, *_ = self.things[i]
                if what == "DATA_LINK_LOW":
                    v = int.from_bytes(now[at:at + 4], "little"); w = 1; order = 0
                    if v:
                        written.append((True, 0, place, 1, self.number(v) & 0xFF))
                    continue
                elif what in ("BYTE", "WORD"):
                    v, w, order = int.from_bytes(now[at:at + each], "little"), each, each
                elif what in ("DIGITS", "DIGITS_WORD"):
                    v, w, order = in_digits(int.from_bytes(now[at:at + each], "little")) & (1 << 8 * each) - 1, each, each
                elif what == "LINK":
                    v = int.from_bytes(now[at:at + 4], "little"); w, order = 2, 5
                    v = self.place_of(v) if v else 0
                elif what == "DATA_LINK":
                    v = int.from_bytes(now[at:at + 4], "little"); w, order = 2, 4
                    v = self.number(v) if v else 0
                else:
                    r = now[row] if row is not None else None
                    v, w, order = self.cell_number(what, now[at], r), WIDTH[what], 3
                    if v == self.cell_number(what, before[at], before[row] if row is not None else None):
                        continue
                written.append((v != 0, order, place, w, v))
            for _, _, place, w, v in sorted(written):
                image[place:place + w] = v.to_bytes(w, "big")
        self.last = now, bytes(image)
        return self.last[1]

    def said_by(self, place):
        """The values the C has now for a byte of the original's: a place several kinds of record use for things of their own is one byte there,
        and here a member of each, of which the record's kind says which one counts: a write to one leaves the others as they were"""
        if not hasattr(self, "of_place"):
            self.of_place = {}
            for i, t in enumerate(self.things):
                for b in range(max(WIDTH[t[2]], 1)):
                    self.of_place.setdefault(t[3] + b, []).append((i, b))
        M, base, out = self.M, self.game, set()
        for i, b in self.of_place.get(place, ()):
            at, each, what, _, row, *_ = self.things[i]
            v = int.from_bytes(M[base + at:base + at + each], "little")
            if what == "LINK":
                v = self.place_of(v) if v else 0
            elif what in ("DATA_LINK", "DATA_LINK_LOW"):
                v = self.number(v) if v else 0
            elif what in ("DIGITS", "DIGITS_WORD"):
                v = in_digits(v)
            elif what not in ("BYTE", "WORD"):
                v = self.cell_number(what, M[base + at], M[base + row] if row is not None else None)
            out.add(v >> 8 * (max(WIDTH[what], 1) - 1 - b) & 0xFF)
        return out

    def index_of(self, at):
        return next(i for i in self.at_byte[at])

    def place_of(self, pointer):
        if pointer >= NO_RECORD:
            return pointer & 0xFFFF
        found = self.place_of_link.get(pointer)
        if found is None:
            at = pointer - self.game
            for start, step, many, first, size, struct_ in self.arrays:
                if start <= at < start + step * many:
                    n, inside = divmod(at - start, step)
                    found = first + n * size + next((self.things[i][3] - first - n * size for i in self.at_byte.get(at, ())), 0)
            if found is None:
                found = next((self.things[i][3] for i in self.at_byte.get(at, ())), 0xDEAD)
            self.place_of_link[pointer] = found
        return found

    # ---- what the comparison asks of a side ----

    def keep(self):
        return super().keep(), getattr(self, "start_image", None), getattr(self, "start_state", None)

    def back(self, kept):
        super().back(kept[0]); self.start_image, self.start_state = kept[1:]; self.last = None

    def image_now(self):
        image = self.projected()
        return bytes(self.M[self.memory:self.memory + 0x1800]) + image[0x1800:]

    def work_ram(self):
        return self.projected()[0x4000:][::-1]

    def byte(self, address):
        return self.projected()[address] if address >= 0x1800 else self.M[self.memory + address]

    def poke(self, address, value):
        image = bytearray(self.image_now()); image[address] = value
        self.put_state(bytes(image))

    def pointer(self, address, size):
        return self.link_to[address]

    def video(self):
        e, c = self.m.address("game_settings"), self.m.address("g_coins__nrt_cabinet")
        return [self.image_now()[:0x4000], bytes(self.M[self.s:self.s + self.screen_size]), bytes(self.M[e:e + 0x80]), bytes(self.M[c:c + 8])]

    def memory_now(self):
        return self.image_now()

    def take(self, v):
        if self.clean:
            self.back(self.clean)
        p = v.parts()
        mem = bytearray(0x6000)
        mem[:0x1800], mem[0x1840:0x1900], mem[0x3840:0x3880] = p["colours"], p["spare"], p["names"]
        mem[0x3C00:0x3E00], mem[0x2000:0x3000], mem[0x3000:0x3180] = p["jobs"], p["sprite_ram"], p["rows"]
        mem[0x4000:] = v.work_ram()[::-1]
        self.M[self.memory:self.memory + 0x1800] = mem[:0x1800]
        self.put_state(bytes(mem))
        self.take_screen(v, p)
