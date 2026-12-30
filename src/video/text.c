/**
 *    Name:        video/text.c
 *    Description: the text printers: the game's texts, texts at an address, hex digits
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Prints one of the game's texts (INSERT COIN, the copyright, the RAM ROM CHECK's...) in the given
   colour, or erases it when the text number's high flag is set. */
void print_game_text(uint8_t colour, uint8_t text_number)
{
	uint8_t colour_byte = 0, text_offset = 0, saved_window_bank = 0, text_entry_offset = 0;
	const uint8_t *text = NULL;

	ram.game_text_colour = colour;
	saved_window_bank = ram.window_bank;
	colour_byte = ram.game_text_colour;
	text_offset = text_number << 1;
	if ((text_number & 0x80u) != 0u)
	{
		text_entry_offset = text_offset & 0x7Fu;
		ram.window_bank = SCENES_DATA;
		text = game_texts[text_entry_offset / 2];
		erase_text(text);
		ram.window_bank = saved_window_bank;
		return;
	}
	text_entry_offset = text_offset & 0x7Fu;
	ram.window_bank = SCENES_DATA;
	text = game_texts[text_entry_offset / 2];
	print_text(text, colour_byte);
	ram.window_bank = saved_window_bank;
}

/* Prints text in the given colour: a screen place, then characters, one tile each; '/' starts a new
   place and a hash ends it. */
void print_text(const uint8_t *text, uint8_t colour)
{
	uint8_t character = 0;
	uint16_t place = 0;

	for (;;)
	{
		place = data_word(text);
		text += 2;
		for (;;)
		{
			character = *text;
			text++;
			if (character == 0x23u)
				return;
			if (character == 0x2Fu)
				break;
			put_tile_colour(place, colour);
			put_tile(place, character - 0x30u);
			place++;
		}
	}
	unreachable();
}

/* Blanks the tiles of a text where print_text put it. */
void erase_text(const uint8_t *text)
{
	uint8_t character = 0;
	uint16_t place = 0;

	for (;;)
	{
		place = data_word(text);
		text += 2;
		for (;;)
		{
			character = *text;
			text++;
			if (character == 0x23u)
				return;
			if (character == 0x2Fu)
				break;
			put_tile_colour(place, 0u);
			put_tile(place, 0x10u);
			place++;
		}
	}
	unreachable();
}

/* Prints A as two hex digits at the tile X in colour B. */
void print_hex_byte(uint16_t place, uint8_t printed_byte, uint8_t colour)
{
	put_tile_colour(place, colour);
	put_tile(place, hex_digit_tiles[printed_byte >> 4]);
	place++;
	put_tile_colour(place, colour);
	put_tile(place, hex_digit_tiles[printed_byte & 0xFu]);
}
