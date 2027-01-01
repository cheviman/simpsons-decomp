"""
Name:        check_shared_bytes.py
Description: looks for what the original keeps at the same bytes by two names, and the C apart, where one can be written and the other
             read: of an object, of a record, and of the state's variables
Version:     0.2.0
Created:     31-12-2026
Modified:    31-12-2026
Author:      Sebastian Toyos

decompiler/native.py stops where one kind of object has two fields of its own over the same bytes. It does not see a kind's field over
one that every kind has (stage 8's boss keeps its random number where an enemy has its target, and it looks for a target), nor what one
move of an enemy keeps over what another kept. If the game goes by one after it has written the other, the C goes another way than the
original; if it does not, the projection (runtime/src/projection.c) still says the wrong one of the two. Of an object, four things are
looked at:

- What each function reaches through an object it is handed, itself and by the functions it hands it to: two fields over the same bytes,
  in two storages. It is right if one function writes both (it clears one, or takes it over), or if SETTLED says why.
- The same for an object that becomes one of another kind without being cleared (BECOMES).
- What the enemies' loop reads of every enemy: a kind with something of its own there has to give the loop its byte.
- The parent that whoever puts a child in gives it: the kinds put in so, by the program's data, with something of their own there.

Of the other records (RECORDS), whose slots are taken again without being cleared: the function that starts one of a kind has to clear
all that the other kinds have over the bytes this one writes.

Of the variables of struct game, each pair over the same bytes:

- Two that are of different steps of the game are right if each of those steps clears both in its first phase. Any other pair has to be
  in VARIABLES, with why, and with the functions that write both.
- Of the bytes any routine takes for what it is doing (tools/plain_rules/scratch.py), what each reading finds, over every way through
  the program (decompiler/scratch.py: Passing): one that finds what was written by another name has to be in FOUND.

Of what the comparison leaves out because nobody reads it (runtime/include/game/state.h, by left_out.py): that no storage of the game is
over the variables' bytes; and, of an object of each type it names, that nothing its handler reaches reads a field over them, or
makes the object one of another type; and that no function reads a field that every kind has there of an object it was not handed.

It follows names, not values. An object in a variable of the function's own (looked up, or another's link) is not followed.

Usage: python tools/check_shared_bytes.py [OUT] [--data FOLDER]
  OUT       the C to look at (src by default)
  --data    the program's data as text (assets/data by default)
"""
import argparse
import re
import sys
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path[:0] = [str(ROOT / "tools"), str(ROOT / "tools/core")]
LOOPS = {0: "run_enemies", 1: "run_list_1_objects", 2: "run_child_objects", 3: "run_stage_event"}      # (by the list of a child's record)
# {the function that makes an object one of another kind: the handler that runs it from then on}
BECOMES = {"enemy_start_as_type": "enemy_goon_run", "bird_item_land": "throwable_update", "cemetery_obstacle_food_fall": "food_update",
           "shaken_object_land": "throwable_update"}
WANDER = 11                                                 # (ENEMY_WANDER, a move of the enemies)
# {(a field, who writes it): why what it leaves is never beside what the other field left, or the other goes over all of it}
SETTLED = {
    ("enemy_wander.wander_direction", "enemy_wander_start"): "no enemy's behaviour has the move (looked at in the data)",
    ("enemy_wander.wander_direction", "enemy_wander_turn"): "the same",
    ("goon_delayed.direction", "goon_delayed_set_up"): "the first an object does; the speeds of its moves come after, and none is 0",
    ("goon_delayed.speed", "goon_delayed_set_up"): "the same",
    ("fat_goon_delayed.direction", "fat_goon_delayed_start"): "the same",
    ("fat_goon_delayed.speed", "fat_goon_delayed_start"): "the same",
    ("ghost_on_rope.stage_x", "ghost_on_rope_setup"): "a ghost has no behaviour until it becomes a goon, and that goes over all of it",
    ("entrance_pending", "story_actor_start_script"): "it writes 0 where it has just cleared the children",
    ("entrance_pending", "clear_object_kind_fields"): "it clears the children too: it writes 0 in all that is of an object's kind",
}
# (a player has one or the other in hand: native.py, EITHER)
EITHER = {frozenset(("player.held", "player.weapon"))}
# {a record whose slots are taken again without being cleared: (who starts one of a kind, who runs each by its kind)}
RECORDS = {"palette_job": ("start_palette_job", "run_palette_jobs")}
# {a record that is of no kind, with two names over the same bytes: why one is never read where the other was set}
TURNS = {"player_counters": "the frames of the game over are counted from 0 once the seconds of the countdown are 0, and both are 0 when the player joins again"}
# {a field that one of a kind takes as the last in its slot left it: why}
AS_LEFT = {"fade.range": "a fade goes on from the range the last one was at, and an effect's repeats are the same byte and storage"}
CAR = "the car is put there by the end of stage 1 alone (ALONE), which goes by none of the other, and stage 2 clears them"
BONUS_TIME = ("a scene's time and the attract's waits are of different modes: attract_start_game clears them all, a scene's time is set before it is "
              "counted, and what a skipped bonus leaves of it goes to the waits' names when the game ends")
PORTRAITS_TIME = "attract_start_game clears them all, and the portraits, which come next, leave step_timer at 0"
EEPROM = "nobody goes by the settings 16 to 18, and once loaded they are the EEPROM's three"
# {(two variables): (why what one has is never taken for the other's, the functions that write both)}
VARIABLES = {
    ("stage_kept_object", "stage_8_boss_bomb_random"): (
        "the door of stage 8 opens before its boss starts, and nobody asks for the kept object until Mr. Burns is the one",
        ("stage_8_boss_start", "story_actor_remove")),
    ("stage_8_door_order", "stage_kept_object_2"): (
        "the wait is of stage 8's opening, and the robot that is kept there comes after it", ("story_actor_remove",)),
    ("scene_substate", "police_car_part_1"): (CAR, ()),
    ("police_car_part_1", "scene_countdown"): (CAR, ()),
    ("police_car_part_1", "scene_wait"): (CAR, ()),
    ("scene_countdown", "scene_wait"): ("stage 6's closing scene counts one down to 0 before it sets the other", ()),
    ("page_wait", "scene_timer"): (BONUS_TIME, ("attract_start_game", "end_game")),
    ("scene_timer", "step_wait"): (BONUS_TIME, ("attract_start_game", "end_game")),
    ("scene_timer", "step_timer"): (PORTRAITS_TIME, ("attract_start_game",)),
    ("step_wait", "step_timer"): (PORTRAITS_TIME, ("attract_start_game",)),
    ("settings", "eeprom_address"): (EEPROM, ()),
    ("settings", "eeprom_data"): (EEPROM, ("eeprom_load_settings",)),
    ("settings", "eeprom_read_data"): (EEPROM, ()),
}
# {a variable: the one function that writes it, of one step, where nobody goes by the variables VARIABLES has it with}
ALONE = {"police_car_part_1": "stage_1_end_put_police_car"}
# {a variable of the pairs of VARIABLES: the functions that go by it, which is all that was looked at to say why}
USERS = {
    "stage_8_boss_bomb_random": "clear_stage_run_variables stage_8_boss_bomb_fly stage_8_boss_bomb_throw stage_8_boss_start story_actor_remove",
    "stage_8_door_order": "clear_stage_run_variables stage_8_events story_actor_remove set_named",
    "scene_countdown": "clear_scene_variables bonus_1_contest_ready bonus_1_contest_set_up stage_6_end_effect stage_6_end_start story_1 story_1_end story_1_finish "
                       "story_1_last_view story_1_redraw story_1_rise_coast story_1_set_up_street story_1_street",
    "scene_timer": "attract_start_game bonus_1_draw bonus_1_intro_phase bonus_2_draw bonus_2_intro_phase bonus_2_wait end_game game_over_show "
                   "game_over_wait",
    "step_timer": "attract_start_game portraits_end portraits_run portraits_start portraits_wait",
    "settings": "apply_settings eeprom_load_settings",
}
# {(the name read, the function that reads it): (the names it may find there, why it is right, the function that writes both)}
FOUND = {
    ("results_places", "bonus_1_finish"): (
        ("bonus_portrait_player", "portrait_animation"), "bonus_results reads the four places before it says that it is done", None),
    ("layer_move_y", "draw_tile_picture"): (
        ("new_high_score_points", "new_high_score_player"), "who joins writes the byte that is looked at by both names", "player_join"),
    ("layer_move_y", "draw_tile_picture "): (
        ("chain_pieces_left",), "the chain is of the dream's boss, and the picture of stage 3's forest", None),
}
ONE_BYTE = ("DIGITS", "BYTE", "FLOOR_BYTE", "DATA_LINK_LOW")
WIDTHS = {"uint8_t": 1, "int8_t": 1, "bool": 1, "uint16_t": 2, "int16_t": 2}


class SharedError(Exception):
    pass


class Fields:
    """The fields of a record of kinds that have a place in the original: 'at' {name: (first byte, end, what it is)}, 'storage' {name:
    where the C has it}"""

    def __init__(self, folder, struct="object"):
        self.struct = struct
        ram = re.sub(r"[ \t]*/\*.*?\*/", "", (folder / "ram.h").read_text(encoding="ascii"), flags=re.S)
        ram = "\n".join(line for line in ram.split("\n") if line.strip())    # (the members' lines, without what they say)
        body = re.search(rf"^struct {struct}\n\{{\n(.*?)^\}};", ram, re.S | re.M)
        union = body and re.search(r"^\tunion\n\t\{\n(.*?)^\t\};", body[1], re.S | re.M)
        if union is None:
            raise SharedError(f"ram.h: struct {struct} has no kinds")
        self.storage = {}
        for view in re.finditer(r"^\t\tstruct\n\t\t\{\n(.*?)^\t\t\}( \w+)?;", union[1], re.S | re.M):
            at, prefix = 0, f"{view[2].strip()}." if view[2] else ""
            for line in view[1].strip().split("\n"):
                kind, pointer, name, count = re.match(r"\t*(.*?)(\*?)(\w+)(?:\[(\d+)\])?;", line).groups()
                size = 8 if pointer else WIDTHS[kind.strip()]
                at = (at + size - 1) // size * size
                if not name.startswith("pad_"):
                    self.storage[prefix + name] = at
                at += size * int(count or 1)
        places = {}
        for name, first, end, what in rows_of(folder)[struct]:
            places[name] = (first, end, what)
        by_storage = {self.storage[name]: said for name, said in places.items() if name in self.storage}
        self.at = {**places, **{name: by_storage[offset] for name, offset in self.storage.items() if offset in by_storage}}

    def shared(self, one, other):
        """Whether two fields are over the same bytes of the original and apart in the C"""
        first, second = self.at[one], self.at[other]
        return first != second and first[0] < second[1] and second[0] < first[1]


def rows_of(folder):
    """{structure: [(field, first byte, end, what it is)]} of state_places.c; "game": the variables"""
    found = defaultdict(list)
    from check_c_types import without_nobodys
    for struct, name, place, what, count in re.findall(r"\{ offsetof\(struct (\w+), ([\w.]+)\), 0x(\w+), STATE_(\w+), (\d+)",
                                                       without_nobodys((folder / "state_places.c").read_text(encoding="ascii"))[0]):
        first = int(place, 16)
        found[struct].append((name, first, first + (1 if what in ONE_BYTE else 2) * int(count), what))
    return found


def over_each_other(rows):
    rows = sorted(rows, key=lambda one: one[1:3])
    return [(one[0], other[0]) for at, one in enumerate(rows) for other in rows[at + 1:] if one[1] < other[2] and other[1] < one[2]]


class Function:
    """What a function does with the objects it is handed: 'touches' and 'writes' {parameter's number: {field}} ('reads', those it does not only write), 'hands' {parameter's
    number: {(function, its parameter's number)}}"""

    def __init__(self, name, parameters, body, fields, functions):
        self.name, self.body = name, body
        self.parameters = [re.search(r"(\w+)$", one.strip())[1] if f"struct {fields.struct} *" in one else None for one in parameters.split(",")] \
            if parameters != "void" else []
        self.touches, self.writes, self.reads, self.hands = {}, {}, {}, {}
        for number, parameter in enumerate(self.parameters):
            if parameter is None:
                continue
            names = {parameter, *re.findall(rf"struct {fields.struct} \*(\w+) = {parameter};", body)}
            touched, written, read, handed = set(), set(), set(), set()
            for found in re.finditer(rf"(\+\+|--)?\b(?:{'|'.join(names)})->([a-z]\w*)(\.\w+)?(\[[^\]]*\])?( [-+|&^*]?= |\+\+|--)?", body):
                path = found[2] + (found[3] or "")
                path = path if path in fields.at else found[2]
                if path in fields.at:
                    touched.add(path)
                    if found[1] or found[5]:
                        written.add(path)
                    if found[5] != " = ":
                        read.add(path)
            for call in re.finditer(r"\b(\w+)\(", body):
                if call[1] in functions:
                    handed |= {(call[1], at) for at, one in enumerate(arguments(body, call.end())) if one in names}
            self.touches[number], self.writes[number], self.reads[number], self.hands[number] = touched, written, read, handed


def arguments(text, start):
    depth, found, first = 1, [], start
    for at in range(start, len(text)):
        if text[at] in "([":
            depth += 1
        elif text[at] in ")]":
            depth -= 1
            if depth == 0:
                return [*found, text[first:at].strip()]
        elif text[at] == "," and depth == 1:
            found.append(text[first:at].strip())
            first = at + 1
    return found


def texts_of(folder):
    """{function: (its parameters, its body)}, but for the board's and the sound's"""
    texts = {}
    for path in sorted(folder.rglob("*.c")):
        if not {"board", "sound"} & set(path.relative_to(folder).parts):
            text = re.sub(r"/\*.*?\*/", "", path.read_text(encoding="ascii"), flags=re.S)
            for found in re.finditer(r"^(?:\w[\w* ]*?)\b(\w+)\(([^;\n]*)\)\n\{\n(.*?)^\}", text, re.S | re.M):
                texts[found[1]] = found[2], found[3]
    return texts


def functions_of(folder, fields):
    texts = texts_of(folder)
    return {name: Function(name, *said, fields, texts) for name, said in texts.items()}


class Reach:
    """{(function, parameter's number): {field: ({who touches it}, {who writes it})}}, with all it hands the object to"""

    def __init__(self, functions):
        self.functions, self.known = functions, {}

    def closure(self, start):
        seen, left = set(), [start]
        while left:
            one = left.pop()
            if one not in seen and one[1] in self.functions[one[0]].touches:
                seen.add(one)
                left += self.functions[one[0]].hands[one[1]]
        return seen

    def of(self, *starts):
        if starts not in self.known:
            found = self.known[starts] = defaultdict(lambda: (set(), set()))
            for name, number in set().union(*map(self.closure, starts)):
                function = self.functions[name]
                for path in function.touches[number]:
                    found[path][0].add(name)
                for path in function.writes[number]:
                    found[path][1].add(name)
        return self.known[starts]


def constants(folder):
    text = (folder / "ram.h").read_text(encoding="ascii")
    found = {name: int(value, 0) for name, value in re.findall(r"^\t(\w+) = (-?(?:0x[0-9A-Fa-f]+|\d+)),?", text, re.M)}
    return {**found, **{name: int(value, 0) for name, value in re.findall(r"^#define (\w+)\s+\(?(-?(?:0x[0-9A-Fa-f]+|\d+))\)?", text, re.M)}}


def handlers_of(functions, numbers):
    """{(which list, the type): (its handler, the lines of its case)}"""
    found = {}
    for number, loop in LOOPS.items():
        types, lines = [], []
        for line in functions[loop].body.split("\n") if loop in functions else ():
            case = re.match(r"\t+case ([\w-]+):", line)
            if case:
                types, lines = types + [numbers.get(case[1], case[1])], []
            elif "break;" in line:
                call = next((one[1] for one in (re.match(r"\t+(\w+)\(object\b", some) for some in lines) if one and one[1] in functions), None)
                found.update({(number, int(one) & 0x7F if str(one).lstrip("-").isdigit() else one): (call, "\n".join(lines)) for one in types if call})
                types, lines = [], []
            else:
                lines.append(line)
    return found


def bytes_of(data, kind):
    """{name: its bytes} of the program's data of a kind, as text"""
    text = (data / "objects.txt").read_text(encoding="utf-8")
    return {found[1]: bytes.fromhex("".join(re.findall(r"u8 (.*)", found[2])).replace(" ", ""))
            for found in re.finditer(rf"^\[(\w+)\] {kind}\n((?:u8 .*\n)+)", text, re.M)}


def pairs_of(fields, reached):
    names = sorted(reached)
    return [(one, other) for at, one in enumerate(names) for other in names[at + 1:] if fields.shared(one, other)]


def unsettled(pair, reached, functions, fields):
    """Who writes the two fields of a pair and nobody has settled: [(who has to do with the one, with the other)]"""
    if frozenset(pair) in EITHER:
        return []
    one, other = pair

    def writers(field):                                     # (by any of the names its storage has)
        return set().union(*(said[1] for name, said in reached.items() if fields.storage.get(name, name) == fields.storage.get(field, field)))
    both = writers(one) & writers(other)
    left = []
    for a in reached[one][1] or reached[one][0]:
        for b in reached[other][1] or reached[other][0]:
            if a in both or b in both or (one, a) in SETTLED or (other, b) in SETTLED:
                continue
            # (whoever hands the object to the one that writes, and then clears it)
            if any(a in {name for start in functions[own].hands.values() for name, _ in start} or
                   b in {name for start in functions[own].hands.values() for name, _ in start} for own in both):
                continue
            left.append((a, b))
    return left


def check(folder, data):
    """[(what is wrong)], and what it looked at in words"""
    fields = Fields(folder)
    functions = functions_of(folder, fields)
    reach, handlers = Reach(functions), handlers_of(functions, constants(folder))
    wrong, looked = {}, 0
    starts = [((name, number),) for name, function in functions.items() for number in function.touches]
    for start in list(starts):
        for change, then in BECOMES.items():
            if then in functions and any(name == change for name, _ in reach.closure(start[0])):
                starts.append((start[0], (then, 0)))
    met = set()
    for start in starts:
        reached = reach.of(*start)
        for pair in pairs_of(fields, reached):
            looked += 1
            met.add(pair)
            for writers in unsettled(pair, reached, functions, fields):
                wrong.setdefault((pair, writers), start[0][0])
    problems = [f"{fields.at[one][0]:02X} {one} ({a}) and {fields.at[other][0]:02X} {other} ({b}): both of the object of {where}"
                for ((one, other), (a, b)), where in sorted(wrong.items())]
    # the enemies' loop
    read = [path for path in fields.at if re.search(rf"^\t\t\tif \(!?object->{path}\b", functions[LOOPS[0]].body, re.M)]
    kinds = 0
    for (number, kind), (handler, case) in sorted(handlers.items(), key=str):
        reached = reach.of((handler, 0))
        if number == 0:
            kinds += 1
            for path in read:
                over = sorted(own for own in reached if "." in own and fields.shared(own, path))
                if over and f"object->{path} = " not in case:
                    problems.append(f"{fields.at[path][0]:02X} {path}, which {LOOPS[0]} goes by: {handler} has {', '.join(over)} there")
    # the children
    children, parent = 0, "parent"
    for name, said in sorted(bytes_of(data, "child object").items()):
        for at in range(0, len(said) - 7, 8):
            children += 1
            handler = handlers.get((said[at + 5], said[at + 7] & 0x7F), (None,))[0]
            if handler is None:
                continue
            reached = reach.of((handler, 0))
            for own in sorted(reached):
                if "." in own and fields.shared(own, parent):
                    cleared = any(re.search(rf"\b(\w+)->{parent} = NULL;\s+\1->{re.escape(own)} = ", one.body) for one in functions.values())
                    after = fields.at[own][0] > fields.at[parent][0]            # (a link after it goes over its low byte, and what is before says the high one)
                    if not cleared and not after:
                        problems.append(f"{fields.at[parent][0]:02X} {parent}, which {name} gives it: {handler} has {own} there")
    moves = 0
    for name, said in sorted(bytes_of(data, "enemy behaviour").items()):
        moves += 1
        if WANDER in {said[row * 8 + one] for row in range(5) for one in range(4)}:
            problems.append(f"{name} has the move {WANDER}, and SETTLED says none has")
    if not (looked and kinds and children and moves and read):
        raise SharedError(f"nothing to look at: {looked} pairs, {kinds} kinds of enemy, {children} children, {moves} behaviours, the loop reads {read}")
    return problems, (f"{len(functions)} functions, {len(starts)} objects handed; {len(met)} pairs of fields over the same bytes met on one object; "
                      f"{kinds} kinds in the enemies' loop, by {len(read)} fields; {children} children of the data; {moves} behaviours")


# ---- the other records ----

def written(text, record):
    """The fields of a record a text writes, by the record's name in it"""
    return {found[1] for found in re.finditer(rf"\b{record}->([a-z][\w.]*)(?:\[[^\]]*\])?(?: [-+|&^]?= | <<= | >>= |\+\+|--)", text)} | {
        found[1] for found in re.finditer(rf"(?:\+\+|--){record}->([a-z][\w.]*)", text)}


def kinds_of(body, parameter, functions):
    """{a kind: what the function that starts one writes of the slot in the case of the kind}, with what it calls for it"""
    found, kinds, lines = {}, [], []
    for line in body.split("\n"):
        case = re.match(r"\t+case (\w+):", line)
        if case:
            kinds, lines = (kinds if not lines else []) + [case[1]], []
        elif re.match(r"\t+break;", line):
            text = "\n".join(lines)
            for call in re.finditer(rf"\b(\w+)\({parameter}\)", text):
                text += "\n" + re.sub(rf"\b{functions[call[1]][0]}\b", parameter, functions[call[1]][1])
            found.update(dict.fromkeys(kinds, written(text, parameter)))
            kinds, lines = [], []
        else:
            lines.append(line)
    return found


def check_records(folder, texts):
    """The records but the objects: [(what is wrong)], how many pairs, of how many kinds"""
    problems, pairs, looked = [], 0, 0
    inline = {found[1]: (re.search(r"(\w+)(?:,|$)", found[2])[1], found[3]) for found in re.finditer(
        r"^static inline [\w* ]*?(\w+)\(([^\n]*)\)\n\{\n(.*?)^\}", re.sub(r"/\*.*?\*/", "", (folder / "ram.h").read_text(encoding="ascii"), flags=re.S), re.S | re.M)}
    for struct, rows in sorted(rows_of(folder).items()):
        over = over_each_other(rows)
        if struct in ("game", "object") or not over:
            continue
        pairs += len(over)
        if struct in TURNS:
            continue
        if struct not in RECORDS or RECORDS[struct][0] not in inline:
            problems.append(f"struct {struct}: {', '.join(' / '.join(one) for one in over)}: over the same bytes, and no function starts one of a kind")
            continue
        start, run = RECORDS[struct]
        fields = Fields(folder, struct)
        parameter, body = inline[start]
        cleared = kinds_of(body, parameter, inline)
        functions = {name: Function(name, *said, fields, texts) for name, said in texts.items()}
        reach = Reach(functions)
        handlers = {case: call[1] for case, call in ((case, re.search(rf"\bcase {case}:\n(?:\t+case \w+:\n)*\t+(\w+)\(", texts[run][1])) for case in cleared) if call}
        if set(handlers) != set(cleared) or not cleared:
            raise SharedError(f"{start} has the kinds {sorted(cleared)}, and {run} the handlers of {sorted(handlers)}")
        starters = defaultdict(set)
        for name, (_, text) in texts.items():
            for call in re.finditer(rf"\b{start}\((\w+), ([^;]+)\);", text):
                for kind in [call[2]] if call[2] in cleared else cleared:
                    starters[kind].add((name, call[1]))
        named = {name.partition(" ")[0] for name in fields.at}
        for kind, handler in sorted(handlers.items()):
            looked += 1
            exact = [one for one in starters[kind] if f"{start}({one[1]}, {kind})" in texts[one[0]][1]]
            own = {one for name, slot in exact or starters[kind] for one in written(texts[name][1], slot)} - {"kind"}
            reached = reach.of((handler, 0))
            own |= {name for name, (_, writers) in reached.items() if writers} - {"kind"}
            if not own or not own <= named:
                raise SharedError(f"{struct}: {kind}: writes {sorted(own)}")
            for other in sorted(set(fields.at) - {"kind"}):
                over_it = [one for one in sorted(own) if fields.shared(one, other) and fields.storage[one] != fields.storage[other]]
                gone = {fields.storage[name] for name in cleared[kind]}
                if over_it and fields.storage[other] not in gone and fields.storage[other] not in {fields.storage[one] for one in own}:
                    problems.append(f"struct {struct}: {start}, {kind}: goes over {other} by {', '.join(over_it)}, and leaves it")
            for one, (touched, _) in sorted(reached.items()):
                if one != "kind" and fields.storage[one] not in {fields.storage[name] for name in own} and one not in AS_LEFT:
                    problems.append(f"struct {struct}: {handler} ({', '.join(sorted(touched))}) goes by {one}, which nobody sets for {kind}")
    return problems, pairs, looked


# ---- the variables ----

CLEARS = re.compile(r"^\t(?:game\.(\w+) = (?:0|NULL);|memset\(&?game\.(\w+), 0, sizeof\(game\.\2\)\);)$", re.M)


class Variables:
    """struct game: 'order' {name: where it goes among the others}, the names of one storage with the same number"""

    def __init__(self, folder):
        ram = (folder / "ram.h").read_text(encoding="ascii")
        body = re.sub(r"/\*.*?\*/", "", re.search(r"^struct game\n\{\n(.*?)^\};", ram, re.S | re.M)[1], flags=re.S)
        self.order, at = {}, 0
        for one in re.finditer(r"^\tunion\n\t\{\n(.*?)^\t\};|^\t([^\n;]+);", body, re.S | re.M):
            at += 1
            for name in re.findall(r"(\w+)(?:\[[^\]]*\])*;", one[1] or one[2] + ";"):
                self.order[name] = at

    def alike(self, name):
        """All the names of a storage"""
        return {one for one, at in self.order.items() if at == self.order[name]}

    def cleared(self, body):
        """The storages a function writes 0 in, whatever it finds"""
        return {self.order[found[1] or found[2]] for found in CLEARS.finditer(body)}


def check_variables(folder, texts):
    """[(what is wrong)], how many pairs, and how many of them are of different steps"""
    variables, problems, apart, asked = Variables(folder), [], 0, set()
    bodies = {name: body for name, (_, body) in texts.items()}
    calls = {name: {one for one in re.findall(r"\b(\w+)\(", body) if one in bodies and one != name} for name, body in bodies.items()}

    def reach(name, but=()):
        seen, left = set(), [name]
        while left:
            one = left.pop()
            if one not in seen and one not in but:
                seen.add(one)
                left += calls[one]
        return seen
    loops = set(LOOPS.values())
    steps = {name: [one for one in re.findall(r"\t(\w+)\(", body) if one in bodies] for name, body in bodies.items() if re.match(r"step_(?!phase)", name)}
    steps = {name: phases for name, phases in steps.items() if phases}
    where, first = defaultdict(set), {}
    for step, phases in steps.items():
        for phase in phases:
            for name in reach(phase, loops):
                where[name].add(step)
        first[step] = set().union(*(variables.cleared(bodies[name]) for name in reach(phases[0], loops)))
    for loop in loops:
        for name in reach(loop):
            where[name].add("the objects")
    used = {name: set(re.findall(r"\bgame\.(\w+)", CLEARS.sub("", body))) for name, body in bodies.items()}
    zeros = {name: {found[1] or found[2] for found in CLEARS.finditer(body)} for name, body in bodies.items()}
    pairs = over_each_other(rows_of(folder)["game"])
    for pair in pairs:
        names = [variables.alike(one) for one in pair]
        # (who writes 0 in both is no user of either)
        users = [{name for name, some in used.items() if some & alike or zeros[name] & alike and not zeros[name] & other} for alike, other in (names, names[::-1])]

        places = [set().union(*(where.get(name) or {name} for name in some)) for some in users]
        said = next((key for key in (pair, pair[::-1]) if key in VARIABLES), None)
        if not places[0] & places[1] and not (places[0] | places[1]) - set(steps):
            left = sorted(step for step in places[0] | places[1] if not {variables.order[one] for one in pair} <= first[step])
            if not left:
                apart += 1
                continue
            if said is None:
                problems.append(f"{' / '.join(pair)}: of different steps, and {', '.join(left)} does not clear them first")
        if said is None:
            if places[0] & places[1] or (places[0] | places[1]) - set(steps):
                both = sorted(places[0] & places[1]) or sorted((places[0] | places[1]) - set(steps))
                problems.append(f"{' / '.join(pair)}: over the same bytes, both in {', '.join(both[:4])}, and VARIABLES does not say why it is right")
            continue
        asked.add(said)
        for one, other, by in ((pair[0], pair[1], users[1]), (pair[1], pair[0], users[0])):
            if one in ALONE:
                writers = {name for name, body in bodies.items() if written_variable(body, variables.alike(one)) and not (zeros[name] & variables.alike(one) and zeros[name] & variables.alike(other))}
                where_it_is = where.get(ALONE[one], set())
                if writers != {ALONE[one]} or len(where_it_is) != 1 or any(where_it_is & where.get(name, set()) for name in by):
                    problems.append(f"{one} / {other}: {', '.join(sorted(writers))} of {', '.join(sorted(where_it_is))} writes the one, "
                                    "and has to be the only one, of a step that does not go by the other")
        for name in VARIABLES[said][1]:
            for one in said:
                if not written_variable(bodies.get(name, ""), variables.alike(one)):
                    problems.append(f"{' / '.join(said)}: {name} has to write both, and does not write {one}")
    problems += [f"{' / '.join(one)}: in VARIABLES, and nothing asks for it" for one in sorted(set(VARIABLES) - asked)]
    problems += [f"{' / '.join(one)}: in VARIABLES, and neither is in USERS or ALONE" for one in VARIABLES if not set(one) & {*USERS, *ALONE}]
    for one, known in USERS.items():
        now = {name for name, some in used.items() if one in variables.order and (some | zeros[name]) & variables.alike(one)}
        if now != set(known.split()):
            problems.append(f"{one}: used by others than VARIABLES was looked at for: {', '.join(sorted(now ^ set(known.split())))}")
    return problems, len(pairs), apart


def written_variable(body, names):
    return any(re.search(rf"\bgame\.{name}(?:\[[^\]]*\])? [-+|&^]?= ", body) for name in names)


def check_found(folder, bodies):
    """The bytes any routine takes: [(what is wrong)], how many names, how many readings that find another function's"""
    import check_same_state as same
    names = same.scratch_names(folder)
    passing, _ = same.passing_of(folder, names)
    one_storage = {one: name for name, (_, _, _, ones) in same.RULES["ROWS"].items() for one in ones}
    problems, looked, asked = [], 0, set()
    for of, found in sorted(passing.passed().items()):
        for (name, by), writers in sorted(found.items(), key=str):
            looked += 1
            own, reader = of.lstrip("&"), by or name
            others = {one for one in writers if one not in passing.clears and one_storage.get(one, one) != own}
            for key, (known, _, both) in FOUND.items():
                if (key[0], key[1].strip()) == (own, reader) and others & set(known):
                    others -= set(known)
                    asked.add(key)
                    if both and not all(written_variable(bodies.get(both, ""), {one}) for one in (own, known[0])):
                        problems.append(f"{own}, read by {reader}: {both} has to write it with {known[0]}, and does not")
            if others:
                problems.append(f"{own}, read by {reader} in {name}, finds what was written as {', '.join(sorted(others))}")
    problems += [f"{one[0]}, read by {one[1].strip()}: in FOUND, and nothing asks for it" for one in FOUND if one not in asked]
    return problems, len(passing.places), looked


def check_unread(folder, data):
    """What the comparison leaves out as read by nobody: [(what is wrong)], how many places of variables, of types, and functions looked at"""
    import left_out
    rows, _ = left_out.said()
    fields, problems = Fields(folder), []
    functions = functions_of(folder, fields)
    reach, handlers = Reach(functions), handlers_of(functions, constants(folder))
    text = (folder / "state_places.c").read_text(encoding="ascii")
    over = [(name, first, end) for name, first, end, _ in rows_of(folder)["game"]]
    over += [(name, int(first, 16), int(first, 16) + int(many) * int(size, 16)) for name, many, first, size in
             re.findall(r"\{ offsetof\(struct game, (\w+)\), sizeof\(struct \w+\), (\d+), 0x(\w+), 0x(\w+),", text)]
    if len(over) < 100:
        raise SharedError(f"only {len(over)} variables with a place")
    for low, high in rows["STATE_UNREAD"]:
        problems += [f"{low:04X}, which the comparison leaves out: {name} is there" for name, first, end in over if first < high and low < end]
    looked = set()
    for kind, low, high in rows["STATE_UNREAD_OF"]:
        handler = handlers.get((1, kind), (None,))[0]
        if handler is None:
            problems.append(f"type {kind} of list 1, whose {low:02X} the comparison leaves out: no handler")
            continue
        there = {name for name, (first, end, _) in fields.at.items() if first < high and low < end}
        for name, number in sorted(reach.closure((handler, 0))):
            function = functions[name]
            looked.add(name)
            problems += [f"type {kind}, {low:02X}, which the comparison leaves out: {name} reads {path}" for path in sorted(function.reads[number] & there)]
            if "type" in function.writes[number]:
                problems.append(f"type {kind}, whose {low:02X} the comparison leaves out: {name} makes it one of another type")
        for path in sorted(one for one in there if "." not in one):
            for name, function in sorted(functions.items()):
                of = set(re.findall(rf"\b(\w+)->{path}\b(?! = )", function.body)) - set(filter(None, function.parameters))
                if of:
                    problems.append(f"type {kind}, {low:02X} {path}, which the comparison leaves out: {name} reads it of {', '.join(sorted(of))}")
    if not looked:
        raise SharedError("nobody of the types the comparison leaves bytes out of")
    # (a player's second sprite, the object after it, while it is off: nobody reads what it looks like, but who has just put it there)
    second = 0
    for name, function in sorted(functions.items()):
        for found in re.finditer(r"\b(\w+)\[1\]\.(kind|animation)\b(?! = )", function.body):
            second += 1
            if not re.search(rf"\b{found[1]}\[1\]\.{found[2]} = ", function.body[:found.start()]):
                problems.append(f"the {found[2]} of a second sprite, which the comparison leaves out while it is off: {name} reads it of {found[1]}")
    if not second or len(rows["STATE_UNREAD_OFF"]) != 4:
        raise SharedError("the players' second sprites are not found")
    return problems, len(rows["STATE_UNREAD"]), len(rows["STATE_UNREAD_OF"]), len(looked)


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("out", nargs="?", default=ROOT / "src", type=Path)
    parser.add_argument("--data", default=ROOT / "assets/data", type=Path)
    options = parser.parse_args()
    sys.setrecursionlimit(20000)
    problems, looked = check(options.out, options.data)
    texts = texts_of(options.out)
    of_records, record_pairs, kinds = check_records(options.out, texts)
    of_variables, pairs, apart = check_variables(options.out, texts)
    of_found, names, readings = check_found(options.out, {name: body for name, (_, body) in texts.items()})
    of_unread, places, types, reached = check_unread(options.out, options.data)
    problems += of_records + of_variables + of_found + of_unread
    if not (record_pairs and kinds and pairs and apart and names and readings) and not problems:
        raise SharedError(f"nothing to look at: {record_pairs} pairs of {kinds} kinds of record, {pairs} pairs of variables, {readings} readings")
    for problem in problems:
        print(problem)
    print(f"check_shared_bytes: {len(problems)} wrong; objects: {looked}; other records: {record_pairs} pairs, {kinds} kinds that are started; "
          f"variables: {pairs} pairs, {apart} of different steps that clear both, {len(VARIABLES)} with why; {names} names of the bytes any routine "
          f"takes, {readings} readings of what another function left, {len(FOUND)} with why; "
          f"left out of the comparison: {places} variables and the bytes of {types} types, {reached} functions that have one in hand")
    return 1 if problems else 0


if __name__ == "__main__":
    sys.exit(main())
