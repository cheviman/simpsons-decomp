/**
 *    Name:        board/menu.c
 *    Description: the test mode's page runner: what only the arcade's board needs, not built
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "board/board.h"

/* The MANUAL TEST MENU page, by its step */
void test_menu_page(uint16_t scroll_fraction_left)
{
	uint32_t line_chosen = 0;
	uint16_t ignored16 = 0, setting = 0;

	switch ((uint16_t)(test_menu_page_steps_ADDRESS + (int8_t)(ram.test_page_step << 1)))
	{
	case test_menu_page_steps_ADDRESS:
		test_menu_open(&ignored16, &line_chosen);
		return;
	case 0x6049u:
	case 0x60CBu:
	case 0x60F4u:
	case 0x62CBu:
		test_menu_update(&ignored16, &line_chosen);
		return;
	case test_rom_check_page_steps_ADDRESS:
		test_rom_check_open(test_menu_page_steps_ADDRESS);
		return;
	case 0x60A3u:
		test_rom_check_run(&ignored16, &line_chosen);
		return;
	case test_screen_check_page_steps_ADDRESS:
		test_screen_check_draw(&ignored16, &line_chosen);
		return;
	case test_color_check_page_steps_ADDRESS:
		test_color_check_draw(&ignored16, &line_chosen);
		return;
	case test_io_check_page_steps_ADDRESS:
		test_io_check_open(test_menu_page_steps_ADDRESS, &ignored16, &line_chosen);
		return;
	case 0x617Fu:
		test_io_check_run(&ignored16, &line_chosen);
		return;
	case test_music_page_steps_ADDRESS:
		test_music_open(test_menu_page_steps_ADDRESS);
		return;
	case 0x621Du:
		test_music_first_choice(&ignored16, &line_chosen);
		return;
	case 0x621Fu:
		test_music_choice(&scroll_fraction_left, &line_chosen);
		return;
	case 0x6221u:
		test_music_replay(&ignored16, &line_chosen);
		return;
	case test_sound_page_steps_ADDRESS:
		test_sound_open(test_menu_page_steps_ADDRESS);
		return;
	case 0x6279u:
		test_sound_first_choice(&ignored16, &line_chosen);
		return;
	case 0x627Bu:
		test_sound_choice(&scroll_fraction_left, &line_chosen);
		return;
	case 0x627Du:
		test_sound_replay(&ignored16, &line_chosen);
		return;
	case test_options_page_steps_ADDRESS:
		test_options_open(&ignored16, &line_chosen);
		return;
	case test_choose_setting_steps_ADDRESS:
		setting = (uint16_t)leftover_y;
		test_choose_setting_open(test_menu_page_steps_ADDRESS, setting, &scroll_fraction_left, &line_chosen);
		return;
	case 0x642Du:
		setting = (uint16_t)leftover_y;
		test_choose_setting_run(setting, &scroll_fraction_left, &line_chosen);
		return;
	case test_factory_setting_page_steps_ADDRESS:
		test_factory_setting_apply(test_menu_page_steps_ADDRESS, &ignored16, &line_chosen);
		return;
	case 0x646Fu:
		test_factory_setting_wait(&ignored16, &line_chosen);
		return;
	}
}

/* Unused: prints a word as four hex digits. */
void unused_test_print_hex_word(uint16_t tiles, uint16_t printed_word)
{
	uint16_t value = 0;
	uint8_t word_low_byte = 0, word_high_byte = 0;

	word_high_byte = printed_word >> 8;
	word_low_byte = (uint8_t)printed_word;
	value = word_high_byte << 8;
	test_print_hex(&tiles, &value);
	value = word_low_byte << 8;
	test_print_hex(&tiles, &value);
}
