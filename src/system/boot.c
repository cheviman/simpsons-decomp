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

/* The start: sets the screen up, clears the memory, loads the first palettes, sets the queues, the high
   score table and the settings, starts the frames and runs the main loop: bank 20's background work and
   the jobs the queue holds, one at a time. */
void boot(void)
{
	uint8_t job_argument = 0, job_kind = 0, palette_count = 0, screen_flip = 0, table_bytes_left = 0;
	uint16_t cell_2 = 0, default_entries = 0, high_score_place = 0, ignored16 = 0, ignored16_2 = 0, queue_place = 0;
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
	fill_bytes(ADDRESS(&ram.floor_map), 0u, 0x2000u);
	fill_bytes(ADDRESS(&ram.bonus_2_state_and_timer), 0u, 0x1C0u);
	fill_bytes(ADDRESS(&ram.name_entry_state), 0u, 0x1C0u);
	fill_bytes(palette_jobs, 0u, 0x400u);
	fill_bytes(0x2000u, 0u, 0x2000u);
	clear_palette(0u, 0x1000u);
	leftover_y = 0xFFFu;
	flip_sprites(0u);
	ram.sprites_pending = 1u;
	while (ram.sprites_pending != 0u)
		next_frame();
	ram.window_bank = 0x2Fu;
	select_data_bank(ram.window_bank);
	cell_2 = eeprom_read_byte(0x6Fu);
	screen_flip = (uint8_t)cell_2;
	if (screen_flip != 0u)
		flip_layers(1u);
	else
		flip_layers(0u);
	scroll_layer_a(0u, 0u);
	scroll_layer_b(0u, 0u);
	load_palettes(0u, boot_table_ADDRESS, 0xFu);
	palette_count = 3u;
	load_palettes(0x400u, 0x6F00u, palette_count);
	load_palettes(0x800u, 0x6000u, palette_count);
	load_palettes(0xA00u, 0x6860u, palette_count);
	clear_tile_layers();
	clear_tile_layers();
	ram.sprites_pending = 1u;
	draw_boot_pattern();
	queue_place = ADDRESS(&ram.job_queue);
	ram.job_queue_write = ADDRESS(&ram.job_queue);
	ram.job_queue_read = ADDRESS(&ram.job_queue);
	do
	{
		QUEUED_JOB(queue_place)->job = 0xFFFFu;
		queue_place += 2u;
	} while (queue_place != ADDRESS(&ram.high_scores));
	queue_place = ADDRESS(&ram.sound_queue);
	ram.sound_queue_write = ADDRESS(&ram.sound_queue);
	ram.sound_queue_read = ADDRESS(&ram.sound_queue);
	do
	{
		QUEUED_SOUND(queue_place)->command = 0xFFFFu;
		queue_place += 2u;
	} while (queue_place != ADDRESS(&ram.job_queue_write));
	high_score_place = ADDRESS(&ram.high_scores);
	default_entries = default_high_scores_ADDRESS;
	table_bytes_left = 0x50u;
	do
	{
		BYTE_VARIABLE(high_score_place)->value = DEFAULT_HIGH_SCORE_BYTE(default_entries);
		high_score_place++;
		default_entries++;
		table_bytes_left--;
	} while (table_bytes_left != 0u);
	clear_objects(&ignored16_2, &ignored16);
	ram.window_bank = 0x2Fu;
	select_data_bank(ram.window_bank);
	eeprom_load_settings();
	apply_settings();
	ram.game_mode = 1u;
	set_cabinet_outputs(ram.cabinet_outputs);
	ram.frame_busy = 0u;
	ram.sprites_pending = 1u;
	start_frames();
	for (;;)
	{
		ram.window_bank = 0x20u;
		select_data_bank(ram.window_bank);
		gauges_draw();
		job_place = QUEUED_JOB(ram.job_queue_read);
		job_word = job_place->job;
		job_kind = (uint8_t)(job_word >> 8);
		job_argument = (uint8_t)job_word;
		if ((int16_t)job_word < 0)
		{
			next_frame();
			continue;
		}
		job_place->job = 0xFFFFu;
		job_place = AFTER(job_place, 1);
		if (ADDRESS(job_place) >= ADDRESS(&ram.job_queue) + 0x3Bu)
			job_place = QUEUED_JOB(ADDRESS(&ram.job_queue));
		ram.job_queue_read = ADDRESS(job_place);
		job_kind <<= 1;
		switch ((int8_t)job_kind)
		{
		case 0:
			job_clear_screen(job_argument);
			break;
		case 2:
			job_print_game_text(job_argument);
			break;
		case 4:
			job_set_text_colour(job_argument);
			break;
		case 6:
			job_add_marge_score(job_argument);
			break;
		case 8:
			job_add_homer_score(job_argument);
			break;
		case 10:
			job_add_bart_score(job_argument);
			break;
		case 12:
			job_add_lisa_score(job_argument);
			break;
		case 14:
		case 16:
		case 18:
		case 20:
		case 22:
		case 24:
		case 26:
		case 28:
		case 30:
			job_none();
			break;
		}
	}
}

/* Unused: the SWI and NMI vectors' routine; it returns at once and nothing raises them. */
void ignore_interrupt(void)
{
}

/* Takes the settings the test mode keeps at 59F1 into the game's variables: the coinage, the coin slots'
   mode, the lives, the difficulty, the sound in the attract, the screen flipped or not (the layers and
   the sprites set for it), the bit of the cabinet's outputs for the sound and the first credit's extra
   coins. */
void apply_settings(void)
{
	uint8_t coinage = 0, coinage_coins = 0, output = 0;
	uint8_t coinage_byte = 0;

	coinage = coinages[(int8_t)ram.coin_setting];
	coinage_byte = coinage;
	coinage &= 0xFu;
	ram.slot_1_credits_per_coins = coinage;
	ram.slot_2_credits_per_coins = coinage;
	coinage_coins = coinage_byte >> 4;
	ram.slot_1_coins_per_credit = coinage_coins;
	ram.slot_2_coins_per_credit = coinage_coins;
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
	output = 0x30u;
	if (ram.sound_output_option != 0u)
		output |= 4u;
	ram.cabinet_outputs = output;
	ram.first_credit_extra_coins = ram.first_credit_coins_option;
}

/* Fills the text layer's middle, 36 tiles by 32 rows, with a pattern of tiles 2E 2F over 2C 2D. */
void draw_boot_pattern(void)
{
	uint8_t pairs_left = 0, rows_left = 0;
	uint16_t place = 0;

	place = 0x200Eu;
	rows_left = 0x10u;
	do
	{
		pairs_left = 0x12u;
		do
		{
			put_two_tiles(place, 0x2F2Eu);
			place += 2u;
			pairs_left--;
		} while (pairs_left != 0u);
		place += 0x1Cu;
		pairs_left = 0x12u;
		do
		{
			put_two_tiles(place, 0x2D2Cu);
			place += 2u;
			pairs_left--;
		} while (pairs_left != 0u);
		place += 0x1Cu;
		rows_left--;
	} while (rows_left != 0u);
}

/* Sends the sound program the command FF00, without waiting. */
void reset_sound(void)
{
	send_sound_command(0xFF00u);
}
