# license:BSD-3-Clause
# copyright-holders:Sebastian Toyos
"""
Name:        check_screen.py
Description: counts the functions that reach the screen but by the drawing layer, or say a cell by its number
Version:     0.1.0
Created:     31-12-2026
Modified:    31-12-2026
Author:      Sebastian Toyos

python tools/check_screen.py [SRC] [--names]

Over the generated C (src/, without board/ and sound/, comments out), a function counts if in it there is

  places    a cell or a colour by its place in the board's memory: the names of tools/plain_rules/cells.py's LEFT (TEXT_AT,
            put_tile, set_palette_colour, FLOOR_CELL, game_memory...)
  sprites   a field of a sprite's record
  numbers   a parameter, its own or of a function it calls, that is a cell's number or a colour's place (the ones the pass
            has turned: HEADS, CELLS and PALETTES of the rules, while their heads still have it)

Each function once, in the first of the three it is in. The ones KEPT names (there, and in native_after_cells.py) are said with
their why; any other one makes it fail. Apart, and no fault: the functions that read a cell's number out of the program's data or of a variable and take it
to its column and its row there and then (cell_column, cell_row, colour_palette).
"""
import re
import runpy
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path[:0] = [str(ROOT / "tools/core"), str(ROOT / "tools")]
import check_same_c  # noqa: E402
from decompiler.cells import COMMENT, HEAD, reaches  # noqa: E402

A_NUMBER = re.compile(r"\buint16_t \**(?:p_)?(?:tiles|tile_place|place|destination|row)\b|\bstruct floor_map_cell \*+\w+")


def main():
    names = "--names" in sys.argv
    given = [one for one in sys.argv[1:] if not one.startswith("--")]
    folder = Path(given[0] if given else ROOT / "src")
    said = runpy.run_path(str(ROOT / "tools/plain_rules/cells.py"))
    program = {name: text for name, text in check_same_c.functions_of(folder).items() if HEAD.search(text)}
    outside = {name for path in folder.rglob("*.c") if path.relative_to(folder).parts[0] in ("board", "sound")
               for name in HEAD.findall(path.read_text(encoding="ascii")) for name in name[:1]}
    program = {name: text for name, text in program.items() if name not in outside}
    turned = {*said["HEADS"], *said["CELLS"], *said["PALETTES"]}
    taking = {name for name in turned & program.keys() if A_NUMBER.search(HEAD.search(program[name])[2])
              or re.match(r"uint16_t floor_cell_", program[name])}
    calls = re.compile(rf"\b(?:{'|'.join(sorted(taking)) or '$^'})\(")
    found = {"places": {}, "sprites": {}, "numbers": {}}
    turning = []
    for name, text in sorted(program.items()):
        code = COMMENT.sub("", text)
        reached = reaches(text, said["LEFT"])
        fields = [one for one in reached if "->" in one]
        places = [one for one in reached if one not in fields]
        if places or fields:
            found["places" if places else "sprites"][name] = reached
        elif name in taking or calls.search(code):
            found["numbers"][name] = sorted({one[:-1] for one in calls.findall(code)} or {name})
        elif re.search(r"\b(?:cell_column|cell_row|colour_palette)\(", code):
            turning.append(name)
    kept = {**said["KEPT"], **runpy.run_path(str(ROOT / "tools/plain_rules/native_after_cells.py"))["KEPT"]}
    left = {name: what for one in found.values() for name, what in one.items() if name not in kept}
    for kind, functions in found.items():
        print(f"{kind:8} {len(functions):4} functions" + (f", {sum(name in kept for name in functions)} of them kept" if functions else ""))
        if names:
            for name, what in functions.items():
                print(f"    {name}: {kept.get(name) or ', '.join(what)}")
    total = sum(map(len, found.values()))
    print(f"check_screen: {total} of {len(program)} functions reach the screen but by its layer or say a cell by its number: "
          f"{total - len(left)} kept, each with its why, {len(left)} left; {len(turning)} more take a number of the data or of a "
          "variable to its cell")
    return 1 if left else 0


if __name__ == "__main__":
    sys.exit(main())
