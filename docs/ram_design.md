# The work RAM (4000-5FFF) as structures and pointers: design

The aim is the README's: the work RAM as one structure whose fields the C reaches by name, and the objects and records
as C pointers, laid out as the board's work RAM, so that every frame still compares byte for byte with the original's.
The next platform is the Sega Saturn: big endian, and an SH-2 stops on a 16-bit access at an odd address.
What the RAM holds is in [ram_inventory.md](ram_inventory.md).

## What does not change

- The work RAM's 8192 bytes and the 192 spare ones (below), each at its place. There is no copy to convert before comparing: the state hash, `kref`,
  `--dump` and the bus (`mem_read8`...) see the bytes at their addresses, as today.
- What the game keeps in those bytes. A link from one object to another (`parent`, `target`, `hit_by`, `draw_next`...)
  stays the 16-bit address the original writes: a host's pointer there would be another state, and wider than its field.
- The program's data (ROM) and the sound. (The video changed later: [native_video.md](native_video.md).)

## Since 30-12-2026

The game runs with no model of the board, and its memory is one (`runtime/include/game/memory.h`): the places of the
sprites it writes, of the objects' order by depth and of the palette jobs are in it too, so every pointer leads to the
bytes themselves and there are no copies (what "Pointers" says of them, below, was the board's model's). `struct
work_ram` goes by place, from 1840 to 5FFF. [native_video.md](native_video.md) has the memory's places.

## The structure

`ram.h` declares `struct work_ram`, and `ram` is the game's: `ram.game_mode`, `ram.camera_x`,
`ram.cage_parts_left`. It is written by the decompiler from `symbols.txt`, as the macros were.

- **Places with two uses.** 48E8-48FF is each family of functions' own scratch: a union with a view a family, whose
  names are all different and so need no prefix. `scene_timer` and `step_timer`, which share 480B, are a union too.
- **The objects** are `ram.objects`, 33 of `struct object`; `OBJECT_NUMBER(n)` points at one.
- **The spare RAM.** The game keeps some 60 more variables in 1840-18FF, bytes of the K052109's RAM that the chip never
  draws from. They are the game's, not the picture's, so they are fields of `ram` too, at their places
  (the profile's `SPARE_RAM`). The bus still finds them at their addresses, and the state hash takes them where
  the board has them. Nothing reads them while the tile ROM's window is open over that RAM: only the test mode opens it,
  with the interrupts off, and what it uses meanwhile is in the work RAM.
- **Checks when it is compiled.** A `_Static_assert` for the size and the place of every variable: a wrong layout does
  not build.

## Byte order

A little-endian host keeps the work RAM the other way round, as today, so that the 053248's words are its own. A
big-endian host keeps it as the board does. The structures' fields are declared in both orders, under
`GAME_BIG_ENDIAN` (`game/host.h`). The C is the same for both, because what depends on the order has a name:

| In the C | What it is |
|---|---|
| `ELEMENT(ram.player_controls, i)` | an element of an array in the work RAM |
| `AFTER(object, n)` | the record n places after one (before it, n negative) |
| `ACROSS16(ram.layer_a_scroll_x, 1)` | the 16 bits that start 1 byte into a variable and go on past it |
| `OBJECT(address)` | the object at a 16-bit address (a link's) |
| `ADDRESS(object)` | the 16-bit address of a record or a variable |

## 16-bit values at odd addresses

36 variables and, in every object, `x_speed`, `y`, `z_speed`, `hit_by` and `sprites`. Moving them would change the state.
The structures are packed (`#pragma pack(1)`, as they are today), so the compiler knows a field may be anywhere and
reads those by bytes where the processor needs it. For that to hold, the C reaches them only as fields: never through a
`uint16_t *`, which says the address is even. `RAM16`, which made one, goes; `ACROSS16` goes through a packed structure.

The cost is that a compiler for the SH-2 may read the fields at even offsets by bytes too. Nothing here avoids that yet:
a port could say that a record is at an even address, but a link the game never set could be odd, so it has to be
measured and checked there first.

## Pointers

A variable, a parameter or a result that holds a record's address becomes a pointer to it: `struct object *object`,
`object->flags`. The addresses are turned into pointers where they are read from a link, `OBJECT(object->parent)`, and
back where one is stored, `ADDRESS(object)`. Every address has a pointer and every pointer gives its address back, so a
conversion never loses a value, whatever the variable held.

A null link is followed by the original too: it reads the K052109's RAM at 0000. Today each access makes a copy of
those bytes. A pointer lives longer than one access, so its copy has to as well: the copies stay until the frame ends,
follow what the bus writes under them, and there is one place for each of the 65,536 addresses, so they never run out
and two pointers to one address are the same pointer. A port of the board that answers when it is read (the inputs, the
sound's) reads 0 through a pointer.

What a routine leaves in a register for one it calls is a parameter of that one, a 16-bit value where it is not always a
record's address.

## Where the change is made

In the core, `decompiler/open_ram.py`: a last step over the C the decompiler has written, before it goes to the files.
It parses that C, finds which variables hold a record's address (they are read through, or handed to what reads through
them), and writes the declarations, the accesses and the conversions. A game turns it on in its profile (`OPEN_RAM`);
without it the C comes out as before.

Being a last step, it can be undone: `tools/check_open_ram.py` puts the addresses back in the new C and compares it with
the C written without the step. They have to say the same, statement by statement. `tools/check_c_types.py` works out
the type of every expression and the place of every field, in both byte orders. Neither says anything about what a
compiler thinks of the new C, nor about the runtime's part (the copies, `ADDRESS`), which only the scenarios check.

## What a big-endian host still lacks

The game's C and the program's data have nothing left to do: the loader and `data_record` (`runtime/src/game_program.c`)
leave the bytes as they are there (a record or a list whose bytes lie together is not even copied), and `ram.h` declares the data's structures in both orders, as the work RAM's.
`tools/check_same_c.py --big-endian` runs the C that way. The C of the sound program (`src/sound`) still reads parts of
its variables as a little-endian host's (`AS8`, `AT8`); the game does not run it, its own sound engine plays.

## Parts

1. The inventory.
2. This design.
3. The variables: `struct work_ram`, and the runtime in both byte orders.
4. The objects and the records as pointers.

Until someone with a compiler builds it and runs `tools/check_scenarios.py --video --sound` and
`tools/check_structure.py`, none of this is checked against the reference.
