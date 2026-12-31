"""
Name:        check_native_sound.py
Description: plays every song and every effect on the game's sound program over its sound layer and on the program as it was,
             over the chips' registers, both in Python, and compares the two pass by pass
Version:     0.3.0
Created:     29-12-2026
Modified:    31-12-2026
Author:      Sebastian Toyos

Usage: python tools/check_native_sound.py [--jobs N] [--rom PATH] [--assets DIR] [--timed DIR] [--only PART ...] [--quick]
  --jobs N      processes at a time (6 by default)
  --rom         the ROM set (rom by default): the original program's data and samples
  --assets      the extracted assets (assets by default): the game's
  --timed       the C of the program with the chips' registers and the Z80's time in it (build/sound_timed by default:
                tools/decompile_sound.py --timed --out build/sound_timed)
  --game        the C of the game's program (src/sound by default)
  --runtime     the runtime's sources (runtime/src by default)
  --only        parts to run: songs, effects, pairs, time, assets, requests, ports, rate, synth (all of them by default), or a
                song or an effect by its number (81, 3F:05)
  --big-endian  the songs, effects and pairs with the game's on a big-endian computer
  --quick       10 seconds of each song in place of all of it

It needs no compiler: tools/c_model.py runs the C itself. On one side the program with the registers, over a board that is
only arrays here; on the other the game's (src/sound), over the runtime's sound_program.c, sound_schedule.c, sound_synth.c,
sound_sampler.c and native_sound.c.

  songs     every song from its first note until each of its tracks has come back to where it was (or ended)
  effects   every effect, alone, until it ends or for 8000 passes; and what stops them all
  pairs     requests over requests: effects over a song, over each other by their priority, the same one again, a song
            after another has faded, stops, 60 at random
  time      the songs' passes: when each begins, beside the original's by its cycles; and the samples that one pass starts, how
            far apart
  assets    the game reads all it needs from the assets; the sound is the same on a big-endian computer; the songs' MIDI
            files give the ROM's bytes by the C that does it in the game (runtime/src/music.c), which refuses songs written wrong
  requests  every sound the game's program and its sound test can ask for is one the sound program has; those that are not one
            song or one effect by itself are played too
  ports     the game's side of it (runtime/src/game_sound.c, scaffold_sound.c): the power-on test's questions and answers, a
            song asked for, the samples a frame
  synth     notes of the synthesizer beside the reference's YM2151 (runtime/src/ym2151.c): the pitch, the loudness
  rate      the samples' length, the passes a second and the samples that one pass starts, at three rates

Compared each pass of songs, effects and pairs:
  - what the program does to the sound: each call of the sound layer (sound/layer.h) is written out here as the registers the
    original writes for it (LAYER), and the two lists have to be the same, in their order, with the answers in it too (not
    with the songs' bank, which only the original has);
  - the program's memory, its 2 KB: each value of the game's at the place the original has it, and what the game has as a
    pointer, to a function or into its data, as the address the original has it by (Places);
  - the layer's voices against the registers: a synthesizer voice's operators, pitch, connection, vibrato, key; a sampler
    voice's sample, pitch, volume, pan and whether it plays;
  - that it asks for nothing the synthesizer leaves out (noise, a tremolo, a shared wave of noise).
At the end, how many of the program's functions the parts have run. What this does not compare: the sound itself, but for
'synth'.
"""
import argparse
import bisect
import math
import operator
import random
import re
import runpy
import struct
import sys
import tempfile
import time
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "core"))
import asset_formats  # noqa: E402
import c_model  # noqa: E402
import disassemble  # noqa: E402
import game_profile  # noqa: E402
import simpsons_rom  # noqa: E402
import sound_assets  # noqa: E402
import sound_data_assets  # noqa: E402
from decompiler import cpu  # noqa: E402

SONGS = range(0x80, 0xB0)
VOICED, PLACED, FADE = 0x3F, 0x7F, 0xFD
EFFECT_PASSES = 8000
SONG_PASSES = 180000        # six minutes: the longest, A5 and A6, come back after five and a half
PASS_CLOCKS = 7168          # a pass with time to spare, in clocks of 3.579545 MHz
SAMPLES_APART = 1236        # and two samples that a pass starts one after the other ('samples_apart' compares it)
CLOCK = 3579545
FM, VOICES = 8, 12
CHANNELS, RECORD = 0xF003, 0x50     # the program's records, one a voice
SONG_BANK = 0xFE00                  # the bank of the songs, a register only the original has
RAM_COMPARED = 0x780        # (the Z80's stack is past it: the C keeps what the original pushes in its variables)

RUNTIME = ("sound_program", "sound_schedule", "sound_synth", "sound_sampler", "native_sound")
SELF_TEST = "self_test.c"   # the functions the game has its own of: it does not build them

# ---- the program as it was: the C with the registers over a board of arrays ----

BOARD_HEADER = """
#include <stdint.h>
typedef struct { uint8_t ram[0x800]; } simpsons_sound_board;
simpsons_sound_board simpsons_sound;
#define SIMPSONS_SOUND_RAM_SIZE 0x800
const uint8_t *simpsons_sound_data_at(uint32_t address);
const void *simpsons_sound_record(uint32_t address);
uint16_t sound_reset(void);
uint16_t check_rom(void);
"""
TIMER = ((0x14, 0x20), (0x12, 0xF9), (0x14, 0x0A))      # what starts the YM2151's timer again: once a pass
NO_CLOCK = {"z80_block", "z80_cycles", "interrupts_off", "interrupts_on_after_block", "z80_halt"}


def sample_passes(count, pitch):
    """A sample's passes, a whole number: the same one for the two sides"""
    return max(1, round(count * (0x1000 - (pitch & 0xFFF)) / PASS_CLOCKS))


class Original:
    """The sound program, one pass at a time, what it writes and what its registers say each voice does"""

    CLOCK, IGNORED = None, NO_CLOCK

    def __init__(self, sound):
        self.sound = sound
        self.bank, self.tick = 0, 0
        self.ports = [0, 0, 0, 0]
        self.asked = False
        self.selected, self.fm, self.depth = 0, bytearray(256), 0
        self.pcm = bytearray(0x30)
        self.samples, self.sample_place = STATE["samples"], 0
        self.keyed = [False] * VOICES           # the YM2151's keys; the K053260's bits
        self.ends = [0] * VOICES                # the pass each sample ends at
        self.starts = [None] * VOICES           # the pass it started at
        self.writes = []
        self.changed = set(range(VOICES))       # the voices written since they were last compared
        source = STATE["timed"]
        program = c_model.Program(
            include=[ROOT / "runtime/include", source], unaligned=True, ignore=self.IGNORED,
            files={"simpsons/sound_board.h": BOARD_HEADER, "sound/support.h": '#include "sound/board_support.h"\n'},
            host=dict(z80_read8=self.read, z80_read16=lambda at: self.read(at) | self.read(at + 1) << 8,
                      z80_write8=self.write, z80_write16=self.write_word, move_block=self.move,
                      interrupts_on=self.window, sound_invalid_jump=self.invalid,
                      simpsons_sound_data_at=lambda at: self.rom + self.place(at),
                      simpsons_sound_record=lambda at: self.rom + self.place(at), sound_reset=self.reset,
                      check_rom=lambda: 0))
        for path in sorted(source.glob("*.c")):
            program.add(path)
        if self.CLOCK:
            with tempfile.TemporaryDirectory() as folder:
                clock = Path(folder) / "clock.c"
                clock.write_text(self.CLOCK, encoding="ascii")
                program.add(clock)
        self.module = module = program.link()
        self.ram = module.address("simpsons_sound")
        self.rom = module.new(sound)
        # (the program's tables point into its own data)
        place = module.address("sound_tables")
        for entry in range(place, place + 12 * program.globals["sound_tables"].count, 12):
            address, pointer = struct.unpack_from("<II", module.M, entry + 4)
            struct.pack_into("<I", module.M, pointer, self.rom + address)
        # (what its self test, which is not run here, adds up)
        struct.pack_into("<H", module.M, module.address("program_rom_sum"), sum(sound) & 0xFFFF)
        self.started()
        module.call("sound_main")

    def started(self):
        pass

    def place(self, address):
        return address if address < 0x8000 else 0x10000 + max(self.bank - 2, 0) * 0x4000 + address - 0x8000

    def read(self, address):
        if address < 0xC000:
            return self.sound[self.place(address)]
        if 0xF000 <= address < 0xF800:
            return self.module.M[self.ram + address - 0xF000]
        if address == 0xF801:
            return 2                            # the timer's flag: always time for the next pass
        if address in (0xFC00, 0xFC01):
            return self.ports[address & 1]
        if address == 0xFC2E:                   # (the samples' ROMs by the chip: where voice 0 starts, and on)
            self.sample_place += 1
            return self.samples[(self.pcm[0x0E] << 16 | self.pcm[0x0D] << 8 | self.pcm[0x0C]) + self.sample_place - 1]
        if address == 0xFC29:
            return sum(1 << voice for voice in range(4) if self.playing(FM + voice))
        return 0

    def playing(self, voice):
        return self.keyed[voice] and self.tick < self.ends[voice]

    def write(self, address, value):
        if 0xF000 <= address < 0xF800:
            self.module.M[self.ram + address - 0xF000] = value
            return
        if address == 0xF800:
            self.selected = value
            return
        if address == 0xF801:
            self.writes.append((self.selected, value))
            self.fm[self.selected] = value
            self.changed.add(self.selected & 7)
            if self.selected == 0x19 and value & 0x80:
                self.depth = value & 0x7F       # (the pitch's; without the bit it is the tremolo's)
            if self.selected == 8:
                self.keyed[value & 7] = bool(value & 0x78)
            return
        if address == 0xFA00:
            return                              # the NMI's arming: the wait of sample_start
        self.writes.append((address, value))
        if address == 0xFE00:
            self.bank = value
        elif 0xFC00 <= address < 0xFC30:
            self.pcm[address - 0xFC00] = value
            if address == 0xFC0E:
                self.sample_place = 0
            if address == 0xFC28:
                self.keys(value)

    def keys(self, value):
        for voice in range(4):
            on = bool(value >> voice & 1)
            if on and not self.keyed[FM + voice]:
                pitch, length = struct.unpack_from("<HH", self.pcm, 8 + 8 * voice)
                count = length * (2 if self.pcm[0x2A] >> (4 + voice) & 1 else 1)
                self.starts[FM + voice] = self.tick
                self.ends[FM + voice] = self.tick + sample_passes(count, pitch) if count else self.tick
            self.keyed[FM + voice] = on

    def write_word(self, address, value):
        self.write(address, value & 0xFF)
        self.write(address + 1, value >> 8)

    def move(self, source, target, count, up):
        for _ in range(count or 0x10000):
            self.write(target, self.read(source))
            source, target = source + 1, target + 1

    def invalid(self, address):
        raise SystemExit(f"the original jumps to {address:04X}")

    def reset(self):
        raise SystemExit("the original starts again")

    def request(self, sound, argument):
        self.ports[0], self.ports[1] = sound, argument
        self.asked = True

    def window(self):
        """Where the program lets the 053248's interrupt in"""
        if self.asked:
            self.asked = False
            self.module.call("sound_command")

    def step(self):
        self.tick += 1
        self.writes.clear()
        self.module.call("sound_main_loop")

    def played(self):
        """What the pass wrote, but for the timer it starts again"""
        written = self.writes
        if tuple(written[:3]) != TIMER:
            raise SystemExit(f"the original's pass begins with {written[:3]}")
        return written[3:]

    def memory(self):
        return bytes(self.module.M[self.ram:self.ram + RAM_COMPARED])

    @staticmethod
    def own(argument):
        if isinstance(argument, Routine):
            return argument.address
        return CHANNELS + RECORD * argument.voice if isinstance(argument, Channel) else argument

    def state(self, voice):
        if voice >= FM:
            at = 8 + 8 * (voice - FM)
            pitch, _, start, bank, volume = struct.unpack_from("<HHHBB", self.pcm, at)
            pan = self.pcm[0x2C + (voice - FM) // 2] >> 3 * ((voice - FM) & 1) & 7
            return start | bank << 16, pitch & 0xFFF, volume & 0x7F, pan
        fm, connection, operators = self.fm, self.fm[0x20 + voice], []
        for operator in (0x00, 0x10, 0x08, 0x18):
            at = operator + voice
            tune, level, attack, decay, fade, release = (fm[base + at] for base in range(0x40, 0x100, 0x20))
            sustain = release >> 4
            operators.append((tune & 0x0F, (tune >> 4 & 3) * (-1 if tune & 0x40 else 1), 8 * (level & 0x7F), 3 - (attack >> 6),
                              2 * (attack & 0x1F), 2 * (decay & 0x1F), (0, 384, 500, 608)[fade >> 6], 2 * (fade & 0x1F),
                              32 * (31 if sustain == 15 else sustain), 4 * (release & 15) + 2))
        code = fm[0x28 + voice]
        note = code & 15
        return ((code >> 4 & 7) * 768 + (note - (note >> 2)) * 64 + (fm[0x30 + voice] >> 2), connection & 7,
                connection >> 3 & 7, bool(connection & 0x40), fm[0x38 + voice] >> 4 & 7, self.keyed[voice], *operators)


CLOCK_C = """
#include "sound.h"
uint32_t clock_now, clock_access, nmi_from;
void z80_block(int cycles) { clock_access = clock_now; clock_now += (uint32_t)cycles; }
void z80_cycles(int cycles) { clock_now += (uint32_t)cycles; }
void interrupts_off(void) {}
void interrupts_on_after_block(void) {}
void z80_halt(void)
{
	uint32_t nmi = 16u;

	if (nmi_from > 16u)
		nmi = 16u + (nmi_from - 16u + 63u) / 64u * 64u;
	if (nmi > clock_now)
		clock_now += (nmi - clock_now + 3u) / 4u * 4u;
	clock_now += 11u;
	nmi_return();
}
"""


class Timed(Original):
    """The original with its cycles: the YM2151's busy flag and timer B, the K053260's NMI, as runtime/src/sound_cpu.c has
    them"""

    CLOCK, IGNORED = CLOCK_C, ()

    def __init__(self, sound):
        self.busy, self.timer, self.flag = 0, None, False
        super().__init__(sound)

    def started(self):
        module = self.module
        self.now, self.access, self.nmi = (module.address(name) for name in ("clock_now", "clock_access", "nmi_from"))

    def at(self, place):
        return struct.unpack_from("<I", self.module.M, place)[0]

    def read(self, address):
        if address != 0xF801:
            return super().read(address)
        time_ = self.at(self.access)
        if self.timer is not None and time_ >= self.timer:
            self.flag, self.timer = True, None
        return (0x80 if time_ < self.busy else 0) | (2 if self.flag else 0)

    def write(self, address, value):
        if address == 0xF801:
            time_ = self.at(self.access)
            self.busy = time_ + 64
            if self.selected == 0x14:
                if value & 0x20:
                    self.flag = False
                if not value & 2:
                    self.timer = None
                elif self.timer is None:
                    # (112 samples of 64 clocks, counted by steps of 16 of the chip's own)
                    self.timer = time_ + 64 * (112 - (-(-time_ // 64) & 15))
        elif address == 0xFA00:
            struct.pack_into("<I", self.module.M, self.nmi, self.at(self.access) + 4)
        super().write(address, value)

    def step(self):
        """A pass: when it began"""
        self.tick += 1
        passes = self.ram + 0x3D0
        before = self.module.M[passes]
        while True:
            began = self.at(self.now)
            self.writes.clear()
            self.module.call("sound_main_loop")
            if self.module.M[passes] != before:
                return began


# ---- the layer's calls as the registers the original writes for each ----

class Layer:
    """What a call of sound/layer.h is on the board"""

    def __init__(self):
        self.keys, self.packed = 0, 0           # the K053260's key bits and packed bits as the program keeps them
        self.pans = [0, 0]

    @staticmethod
    def synth_instrument(voice, patch):
        written = [(0x20 + voice, patch[0])]
        for operator, offset in enumerate((0x40, 0x50, 0x48, 0x58)):
            tune, _, *rest = patch[1 + 6 * operator:7 + 6 * operator]
            written.append((offset + voice, tune))
            written += [(offset + step + voice, value) for step, value in zip((0x40, 0x60, 0x80, 0xA0), rest)]
        return written

    @staticmethod
    def synth_level(voice, operator, attenuation):
        return [(0x60 + 8 * operator + voice, attenuation)]

    @staticmethod
    def synth_pitch(voice, key_code, fraction):
        return [(0x30 + voice, fraction), (0x28 + voice, key_code)]

    @staticmethod
    def synth_key_on(voice):
        return [(0x08, 0x78 | voice)]

    @staticmethod
    def synth_key_off(voice):
        return [(0x08, voice)]

    @staticmethod
    def synth_fast_release(voice):
        return [(base + voice, 0xFF) for base in (0xE0, 0xF0, 0xE8, 0xF8)]

    @staticmethod
    def synth_release_rates(voice, *rates):
        return [(base + voice, rate) for base, rate in zip((0xE0, 0xF0, 0xE8, 0xF8), rates)]

    @staticmethod
    def synth_connection(voice, connection):
        return [(0x20 + voice, connection)]

    @staticmethod
    def synth_lfo_frequency(frequency):
        return [(0x18, frequency)]

    @staticmethod
    def synth_lfo_waveform(waveform):
        return [(0x1B, waveform)]

    @staticmethod
    def synth_vibrato_depth(depth):
        return [(0x19, depth | 0x80)]

    @staticmethod
    def synth_tremolo_depth(depth):
        return [(0x19, depth & 0x7F)]

    @staticmethod
    def synth_lfo_sensitivity(voice, sensitivity):
        return [(0x38 + voice, sensitivity)]

    @staticmethod
    def synth_noise_on(frequency):
        return [(0x0F, frequency)]

    @staticmethod
    def synth_noise_off():
        return [(0x0F, 0)]

    def sampler_reset(self):
        self.keys = self.packed = 0
        self.pans = [0, 0]
        registers = [0xFC2F, *(0xFC08 + 8 * voice + half for voice in range(4) for half in (0, 1)),
                     *(0xFC0A + 8 * voice + byte for voice in range(4) for byte in range(6)), 0xFC28, 0xFC2F]
        return list(zip(registers, (0, *(0xFF, 0x0F) * 4, *[0] * 24, 0x0F, 6)))

    def sample_choose(self, voice, sample):
        pitch, length, start, bank, packed = sample
        record = struct.pack("<HHHBB", pitch, length, start, bank, packed)
        bit = 0x10 << voice - FM
        self.packed = self.packed & ~bit | (bit if record[7] & 1 else 0)
        return [*((0xFC08 + 8 * (voice - FM) + index, value) for index, value in enumerate(record[:7])), (0xFC2A, self.packed)]

    @staticmethod
    def sample_volume(voice, volume):
        return [(0xFC0F + 8 * (voice - FM), volume)]

    @staticmethod
    def sample_pitch(voice, pitch):
        return [(0xFC08 + 8 * (voice - FM), pitch & 0xFF), (0xFC09 + 8 * (voice - FM), pitch >> 8)]

    def sample_pan(self, voice, pan):
        pair, high = (voice - FM) // 2, voice & 1
        self.pans[pair] = (self.pans[pair] & 7 | pan << 3) & 0xFF if high else self.pans[pair] & 0x38 | pan
        return [(0xFC2C + pair, self.pans[pair])]

    def sample_stop(self, voice):
        self.keys &= ~(1 << voice - FM)
        return [(0xFC28, self.keys)]

    def sample_start(self, voice):
        off = self.sample_stop(voice)
        self.keys |= 1 << voice - FM
        return [*off, (0xFC28, self.keys)]

    @staticmethod
    def sound_answer(answer):
        return [(0xFC02, answer & 0xFF), (0xFC03, answer >> 8)]


LAYER = [name for name in vars(Layer) if name[0] != "_"]


# ---- the game's ----

TRACK_TAKES = {**dict.fromkeys((0xE0, 0xE1, 0xE2, 0xE3, 0xE4, 0xE6, 0xEE, 0xEF, 0xF2, 0xF4, 0xFE), 1), 0xE7: 9, 0xED: 4, 0xF3: 0,
               0xF5: 0}
HELD, GOES_ON, ENDS = 0xE5, {0xF0: 0, 0xF1: 1, 0xF6: 1}, (0xF0, 0xF7, 0xFF)
HEADER = 2 * VOICES


def read_song(sound, header, bank):
    """A song by itself, from the original's bytes: where what follows its header is, that with the addresses its tracks go on
    at as positions in it, and where each track starts there. (What runtime/src/music.c makes of the MIDI files is compared
    with this: songs_bytes)"""
    def place(address):
        return address if address < 0x8000 else 0x10000 + max(bank - 2, 0) * 0x4000 + address - 0x8000

    def word(at):
        return sound[at] | sound[at + 1] << 8
    header = place(header)
    first = header + HEADER
    starts = [place(word(header + 2 * track)) for track in range(VOICES)]
    waiting, seen, last, links = list(starts), set(), first, set()
    while waiting:
        at = waiting.pop()
        while at not in seen:
            seen.add(at)
            byte, at = sound[at], at + 1
            if byte in GOES_ON:
                at += GOES_ON[byte]
                links.add(at)
                waiting.append(place(word(at)))
                at += 2
            elif byte == HELD:
                at += 1
                while sound[at] & 0xF0 != 0xF0 and sound[at] & 15 != 15:
                    at += 1
                at += 1
            elif byte >= 0xE0 and byte not in ENDS:
                at += TRACK_TAKES[byte]
            last = max(last, at)
            if byte in ENDS:
                break
    data = bytearray(sound[at] for at in range(first, last))
    for at in links:
        struct.pack_into("<H", data, at - first, place(word(at)) - first)
    return first, bytes(data), [start - first for start in starts]


class Assets:
    """What the game asks the assets for, by the tools that build the ROM's data back from them"""

    def __init__(self, folder):
        self.sound = sound = sound_data_assets.build(folder / "sound_data")
        self.pieces = {}
        for line in (folder / "sound_data/layout.txt").read_text(encoding="ascii").splitlines():
            name, place, size, _ = line.split()
            self.pieces[name] = int(place, 16), int(size)
        (headers, _), (banks, _) = self.pieces["song_headers"], self.pieces["song_banks"]
        self.songs = [read_song(sound, sound[headers + 2 * each] | sound[headers + 2 * each + 1] << 8, sound[banks + each])
                      for each in range(len(SONGS))]
        # the samples by their numbers: (the original's record: its pitch, length, start, bank and whether it is packed; its WAV)
        self.samples, (first, size) = [], self.pieces["samples"]
        wavs = {place: folder / "sounds" / f"{name}.wav" for name, (place, _, _) in sound_assets.listed(folder / "sounds").items()}
        for at in range(first, first + size, sound_assets.RECORD):
            record = struct.unpack("<HHHBB", bytes(sound[at + byte] for byte in range(sound_assets.RECORD)))
            self.samples.append((record, wavs[(record[3] << 16 | record[2]) + 1]))


class Noted(c_model.File):
    """A file of the program: before each value it keeps somewhere, says where, and in which function"""

    def function_body(self, name, *others):
        self.inside = name
        super().function_body(name, *others)

    def set_place(self, target, value, statement):
        if target.place and not target.local and (target.type.kind == "ptr" or target.type.kind == "int" and target.type.size <= 2):
            self.emit(f"NOTE({target.place}, {self.inside!r})")
        return super().set_place(target, value, statement)


# what the original keeps another way: {its field: (the game's, its value by theirs)}. Two that are bytes of a table there are
# entries here; the rest are pointers, which are the original's addresses of what they point at
CONVERTED = {
    "patch": (("fm_patch", "pcm_patch"), lambda places, *given: places.address(max(given))),
    "handler": (("handler",), lambda places, function: places.routines[function]),
    "octave": (("octave",), lambda places, notes: notes * 2 & 0xFF),
    "transposition": (("transposition",), lambda places, notes: notes * 2 & 0xFFFF),
    "byte_pointer": (("byte_pointer",), lambda places, byte: 0x100 | byte),
}
KITS = {"fm_drum_kits": (0x496C, 2), "pcm_drum_kits": (0x4E6E, 11)}      # the drums' tables: where the original's are, how many
WIDTHS = {"u8": 1, "s8": 1, "u16": 2, "s16": 2}


class Cell:
    """A value the original has another way, as it has it: made again when what it is made of changes"""

    def __init__(self, places, structure, names, value, size):
        self.fields, self.value, self.size = [places.module.field(structure, name) for name in names], value, size
        self.place = places.module.new(bytes(size))


class Places:
    """The program's state as the original has it, each value at its place of the Z80's RAM (sound_symbols.txt).

    The original keeps several of a channel's fields in the same bytes, each family of effects its own: what those hold is
    what was written there last, which the game's program is asked for as it runs (Noted). A pointer of the game's is the
    address the original has what it points at by: that of the function, or the piece's in the assets and how far in it."""

    def __init__(self, module, assets):
        self.module, names = module, STATE["names"]
        self.pointed(assets)
        driver, self.size = module.address("driver"), max(names.variables) + 2 - 0xF000
        self.channels = [driver + module.field("driver", f"channels[{voice}]")[0] for voice in range(VOICES)]
        # (what a byte nothing here holds any more was left with)
        self.left = module.new(bytes(self.size))
        self.bytes, self.fresh = [self.left + at for at in range(self.size)], True
        # [(a structure's place, its size, its cells)], and what each was when its cells were made
        self.cells, self.were = [(driver, module.type("driver").size, [])], {}
        for place, (name, kind) in names.variables.items():
            if not CHANNELS <= place < CHANNELS + RECORD * VOICES:
                if name in CONVERTED:
                    cell = Cell(self, "driver", *CONVERTED[name], WIDTHS[kind])
                    self.cells[0][2].append(cell)
                    self.put(place - 0xF000, cell.place, cell.size)
                else:
                    offset, size = module.field("driver", name)[:2]
                    self.put(place - 0xF000, driver + offset, size)
        # the fields that share no byte with another, and those that do
        scoped = [(family, at, field, kind) for table in (names.scoped, names.scoped_overlays) for (_, family), fields
                  in table.items() for at, (field, kind) in fields.items()]
        scoped = [(family, at[0] if isinstance(at, tuple) else at, *rest) for family, at, *rest in scoped]
        self.families = {}
        for family, at, field, _ in scoped:
            self.families.setdefault(family, {})[field] = at
        self.general = {field: at for (struct, at), (field, _) in names.fields.items() if struct == "channel"}
        held, kinds, used = module.type("channel").fields, {}, {}
        for at, field, kind in (*((at, field, kind) for (struct, at), (field, kind) in names.fields.items() if struct == "channel"),
                                *((at, field, kind) for _, at, field, kind in scoped)):
            kinds[field] = kind
            for byte in range(at, at + WIDTHS[kind]):
                used.setdefault(byte, set()).add((at, field))
        made = {name: field for field, (own, _) in CONVERTED.items() for name in own}
        self.shared = {}                        # {a field's place: (its channel, the original's name for it, its place and size there)}
        for voice, channel in enumerate(self.channels):
            cells = {}
            for name in held:
                field, (offset, size) = made.get(name, name), module.field("channel", name)[:2]
                place = channel + offset
                if name in made or held[name][1].kind == "ptr":
                    if field not in cells:
                        cells[field] = Cell(self, "channel", *CONVERTED.get(field, ((name,), Places.address)), WIDTHS[kinds[field]])
                    place, size = cells[field].place, cells[field].size
                at = self.general.get(field)
                if at is not None and all(used[byte] == {(at, field)} for byte in range(at, at + size)):
                    self.put(CHANNELS - 0xF000 + RECORD * voice + at, place, size)
                else:
                    self.shared[channel + offset] = voice, field, place, size
            self.cells.append((channel, module.type("channel").size, list(cells.values())))
        # (where a sampler's voice has its registers, which the game's program does not need)
        for voice in range(VOICES - FM):
            place = module.new(struct.pack("<H", 0xFC08 + 8 * voice))
            for byte in range(2):
                self.bytes[CHANNELS - 0xF000 + RECORD * (FM + voice) + self.families["pcm"]["registers"] + byte] = place + byte
        self.where, self.held = {}, {}
        self.known = shared_fields(self.families, self.general)
        module.space["NOTE"] = self.note

    def pointed(self, assets):
        """What the program's pointers may point at: {a function's place: its address}, and the data's pieces, [(where one starts,
        where it ends, the original's address of it, how many bytes here are one there)]"""
        module = self.module
        self.routines = {0: 0, **{place: STATE["addresses"][name] for name, place in module.function_places.items()
                                  if name in STATE["addresses"]}}
        table, count = module.address("sound_tables"), module.get(module.address("sound_table_count"), (0, 4, False))
        name, data = (module.field("sound_table", each) for each in ("name", "data"))
        found = []
        for entry in range(table, table + count * module.type("sound_table").size, module.type("sound_table").size):
            start = module.get(module.get(entry, data), (0, 4, False))
            place, size = assets.pieces[module.text(module.get(entry, name))]
            found.append((start, start + size, place, 1))
        song, field = module.get(module.address("songs_data"), (0, 4, False)), module.field("song", "data")
        for number, (first, contents, _) in enumerate(assets.songs):
            start = module.get(song + number * module.type("song").size, field)
            found.append((start, start + len(contents), first if first < 0x8000 else 0x8000 | first & 0x3FFF, 1))
        for kits, (address, many) in KITS.items():
            start = module.address(kits)
            found.append((start, start + 64 * many, address, 2))
        self.pieces = sorted(found)
        self.starts = [start for start, *_ in self.pieces]

    def address(self, pointer):
        """The original's address of what a pointer into the data points at (or of what is just after a piece)"""
        if not pointer:
            return 0
        start, end, address, wide = self.pieces[bisect.bisect_right(self.starts, pointer) - 1]
        if not start <= pointer <= end:
            raise SystemExit(f"a pointer to no data of the program's: {pointer:X}")
        return address + (pointer - start) // wide

    def put(self, at, place, size):
        """The bytes from 'at' on of the original's RAM are those of a value here"""
        for byte in range(size):
            one = place + (byte if self.module.order == "little" else size - 1 - byte)
            if self.bytes[at + byte] != one:
                self.bytes[at + byte], self.fresh = one, True

    def note(self, place, function):
        found = self.shared.get(place)
        if found:
            voice, field, place, size = found
            at = self.where.get((function, field))
            if at is None:
                at = self.where[function, field] = self.place_of(function, field)
            at += CHANNELS - 0xF000 + RECORD * voice
            before = self.held.get(place, at)
            if before != at:
                self.made()
                self.leave(before, place, size)
            self.held[place] = at
            self.put(at, place, size)

    def leave(self, at, place, size):
        """The field is about to be kept elsewhere: its bytes stay as it left them, where nothing else took them"""
        for byte in range(at, at + size):
            if place <= self.bytes[byte] < place + size:
                self.module.M[self.left + byte] = self.module.M[self.bytes[byte]]
                self.bytes[byte], self.fresh = self.left + byte, True

    def made(self):
        """The cells of what has changed, as it is now"""
        module, memory, were = self.module, self.module.M, self.were
        for place, size, cells in self.cells:
            now = memory[place:place + size]
            if were.get(place) != now:
                were[place] = now
                for cell in cells:
                    value = cell.value(self, *[module.get(place, field) for field in cell.fields])
                    memory[cell.place:cell.place + cell.size] = value.to_bytes(cell.size, module.order)

    def place_of(self, function, field):
        """Where the original keeps a field, by the function that writes it: as its own C says, as its family does, or as every
        channel has it"""
        if (function, field) in STATE["rules"]["PLACES"]:
            return STATE["rules"]["PLACES"][function, field]
        if field in self.known.get(function, ()):
            return self.known[function][field]
        for family in sorted((each for each in self.families if f"{function}_".startswith(f"{each}_")), key=len, reverse=True):
            if field in self.families[family]:
                return self.families[family][field]
        if field not in self.general:
            raise SystemExit(f"{function} writes {field}, which the original has nowhere")
        return self.general[field]

    def read(self):
        self.made()
        if self.fresh:
            self.fresh, self.get = False, operator.itemgetter(*self.bytes)
        return bytes(self.get(self.module.M)).ljust(RAM_COMPARED, b"\0")


def shared_fields(families, general):
    """{function: {field: where the original keeps it}}, by the C of the program as it was"""
    found = {}
    for path in STATE["timed"].glob("*.c"):
        for function, body in re.findall(r"^[a-z]\w* (\w+)\([^;]*\)\n\{(.*?)\n\}", path.read_text(encoding="ascii"), re.M | re.S):
            own = found.setdefault(function, {})
            for family, field in re.findall(r"CHANNEL\(\w+\)->(?:(\w+)\.)?(\w+)", body):
                at = families[family].get(field) if family else general.get(field)
                if at is not None and own.setdefault(field, at) != at:
                    raise SystemExit(f"{function} has two fields {field}")
    return found


class Channel:
    """A channel to give a function of the two programs: its record's place in the one, a pointer in the other"""

    def __init__(self, voice):
        self.voice = voice


class Routine:
    """A function to give one of the two programs: its address in the one, where it is in the other"""

    def __init__(self, address):
        self.address, self.name = address, next(name for name, each in STATE["addresses"].items() if each == address)


class Game:
    """The game's sound program and its layer, one pass at a time: what it asks of the layer and what each voice does"""

    def __init__(self, assets, big_endian=False, more=(), alone=False):
        self.assets, self.tick = assets, 0
        self.levels, self.songs = {}, {}
        # (unaligned: the records are packed structures at any address, which a compiler reads a byte at a time)
        self.program = program = c_model.Program(
            include=[ROOT / "runtime/include", STATE["runtime"], STATE["game"]], big_endian=big_endian, unaligned=True,
            define={"GAME_BIG_ENDIAN": str(int(big_endian))},
            host=dict(game_assets_sound_piece=self.piece, game_assets_song=self.song, game_assets_samples=self.samples))
        for path in sorted(STATE["game"].glob("*.c")):
            if path.name != SELF_TEST:
                Noted(program, path).compile()
        for path in (*(STATE["runtime"] / f"{name}.c" for name in RUNTIME), *more):
            program.add(path)
        self.module = module = program.link()
        self.calls, self.inside = [], False
        # what the synthesizer does not make, should the program ask for it
        self.unmade, self.tremolo, self.trembles = None, 0, [0] * FM
        self.ends, self.starts = [0] * VOICES, [None] * VOICES
        self.sounding = [False] * VOICES
        problem = module.call("native_sound_load")
        if problem:
            raise SystemExit(f"the game's sound: {module.text(problem)}")
        self.places = Places(module, assets)
        self.synths, self.samplers = module.address("synth_voices"), module.address("sample_voices")
        self.synth_size, self.sampler_size = module.type("synth_voice").size, module.type("sample_voice").size
        self.synth_fields = [module.field("synth_voice", name) for name in (
            "pitch", "routing", "feedback", "heard", "vibrato", "on")]
        self.operator_fields = [[module.field("synth_voice", f"operators[{index}].{name}") for name in (
            "multiple", "detune", "level", "key_shift", "attack", "decay", "above", "decay_2", "sustain", "release")]
            for index in range(4)]
        self.sampler_fields = {name: module.field("sample_voice", name if name in ("volume", "pan", "wait") else f"now.{name}")
                               for name in ("levels", "count", "step", "volume", "pan", "playing", "position", "fraction", "wait")}
        if not alone:
            self.watch()
            self.follow()
        self.reset(48000)

    def watch(self):
        """The program's functions that run: each is marked the first time, and its own from then on"""
        space, places = self.module.space, self.module.function_places
        for name in program_functions(STATE["game"]):
            inner = space[f"f_{name}"]

            def first(*arguments, name=name, inner=inner):
                space[f"f_{name}"] = space["FUNCTIONS"][places[name]] = inner
                RAN.add(name)
                return inner(*arguments)
            space[f"f_{name}"] = space["FUNCTIONS"][places[name]] = first

    def follow(self):
        """The layer's calls kept, and the samples ended by the same clock as the original's (their own is 'rate's)"""
        for name in LAYER:
            self.module.hook(name, lambda inner, name=name: lambda *arguments: self.called(inner, name, arguments))
        self.module.hook("samples_playing", lambda inner: self.playing)

    def called(self, inner, name, arguments):
        if self.inside:                         # (one of the layer's functions uses another)
            return inner(*arguments)
        kept = arguments
        if name == "synth_instrument":
            module, place = self.module, arguments[1]
            patch = module.type("fm_patch")
            kept = arguments[0], [module.get(place, module.field("fm_patch", field)) for field in PATCH_FIELDS]
            if patch.size != 25:
                raise SystemExit("an instrument is not 25 bytes")
        elif name == "sample_choose":
            module, kind = self.module, self.module.type("sample")
            number = (arguments[1] - module.get(module.address("samples_data"), (0, 4, False))) // kind.size
            pitch, packed = (module.get(arguments[1], module.field("sample", field)) for field in ("pitch", "kadpcm"))
            # (the rest of the original's record is where its bytes are: 'sampled' compares the levels)
            kept = arguments[0], [pitch, *self.assets.samples[number][0][1:4], packed]
        elif name == "synth_noise_on":
            self.unmade = "a noise"
        elif name == "synth_lfo_waveform" and arguments[0] & 3 == 3:
            self.unmade = "a wave of noise"
        elif name == "synth_tremolo_depth":
            self.tremolo = arguments[0] & 0x7F
        elif name == "synth_lfo_sensitivity":
            self.trembles[arguments[0]] = arguments[1] & 3
        if self.tremolo and any(self.trembles):
            self.unmade = "a tremolo"
        self.calls.append((name, kept))
        self.inside = True
        inner(*arguments)
        self.inside = False
        voice = arguments[0] if arguments else 0
        if name == "sample_start":
            place = self.samplers + (voice - FM) * self.sampler_size
            count = self.module.get(place, self.sampler_fields["count"])
            self.starts[voice], self.sounding[voice] = self.tick, True
            self.ends[voice] = self.tick + sample_passes(count, self.pitches[voice - FM])
        elif name in ("sample_stop", "sampler_reset"):
            for each in (voice,) if name == "sample_stop" else range(FM, VOICES):
                self.sounding[each] = False
        elif name == "sample_pitch":
            self.pitches[voice - FM] = arguments[1]
        elif name == "sample_choose":
            self.pitches[voice - FM] = kept[1][0]

    def playing(self):
        return sum(1 << voice - FM for voice in range(FM, VOICES) if self.sounding[voice] and self.tick < self.ends[voice])

    def piece(self, name, size):
        """A piece of the program's data, by its name"""
        place, length = self.assets.pieces.get(self.module.text(name), (0, 0))
        self.module.store(size, length, 4)
        return self.module.new(bytes(self.assets.sound[at] for at in range(place, place + length))) if length else 0

    def song(self, number):
        if number >= len(self.assets.songs):
            return 0
        if number not in self.songs:
            _, data, tracks = self.assets.songs[number]
            module, place = self.module, self.module.new(bytes(self.module.type("game_song").size))
            module.set(place, module.field("game_song", "data"), module.new(data))
            module.set(place, module.field("game_song", "size"), len(data))
            for track, start in enumerate(tracks):
                module.set(place, module.field("game_song", f"tracks[{track}]"), start)
            self.songs[number] = place
        return self.songs[number]

    def samples(self, count):
        """The samples by their numbers, as the game's loader gives them; 'levels' keeps those of each, by the original's place"""
        module, kind = self.module, self.module.type("game_sample")
        made = module.new(bytes(kind.size * len(self.assets.samples)))
        for number, ((pitch, _, start, bank, packed), path) in enumerate(self.assets.samples):
            place = (bank << 16 | start) + 1
            if place not in self.levels:
                levels, _ = asset_formats.read_wav_unsigned(path)
                self.levels[place] = (module.new(bytes(level ^ 0x80 for level in levels)), len(levels))
            for name, value in (("pitch", pitch), ("packed", packed), ("levels", self.levels[place][0]),
                                ("count", self.levels[place][1])):
                module.set(made + number * kind.size, module.field("game_sample", name), value)
        module.store(count, len(self.assets.samples), 4)
        return made

    def reset(self, rate):
        """As at power on, and the program at its first pass"""
        self.rate = rate
        self.pitches = [0] * 4
        self.module.call("native_sound_reset", rate)
        self.module.call("check_rom")
        self.calls.clear()

    def request(self, sound, argument):
        self.module.call("native_sound_ask", sound, argument)

    def step(self):
        self.tick += 1
        self.calls.clear()
        for voice in range(FM, VOICES):
            if self.sounding[voice] and self.tick >= self.ends[voice]:
                self.sounding[voice] = False
        self.module.call("sound_main_loop")

    def memory(self):
        return self.places.read()

    def own(self, argument):
        if isinstance(argument, Routine):
            return self.module.function_places[argument.name]
        return self.places.channels[argument.voice] if isinstance(argument, Channel) else argument

    def field(self, voice, name):
        return self.module.get(self.places.channels[voice], self.module.field("channel", name))

    def state(self, voice):
        module = self.module
        if voice >= FM:
            place = self.samplers + (voice - FM) * self.sampler_size
            return {name: module.get(place, field) for name, field in self.sampler_fields.items()}
        place = self.synths + voice * self.synth_size
        pitch, routing, feedback, heard, vibrato, on = (module.get(place, field) for field in self.synth_fields)
        return (pitch, routing, feedback, bool(heard), vibrato, bool(on),
                *(tuple(module.get(place, field) for field in fields) for fields in self.operator_fields))


def program_functions(folder):
    """The functions of the sound program the game builds, by their names"""
    return {name for path in folder.glob("*.c") if path.name != SELF_TEST
            for name in re.findall(r"^[a-z]\w* (\w+)\([^;]*\)\n\{", path.read_text(encoding="ascii"), re.M)}


PATCH_FIELDS = ["connection", *(f"{operator}_{name}" for operator in ("m1", "c1", "m2", "c2") for name in (
    "detune_multiple", "total_level", "attack", "decay_1", "decay_2", "release"))]
RAN = set()                 # the program's functions that have run


# ---- a run of the two ----

class Pair:
    def __init__(self, sound, assets, big_endian=False):
        self.original, self.game = Original(sound), Game(assets, big_endian)
        self.layer = Layer()
        self.layer.sampler_reset()
        self.places = {}
        self.unmade_too = False                 # (what the layer does not make may be asked for)

    def quiet(self):
        """Both back to silence: every voice stopped, the time the same"""
        for each in (self.original, self.game):
            each.request(0x00, 0)
            each.step()
            # (the effects 'stop all' leaves: by their records)
            for voice in range(VOICES):
                each.module.call("stop_channel", each.own(Channel(voice)))
        for name, arguments in self.game.calls:
            getattr(self.layer, name)(*arguments)

    def both_call(self, name, *arguments):
        """A function of the program in the two: what each gives"""
        return [each.module.call(name, *map(each.own, arguments)) for each in (self.original, self.game)]

    def both_set(self, channel, field, value):
        """A channel's field in the two"""
        original, game = self.original.module, self.game.module
        original.M[self.original.ram + original.field("channel", field)[0] + self.original.own(channel) - 0xF000] = value
        game.set(self.game.own(channel), game.field("channel", field), value)

    def run(self, passes, requests=(), stop=None, also=None):
        """The two for some passes, requests at theirs ((pass, sound, argument): taken in that one): how many, and None or
        the first difference. 'also' is run after each pass, before the two are compared: None or what is wrong"""
        original, game = self.original, self.game
        waiting = sorted(requests)
        compared = 0
        for number in range(passes):
            while waiting and waiting[0][0] == number:
                _, sound, argument = waiting.pop(0)
                original.request(sound, argument)
                game.request(sound, argument)
            original.step()
            game.step()
            compared += 1
            difference = also and also(number) or self.difference()
            if difference:
                return compared, f"pass {number}: {difference}"
            if stop and stop(number):
                break
        return compared, None

    def difference(self):
        original, game = self.original, self.game
        written, theirs = [], original.played()
        if game.unmade and not self.unmade_too:
            return f"the program asks for {game.unmade}, which the layer does not make"
        for name, arguments in game.calls:
            written += getattr(self.layer, name)(*arguments)
        theirs = [each for each in theirs if each[0] != SONG_BANK]
        if written != theirs:
            at = next((index for index, (a, b) in enumerate(zip(theirs, written)) if a != b), min(len(theirs), len(written)))
            shown = [" ".join(f"{register:02X}={value:02X}" for register, value in each[at:at + 4]) or "nothing"
                     for each in (theirs, written)]
            return f"write {at} of {len(theirs)} and {len(written)}: {shown[0]} / {shown[1]}"
        one, other = original.memory(), game.memory()
        if one != other:
            at = next(index for index in range(RAM_COMPARED) if one[index] != other[index])
            return f"memory at {0xF000 + at:04X}: {one[at]:02X} / {other[at]:02X}"
        for voice in sorted(original.changed):
            if voice < FM and original.state(voice) != game.state(voice):
                return f"voice {voice}: {original.state(voice)} / {game.state(voice)}"
        original.changed.clear()
        for voice in range(FM, VOICES):
            problem = self.sampled(voice)
            if problem:
                return f"voice {voice}: {problem}"
        return None

    def sampled(self, voice):
        original, game = self.original, self.game
        start, pitch, volume, pan = original.state(voice)
        own = game.state(voice)
        if (volume, pan) != (own["volume"], own["pan"]):
            return f"volume {volume:02X}, pan {pan} / {own['volume']:02X}, {own['pan']}"
        if original.playing(voice) != (game.sounding[voice] and game.tick < game.ends[voice]):
            return f"plays: {original.playing(voice)} / {game.sounding[voice]}"
        if own["levels"]:
            if (CLOCK << 16) // ((0x1000 - pitch) * game.rate) != own["step"]:
                return f"pitch {pitch:03X}, step {own['step']}"
            if game.levels.get(start + 1, (0, 0)) != (own["levels"], own["count"]):
                return f"not the sample at {start:05X}"
            if original.playing(voice) and not own["playing"]:
                return "it does not play"
        elif original.playing(voice):
            return "it has no sample"
        return None


# ---- the parts ----

STATE = {}


def start(rom, assets, timed, game, runtime, big_endian):
    """A process's own: the ROM's sound data, the assets, the pair"""
    STATE["timed"], STATE["game"], STATE["runtime"] = Path(timed), Path(game), Path(runtime)
    STATE["big_endian"] = big_endian
    STATE["sound"] = simpsons_rom.build_sound(simpsons_rom.load_set(Path(rom)))
    STATE["samples"] = simpsons_rom.build_samples(simpsons_rom.load_set(Path(rom)))
    STATE["assets"] = Assets(Path(assets))
    STATE["rom"], STATE["folder"] = Path(rom), Path(assets)
    STATE["names"] = disassemble.load_names(ROOT / "sound_symbols.txt", {
        name: index for index, name in cpu.Z80.register_names.items()})
    # (where the original has each of its functions, by the names they have in the two)
    STATE["addresses"] = {name: int(address, 16) for address, name in re.findall(
        r"^([0-9A-F]{4})\s+(?:func|loop)\s+(\w+)", (ROOT / "sound_symbols.txt").read_text(encoding="utf-8"), re.M)}
    STATE["rules"] = runpy.run_path(str(ROOT / "tools" / "plain_rules" / game_profile.SOUND_NATIVE))


def work(function, *arguments):
    """A part in a process: what it says, and the program's functions that ran in it"""
    return function(*arguments), sorted(RAN)


def pair():
    if "pair" not in STATE:
        STATE["pair"] = Pair(STATE["sound"], STATE["assets"], STATE["big_endian"])
    return STATE["pair"]


def track_state(memory, voice):
    """A track's place and turns; None: it is over"""
    record = memory[CHANNELS - 0xF000 + RECORD * voice:][:RECORD]
    if not record[0x10]:
        return None
    # (some songs are a part played 234 times over: 16 of them say as much)
    return record[0x3E:0x40], record[0x30], min(record[0x31], 16), min(record[0x34], 16), min(record[0x37], 16), \
        record[0x38:0x3A]


def song(number, limit):
    """The song until every track has come back to a step it had played with the same turns to go, or ended"""
    both = pair()
    both.quiet()
    seen, back = [set() for _ in range(VOICES)], [False] * VOICES
    last = [()] * VOICES

    def ended(tick):
        memory = both.original.memory()
        for voice in range(VOICES):
            if back[voice]:
                continue
            state = track_state(memory, voice)
            if state == last[voice]:
                continue
            last[voice] = state
            if state is None or state in seen[voice]:
                back[voice] = True
            else:
                seen[voice].add(state)
        return all(back) and tick > 64
    passes, problem = both.run(limit, [(0, number, 0)], lambda tick: tick > 0 and ended(tick))
    if problem:
        del STATE["pair"]
    elif limit >= SONG_PASSES and not all(back):
        problem = f"{back.count(False)} tracks never came back"
    return f"song {number:02X}", passes, problem


def effect(sound, argument):
    both = pair()
    both.quiet()
    quiet = [0]

    def ended(tick):
        # (no voice of anybody's for a while; a few effects have no end)
        memory = both.original.memory()
        busy = any(both.original.playing(voice) or both.original.keyed[voice] and voice < FM
                   or memory[3 + RECORD * voice + 0x41] for voice in range(VOICES))
        quiet[0] = 0 if busy else quiet[0] + 1
        return quiet[0] > 32
    passes, problem = both.run(EFFECT_PASSES, [(0, sound, argument)], ended)
    if problem:
        del STATE["pair"]
    return f"effect {sound:02X}" + (f":{argument:02X}" if argument or sound in (VOICED, PLACED) else ""), passes, problem


# requests over requests, at their passes: what the game does all the time
def one_after_another(*requests, every=200):
    return [(index * every, *each) for index, each in enumerate(requests)]


SCENES = {
    "an effect over a song, on the song's voices": one_after_another((0x81, 0), *[(each, 0) for each in range(1, 9)]),
    "samples over a song": one_after_another((0x81, 0), *[(each, 0) for each in range(0x43, 0x60)], every=90),
    "voices, dear and cheap": one_after_another(*[(VOICED, each) for each in (9, 0x25, 0x0A, 0x3B, 9, 9, 0x2C, 0x32)],
                                                every=40),
    "two effects by one request": one_after_another((0x08, 1), (0x0A, 1), (0x2C, 2), (0x65, 1), (0x01, 1)),
    "the same effect again": one_after_another((0x18, 0), (0x18, 0), (0x44, 0), (0x44, 0), (0x44, 0), every=30),
    "a song after another fades": one_after_another((0x81, 0), (0xC2, 0), every=3000),
    "a song at once over another": one_after_another((0x81, 0), (0x84, 0), (0x8A, 0), every=1500),
    "the next song with none playing": one_after_another((0xC3, 0)),
    "the music fades out": one_after_another((0x82, 0), (0x44, 0), (FADE, 0), (0x45, 0), every=400),
    "all stops": one_after_another((0x81, 0), (0x14, 0), (0x7A, 0), (0x00, 0), (0x81, 0), (0x00, 0), every=300),
    "an effect that moves": one_after_another(*[(PLACED, place) for place in (3, 4, 7, 1, 1, 0, 0, 5, 0)], every=150),
    "what is no sound": one_after_another((0x39, 0), (0xB0, 0), (0xBF, 0), (VOICED, 0x3C), (0x81, 0), (0x38, 3)),
    "the board's questions over a song": one_after_another((0x81, 0), *[(each, each ^ 0x70) for each in range(0xF0, 0xF4)],
                                                           (0xF8, 1), (0xFC, 1)),
}


def scene(name, passes=6000):
    both = pair()
    both.quiet()
    passes, problem = both.run(passes, SCENES[name])
    if problem:
        del STATE["pair"]
    return name, passes, problem


def shuffled(seed, passes=6000):
    """A song and 60 requests at random over it"""
    chance = random.Random(seed)
    requests = [(0, chance.choice(SONGS), 0)]
    for _ in range(60):
        sound = chance.choice([*range(0x01, 0x39), *[VOICED] * 40, *range(0x40, 0x7F), *[PLACED] * 6,
                               *range(0x80, 0xF0, 9), 0x00, FADE])
        argument = chance.randrange(0x3C) if sound == VOICED else chance.randrange(8) if sound == PLACED else \
            chance.choice((0, 0, 0, 1, 2)) if sound < 0x39 else 0
        requests.append((chance.randrange(1, passes), sound, argument))
    both = pair()
    both.quiet()
    passes, problem = both.run(passes, requests)
    if problem:
        del STATE["pair"]
    return f"60 requests at random ({seed})", passes, problem


# ---- the time ----

def pass_times(number, passes):
    """A song's passes on the two: [(when the original's began, when the game's)], from the one that takes the request"""
    if "clocks" not in STATE:
        STATE["clocks"] = Timed(STATE["sound"]), Game(STATE["assets"])
    original, game = STATE["clocks"]
    module, schedule = game.module, game.module.address("g_schedule__sound_schedule")
    begins = 0, 8, False                        # (its first field)
    for each in (original, game):
        each.request(0x00, 0)
        each.request(number, 0)
    found = []
    for _ in range(passes + 1):
        theirs = original.step()
        game.tick += 1
        for voice in range(FM, VOICES):
            if game.sounding[voice] and game.tick >= game.ends[voice]:
                game.sounding[voice] = False
        own = module.get(schedule, begins)
        module.call("one_pass__sound_schedule")
        found.append((theirs, own))
    return found


def tempo_of(number, passes):
    """How far the game's time is from the original's as the song goes on"""
    found = pass_times(number, passes)
    (first, own_first), (last, own_last) = found[1], found[-1]
    theirs, own = last - first, own_last - own_first
    most = max(abs((a - first) - (b - own_first)) for a, b in found[1:]) / CLOCK * 1000
    off = (own / theirs - 1) * 100
    return f"the time of song {number:02X} ({theirs / CLOCK / (passes - 1) * 1e6:.1f} us a pass; {off:+.2f}% in " \
        f"{theirs / CLOCK:.0f} s, never more than {most:.0f} ms away)", passes, \
        None if abs(off) < 1 else f"{off:+.2f}% off"


TOGETHER = (0x65, 1), (0x40, 2)     # what the game asks for with samples that one pass starts


def samples_apart():
    """The samples that one pass starts, one after another: as far apart in the game's time as in the original's"""
    part, compared, worst = "the samples that one pass starts, as far apart as the original's", 0, 0
    original, game = Timed(STATE["sound"]), Game(STATE["assets"])
    module, keys, theirs, own = game.module, original.keys, [], []

    def struck(value):
        before = list(original.keyed)
        keys(value)
        theirs.extend((voice, original.at(original.access)) for voice in range(FM, VOICES)
                      if original.keyed[voice] and not before[voice])
    original.keys = struck
    module.hook("sample_start", lambda inner: lambda voice: (inner(voice), own.append((voice, module.call("sound_now"))))[0])
    for request in TOGETHER:
        for each in (original, game):
            each.request(0x00, 0)
            each.request(*request)              # (the 00 is not taken: this one is in its place)
        most = 0
        for _ in range(300):
            theirs.clear()
            own.clear()
            original.step()
            game.tick += 1
            module.call("one_pass__sound_schedule")
            for (voice, at), (own_voice, own_at) in zip(theirs, own):
                off = (own_at - own[0][1]) - (at - theirs[0][1])
                worst = max(worst, abs(off))
                if voice != own_voice or abs(off) > CLOCK // 10000:         # (a tenth of a millisecond)
                    return part, compared, f"request {request[0]:02X}: voice {voice}: {off / CLOCK * 1000:+.3f} ms off"
            most = max(most, len(own))
        if most < 2:
            return part, compared, f"request {request[0]:02X} starts {most} samples in a pass"
        compared += 1
    return f"{part} ({worst / CLOCK * 1000:.3f} ms off at the most)", compared, None


# ---- the game's by itself ----

def byte_order():
    """The same requests on a little-endian and on a big-endian computer: the same state, the same samples"""
    said = []
    for big_endian in (False, True):
        game = Game(STATE["assets"], big_endian=big_endian, alone=True)
        module, found = game.module, []
        output = module.new(bytes(4 * 1024))
        module.call("native_sound_reset", 48000)
        for _ in range(103):                    # (the two seconds before the program's first pass)
            module.call("native_sound_render", output, 1000)
        for sound, argument in ((0x81, 0), (0x05, 0), (VOICED, 9), (PLACED, 3)):
            module.call("native_sound_ask", sound, argument)
            for _ in range(12):
                module.call("native_sound_render", output, 1024)
                found.append(struct.unpack_from((">" if big_endian else "<") + "2048h", module.M, output))
                found.append(module.call("native_sound_state_hash"))
        said.append(found)
    problem = None if said[0] == said[1] else "a big-endian computer plays something else"
    if not problem and not any(any(each) for each in said[0] if isinstance(each, tuple)):
        problem = "nothing sounds"
    return "the byte order (1 second of a song and three effects)", 48 * 1024, problem


def songs_bytes():
    """runtime/src/music.c over the songs' MIDI files: the music's bytes"""
    part = "the songs' bytes from their MIDI files"
    folder = STATE["folder"] / "sound_data"
    pieces = {}
    for line in (folder / "layout.txt").read_text(encoding="ascii").splitlines():
        name, place, length, _ = line.split()
        pieces[name] = int(place, 16), int(length)

    def place_of(host, name, place):
        text, _, offset = module.text(name).partition("+")
        if text not in pieces:
            return 0
        module.store(place, pieces[text][0] + int(offset or "0", 16), 4)
        return 1

    program = c_model.Program(include=[ROOT / "runtime/include", STATE["runtime"]], host=dict(
        place_of=place_of, name_of=lambda host, place, text, size: module.store(text, 0, 1)))
    program.add(STATE["runtime"] / "music.c")
    module = program.link(1 << 27)          # (nothing it frees comes back)
    sound = STATE["assets"].sound
    word = lambda place: sound[place] | sound[place + 1] << 8  # noqa: E731
    lengths = [0x10000 - word(pieces["note_lengths"][0] + 2 * index) for index in range(14)]
    turns = [word(pieces["music_pcm_transpositions"][0] + 2 * index) for index in range(28)]
    places = module.new(bytes(module.type("music_places").size))
    for name, value in (("place_of", module.function_places["place_of"]), ("name_of", module.function_places["name_of"]),
                        ("lengths", module.new(struct.pack("<14I", *lengths))),
                        ("length_count", 14), ("transposition_count", 28),
                        ("transpositions", module.new(struct.pack("<28i", *[(each ^ 0x8000) - 0x8000 for each in turns])))):
        module.set(places, module.field("music_places", name), value)
    image, given = module.new(bytes(0x28000)), module.new(bytes(0x28000))
    songs = module.new(bytes(module.type("music_songs").size))
    problem = module.call("music_read", module.new(str(folder / "music").encode() + b"\0"), places, image, given, songs)
    if problem:
        return part, 0, module.text(problem)
    there = [place for place in range(0x28000) if module.M[given + place]]
    wrong = sum(1 for place in there if module.M[image + place] != STATE["sound"][place])
    if wrong:
        return part, len(there), f"{wrong} bytes of the music are not the ROM's"
    # each song by itself, beside what read_song makes of the ROM's bytes
    first, size = module.get(songs, module.field("music_songs", "songs")), module.type("music_song").size
    fields = [module.field("music_song", name) for name in ("place", "size", "data")]
    made = {}
    for entry in range(first, first + size * module.get(songs, module.field("music_songs", "count")), size):
        place, length, data = (module.get(entry, field) for field in fields)
        made[place] = bytes(module.M[data:data + length]), [module.get(entry, module.field("music_song", f"tracks[{track}]"))
                                                            for track in range(VOICES)]
    for number, (place, data, tracks) in zip(SONGS, STATE["assets"].songs):
        own, own_tracks = made.get(place, (b"", None))
        if own_tracks != tracks:
            return part, len(there), f"song {number:02X}'s tracks do not start where the ROM's do"
        wrong = [at for at in range(len(data)) if own[at:at + 1] != data[at:at + 1]]
        if wrong:
            return part, len(there), f"song {number:02X} is not the ROM's at {wrong[0]:X}"
    return part, len(there), None


# songs written wrong, which the loader has to refuse, and some it has to take: (what, a track's bytes, what it says or None). The
# track starts at 40 of a song of 100h bytes with FF after it; the other eleven are an FF
WRONG_SONGS = (
    ("a loop, a part and a counted jump", "F202 81 F3 F402 82 F5 F1026000 F6025100 FF 83 F7", None),
    ("nothing at all", "", None),
    ("a loop's end by itself", "81 F3 FF", "the end of a loop that did not begin"),
    ("the other loop's end by itself", "F202 81 F5 FF", "the end of a loop that did not begin"),
    ("a part's end by itself", "F7 FF", "the end of a part nothing went to"),
    ("a kit there is not", "E003 81 FF", "no such drum kit"),
    ("the last kit", "E002 81 FF", None),
    ("an instrument there is not", "E236 81 FF", "no such instrument"),
    ("the last instrument", "E235 81 FF", None),
    ("one there is not where nothing plays it", "F1010100 E2FF FF", "no such instrument"),
    ("a jump out of the song", "F00001", "goes on out of it"),
    ("a jump to before it", "F0FFFF", "goes on out of it"),
    ("a held note", "E500123F FF", None),
    ("a held note without its end", "E5" + "00" * 0xBF, "ends before"),
    ("a jump into another command's address", "F1010100 F0410000", "another command's"),
    ("a jump into a command, read as it is", "E201 F04100", None),
)


def wrong_songs():
    """runtime/src/music.c's take_song over songs made here: refused, or taken with its jumps as positions"""
    part = "songs written wrong are refused"
    program = c_model.Program(include=[ROOT / "runtime/include", STATE["runtime"]])
    program.add(STATE["runtime"] / "music.c")
    module = program.link(1 << 22)
    place, size, start, kind = 0x1000, 0x100, 0x40, module.type("music_song")
    places = module.new(bytes(module.type("music_places").size))
    module.set(places, module.field("music_places", "transposition_count"), 28)
    name = module.new(b"made here\0")

    def taken(contents, track, size=size, first=start):
        """What take_song says of a song with those bytes from 'start' on, in one track that begins at 'first'; None where it takes it,
        with its bytes"""
        data = bytearray(b"\xff" * size)
        data[start:start + len(contents)] = contents
        data = data[:size]
        for at in range(start, min(start + len(contents), size - 1)):      # (positions here: the Z80's addresses there)
            if at in links:
                struct.pack_into("<H", data, at, (data[at] | data[at + 1] << 8) + place & 0xFFFF)
        image = module.new(bytes(place) + bytes(data) + bytes(16))
        song = module.new(bytes(kind.size))
        for field, value in (("place", place), ("size", size), (f"tracks[{track}]", first)):
            module.set(song, module.field("music_song", field), value)
        if module.call("take_song__music", song, image, places, name):
            at = module.get(song, module.field("music_song", "data"))
            return None, bytes(module.M[at:at + size + 1])
        return module.text(module.address("g_problem__music")), b""

    tried = 0
    for what, text, expected in WRONG_SONGS:
        contents, links, at = bytes.fromhex(text), set(), 0
        while at < len(contents):
            byte = contents[at]
            at += 1
            if byte == HELD:       # (as long as its nibbles say: none of the songs here jumps after one)
                break
            if byte in GOES_ON:
                links.add(start + at + GOES_ON[byte])
                at += GOES_ON[byte] + 2
            elif byte >= 0xE0 and byte not in ENDS:
                at += TRACK_TAKES[byte]
        for track in (0, VOICES - 1):
            if track and ("kit" in what or what == "the last instrument"):      # (the sampler has its own, more and less)
                continue
            said, data = taken(contents, track)
            tried += 1
            if (said is None) != (expected is None) or expected and expected not in said:
                return part, tried, f"{what}, track {track}: {said or 'taken'}"
            if said is None and data[start:start + len(contents)] != contents:
                return part, tried, f"{what}, track {track}: its jumps are not positions"
    # a command with less than all its bytes at the song's end
    contents, links = bytes.fromhex("81ED0102"), set()
    said, _ = taken(contents, 0, start + len(contents))
    if not said or "ends before" not in said:
        return part, tried, f"a command cut by the song's end: {said or 'taken'}"
    # a track that starts at the song's end has only its FF; past it, it is not the song's
    links = set()
    for first, expected in ((size, None), (size + 1, "starts out of the song")):
        said, _ = taken(b"", 0, first=first)
        if (said is None) != (expected is None) or expected and expected not in said:
            return part, tried, f"a track that starts at {first:X}: {said or 'taken'}"
    return part, tried + 3, None


class Tested:
    """The board under the program's self tests: what they read and write, in its order, and what they go on to. 'broken': the
    byte of the RAM that does not keep a value; 'rom', 'samples': what they add up"""

    def __init__(self, rom, samples, broken=(None, None)):
        self.rom, self.samples, self.broken = rom, samples, broken
        self.ram, self.pcm, self.bank, self.sample_place, self.done = bytearray(0x800), bytearray(0x30), 0, 0, []

    def read(self, address):
        last = self.done[-1] if self.done else None
        if last and last[0] == "read" and address - last[1] in (0, last[2]):
            last[2] = address - last[1] + 1     # (one after another, or the same one again)
            last[3] += 1
        elif last and last[0] == "read" and address == last[1]:
            last[3] += 1
        else:
            self.done.append(["read", address, 1, 1])
        if address < 0x8000:
            return self.rom[address]
        if address < 0xC000:
            return self.rom[0x10000 + (self.bank - 2) * 0x4000 + address - 0x8000]
        if address >= 0xF000 and address < 0xF800:
            return self.ram[address - 0xF000]
        if address == 0xFC2E:
            self.sample_place += 1
            return self.samples[(self.pcm[0x0E] << 16 | self.pcm[0x0D] << 8 | self.pcm[0x0C]) + self.sample_place - 1]
        return {0xFC00: 0xFE, 0xFC01: 0x5A}[address]

    def write(self, address, value):
        self.done.append(("write", address, value))
        if 0xF000 <= address < 0xF800:
            self.ram[address - 0xF000] = value ^ ((address, value) == self.broken)
        elif address == 0xFE00:
            self.bank = value
        elif 0xFC00 <= address < 0xFC30:
            self.pcm[address - 0xFC00] = value
            if address == 0xFC0E:
                self.sample_place = 0

    def write_word(self, address, value):
        self.write(address, value & 0xFF)
        self.write(address + 1, value >> 8)

    def read_word(self, address):
        return self.read(address) | self.read(address + 1) << 8

    def goes_on(self, name):
        def there(*_):
            self.done.append((name,))
            return 0
        return there


SELF_TEST_KEEPS = ("program_rom_sum", "sample_rom_1_sum", "sample_rom_2_sum", "self_test_failures")
KEPT_HERE = '#include "sound.h"\nuint16_t program_rom_sum, sample_rom_1_sum, sample_rom_2_sum;\nuint8_t self_test_failures;\n'


def self_tests():
    """The program's self tests as they were, which the game keeps (src/sound/self_test.c) and does not build, beside the ones with
    the registers: every access of the board's bus and what each finds, with the memory good and with a byte of it wrong"""
    part, tried = "the original's self tests", 0
    board = [None]

    def through(name):
        return lambda *arguments: getattr(board[0], name)(*arguments)
    bus = dict(z80_read8=through("read"), z80_read16=through("read_word"), z80_write8=through("write"),
               z80_write16=through("write_word"), check_rom=lambda *_: board[0].goes_on("check_rom")())
    nothing = lambda *_: 0  # noqa: E731
    original = c_model.Program(
        include=[ROOT / "runtime/include", STATE["timed"]], unaligned=True, ignore=NO_CLOCK,
        files={"simpsons/sound_board.h": BOARD_HEADER, "sound/support.h": '#include "sound/board_support.h"\n'},
        host=dict(bus, move_block=nothing, interrupts_on=nothing, sound_invalid_jump=nothing, simpsons_sound_data_at=nothing,
                  simpsons_sound_record=nothing, sound_reset=nothing))
    for path in sorted(STATE["timed"].glob("*.c")):
        original.add(path)
    kept = c_model.Program(
        include=[ROOT / "runtime/include", STATE["game"]], unaligned=True,
        host=dict(bus, select_song_bank=lambda bank: board[0].write(0xFE00, bank),
                  sound_request=lambda: board[0].read_word(0xFC00), sound_answer=lambda answer: board[0].write_word(0xFC02, answer),
                  sound_main=lambda: board[0].goes_on("sound_main")(),
                  self_test_failed=lambda: board[0].goes_on("self_test_failed")()))
    kept.add(STATE["game"] / SELF_TEST)
    with tempfile.TemporaryDirectory() as folder:
        path = Path(folder) / "kept.c"
        path.write_text(KEPT_HERE, encoding="ascii")
        kept.add(path)
    sides = [original.link(), kept.link()]
    for name in ("sound_main", "self_test_failed"):
        sides[0].hook(name, lambda inner, name=name: lambda *_: board[0].goes_on(name)())
    sound, samples = STATE["sound"], STATE["samples"]
    wrong = lambda data, at: data[:at] + bytes([data[at] ^ 1]) + data[at + 1:]  # noqa: E731
    cases = [("sound_reset", 0, (sound, samples, broken)) for broken in (
        (None, None), (0xF000, 0x55), (0xF7FF, 0x55), (0xF000, 0xAA), (0xF7FF, 0xAA))]
    cases += [("check_rom", 0, (each, samples)) for each in (sound, wrong(sound, 0x7FFF), wrong(sound, 0x10000), wrong(sound, 0x27FFF))]
    cases += [("check_samples", failures, (sound, each)) for failures, each in (
        (0, samples), (1, wrong(samples, 0xFFFFF)), (2, wrong(samples, 0x100000)))]
    for name, failures, given in cases:
        found = []
        for module, function in zip(sides, (name if name == "check_samples" else f"original_{name}", f"original_{name}")):
            board[0] = Tested(*map(bytes, given[:2]), *given[2:])
            module.M[module.address("self_test_failures")] = failures
            module.call(function)
            found.append((board[0].done, [module.get(module.address(each), (0, 1 if each == "self_test_failures" else 2, False))
                                          for each in SELF_TEST_KEEPS]))
        if found[0] != found[1]:
            step = next((at for at, (a, b) in enumerate(zip(found[0][0], found[1][0])) if a != b), "the end")
            return part, tried, f"{name}, case {tried}: at {step} of what it does: {found[0][1]}, {found[1][1]}"
        tried += len(found[0][0])
    return part, tried, None


def rate():
    """The game's clock: its passes a second and its samples' length, at three rates"""
    name = "the game's clock (22050, 44100 and 48000 samples a second)"
    game = Game(STATE["assets"], alone=True)
    module, passes = game.module, [0]
    module.hook("sound_main_loop", lambda inner: lambda: (passes.__setitem__(0, passes[0] + 1), inner())[1])
    for each in (22050, 44100, 48000):
        module.call("native_sound_reset", each)
        output = module.new(bytes(4 * each))
        for _ in range(4):                      # (the first pass is two seconds after the reset)
            passes[0] = 0
            module.call("native_sound_render", output, each)
        if abs(passes[0] - CLOCK / PASS_CLOCKS) > 1.5:
            return name, 0, f"{passes[0]} passes a second at {each}"
        # a sample to its end: its levels by its pitch
        module.call("native_sound_ask", 0x44, 0)
        silent, voice = 0, None
        sampler = [game.samplers + index * game.sampler_size for index in range(4)]
        while voice is None and silent < each:
            module.call("native_sound_render", output, 16)
            silent += 16
            voice = next((place for place in sampler if module.get(place, game.sampler_fields["playing"])), None)
        if voice is None:
            return name, 0, "a sample does not start"
        count, step = (module.get(voice, game.sampler_fields[field]) for field in ("count", "step"))
        waits = module.get(voice, game.sampler_fields["wait"])     # (until it starts, over this block)
        lasts, played = count * 65536 / step, 16 - waits
        while module.get(voice, game.sampler_fields["playing"]):
            module.call("native_sound_render", output, 16)
            played += 16
        if abs(played - lasts) > 32:
            return name, 0, f"a sample of {lasts:.0f} lasts {played} at {each}"
        # one that starts over while it plays: heard as it was until then
        module.call("native_sound_ask", 0x44, 0)
        old, number = module.field("sample_voice", "before.position"), sampler.index(voice)
        while not module.get(voice, game.sampler_fields["playing"]):
            module.call("native_sound_render", output, 16)
        module.call("native_sound_render", output, 512)
        module.call("sample_start", FM + number)
        waits, before = module.get(voice, game.sampler_fields["wait"]), module.get(voice, old)
        module.set(voice, game.sampler_fields["wait"], 40)                  # (over a block, at any rate)
        module.call("native_sound_render", output, 16)
        after = module.get(voice, old), module.get(voice, game.sampler_fields["position"])
        if not waits or not before < after[0] or after[1]:
            return name, 0, f"a sample that starts over: its old one goes from {before} to {after}"
        while module.get(voice, game.sampler_fields["playing"]):
            module.call("native_sound_render", output, 16)
        # the coin's three, which one pass starts: each heard where the original's is
        module.call("native_sound_ask", 0x40, 2)
        starts = {}
        for block in range(1, each // 16):
            module.call("native_sound_render", output, 16)
            for place in sampler:
                position, fraction, step, playing = (module.get(place, game.sampler_fields[field])
                                                     for field in ("position", "fraction", "step", "playing"))
                if place not in starts and playing and position | fraction:
                    starts[place] = 16 * block - (position * 65536 + fraction) // step
        starts = sorted(starts.values())
        apart = [(after - before) * CLOCK / each for before, after in zip(starts, starts[1:])]
        if len(apart) != 2 or any(abs(gap - SAMPLES_APART) > CLOCK / each + 36 for gap in apart):
            return name, 0, f"the coin's three samples begin {apart} clocks apart at {each}, not {SAMPLES_APART}"
    return name, 3, None


POWER_ON = ((0xF1, 0x81), (0xF3, 0x83), (0xF2, 0x82), (0xF0, 0x80), (0xFE, 0x88), (0xF5, 0x85), (0xF4, 0x84), (0xF7, 0x87),
            (0xF6, 0x86))
GOOD_CHIPS = (0x00, 0x07, 0x2E, 0x30, 0xFE, 0x93, 0xAB, 0xA5, 0xA5)
POLL, FRAME, BOARD_CLOCK = 1024, 50688, 3000000


def ports():
    """What the program does with its ports, on game_sound.c and scaffold_sound.c: asks, waits for the argument to come back,
    reads the answer"""
    name = "the program's sound ports"
    game = Game(STATE["assets"], more=(STATE["runtime"] / "game_sound.c", STATE["runtime"] / "scaffold_sound.c"), alone=True)
    module = game.module
    module.call("scaffold_sound_reset", 8000, 0)
    now = 100000

    def order(command, argument):
        module.call("game_sound_command", command, argument, now)

    waits, answers = [], []
    for command, argument in POWER_ON:
        order(command, argument)
        for poll in range(1, 0x8000 * 3):
            now += POLL
            if module.call("scaffold_sound_echo", now) == argument:
                break
        waits.append(poll)
        answers.append(module.call("scaffold_sound_answer", now))
    if tuple(answers) != GOOD_CHIPS:
        return name, 0, f"answers {bytes(answers).hex()}"
    # the power-on test gives up at 2000 (hex) polls
    if not 0x1000 < waits[0] < 0x2000 or max(waits[1:4]) > 8:
        return name, 0, f"polls {waits}"
    count = module.new(bytes(4))
    module.call("game_sound_end_frame", now, count)

    def frames(number):
        nonlocal now
        total, loudest = 0, 0
        for _ in range(number):
            now += FRAME
            samples = module.call("game_sound_end_frame", now, count)
            length = int.from_bytes(module.M[count:count + 4], module.order)
            total += length
            loudest = max(loudest, max(map(abs, struct.unpack_from(f"<{2 * length}h", module.M, samples))))
        return total, loudest
    order(0x81, 0)
    first = now
    total, loudest = frames(60)
    if abs(total - (now - first) * 8000 / BOARD_CLOCK) > 1 or not loudest:
        return name, total, f"{total} samples in 60 frames, the loudest {loudest}"
    songs = lambda: any(game.field(voice, "song") for voice in range(VOICES))  # noqa: E731
    if not songs():
        return name, total, "the song does not play"
    order(0xFF, 0)
    frames(150)
    if songs() or frames(5)[1]:
        return name, total, "the order to reset leaves the song"
    order(0x81, 0)
    if not frames(30)[1]:
        return name, total, "nothing sounds after a reset"
    return f"{name} (the first answer after {waits[0]} polls)", total, None


def samples_tried():
    """The order to try the samples on a program that has just started, as the power-on test gives it: the game has its own
    check_samples, so what it does is not compared but how it leaves things; then the answers to every question, with the
    sums in them, a song and an effect. (After a song has played it would not be the same: the original's keeps the keys
    it had put on, and its next sample would start those again. Nothing asks for it then.)"""
    both = Pair(STATE["sound"], STATE["assets"], STATE["big_endian"])
    original, game = both.original, both.game
    for each in (original, game):
        each.request(0xFE, 0x5A)
        each.step()
    own = [written for called, arguments in game.calls for written in getattr(both.layer, called)(*arguments)]
    theirs, own = ([write for write in writes if write[0] in (0xFC02, 0xFC03)] for writes in (original.played(), own))
    original.writes[3:] = []
    game.calls.clear()
    original.changed = set(range(VOICES))
    passes, problem = 0, both.difference() or (None if theirs == own and own else f"answer {theirs} / {own}")
    if not problem:
        questions = [(4 * index, command, 0x80 | index) for index, command in enumerate(range(0xF0, 0xF8))]
        passes, problem = both.run(2000, [*questions, (40, 0x84, 0), (600, 0x44, 0)])
    return "the order to try the samples (FE), the answers after it, a song and an effect", passes + 1, problem


# ---- what no request reaches ----

# the drums' routines, 16 notes a kit (music_tick, TRACK_SET_DRUM_KIT): the place of kit 0's, how many kits, their voice,
# and passes enough for each (fm_drum_2_4 turns down for the first time in its pass 735)
DRUMS = {"synthesizer's": (0x494C, 2, 5, 800), "sampled": (0x4E4E, 11, 8, 400)}
DRUM_KITS = {"synthesizer's": "fm_drum_kits", "sampled": "pcm_drum_kits"}
UNASKED = {0x3C: 2000, 0x3D: 800, 0x3E: 400, 0x3F: 5700}        # the effects nothing asks for: passes enough for each
UNASKED_VOICE = 7


def drums(kind):
    """Every drum of every kit, begun as music_play_note does on a record with the kit: the songs play fewer. The game's own table
    of them, which only the songs read, has to have the same in each place"""
    both = Pair(STATE["sound"], STATE["assets"], STATE["big_endian"])
    routines, kits, voice, enough = DRUMS[kind]
    channel, total, module = Channel(voice), 0, both.game.module
    for kit in range(1, kits + 1):
        for drum in range(1, 16):               # (the original's have a 0 before the first: no drum)
            own = module.get(module.address(DRUM_KITS[kind]) + 4 * (16 * (kit - 1) + drum), (0, 4, False))
            own, theirs = both.game.places.routines.get(own), int.from_bytes(STATE["sound"][routines + 32 * kit + 2 * drum:][:2], "little")
            if own != theirs:
                return f"the {kind} drums", total, f"kit {kit}, drum {drum}: the table has {own or 0:04X}, and the original's {theirs:04X}"
        for drum in range(1, 16):
            handler = Routine(int.from_bytes(STATE["sound"][routines + 32 * kit + 2 * drum:][:2], "little"))

            def play(number):
                if number == 0:
                    both.both_call("set_channel_handler", handler, channel)
                    both.both_call("key_off", channel)
                    both.both_call("set_music_attenuation", channel, 0)
                    both.both_call("noise_off", channel)
                    both.both_call("set_channel_pm_sensitivity", channel, 0)
                    both.both_call("set_channel_am_sensitivity", channel, 0)
                    both.both_set(channel, "sound", SONGS[0])
                    both.both_set(channel, "priority", 0)
            passes, problem = both.run(enough, also=play)
            total += passes
            if problem:
                return f"the {kind} drums", total, f"kit {kit}, drum {drum}: {problem}"
    return f"the {kind} drums, played by a song or not ({kits} kits of 15)", total, None


def unasked():
    """The effects 3C to 3F, which nothing asks for (their noise is not made: only what the program asks of the layer is
    compared), and the three functions nothing calls"""
    both = Pair(STATE["sound"], STATE["assets"], STATE["big_endian"])
    both.unmade_too, total = True, 0
    channel, sampled = Channel(UNASKED_VOICE), Channel(FM)

    def alike(name, *arguments):
        one, other = both.both_call(name, *arguments)
        return None if one == other else f"{name}: {one} / {other}"
    for sound, passes in UNASKED.items():
        def begin(number, sound=sound):
            if number == 0:
                both.both_call(f"unused_effect_{sound:02x}", channel)
                both.both_set(channel, "sound", sound)
                both.both_set(channel, "priority", 2)
        passes, problem = both.run(passes, also=begin)
        total += passes
        if problem:
            return "what nothing asks for", total, f"effect {sound:02X}: {problem}"
    calls = {40: ("fast_release", Channel(0)), 41: ("restore_release", Channel(0)), 60: ("set_attenuation_stop_at_7f", sampled, 0x10),
             80: ("set_attenuation_stop_at_7f", sampled, 0x7F), **{number: ("next_pointer_byte",) for number in range(100, 400)}}
    passes, problem = both.run(500, [(0, 0x01, 0), (20, 0x44, 0)],
                               also=lambda number: alike(*calls[number]) if number in calls else None)
    return "what nothing asks for (4 effects, 3 functions)", total + passes, problem


# ---- the synthesizer beside the reference's YM2151 ----

CHIP_RATE = 55930               # the YM2151's samples a second: the engine runs at it here
KEYED, RELEASED = 2560, 1024


def chip():
    if "chip" not in STATE:
        program = c_model.Program(include=[ROOT / "runtime/include"])
        program.add(ROOT / "runtime/src/ym2151.c")
        STATE["chip"] = program.link()
    return STATE["chip"]


def chip_note(number, pitch):
    module, sound = chip(), STATE["sound"]
    place, output = module.new(bytes(module.type("simpsons_ym2151").size)), module.new(bytes(8))
    module.call("simpsons_ym2151_init", place)

    def write(register, value):
        module.call("simpsons_ym2151_write", place, 0, register)
        module.call("simpsons_ym2151_write", place, 1, value)
    patch = sound[number:number + 25]
    write(0x20, patch[0] & 0x3F | 0xC0)
    for operator, offset in enumerate((0x00, 0x10, 0x08, 0x18)):
        for register, value in zip(range(0x40, 0x100, 0x20), patch[1 + 6 * operator:7 + 6 * operator]):
            write(register + offset, value)
    write(0x28, sound[0xE10 + (pitch >> 6)])
    write(0x30, (pitch & 63) << 2)
    found = []
    for sample in range(KEYED + RELEASED):
        if sample in (0, KEYED):
            write(0x08, 0 if sample else 0x78)
        module.call("simpsons_ym2151_generate", place, output)
        found.append(struct.unpack_from("<i", module.M, output)[0])
    return found


def game_note(number, pitch):
    game = STATE["note"]
    module, voice = game.module, game.synths
    module.call("native_sound_reset", CHIP_RATE)
    patch = STATE["sound"][number:number + 25]
    place = module.new(bytes(patch))
    module.call("synth_instrument", 0, place)
    for operator, offset in enumerate((0, 2, 1, 3)):        # (the layer's order: M1, M2, C1, C2)
        module.call("synth_level", 0, offset, patch[2 + 6 * operator])
    module.call("synth_connection", 0, patch[0] | 0x40)
    module.call("synth_pitch", 0, STATE["sound"][0xE10 + (pitch >> 6)], (pitch & 63) << 2)
    module.call("synth_key_on", 0)
    mix, found = module.new(bytes(64)), []
    for sample in range(0, KEYED + RELEASED, 16):
        if sample == KEYED:
            module.call("synth_key_off", 0)
        module.M[mix:mix + 64] = bytes(64)
        module.call("synth_block", voice, mix)
        found += struct.unpack_from("<16i", module.M, mix)
    return found


def decibels(samples):
    return 10 * math.log10(sum(sample * sample for sample in samples) / len(samples) + 1)


def likeness(a, b):
    """The most two pieces are alike (1: the same), one up to 160 samples before or after the other"""
    best = 0
    middle = a[160:-160]
    power = math.sqrt(sum(x * x for x in middle))
    for shift in range(-160, 161):
        other = b[160 + shift:len(b) - 160 + shift]
        both = power * math.sqrt(sum(y * y for y in other))
        best = max(best, sum(map(int.__mul__, middle, other)) / both if both else 0)
    return best


def synth(numbers):
    """[(instrument, the most its loudness is off in dB, how alike the two waves are)]: a note on each, for 46 ms, and 18
    after it"""
    if "note" not in STATE:
        STATE["note"] = Game(STATE["assets"], alone=True)
    found = []
    for number in numbers:
        pitch = 0x900 + 0x40 * (number * 7 % 19)
        theirs, own = chip_note(number, pitch), game_note(number, pitch)
        off = 0
        for first in range(0, KEYED + RELEASED, 512):
            a, b = decibels(theirs[first:first + 512]), decibels(own[first:first + 512])
            if max(a, b) > 50:
                off = max(off, abs(a - b))
        found.append((number, off, likeness(theirs[1280:2560], own[1280:2560]), decibels(theirs[1280:2560])))
    return found


def instruments():
    """The places of every synthesizer instrument of the assets: the effects' and the drums', each a piece by itself of 25 bytes
    (a sampler's has 3), and the songs', which music_fm_patches lists"""
    pieces = [line.split() for line in
              (STATE["folder"] / "sound_data/layout.txt").read_text(encoding="ascii").splitlines()]
    (first, length), = [(int(piece[1], 16), int(piece[2])) for piece in pieces if piece[0] == "music_fm_patches"]
    sound = STATE["assets"].sound
    return sorted({int(piece[1], 16) for piece in pieces if piece[2:] == ["25", "patches"]}
                  | {sound[place] | sound[place + 1] << 8 for place in range(first, first + length, 2)})


# ---- what the game asks for ----

FUNCTION = re.compile(r"\n(?:static )?[a-z][\w *]*?(\w+)\([^;{}]*\)\n\{(.*?)\n\}", re.S)
TEST_TABLES = {"the sound test's effects": (0x5E739, 171), "the sound test's music": (0x5E88F, 49)}


def answered(command):
    """Whether a request is a sound of the engine's; one of the board's orders (F0-FF) is the port's (game_sound.c)"""
    sound, argument = command >> 8, command & 0xFF
    if sound == VOICED:
        return argument < 0x3C
    last = sound + (argument if sound != PLACED else 0)
    return all(each <= 0x38 or 0x40 <= each < 0xB0 or 0xC0 <= each < 0xF0 for each in range(sound, last + 1)) \
        or sound >= 0xF0


def asked_requests(rom):
    """{request: where} for every constant the program hands to its sound queue, by its number or its name (ram.h), and the
    sound test's lists; how many places have one, and the functions that work theirs out as they run"""
    text = (ROOT / "src" / "ram.h").read_text(encoding="utf-8")
    names = {name: int(value, 0) for name, value in re.findall(r"^\t([A-Z][A-Z0-9_]+) = (0x[0-9A-Fa-f]+|\d+)u?,?", text, re.M)}

    def number(written):
        found = re.fullmatch(r"(0x[0-9A-Fa-f]+|\d+)u?", written)
        return int(found.group(1), 0) if found else names.get(written)
    asked, others, places = {}, [], 0
    for path in sorted((ROOT / "src").rglob("*.c")):
        if path.parent.name in ("sound", "board"):
            continue
        for function in FUNCTION.finditer(path.read_text(encoding="utf-8")):
            body = function.group(2)
            for call in re.finditer(r"\b(queue_sound(?:_always|_unless_attract)?|player_play_voice)\((?:player, )?([^;]+)\);", body):
                written = [call.group(2)]
                if re.fullmatch(r"[a-z]\w*", written[0]):         # (a variable: every value the function gives it by then)
                    written = re.findall(rf"\b{written[0]} = ([^;]+);", body[:call.start()])
                values = [number(one) for one in written]
                if not values or None in values:
                    others.append(function.group(1))
                    continue
                places += 1
                for value in values:
                    for player in range(4 if call.group(1) == "player_play_voice" else 1):    # (each player's own, one after another)
                        asked.setdefault(value + player, f"{path.name}: {function.group(1)}")
    program = simpsons_rom.build_program(simpsons_rom.load_set(rom))
    for name, (place, count) in TEST_TABLES.items():
        for index in range(count):
            asked.setdefault(program[place + 2 * index] << 8 | program[place + 2 * index + 1], name)
    return asked, places, others


def requests():
    asked, places, others = asked_requests(STATE["rom"])
    if places < 300:                  # (the C writes them in a way this does not read: nothing would be checked)
        return "the game's requests", places, f"only {places} places of the C have a constant this can read"
    lost = [f"{command:04X} ({where})" for command, where in sorted(asked.items()) if not answered(command)]
    return f"the game's requests ({len(asked)} of them, {places} places; {len(others)} more work theirs out as they run)", \
        len(asked), "no sound for " + ", ".join(lost) if lost else None


# ---- all of it ----

def note(result):
    name, count, problem = result
    print(f"{'DIFFERENT' if problem else 'ok':9} {name}: " + (problem or str(count)), flush=True)
    return not problem


PARTS = ("songs", "effects", "pairs", "unasked", "time", "assets", "requests", "ports", "rate", "synth")
TIMED_PASSES = 6000


def main():
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[2])
    parser.add_argument("--jobs", type=int, default=6)
    parser.add_argument("--rom", default=str(ROOT / "rom"))
    parser.add_argument("--assets", default=str(ROOT / "assets"))
    parser.add_argument("--timed", default=str(ROOT / "build/sound_timed"))
    parser.add_argument("--game", default=str(ROOT / "src/sound"))
    parser.add_argument("--runtime", default=str(ROOT / "runtime/src"))
    parser.add_argument("--only", nargs="*", default=[])
    parser.add_argument("--big-endian", action="store_true")
    parser.add_argument("--quick", action="store_true")
    args = parser.parse_args()
    if not (Path(args.timed) / "sound.h").exists():
        raise SystemExit(f"{args.timed} has no C of the sound program: python tools/decompile_sound.py --timed --out {args.timed}")
    sys.stdout.reconfigure(line_buffering=True)
    parts = [each for each in args.only if each in PARTS] if args.only else PARTS
    began, tried, good, ran, passes = time.time(), 0, 0, set(), 0
    places = args.rom, args.assets, args.timed, args.game, args.runtime, args.big_endian
    with ProcessPoolExecutor(args.jobs, initializer=start, initargs=places) as pool:
        waiting = []
        limit = 5000 if args.quick else SONG_PASSES

        def ask(function, *arguments):
            waiting.append(pool.submit(work, function, *arguments))
        for each in args.only:
            if each not in PARTS:
                sound, _, argument = each.partition(":")
                sound, argument = int(sound, 16), int(argument or "0", 16)
                ask(*(song, sound, limit) if sound >= 0x80 else (effect, sound, argument))
        if "songs" in parts:
            for number in SONGS:
                ask(song, number, limit)
        alone = [(sound, 0) for sound in (*range(0x00, 0x39), *range(0x40, 0x7F))] \
            + [(VOICED, argument) for argument in range(0x3C)] + [(PLACED, place) for place in range(8)]
        if "effects" in parts:
            for each in alone:
                ask(effect, *each)
        if "requests" in parts:                 # (what the game asks for that is none of those by itself)
            for command in sorted(asked_requests(args.rom)[0]):
                sound, argument = command >> 8, command & 0xFF
                if (sound, argument) not in alone and sound not in SONGS:
                    ask(*(song, sound, limit) if 0x80 <= sound < 0xF0 else (effect, sound, argument))
        if "pairs" in parts:
            for name in SCENES:
                ask(scene, name)
            for seed in range(4 if args.quick else 16):
                ask(shuffled, seed)
        if "unasked" in parts:
            for kind in DRUMS:
                ask(drums, kind)
            ask(unasked)
        if "time" in parts:
            for number in SONGS:
                ask(tempo_of, number, 1500 if args.quick else TIMED_PASSES)
            ask(samples_apart)
        if "assets" in parts:
            ask(byte_order)
            ask(songs_bytes)
            ask(wrong_songs)
        for name, function in (("requests", requests), ("ports", ports), ("ports", samples_tried), ("ports", self_tests),
                               ("rate", rate)):
            if name in parts:
                ask(function)
        for each in waiting:
            result, functions = each.result()
            tried += 1
            good += note(result)
            ran.update(functions)
            if result[0].startswith(("song ", "effect ")) or result[0] in SCENES \
                    or result[0].startswith(("60 ", "the synthesizer's drums", "the sampled drums", "what nothing asks")):
                passes += result[1]
        if "synth" in parts:
            start(*places)
            numbers = instruments()
            shares = [numbers[index::args.jobs] for index in range(args.jobs)]
            found = sorted(each for share in pool.map(synth, shares) for each in share)
            heard = [each for each in found if each[3] > 50]
            loud = [each for each in heard if each[1] > 1.5]
            unlike = [each for each in heard if each[2] < 0.9]
            for number, off, like, _ in sorted(set(loud + unlike)):
                print(f"          instrument {number:05X}: {off:.1f} dB off, {like:.2f} alike", flush=True)
            tried += 1
            good += note((f"the synthesizer's {len(found)} instruments beside the YM2151 ({len(heard)} of them loud enough "
                          f"to compare: {len(heard) - len(loud)} within 1.5 dB, {len(heard) - len(unlike)} with a wave 0.9 "
                          "alike)", len(found), None if len(loud) + len(unlike) <= len(heard) // 10 else "too far"))
    functions = program_functions(Path(args.game))
    if passes:
        print(f"{passes} passes compared; {len(functions & ran)} of the game's {len(functions)} functions of the sound program ran")
        if args.quick or args.only:
            pass
        elif functions - ran:
            print("          not run: " + " ".join(sorted(functions - ran)))
    print(f"{good} of {tried} the same, {time.time() - began:.0f} s")
    return 0 if good == tried else 1


if __name__ == "__main__":
    sys.exit(main())
