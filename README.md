# The Simpsons — decompilation

A reconstruction of Konami's 1991 arcade game *The Simpsons* (a Konami 053248 main CPU, a 6809 with Konami's
own opcodes, with a Z80 sound board) into platform-agnostic C, not an emulator, following the method of
[segasonic-decomp](https://github.com/cheviman/segasonic-decomp),
[outrunners-decomp](https://github.com/cheviman/outrunners-decomp) and
[tmntarcade-decomp](https://github.com/cheviman/tmntarcade-decomp): both of the game's programs decompiled one
function at a time into readable C, and checked frame by frame against MAME in state, picture and sound.

**This repository contains no game data.** As with [n64decomp/sm64](https://github.com/n64decomp/sm64), you
bring your own ROM set (MAME's `simpsons`) for everything else: the tools verify it, extract the assets, and
you build your own executable, which runs from the assets and opens no ROM.

## Status

As of 30-12-2026. The comparisons with the reference below (the 25 scenarios, the runtime's checks) are of the game as it
was on the arcade's emulated board, video and sound. Since then its own sound engine, screen, memory and controls took that
board's place, and the C was written anew by the last passes ("Reading the C"): none of it has been compiled, nor compared
with the reference, yet. It has been compared with the C before it, function by function and in eleven plays, run in Python:

- [x] ROM set verification (MAME set `simpsons`, 4 Players World, set 1), by CRC32 and SHA-1 of every file
- [x] A reference: the original programs on MAME's 053248 and Z80 cores, with MAME's K053260 and ymfm's YM2151,
      on a model of the board in C (`runtime/`): state and sound hashes per frame, the code it runs
- [x] The reference's video: MAME's K052109, K053246/K053247 and K053251, a picture hash per frame
- [x] Control scripts that play the game through (`tests/controls/`, `tools/make_scenarios.py`): the attract mode,
      the test mode's pages, games of one and four players, every stage and bonus game to its boss's end, and the
      ending; 25 scenarios, 343,270 frames on the reference
- [x] The same scenarios compared frame by frame with the decompiled game: all 25 the same in state, picture and
      sound
- [x] A decoder and disassembler for the 053248 in the shared core, the same text as MAME's at every offset of
      every program bank and of every opcode with every postbyte
- [x] The 053248's static analysis: all the code the scenarios run (42,668 places), found without traces, its
      banks followed
- [x] The 053248's instructions lifted to the shared core's IR, checked against MAME's core: every opcode with every
      second byte, and every instruction of the program, from random states, the same registers, flags and memory
      accesses (305,100 states, 0 differences)
- [x] Frame timing (`runtime/include/simpsons/frame.h`): the board moves on to its next frame where the program
      waits for one, as on a board fast enough never to lag, the reference's default (`--timing cycles` for MAME's
      pace)
- [x] The 053248 program translated to C an instruction at a time (`tools/recompile.py`, the translation scaffold),
      the same as the reference in every scenario, frame by frame, in state and picture (25 scenarios, 343,270
      frames)
- [x] The Z80's static analysis: all the code the scenarios run (6,155 places), found without traces
- [x] The Z80's program and banks explained, every byte: code, described data (its tables, the 48 songs' tracks,
      the YM2151's and the K053260's patches) or fill
- [x] Every byte of the 053248's program explained: code (the unused routines among it), described data (what the
      engines read, walked from where the code hands it over, and the tables `symbols.txt` names), or fill (the
      assembler's leftovers between and after a bank's pieces)
- [x] The board's runtime in C, checked against MAME's frame by frame in all 25 scenarios: the video (the K052109,
      the K053246/K053247, the K053251 and the palette, pixel for pixel), the sound chips (the YM2151 and the K053260,
      sample for sample) and the board's own code in place of the boot's ROM test
- [x] The Z80 sound program decompiled to readable C (`src/sound/`, `tools/decompile_sound.py`), on a timing model the
      reference keeps too (`kref --sound-timing`): the same samples and RAM in every scenario
- [x] The game from its assets, in a window (`simpsons`, SDL2) or headless: it opens no ROM, and no executable holds
      any of it (`tools/rom_in_executables.py`); the same as the reference in all 25 scenarios in state, picture and
      sound
- [x] The 053248 program decompiled to structured C (`src/`, `tools/decompile.py`): no goto, the same as the
      reference in all 25 scenarios in state, picture and sound; the game in its window runs it
- [x] The 053248's C by subject (`src/attract`, `enemies`, `players`, `stages`, `test_mode`...), its objects as
      `struct object` with each kind's own fields, every function named and commented by what it does in the
      game; still the same as the reference in all 25 scenarios in state, picture and sound
- [x] The sound program's C named and commented throughout: its 12 channel records as `struct channel` (the YM2151's
      and the K053260's fields by family), every patch loaded by name, every function commented, no variable named
      after a register or an address
- [x] The 053248's work RAM named throughout (the direct page's scratch bytes by the routine that uses them), its data
      and unused code named by what they are, and most of its parameters and locals named by what they hold
- [x] What the 053248's routines leave in Y for the ones they call is a parameter of them, and the global that kept it
      for later ones (`leftover_y`, as TMNT's carried registers) is gone; its temporaries named,
      and its work RAM's records (palette jobs, sprite entries, coin slots, the players' records) as structures
- [x] The variables the 053248 keeps in the K052109's RAM (scene waits, counts, signals): the ones at 1840-18FF are
      fields of the game's state with the rest, the few at 3840-38FF are read and written by name
- [x] Every object field the 053248's C reaches named, by the family that owns it (no `->unk_XX` left)
- [x] The flags a 053248 routine hands its caller named by what they say (the 6809's convention: a carry for
      `landed`, `slot_found`, `gone`, `player_down`...): named where the routine works it out, and the name goes up
      by itself to every caller whose flag only comes from routines that say the same
- [x] What the 053248's handlers only pass along to each other in a register or a flag (a `d`, `u` or `carry` that
      comes in and goes on untouched) counted apart, as what the register held between routines, which the C
      hands on as the original does (`tools/noise_report.py`: `passed_registers`, `passed_flags`)
- [x] Every table of handlers the 053248 jumps through with its real first and last entry (590 of them, each with
      what shows its length, in `symbols.txt`), so a `switch` has the cases its index can reach and no others
- [x] The sound program's flags named the same way (`voice_ended`, `timer_ran_out`, `no_song`...), and both programs'
      temporaries and the 053248's stack slots named by what they hold (a loop's count, a pointer saved across a call)
- [x] The 053248's C as readable as its machine code lets it be: what still keeps a register's, a flag's or a
      stack slot's name, and why, is counted and listed under "Reading the C"
- [x] The assets extracted by subject and checked byte for byte (`tools/extract_assets.py --check`): the sprites by
      the objects whose animations show them, the tiles by the stages whose maps show them, the K053260's samples
      as WAV files, the music as Standard MIDI Files (a song a file, as the Z80's driver plays it), and every other
      byte of data of both programs as text by name: the records by their fields, the addresses as the names of what
      they point at; every piece named by what names it in the program (the function whose code reads it, the piece
      that points at it, an object kind's animations by what they show), none by its place; and the same assets
      whether or not the reference's runs are at hand
- [x] The assets loaded back in C byte for byte (`kref --assets-check`), the factory EEPROM among them
- [ ] The game's pictures drawn from the assets' sheets, each loaded on its own, with no image of the graphics chips: the
      65,536 tiles and cells of the 185 sheets the same as the ROM set's, and the pictures the same pixel for pixel, run in
      Python; not compiled yet
- [x] Both programs' data read by name by the decompiled C, from the assets' pieces: the game builds no image of the
      ROM's regions, and neither program's C reads its data through an address of the ROM (`tools/noise_report.py`,
      `rom_reads` 0); an address a program keeps in its state (a pointer into its data) is found among the pieces by
      the place it names

Ready for its ports, which go on alongside the rest of the decompilation:

- [ ] The game's own screen, memory and controls in place of the board's model ([docs/native_video.md](docs/native_video.md)):
      written. The game links with no video chip, register, port, interrupt nor bank of the CPU: its C has 0 accesses to the
      board (449 before). Compared only by running the C in Python (`tools/c_model.py`), against the game on the board's
      model: 21,840 frames of eight scripts the same in memory, tiles, colours, scrolls, sprites and settings, and 2,700
      of them as a big-endian computer too. Not compiled nor seen yet, nor the 25 scenarios run with it
- [ ] The game's own sound engine in place of the emulated sound board ([docs/native_sound.md](docs/native_sound.md)):
      written, and the same as the original's sound program tick by tick in what each voice is told to play
      (`tools/check_native_sound.py`); not compiled nor listened to yet, nor the 25 scenarios run with it
- [ ] Every function clean in the faithful measure (`python tools/noise_report.py`, `faithful`): 4,415 of the 4,426. One
      is the original's own, a jump through a table that holds no code, in a function nothing runs; eight have more than
      one answer, and leave the others at a place they are given; what the C still keeps of the machine's is listed under "Reading the C"
- [ ] Nothing of the game tries the arcade's board out: the power-on test and the test mode's checks (memories, ROMs, sound
      computer, screen, colours, switches and coin slots, sounds) are out of it, 68 functions; the credits and the options
      stay. Against the game with them, run in Python: four scripts of 1,500 to 1,800 frames, one of 1,200 and the big-endian
      computer's 700 the same but for the test's own scratch (three bytes, up to frame 4) and the sound reset taken a frame
      sooner (127 for 128), and every option's page the same in what it shows and keeps; not compiled yet
- [ ] The game's state as C ([docs/ram_design.md](docs/ram_design.md)), laid out as the board's work RAM so that every
      frame still compares byte for byte with the original's, on a big-endian host too: the work RAM (4000-5FFF) is
      one structure whose fields the code reaches by name (`ram.game_mode`), and the objects and records are C pointers
      (`object->flags`), and the program's data (tables and records) is read in the host's order too; written, but not
      yet compiled nor compared with the original
- [ ] C that does not lean on the 053248: the work RAM kept the other way round for its big-endian values, D as A and
      B, the signed byte index, the carry as a routine's answer
- [ ] Ports to other platforms, from `ports/sdl2/`

## Getting started

Requirements: Python 3.10 or newer (the tools use its standard library only), CMake 3.20 or newer, a C11 and C++20
compiler (Visual Studio 2026 Build Tools on Windows) and, for the game's window, the SDL2 development files: on
Windows, unpack `SDL2-devel-2.x.x-VC.zip` from [SDL's releases](https://github.com/libsdl-org/SDL/releases) into
`build/downloads/sdl2/`; elsewhere, the system's package (`libsdl2-dev`). Without SDL2 only the headless builds
are made. The game has been built and played on Windows; the build is written for other compilers too, but has not
been tried there yet.

1. Clone with the shared core, [arcade-decomp](https://github.com/cheviman/arcade-decomp), which this repository
   keeps in `tools/core` as a git submodule (the tools are the same for every game; a clone made without
   `--recursive` takes it with `git submodule update --init`):

   ```bash
   git clone --recursive https://github.com/cheviman/simpsons-decomp
   ```

2. Put your own copy of MAME's `simpsons` set (4 Players World, set 1) in `rom/` (the .zip as is, or its files),
   and check it: every one of its 14 files is known by its CRC32 and SHA-1, whatever its name.

   ```bash
   python tools/verify_rom.py
   ```

   | File | Size | CRC32 | What it holds |
   |---|---|---|---|
   | `072-g02.16c`, `072-g01.17c`, `072-j13.13c`, `072-j12.15c` | 128 KB each | `580ce1d6`, `9f843def`, `aade2abd`, `479e12f2` | 053248 program, 0x00000-0x7FFFF in that order: 64 banks of 8 KB, which the CPU sees one at a time at 6000-7FFF; the last four (0x78000-0x7FFFF) are the fixed program it sees at 8000-FFFF |
   | `072-e03.6g` | 128 KB | `866b7a35` | Z80 sound program: its first 32 KB fixed at 0000-7FFF, the rest 16 KB banks at 8000-BFFF |
   | `072-b07.18h`, `072-b06.16h` | 512 KB each | `ba1ec910`, `cf2bbcab` | tile graphics (K052109) |
   | `072-b08.3n`, `072-b09.8n`, `072-b10.12n`, `072-b11.16l` | 1 MB each | `7de500ad`, `aa085093`, `577dbd53`, `55fab05d` | sprite graphics (K053246/K053247) |
   | `072-d05.1f`, `072-d04.1d` | 1 MB, 256 KB | `1397a73b`, `78778013` | K053260 samples |
   | `simpsons.12c.nv` | 128 bytes | `ec3f0449` | the ER5911 EEPROM as the board leaves the factory (without it the game boots upside down and reports an error) |

3. Extract the assets into `assets/` (never part of the repository), and check that they build back into your ROM
   set byte for byte: the tile, sprite and sample files, every data byte of both programs, and the EEPROM.

   ```bash
   python tools/extract_assets.py
   ```

   ```bash
   python tools/extract_assets.py --check
   ```

   Both take the ROM set's folder or .zip first (`rom/` by default), and `--out FOLDER` for another place than
   `assets/`. "The assets" below says what they are.

4. Build the game and the development tools into `build/bin/`:

   ```bash
   cmake -S . -B build/msvc
   ```

   ```bash
   cmake --build build/msvc --config Release --parallel 6
   ```

   That makes `simpsons` (the window), `simpsons_game_headless` (the same game with no screen or sound, for the
   checks) and the reference tools: `kref`, the original programs on MAME's cores, and the oracles that check the
   053248's disassembler, its lift and its helpers against MAME's (`-DSIMPSONS_REFERENCE_TOOLS=OFF` leaves them
   out; they need Python at configure time, which writes MAME's Konami CPU core). `simpsons_headless`, the
   translation scaffold, is built only after `tools/recompile.py` (see "Changing the decompilation").

5. Play:

   ```bash
   build/bin/simpsons
   ```

   The game reads its assets from `--assets FOLDER`, or from an `assets` folder beside the executable or up to
   three folders above it (so `build/bin/simpsons` finds the repository's), or in the current folder; it opens no
   ROM. The executable can be copied anywhere with SDL2's library beside it (`SDL2.dll` on Windows, which the build
   puts next to it) and the assets: they come from your ROM set, so they are yours, not to share.

   Or run the game without a window, from the repository's root (it reads `assets/` there), here with the controls
   of the attract mode, writing a hash of every frame:

   ```bash
   build/bin/simpsons_game_headless --script tests/controls/attract.txt --hashes build/attract.txt
   ```

## Playing

It is the arcade game for four: each player has a coin slot and a start button, and a coin, then the start, attack
or jump button, brings that player's character in (player 1 is Marge, 2 Homer, 3 Bart, 4 Lisa). The attack or
jump button of a player in the game skips a story.

| Control | Keys |
|---|---|
| Move (player 1) | the arrow keys |
| Attack, jump | Z or left Ctrl; X or left Alt |
| Coins 1-4 | 5, 6, 7, 8 |
| Start 1-4 | 1, 2, 3, 4 |
| The game's options | F2 (the arcade's test switch) |
| Full screen | F11 or Alt+Enter |
| Smooth or sharp pixels | F3 |
| Quit | Escape |

Game controllers are players 1 to 4 in the order they are plugged in: the pad or the left stick moves, A
attacks, B jumps, Back puts a coin in, Start is the start button.

The game keeps 128 bytes of settings, and starts with the factory's every time (`assets/eeprom.txt`):
what the options change lasts until the game is closed. The test switch pressed during the attract mode opens
the options (coins, players, lives, difficulty, the sound of the attract mode, the screen's flip, the factory settings), which
the first player's stick and attack button go through; their exit starts the game again. What else the arcade's
test mode had, and its power-on test, tried the board out, and is not in the game.

Options of `simpsons` and `simpsons_game_headless`: `--script FILE` plays a control script instead of the
controls (`simpsons --fast` runs it without waiting for each frame's time); `--hashes`, `--video-hashes` and
`--sound-hashes FILE` write a hash of every frame's state, picture and sound: the first two as the reference
does, the sound's only to compare one build of the game with another; `--service` holds the test switch from the
start (the options); `--assets FOLDER` says where the assets are. `simpsons_game_headless` also takes `--frames N` (600, or
the script's `end`, by default), `--sound-wav FILE` (the sound the ports play, 16-bit stereo) and `--dump FRAME
... --dump-dir DIR` (the game's memory, settings,
tiles and colours at the end of those frames, as `kref --dump` writes them).

A control script (`runtime/include/simpsons/script.h` has the format) is a line an event, applied when a frame's
VBLANK starts: `FRAME press INPUT [FRAMES]`, `hold INPUT`, `release INPUT`, `poke ADDRESS VALUE` (a byte of the
game's memory) and `end`, where `FRAME` is a frame number or `+N` after the previous event, and the inputs are `coin1` to
`coin4`, `service`, and for each player `leftN`, `rightN`, `upN`, `downN`, `attackN`, `jumpN` and `startN`.

## Changing the decompilation

`src/` is written by the decompiler from your ROM set, `symbols.txt`, `tools/game_profile.py` and the names of the
assets' data pieces (`assets/data/layout.txt`); `src/sound/` from the sound program and `sound_symbols.txt`.
Change those (names, types, comments, what the analysis cannot work out alone), not the C, and write it again.
Extract the assets first, and again after a change to `symbols.txt` that names data: the C reads the program's
data by the names the assets give it.

```bash
python tools/decompile.py
```

```bash
python tools/decompile_sound.py
```

`decompile_sound.py` also writes the Z80's timing table, `build/sound/timing.txt`, which the reference needs to
keep the sound program's time as our own model of the sound board does: run it once in a new clone before the checks
below. Then build again (step 4 of "Getting started").

`build/bin/kref` runs the original programs on MAME's cores against the same board model. Both it and the game
take the control scripts of `tests/controls/` (written by `tools/make_scenarios.py`), and both write hashes of
every frame. This runs every script on both, compares them frame by frame in state and picture, and
checks that the static analysis alone finds all the code the reference ran (results in `build/scenarios/`, or
`--out DIR`; `--native-only` reuses the reference's results of an earlier run there; scripts named by their file
name, without `.txt`, run alone):

```bash
python tools/check_scenarios.py --video --jobs 6
```

The nine scripts of the power-on settings' reset and the test mode's pages (`eeprom_reset`, `test_*`) are the reference's and
the translation scaffold's: the game has no such pages. The state is compared from frame 5 on: until then the original's
memory keeps three bytes its power-on test worked with.

The game's sound engine against the decompiled sound program, every song and every effect, tick by tick, with no
compiler (it runs the C of both in Python; some minutes, `--only 81` or `--only effects` for a part):

```bash
python tools/check_native_sound.py --jobs 6
```

The emulated sound board, which only the reference tools have, against MAME's, sample for sample and byte for byte of
the Z80's RAM, `kref` running both on the same commands:

```bash
python tools/check_sound_board.py --jobs 6
```

Every function's ifs, loops and switches against the program's jumps, the code no scenario runs too, for the
053248 program and for the sound program:

```bash
python tools/check_structure.py build/structure
```

```bash
python tools/check_structure.py build/structure_sound --sound
```

What the C still has of the CPU, of the decompiler and of the ROM's places, against `tools/noise_baseline.txt`
(`--save` makes the current numbers the baseline):

```bash
python tools/noise_report.py
```

No executable holds a stretch of the ROM set:

```bash
python tools/rom_in_executables.py
```

Other tools:

- `tools/disassemble.py` runs the 053248's static analysis and writes the listing, `build/listing/simpsons.s`,
  with a report beside it (`--trace FILE ...` checks it against the places a run of the reference executed,
  `kref --trace`).
- `tools/coverage.py --reads build/reads` classifies every byte of the 053248 program (code, data the code or
  `symbols.txt` describes, fill) with the bytes the reference read as data (`kref --rom-reads FILE` for each
  script, as `build/reads/NAME/rom_reads.txt`); `tools/sound_coverage.py` does the same for the sound program
  (`kref --sound-rom-reads`).
- `tools/data_walk.py` walks the data the engines read from where the code hands it over (animations, sprite
  lists, maps and tile blocks, palettes, texts, spawn lists, stories, demos...): `build/listing/data_walk.txt`.
  `tools/sound_data_walk.py` walks the music from the song tables, in the fixed program and in the banks:
  `build/listing/sound_data_walk.txt`.
- `tools/recompile.py` writes the translation scaffold the decompiler grew from (a C statement per instruction)
  into `build/generated/`, from your ROM; CMake then builds `simpsons_headless` from it, and
  `check_scenarios.py --translated` checks it.
- `python tools/decompile.py --trace --out DIR` writes a copy of the C in which every function and block reports
  itself (build it with `-DSIMPSONS_DECOMPILED_DIR=DIR` and a `-DSIMPSONS_BIN_DIR` of its own, run it with
  `SIMPSONS_TRACE=FILE` and `SIMPSONS_TRACE_FRAMES=FIRST-LAST`); `tools/core/konami/reference/compare_order.py`
  finds where it parts from `kref --order FIRST LAST FILE`, every instruction of those frames in order.
  `--variables FILE` lists every local with the instructions that write it, which `symbols.txt`'s `local` lines
  name them by; `--checks` writes a build in which a jump through a table with an index it does not have stops
  the program.
- `kref --dump FRAME ... --dump-dir DIR` saves the state at the end of frames, `--video-dump FRAME
  ... --video-dir DIR` the frames as BMP, `--sound-wav FILE` the sound mixed, `--text FRAME` the fixed layer as
  text, `--jumps FILE` where each jump through a register or a table went, `--interrupts FILE` where each
  interrupt came, `--video-check FILE` the game's own screen and `--sound-check` the reference tools' sound chips against MAME's,
  `--assets-check assets` the assets against the ROM set; `--timing cycles` runs at MAME's pace instead of by
  frames, and `--rom FOLDER` reads the ROM set from elsewhere than `rom/`.
- `tools/core/konami/reference/compare_konami_with_mame.py` checks the 053248 disassembler against MAME's at every
  offset of the program and of an image of every opcode, `compare_konami_lift_with_mame.py --program rom` the lift
  of every opcode and of the program's instructions against MAME's core, from random states, and
  `compare_konami_ops.py` the C helpers of the translation on all their inputs.

## Layout

```
rom/                      your ROM set (not in the repository)
assets/, build/           made on your machine (not in the repository)
src/                      the 053248 program's C, decompiled (tools/decompile.py writes it), in files by subject
src/board/                the program's functions that only served the arcade's board, to be read: nothing builds them
src/sound/                the Z80 sound program's C (tools/decompile_sound.py writes it): what the game's sound
                          engine is checked against; the game does not build it
symbols.txt               the 053248 program's names, types, structures and fields, parameters and locals, what
                          pointers point at, the files, and the layout of the tables the analysis cannot measure
                          alone; its comments keep the evidence for each name, and its "comment" lines are what
                          the C says above each function
sound_symbols.txt         the same for the sound program
runtime/                  what the game runs on: its screen (screen.c), its memory (memory.c), its controls, coins and
                          settings (cabinet.c), its frame and the programs' data by name (game_program.c), its own for
                          what only looked after the arcade (native_calls.c), the hash of its state (state.c), the sound
                          engine (native_sound.c, sound_bank.c, sound_sequencer.c, sound_scripts.c, sound_synth.c,
                          sound_mixer.c; game_sound.c joins it to the program's commands), the assets (assets.c, png.c,
                          music.c; pictures.c has the sheets) and the game as the ports run it (game.c). What only the tools use: the arcade's board
                          in C (machine.c, and board_video.c, its video in the screen's terms), the arcade's sound board
                          emulated (sound_board.c, sound_cpu.c, ym2151.c, k053260.c, and sound.c, the board as the
                          reference's Z80 sees it), the ROM set's reader (rom_set.c, inflate.c), the scripts (script.c)
                          and the translation scaffold's runtime (scaffold_game.c, scaffold_sound.c, konami_cpu.c, konami_ops.c,
                          board_code.c)
runtime/replaced.txt      the functions the runtime has its own for (the settings'), and
runtime/sound_replaced.txt  the sound program's (its reset and its ROM test)
ports/headless/           the game with no screen or sound, for the checks (simpsons_game_headless; with the
                          translation scaffold, simpsons_headless)
ports/sdl2/               the game in a window, on SDL2: picture, sound, keyboard and game controllers
tests/controls/           the control scripts: coins, buttons, moves and pokes by frame
tools/core/               arcade-decomp, the shared core (git submodule): the decompiler, the 053248 (konami_cpu)
                          and Z80 frontends, the analyses, the checks; its konami/reference/ holds kref and the
                          copies of MAME's and ymfm's code it builds from
tools/game_profile.py     what the core needs to know of this game
tools/simpsons_rom.py     the ROM set: its files by hash, and the regions as the board lays them out
tools/verify_rom.py       the ROM set's check
tools/extract_assets.py   the assets from the ROM set, and --check back (simpsons_graphics, sound_assets,
                          data_assets, sound_data_assets, sound_music)
tools/sound_music.py      the songs as Standard MIDI Files, and back to the driver's bytes
tools/data_walk.py        the data the engines read, walked from the code
tools/sound_data_walk.py  the music's tracks and patches, walked from the song tables
tools/make_scenarios.py   writes the control scripts
tools/disassemble.py      the static analysis: build/listing/simpsons.s and report.txt (the core's)
tools/coverage.py, sound_coverage.py   every byte of each program as code, data or fill
tools/decompile.py, decompile_sound.py   the programs as C
tools/recompile.py        the translation scaffold: build/generated/
tools/check_scenarios.py, check_sound_board.py, check_structure.py, rom_in_executables.py   the checks
tools/check_native_sound.py, c_model.py   the sound engine against the original's sound program, and what runs the
                          C of both in Python
tools/check_open_ram.py, check_c_types.py   the C with the work RAM as a structure against the C from before that step
                          (as the decompiler has it before it takes the board out), and its types and the places of its fields, with no compiler
tools/check_wide_sums.py  the sums and shifts the 053248 does in two steps with a carry, as the C's one, from random states
tools/record_rules/       the profile's rules for the functions that read their data and their records through pointers,
                          a file for each part of the game (the decompiler's records.py)
tools/plain_rules/        what only this game can tell the last passes over the C, a file for each (the decompiler's plainer.py)
tools/check_same_c.py     two versions of the game's C that should say the same: every function they write in two ways
                          run in both from random states (c_model.py), in either byte order, with no compiler
tools/ram_inventory.py    docs/ram_inventory.md: the work RAM's variables, records and odd addresses
tools/noise_report.py     what the C still has of the CPU, against tools/noise_baseline.txt
```

## The assets

`python tools/extract_assets.py` writes them from your ROM set into `assets/`, by subject, and `--check` builds
every byte of the ROM set but the code back from them:

```
tiles/       the K052109's 8 x 8 tiles in 71 sheets: one a scene's area and layer, by the scene tables and the
             character banks its layer modes give (stage_1_downtown_area_0_layer_a, stage_2_krustyland_...,
             stage_8_power_plant_..., bonus_1_..., attract_intro_..., name_entry_..., ending_...), then
             the tiles nothing shows, 256 a sheet (unused_XXXXX); tiles.txt lists each sheet's codes
sprites/     the K053247's 16 x 16 cells in 114 sheets, by the animation set whose animations show them, named by
             what it shows (marge, homer, bart, lisa, goon, moe, nelson, sideshow_bob, kabuki_warrior, smithers,
             burns_robot, mr_burns...; kind_AD, a set nothing sets up or shows), then the cells nothing
             shows (unused_XXXXX); sprites.txt lists each sheet's codes
sounds/      the K053260's 163 samples by the sound driver's sample table (sample_000.wav ...), the bytes no
             sample plays (unused_XXXXXX.wav), and samples.txt: where each goes
sound_data/  the Z80 program's data as text: patches.txt (the YM2151's and the K053260's), tables.txt (the
             driver's), other.txt (fill), layout.txt; music/ a Standard MIDI File a song (attract.mid,
             stage_1.mid ... stage_8_boss_1.mid, bonus_1.mid, name_entry.mid, ending.mid...; song_XX for the seven
             songs nothing in the program starts, two of them empty), and music.txt: the song commands each file
             plays for, and what the game plays it for
data/        the 053248 program's data as text, a file a subject (animations, sprite_lists, maps, tile_blocks,
             palettes, palette_effects, texts, screens, spawns, stories, objects, demos, tables, fill), a section
             a piece, every piece named; code_read.txt, the fixed program's code the map engines read as tiles or
             as a map past a map's edge, which the game has to be given as data; structures.txt, the structures
             the record lines name, so that the files read back without symbols.txt; layout.txt, each piece's
             name, place, length and file
eeprom.txt   the ER5911's 128 bytes as the board leaves the factory (the settings the game starts with)
```

- **Sheets.** 4-bit indexed PNGs, 16 sprite cells or 32 tiles a row: a pixel is its pen, as the chips read it.
  The colours are those of the palette most of the sheet's sprites or tiles show with, as the palette sets load
  them: an approximation, for the eye; the game reads the pens only, and its colours are the palettes of
  `data/palettes.txt`. A tile or a cell goes to the first sheet that shows it.
- **Data.** A piece is a section, `[name] kind`, of typed lines that give its bytes back in order: numbers (`u8`,
  `u16` in hex, `s8`, `s16` in decimal), `ref NAME[+N]` for the address of a piece or of code (`code_PLACE`),
  `frame` and `end` for an animation, `sprite` for a sprite list's entry, `colours` for a palette (xBGR 555),
  `text` for the game's texts (`@` a space), `record STRUCT` for a record of a table `symbols.txt` describes, field
  by field, and lines of their own for a scene's map and blocks (`area`), a palette set's loads (`load`), an
  object's setup (`setup`), a tile picture (`picture`), a demo (`demo`) and an object's path (`step`, `loop`).
  A piece is named by `symbols.txt`, else by what names it in the program: the routine whose code reads it, the
  named piece that points at it (an entry of a table by its index: `goon_animations_3`; an animation's sprite
  lists: `goon_animations_3_sprites`), an object kind's animations by what they show; a piece nothing names but
  the one before it is that one's rest (`_rest`) or fill (`_fill`); none by its place. The same assets come out
  whether or not the reference's runs are at hand. `tools/data_assets.py`'s docstring has every line's format.
- **Music.** A file's track 1 is the song (its name, its tempo events, which give the game's speed: within 0.3 %
  root mean square of the reference's on 16 songs timed against it, 0.8 % at most), and tracks 2 to 13 the
  driver's channels (the YM2151's eight, the K053260's four), with their loops and parts played as the driver plays
  them; 24 ticks a quarter note, one tick 32 of the driver's units; a note is a Note On and Off at its key (the
  drums on General MIDI's percussion), and what MIDI has no event for (the octave, the instrument, the gate,
  detune, the pitch envelope, the LFO, loops, calls, jumps, held notes, rests) is in sequencer-specific events with
  the driver's bytes. A file shows at most some 3 minutes of its song. The board wires only the YM2151's left
  output; the files pan as the program asks. `tools/sound_music.py`'s docstring has the format.

Edit them and run the game: it loads them. A piece keeps its size (the code reaches the data at fixed places),
and so do a song's channels and a sample; a note's pitch and length, a palette's colours, a tile's or a sprite's
pens can change. A note a loop or a part plays more than once has to be the same each time it is shown.

## Reading the C

The 053248 program's C lives in `src/`, in files by subject:

```
game.h  ram.h  table.c   the prototypes; the work RAM as a structure and the objects' and records',
                         the data's tables and records; what the runtime calls (the start, the frame's routine and
                         what follows the sprites' copy) and the registry of the tables the game loads by name
ram_places.c             no code: it does not compile if a variable of the work RAM is not at its place
system/   boot.c         the start: the screen set up, the memory cleared, the main loop that runs the jobs
          interrupts.c   the frame's routine (run_frame: the controls, the coin counters, the jobs) and what
                         follows the sprites' copy (sprites_taken)
          inputs.c  jobs.c  eeprom.c  random.c  reset.c   the coin slots, the credits and the controls; the queues
                         of jobs and of sound commands; the settings kept; the random number;
                         clearing a stage's, a game's and the scores' variables
attract/  sequence.c  intro.c  title.c  warning.c  demo.c  high_scores.c   the attract mode: its scenes until a
                         credit, the opening and the family's profiles, the title, the export warning, the demo, the
                         high score table
game/     start.c  game.c  continue.c  game_over.c  name_entry.c  score.c  skip.c   the game's modes: the four
                         portraits the players join on, the game's steps, the continue, GAME OVER, the name entry,
                         the scores, the stories' skip
stages/   stage.c  stage_1.c ... stage_8.c  bonus_1.c  bonus_2.c   what every stage shares, and each stage's own
          story_steps.c  title_cards.c  stage_events.c  scroll.c  rank.c   the story steps, the title cards, the
                         scroll's holds and the waves of enemies, the camera, the game's rank
scenes/   story_1.c  story_scenes.c  story_actor.c  stage_ends.c  stage_7_scenes.c  stage_8_scenes.c
          scene_objects.c  game_start_portraits.c  ending.c   the scripted scenes: the stories and their actor, the
                         scenes at the ends of stages, the portraits, the family, the staff roll and the fade
players/  players.c  states.c  motion.c  reactions.c  effects.c  second_sprite.c  gauges.c   the four players: their
                         controls and states, their moves, what touches them, their blinking and voices, their
                         second sprite, the top line's scores, lives and gauges
enemies/  enemy_states.c  enemy_moves.c  enemy_targets.c  enemy_hits.c  enemy_hit_reactions.c  enemy_climbing.c
          enemy_facing.c  reactions.c  hurt.c   what the enemies share: thinking, moves, targets, hits, reactions
          goon.c  goons.c  goon_actions.c  goon_bomb.c  zombies.c  rising_zombie.c  grabbing_zombie.c  ninja.c
          robot.c  knight.c  lumberjack.c  gorilla.c  donut.c  cloud_devil.c  ghost_on_rope.c  flying_saxophone.c
                         each kind of enemy, its actions and what it throws
bosses/   wrestler.c  krusty_balloon.c  stage_3_boss.c  football_player.c  bear.c  dreamland_boss.c
          dreamland_boss_objects.c  stage_7_boss.c  stage_7_boss_helper.c  stage_8_boss.c  burns_robot.c
          burns_robot_parts.c  stage_bosses.c   each stage's boss (1 to 8, then Mr. Burns' robot), its objects, and
                         what the bosses of stages 3, 4 and 5 share
objects/  object_lists.c  object_setup.c  spawning.c  collisions.c   the four object lists' dispatchers, an object's
                         setup, gravity and landing, the stage's spawns and the free slots, the hit checks
          items.c  police_car.c  doors.c  obstacles.c  teacup_goon_ride.c  belly_dancer.c  marge_cloud.c  ...
                         the other objects, one a file, named by what they show
bonus/    balloon.c  wake_up.c  results.c   the two bonus games and their results
engine/   objects.c  floor.c  directions.c   the objects' slots, the floor map, directions and speeds
video/    sprites.c      the sprite engine: the objects' animations, their moves, the depth sort and their sprites
          background_maps.c  palette.c  text.c  clear.c  dream_wave.c   the tile layers' maps, the palette jobs,
                         the text printers, clearing the layers, stage 6's wave
test_mode/  menu.c  options.c   the game's options, which the test switch opens
board/    boot.c  eeprom.c  checks.c  rom_check.c  sound_test.c  ...   what only served the arcade's board: the power-on
                         test, the test mode's pages that try the parts out, and the settings' chip, signal by signal;
                         to be read, not built
sound/    sound.h  main.c  music.c  chips.c  fm_effects.c  pcm_effects.c  drums.c  unused_effects.c  tables.c
                         the Z80's: the reset, the commands and the main loop; the music; the chips; the effects;
                         the drums; the tables it reads by name
```

Each file's header says what it holds; `symbols.txt`'s `file` lines give each stretch of the program to its file,
and a file's functions are in the order of their addresses. What the C uses besides memory is in
`runtime/include/game/support.h`.

- **Memory.** The work RAM (4000-5FFF) is one structure, `ram`, and the game's variables are its fields
  (`ram.game_mode`, `ram.step_phase`, `ram.camera_x`), each at the place the program knows it by; the 24 bytes every family of
  functions uses its own way (48E8-48FF) are a union. A little-endian host keeps the work RAM the other way round, so
  that a value of the big-endian 053248 of any width at any address is a value of the host's; a big-endian one keeps
  it as the board does. The structures are declared in both orders, and what else depends on the order has a name: an
  element of an array is `ELEMENT(ram.player_controls, 2)`, the 16 bits from a byte into a variable on
  `ACROSS16(ram.layer_a_scroll_x, 1)`, a variable's 16-bit address `ADDRESS(&ram.sound_queue)`. The decompiler does
  all this in a last step over its C (`tools/core/decompiler/open_ram.py`, the profile's `OPEN_RAM`), which
  `tools/check_open_ram.py` undoes to compare it with the C from before it (`decompile.py --closed DIR`). The RAM's
  structures are reached through pointers (`struct object *object`: the 33 objects from 4A40, `OBJECT_ADDRESS(n)`, the
  four players at 4A40 + C0 x n, each with its second sprite's object 60 after it, then the four lists the dispatchers
  run, 4D40 x 6, 4F80 x 8, 5280 x 10 and 5640; and the palette jobs,
  the sprite entries, the coin slots, the players' inputs, values and counters); the next ones in an array are
  `AFTER(object, 1)`. A record that leads to another one keeps its 16-bit address, as the original's, and only the
  functions at the end of `ram.h` know of it: `parent_of(object)` is the object it leads to and
  `set_parent(object, player)` makes it lead to another, `NO_OBJECT` to none (the original's 0, a place it follows now
  and then, and not NULL). A record of an array goes by its number (`OBJECT_NUMBER(2)`, `PLAYER_VALUES_NUMBER(0)`;
  `is_enemy(object)`, `object_number(object)`). What holds two things at once stays an address: `OBJECT(place)` is the
  object at one and `ADDRESS(object)` the address of one (`PALETTE_JOB`, `SPRITE_ENTRY`... for the other structures). The
  sprites the program writes, the order of the objects by depth and the palette jobs are in the same memory
  (`runtime/include/game/memory.h`), so a place outside the work RAM has a pointer as any other. The fields
  every object has are the object's own (`object->animation`); what each kind keeps in the rest of its bytes is a view
  of the object for its family of functions (`boss->stage_3_boss.join_wait`), and a family whose name starts with
  another's reads that one's fields too.
- **Data and banks.** The program's data are read by name from the assets: tables, by the number of their entry
  (`goon_hold_animations[i]`), and records, which the C hands on
  as pointers (`set_hit_box(object, ninja_body_box)`, `const struct hit_box *box`, `const uint8_t *text`;
  `tools/core/decompiler/records.py`). A table of places is a table of pointers, which the loader makes
  (`scroll = layer_scroll_records[main_layer]`; `game_pointer_tables`, in `src/table.c`). An address the program keeps in
  its state becomes a pointer where it is read, and the C says of which data it is, what the original told by the bank of
  the ROM it had chosen: `DATA_OF(DREAMLAND_BOSS_DATA, struct hit_box, object->hit_box)`,
  `LIST_OF(area->bank, ...)`, `DATA_BESIDE(setup, ...)` (`tools/core/decompiler/banks.py`). A picture or a text
  with a few bytes before its tiles or its letters is a list of bytes (`picture[2]`, `data_word(picture)`), and a
  function that goes through one and hands back where it got to takes a pointer to the pointer (`const uint8_t
  **p_text`). A story's script is a list of bytes too, read through a
  pointer; the state keeps where it goes on as the original's 16 bits, which the runtime gives for the pointer
  (`object->story_actor.script = data_place(script + 2)`). One place stays an address in the C (`NAME_ADDRESS`,
  outside `src/sound` and `src/board`): the test mode's palettes, which it reads from their second byte. The bank the
  original had chosen is only written now (`ram.window_bank = STAGES_DATA;`), for the state to be the original's byte by
  byte: nothing is read by it. The variables the program
  keeps in a part of the video's memory that draws nothing (1840-18FF) are fields of `ram` as the others are
  (`ram.bonus_2_state`).
- **The screen and the cabinet.** The C says what it wants on the screen: `put_tile(place, tile)`,
  `scroll_layer_a(x, y)`, `set_palette_colour`, `set_layer_depths`, `blank_screen`; and asks for the
  controls, `player_switches(player)`, and the settings, `eeprom_read(cell)`. No register, port nor chip is named
  (`tools/core/decompiler/board_calls.py` turns the original's accesses into those calls, by the profile's rules).
  The 78 functions that only served the board are kept apart, in `src/board/`, to be read.
- **Numbers with a name.** What a number means is its name where the code that uses it shows it: the sounds, the kinds of
  objects, an object's state, flags and animation, a mode's steps, what an attack does to whom it hits
  (`object->state = OBJECT_HURT`, `case PLAYER_THROW_WEAPON_AWAY:`). They are the enums and defines of `src/ram.h`, from
  `tools/plain_rules/numbers.py` and the names of the handlers the numbers lead to.
- **The last passes.** Over the C as the machine's code gives it go eighteen more, each for one kind of what the CPU's ways
  left in it (`tools/core/decompiler/plainer.py`, the profile's `PLAINER`): `places` (screen positions, settings, objects
  and data the C had as numbers), `fields` (two fields of a byte that the original moves as one word, each by its name),
  `halves` (a variable or parameter that carried two values, as the two of them), `indexes` (tables by the number of the
  entry, not by it doubled), `loops` (`for`, steps and tests as they are written by hand), `banks` and `numbers`, above,
  `casts` (which fields and variables are signed, and no cast that changes nothing), `bytes` (a byte of a word written
  alone, `LOW_BYTE(object->floor_z) = height;`), `results` (what a function hands back is its result, not a place it is
  given to write), `flags` (what is only true or false is a `bool`), `links` (a record that leads to another one, above),
  `board` (a cell drawn and not its two halves, `draw_tile(place, tile, colour)`; records cleared and copied by their
  fields), `units` (a number in what it counts: 60 frames, `PIXELS(3) / 2`, a heading), `direct` (a call goes to the function
  itself, where the original went through a table of jumps to get to another bank), `repeated` (the same code written several
  times, once, and the long functions in their parts), `literals` (`0`, not `0u`, where C gives the same value) and
  `declared` (each variable where it is first set, and none for a value used once).
- **Registers.** Everything a function keeps in registers is a parameter, a result or a local, named by
  `symbols.txt` or by what it holds (the object a handler runs on is `object`, a player's record `player`). What
  one routine leaves in Y for another it calls is a parameter of that one (`tools/core/decompiler/handed.py`, which
  follows the value through the whole program): no global variable holds a register.
- **Results and flags.** A function hands back one value as its return value and more through pointers
  (`uint16_t *p_text`); a caller's variable goes in and comes out. What a routine happens to leave in a register is
  neither: a result, a parameter or a pointer that nothing in the program reads is not in the C, nor one that hands
  back what it was given (`tools/core/decompiler/demand.py` and `steady.py`, over the whole program at once). A 6809 routine often answers in a flag, the
  carry mostly: in the C that is a result named by what it says, where the routine works it out (`landed`,
  `slot_found`, `no_floor`, `gone`, `player_down`), and the name goes up to every caller whose flag only comes from
  routines that say the same.
- **Sums.** The 053248 adds 16 bits at most: it moves a place (a word and its fraction, a byte) by its speed in two
  steps joined by the carry, and in the C that is one 32-bit sum (`moved_x`, a 16.8 value: `moved_x >> 8` is the
  place). A shift of 16 bits it does a byte at a time, the bit between them in the carry, is one shift too
  (`robot->x_speed >> 2`). The scores, the clocks and the places in a table are decimal, two digits a byte: `bcd_add8` and
  `bcd_add16` (`runtime/include/game/support.h`) add them, and adding 0x99 takes one away.
- **Memory reached by a place.** A pointer the code moves has its type in `symbols.txt`: a record, a variable
  (`BYTE_VARIABLE(place)->value`), the program's data (`PICTURE_TILE(source)`) or a place of the screen's,
  read and written by functions that say what is there (`runtime/include/game/support.h`): `draw_tile` and
  `erase_tile` for a cell of the tile layers, `put_tile` for its tile alone, `set_palette_colour`, `set_line_scroll`. A
  stretch the CPU clears or copies with one of its block instructions is a whole record, the variables that go together
  (`memset(ram.scene_variables, 0, sizeof(ram.scene_variables))`) or a record's fields from one to another
  (`CLEAR_FIELDS(player, damage, per_kind_58)`, `COPY_FIELDS`).
- **Comments.** Every function has a comment above it in the game's terms (the `comment` lines of `symbols.txt`
  and `sound_symbols.txt`); code nothing runs starts with "Unused:". The rest of `symbols.txt`'s comments keep the
  evidence: the instructions of the listing that show each name.
- **Control flow.** Loops, `if`, `switch` and `return` come from the original's branches; there is no `goto`. A
  jump through a table of handlers (a mode's steps, an object's states) is a `switch` on the number that picks the
  handler (`switch (ram.step_phase & 0x7F)`), each case the call of the handler the table holds there. The mask is
  what the original does: it doubles the number in a byte for a table of words, so bit 7 never counts. The cases are
  the numbers the game writes, and a state it keeps as 0xFE, an entry before the table's start, reads
  `case OBJECT_BEATEN & 0x7F:`. The original does not check the index; `symbols.txt` gives each table its first and last entry, with
  what shows them, and `decompile.py --checks` writes a build that stops at an index outside them. In the sound
  program, the handler a channel's record keeps is a `switch` on
  that handler, its cases named after them (`case fm_effect_02_ADDRESS:`). Where the original's jumps cross in a
  way blocks cannot, the place they meet at is a function of its own, with its name (`enemy_pick_action`,
  `player_team_go_on`, `music_play_note`): no variable is there only to say which way the code came. A
  function whose every path returns from a switch ends with `unreachable()`. A routine that drops its own return
  address and returns to its caller's caller hands back `left_caller` set, and its caller returns at once (an enemy's
  death, a hit not taken, the floor under an obstacle).
- **The frame.** There is no interrupt. `next_frame()` is where the program has nothing left to do in a frame (the main
  loop with no job, and three waits of the start); the runtime shows the screen, hands the frame to the port and calls
  `run_frame`, what the original does at each VBLANK, and `sprites_taken`, what it does once the sprites are copied.
  The settings' reads and writes are the runtime's own (`runtime/replaced.txt`), and what tried the board out (the
  power-on test of its memories, ROMs and sound computer, and the test mode's pages for them, the switches, the coin
  slots, the screen, the colours and the sounds) is not in the game: 68 functions, kept in `src/board/` to be read
  (`BOARD_TESTS`, in `tools/game_profile.py`). The credits are the game's, and stay. The sound program's are in `runtime/sound_replaced.txt`.
- **The sound program.** The game does not run it (its sound is its own engine, below): it is what the arcade does, for
  the reference tools. `src/sound/` is the Z80 program the same way: its 12 channel records as `struct channel`,
  by the chip's channel each drives (`CHANNEL(FM_0)` to `CHANNEL(FM_7)` for the YM2151's, `CHANNEL(PCM_0)` to
  `CHANNEL(PCM_3)` for the K053260's voices), their fields by the family of handlers that uses them
  (`CHANNEL(channel)->pcm.key_bit`); its tables by name from the assets (`src/sound/tables.c`), the self test's
  results it keeps in the Z80's other registers as globals (`self_test_failures`, `program_rom_sum`), the chips
  through the board's bus; `z80_block(cycles)` opens each stretch of code with the time it takes, so the chips'
  timers, the interrupt and the samples happen when they did on the board, and `z80_halt()` waits for the
  K053260's NMI.

What the C keeps of the original's machine code, and why (`python tools/noise_report.py`):

- No variable is a flag of the CPU (`flag_variables`, `passed_flags`: 0): what a routine answers in one has the name of what
  it says, and the carries between the two bytes of a sum or a shift are gone. Two say more of the machine than of the
  game, because the original does: `stage_7_boss_keep_in_y` subtracts the low part of a place and then adds the high one
  with what the first borrowed (`borrow`), and the two bosses that blink out (`wrestler_blink_out`,
  `stage_7_boss_blink_out`) put in the object's flags the carry their step's number left (`action_high_bit`).
- 39 copies of a variable into another or of a table's address into a variable (`copies`): the start of a loop's
  count or pointer, a value kept because the original changes the one it came from, and what a branch picks.
- 75 partial writes, `LOW_BYTE(x) = y` (`partial_writes`): one byte of a variable or, most of them, of an object's
  field changed in place (the 053248's A and B are the halves of D, and it writes a field's low byte alone:
  `object->floor_z`). 3 put a part of one value into another (`mixed_partial_writes`). Two bytes
  that hold two things have a name each (`object->football_player.wait`).
- 11 places that read or write several fields at once (`ACROSS16`...), ten of them the sound program's: the original does.
- 11 answers left at a place the caller gives, right before the function's own one (`copy_backs`, in 8 functions): they have
  more than one, and somebody reads each.
- No place reaches memory by a number and not by a name (`mem_access`: 0). In 6 the original names one of the lowest places
  (002F) where it means a field of the object, or a number, and what it reads and writes is the colour of one of the first
  tiles: the C says that (`tile_colour_at(TEXT_AT(47, 0))`, in `src/bosses/bear.c`, `stage_8_boss.c`,
  `src/players/states.c`). What puts tiles and colours at a place it works out says what it puts there (35 calls:
  `put_tile`...), and one block instruction is still a call by a place (`fill_bytes`): the rest are cells drawn and records
  cleared by their fields, both above. There is no access to a device
  of the board (`board_registers`: 0).
- 490 casts, 299 of them in the game's own code; no value the decompiler works out once nor stack slot is left named by a number or its place
  (`temp_names`, `stack_names`: 0).
- 107 functions that only call another one with their own arguments (`only_calls`), most of them the steps of a table where the original
  goes straight to a routine others share (`stage_1_opening`, which is `stage_opening`), each with the name of its step.
- 178 `unreachable()` after a switch whose every case returns; and one jump through a table that holds no code
  (`invalid_jump`, in `unused_enemy_run_action_jump`, which nothing runs): the original would jump to 0000, and the game
  stops there.

With nothing of all that but the copies and the casts, 4,351 of the 4,426 functions (98.3 %) and 99.8 % of the lines of
code; with nothing but the fields at once and the parts changed in place, 4,415. The 78 functions of
`src/board/` are not counted.

## How the port works

- **Game code.** The 053248 machine code is decompiled to C (`src/`), so the game runs
  natively with no CPU emulation. `runtime/src/game_program.c` runs it by frames: the program takes no time, and the
  next frame comes where it has nothing left to do, as on a board fast enough never to lag.
- **Data.** The game loads its assets (`runtime/src/assets.c`, `png.c`, `music.c`), each file as it is, and never puts the
  ROM's regions together again: the sheets of tiles and of sprites' cells, each on its own (`runtime/src/pictures.c`), the
  samples and the songs for the sound engine, the factory settings, and the programs' data, piece by piece. The numbers the
  original keeps in its state and in its maps (a tile's, a cell's, the address of a piece of data) are names for those, and
  an index says which sheet or piece each is in. The tables the C reads by name are copies the loader makes, each
  element in the host's byte order (`src/table.c`); a read of a byte only the original's code holds stops the game. It
  opens no ROM.
- **Video.** A screen of the game's own (`runtime/include/game/screen.h`): three layers of tiles, up to 256 sprites and
  2048 colours, as plain values, and `runtime/src/screen.c`, which draws them into a picture of 320 x 224, in integers.
  [docs/native_video.md](docs/native_video.md) has the design, what was compared, and what was not. The arcade's video
  chips are only in the reference.
- **Sound.** An engine of the game's own (`runtime/include/game/native_sound.h`), with no sound chip, no Z80 and none of
  its times: a sequencer plays the songs of the MIDI files, scripts the effects, a synthesizer of four operators the
  instruments of `patches.txt`, and the WAV files are its samples; it mixes in 16-bit stereo at 48000 Hz, in integers.
  `runtime/src/game_sound.c` hands it what the program asks for. The emulation it had before (the
  decompiled Z80 program on a timing model, a YM2151 and a K053260) is built only with the reference tools
  (`SIMPSONS_REFERENCE_TOOLS`), for `kref` and `tools/check_sound_board.py`. [docs/native_sound.md](docs/native_sound.md)
  has the design, what was compared with the original, and what was not.
- **Platforms.** A port provides a window, input, audio output and the frame's pace (59.185 frames a second),
  through the game's calls (`runtime/include/game/game.h`: load the assets, reset, run, and a hook at the end of
  every frame) the controls (`runtime/include/game/controls.h`) and the picture
  (`runtime/include/game/screen.h`); `ports/sdl2/` is the first.
- **A wider screen.** The places where the code takes an object away, stops it or keeps it in at a side of the
  screen are written by the edge and the margin past it (`symbols.txt`'s screen-edge section: `PAST_LEFT(0x30)`,
  `SCREEN_SPAN(0x30, 0x30)`, `X_BETWEEN(x, PAST_LEFT(0x40), PAST_RIGHT(0x40))`, in
  `runtime/include/game/support.h`). By themselves they are the original's numbers; a build with `SIMPSONS_CONSOLE`
  reads the extra width at each side from `screen_more_left` and `screen_more_right`, which the port defines and
  sets every frame, and the edges move with it.

## Legal

- This project is licensed under the BSD 3-Clause License; see `LICENSE`.
- The C in `src/` is the game's programs decompiled into a new form: logic only, with names and comments written
  for this project. No ROM contents (graphics, sound, data) and no extracted assets are distributed by this
  project; they come from your own ROM set.
- `runtime/src/machine.c`, `board_video.c`, `screen.c`, `k053260.c`, `sound_board.c` and `ym2151.c` follow the behaviour of MAME's
  `simpsons.cpp`, `k052109.cpp`, `k053246_k053247_k055673.cpp`, `k053251.cpp`, `k053260.cpp`, `eepromser.cpp` and
  `eeprom.cpp` and of ymfm's OPM (all BSD-3-Clause); the ROM set's layout comes from MAME's `simpsons.cpp`. Copies
  of MAME's and ymfm's code are in arcade-decomp's reference tools only (`tools/core/konami/reference/`), under
  their licenses, and never built into the game.
- *The Simpsons* is a trademark of its owner, and the arcade game is Konami's. This project is not affiliated with
  or endorsed by either.
