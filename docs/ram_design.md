# The game's state as C has it

The game's state is C's own. `struct game` has its records and its variables by name, the links between them are C
pointers, and nothing in it is where it is because the board had it there. To go on comparing every frame with the original's,
the pointers and the fields are turned back into the original's places and bytes, and only when they are compared. OutRunners
(`outrunners-decomp`) does it the same way. The next platform is the Sega Saturn: big endian, and an SH-2 stops on a 16-bit
access at an odd address, so no field may be at one.
What the original keeps at each place is in [ram_inventory.md](ram_inventory.md).

All of it is written, and compiled on 31-12-2026: the 17 scripts that play the game are the same as the reference. What is still known by its
place is the colours of the tiles (`game/memory.h`, 0000-17FF: the drawing layer's to take). The program's data have names and
types of their own (`by_name.py`), and a link to them is a pointer of the state as any other.

## The rules of the records

- **One declaration.** A native structure is not packed and is the same for both byte orders. Its fields are where the compiler
  puts them.
- **One thing, one field.** Several kinds of object have the same bytes of the original for things of their own. Two names for the
  same bytes *by the same width* are one field, whatever the kind: the structure has them at one offset, in a union with a view a
  kind. By another width they are apart: a byte of one kind and a word or a link of another over it are two fields.
- So a kind may not have the same bytes by two widths: what it writes by one it would not find by the other. The generator stops
  where a kind does (`native.py`, `Record.view`).
  A player's hands are the exception, by hand: `player.held` is an object, or `player.weapon` a number, and never both.
- **Nor what every object has.** The same holds for a kind's field over one that is every object's (`target`, `hit_box`, `parent`,
  `enemy_class`), and for what one move of an enemy keeps over what another kept. The generator does not see those:
  `tools/check_shared_bytes.py` does. Where one object has both, the C says what the original's byte is by then (the next section).
- **Nothing is `NULL`.** The original's 0. A place that the original takes for an object's and is none of the 33 is `NULL` too.
- **Order.** Where the original does arithmetic with a place it is the array's: `object + 1`, `object - game.objects`.

## The projection

`runtime/src/projection.c`, over a table that the generator writes from the structures (`src/state_places.c`): of each field its
offset, the original's place in the record, whether it is a byte, a word or a link, how many there are, and what the link leads to.
`state_project` puts them in the original's order, high byte first: the bytes, over them the words, over them the links, and
each only if it is not 0, because of those over the same bytes only the kind's own is not. A link to the program's data is given the
number of the original's place by `game_data_number` (`runtime/src/data_numbers.c`, which the ports load only to compare). Who asks for it: the state's
hash and `--dump` (`runtime/src/game.c`), and the plays of the checks. The game reads none of it.

Two more go the other way, for the checks and for a controls' script: `state_take` sets the state from the original's bytes, and
`state_poke` puts one byte of the original's in it (`poke` in a script, `game_poke`).

The game itself goes from no place to an object, nor from an object to its place. The program's data has none: what it says of an object is
the object's number (`ram_addresses`, below).

## What the original does by accident, and what the C says

- **A picture that fills the last slot there is.** When a frame has written the eighth sprite of a block, `write_object_sprites` goes on at
  the sprites of the object that lends more. A frame of exactly 8 sprites has borrowed none, and one of 16 has used all of the one it
  borrowed: the original follows a link that is 0 and takes its place from 0059-005A, the colours of two of the text's cells. They are 0
  at the end of every frame of the 16 plays, so it goes on over the colours of the text's first cells, and the C starts from there. If the
  object is in the air its shadow is written there, an entry of 16 bytes at 0000; then what looks like sprites left over is taken off
  (the first two bytes of each entry whose first is not 0), up to the eighth. An enemy with no target reads its state, its attributes and
  its x from those same bytes. The C does it by name (`end_sprites_in_colours`). No sprite of the picture itself can go
  there: one with more than 8, its shadow counted, has somebody's slots or is not drawn (`write_frame_sprites`), and none has more than
  16. Left out: after eight entries that all look like sprites the original would follow the word at 007E too, which is 0 in those plays as well.
- **What a player holds, when it is nothing.** `player_place_carried_above` and its like write the place and speed of what is held
  without asking whether there is any: with nothing, over the text's colours 06 and 0C to 1A. In the C that is nobody (`object_or_nobody`).
- **Nobody's x and y.** Two functions of the balloon and two of a boss read the x and y of an "object" at the place
  that a table of the program has. The C gives them an object of nobody's with the numbers that are there (`plain_rules/by_name.py`).
- **A parameter nobody sets.** `player_run_state` is given what a register has, for `player_team_attack_homer`, which
  reads it only when the players are stopped. There the partner is let go of first and the state with it, so it is never read.
  The C has no such parameter and takes the player's partner. This is an argument over the code and not something a check has seen.
- **What another routine left in the scratch.** `draw_tile_picture` reads `picture_blank` (48F4) and nobody sets it on the way: it finds
  what the last to use the byte left there. The names that may be that one (7) stay in the state for it, and a player who joins, whose score goes
  over that byte, writes both (`player_join`).
- **An enemy with no target.** Some kinds go straight to think (stage 6's knight, the clown on a ball), or can be hit, before they have
  looked for one, and for 16 frames their target is place 0: the first of the text's colours, as an object. The C gives any enemy with none
  that one while it runs (`run_enemies`: `game.nobody`), and
  one that looks again when no player is left in play and none was ever the least attacked (`enemy_choose_target_again`). Four bosses have a target of their own and look at the
  last one before they have any: the same loop sees to theirs (`enemy_target`).
- **A strip past a map's end.** The original finds a small number after a map's last strip (and before the first one of most), takes it for its address and so
  the colours of the text's first tiles for its cells: what the lines above leave at `0000`-`001D` may be a block of the map, and of the floor. The C reads them by
  their cells (`map_strip_cells`, `floor_pattern_cell`): [native_video.md](native_video.md#what-a-map-reads-past-its-end) has the maps, the numbers and what is left out.
- **The other links that lead to none.** Each goes by the same object (`object_or_nobody`): the goons' bomb gives back a target it never had
  when it goes off the screen; an enemy that a player broke free of is hurt with nobody that hit
  it; stage 3's second boss is knocked away with the first, which is the one that was hit; the fireman takes the priority of whoever
  put him in, and nobody did; a thing that a player bends down for has no holder yet; and a zombie may rise with nothing to drift to.
- **A time that starts from another's.** After bonus stage 2's game it waits for a byte to be 64, and the byte is the low one of the time
  that the instructions had: what a button that skipped them left there. The C counts in that byte (`bonus_2_wait`).
- **The last boss's random number.** It is where an enemy has its target, and the boss looks for the nearest player: the number goes on
  from the place of that player's object. The C says so (`stage_8_boss_choose_way`, `stage_8_boss_face_nearest_player`).
- **The saxophone's count of throws.** It is the high byte of the place of its hit box, so it starts at 7E and not at 0. The C has
  the word it counts in, from that number (`flying_saxophone_setup`).
- **Which enemies are counted.** `run_enemies` counts those whose class (byte 42) is not negative. Three kinds have something else there:
  the low byte of the place of stage 3's other boss, the high byte of the x a scripted object waits for, and the low byte of a count of
  frames of Burns's robot. The C gives the class that byte after each has run.
- **What is left at bytes that nobody goes by again.** Stage 3's second boss counts from the high byte of the place of the first, and a fat
  goon's direction goes over half of a speed. Only the comparison sees them.
- **What the last job left in a slot of the palette's.** A slot is taken again without being cleared, and a job has the bytes of another kind's
  things over its own. `start_palette_job` clears of the last one what the new one goes over, and no more: a fade goes on from the range the
  last job was at, and a job that goes over the high byte of an effect's step leaves the low one (`last_effect.step`, which the projection
  gives as the byte it is: `STATE_DATA_LINK_LOW`).
- **What a time or a number leaves for the next one there.** The bombs' random number goes over the door that stage 8 keeps, and the end of a
  story clears both (`stage_8_boss_start`, `story_actor_remove`). What a skipped bonus leaves of its time is where the attract has two
  waits (`end_game`). The EEPROM's routines work in three bytes that are three of the 22 settings, which nobody goes by
  (`eeprom_load_settings`).
- **A parent that is no object.** A story takes the players' second sprites for its actors, and where an actor has its parent they have the
  number of their last balloon: 1, 2 or 3 over the high byte, so the original's parent is 0100, 0200 or 0300, or that and what was
  below it (012B in stage 5's play). Ours is `NULL`, and the comparison leaves those two bytes out (`STATE_UNREAD_PARENT`). The only one
  that goes by an actor's parent is `story_actor_remove`, which takes the actor out of its parent's children: the original looks for the
  actor's own place in the 11 words from there + 43 on, which are colours of the text's tiles, and does not find it. Both end with
  `story_players_left` at 0.
- **A second boss there is no room for.** Stage 3's boss puts in its partner as it starts. Where the list has no place left, both take what
  comes after the list's last object, number 22, and give it the first boss for its partner: the original's link goes over the bytes 41 and 42
  of that object, whatever it is, and ours in a field that only the bosses have (`stage_3_boss_start`), so the object is not spoilt. In the
  play of stage 3 five of the eight places were free: no play was seen to get there.
- **What the original writes and nobody reads** is not in the C. The comparison leaves it out instead, by a list of its own beside the board's
  (`runtime/include/game/state.h`: `STATE_UNREAD`, and `STATE_UNREAD_OF` for the bytes of an object, by its type; `state.c` for the hash,
  `tools/left_out.py` for the plays). The kind and the animation of a player's second sprite while it is off (`STATE_UNREAD_OFF`):
  the original turns it off through the routine that starts an effect, which puts there what two registers had, a number handed on through eighteen
  functions of the player's for nobody. The C hands on nothing, and in the 16 plays (294,700 frames of the original) no second sprite is on with
  one of those numbers at the end of a frame. Variables: 1856-1857 (`story_actor_remove` clears it), 1881 (`teacup_goon_ride_start`), 4A1E and
  4A26-4A27 (`bonus_pan_start` counts from the last player's gauge and goes past the four). Of an object: 34, where five functions leave the low
  byte of the number of the cell of the floor they looked at (types 5, 6, 7, 17, 27 and 31 of list 1), and 38-39, where the one that carries an item
  has FFFF for none (type 121; the game has `NULL`). `tools/check_shared_bytes.py` looks at every function: no storage of the game is over
  those variables, nothing that has an object of those types in hand reads a field over those bytes nor makes it one of another type, and
  nobody reads one of every kind's there of an object it was not handed. Seen to fail with a variable put at 1857, a read of 34 and one of 38, a
  type changed, and a read through another object's link.

### Where the C asks for `NULL` and the original does not

The tests for `NULL` that the C has and the version with places has not, and what the original writes there:

| Where | What the original does with 0 |
| --- | --- |
| `run_enemies`, `enemy_choose_target_again`, `object_or_nobody` | goes on with place 0 as an object: `game.nobody` |
| `write_object_sprites` | goes on over the colours: the shadow, and the entries left over |
| `story_actor_remove` | looks among 11 words of colours for the actor's place, does not find it and writes nothing |
| `leave_palette_step` | nothing: it is about which bytes of a slot stay |
| `holds_nothing`, `holds_object`, `object_number` | nothing: the link as the number it is |
| `find_layer_column`, `find_layer_row`, `find_nearest_player`, `bonus_2_all_players` | nothing: a second result that who calls does not want |

## The scratch

48E8-48FF are 24 bytes that any routine takes for what it is doing. The game uses 324 names there, and
`decompiler/scratch.py` tells, byte by byte and through every call, what each reading may find: 245 are never read but by the
function that set them, and are variables of it. 79 are the state's: something goes in them from one function to another, or they are
read before anything sets them, or theirs is a byte that such a reading may find. To make a parameter or a result of each of those is to
change what the functions take, and is not done. Each is a field of its own ("what a routine leaves for the ones it calls"):
no two share a byte. So nobody may write a word by the names of its two bytes and read it by its own (`tools/check_shared_bytes.py`).

The hash and the comparisons leave the 24 bytes out: what is in them after a frame is not the same thing.
`tools/check_same_state.py` does look at what goes from one function to another there: it takes from the C of both versions which of
the bytes each function reads and leaves, and compares those at each call; the others it fills with what nobody wants.

## The variables

`decompiler/state_variables.py` writes `struct game`: the variables in the order of the original's, because a new game and a stage clear
stretches of it (`CLEAR_FIELDS`), each by its kind and where the compiler puts it.

- **One place by turns.** What the original keeps at one place by turns, now one thing and now another, is a union if the two are of a
  kind and fields apart if not. The projection writes each only if it is not 0, so where the original goes over one with another, the C clears the one that is over. Found by looking at every
  group of names over the same bytes, who writes and who reads each, and by the plays (below, "Garbage in what is over"): the times to
  wait of the attract, the scenes and the portraits (480A-480C) are cleared together when a game starts. There are 62 such pairs. 49 are of
  different steps of the game, each of which clears both first; the other 13 have their why in `tools/check_shared_bytes.py`.
- **Arrays.** An index is an index, and what went past an array's end is written as what is there. The floor's map is `floor_map[2048]`, 32 rows
  of 64 cells, reached by a column and a row that go round at its edges.
- **Links.** Variables that lead to an object, a sprite, a palette's job, a player's values or a queue's entry
  are pointers, `NULL` for the original's 0. The rows by depth and what lends a sprite's block more of them, too.
- **What stays a number**: no link. The cells of the screen are a column and a row (below, "With the screen by columns and rows"), and the
  19 links to the program's data are pointers of the type of what they lead to: 14 of the kinds of object and of other records
  (`behaviour`, `hit_box`, `story_actor.script`, `palette_job.effect.step`...) and 5 variables (`stage_record_entry`, `spawn_next`,
  `cage_part_offsets`, `entry_player_record`, `test_menu_lines`). `by_name.py` has them as functions that keep a number (`keep_link`) while the
  memory is by its places; `native.py` takes the fields' types from those and puts the pointers in place of the calls, so the runtime has
  neither. In the table they are a kind of their own (`STATE_DATA_LINK`): the original's bytes cannot be made a pointer to the data again, so
  `state_take` leaves the pointer that is there if it is of the number it is given, and `NULL` if not.

- **The passes before.** Up to `native.py` the generator has the C with the memory by places. What those passes ask of the runtime's headers
  (`HEADERS` in `plain_rules/casts.py`, `bytes.py` and `units.py`: the type of what each macro takes and gives) is in `tools/placed/game/`, the
  headers of then; the game is built with none of it. The checks that run the C of before use the same `memory.h`.

## The checks

1. `tools/check_c_types.py OUT`: the type of every expression in both byte orders, that each field of `state_places.c` is where
   `symbols.txt` has it, by its width and count, and that no two are the same bytes by the same width. The functions that `ram.h`
   itself has (what the program's data says of a player or a layer) are read as those of the program are.
2. `tools/check_same_state.py BEFORE OUT`, in both byte orders: every function whose C differs runs in both versions from random states.
   The state of the second is made from the bytes of the first and turned back to compare, at each call and at the end. A run in which the C
   follows `NULL` is left out and counted.
3. `tools/check_shared_bytes.py OUT`: that nothing the original has at the same bytes by two names, and the C apart, is written by one and
   read by the other, or left to be seen, without a word on it. Of the objects, it follows each by name through the functions it is
   handed to, what the enemies' loop reads of every kind, and the children of the program's data. Of the palette's jobs, that who starts one of a
   kind clears what the others have over it. Of the variables, that two over the same bytes are of different steps of the game that
   clear both, or have their why there with the functions that write both and all that go by one of them. Of the scratch, that each
   reading finds what was written by its own name. `check_same_state.py`
   cannot see these: it takes the state again from the original's bytes at every call.
4. `tools/check_null_links.py OUT`: every link that is followed where nothing shows that it is set. It follows each kind of object by its
   states and steps from the one it is put in with, and the players, through the functions they call; and of the rest, what a function asks
   of whoever calls it. What it cannot see has its why in its tables.
5. Plays of the controls' scripts, run in Python: all of the state and the picture against the verified version's (commit `9053c56c`), and
   who follows `NULL`: nobody may. The [README](../README.md) has how many, under "Status".
   *Garbage in what is over*: after each frame, what the state has in a field that is not what the original has
   at its place, because another name has those bytes by then, is given garbage. If the game reads by one name what it wrote by another,
   the play goes another way.
6. Each of them seen to fail on a fault put in on purpose: in the C (another variable, another index, a link not set, `NULL` for another thing),
   in the projection, and in the analysis of the scratch itself (a name that passes from one routine to another made each one's own).

## With the screen by columns and rows (`cells.py`)

The two passes go over C that `cells.py` has been over, in the order `... declared, cells, by_name, second_names, scratch, native`: `scratch.py` then puts its
variables at the top of their functions, tidies, and declares each where it is first set again, and `native.py` takes the rules of
`plain_rules/native_after_cells.py` in place of its own where the floor's map and the text are concerned: what kept a cell by its number
keeps its **column and its row**, a byte each (`results_print_column`, `floor_map_row`, the `floor_start` and `floor_row` of
the objects over the floor, `bonus_results.text_column`). The projection alone makes the original's number of the two again, by the kinds of
`game/projection.h`: a cell of the text, one of the floor's map, the first of its row, or the low byte of its number. A cell whose column
and row are both 0 is none, so the two are set together: an obstacle keeps the row and not the cell, and its row is a field apart from the
other kinds' (`APART`), or the projection would say a cell where the original has 0. The low byte that five functions leave at 34 is
read by nobody and is not here (above). No play has an object that keeps the first cell of all, which would be none too.
The sprite's structure is the drawing layer's (`game/screen.h`), with its fields by name; `ram.h` has none.

## What still has a number of the original's, one by one

What `tools/noise_report.py` finds of the RAM in the game's C (31-12-2026), by its kinds, and why each is there.

**`ram_addresses` (0): the program's data names an object or a variable by its number.** In the ROM it has the 16 bits of the place. The
assets say an object by its number (0 to 32, or `callers` for the one its function is given) and a variable by the name it has in the C
(`stage_cue`, `objects[2].animation`), the loader gives the game the number (`runtime/include/game/data_names.h`), and
`extract_assets.py --check` turns both back into the ROM's bytes (`tools/data_names.py`).

| Where | What the data says | What the C does |
| --- | --- | --- |
| a placement (`struct placement`), a story's start (`struct story_object_start`) | the object it is of, `CALLERS_OBJECT` for the caller's | `&game.objects[placement_record->object]` |
| `object_lists` | the first object of each list | `&game.objects[object_lists[list_number]]` |
| the stories' scripts, five operations | the variable that has the object an actor goes to, waits for or faces | `object_named`, a case each (5) |
| the stories' scripts, operation 18 | the variable, or the field of an object of a player's, that it writes | `set_named`, a case each (5, and 7 fields) |
| the pages of the test mode | the menu's cursor | `test_open_page`, a case each |
| the profiles' texts | which of two counts types it | `attract_type_profile_text` |
| the records of the players, the bonus's, the gauges', the name entry's, the portraits' and the layers' | variables that the game finds by the record's number | nobody asks: `unread` in the assets, 0 in the game |

`tools/check_story_places.py` reads every script, page and profile: each name has its case, each case goes to what its name says, and none is
spare. `tools/check_loaded_data.py` holds each number that the loader gives against the ROM's place.

**`ram_blocks` (15): a run of fields set to 0.** From one name to another in the structure's own order, which the compiler measures: no place and no
size are written. The order is the original's, and `check_c_types.py` fails if a variable is out of it.

| Where | What is cleared |
| --- | --- |
| `reset_for_stage`, `reset_for_play` | a stage's variables (`text_colour` to `players_push_y`), and a game's (`rank` on, the stage's with them) |
| `reset_for_play` | the name entry's |
| `reset_sprites_and_objects` (3) | the scene's (`scene_state` to `maggie_rescuer`), what the objects count and share, what a stage has while it runs |
| `stage_7_scene_lift`, `stage_7_closing_scene`, `stage_8_start_finish`, `stage_6_end_finish` | the scene's |
| `test_mode_start` | the test mode's |
| `player_run`, `story_actor_remove` (`CLEAR_FROM(player, damage)`) | a player's object from its hit box's fields on, with all its kind has |
| `story_actor_start_script`, `story_clear_player` (`CLEAR_FROM(object, hit_box)`) | an object's from what its kind has on |

**`pointer_conversions` (0): where the original goes by the place of an object as a number**, the C has none of it: it says what the number
comes to, by which object it is.

| Where | What it was | What the C says |
| --- | --- | --- |
| `stage_8_boss_random_from` | the boss's random numbers go on from the place of the player it goes for | a seed for each player, 0x4A40 and 96 for each object before its own |
| `stage_8_boss_run_around` | the low byte of the place of a player taken at random is how far beside its target it aims | `64 - 64 * (random_byte() & 3)` |
| `stage_3_boss_start` | the high byte of the boss's place is where the second boss's count starts | 79 to 82 frames, by the object's number |
| `run_enemies` | the low byte of the place of stage 3's boss's partner is the class it is counted by | 96 times its number, and 64 |
| `krusty_balloon_shot_drift`, `stage_2_end_players_sway`, `portrait_blink_now_and_then` | each object does it at a time of its own | a balloon's shot drifts by whether its number is odd, stage 2's players turn 32 frames after one another, a portrait blinks by 96 times its number |
| a second sprite that goes off, or starts a balloon | its kind and its animation are what two registers had: the place of an object, of a table or of a routine, handed on through eighteen functions | nothing is handed on (`STATE_UNREAD_OFF`, above) |

**What goes to place 0 is an object of the state's (`game.nobody`).** The original follows a link that is 0 and finds there the colours of the text
layer's first tiles, whose first row is out of the screen. What it reads there shows and what it writes stays, so the C has an object for it,
`object_or_nobody(link)`, with the fields that the game looks at or changes. For the comparison alone the projection puts them where the original has
them (`k_nobody`, in `state_places.c`), and `clear_text_layer` clears its place and its speeds, whose bytes the original clears with the layer.

| Where | What it does with nobody |
| --- | --- |
| `run_enemies` | an enemy with no target yet goes for nobody while it runs |
| `enemy_release_target` | the goons' bomb gives back a target it never had: one attacker fewer and a side given back |
| `enemy_choose_target_again` | an enemy whose player has enough attackers takes the least attacked one, and none ever was |
| `enemy_hurt_start` | an enemy that a player broke free of is hurt with nobody that hit it, and goes by that one's speed |
| `stage_boss_knock_away` | stage 3's second boss is knocked away with the first, which is the one that was hit: it goes by the way its own hitter faces, and it has none |
| `rising_zombie_aim` | the direction to what it drifts to, when there is nothing |
| `fireman_goon_put_in_missile` | the priority of whoever put the goon in, and nobody did |
| `thrown_object_carried` | the priority of who holds the thing, which has no holder while the player bends down for it |
| `player_place_carried`, `player_place_carried_above` | the place and the speeds of a thing that the player has just thrown and does not hold any more |
| `end_sprites_with_no_slot` | a frame that fills the slots of the last who lends any has none for its shadow: it is not drawn, and the original has it over nobody |

**Numbers that the original keeps in decimal digits** (the scores, the seconds of the bonuses and of the continues) are plain numbers: the game adds
and takes away as in any C, and what shows them takes the digits out (`/ 10`, `% 10`). `STATE_DIGITS` and `STATE_DIGITS_WORD` give the comparison the
original's digits. A player's countdown and the frames of its game over were one byte, first digits and then a count up to 192: they are
`seconds` and `game_over_frames`.

**What the original clears as a block of its memory** is cleared field by field (`clear_stage_variables`, `clear_scene_variables`,
`clear_object_doings`...): the functions are written from the structures, and no clear goes by the order the fields are in.

## What is left

- **The colours of the tiles** (`game_memory`, 0000-17FF): the drawing layer's (`game/screen.h`). They are apart because of what the original
  reads and writes there through a link that is 0 (above): with them in the screen, those go by the cells they are.
- **The 79 names of the scratch** that pass from a routine to the ones it calls: parameters and results, one day.
- **`dream_wave_unread_word`** (18F1): nobody reads it by that name, and it is written because it clears two bytes that others have by theirs
  (`bonus_title_step`, `chain_end_link`). The variables that count something and that nothing goes by are the original's own, and stay.
