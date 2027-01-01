# license:BSD-3-Clause
# copyright-holders:Sebastian Toyos
"""
Name:        check_asset_files.py
Description: which files of the assets the game loads, which of their pieces its C comes to, and what nothing asks for
Version:     0.2.0
Created:     31-12-2026
Modified:    31-12-2026
Author:      Sebastian Toyos

    python tools/check_asset_files.py [DIR] [--assets FOLDER] [--list] [--fault]

Runs the game's own loader (game_assets_load, runtime/src/assets.c and music.c) in tools/c_model.py over the assets and keeps every
file it opens (the sheets are read here by tools/core/asset_formats.py: the model would take many minutes over them):

  files    each file of the folder is opened by the loader, and each one it asks for is there
  sheets   each tile and each cell has its picture in one sheet, and in no other
  samples  each sample of the sound program's (sound_data/tables.txt) has the pitch of its line and the levels of its WAV
  sound    each piece of the sound program's data its C asks for by name (sound/tables.c) is one the game keeps, and it has the 48
           songs
  pieces   which pieces of data/ the C of DIR (src by default) comes to: its tables by name (table.c), and from them by the links.
           The others are loaded, and nothing leads to them: how many in each file, and with --list their names

With --fault it goes over a copy of the assets (build/assets_fault) with a file more, a tile's code changed for the next one's and a
level of a sample changed once the game has it: it has to find the three; and before, over one with a sample's line taken out of
samples.txt, where the loader has to stop. What is wrong with the first four of the above makes it return 1; the pieces are a
count. A piece nothing leads to may still be read by what goes on past the end of the one before it (a map's column under its
last row, and the blocks past a set's end), which this does not see.
"""
import argparse
import re
import shutil
import struct
import sys
import time
from collections import Counter, defaultdict
from pathlib import Path

import c_model
import loaded_assets

ROOT = Path(__file__).resolve().parent.parent
sys.path[:0] = [str(ROOT / "tools/core")]
import asset_formats  # noqa: E402
import sound_assets  # noqa: E402

KINDS = "tiles", "cells"         # game/pictures.h's picture_kind, in its order
OF_THE_TOOLS = {"data_places.txt", "program_data.bin"}      # (extract_assets.py --out leaves them beside the assets)
NUMBERS = 0x8000                # and how many of each the program can say
COUNT, SONGS = sound_assets.COUNT, 48


class Loader:
    """The game's loader in the model, and what it asked for"""

    def __init__(self, folder):
        self.folder, self.opened, self.absent, self.sheets = folder, [], [], []
        program = c_model.Program(include=[ROOT / "runtime/include", ROOT / "runtime/src"], unaligned=True,
                                  define={"GAME_BIG_ENDIAN": 0},
                                  host=dict(png_read=self.png_read, png_free=lambda image: None, pictures_forget=lambda: None,
                                            pictures_add_sheet=self.add_sheet))
        for name in ("assets.c", "music.c"):
            program.add(ROOT / "runtime/src" / name)
        for name in program.functions:
            if name not in program.defined and name not in c_model.File.LIBRARY:
                program.host.setdefault(name, None)
        self.module = module = program.link(1 << 28)
        own = module.space["f_fopen"]

        def fopen(path, mode):
            file = own(path, mode)
            (self.opened if file else self.absent).append(self.inside(module.text(path)))
            return file
        module.space["f_fopen"] = fopen
        problem = module.call("game_assets_load", module.new(str(folder).encode() + b"\0"))
        self.problem = module.text(problem) if problem else None

    def inside(self, path):
        return Path(path).relative_to(self.folder).as_posix()

    def png_read(self, path, image):
        name = Path(self.module.text(path))
        if not name.exists():
            self.absent.append(self.inside(name))
            return self.module.new(b"is not there\0")
        self.opened.append(self.inside(name))
        rows = asset_formats.read_png_indexed(name)[0]
        self.module.M[image:image + 12] = struct.pack("<3I", len(rows[0]), len(rows), 0)
        return 0

    def add_sheet(self, kind, pixels, width, height, numbers, count):
        self.sheets.append((self.opened[-1], kind, struct.unpack_from(f"<{count}H", self.module.M, numbers)))
        return 0


def check_files(loader):
    """What is wrong with the files: those nobody opens, those that are not there, those opened twice"""
    there = {path.relative_to(loader.folder).as_posix() for path in loader.folder.rglob("*") if path.is_file()} - OF_THE_TOOLS
    times = Counter(loader.opened)
    return ([f"{name}: nothing opens it" for name in sorted(there - set(times))]
            + [f"{name}: asked for, and is not there" for name in loader.absent]
            + [f"{name}: opened {many} times" for name, many in sorted(times.items()) if many > 1]), len(there)


def check_sheets(loader):
    """The tiles and the cells with no picture, or with more than one"""
    wrong, sheets = [], defaultdict(list)
    for name, kind, numbers in loader.sheets:
        for number in numbers:
            sheets[kind, number].append(name)
    for kind, said in enumerate(KINDS):
        for number in range(NUMBERS):
            where = sheets.get((kind, number), [])
            if len(where) != 1:
                wrong.append(f"{said} {number:04X}: in {' and '.join(where) or 'no sheet'}")
    return wrong


def sound_piece(loader, name):
    """A piece of the sound program's data as the game gives it, by its name: its bytes, or None"""
    module = loader.module
    size, text = module.malloc(4), module.new(name.encode("ascii") + b"\0")
    at = module.call("game_assets_sound_piece", text, size)
    return bytes(module.M[at:at + struct.unpack_from("<I", module.M, size)[0]]) if at else None


def check_sound(loader, c_folder):
    """(the pieces the sound program's C asks for that the game does not keep, and the songs; how many it asks for)"""
    asked = re.findall(r'^\t\{ "(\w+)", &', (c_folder / "sound/tables.c").read_text(encoding="ascii"), re.M)
    return ([f"{name}: the game keeps no piece of that name" for name in asked if sound_piece(loader, name) is None]
            + [f"song {0x80 + number:02X}: the game has none" for number in range(SONGS)
               if not loader.module.call("game_assets_song", number)]), len(asked)


def check_samples(loader, fault=False):
    """(what the game keeps of each sample that its line of sound_data/tables.txt or its WAV does not say, how many WAVs they are)"""
    module, wrong, used = loader.module, [], set()
    count, kinds = module.malloc(4), sound_assets.listed(loader.folder / "sounds")
    first, size = module.call("game_assets_samples", count), module.type("game_sample").size
    kept = struct.unpack_from("<I", module.M, count)[0]
    fields = [module.field("game_sample", name) for name in ("pitch", "packed", "levels", "count")]
    lines = [line.split()[1:] for line in (loader.folder / "sound_data/tables.txt").read_text(encoding="ascii").splitlines()
             if line.startswith("sample ")]
    if not kept == len(lines) == COUNT:
        wrong.append(f"the game keeps {kept} samples, tables.txt has {len(lines)}, the original's program {COUNT}")
    for number, (name, pitch) in enumerate(lines[:kept]):
        own = [module.get(first + size * number, field) for field in fields]
        if fault and number == 10:
            module.M[own[2] + own[3] // 2] ^= 1
        levels = bytes(level ^ 0x80 for level in asset_formats.read_wav_unsigned(loader.folder / "sounds" / f"{name}.wav")[0])
        if (own[0], bool(own[1])) != (int(pitch, 16), kinds[name][2] == "kadpcm"):
            wrong.append(f"sample {number}: pitch {own[0]:03X}, {'' if own[1] else 'not '}packed, the files say otherwise")
        elif bytes(module.M[own[2]:own[2] + own[3]]) != levels:
            wrong.append(f"sample {number}: its {own[3]} levels are not the {len(levels)} of {name}.wav")
        used.add(name)
    return wrong, len(used)


def pieces_read(folder, c_folder):
    """({a piece: its file}, those the C comes to, the tables of the C that are no piece)"""
    stretches, names = loaded_assets.loaded(folder)
    files = {line.split()[0]: line.split()[2] for line in (folder / "data/layout.txt").read_text(encoding="ascii").splitlines()
             if line.strip() and line[0] not in "-#"}
    where = defaultdict(list)
    for name, (stretch, at, length) in names.items():
        where[stretch].append((at, at + length, name))
    for of_stretch in where.values():
        of_stretch.sort()

    def piece_at(stretch, at):
        for first, end, name in where[stretch]:
            if first <= at < end or first == at:
                return name
        return None
    leads = defaultdict(set)
    for stretch, (_, links, _) in enumerate(stretches):
        for at, of, to in links:
            if of != loaded_assets.NUMBER:         # (that is a number a map has past its ends)
                leads[piece_at(stretch, at)].add(piece_at(of, to))
    tables = re.findall(r'^\t\{ "(\w+)", &', (c_folder / "table.c").read_text(encoding="ascii"), re.M)
    left, read = [name for name in tables if name in names], set()
    while left:
        name = left.pop()
        if name and name not in read:
            read.add(name)
            left += leads[name]
    return files, read, [name for name in tables if name not in names]


def with_faults(folder, without=None):
    """A copy of the assets with a file more and a tile's code changed, or with none but the line of the sample 'without' gone"""
    copy = ROOT / "build" / "assets_fault"
    shutil.rmtree(copy, ignore_errors=True)
    shutil.copytree(folder, copy)
    if without:
        path = copy / "sounds/samples.txt"
        path.write_text("".join(line for line in path.read_text(encoding="ascii").splitlines(True) if line.split()[0] != without),
                        encoding="ascii")
        return copy
    (copy / "sounds/nobody.wav").write_bytes(b"RIFF")
    path = copy / "tiles/tiles.txt"
    text = path.read_text(encoding="ascii")
    line = next(line for line in text.splitlines() if line.strip() and line[0] != "#")
    words = line.split()
    path.write_text(text.replace(line, " ".join([words[0], words[2], *words[2:]]), 1), encoding="ascii")
    return copy


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("folder", nargs="?", type=Path, default=ROOT / "src")
    parser.add_argument("--assets", type=Path, default=ROOT / "assets")
    parser.add_argument("--list", action="store_true")
    parser.add_argument("--fault", action="store_true")
    options = parser.parse_args()
    sys.setrecursionlimit(20000)
    started = time.time()
    assets = options.assets.resolve()
    if options.fault:
        stopped = Loader(with_faults(assets, "sample_010")).problem
        print("without a sample's line, the game's loader:", stopped or "SAYS NOTHING", flush=True)
        if not stopped:
            return 1
    loader = Loader(with_faults(assets) if options.fault else assets)
    if loader.problem:
        print("the game's loader:", loader.problem)
        return 1
    files, count = check_files(loader)
    print(f"files: {count}, {len(files)} wrong; {time.time() - started:.0f} s", flush=True)
    sheets = check_sheets(loader)
    print(f"sheets: {len(loader.sheets)}, {len(sheets)} tiles or cells not in one of them")
    samples, used = check_samples(loader, options.fault)
    print(f"samples: {COUNT}, of {used} WAVs, {len(samples)} wrong")
    sound, asked = check_sound(loader, options.folder.resolve())
    print(f"sound: {asked} pieces the C asks for and {SONGS} songs, {len(sound)} not there")
    for line in (files + sheets + samples + sound)[:24]:
        print("  " + line)
    if not options.fault:
        owners, read, none = pieces_read(assets, options.folder.resolve())
        print(f"pieces: {len(owners)}, the C comes to {len(read)}" + (f"; tables that are none: {' '.join(none)}" if none else ""))
        for file, many in sorted(Counter(owners.values()).items()):
            left = [name for name, of in owners.items() if of == file and name not in read]
            print(f"  {file:16}{many:6}  {len(left)} nothing leads to" + (": " + " ".join(left) if options.list and left else ""))
    return 1 if files or sheets or samples or sound else 0


if __name__ == "__main__":
    sys.exit(main())
