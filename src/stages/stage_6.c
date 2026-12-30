/**
 *    Name:        stages/stage_6.c
 *    Description: stage 6, Dreamland
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Step 11, stage 6 (Dreamland), by step_phase */
void step_stage_6(void)
{
	switch (ram.step_phase & 0x7Fu)
	{
	case 0:
		stage_6_setup();
		return;
	case 1:
		stage_6_title();
		return;
	case 2:
		stage_6_begin();
		return;
	case 3:
		stage_6_opening();
		return;
	case 4:
		stage_6_play();
		return;
	case 5:
		stage_6_over();
		return;
	case 6:
		stage_6_exit();
		return;
	case 7:
		stage_6_closing_scene();
		return;
	case 8:
		stage_6_end_phase();
		return;
	}
	unreachable();
}

/* Stage 6's setup: the gauges hidden, the screen and the scene's variables cleared, the sound stopped,
   its stage entry and the step's scene */
void stage_6_setup(void)
{
	ram.gauges_shown = 0u;
	clear_sprites();
	clear_tile_layers();
	reset_for_stage();
	queue_sound_always(0u);
	ram.window_bank = 0x13u;
	select_data_bank(ram.window_bank);
	ram.stage_record_entry = stage_slots[9].record;
	set_step_scene();
	scroll_layer_a_by_lines(0u);
	ram.step_phase++;
}

/* Stage 6's title card, run by bank 13 */
void stage_6_title(void)
{
	ram.window_bank = 0x13u;
	select_data_bank(ram.window_bank);
	stage_title_card();
}

/* Stage 6's start: its palettes, scroll and music, map scene 8A on both layers, layer A scrolled by
   lines, bank 12's start, its spawns and objects, stage_players */
void stage_6_begin(void)
{
	uint16_t ignored16 = 0;

	set_scroll_x(0u);
	set_scroll_y(0u);
	ram.palette_request_kind = 1u;
	palette_request(0xF8Bu);
	play_stage_music();
	blank_screen();
	ram.map_scene = 0x8Au;
	ram.map_area = 0u;
	set_area_tile_banks();
	draw_layer_columns(0x40u, &ignored16);
	draw_layer_columns_with_floor_map(0x12Cu);
	start_stage_objects();
	ram.window_bank = 0x1Fu;
	select_data_bank(ram.window_bank);
	scene_load_story_settings();
	scroll_layer_a_by_lines(1u);
	ram.window_bank = 0x12u;
	select_data_bank(ram.window_bank);
	dream_wave_draw();
	show_screen();
	ram.players_present = ram.players_playing;
	ram.step_phase++;
}

/* Stage 6's opening, its scene's routine, with bank 13's frame work */
void stage_6_opening(void)
{
	stage_opening();
	ram.window_bank = 0x13u;
	select_data_bank(ram.window_bank);
	stage_scroll();
}

/* A frame of stage 6's play; when boss_arrived is set the music moves to the stage's next part */
void stage_6_play(void)
{
	stage_play_frame();
	if (ram.boss_arrived != 0u)
	{
		ram.boss_arrived = 0u;
		ram.stage_part++;
		play_stage_music();
	}
}

/* Stage 6 over: the enemies cleared */
void stage_6_over(void)
{
	stage_over();
	ram.window_bank = 0x13u;
	select_data_bank(ram.window_bank);
	stage_scroll();
}

/* Stage 6's players leaving */
void stage_6_exit(void)
{
	uint32_t players_out = 0;

	stage_players_exit(&players_out);
	ram.window_bank = 0x13u;
	select_data_bank(ram.window_bank);
	stage_scroll();
}

/* Stage 6's closing scene (bank 12) until it clears scene_running */
void stage_6_closing_scene(void)
{
	ram.scene_running = 1u;
	ram.window_bank = 0x12u;
	select_data_bank(ram.window_bank);
	stage_6_end();
	update_players();
	if (ram.scene_running == 0u)
	{
		ram.step_phase++;
		return;
	}
	ram.window_bank = 0x13u;
	select_data_bank(ram.window_bank);
	stage_scroll();
}

/* Stage 6's end (bank 12) until it clears scene_running; then layer A scrolled as a whole again, the
   sound stopped and the next step */
void stage_6_end_phase(void)
{
	ram.scene_running = 1u;
	ram.window_bank = 0x12u;
	select_data_bank(ram.window_bank);
	stage_6_wake();
	if (ram.scene_running != 0u)
		return;
	scroll_layer_a_by_lines(0u);
	queue_sound_always(0u);
	ram.game_step++;
	ram.step_phase = 0u;
	ram.step_subphase = 0u;
	ram.step_countdown = 0u;
}
