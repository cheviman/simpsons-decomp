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

/* Prints a digit at a tile, a blank for a 0, and gives the tile after it. */
static uint16_t print_bcd_digit(uint16_t place, uint8_t digit)
{
	if (digit == 0)
		digit = BLANK_TILE;
	draw_tile(place, digit, 0);
	place++;
	return place;
}

/* Prints a two-digit decimal byte as two tiles at place in the given colour, with a blank for a leading
   zero. */
void print_bcd_byte(uint16_t place, uint8_t bcd_byte)
{
	draw_tile(print_bcd_digit(place, bcd_byte >> 4), bcd_byte & 0xF, 0);
}

/* Prints a four-digit decimal word as tiles at place, with blanks for the leading zeros. */
void print_bcd_word(uint16_t place, uint16_t value)
{
	uint8_t high_byte = value >> 8;

	place = print_bcd_digit(print_bcd_digit(place, high_byte >> 4), high_byte & 0xF);
	uint8_t low_byte = value;
	uint8_t digit = low_byte >> 4;
	if (digit == 0 && high_byte == 0)
		digit = BLANK_TILE;
	draw_tile(place, digit, 0);
	place++;
	draw_tile(place, low_byte & 0xF, 0);
}

/* Prints text in characters of 2 by 2 tiles, in colour plus 2: the text gives its screen place, '/'
   starts a new place and a hash ends it. */
void print_big_text(const uint8_t *text, uint8_t colour)
{
	colour += 2;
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
			character = (character - 0x30u) << 2;
			draw_tile(place, character, colour);
			character++;
			draw_tile(place + 1, character, colour);
			character++;
			draw_tile(place + LAYER_COLUMNS, character, colour);
			draw_tile(place + LAYER_COLUMNS + 1, character + 1, colour);
			place += 2;
		}
	}
}

/* Blanks a text that print_big_text printed, 2 x 2 tiles a character. */
void erase_big_text(const uint8_t *text)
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
			erase_tile(place + 1);
			erase_tile(place + LAYER_COLUMNS);
			erase_tile(place + LAYER_COLUMNS + 1);
			place += 2;
		}
	}
}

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
