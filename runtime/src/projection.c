/**
 *    Name:        projection.c
 *    Description: the game's state turned back into the original's bytes, and those bytes into it (game/projection.h)
 *    Version:     0.1.0
 *    Created:     30-12-2026
 *    Modified:    31-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 */
#include "game/projection.h"
#include "game/program_data.h"
#include "game/screen.h"

#include <string.h>

/* The original's place of the floor's map, a byte for each cell of a layer's columns and rows */
#define FLOOR_MAP 0x4000u

/* The bytes of each kind here (of a cell, its column's), and in the original */
static const uint8_t k_sizes[] = { 1, sizeof(uint16_t), sizeof(void *), sizeof(void *), 1, 1, 1, 1, sizeof(void *), 1, sizeof(uint16_t) };
static const uint8_t k_widths[] = { 1, 2, 2, 2, 2, 2, 2, 1, 1, 1, 2 };

/* The order they are put in: what is not 0 goes over what was put before. They are taken the other way round, a cell's row first */
static const enum state_kind k_order[] = { STATE_DATA_LINK_LOW, STATE_DIGITS, STATE_DIGITS_WORD, STATE_BYTE, STATE_FLOOR_BYTE, STATE_WORD, STATE_TEXT_CELL, STATE_FLOOR_CELL,
	                                       STATE_FLOOR_ROW, STATE_DATA_LINK, STATE_LINK };
#define KINDS (sizeof(k_order) / sizeof(k_order[0]))

void state_clear(void)
{
	memset(state_game, 0, state_game_size);
}

uint16_t state_place_of(const void *pointer)
{
	const uintptr_t at = (uintptr_t)pointer - (uintptr_t)state_game;

	if (pointer == NULL)
		return 0;
	for (size_t index = 1; index < state_records_count; index++)
	{
		const struct state_records *records = &state_records[index];

		if (at >= records->offset && at < records->offset + (uintptr_t)records->size * records->count)
			return (uint16_t)(records->first + (at - records->offset) / records->size * records->bytes);
	}
	for (uint32_t index = 0; index < state_records[0].place_count; index++)
	{
		const struct state_place *place = &state_records[0].places[index];

		if (place->kind == STATE_BYTE && at >= place->offset && at < (uintptr_t)place->offset + place->count)
			return (uint16_t)(place->place + (at - place->offset));
	}
	return 0;
}

/* The other way: the record or the byte of the state the original has at a place; NULL if there is none that starts there */
static void *state_pointer_to(uint16_t at)
{
	uint8_t *state = state_game;

	if (at == 0)
		return NULL;
	for (size_t index = 1; index < state_records_count; index++)
	{
		const struct state_records *records = &state_records[index];
		const uint32_t from = (uint32_t)at - records->first;

		if (at >= records->first && from < (uint32_t)records->bytes * records->count)
			return from % records->bytes == 0 ? state + records->offset + from / records->bytes * records->size : NULL;
	}
	for (uint32_t index = 0; index < state_records[0].place_count; index++)
	{
		const struct state_place *place = &state_records[0].places[index];

		if (place->kind == STATE_BYTE && at >= place->place && at < (uint32_t)place->place + place->count)
			return state + place->offset + (at - place->place);
	}
	return NULL;
}

/* The number the original has for a cell, its column and its row */
static uint16_t cell_value(enum state_kind kind, unsigned column, unsigned row)
{
	const unsigned cell = row * LAYER_COLUMNS + column;

	if (column == 0 && row == 0)
		return 0;
	switch (kind)
	{
	case STATE_TEXT_CELL:
		return cell_number(LAYER_TEXT, column, row);
	case STATE_FLOOR_CELL:
		return (uint16_t)(FLOOR_MAP + cell % LAYER_TILES);
	default:
		return (uint8_t)cell;
	}
}

/* A number of up to four digits as the original keeps it, a digit in each four bits, and back */
static uint16_t in_digits(unsigned number)
{
	return (uint16_t)(number / 1000u % 10u << 12 | number / 100u % 10u << 8 | number / 10u % 10u << 4 | number % 10u);
}

static uint16_t from_digits(unsigned digits)
{
	return (uint16_t)((digits >> 12) * 1000u + (digits >> 8 & 15u) * 100u + (digits >> 4 & 15u) * 10u + (digits & 15u));
}

/* The number the original has for a link to the program's data */
static uint16_t data_number(const void *link)
{
	return link && game_data_number ? game_data_number(link) : 0;
}

static uint16_t value_of(const uint8_t *record, unsigned element, const struct state_place *place)
{
	const uint8_t *from = record + place->offset + element * k_sizes[place->kind];
	uint16_t word;
	const void *link;

	switch (place->kind)
	{
	case STATE_BYTE:
		return *from;
	case STATE_DIGITS:
		return in_digits(*from);
	case STATE_WORD:
	case STATE_DIGITS_WORD:
		memcpy(&word, from, sizeof(word));
		return place->kind == STATE_WORD ? word : in_digits(word);
	case STATE_FLOOR_ROW:
		return (place->row ? record[place->row] : *from) ? (uint16_t)(FLOOR_MAP + *from % LAYER_ROWS * LAYER_COLUMNS) : 0;
	case STATE_TEXT_CELL:
	case STATE_FLOOR_CELL:
	case STATE_FLOOR_BYTE:
		return cell_value(place->kind, *from, record[place->row]);
	default:
		memcpy(&link, from, sizeof(link));
		return place->kind == STATE_LINK ? state_place_of(link) : data_number(link);
	}
}

static void project_record(uint8_t *memory, const uint8_t *record, const struct state_records *records, enum state_kind kind)
{
	const bool nobody = records->first == 0 && records->bytes != 0;

	for (uint32_t index = 0; index < records->place_count; index++)
	{
		const struct state_place *place = &records->places[index];

		if (place->kind != kind)
			continue;
		for (unsigned element = 0; element < place->count; element++)
		{
			const uint16_t value = value_of(record, element, place);
			uint8_t *to = memory + place->place + element * k_widths[kind];

			if (value == 0 && !nobody)
				continue;
			if (k_widths[kind] == 2)
				*to++ = (uint8_t)(value >> 8);
			*to = (uint8_t)value;
		}
	}
}

void state_project(uint8_t *memory, size_t size)
{
	for (size_t index = 0; index < state_records_count; index++)
	{
		const struct state_records *records = &state_records[index];

		if ((size_t)records->first + (size_t)records->bytes * records->count > size)
			continue;
		for (unsigned record = 0; record < records->count; record++)
		{
			uint8_t *to = memory + records->first + record * records->bytes;
			const uint8_t *from = (const uint8_t *)state_game + records->offset + record * records->size;

			if (records->first != 0)
				memset(to, 0, records->bytes);
			for (size_t kind = 0; kind < KINDS; kind++)
				project_record(to, from, records, k_order[kind]);
		}
	}
}

/* Gives a cell the column and the row the original's number says; none, if it is no number of a cell of its kind (and then the row
   that the original has apart, taken before, is another kind's: 'there' is whether it has one) */
static void take_cell(uint8_t *column, uint8_t *row, bool there, unsigned value, enum state_kind kind)
{
	const unsigned cell = value - (kind == STATE_TEXT_CELL ? cell_number(LAYER_TEXT, 0, 0) : FLOOR_MAP);
	const bool none = kind != STATE_FLOOR_BYTE && cell >= LAYER_TILES;

	if (kind == STATE_FLOOR_BYTE)
		*column = there ? (uint8_t)(value - *row * LAYER_COLUMNS) : 0;
	else if (kind == STATE_FLOOR_ROW)
		*column = none || cell % LAYER_COLUMNS != 0 ? 0 : (uint8_t)(cell / LAYER_COLUMNS);
	else
		*column = none ? 0 : (uint8_t)(cell % LAYER_COLUMNS);
	if (kind == STATE_TEXT_CELL)
		*row = none ? 0 : (uint8_t)(cell / LAYER_COLUMNS);
	if (kind == STATE_FLOOR_CELL && none)
		*row = 0;
}

/* Whether a record has a row of the floor's map: by what it says of it, or by the row, if it says nothing */
static bool has_row(const struct state_records *records, const uint8_t *record, uint32_t row)
{
	for (uint32_t index = 0; index < records->place_count; index++)
		if (records->places[index].kind == STATE_FLOOR_ROW && records->places[index].offset == row && records->places[index].row)
			return record[records->places[index].row] != 0;
	return record[row] != 0;
}

/* Gives one thing of a record what the original's bytes have for it */
static void take_value(const struct state_records *records, uint8_t *record, unsigned element, const struct state_place *place,
	const uint8_t *from)
{
	uint8_t *to = record + place->offset + element * k_sizes[place->kind];
	uint16_t word = k_widths[place->kind] == 1 ? *from : (uint16_t)(from[0] << 8 | from[1]);
	const void *link;

	switch (place->kind)
	{
	case STATE_BYTE:
		*to = *from;
		break;
	case STATE_DIGITS:
		*to = (uint8_t)from_digits(*from);
		break;
	case STATE_DIGITS_WORD:
		word = from_digits(word);
		memcpy(to, &word, sizeof(word));
		break;
	case STATE_WORD:
		memcpy(to, &word, sizeof(word));
		break;
	case STATE_LINK:
		link = state_pointer_to(word);
		memcpy(to, &link, sizeof(link));
		break;
	case STATE_DATA_LINK:
		memcpy(&link, to, sizeof(link));
		if (data_number(link) != word)
			memset(to, 0, sizeof(link));
		break;
	case STATE_DATA_LINK_LOW:               /* (the byte is the field's that has it as one) */
		memset(to, 0, sizeof(link));
		break;
	case STATE_FLOOR_ROW:
		take_cell(to, NULL, true, word, STATE_FLOOR_ROW);
		if (place->row)
			record[place->row] = word >= FLOOR_MAP && word < FLOOR_MAP + LAYER_TILES && word % LAYER_COLUMNS == 0;
		break;
	default:
		take_cell(to, record + place->row, place->kind == STATE_FLOOR_BYTE && has_row(records, record, place->row), word, place->kind);
		break;
	}
}

/* Everything of the state of a kind that has one of the places from 'first' to before 'last' */
static bool take_kind(const uint8_t *memory, uint32_t first, uint32_t last, enum state_kind kind)
{
	bool taken = false;

	for (size_t index = 0; index < state_records_count; index++)
	{
		const struct state_records *records = &state_records[index];

		for (uint32_t number = 0; number < (uint32_t)records->count * records->place_count; number++)
		{
			const uint32_t record = number / records->place_count;
			const struct state_place *place = &records->places[number % records->place_count];

			for (uint32_t element = 0; element < place->count && place->kind == kind; element++)
			{
				const uint32_t at = records->first + record * records->bytes + place->place + element * k_widths[kind];

				if (at >= last || at + k_widths[kind] <= first)
					continue;
				take_value(records, (uint8_t *)state_game + records->offset + record * records->size, element, place, memory + at);
				taken = true;
			}
		}
	}
	return taken;
}

static bool take(const uint8_t *memory, uint32_t first, uint32_t last)
{
	bool taken = false;

	for (size_t kind = KINDS; kind-- > 0;)
		taken = take_kind(memory, first, last, k_order[kind]) || taken;
	return taken;
}

void state_take(const uint8_t *memory, size_t size)
{
	take(memory, 0, (uint32_t)size);
}

bool state_poke(uint8_t *memory, size_t size, uint16_t place, uint8_t value)
{
	memset(memory, 0, size);
	state_project(memory, size);
	memory[place] = value;
	return take(memory, place, place + 1u);
}

bool state_nobodys_byte(uint16_t place, uint8_t *value)
{
	bool there = false;

	for (size_t index = 1; index < state_records_count; index++)
	{
		const struct state_records *records = &state_records[index];

		if (records->first != 0 || place >= records->bytes)
			continue;
		for (uint32_t which = 0; which < records->place_count; which++)
		{
			const struct state_place *part = &records->places[which];
			const uint32_t width = k_widths[part->kind];

			if (place < part->place || place >= part->place + width)
				continue;
			const uint16_t whole = value_of((const uint8_t *)state_game + records->offset, 0, part);

			*value = (uint8_t)(width == 2 && place == part->place ? whole >> 8 : whole);    /* (the last one has it: as it is projected) */
			there = true;
		}
	}
	return there;
}
