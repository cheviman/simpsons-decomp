/**
 *    Name:        stages/stage_6.c
 *    Description: stage 6, Dreamland
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-11-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Step 11, stage 6 (Dreamland), by step_phase */
uint32_t step_stage_6_4p(uint16_t controls_port)
{
	uint32_t left_caller = 0;

	switch ((int8_t)(uint8_t)((uint32_t)step_phase << 1))
	{
	case 0:
		left_caller = 0u;
		stage_6_setup_4p();
		return left_caller;
	case 2:
		left_caller = 0u;
		stage_6_title(controls_port);
		return left_caller;
	case 4:
		left_caller = 0u;
		return stage_6_begin_4p(controls_port, left_caller);
	case 6:
		left_caller = 0u;
		stage_6_opening();
		return left_caller;
	case 8:
		left_caller = 0u;
		return stage_6_play_4p(left_caller);
	case 10:
		left_caller = 0u;
		stage_6_over();
		return left_caller;
	case 12:
		left_caller = 0u;
		return stage_6_exit_4p(left_caller);
	case 14:
		left_caller = 0u;
		stage_6_closing_scene_4p(controls_port);
		return left_caller;
	case 16:
		left_caller = 0u;
		stage_6_end_phase_4p(controls_port);
		return left_caller;
	case 18:
		left_caller = 0u;
		bonus_2_setup();
		return left_caller;
	case 20:
		left_caller = 0u;
		bonus_2_draw();
		return left_caller;
	case 22:
		left_caller = 0u;
		bonus_2_intro_phase_4p();
		return left_caller;
	case 24:
		left_caller = 0u;
		bonus_2_run_4p();
		return left_caller;
	case 26:
		left_caller = 0u;
		bonus_2_wait();
		return left_caller;
	case 28:
		left_caller = 0u;
		bonus_2_end_phase(controls_port);
		return left_caller;
	case 30:
		left_caller = 0u;
		stage_7_setup_4p();
		return left_caller;
	case 32:
		left_caller = 0u;
		stage_7_title(controls_port);
		return left_caller;
	case 34:
		left_caller = 0u;
		return stage_7_begin_4p(controls_port, left_caller);
	case 36:
		left_caller = 0u;
		stage_7_opening();
		return left_caller;
	case 38:
		left_caller = 0u;
		return stage_7_play_4p(left_caller);
	case 40:
		left_caller = 0u;
		stage_7_over();
		return left_caller;
	case 42:
		left_caller = 0u;
		return stage_7_exit_4p(left_caller);
	case 44:
		left_caller = 0u;
		return stage_7_closing_scene_4p(controls_port, left_caller);
	case 46:
		left_caller = 0u;
		return stage_7_end_phase_4p(controls_port, left_caller);
	case 48:
		left_caller = 0u;
		stage_8_setup_4p();
		return left_caller;
	case 50:
		left_caller = 0u;
		stage_8_title(controls_port);
		return left_caller;
	case 52:
		left_caller = 0u;
		stage_8_entrance(controls_port);
		return left_caller;
	case 54:
		left_caller = 0u;
		return stage_8_begin_4p(controls_port, left_caller);
	case 56:
		left_caller = 0u;
		stage_8_opening_4p();
		return left_caller;
	case 58:
		left_caller = 0u;
		return stage_8_play_4p(left_caller);
	case 60:
		left_caller = 0u;
		return stage_8_first_part_exit_4p(left_caller);
	case 62:
		left_caller = 0u;
		return stage_8_story_4p(controls_port, left_caller);
	case 64:
		left_caller = 0u;
		return stage_8_robot_entrance_4p(left_caller);
	case 66:
		left_caller = 0u;
		return stage_8_final_fight_4p(left_caller);
	case 68:
		left_caller = 0u;
		stage_8_over();
		return left_caller;
	case 70:
		left_caller = 0u;
		return stage_8_exit_4p(left_caller);
	case 72:
		left_caller = 0u;
		return stage_8_closing_scene_4p(left_caller);
	case 74:
		left_caller = 0u;
		return stage_8_objects_wait_4p(left_caller);
	case 76:
		left_caller = 0u;
		return stage_8_end_phase_4p(controls_port, left_caller);
	case 78:
		left_caller = 0u;
		ending_setup_4p();
		return left_caller;
	case 80:
		left_caller = 0u;
		ending_run_4p(controls_port);
		return left_caller;
	case 82:
		left_caller = 0u;
		ending_end();
		return left_caller;
	case 84:
		left_caller = 0u;
		game_over_start();
		return left_caller;
	case 86:
		left_caller = 0u;
		game_over_show();
		return left_caller;
	case 88:
		left_caller = 0u;
		game_over_wait();
		return left_caller;
	case 90:
		left_caller = 0u;
		name_entry_start_4p(controls_port);
		return left_caller;
	case 92:
		left_caller = 0u;
		name_entry_run_4p();
		return left_caller;
	case 94:
		left_caller = 0u;
		name_entry_end_4p();
		return left_caller;
	case -72:
		left_caller = 0u;
		stage_2_after_boss_4p();
		return left_caller;
	case -70:
		left_caller = 0u;
		stage_2_closing_scene_4p();
		return left_caller;
	case -68:
		left_caller = 0u;
		stage_2_end_phase_4p(controls_port);
		return left_caller;
	case -66:
		left_caller = 0u;
		stage_3_forest_setup_4p();
		return left_caller;
	case -64:
		left_caller = 0u;
		stage_3_forest_title(controls_port);
		return left_caller;
	case -62:
		left_caller = 0u;
		return stage_3_forest_begin_4p(controls_port, left_caller);
	case -60:
		left_caller = 0u;
		stage_3_forest_opening();
		return left_caller;
	case -58:
		left_caller = 0u;
		return stage_3_forest_play_4p(left_caller);
	case -56:
		left_caller = 0u;
		return stage_3_forest_cleared_4p(left_caller);
	case -54:
		left_caller = 0u;
		stage_3_forest_over_4p();
		return left_caller;
	case -52:
		left_caller = 0u;
		return stage_3_forest_exit_4p(left_caller);
	case -50:
		return stage_3_forest_end_phase_4p();
	case -48:
		left_caller = 0u;
		stage_3_cemetery_setup_4p();
		return left_caller;
	case -46:
		left_caller = 0u;
		return stage_3_cemetery_begin_4p(controls_port, left_caller);
	case -44:
		left_caller = 0u;
		stage_3_cemetery_opening();
		return left_caller;
	case -42:
		left_caller = 0u;
		return stage_3_cemetery_play_4p(left_caller);
	case -40:
		left_caller = 0u;
		stage_3_cemetery_over();
		return left_caller;
	case -38:
		left_caller = 0u;
		return stage_3_cemetery_exit_4p(left_caller);
	case -36:
		left_caller = 0u;
		return stage_3_cemetery_end_phase_4p(controls_port, left_caller);
	case -34:
		left_caller = 0u;
		stage_4_setup_4p();
		return left_caller;
	case -32:
		left_caller = 0u;
		stage_4_title(controls_port);
		return left_caller;
	case -30:
		left_caller = 0u;
		return stage_4_begin_4p(controls_port, left_caller);
	case -28:
		left_caller = 0u;
		stage_4_opening();
		return left_caller;
	case -26:
		left_caller = 0u;
		return stage_4_play_4p(left_caller);
	case -24:
		left_caller = 0u;
		stage_4_over();
		return left_caller;
	case -22:
		left_caller = 0u;
		return stage_4_exit_4p(left_caller);
	case -20:
		left_caller = 0u;
		return stage_4_end_phase_4p(left_caller);
	case -18:
		left_caller = 0u;
		stage_5_setup_4p();
		return left_caller;
	case -16:
		left_caller = 0u;
		stage_5_title(controls_port);
		return left_caller;
	case -14:
		left_caller = 0u;
		return stage_5_begin_4p(controls_port, left_caller);
	case -12:
		left_caller = 0u;
		stage_5_opening();
		return left_caller;
	case -10:
		left_caller = 0u;
		return stage_5_play_4p(left_caller);
	case -8:
		left_caller = 0u;
		stage_5_over();
		return left_caller;
	case -6:
		left_caller = 0u;
		return stage_5_exit_4p(left_caller);
	case -4:
		left_caller = 0u;
		stage_5_closing_scene_4p(controls_port);
		return left_caller;
	case -2:
		left_caller = 0u;
		stage_5_end_phase_4p(controls_port);
		return left_caller;
	}
	unreachable();
}

/* Step 11, stage 6 (Dreamland), by step_phase */
uint32_t step_stage_6_2p(uint16_t controls_port)
{
	uint32_t left_caller = 0;

	switch ((int8_t)(uint8_t)((uint32_t)step_phase << 1))
	{
	case 0:
		left_caller = 0u;
		stage_6_setup_2p();
		return left_caller;
	case 2:
		left_caller = 0u;
		stage_6_title(controls_port);
		return left_caller;
	case 4:
		left_caller = 0u;
		return stage_6_begin_2p(controls_port, left_caller);
	case 6:
		left_caller = 0u;
		stage_6_opening();
		return left_caller;
	case 8:
		left_caller = 0u;
		return stage_6_play_4p(left_caller);
	case 10:
		left_caller = 0u;
		stage_6_over();
		return left_caller;
	case 12:
		left_caller = 0u;
		return stage_6_exit_4p(left_caller);
	case 14:
		left_caller = 0u;
		stage_6_closing_scene_2p(controls_port);
		return left_caller;
	case 16:
		left_caller = 0u;
		stage_6_end_phase_4p(controls_port);
		return left_caller;
	case 18:
		left_caller = 0u;
		bonus_2_setup();
		return left_caller;
	case 20:
		left_caller = 0u;
		bonus_2_draw();
		return left_caller;
	case 22:
		left_caller = 0u;
		bonus_2_intro_phase_2p();
		return left_caller;
	case 24:
		left_caller = 0u;
		bonus_2_run_2p();
		return left_caller;
	case 26:
		left_caller = 0u;
		bonus_2_wait();
		return left_caller;
	case 28:
		left_caller = 0u;
		bonus_2_end_phase(controls_port);
		return left_caller;
	case 30:
		left_caller = 0u;
		stage_7_setup_2p();
		return left_caller;
	case 32:
		left_caller = 0u;
		stage_7_title(controls_port);
		return left_caller;
	case 34:
		left_caller = 0u;
		return stage_7_begin_2p(controls_port, left_caller);
	case 36:
		left_caller = 0u;
		stage_7_opening();
		return left_caller;
	case 38:
		left_caller = 0u;
		return stage_7_play_4p(left_caller);
	case 40:
		left_caller = 0u;
		stage_7_over();
		return left_caller;
	case 42:
		left_caller = 0u;
		return stage_7_exit_4p(left_caller);
	case 44:
		left_caller = 0u;
		return stage_7_closing_scene_2p(controls_port, left_caller);
	case 46:
		left_caller = 0u;
		return stage_7_end_phase_4p(controls_port, left_caller);
	case 48:
		left_caller = 0u;
		stage_8_setup_2p();
		return left_caller;
	case 50:
		left_caller = 0u;
		stage_8_title(controls_port);
		return left_caller;
	case 52:
		left_caller = 0u;
		stage_8_entrance(controls_port);
		return left_caller;
	case 54:
		left_caller = 0u;
		return stage_8_begin_2p(controls_port, left_caller);
	case 56:
		left_caller = 0u;
		stage_8_opening_2p();
		return left_caller;
	case 58:
		left_caller = 0u;
		return stage_8_play_4p(left_caller);
	case 60:
		left_caller = 0u;
		return stage_8_first_part_exit_4p(left_caller);
	case 62:
		left_caller = 0u;
		return stage_8_story_2p(controls_port, left_caller);
	case 64:
		left_caller = 0u;
		return stage_8_robot_entrance_2p(left_caller);
	case 66:
		left_caller = 0u;
		return stage_8_final_fight_4p(left_caller);
	case 68:
		left_caller = 0u;
		stage_8_over();
		return left_caller;
	case 70:
		left_caller = 0u;
		return stage_8_exit_4p(left_caller);
	case 72:
		left_caller = 0u;
		return stage_8_closing_scene_2p(left_caller);
	case 74:
		left_caller = 0u;
		return stage_8_objects_wait_4p(left_caller);
	case 76:
		left_caller = 0u;
		return stage_8_end_phase_4p(controls_port, left_caller);
	case 78:
		left_caller = 0u;
		ending_setup_4p();
		return left_caller;
	case 80:
		left_caller = 0u;
		ending_run_4p(controls_port);
		return left_caller;
	case 82:
		left_caller = 0u;
		ending_end();
		return left_caller;
	case 84:
		left_caller = 0u;
		game_over_start();
		return left_caller;
	case 86:
		left_caller = 0u;
		game_over_show();
		return left_caller;
	case 88:
		left_caller = 0u;
		game_over_wait();
		return left_caller;
	case 90:
		left_caller = 0u;
		name_entry_start_4p(controls_port);
		return left_caller;
	case 92:
		left_caller = 0u;
		name_entry_run_4p();
		return left_caller;
	case 94:
		left_caller = 0u;
		name_entry_end_4p();
		return left_caller;
	case -128:
		return step_stage_7_2p(controls_port);
	case -126:
		left_caller = 0u;
		step_story_4();
		return left_caller;
	case -124:
		return step_stage_8_2p(controls_port);
	case -122:
		return step_ending_4p(controls_port);
	case -120:
		left_caller = 0u;
		portraits_start_2p(controls_port);
		return left_caller;
	case -118:
		left_caller = 0u;
		portraits_run_2p(controls_port);
		return left_caller;
	case -116:
		left_caller = 0u;
		portraits_wait_2p(controls_port);
		return left_caller;
	case -114:
		left_caller = 0u;
		story_1_start();
		return left_caller;
	case -112:
		left_caller = 0u;
		story_1_wait_layers();
		return left_caller;
	case -110:
		left_caller = 0u;
		story_1_run_2p(controls_port);
		return left_caller;
	case -108:
		left_caller = 0u;
		stage_1_setup_2p();
		return left_caller;
	case -106:
		left_caller = 0u;
		stage_1_title(controls_port);
		return left_caller;
	case -104:
		left_caller = 0u;
		return stage_1_begin_4p(controls_port, left_caller);
	case -102:
		left_caller = 0u;
		stage_1_opening();
		return left_caller;
	case -100:
		left_caller = 0u;
		return stage_1_play_4p(left_caller);
	case -98:
		left_caller = 0u;
		stage_1_over();
		return left_caller;
	case -96:
		left_caller = 0u;
		return stage_1_exit_4p(left_caller);
	case -94:
		left_caller = 0u;
		return stage_1_end_phase_2p(controls_port, left_caller);
	case -92:
		left_caller = 0u;
		bonus_1_setup();
		return left_caller;
	case -90:
		left_caller = 0u;
		bonus_1_draw();
		return left_caller;
	case -88:
		left_caller = 0u;
		bonus_1_intro_phase_2p();
		return left_caller;
	case -86:
		left_caller = 0u;
		bonus_1_run_2p();
		return left_caller;
	case -84:
		left_caller = 0u;
		bonus_1_end_phase();
		return left_caller;
	case -82:
		left_caller = 0u;
		stage_2_setup_2p();
		return left_caller;
	case -80:
		left_caller = 0u;
		stage_2_title(controls_port);
		return left_caller;
	case -78:
		left_caller = 0u;
		return stage_2_begin_2p(controls_port, left_caller);
	case -76:
		left_caller = 0u;
		stage_2_opening();
		return left_caller;
	case -74:
		left_caller = 0u;
		return stage_2_play_4p(left_caller);
	case -72:
		left_caller = 0u;
		stage_2_after_boss_4p();
		return left_caller;
	case -70:
		left_caller = 0u;
		stage_2_closing_scene_2p();
		return left_caller;
	case -68:
		left_caller = 0u;
		stage_2_end_phase_4p(controls_port);
		return left_caller;
	case -66:
		left_caller = 0u;
		stage_3_forest_setup_2p();
		return left_caller;
	case -64:
		left_caller = 0u;
		stage_3_forest_title(controls_port);
		return left_caller;
	case -62:
		left_caller = 0u;
		return stage_3_forest_begin_2p(controls_port, left_caller);
	case -60:
		left_caller = 0u;
		stage_3_forest_opening();
		return left_caller;
	case -58:
		left_caller = 0u;
		return stage_3_forest_play_4p(left_caller);
	case -56:
		left_caller = 0u;
		return stage_3_forest_cleared_2p(left_caller);
	case -54:
		left_caller = 0u;
		stage_3_forest_over_2p();
		return left_caller;
	case -52:
		left_caller = 0u;
		return stage_3_forest_exit_2p(left_caller);
	case -50:
		return stage_3_forest_end_phase_2p();
	case -48:
		left_caller = 0u;
		stage_3_cemetery_setup_2p();
		return left_caller;
	case -46:
		left_caller = 0u;
		return stage_3_cemetery_begin_4p(controls_port, left_caller);
	case -44:
		left_caller = 0u;
		stage_3_cemetery_opening();
		return left_caller;
	case -42:
		left_caller = 0u;
		return stage_3_cemetery_play_4p(left_caller);
	case -40:
		left_caller = 0u;
		stage_3_cemetery_over();
		return left_caller;
	case -38:
		left_caller = 0u;
		return stage_3_cemetery_exit_4p(left_caller);
	case -36:
		left_caller = 0u;
		return stage_3_cemetery_end_phase_2p(controls_port, left_caller);
	case -34:
		left_caller = 0u;
		stage_4_setup_2p();
		return left_caller;
	case -32:
		left_caller = 0u;
		stage_4_title(controls_port);
		return left_caller;
	case -30:
		left_caller = 0u;
		return stage_4_begin_2p(controls_port, left_caller);
	case -28:
		left_caller = 0u;
		stage_4_opening();
		return left_caller;
	case -26:
		left_caller = 0u;
		return stage_4_play_4p(left_caller);
	case -24:
		left_caller = 0u;
		stage_4_over();
		return left_caller;
	case -22:
		left_caller = 0u;
		return stage_4_exit_4p(left_caller);
	case -20:
		left_caller = 0u;
		return stage_4_end_phase_2p(left_caller);
	case -18:
		left_caller = 0u;
		stage_5_setup_2p();
		return left_caller;
	case -16:
		left_caller = 0u;
		stage_5_title(controls_port);
		return left_caller;
	case -14:
		left_caller = 0u;
		return stage_5_begin_2p(controls_port, left_caller);
	case -12:
		left_caller = 0u;
		stage_5_opening();
		return left_caller;
	case -10:
		left_caller = 0u;
		return stage_5_play_4p(left_caller);
	case -8:
		left_caller = 0u;
		stage_5_over();
		return left_caller;
	case -6:
		left_caller = 0u;
		return stage_5_exit_2p(left_caller);
	case -4:
		left_caller = 0u;
		stage_5_closing_scene_2p(controls_port);
		return left_caller;
	case -2:
		left_caller = 0u;
		stage_5_end_phase_4p(controls_port);
		return left_caller;
	}
	unreachable();
}

/* Step 11, stage 6 (Dreamland), by step_phase */
void step_stage_6_2pj(uint16_t controls_port)
{
	switch ((int8_t)(uint8_t)((uint32_t)step_phase << 1))
	{
	case 0:
		stage_6_setup_2p();
		return;
	case 2:
		stage_6_title(controls_port);
		return;
	case 4:
		stage_6_begin_2pj(controls_port);
		return;
	case 6:
		stage_6_opening();
		return;
	case 8:
		stage_6_play_2pj();
		return;
	case 10:
		stage_6_over();
		return;
	case 12:
		stage_6_exit_2pj();
		return;
	case 14:
		stage_6_closing_scene_2pj();
		return;
	case 16:
		sub_07A998(controls_port);
		return;
	case 18:
		stage_6_end_phase_2pj(controls_port);
		return;
	case 20:
		bonus_2_setup();
		return;
	case 22:
		bonus_2_draw();
		return;
	case 24:
		bonus_2_intro_phase_2pj();
		return;
	case 26:
		bonus_2_run_2p();
		return;
	case 28:
		bonus_2_wait();
		return;
	case 30:
		bonus_2_end_phase(controls_port);
		return;
	case 32:
		stage_7_setup_2p();
		return;
	case 34:
		stage_7_title(controls_port);
		return;
	case 36:
		stage_7_begin_2pj(controls_port);
		return;
	case 38:
		stage_7_opening();
		return;
	case 40:
		stage_7_play_2pj();
		return;
	case 42:
		stage_7_over();
		return;
	case 44:
		stage_7_exit_2pj();
		return;
	case 46:
		stage_7_closing_scene_2pj(controls_port);
		return;
	case 48:
		stage_7_end_phase_2pj(controls_port);
		return;
	case 50:
		stage_8_setup_2p();
		return;
	case 52:
		stage_8_title(controls_port);
		return;
	case 54:
		stage_8_entrance(controls_port);
		return;
	case 56:
		stage_8_begin_2pj(controls_port);
		return;
	case 58:
		stage_8_opening_2p();
		return;
	case 60:
		stage_8_play_2pj();
		return;
	case 62:
		stage_8_first_part_exit_2pj();
		return;
	case 64:
		stage_8_story_2pj(controls_port);
		return;
	case 66:
		stage_8_robot_entrance_2pj();
		return;
	case 68:
		stage_8_final_fight_2pj();
		return;
	case 70:
		stage_8_over();
		return;
	case 72:
		stage_8_exit_2pj();
		return;
	case 74:
		stage_8_closing_scene_2pj();
		return;
	case 76:
		stage_8_objects_wait_2pj();
		return;
	case 78:
		stage_8_end_phase_2pj(controls_port);
		return;
	case 80:
		ending_setup_2pj();
		return;
	case 82:
		ending_run_2pj(controls_port);
		return;
	case 84:
		game_over_start();
		return;
	case 86:
		game_over_show();
		return;
	case 88:
		game_over_wait();
		return;
	case 90:
		name_entry_start_2pj(controls_port);
		return;
	case 92:
		sub_07B035();
		return;
	case 94:
		name_entry_end_2pj();
		return;
	case -128:
		step_stage_7_2pj(controls_port);
		return;
	case -126:
		step_story_4();
		return;
	case -124:
		step_stage_8_2pj(controls_port);
		return;
	case -122:
		step_ending_2pj(controls_port);
		return;
	case -120:
		portraits_start_2p(controls_port);
		return;
	case -118:
		portraits_run_2p(controls_port);
		return;
	case -116:
		portraits_wait_2p(controls_port);
		return;
	case -114:
		story_1_start();
		return;
	case -112:
		story_1_wait_layers();
		return;
	case -110:
		story_1_run_2p(controls_port);
		return;
	case -108:
		stage_1_setup_2p();
		return;
	case -106:
		stage_1_title(controls_port);
		return;
	case -104:
		stage_1_begin_2pj(controls_port);
		return;
	case -102:
		stage_1_opening();
		return;
	case -100:
		stage_1_play_2pj();
		return;
	case -98:
		stage_1_over();
		return;
	case -96:
		stage_1_exit_2pj();
		return;
	case -94:
		stage_1_end_phase_2pj(controls_port);
		return;
	case -92:
		bonus_1_setup();
		return;
	case -90:
		bonus_1_draw();
		return;
	case -88:
		bonus_1_intro_phase_2pj();
		return;
	case -86:
		bonus_1_run_2p();
		return;
	case -84:
		bonus_1_end_phase();
		return;
	case -82:
		stage_2_setup_2p();
		return;
	case -80:
		stage_2_title(controls_port);
		return;
	case -78:
		stage_2_begin_2pj(controls_port);
		return;
	case -76:
		stage_2_opening();
		return;
	case -74:
		stage_2_play_2pj();
		return;
	case -72:
		stage_2_after_boss_2pj();
		return;
	case -70:
		stage_2_closing_scene_2p();
		return;
	case -68:
		stage_2_end_phase_2pj(controls_port);
		return;
	case -66:
		stage_3_forest_setup_2p();
		return;
	case -64:
		stage_3_forest_title(controls_port);
		return;
	case -62:
		stage_3_forest_begin_2pj(controls_port);
		return;
	case -60:
		stage_3_forest_opening();
		return;
	case -58:
		stage_3_forest_play_2pj();
		return;
	case -56:
		stage_3_forest_cleared_2pj();
		return;
	case -54:
		stage_3_forest_over_2p();
		return;
	case -52:
		stage_3_forest_exit_2pj();
		return;
	case -50:
		stage_3_forest_end_phase_2pj();
		return;
	case -48:
		stage_3_cemetery_setup_2p();
		return;
	case -46:
		stage_3_cemetery_begin_2pj(controls_port);
		return;
	case -44:
		stage_3_cemetery_opening();
		return;
	case -42:
		stage_3_cemetery_play_2pj();
		return;
	case -40:
		stage_3_cemetery_over();
		return;
	case -38:
		stage_3_cemetery_exit_2pj();
		return;
	case -36:
		stage_3_cemetery_end_phase_2pj(controls_port);
		return;
	case -34:
		stage_4_setup_2p();
		return;
	case -32:
		stage_4_title(controls_port);
		return;
	case -30:
		stage_4_begin_2pj(controls_port);
		return;
	case -28:
		stage_4_opening();
		return;
	case -26:
		stage_4_play_2pj();
		return;
	case -24:
		stage_4_over();
		return;
	case -22:
		stage_4_exit_2pj();
		return;
	case -20:
		stage_4_end_phase_2pj();
		return;
	case -18:
		stage_5_setup_2p();
		return;
	case -16:
		stage_5_title(controls_port);
		return;
	case -14:
		stage_5_begin_2pj(controls_port);
		return;
	case -12:
		stage_5_opening();
		return;
	case -10:
		stage_5_play_2pj();
		return;
	case -8:
		stage_5_over();
		return;
	case -6:
		stage_5_exit_2pj();
		return;
	case -4:
		stage_5_closing_scene_2p(controls_port);
		return;
	case -2:
		stage_5_end_phase_2pj(controls_port);
		return;
	}
}

/* Stage 6's setup: the gauges hidden, the screen and the scene's variables cleared, the sound stopped,
   its stage entry and the step's scene */
void stage_6_setup_4p(void)
{
	uint16_t command = 0;
	uint8_t discarded_read = 0;

	gauges_shown = 0u;
	clear_sprites();
	clear_tile_layers_4p();
	reset_for_stage();
	command = 0u;
	queue_sound_always_4p(command);
	window_bank = 0x13u;
	set_lines(window_bank);
	stage_record_entry = stage_slots[9].record;
	set_step_scene();
	discarded_read = io_read8(tile_chip_scroll_control);
	io_write8(tile_chip_scroll_control, 0u);
	step_phase++;
}

/* Stage 6's setup: the gauges hidden, the screen and the scene's variables cleared, the sound stopped,
   its stage entry and the step's scene */
void stage_6_setup_2p(void)
{
	uint8_t discarded_read = 0;

	stage_setup_start();
	window_bank = 0x13u;
	set_lines(window_bank);
	stage_record_entry = stage_slots[9].record;
	set_step_scene();
	discarded_read = io_read8(tile_chip_scroll_control);
	io_write8(tile_chip_scroll_control, 0u);
	step_phase++;
}

/* Stage 6's title card, run by bank 13 */
void stage_6_title(uint16_t controls_port)
{
	window_bank = 0x13u;
	set_lines(window_bank);
	stage_title_card(controls_port);
}

/* Stage 6's start: its palettes, scroll and music, map scene 8A on both layers, the K052109's 1C80 set
   to 3, bank 12's start, its spawns and objects, stage_players */
uint32_t stage_6_begin_4p(uint16_t palette_job, uint32_t left_caller)
{
	uint16_t ignored16 = 0, ignored16_2 = 0, layer_and_columns = 0, request = 0, scroll_x = 0, scroll_y = 0;

	scroll_x = 0u;
	set_scroll_x(scroll_x);
	scroll_y = 0u;
	set_scroll_y(scroll_y);
	palette_request_kind = 1u;
	request = 0xF8Bu;
	palette_request_4p(palette_job, request);
	play_stage_music();
	io_write8(colour_bases_back_sprites_fixed, 0x3Fu);
	io_write8(colour_bases_layers_a_b, 0x36u);
	map_scene = 0x8Au;
	map_area = 0u;
	set_area_tile_banks();
	layer_and_columns = 0x40u;
	draw_layer_columns(layer_and_columns, &ignored16, &ignored16_2);
	layer_and_columns = 0x12Cu;
	draw_layer_columns_with_floor_map(layer_and_columns);
	left_caller = start_stage_objects_4p(left_caller);
	window_bank = 0x1Fu;
	set_lines(window_bank);
	scene_load_story_settings();
	io_write8(tile_chip_scroll_control, 3u);
	window_bank = 0x12u;
	set_lines(window_bank);
	dream_wave_draw();
	io_write8(colour_bases_back_sprites_fixed, 0x13u);
	io_write8(colour_bases_layers_a_b, 0x2Cu);
	players_present = players_playing;
	step_phase++;
	return left_caller;
}

/* Stage 6's start: its palettes, scroll and music, map scene 8A on both layers, the K052109's 1C80 set
   to 3, bank 12's start, its spawns and objects, stage_players */
uint32_t stage_6_begin_2p(uint16_t palette_job, uint32_t left_caller)
{
	uint16_t ignored16 = 0, ignored16_2 = 0, layer_and_columns = 0, request = 0;

	reset_scroll();
	palette_request_kind = 1u;
	request = 0xF8Bu;
	palette_request_2p(palette_job, request);
	play_stage_music();
	io_write8(colour_bases_back_sprites_fixed, 0x3Fu);
	io_write8(colour_bases_layers_a_b, 0x36u);
	map_scene = 0x8Au;
	map_area = 0u;
	set_area_tile_banks();
	layer_and_columns = 0x40u;
	draw_layer_columns(layer_and_columns, &ignored16, &ignored16_2);
	layer_and_columns = 0x12Cu;
	draw_layer_columns_with_floor_map(layer_and_columns);
	left_caller = start_stage_objects_4p(left_caller);
	window_bank = 0x1Fu;
	set_lines(window_bank);
	scene_load_story_settings();
	io_write8(tile_chip_scroll_control, 3u);
	window_bank = 0x12u;
	set_lines(window_bank);
	dream_wave_draw();
	io_write8(colour_bases_back_sprites_fixed, 0x13u);
	io_write8(colour_bases_layers_a_b, 0x2Cu);
	players_present = players_playing;
	step_phase++;
	return left_caller;
}

/* Stage 6's start: its palettes, scroll and music, map scene 8A on both layers, the K052109's 1C80 set
   to 3, bank 12's start, its spawns and objects, stage_players */
void stage_6_begin_2pj(uint16_t palette_job)
{
	uint16_t ignored16 = 0, ignored16_2 = 0, layer_and_columns = 0, request = 0;

	reset_scroll();
	palette_request_kind = 1u;
	request = 0xF8Bu;
	palette_request_2pj(palette_job, request);
	play_stage_music();
	io_write8(colour_bases_back_sprites_fixed, 0x3Fu);
	io_write8(colour_bases_layers_a_b, 0x36u);
	map_scene = 0x8Au;
	map_area = 0u;
	set_area_tile_banks();
	layer_and_columns = 0x40u;
	draw_layer_columns(layer_and_columns, &ignored16, &ignored16_2);
	layer_and_columns = 0x12Cu;
	draw_layer_columns_with_floor_map(layer_and_columns);
	start_stage_objects_2pj();
	window_bank = 0x1Fu;
	set_lines(window_bank);
	scene_load_story_settings();
	io_write8(tile_chip_scroll_control, 3u);
	window_bank = 0x12u;
	set_lines(window_bank);
	dream_wave_draw();
	io_write8(colour_bases_back_sprites_fixed, 0x13u);
	io_write8(colour_bases_layers_a_b, 0x2Cu);
	players_present = players_playing;
	step_phase++;
}

/* Stage 6's opening, its scene's routine, with bank 13's frame work */
void stage_6_opening(void)
{
	uint16_t u = 0;

	u = stage_opening();
	window_bank = 0x13u;
	set_lines(window_bank);
	stage_scroll(u);
}

/* A frame of stage 6's play; when boss_arrived is set the music moves to the stage's next part */
uint32_t stage_6_play_4p(uint32_t left_caller)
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

/* A frame of stage 6's play; when boss_arrived is set the music moves to the stage's next part */
void stage_6_play_2pj(void)
{
	stage_play_frame_2pj();
	if (boss_arrived != 0u)
	{
		boss_arrived = 0u;
		stage_part++;
		play_stage_music();
	}
}

/* Stage 6 over: the enemies cleared */
void stage_6_over(void)
{
	uint16_t u = 0;

	u = stage_over();
	window_bank = 0x13u;
	set_lines(window_bank);
	stage_scroll(u);
}

/* Stage 6's players leaving */
uint32_t stage_6_exit_4p(uint32_t left_caller)
{
	uint32_t carry = 0;
	uint16_t u = 0;

	stage_players_exit_4p_2p(&u, &left_caller, &carry);
	window_bank = 0x13u;
	set_lines(window_bank);
	stage_scroll(u);
	return left_caller;
}

/* Stage 6's players leaving */
void stage_6_exit_2pj(void)
{
	uint32_t carry = 0;
	uint16_t u = 0;

	stage_players_exit_2pj(&u, &carry);
	window_bank = 0x13u;
	set_lines(window_bank);
	stage_scroll(u);
}

/* Stage 6's closing scene (bank 12) until it clears scene_running */
void stage_6_closing_scene_4p(uint16_t controls_port)
{
	uint16_t u = 0;

	scene_running = 1u;
	window_bank = 0x12u;
	set_lines(window_bank);
	stage_6_end_4p(controls_port);
	u = update_players_4p();
	if (scene_running == 0u)
	{
		step_phase++;
		return;
	}
	window_bank = 0x13u;
	set_lines(window_bank);
	stage_scroll(u);
}

/* Stage 6's closing scene (bank 12) until it clears scene_running */
void stage_6_closing_scene_2p(uint16_t controls_port)
{
	uint16_t u = 0;

	scene_running = 1u;
	window_bank = 0x12u;
	set_lines(window_bank);
	stage_6_end_4p(controls_port);
	u = request_absent_player_palettes();
	if (scene_running == 0u)
	{
		step_phase++;
		return;
	}
	window_bank = 0x13u;
	set_lines(window_bank);
	stage_scroll(u);
}

/* Stage 6's closing scene (bank 12) until it clears scene_running */
void stage_6_closing_scene_2pj(void)
{
	uint16_t u = 0;

	scene_running = 1u;
	window_bank = 0x1Fu;
	set_lines(window_bank);
	unused_events_actor_50();
	u = request_absent_player_palettes();
	if (scene_running != 0u)
	{
		window_bank = 0x13u;
		set_lines(window_bank);
		stage_scroll(u);
		return;
	}
	step_phase++;
}

/* Stage 6's end (bank 12) until it clears scene_running; then the K052109's 1C80 cleared, the sound
   stopped and the next step */
void stage_6_end_phase_4p(uint16_t controls_port)
{
	uint16_t command = 0;
	uint8_t discarded_read = 0;

	scene_running = 1u;
	window_bank = 0x12u;
	set_lines(window_bank);
	stage_6_wake_4p(controls_port);
	if (scene_running != 0u)
		return;
	discarded_read = io_read8(tile_chip_scroll_control);
	io_write8(tile_chip_scroll_control, 0u);
	command = 0u;
	queue_sound_always_4p(command);
	game_step++;
	step_phase = 0u;
	step_subphase = 0u;
	step_countdown = 0u;
}

/* Stage 6's end (bank 12) until it clears scene_running; then the K052109's 1C80 cleared, the sound
   stopped and the next step */
void stage_6_end_phase_2pj(uint16_t controls_port)
{
	uint32_t zero = 0, negative = 0, overflow = 0, carry = 0;
	uint16_t command = 0;
	uint8_t discarded_read = 0;

	scene_running = 1u;
	window_bank = 0x12u;
	set_lines(window_bank);
	stage_6_wake_2pj(controls_port);
	if (scene_running != 0u)
		return;
	discarded_read = io_read8(tile_chip_scroll_control);
	io_write8(tile_chip_scroll_control, 0u);
	command = 0u;
	queue_sound_always_2pj(command, &zero, &negative, &overflow, &carry);
	game_step++;
	step_phase = 0u;
	step_subphase = 0u;
	step_countdown = 0u;
}

void sub_07A998(uint16_t controls_port)
{
	uint16_t u = 0;

	scene_running = 1u;
	window_bank = 0x12u;
	set_lines(window_bank);
	stage_6_end_2pj(controls_port);
	u = request_absent_player_palettes();
	if (scene_running != 0u)
	{
		window_bank = 0x13u;
		set_lines(window_bank);
		stage_scroll(u);
		return;
	}
	step_phase++;
}
