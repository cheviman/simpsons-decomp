/**
 *    Name:        test_mode/options.c
 *    Description: start buttons and the coin/game options
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-11-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* The 7 START BUTTON page: with or without start buttons (which turns the premium start off) */
void test_start_buttons_page(void)
{
	uint32_t setting_chosen = 0;
	uint8_t choice = 0, value = 0;
	uint16_t setting = 0, text_and_choice = 0;

	setting = 0x5A60u;
	text_and_choice = 7u;
	test_choose_setting(setting, &text_and_choice, &setting_chosen);
	choice = (uint8_t)text_and_choice;
	if (setting_chosen == 0u || choice == 0u)
		return;
	setting = 0x5A62u;
	value = 0u;
	test_write_setting(setting, value);
	test_premium_start = 0u;
}

/* The 8 COIN/GAME OPTIONS page, by its step */
void test_options_page_4p(uint16_t scroll_fraction_left)
{
	uint32_t carry = 0;
	uint16_t ignored16 = 0, page_steps = 0, setting = 0;

	page_steps = test_options_page_steps_ADDRESS_4p;
	switch ((uint16_t)(page_steps + (int8_t)((uint32_t)test_page_step << 1)))
	{
	case test_menu_page_steps_ADDRESS:
		test_menu_open_4p(&ignored16, &carry);
		return;
	case 0x6049u:
	case 0x60CBu:
	case 0x60F4u:
	case 0x62CBu:
		test_menu_update_4p(&ignored16, &carry);
		return;
	case test_rom_check_page_steps_ADDRESS_4p:
		test_rom_check_open(page_steps);
		return;
	case 0x60A3u:
		test_rom_check_run(&ignored16, &carry);
		return;
	case test_screen_check_page_steps_ADDRESS_4p:
		test_screen_check_draw(&ignored16, &carry);
		return;
	case test_color_check_page_steps_ADDRESS_4p:
		test_color_check_draw(&ignored16, &carry);
		return;
	case test_io_check_page_steps_ADDRESS_4p:
		test_io_check_open_4p(page_steps, &ignored16, &carry);
		return;
	case 0x617Fu:
		test_io_check_run_4p(&ignored16, &carry);
		return;
	case test_music_page_steps_ADDRESS_4p:
		test_music_open(page_steps);
		return;
	case 0x621Du:
		test_music_first_choice(&ignored16, &carry);
		return;
	case 0x621Fu:
		test_music_choice(&scroll_fraction_left, &carry);
		return;
	case 0x6221u:
		test_music_replay(&ignored16, &carry);
		return;
	case test_sound_page_steps_ADDRESS_4p:
		test_sound_open(page_steps);
		return;
	case 0x6279u:
		test_sound_first_choice(&ignored16, &carry);
		return;
	case 0x627Bu:
		test_sound_choice(&scroll_fraction_left, &carry);
		return;
	case 0x627Du:
		test_sound_replay(&ignored16, &carry);
		return;
	case test_options_page_steps_ADDRESS_4p:
		test_options_open_4p(&ignored16, &carry);
		return;
	case test_choose_setting_steps_ADDRESS_4p:
		setting = (uint16_t)leftover_y;
		test_choose_setting_open(page_steps, setting, &scroll_fraction_left, &carry);
		return;
	case 0x642Du:
		setting = (uint16_t)leftover_y;
		test_choose_setting_run(setting, &scroll_fraction_left, &carry);
		return;
	case test_factory_setting_page_steps_ADDRESS_4p:
		test_factory_setting_apply_4p(page_steps, &ignored16, &carry);
		return;
	case 0x646Fu:
		test_factory_setting_wait(&ignored16, &carry);
		return;
	}
}

/* The 8 COIN/GAME OPTIONS page, by its step */
void test_options_page_2p(uint16_t scroll_fraction_left)
{
	uint32_t carry = 0;
	uint16_t ignored16 = 0, page_steps = 0, setting = 0;

	page_steps = test_options_page_steps_ADDRESS_2p;
	switch ((uint16_t)(page_steps + (int8_t)((uint32_t)test_page_step << 1)))
	{
	case test_menu_page_steps_ADDRESS:
		test_menu_open_2p(&ignored16, &carry);
		return;
	case 0x6049u:
	case 0x60CAu:
	case 0x60F3u:
	case 0x62ADu:
		test_menu_update_2p(&ignored16, &carry);
		return;
	case test_rom_check_page_steps_ADDRESS_2p:
		test_rom_check_open(page_steps);
		return;
	case 0x60A2u:
	case 0x62FBu:
		test_rom_check_run(&ignored16, &carry);
		return;
	case test_screen_check_page_steps_ADDRESS_2p:
		test_screen_check_draw(&ignored16, &carry);
		return;
	case test_color_check_page_steps_ADDRESS_2p:
		test_color_check_draw(&ignored16, &carry);
		return;
	case test_io_check_page_steps_ADDRESS_2p:
		test_io_check_open_2p(page_steps);
		return;
	case 0x617Eu:
		test_io_check_run_2p(&ignored16, &carry);
		return;
	case test_music_page_steps_ADDRESS_2p:
		test_music_open(page_steps);
		return;
	case 0x61FFu:
		test_music_first_choice(&ignored16, &carry);
		return;
	case 0x6201u:
		test_music_choice(&scroll_fraction_left, &carry);
		return;
	case 0x6203u:
		test_music_replay(&ignored16, &carry);
		return;
	case test_sound_page_steps_ADDRESS_2p:
		test_sound_open(page_steps);
		return;
	case 0x625Bu:
		test_sound_first_choice(&ignored16, &carry);
		return;
	case 0x625Du:
		test_sound_choice(&scroll_fraction_left, &carry);
		return;
	case 0x625Fu:
		test_sound_replay(&ignored16, &carry);
		return;
	case test_options_page_steps_ADDRESS_2p:
		test_options_open_by_coin_mechanism(&ignored16, &carry);
		return;
	case test_choose_setting_steps_ADDRESS_2p:
		setting = (uint16_t)leftover_y;
		test_choose_setting_open(page_steps, setting, &scroll_fraction_left, &carry);
		return;
	case 0x6451u:
		setting = (uint16_t)leftover_y;
		test_choose_setting_run(setting, &scroll_fraction_left, &carry);
		return;
	case test_factory_setting_page_steps_ADDRESS_2p:
		test_factory_setting_apply_2p(page_steps, &ignored16, &carry);
		return;
	case 0x6493u:
		test_factory_setting_wait(&ignored16, &carry);
		return;
	}
}

/* Prints an S unless the count was 1 */
uint16_t test_print_plural(uint16_t tiles, uint16_t count)
{
	uint16_t tile_and_colour = 0;

	if (count >> 8 == 1u)
		return tiles;
	tile_and_colour = 0x2300u;
	return test_put_tile(tiles, tile_and_colour);
}

/* Prints the coin setting as n COIN(S) n CREDIT(S), the continue's with the extra coins */
void test_print_coinage_4p(uint16_t tiles)
{
	uint32_t zero = 0, carry = 0;
	uint8_t coinage = 0, coins = 0, colour = 0, colour_2 = 0, credits_digit = 0, extra_coins = 0;
	uint16_t coins_and_extra = 0, count = 0, setting = 0, text = 0, tile_and_colour = 0, value = 0;
	uint8_t saved_coinage = 0, added_extra_coins = 0;

	setting = 0x5A59u;
	test_read_setting(&tiles, &setting, &value, &zero);
	coinage = (uint8_t)value;
	saved_coinage = coinage;
	coins = coin_setting_coin_digits[1 + (int8_t)coinage] - 0x30u;
	if (test_coinage_line == 0u)
	{
		setting = 0x5A62u;
		coins_and_extra = (uint32_t)coins << 8;
		test_read_setting(&tiles, &setting, &coins_and_extra, &zero);
		coins = (uint8_t)(coins_and_extra >> 8);
		extra_coins = (uint8_t)coins_and_extra;
		added_extra_coins = extra_coins;
		coins += added_extra_coins;
	}
	colour_2 = 0u;
	tile_and_colour = (uint32_t)coins << 8;
	tiles = test_put_tile(tiles, tile_and_colour);
	tiles++;
	text = test_text_coin_ADDRESS_4p;
	colour = colour_2;
	test_print_4p(colour, &tiles, &text, &carry);
	count = ((uint32_t)coins << 8) | colour_2;
	tiles = test_print_plural(tiles, count);
	tiles++;
	credits_digit = coin_setting_credit_digits[1 + (int8_t)saved_coinage] - 0x30u;
	tile_and_colour = ((uint32_t)credits_digit << 8) | colour_2;
	tiles = test_put_tile(tiles, tile_and_colour);
	text = test_text_credit_ADDRESS_4p;
	colour = colour_2;
	test_print_4p(colour, &tiles, &text, &carry);
	count = ((uint32_t)credits_digit << 8) | colour_2;
	test_print_plural(tiles, count);
}

/* Prints the coin setting as n COIN(S) n CREDIT(S), the continue's with the extra coins */
void test_print_coinage_2p(uint16_t tiles)
{
	uint16_t setting = 0;

	setting = 0x5A59u;
	test_print_seat_coinage(tiles, setting);
}

/* Prints the options page with every setting's value */
void test_options_open_4p(uint16_t *p_text_number, uint32_t *p_line_chosen)
{
	uint32_t line_chosen = *p_line_chosen;
	uint32_t zero = 0;
	uint8_t colour = 0, players_digit = 0, print_colour = 0, setting_byte = 0;
	uint16_t count = 0, ignored16 = 0, setting = 0, text = 0, text_number = 0, tile_and_colour = 0, tiles = 0, value = 0;

	tiles = 0x219Fu;
	test_coinage_line = 0u;
	test_print_coinage_4p(tiles);
	tiles = 0x21DFu;
	test_coinage_line++;
	test_print_coinage_4p(tiles);
	setting = 0x5A5Du;
	test_read_setting(&ignored16, &setting, &value, &zero);
	setting_byte = (uint8_t)value;
	tiles = 0x229Fu;
	players_digit = (uint16_t)(((uint32_t)players_digit << 8) | setting_byte) + 1u;
	print_colour = 0u;
	tile_and_colour = (uint32_t)players_digit << 8;
	tiles = test_put_tile(tiles, tile_and_colour);
	text = test_text_player_ADDRESS_4p;
	colour = print_colour;
	test_print_4p(colour, &tiles, &text, &line_chosen);
	count = ((uint32_t)players_digit << 8) | print_colour;
	test_print_plural(tiles, count);
	setting = 0x5A5Cu;
	test_read_setting(&ignored16, &setting, &value, &zero);
	setting_byte = (uint8_t)value;
	tiles = 0x235Fu;
	text = test_mode_words[31 + (int8_t)((uint8_t)((uint32_t)setting_byte << 1)) / 2];
	colour = 0u;
	test_print_4p(colour, &tiles, &text, &line_chosen);
	setting = 0x5A5Eu;
	test_read_setting(&ignored16, &setting, &value, &zero);
	tiles = 0x241Fu;
	test_print_off_on_4p(tiles, (uint8_t)value);
	setting = 0x5A5Fu;
	test_read_setting(&ignored16, &setting, &value, &zero);
	setting_byte = (uint8_t)value;
	tiles = 0x24DFu;
	text = test_text_normal_ADDRESS_4p;
	if (setting_byte != 0u)
		text = test_text_upside_down_ADDRESS_4p;
	colour = 0u;
	test_print_4p(colour, &tiles, &text, &line_chosen);
	setting = 0x5A61u;
	test_read_setting(&ignored16, &setting, &value, &zero);
	setting_byte = (uint8_t)value;
	tiles = 0x259Fu;
	text = test_text_monaural_ADDRESS_4p;
	if (setting_byte != 0u)
		text = test_text_stereo_ADDRESS_4p;
	print_colour = 0u;
	colour = 0u;
	test_print_4p(colour, &tiles, &text, &line_chosen);
	text_number = 0x800u | print_colour;
	line_chosen = test_open_page_4p(tiles, text_number);
	*p_text_number = text_number;
	*p_line_chosen = line_chosen;
}

/* Prints the options page with every setting's value */
void test_options_open_2p(uint16_t *p_text_number, uint32_t *p_line_chosen)
{
	uint32_t line_chosen = *p_line_chosen;
	uint16_t d = 0, tiles = 0;

	tiles = 0x219Fu;
	test_coinage_line = 0u;
	test_print_coinage_2p(tiles);
	tiles = 0x21DFu;
	test_coinage_line++;
	test_print_coinage_2p(tiles);
	*p_text_number = d;
	test_options_print_settings(p_text_number, &line_chosen);
	*p_line_chosen = line_chosen;
}

/* Prints OFF or ON for B */
void test_print_off_on_4p(uint16_t tiles, uint8_t value)
{
	uint32_t carry = 0;
	uint8_t colour = 0;
	uint16_t text = 0;

	text = test_text_off_ADDRESS_4p;
	if ((uint8_t)value != 0u)
		text = test_text_on_ADDRESS_4p;
	colour = 0u;
	test_print_4p(colour, &tiles, &text, &carry);
}

/* Prints OFF or ON for B */
void test_print_off_on_2p(uint16_t tiles, uint8_t value)
{
	uint8_t colour = 0;
	uint16_t text = 0;

	text = test_text_off_ADDRESS_2p;
	if ((uint8_t)value != 0u)
		text = test_text_on_ADDRESS_2p;
	colour = 0u;
	test_print_2p(colour, &tiles, &text);
}

/* Leaves the test mode: tells the sound CPU, then restarts at the reset vector */
void test_exit_4p(void)
{
	vector_reset_sound();
	switch (reset_vector[0])
	{
	case 0x86CEu:
		break;
	}
	boot_4p();
}

/* Leaves the test mode: tells the sound CPU, then restarts at the reset vector */
void test_exit_2p(void)
{
	vector_reset_sound();
	switch (reset_vector[0])
	{
	case 0x81CEu:
		break;
	}
	boot_2p();
}

/* The 8-1 COIN SETTING page: plain, or with the premium start's settings */
void test_coin_setting_page_4p(uint16_t pages)
{
	uint32_t setting_off = 0, setting_chosen = 0;
	uint8_t next_page = 0, premium_coins = 0;
	uint16_t d = 0, ignored16 = 0, page_and_line = 0, setting = 0, text_and_choice = 0;

	setting = 0x5A60u;
	test_read_setting(&pages, &setting, &ignored16, &setting_off);
	if (setting_off == 0u)
	{
		setting = 0x5A59u;
		text_and_choice = 0xAu;
		test_choose_setting_4p(setting, &text_and_choice, &setting_chosen);
		return;
	}
	setting = 0x5A62u;
	test_read_setting(&pages, &setting, &d, &setting_off);
	premium_coins = (uint8_t)d;
	if (setting_off)
		next_page = 0x13u;
	else
	{
		test_premium_start = 1u;
		d = 0x1400u | (uint8_t)(premium_coins - 2u);
		pages = test_open_page_marked(pages, d);
		next_page = 0x15u;
	}
	page_and_line = (d & 0xFFu) | ((uint32_t)next_page << 8);
	test_open_coinage_page(pages, page_and_line);
	test_page_step = 0u;
	test_page = 0x12u;
}

/* The 8-1 COIN SETTING page: plain, or with the premium start's settings */
void test_coin_setting_page_2p(uint16_t pages)
{
	uint32_t setting_off = 0, setting_chosen = 0;
	uint8_t next_page = 0, premium_coins = 0;
	uint16_t d = 0, ignored16 = 0, page_and_line = 0, setting = 0, text_and_choice = 0;

	setting = 0x5A60u;
	test_read_setting(&pages, &setting, &ignored16, &setting_off);
	if (setting_off == 0u)
	{
		io_write16(0x2127u, 0x120u);
		setting = 0x5A59u;
		text_and_choice = 0xAu;
		test_choose_setting_2p(setting, &text_and_choice, &setting_chosen);
		return;
	}
	setting = 0x5A62u;
	test_read_setting(&pages, &setting, &d, &setting_off);
	premium_coins = (uint8_t)d;
	if (setting_off)
		next_page = 0x13u;
	else
	{
		test_premium_start = 1u;
		d = 0x1400u | (uint8_t)(premium_coins - 2u);
		pages = test_open_page_marked(pages, d);
		next_page = 0x15u;
	}
	page_and_line = (d & 0xFFu) | ((uint32_t)next_page << 8);
	test_open_coinage_page(pages, page_and_line);
	test_page_step = 0u;
	test_page = 0x12u;
}

/* Opens page A with the coin setting's line marked */
void test_open_coinage_page(uint16_t tiles, uint16_t page_and_line)
{
	uint32_t zero = 0;
	uint16_t setting = 0;

	setting = 0x5A59u;
	test_read_setting(&tiles, &setting, &page_and_line, &zero);
	test_open_page_marked(tiles, page_and_line);
}

/* Makes page A the current one, prints it and marks line B */
uint16_t test_open_page_marked(uint16_t tiles, uint16_t page_and_line)
{
	uint16_t colour_and_line = 0;

	test_page = page_and_line >> 8;
	test_open_page(tiles, page_and_line);
	colour_and_line = (page_and_line & 0xFFu) | 0x4000u;
	return test_mark_line(colour_and_line);
}

/* The 8-2 NUMBER OF PLAYERS page */
void test_players_page(void)
{
	uint32_t setting_chosen = 0;
	uint16_t setting = 0, text_and_choice = 0;

	setting = 0x5A5Du;
	text_and_choice = 0xCu;
	test_choose_setting(setting, &text_and_choice, &setting_chosen);
}

/* The 8-3 DIFFICULTY page */
void test_difficulty_page(void)
{
	uint32_t setting_chosen = 0;
	uint16_t setting = 0, text_and_choice = 0;

	setting = 0x5A5Cu;
	text_and_choice = 0xDu;
	test_choose_setting(setting, &text_and_choice, &setting_chosen);
}

/* The 8-4 SOUND IN ATTRACT MODE page */
void test_attract_sound_page(void)
{
	uint32_t setting_chosen = 0;
	uint16_t setting = 0, text_and_choice = 0;

	setting = 0x5A5Eu;
	text_and_choice = 0xEu;
	test_choose_setting(setting, &text_and_choice, &setting_chosen);
}

/* The 8-5 VIDEO SCREEN FLIP page, flipping the K052109 as it is chosen */
void test_screen_flip_page(void)
{
	uint32_t carry = 0;
	uint8_t choice = 0;
	uint16_t setting = 0, text_and_choice = 0;

	setting = 0x5A5Fu;
	text_and_choice = 0xFu;
	test_choose_setting(setting, &text_and_choice, &carry);
	choice = (uint8_t)text_and_choice;
	io_write8(tile_chip_flip, choice);
}

/* The 8-6 SOUND OUTPUT page (monaural or stereo) */
void test_sound_output_page(void)
{
	uint32_t setting_chosen = 0;
	uint16_t setting = 0, text_and_choice = 0;

	setting = 0x5A61u;
	text_and_choice = 0x10u;
	test_choose_setting(setting, &text_and_choice, &setting_chosen);
}

/* A page that chooses the setting at Y among its lines (page B), by its step */
void test_choose_setting_4p(uint16_t setting, uint16_t *p_text_and_choice, uint32_t *p_setting_chosen)
{
	uint16_t text_and_choice = (uint16_t)*p_text_and_choice;
	uint32_t setting_chosen = *p_setting_chosen;
	uint16_t page_steps = 0;

	page_steps = test_choose_setting_steps_ADDRESS_4p;
	switch ((uint16_t)(page_steps + (int8_t)((uint32_t)test_page_step << 1)))
	{
	case test_menu_page_steps_ADDRESS:
		test_menu_open_4p(&text_and_choice, &setting_chosen);
		break;
	case 0x6049u:
	case 0x60CBu:
	case 0x60F4u:
	case 0x62CBu:
		test_menu_update_4p(&text_and_choice, &setting_chosen);
		break;
	case test_rom_check_page_steps_ADDRESS_4p:
		setting_chosen = test_rom_check_open(page_steps);
		break;
	case 0x60A3u:
		test_rom_check_run(&text_and_choice, &setting_chosen);
		break;
	case test_screen_check_page_steps_ADDRESS_4p:
		test_screen_check_draw(&text_and_choice, &setting_chosen);
		break;
	case test_color_check_page_steps_ADDRESS_4p:
		test_color_check_draw(&text_and_choice, &setting_chosen);
		break;
	case test_io_check_page_steps_ADDRESS_4p:
		test_io_check_open_4p(page_steps, &text_and_choice, &setting_chosen);
		break;
	case 0x617Fu:
		test_io_check_run_4p(&text_and_choice, &setting_chosen);
		break;
	case test_music_page_steps_ADDRESS_4p:
		setting_chosen = test_music_open(page_steps);
		break;
	case 0x621Du:
		test_music_first_choice(&text_and_choice, &setting_chosen);
		break;
	case 0x621Fu:
		test_music_choice(&text_and_choice, &setting_chosen);
		break;
	case 0x6221u:
		test_music_replay(&text_and_choice, &setting_chosen);
		break;
	case test_sound_page_steps_ADDRESS_4p:
		setting_chosen = test_sound_open(page_steps);
		break;
	case 0x6279u:
		test_sound_first_choice(&text_and_choice, &setting_chosen);
		break;
	case 0x627Bu:
		test_sound_choice(&text_and_choice, &setting_chosen);
		break;
	case 0x627Du:
		test_sound_replay(&text_and_choice, &setting_chosen);
		break;
	case test_options_page_steps_ADDRESS_4p:
		test_options_open_4p(&text_and_choice, &setting_chosen);
		break;
	case test_choose_setting_steps_ADDRESS_4p:
		test_choose_setting_open(page_steps, setting, &text_and_choice, &setting_chosen);
		break;
	case 0x642Du:
		test_choose_setting_run(setting, &text_and_choice, &setting_chosen);
		break;
	case test_factory_setting_page_steps_ADDRESS_4p:
		test_factory_setting_apply_4p(page_steps, &text_and_choice, &setting_chosen);
		break;
	case 0x646Fu:
		test_factory_setting_wait(&text_and_choice, &setting_chosen);
		break;
	}
	*p_text_and_choice = text_and_choice;
	*p_setting_chosen = setting_chosen;
}

/* A page that chooses the setting at Y among its lines (page B), by its step */
void test_choose_setting_2p(uint16_t setting, uint16_t *p_text_and_choice, uint32_t *p_setting_chosen)
{
	uint16_t text_and_choice = (uint16_t)*p_text_and_choice;
	uint32_t setting_chosen = *p_setting_chosen;
	uint16_t page_steps = 0;

	page_steps = test_choose_setting_steps_ADDRESS_2p;
	switch ((uint16_t)(page_steps + (int8_t)((uint32_t)test_page_step << 1)))
	{
	case test_menu_page_steps_ADDRESS:
		test_menu_open_2p(&text_and_choice, &setting_chosen);
		break;
	case 0x6049u:
	case 0x60CAu:
	case 0x60F3u:
	case 0x62ADu:
		test_menu_update_2p(&text_and_choice, &setting_chosen);
		break;
	case test_rom_check_page_steps_ADDRESS_2p:
		setting_chosen = test_rom_check_open(page_steps);
		break;
	case 0x60A2u:
	case 0x62FBu:
		test_rom_check_run(&text_and_choice, &setting_chosen);
		break;
	case test_screen_check_page_steps_ADDRESS_2p:
		test_screen_check_draw(&text_and_choice, &setting_chosen);
		break;
	case test_color_check_page_steps_ADDRESS_2p:
		test_color_check_draw(&text_and_choice, &setting_chosen);
		break;
	case test_io_check_page_steps_ADDRESS_2p:
		setting_chosen = test_io_check_open_2p(page_steps);
		break;
	case 0x617Eu:
		test_io_check_run_2p(&text_and_choice, &setting_chosen);
		break;
	case test_music_page_steps_ADDRESS_2p:
		setting_chosen = test_music_open(page_steps);
		break;
	case 0x61FFu:
		test_music_first_choice(&text_and_choice, &setting_chosen);
		break;
	case 0x6201u:
		test_music_choice(&text_and_choice, &setting_chosen);
		break;
	case 0x6203u:
		test_music_replay(&text_and_choice, &setting_chosen);
		break;
	case test_sound_page_steps_ADDRESS_2p:
		setting_chosen = test_sound_open(page_steps);
		break;
	case 0x625Bu:
		test_sound_first_choice(&text_and_choice, &setting_chosen);
		break;
	case 0x625Du:
		test_sound_choice(&text_and_choice, &setting_chosen);
		break;
	case 0x625Fu:
		test_sound_replay(&text_and_choice, &setting_chosen);
		break;
	case test_options_page_steps_ADDRESS_2p:
		test_options_open_by_coin_mechanism(&text_and_choice, &setting_chosen);
		break;
	case test_choose_setting_steps_ADDRESS_2p:
		test_choose_setting_open(page_steps, setting, &text_and_choice, &setting_chosen);
		break;
	case 0x6451u:
		test_choose_setting_run(setting, &text_and_choice, &setting_chosen);
		break;
	case test_factory_setting_page_steps_ADDRESS_2p:
		test_factory_setting_apply_2p(page_steps, &text_and_choice, &setting_chosen);
		break;
	case 0x6493u:
		test_factory_setting_wait(&text_and_choice, &setting_chosen);
		break;
	}
	*p_text_and_choice = text_and_choice;
	*p_setting_chosen = setting_chosen;
}

/* Prints the setting's page and marks its value's line */
void test_choose_setting_open(uint16_t tiles, uint16_t setting, uint16_t *p_mark_colour_word, uint32_t *p_setting_chosen)
{
	uint16_t mark_colour_word = (uint16_t)*p_mark_colour_word;
	uint32_t setting_chosen = *p_setting_chosen;
	uint8_t a = 0;
	uint16_t saved_setting = 0;

	saved_setting = setting;
	mark_colour_word |= (uint32_t)(uint16_t)(((uint32_t)a << 8) | mark_colour_word) << 8;
	test_open_page(tiles, mark_colour_word);
	setting = saved_setting;
	mark_colour_word = 0x4000u;
	test_mark_setting(&setting, &mark_colour_word);
	*p_mark_colour_word = mark_colour_word;
	test_choose_setting_run(setting, p_mark_colour_word, &setting_chosen);
	*p_setting_chosen = setting_chosen;
}

/* Runs the menu; a chosen line becomes the setting (carry set) */
void test_choose_setting_run(uint16_t setting, uint16_t *p_text_and_choice, uint32_t *p_setting_chosen)
{
	uint16_t text_and_choice = (uint16_t)*p_text_and_choice;
	uint32_t setting_chosen = *p_setting_chosen;
	uint32_t zero = 0;
	uint8_t a = 0, b = 0, value = 0;
	uint16_t colour_and_line = 0, d = 0, ignored16 = 0;
	uint8_t setting_low_then_line = 0, saved_setting_high = 0;

	saved_setting_high = setting >> 8;
	setting_low_then_line = (uint8_t)setting;
	test_menu_update(&text_and_choice, &setting_chosen);
	b = (uint8_t)text_and_choice;
	setting = ((uint32_t)saved_setting_high << 8) | setting_low_then_line;
	if (setting_chosen == 0u)
	{
		d = 0x4000u;
		test_mark_setting(&setting, &d);
		b = (uint8_t)d;
		setting_chosen = 0u;
		text_and_choice = b;
	}
	else
	{
		setting_low_then_line = b;
		d = 0u;
		test_read_setting(&ignored16, &setting, &d, &zero);
		a = (uint8_t)(d >> 8);
		b = (uint8_t)d;
		colour_and_line = ((uint32_t)a << 8) | b;
		test_mark_line(colour_and_line);
		value = (uint8_t)(setting_low_then_line - 1u);
		setting = test_write_setting(setting, value);
		d = 0x4000u;
		test_mark_setting(&setting, &d);
		a = (uint8_t)(d >> 8);
		b = (uint8_t)d;
		setting_chosen = 1u;
		text_and_choice = ((uint32_t)(uint8_t)~a << 8) | b;
	}
	*p_text_and_choice = text_and_choice;
	*p_setting_chosen = setting_chosen;
}

/* Colours the line of the setting at Y's value with A */
void test_mark_setting(uint16_t *p_setting, uint16_t *p_colour_and_line)
{
	uint16_t setting = (uint16_t)*p_setting;
	uint16_t colour_and_line = (uint16_t)*p_colour_and_line;
	uint32_t zero = 0;
	uint16_t ignored16 = 0;

	test_read_setting(&ignored16, &setting, &colour_and_line, &zero);
	test_mark_line(colour_and_line);
	*p_setting = setting;
	*p_colour_and_line = colour_and_line;
}

/* The 8-7 FACTORY SETTING page, by its step */
void test_factory_setting_page_4p(uint16_t scroll_fraction_left)
{
	uint32_t carry = 0;
	uint16_t ignored16 = 0, page_steps = 0, setting = 0;

	page_steps = test_factory_setting_page_steps_ADDRESS_4p;
	switch ((uint16_t)(page_steps + (int8_t)((uint32_t)test_page_step << 1)))
	{
	case test_menu_page_steps_ADDRESS:
		test_menu_open_4p(&ignored16, &carry);
		return;
	case 0x6049u:
	case 0x60CBu:
	case 0x60F4u:
	case 0x62CBu:
		test_menu_update_4p(&ignored16, &carry);
		return;
	case test_rom_check_page_steps_ADDRESS_4p:
		test_rom_check_open(page_steps);
		return;
	case 0x60A3u:
		test_rom_check_run(&ignored16, &carry);
		return;
	case test_screen_check_page_steps_ADDRESS_4p:
		test_screen_check_draw(&ignored16, &carry);
		return;
	case test_color_check_page_steps_ADDRESS_4p:
		test_color_check_draw(&ignored16, &carry);
		return;
	case test_io_check_page_steps_ADDRESS_4p:
		test_io_check_open_4p(page_steps, &ignored16, &carry);
		return;
	case 0x617Fu:
		test_io_check_run_4p(&ignored16, &carry);
		return;
	case test_music_page_steps_ADDRESS_4p:
		test_music_open(page_steps);
		return;
	case 0x621Du:
		test_music_first_choice(&ignored16, &carry);
		return;
	case 0x621Fu:
		test_music_choice(&scroll_fraction_left, &carry);
		return;
	case 0x6221u:
		test_music_replay(&ignored16, &carry);
		return;
	case test_sound_page_steps_ADDRESS_4p:
		test_sound_open(page_steps);
		return;
	case 0x6279u:
		test_sound_first_choice(&ignored16, &carry);
		return;
	case 0x627Bu:
		test_sound_choice(&scroll_fraction_left, &carry);
		return;
	case 0x627Du:
		test_sound_replay(&ignored16, &carry);
		return;
	case test_options_page_steps_ADDRESS_4p:
		test_options_open_4p(&ignored16, &carry);
		return;
	case test_choose_setting_steps_ADDRESS_4p:
		setting = (uint16_t)leftover_y;
		test_choose_setting_open(page_steps, setting, &scroll_fraction_left, &carry);
		return;
	case 0x642Du:
		setting = (uint16_t)leftover_y;
		test_choose_setting_run(setting, &scroll_fraction_left, &carry);
		return;
	case test_factory_setting_page_steps_ADDRESS_4p:
		test_factory_setting_apply_4p(page_steps, &ignored16, &carry);
		return;
	case 0x646Fu:
		test_factory_setting_wait(&ignored16, &carry);
		return;
	}
}

/* The 8-7 FACTORY SETTING page, by its step */
void test_factory_setting_page_2p(uint16_t scroll_fraction_left)
{
	uint32_t carry = 0;
	uint16_t ignored16 = 0, page_steps = 0, setting = 0;

	page_steps = test_factory_setting_page_steps_ADDRESS_2p;
	switch ((uint16_t)(page_steps + (int8_t)((uint32_t)test_page_step << 1)))
	{
	case test_menu_page_steps_ADDRESS:
		test_menu_open_2p(&ignored16, &carry);
		return;
	case 0x6049u:
	case 0x60CAu:
	case 0x60F3u:
	case 0x62ADu:
		test_menu_update_2p(&ignored16, &carry);
		return;
	case test_rom_check_page_steps_ADDRESS_2p:
		test_rom_check_open(page_steps);
		return;
	case 0x60A2u:
	case 0x62FBu:
		test_rom_check_run(&ignored16, &carry);
		return;
	case test_screen_check_page_steps_ADDRESS_2p:
		test_screen_check_draw(&ignored16, &carry);
		return;
	case test_color_check_page_steps_ADDRESS_2p:
		test_color_check_draw(&ignored16, &carry);
		return;
	case test_io_check_page_steps_ADDRESS_2p:
		test_io_check_open_2p(page_steps);
		return;
	case 0x617Eu:
		test_io_check_run_2p(&ignored16, &carry);
		return;
	case test_music_page_steps_ADDRESS_2p:
		test_music_open(page_steps);
		return;
	case 0x61FFu:
		test_music_first_choice(&ignored16, &carry);
		return;
	case 0x6201u:
		test_music_choice(&scroll_fraction_left, &carry);
		return;
	case 0x6203u:
		test_music_replay(&ignored16, &carry);
		return;
	case test_sound_page_steps_ADDRESS_2p:
		test_sound_open(page_steps);
		return;
	case 0x625Bu:
		test_sound_first_choice(&ignored16, &carry);
		return;
	case 0x625Du:
		test_sound_choice(&scroll_fraction_left, &carry);
		return;
	case 0x625Fu:
		test_sound_replay(&ignored16, &carry);
		return;
	case test_options_page_steps_ADDRESS_2p:
		test_options_open_by_coin_mechanism(&ignored16, &carry);
		return;
	case test_choose_setting_steps_ADDRESS_2p:
		setting = (uint16_t)leftover_y;
		test_choose_setting_open(page_steps, setting, &scroll_fraction_left, &carry);
		return;
	case 0x6451u:
		setting = (uint16_t)leftover_y;
		test_choose_setting_run(setting, &scroll_fraction_left, &carry);
		return;
	case test_factory_setting_page_steps_ADDRESS_2p:
		test_factory_setting_apply_2p(page_steps, &ignored16, &carry);
		return;
	case 0x6493u:
		test_factory_setting_wait(&ignored16, &carry);
		return;
	}
}

/* Writes the factory settings and prints COMPLETE. */
void test_factory_setting_apply_4p(uint16_t tiles, uint16_t *p_text_number, uint32_t *p_line_chosen)
{
	uint32_t line_chosen = *p_line_chosen;
	uint8_t b = 0, colour = 0;
	uint16_t cell = 0, text = 0, text_number = 0, x = 0;

	text = test_text_factory_setting_ADDRESS_4p;
	colour = 0u;
	test_print_4p(colour, &tiles, &text, &line_chosen);
	eeprom_write_defaults(&x, &cell);
	b = (uint8_t)cell;
	text_number = 0x1100u | b;
	line_chosen = test_open_page_4p(x, text_number);
	*p_text_number = text_number;
	*p_line_chosen = line_chosen;
}

/* Writes the factory settings and prints COMPLETE. */
void test_factory_setting_apply_2p(uint16_t tiles, uint16_t *p_text_number, uint32_t *p_line_chosen)
{
	uint32_t line_chosen = *p_line_chosen;
	uint8_t b = 0, colour = 0;
	uint16_t cell = 0, text = 0, text_number = 0, x = 0;

	text = test_text_factory_setting_ADDRESS_2p;
	colour = 0u;
	test_print_2p(colour, &tiles, &text);
	eeprom_write_defaults(&x, &cell);
	b = (uint8_t)cell;
	text_number = 0x1100u | b;
	line_chosen = test_open_page_2p(x, text_number);
	*p_text_number = text_number;
	*p_line_chosen = line_chosen;
}

/* Runs the page's menu */
void test_factory_setting_wait(uint16_t *p_menu_line, uint32_t *p_line_chosen)
{
	uint16_t menu_line = (uint16_t)*p_menu_line;
	uint32_t line_chosen = *p_line_chosen;

	*p_menu_line = menu_line;
	test_menu_update(p_menu_line, &line_chosen);
	*p_line_chosen = line_chosen;
}

/* The premium start's OFF/ON choice, then the coin settings that go with it */
void test_premium_start_page(void)
{
	uint32_t setting_off = 0, setting_chosen = 0;
	uint8_t blank_tile = 0, choice = 0, next_page = 0, premium_coins = 0;
	uint16_t clear_to = 0, count = 0, d = 0, ignored16 = 0, page_and_line = 0, setting = 0;
	uint8_t choice_or_next_page = 0;

	setting = test_premium_start_ADDRESS;
	d = 0x12u;
	test_choose_setting(setting, &d, &setting_chosen);
	choice = (uint8_t)d;
	if (setting_chosen == 0u)
		return;
	setting = 0x5A62u;
	if (choice != 0u)
	{
		test_read_setting(&ignored16, &setting, &d, &setting_off);
		premium_coins = (uint8_t)d;
		if (setting_off)
			premium_coins++;
		test_premium_coins = premium_coins - 2u;
		next_page = 0x14u;
	}
	else
	{
		choice_or_next_page = choice;
		test_read_setting(&ignored16, &setting, &d, &setting_off);
		choice = choice_or_next_page;
		if (setting_off == 0u)
		{
			d = choice;
			test_write_setting(setting, (uint8_t)d);
		}
		next_page = 0x13u;
	}
	clear_to = 0x22CCu;
	blank_tile = 0x10u;
	count = 0x600u;
	while (count != 0u)
	{
		mem_write8(clear_to, blank_tile);
		clear_to++;
		count--;
	}
	if (next_page != 0x14u)
	{
		test_page = next_page;
		test_page_step = 0u;
		test_cursor = 0u;
		return;
	}
	choice_or_next_page = next_page;
	page_and_line = (d & 0xFFu) | 0x1500u;
	test_open_coinage_page(clear_to, page_and_line);
	next_page = choice_or_next_page;
	test_page = next_page;
	test_page_step = 0u;
	test_cursor = 0u;
}

/* The coin settings' page without the premium start */
void test_coinage_page(void)
{
	uint32_t setting_chosen = 0;
	uint16_t setting = 0, text_and_choice = 0;

	setting = 0x5A59u;
	text_and_choice = 0x13u;
	test_choose_setting(setting, &text_and_choice, &setting_chosen);
}

/* The extra coins for the premium start (1-5), stored as the setting less 2 */
void test_premium_coins_page(void)
{
	uint32_t setting_chosen = 0;
	uint8_t choice = 0, next_page = 0, value = 0;
	uint16_t setting = 0, text_and_choice = 0;

	setting = test_premium_coins_ADDRESS;
	text_and_choice = 0x14u;
	test_choose_setting(setting, &text_and_choice, &setting_chosen);
	choice = (uint8_t)text_and_choice;
	if (setting_chosen == 0u)
		return;
	setting = 0x5A62u;
	value = (uint8_t)(choice + 2u);
	test_write_setting(setting, value);
	next_page = 0x15u;
	test_page = next_page;
	test_page_step = 0u;
	test_cursor = 0u;
}

/* The coin settings' page with the premium start */
void test_premium_coinage_page(void)
{
	uint32_t setting_chosen = 0;
	uint8_t next_page = 0;
	uint16_t setting = 0, text_and_choice = 0;

	next_page = 0x15u;
	setting = 0x5A59u;
	text_and_choice = next_page;
	test_choose_setting(setting, &text_and_choice, &setting_chosen);
}

/* Goes back to the main menu */
void test_back_to_menu(void)
{
	test_page_step = 0u;
	test_page = 0u;
}

/* Prints a seat's coin setting: the coins (7AC9) and credits (7ADB) of its choice, with COIN (7B07) and
   CREDIT (7B0C) */
void test_print_seat_coinage(uint16_t tiles, uint16_t setting)
{
	uint32_t zero = 0;
	uint8_t coinage = 0, coins = 0, colour = 0, colour_2 = 0, credits_digit = 0, extra_coins = 0;
	uint16_t coins_and_extra = 0, count = 0, text = 0, tile_and_colour = 0, value = 0;
	uint8_t saved_coinage = 0, added_extra_coins = 0;

	test_read_setting(&tiles, &setting, &value, &zero);
	coinage = (uint8_t)value;
	saved_coinage = coinage;
	coins = coin_setting_coin_digits[1 + (int8_t)coinage] - 0x30u;
	if (unk_48F0 == 0u)
	{
		setting = 0x5A62u;
		coins_and_extra = (uint32_t)coins << 8;
		test_read_setting(&tiles, &setting, &coins_and_extra, &zero);
		coins = (uint8_t)(coins_and_extra >> 8);
		extra_coins = (uint8_t)coins_and_extra;
		added_extra_coins = extra_coins;
		coins += added_extra_coins;
	}
	colour_2 = 0u;
	tile_and_colour = (uint32_t)coins << 8;
	tiles = test_put_tile(tiles, tile_and_colour);
	tiles++;
	text = test_text_coin_ADDRESS_2p;
	colour = colour_2;
	test_print_2p(colour, &tiles, &text);
	count = ((uint32_t)coins << 8) | colour_2;
	tiles = test_print_plural(tiles, count);
	tiles++;
	credits_digit = coin_setting_credit_digits[1 + (int8_t)saved_coinage] - 0x30u;
	tile_and_colour = ((uint32_t)credits_digit << 8) | colour_2;
	tiles = test_put_tile(tiles, tile_and_colour);
	text = test_text_credit_ADDRESS_2p;
	colour = colour_2;
	test_print_2p(colour, &tiles, &text);
	count = ((uint32_t)credits_digit << 8) | colour_2;
	test_print_plural(tiles, count);
}

/* Prints the options page: with setting 5A60 (the coin mechanism) on, the coinage and each seat's
   (test_print_seat_coinage), then the other settings (test_options_print_settings); otherwise as
   test_options_open */
void test_options_open_by_coin_mechanism(uint16_t *p_d, uint32_t *p_line_chosen)
{
	uint32_t line_chosen = *p_line_chosen;
	uint32_t setting_off = 0;
	uint16_t d = 0, ignored16 = 0, ignored16_2 = 0, setting = 0, tiles = 0;

	setting = 0x5A60u;
	test_read_setting(&ignored16, &setting, &ignored16_2, &setting_off);
	if (setting_off == 0u)
	{
		tiles = 0x219Fu;
		test_coinage_line = 0u;
		test_print_coinage_2p(tiles);
		tiles = 0x21DFu;
		setting = 0x5A5Au;
		test_print_seat_coinage(tiles, setting);
		test_options_print_settings(&d, &line_chosen);
	}
	else
		test_options_open_2p(&d, &line_chosen);
	*p_d = d;
	*p_line_chosen = line_chosen;
}

/* Prints the options page's settings after its coin lines: the players (5A5D) and the others' values,
   each on its line */
void test_options_print_settings(uint16_t *p_d, uint32_t *p_line_chosen)
{
	uint32_t line_chosen = *p_line_chosen;
	uint32_t setting_off = 0;
	uint8_t b = 0, colour = 0, players_digit = 0, print_colour = 0, setting_byte = 0;
	uint16_t count = 0, d = 0, ignored16 = 0, setting = 0, text = 0, tile_and_colour = 0, tiles = 0, value = 0;

	setting = 0x5A5Du;
	test_read_setting(&ignored16, &setting, &value, &setting_off);
	setting_byte = (uint8_t)value;
	tiles = 0x229Fu;
	players_digit = (uint16_t)(((uint32_t)players_digit << 8) | setting_byte) + 1u;
	print_colour = 0u;
	tile_and_colour = (uint32_t)players_digit << 8;
	tiles = test_put_tile(tiles, tile_and_colour);
	text = test_text_player_ADDRESS_2p;
	colour = print_colour;
	test_print_2p(colour, &tiles, &text);
	count = ((uint32_t)players_digit << 8) | print_colour;
	test_print_plural(tiles, count);
	setting = 0x5A5Cu;
	test_read_setting(&ignored16, &setting, &value, &setting_off);
	setting_byte = (uint8_t)value;
	tiles = 0x235Fu;
	text = test_mode_words[31 + (int8_t)((uint8_t)((uint32_t)setting_byte << 1)) / 2];
	colour = 0u;
	test_print_2p(colour, &tiles, &text);
	setting = 0x5A5Eu;
	test_read_setting(&ignored16, &setting, &value, &setting_off);
	tiles = 0x241Fu;
	test_print_off_on_2p(tiles, (uint8_t)value);
	setting = 0x5A5Fu;
	test_read_setting(&ignored16, &setting, &value, &setting_off);
	setting_byte = (uint8_t)value;
	tiles = 0x24DFu;
	text = test_text_normal_ADDRESS_2p;
	if (setting_byte != 0u)
		text = test_text_upside_down_ADDRESS_2p;
	colour = 0u;
	test_print_2p(colour, &tiles, &text);
	setting = 0x5A61u;
	test_read_setting(&ignored16, &setting, &value, &setting_off);
	setting_byte = (uint8_t)value;
	tiles = 0x259Fu;
	text = test_text_monaural_ADDRESS_2p;
	if (setting_byte != 0u)
		text = test_text_stereo_ADDRESS_2p;
	colour = 0u;
	test_print_2p(colour, &tiles, &text);
	setting = 0x5A60u;
	test_read_setting(&tiles, &setting, &value, &setting_off);
	b = (uint8_t)value;
	if (setting_off == 0u)
	{
		d = 0x1600u | b;
		line_chosen = test_open_page_2p(tiles, d);
	}
	else
	{
		d = 0x800u | b;
		line_chosen = test_open_page_2p(tiles, d);
	}
	*p_d = d;
	*p_line_chosen = line_chosen;
}

/* The second seat's coin setting page: 02 20 at 2127 (its title's 2P) and the page on its setting
   (5A5A), as test_coin_setting_page opens the first seat's (5A59) */
void test_coin_setting_page_second_seat(void)
{
	uint32_t setting_chosen = 0;
	uint16_t setting = 0, text_and_choice = 0;

	io_write16(0x2127u, 0x220u);
	setting = 0x5A5Au;
	text_and_choice = 0xAu;
	test_choose_setting_2p(setting, &text_and_choice, &setting_chosen);
}
