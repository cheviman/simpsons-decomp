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
	ram.rank = 0;
	rank_count_frame();
	rank_add_base();
	rank_add_players();
	rank_add_time_step();
	rank_add_scene();
	rank_check_frame_limit();
	set_spawn_level();
	hurry_up_timer();
	if (ram.rank > 31)
		ram.rank = 31;
}

/* Counts the frames toward the rank's next time step */
void rank_count_frame(void)
{
	ram.rank_frames++;
}

/* Adds the difficulty's base (the attract's is 1) */
void rank_add_base(void)
{
	uint8_t setting;

	if (ram.in_attract)
		setting = 1;
	else
		setting = ram.difficulty_setting;
	ram.rank += rank_base[setting];
}

/* Adds the term for the players in the game */
void rank_add_players(void)
{
	ram.rank += rank_by_players[ram.player_count - 1];
}

/* Raises the time step (up to 5) each time the scene's time passes, and adds it */
void rank_add_time_step(void)
{
	if (ram.rank_frames >= rank_step_times[ram.scene])
	{
		if (++ram.rank_time_step > 5)
			ram.rank_time_step = 5;
		ram.rank_frames = 0;
	}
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
	ram.hurry_up_frames++;
	if (ram.hurry_up_out)
		ram.hurry_up_frames = 0;
	if (ram.enemies_entered != 0)
		ram.hurry_up_frames = 0;
	if (!ram.stage_scrolls_on)
		ram.hurry_up_frames = 0;
	if (ram.camera_x_held)
		ram.hurry_up_frames = 0;
	if (ram.camera_y_held)
		ram.hurry_up_frames = 0;
	if (ram.camera_x_speed != 0)
		ram.hurry_up_frames = 0;
	if (ram.hurry_up_frames < 256)
		return;
	struct object *hurry_object;
	vector_find_free_slot(2, &hurry_object);
	set_hurry_up_object(hurry_object);
	ram.hurry_up_out = true;
	hurry_object->type = 8;
	ram.hurry_up_frames = 0;
}

/* The level of the spawns the stage puts in: the players less one, plus the difficulty (1 in the
   attract) */
void set_spawn_level(void)
{
	ram.difficulty = (ram.player_count - 1) & 3;
	if (ram.in_attract)
		ram.difficulty++;
	else
		ram.difficulty += ram.difficulty_setting;
}
