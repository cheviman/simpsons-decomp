/**
 *    Name:        game/game.c
 *    Description: the game mode's frame and its first phase
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* The game mode's frame: the random number, the gauges shown, the players counted, the game's phase by
   mode_phase, the points of the beaten enemies; in_attract cleared */
void game_mode_frame(void)
{
	next_random();
	ram.gauges_shown = 1u;
	ram.window_bank = 0x20u;
	select_data_bank(ram.window_bank);
	gauges_count_delays();
	count_players_in_game();
	switch (ram.mode_phase & 0x7Fu)
	{
	case 0:
		game_start_phase();
		break;
	case 1:
		game_run_step();
		break;
	case 2:
		game_continue_phase();
		break;
	case 3:
		game_over_phase();
		break;
	case 4:
		name_entry_phase();
		break;
	}
	award_enemy_points();
	ram.in_attract = 0u;
}

/* The game's first phase, by game_step: the screen cleared, then the palettes */
void game_start_phase(void)
{
	ram.gauges_shown = 0u;
	switch (ram.game_step & 0x7Fu)
	{
	case 0:
		game_start_clear();
		return;
	case 1:
		game_start_palettes();
		return;
	}
}

/* Clears the sprites, the scores and the sound and queues the tile layers' clear as a game starts */
void game_start_clear(void)
{
	if (ram.layer_clear_pending != 0u)
		return;
	scroll_layer_a_by_lines(0u);
	queue_job(0u);
	clear_sprites();
	reset_for_game();
	queue_sound_always(0u);
	ram.game_step++;
}

/* Once the layers are clear, sets the background colour and the palettes and moves the game on to its
   steps, from the portraits */
void game_start_palettes(void)
{
	if (ram.layer_clear_pending != 0u)
		return;
	ram.palette_request_kind = 3u;
	palette_request(0u);
	ram.palette_request_kind = 1u;
	palette_request(0xF00u);
	ram.mode_phase++;
	ram.game_step = 0u;
	ram.step_phase = 0u;
	ram.step_subphase = 0u;
	ram.step_countdown = 0u;
}

/* Runs the game's step, by game_step: the portraits, the stories, the stages, the bonus stages and the
   ending */
void game_run_step(void)
{
	switch (ram.game_step & 0x7Fu)
	{
	case 0:
		step_portraits();
		return;
	case 1:
		step_story_1();
		return;
	case 2:
		step_stage_1();
		return;
	case 3:
		step_bonus_1();
		return;
	case 4:
		step_stage_2();
		return;
	case 5:
		step_story_2();
		return;
	case 6:
		step_stage_3_forest();
		return;
	case 7:
		step_stage_3_cemetery();
		return;
	case 8:
		step_stage_4();
		return;
	case 9:
		step_stage_5();
		return;
	case 0xA:
		step_story_3();
		return;
	case 0xB:
		step_stage_6();
		return;
	case 0xC:
		step_bonus_2();
		return;
	case 0xD:
		step_stage_7();
		return;
	case 0xE:
		step_story_4();
		return;
	case 0xF:
		step_stage_8();
		return;
	case 0x10:
		step_ending();
		return;
	}
	unreachable();
}

/* The game's end: back to the attract, or a new game from the first story for the players who joined
   meanwhile */
void end_game(void)
{
	uint8_t players_left = 0;
	uint16_t play_status = 0;
	struct byte_variable *health_address = NULL;

	ram.mode_step = 0u;
	ram.mode_phase = 0u;
	ram.game_step = 0u;
	ram.step_phase = 0u;
	ram.step_subphase = 0u;
	ram.step_countdown = 0u;
	ram.players_going_on = 0u;
	play_status = ADDRESS(&ram.marge_play_status);
	health_address = BYTE_VARIABLE(0x49D2u);
	players_left = 4u;
	do
	{
		if (BYTE_VARIABLE(play_status)->value == 2u)
		{
			health_address->value = 0x28u;
			ram.players_going_on++;
		}
		play_status++;
		health_address = AFTER(health_address, 8);
		players_left--;
	} while (players_left != 0u);
	if (ram.players_going_on != 0u)
	{
		reset_for_game();
		ram.palette_request_kind = 1u;
		palette_request(0xF00u);
		ram.game_mode = 2u;
		ram.mode_phase = 1u;
		ram.game_step = 1u;
		return;
	}
	reset_for_play();
	ram.game_mode = 1u;
	ram.marge_state = 0u;
	ram.homer_state = 0u;
	ram.bart_state = 0u;
	ram.lisa_state = 0u;
}
