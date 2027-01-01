# From a new clone to "N of 17"

Run on 31-12-2026 with GCC 16.2 (w64devkit 2.12.1) and Ninja on Windows: the game, its window and `kref` build with no warning, and the
count is **17 of 17** (below, "What was run"). The commands for the other compilers were only read against `CMakeLists.txt`.

The 26 scripts are 17 that the game plays and 9 that it does not (`eeprom_reset`, `test_*`: the power-on
settings' reset and the test mode's pages, which the game has not). So the game's count is **N of 17**; the other 9 run
on the reference and on the translation scaffold, where all 26 can be compared.

## The commands, in order

All from the repository's root: the programs find `rom/`, `assets/` and `build/data_places.txt` from there.
On Linux `python3`, and the programs have no `.exe`.

### 1. Once, whatever the compiler

```bash
python tools/verify_rom.py
```

```bash
python tools/extract_assets.py
```

```bash
python tools/extract_assets.py --check
```

The C has to be the one that goes with the runtime. **While `src/state_places.c` is not there, `src/` is older than the
runtime and nothing links**: write it again, as after any change to the rules, the runtime or `symbols.txt` (it reads the
assets' names, so after the extraction). The game's writer keeps the whole program at once and needs more than 2.4 GB
of memory:

```bash
python tools/decompile.py
```

```bash
python tools/decompile_sound.py
```

The reference needs the sound program with the chips' registers too (`kref` is built without a sound board where this is
missing):

```bash
python tools/decompile_sound.py --timed --out build/sound_timed
```

### 2a. Visual Studio

```bash
cmake -S . -B build/msvc
```

```bash
cmake --build build/msvc --config Release --parallel 6
```

`--config Release` is not to be left out: a Debug game does not end a long script in the 15 minutes it is given.

```bash
python tools/check_scenarios.py --video --jobs 6
```

### 2b. GCC (MinGW on Windows, or Linux)

Its own folders, so that it does not write over the other build's programs or runs:

```bash
cmake -S . -B build/gcc -G Ninja -DCMAKE_BUILD_TYPE=Release -DSIMPSONS_BIN_DIR="$PWD/build/bin_gcc"
```

```bash
cmake --build build/gcc --parallel 6
```

```bash
python tools/check_scenarios.py --video --jobs 6 --bin build/bin_gcc --out build/scenarios_gcc
```

Without Ninja: `-G "MinGW Makefiles"` on Windows, `-G "Unix Makefiles"` on Linux, with the same two `-D`. On Linux and
macOS, `ulimit -s 65536` first: the game nests its calls as the program does.

### 3. Reading the result

A line a script: `identical`, or the first frame at which the state, or else the picture, differs. N is the number of
`identical`; the line `not the game's:` names the 9 left out. The state is compared from frame 5 on, the picture from the
first. The runs are in `build/scenarios_game_state/` (`--out` for another); what `build/scenarios/` holds of runs before
30-12-2026 is left as it is.

The references can be made first and alone, all 25, with `kref` and no game; a comparison then takes them with
`--native-only` (as does any second run of the game over references already made):

```bash
python tools/check_scenarios.py --reference-only --video --jobs 6
```

The sound is not part of it (README, "The sound is compared by what the sound program asks for"):

```bash
python tools/check_native_sound.py --jobs 6
```

### 4. All 25, on the translation scaffold

```bash
python tools/recompile.py
```

```bash
cmake -S . -B build/msvc
```

```bash
cmake --build build/msvc --config Release --parallel 6
```

```bash
python tools/check_scenarios.py --video --jobs 6 --translated
```

### 5. A script that differs

The number in `differs from frame N` counts the lines from 0: the frame to dump is the number that starts line N+1 of the
script's `hashes.txt`. Make the two folders, then dump that frame from each side and compare the files
(`FRAME_memory.bin` is the state by the original's places):

```bash
build/bin/kref --script tests/controls/NAME.txt --dump FRAME --dump-dir build/diff/kref
```

```bash
build/bin/simpsons_game_headless --script tests/controls/NAME.txt --dump FRAME --dump-dir build/diff/game
```

## What could still stop it

| How it looks | Why, and what to do |
|---|---|
| Compile errors on `game.` members, or `state_records` not found | `src/` is older than the runtime: write it again (step 1) |
| `decompile.py` ends with `MemoryError` | It did not fit: close what else takes memory, and use a 64-bit Python. Here it stopped before it wrote a file |
| Other compile errors (no warning stops a build: nothing asks for `-Werror` or `/WX`) | Only GCC 16.2 has built this C and this runtime. `python tools/check_build.py` reads them as other compilers would, and is none. Change the rule or the runtime, not `src/` |
| `The game's assets in assets cannot be read: data/layout.txt: a line it does not read (...)` | Assets extracted by an older extractor: extract them again |
| `The states do not compare with the original's: ...` | `build/data_places.txt` is missing or of other assets: run from the root, with the assets extracted into `assets/` |
| `The ROM set in rom cannot be read` | Run from the root, with the ROM set in `rom/` |
| `kref` or an oracle (C++, MAME's cores) does not compile | `-DSIMPSONS_REFERENCE_TOOLS=OFF` builds the game without them, to see that it is sound; the comparison needs `kref` |
| `The reference tools need Python 3` when configuring | `-DPython3_EXECUTABLE=` with the Python's path |
| A generator or cache error when configuring | A folder configured with another generator: delete that `build/` folder |
| `reference: it ended with code C0000135`, or the same after `differs from frame 0` | MinGW's libraries are not found: its `bin` in `PATH` |
| `it ended with code C00000FD` (Windows) or `-11` (Linux) | The stack ran out: on Linux `ulimit -s 65536` |
| `did not finish in 15 minutes` | A build without optimization (`--config Release`, `-DCMAKE_BUILD_TYPE=Release`), or too many `--jobs` |
| The results are the other compiler's | Both builds in `build/bin/`: the last one wins. `-DSIMPSONS_BIN_DIR` and `--bin`, as in 2b |
| Old runs compared, everything differs from frame 4 | `--native-only` over `--out build/scenarios`: those hashes are of another kind. Leave `--out` out |
| No `simpsons`, "No SDL2" | Only the window: the scripts do not need it |
| In the repository, not in a copy: `check_scenarios.py` writes to `build/scenarios/` again | `tools/core` is a submodule: what was changed in it here (the runs' folder, what is said of a program that stops) has to be taken to [arcade-decomp](https://github.com/cheviman/arcade-decomp) and the submodule moved, or a clone gets the old script, which writes over the kept runs |

## What was run

With the compiler, on 31-12-2026 (`check_scenarios.py --video`): the 17 scripts of the game, 299,101 frames, the same as `kref`'s in
state and picture. The first run found two things that no reading of the C had: bonus 1 read the list of a map's strips past
where it is kept, and SDL2's two libraries were linked in the wrong order for GNU's linker.

Before there was one, with Python 3.12 on Windows, over the runtime and the tools of `9dc26b1` with this commit.
The game's C is one written from `39a0d9c` (what the writer had changed since is its rules about comments); `src/` of this
branch was not written.

| What | What it gave |
|---|---|
| `verify_rom.py` | 14 of 14 files |
| `extract_assets.py`, into a new folder | 114 sheets of sprites and 71 of tiles, 10,355 pieces of data, 1,243 of sound data, 163 samples. `--check`: the same as the ROM set (this one at `882e207`) |
| `check_asset_files.py` | 424 files, 0 wrong; 163 of 163 samples; 10,363 pieces |
| `decompile_sound.py`, and `--timed` | 730 and 734 functions; the first is the code of `src/sound/`, comments aside |
| `recompile.py` | 48,943 instructions, 0 not translated |
| `check_state_hash.py` | 53 of 53 states of four plays (attract 1,800 frames, four players 1,800, stage 1 2,400, bonus 1 3,400) have the same hash from the reference's memory as from `struct game`. 46 changes put in, all as they should be: a byte of each kind of place is seen, what is left out is not |
| `check_build.py`, for Windows, MinGW and Linux | 0 that stop a build; 9,743 warnings of unused variables in the scaffold, 745 more with `-Wextra` or `/W4` |
| `check_scenarios.py`, with stand-ins for the two programs | the runs go to `build/scenarios_game_state/` and a file planted in `build/scenarios/` stays (the script before writes over it); a program that ends with a code is said to |
| `decompile.py` | **not to its end**: stopped at 2.4 GB, this computer's limit for a job, after 10 minutes, as it wrote the C (at `882e207`) |

Not run: another compiler, the game compiled for a big-endian computer (in Python it ran as one: the README), and the translation scaffold.

What `check_state_hash.py` can not see: a field that is missing or out of place where every state of the plays has 0 there
(of the 10,826 bytes a field stands for, 4,686 were not 0 in some state; the 2,436 with none were 0 in all); whether the
game, as it runs, puts the right values in `struct game` and the right screen; and what a compiler does otherwise.
