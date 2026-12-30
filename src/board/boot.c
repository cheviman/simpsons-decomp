/**
 *    Name:        board/boot.c
 *    Description: the start: the screen set up, the RAM and ROM checks, the main loop that runs the jobs: what only the arcade's board needs, not built
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "board/board.h"

/* Tests Y words of RAM from U with the patterns FFFF, AAAA, 5555 and 0000: B 3 when one does not read
   back, else 0. */
uint16_t test_ram_words(uint16_t count, uint16_t start)
{
	uint16_t bad = 0, pattern = 0, wait_left = 0, word_place = 0, words_left = 0;
	uint8_t watchdog_read = 0, watchdog_read_2 = 0, watchdog_read_3 = 0;
	uint16_t checked_word_place = 0;

	pattern = 0xFFFFu;
	ram.ram_test_start = start;
	do
	{
		words_left = count;
		word_place = ram.ram_test_start;
		do
		{
			mem_write16(word_place, pattern);
			word_place += 2u;
			watchdog_read = io_read8(watchdog_port);
			words_left--;
		} while (words_left != 0u);
		wait_left = 0x1000u;
		do
		{
			watchdog_read_2 = io_read8(watchdog_port);
			wait_left--;
		} while (wait_left != 0u);
		words_left = count;
		word_place = ram.ram_test_start;
		do
		{
			watchdog_read_3 = io_read8(watchdog_port);
			checked_word_place = word_place;
			word_place = checked_word_place + 2u;
			if (pattern != mem_read16(checked_word_place))
			{
				bad = (words_left & ~0xFFu) | 3u;
				return bad;
			}
			words_left--;
		} while (words_left != 0u);
		pattern -= 0x5555u;
	} while (pattern != 0xAAABu);
	words_left &= ~0xFFu;
	return words_left;
}

/* Tests Y bytes of RAM from U, every other one (one chip of the palette RAM), with the patterns FF, AA,
   55 and 00: B 3 when one does not read back. */
uint16_t test_ram_bytes(uint16_t count, uint16_t start)
{
	uint8_t pattern = 0;
	uint16_t bad = 0, byte_place = 0, bytes_left = 0, wait_left = 0;
	uint8_t watchdog_read = 0, watchdog_read_2 = 0, watchdog_read_3 = 0;
	uint16_t checked_byte_place = 0;

	pattern = 0xFFu;
	ram.ram_test_start = start;
	do
	{
		bytes_left = count;
		byte_place = ram.ram_test_start;
		do
		{
			mem_write8(byte_place, pattern);
			byte_place += 2u;
			watchdog_read = io_read8(watchdog_port);
			bytes_left--;
		} while (bytes_left != 0u);
		wait_left = 0x1000u;
		do
		{
			watchdog_read_2 = io_read8(watchdog_port);
			wait_left--;
		} while (wait_left != 0u);
		bytes_left = count;
		byte_place = ram.ram_test_start;
		do
		{
			watchdog_read_3 = io_read8(watchdog_port);
			checked_byte_place = byte_place;
			byte_place = checked_byte_place + 2u;
			if (pattern != mem_read8(checked_byte_place))
			{
				bad = (pattern << 8) | 3u;
				return bad;
			}
			bytes_left--;
		} while (bytes_left != 0u);
		pattern -= 0x55u;
	} while (pattern != 0xABu);
	bad = pattern << 8;
	return bad;
}

void add_rom_bytes(uint16_t start, uint16_t count)
{
	uint8_t watchdog_read = 0;

	do
	{
		ram.rom_sum += mem_read8(start);
		start++;
		count--;
	} while (count != 0u);
	watchdog_read = io_read8(watchdog_port);
}
