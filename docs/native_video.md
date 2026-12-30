# The game's screen, memory and cabinet: design

The decompiled game draws its own picture, keeps its own memory and reads its own controls: it links with no model of the
arcade's board, no video chip, no register, no port, no interrupt and no bank of a CPU. What this page calls *the original*
is the arcade's program on its board; the board's model is still here, for the tools that run that program ("What stays of
the board", below). The sound had already gone the same way: [native_sound.md](native_sound.md).

**State (30-12-2026): written, not compiled, not compared.** Nobody has built it or seen a picture of it yet. What was
checked without a compiler, and what is left to check, is in the last two sections.

## What the game sees

The generated C (`src/`) calls functions by what they do (`runtime/include/game/support.h`), and the runtime answers them:

| Calls | |
|---|---|
| `put_tile`, `fill_tiles`, `put_tile_colour`... | a tile at a cell of a layer, and its colour |
| `scroll_layer_a`, `scroll_layer_b`, `set_line_scroll` | where a layer is; layer A, line by line too |
| `set_palette_colour`, `copy_palette`, `set_screen_colours` | the 2048 colours, and which of them each part of the screen takes |
| `set_layer_depths`, `place_sprites_x`, `flip_layers`... | what goes over what, where the sprites start, the screen turned round |
| `ram.x`, `ram_at`, `byte_at`, `fill_bytes`... | its memory |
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

## The memory and its places

A *place* is the 16-bit number the game's own links hold: an object's sprites, the object after it in its row. Those
numbers are part of the game's state, so they stay what they were, and `runtime/include/game/memory.h` turns one into a
pointer, or back, with arithmetic only: no table, no copy.

| Places | |
|---|---|
| `0000`-`17FF` | the colours of the tiles, a byte each: the screen draws with them |
| `1840`-`18FF`, `3840`-`386F`, `4000`-`5FFF` | variables, the objects among them |
| `2000`-`2FFF` | the 256 sprites as the game writes them; the screen takes them at each frame |
| `3000`-`317F` | the objects ordered by depth |
| `3C00`-`3DFF` | the 64 palette jobs |
| `6000` on | the program's data, from the assets |

On the board several memories took turns at some of these places, as a register said: the sprites and the tiles at
`2000`, the colours of the tiles and the palette at `0000`. The game has one memory: the tiles (`2000`-`37FF` in a tile's
own calls) and the palette (`0000`-`0FFF` in the colours' calls) are the screen's, reached by their own functions, so nothing
takes turns.

A little-endian computer keeps the memory the other way round, so that a value of any width at any place is a plain value
there; a big-endian one keeps it as the places go. The structures declare their fields in both orders
([ram_design.md](ram_design.md)).

## The frame

The program takes no time. When it has nothing left to do it calls `next_frame`, which, in this order:

1. draws the screen, with the sprites taken at the last frame;
2. takes the sprites the memory has now, for the next one;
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

The model lost what only the decompiled game used: the copies of the board's bytes that pointers led to, and the work RAM
kept the other way round on a little-endian computer.

## How it is checked

The game and the reference each fill a `struct game_state` (`game/state.h`), and one function, `game_state_hash`, makes the
hash of either. The game's is its own memory, settings and screen. The reference's is `simpsons_state` (`machine.c`): the
board's memories put at the places the game knows them by, and its registers said in the screen's terms.

Out of the hash are what only the original has: its stack (`5D80`-`5DFF`), its copies of two registers (`480F`, `4855`), the
stretches of memory the game does not use, the bank, the ports and the sound.

| | |
|---|---|
| `tools/check_scenarios.py` | the state of every frame of every script, the game's against the reference's |
| `tools/check_scenarios.py --video` | the pictures too: the game's against MAME's |
| `kref --video-check FILE` | the drawer alone: the original's frames, drawn by `screen.c` and by MAME |
| `--dump FRAME ... --dump-dir DIR` | of `kref` and of the headless game: the state of a frame in the same files (`FRAME_memory.bin`, `_settings.bin`, `_tiles.bin`, `_colours.bin`), to find what differs |

**The state hashes are new.** Those saved before 30-12-2026 (`build/scenarios/*/hashes.txt`) were of the board's memories and
registers and compare with nothing: run `check_scenarios.py` once without `--native-only`. The hashes of the pictures are
what they were.

## What was compared

With no compiler: `tools/c_model.py` reads the C and runs it in Python, as a little-endian and as a big-endian computer.
The original's program ran in none of this.

| | |
|---|---|
| the board's model, against the one before this change | the same answers to 60000 random reads, writes, blanks and changes of the lines, and the same memories and registers after them |
| `simpsons_state` | after those accesses its memory is, place by place, the board's |
| the controls' scripts, against the code before this change | the 25 of `tests/controls`: the same controls and pokes in the 121743 frames looked at (every frame of the short ones, one of three of the long ones) |
| the game's runtime against the board's model | five frames of random tiles, colours, scrolls, sprites and memory, said once by the game's calls and once by the board's registers, both through `ports/headless/main.c`: the same state hashes, the same pictures, the same dumps where the hash looks |
| the drawer, against the one that drew from the chips' memories | 66 random pictures (three layers, scroll by lines, the screen turned round, up to 256 sprites with sizes, mirrors and shadows): 0 pixels differ |
| the whole game, against the game on the board's model | 21,840 frames of eight scripts (attract, stage5, stage8, bonus1, four_players, test_options, test_screen, eeprom_reset; the first 1,500 to 3,660 of each): the same memory, tiles, colours, scrolls, sprites, settings and coins in every frame |
| the whole game as a big-endian computer, against itself | 2,700 frames of two scripts: the same |
| the 274 functions the change wrote in another way, against what they were | from states of those frames with bytes changed at random, 8 runs each: 258 the same; the other 16 differ only with arguments the game does not give, or run out of what their callers prepare, or take other parameters now |

The program of the row of five frames is made up, and the sound engine was a stand-in in all of them. The game they are
compared with is the decompiled one, as it was in commit 6947924 (the ones after it stopped in scenes with no map, which
this change puts right), not the original on its board: that is what the scripts below are for.

One thing changes: at the start the game's first sound command comes some frames later (it was at frame 44), as the time the
original spent on its settings' chip is not counted any more.

## What only compiling can tell

- That it builds: `CMakeLists.txt` was never run, and `ports/sdl2/main.c` and `kref_053248.cpp` were only read.
- That the game's frames are the original's: `check_scenarios.py --video` over every script, its reference hashes made again.
- The first frames, before the original turns its sprites' copy on: the board has no sprites yet, and the game always takes
  those of its memory. If the hashes differ there, look at this first.
- How it looks and answers in a window.
