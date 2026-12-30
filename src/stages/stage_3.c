/**
 *    Name:        stages/stage_3.c
 *    Description: stage 3: the forest, then the Springfield Discount Cemetery
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Step 6, stage 3's first part (the forest, map scene 86), by step_phase */
void step_stage_3_forest(void)
{
	switch (ram.step_phase & 0x7Fu)
	{
	case 0:
		stage_3_forest_setup();
		return;
	case 1:
		stage_3_forest_title();
		return;
	case 2:
		stage_3_forest_begin();
		return;
	case 3:
		stage_3_forest_opening();
		return;
	case 4:
		stage_3_forest_play();
		return;
	case 5:
		stage_3_forest_cleared();
		return;
	case 6:
		stage_3_forest_over();
		return;
	case 7:
		stage_3_forest_exit();
		return;
	case 8:
		stage_3_forest_end_phase();
		return;
	}
	unreachable();
}

/* The forest's setup: the gauges hidden, the screen and the scene's variables cleared, the sound
   stopped, its stage entry and the step's scene */
void stage_3_forest_setup(void)
{
	ram.gauges_shown = 0u;
	clear_sprites();
	clear_tile_layers();
	reset_for_stage();
	queue_sound_always(0u);
	ram.window_bank = 0x13u;
	select_data_bank(ram.window_bank);
	ram.stage_record_entry = stage_slots[3].record;
	set_step_scene();
	ram.step_phase++;
}

/* Stage 3's title card, run by bank 13 */
void stage_3_forest_title(void)
{
	ram.window_bank = 0x13u;
	select_data_bank(ram.window_bank);
	stage_title_card();
}

/* The forest's start: its palettes and palette effect, scroll and music, map scene 86 on both layers,
   its spawns and objects, stage_players */
void stage_3_forest_begin(void)
{
	uint16_t ignored16 = 0;

	set_scroll_x(0u);
	set_scroll_y(0u);
	ram.palette_request_kind = 1u;
	palette_request(0xF85u);
	ram.palette_request_kind = 2u;
	palette_request(0u);
	play_stage_music();
	blank_screen();
	ram.map_scene = 0x86u;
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

/* The forest's opening, its scene's routine */
void stage_3_forest_opening(void)
{
	stage_opening();
}

/* A frame of the forest's play; on stage_cue a white flash with a tile picture, the second object list
   cleared and the next phase */
void stage_3_forest_play(void)
{
	stage_play_frame();
	if (ram.stage_cue == 0u)
		return;
	ram.stage_cue_timer = 8u;
	ram.palette_request_kind = 6u;
	palette_request(0xE08u);
	draw_tile_picture(0u);
	clear_list_1_objects();
	ram.step_phase++;
}

/* A frame of the forest's play after the flash: the picture erased after stage_cue_timer's frames; with
   boss_beaten the stage is over and the next phase starts */
void stage_3_forest_cleared(void)
{
	uint8_t cue_wait = 0;

	stage_play_frame();
	if (ram.stage_cue != 0u)
	{
		cue_wait = ram.stage_cue_timer;
		ram.stage_cue_timer = cue_wait - 1u;
		if (cue_wait != 1u)
		{
			if (ram.boss_beaten != 0u)
			{
				ram.players_stop_request = 1u;
				ram.step_phase++;
			}
			update_players();
			return;
		}
		draw_tile_picture(0x80u);
		ram.stage_cue = 0u;
	}
	if (ram.boss_beaten != 0u)
	{
		ram.players_stop_request = 1u;
		ram.step_phase++;
	}
	update_players();
}

/* The forest over: its end music, the enemies cleared */
void stage_3_forest_over(void)
{
	queue_sound_unless_attract(0x9400u);
	clear_enemy_objects();
	ram.step_phase++;
	update_players();
}

/* The forest's players leaving, with the hits */
void stage_3_forest_exit(void)
{
	uint32_t players_out = 0;

	stage_players_exit(&players_out);
	check_collisions();
	update_players();
}

/* The forest's end: three object lists run until one of their objects clears scene_running; then the
   sound stopped, the sprites cleared and the next step (the cemetery) */
void stage_3_forest_end_phase(void)
{
	ram.scene_running = 1u;
	run_list_1_objects();
	run_child_objects();
	run_stage_event();
	if (ram.scene_running != 0u)
	{
		check_collisions();
		update_players();
		return;
	}
	queue_sound_always(0u);
	clear_sprites();
	ram.game_step++;
	ram.step_phase = 0u;
	stage_3_forest_end_phase_tail(0u);
}

/* The end of stage_3_forest_end_phase: step_subphase cleared, the hits and the players' handling */
void stage_3_forest_end_phase_tail(uint16_t subphase_and_countdown)
{
	ram.step_subphase = (uint8_t)(subphase_and_countdown >> 8);
	ram.step_countdown = (uint8_t)subphase_and_countdown;
	check_collisions();
	update_players();
}

/* Step 7, stage 3's second part (the Springfield Discount Cemetery, map scene 87), by step_phase */
void step_stage_3_cemetery(void)
{
	switch (ram.step_phase & 0x7Fu)
	{
	case 0:
		stage_3_cemetery_setup();
		return;
	case 1:
		stage_3_cemetery_begin();
		return;
	case 2:
		stage_3_cemetery_opening();
		return;
	case 3:
		stage_3_cemetery_play();
		return;
	case 4:
		stage_3_cemetery_over();
		return;
	case 5:
		stage_3_cemetery_exit();
		return;
	case 6:
		stage_3_cemetery_end_phase();
		return;
	}
	unreachable();
}

/* The cemetery's setup: the screen and the scene's variables cleared, the sound stopped, its stage entry
   and the step's scene (no title card) */
void stage_3_cemetery_setup(void)
{
	clear_sprites();
	clear_tile_layers();
	reset_for_stage();
	queue_sound_always(0u);
	ram.window_bank = 0x13u;
	select_data_bank(ram.window_bank);
	ram.stage_record_entry = stage_slots[4].record;
	set_step_scene();
	ram.step_phase++;
}

/* The cemetery's start: its palettes and effects, scroll and music, 4000-47FF filled with FF, map scene
   87 on both layers, in_cemetery set, its spawns and objects, stage_players */
void stage_3_cemetery_begin(void)
{
	uint16_t ignored16 = 0;

	set_scroll_x(0x10u);
	set_scroll_y(0u);
	ram.palette_request_kind = 1u;
	palette_request(0x880u);
	ram.palette_request_kind = 1u;
	palette_request(0xF86u);
	ram.palette_request_kind = 2u;
	palette_request(0x15u);
	ram.palette_request_kind = 2u;
	palette_request(0x3Bu);
	ram.window_bank = 0x13u;
	select_data_bank(ram.window_bank);
	stage_start_colour_cycles();
	play_stage_music();
	ram.floor_map = 0xFFu;
	copy_bytes(0x4001u, ADDRESS(&ram.floor_map), 0x7FFu);
	blank_screen();
	ram.map_scene = 0x87u;
	ram.map_area = 0u;
	set_area_tile_banks();
	draw_layer_columns(0x26u, &ignored16);
	draw_layer_columns_with_floor_map(0x126u);
	ram.in_cemetery = 1u;
	start_stage_objects();
	ram.window_bank = 0x1Fu;
	select_data_bank(ram.window_bank);
	scene_load_story_settings();
	show_screen();
	ram.players_present = ram.players_playing;
	ram.step_phase++;
}

/* The cemetery's opening, its scene's routine */
void stage_3_cemetery_opening(void)
{
	stage_opening();
}

/* A frame of the cemetery's play; when boss_arrived is set the music moves to the stage's next part */
void stage_3_cemetery_play(void)
{
	stage_play_frame();
	if (ram.boss_arrived != 0u)
	{
		ram.boss_arrived = 0u;
		ram.stage_part++;
		play_stage_music();
	}
}

/* The cemetery over: the enemies cleared */
void stage_3_cemetery_over(void)
{
	stage_over();
}

/* The cemetery's players leaving */
void stage_3_cemetery_exit(void)
{
	uint32_t players_out = 0;

	stage_players_exit(&players_out);
}

/* Stage 3's closing story script for the actor (bank 1F) until it clears scene_running; then the sound
   stopped and the next step */
void stage_3_cemetery_end_phase(void)
{
	ram.scene_running = 1u;
	run_list_1_objects();
	run_child_objects();
	ram.window_bank = 0x1Fu;
	select_data_bank(ram.window_bank);
	story_stage_3_end();
	if (ram.scene_running != 0u)
	{
		ram.window_bank = 0x13u;
		select_data_bank(ram.window_bank);
		stage_scroll();
		update_players();
		return;
	}
	queue_sound_always(0u);
	ram.game_step++;
	ram.step_phase = 0u;
	ram.step_subphase = 0u;
	ram.step_countdown = 0u;
	ram.window_bank = 0x13u;
	select_data_bank(ram.window_bank);
	stage_scroll();
	update_players();
}
