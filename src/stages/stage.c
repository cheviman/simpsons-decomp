/**
 *    Name:        stages/stage.c
 *    Description: what every stage shares: its opening, its frame, its end
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* A frame of a stage's opening: its scene's routine from scene_routines (a story script for the actor)
   runs until it clears scene_running, then the stage plays; in the attract's demo it is skipped at once */
void stage_opening(void)
{
	if (ram.in_attract != 0u)
	{
		ram.step_phase++;
		check_collisions();
		update_players();
		return;
	}
	ram.scene_running = 1u;
	run_child_objects();
	ram.window_bank = scene_routines[ram.scene].bank;
	switch (ram.scene)
	{
	case SCENE_STAGE_1:
		stage_1_events();
		break;
	case SCENE_STAGE_2:
		stage_2_events();
		break;
	case 2:
	case 7:
	case 10:
		scene_routine_nothing();
		break;
	case SCENE_FOREST:
		stage_3_forest_events();
		break;
	case SCENE_CEMETERY:
		stage_3_cemetery_events();
		break;
	case SCENE_STAGE_4:
		stage_4_events();
		break;
	case SCENE_STAGE_5:
		stage_5_events();
		break;
	case SCENE_STAGE_6:
		stage_6_events();
		break;
	case SCENE_STAGE_7:
		stage_7_events();
		break;
	case SCENE_STAGE_8:
		stage_8_events();
		break;
	}
	if (ram.scene_running != 0u)
	{
		check_collisions();
		update_players();
		return;
	}
	ram.step_phase++;
	check_collisions();
	update_players();
}

/* A frame of a stage's play: the rank, the hits, the spawns, every object list, the players' objects,
   the players' handling and the check that someone still plays */
void stage_play_frame(void)
{
	ram.window_bank = GAUGES_DATA;
	rank_update();
	check_collisions();
	spawn_stage_objects();
	run_list_1_objects();
	run_enemies();
	run_child_objects();
	run_stage_event();
	ram.window_bank = PLAYERS_DATA;
	player_run_all();
	ram.window_bank = STORIES_DATA;
	players_update_second_sprites();
	ram.window_bank = STAGES_DATA;
	stage_scroll();
	update_players();
	game_phase_check();
}

/* Sets the stage's and both tile layers' scroll x (and their last frame's copies) and clears the layers'
   x offsets */
void set_scroll_x(uint16_t scroll_x)
{
	ram.layer_a_scroll_x = scroll_x;
	ram.layer_b_scroll_x = scroll_x;
	ram.layer_a_last_scroll_x = scroll_x;
	ram.layer_b_last_scroll_x = scroll_x;
	ram.camera_x = scroll_x;
	ram.last_stage_scroll_x = scroll_x;
	ram.layer_a_offset_x = 0u;
	ram.layer_b_offset_x = 0u;
}

/* Sets the stage's and both tile layers' scroll y (and their last frame's copies) and clears the layers'
   y offsets */
void set_scroll_y(uint16_t scroll_y)
{
	ram.layer_a_scroll_y = scroll_y;
	ram.layer_b_scroll_y = scroll_y;
	ram.layer_a_last_scroll_y = scroll_y;
	ram.layer_b_last_scroll_y = scroll_y;
	ram.camera_y = scroll_y;
	ram.last_stage_scroll_y = scroll_y;
	ram.layer_a_offset_y = 0;
	ram.layer_b_offset_y = 0u;
}

/* Marks the stage over for the players' objects, clears the enemies and moves to the next phase */
void stage_over(void)
{
	ram.players_stop_request = 1u;
	clear_enemy_objects();
	ram.step_phase++;
	update_players();
}

/* A frame of the players leaving the stage: when they are all out the stage's players are noted again,
   the next phase starts and it returns done (carry) */
void stage_players_exit(uint32_t *p_players_out)
{
	uint32_t players_out = 0;

	ram.scene_running = 1u;
	run_list_1_objects();
	run_child_objects();
	ram.window_bank = PLAYERS_DATA;
	player_run_all();
	update_players();
	if (ram.players_all_idle == 0u)
		players_out = scene_routine_nothing();
	else
	{
		ram.players_present = ram.players_playing;
		ram.step_phase++;
		players_out = 1u;
	}
	*p_players_out = players_out;
}

/* Does nothing and returns not done: the story scenes' routine, and the players not all out yet */
uint32_t scene_routine_nothing(void)
{
	return 0u;
}

/* Sets current_scene from step_scenes by game_step */
void set_step_scene(void)
{
	ram.scene = step_scenes[ram.game_step];
}

/* Plays the music of the scene's current part (stage_part) */
void play_stage_music(void)
{
	play_scene_music(stage_music_lists);
}

/* Plays the scene's music again after a continue, from its own table */
void resume_stage_music(void)
{
	play_scene_music(resumed_stage_music_lists);
}

/* Sends the sound commands of the scene's music part from the given table (two in scene 6), unless
   boss_beaten */
void play_scene_music(const uint16_t **music_by_scene)
{
	uint8_t part_offset = 0;
	const uint16_t *music_at = NULL;

	if (ram.boss_beaten != 0u)
		return;
	part_offset = ram.stage_part << 1;
	if (ram.scene == SCENE_STAGE_5)
		part_offset <<= 1;
	music_at = music_by_scene[ram.scene] + part_offset / 2;
	queue_sound_unless_attract(*music_at);
	if (ram.scene == SCENE_STAGE_5)
		queue_sound_unless_attract(music_at[1]);
}
