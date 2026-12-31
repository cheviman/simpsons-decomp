/**
 *    Name:        support.h
 *    Description: what the decompiled sound program uses besides its own C and the sound layer: its data and what goes
 *                 between it and the game
 *    Version:     0.3.0
 *    Created:     06-11-2026
 *    Modified:    31-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    What the program knows is in one structure of its own (sound.h: struct driver), and its data is the assets': each table,
 *    instrument and song is a pointer set when they are loaded (runtime/src/sound_program.c).
 */
#ifndef SOUND_SUPPORT_H
#define SOUND_SUPPORT_H

#include "game/host.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/* ---- the data ---- */

/* A table the C reads by name (src/sound/tables.c): the name, which is the assets' too; the pointer sound_program_load sets
   to it; how many entries it can be asked for (256: by a byte, whatever it has); what each takes; and how many bytes each
   value of an entry has ("22211"), so that they are in the computer's order there ("1": any number of bytes) */
typedef struct
{
	const char *name;
	const void **data;
	size_t entries, entry;
	const char *values;
} sound_table;

extern const sound_table sound_tables[];
extern const size_t sound_table_count;

/* A byte of a track, and the time it takes to come to it */
uint8_t track_byte(const uint8_t *place);

/* ---- between the game and the program ---- */

/* What the game asked for last, with its argument in the high byte, and the argument alone; and what the program answers:
   the answer, and in the high byte the argument it had */
uint16_t sound_request(void);
uint8_t sound_request_argument(void);
void sound_answer(uint16_t answer);

/* Where a request that waits comes in, once a pass: the program's sound_command runs then */
void take_request(void);

/* Which of the sampler's voices play, a bit each */
uint8_t samples_playing(void);

/* ---- the C itself ---- */

/* The program has its own of a few functions (runtime/sound_replaced.txt): what they were is under this name, in
   src/sound/self_test.c, which is not built */
#define BOARD_ORIGINAL(name) original_##name

#endif
