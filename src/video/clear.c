/**
 *    Name:        video/clear.c
 *    Description: clearing the three tile layers and the sprites
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Clears the three tile layers. */
void clear_tile_layers(void)
{
	clear_layer_a();
	clear_layer_b();
	clear_text_layer();
}

/* Clears layer A: its tiles blank (10) and its colours 0. */
void clear_layer_a(void)
{
	erase_tiles(LAYER_A_AT(0, 0), LAYER_TILES);
}

/* Clears layer B: its tiles blank (10) and its colours 0. */
void clear_layer_b(void)
{
	erase_tiles(LAYER_B_AT(0, 0), LAYER_TILES);
}

/* Clears the text layer's 36 visible columns of its 32 rows and fills the two columns at each side with
   a border tile. */
void clear_text_layer(void)
{
	for (uint8_t row = 0; row < LAYER_ROWS; row++)
		erase_tiles(TEXT_AT(14, row), 36);
	for (uint8_t row = 0; row < LAYER_ROWS; row++)
	{
		repeat_tile(TEXT_AT(12, row), 0x3F, 0, 2);
		repeat_tile(TEXT_AT(50, row), 0x3F, 0, 2);
	}
}

/* Clears all the sprites. */
void clear_sprites(void)
{
	struct sprite_entry *sprite = SPRITE_ENTRY(MEMORY_SPRITES);

	for (uint16_t sprites_left = MEMORY_SPRITES_SIZE / sizeof(*sprite); sprites_left != 0; sprites_left--)
	{
		memset(sprite, 0, sizeof(*sprite));
		sprite = AFTER(sprite, 1);
	}
}
