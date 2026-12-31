/**
 *    Name:        past_data.h
 *    Description: what the game reads past the end of a map, as the original does
 *    Version:     0.1.0
 *    Created:     31-12-2026
 *    Modified:    31-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    Where the camera comes to the end of a map, the cells at the right edge of the screen are past its last strip. The
 *    original has no strip there and takes one from the start of its memory, the text's tile colours, whatever they are at
 *    that moment; and a colour taken for the number of a block can be any number, far past the scene's blocks. What it finds
 *    decides the floor there, so the game finds the same (stage 6, from frame 15,441 of its play on).
 */
#ifndef GAME_PAST_DATA_H
#define GAME_PAST_DATA_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* 'count' bytes, 32 at the most, from so many after a place of the data. Past the end of its set (layout.txt) come, as in the
   original, the set that is after each of the others, the tiles' colours, and the set again from its start; what is there and
   the game does not have, the original's code and its variables, is 0. The pointer lasts for a few calls */
const uint8_t *data_past(const uint8_t *data, uint16_t bytes, uint32_t count);

/* A map's strip by its number. Where the list has none, past the last one or before the first, the two bytes there are a number
   like any other, and the original takes the strip from that far in its memory: the tiles' colours, for a small one. Such a
   strip lasts for a few calls */
const uint16_t *map_strip(const uint16_t **map_strips, int8_t number);

/* The cells of a row of a map, in each of the strips it goes over from the screen's left edge on: the two of the list, and as
   the original has it one as far from the second as that one is from the first */
struct map_row
{
	const uint16_t *cells[3];
};

/* Those of the top of the strips, from a strip by its number on */
void find_map_row(const uint16_t **map_strips, int8_t number, struct map_row *row);

#ifdef __cplusplus
}
#endif

#endif
