/**
 *    Name:        data_places.h
 *    Description: the program's data at the places the original has them, for the tools that run the original's own code
 *    Version:     0.1.0
 *    Created:     31-12-2026
 *    Modified:    31-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The game reads its data by name (game/program_data.h) and its assets do not say where they were. The translation
 *    scaffold and kref run the original's program, which knows them by their places: tools/extract_assets.py leaves them so in
 *    a file of its own (DATA_PLACES_FILE, in build/ and never in the repository), made of the assets it has just written.
 */
#ifndef SIMPSONS_DATA_PLACES_H
#define SIMPSONS_DATA_PLACES_H

#include "game/data.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* GAME_PROGRAM_SIZE bytes, and as many that are 1 where the assets give the byte */
#define DATA_PLACES_FILE "build/program_data.bin"

/* false: the file is not there, or not whole */
bool data_places_load(const char *path);

/* The program's byte at a place, its region's offset; NULL where the assets give none (the program's code) */
const uint8_t *data_places_at(uint32_t place);

#ifdef __cplusplus
}
#endif

#endif
