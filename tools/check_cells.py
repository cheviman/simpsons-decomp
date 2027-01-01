# license:BSD-3-Clause
# copyright-holders:Sebastian Toyos
"""
Name:        check_cells.py
Description: the C that says the screen by columns, rows and palettes against the C that said it by the board's places
Version:     0.1.0
Created:     30-12-2026
Modified:    31-12-2026
Author:      Sebastian Toyos

python tools/check_cells.py BEFORE AFTER [--copies NAME] [what check_same_c.py takes...]

BEFORE is a folder of the generated C from before decompiler/cells.py, AFTER one from after it. (--copies NAME: another
name for the copies it runs, build/check_cells_NAME, so that two runs of it can go at the same time.) Two checks, and what
neither can say:

  1. The layer's calls (runtime/include/game/screen.h) against the same thing by places (game/support.h), each in every cell
     of the three layers and in the ones a few columns and rows past their edges, where a call goes round; every colour of
     every palette.
  2. The game's functions, each in both ways from the same random memory (tools/check_same_c.py). There the layer's calls
     are made by places and do not go round, so that a cell is the same in both whatever number the random data has for it: past
     column 63 both go on in the next row, as the board's memory did. A function whose head has changed keeps its old name and head
     in the copy that is run, and only takes its cell apart and calls the new one. What the data and the state never have (DATA) and where a run
     has to start to come to its end (STARTS) are said below, function by function; a function no run of which came to its
     end had only its calls compared, and is named.
  3. Not here: whether the game ever goes past an edge, where the layer goes round and the board's memory did not. That is
     of the program's data and of the plays (docs/native_video.md).
"""
import os
import re
import runpy
import shutil
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import check_same_c  # noqa: E402

# the layer's calls by places: each one's body in the copy
BY_PLACES = {
    "set_cell_tile": "put_tile(CELL_PLACE(layer, column, row), tile);",
    "set_cell_colours": "put_tile_colour(CELL_PLACE(layer, column, row), colours);",
    "cell_colours": "return (uint8_t)tile_colour_at(CELL_PLACE(layer, column, row));",
    "cell_number": "return (uint16_t)CELL_PLACE(layer, column, row);",
    "cell_row": "return (number & LAYER_TILES - 1u) / LAYER_COLUMNS;",
    "set_colour": "set_palette_colour(palette * 32u + number * 2u, colour);",
    "colour_of": "return (uint16_t)palette_colour_at(palette * 32u + number * 2u);",
    "colour_palette": "return (number & 0xFFFFu) / 32u;",
}
WIDER = {"cell_row", "colour_palette"}      # (what they give there is not of a byte)
PLACE = """
#define CELL_PLACE(layer, column, row) (0x2000u + (layer) * 0x800u + (row) * 64u + (column) & 0xFFFFu)
"""
SECTION = re.compile(r"/\* What the game has on its screen\. The cells.*?(?=/\* ---- the picture ---- \*/)", re.S)


# what the program's data never has (docs/native_video.md, "What was checked") and the random data does, where the two ways of
# saying it part: {function: [(the C, what the copies have there)]}, in the copy that has it
_PICTURE = [("[0]", " % 40u + 1u"), ("[1]", " % 24u + 1u")]
DATA = {
    "gauges_put_picture": [(f"picture{at}", f"(picture{at}{less})") for at, less in _PICTURE],
    "draw_player_picture": [("block[2]", "(block[2] % 40u + 1u)"), ("block[3]", "(block[3] % 24u + 1u)")],
    # (a page of the test mode starts with a cell to go to: where it is before does not matter)
    "test_open_page": [("uint16_t place = 0;", "uint16_t place = TEXT_AT(0, 0);")],
    "test_factory_setting_apply": [("uint16_t place = 0;", "uint16_t place = TEXT_AT(0, 0);")],
    # (what the original blanks past the text layer is blank in the test mode)
    "test_premium_start_page": [("BLANK_TILE, 1536)", "BLANK_TILE, 0x2800 - TEXT_AT(12, 11))")],
    # (the palettes are loaded whole)
    "load_palettes": [("ram.palettes_to_load = palette_count;", "ram.palettes_to_load = 1 + palette_count % 16;")],
    "test_menu_open": [("test_mode_palettes[palette].destination", "test_mode_palettes[palette].destination & 0xFFE0u")],
    "palette_job_clear": [("clear_record->address", "(clear_record->address & 0xFE0u)"),
                          ("clear_record->extra_bytes", "(clear_record->extra_bytes & 0x3FFu | 31u)")],
}
# (a sprite's sizes are a byte: what is over it in their words is 0 in all the plays, and one is 16 bytes from another)
DATA |= {
    "put_sprite": [("zoom_y_word", "zoom_y"), ("zoom_x_word", "zoom_x")], "name_entry_print_tall_letter": [("zoom_y_word", "zoom_y")],
    "high_scores_print_entries": [("ADDRESS(sprite) / 8", "ADDRESS(sprite) / 16 * 2")],
}
# (the layer of each cell that comes as a number: of the text's all the ones of the program's data that these read are, and what
# their callers give them; an absent player's are of B, a block's is handed over)
def _of_layer(layer, number):
    return f"(0x2000u + {layer} * 0x800u + ({number} & 0x7FFu))"


def _given(name):
    """A parameter of BEFORE's, a cell of the text"""
    return ("\n{\n", f"\n{{\n\t{name} = {_of_layer(0, name)};\n")


for _names, _rules in (
        ("print_text print_big_text erase_text erase_big_text attract_type_profile_text", [("data_word(text)", _of_layer(0, "data_word(text)"))]),
        ("draw_player_picture", [("data_word(block)", _of_layer(0, "data_word(block)"))]),
        ("draw_tile_picture", [("picture_place->tiles", _of_layer(0, "picture_place->tiles"))]),
        ("attract_type_profile_text", [("\n{\n", "\n{\n\tram.profile_letter_place = " + _of_layer(0, "ram.profile_letter_place") + ";\n")]),
        ("bonus_results_print_number", [("ram.results_print_place", _of_layer(0, "ram.results_print_place"))]),
        ("bonus_results_type_text", [("\n{\n", "\n{\n\tbox->bonus_results.text_cursor = " + _of_layer(0, "box->bonus_results.text_cursor") + ";\n")]),
        ("blank_absent_player", [("data_word(blank + ram.blank_player * 2 + 4)", _of_layer(2, "data_word(blank + ram.blank_player * 2 + 4)"))]),
        ("gauge_draw_player gauge_draw_steps gauge_print_score",
         [(f"gauge_player->{one}_tiles", _of_layer(0, f"gauge_player->{one}_tiles")) for one in ("lives", "continue", "gauge", "score")]),
        ("unused_show_debug_values", [(f"unused_debug_tile_places[{n}]", _of_layer(0, f"unused_debug_tile_places[{n}]")) for n in (0, 1, 6, 7, 8, 9)]),
        ("gauges_put_picture gauge_print_count", [_given("tiles")]),
        ("print_four_digits print_two_digits print_digit_or_blank print_hex_byte", [_given("place")]),
        ("test_colour_row", [_given("row")]),
        ("stage_8_boss_reel", [("stage_8_boss_hit_limits_address[0]", "(stage_8_boss_hit_limits_address[0] & 0x7FFu)")]),
        ("test_mark_line test_menu_update", [("cursor)->cursor", "cursor)->cursor" + " & 0x7FFu | 0x2000u"), ("line_offset)->cursor", "line_offset)->cursor & 0x7FFu | 0x2000u"),
                                             ("line_record->cursor", _of_layer(0, "line_record->cursor"))]),
        ("copy_block_floor_column", [("ram.floor_pattern_offset = block_column;", "ram.floor_pattern_offset = block_column; "
                                      "floor_place = FLOOR_MAP_CELL(0x4000u + (ADDRESS(floor_place) & 0x7FFu));")])):
    for _name in _names.split():
        DATA[_name] = DATA.get(_name, []) + _rules
# (a random number a function is given, as one the game gives: BEFORE's function and AFTER's adapter start so, and neither changes
# what the functions that call them give; the test mode's texts start in the first eight rows, that they may go down)
_OF_THE_TEXT = "{0} >= 0x2000u && {0} < 0x3800u ? {0} : 0x2000u + ({0} & 0x1FFu)"
_WHOLE_PALETTE = "{0} & 0xFFE0u"
STARTS = {name: ("tiles", _OF_THE_TEXT) for name in "test_put_tile test_print_coinage test_print_off_on test_print_hex test_print_plural".split()}
STARTS |= {"test_print": ("*p_tiles", _OF_THE_TEXT), "load_palettes": ("destination", _WHOLE_PALETTE)}


def start_of(name):
    """The line a function of STARTS begins with"""
    what, as_the_game = STARTS[name]
    return f"\t{what} = {as_the_game.format(what)};\n"


def started(name, C):
    """An adapter's C, begun so; its number's row is all of it, as far down as the texts went"""
    return "\n" + start_of(name) + re.sub(r"\bcell_row\((\*?tiles|\*p_tiles)\)", r"((\1 - 0x2000u & 0xFFFFu) / 64u)", C[1:]) if name in STARTS else C


for _name in STARTS:
    DATA[_name] = [("\n{\n", "\n{\n" + start_of(_name))] + DATA.get(_name, [])
# (an object keeps the first cell of a row of the floor's map, and a block is four columns from a multiple of four)
_FLOOR_USERS = {"floor_blocker_write_cells": "floor_blocker", "platform_scenery_write_cells": "platform_scenery",
                "platform_scenery_clear_floor": "platform_scenery", "moes_street_scenery_dropper_write_floor": "moes_street_scenery_dropper",
                "obstacle_restore_floor": "obstacle"}
_FLOOR_ROW_KEPT = "(0x4000u + (object->{record}.floor_row & 0x7C0u))"
DATA |= {name: [(one.format(f"object->{record}.floor_row"), one.format(_FLOOR_ROW_KEPT.format(record=record))) for one in ("{} + ", "cell_row({})")]
         for name, record in _FLOOR_USERS.items()}
# (... and none of the 33 objects is over the floor's map or the variables)
_AN_OBJECT = [("\n{\n", "\n{\n\tobject = OBJECT_NUMBER(ADDRESS(object) % 33u);\n")]
for _name in (*_FLOOR_USERS, "obstacle_raise_floor", "scenery_block_floor", "floor_blocker_start", "platform_scenery_start", "charging_scenery_start",
              "moes_street_scenery_dropper_start"):
    DATA[_name] = _AN_OBJECT + DATA.get(_name, [])
DATA |= {"copy_block_floor_row": [("ram.floor_pattern = block[1];", "ram.floor_pattern = block[1]; floor_place = FLOOR_MAP_CELL(0x4000u + (ADDRESS(floor_place) & 0x7FCu));")]}
# (a text's place is never past column 63: a column goes back to its caller as a byte)
# (steered to what the random bytes seldom are: a text of the test mode with letters, places and orders that ends, one of the bonus
# with moves, the bear's one frame, and the boot, that waits for a frame)
_CHARACTER = ("uint8_t character = *text;", "uint8_t character = *text; character = character & 8 ? 0xC0 + (0x32165000u >> 4 * (character & 7) & 15) + (character >> 4 & 1 && (character & 7) == 7) : character & 4 ? '0' + character : character & 3;")
_TEXT_BYTE = "*DATA_OF(BONUS_DATA, uint8_t, box->bonus_results.text);"
for _name, _rules in {
        "test_print": [_CHARACTER, ("12 + *text", "12 + (*text & 31)")],
        "bonus_results_type_text": [(_TEXT_BYTE, _TEXT_BYTE + " if ((letter & 3) == 1) letter = 0x24;"),
                                    ("box->bonus_results.text + 1);", "box->bonus_results.text + 1) & 0xFF;"), ("& 0x7FFu));", "& 0x3FFu));")],
        "bear_break_out": [("if (--object->bear.wait == 0)", "if (object->bear.wait & 1)\n\t\tobject->bear.wait = 76;\n\tif (--object->bear.wait == 0)"),
                          # (a row that is not among the map's last: the cells go on in the next ones)
                          ("cell_place = floor_cell_under(object);", "cell_place = floor_cell_under(object) & 0xFDFF;"),
                          ("uint8_t row = floor_cell_under(object);", "uint8_t row = floor_cell_under(object) & 23;")],
        "boot": [("while (ram.sprites_pending)", "for (uint8_t once = 1; once != 0; once--)")]}.items():
    DATA[_name] = DATA.get(_name, []) + _rules
# (the rounds of the ones that fill whole layers and all the palettes)
LONG = {"attract_opening_start": 20000, "boot": 60000}
# what is called at another moment of a sprite's writing, and neither reads nor writes one: run for real in both
REAL = ("set_object_priority", "sprite_zoom_offset")
# the ones that count on the layer going round, run apart with its calls as they are; a map's layer is A or B, and its
# scroll goes with the place its cells are drawn at (find_layer_column, find_layer_row)
_COLUMN = "tile_place = 0x2800u + (tile_place - 0x2800u & 0x83Fu) + 64u * ((ram.map_draw_scroll & 0xE0u) >> 3);"
_ROW = "tile_place = 0x2800u + (tile_place - 0x2800u & 0xFC0u) + (ram.map_draw_scroll >> 3 & 0x3Cu);"
# (the floor map's column is filled from its row 0, with the scroll at a multiple of 256)
_FLOOR_COLUMN = "ram.floor_map_place = 0x4000u + (ram.floor_map_place & 0x3Fu); ram.map_draw_scroll &= 0xFF00u;"
_FLOOR_ROW = "ram.floor_map_place = 0x4000u + (ram.floor_map_place & 0x7C0u) + (ram.map_draw_scroll >> 3 & 0x3Cu);"
# (they hand the place back when all is read: the lists the check answers with may be where it is kept)
_LAYER = [("\tif (p_tile_place != NULL)\n\t\t*p_tile_place = map->tiles + ", "\tuint16_t tile_place = 0x2800u + (layer & 1u) * 0x800u + "),
          ("\n}\n", "\n\t*p_tile_place = tile_place;\n}\n")]
# (a map's cell and its block, of a table that is there: the random banks and scenes have none)
_MAP_WORD = [(f"*DATA_OF(ram.map_bank, uint16_t, {one})", f"(uint16_t)({one} * 0x9E37u >> 3)") for one in ("map_cell", "ram.column_map_cell")]
_MAP_BLOCK = _MAP_WORD + [("find_map_block(", "A_MAP_BLOCK(")]
_MAP_STRIPS = [("const struct scene_area *area = &DATA_LIST(struct scene_area, area_lists[scene_number])[ram.map_area];", ""),
               ("ram.map_bank = area->bank;", ""), ("LIST_OF(area->bank, uint16_t, area->address)", "(const uint16_t *)(block_tile_flags + 0x200)")]
_EITHER = [("LAYER_A + layer", "LAYER_A + (layer & 1u)")]
ROUND = {
    "find_map_strips": _MAP_STRIPS,
    "find_layer_column": _LAYER, "find_layer_row": _LAYER, "draw_layer_columns": _EITHER, "draw_layer_columns_with_floor_map": _EITHER,
    "draw_map_column": [("ram.block_tile_column = block_column;", "ram.block_tile_column = block_column; " + _COLUMN)] + _MAP_BLOCK,
    "draw_map_row": [("ram.block_tile_row = block_row;", "ram.block_tile_row = block_row; " + _ROW)] + _MAP_BLOCK,
    "fill_floor_map_column": [("ram.block_tile_column = block_column;", "ram.block_tile_column = block_column; " + _FLOOR_COLUMN)] + _MAP_BLOCK,
    "fill_floor_map_row": [("ram.block_tile_row = block_row;", "ram.block_tile_row = block_row; " + _FLOOR_ROW)] + _MAP_BLOCK,
    "draw_layer_a_column": [], "draw_layer_b_column": [], "draw_layer_a_row": [], "draw_layer_b_row": [],
    "draw_floor_map_column": [], "draw_floor_map_row": [], "stage_7_scene_lift": [],
    "game_start_draw_portraits": [("area_record->tiles", "(0x2800u + (area_record->tiles & 0x7DFu))")],
}
# ... and the ones whose old head says more than their cell
ADAPTERS = {
    "floor_cell_at": """
	uint32_t row = floor_cell_at_by_cells(object);
	return FLOOR_AT(ram.floor_cell_column, row);
""",
    "floor_cell_under": """
	uint32_t row = floor_cell_under_by_cells(object);
	return FLOOR_AT(ram.floor_cell_column, row);
""",
    "draw_block_column": """
	draw_block_column_by_cells(block, (tile_place - 0x2000u & 0xFFFFu) / 0x800u, cell_column(tile_place), cell_row(tile_place), block_column);
""",
    "draw_block_row": """
	draw_block_row_by_cells(block, (tile_place - 0x2000u & 0xFFFFu) / 0x800u, cell_column(tile_place), cell_row(tile_place), block_row);
""",
    "copy_block_floor_column": """
	copy_block_floor_column_by_cells(block, cell_column(ADDRESS(floor_place)), cell_row(ADDRESS(floor_place)), block_column);
""",
    "copy_block_floor_row": """
	copy_block_floor_row_by_cells(block, cell_column(ADDRESS(floor_place) & 0xFFFC), cell_row(ADDRESS(floor_place) & 0xFFFC));
""",
    "test_print_plural": """
	return cell_number(LAYER_TEXT, test_print_plural_by_cells(cell_column(tiles), cell_row(tiles), count), cell_row(tiles));
""",
    "find_layer_column": """
	uint8_t column, row;
	find_layer_column_by_cells(layer, p_map_cell, &column, &row, p_block_column);
	*p_tile_place = cell_number(LAYER_A + (layer & 1u), column, row);
""",
    "find_layer_row": """
	uint8_t column, row;
	find_layer_row_by_cells(layer, p_map_cell, &column, &row, p_block_row);
	*p_tile_place = cell_number(LAYER_A + (layer & 1u), column, row);
""",
    "draw_map_column": f"""
	{_COLUMN}
	draw_map_column_by_cells((tile_place - 0x2000u) / 0x800u, cell_column(tile_place), cell_row(tile_place), block_column, map_cell);
""",
    "draw_map_row": f"""
	{_ROW}
	draw_map_row_by_cells(map_cell, (tile_place - 0x2000u) / 0x800u, cell_column(tile_place), cell_row(tile_place), block_row);
""",
}
WIDE = re.compile(r"\buint8_t (\**)((?!(?:p_)?block_)(?:\w+_)?(?:column|row|palette))\b(?!\()")
FUNCTION = r"^[A-Za-z][\w \t*]*?\b{name}\([^;{{}}]*\)\n\{{\n.*?^\}}\n"


def by_places(include):
    """Leaves a copy of the runtime's headers with the layer's calls by places, after support.h's own"""
    screen, support = include / "game/screen.h", include / "game/support.h"
    text = screen.read_text(encoding="utf-8")
    calls = SECTION.search(text)[0]
    screen.write_text(text.replace(calls, ""), encoding="utf-8")
    for name, body in BY_PLACES.items():
        calls, many = re.subn(rf"(static inline )(\w+)( {name}\([^)]*\)\n\{{\n).*?\n\}}",
                              lambda found: f"{found[1]}{'uint32_t' if name in WIDER else found[2]}{found[3]}\t{body}\n}}", calls, flags=re.S)
        if many != 1:
            sys.exit(f"check_cells: {name} is {many} times in screen.h")
    calls = calls.replace("#define BLANK_TILE 0x10u\n", "")
    text = support.read_text(encoding="utf-8")
    # (no colour is at an odd place: none of the program's data says one)
    for head in ("palette_colour_at(uint32_t place)\n{\n", "set_palette_colour(uint32_t place, uint32_t colour)\n{\n"):
        if head not in text:
            sys.exit(f"check_cells: support.h has no {head.split('(')[0]}")
        text = text.replace(head, head + "\tplace &= ~1u;\n")
    end = text.rindex("#endif")
    support.write_text(text[:end] + PLACE + calls + text[end:], encoding="utf-8")


def wider(text):
    """Its columns, rows and palettes as wide as a number of the board's: past 255 of them it went on"""
    return WIDE.sub(r"uint32_t \1\2", text)


def in_function(text, name, change):
    """The text of a file with one of its functions, if it has it, changed"""
    found = re.search(FUNCTION.format(name=name), text, re.S | re.M)
    return text[:found.start()] + change(found[0]) + text[found.end():] if found else text


def of_the_data(folder, rules_of):
    """Leaves what the program's data has in a copy of the C; gives which functions had it"""
    had = set()
    for path in folder.rglob("*.c"):
        text = old = path.read_text(encoding="ascii")
        for name, rules in rules_of.items():
            before = text
            for one, other in rules:
                # (what BEFORE's places are given, only where there is one)
                place = re.search(r"\b(tile_place|destination|floor_place)\b", other)
                given = re.match(r"\n\{\n\t\*?(\w+) = ", other)
                text = in_function(text, name, lambda C: C if place and place[1] not in C or given and not re.search(rf"\b{given[1]}\b", C)
                                   else C.replace(one, other))
            if text != before:
                had.add(name)
        if text != old:
            path.write_text(text, encoding="ascii")
    return had


def sprites_apart(folder):
    """The random sprites are where the game has them, and not over its variables (and _MAP_BLOCK's name)"""
    header = folder / "ram.h"
    text = header.read_text(encoding="ascii")
    text, many = re.subn(r"(#define SPRITE_ENTRY\(address\) \(\(struct sprite_entry \*\)ram_at\()\(address\)", r"\g<1>0x2000u + ((address) & 0xFF0u)", text)
    if many != 1:
        sys.exit("check_cells: ram.h has no SPRITE_ENTRY")
    end = text.rindex("#endif")
    text = text[:end] + "#define A_MAP_BLOCK(number) (block_tile_flags + ((number) * 37u & 0x7F0u))\n" + text[end:]
    header.write_text(text, encoding="ascii")
    for path in folder.rglob("*.c"):
        text = path.read_text(encoding="ascii")
        new = re.sub(r"^([a-z][^;\n{}]*struct sprite_entry \*(sprites?)\b[^;\n{}]*\)\n\{\n)",
                     lambda found: f"{found[1]}\t{found[2]} = SPRITE_ENTRY(ADDRESS({found[2]}));\n", text, flags=re.M)
        if new != text:
            path.write_text(new, encoding="ascii")


def floor_by_places(folder):
    """The floor map's cells by places too: a row does not go round there, and one that comes from a number is all of it"""
    header = folder / "ram.h"
    text, many = re.subn(r"#define FLOOR_CELL_AT\(column, row\) .*",
                         "#define FLOOR_CELL_AT(column, row) (FLOOR_MAP_CELL(0x4000u + (row) * 64u + ((column) & 63u) & 0xFFFFu)->value)",
                         header.read_text(encoding="ascii"))
    if many != 1:
        sys.exit("check_cells: ram.h has no FLOOR_CELL_AT")
    header.write_text(text, encoding="ascii")


def tallied(path):
    """A copy of check_same_c.py that also leaves how many runs of each function went to its end, in 'whole.txt'"""
    text = (ROOT / "tools/check_same_c.py").read_text(encoding="ascii")
    for old, new in (('''    for name in mine:
        for number in range(options.runs):
''', '''    for name in mine:
        whole, unended = 0, endless
        for number in range(options.runs):
'''), ('''            if results[0] != results[1] and not unread.same(''', '''            whole += results[0][1] is not None and results[0][1][0] == "returned"
            if results[0] != results[1] and not unread.same('''),
                     ('''                print(f"{name}: differs in run {number}: {where}")
                break
''', '''                print(f"{name}: differs in run {number}: {where}")
                break
        with open(ROOT / "whole.txt", "a") as file:
            file.write(f"{name} {whole} {endless - unended}\\n")
''')):
        if text.count(old) != 1:
            sys.exit("check_cells: check_same_c.py is not as tallied() knows it")
        text = text.replace(old, new)
    text = text.replace("        self.log, self.left, self.bus, self.mixed = [], rounds, 0, []", f"        self.log, self.left, self.bus, self.mixed = [], max(rounds, {LONG}.get(name, 0)), 0, []")
    if str(LONG) not in text:
        sys.exit("check_cells: check_same_c.py is not as tallied() knows it")
    if "data_bytes_of" not in text:
        # (two reads of the program's data that check_same_c.py takes for calls of the game's; a list goes on in its copy)
        known = "                            data_record_beside="
        if text.count(known) != 1:
            sys.exit("check_cells: check_same_c.py is not as tallied() knows it")
        text = text.replace(known, "                            data_bytes_of=lambda data, address, size: self.listed(address, 1),\n"
                                   "                            data_bytes_from=lambda first, at, size: first + at,\n" + known)
    path.write_text(text, encoding="ascii")


def parameters(head):
    """(what a head gives, its name, its parameters: (type with its stars, name))"""
    found = re.match(r"(?:static )?(.*?)(\w+)\((.*)\)$", head, re.S)
    given = [] if found[3] == "void" else [re.match(r"(.*?)(\w+)$", one.strip()).groups() for one in found[3].split(",")]
    return found[1].strip(), found[2], given


def adapter(old, new):
    """A function with its old head that takes its cell apart and calls the new one, by its other name"""
    result, name, before = parameters(old)
    now, _, after = parameters(new)
    gone, lines, last, given, place, had = iter([one for one in before if one not in after]), [], [], [], None, set()
    for type_, one in after:
        kind = re.search(r"(layer|column|row|palette|number)$", one)
        pointer = "*" in type_
        if (type_, one) in before:
            given.append(one)
        elif not kind:
            sys.exit(f"check_cells: {name}: nothing says what {one} was")
        else:
            if place is None or kind[1] in had:
                place, had = next(gone)[1], set()
            had.add(kind[1])
            if kind[1] == "layer":      # (a row that comes from a number has its layer too)
                given.append("0")
                continue
            value = {"column": "cell_column", "row": "cell_row", "palette": "colour_palette", "number": "colour_in_palette"}[kind[1]]
            if pointer:
                lines.append(f"uint32_t {one}_ = {value}(*{place});")
                last.append(one + "_")
            given.append(f"&{one}_" if pointer else f"{value}({place})")
    call = f"{name}_by_cells({', '.join(given)});"
    if last:
        last = [f"*{place} = cell_number(LAYER_TEXT, {', '.join(last)});"]
    lines += [call if now == "void" else f"{now} result_ = {call}", *last]
    if now != "void" and result != "void":
        lines.append("return result_;")
    return "\n" + "".join(f"\t{line}\n" for line in lines)


def old_head(old, new):
    """The head the adapter has"""
    old = old.removeprefix("static ")
    if parameters(new)[0] == "void":       # (the place after what it drew: the callers count it now)
        old = "void " + old[len(parameters(old)[0]):].lstrip()
    return old


def turned(folder, said, round_):
    """The copy of AFTER that is run: its functions of another head by another name, and the old ones by them"""
    heads, lines = dict(said["HEADS"]), []
    program = check_same_c.functions_of(folder)
    heads |= {name: (program[name].split("\n", 1)[0],) * 2 for name in REAL}
    wide = (lambda text: text) if round_ else wider
    news = {name: wide(new).replace(name + "(", name + "_by_cells(").removeprefix("static ") for name, (_, new) in heads.items()}
    for path in [*folder.rglob("*.c"), folder / "game.h"]:
        if path.name in ("table.c", "ram_places.c"):
            continue
        text = path.read_text(encoding="ascii")
        for name in {**said["FUNCTIONS"], **heads}:
            def body(C):
                head, inside = C.split("\n{\n", 1)
                return (wide(head) if name in heads else head) + "\n{\n" + wide(inside)
            text = in_function(text, name, body)
        text = re.sub(rf"(?<!\w)({'|'.join(heads)})\(", r"\1_by_cells(", text)
        for name, (old, new) in heads.items():
            if path.name == "game.h":
                text = re.sub(rf"^[a-z][^\n;]*\b{name}_by_cells\([^;]*;\n", "", text, flags=re.M)
                lines += [old_head(old, new) + ";", news[name] + ";"]
            elif re.search(rf"^(?:static )?{re.escape(news[name])}\n\{{", text, re.M):
                text = text.replace("static " + news[name] + "\n{", news[name] + "\n{")
                text += f"\n{old_head(old, new)}\n{{{started(name, ADAPTERS.get(name) or adapter(old, new))}}}\n"
        if path.name == "game.h":
            end = text.rindex("#endif")
            text = text[:end] + "\n".join(lines) + "\n" + text[end:]
        path.write_text(text, encoding="ascii")


def unlocked(folder, said):
    """BEFORE's own: a function only its file had is everybody's there too"""
    names = [old for old, _ in said["HEADS"].values() if old.startswith("static ")]
    program = check_same_c.functions_of(folder)
    names += [head for head in (program[name].split("\n", 1)[0] for name in REAL) if head.startswith("static ")]
    for path in folder.rglob("*.c"):
        text = path.read_text(encoding="ascii")
        for old in names:
            if old + "\n{" in text:
                path.write_text(text := text.replace(old + "\n{", old.removeprefix("static ") + "\n{").replace(old + ";\n", ""), encoding="ascii")
    header = folder / "game.h"
    text = header.read_text(encoding="ascii")
    end = text.rindex("#endif")
    header.write_text(text[:end] + "".join(old.removeprefix("static ") + ";\n" for old in names) + text[end:], encoding="ascii")


# ---- the layer's calls ----

LAYER = """
#include "game.h"
uint8_t game_memory[MEMORY_SIZE];
struct screen game_screen;
"""


def layer_check(big_endian, folder):
    """Every call in every cell; gives how many were compared, or stops"""
    import c_model
    path = ROOT / f"build/check_cells_layer_{os.getpid()}.c"
    path.write_text(LAYER, encoding="ascii")
    program = c_model.Program(include=[ROOT / "runtime/include", folder], unaligned=True, big_endian=big_endian,
                              host={"data_at": lambda address: 0, "memory_take_data": lambda place, size: None,
                                    "screen_choose_colours": lambda *given: None},
                              define={"GAME_BIG_ENDIAN": int(big_endian)})
    program.add(path)
    path.unlink()
    module = c_model.Module(program, 1 << 21)
    space, M = module.space, module.M

    def get(name):
        return space[f"f_{name}__{path.stem}"]
    memory, screen = module.address("game_memory"), module.address("game_screen")
    size, wide = program.globals["game_memory"].size, program.globals["game_screen"].size
    before = bytes(n * 7 + (n >> 8) & 0xFF for n in range(max(size, wide)))
    checked = 0

    def same(what, new, old):
        nonlocal checked
        left = []
        for call in (new, old):
            M[memory:memory + size], M[screen:screen + wide] = before[:size], before[:wide]
            value = call()
            left.append((value, bytes(M[memory:memory + size]), bytes(M[screen:screen + wide])))
        checked += 1
        if left[0] != left[1]:
            sys.exit(f"check_cells: the layer's {what} is not what its place was")

    def place(layer, column, row):
        return 0x2000 + layer * 0x800 + (row & 31) * 64 + (column & 63)
    draw, erase, tile, colours, colours_of = (get(name) for name in ("draw_cell", "erase_cell", "set_cell_tile", "set_cell_colours", "cell_colours"))
    old_draw, old_erase, old_tile, old_colours, old_colours_of = (get(name) for name in (
        "draw_tile", "erase_tile", "put_tile", "put_tile_colour", "tile_colour_at"))
    for layer in range(3):
        for row in range(34):
            for column in range(67):
                at, value = place(layer, column, row), layer * 31 + row * 5 + column & 0xFF
                where = f"cell {layer}, {column}, {row}"
                same(f"draw_cell, {where}", lambda: draw(layer, column, row, value, 255 - value), lambda: old_draw(at, value, 255 - value))
                if row in (0, 31, 32) or column in (0, 63, 64):
                    same(f"erase_cell, {where}", lambda: erase(layer, column, row), lambda: old_erase(at))
                    same(f"set_cell_tile, {where}", lambda: tile(layer, column, row, value), lambda: old_tile(at, value))
                    same(f"set_cell_colours, {where}", lambda: colours(layer, column, row, value), lambda: old_colours(at, value))
                    same(f"cell_colours, {where}", lambda: colours_of(layer, column, row), lambda: old_colours_of(at))
                if row < 32 and column < 64 and (get("cell_number")(layer, column, row), get("cell_column")(at), get("cell_row")(at)) != (at, column, row):
                    sys.exit(f"check_cells: the number of {where}")
    blocks = {"draw_cells": lambda at, line, across, list_: old_draw(at, M[list_ + line], 0x40),
              "fill_cells": lambda at, line, across, list_: old_draw(at, 0x77, 0x40),
              "erase_cells": lambda at, line, across, list_: old_erase(at),
              "colour_cells": lambda at, line, across, list_: old_colours(at, 0x40),
              "tile_cells": lambda at, line, across, list_: old_tile(at, 0x77)}
    more = {"draw_cells": lambda list_: (list_, 0x40), "fill_cells": lambda list_: (0x77, 0x40), "erase_cells": lambda list_: (),
            "colour_cells": lambda list_: (0x40,), "tile_cells": lambda list_: (0x77,)}
    tiles = module.malloc(0x800)
    M[tiles:tiles + 0x800] = bytes(n * 11 + 3 & 0xFF for n in range(0x800))
    for name, one in blocks.items():
        for layer, column, row, across, down in ((0, 5, 3, 7, 4), (1, 60, 30, 9, 5), (2, 0, 0, 64, 32), (0, 63, 31, 1, 1), (2, 9, 9, 0, 3), (1, 9, 9, 3, 0)):
            same(f"{name}, {across} by {down} from cell {layer}, {column}, {row}",
                 lambda: get(name)(layer, column, row, across, down, *more[name](tiles)),
                 lambda: [one(place(layer, column + x, row + y), y * across + x, x, tiles) for y in range(down) for x in range(across)][:0] or None)
    for layer in range(3):
        same(f"erase_layer {layer}", lambda: get("erase_layer")(layer), lambda: get("erase_tiles")(place(layer, 0, 0), 0x800))
    for palette in range(128):
        for number in range(16):
            at = palette * 32 + number * 2
            same(f"set_colour {palette}, {number}", lambda: get("set_colour")(palette, number, at * 3 + 1),
                 lambda: get("set_palette_colour")(at, at * 3 + 1 & 0xFFFF))
            same(f"colour_of {palette}, {number}", lambda: get("colour_of")(palette, number), lambda: get("palette_colour_at")(at))
            if (get("colour_palette")(at), get("colour_in_palette")(at)) != (palette, number):
                sys.exit(f"check_cells: the number of colour {palette}, {number}")
    for palette, many in ((0, 128), (96, 16), (127, 1), (3, 0)):
        same(f"fill_palettes {palette}, {many}", lambda: get("fill_palettes")(palette, many, 0x1234),
             lambda: get("fill_palette")(palette * 32, 0x1234, many * 16))
    return checked


def main():
    if "--layer" in sys.argv:
        big = "--big-endian" in sys.argv
        print(f"check_cells: the layer's calls: {layer_check(big, Path(sys.argv[2]).resolve())} compared with their places, 0 differ, "
              f"{'big' if big else 'little'} endian")
        return 0
    before, after, *options = sys.argv[1:]
    named = ""
    if "--copies" in options:
        at = options.index("--copies")
        named = "_" + options[at + 1]
        del options[at:at + 2]
    said = runpy.run_path(str(ROOT / "tools/plain_rules/cells.py"))
    only = set(options[options.index("--only") + 1:]) if "--only" in options else set()
    options = options[:options.index("--only")] if only else options
    changed = check_same_c.functions_of(Path(after))
    changed = {name for name, text in check_same_c.functions_of(Path(before)).items() if changed.get(name) != text}
    big = ["--big-endian"] if "--big-endian" in options else []
    runs = [subprocess.Popen([sys.executable, __file__, "--layer", str(Path(after).resolve()), *big])]
    copies = []
    for round_, names in ((False, changed - ROUND.keys()), (True, changed & ROUND.keys())):
        names = sorted(names & only if only else names)
        copy = ROOT / f"build/check_cells{named}{'_round' * round_}{'_big' * bool(big)}"
        shutil.rmtree(copy, ignore_errors=True)
        copies.append(copy)
        (copy / "build").mkdir(parents=True)
        shutil.copytree(ROOT / "runtime/include", copy / "runtime/include")
        (copy / "tools").mkdir()
        shutil.copy(ROOT / "tools/c_model.py", copy / "tools")
        tallied(copy / "tools/check_same_c.py")
        if not round_:
            by_places(copy / "runtime/include")
        rules = {**DATA, **ROUND} if round_ else DATA
        had = set()
        for folder, name in ((before, "before"), (after, "after")):
            shutil.copytree(folder, copy / name, ignore=shutil.ignore_patterns("sound", "board"))
            had |= of_the_data(copy / name, rules)
            sprites_apart(copy / name)
        if had != {name for name, one in rules.items() if one}:
            sys.exit(f"check_cells: not in the C any more: {', '.join(sorted(rules.keys() - had))}")
        unlocked(copy / "before", said)
        turned(copy / "after", said, round_)
        if not round_:
            floor_by_places(copy / "after")
        if names:
            print(f"check_cells: {len(names)} functions with the layer's calls {'as they are' if round_ else 'by places'}", flush=True)
            runs.append(subprocess.Popen([sys.executable, str(copy / "tools/check_same_c.py"), str(copy / "before"), str(copy / "after"),
                                          *options, "--only", *names]))
    failed = max([run.wait() for run in runs])
    tally = [line.split() for copy in copies if (copy / "whole.txt").exists() for line in (copy / "whole.txt").read_text().splitlines()]
    never = sorted(name for name, whole, _ in tally if whole == "0")
    unended = sorted(f"{name} ({many})" for name, _, many in tally if many != "0")
    print(f"check_cells: {len(tally) - len(never)} functions compared to their end"
          + (f"; no run of these {len(never)} came to it, only their calls were: {', '.join(never)}" if never else ""))
    if unended:
        print(f"check_cells: runs that did not end and left something else, only their calls compared: {', '.join(unended)}")
    return failed


if __name__ == "__main__":
    sys.exit(main())
