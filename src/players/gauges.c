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
	uint8_t credits_bcd = 0, credits_shown = 0, player_index = 0, credits_bcd_2 = 0;
	const struct gauge_player *gauge_player = NULL;
	uint16_t credits_count = 0;

	if (ram.gauges_shown == 0u)
		return;
	for (player_index = 0u; player_index < 4u; player_index++)
	{
		gauge_player = gauge_player_records[player_index];
		gauge_print_score(gauge_player);
		gauge_draw_player(player_index);
	}
	if (ram.separate_coin_slots != 0u)
		return;
	gauges_put_picture(TEXT_AT(38, 29), credit_picture, 0u);
	credits_count = ram.credits;
	credits_shown = credits_count;
	if (credits_count > 0xFFu)
		credits_shown = 0xFFu;
	gauges_byte_to_bcd(credits_shown, &credits_bcd_2, &past_99);
	credits_bcd = credits_bcd_2;
	if (past_99)
		credits_bcd = 0x99u;
	print_bcd_byte(TEXT_AT(45, 29), credits_bcd);
}

/* Draws CONTINUE? and the continue's countdown */
void continue_draw(void)
{
	gauges_put_picture(TEXT_AT(19, 8), continue_picture, 0u);
	continue_draw_count();
}

/* Erases CONTINUE? and its countdown, then draws GAME OVER */
void continue_end(void)
{
	gauges_put_picture(TEXT_AT(19, 8), continue_picture, 0x80u);
	continue_erase_count();
	gauges_put_picture(TEXT_AT(20, 14), game_over_picture, 0u);
}

/* Draws GAME OVER */
void game_over_draw(void)
{
	gauges_put_picture(TEXT_AT(20, 14), game_over_picture, 0u);
}

/* Counts down each player's health gauge's step delay */
void gauges_count_delays(void)
{
	uint8_t player_index = 0;
	struct player_counters *gauge_counters = NULL;
	uint8_t player_counter = 0;

	player_index = 0u;
	player_counter = 0u;
	do
	{
		gauge_counters = PLAYER_COUNTERS(gauge_player_records[player_index]->counters);
		if (gauge_counters->gauge_delay != 0u)
			gauge_counters->gauge_delay--;
		player_counter++;
		player_index = player_counter;
	} while (player_index != 4u);
}

/* Prints a player's score in its quarter */
void gauge_print_score(const struct gauge_player *gauge_player)
{
	print_bcd_word(gauge_player->score_tiles, WORD_VARIABLE(gauge_player->score)->value);
}

/* Draws a player's quarter by its status: playing, continue count, game over or waiting */
void gauge_draw_player(uint8_t player_number)
{
	uint32_t past_99 = 0;
	uint8_t lives_bcd = 0, lives_shown = 0, player_status = 0, seconds = 0, lives_bcd_2 = 0, lives_shown_2 = 0;
	uint16_t tiles = 0, lives_count = 0;
	const struct gauge_player *gauge_player = NULL;

	gauge_player = gauge_player_records[player_number];
	if (BYTE_VARIABLE(gauge_player->status)->value == PLAYER_PLAYING)
	{
		tiles = gauge_player->lives_tiles;
		lives_count = PLAYER_VALUES(gauge_player->lives)->lives;
		lives_shown = lives_count;
		if (lives_count > 0xFFu)
			lives_shown = 0xFFu;
		lives_shown_2 = lives_shown - 1u;
		gauges_byte_to_bcd(lives_shown_2, &lives_bcd_2, &past_99);
		lives_bcd = lives_bcd_2;
		if (past_99)
			lives_bcd = 0x99u;
		gauge_print_count(gauge_player, tiles, lives_bcd);
		gauge_draw_player_picture(gauge_player);
		gauge_draw_health(gauge_player);
		gauge_draw_picture(gauge_player->number, 0u);
		return;
	}
	gauge_draw_picture(gauge_player->number, 0xAu);
	gauge_draw_picture(gauge_player->number, 1u);
	player_status = BYTE_VARIABLE(gauge_player->status)->value;
	if (player_status == PLAYER_CONTINUE_COUNTDOWN)
	{
		seconds = PLAYER_COUNTERS(gauge_player->counters)->seconds;
		gauge_print_count(gauge_player, gauge_player->continue_tiles, seconds);
		gauge_draw_picture(gauge_player->number, 2u);
		return;
	}
	if (player_status == PLAYER_GAME_OVER)
	{
		gauge_draw_picture(gauge_player->number, 4u);
		return;
	}
	if (player_status == PLAYER_JOIN || player_status == PLAYER_JOIN_AGAIN)
	{
		gauge_draw_picture(gauge_player->number, 5u);
		return;
	}
	gauge_draw_picture(gauge_player->number, 3u);
}

/* Turns a byte into two decimal digits, flagging when it is past 99. */
void gauges_byte_to_bcd(uint8_t value, uint8_t *p_bcd, uint32_t *p_past_99)
{
	const uint8_t *bcd_powers = NULL;
	uint32_t past_99 = 0;
	uint8_t bcd = 0, bits = 0, bit_count = 0, bit_value = 0;

	bits = value;
	bcd_powers = bcd_bit_values;
	past_99 = 0u;
	bcd = 0u;
	for (bit_count = 0u; bit_count < 8u; bit_count++)
	{
		if ((bits & 1u) != 0u)
		{
			bit_value = *bcd_powers;
			past_99 = bcd_add8_carry(bcd, bit_value);
			bcd = bcd_add8(bcd, bit_value);
		}
		if (past_99)
			break;
		bcd_powers++;
		bits >>= 1;
	}
	*p_bcd = bcd;
	*p_past_99 = past_99;
}

/* Moves the health gauge one step toward the player's health and draws its four tiles */
void gauge_draw_health(const struct gauge_player *gauge_player)
{
	uint8_t gauge_steps = 0, step_change = 0, target_step = 0, tiles_to_draw = 0, steps_before = 0;
	uint16_t gauge_tile = 0, division = 0;
	struct player_counters *gauge_counters = NULL;
	const struct gauge_step *step_record = NULL;

	gauge_counters = PLAYER_COUNTERS(gauge_player->counters);
	target_step = BYTE_VARIABLE(gauge_player->health)->value;
	if (target_step != 0u)
	{
		division = 0x1Fu * target_step;
		target_step = konami_divx(division, 0x28u) + 1u;
	}
	if (target_step == gauge_counters->gauge_step)
		step_change = 2u;
	else
		step_change = target_step <= gauge_counters->gauge_step;
	gauge_steps = gauge_counters->gauge_step;
	if (gauge_counters->gauge_delay != 0u)
		return;
	if (step_change != 2u)
	{
		if (step_change == 1u)
			gauge_steps--;
		else
			gauge_steps++;
		gauge_counters->gauge_step = gauge_steps;
		gauge_counters->gauge_delay = 2u;
	}
	gauge_tile = gauge_player->gauge_tiles;
	for (tiles_to_draw = 0u; tiles_to_draw < 4u; tiles_to_draw++)
	{
		if (gauge_steps == 0u)
		{
			put_tile(gauge_tile, 0x8Du);
			put_tile_colour(gauge_tile, 0xC0u);
			put_tile(gauge_tile + LAYER_COLUMNS, 0x9Du);
			put_tile_colour(gauge_tile + LAYER_COLUMNS, 0xC0u);
		}
		else
		{
			if (gauge_steps > 8u)
			{
				put_tile(gauge_tile, 0x85u);
				put_tile_colour(gauge_tile, 0xC0u);
				put_tile(gauge_tile + LAYER_COLUMNS, 0x95u);
				put_tile_colour(gauge_tile + LAYER_COLUMNS, 0xC0u);
			}
			else
			{
				step_record = &gauge_step_tiles[gauge_steps];
				put_tile(gauge_tile, step_record->top);
				put_tile_colour(gauge_tile, 0xC0u);
				put_tile(gauge_tile + LAYER_COLUMNS, step_record->bottom);
				put_tile_colour(gauge_tile + LAYER_COLUMNS, 0xC0u);
			}
			steps_before = gauge_steps;
			gauge_steps = steps_before - 8u;
			if (steps_before < 8u)
				gauge_steps = 0u;
		}
		gauge_tile++;
	}
}

/* Prints a BCD count in two big two-row digits in the player's colour (a 0 first is blank) */
void gauge_print_count(const struct gauge_player *gauge_player, uint16_t tiles, uint8_t count)
{
	const struct big_digit *digit = NULL;
	uint8_t digit_attribute = 0, tens_index = 0;
	uint8_t player_colour = 0;

	player_colour = gauge_player_columns[gauge_player->number].colour;
	tens_index = count & ~0xFu;
	if (tens_index == 0u)
		tens_index = 0xA0u;
	digit = &big_digits[tens_index >> 4];
	digit_attribute = digit->attribute | player_colour;
	put_tile_colour(tiles, digit_attribute);
	put_tile_colour(tiles + LAYER_COLUMNS, digit_attribute);
	put_tile(tiles, digit->top);
	put_tile(tiles + LAYER_COLUMNS, digit->bottom);
	tiles++;
	digit = &big_digits[count & 0xFu];
	digit_attribute = digit->attribute | player_colour;
	put_tile_colour(tiles, digit_attribute);
	put_tile_colour(tiles + LAYER_COLUMNS, digit_attribute);
	put_tile(tiles, digit->top);
	put_tile(tiles + LAYER_COLUMNS, digit->bottom);
}

/* Draws the player's own picture (6 on) in its quarter */
void gauge_draw_player_picture(const struct gauge_player *gauge_player)
{
	uint8_t quarter = 0;

	quarter = gauge_player->number;
	gauge_draw_picture(quarter, quarter + 6u);
}

/* Draws the continue's countdown in big digits (a 0 first is blank) */
void continue_draw_count(void)
{
	uint8_t seconds = 0, tens_or_blank = 0;
	const uint8_t *picture = NULL;
	uint8_t seconds_bcd = 0;

	seconds = ram.continue_seconds;
	seconds_bcd = seconds;
	seconds >>= 4;
	picture = continue_digit_pictures[seconds & 0x7Fu];
	tens_or_blank = seconds;
	if (tens_or_blank == 0u)
		tens_or_blank = 0x80u;
	gauges_put_picture(TEXT_AT(24, 16), picture, tens_or_blank);
	picture = continue_digit_pictures[seconds_bcd & 0xFu];
	gauges_put_picture(TEXT_AT(32, 16), picture, 0u);
}

/* Blanks the continue's countdown */
void continue_erase_count(void)
{
	gauges_put_picture(TEXT_AT(24, 16), continue_count_blank_picture, 0x80u);
	gauges_put_picture(TEXT_AT(32, 16), continue_count_blank_picture, 0x80u);
}

/* Draws a picture of tiles at the given place in the gauges, or blanks that area when asked. */
void gauges_put_picture(uint16_t tiles, const uint8_t *picture, int8_t blank)
{
	const uint8_t *cursor = NULL;
	uint8_t rows_left = 0, columns_wide = 0, columns_left = 0, tile_colour = 0;

	rows_left = picture[1];
	columns_wide = picture[0];
	cursor = picture + 3;
	tile_colour = picture[2];
	do
	{
		columns_left = columns_wide;
		if (blank < 0)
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
				put_tile(tiles, *cursor);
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
void gauge_draw_picture(uint8_t quarter, uint8_t picture)
{
	uint8_t part_colour = 0, quarter_number = 0, columns_left = 0, quarter_colour = 0, rows_left = 0, part_width = 0;
	uint16_t tile = 0;
	const uint8_t *part_cursor = NULL, *tile_cursor = NULL;
	int8_t quarter_column = 0;

	quarter_number = quarter & 0x7Fu;
	quarter_column = gauge_player_columns[quarter_number].column;
	quarter_colour = gauge_player_columns[quarter_number].colour;
	part_cursor = gauge_pictures[picture];
	do
	{
		tile = data_word(part_cursor) + quarter_column;
		part_width = part_cursor[2];
		rows_left = part_cursor[3];
		tile_cursor = part_cursor + 5;
		part_colour = part_cursor[4] | quarter_colour;
		if ((quarter & 0x80u) != 0u)
			part_colour = 0u;
		do
		{
			columns_left = part_width;
			do
			{
				put_tile_colour(tile, part_colour);
				put_tile(tile, *tile_cursor);
				tile++;
				tile_cursor++;
				columns_left--;
			} while (columns_left != 0u);
			tile += (int8_t)(0x40u - part_width);
			rows_left--;
		} while (rows_left != 0u);
		part_cursor = tile_cursor + 1;
	} while (*tile_cursor == 0u);
}
