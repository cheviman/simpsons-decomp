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
	ram.game_text_colour = colour;
	uint8_t text_entry_offset = (text_number << 1) & 0x7F;
	const uint8_t *text = game_texts[text_entry_offset / 2];
	if (text_number & 0x80)
	{
		erase_text(text);
		return;
	}
	print_text(text, ram.game_text_colour);
}

/* Prints text in the given colour: a screen place, then characters, one tile each; '/' starts a new
   place and a hash ends it. */
void print_text(const uint8_t *text, uint8_t colour)
{
	for (;;)
	{
		uint16_t place = data_word(text);

		text += 2;
		for (;;)
		{
			uint8_t character = *text;

			text++;
			if (character == '#')
				return;
			if (character == '/')
				break;
			draw_tile(place, character - '0', colour);
			place++;
		}
	}
	unreachable();
}

/* Blanks the tiles of a text where print_text put it. */
void erase_text(const uint8_t *text)
{
	for (;;)
	{
		uint16_t place = data_word(text);

		text += 2;
		for (;;)
		{
			uint8_t character = *text;

			text++;
			if (character == '#')
				return;
			if (character == '/')
				break;
			erase_tile(place);
			place++;
		}
	}
	unreachable();
}

/* Prints A as two hex digits at the tile X in colour B. */
void print_hex_byte(uint16_t place, uint8_t printed_byte, uint8_t colour)
{
	draw_tile(place, hex_digit_tiles[printed_byte >> 4], colour);
	place++;
	draw_tile(place, hex_digit_tiles[printed_byte & 0xF], colour);
}
