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
	case STAGE_7_SETUP:
		stage_7_setup();
		return;
	case STAGE_7_TITLE:
		stage_7_title();
		return;
	case STAGE_7_BEGIN:
		stage_7_begin();
		return;
	case STAGE_7_OPENING:
		stage_7_opening();
		return;
	case STAGE_7_PLAY:
		stage_7_play();
		return;
	case STAGE_7_OVER:
		stage_7_over();
		return;
	case STAGE_7_EXIT:
		stage_7_exit();
		return;
	case STAGE_7_CLOSING_SCENE:
		stage_7_closing_scene();
		return;
	case STAGE_7_END_PHASE:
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
	queue_sound_always(SOUND_STOP);
	ram.window_bank = STAGES_DATA;
	ram.stage_record_entry = stage_slots[7].record;
	set_step_scene();
	ram.step_phase++;
}

/* Runs stage 7's title card. */
void stage_7_title(void)
{
	ram.window_bank = STAGES_DATA;
	stage_title_card();
}

/* Stage 7's start: the scroll, then the rest of it in stage_7_begin_scene */
void stage_7_begin(void)
{
	set_scroll_x(0u);
	set_scroll_y(0u);
	stage_7_begin_scene();
}

/* The rest of stage 7's start: its palettes and palette effect, music, map on both layers, spawns and
   objects and the players present. */
void stage_7_begin_scene(void)
{
	ram.palette_request_kind = PALETTE_REQUEST_SETS;
	palette_request(0xF8Du);
	ram.palette_request_kind = PALETTE_REQUEST_EFFECT;
	palette_request(0x29u);
	play_stage_music();
	blank_screen();
	ram.map_scene = MAP_STAGE_7;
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

/* Runs stage 7's closing scene and the actor's story script until scene_running is cleared, then clears
   the scene's state and moves to the next phase. */
void stage_7_closing_scene(void)
{
	ram.scene_running = 1u;
	ram.window_bank = SCENES_DATA;
	stage_7_scene();
	ram.window_bank = STORIES_DATA;
	story_stage_7_end();
	run_list_1_objects();
	run_child_objects();
	if (ram.scene_running == 0u)
	{
		fill_bytes(ADDRESS(&ram.scene_state), 0u, 0x20u);
		ram.step_phase++;
	}
	ram.window_bank = STAGES_DATA;
	stage_scroll();
	update_players();
}

/* Runs stage 7's end until it clears scene_running, then moves to the next game step and resets the
   background colour. */
void stage_7_end_phase(void)
{
	ram.scene_running = 1u;
	ram.window_bank = SCENES_DATA;
	stage_7_end();
	run_list_1_objects();
	run_child_objects();
	if (ram.scene_running == 0u)
	{
		ram.game_step++;
		ram.step_phase = 0u;
		ram.step_subphase = 0u;
		ram.step_countdown = 0u;
		ram.palette_request_kind = PALETTE_REQUEST_BACKGROUND_COLOUR;
		palette_request(0u);
	}
}
