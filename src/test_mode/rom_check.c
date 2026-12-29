/**
 *    Name:        test_mode/rom_check.c
 *    Description: the ROM check page
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Runs the ROM check's step */
uint16_t test_rom_check_step(uint16_t menu_line)
{
	uint8_t step_offset = 0;
	uint16_t step_and_line = 0;

	step_offset = (uint32_t)ram.rom_check_step << 1;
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
		return test_rom_check_6g(menu_line);
	case 22:
		return test_rom_check_7g(menu_line);
	case 24:
		step_and_line = (menu_line & 0xFFu) | ((uint32_t)step_offset << 8);
		test_rom_check_done();
		return step_and_line;
	}
	unreachable();
}

/* Clears the check's variables and asks the sound CPU to sum its ROM */
uint16_t test_rom_check_start(void)
{
	uint8_t answer_low = 0, no_sound_cpu = 0;
	uint16_t clear_from = 0, clear_to = 0, count = 0, ignored16 = 0, sound_cpu_answer = 0, sound_cpu_result = 0, text_number = 0;

	clear_from = ADDRESS(&ram.rom_check_step);
	clear_to = ADDRESS(&ram.rom_check_chip);
	ram.rom_check_step = 0u;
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
	vector_ask_sound_cpu_check(&ignored16, &sound_cpu_answer);
	no_sound_cpu = (uint8_t)(sound_cpu_answer >> 8);
	answer_low = (uint8_t)sound_cpu_answer;
	no_sound_cpu &= 0x80u;
	ram.rom_check_no_sound_cpu = no_sound_cpu;
	if (no_sound_cpu == 0u)
	{
		sound_cpu_answer = start_sample_rom_check();
		no_sound_cpu = (uint8_t)(sound_cpu_answer >> 8);
		answer_low = (uint8_t)sound_cpu_answer;
	}
	ram.rom_check_step++;
	sound_cpu_result = ((uint32_t)no_sound_cpu << 8) | answer_low;
	return sound_cpu_result;
}

/* Sums a quarter of the tile ROMs (both banks of the K052109) */
uint16_t test_rom_check_sum_tiles(void)
{
	uint8_t chip_offset = 0;
	uint16_t chip_and_rom_byte = 0, ignored16 = 0, output_and_rom_byte = 0, sum = 0;

	sum = 0u;
	ram.tile_rom_address = 0u;
	io_write8(tile_chip_banks_0_1, 0x10u);
	io_write8(tile_chip_banks_2_3, 0x32u);
	test_sum_tile_rom(&sum, &ignored16);
	ram.tile_rom_address = 0u;
	io_write8(tile_chip_banks_0_1, 0x54u);
	io_write8(tile_chip_banks_2_3, 0x76u);
	test_sum_tile_rom(&sum, &output_and_rom_byte);
	chip_offset = (uint32_t)ram.rom_check_chip << 1;
	mem_write16(ADDRESS(&ram.rom_check_tile_sums) + (int8_t)chip_offset, sum);
	ram.rom_check_chip++;
	ram.rom_check_step++;
	chip_and_rom_byte = (output_and_rom_byte & 0xFFu) | ((uint32_t)chip_offset << 8);
	return chip_and_rom_byte;
}

/* Checks the two tile ROMs' sums and prints them */
uint16_t test_rom_check_tiles_result(void)
{
	uint16_t check_result = 0, step_result = 0, sum = 0;
	uint16_t tile_sum = 0, tile_sum_4 = 0;

	tile_sum = ELEMENT(ram.rom_check_tile_sums, 1);
	sum = ELEMENT(ram.rom_check_tile_sums, 0) + tile_sum;
	test_check_rom_sum(sum);
	tile_sum_4 = ELEMENT(ram.rom_check_tile_sums, 3);
	sum = ELEMENT(ram.rom_check_tile_sums, 2) + tile_sum_4;
	check_result = test_check_rom_sum(sum);
	io_write8(tile_chip_banks_0_1, 0x10u);
	io_write8(tile_chip_banks_2_3, 0x32u);
	ram.rom_check_chip = 0u;
	ram.rom_check_step++;
	step_result = (check_result & 0xFFu) | 0x3200u;
	return step_result;
}

/* Sums one sprite ROM through the K053246 and checks it */
uint16_t test_rom_check_sum_sprites(void)
{
	uint8_t sprite_control = 0;
	uint16_t handed_line = 0, sum = 0;
	uint8_t passes_to_go = 0;

	sprite_control = ram.sprite_chip_control & 0xEFu;
	ram.sprite_chip_control = sprite_control;
	io_write8(sprite_chip_control_register, sprite_control);
	sum = 0u;
	ram.sprite_rom_address = 0u;
	ram.sprite_rom_address_bottom = sprite_rom_read_banks[(int8_t)ram.rom_check_chip];
	ram.sprite_rom_passes_left = 8u;
	do
	{
		sum = test_sum_sprite_rom(sum);
		passes_to_go = ram.sprite_rom_passes_left;
		ram.sprite_rom_passes_left = passes_to_go - 1u;
	} while (passes_to_go != 1u);
	handed_line = test_check_rom_sum(sum);
	ram.rom_check_chip++;
	ram.rom_check_step++;
	return handed_line;
}

/* Prints the sound board's 6G result and sum the sound CPU reports */
uint16_t test_rom_check_6g(uint16_t menu_line)
{
	uint32_t answered = 0;
	uint8_t answer_bits = 0, no_sound_cpu = 0, sprite_control = 0;
	uint16_t answer = 0, handed_line = 0, place = 0, sample_sum = 0;
	uint8_t sound_cpu_missing = 0;

	sprite_control = ram.sprite_chip_control | 0x10u;
	ram.sprite_chip_control = sprite_control;
	io_write8(sprite_chip_control_register, sprite_control);
	sound_cpu_missing = ram.rom_check_no_sound_cpu;
	no_sound_cpu = sound_cpu_missing;
	if (sound_cpu_missing != 0u)
	{
		ram.rom_check_step++;
		menu_line = (menu_line & 0xFFu) | ((uint32_t)no_sound_cpu << 8);
		return menu_line;
	}
	sample_rom_check_answered(&menu_line, &answered);
	if (answered == 0u)
	{
		menu_line = (menu_line & 0xFFu) | ((uint32_t)no_sound_cpu << 8);
		return menu_line;
	}
	check_sample_rom_1f();
	vector_ask_sound_cpu_check(&sample_sum, &answer);
	answer_bits = (uint8_t)(answer >> 8);
	place = 0x251Fu;
	if ((answer_bits & 4u) != 0u)
	{
		menu_line = test_print_rom_bad(sample_sum, place);
		no_sound_cpu = (uint8_t)(menu_line >> 8);
		ram.rom_check_step++;
		menu_line = (menu_line & 0xFFu) | ((uint32_t)no_sound_cpu << 8);
		return menu_line;
	}
	handed_line = test_print_rom_ok(sample_sum, place);
	ram.rom_check_step++;
	return handed_line;
}

/* Prints the sound board's 7G result and sum the sound CPU reports */
uint16_t test_rom_check_7g(uint16_t menu_line)
{
	uint8_t answer_bits = 0, no_sound_cpu = 0;
	uint16_t answer = 0, handed_line = 0, place = 0, sample_sum = 0;
	uint8_t sound_cpu_missing = 0;

	sound_cpu_missing = ram.rom_check_no_sound_cpu;
	no_sound_cpu = sound_cpu_missing;
	if (sound_cpu_missing != 0u)
	{
		ram.rom_check_step++;
		menu_line = (menu_line & 0xFFu) | ((uint32_t)no_sound_cpu << 8);
		return menu_line;
	}
	check_sample_rom_1d();
	vector_ask_sound_cpu_check(&sample_sum, &answer);
	answer_bits = (uint8_t)(answer >> 8);
	place = 0x259Fu;
	if ((answer_bits & 8u) != 0u)
	{
		menu_line = test_print_rom_bad(sample_sum, place);
		no_sound_cpu = (uint8_t)(menu_line >> 8);
		ram.rom_check_step++;
		menu_line = (menu_line & 0xFFu) | ((uint32_t)no_sound_cpu << 8);
		return menu_line;
	}
	handed_line = test_print_rom_ok(sample_sum, place);
	ram.rom_check_step++;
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
	uint8_t saved_output = 0;
	uint8_t watchdog_read = 0, pages_to_go = 0;
	uint16_t remaining_bytes = 0;

	disable_irq();
	io_write8(tile_chip_irq_control, 0xFBu);
	disable_firq();
	control = ram.board_control & ~4u;
	ram.board_control = control;
	io_write8(board_control_register, control);
	ram.tile_rom_pages_left = 0x40u;
	do
	{
		io_write8(0x1E00u, ram.tile_rom_page);
		rom_place = 0x2000u + (int8_t)ram.rom_check_chip;
		bytes_left = 0x800u;
		output = ram.board_output | 8u;
		ram.board_output = output;
		io_write8(board_output_register, output);
		do
		{
			watchdog_read = io_read8(watchdog_port);
			rom_byte = mem_read8(rom_place);
			*p_sum += rom_byte;
			rom_place += 4u;
			remaining_bytes = bytes_left - 1u;
			bytes_left = remaining_bytes;
		} while (remaining_bytes != 0u);
		output = ram.board_output & ~8u;
		ram.board_output = output;
		io_write8(board_output_register, output);
		ram.tile_rom_page++;
		pages_to_go = ram.tile_rom_pages_left;
		ram.tile_rom_pages_left = pages_to_go - 1u;
	} while (pages_to_go != 1u);
	enable_irq();
	leftover_y = bytes_left;
	take_interrupts();
	saved_output = output;
	io_write8(tile_chip_irq_control, 0xFFu);
	enable_firq();
	leftover_y = bytes_left;
	take_interrupts();
	control = ram.board_control | 4u;
	ram.board_control = control;
	io_write8(board_control_register, control);
	*p_output_and_rom_byte = ((uint32_t)saved_output << 8) | rom_byte;
}

/* Adds up 10000 words of a sprite ROM through the K053246, interrupts off */
uint16_t test_sum_sprite_rom(uint16_t sum)
{
	uint8_t control = 0, output = 0;
	uint16_t reads_left = 0;
	uint8_t address_high = 0, first_byte = 0, second_byte = 0, watchdog_read = 0;
	uint16_t remaining_reads = 0;
	uint32_t next_address = 0;

	reads_left = 0u;
	disable_irq();
	io_write8(tile_chip_irq_control, 0xFBu);
	disable_firq();
	control = ram.board_control & ~4u;
	ram.board_control = control;
	io_write8(board_control_register, control);
	output = ram.board_output & 0xDFu;
	ram.board_output = output;
	io_write8(board_output_register, output);
	do
	{
		address_high = ram.sprite_rom_address_high;
		io_write8(sprite_chip_rom_high, address_high);
		io_write8(sprite_chip_rom_middle, ram.sprite_rom_address_middle);
		io_write8(sprite_chip_rom_bottom, ram.sprite_rom_address_bottom);
		first_byte = io_read8(sprite_chip_rom_first_byte);
		second_byte = io_read8(sprite_chip_rom_second_byte);
		sum = sum + first_byte + second_byte;
		next_address = (((uint32_t)address_high << 16) | ram.sprite_rom_address_low) + 4u;
		ram.sprite_rom_address_low = ((uint32_t)((uint16_t)next_address >> 8) << 8) | (uint8_t)next_address;
		ram.sprite_rom_address_high = next_address >> 16;
		watchdog_read = io_read8(watchdog_port);
		remaining_reads = reads_left - 1u;
		reads_left = remaining_reads;
	} while (remaining_reads != 0u);
	output = ram.board_output | 0x20u;
	ram.board_output = output;
	io_write8(board_output_register, output);
	enable_irq();
	leftover_y = reads_left;
	take_interrupts();
	io_write8(tile_chip_irq_control, 0xFFu);
	enable_firq();
	leftover_y = reads_left;
	take_interrupts();
	control = ram.board_control | 4u;
	ram.board_control = control;
	io_write8(board_control_register, control);
	return sum;
}

/* Compares a graphics ROM's sum with the right one and prints OK or BAD */
uint16_t test_check_rom_sum(uint16_t sum)
{
	uint8_t line_offset = 0;
	uint16_t place = 0;

	line_offset = (uint32_t)ram.rom_check_line << 1;
	place = TABLE16(graphics_rom_result_places, (int8_t)line_offset);
	if (sum != TABLE16(graphics_rom_sums, (int8_t)line_offset))
		return test_print_rom_bad(sum, place);
	return test_print_rom_ok(sum, place);
}

/* Prints OK and the sum, and moves to the next result's line */
uint16_t test_print_rom_ok(uint16_t sum, uint16_t place)
{
	uint8_t sum_high = 0, sum_low = 0;
	uint16_t handed_value = 0, place_2 = 0, printed_sum_word = 0;
	uint16_t printed_sum = 0;
	uint16_t letter_o_place = 0, letter_k_place = 0;

	io_write8(place - 0x2000u, 0u);
	letter_o_place = place;
	place = letter_o_place + 1u;
	io_write8(letter_o_place, 0x1Fu);
	mem_write8(place - 0x2000u, 0u);
	letter_k_place = place;
	mem_write8(letter_k_place, 0x1Bu);
	ram.hex_colour = 0u;
	place = letter_k_place + 2u;
	printed_sum = sum;
	place_2 = place + 2u;
	handed_value = printed_sum;
	handed_value = vector_print_hex_word(place_2, handed_value);
	sum_high = (uint8_t)(handed_value >> 8);
	sum_low = (uint8_t)handed_value;
	ram.rom_check_line++;
	printed_sum_word = ((uint32_t)sum_high << 8) | sum_low;
	return printed_sum_word;
}

/* Prints BAD (in colour 40) and the sum, and moves to the next result's line */
uint16_t test_print_rom_bad(uint16_t sum, uint16_t place)
{
	uint8_t sum_high = 0, sum_low = 0;
	uint16_t handed_value = 0, place_2 = 0, printed_sum_word = 0;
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
	ram.hex_colour = 0x40u;
	printed_sum = sum;
	place_2 = letter_d_place + 3u;
	handed_value = printed_sum;
	handed_value = vector_print_hex_word(place_2, handed_value);
	sum_high = (uint8_t)(handed_value >> 8);
	sum_low = (uint8_t)handed_value;
	ram.rom_check_line++;
	printed_sum_word = ((uint32_t)sum_high << 8) | sum_low;
	return printed_sum_word;
}
