/**
 *    Name:        state.h
 *    Description: the state of the game that a frame leaves, for a run of it to be compared with another
 *    Version:     0.1.0
 *    Created:     30-12-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The game and the reference (the original program on the board's model) each say their state in these terms, and the
 *    same function makes its hash: a frame whose hashes are the same left the same memory, the same screen and the same
 *    settings. Out of it are what only the original has: its stack (STATE_STACK), and the copies it keeps of two of the
 *    board's registers (STATE_LEFT_OUT), which the game does not write.
 */
#ifndef GAME_STATE_H
#define GAME_STATE_H

#include "game/screen.h"

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define STATE_MEMORY_SIZE 0x6000u
#define STATE_SETTINGS    0x80u
#define STATE_STACK       0x5D80u       /* up to 5DFF */
#define STATE_STACK_END   0x5E00u
/* the copy of the board's control port, and of the sprite chip's control register */
#define STATE_LEFT_OUT    { 0x480Fu, 0x4855u }

struct game_state
{
	/* The memory by its places (game/memory.h), in their order. Only the stretches the game uses are looked at: 0000-17FF,
	   1840-18FF, 2000-317F, 3840-386F, 3C00-3DFF, 4000-5FFF */
	uint8_t memory[STATE_MEMORY_SIZE];
	uint8_t settings[STATE_SETTINGS];
	/* The screen: its tiles, scrolls (9 bits of an x, 8 of a y), depths, colours, pages, flips and the sprites it took.
	   (The tiles' colours are the memory's) */
	struct screen screen;
};

uint64_t game_state_hash(const struct game_state *state);

#ifdef __cplusplus
}
#endif

#endif
