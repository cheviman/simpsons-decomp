/**
 *    Name:        game/game.c
 *    Description: the game mode's frame and its first phase
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* The game mode's frame: the random number, the gauges shown, the players counted, the game's phase by
   mode_phase, the points of the beaten enemies; in_attract cleared */
void game_mode_frame(uint16_t controls_port)
{
	uint32_t left_caller = 0;

	next_random();
	ram.gauges_shown = 1u;
	ram.window_bank = 0x20u;
	set_lines(ram.window_bank);
	gauges_count_delays();
	count_players_in_game();
	left_caller = 0u;
	switch ((int8_t)(uint8_t)((uint32_t)ram.mode_phase << 1))
	{
	case 0:
		game_start_phase(controls_port);
		break;
	case 2:
		left_caller = game_run_step(controls_port);
		break;
	case 4:
		game_continue_phase();
		break;
	case 6:
		game_over_phase();
		break;
	case 8:
		name_entry_phase(controls_port);
		break;
	}
	if (left_caller != 0u)
		return;
	award_enemy_points();
	ram.in_attract = 0u;
}

/* The game's first phase, by game_step: the screen cleared, then the palettes */
void game_start_phase(uint16_t controls_port)
{
	ram.gauges_shown = 0u;
	switch ((int8_t)(uint8_t)((uint32_t)ram.game_step << 1))
	{
	case 0:
		game_start_clear();
		return;
	case 2:
		game_start_palettes(controls_port);
		return;
	}
}

/* Clears the sprites, the scores and the sound and queues the tile layers' clear as a game starts */
void game_start_clear(void)
{
	uint16_t command = 0, job = 0;
	uint8_t old_scroll_control = 0;

	if (ram.layer_clear_pending != 0u)
		return;
	old_scroll_control = io_read8(tile_chip_scroll_control);
	io_write8(tile_chip_scroll_control, 0u);
	job = 0u;
	queue_job(job);
	clear_sprites();
	reset_for_game();
	command = 0u;
	queue_sound_always(command);
	ram.game_step++;
}

/* Once the layers are clear, sets the background colour and the palettes and moves the game on to its
   steps, from the portraits */
void game_start_palettes(uint16_t palette_job)
{
	uint16_t request = 0;

	if (ram.layer_clear_pending != 0u)
		return;
	ram.palette_request_kind = 3u;
	request = 0u;
	palette_job = palette_request(palette_job, request);
	ram.palette_request_kind = 1u;
	request = 0xF00u;
	palette_request(palette_job, request);
	ram.mode_phase++;
	ram.game_step = 0u;
	ram.step_phase = 0u;
	ram.step_subphase = 0u;
	ram.step_countdown = 0u;
}

/* Runs the game's step, by game_step: the portraits, the stories, the stages, the bonus stages and the
   ending */
uint32_t game_run_step(uint16_t controls_port)
{
	uint32_t left_caller = 0;

	switch ((int8_t)(uint8_t)((uint32_t)ram.game_step << 1))
	{
	case 0:
		left_caller = 0u;
		step_portraits(controls_port);
		return left_caller;
	case 2:
		left_caller = 0u;
		step_story_1(controls_port);
		return left_caller;
	case 4:
		left_caller = 0u;
		return step_stage_1(controls_port, left_caller);
	case 6:
		left_caller = 0u;
		step_bonus_1();
		return left_caller;
	case 8:
		left_caller = 0u;
		return step_stage_2(controls_port, left_caller);
	case 10:
		left_caller = 0u;
		step_story_2();
		return left_caller;
	case 12:
		return step_stage_3_forest(controls_port);
	case 14:
		left_caller = 0u;
		return step_stage_3_cemetery(controls_port, left_caller);
	case 16:
		left_caller = 0u;
		return step_stage_4(controls_port, left_caller);
	case 18:
		left_caller = 0u;
		return step_stage_5(controls_port, left_caller);
	case 20:
		left_caller = 0u;
		step_story_3();
		return left_caller;
	case 22:
		left_caller = 0u;
		return step_stage_6(controls_port, left_caller);
	case 24:
		left_caller = 0u;
		step_bonus_2(controls_port);
		return left_caller;
	case 26:
		left_caller = 0u;
		return step_stage_7(controls_port, left_caller);
	case 28:
		left_caller = 0u;
		step_story_4();
		return left_caller;
	case 30:
		left_caller = 0u;
		return step_stage_8(controls_port, left_caller);
	case 32:
		left_caller = 0u;
		step_ending(controls_port);
		return left_caller;
	}
	unreachable();
}

/* The game's end: back to the attract, or a new game from the first story for the players who joined
   meanwhile */
uint16_t end_game(void)
{
	uint8_t players_left = 0;
	uint16_t palette_job = 0, play_status = 0, request = 0;
	struct byte_variable *health_address = NULL;
	uint8_t players_to_check = 0;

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
		players_to_check = players_left;
		players_left = players_to_check - 1u;
	} while (players_to_check != 1u);
	if (ram.players_going_on != 0u)
	{
		palette_job = reset_for_game();
		ram.palette_request_kind = 1u;
		request = 0xF00u;
		palette_job = palette_request(palette_job, request);
		ram.game_mode = 2u;
		ram.mode_phase = 1u;
		ram.game_step = 1u;
		return palette_job;
	}
	palette_job = reset_for_play();
	ram.game_mode = 1u;
	ram.marge_state = 0u;
	ram.homer_state = 0u;
	ram.bart_state = 0u;
	ram.lisa_state = 0u;
	return palette_job;
}
