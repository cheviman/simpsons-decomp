/**
 *    Name:        stages/stage_3.c
 *    Description: stage 3: the forest, then the Springfield Discount Cemetery
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-11-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Step 6, stage 3's first part (the forest, map scene 86), by step_phase */
uint32_t step_stage_3_forest_4p(uint16_t controls_port)
{
	uint32_t left_caller = 0;

	switch ((int8_t)(uint8_t)((uint32_t)step_phase << 1))
	{
	case 0:
		left_caller = 0u;
		stage_3_forest_setup_4p();
		return left_caller;
	case 2:
		left_caller = 0u;
		stage_3_forest_title(controls_port);
		return left_caller;
	case 4:
		left_caller = 0u;
		return stage_3_forest_begin_4p(controls_port, left_caller);
	case 6:
		left_caller = 0u;
		stage_3_forest_opening();
		return left_caller;
	case 8:
		left_caller = 0u;
		return stage_3_forest_play_4p(left_caller);
	case 10:
		left_caller = 0u;
		return stage_3_forest_cleared_4p(left_caller);
	case 12:
		left_caller = 0u;
		stage_3_forest_over_4p();
		return left_caller;
	case 14:
		left_caller = 0u;
		return stage_3_forest_exit_4p(left_caller);
	case 16:
		return stage_3_forest_end_phase_4p();
	case 18:
		left_caller = 0u;
		stage_3_cemetery_setup_4p();
		return left_caller;
	case 20:
		left_caller = 0u;
		return stage_3_cemetery_begin_4p(controls_port, left_caller);
	case 22:
		left_caller = 0u;
		stage_3_cemetery_opening();
		return left_caller;
	case 24:
		left_caller = 0u;
		return stage_3_cemetery_play_4p(left_caller);
	case 26:
		left_caller = 0u;
		stage_3_cemetery_over();
		return left_caller;
	case 28:
		left_caller = 0u;
		return stage_3_cemetery_exit_4p(left_caller);
	case 30:
		left_caller = 0u;
		return stage_3_cemetery_end_phase_4p(controls_port, left_caller);
	case 32:
		left_caller = 0u;
		stage_4_setup_4p();
		return left_caller;
	case 34:
		left_caller = 0u;
		stage_4_title(controls_port);
		return left_caller;
	case 36:
		left_caller = 0u;
		return stage_4_begin_4p(controls_port, left_caller);
	case 38:
		left_caller = 0u;
		stage_4_opening();
		return left_caller;
	case 40:
		left_caller = 0u;
		return stage_4_play_4p(left_caller);
	case 42:
		left_caller = 0u;
		stage_4_over();
		return left_caller;
	case 44:
		left_caller = 0u;
		return stage_4_exit_4p(left_caller);
	case 46:
		left_caller = 0u;
		return stage_4_end_phase_4p(left_caller);
	case 48:
		left_caller = 0u;
		stage_5_setup_4p();
		return left_caller;
	case 50:
		left_caller = 0u;
		stage_5_title(controls_port);
		return left_caller;
	case 52:
		left_caller = 0u;
		return stage_5_begin_4p(controls_port, left_caller);
	case 54:
		left_caller = 0u;
		stage_5_opening();
		return left_caller;
	case 56:
		left_caller = 0u;
		return stage_5_play_4p(left_caller);
	case 58:
		left_caller = 0u;
		stage_5_over();
		return left_caller;
	case 60:
		left_caller = 0u;
		return stage_5_exit_4p(left_caller);
	case 62:
		left_caller = 0u;
		stage_5_closing_scene_4p(controls_port);
		return left_caller;
	case 64:
		left_caller = 0u;
		stage_5_end_phase_4p(controls_port);
		return left_caller;
	case 66:
		left_caller = 0u;
		stage_6_setup_4p();
		return left_caller;
	case 68:
		left_caller = 0u;
		stage_6_title(controls_port);
		return left_caller;
	case 70:
		left_caller = 0u;
		return stage_6_begin_4p(controls_port, left_caller);
	case 72:
		left_caller = 0u;
		stage_6_opening();
		return left_caller;
	case 74:
		left_caller = 0u;
		return stage_6_play_4p(left_caller);
	case 76:
		left_caller = 0u;
		stage_6_over();
		return left_caller;
	case 78:
		left_caller = 0u;
		return stage_6_exit_4p(left_caller);
	case 80:
		left_caller = 0u;
		stage_6_closing_scene_4p(controls_port);
		return left_caller;
	case 82:
		left_caller = 0u;
		stage_6_end_phase_4p(controls_port);
		return left_caller;
	case 84:
		left_caller = 0u;
		bonus_2_setup();
		return left_caller;
	case 86:
		left_caller = 0u;
		bonus_2_draw();
		return left_caller;
	case 88:
		left_caller = 0u;
		bonus_2_intro_phase_4p();
		return left_caller;
	case 90:
		left_caller = 0u;
		bonus_2_run_4p();
		return left_caller;
	case 92:
		left_caller = 0u;
		bonus_2_wait();
		return left_caller;
	case 94:
		left_caller = 0u;
		bonus_2_end_phase(controls_port);
		return left_caller;
	case 96:
		left_caller = 0u;
		stage_7_setup_4p();
		return left_caller;
	case 98:
		left_caller = 0u;
		stage_7_title(controls_port);
		return left_caller;
	case 100:
		left_caller = 0u;
		return stage_7_begin_4p(controls_port, left_caller);
	case 102:
		left_caller = 0u;
		stage_7_opening();
		return left_caller;
	case 104:
		left_caller = 0u;
		return stage_7_play_4p(left_caller);
	case 106:
		left_caller = 0u;
		stage_7_over();
		return left_caller;
	case 108:
		left_caller = 0u;
		return stage_7_exit_4p(left_caller);
	case 110:
		left_caller = 0u;
		return stage_7_closing_scene_4p(controls_port, left_caller);
	case 112:
		left_caller = 0u;
		return stage_7_end_phase_4p(controls_port, left_caller);
	case 114:
		left_caller = 0u;
		stage_8_setup_4p();
		return left_caller;
	case 116:
		left_caller = 0u;
		stage_8_title(controls_port);
		return left_caller;
	case 118:
		left_caller = 0u;
		stage_8_entrance(controls_port);
		return left_caller;
	case 120:
		left_caller = 0u;
		return stage_8_begin_4p(controls_port, left_caller);
	case 122:
		left_caller = 0u;
		stage_8_opening_4p();
		return left_caller;
	case 124:
		left_caller = 0u;
		return stage_8_play_4p(left_caller);
	case 126:
		left_caller = 0u;
		return stage_8_first_part_exit_4p(left_caller);
	case -6:
		left_caller = 0u;
		stage_2_after_boss_4p();
		return left_caller;
	case -4:
		left_caller = 0u;
		stage_2_closing_scene_4p();
		return left_caller;
	case -2:
		left_caller = 0u;
		stage_2_end_phase_4p(controls_port);
		return left_caller;
	}
	unreachable();
}

/* Step 6, stage 3's first part (the forest, map scene 86), by step_phase */
uint32_t step_stage_3_forest_2p(uint16_t controls_port)
{
	uint32_t left_caller = 0;

	switch ((int8_t)(uint8_t)((uint32_t)step_phase << 1))
	{
	case 0:
		left_caller = 0u;
		stage_3_forest_setup_2p();
		return left_caller;
	case 2:
		left_caller = 0u;
		stage_3_forest_title(controls_port);
		return left_caller;
	case 4:
		left_caller = 0u;
		return stage_3_forest_begin_2p(controls_port, left_caller);
	case 6:
		left_caller = 0u;
		stage_3_forest_opening();
		return left_caller;
	case 8:
		left_caller = 0u;
		return stage_3_forest_play_4p(left_caller);
	case 10:
		left_caller = 0u;
		return stage_3_forest_cleared_2p(left_caller);
	case 12:
		left_caller = 0u;
		stage_3_forest_over_2p();
		return left_caller;
	case 14:
		left_caller = 0u;
		return stage_3_forest_exit_2p(left_caller);
	case 16:
		return stage_3_forest_end_phase_2p();
	case 18:
		left_caller = 0u;
		stage_3_cemetery_setup_2p();
		return left_caller;
	case 20:
		left_caller = 0u;
		return stage_3_cemetery_begin_4p(controls_port, left_caller);
	case 22:
		left_caller = 0u;
		stage_3_cemetery_opening();
		return left_caller;
	case 24:
		left_caller = 0u;
		return stage_3_cemetery_play_4p(left_caller);
	case 26:
		left_caller = 0u;
		stage_3_cemetery_over();
		return left_caller;
	case 28:
		left_caller = 0u;
		return stage_3_cemetery_exit_4p(left_caller);
	case 30:
		left_caller = 0u;
		return stage_3_cemetery_end_phase_2p(controls_port, left_caller);
	case 32:
		left_caller = 0u;
		stage_4_setup_2p();
		return left_caller;
	case 34:
		left_caller = 0u;
		stage_4_title(controls_port);
		return left_caller;
	case 36:
		left_caller = 0u;
		return stage_4_begin_2p(controls_port, left_caller);
	case 38:
		left_caller = 0u;
		stage_4_opening();
		return left_caller;
	case 40:
		left_caller = 0u;
		return stage_4_play_4p(left_caller);
	case 42:
		left_caller = 0u;
		stage_4_over();
		return left_caller;
	case 44:
		left_caller = 0u;
		return stage_4_exit_4p(left_caller);
	case 46:
		left_caller = 0u;
		return stage_4_end_phase_2p(left_caller);
	case 48:
		left_caller = 0u;
		stage_5_setup_2p();
		return left_caller;
	case 50:
		left_caller = 0u;
		stage_5_title(controls_port);
		return left_caller;
	case 52:
		left_caller = 0u;
		return stage_5_begin_2p(controls_port, left_caller);
	case 54:
		left_caller = 0u;
		stage_5_opening();
		return left_caller;
	case 56:
		left_caller = 0u;
		return stage_5_play_4p(left_caller);
	case 58:
		left_caller = 0u;
		stage_5_over();
		return left_caller;
	case 60:
		left_caller = 0u;
		return stage_5_exit_2p(left_caller);
	case 62:
		left_caller = 0u;
		stage_5_closing_scene_2p(controls_port);
		return left_caller;
	case 64:
		left_caller = 0u;
		stage_5_end_phase_4p(controls_port);
		return left_caller;
	case 66:
		left_caller = 0u;
		stage_6_setup_2p();
		return left_caller;
	case 68:
		left_caller = 0u;
		stage_6_title(controls_port);
		return left_caller;
	case 70:
		left_caller = 0u;
		return stage_6_begin_2p(controls_port, left_caller);
	case 72:
		left_caller = 0u;
		stage_6_opening();
		return left_caller;
	case 74:
		left_caller = 0u;
		return stage_6_play_4p(left_caller);
	case 76:
		left_caller = 0u;
		stage_6_over();
		return left_caller;
	case 78:
		left_caller = 0u;
		return stage_6_exit_4p(left_caller);
	case 80:
		left_caller = 0u;
		stage_6_closing_scene_2p(controls_port);
		return left_caller;
	case 82:
		left_caller = 0u;
		stage_6_end_phase_4p(controls_port);
		return left_caller;
	case 84:
		left_caller = 0u;
		bonus_2_setup();
		return left_caller;
	case 86:
		left_caller = 0u;
		bonus_2_draw();
		return left_caller;
	case 88:
		left_caller = 0u;
		bonus_2_intro_phase_2p();
		return left_caller;
	case 90:
		left_caller = 0u;
		bonus_2_run_2p();
		return left_caller;
	case 92:
		left_caller = 0u;
		bonus_2_wait();
		return left_caller;
	case 94:
		left_caller = 0u;
		bonus_2_end_phase(controls_port);
		return left_caller;
	case 96:
		left_caller = 0u;
		stage_7_setup_2p();
		return left_caller;
	case 98:
		left_caller = 0u;
		stage_7_title(controls_port);
		return left_caller;
	case 100:
		left_caller = 0u;
		return stage_7_begin_2p(controls_port, left_caller);
	case 102:
		left_caller = 0u;
		stage_7_opening();
		return left_caller;
	case 104:
		left_caller = 0u;
		return stage_7_play_4p(left_caller);
	case 106:
		left_caller = 0u;
		stage_7_over();
		return left_caller;
	case 108:
		left_caller = 0u;
		return stage_7_exit_4p(left_caller);
	case 110:
		left_caller = 0u;
		return stage_7_closing_scene_2p(controls_port, left_caller);
	case 112:
		left_caller = 0u;
		return stage_7_end_phase_4p(controls_port, left_caller);
	case 114:
		left_caller = 0u;
		stage_8_setup_2p();
		return left_caller;
	case 116:
		left_caller = 0u;
		stage_8_title(controls_port);
		return left_caller;
	case 118:
		left_caller = 0u;
		stage_8_entrance(controls_port);
		return left_caller;
	case 120:
		left_caller = 0u;
		return stage_8_begin_2p(controls_port, left_caller);
	case 122:
		left_caller = 0u;
		stage_8_opening_2p();
		return left_caller;
	case 124:
		left_caller = 0u;
		return stage_8_play_4p(left_caller);
	case 126:
		left_caller = 0u;
		return stage_8_first_part_exit_4p(left_caller);
	case -66:
		return step_stage_6_2p(controls_port);
	case -64:
		return step_bonus_2_2p(controls_port);
	case -62:
		return step_stage_7_2p(controls_port);
	case -60:
		left_caller = 0u;
		step_story_4();
		return left_caller;
	case -58:
		return step_stage_8_2p(controls_port);
	case -56:
		return step_ending_4p(controls_port);
	case -54:
		left_caller = 0u;
		portraits_start_2p(controls_port);
		return left_caller;
	case -52:
		left_caller = 0u;
		portraits_run_2p(controls_port);
		return left_caller;
	case -50:
		left_caller = 0u;
		portraits_wait_2p(controls_port);
		return left_caller;
	case -48:
		left_caller = 0u;
		story_1_start();
		return left_caller;
	case -46:
		left_caller = 0u;
		story_1_wait_layers();
		return left_caller;
	case -44:
		left_caller = 0u;
		story_1_run_2p(controls_port);
		return left_caller;
	case -42:
		left_caller = 0u;
		stage_1_setup_2p();
		return left_caller;
	case -40:
		left_caller = 0u;
		stage_1_title(controls_port);
		return left_caller;
	case -38:
		left_caller = 0u;
		return stage_1_begin_4p(controls_port, left_caller);
	case -36:
		left_caller = 0u;
		stage_1_opening();
		return left_caller;
	case -34:
		left_caller = 0u;
		return stage_1_play_4p(left_caller);
	case -32:
		left_caller = 0u;
		stage_1_over();
		return left_caller;
	case -30:
		left_caller = 0u;
		return stage_1_exit_4p(left_caller);
	case -28:
		left_caller = 0u;
		return stage_1_end_phase_2p(controls_port, left_caller);
	case -26:
		left_caller = 0u;
		bonus_1_setup();
		return left_caller;
	case -24:
		left_caller = 0u;
		bonus_1_draw();
		return left_caller;
	case -22:
		left_caller = 0u;
		bonus_1_intro_phase_2p();
		return left_caller;
	case -20:
		left_caller = 0u;
		bonus_1_run_2p();
		return left_caller;
	case -18:
		left_caller = 0u;
		bonus_1_end_phase();
		return left_caller;
	case -16:
		left_caller = 0u;
		stage_2_setup_2p();
		return left_caller;
	case -14:
		left_caller = 0u;
		stage_2_title(controls_port);
		return left_caller;
	case -12:
		left_caller = 0u;
		return stage_2_begin_2p(controls_port, left_caller);
	case -10:
		left_caller = 0u;
		stage_2_opening();
		return left_caller;
	case -8:
		left_caller = 0u;
		return stage_2_play_4p(left_caller);
	case -6:
		left_caller = 0u;
		stage_2_after_boss_4p();
		return left_caller;
	case -4:
		left_caller = 0u;
		stage_2_closing_scene_2p();
		return left_caller;
	case -2:
		left_caller = 0u;
		stage_2_end_phase_4p(controls_port);
		return left_caller;
	}
	unreachable();
}

/* Step 6, stage 3's first part (the forest, map scene 86), by step_phase */
void step_stage_3_forest_2pj(uint16_t controls_port)
{
	for (;;)
	{
		switch ((int8_t)(uint8_t)((uint32_t)step_phase << 1))
		{
		case 0:
			stage_3_forest_setup_2p();
			return;
		case 2:
			stage_3_forest_title(controls_port);
			return;
		case 4:
			stage_3_forest_begin_2pj(controls_port);
			return;
		case 6:
			stage_3_forest_opening();
			return;
		case 8:
			stage_3_forest_play_2pj();
			return;
		case 10:
			stage_3_forest_cleared_2pj();
			return;
		case 12:
			stage_3_forest_over_2p();
			return;
		case 14:
			stage_3_forest_exit_2pj();
			return;
		case 16:
			stage_3_forest_end_phase_2pj();
			return;
		case 18:
			stage_3_cemetery_setup_2p();
			return;
		case 20:
			stage_3_cemetery_begin_2pj(controls_port);
			return;
		case 22:
			stage_3_cemetery_opening();
			return;
		case 24:
			stage_3_cemetery_play_2pj();
			return;
		case 26:
			stage_3_cemetery_over();
			return;
		case 28:
			stage_3_cemetery_exit_2pj();
			return;
		case 30:
			stage_3_cemetery_end_phase_2pj(controls_port);
			return;
		case 32:
			stage_4_setup_2p();
			return;
		case 34:
			stage_4_title(controls_port);
			return;
		case 36:
			stage_4_begin_2pj(controls_port);
			return;
		case 38:
			stage_4_opening();
			return;
		case 40:
			stage_4_play_2pj();
			return;
		case 42:
			stage_4_over();
			return;
		case 44:
			stage_4_exit_2pj();
			return;
		case 46:
			stage_4_end_phase_2pj();
			return;
		case 48:
			stage_5_setup_2p();
			return;
		case 50:
			stage_5_title(controls_port);
			return;
		case 52:
			stage_5_begin_2pj(controls_port);
			return;
		case 54:
			stage_5_opening();
			return;
		case 56:
			stage_5_play_2pj();
			return;
		case 58:
			stage_5_over();
			return;
		case 60:
			stage_5_exit_2pj();
			return;
		case 62:
			stage_5_closing_scene_2p(controls_port);
			return;
		case 64:
			stage_5_end_phase_2pj(controls_port);
			return;
		case 66:
			stage_6_setup_2p();
			return;
		case 68:
			stage_6_title(controls_port);
			return;
		case 70:
			stage_6_begin_2pj(controls_port);
			return;
		case 72:
			stage_6_opening();
			return;
		case 74:
			stage_6_play_2pj();
			return;
		case 76:
			stage_6_over();
			return;
		case 78:
			stage_6_exit_2pj();
			return;
		case 80:
			stage_6_closing_scene_2pj();
			return;
		case 82:
			sub_07A998(controls_port);
			return;
		case 84:
			stage_6_end_phase_2pj(controls_port);
			return;
		case 86:
			bonus_2_setup();
			return;
		case 88:
			bonus_2_draw();
			return;
		case 90:
			bonus_2_intro_phase_2pj();
			return;
		case 92:
			bonus_2_run_2p();
			return;
		case 94:
			bonus_2_wait();
			return;
		case 96:
			bonus_2_end_phase(controls_port);
			return;
		case 98:
			stage_7_setup_2p();
			return;
		case 100:
			stage_7_title(controls_port);
			return;
		case 102:
			stage_7_begin_2pj(controls_port);
			return;
		case 104:
			stage_7_opening();
			return;
		case 106:
			stage_7_play_2pj();
			return;
		case 108:
			stage_7_over();
			return;
		case 110:
			stage_7_exit_2pj();
			return;
		case 112:
			stage_7_closing_scene_2pj(controls_port);
			return;
		case 114:
			stage_7_end_phase_2pj(controls_port);
			return;
		case 116:
			stage_8_setup_2p();
			return;
		case 118:
			stage_8_title(controls_port);
			return;
		case 120:
			stage_8_entrance(controls_port);
			return;
		case 122:
			stage_8_begin_2pj(controls_port);
			return;
		case 124:
			stage_8_opening_2p();
			return;
		case 126:
			break;
		case -104:
			game_start_phase_2pj(controls_port);
			return;
		case -102:
			game_run_step_2pj(controls_port);
			return;
		case -100:
		case -94:
			game_continue_phase_2p();
			return;
		case -98:
			game_over_phase_2pj(controls_port);
			return;
		case -96:
			name_entry_phase_2pj(controls_port);
			return;
		case -92:
			game_start_clear_2pj();
			return;
		case -90:
			game_start_palettes(controls_port);
			return;
		case -88:
			step_portraits_2pj(controls_port);
			return;
		case -86:
			step_story_1_2pj(controls_port);
			return;
		case -84:
			step_stage_1_2pj(controls_port);
			return;
		case -82:
			step_bonus_1_2pj(controls_port);
			return;
		case -80:
			step_stage_2_2pj(controls_port);
			return;
		case -78:
			step_story_2();
			return;
		case -76:
			continue;
		case -74:
			step_stage_3_cemetery_2pj(controls_port);
			return;
		case -72:
			step_stage_4_2pj(controls_port);
			return;
		case -70:
			step_stage_5_2pj(controls_port);
			return;
		case -68:
			step_story_3();
			return;
		case -66:
			step_stage_6_2pj(controls_port);
			return;
		case -64:
			step_bonus_2_2pj(controls_port);
			return;
		case -62:
			step_stage_7_2pj(controls_port);
			return;
		case -60:
			step_story_4();
			return;
		case -58:
			step_stage_8_2pj(controls_port);
			return;
		case -56:
			step_ending_2pj(controls_port);
			return;
		case -54:
			portraits_start_2p(controls_port);
			return;
		case -52:
			portraits_run_2p(controls_port);
			return;
		case -50:
			portraits_wait_2p(controls_port);
			return;
		case -48:
			story_1_start();
			return;
		case -46:
			story_1_wait_layers();
			return;
		case -44:
			story_1_run_2p(controls_port);
			return;
		case -42:
			stage_1_setup_2p();
			return;
		case -40:
			stage_1_title(controls_port);
			return;
		case -38:
			stage_1_begin_2pj(controls_port);
			return;
		case -36:
			stage_1_opening();
			return;
		case -34:
			stage_1_play_2pj();
			return;
		case -32:
			stage_1_over();
			return;
		case -30:
			stage_1_exit_2pj();
			return;
		case -28:
			stage_1_end_phase_2pj(controls_port);
			return;
		case -26:
			bonus_1_setup();
			return;
		case -24:
			bonus_1_draw();
			return;
		case -22:
			bonus_1_intro_phase_2pj();
			return;
		case -20:
			bonus_1_run_2p();
			return;
		case -18:
			bonus_1_end_phase();
			return;
		case -16:
			stage_2_setup_2p();
			return;
		case -14:
			stage_2_title(controls_port);
			return;
		case -12:
			stage_2_begin_2pj(controls_port);
			return;
		case -10:
			stage_2_opening();
			return;
		case -8:
			stage_2_play_2pj();
			return;
		case -6:
			stage_2_after_boss_2pj();
			return;
		case -4:
			stage_2_closing_scene_2p();
			return;
		case -2:
			stage_2_end_phase_2pj(controls_port);
			return;
		}
		break;
	}
	stage_8_play_2pj();
}

/* The forest's setup: the gauges hidden, the screen and the scene's variables cleared, the sound
   stopped, its stage entry and the step's scene */
void stage_3_forest_setup_4p(void)
{
	uint16_t command = 0;

	gauges_shown = 0u;
	clear_sprites();
	clear_tile_layers_4p();
	reset_for_stage();
	command = 0u;
	queue_sound_always_4p(command);
	window_bank = 0x13u;
	set_lines(window_bank);
	stage_record_entry = stage_slots[3].record;
	set_step_scene();
	step_phase++;
}

/* The forest's setup: the gauges hidden, the screen and the scene's variables cleared, the sound
   stopped, its stage entry and the step's scene */
void stage_3_forest_setup_2p(void)
{
	stage_setup_start();
	window_bank = 0x13u;
	set_lines(window_bank);
	stage_record_entry = stage_slots[3].record;
	set_step_scene();
	step_phase++;
}

/* Stage 3's title card, run by bank 13 */
void stage_3_forest_title(uint16_t controls_port)
{
	window_bank = 0x13u;
	set_lines(window_bank);
	stage_title_card(controls_port);
}

/* The forest's start: its palettes and palette effect, scroll and music, map scene 86 on both layers,
   its spawns and objects, stage_players */
uint32_t stage_3_forest_begin_4p(uint16_t palette_job, uint32_t left_caller)
{
	uint16_t ignored16 = 0, ignored16_2 = 0, layer_and_columns = 0, request = 0, scroll_x = 0, scroll_y = 0;

	scroll_x = 0u;
	set_scroll_x(scroll_x);
	scroll_y = 0u;
	set_scroll_y(scroll_y);
	palette_request_kind = 1u;
	request = 0xF85u;
	palette_job = palette_request_4p(palette_job, request);
	palette_request_kind = 2u;
	request = 0u;
	palette_request_4p(palette_job, request);
	play_stage_music();
	io_write8(colour_bases_back_sprites_fixed, 0x3Fu);
	io_write8(colour_bases_layers_a_b, 0x36u);
	map_scene = 0x86u;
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

/* The forest's start: its palettes and palette effect, scroll and music, map scene 86 on both layers,
   its spawns and objects, stage_players */
uint32_t stage_3_forest_begin_2p(uint16_t palette_job, uint32_t left_caller)
{
	uint16_t ignored16 = 0, ignored16_2 = 0, layer_and_columns = 0, request = 0;

	reset_scroll();
	palette_request_kind = 1u;
	request = 0xF85u;
	palette_job = palette_request_2p(palette_job, request);
	palette_request_kind = 2u;
	request = 0u;
	palette_request_2p(palette_job, request);
	play_stage_music();
	io_write8(colour_bases_back_sprites_fixed, 0x3Fu);
	io_write8(colour_bases_layers_a_b, 0x36u);
	map_scene = 0x86u;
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

/* The forest's start: its palettes and palette effect, scroll and music, map scene 86 on both layers,
   its spawns and objects, stage_players */
void stage_3_forest_begin_2pj(uint16_t palette_job)
{
	uint16_t ignored16 = 0, ignored16_2 = 0, layer_and_columns = 0, request = 0;

	reset_scroll();
	palette_request_kind = 1u;
	request = 0xF85u;
	palette_job = palette_request_2pj(palette_job, request);
	palette_request_kind = 2u;
	request = 0u;
	palette_request_2pj(palette_job, request);
	play_stage_music();
	io_write8(colour_bases_back_sprites_fixed, 0x3Fu);
	io_write8(colour_bases_layers_a_b, 0x36u);
	map_scene = 0x86u;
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

/* The forest's opening, its scene's routine */
void stage_3_forest_opening(void)
{
	stage_opening();
}

/* A frame of the forest's play; on stage_cue a white flash with a tile picture, the second object list
   cleared and the next phase */
uint32_t stage_3_forest_play_4p(uint32_t left_caller)
{
	uint16_t effect_then_picture = 0, u = 0;

	stage_play_frame_4p_2p(&u, &left_caller);
	if (stage_cue == 0u)
		return left_caller;
	stage_cue_timer = 8u;
	palette_request_kind = 6u;
	effect_then_picture = 0xE08u;
	palette_request_4p_2p(u, effect_then_picture);
	effect_then_picture &= 0xFFu;
	draw_tile_picture(effect_then_picture);
	clear_list_1_objects();
	step_phase++;
	return left_caller;
}

/* A frame of the forest's play; on stage_cue a white flash with a tile picture, the second object list
   cleared and the next phase */
void stage_3_forest_play_2pj(void)
{
	uint16_t effect_then_picture = 0, u = 0;

	u = stage_play_frame_2pj();
	if (stage_cue == 0u)
		return;
	stage_cue_timer = 8u;
	palette_request_kind = 6u;
	effect_then_picture = 0xE08u;
	palette_request_2pj(u, effect_then_picture);
	effect_then_picture &= 0xFFu;
	draw_tile_picture(effect_then_picture);
	clear_list_1_objects_2p();
	step_phase++;
}

/* A frame of the forest's play after the flash: the picture erased after stage_cue_timer's frames; with
   boss_beaten the stage is over and the next phase starts */
uint32_t stage_3_forest_cleared_4p(uint32_t left_caller)
{
	uint16_t ignored16 = 0, picture_number = 0;
	uint8_t cue_wait = 0;

	stage_play_frame_4p(&ignored16, &left_caller);
	if (stage_cue != 0u)
	{
		cue_wait = stage_cue_timer;
		stage_cue_timer = cue_wait - 1u;
		if (cue_wait != 1u)
		{
			if (boss_beaten != 0u)
			{
				io_write8(players_stop_request, 1u);
				step_phase++;
			}
			update_players_4p();
			return left_caller;
		}
		picture_number = 0x8000u;
		draw_tile_picture(picture_number);
		stage_cue = 0u;
	}
	if (boss_beaten != 0u)
	{
		io_write8(players_stop_request, 1u);
		step_phase++;
	}
	update_players_4p();
	return left_caller;
}

/* A frame of the forest's play after the flash: the picture erased after stage_cue_timer's frames; with
   boss_beaten the stage is over and the next phase starts */
uint32_t stage_3_forest_cleared_2p(uint32_t left_caller)
{
	uint16_t ignored16 = 0, picture_number = 0;
	uint8_t cue_wait = 0;

	stage_play_frame_2p(&ignored16, &left_caller);
	if (stage_cue != 0u)
	{
		cue_wait = stage_cue_timer;
		stage_cue_timer = cue_wait - 1u;
		if (cue_wait != 1u)
		{
			if (boss_beaten != 0u)
			{
				io_write8(players_stop_request, 1u);
				step_phase++;
			}
			request_absent_player_palettes();
			return left_caller;
		}
		picture_number = 0x8000u;
		draw_tile_picture(picture_number);
		stage_cue = 0u;
	}
	if (boss_beaten != 0u)
	{
		io_write8(players_stop_request, 1u);
		step_phase++;
	}
	request_absent_player_palettes();
	return left_caller;
}

/* A frame of the forest's play after the flash: the picture erased after stage_cue_timer's frames; with
   boss_beaten the stage is over and the next phase starts */
void stage_3_forest_cleared_2pj(void)
{
	uint16_t picture_number = 0;
	uint8_t cue_wait = 0;

	stage_play_frame_2pj();
	if (stage_cue != 0u)
	{
		cue_wait = stage_cue_timer;
		stage_cue_timer = cue_wait - 1u;
		if (cue_wait != 1u)
		{
			if (boss_beaten != 0u)
			{
				io_write8(players_stop_request, 1u);
				step_phase++;
			}
			request_absent_player_palettes();
			return;
		}
		picture_number = 0x8000u;
		draw_tile_picture(picture_number);
		stage_cue = 0u;
	}
	if (boss_beaten != 0u)
	{
		io_write8(players_stop_request, 1u);
		step_phase++;
	}
	request_absent_player_palettes();
}

/* The forest over: its end music, the enemies cleared */
void stage_3_forest_over_4p(void)
{
	uint16_t command = 0;

	command = 0x9400u;
	queue_sound_unless_attract_4p(command);
	clear_enemy_objects_4p();
	step_phase++;
	update_players_4p();
}

/* The forest over: its end music, the enemies cleared */
void stage_3_forest_over_2p(void)
{
	uint16_t command = 0;

	command = 0x9400u;
	queue_sound_unless_attract(command);
	clear_enemy_objects_2p();
	step_phase++;
	request_absent_player_palettes();
}

/* The forest's players leaving, with the hits */
uint32_t stage_3_forest_exit_4p(uint32_t left_caller)
{
	uint32_t carry = 0;
	uint16_t ignored16 = 0;

	stage_players_exit_4p(&ignored16, &left_caller, &carry);
	check_collisions_4p();
	update_players_4p();
	return left_caller;
}

/* The forest's players leaving, with the hits */
uint32_t stage_3_forest_exit_2p(uint32_t left_caller)
{
	uint32_t carry = 0;
	uint16_t ignored16 = 0;

	stage_players_exit_2p(&ignored16, &left_caller, &carry);
	check_collisions_2p();
	request_absent_player_palettes();
	return left_caller;
}

/* The forest's players leaving, with the hits */
void stage_3_forest_exit_2pj(void)
{
	uint32_t carry = 0;
	uint16_t ignored16 = 0;

	stage_players_exit_2pj(&ignored16, &carry);
	check_collisions_2p();
	request_absent_player_palettes();
}

/* The forest's end: three object lists run until one of their objects clears scene_running; then the
   sound stopped, the sprites cleared and the next step (the cemetery) */
uint32_t stage_3_forest_end_phase_4p(void)
{
	uint16_t cleared_steps = 0, command = 0, ignored16 = 0;
	uint32_t ignored = 0, left_caller = 0;

	scene_running = 1u;
	run_list_1_objects_4p(&ignored16, &ignored);
	run_child_objects_4p(ignored16);
	run_stage_event();
	if (scene_running != 0u)
	{
		check_collisions_4p();
		update_players_4p();
		left_caller = 0u;
		return left_caller;
	}
	command = 0u;
	queue_sound_always_4p(command);
	clear_sprites();
	game_step++;
	cleared_steps = 0u;
	step_phase = 0u;
	return stage_3_forest_end_phase_tail_4p(cleared_steps);
}

/* The forest's end: three object lists run until one of their objects clears scene_running; then the
   sound stopped, the sprites cleared and the next step (the cemetery) */
uint32_t stage_3_forest_end_phase_2p(void)
{
	uint16_t cleared_steps = 0, command = 0, ignored16 = 0;
	uint32_t ignored = 0, left_caller = 0;

	scene_running = 1u;
	run_list_1_objects_4p(&ignored16, &ignored);
	run_child_objects_4p(ignored16);
	run_stage_event();
	if (scene_running != 0u)
	{
		check_collisions_2p();
		request_absent_player_palettes();
		left_caller = 0u;
		return left_caller;
	}
	command = 0u;
	queue_sound_always_4p(command);
	clear_sprites();
	game_step++;
	cleared_steps = 0u;
	step_phase = 0u;
	return stage_3_forest_end_phase_tail_2p(cleared_steps);
}

/* The forest's end: three object lists run until one of their objects clears scene_running; then the
   sound stopped, the sprites cleared and the next step (the cemetery) */
void stage_3_forest_end_phase_2pj(void)
{
	uint32_t zero = 0, negative = 0, overflow = 0, carry = 0;
	uint16_t command = 0, ignored16 = 0;

	scene_running = 1u;
	run_list_1_objects_2pj(0u);
	run_child_objects_2pj(ignored16);
	run_stage_event();
	if (scene_running != 0u)
	{
		check_collisions_2p();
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
	check_collisions_2p();
	request_absent_player_palettes();
}

/* The end of stage_3_forest_end_phase: step_subphase cleared, the hits and the players' handling */
uint32_t stage_3_forest_end_phase_tail_4p(uint16_t subphase_and_countdown)
{
	uint32_t left_caller = 0;

	step_subphase = (uint8_t)(subphase_and_countdown >> 8u);
	step_countdown = (uint8_t)subphase_and_countdown;
	check_collisions_4p();
	update_players_4p();
	left_caller = 1u;
	return left_caller;
}

/* The end of stage_3_forest_end_phase: step_subphase cleared, the hits and the players' handling */
uint32_t stage_3_forest_end_phase_tail_2p(uint16_t subphase_and_countdown)
{
	uint32_t left_caller = 0;

	step_subphase = (uint8_t)(subphase_and_countdown >> 8u);
	step_countdown = (uint8_t)subphase_and_countdown;
	check_collisions_2p();
	request_absent_player_palettes();
	left_caller = 1u;
	return left_caller;
}

/* Step 7, stage 3's second part (the Springfield Discount Cemetery, map scene 87), by step_phase */
uint32_t step_stage_3_cemetery_4p(uint16_t controls_port)
{
	uint32_t left_caller = 0;

	switch ((int8_t)(uint8_t)((uint32_t)step_phase << 1))
	{
	case 0:
		left_caller = 0u;
		stage_3_cemetery_setup_4p();
		return left_caller;
	case 2:
		left_caller = 0u;
		return stage_3_cemetery_begin_4p(controls_port, left_caller);
	case 4:
		left_caller = 0u;
		stage_3_cemetery_opening();
		return left_caller;
	case 6:
		left_caller = 0u;
		return stage_3_cemetery_play_4p(left_caller);
	case 8:
		left_caller = 0u;
		stage_3_cemetery_over();
		return left_caller;
	case 10:
		left_caller = 0u;
		return stage_3_cemetery_exit_4p(left_caller);
	case 12:
		left_caller = 0u;
		return stage_3_cemetery_end_phase_4p(controls_port, left_caller);
	case 14:
		left_caller = 0u;
		stage_4_setup_4p();
		return left_caller;
	case 16:
		left_caller = 0u;
		stage_4_title(controls_port);
		return left_caller;
	case 18:
		left_caller = 0u;
		return stage_4_begin_4p(controls_port, left_caller);
	case 20:
		left_caller = 0u;
		stage_4_opening();
		return left_caller;
	case 22:
		left_caller = 0u;
		return stage_4_play_4p(left_caller);
	case 24:
		left_caller = 0u;
		stage_4_over();
		return left_caller;
	case 26:
		left_caller = 0u;
		return stage_4_exit_4p(left_caller);
	case 28:
		left_caller = 0u;
		return stage_4_end_phase_4p(left_caller);
	case 30:
		left_caller = 0u;
		stage_5_setup_4p();
		return left_caller;
	case 32:
		left_caller = 0u;
		stage_5_title(controls_port);
		return left_caller;
	case 34:
		left_caller = 0u;
		return stage_5_begin_4p(controls_port, left_caller);
	case 36:
		left_caller = 0u;
		stage_5_opening();
		return left_caller;
	case 38:
		left_caller = 0u;
		return stage_5_play_4p(left_caller);
	case 40:
		left_caller = 0u;
		stage_5_over();
		return left_caller;
	case 42:
		left_caller = 0u;
		return stage_5_exit_4p(left_caller);
	case 44:
		left_caller = 0u;
		stage_5_closing_scene_4p(controls_port);
		return left_caller;
	case 46:
		left_caller = 0u;
		stage_5_end_phase_4p(controls_port);
		return left_caller;
	case 48:
		left_caller = 0u;
		stage_6_setup_4p();
		return left_caller;
	case 50:
		left_caller = 0u;
		stage_6_title(controls_port);
		return left_caller;
	case 52:
		left_caller = 0u;
		return stage_6_begin_4p(controls_port, left_caller);
	case 54:
		left_caller = 0u;
		stage_6_opening();
		return left_caller;
	case 56:
		left_caller = 0u;
		return stage_6_play_4p(left_caller);
	case 58:
		left_caller = 0u;
		stage_6_over();
		return left_caller;
	case 60:
		left_caller = 0u;
		return stage_6_exit_4p(left_caller);
	case 62:
		left_caller = 0u;
		stage_6_closing_scene_4p(controls_port);
		return left_caller;
	case 64:
		left_caller = 0u;
		stage_6_end_phase_4p(controls_port);
		return left_caller;
	case 66:
		left_caller = 0u;
		bonus_2_setup();
		return left_caller;
	case 68:
		left_caller = 0u;
		bonus_2_draw();
		return left_caller;
	case 70:
		left_caller = 0u;
		bonus_2_intro_phase_4p();
		return left_caller;
	case 72:
		left_caller = 0u;
		bonus_2_run_4p();
		return left_caller;
	case 74:
		left_caller = 0u;
		bonus_2_wait();
		return left_caller;
	case 76:
		left_caller = 0u;
		bonus_2_end_phase(controls_port);
		return left_caller;
	case 78:
		left_caller = 0u;
		stage_7_setup_4p();
		return left_caller;
	case 80:
		left_caller = 0u;
		stage_7_title(controls_port);
		return left_caller;
	case 82:
		left_caller = 0u;
		return stage_7_begin_4p(controls_port, left_caller);
	case 84:
		left_caller = 0u;
		stage_7_opening();
		return left_caller;
	case 86:
		left_caller = 0u;
		return stage_7_play_4p(left_caller);
	case 88:
		left_caller = 0u;
		stage_7_over();
		return left_caller;
	case 90:
		left_caller = 0u;
		return stage_7_exit_4p(left_caller);
	case 92:
		left_caller = 0u;
		return stage_7_closing_scene_4p(controls_port, left_caller);
	case 94:
		left_caller = 0u;
		return stage_7_end_phase_4p(controls_port, left_caller);
	case 96:
		left_caller = 0u;
		stage_8_setup_4p();
		return left_caller;
	case 98:
		left_caller = 0u;
		stage_8_title(controls_port);
		return left_caller;
	case 100:
		left_caller = 0u;
		stage_8_entrance(controls_port);
		return left_caller;
	case 102:
		left_caller = 0u;
		return stage_8_begin_4p(controls_port, left_caller);
	case 104:
		left_caller = 0u;
		stage_8_opening_4p();
		return left_caller;
	case 106:
		left_caller = 0u;
		return stage_8_play_4p(left_caller);
	case 108:
		left_caller = 0u;
		return stage_8_first_part_exit_4p(left_caller);
	case 110:
		left_caller = 0u;
		return stage_8_story_4p(controls_port, left_caller);
	case 112:
		left_caller = 0u;
		return stage_8_robot_entrance_4p(left_caller);
	case 114:
		left_caller = 0u;
		return stage_8_final_fight_4p(left_caller);
	case 116:
		left_caller = 0u;
		stage_8_over();
		return left_caller;
	case 118:
		left_caller = 0u;
		return stage_8_exit_4p(left_caller);
	case 120:
		left_caller = 0u;
		return stage_8_closing_scene_4p(left_caller);
	case 122:
		left_caller = 0u;
		return stage_8_objects_wait_4p(left_caller);
	case 124:
		left_caller = 0u;
		return stage_8_end_phase_4p(controls_port, left_caller);
	case 126:
		left_caller = 0u;
		ending_setup_4p();
		return left_caller;
	case -24:
		left_caller = 0u;
		stage_2_after_boss_4p();
		return left_caller;
	case -22:
		left_caller = 0u;
		stage_2_closing_scene_4p();
		return left_caller;
	case -20:
		left_caller = 0u;
		stage_2_end_phase_4p(controls_port);
		return left_caller;
	case -18:
		left_caller = 0u;
		stage_3_forest_setup_4p();
		return left_caller;
	case -16:
		left_caller = 0u;
		stage_3_forest_title(controls_port);
		return left_caller;
	case -14:
		left_caller = 0u;
		return stage_3_forest_begin_4p(controls_port, left_caller);
	case -12:
		left_caller = 0u;
		stage_3_forest_opening();
		return left_caller;
	case -10:
		left_caller = 0u;
		return stage_3_forest_play_4p(left_caller);
	case -8:
		left_caller = 0u;
		return stage_3_forest_cleared_4p(left_caller);
	case -6:
		left_caller = 0u;
		stage_3_forest_over_4p();
		return left_caller;
	case -4:
		left_caller = 0u;
		return stage_3_forest_exit_4p(left_caller);
	case -2:
		return stage_3_forest_end_phase_4p();
	}
	unreachable();
}

/* Step 7, stage 3's second part (the Springfield Discount Cemetery, map scene 87), by step_phase */
uint32_t step_stage_3_cemetery_2p(uint16_t controls_port)
{
	uint32_t left_caller = 0;

	switch ((int8_t)(uint8_t)((uint32_t)step_phase << 1))
	{
	case 0:
		left_caller = 0u;
		stage_3_cemetery_setup_2p();
		return left_caller;
	case 2:
		left_caller = 0u;
		return stage_3_cemetery_begin_4p(controls_port, left_caller);
	case 4:
		left_caller = 0u;
		stage_3_cemetery_opening();
		return left_caller;
	case 6:
		left_caller = 0u;
		return stage_3_cemetery_play_4p(left_caller);
	case 8:
		left_caller = 0u;
		stage_3_cemetery_over();
		return left_caller;
	case 10:
		left_caller = 0u;
		return stage_3_cemetery_exit_4p(left_caller);
	case 12:
		left_caller = 0u;
		return stage_3_cemetery_end_phase_2p(controls_port, left_caller);
	case 14:
		left_caller = 0u;
		stage_4_setup_2p();
		return left_caller;
	case 16:
		left_caller = 0u;
		stage_4_title(controls_port);
		return left_caller;
	case 18:
		left_caller = 0u;
		return stage_4_begin_2p(controls_port, left_caller);
	case 20:
		left_caller = 0u;
		stage_4_opening();
		return left_caller;
	case 22:
		left_caller = 0u;
		return stage_4_play_4p(left_caller);
	case 24:
		left_caller = 0u;
		stage_4_over();
		return left_caller;
	case 26:
		left_caller = 0u;
		return stage_4_exit_4p(left_caller);
	case 28:
		left_caller = 0u;
		return stage_4_end_phase_2p(left_caller);
	case 30:
		left_caller = 0u;
		stage_5_setup_2p();
		return left_caller;
	case 32:
		left_caller = 0u;
		stage_5_title(controls_port);
		return left_caller;
	case 34:
		left_caller = 0u;
		return stage_5_begin_2p(controls_port, left_caller);
	case 36:
		left_caller = 0u;
		stage_5_opening();
		return left_caller;
	case 38:
		left_caller = 0u;
		return stage_5_play_4p(left_caller);
	case 40:
		left_caller = 0u;
		stage_5_over();
		return left_caller;
	case 42:
		left_caller = 0u;
		return stage_5_exit_2p(left_caller);
	case 44:
		left_caller = 0u;
		stage_5_closing_scene_2p(controls_port);
		return left_caller;
	case 46:
		left_caller = 0u;
		stage_5_end_phase_4p(controls_port);
		return left_caller;
	case 48:
		left_caller = 0u;
		stage_6_setup_2p();
		return left_caller;
	case 50:
		left_caller = 0u;
		stage_6_title(controls_port);
		return left_caller;
	case 52:
		left_caller = 0u;
		return stage_6_begin_2p(controls_port, left_caller);
	case 54:
		left_caller = 0u;
		stage_6_opening();
		return left_caller;
	case 56:
		left_caller = 0u;
		return stage_6_play_4p(left_caller);
	case 58:
		left_caller = 0u;
		stage_6_over();
		return left_caller;
	case 60:
		left_caller = 0u;
		return stage_6_exit_4p(left_caller);
	case 62:
		left_caller = 0u;
		stage_6_closing_scene_2p(controls_port);
		return left_caller;
	case 64:
		left_caller = 0u;
		stage_6_end_phase_4p(controls_port);
		return left_caller;
	case 66:
		left_caller = 0u;
		bonus_2_setup();
		return left_caller;
	case 68:
		left_caller = 0u;
		bonus_2_draw();
		return left_caller;
	case 70:
		left_caller = 0u;
		bonus_2_intro_phase_2p();
		return left_caller;
	case 72:
		left_caller = 0u;
		bonus_2_run_2p();
		return left_caller;
	case 74:
		left_caller = 0u;
		bonus_2_wait();
		return left_caller;
	case 76:
		left_caller = 0u;
		bonus_2_end_phase(controls_port);
		return left_caller;
	case 78:
		left_caller = 0u;
		stage_7_setup_2p();
		return left_caller;
	case 80:
		left_caller = 0u;
		stage_7_title(controls_port);
		return left_caller;
	case 82:
		left_caller = 0u;
		return stage_7_begin_2p(controls_port, left_caller);
	case 84:
		left_caller = 0u;
		stage_7_opening();
		return left_caller;
	case 86:
		left_caller = 0u;
		return stage_7_play_4p(left_caller);
	case 88:
		left_caller = 0u;
		stage_7_over();
		return left_caller;
	case 90:
		left_caller = 0u;
		return stage_7_exit_4p(left_caller);
	case 92:
		left_caller = 0u;
		return stage_7_closing_scene_2p(controls_port, left_caller);
	case 94:
		left_caller = 0u;
		return stage_7_end_phase_4p(controls_port, left_caller);
	case 96:
		left_caller = 0u;
		stage_8_setup_2p();
		return left_caller;
	case 98:
		left_caller = 0u;
		stage_8_title(controls_port);
		return left_caller;
	case 100:
		left_caller = 0u;
		stage_8_entrance(controls_port);
		return left_caller;
	case 102:
		left_caller = 0u;
		return stage_8_begin_2p(controls_port, left_caller);
	case 104:
		left_caller = 0u;
		stage_8_opening_2p();
		return left_caller;
	case 106:
		left_caller = 0u;
		return stage_8_play_4p(left_caller);
	case 108:
		left_caller = 0u;
		return stage_8_first_part_exit_4p(left_caller);
	case 110:
		left_caller = 0u;
		return stage_8_story_2p(controls_port, left_caller);
	case 112:
		left_caller = 0u;
		return stage_8_robot_entrance_2p(left_caller);
	case 114:
		left_caller = 0u;
		return stage_8_final_fight_4p(left_caller);
	case 116:
		left_caller = 0u;
		stage_8_over();
		return left_caller;
	case 118:
		left_caller = 0u;
		return stage_8_exit_4p(left_caller);
	case 120:
		left_caller = 0u;
		return stage_8_closing_scene_2p(left_caller);
	case 122:
		left_caller = 0u;
		return stage_8_objects_wait_4p(left_caller);
	case 124:
		left_caller = 0u;
		return stage_8_end_phase_4p(controls_port, left_caller);
	case 126:
		left_caller = 0u;
		ending_setup_4p();
		return left_caller;
	case -84:
		return step_stage_6_2p(controls_port);
	case -82:
		return step_bonus_2_2p(controls_port);
	case -80:
		return step_stage_7_2p(controls_port);
	case -78:
		left_caller = 0u;
		step_story_4();
		return left_caller;
	case -76:
		return step_stage_8_2p(controls_port);
	case -74:
		return step_ending_4p(controls_port);
	case -72:
		left_caller = 0u;
		portraits_start_2p(controls_port);
		return left_caller;
	case -70:
		left_caller = 0u;
		portraits_run_2p(controls_port);
		return left_caller;
	case -68:
		left_caller = 0u;
		portraits_wait_2p(controls_port);
		return left_caller;
	case -66:
		left_caller = 0u;
		story_1_start();
		return left_caller;
	case -64:
		left_caller = 0u;
		story_1_wait_layers();
		return left_caller;
	case -62:
		left_caller = 0u;
		story_1_run_2p(controls_port);
		return left_caller;
	case -60:
		left_caller = 0u;
		stage_1_setup_2p();
		return left_caller;
	case -58:
		left_caller = 0u;
		stage_1_title(controls_port);
		return left_caller;
	case -56:
		left_caller = 0u;
		return stage_1_begin_4p(controls_port, left_caller);
	case -54:
		left_caller = 0u;
		stage_1_opening();
		return left_caller;
	case -52:
		left_caller = 0u;
		return stage_1_play_4p(left_caller);
	case -50:
		left_caller = 0u;
		stage_1_over();
		return left_caller;
	case -48:
		left_caller = 0u;
		return stage_1_exit_4p(left_caller);
	case -46:
		left_caller = 0u;
		return stage_1_end_phase_2p(controls_port, left_caller);
	case -44:
		left_caller = 0u;
		bonus_1_setup();
		return left_caller;
	case -42:
		left_caller = 0u;
		bonus_1_draw();
		return left_caller;
	case -40:
		left_caller = 0u;
		bonus_1_intro_phase_2p();
		return left_caller;
	case -38:
		left_caller = 0u;
		bonus_1_run_2p();
		return left_caller;
	case -36:
		left_caller = 0u;
		bonus_1_end_phase();
		return left_caller;
	case -34:
		left_caller = 0u;
		stage_2_setup_2p();
		return left_caller;
	case -32:
		left_caller = 0u;
		stage_2_title(controls_port);
		return left_caller;
	case -30:
		left_caller = 0u;
		return stage_2_begin_2p(controls_port, left_caller);
	case -28:
		left_caller = 0u;
		stage_2_opening();
		return left_caller;
	case -26:
		left_caller = 0u;
		return stage_2_play_4p(left_caller);
	case -24:
		left_caller = 0u;
		stage_2_after_boss_4p();
		return left_caller;
	case -22:
		left_caller = 0u;
		stage_2_closing_scene_2p();
		return left_caller;
	case -20:
		left_caller = 0u;
		stage_2_end_phase_4p(controls_port);
		return left_caller;
	case -18:
		left_caller = 0u;
		stage_3_forest_setup_2p();
		return left_caller;
	case -16:
		left_caller = 0u;
		stage_3_forest_title(controls_port);
		return left_caller;
	case -14:
		left_caller = 0u;
		return stage_3_forest_begin_2p(controls_port, left_caller);
	case -12:
		left_caller = 0u;
		stage_3_forest_opening();
		return left_caller;
	case -10:
		left_caller = 0u;
		return stage_3_forest_play_4p(left_caller);
	case -8:
		left_caller = 0u;
		return stage_3_forest_cleared_2p(left_caller);
	case -6:
		left_caller = 0u;
		stage_3_forest_over_2p();
		return left_caller;
	case -4:
		left_caller = 0u;
		return stage_3_forest_exit_2p(left_caller);
	case -2:
		return stage_3_forest_end_phase_2p();
	}
	unreachable();
}

/* Step 7, stage 3's second part (the Springfield Discount Cemetery, map scene 87), by step_phase */
void step_stage_3_cemetery_2pj(uint16_t controls_port)
{
	for (;;)
	{
		switch ((int8_t)(uint8_t)((uint32_t)step_phase << 1))
		{
		case 0:
			stage_3_cemetery_setup_2p();
			return;
		case 2:
			stage_3_cemetery_begin_2pj(controls_port);
			return;
		case 4:
			stage_3_cemetery_opening();
			return;
		case 6:
			stage_3_cemetery_play_2pj();
			return;
		case 8:
			stage_3_cemetery_over();
			return;
		case 10:
			stage_3_cemetery_exit_2pj();
			return;
		case 12:
			stage_3_cemetery_end_phase_2pj(controls_port);
			return;
		case 14:
			stage_4_setup_2p();
			return;
		case 16:
			stage_4_title(controls_port);
			return;
		case 18:
			stage_4_begin_2pj(controls_port);
			return;
		case 20:
			stage_4_opening();
			return;
		case 22:
			stage_4_play_2pj();
			return;
		case 24:
			stage_4_over();
			return;
		case 26:
			stage_4_exit_2pj();
			return;
		case 28:
			stage_4_end_phase_2pj();
			return;
		case 30:
			stage_5_setup_2p();
			return;
		case 32:
			stage_5_title(controls_port);
			return;
		case 34:
			stage_5_begin_2pj(controls_port);
			return;
		case 36:
			stage_5_opening();
			return;
		case 38:
			stage_5_play_2pj();
			return;
		case 40:
			stage_5_over();
			return;
		case 42:
			stage_5_exit_2pj();
			return;
		case 44:
			stage_5_closing_scene_2p(controls_port);
			return;
		case 46:
			stage_5_end_phase_2pj(controls_port);
			return;
		case 48:
			stage_6_setup_2p();
			return;
		case 50:
			stage_6_title(controls_port);
			return;
		case 52:
			stage_6_begin_2pj(controls_port);
			return;
		case 54:
			stage_6_opening();
			return;
		case 56:
			stage_6_play_2pj();
			return;
		case 58:
			stage_6_over();
			return;
		case 60:
			stage_6_exit_2pj();
			return;
		case 62:
			stage_6_closing_scene_2pj();
			return;
		case 64:
			sub_07A998(controls_port);
			return;
		case 66:
			stage_6_end_phase_2pj(controls_port);
			return;
		case 68:
			bonus_2_setup();
			return;
		case 70:
			bonus_2_draw();
			return;
		case 72:
			bonus_2_intro_phase_2pj();
			return;
		case 74:
			bonus_2_run_2p();
			return;
		case 76:
			bonus_2_wait();
			return;
		case 78:
			bonus_2_end_phase(controls_port);
			return;
		case 80:
			stage_7_setup_2p();
			return;
		case 82:
			stage_7_title(controls_port);
			return;
		case 84:
			stage_7_begin_2pj(controls_port);
			return;
		case 86:
			stage_7_opening();
			return;
		case 88:
			stage_7_play_2pj();
			return;
		case 90:
			stage_7_over();
			return;
		case 92:
			stage_7_exit_2pj();
			return;
		case 94:
			stage_7_closing_scene_2pj(controls_port);
			return;
		case 96:
			stage_7_end_phase_2pj(controls_port);
			return;
		case 98:
			stage_8_setup_2p();
			return;
		case 100:
			stage_8_title(controls_port);
			return;
		case 102:
			stage_8_entrance(controls_port);
			return;
		case 104:
			stage_8_begin_2pj(controls_port);
			return;
		case 106:
			stage_8_opening_2p();
			return;
		case 108:
			stage_8_play_2pj();
			return;
		case 110:
			stage_8_first_part_exit_2pj();
			return;
		case 112:
			stage_8_story_2pj(controls_port);
			return;
		case 114:
			stage_8_robot_entrance_2pj();
			return;
		case 116:
			stage_8_final_fight_2pj();
			return;
		case 118:
			stage_8_over();
			return;
		case 120:
			stage_8_exit_2pj();
			return;
		case 122:
			stage_8_closing_scene_2pj();
			return;
		case 124:
			stage_8_objects_wait_2pj();
			return;
		case 126:
			break;
		case -122:
			game_start_phase_2pj(controls_port);
			return;
		case -120:
			game_run_step_2pj(controls_port);
			return;
		case -118:
		case -112:
			game_continue_phase_2p();
			return;
		case -116:
			game_over_phase_2pj(controls_port);
			return;
		case -114:
			name_entry_phase_2pj(controls_port);
			return;
		case -110:
			game_start_clear_2pj();
			return;
		case -108:
			game_start_palettes(controls_port);
			return;
		case -106:
			step_portraits_2pj(controls_port);
			return;
		case -104:
			step_story_1_2pj(controls_port);
			return;
		case -102:
			step_stage_1_2pj(controls_port);
			return;
		case -100:
			step_bonus_1_2pj(controls_port);
			return;
		case -98:
			step_stage_2_2pj(controls_port);
			return;
		case -96:
			step_story_2();
			return;
		case -94:
			step_stage_3_forest_2pj(controls_port);
			return;
		case -92:
			continue;
		case -90:
			step_stage_4_2pj(controls_port);
			return;
		case -88:
			step_stage_5_2pj(controls_port);
			return;
		case -86:
			step_story_3();
			return;
		case -84:
			step_stage_6_2pj(controls_port);
			return;
		case -82:
			step_bonus_2_2pj(controls_port);
			return;
		case -80:
			step_stage_7_2pj(controls_port);
			return;
		case -78:
			step_story_4();
			return;
		case -76:
			step_stage_8_2pj(controls_port);
			return;
		case -74:
			step_ending_2pj(controls_port);
			return;
		case -72:
			portraits_start_2p(controls_port);
			return;
		case -70:
			portraits_run_2p(controls_port);
			return;
		case -68:
			portraits_wait_2p(controls_port);
			return;
		case -66:
			story_1_start();
			return;
		case -64:
			story_1_wait_layers();
			return;
		case -62:
			story_1_run_2p(controls_port);
			return;
		case -60:
			stage_1_setup_2p();
			return;
		case -58:
			stage_1_title(controls_port);
			return;
		case -56:
			stage_1_begin_2pj(controls_port);
			return;
		case -54:
			stage_1_opening();
			return;
		case -52:
			stage_1_play_2pj();
			return;
		case -50:
			stage_1_over();
			return;
		case -48:
			stage_1_exit_2pj();
			return;
		case -46:
			stage_1_end_phase_2pj(controls_port);
			return;
		case -44:
			bonus_1_setup();
			return;
		case -42:
			bonus_1_draw();
			return;
		case -40:
			bonus_1_intro_phase_2pj();
			return;
		case -38:
			bonus_1_run_2p();
			return;
		case -36:
			bonus_1_end_phase();
			return;
		case -34:
			stage_2_setup_2p();
			return;
		case -32:
			stage_2_title(controls_port);
			return;
		case -30:
			stage_2_begin_2pj(controls_port);
			return;
		case -28:
			stage_2_opening();
			return;
		case -26:
			stage_2_play_2pj();
			return;
		case -24:
			stage_2_after_boss_2pj();
			return;
		case -22:
			stage_2_closing_scene_2p();
			return;
		case -20:
			stage_2_end_phase_2pj(controls_port);
			return;
		case -18:
			stage_3_forest_setup_2p();
			return;
		case -16:
			stage_3_forest_title(controls_port);
			return;
		case -14:
			stage_3_forest_begin_2pj(controls_port);
			return;
		case -12:
			stage_3_forest_opening();
			return;
		case -10:
			stage_3_forest_play_2pj();
			return;
		case -8:
			stage_3_forest_cleared_2pj();
			return;
		case -6:
			stage_3_forest_over_2p();
			return;
		case -4:
			stage_3_forest_exit_2pj();
			return;
		case -2:
			stage_3_forest_end_phase_2pj();
			return;
		}
		break;
	}
	stage_8_end_phase_2pj(controls_port);
}

/* The cemetery's setup: the screen and the scene's variables cleared, the sound stopped, its stage entry
   and the step's scene (no title card) */
void stage_3_cemetery_setup_4p(void)
{
	uint16_t command = 0;

	clear_sprites();
	clear_tile_layers_4p();
	reset_for_stage();
	command = 0u;
	queue_sound_always_4p(command);
	window_bank = 0x13u;
	set_lines(window_bank);
	stage_record_entry = stage_slots[4].record;
	set_step_scene();
	step_phase++;
}

/* The cemetery's setup: the screen and the scene's variables cleared, the sound stopped, its stage entry
   and the step's scene (no title card) */
void stage_3_cemetery_setup_2p(void)
{
	stage_setup_start();
	window_bank = 0x13u;
	set_lines(window_bank);
	stage_record_entry = stage_slots[4].record;
	set_step_scene();
	step_phase++;
}

/* The cemetery's start: its palettes and effects, scroll and music, 4000-47FF filled with FF, map scene
   87 on both layers, in_cemetery set, its spawns and objects, stage_players */
uint32_t stage_3_cemetery_begin_4p(uint16_t palette_job, uint32_t left_caller)
{
	uint16_t count = 0, fill_from = 0, fill_to = 0, ignored16 = 0, ignored16_2 = 0, layer_and_columns = 0, request = 0, scroll_x = 0, scroll_y = 0;

	scroll_x = 0x10u;
	set_scroll_x(scroll_x);
	scroll_y = 0u;
	set_scroll_y(scroll_y);
	palette_request_kind = 1u;
	request = 0x880u;
	palette_job = palette_request_4p_2p(palette_job, request);
	palette_request_kind = 1u;
	request = 0xF86u;
	palette_job = palette_request_4p_2p(palette_job, request);
	palette_request_kind = 2u;
	request = 0x15u;
	palette_job = palette_request_4p_2p(palette_job, request);
	palette_request_kind = 2u;
	request = 0x3Bu;
	palette_job = palette_request_4p_2p(palette_job, request);
	window_bank = 0x13u;
	set_lines(window_bank);
	stage_start_colour_cycles(palette_job);
	play_stage_music();
	fill_from = floor_map_ADDRESS;
	fill_to = 0x4001u;
	floor_map = 0xFFu;
	count = 0x7FFu;
	while (count != 0u)
	{
		mem_write8(fill_to, mem_read8(fill_from));
		fill_from++;
		fill_to++;
		count--;
	}
	io_write8(colour_bases_back_sprites_fixed, 0x3Fu);
	io_write8(colour_bases_layers_a_b, 0x36u);
	map_scene = 0x87u;
	map_area = 0u;
	set_area_tile_banks();
	layer_and_columns = 0x26u;
	draw_layer_columns(layer_and_columns, &ignored16, &ignored16_2);
	layer_and_columns = 0x126u;
	draw_layer_columns_with_floor_map(layer_and_columns);
	in_cemetery = 1u;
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

/* The cemetery's start: its palettes and effects, scroll and music, 4000-47FF filled with FF, map scene
   87 on both layers, in_cemetery set, its spawns and objects, stage_players */
void stage_3_cemetery_begin_2pj(uint16_t palette_job)
{
	uint16_t count = 0, fill_from = 0, fill_to = 0, ignored16 = 0, ignored16_2 = 0, layer_and_columns = 0, request = 0, scroll_x = 0, scroll_y = 0;

	scroll_x = 0x10u;
	set_scroll_x(scroll_x);
	scroll_y = 0u;
	set_scroll_y(scroll_y);
	palette_request_kind = 1u;
	request = 0x880u;
	palette_job = palette_request_2pj(palette_job, request);
	palette_request_kind = 1u;
	request = 0xF86u;
	palette_job = palette_request_2pj(palette_job, request);
	palette_request_kind = 2u;
	request = 0x15u;
	palette_job = palette_request_2pj(palette_job, request);
	palette_request_kind = 2u;
	request = 0x3Bu;
	palette_job = palette_request_2pj(palette_job, request);
	window_bank = 0x13u;
	set_lines(window_bank);
	stage_start_colour_cycles(palette_job);
	play_stage_music();
	fill_from = floor_map_ADDRESS;
	fill_to = 0x4001u;
	floor_map = 0xFFu;
	count = 0x7FFu;
	while (count != 0u)
	{
		mem_write8(fill_to, mem_read8(fill_from));
		fill_from++;
		fill_to++;
		count--;
	}
	io_write8(colour_bases_back_sprites_fixed, 0x3Fu);
	io_write8(colour_bases_layers_a_b, 0x36u);
	map_scene = 0x87u;
	map_area = 0u;
	set_area_tile_banks();
	layer_and_columns = 0x26u;
	draw_layer_columns(layer_and_columns, &ignored16, &ignored16_2);
	layer_and_columns = 0x126u;
	draw_layer_columns_with_floor_map(layer_and_columns);
	in_cemetery = 1u;
	start_stage_objects_2pj();
	window_bank = 0x1Fu;
	set_lines(window_bank);
	scene_load_story_settings();
	io_write8(colour_bases_back_sprites_fixed, 0x13u);
	io_write8(colour_bases_layers_a_b, 0x2Cu);
	players_present = players_playing;
	step_phase++;
}

/* The cemetery's opening, its scene's routine */
void stage_3_cemetery_opening(void)
{
	stage_opening();
}

/* A frame of the cemetery's play; when boss_arrived is set the music moves to the stage's next part */
uint32_t stage_3_cemetery_play_4p(uint32_t left_caller)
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

/* A frame of the cemetery's play; when boss_arrived is set the music moves to the stage's next part */
void stage_3_cemetery_play_2pj(void)
{
	stage_play_frame_2pj();
	if (boss_arrived != 0u)
	{
		boss_arrived = 0u;
		stage_part++;
		play_stage_music();
	}
}

/* The cemetery over: the enemies cleared */
void stage_3_cemetery_over(void)
{
	stage_over();
}

/* The cemetery's players leaving */
uint32_t stage_3_cemetery_exit_4p(uint32_t left_caller)
{
	uint32_t players_out = 0;
	uint16_t ignored16 = 0;

	stage_players_exit_4p_2p(&ignored16, &left_caller, &players_out);
	return left_caller;
}

/* The cemetery's players leaving */
void stage_3_cemetery_exit_2pj(void)
{
	uint32_t players_out = 0;
	uint16_t ignored16 = 0;

	stage_players_exit_2pj(&ignored16, &players_out);
}

/* Stage 3's closing story script for the actor (bank 1F) until it clears scene_running; then the sound
   stopped and the next step */
uint32_t stage_3_cemetery_end_phase_4p(uint16_t controls_port, uint32_t left_caller)
{
	uint16_t command = 0;

	scene_running = 1u;
	run_list_1_objects_4p(&controls_port, &left_caller);
	controls_port = run_child_objects_4p(controls_port);
	window_bank = 0x1Fu;
	set_lines(window_bank);
	controls_port = story_stage_3_end(controls_port);
	if (scene_running != 0u)
	{
		window_bank = 0x13u;
		set_lines(window_bank);
		stage_scroll(controls_port);
		update_players_4p();
		return left_caller;
	}
	command = 0u;
	queue_sound_always_4p(command);
	game_step++;
	step_phase = 0u;
	step_subphase = 0u;
	step_countdown = 0u;
	window_bank = 0x13u;
	set_lines(window_bank);
	stage_scroll(controls_port);
	update_players_4p();
	return left_caller;
}

/* Stage 3's closing story script for the actor (bank 1F) until it clears scene_running; then the sound
   stopped and the next step */
uint32_t stage_3_cemetery_end_phase_2p(uint16_t controls_port, uint32_t left_caller)
{
	uint16_t command = 0;

	scene_running = 1u;
	run_list_1_objects_4p(&controls_port, &left_caller);
	controls_port = run_child_objects_4p(controls_port);
	window_bank = 0x1Fu;
	set_lines(window_bank);
	controls_port = story_stage_3_end(controls_port);
	if (scene_running != 0u)
	{
		window_bank = 0x13u;
		set_lines(window_bank);
		stage_scroll(controls_port);
		request_absent_player_palettes();
		return left_caller;
	}
	command = 0u;
	queue_sound_always_4p(command);
	game_step++;
	step_phase = 0u;
	step_subphase = 0u;
	step_countdown = 0u;
	window_bank = 0x13u;
	set_lines(window_bank);
	stage_scroll(controls_port);
	request_absent_player_palettes();
	return left_caller;
}

/* Stage 3's closing story script for the actor (bank 1F) until it clears scene_running; then the sound
   stopped and the next step */
void stage_3_cemetery_end_phase_2pj(uint16_t controls_port)
{
	uint32_t zero = 0, negative = 0, overflow = 0, carry = 0;
	uint16_t command = 0;

	scene_running = 1u;
	controls_port = run_list_1_objects_2pj(controls_port);
	controls_port = run_child_objects_2pj(controls_port);
	window_bank = 0x1Fu;
	set_lines(window_bank);
	controls_port = story_stage_3_end(controls_port);
	if (scene_running == 0u)
	{
		command = 0u;
		queue_sound_always_2pj(command, &zero, &negative, &overflow, &carry);
		game_step++;
		step_phase = 0u;
		step_subphase = 0u;
		step_countdown = 0u;
	}
	window_bank = 0x13u;
	set_lines(window_bank);
	stage_scroll(controls_port);
	request_absent_player_palettes();
}
