/**
 *    Name:        memory.c
 *    Description: the game's memory (game/memory.h), and the copies of the program's data a record's pointer is to
 *    Version:     0.1.0
 *    Created:     30-12-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 */
#include "game/memory.h"

#include "game/support.h"

#include <stdio.h>
#include <stdlib.h>

GAME_ALIGN4 uint8_t game_memory[MEMORY_SIZE];

/* What the assets do not give (the program's code) is 0, and so is what 6000-7FFF has, which is of many data and the place
   does not say whose (support.h: DATA_OF): a pointer may be made to it, and only handed on. After the
   last place comes the first one again, whose bytes a record that goes on there finds */
void memory_take_data(uint32_t place, uint32_t size)
{
	const uint32_t end = place + size;

	if (end > MEMORY_SIZE)
	{
		fprintf(stderr, "The game reached a record of %u bytes at %04X, past its memory\n", (unsigned)size,
			(unsigned)place);
		exit(3);
	}
	for (uint32_t at = place < MEMORY_DATA ? MEMORY_DATA : place; at < end; at++)
	{
		const uint8_t *byte = at < MEMORY_PLACES ? program_data(at) : memory_byte(at);

		game_memory[memory_index(at, 1u)] = byte ? *byte : 0u;
	}
}
