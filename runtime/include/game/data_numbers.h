/**
 *    Name:        data_numbers.h
 *    Description: the original's 16 bits of a pointer to the game's data, for the comparisons with the original
 *    Version:     0.1.0
 *    Created:     31-12-2026
 *    Modified:    31-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The game's state has a pointer to its data where the original has the place of its ROM. A frame's state compares byte by
 *    byte with the original's (kref's hashes) only with the original's numbers (projection.h). What each piece's place was is in a file tools/extract_assets.py leaves for the tools, which is no asset:
 *    the game neither has it nor needs it.
 */
#ifndef GAME_DATA_NUMBERS_H
#define GAME_DATA_NUMBERS_H

#ifdef __cplusplus
extern "C" {
#endif

#define DATA_NUMBERS_FILE "build/data_places.txt"

/* From here on the state's links to the data have the original's numbers. After game_load, before game_reset. NULL, or
   what failed */
const char *data_numbers_load(const char *path);

#ifdef __cplusplus
}
#endif

#endif
