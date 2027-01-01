/**
 *    Name:        system/boot.c
 *    Description: the start: the screen set up, the memory cleared, the main loop that runs the jobs
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    31-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Empties the queues of the jobs and of the sound commands. */
static void empty_queues(void)
{
	game.job_queue_write = &game.job_queue[0];
	game.job_queue_read = &game.job_queue[0];
	for (uint8_t entry = 0; entry < 30; entry++)
	{
		game.job_queue[entry].kind = -1;
		game.job_queue[entry].argument = 0xFF;
	}
	game.sound_queue_write = &game.sound_queue[0];
	game.sound_queue_read = &game.sound_queue[0];
	for (uint8_t entry = 0; entry < 30; entry++)
		game.sound_queue[entry].command = 0xFFFF;
}

/* The main loop: draws the gauges and runs the jobs the queue holds, one at a time; with none left it waits
   for the next frame. */
static void run_jobs(void)
{
	for (;;)
	{
		gauges_draw();
		struct queued_job *job_place = game.job_queue_read;
		uint8_t job_kind = job_place->kind;
		uint8_t job_argument = job_place->argument;
		if (job_place->kind < 0)
		{
			next_frame();
			continue;
		}
		job_place->kind = -1;
		job_place->argument = 0xFF;
		job_place = job_place + 1;
		if (job_place == game.job_queue + 30)
			job_place = &game.job_queue[0];
		game.job_queue_read = job_place;
		switch (job_kind)
		{
		case JOB_CLEAR_SCREEN:
			job_clear_screen(job_argument);
			break;
		case JOB_PRINT_GAME_TEXT:
			job_print_game_text(job_argument);
			break;
		case JOB_SET_TEXT_COLOUR:
			job_set_text_colour(job_argument);
			break;
		case JOB_ADD_MARGE_SCORE:
			job_add_marge_score(job_argument);
			break;
		case JOB_ADD_HOMER_SCORE:
			job_add_homer_score(job_argument);
			break;
		case JOB_ADD_BART_SCORE:
			job_add_bart_score(job_argument);
			break;
		case JOB_ADD_LISA_SCORE:
			job_add_lisa_score(job_argument);
			break;
		case JOB_NONE:
		case JOB_NONE_2:
		case JOB_NONE_3:
		case JOB_NONE_4:
		case JOB_NONE_5:
		case JOB_NONE_6:
		case JOB_NONE_7:
		case JOB_NONE_8:
		case JOB_NONE_9:
			job_none();
			break;
		}
	}
}

/* The start: sets up the screen, clears memory, loads palettes, resets the queues and high scores, loads
   the settings, starts the frames and runs the main loop: the gauges' drawing and the queued jobs, one
   at a time. */
void boot(void)
{
	stop_frames();
	set_cabinet_outputs(0x30);
	set_tile_pages(0x10, 0x32);
	scroll_layer_a_by_lines(false);
	send_sound_command(0);
	flip_layers(false);
	place_sprites_x(0);
	place_sprites_y(0);
	set_layer_depths(4, 0x28, 0x18);
	show_screen();
	memset(&game, 0, sizeof(game));
	fill_palettes(0, SCREEN_PALETTES, 0);
	flip_sprites(false);
	game.sprites_pending = true;
	while (game.sprites_pending)
		next_frame();
	if (eeprom_read_byte(0x6F) != 0)
		flip_layers(true);
	else
		flip_layers(false);
	scroll_layer_a(0, 0);
	scroll_layer_b(0, 0);
	load_palettes(0, palette_sets_0_3, 15);
	uint8_t palette_count = 3;
	load_palettes(32, palette_sets_0_0, palette_count);
	load_palettes(64, palette_sets_0_1, palette_count);
	load_palettes(80, palette_sets_0_2, palette_count);
	clear_tile_layers();
	clear_tile_layers();
	game.sprites_pending = true;
	draw_boot_pattern();
	empty_queues();
	for (uint8_t entry = 0; entry < 10; entry++)
	{
		const uint8_t *record = &default_high_scores[8 * entry];

		memcpy(game.high_scores[entry].initials, record, 3);
		game.high_scores[entry].score = 100 * two_digits(record[3]) + two_digits(record[4]);
		game.high_scores[entry].icon = record[5];
	}
	clear_objects();
	eeprom_load_settings();
	apply_settings();
	game.game_mode = MODE_ATTRACT;
	set_cabinet_outputs(game.cabinet_outputs);
	game.frame_busy = false;
	game.sprites_pending = true;
	start_frames();
	run_jobs();
}

/* Unused: the SWI and NMI vectors' routine; it returns at once and nothing raises them. */
void ignore_interrupt(void)
{
}

/* Applies the test mode's saved settings: coinage, coin slots, lives, difficulty, attract sound, screen
   flip (layers and sprites), the sound output bit and the first credit's extra coins. */
void apply_settings(void)
{
	game.coin_slots[0].credits_per_coins = coinages[game.settings[SETTING_COINAGE]];
	uint8_t coinage_byte = game.coin_slots[0].credits_per_coins;
	game.coin_slots[0].credits_per_coins &= 0xF;
	game.coin_slots[1].credits_per_coins = game.coin_slots[0].credits_per_coins;
	game.coin_slots[0].coins_per_credit = coinage_byte >> 4;
	game.coin_slots[1].coins_per_credit = game.coin_slots[0].coins_per_credit;
	if (game.settings[SETTING_COIN_SLOTS] == 0)
	{
		game.separate_coin_slots = true;
		game.four_coin_slots = true;
	}
	else
	{
		game.separate_coin_slots = false;
		game.four_coin_slots = false;
	}
	game.lives_per_credit = game.settings[SETTING_LIVES] + 1;
	game.difficulty_setting = game.settings[SETTING_DIFFICULTY];
	game.attract_sound = game.settings[SETTING_ATTRACT_SOUND];
	if (game.settings[SETTING_SCREEN_FLIP])
	{
		flip_layers(true);
		flip_sprites(true);
		game.flip_screen = true;
		place_sprites_x(0x255);
		game.sprite_scroll_x = 0x255;
		place_sprites_y(0x71);
		game.sprite_scroll_y = 0x71;
	}
	else
	{
		flip_layers(false);
		flip_sprites(false);
		game.flip_screen = false;
		place_sprites_x(0x15);
		game.sprite_scroll_x = 0x15;
		place_sprites_y(0x261);
		game.sprite_scroll_y = 0x261;
	}
	game.sprite_scroll_x_pad = 0;
	game.sprite_scroll_y_pad = 0;
	game.cabinet_outputs = 0x30;
	if (game.settings[SETTING_SOUND_OUTPUT] != 0)
		game.cabinet_outputs |= 4;
	game.first_credit_extra_coins = game.settings[SETTING_FIRST_CREDIT_COINS];
}

/* Fills the middle of the text layer, 36 tiles by 32 rows, with a repeating pattern of four tiles. */
void draw_boot_pattern(void)
{
	for (uint8_t row = 0; row < LAYER_ROWS; row += 2)
		for (uint8_t column = 14; column < 14 + 36; column += 2)
		{
			set_cell_tile(LAYER_TEXT, column, row, 0x2F);
			set_cell_tile(LAYER_TEXT, column + 1, row, 0x2E);
			set_cell_tile(LAYER_TEXT, column, row + 1, 0x2D);
			set_cell_tile(LAYER_TEXT, column + 1, row + 1, 0x2C);
		}
}

/* Sends the sound program its reset command, without waiting. */
void reset_sound(void)
{
	send_sound_command(0xFF00);
}
