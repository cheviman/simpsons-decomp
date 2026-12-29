/**
 *    Name:        stages/stage_5.c
 *    Description: stage 5, Springfield Butte
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Step 9, stage 5 (Springfield Butte), by step_phase */
uint32_t step_stage_5(uint16_t controls_port, uint32_t left_caller)
{
	switch ((int8_t)(uint8_t)((uint32_t)ram.step_phase << 1))
	{
	case 0:
		stage_5_setup();
		return left_caller;
	case 2:
		stage_5_title(controls_port);
		return left_caller;
	case 4:
		return stage_5_begin(controls_port, left_caller);
	case 6:
		stage_5_opening();
		return left_caller;
	case 8:
		return stage_5_play(left_caller);
	case 10:
		stage_5_over();
		return left_caller;
	case 12:
		return stage_5_exit(left_caller);
	case 14:
		stage_5_closing_scene();
		return left_caller;
	case 16:
		stage_5_end_phase(controls_port);
		return left_caller;
	}
	unreachable();
}

/* Stage 5's setup: the gauges hidden, the screen and the scene's variables cleared, the sound stopped,
   its stage entry and the step's scene */
void stage_5_setup(void)
{
	uint16_t command = 0;

	ram.gauges_shown = 0u;
	clear_sprites();
	clear_tile_layers();
	reset_for_stage();
	command = 0u;
	queue_sound_always(command);
	ram.window_bank = 0x13u;
	set_lines(ram.window_bank);
	ram.stage_record_entry = stage_slots[6].record;
	set_step_scene();
	ram.step_phase++;
}

/* Stage 5's title card, run by bank 13 */
void stage_5_title(uint16_t controls_port)
{
	ram.window_bank = 0x13u;
	set_lines(ram.window_bank);
	stage_title_card(controls_port);
}

/* Stage 5's start: its palettes and palette effect, scroll and music, map scene 89 on both layers, its
   spawns and objects, stage_players */
uint32_t stage_5_begin(uint16_t palette_job, uint32_t left_caller)
{
	uint16_t ignored16 = 0, ignored16_2 = 0, layer_and_columns = 0, request = 0, scroll_x = 0, scroll_y = 0;

	scroll_x = 0u;
	set_scroll_x(scroll_x);
	scroll_y = 0u;
	set_scroll_y(scroll_y);
	ram.palette_request_kind = 1u;
	request = 0xF88u;
	palette_job = palette_request(palette_job, request);
	ram.palette_request_kind = 2u;
	request = 0xFu;
	palette_request(palette_job, request);
	play_stage_music();
	io_write8(colour_bases_back_sprites_fixed, 0x3Fu);
	io_write8(colour_bases_layers_a_b, 0x36u);
	ram.map_scene = 0x89u;
	ram.map_area = 0u;
	set_area_tile_banks();
	layer_and_columns = 0x2Cu;
	draw_layer_columns_with_floor_map(layer_and_columns);
	layer_and_columns = 0x12Cu;
	draw_layer_columns(layer_and_columns, &ignored16, &ignored16_2);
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

/* Stage 5's opening, its scene's routine */
void stage_5_opening(void)
{
	stage_opening();
}

/* A frame of stage 5's play; when boss_arrived is set the music moves to the stage's next part */
uint32_t stage_5_play(uint32_t left_caller)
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

/* Stage 5 over: the enemies cleared */
void stage_5_over(void)
{
	stage_over();
}

/* Stage 5's players leaving; when they are out, stage_record_entry moves to its next entry */
uint32_t stage_5_exit(uint32_t left_caller)
{
	uint32_t players_out = 0;

	stage_players_exit(&left_caller, &players_out);
	if (players_out)
		ram.stage_record_entry += 4u;
	update_players();
	return left_caller;
}

/* Stage 5's closing story script for the actor (bank 1F) until it clears scene_running */
void stage_5_closing_scene(void)
{
	ram.scene_running = 1u;
	ram.window_bank = 0x1Fu;
	set_lines(ram.window_bank);
	story_stage_5_end();
	if (ram.scene_running == 0u)
	{
		ram.scene_running = 1u;
		ram.step_phase++;
	}
	ram.window_bank = 0x13u;
	set_lines(ram.window_bank);
	stage_scroll(0u);
	update_players();
}

/* Stage 5's end, the players walking off (bank 12), which a button skips after F0 frames; then the next
   step */
void stage_5_end_phase(uint16_t controls_port)
{
	uint32_t skipped = 0;
	uint8_t b = 0;
	uint16_t command = 0, wait = 0;

	wait = 0xF000u | b;
	skipped = check_skip(wait);
	if (skipped)
	{
		command = 0u;
		queue_sound_always(command);
		ram.game_step++;
		ram.step_phase = 0u;
		ram.step_subphase = 0u;
		ram.step_countdown = 0u;
		return;
	}
	ram.scene_running = 1u;
	ram.window_bank = 0x12u;
	set_lines(ram.window_bank);
	stage_5_end(controls_port);
	if (ram.scene_running != 0u)
		return;
	command = 0u;
	queue_sound_always(command);
	ram.game_step++;
	ram.step_phase = 0u;
	ram.step_subphase = 0u;
	ram.step_countdown = 0u;
}
