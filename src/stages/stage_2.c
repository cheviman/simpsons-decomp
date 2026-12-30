/**
 *    Name:        stages/stage_2.c
 *    Description: stage 2, Krustyland
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Step 4, stage 2 (Krustyland), by step_phase */
void step_stage_2(void)
{
	switch (ram.step_phase & 0x7Fu)
	{
	case STAGE_2_SETUP:
		stage_2_setup();
		return;
	case STAGE_2_TITLE:
		stage_2_title();
		return;
	case STAGE_2_BEGIN:
		stage_2_begin();
		return;
	case STAGE_2_OPENING:
		stage_2_opening();
		return;
	case STAGE_2_PLAY:
		stage_2_play();
		return;
	case STAGE_2_AFTER_BOSS:
		stage_2_after_boss();
		return;
	case STAGE_2_CLOSING_SCENE:
		stage_2_closing_scene();
		return;
	case STAGE_2_END_PHASE:
		stage_2_end_phase();
		return;
	}
	unreachable();
}

/* Stage 2's setup: the gauges hidden, the screen and the scene's variables cleared, the sound stopped,
   its stage entry and the step's scene */
void stage_2_setup(void)
{
	ram.gauges_shown = 0u;
	clear_sprites();
	clear_tile_layers();
	reset_for_stage();
	queue_sound_always(SOUND_STOP);
	ram.window_bank = STAGES_DATA;
	ram.stage_record_entry = stage_slots[1].record;
	set_step_scene();
	ram.step_phase++;
}

/* Runs stage 2's title card. */
void stage_2_title(void)
{
	ram.window_bank = STAGES_DATA;
	stage_title_card();
}

/* Stage 2's start: its palettes, scroll and music, map scene 84 on both layers, its spawns and objects,
   stage_players */
void stage_2_begin(void)
{
	set_scroll_x(0u);
	set_scroll_y(0u);
	ram.palette_request_kind = PALETTE_REQUEST_SETS;
	palette_request(0xF83u);
	play_stage_music();
	blank_screen();
	ram.map_scene = MAP_STAGE_2;
	ram.map_area = 0u;
	set_area_tile_banks();
	draw_layer_columns(0u, 0x2Cu);
	draw_layer_columns_with_floor_map(1u, 0x2Cu);
	start_stage_objects();
	ram.window_bank = STORIES_DATA;
	scene_load_story_settings();
	show_screen();
	ram.players_present = ram.players_playing;
	ram.step_phase++;
}

/* Stage 2's opening, its scene's routine */
void stage_2_opening(void)
{
	stage_opening();
}

/* A frame of stage 2's play; when boss_arrived is set the music moves to the stage's next part */
void stage_2_play(void)
{
	stage_play_frame();
	if (ram.boss_arrived != 0u)
	{
		ram.boss_arrived = 0u;
		ram.stage_part++;
		play_stage_music();
	}
}

/* Stage 2 after its boss: the background's area 1 drawn on the second layer, a sound, and the stage over */
void stage_2_after_boss(void)
{
	ram.layer_b_offset_x = 0x680u - ram.camera_x;
	ram.map_area = 1u;
	draw_layer_columns(1u, 0x3Cu);
	queue_sound(SOUND_WALL_BREAKS);
	stage_over();
}

/* Runs stage 2's closing story script for the actor until it clears scene_running, then moves to the
   next phase. */
void stage_2_closing_scene(void)
{
	ram.scene_running = 1u;
	ram.window_bank = STORIES_DATA;
	story_stage_2_end();
	if (ram.scene_running == 0u)
	{
		ram.scene_running = 1u;
		ram.step_phase++;
	}
	update_players();
}

/* Stage 2's end, the players walking off, which a button can skip through check_skip with 240 frames;
   then moves to the next game step. */
void stage_2_end_phase(void)
{
	if (check_skip(0xF0u))
	{
		queue_sound_always(SOUND_STOP);
		clear_sprites();
		ram.game_step++;
		ram.step_phase = 0u;
		ram.step_subphase = 0u;
		ram.step_countdown = 0u;
		return;
	}
	ram.scene_running = 1u;
	ram.window_bank = SCENES_DATA;
	stage_2_end();
	if (ram.scene_running != 0u)
		return;
	queue_sound_always(SOUND_STOP);
	clear_sprites();
	ram.game_step++;
	ram.step_phase = 0u;
	ram.step_subphase = 0u;
	ram.step_countdown = 0u;
}
