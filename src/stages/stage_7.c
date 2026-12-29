/**
 *    Name:        stages/stage_7.c
 *    Description: stage 7, Channel 6
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Step 13, stage 7 (Channel 6), by step_phase */
uint32_t step_stage_7(uint16_t controls_port, uint32_t left_caller)
{
	switch ((int8_t)(uint8_t)((uint32_t)ram.step_phase << 1))
	{
	case 0:
		stage_7_setup();
		return left_caller;
	case 2:
		stage_7_title(controls_port);
		return left_caller;
	case 4:
		return stage_7_begin(controls_port, left_caller);
	case 6:
		stage_7_opening();
		return left_caller;
	case 8:
		return stage_7_play(left_caller);
	case 10:
		stage_7_over();
		return left_caller;
	case 12:
		return stage_7_exit(left_caller);
	case 14:
		return stage_7_closing_scene(left_caller);
	case 16:
		return stage_7_end_phase(controls_port, left_caller);
	}
	unreachable();
}

/* Stage 7's setup: the gauges hidden, the screen and the scene's variables cleared, the sound stopped,
   its stage entry and the step's scene */
void stage_7_setup(void)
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
	ram.stage_record_entry = stage_slots[7].record;
	set_step_scene();
	ram.step_phase++;
}

/* Stage 7's title card, run by bank 13 */
void stage_7_title(uint16_t controls_port)
{
	ram.window_bank = 0x13u;
	set_lines(ram.window_bank);
	stage_title_card(controls_port);
}

/* Stage 7's start: the scroll, then the rest of it in stage_7_begin_scene */
uint32_t stage_7_begin(uint16_t palette_job, uint32_t left_caller)
{
	uint16_t scroll_x = 0, scroll_y = 0;

	scroll_x = 0u;
	set_scroll_x(scroll_x);
	scroll_y = 0u;
	set_scroll_y(scroll_y);
	return stage_7_begin_scene(palette_job, left_caller);
}

/* The rest of stage 7's start: its palettes and palette effect, music, map scene 8C on both layers, its
   spawns and objects, stage_players */
uint32_t stage_7_begin_scene(uint16_t palette_job, uint32_t left_caller)
{
	uint16_t ignored16 = 0, ignored16_2 = 0, layer_and_columns = 0, request = 0;

	ram.palette_request_kind = 1u;
	request = 0xF8Du;
	palette_job = palette_request(palette_job, request);
	ram.palette_request_kind = 2u;
	request = 0x29u;
	palette_request(palette_job, request);
	play_stage_music();
	io_write8(colour_bases_back_sprites_fixed, 0x3Fu);
	io_write8(colour_bases_layers_a_b, 0x36u);
	ram.map_scene = 0x8Cu;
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

/* Stage 7's opening, its scene's routine */
void stage_7_opening(void)
{
	stage_opening();
}

/* A frame of stage 7's play; when boss_arrived is set the music moves to the stage's next part */
uint32_t stage_7_play(uint32_t left_caller)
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

/* Stage 7 over: the enemies cleared */
void stage_7_over(void)
{
	stage_over();
}

/* Stage 7's players leaving; when they are out, stage_record_entry moves to its next entry */
uint32_t stage_7_exit(uint32_t left_caller)
{
	uint32_t players_out = 0;

	stage_players_exit(&left_caller, &players_out);
	if (players_out)
		ram.stage_record_entry += 4u;
	return left_caller;
}

/* Stage 7's closing scene (bank 12 and the actor's story script) until it clears scene_running; then
   18E0-18FF cleared */
uint32_t stage_7_closing_scene(uint32_t left_caller)
{
	uint16_t clear_from = 0, clear_to = 0, last_object = 0;

	ram.scene_running = 1u;
	ram.window_bank = 0x12u;
	set_lines(ram.window_bank);
	stage_7_scene();
	ram.window_bank = 0x1Fu;
	set_lines(ram.window_bank);
	story_stage_7_end();
	run_list_1_objects(&last_object, &left_caller);
	run_child_objects(OBJECT(last_object));
	if (ram.scene_running != 0u)
	{
		ram.window_bank = 0x13u;
		set_lines(ram.window_bank);
		stage_scroll(last_object);
		update_players();
		return left_caller;
	}
	clear_from = ADDRESS(&ram.scene_state);
	clear_to = ADDRESS(&ram.scene_substate);
	ram.scene_state = 0u;
	last_object = 0x1Fu;
	while (last_object != 0u)
	{
		mem_write8(clear_to, mem_read8(clear_from));
		clear_from++;
		clear_to++;
		last_object--;
	}
	ram.step_phase++;
	ram.window_bank = 0x13u;
	set_lines(ram.window_bank);
	stage_scroll(last_object);
	update_players();
	return left_caller;
}

/* Stage 7's end (bank 12) until it clears scene_running; then the next step and the background colour
   reset */
uint32_t stage_7_end_phase(uint16_t controls_port, uint32_t left_caller)
{
	uint16_t request = 0;

	ram.scene_running = 1u;
	ram.window_bank = 0x12u;
	set_lines(ram.window_bank);
	controls_port = stage_7_end(controls_port);
	run_list_1_objects(&controls_port, &left_caller);
	controls_port = run_child_objects(OBJECT(controls_port));
	if (ram.scene_running == 0u)
	{
		ram.game_step++;
		ram.step_phase = 0u;
		ram.step_subphase = 0u;
		ram.step_countdown = 0u;
		ram.palette_request_kind = 3u;
		request = 0u;
		palette_request(controls_port, request);
	}
	return left_caller;
}
