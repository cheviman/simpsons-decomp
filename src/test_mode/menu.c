/**
 *    Name:        test_mode/menu.c
 *    Description: the test mode's page runner
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Runs the test mode's page: the options, each option's own, or the exit */
void test_run_page(void)
{
	switch (ram.test_page & 0x7F)
	{
	case TEST_EXIT:
	case TEST_EXIT_2:
		test_exit();
		break;
	case TEST_OPTIONS_PAGE:
		test_options_page();
		break;
	case TEST_COIN_SETTING_PAGE:
		test_coin_setting_page();
		break;
	case TEST_PLAYERS_PAGE:
	case TEST_PLAYERS_PAGE_2:
		test_players_page();
		break;
	case TEST_DIFFICULTY_PAGE:
		test_difficulty_page();
		break;
	case TEST_ATTRACT_SOUND_PAGE:
		test_attract_sound_page();
		break;
	case TEST_SCREEN_FLIP_PAGE:
		test_screen_flip_page();
		break;
	case TEST_SOUND_OUTPUT_PAGE:
		test_sound_output_page();
		break;
	case TEST_FACTORY_SETTING_PAGE:
		test_factory_setting_page();
		break;
	case TEST_PREMIUM_START_PAGE:
		test_premium_start_page();
		break;
	case TEST_COINAGE_PAGE:
		test_coinage_page();
		break;
	case TEST_PREMIUM_COINS_PAGE:
		test_premium_coins_page();
		break;
	case TEST_PREMIUM_COINAGE_PAGE:
		test_premium_coinage_page();
		break;
	case TEST_MENU_OPEN:
		test_menu_open();
		break;
	}
}

/* Loads the test mode's palettes, silences the sound and goes to the options' page */
void test_menu_open(void)
{
	for (uint8_t palette = 0; palette < 8; palette++)
	{
		uint16_t colour_place = test_mode_palettes[palette].destination;

		for (uint8_t colour = 0; colour < 16; colour++)
			set_palette_colour(colour_place + 2 * colour, LIST_OF(TEST_MODE_DATA, uint16_t, test_mode_palettes_ADDRESS)[palette * 17 + 1 + colour]);
	}
	test_silence();
	vector_clear_text_layer();
	ram.test_page = TEST_OPTIONS_PAGE;
	ram.test_page_step = 0;
}

/* Moves the cursor with the 1P joystick, and on SHOOT1 goes to the line's page or hands back its line */
bool test_menu_update(void)
{
	struct word_variable *menu_lines = WORD_VARIABLE(ADDRESS(&ram.test_menu_lines));
	uint8_t up_down_bits = player_switches(0) & 0xC;

	if (up_down_bits == 0)
		ram.test_cursor_repeat = 0;
	else if (ram.test_cursor_repeat != 0)
		ram.test_cursor_repeat--;
	else
	{
		uint8_t old_cursor = test_menu_cursor_variable()->value;
		int8_t cursor = test_menu_cursor_steps[up_down_bits >> 2] + test_menu_cursor_variable()->value;

		if (cursor < 0)
			cursor = ram.test_menu_length - 3;
		if (ram.test_menu_length <= cursor)
			cursor = 0;
		test_menu_cursor_variable()->value = cursor;
		uint16_t cursor_place = DATA_OF(TEST_MODE_DATA, struct test_menu_line, menu_lines->value + old_cursor)->cursor;
		put_tile(cursor_place, BLANK_TILE);
		test_unmark_row(cursor_place, 0);
		ram.test_cursor_repeat = 7;
		ram.test_cursor_repeat = 7;
	}
	const struct test_menu_line *line_record = DATA_OF(TEST_MODE_DATA, struct test_menu_line, menu_lines->value + test_menu_cursor_variable()->value);
	uint16_t cursor_place = line_record->cursor;
	put_tile(cursor_place, 0xA0);
	test_colour_row(cursor_place, 0x40);
	if (!(ELEMENT(ram.player_controls, 2) & 0x10))
		return false;
	put_tile(cursor_place, BLANK_TILE);
	uint8_t page = LIST_OF(TEST_MODE_DATA, uint8_t, menu_lines->value)[test_menu_cursor_variable()->value + 2];
	if (page == 32)
		return true;
	ram.test_page = page;
	ram.test_page_step = 0;
	test_silence();
	vector_clear_layer_a();
	vector_clear_layer_b();
	vector_clear_text_layer();
	ram.test_cursor = 0;
	return false;
}

/* Colours menu line B's row with A */
void test_mark_line(uint8_t colour, uint8_t line)
{
	uint8_t line_offset = 3 * (line + 1);

	test_colour_row(DATA_OF(TEST_MODE_DATA, struct test_menu_line, ram.test_menu_lines + line_offset)->cursor, colour);
}

/* Takes the mark off a row of the test screen by colouring it with the colour given. */
void test_unmark_row(uint16_t row, uint8_t colour)
{
	test_colour_row(row, colour);
}

/* Colours a row of the test screen, narrower on the later pages. */
void test_colour_row(uint16_t row, uint8_t colour)
{
	uint16_t place = (row & ~(LAYER_COLUMNS - 1)) + 15;
	uint8_t page = ram.test_page;

	if (page == TEST_PREMIUM_COINAGE_PAGE)
		place += 17;
	uint16_t count = 36;
	if ((int8_t)page >= TEST_PREMIUM_COINS_PAGE)
		count = 18;
	colour_tiles(place, colour, count);
}

/* Writes a test mode setting: one kept in the EEPROM, with its sum, else one of the premium coins or
   premium start variables. */
void test_write_setting(uint16_t setting, uint8_t value)
{
	if (setting < FIRST_SETTING_CELL || setting > LAST_SETTING_CELL)
	{
		if (setting == ADDRESS(&ram.test_premium_coins))
			ram.test_premium_coins = value;
		else
			ram.test_premium_start = value;
		return;
	}
	uint8_t eeprom_cell = setting - SETTING_CELLS;
	eeprom_write(value | (eeprom_cell << 8));
	eeprom_write_sum();
}

/* Reads a test mode setting, from the EEPROM or else from the premium variables, and says whether it is
   off. */
uint8_t test_read_setting(uint16_t setting)
{
	if (setting < FIRST_SETTING_CELL || setting > LAST_SETTING_CELL)
		return setting == ADDRESS(&ram.test_premium_coins) ? ram.test_premium_coins : ram.test_premium_start;
	uint8_t eeprom_cell = setting - SETTING_CELLS;
	return eeprom_read(eeprom_cell);
}

/* Prints test_mode_texts[A] and takes its menu: its length, cursor variable and lines */
void test_open_page(uint8_t text_number)
{
	uint16_t menu = test_mode_texts[text_number];
	const uint8_t *text_start = LIST_OF(TEST_MODE_DATA, uint8_t, menu);
	uint16_t place = 0;
	const uint8_t *text = test_print(0, &place, text_start);

	menu += (uint16_t)(text - text_start);
	ram.test_menu_length = *text;
	ram.test_menu_cursor_variable = data_word(text + 1);
	ram.test_check_cursor = 0;
	ram.test_menu_lines = menu + 3;
	ram.test_page_step++;
}

/* The test mode's printer: handles letters, screen places, new lines, words from its list and hex bytes,
   until the text ends. */
const uint8_t *test_print(uint8_t colour_byte, uint16_t *p_tiles, const uint8_t *text)
{
	uint16_t tiles = *p_tiles;
	uint16_t line_start = tiles;

	ram.test_print_down = 0;
	for (;;)
	{
		uint8_t character = *text;

		text++;
		if (character < 0xC0)
		{
			if (character < '0')
			{
				tiles = TEXT_AT(12 + *text, 2 + character);
				text++;
				line_start = tiles;
				ram.test_print_down = 0;
				continue;
			}
			tiles = test_put_tile(tiles, character - '0', colour_byte);
			if (!ram.test_print_down)
				continue;
			tiles += LAYER_COLUMNS - 1;
			continue;
		}
		uint8_t command = character + 0x39;
		if (character >= 0xC7)
		{
			test_print(colour_byte, &tiles, test_mode_words[command]);
			if (command == 0)
				break;
			continue;
		}
		command += 7;
		switch (command & 0x7F)
		{
		case 0:
			break;
		case 1:
			tiles = line_start + LAYER_COLUMNS;
			line_start = tiles;
			ram.test_print_down = 0;
			continue;
		case 2:
			tiles = line_start + 2 * LAYER_COLUMNS;
			line_start = tiles;
			ram.test_print_down = 0;
			continue;
		case 3:
			tiles = line_start;
			if (ram.test_print_down)
				tiles += 3;
			else
				tiles += 3 * LAYER_COLUMNS;
			line_start = tiles;
			ram.test_print_down = 0;
			continue;
		case 4:
			tiles = line_start;
			if (ram.test_print_down)
				tiles += 4;
			else
				tiles += 4 * LAYER_COLUMNS;
			line_start = tiles;
			ram.test_print_down = 0;
			continue;
		case 5:
		{
			struct byte_variable *shown_variable = BYTE_VARIABLE(data_word(text));

			text += 2;
			tiles = test_print_hex(tiles, shown_variable->value);
			continue;
		}
		case 6:
			ram.test_print_down++;
			continue;
		}
		break;
	}
	*p_tiles = tiles;
	return text;
}

/* Puts a tile in its colour at the place and returns the next place. */
uint16_t test_put_tile(uint16_t tiles, uint8_t tile, uint8_t colour)
{
	draw_tile(tiles, tile, colour);
	tiles++;
	return tiles;
}

/* Prints a byte as two hex digits at the place and moves the place on. */
uint16_t test_print_hex(uint16_t tiles, uint8_t printed_byte)
{
	put_tile(tiles, test_mode_hex_digit_tiles[printed_byte >> 4]);
	uint16_t low_digit_place = tiles + 1;
	put_tile(low_digit_place, test_mode_hex_digit_tiles[printed_byte & 0xF]);
	return low_digit_place + 1;
}

/* Queues the command that turns all sounds off. */
void test_silence(void)
{
	vector_queue_sound(SOUND_STOP);
}
