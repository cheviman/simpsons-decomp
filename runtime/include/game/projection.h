/**
 *    Name:        projection.h
 *    Description: the game's state turned back into the original's bytes at the original's places, to compare the two
 *    Version:     0.1.0
 *    Created:     30-12-2026
 *    Modified:    31-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The game has its state as C does (the generated ram.h: struct game), its links pointers. Only what compares a frame
 *    with the original's needs it as the original's 16-bit places and bytes: the state's hash, a dump, the plays' checks.
 *    The generated state_places.c says where the original has each thing, and this puts it there; the game reads none of it.
 *
 *    Several kinds of a record have the same bytes for things of their own, of one width or another, and the game has them
 *    apart. Each puts its bytes if they are not 0, a word over the bytes and a link over the words: a record is cleared
 *    when it becomes another kind, so what is not 0 is what its kind has there.
 */
#ifndef GAME_PROJECTION_H
#define GAME_PROJECTION_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* What a thing of the state is in the original. A link is to another thing of the state, or to the program's data. Of a cell the state has the column and the row, a byte each, and the original its
   number: a cell of the text layer's (screen.h: cell_number) or of the floor's map (by the place of the map, 4000), the first cell of
   its row, or the low byte of the number. A cell that is the first of all is none, but for a row that has beside it whether there is one */
enum state_kind
{
	STATE_BYTE,
	STATE_WORD,
	STATE_LINK,
	STATE_DATA_LINK,
	STATE_TEXT_CELL,
	STATE_FLOOR_CELL,
	STATE_FLOOR_ROW,
	STATE_FLOOR_BYTE,
	STATE_DATA_LINK_LOW,        /* what is left of a link to the data: the low byte of its number */
	STATE_DIGITS,               /* a number up to 99, that the original keeps in two decimal digits */
	STATE_DIGITS_WORD           /* ... and one up to 9999, in four */
};

/* One thing of a record: where the record has it and where the original's does, what it is, and how many there are one after
   another; of a cell, where its column is, and where its row is; of a row, where it is, and where the record says whether it has one,
   or 0 if it does not say it */
struct state_place
{
	uint32_t offset;
	uint16_t place;
	uint8_t kind;
	uint16_t count;
	uint32_t row;
};

/* The records of one kind: where the state has them, their bytes, how many they are, and in the original the place of the
   first and the bytes of each. The first of them all is the state itself, with the variables that are of no record. One whose first
   is at place 0 is what the original finds where a link leads to no record: the colours of the text layer's first cells, out of the
   screen. What it has is all there is of those bytes, whatever the layer has for them */
struct state_records
{
	uint32_t offset, size;
	uint16_t count, first, bytes;
	const struct state_place *places;
	uint32_t place_count;
};

extern const struct state_records state_records[];
extern const size_t state_records_count;
/* The state (struct game), in bytes */
extern void *const state_game;
extern const size_t state_game_size;

/* The game's state to 0 */
void state_clear(void);

/* What of the original's memory (its first 'size' places, in order) the state has as its own. A link to the program's data is the
   number game_data_number gives (program_data.h), and 0 where nobody has told the original's */
void state_project(uint8_t *memory, size_t size);

/* The other way, for a check that starts from a state of the original's: the state as its bytes in 'memory' say. Where two things
   are over the same bytes both take them. A link to the program's data stays as it is if they are its number, and is NULL if not:
   from a number alone nothing says what data it is */
void state_take(const uint8_t *memory, size_t size);

/* One byte of the original's put in the state, as a controls' script asks (game_poke); 'memory' is for it to work in, of 'size'
   places. False if the state has nothing at that place */
bool state_poke(uint8_t *memory, size_t size, uint16_t place, uint8_t value);

/* The byte the original has at one of its first places, where it finds the object that is none ('value'); false if that object has nothing
   there. A map's strip past its end is of those places (game/memory.h: text_cell_colours) */
bool state_nobodys_byte(uint16_t place, uint8_t *value);

/* The place the original has of what 'pointer' leads to, one of the state's records or bytes; 0 for NULL */
uint16_t state_place_of(const void *pointer);

#ifdef __cplusplus
}
#endif

#endif
