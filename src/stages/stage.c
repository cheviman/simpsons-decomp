/**
 *    Name:        stages/stage.c
 *    Description: what every stage shares: its opening, its frame, its end
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* A frame of a stage's opening: its scene's routine from scene_routines (a story script for the actor)
   runs until it clears scene_running, then the stage plays; in the attract's demo it is skipped at once */
uint16_t stage_opening(void)
{
	struct object *ignored_object_3 = NULL;
	uint32_t carry = 0;
	uint16_t ignored16 = 0, ignored16_2 = 0, ignored16_3 = 0, u = 0;
	uint16_t routine_record = 0;

	if (ram.in_attract != 0u)
	{
		ram.step_phase++;
		check_collisions(&ignored16, &ignored16_2);
		update_players(&ignored_object_3, &u, &ignored16_2, &carry);
		return u;
	}
	ram.scene_running = 1u;
	run_child_objects(0u);
	routine_record = scene_routines_ADDRESS + (int8_t)(((uint32_t)ram.scene << 1) << 1);
	ram.window_bank = SCENE_ROUTINE(routine_record)->bank;
	set_lines(ram.window_bank);
	switch ((uint16_t)(routine_record + 1u))
	{
	case scene_routines_ADDRESS + 0x1u:
		stage_1_events();
		break;
	case scene_routines_ADDRESS + 0x5u:
		stage_2_events();
		break;
	case scene_routines_ADDRESS + 0x9u:
	case scene_routines_ADDRESS + 0x1Du:
	case scene_routines_ADDRESS + 0x29u:
		scene_routine_nothing();
		break;
	case scene_routines_ADDRESS + 0xDu:
		stage_3_forest_events();
		break;
	case scene_routines_ADDRESS + 0x11u:
		stage_3_cemetery_events();
		break;
	case scene_routines_ADDRESS + 0x15u:
		stage_4_events();
		break;
	case scene_routines_ADDRESS + 0x19u:
		stage_5_events();
		break;
	case scene_routines_ADDRESS + 0x21u:
		stage_6_events();
		break;
	case scene_routines_ADDRESS + 0x25u:
		stage_7_events();
		break;
	case scene_routines_ADDRESS + 0x2Du:
		stage_8_events();
		break;
	}
	if (ram.scene_running != 0u)
	{
		check_collisions(&ignored16, &ignored16_2);
		update_players(&ignored_object_3, &u, &ignored16_2, &carry);
		return u;
	}
	ram.step_phase++;
	check_collisions(&ignored16, &ignored16_2);
	update_players(&ignored_object_3, &u, &ignored16_2, &carry);
	return u;
}

/* A frame of a stage's play: the rank, the hits, the spawns, every object list, the players' objects,
   the players' handling and the check that someone still plays */
void stage_play_frame(uint16_t *p_u, uint32_t *p_left_caller)
{
	struct object *ignored_object_3 = NULL;
	uint32_t carry = 0;
	uint16_t ignored16 = 0, ignored16_2 = 0, ignored16_3 = 0, u = 0;

	ram.window_bank = 0x20u;
	set_lines(ram.window_bank);
	rank_update();
	check_collisions(&ignored16, &ignored16_2);
	spawn_stage_objects();
	run_list_1_objects(&ignored16, p_left_caller);
	*p_left_caller = run_enemies(*p_left_caller);
	run_child_objects(ignored16);
	run_stage_event();
	ram.window_bank = 0x1Cu;
	set_lines(ram.window_bank);
	player_run_all();
	ram.window_bank = 0x1Fu;
	set_lines(ram.window_bank);
	u = ADDRESS(players_update_second_sprites());
	ram.window_bank = 0x13u;
	set_lines(ram.window_bank);
	stage_scroll(u);
	update_players(&ignored_object_3, &u, &ignored16_2, &carry);
	u = game_phase_check(u);
	*p_u = u;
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
	ram.layer_a_offset_y = 0u;
	ram.layer_b_offset_y = 0u;
}

/* Marks the stage over for the players' objects, clears the enemies and moves to the next phase */
uint16_t stage_over(void)
{
	struct object *ignored_object = NULL;
	uint32_t carry = 0;
	uint16_t ignored16 = 0, ignored16_2 = 0, u = 0;

	io_write8(players_stop_request, 1u);
	clear_enemy_objects();
	ram.step_phase++;
	update_players(&ignored_object, &u, &ignored16_2, &carry);
	return u;
}

/* A frame of the players leaving the stage: when they are all out the stage's players are noted again,
   the next phase starts and it returns done (carry) */
void stage_players_exit(uint16_t *p_u, uint32_t *p_left_caller, uint32_t *p_players_out)
{
	struct object *ignored_object_2 = NULL;
	uint32_t players_out = *p_players_out;
	uint16_t ignored16 = 0, ignored16_2 = 0, ignored16_3 = 0, u = 0;
	uint8_t players_signal = 0;

	ram.scene_running = 1u;
	run_list_1_objects(&ignored16, p_left_caller);
	run_child_objects(ignored16);
	ram.window_bank = 0x1Cu;
	set_lines(ram.window_bank);
	player_run_all();
	update_players(&ignored_object_2, &u, &ignored16_3, &players_out);
	players_signal = io_read8(players_all_idle);
	if (players_signal == 0u)
		players_out = scene_routine_nothing();
	else
	{
		ram.players_present = ram.players_playing;
		ram.step_phase++;
		players_out = 1u;
	}
	*p_u = u;
	*p_players_out = players_out;
}

/* Does nothing and returns not done: the story scenes' routine, and the players not all out yet */
uint32_t scene_routine_nothing(void)
{
	uint32_t players_out = 0;

	players_out = 0u;
	return players_out;
}

/* Sets current_scene from step_scenes by game_step */
void set_step_scene(void)
{
	ram.scene = step_scenes[(int8_t)ram.game_step];
}

/* Plays the music of the scene's current part (stage_part) */
void play_stage_music(void)
{
	uint16_t music_by_scene = 0;

	music_by_scene = stage_music_lists_ADDRESS;
	play_scene_music(music_by_scene);
}

/* Plays the scene's music again after a continue, from its own table */
void resume_stage_music(void)
{
	uint16_t music_by_scene = 0;

	music_by_scene = resumed_stage_music_lists_ADDRESS;
	play_scene_music(music_by_scene);
}

/* Sends the sound commands of the scene's music part from the given table (two in scene 6), unless
   boss_beaten */
void play_scene_music(uint16_t music_by_scene)
{
	uint8_t part_offset = 0;
	uint16_t command = 0, scene_music = 0;
	uint16_t music_at = 0, music_command = 0, second_command = 0;

	if (ram.boss_beaten != 0u)
		return;
	scene_music = mem_read16(music_by_scene + (int8_t)((uint32_t)ram.scene << 1));
	part_offset = (uint32_t)ram.stage_part << 1;
	if (ram.scene == 6u)
		part_offset = (uint32_t)part_offset << 1;
	music_at = scene_music + (int8_t)part_offset;
	scene_music = music_at + 2u;
	music_command = mem_read16(music_at);
	command = music_command;
	queue_sound_unless_attract(command);
	if (ram.scene == 6u)
	{
		second_command = mem_read16(scene_music);
		command = second_command;
		queue_sound_unless_attract(command);
	}
}
