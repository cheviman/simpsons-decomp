/**
 *    Name:        stages/stage_7.c
 *    Description: stage 7, Channel 6
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Step 13, stage 7 (Channel 6), by step_phase */
void step_stage_7(void)
{
	switch (ram.step_phase & 0x7Fu)
	{
	case 0:
		stage_7_setup();
		return;
	case 1:
		stage_7_title();
		return;
	case 2:
		stage_7_begin();
		return;
	case 3:
		stage_7_opening();
		return;
	case 4:
		stage_7_play();
		return;
	case 5:
		stage_7_over();
		return;
	case 6:
		stage_7_exit();
		return;
	case 7:
		stage_7_closing_scene();
		return;
	case 8:
		stage_7_end_phase();
		return;
	}
	unreachable();
}

/* Stage 7's setup: the gauges hidden, the screen and the scene's variables cleared, the sound stopped,
   its stage entry and the step's scene */
void stage_7_setup(void)
{
	ram.gauges_shown = 0u;
	clear_sprites();
	clear_tile_layers();
	reset_for_stage();
	queue_sound_always(0u);
	ram.window_bank = 0x13u;
	select_data_bank(ram.window_bank);
	ram.stage_record_entry = stage_slots[7].record;
	set_step_scene();
	ram.step_phase++;
}

/* Stage 7's title card, run by bank 13 */
void stage_7_title(void)
{
	ram.window_bank = 0x13u;
	select_data_bank(ram.window_bank);
	stage_title_card();
}

/* Stage 7's start: the scroll, then the rest of it in stage_7_begin_scene */
void stage_7_begin(void)
{
	set_scroll_x(0u);
	set_scroll_y(0u);
	stage_7_begin_scene();
}

/* The rest of stage 7's start: its palettes and palette effect, music, map scene 8C on both layers, its
   spawns and objects, stage_players */
void stage_7_begin_scene(void)
{
	uint16_t ignored16 = 0;

	ram.palette_request_kind = 1u;
	palette_request(0xF8Du);
	ram.palette_request_kind = 2u;
	palette_request(0x29u);
	play_stage_music();
	blank_screen();
	ram.map_scene = 0x8Cu;
	ram.map_area = 0u;
	set_area_tile_banks();
	draw_layer_columns(0x2Cu, &ignored16);
	draw_layer_columns_with_floor_map(0x12Cu);
	start_stage_objects();
	ram.window_bank = 0x1Fu;
	select_data_bank(ram.window_bank);
	scene_load_story_settings();
	show_screen();
	ram.players_present = ram.players_playing;
	ram.step_phase++;
}

/* Stage 7's opening, its scene's routine */
void stage_7_opening(void)
{
	stage_opening();
}

/* A frame of stage 7's play; when boss_arrived is set the music moves to the stage's next part */
void stage_7_play(void)
{
	stage_play_frame();
	if (ram.boss_arrived != 0u)
	{
		ram.boss_arrived = 0u;
		ram.stage_part++;
		play_stage_music();
	}
}

/* Stage 7 over: the enemies cleared */
void stage_7_over(void)
{
	stage_over();
}

/* Stage 7's players leaving; when they are out, stage_record_entry moves to its next entry */
void stage_7_exit(void)
{
	uint32_t players_out = 0;

	stage_players_exit(&players_out);
	if (players_out)
		ram.stage_record_entry += 4u;
}

/* Stage 7's closing scene (bank 12 and the actor's story script) until it clears scene_running; then
   18E0-18FF cleared */
void stage_7_closing_scene(void)
{
	ram.scene_running = 1u;
	ram.window_bank = 0x12u;
	select_data_bank(ram.window_bank);
	stage_7_scene();
	ram.window_bank = 0x1Fu;
	select_data_bank(ram.window_bank);
	story_stage_7_end();
	run_list_1_objects();
	run_child_objects();
	if (ram.scene_running == 0u)
	{
		fill_bytes(ADDRESS(&ram.scene_state), 0u, 0x20u);
		ram.step_phase++;
	}
	ram.window_bank = 0x13u;
	select_data_bank(ram.window_bank);
	stage_scroll();
	update_players();
}

/* Stage 7's end (bank 12) until it clears scene_running; then the next step and the background colour
   reset */
void stage_7_end_phase(void)
{
	ram.scene_running = 1u;
	ram.window_bank = 0x12u;
	select_data_bank(ram.window_bank);
	stage_7_end();
	run_list_1_objects();
	run_child_objects();
	if (ram.scene_running == 0u)
	{
		ram.game_step++;
		ram.step_phase = 0u;
		ram.step_subphase = 0u;
		ram.step_countdown = 0u;
		ram.palette_request_kind = 3u;
		palette_request(0u);
	}
}
