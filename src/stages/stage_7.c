/**
 *    Name:        stages/stage_7.c
 *    Description: stage 7, Channel 6
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-11-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Step 13, stage 7 (Channel 6), by step_phase */
uint32_t step_stage_7_4p(uint16_t controls_port)
{
	uint32_t left_caller = 0;

	switch ((int8_t)(uint8_t)((uint32_t)step_phase << 1))
	{
	case 0:
		left_caller = 0u;
		stage_7_setup_4p();
		return left_caller;
	case 2:
		left_caller = 0u;
		stage_7_title(controls_port);
		return left_caller;
	case 4:
		left_caller = 0u;
		return stage_7_begin_4p(controls_port, left_caller);
	case 6:
		left_caller = 0u;
		stage_7_opening();
		return left_caller;
	case 8:
		left_caller = 0u;
		return stage_7_play_4p(left_caller);
	case 10:
		left_caller = 0u;
		stage_7_over();
		return left_caller;
	case 12:
		left_caller = 0u;
		return stage_7_exit_4p(left_caller);
	case 14:
		left_caller = 0u;
		return stage_7_closing_scene_4p(controls_port, left_caller);
	case 16:
		left_caller = 0u;
		return stage_7_end_phase_4p(controls_port, left_caller);
	case 18:
		left_caller = 0u;
		stage_8_setup_4p();
		return left_caller;
	case 20:
		left_caller = 0u;
		stage_8_title(controls_port);
		return left_caller;
	case 22:
		left_caller = 0u;
		stage_8_entrance(controls_port);
		return left_caller;
	case 24:
		left_caller = 0u;
		return stage_8_begin_4p(controls_port, left_caller);
	case 26:
		left_caller = 0u;
		stage_8_opening_4p();
		return left_caller;
	case 28:
		left_caller = 0u;
		return stage_8_play_4p(left_caller);
	case 30:
		left_caller = 0u;
		return stage_8_first_part_exit_4p(left_caller);
	case 32:
		left_caller = 0u;
		return stage_8_story_4p(controls_port, left_caller);
	case 34:
		left_caller = 0u;
		return stage_8_robot_entrance_4p(left_caller);
	case 36:
		left_caller = 0u;
		return stage_8_final_fight_4p(left_caller);
	case 38:
		left_caller = 0u;
		stage_8_over();
		return left_caller;
	case 40:
		left_caller = 0u;
		return stage_8_exit_4p(left_caller);
	case 42:
		left_caller = 0u;
		return stage_8_closing_scene_4p(left_caller);
	case 44:
		left_caller = 0u;
		return stage_8_objects_wait_4p(left_caller);
	case 46:
		left_caller = 0u;
		return stage_8_end_phase_4p(controls_port, left_caller);
	case 48:
		left_caller = 0u;
		ending_setup_4p();
		return left_caller;
	case 50:
		left_caller = 0u;
		ending_run_4p(controls_port);
		return left_caller;
	case 52:
		left_caller = 0u;
		ending_end();
		return left_caller;
	case 54:
		left_caller = 0u;
		game_over_start();
		return left_caller;
	case 56:
		left_caller = 0u;
		game_over_show();
		return left_caller;
	case 58:
		left_caller = 0u;
		game_over_wait();
		return left_caller;
	case 60:
		left_caller = 0u;
		name_entry_start_4p(controls_port);
		return left_caller;
	case 62:
		left_caller = 0u;
		name_entry_run_4p();
		return left_caller;
	case 64:
		left_caller = 0u;
		name_entry_end_4p();
		return left_caller;
	case -102:
		left_caller = 0u;
		stage_2_after_boss_4p();
		return left_caller;
	case -100:
		left_caller = 0u;
		stage_2_closing_scene_4p();
		return left_caller;
	case -98:
		left_caller = 0u;
		stage_2_end_phase_4p(controls_port);
		return left_caller;
	case -96:
		left_caller = 0u;
		stage_3_forest_setup_4p();
		return left_caller;
	case -94:
		left_caller = 0u;
		stage_3_forest_title(controls_port);
		return left_caller;
	case -92:
		left_caller = 0u;
		return stage_3_forest_begin_4p(controls_port, left_caller);
	case -90:
		left_caller = 0u;
		stage_3_forest_opening();
		return left_caller;
	case -88:
		left_caller = 0u;
		return stage_3_forest_play_4p(left_caller);
	case -86:
		left_caller = 0u;
		return stage_3_forest_cleared_4p(left_caller);
	case -84:
		left_caller = 0u;
		stage_3_forest_over_4p();
		return left_caller;
	case -82:
		left_caller = 0u;
		return stage_3_forest_exit_4p(left_caller);
	case -80:
		return stage_3_forest_end_phase_4p();
	case -78:
		left_caller = 0u;
		stage_3_cemetery_setup_4p();
		return left_caller;
	case -76:
		left_caller = 0u;
		return stage_3_cemetery_begin_4p(controls_port, left_caller);
	case -74:
		left_caller = 0u;
		stage_3_cemetery_opening();
		return left_caller;
	case -72:
		left_caller = 0u;
		return stage_3_cemetery_play_4p(left_caller);
	case -70:
		left_caller = 0u;
		stage_3_cemetery_over();
		return left_caller;
	case -68:
		left_caller = 0u;
		return stage_3_cemetery_exit_4p(left_caller);
	case -66:
		left_caller = 0u;
		return stage_3_cemetery_end_phase_4p(controls_port, left_caller);
	case -64:
		left_caller = 0u;
		stage_4_setup_4p();
		return left_caller;
	case -62:
		left_caller = 0u;
		stage_4_title(controls_port);
		return left_caller;
	case -60:
		left_caller = 0u;
		return stage_4_begin_4p(controls_port, left_caller);
	case -58:
		left_caller = 0u;
		stage_4_opening();
		return left_caller;
	case -56:
		left_caller = 0u;
		return stage_4_play_4p(left_caller);
	case -54:
		left_caller = 0u;
		stage_4_over();
		return left_caller;
	case -52:
		left_caller = 0u;
		return stage_4_exit_4p(left_caller);
	case -50:
		left_caller = 0u;
		return stage_4_end_phase_4p(left_caller);
	case -48:
		left_caller = 0u;
		stage_5_setup_4p();
		return left_caller;
	case -46:
		left_caller = 0u;
		stage_5_title(controls_port);
		return left_caller;
	case -44:
		left_caller = 0u;
		return stage_5_begin_4p(controls_port, left_caller);
	case -42:
		left_caller = 0u;
		stage_5_opening();
		return left_caller;
	case -40:
		left_caller = 0u;
		return stage_5_play_4p(left_caller);
	case -38:
		left_caller = 0u;
		stage_5_over();
		return left_caller;
	case -36:
		left_caller = 0u;
		return stage_5_exit_4p(left_caller);
	case -34:
		left_caller = 0u;
		stage_5_closing_scene_4p(controls_port);
		return left_caller;
	case -32:
		left_caller = 0u;
		stage_5_end_phase_4p(controls_port);
		return left_caller;
	case -30:
		left_caller = 0u;
		stage_6_setup_4p();
		return left_caller;
	case -28:
		left_caller = 0u;
		stage_6_title(controls_port);
		return left_caller;
	case -26:
		left_caller = 0u;
		return stage_6_begin_4p(controls_port, left_caller);
	case -24:
		left_caller = 0u;
		stage_6_opening();
		return left_caller;
	case -22:
		left_caller = 0u;
		return stage_6_play_4p(left_caller);
	case -20:
		left_caller = 0u;
		stage_6_over();
		return left_caller;
	case -18:
		left_caller = 0u;
		return stage_6_exit_4p(left_caller);
	case -16:
		left_caller = 0u;
		stage_6_closing_scene_4p(controls_port);
		return left_caller;
	case -14:
		left_caller = 0u;
		stage_6_end_phase_4p(controls_port);
		return left_caller;
	case -12:
		left_caller = 0u;
		bonus_2_setup();
		return left_caller;
	case -10:
		left_caller = 0u;
		bonus_2_draw();
		return left_caller;
	case -8:
		left_caller = 0u;
		bonus_2_intro_phase_4p();
		return left_caller;
	case -6:
		left_caller = 0u;
		bonus_2_run_4p();
		return left_caller;
	case -4:
		left_caller = 0u;
		bonus_2_wait();
		return left_caller;
	case -2:
		left_caller = 0u;
		bonus_2_end_phase(controls_port);
		return left_caller;
	}
	unreachable();
}

/* Step 13, stage 7 (Channel 6), by step_phase */
uint32_t step_stage_7_2p(uint16_t controls_port)
{
	uint32_t left_caller = 0;

	switch ((int8_t)(uint8_t)((uint32_t)step_phase << 1))
	{
	case 0:
		left_caller = 0u;
		stage_7_setup_2p();
		return left_caller;
	case 2:
		left_caller = 0u;
		stage_7_title(controls_port);
		return left_caller;
	case 4:
		left_caller = 0u;
		return stage_7_begin_2p(controls_port, left_caller);
	case 6:
		left_caller = 0u;
		stage_7_opening();
		return left_caller;
	case 8:
		left_caller = 0u;
		return stage_7_play_4p(left_caller);
	case 10:
		left_caller = 0u;
		stage_7_over();
		return left_caller;
	case 12:
		left_caller = 0u;
		return stage_7_exit_4p(left_caller);
	case 14:
		left_caller = 0u;
		return stage_7_closing_scene_2p(controls_port, left_caller);
	case 16:
		left_caller = 0u;
		return stage_7_end_phase_4p(controls_port, left_caller);
	case 18:
		left_caller = 0u;
		stage_8_setup_2p();
		return left_caller;
	case 20:
		left_caller = 0u;
		stage_8_title(controls_port);
		return left_caller;
	case 22:
		left_caller = 0u;
		stage_8_entrance(controls_port);
		return left_caller;
	case 24:
		left_caller = 0u;
		return stage_8_begin_2p(controls_port, left_caller);
	case 26:
		left_caller = 0u;
		stage_8_opening_2p();
		return left_caller;
	case 28:
		left_caller = 0u;
		return stage_8_play_4p(left_caller);
	case 30:
		left_caller = 0u;
		return stage_8_first_part_exit_4p(left_caller);
	case 32:
		left_caller = 0u;
		return stage_8_story_2p(controls_port, left_caller);
	case 34:
		left_caller = 0u;
		return stage_8_robot_entrance_2p(left_caller);
	case 36:
		left_caller = 0u;
		return stage_8_final_fight_4p(left_caller);
	case 38:
		left_caller = 0u;
		stage_8_over();
		return left_caller;
	case 40:
		left_caller = 0u;
		return stage_8_exit_4p(left_caller);
	case 42:
		left_caller = 0u;
		return stage_8_closing_scene_2p(left_caller);
	case 44:
		left_caller = 0u;
		return stage_8_objects_wait_4p(left_caller);
	case 46:
		left_caller = 0u;
		return stage_8_end_phase_4p(controls_port, left_caller);
	case 48:
		left_caller = 0u;
		ending_setup_4p();
		return left_caller;
	case 50:
		left_caller = 0u;
		ending_run_4p(controls_port);
		return left_caller;
	case 52:
		left_caller = 0u;
		ending_end();
		return left_caller;
	case 54:
		left_caller = 0u;
		game_over_start();
		return left_caller;
	case 56:
		left_caller = 0u;
		game_over_show();
		return left_caller;
	case 58:
		left_caller = 0u;
		game_over_wait();
		return left_caller;
	case 60:
		left_caller = 0u;
		name_entry_start_4p(controls_port);
		return left_caller;
	case 62:
		left_caller = 0u;
		name_entry_run_4p();
		return left_caller;
	case 64:
		left_caller = 0u;
		name_entry_end_4p();
		return left_caller;
	case -128:
		left_caller = 0u;
		stage_1_over();
		return left_caller;
	case -126:
		left_caller = 0u;
		return stage_1_exit_4p(left_caller);
	case -124:
		left_caller = 0u;
		return stage_1_end_phase_2p(controls_port, left_caller);
	case -122:
		left_caller = 0u;
		bonus_1_setup();
		return left_caller;
	case -120:
		left_caller = 0u;
		bonus_1_draw();
		return left_caller;
	case -118:
		left_caller = 0u;
		bonus_1_intro_phase_2p();
		return left_caller;
	case -116:
		left_caller = 0u;
		bonus_1_run_2p();
		return left_caller;
	case -114:
		left_caller = 0u;
		bonus_1_end_phase();
		return left_caller;
	case -112:
		left_caller = 0u;
		stage_2_setup_2p();
		return left_caller;
	case -110:
		left_caller = 0u;
		stage_2_title(controls_port);
		return left_caller;
	case -108:
		left_caller = 0u;
		return stage_2_begin_2p(controls_port, left_caller);
	case -106:
		left_caller = 0u;
		stage_2_opening();
		return left_caller;
	case -104:
		left_caller = 0u;
		return stage_2_play_4p(left_caller);
	case -102:
		left_caller = 0u;
		stage_2_after_boss_4p();
		return left_caller;
	case -100:
		left_caller = 0u;
		stage_2_closing_scene_2p();
		return left_caller;
	case -98:
		left_caller = 0u;
		stage_2_end_phase_4p(controls_port);
		return left_caller;
	case -96:
		left_caller = 0u;
		stage_3_forest_setup_2p();
		return left_caller;
	case -94:
		left_caller = 0u;
		stage_3_forest_title(controls_port);
		return left_caller;
	case -92:
		left_caller = 0u;
		return stage_3_forest_begin_2p(controls_port, left_caller);
	case -90:
		left_caller = 0u;
		stage_3_forest_opening();
		return left_caller;
	case -88:
		left_caller = 0u;
		return stage_3_forest_play_4p(left_caller);
	case -86:
		left_caller = 0u;
		return stage_3_forest_cleared_2p(left_caller);
	case -84:
		left_caller = 0u;
		stage_3_forest_over_2p();
		return left_caller;
	case -82:
		left_caller = 0u;
		return stage_3_forest_exit_2p(left_caller);
	case -80:
		return stage_3_forest_end_phase_2p();
	case -78:
		left_caller = 0u;
		stage_3_cemetery_setup_2p();
		return left_caller;
	case -76:
		left_caller = 0u;
		return stage_3_cemetery_begin_4p(controls_port, left_caller);
	case -74:
		left_caller = 0u;
		stage_3_cemetery_opening();
		return left_caller;
	case -72:
		left_caller = 0u;
		return stage_3_cemetery_play_4p(left_caller);
	case -70:
		left_caller = 0u;
		stage_3_cemetery_over();
		return left_caller;
	case -68:
		left_caller = 0u;
		return stage_3_cemetery_exit_4p(left_caller);
	case -66:
		left_caller = 0u;
		return stage_3_cemetery_end_phase_2p(controls_port, left_caller);
	case -64:
		left_caller = 0u;
		stage_4_setup_2p();
		return left_caller;
	case -62:
		left_caller = 0u;
		stage_4_title(controls_port);
		return left_caller;
	case -60:
		left_caller = 0u;
		return stage_4_begin_2p(controls_port, left_caller);
	case -58:
		left_caller = 0u;
		stage_4_opening();
		return left_caller;
	case -56:
		left_caller = 0u;
		return stage_4_play_4p(left_caller);
	case -54:
		left_caller = 0u;
		stage_4_over();
		return left_caller;
	case -52:
		left_caller = 0u;
		return stage_4_exit_4p(left_caller);
	case -50:
		left_caller = 0u;
		return stage_4_end_phase_2p(left_caller);
	case -48:
		left_caller = 0u;
		stage_5_setup_2p();
		return left_caller;
	case -46:
		left_caller = 0u;
		stage_5_title(controls_port);
		return left_caller;
	case -44:
		left_caller = 0u;
		return stage_5_begin_2p(controls_port, left_caller);
	case -42:
		left_caller = 0u;
		stage_5_opening();
		return left_caller;
	case -40:
		left_caller = 0u;
		return stage_5_play_4p(left_caller);
	case -38:
		left_caller = 0u;
		stage_5_over();
		return left_caller;
	case -36:
		left_caller = 0u;
		return stage_5_exit_2p(left_caller);
	case -34:
		left_caller = 0u;
		stage_5_closing_scene_2p(controls_port);
		return left_caller;
	case -32:
		left_caller = 0u;
		stage_5_end_phase_4p(controls_port);
		return left_caller;
	case -30:
		left_caller = 0u;
		stage_6_setup_2p();
		return left_caller;
	case -28:
		left_caller = 0u;
		stage_6_title(controls_port);
		return left_caller;
	case -26:
		left_caller = 0u;
		return stage_6_begin_2p(controls_port, left_caller);
	case -24:
		left_caller = 0u;
		stage_6_opening();
		return left_caller;
	case -22:
		left_caller = 0u;
		return stage_6_play_4p(left_caller);
	case -20:
		left_caller = 0u;
		stage_6_over();
		return left_caller;
	case -18:
		left_caller = 0u;
		return stage_6_exit_4p(left_caller);
	case -16:
		left_caller = 0u;
		stage_6_closing_scene_2p(controls_port);
		return left_caller;
	case -14:
		left_caller = 0u;
		stage_6_end_phase_4p(controls_port);
		return left_caller;
	case -12:
		left_caller = 0u;
		bonus_2_setup();
		return left_caller;
	case -10:
		left_caller = 0u;
		bonus_2_draw();
		return left_caller;
	case -8:
		left_caller = 0u;
		bonus_2_intro_phase_2p();
		return left_caller;
	case -6:
		left_caller = 0u;
		bonus_2_run_2p();
		return left_caller;
	case -4:
		left_caller = 0u;
		bonus_2_wait();
		return left_caller;
	case -2:
		left_caller = 0u;
		bonus_2_end_phase(controls_port);
		return left_caller;
	}
	unreachable();
}

/* Step 13, stage 7 (Channel 6), by step_phase */
void step_stage_7_2pj(uint16_t controls_port)
{
	switch ((int8_t)(uint8_t)((uint32_t)step_phase << 1))
	{
	case 0:
		stage_7_setup_2p();
		return;
	case 2:
		stage_7_title(controls_port);
		return;
	case 4:
		stage_7_begin_2pj(controls_port);
		return;
	case 6:
		stage_7_opening();
		return;
	case 8:
		stage_7_play_2pj();
		return;
	case 10:
		stage_7_over();
		return;
	case 12:
		stage_7_exit_2pj();
		return;
	case 14:
		stage_7_closing_scene_2pj(controls_port);
		return;
	case 16:
		stage_7_end_phase_2pj(controls_port);
		return;
	case 18:
		stage_8_setup_2p();
		return;
	case 20:
		stage_8_title(controls_port);
		return;
	case 22:
		stage_8_entrance(controls_port);
		return;
	case 24:
		stage_8_begin_2pj(controls_port);
		return;
	case 26:
		stage_8_opening_2p();
		return;
	case 28:
		stage_8_play_2pj();
		return;
	case 30:
		stage_8_first_part_exit_2pj();
		return;
	case 32:
		stage_8_story_2pj(controls_port);
		return;
	case 34:
		stage_8_robot_entrance_2pj();
		return;
	case 36:
		stage_8_final_fight_2pj();
		return;
	case 38:
		stage_8_over();
		return;
	case 40:
		stage_8_exit_2pj();
		return;
	case 42:
		stage_8_closing_scene_2pj();
		return;
	case 44:
		stage_8_objects_wait_2pj();
		return;
	case 46:
		stage_8_end_phase_2pj(controls_port);
		return;
	case 48:
		ending_setup_2pj();
		return;
	case 50:
		ending_run_2pj(controls_port);
		return;
	case 52:
		game_over_start();
		return;
	case 54:
		game_over_show();
		return;
	case 56:
		game_over_wait();
		return;
	case 58:
		name_entry_start_2pj(controls_port);
		return;
	case 60:
		sub_07B035();
		return;
	case 62:
		name_entry_end_2pj();
		return;
	case -128:
		stage_1_exit_2pj();
		return;
	case -126:
		stage_1_end_phase_2pj(controls_port);
		return;
	case -124:
		bonus_1_setup();
		return;
	case -122:
		bonus_1_draw();
		return;
	case -120:
		bonus_1_intro_phase_2pj();
		return;
	case -118:
		bonus_1_run_2p();
		return;
	case -116:
		bonus_1_end_phase();
		return;
	case -114:
		stage_2_setup_2p();
		return;
	case -112:
		stage_2_title(controls_port);
		return;
	case -110:
		stage_2_begin_2pj(controls_port);
		return;
	case -108:
		stage_2_opening();
		return;
	case -106:
		stage_2_play_2pj();
		return;
	case -104:
		stage_2_after_boss_2pj();
		return;
	case -102:
		stage_2_closing_scene_2p();
		return;
	case -100:
		stage_2_end_phase_2pj(controls_port);
		return;
	case -98:
		stage_3_forest_setup_2p();
		return;
	case -96:
		stage_3_forest_title(controls_port);
		return;
	case -94:
		stage_3_forest_begin_2pj(controls_port);
		return;
	case -92:
		stage_3_forest_opening();
		return;
	case -90:
		stage_3_forest_play_2pj();
		return;
	case -88:
		stage_3_forest_cleared_2pj();
		return;
	case -86:
		stage_3_forest_over_2p();
		return;
	case -84:
		stage_3_forest_exit_2pj();
		return;
	case -82:
		stage_3_forest_end_phase_2pj();
		return;
	case -80:
		stage_3_cemetery_setup_2p();
		return;
	case -78:
		stage_3_cemetery_begin_2pj(controls_port);
		return;
	case -76:
		stage_3_cemetery_opening();
		return;
	case -74:
		stage_3_cemetery_play_2pj();
		return;
	case -72:
		stage_3_cemetery_over();
		return;
	case -70:
		stage_3_cemetery_exit_2pj();
		return;
	case -68:
		stage_3_cemetery_end_phase_2pj(controls_port);
		return;
	case -66:
		stage_4_setup_2p();
		return;
	case -64:
		stage_4_title(controls_port);
		return;
	case -62:
		stage_4_begin_2pj(controls_port);
		return;
	case -60:
		stage_4_opening();
		return;
	case -58:
		stage_4_play_2pj();
		return;
	case -56:
		stage_4_over();
		return;
	case -54:
		stage_4_exit_2pj();
		return;
	case -52:
		stage_4_end_phase_2pj();
		return;
	case -50:
		stage_5_setup_2p();
		return;
	case -48:
		stage_5_title(controls_port);
		return;
	case -46:
		stage_5_begin_2pj(controls_port);
		return;
	case -44:
		stage_5_opening();
		return;
	case -42:
		stage_5_play_2pj();
		return;
	case -40:
		stage_5_over();
		return;
	case -38:
		stage_5_exit_2pj();
		return;
	case -36:
		stage_5_closing_scene_2p(controls_port);
		return;
	case -34:
		stage_5_end_phase_2pj(controls_port);
		return;
	case -32:
		stage_6_setup_2p();
		return;
	case -30:
		stage_6_title(controls_port);
		return;
	case -28:
		stage_6_begin_2pj(controls_port);
		return;
	case -26:
		stage_6_opening();
		return;
	case -24:
		stage_6_play_2pj();
		return;
	case -22:
		stage_6_over();
		return;
	case -20:
		stage_6_exit_2pj();
		return;
	case -18:
		stage_6_closing_scene_2pj();
		return;
	case -16:
		sub_07A998(controls_port);
		return;
	case -14:
		stage_6_end_phase_2pj(controls_port);
		return;
	case -12:
		bonus_2_setup();
		return;
	case -10:
		bonus_2_draw();
		return;
	case -8:
		bonus_2_intro_phase_2pj();
		return;
	case -6:
		bonus_2_run_2p();
		return;
	case -4:
		bonus_2_wait();
		return;
	case -2:
		bonus_2_end_phase(controls_port);
		return;
	}
}

/* Stage 7's setup: the gauges hidden, the screen and the scene's variables cleared, the sound stopped,
   its stage entry and the step's scene */
void stage_7_setup_4p(void)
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
	stage_record_entry = stage_slots[7].record;
	set_step_scene();
	step_phase++;
}

/* Stage 7's setup: the gauges hidden, the screen and the scene's variables cleared, the sound stopped,
   its stage entry and the step's scene */
void stage_7_setup_2p(void)
{
	stage_setup_start();
	window_bank = 0x13u;
	set_lines(window_bank);
	stage_record_entry = stage_slots[7].record;
	set_step_scene();
	step_phase++;
}

/* Stage 7's title card, run by bank 13 */
void stage_7_title(uint16_t controls_port)
{
	window_bank = 0x13u;
	set_lines(window_bank);
	stage_title_card(controls_port);
}

/* Stage 7's start: the scroll, then the rest of it in stage_7_begin_scene */
uint32_t stage_7_begin_4p(uint16_t palette_job, uint32_t left_caller)
{
	uint16_t scroll_x = 0, scroll_y = 0;

	scroll_x = 0u;
	set_scroll_x(scroll_x);
	scroll_y = 0u;
	set_scroll_y(scroll_y);
	return stage_7_begin_scene_4p(palette_job, left_caller);
}

/* Stage 7's start: the scroll (reset_scroll), then the rest of it in stage_7_begin_scene */
uint32_t stage_7_begin_2p(uint16_t palette_job, uint32_t left_caller)
{
	reset_scroll();
	return stage_7_begin_scene_4p(palette_job, left_caller);
}

/* Stage 7's start: the scroll (reset_scroll), then the rest of it in stage_7_begin_scene */
void stage_7_begin_2pj(uint16_t palette_job)
{
	reset_scroll();
	stage_7_begin_scene_2pj(palette_job);
}

/* The rest of stage 7's start: its palettes and palette effect, music, map scene 8C on both layers, its
   spawns and objects, stage_players */
uint32_t stage_7_begin_scene_4p(uint16_t palette_job, uint32_t left_caller)
{
	uint16_t ignored16 = 0, ignored16_2 = 0, layer_and_columns = 0, request = 0;

	palette_request_kind = 1u;
	request = 0xF8Du;
	palette_job = palette_request_4p_2p(palette_job, request);
	palette_request_kind = 2u;
	request = 0x29u;
	palette_request_4p_2p(palette_job, request);
	play_stage_music();
	io_write8(colour_bases_back_sprites_fixed, 0x3Fu);
	io_write8(colour_bases_layers_a_b, 0x36u);
	map_scene = 0x8Cu;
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

/* The rest of stage 7's start: its palettes and palette effect, music, map scene 8C on both layers, its
   spawns and objects, stage_players */
void stage_7_begin_scene_2pj(uint16_t palette_job)
{
	uint16_t ignored16 = 0, ignored16_2 = 0, layer_and_columns = 0, request = 0;

	palette_request_kind = 1u;
	request = 0xF8Du;
	palette_job = palette_request_2pj(palette_job, request);
	palette_request_kind = 2u;
	request = 0x29u;
	palette_request_2pj(palette_job, request);
	play_stage_music();
	io_write8(colour_bases_back_sprites_fixed, 0x3Fu);
	io_write8(colour_bases_layers_a_b, 0x36u);
	map_scene = 0x8Cu;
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

/* Stage 7's opening, its scene's routine */
void stage_7_opening(void)
{
	stage_opening();
}

/* A frame of stage 7's play; when boss_arrived is set the music moves to the stage's next part */
uint32_t stage_7_play_4p(uint32_t left_caller)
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

/* A frame of stage 7's play; when boss_arrived is set the music moves to the stage's next part */
void stage_7_play_2pj(void)
{
	stage_play_frame_2pj();
	if (boss_arrived != 0u)
	{
		boss_arrived = 0u;
		stage_part++;
		play_stage_music();
	}
}

/* Stage 7 over: the enemies cleared */
void stage_7_over(void)
{
	stage_over();
}

/* Stage 7's players leaving; when they are out, stage_record_entry moves to its next entry */
uint32_t stage_7_exit_4p(uint32_t left_caller)
{
	uint32_t players_out = 0;
	uint16_t ignored16 = 0;

	stage_players_exit_4p_2p(&ignored16, &left_caller, &players_out);
	if (players_out)
		stage_record_entry += 4u;
	return left_caller;
}

/* Stage 7's players leaving; when they are out, stage_record_entry moves to its next entry */
void stage_7_exit_2pj(void)
{
	uint32_t players_out = 0;
	uint16_t ignored16 = 0;

	stage_players_exit_2pj(&ignored16, &players_out);
	if (players_out)
		stage_record_entry += 4u;
}

/* Stage 7's closing scene (bank 12 and the actor's story script) until it clears scene_running; then
   18E0-18FF cleared */
uint32_t stage_7_closing_scene_4p(uint16_t controls_port, uint32_t left_caller)
{
	uint16_t clear_from = 0, clear_to = 0;

	scene_running = 1u;
	window_bank = 0x12u;
	set_lines(window_bank);
	controls_port = stage_7_scene_4p(controls_port);
	window_bank = 0x1Fu;
	set_lines(window_bank);
	controls_port = story_stage_7_end(controls_port);
	run_list_1_objects_4p(&controls_port, &left_caller);
	controls_port = run_child_objects_4p(controls_port);
	if (scene_running != 0u)
	{
		window_bank = 0x13u;
		set_lines(window_bank);
		stage_scroll(controls_port);
		update_players_4p();
		return left_caller;
	}
	clear_from = scene_state;
	clear_to = scene_substate;
	io_write8(scene_state, 0u);
	controls_port = 0x1Fu;
	while (controls_port != 0u)
	{
		mem_write8(clear_to, mem_read8(clear_from));
		clear_from++;
		clear_to++;
		controls_port--;
	}
	step_phase++;
	window_bank = 0x13u;
	set_lines(window_bank);
	stage_scroll(controls_port);
	update_players_4p();
	return left_caller;
}

/* Stage 7's closing scene (bank 12 and the actor's story script) until it clears scene_running; then
   18E0-18FF cleared */
uint32_t stage_7_closing_scene_2p(uint16_t controls_port, uint32_t left_caller)
{
	uint16_t clear_from = 0, clear_to = 0;

	scene_running = 1u;
	window_bank = 0x12u;
	set_lines(window_bank);
	controls_port = stage_7_scene_4p(controls_port);
	window_bank = 0x1Fu;
	set_lines(window_bank);
	controls_port = story_stage_7_end(controls_port);
	run_list_1_objects_4p(&controls_port, &left_caller);
	controls_port = run_child_objects_4p(controls_port);
	if (scene_running != 0u)
	{
		window_bank = 0x13u;
		set_lines(window_bank);
		stage_scroll(controls_port);
		request_absent_player_palettes();
		return left_caller;
	}
	clear_from = scene_state;
	clear_to = scene_substate;
	io_write8(scene_state, 0u);
	controls_port = 0x1Fu;
	while (controls_port != 0u)
	{
		mem_write8(clear_to, mem_read8(clear_from));
		clear_from++;
		clear_to++;
		controls_port--;
	}
	step_phase++;
	window_bank = 0x13u;
	set_lines(window_bank);
	stage_scroll(controls_port);
	request_absent_player_palettes();
	return left_caller;
}

/* Stage 7's closing scene (bank 12 and the actor's story script) until it clears scene_running; then
   18E0-18FF cleared */
void stage_7_closing_scene_2pj(uint16_t controls_port)
{
	uint16_t clear_from = 0, clear_to = 0;

	scene_running = 1u;
	window_bank = 0x12u;
	set_lines(window_bank);
	controls_port = stage_7_scene_2pj(controls_port);
	window_bank = 0x1Fu;
	set_lines(window_bank);
	controls_port = story_stage_7_end(controls_port);
	controls_port = run_list_1_objects_2pj(controls_port);
	controls_port = run_child_objects_2pj(controls_port);
	if (scene_running != 0u)
	{
		window_bank = 0x13u;
		set_lines(window_bank);
		stage_scroll(controls_port);
		request_absent_player_palettes();
		return;
	}
	clear_from = scene_state;
	clear_to = scene_substate;
	io_write8(scene_state, 0u);
	controls_port = 0x1Fu;
	while (controls_port != 0u)
	{
		mem_write8(clear_to, mem_read8(clear_from));
		clear_from++;
		clear_to++;
		controls_port--;
	}
	step_phase++;
	window_bank = 0x13u;
	set_lines(window_bank);
	stage_scroll(controls_port);
	request_absent_player_palettes();
}

/* Stage 7's end (bank 12) until it clears scene_running; then the next step and the background colour
   reset */
uint32_t stage_7_end_phase_4p(uint16_t controls_port, uint32_t left_caller)
{
	uint16_t request = 0;

	scene_running = 1u;
	window_bank = 0x12u;
	set_lines(window_bank);
	controls_port = stage_7_end_4p(controls_port);
	run_list_1_objects_4p(&controls_port, &left_caller);
	controls_port = run_child_objects_4p(controls_port);
	if (scene_running == 0u)
	{
		game_step++;
		step_phase = 0u;
		step_subphase = 0u;
		step_countdown = 0u;
		palette_request_kind = 3u;
		request = 0u;
		palette_request_4p_2p(controls_port, request);
	}
	return left_caller;
}

/* Stage 7's end (bank 12) until it clears scene_running; then the next step and the background colour
   reset */
void stage_7_end_phase_2pj(uint16_t controls_port)
{
	uint16_t request = 0;

	scene_running = 1u;
	window_bank = 0x12u;
	set_lines(window_bank);
	controls_port = stage_7_end_2pj(controls_port);
	controls_port = run_list_1_objects_2pj(controls_port);
	controls_port = run_child_objects_2pj(controls_port);
	if (scene_running == 0u)
	{
		game_step++;
		step_phase = 0u;
		step_subphase = 0u;
		step_countdown = 0u;
		palette_request_kind = 3u;
		request = 0u;
		palette_request_2pj(controls_port, request);
	}
}

/* Not code of its own: where an entry past the end of the palette effects' commands would lead, the
   middle of stage 7's exit routine; the game never goes there. */
void palette_effects_overrun(uint16_t x)
{
	stage_record_entry = x;
}
