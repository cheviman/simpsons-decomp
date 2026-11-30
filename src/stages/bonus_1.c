/**
 *    Name:        stages/bonus_1.c
 *    Description: bonus stage 1
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-11-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Step 3, bonus stage 1, by step_phase, the gauges hidden */
uint32_t step_bonus_1_4p(uint16_t controls_port)
{
	uint32_t left_caller = 0;

	for (;;)
	{
		gauges_shown = 0u;
		switch ((int8_t)(uint8_t)((uint32_t)step_phase << 1))
		{
		case 0:
			left_caller = 0u;
			bonus_1_setup();
			return left_caller;
		case 2:
			left_caller = 0u;
			bonus_1_draw();
			return left_caller;
		case 4:
			left_caller = 0u;
			bonus_1_intro_phase_4p();
			return left_caller;
		case 6:
			left_caller = 0u;
			bonus_1_run_4p();
			return left_caller;
		case 8:
			left_caller = 0u;
			bonus_1_end_phase();
			return left_caller;
		case 10:
			left_caller = 0u;
			stage_2_setup_4p();
			return left_caller;
		case 12:
			left_caller = 0u;
			stage_2_title(controls_port);
			return left_caller;
		case 14:
			left_caller = 0u;
			return stage_2_begin_4p(controls_port, left_caller);
		case 16:
			left_caller = 0u;
			stage_2_opening();
			return left_caller;
		case 18:
			left_caller = 0u;
			return stage_2_play_4p(left_caller);
		case 20:
			left_caller = 0u;
			stage_2_after_boss_4p();
			return left_caller;
		case 22:
			left_caller = 0u;
			stage_2_closing_scene_4p();
			return left_caller;
		case 24:
			left_caller = 0u;
			stage_2_end_phase_4p(controls_port);
			return left_caller;
		case 26:
			left_caller = 0u;
			stage_3_forest_setup_4p();
			return left_caller;
		case 28:
			left_caller = 0u;
			stage_3_forest_title(controls_port);
			return left_caller;
		case 30:
			left_caller = 0u;
			return stage_3_forest_begin_4p(controls_port, left_caller);
		case 32:
			left_caller = 0u;
			stage_3_forest_opening();
			return left_caller;
		case 34:
			left_caller = 0u;
			return stage_3_forest_play_4p(left_caller);
		case 36:
			left_caller = 0u;
			return stage_3_forest_cleared_4p(left_caller);
		case 38:
			left_caller = 0u;
			stage_3_forest_over_4p();
			return left_caller;
		case 40:
			left_caller = 0u;
			return stage_3_forest_exit_4p(left_caller);
		case 42:
			return stage_3_forest_end_phase_4p();
		case 44:
			left_caller = 0u;
			stage_3_cemetery_setup_4p();
			return left_caller;
		case 46:
			left_caller = 0u;
			return stage_3_cemetery_begin_4p(controls_port, left_caller);
		case 48:
			left_caller = 0u;
			stage_3_cemetery_opening();
			return left_caller;
		case 50:
			left_caller = 0u;
			return stage_3_cemetery_play_4p(left_caller);
		case 52:
			left_caller = 0u;
			stage_3_cemetery_over();
			return left_caller;
		case 54:
			left_caller = 0u;
			return stage_3_cemetery_exit_4p(left_caller);
		case 56:
			left_caller = 0u;
			return stage_3_cemetery_end_phase_4p(controls_port, left_caller);
		case 58:
			left_caller = 0u;
			stage_4_setup_4p();
			return left_caller;
		case 60:
			left_caller = 0u;
			stage_4_title(controls_port);
			return left_caller;
		case 62:
			left_caller = 0u;
			return stage_4_begin_4p(controls_port, left_caller);
		case 64:
			left_caller = 0u;
			stage_4_opening();
			return left_caller;
		case 66:
			left_caller = 0u;
			return stage_4_play_4p(left_caller);
		case 68:
			left_caller = 0u;
			stage_4_over();
			return left_caller;
		case 70:
			left_caller = 0u;
			return stage_4_exit_4p(left_caller);
		case 72:
			left_caller = 0u;
			return stage_4_end_phase_4p(left_caller);
		case 74:
			left_caller = 0u;
			stage_5_setup_4p();
			return left_caller;
		case 76:
			left_caller = 0u;
			stage_5_title(controls_port);
			return left_caller;
		case 78:
			left_caller = 0u;
			return stage_5_begin_4p(controls_port, left_caller);
		case 80:
			left_caller = 0u;
			stage_5_opening();
			return left_caller;
		case 82:
			left_caller = 0u;
			return stage_5_play_4p(left_caller);
		case 84:
			left_caller = 0u;
			stage_5_over();
			return left_caller;
		case 86:
			left_caller = 0u;
			return stage_5_exit_4p(left_caller);
		case 88:
			left_caller = 0u;
			stage_5_closing_scene_4p(controls_port);
			return left_caller;
		case 90:
			left_caller = 0u;
			stage_5_end_phase_4p(controls_port);
			return left_caller;
		case 92:
			left_caller = 0u;
			stage_6_setup_4p();
			return left_caller;
		case 94:
			left_caller = 0u;
			stage_6_title(controls_port);
			return left_caller;
		case 96:
			left_caller = 0u;
			return stage_6_begin_4p(controls_port, left_caller);
		case 98:
			left_caller = 0u;
			stage_6_opening();
			return left_caller;
		case 100:
			left_caller = 0u;
			return stage_6_play_4p(left_caller);
		case 102:
			left_caller = 0u;
			stage_6_over();
			return left_caller;
		case 104:
			left_caller = 0u;
			return stage_6_exit_4p(left_caller);
		case 106:
			left_caller = 0u;
			stage_6_closing_scene_4p(controls_port);
			return left_caller;
		case 108:
			left_caller = 0u;
			stage_6_end_phase_4p(controls_port);
			return left_caller;
		case 110:
			left_caller = 0u;
			bonus_2_setup();
			return left_caller;
		case 112:
			left_caller = 0u;
			bonus_2_draw();
			return left_caller;
		case 114:
			left_caller = 0u;
			bonus_2_intro_phase_4p();
			return left_caller;
		case 116:
			left_caller = 0u;
			bonus_2_run_4p();
			return left_caller;
		case 118:
			left_caller = 0u;
			bonus_2_wait();
			return left_caller;
		case 120:
			left_caller = 0u;
			bonus_2_end_phase(controls_port);
			return left_caller;
		case 122:
			left_caller = 0u;
			stage_7_setup_4p();
			return left_caller;
		case 124:
			left_caller = 0u;
			stage_7_title(controls_port);
			return left_caller;
		case 126:
			break;
		case -76:
			return game_start_phase_4p(controls_port);
		case -74:
			return game_run_step_4p(controls_port);
		case -72:
			left_caller = 0u;
			game_continue_phase_4p();
			return left_caller;
		case -70:
			left_caller = 0u;
			return game_over_phase_4p(controls_port, left_caller);
		case -68:
			left_caller = 0u;
			return name_entry_phase_4p(controls_port, left_caller);
		case -66:
			left_caller = 0u;
			game_start_clear_4p();
			return left_caller;
		case -64:
			left_caller = 0u;
			game_start_palettes(controls_port);
			return left_caller;
		case -62:
			return step_portraits_4p(controls_port);
		case -60:
			return step_story_1_4p(controls_port);
		case -58:
			return step_stage_1_4p(controls_port);
		case -56:
			continue;
		case -54:
			return step_stage_2_4p(controls_port);
		case -52:
			left_caller = 0u;
			step_story_2();
			return left_caller;
		case -50:
			return step_stage_3_forest_4p(controls_port);
		case -48:
			return step_stage_3_cemetery_4p(controls_port);
		case -46:
			return step_stage_4_4p(controls_port);
		case -44:
			return step_stage_5_4p(controls_port);
		case -42:
			left_caller = 0u;
			step_story_3();
			return left_caller;
		case -40:
			return step_stage_6_4p(controls_port);
		case -38:
			return step_bonus_2_4p(controls_port);
		case -36:
			return step_stage_7_4p(controls_port);
		case -34:
			left_caller = 0u;
			step_story_4();
			return left_caller;
		case -32:
			return step_stage_8_4p(controls_port);
		case -30:
			return step_ending_4p(controls_port);
		case -28:
			left_caller = 0u;
			portraits_start_4p(controls_port);
			return left_caller;
		case -26:
			left_caller = 0u;
			portraits_run_4p(controls_port);
			return left_caller;
		case -24:
			left_caller = 0u;
			portraits_wait_4p(controls_port);
			return left_caller;
		case -22:
			left_caller = 0u;
			story_1_start();
			return left_caller;
		case -20:
			left_caller = 0u;
			story_1_wait_layers();
			return left_caller;
		case -18:
			left_caller = 0u;
			story_1_run_4p(controls_port);
			return left_caller;
		case -16:
			left_caller = 0u;
			stage_1_setup_4p();
			return left_caller;
		case -14:
			left_caller = 0u;
			stage_1_title(controls_port);
			return left_caller;
		case -12:
			left_caller = 0u;
			return stage_1_begin_4p(controls_port, left_caller);
		case -10:
			left_caller = 0u;
			stage_1_opening();
			return left_caller;
		case -8:
			left_caller = 0u;
			return stage_1_play_4p(left_caller);
		case -6:
			left_caller = 0u;
			stage_1_over();
			return left_caller;
		case -4:
			left_caller = 0u;
			return stage_1_exit_4p(left_caller);
		case -2:
			left_caller = 0u;
			return stage_1_end_phase_4p(controls_port, left_caller);
		}
		break;
	}
	left_caller = 0u;
	return stage_7_begin_4p(controls_port, left_caller);
}

/* Step 3, bonus stage 1, by step_phase, the gauges hidden */
uint32_t step_bonus_1_2p(uint16_t controls_port)
{
	uint32_t left_caller = 0;

	gauges_shown = 0u;
	switch ((int8_t)(uint8_t)((uint32_t)step_phase << 1))
	{
	case 0:
		left_caller = 0u;
		bonus_1_setup();
		return left_caller;
	case 2:
		left_caller = 0u;
		bonus_1_draw();
		return left_caller;
	case 4:
		left_caller = 0u;
		bonus_1_intro_phase_2p();
		return left_caller;
	case 6:
		left_caller = 0u;
		bonus_1_run_2p();
		return left_caller;
	case 8:
		left_caller = 0u;
		bonus_1_end_phase();
		return left_caller;
	case 10:
		left_caller = 0u;
		stage_2_setup_2p();
		return left_caller;
	case 12:
		left_caller = 0u;
		stage_2_title(controls_port);
		return left_caller;
	case 14:
		left_caller = 0u;
		return stage_2_begin_2p(controls_port, left_caller);
	case 16:
		left_caller = 0u;
		stage_2_opening();
		return left_caller;
	case 18:
		left_caller = 0u;
		return stage_2_play_4p(left_caller);
	case 20:
		left_caller = 0u;
		stage_2_after_boss_4p();
		return left_caller;
	case 22:
		left_caller = 0u;
		stage_2_closing_scene_2p();
		return left_caller;
	case 24:
		left_caller = 0u;
		stage_2_end_phase_4p(controls_port);
		return left_caller;
	case 26:
		left_caller = 0u;
		stage_3_forest_setup_2p();
		return left_caller;
	case 28:
		left_caller = 0u;
		stage_3_forest_title(controls_port);
		return left_caller;
	case 30:
		left_caller = 0u;
		return stage_3_forest_begin_2p(controls_port, left_caller);
	case 32:
		left_caller = 0u;
		stage_3_forest_opening();
		return left_caller;
	case 34:
		left_caller = 0u;
		return stage_3_forest_play_4p(left_caller);
	case 36:
		left_caller = 0u;
		return stage_3_forest_cleared_2p(left_caller);
	case 38:
		left_caller = 0u;
		stage_3_forest_over_2p();
		return left_caller;
	case 40:
		left_caller = 0u;
		return stage_3_forest_exit_2p(left_caller);
	case 42:
		return stage_3_forest_end_phase_2p();
	case 44:
		left_caller = 0u;
		stage_3_cemetery_setup_2p();
		return left_caller;
	case 46:
		left_caller = 0u;
		return stage_3_cemetery_begin_4p(controls_port, left_caller);
	case 48:
		left_caller = 0u;
		stage_3_cemetery_opening();
		return left_caller;
	case 50:
		left_caller = 0u;
		return stage_3_cemetery_play_4p(left_caller);
	case 52:
		left_caller = 0u;
		stage_3_cemetery_over();
		return left_caller;
	case 54:
		left_caller = 0u;
		return stage_3_cemetery_exit_4p(left_caller);
	case 56:
		left_caller = 0u;
		return stage_3_cemetery_end_phase_2p(controls_port, left_caller);
	case 58:
		left_caller = 0u;
		stage_4_setup_2p();
		return left_caller;
	case 60:
		left_caller = 0u;
		stage_4_title(controls_port);
		return left_caller;
	case 62:
		left_caller = 0u;
		return stage_4_begin_2p(controls_port, left_caller);
	case 64:
		left_caller = 0u;
		stage_4_opening();
		return left_caller;
	case 66:
		left_caller = 0u;
		return stage_4_play_4p(left_caller);
	case 68:
		left_caller = 0u;
		stage_4_over();
		return left_caller;
	case 70:
		left_caller = 0u;
		return stage_4_exit_4p(left_caller);
	case 72:
		left_caller = 0u;
		return stage_4_end_phase_2p(left_caller);
	case 74:
		left_caller = 0u;
		stage_5_setup_2p();
		return left_caller;
	case 76:
		left_caller = 0u;
		stage_5_title(controls_port);
		return left_caller;
	case 78:
		left_caller = 0u;
		return stage_5_begin_2p(controls_port, left_caller);
	case 80:
		left_caller = 0u;
		stage_5_opening();
		return left_caller;
	case 82:
		left_caller = 0u;
		return stage_5_play_4p(left_caller);
	case 84:
		left_caller = 0u;
		stage_5_over();
		return left_caller;
	case 86:
		left_caller = 0u;
		return stage_5_exit_2p(left_caller);
	case 88:
		left_caller = 0u;
		stage_5_closing_scene_2p(controls_port);
		return left_caller;
	case 90:
		left_caller = 0u;
		stage_5_end_phase_4p(controls_port);
		return left_caller;
	case 92:
		left_caller = 0u;
		stage_6_setup_2p();
		return left_caller;
	case 94:
		left_caller = 0u;
		stage_6_title(controls_port);
		return left_caller;
	case 96:
		left_caller = 0u;
		return stage_6_begin_2p(controls_port, left_caller);
	case 98:
		left_caller = 0u;
		stage_6_opening();
		return left_caller;
	case 100:
		left_caller = 0u;
		return stage_6_play_4p(left_caller);
	case 102:
		left_caller = 0u;
		stage_6_over();
		return left_caller;
	case 104:
		left_caller = 0u;
		return stage_6_exit_4p(left_caller);
	case 106:
		left_caller = 0u;
		stage_6_closing_scene_2p(controls_port);
		return left_caller;
	case 108:
		left_caller = 0u;
		stage_6_end_phase_4p(controls_port);
		return left_caller;
	case 110:
		left_caller = 0u;
		bonus_2_setup();
		return left_caller;
	case 112:
		left_caller = 0u;
		bonus_2_draw();
		return left_caller;
	case 114:
		left_caller = 0u;
		bonus_2_intro_phase_2p();
		return left_caller;
	case 116:
		left_caller = 0u;
		bonus_2_run_2p();
		return left_caller;
	case 118:
		left_caller = 0u;
		bonus_2_wait();
		return left_caller;
	case 120:
		left_caller = 0u;
		bonus_2_end_phase(controls_port);
		return left_caller;
	case 122:
		left_caller = 0u;
		stage_7_setup_2p();
		return left_caller;
	case 124:
		left_caller = 0u;
		stage_7_title(controls_port);
		return left_caller;
	case 126:
		left_caller = 0u;
		return stage_7_begin_2p(controls_port, left_caller);
	case -40:
		return step_stage_6_2p(controls_port);
	case -38:
		return step_bonus_2_2p(controls_port);
	case -36:
		return step_stage_7_2p(controls_port);
	case -34:
		left_caller = 0u;
		step_story_4();
		return left_caller;
	case -32:
		return step_stage_8_2p(controls_port);
	case -30:
		return step_ending_4p(controls_port);
	case -28:
		left_caller = 0u;
		portraits_start_2p(controls_port);
		return left_caller;
	case -26:
		left_caller = 0u;
		portraits_run_2p(controls_port);
		return left_caller;
	case -24:
		left_caller = 0u;
		portraits_wait_2p(controls_port);
		return left_caller;
	case -22:
		left_caller = 0u;
		story_1_start();
		return left_caller;
	case -20:
		left_caller = 0u;
		story_1_wait_layers();
		return left_caller;
	case -18:
		left_caller = 0u;
		story_1_run_2p(controls_port);
		return left_caller;
	case -16:
		left_caller = 0u;
		stage_1_setup_2p();
		return left_caller;
	case -14:
		left_caller = 0u;
		stage_1_title(controls_port);
		return left_caller;
	case -12:
		left_caller = 0u;
		return stage_1_begin_4p(controls_port, left_caller);
	case -10:
		left_caller = 0u;
		stage_1_opening();
		return left_caller;
	case -8:
		left_caller = 0u;
		return stage_1_play_4p(left_caller);
	case -6:
		left_caller = 0u;
		stage_1_over();
		return left_caller;
	case -4:
		left_caller = 0u;
		return stage_1_exit_4p(left_caller);
	case -2:
		left_caller = 0u;
		return stage_1_end_phase_2p(controls_port, left_caller);
	}
	unreachable();
}

/* Step 3, bonus stage 1, by step_phase, the gauges hidden */
void step_bonus_1_2pj(uint16_t controls_port)
{
	for (;;)
	{
		gauges_shown = 0u;
		switch ((int8_t)(uint8_t)((uint32_t)step_phase << 1))
		{
		case 0:
			bonus_1_setup();
			return;
		case 2:
			bonus_1_draw();
			return;
		case 4:
			bonus_1_intro_phase_2pj();
			return;
		case 6:
			bonus_1_run_2p();
			return;
		case 8:
			bonus_1_end_phase();
			return;
		case 10:
			stage_2_setup_2p();
			return;
		case 12:
			stage_2_title(controls_port);
			return;
		case 14:
			stage_2_begin_2pj(controls_port);
			return;
		case 16:
			stage_2_opening();
			return;
		case 18:
			stage_2_play_2pj();
			return;
		case 20:
			stage_2_after_boss_2pj();
			return;
		case 22:
			stage_2_closing_scene_2p();
			return;
		case 24:
			stage_2_end_phase_2pj(controls_port);
			return;
		case 26:
			stage_3_forest_setup_2p();
			return;
		case 28:
			stage_3_forest_title(controls_port);
			return;
		case 30:
			stage_3_forest_begin_2pj(controls_port);
			return;
		case 32:
			stage_3_forest_opening();
			return;
		case 34:
			stage_3_forest_play_2pj();
			return;
		case 36:
			stage_3_forest_cleared_2pj();
			return;
		case 38:
			stage_3_forest_over_2p();
			return;
		case 40:
			stage_3_forest_exit_2pj();
			return;
		case 42:
			stage_3_forest_end_phase_2pj();
			return;
		case 44:
			stage_3_cemetery_setup_2p();
			return;
		case 46:
			stage_3_cemetery_begin_2pj(controls_port);
			return;
		case 48:
			stage_3_cemetery_opening();
			return;
		case 50:
			stage_3_cemetery_play_2pj();
			return;
		case 52:
			stage_3_cemetery_over();
			return;
		case 54:
			stage_3_cemetery_exit_2pj();
			return;
		case 56:
			stage_3_cemetery_end_phase_2pj(controls_port);
			return;
		case 58:
			stage_4_setup_2p();
			return;
		case 60:
			stage_4_title(controls_port);
			return;
		case 62:
			stage_4_begin_2pj(controls_port);
			return;
		case 64:
			stage_4_opening();
			return;
		case 66:
			stage_4_play_2pj();
			return;
		case 68:
			stage_4_over();
			return;
		case 70:
			stage_4_exit_2pj();
			return;
		case 72:
			stage_4_end_phase_2pj();
			return;
		case 74:
			stage_5_setup_2p();
			return;
		case 76:
			stage_5_title(controls_port);
			return;
		case 78:
			stage_5_begin_2pj(controls_port);
			return;
		case 80:
			stage_5_opening();
			return;
		case 82:
			stage_5_play_2pj();
			return;
		case 84:
			stage_5_over();
			return;
		case 86:
			stage_5_exit_2pj();
			return;
		case 88:
			stage_5_closing_scene_2p(controls_port);
			return;
		case 90:
			stage_5_end_phase_2pj(controls_port);
			return;
		case 92:
			stage_6_setup_2p();
			return;
		case 94:
			stage_6_title(controls_port);
			return;
		case 96:
			stage_6_begin_2pj(controls_port);
			return;
		case 98:
			stage_6_opening();
			return;
		case 100:
			stage_6_play_2pj();
			return;
		case 102:
			stage_6_over();
			return;
		case 104:
			stage_6_exit_2pj();
			return;
		case 106:
			stage_6_closing_scene_2pj();
			return;
		case 108:
			sub_07A998(controls_port);
			return;
		case 110:
			stage_6_end_phase_2pj(controls_port);
			return;
		case 112:
			bonus_2_setup();
			return;
		case 114:
			bonus_2_draw();
			return;
		case 116:
			bonus_2_intro_phase_2pj();
			return;
		case 118:
			bonus_2_run_2p();
			return;
		case 120:
			bonus_2_wait();
			return;
		case 122:
			bonus_2_end_phase(controls_port);
			return;
		case 124:
			stage_7_setup_2p();
			return;
		case 126:
			break;
		case -78:
			game_start_phase_2pj(controls_port);
			return;
		case -76:
			game_run_step_2pj(controls_port);
			return;
		case -74:
		case -68:
			game_continue_phase_2p();
			return;
		case -72:
			game_over_phase_2pj(controls_port);
			return;
		case -70:
			name_entry_phase_2pj(controls_port);
			return;
		case -66:
			game_start_clear_2pj();
			return;
		case -64:
			game_start_palettes(controls_port);
			return;
		case -62:
			step_portraits_2pj(controls_port);
			return;
		case -60:
			step_story_1_2pj(controls_port);
			return;
		case -58:
			step_stage_1_2pj(controls_port);
			return;
		case -56:
			continue;
		case -54:
			step_stage_2_2pj(controls_port);
			return;
		case -52:
			step_story_2();
			return;
		case -50:
			step_stage_3_forest_2pj(controls_port);
			return;
		case -48:
			step_stage_3_cemetery_2pj(controls_port);
			return;
		case -46:
			step_stage_4_2pj(controls_port);
			return;
		case -44:
			step_stage_5_2pj(controls_port);
			return;
		case -42:
			step_story_3();
			return;
		case -40:
			step_stage_6_2pj(controls_port);
			return;
		case -38:
			step_bonus_2_2pj(controls_port);
			return;
		case -36:
			step_stage_7_2pj(controls_port);
			return;
		case -34:
			step_story_4();
			return;
		case -32:
			step_stage_8_2pj(controls_port);
			return;
		case -30:
			step_ending_2pj(controls_port);
			return;
		case -28:
			portraits_start_2p(controls_port);
			return;
		case -26:
			portraits_run_2p(controls_port);
			return;
		case -24:
			portraits_wait_2p(controls_port);
			return;
		case -22:
			story_1_start();
			return;
		case -20:
			story_1_wait_layers();
			return;
		case -18:
			story_1_run_2p(controls_port);
			return;
		case -16:
			stage_1_setup_2p();
			return;
		case -14:
			stage_1_title(controls_port);
			return;
		case -12:
			stage_1_begin_2pj(controls_port);
			return;
		case -10:
			stage_1_opening();
			return;
		case -8:
			stage_1_play_2pj();
			return;
		case -6:
			stage_1_over();
			return;
		case -4:
			stage_1_exit_2pj();
			return;
		case -2:
			stage_1_end_phase_2pj(controls_port);
			return;
		}
		break;
	}
	stage_7_title(controls_port);
}

/* Bonus stage 1's setup: the sprites, the scene's variables, the palettes and the scroll, the tile
   layers' clear queued */
void bonus_1_setup(void)
{
	uint16_t job = 0, request = 0, scroll_x = 0, scroll_y = 0, u = 0;

	clear_sprites();
	job = 0u;
	queue_job(job);
	u = reset_for_stage();
	palette_request_kind = 1u;
	request = 0xF82u;
	palette_request(u, request);
	scroll_x = 0xFFF0u;
	set_scroll_x(scroll_x);
	scroll_y = 0u;
	set_scroll_y(scroll_y);
	step_phase++;
}

/* Once the layers are clear: the bonus start's music, map scene 83 on both layers and scene_timer set to
   384 frames */
void bonus_1_draw(void)
{
	uint16_t command = 0, ignored16 = 0, ignored16_2 = 0, layer_and_columns = 0;

	if (layer_clear_pending != 0u)
		return;
	command = 0x8700u;
	queue_sound_unless_attract(command);
	map_scene = 0x83u;
	map_area = 0u;
	set_area_tile_banks();
	io_write8(colour_bases_back_sprites_fixed, 0x3Fu);
	io_write8(colour_bases_layers_a_b, 0x36u);
	layer_and_columns = 0x26u;
	draw_layer_columns(layer_and_columns, &ignored16, &ignored16_2);
	layer_and_columns = 0x126u;
	draw_layer_columns(layer_and_columns, &ignored16, &ignored16_2);
	layer_a_scroll_y = 0xFF30u;
	scene_timer = 0x180u;
	step_phase++;
}

/* A frame of bonus stage 1's instructions (bank 10); when scene_timer runs out or a button skips them,
   the objects are cleared and the bonus stage's area 1 is drawn */
void bonus_1_intro_phase_4p(void)
{
	uint32_t skipped = 0;
	uint8_t b = 0;
	uint16_t command = 0, ignored16 = 0, ignored16_2 = 0, layer_and_columns = 0, scroll_x = 0, scroll_y = 0, wait = 0;
	uint8_t discarded_read = 0;
	uint16_t intro_wait = 0;

	wait = 0xD000u | b;
	check_skip(wait, &ignored16, &skipped);
	if (skipped == 0u)
	{
		io_write8(colour_bases_back_sprites_fixed, 0x13u);
		io_write8(colour_bases_layers_a_b, 0x2Cu);
		intro_wait = scene_timer;
		scene_timer = intro_wait - 1u;
		if (intro_wait != 1u)
		{
			window_bank = 0x10u;
			set_lines(window_bank);
			bonus_1_intro_4p();
			update_players_4p();
			return;
		}
	}
	clear_objects(&ignored16, &ignored16_2);
	io_write8(colour_bases_back_sprites_fixed, 0x3Fu);
	io_write8(colour_bases_layers_a_b, 0x36u);
	clear_layer_b();
	scroll_x = 0xFFF0u;
	set_scroll_x(scroll_x);
	scroll_y = 0u;
	set_scroll_y(scroll_y);
	map_area = 1u;
	set_area_tile_banks();
	layer_and_columns = 0x26u;
	draw_layer_columns(layer_and_columns, &ignored16, &ignored16_2);
	io_write8(colour_bases_back_sprites_fixed, 0x13u);
	io_write8(colour_bases_layers_a_b, 0x2Cu);
	discarded_read = io_read8(scene_state);
	io_write8(scene_state, 0u);
	command = 0u;
	queue_sound_always_4p(command);
	step_phase++;
}

/* A frame of bonus stage 1's instructions (bank 10); when scene_timer runs out or a button skips them,
   the objects are cleared and the bonus stage's area 1 is drawn */
void bonus_1_intro_phase_2p(void)
{
	uint32_t skipped = 0;
	uint8_t b = 0;
	uint16_t command = 0, ignored16 = 0, ignored16_2 = 0, layer_and_columns = 0, scroll_x = 0, scroll_y = 0, wait = 0;
	uint8_t discarded_read = 0;
	uint16_t intro_wait = 0;

	wait = 0xD000u | b;
	check_skip(wait, &ignored16, &skipped);
	if (skipped == 0u)
	{
		io_write8(colour_bases_back_sprites_fixed, 0x13u);
		io_write8(colour_bases_layers_a_b, 0x2Cu);
		intro_wait = scene_timer;
		scene_timer = intro_wait - 1u;
		if (intro_wait != 1u)
		{
			window_bank = 0x10u;
			set_lines(window_bank);
			bonus_1_intro_2p();
			request_absent_player_palettes();
			return;
		}
	}
	clear_objects(&ignored16, &ignored16_2);
	io_write8(colour_bases_back_sprites_fixed, 0x3Fu);
	io_write8(colour_bases_layers_a_b, 0x36u);
	clear_layer_b();
	scroll_x = 0xFFF0u;
	set_scroll_x(scroll_x);
	scroll_y = 0u;
	set_scroll_y(scroll_y);
	map_area = 1u;
	set_area_tile_banks();
	layer_and_columns = 0x26u;
	draw_layer_columns(layer_and_columns, &ignored16, &ignored16_2);
	io_write8(colour_bases_back_sprites_fixed, 0x13u);
	io_write8(colour_bases_layers_a_b, 0x2Cu);
	discarded_read = io_read8(scene_state);
	io_write8(scene_state, 0u);
	command = 0u;
	queue_sound_always_4p(command);
	step_phase++;
}

/* A frame of bonus stage 1's instructions (bank 10); when scene_timer runs out or a button skips them,
   the objects are cleared and the bonus stage's area 1 is drawn */
void bonus_1_intro_phase_2pj(void)
{
	uint32_t zero = 0, negative = 0, overflow = 0, skipped = 0;
	uint8_t b = 0;
	uint16_t command = 0, ignored16 = 0, ignored16_2 = 0, layer_and_columns = 0, scroll_x = 0, scroll_y = 0, wait = 0;
	uint8_t discarded_read = 0;
	uint16_t intro_wait = 0;

	wait = 0xD000u | b;
	check_skip(wait, &ignored16, &skipped);
	if (skipped == 0u)
	{
		io_write8(colour_bases_back_sprites_fixed, 0x13u);
		io_write8(colour_bases_layers_a_b, 0x2Cu);
		intro_wait = scene_timer;
		scene_timer = intro_wait - 1u;
		if (intro_wait != 1u)
		{
			window_bank = 0x10u;
			set_lines(window_bank);
			bonus_1_intro_2pj();
			request_absent_player_palettes();
			return;
		}
	}
	clear_objects(&ignored16, &ignored16_2);
	io_write8(colour_bases_back_sprites_fixed, 0x3Fu);
	io_write8(colour_bases_layers_a_b, 0x36u);
	clear_layer_b();
	scroll_x = 0xFFF0u;
	set_scroll_x(scroll_x);
	scroll_y = 0u;
	set_scroll_y(scroll_y);
	map_area = 1u;
	set_area_tile_banks();
	layer_and_columns = 0x26u;
	draw_layer_columns(layer_and_columns, &ignored16, &ignored16_2);
	io_write8(colour_bases_back_sprites_fixed, 0x13u);
	io_write8(colour_bases_layers_a_b, 0x2Cu);
	discarded_read = io_read8(scene_state);
	io_write8(scene_state, 0u);
	command = 0u;
	queue_sound_always_2pj(command, &zero, &negative, &overflow, &skipped);
	step_phase++;
}

/* A frame of bonus stage 1's game, run by bank 10 */
void bonus_1_run_4p(void)
{
	window_bank = 0x10u;
	set_lines(window_bank);
	bonus_1_contest_4p();
	update_players_4p();
}

/* A frame of bonus stage 1's game, run by bank 10 */
void bonus_1_run_2p(void)
{
	window_bank = 0x10u;
	set_lines(window_bank);
	bonus_1_contest_2p_2pj();
	request_absent_player_palettes();
}

/* Ends bonus stage 1: the sprites cleared and the next step */
void bonus_1_end_phase(void)
{
	clear_sprites();
	game_step++;
	step_phase = 0u;
	step_subphase = 0u;
	step_countdown = 0u;
}
