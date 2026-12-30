/**
 *    Name:        test_mode/checks.c
 *    Description: ROM, screen, colour and I/O checks
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* The 1 ROM CHECK page, by its step */
void test_rom_check_page(uint16_t scroll_fraction_left)
{
	uint32_t line_chosen = 0;
	uint16_t ignored16 = 0, setting = 0;

	switch ((uint16_t)(test_rom_check_page_steps_ADDRESS + (int8_t)(ram.test_page_step << 1)))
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
		test_rom_check_open(test_rom_check_page_steps_ADDRESS);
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
		test_io_check_open(test_rom_check_page_steps_ADDRESS, &ignored16, &line_chosen);
		return;
	case 0x617Fu:
		test_io_check_run(&ignored16, &line_chosen);
		return;
	case test_music_page_steps_ADDRESS:
		test_music_open(test_rom_check_page_steps_ADDRESS);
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
		test_sound_open(test_rom_check_page_steps_ADDRESS);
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
		test_choose_setting_open(test_rom_check_page_steps_ADDRESS, setting, &scroll_fraction_left, &line_chosen);
		return;
	case 0x642Du:
		setting = (uint16_t)leftover_y;
		test_choose_setting_run(setting, &scroll_fraction_left, &line_chosen);
		return;
	case test_factory_setting_page_steps_ADDRESS:
		test_factory_setting_apply(test_rom_check_page_steps_ADDRESS, &ignored16, &line_chosen);
		return;
	case 0x646Fu:
		test_factory_setting_wait(&ignored16, &line_chosen);
		return;
	}
}

/* Starts the ROM check and prints its page */
uint32_t test_rom_check_open(uint16_t tiles)
{
	ram.rom_check_step = 0u;
	return test_open_page(tiles, 1u);
}

/* Unused: the ROM check page's next step. */
void unused_test_rom_check_next_step(void)
{
	ram.test_page_step++;
}

/* Runs the ROM check's next step and the page's menu */
void test_rom_check_run(uint16_t *p_menu_line, uint32_t *p_line_chosen)
{
	uint32_t line_chosen = *p_line_chosen;
	struct word_variable *ignored16 = WORD_VARIABLE(0u);

	put_tile(0x26DDu, 0x10u);
	test_unmark_row(0x26DDu, &ignored16, p_menu_line);
	*p_menu_line = test_rom_check_step(*p_menu_line);
	test_menu_update(p_menu_line, &line_chosen);
	*p_line_chosen = line_chosen;
}

/* The 2 SCREEN CHECK page, by its step */
void test_screen_check_page(uint16_t scroll_fraction_left)
{
	uint32_t line_chosen = 0;
	uint16_t ignored16 = 0, setting = 0;

	switch ((uint16_t)(test_screen_check_page_steps_ADDRESS + (int8_t)(ram.test_page_step << 1)))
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
		test_rom_check_open(test_screen_check_page_steps_ADDRESS);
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
		test_io_check_open(test_screen_check_page_steps_ADDRESS, &ignored16, &line_chosen);
		return;
	case 0x617Fu:
		test_io_check_run(&ignored16, &line_chosen);
		return;
	case test_music_page_steps_ADDRESS:
		test_music_open(test_screen_check_page_steps_ADDRESS);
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
		test_sound_open(test_screen_check_page_steps_ADDRESS);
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
		test_choose_setting_open(test_screen_check_page_steps_ADDRESS, setting, &scroll_fraction_left, &line_chosen);
		return;
	case 0x642Du:
		setting = (uint16_t)leftover_y;
		test_choose_setting_run(setting, &scroll_fraction_left, &line_chosen);
		return;
	case test_factory_setting_page_steps_ADDRESS:
		test_factory_setting_apply(test_screen_check_page_steps_ADDRESS, &ignored16, &line_chosen);
		return;
	case 0x646Fu:
		test_factory_setting_wait(&ignored16, &line_chosen);
		return;
	}
}

/* Fills the screen with the crosshatch tiles and prints the page */
void test_screen_check_draw(uint16_t *p_text_number, uint32_t *p_line_chosen)
{
	uint32_t line_chosen = *p_line_chosen;
	uint8_t pairs_left = 0, rows_left = 0;
	uint16_t tiles = 0;

	tiles = 0x2800u;
	rows_left = 0xEu;
	do
	{
		pairs_left = 0x14u;
		do
		{
			put_two_tiles(tiles + 0x40u, 0x2D2Cu);
			put_two_tiles(tiles, 0x2F2Eu);
			tiles += 2u;
			pairs_left--;
		} while (pairs_left != 0u);
		tiles += 0x58u;
		rows_left--;
	} while (rows_left != 0u);
	*p_text_number = 0x200u | pairs_left;
	line_chosen = test_open_page(tiles, 2u);
	*p_line_chosen = line_chosen;
}

/* The 3 COLOR CHECK page, by its step */
void test_color_check_page(uint16_t scroll_fraction_left)
{
	uint32_t line_chosen = 0;
	uint16_t ignored16 = 0, setting = 0;

	switch ((uint16_t)(test_color_check_page_steps_ADDRESS + (int8_t)(ram.test_page_step << 1)))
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
		test_rom_check_open(test_color_check_page_steps_ADDRESS);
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
		test_io_check_open(test_color_check_page_steps_ADDRESS, &ignored16, &line_chosen);
		return;
	case 0x617Fu:
		test_io_check_run(&ignored16, &line_chosen);
		return;
	case test_music_page_steps_ADDRESS:
		test_music_open(test_color_check_page_steps_ADDRESS);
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
		test_sound_open(test_color_check_page_steps_ADDRESS);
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
		test_choose_setting_open(test_color_check_page_steps_ADDRESS, setting, &scroll_fraction_left, &line_chosen);
		return;
	case 0x642Du:
		setting = (uint16_t)leftover_y;
		test_choose_setting_run(setting, &scroll_fraction_left, &line_chosen);
		return;
	case test_factory_setting_page_steps_ADDRESS:
		test_factory_setting_apply(test_color_check_page_steps_ADDRESS, &ignored16, &line_chosen);
		return;
	case 0x646Fu:
		test_factory_setting_wait(&ignored16, &line_chosen);
		return;
	}
}

/* Draws the colour blocks and the four colour ramps and prints the page */
void test_color_check_draw(uint16_t *p_text_number, uint32_t *p_line_chosen)
{
	uint32_t line_chosen = *p_line_chosen;
	uint8_t ramp_colour = 0, tile = 0;
	uint16_t ramp_tile_and_colour = 0, tile_and_colour = 0, tiles = 0;
	uint8_t block_tiles_to_go = 0, block_rows_to_go = 0, blocks_to_go = 0;

	tile = 0x31u;
	tiles = 0x2190u;
	ram.colour_blocks_left = 8u;
	do
	{
		ram.colour_block_rows_left = 6u;
		do
		{
			ram.colour_block_tiles_left = 4u;
			do
			{
				tile_and_colour = (tile << 8) | 0x80u;
				tiles = test_put_tile(tiles, tile_and_colour);
				block_tiles_to_go = ram.colour_block_tiles_left;
				ram.colour_block_tiles_left = block_tiles_to_go - 1u;
			} while (block_tiles_to_go != 1u);
			tiles += 0x3Cu;
			block_rows_to_go = ram.colour_block_rows_left;
			ram.colour_block_rows_left = block_rows_to_go - 1u;
		} while (block_rows_to_go != 1u);
		tile++;
		tiles -= 0x17Cu;
		blocks_to_go = ram.colour_blocks_left;
		ram.colour_blocks_left = blocks_to_go - 1u;
	} while (blocks_to_go != 1u);
	tiles = 0x3344u;
	tile_and_colour = 0x3000u;
	test_color_check_draw_ramp(&tiles, &tile_and_colour);
	tiles = 0x3404u;
	tile_and_colour = 0x3040u;
	test_color_check_draw_ramp(&tiles, &tile_and_colour);
	tiles = 0x34C4u;
	tile_and_colour = 0x3080u;
	test_color_check_draw_ramp(&tiles, &tile_and_colour);
	tiles = 0x3584u;
	ramp_tile_and_colour = 0x30C0u;
	test_color_check_draw_ramp(&tiles, &ramp_tile_and_colour);
	ramp_colour = (uint8_t)ramp_tile_and_colour;
	*p_text_number = 0x300u | ramp_colour;
	line_chosen = test_open_page(tiles, 3u);
	*p_line_chosen = line_chosen;
}

/* Draws one ramp of 16 colours, two tiles by two each */
void test_color_check_draw_ramp(uint16_t *p_tiles, uint16_t *p_tile_and_colour)
{
	uint16_t tiles = (uint16_t)*p_tiles;
	uint16_t tile_and_colour = (uint16_t)*p_tile_and_colour;
	uint8_t kept_colour = 0, step_tile = 0;
	uint8_t rows_to_go = 0, colours_to_go = 0;

	kept_colour = (uint8_t)tile_and_colour;
	step_tile = tile_and_colour >> 8;
	ram.ramp_colours_left = 0x10u;
	do
	{
		ram.ramp_rows_left = 2u;
		do
		{
			tile_and_colour = (step_tile << 8) | kept_colour;
			tiles = test_put_tile(tiles, tile_and_colour);
			tiles = test_put_tile(tiles, tile_and_colour);
			tiles += 0x3Eu;
			rows_to_go = ram.ramp_rows_left;
			ram.ramp_rows_left = rows_to_go - 1u;
		} while (rows_to_go != 1u);
		tiles -= 0x7Eu;
		step_tile = step_tile + 1u;
		colours_to_go = ram.ramp_colours_left;
		ram.ramp_colours_left = colours_to_go - 1u;
	} while (colours_to_go != 1u);
	tile_and_colour = (step_tile << 8) | kept_colour;
	*p_tiles = tiles;
	*p_tile_and_colour = tile_and_colour;
}

/* The 4 IO CHECK page, by its step */
void test_io_check_page(uint16_t scroll_fraction_left)
{
	uint32_t line_chosen = 0;
	uint16_t ignored16 = 0, setting = 0;

	switch ((uint16_t)(test_io_check_page_steps_ADDRESS + (int8_t)(ram.test_page_step << 1)))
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
		test_rom_check_open(test_io_check_page_steps_ADDRESS);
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
		test_io_check_open(test_io_check_page_steps_ADDRESS, &ignored16, &line_chosen);
		return;
	case 0x617Fu:
		test_io_check_run(&ignored16, &line_chosen);
		return;
	case test_music_page_steps_ADDRESS:
		test_music_open(test_io_check_page_steps_ADDRESS);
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
		test_sound_open(test_io_check_page_steps_ADDRESS);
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
		test_choose_setting_open(test_io_check_page_steps_ADDRESS, setting, &scroll_fraction_left, &line_chosen);
		return;
	case 0x642Du:
		setting = (uint16_t)leftover_y;
		test_choose_setting_run(setting, &scroll_fraction_left, &line_chosen);
		return;
	case test_factory_setting_page_steps_ADDRESS:
		test_factory_setting_apply(test_io_check_page_steps_ADDRESS, &ignored16, &line_chosen);
		return;
	case 0x646Fu:
		test_factory_setting_wait(&ignored16, &line_chosen);
		return;
	}
}

/* Prints the I/O page, with the start buttons' row when the game has them */
void test_io_check_open(uint16_t tiles, uint16_t *p_text_number, uint32_t *p_line_chosen)
{
	uint32_t line_chosen = *p_line_chosen;
	uint32_t setting_off = 0;
	uint16_t setting = 0, value = 0;
	uint16_t third_pair_place = 0;

	setting = 0x5A60u;
	test_read_setting(&tiles, &setting, &value, &setting_off);
	if (setting_off == 0u)
	{
		line_chosen = test_open_page(tiles, 0x17u);
		*p_text_number = 0x1010u;
		put_two_tiles(0x24E2u, 0x1010u);
		put_two_tiles(0x24E4u, 0x1010u);
		third_pair_place = 0x24E4u + 7u;
		put_two_tiles(third_pair_place, 0x1010u);
		put_two_tiles(third_pair_place + 2u, 0x1010u);
	}
	else
	{
		*p_text_number = (value & 0xFFu) | 0x400u;
		line_chosen = test_open_page(tiles, 4u);
	}
	*p_line_chosen = line_chosen;
}

/* Shows each input bit as 0 or 1 and runs the page's menu */
void test_io_check_run(uint16_t *p_menu_line, uint32_t *p_line_chosen)
{
	uint32_t line_chosen = *p_line_chosen;
	uint32_t setting_off = 0;
	uint8_t bit = 0, bits_left = 0, players_left = 0, start_buttons_setting = 0, switches = 0, switches_left = 0;
	uint16_t player = 0, setting = 0, tiles = 0, value = 0;
	uint8_t players_remaining = 0, kept_byte = 0;
	uint16_t row_place = 0;
	uint8_t bits_before_shift = 0, coin_bits_before_shift = 0;

	player = 0u;
	tiles = 0x22CCu;
	players_left = 4u;
	ram.test_coin_bits = ram.coin_inputs;
	do
	{
		switches = player_switches(player);
		player++;
		tiles += 9u;
		row_place = tiles;
		players_remaining = players_left;
		bits_left = 6u;
		do
		{
			kept_byte = bits_left;
			bit = 0u;
			bits_before_shift = switches;
			switches = bits_before_shift >> 1;
			if ((bits_before_shift & 1u) == 0u)
				bit++;
			tiles = test_io_check_draw_bit(tiles, bit);
			bits_left = kept_byte - 1u;
		} while (kept_byte != 1u);
		tiles += 0x40u;
		setting = 0x5A60u;
		value = switches << 8;
		test_read_setting(&tiles, &setting, &value, &setting_off);
		switches_left = (uint8_t)(value >> 8);
		start_buttons_setting = (uint8_t)value;
		if (setting_off || (int8_t)players_remaining > 2)
		{
			bit = 0u;
			coin_bits_before_shift = ram.test_coin_bits;
			ram.test_coin_bits = coin_bits_before_shift >> 1;
			if (coin_bits_before_shift & 1u)
				bit++;
			tiles = test_io_check_draw_bit(tiles, bit);
		}
		else
			tiles += 0x40u;
		if (start_buttons_setting != 0u)
		{
			bit = 0u;
			if (((switches_left >> 1) & 1u) == 0u)
				bit++;
			test_io_check_draw_bit(tiles, bit);
		}
		tiles = row_place;
		players_left = players_remaining - 1u;
	} while (players_remaining != 1u);
	*p_menu_line = players_left;
	test_menu_update(p_menu_line, &line_chosen);
	*p_line_chosen = line_chosen;
}

/* Prints one input's 0 or 1 with its colour, a row down */
uint16_t test_io_check_draw_bit(uint16_t tiles, uint8_t bit)
{
	put_tile(tiles + 0x40u, bit);
	ram.test_io_unread_byte = 0u;
	put_tile_colour(tiles + 0x40u, (bit >> 3) | (bit << 6));
	tiles += 0x40u;
	return tiles;
}
