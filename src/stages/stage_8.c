/**
 *    Name:        stages/stage_8.c
 *    Description: stage 8, the Springfield Nuclear Power Plant
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Step 15, stage 8 (the Springfield Nuclear Power Plant), by step_phase */
uint32_t step_stage_8(uint16_t controls_port, uint32_t left_caller)
{
	switch ((int8_t)(uint8_t)((uint32_t)ram.step_phase << 1))
	{
	case 0:
		stage_8_setup();
		return left_caller;
	case 2:
		stage_8_title(controls_port);
		return left_caller;
	case 4:
		stage_8_entrance(controls_port);
		return left_caller;
	case 6:
		return stage_8_begin(controls_port, left_caller);
	case 8:
		stage_8_opening();
		return left_caller;
	case 10:
		return stage_8_play(left_caller);
	case 12:
		return stage_8_first_part_exit(left_caller);
	case 14:
		return stage_8_story(left_caller);
	case 16:
		return stage_8_robot_entrance(left_caller);
	case 18:
		return stage_8_final_fight(left_caller);
	case 20:
		stage_8_over();
		return left_caller;
	case 22:
		return stage_8_exit(left_caller);
	case 24:
		return stage_8_closing_scene(left_caller);
	case 26:
		return stage_8_objects_wait(left_caller);
	case 28:
		return stage_8_end_phase(controls_port, left_caller);
	}
	unreachable();
}

/* Stage 8's setup: the gauges hidden, the screen and the scene's variables cleared, the sound stopped,
   its stage entry, the step's scene and stage_players */
void stage_8_setup(void)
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
	ram.stage_record_entry = stage_slots[8].record;
	set_step_scene();
	ram.players_present = ram.players_playing;
	ram.step_phase++;
}

/* Stage 8's title card, run by bank 13 */
void stage_8_title(uint16_t controls_port)
{
	ram.window_bank = 0x13u;
	set_lines(ram.window_bank);
	stage_title_card(controls_port);
}

/* Stage 8's first scene (bank 12) until it clears scene_running */
void stage_8_entrance(uint16_t controls_port)
{
	ram.scene_running = 1u;
	ram.window_bank = 0x12u;
	set_lines(ram.window_bank);
	stage_8_start(controls_port);
	if (ram.scene_running == 0u)
		ram.step_phase++;
}

/* Stage 8's start: its palettes and palette effects, scroll and music, map scene 8D's area 1 on both
   layers, its spawns and objects */
uint32_t stage_8_begin(uint16_t palette_job, uint32_t left_caller)
{
	uint16_t ignored16 = 0, ignored16_2 = 0, layer_and_columns = 0, request = 0, scroll_x = 0, scroll_y = 0;

	scroll_x = 0u;
	set_scroll_x(scroll_x);
	scroll_y = 0u;
	set_scroll_y(scroll_y);
	ram.palette_request_kind = 1u;
	request = 0x880u;
	palette_job = palette_request(palette_job, request);
	ram.palette_request_kind = 1u;
	request = 0xF8Eu;
	palette_job = palette_request(palette_job, request);
	ram.palette_request_kind = 1u;
	request = 0x892u;
	palette_job = palette_request(palette_job, request);
	ram.palette_request_kind = 2u;
	request = 0x3Du;
	palette_job = palette_request(palette_job, request);
	ram.palette_request_kind = 2u;
	request = 0x3Eu;
	palette_request(palette_job, request);
	play_stage_music();
	io_write8(colour_bases_back_sprites_fixed, 0x3Fu);
	io_write8(colour_bases_layers_a_b, 0x36u);
	ram.map_scene = 0x8Du;
	ram.map_area = 1u;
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
	ram.step_phase++;
	return left_caller;
}

/* Stage 8's opening, its scene's routine with the spawns running; when it is done the music's next part
   and both layers drawn again without their offsets */
void stage_8_opening(void)
{
	uint16_t ignored16 = 0, ignored16_2 = 0, layer_and_columns = 0;

	spawn_stage_objects();
	stage_opening();
	if (ram.scene_running != 0u)
	{
		ram.window_bank = 0x13u;
		set_lines(ram.window_bank);
		stage_scroll(ignored16_2);
		update_players();
		return;
	}
	ram.stage_part++;
	play_stage_music();
	ram.layer_a_offset_x = 0u;
	ram.layer_b_offset_x = 0u;
	ram.layer_a_offset_y = 0u;
	ram.layer_b_offset_y = 0u;
	layer_and_columns = 0x40u;
	draw_layer_columns(layer_and_columns, &ignored16, &ignored16_2);
	layer_and_columns = 0x140u;
	draw_layer_columns_with_floor_map(layer_and_columns);
	ram.window_bank = 0x13u;
	set_lines(ram.window_bank);
	stage_scroll(ignored16_2);
	update_players();
}

/* A frame of stage 8's first part; when boss_arrived is set the music moves to the stage's next part */
uint32_t stage_8_play(uint32_t left_caller)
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

/* Marks the first part over for the players' objects and runs their leaving */
uint32_t stage_8_first_part_exit(uint32_t left_caller)
{
	uint32_t players_out = 0;

	ram.players_stop_request = 1u;
	stage_players_exit(&left_caller, &players_out);
	return left_caller;
}

/* Stage 8's story after its first boss (bank 1F's actor script) until it clears scene_running; then
   stage_cue lets Mr. Burns' robot come in */
uint32_t stage_8_story(uint32_t left_caller)
{
	uint16_t ignored16 = 0;

	ram.boss_beaten = 0u;
	ram.scene_running = 1u;
	ram.window_bank = 0x1Fu;
	set_lines(ram.window_bank);
	story_burns_robot_entrance();
	if (ram.scene_running == 0u)
	{
		ram.stage_cue = 1u;
		ram.step_phase++;
	}
	run_list_1_objects(&ignored16, &left_caller);
	run_child_objects(OBJECT(ignored16));
	ram.window_bank = 0x13u;
	set_lines(ram.window_bank);
	stage_scroll(ignored16);
	update_players();
	return left_caller;
}

/* Stage 8 while Mr. Burns' robot comes in: only three object lists run (boss_arrived moves the music on)
   until it moves the phase on */
uint32_t stage_8_robot_entrance(uint32_t left_caller)
{
	uint16_t ignored16 = 0;

	if (ram.boss_arrived != 0u)
	{
		ram.boss_arrived = 0u;
		ram.stage_part++;
		play_stage_music();
	}
	run_list_1_objects(&ignored16, &left_caller);
	left_caller = run_enemies(left_caller);
	run_child_objects(OBJECT(ignored16));
	update_players();
	return left_caller;
}

/* A frame of stage 8's fight with Mr. Burns' robot; boss_arrived moves the music to the next part */
uint32_t stage_8_final_fight(uint32_t left_caller)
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

/* Stage 8 over: the enemies cleared */
void stage_8_over(void)
{
	stage_over();
}

/* Stage 8's players leaving */
uint32_t stage_8_exit(uint32_t left_caller)
{
	uint32_t players_out = 0;

	stage_players_exit(&left_caller, &players_out);
	return left_caller;
}

/* Stage 8's closing story script for the actor (bank 1F) until it clears scene_running */
uint32_t stage_8_closing_scene(uint32_t left_caller)
{
	uint16_t ignored16 = 0;

	ram.scene_running = 1u;
	ram.window_bank = 0x1Fu;
	set_lines(ram.window_bank);
	story_stage_8_end();
	run_list_1_objects(&ignored16, &left_caller);
	run_child_objects(OBJECT(ignored16));
	if (ram.scene_running == 0u)
		ram.step_phase++;
	ram.window_bank = 0x13u;
	set_lines(ram.window_bank);
	stage_scroll(ignored16);
	update_players();
	return left_caller;
}

/* Only two object lists run, until one of their objects moves the phase on */
uint32_t stage_8_objects_wait(uint32_t left_caller)
{
	uint16_t ignored16 = 0;

	run_list_1_objects(&ignored16, &left_caller);
	run_child_objects(OBJECT(ignored16));
	return left_caller;
}

/* Stage 8's end (bank 12) until it clears scene_running; then the next step, the ending */
uint32_t stage_8_end_phase(uint16_t controls_port, uint32_t left_caller)
{
	uint16_t ignored16 = 0;

	ram.scene_running = 1u;
	ram.window_bank = 0x12u;
	set_lines(ram.window_bank);
	stage_8_end(controls_port);
	run_list_1_objects(&ignored16, &left_caller);
	run_child_objects(OBJECT(ignored16));
	if (ram.scene_running == 0u)
	{
		ram.game_step++;
		ram.step_phase = 0u;
		ram.step_subphase = 0u;
		ram.step_countdown = 0u;
	}
	return left_caller;
}
