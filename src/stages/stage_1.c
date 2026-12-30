/**
 *    Name:        stages/stage_1.c
 *    Description: stage 1, downtown Springfield
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Step 2, stage 1 (downtown Springfield), by step_phase */
void step_stage_1(void)
{
	switch (ram.step_phase & 0x7Fu)
	{
	case 0:
		stage_1_setup();
		return;
	case 1:
		stage_1_title();
		return;
	case 2:
		stage_1_begin();
		return;
	case 3:
		stage_1_opening();
		return;
	case 4:
		stage_1_play();
		return;
	case 5:
		stage_1_over();
		return;
	case 6:
		stage_1_exit();
		return;
	case 7:
		stage_1_end_phase();
		return;
	}
	unreachable();
}

/* Stage 1's setup: the gauges hidden, the sprites, the scene's variables and the tile layers cleared,
   the sound stopped, its stage entry and the step's scene */
void stage_1_setup(void)
{
	ram.gauges_shown = 0u;
	clear_sprites();
	reset_for_stage();
	queue_sound(0u);
	clear_tile_layers();
	ram.window_bank = 0x13u;
	select_data_bank(ram.window_bank);
	ram.stage_record_entry = stage_slots[0].record;
	set_step_scene();
	ram.step_phase++;
}

/* Stage 1's title card (STAGE 1 DOWNTOWN SPRINGFIELD), run by bank 13 */
void stage_1_title(void)
{
	ram.window_bank = 0x13u;
	select_data_bank(ram.window_bank);
	stage_title_card();
}

/* Stage 1's start: its palettes, scroll and music, map scene 82 on both layers, its spawns and objects,
   stage_players */
void stage_1_begin(void)
{
	uint16_t ignored16 = 0;

	ram.palette_request_kind = 1u;
	palette_request(0xF81u);
	set_scroll_x(0u);
	set_scroll_y(0x10u);
	play_stage_music();
	blank_screen();
	ram.map_scene = 0x82u;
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

/* Stage 1's opening, its scene's routine */
void stage_1_opening(void)
{
	stage_opening();
}

/* A frame of stage 1's play; when boss_arrived is set the music moves to the stage's next part */
void stage_1_play(void)
{
	stage_play_frame();
	if (ram.boss_arrived != 0u)
	{
		ram.boss_arrived = 0u;
		ram.stage_part++;
		play_stage_music();
	}
}

/* Stage 1 over: the enemies cleared */
void stage_1_over(void)
{
	stage_over();
}

/* Stage 1's players leaving */
void stage_1_exit(void)
{
	uint32_t players_out = 0;

	stage_players_exit(&players_out);
}

/* Stage 1's closing scene (bank 1F's actor script and bank 12's) until scene_running is cleared, then
   the sound stopped, the sprites cleared and the next step */
void stage_1_end_phase(void)
{
	run_list_1_objects();
	run_child_objects();
	ram.window_bank = 0x1Fu;
	select_data_bank(ram.window_bank);
	story_stage_1_end();
	ram.scene_running = 1u;
	ram.window_bank = 0x12u;
	select_data_bank(ram.window_bank);
	stage_1_end();
	if (ram.scene_running != 0u)
	{
		check_collisions();
		ram.window_bank = 0x13u;
		select_data_bank(ram.window_bank);
		stage_scroll();
		update_players();
		return;
	}
	queue_sound_always(0u);
	clear_sprites();
	ram.game_step++;
	ram.step_phase = 0u;
	ram.step_subphase = 0u;
	ram.step_countdown = 0u;
	check_collisions();
	ram.window_bank = 0x13u;
	select_data_bank(ram.window_bank);
	stage_scroll();
	update_players();
}
