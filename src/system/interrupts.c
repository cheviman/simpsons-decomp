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
	uint32_t coin_dropped = 0;
	uint8_t output = 0, scroll_fraction_left = 0;
	uint16_t controls = 0, controls_source = 0, queue_place = 0, slot = 0;
	uint16_t sound_command = 0, kept_layer_a_x = 0, kept_layer_a_y = 0, kept_layer_b_x = 0, kept_layer_b_y = 0, camera_x_low = 0, camera_y_low = 0, cemetery_scroll_low = 0;

	ram.coins_inserted = 0u;
	ram.coin_inputs_before = ram.coin_inputs_last;
	ram.coin_inputs_last = ram.coin_inputs;
	ram.coin_inputs = ~coin_switches();
	if (ram.game_mode != 0u)
	{
		if (ram.slot_1_counter_time == 0u)
		{
			if (ram.slot_1_counter_pulses != 0u)
			{
				ram.slot_1_counter_pulses--;
				output = ram.cabinet_outputs | 1u;
				ram.cabinet_outputs = output;
				set_cabinet_outputs(output);
				ram.slot_1_counter_time = 8u;
			}
		}
		else
		{
			ram.slot_1_counter_time--;
			if (ram.slot_1_counter_time != 4u)
			{
				output = ram.cabinet_outputs & ~1u;
				ram.cabinet_outputs = output;
				set_cabinet_outputs(output);
			}
		}
		if (ram.four_coin_slots == 0u)
		{
			if (ram.slot_2_counter_time == 0u)
			{
				if (ram.slot_2_counter_pulses != 0u)
				{
					ram.slot_2_counter_pulses--;
					output = ram.cabinet_outputs | 2u;
					ram.cabinet_outputs = output;
					set_cabinet_outputs(output);
					ram.slot_2_counter_time = 8u;
				}
			}
			else
			{
				ram.slot_2_counter_time--;
				if (ram.slot_2_counter_time != 4u)
				{
					output = ram.cabinet_outputs & ~2u;
					ram.cabinet_outputs = output;
					set_cabinet_outputs(output);
				}
			}
		}
		coin_dropped = coin_inserted(1u);
		if (coin_dropped)
		{
			slot = ADDRESS(&ram.slot_credits);
			add_coin(COIN_SLOT(slot));
		}
		coin_dropped = coin_inserted(2u);
		if (coin_dropped)
		{
			slot = ADDRESS(&ram.slot_2_credits);
			add_coin(COIN_SLOT(slot));
		}
		if (ram.four_coin_slots != 0u)
		{
			coin_dropped = coin_inserted(4u);
			if (coin_dropped)
			{
				slot = ADDRESS(&ram.slot_3_credits);
				add_coin(COIN_SLOT(slot));
			}
			coin_dropped = coin_inserted(8u);
			if (coin_dropped)
			{
				slot = ADDRESS(&ram.slot_4_credits);
				add_coin(COIN_SLOT(slot));
			}
		}
		if (test_switch_held())
		{
			ram.palette_request_kind = 3u;
			palette_request(slot, 0u);
			ram.in_attract = 0u;
			ram.game_mode = 0u;
			ram.mode_step = 0u;
			ram.mode_phase = 0u;
			ram.game_step = 0u;
		}
	}
	queue_place = ram.sound_queue_read;
	if (queue_place != ram.sound_queue_write)
	{
		sound_command = QUEUED_SOUND(queue_place)->command;
		queue_place += 2u;
		send_sound_command(sound_command);
		if (queue_place > ADDRESS(&ram.sound_queue) + 0x3Bu)
			queue_place = ADDRESS(&ram.sound_queue);
		ram.sound_queue_read = queue_place;
	}
	if (ram.frame_busy != 0u)
		return;
	ram.frame_count++;
	ram.frame_busy = 1u;
	run_palette_jobs();
	read_controls(ADDRESS(&ram.player_controls), 0u);
	controls = ADDRESS(&ram.player_controls) + 0x4u;
	read_controls(controls, 1u);
	controls = ADDRESS(&ram.player_controls) + 0x8u;
	read_controls(controls, 2u);
	controls_source = 0x1F93u;
	controls = ADDRESS(&ram.player_controls) + 0xCu;
	read_controls(controls, 3u);
	scroll_layer_a((ram.layer_a_scroll_x - 0x5Au) & 0x1FFu, (ram.layer_a_scroll_y - 0x10u) & 0xFFu);
	scroll_layer_b((ram.layer_b_scroll_x - 0x5Au) & 0x1FFu, (ram.layer_b_scroll_y - 0x10u) & 0xFFu);
	kept_layer_a_x = ram.layer_a_scroll_x;
	ram.layer_a_last_scroll_x = kept_layer_a_x;
	kept_layer_a_y = ram.layer_a_scroll_y;
	ram.layer_a_last_scroll_y = kept_layer_a_y;
	kept_layer_b_x = ram.layer_b_scroll_x;
	ram.layer_b_last_scroll_x = kept_layer_b_x;
	kept_layer_b_y = ram.layer_b_scroll_y;
	ram.layer_b_last_scroll_y = kept_layer_b_y;
	ram.last_stage_scroll_x = (ram.last_stage_scroll_x & 0xFFu) | (((uint8_t)(ram.camera_x >> 8) & 0xFFu) << 8);
	camera_x_low = (((ram.camera_x & 0xFFu) << 8) | ram.camera_x_fraction);
	ACROSS16(ram.last_stage_scroll_x, 1) = camera_x_low;
	ram.last_stage_scroll_y = (ram.last_stage_scroll_y & 0xFFu) | (((uint8_t)(ram.camera_y >> 8) & 0xFFu) << 8);
	camera_y_low = (((ram.camera_y & 0xFFu) << 8) | ram.camera_y_fraction);
	ACROSS16(ram.last_stage_scroll_y, 1) = camera_y_low;
	ram.last_cemetery_scroll_high = (uint8_t)(ram.cemetery_scroll >> 8);
	cemetery_scroll_low = (((ram.cemetery_scroll & 0xFFu) << 8) | ram.cemetery_scroll_fraction);
	scroll_fraction_left = (uint8_t)cemetery_scroll_low;
	ram.last_cemetery_scroll_low = (cemetery_scroll_low & ~0xFFu) | scroll_fraction_left;
	ram.sprites_pending = 1u;
	switch (ram.game_mode & 0x7Fu)
	{
	case 0:
		test_mode(scroll_fraction_left);
		break;
	case 1:
		attract(controls_source);
		break;
	case 2:
		game_mode_frame(controls_source);
		break;
	}
	draw_scrolled_layer_edges();
	update_sprites();
	ram.window_bank = 0x20u;
	select_data_bank(ram.window_bank);
	ram.frame_busy = 0u;
}

/* The test mode's routine at each frame, by game_scene: its start, then bank 2F's test mode. */
void test_mode(uint8_t scroll_fraction_left)
{
	switch (ram.mode_step & 0x7Fu)
	{
	case 0:
		test_mode_start();
		return;
	case 1:
		test_mode_run(scroll_fraction_left);
		return;
	}
}

/* Starts the test mode: clears the tile layers, the scores and the game's variables, and the test mode's
   variables at 5900-59EF. */
void test_mode_start(void)
{
	clear_tile_layers();
	reset_for_game();
	fill_bytes(ADDRESS(&ram.test_mode_variables), 0u, 0xF0u);
	ram.mode_step++;
}

/* Runs a frame of bank 2F's test mode. */
void test_mode_run(uint8_t scroll_fraction_left)
{
	ram.window_bank = 0x2Fu;
	select_data_bank(ram.window_bank);
	test_run_page(scroll_fraction_left);
}

/* Once the screen has taken the frame's sprites: clears sprites_pending, which lets the next frame's be
   written. */
void sprites_taken(void)
{
	ram.sprites_pending = 0u;
}
