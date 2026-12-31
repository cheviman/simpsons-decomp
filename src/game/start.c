/**
 *    Name:        game/start.c
 *    Description: the game's start: the four portraits the players join on
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    31-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Step 0, the game's start on the four portraits, by step_phase */
void step_portraits(void)
{
	switch (game.step_phase)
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
	request_palette_clear(2);
	start_player_colour_cycles();
	set_scroll_x(-16);
	set_scroll_y(0);
	game.step_timer = 1920;
	game.step_phase++;
}

/* A frame of the portraits: the players join; when one has pressed, a short wait follows (none with
   separate coin slots), and when step_timer runs out everyone with a credit is made to join */
void portraits_run(void)
{
	if (game.layer_clear_pending)
		return;
	if (--game.step_timer == 0)
	{
		game.player_controls[0].pressed = BUTTONS_START_JUMP;
		game.player_controls[1].pressed = BUTTONS_START_JUMP;
		game.player_controls[2].pressed = BUTTONS_START_JUMP;
		game.player_controls[3].pressed = BUTTONS_START_JUMP;
		update_players();
		portraits_end();
		return;
	}
	game.scene_running = 0;
	game_start_portraits();
	if (game.scene_running)
	{
		if (game.separate_coin_slots)
		{
			portraits_end();
			return;
		}
		HIGH_BYTE(game.step_timer) = 64;
		game.step_phase++;
	}
	update_players();
}

/* The portraits' last 64 frames after a player has pressed, counted in the high byte of step_timer */
void portraits_wait(void)
{
	game_start_portraits();
	game.step_timer -= 0x100;
	if (game.step_timer >> 8 != 0)
	{
		update_players();
		return;
	}
	portraits_end();
}

/* Ends the portraits: step_timer cleared and the game's next step (story 1), with the players' handling */
void portraits_end(void)
{
	game.step_timer = 0;
	game.game_step++;
	game.step_phase = STORY_1_START;
	game.step_subphase = 0;
	game.step_countdown = 0;
	update_players();
}
