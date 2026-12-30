/**
 *    Name:        players/gauges.c
 *    Description: the top line: scores, lives, health gauges, credits, CONTINUE?, GAME OVER
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Draws the top line while it is on: each player's score and quarter, and the credits unless free play */
void gauges_draw(void)
{
	uint32_t past_99 = 0;
	uint8_t credits_bcd = 0, credits_shown = 0, player_index = 0;
	uint16_t bcd_value = 0, gauge_player = 0, ignored16 = 0, value = 0;
	uint16_t credits_count = 0;

	if (ram.gauges_shown == 0u)
		return;
	player_index = 0u;
	do
	{
		gauge_player = gauge_player_records[(int8_t)(player_index << 1) / 2];
		gauge_print_score(gauge_player);
		gauge_draw_player(player_index);
		player_index++;
	} while (player_index != 4u);
	if (ram.separate_coin_slots != 0u)
		return;
	gauges_put_picture(0x2766u, credit_picture_ADDRESS, 0u);
	credits_count = ram.credits;
	credits_shown = (uint8_t)credits_count;
	if (((credits_count & ~0xFFu) | credits_shown) > 0xFFu)
		credits_shown = 0xFFu;
	bcd_value = credits_shown;
	gauges_byte_to_bcd(&ignored16, &bcd_value, &past_99);
	credits_bcd = (uint8_t)(bcd_value >> 8);
	if (past_99)
		credits_bcd = 0x99u;
	value = credits_bcd << 8;
	print_bcd_byte(0x276Du, value);
}

/* Draws CONTINUE? and the continue's countdown */
void continue_draw(void)
{
	gauges_put_picture(0x2213u, continue_picture_ADDRESS, 0u);
	continue_draw_count();
}

/* Erases CONTINUE? and its countdown, then draws GAME OVER */
void continue_end(void)
{
	gauges_put_picture(0x2213u, continue_picture_ADDRESS, 0x80u);
	continue_erase_count();
	gauges_put_picture(0x2394u, game_over_picture_ADDRESS, 0u);
}

/* Draws GAME OVER */
void game_over_draw(void)
{
	gauges_put_picture(0x2394u, game_over_picture_ADDRESS, 0u);
}

/* Counts down each player's health gauge's step delay */
void gauges_count_delays(void)
{
	uint8_t delay = 0, player_index = 0;
	struct player_counters *gauge_counters = NULL;
	uint8_t player_counter = 0;

	player_index = 0u;
	player_counter = 0u;
	do
	{
		gauge_counters = PLAYER_COUNTERS(GAUGE_PLAYER(gauge_player_records[(int8_t)(player_index << 1) / 2])->counters);
		delay = gauge_counters->gauge_delay;
		if (delay != 0u)
			delay--;
		gauge_counters->gauge_delay = delay;
		player_counter++;
		player_index = player_counter;
	} while (player_index != 4u);
	leftover_y = ADDRESS(gauge_counters);
}

/* Prints a player's score in its quarter */
void gauge_print_score(uint16_t gauge_player)
{
	uint16_t score_tiles = 0, value = 0;

	value = WORD_VARIABLE(GAUGE_PLAYER(gauge_player)->score)->value;
	score_tiles = GAUGE_PLAYER(gauge_player)->score_tiles;
	print_bcd_word(score_tiles, value);
}

/* Draws a player's quarter by its status: playing, continue count, game over or waiting */
void gauge_draw_player(uint8_t player_number)
{
	uint32_t past_99 = 0;
	uint8_t lives_bcd = 0, lives_shown = 0, player_status = 0, seconds = 0;
	uint16_t bcd_value = 0, gauge_player = 0, quarter_and_picture = 0, tiles = 0;
	uint16_t lives_count = 0;

	gauge_player = gauge_player_records[(int8_t)(player_number << 1) / 2];
	if (BYTE_VARIABLE(GAUGE_PLAYER(gauge_player)->status)->value == 2u)
	{
		tiles = GAUGE_PLAYER(gauge_player)->lives_tiles;
		lives_count = PLAYER_VALUES(GAUGE_PLAYER(gauge_player)->lives)->lives;
		lives_shown = (uint8_t)lives_count;
		if (((lives_count & ~0xFFu) | lives_shown) > 0xFFu)
			lives_shown = 0xFFu;
		bcd_value = (uint8_t)(lives_shown - 1u);
		gauges_byte_to_bcd(&tiles, &bcd_value, &past_99);
		lives_bcd = (uint8_t)(bcd_value >> 8);
		if (past_99)
			lives_bcd = 0x99u;
		gauge_print_count(gauge_player, tiles, lives_bcd);
		gauge_draw_player_picture(gauge_player);
		gauge_player = gauge_draw_health(gauge_player);
		quarter_and_picture = GAUGE_PLAYER(gauge_player)->number << 8;
		gauge_draw_picture(quarter_and_picture);
		return;
	}
	quarter_and_picture = (GAUGE_PLAYER(gauge_player)->number << 8) | 0xAu;
	gauge_draw_picture(quarter_and_picture);
	quarter_and_picture = (GAUGE_PLAYER(gauge_player)->number << 8) | 1u;
	gauge_draw_picture(quarter_and_picture);
	player_status = BYTE_VARIABLE(GAUGE_PLAYER(gauge_player)->status)->value;
	if (player_status == 3u)
	{
		tiles = GAUGE_PLAYER(gauge_player)->continue_tiles;
		seconds = PLAYER_COUNTERS(GAUGE_PLAYER(gauge_player)->counters)->seconds;
		gauge_print_count(gauge_player, tiles, seconds);
		quarter_and_picture = (GAUGE_PLAYER(gauge_player)->number << 8) | 2u;
		gauge_draw_picture(quarter_and_picture);
		return;
	}
	if (player_status == 4u)
	{
		quarter_and_picture = (GAUGE_PLAYER(gauge_player)->number << 8) | 4u;
		gauge_draw_picture(quarter_and_picture);
		return;
	}
	if (player_status == 1u || player_status == 5u)
	{
		quarter_and_picture = (GAUGE_PLAYER(gauge_player)->number << 8) | 5u;
		gauge_draw_picture(quarter_and_picture);
		return;
	}
	quarter_and_picture = (GAUGE_PLAYER(gauge_player)->number << 8) | 3u;
	gauge_draw_picture(quarter_and_picture);
}

/* B in BCD in A (carry set past 99) */
void gauges_byte_to_bcd(uint16_t *p_bcd_powers, uint16_t *p_value, uint32_t *p_past_99)
{
	uint16_t bcd_powers = (uint16_t)*p_bcd_powers;
	uint8_t value = (uint8_t)*p_value;
	uint32_t past_99 = *p_past_99;
	uint8_t bcd = 0, bits = 0;
	uint16_t bcd_word = 0;
	uint8_t bit_count = 0;
	uint16_t saved_tiles = 0;
	uint8_t bit_value = 0;

	bits = (uint8_t)value;
	saved_tiles = bcd_powers;
	bcd_powers = bcd_bit_values_ADDRESS;
	bit_count = 8u;
	past_99 = 0u;
	bcd = 0u;
	do
	{
		if ((bits & 1u) != 0u)
		{
			bit_value = BCD_BIT_VALUE(bcd_powers);
			past_99 = bcd_add8_carry(bcd, bit_value);
			bcd = bcd_add8(bcd, bit_value);
		}
		if (past_99)
			break;
		bcd_powers++;
		bits >>= 1;
		bit_count--;
	} while (bit_count != 0u);
	bcd_word = (bcd << 8) | bits;
	*p_bcd_powers = saved_tiles;
	*p_value = bcd_word;
	*p_past_99 = past_99;
}

/* Moves the health gauge one step toward the player's health and draws its four tiles */
uint16_t gauge_draw_health(uint16_t gauge_player)
{
	uint8_t gauge_steps = 0, step_change = 0, target_step = 0;
	uint16_t gauge_tile = 0;
	struct player_counters *gauge_counters = NULL;
	uint8_t tiles_to_draw = 0, division_low = 0;
	uint16_t division = 0;
	uint8_t steps_before = 0;
	uint16_t step_record = 0;

	gauge_counters = PLAYER_COUNTERS(GAUGE_PLAYER(gauge_player)->counters);
	target_step = BYTE_VARIABLE(GAUGE_PLAYER(gauge_player)->health)->value;
	if (target_step != 0u)
	{
		division = (uint32_t)0x1Fu * target_step;
		division_low = konami_divx(division, 0x28u);
		target_step = division_low + 1u;
	}
	if (target_step == gauge_counters->gauge_step)
		step_change = 2u;
	else if (target_step <= gauge_counters->gauge_step)
		step_change = 1u;
	else
		step_change = 0u;
	gauge_steps = gauge_counters->gauge_step;
	if (gauge_counters->gauge_delay != 0u)
		return gauge_player;
	if (step_change != 2u)
	{
		if (step_change == 1u)
			gauge_steps--;
		else
			gauge_steps++;
		gauge_counters->gauge_step = gauge_steps;
		gauge_counters->gauge_delay = 2u;
	}
	gauge_tile = GAUGE_PLAYER(gauge_player)->gauge_tiles;
	tiles_to_draw = 4u;
	do
	{
		if (gauge_steps == 0u)
		{
			put_tile(gauge_tile, 0x8Du);
			put_tile_colour(gauge_tile, 0xC0u);
			put_tile(gauge_tile + 0x40u, 0x9Du);
			put_tile_colour(gauge_tile + 0x40u, 0xC0u);
		}
		else
		{
			if (gauge_steps > 8u)
			{
				put_tile(gauge_tile, 0x85u);
				put_tile_colour(gauge_tile, 0xC0u);
				put_tile(gauge_tile + 0x40u, 0x95u);
				put_tile_colour(gauge_tile + 0x40u, 0xC0u);
			}
			else
			{
				step_record = gauge_step_tiles_ADDRESS + (int8_t)(gauge_steps << 1);
				put_tile(gauge_tile, GAUGE_STEP(step_record)->top);
				put_tile_colour(gauge_tile, 0xC0u);
				put_tile(gauge_tile + 0x40u, GAUGE_STEP(step_record)->bottom);
				put_tile_colour(gauge_tile + 0x40u, 0xC0u);
			}
			steps_before = gauge_steps;
			gauge_steps = steps_before - 8u;
			if (steps_before < 8u)
				gauge_steps = 0u;
		}
		gauge_tile++;
		tiles_to_draw--;
	} while (tiles_to_draw != 0u);
	return gauge_player;
}

/* Prints a BCD count in two big two-row digits in the player's colour (a 0 first is blank) */
void gauge_print_count(uint16_t gauge_player, uint16_t tiles, uint8_t count)
{
	uint8_t digit_attribute = 0, tens_index = 0;
	uint8_t player_colour = 0;
	uint16_t tens_record = 0, tens_cursor = 0, units_record = 0, units_cursor = 0;

	player_colour = gauge_player_columns[(int8_t)(GAUGE_PLAYER(gauge_player)->number << 1) / 2].colour;
	tens_index = count & ~0xFu;
	if (tens_index == 0u)
		tens_index = 0xA0u;
	tens_record = big_digits_ADDRESS + (tens_index >> 2);
	digit_attribute = BIG_DIGIT(tens_record)->attribute | player_colour;
	put_tile_colour(tiles, digit_attribute);
	put_tile_colour(tiles + 0x40u, digit_attribute);
	tens_cursor = tens_record + 1u;
	put_tile(tiles, BIG_DIGIT(tens_cursor - 0x1u)->top);
	put_tile(tiles + 0x40u, BIG_DIGIT(tens_cursor - 0x1u)->bottom);
	tiles++;
	units_record = big_digits_ADDRESS + (uint8_t)((count & 0xFu) << 2);
	digit_attribute = BIG_DIGIT(units_record)->attribute | player_colour;
	put_tile_colour(tiles, digit_attribute);
	put_tile_colour(tiles + 0x40u, digit_attribute);
	units_cursor = units_record + 1u;
	put_tile(tiles, BIG_DIGIT(units_cursor - 0x1u)->top);
	put_tile(tiles + 0x40u, BIG_DIGIT(units_cursor - 0x1u)->bottom);
}

/* Draws the player's own picture (6 on) in its quarter */
void gauge_draw_player_picture(uint16_t gauge_player)
{
	uint8_t number = 0;
	uint16_t quarter_and_picture = 0;

	number = GAUGE_PLAYER(gauge_player)->number;
	quarter_and_picture = (number << 8) | (uint8_t)(number + 6u);
	gauge_draw_picture(quarter_and_picture);
}

/* Draws the continue's countdown in big digits (a 0 first is blank) */
void continue_draw_count(void)
{
	uint8_t seconds = 0, tens_or_blank = 0;
	uint16_t picture = 0;
	uint8_t seconds_bcd = 0;

	seconds = ram.continue_seconds;
	seconds_bcd = seconds;
	seconds >>= 4;
	picture = continue_digit_pictures[seconds & 0x7Fu];
	tens_or_blank = seconds;
	if (tens_or_blank == 0u)
		tens_or_blank = 0x80u;
	gauges_put_picture(0x2418u, picture, tens_or_blank);
	picture = continue_digit_pictures[seconds_bcd & 0xFu];
	gauges_put_picture(0x2420u, picture, 0u);
}

/* Blanks the continue's countdown */
void continue_erase_count(void)
{
	gauges_put_picture(0x2418u, continue_count_blank_picture_ADDRESS, 0x80u);
	gauges_put_picture(0x2420u, continue_count_blank_picture_ADDRESS, 0x80u);
}

/* Draws a picture of tiles at X (blank with A bit 7 set) */
void gauges_put_picture(uint16_t tiles, uint16_t picture, uint8_t blank)
{
	uint16_t cursor = 0;
	uint8_t rows_left = 0, columns_wide = 0, columns_left = 0, tile_colour = 0;
	uint16_t picture_size = 0, colour_address = 0;

	picture_size = TILE_BLOCK_PICTURE(picture)->size;
	rows_left = picture_size;
	columns_wide = picture_size >> 8;
	colour_address = picture + 2u;
	cursor = colour_address + 1u;
	tile_colour = TILE_BLOCK_PICTURE(colour_address - 0x2u)->colour;
	do
	{
		columns_left = columns_wide;
		if ((int8_t)blank < 0)
		{
			do
			{
				put_tile_colour(tiles, 0u);
				put_tile(tiles, 0x10u);
				tiles++;
				columns_left--;
			} while (columns_left != 0u);
		}
		else
		{
			do
			{
				put_tile_colour(tiles, tile_colour);
				put_tile(tiles, PICTURE_TILE(cursor));
				tiles++;
				cursor++;
				columns_left--;
			} while (columns_left != 0u);
		}
		tiles += (int8_t)(0x40u - columns_wide);
		rows_left--;
	} while (rows_left != 0u);
}

/* Draws picture B in player A's quarter, in its colour (blank with A bit 7 set) */
void gauge_draw_picture(uint16_t quarter_and_picture)
{
	uint8_t part_colour = 0, quarter_byte = 0;
	uint16_t part_cursor = 0, tile = 0, tile_cursor = 0;
	uint8_t picture_number = 0, quarter_number = 0, quarter_column = 0, columns_left = 0, quarter_colour = 0, rows_left = 0, part_width = 0;
	uint16_t column = 0, columns_address = 0, rows_address = 0, colour_address = 0;

	quarter_byte = (uint8_t)(quarter_and_picture >> 8);
	quarter_number = quarter_byte & 0x7Fu;
	picture_number = (uint8_t)quarter_and_picture;
	column = ((gauge_player_columns[(int8_t)(quarter_number << 1) / 2].column << 8) | gauge_player_columns[(int8_t)(quarter_number << 1) / 2].colour);
	quarter_column = column >> 8;
	quarter_colour = column;
	part_cursor = gauge_pictures[(int8_t)(picture_number << 1) / 2];
	do
	{
		tile = NAME_ENTRY_BLOCK(part_cursor)->tiles + (int8_t)quarter_column;
		columns_address = part_cursor + 2u;
		part_width = NAME_ENTRY_BLOCK(columns_address - 0x2u)->width;
		rows_address = columns_address + 1u;
		rows_left = NAME_ENTRY_BLOCK(rows_address - 0x3u)->height;
		colour_address = rows_address + 1u;
		tile_cursor = colour_address + 1u;
		part_colour = NAME_ENTRY_BLOCK(colour_address - 0x4u)->colour | quarter_colour;
		if ((int8_t)quarter_byte < 0)
			part_colour = 0u;
		do
		{
			columns_left = part_width;
			do
			{
				put_tile_colour(tile, part_colour);
				put_tile(tile, PICTURE_TILE(tile_cursor));
				tile++;
				tile_cursor++;
				columns_left--;
			} while (columns_left != 0u);
			tile += (int8_t)(0x40u - part_width);
			rows_left--;
		} while (rows_left != 0u);
		part_cursor = tile_cursor + 1u;
	} while (PICTURE_TILE(tile_cursor) == 0u);
}
