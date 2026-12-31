# The game's sound

The game's music and effects are played by the arcade's own sound program, decompiled (`src/sound/`), over a sound layer of
ours (`runtime/include/sound/layer.h`): a synthesizer for the voices that were the YM2151's and a sampler, which plays the
extracted WAV files, for the ones that were the K053260's. There is no Z80, no register, no chip and no interrupt in it. What
this page calls *the original* is the program as it was, driving the two chips; the reference tools build that one ("The
reference's", below).

**State (31-12-2026): written and checked without a compiler. Nobody has compiled it or heard it yet.** What was compared, and
what only a build and a pair of ears can tell, is in the last two sections.

Until 30-12-2026 the game played with an engine written by hand (a sequencer, and scripts for the effects). It was as the
original in what it told each voice, but it was not the original's program: it is gone from the game.

## From a request to the speakers

| | File | |
|---|---|---|
| The game | `runtime/src/game_sound.c` | a request of the 053248's program, a sound and an argument, put where the sound program looks |
| The time | `runtime/src/sound_schedule.c` | runs the program's passes when they would have come |
| **The program** | **`src/sound/*.c`** | **the original's: the requests, the priorities, the songs' tracks, the effects, the drums, the fades** |
| Its surroundings | `runtime/src/sound_program.c` | its data out of the assets, the port, the three functions replaced |
| The layer | `runtime/src/sound_synth.c`, `sound_sampler.c` | eight synthesizer voices, four sampler voices |
| The mix | `runtime/src/native_sound.c` | blocks of 16 samples, at the output's rate |

The port sees `runtime/include/game/native_sound.h` only: load, reset at a rate, ask, the answer, and the next samples.

### The program

`tools/decompile_sound.py` writes it twice from the same analysis:

- **for the game** (`src/sound/`): what it does to the sound is a call of the layer, by name: `synth_instrument(voice, patch)`,
  `synth_pitch`, `synth_key_on`, `sample_choose(voice, sample)`, `sample_start`... `sound_symbols.txt` says which writes of the
  original are which call (its `event` lines; `tools/core/z80/events.py`), and the generator stops if any access to a port, a
  chip or a bank is left over. The waits for the chips, the timer and the interrupts' windows are gone: a pass is a function,
  `sound_main_loop`, that takes the request which waits, once;
- **for the reference tools** (`--timed --out build/sound_timed`): with the chips' registers and the Z80's clocks, as
  the reference checks it.

The game's has three steps more than the reference's: `tools/core/z80/native.py` turns the Z80's memory into the structures and pointers below, and
`tools/core/z80/plain.py` runs the passes the game's own C takes last (the casts that change nothing, the flags, the numbers'
suffixes, where each variable is declared), both by the rules of `tools/plain_rules/sound_native.py`; and the comments of `sound.h` come from the `describe` lines of `sound_symbols.txt`, the generator stopping at one
that describes nothing.

It is the same program: 729 functions in the game's, 3 of them in `self_test.c`, which the game does not build. The five fewer
than the reference's (734) are the two that wrote a value to the YM2151, the one that started its timer again, the return
of the interrupt that waited for the K053260 (the layer's calls are in their place) and the one that read two bytes of a song's
header, which is a line of `start_song`. A few parts of a function that it repeats have one of their own here (`static`, 7).

Three functions are replaced (`runtime/sound_replaced.txt`; what they were is in `src/sound/self_test.c`), all of them its
self test, which looked after chips the game does not have. The check runs the original's too, beside the reference's:

| Function | What it did | The game's |
|---|---|---|
| `sound_reset` | wrote and read back every byte of the Z80's memory | nothing to try: the program starts over after the time it took |
| `check_rom` | added up the program's ROM | there is none: the time it took, and the sum of a good one |
| `check_samples` | added up the samples' ROMs through the K053260, for request `FE` | the samples are sound files: the time it took, and the sums of good ones |

Only the arcade's power-on test and its test mode ask for those sums, and the game has neither; the translation scaffold, which
runs the whole 053248 program, does.

### What it knows

One structure, `struct driver` (`src/sound/sound.h`): its variables by name, and `channels`, an array of 12 `struct channel`,
the synthesizer's eight and the sampler's four. A function is given a pointer to a channel. Each field has a place of its own; the
original kept the fields of an effect, of a drum and of the music in the same bytes, since a channel plays one of them at a time.

What moves a channel's sound on is a function, `channel->handler`, which each pass calls: an effect is a chain of them, each
saying which comes next. The original kept its address and jumped to it.

No field, no structure and no function has an address of the Z80's, an order of bytes or a size it has to have.

### Its data

Each table and each instrument is a pointer with a name, `fm_effect_08_patch`, `note_lengths`, `samples`; `src/sound/tables.c`
lists them, 371, and `sound_program_load` sets each to the piece of the assets of the same name (`game_assets_sound_piece`),
with its values of two bytes in the computer's order. What starts each effect and what plays each drum are tables of functions
there too. No number of the C is a place of the original's ROM.

A sample is `struct sample`: its pitch, its levels and how many, and whether the original has it packed, which the program keeps a bit of
for each voice. An instrument says its sample by its number: `sound_data/tables.txt` has them in that order, each with the name of its
WAV and its pitch.

A song is `struct song`: its data, and where each of its 12 tracks starts in it. When a track jumps, repeats a part or loops, where it
goes on is a position in its song's data. `runtime/src/music.c` makes them so from the MIDI files; the original's tracks have the Z80's
addresses there, and a bank for each song. It looks at every command a track can come to, and refuses a song (with its file and what is
wrong) that jumps out of itself, ends a loop or a part that did not begin, or asks for a drum kit or an instrument there is not: the
program takes a song as it is.

Two pieces are 256 bytes of the original's own code, which it reads as numbers: `random_numbers` (drum 4 of the synthesizer's second
kit) and `program_bytes` (`next_pointer_byte`, which nothing calls). They are extracted like the rest.

What does keep a place of the original is outside the program: `sound_data/layout.txt` says where each piece was, for the tools that
build the ROM's data back; `sounds/samples.txt` says where each sample's bytes were in the K053260's memory, for the same; and
`song_headers` and `song_banks` say which MIDI file is each song (`runtime/src/assets.c`). The tempo events of a song's MIDI file are
for whoever plays the file: the game does not read them.

### The time

On the arcade each pass waited for a timer that the pass before had started: 7168 clocks of 3.579545 MHz, 2.0024 ms. A pass
with many notes to play lasted more than that, and the next began late. The songs' tempo is made of both: they are up to 9%
slower than the timer alone.

`sound_schedule.c` keeps that without a clock of the Z80: the timer's steps are as they were, and each call of the layer and
each byte read says how long it took (`SOUND_COST_*`, `sound_takes`). Those numbers were fitted (least squares) to the
passes of 14 songs run with the original's clocks. Passes are run when their time comes, to the block (a third of a
millisecond at 48000 Hz); a pass run late does not move the next one.

A pass is run at one go, but a sample it starts is heard where the pass would have been by then (`sound_ahead`, the voice's
`wait`), and what the voice had before is heard until then. It matters when one pass starts two or more: the coin's three (`40:02`) are 0.345 ms apart, on the arcade and here, and
together they were 2 to 3 dB louder around 1 kHz. The synthesizer's keys go on as the block starts, whatever the pass had done before.

### The synthesizer

The instruments are frequency modulation: four sines with an envelope each that bend each other's phase in one of eight ways.
Recordings of them were the other way. Synthesis was kept because the songs bend, detune and let the instruments ring over
eight octaves, and the assets have the instruments, not recordings.

It is not a YM2151: it has instruments, pitches, levels and keys; it runs at the output's rate with 32-bit phases; its envelopes and
its vibrato move once a block, the gain in a straight line in between. What the program never asks for is not made, and the
check fails if it does: the noise, a tremolo, a shared wave of noise.

### The sampler

A voice plays its WAV's levels once, each held until the next (as the arcade played them: nothing smooths them), at
3579545 / (4096 - pitch) levels a second, with a volume and seven places from left to right. The program does the rest: which
sample, the decay once its key is off, the effect that moves.

The output is half the synthesizer, the same on both sides, plus half the samples in stereo, cut at 16 bits: the arcade's
own proportions and its wiring, which leaves the YM2151's right output unconnected. The K053260 cuts its own sum at 16 bits before
that, and the sampler does not: in the coin 4 samples a side go past them, as on the arcade. Nothing goes round: the sums have 32 bits.

## Small and big-endian machines

- Integers only: 32 bits in the loops that run for each sample; 64-bit products when a pitch, a rate or an instrument changes.
- `native_sound_reset` takes the rate: 22050 or 32000 Hz cost in proportion. The high frequencies a synthesizer folds back,
  and its loudest feedback, change with the rate, so the timbre does a little too.
- A console with a sampler of its own can put it in the place of `sound_sampler.c`: a voice is a sample, a pitch, a volume and a
  pan. Nothing of that is done.

## What it does that looks odd, and is the original's

- 24 songs play notes past the synthesizer's table of pitches: they have those of the sampler's, which follow it in the original
  (`pitch_of`, in `src/sound/music.c`).
- A pan of 4 to 6 on a synthesizer track (songs `80`, `84`, `91`) also changes how the instrument's operators are joined, until
  the next instrument.
- Request `00` leaves the effects of the highest priorities playing.
- The first request is taken 2.1 s after a reset: the original was trying its memories.

## What is not the original's

- The synthesizer's voices of a pass start together, on a block, and the original's where the pass is: a note there is 1.3 to 2.7 ms
  before the sample the same pass starts after it, and here some half a millisecond more; up to 4 ms more in a pass that also gives a
  voice its instrument.
- What a voice of the sampler had goes on until the sample that takes its place starts; the original turns the voice off some 0.05 to
  0.3 ms before.
- The sound is not the chips' bit for bit, and is not meant to be: no hash of it compares with the reference's.
- `FE` asked after a sample has played: the original's next sample would start the earlier ones again. Nothing asks for it then.

## What is left of the board in the C

`tools/noise_report.py` counts none of its kinds of the sound's memory model (`sound_bus`, `sound_structures`,
`sound_variables`, `sound_ram_addresses`, `sound_table_addresses`, `sound_page_links`, `sound_pointer_conversions`, `sound_places`,
`sound_layouts`, `rom_reads`): all the functions the game builds are out of it. What is left is what the values mean:

- the bits of the sampler's voices (`pcm_keys`, `pcm_modes`, the channels' masks), the pans of two voices in a byte
  (`pcm_pans_1`, `pcm_pans_2`) and each instrument's bytes are as the chips had them. The program works with them so, and the layer
  is given each voice's by itself;
- a channel's number says its chip: 0 to 7 the synthesizer's, 8 to 11 the sampler's;
- `src/sound/self_test.c`, which the game does not build, is the original's self test over the board's bus, to be read;
- `held_command`, `command_held`, `command_f8_count`: the original's, which nothing sets or nothing reads.

## The reference's

`simpsons_sound_chips` (`ym2151.c`, `k053260.c`, `sound.c`) and `simpsons_sound` (`sound_board.c`, `sound_cpu.c`,
`build/sound_timed/`) are targets of a build with `SIMPSONS_REFERENCE_TOOLS` only: `kref` links them, and
`tools/check_sound_board.py` compares them with MAME's. The C they build is written with

```bash
python tools/decompile_sound.py --timed --out build/sound_timed
```

and has two of its functions replaced by the board's (`runtime/sound_board_replaced.txt`). `check_scenarios.py --sound` goes
only with `--reference-only`: the game's sound has nothing to compare there.

## What was compared

`tools/check_native_sound.py` runs the game's C (`src/sound`, the layer and the schedule) in Python beside the original
program's, whose writes go to registers. After every pass it compares:

- each call of the layer, turned back into the registers it stands for, with each write of the original's, in order;
- the program's memory (F000 to F77F), byte by byte: the check has each value of `struct driver` put where the original keeps it (by
  `sound_symbols.txt`; which of the fields that share bytes there, by the function that wrote last), a pointer to a function turned back
  into its address, and one into the data into the address of what it points at. Only the check knows those places;
- what each voice was told to play: a synthesizer's pitch, instrument, vibrato and key; a sampler's sample, pitch, volume,
  place and whether it still sounds.

| Part | What it looks at |
|---|---|
| songs | the 48, each until all its tracks have come back to a step they had played, or ended |
| effects | 188 requests by themselves: 00 to 38, 40 to 7E, 3F with its 60 arguments, 7F with its 8 |
| pairs | 13 scenes of requests over requests, and 16 runs of 60 at random |
| unasked | the 15 notes of each of the 13 drum kits, played by a song or not, and the game's tables of them beside the original's; the 4 effects nothing asks for; the 3 functions nothing calls |
| requests | the 213 requests the C of the game asks for (366 places) have a sound; the 21 of them that are none of the above (14 with an argument, 6 songs that wait their turn, the fade) are played too |
| time | how long the passes of the 48 songs last, beside the original's with its clocks (12 s of each); how far apart the samples are that one pass starts (`40:02`, `65:01`) |
| big-endian | the songs' first 5,000 passes, the effects, the scenes and the unasked again, with the game as a big-endian computer runs it |
| assets | the songs' bytes from their MIDI files, and songs written wrong refused; one second of sound on both byte orders, sample by sample |
| ports, rate | the answers the 053248's program waits for; the original's three self tests, as `self_test.c` keeps them, beside the reference's by each access to the board, with the memories good and with a byte wrong; the clock at 22050, 44100 and 48000 Hz |
| synth | a note on each of the 117 instruments, beside a model of the YM2151 |

Results of 31-12-2026, against the program as it was verified before the layer: the 347 parts pass, 2,164,296 passes without a
difference (and 657,938 more on big-endian); 725 of the 726 functions the game builds ran (the other, `self_test_failed`, is a loop without an end).

- **Tempo**: the 48 songs within 1% of the original's, never more than 114 ms away in 12 s. It is the one thing here that
  is near and not the same: the time a pass takes is a sum of fitted costs, not the Z80's.
- **Instruments**: of the 117, 103 are loud enough to compare; 99 of them within 1.5 dB and 99 with a wave 0.9 alike. Those
  off: `01F50` 4.7 dB, `02780` 2.6, `05F5D` 2.4, `0603E` 2.0; and by the wave `020CB` 0.34, `04A71` 0.74, `01FDE` 0.86, `049FF`
  0.89.
- **Faults**: 32 were planted one at a time in copies of the program, its tables, the layer, the schedule and the MIDI reader (a
  sample's start, a drum of a kit, a pan, a sum past 127, a track's jump, the self test, the byte order...). The check failed on 31, and
  passed on the copies with none. The other gives an effect another's instrument, which has the same bytes: nothing tells them apart.

## What only compiling and listening can tell

- That it compiles and links, and how fast it is: no compiler has seen it.
- That it sounds right. The check says that each voice is told the same as the arcade's, not that an ear takes one for the other:
  begin with the instruments above, and with the samples' steps, which are not smoothed.
- That the tempo's difference is not heard, over a scene that waits for its music.
- The sound of a whole play (`check_scenarios.py`'s 25), with the requests the 053248's program sends when it sends them.
- That the sound's queue does not run dry in a window at 48000 Hz.
