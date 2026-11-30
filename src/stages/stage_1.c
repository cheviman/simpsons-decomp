/**
 *    Name:        stages/stage_1.c
 *    Description: stage 1, downtown Springfield
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-11-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Step 2, stage 1 (downtown Springfield), by step_phase */
uint32_t step_stage_1_4p(uint16_t controls_port)
{
	uint32_t left_caller = 0;

	for (;;)
	{
		switch ((int8_t)(uint8_t)((uint32_t)step_phase << 1))
		{
		case 0:
			left_caller = 0u;
			stage_1_setup_4p();
			return left_caller;
		case 2:
			left_caller = 0u;
			stage_1_title(controls_port);
			return left_caller;
		case 4:
			left_caller = 0u;
			return stage_1_begin_4p(controls_port, left_caller);
		case 6:
			left_caller = 0u;
			stage_1_opening();
			return left_caller;
		case 8:
			left_caller = 0u;
			return stage_1_play_4p(left_caller);
		case 10:
			left_caller = 0u;
			stage_1_over();
			return left_caller;
		case 12:
			left_caller = 0u;
			return stage_1_exit_4p(left_caller);
		case 14:
			left_caller = 0u;
			return stage_1_end_phase_4p(controls_port, left_caller);
		case 16:
			left_caller = 0u;
			bonus_1_setup();
			return left_caller;
		case 18:
			left_caller = 0u;
			bonus_1_draw();
			return left_caller;
		case 20:
			left_caller = 0u;
			bonus_1_intro_phase_4p();
			return left_caller;
		case 22:
			left_caller = 0u;
			bonus_1_run_4p();
			return left_caller;
		case 24:
			left_caller = 0u;
			bonus_1_end_phase();
			return left_caller;
		case 26:
			left_caller = 0u;
			stage_2_setup_4p();
			return left_caller;
		case 28:
			left_caller = 0u;
			stage_2_title(controls_port);
			return left_caller;
		case 30:
			left_caller = 0u;
			return stage_2_begin_4p(controls_port, left_caller);
		case 32:
			left_caller = 0u;
			stage_2_opening();
			return left_caller;
		case 34:
			left_caller = 0u;
			return stage_2_play_4p(left_caller);
		case 36:
			left_caller = 0u;
			stage_2_after_boss_4p();
			return left_caller;
		case 38:
			left_caller = 0u;
			stage_2_closing_scene_4p();
			return left_caller;
		case 40:
			left_caller = 0u;
			stage_2_end_phase_4p(controls_port);
			return left_caller;
		case 42:
			left_caller = 0u;
			stage_3_forest_setup_4p();
			return left_caller;
		case 44:
			left_caller = 0u;
			stage_3_forest_title(controls_port);
			return left_caller;
		case 46:
			left_caller = 0u;
			return stage_3_forest_begin_4p(controls_port, left_caller);
		case 48:
			left_caller = 0u;
			stage_3_forest_opening();
			return left_caller;
		case 50:
			left_caller = 0u;
			return stage_3_forest_play_4p(left_caller);
		case 52:
			left_caller = 0u;
			return stage_3_forest_cleared_4p(left_caller);
		case 54:
			left_caller = 0u;
			stage_3_forest_over_4p();
			return left_caller;
		case 56:
			left_caller = 0u;
			return stage_3_forest_exit_4p(left_caller);
		case 58:
			return stage_3_forest_end_phase_4p();
		case 60:
			left_caller = 0u;
			stage_3_cemetery_setup_4p();
			return left_caller;
		case 62:
			left_caller = 0u;
			return stage_3_cemetery_begin_4p(controls_port, left_caller);
		case 64:
			left_caller = 0u;
			stage_3_cemetery_opening();
			return left_caller;
		case 66:
			left_caller = 0u;
			return stage_3_cemetery_play_4p(left_caller);
		case 68:
			left_caller = 0u;
			stage_3_cemetery_over();
			return left_caller;
		case 70:
			left_caller = 0u;
			return stage_3_cemetery_exit_4p(left_caller);
		case 72:
			left_caller = 0u;
			return stage_3_cemetery_end_phase_4p(controls_port, left_caller);
		case 74:
			left_caller = 0u;
			stage_4_setup_4p();
			return left_caller;
		case 76:
			left_caller = 0u;
			stage_4_title(controls_port);
			return left_caller;
		case 78:
			left_caller = 0u;
			return stage_4_begin_4p(controls_port, left_caller);
		case 80:
			left_caller = 0u;
			stage_4_opening();
			return left_caller;
		case 82:
			left_caller = 0u;
			return stage_4_play_4p(left_caller);
		case 84:
			left_caller = 0u;
			stage_4_over();
			return left_caller;
		case 86:
			left_caller = 0u;
			return stage_4_exit_4p(left_caller);
		case 88:
			left_caller = 0u;
			return stage_4_end_phase_4p(left_caller);
		case 90:
			left_caller = 0u;
			stage_5_setup_4p();
			return left_caller;
		case 92:
			left_caller = 0u;
			stage_5_title(controls_port);
			return left_caller;
		case 94:
			left_caller = 0u;
			return stage_5_begin_4p(controls_port, left_caller);
		case 96:
			left_caller = 0u;
			stage_5_opening();
			return left_caller;
		case 98:
			left_caller = 0u;
			return stage_5_play_4p(left_caller);
		case 100:
			left_caller = 0u;
			stage_5_over();
			return left_caller;
		case 102:
			left_caller = 0u;
			return stage_5_exit_4p(left_caller);
		case 104:
			left_caller = 0u;
			stage_5_closing_scene_4p(controls_port);
			return left_caller;
		case 106:
			left_caller = 0u;
			stage_5_end_phase_4p(controls_port);
			return left_caller;
		case 108:
			left_caller = 0u;
			stage_6_setup_4p();
			return left_caller;
		case 110:
			left_caller = 0u;
			stage_6_title(controls_port);
			return left_caller;
		case 112:
			left_caller = 0u;
			return stage_6_begin_4p(controls_port, left_caller);
		case 114:
			left_caller = 0u;
			stage_6_opening();
			return left_caller;
		case 116:
			left_caller = 0u;
			return stage_6_play_4p(left_caller);
		case 118:
			left_caller = 0u;
			stage_6_over();
			return left_caller;
		case 120:
			left_caller = 0u;
			return stage_6_exit_4p(left_caller);
		case 122:
			left_caller = 0u;
			stage_6_closing_scene_4p(controls_port);
			return left_caller;
		case 124:
			left_caller = 0u;
			stage_6_end_phase_4p(controls_port);
			return left_caller;
		case 126:
			break;
		case -60:
			return game_start_phase_4p(controls_port);
		case -58:
			return game_run_step_4p(controls_port);
		case -56:
			left_caller = 0u;
			game_continue_phase_4p();
			return left_caller;
		case -54:
			left_caller = 0u;
			return game_over_phase_4p(controls_port, left_caller);
		case -52:
			left_caller = 0u;
			return name_entry_phase_4p(controls_port, left_caller);
		case -50:
			left_caller = 0u;
			game_start_clear_4p();
			return left_caller;
		case -48:
			left_caller = 0u;
			game_start_palettes(controls_port);
			return left_caller;
		case -46:
			return step_portraits_4p(controls_port);
		case -44:
			return step_story_1_4p(controls_port);
		case -42:
			continue;
		case -40:
			return step_bonus_1_4p(controls_port);
		case -38:
			return step_stage_2_4p(controls_port);
		case -36:
			left_caller = 0u;
			step_story_2();
			return left_caller;
		case -34:
			return step_stage_3_forest_4p(controls_port);
		case -32:
			return step_stage_3_cemetery_4p(controls_port);
		case -30:
			return step_stage_4_4p(controls_port);
		case -28:
			return step_stage_5_4p(controls_port);
		case -26:
			left_caller = 0u;
			step_story_3();
			return left_caller;
		case -24:
			return step_stage_6_4p(controls_port);
		case -22:
			return step_bonus_2_4p(controls_port);
		case -20:
			return step_stage_7_4p(controls_port);
		case -18:
			left_caller = 0u;
			step_story_4();
			return left_caller;
		case -16:
			return step_stage_8_4p(controls_port);
		case -14:
			return step_ending_4p(controls_port);
		case -12:
			left_caller = 0u;
			portraits_start_4p(controls_port);
			return left_caller;
		case -10:
			left_caller = 0u;
			portraits_run_4p(controls_port);
			return left_caller;
		case -8:
			left_caller = 0u;
			portraits_wait_4p(controls_port);
			return left_caller;
		case -6:
			left_caller = 0u;
			story_1_start();
			return left_caller;
		case -4:
			left_caller = 0u;
			story_1_wait_layers();
			return left_caller;
		case -2:
			left_caller = 0u;
			story_1_run_4p(controls_port);
			return left_caller;
		}
		break;
	}
	left_caller = 0u;
	bonus_2_setup();
	return left_caller;
}

/* Step 2, stage 1 (downtown Springfield), by step_phase */
uint32_t step_stage_1_2p(uint16_t controls_port)
{
	uint32_t left_caller = 0;

	switch ((int8_t)(uint8_t)((uint32_t)step_phase << 1))
	{
	case 0:
		left_caller = 0u;
		stage_1_setup_2p();
		return left_caller;
	case 2:
		left_caller = 0u;
		stage_1_title(controls_port);
		return left_caller;
	case 4:
		left_caller = 0u;
		return stage_1_begin_4p(controls_port, left_caller);
	case 6:
		left_caller = 0u;
		stage_1_opening();
		return left_caller;
	case 8:
		left_caller = 0u;
		return stage_1_play_4p(left_caller);
	case 10:
		left_caller = 0u;
		stage_1_over();
		return left_caller;
	case 12:
		left_caller = 0u;
		return stage_1_exit_4p(left_caller);
	case 14:
		left_caller = 0u;
		return stage_1_end_phase_2p(controls_port, left_caller);
	case 16:
		left_caller = 0u;
		bonus_1_setup();
		return left_caller;
	case 18:
		left_caller = 0u;
		bonus_1_draw();
		return left_caller;
	case 20:
		left_caller = 0u;
		bonus_1_intro_phase_2p();
		return left_caller;
	case 22:
		left_caller = 0u;
		bonus_1_run_2p();
		return left_caller;
	case 24:
		left_caller = 0u;
		bonus_1_end_phase();
		return left_caller;
	case 26:
		left_caller = 0u;
		stage_2_setup_2p();
		return left_caller;
	case 28:
		left_caller = 0u;
		stage_2_title(controls_port);
		return left_caller;
	case 30:
		left_caller = 0u;
		return stage_2_begin_2p(controls_port, left_caller);
	case 32:
		left_caller = 0u;
		stage_2_opening();
		return left_caller;
	case 34:
		left_caller = 0u;
		return stage_2_play_4p(left_caller);
	case 36:
		left_caller = 0u;
		stage_2_after_boss_4p();
		return left_caller;
	case 38:
		left_caller = 0u;
		stage_2_closing_scene_2p();
		return left_caller;
	case 40:
		left_caller = 0u;
		stage_2_end_phase_4p(controls_port);
		return left_caller;
	case 42:
		left_caller = 0u;
		stage_3_forest_setup_2p();
		return left_caller;
	case 44:
		left_caller = 0u;
		stage_3_forest_title(controls_port);
		return left_caller;
	case 46:
		left_caller = 0u;
		return stage_3_forest_begin_2p(controls_port, left_caller);
	case 48:
		left_caller = 0u;
		stage_3_forest_opening();
		return left_caller;
	case 50:
		left_caller = 0u;
		return stage_3_forest_play_4p(left_caller);
	case 52:
		left_caller = 0u;
		return stage_3_forest_cleared_2p(left_caller);
	case 54:
		left_caller = 0u;
		stage_3_forest_over_2p();
		return left_caller;
	case 56:
		left_caller = 0u;
		return stage_3_forest_exit_2p(left_caller);
	case 58:
		return stage_3_forest_end_phase_2p();
	case 60:
		left_caller = 0u;
		stage_3_cemetery_setup_2p();
		return left_caller;
	case 62:
		left_caller = 0u;
		return stage_3_cemetery_begin_4p(controls_port, left_caller);
	case 64:
		left_caller = 0u;
		stage_3_cemetery_opening();
		return left_caller;
	case 66:
		left_caller = 0u;
		return stage_3_cemetery_play_4p(left_caller);
	case 68:
		left_caller = 0u;
		stage_3_cemetery_over();
		return left_caller;
	case 70:
		left_caller = 0u;
		return stage_3_cemetery_exit_4p(left_caller);
	case 72:
		left_caller = 0u;
		return stage_3_cemetery_end_phase_2p(controls_port, left_caller);
	case 74:
		left_caller = 0u;
		stage_4_setup_2p();
		return left_caller;
	case 76:
		left_caller = 0u;
		stage_4_title(controls_port);
		return left_caller;
	case 78:
		left_caller = 0u;
		return stage_4_begin_2p(controls_port, left_caller);
	case 80:
		left_caller = 0u;
		stage_4_opening();
		return left_caller;
	case 82:
		left_caller = 0u;
		return stage_4_play_4p(left_caller);
	case 84:
		left_caller = 0u;
		stage_4_over();
		return left_caller;
	case 86:
		left_caller = 0u;
		return stage_4_exit_4p(left_caller);
	case 88:
		left_caller = 0u;
		return stage_4_end_phase_2p(left_caller);
	case 90:
		left_caller = 0u;
		stage_5_setup_2p();
		return left_caller;
	case 92:
		left_caller = 0u;
		stage_5_title(controls_port);
		return left_caller;
	case 94:
		left_caller = 0u;
		return stage_5_begin_2p(controls_port, left_caller);
	case 96:
		left_caller = 0u;
		stage_5_opening();
		return left_caller;
	case 98:
		left_caller = 0u;
		return stage_5_play_4p(left_caller);
	case 100:
		left_caller = 0u;
		stage_5_over();
		return left_caller;
	case 102:
		left_caller = 0u;
		return stage_5_exit_2p(left_caller);
	case 104:
		left_caller = 0u;
		stage_5_closing_scene_2p(controls_port);
		return left_caller;
	case 106:
		left_caller = 0u;
		stage_5_end_phase_4p(controls_port);
		return left_caller;
	case 108:
		left_caller = 0u;
		stage_6_setup_2p();
		return left_caller;
	case 110:
		left_caller = 0u;
		stage_6_title(controls_port);
		return left_caller;
	case 112:
		left_caller = 0u;
		return stage_6_begin_2p(controls_port, left_caller);
	case 114:
		left_caller = 0u;
		stage_6_opening();
		return left_caller;
	case 116:
		left_caller = 0u;
		return stage_6_play_4p(left_caller);
	case 118:
		left_caller = 0u;
		stage_6_over();
		return left_caller;
	case 120:
		left_caller = 0u;
		return stage_6_exit_4p(left_caller);
	case 122:
		left_caller = 0u;
		stage_6_closing_scene_2p(controls_port);
		return left_caller;
	case 124:
		left_caller = 0u;
		stage_6_end_phase_4p(controls_port);
		return left_caller;
	case 126:
		left_caller = 0u;
		bonus_2_setup();
		return left_caller;
	case -24:
		return step_stage_6_2p(controls_port);
	case -22:
		return step_bonus_2_2p(controls_port);
	case -20:
		return step_stage_7_2p(controls_port);
	case -18:
		left_caller = 0u;
		step_story_4();
		return left_caller;
	case -16:
		return step_stage_8_2p(controls_port);
	case -14:
		return step_ending_4p(controls_port);
	case -12:
		left_caller = 0u;
		portraits_start_2p(controls_port);
		return left_caller;
	case -10:
		left_caller = 0u;
		portraits_run_2p(controls_port);
		return left_caller;
	case -8:
		left_caller = 0u;
		portraits_wait_2p(controls_port);
		return left_caller;
	case -6:
		left_caller = 0u;
		story_1_start();
		return left_caller;
	case -4:
		left_caller = 0u;
		story_1_wait_layers();
		return left_caller;
	case -2:
		left_caller = 0u;
		story_1_run_2p(controls_port);
		return left_caller;
	}
	unreachable();
}

/* Step 2, stage 1 (downtown Springfield), by step_phase */
void step_stage_1_2pj(uint16_t controls_port)
{
	for (;;)
	{
		switch ((int8_t)(uint8_t)((uint32_t)step_phase << 1))
		{
		case 0:
			stage_1_setup_2p();
			return;
		case 2:
			stage_1_title(controls_port);
			return;
		case 4:
			stage_1_begin_2pj(controls_port);
			return;
		case 6:
			stage_1_opening();
			return;
		case 8:
			stage_1_play_2pj();
			return;
		case 10:
			stage_1_over();
			return;
		case 12:
			stage_1_exit_2pj();
			return;
		case 14:
			stage_1_end_phase_2pj(controls_port);
			return;
		case 16:
			bonus_1_setup();
			return;
		case 18:
			bonus_1_draw();
			return;
		case 20:
			bonus_1_intro_phase_2pj();
			return;
		case 22:
			bonus_1_run_2p();
			return;
		case 24:
			bonus_1_end_phase();
			return;
		case 26:
			stage_2_setup_2p();
			return;
		case 28:
			stage_2_title(controls_port);
			return;
		case 30:
			stage_2_begin_2pj(controls_port);
			return;
		case 32:
			stage_2_opening();
			return;
		case 34:
			stage_2_play_2pj();
			return;
		case 36:
			stage_2_after_boss_2pj();
			return;
		case 38:
			stage_2_closing_scene_2p();
			return;
		case 40:
			stage_2_end_phase_2pj(controls_port);
			return;
		case 42:
			stage_3_forest_setup_2p();
			return;
		case 44:
			stage_3_forest_title(controls_port);
			return;
		case 46:
			stage_3_forest_begin_2pj(controls_port);
			return;
		case 48:
			stage_3_forest_opening();
			return;
		case 50:
			stage_3_forest_play_2pj();
			return;
		case 52:
			stage_3_forest_cleared_2pj();
			return;
		case 54:
			stage_3_forest_over_2p();
			return;
		case 56:
			stage_3_forest_exit_2pj();
			return;
		case 58:
			stage_3_forest_end_phase_2pj();
			return;
		case 60:
			stage_3_cemetery_setup_2p();
			return;
		case 62:
			stage_3_cemetery_begin_2pj(controls_port);
			return;
		case 64:
			stage_3_cemetery_opening();
			return;
		case 66:
			stage_3_cemetery_play_2pj();
			return;
		case 68:
			stage_3_cemetery_over();
			return;
		case 70:
			stage_3_cemetery_exit_2pj();
			return;
		case 72:
			stage_3_cemetery_end_phase_2pj(controls_port);
			return;
		case 74:
			stage_4_setup_2p();
			return;
		case 76:
			stage_4_title(controls_port);
			return;
		case 78:
			stage_4_begin_2pj(controls_port);
			return;
		case 80:
			stage_4_opening();
			return;
		case 82:
			stage_4_play_2pj();
			return;
		case 84:
			stage_4_over();
			return;
		case 86:
			stage_4_exit_2pj();
			return;
		case 88:
			stage_4_end_phase_2pj();
			return;
		case 90:
			stage_5_setup_2p();
			return;
		case 92:
			stage_5_title(controls_port);
			return;
		case 94:
			stage_5_begin_2pj(controls_port);
			return;
		case 96:
			stage_5_opening();
			return;
		case 98:
			stage_5_play_2pj();
			return;
		case 100:
			stage_5_over();
			return;
		case 102:
			stage_5_exit_2pj();
			return;
		case 104:
			stage_5_closing_scene_2p(controls_port);
			return;
		case 106:
			stage_5_end_phase_2pj(controls_port);
			return;
		case 108:
			stage_6_setup_2p();
			return;
		case 110:
			stage_6_title(controls_port);
			return;
		case 112:
			stage_6_begin_2pj(controls_port);
			return;
		case 114:
			stage_6_opening();
			return;
		case 116:
			stage_6_play_2pj();
			return;
		case 118:
			stage_6_over();
			return;
		case 120:
			stage_6_exit_2pj();
			return;
		case 122:
			stage_6_closing_scene_2pj();
			return;
		case 124:
			sub_07A998(controls_port);
			return;
		case 126:
			break;
		case -62:
			game_start_phase_2pj(controls_port);
			return;
		case -60:
			game_run_step_2pj(controls_port);
			return;
		case -58:
		case -52:
			game_continue_phase_2p();
			return;
		case -56:
			game_over_phase_2pj(controls_port);
			return;
		case -54:
			name_entry_phase_2pj(controls_port);
			return;
		case -50:
			game_start_clear_2pj();
			return;
		case -48:
			game_start_palettes(controls_port);
			return;
		case -46:
			step_portraits_2pj(controls_port);
			return;
		case -44:
			step_story_1_2pj(controls_port);
			return;
		case -42:
			continue;
		case -40:
			step_bonus_1_2pj(controls_port);
			return;
		case -38:
			step_stage_2_2pj(controls_port);
			return;
		case -36:
			step_story_2();
			return;
		case -34:
			step_stage_3_forest_2pj(controls_port);
			return;
		case -32:
			step_stage_3_cemetery_2pj(controls_port);
			return;
		case -30:
			step_stage_4_2pj(controls_port);
			return;
		case -28:
			step_stage_5_2pj(controls_port);
			return;
		case -26:
			step_story_3();
			return;
		case -24:
			step_stage_6_2pj(controls_port);
			return;
		case -22:
			step_bonus_2_2pj(controls_port);
			return;
		case -20:
			step_stage_7_2pj(controls_port);
			return;
		case -18:
			step_story_4();
			return;
		case -16:
			step_stage_8_2pj(controls_port);
			return;
		case -14:
			step_ending_2pj(controls_port);
			return;
		case -12:
			portraits_start_2p(controls_port);
			return;
		case -10:
			portraits_run_2p(controls_port);
			return;
		case -8:
			portraits_wait_2p(controls_port);
			return;
		case -6:
			story_1_start();
			return;
		case -4:
			story_1_wait_layers();
			return;
		case -2:
			story_1_run_2p(controls_port);
			return;
		}
		break;
	}
	stage_6_end_phase_2pj(controls_port);
}

/* Stage 1's setup: the gauges hidden, the sprites, the scene's variables and the tile layers cleared,
   the sound stopped, its stage entry and the step's scene */
void stage_1_setup_4p(void)
{
	uint16_t command = 0;

	gauges_shown = 0u;
	clear_sprites();
	reset_for_stage();
	command = 0u;
	queue_sound_4p(command);
	clear_tile_layers_4p();
	window_bank = 0x13u;
	set_lines(window_bank);
	stage_record_entry = stage_slots[0].record;
	set_step_scene();
	step_phase++;
}

/* Stage 1's setup: the gauges hidden, the sprites, the scene's variables and the tile layers cleared,
   the sound stopped, its stage entry and the step's scene */
void stage_1_setup_2p(void)
{
	stage_setup_start();
	window_bank = 0x13u;
	set_lines(window_bank);
	stage_record_entry = stage_slots[0].record;
	set_step_scene();
	step_phase++;
}

/* Stage 1's title card (STAGE 1 DOWNTOWN SPRINGFIELD), run by bank 13 */
void stage_1_title(uint16_t controls_port)
{
	window_bank = 0x13u;
	set_lines(window_bank);
	stage_title_card(controls_port);
}

/* Stage 1's start: its palettes, scroll and music, map scene 82 on both layers, its spawns and objects,
   stage_players */
uint32_t stage_1_begin_4p(uint16_t palette_job, uint32_t left_caller)
{
	uint16_t ignored16 = 0, ignored16_2 = 0, layer_and_columns = 0, request = 0, scroll_x = 0, scroll_y = 0;

	palette_request_kind = 1u;
	request = 0xF81u;
	palette_request_4p_2p(palette_job, request);
	scroll_x = 0u;
	set_scroll_x(scroll_x);
	scroll_y = 0x10u;
	set_scroll_y(scroll_y);
	play_stage_music();
	io_write8(colour_bases_back_sprites_fixed, 0x3Fu);
	io_write8(colour_bases_layers_a_b, 0x36u);
	map_scene = 0x82u;
	map_area = 0u;
	set_area_tile_banks();
	layer_and_columns = 0x2Cu;
	draw_layer_columns(layer_and_columns, &ignored16, &ignored16_2);
	layer_and_columns = 0x12Cu;
	draw_layer_columns_with_floor_map(layer_and_columns);
	left_caller = start_stage_objects_4p(left_caller);
	window_bank = 0x1Fu;
	set_lines(window_bank);
	scene_load_story_settings();
	io_write8(colour_bases_back_sprites_fixed, 0x13u);
	io_write8(colour_bases_layers_a_b, 0x2Cu);
	players_present = players_playing;
	step_phase++;
	return left_caller;
}

/* Stage 1's start: its palettes, scroll and music, map scene 82 on both layers, its spawns and objects,
   stage_players */
void stage_1_begin_2pj(uint16_t palette_job)
{
	uint16_t ignored16 = 0, ignored16_2 = 0, layer_and_columns = 0, request = 0, scroll_x = 0, scroll_y = 0;

	palette_request_kind = 1u;
	request = 0xF81u;
	palette_request_2pj(palette_job, request);
	scroll_x = 0u;
	set_scroll_x(scroll_x);
	scroll_y = 0x10u;
	set_scroll_y(scroll_y);
	play_stage_music();
	io_write8(colour_bases_back_sprites_fixed, 0x3Fu);
	io_write8(colour_bases_layers_a_b, 0x36u);
	map_scene = 0x82u;
	map_area = 0u;
	set_area_tile_banks();
	layer_and_columns = 0x2Cu;
	draw_layer_columns(layer_and_columns, &ignored16, &ignored16_2);
	layer_and_columns = 0x12Cu;
	draw_layer_columns_with_floor_map(layer_and_columns);
	start_stage_objects_2pj();
	window_bank = 0x1Fu;
	set_lines(window_bank);
	scene_load_story_settings();
	io_write8(colour_bases_back_sprites_fixed, 0x13u);
	io_write8(colour_bases_layers_a_b, 0x2Cu);
	players_present = players_playing;
	step_phase++;
}

/* Stage 1's opening, its scene's routine */
void stage_1_opening(void)
{
	stage_opening();
}

/* A frame of stage 1's play; when boss_arrived is set the music moves to the stage's next part */
uint32_t stage_1_play_4p(uint32_t left_caller)
{
	uint16_t ignored16 = 0;

	stage_play_frame_4p_2p(&ignored16, &left_caller);
	if (boss_arrived != 0u)
	{
		boss_arrived = 0u;
		stage_part++;
		play_stage_music();
	}
	return left_caller;
}

/* A frame of stage 1's play; when boss_arrived is set the music moves to the stage's next part */
void stage_1_play_2pj(void)
{
	stage_play_frame_2pj();
	if (boss_arrived != 0u)
	{
		boss_arrived = 0u;
		stage_part++;
		play_stage_music();
	}
}

/* Stage 1 over: the enemies cleared */
void stage_1_over(void)
{
	stage_over();
}

/* Stage 1's players leaving */
uint32_t stage_1_exit_4p(uint32_t left_caller)
{
	uint32_t players_out = 0;
	uint16_t ignored16 = 0;

	stage_players_exit_4p_2p(&ignored16, &left_caller, &players_out);
	return left_caller;
}

/* Stage 1's players leaving */
void stage_1_exit_2pj(void)
{
	uint32_t players_out = 0;
	uint16_t ignored16 = 0;

	stage_players_exit_2pj(&ignored16, &players_out);
}

/* Stage 1's closing scene (bank 1F's actor script and bank 12's) until scene_running is cleared, then
   the sound stopped, the sprites cleared and the next step */
uint32_t stage_1_end_phase_4p(uint16_t controls_port, uint32_t left_caller)
{
	uint16_t command = 0, u = 0;

	run_list_1_objects_4p(&controls_port, &left_caller);
	controls_port = run_child_objects_4p(controls_port);
	window_bank = 0x1Fu;
	set_lines(window_bank);
	controls_port = story_stage_1_end(controls_port);
	scene_running = 1u;
	window_bank = 0x12u;
	set_lines(window_bank);
	stage_1_end(controls_port);
	if (scene_running != 0u)
	{
		u = check_collisions_4p();
		window_bank = 0x13u;
		set_lines(window_bank);
		stage_scroll(u);
		update_players_4p();
		return left_caller;
	}
	command = 0u;
	queue_sound_always_4p(command);
	clear_sprites();
	game_step++;
	step_phase = 0u;
	step_subphase = 0u;
	step_countdown = 0u;
	u = check_collisions_4p();
	window_bank = 0x13u;
	set_lines(window_bank);
	stage_scroll(u);
	update_players_4p();
	return left_caller;
}

/* Stage 1's closing scene (bank 1F's actor script and bank 12's) until scene_running is cleared, then
   the sound stopped, the sprites cleared and the next step */
uint32_t stage_1_end_phase_2p(uint16_t controls_port, uint32_t left_caller)
{
	uint16_t command = 0, u = 0;

	run_list_1_objects_4p(&controls_port, &left_caller);
	controls_port = run_child_objects_4p(controls_port);
	window_bank = 0x1Fu;
	set_lines(window_bank);
	controls_port = story_stage_1_end(controls_port);
	scene_running = 1u;
	window_bank = 0x12u;
	set_lines(window_bank);
	stage_1_end(controls_port);
	if (scene_running != 0u)
	{
		u = check_collisions_2p();
		window_bank = 0x13u;
		set_lines(window_bank);
		stage_scroll(u);
		request_absent_player_palettes();
		return left_caller;
	}
	command = 0u;
	queue_sound_always_4p(command);
	clear_sprites();
	game_step++;
	step_phase = 0u;
	step_subphase = 0u;
	step_countdown = 0u;
	u = check_collisions_2p();
	window_bank = 0x13u;
	set_lines(window_bank);
	stage_scroll(u);
	request_absent_player_palettes();
	return left_caller;
}

/* Stage 1's closing scene (bank 1F's actor script and bank 12's) until scene_running is cleared, then
   the sound stopped, the sprites cleared and the next step */
void stage_1_end_phase_2pj(uint16_t controls_port)
{
	uint32_t zero = 0, negative = 0, overflow = 0, carry = 0;
	uint16_t command = 0, u = 0;

	controls_port = run_list_1_objects_2pj(controls_port);
	controls_port = run_child_objects_2pj(controls_port);
	window_bank = 0x1Fu;
	set_lines(window_bank);
	controls_port = story_stage_1_end(controls_port);
	scene_running = 1u;
	window_bank = 0x12u;
	set_lines(window_bank);
	stage_1_end(controls_port);
	if (scene_running != 0u)
	{
		u = check_collisions_2p();
		window_bank = 0x13u;
		set_lines(window_bank);
		stage_scroll(u);
		request_absent_player_palettes();
		return;
	}
	command = 0u;
	queue_sound_always_2pj(command, &zero, &negative, &overflow, &carry);
	clear_sprites();
	game_step++;
	step_phase = 0u;
	step_subphase = 0u;
	step_countdown = 0u;
	u = check_collisions_2p();
	window_bank = 0x13u;
	set_lines(window_bank);
	stage_scroll(u);
	request_absent_player_palettes();
}
