/**
 *    Name:        attract/sequence.c
 *    Description: the attract mode: its scenes until a credit starts the game
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Runs the scene the attract is at; a coin put in skips to the title it has for coins. */
static void attract_run_scene(void)
{
	if (ram.coins_inserted != 0)
	{
		ram.mode_step++;
		game_mode_start_over();
		ram.mode_step = ATTRACT_COIN_TITLE;
	}
	switch (ram.mode_step & 0x7F)
	{
	case ATTRACT_OPENING_SCENE:
		attract_opening_scene();
		break;
	case ATTRACT_DEMO:
		attract_demo();
		break;
	case ATTRACT_TITLE:
		attract_title();
		break;
	case ATTRACT_HIGH_SCORES:
		attract_high_scores();
		break;
	case ATTRACT_WARNING:
		attract_warning();
		break;
	case ATTRACT_COIN_TITLE:
		attract_coin_title();
		break;
	}
}

/* Leaves the attract for the game (state 2), with no player in it yet. */
static void attract_start_game(void)
{
	ram.marge_lives = 0;
	ram.homer_lives = 0;
	ram.bart_lives = 0;
	ram.lisa_lives = 0;
	ram.marge_state = 0;
	ram.homer_state = 0;
	ram.bart_state = 0;
	ram.lisa_state = 0;
	ram.in_attract = false;
	ram.players_playing = 0;
	ram.game_mode++;
	ram.mode_step = 0;
	game_mode_start_over();
	ram.game_mode = MODE_GAME;
	ram.unused_mode_word = 0;
	ram.attract_timer = 0;
	ram.scene_timer &= 0xFF;
	ram.step_timer = 0;
	ram.unused_mode_byte = 0;
}

/* The game's state 1, at each frame: with no credits runs the attract's scene (a coin skips to its scene
   5), with credits starts the game (state 2). */
void attract(void)
{
	ram.in_attract = true;
	ram.gauges_shown = false;
	uint8_t credits_high;
	if (ram.separate_coin_slots)
	{
		uint16_t slot_1_credit_count = ram.slot_credits;

		credits_high = slot_1_credit_count >> 8;
		if (slot_1_credit_count == 0)
		{
			uint16_t slot_2_credit_count = ram.slot_2_credits;

			credits_high = slot_2_credit_count >> 8;
			if (slot_2_credit_count == 0)
			{
				uint16_t slot_3_credit_count = ram.slot_3_credits;

				credits_high = slot_3_credit_count >> 8;
				if (slot_3_credit_count == 0)
				{
					uint16_t slot_4_credit_count = ram.slot_4_credits;

					credits_high = slot_4_credit_count >> 8;
					if (slot_4_credit_count == 0)
					{
						attract_run_scene();
						return;
					}
				}
			}
		}
	}
	else
	{
		uint16_t credit_count = ram.credits;

		credits_high = credit_count >> 8;
		if (credit_count == 0)
		{
			attract_run_scene();
			return;
		}
		ram.players_joined = 0;
	}
	ram.players_joined = credits_high;
	attract_start_game();
}

/* The attract's first scene by its step: the screens cleared, then the opening run step by step, then
   the next scene. */
void attract_opening_scene(void)
{
	switch (ram.mode_phase & 0x7F)
	{
	case ATTRACT_CLEAR_SCREEN:
		attract_clear_screen();
		return;
	case ATTRACT_WAIT_CLEAR:
		attract_wait_clear();
		return;
	case ATTRACT_OPENING_RUN:
		attract_opening_run();
		return;
	case ATTRACT_NEXT_SCENE:
		attract_next_scene();
		return;
	}
}

/* Queues the clearing of the three layers and scrolls both layers 16 pixels back. */
void attract_clear_screen(void)
{
	queue_job(0, 0);
	ram.layer_a_scroll_x = -16;
	ram.layer_b_scroll_x = -16;
	ram.mode_phase++;
}

/* Waits until the screen is cleared, then sets the tile banks for the map's scene 0, area 0. */
void attract_wait_clear(void)
{
	if (ram.layer_clear_pending)
		return;
	ram.map_scene = MAP_ATTRACT;
	ram.map_area = 0;
	set_area_tile_banks();
	ram.mode_phase++;
}

/* Runs the attract's opening for its current game step. */
void attract_opening_run(void)
{
	ram.window_bank = GAUGES_DATA;
	switch (ram.game_step & 0x7F)
	{
	case ATTRACT_OPENING:
		attract_opening();
		return;
	case ATTRACT_OPENING_END:
		attract_opening_end();
		return;
	case ATTRACT_BART:
		attract_bart();
		return;
	case ATTRACT_HOMER:
		attract_homer();
		return;
	case ATTRACT_LISA:
		attract_lisa();
		return;
	case ATTRACT_MARGE:
		attract_marge();
		return;
	case ATTRACT_LEAP:
		attract_leap();
		return;
	case ATTRACT_LAST_SCREEN:
		attract_last_screen();
		return;
	}
}

/* Puts the layers back at 0, silences the sound and goes on to the attract's next scene. */
void attract_next_scene(void)
{
	ram.layer_a_scroll_x = 0;
	ram.layer_b_scroll_x = 0;
	queue_sound(SOUND_STOP);
	ram.mode_step++;
	ram.mode_phase = DEMO_START;
	ram.game_step = 0;
	ram.step_phase = 0;
	ram.step_subphase = 0;
	ram.step_countdown = 0;
}

/* The attract's scene 2 by its step: the title screen with the copyright, then the Life in Hell
   characters' credits. */
void attract_title(void)
{
	switch (ram.mode_phase & 0x7F)
	{
	case ATTRACT_TITLE_CLEAR:
		attract_title_clear();
		return;
	case ATTRACT_TITLE_WAIT:
		attract_title_wait();
		return;
	case TITLE_SHOW_NOTICES:
		title_show_notices();
		return;
	case TITLE_END:
		title_end();
		return;
	}
}

/* Silences the sound, clears the objects and queues the clearing of the layers. */
void attract_title_clear(void)
{
	queue_sound(SOUND_STOP);
	clear_objects();
	queue_job(0, 0);
	ram.mode_phase++;
}

/* Waits until the screen is cleared, then draws the title. */
void attract_title_wait(void)
{
	if (ram.layer_clear_pending)
		return;
	attract_title_draw();
}

/* Draws the first area of the scene's map on both layers, a screen wide, with the screen blank. */
void draw_map_screen(void)
{
	ram.map_area = 0;
	set_area_tile_banks();
	blank_screen();
	draw_layer_columns(0, 38);
	draw_layer_columns(1, 38);
}

/* Draws the title screen: both layers' picture, the title object, the logo's tiles, MATT GROENING and
   the copyright, and fades the colours in. */
void attract_title_draw(void)
{
	set_scroll_x(16);
	set_scroll_y(0);
	ram.palette_request_kind = PALETTE_REQUEST_BACKGROUND_COLOUR;
	palette_request(0x7A53);
	ram.palette_request_kind = PALETTE_REQUEST_SETS;
	palette_request(0xF07);
	ram.map_scene = MAP_ATTRACT;
	draw_map_screen();
	ram.layer_a_scroll_y = 32;
	ram.layer_b_scroll_y = 32;
	show_screen();
	OBJECT_NUMBER(14)->flags = OBJECT_SHOWN;
	OBJECT_NUMBER(14)->animation_flags = ANIMATION_DRAW_NOW;
	OBJECT_NUMBER(14)->kind = KIND_SCREEN_PIECES;
	OBJECT_NUMBER(14)->animation = ANIMATION_RESTART | 31;
	OBJECT_NUMBER(14)->x = 208;
	OBJECT_NUMBER(14)->y = 296;
	print_game_text(0, 0);
	print_game_text(0, 5);
	print_game_text(0, 2);
	print_game_text(1, 3);
	print_game_text(0x73, 4);
	ram.palette_request_kind = PALETTE_REQUEST_DARKEN;
	palette_request(0x1640);
	ram.attract_timer = 0;
	ram.mode_phase++;
}
