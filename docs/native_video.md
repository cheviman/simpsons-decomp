# The game's screen, memory and cabinet: design

The decompiled game draws its own picture, keeps its own memory and reads its own controls: it links with no model of the
arcade's board, no video chip, no register, no port, no interrupt and no bank of a CPU. What this page calls *the original*
is the arcade's program on its board; the board's model is still here, for the tools that run that program ("What stays of
the board", below). The sound had already gone the same way: [native_sound.md](native_sound.md).

**State (31-12-2026): compiled, and the same as the reference, picture by picture, in the 17 scripts that play the game (299,101
frames).** What was compared before by running the C in Python, and what is left to check, is in the last two sections.

## What the game sees

The generated C (`src/`) calls functions by what they do (`runtime/include/game/support.h`), and the runtime answers them:

| Calls | |
|---|---|
| `draw_cell`, `draw_cells`, `erase_cells`, `set_cell_colours`... | the cells of a layer, by their column and their row ("The game's calls to the screen", below) |
| `set_sprite_picture`, `place_sprite`, `take_sprite_off`... | a sprite: what it shows, where, its size, its order |
| `scroll_layer_a`, `scroll_layer_b`, `set_line_scroll` | where a layer is; layer A, line by line too |
| `set_colour`, `colour_of`, `fill_palettes`, `set_screen_colours` | the 2048 colours, by their palette, and which of them each part of the screen takes |
| `set_layer_depths`, `place_sprites_x`, `flip_layers`... | what goes over what, where the sprites start, the screen turned round |
| `game.x`, `object->x`... | its state, `struct game` |
| `coin_switches`, `player_switches`, `test_switch_held` | the controls |
| `eeprom_read`, `eeprom_write` | the 128 bytes of settings |
| `next_frame`, `start_frames`, `stop_frames` | the end of what there was to do in a frame |

A port (`ports/`) sees `game/game.h` and three plain structures: the picture (`game/screen.h`), the controls
(`game/controls.h`) and the state (`game/state.h`).

## The screen

`struct screen` (`runtime/include/game/screen.h`) is all there is to a picture, as plain values in the computer's own order:

- Three layers of 64 x 32 tiles of 8 x 8 pixels: the text, which stays still, and A and B, which scroll and go round. A tile
  is a number and a colour byte, which also has the rest of the number. Each layer has a depth and its first colour.
- Up to 256 sprites: a picture of 1 to 8 by 1 to 8 cells of 16 x 16 pixels about its centre, with a size, turned round or
  mirrored, a depth against the layers and an order among the sprites. The last of a sprite's 16 colours can be a shadow.
- 2048 colours of 15 bits.

The tiles and the cells are the assets' sheets (`runtime/include/game/pictures.h`), each loaded on its own, a row of a tile
or of a cell a number with four bits a pixel; an index says which sheet has the one a number names. Nothing has them in the
order, nor in the bytes, of the arcade's graphics chips: only the reference does, which reads the ROM set.

`screen_draw` (`runtime/src/screen.c`) makes a picture of 320 x 224 from it and from those sheets, and from
nothing else:

1. The background's colour everywhere.
2. The three layers, the farthest first, each without the first of its 16 colours. Every pixel remembers which layers cover
   it.
3. The sprites, the nearest first. A pixel of a sprite is not drawn where a nearer sprite was, nor over the layers its depth
   puts it behind, but it still hides the farther sprites there. A shadow darkens what is under it, once.
4. The colours become the picture's, the darkened ones at 0.6.

It is meant to be the arcade's picture pixel for pixel: the rounding of a sprite's size, the order of sprites that share
one and what goes over what follow MAME's chips, as the drawer it replaces did. A row of a tile or of a cell is taken whole,
and an empty one is passed at once, for the slow computers.

What the arcade's chips can do and the game never asks for is not there: a scroll by columns or by rows of tiles, layer B's
by lines, a tile turned upside down by its colour, sprites at half their width.

## The game's calls to the screen

They are in `runtime/include/game/screen.h`, and are all the C knows of the screen: no address, no order of the board's
memories, no pointer into a map. A layer is `LAYER_TEXT`, `LAYER_A` or `LAYER_B`; a cell, its column (0 to 63) and its row (0
to 31). **Going past an edge is the layer's business**: column 64 is column 0 of the same row, and row 32 is row 0, so that
who draws a map as it scrolls only counts on.

| | |
|---|---|
| `draw_cell(layer, column, row, tile, colours)` | a cell: its tile and its colours |
| `set_cell_tile`, `set_cell_colours`, `cell_colours` | half of one |
| `erase_cell`, `erase_cells`, `erase_layer` | nothing there |
| `draw_cells(layer, column, row, columns, rows, tiles, colours)` | a picture, its tiles row by row |
| `fill_cells`, `colour_cells`, `tile_cells` | the same tile and colours, the same colours, or the same tile, in so many columns and rows |
| `set_colour(palette, number, colour)`, `colour_of`, `fill_palettes` | the colours, 16 a palette |
| `set_sprite_picture`, `set_sprite_colours`, `set_sprite_order`, `place_sprite`, `move_sprite`, `set_sprite_size`... | a sprite, that its object holds by a pointer nothing looks into |
| `sprite_is_on`, `sprite_is_shadow`, `take_sprite_off`, `clear_sprite`; `sprite_number` (`src/ram.h`) | |
| `FLOOR_CELL_AT(column, row)` (`src/ram.h`) | not of the screen: a cell of the floor's map ("The floor's map", below) |

The program's data says a cell as one number (`2000` + 0x800 a layer + 64 a row + the column) and a colour as another (32 a
palette, two a colour). Whoever reads one takes it apart there and then, with `cell_column`, `cell_row`, `colour_palette`
and `colour_in_palette`: 24 functions. The game's variables and its objects keep a cell as its column and its row, a byte each.
One function still says a cell by its number, `stage_8_boss_reel`, which takes for one two bytes of a table of others, as the original
does. It is named with its why in `KEPT`, in `tools/plain_rules/cells.py` and `native_after_cells.py`, and `tools/check_screen.py` counts
it: any other function that says the screen by its places makes it fail.

A layer's maps, its scroll and what is added to it are reached by which layer it is, 0 for A and 1 for B (`layer_maps[layer]`,
`layer_scroll_x(layer)`, `layer_offset_x(layer)`...). Everyone who draws a map has that number already. The data have a record a layer that
says the same by the number of its first cell and by where the original has its variables, and the loader reads only its maps.

Two passes of the generator turn the C to these calls: `cells` (`tools/core/decompiler/cells.py`), and `native`, which makes a column
and a row of what kept a number.

## The floor's map

What an object stands on is a map of its own, `game.floor_map`: 64 x 32 cells of 8 pixels, a byte each (the floor's height, what goes
over the sprites there, and whether there is floor at all). It is filled from the same maps as the layer the camera goes by, a column at a
time as the layer moves across. `FLOOR_CELL_AT` goes round at every edge, which is what its columns need. Its rows do not: the objects take
theirs out of a `y` of 8 bits (`floor_cell_at`), which is 0 to 31, and what the scenery writes about its own stays inside.

**A column always starts at row 0, whatever the layer's scroll down is.** So when that scroll is past 31, the last of its eight blocks,
one for each 32 pixels, would come after row 31. The original takes a whole map off their place there and writes them above the map, at
`4000` less `100` a block; the C writes nothing (`copy_block_floor_column`), because nothing reads there and to go round would put them
over rows that are right. What the original has above the map:

| Blocks above | Layer's scroll down (its low byte) | Where they go | What is there |
|---|---|---|---|
| 1 or 2 | 32 to 95 | `3E00`-`3FFF` | nothing the game uses, and out of the hash |
| 3 or more | 96 to 255 | below `3E00` | the palette's jobs, `3C00`-`3DFF` |

The second row never comes. The camera's records of the ten stages keep the scroll down between 0 and 31 wherever they draw columns. Only
the lift at the end of stage 7 goes past it with columns still to draw: 9 of them, one block above each, in frames 29,498 to 29,530 of the
script `stage7`. By the time the layer is 96 pixels down, the camera has been still for some 80 frames. It is what 294,700 frames of
16 scripts have, their state kept frame by frame by the C run in Python; no other script puts a block above.

**An obstacle may give back a floor it never took.** It keeps the row and the column of the cells it stands on, and gives them their old
value when it goes (`obstacle_restore_floor`), also when it never got to take them: one of the cemetery broken before it does, one that
comes in carried (it settles with no floor of its own), one hit after its first step, which already counts a floor as raised. The original's
place is 0 then, and at 0 are the colours of the text layer: it writes three of them, columns 63, 0 and 1 of row 0, out of sight. The C does
the same, by a field that says whether a floor was taken (`obstacle.floor_taken`): the row can not say it, because row 0 is one like the
others. No other object needs it:

| What keeps a place of the floor's map | Can it write with none taken | Rows it is at (the stages' lists) |
|---|---|---|
| obstacles (`obstacle_restore_floor`) | yes | 16 to 30 |
| `floor_blocker` | no: its first step takes it, and the parts are written from the second on | in no list |
| `platform_scenery` | no: its first step takes it and only then sets the part that is written | 27 |
| `charging_scenery` | no: the same | 17 |
| `moes_street_scenery_dropper` | no: only the one of parameter 0 writes, and it is the one that takes it | 16 |
| `scenery` (`scenery_block_floor`) | no: it takes it and writes in the same call, and nothing gives it back | 15 to 29 |
| the bear (`bear_break_out`) | it keeps none: it looks for its cell when it writes | |
| the maps' patterns (`floor_map_column`, `floor_map_row`) | no: what looks for the map's cell sets them just before, in the same call | 0 on |

## What a map reads past its end

A map is a list of strips (256 pixels across, 8 blocks a row), a strip's cells are numbers of blocks, and a block has 4 x 4 tiles and the number
of the pattern it puts in the floor's map. None of the three lists says how many it has, and the original asks none. Near a map's ends the
game asks for strips that the map does not have:

- the one before the first (-1), where a picture is drawn from x -16: its last column of cells only, off the screen's left;
- the ones after the last. While a stage scrolls, two maps: stage 3's (scene `86`, both layers) and stage 6's (scene `8A`, layer B), of 9 strips,
  where the camera stops with the right edge 31 and 39 pixels past the end (its records say so: `1983 + 352` and `1991 + 352` against `2304`). In
  stage 6 that is the floor's map. Every other stage's camera stops at least 33 pixels before. And the pictures whose map has one strip, drawn
  38 columns wide.

There the original takes the two bytes at that place of the list for the address of a strip. The assets have what they are: the section of each of
the 55 maps the game uses ends, in `data/maps.txt`, with three lines that are past its end and give no byte of the program (`past_lines`,
`tools/data_assets.py`):

```
past -1 block_scenes_a_high_4_2+E8
past 1 text 0000
past 2 text 0001
```

| What the two bytes lead to | Which | What the line has |
|---|---|---|
| the program's data | the strip before the first of 7 maps: the original's code in 6 (`code_read.txt`), its own set of data in 1 | a link to it |
| the start of the original's memory | the two after the last of all 55, from `0000` to `001D`; the one before the first of 47, from `0000` to `0404` | the cell of the text layer it is: the original has the colours of its tiles there, a byte a cell |
| `5E5E` | the one before the first of layer A of scene `8D`, area 2 | that number: past the text's cells, and a strip of 0. Nothing ever writes from `5E00` to the end of the memory |

(Five of the 47 start a bank, and the word before them is the memory's last, `5FFE`: 0.)

So a map's list is of `struct map_strip`: its cells, or that number. `map_strip_cells` (`src/ram.h`) gives the cells of either: those of the text
are read when the strip is asked for, two tiles' colours for the number of a block. Over the first of them the original has nobody, the object that is none,
which is `game.nobody` in the C: `text_cell_colours` gives its bytes for those cells. The rest are lists by their numbers:

- **Strips.** The loader puts the three where the list would have them, before its first entry and after its last (`runtime/src/assets.c`,
  `runtime/src/program_data.c`). A row goes over three strips, and the original works out the third: as far from the second as the second from
  the first. In the 154 threes of the maps that is the next one of the list, but in one: strips 6 to 8 of layer B of scene `84`, area 1, where no
  row is drawn. With one of the first two past an end it would be another place, and the game asks for none there: of the 2,069 rows the
  original draws in its 16 plays, two take a strip past the end (stage 7's play, frames 30,030 and 30,031, a map of one strip), and they end in it.
- **Blocks.** Drawing takes 10 bits of a cell, 1,024 blocks, and a set of data ends before. After it the original has the last set, and so has the
  loader. `code_read.txt` has the code that is there, as far as the last of the 1,024. The cells of the maps' own strips name none past their set, but
  those of a strip that is code or the text's colours do, and so does a column that goes on under a map's last row.
- **The floor's blocks.** Filling the floor's map takes the 16 bits of a cell. No cell of a map's own strips has any of the other 6; two of the text's
  colours may. Its block is then the one that number times 18 leads to, of 16 bits too: `block_place`.
- **Patterns.** There are 152, and the program ends 4 bytes after the last. The original goes on at `0000`, the text's colours again, and so does
  `floor_pattern_cell`.

It is seen in stage 6, at frame 15,441 of its play: a player holding nothing has left `9E` and `00` at `0012` and `0013`
(`player_place_carried`: nobody's `y` and its fraction), and the strip after the last of layer B's nine has the block `9E00` in its second row. What is drawn is block 512, 41 pixels past
the screen's right edge. The floor's is at `80C8`, where the program has `FF`: pattern 255, which is the colours from cell `066C` on, 0. Four cells
of the floor's map (column 36, rows 4 to 7) are 0 for it, and `FF` with a blank strip.

**Left out.** Only the floor's 16 bits come to these, and no play kept does. A block past the end of the original's 64 KB is 0 in the C: there it is the
original's memory, and after it the set's bytes before the blocks. One in the program's code past the 1,024 (from `C800` on) is 0 where the assets have no
byte of it. And a strip's rows past the text layer's 2,048 cells are 0. With colours at random in the text's cells, the 170 columns of the layers
tried where the game draws past a map's end are the original's; of the floor's 106, 16 are not, and each of those has one of those blocks.

## The colours of the tiles, by their places

The game's state is a structure of its own, `struct game`, with C pointers ([ram_design.md](ram_design.md)): its sprites, its objects by
depth and its palette jobs are arrays of it, and nothing of it is known by a place of the board's memory. One thing still is: the colours
of the tiles, a byte a tile, `0000`-`17FF` (`game/memory.h`). `set_cell_colours` and `cell_colours` reach them by a layer, a column and a
row; they stay in the original's order because it follows, now and then, a link that is nothing, and nothing is place 0: what it finds
and leaves there are these colours.

On the board several memories took turns at some places, as a register said: the sprites and the tiles at
`2000`, the colours of the tiles and the palette at `0000`. Here the tiles and the palette are the
screen's, reached by their own functions, so nothing takes turns.

## The frame

The program takes no time. When it has nothing left to do it calls `next_frame`, which, in this order:

1. draws the screen, with the sprites taken at the last frame;
2. takes the sprites the game's state has now (`game.sprites`), for the next one;
3. counts the frame and hands it to the port: the sound of the frame is closed, the controls change, the hashes are taken;
4. runs what the sprites' interrupt left to do (`game_sprites_taken`: the game may write sprites again);
5. once `start_frames` has been called, runs the game's own frame (`game_frame_routine`).

It is the order `kref --timing frames` gives the original, whose picture shows the sprites of the frame before. There is no
interrupt: 4 and 5 are two calls, and what the interrupted code carried from one routine to another is put back after each.

## The cabinet

- The controls are bits, 0 while pressed, as the cabinet's switches are wired: the port fills a `struct controls`.
- The settings are 128 bytes. `eeprom_read` and `eeprom_write` read and write them at once: the signals the original sends to
  its memory chip, and its waits for it, are gone.
- The power-on test and the test mode's checks are not in the game: there is no board to try out.

## What stays of the board, and for whom

| | |
|---|---|
| `src/board/` | the original's functions that only served the board, decompiled, to be read: nothing builds them. `runtime/src/native_calls.c` has the game's own for the ones it still calls |
| `runtime/src/machine.c`, `simpsons/machine.h` | the board's model: memory, banks, registers, interrupts, the settings' chip |
| `runtime/src/board_video.c`, `simpsons/video.h` | the board's video, said in the screen's terms and drawn by `screen.c` |
| `runtime/src/scaffold_game.c`, `konami_cpu.c`, `simpsons/{frame,program}.h` | the translation scaffold: the original translated an instruction at a time, behind the same `game/game.h` |
| `tools/core/konami/reference` | `kref`: the original on MAME's CPU, over the board's model |

They are the CMake target `simpsons_board_model` and what links it. The game links `simpsons_screen`, `simpsons_state`,
`simpsons_native_sound` and `simpsons_assets`; its ports also `simpsons_script`, the controls' scripts
(`simpsons/script.h`), which work on the controls and the memory of whoever runs one.

## How it is checked

The game and the reference each fill a `struct game_state` (`game/state.h`), and one function, `game_state_hash`, makes the
hash of either. The game's is its state put at the original's places (`runtime/src/projection.c`), its settings and its screen. The reference's is `simpsons_state` (`machine.c`): the
board's memories put at the places the game knows them by, and its registers said in the screen's terms.

Out of the hash are what only the original has:

| | |
|---|---|
| `480E`, `480F` | the bank of the ROM it has chosen, and its copy of the board's control port |
| `4855` | its copy of the sprite chip's control register |
| `489E` | the bank the scene's map is in |
| `48E8`-`48FF` | the 24 bytes any routine takes for what it is doing: variables of each function in the C |
| `5D80`-`5DFF` | its stack |
| `1800`-`183F`, `1900`-`1FFF`, `3180`-`383F`, `3870`-`3BFF`, `3E00`-`3FFF` | the stretches of memory the game does not use |

and the board's bank, its ports and its sound. The first four rows are `STATE_LEFT_OUT` (`game/state.h`), the stretches are `k_used` in
`runtime/src/state.c`. What the original writes and nobody reads is out too (`STATE_UNREAD`; [ram_design.md](ram_design.md)).

| | |
|---|---|
| `tools/check_scenarios.py` | the state of every frame of every script, the game's against the reference's |
| `tools/check_scenarios.py --video` | the pictures too: the game's against MAME's |
| `kref --video-check FILE` | the drawer alone: the original's frames, drawn by `screen.c` and by MAME |
| `--dump FRAME ... --dump-dir DIR` | of `kref` and of the headless game: the state of a frame in the same files (`FRAME_memory.bin`, `_settings.bin`, `_tiles.bin`, `_colours.bin`), to find what differs |

## What was compared

With no compiler: `tools/c_model.py` reads the C and runs it in Python, as a little-endian and as a big-endian computer.
The original's program ran in none of this. Each comparison is of the C of its day, against the C before the change it looks at: the
passes have written it again since, and what was run over today's is in the [README](../README.md), under "Status".

**The game's own screen, memory and cabinet** (30-12-2026):

| | |
|---|---|
| the board's model, against the one before this change | the same answers to 60000 random reads, writes, blanks and changes of the lines, and the same memories and registers after them |
| `simpsons_state` | after those accesses its memory is, place by place, the board's |
| the controls' scripts, against the code before this change | the 25 of `tests/controls`: the same controls and pokes in the 121743 frames looked at (every frame of the short ones, one of three of the long ones) |
| the game's runtime against the board's model | five frames of random tiles, colours, scrolls, sprites and memory, said once by the game's calls and once by the board's registers, both through `ports/headless/main.c`: the same state hashes, the same pictures, the same dumps where the hash looks |
| the drawer, against the one that drew from the chips' memories | 66 random pictures (three layers, scroll by lines, the screen turned round, up to 256 sprites with sizes, mirrors and shadows): 0 pixels differ |
| the whole game, against the game on the board's model | 21,840 frames of eight scripts (attract, stage5, stage8, bonus1, four_players, test_options, test_screen, eeprom_reset; the first 1,500 to 3,660 of each): the same memory, tiles, colours, scrolls, sprites, settings and coins in every frame |
| the whole game as a big-endian computer, its state against the arcade's | the 17 scripts to their end, one frame in 250: the same |
| the 274 functions the change wrote in another way, against what they were | from states of those frames with bytes changed at random, 8 runs each: 258 the same; the other 16 differ only with arguments the game does not give, or run out of what their callers prepare, or take other parameters now |

**The calls by column and row** (31-12-2026), the C of the pass `cells` against the C before it:

| | |
|---|---|
| the layer's calls, against the same thing by places | every cell of the three layers and the ones past their edges, every colour: 14,495 answers, 0 differ, in both byte orders (`tools/check_cells.py`) |
| the 124 functions it wrote in another way and the ones they stand on, against what they were | from random memory, 60 runs each, in both byte orders: 0 differ; `number_sprites_by_depth` and, as a little-endian computer, `draw_object` never came to their end there, and are the plays' to say |
| the same check with one fault put in each function | 116 faults, 114 seen (two of them only with 800 runs); the other two change nothing |
| the whole game | 18 scripts, 3,660 to 7,200 frames of the long ones, 15,500 of stage 6 and the whole of the test mode's start button, screen and colour pages: the same tiles, colours, scrolls, sprites, palettes and memory in every frame. Six of them against the C just before it, with no difference at all; the other 12 against an earlier C, that the one just before it also differs from in the memory of frames 2 to 4 and a sound of frame 2 (seen in `attract`), and in nothing else. 97 of the 124 functions run in them, the other 27 only in the check from random memory |
| the same plays with a fault put in (a sprite turned the wrong way, a map a row off, a sprite's order one more) | seen, the three |
| the program's data | no text goes past a layer's edge, every page of the test mode starts with a cell to go to, the palettes are loaded and cleared whole, and what the scenery writes in the floor's map stays in its 32 rows |

**The floor an obstacle gives back** (31-12-2026), the C against the verified version (main's 9053c56c, on the board's model), each from the
variables of frame 15,740 of `stage3` with the floor's map, the colours and ten obstacles made up: `obstacle_restore_floor` and the five that
call it, with a floor never taken, taken, taken in row 0, raised, and taken without raising. 1,800 obstacles as a little-endian computer
and 1,080 as a big-endian one: the same memory, but for an obstacle raised at row 31. There the original compares the row after the map too,
which are its variables, and gives up; the C goes round to row 0. No obstacle of the stages' lists is at it. The C before this change, in the
same check: the three cells of the floor's row 0 and the three colours, in every case with none taken.
The play `stage3` from its start to frame 16,150, where one of the cemetery breaks with none taken: main's variables, picture, colours and
sprites in all of them, but for the column a `scenery` keeps (34), which only the call that writes it reads and the C has as a variable of its own.

Three things the original does and the C does not, none of them to be seen in those plays: `test_premium_start_page`
blanks 204 cells of layer A past the text's last one (they are blank there), what writes the floor's map past its last row
writes in the variables after it (no scenery of the 12 lists is there), and a column of the floor's map drawn with the layer more than
31 pixels down writes above it ("The floor's map").

In the first table the program of the row of five frames is made up, the sound engine is a stand-in, and the game compared with is the
decompiled one of commit `6947924`, not the original on its board: that is what the scripts below are for.

One thing is another: at the start the game's first sound command comes some frames later (it was at frame 44), as the time the
original spends on its settings' chip is not counted.

## What is left to check

- That it builds with other compilers than GCC 16.2 on Windows. `tools/check_build.py` reads its targets and every C file in them as a compiler would,
  for five computers (GCC on Linux, MSVC and MinGW on Windows, one that keeps its numbers the other way round, one of 32 bits), and says
  what stops a build or gets a warning; it does not see what only the optimizer finds, nor the system's own headers and SDL's, of which
  it has stand-ins. `kref_053248.cpp` is C++: of it, only its calls to the runtime and the fields it asks for were compared.
  The scaffold needs the original translated: `python tools/recompile.py ROM_SET` writes it in `build/generated`, with no compiler, in some ten
  seconds. Read with it (31-12-2026; 3,662 functions), no name is missing and nothing stops a build; what gets a warning is 9,743 variables of it that nobody uses.
- How it answers in a window to who plays: only a script has.
