/**
 *    Name:        game/start.c
 *    Description: the game's start: the four portraits the players join on
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-11-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Step 0, the game's start on the four portraits, by step_phase */
uint32_t step_portraits_4p(uint16_t controls_port)
{
	uint32_t left_caller = 0;

	for (;;)
	{
		switch ((int8_t)(uint8_t)((uint32_t)step_phase << 1))
		{
		case 0:
			left_caller = 0u;
			portraits_start_4p(controls_port);
			return left_caller;
		case 2:
			left_caller = 0u;
			portraits_run_4p(controls_port);
			return left_caller;
		case 4:
			left_caller = 0u;
			portraits_wait_4p(controls_port);
			return left_caller;
		case 6:
			left_caller = 0u;
			story_1_start();
			return left_caller;
		case 8:
			left_caller = 0u;
			story_1_wait_layers();
			return left_caller;
		case 10:
			left_caller = 0u;
			story_1_run_4p(controls_port);
			return left_caller;
		case 12:
			left_caller = 0u;
			stage_1_setup_4p();
			return left_caller;
		case 14:
			left_caller = 0u;
			stage_1_title(controls_port);
			return left_caller;
		case 16:
			left_caller = 0u;
			return stage_1_begin_4p(controls_port, left_caller);
		case 18:
			left_caller = 0u;
			stage_1_opening();
			return left_caller;
		case 20:
			left_caller = 0u;
			return stage_1_play_4p(left_caller);
		case 22:
			left_caller = 0u;
			stage_1_over();
			return left_caller;
		case 24:
			left_caller = 0u;
			return stage_1_exit_4p(left_caller);
		case 26:
			left_caller = 0u;
			return stage_1_end_phase_4p(controls_port, left_caller);
		case 28:
			left_caller = 0u;
			bonus_1_setup();
			return left_caller;
		case 30:
			left_caller = 0u;
			bonus_1_draw();
			return left_caller;
		case 32:
			left_caller = 0u;
			bonus_1_intro_phase_4p();
			return left_caller;
		case 34:
			left_caller = 0u;
			bonus_1_run_4p();
			return left_caller;
		case 36:
			left_caller = 0u;
			bonus_1_end_phase();
			return left_caller;
		case 38:
			left_caller = 0u;
			stage_2_setup_4p();
			return left_caller;
		case 40:
			left_caller = 0u;
			stage_2_title(controls_port);
			return left_caller;
		case 42:
			left_caller = 0u;
			return stage_2_begin_4p(controls_port, left_caller);
		case 44:
			left_caller = 0u;
			stage_2_opening();
			return left_caller;
		case 46:
			left_caller = 0u;
			return stage_2_play_4p(left_caller);
		case 48:
			left_caller = 0u;
			stage_2_after_boss_4p();
			return left_caller;
		case 50:
			left_caller = 0u;
			stage_2_closing_scene_4p();
			return left_caller;
		case 52:
			left_caller = 0u;
			stage_2_end_phase_4p(controls_port);
			return left_caller;
		case 54:
			left_caller = 0u;
			stage_3_forest_setup_4p();
			return left_caller;
		case 56:
			left_caller = 0u;
			stage_3_forest_title(controls_port);
			return left_caller;
		case 58:
			left_caller = 0u;
			return stage_3_forest_begin_4p(controls_port, left_caller);
		case 60:
			left_caller = 0u;
			stage_3_forest_opening();
			return left_caller;
		case 62:
			left_caller = 0u;
			return stage_3_forest_play_4p(left_caller);
		case 64:
			left_caller = 0u;
			return stage_3_forest_cleared_4p(left_caller);
		case 66:
			left_caller = 0u;
			stage_3_forest_over_4p();
			return left_caller;
		case 68:
			left_caller = 0u;
			return stage_3_forest_exit_4p(left_caller);
		case 70:
			return stage_3_forest_end_phase_4p();
		case 72:
			left_caller = 0u;
			stage_3_cemetery_setup_4p();
			return left_caller;
		case 74:
			left_caller = 0u;
			return stage_3_cemetery_begin_4p(controls_port, left_caller);
		case 76:
			left_caller = 0u;
			stage_3_cemetery_opening();
			return left_caller;
		case 78:
			left_caller = 0u;
			return stage_3_cemetery_play_4p(left_caller);
		case 80:
			left_caller = 0u;
			stage_3_cemetery_over();
			return left_caller;
		case 82:
			left_caller = 0u;
			return stage_3_cemetery_exit_4p(left_caller);
		case 84:
			left_caller = 0u;
			return stage_3_cemetery_end_phase_4p(controls_port, left_caller);
		case 86:
			left_caller = 0u;
			stage_4_setup_4p();
			return left_caller;
		case 88:
			left_caller = 0u;
			stage_4_title(controls_port);
			return left_caller;
		case 90:
			left_caller = 0u;
			return stage_4_begin_4p(controls_port, left_caller);
		case 92:
			left_caller = 0u;
			stage_4_opening();
			return left_caller;
		case 94:
			left_caller = 0u;
			return stage_4_play_4p(left_caller);
		case 96:
			left_caller = 0u;
			stage_4_over();
			return left_caller;
		case 98:
			left_caller = 0u;
			return stage_4_exit_4p(left_caller);
		case 100:
			left_caller = 0u;
			return stage_4_end_phase_4p(left_caller);
		case 102:
			left_caller = 0u;
			stage_5_setup_4p();
			return left_caller;
		case 104:
			left_caller = 0u;
			stage_5_title(controls_port);
			return left_caller;
		case 106:
			left_caller = 0u;
			return stage_5_begin_4p(controls_port, left_caller);
		case 108:
			left_caller = 0u;
			stage_5_opening();
			return left_caller;
		case 110:
			left_caller = 0u;
			return stage_5_play_4p(left_caller);
		case 112:
			left_caller = 0u;
			stage_5_over();
			return left_caller;
		case 114:
			left_caller = 0u;
			return stage_5_exit_4p(left_caller);
		case 116:
			left_caller = 0u;
			stage_5_closing_scene_4p(controls_port);
			return left_caller;
		case 118:
			left_caller = 0u;
			stage_5_end_phase_4p(controls_port);
			return left_caller;
		case 120:
			left_caller = 0u;
			stage_6_setup_4p();
			return left_caller;
		case 122:
			left_caller = 0u;
			stage_6_title(controls_port);
			return left_caller;
		case 124:
			left_caller = 0u;
			return stage_6_begin_4p(controls_port, left_caller);
		case 126:
			break;
		case -48:
			return game_start_phase_4p(controls_port);
		case -46:
			return game_run_step_4p(controls_port);
		case -44:
			left_caller = 0u;
			game_continue_phase_4p();
			return left_caller;
		case -42:
			left_caller = 0u;
			return game_over_phase_4p(controls_port, left_caller);
		case -40:
			left_caller = 0u;
			return name_entry_phase_4p(controls_port, left_caller);
		case -38:
			left_caller = 0u;
			game_start_clear_4p();
			return left_caller;
		case -36:
			left_caller = 0u;
			game_start_palettes(controls_port);
			return left_caller;
		case -34:
			continue;
		case -32:
			return step_story_1_4p(controls_port);
		case -30:
			return step_stage_1_4p(controls_port);
		case -28:
			return step_bonus_1_4p(controls_port);
		case -26:
			return step_stage_2_4p(controls_port);
		case -24:
			left_caller = 0u;
			step_story_2();
			return left_caller;
		case -22:
			return step_stage_3_forest_4p(controls_port);
		case -20:
			return step_stage_3_cemetery_4p(controls_port);
		case -18:
			return step_stage_4_4p(controls_port);
		case -16:
			return step_stage_5_4p(controls_port);
		case -14:
			left_caller = 0u;
			step_story_3();
			return left_caller;
		case -12:
			return step_stage_6_4p(controls_port);
		case -10:
			return step_bonus_2_4p(controls_port);
		case -8:
			return step_stage_7_4p(controls_port);
		case -6:
			left_caller = 0u;
			step_story_4();
			return left_caller;
		case -4:
			return step_stage_8_4p(controls_port);
		case -2:
			return step_ending_4p(controls_port);
		}
		break;
	}
	left_caller = 0u;
	stage_6_opening();
	return left_caller;
}

/* Step 0, the game's start on the four portraits, by step_phase */
uint32_t step_portraits_2p(uint16_t controls_port)
{
	uint32_t left_caller = 0;

	switch ((int8_t)(uint8_t)((uint32_t)step_phase << 1))
	{
	case 0:
		left_caller = 0u;
		portraits_start_2p(controls_port);
		return left_caller;
	case 2:
		left_caller = 0u;
		portraits_run_2p(controls_port);
		return left_caller;
	case 4:
		left_caller = 0u;
		portraits_wait_2p(controls_port);
		return left_caller;
	case 6:
		left_caller = 0u;
		story_1_start();
		return left_caller;
	case 8:
		left_caller = 0u;
		story_1_wait_layers();
		return left_caller;
	case 10:
		left_caller = 0u;
		story_1_run_2p(controls_port);
		return left_caller;
	case 12:
		left_caller = 0u;
		stage_1_setup_2p();
		return left_caller;
	case 14:
		left_caller = 0u;
		stage_1_title(controls_port);
		return left_caller;
	case 16:
		left_caller = 0u;
		return stage_1_begin_4p(controls_port, left_caller);
	case 18:
		left_caller = 0u;
		stage_1_opening();
		return left_caller;
	case 20:
		left_caller = 0u;
		return stage_1_play_4p(left_caller);
	case 22:
		left_caller = 0u;
		stage_1_over();
		return left_caller;
	case 24:
		left_caller = 0u;
		return stage_1_exit_4p(left_caller);
	case 26:
		left_caller = 0u;
		return stage_1_end_phase_2p(controls_port, left_caller);
	case 28:
		left_caller = 0u;
		bonus_1_setup();
		return left_caller;
	case 30:
		left_caller = 0u;
		bonus_1_draw();
		return left_caller;
	case 32:
		left_caller = 0u;
		bonus_1_intro_phase_2p();
		return left_caller;
	case 34:
		left_caller = 0u;
		bonus_1_run_2p();
		return left_caller;
	case 36:
		left_caller = 0u;
		bonus_1_end_phase();
		return left_caller;
	case 38:
		left_caller = 0u;
		stage_2_setup_2p();
		return left_caller;
	case 40:
		left_caller = 0u;
		stage_2_title(controls_port);
		return left_caller;
	case 42:
		left_caller = 0u;
		return stage_2_begin_2p(controls_port, left_caller);
	case 44:
		left_caller = 0u;
		stage_2_opening();
		return left_caller;
	case 46:
		left_caller = 0u;
		return stage_2_play_4p(left_caller);
	case 48:
		left_caller = 0u;
		stage_2_after_boss_4p();
		return left_caller;
	case 50:
		left_caller = 0u;
		stage_2_closing_scene_2p();
		return left_caller;
	case 52:
		left_caller = 0u;
		stage_2_end_phase_4p(controls_port);
		return left_caller;
	case 54:
		left_caller = 0u;
		stage_3_forest_setup_2p();
		return left_caller;
	case 56:
		left_caller = 0u;
		stage_3_forest_title(controls_port);
		return left_caller;
	case 58:
		left_caller = 0u;
		return stage_3_forest_begin_2p(controls_port, left_caller);
	case 60:
		left_caller = 0u;
		stage_3_forest_opening();
		return left_caller;
	case 62:
		left_caller = 0u;
		return stage_3_forest_play_4p(left_caller);
	case 64:
		left_caller = 0u;
		return stage_3_forest_cleared_2p(left_caller);
	case 66:
		left_caller = 0u;
		stage_3_forest_over_2p();
		return left_caller;
	case 68:
		left_caller = 0u;
		return stage_3_forest_exit_2p(left_caller);
	case 70:
		return stage_3_forest_end_phase_2p();
	case 72:
		left_caller = 0u;
		stage_3_cemetery_setup_2p();
		return left_caller;
	case 74:
		left_caller = 0u;
		return stage_3_cemetery_begin_4p(controls_port, left_caller);
	case 76:
		left_caller = 0u;
		stage_3_cemetery_opening();
		return left_caller;
	case 78:
		left_caller = 0u;
		return stage_3_cemetery_play_4p(left_caller);
	case 80:
		left_caller = 0u;
		stage_3_cemetery_over();
		return left_caller;
	case 82:
		left_caller = 0u;
		return stage_3_cemetery_exit_4p(left_caller);
	case 84:
		left_caller = 0u;
		return stage_3_cemetery_end_phase_2p(controls_port, left_caller);
	case 86:
		left_caller = 0u;
		stage_4_setup_2p();
		return left_caller;
	case 88:
		left_caller = 0u;
		stage_4_title(controls_port);
		return left_caller;
	case 90:
		left_caller = 0u;
		return stage_4_begin_2p(controls_port, left_caller);
	case 92:
		left_caller = 0u;
		stage_4_opening();
		return left_caller;
	case 94:
		left_caller = 0u;
		return stage_4_play_4p(left_caller);
	case 96:
		left_caller = 0u;
		stage_4_over();
		return left_caller;
	case 98:
		left_caller = 0u;
		return stage_4_exit_4p(left_caller);
	case 100:
		left_caller = 0u;
		return stage_4_end_phase_2p(left_caller);
	case 102:
		left_caller = 0u;
		stage_5_setup_2p();
		return left_caller;
	case 104:
		left_caller = 0u;
		stage_5_title(controls_port);
		return left_caller;
	case 106:
		left_caller = 0u;
		return stage_5_begin_2p(controls_port, left_caller);
	case 108:
		left_caller = 0u;
		stage_5_opening();
		return left_caller;
	case 110:
		left_caller = 0u;
		return stage_5_play_4p(left_caller);
	case 112:
		left_caller = 0u;
		stage_5_over();
		return left_caller;
	case 114:
		left_caller = 0u;
		return stage_5_exit_2p(left_caller);
	case 116:
		left_caller = 0u;
		stage_5_closing_scene_2p(controls_port);
		return left_caller;
	case 118:
		left_caller = 0u;
		stage_5_end_phase_4p(controls_port);
		return left_caller;
	case 120:
		left_caller = 0u;
		stage_6_setup_2p();
		return left_caller;
	case 122:
		left_caller = 0u;
		stage_6_title(controls_port);
		return left_caller;
	case 124:
		left_caller = 0u;
		return stage_6_begin_2p(controls_port, left_caller);
	case 126:
		left_caller = 0u;
		stage_6_opening();
		return left_caller;
	case -12:
		return step_stage_6_2p(controls_port);
	case -10:
		return step_bonus_2_2p(controls_port);
	case -8:
		return step_stage_7_2p(controls_port);
	case -6:
		left_caller = 0u;
		step_story_4();
		return left_caller;
	case -4:
		return step_stage_8_2p(controls_port);
	case -2:
		return step_ending_4p(controls_port);
	}
	unreachable();
}

/* Step 0, the game's start on the four portraits, by step_phase */
void step_portraits_2pj(uint16_t controls_port)
{
	for (;;)
	{
		switch ((int8_t)(uint8_t)((uint32_t)step_phase << 1))
		{
		case 0:
			portraits_start_2p(controls_port);
			return;
		case 2:
			portraits_run_2p(controls_port);
			return;
		case 4:
			portraits_wait_2p(controls_port);
			return;
		case 6:
			story_1_start();
			return;
		case 8:
			story_1_wait_layers();
			return;
		case 10:
			story_1_run_2p(controls_port);
			return;
		case 12:
			stage_1_setup_2p();
			return;
		case 14:
			stage_1_title(controls_port);
			return;
		case 16:
			stage_1_begin_2pj(controls_port);
			return;
		case 18:
			stage_1_opening();
			return;
		case 20:
			stage_1_play_2pj();
			return;
		case 22:
			stage_1_over();
			return;
		case 24:
			stage_1_exit_2pj();
			return;
		case 26:
			stage_1_end_phase_2pj(controls_port);
			return;
		case 28:
			bonus_1_setup();
			return;
		case 30:
			bonus_1_draw();
			return;
		case 32:
			bonus_1_intro_phase_2pj();
			return;
		case 34:
			bonus_1_run_2p();
			return;
		case 36:
			bonus_1_end_phase();
			return;
		case 38:
			stage_2_setup_2p();
			return;
		case 40:
			stage_2_title(controls_port);
			return;
		case 42:
			stage_2_begin_2pj(controls_port);
			return;
		case 44:
			stage_2_opening();
			return;
		case 46:
			stage_2_play_2pj();
			return;
		case 48:
			stage_2_after_boss_2pj();
			return;
		case 50:
			stage_2_closing_scene_2p();
			return;
		case 52:
			stage_2_end_phase_2pj(controls_port);
			return;
		case 54:
			stage_3_forest_setup_2p();
			return;
		case 56:
			stage_3_forest_title(controls_port);
			return;
		case 58:
			stage_3_forest_begin_2pj(controls_port);
			return;
		case 60:
			stage_3_forest_opening();
			return;
		case 62:
			stage_3_forest_play_2pj();
			return;
		case 64:
			stage_3_forest_cleared_2pj();
			return;
		case 66:
			stage_3_forest_over_2p();
			return;
		case 68:
			stage_3_forest_exit_2pj();
			return;
		case 70:
			stage_3_forest_end_phase_2pj();
			return;
		case 72:
			stage_3_cemetery_setup_2p();
			return;
		case 74:
			stage_3_cemetery_begin_2pj(controls_port);
			return;
		case 76:
			stage_3_cemetery_opening();
			return;
		case 78:
			stage_3_cemetery_play_2pj();
			return;
		case 80:
			stage_3_cemetery_over();
			return;
		case 82:
			stage_3_cemetery_exit_2pj();
			return;
		case 84:
			stage_3_cemetery_end_phase_2pj(controls_port);
			return;
		case 86:
			stage_4_setup_2p();
			return;
		case 88:
			stage_4_title(controls_port);
			return;
		case 90:
			stage_4_begin_2pj(controls_port);
			return;
		case 92:
			stage_4_opening();
			return;
		case 94:
			stage_4_play_2pj();
			return;
		case 96:
			stage_4_over();
			return;
		case 98:
			stage_4_exit_2pj();
			return;
		case 100:
			stage_4_end_phase_2pj();
			return;
		case 102:
			stage_5_setup_2p();
			return;
		case 104:
			stage_5_title(controls_port);
			return;
		case 106:
			stage_5_begin_2pj(controls_port);
			return;
		case 108:
			stage_5_opening();
			return;
		case 110:
			stage_5_play_2pj();
			return;
		case 112:
			stage_5_over();
			return;
		case 114:
			stage_5_exit_2pj();
			return;
		case 116:
			stage_5_closing_scene_2p(controls_port);
			return;
		case 118:
			stage_5_end_phase_2pj(controls_port);
			return;
		case 120:
			stage_6_setup_2p();
			return;
		case 122:
			stage_6_title(controls_port);
			return;
		case 124:
			stage_6_begin_2pj(controls_port);
			return;
		case 126:
			break;
		case -50:
			game_start_phase_2pj(controls_port);
			return;
		case -48:
			game_run_step_2pj(controls_port);
			return;
		case -46:
		case -40:
			game_continue_phase_2p();
			return;
		case -44:
			game_over_phase_2pj(controls_port);
			return;
		case -42:
			name_entry_phase_2pj(controls_port);
			return;
		case -38:
			game_start_clear_2pj();
			return;
		case -36:
			game_start_palettes(controls_port);
			return;
		case -34:
			continue;
		case -32:
			step_story_1_2pj(controls_port);
			return;
		case -30:
			step_stage_1_2pj(controls_port);
			return;
		case -28:
			step_bonus_1_2pj(controls_port);
			return;
		case -26:
			step_stage_2_2pj(controls_port);
			return;
		case -24:
			step_story_2();
			return;
		case -22:
			step_stage_3_forest_2pj(controls_port);
			return;
		case -20:
			step_stage_3_cemetery_2pj(controls_port);
			return;
		case -18:
			step_stage_4_2pj(controls_port);
			return;
		case -16:
			step_stage_5_2pj(controls_port);
			return;
		case -14:
			step_story_3();
			return;
		case -12:
			step_stage_6_2pj(controls_port);
			return;
		case -10:
			step_bonus_2_2pj(controls_port);
			return;
		case -8:
			step_stage_7_2pj(controls_port);
			return;
		case -6:
			step_story_4();
			return;
		case -4:
			step_stage_8_2pj(controls_port);
			return;
		case -2:
			step_ending_2pj(controls_port);
			return;
		}
		break;
	}
	stage_6_opening();
}

/* Starts the portraits: the sprites and the tile layers cleared, their palettes, the scroll and
   step_timer set to 32 seconds */
void portraits_start_4p(uint16_t palette_job)
{
	uint16_t job = 0, request = 0, scroll_x = 0, scroll_y = 0;

	clear_sprites();
	job = 0u;
	queue_job(job);
	palette_request_kind = 7u;
	request = 0x200u;
	palette_job = palette_request_4p(palette_job, request);
	window_bank = 0x13u;
	set_lines(window_bank);
	stage_start_colour_cycles(palette_job);
	scroll_x = 0xFFF0u;
	set_scroll_x(scroll_x);
	scroll_y = 0u;
	set_scroll_y(scroll_y);
	step_timer = 0x780u;
	step_phase++;
}

/* Starts the portraits: the sprites and the tile layers cleared, their palettes, the scroll and
   step_timer set to 32 seconds */
void portraits_start_2p(uint16_t palette_job)
{
	uint16_t job = 0, request = 0, scroll_x = 0, scroll_y = 0;

	clear_sprites();
	job = 0u;
	queue_job(job);
	palette_request_kind = 7u;
	request = 0x200u;
	palette_job = palette_request_2p_2pj(palette_job, request);
	window_bank = 0x13u;
	set_lines(window_bank);
	stage_start_colour_cycles(palette_job);
	scroll_x = 0xFFF0u;
	set_scroll_x(scroll_x);
	scroll_y = 0u;
	set_scroll_y(scroll_y);
	step_phase++;
}

/* A frame of the portraits: the players join; when one has pressed, a short wait follows (none with
   separate coin slots), and when step_timer runs out everyone with a credit is made to join */
void portraits_run_4p(uint16_t controls_port)
{
	uint16_t timer_before = 0;

	if (layer_clear_pending != 0u)
		return;
	timer_before = step_timer;
	step_timer = timer_before - 1u;
	if (timer_before == 1u)
	{
		player_controls(2) = 0xA0u;
		player_controls(6) = 0xA0u;
		player_controls(10) = 0xA0u;
		player_controls(14) = 0xA0u;
		update_players_4p();
		portraits_end_4p();
		return;
	}
	scene_running = 0u;
	window_bank = 0x2Fu;
	set_lines(window_bank);
	game_start_portraits_4p(controls_port);
	if (scene_running == 0u)
	{
		update_players_4p();
		return;
	}
	if (separate_coin_slots != 0u)
	{
		portraits_end_4p();
		return;
	}
	step_timer = (step_timer & 0xFFu) | 0x4000u;
	step_phase++;
	update_players_4p();
}

/* A frame of the portraits: the players join; when one has pressed, a short wait follows (none with
   separate coin slots), and when step_timer runs out everyone with a credit is made to join */
void portraits_run_2p(uint16_t controls_port)
{
	if (layer_clear_pending != 0u)
		return;
	scene_running = 0u;
	window_bank = 0x2Fu;
	set_lines(window_bank);
	game_start_portraits_2p(controls_port);
	if (scene_running != 0u)
	{
		step_timer = (step_timer & 0xFFu) | 0x4000u;
		step_phase++;
	}
	request_absent_player_palettes();
}

/* The portraits' last 64 frames after a player has pressed */
void portraits_wait_4p(uint16_t controls_port)
{
	uint8_t wait_before = 0;

	window_bank = 0x2Fu;
	set_lines(window_bank);
	game_start_portraits_4p(controls_port);
	wait_before = (uint8_t)(step_timer >> 8u);
	step_timer = (step_timer & 0xFFu) | ((wait_before - 1u & 0xFFu) << 8u);
	if (wait_before != 1u)
	{
		update_players_4p();
		return;
	}
	portraits_end_4p();
}

/* The portraits' last 64 frames after a player has pressed */
void portraits_wait_2p(uint16_t controls_port)
{
	uint8_t wait_before = 0;

	window_bank = 0x2Fu;
	set_lines(window_bank);
	game_start_portraits_2p(controls_port);
	wait_before = (uint8_t)(step_timer >> 8u);
	step_timer = (step_timer & 0xFFu) | ((wait_before - 1u & 0xFFu) << 8u);
	if (wait_before != 1u)
	{
		request_absent_player_palettes();
		return;
	}
	portraits_end_2p();
}

/* Ends the portraits: step_timer cleared and the game's next step (story 1), with the players' handling */
void portraits_end_4p(void)
{
	step_timer = 0u;
	game_step++;
	step_phase = 0u;
	step_subphase = 0u;
	step_countdown = 0u;
	update_players_4p();
}

/* Ends the portraits: step_timer cleared and the game's next step (story 1), with the players' handling */
void portraits_end_2p(void)
{
	step_timer = 0u;
	game_step++;
	step_phase = 0u;
	step_subphase = 0u;
	step_countdown = 0u;
	request_absent_player_palettes();
}
