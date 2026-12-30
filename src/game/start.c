/**
 *    Name:        game/start.c
 *    Description: the game's start: the four portraits the players join on
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Step 0, the game's start on the four portraits, by step_phase */
void step_portraits(void)
{
	switch (ram.step_phase & 0x7F)
	{
	case PORTRAITS_START:
		portraits_start();
		return;
	case PORTRAITS_RUN:
		portraits_run();
		return;
	case PORTRAITS_WAIT:
		portraits_wait();
		return;
	}
}

/* Starts the portraits: the sprites and the tile layers cleared, their palettes, the scroll and
   step_timer set to 32 seconds */
void portraits_start(void)
{
	clear_sprites();
	queue_job(0, 0);
	ram.palette_request_kind = PALETTE_REQUEST_CLEAR;
	palette_request(0x200);
	stage_start_colour_cycles();
	set_scroll_x(-16);
	set_scroll_y(0);
	ram.step_timer = 1920;
	ram.step_phase++;
}

/* A frame of the portraits: the players join; when one has pressed, a short wait follows (none with
   separate coin slots), and when step_timer runs out everyone with a credit is made to join */
void portraits_run(void)
{
	if (ram.layer_clear_pending)
		return;
	if (--ram.step_timer == 0)
	{
		ELEMENT(ram.player_controls, 2) = BUTTONS_START_JUMP;
		ELEMENT(ram.player_controls, 6) = BUTTONS_START_JUMP;
		ELEMENT(ram.player_controls, 10) = BUTTONS_START_JUMP;
		ELEMENT(ram.player_controls, 14) = BUTTONS_START_JUMP;
		update_players();
		portraits_end();
		return;
	}
	ram.scene_running = 0;
	game_start_portraits();
	if (ram.scene_running)
	{
		if (ram.separate_coin_slots)
		{
			portraits_end();
			return;
		}
		ram.step_wait = 64;
		ram.step_phase++;
	}
	update_players();
}

/* The portraits' last 64 frames after a player has pressed */
void portraits_wait(void)
{
	game_start_portraits();
	if (--ram.step_wait != 0)
	{
		update_players();
		return;
	}
	portraits_end();
}

/* Ends the portraits: step_timer cleared and the game's next step (story 1), with the players' handling */
void portraits_end(void)
{
	ram.step_timer = 0;
	ram.game_step++;
	ram.step_phase = STORY_1_START;
	ram.step_subphase = 0;
	ram.step_countdown = 0;
	update_players();
}
