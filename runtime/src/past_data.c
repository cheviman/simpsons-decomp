/**
 *    Name:        past_data.c
 *    Description: what the game reads past the end of a map, as the original does
 *    Version:     0.1.0
 *    Created:     31-12-2026
 *    Modified:    31-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 */
#include "game/past_data.h"

#include "game/assets.h"
#include "game/game_stop.h"
#include "game/program_data.h"
#include "game/support.h"

#define COPIES        4u
#define COPY_MAX      32u
/* The cells of a strip that can be asked for: 16 rows of 8, and 8 rows more down from any of them */
#define STRIP_CELLS   192u
/* From the last set's end to the start of the others the original has its memory: the tiles' colours first, and further on the
   tiles; and with that it has been all round */
#define MEMORY_BYTES  0x6000u
#define ALL_ROUND     0x10000u

typedef struct
{
	const game_data_stretch *set, *last;
	uint32_t at;                    /* from the set's start */
} data_place;

static void find_place(const void *data, data_place *found)
{
	size_t count;
	const game_data_stretch *all = game_assets_data(&count);
	uint32_t stretch, at, last, start;

	if (!game_data_find(data, &stretch, &at) || !game_assets_piece(GAME_DATA_LAST_SET, &last, &start))
		game_stop("the game reads past what is none of its data", 0u);
	found->set = &all[stretch];
	found->last = &all[last];
	found->at = at;
}

/* The byte so many after the start of a place's set */
static uint8_t byte_there(const data_place *place, uint32_t at)
{
	at %= ALL_ROUND;
	if (at < place->set->size)
		return place->set->bytes[at];
	at -= place->set->size;
	if (place->set != place->last)
	{
		if (at < place->last->size)
			return place->last->bytes[at];
		at -= place->last->size;
	}
	if (at < (uint32_t)LAYERS * LAYER_TILES)
		return (uint8_t)tile_colour_at(TILE_PLACES + at);
	return at >= TILE_PLACES && at < TILE_PLACES + (uint32_t)LAYERS * LAYER_TILES ? (uint8_t)tile_at(at) : 0u;
}

const uint8_t *data_past(const uint8_t *data, uint16_t bytes, uint32_t count)
{
	static uint8_t copies[COPIES][COPY_MAX];
	static uint32_t next;
	data_place place;
	uint8_t *copy = copies[next++ % COPIES];

	find_place(data, &place);
	if (place.at + bytes + count <= place.set->size)
		return data + bytes;
	for (uint32_t index = 0; index < count && index < COPY_MAX; index++)
		copy[index] = byte_there(&place, place.at + bytes + index);
	return copy;
}

/* A strip that is none of the map's */
static const uint16_t *strip_there(const data_place *place, uint32_t at)
{
	static uint16_t strips[COPIES][STRIP_CELLS];
	static uint32_t next;
	uint16_t *cells = strips[next++ % COPIES];

	for (uint32_t cell = 0; cell < STRIP_CELLS; cell++)
		cells[cell] = (uint16_t)(byte_there(place, at + 2u * cell) << 8 | byte_there(place, at + 2u * cell + 1u));
	return cells;
}

/* Where the two bytes the list has for a strip say it is, when it is none of the map's: from the set's start */
static uint32_t number_there(const data_place *list, int8_t number)
{
	const uint32_t entry = list->at + 2u * (uint32_t)(int32_t)number;

	return ALL_ROUND - MEMORY_BYTES + (uint32_t)(byte_there(list, entry) << 8 | byte_there(list, entry + 1u));
}

/* A strip of a map's, or NULL for a number its list does not have */
static const uint16_t *strip_of(const uint16_t **map_strips, int8_t number)
{
	return game_data_goes_on(map_strips, number) ? map_strips[number] : NULL;
}

const uint16_t *map_strip(const uint16_t **map_strips, int8_t number)
{
	const uint16_t *own = strip_of(map_strips, number);
	data_place list;

	if (own != NULL)
		return own;
	find_place(map_strips, &list);
	return strip_there(&list, number_there(&list, number));
}

void find_map_row(const uint16_t **map_strips, int8_t number, struct map_row *row)
{
	const int8_t next = (int8_t)(number == 63 ? -64 : number + 1);
	const uint16_t **strips = row->cells, *own = strip_of(map_strips, number), *own_next = strip_of(map_strips, next);
	data_place list, strip;
	uint32_t first, second;

	strips[0] = map_strip(map_strips, number);
	strips[1] = map_strip(map_strips, next);
	if (own != NULL && own_next != NULL)
	{
		strips[2] = strips[1] + (strips[1] - strips[0]);
		return;
	}
	find_place(map_strips, &list);
	first = number_there(&list, number);
	second = number_there(&list, next);
	if (own != NULL)
	{
		find_place(strips[0], &strip);
		first = strip.at;
	}
	if (own_next != NULL)
	{
		find_place(strips[1], &strip);
		second = strip.at;
	}
	strips[2] = strip_there(&list, 2u * second + ALL_ROUND - first % ALL_ROUND);
}
