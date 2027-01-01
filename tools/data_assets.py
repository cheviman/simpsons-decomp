"""
Name:        data_assets.py
Description: the 053248 program's data as text by subject, every piece by name, and back byte for byte
Version:     0.1.0
Created:     06-11-2026
Modified:    11-11-2026
Author:      Sebastian Toyos

For tools/extract_assets.py, which writes them into assets/data. Every byte of the program that is not code is in a
piece: what tools/data_walk.py walks (animations, sprite lists, maps, tile blocks, palettes, texts, scripts...), the
tables of code addresses the static analysis reads, the vectors, the fill, and what nothing explains yet. A piece is
one walked span, or a run of bytes of one class, named by the symbols.txt name it starts at, else by what names it
in the program (name_pieces): the function whose instructions name its place, the named piece that points at it
(an entry of a table by its index), the named piece it follows (its rest, its fill), the function whose code it is.
A piece is written as lines of typed items, which give its bytes back in order:

    u8 0A 00 ...                      bytes, hex
    sprite CODE COLOUR ATTRIBUTES X Y  a sprite of a sprite list (CODE: 16 bits, bit 15 its flip)
    frame SPRITES TIME LIST           an animation's frame: its sprite count less one and flags, how long, its list
                                      (a ref, or its address in hex when no piece starts there)
    end FLAGS ARGUMENT ADDRESS        an animation's end (80: the next animation, 81: back to a frame), the address
                                      as a ref too
    colours #RRGGBB ...               palette entries, xBGR 555 (5 bits a component: the low 3 bits of each pair of
                                      hex digits are 0), '+' after one whose bit 15 is set
    text "..."                        characters 30-5A as they are ('@' a space), \\xNN any other byte
    ref NAME[+N]                      what an address leads to: a piece, or N bytes into it (or code: code_PLACE), in the
                                      tables of addresses (animation tables, set indexes, text tables, maps...) and
                                      wherever else the data hold one (tools/data_links.py)
    set NAME[+N]                      the same for an address of two bytes that are a bank and a place in it: a kind's
                                      animations
    u16 1234                          a word that leads to nothing the data have
    area REF BYTE                     a scene's map or tile blocks
    load REF PLACE COUNT              a palette set's load: palettes from bank 2D, where in the palette RAM, how many
    setup KIND BOX 1B 27              an object's setup: its kind and animation, its hit box and
                                      the bytes for its fields 1B and 27
    picture PLACE REF                 a tile picture's place: where in the tile RAM, the picture
    demo PLAYERS FRAMES STEP REF...   a demo: its players and frames, the step it plays, each player's inputs (bank 2C)
    s8 -3 +12 ... / s16 -300          signed bytes / words, decimal
    step DX DY / loop BACK NEXT TIMES  an object path's step (2 bytes), and its end: FFFF, where it goes back to, the
                                      path after it, how many times
    past NUMBER NAME[+N]              in a map: the strip the game finds where the map's list has none, before its first one (-1)
    past NUMBER text CELL             or after its last; or that it is the colours of the text layer's tiles, from that cell on (hex).
                                      Neither gives a byte: it is past the end of the piece (past_lines)
    object N                          an object of the game's, by its number, or "callers": the one its function is given
    name NAME                         a variable of the game's, by its name (tools/data_names.py, for both)
    unread NAME                       the same where the game does not ask for it: the name is for who reads the file
    record STRUCT VALUE...            a record of one of symbols.txt's tables, its fields in order (the bytes no field
                                      names, u8): u8 and u16 in hex, s8 and s16 in decimal, a u16 that symbols.txt says
                                      points at a structure as a ref,
                                      and what names an object or a variable (object, name, unread) as in the lines above

files: data/<family>.txt, one a family of kinds (code_read.txt: the fixed program's code the map engines read as
tiles or as a map past a map's edges, tools/data_walk.py's code_read_as_data: data too, for the game has no code); data/structures.txt, the structures the record lines name (a
structure a line: its name and its values' types in byte order, u8 s8 u16 s16 object name), so that the files read back without
symbols.txt; and data/layout.txt: each piece's name, length and family, in their order, with an empty line where one does not
follow the one before it or starts another set of data, and "- LENGTH" where the original has so many bytes of code between two
pieces of the last set (runtime/src/assets.c; what is read past a set's end is of that one). No file says where a piece was in the program: only the tools need it, to
check the assets against the ROM and to write the C by the pieces' names, and have it in build/data_places.txt.
"""
import re
from collections import defaultdict
from pathlib import Path

import data_names

BANK, ALWAYS_THERE = 0x2000, 0x78000     # a set of the program's data, and the place of the last one, which is always there

FAMILIES = {
    "animation": "animations", "unreached animation": "animations", "animation table": "animations",
    "set index": "animations", "animation sets": "animations",
    "sprite list": "sprite_lists",
    "map": "maps", "map strip": "maps", "unreached map": "maps", "scene list": "maps", "scene table": "maps",
    "layer mode list": "maps",
    "tile blocks": "tile_blocks", "unused blocks": "tile_blocks", "block tile flags": "tile_blocks",
    "edge block": "tile_blocks", "map edge row": "maps",
    "palettes": "palettes", "unused palettes": "palettes", "palette sets": "palettes", "palette set table": "palettes",
    "palette effect": "palette_effects", "palette effects": "palette_effects",
    "text": "texts", "text table": "texts", "profile text": "texts", "test mode text": "texts",
    "test mode page": "texts",
    "tile picture": "screens", "tile picture place": "screens", "tile picture table": "screens",
    "spawn list": "spawns", "spawn list table": "spawns",
    "story script": "stories", "story script table": "stories",
    "object path": "objects", "path starts": "objects", "enemy behaviour": "objects", "object setup": "objects",
    "hit box": "objects", "object start": "objects", "child object": "objects",
    "demo": "demos", "demo inputs": "demos", "demo table": "demos",
}
COLOUR = re.compile(r"#([0-9A-Fa-f]{6})(\+?)")
STRUCT_LINE = re.compile(r"struct\s+(\w+)\s+([0-9A-Fa-f]+)\b")
FIELD_LINE = re.compile(r"field\s+(\w+)\s+([0-9A-Fa-f]+)\s+\w+\s+([us](?:8|16))(?:\[([0-9A-Fa-f]*)\])?(?:\s+(\w+))?")
TABLE_LINE = re.compile(r"([0-9A-Fa-f]{6})\s+table\s+(\w+)\[(\d+)\]\s+(\w+)(?:\s+(\w+))?")
TYPE_SIZES = {"u8": 1, "s8": 1, "u16": 2, "s16": 2, "object": 2, "unread": 2}
NAMED = ("object", "name", "unread")    # (what says an object or a variable: data_names.py)
TEXT = re.compile(r'"((?:[^"\\]|\\.)*)"')


# ---- the typed lines ----

def hex_lines(data, label="u8", per_line=16):
    return [f"{label} " + " ".join(f"{byte:02X}" for byte in data[at:at + per_line]) for at in range(0, len(data), per_line)]


def sprite_lines(data):
    lines = []
    whole = len(data) // 6 * 6
    for at in range(0, whole, 6):
        lines.append(f"sprite {data[at] << 8 | data[at + 1]:04X} {data[at + 2]:02X} {data[at + 3]:02X} "
                     f"{data[at + 4]:02X} {data[at + 5]:02X}")
    return lines + hex_lines(data[whole:])


def animation_lines(data, place=None, resolve=None):
    lines = []
    whole = len(data) // 4 * 4
    for at in range(0, whole, 4):
        kind = "end" if data[at] & 0x80 else "frame"
        word = data[at + 2] << 8 | data[at + 3]
        name = resolve(target_of(word, place)) if resolve is not None and target_of(word, place) is not None else None
        lines.append(f"{kind} {data[at]:02X} {data[at + 1]:02X} {name or f'{word:04X}'}")
    return lines + hex_lines(data[whole:])


def target_of(word, place):
    """The place a CPU address in a piece at 'place' names: its bank's in the window, the fixed program's above"""
    if word >= 0x8000:
        return 0x78000 + word - 0x8000
    if word >= 0x6000 and place is not None and place < 0x78000:
        return place // 0x2000 * 0x2000 + word - 0x6000
    return None


def colour_lines(data):
    lines = []
    whole = len(data) // 2 * 2
    for at in range(0, whole, 32):
        items = []
        for word_at in range(at, min(at + 32, whole), 2):
            value = data[word_at] << 8 | data[word_at + 1]
            red, green, blue = value & 0x1F, value >> 5 & 0x1F, value >> 10 & 0x1F
            items.append(f"#{red << 3:02X}{green << 3:02X}{blue << 3:02X}" + ("+" if value & 0x8000 else ""))
        lines.append("colours " + " ".join(items))
    return lines + hex_lines(data[whole:])


def text_lines(data):
    out = []
    for byte in data:
        if 0x30 <= byte <= 0x5A and byte not in (0x5C,):
            out.append(chr(byte))
        else:
            out.append(f"\\x{byte:02X}")
    return [f'text "{"".join(out[at:at + 64])}"' for at in range(0, len(out), 64)]


# the kinds whose pieces are tables of CPU addresses, each in the piece's bank (or the fixed program)
POINTER_KINDS = {"animation table", "set index", "palette effects", "text table", "spawn list table",
                 "story script table", "map", "palette set table", "demo table", "tile picture table", "scene table"}

# the records whose fields name places: {kind: (line, record size, fields)}, a field "u8" or "u16" (hex) or ("ref",
# where): a CPU address, of a place in the piece's bank (None), in a bank (an int), or in the bank a byte of the record
# gives (("byte", offset)); "bank": the byte that says that bank, which the line leaves out: it goes with the name
RECORD_LINES = {
    "scene list": ("area", 4, (("ref", ("byte", 2)), "bank", "u8")),
    "palette sets": ("load", 5, (("ref", 0x2D), "u16", "u8")),
    "object setup": ("setup", 6, ("u16", ("ref", None), "u8", "u8")),
    "tile picture place": ("picture", 5, ("bank", "u16", ("ref", ("byte", 0)))),
    "demo": ("demo", 12, ("u8", "u16", "u8") + (("ref", 0x2C),) * 4),
}
LINE_FIELDS = {line: fields for line, _, fields in RECORD_LINES.values()}
LINE_FIELDS["loop"] = (("ref", None), ("ref", None), "u8")
# the walked kinds whose records are one of symbols.txt's structures
KIND_STRUCTS = {"spawn list": "spawn", "hit box": "hit_box", "object start": "story_object_start"}
# the kinds the walk gives what it reads without knowing its shape: one of symbols.txt's tables there is written by
# its type
GENERIC_KINDS = {"named table", "loaded table", "indexed table", "value", "record", "constant table"}
PATH_END = 0xFFFF


def cpu_of(place):
    return 0x8000 + place - 0x78000 if place >= 0x78000 else 0x6000 + place % 0x2000


def pointer_lines(data, place, resolve):
    lines = []
    for at in range(0, len(data) - 1, 2):
        word = data[at] << 8 | data[at + 1]
        target = target_of(word, place)
        name = resolve(target) if target is not None else None
        lines.append(f"ref {name}" if name else f"u16 {word:04X}")
    return lines + (hex_lines(data[-1:]) if len(data) % 2 else [])


def in_bank(word, bank):
    """The place a CPU address names with 'bank' in the window (the fixed program's above 8000)"""
    if word >= 0x8000:
        return 0x78000 + word - 0x8000
    if 0x6000 <= word < 0x8000:
        return bank * 0x2000 + word - 0x6000
    return None


def record_lines(data, place, resolve, line, size, fields):
    lines = []
    whole = len(data) // size * size
    for at in range(0, whole, size):
        record, items, offset = data[at:at + size], [], 0
        for field in fields:
            if field == "bank":
                bank = offset
                offset += 1
                continue
            if field == "u8":
                items.append(f"{record[offset]:02X}")
                offset += 1
                continue
            word = record[offset] << 8 | record[offset + 1]
            offset += 2
            name = None
            if field != "u16":
                where = field[1]
                if where is None:
                    target = target_of(word, place)
                elif isinstance(where, int):
                    target = in_bank(word, where)
                else:
                    target = in_bank(word, record[where[1]] & 0x3F)
                name = resolve(target) if target is not None else None
            if name is None and isinstance(field, tuple) and isinstance(field[1], tuple):
                raise SystemExit(f"data: {place + at:06X}: a {line} that leads to nothing, in bank {record[bank]:02X}")
            items.append(name or f"{word:04X}")
        lines.append(f"{line} " + " ".join(items))
    return lines + hex_lines(data[whole:])


FORMATS = {"sprite list": sprite_lines, "animation": animation_lines, "unreached animation": animation_lines,
           "palettes": colour_lines, "unused palettes": colour_lines,
           "text": text_lines, "test mode text": text_lines, "profile text": text_lines, "test mode page": text_lines}


def place_named(item, places):
    """The program's place of a ref: NAME[+N], or code_PLACE"""
    name, _, offset = item.partition("+")
    place = int(name[5:], 16) if name.startswith("code_") else places[name]
    return place + (int(offset, 16) if offset else 0)


def word_of(item, places):
    """A word written as 4 hex digits, or as a ref: the CPU's address of the place"""
    if re.fullmatch(r"[0-9A-Fa-f]{4}", item):
        return int(item, 16)
    return cpu_of(place_named(item, places))


def parse_lines(lines, places=None, layouts=None):
    """The bytes the typed lines give back ('places': {piece name: place}, for the refs; 'layouts': symbols.txt's
    structures, for the records)"""
    out = bytearray()
    for line in lines:
        kind, _, rest = line.partition(" ")
        if kind == "u8":
            out += bytes(int(item, 16) for item in rest.split())
        elif kind == "s8":
            out += bytes(int(item) & 0xFF for item in rest.split())
        elif kind == "s16":
            word = int(rest) & 0xFFFF
            out += bytes((word >> 8, word & 0xFF))
        elif kind == "record":
            struct, *items = rest.split()
            for item, (value, _) in zip(items, layouts.structs[struct]):
                if value == "u8":
                    out.append(int(item, 16))
                elif value == "s8":
                    out.append(int(item) & 0xFF)
                else:
                    word = data_names.word_of(value, item) if value in NAMED else \
                        int(item) & 0xFFFF if value == "s16" else word_of(item, places)
                    out += bytes((word >> 8, word & 0xFF))
        elif kind == "u16":
            word = int(rest, 16)
            out += bytes((word >> 8, word & 0xFF))
        elif kind in NAMED:
            word = data_names.word_of(kind, rest.strip())
            out += bytes((word >> 8, word & 0xFF))
        elif kind == "ref":
            word = word_of(rest.strip(), places)
            out += bytes((word >> 8, word & 0xFF))
        elif kind == "sprite":
            code, colour, attributes, x, y = (int(item, 16) for item in rest.split())
            out += bytes((code >> 8, code & 0xFF, colour, attributes, x, y))
        elif kind in ("frame", "end"):
            flags, argument, address = rest.split()
            word = word_of(address, places)
            out += bytes((int(flags, 16), int(argument, 16), word >> 8, word & 0xFF))
        elif kind == "step":
            out += bytes(int(item, 16) for item in rest.split())
        elif kind == "set":
            place = place_named(rest.strip(), places)
            out += bytes((place // 0x2000, place % 0x2000))
        elif kind in LINE_FIELDS:
            if kind == "loop":
                out += bytes((PATH_END >> 8, PATH_END & 0xFF))
            items = iter(rest.split())
            for field in LINE_FIELDS[kind]:
                if field == "bank":
                    named = next(item for item in rest.split() if not re.fullmatch(r"[0-9A-Fa-f]{2}|[0-9A-Fa-f]{4}", item))
                    out.append(place_named(named, places) // 0x2000)
                    continue
                item = next(items, None)
                if item is None:
                    break
                if field == "u8":
                    out.append(int(item, 16))
                else:
                    word = word_of(item, places)
                    out += bytes((word >> 8, word & 0xFF))
        elif kind == "colours":
            for match in COLOUR.finditer(rest):
                red, green, blue = (int(match.group(1)[at:at + 2], 16) >> 3 for at in (0, 2, 4))
                value = red | green << 5 | blue << 10 | (0x8000 if match.group(2) else 0)
                out += bytes((value >> 8, value & 0xFF))
        elif kind == "text":
            body = TEXT.search(rest).group(1)
            at = 0
            while at < len(body):
                if body[at] == "\\":
                    out.append(int(body[at + 2:at + 4], 16))
                    at += 4
                else:
                    out.append(ord(body[at]))
                    at += 1
        elif line.strip() and kind != "past":
            raise SystemExit(f"data: a line no format reads: {line}")
    return bytes(out)


# ---- symbols.txt's tables, by their types ----

class Layouts:
    """symbols.txt's structures and tables: each structure's values in byte order, [(type, points)] (the bytes no
    field names, u8; a field at a place another field already covers, left out: it names the wider one's first
    bytes), and {table place: (element type, count, points)}"""

    def __init__(self, symbols_path):
        lines = [line.split("#", 1)[0].strip() for line in symbols_path.read_text(encoding="utf-8").splitlines()]
        sizes, fields = {}, {}
        for line in lines:
            match = STRUCT_LINE.match(line)
            if match:
                sizes[match.group(1)] = int(match.group(2), 16)
            match = FIELD_LINE.match(line)
            if match:
                struct, offset, kind, count, points = match.groups()
                count = int(count, 16) if count else 1
                fields.setdefault(struct, []).append((int(offset, 16), kind, count, points))
        self.structs = {}
        for struct, size in sizes.items():
            values, at = [], 0
            for offset, kind, count, points in sorted(fields.get(struct, [])):
                if offset < at:
                    continue
                values += [("u8", None)] * (offset - at)
                values += [(kind, points)] * count
                at = offset + TYPE_SIZES[kind] * count
            if at > size:
                continue    # (an array that goes on past the record's end: not one of these)
            values, at = values + [("u8", None)] * (size - at), 0
            for number, (kind, points) in enumerate(values):
                named = data_names.FIELDS.get(struct, {}).get(at)       # (what says an object or a variable)
                values[number] = (named, None) if named else (kind, points)
                at += TYPE_SIZES[kind]
            self.structs[struct] = values
        self.tables = {}
        for line in lines:
            match = TABLE_LINE.match(line)
            if match:
                place, name, count, kind, points = match.groups()
                kind = data_names.TABLES.get(name, kind)
                if kind in TYPE_SIZES or kind in self.structs:
                    self.tables[int(place, 16)] = (kind, int(count), points)

    def size(self, kind):
        return TYPE_SIZES[kind] if kind in TYPE_SIZES else sum(TYPE_SIZES[value] for value, _ in self.structs[kind])

    @classmethod
    def written(cls, folder):
        """The structures data/structures.txt gives (their values' types only: what reading the files back needs)"""
        layouts = cls.__new__(cls)
        layouts.structs, layouts.tables = {}, {}
        for line in (folder / STRUCTURES).read_text(encoding="ascii").splitlines():
            line = line.split("#", 1)[0].split()
            if line:
                layouts.structs[line[0]] = [(kind, None) for kind in line[1:]]
        return layouts


STRUCTURES = "structures.txt"


def write_structures(folder, layouts, used):
    """data/structures.txt: the structures the record lines name"""
    lines = ["# The structures the record lines of these files name: a structure a line, its values' types in byte",
             "# order (u8 and u16 hex, s8 and s16 decimal; a u16 may be a ref; object an object's number or callers;",
             "# unread the name of a variable that the game finds by the record's number)"]
    lines += [" ".join([name] + [kind for kind, _ in layouts.structs[name]]) for name in sorted(used)]
    (folder / STRUCTURES).write_text("\n".join(lines) + "\n", encoding="ascii")


def value_text(kind, data, at, points, place, resolve):
    if kind == "u8":
        return f"{data[at]:02X}"
    if kind == "s8":
        return f"{data[at] - 256 * (data[at] >= 0x80):+d}"
    word = data[at] << 8 | data[at + 1]
    if kind == "s16":
        return f"{word - 0x10000 * (word >= 0x8000):+d}"
    if kind in NAMED:
        return data_names.text_of(kind, word)
    target = target_of(word, place) if points else None
    return (resolve(target) if target is not None else None) or f"{word:04X}"


def struct_lines(data, place, resolve, layouts, struct):
    """Whole records of 'struct', then the rest in hex"""
    size = layouts.size(struct)
    whole = len(data) // size * size
    lines = []
    for first in range(0, whole, size):
        items, at = [], first
        for value, points in layouts.structs[struct]:
            items.append(value_text(value, data, at, points, place, resolve))
            at += TYPE_SIZES[value]
        lines.append(f"record {struct} " + " ".join(items))
    return lines + hex_lines(data[whole:])


def path_lines(data, place, resolve):
    """An object path: its steps, 2 bytes each, up to FFFF, then where it goes back to, the next path and how many
    times (data_walk's object_paths)"""
    lines, at = [], 0
    while at + 2 <= len(data) and (data[at] << 8 | data[at + 1]) != PATH_END:
        lines.append(f"step {data[at]:02X} {data[at + 1]:02X}")
        at += 2
    if at + 7 <= len(data):
        items = []
        for offset in (2, 4):
            word = data[at + offset] << 8 | data[at + offset + 1]
            target = target_of(word, place)
            items.append((resolve(target) if target is not None else None) or f"{word:04X}")
        lines.append(f"loop {items[0]} {items[1]} {data[at + 6]:02X}")
        at += 7
    return lines + hex_lines(data[at:])


def table_lines(data, place, resolve, layouts):
    """The lines of one of symbols.txt's tables, or None if the piece is not it whole"""
    kind, count, points = layouts.tables[place]
    if len(data) != layouts.size(kind) * count:
        return None
    if kind in ("u8", "s8"):
        return [f"{kind} " + " ".join(value_text(kind, data, at, None, place, resolve)
                                       for at in range(first, min(first + 16, len(data))))
                for first in range(0, len(data), 16)]
    if kind in NAMED:
        return [f"{kind} {value_text(kind, data, at, None, place, resolve)}" for at in range(0, len(data), 2)]
    if kind in ("u16", "s16"):
        lines = []
        for at in range(0, len(data), 2):
            word = data[at] << 8 | data[at + 1]
            target = target_of(word, place) if points and kind == "u16" else None
            name = resolve(target) if target is not None else None
            lines.append(f"ref {name}" if name else f"{kind} {value_text(kind, data, at, None, place, resolve)}")
        return lines
    lines, at = [], 0
    for _ in range(count):
        items = []
        for value, points in layouts.structs[kind]:
            items.append(value_text(value, data, at, points, place, resolve))
            at += TYPE_SIZES[value]
        lines.append(f"record {kind} " + " ".join(items))
    return lines


# ---- the pieces ----

def pieces(image, code, walked, described, fill, names):
    """[(name, place, length, kind)] of every byte of the program that is not code"""
    found = []
    place = 0
    while place < len(image):
        if place in code:
            place += 1
            continue
        if place in walked:
            first, stop, kind = walked[place]
            stop = min(stop, len(image))
            # (a walked span that code or a name in its middle splits: its parts)
            end = place
            while end < stop and end not in code and (end == place or end not in names):
                end += 1
        else:
            kind = "described" if place in described else "fill" if place in fill else "unknown"
            end = place
            while end < len(image) and end not in code and end not in walked \
                    and ("described" if end in described else "fill" if end in fill else "unknown") == kind \
                    and (end == place or end not in names):
                end += 1
        name = names.get(place) or f"{kind.replace(' ', '_')}_{place:06X}"
        found.append((name, place, end - place, kind))
        place = end
    return found


# the word a piece's name ends with, after what names it (the function that reads it, the piece that points at it), by
# its kind; any other kind by its own words
ROLES = {"sprite list": "sprites", "unreached animation": "animation", "animation table": "animations",
         "map strip": "strip", "unreached map": "map", "loaded table": "table", "indexed table": "table",
         "constant table": "table", "hit box": "box", "described": "data", "unknown": "data"}
# the kinds of piece that are tables of addresses or records, whose pointers name what they point at by entry
ENTRY_KINDS = {"animation table", "set index", "animation sets", "scene list", "scene table", "text table",
               "tile picture table", "spawn list table", "story script table", "palette set table", "demo table",
               "path starts", "loaded table", "indexed table", "constant table", "described", "palette sets",
               "layer mode list", "map"}


def role(kind):
    return ROLES.get(kind, re.sub(r"[^a-z0-9]+", "_", kind.lower()).strip("_"))


def name_pieces(found, provisional, references, readers, taken, function_at):
    """Names for the pieces symbols.txt and the walks do not name ('provisional': their indexes), by what names them in
    the program, as TMNT's data_assets does: the function whose instructions name the piece's place ('readers'), else
    the named piece that points at it ('references': (holder index, n-th pointer of the holder, target place)), an
    entry of a table by its index, taken again until nothing more gets a name; then a piece right after a named one,
    which nothing else names, as that one's rest (fill: its fill); the code an engine reads as data by its function;
    none by its place where anything names it. Returns {index: name}"""
    used = set(taken) | {found[index][0] for index in range(len(found)) if index not in provisional}
    names = {}

    def unique(name):
        name = re.sub(r"[^A-Za-z0-9_]+", "_", name).strip("_")
        candidate, count = name, 1
        while candidate in used:
            count += 1
            candidate = f"{name}_{count}"
        used.add(candidate)
        return candidate

    def current(index):
        return names.get(index) if index in provisional else found[index][0]

    by_place = {found[index][1]: index for index in range(len(found))}
    for index in sorted(provisional):
        _, place, _, kind = found[index]
        if readers.get(place):
            names[index] = unique(f"{sorted(readers[place])[0]}_{role(kind)}")
    pointed = defaultdict(list)    # target index -> [(holder index, n)]
    for holder, number, target in references:
        if target in by_place and by_place[target] != holder:
            pointed[by_place[target]].append((holder, number))
    changed = True
    while changed:
        changed = False
        for index in sorted(provisional):
            if index in names:
                continue
            for holder, number in sorted(pointed.get(index, ())):
                holder_name = current(holder)
                if holder_name is None:
                    continue
                holder_kind = found[holder][3]
                suffix = str(number) if holder_kind in ENTRY_KINDS else role(found[index][3])
                names[index] = unique(f"{holder_name}_{suffix}")
                changed = True
                break
    rest_of = {}    # index -> the named piece a run of rests follows
    for index in sorted(provisional):
        if index in names or index == 0:
            continue
        before = rest_of.get(index - 1) or current(index - 1)
        if before is not None and found[index - 1][1] + found[index - 1][2] == found[index][1]:
            rest_of[index] = before
            names[index] = unique(f"{before}_{'fill' if found[index][3] == 'fill' else 'rest'}")
    for index in sorted(provisional):
        if index not in names:
            _, place, _, kind = found[index]
            owner = function_at(place) if function_at is not None else None
            names[index] = unique(f"{owner}_{role(kind)}" if owner else f"{role(kind)}_{place:06X}")
    return names


# ---- the addresses the data hold, by the name of what each leads to ----

FIELD_LINES = {"sprite": ("u16",) + ("u8",) * 4, "frame": ("u8", "u8", "u16"), "end": ("u8", "u8", "u16"), "ref": ("u16",),
               "u16": ("u16",)}


def fields_of(line, layouts):
    """[(offset, bytes, the item's place in the line)] of a line whose items are fields, or None"""
    kind, *items = line.split()
    first, at = 1, 0
    if kind == "record":
        first, fields = 2, [value for value, _ in layouts.structs[items[0]]]
    elif kind in LINE_FIELDS:
        fields = [field if field in ("u8", "bank") else "u16" for field in LINE_FIELDS[kind]]
        at = 2 if kind == "loop" else 0
    else:
        fields = FIELD_LINES.get(kind)
    if fields is None:
        return None
    found = []
    for field in fields:
        if field == "bank":
            at += 1
            continue
        if first < len(items) + 1:
            found.append((at, TYPE_SIZES[field], first))
        first += 1
        at += TYPE_SIZES[field]
    return found


def with_links(lines, place, links, resolve, layouts, places):
    """The lines of a piece with the name of what each address in it leads to in its place ('links': {where it is: (the place
    it leads to, whether it is a bank and a place in its window)})"""
    out, at = [], place
    pending = list(lines)
    while pending:
        line = pending.pop(0)
        data = parse_lines([line], places, layouts)
        while at + len(data) - 1 in links and pending and line.split()[0] == pending[0].split()[0] == "u8":
            line += pending.pop(0)[2:]        # (an address with a byte at the end of a line and the other in the next one)
            data = parse_lines([line], places, layouts)
        here = [where for where in range(at, at + len(data)) if where in links]
        fields = fields_of(line, layouts) if here else None
        if fields and all(any(at + offset == where and size == 2 for offset, size, _ in fields) for where in here):
            items = line.split()
            for offset, _, number in fields:
                if at + offset in links:
                    items[number] = resolve(links[at + offset][0])
            out.append(("ref " + items[1]) if items[0] == "u16" else " ".join(items))
        elif here:
            kind = line.split()[0]
            if kind not in ("u8", "s8", "u16"):
                raise SystemExit(f"data: an address in a line that has none: {line}")
            cursor = 0

            def plain(first, stop):
                values = data[first:stop]
                if values:
                    out.append(f"{'u8' if kind == 'u16' else kind} "
                               + " ".join(f"{byte - 256 * (byte >= 0x80):+d}" if kind == "s8" else f"{byte:02X}" for byte in values))
            for where in here:
                plain(cursor, where - at)
                target, window = links[where]
                out.append(f"{'set' if window else 'ref'} {resolve(target)}")
                cursor = where - at + 2
            plain(cursor, len(data))
        else:
            out.append(line)
        at += len(data)
    return out


def past_lines(image, place, length, found):
    """What the game finds past the ends of a map's list of strips, by their numbers there. Near an end the camera is over less than
    a strip of the map, and the game asks for the one before the first and for the two after the last. The list has none: the
    original takes the two bytes there for the address of one. Where they lead to the program's data it is that. In the rest they
    are a small number: a place at the start of its memory, where it has the colours of the text layer's tiles, a byte a cell
    ("text CELL"). (Before a bank's first byte is the end of its memory, which nothing writes: 0. And one map has 5E5E there, which
    is there too and past the text's cells: a strip of 0.) ('found': the pieces, [(name, place, length, family)])"""
    lines, bank, count = [], place // BANK, length // 2
    for number in (-1, count, count + 1):
        at = place + 2 * number
        word = image[at] << 8 | image[at + 1] if at // BANK == bank else 0
        if word < 0x6000:
            lines.append(f"past {number} text {word:04X}")
            continue
        to = ALWAYS_THERE + word - 0x8000 if word >= 0x8000 else bank * BANK + word - 0x6000
        name = next((f"{name}+{to - first:X}" if to > first else name for name, first, size, _ in found if first <= to < first + size), None)
        if name is None:
            raise SystemExit(f"data: strip {number} of the map at {place:06X} is at {to:06X}, in no piece")
        lines.append(f"past {number} {name}")
    return lines


def layout_lines(found):
    """layout.txt: "NAME LENGTH FAMILY" a piece, in the order the program has them; a line with nothing where what follows
    is not right after what is before it, or is in another set of data (a bank); and "- LENGTH" for the code between two pieces
    of the last set, which the original has after each of the others. (found: [(name, place, length, family)])"""
    lines, end = [], None
    for name, place, length, family in sorted(found, key=lambda one: one[1]):
        if end is not None and end > ALWAYS_THERE and place != end:
            lines.append(f"- {place - end}")
        elif end is not None and starts_set(place, end):
            lines.append("")
        lines.append(f"{name} {length} {family}")
        end = place + length
    return lines


def starts_set(place, end):
    """True where a piece does not go on from the one that ends at 'end': it is not beside it, or another bank's"""
    return place != end or place <= ALWAYS_THERE and place % BANK == 0


def read_layout(folder):
    """[(name, length, family, how many bytes after the one before it, None: it does not go on from it)] of a data folder's
    layout.txt"""
    found, after = [], None
    for line in (folder / "layout.txt").read_text(encoding="ascii").splitlines():
        if not line.strip():
            after = None
        elif line.startswith("- "):
            after = int(line[2:])
        else:
            name, length, family = line.split()
            found.append((name, int(length), family, after))
            after = 0
    return found


def write_places(path, found):
    """The place of each piece in the program, for the tools: neither the assets nor the game have any"""
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text("\n".join(f"{name} {place:06X}" for name, place, _, _ in sorted(found, key=lambda one: one[1])) + "\n",
                    encoding="ascii")


def write_program(path, given, size):
    """The program's data at their places, as the assets give them back, and a 1 for each byte they give: what the tools that
    run the original's own code read (runtime/src/data_places.c)"""
    path.write_bytes(bytes(given.get(place, 0) for place in range(size)) + bytes(place in given for place in range(size)))


def read_places(path):
    return {name: int(place, 16) for name, place in map(str.split, path.read_text(encoding="ascii").splitlines())}


def export(image, code, walk_spans, described, fill, names, folder, names_of_code=(), layouts=None, code_reads=None,
           readers=None, taken=(), function_at=None, places_file=None):
    folder.mkdir(parents=True, exist_ok=True)
    walked = {}
    for first, (stop, kind) in walk_spans.items():
        for place in range(first, stop):
            walked[place] = (first, stop, kind)
    found = pieces(image, code, walked, described, fill, names)
    provisional = {index for index, (_, place, _, _) in enumerate(found) if place not in names}
    from bisect import bisect_right
    instruction_starts = set(names_of_code)
    references = []
    holder_now = [None, 0]    # (the piece whose lines are being written, how many pointers it has resolved)
    naming = [True]           # (an address of code names what follows it, but it leads to no data: the assets keep the word)

    def resolver(starts):
        firsts = [place for place, _, _ in starts]

        def resolve(target):
            """A piece's name (+ offset) or code_PLACE for a place, or None"""
            if holder_now[0] is not None:
                references.append((holder_now[0], holder_now[1], target))
                holder_now[1] += 1
            if target == len(image) - 1:       # (FFFF: "none" in the original's tables, not the address of its last byte)
                return None
            if target in code:
                return f"code_{target:06X}" if naming[0] and target in instruction_starts else None
            index = bisect_right(firsts, target) - 1
            if index < 0:
                return None
            place, name, length = starts[index]
            if not place <= target < place + length:
                return None
            return name if target == place else f"{name}+{target - place:X}"
        return resolve

    def piece_lines(index, name, place, length, kind, resolve):
        data = image[place:place + length]
        typed = table_lines(data, place, resolve, layouts) \
            if layouts is not None and place in layouts.tables and kind in GENERIC_KINDS else None
        if typed is not None:
            return typed
        if layouts is not None and kind in KIND_STRUCTS and KIND_STRUCTS[kind] in layouts.structs:
            return struct_lines(data, place, resolve, layouts, KIND_STRUCTS[kind])
        if kind == "object path":
            return path_lines(data, place, resolve)
        if kind in POINTER_KINDS:
            return pointer_lines(data, place, resolve)
        if kind in RECORD_LINES:
            return record_lines(data, place, resolve, *RECORD_LINES[kind])
        if kind in ("animation", "unreached animation"):
            return animation_lines(data, place, resolve)
        lines, at = [], 0
        for where, variable in data_names.IN_PIECES[kind](data) if kind in data_names.IN_PIECES else ():
            lines += FORMATS.get(kind, hex_lines)(data[at:where]) + [f"name {variable}"]
            at = where + 2
        return lines + FORMATS.get(kind, hex_lines)(data[at:])

    # (first the pointers between the pieces, under their provisional names; then the names; then the lines)
    resolve = resolver(sorted((place, name, length) for name, place, length, _ in found))
    for index, (name, place, length, kind) in enumerate(found):
        holder_now[:] = [index, 0]
        piece_lines(index, name, place, length, kind, resolve)
    holder_now[:] = [None, 0]
    naming[0] = False
    given = name_pieces(found, provisional, references, readers or {}, taken, function_at)
    found = [(given.get(index, name), place, length, kind) for index, (name, place, length, kind) in enumerate(found)]
    resolve = resolver(sorted((place, name, length) for name, place, length, _ in found))
    # (what the names above come from is what the walk knows; the rest of the addresses, by data_records.py's kinds)
    from data_links import Links
    walk = Links(image, [(name, place, length) for name, place, length, _ in found],
                 {struct: layouts.size(struct) for struct in layouts.structs} if layouts is not None else {})
    walk.run()
    links = {where: (target, where in walk.windows) for where, target in walk.found.items()}
    places = {name: place for name, place, _, _ in found}
    by_family = defaultdict(list)
    layout, maps = [], []
    used = set()
    for index, (name, place, length, kind) in enumerate(found):
        lines = with_links(piece_lines(index, name, place, length, kind, resolve), place, links, resolve, layouts, places)
        family = FAMILIES.get(kind, "fill" if kind == "fill" else "unknown" if kind == "unknown" else "tables")
        if kind == "map":
            maps.append((len(by_family[family]), place, length))
        by_family[family].append(f"[{name}] {kind}\n" + "\n".join(lines))
        layout.append((name, place, length, family))
        used.update(line.split()[1] for line in lines if line.startswith("record "))
    # the code the engines read as data (tools/data_walk.py's code_read_as_data): pieces of their own, over the code,
    # by the function whose code it is
    names_used = {name for name, _, _, _ in found}
    for place, (stop, kind) in sorted((code_reads or {}).items()):
        owner = function_at(place) if function_at is not None else None
        base = re.sub(r"[^a-z0-9]+", "_", f"{owner}_as_{kind}" if owner else f"{kind}_{place:06X}")
        name, count = base, 1
        while name in names_used:
            count += 1
            name = f"{base}_{count}"
        names_used.add(name)
        by_family["code_read"].append(f"[{name}] {kind}\n" + "\n".join(hex_lines(image[place:stop])))
        layout.append((name, place, stop - place, "code_read"))
    for number, place, length in maps:
        by_family["maps"][number] += "\n" + "\n".join(past_lines(image, place, length, layout))
    for family, sections in by_family.items():
        (folder / f"{family}.txt").write_text("\n\n".join(sections) + "\n", encoding="ascii")
    (folder / "layout.txt").write_text("\n".join(layout_lines(layout)) + "\n", encoding="ascii")
    if places_file is not None:
        write_places(places_file, layout)
    write_structures(folder, layouts, used)
    return len(found), {family: len(sections) for family, sections in by_family.items()}


def build(folder, places, layouts=None):
    """The program's data bytes the files give back: {place: byte} ('places': read_places; the record lines by
    data/structures.txt unless 'layouts' is given)"""
    if layouts is None and (folder / STRUCTURES).exists():
        layouts = Layouts.written(folder)
    sections = {}
    for path in folder.glob("*.txt"):
        if path.name in ("layout.txt", STRUCTURES):
            continue
        name, lines = None, []
        for line in path.read_text(encoding="ascii").splitlines() + ["[end]"]:
            if line.startswith("["):
                if name is not None:
                    sections[name] = parse_lines(lines, places, layouts)
                name, lines = line[1:line.index("]")], []
            elif line.strip():
                lines.append(line)
    found = {}
    end = None
    for name, length, _, after in read_layout(folder):
        place, data = places[name], sections[name]
        if end is not None and after != (place - end if end > ALWAYS_THERE else None if starts_set(place, end) else 0):
            raise SystemExit(f"data: layout.txt does not say where {name} is after what is before it")
        end = place + length
        if len(data) != length:
            raise SystemExit(f"data: {name} gives {len(data)} bytes, layout.txt says {length}")
        for offset, byte in enumerate(data):
            found[place + offset] = byte
    return found
