# license:BSD-3-Clause
# copyright-holders:Sebastian Toyos
"""
Name:        left_out.py
Description: what a comparison of the game's memory with the original's leaves out, as runtime/include/game/state.h says it for the
             frames' hash (STATE_LEFT_OUT, STATE_UNREAD, STATE_UNREAD_OF, STATE_UNREAD_OFF, STATE_UNREAD_PARENT): places(memory) gives them for a memory,
             blank(memory) the memory with them at 0. A memory may be a piece of it: 'base' is its first place
Version:     1.0.0
Created:     31-12-2026
Modified:    31-12-2026
Author:      Sebastian Toyos
"""
import re
from functools import lru_cache
from pathlib import Path

HEADER = Path(__file__).resolve().parent.parent / "runtime/include/game/state.h"
OBJECTS, SIZE = 10, 0x60


@lru_cache(None)
def said(header=HEADER):
    """{macro: its rows of numbers} of the header, and the place of the list"""
    text = header.read_text(encoding="ascii").replace("\\\n", "")
    rows = {}
    for name in ("STATE_LEFT_OUT", "STATE_UNREAD", "STATE_UNREAD_OF", "STATE_UNREAD_OFF"):
        line = re.search(rf"^#define {name}\s+\{{(.*)\}}\s*$", text, re.M)
        rows[name] = [tuple(int(one.strip().rstrip("u"), 0) for one in row.split(",")) for row in re.findall(r"\{([^{}]+)\}", line[1])]
        if not rows[name]:
            raise ValueError(f"{header.name}: {name} has no rows")
    line = re.search(r"^#define STATE_UNREAD_PARENT\s+\{(.*)\}\s*$", text, re.M)
    rows["STATE_UNREAD_PARENT"] = [int(one.strip().rstrip("u"), 0) for one in line[1].split(",")]
    rows["actor"] = [int(re.search(rf"^#define STATE_{name}\s+(0x\w+?)u", text, re.M)[1], 16) for name in ("ACTOR_SCRIPT", "ACTOR_PARENT", "FIRST_OBJECT")]
    return rows, int(re.search(r"^#define STATE_UNREAD_LIST\s+0x(\w+?)u", text, re.M)[1], 16)


def places(memory, base=0, header=HEADER):
    """{place} left out of a memory (or a piece of it, from the place 'base' on)"""
    rows, first = said(header)
    found = {place for name in ("STATE_LEFT_OUT", "STATE_UNREAD") for start, end in rows[name] for place in range(start, end)}
    for start in range(first, first + OBJECTS * SIZE, SIZE):
        if base <= start and start + SIZE <= base + len(memory):
            found |= {start + at for type_, low, high in rows["STATE_UNREAD_OF"] if memory[start + 1 - base] & 0x7F == type_ for at in range(low, high)}
    for start, low, high in rows["STATE_UNREAD_OFF"]:
        if base <= start and start + SIZE <= base + len(memory) and memory[start - base] == 0:
            found |= set(range(start + low, start + high))
    script, parent, objects = rows["actor"]
    for start in rows["STATE_UNREAD_PARENT"]:
        if base <= start and start + SIZE <= base + len(memory):
            word = lambda at: memory[start + at - base] << 8 | memory[start + at + 1 - base]
            if word(script) and word(parent) < objects:
                found |= {start + parent, start + parent + 1}
    return {place for place in found if base <= place < base + len(memory)}


def blank(memory, base=0, header=HEADER):
    """The memory with what is left out at 0"""
    now = bytearray(memory)
    for place in places(memory, base, header):
        now[place - base] = 0
    return bytes(now)
