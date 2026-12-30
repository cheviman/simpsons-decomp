/**
 *    Name:        test_mode/options.c
 *    Description: start buttons and the coin/game options
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* The 8 COIN/GAME OPTIONS page, by its step */
void test_options_page(void)
{
	uint8_t ignored8 = 0;
	uint32_t line_chosen = 0;

	switch (ram.test_page_step)
	{
	case TEST_OPTIONS_OPEN:
		test_options_open();
		return;
	case TEST_MENU_UPDATE:
		test_menu_update(ignored8, &ignored8, &line_chosen);
		return;
	}
}

/* Prints an S unless the count was 1 */
uint16_t test_print_plural(uint16_t tiles, uint8_t count)
{
	if (count == 1u)
		return tiles;
	return test_put_tile(tiles, 0x23u, 0u);
}

/* Prints the coin setting as n COIN(S) n CREDIT(S), the continue's with the extra coins */
void test_print_coinage(uint16_t tiles)
{
	uint32_t setting_off = 0;
	uint8_t coinage = 0, coins = 0, colour = 0, credits_digit = 0, extra_coins = 0;
	const uint8_t *text = NULL;

	test_read_setting(COIN_SETTING_CELL, &coinage, &setting_off);
	coins = coin_setting_coin_digits[(int8_t)coinage + 1] - 0x30u;
	if (ram.test_coinage_line == 0u)
	{
		test_read_setting(FIRST_CREDIT_COINS_SETTING_CELL, &extra_coins, &setting_off);
		coins += extra_coins;
	}
	colour = 0u;
	tiles = test_put_tile(tiles, coins, 0u);
	tiles++;
	text = test_text_coin;
	test_print(colour, &tiles, &text);
	tiles = test_print_plural(tiles, coins);
	tiles++;
	credits_digit = coin_setting_credit_digits[(int8_t)coinage + 1] - 0x30u;
	tiles = test_put_tile(tiles, credits_digit, colour);
	text = test_text_credit;
	test_print(colour, &tiles, &text);
	test_print_plural(tiles, credits_digit);
}

/* Prints the options page with every setting's value */
void test_options_open(void)
{
	uint32_t setting_off = 0;
	uint8_t colour = 0, players_digit = 0, setting_byte = 0, setting_byte_2 = 0, value_byte = 0;
	uint16_t tiles = 0;
	const uint8_t *text = NULL;

	ram.test_coinage_line = 0u;
	test_print_coinage(TEXT_AT(31, 6));
	ram.test_coinage_line++;
	test_print_coinage(TEXT_AT(31, 7));
	test_read_setting(LIVES_SETTING_CELL, &setting_byte_2, &setting_off);
	players_digit = setting_byte_2 + 1u;
	tiles = test_put_tile(TEXT_AT(31, 10), players_digit, 0u);
	text = test_text_player;
	test_print(0u, &tiles, &text);
	test_print_plural(tiles, players_digit);
	test_read_setting(DIFFICULTY_SETTING_CELL, &setting_byte_2, &setting_off);
	tiles = TEXT_AT(31, 13);
	text = test_mode_words[(int8_t)(setting_byte_2 << 1) / 2 + 0x1F];
	colour = 0u;
	test_print(colour, &tiles, &text);
	test_read_setting(ATTRACT_SOUND_SETTING_CELL, &value_byte, &setting_off);
	test_print_off_on(TEXT_AT(31, 16), value_byte);
	test_read_setting(SCREEN_FLIP_SETTING_CELL, &setting_byte, &setting_off);
	tiles = TEXT_AT(31, 19);
	text = test_text_normal;
	if (setting_byte != 0u)
		text = test_text_upside_down;
	test_print(colour, &tiles, &text);
	test_read_setting(SOUND_OUTPUT_SETTING_CELL, &setting_byte, &setting_off);
	tiles = TEXT_AT(31, 22);
	text = test_text_monaural;
	if (setting_byte != 0u)
		text = test_text_stereo;
	test_print(colour, &tiles, &text);
	test_open_page(8u);
}

/* Prints OFF or ON for B */
void test_print_off_on(uint16_t tiles, uint8_t value)
{
	const uint8_t *text = NULL;

	text = test_text_off;
	if (value != 0u)
		text = test_text_on;
	test_print(0u, &tiles, &text);
}

/* Leaves the test mode: resets the sound, then starts the game again */
void test_exit(void)
{
	vector_reset_sound();
	boot();
}

/* The 8-1 COIN SETTING page: plain, or with the premium start's settings */
void test_coin_setting_page(void)
{
	uint32_t setting_off = 0, setting_chosen = 0;
	uint8_t next_page = 0, premium_coins = 0, ignored8 = 0, choice = 0;

	test_read_setting(COIN_SLOTS_SETTING_CELL, &ignored8, &setting_off);
	if (setting_off == 0u)
	{
		choice = 0xAu;
		test_choose_setting(COIN_SETTING_CELL, &choice, &setting_chosen);
		return;
	}
	test_read_setting(FIRST_CREDIT_COINS_SETTING_CELL, &premium_coins, &setting_off);
	if (setting_off)
		next_page = 0x13u;
	else
	{
		ram.test_premium_start = 1u;
		test_open_page_marked(TEST_PREMIUM_COINS_PAGE, premium_coins - 2u);
		next_page = 0x15u;
	}
	test_open_coinage_page(next_page);
	ram.test_page_step = 0u;
	ram.test_page = TEST_PREMIUM_START_PAGE;
}

/* Opens page A with the coin setting's line marked */
void test_open_coinage_page(uint8_t page_and_line)
{
	uint8_t value_byte = 0;
	uint32_t setting_off = 0;

	test_read_setting(COIN_SETTING_CELL, &value_byte, &setting_off);
	test_open_page_marked(page_and_line, value_byte);
}

/* Makes page A the current one, prints it and marks line B */
void test_open_page_marked(uint8_t page, uint8_t line)
{
	ram.test_page = page;
	test_open_page(page);
	test_mark_line(0x40u, line);
}

/* The 8-2 NUMBER OF PLAYERS page */
void test_players_page(void)
{
	uint8_t choice = 0;
	uint32_t setting_chosen = 0;

	choice = 0xCu;
	test_choose_setting(LIVES_SETTING_CELL, &choice, &setting_chosen);
}

/* The 8-3 DIFFICULTY page */
void test_difficulty_page(void)
{
	uint8_t choice = 0;
	uint32_t setting_chosen = 0;

	choice = 0xDu;
	test_choose_setting(DIFFICULTY_SETTING_CELL, &choice, &setting_chosen);
}

/* The 8-4 SOUND IN ATTRACT MODE page */
void test_attract_sound_page(void)
{
	uint8_t choice = 0;
	uint32_t setting_chosen = 0;

	choice = 0xEu;
	test_choose_setting(ATTRACT_SOUND_SETTING_CELL, &choice, &setting_chosen);
}

/* The 8-5 VIDEO SCREEN FLIP page, turning the layers round as it is chosen */
void test_screen_flip_page(void)
{
	uint32_t setting_chosen = 0;
	uint8_t choice = 0;

	choice = 0xFu;
	test_choose_setting(SCREEN_FLIP_SETTING_CELL, &choice, &setting_chosen);
	flip_layers(choice);
}

/* The 8-6 SOUND OUTPUT page (monaural or stereo) */
void test_sound_output_page(void)
{
	uint8_t choice = 0;
	uint32_t setting_chosen = 0;

	choice = 0x10u;
	test_choose_setting(SOUND_OUTPUT_SETTING_CELL, &choice, &setting_chosen);
}

/* A test mode page that chooses a setting among its lines, running its current page step. */
void test_choose_setting(uint16_t setting, uint8_t *p_choice, uint32_t *p_setting_chosen)
{
	uint32_t setting_chosen = *p_setting_chosen;

	switch (ram.test_page_step)
	{
	case TEST_CHOOSE_SETTING_OPEN:
		test_choose_setting_open(setting, *p_choice, p_choice, &setting_chosen);
		break;
	case TEST_CHOOSE_SETTING_RUN:
		test_choose_setting_run(setting, *p_choice, p_choice, &setting_chosen);
		break;
	}
	*p_setting_chosen = setting_chosen;
}

/* Prints the setting's page and marks its value's line */
void test_choose_setting_open(uint16_t setting, uint8_t mark, uint8_t *p_mark, uint32_t *p_setting_chosen)
{
	uint8_t value_byte = 0;
	uint32_t setting_chosen = 0;

	test_open_page(mark);
	test_mark_setting(setting, &value_byte);
	*p_mark = value_byte;
	test_choose_setting_run(setting, *p_mark, p_mark, &setting_chosen);
	*p_setting_chosen = setting_chosen;
}

/* Runs the menu; a chosen line becomes the setting (carry set) */
void test_choose_setting_run(uint16_t setting, uint8_t choice, uint8_t *p_choice, uint32_t *p_setting_chosen)
{
	uint32_t setting_chosen = 0, setting_off = 0;
	uint8_t colour_low = 0, value = 0, value_byte = 0;

	test_menu_update(choice, &choice, &setting_chosen);
	if (setting_chosen == 0u)
	{
		test_mark_setting(setting, &colour_low);
		choice = colour_low;
	}
	else
	{
		test_read_setting(setting, &value_byte, &setting_off);
		test_mark_line(0u, value_byte);
		value = choice - 1u;
		test_write_setting(setting, value);
		test_mark_setting(setting, &colour_low);
		setting_chosen = 1u;
		choice = colour_low;
	}
	*p_choice = choice;
	*p_setting_chosen = setting_chosen;
}

/* Colours the line of the setting's current value. */
void test_mark_setting(uint16_t setting, uint8_t *p_line)
{
	uint32_t setting_off = 0;

	test_read_setting(setting, p_line, &setting_off);
	test_mark_line(0x40u, *p_line);
}

/* The 8-7 FACTORY SETTING page, by its step */
void test_factory_setting_page(void)
{
	uint8_t ignored8 = 0;

	switch (ram.test_page_step)
	{
	case TEST_FACTORY_SETTING_APPLY:
		test_factory_setting_apply();
		return;
	case TEST_FACTORY_SETTING_WAIT:
		test_factory_setting_wait(&ignored8);
		return;
	}
}

/* Writes the factory settings and prints COMPLETE. */
void test_factory_setting_apply(void)
{
	uint16_t place = 0;
	const uint8_t *text = NULL;

	text = test_text_factory_setting;
	place = 0u;
	test_print(0u, &place, &text);
	eeprom_write_defaults();
	test_open_page(0x11u);
}

/* Runs the page's menu */
void test_factory_setting_wait(uint8_t *p_menu_line)
{
	uint32_t line_chosen = 0;

	test_menu_update(*p_menu_line, p_menu_line, &line_chosen);
}

/* The premium start's OFF/ON choice, then the coin settings that go with it */
void test_premium_start_page(void)
{
	uint32_t setting_off = 0, setting_chosen = 0;
	uint8_t choice = 0, next_page = 0, premium_coins = 0, choice_2 = 0;

	choice_2 = 0x12u;
	test_choose_setting(ADDRESS(&ram.test_premium_start), &choice_2, &setting_chosen);
	choice = choice_2;
	if (setting_chosen == 0u)
		return;
	if (choice != 0u)
	{
		test_read_setting(FIRST_CREDIT_COINS_SETTING_CELL, &premium_coins, &setting_off);
		if (setting_off)
			premium_coins++;
		ram.test_premium_coins = premium_coins - 2u;
		next_page = TEST_PREMIUM_COINS_PAGE;
	}
	else
	{
		test_read_setting(FIRST_CREDIT_COINS_SETTING_CELL, &choice_2, &setting_off);
		if (setting_off == 0u)
			test_write_setting(FIRST_CREDIT_COINS_SETTING_CELL, choice);
		next_page = TEST_COINAGE_PAGE;
	}
	fill_tiles(TEXT_AT(12, 11), 0x10u, 0x600u);
	if (next_page != TEST_PREMIUM_COINS_PAGE)
	{
		ram.test_page = next_page;
		ram.test_page_step = 0u;
		ram.test_cursor = 0u;
		return;
	}
	test_open_coinage_page(0x15u);
	ram.test_page = next_page;
	ram.test_page_step = 0u;
	ram.test_cursor = 0u;
}

/* The coin settings' page without the premium start */
void test_coinage_page(void)
{
	uint8_t choice = 0;
	uint32_t setting_chosen = 0;

	choice = 0x13u;
	test_choose_setting(COIN_SETTING_CELL, &choice, &setting_chosen);
}

/* The extra coins for the premium start (1-5), stored as the setting less 2 */
void test_premium_coins_page(void)
{
	uint32_t setting_chosen = 0;
	uint8_t choice = 0, value = 0;

	choice = 0x14u;
	test_choose_setting(ADDRESS(&ram.test_premium_coins), &choice, &setting_chosen);
	if (setting_chosen == 0u)
		return;
	value = choice + 2u;
	test_write_setting(FIRST_CREDIT_COINS_SETTING_CELL, value);
	ram.test_page = TEST_PREMIUM_COINAGE_PAGE;
	ram.test_page_step = 0u;
	ram.test_cursor = 0u;
}

/* The coin settings' page with the premium start */
void test_premium_coinage_page(void)
{
	uint8_t choice = 0;
	uint32_t setting_chosen = 0;

	choice = 0x15u;
	test_choose_setting(COIN_SETTING_CELL, &choice, &setting_chosen);
}
