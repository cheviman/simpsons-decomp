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

/* Prints the game's text number B in colour A, or erases it when B's bit 7 is set (game_texts in bank
   12: INSERT COIN, the copyright, the RAM ROM CHECK's...). */
uint16_t print_game_text(uint16_t text_number)
{
	uint8_t colour_byte = 0, text_offset = 0;
	uint16_t text = 0;
	uint8_t saved_window_bank = 0, text_entry_offset = 0;
	uint8_t text_byte = 0;

	ram.game_text_colour = text_number >> 8;
	saved_window_bank = ram.window_bank;
	colour_byte = ram.game_text_colour;
	text_byte = (uint8_t)text_number;
	text_offset = text_byte << 1;
	if ((int8_t)text_byte < 0)
	{
		text_entry_offset = text_offset & 0x7Fu;
		ram.window_bank = 0x12u;
		select_data_bank(ram.window_bank);
		text = GAME_TEXT_ENTRY(game_texts_address[0] + text_entry_offset);
		text = erase_text(text);
		ram.window_bank = saved_window_bank;
		select_data_bank(ram.window_bank);
		return text;
	}
	text_entry_offset = text_offset & 0x7Fu;
	ram.window_bank = 0x12u;
	select_data_bank(ram.window_bank);
	text = GAME_TEXT_ENTRY(game_texts_address[0] + text_entry_offset);
	text = print_text(text, colour_byte);
	ram.window_bank = saved_window_bank;
	select_data_bank(ram.window_bank);
	return text;
}

/* Prints the text at U in colour A: a tile's place, the characters (each a tile, the character less 30),
   '/' and another address, a hash the end. */
uint16_t print_text(uint16_t text, uint8_t colour)
{
	uint8_t character = 0;
	uint16_t place = 0;

	for (;;)
	{
		place = PRINTED_TEXT_BYTE_16(text);
		text += 2u;
		for (;;)
		{
			character = PRINTED_TEXT_BYTE(text);
			text++;
			if (character == 0x23u)
				return text;
			if (character == 0x2Fu)
				break;
			put_tile_colour(place, colour);
			put_tile(place, character - 0x30u);
			place++;
		}
	}
	unreachable();
}

/* Blanks the text at U where print_text put it. */
uint16_t erase_text(uint16_t text)
{
	uint8_t character = 0;
	uint16_t place = 0;

	for (;;)
	{
		place = PRINTED_TEXT_BYTE_16(text);
		text += 2u;
		for (;;)
		{
			character = PRINTED_TEXT_BYTE(text);
			text++;
			if (character == 0x23u)
				return text;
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
uint16_t print_hex_byte(uint16_t place, uint16_t value)
{
	uint8_t digit_tile = 0, printed_byte = 0;

	printed_byte = (uint8_t)(value >> 8);
	digit_tile = hex_digit_tiles[printed_byte >> 4];
	put_tile_colour(place, (uint8_t)value);
	put_tile(place, digit_tile);
	place++;
	digit_tile = hex_digit_tiles[printed_byte & 0xFu];
	put_tile_colour(place, (uint8_t)value);
	put_tile(place, digit_tile);
	place++;
	return place;
}

/* Prints D as four hex digits at the tile X in the colour at 48F0. */
uint16_t print_hex_word(uint16_t place, uint16_t value)
{
	uint8_t colour = 0, low_byte = 0;
	uint16_t low_byte_and_colour = 0;
	uint8_t kept_low_byte = 0;

	kept_low_byte = (uint8_t)value;
	value = (value & ~0xFFu) | ram.hex_colour;
	place = print_hex_byte(place, value);
	colour = ram.hex_colour;
	low_byte_and_colour = (kept_low_byte << 8) | colour;
	print_hex_byte(place, low_byte_and_colour);
	low_byte = (uint8_t)(low_byte_and_colour >> 8);
	value = (low_byte << 8) | colour;
	return value;
}
