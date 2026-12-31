# license:BSD-3-Clause
# copyright-holders:Sebastian Toyos
"""
Name:        check_data_places.py
Description: the functions of the C that still know a place of the program's ROM, or one of its banks, by its number
Version:     0.1.0
Created:     30-12-2026
Modified:    30-12-2026
Author:      Sebastian Toyos

    python tools/check_data_places.py [DIR] [--list] [--kinds]

DIR is the C to look at (src by default), without its board/ and sound/. What counts, each a way in which a function has a
place of the ROM and not the data by name:

  read       a record or a list read at a place the function has: DATA_OF, LIST_OF, DATA_LIST, DATA_BESIDE, DATA_AT, and the
             header's macros over data_record (SPAWN(place)...), data_at, DATA8..., TABLE8...
  kept       the place of some data taken as a number, for a variable to keep (data_place), or made a pointer (OBJECT(...))
  bank       a bank said by its number or name (X_DATA), read from a table (->bank, x_banks[...]) or kept (window_bank...)
  number     NAME_ADDRESS, BANK_WINDOW, IN_PAGE, a number made a pointer
  link       a field of the state that keeps where it is in the data (plain_rules/by_name.py), used without its functions; one
             that keeps an object there instead (its place in the work RAM) is not the data's. One that ram.h has as a
             pointer (decompiler/native.py) is no number, and is used as it is

A macro or an inline function of the headers that does one of them counts in every function that uses it. Gives the count by
kind, the functions with any, and with --list each line.
"""
import re
import sys
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
from plain_rules.by_name import LINKS  # noqa: E402

KINDS = {
    "read": r"\b(?:DATA_OF|LIST_OF|DATA_LIST|DATA_BESIDE|DATA_AT|data_record\w*|data_list\w*|data_at|program_data|data8|data16|"
            r"DATA8S?|DATA16S?|TABLE8|TABLE16)\s*\(",
    "kept": r"\bdata_place\s*\(",
    "bank": r"\b[A-Z][A-Z0-9_]*_DATA\b|(?:->|\.)bank\b|\b\w+_banks\b\s*\[|\bwindow_bank\b|\bmap_bank\b|\bpalette_request_saved_bank\b",
    "number": r"\b\w+_ADDRESS\b(?!\()|\bBANK_WINDOW\b|\bIN_PAGE\s*\(|\((?:const )?(?:struct )?\w+ \*+(?: ?const)?\)\s*\(?0x[0-9A-Fa-f]+",
}
OF_LINKS = {name for *_, name, _ in LINKS} | {f"{name}_of" for *_, name, _ in LINKS} | {f"set_{name}" for *_, name, _ in LINKS}
# (a link of the state to an object, not to the data; and the field of a record of the data, which is a pointer)
OF_OBJECT = re.compile(r"\bOBJECT(?:_VARIABLE)?\(|\bADDRESS\(|= 0;")
CONSTANT = re.compile(r"\bconst struct \w+ \*(?:const )?(\w+)")
# (a name of the C that ends as a bank's and is none: a macro of the headers over the memory)
NOT_BANKS = {"MEMORY_DATA", "GAME_WORK_RAM_DATA"}


def numbers_kept(folder):
    """The LINKS that ram.h has as a number"""
    blocks = dict(re.findall(r"^struct (\w+)\n\{\n(.*?)^\}", (folder / "ram.h").read_text(encoding="utf-8"), re.S | re.M))
    for record, field, *more in LINKS:
        name = field.rpartition(".")[2]
        inside = blocks.get(record or "game", "")
        if not re.search(rf"^\t+const [\w ]+ \*{name};", inside, re.M) or re.search(rf"^\t+u?int\d+_t {name};", inside, re.M):
            yield record, field, *more


START = re.compile(r"^(?!typedef|struct \w+$|#|/|\s|\}|\{)[\w].*?\b(\w+)\((?!.*;\s*$)")
COMMENT = re.compile(r"/\*.*?\*/|//[^\n]*|\"(?:[^\"\\]|\\.)*\"", re.S)


def bare_text(path):
    """The file without its comments and strings, each as many lines as it had"""
    return COMMENT.sub(lambda m: "\n" * m.group().count("\n") or " ", path.read_text(encoding="utf-8"))


def functions(text):
    """(name, first line, body) of every function"""
    lines, at = text.split("\n"), 0
    while at < len(lines):
        match = START.match(lines[at])
        if match:
            end = at
            while end < len(lines) and lines[end] != "{" and not lines[end].endswith(";"):
                end += 1
            if end < len(lines) and lines[end] == "{":
                stop = end
                while lines[stop] != "}":
                    stop += 1
                yield match.group(1), at + 1, lines[at:stop + 1]
                at = stop
        at += 1


def header_names(folder):
    """The macros and inline functions of the C's headers over any of the kinds: {name: kinds}"""
    found, bodies = {}, {}
    for path in sorted(folder.glob("*.h")):
        text = bare_text(path).replace("\\\n", " ")
        for match in re.finditer(r"^#define (\w+)(?:\([^)]*\))?[ \t]+(.+)$", text, re.M):
            bodies[match.group(1)] = match.group(2)
        for name, _, body in functions(text):
            bodies[name] = "\n".join(body[1:])
    changed = True
    while changed:
        changed = False
        for name, body in bodies.items():
            kinds = {kind for kind, pattern in KINDS.items() if any(m not in NOT_BANKS for m in re.findall(pattern, body))}
            for used in set(re.findall(r"\b\w+\b", body)) & found.keys() - {name}:
                kinds |= found[used]
            if kinds - found.get(name, set()):
                found[name] = found.get(name, set()) | kinds
                changed = True
    return {name: kinds for name, kinds in found.items() if not re.search(r"_ADDRESS$|_DATA$", name) and name not in OF_LINKS}


def look(folder):
    """{kind: [(file, line, function, text)]} and how many functions were looked at"""
    kept = [re.escape(field) for _, field, *_ in numbers_kept(folder)]
    KINDS["link"] = rf"\b\w+(?:->|\.)(?:{'|'.join(kept) or '$'})\b"
    headers = header_names(folder)
    words = re.compile(r"\b(" + "|".join(map(re.escape, sorted(headers))) + r")\b") if headers else None
    found, count = defaultdict(list), 0
    for path in sorted(folder.rglob("*.c")):
        file = path.relative_to(folder).as_posix()
        if file.startswith(("board/", "sound/")) or file in ("table.c", "ram_places.c"):
            continue
        for name, first, body in functions(bare_text(path)):
            count += 1
            constant = set(CONSTANT.findall("\n".join(body)))
            for number, line in enumerate(body):
                for kind, pattern in KINDS.items():
                    for match in re.findall(pattern, line):
                        if kind == "link" and (OF_OBJECT.search(line) or re.match(r"\w+", match).group() in constant):
                            continue
                        if match not in NOT_BANKS:
                            found[kind].append((file, first + number, name, line.strip()))
                for match in words.findall(line) if words else ():
                    for kind in sorted(headers[match]):
                        found[kind].append((file, first + number, name, line.strip()))
    return found, count


def main():
    options = {word for word in sys.argv[1:] if word.startswith("--")}
    folder = Path(next((word for word in sys.argv[1:] if not word.startswith("--")), ROOT / "src")).resolve()
    found, count = look(folder)
    everything = {(file, name) for lines in found.values() for file, _, name, _ in lines}
    print(f"{len(LINKS) - len(list(numbers_kept(folder)))} of the {len(LINKS)} links to the data are pointers")
    for kind in KINDS:
        print(f"{kind:8} {len(found[kind]):5} in {len({line[2] for line in found[kind]}):4} functions")
    print(f"{len(everything)} functions of the {count} looked at know a place or a bank of the ROM")
    if "--list" in options:
        for kind in KINDS:
            for file, line, name, text in found[kind]:
                print(f"{kind}: {file}:{line} {name}: {text[:170]}")
    if "--functions" in options:
        for file, name in sorted(everything):
            print(file, name)


if __name__ == "__main__":
    main()
