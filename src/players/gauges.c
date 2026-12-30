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
	if (!ram.gauges_shown)
		return;
	for (uint8_t player_index = 0; player_index < 4; player_index++)
	{
		gauge_print_score(gauge_player_records[player_index]);
		gauge_draw_player(player_index);
	}
	if (ram.separate_coin_slots)
		return;
	gauges_put_picture(TEXT_AT(38, 29), credit_picture, 0);
	uint16_t credits_count = ram.credits;
	uint8_t credits_shown = credits_count;
	if (credits_count > 0xFF)
		credits_shown = 0xFF;
	print_bcd_byte(TEXT_AT(45, 29), gauges_byte_to_bcd(credits_shown));
}

/* Draws CONTINUE? and the continue's countdown */
void continue_draw(void)
{
	gauges_put_picture(TEXT_AT(19, 8), continue_picture, 0);
	continue_draw_count();
}

/* Erases CONTINUE? and its countdown, then draws GAME OVER */
void continue_end(void)
{
	gauges_put_picture(TEXT_AT(19, 8), continue_picture, 0x80);
	continue_erase_count();
	gauges_put_picture(TEXT_AT(20, 14), game_over_picture, 0);
}

/* Draws GAME OVER */
void game_over_draw(void)
{
	gauges_put_picture(TEXT_AT(20, 14), game_over_picture, 0);
}

/* Counts down each player's health gauge's step delay */
void gauges_count_delays(void)
{
	uint8_t player_index = 0;
	uint8_t player_counter = 0;

	do
	{
		struct player_counters *gauge_counters = gauge_player_counters_of(gauge_player_records[player_index]);

		if (gauge_counters->gauge_delay != 0)
			gauge_counters->gauge_delay--;
		player_counter++;
		player_index = player_counter;
	} while (player_index != 4);
}

/* Prints a player's score in its quarter */
void gauge_print_score(const struct gauge_player *gauge_player)
{
	print_bcd_word(gauge_player->score_tiles, gauge_player_score_of(gauge_player)->value);
}

/* Draws a player's quarter by its status: playing, continue count, game over or waiting */
void gauge_draw_player(uint8_t player_number)
{
	const struct gauge_player *gauge_player = gauge_player_records[player_number];

	if (gauge_player_status_of(gauge_player)->value == PLAYER_PLAYING)
	{
		uint16_t lives_count = gauge_player_lives_of(gauge_player)->lives;
		uint8_t lives_shown = lives_count;

		if (lives_count > 0xFF)
			lives_shown = 0xFF;
		gauge_print_count(gauge_player, gauge_player->lives_tiles, gauges_byte_to_bcd(lives_shown - 1));
		gauge_draw_player_picture(gauge_player);
		gauge_draw_health(gauge_player);
		gauge_draw_picture(gauge_player->number, 0);
		return;
	}
	gauge_draw_picture(gauge_player->number, 10);
	gauge_draw_picture(gauge_player->number, 1);
	uint8_t player_status = gauge_player_status_of(gauge_player)->value;
	if (player_status == PLAYER_CONTINUE_COUNTDOWN)
	{
		uint8_t seconds = gauge_player_counters_of(gauge_player)->seconds;

		gauge_print_count(gauge_player, gauge_player->continue_tiles, seconds);
		gauge_draw_picture(gauge_player->number, 2);
		return;
	}
	if (player_status == PLAYER_GAME_OVER)
	{
		gauge_draw_picture(gauge_player->number, 4);
		return;
	}
	if (player_status == PLAYER_JOIN || player_status == PLAYER_JOIN_AGAIN)
	{
		gauge_draw_picture(gauge_player->number, 5);
		return;
	}
	gauge_draw_picture(gauge_player->number, 3);
}

/* Turns a byte into two decimal digits, 99 at most. */
uint8_t gauges_byte_to_bcd(uint8_t value)
{
	uint8_t bits = value;
	const uint8_t *bcd_powers = bcd_bit_values;
	bool past_99 = false;
	uint8_t bcd = 0;

	for (uint8_t bit_count = 0; bit_count < 8; bit_count++)
	{
		if (bits & 1)
		{
			uint8_t bit_value = *bcd_powers;

			past_99 = bcd_add8_carry(bcd, bit_value);
			bcd = bcd_add8(bcd, bit_value);
		}
		if (past_99)
			break;
		bcd_powers++;
		bits >>= 1;
	}
	if (past_99)
		return 153;
	return bcd;
}

/* Draws the four tiles of a health gauge with so many steps full. */
static void gauge_draw_steps(const struct gauge_player *gauge_player, uint8_t gauge_steps)
{
	uint16_t gauge_tile = gauge_player->gauge_tiles;

	for (uint8_t tiles_to_draw = 0; tiles_to_draw < 4; tiles_to_draw++)
	{
		if (gauge_steps == 0)
		{
			draw_tile(gauge_tile, 0x8D, 0xC0);
			draw_tile(gauge_tile + LAYER_COLUMNS, 0x9D, 0xC0);
		}
		else
		{
			if (gauge_steps > 8)
			{
				draw_tile(gauge_tile, 0x85, 0xC0);
				draw_tile(gauge_tile + LAYER_COLUMNS, 0x95, 0xC0);
			}
			else
			{
				const struct gauge_step *step_record = &gauge_step_tiles[gauge_steps];

				draw_tile(gauge_tile, step_record->top, 0xC0);
				draw_tile(gauge_tile + LAYER_COLUMNS, step_record->bottom, 0xC0);
			}
			uint8_t steps_before = gauge_steps;
			gauge_steps -= 8u;
			if (steps_before < 8)
				gauge_steps = 0;
		}
		gauge_tile++;
	}
}

/* Moves the health gauge one step toward the player's health and draws its four tiles */
void gauge_draw_health(const struct gauge_player *gauge_player)
{
	struct player_counters *gauge_counters = gauge_player_counters_of(gauge_player);
	uint8_t target_step = gauge_player_health_of(gauge_player)->value;

	if (target_step != 0)
		target_step = konami_divx(31 * target_step, 0x28) + 1;
	uint8_t step_change;
	if (target_step == gauge_counters->gauge_step)
		step_change = 2;
	else
		step_change = target_step <= gauge_counters->gauge_step;
	uint8_t gauge_steps = gauge_counters->gauge_step;
	if (gauge_counters->gauge_delay != 0)
		return;
	if (step_change != 2)
	{
		if (step_change == 1)
			gauge_steps--;
		else
			gauge_steps++;
		gauge_counters->gauge_step = gauge_steps;
		gauge_counters->gauge_delay = 2;
	}
	gauge_draw_steps(gauge_player, gauge_steps);
}

/* Prints a BCD count in two big two-row digits in the player's colour (a 0 first is blank) */
void gauge_print_count(const struct gauge_player *gauge_player, uint16_t tiles, uint8_t count)
{
	uint8_t player_colour = gauge_player_columns[gauge_player->number].colour;
	uint8_t tens_index = count & ~0xF;

	if (tens_index == 0)
		tens_index = 0xA0;
	const struct big_digit *digit = &big_digits[tens_index >> 4];
	uint8_t digit_attribute = digit->attribute | player_colour;
	draw_tile(tiles, digit->top, digit_attribute);
	draw_tile(tiles + LAYER_COLUMNS, digit->bottom, digit_attribute);
	tiles++;
	digit = &big_digits[count & 0xF];
	digit_attribute = digit->attribute | player_colour;
	draw_tile(tiles, digit->top, digit_attribute);
	draw_tile(tiles + LAYER_COLUMNS, digit->bottom, digit_attribute);
}

/* Draws the player's own picture (6 on) in its quarter */
void gauge_draw_player_picture(const struct gauge_player *gauge_player)
{
	uint8_t quarter = gauge_player->number;

	gauge_draw_picture(quarter, quarter + 6);
}

/* Draws the continue's countdown in big digits (a 0 first is blank) */
void continue_draw_count(void)
{
	uint8_t seconds = ram.continue_seconds;
	uint8_t seconds_bcd = seconds;

	seconds >>= 4;
	uint8_t tens_or_blank = seconds;
	if (tens_or_blank == 0)
		tens_or_blank = 0x80;
	gauges_put_picture(TEXT_AT(24, 16), continue_digit_pictures[seconds & 0x7F], tens_or_blank);
	gauges_put_picture(TEXT_AT(32, 16), continue_digit_pictures[seconds_bcd & 0xF], 0);
}

/* Blanks the continue's countdown */
void continue_erase_count(void)
{
	gauges_put_picture(TEXT_AT(24, 16), continue_count_blank_picture, 0x80);
	gauges_put_picture(TEXT_AT(32, 16), continue_count_blank_picture, 0x80);
}

/* Draws a picture of tiles at the given place in the gauges, or blanks that area when asked. */
void gauges_put_picture(uint16_t tiles, const uint8_t *picture, int8_t blank)
{
	uint8_t rows_left = picture[1];
	uint8_t columns_wide = picture[0];
	const uint8_t *cursor = picture + 3;
	uint8_t tile_colour = picture[2];

	do
	{
		uint8_t columns_left = columns_wide;

		if (blank < 0)
		{
			do
			{
				erase_tile(tiles);
				tiles++;
				columns_left--;
			} while (columns_left != 0);
		}
		else
		{
			do
			{
				draw_tile(tiles, *cursor, tile_colour);
				tiles++;
				cursor++;
				columns_left--;
			} while (columns_left != 0);
		}
		tiles += LAYER_COLUMNS - columns_wide;
		rows_left--;
	} while (rows_left != 0);
}

/* Draws one of the pictures made of blocks of tiles in a player's column and palette, or blanks it if the
   player's number has bit 7 set. */
void draw_player_picture(uint8_t player, const uint8_t *block, int8_t column, uint8_t palette)
{
	const uint8_t *tile_cursor;

	do
	{
		uint16_t tile = data_word(block) + column;
		uint8_t part_width = block[2];
		uint8_t rows_left = block[3];

		tile_cursor = block + 5;
		uint8_t part_colour = block[4] | palette;
		if (player & 0x80)
			part_colour = 0;
		do
		{
			uint8_t columns_left = part_width;

			do
			{
				draw_tile(tile, *tile_cursor, part_colour);
				tile++;
				tile_cursor++;
				columns_left--;
			} while (columns_left != 0);
			tile += LAYER_COLUMNS - part_width;
			rows_left--;
		} while (rows_left != 0);
		block = tile_cursor + 1;
	} while (*tile_cursor == 0);
}

/* Draws picture B in player A's quarter, in its colour (blank with A bit 7 set) */
void gauge_draw_picture(uint8_t quarter, uint8_t picture)
{
	uint8_t quarter_number = quarter & 0x7F;
	int8_t quarter_column = gauge_player_columns[quarter_number].column;
	uint8_t quarter_colour = gauge_player_columns[quarter_number].colour;

	draw_player_picture(quarter, gauge_pictures[picture], quarter_column, quarter_colour);
}
