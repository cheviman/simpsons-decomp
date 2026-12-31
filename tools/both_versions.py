"""The two versions of the game's C in tools/c_model.py: the verified one (main's 9053c56c, on the model of the arcade's board) and
this checkout's, with the same state put in both and what each leaves in the same form"""
import builtins, ctypes, hashlib, marshal, os, pickle, re, struct, sys, threading, time
from pathlib import Path
import c_model, simpsons_rom

ROOT = Path(__file__).resolve().parent.parent
KEEP = ROOT / "build/against"


class FrameEnds(Exception):
    """The program waits for its next frame"""


class TooLong(Exception):
    """A loop that does not end by itself"""


# ---- the model, with the C's lines beside the Python it makes ----

_emit = c_model.File.emit


def emit(self, line):
    if "#" not in line and self.at:
        line += f"  #={self.tokens[self.at - 1].where.rsplit(':', 1)[1]}"
    _emit(self, line)


c_model.File.emit = emit
_body = c_model.File.function_body


def function_body(self, name, type_, names, token):
    """(the parameters' names, and the line of the C each function starts at)"""
    self.program.__dict__.setdefault("heads", {})[self.mangled(name)] = (list(names), int(token.where.rsplit(":", 1)[1]))
    _body(self, name, type_, names, token)


c_model.File.function_body = function_body


def compiled(source, where, kind):
    path = KEEP / (hashlib.sha1(source.encode()).hexdigest()[:20] + ".code")
    if path.exists():
        return marshal.loads(path.read_bytes())
    code = builtins.compile(source, where, kind)
    path.write_bytes(marshal.dumps(code))
    return code


c_model.compile = compiled


def program_of(name, sources, watched, host, **options):
    files = [Path(p) for p in sources]
    stamp = hashlib.sha1(repr([sorted(options.items(), key=str), sorted(host), Path(c_model.__file__).stat().st_mtime_ns]
        + [(str(p), hashlib.sha1(p.read_bytes()).hexdigest()) for p in files + sorted(watched)]).encode()).hexdigest()
    path = KEEP / f"{name}.pickle"
    if path.exists():
        with open(path, "rb") as f:
            if pickle.load(f) == stamp:
                program = pickle.load(f)
                program.host = host
                return program
    program = c_model.Program(host=host, **options)
    for p in files:
        program.add(p)
    program.host = {}
    with open(path, "wb") as f:
        pickle.dump(stamp, f)
        pickle.dump(program, f)
    program.host = host
    return program


def together(paths, to):
    """The game's C in one file, its headers read once; where each file's functions are is found again by their names"""
    heads, bodies = [], []
    for path in paths:
        text = path.read_text(encoding="utf-8")
        for line in re.findall(r"^#include .*$", text, re.M):
            if line not in heads:
                heads.append(line)
        bodies.append(re.sub(r"^#include .*$", "", text, flags=re.M))
    write(to, "\n".join(heads + bodies))
    return to


def write(path, text):
    path.parent.mkdir(parents=True, exist_ok=True)
    if not path.exists() or path.read_text(encoding="utf-8") != text:
        path.write_text(text, encoding="utf-8", newline="\n")
    return path


def renamed(path, folder, prefix):
    """A file of the runtime, whose trace aid reads the environment, which the model has not"""
    text = path.read_text(encoding="utf-8")
    if "static void trace_to_file" in text:
        a, b = text.index("static void trace_to_file"), text.index("void game_trace(uint32_t place)")
        text = text[:a] + "static void trace_to_file(char kind, uint32_t place)\n{\n\t(void)kind; (void)place;\n}\n\n" + text[b:]
    return write(folder / (prefix + path.name), text)


def pieces():
    """Each piece of the program's data: {name: (its place, how many bytes)}. assets/data/layout.txt says how many, and the places are in build/data_places.txt,
    which tools/extract_assets.py leaves there; an older layout.txt says both"""
    lines = [line.split() for line in (ROOT / "assets/data/layout.txt").read_text(encoding="utf-8").splitlines() if line and line[0] not in "#-"]
    if all(len(w) >= 3 and len(w[1]) == 6 and w[2].isdigit() for w in lines):
        return {w[0]: (int(w[1], 16), int(w[2])) for w in lines}
    places = ROOT / "build/data_places.txt"
    if not places.exists():
        raise SystemExit(f"{places} is not there: tools/extract_assets.py writes it")
    where = {name: int(place, 16) for name, place in map(str.split, places.read_text(encoding="utf-8").splitlines())}
    if lost := [w[0] for w in lines if w[0] not in where]:
        raise SystemExit(f"{places} is of other assets than assets/data: it has not {lost[0]} and {len(lost) - 1} more")
    return {w[0]: (where[w[0]], int(w[1])) for w in lines}


def data_places():
    """The bytes of the program the assets give: the rest is its code, which the game stops at when it reads it"""
    held = bytearray(0x80000)
    for place, size in pieces().values():
        held[place:place + size] = b"\1" * size
    return held


class Side:
    """What both versions have: calls, a stop for the loops that do not end, the lines that ran"""

    def start(self, program, memory=1 << 25):
        self.m = program.link(memory)
        self.M, self.space = self.m.M, self.m.space
        self.said = []
        self.space["f_fprintf"] = self.heard_error
        self.top = self.m.stack[0]
        self.missed = []
        side = self

        class Cases(dict):
            """A switch's cases: the values it was given that none of them is"""
            __slots__ = ("name",)

            def get(self, key, default):
                found = dict.get(self, key)
                if found is None:
                    side.missed.append((self.name, key, default))
                    return default
                return found
        for name, value in list(self.space.items()):
            if name.startswith("K_") and type(value) is dict:
                self.space[name] = table = Cases(value)
                table.name = name

    def heard_error(self, file, form, *arguments):
        place = self.m.malloc(1024)
        self.m.snprintf(place, 1024, form, *arguments)
        self.said.append(self.m.text(place).strip())
        self.m.heap = place
        return 0

    def find(self, name):
        """A function's name in the model (a static one has its file's after it)"""
        if f"f_{name}" in self.space:
            return name
        return next((n[2:] for n in self.space if n.startswith(f"f_{name}__")), None)

    def call(self, name, *given):
        return self.space[f"f_{self.find(name)}"](*given)

    def put(self, name, data):
        a = self.m.address(name)
        self.M[a:a + len(data)] = data

    def spans(self, big, left):
        """The places of the variables a run may change: all but the ones left out by their names"""
        P = self.m.program
        order = sorted((place, name) for name, place in P.places.items())
        ends = [place for place, _ in order[1:]] + [P.next_place]
        out = []
        for (place, name), end in zip(order, ends):
            if end - place >= big or left(name):
                continue
            if out and out[-1][1] == place:
                out[-1][1] = end
            else:
                out.append([place, end])
        return out

    def keep(self):
        return [bytes(self.M[a:b]) for a, b in self.changing]

    def back(self, kept):
        for (a, b), data in zip(self.changing, kept):
            self.M[a:b] = data
        self.m.stack[0] = self.top


HEADS = '#include <stdint.h>\n'


class Verified(Side):
    """Main's C, on the arcade's board as it modelled it"""

    def __init__(self, folder, data, held):
        O = Path(folder)
        work = self.work = KEEP / "verified_c"
        self.asked = []
        self.held = held
        quiet = ("simpsons_sound_init", "simpsons_sound_mix", "simpsons_sound_mix_rate", "simpsons_sound_samples_hash",
                 "simpsons_sound_state_hash", "game_assets_load_into", "simpsons_video_vblank_start", "simpsons_video_reset",
                 "simpsons_sound_end_frame")
        host = {n: (lambda *a: 0) for n in quiet}
        host.update(heard=self.heard, port_frame=self.frame, simpsons_video_vblank_end=self.shown_now,
                    game_assets_program_at=lambda place: self.program + place if place < 0x80000 and held[place] else 0)
        extra = write(work / "extra.c", VERIFIED_EXTRA + main_loop_of(O / "src/system/boot.c"))
        sources = [renamed(O / f"runtime/src/{n}.c", work, "rt_") for n in ("machine", "game_program", "konami_ops", "board_game",
                   "game")] + [extra]
        sources.append(together([p for p in sorted((O / "src").rglob("*.c")) if p.parent.name != "sound"], work / "all.c"))
        self.start(program_of("verified", sources, list(O.rglob("*.h")), host,
                   include=[O / "runtime/include", O / "runtime/src", O / "src"], unaligned=True))
        m = self.m
        self.program = m.new(data["program"])
        self.put("game_tiles", data["tiles"]); self.put("game_sprites", data["sprites"]); self.put("game_eeprom", data["eeprom"])
        self.b = m.address("simpsons_board")
        self.f = {}
        self.fields = lambda name: self.f.get(name) or self.f.setdefault(name, m.field("simpsons_machine", name)[:2])
        self.changing = self.spans(0x40000, lambda name: name in ("game_tiles", "game_sprites"))
        o, n = self.fields("work_ram")
        self.ram = self.b + o
        self.on_frame = None
        self.faster_shadows()

    def faster_shadows(self):
        """(the board looks through its copies of the ports' bytes at every read: here first whether any byte of them changed)"""
        m, M = self.m, self.M
        real, base, pending = self.space["f_settle__rt_machine"], m.address("shadows__rt_machine"), m.address("simpsons_shadow_pending")

        copying = [False]

        def settle(retire):
            if copying[0] or not M[pending]:
                return 0
            if not retire:
                for at in range(base, base + 8 * 524, 524):
                    if M[at + 520] and M[at:at + 256] != M[at + 256:at + 512]:
                        return real(retire)
                return 0
            return real(retire)
        self.space["f_settle__rt_machine"] = settle
        shadow = self.space["f_simpsons_shadow_at"]

        def shadow_at(address, size):
            # (... and once for a structure, not at each of its bytes: nothing writes while it is copied)
            settle(0)
            copying[0] = True
            try:
                return shadow(address, size)
            finally:
                copying[0] = False
        self.space["f_simpsons_shadow_at"] = shadow_at

    def heard(self, high, low):
        self.asked.append((high, low))
        return 0

    def frame(self):
        if self.on_frame is None:
            raise FrameEnds
        self.on_frame()
        return 0

    def shown_now(self, frame):
        return 0

    def at(self, name):
        o, n = self.fields(name)
        return bytes(self.M[self.b + o:self.b + o + n])

    def value(self, name):
        return int.from_bytes(self.at(name), "little")

    def set(self, name, data):
        o = self.fields(name)[0]
        self.M[self.b + o:self.b + o + len(data)] = bytes(data)

    def controls(self, coins, test, players):
        self.set("coins", [coins]); self.set("test", [test]); self.set("players", players)

    def poke(self, address, value):
        if address >= 0x4000:
            self.M[self.ram + 0x5FFF - address] = value
        else:
            self.call("simpsons_write", address, value)

    def byte(self, address):
        if address >= 0x4000:
            return self.M[self.ram + 0x5FFF - address]
        return self.M[self.b + self.fields("tile_ram")[0] + address]    # (the tiles' memory, with the variables at 1840)

    def pointer(self, address, size):
        return self.call("simpsons_work_ram_at", address, size)

    def settle(self):
        self.space["f_settle__rt_machine"](1)

    def image(self):
        """The state between two frames: the board, and what the program keeps out of it"""
        size = self.m.type("simpsons_machine").size
        return bytes(self.M[self.b:self.b + size]), {n: bytes(self.M[(a := self.m.address(n)):a + 4]) for n in self.APART}

    APART = ("leftover_y", "mask__rt_game_program", "checked__extra")

    clean = None

    def set_image(self, image):
        # (a run stopped half way leaves the program's own variables half way too)
        if self.clean:
            self.back(self.clean)
        board, apart = image
        # (the pointers are this program's)
        o, n = self.fields("program_at")
        kept = {name: self.at(name) for name in ("sound_sync", "sound_irq", "sound_chip_read", "sound_chip_write", "sound_nmi_arm", "now",
                                                  "write_watch", "program_at")}
        self.M[self.b:self.b + len(board)] = board
        for name, value in kept.items():
            self.set(name, value)
        for name, value in apart.items():
            self.M[(a := self.m.address(name)):a + 4] = value
        a = self.m.address("shadows__rt_machine")
        self.M[a:a + 8 * 524] = bytes(8 * 524)
        self.M[self.m.address("simpsons_shadow_pending")] = 0

    def work_ram(self):
        """4000-5FFF, the last byte first"""
        return self.M[self.ram:self.ram + 0x2000]

    # what is not the work RAM, in the form both sides give it
    VIDEO = ("extra_ram", "palette", "tile_ram", "sprite_ram", "object_ram", "sprite_registers", "priority", "scroll_control",
             "tile_flip", "char_rom_bank", "coin_counters", "eeprom.data")

    def video(self):
        return [self.at(n) for n in self.VIDEO]

    def parts(self):
        p = dict(zip(self.VIDEO, self.video()))
        t, pr, sr, extra = p["tile_ram"], p["priority"], p["sprite_registers"], p["extra_ram"]
        word = lambda b, o: b[o] << 8 | b[o + 1]
        s16 = lambda v: v - 65536 if v & 32768 else v
        return {"colours": t[:0x1800], "spare": t[0x1840:0x1900], "names": t[0x3840:0x3880], "jobs": t[0x3C00:0x3E00],
                "tiles": t[0x2000:0x3800], "sprite_ram": p["sprite_ram"], "rows": extra[:0x180], "palette": p["palette"],
                "lines": tuple(v & 511 for v in struct.unpack_from("<256H", t, 0x1A00)),
                "scroll": (t[0x180C], t[0x380C], (t[0x3A00] | t[0x3A01] << 8) & 511, p["scroll_control"][0] & 3 == 3,
                           p["tile_flip"][0] & 1),
                "pages": p["char_rom_bank"], "depths": tuple(v & 63 for v in pr[2:5]),
                "bases": (pr[9] & 3, 32 * (pr[9] >> 2 & 3), 32 * (pr[9] >> 4 & 3), 16 * (pr[10] & 7), 16 * (pr[10] >> 3 & 7)),
                "offsets": (s16(word(sr, 0)), s16(word(sr, 2)), sr[5] & 3 != 0), "sprites": sprites_of(p["object_ram"]),
                "settings": p["eeprom.data"], "counters": p["coin_counters"]}


def main_loop_of(path):
    """The verified version has its main loop inside boot: the same lines, as a function to go on from a state between frames"""
    text = path.read_text(encoding="utf-8")
    body = re.search(r"^void boot\(void\)\n\{\n(.*?)^\}", text, re.S | re.M)[1]
    loop = body[body.rindex("\tfor (;;)\n"):]
    assert loop.count("gauges_draw") == 1 and loop.count("frame_wait") == 1
    return '#include "game.h"\nvoid main_loop(void)\n{\n' + body[:body.index("\n\n") + 2] + loop + "}\n"


def sprites_of(objects):
    out = []
    for s in range(0, 4096, 16):
        if objects[s] & 0x80 and objects[s + 1]:
            w = struct.unpack_from(">8H", objects, s)
            out.append((w[0] & 255, w[1], w[2] & 0x3FF, w[3] & 0x3FF, w[4] & 0x3FF, (w[4] if w[0] & 0x4000 else w[5]) & 0x3FF,
                        1 << (w[0] >> 8 & 3), 1 << (w[0] >> 10 & 3), w[0] >> 12 & 1, w[0] >> 13 & 1, w[6] >> 14 & 1, w[6] >> 15,
                        (w[6] & 0xF80) >> 6, w[6] & 31, int(w[6] & 0xC00 != 0)))
    return tuple(out)


VERIFIED_EXTRA = '''#include "game/data.h"
uint8_t game_tiles[GAME_TILES_SIZE]; uint8_t game_sprites[GAME_SPRITES_SIZE]; uint8_t game_program[4]; uint8_t game_eeprom[GAME_EEPROM_SIZE]; uint8_t game_samples[4]; uint8_t game_sound[4];
#include "game/game.h"
#include "simpsons/machine.h"
#include "simpsons/program.h"
const uint8_t *(*simpsons_sound_data)(uint32_t place);
void port_frame(void); void heard(int high, int low);
/* the sound board's answers, which the program waits for, as its power-on test gets them from good chips */
static int checked, asks;
void sound_asked(void)
{
	const int order = simpsons_board.sound_ports[0], argument = simpsons_board.sound_ports[1];
	int answer = -1;
	heard(order, argument);
	switch (order)
	{
	case 0xF0: answer = 0x30; break;
	case 0xF1: answer = 0; break;
	case 0xF2: answer = 0x2E; break;
	case 0xF3: answer = 0x07; break;
	case 0xF4: answer = checked ? 0xAB : 0; break;
	case 0xF5: answer = checked ? 0x93 : 0; break;
	case 0xF6: answer = checked ? 0xA5 : 0; break;
	case 0xF7: answer = checked ? 0xA5 : 0; break;
	case 0xFE: checked = 1; answer = 0xFE; break;
	default: break;
	}
	if (answer >= 0) { simpsons_board.sound_ports[2] = (uint8_t)answer; simpsons_board.sound_ports[3] = (uint8_t)argument; }
	asks++;
}
void simpsons_sound_attach(void) { simpsons_board.sound_irq = sound_asked; }
void simpsons_sound_end_frame(uint64_t cycles);
void start(void) { game_frame_done = port_frame; }
'''


class Branch(Side):
    """This checkout's C (or another folder's), on the runtime beside it, or this checkout's where it has none"""

    def __init__(self, folder, data, held, name="branch"):
        S = Path(folder)
        RT = S.parent if (S.parent / "runtime").is_dir() else ROOT
        work = self.work = KEEP / f"{name}_c"
        self.asked = []
        quiet = ("native_sound_request", "native_sound_fade_out", "native_sound_stop_samples", "native_sound_reset", "native_sound_render",
                 "native_sound_load", "native_sound_playing", "native_sound_song", "native_sound_state_hash", "game_assets_load")
        host = {n: (lambda *a: 0) for n in quiet}
        host.update(native_sound_rate=lambda: 48000, port_frame=self.frame,
                    game_assets_program_at=lambda place: self.program + place if place < 0x80000 and held[place] else 0)
        extra = write(work / "extra.c", BRANCH_EXTRA)
        names = [n for n in ("memory", "cabinet", "game_program", "konami_ops", "native_calls", "game", "game_sound", "screen", "pictures",
                 "state") if (RT / f"runtime/src/{n}.c").exists()]
        sources = [renamed(RT / f"runtime/src/{n}.c", work, "nrt_") for n in names] + [extra]
        sources.append(together([p for p in sorted(S.rglob("*.c")) if p.parent.name not in ("sound", "board")], work / "all.c"))
        self.start(program_of(name, sources, list((RT / "runtime").rglob("*.h")) + list(S.rglob("*.h")), host,
                   include=[RT / "runtime/include", RT / "runtime/src", S], unaligned=True))
        m = self.m
        def ask(command, argument, now):
            self.asked.append((command & 255, argument & 255))
            return 0            # (its sound driver is not run: what it was asked is what is compared)
        self.space["f_game_sound_command"] = ask
        self.program = m.new(data["program"])
        self.put("game_eeprom", data["eeprom"])
        self.s = m.address("game_screen")
        caches = re.compile(r"g_(records|record_\w+|stretches|stretch_\w+|tables_loaded|picture|samples)$")
        self.changing = self.spans(0x40000, lambda name: caches.match(name.split("__")[0]))
        self.memory = self.call("memory_byte", 0x5FFF)
        self.on_frame = None
        F = lambda n: m.field("screen", n)[:2]
        self.layers = [{n: F(f"layer[{i}].{n}") for n in ("tile", "scroll_x", "scroll_y", "depth", "colours")} for i in range(3)]
        self.screen = {n: F(n) for n in ("line_scroll", "scroll_by_lines", "tile_page", "flipped", "sprites_flipped", "sprites_x",
                       "sprites_y", "background_colours", "sprite_colours", "colour", "sprite", "sprites")}
        self.sprite = {n: m.field("screen", f"sprite[0].{n}")[0] - self.screen["sprite"][0] for n in ("order", "picture", "y", "x",
                       "zoom_y", "zoom_x", "columns", "rows", "flip_x", "flip_y", "mirror_x", "mirror_y", "depth", "colours", "shadow")}
        self.sprite_size = m.field("screen", "sprite[0]")[1]
        self.screen_size = m.type("screen").size

    def frame(self):
        if self.on_frame is None:
            raise FrameEnds
        self.on_frame()
        return 0

    def got(self, field):
        o, n = field
        return bytes(self.M[self.s + o:self.s + o + n])

    def controls(self, coins, test, players):
        a = self.m.address("game_controls")
        self.M[a:a + 6] = bytes([coins, test, *players])

    def poke(self, address, value):
        self.M[self.memory + 0x5FFF - address] = value

    def byte(self, address):
        return self.M[self.memory + 0x5FFF - address]

    def pointer(self, address, size):
        return self.call("memory_at", address, size)

    def settle(self):
        pass

    def work_ram(self):
        return self.M[self.memory:self.memory + 0x2000]

    def video(self):
        e, c = self.m.address("game_settings"), self.m.address("g_coins__nrt_cabinet")
        return [bytes(self.M[self.memory + 0x2000:self.memory + 0x6000]), bytes(self.M[self.s:self.s + self.screen_size]),
                bytes(self.M[e:e + 0x80]), bytes(self.M[c:c + 8])]

    def memory_now(self):
        """0000-3FFF"""
        return bytes(self.M[self.memory + 0x2000:self.memory + 0x6000])[::-1]

    def parts(self):
        mem = self.memory_now()
        L, S, got = self.layers, self.screen, self.got
        u16 = lambda f: int.from_bytes(got(f), "little")
        s16 = lambda f: int.from_bytes(got(f), "little", signed=True)
        base, sprites, k = self.s + S["sprite"][0], [], self.sprite
        for i in range(int.from_bytes(got(S["sprites"]), "little")):
            a = base + i * self.sprite_size
            w = lambda n: self.M[a + k[n]] | self.M[a + k[n] + 1] << 8
            b = lambda n: self.M[a + k[n]]
            sprites.append((b("order"), w("picture"), w("y"), w("x"), w("zoom_y"), w("zoom_x"), b("columns"), b("rows"), b("flip_x"),
                            b("flip_y"), b("mirror_x"), b("mirror_y"), b("depth"), b("colours"), b("shadow")))
        e, c = self.m.address("game_settings"), self.m.address("g_coins__nrt_cabinet")
        return {"colours": mem[:0x1800], "spare": mem[0x1840:0x1900], "names": mem[0x3840:0x3880], "jobs": mem[0x3C00:0x3E00],
                "tiles": b"".join(got(L[i]["tile"]) for i in range(3)), "sprite_ram": mem[0x2000:0x3000], "rows": mem[0x3000:0x3180],
                "palette": struct.pack(">2048H", *struct.unpack("<2048H", got(S["colour"]))),
                "lines": tuple(v & 511 for v in struct.unpack("<256H", got(S["line_scroll"]))),
                "scroll": (u16(L[1]["scroll_y"]), u16(L[2]["scroll_y"]), u16(L[2]["scroll_x"]) & 511, bool(got(S["scroll_by_lines"])[0]),
                           got(S["flipped"])[0]),
                "pages": got(S["tile_page"]), "depths": tuple(got(L[i]["depth"])[0] for i in range(3)),
                "bases": (got(S["background_colours"])[0], got(S["sprite_colours"])[0], *(got(L[i]["colours"])[0] for i in range(3))),
                "offsets": (s16(S["sprites_x"]), s16(S["sprites_y"]), bool(got(S["sprites_flipped"])[0])), "sprites": tuple(sprites),
                "settings": bytes(self.M[e:e + 0x80]), "counters": bytes(self.M[c:c + 8])}

    clean = None

    def take(self, v):
        """The verified side's state, as this side has it"""
        if self.clean:
            self.back(self.clean)
        p = v.parts()
        mem = bytearray(0x6000)
        mem[:0x1800], mem[0x1840:0x1900], mem[0x3840:0x3880] = p["colours"], p["spare"], p["names"]
        mem[0x3C00:0x3E00], mem[0x2000:0x3000], mem[0x3000:0x3180] = p["jobs"], p["sprite_ram"], p["rows"]
        mem[0x4000:] = v.work_ram()[::-1]
        self.M[self.memory:self.memory + 0x6000] = bytes(mem)[::-1]
        self.take_screen(v, p)

    def take_screen(self, v, p):
        def put(field, data):
            self.M[self.s + field[0]:self.s + field[0] + len(data)] = bytes(data)
        L, S, k = self.layers, self.screen, self.sprite
        for i in range(3):
            put(L[i]["tile"], p["tiles"][0x800 * i:0x800 * i + 0x800]); put(L[i]["depth"], [p["depths"][i]])
            put(L[i]["colours"], [p["bases"][2 + i]])
        put(S["colour"], struct.pack("<2048H", *struct.unpack(">2048H", p["palette"]))); put(S["line_scroll"], struct.pack("<256H", *p["lines"]))
        put(L[1]["scroll_y"], struct.pack("<H", p["scroll"][0])); put(L[2]["scroll_y"], struct.pack("<H", p["scroll"][1]))
        put(L[2]["scroll_x"], struct.pack("<H", p["scroll"][2])); put(S["scroll_by_lines"], [p["scroll"][3]]); put(S["flipped"], [p["scroll"][4]])
        put(S["tile_page"], p["pages"]); put(S["sprites_x"], struct.pack("<h", p["offsets"][0])); put(S["sprites_y"], struct.pack("<h", p["offsets"][1]))
        put(S["sprites_flipped"], [p["offsets"][2]]); put(S["background_colours"], [p["bases"][0]]); put(S["sprite_colours"], [p["bases"][1]])
        put(S["sprite"], bytes(S["sprite"][1])); put(S["sprites"], struct.pack("<I", len(p["sprites"])))
        for i, s in enumerate(p["sprites"]):
            a = self.s + S["sprite"][0] + i * self.sprite_size
            for n, v_ in zip(("order", "picture", "y", "x", "zoom_y", "zoom_x", "columns", "rows", "flip_x", "flip_y", "mirror_x", "mirror_y",
                              "depth", "colours", "shadow"), s):
                self.M[a + k[n]:a + k[n] + (2 if n in ("picture", "y", "x", "zoom_y", "zoom_x") else 1)] = \
                    v_.to_bytes(2 if n in ("picture", "y", "x", "zoom_y", "zoom_x") else 1, "little")
        self.put("game_settings", p["settings"]); self.put("g_coins__nrt_cabinet", p["counters"])
        self.controls(v.value("coins"), v.value("test"), list(v.at("players")))
        self.put("g_time__nrt_cabinet", v.value("cycles").to_bytes(8, "little"))
        self.put("g_frame__nrt_cabinet", v.value("frame").to_bytes(8, "little"))


BRANCH_EXTRA = '''#include <stdint.h>
uint8_t game_eeprom[128]; const uint8_t *game_assets_factory_settings(void){return game_eeprom;}
#include "game/game.h"
#include "game/support.h"
void port_frame(void); void start(void){game_frame_done=port_frame;}
'''


# ---- a call, its end and its time ----

class Watch(threading.Thread):
    """Stops a call that goes on for too long"""

    def __init__(self):
        super().__init__(daemon=True)
        self.due, self.of, self.lock = None, None, threading.Lock()
        self.start()

    def run(self):
        while True:
            time.sleep(.05)
            with self.lock:
                if self.due and time.perf_counter() > self.due:
                    ctypes.pythonapi.PyThreadState_SetAsyncExc(ctypes.c_ulong(self.of), ctypes.py_object(TooLong))
                    self.due = None

    def set(self, seconds):
        with self.lock:
            self.of, self.due = threading.get_ident(), time.perf_counter() + seconds

    def clear(self):
        with self.lock:
            self.due = None


def where(error, own):
    """The function of the game an error came from: the innermost one"""
    at, found = error.__traceback__, None
    while at:
        name = at.tb_frame.f_code.co_name.removeprefix("f_")
        found = name if name in own else found
        at = at.tb_next
    return found


def ends(side, watch, seconds, name, given):
    """How a call ends: its result, or what stopped it"""
    side.missed.clear(); side.asked.clear(); side.said.clear()
    side.m.stack[0] = side.top
    watch.set(seconds)
    try:
        result = side.space["f_" + name](*given)
        watch.clear()
        end = ("returned", result)
    except FrameEnds:
        watch.clear(); end = ("frame", None)
    except TooLong:
        end = ("too long", None)
    except c_model.CError as error:
        watch.clear(); side.where = where(error, side.own); end = ("stopped", (str(error) + " " + " ".join(side.said))[:300])
    except (NameError, IndexError, ValueError, KeyError, TypeError, OverflowError, RecursionError, ZeroDivisionError, BufferError, struct.error) as error:
        watch.clear(); end = ("broke", f"{type(error).__name__}: {error}"[:200])
    try:
        side.settle()
    except (c_model.CError, IndexError, FrameEnds) as error:
        end = ("stopped", f"at its settling: {error}")
    return end


# (the bank in the window and the copy a palette's request keeps of it: this version chooses no bank, and reads neither; the board's two
# control registers, which its runtime has not)
LEFT_OUT = (0x480E, 0x480F, 0x4855, 0x48EA)
STACK_FIRST, STACK_END = 0x5D80, 0x5E00
RANGES = [(x, y) for x, y in zip([0x4000, *(p + 1 for p in LEFT_OUT), STACK_END], [*LEFT_OUT, STACK_FIRST, 0x6000]) if x < y]


def ram_differs(v, b):
    """The places of the work RAM where the two sides differ"""
    a, c = v.work_ram(), b.work_ram()
    if all(a[0x6000 - y:0x6000 - x] == c[0x6000 - y:0x6000 - x] for x, y in RANGES):
        return []
    return [p for x, y in RANGES for p in range(x, y) if a[0x5FFF - p] != c[0x5FFF - p]]


def parts_differ(v, b):
    p, q = v.parts(), b.parts()
    return {n: (p[n], q[n]) for n in p if p[n] != q[n]}


def rom_data():
    rom = simpsons_rom.load_set(next((ROOT / "rom").glob("*.zip")))
    return dict(program=simpsons_rom.build_program(rom), tiles=simpsons_rom.build_tiles(rom),
                sprites=simpsons_rom.build_sprites(rom), eeprom=simpsons_rom.build_eeprom(rom))
