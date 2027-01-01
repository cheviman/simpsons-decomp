/**
 *    Name:        video/clear.c
 *    Description: clearing the three tile layers and the sprites
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    31-12-2026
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

/* Clears layer A: its tiles blank (16) and its colours 0. */
void clear_layer_a(void)
{
	erase_layer(LAYER_A);
}

/* Clears layer B: its tiles blank (16) and its colours 0. */
void clear_layer_b(void)
{
	erase_layer(LAYER_B);
}

/* Clears the text layer's 36 visible columns of its 32 rows and fills the two columns at each side with
   a border tile. */
void clear_text_layer(void)
{
	erase_cells(LAYER_TEXT, 14, 0, 36, LAYER_ROWS);
	fill_cells(LAYER_TEXT, 12, 0, 2, LAYER_ROWS, 0x3F, 0);
	fill_cells(LAYER_TEXT, 50, 0, 2, LAYER_ROWS, 0x3F, 0);
	game.nobody.x = 0;
	game.nobody.x_fraction = 0;
	game.nobody.x_speed = 0;
	game.nobody.y = 0;
	game.nobody.y_fraction = 0;
	game.nobody.y_speed = 0;
	game.nobody.z = 0;
	game.nobody.z_fraction = 0;
	game.nobody.z_speed = 0;
}

/* Clears all the sprites. */
void clear_sprites(void)
{
	for (uint16_t number = 0; number < SCREEN_SPRITES; number++)
		clear_sprite(&game.sprites[number]);
}
