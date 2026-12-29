/**
 *    Name:        test_mode/menu.c
 *    Description: the test mode's page runner
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Runs the test mode's page with the FIRQ and the K052109's IRQ off */
void test_run_page(uint8_t scroll_fraction_left)
{
	uint16_t pages = 0;

	disable_irq();
	io_write8(tile_chip_irq_control, 0xFBu);
	pages = test_pages_ADDRESS;
	switch ((int8_t)(uint8_t)((uint32_t)ram.test_page << 1))
	{
	case 0:
		test_menu_page(scroll_fraction_left);
		break;
	case 2:
		test_rom_check_page(scroll_fraction_left);
		break;
	case 4:
		test_screen_check_page(scroll_fraction_left);
		break;
	case 6:
		test_color_check_page(scroll_fraction_left);
		break;
	case 8:
		test_io_check_page(scroll_fraction_left);
		break;
	case 10:
		test_music_page(scroll_fraction_left);
		break;
	case 12:
		test_sound_page(scroll_fraction_left);
		break;
	case 14:
		test_start_buttons_page();
		break;
	case 16:
		test_options_page(scroll_fraction_left);
		break;
	case 18:
		test_exit();
		break;
	case 20:
		test_coin_setting_page(pages);
		break;
	case 22:
	case 24:
		test_players_page();
		break;
	case 26:
		test_difficulty_page();
		break;
	case 28:
		test_attract_sound_page();
		break;
	case 30:
		test_screen_flip_page();
		break;
	case 32:
		test_sound_output_page();
		break;
	case 34:
		test_factory_setting_page(scroll_fraction_left);
		break;
	case 36:
		test_premium_start_page();
		break;
	case 38:
		test_coinage_page();
		break;
	case 40:
		test_premium_coins_page();
		break;
	case 42:
		test_premium_coinage_page();
		break;
	case 44:
		test_back_to_menu();
		break;
	}
	enable_irq();
	take_interrupts();
	io_write8(tile_chip_irq_control, 0xFFu);
}

/* The MANUAL TEST MENU page, by its step */
void test_menu_page(uint16_t scroll_fraction_left)
{
	uint32_t line_chosen = 0;
	uint16_t ignored16 = 0, page_steps = 0, setting = 0;

	page_steps = test_menu_page_steps_ADDRESS;
	switch ((uint16_t)(page_steps + (int8_t)((uint32_t)ram.test_page_step << 1)))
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
		test_rom_check_open(page_steps);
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
		test_io_check_open(page_steps, &ignored16, &line_chosen);
		return;
	case 0x617Fu:
		test_io_check_run(&ignored16, &line_chosen);
		return;
	case test_music_page_steps_ADDRESS:
		test_music_open(page_steps);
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
		test_sound_open(page_steps);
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
		test_choose_setting_open(page_steps, setting, &scroll_fraction_left, &line_chosen);
		return;
	case 0x642Du:
		setting = (uint16_t)leftover_y;
		test_choose_setting_run(setting, &scroll_fraction_left, &line_chosen);
		return;
	case test_factory_setting_page_steps_ADDRESS:
		test_factory_setting_apply(page_steps, &ignored16, &line_chosen);
		return;
	case 0x646Fu:
		test_factory_setting_wait(&ignored16, &line_chosen);
		return;
	}
}

/* Loads the test mode's palettes and prints the main menu and the start buttons' setting */
void test_menu_open(uint16_t *p_text_number, uint32_t *p_line_chosen)
{
	uint32_t line_chosen = *p_line_chosen;
	uint32_t setting_off = 0;
	uint8_t colour = 0, control = 0, menu_text_number = 0, palettes_left = 0, print_colour = 0, start_buttons = 0;
	uint16_t after_text_layer = 0, colour_place = 0, count = 0, ignored16 = 0, ignored16_2 = 0, palette_data = 0, setting = 0, start_buttons_word = 0, text = 0, tiles = 0;
	uint8_t palettes_to_go = 0;
	uint16_t palette_record = 0;

	control = ram.board_control | 1u;
	ram.board_control = control;
	io_write8(board_control_register, control);
	palettes_left = 8u;
	palette_data = test_mode_palettes_ADDRESS;
	do
	{
		palette_record = palette_data;
		palette_data = palette_record + 2u;
		colour_place = TEST_PALETTE(palette_record)->destination;
		count = 0x20u;
		while (count != 0u)
		{
			mem_write8(colour_place, mem_read8(palette_data));
			palette_data++;
			colour_place++;
			count--;
		}
		palettes_to_go = palettes_left;
		palettes_left = palettes_to_go - 1u;
	} while (palettes_to_go != 1u);
	control = ram.board_control & ~3u;
	ram.board_control = control;
	io_write8(board_control_register, control);
	test_silence();
	vector_clear_text_layer(&after_text_layer, &ignored16);
	menu_text_number = 0u;
	test_open_page(after_text_layer, menu_text_number);
	setting = 0x5A60u;
	start_buttons_word = (uint32_t)menu_text_number << 8;
	test_read_setting(&ignored16_2, &setting, &start_buttons_word, &setting_off);
	menu_text_number = (uint8_t)(start_buttons_word >> 8);
	start_buttons = (uint8_t)start_buttons_word;
	tiles = 0x255Bu;
	text = test_text_without_ADDRESS;
	if (start_buttons != 0u)
		text = test_text_with_ADDRESS;
	print_colour = 0u;
	colour = 0u;
	test_print(colour, &tiles, &text, &line_chosen);
	*p_text_number = ((uint32_t)menu_text_number << 8) | print_colour;
	*p_line_chosen = line_chosen;
}

/* Moves the cursor with the 1P joystick, and on SHOOT1 goes to the line's page or hands back its line */
void test_menu_update(uint16_t *p_menu_line, uint32_t *p_line_chosen)
{
	uint8_t menu_line = (uint8_t)*p_menu_line;
	uint32_t line_chosen = *p_line_chosen;
	uint8_t cursor = 0, joystick = 0, kept_line = 0, old_cursor = 0, page = 0, repeat_delay = 0;
	uint16_t colour = 0, cursor_place = 0, cursor_variable = 0, ignored16 = 0, last_edge_colours = 0, menu_line_kept = 0, menu_lines = 0;
	uint8_t cursor_high = 0, cursor_low = 0;
	uint16_t chosen_line = 0;
	uint8_t player_1_port = 0, up_down_bits = 0, moved_cursor = 0;
	uint16_t cursor_word = 0;

	kept_line = (uint8_t)menu_line;
	cursor_variable = ADDRESS(&ram.test_menu_cursor_variable);
	menu_lines = ADDRESS(&ram.test_menu_lines);
	player_1_port = io_read8(player_1_input_port);
	up_down_bits = player_1_port & 0xCu;
	joystick = up_down_bits;
	if (up_down_bits == 0u)
	{
		repeat_delay = 0u;
		ram.test_cursor_repeat = repeat_delay;
	}
	else if (ram.test_cursor_repeat != 0u)
		ram.test_cursor_repeat--;
	else
	{
		old_cursor = mem_read8(ram.test_menu_cursor_variable);
		moved_cursor = test_menu_cursor_steps[(joystick >> 1) >> 1] + mem_read8(ram.test_menu_cursor_variable);
		cursor = moved_cursor;
		if ((int8_t)moved_cursor < 0)
			cursor = ram.test_menu_length - 3u;
		if ((int8_t)ram.test_menu_length <= (int8_t)cursor)
			cursor = 0u;
		mem_write8(ram.test_menu_cursor_variable, cursor);
		cursor_place = mem_read16(ram.test_menu_lines + old_cursor);
		mem_write8(cursor_place, 0x10u);
		colour = 0x10u;
		test_unmark_row(cursor_place, &menu_lines, &colour);
		kept_line = (uint8_t)colour;
		repeat_delay = 7u;
		ram.test_cursor_repeat = 7u;
		ram.test_cursor_repeat = repeat_delay;
	}
	cursor_place = mem_read16(mem_read16(menu_lines) + (int8_t)mem_read8(ram.test_menu_cursor_variable));
	mem_write8(cursor_place, 0xA0u);
	colour = 0x4000u | kept_line;
	test_colour_row(&cursor_place, &menu_lines, &colour);
	kept_line = (uint8_t)colour;
	if ((ELEMENT(ram.player_controls, 2) & 0x10u) == 0u)
	{
		line_chosen = 0u;
		menu_line_kept = kept_line;
	}
	else
	{
		mem_write8(cursor_place, 0x10u);
		page = mem_read8(mem_read16(menu_lines) + (int8_t)(mem_read8(ram.test_menu_cursor_variable) + 2u));
		if (page == 0x20u)
		{
			cursor_word = (int8_t)mem_read8(ram.test_menu_cursor_variable);
			cursor_high = cursor_word >> 8;
			cursor_low = cursor_word;
			chosen_line = konami_divx((uint16_t)(((uint32_t)cursor_high << 8) | cursor_low), 3u);
			line_chosen = 1u;
			menu_line_kept = ((uint32_t)(uint8_t)~(chosen_line >> 8) << 8) | (uint8_t)chosen_line;
		}
		else
		{
			ram.test_page = page;
			ram.test_page_step = 0u;
			test_silence();
			vector_clear_layer_a();
			vector_clear_layer_b();
			vector_clear_text_layer(&ignored16, &last_edge_colours);
			kept_line = (uint8_t)last_edge_colours;
			ram.test_cursor = 0u;
			line_chosen = 0u;
			menu_line_kept = kept_line;
		}
	}
	*p_menu_line = menu_line_kept;
	*p_line_chosen = line_chosen;
}

/* Colours menu line B's row with A */
uint16_t test_mark_line(uint16_t colour_and_line)
{
	uint8_t line_offset = 0;
	uint16_t colour = 0, ignored16 = 0, row = 0;
	uint8_t saved_colour = 0;

	saved_colour = colour_and_line >> 8;
	line_offset = 3u * (colour_and_line + 1u);
	row = TEST_MENU_LINE(ram.test_menu_lines + (int8_t)line_offset)->cursor;
	colour = (uint32_t)saved_colour << 8;
	test_colour_row(&row, &ignored16, &colour);
	return row;
}

/* Clears the colour of the row at X */
void test_unmark_row(uint16_t row, uint16_t *p_menu_lines, uint16_t *p_colour)
{
	test_colour_row(&row, p_menu_lines, p_colour);
}

/* Colours the row at X with A */
void test_colour_row(uint16_t *p_row, uint16_t *p_menu_lines, uint16_t *p_colour)
{
	uint16_t row = (uint16_t)*p_row;
	uint16_t menu_lines = (uint16_t)*p_menu_lines;
	uint16_t colour = (uint16_t)*p_colour;
	uint8_t colour_byte = 0, page = 0;
	uint16_t colour_place = 0, count = 0;
	uint8_t saved_u_low = 0, saved_u_high = 0, row_low = 0, row_high = 0, saved_colour_low = 0, row_colour = 0, colour_place_low = 0, colour_place_high = 0;
	uint16_t saved_row = 0, row_colours = 0;

	saved_u_high = menu_lines >> 8;
	saved_u_low = (uint8_t)menu_lines;
	row_high = row >> 8;
	row_low = (uint8_t)row;
	saved_colour_low = (uint8_t)colour;
	row_colour = colour >> 8;
	saved_row = ((uint32_t)row_high << 8) | row_low;
	row_colours = saved_row - 0x2000u;
	colour_place_low = (row_colours & 0xC0u) + 0xFu;
	colour_place_high = row_colours >> 8;
	colour_place = ((uint32_t)colour_place_high << 8) | colour_place_low;
	page = ram.test_page;
	if (page == 0x15u)
		colour_place += 0x11u;
	colour_byte = row_colour;
	count = 0x24u;
	if ((int8_t)page >= 0x14)
		count = 0x12u;
	while (count != 0u)
	{
		mem_write8(colour_place, colour_byte);
		colour_place++;
		count--;
	}
	row = ((uint32_t)row_high << 8) | row_low;
	menu_lines = ((uint32_t)saved_u_high << 8) | saved_u_low;
	colour = ((uint32_t)row_colour << 8) | saved_colour_low;
	*p_row = row;
	*p_menu_lines = menu_lines;
	*p_colour = colour;
}

/* Writes setting Y (5A58-5A67 stand for EEPROM 68-77) and the EEPROM's sum; else the variable */
uint16_t test_write_setting(uint16_t setting, uint8_t value)
{
	uint16_t cell = 0, ignored16 = 0, ignored16_2 = 0;
	uint8_t saved_setting_low = 0, saved_setting_high = 0, eeprom_cell = 0;

	if ((int16_t)setting < 0x5A58 || setting > 0x5A67u)
	{
		mem_write8(setting, value);
		return setting;
	}
	saved_setting_high = setting >> 8;
	saved_setting_low = (uint8_t)setting;
	eeprom_cell = setting - 0x59F0u;
	cell = (value & 0xFFu) | ((uint32_t)eeprom_cell << 8);
	eeprom_write(cell);
	eeprom_write_sum(&ignored16, &ignored16_2);
	setting = ((uint32_t)saved_setting_high << 8) | saved_setting_low;
	return setting;
}

/* Reads setting Y from the EEPROM (5A58-5A67), else the variable, into B */
void test_read_setting(uint16_t *p_tiles, uint16_t *p_setting, uint16_t *p_value, uint32_t *p_setting_off)
{
	uint16_t tiles = (uint16_t)*p_tiles;
	uint16_t setting = (uint16_t)*p_setting;
	uint16_t value = (uint16_t)*p_value;
	uint32_t setting_off = *p_setting_off;
	uint8_t cell = 0, value_byte = 0, value_high = 0;
	uint16_t eeprom_word = 0;
	uint8_t saved_setting_low = 0, saved_setting_high = 0, saved_tiles_low = 0, saved_tiles_high = 0, saved_value_high = 0, eeprom_cell = 0;
	uint8_t setting_byte = 0;

	value_high = (uint8_t)(value >> 8);
	if ((int16_t)setting < 0x5A58 || setting > 0x5A67u)
	{
		setting_byte = mem_read8(setting);
		setting_off = setting_byte == 0u;
		value = ((uint32_t)value_high << 8) | setting_byte;
	}
	else
	{
		saved_setting_high = setting >> 8;
		saved_setting_low = (uint8_t)setting;
		saved_tiles_high = tiles >> 8;
		saved_tiles_low = (uint8_t)tiles;
		saved_value_high = value_high;
		eeprom_cell = setting - 0x59F0u;
		cell = eeprom_cell;
		eeprom_word = eeprom_read(cell);
		value_byte = (uint8_t)eeprom_word;
		setting_off = value_byte == 0u;
		tiles = ((uint32_t)saved_tiles_high << 8) | saved_tiles_low;
		setting = ((uint32_t)saved_setting_high << 8) | saved_setting_low;
		value = ((uint32_t)saved_value_high << 8) | value_byte;
	}
	*p_tiles = tiles;
	*p_setting = setting;
	*p_value = value;
	*p_setting_off = setting_off;
}

/* Prints test_mode_texts[A] and takes its menu: its length, cursor variable and lines */
uint32_t test_open_page(uint16_t tiles, uint8_t text_number)
{
	uint32_t line_chosen = 0;
	uint8_t colour = 0;
	uint16_t text = 0;
	uint16_t page_menu = 0, cursor_variable_place = 0, cursor_variable_address = 0;

	text = test_mode_texts[(int8_t)((uint8_t)((uint32_t)text_number << 1)) / 2];
	colour = 0u;
	test_print(colour, &tiles, &text, &line_chosen);
	page_menu = text;
	ram.test_menu_length = TEST_PAGE_MENU(page_menu)->length;
	cursor_variable_place = page_menu + 1u;
	cursor_variable_address = (((uint32_t)TEST_PAGE_MENU(cursor_variable_place)->length << 8u) | (TEST_PAGE_MENU(cursor_variable_place)->cursor_variable >> 8u));
	ram.test_menu_cursor_variable = cursor_variable_address;
	line_chosen = 0u;
	ram.test_check_cursor = 0u;
	ram.test_menu_lines = cursor_variable_place + 2u;
	ram.test_page_step++;
	return line_chosen;
}

/* The test mode's printer: letters, places, new lines, hex bytes and words, up to C0 */
void test_print(uint16_t colour, uint16_t *p_tiles, uint16_t *p_text, uint32_t *p_line_chosen)
{
	uint16_t tiles = (uint16_t)*p_tiles;
	uint16_t text = (uint16_t)*p_text;
	uint32_t line_chosen = *p_line_chosen;
	bool L_05E69F = false, L_05E6A6 = false, L_05E6AE = false, L_05E6C1 = false;
	uint8_t character = 0, colour_byte = 0, command = 0, tile = 0;
	uint8_t new_place_high = 0, new_place_low = 0, saved_word_number = 0, saved_colour = 0;
	uint16_t line_start = 0, saved_text = 0;
	uint8_t printed_character = 0, command_character = 0;
	uint16_t text_place = 0, variable_address_place = 0, place_row_offset = 0, column_place = 0, new_tiles = 0;

	for (;;)
	{
		colour_byte = (uint8_t)colour;
		line_start = tiles;
		ram.test_print_down = 0u;
		for (;;)
		{
			text_place = text;
			text = text_place + 1u;
			character = TEST_TEXT_BYTE(text_place);
			if (character < 0xC0u)
			{
				printed_character = character;
				tile = printed_character - 0x30u;
				if (printed_character < 0x30u)
					break;
				colour = ((uint32_t)tile << 8) | colour_byte;
				tiles = test_put_tile(tiles, colour);
				if (ram.test_print_down == 0u)
					continue;
				tiles += 0x3Fu;
				continue;
			}
			command_character = character;
			command = command_character + 0x39u;
			if (command_character < 0xC7u)
			{
				command += 7u;
				line_chosen = (int8_t)command < 0;
				switch ((int8_t)(uint8_t)((uint32_t)command << 1))
				{
				case 0:
					*p_tiles = tiles;
					*p_text = text;
					*p_line_chosen = line_chosen;
					return;
				case 2:
					L_05E69F = true;
					break;
				case 4:
					L_05E6A6 = true;
					break;
				case 6:
					L_05E6AE = true;
					break;
				case 8:
					L_05E6C1 = true;
					break;
				case 10:
					variable_address_place = text;
					text = variable_address_place + 2u;
					colour = ((uint32_t)mem_read8(TEST_TEXT_BYTE_16(variable_address_place)) << 8) | colour_byte;
					test_print_hex(&tiles, &colour);
					colour_byte = (uint8_t)colour;
					continue;
				case 12:
					ram.test_print_down++;
					continue;
				}
			}
			if (L_05E69F)
				break;
			if (L_05E6A6)
				break;
			if (L_05E6AE)
				break;
			if (L_05E6C1)
				break;
			saved_text = text;
			saved_word_number = command;
			saved_colour = colour_byte;
			text = test_mode_words[(int8_t)((uint8_t)((uint32_t)command << 1)) / 2];
			colour = colour_byte;
			test_print(colour, &tiles, &text, &line_chosen);
			colour_byte = saved_colour;
			text = saved_text;
			if (saved_word_number == 0u)
			{
				*p_tiles = tiles;
				*p_text = text;
				*p_line_chosen = line_chosen;
				return;
			}
		}
		if (L_05E69F || L_05E6A6 || L_05E6AE || !L_05E6C1)
		{
			if (L_05E69F || L_05E6A6 || !L_05E6AE)
			{
				if (L_05E69F || !L_05E6A6)
				{
					if (!L_05E69F)
					{
						place_row_offset = (uint32_t)(uint8_t)(tile + 0x30u) << 6;
						column_place = text;
						text = column_place + 1u;
						new_tiles = (((uint32_t)(place_row_offset >> 8) << 8) | (uint8_t)(place_row_offset + TEST_TEXT_BYTE(column_place))) + 0x208Cu;
						new_place_high = new_tiles >> 8;
						new_place_low = new_tiles;
						tiles = ((uint32_t)new_place_high << 8) | new_place_low;
						continue;
					}
					L_05E69F = false;
					tiles = line_start + 0x40u;
					continue;
				}
				L_05E6A6 = false;
				tiles = line_start + 0x80u;
				continue;
			}
			L_05E6AE = false;
			tiles = line_start;
			if (ram.test_print_down != 0u)
			{
				tiles += 3u;
				continue;
			}
			tiles += 0xC0u;
			continue;
		}
		L_05E6C1 = false;
		tiles = line_start;
		if (ram.test_print_down != 0u)
		{
			tiles += 4u;
			continue;
		}
		tiles += 0x100u;
	}
}

/* Puts tile A with colour B at X and steps X */
uint16_t test_put_tile(uint16_t tiles, uint16_t tile_and_colour)
{
	uint16_t tile_place = 0;

	io_write8(tiles - 0x2000u, (uint8_t)tile_and_colour);
	tile_place = tiles;
	tiles = tile_place + 1u;
	io_write8(tile_place, tile_and_colour >> 8);
	return tiles;
}

/* Unused: prints a word as four hex digits. */
void unused_test_print_hex_word(uint16_t tiles, uint16_t printed_word)
{
	uint16_t value = 0;
	uint8_t word_low_byte = 0, word_high_byte = 0;

	word_high_byte = printed_word >> 8;
	word_low_byte = (uint8_t)printed_word;
	value = (uint32_t)word_high_byte << 8;
	test_print_hex(&tiles, &value);
	value = (uint32_t)word_low_byte << 8;
	test_print_hex(&tiles, &value);
}

/* Prints A as two hex digits at X */
void test_print_hex(uint16_t *p_tiles, uint16_t *p_value)
{
	uint16_t value = (uint16_t)*p_value;
	uint8_t printed_byte = 0;
	uint8_t saved_colour = 0, kept_printed_byte = 0;
	uint16_t high_digit_place = 0, low_digit_place = 0;

	printed_byte = (uint8_t)(value >> 8);
	saved_colour = (uint8_t)value;
	kept_printed_byte = printed_byte;
	high_digit_place = *p_tiles;
	mem_write8(high_digit_place, test_mode_hex_digit_tiles[(((printed_byte >> 1) >> 1) >> 1) >> 1]);
	low_digit_place = high_digit_place + 1u;
	*p_tiles = low_digit_place + 1u;
	mem_write8(low_digit_place, test_mode_hex_digit_tiles[kept_printed_byte & 0xFu]);
	value = ((uint32_t)kept_printed_byte << 8) | saved_colour;
	*p_value = value;
}

/* Queues sound command 0000 (all sounds off) */
uint16_t test_silence(void)
{
	uint16_t command = 0;

	command = 0u;
	vector_queue_sound(command);
	return command;
}
