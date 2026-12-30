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
	switch (ram.step_phase & 0x7F)
	{
	case STAGE_3_FOREST_SETUP:
		stage_3_forest_setup();
		return;
	case STAGE_3_FOREST_TITLE:
		stage_3_forest_title();
		return;
	case STAGE_3_FOREST_BEGIN:
		stage_3_forest_begin();
		return;
	case STAGE_3_FOREST_OPENING:
		stage_3_forest_opening();
		return;
	case STAGE_3_FOREST_PLAY:
		stage_3_forest_play();
		return;
	case STAGE_3_FOREST_CLEARED:
		stage_3_forest_cleared();
		return;
	case STAGE_3_FOREST_OVER:
		stage_3_forest_over();
		return;
	case STAGE_3_FOREST_EXIT:
		stage_3_forest_exit();
		return;
	case STAGE_3_FOREST_END_PHASE:
		stage_3_forest_end_phase();
		return;
	}
	unreachable();
}

/* The forest's setup: the gauges hidden, the screen and the scene's variables cleared, the sound
   stopped, its stage entry and the step's scene */
void stage_3_forest_setup(void)
{
	stage_clear_for_setup();
	ram.stage_record_entry = stage_slots[3].record;
	set_step_scene();
	ram.step_phase++;
}

/* Runs the title card of stage 3's forest. */
void stage_3_forest_title(void)
{
	stage_title_card();
}

/* The forest's start: its palettes and palette effect, scroll and music, map scene 86 on both layers,
   its spawns and objects, stage_players */
void stage_3_forest_begin(void)
{
	set_scroll_x(0);
	set_scroll_y(0);
	ram.palette_request_kind = PALETTE_REQUEST_SETS;
	palette_request(0xF85);
	ram.palette_request_kind = PALETTE_REQUEST_EFFECT;
	palette_request(0);
	stage_draw_and_start(MAP_FOREST);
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
	if (!ram.stage_cue)
		return;
	ram.stage_cue_timer = 8;
	ram.palette_request_kind = PALETTE_REQUEST_WHITE_FLASH;
	palette_request((0xE << 8) | 8);
	draw_tile_picture(0);
	clear_list_1_objects();
	ram.step_phase++;
}

/* A frame of the forest's play after the flash: the picture erased after stage_cue_timer's frames; with
   boss_beaten the stage is over and the next phase starts */
void stage_3_forest_cleared(void)
{
	stage_play_frame();
	if (ram.stage_cue)
	{
		if (--ram.stage_cue_timer != 0)
		{
			if (ram.boss_beaten)
			{
				ram.players_stop_request = 1;
				ram.step_phase++;
			}
			update_players();
			return;
		}
		draw_tile_picture(0x80);
		ram.stage_cue = false;
	}
	if (ram.boss_beaten)
	{
		ram.players_stop_request = 1;
		ram.step_phase++;
	}
	update_players();
}

/* The forest over: its end music, the enemies cleared */
void stage_3_forest_over(void)
{
	queue_sound_unless_attract(SONG_STAGE_3_PART_1_END);
	clear_enemy_objects();
	ram.step_phase++;
	update_players();
}

/* The forest's players leaving, with the hits */
void stage_3_forest_exit(void)
{
	stage_players_exit();
	check_collisions();
	update_players();
}

/* The forest's end: three object lists run until one of their objects clears scene_running; then the
   sound stopped, the sprites cleared and the next step (the cemetery) */
void stage_3_forest_end_phase(void)
{
	ram.scene_running = 1;
	run_list_1_objects();
	run_child_objects();
	run_stage_event();
	if (ram.scene_running)
	{
		check_collisions();
		update_players();
		return;
	}
	queue_sound_always(SOUND_STOP);
	clear_sprites();
	ram.game_step++;
	ram.step_phase = STAGE_3_CEMETERY_SETUP;
	stage_3_forest_end_phase_tail();
}

/* The end of stage_3_forest_end_phase: step_subphase cleared, the hits and the players' handling */
void stage_3_forest_end_phase_tail(void)
{
	ram.step_subphase = 0;
	ram.step_countdown = 0;
	check_collisions();
	update_players();
}

/* Step 7, stage 3's second part (the Springfield Discount Cemetery, map scene 87), by step_phase */
void step_stage_3_cemetery(void)
{
	switch (ram.step_phase & 0x7F)
	{
	case STAGE_3_CEMETERY_SETUP:
		stage_3_cemetery_setup();
		return;
	case STAGE_3_CEMETERY_BEGIN:
		stage_3_cemetery_begin();
		return;
	case STAGE_3_CEMETERY_OPENING:
		stage_3_cemetery_opening();
		return;
	case STAGE_3_CEMETERY_PLAY:
		stage_3_cemetery_play();
		return;
	case STAGE_3_CEMETERY_OVER:
		stage_3_cemetery_over();
		return;
	case STAGE_3_CEMETERY_EXIT:
		stage_3_cemetery_exit();
		return;
	case STAGE_3_CEMETERY_END_PHASE:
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
	queue_sound_always(SOUND_STOP);
	ram.stage_record_entry = stage_slots[4].record;
	set_step_scene();
	ram.step_phase++;
}

/* Starts the cemetery: its scroll, palettes, colour cycles and music, an emptied floor map, its map on
   both layers, in_cemetery set, its spawns and objects and the players present. */
void stage_3_cemetery_begin(void)
{
	set_scroll_x(16);
	set_scroll_y(0);
	ram.palette_request_kind = PALETTE_REQUEST_SETS;
	palette_request(0x880);
	ram.palette_request_kind = PALETTE_REQUEST_SETS;
	palette_request(0xF86);
	ram.palette_request_kind = PALETTE_REQUEST_EFFECT;
	palette_request(21);
	ram.palette_request_kind = PALETTE_REQUEST_EFFECT;
	palette_request(59);
	stage_start_colour_cycles();
	play_stage_music();
	memset(ram.floor_map, 0xFF, sizeof(ram.floor_map));
	blank_screen();
	ram.map_scene = MAP_CEMETERY;
	ram.map_area = 0;
	set_area_tile_banks();
	draw_layer_columns(0, 38);
	draw_layer_columns_with_floor_map(1, 38);
	ram.in_cemetery = true;
	stage_start_play();
}

/* The cemetery's opening, its scene's routine */
void stage_3_cemetery_opening(void)
{
	stage_opening();
}

/* A frame of the cemetery's play; when boss_arrived is set the music moves to the stage's next part */
void stage_3_cemetery_play(void)
{
	stage_run();
}

/* The cemetery over: the enemies cleared */
void stage_3_cemetery_over(void)
{
	stage_over();
}

/* The cemetery's players leaving */
void stage_3_cemetery_exit(void)
{
	stage_players_exit();
}

/* Runs stage 3's closing story script for the actor until it clears scene_running, then stops the sound
   and moves to the next game step. */
void stage_3_cemetery_end_phase(void)
{
	ram.scene_running = 1;
	run_list_1_objects();
	run_child_objects();
	story_stage_3_end();
	if (!ram.scene_running)
	{
		queue_sound_always(SOUND_STOP);
		ram.game_step++;
		ram.step_phase = STAGE_4_SETUP;
		ram.step_subphase = 0;
		ram.step_countdown = 0;
	}
	stage_scroll();
	update_players();
}
