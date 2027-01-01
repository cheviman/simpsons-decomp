/**
 *    Name:        assets.h
 *    Description: the game's assets, which the game reads as it starts (tools/extract_assets.py makes them once from the player's ROM set)
 *    Version:     0.3.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The pictures (PNG sheets) go to game/pictures.h; the samples (WAV) and the factory's settings are here; the version of the game they
 *    are of says which rules it can be played by (game/rules.h). The game's data are game/program_data.h's, and the sound's
 *    game/native_sound.h's. The files are at the top of runtime/src/assets.c.
 */
#ifndef GAME_ASSETS_H
#define GAME_ASSETS_H

#include "game/settings.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The assets of a folder (assets/): NULL, or what is wrong */
const char *game_assets_load(const char *folder);

/* The samples, by the numbers the instruments have for them: the pitch each starts at, and its levels and how many; none (NULL) where
   there is no sample of that number. 'owned' is the loader's */
typedef struct
{
	uint16_t pitch;
	const int8_t *levels;
	uint32_t count;
	int8_t *owned;
} game_sample;

const game_sample *game_assets_samples(uint32_t *count);

/* The settings as the game leaves the factory (settings.txt) */
const struct settings *game_assets_factory_settings(void);

/* Which version the last load's assets are of (set.txt): 0 simpsons, 1 simpsons2p, 2 simpsons2pj; and its name */
int game_assets_set(void);
const char *game_assets_set_name(int set);

/* Where a version's own assets are, by the folder of those that were loaded: that one, or the version's beside its own */
void game_assets_version_folder(char *own, size_t size, const char *folder, int set);

/* The factory's settings of a version, in the place of the ones loaded. NULL, or what failed */
const char *game_assets_load_settings_of(const char *folder, int set);

#ifdef __cplusplus
}
#endif

#endif
