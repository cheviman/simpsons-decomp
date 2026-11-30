/**
 *    Name:        stages/bonus_2.c
 *    Description: bonus stage 2
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-11-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Step 12, bonus stage 2, by step_phase, the gauges hidden */
uint32_t step_bonus_2_4p(uint16_t controls_port)
{
	uint32_t left_caller = 0;

	gauges_shown = 0u;
	switch ((int8_t)(uint8_t)((uint32_t)step_phase << 1))
	{
	case 0:
		left_caller = 0u;
		bonus_2_setup();
		return left_caller;
	case 2:
		left_caller = 0u;
		bonus_2_draw();
		return left_caller;
	case 4:
		left_caller = 0u;
		bonus_2_intro_phase_4p();
		return left_caller;
	case 6:
		left_caller = 0u;
		bonus_2_run_4p();
		return left_caller;
	case 8:
		left_caller = 0u;
		bonus_2_wait();
		return left_caller;
	case 10:
		left_caller = 0u;
		bonus_2_end_phase(controls_port);
		return left_caller;
	case 12:
		left_caller = 0u;
		stage_7_setup_4p();
		return left_caller;
	case 14:
		left_caller = 0u;
		stage_7_title(controls_port);
		return left_caller;
	case 16:
		left_caller = 0u;
		return stage_7_begin_4p(controls_port, left_caller);
	case 18:
		left_caller = 0u;
		stage_7_opening();
		return left_caller;
	case 20:
		left_caller = 0u;
		return stage_7_play_4p(left_caller);
	case 22:
		left_caller = 0u;
		stage_7_over();
		return left_caller;
	case 24:
		left_caller = 0u;
		return stage_7_exit_4p(left_caller);
	case 26:
		left_caller = 0u;
		return stage_7_closing_scene_4p(controls_port, left_caller);
	case 28:
		left_caller = 0u;
		return stage_7_end_phase_4p(controls_port, left_caller);
	case 30:
		left_caller = 0u;
		stage_8_setup_4p();
		return left_caller;
	case 32:
		left_caller = 0u;
		stage_8_title(controls_port);
		return left_caller;
	case 34:
		left_caller = 0u;
		stage_8_entrance(controls_port);
		return left_caller;
	case 36:
		left_caller = 0u;
		return stage_8_begin_4p(controls_port, left_caller);
	case 38:
		left_caller = 0u;
		stage_8_opening_4p();
		return left_caller;
	case 40:
		left_caller = 0u;
		return stage_8_play_4p(left_caller);
	case 42:
		left_caller = 0u;
		return stage_8_first_part_exit_4p(left_caller);
	case 44:
		left_caller = 0u;
		return stage_8_story_4p(controls_port, left_caller);
	case 46:
		left_caller = 0u;
		return stage_8_robot_entrance_4p(left_caller);
	case 48:
		left_caller = 0u;
		return stage_8_final_fight_4p(left_caller);
	case 50:
		left_caller = 0u;
		stage_8_over();
		return left_caller;
	case 52:
		left_caller = 0u;
		return stage_8_exit_4p(left_caller);
	case 54:
		left_caller = 0u;
		return stage_8_closing_scene_4p(left_caller);
	case 56:
		left_caller = 0u;
		return stage_8_objects_wait_4p(left_caller);
	case 58:
		left_caller = 0u;
		return stage_8_end_phase_4p(controls_port, left_caller);
	case 60:
		left_caller = 0u;
		ending_setup_4p();
		return left_caller;
	case 62:
		left_caller = 0u;
		ending_run_4p(controls_port);
		return left_caller;
	case 64:
		left_caller = 0u;
		ending_end();
		return left_caller;
	case 66:
		left_caller = 0u;
		game_over_start();
		return left_caller;
	case 68:
		left_caller = 0u;
		game_over_show();
		return left_caller;
	case 70:
		left_caller = 0u;
		game_over_wait();
		return left_caller;
	case 72:
		left_caller = 0u;
		name_entry_start_4p(controls_port);
		return left_caller;
	case 74:
		left_caller = 0u;
		name_entry_run_4p();
		return left_caller;
	case 76:
		left_caller = 0u;
		name_entry_end_4p();
		return left_caller;
	case -90:
		left_caller = 0u;
		stage_2_after_boss_4p();
		return left_caller;
	case -88:
		left_caller = 0u;
		stage_2_closing_scene_4p();
		return left_caller;
	case -86:
		left_caller = 0u;
		stage_2_end_phase_4p(controls_port);
		return left_caller;
	case -84:
		left_caller = 0u;
		stage_3_forest_setup_4p();
		return left_caller;
	case -82:
		left_caller = 0u;
		stage_3_forest_title(controls_port);
		return left_caller;
	case -80:
		left_caller = 0u;
		return stage_3_forest_begin_4p(controls_port, left_caller);
	case -78:
		left_caller = 0u;
		stage_3_forest_opening();
		return left_caller;
	case -76:
		left_caller = 0u;
		return stage_3_forest_play_4p(left_caller);
	case -74:
		left_caller = 0u;
		return stage_3_forest_cleared_4p(left_caller);
	case -72:
		left_caller = 0u;
		stage_3_forest_over_4p();
		return left_caller;
	case -70:
		left_caller = 0u;
		return stage_3_forest_exit_4p(left_caller);
	case -68:
		return stage_3_forest_end_phase_4p();
	case -66:
		left_caller = 0u;
		stage_3_cemetery_setup_4p();
		return left_caller;
	case -64:
		left_caller = 0u;
		return stage_3_cemetery_begin_4p(controls_port, left_caller);
	case -62:
		left_caller = 0u;
		stage_3_cemetery_opening();
		return left_caller;
	case -60:
		left_caller = 0u;
		return stage_3_cemetery_play_4p(left_caller);
	case -58:
		left_caller = 0u;
		stage_3_cemetery_over();
		return left_caller;
	case -56:
		left_caller = 0u;
		return stage_3_cemetery_exit_4p(left_caller);
	case -54:
		left_caller = 0u;
		return stage_3_cemetery_end_phase_4p(controls_port, left_caller);
	case -52:
		left_caller = 0u;
		stage_4_setup_4p();
		return left_caller;
	case -50:
		left_caller = 0u;
		stage_4_title(controls_port);
		return left_caller;
	case -48:
		left_caller = 0u;
		return stage_4_begin_4p(controls_port, left_caller);
	case -46:
		left_caller = 0u;
		stage_4_opening();
		return left_caller;
	case -44:
		left_caller = 0u;
		return stage_4_play_4p(left_caller);
	case -42:
		left_caller = 0u;
		stage_4_over();
		return left_caller;
	case -40:
		left_caller = 0u;
		return stage_4_exit_4p(left_caller);
	case -38:
		left_caller = 0u;
		return stage_4_end_phase_4p(left_caller);
	case -36:
		left_caller = 0u;
		stage_5_setup_4p();
		return left_caller;
	case -34:
		left_caller = 0u;
		stage_5_title(controls_port);
		return left_caller;
	case -32:
		left_caller = 0u;
		return stage_5_begin_4p(controls_port, left_caller);
	case -30:
		left_caller = 0u;
		stage_5_opening();
		return left_caller;
	case -28:
		left_caller = 0u;
		return stage_5_play_4p(left_caller);
	case -26:
		left_caller = 0u;
		stage_5_over();
		return left_caller;
	case -24:
		left_caller = 0u;
		return stage_5_exit_4p(left_caller);
	case -22:
		left_caller = 0u;
		stage_5_closing_scene_4p(controls_port);
		return left_caller;
	case -20:
		left_caller = 0u;
		stage_5_end_phase_4p(controls_port);
		return left_caller;
	case -18:
		left_caller = 0u;
		stage_6_setup_4p();
		return left_caller;
	case -16:
		left_caller = 0u;
		stage_6_title(controls_port);
		return left_caller;
	case -14:
		left_caller = 0u;
		return stage_6_begin_4p(controls_port, left_caller);
	case -12:
		left_caller = 0u;
		stage_6_opening();
		return left_caller;
	case -10:
		left_caller = 0u;
		return stage_6_play_4p(left_caller);
	case -8:
		left_caller = 0u;
		stage_6_over();
		return left_caller;
	case -6:
		left_caller = 0u;
		return stage_6_exit_4p(left_caller);
	case -4:
		left_caller = 0u;
		stage_6_closing_scene_4p(controls_port);
		return left_caller;
	case -2:
		left_caller = 0u;
		stage_6_end_phase_4p(controls_port);
		return left_caller;
	}
	unreachable();
}

/* Step 12, bonus stage 2, by step_phase, the gauges hidden */
uint32_t step_bonus_2_2p(uint16_t controls_port)
{
	uint32_t left_caller = 0;

	gauges_shown = 0u;
	switch ((int8_t)(uint8_t)((uint32_t)step_phase << 1))
	{
	case 0:
		left_caller = 0u;
		bonus_2_setup();
		return left_caller;
	case 2:
		left_caller = 0u;
		bonus_2_draw();
		return left_caller;
	case 4:
		left_caller = 0u;
		bonus_2_intro_phase_2p();
		return left_caller;
	case 6:
		left_caller = 0u;
		bonus_2_run_2p();
		return left_caller;
	case 8:
		left_caller = 0u;
		bonus_2_wait();
		return left_caller;
	case 10:
		left_caller = 0u;
		bonus_2_end_phase(controls_port);
		return left_caller;
	case 12:
		left_caller = 0u;
		stage_7_setup_2p();
		return left_caller;
	case 14:
		left_caller = 0u;
		stage_7_title(controls_port);
		return left_caller;
	case 16:
		left_caller = 0u;
		return stage_7_begin_2p(controls_port, left_caller);
	case 18:
		left_caller = 0u;
		stage_7_opening();
		return left_caller;
	case 20:
		left_caller = 0u;
		return stage_7_play_4p(left_caller);
	case 22:
		left_caller = 0u;
		stage_7_over();
		return left_caller;
	case 24:
		left_caller = 0u;
		return stage_7_exit_4p(left_caller);
	case 26:
		left_caller = 0u;
		return stage_7_closing_scene_2p(controls_port, left_caller);
	case 28:
		left_caller = 0u;
		return stage_7_end_phase_4p(controls_port, left_caller);
	case 30:
		left_caller = 0u;
		stage_8_setup_2p();
		return left_caller;
	case 32:
		left_caller = 0u;
		stage_8_title(controls_port);
		return left_caller;
	case 34:
		left_caller = 0u;
		stage_8_entrance(controls_port);
		return left_caller;
	case 36:
		left_caller = 0u;
		return stage_8_begin_2p(controls_port, left_caller);
	case 38:
		left_caller = 0u;
		stage_8_opening_2p();
		return left_caller;
	case 40:
		left_caller = 0u;
		return stage_8_play_4p(left_caller);
	case 42:
		left_caller = 0u;
		return stage_8_first_part_exit_4p(left_caller);
	case 44:
		left_caller = 0u;
		return stage_8_story_2p(controls_port, left_caller);
	case 46:
		left_caller = 0u;
		return stage_8_robot_entrance_2p(left_caller);
	case 48:
		left_caller = 0u;
		return stage_8_final_fight_4p(left_caller);
	case 50:
		left_caller = 0u;
		stage_8_over();
		return left_caller;
	case 52:
		left_caller = 0u;
		return stage_8_exit_4p(left_caller);
	case 54:
		left_caller = 0u;
		return stage_8_closing_scene_2p(left_caller);
	case 56:
		left_caller = 0u;
		return stage_8_objects_wait_4p(left_caller);
	case 58:
		left_caller = 0u;
		return stage_8_end_phase_4p(controls_port, left_caller);
	case 60:
		left_caller = 0u;
		ending_setup_4p();
		return left_caller;
	case 62:
		left_caller = 0u;
		ending_run_4p(controls_port);
		return left_caller;
	case 64:
		left_caller = 0u;
		ending_end();
		return left_caller;
	case 66:
		left_caller = 0u;
		game_over_start();
		return left_caller;
	case 68:
		left_caller = 0u;
		game_over_show();
		return left_caller;
	case 70:
		left_caller = 0u;
		game_over_wait();
		return left_caller;
	case 72:
		left_caller = 0u;
		name_entry_start_4p(controls_port);
		return left_caller;
	case 74:
		left_caller = 0u;
		name_entry_run_4p();
		return left_caller;
	case 76:
		left_caller = 0u;
		name_entry_end_4p();
		return left_caller;
	case -128:
		left_caller = 0u;
		story_1_run_2p(controls_port);
		return left_caller;
	case -126:
		left_caller = 0u;
		stage_1_setup_2p();
		return left_caller;
	case -124:
		left_caller = 0u;
		stage_1_title(controls_port);
		return left_caller;
	case -122:
		left_caller = 0u;
		return stage_1_begin_4p(controls_port, left_caller);
	case -120:
		left_caller = 0u;
		stage_1_opening();
		return left_caller;
	case -118:
		left_caller = 0u;
		return stage_1_play_4p(left_caller);
	case -116:
		left_caller = 0u;
		stage_1_over();
		return left_caller;
	case -114:
		left_caller = 0u;
		return stage_1_exit_4p(left_caller);
	case -112:
		left_caller = 0u;
		return stage_1_end_phase_2p(controls_port, left_caller);
	case -110:
		left_caller = 0u;
		bonus_1_setup();
		return left_caller;
	case -108:
		left_caller = 0u;
		bonus_1_draw();
		return left_caller;
	case -106:
		left_caller = 0u;
		bonus_1_intro_phase_2p();
		return left_caller;
	case -104:
		left_caller = 0u;
		bonus_1_run_2p();
		return left_caller;
	case -102:
		left_caller = 0u;
		bonus_1_end_phase();
		return left_caller;
	case -100:
		left_caller = 0u;
		stage_2_setup_2p();
		return left_caller;
	case -98:
		left_caller = 0u;
		stage_2_title(controls_port);
		return left_caller;
	case -96:
		left_caller = 0u;
		return stage_2_begin_2p(controls_port, left_caller);
	case -94:
		left_caller = 0u;
		stage_2_opening();
		return left_caller;
	case -92:
		left_caller = 0u;
		return stage_2_play_4p(left_caller);
	case -90:
		left_caller = 0u;
		stage_2_after_boss_4p();
		return left_caller;
	case -88:
		left_caller = 0u;
		stage_2_closing_scene_2p();
		return left_caller;
	case -86:
		left_caller = 0u;
		stage_2_end_phase_4p(controls_port);
		return left_caller;
	case -84:
		left_caller = 0u;
		stage_3_forest_setup_2p();
		return left_caller;
	case -82:
		left_caller = 0u;
		stage_3_forest_title(controls_port);
		return left_caller;
	case -80:
		left_caller = 0u;
		return stage_3_forest_begin_2p(controls_port, left_caller);
	case -78:
		left_caller = 0u;
		stage_3_forest_opening();
		return left_caller;
	case -76:
		left_caller = 0u;
		return stage_3_forest_play_4p(left_caller);
	case -74:
		left_caller = 0u;
		return stage_3_forest_cleared_2p(left_caller);
	case -72:
		left_caller = 0u;
		stage_3_forest_over_2p();
		return left_caller;
	case -70:
		left_caller = 0u;
		return stage_3_forest_exit_2p(left_caller);
	case -68:
		return stage_3_forest_end_phase_2p();
	case -66:
		left_caller = 0u;
		stage_3_cemetery_setup_2p();
		return left_caller;
	case -64:
		left_caller = 0u;
		return stage_3_cemetery_begin_4p(controls_port, left_caller);
	case -62:
		left_caller = 0u;
		stage_3_cemetery_opening();
		return left_caller;
	case -60:
		left_caller = 0u;
		return stage_3_cemetery_play_4p(left_caller);
	case -58:
		left_caller = 0u;
		stage_3_cemetery_over();
		return left_caller;
	case -56:
		left_caller = 0u;
		return stage_3_cemetery_exit_4p(left_caller);
	case -54:
		left_caller = 0u;
		return stage_3_cemetery_end_phase_2p(controls_port, left_caller);
	case -52:
		left_caller = 0u;
		stage_4_setup_2p();
		return left_caller;
	case -50:
		left_caller = 0u;
		stage_4_title(controls_port);
		return left_caller;
	case -48:
		left_caller = 0u;
		return stage_4_begin_2p(controls_port, left_caller);
	case -46:
		left_caller = 0u;
		stage_4_opening();
		return left_caller;
	case -44:
		left_caller = 0u;
		return stage_4_play_4p(left_caller);
	case -42:
		left_caller = 0u;
		stage_4_over();
		return left_caller;
	case -40:
		left_caller = 0u;
		return stage_4_exit_4p(left_caller);
	case -38:
		left_caller = 0u;
		return stage_4_end_phase_2p(left_caller);
	case -36:
		left_caller = 0u;
		stage_5_setup_2p();
		return left_caller;
	case -34:
		left_caller = 0u;
		stage_5_title(controls_port);
		return left_caller;
	case -32:
		left_caller = 0u;
		return stage_5_begin_2p(controls_port, left_caller);
	case -30:
		left_caller = 0u;
		stage_5_opening();
		return left_caller;
	case -28:
		left_caller = 0u;
		return stage_5_play_4p(left_caller);
	case -26:
		left_caller = 0u;
		stage_5_over();
		return left_caller;
	case -24:
		left_caller = 0u;
		return stage_5_exit_2p(left_caller);
	case -22:
		left_caller = 0u;
		stage_5_closing_scene_2p(controls_port);
		return left_caller;
	case -20:
		left_caller = 0u;
		stage_5_end_phase_4p(controls_port);
		return left_caller;
	case -18:
		left_caller = 0u;
		stage_6_setup_2p();
		return left_caller;
	case -16:
		left_caller = 0u;
		stage_6_title(controls_port);
		return left_caller;
	case -14:
		left_caller = 0u;
		return stage_6_begin_2p(controls_port, left_caller);
	case -12:
		left_caller = 0u;
		stage_6_opening();
		return left_caller;
	case -10:
		left_caller = 0u;
		return stage_6_play_4p(left_caller);
	case -8:
		left_caller = 0u;
		stage_6_over();
		return left_caller;
	case -6:
		left_caller = 0u;
		return stage_6_exit_4p(left_caller);
	case -4:
		left_caller = 0u;
		stage_6_closing_scene_2p(controls_port);
		return left_caller;
	case -2:
		left_caller = 0u;
		stage_6_end_phase_4p(controls_port);
		return left_caller;
	}
	unreachable();
}

/* Step 12, bonus stage 2, by step_phase, the gauges hidden */
void step_bonus_2_2pj(uint16_t controls_port)
{
	gauges_shown = 0u;
	switch ((int8_t)(uint8_t)((uint32_t)step_phase << 1))
	{
	case 0:
		bonus_2_setup();
		return;
	case 2:
		bonus_2_draw();
		return;
	case 4:
		bonus_2_intro_phase_2pj();
		return;
	case 6:
		bonus_2_run_2p();
		return;
	case 8:
		bonus_2_wait();
		return;
	case 10:
		bonus_2_end_phase(controls_port);
		return;
	case 12:
		stage_7_setup_2p();
		return;
	case 14:
		stage_7_title(controls_port);
		return;
	case 16:
		stage_7_begin_2pj(controls_port);
		return;
	case 18:
		stage_7_opening();
		return;
	case 20:
		stage_7_play_2pj();
		return;
	case 22:
		stage_7_over();
		return;
	case 24:
		stage_7_exit_2pj();
		return;
	case 26:
		stage_7_closing_scene_2pj(controls_port);
		return;
	case 28:
		stage_7_end_phase_2pj(controls_port);
		return;
	case 30:
		stage_8_setup_2p();
		return;
	case 32:
		stage_8_title(controls_port);
		return;
	case 34:
		stage_8_entrance(controls_port);
		return;
	case 36:
		stage_8_begin_2pj(controls_port);
		return;
	case 38:
		stage_8_opening_2p();
		return;
	case 40:
		stage_8_play_2pj();
		return;
	case 42:
		stage_8_first_part_exit_2pj();
		return;
	case 44:
		stage_8_story_2pj(controls_port);
		return;
	case 46:
		stage_8_robot_entrance_2pj();
		return;
	case 48:
		stage_8_final_fight_2pj();
		return;
	case 50:
		stage_8_over();
		return;
	case 52:
		stage_8_exit_2pj();
		return;
	case 54:
		stage_8_closing_scene_2pj();
		return;
	case 56:
		stage_8_objects_wait_2pj();
		return;
	case 58:
		stage_8_end_phase_2pj(controls_port);
		return;
	case 60:
		ending_setup_2pj();
		return;
	case 62:
		ending_run_2pj(controls_port);
		return;
	case 64:
		game_over_start();
		return;
	case 66:
		game_over_show();
		return;
	case 68:
		game_over_wait();
		return;
	case 70:
		name_entry_start_2pj(controls_port);
		return;
	case 72:
		sub_07B035();
		return;
	case 74:
		name_entry_end_2pj();
		return;
	case -128:
		stage_1_setup_2p();
		return;
	case -126:
		stage_1_title(controls_port);
		return;
	case -124:
		stage_1_begin_2pj(controls_port);
		return;
	case -122:
		stage_1_opening();
		return;
	case -120:
		stage_1_play_2pj();
		return;
	case -118:
		stage_1_over();
		return;
	case -116:
		stage_1_exit_2pj();
		return;
	case -114:
		stage_1_end_phase_2pj(controls_port);
		return;
	case -112:
		bonus_1_setup();
		return;
	case -110:
		bonus_1_draw();
		return;
	case -108:
		bonus_1_intro_phase_2pj();
		return;
	case -106:
		bonus_1_run_2p();
		return;
	case -104:
		bonus_1_end_phase();
		return;
	case -102:
		stage_2_setup_2p();
		return;
	case -100:
		stage_2_title(controls_port);
		return;
	case -98:
		stage_2_begin_2pj(controls_port);
		return;
	case -96:
		stage_2_opening();
		return;
	case -94:
		stage_2_play_2pj();
		return;
	case -92:
		stage_2_after_boss_2pj();
		return;
	case -90:
		stage_2_closing_scene_2p();
		return;
	case -88:
		stage_2_end_phase_2pj(controls_port);
		return;
	case -86:
		stage_3_forest_setup_2p();
		return;
	case -84:
		stage_3_forest_title(controls_port);
		return;
	case -82:
		stage_3_forest_begin_2pj(controls_port);
		return;
	case -80:
		stage_3_forest_opening();
		return;
	case -78:
		stage_3_forest_play_2pj();
		return;
	case -76:
		stage_3_forest_cleared_2pj();
		return;
	case -74:
		stage_3_forest_over_2p();
		return;
	case -72:
		stage_3_forest_exit_2pj();
		return;
	case -70:
		stage_3_forest_end_phase_2pj();
		return;
	case -68:
		stage_3_cemetery_setup_2p();
		return;
	case -66:
		stage_3_cemetery_begin_2pj(controls_port);
		return;
	case -64:
		stage_3_cemetery_opening();
		return;
	case -62:
		stage_3_cemetery_play_2pj();
		return;
	case -60:
		stage_3_cemetery_over();
		return;
	case -58:
		stage_3_cemetery_exit_2pj();
		return;
	case -56:
		stage_3_cemetery_end_phase_2pj(controls_port);
		return;
	case -54:
		stage_4_setup_2p();
		return;
	case -52:
		stage_4_title(controls_port);
		return;
	case -50:
		stage_4_begin_2pj(controls_port);
		return;
	case -48:
		stage_4_opening();
		return;
	case -46:
		stage_4_play_2pj();
		return;
	case -44:
		stage_4_over();
		return;
	case -42:
		stage_4_exit_2pj();
		return;
	case -40:
		stage_4_end_phase_2pj();
		return;
	case -38:
		stage_5_setup_2p();
		return;
	case -36:
		stage_5_title(controls_port);
		return;
	case -34:
		stage_5_begin_2pj(controls_port);
		return;
	case -32:
		stage_5_opening();
		return;
	case -30:
		stage_5_play_2pj();
		return;
	case -28:
		stage_5_over();
		return;
	case -26:
		stage_5_exit_2pj();
		return;
	case -24:
		stage_5_closing_scene_2p(controls_port);
		return;
	case -22:
		stage_5_end_phase_2pj(controls_port);
		return;
	case -20:
		stage_6_setup_2p();
		return;
	case -18:
		stage_6_title(controls_port);
		return;
	case -16:
		stage_6_begin_2pj(controls_port);
		return;
	case -14:
		stage_6_opening();
		return;
	case -12:
		stage_6_play_2pj();
		return;
	case -10:
		stage_6_over();
		return;
	case -8:
		stage_6_exit_2pj();
		return;
	case -6:
		stage_6_closing_scene_2pj();
		return;
	case -4:
		sub_07A998(controls_port);
		return;
	case -2:
		stage_6_end_phase_2pj(controls_port);
		return;
	}
}

/* Bonus stage 2's setup: the sprites, the scene's variables, the palettes, the scroll and the step's
   scene, the tile layers' clear queued */
void bonus_2_setup(void)
{
	uint16_t job = 0, request = 0, scroll_x = 0, scroll_y = 0, u = 0;
	uint8_t discarded_read = 0;

	discarded_read = io_read8(tile_chip_scroll_control);
	io_write8(tile_chip_scroll_control, 0u);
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
	set_step_scene();
	step_phase++;
}

/* Once the layers are clear: map scene 8B on both layers and scene_timer set to 384 frames */
void bonus_2_draw(void)
{
	uint16_t ignored16 = 0, ignored16_2 = 0, layer_and_columns = 0;

	if (layer_clear_pending != 0u)
		return;
	map_scene = 0x8Bu;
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

/* A frame of bonus stage 2's instructions (bank 10); when scene_timer runs out or a button skips them,
   the objects are cleared and the bonus stage's area 1 is drawn */
void bonus_2_intro_phase_4p(void)
{
	uint32_t skipped = 0;
	uint8_t b = 0;
	uint16_t command = 0, ignored16 = 0, ignored16_2 = 0, layer_and_columns = 0, scroll_x = 0, scroll_y = 0, wait = 0;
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
			bonus_2_intro_4p();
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
	command = 0u;
	queue_sound_always_4p(command);
	step_phase++;
}

/* A frame of bonus stage 2's instructions (bank 10); when scene_timer runs out or a button skips them,
   the objects are cleared and the bonus stage's area 1 is drawn */
void bonus_2_intro_phase_2p(void)
{
	uint32_t skipped = 0;
	uint8_t b = 0;
	uint16_t command = 0, ignored16 = 0, ignored16_2 = 0, layer_and_columns = 0, scroll_x = 0, scroll_y = 0, wait = 0;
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
			bonus_2_intro_2p();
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
	command = 0u;
	queue_sound_always_4p(command);
	step_phase++;
}

/* A frame of bonus stage 2's instructions (bank 10); when scene_timer runs out or a button skips them,
   the objects are cleared and the bonus stage's area 1 is drawn */
void bonus_2_intro_phase_2pj(void)
{
	uint32_t zero = 0, negative = 0, overflow = 0, skipped = 0;
	uint8_t b = 0;
	uint16_t command = 0, ignored16 = 0, ignored16_2 = 0, layer_and_columns = 0, scroll_x = 0, scroll_y = 0, wait = 0;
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
			bonus_2_intro_2p();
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
	command = 0u;
	queue_sound_always_2pj(command, &zero, &negative, &overflow, &skipped);
	step_phase++;
}

/* A frame of bonus stage 2's game, run by bank 10 */
void bonus_2_run_4p(void)
{
	window_bank = 0x10u;
	set_lines(window_bank);
	bonus_2_contest_4p();
	update_players_4p();
}

/* A frame of bonus stage 2's game, run by bank 10 */
void bonus_2_run_2p(void)
{
	window_bank = 0x10u;
	set_lines(window_bank);
	bonus_2_contest_2p();
	request_absent_player_palettes();
}

/* Waits 64 frames after bonus stage 2's game, then notes stage_players */
void bonus_2_wait(void)
{
	step_timer = (step_timer & 0xFFu) | (((uint8_t)(step_timer >> 8u) + 1u & 0xFFu) << 8u);
	if ((uint8_t)(step_timer >> 8u) == 0x40u)
	{
		players_present = players_playing;
		step_timer &= 0xFFu;
		step_phase++;
	}
}

/* Bonus stage 2's end (bank 12), which a button skips after C0 frames; then the next step */
void bonus_2_end_phase(uint16_t controls_port)
{
	uint32_t skipped = 0;
	uint8_t b = 0;
	uint16_t ignored16 = 0, wait = 0;

	wait = 0xC000u | b;
	check_skip(wait, &ignored16, &skipped);
	if (skipped)
	{
		game_step++;
		step_phase = 0u;
		step_subphase = 0u;
		step_countdown = 0u;
	}
	else
	{
		scene_running = 1u;
		window_bank = 0x12u;
		set_lines(window_bank);
		post_bonus_2_scene(controls_port);
		if (scene_running == 0u)
		{
			game_step++;
			step_phase = 0u;
			step_subphase = 0u;
			step_countdown = 0u;
			return;
		}
	}
}
