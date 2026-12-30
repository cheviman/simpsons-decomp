/**
 *    Name:        test_mode/rom_check.c
 *    Description: the ROM check page
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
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

	step_offset = ram.rom_check_step << 1;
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
		step_and_line = (menu_line & 0xFFu) | (step_offset << 8);
		test_rom_check_done();
		return step_and_line;
	}
	unreachable();
}

/* Clears the check's variables and asks the sound program to sum its ROM */
uint16_t test_rom_check_start(void)
{
	uint8_t sound_cpu_answer_high = 0, sound_cpu_answer_low = 0;
	uint16_t ignored16 = 0, sound_cpu_answer = 0, sound_cpu_result = 0;

	fill_bytes(ADDRESS(&ram.rom_check_step), 0u, 0x10u);
	vector_print_game_text(0xCu);
	vector_ask_sound_cpu_check(&ignored16, &sound_cpu_answer);
	sound_cpu_answer_high = (uint8_t)(sound_cpu_answer >> 8);
	sound_cpu_answer_low = (uint8_t)sound_cpu_answer;
	sound_cpu_answer_high &= 0x80u;
	ram.rom_check_no_sound_cpu = sound_cpu_answer_high;
	if (sound_cpu_answer_high == 0u)
	{
		sound_cpu_answer = start_sample_rom_check();
		sound_cpu_answer_high = (uint8_t)(sound_cpu_answer >> 8);
		sound_cpu_answer_low = (uint8_t)sound_cpu_answer;
	}
	ram.rom_check_step++;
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
	ram.tile_rom_address = 0u;
	set_tile_pages(0x10u, 0x32u);
	test_sum_tile_rom(&sum, &ignored16);
	ram.tile_rom_address = 0u;
	set_tile_pages(0x54u, 0x76u);
	test_sum_tile_rom(&sum, &output_and_rom_byte);
	chip_offset = ram.rom_check_chip << 1;
	tile_sum_place = WORD_VARIABLE(ADDRESS(&ram.rom_check_tile_sums) + (int8_t)chip_offset);
	tile_sum_place->value = sum;
	ram.rom_check_chip++;
	ram.rom_check_step++;
	chip_and_rom_byte = (output_and_rom_byte & 0xFFu) | (chip_offset << 8);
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
	set_tile_pages(0x10u, 0x32u);
	ram.rom_check_chip = 0u;
	ram.rom_check_step++;
	step_result = (check_result & 0xFFu) | 0x3200u;
	return step_result;
}

/* Sums one sprite ROM and checks it */
uint16_t test_rom_check_sum_sprites(void)
{
	uint16_t handed_line = 0, sum = 0;
	uint8_t passes_to_go = 0;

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

/* Prints the result of the sound ROM at 6G and the sum the sound program reports */
uint16_t test_rom_check_6g(uint16_t menu_line)
{
	uint32_t answered = 0;
	uint8_t answer_bits = 0, no_sound_cpu = 0;
	uint16_t answer = 0, handed_line = 0, sample_sum = 0;
	uint8_t sound_cpu_missing = 0;

	sound_cpu_missing = ram.rom_check_no_sound_cpu;
	if (sound_cpu_missing != 0u)
	{
		ram.rom_check_step++;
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
	vector_ask_sound_cpu_check(&sample_sum, &answer);
	answer_bits = (uint8_t)(answer >> 8);
	if ((answer_bits & 4u) != 0u)
	{
		menu_line = test_print_rom_bad(sample_sum, 0x251Fu);
		no_sound_cpu = (uint8_t)(menu_line >> 8);
		ram.rom_check_step++;
		menu_line = (menu_line & 0xFFu) | (no_sound_cpu << 8);
		return menu_line;
	}
	handed_line = test_print_rom_ok(sample_sum, 0x251Fu);
	ram.rom_check_step++;
	return handed_line;
}

/* Prints the result of the sound ROM at 7G and the sum the sound program reports */
uint16_t test_rom_check_7g(uint16_t menu_line)
{
	uint8_t answer_bits = 0, no_sound_cpu = 0;
	uint16_t answer = 0, handed_line = 0, sample_sum = 0;
	uint8_t sound_cpu_missing = 0;

	sound_cpu_missing = ram.rom_check_no_sound_cpu;
	if (sound_cpu_missing != 0u)
	{
		ram.rom_check_step++;
		menu_line = (menu_line & 0xFFu) | (sound_cpu_missing << 8);
		return menu_line;
	}
	check_sample_rom_1d();
	vector_ask_sound_cpu_check(&sample_sum, &answer);
	answer_bits = (uint8_t)(answer >> 8);
	if ((answer_bits & 8u) != 0u)
	{
		menu_line = test_print_rom_bad(sample_sum, 0x259Fu);
		no_sound_cpu = (uint8_t)(menu_line >> 8);
		ram.rom_check_step++;
		menu_line = (menu_line & 0xFFu) | (no_sound_cpu << 8);
		return menu_line;
	}
	handed_line = test_print_rom_ok(sample_sum, 0x259Fu);
	ram.rom_check_step++;
	return handed_line;
}

/* The check's last step: nothing more */
void test_rom_check_done(void)
{
}

/* Compares a graphics ROM's sum with the right one and prints OK or BAD */
uint16_t test_check_rom_sum(uint16_t sum)
{
	uint8_t line_offset = 0;
	uint16_t place = 0;

	line_offset = ram.rom_check_line << 1;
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
	ram.hex_colour = 0u;
	place += 2u;
	place_2 = place + 2u;
	handed_value = vector_print_hex_word(place_2, sum);
	ram.rom_check_line++;
	return handed_value;
}

/* Prints BAD (in colour 40) and the sum, and moves to the next result's line */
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
	ram.hex_colour = 0x40u;
	place_2 = place + 3u;
	handed_value = vector_print_hex_word(place_2, sum);
	ram.rom_check_line++;
	return handed_value;
}
