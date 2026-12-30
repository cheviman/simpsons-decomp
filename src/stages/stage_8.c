/**
 *    Name:        stages/stage_8.c
 *    Description: stage 8, the Springfield Nuclear Power Plant
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Step 15, stage 8 (the Springfield Nuclear Power Plant), by step_phase */
void step_stage_8(void)
{
	switch (ram.step_phase & 0x7Fu)
	{
	case STAGE_8_SETUP:
		stage_8_setup();
		return;
	case STAGE_8_TITLE:
		stage_8_title();
		return;
	case STAGE_8_ENTRANCE:
		stage_8_entrance();
		return;
	case STAGE_8_BEGIN:
		stage_8_begin();
		return;
	case STAGE_8_OPENING:
		stage_8_opening();
		return;
	case STAGE_8_PLAY:
		stage_8_play();
		return;
	case STAGE_8_FIRST_PART_EXIT:
		stage_8_first_part_exit();
		return;
	case STAGE_8_STORY:
		stage_8_story();
		return;
	case STAGE_8_ROBOT_ENTRANCE:
		stage_8_robot_entrance();
		return;
	case STAGE_8_FINAL_FIGHT:
		stage_8_final_fight();
		return;
	case STAGE_8_OVER:
		stage_8_over();
		return;
	case STAGE_8_EXIT:
		stage_8_exit();
		return;
	case STAGE_8_CLOSING_SCENE:
		stage_8_closing_scene();
		return;
	case STAGE_8_OBJECTS_WAIT:
		stage_8_objects_wait();
		return;
	case STAGE_8_END_PHASE:
		stage_8_end_phase();
		return;
	}
	unreachable();
}

/* Stage 8's setup: the gauges hidden, the screen and the scene's variables cleared, the sound stopped,
   its stage entry, the step's scene and stage_players */
void stage_8_setup(void)
{
	ram.gauges_shown = 0u;
	clear_sprites();
	clear_tile_layers();
	reset_for_stage();
	queue_sound_always(SOUND_STOP);
	ram.window_bank = STAGES_DATA;
	ram.stage_record_entry = stage_slots[8].record;
	set_step_scene();
	ram.players_present = ram.players_playing;
	ram.step_phase++;
}

/* Runs stage 8's title card. */
void stage_8_title(void)
{
	ram.window_bank = STAGES_DATA;
	stage_title_card();
}

/* Runs stage 8's first scene until it clears scene_running, then moves to the next phase. */
void stage_8_entrance(void)
{
	ram.scene_running = 1u;
	ram.window_bank = SCENES_DATA;
	stage_8_start();
	if (ram.scene_running == 0u)
		ram.step_phase++;
}

/* Starts stage 8: its scroll, palettes, palette effects and music, its map on both layers, and its
   spawns and objects. */
void stage_8_begin(void)
{
	set_scroll_x(0u);
	set_scroll_y(0u);
	ram.palette_request_kind = PALETTE_REQUEST_SETS;
	palette_request(0x880u);
	ram.palette_request_kind = PALETTE_REQUEST_SETS;
	palette_request(0xF8Eu);
	ram.palette_request_kind = PALETTE_REQUEST_SETS;
	palette_request(0x892u);
	ram.palette_request_kind = PALETTE_REQUEST_EFFECT;
	palette_request(0x3Du);
	ram.palette_request_kind = PALETTE_REQUEST_EFFECT;
	palette_request(0x3Eu);
	play_stage_music();
	blank_screen();
	ram.map_scene = MAP_STAGE_8;
	ram.map_area = 1u;
	set_area_tile_banks();
	draw_layer_columns(0u, 0x2Cu);
	draw_layer_columns_with_floor_map(1u, 0x2Cu);
	start_stage_objects();
	ram.window_bank = STORIES_DATA;
	scene_load_story_settings();
	show_screen();
	ram.step_phase++;
}

/* Stage 8's opening, its scene's routine with the spawns running; when it is done the music's next part
   and both layers drawn again without their offsets */
void stage_8_opening(void)
{
	spawn_stage_objects();
	stage_opening();
	if (ram.scene_running != 0u)
	{
		ram.window_bank = STAGES_DATA;
		stage_scroll();
		update_players();
		return;
	}
	ram.stage_part++;
	play_stage_music();
	ram.layer_a_offset_x = 0u;
	ram.layer_b_offset_x = 0u;
	ram.layer_a_offset_y = 0;
	ram.layer_b_offset_y = 0u;
	draw_layer_columns(0u, 0x40u);
	draw_layer_columns_with_floor_map(1u, 0x40u);
	ram.window_bank = STAGES_DATA;
	stage_scroll();
	update_players();
}

/* A frame of stage 8's first part; when boss_arrived is set the music moves to the stage's next part */
void stage_8_play(void)
{
	stage_play_frame();
	if (ram.boss_arrived != 0u)
	{
		ram.boss_arrived = 0u;
		ram.stage_part++;
		play_stage_music();
	}
}

/* Marks the first part over for the players' objects and runs their leaving */
void stage_8_first_part_exit(void)
{
	uint32_t players_out = 0;

	ram.players_stop_request = 1u;
	stage_players_exit(&players_out);
}

/* Stage 8's story after its first boss, run by the actor's script until it clears scene_running; then
   stage_cue lets Mr. Burns' robot come in. */
void stage_8_story(void)
{
	ram.boss_beaten = 0u;
	ram.scene_running = 1u;
	ram.window_bank = STORIES_DATA;
	story_burns_robot_entrance();
	if (ram.scene_running == 0u)
	{
		ram.stage_cue = 1u;
		ram.step_phase++;
	}
	run_list_1_objects();
	run_child_objects();
	ram.window_bank = STAGES_DATA;
	stage_scroll();
	update_players();
}

/* Stage 8 while Mr. Burns' robot comes in: only three object lists run (boss_arrived moves the music on)
   until it moves the phase on */
void stage_8_robot_entrance(void)
{
	if (ram.boss_arrived != 0u)
	{
		ram.boss_arrived = 0u;
		ram.stage_part++;
		play_stage_music();
	}
	run_list_1_objects();
	run_enemies();
	run_child_objects();
	update_players();
}

/* A frame of stage 8's fight with Mr. Burns' robot; boss_arrived moves the music to the next part */
void stage_8_final_fight(void)
{
	stage_play_frame();
	if (ram.boss_arrived != 0u)
	{
		ram.boss_arrived = 0u;
		ram.stage_part++;
		play_stage_music();
	}
}

/* Stage 8 over: the enemies cleared */
void stage_8_over(void)
{
	stage_over();
}

/* Stage 8's players leaving */
void stage_8_exit(void)
{
	uint32_t players_out = 0;

	stage_players_exit(&players_out);
}

/* Runs stage 8's closing story script for the actor until it clears scene_running, then moves to the
   next phase. */
void stage_8_closing_scene(void)
{
	ram.scene_running = 1u;
	ram.window_bank = STORIES_DATA;
	story_stage_8_end();
	run_list_1_objects();
	run_child_objects();
	if (ram.scene_running == 0u)
		ram.step_phase++;
	ram.window_bank = STAGES_DATA;
	stage_scroll();
	update_players();
}

/* Only two object lists run, until one of their objects moves the phase on */
void stage_8_objects_wait(void)
{
	run_list_1_objects();
	run_child_objects();
}

/* Runs stage 8's end until it clears scene_running, then moves to the next game step, the ending. */
void stage_8_end_phase(void)
{
	ram.scene_running = 1u;
	ram.window_bank = SCENES_DATA;
	stage_8_end();
	run_list_1_objects();
	run_child_objects();
	if (ram.scene_running == 0u)
	{
		ram.game_step++;
		ram.step_phase = ENDING_SETUP;
		ram.step_subphase = 0u;
		ram.step_countdown = 0u;
	}
}
