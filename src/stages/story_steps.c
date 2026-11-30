/**
 *    Name:        stages/story_steps.c
 *    Description: the story steps
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-11-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Step 1, the first story (Smithers takes the diamond and Maggie), by step_phase, the gauges hidden */
uint32_t step_story_1_4p(uint16_t controls_port)
{
	uint32_t left_caller = 0;

	for (;;)
	{
		gauges_shown = 0u;
		switch ((int8_t)(uint8_t)((uint32_t)step_phase << 1))
		{
		case 0:
			left_caller = 0u;
			story_1_start();
			return left_caller;
		case 2:
			left_caller = 0u;
			story_1_wait_layers();
			return left_caller;
		case 4:
			left_caller = 0u;
			story_1_run_4p(controls_port);
			return left_caller;
		case 6:
			left_caller = 0u;
			stage_1_setup_4p();
			return left_caller;
		case 8:
			left_caller = 0u;
			stage_1_title(controls_port);
			return left_caller;
		case 10:
			left_caller = 0u;
			return stage_1_begin_4p(controls_port, left_caller);
		case 12:
			left_caller = 0u;
			stage_1_opening();
			return left_caller;
		case 14:
			left_caller = 0u;
			return stage_1_play_4p(left_caller);
		case 16:
			left_caller = 0u;
			stage_1_over();
			return left_caller;
		case 18:
			left_caller = 0u;
			return stage_1_exit_4p(left_caller);
		case 20:
			left_caller = 0u;
			return stage_1_end_phase_4p(controls_port, left_caller);
		case 22:
			left_caller = 0u;
			bonus_1_setup();
			return left_caller;
		case 24:
			left_caller = 0u;
			bonus_1_draw();
			return left_caller;
		case 26:
			left_caller = 0u;
			bonus_1_intro_phase_4p();
			return left_caller;
		case 28:
			left_caller = 0u;
			bonus_1_run_4p();
			return left_caller;
		case 30:
			left_caller = 0u;
			bonus_1_end_phase();
			return left_caller;
		case 32:
			left_caller = 0u;
			stage_2_setup_4p();
			return left_caller;
		case 34:
			left_caller = 0u;
			stage_2_title(controls_port);
			return left_caller;
		case 36:
			left_caller = 0u;
			return stage_2_begin_4p(controls_port, left_caller);
		case 38:
			left_caller = 0u;
			stage_2_opening();
			return left_caller;
		case 40:
			left_caller = 0u;
			return stage_2_play_4p(left_caller);
		case 42:
			left_caller = 0u;
			stage_2_after_boss_4p();
			return left_caller;
		case 44:
			left_caller = 0u;
			stage_2_closing_scene_4p();
			return left_caller;
		case 46:
			left_caller = 0u;
			stage_2_end_phase_4p(controls_port);
			return left_caller;
		case 48:
			left_caller = 0u;
			stage_3_forest_setup_4p();
			return left_caller;
		case 50:
			left_caller = 0u;
			stage_3_forest_title(controls_port);
			return left_caller;
		case 52:
			left_caller = 0u;
			return stage_3_forest_begin_4p(controls_port, left_caller);
		case 54:
			left_caller = 0u;
			stage_3_forest_opening();
			return left_caller;
		case 56:
			left_caller = 0u;
			return stage_3_forest_play_4p(left_caller);
		case 58:
			left_caller = 0u;
			return stage_3_forest_cleared_4p(left_caller);
		case 60:
			left_caller = 0u;
			stage_3_forest_over_4p();
			return left_caller;
		case 62:
			left_caller = 0u;
			return stage_3_forest_exit_4p(left_caller);
		case 64:
			return stage_3_forest_end_phase_4p();
		case 66:
			left_caller = 0u;
			stage_3_cemetery_setup_4p();
			return left_caller;
		case 68:
			left_caller = 0u;
			return stage_3_cemetery_begin_4p(controls_port, left_caller);
		case 70:
			left_caller = 0u;
			stage_3_cemetery_opening();
			return left_caller;
		case 72:
			left_caller = 0u;
			return stage_3_cemetery_play_4p(left_caller);
		case 74:
			left_caller = 0u;
			stage_3_cemetery_over();
			return left_caller;
		case 76:
			left_caller = 0u;
			return stage_3_cemetery_exit_4p(left_caller);
		case 78:
			left_caller = 0u;
			return stage_3_cemetery_end_phase_4p(controls_port, left_caller);
		case 80:
			left_caller = 0u;
			stage_4_setup_4p();
			return left_caller;
		case 82:
			left_caller = 0u;
			stage_4_title(controls_port);
			return left_caller;
		case 84:
			left_caller = 0u;
			return stage_4_begin_4p(controls_port, left_caller);
		case 86:
			left_caller = 0u;
			stage_4_opening();
			return left_caller;
		case 88:
			left_caller = 0u;
			return stage_4_play_4p(left_caller);
		case 90:
			left_caller = 0u;
			stage_4_over();
			return left_caller;
		case 92:
			left_caller = 0u;
			return stage_4_exit_4p(left_caller);
		case 94:
			left_caller = 0u;
			return stage_4_end_phase_4p(left_caller);
		case 96:
			left_caller = 0u;
			stage_5_setup_4p();
			return left_caller;
		case 98:
			left_caller = 0u;
			stage_5_title(controls_port);
			return left_caller;
		case 100:
			left_caller = 0u;
			return stage_5_begin_4p(controls_port, left_caller);
		case 102:
			left_caller = 0u;
			stage_5_opening();
			return left_caller;
		case 104:
			left_caller = 0u;
			return stage_5_play_4p(left_caller);
		case 106:
			left_caller = 0u;
			stage_5_over();
			return left_caller;
		case 108:
			left_caller = 0u;
			return stage_5_exit_4p(left_caller);
		case 110:
			left_caller = 0u;
			stage_5_closing_scene_4p(controls_port);
			return left_caller;
		case 112:
			left_caller = 0u;
			stage_5_end_phase_4p(controls_port);
			return left_caller;
		case 114:
			left_caller = 0u;
			stage_6_setup_4p();
			return left_caller;
		case 116:
			left_caller = 0u;
			stage_6_title(controls_port);
			return left_caller;
		case 118:
			left_caller = 0u;
			return stage_6_begin_4p(controls_port, left_caller);
		case 120:
			left_caller = 0u;
			stage_6_opening();
			return left_caller;
		case 122:
			left_caller = 0u;
			return stage_6_play_4p(left_caller);
		case 124:
			left_caller = 0u;
			stage_6_over();
			return left_caller;
		case 126:
			break;
		case -54:
			return game_start_phase_4p(controls_port);
		case -52:
			return game_run_step_4p(controls_port);
		case -50:
			left_caller = 0u;
			game_continue_phase_4p();
			return left_caller;
		case -48:
			left_caller = 0u;
			return game_over_phase_4p(controls_port, left_caller);
		case -46:
			left_caller = 0u;
			return name_entry_phase_4p(controls_port, left_caller);
		case -44:
			left_caller = 0u;
			game_start_clear_4p();
			return left_caller;
		case -42:
			left_caller = 0u;
			game_start_palettes(controls_port);
			return left_caller;
		case -40:
			return step_portraits_4p(controls_port);
		case -38:
			continue;
		case -36:
			return step_stage_1_4p(controls_port);
		case -34:
			return step_bonus_1_4p(controls_port);
		case -32:
			return step_stage_2_4p(controls_port);
		case -30:
			left_caller = 0u;
			step_story_2();
			return left_caller;
		case -28:
			return step_stage_3_forest_4p(controls_port);
		case -26:
			return step_stage_3_cemetery_4p(controls_port);
		case -24:
			return step_stage_4_4p(controls_port);
		case -22:
			return step_stage_5_4p(controls_port);
		case -20:
			left_caller = 0u;
			step_story_3();
			return left_caller;
		case -18:
			return step_stage_6_4p(controls_port);
		case -16:
			return step_bonus_2_4p(controls_port);
		case -14:
			return step_stage_7_4p(controls_port);
		case -12:
			left_caller = 0u;
			step_story_4();
			return left_caller;
		case -10:
			return step_stage_8_4p(controls_port);
		case -8:
			return step_ending_4p(controls_port);
		case -6:
			left_caller = 0u;
			portraits_start_4p(controls_port);
			return left_caller;
		case -4:
			left_caller = 0u;
			portraits_run_4p(controls_port);
			return left_caller;
		case -2:
			left_caller = 0u;
			portraits_wait_4p(controls_port);
			return left_caller;
		}
		break;
	}
	left_caller = 0u;
	return stage_6_exit_4p(left_caller);
}

/* Step 1, the first story (Smithers takes the diamond and Maggie), by step_phase, the gauges hidden */
uint32_t step_story_1_2p(uint16_t controls_port)
{
	uint32_t left_caller = 0;

	gauges_shown = 0u;
	switch ((int8_t)(uint8_t)((uint32_t)step_phase << 1))
	{
	case 0:
		left_caller = 0u;
		story_1_start();
		return left_caller;
	case 2:
		left_caller = 0u;
		story_1_wait_layers();
		return left_caller;
	case 4:
		left_caller = 0u;
		story_1_run_2p(controls_port);
		return left_caller;
	case 6:
		left_caller = 0u;
		stage_1_setup_2p();
		return left_caller;
	case 8:
		left_caller = 0u;
		stage_1_title(controls_port);
		return left_caller;
	case 10:
		left_caller = 0u;
		return stage_1_begin_4p(controls_port, left_caller);
	case 12:
		left_caller = 0u;
		stage_1_opening();
		return left_caller;
	case 14:
		left_caller = 0u;
		return stage_1_play_4p(left_caller);
	case 16:
		left_caller = 0u;
		stage_1_over();
		return left_caller;
	case 18:
		left_caller = 0u;
		return stage_1_exit_4p(left_caller);
	case 20:
		left_caller = 0u;
		return stage_1_end_phase_2p(controls_port, left_caller);
	case 22:
		left_caller = 0u;
		bonus_1_setup();
		return left_caller;
	case 24:
		left_caller = 0u;
		bonus_1_draw();
		return left_caller;
	case 26:
		left_caller = 0u;
		bonus_1_intro_phase_2p();
		return left_caller;
	case 28:
		left_caller = 0u;
		bonus_1_run_2p();
		return left_caller;
	case 30:
		left_caller = 0u;
		bonus_1_end_phase();
		return left_caller;
	case 32:
		left_caller = 0u;
		stage_2_setup_2p();
		return left_caller;
	case 34:
		left_caller = 0u;
		stage_2_title(controls_port);
		return left_caller;
	case 36:
		left_caller = 0u;
		return stage_2_begin_2p(controls_port, left_caller);
	case 38:
		left_caller = 0u;
		stage_2_opening();
		return left_caller;
	case 40:
		left_caller = 0u;
		return stage_2_play_4p(left_caller);
	case 42:
		left_caller = 0u;
		stage_2_after_boss_4p();
		return left_caller;
	case 44:
		left_caller = 0u;
		stage_2_closing_scene_2p();
		return left_caller;
	case 46:
		left_caller = 0u;
		stage_2_end_phase_4p(controls_port);
		return left_caller;
	case 48:
		left_caller = 0u;
		stage_3_forest_setup_2p();
		return left_caller;
	case 50:
		left_caller = 0u;
		stage_3_forest_title(controls_port);
		return left_caller;
	case 52:
		left_caller = 0u;
		return stage_3_forest_begin_2p(controls_port, left_caller);
	case 54:
		left_caller = 0u;
		stage_3_forest_opening();
		return left_caller;
	case 56:
		left_caller = 0u;
		return stage_3_forest_play_4p(left_caller);
	case 58:
		left_caller = 0u;
		return stage_3_forest_cleared_2p(left_caller);
	case 60:
		left_caller = 0u;
		stage_3_forest_over_2p();
		return left_caller;
	case 62:
		left_caller = 0u;
		return stage_3_forest_exit_2p(left_caller);
	case 64:
		return stage_3_forest_end_phase_2p();
	case 66:
		left_caller = 0u;
		stage_3_cemetery_setup_2p();
		return left_caller;
	case 68:
		left_caller = 0u;
		return stage_3_cemetery_begin_4p(controls_port, left_caller);
	case 70:
		left_caller = 0u;
		stage_3_cemetery_opening();
		return left_caller;
	case 72:
		left_caller = 0u;
		return stage_3_cemetery_play_4p(left_caller);
	case 74:
		left_caller = 0u;
		stage_3_cemetery_over();
		return left_caller;
	case 76:
		left_caller = 0u;
		return stage_3_cemetery_exit_4p(left_caller);
	case 78:
		left_caller = 0u;
		return stage_3_cemetery_end_phase_2p(controls_port, left_caller);
	case 80:
		left_caller = 0u;
		stage_4_setup_2p();
		return left_caller;
	case 82:
		left_caller = 0u;
		stage_4_title(controls_port);
		return left_caller;
	case 84:
		left_caller = 0u;
		return stage_4_begin_2p(controls_port, left_caller);
	case 86:
		left_caller = 0u;
		stage_4_opening();
		return left_caller;
	case 88:
		left_caller = 0u;
		return stage_4_play_4p(left_caller);
	case 90:
		left_caller = 0u;
		stage_4_over();
		return left_caller;
	case 92:
		left_caller = 0u;
		return stage_4_exit_4p(left_caller);
	case 94:
		left_caller = 0u;
		return stage_4_end_phase_2p(left_caller);
	case 96:
		left_caller = 0u;
		stage_5_setup_2p();
		return left_caller;
	case 98:
		left_caller = 0u;
		stage_5_title(controls_port);
		return left_caller;
	case 100:
		left_caller = 0u;
		return stage_5_begin_2p(controls_port, left_caller);
	case 102:
		left_caller = 0u;
		stage_5_opening();
		return left_caller;
	case 104:
		left_caller = 0u;
		return stage_5_play_4p(left_caller);
	case 106:
		left_caller = 0u;
		stage_5_over();
		return left_caller;
	case 108:
		left_caller = 0u;
		return stage_5_exit_2p(left_caller);
	case 110:
		left_caller = 0u;
		stage_5_closing_scene_2p(controls_port);
		return left_caller;
	case 112:
		left_caller = 0u;
		stage_5_end_phase_4p(controls_port);
		return left_caller;
	case 114:
		left_caller = 0u;
		stage_6_setup_2p();
		return left_caller;
	case 116:
		left_caller = 0u;
		stage_6_title(controls_port);
		return left_caller;
	case 118:
		left_caller = 0u;
		return stage_6_begin_2p(controls_port, left_caller);
	case 120:
		left_caller = 0u;
		stage_6_opening();
		return left_caller;
	case 122:
		left_caller = 0u;
		return stage_6_play_4p(left_caller);
	case 124:
		left_caller = 0u;
		stage_6_over();
		return left_caller;
	case 126:
		left_caller = 0u;
		return stage_6_exit_4p(left_caller);
	case -18:
		return step_stage_6_2p(controls_port);
	case -16:
		return step_bonus_2_2p(controls_port);
	case -14:
		return step_stage_7_2p(controls_port);
	case -12:
		left_caller = 0u;
		step_story_4();
		return left_caller;
	case -10:
		return step_stage_8_2p(controls_port);
	case -8:
		return step_ending_4p(controls_port);
	case -6:
		left_caller = 0u;
		portraits_start_2p(controls_port);
		return left_caller;
	case -4:
		left_caller = 0u;
		portraits_run_2p(controls_port);
		return left_caller;
	case -2:
		left_caller = 0u;
		portraits_wait_2p(controls_port);
		return left_caller;
	}
	unreachable();
}

/* Step 1, the first story (Smithers takes the diamond and Maggie), by step_phase, the gauges hidden */
void step_story_1_2pj(uint16_t controls_port)
{
	for (;;)
	{
		gauges_shown = 0u;
		switch ((int8_t)(uint8_t)((uint32_t)step_phase << 1))
		{
		case 0:
			story_1_start();
			return;
		case 2:
			story_1_wait_layers();
			return;
		case 4:
			story_1_run_2p(controls_port);
			return;
		case 6:
			stage_1_setup_2p();
			return;
		case 8:
			stage_1_title(controls_port);
			return;
		case 10:
			stage_1_begin_2pj(controls_port);
			return;
		case 12:
			stage_1_opening();
			return;
		case 14:
			stage_1_play_2pj();
			return;
		case 16:
			stage_1_over();
			return;
		case 18:
			stage_1_exit_2pj();
			return;
		case 20:
			stage_1_end_phase_2pj(controls_port);
			return;
		case 22:
			bonus_1_setup();
			return;
		case 24:
			bonus_1_draw();
			return;
		case 26:
			bonus_1_intro_phase_2pj();
			return;
		case 28:
			bonus_1_run_2p();
			return;
		case 30:
			bonus_1_end_phase();
			return;
		case 32:
			stage_2_setup_2p();
			return;
		case 34:
			stage_2_title(controls_port);
			return;
		case 36:
			stage_2_begin_2pj(controls_port);
			return;
		case 38:
			stage_2_opening();
			return;
		case 40:
			stage_2_play_2pj();
			return;
		case 42:
			stage_2_after_boss_2pj();
			return;
		case 44:
			stage_2_closing_scene_2p();
			return;
		case 46:
			stage_2_end_phase_2pj(controls_port);
			return;
		case 48:
			stage_3_forest_setup_2p();
			return;
		case 50:
			stage_3_forest_title(controls_port);
			return;
		case 52:
			stage_3_forest_begin_2pj(controls_port);
			return;
		case 54:
			stage_3_forest_opening();
			return;
		case 56:
			stage_3_forest_play_2pj();
			return;
		case 58:
			stage_3_forest_cleared_2pj();
			return;
		case 60:
			stage_3_forest_over_2p();
			return;
		case 62:
			stage_3_forest_exit_2pj();
			return;
		case 64:
			stage_3_forest_end_phase_2pj();
			return;
		case 66:
			stage_3_cemetery_setup_2p();
			return;
		case 68:
			stage_3_cemetery_begin_2pj(controls_port);
			return;
		case 70:
			stage_3_cemetery_opening();
			return;
		case 72:
			stage_3_cemetery_play_2pj();
			return;
		case 74:
			stage_3_cemetery_over();
			return;
		case 76:
			stage_3_cemetery_exit_2pj();
			return;
		case 78:
			stage_3_cemetery_end_phase_2pj(controls_port);
			return;
		case 80:
			stage_4_setup_2p();
			return;
		case 82:
			stage_4_title(controls_port);
			return;
		case 84:
			stage_4_begin_2pj(controls_port);
			return;
		case 86:
			stage_4_opening();
			return;
		case 88:
			stage_4_play_2pj();
			return;
		case 90:
			stage_4_over();
			return;
		case 92:
			stage_4_exit_2pj();
			return;
		case 94:
			stage_4_end_phase_2pj();
			return;
		case 96:
			stage_5_setup_2p();
			return;
		case 98:
			stage_5_title(controls_port);
			return;
		case 100:
			stage_5_begin_2pj(controls_port);
			return;
		case 102:
			stage_5_opening();
			return;
		case 104:
			stage_5_play_2pj();
			return;
		case 106:
			stage_5_over();
			return;
		case 108:
			stage_5_exit_2pj();
			return;
		case 110:
			stage_5_closing_scene_2p(controls_port);
			return;
		case 112:
			stage_5_end_phase_2pj(controls_port);
			return;
		case 114:
			stage_6_setup_2p();
			return;
		case 116:
			stage_6_title(controls_port);
			return;
		case 118:
			stage_6_begin_2pj(controls_port);
			return;
		case 120:
			stage_6_opening();
			return;
		case 122:
			stage_6_play_2pj();
			return;
		case 124:
			stage_6_over();
			return;
		case 126:
			break;
		case -56:
			game_start_phase_2pj(controls_port);
			return;
		case -54:
			game_run_step_2pj(controls_port);
			return;
		case -52:
		case -46:
			game_continue_phase_2p();
			return;
		case -50:
			game_over_phase_2pj(controls_port);
			return;
		case -48:
			name_entry_phase_2pj(controls_port);
			return;
		case -44:
			game_start_clear_2pj();
			return;
		case -42:
			game_start_palettes(controls_port);
			return;
		case -40:
			step_portraits_2pj(controls_port);
			return;
		case -38:
			continue;
		case -36:
			step_stage_1_2pj(controls_port);
			return;
		case -34:
			step_bonus_1_2pj(controls_port);
			return;
		case -32:
			step_stage_2_2pj(controls_port);
			return;
		case -30:
			step_story_2();
			return;
		case -28:
			step_stage_3_forest_2pj(controls_port);
			return;
		case -26:
			step_stage_3_cemetery_2pj(controls_port);
			return;
		case -24:
			step_stage_4_2pj(controls_port);
			return;
		case -22:
			step_stage_5_2pj(controls_port);
			return;
		case -20:
			step_story_3();
			return;
		case -18:
			step_stage_6_2pj(controls_port);
			return;
		case -16:
			step_bonus_2_2pj(controls_port);
			return;
		case -14:
			step_stage_7_2pj(controls_port);
			return;
		case -12:
			step_story_4();
			return;
		case -10:
			step_stage_8_2pj(controls_port);
			return;
		case -8:
			step_ending_2pj(controls_port);
			return;
		case -6:
			portraits_start_2p(controls_port);
			return;
		case -4:
			portraits_run_2p(controls_port);
			return;
		case -2:
			portraits_wait_2p(controls_port);
			return;
		}
		break;
	}
	stage_6_exit_2pj();
}

/* Clears the sprites and the scene's variables and queues the tile layers' clear for the first story */
void story_1_start(void)
{
	uint16_t job = 0;

	clear_sprites();
	reset_for_stage();
	job = 0u;
	queue_job(job);
	step_phase++;
}

/* Waits for the tile layers' clear */
void story_1_wait_layers(void)
{
	if (layer_clear_pending == 0u)
		step_phase++;
}

/* A frame of the first story, run by bank 13 until it clears scene_running; then the game's next step
   (stage 1) */
void story_1_run_4p(uint16_t controls_port)
{
	scene_running = 1u;
	window_bank = 0x13u;
	set_lines(window_bank);
	controls_port = stage_scroll(controls_port);
	window_bank = 0x13u;
	set_lines(window_bank);
	story_1(controls_port);
	if (scene_running == 0u)
	{
		game_step++;
		step_phase = 0u;
		step_subphase = 0u;
		step_countdown = 0u;
	}
	update_players_4p();
}

/* A frame of the first story, run by bank 13 until it clears scene_running; then the game's next step
   (stage 1) */
void story_1_run_2p(uint16_t controls_port)
{
	scene_running = 1u;
	window_bank = 0x13u;
	set_lines(window_bank);
	controls_port = stage_scroll(controls_port);
	window_bank = 0x13u;
	set_lines(window_bank);
	story_1(controls_port);
	if (scene_running == 0u)
	{
		game_step++;
		step_phase = 0u;
		step_subphase = 0u;
		step_countdown = 0u;
	}
	request_absent_player_palettes();
}

/* Step 5, the second story: only sets the step's scene and moves on; the story plays in the next stage's
   opening */
void step_story_2(void)
{
	gauges_shown = 0u;
	set_step_scene();
	game_step++;
}

/* Step 10, the third story: only sets the step's scene and moves on */
void step_story_3(void)
{
	uint8_t discarded_read = 0;

	discarded_read = io_read8(tile_chip_scroll_control);
	io_write8(tile_chip_scroll_control, 0u);
	gauges_shown = 0u;
	set_step_scene();
	game_step++;
}

/* Step 14, the fourth story: only sets the step's scene and moves on */
void step_story_4(void)
{
	gauges_shown = 0u;
	set_step_scene();
	game_step++;
}
