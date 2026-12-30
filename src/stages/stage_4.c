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
	switch (ram.step_phase & 0x7F)
	{
	case STAGE_4_SETUP:
		stage_4_setup();
		return;
	case STAGE_4_TITLE:
		stage_4_title();
		return;
	case STAGE_4_BEGIN:
		stage_4_begin();
		return;
	case STAGE_4_OPENING:
		stage_4_opening();
		return;
	case STAGE_4_PLAY:
		stage_4_play();
		return;
	case STAGE_4_OVER:
		stage_4_over();
		return;
	case STAGE_4_EXIT:
		stage_4_exit();
		return;
	case STAGE_4_END_PHASE:
		stage_4_end_phase();
		return;
	}
	unreachable();
}

/* Stage 4's setup: the gauges hidden, the screen and the scene's variables cleared, the sound stopped,
   its stage entry and the step's scene */
void stage_4_setup(void)
{
	ram.gauges_shown = false;
	clear_tile_layers();
	clear_sprites();
	reset_for_stage();
	queue_sound_always(SOUND_STOP);
	ram.stage_record_entry = stage_slots[5].record;
	set_step_scene();
	ram.step_phase++;
}

/* Runs stage 4's title card. */
void stage_4_title(void)
{
	stage_title_card();
}

/* Stage 4's start: its palettes and palette effect, scroll and music, map scene 88 on both layers, its
   spawns and objects, stage_players */
void stage_4_begin(void)
{
	set_scroll_x(0);
	set_scroll_y(0);
	ram.palette_request_kind = PALETTE_REQUEST_SETS;
	palette_request(0xE87);
	ram.palette_request_kind = PALETTE_REQUEST_EFFECT;
	palette_request(60);
	stage_draw_and_start(MAP_STAGE_4);
}

/* Stage 4's opening, its scene's routine */
void stage_4_opening(void)
{
	stage_opening();
}

/* A frame of stage 4's play; when boss_arrived is set the music moves to the stage's next part */
void stage_4_play(void)
{
	stage_run();
}

/* Stage 4 over: the enemies cleared */
void stage_4_over(void)
{
	stage_over();
}

/* Stage 4's players leaving */
void stage_4_exit(void)
{
	stage_players_exit();
}

/* Runs stage 4's closing story script for the actor until it clears scene_running, then stops the sound,
   clears the sprites and moves to the next game step. */
void stage_4_end_phase(void)
{
	ram.scene_running = 1;
	run_list_1_objects();
	run_child_objects();
	story_stage_4_end();
	check_collisions();
	if (ram.scene_running)
	{
		stage_scroll();
		update_players();
		return;
	}
	queue_sound_always(SOUND_STOP);
	clear_sprites();
	ram.game_step++;
	ram.step_phase = STAGE_5_SETUP;
	ram.step_subphase = 0;
	ram.step_countdown = 0;
}
