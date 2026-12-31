/**
 *    Name:        program_data.h
 *    Description: the game's data as its C has it: tables and records by name, each with its type, and pointers where one
 *                 leads to another
 *    Version:     0.1.0
 *    Created:     30-12-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The assets have the data as pieces with a name (assets/data), and in the place of each address the original had, the name
 *    of what it leads to. Nothing says where a piece was in the program, and nothing of the game asks. src/table.c says what
 *    each table the C reads by name is made of (game_tables) and what the kinds of record are (game_records): the loader
 *    (runtime/src/program_data.c) makes each table of its piece, and with it all it leads to, as the C declares them.
 *
 *    A piece is followed by the next one of layout.txt, as in the original, where some lists are read past their end.
 *
 *    A list of bytes, a story's script, can lead to other data too: data_link().
 */
#ifndef GAME_PROGRAM_DATA_H
#define GAME_PROGRAM_DATA_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ---- what the C reads ---- */

/* A word in a list of bytes: its high byte is the first */
static inline uint16_t data_word(const uint8_t *bytes)
{
	return (uint16_t)(bytes[0] << 8 | bytes[1]);
}

/* What two bytes of a list lead to, as bytes; NULL: they are two bytes like any other */
const uint8_t *data_link(const uint8_t *bytes);

/* For what compares the state with the original's (projection.h): gives the number of a pointer to the data, the 16 bits the
   original has there. NULL, as the game has it: a link to the data has none */
extern uint16_t (*game_data_number)(const void *data);

/* ---- the kinds of record and the tables (src/table.c) ---- */

/* A part of a record: where it is in the C's and in the assets', and its bytes there, which the C has in the computer's order;
   0: a pointer to what is of another kind, 'past' bytes on from what those two lead to (DATA_LINK), or from the record's own
   start (DATA_BESIDE_IT). A record whose first byte says what a link is of has a part for each: 'mask' and what the byte must
   be with it */
#define DATA_LINK      0u
#define DATA_BESIDE_IT 0xFFu

typedef struct
{
	uint16_t in_c;
	uint8_t at, bytes;
	uint16_t leads_to;
	int8_t past;
	uint8_t mask, value;
} game_record_part;

/* A kind of record: its bytes in the assets and in the C, and its parts. With no parts it is the same bytes in the
   computer's order: a little-endian one has them from the last, as ram.h declares it */
typedef struct
{
	const char *name;
	uint16_t bytes, size;
	const game_record_part *parts;
	uint16_t part_count;
} game_record;

extern const game_record game_records[];
extern const size_t game_record_count;

/* A table the C reads by name: the piece of the assets of that name, as records of a kind */
typedef struct
{
	const char *name;
	const void **data;
	uint16_t kind;
} game_table;

extern const game_table game_tables[];
extern const size_t game_table_count;

/* ---- the loader ---- */

/* Every table, from the assets loaded last (game/assets.h). NULL, or what failed */
const char *game_data_load(void);

/* For the tools: the stretch of the assets a pointer the C has is in, and how far from its start; false: it is no data */
bool game_data_find(const void *data, uint32_t *stretch, uint32_t *at);
/* Whether a table has that many records more from one of them on, or before it (a negative number): what is kept of it ends there */
bool game_data_goes_on(const void *data, int32_t records);

#ifdef __cplusplus
}
#endif

#endif
