"""Some functions with every value their code can be given, in this checkout's C and in the verified version's (see check_against_verified.py,
which this uses): the ones where the plays and the changed states give almost always the same few values, so that 40 runs or 1,000 say little.
Each call starts from a state of a play; what is said below is put over it.

  the gauges             each of the 4 players in each of the 6 states, with 1 to 255 lives while playing
  a game over            each player's count from 0 to 255 (it ends at C0)
  a pair's move          the 4 moves, with each set of buttons of one player and some of the other's
  an offer of a pair     each player to each other, with the hits an offer is made of
  stage 3's bosses       each distance next to the one they attack at, and each value of the bits of chance they look at

  python tools/every_value.py --states FILE... [--c DIR --name NAME]"""
import argparse, pickle, random, re, sys, threading
from collections import Counter
from pathlib import Path
ROOT = Path(__file__).resolve().parent.parent
sys.path[:0] = [str(ROOT / "tools")]
import both_versions as T
import check_against_verified as K

PLAYERS_BANK, GAUGES_BANK = 0x1C, 0x20
PLAYER_RECORDS = 0x7E819            # (player_records: 4 places of FFFF's page, each player's record)
BOSS, PARTNER = 14, 15              # two objects of the enemies' list
PLAYING, GAME_OVER = 2, 4           # (a player's states go from 0 to 5)


class Every:
    def __init__(self, folder, name, states, seed):
        self.p = K.Pair(ROOT / "build/verified", folder, name)
        self.s = K.Source(self.p.b, folder)
        self.e = K.Explorer(self.p, self.s, K.Lines((self.p.v, self.p.b)), [], seed)
        self.r, self.states = random.Random(seed), states
        self.done, self.bad, self.stopped, self.first = Counter(), Counter(), Counter(), {}
        program = T.rom_data()["program"]
        word = lambda at: int.from_bytes(program[at:at + 2], "big")
        records = [0x70000 + word(PLAYER_RECORDS + 2 * n) for n in range(4)]
        self.state, self.countdown, self.lives = ([word(at + self.s.offset("player", path)) for at in records] for path in ("state", "countdown", "lives"))

    def field(self, n, path, value):
        at, size, *_ = self.s.place("object", path)
        self.p.poke(self.e.slot(n) + at, (value & (1 << 8 * size) - 1).to_bytes(size, "big"))

    def start(self):
        self.e.load(self.r.choice(self.states)[2])

    def object(self, n):
        return self.p.b.pointer(self.e.slot(n), K.OBJECT_SIZE)

    def both(self, what, function, given, given_here, bank, verified=None):
        a, b = self.p.run((self.p.v.find(verified or function), given, self.p.b.find(function), given_here, bank << 13), 4)
        self.done[what] += 1
        self.stopped[what] += a[0] != "returned"
        if a[0] != b[0] or any(differs := self.p.differs()):
            self.bad[what] += 1
            places = [f"{at:04X}" for at in differs[0][:8]] if a[0] == b[0] else [str(a)[:100], str(b)[:100]]
            self.first.setdefault(what, " ".join(places) + " " + " ".join(differs[1] if a[0] == b[0] else ()))

    def gauges(self):
        for n in range(4):
            for state in range(6):
                for lives in range(1, 256) if state == PLAYING else (0, 1):
                    self.start()
                    self.p.poke(self.state[n], bytes([state]))
                    self.p.poke(self.lives[n] - 1, lives.to_bytes(2, "big"))        # (the record's place is the low byte's)
                    self.p.poke(self.countdown[n], bytes([self.r.randrange(10)]))
                    self.both("the gauges", "gauge_draw_player", (n << 8,), (n,), GAUGES_BANK)

    def game_over(self):
        for n in range(4):
            for seconds in range(256):
                self.start()
                self.p.poke(self.state[n], bytes([GAME_OVER])); self.p.poke(self.countdown[n], bytes([seconds]))
                self.both("a game over", "update_players", tuple(self.e.scratch + 8 * i for i in range(4)), (), PLAYERS_BANK)

    def pairs(self):
        for move in range(4):
            for one in range(64):
                for other in self.r.sample(range(64), 6):
                    self.start()
                    a, b = self.r.sample(K.Explorer.PLAYER_OBJECTS, 2)
                    for player, partner, buttons in ((a, b, one), (b, a, other)):
                        for path, value in (("partner", self.e.slot(partner)), ("team_move_number", move), ("teamed", -1), ("controls_pressed", buttons), ("controls", buttons & 15)):
                            self.field(player, "player." + path, value)
                    self.field(a, "player.voice_timer", self.r.choice((1, 2, 3)))
                    self.field(a, "z", 0); self.field(a, "floor_z", self.r.choice((0, 0, 0, -8)))
                    self.both("a pair's move", "player_team_move", (self.e.slot(a),), (self.object(a),), PLAYERS_BANK)

    def offers(self):
        for kind in range(4):
            for other in set(range(4)) - {kind}:
                for hit in range(0x80, 0x88):
                    self.start()
                    a, b = 2 * kind, 2 * other
                    for path, one, two in (("kind", kind, other), ("hit", hit, 0x80 | kind), ("flags", 0xE0, 0xC0), ("player.teamed", 0, 0), ("player.blink_frames", 0, 0),
                                           ("player.team_move_number", 0, 0)):
                        self.field(a, path, one); self.field(b, path, two)
                    self.field(a, "hit_by", self.e.slot(b))
                    self.both("an offer of a pair", "player_take_touches", (0, self.e.slot(a)), (0, self.object(a)), PLAYERS_BANK)

    def together(self):
        for dx in (*range(70, 79), *range(-78, -69)):
            for dy in (*range(14, 22), *range(-21, -13)):
                for chance in (0, 0x10, 0x20, 0x30):
                    self.start()
                    for path, value in (("second", 0), ("partner", self.e.slot(PARTNER)), ("chase_target", self.e.slot(0))):
                        self.field(BOSS, "stage_3_boss." + path, value)
                    self.field(0, "x", 200); self.field(0, "y", 180); self.field(BOSS, "x", 200 + dx); self.field(BOSS, "y", 180 + dy)
                    self.p.poke(0x1840 + self.s.offset("work_ram", "random_number"), bytes([chance]))
                    verified = self.e.verified["stage_3_boss_together"]
                    self.both("stage 3's bosses", "stage_3_boss_together", (self.e.slot(BOSS), 0), (self.object(BOSS),), int(self.e.old[verified], 16) >> 13, verified)

    def all(self):
        for check in (self.gauges, self.game_over, self.pairs, self.offers, self.together):
            check()
        for what in self.done:
            print(f"{what}: {self.done[what]} calls compared, {self.bad[what]} differ" + (f", {self.stopped[what]} where the verified version stops" if self.stopped[what] else "")
                  + (f"; the first: {self.first[what]}" if what in self.first else ""))
        return sum(self.bad.values()) + sum(self.stopped.values())


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--states", type=Path, nargs="+", required=True)
    parser.add_argument("--c", type=Path, default=ROOT / "src")
    parser.add_argument("--name", default="branch")
    parser.add_argument("--seed", type=int, default=1)
    o = parser.parse_args()
    states = [state for path in o.states for state in pickle.load(open(path, "rb"))]
    ended.append(Every(o.c.resolve(), o.name, states, o.seed).all())


ended = []
if __name__ == "__main__":
    sys.setrecursionlimit(60000); threading.stack_size(255 << 20)
    work = threading.Thread(target=main)
    work.start(); work.join()
    sys.exit(0 if ended == [0] else 1)
