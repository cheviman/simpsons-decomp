/**
 *    Name:        stages/stage_3.c
 *    Description: stage 3: the forest, then the Springfield Discount Cemetery
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    27-11-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Step 6, stage 3's first part (the forest, map scene 86), by step_phase */
uint32_t step_stage_3_forest_4p(uint16_t u)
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
		stage_3_forest_title(u);
		return left_caller;
	case 4:
		left_caller = 0u;
		return stage_3_forest_begin_4p(u, left_caller);
	case 6:
		left_caller = 0u;
		stage_3_forest_opening();
		return left_caller;
	case 8:
		left_caller = 0u;
		return stage_3_forest_play(left_caller);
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
		return stage_3_cemetery_begin(u, left_caller);
	case 22:
		left_caller = 0u;
		stage_3_cemetery_opening();
		return left_caller;
	case 24:
		left_caller = 0u;
		return stage_3_cemetery_play(left_caller);
	case 26:
		left_caller = 0u;
		stage_3_cemetery_over();
		return left_caller;
	case 28:
		left_caller = 0u;
		return stage_3_cemetery_exit(left_caller);
	case 30:
		left_caller = 0u;
		return stage_3_cemetery_end_phase_4p(u, left_caller);
	case 32:
		left_caller = 0u;
		stage_4_setup_4p();
		return left_caller;
	case 34:
		left_caller = 0u;
		stage_4_title(u);
		return left_caller;
	case 36:
		left_caller = 0u;
		return stage_4_begin_4p(u, left_caller);
	case 38:
		left_caller = 0u;
		stage_4_opening();
		return left_caller;
	case 40:
		left_caller = 0u;
		return stage_4_play(left_caller);
	case 42:
		left_caller = 0u;
		stage_4_over();
		return left_caller;
	case 44:
		left_caller = 0u;
		return stage_4_exit(left_caller);
	case 46:
		left_caller = 0u;
		return stage_4_end_phase_4p(left_caller);
	case 48:
		left_caller = 0u;
		stage_5_setup_4p();
		return left_caller;
	case 50:
		left_caller = 0u;
		stage_5_title(u);
		return left_caller;
	case 52:
		left_caller = 0u;
		return stage_5_begin_4p(u, left_caller);
	case 54:
		left_caller = 0u;
		stage_5_opening();
		return left_caller;
	case 56:
		left_caller = 0u;
		return stage_5_play(left_caller);
	case 58:
		left_caller = 0u;
		stage_5_over();
		return left_caller;
	case 60:
		left_caller = 0u;
		return stage_5_exit_4p(left_caller);
	case 62:
		left_caller = 0u;
		stage_5_closing_scene_4p(u);
		return left_caller;
	case 64:
		left_caller = 0u;
		stage_5_end_phase(u);
		return left_caller;
	case 66:
		left_caller = 0u;
		stage_6_setup_4p();
		return left_caller;
	case 68:
		left_caller = 0u;
		stage_6_title(u);
		return left_caller;
	case 70:
		left_caller = 0u;
		return stage_6_begin_4p(u, left_caller);
	case 72:
		left_caller = 0u;
		stage_6_opening();
		return left_caller;
	case 74:
		left_caller = 0u;
		return stage_6_play(left_caller);
	case 76:
		left_caller = 0u;
		stage_6_over();
		return left_caller;
	case 78:
		left_caller = 0u;
		return stage_6_exit(left_caller);
	case 80:
		left_caller = 0u;
		stage_6_closing_scene_4p(u);
		return left_caller;
	case 82:
		left_caller = 0u;
		stage_6_end_phase(u);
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
		bonus_2_end_phase(u);
		return left_caller;
	case 96:
		left_caller = 0u;
		stage_7_setup_4p();
		return left_caller;
	case 98:
		left_caller = 0u;
		stage_7_title(u);
		return left_caller;
	case 100:
		left_caller = 0u;
		return stage_7_begin_4p(u, left_caller);
	case 102:
		left_caller = 0u;
		stage_7_opening();
		return left_caller;
	case 104:
		left_caller = 0u;
		return stage_7_play(left_caller);
	case 106:
		left_caller = 0u;
		stage_7_over();
		return left_caller;
	case 108:
		left_caller = 0u;
		return stage_7_exit(left_caller);
	case 110:
		left_caller = 0u;
		return stage_7_closing_scene_4p(u, left_caller);
	case 112:
		left_caller = 0u;
		return stage_7_end_phase(u, left_caller);
	case 114:
		left_caller = 0u;
		stage_8_setup_4p();
		return left_caller;
	case 116:
		left_caller = 0u;
		stage_8_title(u);
		return left_caller;
	case 118:
		left_caller = 0u;
		stage_8_entrance(u);
		return left_caller;
	case 120:
		left_caller = 0u;
		return stage_8_begin_4p(u, left_caller);
	case 122:
		left_caller = 0u;
		stage_8_opening_4p();
		return left_caller;
	case 124:
		left_caller = 0u;
		return stage_8_play(left_caller);
	case 126:
		left_caller = 0u;
		return stage_8_first_part_exit(left_caller);
	case -6:
		left_caller = 0u;
		stage_2_after_boss();
		return left_caller;
	case -4:
		left_caller = 0u;
		stage_2_closing_scene_4p();
		return left_caller;
	case -2:
		left_caller = 0u;
		stage_2_end_phase(u);
		return left_caller;
	}
	unreachable();
}

/* Step 6, stage 3's first part (the forest, map scene 86), by step_phase */
uint32_t step_stage_3_forest_2p(uint16_t u)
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
		stage_3_forest_title(u);
		return left_caller;
	case 4:
		left_caller = 0u;
		return stage_3_forest_begin_2p(u, left_caller);
	case 6:
		left_caller = 0u;
		stage_3_forest_opening();
		return left_caller;
	case 8:
		left_caller = 0u;
		return stage_3_forest_play(left_caller);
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
		return stage_3_cemetery_begin(u, left_caller);
	case 22:
		left_caller = 0u;
		stage_3_cemetery_opening();
		return left_caller;
	case 24:
		left_caller = 0u;
		return stage_3_cemetery_play(left_caller);
	case 26:
		left_caller = 0u;
		stage_3_cemetery_over();
		return left_caller;
	case 28:
		left_caller = 0u;
		return stage_3_cemetery_exit(left_caller);
	case 30:
		left_caller = 0u;
		return stage_3_cemetery_end_phase_2p(u, left_caller);
	case 32:
		left_caller = 0u;
		stage_4_setup_2p();
		return left_caller;
	case 34:
		left_caller = 0u;
		stage_4_title(u);
		return left_caller;
	case 36:
		left_caller = 0u;
		return stage_4_begin_2p(u, left_caller);
	case 38:
		left_caller = 0u;
		stage_4_opening();
		return left_caller;
	case 40:
		left_caller = 0u;
		return stage_4_play(left_caller);
	case 42:
		left_caller = 0u;
		stage_4_over();
		return left_caller;
	case 44:
		left_caller = 0u;
		return stage_4_exit(left_caller);
	case 46:
		left_caller = 0u;
		return stage_4_end_phase_2p(left_caller);
	case 48:
		left_caller = 0u;
		stage_5_setup_2p();
		return left_caller;
	case 50:
		left_caller = 0u;
		stage_5_title(u);
		return left_caller;
	case 52:
		left_caller = 0u;
		return stage_5_begin_2p(u, left_caller);
	case 54:
		left_caller = 0u;
		stage_5_opening();
		return left_caller;
	case 56:
		left_caller = 0u;
		return stage_5_play(left_caller);
	case 58:
		left_caller = 0u;
		stage_5_over();
		return left_caller;
	case 60:
		left_caller = 0u;
		return stage_5_exit_2p(left_caller);
	case 62:
		left_caller = 0u;
		stage_5_closing_scene_2p(u);
		return left_caller;
	case 64:
		left_caller = 0u;
		stage_5_end_phase(u);
		return left_caller;
	case 66:
		left_caller = 0u;
		stage_6_setup_2p();
		return left_caller;
	case 68:
		left_caller = 0u;
		stage_6_title(u);
		return left_caller;
	case 70:
		left_caller = 0u;
		return stage_6_begin_2p(u, left_caller);
	case 72:
		left_caller = 0u;
		stage_6_opening();
		return left_caller;
	case 74:
		left_caller = 0u;
		return stage_6_play(left_caller);
	case 76:
		left_caller = 0u;
		stage_6_over();
		return left_caller;
	case 78:
		left_caller = 0u;
		return stage_6_exit(left_caller);
	case 80:
		left_caller = 0u;
		stage_6_closing_scene_2p(u);
		return left_caller;
	case 82:
		left_caller = 0u;
		stage_6_end_phase(u);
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
		bonus_2_end_phase(u);
		return left_caller;
	case 96:
		left_caller = 0u;
		stage_7_setup_2p();
		return left_caller;
	case 98:
		left_caller = 0u;
		stage_7_title(u);
		return left_caller;
	case 100:
		left_caller = 0u;
		return stage_7_begin_2p(u, left_caller);
	case 102:
		left_caller = 0u;
		stage_7_opening();
		return left_caller;
	case 104:
		left_caller = 0u;
		return stage_7_play(left_caller);
	case 106:
		left_caller = 0u;
		stage_7_over();
		return left_caller;
	case 108:
		left_caller = 0u;
		return stage_7_exit(left_caller);
	case 110:
		left_caller = 0u;
		return stage_7_closing_scene_2p(u, left_caller);
	case 112:
		left_caller = 0u;
		return stage_7_end_phase(u, left_caller);
	case 114:
		left_caller = 0u;
		stage_8_setup_2p();
		return left_caller;
	case 116:
		left_caller = 0u;
		stage_8_title(u);
		return left_caller;
	case 118:
		left_caller = 0u;
		stage_8_entrance(u);
		return left_caller;
	case 120:
		left_caller = 0u;
		return stage_8_begin_2p(u, left_caller);
	case 122:
		left_caller = 0u;
		stage_8_opening_2p();
		return left_caller;
	case 124:
		left_caller = 0u;
		return stage_8_play(left_caller);
	case 126:
		left_caller = 0u;
		return stage_8_first_part_exit(left_caller);
	case -66:
		return step_stage_6_2p(u);
	case -64:
		return step_bonus_2_2p(u);
	case -62:
		return step_stage_7_2p(u);
	case -60:
		left_caller = 0u;
		step_story_4();
		return left_caller;
	case -58:
		return step_stage_8_2p(u);
	case -56:
		return step_ending(u);
	case -54:
		left_caller = 0u;
		portraits_start_2p(u);
		return left_caller;
	case -52:
		left_caller = 0u;
		portraits_run_2p(u);
		return left_caller;
	case -50:
		left_caller = 0u;
		portraits_wait_2p(u);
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
		story_1_run_2p(u);
		return left_caller;
	case -42:
		left_caller = 0u;
		stage_1_setup_2p();
		return left_caller;
	case -40:
		left_caller = 0u;
		stage_1_title(u);
		return left_caller;
	case -38:
		left_caller = 0u;
		return stage_1_begin(u, left_caller);
	case -36:
		left_caller = 0u;
		stage_1_opening();
		return left_caller;
	case -34:
		left_caller = 0u;
		return stage_1_play(left_caller);
	case -32:
		left_caller = 0u;
		stage_1_over();
		return left_caller;
	case -30:
		left_caller = 0u;
		return stage_1_exit(left_caller);
	case -28:
		left_caller = 0u;
		return stage_1_end_phase_2p(u, left_caller);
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
		stage_2_title(u);
		return left_caller;
	case -12:
		left_caller = 0u;
		return stage_2_begin_2p(u, left_caller);
	case -10:
		left_caller = 0u;
		stage_2_opening();
		return left_caller;
	case -8:
		left_caller = 0u;
		return stage_2_play(left_caller);
	case -6:
		left_caller = 0u;
		stage_2_after_boss();
		return left_caller;
	case -4:
		left_caller = 0u;
		stage_2_closing_scene_2p();
		return left_caller;
	case -2:
		left_caller = 0u;
		stage_2_end_phase(u);
		return left_caller;
	}
	unreachable();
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
	queue_sound_always(command);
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
void stage_3_forest_title(uint16_t u)
{
	window_bank = 0x13u;
	set_lines(window_bank);
	stage_title_card(u);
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
	left_caller = start_stage_objects(left_caller);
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
	left_caller = start_stage_objects(left_caller);
	window_bank = 0x1Fu;
	set_lines(window_bank);
	scene_load_story_settings();
	io_write8(colour_bases_back_sprites_fixed, 0x13u);
	io_write8(colour_bases_layers_a_b, 0x2Cu);
	players_present = players_playing;
	step_phase++;
	return left_caller;
}

/* The forest's opening, its scene's routine */
void stage_3_forest_opening(void)
{
	stage_opening();
}

/* A frame of the forest's play; on stage_cue a white flash with a tile picture, the second object list
   cleared and the next phase */
uint32_t stage_3_forest_play(uint32_t left_caller)
{
	uint16_t effect_then_picture = 0, u = 0;

	stage_play_frame(&u, &left_caller);
	if (stage_cue == 0u)
		return left_caller;
	stage_cue_timer = 8u;
	palette_request_kind = 6u;
	effect_then_picture = 0xE08u;
	palette_request(u, effect_then_picture);
	effect_then_picture &= 0xFFu;
	draw_tile_picture(effect_then_picture);
	clear_list_1_objects();
	step_phase++;
	return left_caller;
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

/* The forest over: its end music, the enemies cleared */
void stage_3_forest_over_4p(void)
{
	uint16_t command = 0;

	command = 0x9400u;
	queue_sound_unless_attract(command);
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

/* The forest's end: three object lists run until one of their objects clears scene_running; then the
   sound stopped, the sprites cleared and the next step (the cemetery) */
uint32_t stage_3_forest_end_phase_4p(void)
{
	uint16_t cleared_steps = 0, command = 0, ignored16 = 0;
	uint32_t ignored = 0, left_caller = 0;

	scene_running = 1u;
	run_list_1_objects(&ignored16, &ignored);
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
	queue_sound_always(command);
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
	run_list_1_objects(&ignored16, &ignored);
	run_child_objects_2p(ignored16);
	run_stage_event();
	if (scene_running != 0u)
	{
		check_collisions_2p();
		request_absent_player_palettes();
		left_caller = 0u;
		return left_caller;
	}
	command = 0u;
	queue_sound_always(command);
	clear_sprites();
	game_step++;
	cleared_steps = 0u;
	step_phase = 0u;
	return stage_3_forest_end_phase_tail_2p(cleared_steps);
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
uint32_t step_stage_3_cemetery_4p(uint16_t u)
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
		return stage_3_cemetery_begin(u, left_caller);
	case 4:
		left_caller = 0u;
		stage_3_cemetery_opening();
		return left_caller;
	case 6:
		left_caller = 0u;
		return stage_3_cemetery_play(left_caller);
	case 8:
		left_caller = 0u;
		stage_3_cemetery_over();
		return left_caller;
	case 10:
		left_caller = 0u;
		return stage_3_cemetery_exit(left_caller);
	case 12:
		left_caller = 0u;
		return stage_3_cemetery_end_phase_4p(u, left_caller);
	case 14:
		left_caller = 0u;
		stage_4_setup_4p();
		return left_caller;
	case 16:
		left_caller = 0u;
		stage_4_title(u);
		return left_caller;
	case 18:
		left_caller = 0u;
		return stage_4_begin_4p(u, left_caller);
	case 20:
		left_caller = 0u;
		stage_4_opening();
		return left_caller;
	case 22:
		left_caller = 0u;
		return stage_4_play(left_caller);
	case 24:
		left_caller = 0u;
		stage_4_over();
		return left_caller;
	case 26:
		left_caller = 0u;
		return stage_4_exit(left_caller);
	case 28:
		left_caller = 0u;
		return stage_4_end_phase_4p(left_caller);
	case 30:
		left_caller = 0u;
		stage_5_setup_4p();
		return left_caller;
	case 32:
		left_caller = 0u;
		stage_5_title(u);
		return left_caller;
	case 34:
		left_caller = 0u;
		return stage_5_begin_4p(u, left_caller);
	case 36:
		left_caller = 0u;
		stage_5_opening();
		return left_caller;
	case 38:
		left_caller = 0u;
		return stage_5_play(left_caller);
	case 40:
		left_caller = 0u;
		stage_5_over();
		return left_caller;
	case 42:
		left_caller = 0u;
		return stage_5_exit_4p(left_caller);
	case 44:
		left_caller = 0u;
		stage_5_closing_scene_4p(u);
		return left_caller;
	case 46:
		left_caller = 0u;
		stage_5_end_phase(u);
		return left_caller;
	case 48:
		left_caller = 0u;
		stage_6_setup_4p();
		return left_caller;
	case 50:
		left_caller = 0u;
		stage_6_title(u);
		return left_caller;
	case 52:
		left_caller = 0u;
		return stage_6_begin_4p(u, left_caller);
	case 54:
		left_caller = 0u;
		stage_6_opening();
		return left_caller;
	case 56:
		left_caller = 0u;
		return stage_6_play(left_caller);
	case 58:
		left_caller = 0u;
		stage_6_over();
		return left_caller;
	case 60:
		left_caller = 0u;
		return stage_6_exit(left_caller);
	case 62:
		left_caller = 0u;
		stage_6_closing_scene_4p(u);
		return left_caller;
	case 64:
		left_caller = 0u;
		stage_6_end_phase(u);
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
		bonus_2_end_phase(u);
		return left_caller;
	case 78:
		left_caller = 0u;
		stage_7_setup_4p();
		return left_caller;
	case 80:
		left_caller = 0u;
		stage_7_title(u);
		return left_caller;
	case 82:
		left_caller = 0u;
		return stage_7_begin_4p(u, left_caller);
	case 84:
		left_caller = 0u;
		stage_7_opening();
		return left_caller;
	case 86:
		left_caller = 0u;
		return stage_7_play(left_caller);
	case 88:
		left_caller = 0u;
		stage_7_over();
		return left_caller;
	case 90:
		left_caller = 0u;
		return stage_7_exit(left_caller);
	case 92:
		left_caller = 0u;
		return stage_7_closing_scene_4p(u, left_caller);
	case 94:
		left_caller = 0u;
		return stage_7_end_phase(u, left_caller);
	case 96:
		left_caller = 0u;
		stage_8_setup_4p();
		return left_caller;
	case 98:
		left_caller = 0u;
		stage_8_title(u);
		return left_caller;
	case 100:
		left_caller = 0u;
		stage_8_entrance(u);
		return left_caller;
	case 102:
		left_caller = 0u;
		return stage_8_begin_4p(u, left_caller);
	case 104:
		left_caller = 0u;
		stage_8_opening_4p();
		return left_caller;
	case 106:
		left_caller = 0u;
		return stage_8_play(left_caller);
	case 108:
		left_caller = 0u;
		return stage_8_first_part_exit(left_caller);
	case 110:
		left_caller = 0u;
		return stage_8_story_4p(u, left_caller);
	case 112:
		left_caller = 0u;
		return stage_8_robot_entrance_4p(left_caller);
	case 114:
		left_caller = 0u;
		return stage_8_final_fight(left_caller);
	case 116:
		left_caller = 0u;
		stage_8_over();
		return left_caller;
	case 118:
		left_caller = 0u;
		return stage_8_exit(left_caller);
	case 120:
		left_caller = 0u;
		return stage_8_closing_scene_4p(left_caller);
	case 122:
		left_caller = 0u;
		return stage_8_objects_wait(left_caller);
	case 124:
		left_caller = 0u;
		return stage_8_end_phase(u, left_caller);
	case 126:
		left_caller = 0u;
		ending_setup();
		return left_caller;
	case -24:
		left_caller = 0u;
		stage_2_after_boss();
		return left_caller;
	case -22:
		left_caller = 0u;
		stage_2_closing_scene_4p();
		return left_caller;
	case -20:
		left_caller = 0u;
		stage_2_end_phase(u);
		return left_caller;
	case -18:
		left_caller = 0u;
		stage_3_forest_setup_4p();
		return left_caller;
	case -16:
		left_caller = 0u;
		stage_3_forest_title(u);
		return left_caller;
	case -14:
		left_caller = 0u;
		return stage_3_forest_begin_4p(u, left_caller);
	case -12:
		left_caller = 0u;
		stage_3_forest_opening();
		return left_caller;
	case -10:
		left_caller = 0u;
		return stage_3_forest_play(left_caller);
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
uint32_t step_stage_3_cemetery_2p(uint16_t u)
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
		return stage_3_cemetery_begin(u, left_caller);
	case 4:
		left_caller = 0u;
		stage_3_cemetery_opening();
		return left_caller;
	case 6:
		left_caller = 0u;
		return stage_3_cemetery_play(left_caller);
	case 8:
		left_caller = 0u;
		stage_3_cemetery_over();
		return left_caller;
	case 10:
		left_caller = 0u;
		return stage_3_cemetery_exit(left_caller);
	case 12:
		left_caller = 0u;
		return stage_3_cemetery_end_phase_2p(u, left_caller);
	case 14:
		left_caller = 0u;
		stage_4_setup_2p();
		return left_caller;
	case 16:
		left_caller = 0u;
		stage_4_title(u);
		return left_caller;
	case 18:
		left_caller = 0u;
		return stage_4_begin_2p(u, left_caller);
	case 20:
		left_caller = 0u;
		stage_4_opening();
		return left_caller;
	case 22:
		left_caller = 0u;
		return stage_4_play(left_caller);
	case 24:
		left_caller = 0u;
		stage_4_over();
		return left_caller;
	case 26:
		left_caller = 0u;
		return stage_4_exit(left_caller);
	case 28:
		left_caller = 0u;
		return stage_4_end_phase_2p(left_caller);
	case 30:
		left_caller = 0u;
		stage_5_setup_2p();
		return left_caller;
	case 32:
		left_caller = 0u;
		stage_5_title(u);
		return left_caller;
	case 34:
		left_caller = 0u;
		return stage_5_begin_2p(u, left_caller);
	case 36:
		left_caller = 0u;
		stage_5_opening();
		return left_caller;
	case 38:
		left_caller = 0u;
		return stage_5_play(left_caller);
	case 40:
		left_caller = 0u;
		stage_5_over();
		return left_caller;
	case 42:
		left_caller = 0u;
		return stage_5_exit_2p(left_caller);
	case 44:
		left_caller = 0u;
		stage_5_closing_scene_2p(u);
		return left_caller;
	case 46:
		left_caller = 0u;
		stage_5_end_phase(u);
		return left_caller;
	case 48:
		left_caller = 0u;
		stage_6_setup_2p();
		return left_caller;
	case 50:
		left_caller = 0u;
		stage_6_title(u);
		return left_caller;
	case 52:
		left_caller = 0u;
		return stage_6_begin_2p(u, left_caller);
	case 54:
		left_caller = 0u;
		stage_6_opening();
		return left_caller;
	case 56:
		left_caller = 0u;
		return stage_6_play(left_caller);
	case 58:
		left_caller = 0u;
		stage_6_over();
		return left_caller;
	case 60:
		left_caller = 0u;
		return stage_6_exit(left_caller);
	case 62:
		left_caller = 0u;
		stage_6_closing_scene_2p(u);
		return left_caller;
	case 64:
		left_caller = 0u;
		stage_6_end_phase(u);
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
		bonus_2_end_phase(u);
		return left_caller;
	case 78:
		left_caller = 0u;
		stage_7_setup_2p();
		return left_caller;
	case 80:
		left_caller = 0u;
		stage_7_title(u);
		return left_caller;
	case 82:
		left_caller = 0u;
		return stage_7_begin_2p(u, left_caller);
	case 84:
		left_caller = 0u;
		stage_7_opening();
		return left_caller;
	case 86:
		left_caller = 0u;
		return stage_7_play(left_caller);
	case 88:
		left_caller = 0u;
		stage_7_over();
		return left_caller;
	case 90:
		left_caller = 0u;
		return stage_7_exit(left_caller);
	case 92:
		left_caller = 0u;
		return stage_7_closing_scene_2p(u, left_caller);
	case 94:
		left_caller = 0u;
		return stage_7_end_phase(u, left_caller);
	case 96:
		left_caller = 0u;
		stage_8_setup_2p();
		return left_caller;
	case 98:
		left_caller = 0u;
		stage_8_title(u);
		return left_caller;
	case 100:
		left_caller = 0u;
		stage_8_entrance(u);
		return left_caller;
	case 102:
		left_caller = 0u;
		return stage_8_begin_2p(u, left_caller);
	case 104:
		left_caller = 0u;
		stage_8_opening_2p();
		return left_caller;
	case 106:
		left_caller = 0u;
		return stage_8_play(left_caller);
	case 108:
		left_caller = 0u;
		return stage_8_first_part_exit(left_caller);
	case 110:
		left_caller = 0u;
		return stage_8_story_2p(u, left_caller);
	case 112:
		left_caller = 0u;
		return stage_8_robot_entrance_2p(left_caller);
	case 114:
		left_caller = 0u;
		return stage_8_final_fight(left_caller);
	case 116:
		left_caller = 0u;
		stage_8_over();
		return left_caller;
	case 118:
		left_caller = 0u;
		return stage_8_exit(left_caller);
	case 120:
		left_caller = 0u;
		return stage_8_closing_scene_2p(left_caller);
	case 122:
		left_caller = 0u;
		return stage_8_objects_wait(left_caller);
	case 124:
		left_caller = 0u;
		return stage_8_end_phase(u, left_caller);
	case 126:
		left_caller = 0u;
		ending_setup();
		return left_caller;
	case -84:
		return step_stage_6_2p(u);
	case -82:
		return step_bonus_2_2p(u);
	case -80:
		return step_stage_7_2p(u);
	case -78:
		left_caller = 0u;
		step_story_4();
		return left_caller;
	case -76:
		return step_stage_8_2p(u);
	case -74:
		return step_ending(u);
	case -72:
		left_caller = 0u;
		portraits_start_2p(u);
		return left_caller;
	case -70:
		left_caller = 0u;
		portraits_run_2p(u);
		return left_caller;
	case -68:
		left_caller = 0u;
		portraits_wait_2p(u);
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
		story_1_run_2p(u);
		return left_caller;
	case -60:
		left_caller = 0u;
		stage_1_setup_2p();
		return left_caller;
	case -58:
		left_caller = 0u;
		stage_1_title(u);
		return left_caller;
	case -56:
		left_caller = 0u;
		return stage_1_begin(u, left_caller);
	case -54:
		left_caller = 0u;
		stage_1_opening();
		return left_caller;
	case -52:
		left_caller = 0u;
		return stage_1_play(left_caller);
	case -50:
		left_caller = 0u;
		stage_1_over();
		return left_caller;
	case -48:
		left_caller = 0u;
		return stage_1_exit(left_caller);
	case -46:
		left_caller = 0u;
		return stage_1_end_phase_2p(u, left_caller);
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
		stage_2_title(u);
		return left_caller;
	case -30:
		left_caller = 0u;
		return stage_2_begin_2p(u, left_caller);
	case -28:
		left_caller = 0u;
		stage_2_opening();
		return left_caller;
	case -26:
		left_caller = 0u;
		return stage_2_play(left_caller);
	case -24:
		left_caller = 0u;
		stage_2_after_boss();
		return left_caller;
	case -22:
		left_caller = 0u;
		stage_2_closing_scene_2p();
		return left_caller;
	case -20:
		left_caller = 0u;
		stage_2_end_phase(u);
		return left_caller;
	case -18:
		left_caller = 0u;
		stage_3_forest_setup_2p();
		return left_caller;
	case -16:
		left_caller = 0u;
		stage_3_forest_title(u);
		return left_caller;
	case -14:
		left_caller = 0u;
		return stage_3_forest_begin_2p(u, left_caller);
	case -12:
		left_caller = 0u;
		stage_3_forest_opening();
		return left_caller;
	case -10:
		left_caller = 0u;
		return stage_3_forest_play(left_caller);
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

/* The cemetery's setup: the screen and the scene's variables cleared, the sound stopped, its stage entry
   and the step's scene (no title card) */
void stage_3_cemetery_setup_4p(void)
{
	uint16_t command = 0;

	clear_sprites();
	clear_tile_layers_4p();
	reset_for_stage();
	command = 0u;
	queue_sound_always(command);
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
uint32_t stage_3_cemetery_begin(uint16_t palette_job, uint32_t left_caller)
{
	uint16_t count = 0, fill_from = 0, fill_to = 0, ignored16 = 0, ignored16_2 = 0, layer_and_columns = 0, request = 0, scroll_x = 0, scroll_y = 0;

	scroll_x = 0x10u;
	set_scroll_x(scroll_x);
	scroll_y = 0u;
	set_scroll_y(scroll_y);
	palette_request_kind = 1u;
	request = 0x880u;
	palette_job = palette_request(palette_job, request);
	palette_request_kind = 1u;
	request = 0xF86u;
	palette_job = palette_request(palette_job, request);
	palette_request_kind = 2u;
	request = 0x15u;
	palette_job = palette_request(palette_job, request);
	palette_request_kind = 2u;
	request = 0x3Bu;
	palette_job = palette_request(palette_job, request);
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
	left_caller = start_stage_objects(left_caller);
	window_bank = 0x1Fu;
	set_lines(window_bank);
	scene_load_story_settings();
	io_write8(colour_bases_back_sprites_fixed, 0x13u);
	io_write8(colour_bases_layers_a_b, 0x2Cu);
	players_present = players_playing;
	step_phase++;
	return left_caller;
}

/* The cemetery's opening, its scene's routine */
void stage_3_cemetery_opening(void)
{
	stage_opening();
}

/* A frame of the cemetery's play; when boss_arrived is set the music moves to the stage's next part */
uint32_t stage_3_cemetery_play(uint32_t left_caller)
{
	uint16_t ignored16 = 0;

	stage_play_frame(&ignored16, &left_caller);
	if (boss_arrived != 0u)
	{
		boss_arrived = 0u;
		stage_part++;
		play_stage_music();
	}
	return left_caller;
}

/* The cemetery over: the enemies cleared */
void stage_3_cemetery_over(void)
{
	stage_over();
}

/* The cemetery's players leaving */
uint32_t stage_3_cemetery_exit(uint32_t left_caller)
{
	uint32_t players_out = 0;
	uint16_t ignored16 = 0;

	stage_players_exit(&ignored16, &left_caller, &players_out);
	return left_caller;
}

/* Stage 3's closing story script for the actor (bank 1F) until it clears scene_running; then the sound
   stopped and the next step */
uint32_t stage_3_cemetery_end_phase_4p(uint16_t u, uint32_t left_caller)
{
	uint16_t command = 0;

	scene_running = 1u;
	run_list_1_objects(&u, &left_caller);
	u = run_child_objects_4p(u);
	window_bank = 0x1Fu;
	set_lines(window_bank);
	u = story_stage_3_end(u);
	if (scene_running != 0u)
	{
		window_bank = 0x13u;
		set_lines(window_bank);
		stage_scroll(u);
		update_players_4p();
		return left_caller;
	}
	command = 0u;
	queue_sound_always(command);
	game_step++;
	step_phase = 0u;
	step_subphase = 0u;
	step_countdown = 0u;
	window_bank = 0x13u;
	set_lines(window_bank);
	stage_scroll(u);
	update_players_4p();
	return left_caller;
}

/* Stage 3's closing story script for the actor (bank 1F) until it clears scene_running; then the sound
   stopped and the next step */
uint32_t stage_3_cemetery_end_phase_2p(uint16_t u, uint32_t left_caller)
{
	uint16_t command = 0;

	scene_running = 1u;
	run_list_1_objects(&u, &left_caller);
	u = run_child_objects_2p(u);
	window_bank = 0x1Fu;
	set_lines(window_bank);
	u = story_stage_3_end(u);
	if (scene_running != 0u)
	{
		window_bank = 0x13u;
		set_lines(window_bank);
		stage_scroll(u);
		request_absent_player_palettes();
		return left_caller;
	}
	command = 0u;
	queue_sound_always(command);
	game_step++;
	step_phase = 0u;
	step_subphase = 0u;
	step_countdown = 0u;
	window_bank = 0x13u;
	set_lines(window_bank);
	stage_scroll(u);
	request_absent_player_palettes();
	return left_caller;
}
