# Name:        check_same_state.py
# Description: check_same_c.py for a version with the original's memory, byte for byte, and one with the game's state as C has it
# Version:     0.2.0
# Created:     30-12-2026
# Modified:    31-12-2026
# Author:      Sebastian Toyos
"""python tools/check_same_state.py BEFORE AFTER [--share N/OF] [what check_same_c.py takes]

--share 2/8: the second eighth of the functions alone, for a run that is made in several.

BEFORE has the work RAM in the memory, byte for byte as the original, and its links are 16-bit places; AFTER has it in struct game,
with pointers (decompiler/native.py), and src/state_places.c says where the original has each storage. Every function whose C differs
runs in both, as check_same_c.py says, and here besides:

  - the run's random memory is made AFTER's state: each storage takes the bytes the original has there, and a link the record its 16
    bits lead to. A link the function follows leads to a record, or to none where the function asks for it;
  - a number that is made a link (the program's tables) is made the place of a record in both, by the same rule;
  - a link to the program's data, a number in BEFORE (keep_link) and a pointer in AFTER, leads to the same record of them in both,
    one the game has as a record of that kind, and what it is left with is compared by the place in the assets it leads to;
  - a pointer to a record is given, and answered, as the same one of them in both, far enough from the ends of their array for the
    steps the function takes; one called 'player' or 'partner' is a player's;
  - what the original writes and nobody reads is not compared (UNREAD, UNREAD_BY);
  - what AFTER leaves is made bytes again: every storage that is another than at the start is written over the bytes of the
    start, what became 0 first, then the bytes, the words and the links, and that is compared with BEFORE's memory. So a function
    that reads by one width what it wrote by another, or that leaves a storage the other's write goes over, is seen.

BEFORE comes with the headers of its time (its folder's own headers/, or runtime/include beside it): the runtime has not the memory
by its places any more, nor keep_link.

A run in which AFTER follows none (NULL), or takes an element that its array has not, is left out and counted: the original read or
wrote there whatever comes after. The functions with no other runs are named: nothing was compared of those.

The bytes any routine takes for what it is doing (tools/plain_rules/scratch.py) are variables of each function in AFTER, but for what
goes from one to another. So they are compared only there: at a call, those the function called reads (decompiler/scratch.py says
which, from the C of each version); at the end, those the function leaves by a name AFTER still has. What the function called would
have written over is written over: the names AFTER has, the same in both; the others, in BEFORE alone, with bytes that nobody
wants, so that a function of BEFORE that did read something there does something else than AFTER's.

A function that takes something else in each version (its head differs) runs for real in the ones that call it, in both; one that is
handed, or answers, a place in one and a pointer to a value in the other is looked at only so, and named.

BEFORE may have struct game too, the same one (a pass that writes the C again after native.py): each of the two is given the same
start and both are made bytes again.

The functions whose two versions find a record in two ways this cannot tell (what the program's data has, by its real values) are
NOT_COMPARED, each with what checks it instead.
"""
import operator
import os
import pickle
import re
import runpy
import shutil
import sys
import zlib
from collections import Counter
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent / "core"))
import check_same_c  # noqa: E402
import c_model  # noqa: E402
import left_out  # noqa: E402
from decompiler import scratch  # noqa: E402
from decompiler.leftovers import Unit  # noqa: E402

ROOT = check_same_c.ROOT
NOT_COMPARED = {
    "attract_type_profile_text": "a run's texts are any bytes, and the 9 of assets/data/texts.txt all start with the FE that sets the place",
    "bonus_2_move_player": "its second parameter is a variable's place and whether it is z: within the functions that call it",
    "stage_8_boss_next_random": "it is handed the seed, not its place: the same",
    "story_actor_play_sound_if_player": "a script's number of a player, 0 to 3: the same record of the array",
    "story_actor_wait_for_object": "by the variable the scripts name: tools/check_story_places.py",
    "story_actor_walk_to_object_in": "the same",
    "stage_7_boss_put_in": "by the slots 33, 35, 37 and 39 of the program's table (stage_7_boss_door_starts, the four there are)",
    "story_actor_set_variable": "by the variable the scripts name: tools/check_story_places.py",
    "test_open_page": "by the variable a page's text names: tools/check_story_places.py",
    "test_print": "the only texts that show a variable are the two of the sound's pages, which are the board's: the same",
    "demo_start": "by the four records of the program: player.object_kind is the kind of object 2 * number",
    "demo_play": "the same",
    "player_join": "the same, and player.object_life its vitality",
    "layer_scroll_move": "which layer it is where it was the layer's record: within camera_scroll_layers",
}
# (functions handed nobody's record, a place of the program's data in one and the C's own in the other: run in those that call them)
NOBODYS = {"krusty_balloon_stomp", "direction_to", "direction_to_beside"}
# (a parameter that never is as much as this, less the number of the record given where the function goes on from it)
LIMITS = {"clear_so_many_objects": ("count", 33, True), "stage_7_boss_order_ninja": ("door_number", 4, False),
          "take_free_object": ("list_number", 4, False)}
# (a function that goes on, in a loop, so many records from the one it is given)
STEPS = {"reunion_place_relatives": 2}
# (called only while the player has an object in the hands, which is what is held: no weapon)
HOLDING = {"player_let_go", "player_release_throw", "player_work_heavy_object"}
# (the links that only ever lead to one of the four players, and go from one to the next)
PLAYERS = {"hurry_up.player"}
# (links that lead to nothing in some of the runs though the function does not ask: the C goes another way where the original read
# at place 0; and one never none, since the number looked for among the colours is found there by the rule of the runs alone)
NOTHING, SOMETHING = {"run_enemies": "target"}, {"story_actor_remove": "parent"}
# (the free object it takes is not the one a link of the object leads to, which is in use: they are chosen of two halves)
APART = {"burns_robot_let_burns_out"}
# (bytes the original keeps and the C clears with the rest, which only another kind of object has: a player bounces off nobody)
SPARED = {"story_clear_player": {0x58}}
# (what a link leads to that is no record: the places it may have in a run, and what they are a multiple of)
CELLS = {"floor_row": (0x4100, 0x4600, 0x40), "test_menu_cursor_variable": (0x5910, 0x5914, 1), "": (0x4100, 0x4600, 1)}
# (what a variable has as a function starts: {(function, variable): the bits it may have, or the places})
STARTS = {("fill_floor_map_column", "map_draw_scroll"): 0xFF1F, ("fill_floor_map_column", "floor_map_place"): (0x4000, 0x4040)}
# (what a function is always handed: {function: {parameter: a number, or which one of the records of its kind}})
GIVEN = {"bonus_pan_start": {"player_counters": (3,)}, "high_scores_print_entries": {"first_place": (1, 6)},
         **{name: {"layer": (0, 1)} for name in ("draw_layer_columns", "draw_layer_columns_with_floor_map", "find_layer_column", "find_layer_row")}}
# (what a function that is called answers, by what it is given and any number)
ANSWERS = {"eeprom_read": lambda given, value: given[0] << 8 | value & 0xFF,
           "floor_cell_at": lambda given, value: value & 31, "floor_cell_under": lambda given, value: value & 31}      # (a row of 32)
# (bytes that never are as much as this: {(structure, field): (how much, why)})
BELOW = {("game", "floor_cell_column"): (64, "floor_cell_at gives it one of the 64 columns"),
         ("game", "camera_main_layer"): (2, "layer A or B: the 20 records of the camera's that say it have 0 or 1"),
         ("name_entry_slot", "initial"): (3, "name_entry_edit_initials goes on after the third"),
         ("name_entry_rank", "player"): (4, "a player's number"),
         ("sprite_entry", "zoom_y"): (0x100, "the high byte of a word that only takes bytes"), ("sprite_entry", "zoom_x"): (0x100, "the same")}
# (what BEFORE hands a function by its place and AFTER by which one it is: {function: (the parameter, {place: which})})
WHICH = {"test_choose_setting": (0, {0x591B: 0, 0x591C: 1})}
# (records from the end of their array that a run keeps from, for what a function goes on over)
KEPT = {"sprite_entry": 48, "palette_job": 8}
# (what BEFORE is taken to say. The state of a team attack is handed what the original has in a register: the player's variables,
# or the partner the player has just let go of. It reads it only when the players are stopped, and a player in that state has a
# partner, who is let go of before, and the state with it)
SAID = {"player_run_state": ("player_team_attack_homer(OBJECT(left_in_x), player);",
                             "player_team_attack_homer(player_partner_of(player), player);")}
Plain = check_same_c.Version
TILES = 0x2000                                             # (game/support.h: TILE_TO_COLOUR; the three layers')
NOWHERE = 0xFFFFFFF0                                       # (where a link leads that the function has no name for)
WIDTH = {"BYTE": 1, "WORD": 2, "LINK": 2, "DATA_LINK": 2, "DIGITS": 1, "DIGITS_WORD": 2}


def in_digits(number):
    """A number up to 9999 as the original keeps it, a decimal digit in each four bits (projection.c)"""
    return int(str(number % 10000), 16)


def from_digits(digits):
    """... and back"""
    return sum((digits >> 4 * at & 15) * 10 ** at for at in range(4))
LINKS = ("LINK", "DATA_LINK", "CELL")                         # (what no byte of the original's is written over by itself)
OF_DATA = "data "                                          # (what a link to the program's data leads to: this and the kind of record)
COLOURS = 0x1800                                           # (the colours of the screen's tiles, from place 0 on: AFTER's game_memory)
LOW, HIGH = 0x1840, 0x6000                                 # (the work RAM: before it, the colours of the screen's tiles)

# what the original writes and nobody reads (runtime/include/game/state.h, STATE_UNREAD): variables, and the bytes that some functions leave
# in an object, here by the function, since a run's objects are of any type
UNREAD = [at for first, end in left_out.said()[0]["STATE_UNREAD"] for at in range(first, end)]
UNREAD_BY = {**dict.fromkeys(("floor_blocker_write_cells", "platform_scenery_write_cells", "platform_scenery_clear_floor", "scenery_block_floor",
                              "moes_street_scenery_dropper_write_floor"), (0x34, 0x35)), "item_carrier_put_down": (0x38, 0x3A)}
OBJECTS = 0x4A40
SCRATCH = runpy.run_path(str(check_same_c.ROOT / "tools/plain_rules/scratch.py"))
FIRST, LAST = SCRATCH["PLACES"]
RULES = runpy.run_path(str(check_same_c.ROOT / "tools/plain_rules/native.py"))
CELL_VARIABLES = RULES["AFTER_CELLS"]["CELL_VARIABLES"]     # {the variable of BEFORE that has a cell's number: (its place, what it is, AFTER's two)}


def cell_number(what, column, row, place=0):
    """The original's number of a cell (runtime/src/projection.c: cell_value). The first of all is none, but in a variable of the bytes
    any routine takes, which has always one"""
    if column == 0 and row == 0 and not FIRST <= place <= LAST:
        return 0
    if what == "TEXT_CELL":
        return 0x2000 + row % 32 * 64 + column % 64
    if what == "FLOOR_CELL":
        return 0x4000 + (row * 64 + column) % 0x800
    # (a row comes as the column, and as the row what says whether there is one: itself, or a field apart)
    return 0x4000 + column % 32 * 64 if what == "FLOOR_ROW" and row else 0 if what == "FLOOR_ROW" else (row * 64 + column) % 0x100


def scratch_names(folder):
    """{a name of the bytes any routine takes: (its first place, its bytes)}, from ram.h of the version with the original's memory;
    without one, from symbols.txt"""
    if (folder / "state_places.c").exists():
        return {name: (int(at, 16), int(bits) // 8) for at, name, bits in
                re.findall(r"^(?:scoped )?global +(?:\w+ +)?([0-9A-F]{4}) +(\w+) +[us](\d+)\b", (ROOT / "symbols.txt").read_text(encoding="utf-8"), re.M)
                if FIRST <= int(at, 16) <= LAST}
    return {name: (int(at, 16), int(bits) // 8) for bits, name, at in
            re.findall(r"^\t+u?int(\d+)_t (\w+);    /\* ([0-9A-F]{4}) \*/$", (folder / "ram.h").read_text(encoding="ascii"), re.M)
            if FIRST <= int(at, 16) <= LAST}


def passing_of(folder, names):
    """decompiler/scratch.py's Passing of a version: who wrote what each reading of the bytes of SCRATCH finds; and the names it has"""
    texts, own = check_same_c.functions_of(folder), (folder / "state_places.c").exists()
    if (folder / "state_places.c").exists():
        for name, (_, place, _, ones) in RULES["ROWS"].items():
            if FIRST <= place <= LAST:
                texts = {title: re.sub(rf"\bgame\.{name}\[(\w+)\]", lambda found: "ram." + next(
                    (one for one, at in ones.items() if at == found[1]), f"{name}") if found[1].isdigit() else f"*(&ram.{name} + {found[1]})", text)
                    for title, text in texts.items()}
        for name, (_, _, *two) in CELL_VARIABLES.items():
            texts = {title: re.sub(rf"\bgame\.({'|'.join(two)})\b", f"ram.{name}", text) for title, text in texts.items()}
        texts = {name: re.sub(rf"\bgame\.({'|'.join(names)})\b", r"ram.\1", text) for name, text in texts.items()}
        said = set(re.findall(r"\bram\.(\w+)", "\n".join(texts.values())))
        names = {name: how for name, how in names.items() if name in said}
    places = {name: set(range(at, at + size)) for name, (at, size) in names.items()}
    units = {name: Unit(text) for name, text in texts.items()}
    whole = {name: set(range(FIRST, LAST + 1)) for name in SCRATCH["CLEARS"]}
    passing = scratch.Passing(units, places, FIRST, LAST, whole, (), {name: size for name, size in SCRATCH["REACH"].items() if name in places})
    return passing, set(names) | (set() if own else set(whole))


def passed(folder, names):
    """{function: (the bytes of SCRATCH it reads and finds as they were, {byte: the names that it, or what it calls, may leave there})}
    of a version, and the names it has"""
    passing, there = passing_of(folder, names)
    return {name: ({FIRST + at for found in passing.needs[name].values() for at in found},
                   {FIRST + at: passing.told(mask) for at, mask in enumerate(passing.leaves[name]) if mask & ~passing.START})
            for name in passing.steps}, there


class Records:
    """The state, as state_places.c says it, and the arrays of records in it"""

    def __init__(self, folder, before):
        text = (folder / "state_places.c").read_text(encoding="ascii")
        self.arrays = {struct: (array, int(many), int(first, 16), int(size, 16)) for array, struct, many, first, size in re.findall(
            r"^\t\{ offsetof\(struct game, (\w+)\), sizeof\(struct (\w+)\), (\d+), 0x(\w+), 0x(\w+),", text, re.M)}
        self.tables, self.scratch = {}, set()               # {structure: [(path, place, what)]}; "game": the variables
        # (what is left of a link to the program's data, the low byte of its number: only AFTER says it, and at the start there is none)
        self.low = [(struct, path, int(place, 16)) for struct, path, place in re.findall(
            r"\{ offsetof\(struct (\w+), ([\w.]+)\), 0x(\w+), STATE_DATA_LINK_LOW, 1 \}", text)]
        for struct, path, place, what, many in re.findall(
                r"\{ offsetof\(struct (\w+), ([\w.]+)\), 0x(\w+), STATE_(\w+), (\d+) \}", text):
            for one in range(int(many)):
                if what in WIDTH:
                    self.tables.setdefault(struct, []).append((f"{path}[{one}]" if int(many) > 1 else path, int(place, 16) + WIDTH[what] * one, what))
        # (the cells, which AFTER has by column and row: {structure: [(the column's path, the row's, the place of the number, what it is)]})
        self.cells = {}
        for struct, path, place, what, row in re.findall(
                r"\{ offsetof\(struct (\w+), ([\w.]+)\), 0x(\w+), STATE_(\w+_CELL|FLOOR_ROW|FLOOR_BYTE), 1(?:, offsetof\(struct \w+, ([\w.]+)\))? \}", text):
            self.cells.setdefault(struct, []).append((path, row or path, int(place, 16), what))
        for name, (place, what, column, row) in CELL_VARIABLES.items():
            if re.search(rf"\b{column};", (folder / "ram.h").read_text(encoding="ascii")):
                self.cells.setdefault("game", []).append((column, row, place, what.removeprefix("STATE_")))
                self.scratch |= {column, row}
        state = re.search(r"^struct game\n\{.*?^\};", (folder / "ram.h").read_text(encoding="ascii"), re.S | re.M)[0]
        for name, (_, place, many, _) in RULES["ROWS"].items():
            if FIRST <= place <= LAST:
                self.tables["game"] += [(f"{name}[{one}]", place + one, "BYTE") for one in range(many)]
                self.scratch.add(name)
        for name, (at, size) in scratch_names(before).items():
            if name in self.scratch:
                continue
            found = re.search(rf"^\t+([^\n;]*?)\b{name};", state, re.M)
            if found:
                self.tables["game"].append((name, at, "DATA_LINK" if "const " in found[1] else "LINK" if "*" in found[1] else {1: "BYTE", 2: "WORD"}[size]))
                self.scratch.add(name)
        self.array, self.count, self.first, self.size = self.arrays["object"]
        self.struct, self.end = "object", self.first + self.count * self.size

    def legal(self, place):
        """The rule both versions make a number an object's place by; 0 is none"""
        if place == 0 or self.first <= place < self.end and (place - self.first) % self.size == 0:
            return place
        return self.first + place % self.count * self.size

    def one_of(self, struct, number):
        """The place of one of the records of a kind, far enough from the last"""
        _, many, first, size = self.arrays[struct]
        return first + number % (many - KEPT.get(struct, 0)) * size


def copies(before, after):
    """The two folders with the number that is made a link legal in both"""
    if "--part" in sys.argv:                                # (one of the parts, which has the copies)
        return Records(after, before), [before, after]
    records, made = Records(after, before), []
    rule = (f"place >= 0x{records.first:X} && place < 0x{records.end:X} && (place - 0x{records.first:X}) % {records.size} == 0 ? "
            f"(place - 0x{records.first:X}) / {records.size} : place % {records.count}")
    for number, folder in enumerate((before, after)):
        to = ROOT / "build" / f"check_state_{number}_{os.getpid()}"
        shutil.copytree(folder, to, ignore=shutil.ignore_patterns("sound", "board"))
        if (folder.parent / "runtime/include").exists() and not (to / "headers").exists():      # (those of its own time: loaded_assets.headers_of)
            shutil.copytree(folder.parent / "runtime/include", to / "headers")
        text, name = (to / "ram.h").read_text(encoding="ascii"), records.struct
        if (folder / "state_places.c").exists():
            text, many = re.subn(rf"(static inline struct {name} \*{name}_at\(uint16_t place\)\n\{{\n)\treturn .*;\n",
                                 rf"\1\treturn place != 0 ? &game.{records.array}[{rule}] : NULL;\n", text)
            text = text.replace("extern struct game game;", "struct game game;")
        else:
            text, many = re.subn(
                rf"^#define {name.upper()}\(address\) .*$",
                f"static inline uint16_t legal_{name}(uint16_t place)\n{{\n\treturn place != 0 ? (uint16_t)(0x{records.first:X} + "
                f"({rule}) * {records.size}) : place;\n}}\n#define {name.upper()}(address) ((struct {name} *)ram_at(legal_{name}(address), "
                f"sizeof(struct {name})))\n#define {name.upper()}_HERE(address) ((struct {name} *)ram_at((address), sizeof(struct {name})))",
                text, flags=re.M)
            # (a weapon in the hand is a number, and no record's place)
            text = text.replace("return OBJECT(object->player.held);", "return object->player.held < 0x100 ? (struct object *)ram_at("
                                "object->player.held, sizeof(struct object)) : OBJECT(object->player.held);")
        if many != 1 and not (folder / "state_places.c").exists():       # (the data gives the state's version a record's number)
            raise SystemExit(f"check_same_state: no way from a number to a record in {folder}")
        for path in to.rglob("*.c"):
            code = path.read_text(encoding="ascii")
            new = code.replace(f"{name.upper()}(data_place(", f"{name.upper()}_HERE(data_place(")
            for old, said in SAID.values():
                new = new.replace(old, said)
            if new != code:
                path.write_text(new, encoding="ascii")
        (to / "ram.h").write_text(text, encoding="ascii")
        made.append(to)
    return records, made


class Version(Plain):
    """What both versions have in common here: how a run chooses its records"""

    records, new_texts, old_texts = None, {}, {}
    passed = None                                           # (passed() of BEFORE and of AFTER)
    nulls, tried = {}, {}                                   # ({a function: why it was left out: runs}, {a function: all of them})
    places = 0                                              # (the bytes of BEFORE's memory)

    def __init__(self, folder, texts, big_endian, part, real=None):
        self.own = (folder / "state_places.c").exists()
        plain = c_model.Program
        if self.own:
            check_same_c.c_model.Program = lambda **given: plain(checked=True, **given)
        try:
            super().__init__(folder, texts, big_endian, part, real)
        finally:
            check_same_c.c_model.Program = plain
        self.layout = self
        self.tiles_only()
        if self.own:
            self.only_nothing()
        self.numbers = {}                                   # {a number a field of BEFORE has: the pointer to the program's data it is of}
        self.name, self.nothing, self.reach = "", False, (0, 0)
        self.links = {}                                     # {(structure, the place of a link in one): its path}, those the function names
        self.looked_at = set()                                 # (the bytes of SCRATCH that are looked at)
        self.bytes = self.module.type(self.records.struct).size
        if not self.own:
            Version.places = self.memory_size
        else:
            # (its game_memory is the tiles' colours only: the original's places, for the check to turn the state into, are apart)
            assert self.memory_size == COLOURS, "game_memory is not the tiles' colours"
            self.colours_at = self.memory
            self.memory, self.memory_size = self.module.malloc(self.places), self.places
            assert self.module.heap < check_same_c.loaded_assets.BASE - 0x10000, "the places reach the data's"
            self.watched[0] = self.memory, self.memory_size
            self.game, self.game_size = self.module.address("game"), self.module.type("game").size if "game" in self.program.typedefs or \
                "game" in self.program.structs else 0
            self.prepare()

    def only_nothing(self):
        """Of what a checked program stops at, only what follows none, or leads out of the memory"""
        module, space = self.module, self.module.space
        end, order = len(module.M), module.order

        def load(place, size, signed):
            if place < 0x1000:
                raise c_model.CError("follows none")
            if place + size > end:
                raise IndexError
            return int.from_bytes(module.M[place:place + size], order, signed=signed)

        def store(place, value, size):
            if place < 0x1000:
                raise c_model.CError("follows none")
            if place + size > end:
                raise IndexError
            module.M[place:place + size] = (value & (1 << 8 * size) - 1).to_bytes(size, order)
        def index(value, count):
            if not 0 <= value < count:
                raise c_model.CError("takes an element its array has not")
            return value
        space.update(ck_load=load, ck_store=store, ck_fits=lambda value, size: value, ck_index=index, ck_shift=lambda shift, size: shift)

    def tiles_only(self):
        """A tile or a colour by a number of the run is one of them: what is at a place that is none is not the same thing in both"""
        for title, plain in list(self.module.space.items()):
            if re.match(r"f_(set_palette_colour|palette_colour_at)(__|$)", title):
                self.module.space[title] = lambda place, *given, plain=plain: plain(place % 0x1000, *given)
            elif re.match(r"f_(put_tile|tile_at|put_tile_colour|tile_colour_at|put_two_tile_colours|two_tile_colours_at)(__|$)", title):
                self.module.space[title] = lambda place, *given, plain=plain: plain(TILES + (place - TILES) % 0x17FF, *given)

    def about(self, name):
        """What the function 'name' does with records: the links it names, whether it asks for none, how far it steps"""
        if name == self.name:
            return
        self.name = name
        real = {name} | set(self.real.get(name, ())) | set(self.other_real.get(name, ()))
        new = "\n".join(self.new_texts.get(one, "") for one in real)
        old = "\n".join(self.old_texts.get(one, "") for one in real)
        # (with ram.h's own functions it calls)
        for _ in range(3):
            new += "\n".join(text for one, text in self.inlines.items() if re.search(rf"\b{one}\(", new) and text not in new)
        self.text = new + old
        # (kinds of record have names of their own for the same link)
        self.links, self.leads, self.named, self.told = {}, {}, set(), {}
        paths = set(re.findall(r"(?:->|\.)(\w+(?:\.\w+)?)", new))
        for first, last in re.findall(r"CLEAR_FIELDS\(&?game, (\w+), (\w+)\)", new):
            paths |= self.layout.between(first, last)
        for path in sorted(paths):
            for struct, at, place, leads in self.layout.link_places(path):
                self.named.add((struct, at))
                what = self.layout.widths[struct, at]
                if what not in LINKS:
                    self.told[struct, place] = WIDTH[what], path.rpartition(".")[2]
                if leads is not None:
                    self.links[struct, place], self.leads[struct, place] = path, leads
            self.named |= self.layout.cell_places(path)
        self.cells = [one for one in self.cells_there if (one[0], one[5]) in self.named] if self.own else []
        self.cell_kinds = {(struct, what) for struct, at in self.named for what in self.layout.cell_at.get((struct, at), ())}
        self.cases_of(self.text)
        self.told = {key: (width, self.asks.get(last)) for key, (width, last) in sorted(self.told.items())}
        self.nothing = "NO_OBJECT" in old or "NULL" in old or "holds_object" in old
        # (further than there are records: a step over the cells of a map)
        steps = [int(one) for one in re.findall(r"\bAFTER\([^,]*, (-?\d+)\)", old)] + [0]
        steps = [one for one in steps if abs(one) < self.records.count]
        self.reach = -min(steps), self.records.count - 1 - max(*steps, STEPS.get(name, 0))

    def said_number(self, word):
        """The number a word of the C is, or None"""
        if re.fullmatch(r"0x[0-9A-F]+|\d+", word):
            return int(word, 0)
        return self.constants.get(word)

    def cases_of(self, text):
        """What the functions ask of each field and variable they name: {its last name: the numbers it is compared with}, and all the
        numbers they compare anything with"""
        self.asks, self.asks_all = {}, set()
        body = re.sub(r"/\*.*?\*/|\"[^\"\n]*\"", " ", text, flags=re.S)
        for name, how, word in re.findall(r"(\w+)\)*(?: & \w+\)*)? (==|!=|<=?|>=?|&) \(*(?:u?int\d+_t\)\(*)?-?(\w+)", body):
            value = self.said_number(word)
            if value is not None:
                self.asks.setdefault(name, set()).update((value - 1, value, value + 1) if how != "&" else (value, ~value))
        for name, rest in re.findall(r"switch \(\(*(?:[\w.>\[\]-]*?)(\w+)\b[^{}\n]*\)\n(.*?\n)(?=\}|\Z)", body, re.S):
            self.asks.setdefault(name, set()).update(value for word in re.findall(r"\bcase (\w+):", rest)
                                                     if (value := self.said_number(word)) is not None)
        self.asks_all = sorted(set().union(*self.asks.values()) | {0})
        self.asks = {name: sorted(some) for name, some in self.asks.items()}

    def put_cases(self, image):
        """Gives the fields and variables the function names, more often than not, one of the values it asks for: with bytes of the
        pool alone what wants two or three of them at once hardly ever runs"""
        random = check_same_c.Random(self.random.state ^ 0x51ED2700)
        if random.next() & 3 == 0:
            return
        for (struct, place), (width, asked) in self.told.items():
            _, many, first, size = self.records.arrays.get(struct, ("", 1, 0, 0))
            for number in range(many):
                what = random.next()
                if what & 7 < 3:
                    continue
                some = (0,) if what & 7 == 3 else self.asks_all if not asked or what & 7 == 4 else asked
                at = first + number * size + place - LOW
                image[at:at + width] = (some[(what >> 3) % len(some)] & (1 << 8 * width) - 1).to_bytes(width, "big")

    def meet(self, other):
        super().meet(other)
        self.other_real = other.real
        self.layout = self if self.own else other

    def between(self, first, last):
        """The names of the state from one to another, which are cleared together"""
        ends = [self.module.type("game").fields[name][0] for name in (first, last)]
        return {name for name, (offset, _) in self.module.type("game").fields.items() if ends[0] <= offset <= ends[1]}

    def cell_places(self, path):
        """The cells a name is of: {(the structure, where the column is in it)}"""
        if path not in self.cell_paths:
            found = set()
            for struct, some in self.records.cells.items():
                fields = dict(self.fields_of(struct))
                if path in fields:
                    found |= {(struct, column) for column, row, *_ in self.cells_of[struct] if fields[path] in (column, row)}
            self.cell_paths[path] = found
        return self.cell_paths[path]

    def fields_of(self, struct):
        """[(the path of a field, where it is)] of a structure, with those of its kinds"""
        for name, (offset, type_) in self.module.type(struct).fields.items():
            yield name, offset
            if type_.kind in ("struct", "union") and type_.fields and struct == "object":
                yield from ((f"{name}.{one}", offset + at) for one, (at, _) in type_.fields.items())

    def link_places(self, path):
        """What a name is, in the state and in its records: [(the structure, where it is in it, its place in the original, what it leads
        to if it is a link)]"""
        if path not in self.known_paths:
            found = []
            for struct in ("game", *self.records.arrays):
                type_, first = self.module.type(struct), 0
                for part in path.split("."):
                    if type_.kind != "struct" or part not in (type_.fields or {}):
                        type_ = None
                        break
                    offset, type_ = type_.fields[part]
                    first += offset
                if type_ is None or type_.kind == "struct" or type_.kind == "array" and type_.to.kind == "struct":
                    continue
                own = type_.to if type_.kind == "array" else type_
                own = self.led_to(own, self.widths[struct, first]) if own.kind == "ptr" and (struct, first) in self.widths else \
                    self.led_to(own) if own.kind == "ptr" else None         # (the same bytes lead to another thing by another name)
                found += [(struct, at, place, own or leads if leads is not None else None) for (one, at), (place, leads) in
                          self.where.items() if one == struct and first <= at < first + type_.size]
            self.known_paths[path] = found
        return self.known_paths[path]

    def choice(self, name="", none=True):
        """One of the records for the function, by its place; 0: none"""
        value = self.random.next()
        if none and self.nothing and value & 3 == 0:
            return 0
        first, last = self.reach
        if self.name in APART:
            return self.records.first + (value >> 2) % (self.records.count // 2) * 2 * self.records.size
        if re.search(r"player|partner", name):
            return self.records.first + (value >> 2) % 4 * 2 * self.records.size
        return self.records.first + (first + (value >> 2) % max(last - first + 1, 1)) * self.records.size

    def place_in_ram(self, size, struct=None):
        """A pointer to one of the records of the state, where it is asked for one; another structure is not among them"""
        struct = (struct or "").removeprefix("struct ")
        if struct == self.records.struct:
            return self.pointer(self.choice(self.asked, none=self.asked == ""))
        if struct in self.records.arrays:
            return self.pointer(self.records.one_of(struct, self.random.next()), struct)
        return self.place(0x100 + self.random.next() % (LOW - 0x100 - max(size, 1)), max(size, 1))

    asked, null = "", False         # (the parameter's name; whether none is NULL in BEFORE too)

    def value(self, name, index, other, slot):
        self.asked = self.heads[name][index][0] if index is not None else self.other_heads[name][other][0]
        self.asked = self.asked or "?"
        try:
            always = GIVEN.get(name, {}).get(self.asked)
            if always:
                which = always[self.random.next() % len(always)]
                struct = check_same_c.to_structure(self.program.functions[name].params[index]) if index is not None else None
                if struct is None:
                    return which
                struct = struct.name.removeprefix("struct ")
                return self.pointer(self.records.arrays[struct][2] + which * self.records.arrays[struct][3], struct)
            if LIMITS.get(name, ("",))[0] == self.asked:
                return self.random.next() % (LIMITS[name][1] - self.record_given * LIMITS[name][2])
            type_ = self.program.functions[name].params[index] if index is not None else None
            value = super().value(name, index, other, slot)
            self.record_given = 0
            if type_ is not None and type_.kind == "ptr":
                self.record_given = (self.address(value, self.bytes) - self.records.first) // self.records.size
            return value
        finally:
            self.asked = ""

    def pointer(self, place, struct="object"):
        """The version's pointer to the record at a place"""
        _, _, first, size = self.records.arrays[struct]
        if place == 0:
            return 0 if self.own or self.null else self.place(0, size)
        return self.game + self.starts[struct] + (place - first) // size * self.module.type(struct).size if self.own else self.place(place, size)

    # ---- the start ----

    def bytes_at(self, first, end, image=None):
        """The memory's bytes from one place to another, in the order of the places; 'image' puts them there"""
        M, start = self.module.M, self.memory
        if self.program.big_endian:
            if image is not None:
                M[start + first:start + end] = image
            return M[start + first:start + end]
        last = start + self.memory_size
        if image is not None:
            M[last - end:last - first] = image[::-1]
        return M[last - end:last - first][::-1]

    def memory_byte(self, at, value):
        self.module.M[self.memory + (at if self.program.big_endian else self.memory_size - 1 - at)] = value

    def keep_down(self, image):
        for (struct, path), (most, _) in BELOW.items():
            _, many, first, size = self.records.arrays.get(struct, ("", 1, 0, 1))
            place, what = next(((place, what) for one, place, what in self.records.tables[struct] if one == path), (None, None))
            if place is None:                               # (one of the scratch no function hands to another here)
                continue
            for at in range(first + place - LOW, first + place - LOW + many * size, size):
                if what == "BYTE":
                    image[at] %= most
                else:
                    image[at:at + 2] = ((image[at] << 8 | image[at + 1]) % most).to_bytes(2, "big")

    def started(self, name):
        """(what a run does before anything else, once its memory is there)"""
        records = self.records
        image = self.bytes_at(LOW, HIGH)
        for place in range(LOW, HIGH):                      # (bytes the game has nothing in, but to clear them)
            if place not in self.layout.storages:
                image[place - LOW] = 0
        for number in range(records.count):
            for place in SPARED.get(name, ()):
                image[records.first + number * records.size + place - LOW] = 0
        self.put_cases(image)
        for (struct, at), leads in sorted(self.leads.items()):
            if struct == "object":
                continue
            _, many, first, size = records.arrays.get(struct, ("", 1, 0, 0))
            for number in range(many):
                place = first + number * size + at - LOW
                word = self.legal(image[place] << 8 | image[place + 1], leads, self.links[struct, at], name, number)
                image[place:place + 2] = word.to_bytes(2, "big")
        self.keep_down(image)
        self.cells_legal(image)
        for _, size, at in self.layout.digits_there:        # (a digit is up to 9)
            digits = "".join(str(int(one, 16) % 10) for one in bytes(image[at:at + size]).hex())
            image[at:at + size] = bytes.fromhex(digits)
        for (function, variable), may in STARTS.items():
            if function == name:
                place = CELL_VARIABLES[variable][0] if variable in CELL_VARIABLES else \
                    next(place for path, place, _ in records.tables["game"] if path == variable)
                place -= LOW
                word = image[place] << 8 | image[place + 1]
                image[place:place + 2] = (word & may if isinstance(may, int) else may[0] + word % (may[1] - may[0])).to_bytes(2, "big")
        for number in range(records.count):
            taken, player, start = set(), number in (0, 2, 4, 6), records.first + number * records.size - LOW
            # (of two links over the same bytes a record has one: a player its own)
            for (struct, place), leads in sorted(((key, leads) for key, leads in self.leads.items() if key[0] == "object"),
                                                 key=lambda one: self.links[one[0]].startswith("player.") != player):
                if taken & {place, place + 1}:
                    continue
                taken |= {place, place + 1}
                word = image[start + place] << 8 | image[start + place + 1]
                if self.links[struct, place] == "player.held":
                    # (what a player holds: an object, nothing, or a weapon by its number; their second sprites have it for other things)
                    if player:
                        word = records.legal(word | 0x100) if word & 0x300 or name in HOLDING else word & 0x17 if word & 0x400 else 0
                else:
                    word = self.legal(word, leads, self.links[struct, place], name, number)
                image[start + place:start + place + 2] = word.to_bytes(2, "big")
        self.bytes_at(LOW, HIGH, image)
        if self.own:
            self.module.M[self.colours_at:self.colours_at + COLOURS] = self.bytes_at(0, COLOURS)
            self.unproject(bytes(image))

    def cells_legal(self, image):
        """The numbers of the cells the function names, made those of cells: any but the first, and the cells of a record of one row"""
        for struct in {struct for struct, _ in self.cell_kinds}:
            _, many, first, size = self.records.arrays.get(struct, ("", 1, 0, 0))
            # (the rows the function names of a record that says apart whether it has one: any row, or none, for what the function does
            # with none is seen too. The other kinds of record that have their row at the same place are not this one)
            apart = {place for (path, row_path, place, what), (column, *_) in zip(self.records.cells[struct], self.layout.cells_of[struct])
                     if what == "FLOOR_ROW" and path != row_path and (struct, column) in self.named}
            for number in range(many):
                row = None
                for place in apart:
                    at = first + number * size + place - LOW
                    word = image[at] << 8 | image[at + 1]
                    image[at:at + 2] = cell_number("FLOOR_ROW", word >> 6 & 31, word & 3).to_bytes(2, "big")
                for what in ("FLOOR_ROW", "FLOOR_CELL", "TEXT_CELL"):
                    for _, _, place, kind in self.records.cells[struct] if (struct, what) in self.cell_kinds else ():
                        if kind != what or place in apart:
                            continue
                        at = first + number * size + place - LOW
                        word = image[at] << 8 | image[at + 1]
                        row = word >> 6 & 31 or 1 if row is None or what == "TEXT_CELL" else row
                        image[at:at + 2] = cell_number(what, row if what == "FLOOR_ROW" else word & 63, row).to_bytes(2, "big")

    def offsets_of(self, name):
        return self.layout.module.field("game", name)[0]

    def legal(self, word, leads, path, name, number):
        """The place a link of the run has, by the 16 bits there"""
        records = self.records
        if leads == records.struct:
            nothing = path == NOTHING[name] if name in NOTHING else self.nothing and path != SOMETHING.get(name)
            word = 0 if nothing and word & 3 == 0 else records.legal(word | 0x100)
            if word and path in PLAYERS:
                word = records.first + (word >> 5) % 4 * 2 * records.size
            elif word and name in APART:
                word = records.first + (word // records.size % (records.count // 2) * 2 + 1) * records.size
            return word
        if leads in records.arrays:
            return 0 if self.nothing and word & 0x30 == 0 and leads != "sprite_entry" else records.one_of(leads, word)
        if leads.startswith(OF_DATA):
            kind = leads.removeprefix(OF_DATA)
            try:
                return self.number_of(self.chosen(kind, kind, word * 0x9E3779B1 >> 4)) if word & 7 else 0
            except check_same_c.Astray:                     # (no place of the kind both have)
                return 0
        first, end, step = CELLS.get(path.split(".")[-1], CELLS[""])
        return first + word % (end - first) // step * step

    def run(self, name, seed, start, rounds=check_same_c.ROUNDS):
        self.about(name)
        self.record_given = 0
        M = self.module.M
        M[len(M) - 0x41000:len(M) - 0x40000] = bytes(0x1000)
        result = super().run(name, seed, start, rounds)
        if result is None:
            return result
        log, ended, (bus, memory, *rest) = result
        # (what it leaves by a name both have, where BEFORE may not have written something of its own after; nothing if it stopped on
        # the way)
        (_, before), (_, after) = (one[0].get(name, (set(), {})) for one in self.passed)
        self.looked_at = {at for at in after if before.get(at, set()) <= self.passed[1][1]} if ended[0] == "returned" else set()
        # (nor what one of those it called leaves BEFORE and not AFTER, which says it to nobody: decompiler/scratch.py)
        for called, *_ in log:
            left, still = (one[0].get(called, (set(), {}))[1] for one in self.passed)
            self.looked_at -= left.keys() - still.keys()
        memory = self.but_scratch(self.with_records(memory) if self.own else memory)
        if not self.own:
            for at, (called, said, sum_) in enumerate(log):
                index, which = WHICH.get(called, (0, {}))
                if which:
                    log[at] = called, (*said[:index], which.get(said[index], said[index]), *said[index + 1:]), sum_
            return log, ended, [bus, memory, *rest]
        self.tried[name] = self.tried.get(name, 0) + 1
        if ended[0] == "stopped" and ended[1] in ("follows none", "takes an element its array has not"):
            self.nulls.setdefault(name, Counter())[ended[1]] += 1
            return None
        return log, ended, [bus, memory, *rest]

    # ---- the links to the program's data ----

    def number_of(self, data):
        """The number a field of BEFORE keeps of a pointer to the data: one that says the place in the assets, the same in both"""
        if data == 0:
            return 0
        number = 1 + zlib.crc32(repr(self.made.place(data)).encode()) % 0xFFFF
        self.numbers[number] = data
        return number

    def keep_link(self, field, data):
        return self.number_of(data)

    def kept_link(self, field, number):
        """(a number copied from one field to another leads to the same)"""
        if number and number not in self.numbers:
            raise check_same_c.Astray                       # (the bytes of something else)
        return self.numbers[number] if number else 0

    # ---- the bytes any routine takes ----

    def but_scratch(self, memory):
        """The memory without the bytes of SCRATCH that are not looked at, nor what nobody reads (UNREAD)"""
        kept = bytearray(memory)
        first, end = UNREAD_BY.get(self.name, (0, 0))
        for at in (*(at for at in range(FIRST, LAST + 1) if at not in self.looked_at), *UNREAD,
                   *(OBJECTS + number * 0x60 + at for number in range(33) for at in range(first, end))):
            kept[at if self.program.big_endian else self.memory_size - 1 - at] = 0
        return bytes(kept)

    def left_by(self, name):
        """What the function called leaves there"""
        before, after = (one[0].get(name, (set(), {}))[1] for one in self.passed)
        image = self.bytes_at(FIRST, LAST + 1)
        for at in sorted(before.keys() | after.keys()):
            image[at - FIRST] = self.sample() if at in after else image[at - FIRST] if self.own else 0x5A ^ 0x1D * len(self.log) & 0xFF
        self.bytes_at(FIRST, LAST + 1, image)

    # ---- the state, and the original's bytes ----

    def prepare(self):
        """Where each byte of the state comes from in the original's bytes"""
        records, module = self.records, self.module
        self.known_paths, self.starts, self.where, self.widths = {}, {"game": 0}, {}, {}
        self.groups = []                                    # [(where it starts, its bytes, its storages)]: a record, or some of the variables
        sources, nothing = {}, HIGH - LOW
        fields = {}
        for struct, table in records.tables.items():
            fields[struct] = []
            for path, place, what in table:
                offset, size, _ = module.field(struct, path)
                leads = self.leads_to(struct, path, what) if what in LINKS else None
                self.where[struct, offset], self.widths[struct, offset] = (place, leads), what
                fields[struct].append((path, place, what, leads, offset, size))
        for struct, (array, many, first, size) in records.arrays.items():
            self.starts[struct] = module.field("game", array)[0]
            bytes_ = module.type(struct).size
            for number in range(many):
                at = self.starts[struct] + number * bytes_
                self.groups.append((at, bytes_, struct, first + number * size, fields[struct]))
        own = sorted(fields["game"], key=lambda one: one[4])
        for at in range(0, len(own), 24):
            some = own[at:at + 24]
            self.groups.append((some[0][4], some[-1][4] + some[-1][5] - some[0][4], "game", 0, some))
        self.links_there, self.digits_there = [], []
        for start, _, struct, first, some in self.groups:
            base = start if struct != "game" else 0
            for path, place, what, leads, offset, size in some:
                if what in LINKS:
                    self.links_there.append((base + offset, first + place - LOW, struct, place, leads, path))
                elif what in ("DIGITS", "DIGITS_WORD"):
                    self.digits_there.append((base + offset, size, first + place - LOW))
                elif what == "BYTE":
                    sources[base + offset] = first + place - LOW
                else:
                    high = 0 if self.program.big_endian else 1
                    sources[base + offset + high], sources[base + offset + 1 - high] = first + place - LOW, first + place + 1 - LOW
        # (the cells: {(structure, where the column is): what they are}, and each one there is)
        self.cell_at, self.cells_of, self.cells_there, self.cell_paths = {}, {}, [], {}
        for struct, some in records.cells.items():
            _, many, first, size = records.arrays.get(struct, ("", 1, 0, 0))
            bytes_ = module.type(struct).size if struct != "game" else 0
            for path, row_path, place, what in some:
                column = module.field(struct, path)[0]
                try:
                    row = module.field(struct, row_path)[0]
                except KeyError:                            # (a C from before the record said apart whether there is a row: there the row says it)
                    if what != "FLOOR_ROW":
                        raise
                    row = column
                self.cells_of.setdefault(struct, []).append((column, row, place, what))
                self.cell_at.setdefault((struct, column), []).append(what)
                self.cells_there += [(struct, self.starts[struct] + number * bytes_ + column, self.starts[struct] + number * bytes_ + row,
                                      first + number * size + place, what, column) for number in range(many)]
        self.take = operator.itemgetter(*(sources.get(byte, nothing) for byte in range(self.game_size)))
        self.over = {}
        for struct, some in fields.items():
            some = sorted(some, key=lambda one: one[1])
            for at, field in enumerate(some):
                near = [one for one in some[max(at - 40, 0):at + 40] if one is not field and one[1] < field[1] + WIDTH[field[2]] and
                        field[1] < one[1] + WIDTH[one[2]]]
                self.over[struct, field[4]] = [one[4:6] for one in near]
        self.storages = {}                                  # {a place of the original: [(its first place, what, where it is, its bytes, the key of its name)]}
        for start, _, struct, first, some in self.groups:
            base = start if struct != "game" else 0
            for path, place, what, leads, offset, size in some:
                for byte in range(WIDTH[what]):
                    self.storages.setdefault(first + place + byte, []).append((first + place, what, base + offset, size, (struct, offset)))
        for struct, column, _, place, what, key in self.cells_there:
            for byte in range(1 if what == "FLOOR_BYTE" else 2):
                self.storages.setdefault(place + byte, []).append((place, "CELL", column, 1, (struct, key)))
        self.weapon = module.field("object", "player.weapon")[0]
        self.low = [(self.starts[struct] + number * module.type(struct).size + module.field(struct, path)[0], first + number * size + place)
                    for struct, path, place in self.records.low for _, many, first, size in [self.records.arrays[struct]] for number in range(many)]

    def leads_to(self, struct, path, what):
        """What a link leads to: a structure, the type of a value, or a kind of record of the program's data"""
        type_ = self.module.type(struct)
        for part in re.findall(r"\w+|\[\d+\]", path):
            type_ = type_.to if part[0] == "[" else type_.fields[part][1]
        return self.led_to(type_, what)

    @staticmethod
    def led_to(type_, what="LINK"):
        to = type_.to
        if what == "DATA_LINK":
            return OF_DATA + (to.name.removeprefix("struct ") if to.kind == "struct" else {1: "u8", 2: "u16"}[to.size])
        return to.name.removeprefix("struct ") if to.kind == "struct" else "value"

    def unproject(self, image):
        M, order = self.module.M, self.module.order
        made = bytearray(self.take(image + b"\0"))
        for offset, at, struct, place, leads, path in self.links_there:
            leads = self.leads.get((struct, place), leads)
            word = image[at] << 8 | image[at + 1]
            if path == "player.held" and (struct, place) in self.links and word < 0x100:
                word = 0
            made[offset:offset + 4] = self.link(word, leads).to_bytes(4, order)
        for offset, size, at in self.digits_there:
            made[offset:offset + size] = from_digits(int.from_bytes(image[at:at + size], "big")).to_bytes(size, order)
        for _, column, row, place, what, _ in sorted(self.cells, key=lambda one: one[4] == "FLOOR_BYTE"):
            at = place - LOW
            word = image[at] if what == "FLOOR_BYTE" else image[at] << 8 | image[at + 1]
            if what == "FLOOR_BYTE":
                made[column] = word - made[row] * 64 & 0xFF
            elif what == "FLOOR_ROW":
                made[row] = 0x4000 <= word < 0x4800        # (whether there is one, where the record says it apart)
                made[column] = word >> 6 & 31
            else:
                made[column], made[row] = word & 63, word >> 6 & 31
        if ("object", 0x3F) in self.links:                  # (an object is held, or a weapon)
            first, size = self.records.first - LOW, self.records.size
            for number in range(self.records.count):
                if image[first + number * size + 0x3F]:
                    made[self.starts["object"] + number * self.bytes + self.weapon] = 0
        M[self.game:self.game + len(made)] = made
        self.poked = set()
        self.start_image, self.start_state = image, bytes(made)

    def link(self, word, leads):
        """A link of the state by its 16 bits. (One the function does not know is no record's place here, but it is there to be cleared)"""
        if word == 0:
            return 0
        if leads == "value":
            found = [one for one in self.storages.get(word, ()) if one[0] == word and one[1] == "BYTE"]
            return self.game + found[0][2] if found else NOWHERE
        if leads.startswith(OF_DATA):
            return self.numbers.get(word, NOWHERE)
        _, many, first, size = self.records.arrays[leads]
        return self.pointer(word, leads) if first <= word < first + many * size and (word - first) % size == 0 else NOWHERE

    def projected(self):
        """The original's bytes of the state as it is"""
        M = self.module.M
        now = bytes(M[self.game:self.game + self.game_size])
        if now == self.start_state:
            return self.start_image
        image, before, changed = bytearray(self.start_image), self.start_state, []
        for start, bytes_, struct, first, some in self.groups:
            if now[start:start + bytes_] == before[start:start + bytes_]:
                continue
            base = start if struct != "game" else 0
            for path, place, what, leads, offset, size in some:
                at = base + offset
                if now[at:at + size] != before[at:at + size]:
                    value = int.from_bytes(now[at:at + size], self.module.order)
                    # (one cleared with others, over bytes that another says what they are)
                    if value == 0 and (struct, offset) not in self.named and at not in self.poked and any(
                            now[base + one:base + one + many] == before[base + one:base + one + many] and any(before[base + one:base + one + many])
                            for one, many in self.over[struct, offset]):
                        continue
                    if what == "LINK":
                        # (a record that is not of the state is nobody's, as the projection has it)
                        value = self.address(value, 1) if self.game <= value < self.game + self.game_size or self.colours_at <= value < self.colours_at + COLOURS else 0
                    elif what == "DATA_LINK":
                        value = self.number_of(value)
                    elif what in ("DIGITS", "DIGITS_WORD"):
                        value = in_digits(value)
                    changed.append((value != 0, WIDTH[what], what in LINKS, first + place, value))
        for at, place in self.low:
            if any(now[at:at + 4]):
                link = int.from_bytes(now[at:at + 4], self.module.order)
                value = self.start_image[place - LOW] if link == NOWHERE else self.number_of(link) & 0xFF
                changed.append((True, 0, False, place, value))   # (no byte: what a field of a byte has goes over it)
        for _, column, row, place, what, _ in self.cells:
            value = cell_number(what, now[column], now[row], place)
            if (now[column], now[row]) != (before[column], before[row]) and value != cell_number(what, before[column], before[row], place):
                changed.append((value != 0, 1 if what == "FLOOR_BYTE" else 2, False, place, value))
        for _, width, _, place, value in sorted(changed):
            width = width or 1
            image[place - LOW:place - LOW + width] = (value & (1 << 8 * width) - 1).to_bytes(width, "big")
        return bytes(image)

    def with_records(self, memory):
        """The memory with the tiles' colours and the state where the original has them"""
        image, colours = self.projected(), bytes(self.module.M[self.colours_at:self.colours_at + COLOURS])
        if self.program.big_endian:
            return colours + memory[COLOURS:LOW] + image + memory[HIGH:]
        return memory[:self.memory_size - HIGH] + image[::-1] + memory[self.memory_size - LOW:self.memory_size - COLOURS] + colours[::-1]

    def seen(self):
        M, (start, size) = self.module.M, self.screen
        memory = bytes(M[self.memory:self.memory + self.memory_size])
        if self.own:
            memory = self.with_records(memory)
        return check_same_c.zlib.crc32(self.but_scratch(memory), check_same_c.zlib.crc32(M[start:start + size], self.bus))

    def address(self, pointer, size):
        if self.own and self.game <= pointer <= self.game + self.game_size:
            at = pointer - self.game
            for struct, (_, many, first, bytes_) in self.records.arrays.items():
                number, inside = divmod(at - self.starts[struct], self.module.type(struct).size)
                if 0 <= number < many or number == many and inside == 0 and at not in self.by_offset():
                    if inside == 0:
                        return first + number * bytes_
                    return first + number * bytes_ + self.where.get((struct, inside), (0,))[0]
            return self.by_offset().get(at, NOWHERE)
        if self.own and self.colours_at <= pointer < self.colours_at + COLOURS:
            return pointer - self.colours_at
        address = super().address(pointer, size)
        return 0 if size == self.bytes and pointer and address < 0x100 else address

    def by_offset(self):
        if not hasattr(self, "variable_at"):
            self.variable_at = {at: place for (struct, at), (place, _) in self.where.items() if struct == "game"}
        return self.variable_at

    def answer(self, name, type_):
        """(what a call leaves changed: the bytes among the state's go to each storage that has them, but for a link)"""
        plain = super().answer(name, type_)

        def called(*given):
            if name in self.inside:
                return plain(*given)
            if self.own:
                self.bytes_at(LOW, HIGH, bytearray(self.projected()))
            before = bytes(self.bytes_at(LOW, HIGH))
            self.null = "return NULL" in self.old_texts.get(name, "")
            self.looked_at = self.passed[1][0].get(name, (set(),))[0]
            value = plain(*given)
            value = ANSWERS[name](given, value) if name in ANSWERS else value
            self.null = False
            held = self.bytes_at(LOW, HIGH)
            held[FIRST - LOW:LAST + 1 - LOW] = before[FIRST - LOW:LAST + 1 - LOW]
            self.bytes_at(LOW, HIGH, held)
            self.left_by(name)
            now = self.bytes_at(LOW, HIGH)
            self.keep_down(now)
            for at in [at for at, (a, b) in enumerate(zip(before, now)) if a != b]:
                if LOW + at not in self.layout.storages or self.is_link(LOW + at):
                    now[at] = before[at]
                elif self.own:
                    self.poke(LOW + at, now)
            if not self.own:
                self.bytes_at(LOW, HIGH, now)
            return value
        return called

    def is_link(self, place):
        """Whether a byte of the original's is of a link the function knows, or of nothing but a link"""
        there = self.layout.storages.get(place, ())
        return all(one[1] in LINKS for one in there) or any(one[1] in LINKS and one[4] in self.named for one in there)

    def poke(self, place, now):
        there = [one for one in self.storages[place] if one[1] not in LINKS]
        M = self.module.M
        # (those the function has a name for, where it has: another width of the same bytes is another kind's)
        mine = [one for one in there if one[4] in self.named] or sorted(there, key=lambda one: one[3])[:1]
        for first, what, at, size, _ in there:
            if at not in self.poked and at not in [one[2] for one in mine]:
                continue
            whole = now[first - LOW:first - LOW + WIDTH[what]]
            if what in ("DIGITS", "DIGITS_WORD"):
                whole = from_digits(int.from_bytes(whole, "big")).to_bytes(WIDTH[what], "big")
            M[self.game + at:self.game + at + WIDTH[what]] = whole if self.program.big_endian else whole[::-1]
            self.poked.add(at)


def by_place(old, new):
    """Whether one of two versions of a function has the place of a value where the other has a pointer to it"""
    def said(head):
        head = re.match(r"(?:static )?([\w ]+?\**)\s*(\w+)\((.*)\)$", head)
        return [head[1], *head[3].split(", ")]
    old, new = said(old), said(new)
    pointed = [[bool(re.match(r"(?:const )?(?:struct (?:byte_variable|word_variable|bcd_word|floor_cell|floor_map_cell|map_offset)|u?int\d+_t) \*", one))
                for one in some] for some in (old, new)]
    return len(old) == len(new) and any(a != b or a and "struct" in x + y for a, b, x, y in zip(*pointed, old, new))


def main():
    share, of = 1, 1
    if "--share" in sys.argv:
        at = sys.argv.index("--share")
        share, of = map(int, sys.argv[at + 1].split("/"))
        del sys.argv[at:at + 2]
    folders = [Path(one).resolve() for one in sys.argv[1:3]]
    records, made = copies(*folders)
    sys.argv[1:3] = [str(one) for one in made]
    Version.records = records
    names = scratch_names(made[0])
    if "--part" not in sys.argv:
        (made[1] / "passed.pickle").write_bytes(pickle.dumps([passed(one, names) for one in made]))
    Version.passed = pickle.loads((made[1] / "passed.pickle").read_bytes())
    Version.old_texts, Version.new_texts = (check_same_c.functions_of(one) for one in made)
    header = (made[1] / "ram.h").read_text(encoding="ascii")
    Version.inlines = {found[1]: found[0] for found in re.finditer(r"^static inline [^\n;]*?(\w+)\([^\n]*\)\n\{\n.*?^\}", header, re.S | re.M)}
    Version.constants = {found[1]: int(found[2], 0) for found in re.finditer(r"^\t([A-Z]\w+) = (-?(?:0x[0-9A-Fa-f]+|\d+)),", header, re.M)}
    check_same_c.Version, check_same_c.__file__ = Version, __file__
    heads = [{name: text.split("\n", 1)[0] for name, text in texts.items()} for texts in (Version.old_texts, Version.new_texts)]
    other_heads = {name for name in heads[0] if heads[1].get(name) != heads[0][name]} | NOBODYS
    within = {name for name in other_heads if name in heads[0] and name in heads[1] and by_place(heads[0][name], heads[1][name])}
    if "--only" not in sys.argv:
        texts = Version.new_texts
        sys.argv += ["--only", *sorted(name for name, text in Version.old_texts.items() if texts.get(name) != text and
                                       name not in NOT_COMPARED and name not in within)[share - 1::of]]
        print(f"within the functions that call them alone: {', '.join(sorted(within)) or 'none'}")
    inside = check_same_c.run_inside
    check_same_c.run_inside = lambda name, own, known: inside(name, own, known - other_heads)
    try:
        ended = check_same_c.main()
        for why in ("follows none", "takes an element its array has not"):
            found = {name: runs[why] for name, runs in Version.nulls.items() if runs[why]}
            if found:
                print(f"{sum(found.values())} runs of {len(found)} functions left out, AFTER {why}: "
                      + ", ".join(f"{name} {many}" for name, many in sorted(found.items(), key=lambda one: -one[1])[:12]))
        always = [name for name, runs in sorted(Version.nulls.items()) if sum(runs.values()) == Version.tried[name]]
        if always:
            print(f"nothing compared, every run left out: {', '.join(always)}")
        return ended
    finally:
        if "--part" not in sys.argv:
            for one in made:
                shutil.rmtree(one, ignore_errors=True)


if __name__ == "__main__":
    sys.exit(main())
