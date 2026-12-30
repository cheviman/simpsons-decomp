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
	uint16_t place = 0, words_left = 0;

	place = LAYER_A_AT(0, 0);
	words_left = LAYER_TILES / 2u;
	do
	{
		put_two_tiles(place, 0x1010u);
		put_two_tile_colours(place, 0u);
		place += 2u;
		words_left--;
	} while (words_left != 0u);
}

/* Clears layer B: its tiles blank (10) and its colours 0. */
void clear_layer_b(void)
{
	uint16_t place = 0, words_left = 0;

	place = LAYER_B_AT(0, 0);
	words_left = LAYER_TILES / 2u;
	do
	{
		put_two_tiles(place, 0x1010u);
		put_two_tile_colours(place, 0u);
		place += 2u;
		words_left--;
	} while (words_left != 0u);
}

/* Clears the text layer's 36 visible columns of its 32 rows and fills the two columns at each side with
   a border tile. */
void clear_text_layer(void)
{
	uint16_t place = 0;
	uint8_t rows_to_go = 0, row_words_to_go = 0;
	uint16_t row_place = 0;

	place = TEXT_AT(14, 0);
	for (rows_to_go = 0x20u; rows_to_go != 0u; rows_to_go--)
	{
		row_place = place;
		for (row_words_to_go = 0x12u; row_words_to_go != 0u; row_words_to_go--)
		{
			put_two_tile_colours(place, 0u);
			put_two_tiles(place, 0x1010u);
			place += 2u;
		}
		place = row_place + LAYER_COLUMNS;
	}
	place = TEXT_AT(12, 0);
	for (rows_to_go = 0x20u; rows_to_go != 0u; rows_to_go--)
	{
		put_two_tiles(place, 0x3F3Fu);
		put_two_tiles(place + 0x26u, 0x3F3Fu);
		put_two_tile_colours(place, 0u);
		put_two_tile_colours(place + 0x26u, 0u);
		place += LAYER_COLUMNS;
	}
}

/* Clears all the sprites. */
void clear_sprites(void)
{
	uint8_t words_left = 0;
	uint16_t bytes_left = 0, place = 0;

	place = MEMORY_SPRITES;
	bytes_left = MEMORY_SPRITES_SIZE;
	do
	{
		for (words_left = 8u; words_left != 0u; words_left--)
		{
			put_sprite_word(place, 0u);
			place += 2u;
		}
		bytes_left -= 0x10u;
	} while (bytes_left != 0u);
}
