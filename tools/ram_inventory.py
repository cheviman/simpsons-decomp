"""
Name:        ram_inventory.py
Description: what the 053248 program keeps in its work RAM (4000-5FFF) and how the C reaches it: the variables, the
             records and objects, the places with two uses and the 16-bit values at odd addresses
Version:     0.1.0
Created:     29-12-2026
Modified:    29-12-2026
Author:      Sebastian Toyos

Usage: python tools/ram_inventory.py [--src DIR] [--out FILE]
  --src   the C to count the uses in (build/closed by default)
  --out   where to write the inventory (docs/ram_inventory.md by default)

It reads symbols.txt (the names, through the core's load_names) and the C as it was before the work RAM became a
structure, its variables macros over their addresses: python tools/decompile.py --closed build/closed writes it.
"""
import re
import sys
from collections import Counter, defaultdict
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
sys.path[:0] = [str(TOOLS / "core"), str(TOOLS)]

import disassemble  # noqa: E402
from konami_cpu import function as functions  # noqa: E402

ROOT = TOOLS.parent
RAM = range(0x4000, 0x6000)
REGISTERS = {name: index for index, name in functions.KONAMI.register_names.items()}


def option(name, default):
    return Path(sys.argv[sys.argv.index(name) + 1]) if name in sys.argv else default


def width(kind):
    return int(kind[1:]) // 8


def table(head, rows):
    return ["| " + " | ".join(head) + " |", "|" + "---|" * len(head)] + \
        ["| " + " | ".join(str(cell) for cell in row) + " |" for row in rows] + [""]


def main():
    source = option("--src", ROOT / "build" / "closed")
    if not (source / "ram.h").exists():
        raise SystemExit(f"{source} has no C: python tools/decompile.py --closed build/closed writes it")
    out = option("--out", ROOT / "docs" / "ram_inventory.md")
    names = disassemble.load_names(ROOT / "symbols.txt", REGISTERS)
    texts = {path.relative_to(source).as_posix(): path.read_text(encoding="utf-8")
             for path in sorted(source.rglob("*.c")) if path.relative_to(source).parts[0] != "sound"}
    code = "\n".join(texts.values())
    code = re.sub(r"/\*.*?\*/", "", code, flags=re.S)
    words = Counter(re.findall(r"(?<![\w.>])[A-Za-z_]\w*", code))
    header = (source / "ram.h").read_text(encoding="utf-8")

    # the variables, as ram.h has them: symbols.txt's, and the places the decompiler names after their address
    # (name, address, bytes, elements)
    variables = {}
    for name, place in re.findall(r"^#define (\w+)_ADDRESS 0x([0-9A-F]+)u$", header, re.M):
        address = int(place, 16)
        found = re.search(rf"^#define {name}(\(index\))? RAM(8|16)(S?)\(", header, re.M)
        if address in RAM and found:
            variables[name] = (address, int(found.group(2)) // 8, bool(found.group(1)), bool(found.group(3)))
    general = {name for name, _ in names.variables.values()} | {
        name for (struct, _, _), (name, _) in names.overlays.items() if struct == "global"}
    families = defaultdict(set)
    for (struct, family), fields in names.scoped.items():
        if struct == "global":
            for name, _ in fields.values():
                families[name].add(family)
    for (struct, family), fields in names.scoped_overlays.items():
        if struct == "global":
            for name, _ in fields.values():
                families[name].add(family)
    counts = {names.variables[address][0]: count for address, count in names.counts.items()
              if address in names.variables}

    lines = ["# The work RAM (4000-5FFF): inventory", "",
             "Written by `python tools/ram_inventory.py` from `symbols.txt` and the C as it was before the work RAM",
             "became a structure; no address here was read from the ROM. Offsets and addresses are hexadecimal.", ""]

    whole = [name for name in variables if name in general or name not in families]
    scoped = [name for name in variables if name in families]
    unnamed = [name for name in variables if name.startswith("unk_")]
    macros = re.findall(r"^#define (\w+)(?:\(index\))? RAM(?:8|16)S?\(", header, re.M)
    lines += ["## Totals", ""]
    lines += table(("What", "How many"), [
        ("Macros over an address of the work RAM in `ram.h`", len(macros)),
        ("Different names among them", len(variables)),
        ("... the whole program's", len(whole)),
        ("... of a family of functions only (`scoped global`)", len(scoped)),
        ("... with no name yet (`unk_`)", len(unnamed)),
        ("Uses of a variable by its name in the C", sum(words[name] for name in variables)),
        ("Uses of a variable's address (`NAME_ADDRESS`)", sum(words[f"{name}_ADDRESS"] for name in variables))])

    # the records
    lines += ["## Records and objects", "",
              "`uses` counts the C's accesses through the record's macro (`OBJECT(address)->field`); `odd words` are the "
              "16-bit", "fields at an odd offset, in the record itself and in the views each family of functions has of it.", ""]
    rows, odd_fields = [], {}
    for struct, size in names.structs.items():
        if struct in names.arrays or struct in names.board_structs:
            continue
        uses = len(re.findall(rf"\b{struct.upper()}\(", code))
        if struct in names.rom_structs or not uses:
            continue
        own = [(offset, name) for (owner, offset), (name, kind) in sorted(names.fields.items())
               if owner == struct and width(kind) == 2 and offset % 2]
        views = sorted({(offset, family, name) for (owner, family), fields in names.scoped.items() if owner == struct
                        for offset, (name, kind) in fields.items() if width(kind) == 2 and offset % 2})
        odd_fields[struct] = (own, views)
        links = sum(1 for (owner, _), (target, _) in names.targets.items()
                    if owner == struct and target.split(".")[0] in names.structs)
        scoped_views = sum(1 for owner, _ in names.scoped if owner == struct)
        rows.append((f"`{struct}`", f"{size:02X}", uses, scoped_views, links, len(own), len(views)))
    lines += table(("Record", "Size", "Uses", "Views", "Links to records", "Odd words", "Odd words in views"), rows)
    for struct, (own, views) in odd_fields.items():
        if own:
            lines.append(f"`{struct}`'s own: " + ", ".join(f"`{name}` ({offset:02X})" for offset, name in own) + ".")
    lines.append("")
    for struct, (_, views) in odd_fields.items():
        if views:
            by_offset = defaultdict(set)
            for offset, _, name in views:
                by_offset[offset].add(name)
            lines.append(f"`{struct}`'s in the views, by offset: " + "; ".join(
                f"{offset:02X} " + ", ".join(f"`{name}`" for name in sorted(found))
                for offset, found in sorted(by_offset.items())) + ".")
    lines.append("")
    objects = Counter(int(number) for number in re.findall(r"\bOBJECT_ADDRESS\((\d+)\)", code))
    lines += ["The objects are 33 records of 60 bytes from 4A40 to 56A0 (`STRUCT_ARRAYS` in `tools/game_profile.py`). The "
              "ones the C", f"reaches by their number ({sum(objects.values())} uses): "
              + ", ".join(f"{number} ({count})" for number, count in sorted(objects.items())) + ".", ""]

    # what is moved from one record to the next
    forms = Counter()
    for struct in (row[0].strip("`") for row in rows):
        for argument in re.findall(rf"\b{struct.upper()}\((\w+ [-+] 0x[0-9A-F]+u?)\)", code):
            forms[(struct, argument.split(" ", 1)[1])] += 1
    lines += ["Accesses a constant distance from the address a variable holds:", ""]
    lines += table(("Record", "Distance", "Uses", "Whole records"), [
        (f"`{struct}`", distance, count,
         "yes" if int(distance.split("0x")[1].rstrip("u"), 16) % names.structs[struct] == 0 else "**no**")
        for (struct, distance), count in sorted(forms.items())])

    # places with two uses
    bytes_of = defaultdict(set)
    for name, (address, size, array, _) in variables.items():
        for byte in range(size * (counts.get(name, 1) if array else 1)):
            bytes_of[address + byte].add(name)
    objects_area = range(0x4A40, 0x4A40 + 33 * 0x60)
    lines += ["## Places with two uses", "",
              "Bytes more than one name of `ram.h` covers, as runs. In the first list both names are the whole program's (a "
              "word and", "its bytes, a field and the block it is in); in the second, families of functions give the same "
              "bytes a meaning each.", ""]
    for title, wanted in (("The whole program's", False), ("The families'", True)):
        runs, last = [], None
        for address in RAM:
            found = frozenset(bytes_of.get(address, ()))
            if len(found) < 2 or any(name in families for name in found) != wanted:
                last = None
                continue
            if last is not None and (found & last or wanted):
                runs[-1][1] = address
                runs[-1][2] |= found
            else:
                runs.append([address, address, set(found)])
            last = found
        lines += [f"### {title}", ""]
        lines += table(("From", "To", "Names", ""), [
            (f"{first:04X}", f"{end:04X}", len(found), ", ".join(f"`{name}`" for name in sorted(
                found, key=lambda name: (variables[name][0], name)))) for first, end, found in runs])
    inside = sorted((variables[name][0], name) for name in variables if variables[name][0] in objects_area)
    lines += ["Variables in the objects' area (4A40-569F): "
              + (", ".join(f"`{name}` ({address:04X})" for address, name in inside) or "none") + ".", ""]

    # odd words
    odd = sorted((address, name) for name, (address, size, _, _) in variables.items() if size == 2 and address % 2)
    lines += ["## 16-bit values at odd addresses", "",
              f"{len(odd)} variables. A 16-bit read or write at an odd address stops an SH-2 (address error).", ""]
    lines += table(("Address", "Variable", "Uses", "Whose"), [
        (f"{address:04X}", f"`{name}`", words[name],
         "the program's" if name not in families else f"{len(families[name])} families'") for address, name in odd])
    across = Counter(re.findall(r"\bAT16\(([^;]*?), (-?\d+)\)", code))
    lines += ["Accesses of 16 bits across two variables, or a variable and a byte with no name (`AT16`):", ""]
    lines += table(("Variable", "Host offset", "Uses"), [(f"`{name}`", offset, count)
                                                         for (name, offset), count in sorted(across.items())])

    # memory by address
    lines += ["## Work RAM reached by an address", "", "Calls of the bus helpers in the C, whatever they reach (the board's "
              "devices go through `io_read8` and the like):", ""]
    lines += table(("Helper", "Calls"), [(f"`{helper}`", len(re.findall(rf"\b{helper}\(", code)))
                                         for helper in ("mem_read8", "mem_read16", "mem_write8", "mem_write16")])

    # arrays
    arrays = sorted((address, name) for name, (address, _, array, _) in variables.items() if array)
    lines += ["## Arrays", ""]
    lines += table(("Address", "Variable", "Element", "Elements", "Uses"), [
        (f"{address:04X}", f"`{name}`", f"{variables[name][1] * 8} bits", counts.get(name, "not said"), words[name])
        for address, name in arrays])

    lines += ["## Every variable", ""]
    lines += table(("Address", "Variable", "Type", "Uses", "Address taken", "Families"), [
        (f"{address:04X}", f"`{name}`", ("s" if signed else "u") + str(size * 8) + ("[]" if array else ""), words[name],
         words[f"{name}_ADDRESS"], ", ".join(sorted(families.get(name, ()))))
        for name, (address, size, array, signed) in sorted(variables.items(), key=lambda item: (item[1][0], item[0]))])
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_text("\n".join(lines).rstrip() + "\n", encoding="utf-8")
    print(f"{out}: {len(variables)} variables, {len(rows)} records, {len(odd)} 16-bit variables at odd addresses")


if __name__ == "__main__":
    main()
