"""
Name:        game_profile.py
Description: what the shared decompiler core (tools/core) needs to know of The Simpsons: where the game is, its
             ROM set, and its settings
Version:     0.1.0
Created:     05-11-2026
Modified:    11-11-2026
Author:      Sebastian Toyos

The core (arcade-decomp: the decompiler, the CPU frontends, the analysis, the checks) is the same for every
game; this module gives it The Simpsons': the repository's root, the ROM set's module (simpsons_rom: the
regions as the board has them), the names the generated files carry, and the settings of each step for both
programs; a setting this module does not give keeps the core's neutral default. The core's frontend for Konami's
053248 is konami_cpu (its decoder, its static analysis with the banks followed, its lift, the translation scaffold
and the decompiler); the Z80's settings are the SOUND_ ones. The reference, kref, runs the original programs on
MAME's cores against the board model (runtime/).
"""
import importlib.util
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent / "core"))

import simpsons_rom as rom  # noqa: E402,F401

ROOT = Path(__file__).resolve().parents[1]


def _set_from_command_line():
    """The set a tool's command line names with --set SET (taken out of it before the tool reads its own arguments),
    or the base"""
    if "--set" not in sys.argv:
        return rom.SET_NAME
    position = sys.argv.index("--set")
    if position + 1 >= len(sys.argv) or sys.argv[position + 1] not in rom.SETS:
        raise SystemExit(f"--set takes one of: {', '.join(rom.SETS)}")
    name = sys.argv[position + 1]
    del sys.argv[position:position + 2]
    return name


# The version the tools work on: the base (simpsons, the set the repository is made from) unless the command line says
# --set SET, another of simpsons_rom.SETS. A version's tools read its ROM (rom/SET.zip) and its symbols
# (build/versions/SET/symbols.txt and sound_symbols.txt, which tools/match_version.py writes from the base's and
# versions/SET/'s), write what they make in build/versions/SET, and take its own places (versions/SET/profile.py) in
# place of the base's below
SET = _set_from_command_line()
VERSION = SET != rom.SET_NAME
BUILD = ROOT / "build" / "versions" / SET if VERSION else ROOT / "build"
ROM = ROOT / "rom" / f"{SET}.zip" if VERSION else ROOT / "rom"
SYMBOLS = BUILD / "symbols.txt" if VERSION else ROOT / "symbols.txt"
SOUND_SYMBOLS = BUILD / "sound_symbols.txt" if VERSION else ROOT / "sound_symbols.txt"
# the C of the version (tools/decompile.py, decompile_sound.py), checked against its own scenarios; src/ is the C of
# every version in one (tools/merge_versions.py)
SOURCE = ROOT / "build" / "versions" / SET / "src"
MERGED = ROOT / "src"
ASSETS = BUILD / "assets" if VERSION else ROOT / "assets"                # tools/extract_assets.py's
CONTROLS = ROOT / "tests" / "controls" / SET if VERSION else ROOT / "tests" / "controls"
SCENARIOS = ROOT / "build" / f"scenarios_{SET}" if VERSION else ROOT / "build" / "scenarios"
# the runs by frames (the decompiled game's pace: the index says how much of each function they ran)
FRAME_SCENARIOS = SCENARIOS if VERSION else ROOT / "build" / "scenarios_frames"
READS = BUILD / "reads"                         # kref --rom-reads of the scenarios, a folder each
LISTING = BUILD / "listing"                     # the analyses' listings and reports
GENERATED = BUILD / "generated"                 # the translation scaffold (tools/recompile.py)
DECOMPILE_REPORTS = BUILD / "decompile"         # the decompiler's index.txt and unnamed_addresses.txt
SOUND_REPORTS = BUILD / "sound"                 # the sound decompiler's listing, index and timing.txt
SOUND_TIMING = SOUND_REPORTS / "timing.txt"
# src/: the C of the versions in one (tools/merge_versions.py, the core's): each version's tree, in the order of the
# runtime's simpsons_version (machine.h: the base, the 2 players World, the 2 players Japan), with the suffix of its
# variants' copies (NAME_4p, NAME_2p, NAME_2pj); the C expression that tells the version the game runs, which picks a
# variant's copy and an address (VERSIONED); and the structures whose versions differ only in their union's views,
# merged as one
MERGE_VERSIONS = ((rom.SET_NAME, "4p", ROOT / "build" / "versions" / rom.SET_NAME / "src"),
                  ("simpsons2p", "2p", ROOT / "build" / "versions" / "simpsons2p" / "src"),
                  ("simpsons2pj", "2pj", ROOT / "build" / "versions" / "simpsons2pj" / "src"))
MERGE_SELECTOR = "simpsons_version"
MERGE_UNIONS = {"sound": ("channel",), "game": ("object",)}    # (the sound program's channel: a view for each effect; the game's object: a view for each family)
GAME = "The Simpsons (arcade, Konami 1991)"     # in the generated files' headers
ROM_SET_TITLE = "The Simpsons (simpsons, 4 Players World, set 1)"
CPU = "053248"                                  # Konami's 6809-derived CPU (MAME's konami_cpu_device)
BINARY = "simpsons"                             # its executables: simpsons_game_headless, simpsons_headless
GUARD = "SIMPSONS"                              # the generated headers' include guards: SIMPSONS_GAME_H...
REFERENCE = "kref"                              # the reference (tools/core/konami/reference, kref_053248.cpp)
DISASSEMBLER = "konami_cpu.disassembler"        # the 053248's decoder (checked against MAME's at every offset)
ANALYSIS = "konami_cpu.analysis"                # its static analysis, the banks followed
STATIC_ANALYSIS = True
DATA_WALK = "data_walk"                         # the data the engines read, walked (tools/data_walk.py)
# ... and the places of the program it starts from: the engines whose reads in the scenarios it is checked against
# ([first, stop) each: the sprite engine in draw_object, the map engine, the palette effects' requests, the palettes'
# loads, the spawns); the fixed program's text printer (print_text, erase_text, and the one by a colour); the stories'
# operations (story_actor_operations, bank 1F) and where their handlers go back to the loop (story_actor_continue,
# story_actor_finish_frame: the next frame); the routines that take a record in a register (an object's setup,
# set_hit_box, story_put_object, spawn_child_object, and the child object of 6 bytes)
DATA_ENGINES = ((0x079B02, 0x079E39), (0x07C5A2, 0x07C931), (0x07BB12, 0x07BDE6), (0x07BF51, 0x07BF94),
                (0x07C954, 0x07CA50))
FIXED_PRINTER = (0x07936D, 0x079384, 0x07939B)
STORY_OPERATIONS = 0x03F000
STORY_LOOP = (0x03E67C, 0x03E67F)
RECORD_ROUTINES = (0x07D132, 0x07D1B7, 0x0277D6, 0x07CA8A, 0x07CA9E)
RESET_BANK = 0                                  # the bank the board's reset selects (MAME's machine_reset)
# the direct page byte the program keeps the bank it chooses in (LDB #n; STB <$0E; SETLN <$0E: the CPU cannot read
# its own lines back)
BANK_SHADOW = 0x0E
# The translation scaffold (tools/recompile.py: konami_cpu/translate.py), with frame timing
# (runtime/include/simpsons/frame.h): where the program waits for its next frame (the main loop with no job, the boot
# waiting for the FIRQ, then for the test switch to be let go), and where the IRQ handler takes the DMA's FIRQ
TRANSLATOR = "konami_cpu.translate"
FRAME_WAITS = (0x0789D1, 0x078817, 0x078882)
FIRQ_POINT = 0x078F7A
# The game's code the board puts its own in place of (runtime/src/board_code.c): where it starts, the board's function,
# and where the game's code goes on after it. The boot's ROM test adds up the program's chips, which the game does not
# have: the board gives the sums the program keeps for good chips.
REPLACED_CODE = {0x078E68: ("sum_rom_bytes", 0x078E7A)}
# The direct page: the boot sets it to 48 at 07871B (LDA #$48; PUSHS A; PULLS DP), before any instruction reads through
# it, and nothing changes it after (an interrupt's RTI pulls the 48 it pushed): <$xx is the work RAM at 48xx
DIRECT_PAGE = 0x48
DIRECT_PAGE_SET = 0x07871B

# The decompiled program (tools/decompile.py: konami_cpu/decompile.py; it runs on runtime/src/game_program.c): the
# frame waits by name (simpsons/frame.h), and when src/ was first written
DECOMPILER = "konami_cpu.decompile"
# (FRAME_WAITS' places in the fixed program, in order: FRAME_WAIT_NAMES, at the end, keys them by their CPU address)
FRAME_WAIT_MACROS = ("SIMPSONS_FRAME_WAIT", "SIMPSONS_BOOT_WAIT", "SIMPSONS_SWITCH_WAIT")
DECOMPILED = "06-11-2026"
# The noise meter (tools/noise_report.py): the 053248's registers, which the C names its values after until a line
# names them (a, b, d, x, y, u), and the names made of an address (sub_078E68, unused_020686) counted as such
NOISE_REGISTERS = r"(?:[abdxyu]|r\d+)"
# ... and the ones of those (and of the flags' variables) that only pass a value along counted apart, as faithful:
# the handlers reached through step tables with no length hand D, U, X and the carry on to each other
NOISE_PASSED_VALUES = True
# ... and the plain stack the emitter gives a function's first stack slot when the name is free, counted with the
# stack_N ones (it is no name either)
NOISE_PLAIN_STACK_SLOTS = True
ADDRESS_NAMES = True
# ... and the routines that work on memory by its address, whatever is there (a test, a sum, a clear, a fill, a copy),
# whose memory reached through an address they work out is the original's (the faithful measure): function -> why.
# A clear of a stretch of RAM is the CPU's BMOVE from its first byte, zeroed, onto the next (a loop of mem_read8 and
# mem_write8); a routine that clears or copies a stretch as one step among others is not one of these
MEMORY_ROUTINES = {
    # the boot's: it tests the RAM at 5D00-5FFF with patterns written and read back, then clears 4000-5FFF, the
    # K052109's RAM at 1840-19FF and 3840-39FF, the palette jobs (3C00-3FFF), the sprite RAM and the palette RAM with
    # BMOVE (0787A8-0787F0), marks the sound and job queues free a word at a time and copies the default high scores
    # over the table
    "boot": "the reset: tests, clears and fills the RAMs and copies the default high scores by their addresses",
    "test_ram_words": "the boot's RAM test: FFFF, AAAA, 5555 and 0000 written and read back at each word it is handed",
    "test_ram_bytes": "the boot's palette RAM test: FF, AA, 55 and 00 written and read back at every other byte it is "
                      "handed",
    "BOARD_ORIGINAL": "the sum of the program's bytes the ROM test hands it, read by their address (the board puts its "
                      "own in its place)",
    "test_sum_tile_rom": "the test mode's ROM check: the sum of a tile ROM's bytes, read at every 4th byte of the "
                         "K052109's window at 2000, 2048 a page for 64 pages",
    "draw_boot_pattern": "fills the text layer's middle with a pattern of tiles a word at a time, row by row",
    "set_check_colours": "fills two runs of the palette RAM with one colour each a word at a time (white from 0400, "
                         "red from 0420)",
    # the objects: 0x60 bytes each, cleared a word at a time, a pointer moving through them (no field)
    "clear_objects": "clears the 33 objects from 4A40 to 56A0 a word at a time, giving each its sprites' place "
                     "(field 59)",
    "clear_enemy_objects": "clears list 0's 8 objects (4F80) a word at a time but for the ones lending their sprites, "
                           "keeping field 59",
    "clear_list_1_objects": "clears list 1's 10 objects (5280) a word at a time but for the ones lending their "
                            "sprites, keeping field 59",
    "clear_child_objects": "clears list 2's 6 objects (4D40) a word at a time but for the ones lending their sprites, "
                           "keeping field 59",
    "take_free_object": "clears the free object it finds in a list a word at a time, keeping field 59",
    "find_free_object_from_4d40": "clears the free object it finds from 4D40 a word at a time, keeping field 59",
    "story_clear_player": "clears the 47 bytes of a player's object from field 28 on, a byte at a time",
    # the video's RAMs, cleared or filled a word at a time
    "clear_layer_a": "clears layer A's tiles and colours (2800-2FFF, 0800-0FFF) a word at a time",
    "clear_layer_b": "clears layer B's tiles and colours (3000-37FF, 1000-17FF) a word at a time",
    "clear_text_layer": "clears the text layer's tiles and colours a word at a time and fills its side columns with "
                        "tile 3F",
    "clear_sprites": "clears the sprite RAM (2000-2FFF) a word at a time",
    "dream_wave_straighten": "fills layer A's 256 line scrolls (1A00) with one value a word at a time",
    "palette_job_clear": "clears the palette RAM's ranges its job names (palette_clears) with BMOVE",
    "load_palettes": "copies palettes of 16 colours a word at a time from where it is told in bank 2D into the "
                     "palette RAM",
    # the resets between the game's parts: stretches of variables cleared with BMOVE, wherever their names are
    "reset_for_stage": "clears the stage's variables (4870-48FF) with BMOVE",
    "reset_sprites_and_objects": "clears the K052109's RAM the game keeps variables in (1840-18FF) and the palette "
                                 "jobs (3C00-3DFF) with BMOVE",
    "reset_for_play": "clears the game's variables (4860-48FF, 3840-386F) with BMOVE",
    # copies of settings, a byte at a time
    "scene_load_story_settings": "copies the scene's 8 bytes of settings (story_scene_settings) to 1840-1847 with "
                                 "BMOVE",
    "eeprom_load_settings": "copies the EEPROM's settings (68-7D) into the work RAM from 59F0, a byte at a time",
    "eeprom_write_defaults": "writes the factory settings into the EEPROM from 68, read a byte at a time up to an FF",
    # what draws or fills the video's RAMs (tiles, colours, palette, line scrolls) at places it works out or is
    # handed, what works on a variable or a port whose address it is handed, and the sprite engine's readers of
    # streams of varying length (the census of the faithful measure, 29-11-2026)
    "bonus_results_draw_box": "copies the result box's tile rows (bonus_result_box_tiles) and its colour rows to the layer's tile RAM at addresses worked out from the scroll (0212B9 'SUBD', 0212C2 'ADDD #$22C0', the row loops 0212D6-0212F3)",
    "test_screen_check_draw": "fills the tile RAM from 2800 with the crosshatch, 14 rows of 20 pairs of tiles, a word at a time through a moving place (05E0D3 'LDX #$2800', 05E0DD 'STU ,X++')",
    "test_menu_open": "copies the test mode's 8 palettes of 16 colours from test_mode_palettes to the palette RAM places their records name (05E05D 'LDY #$7B6C', 05E060 'LDX ,Y++', 05E065 'BMOVE Y,X,U')",
    "test_colour_row": "writes one colour byte over the tiles' colours of a row, 36 or 18 of them from the row's place in the tile RAM (05E5CC.., 05E5E5 'BSET A,X,U')",
    "test_io_check_run": "reads the four input ports one after another from 1F90 by a stepping address and draws each bit in the tile RAM at places it works out (05E1A5 'LDY #$1F90', 05E1B3 'LDA ,Y+')",
    "test_io_check_open": "blanks the start buttons' row by writing tile pairs 1010 at tile RAM places it works out (the C: 'io_write16(0x24E2u, 0x1010u)')",
    "test_menu_update": "the menu's cursor variable, lines and rows are addresses its page's data gives (05E506 'LDY #$590B' holds the cursor variable's address, 05E509 'LDU #$590D' the lines' table), so the cursor is read and written through them",
    "test_read_setting": "the setting is the address of its variable in the test mode's copy (59F0-5A67), or an EEPROM cell for 5A58-5A67 (05E5E8 'CMPY #$5A58'): read through the address the caller hands it",
    "attract_opening_start": "fills layer A (2800-2FFF) and layer B (3000-37FF) with tile 10 and colour 0, a pair at a time (040059-040072 'LDX #$2800 ... STB ,X+; CLR #$-2000,X')",
    "attract_type_profile_text": "types a profile's letters into the tile RAM, each at the place its text gives (040862 'STB #$-2000,X' colour, 04085D 'STB ,X' tile) and counts them in a counter RAM byte whose address the text begins with (040832 'LDD ,X++; STD <$F3', 04084F 'CMPA [$48F3]')",
    "burns_breakout_break_wall": "fills the stage 8 wall's tiles (from 30AC, rows of the shape the caller gives) with tile 10 and colour 0, a row at a time (03B60C 'LDA #$10', 03B5EC)",
    "bonus_results_print_number": "writes a number's digits as tiles into the tile RAM at the results' place (results_print_place) one place after another",
    "name_entry_draw_picture": "copies a tile picture (a block of width, height, colour then tiles) into the tile RAM, one row at a time",
    "gauge_draw_picture": "copies a gauge picture (a block of width, height, colour then tiles) into the tile RAM, one row at a time (the same picture format as name_entry_draw_picture)",
    "gauges_put_picture": "copies a picture of tiles with a blank border into the tile RAM, one row at a time",
    "gauge_print_count": "writes the tens and units digits of a count as the big digits' two tiles (top at the place, bottom 40 on, colour at -2000 and -1FC0) into the tile RAM",
    "gauge_draw_health": "draws a gauge's health bar as tile pairs (top/bottom, colour at -2000 and -1FC0) into the tile RAM, a step at a time",
    "insert_high_score": "opens a place in the high score table by moving the lower records down a word at a time (079762 'mem_read16(record_place - 8)' ... 079765, from 4980 + 48 up), then copies the new entry's words in",
    "game_start_draw_portraits": "draws the four portraits' 9 x 20 tiles with their colour into the K052109 tile and colour RAM at the places portrait_areas gives (05EE53 'LDU ,X++', 05EE5F 'STB #$-2000,U')",
    "blank_absent_player": "fills an absent player's area of the tile and colour RAM with one tile and colour (0253F6 'STB #$-2000,X; STA ,X+') at the place the player's record gives",
    "dream_wave_draw": "writes the 256 line scrolls of layer A into the K052109's line-scroll RAM from 1A00 a word at a time (02554F 'STD ,X++'), as dream_wave_straighten does",
    "dream_wave_draw_lines": "writes the dream wave's 256 line scrolls into the K052109's line-scroll RAM from 1A00 a word at a time (like dream_wave_draw)",
    "print_check_result": "prints the 3 letters of OK/BAD with a colour into the tile and colour RAM at the place the boot check hands it (079... 'STB #$-2000,X; STA ,X+')",
    "print_bcd_byte": "prints a BCD byte as two tiles with a colour in the tile and colour RAM at the place it is handed",
    "print_bcd_word": "prints a BCD word as four tiles with a colour in the tile and colour RAM at the place it is handed",
    "print_big_text": "prints a text of 2 x 2 tile letters (the place word, the characters, # ends, / next line) in the tile and colour RAM by the places the text gives (0793AC-0793CB)",
    "erase_big_text": "erases a text of 2 x 2 tile letters in the tile and colour RAM by the places the text gives",
    "print_text": "prints a text (place word, characters, # ends, / next line) in the tile and colour RAM by the places the text gives (079379-07937F)",
    "erase_text": "blanks a text's tiles in the tile and colour RAM by the places the text gives (079384-079396)",
    "print_hex_byte": "prints a byte as two hex tiles with a colour in the tile and colour RAM at the place it is handed",
    "test_io_check_draw_bit": "draws one bit of the I/O test as a tile in the tile and colour RAM at the place it is handed (05E1.. 'STB #$40,X', '#$-1FC0,X')",
    "test_print": "prints a test mode text (letters, place, line and variable commands) by its address in the tile RAM, reading the text's bytes and the variable a command names (05E656 'LDA ,U+', 05E6D6 'LDX ,U++; LDA ,X')",
    "test_print_hex": "prints a byte as two hex tiles in the tile RAM at the place it is handed",
    "test_write_setting": "writes the setting at the address it is handed: a work RAM byte or (5A58-5A67) an EEPROM cell by its offset from 59F0",
    "test_sound_test_next": "steps the sound test's number variable it is handed (the effect or the music number: 05E2.. 'LDA ,X; INCA; STA ,X') with a wrap at its last",
    "test_print_rom_ok": "draws 'OK' in the tile and colour RAM at the place the ROM check hands it",
    "test_print_rom_bad": "draws 'BAD' in the tile and colour RAM at the place the ROM check hands it",
    "draw_tile_picture": "draws a tile picture (its width, height, colour and one tile a byte) into the tile and colour RAM at the place the picture's record gives (07C552 'STB #$-2000,X')",
    "draw_block_column": "writes a map block's 4 tiles of a column with their colour into the tile and colour RAM at the place it is handed (07C6CE 'STB ,X; STB #$-2000..')",
    "draw_block_row": "writes a map block's 4 tiles of a row with their colour into the tile and colour RAM at the place it is handed",
    "palette_effect_forward": "sets the colours of an effect's step in the palette RAM at the places the step names (07BD57 'LDY ,X++; LDD ,X++; STD ,Y')",
    "palette_effect_backward": "sets the colours of an effect's step backwards in the palette RAM at the places the step names (07BD57 'LDY ,X++; LDD ,X++; STD ,Y')",
    "request_white_flash": "fills the palette RAM's colours (0C00, 256 words) with white a word at a time (07BC17 'STD ,X++', as set_check_colours does)",
    "palette_job_white_flash": "fills the palette RAM's colours (0C00, 256 words) with black a word at a time (07BECB 'STD ,X++')",
    "update_controls": "reads the input port it is handed (1F90-1F93, the four players' ports the IRQ passes in U) and keeps its changes in the player's player_input",
    "draw_object": "the sprite engine's reader of animation frames: follows a frame's records (flags, time, sprite list; jump and next-animation records, 079B74-079BC8) in the bank window the object's kind chose, by address",
    "write_object_sprites": "the sprite engine's reader of a frame's sprite list (code word, colour and size bytes, offsets), a byte stream whose length varies with the object's attributes and zoom (079C05-079D72), writing the sprite entries",
}
# The program's data read through the pointers the program keeps, by name (konami_cpu/emit.py): the values a pointer
# walks (symbols.txt elements lines) read one at a time at their address, NAME(p), and a record reached by a pointer
# moved any number of bytes, STRUCT(p + n)->field, as the records' copies are made from where they are read
ELEMENT_READS = True
# a table of records the code reads from one record before its start, its numbers counting from 1: bank 1C's team
# moves (0393xx: by the two players' characters, (first x 4 + second) x 8 from 7EA9, the table at 7EB1)
RECORDS_BEFORE = 1
# the data the fixed program reads in the window of a bank it chose by a table, whatever the bank: the sprite engine
# (079AE9) reads the animation set index at 6000 of the bank animation_sets gives the object's kind (079B11 "LDB ,U+;
# STB <$0E; SETLN <$0E", 079B3E "LDU #$6000; CLRA; LDU D,U")
WINDOW_ELEMENTS = {0x079AE9: {0x6000: "animation_set_index"}}
# The objects: 0x60 bytes each, 33 of them one after another from 4A40 (symbols.txt's struct object): the 4 players'
# (4A40 + C0 x player, each with its partner at +60: 07D30C "LDU #$4A40") and the 4 lists the objects' dispatchers run
# (object_lists, 07EFF8: 4D40 x 6, 4F80 x 8, 5280 x 10, 5640 x 1, each list right after the one before). The
# dispatchers hand each handler its object in X (07CB62 "LDX #$4F80" ... "JSR [A,U]")
STRUCT_ARRAYS = {"object": (0x4A40, 33)}
OBJECT_REGISTER = "x"
# an object at a fixed address that is of one family in some functions only: the list at 5640 (one object, the
# stage's events) is the story actor in the stories' routines and stage 2's and 8's events (03E804 "LDX #$5640; LDA #$38; STA #$30,X; LBRA $605A":
# a scene's actor started on its script), whose fields an access by its address reads by the family's names (the
# players' objects at 4A40 + C0 n are not always the player family's: the bonus games' objects are there too)
INSTANCE_FAMILIES_BY_FUNCTION = {(0x5640, "story"): "story_actor", (0x5640, "stage_2_events"): "story_actor",
                                 (0x5640, "stage_8_events"): "story_actor"}
# and the players' objects in the routines that reach them by their address (story_actor_drop_players_held, the
# rock in the gorge and the stage 8 watcher waiting for a player's pose), the results' boxes in list 0's slots in
# bonus_results_read_places (symbols.txt's batch 4 has the evidence of each, as "# instance" lines)
INSTANCE_FAMILIES_BY_FUNCTION.update({(0x4A40 + 0xC0 * number, prefix): "player" for number in range(4)
                                      for prefix in ("story_actor_drop_players_held", "gorge_rock_start",
                                                     "belly_dancer_watcher_wait_signal")})
INSTANCE_FAMILIES_BY_FUNCTION.update({(0x4F80 + 0x60 * (2 * number), "bonus_results_read_places"): "bonus_results"
                                      for number in range(4)})
OWN_OBJECT_POINTERS = True     # (the object register is the family's object in the pointer analysis too)
NESTED_FAMILIES = True         # (a family's view takes the fields of the families its name extends)
# names by use, as TMNT's: a parameter or result takes the name of the structure read through it, or of the variable
# every caller hands it; a variable stored into, or compared with, one field only takes its name; a constant stored
# into a field typed as a number is a number
PARAMS_BY_USE = True
PARAMS_FROM_CALLERS = True
NAMES_BY_STORES = True
NAMES_BY_COMPARISONS = True
NUMBERS_BY_FIELD = True
# the data flow by part, as TMNT's (konami_cpu/decompile.py): what a function reads to hand back a register, part by
# part (D's bytes, X's); a register written with an operation that leaves some of its parts writes only the others;
# what a function hands back is only what its callers read, once everything is known; a web two local lines name
# takes the name of its definition first in the program (the same C whatever the order of a set)
PASSES_BY_PART = True
UNCHANGED_PARTS = True
NARROW_OUTPUTS = True
CHOSEN_IN_ORDER = True
# the least outputs (dataflow.least_outputs): a step's handlers and the steps hand D, X and U back to each other through
# their tables with no caller that reads them (1587 of 1803 outputs): they are no results, and their callers pass
# nothing for them
LEAST_OUTPUTS = True
# what the registers carry from one routine to a later one that no call links to it (konami_cpu/decompile.py carry,
# decompiler/carried.py) is in global variables: the object lists' runners hand each handler what the handler before
# left in Y, which C would otherwise pass through hundreds of functions as a parameter and a result
CARRIED_REGISTERS = True
# (Y only: U carried too was a global the C used 3886 times as the pointer it is in most routines, with 65 more
# reads through it untyped and 1800 more lines: worse to read)
CARRIED_REGISTER_NAMES = ("y",)
# a parameter a function reads for itself, or a result it works out, stays its own; the carried value crosses by a copy
CARRIED_CUTS = True

# The Z80 sound program (072-e03.6g: 0000-7FFF fixed, 16 KB banks at 8000-BFFF by FE00, which the Z80 only reads as
# data; its RAM at F000): the reset (IM 1, then 0923), the interrupt (0038, from the 053248's read of 1FC4) and the
# NMI (0066, a RETN: the K053260's, which only wakes it), and the jumps through registers followed by what the
# registers hold
SOUND_ENTRIES = {0x0000: "func", 0x0038: "func", 0x0066: "func"}
SOUND_CODE_END = 0x8000
SOUND_FOLLOW_VALUES = True
SOUND_DATA_WALK = "sound_data_walk"             # the music the driver reads, walked (tools/sound_data_walk.py)
# ... and the driver's instructions that read the tracks, the songs' tables and the patches, which --reads checks
# the walk against
SOUND_DATA_READERS = (0x0359, 0x0366, 0x0368, 0x03D0, 0x03D2, 0x495D, 0x0C76, 0x0C80, 0x0C87, 0x0C8C, 0x0C93, 0x0C9A,
                      0x0CA1, 0x0CAB, 0x0CB2, 0x0CB7, 0x0CBE, 0x0CC5, 0x0CCC, 0x0CD6, 0x0CDD, 0x0CE2, 0x0CE9, 0x0CF0,
                      0x0CF7, 0x0D01, 0x0D08, 0x0D0D, 0x0D14, 0x0D1B, 0x0D22)
# The decompiled sound program (tools/decompile_sound.py; it runs on runtime/src/sound_cpu.c and sound_board.c): the
# Z80's own RAM (F000-F7FF) holds its variables and its 12 channel records, the program ROM (0000-7FFF) its tables,
# which the game loads by name from its assets; the board's chips are registers on the Z80's bus: the YM2151 (F800-
# F801), FA00 (a write arms the NMI), the K053260 (FC00-FC2F, its first four the ports with the 053248) and the bank
# of 8000-BFFF (FE00)
SOUND_RAM_AREA = (0xF000, 0xF800)
SOUND_ROM_AREA = (0x0000, 0x8000)
SOUND_HARDWARE = [(0xF800, 0xF802, "FM"), (0xFA00, 0xFA01, "NMI_ARM"), (0xFC00, 0xFC30, "PCM"),
                  (0xFE00, 0xFE01, "SOUND_BANK")]
SOUND_NOTES = {
    "variables": ["/* the sound program's variables and channel records, in the Z80's RAM (F000-F7FF) */"],
    "scoped": ["/* RAM as one family of functions uses it */"],
    "tables": ["/* data in the program ROM the code reads, which the game loads from its assets */"],
    "hardware": ["/* the board's registers on the Z80's bus: the YM2151, FA00 (the NMI's arming), the K053260 with",
                 "   the ports between the two CPUs, and the bank of 8000-BFFF (read and written through the bus) */"],
}
SOUND_BLOCK_FETCHES = False                     # no LD A,R: the refresh register is never read
SOUND_INTERRUPT_WINDOWS = True                  # the main loop lets the 053248's command in for four NOPs only (EI ... DI)
SOUND_STACK_RESTARTS = True                     # the failed self test loops back to its own LD SP (0B28)
SOUND_CREATED = "06-11-2026"                    # when src/sound/ was first written (its files' headers)
# the registers the whole program keeps (global variables in C, by sound_symbols.txt's register lines): the self test
# leaves its results in the other bank's AF', BC', DE' and HL' (09E6-09FA, 0771-0785, 081F-0833), which the commands
# F1-F7 hand back to the 053248 (04BE-0533)
SOUND_CONTEXT = ("a_alt", "bc_alt", "de_alt", "hl_alt")
SOUND_LOADED_TABLES = True                      # the tables the C reads by name, which the board sets (src/sound/tables.c)
SOUND_TABLES_USED_ONLY = True                   # only the ones the C reads: ld bc,$0007 (a count) names none
SOUND_COUNTED_FROM_ONE = True                   # tables read from an element before them: effect_priorities[i - 1]
SOUND_NAMES_BEFORE_TABLES = 2                   # the base of a table indexed from past its start: effect_levels from level 1
SOUND_TABLE_REGISTERS = True                    # a table read through HL ("ld hl,TABLE; add hl,bc; ld e,(hl)"), by its name
# the handlers the program stores in its channel records (+43) and switches on (run_channel's JP (HL)), by name
SOUND_CODE_VALUES = True
# ... those an "ld hl,HANDLER" hands set_channel_handler (0C33: "ld hl,$436A; jp $0C33", stop_channel 0C30 "ld
# hl,$0C39" runs into it): a function's address loaded for something else is a number (self_test_failed 0B28 "ld
# bc,$1000", a delay; fm_effect_33_retrigger "ld hl,$1208", a pitch)
SOUND_HANDLER_SETTERS = (0x0C33,)
# a pitch is a number, whatever data of the program ROM is at that address (fm_effect_0e "ld hl,$1400; ... call $0DE8"
# would read as a place in a patch): what set_pitch and pcm_set_pitch take in HL
SOUND_NUMBER_ARGUMENTS = {"set_pitch": ("hl",), "pcm_set_pitch": ("hl",)}
# the Z80 writes a record's words a byte at a time: two constant bytes stored at a field and the next are the field's
# word ("ld hl,$0600; ld (ix+$02),l; ld (ix+$03),h": pitch = 0x600; start_music_track 4255 "ld (ix+$3a),$FF; ld
# (ix+$3b),$FF": time = 0xFFFF), or the two fields' bytes (z80/pairs.py)
SOUND_JOIN_CONSTANT_STORES = True
# ... and a word of a record moved in HL ("ld l,(ix+$02); ld h,(ix+$03); add hl,de; ld (ix+$02),l; ld (ix+$03),h") is
# the word, not its two bytes (z80/pairs.py: the pair is not split into its bytes for that)
SOUND_WORDS_IN_MEMORY = True


def own_values(name):
    """A version's own values for the tools ({setting: value}, versions/NAME/profile.py's upper-case names), {} for
    the base"""
    path = ROOT / "versions" / name / "profile.py"
    if name == rom.SET_NAME or not path.exists():
        return {}
    spec = importlib.util.spec_from_file_location(f"profile_{name}", path)
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return {key: value for key, value in vars(module).items() if key.isupper()}


def earlier_program():
    """The program a version's chips were written over (coverage.py's residue: where the version's code got shorter,
    the earlier build's bytes are left after it): the set its profile names (EARLIER_SET), the base's by default; None
    for the base"""
    if not VERSION:
        return None
    return rom.build_program(rom.load_set(ROOT / "rom" / f"{globals().get('EARLIER_SET', rom.SET_NAME)}.zip"))


def version_places(values):
    """The places of the 053248 program a set's settings name, in one order ([(setting, place)]): tools/match_version.py
    checks that a version's are where the base's went. The frame waits, the FIRQ's point, the direct page's setting,
    the code the board replaces and where the game goes on after it, the routines that read a bank's window, and the
    data walk's"""
    return ([("FRAME_WAITS", place) for place in values["FRAME_WAITS"]]
            + [("FIRQ_POINT", values["FIRQ_POINT"]), ("DIRECT_PAGE_SET", values["DIRECT_PAGE_SET"])]
            + [("REPLACED_CODE", place) for start, (_, after) in sorted(values["REPLACED_CODE"].items())
               for place in (start, after)]
            + [("WINDOW_ELEMENTS", place) for place in sorted(values["WINDOW_ELEMENTS"])]
            + [("DATA_ENGINES", place) for engine in values["DATA_ENGINES"] for place in engine]
            + [("FIXED_PRINTER", place) for place in values["FIXED_PRINTER"]]
            + [("STORY_OPERATIONS", values["STORY_OPERATIONS"])]
            + [("STORY_LOOP", place) for place in values["STORY_LOOP"]]
            + [("RECORD_ROUTINES", place) for place in values["RECORD_ROUTINES"]])


def sound_version_places(values):
    """The places of the sound program a set's settings name, as version_places does for the 053248's: the
    routines that set a channel's handler, the instructions that read the music"""
    return ([("SOUND_HANDLER_SETTERS", place) for place in values["SOUND_HANDLER_SETTERS"]]
            + [("SOUND_DATA_READERS", place) for place in values["SOUND_DATA_READERS"]])


# the programs tools/match_version.py carries to a version: the CPU's versions module, its symbols, the ROM builder
VERSION_PROGRAMS = (("konami_cpu.versions", "symbols.txt", "build_program"),
                    ("z80.versions", "sound_symbols.txt", "build_sound"))

# (the version's own places in place of the base's; the frame waits' names by the CPU address of each)
globals().update(own_values(SET))
FRAME_WAIT_NAMES = {place & 0xFFFF: name for place, name in zip(FRAME_WAITS, FRAME_WAIT_MACROS)}
# The 12 channel records (sound_symbols.txt's array line) are structures at a fixed address too: an access by the
# address of a field of one reads that field, by the name of its chip's channel (sound_main 0A4D-0AF4 gives each its
# own: "ld ix,$F003; ld (ix+$40),$00" up to "ld ix,$F373; ld (ix+$40),$0B"; F003-F233 the YM2151's 0-7, F283-F373 the
# K053260's voices 0-3)
SOUND_INSTANCES = True
SOUND_NAMED_BASES = {0xF003: "FM_0", 0xF053: "FM_1", 0xF0A3: "FM_2", 0xF0F3: "FM_3", 0xF143: "FM_4", 0xF193: "FM_5",
                     0xF1E3: "FM_6", 0xF233: "FM_7", 0xF283: "PCM_0", 0xF2D3: "PCM_1", 0xF323: "PCM_2",
                     0xF373: "PCM_3"}
# every handler runs on its record in IX (run_channel 0C1B-0C21 "ld l,(ix+$43); ld h,(ix+$44); jp (hl)"): what an
# effect or a drum keeps in +00-+07 means one thing to each (sound_symbols.txt's scoped lines, by the families of the
# handlers' names), and +46-+4F one thing to the YM2151's records and another to the K053260's (the pcm family)
SOUND_FAMILY_STRUCT = "channel"
SOUND_OBJECT_REGISTER = "ix"
SOUND_NESTED_FAMILIES = True
# sound_main sets up the K053260's records by their addresses (0A8D-0B0D "ld ix,$F283 ... ld (ix+$4a),l; ld
# (ix+$4b),h; ld (ix+$4c),$FE"...): what it writes there are the pcm family's fields
SOUND_INSTANCE_FAMILIES = {(0xF283, "sound_main"): "pcm", (0xF2D3, "sound_main"): "pcm",
                           (0xF323, "sound_main"): "pcm", (0xF373, "sound_main"): "pcm"}
# the names of what the code does with a value (decompiler/emit.py, as the 053248's PARAMS_BY_USE and the rest): the
# record a handler runs on is its channel, a value stored into one field only is what that field holds, a loop's DJNZ
# counts its count
SOUND_PARAMS_BY_USE = True
SOUND_NAMES_BY_STORES = True
SOUND_PARAMS_FROM_CALLERS = True
SOUND_NAMES_BY_COMPARISONS = True
SOUND_LOOP_COUNTERS = True
# a value a function keeps as it is and hands to a routine is what that routine calls it (fm_effect_01_move_pitch:
# "ld (ix+$02),l; ld (ix+$03),h; call $0DE8", the pitch)
SOUND_NAMES_PAST_STORES = True
