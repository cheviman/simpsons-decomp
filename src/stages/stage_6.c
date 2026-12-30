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
	case STAGE_6_SETUP:
		stage_6_setup();
		return;
	case STAGE_6_TITLE:
		stage_6_title();
		return;
	case STAGE_6_BEGIN:
		stage_6_begin();
		return;
	case STAGE_6_OPENING:
		stage_6_opening();
		return;
	case STAGE_6_PLAY:
		stage_6_play();
		return;
	case STAGE_6_OVER:
		stage_6_over();
		return;
	case STAGE_6_EXIT:
		stage_6_exit();
		return;
	case STAGE_6_CLOSING_SCENE:
		stage_6_closing_scene();
		return;
	case STAGE_6_END_PHASE:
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
	queue_sound_always(SOUND_STOP);
	ram.window_bank = STAGES_DATA;
	ram.stage_record_entry = stage_slots[9].record;
	set_step_scene();
	scroll_layer_a_by_lines(0u);
	ram.step_phase++;
}

/* Runs stage 6's title card. */
void stage_6_title(void)
{
	ram.window_bank = STAGES_DATA;
	stage_title_card();
}

/* Starts stage 6: its scroll, palettes and music, its map on both layers, layer A scrolled by lines with
   the dream wave, its spawns and objects and the players present. */
void stage_6_begin(void)
{
	set_scroll_x(0u);
	set_scroll_y(0u);
	ram.palette_request_kind = PALETTE_REQUEST_SETS;
	palette_request(0xF8Bu);
	play_stage_music();
	blank_screen();
	ram.map_scene = MAP_STAGE_6;
	ram.map_area = 0u;
	set_area_tile_banks();
	draw_layer_columns(0u, 0x40u);
	draw_layer_columns_with_floor_map(1u, 0x2Cu);
	start_stage_objects();
	ram.window_bank = STORIES_DATA;
	scene_load_story_settings();
	scroll_layer_a_by_lines(1u);
	ram.window_bank = SCENES_DATA;
	dream_wave_draw();
	show_screen();
	ram.players_present = ram.players_playing;
	ram.step_phase++;
}

/* Runs stage 6's opening scene along with the stage's scroll. */
void stage_6_opening(void)
{
	stage_opening();
	ram.window_bank = STAGES_DATA;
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
	ram.window_bank = STAGES_DATA;
	stage_scroll();
}

/* Stage 6's players leaving */
void stage_6_exit(void)
{
	uint32_t players_out = 0;

	stage_players_exit(&players_out);
	ram.window_bank = STAGES_DATA;
	stage_scroll();
}

/* Runs stage 6's closing scene until it clears scene_running, then moves to the next phase. */
void stage_6_closing_scene(void)
{
	ram.scene_running = 1u;
	ram.window_bank = SCENES_DATA;
	stage_6_end();
	update_players();
	if (ram.scene_running == 0u)
	{
		ram.step_phase++;
		return;
	}
	ram.window_bank = STAGES_DATA;
	stage_scroll();
}

/* Runs stage 6's waking-up end until it clears scene_running, then scrolls layer A as a whole again,
   stops the sound and moves to the next game step. */
void stage_6_end_phase(void)
{
	ram.scene_running = 1u;
	ram.window_bank = SCENES_DATA;
	stage_6_wake();
	if (ram.scene_running != 0u)
		return;
	scroll_layer_a_by_lines(0u);
	queue_sound_always(SOUND_STOP);
	ram.game_step++;
	ram.step_phase = BONUS_2_SETUP;
	ram.step_subphase = 0u;
	ram.step_countdown = 0u;
}
