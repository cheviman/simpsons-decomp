/**
 *    Name:        support.h
 *    Description: what the decompiled 053248 program (src/) uses besides its own C: the work RAM, the program's data
 *                 from the assets, the board's devices on the bus, the bank, the frame and the interrupts, and the
 *                 CPU's arithmetic where the IR does not spell it out
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The work RAM is the board's (simpsons/machine.h). The generated ram.h declares it as one structure, struct
 *    work_ram, whose fields the C reaches by name (ram.game_mode), and the records as pointers to structures. A
 *    little-endian host keeps it the other way round (the byte at the RAM's last address first), so that a value of
 *    the big-endian 053248 at any address is a plain value of the host's; a big-endian host keeps it as the board
 *    does. The structures declare their fields in both orders (GAME_BIG_ENDIAN), and what else depends on the order
 *    has a name, so that the C is the same for both: ELEMENT an element of an array, AFTER the record so many places
 *    on, ADDRESS a pointer's 16-bit address (the links in the RAM stay addresses), ACROSS16 the 16 bits that go past
 *    a variable. The program's data, below, is in the host's order too (data_record and the loader of the tables,
 *    game_program.c). AS8 and AT8, a part of a variable by its place in the host, are a little-endian host's: the C of
 *    the sound program reads them, the game's does not. The build turns strict aliasing off for this code.
 *    The variables the game keeps in the spare part of the tile chip's RAM (1840-18FF) are in the same structure, after
 *    the work RAM's (simpsons/machine.h).
 *
 *    The program's data is its assets' (game/assets.h), read through the bank the CPU has, as the program reads it: a
 *    table the C reads by name is NAME[i], a copy the loader makes of it with each element in the host's byte order
 *    (src/table.c's registry gives its place and the width of its elements); an address the program keeps in its
 *    variables (a pointer into its data) is a CPU address, which data_at() finds through the bank, and DATA16(address)
 *    reads the data there as the program has it, big endian. The board's devices (0000-3FFF: the palette, the
 *    K052109, the sprite RAM, the ports) are reached through the bus, by name: io_write8(IO_1FC2, value).
 */
#ifndef GAME_SUPPORT_H
#define GAME_SUPPORT_H

#include "konami/ops.h"
#include "simpsons/frame.h"
#include "simpsons/machine.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Functions that stop the game: the C compiler knows they do not come back */
#if defined(_MSC_VER)
#define GAME_NORETURN __declspec(noreturn)
#else
#define GAME_NORETURN _Noreturn
#endif

/* A game function the board puts its own in place of (runtime/replaced.txt): tools/decompile.py writes its
   definition as BOARD_ORIGINAL(name), which keeps the original as original_name */
#define BOARD_ORIGINAL(name) original_##name

/* ---- the work RAM ---- */

#define GAME_BIG_ENDIAN SIMPSONS_BIG_ENDIAN

/* The work RAM's bytes, which the generated ram.h sees as its struct work_ram */
static inline void *work_ram_bytes(void)
{
	return simpsons_board.work_ram;
}

/* The structure of 'size' bytes at the 16-bit address 'address', in the work RAM or a copy of what is there on the
   board (simpsons/machine.h): ram.h declares its fields in both byte orders */
#define ram_at(address, size) simpsons_work_ram_at((uint16_t)(address), (size))

/* The 16-bit address of the record or variable 'pointer' points at */
#define ADDRESS(pointer) simpsons_address_of((pointer), (uint32_t)sizeof(*(pointer)))

/* The record 'n' places after the one 'record' points at (n negative: before it). It goes by the address, so that it
   may leave the work RAM */
#define AFTER(record, n) \
	((__typeof__(record))simpsons_work_ram_at((uint16_t)(simpsons_address_of((record), (uint32_t)sizeof(*(record))) \
		+ (uint32_t)(n) * (uint32_t)sizeof(*(record))), (uint32_t)sizeof(*(record))))

/* Element 'i' of an array field of struct work_ram, as an lvalue. 'i' is a 16-bit distance with its sign, which may
   leave the array for its neighbours in the work RAM: the place is worked out as a number, so that the compiler
   takes it for no element of the array. A little-endian host has the elements from the last */
#if GAME_BIG_ENDIAN
#define GAME_ELEMENT_AT(array, i) ((intptr_t)(int16_t)(i))
#else
#define GAME_ELEMENT_AT(array, i) ((intptr_t)(sizeof(array) / sizeof((array)[0])) - 1 - (intptr_t)(int16_t)(i))
#endif
#define GAME_ELEMENT_PLACE(array, i) \
	((uintptr_t)&(array) + (uintptr_t)(GAME_ELEMENT_AT(array, i) * (intptr_t)sizeof((array)[0])))
#if defined(__GNUC__)
/* (the structure is packed: an element may be at any address, which the type says for a processor that minds) */
#define ELEMENT(array, i) \
	(*__extension__({ \
		typedef __typeof__((array)[0]) game_element __attribute__((__aligned__(1))); \
		(game_element *)GAME_ELEMENT_PLACE(array, i); \
	}))
#else
#define ELEMENT(array, i) (*(__typeof__(&(array)[0]))GAME_ELEMENT_PLACE(array, i))
#endif

/* The 16 bits that start 'b' bytes into 'variable' in the board's order (b may be negative, or run past its end), as
   an lvalue. Through a packed structure: the place may be odd */
#pragma pack(push, 1)
struct game_across16
{
	uint16_t value;
};
#pragma pack(pop)
#if GAME_BIG_ENDIAN
#define GAME_ACROSS16_AT(variable, b) ((intptr_t)(b))
#else
#define GAME_ACROSS16_AT(variable, b) ((intptr_t)sizeof(variable) - (intptr_t)(b) - 2)
#endif
#define ACROSS16(variable, b) \
	(((struct game_across16 *)((uintptr_t)&(variable) + (uintptr_t)GAME_ACROSS16_AT(variable, b)))->value)

/* Does not compile where 'field' of struct work_ram (ram.h) is not at its 16-bit address on this host */
#define GAME_RAM_OFFSET(address) ((address) >= SIMPSONS_WORK_RAM ? (address) - SIMPSONS_WORK_RAM \
	: SIMPSONS_WORK_RAM_SIZE + ((address) - SIMPSONS_SPARE_RAM))
#if GAME_BIG_ENDIAN
#define GAME_WORK_RAM_OFFSET(field, address) ((size_t)GAME_RAM_OFFSET(address))
#else
#define GAME_WORK_RAM_OFFSET(field, address) \
	((size_t)(SIMPSONS_GAME_RAM_SIZE - GAME_RAM_OFFSET(address)) - sizeof(((struct work_ram *)0)->field))
#endif
#define WORK_RAM_PLACE(field, address) \
	_Static_assert(offsetof(struct work_ram, field) == GAME_WORK_RAM_OFFSET(field, address), \
		#field " is not at its place in the work RAM")

/* A part of a variable, or a variable read with another width: 'offset' bytes from the host's start of it. These are
   a little-endian host's: the first byte there is the value's low one */
#define AS8(variable)  (*(uint8_t *)&(variable))
#define AS16(variable) (*(uint16_t *)&(variable))
#define AT8(variable, offset)  (*(uint8_t *)((uint8_t *)&(variable) + (offset)))
#define AT16(variable, offset) (*(uint16_t *)((uint8_t *)&(variable) + (offset)))

/* ---- the program's data ---- */

/* The data at a CPU address the program holds, through the bank the CPU has: the assets' byte there (the work RAM's
   where the program set the pointer there). Where the assets have none (the program's code), the program stops */
const uint8_t *data_at(uint32_t address);

static inline uint32_t data8(uint32_t address)
{
	return *data_at(address);
}

static inline uint32_t data16(uint32_t address)
{
	return (uint32_t)*data_at(address) << 8 | *data_at((address + 1u) & 0xFFFFu);
}

/* A record of the program's data at an address the program holds: its 'size' bytes in the host's order, as the work
   RAM's structures (a little-endian host has them the other way round: ram.h declares its fields from its end there) */
const void *data_record(uint32_t address, uint32_t size);

#define DATA8(address)   data8(address)
#define DATA16(address)  data16(address)
#define DATA8S(address)  ((int8_t)data8(address))
#define DATA16S(address) ((int16_t)data16(address))

/* A table the C reads by name (the registry, src/table.c): its name, its place in the program (the assets'), the
   pointer the loader sets to its copy, and the bytes of its elements, which the copy has in the host's order */
typedef struct
{
	const char *name;
	uint32_t place;
	const void **data;
	uint32_t element;
} game_table;

extern const game_table game_tables[];
extern const size_t game_table_count;

/* A table read with another width than its elements': 'offset' bytes into it, as the program has it */
#define TABLE8(table, offset)  DATA8(table##_ADDRESS + (offset))
#define TABLE16(table, offset) DATA16(table##_ADDRESS + (offset))

/* The start of the program bank's window (6000-7FFF), whatever bank the CPU's lines chose: where the fixed program reads
   data a bank holds at the same place in each (an animation bank's set index), in the bank it chose by a table */
#define BANK_WINDOW 0x6000u

/* A place in the 256-byte page 'base' points into, 'low' bytes from its start */
#define IN_PAGE(base, low) (((base) & ~0xFFu) | (low))

/* ---- the bus: the board's devices (0000-3FFF), and what a computed address reaches ---- */

static inline uint32_t mem_read8(uint32_t address)
{
	return simpsons_read((uint16_t)address);
}

static inline uint32_t mem_read16(uint32_t address)
{
	const uint32_t high = simpsons_read((uint16_t)address);

	return high << 8 | simpsons_read((uint16_t)(address + 1u));
}

static inline void mem_write8(uint32_t address, uint32_t data)
{
	simpsons_write((uint16_t)address, (uint8_t)data);
}

static inline void mem_write16(uint32_t address, uint32_t data)
{
	simpsons_write((uint16_t)address, (uint8_t)(data >> 8));
	simpsons_write((uint16_t)(address + 1u), (uint8_t)data);
}

#define io_read8(address)          mem_read8(address)
#define io_read16(address)         mem_read16(address)
#define io_write8(address, data)   mem_write8((address), (data))
#define io_write16(address, data)  mem_write16((address), (data))

/* ---- the board's memories, a place at a time ---- */

/* A cell of the tile layers is a place in the K052109's RAM: its tile there (2000-37FF), its colour 0x2000 before; the
   next cell is the next place, the row below 0x40 further. The functions of the colour take the cell's place too */
#define TILE_TO_COLOUR 0x2000u

static inline uint32_t tile_at(uint32_t place)
{
	return mem_read8(place);
}

static inline void put_tile(uint32_t place, uint32_t tile)
{
	mem_write8(place, tile);
}

/* two cells side by side, a byte each */
static inline void put_two_tiles(uint32_t place, uint32_t tiles)
{
	mem_write16(place, tiles);
}

static inline uint32_t tile_colour_at(uint32_t place)
{
	return mem_read8(place - TILE_TO_COLOUR);
}

static inline void put_tile_colour(uint32_t place, uint32_t colour)
{
	mem_write8(place - TILE_TO_COLOUR, colour);
}

static inline void put_two_tile_colours(uint32_t place, uint32_t colours)
{
	mem_write16(place - TILE_TO_COLOUR, colours);
}

/* the palette RAM (0000-0FFF while the board shows it there): a colour is a word */
static inline uint32_t palette_colour_at(uint32_t place)
{
	return mem_read16(place);
}

static inline void set_palette_colour(uint32_t place, uint32_t colour)
{
	mem_write16(place, colour);
}

static inline uint32_t palette_byte_at(uint32_t place)
{
	return mem_read8(place);
}

static inline void set_palette_byte(uint32_t place, uint32_t half)
{
	mem_write8(place, half);
}

/* a line's horizontal scroll in the K052109's RAM */
static inline void set_line_scroll(uint32_t place, uint32_t scroll)
{
	mem_write16(place, scroll);
}

/* the sprite RAM (2000-2FFF while the board shows it there) */
static inline void put_sprite_word(uint32_t place, uint32_t word)
{
	mem_write16(place, word);
}

static inline uint32_t read_inputs(uint32_t place)
{
	return mem_read8(place);
}

/* ---- a stretch of memory, whatever is there: the CPU's block instructions, a byte (or a word) after another, up ---- */

static inline void copy_bytes(uint32_t to, uint32_t from, uint32_t count)
{
	for (; count != 0u; count--)
		mem_write8(to++, mem_read8(from++));
}

static inline void fill_bytes(uint32_t to, uint32_t value, uint32_t count)
{
	for (; count != 0u; count--)
		mem_write8(to++, value);
}

static inline void fill_words(uint32_t to, uint32_t value, uint32_t count)
{
	for (; count != 0u; count--, to += 2u)
		mem_write16(to, value);
}

/* ---- decimal sums: two digits a byte (0x99 is 99, and adding it takes one away), as the game's scores, clocks and
   places are kept. What is no digit adds as the original's "ADDA; DAA" does: the binary sum, 6 more where the low digits
   pass 9 and 0x60 more where the sum passes 99 ---- */

/* does the sum pass 99? */
static inline uint32_t bcd_add8_carry(uint32_t a, uint32_t b)
{
	return (a & 0xFFu) + (b & 0xFFu) > 0x99u;
}

static inline uint32_t bcd_add_digits(uint32_t a, uint32_t b, uint32_t carry)
{
	const uint32_t sum = (a & 0xFFu) + (b & 0xFFu) + carry;

	return (sum + ((a & 0x0Fu) + (b & 0x0Fu) + carry > 9u ? 0x06u : 0u) + (sum > 0x99u ? 0x60u : 0u)) & 0xFFu;
}

static inline uint32_t bcd_add8(uint32_t a, uint32_t b)
{
	return bcd_add_digits(a, b, 0u);
}

static inline uint32_t bcd_add16(uint32_t a, uint32_t b)
{
	return bcd_add_digits(a >> 8, b >> 8, bcd_add8_carry(a, b)) << 8 | bcd_add8(a, b);
}

/* ---- the CPU's arithmetic the IR leaves to helpers: the carry and the overflow of a + b + c, a - b - c ---- */

static inline uint32_t konami_carry_add8(uint32_t a, uint32_t b, uint32_t c)
{
	return (a & 0xFFu) + (b & 0xFFu) + (c & 1u) > 0xFFu;
}

static inline uint32_t konami_carry_add16(uint32_t a, uint32_t b, uint32_t c)
{
	return (a & 0xFFFFu) + (b & 0xFFFFu) + (c & 1u) > 0xFFFFu;
}

static inline uint32_t konami_carry_sub8(uint32_t a, uint32_t b, uint32_t c)
{
	return (a & 0xFFu) < (b & 0xFFu) + (c & 1u);
}

static inline uint32_t konami_carry_sub16(uint32_t a, uint32_t b, uint32_t c)
{
	return (a & 0xFFFFu) < (b & 0xFFFFu) + (c & 1u);
}

static inline uint32_t konami_overflow_add8(uint32_t a, uint32_t b, uint32_t c)
{
	const uint32_t r = a + b + (c & 1u);

	return ((a ^ r) & (b ^ r) & 0x80u) != 0;
}

static inline uint32_t konami_overflow_add16(uint32_t a, uint32_t b, uint32_t c)
{
	const uint32_t r = a + b + (c & 1u);

	return ((a ^ r) & (b ^ r) & 0x8000u) != 0;
}

static inline uint32_t konami_overflow_sub8(uint32_t a, uint32_t b, uint32_t c)
{
	const uint32_t r = a - b - (c & 1u);

	return ((a ^ b) & (a ^ r) & 0x80u) != 0;
}

static inline uint32_t konami_overflow_sub16(uint32_t a, uint32_t b, uint32_t c)
{
	const uint32_t r = a - b - (c & 1u);

	return ((a ^ b) & (a ^ r) & 0x8000u) != 0;
}

/* ---- the bank, the frame and the interrupts ---- */

/* SETLN: the CPU's output lines, the program bank at 6000-7FFF */
void set_lines(uint32_t value);

/* Where the program finds nothing to do until its next frame (simpsons/frame.h's waits): the board moves on to its
   next VBLANK (frame timing: instructions take no time); then the program takes the interrupts the board raised,
   and where its IRQ handler takes the sprite DMA's FIRQ (firq_point) */
void frame_wait(uint32_t wait);
void take_interrupts(void);
void firq_point(void);

/* The CC's interrupt mask (I: the IRQ, F: the FIRQ), the runtime's: ORCC and ANDCC set and clear it, a PULLS of the
   CC puts back what a PUSHS of it saved (with interrupt_mask(): the mask's bits of the CC) */
void enable_irq(void);
void disable_irq(void);
void enable_firq(void);
void disable_firq(void);
void and_mask(uint32_t cc);
void or_mask(uint32_t cc);
void restore_mask(uint32_t cc);
uint32_t interrupt_mask(void);

/* The code the board runs by itself (src/table.c) */
void game_entry(void);      /* the reset's */
void game_irq(void);        /* the IRQ's handler */
void game_firq(void);       /* the FIRQ's handler */

/* What the code carries in its registers from one routine to a later one, which the C keeps as globals (src/game.h,
   src/table.c): the runtime puts back what an interrupt's handler found there when the handler returns, as the CPU's
   RTI does */
extern uint16_t *const game_context[];
extern const size_t game_context_count;

/* The default of a switch on a jump's target, with decompile.py --checks: the original would jump to 'address', which
   no case handles */
GAME_NORETURN void invalid_jump(uint32_t address);

/* A function the C cannot follow the stack of, which only a mistaken table leads to: the program cannot go on */
GAME_NORETURN void lost_stack(uint32_t place);

/* An opcode the CPU does not know (MAME logs it and goes on): no code the analysis finds runs one */
void illegal_opcode(uint32_t opcode);

/* With tools/decompile.py --trace, every function calls game_trace when it starts and every block of code
   game_trace_block: the last ones are shown when the program stops */
void game_trace(uint32_t place);
void game_trace_block(uint32_t place);

/* ---- the screen's edges, as an object's x reads them ----
   The board shows objects with x 0040-017F (SCREEN_LEFT up to SCREEN_RIGHT); an object is put in a little past a
   side and taken away, stopped or turned back a little past one. The code's numbers for those places are written
   by the edge and how far past it they are (symbols.txt constant and window lines), so that a port with a wider
   screen moves them: SCREEN_MORE_LEFT and SCREEN_MORE_RIGHT are how much more it shows at each side (a port's
   console build, SIMPSONS_CONSOLE, sets screen_more_left and screen_more_right every frame), 0 on the board. */
#define SCREEN_LEFT  0x40
#define SCREEN_RIGHT 0x180
#ifdef SIMPSONS_CONSOLE
extern int screen_more_left, screen_more_right;
#define SCREEN_MORE_LEFT  screen_more_left
#define SCREEN_MORE_RIGHT screen_more_right
#else
#define SCREEN_MORE_LEFT  0
#define SCREEN_MORE_RIGHT 0
#endif
/* The x 'margin' past the left edge (to its left) and past the right edge (the first x right of it); a negative
   margin is inside the screen */
#define PAST_LEFT(margin)  (SCREEN_LEFT - SCREEN_MORE_LEFT - (margin))
#define PAST_RIGHT(margin) (SCREEN_RIGHT + SCREEN_MORE_RIGHT + (margin))
/* How many x there are from PAST_LEFT(left_margin) up to PAST_RIGHT(right_margin): what the code compares an x less
   PAST_LEFT(left_margin) with, unsigned, to tell whether it is in between */
#define SCREEN_SPAN(left_margin, right_margin) (PAST_RIGHT(right_margin) - PAST_LEFT(left_margin))
/* Whether x is 'from' or right of it and left of 'to', as the CPU tells it: x less 'from' below the range's length,
   unsigned in 16 bits (an x left of 0 is right of every other, as FFxx) */
#define X_BETWEEN(x, from, to) ((uint16_t)((x) - (from)) < (uint16_t)((to) - (from)))

#ifdef __cplusplus
}
#endif

/* where the C never goes: past a switch whose every case returns (C23's unreachable()) */
#ifndef unreachable
#if defined(_MSC_VER)
#define unreachable() __assume(0)
#else
#define unreachable() __builtin_unreachable()
#endif
#endif

#endif
