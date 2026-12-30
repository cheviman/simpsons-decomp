/**
 *    Name:        system/interrupts.c
 *    Description: the game's own code of each frame (the inputs, the coin counters, the scrolls, the jobs) and what follows the screen's taking the sprites
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* The game's own code of each frame: counts the coins and pulses the coin counters, enters the test mode
   when its switch is pressed, sends one queued sound command, then reads the controls, sets the tile
   layers' scrolls, runs the palette jobs and the routine of the game's state (test mode, attract or
   game) and updates the sprites the screen will take. A frame that comes with the last one's code
   unfinished only does the first part. */
void run_frame(void)
{
	uint16_t queue_place = 0;

	ram.coins_inserted = 0u;
	ram.coin_inputs_before = ram.coin_inputs_last;
	ram.coin_inputs_last = ram.coin_inputs;
	ram.coin_inputs = ~coin_switches();
	if (ram.game_mode != MODE_TEST)
	{
		if (ram.slot_1_counter_time == 0u)
		{
			if (ram.slot_1_counter_pulses != 0u)
			{
				ram.slot_1_counter_pulses--;
				ram.cabinet_outputs |= 1u;
				set_cabinet_outputs(ram.cabinet_outputs);
				ram.slot_1_counter_time = 8u;
			}
		}
		else
		{
			if (--ram.slot_1_counter_time != 4u)
			{
				ram.cabinet_outputs &= ~1u;
				set_cabinet_outputs(ram.cabinet_outputs);
			}
		}
		if (ram.four_coin_slots == 0u)
		{
			if (ram.slot_2_counter_time == 0u)
			{
				if (ram.slot_2_counter_pulses != 0u)
				{
					ram.slot_2_counter_pulses--;
					ram.cabinet_outputs |= 2u;
					set_cabinet_outputs(ram.cabinet_outputs);
					ram.slot_2_counter_time = 8u;
				}
			}
			else
			{
				if (--ram.slot_2_counter_time != 4u)
				{
					ram.cabinet_outputs &= ~2u;
					set_cabinet_outputs(ram.cabinet_outputs);
				}
			}
		}
		if (coin_inserted(1u))
			add_coin(COIN_SLOT(ADDRESS(&ram.slot_credits)));
		if (coin_inserted(2u))
			add_coin(COIN_SLOT(ADDRESS(&ram.slot_2_credits)));
		if (ram.four_coin_slots != 0u)
		{
			if (coin_inserted(4u))
				add_coin(COIN_SLOT(ADDRESS(&ram.slot_3_credits)));
			if (coin_inserted(8u))
				add_coin(COIN_SLOT(ADDRESS(&ram.slot_4_credits)));
		}
		if (test_switch_held())
		{
			ram.palette_request_kind = PALETTE_REQUEST_BACKGROUND_COLOUR;
			palette_request(0u);
			ram.in_attract = 0u;
			ram.game_mode = MODE_TEST;
			ram.mode_step = 0u;
			ram.mode_phase = 0u;
			ram.game_step = 0u;
		}
	}
	queue_place = ram.sound_queue_read;
	if (queue_place != ram.sound_queue_write)
	{
		queue_place += 2u;
		send_sound_command(QUEUED_SOUND(ram.sound_queue_read)->command);
		if (queue_place > ADDRESS(&ram.sound_queue) + 0x3Bu)
			queue_place = ADDRESS(&ram.sound_queue);
		ram.sound_queue_read = queue_place;
	}
	if (ram.frame_busy != 0u)
		return;
	ram.frame_count++;
	ram.frame_busy = 1u;
	run_palette_jobs();
	read_controls(0u);
	read_controls(1u);
	read_controls(2u);
	read_controls(3u);
	scroll_layer_a((ram.layer_a_scroll_x - 0x5Au) & 0x1FFu, (ram.layer_a_scroll_y - 0x10u) & 0xFFu);
	scroll_layer_b((ram.layer_b_scroll_x - 0x5Au) & 0x1FFu, (ram.layer_b_scroll_y - 0x10u) & 0xFFu);
	ram.layer_a_last_scroll_x = ram.layer_a_scroll_x;
	ram.layer_a_last_scroll_y = ram.layer_a_scroll_y;
	ram.layer_b_last_scroll_x = ram.layer_b_scroll_x;
	ram.layer_b_last_scroll_y = ram.layer_b_scroll_y;
	ram.last_stage_scroll_x = (ram.last_stage_scroll_x & 0xFFu) | ((ram.camera_x >> 8) << 8);
	ACROSS16(ram.last_stage_scroll_x, 1) = ((ram.camera_x & 0xFFu) << 8) | ram.camera_x_fraction;
	ram.last_stage_scroll_y = (ram.last_stage_scroll_y & 0xFFu) | ((ram.camera_y >> 8) << 8);
	ACROSS16(ram.last_stage_scroll_y, 1) = ((ram.camera_y & 0xFFu) << 8) | ram.camera_y_fraction;
	ram.last_cemetery_scroll_high = ram.cemetery_scroll >> 8;
	ram.last_cemetery_scroll_low = (((ram.cemetery_scroll & 0xFFu) << 8) | ram.cemetery_scroll_fraction);
	ram.sprites_pending = 1u;
	switch (ram.game_mode & 0x7Fu)
	{
	case MODE_TEST:
		test_mode();
		break;
	case MODE_ATTRACT:
		attract();
		break;
	case MODE_GAME:
		game_mode_frame();
		break;
	}
	draw_scrolled_layer_edges();
	update_sprites();
	ram.window_bank = GAUGES_DATA;
	ram.frame_busy = 0u;
}

/* The test mode's routine at each frame: starts it first, then runs it, by mode_step. */
void test_mode(void)
{
	switch (ram.mode_step & 0x7Fu)
	{
	case TEST_MODE_START:
		test_mode_start();
		return;
	case TEST_MODE_RUN:
		test_mode_run();
		return;
	}
}

/* Starts the test mode: clears the tile layers, the scores, the game's variables and the test mode's
   own. */
void test_mode_start(void)
{
	clear_tile_layers();
	reset_for_game();
	fill_bytes(ADDRESS(&ram.test_mode_variables), 0u, 0xF0u);
	ram.test_page = 0x16u;
	ram.mode_step++;
}

/* Runs a frame of the test mode's current page. */
void test_mode_run(void)
{
	ram.window_bank = TEST_MODE_DATA;
	test_run_page();
}

/* Once the screen has taken the frame's sprites: clears sprites_pending, which lets the next frame's be
   written. */
void sprites_taken(void)
{
	ram.sprites_pending = 0u;
}
