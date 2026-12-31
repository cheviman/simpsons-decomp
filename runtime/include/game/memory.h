/**
 *    Name:        memory.h
 *    Description: what the game still knows by the place it had in the arcade's memory: the colours of its tiles
 *    Version:     0.2.0
 *    Created:     30-12-2026
 *    Modified:    31-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The game's state is a structure, struct game (the generated ram.h), with its records and variables by name and C pointers
 *    between them, and to the program's data, which has names (game/program_data.h). A place is the 16-bit number the original
 *    knows a thing by, and only one thing is left by its places:
 *
 *      0000-17FF  the colours of the tiles of the text layer, A and B, a byte a tile (screen.h draws with them), here. The
 *                 original follows a link that is nothing now and then, and nothing is place 0: what it finds and leaves
 *                 there are these colours (docs/ram_design.md)
 *
 *    What the original has after them is struct game's, and no place leads to it. The projection (projection.h) puts it at its
 *    places, to compare the state with the original's and for nothing else.
 */
#ifndef GAME_MEMORY_H
#define GAME_MEMORY_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define MEMORY_COLOURS      0x0000u     /* the tiles' colours, MEMORY_LAYER_TILES a layer */
#define MEMORY_LAYER_TILES  0x0800u
#define MEMORY_SIZE         0x1800u

extern uint8_t game_memory[MEMORY_SIZE];

/* The byte at 'place', below MEMORY_SIZE */
static inline uint8_t *memory_byte(uint32_t place)
{
	return &game_memory[place];
}

#ifdef __cplusplus
}
#endif

#endif
