/**
 *    Name:        stages/stage_1.c
 *    Description: stage 1, downtown Springfield
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Step 2, stage 1 (downtown Springfield), by step_phase */
uint32_t step_stage_1(uint16_t controls_port, uint32_t left_caller)
{
	switch ((int8_t)(uint8_t)((uint32_t)ram.step_phase << 1))
	{
	case 0:
		stage_1_setup();
		return left_caller;
	case 2:
		stage_1_title(controls_port);
		return left_caller;
	case 4:
		return stage_1_begin(controls_port, left_caller);
	case 6:
		stage_1_opening();
		return left_caller;
	case 8:
		return stage_1_play(left_caller);
	case 10:
		stage_1_over();
		return left_caller;
	case 12:
		return stage_1_exit(left_caller);
	case 14:
		return stage_1_end_phase(left_caller);
	}
	unreachable();
}

/* Stage 1's setup: the gauges hidden, the sprites, the scene's variables and the tile layers cleared,
   the sound stopped, its stage entry and the step's scene */
void stage_1_setup(void)
{
	uint16_t command = 0;

	ram.gauges_shown = 0u;
	clear_sprites();
	reset_for_stage();
	command = 0u;
	queue_sound(command);
	clear_tile_layers();
	ram.window_bank = 0x13u;
	set_lines(ram.window_bank);
	ram.stage_record_entry = stage_slots[0].record;
	set_step_scene();
	ram.step_phase++;
}

/* Stage 1's title card (STAGE 1 DOWNTOWN SPRINGFIELD), run by bank 13 */
void stage_1_title(uint16_t controls_port)
{
	ram.window_bank = 0x13u;
	set_lines(ram.window_bank);
	stage_title_card(controls_port);
}

/* Stage 1's start: its palettes, scroll and music, map scene 82 on both layers, its spawns and objects,
   stage_players */
uint32_t stage_1_begin(uint16_t palette_job, uint32_t left_caller)
{
	uint16_t ignored16 = 0, ignored16_2 = 0, layer_and_columns = 0, request = 0, scroll_x = 0, scroll_y = 0;

	ram.palette_request_kind = 1u;
	request = 0xF81u;
	palette_request(palette_job, request);
	scroll_x = 0u;
	set_scroll_x(scroll_x);
	scroll_y = 0x10u;
	set_scroll_y(scroll_y);
	play_stage_music();
	io_write8(colour_bases_back_sprites_fixed, 0x3Fu);
	io_write8(colour_bases_layers_a_b, 0x36u);
	ram.map_scene = 0x82u;
	ram.map_area = 0u;
	set_area_tile_banks();
	layer_and_columns = 0x2Cu;
	draw_layer_columns(layer_and_columns, &ignored16, &ignored16_2);
	layer_and_columns = 0x12Cu;
	draw_layer_columns_with_floor_map(layer_and_columns);
	left_caller = start_stage_objects(left_caller);
	ram.window_bank = 0x1Fu;
	set_lines(ram.window_bank);
	scene_load_story_settings();
	io_write8(colour_bases_back_sprites_fixed, 0x13u);
	io_write8(colour_bases_layers_a_b, 0x2Cu);
	ram.players_present = ram.players_playing;
	ram.step_phase++;
	return left_caller;
}

/* Stage 1's opening, its scene's routine */
void stage_1_opening(void)
{
	stage_opening();
}

/* A frame of stage 1's play; when boss_arrived is set the music moves to the stage's next part */
uint32_t stage_1_play(uint32_t left_caller)
{
	uint16_t ignored16 = 0;

	stage_play_frame(&ignored16, &left_caller);
	if (ram.boss_arrived != 0u)
	{
		ram.boss_arrived = 0u;
		ram.stage_part++;
		play_stage_music();
	}
	return left_caller;
}

/* Stage 1 over: the enemies cleared */
void stage_1_over(void)
{
	stage_over();
}

/* Stage 1's players leaving */
uint32_t stage_1_exit(uint32_t left_caller)
{
	uint32_t players_out = 0;

	stage_players_exit(&left_caller, &players_out);
	return left_caller;
}

/* Stage 1's closing scene (bank 1F's actor script and bank 12's) until scene_running is cleared, then
   the sound stopped, the sprites cleared and the next step */
uint32_t stage_1_end_phase(uint32_t left_caller)
{
	uint16_t command = 0, ignored16 = 0;

	run_list_1_objects(&ignored16, &left_caller);
	run_child_objects(OBJECT(ignored16));
	ram.window_bank = 0x1Fu;
	set_lines(ram.window_bank);
	story_stage_1_end();
	ram.scene_running = 1u;
	ram.window_bank = 0x12u;
	set_lines(ram.window_bank);
	stage_1_end();
	if (ram.scene_running != 0u)
	{
		check_collisions();
		ram.window_bank = 0x13u;
		set_lines(ram.window_bank);
		stage_scroll(ignored16);
		update_players();
		return left_caller;
	}
	command = 0u;
	queue_sound_always(command);
	clear_sprites();
	ram.game_step++;
	ram.step_phase = 0u;
	ram.step_subphase = 0u;
	ram.step_countdown = 0u;
	check_collisions();
	ram.window_bank = 0x13u;
	set_lines(ram.window_bank);
	stage_scroll(ignored16);
	update_players();
	return left_caller;
}
