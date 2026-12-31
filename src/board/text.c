/**
 *    Name:        board/text.c
 *    Description: the text printers: the game's texts, texts at an address, hex digits: what only the arcade's board needs, not built
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    31-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "board/board.h"

/* Prints value as four hex digits at the tile place, in the hex colour. */
uint16_t print_hex_word(uint16_t place, uint16_t value)
{
	uint8_t colour = 0, low_byte = 0;
	uint16_t low_byte_and_colour = 0;
	uint8_t kept_low_byte = 0;

	kept_low_byte = (uint8_t)value;
	value = (value & ~0xFFu) | hex_colour;
	place = print_hex_byte(place, value);
	colour = hex_colour;
	low_byte_and_colour = (kept_low_byte << 8) | colour;
	print_hex_byte(place, low_byte_and_colour);
	low_byte = (uint8_t)(low_byte_and_colour >> 8);
	value = (low_byte << 8) | colour;
	return value;
}
