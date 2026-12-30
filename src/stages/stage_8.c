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
	case 0:
		stage_8_setup();
		return;
	case 1:
		stage_8_title();
		return;
	case 2:
		stage_8_entrance();
		return;
	case 3:
		stage_8_begin();
		return;
	case 4:
		stage_8_opening();
		return;
	case 5:
		stage_8_play();
		return;
	case 6:
		stage_8_first_part_exit();
		return;
	case 7:
		stage_8_story();
		return;
	case 8:
		stage_8_robot_entrance();
		return;
	case 9:
		stage_8_final_fight();
		return;
	case 0xA:
		stage_8_over();
		return;
	case 0xB:
		stage_8_exit();
		return;
	case 0xC:
		stage_8_closing_scene();
		return;
	case 0xD:
		stage_8_objects_wait();
		return;
	case 0xE:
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
	queue_sound_always(0u);
	ram.window_bank = 0x13u;
	select_data_bank(ram.window_bank);
	ram.stage_record_entry = stage_slots[8].record;
	set_step_scene();
	ram.players_present = ram.players_playing;
	ram.step_phase++;
}

/* Stage 8's title card, run by bank 13 */
void stage_8_title(void)
{
	ram.window_bank = 0x13u;
	select_data_bank(ram.window_bank);
	stage_title_card();
}

/* Stage 8's first scene (bank 12) until it clears scene_running */
void stage_8_entrance(void)
{
	ram.scene_running = 1u;
	ram.window_bank = 0x12u;
	select_data_bank(ram.window_bank);
	stage_8_start();
	if (ram.scene_running == 0u)
		ram.step_phase++;
}

/* Stage 8's start: its palettes and palette effects, scroll and music, map scene 8D's area 1 on both
   layers, its spawns and objects */
void stage_8_begin(void)
{
	uint16_t ignored16 = 0;

	set_scroll_x(0u);
	set_scroll_y(0u);
	ram.palette_request_kind = 1u;
	palette_request(0x880u);
	ram.palette_request_kind = 1u;
	palette_request(0xF8Eu);
	ram.palette_request_kind = 1u;
	palette_request(0x892u);
	ram.palette_request_kind = 2u;
	palette_request(0x3Du);
	ram.palette_request_kind = 2u;
	palette_request(0x3Eu);
	play_stage_music();
	blank_screen();
	ram.map_scene = 0x8Du;
	ram.map_area = 1u;
	set_area_tile_banks();
	draw_layer_columns(0x2Cu, &ignored16);
	draw_layer_columns_with_floor_map(0x12Cu);
	start_stage_objects();
	ram.window_bank = 0x1Fu;
	select_data_bank(ram.window_bank);
	scene_load_story_settings();
	show_screen();
	ram.step_phase++;
}

/* Stage 8's opening, its scene's routine with the spawns running; when it is done the music's next part
   and both layers drawn again without their offsets */
void stage_8_opening(void)
{
	uint16_t ignored16 = 0;

	spawn_stage_objects();
	stage_opening();
	if (ram.scene_running != 0u)
	{
		ram.window_bank = 0x13u;
		select_data_bank(ram.window_bank);
		stage_scroll();
		update_players();
		return;
	}
	ram.stage_part++;
	play_stage_music();
	ram.layer_a_offset_x = 0u;
	ram.layer_b_offset_x = 0u;
	ram.layer_a_offset_y = 0u;
	ram.layer_b_offset_y = 0u;
	draw_layer_columns(0x40u, &ignored16);
	draw_layer_columns_with_floor_map(0x140u);
	ram.window_bank = 0x13u;
	select_data_bank(ram.window_bank);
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

/* Stage 8's story after its first boss (bank 1F's actor script) until it clears scene_running; then
   stage_cue lets Mr. Burns' robot come in */
void stage_8_story(void)
{
	ram.boss_beaten = 0u;
	ram.scene_running = 1u;
	ram.window_bank = 0x1Fu;
	select_data_bank(ram.window_bank);
	story_burns_robot_entrance();
	if (ram.scene_running == 0u)
	{
		ram.stage_cue = 1u;
		ram.step_phase++;
	}
	run_list_1_objects();
	run_child_objects();
	ram.window_bank = 0x13u;
	select_data_bank(ram.window_bank);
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

/* Stage 8's closing story script for the actor (bank 1F) until it clears scene_running */
void stage_8_closing_scene(void)
{
	ram.scene_running = 1u;
	ram.window_bank = 0x1Fu;
	select_data_bank(ram.window_bank);
	story_stage_8_end();
	run_list_1_objects();
	run_child_objects();
	if (ram.scene_running == 0u)
		ram.step_phase++;
	ram.window_bank = 0x13u;
	select_data_bank(ram.window_bank);
	stage_scroll();
	update_players();
}

/* Only two object lists run, until one of their objects moves the phase on */
void stage_8_objects_wait(void)
{
	run_list_1_objects();
	run_child_objects();
}

/* Stage 8's end (bank 12) until it clears scene_running; then the next step, the ending */
void stage_8_end_phase(void)
{
	ram.scene_running = 1u;
	ram.window_bank = 0x12u;
	select_data_bank(ram.window_bank);
	stage_8_end();
	run_list_1_objects();
	run_child_objects();
	if (ram.scene_running == 0u)
	{
		ram.game_step++;
		ram.step_phase = 0u;
		ram.step_subphase = 0u;
		ram.step_countdown = 0u;
	}
}
