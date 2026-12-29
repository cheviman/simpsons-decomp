/**
 *    Name:        stages/rank.c
 *    Description: the game's rank (direct page 61) and the HURRY UP's timer
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Works out the game's rank (at most 1F) from its terms, each frame of play */
void rank_update(void)
{
	uint8_t start_rank = 0;

	ram.rank = 0u;
	rank_count_frame();
	rank_add_base();
	rank_add_players();
	rank_add_time_step();
	rank_add_scene();
	rank_check_frame_limit();
	set_spawn_level();
	hurry_up_timer();
	start_rank = 0x1Fu;
	if (ram.rank > 0x1Fu)
		ram.rank = start_rank;
}

/* Counts the frames toward the rank's next time step */
void rank_count_frame(void)
{
	ram.rank_frames++;
}

/* Adds the difficulty's base (the attract's is 1) */
void rank_add_base(void)
{
	uint8_t setting = 0;
	uint16_t amounts = 0;

	amounts = rank_base_ADDRESS;
	if (ram.in_attract != 0u)
		setting = 1u;
	else
		setting = ram.difficulty_setting;
	ram.rank += RANK_AMOUNT(amounts + (int8_t)setting);
}

/* Adds the term for the players in the game */
void rank_add_players(void)
{
	ram.rank += rank_by_players[(int8_t)((uint8_t)(ram.player_count - 1u))];
}

/* Raises the time step (up to 5) each time the scene's time passes, and adds it */
void rank_add_time_step(void)
{
	uint8_t time_step = 0;
	uint16_t scene_frames = 0;

	scene_frames = ram.rank_frames;
	if (scene_frames < rank_step_times[(int8_t)((uint8_t)((uint32_t)ram.scene << 1)) / 2])
	{
		ram.rank += ram.rank_time_step;
		return;
	}
	ram.rank_time_step++;
	time_step = 5u;
	if (ram.rank_time_step > 5u)
		ram.rank_time_step = time_step;
	ram.rank_frames = 0u;
	ram.rank += ram.rank_time_step;
}

/* Adds the scene's term */
void rank_add_scene(void)
{
	ram.rank += rank_by_scene[(int8_t)ram.scene];
}

/* Compares a count with the scene's limit; the result is not used */
void rank_check_frame_limit(void)
{
	uint16_t waited_frames = 0;

	waited_frames = ram.camera_wait_frames;
}

/* Counts idle frames; after 256 puts in the HURRY UP */
void hurry_up_timer(void)
{
	uint32_t carry = 0;
	uint8_t list_number = 0;
	struct object *hurry_object = NULL;
	uint8_t enemies_in_play = 0;
	uint16_t old_hurry_frames = 0, new_hurry_frames = 0, hurry_frames = 0;

	old_hurry_frames = ram.hurry_up_frames;
	new_hurry_frames = old_hurry_frames + 1u;
	ram.hurry_up_frames = new_hurry_frames;
	if (ram.hurry_up_out != 0u)
		ram.hurry_up_frames = 0u;
	enemies_in_play = io_read8(enemies_entered);
	if (enemies_in_play != 0u)
		ram.hurry_up_frames = 0u;
	if (ram.stage_scrolls_on == 0u)
		ram.hurry_up_frames = 0u;
	if (ram.camera_x_held != 0u)
		ram.hurry_up_frames = 0u;
	if (ram.camera_y_held != 0u)
		ram.hurry_up_frames = 0u;
	if ((uint16_t)ram.camera_x_speed != 0u)
		ram.hurry_up_frames = 0u;
	hurry_frames = ram.hurry_up_frames;
	if (hurry_frames < 0x100u)
		return;
	list_number = 2u;
	vector_find_free_slot(list_number, &hurry_object, &carry);
	ram.hurry_up_object = ADDRESS(hurry_object);
	ram.hurry_up_out = 1u;
	hurry_object->type = 8;
	ram.hurry_up_frames = 0u;
}

/* The level of the spawns the stage puts in: the players less one, plus the difficulty (1 in the
   attract) */
void set_spawn_level(void)
{
	uint8_t level = 0;

	level = (ram.player_count - 1u) & 3u;
	if (ram.in_attract != 0u)
		level++;
	else
		level += ram.difficulty_setting;
	ram.difficulty = level;
}
