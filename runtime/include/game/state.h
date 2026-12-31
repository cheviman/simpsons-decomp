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
 *    settings. Out of it are what only the original has: its stack (STATE_STACK), the copies it keeps of two of the
 *    board's registers, the banks of its ROM and its routines' scratch bytes (STATE_LEFT_OUT), which the game does not write.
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
/* The bank of the ROM the original has chosen and its copy of the board's control port; its copy of the sprite chip's control
   register; one of that bank; and the bytes any routine took for what it was doing, which here are variables of each function:
   {first, end} of each */
#define STATE_LEFT_OUT    { { 0x480Eu, 0x4810u }, { 0x4855u, 0x4856u }, { 0x489Eu, 0x489Fu }, { 0x48E8u, 0x4900u } }
/* ... and what the original writes and nobody reads, which the game does not write (tools/check_shared_bytes.py looks at every
   function): variables, {first, end} of each; and bytes of an object, {type, first, end} of each, of the objects of list 1, whose
   types they are. 34: the low byte of the number of the last cell looked at; 38: FFFF for no item, where the game has NULL */
#define STATE_UNREAD      { { 0x1856u, 0x1858u }, { 0x1881u, 0x1882u }, { 0x4A1Eu, 0x4A1Fu }, { 0x4A26u, 0x4A28u } }
#define STATE_UNREAD_LIST 0x5280u       /* 10 objects of 60 bytes, the type at 1 (its seven low bits) */
#define STATE_UNREAD_OF   { { 5u, 0x34u, 0x35u }, { 6u, 0x34u, 0x35u }, { 7u, 0x34u, 0x35u }, { 17u, 0x34u, 0x35u }, \
                            { 27u, 0x34u, 0x35u }, { 31u, 0x34u, 0x35u }, { 121u, 0x38u, 0x3Au } }
/* ... and the kind and the animation of a player's second sprite while it is off, {the object, first, end} of each of the four: the
   original leaves there what a register had. Who puts it on gives it both */
#define STATE_UNREAD_OFF  { { 0x4AA0u, 0x04u, 0x06u }, { 0x4B60u, 0x04u, 0x06u }, { 0x4C20u, 0x04u, 0x06u }, { 0x4CE0u, 0x04u, 0x06u } }
/* ... and the parent of a player's second sprite, one of the four, that a story has for an actor (it has a script), where it is no
   object: the original leaves there the number of the last balloon, and what was below it. The game's is NULL */
#define STATE_UNREAD_PARENT { 0x4AA0u, 0x4B60u, 0x4C20u, 0x4CE0u }
#define STATE_ACTOR_SCRIPT  0x2Eu       /* a word: where the actor's script goes on, 0 for none */
#define STATE_ACTOR_PARENT  0x40u       /* a word: its parent's place, the first object's or further on */
#define STATE_FIRST_OBJECT  0x4A40u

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
