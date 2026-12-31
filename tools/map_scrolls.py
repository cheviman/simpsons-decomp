"""What draws the edges of the background's maps and fills the floor's, against the verified version, with no compiler: each function called alone, from
the maps, the columns and the scrolls the states of the plays have, at every scroll y between the least and the most of each map's.

  map_scrolls.py STATES... [--src DIR] [--name NAME] [--seconds N] [--any]     STATES: pickles of [(play, frame, state)] (build/whole.py --states)

The plays reach a floor's column at a scroll that is not a multiple of 32 blocks only in some of the stages' ends: a whole comparison of the functions,
with real states, went by a fault there (the blocks after the scroll wraps were put in the map's last rows, and the original leaves them out).
A map draws only the edges it has on (layer_a_edges_on, layer_columns_on...: from the same states), so each function is called only in the maps that draw
that edge, and the columns with the floor in those that draw columns; the call that draws them all has every one marked, as if the scroll had just moved.
--any takes every scroll y from 0 to 511 and every function in every map, which the game does not: a fault seen only so is not one"""
import argparse, pickle, random, re, sys, threading, time, zlib
from collections import Counter, defaultdict
from pathlib import Path
ROOT = Path(__file__).resolve().parent.parent
sys.path[:0] = [str(ROOT / "tools")]
import replay_cases

ALONE = ("draw_layer_a_column", "draw_layer_b_column", "draw_layer_a_row", "draw_layer_b_row", "draw_floor_map_column", "draw_floor_map_row",
         "draw_scrolled_layer_edges", "draw_layer_columns_with_floor_map")
MAP = ("map_scene", "map_area", "camera_main_layer")
ON = ("layer_a_edges_on", "layer_b_edges_on", "layer_columns_on", "layer_rows_on")


def drawn(f, main, a, b, columns, rows):
    """Whether a map with these edges on draws the one of this function (mark_scrolled_layer_edges)"""
    if f == "draw_scrolled_layer_edges":
        return bool((a or b) and (columns or rows))
    on = columns if "column" in f else rows
    return bool(on and (a if "layer_a" in f else b if "layer_b" in f else a or b if "with_floor" in f else b if main else a))


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("states", nargs="+"); ap.add_argument("--src", default=str(ROOT / "src")); ap.add_argument("--name", default="state")
    ap.add_argument("--seconds", type=float, default=300); ap.add_argument("--any", action="store_true")
    o = ap.parse_args()

    def work():
        p = replay_cases.Pair(o.src, o.name); v, b = p.v, p.b
        at = {m[2]: int(m[1], 16) for m in re.finditer(r"^([0-9A-F]{4})  var  (\w+)", (Path(o.src).resolve().parent / "symbols.txt").read_text(encoding="utf-8"), re.M)}
        word = lambda n: v.byte(at[n]) << 8 | v.byte(at[n] + 1)
        maps, seen, count, does = {}, defaultdict(set), 0, defaultdict(set)
        for path in o.states:
            for *_, state in pickle.loads(Path(path).read_bytes()):
                v.set_image(pickle.loads(zlib.decompress(state))); count += 1
                key = tuple(v.byte(at[n]) for n in MAP)
                here = {f for f in ALONE if drawn(f, key[2], *(v.byte(at[n]) for n in ON))}
                if key not in maps or len(here) > len(does[key]):
                    maps[key] = state
                does[key] |= here
                seen[key].add(tuple((word(f"layer_{l}_scroll_x"), word(f"layer_{l}_scroll_y")) for l in "ab"))
        print(f"{count:,} states, {len(maps)} maps, {len(set().union(*seen.values())):,} places of the two layers", flush=True)
        r, n, bad, end, keys, turn = random.Random(3), Counter(), defaultdict(list), time.time() + o.seconds, sorted(k for k in maps if o.any or does[k]), 0
        print(f"{len(keys)} maps that draw edges", flush=True)
        known = {new: old for old, new in p.same.items()}
        while time.time() < end:
            key = keys[turn % len(keys)]; turn += 1
            state, x = pickle.loads(zlib.decompress(maps[key])), r.choice(sorted(seen[key]))
            put = []
            for i, l in enumerate("ab"):
                ys = [s[i][1] ^ 0x8000 for s in seen[key]]      # (a scroll may be less than 0)
                y = r.randrange(512) if o.any else r.randint(min(ys), max(ys)) ^ 0x8000
                for name, value in ((f"layer_{l}_scroll_x", x[i][0]), (f"layer_{l}_scroll_y", y)):
                    put += [(at[name], value >> 8), (at[name] + 1, value & 255)]
            low = [at[f"layer_{l}_scroll_{w}"] + 1 for l in "ab" for w in "xy"]      # (the last frame's scroll, three bytes on, 8 pixels away)
            layer, columns = r.randrange(2), r.choice((1, 3))
            for f in ALONE:
                if not o.any and f not in does[key]:
                    continue
                given, ours = ((layer << 8 | columns,), (layer, columns)) if f.endswith("floor_map") else ((), ())
                marks = [(at["draw_all_layer_edges"], 1)] + [(a_ + 3, x_ ^ (8 if a_ in low else 0)) for a_, x_ in put] if f == "draw_scrolled_layer_edges" else []
                p.start(state, None, put + marks)
                a, c, _, d, q = p.compare((v.find(known[f]), given, b.find(f), ours, int(p.old[known[f]], 16)))
                if a[0] != "returned":
                    n[f, "the verified version stops"] += 1; continue
                same = a[0] == c[0] and not d and not q
                n[f, "the same" if same else "DIFFERENT"] += 1
                if not same:
                    bad[f].append((tuple(map(hex, key)), [f"{a_:04X}:{x_:02X}" for a_, x_ in put], c if c[0] != "returned" else "", [f"{z:04X}={v.byte(z):02X}/{b.byte(z):02X}" for z in d[:4]], len(d), sorted(q)))
        for f in ALONE:
            print(f.ljust(36), ", ".join(f"{w} {n[f, w]}" for w in ("the same", "DIFFERENT", "the verified version stops") if n[f, w]))
        for f, some in bad.items():
            print("==", f, Counter(x[0] for x in some).most_common(6))
            for x in some[:4]:
                print("  ", *x)
    sys.setrecursionlimit(60000); threading.stack_size(255 << 20)
    t = threading.Thread(target=work); t.start(); t.join()


if __name__ == "__main__":
    main()
