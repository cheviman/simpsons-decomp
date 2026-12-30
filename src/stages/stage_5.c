/**
 *    Name:        stages/stage_5.c
 *    Description: stage 5, Springfield Butte
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Step 9, stage 5 (Springfield Butte), by step_phase */
void step_stage_5(void)
{
	switch (ram.step_phase & 0x7Fu)
	{
	case 0:
		stage_5_setup();
		return;
	case 1:
		stage_5_title();
		return;
	case 2:
		stage_5_begin();
		return;
	case 3:
		stage_5_opening();
		return;
	case 4:
		stage_5_play();
		return;
	case 5:
		stage_5_over();
		return;
	case 6:
		stage_5_exit();
		return;
	case 7:
		stage_5_closing_scene();
		return;
	case 8:
		stage_5_end_phase();
		return;
	}
	unreachable();
}

/* Stage 5's setup: the gauges hidden, the screen and the scene's variables cleared, the sound stopped,
   its stage entry and the step's scene */
void stage_5_setup(void)
{
	ram.gauges_shown = 0u;
	clear_sprites();
	clear_tile_layers();
	reset_for_stage();
	queue_sound_always(0u);
	ram.window_bank = 0x13u;
	select_data_bank(ram.window_bank);
	ram.stage_record_entry = stage_slots[6].record;
	set_step_scene();
	ram.step_phase++;
}

/* Stage 5's title card, run by bank 13 */
void stage_5_title(void)
{
	ram.window_bank = 0x13u;
	select_data_bank(ram.window_bank);
	stage_title_card();
}

/* Stage 5's start: its palettes and palette effect, scroll and music, map scene 89 on both layers, its
   spawns and objects, stage_players */
void stage_5_begin(void)
{
	uint16_t ignored16 = 0;

	set_scroll_x(0u);
	set_scroll_y(0u);
	ram.palette_request_kind = 1u;
	palette_request(0xF88u);
	ram.palette_request_kind = 2u;
	palette_request(0xFu);
	play_stage_music();
	blank_screen();
	ram.map_scene = 0x89u;
	ram.map_area = 0u;
	set_area_tile_banks();
	draw_layer_columns_with_floor_map(0x2Cu);
	draw_layer_columns(0x12Cu, &ignored16);
	start_stage_objects();
	ram.window_bank = 0x1Fu;
	select_data_bank(ram.window_bank);
	scene_load_story_settings();
	show_screen();
	ram.players_present = ram.players_playing;
	ram.step_phase++;
}

/* Stage 5's opening, its scene's routine */
void stage_5_opening(void)
{
	stage_opening();
}

/* A frame of stage 5's play; when boss_arrived is set the music moves to the stage's next part */
void stage_5_play(void)
{
	stage_play_frame();
	if (ram.boss_arrived != 0u)
	{
		ram.boss_arrived = 0u;
		ram.stage_part++;
		play_stage_music();
	}
}

/* Stage 5 over: the enemies cleared */
void stage_5_over(void)
{
	stage_over();
}

/* Stage 5's players leaving; when they are out, stage_record_entry moves to its next entry */
void stage_5_exit(void)
{
	uint32_t players_out = 0;

	stage_players_exit(&players_out);
	if (players_out)
		ram.stage_record_entry += 4u;
	update_players();
}

/* Stage 5's closing story script for the actor (bank 1F) until it clears scene_running */
void stage_5_closing_scene(void)
{
	ram.scene_running = 1u;
	ram.window_bank = 0x1Fu;
	select_data_bank(ram.window_bank);
	story_stage_5_end();
	if (ram.scene_running == 0u)
	{
		ram.scene_running = 1u;
		ram.step_phase++;
	}
	ram.window_bank = 0x13u;
	select_data_bank(ram.window_bank);
	stage_scroll();
	update_players();
}

/* Stage 5's end, the players walking off (bank 12), which a button skips after F0 frames; then the next
   step */
void stage_5_end_phase(void)
{
	uint32_t skipped = 0;

	skipped = check_skip(0xF0u);
	if (skipped)
	{
		queue_sound_always(0u);
		ram.game_step++;
		ram.step_phase = 0u;
		ram.step_subphase = 0u;
		ram.step_countdown = 0u;
		return;
	}
	ram.scene_running = 1u;
	ram.window_bank = 0x12u;
	select_data_bank(ram.window_bank);
	stage_5_end();
	if (ram.scene_running != 0u)
		return;
	queue_sound_always(0u);
	ram.game_step++;
	ram.step_phase = 0u;
	ram.step_subphase = 0u;
	ram.step_countdown = 0u;
}
