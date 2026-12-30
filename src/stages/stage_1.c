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
	switch (ram.step_phase & 0x7F)
	{
	case STAGE_1_SETUP:
		stage_1_setup();
		return;
	case STAGE_1_TITLE:
		stage_1_title();
		return;
	case STAGE_1_BEGIN:
		stage_1_begin();
		return;
	case STAGE_1_OPENING:
		stage_1_opening();
		return;
	case STAGE_1_PLAY:
		stage_1_play();
		return;
	case STAGE_1_OVER:
		stage_1_over();
		return;
	case STAGE_1_EXIT:
		stage_1_exit();
		return;
	case STAGE_1_END_PHASE:
		stage_1_end_phase();
		return;
	}
	unreachable();
}

/* Stage 1's setup: the gauges hidden, the sprites, the scene's variables and the tile layers cleared,
   the sound stopped, its stage entry and the step's scene */
void stage_1_setup(void)
{
	ram.gauges_shown = false;
	clear_sprites();
	reset_for_stage();
	queue_sound(SOUND_STOP);
	clear_tile_layers();
	ram.stage_record_entry = stage_slots[0].record;
	set_step_scene();
	ram.step_phase++;
}

/* Runs stage 1's title card (STAGE 1 DOWNTOWN SPRINGFIELD). */
void stage_1_title(void)
{
	stage_title_card();
}

/* Starts a stage once it is drawn: its spawns and objects, the stories' settings, the screen shown and the
   players who are in. */
void stage_start_play(void)
{
	start_stage_objects();
	scene_load_story_settings();
	show_screen();
	ram.players_present = ram.players_playing;
	ram.step_phase++;
}

/* The end of a stage's start: its music, its map's first area on both layers, one of them with its floor,
   and the stage started. */
void stage_draw_and_start(uint8_t map_scene)
{
	play_stage_music();
	blank_screen();
	ram.map_scene = map_scene;
	ram.map_area = 0;
	set_area_tile_banks();
	draw_layer_columns(0, 44);
	draw_layer_columns_with_floor_map(1, 44);
	stage_start_play();
}

/* Stage 1's start: its palettes, scroll and music, map scene 82 on both layers, its spawns and objects,
   stage_players */
void stage_1_begin(void)
{
	ram.palette_request_kind = PALETTE_REQUEST_SETS;
	palette_request(0xF81);
	set_scroll_x(0);
	set_scroll_y(16);
	stage_draw_and_start(MAP_STAGE_1);
}

/* Stage 1's opening, its scene's routine */
void stage_1_opening(void)
{
	stage_opening();
}

/* A frame of a stage's play; when boss_arrived is set the music moves to the stage's next part. */
void stage_run(void)
{
	stage_play_frame();
	if (ram.boss_arrived)
	{
		ram.boss_arrived = 0;
		ram.stage_part++;
		play_stage_music();
	}
}

/* A frame of stage 1's play; when boss_arrived is set the music moves to the stage's next part */
void stage_1_play(void)
{
	stage_run();
}

/* Stage 1 over: the enemies cleared */
void stage_1_over(void)
{
	stage_over();
}

/* Stage 1's players leaving */
void stage_1_exit(void)
{
	stage_players_exit();
}

/* Runs stage 1's closing scene until scene_running is cleared, then stops the sound, clears the sprites
   and moves to the next game step. */
void stage_1_end_phase(void)
{
	run_list_1_objects();
	run_child_objects();
	story_stage_1_end();
	ram.scene_running = 1;
	stage_1_end();
	if (!ram.scene_running)
	{
		queue_sound_always(SOUND_STOP);
		clear_sprites();
		ram.game_step++;
		ram.step_phase = BONUS_1_SETUP;
		ram.step_subphase = 0;
		ram.step_countdown = 0;
	}
	check_collisions();
	stage_scroll();
	update_players();
}
