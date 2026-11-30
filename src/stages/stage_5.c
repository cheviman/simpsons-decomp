/**
 *    Name:        stages/stage_5.c
 *    Description: stage 5, Springfield Butte
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-11-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Step 9, stage 5 (Springfield Butte), by step_phase */
uint32_t step_stage_5_4p(uint16_t controls_port)
{
	uint32_t left_caller = 0;

	switch ((int8_t)(uint8_t)((uint32_t)step_phase << 1))
	{
	case 0:
		left_caller = 0u;
		stage_5_setup_4p();
		return left_caller;
	case 2:
		left_caller = 0u;
		stage_5_title(controls_port);
		return left_caller;
	case 4:
		left_caller = 0u;
		return stage_5_begin_4p(controls_port, left_caller);
	case 6:
		left_caller = 0u;
		stage_5_opening();
		return left_caller;
	case 8:
		left_caller = 0u;
		return stage_5_play_4p(left_caller);
	case 10:
		left_caller = 0u;
		stage_5_over();
		return left_caller;
	case 12:
		left_caller = 0u;
		return stage_5_exit_4p(left_caller);
	case 14:
		left_caller = 0u;
		stage_5_closing_scene_4p(controls_port);
		return left_caller;
	case 16:
		left_caller = 0u;
		stage_5_end_phase_4p(controls_port);
		return left_caller;
	case 18:
		left_caller = 0u;
		stage_6_setup_4p();
		return left_caller;
	case 20:
		left_caller = 0u;
		stage_6_title(controls_port);
		return left_caller;
	case 22:
		left_caller = 0u;
		return stage_6_begin_4p(controls_port, left_caller);
	case 24:
		left_caller = 0u;
		stage_6_opening();
		return left_caller;
	case 26:
		left_caller = 0u;
		return stage_6_play_4p(left_caller);
	case 28:
		left_caller = 0u;
		stage_6_over();
		return left_caller;
	case 30:
		left_caller = 0u;
		return stage_6_exit_4p(left_caller);
	case 32:
		left_caller = 0u;
		stage_6_closing_scene_4p(controls_port);
		return left_caller;
	case 34:
		left_caller = 0u;
		stage_6_end_phase_4p(controls_port);
		return left_caller;
	case 36:
		left_caller = 0u;
		bonus_2_setup();
		return left_caller;
	case 38:
		left_caller = 0u;
		bonus_2_draw();
		return left_caller;
	case 40:
		left_caller = 0u;
		bonus_2_intro_phase_4p();
		return left_caller;
	case 42:
		left_caller = 0u;
		bonus_2_run_4p();
		return left_caller;
	case 44:
		left_caller = 0u;
		bonus_2_wait();
		return left_caller;
	case 46:
		left_caller = 0u;
		bonus_2_end_phase(controls_port);
		return left_caller;
	case 48:
		left_caller = 0u;
		stage_7_setup_4p();
		return left_caller;
	case 50:
		left_caller = 0u;
		stage_7_title(controls_port);
		return left_caller;
	case 52:
		left_caller = 0u;
		return stage_7_begin_4p(controls_port, left_caller);
	case 54:
		left_caller = 0u;
		stage_7_opening();
		return left_caller;
	case 56:
		left_caller = 0u;
		return stage_7_play_4p(left_caller);
	case 58:
		left_caller = 0u;
		stage_7_over();
		return left_caller;
	case 60:
		left_caller = 0u;
		return stage_7_exit_4p(left_caller);
	case 62:
		left_caller = 0u;
		return stage_7_closing_scene_4p(controls_port, left_caller);
	case 64:
		left_caller = 0u;
		return stage_7_end_phase_4p(controls_port, left_caller);
	case 66:
		left_caller = 0u;
		stage_8_setup_4p();
		return left_caller;
	case 68:
		left_caller = 0u;
		stage_8_title(controls_port);
		return left_caller;
	case 70:
		left_caller = 0u;
		stage_8_entrance(controls_port);
		return left_caller;
	case 72:
		left_caller = 0u;
		return stage_8_begin_4p(controls_port, left_caller);
	case 74:
		left_caller = 0u;
		stage_8_opening_4p();
		return left_caller;
	case 76:
		left_caller = 0u;
		return stage_8_play_4p(left_caller);
	case 78:
		left_caller = 0u;
		return stage_8_first_part_exit_4p(left_caller);
	case 80:
		left_caller = 0u;
		return stage_8_story_4p(controls_port, left_caller);
	case 82:
		left_caller = 0u;
		return stage_8_robot_entrance_4p(left_caller);
	case 84:
		left_caller = 0u;
		return stage_8_final_fight_4p(left_caller);
	case 86:
		left_caller = 0u;
		stage_8_over();
		return left_caller;
	case 88:
		left_caller = 0u;
		return stage_8_exit_4p(left_caller);
	case 90:
		left_caller = 0u;
		return stage_8_closing_scene_4p(left_caller);
	case 92:
		left_caller = 0u;
		return stage_8_objects_wait_4p(left_caller);
	case 94:
		left_caller = 0u;
		return stage_8_end_phase_4p(controls_port, left_caller);
	case 96:
		left_caller = 0u;
		ending_setup_4p();
		return left_caller;
	case 98:
		left_caller = 0u;
		ending_run_4p(controls_port);
		return left_caller;
	case 100:
		left_caller = 0u;
		ending_end();
		return left_caller;
	case 102:
		left_caller = 0u;
		game_over_start();
		return left_caller;
	case 104:
		left_caller = 0u;
		game_over_show();
		return left_caller;
	case 106:
		left_caller = 0u;
		game_over_wait();
		return left_caller;
	case 108:
		left_caller = 0u;
		name_entry_start_4p(controls_port);
		return left_caller;
	case 110:
		left_caller = 0u;
		name_entry_run_4p();
		return left_caller;
	case 112:
		left_caller = 0u;
		name_entry_end_4p();
		return left_caller;
	case -54:
		left_caller = 0u;
		stage_2_after_boss_4p();
		return left_caller;
	case -52:
		left_caller = 0u;
		stage_2_closing_scene_4p();
		return left_caller;
	case -50:
		left_caller = 0u;
		stage_2_end_phase_4p(controls_port);
		return left_caller;
	case -48:
		left_caller = 0u;
		stage_3_forest_setup_4p();
		return left_caller;
	case -46:
		left_caller = 0u;
		stage_3_forest_title(controls_port);
		return left_caller;
	case -44:
		left_caller = 0u;
		return stage_3_forest_begin_4p(controls_port, left_caller);
	case -42:
		left_caller = 0u;
		stage_3_forest_opening();
		return left_caller;
	case -40:
		left_caller = 0u;
		return stage_3_forest_play_4p(left_caller);
	case -38:
		left_caller = 0u;
		return stage_3_forest_cleared_4p(left_caller);
	case -36:
		left_caller = 0u;
		stage_3_forest_over_4p();
		return left_caller;
	case -34:
		left_caller = 0u;
		return stage_3_forest_exit_4p(left_caller);
	case -32:
		return stage_3_forest_end_phase_4p();
	case -30:
		left_caller = 0u;
		stage_3_cemetery_setup_4p();
		return left_caller;
	case -28:
		left_caller = 0u;
		return stage_3_cemetery_begin_4p(controls_port, left_caller);
	case -26:
		left_caller = 0u;
		stage_3_cemetery_opening();
		return left_caller;
	case -24:
		left_caller = 0u;
		return stage_3_cemetery_play_4p(left_caller);
	case -22:
		left_caller = 0u;
		stage_3_cemetery_over();
		return left_caller;
	case -20:
		left_caller = 0u;
		return stage_3_cemetery_exit_4p(left_caller);
	case -18:
		left_caller = 0u;
		return stage_3_cemetery_end_phase_4p(controls_port, left_caller);
	case -16:
		left_caller = 0u;
		stage_4_setup_4p();
		return left_caller;
	case -14:
		left_caller = 0u;
		stage_4_title(controls_port);
		return left_caller;
	case -12:
		left_caller = 0u;
		return stage_4_begin_4p(controls_port, left_caller);
	case -10:
		left_caller = 0u;
		stage_4_opening();
		return left_caller;
	case -8:
		left_caller = 0u;
		return stage_4_play_4p(left_caller);
	case -6:
		left_caller = 0u;
		stage_4_over();
		return left_caller;
	case -4:
		left_caller = 0u;
		return stage_4_exit_4p(left_caller);
	case -2:
		left_caller = 0u;
		return stage_4_end_phase_4p(left_caller);
	}
	unreachable();
}

/* Step 9, stage 5 (Springfield Butte), by step_phase */
uint32_t step_stage_5_2p(uint16_t controls_port)
{
	uint32_t left_caller = 0;

	switch ((int8_t)(uint8_t)((uint32_t)step_phase << 1))
	{
	case 0:
		left_caller = 0u;
		stage_5_setup_2p();
		return left_caller;
	case 2:
		left_caller = 0u;
		stage_5_title(controls_port);
		return left_caller;
	case 4:
		left_caller = 0u;
		return stage_5_begin_2p(controls_port, left_caller);
	case 6:
		left_caller = 0u;
		stage_5_opening();
		return left_caller;
	case 8:
		left_caller = 0u;
		return stage_5_play_4p(left_caller);
	case 10:
		left_caller = 0u;
		stage_5_over();
		return left_caller;
	case 12:
		left_caller = 0u;
		return stage_5_exit_2p(left_caller);
	case 14:
		left_caller = 0u;
		stage_5_closing_scene_2p(controls_port);
		return left_caller;
	case 16:
		left_caller = 0u;
		stage_5_end_phase_4p(controls_port);
		return left_caller;
	case 18:
		left_caller = 0u;
		stage_6_setup_2p();
		return left_caller;
	case 20:
		left_caller = 0u;
		stage_6_title(controls_port);
		return left_caller;
	case 22:
		left_caller = 0u;
		return stage_6_begin_2p(controls_port, left_caller);
	case 24:
		left_caller = 0u;
		stage_6_opening();
		return left_caller;
	case 26:
		left_caller = 0u;
		return stage_6_play_4p(left_caller);
	case 28:
		left_caller = 0u;
		stage_6_over();
		return left_caller;
	case 30:
		left_caller = 0u;
		return stage_6_exit_4p(left_caller);
	case 32:
		left_caller = 0u;
		stage_6_closing_scene_2p(controls_port);
		return left_caller;
	case 34:
		left_caller = 0u;
		stage_6_end_phase_4p(controls_port);
		return left_caller;
	case 36:
		left_caller = 0u;
		bonus_2_setup();
		return left_caller;
	case 38:
		left_caller = 0u;
		bonus_2_draw();
		return left_caller;
	case 40:
		left_caller = 0u;
		bonus_2_intro_phase_2p();
		return left_caller;
	case 42:
		left_caller = 0u;
		bonus_2_run_2p();
		return left_caller;
	case 44:
		left_caller = 0u;
		bonus_2_wait();
		return left_caller;
	case 46:
		left_caller = 0u;
		bonus_2_end_phase(controls_port);
		return left_caller;
	case 48:
		left_caller = 0u;
		stage_7_setup_2p();
		return left_caller;
	case 50:
		left_caller = 0u;
		stage_7_title(controls_port);
		return left_caller;
	case 52:
		left_caller = 0u;
		return stage_7_begin_2p(controls_port, left_caller);
	case 54:
		left_caller = 0u;
		stage_7_opening();
		return left_caller;
	case 56:
		left_caller = 0u;
		return stage_7_play_4p(left_caller);
	case 58:
		left_caller = 0u;
		stage_7_over();
		return left_caller;
	case 60:
		left_caller = 0u;
		return stage_7_exit_4p(left_caller);
	case 62:
		left_caller = 0u;
		return stage_7_closing_scene_2p(controls_port, left_caller);
	case 64:
		left_caller = 0u;
		return stage_7_end_phase_4p(controls_port, left_caller);
	case 66:
		left_caller = 0u;
		stage_8_setup_2p();
		return left_caller;
	case 68:
		left_caller = 0u;
		stage_8_title(controls_port);
		return left_caller;
	case 70:
		left_caller = 0u;
		stage_8_entrance(controls_port);
		return left_caller;
	case 72:
		left_caller = 0u;
		return stage_8_begin_2p(controls_port, left_caller);
	case 74:
		left_caller = 0u;
		stage_8_opening_2p();
		return left_caller;
	case 76:
		left_caller = 0u;
		return stage_8_play_4p(left_caller);
	case 78:
		left_caller = 0u;
		return stage_8_first_part_exit_4p(left_caller);
	case 80:
		left_caller = 0u;
		return stage_8_story_2p(controls_port, left_caller);
	case 82:
		left_caller = 0u;
		return stage_8_robot_entrance_2p(left_caller);
	case 84:
		left_caller = 0u;
		return stage_8_final_fight_4p(left_caller);
	case 86:
		left_caller = 0u;
		stage_8_over();
		return left_caller;
	case 88:
		left_caller = 0u;
		return stage_8_exit_4p(left_caller);
	case 90:
		left_caller = 0u;
		return stage_8_closing_scene_2p(left_caller);
	case 92:
		left_caller = 0u;
		return stage_8_objects_wait_4p(left_caller);
	case 94:
		left_caller = 0u;
		return stage_8_end_phase_4p(controls_port, left_caller);
	case 96:
		left_caller = 0u;
		ending_setup_4p();
		return left_caller;
	case 98:
		left_caller = 0u;
		ending_run_4p(controls_port);
		return left_caller;
	case 100:
		left_caller = 0u;
		ending_end();
		return left_caller;
	case 102:
		left_caller = 0u;
		game_over_start();
		return left_caller;
	case 104:
		left_caller = 0u;
		game_over_show();
		return left_caller;
	case 106:
		left_caller = 0u;
		game_over_wait();
		return left_caller;
	case 108:
		left_caller = 0u;
		name_entry_start_4p(controls_port);
		return left_caller;
	case 110:
		left_caller = 0u;
		name_entry_run_4p();
		return left_caller;
	case 112:
		left_caller = 0u;
		name_entry_end_4p();
		return left_caller;
	case -114:
		return step_stage_6_2p(controls_port);
	case -112:
		return step_bonus_2_2p(controls_port);
	case -110:
		return step_stage_7_2p(controls_port);
	case -108:
		left_caller = 0u;
		step_story_4();
		return left_caller;
	case -106:
		return step_stage_8_2p(controls_port);
	case -104:
		return step_ending_4p(controls_port);
	case -102:
		left_caller = 0u;
		portraits_start_2p(controls_port);
		return left_caller;
	case -100:
		left_caller = 0u;
		portraits_run_2p(controls_port);
		return left_caller;
	case -98:
		left_caller = 0u;
		portraits_wait_2p(controls_port);
		return left_caller;
	case -96:
		left_caller = 0u;
		story_1_start();
		return left_caller;
	case -94:
		left_caller = 0u;
		story_1_wait_layers();
		return left_caller;
	case -92:
		left_caller = 0u;
		story_1_run_2p(controls_port);
		return left_caller;
	case -90:
		left_caller = 0u;
		stage_1_setup_2p();
		return left_caller;
	case -88:
		left_caller = 0u;
		stage_1_title(controls_port);
		return left_caller;
	case -86:
		left_caller = 0u;
		return stage_1_begin_4p(controls_port, left_caller);
	case -84:
		left_caller = 0u;
		stage_1_opening();
		return left_caller;
	case -82:
		left_caller = 0u;
		return stage_1_play_4p(left_caller);
	case -80:
		left_caller = 0u;
		stage_1_over();
		return left_caller;
	case -78:
		left_caller = 0u;
		return stage_1_exit_4p(left_caller);
	case -76:
		left_caller = 0u;
		return stage_1_end_phase_2p(controls_port, left_caller);
	case -74:
		left_caller = 0u;
		bonus_1_setup();
		return left_caller;
	case -72:
		left_caller = 0u;
		bonus_1_draw();
		return left_caller;
	case -70:
		left_caller = 0u;
		bonus_1_intro_phase_2p();
		return left_caller;
	case -68:
		left_caller = 0u;
		bonus_1_run_2p();
		return left_caller;
	case -66:
		left_caller = 0u;
		bonus_1_end_phase();
		return left_caller;
	case -64:
		left_caller = 0u;
		stage_2_setup_2p();
		return left_caller;
	case -62:
		left_caller = 0u;
		stage_2_title(controls_port);
		return left_caller;
	case -60:
		left_caller = 0u;
		return stage_2_begin_2p(controls_port, left_caller);
	case -58:
		left_caller = 0u;
		stage_2_opening();
		return left_caller;
	case -56:
		left_caller = 0u;
		return stage_2_play_4p(left_caller);
	case -54:
		left_caller = 0u;
		stage_2_after_boss_4p();
		return left_caller;
	case -52:
		left_caller = 0u;
		stage_2_closing_scene_2p();
		return left_caller;
	case -50:
		left_caller = 0u;
		stage_2_end_phase_4p(controls_port);
		return left_caller;
	case -48:
		left_caller = 0u;
		stage_3_forest_setup_2p();
		return left_caller;
	case -46:
		left_caller = 0u;
		stage_3_forest_title(controls_port);
		return left_caller;
	case -44:
		left_caller = 0u;
		return stage_3_forest_begin_2p(controls_port, left_caller);
	case -42:
		left_caller = 0u;
		stage_3_forest_opening();
		return left_caller;
	case -40:
		left_caller = 0u;
		return stage_3_forest_play_4p(left_caller);
	case -38:
		left_caller = 0u;
		return stage_3_forest_cleared_2p(left_caller);
	case -36:
		left_caller = 0u;
		stage_3_forest_over_2p();
		return left_caller;
	case -34:
		left_caller = 0u;
		return stage_3_forest_exit_2p(left_caller);
	case -32:
		return stage_3_forest_end_phase_2p();
	case -30:
		left_caller = 0u;
		stage_3_cemetery_setup_2p();
		return left_caller;
	case -28:
		left_caller = 0u;
		return stage_3_cemetery_begin_4p(controls_port, left_caller);
	case -26:
		left_caller = 0u;
		stage_3_cemetery_opening();
		return left_caller;
	case -24:
		left_caller = 0u;
		return stage_3_cemetery_play_4p(left_caller);
	case -22:
		left_caller = 0u;
		stage_3_cemetery_over();
		return left_caller;
	case -20:
		left_caller = 0u;
		return stage_3_cemetery_exit_4p(left_caller);
	case -18:
		left_caller = 0u;
		return stage_3_cemetery_end_phase_2p(controls_port, left_caller);
	case -16:
		left_caller = 0u;
		stage_4_setup_2p();
		return left_caller;
	case -14:
		left_caller = 0u;
		stage_4_title(controls_port);
		return left_caller;
	case -12:
		left_caller = 0u;
		return stage_4_begin_2p(controls_port, left_caller);
	case -10:
		left_caller = 0u;
		stage_4_opening();
		return left_caller;
	case -8:
		left_caller = 0u;
		return stage_4_play_4p(left_caller);
	case -6:
		left_caller = 0u;
		stage_4_over();
		return left_caller;
	case -4:
		left_caller = 0u;
		return stage_4_exit_4p(left_caller);
	case -2:
		left_caller = 0u;
		return stage_4_end_phase_2p(left_caller);
	}
	unreachable();
}

/* Step 9, stage 5 (Springfield Butte), by step_phase */
void step_stage_5_2pj(uint16_t controls_port)
{
	for (;;)
	{
		switch ((int8_t)(uint8_t)((uint32_t)step_phase << 1))
		{
		case 0:
			stage_5_setup_2p();
			return;
		case 2:
			stage_5_title(controls_port);
			return;
		case 4:
			stage_5_begin_2pj(controls_port);
			return;
		case 6:
			stage_5_opening();
			return;
		case 8:
			stage_5_play_2pj();
			return;
		case 10:
			stage_5_over();
			return;
		case 12:
			stage_5_exit_2pj();
			return;
		case 14:
			stage_5_closing_scene_2p(controls_port);
			return;
		case 16:
			stage_5_end_phase_2pj(controls_port);
			return;
		case 18:
			stage_6_setup_2p();
			return;
		case 20:
			stage_6_title(controls_port);
			return;
		case 22:
			stage_6_begin_2pj(controls_port);
			return;
		case 24:
			stage_6_opening();
			return;
		case 26:
			stage_6_play_2pj();
			return;
		case 28:
			stage_6_over();
			return;
		case 30:
			stage_6_exit_2pj();
			return;
		case 32:
			stage_6_closing_scene_2pj();
			return;
		case 34:
			sub_07A998(controls_port);
			return;
		case 36:
			stage_6_end_phase_2pj(controls_port);
			return;
		case 38:
			bonus_2_setup();
			return;
		case 40:
			bonus_2_draw();
			return;
		case 42:
			bonus_2_intro_phase_2pj();
			return;
		case 44:
			bonus_2_run_2p();
			return;
		case 46:
			bonus_2_wait();
			return;
		case 48:
			bonus_2_end_phase(controls_port);
			return;
		case 50:
			stage_7_setup_2p();
			return;
		case 52:
			stage_7_title(controls_port);
			return;
		case 54:
			stage_7_begin_2pj(controls_port);
			return;
		case 56:
			stage_7_opening();
			return;
		case 58:
			stage_7_play_2pj();
			return;
		case 60:
			stage_7_over();
			return;
		case 62:
			stage_7_exit_2pj();
			return;
		case 64:
			stage_7_closing_scene_2pj(controls_port);
			return;
		case 66:
			stage_7_end_phase_2pj(controls_port);
			return;
		case 68:
			stage_8_setup_2p();
			return;
		case 70:
			stage_8_title(controls_port);
			return;
		case 72:
			stage_8_entrance(controls_port);
			return;
		case 74:
			stage_8_begin_2pj(controls_port);
			return;
		case 76:
			stage_8_opening_2p();
			return;
		case 78:
			stage_8_play_2pj();
			return;
		case 80:
			stage_8_first_part_exit_2pj();
			return;
		case 82:
			stage_8_story_2pj(controls_port);
			return;
		case 84:
			stage_8_robot_entrance_2pj();
			return;
		case 86:
			stage_8_final_fight_2pj();
			return;
		case 88:
			stage_8_over();
			return;
		case 90:
			stage_8_exit_2pj();
			return;
		case 92:
			stage_8_closing_scene_2pj();
			return;
		case 94:
			stage_8_objects_wait_2pj();
			return;
		case 96:
			stage_8_end_phase_2pj(controls_port);
			return;
		case 98:
			ending_setup_2pj();
			return;
		case 100:
			ending_run_2pj(controls_port);
			return;
		case 102:
			game_over_start();
			return;
		case 104:
			game_over_show();
			return;
		case 106:
			game_over_wait();
			return;
		case 108:
			name_entry_start_2pj(controls_port);
			return;
		case 110:
			sub_07B035();
			return;
		case 112:
			break;
		case -128:
			step_stage_2_2pj(controls_port);
			return;
		case -126:
			step_story_2();
			return;
		case -124:
			step_stage_3_forest_2pj(controls_port);
			return;
		case -122:
			step_stage_3_cemetery_2pj(controls_port);
			return;
		case -120:
			step_stage_4_2pj(controls_port);
			return;
		case -118:
			continue;
		case -116:
			step_story_3();
			return;
		case -114:
			step_stage_6_2pj(controls_port);
			return;
		case -112:
			step_bonus_2_2pj(controls_port);
			return;
		case -110:
			step_stage_7_2pj(controls_port);
			return;
		case -108:
			step_story_4();
			return;
		case -106:
			step_stage_8_2pj(controls_port);
			return;
		case -104:
			step_ending_2pj(controls_port);
			return;
		case -102:
			portraits_start_2p(controls_port);
			return;
		case -100:
			portraits_run_2p(controls_port);
			return;
		case -98:
			portraits_wait_2p(controls_port);
			return;
		case -96:
			story_1_start();
			return;
		case -94:
			story_1_wait_layers();
			return;
		case -92:
			story_1_run_2p(controls_port);
			return;
		case -90:
			stage_1_setup_2p();
			return;
		case -88:
			stage_1_title(controls_port);
			return;
		case -86:
			stage_1_begin_2pj(controls_port);
			return;
		case -84:
			stage_1_opening();
			return;
		case -82:
			stage_1_play_2pj();
			return;
		case -80:
			stage_1_over();
			return;
		case -78:
			stage_1_exit_2pj();
			return;
		case -76:
			stage_1_end_phase_2pj(controls_port);
			return;
		case -74:
			bonus_1_setup();
			return;
		case -72:
			bonus_1_draw();
			return;
		case -70:
			bonus_1_intro_phase_2pj();
			return;
		case -68:
			bonus_1_run_2p();
			return;
		case -66:
			bonus_1_end_phase();
			return;
		case -64:
			stage_2_setup_2p();
			return;
		case -62:
			stage_2_title(controls_port);
			return;
		case -60:
			stage_2_begin_2pj(controls_port);
			return;
		case -58:
			stage_2_opening();
			return;
		case -56:
			stage_2_play_2pj();
			return;
		case -54:
			stage_2_after_boss_2pj();
			return;
		case -52:
			stage_2_closing_scene_2p();
			return;
		case -50:
			stage_2_end_phase_2pj(controls_port);
			return;
		case -48:
			stage_3_forest_setup_2p();
			return;
		case -46:
			stage_3_forest_title(controls_port);
			return;
		case -44:
			stage_3_forest_begin_2pj(controls_port);
			return;
		case -42:
			stage_3_forest_opening();
			return;
		case -40:
			stage_3_forest_play_2pj();
			return;
		case -38:
			stage_3_forest_cleared_2pj();
			return;
		case -36:
			stage_3_forest_over_2p();
			return;
		case -34:
			stage_3_forest_exit_2pj();
			return;
		case -32:
			stage_3_forest_end_phase_2pj();
			return;
		case -30:
			stage_3_cemetery_setup_2p();
			return;
		case -28:
			stage_3_cemetery_begin_2pj(controls_port);
			return;
		case -26:
			stage_3_cemetery_opening();
			return;
		case -24:
			stage_3_cemetery_play_2pj();
			return;
		case -22:
			stage_3_cemetery_over();
			return;
		case -20:
			stage_3_cemetery_exit_2pj();
			return;
		case -18:
			stage_3_cemetery_end_phase_2pj(controls_port);
			return;
		case -16:
			stage_4_setup_2p();
			return;
		case -14:
			stage_4_title(controls_port);
			return;
		case -12:
			stage_4_begin_2pj(controls_port);
			return;
		case -10:
			stage_4_opening();
			return;
		case -8:
			stage_4_play_2pj();
			return;
		case -6:
			stage_4_over();
			return;
		case -4:
			stage_4_exit_2pj();
			return;
		case -2:
			stage_4_end_phase_2pj();
			return;
		}
		break;
	}
	name_entry_end_2pj();
}

/* Stage 5's setup: the gauges hidden, the screen and the scene's variables cleared, the sound stopped,
   its stage entry and the step's scene */
void stage_5_setup_4p(void)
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
	stage_record_entry = stage_slots[6].record;
	set_step_scene();
	step_phase++;
}

/* Stage 5's setup: the gauges hidden, the screen and the scene's variables cleared, the sound stopped,
   its stage entry and the step's scene */
void stage_5_setup_2p(void)
{
	stage_setup_start();
	window_bank = 0x13u;
	set_lines(window_bank);
	stage_record_entry = stage_slots[6].record;
	set_step_scene();
	step_phase++;
}

/* Stage 5's title card, run by bank 13 */
void stage_5_title(uint16_t controls_port)
{
	window_bank = 0x13u;
	set_lines(window_bank);
	stage_title_card(controls_port);
}

/* Stage 5's start: its palettes and palette effect, scroll and music, map scene 89 on both layers, its
   spawns and objects, stage_players */
uint32_t stage_5_begin_4p(uint16_t palette_job, uint32_t left_caller)
{
	uint16_t ignored16 = 0, ignored16_2 = 0, layer_and_columns = 0, request = 0, scroll_x = 0, scroll_y = 0;

	scroll_x = 0u;
	set_scroll_x(scroll_x);
	scroll_y = 0u;
	set_scroll_y(scroll_y);
	palette_request_kind = 1u;
	request = 0xF88u;
	palette_job = palette_request_4p(palette_job, request);
	palette_request_kind = 2u;
	request = 0xFu;
	palette_request_4p(palette_job, request);
	play_stage_music();
	io_write8(colour_bases_back_sprites_fixed, 0x3Fu);
	io_write8(colour_bases_layers_a_b, 0x36u);
	map_scene = 0x89u;
	map_area = 0u;
	set_area_tile_banks();
	layer_and_columns = 0x2Cu;
	draw_layer_columns_with_floor_map(layer_and_columns);
	layer_and_columns = 0x12Cu;
	draw_layer_columns(layer_and_columns, &ignored16_2, &ignored16);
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

/* Stage 5's start: its palettes and palette effect, scroll and music, map scene 89 on both layers, its
   spawns and objects, stage_players */
uint32_t stage_5_begin_2p(uint16_t palette_job, uint32_t left_caller)
{
	uint16_t ignored16 = 0, ignored16_2 = 0, layer_and_columns = 0, request = 0;

	reset_scroll();
	palette_request_kind = 1u;
	request = 0xF88u;
	palette_job = palette_request_2p(palette_job, request);
	palette_request_kind = 2u;
	request = 0xFu;
	palette_request_2p(palette_job, request);
	play_stage_music();
	io_write8(colour_bases_back_sprites_fixed, 0x3Fu);
	io_write8(colour_bases_layers_a_b, 0x36u);
	map_scene = 0x89u;
	map_area = 0u;
	set_area_tile_banks();
	layer_and_columns = 0x2Cu;
	draw_layer_columns_with_floor_map(layer_and_columns);
	layer_and_columns = 0x12Cu;
	draw_layer_columns(layer_and_columns, &ignored16_2, &ignored16);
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

/* Stage 5's start: its palettes and palette effect, scroll and music, map scene 89 on both layers, its
   spawns and objects, stage_players */
void stage_5_begin_2pj(uint16_t palette_job)
{
	uint16_t ignored16 = 0, ignored16_2 = 0, layer_and_columns = 0, request = 0;

	reset_scroll();
	palette_request_kind = 1u;
	request = 0xF88u;
	palette_job = palette_request_2pj(palette_job, request);
	palette_request_kind = 2u;
	request = 0xFu;
	palette_request_2pj(palette_job, request);
	play_stage_music();
	io_write8(colour_bases_back_sprites_fixed, 0x3Fu);
	io_write8(colour_bases_layers_a_b, 0x36u);
	map_scene = 0x89u;
	map_area = 0u;
	set_area_tile_banks();
	layer_and_columns = 0x2Cu;
	draw_layer_columns_with_floor_map(layer_and_columns);
	layer_and_columns = 0x12Cu;
	draw_layer_columns(layer_and_columns, &ignored16_2, &ignored16);
	start_stage_objects_2pj();
	window_bank = 0x1Fu;
	set_lines(window_bank);
	scene_load_story_settings();
	io_write8(colour_bases_back_sprites_fixed, 0x13u);
	io_write8(colour_bases_layers_a_b, 0x2Cu);
	players_present = players_playing;
	step_phase++;
}

/* Stage 5's opening, its scene's routine */
void stage_5_opening(void)
{
	stage_opening();
}

/* A frame of stage 5's play; when boss_arrived is set the music moves to the stage's next part */
uint32_t stage_5_play_4p(uint32_t left_caller)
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

/* A frame of stage 5's play; when boss_arrived is set the music moves to the stage's next part */
void stage_5_play_2pj(void)
{
	stage_play_frame_2pj();
	if (boss_arrived != 0u)
	{
		boss_arrived = 0u;
		stage_part++;
		play_stage_music();
	}
}

/* Stage 5 over: the enemies cleared */
void stage_5_over(void)
{
	stage_over();
}

/* Stage 5's players leaving; when they are out, stage_record_entry moves to its next entry */
uint32_t stage_5_exit_4p(uint32_t left_caller)
{
	uint32_t players_out = 0;
	uint16_t ignored16 = 0;

	stage_players_exit_4p(&ignored16, &left_caller, &players_out);
	if (players_out)
		stage_record_entry += 4u;
	update_players_4p();
	return left_caller;
}

/* Stage 5's players leaving; when they are out, stage_record_entry moves to its next entry */
uint32_t stage_5_exit_2p(uint32_t left_caller)
{
	uint32_t players_out = 0;
	uint16_t ignored16 = 0;

	stage_players_exit_2p(&ignored16, &left_caller, &players_out);
	if (players_out)
		stage_record_entry += 4u;
	request_absent_player_palettes();
	return left_caller;
}

/* Stage 5's players leaving; when they are out, stage_record_entry moves to its next entry */
void stage_5_exit_2pj(void)
{
	uint32_t players_out = 0;
	uint16_t ignored16 = 0;

	stage_players_exit_2pj(&ignored16, &players_out);
	if (players_out)
		stage_record_entry += 4u;
	request_absent_player_palettes();
}

/* Stage 5's closing story script for the actor (bank 1F) until it clears scene_running */
void stage_5_closing_scene_4p(uint16_t controls_port)
{
	scene_running = 1u;
	window_bank = 0x1Fu;
	set_lines(window_bank);
	controls_port = story_stage_5_end(controls_port);
	if (scene_running == 0u)
	{
		scene_running = 1u;
		step_phase++;
	}
	window_bank = 0x13u;
	set_lines(window_bank);
	stage_scroll(controls_port);
	update_players_4p();
}

/* Stage 5's closing story script for the actor (bank 1F) until it clears scene_running */
void stage_5_closing_scene_2p(uint16_t controls_port)
{
	scene_running = 1u;
	window_bank = 0x1Fu;
	set_lines(window_bank);
	controls_port = story_stage_5_end(controls_port);
	if (scene_running == 0u)
	{
		scene_running = 1u;
		step_phase++;
	}
	window_bank = 0x13u;
	set_lines(window_bank);
	stage_scroll(controls_port);
	request_absent_player_palettes();
}

/* Stage 5's end, the players walking off (bank 12), which a button skips after F0 frames; then the next
   step */
void stage_5_end_phase_4p(uint16_t controls_port)
{
	uint32_t skipped = 0;
	uint8_t b = 0;
	uint16_t command = 0, ignored16 = 0, wait = 0;

	wait = 0xF000u | b;
	check_skip(wait, &ignored16, &skipped);
	if (skipped)
	{
		command = 0u;
		queue_sound_always_4p(command);
		game_step++;
		step_phase = 0u;
		step_subphase = 0u;
		step_countdown = 0u;
		return;
	}
	scene_running = 1u;
	window_bank = 0x12u;
	set_lines(window_bank);
	stage_5_end_4p(controls_port);
	if (scene_running != 0u)
		return;
	command = 0u;
	queue_sound_always_4p(command);
	game_step++;
	step_phase = 0u;
	step_subphase = 0u;
	step_countdown = 0u;
}

/* Stage 5's end, the players walking off (bank 12), which a button skips after F0 frames; then the next
   step */
void stage_5_end_phase_2pj(uint16_t controls_port)
{
	uint32_t zero = 0, negative = 0, overflow = 0, skipped = 0;
	uint8_t b = 0;
	uint16_t command = 0, ignored16 = 0, wait = 0;

	wait = 0xF000u | b;
	check_skip(wait, &ignored16, &skipped);
	if (skipped)
	{
		command = 0u;
		queue_sound_always_2pj(command, &zero, &negative, &overflow, &skipped);
		game_step++;
		step_phase = 0u;
		step_subphase = 0u;
		step_countdown = 0u;
		return;
	}
	scene_running = 1u;
	window_bank = 0x12u;
	set_lines(window_bank);
	stage_5_end_2pj(controls_port);
	if (scene_running != 0u)
		return;
	command = 0u;
	queue_sound_always_2pj(command, &zero, &negative, &overflow, &skipped);
	game_step++;
	step_phase = 0u;
	step_subphase = 0u;
	step_countdown = 0u;
}
