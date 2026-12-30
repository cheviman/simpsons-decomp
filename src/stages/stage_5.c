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
	switch (ram.step_phase & 0x7F)
	{
	case STAGE_5_SETUP:
		stage_5_setup();
		return;
	case STAGE_5_TITLE:
		stage_5_title();
		return;
	case STAGE_5_BEGIN:
		stage_5_begin();
		return;
	case STAGE_5_OPENING:
		stage_5_opening();
		return;
	case STAGE_5_PLAY:
		stage_5_play();
		return;
	case STAGE_5_OVER:
		stage_5_over();
		return;
	case STAGE_5_EXIT:
		stage_5_exit();
		return;
	case STAGE_5_CLOSING_SCENE:
		stage_5_closing_scene();
		return;
	case STAGE_5_END_PHASE:
		stage_5_end_phase();
		return;
	}
	unreachable();
}

/* Stage 5's setup: the gauges hidden, the screen and the scene's variables cleared, the sound stopped,
   its stage entry and the step's scene */
void stage_5_setup(void)
{
	stage_clear_for_setup();
	ram.stage_record_entry = stage_slots[6].record;
	set_step_scene();
	ram.step_phase++;
}

/* Runs stage 5's title card. */
void stage_5_title(void)
{
	stage_title_card();
}

/* Stage 5's start: its palettes and palette effect, scroll and music, map scene 89 on both layers, its
   spawns and objects, stage_players */
void stage_5_begin(void)
{
	set_scroll_x(0);
	set_scroll_y(0);
	ram.palette_request_kind = PALETTE_REQUEST_SETS;
	palette_request(0xF88);
	ram.palette_request_kind = PALETTE_REQUEST_EFFECT;
	palette_request(15);
	play_stage_music();
	blank_screen();
	ram.map_scene = MAP_STAGE_5;
	ram.map_area = 0;
	set_area_tile_banks();
	draw_layer_columns_with_floor_map(0, 44);
	draw_layer_columns(1, 44);
	stage_start_play();
}

/* Stage 5's opening, its scene's routine */
void stage_5_opening(void)
{
	stage_opening();
}

/* A frame of stage 5's play; when boss_arrived is set the music moves to the stage's next part */
void stage_5_play(void)
{
	stage_run();
}

/* Stage 5 over: the enemies cleared */
void stage_5_over(void)
{
	stage_over();
}

/* Stage 5's players leaving; when they are out, stage_record_entry moves to its next entry */
void stage_5_exit(void)
{
	if (stage_players_exit())
		ram.stage_record_entry += 4;
	update_players();
}

/* Runs stage 5's closing story script for the actor until it clears scene_running, then moves to the
   next phase. */
void stage_5_closing_scene(void)
{
	ram.scene_running = 1;
	story_stage_5_end();
	if (!ram.scene_running)
	{
		ram.scene_running = 1;
		ram.step_phase++;
	}
	stage_scroll();
	update_players();
}

/* Stage 5's end, the players walking off, which a button can skip through check_skip with 240 frames;
   then moves to the next game step. */
void stage_5_end_phase(void)
{
	if (!check_skip(240))
	{
		ram.scene_running = 1;
		ram.window_bank = SCENES_DATA;
		stage_5_end();
		if (ram.scene_running)
			return;
	}
	queue_sound_always(SOUND_STOP);
	ram.game_step++;
	ram.step_phase = 0;
	ram.step_subphase = 0;
	ram.step_countdown = 0;
}
