/**
 *    Name:        test_mode/options.c
 *    Description: start buttons and the coin/game options
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    31-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* The 8 COIN/GAME OPTIONS page, by its step */
void test_options_page(void)
{
	switch (game.test_page_step)
	{
	case TEST_OPTIONS_OPEN:
		test_options_open();
		return;
	case TEST_MENU_UPDATE:
		test_menu_update();
		return;
	}
}

/* Prints an S unless the count was 1; gives the column after what is there */
uint8_t test_print_plural(uint8_t column, uint8_t row, uint8_t count)
{
	if (count == 1)
		return column;
	test_put_tile(column, row, 0x23, 0);
	return column + 1;
}

/* Prints a coin setting line as n COIN(S) n CREDIT(S); the first of the two lines counts the first
   credit's extra coins. */
void test_print_coinage(uint8_t column, uint8_t row)
{
	int8_t coinage = test_read_setting(COIN_SETTING_CELL);
	uint8_t coins = coin_setting_coin_digits[coinage + 1] - '0';

	if (game.test_coinage_line == 0)
	{
		uint8_t extra_coins = test_read_setting(FIRST_CREDIT_COINS_SETTING_CELL);

		coins += extra_coins;
	}
	uint8_t colour = 0;
	test_put_tile(column, row, coins, 0);
	column += 2;
	test_print(colour, &column, &row, test_text_coin);
	column = test_print_plural(column, row, coins) + 1;
	uint8_t credits_digit = coin_setting_credit_digits[coinage + 1] - '0';
	test_put_tile(column, row, credits_digit, colour);
	column++;
	test_print(colour, &column, &row, test_text_credit);
	test_print_plural(column, row, credits_digit);
}

/* Prints the options page with every setting's value */
void test_options_open(void)
{
	game.test_coinage_line = 0;
	test_print_coinage(31, 6);
	game.test_coinage_line++;
	test_print_coinage(31, 7);
	uint8_t players_digit = test_read_setting(LIVES_SETTING_CELL) + 1;
	uint8_t column = 31;
	uint8_t row = 10;
	test_put_tile(column, row, players_digit, 0);
	column++;
	test_print(0, &column, &row, test_text_player);
	test_print_plural(column, row, players_digit);
	uint8_t difficulty = test_read_setting(DIFFICULTY_SETTING_CELL);
	column = 31;
	row = 13;
	uint8_t colour = 0;
	test_print(colour, &column, &row, test_mode_words[difficulty + 31]);
	test_print_off_on(31, 16, test_read_setting(ATTRACT_SOUND_SETTING_CELL));
	uint8_t upside_down = test_read_setting(SCREEN_FLIP_SETTING_CELL);
	column = 31;
	row = 19;
	const uint8_t *text = test_text_normal;
	if (upside_down != 0)
		text = test_text_upside_down;
	test_print(colour, &column, &row, text);
	uint8_t stereo = test_read_setting(SOUND_OUTPUT_SETTING_CELL);
	column = 31;
	row = 22;
	text = test_text_monaural;
	if (stereo != 0)
		text = test_text_stereo;
	test_print(colour, &column, &row, text);
	test_open_page(8);
}

/* Prints OFF or ON for the value given. */
void test_print_off_on(uint8_t column, uint8_t row, uint8_t value)
{
	const uint8_t *text = test_text_off;

	if (value != 0)
		text = test_text_on;
	test_print(0, &column, &row, text);
}

/* Leaves the test mode: resets the sound, then starts the game again */
void test_exit(void)
{
	reset_sound();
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
		game.test_premium_start = 1;
		test_open_page_marked(TEST_PREMIUM_COINS_PAGE, premium_coins - 2);
		next_page = 21;
	}
	test_open_coinage_page(next_page);
	game.test_page_step = 0;
	game.test_page = TEST_PREMIUM_START_PAGE;
}

/* Opens the page given with the coin setting's line marked */
void test_open_coinage_page(uint8_t page)
{
	test_open_page_marked(page, test_read_setting(COIN_SETTING_CELL));
}

/* Makes a page the current one, prints it and marks one of its lines */
void test_open_page_marked(uint8_t page, uint8_t line)
{
	game.test_page = page;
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

	switch (game.test_page_step)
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

	if (setting_chosen)
	{
		uint8_t choice = *game.test_menu_cursor_variable / 3;

		test_mark_line(0, test_read_setting(setting));
		test_write_setting(setting, choice - 1);
	}
	*p_choice = test_mark_setting(setting);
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
	switch (game.test_page_step)
	{
	case TEST_FACTORY_SETTING_APPLY:
		test_factory_setting_apply();
		return;
	case TEST_FACTORY_SETTING_WAIT:
		test_menu_update();
		return;
	}
}

/* Writes the factory settings and prints COMPLETE. */
void test_factory_setting_apply(void)
{
	uint8_t column = 0;
	uint8_t row = 0;

	test_print(0, &column, &row, test_text_factory_setting);
	eeprom_write_defaults();
	test_open_page(17);
}

/* The premium start's OFF/ON choice, then the coin settings that go with it */
void test_premium_start_page(void)
{
	uint8_t choice = 18;
	bool setting_chosen = test_choose_setting(PREMIUM_START_CHOICE, &choice);

	if (!setting_chosen)
		return;
	uint8_t next_page;
	if (choice != 0)
	{
		uint8_t premium_coins = test_read_setting(FIRST_CREDIT_COINS_SETTING_CELL);

		if (premium_coins == 0)
			premium_coins++;
		game.test_premium_coins = premium_coins - 2;
		next_page = TEST_PREMIUM_COINS_PAGE;
	}
	else
	{
		if (test_read_setting(FIRST_CREDIT_COINS_SETTING_CELL))
			test_write_setting(FIRST_CREDIT_COINS_SETTING_CELL, choice);
		next_page = TEST_COINAGE_PAGE;
	}
	tile_cells(LAYER_TEXT, 12, 11, LAYER_COLUMNS - 12, 1, BLANK_TILE);
	tile_cells(LAYER_TEXT, 0, 12, LAYER_COLUMNS, LAYER_ROWS - 12, BLANK_TILE);
	if (next_page == TEST_PREMIUM_COINS_PAGE)
		test_open_coinage_page(21);
	game.test_page = next_page;
	game.test_page_step = 0;
	game.test_cursor = 0;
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

	if (!test_choose_setting(PREMIUM_COINS_CHOICE, &choice))
		return;
	test_write_setting(FIRST_CREDIT_COINS_SETTING_CELL, choice + 2);
	game.test_page = TEST_PREMIUM_COINAGE_PAGE;
	game.test_page_step = 0;
	game.test_cursor = 0;
}

/* The coin settings' page with the premium start */
void test_premium_coinage_page(void)
{
	uint8_t choice = 21;

	test_choose_setting(COIN_SETTING_CELL, &choice);
}
