/**
 *    Name:        data_numbers.c
 *    Description: the original's 16 bits of a pointer to the game's data, for the comparisons with the original
 *    Version:     0.1.0
 *    Created:     31-12-2026
 *    Modified:    31-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    A line of the file is a piece's name and its place in the original's program (6 hexadecimal digits): with one of each
 *    stretch of the assets, every byte of it has its own.
 */
#include "game/data_numbers.h"

#include "game/assets.h"
#include "game/game_stop.h"
#include "game/program_data.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* What the original's CPU sees: its last four banks always at 8000-FFFF, and the one it has chosen at 6000-7FFF */
#define ALWAYS_THERE 0x78000u
#define BANK_SIZE    0x2000u

static uint32_t *g_first;       /* the original's place of each stretch's first byte */

static uint16_t original_number(const void *data)
{
	uint32_t stretch, at, place;

	if (!game_data_find(data, &stretch, &at))
		game_stop("a pointer to the game's data leads to none, its low bits:", (uint32_t)(uintptr_t)data);
	place = g_first[stretch] + at;
	return (uint16_t)(place >= ALWAYS_THERE ? place : 0x6000u + place % BANK_SIZE);
}

const char *data_numbers_load(const char *path)
{
	char line[160];
	size_t stretches, known = 0;
	FILE *file = fopen(path, "rb");

	(void)game_assets_data(&stretches);
	free(g_first);
	g_first = malloc((stretches + 1u) * sizeof(*g_first));
	if (!file || !g_first)
	{
		if (file)
			fclose(file);
		return "the places of the game's data in the original cannot be read (tools/extract_assets.py writes them)";
	}
	for (size_t index = 0; index < stretches; index++)
		g_first[index] = UINT32_MAX;
	while (fgets(line, sizeof(line), file))
	{
		char *space = strchr(line, ' ');
		uint32_t stretch, at;

		if (!space)
			continue;
		*space = '\0';
		if (!game_assets_piece(line, &stretch, &at))
			continue;
		known += g_first[stretch] == UINT32_MAX;
		g_first[stretch] = (uint32_t)strtoul(space + 1, NULL, 16) - at;
	}
	fclose(file);
	if (known != stretches)
		return "the places of the game's data in the original are not of these assets";
	game_data_number = original_number;
	return NULL;
}
