# license:BSD-3-Clause
# copyright-holders:Sebastian Toyos
"""
Name:        check_story_places.py
Description: whether the C knows each variable that the stories' scripts, the test mode's pages and the profiles' texts name
Version:     0.2.0
Created:     31-12-2026
Modified:    31-12-2026
Author:      Sebastian Toyos

Some of the program's data name a variable of the game's, by a "name" line in the assets (tools/data_names.py) that the loader turns into
a number (runtime/include/game/data_names.h): six operations of a story's script (the one that waits for an object, the two that walk to
one, the two that face one, and the one that sets a byte), the cursor of each page of the test mode, and the count that types a profile's
text. The C has a switch over those numbers. This reads every one of those texts from its start to its end and says which name is where
the C reads none, which place that the C reads as a name has none, which name the C has no case for, which case nobody asks for, and which
case goes to another variable than the one its name says. The loader's lists of names are looked at too: each is in the enum's order, and has
every name that tools/data_names.py gives.

    python tools/check_story_places.py [the folder of the C]
"""
import re
import sys
from collections import Counter, defaultdict
from pathlib import Path

import data_names

HERE = Path(__file__).resolve().parent.parent
LAST = "HALT"          # (the operation after which the C reads no more: STOP is the actor's, and the script goes on)
OBJECT = re.compile(r"objects\[(\d+)\]\.(.+)")


def pieces_of(path, kinds):
    """{a piece's name: [a byte, or (a name,) and None for its two]} of the pieces of those kinds"""
    pieces, name = {}, None
    for line in path.read_text(encoding="ascii").split("\n"):
        head = re.match(r"\[(\w+)\] (.*)", line)
        if head:
            name = head[1] if head[2] in kinds else None
            if name:
                pieces[name] = []
        elif name and line.startswith("u8 "):
            pieces[name] += bytes.fromhex(line[3:])
        elif name and line.startswith("name "):
            pieces[name] += [(line[5:].strip(),), None]
        elif name and line.startswith("text "):
            pieces[name] += [int(one[2:], 16) if len(one) > 1 else ord(one) for one in re.findall(r"\\x\w\w|.", line[6:-1])]
        elif name and line.strip():
            sys.exit(f"{name}: a line that is not one of a text's: {line}")
    return pieces


def script_starts(path):
    """[(piece, offset)] of the table of the stories' scripts"""
    table = re.search(r"^\[story_scripts\][^\n]*\n((?:.+\n)+)", path.read_text(encoding="ascii"), re.M)
    return [(piece, int(more or "0", 16)) for piece, more in re.findall(r"^ref (\w+)(?:\+(\w+))?", table[1], re.M)]


class Texts:
    """What the texts name, by the C's function that reads it, and what is out of its place"""

    def __init__(self):
        self.names, self.wrong, self.seen = defaultdict(Counter), [], set()

    def name(self, function, piece, data, at):
        if not isinstance(data[at], tuple):
            self.wrong.append(f"{piece}+{at:X}: the C reads a name there, and the text has {data[at]:02X}")
            return
        self.seen.add((piece, at))
        self.names[function][data[at][0]] += 1

    def scripts(self, folder, numbers):
        """How many operations there are, from each script's first to its last"""
        pieces, read, operations = pieces_of(folder / "stories.txt", ("story script",)), set(), 0
        starts = script_starts(folder / "stories.txt")
        for piece, at in starts:
            if piece.startswith("code_"):
                continue
            data = pieces[piece]
            while at < len(data) and (piece, at) not in read:
                read.add((piece, at))
                if isinstance(data[at], tuple) or data[at] is None:
                    self.wrong.append(f"{piece}+{at:X}: a name where an operation starts")
                    break
                if data[at] == data_names.STORY_END:
                    break
                name = numbers.get(data[at] & ~data_names.STORY_MARK)
                if name is None:
                    self.wrong.append(f"{piece}+{at:X}: no operation {data[at]:02X}")
                    break
                size, operations = data_names.STORY_OPERATIONS[name], operations + 1
                if at + 1 + size > len(data):
                    self.wrong.append(f"{piece}+{at:X}: {name} goes past the script's end")
                    break
                if name in data_names.STORY_NAMES:
                    self.name("set_named" if name == "SET_VARIABLE" else "object_named", piece, data, at + 1 + data_names.STORY_NAMES[name][0])
                at += 1 + size
                if name == LAST:
                    break
        self.out_of_place(pieces)
        return operations, len(starts), len(pieces), [piece for piece, _ in starts if piece.startswith("code_")]

    def pages(self, folder):
        pieces = pieces_of(folder / "texts.txt", ("test mode page",))
        for piece, data in pieces.items():
            at = 0
            while at < len(data):
                byte, at = data[at], at + 1
                if byte < data_names.TEXT_CELL:
                    at += 1
                elif byte == data_names.TEXT_VARIABLE:
                    self.name("test_print", piece, data, at)
                    at += 2
                elif byte in (data_names.TEXT_COMMANDS, data_names.TEXT_WORDS):
                    self.name("test_open_page", piece, data, at + 1)
                    break
        self.out_of_place(pieces)
        return len(pieces)

    def profiles(self, folder):
        pieces = pieces_of(folder / "texts.txt", ("profile text",))
        for piece, data in pieces.items():
            self.name("attract_type_profile_text", piece, data, 0)
        self.out_of_place(pieces)
        return len(pieces)

    def out_of_place(self, pieces):
        self.wrong += [f"{piece}+{at:X}: {one[0]}, where the C reads no name" for piece, data in pieces.items()
                       for at, one in enumerate(data) if isinstance(one, tuple) and (piece, at) not in self.seen]


def field_of(text):
    """The C's name for a field as the assets have it"""
    name, _, half = text.partition(".")
    return f"{'LOW' if half == 'low' else 'HIGH'}_BYTE(object->{name})" if half else f"object->{name}"


def constant_of(text):
    """The C's number for a name of the assets"""
    said = OBJECT.fullmatch(text)
    if not said:
        return "NAME_" + text.upper()
    return f"NAME_OF_FIELD({said[1]}, {field_constant(said[2])})"


def field_constant(field):
    child = re.fullmatch(r"children\[(\d)\]", field)
    return f"FIELD_CHILD_{int(child[1]) + 1}" if child else "FIELD_" + field.replace(".", "_").upper()


def cases_of(source, function, line):
    """{a case's constant: what the C goes to there}: the lines under it that are as 'line' says"""
    text = "\n".join(path.read_text(encoding="utf-8") for path in sorted(source.rglob("*.[ch]")))
    body = re.search(rf"^[a-z][^\n;]*\b{function}\([^\n;]*\)\n\{{\n(.*?)^\}}", text, re.S | re.M)
    if not body:
        sys.exit(f"the C has no {function}")
    return dict(re.findall(rf"\b(?:case (NAME_OF_FIELD\(\d+, \w+\)|\w+)|default):\n\s*{line}", body[1])), body[1]


def loader_lists():
    """What the loader's names and the header's numbers do not agree on"""
    header = (HERE / "runtime/include/game/data_names.h").read_text(encoding="utf-8")
    loader = (HERE / "runtime/src/assets.c").read_text(encoding="utf-8")
    wrong, lists = [], {}
    for name, said in (("data_name", "VARIABLES"), ("data_field_name", "FIELDS")):
        numbers = re.findall(r"^\t(\w+)", re.search(rf"enum {name}\n\{{\n(.*?)\}};", header, re.S)[1], re.M)[:-1]     # (the last is how many)
        texts = re.findall(r'"([^"]+)"', re.search(rf"const {said}\[\w+\] = \{{(.*?)\}};", loader, re.S)[1])
        lists[said] = texts
        wanted = [constant_of(text) if said == "VARIABLES" else field_constant(text) for text in texts]
        if numbers != ["NAME_NONE"] * (said == "VARIABLES") + wanted:
            wrong.append(f"the loader's {said} are not the header's {name}, one by one")
    for text in [*data_names.LINKS.values(), *data_names.VARIABLES.values()]:
        said = OBJECT.fullmatch(text)
        if said[2] not in lists["FIELDS"] if said else text not in lists["VARIABLES"]:
            wrong.append(f"the loader does not know {text}")
    return wrong


def main():
    source = Path(sys.argv[1]) if len(sys.argv) > 1 else HERE / "src"
    folder = HERE / "assets/data"
    numbers = {int(value, 0): name for name, value in
               re.findall(r"\bSTORY_ACTOR_(\w+) = (\w+)", (source / "ram.h").read_text(encoding="utf-8")) if name in data_names.STORY_OPERATIONS}
    if [numbers.get(number) for number in range(len(numbers))] != list(data_names.STORY_OPERATIONS):
        sys.exit("the C's operations of a story's script are not data_names.py's")
    texts = Texts()
    operations, starts, scripts, code = texts.scripts(folder, numbers)
    pages, profiles = texts.pages(folder), texts.profiles(folder)
    wrong = texts.wrong + loader_lists()
    for function, line in (("object_named", r"return (.*?);"), ("set_named", r"(.*?) = value;"),
                           ("test_open_page", r"game\.test_menu_cursor_variable = &(.*?);")):
        found, (cases, _) = texts.names[function], cases_of(source, function, line)
        print(f"{function}: " + ", ".join(f"{name} ({many})" for name, many in sorted(found.items())))
        asked = set()
        for name in sorted(found):
            said, constant, goes = OBJECT.fullmatch(name), constant_of(name), "game." + name
            if function == "set_named" and said:                   # (the object's number and the field, apart)
                constant, goes = field_constant(said[2]), field_of(said[2])
            asked.add(constant)
            has = cases.get(constant, cases.get("") if function == "test_open_page" else None)
            # (a field of a kind of object's own is in its view)
            if has is None:
                wrong.append(f"{function}: the C has no case for {name}")
            elif has != goes and re.sub(r"(objects\[\d+\]\.)\w+\.", r"\1", has) != goes:
                wrong.append(f"{function}: the C goes to {has} for {name}")
        wrong += [f"{function}: nobody asks for {constant}" for constant in sorted(set(cases) - asked - {""})]
    # (one of the two is asked for, and the other is what is left)
    _, body = cases_of(source, "attract_type_profile_text", "")
    counts = texts.names["attract_type_profile_text"]
    print("attract_type_profile_text: " + ", ".join(f"{name} ({many})" for name, many in sorted(counts.items())))
    if set(counts) != {"profile_typed", "profile_alias_typed"} or \
            "== NAME_PROFILE_TYPED ? &game.profile_typed : &game.profile_alias_typed;" not in body:
        wrong.append("attract_type_profile_text does not take one of the two counts by the text's name")
    # (the two pages of the sounds print one, which are the board's: the game's own printer goes past it)
    print("test_print: " + ", ".join(f"{name} ({many})" for name, many in sorted(texts.names["test_print"].items())))
    print("".join(f"{piece}: no script, the program has code there\n" for piece in code), end="")
    print("".join(f"  {line}\n" for line in wrong), end="")
    print(f"{starts - len(code)} scripts of {scripts} pieces, {operations} operations read; {pages} pages, {profiles} profiles; "
          f"{len(wrong)} wrong")
    sys.exit(bool(wrong))


if __name__ == "__main__":
    main()
