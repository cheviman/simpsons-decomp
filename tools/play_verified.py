"""Real states of the game for check_against_verified.py: the verified version played in tools/c_model.py, its whole board kept every so many frames

  play_verified.py script NAME FRAMES EVERY OUT        a play of tests/controls/NAME.txt
  play_verified.py steps STATES FRAMES EVERY OUT STEP...    each step of the game from the last state of STATES (a play that got into a stage),
                                                       with four players that walk and hit by chance: the stages and scenes no play gets to

Those of 31-12-2026 (2,597 states): the scripts attract, bonus1, bonus2, continue, eeprom_reset, one_player, story_untouched, test_options and
test_start whole, stage7's first 2,600 frames, steps 0 to 15 for 900 frames, and step 16, the ending, for 6,000"""
import pickle, random, re, sys, threading, time, zlib
from pathlib import Path
ROOT = Path(__file__).resolve().parent.parent
sys.path[:0] = [str(ROOT / "tools")]
import both_versions as T

BUTTONS = {"left": 1, "right": 2, "up": 4, "down": 8, "attack": 16, "jump": 32, "start": 128}
STEP, PHASES, LIVES = 0x4803, (0x4804, 0x4805, 0x4806), (0x49D1, 0x49D9, 0x49E1, 0x49E9)
IDLE = 0xFF                             # (a button held is a 0)


class Script:
    """A script of tests/controls: what is held at each frame, and the bytes it writes"""

    def __init__(self, path):
        self.at, frame = {}, 0
        for line in Path(path).read_text(encoding="utf-8").splitlines():
            words = line.split("#")[0].split()
            if not words:
                continue
            frame = frame + int(words[0][1:]) if words[0][0] == "+" else int(words[0])
            if words[1] == "poke":
                self.add(frame, ("poke", int(words[2], 16), int(words[3], 16)))
            elif words[1] == "release":
                self.add(frame, ("up", words[2]))
            elif words[1] != "end":
                self.add(frame, ("down", words[2]))
                if words[1] == "press":
                    self.add(frame + (int(words[3]) if len(words) > 3 else 4), ("up", words[2]))
        self.coins, self.test, self.players = IDLE, IDLE, [IDLE] * 4

    def add(self, frame, event):
        self.at.setdefault(frame, []).append(event)

    def apply(self, frame, poke):
        def held(value, bit, down):
            return value & ~bit if down else value | bit
        for kind, name, *value in self.at.get(frame, ()):
            down = kind == "down"
            if kind == "poke":
                poke(name, value[0])
            elif name == "service":
                self.test = held(self.test, 1, down)
            else:
                name, number = re.match(r"([a-z]+)(\d)", name).groups()
                n = int(number) - 1
                if name == "coin":
                    self.coins = held(self.coins, 1 << n, down)
                else:
                    self.players[n] = held(self.players[n], BUTTONS[name], down)


def packed(v):
    return zlib.compress(pickle.dumps(v.image()), 1)


def run(v, function):
    try:
        v.call(function)
    except T.FrameEnds:
        pass
    except T.c_model.CError as error:
        print("it stops:", error, flush=True)


def play(v, name, frames, every):
    script, states = Script(ROOT / f"tests/controls/{name}.txt"), []

    def frame():
        n = v.value("frame")
        script.apply(n, v.poke); v.controls(script.coins, script.test, script.players)
        if n % every == 0 or n < 30:
            states.append((name, n, packed(v)))
        if n >= frames:
            raise T.FrameEnds
    v.on_frame = frame
    run(v, "program_run")
    return states


def steps(v, start, frames, every, numbers):
    first, states = pickle.load(open(start, "rb"))[-1][2], []
    for step in numbers:
        v.set_image(pickle.loads(zlib.decompress(first)))
        r, held, n = random.Random(step), [0] * 4, 0
        for at in PHASES:
            v.poke(at, 0)
        v.poke(STEP, step)

        def frame():
            nonlocal n
            n += 1
            if n % 240 == 1:
                for at in LIVES:
                    v.poke(at, 2)
            if n % 24 == 0:
                for p in range(4):
                    held[p] = r.choice((2, 2, 2, 2, 1, 6, 10, 4, 8, 0, 2))
            v.controls(IDLE, IDLE, [IDLE & ~(h | (16 if r.random() < .12 else 0) | (32 if r.random() < .04 else 0)) for h in held])
            if n % every == 0:
                states.append((f"step{step}", n, packed(v)))
            if n >= frames:
                raise T.FrameEnds
        v.on_frame = frame
        run(v, "main_loop")
        print("step", step, n, "frames", v.said, flush=True); v.said.clear()
    return states


def main():
    kind, name, frames, every, out, *numbers = sys.argv[1:]
    t = time.time()
    v = T.Verified(ROOT / "build/verified", T.rom_data(), T.data_places())
    v.call("start"); v.call("game_reset", 0, 0)
    states = play(v, name, int(frames), int(every)) if kind == "script" else steps(v, name, int(frames), int(every), map(int, numbers))
    with open(out, "wb") as f:
        pickle.dump(states, f)
    print(len(states), "states,", round(time.time() - t), "s", v.said)


if __name__ == "__main__":
    if len(sys.argv) < 6:
        sys.exit(__doc__)
    sys.setrecursionlimit(60000); threading.stack_size(255 << 20)
    worker = threading.Thread(target=main); worker.start(); worker.join()
