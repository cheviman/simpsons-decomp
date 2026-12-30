/**
 *    Name:        video/clear.c
 *    Description: clearing the K052109's three tile layers and the sprite RAM
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Clears the K052109's three layers. */
void clear_tile_layers(void)
{
	uint16_t ignored16 = 0, ignored16_2 = 0;

	clear_layer_a();
	clear_layer_b();
	clear_text_layer(&ignored16, &ignored16_2);
}

/* Clears layer A: its tiles blank (10) and its colours 0. */
void clear_layer_a(void)
{
	uint16_t place = 0, words_left = 0;

	place = 0x800u;
	words_left = 0x400u;
	do
	{
		put_two_tiles(place + 0x2000u, 0x1010u);
		put_two_tile_colours(place + 0x2000u, 0u);
		place += 2u;
		words_left--;
	} while (words_left != 0u);
}

/* Clears layer B: its tiles blank (10) and its colours 0. */
void clear_layer_b(void)
{
	uint16_t place = 0, words_left = 0;

	place = 0x1000u;
	words_left = 0x400u;
	do
	{
		put_two_tiles(place + 0x2000u, 0x1010u);
		put_two_tile_colours(place + 0x2000u, 0u);
		place += 2u;
		words_left--;
	} while (words_left != 0u);
}

/* Clears the text layer's 36 visible columns of its 32 rows and puts tile 3F in the two columns at each
   side of them. */
void clear_text_layer(uint16_t *p_place, uint16_t *p_last_edge_colours)
{
	uint16_t edge = 0, place = 0;
	uint8_t rows_to_go = 0, row_words_to_go = 0;
	uint16_t row_place = 0;

	place = 0x200Eu;
	rows_to_go = 0x20u;
	do
	{
		row_place = place;
		row_words_to_go = 0x12u;
		do
		{
			put_two_tile_colours(place, 0u);
			put_two_tiles(place, 0x1010u);
			place += 2u;
			row_words_to_go--;
		} while (row_words_to_go != 0u);
		place = row_place + 0x40u;
		rows_to_go--;
	} while (rows_to_go != 0u);
	place = 0x200Cu;
	rows_to_go = 0x20u;
	do
	{
		put_two_tiles(place, 0x3F3Fu);
		put_two_tiles(place + 0x26u, 0x3F3Fu);
		edge = 0u;
		put_two_tile_colours(place, edge);
		put_two_tile_colours(place + 0x26u, edge);
		place += 0x40u;
		rows_to_go--;
	} while (rows_to_go != 0u);
	*p_place = place;
	*p_last_edge_colours = edge;
}

/* Clears the sprite RAM (2000-2FFF). */
void clear_sprites(void)
{
	uint8_t control = 0, words_left = 0;
	uint16_t bytes_left = 0, place = 0;

	control = ram.board_control | 2u;
	ram.board_control = control;
	io_write8(board_control_register, control);
	place = 0x2000u;
	bytes_left = 0x1000u;
	do
	{
		words_left = 8u;
		do
		{
			put_sprite_word(place, 0u);
			place += 2u;
			words_left--;
		} while (words_left != 0u);
		bytes_left -= 0x10u;
	} while (bytes_left != 0u);
	control = ram.board_control & ~3u;
	ram.board_control = control;
	io_write8(board_control_register, control);
}
