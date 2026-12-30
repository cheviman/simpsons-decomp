/**
 *    Name:        screen.h
 *    Description: the game's screen: what it shows (three layers of tiles, up to 256 sprites, 2048 colours) and the
 *                 drawing of it
 *    Version:     0.1.0
 *    Created:     30-12-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The game says what is on its screen in the screen's own terms: a tile at a cell, a layer's scroll, a sprite's
 *    picture, size and place, a colour. struct screen holds it as plain values, in the computer's order, and
 *    screen_draw makes the picture from it and from nothing else: there is no video chip, no register and no video
 *    memory here. The picture is the arcade's, pixel for pixel (docs/native_video.md).
 */
#ifndef GAME_SCREEN_H
#define GAME_SCREEN_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define SCREEN_WIDTH        320
#define SCREEN_HEIGHT       224

/* A layer is a map of 64 x 32 tiles of 8 x 8 pixels, which goes round */
#define LAYER_COLUMNS       64
#define LAYER_ROWS          32
#define LAYER_TILES         (LAYER_COLUMNS * LAYER_ROWS)
#define LAYER_LINES         (LAYER_ROWS * 8)

#define SCREEN_COLOURS      2048
#define SCREEN_SPRITES      256

enum screen_layer
{
	LAYER_TEXT,                 /* it does not scroll */
	LAYER_A,
	LAYER_B,
	LAYERS
};

struct screen_layer_state
{
	uint8_t tile[LAYER_TILES];      /* a tile's number, its low 8 bits */
	uint8_t colour[LAYER_TILES];    /* the rest of it: bits 0-1 and 4-5 more of the number, bits 2-3 which of the
	                                   screen's tile pages, bits 6-7 the colours */
	uint16_t scroll_x, scroll_y;    /* (layer A's x is line_scroll's) */
	uint8_t depth;                  /* the smaller, the nearer: a sprite is over the layers of a greater one */
	uint8_t colours;                /* the first of its colours, in palettes of 16 */
};

/* A sprite: a picture of 1 to 8 by 1 to 8 cells of 16 x 16 pixels, about its centre */
struct screen_sprite
{
	uint16_t picture;               /* its first cell */
	int16_t x, y;                   /* 0-1023 */
	uint16_t zoom_x, zoom_y;        /* 0x40 its size, 0x80 half of it */
	uint8_t columns, rows;          /* cells */
	uint8_t order;                  /* among the sprites: the greater ones over the others */
	uint8_t depth;                  /* against the layers' */
	uint8_t colours;                /* its colours, a palette of 16 */
	bool flip_x, flip_y;
	bool mirror_x, mirror_y;        /* half of it, and the same turned round */
	bool shadow;                    /* its last colour darkens what is under it */
};

struct screen
{
	struct screen_layer_state layer[LAYERS];
	uint16_t line_scroll[LAYER_LINES];    /* layer A's x scroll: the first line's for all of it, or each line's */
	bool scroll_by_lines;
	uint8_t tile_page[4];                 /* the tile pages a tile's colour picks from: bits 10-11 (bits 0-1) and
	                                         14-15 (bits 2-3) of the tile's whole number */
	bool flipped;                         /* the layers turned round */
	bool sprites_flipped;
	int16_t sprites_x, sprites_y;         /* where the sprites' 0, 0 is */
	uint8_t background_colours;           /* the palette whose first colour is behind everything, in palettes of 512 */
	uint8_t sprite_colours;               /* the first of the sprites' colours, in palettes of 16 */
	uint16_t colour[SCREEN_COLOURS];      /* blue, green, red, 5 bits each from the top */
	struct screen_sprite sprite[SCREEN_SPRITES];
	int sprites;                          /* how many it shows */
};

/* The picture: 0x00RRGGBB */
struct picture
{
	uint32_t pixels[SCREEN_WIDTH * SCREEN_HEIGHT];
};

/* Draws the screen, with the tiles and the sprites' cells of the assets (game/data.h) */
void screen_draw(const struct screen *screen, struct picture *picture);

/* A sprite as the game writes it, its eight words (struct sprite_entry), put among the ones the screen shows; one that is
   off (or has no order yet) is not */
void screen_take_sprite(struct screen *screen, const uint16_t words[8]);

/* The colours of the layers, the sprites and the background, from the game's two bytes of them: which palettes the
   background (bits 0-1), the sprites (2-3) and the text (4-5) have; and layers A (0-2) and B (3-5) */
void screen_choose_colours(struct screen *screen, uint8_t background_sprites_text, uint8_t layers);

/* FNV-1a over the picture's pixels, red, green and blue */
uint64_t picture_hash(const struct picture *picture);

#ifdef __cplusplus
}
#endif

#endif
