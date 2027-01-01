# license:BSD-3-Clause
# copyright-holders:Sebastian Toyos
"""
Name:        check_loaded_data.py
Description: the game's data as the runtime loads them, against the ROM set's
Version:     0.1.0
Created:     31-12-2026
Modified:    31-12-2026
Author:      Sebastian Toyos

    python tools/check_loaded_data.py [DIR] [--big-endian] [--fault]

Two steps, each run by the runtime's own C in tools/c_model.py (loaded_assets.py), and the numbers the C itself has of the data:

  the assets  what runtime/src/assets.c makes of assets/data: every byte is the ROM's at the place the extractor took it from
              (build/data_places.txt), and every link leads to the piece the ROM's two bytes there lead to. Those two are the
              ROM's in a whole set of data and in the last one, where what they lead to is in the same or in the last, and 0
              elsewhere. No link is where the ROM has FFFF: that is an entry that leads to nothing. What a map has for a
              strip past its ends is a number where the ROM's two bytes there lead to the memory: those two. The assets leave out the bank
              of a link that has it beside it: those bytes are 0, and are counted
  the names   the words that say an object or a variable of the game's (tools/data_names.py): the number the loader gives is that of
              what the original has at the ROM's place, by the header the C has them from (runtime/include/game/data_names.h). The name of
              one the game does not ask for is 0
  the tables  what runtime/src/program_data.c makes of them for the C of DIR (src by default): every number of every record
              is the assets', in the computer's order, and every pointer leads to what the link there does
  nobody      the place a boss goes to with nobody to go to (NOBODY, tools/plain_rules/by_name.py), in the C of DIR: the ROM's
              bytes after the table the original takes for an object

With --fault a byte, a link, a name, a number of a record, a pointer and one of those places are changed first: it has to find the six. Needs
the player's ROM set in rom/.
"""
import argparse
import re
import runpy
import sys
import time
from pathlib import Path

import data_assets
import data_names
import data_records
import simpsons_rom as rom
from loaded_assets import BASE, LAST_SET, NUMBER, SET, SLACK, Made, loaded, named_words

ROOT = Path(__file__).resolve().parent.parent
NOBODY_X, NOBODY_Y = 0x0C, 0x11     # (an object's x and y in the original's record, each a word, its high byte first)


def places_of(names):
    """The program's place of each stretch's first byte"""
    where, found = data_assets.read_places(ROOT / "build/data_places.txt"), {}
    for name, (stretch, at, _) in names.items():
        if found.setdefault(stretch, where[name] - at) != where[name] - at:
            raise SystemExit(f"{name} is not beside the pieces of its stretch")
    return found


def check_assets(stretches, names, first, image, named):
    """(what is not as the ROM has it, bytes, links, banks left out). ('named': the bytes of what says an object or a variable)"""
    given = {(stretch, place) for stretch, at, length in names.values() for place in range(at, at + length)}
    wrong, count, linked, banks = [], 0, 0, 0
    last = names[LAST_SET][0]
    for stretch, (data, links, _) in enumerate(stretches):
        base = first[stretch]
        seen = stretch == last or len(data) == SET
        for at, of, number in links:
            if of == NUMBER:    # (before a bank's first byte is the end of the memory, 0)
                linked, place = linked + 1, base + at
                word = image[place] << 8 | image[place + 1] if place % 0x2000 != 0x1FFE else 0
                if number != word or word >= 0x6000:
                    wrong.append(f"the number at {place:06X} is {number:04X}, the ROM's {word:04X}")
        links = [link for link in links if link[1] != NUMBER]
        words = {at + byte: seen and of in (stretch, last) for at, of, _ in links for byte in (0, 1)}
        leads = {at: (first[of] + to) // 0x2000 for at, of, to in links}
        for at, byte in enumerate(data):
            if (stretch, at) not in given:          # (the original's code there: none of the data)
                if byte:
                    wrong.append(f"the byte at {base + at:06X} is {byte:02X}, and no piece gives it")
                continue
            count += 1
            original = image[base + at]
            if (stretch, at) in named:              # (check_names looks at it)
                continue
            if at in words:
                same = byte == (original if words[at] else 0)
            elif byte == 0 != original and original in (leads.get(at - 2), leads.get(at + 3)):
                same, banks = True, banks + 1
            else:
                same = byte == original
            if not same:
                wrong.append(f"the byte at {base + at:06X} is {byte:02X}, the ROM's {original:02X}")
        for at, of, to in links:
            linked += 1
            place, word = first[of] + to, image[base + at] << 8 | image[base + at + 1]
            # (as the CPU sees it, as a bank and a place in it, or the end of a bank by the address after it)
            if word == 0xFFFF:
                wrong.append(f"the link at {base + at:06X} leads to {place:06X}: the ROM has FFFF there, which is none")
            elif word not in (data_assets.cpu_of(place), place // 0x2000 << 8 | place % 0x2000) and (place % 0x2000 or word != 0x8000):
                wrong.append(f"the link at {base + at:06X} leads to {place:06X}, the ROM's says {word:04X}")
    return wrong, count, linked, banks


def place_of(number, constants):
    """The original's place of what the game calls by a number of data_names.h, None if it is nobody's"""
    if number >> 8:
        field = constants["data_field_name"].get(number & 0xFF, "").removeprefix("FIELD_").lower()
        field = re.sub(r"_(low|high)$", r".\1", re.sub(r"^child_(\d)$", lambda child: f"children[{int(child[1]) - 1}]", field))
        return data_names.PLACES.get(f"objects[{(number >> 8) - 1}].{field}")
    return data_names.PLACES.get(constants["data_name"].get(number, "").removeprefix("NAME_").lower())


def check_names(stretches, names, first, image, words):
    """What of the words that say an object or a variable is not what the ROM's says"""
    header = (ROOT / "runtime/include/game/data_names.h").read_text(encoding="utf-8")
    constants = {name: dict(enumerate(re.findall(r"^\t(\w+)", body, re.M))) for name, body in re.findall(r"enum (\w+)\n\{\n(.*?)\};", header, re.S)}
    wrong = []
    for piece, inside, kind, text in words:
        stretch, at, _ = names[piece]
        at += inside
        number = int.from_bytes(stretches[stretch][0][at:at + 2], "big")
        place = int.from_bytes(image[first[stretch] + at:first[stretch] + at + 2], "big")
        if kind == "object":
            same = place == (0xFFFF if number == 0xFFFF else data_names.FIRST_OBJECT + data_names.OBJECT_BYTES * number)
        elif kind == "unread":
            same = number == 0 and data_names.PLACES[text] == place
        else:
            same = place_of(number, constants) == place
        if not same:
            wrong.append(f"{piece}+{inside:X}: {kind} {text} is {number:04X}, the ROM's place {place:04X}")
    return wrong


def check_tables(made, memory):
    """(what is not as the assets have it, records, pointers, links that are none)"""
    wrong, records, pointers, none = [], 0, 0, 0
    order = made.order

    def number(place, size):
        return int.from_bytes(memory[place - BASE:place - BASE + size], order)
    for kind, stretch, first, end, start in made.views:
        name, size, there, parts = made.kinds[kind]
        # (a view may begin before its stretch, and its last record has nothing of what is more than SLACK after it: make_records)
        data = bytes(SLACK) + made.data[stretch][0] + made.after(stretch)[:SLACK] + bytes(size + 1)
        links = {at: (of, to) for at, of, to in made.data[stretch][1] if of != NUMBER}
        past_ends = {at: to for at, of, to in made.data[stretch][1] if of == NUMBER}
        for at, record in zip(range(first, end, size), range(start, start + (end - first) // size * there, there)):
            records += 1
            if not parts:
                if number(record, size) != int.from_bytes(data[SLACK + at:SLACK + at + size], "big"):
                    wrong.append(f"{name} at {stretch}:{at:X} is not the assets'")
                continue
            for in_c, inside, bytes_, _, past, mask, value in parts:
                if bytes_ == 2 and at + inside in past_ends:
                    same = number(record + in_c, 2) == past_ends[at + inside]
                elif bytes_ and bytes_ != 0xFF:
                    same = number(record + in_c, bytes_) == int.from_bytes(data[SLACK + at + inside:SLACK + at + inside + bytes_], "big")
                elif bytes_ == 0xFF:
                    pointers += 1
                    same = made.place(number(record + in_c, 4)) == (stretch, at + past)
                elif data[SLACK + at] & mask != value:
                    continue
                else:
                    pointer, link = number(record + in_c, 4), links.get(at + inside)
                    pointers, none = pointers + (link is not None), none + (link is None)
                    same = pointer == 0 if link is None else made.place(pointer) == (link[0], link[1] + past)
                    if link and link[1] + past > len(made.data[link[0]][0]):      # (a record that is none: past its table's end)
                        same = pointer == made.starts[link[0]] + link[1] + past
                if not same:
                    wrong.append(f"{name} at {stretch}:{at:X}, its {in_c:X}, is not the assets'")
    return wrong, records, pointers, none


def check_kinds(made, folder):
    """The tables whose pointer in ram.h is not to the kind of record table.c loads them as"""
    wrong, kinds = [], dict(re.findall(r'^\t\{ "(\w+)", &\w+, (\w+) \},', (folder / "table.c").read_text(encoding="ascii"), re.M))
    types = dict(re.findall(r"^#define (\w+) \(\(const (?:struct )?(\w+ \*+)\)\(?\w+_data\)", (folder / "ram.h").read_text(encoding="ascii"), re.M))
    for name in made.tables:
        of, stars = types.get(name, "none -").split()
        of = {"uint8_t": "bytes", "int8_t": "bytes", "uint16_t": "words", "int16_t": "words"}.get(of, "bytes" if of in data_records.BYTES else of)
        if kinds[name] != ("DATA_" if len(stars) == 1 else "LIST_" * (len(stars) - 1)) + of.upper():
            wrong.append(f"{name} is a pointer to {of} {stars}, and is loaded as {kinds[name]}")
    return wrong


def check_nobody(folder, image, fault):
    """What the C says of nobody's place that is not in the ROM where the original reads it"""
    rules = runpy.run_path(str(ROOT / "tools" / "plain_rules" / "by_name.py"))["NOBODY"]
    places = data_assets.read_places(ROOT / "build" / "data_places.txt")
    found, function = {}, None
    for path in sorted(folder.rglob("*.c")):
        for line in path.read_text(encoding="ascii").splitlines():
            head = re.match(r"[a-z][\w ]*[ *](\w+)\(.*\)$", line)
            function = head.group(1) if head else function
            said = re.match(r"\s*nobody\.([xy]) = (\w+);$", line)
            if said:
                found.setdefault(function, {})[said.group(1)] = int(said.group(2), 0)
    if fault:
        next(iter(found.values()))["y"] ^= 1
    wrong = [f"{name}: the C has {'a' if name in found else 'no'} place of nobody's, the rules {'one' if name in rules else 'none'}"
             for name in sorted(set(found) ^ set(rules))]
    for name in sorted(set(found) & set(rules)):
        table, after, _, _ = rules[name]
        for field, offset in (("x", NOBODY_X), ("y", NOBODY_Y)):
            place = places[table] + after + offset
            number = int.from_bytes(image[place:place + 2], "big")
            if found[name].get(field) != number:
                wrong.append(f"{name}: nobody's {field} is {found[name].get(field, 0):04X}, the ROM has {number:04X} at {place:06X}")
    return wrong, len(found)


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("folder", nargs="?", type=Path, default=ROOT / "src")
    parser.add_argument("--big-endian", action="store_true")
    parser.add_argument("--fault", action="store_true")
    options = parser.parse_args()
    sys.setrecursionlimit(20000)
    started = time.time()
    image = rom.build_program(rom.load_set(ROOT / "rom"))
    stretches, names = loaded()
    if options.fault:
        data, links, ends = stretches[3]
        stretches[3] = bytes([data[0] ^ 1]) + data[1:], links, ends
        many = next(index for index, one in enumerate(stretches) if len(one[1]) > 2)
        at, of, to = stretches[many][1][1]
        stretches[many][1][1] = at, of, to + 1
    words, first = named_words(), places_of(names)
    if options.fault:
        piece, inside = next((piece, inside) for piece, inside, kind, *_ in words if kind == "name" and piece.startswith("story"))
        stretch, at, _ = names[piece]
        data, links, ends = stretches[stretch]
        stretches[stretch] = data[:at + inside + 1] + bytes([data[at + inside + 1] ^ 3]) + data[at + inside + 2:], links, ends
    named = {(names[piece][0], names[piece][1] + inside + byte) for piece, inside, *_ in words for byte in (0, 1)}
    wrong, count, linked, banks = check_assets(stretches, names, first, image, named)
    print(f"the assets: {len(names)} pieces, {count} bytes and {linked} links, {banks} banks left out: {len(wrong)} not the ROM's")
    called = check_names(stretches, names, first, image, words)
    many = {kind: sum(one == kind for _, _, one, _ in words) for kind in data_assets.NAMED}
    print(f"the names: {many['object']} objects, {many['name']} variables and {many['unread']} that nobody asks for: "
          f"{len(called)} not what the ROM's place has")
    made = Made(options.folder.resolve(), options.big_endian)
    memory = bytearray(made.bytes)
    if options.fault:
        plain = next(view for view in made.views if not made.kinds[view[0]][3])
        memory[plain[4] - BASE] ^= 1
        kind, *_, records = next(view for view in made.views if made.kinds[view[0]][0] == "list_animation_frame")
        memory[records - BASE + 64 * made.kinds[kind][2] + 1] ^= 1
    also, records, pointers, none = check_tables(made, memory)
    print(f"the tables: {len(made.tables)} of {len(made.kinds)} kinds of record, {records} records in {len(made.views)} views, "
          f"{pointers} pointers, {none} that lead to nothing: {len(also)} not the assets'; {time.time() - started:.0f} s")
    types = check_kinds(made, options.folder)
    print(f"the tables' types: {len(made.tables)}, {len(types)} not as they are loaded")
    nobody, functions = check_nobody(options.folder, image, options.fault)
    print(f"nobody's places: {functions} functions, {len(nobody)} not the ROM's")
    for line in (wrong + called + also + types + nobody)[:12]:
        print("  " + line)
    return 1 if wrong or called or also or types or nobody else 0


if __name__ == "__main__":
    sys.exit(main())
