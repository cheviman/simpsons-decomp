# license:BSD-3-Clause
# copyright-holders:Sebastian Toyos
"""
Name:        data_names.py
Description: the objects and the variables of the game's that its data name: where the original has each, and its name in the assets
Version:     0.1.0
Created:     31-12-2026
Modified:    31-12-2026
Author:      Sebastian Toyos

For tools/data_assets.py. The program's data say an object or a variable by its place in the original's memory in some records
(which object a placement is of, the variables of each player), in the stories' scripts, in the pages of the test mode and in the
profiles' texts. The assets say it so:

  an object    its number, 0 to 32, or "callers" where the program has FFFF: the one its function is given
  a variable   its name, as the game's C has it (src/ram.h: struct game): stage_cue, objects[2].animation. The low or the high
               byte of a word, name.low or name.high

What the game takes by a name it has by a number of its own (runtime/include/game/data_names.h), which the loader gives it
(runtime/src/assets.c). The records of the players and of the layers name variables too, and the game finds those by the record's
number: they are "unread", by their names for who reads the file, and the loader gives 0.
"""
FIRST_OBJECT, OBJECT_BYTES, OBJECTS, CALLERS = 0x4A40, 0x60, 33, "callers"
NO_OBJECT = 0xFFFF

# {a structure of symbols.txt: {where in it: what the word there names}}, and the tables of such words ("unread": a variable's name that
# the game does not ask for)
FIELDS = {
    "placement": {0x00: "object"},
    "story_object_start": {0x00: "object"},
    "bonus_player": {0x00: "unread", 0x03: "unread", 0x05: "object"},
    "portrait_record": {0x00: "unread"},
    "layer_scroll": {0x00: "unread", 0x02: "unread"},
    "layer_map": {0x02: "unread", 0x04: "unread", 0x08: "unread", 0x0A: "unread", 0x0C: "unread", 0x0E: "unread"},
    "gauge_player": {at: "unread" for at in (0x02, 0x04, 0x06, 0x0C, 0x12, 0x16)},
    "name_entry_player": {at: "unread" for at in (0x00, 0x02, 0x04, 0x06, 0x08, 0x0A, 0x0E)},
    "player": {at: "unread" for at in (0x00, 0x02, 0x04, 0x07, 0x09, 0x0F, 0x11, 0x13, 0x15, 0x17, 0x19)},
}
TABLES = {"object_lists": "object", "player_objects": "object", "player_score_addresses": "unread", "player_presses": "unread"}


# ---- the variables ----

def _each(first, step, many, name):
    return {first + step * number: name.format(number) for number in range(many)}


# (what leads to an object, and the bytes: the original has one of each at 1854)
LINKS = {0x1852: "stage_kept_object", 0x1854: "stage_kept_object_2", 0x18E1: "police_car_part_1",
         0x5683: "objects[32].children[0]", 0x5685: "objects[32].children[1]"}
# (the fields the scripts set, in the first player's object and its second one, and in the others')
OBJECT_FIELDS = {0x00: "flags", 0x05: "animation", 0x09: "attributes", 0x12: "y.low", 0x15: "y_speed.low", 0x16: "z.high", 0x17: "z.low"}
VARIABLES = {
    0x184E: "players_all_idle", 0x1854: "stage_8_door_order", 0x487D: "boss_beaten", 0x4881: "stage_cue", 0x4882: "stage_cue_timer",
    0x4883: "profile_typed", 0x4884: "profile_alias_typed",
    0x5910: "test_menu_cursor", 0x5911: "test_options_cursor", 0x5912: "test_check_cursor", 0x5913: "test_cursor",
    0x5915: "test_music_number", 0x5916: "test_sound_number",
    **{FIRST_OBJECT + OBJECT_BYTES * number + at: f"objects[{number}].{field}" for number in range(8) for at, field in OBJECT_FIELDS.items()},
}
# (those of the players' and the layers' records)
OF_RECORDS = {
    **_each(0x18E8, 1, 4, "bonus_1_presses[{}]"),
    **{0x2000 + 0x100 * number: f"sprites[{16 * number}]" for number in range(4)},
    **_each(0x3852, 3, 4, "name_entry_initials[{}]"), **_each(0x3868, 1, 4, "name_entry_repeat_waits[{}]"),
    **_each(0x4819, 8, 4, "coin_slots[{}].coins"), **_each(0x481E, 8, 4, "coin_slots[{}].credit_given"),
    **_each(0x4840, 4, 4, "player_controls[{}]"), **_each(0x4842, 4, 4, "player_controls[{}].pressed"),
    **_each(0x4843, 4, 4, "player_controls[{}].held"),
    **{first + at: f"layer_{layer}_{name}" for layer, first in (("a", 0x48BE), ("b", 0x48CE)) for at, name in (
        (0, "scroll_x"), (5, "offset_x"), (7, "scroll_y"), (10, "last_scroll_y"), (12, "offset_y"), (14, "offset_y2"))},
    **_each(0x4980, 8, 4, "high_scores[{}]"),
    **_each(0x49D0, 8, 4, "player_variables[{}].lives"), **_each(0x49D1, 8, 4, "player_variables[{}].lives.low"),
    **_each(0x49D2, 8, 4, "player_variables[{}].kept_life"), **_each(0x49D4, 8, 4, "player_variables[{}].score"),
    **_each(0x49D7, 8, 4, "player_variables[{}].state"), **_each(0x49F0, 1, 4, "play_statuses[{}]"),
    **_each(0x4A00, 7, 4, "player_gauges[{}]"),
    **{FIRST_OBJECT + 2 * OBJECT_BYTES * player + at: f"objects[{2 * player}].{field}" for player in range(4)
       for at, field in ((0x04, "kind"), (0x1B, "vitality"))},
}
PLACES = {name: place for names in (LINKS, VARIABLES, OF_RECORDS) for place, name in names.items()}
assert len(PLACES) == len(LINKS) + len(VARIABLES) + len(OF_RECORDS), "a name twice"


def text_of(kind, word):
    """What the assets have for a word of the program's data that is the place of an object or a variable"""
    if kind == "object":
        if word == NO_OBJECT:
            return CALLERS
        number, inside = divmod(word - FIRST_OBJECT, OBJECT_BYTES)
        if inside or not 0 <= number < OBJECTS:
            raise SystemExit(f"data: {word:04X} is the place of no object")
        return str(number)
    if word not in OF_RECORDS:
        raise SystemExit(f"data: a record names what is at {word:04X}, which data_names.py has no name for")
    return OF_RECORDS[word]


def word_of(kind, text):
    """The original's word back"""
    if kind == "object":
        if text != CALLERS and not 0 <= int(text) < OBJECTS:
            raise SystemExit(f"data: there is no object {text}")
        return NO_OBJECT if text == CALLERS else FIRST_OBJECT + OBJECT_BYTES * int(text)
    if text not in PLACES:
        raise SystemExit(f"data: {text} is no variable that data_names.py knows")
    return PLACES[text]


# ---- in the scripts and the texts ----

# the operations of a story's script (src/ram.h: STORY_ACTOR_...), in the order of their numbers: the bytes of their operands...
STORY_OPERATIONS = {
    "SET_KIND": 2, "SET_ANIMATION": 1, "SET_PLACE": 6, "SET_SPEEDS": 6, "SET_ACCELERATIONS": 6, "WALK_TO": 4, "PUT_IN": 8, "WAIT": 1,
    "SET_ACCELERATIONS_XY": 4, "LINE_UP_PLAYERS": 8, "SET_HIT_BOX": 3, "PLAY_SOUND": 2, "HALT": 0, "SET_ATTRIBUTES": 1,
    "TOGGLE_AIRBORNE": 0, "WALK_TO_PARTNER": 2, "WAIT_FOR_OBJECT": 2, "WAIT_FOR_PLAYERS": 0, "RANDOM_PLAYER_FACES": 3,
    "SET_PLAYERS_ANIMATION": 2, "FACE_OBJECT": 2, "WAIT_FOR_HEIGHT": 1, "PUT_IN_CHILD": 8, "WAIT_FOR_CAMERA": 2, "SET_VARIABLE": 3,
    "DROP_PLAYERS_HELD": 0, "WALK_TO_WITHOUT_TURNING": 4, "WAIT_FOR_X": 2, "PLACE_PLAYERS": 5, "START_ABSENT_PLAYERS": 0,
    "PLAY_KIND_SOUND": 2, "WAIT_FOR_FLOOR": 1, "PLAY_SOUND_IF_PLAYER": 3, "PLAYER_SPEAKS": 8, "TOGGLE_REPEAT_SOUND": 0, "TOGGLE_FLAG": 0,
    "WAIT_OR_PRESSES": 2, "STOP": 0}
# ... and where in them there is a variable, and of which
STORY_NAMES = {"WALK_TO": (0, LINKS), "WALK_TO_WITHOUT_TURNING": (0, LINKS), "WAIT_FOR_OBJECT": (0, LINKS), "RANDOM_PLAYER_FACES": (1, LINKS),
               "FACE_OBJECT": (0, LINKS), "SET_VARIABLE": (0, VARIABLES)}
STORY_END, STORY_MARK = 0xFF, 0x80
# a text of the test mode: below 30 a cell, with a byte more; from C7 on a word of its list, C7 the text's end; C5 prints a variable
TEXT_CELL, TEXT_VARIABLE, TEXT_COMMANDS, TEXT_WORDS = 0x30, 0xC5, 0xC0, 0xC7


def in_script(data):
    """[(where, the variable's name)] of a piece of the stories' scripts"""
    found, at, operations = [], 0, list(STORY_OPERATIONS.items())
    while at < len(data):
        if data[at] == STORY_END:
            at += 1
            continue
        number = data[at] & ~STORY_MARK
        if number >= len(operations):
            raise SystemExit(f"data: {data[at]:02X} is no operation of a story's script")
        operation, operands = operations[number]
        if operation in STORY_NAMES:
            inside, names = STORY_NAMES[operation]
            where = at + 1 + inside
            word = data[where] << 8 | data[where + 1]
            if word not in names:
                raise SystemExit(f"data: a story's script names what is at {word:04X}, which data_names.py has no name for")
            found.append((where, names[word]))
        at += 1 + operands
    return found


def in_page(data):
    """The same of a page of the test mode: the variables it prints, and its menu's cursor (after the text's end and the menu's length)"""
    found, at = [], 0
    while at < len(data):
        byte = data[at]
        at += 1
        if byte < TEXT_CELL:
            at += 1
        elif byte == TEXT_VARIABLE:
            found.append(at)
            at += 2
        elif byte in (TEXT_COMMANDS, TEXT_WORDS):
            found.append(at + 1)
            break
    return [(where, VARIABLES[data[where] << 8 | data[where + 1]]) for where in found]


def in_profile(data):
    """The same of a profile's text: the count that types it, first"""
    return [(0, VARIABLES[data[0] << 8 | data[1]])]


IN_PIECES = {"story script": in_script, "test mode page": in_page, "profile text": in_profile}
