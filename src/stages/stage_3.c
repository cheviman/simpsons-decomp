/**
 *    Name:        stages/stage_3.c
 *    Description: stage 3: the forest, then the Springfield Discount Cemetery
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Step 6, stage 3's first part (the forest, map scene 86), by step_phase */
uint32_t step_stage_3_forest(uint16_t controls_port)
{
	uint32_t left_caller = 0;

	switch ((int8_t)(uint8_t)((uint32_t)ram.step_phase << 1))
	{
	case 0:
		left_caller = 0u;
		stage_3_forest_setup();
		return left_caller;
	case 2:
		left_caller = 0u;
		stage_3_forest_title(controls_port);
		return left_caller;
	case 4:
		left_caller = 0u;
		return stage_3_forest_begin(controls_port, left_caller);
	case 6:
		left_caller = 0u;
		stage_3_forest_opening();
		return left_caller;
	case 8:
		left_caller = 0u;
		return stage_3_forest_play(left_caller);
	case 10:
		left_caller = 0u;
		return stage_3_forest_cleared(left_caller);
	case 12:
		left_caller = 0u;
		stage_3_forest_over();
		return left_caller;
	case 14:
		left_caller = 0u;
		return stage_3_forest_exit(left_caller);
	case 16:
		return stage_3_forest_end_phase();
	}
	unreachable();
}

/* The forest's setup: the gauges hidden, the screen and the scene's variables cleared, the sound
   stopped, its stage entry and the step's scene */
void stage_3_forest_setup(void)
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
	ram.stage_record_entry = stage_slots[3].record;
	set_step_scene();
	ram.step_phase++;
}

/* Stage 3's title card, run by bank 13 */
void stage_3_forest_title(uint16_t controls_port)
{
	ram.window_bank = 0x13u;
	set_lines(ram.window_bank);
	stage_title_card(controls_port);
}

/* The forest's start: its palettes and palette effect, scroll and music, map scene 86 on both layers,
   its spawns and objects, stage_players */
uint32_t stage_3_forest_begin(uint16_t palette_job, uint32_t left_caller)
{
	uint16_t ignored16 = 0, ignored16_2 = 0, layer_and_columns = 0, request = 0, scroll_x = 0, scroll_y = 0;

	scroll_x = 0u;
	set_scroll_x(scroll_x);
	scroll_y = 0u;
	set_scroll_y(scroll_y);
	ram.palette_request_kind = 1u;
	request = 0xF85u;
	palette_job = palette_request(palette_job, request);
	ram.palette_request_kind = 2u;
	request = 0u;
	palette_request(palette_job, request);
	play_stage_music();
	io_write8(colour_bases_back_sprites_fixed, 0x3Fu);
	io_write8(colour_bases_layers_a_b, 0x36u);
	ram.map_scene = 0x86u;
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

/* The forest's opening, its scene's routine */
void stage_3_forest_opening(void)
{
	stage_opening();
}

/* A frame of the forest's play; on stage_cue a white flash with a tile picture, the second object list
   cleared and the next phase */
uint32_t stage_3_forest_play(uint32_t left_caller)
{
	uint8_t picture_number = 0;
	uint16_t effect_then_picture = 0, palette_job = 0;

	stage_play_frame(&palette_job, &left_caller);
	if (ram.stage_cue == 0u)
		return left_caller;
	ram.stage_cue_timer = 8u;
	ram.palette_request_kind = 6u;
	effect_then_picture = 0xE08u;
	palette_request(palette_job, effect_then_picture);
	picture_number = 0u;
	draw_tile_picture(picture_number);
	clear_list_1_objects();
	ram.step_phase++;
	return left_caller;
}

/* A frame of the forest's play after the flash: the picture erased after stage_cue_timer's frames; with
   boss_beaten the stage is over and the next phase starts */
uint32_t stage_3_forest_cleared(uint32_t left_caller)
{
	uint8_t picture_number = 0;
	uint16_t ignored16 = 0;
	uint8_t cue_wait = 0;

	stage_play_frame(&ignored16, &left_caller);
	if (ram.stage_cue != 0u)
	{
		cue_wait = ram.stage_cue_timer;
		ram.stage_cue_timer = cue_wait - 1u;
		if (cue_wait != 1u)
		{
			if (ram.boss_beaten != 0u)
			{
				ram.players_stop_request = 1u;
				ram.step_phase++;
			}
			update_players();
			return left_caller;
		}
		picture_number = 0x80u;
		draw_tile_picture(picture_number);
		ram.stage_cue = 0u;
	}
	if (ram.boss_beaten != 0u)
	{
		ram.players_stop_request = 1u;
		ram.step_phase++;
	}
	update_players();
	return left_caller;
}

/* The forest over: its end music, the enemies cleared */
void stage_3_forest_over(void)
{
	uint16_t command = 0;

	command = 0x9400u;
	queue_sound_unless_attract(command);
	clear_enemy_objects();
	ram.step_phase++;
	update_players();
}

/* The forest's players leaving, with the hits */
uint32_t stage_3_forest_exit(uint32_t left_caller)
{
	uint32_t players_out = 0;

	stage_players_exit(&left_caller, &players_out);
	check_collisions();
	update_players();
	return left_caller;
}

/* The forest's end: three object lists run until one of their objects clears scene_running; then the
   sound stopped, the sprites cleared and the next step (the cemetery) */
uint32_t stage_3_forest_end_phase(void)
{
	uint16_t cleared_steps = 0, command = 0, ignored16 = 0;
	uint32_t ignored = 0, left_caller = 0;

	ram.scene_running = 1u;
	run_list_1_objects(&ignored16, &ignored);
	run_child_objects(OBJECT(ignored16));
	run_stage_event();
	if (ram.scene_running != 0u)
	{
		check_collisions();
		update_players();
		left_caller = 0u;
		return left_caller;
	}
	command = 0u;
	queue_sound_always(command);
	clear_sprites();
	ram.game_step++;
	cleared_steps = 0u;
	ram.step_phase = 0u;
	return stage_3_forest_end_phase_tail(cleared_steps);
}

/* The end of stage_3_forest_end_phase: step_subphase cleared, the hits and the players' handling */
uint32_t stage_3_forest_end_phase_tail(uint16_t subphase_and_countdown)
{
	uint32_t left_caller = 0;

	ram.step_subphase = (uint8_t)(subphase_and_countdown >> 8u);
	ram.step_countdown = (uint8_t)subphase_and_countdown;
	check_collisions();
	update_players();
	left_caller = 1u;
	return left_caller;
}

/* Step 7, stage 3's second part (the Springfield Discount Cemetery, map scene 87), by step_phase */
uint32_t step_stage_3_cemetery(uint16_t controls_port, uint32_t left_caller)
{
	switch ((int8_t)(uint8_t)((uint32_t)ram.step_phase << 1))
	{
	case 0:
		stage_3_cemetery_setup();
		return left_caller;
	case 2:
		return stage_3_cemetery_begin(controls_port, left_caller);
	case 4:
		stage_3_cemetery_opening();
		return left_caller;
	case 6:
		return stage_3_cemetery_play(left_caller);
	case 8:
		stage_3_cemetery_over();
		return left_caller;
	case 10:
		return stage_3_cemetery_exit(left_caller);
	case 12:
		return stage_3_cemetery_end_phase(left_caller);
	}
	unreachable();
}

/* The cemetery's setup: the screen and the scene's variables cleared, the sound stopped, its stage entry
   and the step's scene (no title card) */
void stage_3_cemetery_setup(void)
{
	uint16_t command = 0;

	clear_sprites();
	clear_tile_layers();
	reset_for_stage();
	command = 0u;
	queue_sound_always(command);
	ram.window_bank = 0x13u;
	set_lines(ram.window_bank);
	ram.stage_record_entry = stage_slots[4].record;
	set_step_scene();
	ram.step_phase++;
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
	ram.palette_request_kind = 1u;
	request = 0x880u;
	palette_job = palette_request(palette_job, request);
	ram.palette_request_kind = 1u;
	request = 0xF86u;
	palette_job = palette_request(palette_job, request);
	ram.palette_request_kind = 2u;
	request = 0x15u;
	palette_job = palette_request(palette_job, request);
	ram.palette_request_kind = 2u;
	request = 0x3Bu;
	palette_job = palette_request(palette_job, request);
	ram.window_bank = 0x13u;
	set_lines(ram.window_bank);
	stage_start_colour_cycles(palette_job);
	play_stage_music();
	fill_from = ADDRESS(&ram.floor_map);
	fill_to = 0x4001u;
	ram.floor_map = 0xFFu;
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
	ram.map_scene = 0x87u;
	ram.map_area = 0u;
	set_area_tile_banks();
	layer_and_columns = 0x26u;
	draw_layer_columns(layer_and_columns, &ignored16, &ignored16_2);
	layer_and_columns = 0x126u;
	draw_layer_columns_with_floor_map(layer_and_columns);
	ram.in_cemetery = 1u;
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
	if (ram.boss_arrived != 0u)
	{
		ram.boss_arrived = 0u;
		ram.stage_part++;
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

	stage_players_exit(&left_caller, &players_out);
	return left_caller;
}

/* Stage 3's closing story script for the actor (bank 1F) until it clears scene_running; then the sound
   stopped and the next step */
uint32_t stage_3_cemetery_end_phase(uint32_t left_caller)
{
	uint16_t command = 0, ignored16 = 0;

	ram.scene_running = 1u;
	run_list_1_objects(&ignored16, &left_caller);
	run_child_objects(OBJECT(ignored16));
	ram.window_bank = 0x1Fu;
	set_lines(ram.window_bank);
	story_stage_3_end();
	if (ram.scene_running != 0u)
	{
		ram.window_bank = 0x13u;
		set_lines(ram.window_bank);
		stage_scroll(ignored16);
		update_players();
		return left_caller;
	}
	command = 0u;
	queue_sound_always(command);
	ram.game_step++;
	ram.step_phase = 0u;
	ram.step_subphase = 0u;
	ram.step_countdown = 0u;
	ram.window_bank = 0x13u;
	set_lines(ram.window_bank);
	stage_scroll(ignored16);
	update_players();
	return left_caller;
}
