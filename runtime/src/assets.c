/**
 *    Name:        assets.c
 *    Description: the game's assets, each file loaded as it is, and for the tools as the board's memories (game/assets.h)
 *    Version:     0.2.0
 *    Created:     06-11-2026
 *    Modified:    31-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The formats are the extractor's (tools/extract_assets.py and the modules it names), read back as its --check
 *    reads them:
 *      tiles/tiles.txt, sprites/sprites.txt   each sheet's codes in its order, the sheet a 4-bit indexed PNG of
 *                                             the cells, 32 tiles or 16 sprite cells a row; a tile is 8 x 8 pens,
 *                                             a sprite cell 16 x 16 (tools/simpsons_graphics.py's tile_bytes and
 *                                             sprite_bytes give their bytes)
 *      sounds/samples.txt                     each WAV and where its bytes go: a sample's levels (KADPCM: the
 *                                             steps between them; PCM: its bytes with their sign bit flipped), the
 *                                             bytes no sample plays as they are, and 'bytes PLACE HEX' lines
 *                                             (tools/sound_assets.py)
 *      data/                                  the game's data: layout.txt (each piece's name, length and file, in
 *                                             their order, a line with nothing where one does not follow the one
 *                                             before it, "- LENGTH" where the original has so many bytes of its code
 *                                             between two: 0 here), the files' [NAME] sections of typed lines
 *                                             (tools/data_assets.py's parse_lines: u8, s8, s16, u16, object, name, unread, ref, set,
 *                                             sprite, frame, end, step, area, load, setup, picture, demo, loop,
 *                                             colours, text, record STRUCT, the last by structures.txt; and past NUMBER
 *                                             REF or past NUMBER text CELL, which give no byte: what a map has for
 *                                             a strip past its ends)
 *      sound_data/                            the Z80 program's data: layout.txt, the files' sections of u8 lines (and of
 *                                             "sample NAME PITCH" ones, the samples by their numbers: NAME is a WAV's),
 *                                             and the music (the songs' headers and tracks) from the songs' MIDI
 *                                             files in sound_data/music (tools/sound_data_assets.py,
 *                                             tools/sound_music.py; runtime/src/music.c reads them)
 *    A ref is a piece's name (+ a hex offset): what the original has the address of there. It is kept as a link
 *    (game_data_link); its two bytes are 0, but where a map's column can go past its end (put_link_number).
 *    An object of the game's is its number, and a variable the number that game/data_names.h has for its name.
 */
#include "game/assets.h"

#include "game/data.h"
#include "game/data_names.h"
#include "game/pictures.h"
#include "music.h"
#include "png.h"

#include <ctype.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PROBLEM_SIZE    512
#define TILE_COLUMNS    32
#define SPRITE_COLUMNS  16
#define TILE_BYTES      32
#define SPRITE_BYTES    128
#define MOST_FAMILIES   32          /* the files of a folder of data */
#define MUSIC_FAMILY    "music"     /* the sound pieces the MIDI files give */

static char g_problem[PROBLEM_SIZE];

static const struct
{
	const char *name;
	size_t size;
} REGIONS[GAME_ASSETS_REGIONS] = {
	{ "sound", GAME_SOUND_SIZE }, { "tiles", GAME_TILES_SIZE },
	{ "sprites", GAME_SPRITES_SIZE }, { "samples", GAME_SAMPLES_SIZE }, { "eeprom", GAME_EEPROM_SIZE } };

size_t game_assets_size(game_assets_region region)
{
	return region < GAME_ASSETS_REGIONS ? REGIONS[region].size : 0;
}

const char *game_assets_name(game_assets_region region)
{
	return region < GAME_ASSETS_REGIONS ? REGIONS[region].name : "";
}

static int fail(const char *format, ...)
{
	va_list arguments;

	va_start(arguments, format);
	vsnprintf(g_problem, sizeof(g_problem), format, arguments);
	va_end(arguments);
	return 0;
}

static void *grow(void *list, size_t *capacity, size_t needed, size_t unit)
{
	if (needed <= *capacity)
		return list;
	*capacity = needed * 2 + 16;
	return realloc(list, *capacity * unit);
}

static char *copy_text(const char *text, size_t length)
{
	char *copy = malloc(length + 1);

	if (copy)
	{
		memcpy(copy, text, length);
		copy[length] = 0;
	}
	return copy;
}

/* ---- the game's data: its pieces, by name, in stretches of those that follow one another ---- */

/* A name of layout.txt, and where its piece starts */
typedef struct
{
	char *name;
	uint32_t stretch, at;
} named_piece;

static game_data_stretch *g_data;
static size_t g_data_count, g_data_capacity;
static named_piece *g_names;                /* by name */
static size_t g_name_count;

static void forget_data(void)
{
	for (size_t index = 0; index < g_data_count; index++)
	{
		if (g_data[index].bytes)
			free((uint8_t *)g_data[index].bytes - GAME_DATA_SLACK);
		free((void *)g_data[index].links);
		free((void *)g_data[index].ends);
	}
	for (size_t index = 0; index < g_name_count; index++)
		free(g_names[index].name);
	free(g_names);
	g_names = NULL;
	g_name_count = g_data_count = 0;
}

const game_data_stretch *game_assets_data(size_t *count)
{
	*count = g_data_count;
	return g_data;
}

bool game_assets_piece(const char *name, uint32_t *stretch, uint32_t *at)
{
	size_t low = 0, high = g_name_count;

	while (low < high)
	{
		const size_t middle = (low + high) / 2;
		const int order = strcmp(name, g_names[middle].name);

		if (!order)
		{
			*stretch = g_names[middle].stretch;
			*at = g_names[middle].at;
			return true;
		}
		if (order < 0)
			high = middle;
		else
			low = middle + 1;
	}
	return false;
}

/* ---- the sound program's data as the game keeps it: its pieces, by the places that program knows them by ---- */

/* A piece of the data: its name, and its bytes, at the place the original's program knows them by */
typedef struct
{
	char *name;
	uint32_t place, size;
	uint8_t *data;
} kept_piece;

typedef struct
{
	kept_piece *pieces;
	size_t count, capacity;
} kept_data;

static kept_data g_kept_sound;

static void forget_kept(kept_data *kept)
{
	for (size_t index = 0; index < kept->count; index++)
	{
		free(kept->pieces[index].name);
		free(kept->pieces[index].data);
	}
	free(kept->pieces);
	memset(kept, 0, sizeof(*kept));
}

static int keep(kept_data *kept, const char *name, uint32_t place, const uint8_t *data, size_t length)
{
	kept_piece *added;

	if (!length)
		return 1;
	kept->pieces = grow(kept->pieces, &kept->capacity, kept->count + 1, sizeof(kept_piece));
	if (!kept->pieces)
		return fail("no memory for the sound program's data");
	added = &kept->pieces[kept->count];
	added->place = place;
	added->size = (uint32_t)length;
	added->name = copy_text(name, strlen(name));
	added->data = malloc(length);
	kept->count++;
	if (!added->name || !added->data)
		return fail("no memory for the sound program's data");
	memcpy(added->data, data, length);
	return 1;
}

static int by_kept_place(const void *first, const void *second)
{
	const uint32_t a = ((const kept_piece *)first)->place, b = ((const kept_piece *)second)->place;

	return a < b ? -1 : a > b;
}

/* The pieces in the order of their places, none over another */
static int order_kept(kept_data *kept, const char *what)
{
	qsort(kept->pieces, kept->count, sizeof(kept_piece), by_kept_place);
	for (size_t index = 1; index < kept->count; index++)
		if (kept->pieces[index - 1].place + kept->pieces[index - 1].size > kept->pieces[index].place)
			return fail("%s: two pieces at %05X", what, (unsigned)kept->pieces[index].place);
	return 1;
}

const uint8_t *game_assets_sound_piece(const char *name, uint32_t *size)
{
	for (size_t index = 0; index < g_kept_sound.count; index++)
		if (!strcmp(g_kept_sound.pieces[index].name, name))
		{
			*size = g_kept_sound.pieces[index].size;
			return g_kept_sound.pieces[index].data;
		}
	*size = 0;
	return NULL;
}

/* ---- the songs ---- */

#define SONGS           48
#define BANK_WINDOW     0x8000u     /* a song's address is in the window onto its bank of 16 KB, from there on */
#define BANKS           0x10000u
#define BANK_SIZE       0x4000u
#define FIRST_BANK      2u
#define SONG_HEADER     24u

static music_songs g_music;             /* as music.txt has them */
static game_song g_songs[SONGS];        /* by their numbers */

static void forget_songs(void)
{
	music_forget(&g_music);
	memset(g_songs, 0, sizeof(g_songs));
}

const game_song *game_assets_song(uint32_t number)
{
	return number < SONGS && g_songs[number].data ? &g_songs[number] : NULL;
}

/* The songs by their numbers: song_headers and song_banks say where the one of each begins */
static int number_songs(void)
{
	uint32_t headers_size, banks_size;
	const uint8_t *headers = game_assets_sound_piece("song_headers", &headers_size);
	const uint8_t *banks = game_assets_sound_piece("song_banks", &banks_size);

	if (headers_size < 2u * SONGS || banks_size < SONGS)
		return fail("sound_data: no file gives song_headers or song_banks");
	for (uint32_t number = 0; number < SONGS; number++)
	{
		uint32_t place = headers[2 * number] | (uint32_t)headers[2 * number + 1] << 8;
		game_song *song = &g_songs[number];

		if (place >= BANK_WINDOW)
			place += BANKS - BANK_WINDOW + (banks[number] < FIRST_BANK ? 0u : banks[number] - FIRST_BANK) * BANK_SIZE;
		for (size_t index = 0; index < g_music.count && !song->data; index++)
			if (g_music.songs[index].place == place + SONG_HEADER)
			{
				song->data = g_music.songs[index].data;
				song->size = g_music.songs[index].size;
				memcpy(song->tracks, g_music.songs[index].tracks, sizeof(song->tracks));
			}
		if (!song->data)
			return fail("sound_data/music: no file is the song %02X", (unsigned)(0x80u + number));
	}
	return 1;
}

/* ---- the samples as the game's sound keeps them ---- */

/* A sample's WAV, by its name in samples.txt, with where the original has its bytes and how many they are */
typedef struct
{
	char *name;
	uint32_t place, size, count;
	bool packed;
	int8_t *levels;
} kept_sample;

static kept_sample *g_kept_samples;
static size_t g_kept_sample_count, g_kept_sample_capacity;
static game_sample *g_samples;          /* by their numbers */
static size_t g_sample_count, g_sample_capacity;

static void forget_sound(void)
{
	for (size_t index = 0; index < g_kept_sample_count; index++)
	{
		free(g_kept_samples[index].name);
		free(g_kept_samples[index].levels);
	}
	g_kept_sample_count = g_sample_count = 0;
}

/* A WAV's levels (as the file has them: unsigned, 80 the middle), signed */
static int keep_sample(const char *name, uint32_t place, uint32_t size, bool packed, const uint8_t *samples, size_t count)
{
	kept_sample *added;

	g_kept_samples = grow(g_kept_samples, &g_kept_sample_capacity, g_kept_sample_count + 1, sizeof(kept_sample));
	if (!g_kept_samples)
		return fail("no memory for the samples");
	added = &g_kept_samples[g_kept_sample_count++];
	added->name = copy_text(name, strlen(name));
	added->place = place;
	added->size = size;
	added->packed = packed;
	added->count = (uint32_t)count;
	added->levels = malloc(count + 1);
	if (!added->name || !added->levels)
		return fail("no memory for the samples");
	for (size_t index = 0; index < count; index++)
		added->levels[index] = (int8_t)(samples[index] - 128);
	return 1;
}

const game_sample *game_assets_samples(uint32_t *count)
{
	*count = (uint32_t)g_sample_count;
	return g_samples;
}

/* 'data' at 'place' of a region, and its bytes given */
static int give(const game_assets_memory *into, game_assets_region region, uint32_t place, const uint8_t *data,
	size_t length)
{
	if (place > REGIONS[region].size || length > REGIONS[region].size - place)
		return fail("a piece past the %s region's end (%X)", REGIONS[region].name, (unsigned)place);
	if (into && into[region].memory)
		memcpy(into[region].memory + place, data, length);
	if (into && into[region].given)
		memset(into[region].given + place, 1, length);
	return 1;
}

/* ---- files and their lines ---- */

static char *read_file(const char *path, size_t *size)
{
	FILE *file = fopen(path, "rb");
	char *data;
	long length;

	if (!file)
		return NULL;
	fseek(file, 0, SEEK_END);
	length = ftell(file);
	fseek(file, 0, SEEK_SET);
	if (length < 0)
		length = 0;
	data = malloc((size_t)length + 1);
	if (data && length && fread(data, 1, (size_t)length, file) != (size_t)length)
	{
		free(data);
		data = NULL;
	}
	fclose(file);
	if (data)
	{
		data[length] = 0;
		if (size)
			*size = (size_t)length;
	}
	return data;
}

static char *read_asset(const char *folder, const char *path)
{
	char full[1024];
	char *text;

	snprintf(full, sizeof(full), "%s/%s", folder, path);
	if (!(text = read_file(full, NULL)))
		fail("no %s in the assets", path);
	return text;
}

/* The next line of a text read whole, from '*cursor', ended in place (without its '\r'); NULL at its end */
static char *next_line(char **cursor)
{
	char *line = *cursor, *end;
	size_t length;

	if (!*line)
		return NULL;
	end = strchr(line, '\n');
	if (end)
	{
		*end = 0;
		*cursor = end + 1;
	}
	else
		*cursor = line + strlen(line);
	length = strlen(line);
	if (length && line[length - 1] == '\r')
		line[length - 1] = 0;
	return line;
}

static int space_char(char c)
{
	return c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '\f' || c == '\v';
}

static int hex_char(char c)
{
	return isxdigit((unsigned char)c) != 0;
}

/* The next word of a line from '*cursor', ended in place; NULL when there is none */
static char *next_token(char **cursor)
{
	char *at = *cursor, *start;

	while (space_char(*at))
		at++;
	if (!*at)
	{
		*cursor = at;
		return NULL;
	}
	start = at;
	while (*at && !space_char(*at))
		at++;
	if (*at)
		*at++ = 0;
	*cursor = at;
	return start;
}

static int blank(const char *line)
{
	while (space_char(*line))
		line++;
	return !*line;
}

static int hex_number(const char *text, uint32_t *value)
{
	char *end;
	unsigned long parsed;

	if (!text || !*text)
		return 0;
	parsed = strtoul(text, &end, 16);
	if (*end)
		return 0;
	*value = (uint32_t)parsed;
	return 1;
}

static int decimal_number(const char *text, int32_t *value)
{
	char *end;
	long parsed;

	if (!text || !*text)
		return 0;
	parsed = strtol(text, &end, 10);
	if (*end)
		return 0;
	*value = (int32_t)parsed;
	return 1;
}

/* ---- the tiles and the sprites ---- */

/* An 8 x 8 tile at (left, top) of a sheet into its 32 bytes: a row is 4 bytes, the pens' bit 0 in the first, bit
   3 in the 4th, the leftmost pixel in each byte's top bit */
static void tile_bytes(const png_image *image, uint32_t left, uint32_t top, uint8_t *out)
{
	for (uint32_t row = 0; row < 8; row++)
		for (int lane = 0; lane < 4; lane++)
		{
			uint8_t value = 0;

			for (uint32_t x = 0; x < 8; x++)
				value |= (uint8_t)(((image->pixels[(top + row) * image->width + left + x] >> lane) & 1) << (7 - x));
			out[row * 4 + (uint32_t)lane] = value;
		}
}

/* a sprite row's 16 pixels: the byte of the row's 8 and the nibble (4: the high one) of each */
static const uint8_t SPRITE_ROW[16][2] = {
	{ 1, 4 }, { 1, 0 }, { 0, 4 }, { 0, 0 }, { 3, 4 }, { 3, 0 }, { 2, 4 }, { 2, 0 },
	{ 5, 4 }, { 5, 0 }, { 4, 4 }, { 4, 0 }, { 7, 4 }, { 7, 0 }, { 6, 4 }, { 6, 0 } };

/* A 16 x 16 sprite cell at (left, top) of a sheet into its 128 bytes: a row is 8 bytes, a pixel a nibble, the
   bytes of each 16-bit word swapped */
static void sprite_bytes(const png_image *image, uint32_t left, uint32_t top, uint8_t *out)
{
	memset(out, 0, SPRITE_BYTES);
	for (uint32_t row = 0; row < 16; row++)
		for (uint32_t x = 0; x < 16; x++)
			out[8 * row + SPRITE_ROW[x][0]] |= (uint8_t)((image->pixels[(top + row) * image->width + left + x] & 0x0F)
				<< SPRITE_ROW[x][1]);
}

/* The sheets 'sub'/'sub'.txt lists ("NAME CODE ..."), 'columns' cells a row: each kept as it is (game/pictures.h), and,
   for the tools that ask for the region, its cells' bytes as the arcade's chips have them */
static int read_sheets(const char *folder, const char *sub, game_assets_region region, uint32_t size,
	uint32_t columns, uint32_t cell_bytes, const game_assets_memory *into)
{
	static uint16_t numbers[TILE_NUMBERS > SPRITE_CELL_NUMBERS ? TILE_NUMBERS : SPRITE_CELL_NUMBERS];
	const bool as_chips = into && (into[region].memory || into[region].given);
	char path[1024], *text, *cursor, *line;
	const uint32_t codes = (uint32_t)(REGIONS[region].size / cell_bytes);
	int ok = 1;

	snprintf(path, sizeof(path), "%s/%s.txt", sub, sub);
	if (!(text = read_asset(folder, path)))
		return 0;
	cursor = text;
	while (ok && (line = next_line(&cursor)) != NULL)
	{
		char *at = line, *sheet = next_token(&at), *item;
		png_image image;
		const char *problem;
		uint32_t cell = 0;

		if (!sheet || sheet[0] == '#')
			continue;
		snprintf(path, sizeof(path), "%s/%s/%s.png", folder, sub, sheet);
		if ((problem = png_read(path, &image)) != NULL)
		{
			ok = fail("%s/%s.png %s", sub, sheet, problem);
			break;
		}
		while (ok && (item = next_token(&at)) != NULL)
		{
			uint32_t code;
			uint8_t bytes[SPRITE_BYTES];
			const uint32_t left = (cell % columns) * size, top = (cell / columns) * size;

			if (!hex_number(item, &code) || code >= codes)
				ok = fail("%s/%s.txt: %s, %s is no code of the %s", sub, sub, sheet, item, REGIONS[region].name);
			else if (left + size > image.width || top + size > image.height)
				ok = fail("%s/%s.png is smaller than its codes", sub, sheet);
			else
			{
				if (cell < sizeof(numbers) / sizeof(numbers[0]))
					numbers[cell] = (uint16_t)code;
				if (as_chips)
				{
					if (size == 8)
						tile_bytes(&image, left, top, bytes);
					else
						sprite_bytes(&image, left, top, bytes);
					ok = give(into, region, code * cell_bytes, bytes, cell_bytes);
				}
			}
			cell++;
		}
		if (ok && (image.width != columns * size || cell > sizeof(numbers) / sizeof(numbers[0])))
			ok = fail("%s/%s.png is not %u cells wide", sub, sheet, (unsigned)columns);
		if (ok && (problem = pictures_add_sheet(size == 8 ? PICTURE_TILES : PICTURE_CELLS, image.pixels, image.width,
				image.height, numbers, cell)) != NULL)
			ok = fail("%s/%s.png %s", sub, sheet, problem);
		png_free(&image);
	}
	free(text);
	return ok;
}

/* ---- the samples ---- */

/* A mono PCM WAV's samples as 8-bit unsigned (a 16-bit one's high byte): asset_formats.py's read_wav_unsigned */
static int read_wav(const char *folder, const char *name, uint8_t **samples, size_t *count)
{
	char path[1024];
	size_t size, at = 12;
	uint8_t *file;
	const uint8_t *data = NULL;
	size_t data_size = 0;
	int bits = 0, channels = 0, ok = 1;

	snprintf(path, sizeof(path), "%s/sounds/%s.wav", folder, name);
	if (!(file = (uint8_t *)read_file(path, &size)))
		return fail("no sounds/%s.wav in the assets", name);
	if (size < 12 || memcmp(file, "RIFF", 4) || memcmp(file + 8, "WAVE", 4))
		ok = fail("sounds/%s.wav is not a WAV file", name);
	while (ok && at + 8 <= size)
	{
		size_t chunk = (size_t)file[at + 4] | (size_t)file[at + 5] << 8 | (size_t)file[at + 6] << 16
			| (size_t)file[at + 7] << 24;
		const uint8_t *body = file + at + 8;
		const size_t length = chunk <= size - at - 8 ? chunk : size - at - 8;

		if (!memcmp(file + at, "fmt ", 4) && length >= 16)
		{
			if ((body[0] | body[1] << 8) != 1)
				ok = fail("sounds/%s.wav is not PCM", name);
			channels = body[2] | body[3] << 8;
			bits = body[14] | body[15] << 8;
		}
		else if (!memcmp(file + at, "data", 4))
		{
			data = body;
			data_size = length;
		}
		at += 8 + chunk + (chunk & 1);
	}
	if (ok && (!data || (bits != 8 && bits != 16) || channels != 1))
		ok = fail("sounds/%s.wav is not a mono 8 or 16-bit PCM WAV", name);
	if (ok)
	{
		*count = bits == 8 ? data_size : data_size / 2;
		if (!(*samples = malloc(*count ? *count : 1u)))
			ok = fail("no memory for sounds/%s.wav", name);
		else if (bits == 8)
			memcpy(*samples, data, *count);
		else
			for (size_t index = 0; index < *count; index++)
				(*samples)[index] = (uint8_t)(data[2 * index + 1] ^ 0x80);
	}
	free(file);
	return ok;
}

/* the K053260's KADPCM steps, a nibble each */
static const int KADPCM_STEPS[16] = { 0, 1, 2, 4, 8, 16, 32, 64, -128, -64, -32, -16, -8, -4, -2, -1 };

static int read_samples(const char *folder, const game_assets_memory *into)
{
	char *text, *cursor, *line;
	int step_of[256];
	int ok = 1;

	for (int index = 0; index < 256; index++)
		step_of[index] = -1;
	for (int nibble = 0; nibble < 16; nibble++)
		step_of[KADPCM_STEPS[nibble] & 0xFF] = nibble;
	if (!(text = read_asset(folder, "sounds/samples.txt")))
		return 0;
	cursor = text;
	while (ok && (line = next_line(&cursor)) != NULL)
	{
		char *at = line, *name = next_token(&at), *first_text = next_token(&at), *third = next_token(&at);
		char *fourth = next_token(&at);
		uint32_t first, length;
		uint8_t *samples = NULL, *data = NULL;
		size_t count = 0, size = 0;

		if (!name)
			continue;
		if (!strcmp(name, "bytes"))
		{
			/* bytes PLACE HEX */
			size_t digits = third ? strlen(third) : 0;

			if (!hex_number(first_text, &first) || !third || fourth || digits % 2)
			{
				ok = fail("sounds/samples.txt: a line it does not read (bytes %s)", first_text ? first_text : "");
				break;
			}
			if (!(data = malloc(digits / 2 + 1)))
			{
				ok = fail("no memory for the samples");
				break;
			}
			for (size_t index = 0; index < digits / 2 && ok; index++)
			{
				const char pair[3] = { third[2 * index], third[2 * index + 1], 0 };
				uint32_t value;

				if (!hex_number(pair, &value))
					ok = fail("sounds/samples.txt: bytes %s are not hex", first_text);
				data[index] = (uint8_t)value;
			}
			if (ok)
				ok = give(into, GAME_ASSETS_SAMPLES, first, data, digits / 2);
			free(data);
			continue;
		}
		/* NAME FIRST LENGTH KIND */
		{
			int32_t signed_length;

			if (!hex_number(first_text, &first) || !decimal_number(third, &signed_length) || signed_length < 0
				|| !fourth || next_token(&at))
			{
				ok = fail("sounds/samples.txt: a line it does not read (%s)", name);
				break;
			}
			length = (uint32_t)signed_length;
		}
		if (!read_wav(folder, name, &samples, &count))
		{
			ok = 0;
			break;
		}
		if (!strcmp(fourth, "kadpcm"))
		{
			/* the steps between the levels, two a byte, the low nibble first */
			int previous = 0, low = -1;

			if (!(data = malloc(count / 2 + 1)))
				ok = fail("no memory for the samples");
			for (size_t index = 0; index < count && ok; index++)
			{
				const int level = samples[index] ^ 0x80, nibble = step_of[(level - previous) & 0xFF];

				if (nibble < 0)
					ok = fail("sounds/%s.wav: the level %zu is no KADPCM step from the one before", name, index);
				previous = level;
				if (low < 0)
					low = nibble;
				else
				{
					data[size++] = (uint8_t)(low | nibble << 4);
					low = -1;
				}
			}
		}
		else if (!strcmp(fourth, "pcm"))
		{
			if (!(data = malloc(count + 1)))
				ok = fail("no memory for the samples");
			for (size_t index = 0; index < count && ok; index++)
				data[size++] = (uint8_t)(samples[index] ^ 0x80);
		}
		else
		{
			data = samples;
			samples = NULL;
			size = count;
		}
		if (ok && size != length)
			ok = fail("sounds/%s.wav: %zu bytes, samples.txt says %u", name, size, (unsigned)length);
		if (ok)
			ok = give(into, GAME_ASSETS_SAMPLES, first, data, size);
		if (ok && samples)
			ok = keep_sample(name, first, length, !strcmp(fourth, "kadpcm"), samples, count);
		free(samples);
		free(data);
	}
	free(text);
	return ok;
}

/* ---- the record lines' structures (data/structures.txt, tools/data_assets.py's write_structures) ---- */

enum { VALUE_S16, VALUE_S8, VALUE_U16, VALUE_U8, VALUE_OBJECT, VALUE_UNREAD, VALUE_TYPES };

typedef struct
{
	char *name;
	uint8_t *values;            /* its values' types in byte order */
	size_t value_count;
} structure;

typedef struct
{
	structure *list;
	size_t count, capacity;
} structures;

static void free_structures(structures *all)
{
	for (size_t index = 0; index < all->count; index++)
	{
		free(all->list[index].name);
		free(all->list[index].values);
	}
	free(all->list);
	memset(all, 0, sizeof(*all));
}

static structure *structure_named(const structures *all, const char *name)
{
	for (size_t index = 0; index < all->count; index++)
		if (!strcmp(all->list[index].name, name))
			return &all->list[index];
	return NULL;
}

static int value_type(const char *name, uint8_t *type)
{
	static const char *const TYPES[VALUE_TYPES] = { "s16", "s8", "u16", "u8", "object", "unread" };

	for (int index = 0; index < VALUE_TYPES; index++)
		if (!strcmp(name, TYPES[index]))
		{
			*type = (uint8_t)index;
			return 1;
		}
	return 0;
}

/* data/structures.txt: a structure a line, its name and its values' types (u8 s8 u16 s16 object unread); '#' a comment */
static int read_structures(const char *folder, structures *all)
{
	char *text = read_asset(folder, "data/structures.txt"), *cursor = text, *line;
	int ok = text != NULL;

	memset(all, 0, sizeof(*all));
	while (ok && (line = next_line(&cursor)) != NULL)
	{
		char *comment = strchr(line, '#'), *at = line, *name, *item;
		structure *added;

		if (comment)
			*comment = 0;
		if (!(name = next_token(&at)))
			continue;
		if (structure_named(all, name))
		{
			ok = fail("data/structures.txt: %s twice", name);
			break;
		}
		all->list = grow(all->list, &all->capacity, all->count + 1, sizeof(structure));
		if (!all->list)
		{
			ok = fail("no memory for the record structures");
			break;
		}
		added = &all->list[all->count++];
		memset(added, 0, sizeof(*added));
		added->name = copy_text(name, strlen(name));
		added->values = malloc(strlen(at) / 2 + 1);
		if (!added->name || !added->values)
		{
			ok = fail("no memory for the record structures");
			break;
		}
		while (ok && (item = next_token(&at)) != NULL)
			if (!value_type(item, &added->values[added->value_count++]))
				ok = fail("data/structures.txt: %s: %s is no type", name, item);
	}
	free(text);
	return ok;
}

/* ---- a data folder's layout ---- */

typedef struct
{
	char *name;
	uint32_t place, length;     /* (of the game's data: from its stretch's start) */
	uint32_t stretch;
	char *family;
	uint8_t *data;              /* the bytes its section gives (the sound program's text pieces) */
	size_t size;
	int given;
} piece;

typedef struct
{
	piece *pieces;
	size_t count, capacity;
	piece **by_name;
	piece **by_place;
} layout;

static void free_layout(layout *all)
{
	for (size_t index = 0; index < all->count; index++)
	{
		free(all->pieces[index].name);
		free(all->pieces[index].family);
		free(all->pieces[index].data);
	}
	free(all->pieces);
	free(all->by_name);
	free(all->by_place);
	memset(all, 0, sizeof(*all));
}

static int by_name(const void *first, const void *second)
{
	return strcmp((*(piece *const *)first)->name, (*(piece *const *)second)->name);
}

static int by_place(const void *first, const void *second)
{
	const uint32_t a = (*(piece *const *)first)->place, b = (*(piece *const *)second)->place;

	return a < b ? -1 : a > b;
}

static piece *piece_named(const layout *all, const char *name)
{
	piece key, *pointer = &key, **found;

	key.name = (char *)name;
	found = bsearch(&pointer, all->by_name, all->count, sizeof(piece *), by_name);
	return found ? *found : NULL;
}

/* 'data_folder'/layout.txt: "NAME PLACE LENGTH FAMILY" a piece of the sound program's; "NAME LENGTH FAMILY" one of the
   game's ('stretches', how many there are: a line with nothing starts another, and "- LENGTH" is what of one no piece gives) */
static int read_layout(const char *folder, const char *data_folder, layout *all, uint32_t *stretches)
{
	char path[256], *text, *cursor, *line;
	uint32_t at_in_stretch = 0;
	int ok = 1;

	memset(all, 0, sizeof(*all));
	if (stretches)
		*stretches = 1u;
	snprintf(path, sizeof(path), "%s/layout.txt", data_folder);
	if (!(text = read_asset(folder, path)))
		return 0;
	cursor = text;
	while (ok && (line = next_line(&cursor)) != NULL)
	{
		char *at = line, *name = next_token(&at), *place = stretches ? NULL : next_token(&at), *length = next_token(&at);
		char *family = next_token(&at);
		piece *added;
		int32_t count;

		if (!name)
		{
			if (stretches && at_in_stretch)
			{
				++*stretches;
				at_in_stretch = 0;
			}
			continue;
		}
		/* (no stretch is longer than the original's program: a longer one is a mistake in the file) */
		if (stretches && length && decimal_number(length, &count) && count > 0
			&& (uint32_t)count > GAME_PROGRAM_SIZE - at_in_stretch)
		{
			ok = fail("%s: more data than the game has room for (%s, %s bytes)", path, name, length);
			break;
		}
		if (stretches && !strcmp(name, "-") && length && !family && decimal_number(length, &count) && count > 0)
		{
			at_in_stretch += (uint32_t)count;
			continue;
		}
		all->pieces = grow(all->pieces, &all->capacity, all->count + 1, sizeof(piece));
		if (!all->pieces)
		{
			ok = fail("no memory for %s", path);
			break;
		}
		added = &all->pieces[all->count];
		memset(added, 0, sizeof(*added));
		if (!family || next_token(&at) || (!stretches && !hex_number(place, &added->place))
			|| !decimal_number(length, &count) || count < 0)
		{
			ok = fail("%s: a line it does not read (%s)", path, name);
			break;
		}
		added->length = (uint32_t)count;
		if (stretches)
		{
			added->stretch = *stretches - 1u;
			added->place = at_in_stretch;
			at_in_stretch += added->length;
		}
		added->name = copy_text(name, strlen(name));
		added->family = copy_text(family, strlen(family));
		all->count++;
		if (!added->name || !added->family)
			ok = fail("no memory for %s", path);
	}
	free(text);
	if (ok)
	{
		all->by_name = malloc((all->count + 1) * sizeof(piece *));
		all->by_place = malloc((all->count + 1) * sizeof(piece *));
		if (!all->by_name || !all->by_place)
			return fail("no memory for %s", path);
		for (size_t index = 0; index < all->count; index++)
			all->by_name[index] = all->by_place[index] = &all->pieces[index];
		qsort(all->by_name, all->count, sizeof(piece *), by_name);
		qsort(all->by_place, all->count, sizeof(piece *), by_place);
	}
	return ok;
}

/* The files of 'family' sections ([NAME] a piece, then its lines): each line through 'parse', each section's bytes
   to 'done' (its piece, or NULL for a section no layout has) */
typedef struct
{
	uint8_t *data;
	size_t size, capacity;
} writer;

static int put(writer *into, uint32_t value, int bytes)
{
	if (into->size + (size_t)bytes > into->capacity)
	{
		uint8_t *grown;

		into->capacity = (into->capacity + (size_t)bytes) * 2 + 64;
		if (!(grown = realloc(into->data, into->capacity)))
			return fail("no memory for the data");
		into->data = grown;
	}
	for (int index = bytes - 1; index >= 0; index--)
		into->data[into->size++] = (uint8_t)(value >> (8 * index));
	return 1;
}

typedef int (*line_parser)(void *context, writer *into, char *line, const char *where);
typedef int (*section_done)(void *context, piece *owner, writer *from, const char *file);

static int read_sections(const char *folder, const char *data_folder, layout *all, void *context,
	line_parser parse, section_done done)
{
	const char *families[MOST_FAMILIES];
	size_t family_count = 0;
	int ok = 1;

	for (size_t index = 0; index < all->count && ok; index++)
	{
		const char *family = all->pieces[index].family;
		char path[256], where[512], *text, *cursor, *line;
		piece *current = NULL;
		int in_section = 0, seen = 0;
		writer into = { NULL, 0, 0 };

		for (size_t before = 0; before < family_count && !seen; before++)
			seen = !strcmp(families[before], family);
		if (seen || !strcmp(family, MUSIC_FAMILY))
			continue;
		if (family_count == MOST_FAMILIES)
			return fail("%s/layout.txt: more than %d files", data_folder, MOST_FAMILIES);
		families[family_count++] = family;
		snprintf(path, sizeof(path), "%s/%s.txt", data_folder, family);
		if (!(text = read_asset(folder, path)))
			return 0;
		cursor = text;
		while (ok)
		{
			line = next_line(&cursor);
			if (!line || line[0] == '[')
			{
				if (in_section)
				{
					ok = done(context, current, &into, path);
					into.size = 0;
				}
				if (!line || !ok)
					break;
				{
					char *close = strchr(line, ']');

					if (!close)
					{
						ok = fail("%s: a section's name is not closed", path);
						break;
					}
					*close = 0;
					current = piece_named(all, line + 1);
					in_section = 1;
				}
				continue;
			}
			if (!in_section || blank(line))
				continue;
			snprintf(where, sizeof(where), "%s [%s]", path, current ? current->name : "?");
			ok = parse(context, &into, line, where);
		}
		free(into.data);
		free(text);
	}
	for (size_t index = 0; index < all->count && ok; index++)
		if (!all->pieces[index].given && strcmp(all->pieces[index].family, MUSIC_FAMILY))
			ok = fail("%s: no file gives %s (layout.txt)", data_folder, all->pieces[index].name);
	return ok;
}

/* ---- the game's data ---- */

typedef struct
{
	const layout *pieces;
	const structures *records;
	game_data_link *links;      /* of the section being read, each from its start */
	size_t link_count, link_capacity;
	size_t *link_capacities;    /* of each stretch */
	uint32_t last;              /* the last set's stretch */
} data_context;

/* A link so many bytes after the section's start */
static int keep_link(data_context *context, int32_t at, uint32_t stretch, uint32_t to)
{
	game_data_link *added;

	context->links = grow(context->links, &context->link_capacity, context->link_count + 1, sizeof(game_data_link));
	if (!context->links)
		return fail("no memory for the game's data");
	added = &context->links[context->link_count++];
	added->at = at;
	added->stretch = stretch;
	added->to = to;
	return 1;
}

/* A ref (NAME[+N]): what it leads to */
static int add_link(data_context *context, int32_t at, const char *item, const char *where)
{
	const char *plus = strchr(item, '+');
	const size_t length = plus ? (size_t)(plus - item) : strlen(item);
	char name[256];
	const piece *found;
	uint32_t offset = 0;

	if (length >= sizeof(name))
		return fail("%s: a name too long (%s)", where, item);
	memcpy(name, item, length);
	name[length] = 0;
	if (!(found = piece_named(context->pieces, name)))
		return fail("%s: %s is the name of no piece", where, item);
	if (plus && plus[1] && !hex_number(plus + 1, &offset))
		return fail("%s: %s has an offset that is not hex", where, item);
	if (offset > g_data[found->stretch].size - found->place)
		return fail("%s: %s is past the end of the data it is in", where, item);
	return keep_link(context, at, found->stretch, found->place + offset);
}

/* One that is two bytes of the piece's, 0 */
static int put_link(data_context *context, writer *into, const char *item, const char *where)
{
	return add_link(context, (int32_t)into->size, item, where) && put(into, 0u, 2);
}

static int put_hex(writer *into, const char *item, uint32_t most, int bytes, const char *where)
{
	uint32_t value;

	if (!hex_number(item, &value) || value > most)
		return fail("%s: %s is no value of %d byte%s", where, item, bytes, bytes > 1 ? "s" : "");
	return put(into, value, bytes);
}

/* A word: 4 hex digits, or a ref */
static int put_word(data_context *context, writer *into, const char *item, const char *where)
{
	uint32_t word;

	if (strlen(item) == 4 && hex_char(item[0]) && hex_char(item[1]) && hex_char(item[2]) && hex_char(item[3]))
		return hex_number(item, &word) && put(into, word, 2);
	return put_link(context, into, item, where);
}

/* An object of the game's: its number, or "callers" */
static int put_object(writer *into, const char *item, const char *where)
{
	int32_t number = CALLERS_OBJECT;

	if (strcmp(item, "callers") && (!decimal_number(item, &number) || number < 0 || number >= GAME_OBJECTS))
		return fail("%s: there is no object %s", where, item);
	return put(into, (uint32_t)number, 2);
}

/* The number of a variable's name, or of a field of an object's: objects[N].FIELD */
static int name_number(const char *item, uint32_t *number)
{
	static const char *const VARIABLES[DATA_NAMES] = {
		NULL, "stage_kept_object", "stage_kept_object_2", "police_car_part_1", "players_all_idle", "stage_8_door_order", "boss_beaten",
		"stage_cue", "stage_cue_timer", "profile_typed", "profile_alias_typed", "test_menu_cursor", "test_options_cursor",
		"test_check_cursor", "test_cursor", "test_music_number", "test_sound_number" };
	static const char *const FIELDS[DATA_FIELD_NAMES] = {
		"flags", "animation", "attributes", "y.low", "y_speed.low", "z.high", "z.low", "children[0]", "children[1]" };
	uint32_t object = 0;
	const char *at = item;

	for (uint32_t name = NAME_NONE + 1; name < DATA_NAMES; name++)
		if (!strcmp(item, VARIABLES[name]))
		{
			*number = name;
			return 1;
		}
	if (strncmp(at, "objects[", 8))
		return 0;
	for (at += 8; *at >= '0' && *at <= '9' && object < GAME_OBJECTS; at++)
		object = object * 10 + (uint32_t)(*at - '0');
	if (at == item + 8 || object >= GAME_OBJECTS || strncmp(at, "].", 2))
		return 0;
	for (uint32_t field = 0; field < DATA_FIELD_NAMES; field++)
		if (!strcmp(at + 2, FIELDS[field]))
		{
			*number = NAME_OF_FIELD(object, field);
			return 1;
		}
	return 0;
}

/* the lines whose items are fields of a record: 'w' a word (4 hex digits or a ref), 'b' a byte, '-' a byte of the
   original's record that the line leaves out; 'loop' after FFFF */
static const struct
{
	const char *kind, *fields;
} LINE_FIELDS[] = {
	{ "area", "w-b" }, { "load", "wwb" }, { "setup", "wwbb" }, { "picture", "-ww" }, { "demo", "bwbwwww" },
	{ "loop", "wwb" } };

#define PATH_END 0xFFFFu

/* One typed line of a piece into its bytes (tools/data_assets.py's parse_lines) */
static int program_line(void *data, writer *into, char *line, const char *where)
{
	data_context *context = data;
	char *rest = line, *kind = next_token(&rest), *item, *items[8];
	int count = 0;

	if (!kind)
		return 1;
	if (!strcmp(kind, "u8") || !strcmp(kind, "step"))
	{
		while ((item = next_token(&rest)) != NULL)
			if (!put_hex(into, item, 0xFF, 1, where))
				return 0;
		return 1;
	}
	if (!strcmp(kind, "s8"))
	{
		while ((item = next_token(&rest)) != NULL)
		{
			int32_t value;

			if (!decimal_number(item, &value))
				return fail("%s: %s is no number", where, item);
			if (!put(into, (uint32_t)value & 0xFF, 1))
				return 0;
		}
		return 1;
	}
	if (!strcmp(kind, "s16") || !strcmp(kind, "u16") || !strcmp(kind, "ref") || !strcmp(kind, "set"))
	{
		int32_t value;

		item = next_token(&rest);
		if (!item || next_token(&rest))
			return fail("%s: a %s line holds one item", where, kind);
		if (!strcmp(kind, "s16"))
		{
			if (!decimal_number(item, &value))
				return fail("%s: %s is no number", where, item);
			return put(into, (uint32_t)value & 0xFFFF, 2);
		}
		if (kind[0] == 'u')
			return put_hex(into, item, 0xFFFF, 2, where);
		return put_link(context, into, item, where);
	}
	if (!strcmp(kind, "past"))
	{
		int32_t number;
		uint32_t cell;

		if (!(item = next_token(&rest)) || !decimal_number(item, &number) || !(item = next_token(&rest)))
			return fail("%s: a past line is a number and a name, or text and a cell", where);
		if (strcmp(item, "text"))
			return next_token(&rest) ? fail("%s: a past line of more than a number and a name", where)
				: add_link(context, 2 * number, item, where);
		if (!hex_number(next_token(&rest), &cell) || cell > 0xFFFF || next_token(&rest))
			return fail("%s: no cell of the text layer in a past line", where);
		return keep_link(context, 2 * number, GAME_DATA_NUMBER, cell);
	}
	if (!strcmp(kind, "object") || !strcmp(kind, "name") || !strcmp(kind, "unread"))
	{
		uint32_t number = NAME_NONE;

		item = next_token(&rest);
		if (!item || next_token(&rest))
			return fail("%s: a %s line holds one item", where, kind);
		if (kind[0] == 'o')
			return put_object(into, item, where);
		if (kind[0] == 'n' && !name_number(item, &number))
			return fail("%s: %s is no variable the data can name", where, item);
		return put(into, number, 2);
	}
	if (!strcmp(kind, "sprite"))
	{
		while (count < 6 && (items[count] = next_token(&rest)) != NULL)
			count++;
		if (count != 5)
			return fail("%s: a sprite is 5 items", where);
		return put_hex(into, items[0], 0xFFFF, 2, where) && put_hex(into, items[1], 0xFF, 1, where)
			&& put_hex(into, items[2], 0xFF, 1, where) && put_hex(into, items[3], 0xFF, 1, where)
			&& put_hex(into, items[4], 0xFF, 1, where);
	}
	if (!strcmp(kind, "frame") || !strcmp(kind, "end"))
	{
		while (count < 4 && (items[count] = next_token(&rest)) != NULL)
			count++;
		if (count != 3)
			return fail("%s: a %s is 3 items", where, kind);
		return put_hex(into, items[0], 0xFF, 1, where) && put_hex(into, items[1], 0xFF, 1, where)
			&& put_word(context, into, items[2], where);
	}
	if (!strcmp(kind, "record"))
	{
		const char *name = next_token(&rest);
		const structure *shape = name ? structure_named(context->records, name) : NULL;

		if (!shape)
			return fail("%s: record %s is none of data/structures.txt's", where, name ? name : "");
		/* (its values and the items in turn, as far as both go) */
		for (size_t value = 0; value < shape->value_count && (item = next_token(&rest)) != NULL; value++)
		{
			int32_t number;

			switch (shape->values[value])
			{
			case VALUE_U8:
				if (!put_hex(into, item, 0xFF, 1, where))
					return 0;
				break;
			case VALUE_S8:
			case VALUE_S16:
				if (!decimal_number(item, &number))
					return fail("%s: %s is no number", where, item);
				if (!put(into, (uint32_t)number & (shape->values[value] == VALUE_S8 ? 0xFFu : 0xFFFFu),
					shape->values[value] == VALUE_S8 ? 1 : 2))
					return 0;
				break;
			case VALUE_OBJECT:
				if (!put_object(into, item, where))
					return 0;
				break;
			case VALUE_UNREAD:
				/* (a variable the game finds by the record's number: the name is for who reads the file) */
				if (!put(into, NAME_NONE, 2))
					return 0;
				break;
			default:
				if (!put_word(context, into, item, where))
					return 0;
				break;
			}
		}
		return 1;
	}
	for (size_t index = 0; index < sizeof(LINE_FIELDS) / sizeof(LINE_FIELDS[0]); index++)
	{
		const char *field;

		if (strcmp(kind, LINE_FIELDS[index].kind))
			continue;
		if (!strcmp(kind, "loop") && !put(into, PATH_END, 2))
			return 0;
		for (field = LINE_FIELDS[index].fields; *field; field++)
		{
			if (*field == '-')
			{
				if (!put(into, 0u, 1))
					return 0;
				continue;
			}
			if (!(item = next_token(&rest)))
				break;
			if (*field == 'b' ? !put_hex(into, item, 0xFF, 1, where) : !put_word(context, into, item, where))
				return 0;
		}
		return 1;
	}
	if (!strcmp(kind, "colours"))
	{
		/* each #RRGGBB[+]: 5 bits a component, '+' bit 15 */
		for (const char *at = rest; *at; at++)
		{
			uint32_t value = 0;
			int digits = 0;

			if (*at != '#')
				continue;
			while (digits < 6 && hex_char(at[1 + digits]))
				digits++;
			if (digits < 6)
				continue;
			for (int component = 0; component < 3; component++)
			{
				const char pair[3] = { at[1 + 2 * component], at[2 + 2 * component], 0 };

				value |= (uint32_t)(strtoul(pair, NULL, 16) >> 3) << (5 * component);
			}
			at += 6;
			if (at[1] == '+')
			{
				value |= 0x8000;
				at++;
			}
			if (!put(into, value, 2))
				return 0;
		}
		return 1;
	}
	if (!strcmp(kind, "text"))
	{
		/* between the first quote that has a closing one (a backslash takes the character after it) */
		for (const char *open = strchr(rest, '"'); open; open = strchr(open + 1, '"'))
		{
			const char *at = open + 1;

			while (*at && *at != '"')
				at += (*at == '\\' && at[1]) ? 2 : 1;
			if (*at != '"')
				continue;
			for (const char *body = open + 1; body < at;)
			{
				if (*body == '\\')
				{
					const char pair[3] = { body + 2 < at ? body[2] : 0, body + 3 < at ? body[3] : 0, 0 };
					uint32_t value;

					if (!hex_number(pair, &value))
						return fail("%s: an escape of the text that is not \\xNN", where);
					if (!put(into, value, 1))
						return 0;
					body += 4;
				}
				else
				{
					if (!put(into, (uint8_t)*body, 1))
						return 0;
					body++;
				}
			}
			return 1;
		}
		return fail("%s: a text that is not between quotes", where);
	}
	return fail("%s: a line no format reads (%s)", where, kind);
}

/* In a whole set of the data and in the last one, the two bytes of a link are the ones the original has there, where what it
   leads to is in its sight: a map's column that goes on past the end of the map takes them for blocks, and draws them */
static void put_link_number(const game_data_link *link, uint32_t stretch, uint32_t last)
{
	uint8_t *bytes = (uint8_t *)g_data[stretch].bytes + link->at;
	const uint32_t seen = (link->stretch == last ? GAME_DATA_LAST_SET_SEEN : GAME_DATA_SET_SEEN) + link->to;

	if ((stretch != last && g_data[stretch].size != GAME_DATA_SET) || (link->stretch != stretch && link->stretch != last))
		return;
	bytes[0] = (uint8_t)(seen >> 8);
	bytes[1] = (uint8_t)seen;
}

static int program_section(void *data, piece *owner, writer *from, const char *file)
{
	data_context *context = data;
	const size_t count = context->link_count;
	game_data_stretch *stretch;

	context->link_count = 0;
	if (!owner)
		return 1;
	if (from->size != owner->length)
		return fail("%s: %s gives %zu bytes, layout.txt says %u", file, owner->name, from->size,
			(unsigned)owner->length);
	owner->given = 1;
	stretch = &g_data[owner->stretch];
	if (from->size)
		memcpy((uint8_t *)stretch->bytes + owner->place, from->data, from->size);
	if (!count)
		return 1;
	stretch->links = grow((void *)stretch->links, &context->link_capacities[owner->stretch], stretch->link_count + count,
		sizeof(game_data_link));
	if (!stretch->links)
		return fail("no memory for the game's data");
	for (size_t index = 0; index < count; index++)
	{
		game_data_link *link = (game_data_link *)&stretch->links[stretch->link_count++];

		*link = context->links[index];
		link->at += (int32_t)owner->place;
		if (context->links[index].at >= 0 && context->links[index].at < (int32_t)owner->length)     /* (one of its own bytes) */
			put_link_number(link, owner->stretch, context->last);
	}
	return 1;
}

static int by_link_place(const void *first, const void *second)
{
	const int32_t a = ((const game_data_link *)first)->at, b = ((const game_data_link *)second)->at;

	return a < b ? -1 : a > b;
}

/* The stretches of the layout, their bytes still 0, and its names */
static int make_data(layout *pieces, uint32_t stretches)
{
	g_data = grow(g_data, &g_data_capacity, stretches, sizeof(game_data_stretch));
	g_names = malloc((pieces->count + 1) * sizeof(named_piece));
	if (!g_data || !g_names)
		return fail("no memory for the game's data");
	memset(g_data, 0, stretches * sizeof(game_data_stretch));
	g_data_count = stretches;
	for (size_t index = 0; index < pieces->count; index++)
	{
		/* (in their order: the last one's end is the stretch's) */
		g_data[pieces->pieces[index].stretch].size = pieces->pieces[index].place + pieces->pieces[index].length;
		g_data[pieces->pieces[index].stretch].piece_count++;
	}
	for (uint32_t index = 0; index < stretches; index++)
	{
		uint8_t *bytes = calloc(1, g_data[index].size + GAME_DATA_SLACK
			+ (g_data[index].size == GAME_DATA_SET ? GAME_DATA_AFTER_SET : GAME_DATA_SLACK));

		g_data[index].bytes = bytes ? bytes + GAME_DATA_SLACK : NULL;
		g_data[index].ends = malloc((g_data[index].piece_count + 1) * sizeof(uint32_t));
		g_data[index].piece_count = 0;
		if (!bytes || !g_data[index].ends)
			return fail("no memory for the game's data");
	}
	for (size_t index = 0; index < pieces->count; index++)
	{
		const piece *each = &pieces->pieces[index];
		game_data_stretch *stretch = &g_data[each->stretch];

		((uint32_t *)stretch->ends)[stretch->piece_count++] = each->place + each->length;
	}
	for (size_t index = 0; index < pieces->count; index++)
	{
		const piece *each = pieces->by_name[index];

		if (index && !strcmp(each->name, pieces->by_name[index - 1]->name))
			return fail("data/layout.txt: %s twice", each->name);
		g_names[index].name = copy_text(each->name, strlen(each->name));
		g_names[index].stretch = each->stretch;
		g_names[index].at = each->place;
		if (!g_names[index].name)
			return fail("no memory for the game's data");
		g_name_count = index + 1;
	}
	return 1;
}

/* After each whole set of the data, the last one */
static void put_after_sets(uint32_t last)
{
	for (size_t index = 0; index < g_data_count; index++)
		if (index != last && g_data[index].size == GAME_DATA_SET)
			memcpy((uint8_t *)g_data[index].bytes + GAME_DATA_SET, g_data[last].bytes,
				g_data[last].size < GAME_DATA_AFTER_SET ? g_data[last].size : GAME_DATA_AFTER_SET);
}

static int read_program_data(const char *folder)
{
	layout pieces;
	structures records;
	data_context context;
	uint32_t stretches = 0, at;
	int ok;

	memset(&pieces, 0, sizeof(pieces));
	memset(&context, 0, sizeof(context));
	ok = read_structures(folder, &records) && read_layout(folder, "data", &pieces, &stretches)
		&& make_data(&pieces, stretches);
	if (ok && !game_assets_piece(GAME_DATA_LAST_SET, &context.last, &at))
		ok = fail("data/layout.txt: no " GAME_DATA_LAST_SET);
	if (ok)
	{
		context.pieces = &pieces;
		context.records = &records;
		context.link_capacities = calloc(stretches, sizeof(size_t));
		ok = context.link_capacities ? read_sections(folder, "data", &pieces, &context, program_line, program_section)
			: fail("no memory for the game's data");
		for (uint32_t index = 0; index < stretches && ok; index++)
			if (g_data[index].link_count)
				qsort((void *)g_data[index].links, g_data[index].link_count, sizeof(game_data_link), by_link_place);
		if (ok)
			put_after_sets(context.last);
	}
	free(context.links);
	free(context.link_capacities);
	free_layout(&pieces);
	free_structures(&records);
	return ok;
}

/* ---- the Z80 program's data ---- */

/* "sample NAME PITCH": the next of the samples, NAME its WAV. What its section gives is the record the original has of it (its
   pitch, its bytes, where the one before them is and whether they are packed), for the tools that compare it with the ROM */
static int sample_line(writer *into, char *rest, const char *where)
{
	const char *name = next_token(&rest), *pitch_text = next_token(&rest);
	const kept_sample *found = NULL;
	uint32_t pitch, start;

	if (!pitch_text || next_token(&rest) || !hex_number(pitch_text, &pitch) || pitch > 0xFFFu)
		return fail("%s: a sample's line it does not read (%s)", where, name ? name : "");
	for (size_t index = 0; index < g_kept_sample_count && !found; index++)
		if (!strcmp(g_kept_samples[index].name, name))
			found = &g_kept_samples[index];
	if (!found)
		return fail("%s: sounds/samples.txt has no %s", where, name);
	g_samples = grow(g_samples, &g_sample_capacity, g_sample_count + 1, sizeof(game_sample));
	if (!g_samples)
		return fail("no memory for the samples");
	g_samples[g_sample_count].pitch = (uint16_t)pitch;
	g_samples[g_sample_count].packed = found->packed;
	g_samples[g_sample_count].levels = found->levels;
	g_samples[g_sample_count++].count = found->count;
	start = found->place - 1u;
	return put(into, pitch & 0xFFu, 1) && put(into, pitch >> 8, 1)
		&& put(into, found->size & 0xFFu, 1) && put(into, found->size >> 8 & 0xFFu, 1)
		&& put(into, start & 0xFFu, 1) && put(into, start >> 8 & 0xFFu, 1) && put(into, start >> 16 & 0xFFu, 1)
		&& put(into, found->packed, 1);
}

static int sound_line(void *data, writer *into, char *line, const char *where)
{
	char *rest = line, *kind = next_token(&rest), *item;

	(void)data;
	if (!kind)
		return 1;
	if (!strcmp(kind, "sample"))
		return sample_line(into, rest, where);
	while ((item = next_token(&rest)) != NULL)
		if (!put_hex(into, item, 0xFF, 1, where))
			return 0;
	return 1;
}

static int sound_section(void *data, piece *owner, writer *from, const char *file)
{
	const game_assets_memory *into = data;

	if (!owner)
		return 1;
	if (from->size != owner->length)
		return fail("%s: %s gives %zu bytes, layout.txt says %u", file, owner->name, from->size,
			(unsigned)owner->length);
	free(owner->data);
	if (!(owner->data = malloc(from->size + 1)))
		return fail("no memory for the sound data");
	memcpy(owner->data, from->data, from->size);
	owner->size = from->size;
	owner->given = 1;
	return keep(&g_kept_sound, owner->name, owner->place, from->data, from->size)
		&& give(into, GAME_ASSETS_SOUND, owner->place, from->data, from->size);
}

/* the music's places: the layout's music pieces, by name and by place */
typedef struct
{
	piece **by_name, **by_place;
	size_t count;
} music_names;

static int music_place_of(void *host, const char *text, uint32_t *place)
{
	const music_names *names = host;
	const char *plus = strchr(text, '+');
	const size_t length = plus ? (size_t)(plus - text) : strlen(text);
	char base[256];
	uint32_t offset = 0;
	piece key, *pointer = &key, **found;

	if (length >= sizeof(base))
		return 0;
	if (plus)
	{
		/* +0xNN */
		const char *digits = plus + 3;

		if (plus[1] != '0' || plus[2] != 'x' || !*digits)
			return 0;
		for (const char *at = digits; *at; at++)
			if (!hex_char(*at))
				return 0;
		offset = (uint32_t)strtoul(digits, NULL, 16);
	}
	memcpy(base, text, length);
	base[length] = 0;
	key.name = base;
	found = bsearch(&pointer, names->by_name, names->count, sizeof(piece *), by_name);
	if (!found)
		return 0;
	*place = (*found)->place + offset;
	return 1;
}

static void music_name_of(void *host, uint32_t place, char *text, size_t size)
{
	const music_names *names = host;
	size_t low = 0, high = names->count;

	while (low < high)
	{
		const size_t middle = (low + high) / 2;

		if (names->by_place[middle]->place <= place)
			low = middle + 1;
		else
			high = middle;
	}
	if (low && place < names->by_place[low - 1]->place + names->by_place[low - 1]->length)
	{
		const piece *found = names->by_place[low - 1];

		if (found->place == place)
			snprintf(text, size, "%s", found->name);
		else
			snprintf(text, size, "%s+0x%X", found->name, (unsigned)(place - found->place));
	}
	else
		snprintf(text, size, "%05X", (unsigned)place);
}

/* The music from the songs' MIDI files: every byte of the music pieces, none outside them */
static int read_music(const char *folder, layout *pieces, const game_assets_memory *into)
{
	const piece *lengths_piece = piece_named(pieces, "note_lengths");
	const piece *transpositions_piece = piece_named(pieces, "music_pcm_transpositions");
	music_names names = { NULL, NULL, 0 };
	music_places places;
	uint32_t *lengths = NULL;
	int32_t *transpositions = NULL;
	uint8_t *image = calloc(MUSIC_SPACE, 1), *given = calloc(MUSIC_SPACE, 1), *inside = calloc(MUSIC_SPACE, 1);
	char path[1024];
	const char *problem;
	int ok = 1;

	if (!image || !given || !inside)
		ok = fail("no memory for the music");
	else if (!lengths_piece || !lengths_piece->data || !transpositions_piece || !transpositions_piece->data)
		ok = fail("sound_data: no file gives note_lengths or music_pcm_transpositions");
	if (ok)
	{
		names.by_name = malloc((pieces->count + 1) * sizeof(piece *));
		names.by_place = malloc((pieces->count + 1) * sizeof(piece *));
		lengths = malloc((lengths_piece->size / 2 + 1) * sizeof(*lengths));
		transpositions = malloc((transpositions_piece->size / 2 + 1) * sizeof(*transpositions));
		if (!names.by_name || !names.by_place || !lengths || !transpositions)
			ok = fail("no memory for the music");
	}
	if (ok)
	{
		for (size_t index = 0; index < pieces->count; index++)
			if (!strcmp(pieces->by_place[index]->family, MUSIC_FAMILY))
			{
				names.by_place[names.count] = pieces->by_place[index];
				names.by_name[names.count++] = pieces->by_place[index];
			}
		qsort(names.by_name, names.count, sizeof(piece *), by_name);
		for (size_t index = 0; index < lengths_piece->size / 2; index++)
			lengths[index] = 0x10000u - (uint32_t)(lengths_piece->data[2 * index] | lengths_piece->data[2 * index + 1] << 8);
		for (size_t index = 0; index < transpositions_piece->size / 2; index++)
			transpositions[index] = (int16_t)(transpositions_piece->data[2 * index]
				| transpositions_piece->data[2 * index + 1] << 8);
		places.place_of = music_place_of;
		places.name_of = music_name_of;
		places.host = &names;
		places.lengths = lengths;
		places.length_count = lengths_piece->size / 2;
		places.transpositions = transpositions;
		places.transposition_count = transpositions_piece->size / 2;
		snprintf(path, sizeof(path), "%s/sound_data/music", folder);
		if ((problem = music_read(path, &places, image, given, &g_music)) != NULL)
			ok = fail("sound_data/music: %s", problem);
	}
	for (size_t index = 0; index < names.count && ok; index++)
	{
		const piece *each = names.by_place[index];
		uint32_t missing = 0, first = 0;

		if (each->place > MUSIC_SPACE || each->length > MUSIC_SPACE - each->place)
		{
			ok = fail("sound_data: %s is past the sound region", each->name);
			break;
		}
		for (uint32_t at = each->place; at < each->place + each->length; at++)
		{
			inside[at] = 1;
			if (!given[at] && missing++ == 0)
				first = at;
		}
		if (missing)
		{
			char name[256];

			music_name_of(&names, first, name, sizeof(name));
			ok = fail("sound data: no MIDI file gives %s (%u bytes of %s)", name, (unsigned)missing, each->name);
		}
		else
			ok = keep(&g_kept_sound, each->name, each->place, image + each->place, each->length)
				&& give(into, GAME_ASSETS_SOUND, each->place, image + each->place, each->length);
	}
	for (uint32_t at = 0; at < MUSIC_SPACE && ok; at++)
		if (given[at] && !inside[at])
			ok = fail("sound data: the MIDI files give bytes outside the music, the first at %05X", (unsigned)at);
	free(names.by_name);
	free(names.by_place);
	free(lengths);
	free(transpositions);
	free(image);
	free(given);
	free(inside);
	return ok;
}

static int read_sound_data(const char *folder, const game_assets_memory *into)
{
	layout pieces;
	int ok = read_layout(folder, "sound_data", &pieces, NULL)
		&& read_sections(folder, "sound_data", &pieces, (void *)into, sound_line, sound_section)
		&& read_music(folder, &pieces, into) && number_songs();

	if (ok && !g_sample_count)
		ok = fail("sound_data: no file gives the samples (sample NAME PITCH)");
	free_layout(&pieces);
	return ok;
}

/* ---- the factory settings: eeprom.txt, u8 lines in hex ('#' a comment) ---- */

static uint8_t g_factory_settings[GAME_EEPROM_SIZE];

const uint8_t *game_assets_factory_settings(void)
{
	return g_factory_settings;
}

static int read_eeprom(const char *folder, const game_assets_memory *into)
{
	char *text = read_asset(folder, "eeprom.txt"), *cursor = text, *line;
	uint8_t data[GAME_EEPROM_SIZE];
	size_t count = 0;
	int ok = text != NULL;

	while (ok && (line = next_line(&cursor)) != NULL)
	{
		char *comment = strchr(line, '#'), *at = line, *kind, *item;

		if (comment)
			*comment = 0;
		if (!(kind = next_token(&at)))
			continue;
		if (strcmp(kind, "u8"))
			ok = fail("eeprom.txt: a line no format reads: %s", kind);
		while (ok && (item = next_token(&at)) != NULL)
		{
			uint32_t value;

			if (count >= GAME_EEPROM_SIZE || !hex_number(item, &value) || value > 0xFFu)
				ok = fail("eeprom.txt: %s is no byte of the EEPROM's %d", item, GAME_EEPROM_SIZE);
			else
				data[count++] = (uint8_t)value;
		}
	}
	free(text);
	if (ok && count != GAME_EEPROM_SIZE)
		ok = fail("eeprom.txt gives %u bytes, the EEPROM has %d", (unsigned)count, GAME_EEPROM_SIZE);
	if (ok)
		memcpy(g_factory_settings, data, count);
	return ok && give(into, GAME_ASSETS_EEPROM, 0, data, count);
}

/* ---- all of them ---- */

const char *game_assets_load_into(const char *folder, const game_assets_memory into[GAME_ASSETS_REGIONS])
{
	g_problem[0] = 0;
	for (int region = 0; into && region < GAME_ASSETS_REGIONS; region++)
	{
		if (into[region].memory)
			memset(into[region].memory, 0, REGIONS[region].size);
		if (into[region].given)
			memset(into[region].given, 0, REGIONS[region].size);
	}
	pictures_forget();
	forget_data();
	forget_kept(&g_kept_sound);
	forget_songs();
	forget_sound();
	if (!read_sheets(folder, "tiles", GAME_ASSETS_TILES, 8, TILE_COLUMNS, TILE_BYTES, into)
		|| !read_sheets(folder, "sprites", GAME_ASSETS_SPRITES, 16, SPRITE_COLUMNS, SPRITE_BYTES, into)
		|| !read_samples(folder, into) || !read_program_data(folder) || !read_sound_data(folder, into)
		|| !read_eeprom(folder, into) || !order_kept(&g_kept_sound, "sound_data"))
		return g_problem[0] ? g_problem : "the assets do not load";
	return NULL;
}

const char *game_assets_load(const char *folder)
{
	return game_assets_load_into(folder, NULL);
}
