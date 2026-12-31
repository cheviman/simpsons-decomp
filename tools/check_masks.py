# license:BSD-3-Clause
# copyright-holders:Sebastian Toyos
"""
Name:        check_masks.py
Description: writes the C a mask was taken out of so that it says where the mask would have done something
Version:     0.1.0
Created:     30-12-2026
Modified:    30-12-2026
Author:      Sebastian Toyos

python tools/check_masks.py BEFORE AFTER OUT [--watch] [--control FUNCTION...]

BEFORE and AFTER are two folders of the generated C: AFTER has 'switch (x)' and 'table[x]' where BEFORE has
'switch (x & 0x7F)' and 'table[x & 0x7F]' (core/decompiler/masks.py). OUT is a copy of BEFORE in which each of those
places asks first whether the mask would do anything with what is there: a value no case has and whose low seven bits one
has, or, in a table, any with the top bit.

Without --watch such a value comes to unreachable(): tools/check_same_c.py, which compares a run up to there, then says of
OUT and AFTER whether they are the same for every other value. With --watch it is told, as every value that comes, to
watch_value(place, value) (the plays' runner has it), and OUT/masks.json has the places, for --read.

--control puts the same question to masks AFTER still has, in the functions named: they do something, so the plays have to
show it, or the question is not being asked.

python tools/check_masks.py --read OUT VALUES...   each VALUES a play's text, {place: [the values that came to it]}

Every mask that went has to be found in both, and as many as AFTER lost: a place the two do not agree on stops it.
"""
import argparse
import ast
import json
import re
import shutil
import sys
from pathlib import Path

FUNCTION = re.compile(r"^(?:static )?[a-z][^\n;]*?\b(\w+)\([^\n;]*\)\n\{.*?^\}", re.S | re.M)
SWITCH = re.compile(r"^(\t+)switch \(([^\n]*)\)\n\1\{\n(.*?)^\1\}", re.S | re.M)
MASK = " & 0x7F"
PLAIN = re.compile(r"( & 0x7F)u(?=\)$|\])", re.M)      # (as it is before literals.py has been over it)
WRAPPED = re.compile(r"\[\((\w+ & 0x7F)u?\)\]")
VALUE = re.compile(r"\b([A-Z][A-Z0-9_]*) = (0x[0-9A-Fa-f]+|-?\d+)")


def functions(folder):
    """{(file, function): (where it starts, its text)}, and the files' texts"""
    texts, found = {}, {}
    for path in sorted(folder.rglob("*.c")):
        name = path.relative_to(folder).as_posix()
        if name.startswith(("sound/", "board/")):
            continue
        texts[name] = PLAIN.sub(r"\1", WRAPPED.sub(r"[\1]", path.read_text(encoding="utf-8")))
        for one in FUNCTION.finditer(texts[name]):
            found[name, one[1]] = (one.start(), one[0])
    return texts, found


def own_cases(indent, body, numbers):
    """The values of a switch's own cases (those of the switches in it are deeper)"""
    found = set()
    for text in re.findall(rf"^{indent}case ([^:\n]+):", body, re.M):
        parts = [part.strip() for part in text.split("&")]
        value = -1
        for part in parts:
            value &= numbers[part] if part in numbers else int(part.rstrip("u"), 0)
        found.add(value & 0xFF)
    return found


def switches(text):
    """[(where, the indent, what it is on, its body)] of every switch, those in others too"""
    found = []
    for one in re.finditer(r"^(\t+)switch \((.*)\)\n", text, re.M):
        whole = SWITCH.match(text, one.start())
        found.append((one.start(), one[1], one[2], whole[3]))
    return found


def indexes(text):
    """[(where, what is in the brackets with the mask)]"""
    found = []
    for one in re.finditer(re.escape(MASK) + r"\]", text):
        at, depth = one.start(), 0
        while depth or text[at] != "[":
            at -= 1
            depth += (text[at] == "]") - (text[at] == "[" and depth > 0)
        found.append((at, text[at + 1:one.start()]))
    return found


def asked(before, after, numbers, control):
    """[(where the question goes in 'before', the indent, what is asked about, the values the mask matters for)]"""
    places = []
    old, new = switches(before), switches(after)
    if len(old) != len(new):
        raise SystemExit("check_masks: not the same switches")
    for (at, indent, what, body), (_, _, now, cases) in zip(old, new):
        if not what.endswith(MASK) or now == what and not control:
            continue
        place = what[:-len(MASK)]
        if now not in (what, place):
            raise SystemExit(f"check_masks: switch ({what}) is now switch ({now})")
        own = own_cases(indent, cases, numbers)
        low = {value & 0x7F for value in own}
        values = sorted(value for value in range(0x100) if value & 0x7F in low and value not in own)
        if not values:
            raise SystemExit(f"check_masks: no value to ask about in switch ({what}), of the cases {sorted(own)}")
        places.append((at, indent, place, values))
    left = [what for _, what in indexes(after)]
    for at, what in indexes(before):
        if what in left:
            left.remove(what)
            if not control:
                continue
        start = before.rfind("\n", 0, at) + 1
        indent = re.match(r"\t*", before[start:])[0]
        places.append((start, indent, what, list(range(0x80, 0x100))))
    return places


def write(before, after, out, watch, control):
    texts, old = functions(before)
    _, new = functions(after)
    numbers = {name: int(value, 0) for name, value in VALUE.findall((after / "ram.h").read_text(encoding="utf-8"))}
    if out.exists():
        shutil.rmtree(out)
    shutil.copytree(before, out)
    said, went = [], {}
    for (file, name), (start, text) in sorted(old.items(), key=lambda item: (item[0][0], -item[1][0])):
        if (file, name) not in new:
            continue
        for at, indent, what, values in sorted(asked(text, new[file, name][1], numbers, name in control), reverse=True):
            if watch:
                line = f"{indent}watch_value({len(said)}, (uint8_t)({what}));\n"
            else:
                line = f"{indent}switch ((uint8_t)({what}))\n{indent}{{\n" + "".join(f"{indent}case {value}:\n" for value in values)
                line += f"{indent}\tunreachable();\n{indent}}}\n"
            said.append((name, what, values, name in control))
            text = text[:at] + line + text[at:]
        whole = texts[file]
        texts[file] = whole[:start] + text + whole[start + len(old[file, name][1]):]
    for file, text in texts.items():
        (out / file).write_text(text, encoding="utf-8", newline="\n")
        went[file] = 0
    if watch:
        header = out / "ram.h"
        text = header.read_text(encoding="utf-8")
        at = text.index("\n", text.index("#define")) + 1
        header.write_text(text[:at] + "void watch_value(int32_t site, int32_t value);\n" + text[at:], encoding="utf-8", newline="\n")
    (out / "masks.json").write_text(json.dumps(said), encoding="utf-8")
    count = [sum(text.count(MASK + end) for (file, _), (_, text) in where.items()) for where in (old, new) for end in (")\n", "]")]
    here = sum(1 for one in said if not one[3])
    print(f"{here} masks asked about, {count[0] - count[2]} of switches and {count[1] - count[3]} of tables gone; "
          f"{len(said) - here} for control")
    if here != count[0] - count[2] + count[1] - count[3]:
        raise SystemExit("check_masks: not every mask that went is asked about")


def read(out, files):
    said = json.loads((out / "masks.json").read_text(encoding="utf-8"))
    came = {}
    for file in files:
        for place, values in ast.literal_eval(Path(file).read_text(encoding="utf-8")).items():
            for value in values:
                came[place, value] = came.get((place, value), 0) + 1
    wrong, reached, shown = [], set(), set()
    for (place, value), times in sorted(came.items()):
        name, what, values, control = said[place]
        reached.add(place)
        if value & 0xFF in values:
            (shown.add(place) if control else wrong.append(f"{name}: {what} was {value & 0xFF:#x}, in {times} plays"))
    own = [place for place, one in enumerate(said) if not one[3]]
    controls = [place for place, one in enumerate(said) if one[3]]
    print(f"{len(files)} plays: {len(reached & set(own))} of the {len(own)} places came, {len(came)} values; "
          f"{len(wrong)} the mask did something with; the control's masks did in {len(shown)} of {len(controls)}")
    print("\n".join(wrong))
    if controls and not shown:
        raise SystemExit("check_masks: the control did not show: nothing was asked")
    return 1 if wrong else 0


def main():
    parser = argparse.ArgumentParser(description="where a mask taken out would have done something")
    parser.add_argument("paths", nargs="+", type=Path)
    parser.add_argument("--read", action="store_true")
    parser.add_argument("--watch", action="store_true")
    parser.add_argument("--control", nargs="*", default=[])
    given = parser.parse_args()
    if given.read:
        return read(given.paths[0], given.paths[1:])
    write(*given.paths, given.watch, set(given.control))
    return 0


if __name__ == "__main__":
    sys.exit(main())
