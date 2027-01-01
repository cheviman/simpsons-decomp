# Name:        check_state_hash.py
# Description: the hash of a frame's state, the reference's way and the game's way, run in Python over states of plays
# Version:     0.1.0
# Created:     31-12-2026
# Modified:    31-12-2026
# Author:      Sebastian Toyos
"""python tools/check_state_hash.py [--src DIR] [--verified DIR] [NAME:FRAMES:EVERY ...]

A comparison of the game with the original is one hash a frame (game/state.h): kref makes it of the emulated board
(runtime/src/machine.c: simpsons_state), the game of its struct game put back at the original's places
(runtime/src/game.c: game_state_now, projection.c, state_places.c), and both with runtime/src/state.c. This runs that C,
both ways, in tools/c_model.py, so it needs no compiler:

  - the states are of plays of the verified version (DIR of --verified, build/verified by default: main's C on the
    board, with its runtime; tools/play_verified.py plays it), one every EVERY frames of the script NAME;
  - each state is put in the reference's board, and the reference's hash taken. The same bytes are given to the game
    (state_take puts them in struct game, the colours in its memory) and the game's hash taken of what it holds. The two
    have to be the same: a byte that struct game has no place for, or one that only a side leaves out, makes them differ;
  - then, on one state, one thing of each kind of place is changed, on each side: the hash has to change. And a byte of
    each stretch that is left out is changed: the hash has to stay.

--src is the game's C (src by default): the one with struct game, state_places.c and ram.h.

What it does not see: whether the game, running, puts the right values there (that is the run); the screen, which the
two sides make by different code (board_video.c, the game's screen calls) and is given here to both as the same bytes;
the numbers of the links to the program's data, which the run takes from build/data_places.txt and are made up here; a
field of struct game that is missing or out of place where every state has a 0 (the run's last lines count the bytes that
had something else in some state); and a compiler's own mistakes."""
import re
import sys
import threading
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path[:0] = [str(ROOT / "tools"), str(ROOT / "tools" / "core")]
import both_versions as verified_tools    # noqa: E402  (the verified version in c_model)
import c_model    # noqa: E402
import play_verified    # noqa: E402  (the controls' scripts, over the verified version)

PLAYS = ["attract:1800:150", "four_players:1800:150", "stage1:2400:200", "bonus1:3400:200"]    # (bonus1: from 2500)
KINDS = ("STATE_BYTE", "STATE_WORD", "STATE_LINK", "STATE_DATA_LINK", "STATE_TEXT_CELL", "STATE_FLOOR_CELL",
         "STATE_FLOOR_ROW", "STATE_FLOOR_BYTE", "STATE_DATA_LINK_LOW", "STATE_DIGITS", "STATE_DIGITS_WORD")    # (game/projection.h's enum, in its order)
FAKE_LINKS = 0x40000000    # a link to the program's data, made of the number the original has
# what table.c and the functions taken from game.c name and the hash never runs
NOT_HERE = ("boot", "game_stop", "run_frame", "screen_choose_colours", "sprites_taken")


def function_of(path, name):
    """The text of a function of a file of the runtime, as it is there"""
    text = (ROOT / path).read_text(encoding="utf-8")
    found = re.search(rf"^[^\n;{{}}]*\b{name}\([^\n;]*\)\n\{{.*?^\}}\n", text, re.M | re.S)
    if found is None:
        raise SystemExit(f"{path}: no function {name}")
    return found[0]


def reference_source():
    machine = "runtime/src/machine.c"
    return "\n".join([
        '#include "game/state.h"', '#include "simpsons/machine.h"', "#include <string.h>",
        "simpsons_machine simpsons_board;",
        "static struct screen reference_screen;",
        "struct screen game_screen;",    # (screen.h's inline functions name it)
        "static struct game_state reference_state;",
        "const struct screen *simpsons_video_screen(void) { return &reference_screen; }",
        function_of(machine, "tile_ram_byte"), function_of(machine, "simpsons_state"),
        function_of(machine, "simpsons_state_hash"),
        "struct game_state *check_state(void) { simpsons_state(&reference_state); return &reference_state; }",
        "struct screen *check_screen(void) { return &reference_screen; }",
        "void check_put_tile(uint32_t place, uint8_t value) { *tile_ram_byte(place) = value; }",
        "void check_put_work(uint32_t place, uint8_t value) { *simpsons_work_ram_byte((uint16_t)place) = value; }",
        "uint8_t check_get_work(uint32_t place) { return *simpsons_work_ram_byte((uint16_t)place); }", ""])


def game_source():
    game = "runtime/src/game.c"
    return "\n".join([
        '#include "game.h"', '#include "game/projection.h"', '#include "game/state.h"', '#include "game/memory.h"',
        '#include "game/program_data.h"', "#include <string.h>",
        "uint8_t game_settings[STATE_SETTINGS];",
        "struct screen game_screen;",
        "uint16_t (*game_data_number)(const void *data);",
        "static uint8_t original[STATE_MEMORY_SIZE];",
        "static struct game_state now;",
        function_of(game, "take_colours"), function_of(game, "game_state_now"),
        f"static uint16_t made_number(const void *data) {{ return (uint16_t)((uintptr_t)data - {FAKE_LINKS:#x}u); }}",
        "uint8_t *check_original(void) { return original; }",
        "struct game_state *check_state(void) { game_state_now(&now); return &now; }",
        "uint64_t check_hash(void) { game_state_now(&now); return game_state_hash(&now); }",
        # the original's bytes into struct game; a link to the data is made first, so that state_take keeps it
        """void check_take(void)
{
	game_data_number = made_number;
	memcpy(game_memory, original, MEMORY_SIZE);
	memset(state_game, 0, state_game_size);
	for (size_t index = 0; index < state_records_count; index++)
	{
		const struct state_records *records = &state_records[index];

		for (uint32_t record = 0; record < records->count; record++)
			for (uint32_t number = 0; number < records->place_count; number++)
			{
				const struct state_place *place = &records->places[number];

				if (place->kind != STATE_DATA_LINK)
					continue;
				for (uint32_t element = 0; element < place->count; element++)
				{
					const uint32_t at = records->first + record * records->bytes + place->place + element * 2u;
					const uint16_t word = (uint16_t)(original[at] << 8 | original[at + 1u]);
					const void *link = word ? (const void *)(uintptr_t)(""" + f"{FAKE_LINKS:#x}u" + """ + word) : NULL;

					memcpy((uint8_t *)state_game + records->offset + record * records->size + place->offset
						+ element * sizeof(link), &link, sizeof(link));
				}
			}
	}
	state_take(original, sizeof(original));
}""", ""])


class Sides:
    def __init__(self, source):
        work = ROOT / "build" / "state_hash"
        work.mkdir(parents=True, exist_ok=True)
        include = [ROOT / "runtime/include", ROOT / "runtime/src", source]
        self.reference = self.module(work / "reference.c", reference_source(),
                                     [ROOT / "runtime/src/state.c", ROOT / "runtime/src/memory.c"], include)    # (memory.h)
        self.game = self.module(work / "game.c", game_source(),
                                [source / "state_places.c", source / "table.c", ROOT / "runtime/src/projection.c", ROOT / "runtime/src/memory.c",
                                 ROOT / "runtime/src/state.c"], include)
        self.size = self.reference.type("game_state").size
        assert self.size == self.game.type("game_state").size
        self.records = self.read_records()

    @staticmethod
    def module(path, text, more, include):
        path.write_text(text, encoding="utf-8", newline="\n")
        program = c_model.Program(include=include, unaligned=True,
                                  host={name: (lambda *a: 0) for name in NOT_HERE})
        for one in [path, *more]:
            program.add(one)
        return program.link(1 << 24)

    def field(self, side, type_name, name):
        return side.field(type_name, name)

    def read_records(self):
        """The tables of state_places.c, as the C has them: [(first, bytes, count, offset, size, [places])]"""
        game, out = self.game, []
        records = {name: game.field("state_records", name) for name in
                   ("offset", "size", "count", "first", "bytes", "places", "place_count")}
        places = {name: game.field("state_place", name) for name in ("offset", "place", "kind", "count", "row")}
        step = game.type("state_records").size
        size = game.type("state_place").size
        base = game.address("state_records")
        many = int.from_bytes(game.M[game.address("state_records_count"):game.address("state_records_count") + 4], "little")
        for index in range(many):
            one = {name: game.get(base + index * step, field) for name, field in records.items()}
            one["list"] = [{name: game.get(one["places"] + at * size, field) for name, field in places.items()}
                           for at in range(one["place_count"])]
            out.append(one)
        return out

    # ---- a state ----

    def put_reference(self, state):
        """state: the original's memories as the verified version has them"""
        m = self.reference
        board = m.address("simpsons_board")
        put_tile, put_work = m.space["f_check_put_tile"], m.space["f_check_put_work"]
        for place, value in enumerate(state["tile_ram"]):
            put_tile(place, value)
        for place, value in enumerate(state["work_ram"][::-1], 0x4000):    # (the verified's is the other way round)
            put_work(place, value)
        for name in ("sprite_ram", "extra_ram", "eeprom.data"):
            offset = m.field("simpsons_machine", name)[0]
            m.M[board + offset:board + offset + len(state[name])] = state[name]
        # a screen with something in every kind of field the hash reads
        screen = m.call("check_screen")
        for path, value in (("layer[0].tile[5]", 7), ("layer[2].tile[900]", 9), ("layer[1].scroll_y", 3),
                            ("layer[2].scroll_x", 100), ("line_scroll[40]", 30), ("sprites", 2),
                            ("sprite[1].picture", 1234), ("colour[77]", 4660), ("sprites_x", 5)):
            m.set(screen, m.field("screen", path), value)

    def reference_now(self):
        """(the reference's struct game_state, its hash)"""
        m = self.reference
        at = m.call("check_state")
        return bytes(m.M[at:at + self.size]), m.call("simpsons_state_hash")

    def put_game(self, reference_bytes):
        """The game takes the state from the reference's bytes (memory, settings, screen)"""
        g = self.game
        at = {name: g.field("game_state", name)[0] for name in ("memory", "settings", "screen")}
        original = g.call("check_original")
        g.M[original:original + 0x6000] = reference_bytes[at["memory"]:at["memory"] + 0x6000]
        settings = g.address("game_settings")
        g.M[settings:settings + 0x80] = reference_bytes[at["settings"]:at["settings"] + 0x80]
        screen = g.address("game_screen")
        length = g.type("screen").size
        g.M[screen:screen + length] = reference_bytes[at["screen"]:at["screen"] + length]
        g.call("check_take")

    def game_hash(self):
        return self.game.call("check_hash")

    def game_memory_bytes(self):
        at = self.game.call("check_state") + self.game.field("game_state", "memory")[0]
        return bytes(self.game.M[at:at + 0x6000])


def states_of(plays, folder):
    """The original's memories at the end of one frame every so many of each play"""
    everything = bytearray(b"\1" * 0x80000)    # (the verified version may read any byte of the program here)
    out = []
    for play in plays:
        name, frames, every = play.split(":")
        frames, every = int(frames), int(every)
        began = time.time()
        v = verified_tools.Verified(folder, verified_tools.rom_data(), everything)
        v.call("start")
        v.call("game_reset", 0, 0)
        script = play_verified.Script(ROOT / "tests" / "controls" / f"{name}.txt")

        def frame():
            number = v.value("frame")
            script.apply(number, v.poke)
            v.controls(script.coins, script.test, script.players)
            if number and number % every == 0:
                v.settle()
                state = {one: v.at(one) for one in ("tile_ram", "work_ram", "sprite_ram", "extra_ram", "eeprom.data")}
                out.append((name, number, state))
            if number >= frames:
                raise verified_tools.FrameEnds

        v.on_frame = frame
        play_verified.run(v, "program_run")
        print(f"{name}: {v.value('frame')} frames of the verified version, {time.time() - began:.0f} s", flush=True)
        if v.said:
            print("  it says:", v.said[:3])
    return out


def left_out_of_header():
    """STATE_STACK, STATE_LEFT_OUT and STATE_UNREAD of game/state.h: the places the hash does not look at"""
    text = (ROOT / "runtime/include/game/state.h").read_text(encoding="utf-8").replace("\\\n", " ")
    out = set(range(0x5D80, 0x5E00))
    for name in ("STATE_LEFT_OUT", "STATE_UNREAD"):
        line = re.search(rf"^#define {name}\s+(.*)$", text, re.M)[1]
        for first, end in re.findall(r"\{ (0x\w+)u, (0x\w+)u \}", line):
            out |= set(range(int(first, 16), int(end, 16)))
    used = set()
    for first, end in ((0, 0x1800), (0x1840, 0x1900), (0x2000, 0x3180), (0x3840, 0x3870), (0x3C00, 0x3E00), (0x4000, 0x6000)):
        used |= set(range(first, end))
    return out, used


def homes(records):
    """{place: [(kind, record's index, record, place entry, element) of every field there]} by state_places.c"""
    out = {}
    for index, one in enumerate(records):
        for record in range(one["count"]):
            for place in one["list"]:
                kind = KINDS[place["kind"]]
                width = 1 if kind in ("STATE_BYTE", "STATE_FLOOR_BYTE", "STATE_DATA_LINK_LOW", "STATE_DIGITS") else 2
                for element in range(place["count"]):
                    at = one["first"] + record * one["bytes"] + place["place"] + element * width
                    for byte in range(width):
                        out.setdefault(at + byte, []).append((kind, index, record, place, element))
    return out


def changes(sides, state, reference_bytes):
    """One thing of each kind of place changed on each side, which the hash has to see, and a byte of each stretch left
    out, which it has to not see. Returns (seen, not seen) as texts"""
    g, records = sides.game, sides.records
    where = homes(records)
    left, _ = left_out_of_header()
    offset = sides.reference.field("game_state", "memory")[0]
    memory = reference_bytes[offset:offset + 0x6000]
    good, wrong = [], []

    def say(ok, text):
        (good if ok else wrong).append(text)

    def reference_put(place, value):
        if place >= 0x4000:
            sides.reference.call("check_put_work", place, value)
        elif place >= 0x2000 and place < 0x3000:
            at = sides.reference.address("simpsons_board") + sides.reference.field("simpsons_machine", "sprite_ram")[0]
            sides.reference.M[at + place - 0x2000] = value
        elif 0x3000 <= place < 0x3180:
            at = sides.reference.address("simpsons_board") + sides.reference.field("simpsons_machine", "extra_ram")[0]
            sides.reference.M[at + place - 0x3000] = value
        else:
            sides.reference.call("check_put_tile", place, value)

    _, reference_hash = sides.reference_now()
    game_hash = sides.game_hash()

    def reference_changes(place):
        reference_put(place, memory[place] ^ 0x41)
        changed = sides.reference_now()[1] != reference_hash
        reference_put(place, memory[place])
        return changed

    def game_changes(address, length, value):
        was = bytes(g.M[address:address + length])
        g.M[address:address + length] = value
        changed = sides.game_hash() != game_hash
        g.M[address:address + length] = was
        return changed

    base = g.address("game")
    objects = next(one for one in records if one["first"] == 0x4A40)

    def field_of(index, record, entry, element):
        """(its address, size and kind) of a field of struct game by its entry of state_places.c"""
        kind = KINDS[entry["kind"]]
        one = records[index]
        size = {"STATE_BYTE": 1, "STATE_WORD": 2, "STATE_DIGITS_WORD": 2, "STATE_LINK": 4, "STATE_DATA_LINK": 4}.get(kind, 1)
        return base + one["offset"] + record * one["size"] + entry["offset"] + element * size, size, kind

    def field_changes(index, record, entry, element, others=()):
        """A field of struct game changed, as its kind of place allows: whether the hash sees it. others: the fields
        that share its place, held at 0 meanwhile (every field that is not 0 writes the place, the last wins)"""
        address, size, kind = field_of(index, record, entry, element)
        held = []
        for other in others:
            at, length, _ = field_of(*other)
            if at + length <= address or at >= address + size:
                held.append((at, bytes(g.M[at:at + length])))
                g.M[at:at + length] = bytes(length)
        before = sides.game_hash()
        was = int.from_bytes(g.M[address:address + size], "little")
        if kind == "STATE_LINK":
            first, second = base + objects["offset"], base + objects["offset"] + objects["size"]
            new = second if was == first else first
        elif kind == "STATE_DATA_LINK":
            new = FAKE_LINKS + (0x1234 if was != FAKE_LINKS + 0x1234 else 0x1236)
        else:
            new = was ^ 1
        g.M[address:address + size] = new.to_bytes(size, "little")
        seen = sides.game_hash() != before
        g.M[address:address + size] = was.to_bytes(size, "little")
        for at, bytes_ in held:
            g.M[at:at + len(bytes_)] = bytes_
        return seen

    # the kinds of place state_places.c has, one of each: at a place no other field shares if the kind has one
    for kind in KINDS:
        found = sorted(((place, len(homes_of) > 1, home) for place, homes_of in where.items() if place not in left
                       for home in homes_of if home[0] == kind), key=lambda one: one[:2])
        if not found:
            say(True, f"{kind}: no place of it in this C")
            continue
        if kind == "STATE_DATA_LINK_LOW":
            say(True, f"{kind}: what is left of a link, put only by the game as it runs: not tried")
            continue
        found = [one for one in found if not one[1]] or found
        place, shared, (_, index, record, entry, element) = ([one for one in found if memory[one[0]]] or found)[0]
        others = [home[1:] for home in where[place] if home[1:] != (index, record, entry, element)]
        say(reference_changes(place), f"{kind}: the reference's byte at {place:04X}")
        say(field_changes(index, record, entry, element, others),
            f"{kind}: the game's field that is at {place:04X}" + (" (the fields that share it held at 0)" if shared else ""))

    # what is not of state_places.c's kinds alone: the colours, the sprites, the depth rows, the settings, the screen
    for text, place in (("the tiles' colours", 0x0123), ("a sprite's entry", 0x2006), ("a row of depths", 0x3001)):
        say(reference_changes(place), f"{text}: the reference's byte at {place:04X}")
    colours = g.address("game_memory") + 0x123
    say(game_changes(colours, 1, bytes([g.M[colours] ^ 1])), "the tiles' colours: the game's byte at 0123")
    for index, name in ((1, "a sprite's entry"), (2, "a row of depths")):
        say(field_changes(index, 3, records[index]["list"][0], 0), f"{name}: the game's record 3")
    settings = g.address("game_settings") + 5
    say(game_changes(settings, 1, bytes([g.M[settings] ^ 1])), "the settings: the game's byte 5")
    screen = g.address("game_screen")
    for path in ("layer[0].tile[5]", "layer[1].scroll_y", "line_scroll[40]", "sprite[1].picture", "colour[77]", "sprites_x"):
        offset_of, length, _ = g.field("screen", path)
        address = screen + offset_of
        say(game_changes(address, length, (int.from_bytes(g.M[address:address + length], "little") ^ 1)
                         .to_bytes(length, "little")), f"the screen's {path}: the game's")

    # what is left out: a byte of each stretch, on the reference's side (the game writes none of them)
    text = (ROOT / "runtime/include/game/state.h").read_text(encoding="utf-8").replace("\\\n", " ")
    stretches = [(0x5D80, 0x5E00)]
    for name in ("STATE_LEFT_OUT", "STATE_UNREAD"):
        line = re.search(rf"^#define {name}\s+(.*)$", text, re.M)[1]
        stretches += [(int(a, 16), int(b, 16)) for a, b in re.findall(r"\{ (0x\w+)u, (0x\w+)u \}", line)]
    for first, end in stretches:
        say(not reference_changes(first) and not reference_changes(end - 1), f"left out: {first:04X}-{end - 1:04X} not seen")
    # ... and of an object of list 1 by its type (STATE_UNREAD_OF)
    line = re.search(r"^#define STATE_UNREAD_OF\s+(.*)$", text, re.M)[1]
    for kind, first, end in ((int(a), int(b, 16), int(c, 16)) for a, b, c in re.findall(r"\{ (\d+)u, (0x\w+)u, (0x\w+)u \}", line)):
        at = 0x5280
        was = memory[at + 1]
        reference_put(at + 1, kind)
        typed = sides.reference_now()[1]
        reference_put(at + first, memory[at + first] ^ 0x41)
        unseen = sides.reference_now()[1] == typed
        reference_put(at + first, memory[at + first])
        reference_put(at + 1, was)
        say(unseen, f"left out: byte {first:02X} of an object of type {kind} not seen")
    # ... and of a player's second sprite while it is off (STATE_UNREAD_OFF)
    line = re.search(r"^#define STATE_UNREAD_OFF\s+(.*)$", text, re.M)[1]
    for at, first, end in ((int(a, 16), int(b, 16), int(c, 16)) for a, b, c in re.findall(r"\{ (0x\w+)u, (0x\w+)u, (0x\w+)u \}", line)):
        was = memory[at]
        for flags in (0, 1):
            reference_put(at, flags)
            before = sides.reference_now()[1]
            seen = []
            for place in range(at + first, at + end):
                reference_put(place, memory[place] ^ 0x41)
                seen.append(sides.reference_now()[1] != before)
                reference_put(place, memory[place])
            say(all(seen) if flags else not any(seen), f"left out: the look of the second sprite at {at:04X} {'seen while it is on' if flags else 'not seen while it is off'}")
        reference_put(at, was)
    # ... and of its parent, where a story has it for an actor and it is no object (STATE_UNREAD_PARENT): seen with no script, or if it is one
    line = re.search(r"^#define STATE_UNREAD_PARENT\s+(.*)$", text, re.M)[1]
    for at in (int(a, 16) for a in re.findall(r"(0x\w+)u", line)):
        kept = {place: memory[place] for place in (at + 0x2E, at + 0x2F, at + 0x40, at + 0x41)}
        for script, parent, expected in ((0x7B, 0x01, False), (0x00, 0x01, True), (0x7B, 0x4B, True)):
            reference_put(at + 0x2E, script)
            reference_put(at + 0x2F, 0)
            reference_put(at + 0x40, parent)
            reference_put(at + 0x41, 0x2B)
            before = sides.reference_now()[1]
            reference_put(at + 0x41, 0x2C)
            say((sides.reference_now()[1] != before) == expected, f"left out: the parent {parent:02X}2B of the second sprite at {at:04X}, script {script:02X}00: "
                                                                  f"{'seen' if expected else 'not seen'}")
        for place, value in kept.items():
            reference_put(place, value)
    return good, wrong


def run():
    arguments = sys.argv[1:]
    paths = {"--src": ROOT / "src", "--verified": ROOT / "build" / "verified"}
    for option in paths:
        if option in arguments:
            at = arguments.index(option)
            paths[option] = Path(arguments[at + 1]).resolve()
            del arguments[at:at + 2]
    source = paths["--src"]
    if not (source / "state_places.c").exists():
        raise SystemExit(f"{source}: no state_places.c: not a C with struct game")
    began = time.time()
    verified_tools.KEEP.mkdir(parents=True, exist_ok=True)    # (c_model keeps what it compiles there)
    sides = Sides(source)
    print(f"both sides' C read in {time.time() - began:.0f} s", flush=True)
    states = states_of(arguments or PLAYS, paths["--verified"])
    offset = sides.reference.field("game_state", "memory")[0]
    left, used = left_out_of_header()
    where = homes(sides.records)
    different, unheld, seen_values = 0, {}, set()
    for number, (name, frame, state) in enumerate(states):
        sides.put_reference(state)
        reference_bytes, reference_hash = sides.reference_now()
        seen_values.update(p for p in used - left if reference_bytes[offset + p])
        sides.put_game(reference_bytes)
        game_hash = sides.game_hash()
        if reference_hash != game_hash:
            different += 1
            reference_memory = reference_bytes[offset:offset + 0x6000]
            held = sides.game_memory_bytes()
            places = [p for p in sorted(used - left) if reference_memory[p] != held[p]]
            print(f"  {name} frame {frame}: {reference_hash:016X} and {game_hash:016X}, apart at " +
                  ", ".join(f"{p:04X} ({reference_memory[p]:02X}, {held[p]:02X})" for p in places[:8]) +
                  (f" and {len(places) - 8} more" if len(places) > 8 else ""), flush=True)
            for p in places:
                unheld.setdefault(p, []).append((name, frame, reference_memory[p], held[p]))
    print(f"\n{len(states) - different} of {len(states)} states have the same hash both ways", flush=True)
    placed, loose = set(where) & (used - left), (used - left) - set(where) - set(range(0x1800))    # (the colours apart)
    print(f"of the {len(placed)} hashed bytes that state_places.c has a field for, {len(placed & seen_values)} were not 0 "
          "in some state (a field that is missing or out of place shows only there); of the "
          f"{len(loose)} it has none for, {len(loose & seen_values)} were not 0", flush=True)
    if unheld:
        print(f"{len(unheld)} places are apart in some state:")
        for place, found in sorted(unheld.items()):
            home = where.get(place)
            print(f"  {place:04X}: {len(found)} states, {home[0][0] if home else 'no place in state_places.c'}, "
                  f"first {found[0][0]} frame {found[0][1]}: the original {found[0][2]:02X}, the game {found[0][3]:02X}")
    wrong = []
    if states:
        _, _, state = states[len(states) // 2]
        sides.put_reference(state)
        reference_bytes, _ = sides.reference_now()
        sides.put_game(reference_bytes)
        good, wrong = changes(sides, state, reference_bytes)
        for text in good:
            print("  seen as it should:", text)
        for text in wrong:
            print("  WRONG:", text)
        print(f"{len(good)} changes as they should be, {len(wrong)} not")
    print(f"{time.time() - began:.0f} s in all")
    return 1 if different or wrong else 0


if __name__ == "__main__":
    sys.setrecursionlimit(60000)
    threading.stack_size(255 << 20)
    result = []
    worker = threading.Thread(target=lambda: result.append(run()))
    worker.start()
    worker.join()
    sys.exit(result[0] if result else 2)
