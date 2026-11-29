/**
 *    Name:        test_mode/rom_check.c
 *    Description: the ROM check page
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    27-11-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Runs the ROM check's step */
uint16_t test_rom_check_step(uint16_t d)
{
	uint8_t step_offset = 0;
	uint16_t d_2 = 0;

	step_offset = (uint32_t)rom_check_step << 1;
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
		return test_rom_check_6g(d);
	case 22:
		return test_rom_check_7g(d);
	case 24:
		d_2 = (d & 0xFFu) | ((uint32_t)step_offset << 8);
		test_rom_check_done();
		return d_2;
	}
	unreachable();
}

/* Clears the check's variables and asks the sound CPU to sum its ROM */
uint16_t test_rom_check_start_4p(void)
{
	uint8_t answer_low = 0, no_sound_cpu = 0;
	uint16_t clear_from = 0, clear_to = 0, count = 0, d = 0, ignored16 = 0, sound_cpu_answer = 0, text_number = 0;

	clear_from = rom_check_step_ADDRESS;
	clear_to = rom_check_chip_ADDRESS;
	rom_check_step = 0u;
	count = 0xFu;
	while (count != 0u)
	{
		mem_write8(clear_to, mem_read8(clear_from));
		clear_from++;
		clear_to++;
		count--;
	}
	text_number = 0xCu;
	vector_print_game_text(text_number);
	vector_ask_sound_cpu_check_4p(&ignored16, &sound_cpu_answer);
	no_sound_cpu = (uint8_t)(sound_cpu_answer >> 8);
	answer_low = (uint8_t)sound_cpu_answer;
	no_sound_cpu &= 0x80u;
	rom_check_no_sound_cpu = no_sound_cpu;
	if (no_sound_cpu == 0u)
	{
		sound_cpu_answer = start_sample_rom_check();
		no_sound_cpu = (uint8_t)(sound_cpu_answer >> 8);
		answer_low = (uint8_t)sound_cpu_answer;
	}
	rom_check_step++;
	d = ((uint32_t)no_sound_cpu << 8) | answer_low;
	return d;
}

/* Clears the check's variables and asks the sound CPU to sum its ROM */
uint16_t test_rom_check_start_2p(void)
{
	uint8_t answer_low = 0, no_sound_cpu = 0;
	uint16_t clear_from = 0, clear_to = 0, count = 0, d = 0, sound_cpu_answer = 0, text_number = 0;

	clear_from = rom_check_step_ADDRESS;
	clear_to = rom_check_chip_ADDRESS;
	rom_check_step = 0u;
	count = 0xFu;
	while (count != 0u)
	{
		mem_write8(clear_to, mem_read8(clear_from));
		clear_from++;
		clear_to++;
		count--;
	}
	text_number = 0xCu;
	vector_print_game_text(text_number);
	sound_cpu_answer = vector_ask_sound_cpu_check_2p();
	no_sound_cpu = (uint8_t)(sound_cpu_answer >> 8);
	answer_low = (uint8_t)sound_cpu_answer;
	no_sound_cpu &= 0x80u;
	rom_check_no_sound_cpu = no_sound_cpu;
	if (no_sound_cpu == 0u)
	{
		sound_cpu_answer = start_sample_rom_check();
		no_sound_cpu = (uint8_t)(sound_cpu_answer >> 8);
		answer_low = (uint8_t)sound_cpu_answer;
	}
	rom_check_step++;
	d = ((uint32_t)no_sound_cpu << 8) | answer_low;
	return d;
}

/* Clears the check's variables and asks the sound CPU to sum its ROM */
uint16_t test_rom_check_start_2pj(void)
{
	uint8_t answer_low = 0, no_sound_cpu = 0;
	uint16_t clear_from = 0, clear_to = 0, count = 0, d = 0, sound_cpu_answer = 0, text_number = 0;

	clear_from = rom_check_step_ADDRESS;
	clear_to = rom_check_chip_ADDRESS;
	rom_check_step = 0u;
	count = 0xFu;
	while (count != 0u)
	{
		mem_write8(clear_to, mem_read8(clear_from));
		clear_from++;
		clear_to++;
		count--;
	}
	text_number = 0xCu;
	sub_0780C0(text_number);
	sound_cpu_answer = vector_ask_sound_cpu_check_2p();
	no_sound_cpu = (uint8_t)(sound_cpu_answer >> 8);
	answer_low = (uint8_t)sound_cpu_answer;
	no_sound_cpu &= 0x80u;
	rom_check_no_sound_cpu = no_sound_cpu;
	if (no_sound_cpu == 0u)
	{
		sound_cpu_answer = start_sample_rom_check();
		no_sound_cpu = (uint8_t)(sound_cpu_answer >> 8);
		answer_low = (uint8_t)sound_cpu_answer;
	}
	rom_check_step++;
	d = ((uint32_t)no_sound_cpu << 8) | answer_low;
	return d;
}

/* Sums a quarter of the tile ROMs (both banks of the K052109) */
uint16_t test_rom_check_sum_tiles(void)
{
	uint8_t chip_offset = 0;
	uint16_t d = 0, ignored16 = 0, sum = 0;

	sum = 0u;
	tile_rom_address = 0u;
	io_write8(tile_chip_banks_0_1, 0x10u);
	io_write8(tile_chip_banks_2_3, 0x32u);
	test_sum_tile_rom(&sum, &ignored16);
	tile_rom_address = 0u;
	io_write8(tile_chip_banks_0_1, 0x54u);
	io_write8(tile_chip_banks_2_3, 0x76u);
	test_sum_tile_rom(&sum, &d);
	chip_offset = (uint32_t)rom_check_chip << 1;
	mem_write16(rom_check_tile_sums_ADDRESS + (int8_t)chip_offset, sum);
	rom_check_chip++;
	rom_check_step++;
	d = (d & 0xFFu) | ((uint32_t)chip_offset << 8);
	return d;
}

/* Checks the two tile ROMs' sums and prints them */
uint16_t test_rom_check_tiles_result(void)
{
	uint16_t d = 0, sum = 0;
	uint16_t tile_sum = 0, tile_sum_4 = 0;

	tile_sum = rom_check_tile_sums(1);
	sum = rom_check_tile_sums(0) + tile_sum;
	test_check_rom_sum(sum);
	tile_sum_4 = rom_check_tile_sums(3);
	sum = rom_check_tile_sums(2) + tile_sum_4;
	d = test_check_rom_sum(sum);
	io_write8(tile_chip_banks_0_1, 0x10u);
	io_write8(tile_chip_banks_2_3, 0x32u);
	rom_check_chip = 0u;
	rom_check_step++;
	d = (d & 0xFFu) | 0x3200u;
	return d;
}

/* Sums one sprite ROM through the K053246 and checks it */
uint16_t test_rom_check_sum_sprites(void)
{
	uint8_t sprite_control = 0;
	uint16_t d = 0, sum = 0;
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
	d = test_check_rom_sum(sum);
	rom_check_chip++;
	rom_check_step++;
	return d;
}

/* Prints the sound board's 6G result and sum the sound CPU reports */
uint16_t test_rom_check_6g_4p(uint16_t d)
{
	uint32_t answered = 0;
	uint8_t answer_bits = 0, no_sound_cpu = 0, sprite_control = 0;
	uint16_t d_2 = 0, place = 0, sample_sum = 0;
	uint8_t sound_cpu_missing = 0;

	sprite_control = sprite_chip_control | 0x10u;
	sprite_chip_control = sprite_control;
	io_write8(sprite_chip_control_register, sprite_control);
	sound_cpu_missing = rom_check_no_sound_cpu;
	no_sound_cpu = sound_cpu_missing;
	if (sound_cpu_missing != 0u)
	{
		rom_check_step++;
		d_2 = (d & 0xFFu) | ((uint32_t)no_sound_cpu << 8);
		return d_2;
	}
	sample_rom_check_answered(&d, &answered);
	if (answered == 0u)
	{
		d_2 = (d & 0xFFu) | ((uint32_t)no_sound_cpu << 8);
		return d_2;
	}
	check_sample_rom_1f_4p();
	vector_ask_sound_cpu_check_4p(&sample_sum, &d_2);
	answer_bits = (uint8_t)(d_2 >> 8);
	place = 0x251Fu;
	if ((answer_bits & 4u) != 0u)
	{
		d = test_print_rom_bad(sample_sum, place);
		no_sound_cpu = (uint8_t)(d >> 8);
		rom_check_step++;
		d_2 = (d & 0xFFu) | ((uint32_t)no_sound_cpu << 8);
		return d_2;
	}
	d_2 = test_print_rom_ok(sample_sum, place);
	rom_check_step++;
	return d_2;
}

/* Prints the sound board's 6G result and sum the sound CPU reports */
uint16_t test_rom_check_6g_2p(uint16_t d)
{
	uint32_t answered = 0;
	uint8_t a = 0, answer_bits = 0, no_sound_cpu = 0, sprite_control = 0;
	uint16_t d_2 = 0, place = 0, sum = 0;
	uint8_t stack = 0, stack_2 = 0;
	uint8_t sound_cpu_missing = 0;

	sprite_control = sprite_chip_control | 0x10u;
	sprite_chip_control = sprite_control;
	io_write8(sprite_chip_control_register, sprite_control);
	sound_cpu_missing = rom_check_no_sound_cpu;
	no_sound_cpu = sound_cpu_missing;
	if (sound_cpu_missing != 0u)
	{
		rom_check_step++;
		d_2 = (d & 0xFFu) | ((uint32_t)no_sound_cpu << 8);
		return d_2;
	}
	sample_rom_check_answered(&d, &answered);
	if (answered == 0u)
	{
		d_2 = (d & 0xFFu) | ((uint32_t)no_sound_cpu << 8);
		return d_2;
	}
	d_2 = check_sample_rom_1f_2p();
	a = (uint8_t)(d_2 >> 8);
	stack = (uint8_t)d_2;
	stack_2 = a;
	sum = ((uint32_t)stack_2 << 8) | stack;
	d_2 = vector_ask_sound_cpu_check_2p();
	answer_bits = (uint8_t)(d_2 >> 8);
	place = 0x251Fu;
	if ((answer_bits & 4u) != 0u)
	{
		d = test_print_rom_bad(sum, place);
		no_sound_cpu = (uint8_t)(d >> 8);
		rom_check_step++;
		d_2 = (d & 0xFFu) | ((uint32_t)no_sound_cpu << 8);
		return d_2;
	}
	d_2 = test_print_rom_ok(sum, place);
	rom_check_step++;
	return d_2;
}

/* Prints the sound board's 7G result and sum the sound CPU reports */
uint16_t test_rom_check_7g_4p(uint16_t d)
{
	uint8_t answer_bits = 0, no_sound_cpu = 0;
	uint16_t d_2 = 0, place = 0, sample_sum = 0;
	uint8_t sound_cpu_missing = 0;

	sound_cpu_missing = rom_check_no_sound_cpu;
	no_sound_cpu = sound_cpu_missing;
	if (sound_cpu_missing != 0u)
	{
		rom_check_step++;
		d_2 = (d & 0xFFu) | ((uint32_t)no_sound_cpu << 8);
		return d_2;
	}
	check_sample_rom_1d_4p();
	vector_ask_sound_cpu_check_4p(&sample_sum, &d_2);
	answer_bits = (uint8_t)(d_2 >> 8);
	place = 0x259Fu;
	if ((answer_bits & 8u) != 0u)
	{
		d = test_print_rom_bad(sample_sum, place);
		no_sound_cpu = (uint8_t)(d >> 8);
		rom_check_step++;
		d_2 = (d & 0xFFu) | ((uint32_t)no_sound_cpu << 8);
		return d_2;
	}
	d_2 = test_print_rom_ok(sample_sum, place);
	rom_check_step++;
	return d_2;
}

/* Prints the sound board's 7G result and sum the sound CPU reports */
uint16_t test_rom_check_7g_2p(uint16_t d)
{
	uint8_t a = 0, answer_bits = 0, no_sound_cpu = 0;
	uint16_t d_2 = 0, place = 0, sum = 0;
	uint8_t stack = 0, stack_10002 = 0;
	uint8_t sound_cpu_missing = 0;

	sound_cpu_missing = rom_check_no_sound_cpu;
	no_sound_cpu = sound_cpu_missing;
	if (sound_cpu_missing != 0u)
	{
		rom_check_step++;
		d_2 = (d & 0xFFu) | ((uint32_t)no_sound_cpu << 8);
		return d_2;
	}
	d_2 = check_sample_rom_1d_2p();
	a = (uint8_t)(d_2 >> 8);
	stack = a;
	stack_10002 = (uint8_t)d_2;
	sum = ((uint32_t)stack << 8) | stack_10002;
	d_2 = vector_ask_sound_cpu_check_2p();
	answer_bits = (uint8_t)(d_2 >> 8);
	place = 0x259Fu;
	if ((answer_bits & 8u) != 0u)
	{
		d = test_print_rom_bad(sum, place);
		no_sound_cpu = (uint8_t)(d >> 8);
		rom_check_step++;
		d_2 = (d & 0xFFu) | ((uint32_t)no_sound_cpu << 8);
		return d_2;
	}
	d_2 = test_print_rom_ok(sum, place);
	rom_check_step++;
	return d_2;
}

/* The check's last step: nothing more */
void test_rom_check_done(void)
{
}

/* Adds up the tile ROM's bytes through the K052109, interrupts off */
void test_sum_tile_rom_4p(uint16_t *p_sum, uint16_t *p_d)
{
	uint16_t sum = (uint16_t)*p_sum;
	uint8_t control = 0, output = 0, rom_byte = 0;
	uint16_t bytes_left = 0, d = 0, rom_place = 0;
	uint8_t saved_output = 0;
	uint8_t watchdog_read = 0, pages_to_go = 0;
	uint16_t remaining_bytes = 0;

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
		output = board_output | 8u;
		board_output = output;
		io_write8(board_output_register, output);
		do
		{
			watchdog_read = io_read8(watchdog_port);
			rom_byte = mem_read8(rom_place);
			sum += rom_byte;
			rom_place += 4u;
			remaining_bytes = bytes_left - 1u;
			bytes_left = remaining_bytes;
		} while (remaining_bytes != 0u);
		output = board_output & ~8u;
		board_output = output;
		io_write8(board_output_register, output);
		tile_rom_page++;
		pages_to_go = tile_rom_pages_left;
		tile_rom_pages_left = pages_to_go - 1u;
	} while (pages_to_go != 1u);
	enable_irq();
	leftover_y = bytes_left;
	take_interrupts();
	saved_output = output;
	io_write8(tile_chip_irq_control, 0xFFu);
	enable_firq();
	leftover_y = bytes_left;
	take_interrupts();
	control = board_control | 4u;
	board_control = control;
	io_write8(board_control_register, control);
	d = ((uint32_t)saved_output << 8) | rom_byte;
	*p_sum = sum;
	*p_d = d;
}

/* Adds up the tile ROM's bytes through the K052109, interrupts off */
void test_sum_tile_rom_2p(uint16_t *p_sum, uint16_t *p_d)
{
	uint16_t sum = (uint16_t)*p_sum;
	uint8_t control = 0, output = 0, rom_byte = 0;
	uint16_t bytes_left = 0, d = 0, rom_place = 0;
	uint8_t saved_output = 0;
	uint8_t t1 = 0, pages_to_go = 0;
	uint16_t remaining_bytes = 0;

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
		output = board_output | 8u;
		board_output = output;
		io_write8(board_output_register, output);
		do
		{
			rom_byte = mem_read8(rom_place);
			sum += rom_byte;
			rom_place += 4u;
			remaining_bytes = bytes_left - 1u;
			bytes_left = remaining_bytes;
		} while (remaining_bytes != 0u);
		t1 = io_read8(watchdog_port);
		output = board_output & ~8u;
		board_output = output;
		io_write8(board_output_register, output);
		tile_rom_page++;
		pages_to_go = tile_rom_pages_left;
		tile_rom_pages_left = pages_to_go - 1u;
	} while (pages_to_go != 1u);
	enable_irq();
	leftover_y = bytes_left;
	take_interrupts();
	saved_output = output;
	io_write8(tile_chip_irq_control, 0xFFu);
	enable_firq();
	leftover_y = bytes_left;
	take_interrupts();
	control = board_control | 4u;
	board_control = control;
	io_write8(board_control_register, control);
	d = ((uint32_t)saved_output << 8) | rom_byte;
	*p_sum = sum;
	*p_d = d;
}

/* Adds up 10000 words of a sprite ROM through the K053246, interrupts off */
uint16_t test_sum_sprite_rom_4p(uint16_t sum)
{
	uint32_t carry = 0;
	uint8_t control = 0, output = 0;
	uint16_t reads_left = 0;
	uint8_t first_byte = 0, second_byte = 0, watchdog_read = 0;
	uint16_t old_address_low = 0, address_low_before = 0, remaining_reads = 0;

	reads_left = 0u;
	disable_irq();
	io_write8(tile_chip_irq_control, 0xFBu);
	disable_firq();
	control = board_control & ~4u;
	board_control = control;
	io_write8(board_control_register, control);
	output = board_output & 0xDFu;
	board_output = output;
	io_write8(board_output_register, output);
	do
	{
		io_write8(sprite_chip_rom_high, sprite_rom_address_high);
		io_write8(sprite_chip_rom_middle, sprite_rom_address_middle);
		io_write8(sprite_chip_rom_bottom, sprite_rom_address_bottom);
		first_byte = io_read8(sprite_chip_rom_first_byte);
		second_byte = io_read8(sprite_chip_rom_second_byte);
		sum = sum + first_byte + second_byte;
		old_address_low = sprite_rom_address_low;
		address_low_before = old_address_low;
		carry = (uint16_t)(address_low_before + 4u) < address_low_before;
		sprite_rom_address_low = address_low_before + 4u;
		sprite_rom_address_high += carry;
		watchdog_read = io_read8(watchdog_port);
		remaining_reads = reads_left - 1u;
		reads_left = remaining_reads;
	} while (remaining_reads != 0u);
	output = board_output | 0x20u;
	board_output = output;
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

/* Adds up 10000 words of a sprite ROM through the K053246, interrupts off */
uint16_t test_sum_sprite_rom_2p(uint16_t sum)
{
	uint32_t carry = 0;
	uint8_t control = 0, output = 0;
	uint16_t reads_left = 0, x = 0, y = 0;
	uint8_t stack = 0, stack_4 = 0, stack_5 = 0, stack_6 = 0;
	uint8_t first_byte = 0, second_byte = 0, watchdog_read = 0;
	uint16_t old_address_low = 0, address_low_before = 0, remaining_reads = 0;

	reads_left = 0u;
	disable_irq();
	io_write8(tile_chip_irq_control, 0xFBu);
	disable_firq();
	control = board_control & ~4u;
	board_control = control;
	io_write8(board_control_register, control);
	output = board_output & 0xDFu;
	board_output = output;
	io_write8(board_output_register, output);
	do
	{
		io_write8(sprite_chip_rom_high, sprite_rom_address_high);
		io_write8(sprite_chip_rom_middle, sprite_rom_address_middle);
		io_write8(sprite_chip_rom_bottom, sprite_rom_address_bottom);
		first_byte = io_read8(sprite_chip_rom_first_byte);
		second_byte = io_read8(sprite_chip_rom_second_byte);
		sum = sum + first_byte + second_byte;
		old_address_low = sprite_rom_address_low;
		address_low_before = old_address_low;
		carry = (uint16_t)(address_low_before + 4u) < address_low_before;
		sprite_rom_address_low = address_low_before + 4u;
		sprite_rom_address_high += carry;
		stack_4 = reads_left >> 8;
		stack = (uint8_t)reads_left;
		stack_6 = sum >> 8;
		stack_5 = (uint8_t)sum;
		x = ((uint32_t)stack_6 << 8) | stack_5;
		y = ((uint32_t)stack_4 << 8) | stack;
		stack_4 = y >> 8;
		stack = (uint8_t)y;
		stack_6 = x >> 8;
		stack_5 = (uint8_t)x;
		sum = ((uint32_t)stack_6 << 8) | stack_5;
		watchdog_read = io_read8(watchdog_port);
		remaining_reads = (((uint32_t)stack_4 << 8) | stack) - 1u;
		reads_left = remaining_reads;
	} while (remaining_reads != 0u);
	output = board_output | 0x20u;
	board_output = output;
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

	line_offset = (uint32_t)rom_check_line << 1;
	place = TABLE16(graphics_rom_result_places, (int8_t)line_offset);
	if (sum != TABLE16(graphics_rom_sums, (int8_t)line_offset))
		return test_print_rom_bad(sum, place);
	return test_print_rom_ok(sum, place);
}

/* Prints OK and the sum, and moves to the next result's line */
uint16_t test_print_rom_ok(uint16_t sum, uint16_t place)
{
	uint8_t a = 0, b = 0;
	uint16_t d = 0, place_2 = 0;
	uint16_t printed_sum = 0;
	uint16_t letter_o_place = 0, letter_k_place = 0;

	io_write8(place - 0x2000u, 0u);
	letter_o_place = place;
	place = letter_o_place + 1u;
	io_write8(letter_o_place, 0x1Fu);
	mem_write8(place - 0x2000u, 0u);
	letter_k_place = place;
	mem_write8(letter_k_place, 0x1Bu);
	hex_colour = 0u;
	place = letter_k_place + 2u;
	printed_sum = sum;
	place_2 = place + 2u;
	d = printed_sum;
	d = vector_print_hex_word(place_2, d);
	a = (uint8_t)(d >> 8);
	b = (uint8_t)d;
	rom_check_line++;
	d = ((uint32_t)a << 8) | b;
	return d;
}

/* Prints BAD (in colour 40) and the sum, and moves to the next result's line */
uint16_t test_print_rom_bad(uint16_t sum, uint16_t place)
{
	uint8_t a = 0, b = 0;
	uint16_t d = 0, place_2 = 0;
	uint16_t printed_sum = 0;
	uint16_t letter_b_place = 0, letter_a_place = 0, letter_d_place = 0;

	io_write8(place - 0x2000u, 0x40u);
	letter_b_place = place;
	place = letter_b_place + 1u;
	io_write8(letter_b_place, 0x12u);
	mem_write8(place - 0x2000u, 0x40u);
	letter_a_place = place;
	place = letter_a_place + 1u;
	mem_write8(letter_a_place, 0x11u);
	mem_write8(place - 0x2000u, 0x40u);
	letter_d_place = place;
	mem_write8(letter_d_place, 0x14u);
	hex_colour = 0x40u;
	printed_sum = sum;
	place_2 = letter_d_place + 3u;
	d = printed_sum;
	d = vector_print_hex_word(place_2, d);
	a = (uint8_t)(d >> 8);
	b = (uint8_t)d;
	rom_check_line++;
	d = ((uint32_t)a << 8) | b;
	return d;
}

/* The select screen's countdown: while 49D7 or 49DF is 2 (a seat still choosing), counts the BCD time at
   480A down a second each 60 frames and shows it at 4A00 and 4A07, and when it runs out sets 4A32 and
   4A35 to 10; then moves step_subphase (4805) on with 4872 set */
uint16_t game_start_count_down(uint16_t x)
{
	uint32_t carry = 0, half_carry = 0;
	uint8_t a = 0;

	if (marge_state != 2u && homer_state != 2u)
	{
		step_subphase++;
		scene_running = 1u;
		return x;
	}
	step_timer = (step_timer & 0xFFu) | (((uint8_t)(step_timer >> 8u) + 1u & 0xFFu) << 8u);
	if ((uint8_t)(step_timer >> 8u) >= 0x3Cu)
	{
		step_timer &= 0xFFu;
		a = (uint8_t)(scene_timer >> 8u);
		half_carry = ((uint8_t)(a ^ 0x99u ^ (a - 0x67u)) >> 4) & 1u;
		carry = (uint8_t)(a - 0x67u) < a;
		a = konami_daa((uint8_t)(a - 0x67u), half_carry, carry);
		scene_timer = (scene_timer & 0xFFu) | ((a & 0xFFu) << 8u);
		if ((int8_t)a < 0)
		{
			seat_inputs(2) = 0x10u;
			seat_inputs(5) = 0x10u;
			step_subphase++;
			scene_running = 1u;
			return x;
		}
	}
	a = (uint8_t)(scene_timer >> 8u);
	unk_4A00 = a;
	unk_4A07 = a;
	return game_start_set_up_portraits();
}

/* Sets up the select screen: each seat's cursor (game_start_set_up_seat, the records at 7E5B), the four
   characters' portraits (4F80 + C0 x character) cleared, then those seat_characters names marked chosen
   (01 = 1, or 2 when [06] of its seat's record is 3) */
uint16_t game_start_set_up_portraits(void)
{
	uint8_t a = 0;
	uint16_t object = 0, portrait_seat = 0, x = 0, y = 0;
	uint8_t stack = 0;
	uint8_t t1 = 0, t3 = 0, t5 = 0;
	uint16_t t2 = 0, t4 = 0, status = 0;

	stack = 0u;
	do
	{
		portrait_seat = portrait_seat_records[(int8_t)((uint8_t)((uint32_t)stack << 1)) / 2];
		game_start_set_up_seat(portrait_seat);
		stack = stack + 1u;
	} while (stack != 2u);
	object = OBJECT_ADDRESS(14);
	unk_48F0 = 4u;
	do
	{
		OBJECT(object)->type = 0;
		object += 0xC0u;
		t1 = unk_48F0;
		unk_48F0 = t1 - 1u;
	} while (t1 != 1u);
	y = seat_characters_ADDRESS;
	unk_48F0 = 0u;
	do
	{
		t2 = y;
		y = t2 + 1u;
		t3 = mem_read8(t2);
		a = t3;
		if ((int8_t)t3 >= 0)
		{
			t4 = a * 0xC0u;
			x = OBJECT_ADDRESS(14) + t4;
			status = PORTRAIT_SEAT(portrait_seat_records[(int8_t)((uint8_t)((uint32_t)unk_48F0 << 1)) / 2])->status;
			if (mem_read8(status) == 3u)
			{
				mem_write8(x + 1u, 2u);
				t5 = mem_read8(x + 0x31u);
				if ((int8_t)t5 >= 0)
					mem_write8(x + 0x31u, 0u);
			}
			else
				mem_write8(x + 1u, 1u);
		}
		unk_48F0++;
	} while (unk_48F0 != 2u);
	return game_start_run_portraits_2p();
}

/* For a seat (its record at X) with a character ([04,X]), starts the object its record points to (02,X:
   bytes 00 and 06 to 80) at that character's place (0C, from the table at 7E6F) */
void game_start_set_up_seat(uint16_t portrait_seat)
{
	uint16_t object = 0;
	uint16_t character = 0, cursor = 0, character_2 = 0, t1 = 0;

	character = PORTRAIT_SEAT(portrait_seat)->character;
	if ((int8_t)mem_read8(character) >= 0)
	{
		cursor = PORTRAIT_SEAT(portrait_seat)->cursor;
		object = cursor;
		OBJECT(object)->flags = 0x80u;
		OBJECT(object)->animation_flags = 0x80u;
		character_2 = PORTRAIT_SEAT(portrait_seat)->character;
		t1 = portrait_cursor_x[(int8_t)((uint8_t)((uint32_t)mem_read8(character_2) << 1)) / 2];
		OBJECT(object)->x = t1;
	}
}

/* Unused: B = the bit of the character at [ */
void unused_seat_character_bit(uint16_t x)
{
	uint8_t a = 0;
	uint16_t t1 = 0;

	t1 = mem_read16(x + 4u);
	a = mem_read8(t1);
	while (a != 0u)
	{
		a--;
	}
}

/* Runs the portrait's state (02,X) through the table at 7E01 */
void portrait_run_state(uint16_t object, uint16_t u)
{
	uint8_t state = 0;

	for (;;)
	{
		state = OBJECT(object)->state;
		switch ((int8_t)(uint8_t)((uint32_t)state << 1))
		{
		case 0:
			portrait_animate_in(object);
			return;
		case 2:
			portrait_blink_now_and_then_2p(object);
			return;
		case 4:
			portrait_wait_animation_2p(object);
			return;
		case -4:
		case 6:
			continue;
		case 8:
			break;
		case -2:
			portrait_select_state(object, u);
			return;
		}
		break;
	}
	portrait_come_alive_2p(object, u);
}

/* The portrait's first animation: a frame each 2 (its frame 29,X up to 16, shown at 05), then 60,X set
   to 80 and its state (02,X) moved on */
void portrait_animate_in(uint16_t object)
{
	uint8_t frame = 0;
	uint8_t t1 = 0, portrait_frame = 0, portrait_frame_2 = 0, state = 0;

	t1 = OBJECT(object)->portrait.frame_wait;
	OBJECT(object)->portrait.frame_wait = t1 - 1u;
	if (t1 != 1u)
		return;
	OBJECT(object)->portrait.frame_wait = 2u;
	portrait_frame = OBJECT(object)->portrait.portrait_frame;
	OBJECT(object)->portrait.portrait_frame = portrait_frame + 1u;
	portrait_frame_2 = OBJECT(object)->portrait.portrait_frame;
	frame = portrait_frame_2;
	if (frame == 0x16u)
	{
		OBJECT(object + 0x60u)->flags = 0x80u;
		state = OBJECT(object)->state;
		OBJECT(object)->state = state + 1u;
	}
	OBJECT(object)->animation = frame | 0x80u;
}

/* Runs the portrait's select state (31,X) through the table at 7E09 */
void portrait_select_state(uint16_t object, uint16_t u)
{
	uint8_t blocked = 0;

	for (;;)
	{
		blocked = OBJECT(object)->blocked;
		switch ((int8_t)(uint8_t)((uint32_t)blocked << 1))
		{
		case 0:
			break;
		case -12:
		case -2:
			portrait_run_state(object, u);
			return;
		case -10:
			continue;
		case -8:
			portrait_animate_in(object);
			return;
		case -6:
			portrait_blink_now_and_then_2p(object);
			return;
		case -4:
			portrait_wait_animation_2p(object);
			return;
		}
		break;
	}
	portrait_come_alive_2p(object, u);
}
