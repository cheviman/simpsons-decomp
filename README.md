# The Simpsons

Konami's 1991 arcade game for four players, as a game of its own in C. Its two programs, the game's and the sound's, were decompiled a
function at a time into C that is read like any other, and then everything that was there only because it ran on an arcade's board was
taken out: the memory by its addresses, the chips, the clocks of its processors, the settings' memory, the shape of its ROMs. What is
left is the game: its rules, its stages, its characters, its music, on a small runtime that draws, plays and reads the controls.

It is no emulator, and nothing in it is compared with the arcade's ROM: there is no address left to compare by. Each play is compared with
the game's own recording of it ("Testing").

![Every function of the game and of its sound, by file, sized by its code](docs/treemap.png)

**This repository has none of the game's pictures, music, sounds nor data.** You bring your own ROM set, once, for the tool that takes the
assets out of it into common files (PNG, MIDI, WAV and text). The game loads those files, and never sees a ROM.

It follows the method of [segasonic-decomp](https://github.com/cheviman/segasonic-decomp),
[outrunners-decomp](https://github.com/cheviman/outrunners-decomp) and
[tmntarcade-decomp](https://github.com/cheviman/tmntarcade-decomp).

## Status

The game is whole: from the attract mode to the ending, for one to four players, it runs from its own C and its assets
(01-01-2027). What it is made of, and what was looked at:

| | |
|---|---|
| The two programs | 4,383 functions, all decompiled: 4,076 are in the C by their name, 200 in another function of it, and 107 did what only the arcade's board needed and are out ([docs/left_out.md](docs/left_out.md)). Every byte is explained: code, data or fill |
| The game's C | 3,717 functions in 154 files, 65,618 lines, each function with a name and a comment |
| The sound's C | 736 functions in 8 files, 8,983 lines |
| What is left of the machine in them | nothing that the meter knows of: no address, no bank, no register, no chip, no order of bytes, no `goto` |
| The versions | the one for four players, and the two for two (the world's and Japan's) as 17 rules of the same C |
| The plays | 109 of 109 the same as their recordings in picture, in how the game stands and in sound: the 61 scripts, and 48 with the controls at random; 1,635,180 frames, 7 and a half hours of game |
| The same plays in a strict build | none follows a `NULL`, reads past a table, reads a number at an odd address nor overflows one |
| The same plays with the numbers of the game's structures kept big-endian | 109 of 109 the same: nothing goes by which byte of a number comes first |
| The ROM in the executables | none of it: no 32 bytes in a row of the set's (`tools/rom_in_executables.py`) |
| The sound, call by call | 512 of 512 songs and effects as recorded |
| The last comparison with the arcade's programs | 121 of 121 plays the same in state and picture, before what made it possible was taken out ("Testing") |

What is not done, or not known:

- **Other compilers and systems.** It was built with GCC on Windows only. No big-endian computer has run it: what was tried is the next best, its
  structures kept in that order on this one ("Testing").
- **The sound's time** is the game's own since 01-01-2027: each song lasts what it lasted within 0.05%, and a note in the middle of one may come up
  to 0.42 seconds before or after the arcade's.
- **The window** (`ports/sdl2/`) builds, starts and runs the plays' scripts; its last changes (the options' file, the sound's time) have not
  been played by hand.
- **64 functions that nothing calls** are kept, with "Unused:" in their comment: the arcade's program has them.
- **What the game does otherwise** than the arcade is at the end of [docs/left_out.md](docs/left_out.md): where the arcade's program went by what was in
  its memory with nothing of the game's in it, one place where it froze, the sound's time, and the high scores, which are kept.

## Getting started

You need Python 3.10 or newer (its standard library only), CMake 3.20 or newer, a C11 compiler, and, for the window, SDL2's development
files: on Windows, `SDL2-devel-2.x.x-mingw.zip` (GCC) or `-VC.zip` (Visual Studio) from
[SDL's releases](https://github.com/libsdl-org/SDL/releases), unpacked in `build/downloads/sdl2/`; elsewhere, the system's package
(`libsdl2-dev`). Without SDL2 only the game without a window is built. On Windows,
[w64devkit](https://github.com/skeeto/w64devkit) has GCC, CMake and Ninja in one archive.

1. Clone it with the decompiler, [arcade-decomp](https://github.com/cheviman/arcade-decomp), which is a submodule:

   ```bash
   git clone --recursive https://github.com/cheviman/simpsons-decomp
   ```

2. Put your own ROM set in `rom/` (MAME's `simpsons`, 4 Players World, set 1: the .zip as it is, or its files) and check it. Every file is
   known by its CRC32 and its SHA-1, whatever its name:

   ```bash
   python tools/verify_rom.py
   ```

3. Take the assets out of it into `assets/`. It is done once; after it, the ROM set is not needed to build nor to play:

   ```bash
   python tools/extract_assets.py
   ```

   Assets extracted before 01-01-2027 do not load: extract them again.

4. Build, into `build/bin/`:

   ```bash
   cmake -S . -B build/make -DCMAKE_BUILD_TYPE=Release
   ```

   ```bash
   cmake --build build/make --config Release --parallel 4
   ```

5. Play:

   ```bash
   build/bin/simpsons
   ```

The game looks for `assets` beside its executable, up to three folders above it, and in the current folder; `--assets FOLDER` says another.
It can be copied anywhere with SDL2's library and the assets beside it. The assets come from your ROM set: they are yours, and not to share.

## Playing

It is a game for four. A coin, and then the start, attack or jump button, brings that player's character in: player 1 is Marge, 2 Homer,
3 Bart and 4 Lisa. The attack or jump button of a player in the game skips a story.

| Control | Keys |
|---|---|
| Move (player 1) | the arrow keys |
| Attack, jump | Z or left Ctrl; X or left Alt |
| Coins 1-4 | 5, 6, 7, 8 |
| Start 1-4 | 1, 2, 3, 4 |
| The game's options | F2 |
| Full screen | F11 or Alt+Enter |
| Smooth or sharp pixels | F3 |
| Quit | Escape |

Game controllers are players 1 to 4 in the order they are plugged in: the pad or the left stick moves, A attacks, B jumps, Back puts a
coin in, Start is the start button.

**Options and high scores.** F2 opens the options: coins, players, difficulty, the sound of the attract mode, the screen's flip, the sound
output and the factory settings. The first player's stick and attack button go through them, and their exit starts the game again. What they
change and the high scores are kept in `settings.txt`, a text file with a name for each thing, in the folder the system has for programs'
files (on Windows `%APPDATA%\The Simpsons`); `--settings FILE` names another. FACTORY SETTING puts back those of `assets/settings.txt`
and the first high scores.

### The other versions' rules

Konami made two versions for two players after the one for four: one for the world and one for Japan. What they do otherwise is in the same
C, once, each thing behind a rule that is on or off by itself (`runtime/include/game/rules.h`). With none of them on it is the game for
four. `--rules LIST` turns them on by their names, with commas between, or a whole version by its name, and a `-` before a name turns it
off:

```bash
build/bin/simpsons --rules simpsons2pj
```

```bash
build/bin/simpsons --rules enemy_balance,boss_balance,player_balance
```

```bash
build/bin/simpsons --rules simpsons2pj,-hidden_items
```

| Rule | What it does | World | Japan |
|---|---|---|---|
| `choose_character` | two seats, and each player chooses a character; the gauges, bonuses, initials and continues of two | on | on |
| `later_fixes` | the later program's small corrections | on | on |
| `later_sound` | the later music and effects: some songs' instruments and volumes | on | on |
| `enemy_balance` | the enemies' strength: their waits, lives, waves | | on |
| `boss_balance` | the bosses' strength: speeds, chances, reach, the hits each form takes | | on |
| `open_bosses` | a boss can be hurt as it winds up an attack | | on |
| `player_balance` | the players' moves and their weapons' blows | | on |
| `knock_far` | a fifth kind of blow, that sends an enemy far | | on |
| `score_by_enemy` | each enemy and boss gives points of its own, and the score is shown in hundreds | | on |
| `vital_bonus` | the health left at a stage's end is counted as points, and each stage starts with it full | | on |
| `hidden_items` | what the stages hide: items, bombs, rocks with food | | on |
| `object_details` | small things of the objects, and their animations | | on |
| `straight_hats` | a goon's thrown hat does not come back | | on |
| `no_wandering_zombie` | stage 3 has no wandering zombie | | on |
| `bonus_details` | the bonus rounds' timer, signs and time left are shown | | on |
| `longer_ending` | more characters at the end, Maggies that jump at the initials, the game over after it | | on |
| `four_demos` | the attract mode plays four demos | | on |

A rule that takes data of a version needs that version's own assets, from its ROM set (MAME's `simpsons2p` or `simpsons2pj`) in `rom/`. Japan's are
named by comparing it with the world's, so it needs the two sets there:

```bash
python tools/extract_assets.py rom/simpsons2pj.zip --set simpsons2pj --version-of assets
```

What the Japanese version changes, place by place, is in [versions/simpsons2pj/differences.md](versions/simpsons2pj/differences.md).
`--version SET` takes a version's assets whole, with its rules.

## Testing

A change of the C that should change nothing is checked by playing. `tests/controls/` has the scripts of 61 plays (the attract mode, the
options, every stage and bonus round to the end, the ending, games of one and four players, and the same with the rules of the other two
versions), and `tests/recordings/` what each one gives: a digest of its pictures, of how the game stands and of its sound, every 60
frames. The plays need the assets, and no ROM:

```bash
python tools/check_plays.py --jobs 4
```

`--random 1-2` adds 48 plays, the eight stages with the controls at random, twice, in each of the three versions; names run only those
plays; `--but sounds` leaves the sound out; `--record` makes the recordings again, for a change that is meant to be seen, or heard.

The sound has a check of its own: each song and each effect by itself, and what it tells its voices, call by call
([docs/native_sound.md](docs/native_sound.md)):

```bash
cmake --build build/make --config Release --target simpsons_sound_calls
```

```bash
python tools/check_sounds.py
```

A strict build stops where the C does what C does not define: it follows a `NULL`, reads past the end of a table, reads a number at an address that is
not for its size, or overflows a signed one (GCC or Clang):

```bash
cmake -S . -B build/strict -DCMAKE_BUILD_TYPE=Release -DSIMPSONS_STRICT=ON -DSIMPSONS_BIN_DIR=build/bin_strict
```

```bash
cmake --build build/strict --config Release --parallel 4 --target simpsons_game_headless
```

```bash
python tools/check_plays.py --jobs 4 --game build/bin_strict/simpsons_game_headless
```

That nothing goes by the order of a number's bytes is tried with a copy of the C whose structures keep them in the other one (GCC, on a little-endian
computer; what it does not reach is at the top of the file):

```bash
python tools/check_byte_order.py --jobs 4 --random 1-2
```

A play by hand, without a window: `simpsons_game_headless --script tests/controls/stage1.txt --record build/stage1.txt` (and
`--sound-wav FILE` for its sound). Both executables take `--script` and `--record`, and `simpsons --fast` does not wait for the frames'
time. A script is a line an event: `FRAME press INPUT [FRAMES]`, `hold INPUT`, `release INPUT`, `step NUMBER` (the game goes on at that
step of its stages and stories), `lives PLAYER NUMBER`, `end`; the inputs are `coin1` to `coin4`, `service` (the options), and for each
player `leftN`, `rightN`, `upN`, `downN`, `attackN`, `jumpN` and `startN` (`runtime/include/simpsons/script.h`).

**Where the recordings come from.** Until 31-12-2026 the same C could still write its state as the arcade's bytes, and was compared with the
original program, running on MAME's cores, frame by frame. The last comparison was 121 plays of the three versions: 121 the same in state and in
picture, from the first frame compared to the last. The plays were recorded with that build. Then what made the comparison possible was taken out,
and every step since has been checked against the recordings. What changed on purpose since then is the sound's time, and by how much is in
[docs/native_sound.md](docs/native_sound.md); and one play more was recorded, where the arcade's game freezes and this one does not
([docs/left_out.md](docs/left_out.md)).

## Layout

```
src/                the game's C, in files by subject ("Reading the C")
src/sound/          the sound's C: the songs, the effects, the drums, the priorities
runtime/            what the game runs on: the screen (screen.c, pictures.c), the sound's voices and mix (native_sound.c,
                    sound_synth.c, sound_sampler.c, game_sound.c), the controls, coins and frames (cabinet.c, game_program.c), the
                    settings and the high scores (settings.c), the rules (rules.c), the assets' loaders (assets.c, asset_text.c,
                    data_lists.c, program_data.c, sound_program.c, music.c, png.c, inflate.c), the scripts and the recordings of the
                    plays (script.c, play_record.c), and the game as a port runs it (game.c, game/game.h)
ports/sdl2/         the game in a window
ports/headless/     the game with no screen nor sound, for the plays
tests/              the plays' scripts and their recordings
docs/               screen.md, native_sound.md, and left_out.md: what the arcade's programs have and the game has not, each with its why
assets/, rom/, build/   on your machine only

tools/extract_assets.py     the assets from the ROM set, with what it goes by (data_*.py, sound_*.py, simpsons_*.py)
tools/check_plays.py, check_sounds.py, check_byte_order.py, sound_calls.c   the tests
tools/decompile.py, decompile_sound.py   write src/ from the ROM set ("Changing the C")
symbols.txt, sound_symbols.txt   the names, types and comments of all there is in the C, with the evidence for each
tools/game_profile.py, plain_rules/, record_rules/, placed/   what the decompiler has to know of this game
variants/, versions/   the other versions' own functions, and their names and differences
tools/noise_report.py, treemap.py   how the C is: what is left in it of a machine's, and the picture above
tools/core/         arcade-decomp, the decompiler, the same for every game (git submodule)
```

## The assets

`python tools/extract_assets.py` writes them by subject. They are the game's own files: each thing in them has a name, its values are
written as values, and nothing says where a ROM had it. Edit them and run the game: it loads them.

```
tiles/       the backgrounds' 8 x 8 tiles in 71 sheets, one a scene's area and layer (stage_1_downtown_area_0_layer_a, title...), then
             those no map shows (unused_XXXXX); tiles.txt has the number the game calls each tile by
sprites/     the sprites' 16 x 16 cells in 114 sheets, by whose they are (marge, homer, goon, moe, krusty_balloon, mr_burns...), then
             those nothing shows; sprites.txt has each cell's number
sounds/      the samples (sample_000.wav...), and samples.txt: the number an instrument calls each by, and its pitch
sound_data/  instruments.txt and tables.txt, and music/: a Standard MIDI File a song (stage_1.mid, stage_8_boss_1.mid, ending.mid...),
             with music.txt: what the game plays each for
data/        the game's lists, a file a subject: animations, sprite lists, maps, tile blocks, palettes, texts, spawns, stories,
             demos, and the tables of the players, the enemies, the bosses, the stages, the bonus rounds...
settings.txt the settings as the game leaves the factory
set.txt      which version they are of
versions/    what another version has of its own, if it was extracted
```

- **Sheets** are indexed PNGs of 16 colours: a pixel is its pen. The colours in the file are for the eye, those most of its tiles or
  sprites show with; the game's are in `data/palettes.txt`.
- **Lists** are text, with the C's names:

  ```
  record hit_box damage attack box_width box_depth ...  the fields of a kind of record, in the order of their values
  [some_boss_land_box] hit_box                          a list: its name and what it is of
  1 2 16 8 32 0 -8 0                                    its values: here a record a line

  [animation_sets] list of list of animation_frame      a list of the names of other lists
  marge_animations
  homer_animations
  ```

  A number is a number (`12`, `-3`, `0x1F`), a colour is `#RRGGBB`, and what leads to another list is its name (`NAME+N`, from its record
  N on; `-`, none). `runtime/src/data_lists.c` has the whole format at its top. A list can have more records or fewer, where what reads it
  goes by their end.
- **Songs** have a track for the song and one for each of the sound's 12 channels, with their loops written out as they are played. What MIDI has
  no event for (the instrument, the detune, the loops) is in events of the sequencer's own; `tools/sound_music.py` has the format.

## Reading the C

```
game.h  state.h  table.c   the prototypes; the game's state (struct game), its objects, its records and its numbers' names; the
                         tables it reads from the assets, by name, and what their records are made of
system/      the start and the main loop, the frame, the controls and the credits, the queues of jobs, the random number
attract/     the attract mode: its scenes, the opening, the title, the demos, the high scores
game/        the modes of a game: joining in, its steps, the continue, the name entry, the scores, the stories' skip
stages/      what every stage shares (the steps, the title cards, the waves of enemies, the camera, the rank), and each stage's own
scenes/      the scripted scenes: the stories, the stages' ends, the portraits, the ending
players/     the four players: their controls and states, their moves, what touches them, their gauges
enemies/     what the enemies share (thinking, targets, hits, reactions), and each kind of enemy
bosses/      each stage's boss and its things
objects/     the objects' lists, their setup, the spawns, the collisions, and the other objects, one a file
bonus/       the two bonus rounds and their results
engine/      the objects' slots, the floor's map, the directions and speeds
video/       the objects' animations and sprites, the backgrounds' maps, the palettes, the texts
test_mode/   the options
sound/       main.c (the sounds the game asks for, the passes), music.c, voices.c, the effects, the drums, the tables
```

- **The state** is one structure, `game` (`struct game`, in `state.h`): its variables by name (`game.step_phase`, `game.camera_x`) and its
  objects (`game.objects[33]`: the four players at 0, 2, 4 and 6, each with its second sprite after it, then the enemies and the rest).
  One that leads to another has a pointer to it (`object->parent`, `object->target`), `NULL` where there is none. The fields every object
  has are the object's own (`object->animation`), and what a kind keeps for itself is in a structure of its name
  (`boss->stage_3_boss.join_wait`).
- **The steps.** What goes on by steps (a mode, a stage, a story, an object's states) is a `switch` on a number that the game keeps
  (`switch (game.step_phase)`), each case a call to the function that does that step; a function does a frame's worth, and returns.
- **The data** are tables and records by name, with pointers from one to another (`setup->box`, `object->behaviour->ranges`): `table.c` says
  what each is made of, and the loader (`runtime/src/data_lists.c`) puts the files' values there. A script that the game follows is a list of
  bytes, operations and what each takes, and the place in it is a pointer (`object->story_actor.script`).
- **The screen** is drawn by what is on it ([docs/screen.md](docs/screen.md)): `draw_cell(LAYER_TEXT, column, row, tile, colours)`,
  `scroll_layer_a(x, y)`, `set_sprite_picture(...)`.
- **The sound**: `play_sound(SOUND_...)`, and `src/sound/` does the rest ([docs/native_sound.md](docs/native_sound.md)).
- **The frame**: `next_frame()` is where the game has nothing left to do; the runtime shows the picture, hands the frame to the port and
  calls `run_frame`, which reads the controls and sets the jobs of the next.
- **Numbers** have a name where what they mean is known (`OBJECT_HURT`, the sounds, the kinds of object), and are in what they count:
  `PIXELS(3) / 2`, 60 frames. A place or a speed has 8 bits after the point.
- **Every function has a comment** in the game's terms. "Unused:" begins the ones nothing calls.

What `tools/noise_report.py` still counts is what C has of its own, and none of it is the machine's: 11 results given by a pointer before an early return
(`*p_bit = bit; return ...;`), 6 variables set to another (`line_row = row;`), 3 casts that keep a product in 32 bits or a sign, and ten
functions of the sound's that only call another: six drums and effects that do nothing but end, and four of the voices'.

## Changing the C

`src/` is written by the decompiler, from the ROM set and from what people have found out of the programs: the names, types and comments of
`symbols.txt` and `sound_symbols.txt`, and the rules of `tools/`. So that it can be written again, a change goes there and not in `src/`:

- a name, a type, a comment: `symbols.txt` or `sound_symbols.txt`;
- how something is said, for one game only: `tools/plain_rules/`, a file for each kind of thing;
- what only the arcade's board needed, out, or the game's own in its place: `tools/plain_rules/complete/`, the last step, a file for each
  subject (the settings, the time, the memory, the data, the sound);
- a version's own functions: `variants/`.

```bash
python tools/decompile.py
```

```bash
python tools/decompile_sound.py
```

These two need the ROM set. If what changed is the name of some data, or what its records are made of, extract the assets again. Then build,
and play the plays. `python tools/noise_report.py` counts what the C still has of a machine's, against `tools/noise_baseline.txt`.

## Ports

A port gives a window, the controls, the sound's output and the frames' pace, 59.19 a second: `ports/sdl2/main.c` is one, in one file. It
reaches the game by `runtime/include/game/game.h` (load the assets, reset, run, and a hook at the end of each frame), the controls
(`game/controls.h`), the picture, 320 x 224 (`game/screen.h`), the settings to keep (`game/settings.h`), and 16-bit stereo sound at the rate it asks for.

The game does not depend on the order of the computer's bytes, nor on reading two bytes at an odd address, and the picture and the sound are
made with integers. For a wider screen, where the code takes an object away or stops it at a side of the screen is written by the edge and a
margin (`PAST_LEFT(0)`, `X_BETWEEN(...)`, in `game/support.h`): a build with `SIMPSONS_CONSOLE` moves the edges by what the port says.

## Legal

- This project is under the BSD 3-Clause License; see `LICENSE`.
- The C in `src/` is the game's programs decompiled into a new form: logic only, with names and comments written for this project. No ROM and
  no asset (graphics, sound, data) is distributed here; they come from your own ROM set.
- What the screen, the synthesizer and the sampler do was learnt from MAME's `simpsons.cpp`, `k052109.cpp`, `k053246_k053247_k055673.cpp`,
  `k053251.cpp` and `k053260.cpp`, and from ymfm's OPM (all BSD-3-Clause). None of their code is in the game; arcade-decomp keeps copies of some
  for its own tools, under their licenses.
- *The Simpsons* is a trademark of its owner, and the arcade game is Konami's. This project is not affiliated with or endorsed by either.
