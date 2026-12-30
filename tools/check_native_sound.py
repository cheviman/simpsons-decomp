"""
Name:        check_native_sound.py
Description: runs every song and every effect on the game's sound engine and on the original sound program, both in
             Python, and compares what each voice does, tick by tick
Version:     0.1.0
Created:     29-12-2026
Modified:    30-12-2026
Author:      Sebastian Toyos

Usage: python tools/check_native_sound.py [--jobs N] [--rom PATH] [--assets DIR] [--only PART ...] [--quick]
  --jobs N      processes at a time (6 by default)
  --rom         the ROM set (rom by default): the original program's data and samples
  --assets      the extracted assets (assets by default): the engine's
  --only        parts to run: songs, effects, pairs, assets, requests, ports, rate, synth (all of them by default), or
                a song or an effect by its number (81, 3F:05)
  --quick       10 seconds of each song in place of all of it

It needs no compiler: tools/c_model.py runs the C itself, src/sound/ on one side (the decompiled Z80 program, writing
the registers of a board that is only two arrays here) and runtime/src/sound_*.c and native_sound.c on the other.

  songs     every song from its first note until each of its tracks has come back to where it was (or ended)
  effects   every effect, alone, until it ends or for 8000 ticks
  pairs     requests over requests: effects over a song, over each other by their priority, the same one again, a song
            after another has faded, stops
  assets    the engine reads all it needs from the assets, the same on a big-endian computer; its songs' tempo from the
            MIDI files by the C that does it in the game (runtime/src/music.c)
  requests  every sound the game's program and its sound test can ask for is a song or an effect the engine has
  ports     the game's side of it (runtime/src/game_sound.c): the power-on test's questions and answers through the two
            ports, a song asked for, the samples a frame
  synth     notes of the synthesizer beside the reference's YM2151 (runtime/src/ym2151.c): the pitch, the loudness
  rate      the engine's own clock: its ticks a second, its samples' length

Compared each tick, for each voice: whether its key went on or off and in what order; for a synthesizer voice its
instrument (the 25 bytes' worth, from the YM2151's registers), pitch, volume, outputs and vibrato; for a sampled voice
its sample, pitch, volume, pan and whether it goes on. What this does not compare: the sound itself, but for 'synth'.
"""
import argparse
import math
import random
import re
import struct
import sys
import time
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "core"))
import asset_formats  # noqa: E402
import c_model  # noqa: E402
import simpsons_rom  # noqa: E402
import sound_assets  # noqa: E402
import sound_data_assets  # noqa: E402
import sound_music  # noqa: E402

SONGS = range(0x80, 0xB0)
VOICED, PLACED, FADE = 0x3F, 0x7F, 0xFD
EFFECT_TICKS = 8000
SONG_TICKS = 180000         # six minutes: the longest, A5 and A6, come back after five and a half
TICK_CLOCKS = 7168          # a pass of the original's idle loop, in clocks of 3.579545 MHz
FM, VOICES = 8, 12
CHANNELS = 0xF003           # the original's records, 50 bytes a voice

ENGINE = ("sound_synth", "sound_mixer", "sound_sequencer", "sound_scripts", "sound_bank", "native_sound")

# ---- the original: src/sound/ over a board of arrays ----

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
BUS = ("z80_read8", "z80_read16", "z80_write8", "z80_write16", "move_block", "sound_invalid_jump",
       "simpsons_sound_data_at", "simpsons_sound_record", "sound_reset", "check_rom")
CLOCK = {"z80_block", "z80_cycles", "interrupts_on", "interrupts_off", "interrupts_on_after_block", "z80_halt"}


def note_of(code, codes):
    """A key code's note in the driver's table (8 octaves of 12): its semitone"""
    return codes.index(code & 0x7F)


class Original:
    """The sound program, one pass at a time, and what its registers say each voice does"""

    def __init__(self, sound):
        self.sound = sound
        self.bank, self.tick = 0, 0
        self.ports = [0, 0, 0, 0]
        self.selected, self.fm, self.depth = 0, bytearray(256), 0
        self.pcm = bytearray(0x30)
        self.keyed = [False] * VOICES           # the YM2151's keys; the K053260's bits
        self.ends = [0] * VOICES                # the tick each sample ends at
        self.starts = [None] * VOICES           # the tick it started at
        self.events = []
        self.changed = set()                    # the YM2151's voices written since they were last compared
        program = c_model.Program(
            include=[ROOT / "runtime/include", ROOT / "src/sound"], unaligned=True, ignore=CLOCK,
            files={"simpsons/sound_board.h": BOARD_HEADER},
            host=dict(z80_read8=self.read, z80_read16=lambda at: self.read(at) | self.read(at + 1) << 8,
                      z80_write8=self.write, z80_write16=self.write_word, move_block=self.move,
                      sound_invalid_jump=self.invalid, simpsons_sound_data_at=lambda at: self.rom + self.place(at),
                      simpsons_sound_record=lambda at: self.rom + self.place(at), sound_reset=lambda: 0,
                      check_rom=lambda: 0))
        for path in sorted((ROOT / "src/sound").glob("*.c")):
            program.add(path)
        self.module = module = program.link()
        self.ram = module.address("simpsons_sound")
        self.rom = module.new(sound)
        # (the program's tables point into its own data)
        place = module.address("sound_tables")
        for entry in range(place, place + 12 * program.globals["sound_tables"].count, 12):
            address, pointer = struct.unpack_from("<II", module.M, entry + 4)
            struct.pack_into("<I", module.M, pointer, self.rom + address)
        module.call("sound_main")
        self.codes = list(sound[0xE10:0xE10 + 96])
        self.events.clear()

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
        if address == 0xFC29:
            return sum(1 << voice for voice in range(4) if self.playing(FM + voice))
        return 0

    def playing(self, voice):
        return self.keyed[voice] and self.tick < self.ends[voice]

    def write(self, address, value):
        if 0xF000 <= address < 0xF800:
            self.module.M[self.ram + address - 0xF000] = value
        elif address == 0xF800:
            self.selected = value
        elif address == 0xF801:
            self.fm[self.selected] = value
            self.changed.add(self.selected & 7)
            if self.selected == 0x19 and value & 0x80:
                self.depth = value & 0x7F       # (the pitch's; without the bit it is the tremolo's)
            if self.selected == 8:
                voice, on = value & 7, bool(value & 0x78)
                if on != self.keyed[voice]:
                    self.keyed[voice] = on
                    self.events.append((voice, on))
        elif address == 0xFE00:
            self.bank = value
        elif 0xFC00 <= address < 0xFC30:
            self.pcm[address - 0xFC00] = value
            if address == 0xFC28:
                self.keys(value)

    def keys(self, value):
        for voice in range(4):
            on = bool(value >> voice & 1)
            if on and not self.keyed[FM + voice]:
                pitch, length = struct.unpack_from("<HH", self.pcm, 8 + 8 * voice)
                count = length * (2 if self.pcm[0x2A] >> (4 + voice) & 1 else 1)
                self.starts[FM + voice] = self.tick
                self.ends[FM + voice] = self.tick + sample_ticks(count, pitch)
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

    def request(self, sound, argument):
        self.ports[0], self.ports[1] = sound, argument
        self.module.call("sound_command")

    def step(self):
        self.tick += 1
        self.module.call("sound_main_loop")

    def state(self, voice):
        if voice >= FM:
            if not self.playing(voice):
                return None
            at = 8 + 8 * (voice - FM)
            pitch, _, start, bank, volume = struct.unpack_from("<HHHBB", self.pcm, at)
            pan = self.pcm[0x2C + (voice - FM) // 2] >> 3 * ((voice - FM) & 1) & 7
            return self.starts[voice], start | bank << 16, pitch & 0xFFF, volume & 0x7F, pan
        fm = self.fm
        connection = fm[0x20 + voice]
        operators = []
        for operator in (0x00, 0x10, 0x08, 0x18):
            at = operator + voice
            operators.append((fm[0x40 + at] & 0x7F, fm[0x60 + at], fm[0x80 + at] & 0xDF, fm[0xA0 + at] & 0x1F,
                              fm[0xC0 + at] & 0xDF, fm[0xE0 + at]))
        return (note_of(fm[0x28 + voice], self.codes) * 64 + (fm[0x30 + voice] >> 2), connection & 0x3F,
                bool(connection & 0x40), tuple(operators), fm[0x38 + voice] >> 4)

    def vibrato(self):
        return self.fm[0x18], self.depth, self.fm[0x1B] & 3


def sample_ticks(count, pitch):
    """A sample's ticks, a whole number: the same one for the two sides"""
    return max(1, round(count * (0x1000 - (pitch & 0xFFF)) / TICK_CLOCKS))


# ---- the engine ----

class Assets:
    """What the engine asks the assets for, by the tools that build the ROM's data back from them"""

    def __init__(self, folder):
        self.sound = sound_data_assets.build(folder / "sound_data")
        self.samples = {}
        for line in (folder / "sounds/samples.txt").read_text(encoding="ascii").splitlines():
            if not line.startswith("bytes "):
                name, first, _, _ = line.split()
                self.samples[int(first, 16)] = folder / "sounds" / f"{name}.wav"


class Engine:
    """The game's sound engine, one tick at a time, and what each of its voices does"""

    def __init__(self, assets, ticks=None, big_endian=False, more=(), host=None):
        self.assets, self.ticks = assets, ticks or {}
        self.levels = {}
        self.program = program = c_model.Program(
            include=[ROOT / "runtime/include", ROOT / "runtime/src"], big_endian=big_endian,
            host=dict(game_assets_sound_at=self.sound_at, game_assets_sample_at=self.sample_at,
                      game_assets_song_tick=lambda header: self.ticks.get(header, 0), **(host or {})))
        for name in ENGINE:
            program.add(ROOT / f"runtime/src/{name}.c")
        for path in more:
            program.add(path)
        self.module = module = program.link()
        self.sound = module.new(bytes(assets.sound.get(place, 0) for place in range(0x28000)))
        self.tick = 0
        self.ends, self.starts = [0] * VOICES, [None] * VOICES
        self.on = [False] * VOICES
        self.sounding = [False] * VOICES
        self.events = []
        self.shape = 0
        problem = module.call("native_sound_load")
        if problem:
            raise SystemExit(f"the engine: {module.text(problem)}")
        self.voices = module.address("sound_voices")
        self.voice_size = module.type("sound_voice").size
        self.fields = {name: module.field("sound_voice", name) for name in (
            "work", "synth.instrument", "synth.pitch", "synth.volume", "synth.vibrato", "synth.heard",
            "synth.routing",
            "synth.cut", "sample.instrument", "sample.pitch", "sample.gain_left", "sample.gain_right",
            "sample.playing")}
        self.instruments = {}
        # a synthesizer voice up to its outputs: what 'state' says of it
        first, last = self.fields["synth.instrument"], self.fields["synth.cut"]
        self.shown = [slice(self.voices + voice * self.voice_size + first[0],
                            self.voices + voice * self.voice_size + last[0] + last[1]) for voice in range(FM)]
        pans = module.address("PANS__sound_mixer")
        self.pans = [tuple(module.get(pans + 8 * pan + 4 * side, (0, 4, True)) for side in range(2))
                     for pan in range(8)]
        self.track_fields = {name: module.field("music_track", name) for name in (
            "song", "place", "jump_turn", "loop_left", "loop_2_left", "part_left", "part_return")}
        self.tracks = module.address("sequencer_tracks")
        self.track_size = module.type("music_track").size
        for name, on in (("synth_key_on", True), ("synth_key_off", False), ("synth_cut", False)):
            module.hook(name, lambda inner, on=on: lambda voice: self.synth_key(inner, voice, on))
        module.hook("sample_key_on", lambda inner: lambda voice: self.sample_key(inner, voice))
        module.hook("synth_set_vibrato", lambda inner: lambda shape: self.set_vibrato(inner, shape))
        self.reset(48000)

    def sound_at(self, place):
        return self.sound + place if place in self.assets.sound else 0

    def sample_at(self, place, count):
        if place not in self.assets.samples:
            self.module.store(count, 0, 4)
            return 0
        if place not in self.levels:
            levels, _ = asset_formats.read_wav_unsigned(self.assets.samples[place])
            self.levels[place] = (self.module.new(bytes(level ^ 0x80 for level in levels)), len(levels))
        self.module.store(count, self.levels[place][1], 4)
        return self.levels[place][0]

    def reset(self, rate):
        self.module.call("native_sound_reset", rate)
        self.places = {levels: place for place, (levels, _) in self.levels.items()}

    def synth_key(self, inner, place, on):
        voice = (place - self.voices) // self.voice_size
        inner(place)
        if on != self.on[voice]:
            self.on[voice] = on
            self.events.append((voice, on))

    def sample_key(self, inner, place):
        voice = (place - self.voices) // self.voice_size
        held = self.module.field("sample_voice", "held")
        before = self.module.get(place, held)
        inner(place)
        if not before:
            _, _, count = self.sample_shape(self.get(voice, "sample.instrument"))[:3]
            self.starts[voice] = self.tick
            self.sounding[voice] = True
            self.ends[voice] = self.tick + sample_ticks(count, self.get(voice, "sample.pitch"))

    def set_vibrato(self, inner, shape):
        self.shape = shape
        inner(shape)

    def get(self, voice, name):
        offset, size, signed = self.fields[name]
        place = self.voices + voice * self.voice_size + offset
        return int.from_bytes(self.module.M[place:place + size], self.module.order, signed=signed)

    def request(self, sound, argument):
        self.module.call("native_sound_request", sound, argument)
        self.module.call("handle_request__native_sound")

    def step(self):
        self.tick += 1
        # the samples end by the same clock as the original's (their real one is checked by 'rate')
        for voice in range(FM, VOICES):
            if self.tick >= self.ends[voice] and self.sounding[voice]:
                self.sounding[voice] = False
                self.module.set(self.voices + voice * self.voice_size, self.fields["sample.playing"], 0)
        self.module.call("tick__native_sound")

    def sample_shape(self, place):
        if place not in self.instruments:
            get = lambda name: self.module.get(place, self.module.field("sample_instrument", name))  # noqa: E731
            self.instruments[place] = (get("levels"), get("level"), get("count"))
        return self.instruments[place]

    def synth_shape(self, place):
        if place not in self.instruments:
            get = lambda name: self.module.get(place, self.module.field("synth_instrument", name))  # noqa: E731
            operators = []
            for index in range(4):
                part = {name: get(f"operators[{index}].{name}") for name in (
                    "multiple", "detune", "above", "level", "sustain", "attack", "decay", "fade", "release",
                    "key_shift")}
                operators.append(part)
            self.instruments[place] = (get("feedback"), operators)
        return self.instruments[place]

    def state(self, voice):
        if voice >= FM:
            if not self.get(voice, "sample.playing"):
                return None
            levels, _, _ = self.sample_shape(self.get(voice, "sample.instrument"))
            return (self.starts[voice], self.places[levels] - 1, self.get(voice, "sample.pitch") & 0xFFF,
                    self.get(voice, "sample.gain_left"), self.get(voice, "sample.gain_right"))
        place = self.get(voice, "synth.instrument")
        if not place:
            return None
        return ((self.get(voice, "synth.pitch") & 0x1FFF) % 0x1800, self.get(voice, "synth.routing"), self.synth_shape(place), bool(self.get(voice, "synth.heard")),
                bool(self.get(voice, "synth.cut")), self.get(voice, "synth.volume"), self.get(voice, "synth.vibrato"))

    def track_state(self, voice):
        """A track's place and turns; None: it is over"""
        M, base, order = self.module.M, self.tracks + voice * self.track_size, self.module.order
        if not M[base + self.track_fields["song"][0]]:
            return None
        place, turn, loop, loop_2, part, back = (
            int.from_bytes(M[base + offset:base + offset + size], order)
            for offset, size, _ in list(self.track_fields.values())[1:])
        # (some songs are a part played 234 times over: 16 of them say as much)
        return place, turn, min(loop, 16), min(loop_2, 16), min(part, 16), back


CARRIERS = (0x8, 0x8, 0x8, 0x8, 0xA, 0xE, 0xE, 0xF)     # the operators heard, by the connection


def same_synth(original, engine):
    """What differs between a YM2151 channel's registers and a voice of the engine's; None: nothing"""
    pitch, connection, heard, operators, vibrato = original
    own_pitch, routing, (feedback, shapes), own_heard, own_cut, volume, own_vibrato = engine
    if pitch != own_pitch:
        return f"pitch {pitch:04X} / {own_pitch:04X}"
    if heard != own_heard:
        return f"heard {heard} / {own_heard}"
    if (connection & 7, connection >> 3) != (routing, feedback):
        return f"connection {connection:02X} / {routing}, {feedback}"
    if vibrato != own_vibrato:
        return f"vibrato {vibrato} / {own_vibrato}"
    if own_cut and any(each[5] != 0xFF for each in operators):
        return "cut, and the original's release is not at its fastest"
    for index, (bytes_, shape) in enumerate(zip(operators, shapes)):
        level = shape["level"] // 8
        if CARRIERS[routing] >> index & 1:
            level = min(level + volume, 0x7F)
        if not heard:
            # (a pan that takes a voice's outputs off may leave it another connection, and its levels as they were)
            level = bytes_[1]
        turned = (bytes_[0] & 0x0F, (bytes_[0] >> 4 & 3) * (-1 if bytes_[0] & 0x40 else 1), bytes_[1],
                  bytes_[2] >> 6, 2 * (bytes_[2] & 0x1F), 2 * bytes_[3], (0, 384, 500, 608)[bytes_[4] >> 6],
                  2 * (bytes_[4] & 0x1F))
        own = (shape["multiple"], shape["detune"], level, 3 - shape["key_shift"], shape["attack"], shape["decay"],
               shape["above"], shape["fade"])
        if not own_cut:
            sustain = bytes_[5] >> 4
            turned += (32 * (31 if sustain == 15 else sustain), 4 * (bytes_[5] & 15) + 2)
            own += (shape["sustain"], shape["release"])
        if turned != own:
            return f"operator {index + 1}: {turned} / {own}"
    return None


# ---- a run of the two ----

class Pair:
    def __init__(self, sound, assets):
        self.original, self.engine = Original(sound), Engine(assets)
        self.same = [None] * FM

    def quiet(self):
        """Both back to silence: every voice stopped, the time the same"""
        self.original.request(0x00, 0)
        self.engine.request(0x00, 0)
        # (the effects 'stop all' leaves: by their voices)
        module, engine = self.original.module, self.engine
        for voice in range(VOICES):
            module.call("stop_channel", CHANNELS + 0x50 * voice)
            engine.module.call("voice_stop", engine.voices + voice * engine.voice_size)
        self.original.events.clear()
        engine.events.clear()

    def run(self, ticks, requests=(), stop=None):
        """The two for some ticks, requests at theirs ((tick, sound, argument), before the tick after it): None, or the
        first difference"""
        original, engine = self.original, self.engine
        waiting = sorted(requests)
        compared = 0
        for tick in range(ticks):
            while waiting and waiting[0][0] == tick:
                _, sound, argument = waiting.pop(0)
                original.request(sound, argument)
                if sound == FADE:
                    engine.module.call("native_sound_fade_out")
                else:
                    engine.request(sound, argument)
            original.step()
            engine.step()
            compared += 1
            difference = self.difference()
            if difference:
                return compared, f"tick {tick}: {difference}"
            if stop and stop(tick):
                break
        return compared, None

    def difference(self):
        original, engine = self.original, self.engine
        if original.events or engine.events:
            if sorted(original.events, key=lambda event: event[0]) != sorted(engine.events, key=lambda event: event[0]):
                return f"keys {original.events} / {engine.events}"
            original.events.clear()
            engine.events.clear()
        for voice in range(FM):
            # (only what has changed on either side since it was found the same)
            shown = engine.module.M[engine.shown[voice]]
            if voice not in original.changed and shown == self.same[voice]:
                continue
            original.changed.discard(voice)
            self.same[voice] = shown
            own = engine.state(voice)
            if own is None:
                continue
            problem = same_synth(original.state(voice), own)
            if problem:
                return f"voice {voice}: {problem}"
        for voice in range(FM, VOICES):
            theirs, own = original.state(voice), engine.state(voice)
            if theirs:
                # the volume on each side, by the engine's own pans
                left, right = engine.pans[theirs[4]]
                theirs = (*theirs[:3], theirs[3] * left, theirs[3] * right)
            if theirs != own:
                return f"voice {voice}: {theirs} / {own}"
        if engine.shape:
            get = lambda name: engine.module.get(engine.shape, engine.module.field("vibrato_shape", name))  # noqa
            own = (get("rate"), get("depth"), 1 if get("square") else 2)
            if original.vibrato() != own:
                return f"vibrato {original.vibrato()} / {own}"
        return None


# ---- the parts ----

STATE = {}


def start(rom, assets):
    """A process's own: the ROM's sound data, the assets, the pair"""
    STATE["sound"] = simpsons_rom.build_sound(simpsons_rom.load_set(Path(rom)))
    STATE["assets"] = Assets(Path(assets))
    STATE["rom"], STATE["folder"] = Path(rom), Path(assets)


def pair():
    if "pair" not in STATE:
        STATE["pair"] = Pair(STATE["sound"], STATE["assets"])
    return STATE["pair"]


def song(number, limit):
    """The song until every track has come back to a step it had played with the same turns to go, or ended"""
    both = pair()
    both.quiet()
    seen, back = [set() for _ in range(VOICES)], [False] * VOICES
    last = [()] * VOICES

    def ended(tick):
        # (a track is read one tick in 8)
        for voice in range((tick + 1) & 7, VOICES, 8):
            if back[voice]:
                continue
            state = both.engine.track_state(voice)
            if state == last[voice]:
                continue
            last[voice] = state
            if state is None or state in seen[voice]:
                back[voice] = True
            else:
                seen[voice].add(state)
        return all(back) and tick > 64
    ticks, problem = both.run(limit, [(0, number, 0)], ended)
    if problem:
        del STATE["pair"]
    elif limit >= SONG_TICKS and not all(back):
        problem = f"{back.count(False)} tracks never came back"
    return f"song {number:02X}", ticks, problem


def effect(sound, argument):
    both = pair()
    both.quiet()
    quiet = [0]

    def ended(tick):
        # (no voice of anybody's for a while; a few effects have no end)
        busy = any(both.engine.get(voice, "sample.playing") or both.engine.on[voice] or both.engine.get(voice, "work")
                   for voice in range(VOICES))
        quiet[0] = 0 if busy else quiet[0] + 1
        return quiet[0] > 32
    ticks, problem = both.run(EFFECT_TICKS, [(0, sound, argument)], ended)
    if problem:
        del STATE["pair"]
    return f"effect {sound:02X}" + (f":{argument:02X}" if sound in (VOICED, PLACED) else ""), ticks, problem


# requests over requests, at their ticks: what the game does all the time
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
}


def scene(name, ticks=6000):
    both = pair()
    both.quiet()
    ticks, problem = both.run(ticks, SCENES[name])
    if problem:
        del STATE["pair"]
    return name, ticks, problem


def shuffled(seed, ticks=6000):
    """A song and 60 requests at random over it"""
    chance = random.Random(seed)
    requests = [(0, chance.choice(SONGS), 0)]
    for _ in range(60):
        sound = chance.choice([*range(0x01, 0x39), *[VOICED] * 40, *range(0x40, 0x7F), *[PLACED] * 6,
                               *range(0x80, 0xF0, 9), 0x00, FADE])
        argument = chance.randrange(0x3C) if sound == VOICED else chance.randrange(8) if sound == PLACED else \
            chance.choice((0, 0, 0, 1, 2)) if sound < 0x39 else 0
        requests.append((chance.randrange(1, ticks), sound, argument))
    both = pair()
    both.quiet()
    ticks, problem = both.run(ticks, requests)
    if problem:
        del STATE["pair"]
    return f"60 requests at random ({seed})", ticks, problem


# ---- the engine by itself ----

def u32(module, name):
    place = module.address(name)
    return int.from_bytes(module.M[place:place + 4], module.order)


def byte_order():
    """The same requests on a little-endian and on a big-endian computer: the same state, the same samples"""
    said = []
    for big_endian in (False, True):
        engine = Engine(STATE["assets"], big_endian=big_endian)
        module, found = engine.module, []
        output = module.new(bytes(4 * 1024))
        for sound, argument in ((0x81, 0), (0x05, 0), (VOICED, 9), (PLACED, 3)):
            module.call("native_sound_request", sound, argument)
            for _ in range(12):
                module.call("native_sound_render", output, 1024)
                found.append(struct.unpack_from((">" if big_endian else "<") + "2048h", module.M, output))
                found.append(module.call("native_sound_state_hash"))
        said.append(found)
    problem = None if said[0] == said[1] else "a big-endian computer plays something else"
    if not problem and not any(any(each) for each in said[0] if isinstance(each, tuple)):
        problem = "nothing sounds"
    return "the byte order (1 second of a song and three effects)", 48 * 1024, problem


def midi_ticks(folder, names):
    """{song header: (its tick by the MIDI file's tempo events, in ns; the most it is off the file's own time, in ms)}"""
    found = {}
    for name in names:
        division, tracks = sound_music.parse((folder / f"{name}.mid").read_bytes(), name)
        tempos, own, header, ends = [], [], None, []
        for track in tracks:
            changes, end, played = [(0, 1)], 0, False
            for tick, kind, value in track:
                if kind != "meta":
                    continue
                type_, data = value
                if type_ == 0x51:
                    tempos.append((tick, int.from_bytes(data, "big")))
                elif type_ == 0x7F and data[:1] == b"}":
                    if data[1:2] == b"N":
                        header = data[2:].split(b"\0")[0].decode("ascii")
                    elif data[1:3] == b"C\xE1":
                        changes.append((tick, data[3]))
                    played, end = played or data[1:2] == b"C", max(end, tick)
            if played:
                own.append(changes)
                ends.append(end)
        last = max(ends, default=0)
        stretches = []
        for index, (first, quarter) in enumerate(tempos):
            until = tempos[index + 1][0] if index + 1 < len(tempos) else last
            playing = [[tempo for tick, tempo in changes if tick <= first][-1]
                       for changes, end in zip(own, ends) if end > first]
            if until <= first or not playing:
                continue
            tempo = max(playing, key=lambda each: (playing.count(each), -playing.index(each)))
            stretches.append((quarter * 1000 * (until - first) / division,
                              (until - first) * 768 / division * 8 / tempo))
        if stretches:
            tick = sum(time_ for time_, _ in stretches) / sum(passes for _, passes in stretches)
            off, most = 0, 0
            for time_, passes in stretches:
                off += passes * tick - time_
                most = max(most, abs(off))
            found[header] = tick, most / 1e6
    return found


def tempo():
    """runtime/src/music.c over the songs' MIDI files: the music's bytes, and each song's tick"""
    folder = STATE["folder"] / "sound_data"
    pieces = {}
    for line in (folder / "layout.txt").read_text(encoding="ascii").splitlines():
        name, place, length, _ = line.split()
        pieces[name] = int(place, 16), int(length)
    ticks = {}

    def place_of(host, name, place):
        text, _, offset = module.text(name).partition("+")
        if text not in pieces:
            return 0
        module.store(place, pieces[text][0] + int(offset or "0", 16), 4)
        return 1

    def tick_of(host, header, ns):
        ticks[header] = ns
        return 1

    program = c_model.Program(include=[ROOT / "runtime/include", ROOT / "runtime/src"], host=dict(
        place_of=place_of, tick_of=tick_of, name_of=lambda host, place, text, size: module.store(text, 0, 1)))
    program.add(ROOT / "runtime/src/music.c")
    module = program.link(1 << 27)          # (nothing it frees comes back)
    sound = STATE["assets"].sound
    word = lambda place: sound[place] | sound[place + 1] << 8  # noqa: E731
    lengths = [0x10000 - word(pieces["note_lengths"][0] + 2 * index) for index in range(14)]
    turns = [word(pieces["music_pcm_transpositions"][0] + 2 * index) for index in range(28)]
    places = module.new(bytes(module.type("music_places").size))
    for name, value in (("place_of", module.function_places["place_of"]), ("name_of", module.function_places["name_of"]),
                        ("tick_of", module.function_places["tick_of"]), ("lengths", module.new(struct.pack("<14I", *lengths))),
                        ("length_count", 14), ("transposition_count", 28),
                        ("transpositions", module.new(struct.pack("<28i", *[(each ^ 0x8000) - 0x8000 for each in turns])))):
        module.set(places, module.field("music_places", name), value)
    image, given = module.new(bytes(0x28000)), module.new(bytes(0x28000))
    problem = module.call("music_read", module.new(str(folder / "music").encode() + b"\0"), places, image, given)
    if problem:
        return "the songs' tempo", 0, module.text(problem)
    wrong = sum(1 for place in range(0x28000) if module.M[given + place] and module.M[image + place] != STATE["sound"][place])
    if wrong:
        return "the songs' tempo", 0, f"{wrong} bytes of the music are not the ROM's"
    names = [line.split()[0] for line in (folder / "music/music.txt").read_text(encoding="ascii").splitlines()
             if line.strip() and not line.startswith("#")]
    expected = midi_ticks(folder / "music", names)
    most = 0
    for header, (tick, off) in expected.items():
        text, _, offset = header.partition("+")
        place = pieces[text][0] + int(offset or "0", 16)
        if abs(ticks.get(place, 0) - tick) > 5:
            return "the songs' tempo", len(ticks), f"{header}: {ticks.get(place)} ns a tick, its file says {tick:.0f}"
        most = max(most, off)
    if len(ticks) != len(expected):
        return "the songs' tempo", len(ticks), f"{len(ticks)} songs with a tempo, {len(expected)} files"
    return f"the songs' tempo ({min(ticks.values())} to {max(ticks.values())} ns a tick; at most {most:.0f} ms off a " \
        "file's own time)", len(ticks), None


def rate():
    """The engine's clock: its ticks a second and its samples' length, at three rates"""
    for each in (22050, 44100, 48000):
        engine = Engine(STATE["assets"], ticks={}) if "engine" not in STATE else STATE["engine"]
        STATE["engine"], module = engine, engine.module
        engine.reset(each)
        output = module.new(bytes(4 * each))
        ticks = [0]
        module.space["f_tick__native_sound"] = counted(module.space["f_tick__native_sound"], ticks)
        module.call("native_sound_render", output, each)
        module.space["f_tick__native_sound"] = module.space["f_tick__native_sound"].inner
        if abs(ticks[0] - 1e9 / 2002470) > 1.5:
            return "the engine's clock", 0, f"{ticks[0]} ticks a second at {each}"
        # a sample to its end: its levels by its pitch
        engine.request(0x44, 0)
        module.call("tick__native_sound")
        voice = next(voice for voice in range(FM, VOICES) if engine.get(voice, "sample.playing"))
        _, _, count = engine.sample_shape(engine.get(voice, "sample.instrument"))
        lasts = count * (0x1000 - (engine.get(voice, "sample.pitch") & 0xFFF)) / 3579545 * each
        place, silent = engine.voices + voice * engine.voice_size + module.field("sound_voice", "sample")[0], 0
        mix = module.new(bytes(64))
        while engine.get(voice, "sample.playing"):
            module.call("sample_block", place, mix, mix)
            silent += 16
        if abs(silent - lasts) > 18:
            return "the engine's clock", 0, f"a sample of {lasts:.0f} lasts {silent} at {each}"
    return "the engine's clock (22050, 44100 and 48000 samples a second)", 3, None


def counted(inner, count):
    def outer():
        count[0] += 1
        inner()
    outer.inner = inner
    return outer


POWER_ON = ((0xF1, 0x81), (0xF3, 0x83), (0xF2, 0x82), (0xF0, 0x80), (0xFE, 0x88), (0xF5, 0x85), (0xF4, 0x84), (0xF7, 0x87),
            (0xF6, 0x86))
GOOD_CHIPS = (0x00, 0x07, 0x2E, 0x30, 0xFE, 0x93, 0xAB, 0xA5, 0xA5)
POLL, FRAME, BOARD_CLOCK = 1024, 50688, 3000000


def ports():
    """What the program does with its ports, on game_sound.c and scaffold_sound.c: asks, waits for the argument to come back, reads the answer"""
    name = "the program's sound ports"
    engine = Engine(STATE["assets"], more=(ROOT / "runtime/src/game_sound.c", ROOT / "runtime/src/scaffold_sound.c"))
    module = engine.module
    module.call("scaffold_sound_reset", 48000, 0)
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
    # the same answers from the original (the others are of sums the board of arrays has no chips to add up)
    original = Original(STATE["sound"])
    for (command, argument), good in [each for each in zip(POWER_ON, GOOD_CHIPS) if each[0][0] in (0xF0, 0xF1)]:
        original.request(command, argument)
        if tuple(original.pcm[2:4]) != (good, argument):
            return name, 0, f"the original answers {command:02X} with {original.pcm[2]:02X}"
    count = module.new(bytes(4))
    module.call("game_sound_end_frame", now, count)
    order(0x81, 0)
    total, loudest = 0, 0
    first = now
    for _ in range(60):
        now += FRAME
        samples = module.call("game_sound_end_frame", now, count)
        length = int.from_bytes(module.M[count:count + 4], module.order)
        total += length
        loudest = max(loudest, max(map(abs, struct.unpack_from(f"<{2 * length}h", module.M, samples))))
    if abs(total - (now - first) * 48000 / BOARD_CLOCK) > 1 or not loudest or not module.call("native_sound_playing", 0x81, 0):
        return name, total, f"{total} samples in 60 frames, the loudest {loudest}"
    order(0xFF, 0)
    now += FRAME
    module.call("game_sound_catch_up", now)
    if module.call("native_sound_song"):
        return name, total, "the order to reset leaves the song"
    return f"{name} (the first answer after {waits[0]} polls)", total, None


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


def engine_note(number, pitch):
    engine = STATE["engine"]
    module, voice = engine.module, engine.voices
    engine.reset(CHIP_RATE)
    module.call("voice_set_synth", voice, module.call("bank_synth", number))
    module.call("voice_set_pan", voice, 1)
    module.call("voice_set_pitch", voice, pitch)
    module.call("voice_key_on", voice)
    mix, found = module.new(bytes(64)), []
    for sample in range(0, KEYED + RELEASED, 16):
        if sample == KEYED:
            module.call("voice_key_off", voice)
        module.M[mix:mix + 64] = bytes(64)
        module.call("synth_block", voice + module.field("sound_voice", "synth")[0], mix)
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
    if "engine" not in STATE:
        STATE["engine"] = Engine(STATE["assets"])
    found = []
    for number in numbers:
        pitch = 0x900 + 0x40 * (number * 7 % 19)
        theirs, own = chip_note(number, pitch), engine_note(number, pitch)
        off = 0
        for first in range(0, KEYED + RELEASED, 512):
            a, b = decibels(theirs[first:first + 512]), decibels(own[first:first + 512])
            if max(a, b) > 50:
                off = max(off, abs(a - b))
        found.append((number, off, likeness(theirs[1280:2560], own[1280:2560]), decibels(theirs[1280:2560])))
    return found


def instruments():
    """The numbers of every synthesizer instrument the effects and the songs name"""
    module = STATE["engine"].module
    size, first = module.type("numbered_synth").size, u32(module, "g_synths__sound_bank")
    return [int.from_bytes(module.M[place:place + 2], module.order)
            for place in range(first, first + size * u32(module, "g_synth_count__sound_bank"), size)]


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


def requests():
    """Every constant the program hands to its sound queue, by its number or its name (ram.h), and the sound test's lists"""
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
    if places < 300:                  # (the C writes them in a way this does not read: nothing would be checked)
        return "the game's requests", places, f"only {places} places of the C have a constant this can read"
    program = simpsons_rom.build_program(simpsons_rom.load_set(STATE["rom"]))
    for name, (place, count) in TEST_TABLES.items():
        for index in range(count):
            asked.setdefault(program[place + 2 * index] << 8 | program[place + 2 * index + 1], name)
    lost = [f"{command:04X} ({where})" for command, where in sorted(asked.items()) if not answered(command)]
    return f"the game's requests ({len(asked)} of them, {places} places; {len(others)} more work theirs out as they run)", \
        len(asked), "no sound for " + ", ".join(lost) if lost else None


# ---- all of it ----

def note(result):
    name, count, problem = result
    print(f"{'DIFFERENT' if problem else 'ok':9} {name}: " + (problem or str(count)), flush=True)
    return not problem


PARTS = ("songs", "effects", "pairs", "assets", "requests", "ports", "rate", "synth")


def main():
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[2])
    parser.add_argument("--jobs", type=int, default=6)
    parser.add_argument("--rom", default=str(ROOT / "rom"))
    parser.add_argument("--assets", default=str(ROOT / "assets"))
    parser.add_argument("--only", nargs="*", default=[])
    parser.add_argument("--quick", action="store_true")
    args = parser.parse_args()
    sys.stdout.reconfigure(line_buffering=True)
    parts = [each for each in args.only if each in PARTS] if args.only else PARTS
    began, tried, good = time.time(), 0, 0
    with ProcessPoolExecutor(args.jobs, initializer=start, initargs=(args.rom, args.assets)) as pool:
        waiting = []
        limit = 5000 if args.quick else SONG_TICKS
        for each in args.only:
            if each not in PARTS:
                sound, _, argument = each.partition(":")
                sound, argument = int(sound, 16), int(argument or "0", 16)
                waiting.append(pool.submit(song, sound, limit) if sound >= 0x80 else pool.submit(effect, sound, argument))
        if "songs" in parts:
            waiting += [pool.submit(song, number, limit) for number in SONGS]
        if "effects" in parts:
            waiting += [pool.submit(effect, sound, 0) for sound in range(0x01, 0x39)]
            waiting += [pool.submit(effect, VOICED, argument) for argument in range(0x3C)]
            waiting += [pool.submit(effect, sound, 0) for sound in range(0x40, 0x7F)]
            waiting += [pool.submit(effect, PLACED, place) for place in range(8)]
        if "pairs" in parts:
            waiting += [pool.submit(scene, name) for name in SCENES]
            waiting += [pool.submit(shuffled, seed) for seed in range(4 if args.quick else 16)]
        if "assets" in parts:
            waiting += [pool.submit(byte_order), pool.submit(tempo)]
        if "requests" in parts:
            waiting.append(pool.submit(requests))
        if "ports" in parts:
            waiting.append(pool.submit(ports))
        if "rate" in parts:
            waiting.append(pool.submit(rate))
        for each in waiting:
            tried += 1
            good += note(each.result())
        if "synth" in parts:
            start(args.rom, args.assets)
            STATE["engine"] = Engine(STATE["assets"])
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
    print(f"{good} of {tried} the same, {time.time() - began:.0f} s")
    return int(good != tried)
    return 0 if good == tried else 1


if __name__ == "__main__":
    sys.exit(main())
