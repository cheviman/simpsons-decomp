/**
 *    Name:        board/rom_check.c
 *    Description: the ROM check page: what only the arcade's board needs, not built
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    31-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "board/board.h"

/* Runs the ROM check's step */
uint16_t test_rom_check_step(uint16_t menu_line)
{
	uint8_t step_offset = 0;
	uint16_t step_and_line = 0;

	step_offset = rom_check_step << 1;
	switch ((int8_t)step_offset)
	{
	case 0:
		return test_rom_check_start();
	case 2:
	case 4:
	case 6:
	case 8:
		return test_rom_check_sum_tiles();
	case 10:
		return test_rom_check_tiles_result();
	case 12:
	case 14:
	case 16:
	case 18:
		return test_rom_check_sum_sprites();
	case 20:
		return test_rom_check_1f(menu_line);
	case 22:
		return test_rom_check_1d(menu_line);
	case 24:
		step_and_line = (menu_line & 0xFFu) | (step_offset << 8);
		test_rom_check_done();
		return step_and_line;
	}
	unreachable();
}

/* Clears the check's variables and, if the sound program answers, asks it to check the sample ROMs */
uint16_t test_rom_check_start(void)
{
	uint8_t sound_cpu_answer_high = 0, sound_cpu_answer_low = 0;
	uint16_t ignored16 = 0, sound_cpu_answer = 0, sound_cpu_result = 0;

	fill_bytes(0x5A10u, 0u, 0x10u);
	print_game_text(0xCu);
	ask_sound_cpu_check(&ignored16, &sound_cpu_answer);
	sound_cpu_answer_high = (uint8_t)(sound_cpu_answer >> 8);
	sound_cpu_answer_low = (uint8_t)sound_cpu_answer;
	sound_cpu_answer_high &= 0x80u;
	rom_check_no_sound_cpu = sound_cpu_answer_high;
	if (sound_cpu_answer_high == 0u)
	{
		sound_cpu_answer = start_sample_rom_check();
		sound_cpu_answer_high = (uint8_t)(sound_cpu_answer >> 8);
		sound_cpu_answer_low = (uint8_t)sound_cpu_answer;
	}
	rom_check_step++;
	sound_cpu_result = (sound_cpu_answer_high << 8) | sound_cpu_answer_low;
	return sound_cpu_result;
}

/* Sums a quarter of the tile ROMs (eight of their pages at a time) */
uint16_t test_rom_check_sum_tiles(void)
{
	uint8_t chip_offset = 0;
	uint16_t chip_and_rom_byte = 0, ignored16 = 0, output_and_rom_byte = 0, sum = 0;
	struct word_variable *tile_sum_place = NULL;

	sum = 0u;
	tile_rom_address = 0u;
	io_write8(tile_chip_banks_0_1, 0x10u);
	io_write8(tile_chip_banks_2_3, 0x32u);
	test_sum_tile_rom(&sum, &ignored16);
	tile_rom_address = 0u;
	io_write8(tile_chip_banks_0_1, 0x54u);
	io_write8(tile_chip_banks_2_3, 0x76u);
	test_sum_tile_rom(&sum, &output_and_rom_byte);
	chip_offset = rom_check_chip << 1;
	tile_sum_place = WORD_VARIABLE(0x5A12u + (int8_t)chip_offset);
	tile_sum_place->value = sum;
	rom_check_chip++;
	rom_check_step++;
	chip_and_rom_byte = (output_and_rom_byte & 0xFFu) | (chip_offset << 8);
	return chip_and_rom_byte;
}

/* Checks the two tile ROMs' sums and prints them */
uint16_t test_rom_check_tiles_result(void)
{
	uint16_t check_result = 0, step_result = 0, sum = 0;
	uint16_t tile_sum = 0, tile_sum_4 = 0;

	tile_sum = rom_check_tile_sums[1];
	sum = rom_check_tile_sums[0] + tile_sum;
	test_check_rom_sum(sum);
	tile_sum_4 = rom_check_tile_sums[3];
	sum = rom_check_tile_sums[2] + tile_sum_4;
	check_result = test_check_rom_sum(sum);
	io_write8(tile_chip_banks_0_1, 0x10u);
	io_write8(tile_chip_banks_2_3, 0x32u);
	rom_check_chip = 0u;
	rom_check_step++;
	step_result = (check_result & 0xFFu) | 0x3200u;
	return step_result;
}

/* Sums one sprite ROM and checks it */
uint16_t test_rom_check_sum_sprites(void)
{
	uint8_t sprite_control = 0;
	uint16_t handed_line = 0, sum = 0;
	uint8_t passes_to_go = 0;

	sprite_control = sprite_chip_control & 0xEFu;
	sprite_chip_control = sprite_control;
	io_write8(sprite_chip_control_register, sprite_control);
	sum = 0u;
	sprite_rom_address = 0u;
	sprite_rom_address_bottom = sprite_rom_read_banks[(int8_t)rom_check_chip];
	sprite_rom_passes_left = 8u;
	do
	{
		sum = test_sum_sprite_rom(sum);
		passes_to_go = sprite_rom_passes_left;
		sprite_rom_passes_left = passes_to_go - 1u;
	} while (passes_to_go != 1u);
	handed_line = test_check_rom_sum(sum);
	rom_check_chip++;
	rom_check_step++;
	return handed_line;
}

/* Once the sound program has answered, prints the result of the sample ROM at 1F and, as its sum, what
   is left of the wait for the answer; with no sound program it only goes to the next step */
uint16_t test_rom_check_1f(uint16_t menu_line)
{
	uint32_t answered = 0;
	uint8_t answer_bits = 0, no_sound_cpu = 0, sprite_control = 0;
	uint16_t answer = 0, handed_line = 0, wait_left = 0;
	uint8_t sound_cpu_missing = 0;

	sprite_control = sprite_chip_control | 0x10u;
	sprite_chip_control = sprite_control;
	io_write8(sprite_chip_control_register, sprite_control);
	sound_cpu_missing = rom_check_no_sound_cpu;
	if (sound_cpu_missing != 0u)
	{
		rom_check_step++;
		menu_line = (menu_line & 0xFFu) | (sound_cpu_missing << 8);
		return menu_line;
	}
	sample_rom_check_answered(&menu_line, &answered);
	if (answered == 0u)
	{
		menu_line = (menu_line & 0xFFu) | (sound_cpu_missing << 8);
		return menu_line;
	}
	check_sample_rom_1f();
	ask_sound_cpu_check(&wait_left, &answer);
	answer_bits = (uint8_t)(answer >> 8);
	if ((answer_bits & 4u) != 0u)
	{
		menu_line = test_print_rom_bad(wait_left, 0x251Fu);
		no_sound_cpu = (uint8_t)(menu_line >> 8);
		rom_check_step++;
		menu_line = (menu_line & 0xFFu) | (no_sound_cpu << 8);
		return menu_line;
	}
	handed_line = test_print_rom_ok(wait_left, 0x251Fu);
	rom_check_step++;
	return handed_line;
}

/* Prints the result of the sample ROM at 1D and, as its sum, what is left of the wait for the sound
   program's answer; with no sound program it only goes to the next step */
uint16_t test_rom_check_1d(uint16_t menu_line)
{
	uint8_t answer_bits = 0, no_sound_cpu = 0;
	uint16_t answer = 0, handed_line = 0, wait_left = 0;
	uint8_t sound_cpu_missing = 0;

	sound_cpu_missing = rom_check_no_sound_cpu;
	if (sound_cpu_missing != 0u)
	{
		rom_check_step++;
		menu_line = (menu_line & 0xFFu) | (sound_cpu_missing << 8);
		return menu_line;
	}
	check_sample_rom_1d();
	ask_sound_cpu_check(&wait_left, &answer);
	answer_bits = (uint8_t)(answer >> 8);
	if ((answer_bits & 8u) != 0u)
	{
		menu_line = test_print_rom_bad(wait_left, 0x259Fu);
		no_sound_cpu = (uint8_t)(menu_line >> 8);
		rom_check_step++;
		menu_line = (menu_line & 0xFFu) | (no_sound_cpu << 8);
		return menu_line;
	}
	handed_line = test_print_rom_ok(wait_left, 0x259Fu);
	rom_check_step++;
	return handed_line;
}

/* The check's last step: nothing more */
void test_rom_check_done(void)
{
}

/* Adds up the tile ROM's bytes through the K052109, interrupts off */
void test_sum_tile_rom(uint16_t *p_sum, uint16_t *p_output_and_rom_byte)
{
	uint8_t control = 0, output = 0, rom_byte = 0;
	uint16_t bytes_left = 0, rom_place = 0;
	uint8_t watchdog_read = 0, pages_to_go = 0;

	disable_irq();
	io_write8(tile_chip_irq_control, 0xFBu);
	disable_firq();
	control = board_control & ~4u;
	board_control = control;
	io_write8(board_control_register, control);
	tile_rom_pages_left = 0x40u;
	do
	{
		io_write8(0x1E00u, tile_rom_page);
		rom_place = 0x2000u + (int8_t)rom_check_chip;
		bytes_left = 0x800u;
		output = game.cabinet_outputs | 8u;
		game.cabinet_outputs = output;
		io_write8(board_output_register, output);
		do
		{
			watchdog_read = io_read8(watchdog_port);
			rom_byte = mem_read8(rom_place);
			*p_sum += rom_byte;
			rom_place += 4u;
			bytes_left--;
		} while (bytes_left != 0u);
		output = game.cabinet_outputs & ~8u;
		game.cabinet_outputs = output;
		io_write8(board_output_register, output);
		tile_rom_page++;
		pages_to_go = tile_rom_pages_left;
		tile_rom_pages_left = pages_to_go - 1u;
	} while (pages_to_go != 1u);
	enable_irq();
	leftover_y = bytes_left;
	take_interrupts();
	io_write8(tile_chip_irq_control, 0xFFu);
	enable_firq();
	leftover_y = bytes_left;
	take_interrupts();
	control = board_control | 4u;
	board_control = control;
	io_write8(board_control_register, control);
	*p_output_and_rom_byte = (output << 8) | rom_byte;
}

/* Adds the bytes of 65,536 words of a sprite ROM, read through the sprite chip with interrupts off, to
   sum. */
uint16_t test_sum_sprite_rom(uint16_t sum)
{
	uint8_t control = 0, output = 0;
	uint16_t reads_left = 0;
	uint8_t address_high = 0, first_byte = 0, second_byte = 0, watchdog_read = 0;
	uint32_t next_address = 0;

	reads_left = 0u;
	disable_irq();
	io_write8(tile_chip_irq_control, 0xFBu);
	disable_firq();
	control = board_control & ~4u;
	board_control = control;
	io_write8(board_control_register, control);
	output = game.cabinet_outputs & 0xDFu;
	game.cabinet_outputs = output;
	io_write8(board_output_register, output);
	do
	{
		address_high = sprite_rom_address_high;
		io_write8(sprite_chip_rom_high, address_high);
		io_write8(sprite_chip_rom_middle, sprite_rom_address_middle);
		io_write8(sprite_chip_rom_bottom, sprite_rom_address_bottom);
		first_byte = io_read8(sprite_chip_rom_first_byte);
		second_byte = io_read8(sprite_chip_rom_second_byte);
		sum = sum + first_byte + second_byte;
		next_address = (((uint32_t)address_high << 16) | sprite_rom_address_low) + 4u;
		sprite_rom_address_low = (next_address & 0xFF00u) | (uint8_t)next_address;
		sprite_rom_address_high = next_address >> 16;
		watchdog_read = io_read8(watchdog_port);
		reads_left--;
	} while (reads_left != 0u);
	output = game.cabinet_outputs | 0x20u;
	game.cabinet_outputs = output;
	io_write8(board_output_register, output);
	enable_irq();
	leftover_y = reads_left;
	take_interrupts();
	io_write8(tile_chip_irq_control, 0xFFu);
	enable_firq();
	leftover_y = reads_left;
	take_interrupts();
	control = board_control | 4u;
	board_control = control;
	io_write8(board_control_register, control);
	return sum;
}

/* Compares a graphics ROM's sum with the right one and prints OK or BAD */
uint16_t test_check_rom_sum(uint16_t sum)
{
	uint8_t line_offset = 0;
	uint16_t place = 0;

	line_offset = rom_check_line << 1;
	place = TABLE16(graphics_rom_result_places, (int8_t)line_offset);
	if (sum != TABLE16(graphics_rom_sums, (int8_t)line_offset))
		return test_print_rom_bad(sum, place);
	return test_print_rom_ok(sum, place);
}

/* Prints OK and the sum, and moves to the next result's line */
uint16_t test_print_rom_ok(uint16_t sum, uint16_t place)
{
	uint16_t handed_value = 0, place_2 = 0;

	put_tile_colour(place, 0u);
	put_tile(place, 0x1Fu);
	place++;
	put_tile_colour(place, 0u);
	put_tile(place, 0x1Bu);
	hex_colour = 0u;
	place += 2u;
	place_2 = place + 2u;
	handed_value = print_hex_word(place_2, sum);
	rom_check_line++;
	return handed_value;
}

/* Prints BAD (in red) and the sum, and moves to the next result's line */
uint16_t test_print_rom_bad(uint16_t sum, uint16_t place)
{
	uint16_t handed_value = 0, place_2 = 0;

	put_tile_colour(place, 0x40u);
	put_tile(place, 0x12u);
	place++;
	put_tile_colour(place, 0x40u);
	put_tile(place, 0x11u);
	place++;
	put_tile_colour(place, 0x40u);
	put_tile(place, 0x14u);
	hex_colour = 0x40u;
	place_2 = place + 3u;
	handed_value = print_hex_word(place_2, sum);
	rom_check_line++;
	return handed_value;
}

/* Asks the sound program to check the sample ROMs, without waiting. */
uint16_t start_sample_rom_check(void)
{
	uint8_t ignored_irq_read = 0;

	io_write16(sound_command_port, 0xFE88u);
	ignored_irq_read = io_read8(sound_irq_port);
	return 0xFE88u;
}

/* Asks the sound program for its check of the sample ROM this function is named for, waiting for each
   answer. */
void check_sample_rom_1f(void)
{
	send_sound_command_and_wait(0xF585u);
	send_sound_command_and_wait(0xF484u);
}

/* Asks the sound program for its check of the sample ROM this function is named for, waiting for each
   answer. */
void check_sample_rom_1d(void)
{
	send_sound_command_and_wait(0xF787u);
	send_sound_command_and_wait(0xF686u);
}

/* Says in p_answered whether the sound program has answered start_sample_rom_check: its echo is that
   command's low byte. */
void sample_rom_check_answered(uint16_t *p_sample_check_command, uint32_t *p_answered)
{
	uint32_t answered = *p_answered;
	uint8_t echoed = 0;

	echoed = io_read8(sound_echo_port);
	answered = (uint8_t)(0x88u - echoed) == 0u;
	*p_sample_check_command = (*p_sample_check_command & 0xFF00u) | 0x88u;
	*p_answered = answered;
}
