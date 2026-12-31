/**
 *    Name:        board_support.h
 *    Description: what the sound program's C with the Z80's time uses: its memory, the board's registers on its
 *                 bus, and the sound board's timing model
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    For the reference tools alone: tools/decompile_sound.py --timed writes that C into build/sound_timed. The game's
 *    (src/sound) has sound/support.h and the sound layer in place of this.
 *    The program's memory is the sound board's (simpsons/sound_board.h): SOUND_RAM8/16 is the Z80's RAM
 *    (F000-F7FF), and a computed address goes over the Z80's bus (z80_read8 and the rest: the RAM, the YM2151,
 *    FA00, the K053260 with the ports between the two CPUs, the bank at 8000-BFFF and its register FE00). The
 *    program's data: a table the C reads by name (NAME[i]) is a pointer the board sets from the table registry
 *    (src/sound/tables.c), and an address of the program's data it keeps in its variables (a pointer into a
 *    track, a patch, a sample's record) reaches it through simpsons_sound_data_at (SOUND_ROM8, sound_rom_at).
 */
#ifndef SOUND_BOARD_SUPPORT_H
#define SOUND_BOARD_SUPPORT_H

#include "simpsons/sound_board.h"
#include "sound/board_bus.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define SOUND_RAM8(address)  (simpsons_sound.ram[(address) & (SIMPSONS_SOUND_RAM_SIZE - 1u)])
#define SOUND_RAM16(address) (*(uint16_t *)&simpsons_sound.ram[(address) & (SIMPSONS_SOUND_RAM_SIZE - 1u)])
#define SOUND_RAM8S(address)  (*(int8_t *)&SOUND_RAM8(address))
#define SOUND_RAM16S(address) (*(int16_t *)&SOUND_RAM8(address))

/* A table of the sound program its C reads by name (the decompiler's registry, src/sound/tables.c): its
   name, its address, and the pointer the board sets to its data */
typedef struct
{
	const char *name;
	uint32_t address;
	const void **data;
} sound_table;

extern const sound_table sound_tables[];
extern const size_t sound_table_count;

/* A table read with another width than its elements': 'offset' bytes into it */
#define TABLE8(table, offset)  (*(const uint8_t *)((const uint8_t *)table##_data + (offset)))
#define TABLE16(table, offset) (*(const uint16_t *)((const uint8_t *)table##_data + (offset)))

/* The program's data where an address the program holds falls (simpsons_sound_data_at) */
#define SOUND_ROM8(address)  (*simpsons_sound_data_at(address))
#define SOUND_ROM16(address) ((uint16_t)(SOUND_ROM8(address) | SOUND_ROM8((address) + 1u) << 8))

/* Where an address of the RAM or the program's data is: the program's structures (sound.h) are laid over
   these bytes, so the RAM compares byte for byte with the reference */
#define sound_ram_at(address) ((void *)&simpsons_sound.ram[(address) & (SIMPSONS_SOUND_RAM_SIZE - 1u)])
/* (a record of the program's data, a patch or a sample's, is a copy of its bytes at the address, as the program reads
   them from one piece of the assets into the next: simpsons_sound_record) */
#define sound_rom_at(address) simpsons_sound_record(address)

/* A pointer moved to another place of its 256-byte page: the low byte replaced */
#define IN_PAGE(pointer, low) ((uint16_t)(((pointer) & 0xFF00u) | (low)))

/* A part of a variable or field read on its own: the variable's first bytes, or bytes further in */
#define AS8(variable)  (*(uint8_t *)&(variable))
#define AS16(variable) (*(uint16_t *)&(variable))
#define AT8(variable, offset)  (*(uint8_t *)((uint8_t *)&(variable) + (offset)))
#define AT16(variable, offset) (*(uint16_t *)((uint8_t *)&(variable) + (offset)))

/* The board puts its own in place of a function of the program (runtime/sound_board_replaced.txt): the original
   keeps its C under this name */
#define BOARD_ORIGINAL(name) original_##name

/* A jump through a table or a record's slot to an address none of its handlers has: the original would run
   whatever is there; the game stops */
#if defined(_MSC_VER)
__declspec(noreturn)
#else
_Noreturn
#endif
void sound_invalid_jump(uint32_t address);    /* the default of a switch on a jump's target */

/* 1 when the byte has an even number of bits set: the Z80's P/V after logic */
static inline uint32_t parity8(uint32_t value)
{
	value &= 0xff;
	value ^= value >> 4;
	value ^= value >> 2;
	value ^= value >> 1;
	return (~value) & 1u;
}

/* The flags of a + b + carry and a - b - borrow at 8 and 16 bits, where the program keeps them */
static inline uint32_t z80_carry_add8(uint32_t a, uint32_t b, uint32_t c)
{
	return ((a & 0xff) + (b & 0xff) + c) >> 8 & 1u;
}

static inline uint32_t z80_carry_sub8(uint32_t a, uint32_t b, uint32_t c)
{
	return ((a & 0xff) - (b & 0xff) - c) >> 8 & 1u;
}

static inline uint32_t z80_carry_add16(uint32_t a, uint32_t b, uint32_t c)
{
	return ((a & 0xffff) + (b & 0xffff) + c) >> 16 & 1u;
}

static inline uint32_t z80_carry_sub16(uint32_t a, uint32_t b, uint32_t c)
{
	return ((a & 0xffff) - (b & 0xffff) - c) >> 16 & 1u;
}

static inline uint32_t z80_overflow_add8(uint32_t a, uint32_t b, uint32_t c)
{
	const uint32_t result = a + b + c;

	return ((a ^ result) & (b ^ result)) >> 7 & 1u;
}

static inline uint32_t z80_overflow_sub8(uint32_t a, uint32_t b, uint32_t c)
{
	const uint32_t result = a - b - c;

	return ((a ^ b) & (a ^ result)) >> 7 & 1u;
}

static inline uint32_t z80_overflow_add16(uint32_t a, uint32_t b, uint32_t c)
{
	const uint32_t result = a + b + c;

	return ((a ^ result) & (b ^ result)) >> 15 & 1u;
}

static inline uint32_t z80_overflow_sub16(uint32_t a, uint32_t b, uint32_t c)
{
	const uint32_t result = a - b - c;

	return ((a ^ b) & (a ^ result)) >> 15 & 1u;
}

#endif
