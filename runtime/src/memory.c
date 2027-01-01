/**
 *    Name:        memory.c
 *    Description: the colours of the tiles, by the places the original has them at (game/memory.h)
 *    Version:     0.2.0
 *    Created:     30-12-2026
 *    Modified:    31-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 */
#include "game/memory.h"

#include "game/projection.h"
#include "game/screen.h"

#define WORDS 64u

uint8_t game_memory[MEMORY_SIZE];

static uint16_t g_words[3][WORDS];

uint8_t text_cell_colours(uint32_t cell)
{
	uint8_t value;

	if (cell >= LAYER_TILES)
		return 0u;
	return state_nobodys_byte((uint16_t)cell, &value) ? value : cell_colours(LAYER_TEXT, cell % LAYER_COLUMNS, cell / LAYER_COLUMNS);
}

const uint16_t *text_colour_words(uint32_t cell, uint32_t turn)
{
	for (uint32_t word = 0; word < WORDS; word++)
		g_words[turn][word] = (uint16_t)(text_cell_colours(cell + 2u * word) << 8 | text_cell_colours(cell + 2u * word + 1u));
	return g_words[turn];
}
