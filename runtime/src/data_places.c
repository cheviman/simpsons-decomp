/**
 *    Name:        data_places.c
 *    Description: the program's data at the places the original has them, for the tools that run the original's own code
 *    Version:     0.1.0
 *    Created:     31-12-2026
 *    Modified:    31-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 */
#include "simpsons/data_places.h"

#include <stdio.h>

static uint8_t g_bytes[GAME_PROGRAM_SIZE], g_given[GAME_PROGRAM_SIZE];

bool data_places_load(const char *path)
{
	FILE *file = fopen(path, "rb");
	const bool whole = file && fread(g_bytes, 1, sizeof(g_bytes), file) == sizeof(g_bytes)
		&& fread(g_given, 1, sizeof(g_given), file) == sizeof(g_given);

	if (file)
		fclose(file);
	return whole;
}

const uint8_t *data_places_at(uint32_t place)
{
	return place < GAME_PROGRAM_SIZE && g_given[place] ? &g_bytes[place] : NULL;
}
