/**
 *    Name:        system/reset.c
 *    Description: clearing the variables of a stage, of a game, and the scores
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Clears the stage's variables, then places the sprites and clears the objects and their variables. */
void reset_for_stage(void)
{
	memset(ram.stage_variables, 0, sizeof(ram.stage_variables));
	reset_sprites_and_objects();
}

/* Places the sprites for the flip setting and clears the objects, the scene and object variables, the
   palette jobs and each player's entry status. */
void reset_sprites_and_objects(void)
{
	if (ram.flip_screen)
	{
		place_sprites_x(0x255);
		ram.sprite_scroll_x = 0x255;
		place_sprites_y(0x71);
		ram.sprite_scroll_y = 0x71;
	}
	else
	{
		place_sprites_x(0x15);
		ram.sprite_scroll_x = 0x15;
		place_sprites_y(0x261);
		ram.sprite_scroll_y = 0x261;
	}
	ram.sprite_scroll_x_pad = 0;
	ram.sprite_scroll_y_pad = 0;
	clear_objects();
	memset(ram.scene_variables, 0, sizeof(ram.scene_variables));
	memset(ram.object_run_variables, 0, sizeof(ram.object_run_variables));
	memset(ram.stage_run_variables, 0, sizeof(ram.stage_run_variables));
	clear_objects();
	memset(ram.palette_job_slots, 0, sizeof(ram.palette_job_slots));
	ram.marge_entry_status = 0;
	ram.homer_entry_status = 0;
	ram.bart_entry_status = 0;
	ram.lisa_entry_status = 0;
}

/* Clears the four players' scores, then the game's variables. */
void reset_for_game(void)
{
	ram.marge_score = 0;
	ram.homer_score = 0;
	ram.bart_score = 0;
	ram.lisa_score = 0;
	reset_for_play();
}

/* Clears the game's variables, name entry, grab hints and gauges, then places the sprites and clears the
   objects and their variables. */
void reset_for_play(void)
{
	memset(ram.play_variables, 0, sizeof(ram.play_variables));
	memset(ram.name_entry_variables, 0, sizeof(ram.name_entry_variables));
	ram.marge_grab_hints = 0;
	ram.homer_grab_hints = 0;
	ram.bart_grab_hints = 0;
	ram.lisa_grab_hints = 0;
	ram.marge_gauge_step = 0;
	ram.marge_gauge_delay = 0;
	ram.unused_marge_word_2 = 0;
	ram.unused_marge_byte = 0;
	ram.homer_gauge_step = 0;
	ram.homer_gauge_delay = 0;
	ram.unused_homer_word_2 = 0;
	ram.unused_homer_byte = 0;
	ram.bart_gauge_step = 0;
	ram.bart_gauge_delay = 0;
	ram.unused_bart_word_2 = 0;
	ram.unused_bart_byte = 0;
	ram.lisa_gauge_step = 0;
	ram.lisa_gauge_delay = 0;
	ram.unused_lisa_word_2 = 0;
	ram.unused_lisa_byte = 0;
	reset_sprites_and_objects();
}
