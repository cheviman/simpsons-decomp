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
	switch (ram.test_page & 0x7Fu)
	{
	case TEST_EXIT:
		test_exit();
		break;
	case TEST_OPTIONS_PAGE:
		test_options_page();
		break;
	case TEST_EXIT_2:
		test_exit();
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
	uint8_t palette = 0, colour = 0;
	uint16_t colour_place = 0;

	for (palette = 0u; palette < 8u; palette++)
	{
		colour_place = test_mode_palettes[palette].destination;
		for (colour = 0u; colour < 16u; colour++)
			set_palette_colour(colour_place + 2u * colour, LIST_OF(TEST_MODE_DATA, uint16_t, test_mode_palettes_ADDRESS)[palette * 0x11u + 1u + colour]);
	}
	test_silence();
	vector_clear_text_layer();
	ram.test_page = TEST_OPTIONS_PAGE;
	ram.test_page_step = 0u;
}

/* Moves the cursor with the 1P joystick, and on SHOOT1 goes to the line's page or hands back its line */
void test_menu_update(uint8_t menu_line, uint8_t *p_menu_line, uint32_t *p_line_chosen)
{
	uint8_t colour_byte = 0, kept_line_2 = 0, menu_line_kept = 0, kept_line = 0, old_cursor = 0, page = 0, up_down_bits = 0;
	uint32_t line_chosen = 0;
	int8_t cursor = 0;
	uint16_t cursor_place = 0, cursor_2 = 0;
	const uint8_t *line_bytes = NULL;
	const struct test_menu_line *line_record = NULL;
	struct word_variable *menu_lines = NULL;

	kept_line = menu_line;
	menu_lines = WORD_VARIABLE(ADDRESS(&ram.test_menu_lines));
	up_down_bits = player_switches(0u) & 0xCu;
	if (up_down_bits == 0u)
		ram.test_cursor_repeat = 0u;
	else if (ram.test_cursor_repeat != 0u)
		ram.test_cursor_repeat--;
	else
	{
		old_cursor = BYTE_VARIABLE(ram.test_menu_cursor_variable)->value;
		cursor = test_menu_cursor_steps[up_down_bits >> 2] + BYTE_VARIABLE(ram.test_menu_cursor_variable)->value;
		if (cursor < 0)
			cursor = ram.test_menu_length - 3u;
		if (ram.test_menu_length <= cursor)
			cursor = 0;
		BYTE_VARIABLE(ram.test_menu_cursor_variable)->value = cursor;
		line_record = DATA_OF(TEST_MODE_DATA, struct test_menu_line, menu_lines->value + old_cursor);
		cursor_place = line_record->cursor;
		put_tile(cursor_place, 0x10u);
		colour_byte = 0u;
		kept_line_2 = 0x10u;
		test_unmark_row(cursor_place, colour_byte);
		kept_line = kept_line_2;
		ram.test_cursor_repeat = 7u;
		ram.test_cursor_repeat = 7u;
	}
	line_record = DATA_OF(TEST_MODE_DATA, struct test_menu_line, menu_lines->value + BYTE_VARIABLE(ram.test_menu_cursor_variable)->value);
	cursor_place = line_record->cursor;
	put_tile(cursor_place, 0xA0u);
	test_colour_row(cursor_place, 0x40u);
	if ((ELEMENT(ram.player_controls, 2) & 0x10u) == 0u)
	{
		line_chosen = 0u;
		menu_line_kept = kept_line;
	}
	else
	{
		put_tile(cursor_place, 0x10u);
		line_bytes = LIST_OF(TEST_MODE_DATA, uint8_t, menu_lines->value);
		page = line_bytes[BYTE_VARIABLE(ram.test_menu_cursor_variable)->value + 2];
		if (page == 0x20u)
		{
			cursor_2 = (int8_t)BYTE_VARIABLE(ram.test_menu_cursor_variable)->value;
			line_chosen = 1u;
			menu_line_kept = (uint8_t)konami_divx(cursor_2, 3u);
		}
		else
		{
			ram.test_page = page;
			ram.test_page_step = 0u;
			test_silence();
			vector_clear_layer_a();
			vector_clear_layer_b();
			vector_clear_text_layer();
			kept_line = 0u;
			ram.test_cursor = 0u;
			line_chosen = 0u;
			menu_line_kept = kept_line;
		}
	}
	*p_menu_line = menu_line_kept;
	*p_line_chosen = line_chosen;
}

/* Colours menu line B's row with A */
void test_mark_line(uint8_t colour, uint8_t line)
{
	uint8_t line_offset = 0;

	line_offset = 3u * (line + 1u);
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
	uint8_t page = 0;
	uint16_t colour_place = 0, count = 0, row_colours = 0;

	row_colours = row - TILE_TO_COLOUR;
	colour_place = (row_colours & ~0xFFu) | ((row_colours & 0xC0u) + 0xFu);
	page = ram.test_page;
	if (page == TEST_PREMIUM_COINAGE_PAGE)
		colour_place += 0x11u;
	count = 0x24u;
	if ((int8_t)page >= TEST_PREMIUM_COINS_PAGE)
		count = 0x12u;
	fill_bytes(colour_place, colour, count);
}

/* Writes a test mode setting: one kept in the EEPROM, with its sum, else one of the premium coins or
   premium start variables. */
void test_write_setting(uint16_t setting, uint8_t value)
{
	uint16_t cell = 0;
	uint8_t eeprom_cell = 0;

	if (setting < FIRST_SETTING_CELL || setting > LAST_SETTING_CELL)
	{
		if (setting == ADDRESS(&ram.test_premium_coins))
			ram.test_premium_coins = value;
		else
			ram.test_premium_start = value;
		return;
	}
	eeprom_cell = setting - SETTING_CELLS;
	cell = value | (eeprom_cell << 8);
	eeprom_write(cell);
	eeprom_write_sum();
}

/* Reads a test mode setting, from the EEPROM or else from the premium variables, and says whether it is
   off. */
void test_read_setting(uint16_t setting, uint8_t *p_value_byte, uint32_t *p_setting_off)
{
	uint32_t setting_off = 0;
	uint8_t eeprom_cell = 0, setting_byte = 0;

	if (setting < FIRST_SETTING_CELL || setting > LAST_SETTING_CELL)
	{
		setting_byte = setting == ADDRESS(&ram.test_premium_coins) ? ram.test_premium_coins : ram.test_premium_start;
		setting_off = setting_byte == 0u;
	}
	else
	{
		eeprom_cell = setting - SETTING_CELLS;
		setting_byte = eeprom_read(eeprom_cell);
		setting_off = setting_byte == 0u;
	}
	*p_value_byte = setting_byte;
	*p_setting_off = setting_off;
}

/* Prints test_mode_texts[A] and takes its menu: its length, cursor variable and lines */
void test_open_page(uint8_t text_number)
{
	uint16_t place = 0, menu = 0;
	const uint8_t *text = NULL, *text_start = NULL;

	menu = test_mode_texts[text_number];
	text_start = LIST_OF(TEST_MODE_DATA, uint8_t, menu);
	text = text_start;
	place = 0u;
	test_print(0u, &place, &text);
	menu += (uint16_t)(text - text_start);
	ram.test_menu_length = *text;
	ram.test_menu_cursor_variable = data_word(text + 1);
	ram.test_check_cursor = 0u;
	ram.test_menu_lines = menu + 3u;
	ram.test_page_step++;
}

/* The test mode's printer: handles letters, screen places, new lines, words from its list and hex bytes,
   until the text ends. */
void test_print(uint8_t colour_byte, uint16_t *p_tiles, const uint8_t **p_text)
{
	uint16_t tiles = *p_tiles;
	const uint8_t *text = *p_text, *saved_text = NULL;
	uint8_t character = 0, command = 0, tile = 0;
	struct byte_variable *shown_variable = NULL;
	uint16_t line_start = 0, place_row_offset = 0;

	line_start = tiles;
	ram.test_print_down = 0u;
	for (;;)
	{
		character = *text;
		text++;
		if (character < 0xC0u)
		{
			tile = character - 0x30u;
			if (character < 0x30u)
			{
				place_row_offset = (uint8_t)(tile + 0x30u) << 6;
				tiles = ((place_row_offset & ~0xFFu) | (uint8_t)(place_row_offset + *text)) + TEXT_AT(12, 2);
				text++;
				line_start = tiles;
				ram.test_print_down = 0u;
				continue;
			}
			tiles = test_put_tile(tiles, tile, colour_byte);
			if (ram.test_print_down == 0u)
				continue;
			tiles += LAYER_COLUMNS - 1u;
			continue;
		}
		command = character + 0x39u;
		if (character >= 0xC7u)
		{
			saved_text = text;
			text = test_mode_words[command];
			test_print(colour_byte, &tiles, &text);
			text = saved_text;
			if (command == 0u)
				break;
			continue;
		}
		command += 7u;
		switch (command & 0x7Fu)
		{
		case 0:
			break;
		case 1:
			tiles = line_start + LAYER_COLUMNS;
			line_start = tiles;
			ram.test_print_down = 0u;
			continue;
		case 2:
			tiles = line_start + 2 * LAYER_COLUMNS;
			line_start = tiles;
			ram.test_print_down = 0u;
			continue;
		case 3:
			tiles = line_start;
			if (ram.test_print_down != 0u)
			{
				tiles += 3u;
				line_start = tiles;
				ram.test_print_down = 0u;
				continue;
			}
			tiles += 3 * LAYER_COLUMNS;
			line_start = tiles;
			ram.test_print_down = 0u;
			continue;
		case 4:
			tiles = line_start;
			if (ram.test_print_down != 0u)
			{
				tiles += 4u;
				line_start = tiles;
				ram.test_print_down = 0u;
				continue;
			}
			tiles += 4 * LAYER_COLUMNS;
			line_start = tiles;
			ram.test_print_down = 0u;
			continue;
		case 5:
			shown_variable = BYTE_VARIABLE(data_word(text));
			text += 2;
			test_print_hex(&tiles, shown_variable->value);
			continue;
		case 6:
			ram.test_print_down++;
			continue;
		}
		break;
	}
	*p_tiles = tiles;
	*p_text = text;
}

/* Puts a tile in its colour at the place and returns the next place. */
uint16_t test_put_tile(uint16_t tiles, uint8_t tile, uint8_t colour)
{
	put_tile_colour(tiles, colour);
	put_tile(tiles, tile);
	tiles++;
	return tiles;
}

/* Prints a byte as two hex digits at the place and moves the place on. */
void test_print_hex(uint16_t *p_tiles, uint8_t printed_byte)
{
	uint16_t high_digit_place = 0, low_digit_place = 0;

	high_digit_place = *p_tiles;
	put_tile(high_digit_place, test_mode_hex_digit_tiles[printed_byte >> 4]);
	low_digit_place = high_digit_place + 1u;
	*p_tiles = low_digit_place + 1u;
	put_tile(low_digit_place, test_mode_hex_digit_tiles[printed_byte & 0xFu]);
}

/* Queues the command that turns all sounds off. */
void test_silence(void)
{
	vector_queue_sound(SOUND_STOP);
}
