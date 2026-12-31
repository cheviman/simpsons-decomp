/**
 *    Name:        board/boot.c
 *    Description: the start-up RAM ROM CHECK: the memory tests, the program ROMs' sums and the sound program's checks: what only the arcade's board needs, not built
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    31-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "board/board.h"

/* Tests the game's memory word by word and returns true when it is good. */
uint32_t check_work_ram(void)
{
	uint32_t work_ram_good = 0;
	uint16_t test_result = 0;

	test_result = test_ram_words(0xE80u, 0x4000u);
	work_ram_good = (uint8_t)test_result == 0u;
	return work_ram_good;
}

/* The RAM ROM CHECK screen: tests the sprites', the tiles' and the palette's memory and the EEPROM, adds
   up the program's four ROMs and checks them against their sums, asks the sound program to check its ROM
   and RAM, prints OK or BAD by each one and each sum, waits a while and restarts the game when anything
   was bad. */
void ram_rom_check(void)
{
	uint8_t answer_bits = 0, check_result = 0;
	uint16_t answer = 0, bad = 0, check_word = 0, ignored16 = 0, ignored16_3 = 0, start = 0, wait = 0;
	uint8_t summed_bank = 0;
	uint8_t watchdog_read = 0, watchdog_read_2 = 0, wait_loops_was = 0;
	uint16_t sum_13c = 0, sum_15c = 0, sum_16c = 0, sum_17c = 0;

	check_failed = 0u;
	check_11f = 0u;
	do
	{
	} while (game.sprites_pending != 0u);
	io_write8(board_control_register, 6u);
	check_word = test_ram_words(0x1000u, 0x2000u);
	check_result = (uint8_t)check_word;
	check_1j = check_result;
	io_write8(board_control_register, 4u);
	check_word = test_ram_words(0xC00u, 0x2000u);
	check_result = (uint8_t)check_word;
	check_16g = check_result;
	check_word = test_ram_words(0xE0u, 0x1840u);
	check_result = (uint8_t)check_word;
	check_16g |= check_result;
	check_word = test_ram_words(0xC00u, 0u);
	check_result = (uint8_t)check_word;
	check_16f = check_result;
	check_word = test_ram_words(0xE0u, 0x3840u);
	check_result = (uint8_t)check_word;
	check_16f |= check_result;
	start = palette_jobs;
	check_word = test_ram_words(0x200u, start);
	check_result = (uint8_t)check_word;
	check_16f |= check_result;
	io_write8(board_control_register, 5u);
	check_word = test_ram_bytes(0x800u, 1u);
	check_result = (uint8_t)check_word;
	check_9g = check_result;
	io_write8(board_control_register, 5u);
	check_word = test_ram_bytes(0x800u, 0u);
	check_result = (uint8_t)check_word;
	check_8g = check_result;
	window_bank = 0x2Fu;
	set_lines(window_bank);
	check_word = eeprom_verify();
	check_result = (uint8_t)check_word;
	check_12c = check_result;
	clear_tile_layers();
	watchdog_read = io_read8(watchdog_port);
	print_game_text(0xBu);
	bad = check_11f;
	print_check_result(0x2122u, (uint8_t)bad);
	bad = check_1j;
	print_check_result(0x21A2u, (uint8_t)bad);
	bad = check_16g;
	print_check_result(0x2222u, (uint8_t)bad);
	bad = check_16f;
	print_check_result(0x22A2u, (uint8_t)bad);
	bad = check_9g;
	print_check_result(0x2322u, (uint8_t)bad);
	bad = check_8g;
	print_check_result(0x23A2u, (uint8_t)bad);
	bad = check_12c;
	print_check_result(0x2422u, (uint8_t)bad);
	set_check_colours();
	rom_sum = 0u;
	summed_bank = 0x20u;
	do
	{
		window_bank = summed_bank;
		set_lines(window_bank);
		add_bank_bytes();
		summed_bank++;
	} while (summed_bank != 0x30u);
	sum_13c = rom_sum;
	if (sum_13c != rom_13c_sum[0])
		check_result = 3u;
	else
		check_result = 0u;
	bad = check_result;
	bad = print_check_result(0x24A2u, (uint8_t)bad);
	print_rom_sum(0x24A6u, (uint8_t)bad);
	rom_sum = 0u;
	add_fixed_bytes(fixed_program_start_ADDRESS, fixed_program_start_ADDRESS);
	do
	{
		window_bank = summed_bank;
		set_lines(window_bank);
		add_bank_bytes();
		summed_bank++;
	} while (summed_bank != 0x3Cu);
	sum_15c = rom_sum;
	if (sum_15c != rom_15c_sum[0])
		check_result = 3u;
	else
		check_result = 0u;
	bad = check_result;
	bad = print_check_result(0x2522u, (uint8_t)bad);
	print_rom_sum(0x2526u, (uint8_t)bad);
	rom_sum = 0u;
	summed_bank = 0u;
	do
	{
		window_bank = summed_bank;
		set_lines(window_bank);
		add_bank_bytes();
		summed_bank++;
	} while (summed_bank != 0x10u);
	sum_16c = rom_sum;
	if (sum_16c != rom_16c_sum[0])
		check_result = 3u;
	else
		check_result = 0u;
	bad = check_result;
	bad = print_check_result(0x25A2u, (uint8_t)bad);
	print_rom_sum(0x25A6u, (uint8_t)bad);
	rom_sum = 0u;
	do
	{
		window_bank = summed_bank;
		set_lines(window_bank);
		add_bank_bytes();
		summed_bank++;
	} while (summed_bank != 0x20u);
	sum_17c = rom_sum;
	if (sum_17c != rom_17c_sum[0])
		check_result = 3u;
	else
		check_result = 0u;
	bad = check_result;
	bad = print_check_result(0x2622u, (uint8_t)bad);
	print_rom_sum(0x2626u, (uint8_t)bad);
	ask_sound_cpu_check(&ignored16, &answer);
	answer_bits = (uint8_t)(answer >> 8);
	if ((int8_t)answer_bits >= 0)
	{
		check_word = read_sound_rom_sum();
		rom_sum = check_word;
		ask_sound_cpu_check(&ignored16, &answer);
		answer_bits = (uint8_t)(answer >> 8);
		check_result = 0u;
		if ((answer_bits & 2u) != 0u)
			check_result = 3u;
		bad = check_result;
		bad = print_check_result(0x26A2u, (uint8_t)bad);
		print_rom_sum(0x26A6u, (uint8_t)bad);
		ask_sound_cpu_check(&ignored16, &answer);
		answer_bits = (uint8_t)(answer >> 8);
		check_result = 0u;
		if ((answer_bits & 1u) != 0u)
			check_result = 3u;
		bad = check_result;
		print_check_result(0x2722u, (uint8_t)bad);
	}
	else
	{
		print_check_result(0x26A2u, (uint8_t)3u);
		print_check_result(0x2722u, (uint8_t)3u);
		check_failed = 1u;
	}
	check_wait_loops = 0x10u;
	do
	{
		wait = 0u;
		do
		{
			wait--;
		} while (wait != 0u);
		watchdog_read_2 = io_read8(watchdog_port);
		wait_loops_was = check_wait_loops;
		check_wait_loops = wait_loops_was - 1u;
	} while (wait_loops_was != 1u);
	if (check_failed != 0u)
	{
		boot();
		return;
	}
	clear_text_layer(&ignored16, &ignored16_3);
}

/* Sets the text colours of the memory check screens: white for the normal text and red for BAD. */
void set_check_colours(void)
{
	uint16_t colour_place = 0;
	uint8_t colours_to_set = 0;

	io_write8(board_control_register, 5u);
	colour_place = 0x400u;
	colours_to_set = 0xFu;
	do
	{
		set_palette_colour(colour_place, 0xFFFFu);
		colour_place += 2u;
		colours_to_set--;
	} while (colours_to_set != 0u);
	set_palette_colour(colour_place, 0u);
	colour_place = 0x420u;
	colours_to_set = 0x10u;
	do
	{
		set_palette_colour(colour_place, 0x1Fu);
		colour_place += 2u;
		colours_to_set--;
	} while (colours_to_set != 0u);
}

/* Prints the sum the ROM check added up as four hex digits at place, in red when bad is not 0. */
void print_rom_sum(uint16_t place, uint8_t bad)
{
	uint8_t colour = 0;
	uint16_t value = 0;

	colour = (uint8_t)bad;
	hex_colour = 0u;
	if (colour != 0u)
		colour = 0x40u;
	hex_colour = colour;
	value = rom_sum;
	print_hex_word(place, value);
}

/* Tests count words of RAM from start with four bit patterns; the low byte of the result is 3 when one
   does not read back, else 0. */
uint16_t test_ram_words(uint16_t count, uint16_t start)
{
	uint16_t bad = 0, pattern = 0, wait_left = 0, word_place = 0, words_left = 0;
	uint8_t watchdog_read = 0, watchdog_read_2 = 0, watchdog_read_3 = 0;
	uint16_t checked_word_place = 0;

	pattern = 0xFFFFu;
	ram_test_start = start;
	do
	{
		words_left = count;
		word_place = ram_test_start;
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
		word_place = ram_test_start;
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

/* Tests count bytes of RAM from start, every other one (one chip of the palette RAM), with four
   patterns; the low byte of the result is 3 when one does not read back. */
uint16_t test_ram_bytes(uint16_t count, uint16_t start)
{
	uint8_t pattern = 0;
	uint16_t bad = 0, byte_place = 0, bytes_left = 0, wait_left = 0;
	uint8_t watchdog_read = 0, watchdog_read_2 = 0, watchdog_read_3 = 0;
	uint16_t checked_byte_place = 0;

	pattern = 0xFFu;
	ram_test_start = start;
	do
	{
		bytes_left = count;
		byte_place = ram_test_start;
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
		byte_place = ram_test_start;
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

/* Adds the bytes of the ROM bank now in the window to the check's sum. */
void add_bank_bytes(void)
{
	add_rom_bytes(0x6000u, 0x2000u);
}

/* Starts the check's sum afresh and adds count bytes from start (the fixed program). */
void add_fixed_bytes(uint16_t start, uint16_t count)
{
	rom_sum = 0u;
	add_rom_bytes(start, count);
}

/* Adds count bytes from start to the check's sum, reading the watchdog's port once at the end. */
void add_rom_bytes(uint16_t start, uint16_t count)
{
	uint8_t watchdog_read = 0;

	do
	{
		rom_sum += mem_read8(start);
		start++;
		count--;
	} while (count != 0u);
	watchdog_read = io_read8(watchdog_port);
}

/* Prints OK, or BAD in red when the check's result given is not 0 (and marks the checks as failed), at
   the tile given. */
uint16_t print_check_result(uint16_t place, uint8_t bad)
{
	uint8_t colour = 0, tile = 0;
	uint16_t letters = 0, tile_and_result = 0;
	uint8_t letters_left_was = 0;

	check_failed |= bad;
	colour = bad;
	io_write8(board_control_register, 4u);
	letters = check_result_texts_ADDRESS;
	if (colour != 0u)
	{
		letters += colour;
		colour = 0x40u;
	}
	result_letters_left = 3u;
	do
	{
		put_tile_colour(place, colour);
		tile = SCREEN_TEXT_BYTE(letters) - 0x30u;
		letters++;
		put_tile(place, tile);
		place++;
		letters_left_was = result_letters_left;
		result_letters_left = letters_left_was - 1u;
	} while (letters_left_was != 1u);
	tile_and_result = (tile << 8) | bad;
	return tile_and_result;
}

/* Asks the sound program for its checks and hands back its answer, or a failure value when it does not
   answer in time. */
void ask_sound_cpu_check(uint16_t *p_wait_left, uint16_t *p_answer)
{
	uint16_t wait_left = 0;
	uint8_t sound_irq_read = 0, echoed = 0;
	uint16_t sound_reply = 0;

	io_write16(sound_command_port, 0xF181u);
	sound_irq_read = io_read8(sound_irq_port);
	wait_left = 0x2000u;
	for (;;)
	{
		wait_left--;
		if (wait_left == 0u)
		{
			*p_answer = 0x8F00u;
			break;
		}
		echoed = io_read8(sound_echo_port);
		if ((uint8_t)0x81u == echoed)
		{
			sound_reply = io_read16(sound_command_port);
			*p_answer = sound_reply;
			break;
		}
	}
	*p_wait_left = wait_left;
}

/* Asks the sound program for the sum of its ROM, one byte at a time, and returns it. */
uint16_t read_sound_rom_sum(void)
{
	uint8_t sum_high = 0, sum_low = 0;
	uint16_t sound_exchange = 0, sum = 0;

	sound_exchange = send_sound_command_and_wait(0xF383u);
	sum_high = (uint8_t)(sound_exchange >> 8);
	sound_exchange = send_sound_command_and_wait(0xF282u);
	sum_low = (uint8_t)(sound_exchange >> 8);
	sum = (sum_high << 8) | sum_low;
	return sum;
}

/* Sends the sound program a command and waits until it echoes the command's low byte; returns its
   answer. */
uint16_t send_sound_command_and_wait(uint16_t command)
{
	uint8_t sound_irq_read = 0, echoed = 0;
	uint16_t sound_reply = 0;

	io_write16(sound_command_port, command);
	sound_irq_read = io_read8(sound_irq_port);
	do
	{
		echoed = io_read8(sound_echo_port);
	} while ((uint8_t)command != echoed);
	sound_reply = io_read16(sound_command_port);
	return sound_reply;
}
