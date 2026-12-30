/**
 *    Name:        screen.c
 *    Description: the drawing of the game's screen: three layers of tiles, the sprites, the colours
 *    Version:     0.1.0
 *    Created:     30-12-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    How the picture is made: the background's colour; the three layers from the farthest to the nearest, each without
 *    the first of its sixteen colours, every pixel remembering which layers cover it; then the sprites, the nearest
 *    first: a sprite's pixel is not drawn where a nearer sprite was, nor over the layers its depth puts it behind. A
 *    sprite is 1 to 8 by 1 to 8 cells of 16 x 16 pixels about its centre, zoomed, turned round or mirrored; the last of
 *    its colours darkens what is under it when it casts a shadow. At the end the 2048 colours, and the darkened ones,
 *    become the picture's.
 *
 *    The picture is the one the arcade shows, pixel for pixel: the rounding of a sprite's zoom, the order of the sprites
 *    that share one and what goes over what are those of its chips as MAME 0.289 has them (konami/simpsons.cpp,
 *    k052109.cpp, k053246_k053247_k055673.cpp and k053251.cpp; MAME's terms are in
 *    tools/core/konami/reference/mame/LICENSE). runtime/src/board_video.c draws the reference board's state with this
 *    file, for kref --video-check to compare with MAME's frames.
 *
 *    A row of a tile or of a cell is taken whole, its colours a nibble each, and an empty one is passed at once: the
 *    slow computers draw this too.
 */
#include "game/screen.h"

#include "game/data.h"

#include <string.h>

/* The sprites and the layers count their lines from 16 above the picture */
#define TOP             16
#define BOTTOM          (TOP + SCREEN_HEIGHT - 1)
#define RIGHT           (SCREEN_WIDTH - 1)
#define MAP_WIDTH       (LAYER_COLUMNS * 8)
#define MAP_HEIGHT      (LAYER_ROWS * 8)
#define TILES           (GAME_TILES_SIZE / 32)
#define CELLS           (GAME_SPRITES_SIZE / 128)
#define PALETTES        (SCREEN_COLOURS / 16)
#define DARKENED        SCREEN_COLOURS  /* a colour's number plus this is the colour darkened */

/* What a pixel remembers: the layers that cover it (1 the farthest, 2, 4 the nearest), or that a sprite has it; and
   that it is darkened */
#define COVERED         0x1F
#define SPRITE_THERE    31
#define SHADED          0x80

static uint16_t g_pixels[SCREEN_HEIGHT][SCREEN_WIDTH];
static uint8_t g_covered[SCREEN_HEIGHT][SCREEN_WIDTH];

/* Where the layers' first column is on their maps, to the right of the scroll */
static const int k_left[LAYERS] = { 96, 90, 90 };

/* A byte with its bits apart, a nibble each: bit 7 (the leftmost pixel) in the first */
#define SPREAD_BIT(byte, column)    ((uint32_t)(((byte) >> (7 - (column))) & 1) << (4 * (column)))
#define SPREAD(byte)                (SPREAD_BIT(byte, 0) | SPREAD_BIT(byte, 1) | SPREAD_BIT(byte, 2) | SPREAD_BIT(byte, 3) \
	| SPREAD_BIT(byte, 4) | SPREAD_BIT(byte, 5) | SPREAD_BIT(byte, 6) | SPREAD_BIT(byte, 7))
#define SPREAD_4(byte)              SPREAD(byte), SPREAD((byte) + 1), SPREAD((byte) + 2), SPREAD((byte) + 3)
#define SPREAD_16(byte)             SPREAD_4(byte), SPREAD_4((byte) + 4), SPREAD_4((byte) + 8), SPREAD_4((byte) + 12)
#define SPREAD_64(byte)             SPREAD_16(byte), SPREAD_16((byte) + 16), SPREAD_16((byte) + 32), SPREAD_16((byte) + 48)
static const uint32_t k_spread[256] = { SPREAD_64(0), SPREAD_64(64), SPREAD_64(128), SPREAD_64(192) };

/* ---- the layers ---- */

/* The eight colours of a row of a tile (four bytes a row, a bit of each colour in each), column c's in bits 4c on */
static inline uint32_t tile_row(int tile, int row)
{
	const uint8_t *data = &game_tiles[(size_t)tile * 32u + (size_t)row * 4u];

	if (!(data[0] | data[1] | data[2] | data[3]))
		return 0;    /* (an empty row, as most of a layer over the others are) */
	return k_spread[data[0]] | k_spread[data[1]] << 1 | k_spread[data[2]] << 2 | k_spread[data[3]] << 3;
}

/* The number, among all the tiles of the assets, of the one a layer has at a cell */
static inline int whole_tile(const struct screen *screen, const struct screen_layer_state *layer, int cell)
{
	const int colour = layer->colour[cell], page = screen->tile_page[(colour >> 2) & 3];

	return (layer->tile[cell] | (colour & 0x33) << 8 | (page & 3) << 10 | (page >> 2) << 14) % TILES;
}

/* 'run' pixels of a row of a tile from its column 'column' on, to the right or, when flipped, to the left */
static inline void draw_tile_run(uint16_t *pixels, uint8_t *covered, int run, uint32_t row, int column, int step,
	int first_colour, uint8_t mark)
{
	for (int index = 0; index < run; index++, column += step)
	{
		const unsigned colour = (row >> (4 * column)) & 15;

		if (colour)
		{
			pixels[index] = (uint16_t)(first_colour + (int)colour);
			covered[index] |= mark;
		}
	}
}

/* A layer over what is drawn, its pixels marked 'mark'. The screen flipped is the screen turned round: its pixel at x, y
   is the one at the opposite side */
static void draw_layer(const struct screen *screen, int number, uint8_t mark)
{
	const struct screen_layer_state *layer = &screen->layer[number];
	const bool by_lines = number == LAYER_A && screen->scroll_by_lines, flipped = screen->flipped;
	const int step = flipped ? -1 : 1;
	int lines;

	for (int y = TOP; y <= BOTTOM; y += lines)
	{
		const int line = flipped ? LAYER_LINES - 1 - y : y;
		const int scroll_x = number == LAYER_A ? screen->line_scroll[by_lines ? line : 0] : layer->scroll_x;
		const int map_y = (line + layer->scroll_y) & (MAP_HEIGHT - 1);
		int map_x = ((flipped ? RIGHT : 0) + k_left[number] + scroll_x) & (MAP_WIDTH - 1);
		int run;

		/* (the lines of the same row of tiles together, while they scroll together) */
		lines = by_lines ? 1 : flipped ? (map_y & 7) + 1 : 8 - (map_y & 7);
		if (lines > BOTTOM - y + 1)
			lines = BOTTOM - y + 1;
		for (int x = 0; x <= RIGHT; x += run, map_x = (map_x + step * run) & (MAP_WIDTH - 1))
		{
			const int cell = (map_y >> 3) * LAYER_COLUMNS + (map_x >> 3);
			const int tile = whole_tile(screen, layer, cell);
			const int first_colour = 16 * ((layer->colours + (layer->colour[cell] >> 6)) % PALETTES);

			run = flipped ? (map_x & 7) + 1 : 8 - (map_x & 7);
			if (run > RIGHT - x + 1)
				run = RIGHT - x + 1;
			for (int index = 0; index < lines; index++)
			{
				const uint32_t row = tile_row(tile, (map_y + step * index) & 7);

				if (row)
					draw_tile_run(&g_pixels[y - TOP + index][x], &g_covered[y - TOP + index][x], run, row, map_x & 7, step,
						first_colour, mark);
			}
		}
	}
}

/* ---- the sprites ---- */

/* The sixteen colours of a row of a cell (two pixels a byte, the left one its high nibble, the bytes of each word
   the other way round), column c's in bits 4c on */
static uint64_t cell_row(int cell, int y)
{
	const uint8_t *data = &game_sprites[(size_t)cell * 128u + (size_t)y * 8u];
	uint64_t row = 0;

	for (int byte = 0; byte < 8; byte++)
		row |= (uint64_t)data[byte ^ 1] << (8 * byte);
	return (row & 0x0F0F0F0F0F0F0F0Full) << 4 | ((row >> 4) & 0x0F0F0F0F0F0F0F0Full);
}

/* How a sprite's pixels go over what is there */
struct sprite_look
{
	int first_colour;
	uint32_t behind;        /* a bit for each value of COVERED it does not go over */
	bool shadow;
};

static inline void draw_sprite_pixel(uint16_t *pixel, uint8_t *covered, int colour, const struct sprite_look *look)
{
	const uint8_t under = *covered;
	const bool over = ((look->behind >> (under & COVERED)) & 1u) == 0;

	if (colour != 15 || !look->shadow)
	{
		if (over)
			*pixel = (uint16_t)(look->first_colour + colour);
		*covered = SPRITE_THERE;    /* (hidden or not: what is farther does not show there) */
	}
	else if (!(under & SHADED) && over)
	{
		if (*pixel < DARKENED)
			*pixel = (uint16_t)(*pixel + DARKENED);
		*covered = (uint8_t)(under | SHADED);
	}
}

/* A stretch of the sixteen pixels of a cell, across or down, on the screen's 'low' to 'high': where it starts and ends
   there, and the cell's pixel at the start and what it moves by, in 65536ths */
struct cell_span
{
	int first, last;
	int32_t from, step;
};

static bool span_of(struct cell_span *span, int at, int size, bool flip, int low, int high)
{
	if (size < 1)
		return false;
	span->first = at;
	span->last = at + size - 1;
	if (span->first > high || span->last < low)
		return false;
	span->step = (16 << 16) / size;
	span->from = 0;
	if (span->first < low)
	{
		span->from = (low - span->first) * span->step;
		span->first = low;
	}
	if (span->last > high)
		span->last = high;
	if (flip)
	{
		span->from = (size - 1) * span->step - span->from;
		span->step = -span->step;
	}
	return true;
}

/* A cell, 'width' by 'height' pixels on the screen */
static void draw_cell(int cell, bool flip_x, bool flip_y, int left, int top, int width, int height,
	const struct sprite_look *look)
{
	struct cell_span across, down;

	if (!span_of(&across, left, width, flip_x, 0, RIGHT) || !span_of(&down, top, height, flip_y, TOP, BOTTOM))
		return;
	cell %= CELLS;
	for (int y = down.first; y <= down.last; y++, down.from += down.step)
	{
		const uint64_t row = cell_row(cell, down.from >> 16);
		uint16_t *pixels = g_pixels[y - TOP];
		uint8_t *covered = g_covered[y - TOP];
		int32_t from = across.from;

		if (!row)
			continue;
		for (int x = across.first; x <= across.last; x++, from += across.step)
		{
			const int colour = (int)(row >> (4 * (from >> 16))) & 15;

			if (colour)
				draw_sprite_pixel(&pixels[x], &covered[x], colour, look);
		}
	}
}

/* Which of a sprite's columns, or rows, is drawn at its place 'at' of 'count', and whether it is turned round */
static int cell_at(int at, int count, bool flip, bool turned_half, bool mirror, bool *turned)
{
	*turned = mirror ? turned_half : flip;
	return *turned ? count - 1 - at : at;
}

static int scaled(int zoom, int cells)
{
	return (zoom * cells + (1 << 11)) >> 12;
}

static void draw_sprite(const struct screen *screen, const struct screen_sprite *sprite, uint32_t behind)
{
	/* (the cells of a picture are numbered by halving: the bits of the column in 0, 2 and 4, the row's in 1, 3 and 5) */
	static const uint8_t k_column[8] = { 0, 1, 4, 5, 16, 17, 20, 21 };
	static const uint8_t k_row[8] = { 0, 2, 8, 10, 32, 34, 40, 42 };
	const int picture = sprite->picture;
	const int first_column = (picture & 1) | (picture >> 1 & 2) | (picture >> 2 & 4);
	const int first_row = (picture >> 1 & 1) | (picture >> 2 & 2) | (picture >> 3 & 4);
	const int zoom_x = sprite->zoom_x ? (0x400000 + (sprite->zoom_x >> 1)) / sprite->zoom_x : 0x800000;
	const int zoom_y = sprite->zoom_y ? (0x400000 + (sprite->zoom_y >> 1)) / sprite->zoom_y : 0x800000;
	const struct sprite_look look = { 16 * ((screen->sprite_colours + sprite->colours) % PALETTES),
		behind | 1u << SPRITE_THERE, sprite->shadow };
	const bool flip_x = sprite->flip_x != screen->sprites_flipped, flip_y = sprite->flip_y !=
		(screen->sprites_flipped && !sprite->mirror_y);
	int x = screen->sprites_flipped ? -sprite->x : sprite->x, y = screen->sprites_flipped ? sprite->y : -sprite->y;

	/* the places go round every 1024 */
	x = (x - screen->sprites_x) & 1023;
	y = (y - screen->sprites_y) & 1023;
	if (x >= 640)
		x -= 1024;
	if (y >= 512)
		y -= 1024;
	x -= 43 + ((zoom_x * sprite->columns) >> 13);
	y -= 23 + ((zoom_y * sprite->rows) >> 13);

	for (int row = 0; row < sprite->rows; row++)
	{
		const int top = y + scaled(zoom_y, row), height = y + scaled(zoom_y, row + 1) - top;
		bool turned_y;
		const int row_there = cell_at(row, sprite->rows, flip_y, !flip_y != (2 * row >= sprite->rows), sprite->mirror_y,
			&turned_y);

		for (int column = 0; column < sprite->columns; column++)
		{
			const int left = x + scaled(zoom_x, column), width = x + scaled(zoom_x, column + 1) - left;
			bool turned_x;
			const int column_there = cell_at(column, sprite->columns, flip_x, 2 * column >= sprite->columns,
				sprite->mirror_x, &turned_x);
			const int cell = (picture & ~0x3F) + k_column[(column_there + first_column) & 7]
				+ k_row[(row_there + first_row) & 7];

			draw_cell(cell, turned_x, turned_y, left, top, width, height, &look);
			/* (the shadows: a mirrored sprite one cell high is drawn again upside down) */
			if (sprite->mirror_y && sprite->rows == 1)
				draw_cell(cell, turned_x, !turned_y, left, top, width, height, &look);
		}
	}
}

/* The sprites, by their order, the nearest first. Those that share an order go as the arcade puts them */
static void draw_sprites(const struct screen *screen, const int depth[LAYERS])
{
	int sorted[SCREEN_SPRITES];
	const int count = screen->sprites;

	for (int index = 0; index < count; index++)
		sorted[index] = index;
	for (int index = 0; index < count - 1; index++)
		for (int other = index + 1; other < count; other++)
			if (screen->sprite[sorted[index]].order <= screen->sprite[sorted[other]].order)
			{
				const int swapped = sorted[index];

				sorted[index] = sorted[other];
				sorted[other] = swapped;
			}
	for (int index = count - 1; index >= 0; index--)
	{
		const struct screen_sprite *sprite = &screen->sprite[sorted[index]];
		uint32_t behind = 0;

		if (sprite->depth > depth[2])
			behind |= 0xF0;     /* (where the nearest layer is) */
		if (sprite->depth > depth[1])
			behind |= 0xCC;
		if (sprite->depth > depth[0])
			behind |= 0xAA;     /* (and where the farthest is) */
		draw_sprite(screen, sprite, behind);
	}
}

void screen_take_sprite(struct screen *screen, const uint16_t words[8])
{
	struct screen_sprite *sprite = &screen->sprite[screen->sprites];
	const unsigned form = words[0], look = words[6];

	if (!(form & 0x8000u) || !(form & 0xFFu) || screen->sprites == SCREEN_SPRITES)
		return;
	screen->sprites++;
	sprite->order = (uint8_t)form;
	sprite->columns = (uint8_t)(1u << (form >> 8 & 3u));
	sprite->rows = (uint8_t)(1u << (form >> 10 & 3u));
	sprite->mirror_x = (look & 0x4000u) != 0;
	sprite->mirror_y = (look & 0x8000u) != 0;
	sprite->flip_x = (form & 0x1000u) != 0;
	sprite->flip_y = (form & 0x2000u) != 0;
	sprite->picture = words[1];
	sprite->y = words[2] & 0x3FF;
	sprite->x = words[3] & 0x3FF;
	sprite->zoom_y = words[4] & 0x3FF;
	sprite->zoom_x = form & 0x4000u ? sprite->zoom_y : words[5] & 0x3FF;
	sprite->colours = look & 0x1F;
	sprite->depth = (uint8_t)((look & 0x0F80u) >> 6);
	sprite->shadow = (look & 0x0C00u) != 0;
}

/* ---- the colours ---- */

void screen_choose_colours(struct screen *screen, uint8_t background_sprites_text, uint8_t layers)
{
	screen->background_colours = background_sprites_text & 3;
	screen->sprite_colours = (uint8_t)(32 * (background_sprites_text >> 2 & 3));
	screen->layer[LAYER_TEXT].colours = (uint8_t)(32 * (background_sprites_text >> 4 & 3));
	screen->layer[LAYER_A].colours = (uint8_t)(16 * (layers & 7));
	screen->layer[LAYER_B].colours = (uint8_t)(16 * (layers >> 3 & 7));
}

/* A colour's 5 bits as 8, plain and darkened (0.6 of it) */
static const uint8_t k_plain[32] = { 0, 8, 16, 24, 33, 41, 49, 57, 66, 74, 82, 90, 99, 107, 115, 123, 132, 140, 148, 156,
	165, 173, 181, 189, 198, 206, 214, 222, 231, 239, 247, 255 };
static const uint8_t k_darkened[32] = { 0, 4, 9, 14, 19, 24, 29, 34, 39, 44, 49, 54, 59, 64, 69, 73, 79, 84, 88,
	93, 99, 103, 108, 113, 118, 123, 128, 133, 138, 143, 148, 153 };

static uint32_t mixed(const uint8_t *levels, unsigned colour)
{
	return (uint32_t)levels[colour & 31] << 16 | (uint32_t)levels[colour >> 5 & 31] << 8 | levels[colour >> 10 & 31];
}

/* ---- the picture ---- */

void screen_draw(const struct screen *screen, struct picture *picture)
{
	/* the colours of the last picture, made again only where they changed */
	static uint32_t shown[2 * SCREEN_COLOURS];
	static uint16_t last[SCREEN_COLOURS];
	static bool made;
	int order[LAYERS], depth[LAYERS];

	for (int number = 0; number < LAYERS; number++)
	{
		order[number] = number;
		depth[number] = screen->layer[number].depth;
	}
	/* the farthest first */
	for (int one = 0; one < LAYERS - 1; one++)
		for (int other = one + 1; other < LAYERS; other++)
			if (depth[one] < depth[other])
			{
				const int swapped = depth[one], number = order[one];

				depth[one] = depth[other];
				depth[other] = swapped;
				order[one] = order[other];
				order[other] = number;
			}

	for (int y = 0; y < SCREEN_HEIGHT; y++)
		for (int x = 0; x < SCREEN_WIDTH; x++)
			g_pixels[y][x] = (uint16_t)(512 * screen->background_colours);
	memset(g_covered, 0, sizeof(g_covered));
	for (int at = 0; at < LAYERS; at++)
		draw_layer(screen, order[at], (uint8_t)(1 << at));
	draw_sprites(screen, depth);

	for (int number = 0; number < SCREEN_COLOURS; number++)
		if (!made || last[number] != screen->colour[number])
		{
			last[number] = screen->colour[number];
			shown[number] = mixed(k_plain, last[number]);
			shown[DARKENED + number] = mixed(k_darkened, last[number]);
		}
	made = true;
	for (int y = 0; y < SCREEN_HEIGHT; y++)
	{
		uint32_t *line = &picture->pixels[y * SCREEN_WIDTH];

		for (int x = 0; x < SCREEN_WIDTH; x++)
			line[x] = shown[g_pixels[y][x]];
	}
}

uint64_t picture_hash(const struct picture *picture)
{
	uint64_t hash = 0xcbf29ce484222325ull;

	for (int index = 0; index < SCREEN_WIDTH * SCREEN_HEIGHT; index++)
		for (int shift = 16; shift >= 0; shift -= 8)
			hash = (hash ^ ((picture->pixels[index] >> shift) & 0xFFu)) * 0x100000001b3ull;
	return hash;
}
