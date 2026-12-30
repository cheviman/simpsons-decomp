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

/* The start: sets up the screen, clears memory, loads palettes, resets the queues, high scores and
   settings, starts the frames and runs the main loop: the gauges' drawing and the queued jobs, one at a
   time. */
void boot(void)
{
	uint8_t job_argument = 0, job_kind = 0, palette_count = 0, entry = 0;
	struct queued_job *job_place = NULL;
	uint16_t job_word = 0;

	stop_frames();
	set_cabinet_outputs(0x30u);
	set_tile_pages(0x10u, 0x32u);
	scroll_layer_a_by_lines(0u);
	send_sound_command(0u);
	flip_layers(0u);
	place_sprites_x(0u);
	place_sprites_y(0u);
	set_layer_depths(4u, 0x28u, 0x18u);
	show_screen();
	fill_bytes(MEMORY_VARIABLES, 0u, MEMORY_DATA - MEMORY_VARIABLES);
	fill_bytes(ADDRESS(&ram.bonus_2_state_and_timer), 0u, 0x1C0u);
	fill_bytes(ADDRESS(&ram.name_entry_state), 0u, 0x1C0u);
	fill_bytes(palette_jobs, 0u, 0x400u);
	fill_bytes(MEMORY_SPRITES, 0u, MEMORY_VARIABLES - MEMORY_SPRITES);
	clear_palette(PALETTE_AT(0), PALETTE_PLACES);
	flip_sprites(0u);
	ram.sprites_pending = 1u;
	while (ram.sprites_pending != 0u)
		next_frame();
	ram.window_bank = TEST_MODE_DATA;
	if (eeprom_read_byte(0x6Fu) != 0u)
		flip_layers(1u);
	else
		flip_layers(0u);
	scroll_layer_a(0u, 0u);
	scroll_layer_b(0u, 0u);
	load_palettes(PALETTE_AT(0), palette_sets_0_3, 0xFu);
	palette_count = 3u;
	load_palettes(PALETTE_AT(32), palette_sets_0_0, palette_count);
	load_palettes(PALETTE_AT(64), palette_sets_0_1, palette_count);
	load_palettes(PALETTE_AT(80), palette_sets_0_2, palette_count);
	clear_tile_layers();
	clear_tile_layers();
	ram.sprites_pending = 1u;
	draw_boot_pattern();
	ram.job_queue_write = ADDRESS(&ram.job_queue);
	ram.job_queue_read = ADDRESS(&ram.job_queue);
	for (entry = 0u; entry < 30u; entry++)
		ELEMENT(ram.job_queue, entry) = 0xFFFFu;
	ram.sound_queue_write = ADDRESS(&ram.sound_queue);
	ram.sound_queue_read = ADDRESS(&ram.sound_queue);
	for (entry = 0u; entry < 30u; entry++)
		ELEMENT(ram.sound_queue, entry) = 0xFFFFu;
	for (entry = 0u; entry < 80u; entry++)
		ELEMENT(ram.high_scores, entry) = default_high_scores[entry];
	clear_objects();
	ram.window_bank = TEST_MODE_DATA;
	eeprom_load_settings();
	apply_settings();
	ram.game_mode = MODE_ATTRACT;
	set_cabinet_outputs(ram.cabinet_outputs);
	ram.frame_busy = 0u;
	ram.sprites_pending = 1u;
	start_frames();
	for (;;)
	{
		ram.window_bank = GAUGES_DATA;
		gauges_draw();
		job_place = QUEUED_JOB(ram.job_queue_read);
		job_word = job_place->job;
		job_kind = job_word >> 8;
		job_argument = job_word;
		if ((job_word & 0x8000u) != 0u)
		{
			next_frame();
			continue;
		}
		job_place->job = 0xFFFFu;
		job_place = AFTER(job_place, 1);
		if (ADDRESS(job_place) >= ADDRESS(&ram.job_queue) + 0x3Bu)
			job_place = QUEUED_JOB(ADDRESS(&ram.job_queue));
		ram.job_queue_read = ADDRESS(job_place);
		switch (job_kind & 0x7Fu)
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

/* Unused: the SWI and NMI vectors' routine; it returns at once and nothing raises them. */
void ignore_interrupt(void)
{
}

/* Applies the test mode's saved settings: coinage, coin slots, lives, difficulty, attract sound, screen
   flip (layers and sprites), the sound output bit and the first credit's extra coins. */
void apply_settings(void)
{
	uint8_t coinage_byte = 0;

	ram.slot_1_credits_per_coins = coinages[ram.coin_setting];
	coinage_byte = ram.slot_1_credits_per_coins;
	ram.slot_1_credits_per_coins &= 0xFu;
	ram.slot_2_credits_per_coins = ram.slot_1_credits_per_coins;
	ram.slot_1_coins_per_credit = coinage_byte >> 4;
	ram.slot_2_coins_per_credit = ram.slot_1_coins_per_credit;
	if (ram.coin_slots_setting == 0u)
	{
		ram.separate_coin_slots = 1u;
		ram.four_coin_slots = 1u;
	}
	else
	{
		ram.separate_coin_slots = 0u;
		ram.four_coin_slots = 0u;
	}
	ram.lives_per_credit = ram.lives_option + 1u;
	ram.difficulty_setting = ram.difficulty_option;
	ram.attract_sound = ram.attract_sound_option;
	if (ram.screen_flip_option != 0u)
	{
		flip_layers(1u);
		flip_sprites(1u);
		ram.flip_screen = 1u;
		place_sprites_x(0x255u);
		ram.sprite_scroll_x = 0x255u;
		place_sprites_y(0x71u);
		ram.sprite_scroll_y = 0x71u;
	}
	else
	{
		flip_layers(0u);
		flip_sprites(0u);
		ram.flip_screen = 0u;
		place_sprites_x(0x15u);
		ram.sprite_scroll_x = 0x15u;
		place_sprites_y(0x261u);
		ram.sprite_scroll_y = 0x261u;
	}
	ram.sprite_scroll_x_pad = 0u;
	ram.sprite_scroll_y_pad = 0u;
	ram.cabinet_outputs = 0x30u;
	if (ram.sound_output_option != 0u)
		ram.cabinet_outputs |= 4u;
	ram.first_credit_extra_coins = ram.first_credit_coins_option;
}

/* Fills the middle of the text layer, 36 tiles by 32 rows, with a repeating pattern of four tiles. */
void draw_boot_pattern(void)
{
	uint8_t pairs_left = 0, rows_left = 0;
	uint16_t place = 0;

	place = TEXT_AT(14, 0);
	for (rows_left = 0x10u; rows_left != 0u; rows_left--)
	{
		for (pairs_left = 0x12u; pairs_left != 0u; pairs_left--)
		{
			put_two_tiles(place, 0x2F2Eu);
			place += 2u;
		}
		place += LAYER_COLUMNS - 36u;
		for (pairs_left = 0x12u; pairs_left != 0u; pairs_left--)
		{
			put_two_tiles(place, 0x2D2Cu);
			place += 2u;
		}
		place += LAYER_COLUMNS - 36u;
	}
}

/* Sends the sound program its reset command, without waiting. */
void reset_sound(void)
{
	send_sound_command(0xFF00u);
}
