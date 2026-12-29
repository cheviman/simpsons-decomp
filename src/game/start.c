/**
 *    Name:        game/start.c
 *    Description: the game's start: the four portraits the players join on
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Step 0, the game's start on the four portraits, by step_phase */
void step_portraits(uint16_t controls_port)
{
	switch ((int8_t)(uint8_t)((uint32_t)ram.step_phase << 1))
	{
	case 0:
		portraits_start(controls_port);
		return;
	case 2:
		portraits_run(controls_port);
		return;
	case 4:
		portraits_wait(controls_port);
		return;
	}
}

/* Starts the portraits: the sprites and the tile layers cleared, their palettes, the scroll and
   step_timer set to 32 seconds */
void portraits_start(uint16_t palette_job)
{
	uint16_t job = 0, request = 0, scroll_x = 0, scroll_y = 0;

	clear_sprites();
	job = 0u;
	queue_job(job);
	ram.palette_request_kind = 7u;
	request = 0x200u;
	palette_job = palette_request(palette_job, request);
	ram.window_bank = 0x13u;
	set_lines(ram.window_bank);
	stage_start_colour_cycles(palette_job);
	scroll_x = 0xFFF0u;
	set_scroll_x(scroll_x);
	scroll_y = 0u;
	set_scroll_y(scroll_y);
	ram.step_timer = 0x780u;
	ram.step_phase++;
}

/* A frame of the portraits: the players join; when one has pressed, a short wait follows (none with
   separate coin slots), and when step_timer runs out everyone with a credit is made to join */
void portraits_run(uint16_t controls_port)
{
	uint16_t timer_before = 0;

	if (ram.layer_clear_pending != 0u)
		return;
	timer_before = ram.step_timer;
	ram.step_timer = timer_before - 1u;
	if (timer_before == 1u)
	{
		ELEMENT(ram.player_controls, 2) = BUTTONS_START_JUMP;
		ELEMENT(ram.player_controls, 6) = BUTTONS_START_JUMP;
		ELEMENT(ram.player_controls, 10) = BUTTONS_START_JUMP;
		ELEMENT(ram.player_controls, 14) = BUTTONS_START_JUMP;
		update_players();
		portraits_end();
		return;
	}
	ram.scene_running = 0u;
	ram.window_bank = 0x2Fu;
	set_lines(ram.window_bank);
	game_start_portraits(controls_port);
	if (ram.scene_running == 0u)
	{
		update_players();
		return;
	}
	if (ram.separate_coin_slots != 0u)
	{
		portraits_end();
		return;
	}
	ram.step_timer = (ram.step_timer & 0xFFu) | 0x4000u;
	ram.step_phase++;
	update_players();
}

/* The portraits' last 64 frames after a player has pressed */
void portraits_wait(uint16_t controls_port)
{
	uint8_t wait_before = 0;

	ram.window_bank = 0x2Fu;
	set_lines(ram.window_bank);
	game_start_portraits(controls_port);
	wait_before = (uint8_t)(ram.step_timer >> 8u);
	ram.step_timer = (ram.step_timer & 0xFFu) | ((wait_before - 1u & 0xFFu) << 8u);
	if (wait_before != 1u)
	{
		update_players();
		return;
	}
	portraits_end();
}

/* Ends the portraits: step_timer cleared and the game's next step (story 1), with the players' handling */
void portraits_end(void)
{
	ram.step_timer = 0u;
	ram.game_step++;
	ram.step_phase = 0u;
	ram.step_subphase = 0u;
	ram.step_countdown = 0u;
	update_players();
}
