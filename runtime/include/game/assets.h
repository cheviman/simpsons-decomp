/**
 *    Name:        assets.h
 *    Description: the game's assets (tools/extract_assets.py writes them from the player's ROM set) loaded back
 *                 into the board's memories
 *    Version:     0.2.0
 *    Created:     06-11-2026
 *    Modified:    31-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    What the game reads at start instead of the ROM set (runtime/src/assets.c): the tiles and the sprites (PNG
 *    sheets) into the video chips' memories, as the chips read them; the samples (WAV), kept as they are for the
 *    game and into the K053260's memory for the tools; and
 *    the game's data (text pieces by name, with the name of what each address of the original leads to), kept as
 *    stretches of pieces that follow one another; the sound program's (its music from the songs' MIDI files), kept
 *    as its pieces by the places that program knows them by; and the factory EEPROM (eeprom.txt). The programs'
 *    code is not in the assets (it is C), but the little of it the original's map engines read as tiles, which the
 *    data gives too.
 *    The data's 'record' lines are by the structures data/structures.txt gives (their values' types): the
 *    assets read back on their own.
 */
#ifndef GAME_ASSETS_H
#define GAME_ASSETS_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The board's memories the assets fill (game/data.h's regions). The 053248 program's data is not one: the assets do not say
   where it was (runtime/src/data_places.c does, for the tools) */
typedef enum
{
	GAME_ASSETS_SOUND,          /* game_sound: the Z80 program's data and music */
	GAME_ASSETS_TILES,          /* game_tiles: the K052109's tiles */
	GAME_ASSETS_SPRITES,        /* game_sprites: the K053246's sprite cells */
	GAME_ASSETS_SAMPLES,        /* game_samples: the K053260's samples */
	GAME_ASSETS_EEPROM,         /* game_eeprom: the ER5911's contents as the board leaves the factory */
	GAME_ASSETS_REGIONS
} game_assets_region;

/* Where a region's bytes go, for the tools that check the assets against the ROM set: 'memory', the region's size
   (game_assets_size), and 'given', the same size: a 1 at every byte an asset gives. Either may be NULL. The game asks for
   no region */
typedef struct
{
	uint8_t *memory;
	uint8_t *given;
} game_assets_memory;

/* A region's size (GAME_*_SIZE) and its name */
size_t game_assets_size(game_assets_region region);
const char *game_assets_name(game_assets_region region);

/* The assets under 'folder' (assets/), each file kept as it is: the sheets (game/pictures.h), the programs' data, the
   samples and the factory settings (below). With 'into', not NULL, also as the board's memories (each region cleared
   first): NULL, or what is wrong */
const char *game_assets_load_into(const char *folder, const game_assets_memory into[GAME_ASSETS_REGIONS]);

/* The same with no region: what the game does */
const char *game_assets_load(const char *folder);

/* The game's data the last load gave (runtime/src/program_data.c makes the game's tables of it). A stretch: the bytes of
   pieces that follow one another, in the original's order (a word's high byte first), the links in them, in their
   order: where each is, two bytes, and the stretch and the byte it leads to; and where each piece ends. A link that is past the
   ends of its list (a "past" line's) is where the list would have it, and at a stretch's start before its first byte; and one of
   those may lead to no stretch but be a number (GAME_DATA_NUMBER). Before a
   stretch and after it there are GAME_DATA_SLACK bytes more. A map's column goes on past the end of the map, and of its set of
   data, and the original draws what it finds there. So after a whole set of data (GAME_DATA_SET bytes) comes the last set, and then
   0 as far as the 16 bits of a map's cell can name a block (GAME_DATA_AFTER_SET): in the original that is its memory. And
   a link's two bytes in one of them, or in the last, are its place as the original sees it: each set starts at the same one, and
   the last at another. Everywhere else both are 0: nothing follows a link by them */
#define GAME_DATA_SLACK 256u
#define GAME_DATA_SET   0x2000u
#define GAME_DATA_AFTER_SET     0x10000u
#define GAME_DATA_SET_SEEN      0x6000u
#define GAME_DATA_LAST_SET_SEEN 0x8000u
#define GAME_DATA_LAST_SET "fixed_program_start"     /* the piece the last set starts with */

#define GAME_DATA_NUMBER 0xFFFFFFFFu     /* a link's stretch when it leads to none: 'to' is a number */

typedef struct
{
	int32_t at;
	uint32_t stretch, to;
} game_data_link;

typedef struct
{
	const uint8_t *bytes;
	uint32_t size;
	const game_data_link *links;
	uint32_t link_count;
	const uint32_t *ends;
	uint32_t piece_count;
} game_data_stretch;

const game_data_stretch *game_assets_data(size_t *count);

/* Where the piece of a name is: false, there is none */
bool game_assets_piece(const char *name, uint32_t *stretch, uint32_t *at);

/* The sound program's data the last load gave, by its name in sound_data/layout.txt: its bytes and how many, or NULL */
const uint8_t *game_assets_sound_piece(const char *name, uint32_t *size);

/* A song by its number, 0 the first: its data, and where in it each of its channels' tracks starts (what a track has of its
   own places, a jump's, is a position in that data too); NULL: the assets have none by that number */
typedef struct
{
	const uint8_t *data;
	uint32_t size;
	uint16_t tracks[12];
} game_song;

const game_song *game_assets_song(uint32_t number);

/* The samples, in the order the sound program numbers them: the sampler's pitch of each, whether the original had it packed,
   and its levels, signed, and how many */
typedef struct
{
	uint16_t pitch;
	bool packed;
	const int8_t *levels;
	uint32_t count;
} game_sample;

const game_sample *game_assets_samples(uint32_t *count);

/* The settings as the game leaves the factory (eeprom.txt), 80 bytes */
const uint8_t *game_assets_factory_settings(void);

#ifdef __cplusplus
}
#endif

#endif
