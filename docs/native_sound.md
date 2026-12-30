# The game's sound engine: design

The game's music and effects are made by an engine of its own (`runtime/include/game/native_sound.h`), fed by the
extracted assets: no sound chip, no register, no Z80 and none of its times. What this page calls *the original* is the
arcade's sound program (`src/sound/`, the Z80's C) driving a YM2151 and a K053260; both are still here, but only the
reference tools build them ("Where the emulation went", below).

**State (29-12-2026): written and checked without a compiler. Nobody has compiled it or heard it yet.** What was
compared, and what only a build and a pair of ears can tell, is in the last two sections.

## What the original does

- 12 channels, 8 of the YM2151 and 4 of the K053260. A pass over them takes 7168 clocks of 3.579545 MHz (2.002 ms) with
  nothing to do; the program sets a longer one with each song, which is the song's tempo.
- On each channel, a song's track or an effect. An effect takes the channel of the lowest priority, if its own is not
  lower; the track goes on in silence under it, and its next note takes the channel back once the effect is over.
- An effect or a drum is a routine that writes its instrument, pitch, volume and key a pass at a time.
- The game asks with two bytes, a sound and an argument, one request a frame; 213 requests written in
  the program, and 20 places that work theirs out.

## What the game sees

| Call | |
|---|---|
| `native_sound_load()` | instruments, songs and tables from the assets; says what is missing or unknown |
| `native_sound_reset(rate)` | silent, at an output rate |
| `native_sound_request(sound, argument)` | asks for a sound; 16 can wait, one is taken a tick |
| `native_sound_playing(sound, argument)`, `native_sound_song()` | whether it plays; which song does |
| `native_sound_fade_out()`, `native_sound_stop_samples()` | the music fades out; the sampled effects stop at once |
| `native_sound_render(output, count)` | the next stereo samples, 16 bits |

Sounds: `00` stops everything (but the effects of priority C0 or more), `01`-`38` the synthesizer's effects, `3F` one of
60 sampled effects by its argument, `40`-`7E` sampled effects, `7F` one that goes on at a place from right to left, `80`-`AF`
the 48 songs, `C0`-`EF` the same songs once the one that plays has faded. For any sound but `3F` and `7F` the argument
is how many of the numbers after it start as well.

`runtime/src/game_sound.c` joins it to the decompiled program: a request goes to the engine, and the two orders the game
gives, to fade a song out (`FD`) and to start again (`FF`), are carried out, a request being taken when the original's
would be (2.1 s after a reset at the soonest). The other orders from `F0` up are questions of the arcade's power-on test and
test mode, which the game does not have; the translation scaffold, which runs the original program, gets the answers of a
board with good chips, when they came (`runtime/src/scaffold_sound.c`).

## The parts

| File | |
|---|---|
| `sound_bank.c` | the assets into the engine's structures; the only one that knows how they are written |
| `sound_sequencer.c` | a song's 12 tracks |
| `sound_scripts.c` | the effects and the drums |
| `sound_synth.c` | the synthesizer's voices |
| `sound_mixer.c` | the samples' voices, and the mix |
| `native_sound.c` | the requests, who has each voice, the tick |
| `sound_engine.h` | what they share |

### Time

The engine moves when samples are taken from it. Its clock is the output's: a tick is a number of samples in 16.16
fixed point, 2.00247 ms with no song. Each song has its own, which `music.c` reads from the tempo events of its MIDI
file (46 songs, 2.0036 to 2.1277 ms; one constant tick stays within 312 ms of a file's own time at its worst place; `9F`
and `AE` are silent and have none). Ticks fall on the mix's blocks of 16 samples (a third of a millisecond at 48000 Hz):
what is late or early is not lost, the next tick makes up for it.

### Sequencer

`sound_bank.c` turns a song's MIDI file (its sequencer-specific events, the ones that keep what MIDI cannot say) into
steps of four bytes: notes, rests, octave, instrument, volume, gate, detune, pan, pitch bend, vibrato, priority, drums'
kit, tempo, two loops one in the other, parts, jumps and jumps on a given turn. One song is in memory at a time, some
5000 steps at most. A track's time goes down by its tempo every 8 ticks, each track on its own of the 8.

### Effects and drums

Each is an instrument, a pitch, a pan, a volume, a wait, and a script of 17 operations (`sound_scripts.c`: slides, holds,
loops, key on and off, instrument, volume, pan...). Most sampled effects have none: the sample, once.

### Synthesizer

The instruments are frequency modulation, four sines with an envelope each that bend each other's phase in one of eight
ways (`assets/sound_data/patches.txt`). The other way was to play recordings of them. Synthesis was kept because the
songs bend, detune and let the instruments ring over eight octaves, 108 instruments would take several megabytes
recorded, and the assets have the instruments, not recordings.

It is an instrument of the engine's, not a chip: `synth_instrument` has multiples, detunes, levels in 3/32 dB and rates,
and a voice has a pitch in 64ths of a semitone, a volume and a key. There is nothing to write a register to. It runs at
the output's rate with 32-bit phases; envelopes and vibrato move once a block, the gain in a straight line in between.
What the assets do not use is left out, and `sound_bank.c` refuses an instrument that asks for it: noise, tremolo, and
the vibrato's saw and random waves.

### Samples and mix

A sampled voice plays its WAV's levels once, each held until the next (as the arcade played them: nothing smooths them),
at 3579545 / (4096 - pitch) levels a second, with a volume, seven places from left to right, and a decay once its key is
off. The output is half the synthesizer, the same on both sides, plus half the samples in stereo, cut at 16 bits: the
arcade's own proportions, and its wiring, which leaves the synthesizer's right output unconnected.

## Small and big-endian machines

- Integers only: 32 bits in the loops that run for each sample; 64-bit products when a pitch, a rate or a song changes.
- No byte order anywhere: the assets are text, WAV and MIDI, read a byte at a time.
- `native_sound_reset` takes the rate: 22050 or 32000 Hz cost in proportion. The high frequencies a synthesizer folds
  back, and its loudest feedback, change with the rate, so the timbre does a little too.
- The samples are kept in memory as they come (1.2 MB). A console with little of it can keep them in its sound memory
  and replace `sound_mixer.c`, whose voices are a sample, a pitch, a volume and a pan: what a Saturn's sound hardware
  takes. Nothing of that is done yet. `game_data.c` still sets aside the K053260's 1.25 MB for the reference tools; the
  game no longer fills it.

## What it does that looks odd, and is the original's

- Some songs play notes past the synthesizer's table of pitches (`80`, `87`, `89`, `8A`, `8B`, `91`): the original reads
  on into the samples' pitches, and so does the engine.
- A pan of 4 to 6 on a synthesizer track (songs `80`, `84`, `91`) also changes how the instrument's operators are joined,
  until the next instrument.
- `00` leaves the effects of the highest priorities playing.

## What is not the original's

- A tick is a fixed time. The original's pass also stretches when there is much to do in it.
- The voices of a tick start together, on a block; the original's a few tens of microseconds apart.
- The drums of the synthesizer's second kit, which no song uses, are left out.
- The samples are not the chips' bit for bit, and are not meant to be: no hash of them compares with the reference's.

## Where the emulation went

`simpsons_sound_chips` (`ym2151.c`, `k053260.c`, `sound.c`) and `simpsons_sound` (`sound_board.c`, `sound_cpu.c`,
`src/sound/`) are targets of a build with `SIMPSONS_REFERENCE_TOOLS` only: `kref` links them, and
`tools/check_sound_board.py` compares them with MAME's. The game links `simpsons_native_sound`.
`check_scenarios.py --sound` goes only with `--reference-only`: the game's sound has nothing to compare there.

## What was compared

`tools/check_native_sound.py` needs no compiler: `tools/c_model.py` runs the C of both sides in Python, the original
writing its registers into two arrays and the engine reading the extracted assets, and compares, tick by tick and voice
by voice, the key, the instrument, the pitch, the volume, the pan and the vibrato.

| Part | What | Result |
|---|---|---|
| songs | the 48, each until its 12 tracks have come back to where they had been, or ended | the same |
| effects | the 187 (`01`-`38`, `3F` with `00`-`3B`, `40`-`7E`, `7F` at its 8 places), each until it ends, or 8000 ticks | the same |
| pairs | 12 scenes of requests over others (priorities, the same one again, the next song, stops, fades) and 16 runs of 60 requests at random | the same |
| assets | the bank on a big-endian computer, one second of a song and three effects, sample for sample; the 46 tempos by the game's own C | the same |
| requests | the 213 sounds the program asks for, by name or number in 366 places, and its sound test lists | each has its song or effect; the 20 places that work theirs out are counted, not run |
| ports | the original's power-on test's nine questions through `scaffold_sound.c` (the game does not ask them); a song asked for; the samples of 60 frames | good chips' answers; `F0` and `F1` also asked of the original |
| rate | ticks a second and samples at 22050, 44100 and 48000 Hz | right |
| synth | a note of each of the 108 instruments beside the YM2151 model of `ym2151.c` | below |

A part that is played over more than 16 times counts as come back after 16. The original's ticks are counted, not timed:
that both keep the same time is what the tempos are for.

Of the 108 instruments 100 are loud enough to compare: 97 are within 1.5 dB and 96 have a wave at least 0.9 alike. The
others: `01F50` (4.7 dB), `05F5D` (2.4 dB), `0603E` (2.0 dB); `020CB` (0.34 alike), `04A71` (0.74), `01FDE` (0.86),
`049FF` (0.89). The part passes when no more than one in ten is off: it is a measure, not a proof.

## What only compiling and listening can tell

- That it compiles, with no warning, and links; its speed.
- That it sounds right. The comparison covers what each voice is told to do, and single notes against the YM2151 model;
  nobody has heard a song, an effect or the balance between music and effects.
- The seven instruments above that are off, by ear.
- That the 25 scenarios still give the reference's state hashes: the answers on the ports come from `game_sound.c` now,
  and one read a little earlier or later moves a count of the boot's.
- The sound's queue in the window (`ports/sdl2`), at the new rate of 48000 Hz.
