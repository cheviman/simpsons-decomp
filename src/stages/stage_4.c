/**
 *    Name:        stages/stage_4.c
 *    Description: stage 4, Moe's Tavern
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Step 8, stage 4 (Moe's Tavern), by step_phase */
void step_stage_4(void)
{
	switch (ram.step_phase & 0x7Fu)
	{
	case 0:
		stage_4_setup();
		return;
	case 1:
		stage_4_title();
		return;
	case 2:
		stage_4_begin();
		return;
	case 3:
		stage_4_opening();
		return;
	case 4:
		stage_4_play();
		return;
	case 5:
		stage_4_over();
		return;
	case 6:
		stage_4_exit();
		return;
	case 7:
		stage_4_end_phase();
		return;
	}
	unreachable();
}

/* Stage 4's setup: the gauges hidden, the screen and the scene's variables cleared, the sound stopped,
   its stage entry and the step's scene */
void stage_4_setup(void)
{
	ram.gauges_shown = 0u;
	clear_tile_layers();
	clear_sprites();
	reset_for_stage();
	queue_sound_always(0u);
	ram.window_bank = 0x13u;
	select_data_bank(ram.window_bank);
	ram.stage_record_entry = stage_slots[5].record;
	set_step_scene();
	ram.step_phase++;
}

/* Stage 4's title card, run by bank 13 */
void stage_4_title(void)
{
	ram.window_bank = 0x13u;
	select_data_bank(ram.window_bank);
	stage_title_card();
}

/* Stage 4's start: its palettes and palette effect, scroll and music, map scene 88 on both layers, its
   spawns and objects, stage_players */
void stage_4_begin(void)
{
	uint16_t ignored16 = 0;

	set_scroll_x(0u);
	set_scroll_y(0u);
	ram.palette_request_kind = 1u;
	palette_request(0xE87u);
	ram.palette_request_kind = 2u;
	palette_request(0x3Cu);
	play_stage_music();
	blank_screen();
	ram.map_scene = 0x88u;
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

/* Stage 4's opening, its scene's routine */
void stage_4_opening(void)
{
	stage_opening();
}

/* A frame of stage 4's play; when boss_arrived is set the music moves to the stage's next part */
void stage_4_play(void)
{
	stage_play_frame();
	if (ram.boss_arrived != 0u)
	{
		ram.boss_arrived = 0u;
		ram.stage_part++;
		play_stage_music();
	}
}

/* Stage 4 over: the enemies cleared */
void stage_4_over(void)
{
	stage_over();
}

/* Stage 4's players leaving */
void stage_4_exit(void)
{
	uint32_t players_out = 0;

	stage_players_exit(&players_out);
}

/* Stage 4's closing story script for the actor (bank 1F) until it clears scene_running; then the sound
   stopped, the sprites cleared and the next step */
void stage_4_end_phase(void)
{
	ram.scene_running = 1u;
	run_list_1_objects();
	run_child_objects();
	ram.window_bank = 0x1Fu;
	select_data_bank(ram.window_bank);
	story_stage_4_end();
	check_collisions();
	if (ram.scene_running != 0u)
	{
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
}
