/**
 *    Name:        game/game.c
 *    Description: the game mode's frame and its first phase
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-11-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* The game mode's frame: the random number, the gauges shown, the players counted, the game's phase by
   mode_phase, the points of the beaten enemies; in_attract cleared */
void game_mode_frame_4p(uint16_t controls_port)
{
	uint32_t left_caller = 0;

	next_random();
	gauges_shown = 1u;
	window_bank = 0x20u;
	set_lines(window_bank);
	gauges_count_delays_4p();
	count_players_in_game();
	left_caller = 0u;
	switch ((int8_t)(uint8_t)((uint32_t)mode_phase << 1))
	{
	case 0:
		left_caller = game_start_phase_4p(controls_port);
		break;
	case 2:
		left_caller = game_run_step_4p(controls_port);
		break;
	case 4:
		game_continue_phase_4p();
		break;
	case 6:
		left_caller = game_over_phase_4p(controls_port, left_caller);
		break;
	case 8:
		left_caller = name_entry_phase_4p(controls_port, left_caller);
		break;
	case 10:
		game_start_clear_4p();
		break;
	case 12:
		game_start_palettes(controls_port);
		break;
	case 14:
		left_caller = step_portraits_4p(controls_port);
		break;
	case 16:
		left_caller = step_story_1_4p(controls_port);
		break;
	case 18:
		left_caller = step_stage_1_4p(controls_port);
		break;
	case 20:
		left_caller = step_bonus_1_4p(controls_port);
		break;
	case 22:
		left_caller = step_stage_2_4p(controls_port);
		break;
	case 24:
		step_story_2();
		break;
	case 26:
		left_caller = step_stage_3_forest_4p(controls_port);
		break;
	case 28:
		left_caller = step_stage_3_cemetery_4p(controls_port);
		break;
	case 30:
		left_caller = step_stage_4_4p(controls_port);
		break;
	case 32:
		left_caller = step_stage_5_4p(controls_port);
		break;
	case 34:
		step_story_3();
		break;
	case 36:
		left_caller = step_stage_6_4p(controls_port);
		break;
	case 38:
		left_caller = step_bonus_2_4p(controls_port);
		break;
	case 40:
		left_caller = step_stage_7_4p(controls_port);
		break;
	case 42:
		step_story_4();
		break;
	case 44:
		left_caller = step_stage_8_4p(controls_port);
		break;
	case 46:
		left_caller = step_ending_4p(controls_port);
		break;
	case 48:
		portraits_start_4p(controls_port);
		break;
	case 50:
		portraits_run_4p(controls_port);
		break;
	case 52:
		portraits_wait_4p(controls_port);
		break;
	case 54:
		story_1_start();
		break;
	case 56:
		story_1_wait_layers();
		break;
	case 58:
		story_1_run_4p(controls_port);
		break;
	case 60:
		stage_1_setup_4p();
		break;
	case 62:
		stage_1_title(controls_port);
		break;
	case 64:
		left_caller = stage_1_begin_4p(controls_port, left_caller);
		break;
	case 66:
		stage_1_opening();
		break;
	case 68:
		left_caller = stage_1_play_4p(left_caller);
		break;
	case 70:
		stage_1_over();
		break;
	case 72:
		left_caller = stage_1_exit_4p(left_caller);
		break;
	case 74:
		left_caller = stage_1_end_phase_4p(controls_port, left_caller);
		break;
	case 76:
		bonus_1_setup();
		break;
	case 78:
		bonus_1_draw();
		break;
	case 80:
		bonus_1_intro_phase_4p();
		break;
	case 82:
		bonus_1_run_4p();
		break;
	case 84:
		bonus_1_end_phase();
		break;
	case 86:
		stage_2_setup_4p();
		break;
	case 88:
		stage_2_title(controls_port);
		break;
	case 90:
		left_caller = stage_2_begin_4p(controls_port, left_caller);
		break;
	case 92:
		stage_2_opening();
		break;
	case 94:
		left_caller = stage_2_play_4p(left_caller);
		break;
	case 96:
		stage_2_after_boss_4p();
		break;
	case 98:
		stage_2_closing_scene_4p();
		break;
	case 100:
		stage_2_end_phase_4p(controls_port);
		break;
	case 102:
		stage_3_forest_setup_4p();
		break;
	case 104:
		stage_3_forest_title(controls_port);
		break;
	case 106:
		left_caller = stage_3_forest_begin_4p(controls_port, left_caller);
		break;
	case 108:
		stage_3_forest_opening();
		break;
	case 110:
		left_caller = stage_3_forest_play_4p(left_caller);
		break;
	case 112:
		left_caller = stage_3_forest_cleared_4p(left_caller);
		break;
	case 114:
		stage_3_forest_over_4p();
		break;
	case 116:
		left_caller = stage_3_forest_exit_4p(left_caller);
		break;
	case 118:
		left_caller = stage_3_forest_end_phase_4p();
		break;
	case 120:
		stage_3_cemetery_setup_4p();
		break;
	case 122:
		left_caller = stage_3_cemetery_begin_4p(controls_port, left_caller);
		break;
	case 124:
		stage_3_cemetery_opening();
		break;
	case 126:
		left_caller = stage_3_cemetery_play_4p(left_caller);
		break;
	}
	if (left_caller != 0u)
		return;
	award_enemy_points_4p();
	in_attract = 0u;
}

/* The game mode's frame: the random number, the gauges shown, the players counted, the game's phase by
   mode_phase, the points of the beaten enemies; in_attract cleared */
void game_mode_frame_2p(void)
{
	uint8_t a = 0, b = 0;
	uint16_t u = 0, x = 0;
	uint32_t left_caller = 0;
	uint8_t t1 = 0;

	next_random();
	gauges_shown = 1u;
	window_bank = 0x20u;
	set_lines(window_bank);
	gauges_count_delays_2p();
	x = character_seats_ADDRESS;
	character_seats(0) = 0xFFu;
	character_seats(1) = 0xFFu;
	character_seats(2) = 0xFFu;
	character_seats(3) = 0xFFu;
	u = seat_characters_ADDRESS;
	a = 0u;
	do
	{
		t1 = seat_characters((uint16_t)(int8_t)a);
		b = t1;
		if ((int8_t)t1 >= 0)
			character_seats((uint16_t)(int8_t)b) = a;
		a++;
	} while (a != 2u);
	count_players_in_game();
	left_caller = 0u;
	switch ((int8_t)(uint8_t)((uint32_t)mode_phase << 1))
	{
	case 0:
		left_caller = game_start_phase_2p(u);
		break;
	case 2:
		left_caller = game_run_step_2p(u);
		break;
	case 4:
	case 10:
		game_continue_phase_2p();
		break;
	case 6:
		left_caller = game_over_phase_4p(u, left_caller);
		break;
	case 8:
		left_caller = name_entry_phase_4p(u, left_caller);
		break;
	case 12:
		game_start_clear_2p();
		break;
	case 14:
		game_start_palettes(u);
		break;
	case 16:
		left_caller = step_portraits_2p(u);
		break;
	case 18:
		left_caller = step_story_1_2p(u);
		break;
	case 20:
		left_caller = step_stage_1_2p(u);
		break;
	case 22:
		left_caller = step_bonus_1_2p(u);
		break;
	case 24:
		left_caller = step_stage_2_2p(u);
		break;
	case 26:
		step_story_2();
		break;
	case 28:
		left_caller = step_stage_3_forest_2p(u);
		break;
	case 30:
		left_caller = step_stage_3_cemetery_2p(u);
		break;
	case 32:
		left_caller = step_stage_4_2p(u);
		break;
	case 34:
		left_caller = step_stage_5_2p(u);
		break;
	case 36:
		step_story_3();
		break;
	case 38:
		left_caller = step_stage_6_2p(u);
		break;
	case 40:
		left_caller = step_bonus_2_2p(u);
		break;
	case 42:
		left_caller = step_stage_7_2p(u);
		break;
	case 44:
		step_story_4();
		break;
	case 46:
		left_caller = step_stage_8_2p(u);
		break;
	case 48:
		left_caller = step_ending_4p(u);
		break;
	case 50:
		portraits_start_2p(u);
		break;
	case 52:
		portraits_run_2p(u);
		break;
	case 54:
		portraits_wait_2p(u);
		break;
	case 56:
		story_1_start();
		break;
	case 58:
		story_1_wait_layers();
		break;
	case 60:
		story_1_run_2p(u);
		break;
	case 62:
		stage_1_setup_2p();
		break;
	case 64:
		stage_1_title(u);
		break;
	case 66:
		left_caller = stage_1_begin_4p(u, left_caller);
		break;
	case 68:
		stage_1_opening();
		break;
	case 70:
		left_caller = stage_1_play_4p(left_caller);
		break;
	case 72:
		stage_1_over();
		break;
	case 74:
		left_caller = stage_1_exit_4p(left_caller);
		break;
	case 76:
		left_caller = stage_1_end_phase_2p(u, left_caller);
		break;
	case 78:
		bonus_1_setup();
		break;
	case 80:
		bonus_1_draw();
		break;
	case 82:
		bonus_1_intro_phase_2p();
		break;
	case 84:
		bonus_1_run_2p();
		break;
	case 86:
		bonus_1_end_phase();
		break;
	case 88:
		stage_2_setup_2p();
		break;
	case 90:
		stage_2_title(u);
		break;
	case 92:
		left_caller = stage_2_begin_2p(u, left_caller);
		break;
	case 94:
		stage_2_opening();
		break;
	case 96:
		left_caller = stage_2_play_4p(left_caller);
		break;
	case 98:
		stage_2_after_boss_4p();
		break;
	case 100:
		stage_2_closing_scene_2p();
		break;
	case 102:
		stage_2_end_phase_4p(u);
		break;
	case 104:
		stage_3_forest_setup_2p();
		break;
	case 106:
		stage_3_forest_title(u);
		break;
	case 108:
		left_caller = stage_3_forest_begin_2p(u, left_caller);
		break;
	case 110:
		stage_3_forest_opening();
		break;
	case 112:
		left_caller = stage_3_forest_play_4p(left_caller);
		break;
	case 114:
		left_caller = stage_3_forest_cleared_2p(left_caller);
		break;
	case 116:
		stage_3_forest_over_2p();
		break;
	case 118:
		left_caller = stage_3_forest_exit_2p(left_caller);
		break;
	case 120:
		left_caller = stage_3_forest_end_phase_2p();
		break;
	case 122:
		stage_3_cemetery_setup_2p();
		break;
	case 124:
		left_caller = stage_3_cemetery_begin_4p(u, left_caller);
		break;
	case 126:
		stage_3_cemetery_opening();
		break;
	}
	if (left_caller != 0u)
		return;
	award_enemy_points_2p();
	in_attract = 0u;
}

/* The game mode's frame: the random number, the gauges shown, the players counted, the game's phase by
   mode_phase, the points of the beaten enemies; in_attract cleared */
void game_mode_frame_2pj(void)
{
	uint8_t a = 0, b = 0;
	uint16_t u = 0, x = 0;
	uint8_t t1 = 0;

	next_random();
	gauges_shown = 1u;
	window_bank = 0x20u;
	set_lines(window_bank);
	gauges_count_delays_2p();
	x = character_seats_ADDRESS;
	character_seats(0) = 0xFFu;
	character_seats(1) = 0xFFu;
	character_seats(2) = 0xFFu;
	character_seats(3) = 0xFFu;
	u = seat_characters_ADDRESS;
	a = 0u;
	do
	{
		t1 = seat_characters((uint16_t)(int8_t)a);
		b = t1;
		if ((int8_t)t1 >= 0)
			character_seats((uint16_t)(int8_t)b) = a;
		a++;
	} while (a != 2u);
	count_players_in_game();
	switch ((int8_t)(uint8_t)((uint32_t)mode_phase << 1))
	{
	case 0:
		game_start_phase_2pj(u);
		break;
	case 2:
		game_run_step_2pj(u);
		break;
	case 4:
	case 10:
		game_continue_phase_2p();
		break;
	case 6:
		game_over_phase_2pj(u);
		break;
	case 8:
		name_entry_phase_2pj(u);
		break;
	case 12:
		game_start_clear_2pj();
		break;
	case 14:
		game_start_palettes(u);
		break;
	case 16:
		step_portraits_2pj(u);
		break;
	case 18:
		step_story_1_2pj(u);
		break;
	case 20:
		step_stage_1_2pj(u);
		break;
	case 22:
		step_bonus_1_2pj(u);
		break;
	case 24:
		step_stage_2_2pj(u);
		break;
	case 26:
		step_story_2();
		break;
	case 28:
		step_stage_3_forest_2pj(u);
		break;
	case 30:
		step_stage_3_cemetery_2pj(u);
		break;
	case 32:
		step_stage_4_2pj(u);
		break;
	case 34:
		step_stage_5_2pj(u);
		break;
	case 36:
		step_story_3();
		break;
	case 38:
		step_stage_6_2pj(u);
		break;
	case 40:
		step_bonus_2_2pj(u);
		break;
	case 42:
		step_stage_7_2pj(u);
		break;
	case 44:
		step_story_4();
		break;
	case 46:
		step_stage_8_2pj(u);
		break;
	case 48:
		step_ending_2pj(u);
		break;
	case 50:
		portraits_start_2p(u);
		break;
	case 52:
		portraits_run_2p(u);
		break;
	case 54:
		portraits_wait_2p(u);
		break;
	case 56:
		story_1_start();
		break;
	case 58:
		story_1_wait_layers();
		break;
	case 60:
		story_1_run_2p(u);
		break;
	case 62:
		stage_1_setup_2p();
		break;
	case 64:
		stage_1_title(u);
		break;
	case 66:
		stage_1_begin_2pj(u);
		break;
	case 68:
		stage_1_opening();
		break;
	case 70:
		stage_1_play_2pj();
		break;
	case 72:
		stage_1_over();
		break;
	case 74:
		stage_1_exit_2pj();
		break;
	case 76:
		stage_1_end_phase_2pj(u);
		break;
	case 78:
		bonus_1_setup();
		break;
	case 80:
		bonus_1_draw();
		break;
	case 82:
		bonus_1_intro_phase_2pj();
		break;
	case 84:
		bonus_1_run_2p();
		break;
	case 86:
		bonus_1_end_phase();
		break;
	case 88:
		stage_2_setup_2p();
		break;
	case 90:
		stage_2_title(u);
		break;
	case 92:
		stage_2_begin_2pj(u);
		break;
	case 94:
		stage_2_opening();
		break;
	case 96:
		stage_2_play_2pj();
		break;
	case 98:
		stage_2_after_boss_2pj();
		break;
	case 100:
		stage_2_closing_scene_2p();
		break;
	case 102:
		stage_2_end_phase_2pj(u);
		break;
	case 104:
		stage_3_forest_setup_2p();
		break;
	case 106:
		stage_3_forest_title(u);
		break;
	case 108:
		stage_3_forest_begin_2pj(u);
		break;
	case 110:
		stage_3_forest_opening();
		break;
	case 112:
		stage_3_forest_play_2pj();
		break;
	case 114:
		stage_3_forest_cleared_2pj();
		break;
	case 116:
		stage_3_forest_over_2p();
		break;
	case 118:
		stage_3_forest_exit_2pj();
		break;
	case 120:
		stage_3_forest_end_phase_2pj();
		break;
	case 122:
		stage_3_cemetery_setup_2p();
		break;
	case 124:
		stage_3_cemetery_begin_2pj(u);
		break;
	case 126:
		stage_3_cemetery_opening();
		break;
	}
	award_enemy_points_2p();
	in_attract = 0u;
}

/* The game's first phase, by game_step: the screen cleared, then the palettes */
uint32_t game_start_phase_4p(uint16_t controls_port)
{
	uint32_t left_caller = 0;

	for (;;)
	{
		gauges_shown = 0u;
		switch ((int8_t)(uint8_t)((uint32_t)game_step << 1))
		{
		case 0:
			left_caller = 0u;
			game_start_clear_4p();
			return left_caller;
		case 2:
			left_caller = 0u;
			game_start_palettes(controls_port);
			return left_caller;
		case 4:
			return step_portraits_4p(controls_port);
		case 6:
			return step_story_1_4p(controls_port);
		case 8:
			return step_stage_1_4p(controls_port);
		case 10:
			return step_bonus_1_4p(controls_port);
		case 12:
			return step_stage_2_4p(controls_port);
		case 14:
			left_caller = 0u;
			step_story_2();
			return left_caller;
		case 16:
			return step_stage_3_forest_4p(controls_port);
		case 18:
			return step_stage_3_cemetery_4p(controls_port);
		case 20:
			return step_stage_4_4p(controls_port);
		case 22:
			return step_stage_5_4p(controls_port);
		case 24:
			left_caller = 0u;
			step_story_3();
			return left_caller;
		case 26:
			return step_stage_6_4p(controls_port);
		case 28:
			return step_bonus_2_4p(controls_port);
		case 30:
			return step_stage_7_4p(controls_port);
		case 32:
			left_caller = 0u;
			step_story_4();
			return left_caller;
		case 34:
			return step_stage_8_4p(controls_port);
		case 36:
			return step_ending_4p(controls_port);
		case 38:
			left_caller = 0u;
			portraits_start_4p(controls_port);
			return left_caller;
		case 40:
			left_caller = 0u;
			portraits_run_4p(controls_port);
			return left_caller;
		case 42:
			left_caller = 0u;
			portraits_wait_4p(controls_port);
			return left_caller;
		case 44:
			left_caller = 0u;
			story_1_start();
			return left_caller;
		case 46:
			left_caller = 0u;
			story_1_wait_layers();
			return left_caller;
		case 48:
			left_caller = 0u;
			story_1_run_4p(controls_port);
			return left_caller;
		case 50:
			left_caller = 0u;
			stage_1_setup_4p();
			return left_caller;
		case 52:
			left_caller = 0u;
			stage_1_title(controls_port);
			return left_caller;
		case 54:
			left_caller = 0u;
			return stage_1_begin_4p(controls_port, left_caller);
		case 56:
			left_caller = 0u;
			stage_1_opening();
			return left_caller;
		case 58:
			left_caller = 0u;
			return stage_1_play_4p(left_caller);
		case 60:
			left_caller = 0u;
			stage_1_over();
			return left_caller;
		case 62:
			left_caller = 0u;
			return stage_1_exit_4p(left_caller);
		case 64:
			left_caller = 0u;
			return stage_1_end_phase_4p(controls_port, left_caller);
		case 66:
			left_caller = 0u;
			bonus_1_setup();
			return left_caller;
		case 68:
			left_caller = 0u;
			bonus_1_draw();
			return left_caller;
		case 70:
			left_caller = 0u;
			bonus_1_intro_phase_4p();
			return left_caller;
		case 72:
			left_caller = 0u;
			bonus_1_run_4p();
			return left_caller;
		case 74:
			left_caller = 0u;
			bonus_1_end_phase();
			return left_caller;
		case 76:
			left_caller = 0u;
			stage_2_setup_4p();
			return left_caller;
		case 78:
			left_caller = 0u;
			stage_2_title(controls_port);
			return left_caller;
		case 80:
			left_caller = 0u;
			return stage_2_begin_4p(controls_port, left_caller);
		case 82:
			left_caller = 0u;
			stage_2_opening();
			return left_caller;
		case 84:
			left_caller = 0u;
			return stage_2_play_4p(left_caller);
		case 86:
			left_caller = 0u;
			stage_2_after_boss_4p();
			return left_caller;
		case 88:
			left_caller = 0u;
			stage_2_closing_scene_4p();
			return left_caller;
		case 90:
			left_caller = 0u;
			stage_2_end_phase_4p(controls_port);
			return left_caller;
		case 92:
			left_caller = 0u;
			stage_3_forest_setup_4p();
			return left_caller;
		case 94:
			left_caller = 0u;
			stage_3_forest_title(controls_port);
			return left_caller;
		case 96:
			left_caller = 0u;
			return stage_3_forest_begin_4p(controls_port, left_caller);
		case 98:
			left_caller = 0u;
			stage_3_forest_opening();
			return left_caller;
		case 100:
			left_caller = 0u;
			return stage_3_forest_play_4p(left_caller);
		case 102:
			left_caller = 0u;
			return stage_3_forest_cleared_4p(left_caller);
		case 104:
			left_caller = 0u;
			stage_3_forest_over_4p();
			return left_caller;
		case 106:
			left_caller = 0u;
			return stage_3_forest_exit_4p(left_caller);
		case 108:
			return stage_3_forest_end_phase_4p();
		case 110:
			left_caller = 0u;
			stage_3_cemetery_setup_4p();
			return left_caller;
		case 112:
			left_caller = 0u;
			return stage_3_cemetery_begin_4p(controls_port, left_caller);
		case 114:
			left_caller = 0u;
			stage_3_cemetery_opening();
			return left_caller;
		case 116:
			left_caller = 0u;
			return stage_3_cemetery_play_4p(left_caller);
		case 118:
			left_caller = 0u;
			stage_3_cemetery_over();
			return left_caller;
		case 120:
			left_caller = 0u;
			return stage_3_cemetery_exit_4p(left_caller);
		case 122:
			left_caller = 0u;
			return stage_3_cemetery_end_phase_4p(controls_port, left_caller);
		case 124:
			left_caller = 0u;
			stage_4_setup_4p();
			return left_caller;
		case 126:
			break;
		case -10:
			continue;
		case -8:
			return game_run_step_4p(controls_port);
		case -6:
			left_caller = 0u;
			game_continue_phase_4p();
			return left_caller;
		case -4:
			left_caller = 0u;
			return game_over_phase_4p(controls_port, left_caller);
		case -2:
			left_caller = 0u;
			return name_entry_phase_4p(controls_port, left_caller);
		}
		break;
	}
	left_caller = 0u;
	stage_4_title(controls_port);
	return left_caller;
}

/* The game's first phase, by game_step: the screen cleared, then the palettes */
uint32_t game_start_phase_2p(uint16_t controls_port)
{
	uint32_t left_caller = 0;

	for (;;)
	{
		gauges_shown = 0u;
		switch ((int8_t)(uint8_t)((uint32_t)game_step << 1))
		{
		case 0:
			left_caller = 0u;
			game_start_clear_2p();
			return left_caller;
		case 2:
			left_caller = 0u;
			game_start_palettes(controls_port);
			return left_caller;
		case 4:
			return step_portraits_2p(controls_port);
		case 6:
			return step_story_1_2p(controls_port);
		case 8:
			return step_stage_1_2p(controls_port);
		case 10:
			return step_bonus_1_2p(controls_port);
		case 12:
			return step_stage_2_2p(controls_port);
		case 14:
			left_caller = 0u;
			step_story_2();
			return left_caller;
		case 16:
			return step_stage_3_forest_2p(controls_port);
		case 18:
			return step_stage_3_cemetery_2p(controls_port);
		case 20:
			return step_stage_4_2p(controls_port);
		case 22:
			return step_stage_5_2p(controls_port);
		case 24:
			left_caller = 0u;
			step_story_3();
			return left_caller;
		case 26:
			return step_stage_6_2p(controls_port);
		case 28:
			return step_bonus_2_2p(controls_port);
		case 30:
			return step_stage_7_2p(controls_port);
		case 32:
			left_caller = 0u;
			step_story_4();
			return left_caller;
		case 34:
			return step_stage_8_2p(controls_port);
		case 36:
			return step_ending_4p(controls_port);
		case 38:
			left_caller = 0u;
			portraits_start_2p(controls_port);
			return left_caller;
		case 40:
			left_caller = 0u;
			portraits_run_2p(controls_port);
			return left_caller;
		case 42:
			left_caller = 0u;
			portraits_wait_2p(controls_port);
			return left_caller;
		case 44:
			left_caller = 0u;
			story_1_start();
			return left_caller;
		case 46:
			left_caller = 0u;
			story_1_wait_layers();
			return left_caller;
		case 48:
			left_caller = 0u;
			story_1_run_2p(controls_port);
			return left_caller;
		case 50:
			left_caller = 0u;
			stage_1_setup_2p();
			return left_caller;
		case 52:
			left_caller = 0u;
			stage_1_title(controls_port);
			return left_caller;
		case 54:
			left_caller = 0u;
			return stage_1_begin_4p(controls_port, left_caller);
		case 56:
			left_caller = 0u;
			stage_1_opening();
			return left_caller;
		case 58:
			left_caller = 0u;
			return stage_1_play_4p(left_caller);
		case 60:
			left_caller = 0u;
			stage_1_over();
			return left_caller;
		case 62:
			left_caller = 0u;
			return stage_1_exit_4p(left_caller);
		case 64:
			left_caller = 0u;
			return stage_1_end_phase_2p(controls_port, left_caller);
		case 66:
			left_caller = 0u;
			bonus_1_setup();
			return left_caller;
		case 68:
			left_caller = 0u;
			bonus_1_draw();
			return left_caller;
		case 70:
			left_caller = 0u;
			bonus_1_intro_phase_2p();
			return left_caller;
		case 72:
			left_caller = 0u;
			bonus_1_run_2p();
			return left_caller;
		case 74:
			left_caller = 0u;
			bonus_1_end_phase();
			return left_caller;
		case 76:
			left_caller = 0u;
			stage_2_setup_2p();
			return left_caller;
		case 78:
			left_caller = 0u;
			stage_2_title(controls_port);
			return left_caller;
		case 80:
			left_caller = 0u;
			return stage_2_begin_2p(controls_port, left_caller);
		case 82:
			left_caller = 0u;
			stage_2_opening();
			return left_caller;
		case 84:
			left_caller = 0u;
			return stage_2_play_4p(left_caller);
		case 86:
			left_caller = 0u;
			stage_2_after_boss_4p();
			return left_caller;
		case 88:
			left_caller = 0u;
			stage_2_closing_scene_2p();
			return left_caller;
		case 90:
			left_caller = 0u;
			stage_2_end_phase_4p(controls_port);
			return left_caller;
		case 92:
			left_caller = 0u;
			stage_3_forest_setup_2p();
			return left_caller;
		case 94:
			left_caller = 0u;
			stage_3_forest_title(controls_port);
			return left_caller;
		case 96:
			left_caller = 0u;
			return stage_3_forest_begin_2p(controls_port, left_caller);
		case 98:
			left_caller = 0u;
			stage_3_forest_opening();
			return left_caller;
		case 100:
			left_caller = 0u;
			return stage_3_forest_play_4p(left_caller);
		case 102:
			left_caller = 0u;
			return stage_3_forest_cleared_2p(left_caller);
		case 104:
			left_caller = 0u;
			stage_3_forest_over_2p();
			return left_caller;
		case 106:
			left_caller = 0u;
			return stage_3_forest_exit_2p(left_caller);
		case 108:
			return stage_3_forest_end_phase_2p();
		case 110:
			left_caller = 0u;
			stage_3_cemetery_setup_2p();
			return left_caller;
		case 112:
			left_caller = 0u;
			return stage_3_cemetery_begin_4p(controls_port, left_caller);
		case 114:
			left_caller = 0u;
			stage_3_cemetery_opening();
			return left_caller;
		case 116:
			left_caller = 0u;
			return stage_3_cemetery_play_4p(left_caller);
		case 118:
			left_caller = 0u;
			stage_3_cemetery_over();
			return left_caller;
		case 120:
			left_caller = 0u;
			return stage_3_cemetery_exit_4p(left_caller);
		case 122:
			left_caller = 0u;
			return stage_3_cemetery_end_phase_2p(controls_port, left_caller);
		case 124:
			left_caller = 0u;
			stage_4_setup_2p();
			return left_caller;
		case 126:
			break;
		case -12:
			continue;
		case -10:
			return game_run_step_2p(controls_port);
		case -8:
		case -2:
			left_caller = 0u;
			game_continue_phase_2p();
			return left_caller;
		case -6:
			left_caller = 0u;
			return game_over_phase_4p(controls_port, left_caller);
		case -4:
			left_caller = 0u;
			return name_entry_phase_4p(controls_port, left_caller);
		}
		break;
	}
	left_caller = 0u;
	stage_4_title(controls_port);
	return left_caller;
}

/* The game's first phase, by game_step: the screen cleared, then the palettes */
void game_start_phase_2pj(uint16_t controls_port)
{
	for (;;)
	{
		gauges_shown = 0u;
		switch ((int8_t)(uint8_t)((uint32_t)game_step << 1))
		{
		case 0:
			game_start_clear_2pj();
			return;
		case 2:
			game_start_palettes(controls_port);
			return;
		case 4:
			step_portraits_2pj(controls_port);
			return;
		case 6:
			step_story_1_2pj(controls_port);
			return;
		case 8:
			step_stage_1_2pj(controls_port);
			return;
		case 10:
			step_bonus_1_2pj(controls_port);
			return;
		case 12:
			step_stage_2_2pj(controls_port);
			return;
		case 14:
			step_story_2();
			return;
		case 16:
			step_stage_3_forest_2pj(controls_port);
			return;
		case 18:
			step_stage_3_cemetery_2pj(controls_port);
			return;
		case 20:
			step_stage_4_2pj(controls_port);
			return;
		case 22:
			step_stage_5_2pj(controls_port);
			return;
		case 24:
			step_story_3();
			return;
		case 26:
			step_stage_6_2pj(controls_port);
			return;
		case 28:
			step_bonus_2_2pj(controls_port);
			return;
		case 30:
			step_stage_7_2pj(controls_port);
			return;
		case 32:
			step_story_4();
			return;
		case 34:
			step_stage_8_2pj(controls_port);
			return;
		case 36:
			step_ending_2pj(controls_port);
			return;
		case 38:
			portraits_start_2p(controls_port);
			return;
		case 40:
			portraits_run_2p(controls_port);
			return;
		case 42:
			portraits_wait_2p(controls_port);
			return;
		case 44:
			story_1_start();
			return;
		case 46:
			story_1_wait_layers();
			return;
		case 48:
			story_1_run_2p(controls_port);
			return;
		case 50:
			stage_1_setup_2p();
			return;
		case 52:
			stage_1_title(controls_port);
			return;
		case 54:
			stage_1_begin_2pj(controls_port);
			return;
		case 56:
			stage_1_opening();
			return;
		case 58:
			stage_1_play_2pj();
			return;
		case 60:
			stage_1_over();
			return;
		case 62:
			stage_1_exit_2pj();
			return;
		case 64:
			stage_1_end_phase_2pj(controls_port);
			return;
		case 66:
			bonus_1_setup();
			return;
		case 68:
			bonus_1_draw();
			return;
		case 70:
			bonus_1_intro_phase_2pj();
			return;
		case 72:
			bonus_1_run_2p();
			return;
		case 74:
			bonus_1_end_phase();
			return;
		case 76:
			stage_2_setup_2p();
			return;
		case 78:
			stage_2_title(controls_port);
			return;
		case 80:
			stage_2_begin_2pj(controls_port);
			return;
		case 82:
			stage_2_opening();
			return;
		case 84:
			stage_2_play_2pj();
			return;
		case 86:
			stage_2_after_boss_2pj();
			return;
		case 88:
			stage_2_closing_scene_2p();
			return;
		case 90:
			stage_2_end_phase_2pj(controls_port);
			return;
		case 92:
			stage_3_forest_setup_2p();
			return;
		case 94:
			stage_3_forest_title(controls_port);
			return;
		case 96:
			stage_3_forest_begin_2pj(controls_port);
			return;
		case 98:
			stage_3_forest_opening();
			return;
		case 100:
			stage_3_forest_play_2pj();
			return;
		case 102:
			stage_3_forest_cleared_2pj();
			return;
		case 104:
			stage_3_forest_over_2p();
			return;
		case 106:
			stage_3_forest_exit_2pj();
			return;
		case 108:
			stage_3_forest_end_phase_2pj();
			return;
		case 110:
			stage_3_cemetery_setup_2p();
			return;
		case 112:
			stage_3_cemetery_begin_2pj(controls_port);
			return;
		case 114:
			stage_3_cemetery_opening();
			return;
		case 116:
			stage_3_cemetery_play_2pj();
			return;
		case 118:
			stage_3_cemetery_over();
			return;
		case 120:
			stage_3_cemetery_exit_2pj();
			return;
		case 122:
			stage_3_cemetery_end_phase_2pj(controls_port);
			return;
		case 124:
			stage_4_setup_2p();
			return;
		case 126:
			break;
		case -12:
			continue;
		case -10:
			game_run_step_2pj(controls_port);
			return;
		case -8:
		case -2:
			game_continue_phase_2p();
			return;
		case -6:
			game_over_phase_2pj(controls_port);
			return;
		case -4:
			name_entry_phase_2pj(controls_port);
			return;
		}
		break;
	}
	stage_4_title(controls_port);
}

/* Clears the sprites, the scores and the sound and queues the tile layers' clear as a game starts */
void game_start_clear_4p(void)
{
	uint16_t command = 0, job = 0;
	uint8_t old_scroll_control = 0;

	if (layer_clear_pending != 0u)
		return;
	old_scroll_control = io_read8(tile_chip_scroll_control);
	io_write8(tile_chip_scroll_control, 0u);
	job = 0u;
	queue_job(job);
	clear_sprites();
	reset_for_game();
	command = 0u;
	queue_sound_always_4p(command);
	game_step++;
}

/* Clears the sprites, the scores and the sound and queues the tile layers' clear as a game starts */
void game_start_clear_2p(void)
{
	uint16_t command = 0, job = 0;
	uint8_t old_scroll_control = 0;

	if (layer_clear_pending != 0u)
		return;
	old_scroll_control = io_read8(tile_chip_scroll_control);
	io_write8(tile_chip_scroll_control, 0u);
	job = 0u;
	queue_job(job);
	clear_sprites();
	reset_for_game_from_dark();
	command = 0u;
	queue_sound_always_4p(command);
	game_step++;
}

/* Clears the sprites, the scores and the sound and queues the tile layers' clear as a game starts */
void game_start_clear_2pj(void)
{
	uint32_t zero = 0, negative = 0, overflow = 0, carry = 0;
	uint16_t command = 0, job = 0;
	uint8_t old_scroll_control = 0;

	if (layer_clear_pending != 0u)
		return;
	old_scroll_control = io_read8(tile_chip_scroll_control);
	io_write8(tile_chip_scroll_control, 0u);
	job = 0u;
	queue_job(job);
	clear_sprites();
	reset_for_game_from_dark();
	command = 0u;
	queue_sound_always_2pj(command, &zero, &negative, &overflow, &carry);
	game_step++;
}

/* Once the layers are clear, sets the background colour and the palettes and moves the game on to its
   steps, from the portraits */
void game_start_palettes(uint16_t palette_job)
{
	uint16_t request = 0;

	if (layer_clear_pending != 0u)
		return;
	palette_request_kind = 3u;
	request = 0u;
	palette_job = palette_request(palette_job, request);
	palette_request_kind = 1u;
	request = 0xF00u;
	palette_request(palette_job, request);
	mode_phase++;
	game_step = 0u;
	step_phase = 0u;
	step_subphase = 0u;
	step_countdown = 0u;
}

/* Runs the game's step, by game_step: the portraits, the stories, the stages, the bonus stages and the
   ending */
uint32_t game_run_step_4p(uint16_t controls_port)
{
	uint32_t left_caller = 0;

	for (;;)
	{
		switch ((int8_t)(uint8_t)((uint32_t)game_step << 1))
		{
		case 0:
			return step_portraits_4p(controls_port);
		case 2:
			return step_story_1_4p(controls_port);
		case 4:
			return step_stage_1_4p(controls_port);
		case 6:
			return step_bonus_1_4p(controls_port);
		case 8:
			return step_stage_2_4p(controls_port);
		case 10:
			left_caller = 0u;
			step_story_2();
			return left_caller;
		case 12:
			return step_stage_3_forest_4p(controls_port);
		case 14:
			return step_stage_3_cemetery_4p(controls_port);
		case 16:
			return step_stage_4_4p(controls_port);
		case 18:
			return step_stage_5_4p(controls_port);
		case 20:
			left_caller = 0u;
			step_story_3();
			return left_caller;
		case 22:
			return step_stage_6_4p(controls_port);
		case 24:
			return step_bonus_2_4p(controls_port);
		case 26:
			return step_stage_7_4p(controls_port);
		case 28:
			left_caller = 0u;
			step_story_4();
			return left_caller;
		case 30:
			return step_stage_8_4p(controls_port);
		case 32:
			return step_ending_4p(controls_port);
		case 34:
			left_caller = 0u;
			portraits_start_4p(controls_port);
			return left_caller;
		case 36:
			left_caller = 0u;
			portraits_run_4p(controls_port);
			return left_caller;
		case 38:
			left_caller = 0u;
			portraits_wait_4p(controls_port);
			return left_caller;
		case 40:
			left_caller = 0u;
			story_1_start();
			return left_caller;
		case 42:
			left_caller = 0u;
			story_1_wait_layers();
			return left_caller;
		case 44:
			left_caller = 0u;
			story_1_run_4p(controls_port);
			return left_caller;
		case 46:
			left_caller = 0u;
			stage_1_setup_4p();
			return left_caller;
		case 48:
			left_caller = 0u;
			stage_1_title(controls_port);
			return left_caller;
		case 50:
			left_caller = 0u;
			return stage_1_begin_4p(controls_port, left_caller);
		case 52:
			left_caller = 0u;
			stage_1_opening();
			return left_caller;
		case 54:
			left_caller = 0u;
			return stage_1_play_4p(left_caller);
		case 56:
			left_caller = 0u;
			stage_1_over();
			return left_caller;
		case 58:
			left_caller = 0u;
			return stage_1_exit_4p(left_caller);
		case 60:
			left_caller = 0u;
			return stage_1_end_phase_4p(controls_port, left_caller);
		case 62:
			left_caller = 0u;
			bonus_1_setup();
			return left_caller;
		case 64:
			left_caller = 0u;
			bonus_1_draw();
			return left_caller;
		case 66:
			left_caller = 0u;
			bonus_1_intro_phase_4p();
			return left_caller;
		case 68:
			left_caller = 0u;
			bonus_1_run_4p();
			return left_caller;
		case 70:
			left_caller = 0u;
			bonus_1_end_phase();
			return left_caller;
		case 72:
			left_caller = 0u;
			stage_2_setup_4p();
			return left_caller;
		case 74:
			left_caller = 0u;
			stage_2_title(controls_port);
			return left_caller;
		case 76:
			left_caller = 0u;
			return stage_2_begin_4p(controls_port, left_caller);
		case 78:
			left_caller = 0u;
			stage_2_opening();
			return left_caller;
		case 80:
			left_caller = 0u;
			return stage_2_play_4p(left_caller);
		case 82:
			left_caller = 0u;
			stage_2_after_boss_4p();
			return left_caller;
		case 84:
			left_caller = 0u;
			stage_2_closing_scene_4p();
			return left_caller;
		case 86:
			left_caller = 0u;
			stage_2_end_phase_4p(controls_port);
			return left_caller;
		case 88:
			left_caller = 0u;
			stage_3_forest_setup_4p();
			return left_caller;
		case 90:
			left_caller = 0u;
			stage_3_forest_title(controls_port);
			return left_caller;
		case 92:
			left_caller = 0u;
			return stage_3_forest_begin_4p(controls_port, left_caller);
		case 94:
			left_caller = 0u;
			stage_3_forest_opening();
			return left_caller;
		case 96:
			left_caller = 0u;
			return stage_3_forest_play_4p(left_caller);
		case 98:
			left_caller = 0u;
			return stage_3_forest_cleared_4p(left_caller);
		case 100:
			left_caller = 0u;
			stage_3_forest_over_4p();
			return left_caller;
		case 102:
			left_caller = 0u;
			return stage_3_forest_exit_4p(left_caller);
		case 104:
			return stage_3_forest_end_phase_4p();
		case 106:
			left_caller = 0u;
			stage_3_cemetery_setup_4p();
			return left_caller;
		case 108:
			left_caller = 0u;
			return stage_3_cemetery_begin_4p(controls_port, left_caller);
		case 110:
			left_caller = 0u;
			stage_3_cemetery_opening();
			return left_caller;
		case 112:
			left_caller = 0u;
			return stage_3_cemetery_play_4p(left_caller);
		case 114:
			left_caller = 0u;
			stage_3_cemetery_over();
			return left_caller;
		case 116:
			left_caller = 0u;
			return stage_3_cemetery_exit_4p(left_caller);
		case 118:
			left_caller = 0u;
			return stage_3_cemetery_end_phase_4p(controls_port, left_caller);
		case 120:
			left_caller = 0u;
			stage_4_setup_4p();
			return left_caller;
		case 122:
			left_caller = 0u;
			stage_4_title(controls_port);
			return left_caller;
		case 124:
			left_caller = 0u;
			return stage_4_begin_4p(controls_port, left_caller);
		case 126:
			break;
		case -14:
			return game_start_phase_4p(controls_port);
		case -12:
			continue;
		case -10:
			left_caller = 0u;
			game_continue_phase_4p();
			return left_caller;
		case -8:
			left_caller = 0u;
			return game_over_phase_4p(controls_port, left_caller);
		case -6:
			left_caller = 0u;
			return name_entry_phase_4p(controls_port, left_caller);
		case -4:
			left_caller = 0u;
			game_start_clear_4p();
			return left_caller;
		case -2:
			left_caller = 0u;
			game_start_palettes(controls_port);
			return left_caller;
		}
		break;
	}
	left_caller = 0u;
	stage_4_opening();
	return left_caller;
}

/* Runs the game's step, by game_step: the portraits, the stories, the stages, the bonus stages and the
   ending */
uint32_t game_run_step_2p(uint16_t controls_port)
{
	uint32_t left_caller = 0;

	for (;;)
	{
		switch ((int8_t)(uint8_t)((uint32_t)game_step << 1))
		{
		case 0:
			return step_portraits_2p(controls_port);
		case 2:
			return step_story_1_2p(controls_port);
		case 4:
			return step_stage_1_2p(controls_port);
		case 6:
			return step_bonus_1_2p(controls_port);
		case 8:
			return step_stage_2_2p(controls_port);
		case 10:
			left_caller = 0u;
			step_story_2();
			return left_caller;
		case 12:
			return step_stage_3_forest_2p(controls_port);
		case 14:
			return step_stage_3_cemetery_2p(controls_port);
		case 16:
			return step_stage_4_2p(controls_port);
		case 18:
			return step_stage_5_2p(controls_port);
		case 20:
			left_caller = 0u;
			step_story_3();
			return left_caller;
		case 22:
			return step_stage_6_2p(controls_port);
		case 24:
			return step_bonus_2_2p(controls_port);
		case 26:
			return step_stage_7_2p(controls_port);
		case 28:
			left_caller = 0u;
			step_story_4();
			return left_caller;
		case 30:
			return step_stage_8_2p(controls_port);
		case 32:
			return step_ending_4p(controls_port);
		case 34:
			left_caller = 0u;
			portraits_start_2p(controls_port);
			return left_caller;
		case 36:
			left_caller = 0u;
			portraits_run_2p(controls_port);
			return left_caller;
		case 38:
			left_caller = 0u;
			portraits_wait_2p(controls_port);
			return left_caller;
		case 40:
			left_caller = 0u;
			story_1_start();
			return left_caller;
		case 42:
			left_caller = 0u;
			story_1_wait_layers();
			return left_caller;
		case 44:
			left_caller = 0u;
			story_1_run_2p(controls_port);
			return left_caller;
		case 46:
			left_caller = 0u;
			stage_1_setup_2p();
			return left_caller;
		case 48:
			left_caller = 0u;
			stage_1_title(controls_port);
			return left_caller;
		case 50:
			left_caller = 0u;
			return stage_1_begin_4p(controls_port, left_caller);
		case 52:
			left_caller = 0u;
			stage_1_opening();
			return left_caller;
		case 54:
			left_caller = 0u;
			return stage_1_play_4p(left_caller);
		case 56:
			left_caller = 0u;
			stage_1_over();
			return left_caller;
		case 58:
			left_caller = 0u;
			return stage_1_exit_4p(left_caller);
		case 60:
			left_caller = 0u;
			return stage_1_end_phase_2p(controls_port, left_caller);
		case 62:
			left_caller = 0u;
			bonus_1_setup();
			return left_caller;
		case 64:
			left_caller = 0u;
			bonus_1_draw();
			return left_caller;
		case 66:
			left_caller = 0u;
			bonus_1_intro_phase_2p();
			return left_caller;
		case 68:
			left_caller = 0u;
			bonus_1_run_2p();
			return left_caller;
		case 70:
			left_caller = 0u;
			bonus_1_end_phase();
			return left_caller;
		case 72:
			left_caller = 0u;
			stage_2_setup_2p();
			return left_caller;
		case 74:
			left_caller = 0u;
			stage_2_title(controls_port);
			return left_caller;
		case 76:
			left_caller = 0u;
			return stage_2_begin_2p(controls_port, left_caller);
		case 78:
			left_caller = 0u;
			stage_2_opening();
			return left_caller;
		case 80:
			left_caller = 0u;
			return stage_2_play_4p(left_caller);
		case 82:
			left_caller = 0u;
			stage_2_after_boss_4p();
			return left_caller;
		case 84:
			left_caller = 0u;
			stage_2_closing_scene_2p();
			return left_caller;
		case 86:
			left_caller = 0u;
			stage_2_end_phase_4p(controls_port);
			return left_caller;
		case 88:
			left_caller = 0u;
			stage_3_forest_setup_2p();
			return left_caller;
		case 90:
			left_caller = 0u;
			stage_3_forest_title(controls_port);
			return left_caller;
		case 92:
			left_caller = 0u;
			return stage_3_forest_begin_2p(controls_port, left_caller);
		case 94:
			left_caller = 0u;
			stage_3_forest_opening();
			return left_caller;
		case 96:
			left_caller = 0u;
			return stage_3_forest_play_4p(left_caller);
		case 98:
			left_caller = 0u;
			return stage_3_forest_cleared_2p(left_caller);
		case 100:
			left_caller = 0u;
			stage_3_forest_over_2p();
			return left_caller;
		case 102:
			left_caller = 0u;
			return stage_3_forest_exit_2p(left_caller);
		case 104:
			return stage_3_forest_end_phase_2p();
		case 106:
			left_caller = 0u;
			stage_3_cemetery_setup_2p();
			return left_caller;
		case 108:
			left_caller = 0u;
			return stage_3_cemetery_begin_4p(controls_port, left_caller);
		case 110:
			left_caller = 0u;
			stage_3_cemetery_opening();
			return left_caller;
		case 112:
			left_caller = 0u;
			return stage_3_cemetery_play_4p(left_caller);
		case 114:
			left_caller = 0u;
			stage_3_cemetery_over();
			return left_caller;
		case 116:
			left_caller = 0u;
			return stage_3_cemetery_exit_4p(left_caller);
		case 118:
			left_caller = 0u;
			return stage_3_cemetery_end_phase_2p(controls_port, left_caller);
		case 120:
			left_caller = 0u;
			stage_4_setup_2p();
			return left_caller;
		case 122:
			left_caller = 0u;
			stage_4_title(controls_port);
			return left_caller;
		case 124:
			left_caller = 0u;
			return stage_4_begin_2p(controls_port, left_caller);
		case 126:
			break;
		case -16:
			return game_start_phase_2p(controls_port);
		case -14:
			continue;
		case -12:
		case -6:
			left_caller = 0u;
			game_continue_phase_2p();
			return left_caller;
		case -10:
			left_caller = 0u;
			return game_over_phase_4p(controls_port, left_caller);
		case -8:
			left_caller = 0u;
			return name_entry_phase_4p(controls_port, left_caller);
		case -4:
			left_caller = 0u;
			game_start_clear_2p();
			return left_caller;
		case -2:
			left_caller = 0u;
			game_start_palettes(controls_port);
			return left_caller;
		}
		break;
	}
	left_caller = 0u;
	stage_4_opening();
	return left_caller;
}

/* Runs the game's step, by game_step: the portraits, the stories, the stages, the bonus stages and the
   ending */
void game_run_step_2pj(uint16_t controls_port)
{
	for (;;)
	{
		switch ((int8_t)(uint8_t)((uint32_t)game_step << 1))
		{
		case 0:
			step_portraits_2pj(controls_port);
			return;
		case 2:
			step_story_1_2pj(controls_port);
			return;
		case 4:
			step_stage_1_2pj(controls_port);
			return;
		case 6:
			step_bonus_1_2pj(controls_port);
			return;
		case 8:
			step_stage_2_2pj(controls_port);
			return;
		case 10:
			step_story_2();
			return;
		case 12:
			step_stage_3_forest_2pj(controls_port);
			return;
		case 14:
			step_stage_3_cemetery_2pj(controls_port);
			return;
		case 16:
			step_stage_4_2pj(controls_port);
			return;
		case 18:
			step_stage_5_2pj(controls_port);
			return;
		case 20:
			step_story_3();
			return;
		case 22:
			step_stage_6_2pj(controls_port);
			return;
		case 24:
			step_bonus_2_2pj(controls_port);
			return;
		case 26:
			step_stage_7_2pj(controls_port);
			return;
		case 28:
			step_story_4();
			return;
		case 30:
			step_stage_8_2pj(controls_port);
			return;
		case 32:
			step_ending_2pj(controls_port);
			return;
		case 34:
			portraits_start_2p(controls_port);
			return;
		case 36:
			portraits_run_2p(controls_port);
			return;
		case 38:
			portraits_wait_2p(controls_port);
			return;
		case 40:
			story_1_start();
			return;
		case 42:
			story_1_wait_layers();
			return;
		case 44:
			story_1_run_2p(controls_port);
			return;
		case 46:
			stage_1_setup_2p();
			return;
		case 48:
			stage_1_title(controls_port);
			return;
		case 50:
			stage_1_begin_2pj(controls_port);
			return;
		case 52:
			stage_1_opening();
			return;
		case 54:
			stage_1_play_2pj();
			return;
		case 56:
			stage_1_over();
			return;
		case 58:
			stage_1_exit_2pj();
			return;
		case 60:
			stage_1_end_phase_2pj(controls_port);
			return;
		case 62:
			bonus_1_setup();
			return;
		case 64:
			bonus_1_draw();
			return;
		case 66:
			bonus_1_intro_phase_2pj();
			return;
		case 68:
			bonus_1_run_2p();
			return;
		case 70:
			bonus_1_end_phase();
			return;
		case 72:
			stage_2_setup_2p();
			return;
		case 74:
			stage_2_title(controls_port);
			return;
		case 76:
			stage_2_begin_2pj(controls_port);
			return;
		case 78:
			stage_2_opening();
			return;
		case 80:
			stage_2_play_2pj();
			return;
		case 82:
			stage_2_after_boss_2pj();
			return;
		case 84:
			stage_2_closing_scene_2p();
			return;
		case 86:
			stage_2_end_phase_2pj(controls_port);
			return;
		case 88:
			stage_3_forest_setup_2p();
			return;
		case 90:
			stage_3_forest_title(controls_port);
			return;
		case 92:
			stage_3_forest_begin_2pj(controls_port);
			return;
		case 94:
			stage_3_forest_opening();
			return;
		case 96:
			stage_3_forest_play_2pj();
			return;
		case 98:
			stage_3_forest_cleared_2pj();
			return;
		case 100:
			stage_3_forest_over_2p();
			return;
		case 102:
			stage_3_forest_exit_2pj();
			return;
		case 104:
			stage_3_forest_end_phase_2pj();
			return;
		case 106:
			stage_3_cemetery_setup_2p();
			return;
		case 108:
			stage_3_cemetery_begin_2pj(controls_port);
			return;
		case 110:
			stage_3_cemetery_opening();
			return;
		case 112:
			stage_3_cemetery_play_2pj();
			return;
		case 114:
			stage_3_cemetery_over();
			return;
		case 116:
			stage_3_cemetery_exit_2pj();
			return;
		case 118:
			stage_3_cemetery_end_phase_2pj(controls_port);
			return;
		case 120:
			stage_4_setup_2p();
			return;
		case 122:
			stage_4_title(controls_port);
			return;
		case 124:
			stage_4_begin_2pj(controls_port);
			return;
		case 126:
			break;
		case -16:
			game_start_phase_2pj(controls_port);
			return;
		case -14:
			continue;
		case -12:
		case -6:
			game_continue_phase_2p();
			return;
		case -10:
			game_over_phase_2pj(controls_port);
			return;
		case -8:
			name_entry_phase_2pj(controls_port);
			return;
		case -4:
			game_start_clear_2pj();
			return;
		case -2:
			game_start_palettes(controls_port);
			return;
		}
		break;
	}
	stage_4_opening();
}

/* The game's end: back to the attract, or a new game from the first story for the players who joined
   meanwhile */
uint16_t end_game_4p(void)
{
	uint8_t players_left = 0;
	uint16_t health_address = 0, play_status = 0, request = 0, u = 0;
	uint8_t players_to_check = 0;

	mode_step = 0u;
	mode_phase = 0u;
	game_step = 0u;
	step_phase = 0u;
	step_subphase = 0u;
	step_countdown = 0u;
	players_going_on = 0u;
	play_status = marge_play_status_ADDRESS;
	health_address = 0x49D2u;
	players_left = 4u;
	do
	{
		if (BYTE_VARIABLE(play_status)->value == 2u)
		{
			BYTE_VARIABLE(health_address)->value = 0x28u;
			players_going_on++;
		}
		play_status++;
		health_address += 8u;
		players_to_check = players_left;
		players_left = players_to_check - 1u;
	} while (players_to_check != 1u);
	if (players_going_on != 0u)
	{
		u = reset_for_game();
		palette_request_kind = 1u;
		request = 0xF00u;
		u = palette_request_4p(u, request);
		game_mode = 2u;
		mode_phase = 1u;
		game_step = 1u;
		return u;
	}
	u = reset_for_play();
	game_mode = 1u;
	marge_state = 0u;
	homer_state = 0u;
	bart_state = 0u;
	lisa_state = 0u;
	return u;
}

/* The game's end: back to the attract, or a new game from the first story for the players who joined
   meanwhile */
uint16_t end_game_2p(void)
{
	uint8_t players_left = 0;
	uint16_t health_address = 0, play_status = 0, request = 0, u = 0;
	uint8_t stack = 0;
	uint8_t players_to_check = 0;
	uint16_t t1 = 0;

	mode_step = 0u;
	mode_phase = 0u;
	game_step = 0u;
	step_phase = 0u;
	step_subphase = 0u;
	step_countdown = 0u;
	players_going_on = 0u;
	play_status = marge_play_status_ADDRESS;
	health_address = seat_characters_ADDRESS;
	players_left = 2u;
	do
	{
		if (BYTE_VARIABLE(play_status)->value == 2u)
		{
			stack = players_left;
			t1 = BYTE_VARIABLE(health_address)->value * 8u;
			mem_write8(0x49D2u + t1, 0x28u);
			players_going_on++;
			players_left = stack;
		}
		play_status++;
		health_address++;
		players_to_check = players_left;
		players_left = players_to_check - 1u;
	} while (players_to_check != 1u);
	if (players_going_on != 0u)
	{
		u = reset_for_game_from_dark();
		palette_request_kind = 1u;
		request = 0xF00u;
		u = palette_request_2p(u, request);
		game_mode = 2u;
		mode_phase = 1u;
		game_step = 1u;
		return u;
	}
	u = reset_for_play();
	game_mode = 1u;
	marge_state = 0u;
	homer_state = 0u;
	bart_state = 0u;
	lisa_state = 0u;
	return u;
}

/* The game's end: back to the attract, or a new game from the first story for the players who joined
   meanwhile */
uint16_t end_game_2pj(void)
{
	uint8_t players_left = 0;
	uint16_t health_address = 0, play_status = 0, request = 0, u = 0;
	uint8_t players_to_check = 0;

	mode_step = 0u;
	mode_phase = 0u;
	game_step = 0u;
	step_phase = 0u;
	step_subphase = 0u;
	step_countdown = 0u;
	players_going_on = 0u;
	play_status = marge_play_status_ADDRESS;
	health_address = 0x49D2u;
	players_left = 4u;
	do
	{
		if (BYTE_VARIABLE(play_status)->value == 2u)
		{
			BYTE_VARIABLE(health_address)->value = 0x28u;
			players_going_on++;
		}
		play_status++;
		health_address += 8u;
		players_to_check = players_left;
		players_left = players_to_check - 1u;
	} while (players_to_check != 1u);
	if (players_going_on != 0u)
	{
		u = reset_for_game_from_dark();
		palette_request_kind = 1u;
		request = 0xF00u;
		u = palette_request_2pj(u, request);
		game_mode = 2u;
		mode_phase = 1u;
		game_step = 1u;
		return u;
	}
	u = reset_for_play();
	game_mode = 1u;
	marge_state = 0u;
	homer_state = 0u;
	bart_state = 0u;
	lisa_state = 0u;
	return u;
}

/* For each of the four player slots players_playing (4850) has not, asks for palette 4D + slot on layer
   2 (palette_request, 487E = 2) */
uint16_t request_absent_player_palettes(void)
{
	uint16_t palette_job = 0, request = 0;
	uint16_t t1 = 0;

	unk_48F0 = 0u;
	unk_48F1 = players_playing;
	do
	{
		if ((unk_48F1 & 1u) == 0u)
		{
			palette_request_kind = 2u;
			t1 = unk_48F0 + 0x4Du;
			request = t1;
			palette_job = palette_request_2p_2pj(palette_job, request);
		}
		unk_48F1 = unk_48F1 >> 1;
		unk_48F0++;
	} while (unk_48F0 != 4u);
	return update_players_2p();
}
