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
	switch (ram.test_page_step)
	{
	case TEST_OPTIONS_OPEN:
		test_options_open();
		return;
	case TEST_MENU_UPDATE:
		test_menu_update();
		return;
	}
}

/* Prints an S unless the count was 1 */
uint16_t test_print_plural(uint16_t tiles, uint8_t count)
{
	if (count == 1)
		return tiles;
	return test_put_tile(tiles, 0x23, 0);
}

/* Prints the coin setting as n COIN(S) n CREDIT(S), the continue's with the extra coins */
void test_print_coinage(uint16_t tiles)
{
	uint8_t coinage = test_read_setting(COIN_SETTING_CELL);
	uint8_t coins = coin_setting_coin_digits[(int8_t)coinage + 1] - '0';

	if (ram.test_coinage_line == 0)
	{
		uint8_t extra_coins = test_read_setting(FIRST_CREDIT_COINS_SETTING_CELL);

		coins += extra_coins;
	}
	uint8_t colour = 0;
	tiles = test_put_tile(tiles, coins, 0);
	tiles++;
	test_print(colour, &tiles, test_text_coin);
	tiles = test_print_plural(tiles, coins);
	tiles++;
	uint8_t credits_digit = coin_setting_credit_digits[(int8_t)coinage + 1] - '0';
	tiles = test_put_tile(tiles, credits_digit, colour);
	test_print(colour, &tiles, test_text_credit);
	test_print_plural(tiles, credits_digit);
}

/* Prints the options page with every setting's value */
void test_options_open(void)
{
	ram.test_coinage_line = 0;
	test_print_coinage(TEXT_AT(31, 6));
	ram.test_coinage_line++;
	test_print_coinage(TEXT_AT(31, 7));
	uint8_t players_digit = test_read_setting(LIVES_SETTING_CELL) + 1;
	uint16_t tiles = test_put_tile(TEXT_AT(31, 10), players_digit, 0);
	test_print(0, &tiles, test_text_player);
	test_print_plural(tiles, players_digit);
	uint8_t setting_byte = test_read_setting(DIFFICULTY_SETTING_CELL);
	tiles = TEXT_AT(31, 13);
	const uint8_t *text = test_mode_words[(int8_t)(setting_byte << 1) / 2 + 31];
	uint8_t colour = 0;
	test_print(colour, &tiles, text);
	test_print_off_on(TEXT_AT(31, 16), test_read_setting(ATTRACT_SOUND_SETTING_CELL));
	setting_byte = test_read_setting(SCREEN_FLIP_SETTING_CELL);
	tiles = TEXT_AT(31, 19);
	text = test_text_normal;
	if (setting_byte != 0)
		text = test_text_upside_down;
	test_print(colour, &tiles, text);
	setting_byte = test_read_setting(SOUND_OUTPUT_SETTING_CELL);
	tiles = TEXT_AT(31, 22);
	text = test_text_monaural;
	if (setting_byte != 0)
		text = test_text_stereo;
	test_print(colour, &tiles, text);
	test_open_page(8);
}

/* Prints OFF or ON for B */
void test_print_off_on(uint16_t tiles, uint8_t value)
{
	const uint8_t *text = test_text_off;

	if (value != 0)
		text = test_text_on;
	test_print(0, &tiles, text);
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
	if (test_read_setting(COIN_SLOTS_SETTING_CELL))
	{
		uint8_t choice = 10;

		test_choose_setting(COIN_SETTING_CELL, &choice);
		return;
	}
	uint8_t premium_coins = test_read_setting(FIRST_CREDIT_COINS_SETTING_CELL);
	uint8_t next_page;
	if (premium_coins == 0)
		next_page = 19;
	else
	{
		ram.test_premium_start = 1;
		test_open_page_marked(TEST_PREMIUM_COINS_PAGE, premium_coins - 2);
		next_page = 21;
	}
	test_open_coinage_page(next_page);
	ram.test_page_step = 0;
	ram.test_page = TEST_PREMIUM_START_PAGE;
}

/* Opens page A with the coin setting's line marked */
void test_open_coinage_page(uint8_t page_and_line)
{
	test_open_page_marked(page_and_line, test_read_setting(COIN_SETTING_CELL));
}

/* Makes a page the current one, prints it and marks one of its lines */
void test_open_page_marked(uint8_t page, uint8_t line)
{
	ram.test_page = page;
	test_open_page(page);
	test_mark_line(0x40, line);
}

/* The 8-2 NUMBER OF PLAYERS page */
void test_players_page(void)
{
	uint8_t choice = 12;

	test_choose_setting(LIVES_SETTING_CELL, &choice);
}

/* The 8-3 DIFFICULTY page */
void test_difficulty_page(void)
{
	uint8_t choice = 13;

	test_choose_setting(DIFFICULTY_SETTING_CELL, &choice);
}

/* The 8-4 SOUND IN ATTRACT MODE page */
void test_attract_sound_page(void)
{
	uint8_t choice = 14;

	test_choose_setting(ATTRACT_SOUND_SETTING_CELL, &choice);
}

/* The 8-5 VIDEO SCREEN FLIP page, turning the layers round as it is chosen */
void test_screen_flip_page(void)
{
	uint8_t choice = 15;

	test_choose_setting(SCREEN_FLIP_SETTING_CELL, &choice);
	flip_layers(choice != 0);
}

/* The 8-6 SOUND OUTPUT page (monaural or stereo) */
void test_sound_output_page(void)
{
	uint8_t choice = 16;

	test_choose_setting(SOUND_OUTPUT_SETTING_CELL, &choice);
}

/* A test mode page that chooses a setting among its lines, running its current page step. */
bool test_choose_setting(uint16_t setting, uint8_t *p_choice)
{
	bool setting_chosen = false;

	switch (ram.test_page_step)
	{
	case TEST_CHOOSE_SETTING_OPEN:
		setting_chosen = test_choose_setting_open(setting, p_choice);
		break;
	case TEST_CHOOSE_SETTING_RUN:
		setting_chosen = test_choose_setting_run(setting, p_choice);
		break;
	}
	return setting_chosen;
}

/* Prints the setting's page and marks its value's line */
bool test_choose_setting_open(uint16_t setting, uint8_t *p_mark)
{
	test_open_page(*p_mark);
	test_mark_setting(setting);
	return test_choose_setting_run(setting, p_mark);
}

/* Runs the menu. True when a line is chosen: it becomes the setting. */
bool test_choose_setting_run(uint16_t setting, uint8_t *p_choice)
{
	bool setting_chosen = test_menu_update();
	uint8_t colour_low;

	if (!setting_chosen)
		colour_low = test_mark_setting(setting);
	else
	{
		uint8_t choice = konami_divx((int8_t)test_menu_cursor_variable()->value, 3);

		test_mark_line(0, test_read_setting(setting));
		test_write_setting(setting, choice - 1);
		colour_low = test_mark_setting(setting);
		setting_chosen = true;
	}
	*p_choice = colour_low;
	return setting_chosen;
}

/* Colours the line of the setting's current value. */
uint8_t test_mark_setting(uint16_t setting)
{
	uint8_t line = test_read_setting(setting);

	test_mark_line(0x40, line);
	return line;
}

/* The 8-7 FACTORY SETTING page, by its step */
void test_factory_setting_page(void)
{
	switch (ram.test_page_step)
	{
	case TEST_FACTORY_SETTING_APPLY:
		test_factory_setting_apply();
		return;
	case TEST_FACTORY_SETTING_WAIT:
		test_factory_setting_wait();
		return;
	}
}

/* Writes the factory settings and prints COMPLETE. */
void test_factory_setting_apply(void)
{
	uint16_t place = 0;

	test_print(0, &place, test_text_factory_setting);
	eeprom_write_defaults();
	test_open_page(17);
}

/* Runs the page's menu */
void test_factory_setting_wait(void)
{
	test_menu_update();
}

/* The premium start's OFF/ON choice, then the coin settings that go with it */
void test_premium_start_page(void)
{
	uint8_t choice = 18;
	bool setting_chosen = test_choose_setting(ADDRESS(&ram.test_premium_start), &choice);

	if (!setting_chosen)
		return;
	uint8_t next_page;
	if (choice != 0)
	{
		uint8_t premium_coins = test_read_setting(FIRST_CREDIT_COINS_SETTING_CELL);

		if (premium_coins == 0)
			premium_coins++;
		ram.test_premium_coins = premium_coins - 2;
		next_page = TEST_PREMIUM_COINS_PAGE;
	}
	else
	{
		if (test_read_setting(FIRST_CREDIT_COINS_SETTING_CELL))
			test_write_setting(FIRST_CREDIT_COINS_SETTING_CELL, choice);
		next_page = TEST_COINAGE_PAGE;
	}
	fill_tiles(TEXT_AT(12, 11), BLANK_TILE, 1536);
	if (next_page == TEST_PREMIUM_COINS_PAGE)
		test_open_coinage_page(21);
	ram.test_page = next_page;
	ram.test_page_step = 0;
	ram.test_cursor = 0;
}

/* The coin settings' page without the premium start */
void test_coinage_page(void)
{
	uint8_t choice = 19;

	test_choose_setting(COIN_SETTING_CELL, &choice);
}

/* The extra coins for the premium start (1-5), stored as the setting less 2 */
void test_premium_coins_page(void)
{
	uint8_t choice = 20;

	if (!test_choose_setting(ADDRESS(&ram.test_premium_coins), &choice))
		return;
	test_write_setting(FIRST_CREDIT_COINS_SETTING_CELL, choice + 2);
	ram.test_page = TEST_PREMIUM_COINAGE_PAGE;
	ram.test_page_step = 0;
	ram.test_cursor = 0;
}

/* The coin settings' page with the premium start */
void test_premium_coinage_page(void)
{
	uint8_t choice = 21;

	test_choose_setting(COIN_SETTING_CELL, &choice);
}
