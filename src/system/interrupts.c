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

/* Pulses the cabinet's coin counters, once for each coin still to count. */
static void pulse_coin_counters(void)
{
	if (ram.slot_1_counter_time == 0)
	{
		if (ram.slot_1_counter_pulses != 0)
		{
			ram.slot_1_counter_pulses--;
			ram.cabinet_outputs |= 1;
			set_cabinet_outputs(ram.cabinet_outputs);
			ram.slot_1_counter_time = 8;
		}
	}
	else if (--ram.slot_1_counter_time != 4)
	{
		ram.cabinet_outputs &= ~1;
		set_cabinet_outputs(ram.cabinet_outputs);
	}
	if (!ram.four_coin_slots)
	{
		if (ram.slot_2_counter_time == 0)
		{
			if (ram.slot_2_counter_pulses != 0)
			{
				ram.slot_2_counter_pulses--;
				ram.cabinet_outputs |= 2;
				set_cabinet_outputs(ram.cabinet_outputs);
				ram.slot_2_counter_time = 8;
			}
		}
		else if (--ram.slot_2_counter_time != 4)
		{
			ram.cabinet_outputs &= ~2;
			set_cabinet_outputs(ram.cabinet_outputs);
		}
	}
}

/* Adds the coins that went in to the credits of their slots. */
static void take_coins(void)
{
	if (coin_inserted(1))
		add_coin(COIN_SLOT_NUMBER(0));
	if (coin_inserted(2))
		add_coin(COIN_SLOT_NUMBER(1));
	if (ram.four_coin_slots)
	{
		if (coin_inserted(4))
			add_coin(COIN_SLOT_NUMBER(2));
		if (coin_inserted(8))
			add_coin(COIN_SLOT_NUMBER(3));
	}
}

/* Sends the sound board one of the commands the queue holds. */
static void send_queued_sound(void)
{
	struct queued_sound *queue_place = sound_queue_read();

	if (queue_place != sound_queue_write())
	{
		queue_place = AFTER(queue_place, 1);
		send_sound_command(sound_queue_read()->command);
		if (queued_sound_number(queue_place) >= 30)
			queue_place = QUEUED_SOUND_NUMBER(0);
		set_sound_queue_read(queue_place);
	}
}

/* Keeps the scrolls and the camera's place, for the next frame to see what they moved. */
static void keep_last_scrolls(void)
{
	ram.layer_a_last_scroll_x = ram.layer_a_scroll_x;
	ram.layer_a_last_scroll_y = ram.layer_a_scroll_y;
	ram.layer_b_last_scroll_x = ram.layer_b_scroll_x;
	ram.layer_b_last_scroll_y = ram.layer_b_scroll_y;
	ram.last_stage_scroll_x = ram.camera_x;
	ram.last_stage_scroll_x_fraction = ram.camera_x_fraction;
	ram.last_stage_scroll_y = ram.camera_y;
	ram.last_stage_scroll_y_fraction = ram.camera_y_fraction;
	ram.last_cemetery_scroll = ram.cemetery_scroll;
	ram.last_cemetery_scroll_fraction = ram.cemetery_scroll_fraction;
}

/* The game's own code of each frame: counts the coins and pulses the coin counters, enters the test mode
   when its switch is pressed, sends one queued sound command, then reads the controls, sets the tile
   layers' scrolls, runs the palette jobs and the routine of the game's state (test mode, attract or
   game) and updates the sprites the screen will take. A frame that comes with the last one's code
   unfinished only does the first part. */
void run_frame(void)
{
	ram.coins_inserted = 0;
	ram.coin_inputs_before = ram.coin_inputs_last;
	ram.coin_inputs_last = ram.coin_inputs;
	ram.coin_inputs = ~coin_switches();
	if (ram.game_mode != MODE_TEST)
	{
		pulse_coin_counters();
		take_coins();
		if (test_switch_held())
		{
			ram.palette_request_kind = PALETTE_REQUEST_BACKGROUND_COLOUR;
			palette_request(0);
			ram.in_attract = false;
			ram.game_mode = MODE_TEST;
			ram.mode_step = 0;
			ram.mode_phase = 0;
			ram.game_step = 0;
		}
	}
	send_queued_sound();
	if (ram.frame_busy)
		return;
	ram.frame_count++;
	ram.frame_busy = true;
	run_palette_jobs();
	read_controls(0);
	read_controls(1);
	read_controls(2);
	read_controls(3);
	scroll_layer_a(ram.layer_a_scroll_x - 90, ram.layer_a_scroll_y - 16);
	scroll_layer_b(ram.layer_b_scroll_x - 90, ram.layer_b_scroll_y - 16);
	keep_last_scrolls();
	ram.sprites_pending = true;
	switch (ram.game_mode & 0x7F)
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
	ram.frame_busy = false;
}

/* The test mode's routine at each frame: starts it first, then runs it, by mode_step. */
void test_mode(void)
{
	switch (ram.mode_step & 0x7F)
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
	memset(ram.test_mode_variables, 0, sizeof(ram.test_mode_variables));
	ram.test_page = 22;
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
	ram.sprites_pending = false;
}
