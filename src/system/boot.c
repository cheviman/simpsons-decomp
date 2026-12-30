/**
 *    Name:        system/boot.c
 *    Description: the start: the screen set up, the memory cleared, the main loop that runs the jobs
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Empties the queues of the jobs and of the sound commands. */
static void empty_queues(void)
{
	set_job_queue_write(QUEUED_JOB_NUMBER(0));
	set_job_queue_read(QUEUED_JOB_NUMBER(0));
	for (uint8_t entry = 0; entry < 30; entry++)
		ELEMENT(ram.job_queue, entry) = 0xFFFF;
	set_sound_queue_write(QUEUED_SOUND_NUMBER(0));
	set_sound_queue_read(QUEUED_SOUND_NUMBER(0));
	for (uint8_t entry = 0; entry < 30; entry++)
		ELEMENT(ram.sound_queue, entry) = 0xFFFF;
}

/* The main loop: draws the gauges and runs the jobs the queue holds, one at a time; with none left it waits
   for the next frame. */
static void run_jobs(void)
{
	for (;;)
	{
		ram.window_bank = GAUGES_DATA;
		gauges_draw();
		struct queued_job *job_place = job_queue_read();
		uint16_t job_word = job_place->job;
		uint8_t job_kind = job_word >> 8;
		uint8_t job_argument = job_word;
		if (job_word & 0x8000)
		{
			next_frame();
			continue;
		}
		job_place->job = 0xFFFF;
		job_place = AFTER(job_place, 1);
		if (queued_job_number(job_place) >= 30)
			job_place = QUEUED_JOB_NUMBER(0);
		set_job_queue_read(job_place);
		switch (job_kind & 0x7F)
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

/* The start: sets up the screen, clears memory, loads palettes, resets the queues, high scores and
   settings, starts the frames and runs the main loop: the gauges' drawing and the queued jobs, one at a
   time. */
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
	memset(&ram, 0, sizeof(ram));
	clear_palette(PALETTE_AT(0), PALETTE_PLACES);
	flip_sprites(false);
	ram.sprites_pending = true;
	while (ram.sprites_pending)
		next_frame();
	if (eeprom_read_byte(0x6F) != 0)
		flip_layers(true);
	else
		flip_layers(false);
	scroll_layer_a(0, 0);
	scroll_layer_b(0, 0);
	load_palettes(PALETTE_AT(0), palette_sets_0_3, 15);
	uint8_t palette_count = 3;
	load_palettes(PALETTE_AT(32), palette_sets_0_0, palette_count);
	load_palettes(PALETTE_AT(64), palette_sets_0_1, palette_count);
	load_palettes(PALETTE_AT(80), palette_sets_0_2, palette_count);
	clear_tile_layers();
	clear_tile_layers();
	ram.sprites_pending = true;
	draw_boot_pattern();
	empty_queues();
	for (uint8_t entry = 0; entry < 80; entry++)
		ELEMENT(ram.high_scores, entry) = default_high_scores[entry];
	clear_objects();
	eeprom_load_settings();
	apply_settings();
	ram.game_mode = MODE_ATTRACT;
	set_cabinet_outputs(ram.cabinet_outputs);
	ram.frame_busy = false;
	ram.sprites_pending = true;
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
	ram.slot_1_credits_per_coins = coinages[ram.coin_setting];
	uint8_t coinage_byte = ram.slot_1_credits_per_coins;
	ram.slot_1_credits_per_coins &= 0xF;
	ram.slot_2_credits_per_coins = ram.slot_1_credits_per_coins;
	ram.slot_1_coins_per_credit = coinage_byte >> 4;
	ram.slot_2_coins_per_credit = ram.slot_1_coins_per_credit;
	if (ram.coin_slots_setting == 0)
	{
		ram.separate_coin_slots = true;
		ram.four_coin_slots = true;
	}
	else
	{
		ram.separate_coin_slots = false;
		ram.four_coin_slots = false;
	}
	ram.lives_per_credit = ram.lives_option + 1;
	ram.difficulty_setting = ram.difficulty_option;
	ram.attract_sound = ram.attract_sound_option;
	if (ram.screen_flip_option)
	{
		flip_layers(true);
		flip_sprites(true);
		ram.flip_screen = true;
		place_sprites_x(0x255);
		ram.sprite_scroll_x = 0x255;
		place_sprites_y(0x71);
		ram.sprite_scroll_y = 0x71;
	}
	else
	{
		flip_layers(false);
		flip_sprites(false);
		ram.flip_screen = false;
		place_sprites_x(0x15);
		ram.sprite_scroll_x = 0x15;
		place_sprites_y(0x261);
		ram.sprite_scroll_y = 0x261;
	}
	ram.sprite_scroll_x_pad = 0;
	ram.sprite_scroll_y_pad = 0;
	ram.cabinet_outputs = 0x30;
	if (ram.sound_output_option != 0)
		ram.cabinet_outputs |= 4;
	ram.first_credit_extra_coins = ram.first_credit_coins_option;
}

/* Fills the middle of the text layer, 36 tiles by 32 rows, with a repeating pattern of four tiles. */
void draw_boot_pattern(void)
{
	uint16_t place = TEXT_AT(14, 0);

	for (uint8_t rows_left = 16; rows_left != 0; rows_left--)
	{
		for (uint8_t pairs_left = 18; pairs_left != 0; pairs_left--)
		{
			put_two_tiles(place, 0x2F2E);
			place += 2;
		}
		place += LAYER_COLUMNS - 36;
		for (uint8_t pairs_left = 18; pairs_left != 0; pairs_left--)
		{
			put_two_tiles(place, 0x2D2C);
			place += 2;
		}
		place += LAYER_COLUMNS - 36;
	}
}

/* Sends the sound program its reset command, without waiting. */
void reset_sound(void)
{
	send_sound_command(0xFF00);
}
