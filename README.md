# The Simpsons — decompilation

A reconstruction of Konami's 1991 arcade game *The Simpsons* (a Konami 053248 main CPU, a 6809 with Konami's
own opcodes, with a Z80 sound board) into platform-agnostic C, not an emulator, following the method of
[segasonic-decomp](https://github.com/cheviman/segasonic-decomp),
[outrunners-decomp](https://github.com/cheviman/outrunners-decomp) and
[tmntarcade-decomp](https://github.com/cheviman/tmntarcade-decomp): both of the game's programs decompiled one
function at a time into readable C, checked frame by frame against MAME ("Status").

![Every function of the game and its sound program, by file, sized by its code](docs/treemap.png)

**This repository contains no game data.** As with [n64decomp/sm64](https://github.com/n64decomp/sm64), you
bring your own ROM set (MAME's `simpsons`) for everything else: the tools verify it, extract the assets, and
you build your own executable, which runs from the assets and opens no ROM.

## Status

As of 31-12-2026, compiled with GCC 16.2 for Windows, with no error nor warning. The game against the reference (the original program
on MAME's cores), frame by frame, each frame's state and picture (`tools/check_scenarios.py --video`):

- The 17 scripts that play the game (299,101 frames): **all 17 the same**, the state from the fifth frame on. What the comparison leaves
  out, a few bytes that nobody reads, is in `runtime/include/game/state.h`, each with its why.
- The nine others (the settings' reset and the test mode's pages) are of the board's tests, which the game does not have: they run
  on the reference alone.
- The sound is the game's own, so it is not compared sample by sample: its program's memory and what each voice is told to play are, in Python
  (`tools/check_native_sound.py`). Nobody has listened to it yet.
- Function by function (`tools/replay_cases.py`), the C of `9053c56c` and the one of 31-12-2026 before its last changes were run in Python
  from the same states of the board, and what each leaves in the memory, the sprites, the colours, the tiles and the queues was compared:
  3,550 of the 3,592 functions of the 053248's program were run, and 3,545 gave the same at least once. The 42 not run are 23 that nothing
  calls or that do nothing, 12 of the camera that the data never asks for, and 7 others; the 5 that never gave the same are three unused
  ones of the bonus stages and two of the test mode, which was cut on purpose. Of 30,249 cases 26,780 are the same; in 2,724 the state,
  changed at random, has a link to nothing, and 745 differ, each looked at, none of them a fault of the C. It found five real faults, now
  put right. Of 140 faults planted it sees 126; 9 of the other 14 change nothing with the game's data, and 5 it can not see.
- The two together: of the 3,387 functions with a place of their own in the 053248's program 16 of the scripts enter 3,010, and 337 more gave the same
  function by function. The 40 left are 23 that nothing calls or that do nothing, the 12 of the camera, four of the test mode and an empty
  interrupt. The 17th script, `enemy_no_target` (4,401 frames), was made after that and takes an enemy where no play had: a copy of the
  C without what was put right there stops in it.
- As a big-endian computer runs it, the C read and run in Python (`tools/c_model.py`): the 17 scripts from their start to their end, the state the
  arcade's in each of the 1,208 frames looked at, one every 250; the data as they are loaded (`tools/check_loaded_data.py --big-endian`); the sound
  program's songs (their first 10 seconds) and effects (`tools/check_native_sound.py --big-endian --quick`); and 6,000 columns and rows of the maps, drawn
  the same in both orders. What is read 16 bits at a time at an odd address is in the data's packed records alone, which a compiler reads by bytes.
- Not compiled yet: any other compiler (Visual Studio's, Clang), any other system, any big-endian one.

- [x] ROM set verification (MAME set `simpsons`, 4 Players World, set 1), by CRC32 and SHA-1 of every file
- [x] A reference: the original programs on MAME's 053248 and Z80 cores, with MAME's K053260 and ymfm's YM2151,
      on a model of the board in C (`runtime/`): state and sound hashes per frame, the code it runs
- [x] The reference's video: MAME's K052109, K053246/K053247 and K053251, a picture hash per frame
- [x] Control scripts that play the game through (`tests/controls/`, `tools/make_scenarios.py`): the attract mode,
      the test mode's pages, games of one and four players, every stage and bonus game to its boss's end, and the
      ending; 25 scenarios, 343,270 frames on the reference
- [x] The same scenarios compared frame by frame with the decompiled game of `9053c56c`: all 25 the same in state, picture
      and sound
- [x] The same with today's: the 17 that play the game, in state and picture (above)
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
- [x] The 053248 program translated to C an instruction at a time (`tools/recompile.py`, the translation scaffold): it was
      the same as the reference in every scenario, frame by frame, in state and picture
- [x] The Z80's static analysis: all the code the scenarios run (6,155 places), found without traces
- [x] The Z80's program and banks explained, every byte: code, described data (its tables, the 48 songs' tracks,
      the YM2151's and the K053260's patches) or fill
- [x] Every byte of the 053248's program explained: code (the unused routines among it), described data (what the
      engines read, walked from where the code hands it over, and the tables `symbols.txt` names), or fill (the
      assembler's leftovers between and after a bank's pieces)
- [x] The board in C, which only the tools use now, checked then against MAME's frame by frame in all 25 scenarios: the
      video (the K052109, the K053246/K053247, the K053251 and the palette, pixel for pixel; the game's own screen draws it
      since) and the sound chips (the YM2151 and the K053260, sample for sample)
- [x] The Z80 sound program decompiled to readable C (`tools/decompile_sound.py`), on a timing model the reference keeps
      too (`kref --sound-timing`): the same samples and RAM in every scenario. That is the C with the chips' registers and
      the Z80's time, which only the reference tools build now (`--timed`); the game's (`src/sound/`) is written from the
      same analysis without them
- [x] The game from its assets, in a window (`simpsons`, SDL2) or headless: it opens no ROM, and no executable of that build
      held any of it (`tools/rom_in_executables.py`)
- [x] The 053248 program decompiled to structured C (`src/`, `tools/decompile.py`), with no goto
- [x] The 053248's C by subject (`src/attract`, `enemies`, `players`, `stages`, `test_mode`...), its objects as
      `struct object` with each kind's own fields, every function named and commented by what it does in the game
- [x] The sound program's C named and commented throughout: its 12 channel records as `struct channel` (the YM2151's
      and the K053260's fields by family), every patch loaded by name, every function commented, no variable named
      after a register or an address
- [x] The 053248's work RAM named throughout (the direct page's scratch bytes by the routine that uses them), its data
      and unused code named by what they are, and its parameters and locals named by what they hold
- [x] What the 053248's routines leave in Y for the ones they call is a parameter of them: no global holds a register. Its
      work RAM's records (palette jobs, sprite entries, coin slots, the players' records) are structures
- [x] The variables the 053248 keeps in the K052109's RAM (scene waits, counts, signals, at 1840-18FF and 3840-386F) are
      fields of the game's state with the rest
- [x] Every object field the 053248's C reaches named, by the family that owns it (no `->unk_XX` left)
- [x] What a 053248 routine answers in a flag (the 6809's convention: a carry, mostly) is its result, a `bool`
      (`take_free_object`), and none only passes a register or a flag along (`tools/noise_report.py`: `passed_registers`,
      `passed_flags`, 0)
- [x] Every table of handlers the 053248 jumps through with its real first and last entry (590 of them, each with
      what shows its length, in `symbols.txt`), so a `switch` has the cases its index can reach and no others
- [x] The sound program's flags named the same way (`voice_ended`, `timer_ran_out`, `no_song`...), and both programs'
      temporaries and the 053248's stack slots named by what they hold (a loop's count, a pointer saved across a call)
- [x] No register's, flag's nor stack slot's name in the 053248's C: what it still keeps of the machine, and why, is counted
      and listed under "Reading the C"
- [x] The assets extracted by subject and checked byte for byte (`tools/extract_assets.py --check`): the sprites by
      the objects whose animations show them, the tiles by the stages whose maps show them, the K053260's samples
      as WAV files, the music as Standard MIDI Files (a song a file, as the Z80's driver plays it), and every other
      byte of data of both programs as text by name: the records by their fields, the addresses as the names of what
      they point at; every piece named by what names it in the program (the function whose code reads it, the piece
      that points at it, an object kind's animations by what they show), none by its place; and the same assets
      whether or not the reference's runs are at hand
- [x] The assets loaded back in C byte for byte (`kref --assets-check`), the factory EEPROM among them: the loader as it was
      until 30-12-2026. Today's gives the 053248's data by name, and has been run in Python only
      (`tools/check_loaded_data.py`, `tools/check_asset_files.py`)
- [x] The game's pictures drawn from the assets' sheets, each loaded on its own, with no image of the graphics chips: the
      65,536 tiles and cells of the 185 sheets the same as the ROM set's, and the pictures the same pixel for pixel, run in
      Python, and compiled in the 17 scripts
- [x] Both programs' data read from the assets' pieces: the game builds no image of the ROM's regions. Their C reads
      its tables by name and what they lead to by pointer: no function of either knows a place of its ROM
      (`tools/check_data_places.py`, `tools/noise_report.py`'s `rom_reads`)

Compiled on 31-12-2026:

- [x] The game's own screen, memory and controls in place of the board's model ([docs/native_video.md](docs/native_video.md)):
      written. The game links with no video chip, register, port, interrupt nor bank of the CPU, and its C has no access to
      the board. The same as the reference in the 17 scripts, headless, and in its window for the first 2,097 frames of stage 1
- [ ] The game's sound played by the decompiled sound program (`src/sound/`) over a synthesizer and a sampler of its own, in
      place of the emulated sound board ([docs/native_sound.md](docs/native_sound.md)): written, and the same as the original's
      pass by pass in its memory and in what each voice is told to play (`tools/check_native_sound.py`); compiled, and not
      listened to yet
- [ ] Every function clean in the faithful measure (`python tools/noise_report.py`, `faithful`): 4,328 of the 4,334, and all of the
      sound program's. The other 6 have more than one answer, and leave the others at a place they are given. What the C still keeps of the machine's is listed under "Reading the C"
- [x] Nothing of the game tries the arcade's board out: the power-on test and the test mode's checks (memories, ROMs, sound
      computer, screen, colours, switches and coin slots, sounds) are out of it, 68 functions; the credits and the options
      stay. Against the game with them, run in Python on 30-12-2026, five scripts of up to 1,800 frames were the same but for
      the test's own scratch (three bytes, up to frame 4) and the sound reset taken a frame sooner
- [x] The game's state as C ([docs/ram_design.md](docs/ram_design.md)): one plain structure (`game.game_mode`), its
      objects and records with C pointers from one to another (`object->parent`), the same in both byte orders; to compare
      a frame with the original's, a table made from the structures turns it back into the original's bytes. The program's
      data (tables and records) is read in the host's order too. Compared in Python with the version before, function
      by function and frame by frame, and compiled with the reference
- [x] C that does not lean on the 053248: no register, flag nor bank of its is in it
- [ ] Ports to other platforms, from `ports/sdl2/`

## Getting started

Requirements: Python 3.10 or newer (the tools use its standard library only), CMake 3.20 or newer, a C11 and C++20
compiler (on Windows, Visual Studio 2026 Build Tools, or MinGW's GCC, as [w64devkit](https://github.com/skeeto/w64devkit) has it
in one archive with CMake and Ninja) and, for the game's window, the SDL2 development files: on Windows, unpack
`SDL2-devel-2.x.x-VC.zip` (for GCC, `-mingw.zip`) from [SDL's releases](https://github.com/libsdl-org/SDL/releases) into
`build/downloads/sdl2/`; elsewhere, the system's package (`libsdl2-dev`). Without SDL2 only the headless builds
are made. What is here now was built with GCC 16.2 on Windows (Ninja, `-DCMAKE_BUILD_TYPE=Release`); with Visual Studio's compiler the
last one built was `9053c56c`.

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
   `assets/`. "The assets" below says what they are. The first also leaves two files for the tools, which are no assets
   and the game does not read: `build/data_places.txt` and `build/program_data.bin` (with `--out`, in that folder). Assets
   extracted before 31-12-2026 do not load: extract them again.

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
VBLANK starts: `FRAME press INPUT [FRAMES]`, `hold INPUT`, `release INPUT`, `poke PLACE VALUE` (a byte of the
game's memory) and `end`, where `FRAME` is a frame number or `+N` after the previous event, and the inputs are `coin1` to
`coin4`, `service`, and for each player `leftN`, `rightN`, `upN`, `downN`, `attackN`, `jumpN` and `startN`.

## Changing the decompilation

`src/` is written by the decompiler from your ROM set, `symbols.txt`, `tools/game_profile.py` and the names of the
assets' data pieces, with where the ROM has each (`build/data_places.txt`, which the extractor
leaves: the assets of that program do not say); `src/sound/` from the sound program and `sound_symbols.txt`.
Change those (names, types, comments, what the analysis cannot work out alone), not the C, and write it again.
Extract the assets first, and again after a change to `symbols.txt` that names data: the C reads the program's
data by the names the assets give it.

```bash
python tools/decompile.py
```

```bash
python tools/decompile_sound.py
```

The reference tools build the sound program with the chips' registers and the Z80's time in it, which the game's C has not:

```bash
python tools/decompile_sound.py --timed --out build/sound_timed
```

`decompile_sound.py` also writes the Z80's timing table, `build/sound/timing.txt`, which the reference needs to
keep the sound program's time as our own model of the sound board does: run both once in a new clone before the checks
below. Then build again (step 4 of "Getting started").

`build/bin/kref` runs the original programs on MAME's cores and the board's model in C. Both it and the game
take the control scripts of `tests/controls/` (written by `tools/make_scenarios.py`), and both write hashes of
every frame. This runs every script on both, compares them frame by frame in state and picture, and
checks that the static analysis alone finds all the code the reference ran (results in `build/scenarios_game_state/`, or
`--out DIR`; `--native-only` reuses the reference's results of an earlier run there; scripts named by their file
name, without `.txt`, run alone; [docs/first_run.md](docs/first_run.md) has the commands from a new clone, and what
could stop them):

```bash
python tools/check_scenarios.py --video --jobs 6
```

The nine scripts of the power-on settings' reset and the test mode's pages (`eeprom_reset`, `test_*`) are the reference's and
the translation scaffold's: they go through the arcade's power-on test or its test menu, which the game does not have. The
state is compared from frame 5 on: until then the original's memory keeps three bytes its power-on test worked with.

**The sound is compared by what the sound program asks for, not by its samples.** The scripts above compare the state
and the picture: the game plays through its own synthesizer and sampler, which make no samples that could be the board's,
so `--sound` goes only with `--reference-only`. In their place, `tools/check_native_sound.py` runs the Z80's program
twice, with the chips' registers (`build/sound_timed`, above) and over the game's own layer, every song and every effect
pass by pass, and wants the same calls to the chips in the same order, the same 2 KB of the program's memory and the
layer's voices set as the registers say; of the synthesizer's notes beside the reference's YM2151 it compares the pitch
and the loudness alone. It runs the C of both in Python, with no compiler (some minutes; `--only 81` or `--only effects`
for a part). What it can not say is how it sounds: **nobody has listened to the game's sound yet**
([docs/native_sound.md](docs/native_sound.md) has what was compared, with the numbers, and what is left for a pair of ears):

```bash
python tools/check_native_sound.py --jobs 6
```

The game's data as its loader gives them, against the ROM set's, byte by byte and link by link, and the tables it makes of them
for the C; and the files of `assets/`: that the game opens each one and finds each one it asks for, with the pieces nothing leads to
(both run the loader in Python, a few minutes; the extraction above has to be of the same `symbols.txt`):

```bash
python tools/check_loaded_data.py
```

```bash
python tools/check_asset_files.py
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
src/sound/                the Z80 sound program's C (tools/decompile_sound.py writes it), which plays the game's sound
symbols.txt               the 053248 program's names, types, structures and fields, parameters and locals, what
                          pointers point at, the files, and the layout of the tables the analysis cannot measure
                          alone; its comments keep the evidence for each name, and its "comment" lines are what
                          the C says above each function
sound_symbols.txt         the same for the sound program
runtime/                  what the game runs on: its screen (screen.c), the colours of its tiles (memory.c), its
                          controls, coins and settings (cabinet.c), its frame and the programs' data by name
                          (game_program.c), that data as the C's records (program_data.c), the original's 16 bits
                          of a pointer to data (data_numbers.c), its own for
                          what only looked after the arcade (native_calls.c), its state as the original's bytes, to
                          compare the two (projection.c), and the hash of that (state.c), what the sound program plays
                          on (native_sound.c, sound_program.c, sound_schedule.c, sound_synth.c, sound_sampler.c;
                          game_sound.c joins it to the game's commands), the assets (assets.c, png.c,
                          inflate.c, music.c; pictures.c has the sheets) and the game as the ports run it (game.c). What only the tools
                          use: the arcade's board in C (machine.c, and board_video.c, its video in the screen's
                          terms), the arcade's sound board emulated (sound_board.c, sound_cpu.c, ym2151.c, k053260.c,
                          and sound.c, the board as the reference's Z80 sees it), the ROM set's reader (rom_set.c),
                          its regions and the data by the original's places (game_data.c, data_places.c),
                          the scripts (script.c) and the translation scaffold's runtime (scaffold_game.c,
                          scaffold_sound.c, konami_cpu.c, konami_ops.c, board_code.c)
runtime/replaced.txt      the functions the runtime has its own for (the settings'), and
runtime/sound_replaced.txt  the sound program's (its self test); sound_board_replaced.txt, the ones of the reference tools' board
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
tools/check_native_sound.py, c_model.py   the game's sound against the original's sound program, and what runs the
                          C of both in Python
tools/check_build.py      what would stop a build or get a warning, with no compiler: the targets' files, includes, types, flow and links
tools/check_c_types.py    the C's types, and where the original has each field of its state (state_places.c), with no compiler
tools/check_open_ram.py, check_same_values.py   the C with the work RAM as a structure and the records as pointers against
                          the C without that step; each expression two versions write in two ways, taken alone
tools/check_same_state.py two versions of the C that have their state in two forms: every function run in both from random
                          states, and what each leaves turned into the original's bytes to compare
tools/check_shared_bytes.py   that what the original has at the same bytes by two names, and the C apart, is never written by one and read by the other
tools/check_against_verified.py   every function against the last version that the 25 scenarios verified (commit 9053c56c), each on its own
                          runtime, from real states of plays (play_verified.py) changed where a condition asks for it
                          (ways_in.py); both_versions.py puts one state in the two and says what each leaves
tools/replay_cases.py, state_side.py, map_scrolls.py   the calls that check found and kept, run again in the two versions; the original's
                          bytes as the C's state, and back; the maps at every scroll they can have
tools/check_data_places.py    the functions that still know a place or a bank of the ROM: none
tools/check_loaded_data.py    the data as the runtime loads them, against the ROM set's; loaded_assets.py, for the tools that run the C
tools/check_asset_files.py    which files of the assets the game loads, and which pieces of the data nothing leads to
tools/check_screen.py, check_cells.py   the functions that reach the screen but by its layer, and the layer's calls by column and row
                          against the same by the original's places
tools/check_masks.py, values_given.py, check_story_places.py   whether a mask that was taken out would have done something; every number
                          given to a state against the cases of the switch that goes by it; the variables that the scripts and
                          the texts name
tools/check_null_links.py   every link that the C follows where nothing shows that it is set, by kind of object and by state, or its why
tools/left_out.py         what the comparison of the state leaves out, by runtime/include/game/state.h
tools/check_wide_sums.py  the sums and shifts the 053248 does in two steps with a carry, as the C's one, from random states
tools/data_records.py, data_links.py   the records of the program's data that lead to other data, for the extractor and for the generator
tools/placed/             the headers the generator's first passes read, of when the memory was by places; the game has none of it
tools/record_rules/       the profile's rules for the functions that read their data and their records through pointers,
                          a file for each part of the game (the decompiler's records.py)
tools/plain_rules/        what only this game can tell the last passes over the C, a file for each (the decompiler's plainer.py)
tools/check_same_c.py     two versions of the game's C that should say the same: every function they write in two ways
                          run in both from random states (c_model.py), in either byte order, with no compiler
tools/treemap.py          docs/treemap.png, the picture above: every function of the two programs by its file, and how its C is (it needs Pillow)
tools/ram_inventory.py    docs/ram_inventory.md: the work RAM's variables, records and odd addresses
tools/noise_report.py     what the C still has of the CPU and of the board, against tools/noise_baseline.txt; check_noise_report.py, that it counts right
docs/                     the design of the state, the screen and the sound, and left_out.md: the functions of the original that the
                          game does not have, or has written by hand, each with its why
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
             driver's; its samples by their numbers, each with its WAV's name and its pitch), other.txt (its tables of
             routines, which the C has as switches, and what has no name), layout.txt (each piece's name, place, length and
             file, for the tools that build the ROM's data back); music/ a Standard MIDI File a song (attract.mid,
             stage_1.mid ... stage_8_boss_1.mid, bonus_1.mid, name_entry.mid, ending.mid...; song_XX for the seven
             songs nothing in the program starts, two of them empty), and music.txt: the song commands each file
             plays for, and what the game plays it for
data/        the 053248 program's data as text, a file a subject (animations, sprite_lists, maps, tile_blocks,
             palettes, palette_effects, texts, screens, spawns, stories, objects, demos, tables, fill), a section
             a piece, every piece named; code_read.txt, the fixed program's code the map engines read as tiles or
             as a map past a map's edge, which the game has to be given as data; structures.txt, the structures
             the record lines name, so that the files read back without symbols.txt; layout.txt, each piece's
             name, length and file, in their order: an empty line starts another set of data, and "- LENGTH" is
             code the original has between two pieces.
eeprom.txt   the ER5911's 128 bytes as the board leaves the factory (the settings the game starts with)
```

- **Sheets.** 4-bit indexed PNGs, 16 sprite cells or 32 tiles a row: a pixel is its pen, as the chips read it.
  The colours are those of the palette most of the sheet's sprites or tiles show with, as the palette sets load
  them: an approximation, for the eye; the game reads the pens only, and its colours are the palettes of
  `data/palettes.txt`. A tile or a cell goes to the first sheet that shows it.
- **Data.** A piece is a section, `[name] kind`, of typed lines that give its bytes back in order: numbers (`u8`,
  `u16` in hex, `s8`, `s16` in decimal), `ref NAME[+N]` for a link to a piece (`set`, for the start of a kind's animations; what leads to a routine is a number),
  `object` for one of the game's 33 objects, by its number, and `name` for one of its variables (`unread` where the game does not ask for it),
  `frame` and `end` for an animation, `sprite` for a sprite list's entry, `colours` for a palette (xBGR 555),
  `text` for the game's texts (`@` a space), `record STRUCT` for a record of a table `symbols.txt` describes, field
  by field, `past NUMBER NAME` and `past NUMBER text CELL` for what the game finds past the ends of a map's list (they give no byte), and lines of their
  own for a scene's map and blocks (`area`), a palette set's loads (`load`), an
  object's setup (`setup`), a tile picture (`picture`), a demo (`demo`) and an object's path (`step`, `loop`).
  A piece is named by `symbols.txt`, else by what names it in the program: the routine whose code reads it, the
  named piece that points at it (an entry of a table by its index: `goon_animations_3`; an animation's sprite
  lists: `goon_animations_3_sprites`), an object kind's animations by what they show; a piece nothing names but
  the one before it is that one's rest (`_rest`) or fill (`_fill`); none by its place. The same assets come out
  whether or not the reference's runs are at hand. `tools/data_assets.py`'s docstring has every line's format.
- **Music.** A file's track 1 is the song (its name, its tempo events, for whoever plays the file: within 0.3 %
  root mean square of the reference's speed on 16 songs timed against it, 0.8 % at most; the game does not read them, its speed is
  the sound program's own), and tracks 2 to 13 the
  driver's channels (the YM2151's eight, the K053260's four), with their loops and parts played as the driver plays
  them; 24 ticks a quarter note, one tick 32 of the driver's units; a note is a Note On and Off at its key (the
  drums on General MIDI's percussion), and what MIDI has no event for (the octave, the instrument, the gate,
  detune, the pitch envelope, the LFO, loops, calls, jumps, held notes, rests) is in sequencer-specific events with
  the driver's bytes. A file shows at most some 3 minutes of its song. The board wires only the YM2151's left
  output; the files pan as the program asks. `tools/sound_music.py`'s docstring has the format.

Edit them and run the game: it loads them. A piece keeps its size (`layout.txt` has it, and the loader stops at one that gives
another), and so do a song's channels and a sample; a note's pitch and length, a palette's colours, a tile's or a sprite's
pens can change. A note a loop or a part plays more than once has to be the same each time it is shown. A sample that
`samples.txt` calls `kadpcm` goes from each level to the next by one of the K053260's 16 steps (none; 1, 2, 4... 64 up; 1, 2, 4... 128 down),
and the loader stops at any other. The game reads every file, and the ones it has no use for as well: the tiles and the
cells nothing shows, the data nothing leads to, the bytes no sample plays (`tools/check_asset_files.py` says which).

## Reading the C

The 053248 program's C lives in `src/`, in files by subject:

```
game.h  ram.h  table.c   the prototypes; the game's state (struct game) and its objects' and records' structures,
                         the data's tables and records; what the runtime calls (the start, the frame's routine and
                         what follows the sprites' copy) and the registry of the tables the game loads by name
state_places.c           no code: where the original has each field of the state, for what compares the two (projection.c)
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
          dreamland_boss_objects.c  stage_7_boss.c  stage_7_boss_door.c  stage_8_boss.c  burns_robot.c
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
sound/    sound.h  main.c  music.c  chips.c  fm_effects.c  pcm_effects.c  drums.c  unused_effects.c  tables.c  self_test.c
                         the Z80's: the reset, the commands and the main loop; the music; what it asks of the voices;
                         the effects; the drums; the tables it reads by name; and its self test, to be read, not built
```

Each file's header says what it holds; `symbols.txt`'s `file` lines give each stretch of the program to its file,
and a file's functions are in the order of their addresses. What the C uses besides memory is in
`runtime/include/game/support.h`.

- **State.** All the game keeps is one plain C structure, `game` (`struct game`, in `ram.h`): its variables by name
  (`game.game_mode`, `game.step_phase`, `game.camera_x`), its arrays (`game.player_controls[2].held`, `game.floor_map[]`) and
  its records (`game.objects[33]`, the four players at 0, 2, 4 and 6, each with its second sprite's object after it, then the
  four lists the dispatchers run; `game.sprites[256]`, `game.depth_rows[192]`, `game.palette_job_slots[64]`). A record that
  leads to another has a pointer to it (`object->parent`, `object->target`), `NULL` where the original has 0. Nothing is where
  it is because the arcade had it there, and there is one declaration for both byte orders. To compare a frame with the
  original's, `runtime/src/projection.c` turns the state into the original's bytes at the original's places, by the table the decompiler
  writes from the structures (`src/state_places.c`); the game does not use it. The decompiler does this in a last step over its C
  (`tools/core/decompiler/{scratch,native,state_variables}.py`, its rules in `tools/plain_rules/`), which `tools/check_same_state.py`
  compares with the C from before it. Where the original has two things at the same bytes by turns,
  `game` has a field for each, and `tools/check_shared_bytes.py` looks that nothing is written by the name of one and read by the other's.
  The design, and what the original does by accident (with a link that is 0, with what the last thing at a place left there), is in
  [docs/ram_design.md](docs/ram_design.md). The fields
  every object has are the object's own (`object->animation`); what each kind keeps in the rest of its bytes is a view
  of the object for its family of functions (`boss->stage_3_boss.join_wait`), and a family whose name starts with
  another's reads that one's fields too.
- **Data.** The game's data are read by name, with their types, and neither the C nor the assets know where the ROM had
  them: no function of `src/` (but those of `src/board/`, kept to be read) has an address or a bank of the program's ROM
  (`tools/check_data_places.py` counts them). `game_tables` (`src/table.c`) says each table the C reads and the kind of record it
  is of, and `game_records` what each kind is made of: its numbers and what its links lead to. The loader
  (`runtime/src/program_data.c`, `game/program_data.h`) makes the C's arrays of the assets' pieces of those names, and a link
  in them a pointer: a table of tables is one of pointers (`layer_maps[layer]`), and a
  record leads to its lists by its fields (`stage_slots[0].entries`, `setup->box`, `object->behaviour->ranges`). Records and
  lists go from function to function as pointers (`take_hit_box(object, ninja_body_box)`, `const uint8_t *text`;
  `tools/core/decompiler/records.py`). Where the game's state keeps its place in the data (a script's next byte, the next enemy
  of a wave) the field is a pointer of the type of what it leads to (`object->story_actor.script = script + 1`,
  `game.spawn_next = game.spawn_next + 1`; `tools/core/decompiler/by_name.py` says which they are and `native.py` puts them): the
  original's 16 bits of it are worked out only to compare a frame (`game_data_number`). Where the camera comes to the end of a map, the screen's edge asks for a strip that is not the map's: `data/maps.txt` has it,
  in the map's section and said to be past its end: nearly always the text layer's colours, from a cell on (`past 9 text 0000`), which `map_strip_cells` gives as
  the cells of a strip ([docs/native_video.md](docs/native_video.md#what-a-map-reads-past-its-end)). A map's column
  that goes on past the map's last row takes for blocks whatever follows, links too (the card of stage 5 shows one): so the
  loader leaves in a link's two bytes the number the original has there, which it works out by where the link leads
  (`put_link_number`, `runtime/src/assets.c`), and no asset has it. A picture or a text
  with a few bytes before its tiles or its letters is a list of bytes (`picture[2]`, `data_word(menu + 1)`), and a
  function that goes through one hands back where it got to (`test_print`). The variables the program
  keeps in parts of the video's memory that draw nothing (1840-18FF, 3840-386F) are fields of `game` as the others are
  (`game.bonus_2_state`).
- **The screen and the cabinet.** The C says what it wants on the screen: `draw_cell(LAYER_TEXT, column, row, tile, colours)`,
  `scroll_layer_a(x, y)`, `set_layer_depths`, `blank_screen`; and asks for the
  controls, `player_switches(player)`, and the settings, `eeprom_read_byte(cell)`. No register, port nor chip is named
  (`tools/core/decompiler/board_calls.py` turns the original's accesses into those calls, by the profile's rules).
  The 78 functions that only served the board are kept apart, in `src/board/`, to be read.
- **Numbers with a name.** What a number means is its name where the code that uses it shows it: the sounds, the kinds of
  objects, an object's state, flags and animation, a mode's steps, what an attack does to whom it hits
  (`object->state = OBJECT_HURT`, `case PLAYER_THROW_WEAPON_AWAY:`). They are the enums and defines of `src/ram.h`, from
  `tools/plain_rules/numbers.py` and the names of the handlers the numbers lead to.
- **The last passes.** Over the C as the machine's code gives it go twenty-nine more, each for one kind of what the CPU's ways
  left in it (`tools/core/decompiler/plainer.py`, the profile's `PLAINER`): `places` (screen positions, settings, objects
  and data the C had as numbers), `fields` (two fields of a byte that the original moves as one word, each by its name),
  `halves` (a variable or parameter that carried two values, as the two of them), `indexes` (tables by the number of the
  entry, not by it doubled), `loops` (`for`, steps and tests as they are written by hand), `banks` and `numbers`, above,
  `casts` (which fields and variables are signed, and no cast that changes nothing), `bytes` (a byte of a word written
  alone, `HIGH_BYTE(object->z_speed) = 0xF8;`), `results` (what a function hands back is its result, not a place it is
  given to write), `flags` (what is only true or false is a `bool`), `links` (a record that leads to another one, above),
  `board` (a cell drawn and not its two halves, `draw_cell(layer, column, row, tile, colours)`; records cleared and copied by their
  fields), `units` (a number in what it counts: 60 frames, `PIXELS(3) / 2`, a heading), `direct` (a call goes to the function
  itself, where the original went through a table of jumps to get to another bank), `repeated` (the same code written several
  times, once, and the long functions in their parts), `requests` (a caller calls what it asks for, not an entry that jumps
  by a number put before), `pairs` (a word that is two things, a state and its wait, is two parameters or two fields),
  `masks` (`switch (object->state)`, not `& 0x7F`, where no state has the top bit), `carry_bits` (what a jump's doubling left
  in the carry, always 0), `heads` (a result nobody asks for is not given, a parameter nobody reads is not taken), `wholes`
  (a half that is written alone where the other is 0 is the whole, and the other sums of the processor's bytes as the
  numbers they are), `second_names` (a function that only calls another is not one more), `literals` (`0`, not `0u`, where
  C gives the same value),
  `declared` (each variable where it is first set, and none for a value used once), `cells` (a cell of the screen or of the
  floor by its column and its row), `by_name` (the data by their names and types, above), `scratch` (the bytes any routine takes for
  what it is doing, as variables of each) and `native` (the state in `struct game`, by name and by pointer, above).
- **Registers.** Everything a function keeps in registers is a parameter, a result or a local, named by
  `symbols.txt` or by what it holds (the object a handler runs on is `object`, a player's record `player`). What
  one routine leaves in Y for another it calls is a parameter of that one (`tools/core/decompiler/handed.py`, which
  follows the value through the whole program): no global variable holds a register.
- **Results and flags.** A function hands back one value as its return value and more through pointers
  (`uint8_t *p_column`); a caller's variable goes in and comes out. What a routine happens to leave in a register is
  neither: a result, a parameter or a pointer that nothing in the program reads is not in the C, nor one that hands
  back what it was given (`tools/core/decompiler/demand.py` and `steady.py`, over the whole program at once). A 6809 routine often answers in a flag, the
  carry mostly: in the C that is a `bool`, which the comment above the function explains
  (`if (take_free_object(&balloon, 2))`).
- **Sums.** The 053248 adds 16 bits at most: it moves a place (a word and its fraction, a byte) by its speed in two
  steps joined by the carry, and in the C that is one 32-bit sum (`moved_x`, a 16.8 value: `moved_x >> 8` is the
  place). A shift of 16 bits it does a byte at a time, the bit between them in the carry, is one shift too
  (`robot->x_speed >>= 2`). The scores and the clocks, which it keeps in decimal digits, two a byte, are plain numbers here, and what
  shows them takes the digits out (`docs/ram_design.md`).
- **No memory by its place.** What the code goes along is an array of the state or of the data (`sprite = sprite + 1`,
  `&game.objects[8]`), and the screen is reached by the drawing layer, by a column and a row (`runtime/include/game/screen.h`). A
  stretch the CPU clears with one of its block instructions is a function that clears each variable by its name (`clear_scene_variables`,
  `clear_object_doings`), whatever the order they are in. The program's data has none either. A placement, a story's start and the lists of objects say an
  object by its number (`&game.objects[placement_record->object]`), and a story's script, a page of the test mode or a profile's text says a
  variable by its name in the assets, which is a number in the game (`runtime/include/game/data_names.h`) with a case for each
  (`object_named` and `set_named`, in `src/scenes/story_actor.c`; `tools/check_story_places.py`). Where the
  original goes by the number of an object's place itself, the C says what it comes to, by which object it is: the last boss's first
  random number, where it aims, a count of stage 3's second boss. `docs/ram_design.md` has them one by one.
  `tools/noise_report.py` counts all of it in the game's C, and there is none: 0 `ram_addresses`, `pointer_conversions`, `ram_blocks` (runs of
  fields cleared or copied by the structure's order), `table_addresses` and `rom_functions`.
- **What nobody reads is not written.** A few bytes the original leaves and no function reads are not in the C; the comparison of the state
  leaves them out by name (`runtime/include/game/state.h`, `STATE_UNREAD`), and `tools/check_shared_bytes.py` looks at every function for
  one that reads them.
- **Comments.** Every function has a comment above it in the game's terms (the `comment` lines of `symbols.txt`
  and `sound_symbols.txt`); code nothing runs starts with "Unused:". The rest of `symbols.txt`'s comments keep the
  evidence: the instructions of the listing that show each name.
- **Control flow.** Loops, `if`, `switch` and `return` come from the original's branches; there is no `goto`. A
  jump through a table of handlers (a mode's steps, an object's states) is a `switch` on the number that picks the
  handler (`switch (game.step_phase)`), each case the call of the handler the table holds there. The original
  doubles the number in a byte for a table of words, so bit 7 never counts: where it may be set, the C has the mask
  (`switch (object_type & 0x7F)`). The cases are the numbers the game writes. The original does not check the index; `symbols.txt` gives each table its first and last entry, with
  what shows them, and `decompile.py --checks` writes a build that stops at an index outside them. In the sound
  program, the handler a channel keeps is a pointer to the function (`channel->handler`). Where the original's jumps cross in a
  way blocks cannot, the place they meet at is a function of its own, with its name (`enemy_pick_action`,
  `player_team_go_on`, `music_play_note`): no variable is there only to say which way the code came. A
  function whose every path returns from a switch ends with `unreachable()`. A routine that drops its own return
  address and returns to its caller's caller hands back `true`, and its caller returns at once (`left_caller`, in an enemy's
  death).
- **The frame.** There is no interrupt. `next_frame()` is where the program has nothing left to do in a frame (the main
  loop with no job, and a wait of the start); the runtime shows the screen, hands the frame to the port and calls
  `run_frame`, what the original does at each VBLANK, and `sprites_taken`, what it does once the sprites are copied.
  The settings' reads and writes are the runtime's own (`runtime/replaced.txt`), and what tried the board out (the
  power-on test of its memories, ROMs and sound computer, and the test mode's pages for them, the switches, the coin
  slots, the screen, the colours and the sounds) is not in the game: 68 functions, kept in `src/board/` to be read
  (`BOARD_TESTS`, in `tools/game_profile.py`). The credits are the game's, and stay. The sound program's are in `runtime/sound_replaced.txt`.
- **The sound program.** `src/sound/` is the Z80 program the same way, and plays the game's sound over a layer of the game's own
  ([docs/native_sound.md](docs/native_sound.md)): what it knows is
  one structure, `struct driver`, with its 12 channels as an array of `struct channel` (`FM_0` to `FM_7` the synthesizer's, `PCM_0` to
  `PCM_3` the sampler's), and a function takes a pointer to a channel; what moves a channel's sound on is a function it keeps
  (`channel->handler`); its data is pointers by name that the assets give (`src/sound/tables.c`), and a song's jumps are positions in the
  song. The self test's results it kept in the Z80's other registers are globals (`self_test_failures`, `program_rom_sum`), and where it
  wrote the chips there is a call by name (`synth_key_on`, `sample_choose`...). The reference tools' (`--timed`) has the chips through the
  board's bus, its channels and its data by the Z80's addresses, and `z80_block(cycles)` at each stretch of code with the time it takes, so
  the chips' timers, the interrupt and the samples happen when they did on the board. `tools/noise_report.py` counts none of the kinds of
  the sound's memory model in the game's (`sound_structures`, `sound_table_addresses`, `sound_places`...).

What the C keeps of the original's machine code, and why (`python tools/noise_report.py`, on 31-12-2026):

- No variable is a flag of the CPU (`flag_variables`, `passed_flags`: 0): what a routine answers in one has the name of what
  it says, and the carries between the two bytes of a sum or a shift are gone. One says more of the machine than of the
  game, because the original does: `stage_7_boss_keep_in_y` subtracts the low part of a place and then adds the high one
  with what the first borrowed (`borrow`).
- 19 partial writes, `LOW_BYTE(x) = y` (`partial_writes`), all in the game's own code: one byte of a field changed in place and
  the other left as it was, which is not 0 or is not known to be. Nine give an object the whole pixels of a speed and leave the fraction
  (`HIGH_BYTE(object->z_speed) = 0xF8;` in `cap_fall_and_land`), `food_jump_out_start` puts a random fraction,
  `bonus_2_end_pose` and `bonus_1_blow_until_done` the high half of a level, which is what the bonuses' results go by, and
  `goon_hat_floor_priority` writes a height one byte before its place, a fault of the original's. `portraits_run` puts its last wait in
  the high byte of the timer it was counting, and `bonus_2_wait` counts in the low byte of the instructions' time, from what a button
  left of it. The other four are in `set_named`: a story's script has an operation that writes one byte of a variable it
  names, and four of those are half of an object's `y`, `y_speed` or `z`. Two bytes that hold two things have a name each (`object->football_player.wait`), and no value is made of a part of
  another (`mixed_partial_writes`: 0).
- No sum is made as the CPU makes it (`cpu_helpers`: 0).
- 11 copies of a variable into another or of a table's address into a variable (`copies`), all in the game's own code: where a
  text's next line begins (10, `test_print`), and a value kept because the original changes the one it came from.
- No function reaches the tiles by a cell's number nor goes round the drawing layer (`tile_functions`: 0). The link a sprite
  has to the object that lends more of them (`borrowed_object`) is the game's own and no part of the picture, and is not counted.
- No place reads or writes several fields at once, as the original does with a word over two bytes (`wide_access`: 0).
- 11 answers left at a place the caller gives, right before the function's own one (`copy_backs`, in 6 functions): they have
  more than one, and somebody reads each (`take_free_object` says whether there was a free one, and leaves it in `*p_slot`).
- No place reaches the original's memory (`mem_access`: 0). Where a link of the original's is 0 and it goes on, what it finds at
  place 0 is an object of the state's here (`game.nobody`, by `object_or_nobody`): the target of an enemy with none yet, what a
  player has just thrown. An object that has filled all its sprites leaves its shadow there too, which is not drawn (`game.nobodys_shadow`).
  None is copied or filled by one of the CPU's block instructions (`block_operations`: 0), and there is no access to a device
  of the board (`board_registers`: 0).
- In nine places of five files the original names one of the lowest places (002F, 0031, 003C...) where it means a field of the
  object, or a number, and what it reads and writes is the colour of one of the first tiles: the C says that
  (`cell_colours(LAYER_TEXT, 47, 0)`, in `src/bosses/bear.c`, `football_player.c`, `stage_8_boss.c`, `src/bonus/results.c` and
  `src/players/states.c`).
- One of all those works out the place it reaches, because the original does: `stage_8_boss_reel` has the address of its table
  of limits for a cell's number, adds how many players there are, and takes its limit from the colours of that cell.
- 7 casts, all in the game's own code: two products of 16 by 16 bits (`bonus_1_stretch_width`, `_height`), the
  low byte of the original's number of a floor cell, left in a speed's fraction (`stage_8_boss_phase_2`), and four tables
  read by an object's `parameter`, which the original turns into bytes in 8 bits (`goon_walk_in_set_up`, `goon_drop_set_up`, `rising_zombie_setup`, `wandering_zombie_setup`): from
  32 on, or 64, the byte goes round, and no record of the data makes an object of these four kinds, so nothing shows how
  far it gets. Where the data shows it the cut is gone. No value the decompiler works out once nor stack slot is left
  named by a number or its place (`temp_names`, `stack_names`: 0).
- 15 functions that only call another one with their own arguments (`only_calls`), 5 of them in the game's own code: the three names by
  which the runtime calls the program (`game_entry`, `game_frame_routine`, `game_sprites_taken`), the program's name of the settings'
  reading, which is the runtime's (`eeprom_read_byte`), and what a story clears of a player, which is what any object of a kind has
  (`story_clear_player`).
- 175 `unreachable()` after a switch whose every case returns. No jump goes through a table that holds no code (`invalid_jump`: 0):
  the only one that did is in code nothing runs, whose table has no handler.

With nothing of all that but the copies and the casts, 4,314 of the 4,334 functions (99.5 %) and 99.9 % of the lines of
code; with nothing but those and the parts changed in place, 4,328. The 78 functions of
`src/board/` are not counted.

## How the port works

- **Game code.** The 053248 machine code is decompiled to C (`src/`), so the game runs
  natively with no CPU emulation. `runtime/src/game_program.c` runs it by frames: the program takes no time, and the
  next frame comes where it has nothing left to do, as on a board fast enough never to lag.
- **Data.** The game loads its assets (`runtime/src/assets.c`, `png.c`, `music.c`), each file as it is, and never puts the
  ROM's regions together again: the sheets of tiles and of sprites' cells, each on its own (`runtime/src/pictures.c`), the
  samples and the songs for the sound program, the factory settings, and the programs' data, piece by piece. The numbers the
  original keeps in its state and in its maps (a tile's, a cell's, the address of a piece of data) are names for those, and
  an index says which sheet or piece each is in. The tables the C reads by name are copies the loader makes, each
  element in the host's byte order (`src/table.c`); a read past the end of all the data stops the game. It
  opens no ROM.
- **Video.** A screen of the game's own (`runtime/include/game/screen.h`): three layers of tiles, up to 256 sprites and
  2048 colours, as plain values, and `runtime/src/screen.c`, which draws them into a picture of 320 x 224, in integers.
  [docs/native_video.md](docs/native_video.md) has the design, what was compared, and what was not. The arcade's video
  chips are only in the reference.
- **Sound.** The arcade's own sound program, decompiled (`src/sound/`), plays the songs and the effects, over a sound layer of
  the game's own (`runtime/include/sound/layer.h`): a synthesizer of four operators for the voices that were the YM2151's,
  and a sampler that plays the extracted WAV files for the K053260's. There is no Z80, chip, register nor interrupt in it.
  `runtime/src/game_sound.c` hands it what the game asks for, `sound_schedule.c` runs its passes when they would have come, and
  `native_sound.c` mixes in 16-bit stereo, in integers, at the rate the port asks for. The same program with the chips'
  registers and the Z80's clocks, over a YM2151 and a K053260, is built only with the reference tools
  (`SIMPSONS_REFERENCE_TOOLS`), for `kref` and `tools/check_sound_board.py`. [docs/native_sound.md](docs/native_sound.md)
  has the design, what was compared with the original, and what was not.
- **Platforms.** A port provides a window, input, audio output and the frame's pace (59.185 frames a second),
  through the game's calls (`runtime/include/game/game.h`: load the assets, reset, run, and a hook at the end of
  every frame) the controls (`runtime/include/game/controls.h`) and the picture
  (`runtime/include/game/screen.h`); `ports/sdl2/` is the first.
- **A wider screen.** The places where the code takes an object away, stops it or keeps it in at a side of the
  screen are written by the edge and the margin past it (`symbols.txt`'s screen-edge section: `PAST_LEFT(0)`,
  `SCREEN_SPAN(0, 0)`, `X_BETWEEN(object->x, PAST_LEFT(64), PAST_RIGHT(64))`, in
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
