/**
 *    Name:        stages/stage_6.c
 *    Description: stage 6, Dreamland
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Step 11, stage 6 (Dreamland), by step_phase */
uint32_t step_stage_6(uint16_t controls_port, uint32_t left_caller)
{
	switch ((int8_t)(uint8_t)((uint32_t)ram.step_phase << 1))
	{
	case 0:
		stage_6_setup();
		return left_caller;
	case 2:
		stage_6_title(controls_port);
		return left_caller;
	case 4:
		return stage_6_begin(controls_port, left_caller);
	case 6:
		stage_6_opening();
		return left_caller;
	case 8:
		return stage_6_play(left_caller);
	case 10:
		stage_6_over();
		return left_caller;
	case 12:
		return stage_6_exit(left_caller);
	case 14:
		stage_6_closing_scene(controls_port);
		return left_caller;
	case 16:
		stage_6_end_phase(controls_port);
		return left_caller;
	}
	unreachable();
}

/* Stage 6's setup: the gauges hidden, the screen and the scene's variables cleared, the sound stopped,
   its stage entry and the step's scene */
void stage_6_setup(void)
{
	uint16_t command = 0;
	uint8_t discarded_read = 0;

	ram.gauges_shown = 0u;
	clear_sprites();
	clear_tile_layers();
	reset_for_stage();
	command = 0u;
	queue_sound_always(command);
	ram.window_bank = 0x13u;
	set_lines(ram.window_bank);
	ram.stage_record_entry = stage_slots[9].record;
	set_step_scene();
	discarded_read = io_read8(tile_chip_scroll_control);
	io_write8(tile_chip_scroll_control, 0u);
	ram.step_phase++;
}

/* Stage 6's title card, run by bank 13 */
void stage_6_title(uint16_t controls_port)
{
	ram.window_bank = 0x13u;
	set_lines(ram.window_bank);
	stage_title_card(controls_port);
}

/* Stage 6's start: its palettes, scroll and music, map scene 8A on both layers, the K052109's 1C80 set
   to 3, bank 12's start, its spawns and objects, stage_players */
uint32_t stage_6_begin(uint16_t palette_job, uint32_t left_caller)
{
	uint16_t ignored16 = 0, ignored16_2 = 0, layer_and_columns = 0, request = 0, scroll_x = 0, scroll_y = 0;

	scroll_x = 0u;
	set_scroll_x(scroll_x);
	scroll_y = 0u;
	set_scroll_y(scroll_y);
	ram.palette_request_kind = 1u;
	request = 0xF8Bu;
	palette_request(palette_job, request);
	play_stage_music();
	io_write8(colour_bases_back_sprites_fixed, 0x3Fu);
	io_write8(colour_bases_layers_a_b, 0x36u);
	ram.map_scene = 0x8Au;
	ram.map_area = 0u;
	set_area_tile_banks();
	layer_and_columns = 0x40u;
	draw_layer_columns(layer_and_columns, &ignored16, &ignored16_2);
	layer_and_columns = 0x12Cu;
	draw_layer_columns_with_floor_map(layer_and_columns);
	left_caller = start_stage_objects(left_caller);
	ram.window_bank = 0x1Fu;
	set_lines(ram.window_bank);
	scene_load_story_settings();
	io_write8(tile_chip_scroll_control, 3u);
	ram.window_bank = 0x12u;
	set_lines(ram.window_bank);
	dream_wave_draw();
	io_write8(colour_bases_back_sprites_fixed, 0x13u);
	io_write8(colour_bases_layers_a_b, 0x2Cu);
	ram.players_present = ram.players_playing;
	ram.step_phase++;
	return left_caller;
}

/* Stage 6's opening, its scene's routine, with bank 13's frame work */
void stage_6_opening(void)
{
	stage_opening();
	ram.window_bank = 0x13u;
	set_lines(ram.window_bank);
	stage_scroll(0u);
}

/* A frame of stage 6's play; when boss_arrived is set the music moves to the stage's next part */
uint32_t stage_6_play(uint32_t left_caller)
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

/* Stage 6 over: the enemies cleared */
void stage_6_over(void)
{
	stage_over();
	ram.window_bank = 0x13u;
	set_lines(ram.window_bank);
	stage_scroll(0u);
}

/* Stage 6's players leaving */
uint32_t stage_6_exit(uint32_t left_caller)
{
	uint32_t players_out = 0;

	stage_players_exit(&left_caller, &players_out);
	ram.window_bank = 0x13u;
	set_lines(ram.window_bank);
	stage_scroll(0u);
	return left_caller;
}

/* Stage 6's closing scene (bank 12) until it clears scene_running */
void stage_6_closing_scene(uint16_t controls_port)
{
	uint16_t ignored16 = 0;

	ram.scene_running = 1u;
	ram.window_bank = 0x12u;
	set_lines(ram.window_bank);
	stage_6_end(controls_port);
	update_players();
	if (ram.scene_running == 0u)
	{
		ram.step_phase++;
		return;
	}
	ram.window_bank = 0x13u;
	set_lines(ram.window_bank);
	stage_scroll(ignored16);
}

/* Stage 6's end (bank 12) until it clears scene_running; then the K052109's 1C80 cleared, the sound
   stopped and the next step */
void stage_6_end_phase(uint16_t controls_port)
{
	uint16_t command = 0;
	uint8_t discarded_read = 0;

	ram.scene_running = 1u;
	ram.window_bank = 0x12u;
	set_lines(ram.window_bank);
	stage_6_wake(controls_port);
	if (ram.scene_running != 0u)
		return;
	discarded_read = io_read8(tile_chip_scroll_control);
	io_write8(tile_chip_scroll_control, 0u);
	command = 0u;
	queue_sound_always(command);
	ram.game_step++;
	ram.step_phase = 0u;
	ram.step_subphase = 0u;
	ram.step_countdown = 0u;
}
