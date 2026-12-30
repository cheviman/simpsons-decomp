/**
 *    Name:        stages/rank.c
 *    Description: the game's rank (direct page 61) and the HURRY UP's timer
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Works out the game's rank (at most 31) from its terms, each frame of play. */
void rank_update(void)
{
	ram.rank = 0u;
	rank_count_frame();
	rank_add_base();
	rank_add_players();
	rank_add_time_step();
	rank_add_scene();
	rank_check_frame_limit();
	set_spawn_level();
	hurry_up_timer();
	if (ram.rank > 0x1Fu)
		ram.rank = 0x1Fu;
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
	const uint8_t *amounts = NULL;

	amounts = rank_base;
	if (ram.in_attract != 0u)
		setting = 1u;
	else
		setting = ram.difficulty_setting;
	ram.rank += amounts[setting];
}

/* Adds the term for the players in the game */
void rank_add_players(void)
{
	ram.rank += rank_by_players[ram.player_count - 1];
}

/* Raises the time step (up to 5) each time the scene's time passes, and adds it */
void rank_add_time_step(void)
{
	if (ram.rank_frames < rank_step_times[ram.scene])
	{
		ram.rank += ram.rank_time_step;
		return;
	}
	if (++ram.rank_time_step > 5u)
		ram.rank_time_step = 5u;
	ram.rank_frames = 0u;
	ram.rank += ram.rank_time_step;
}

/* Adds the scene's term */
void rank_add_scene(void)
{
	ram.rank += rank_by_scene[ram.scene];
}

/* Compares a count with the scene's limit; the result is not used */
void rank_check_frame_limit(void)
{
}

/* Counts idle frames; after 256 puts in the HURRY UP */
void hurry_up_timer(void)
{
	uint32_t slot_found = 0;
	struct object *hurry_object = NULL;

	ram.hurry_up_frames++;
	if (ram.hurry_up_out != 0u)
		ram.hurry_up_frames = 0u;
	if (ram.enemies_entered != 0u)
		ram.hurry_up_frames = 0u;
	if (ram.stage_scrolls_on == 0u)
		ram.hurry_up_frames = 0u;
	if (ram.camera_x_held != 0u)
		ram.hurry_up_frames = 0u;
	if (ram.camera_y_held != 0u)
		ram.hurry_up_frames = 0u;
	if (ram.camera_x_speed != 0u)
		ram.hurry_up_frames = 0u;
	if (ram.hurry_up_frames < 0x100u)
		return;
	vector_find_free_slot(2u, &hurry_object, &slot_found);
	ram.hurry_up_object = ADDRESS(hurry_object);
	ram.hurry_up_out = 1u;
	hurry_object->type = 8;
	ram.hurry_up_frames = 0u;
}

/* The level of the spawns the stage puts in: the players less one, plus the difficulty (1 in the
   attract) */
void set_spawn_level(void)
{
	ram.difficulty = (ram.player_count - 1u) & 3u;
	if (ram.in_attract != 0u)
		ram.difficulty++;
	else
		ram.difficulty += ram.difficulty_setting;
}
