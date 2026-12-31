/**
 *    Name:        system/reset.c
 *    Description: clearing the variables of a stage, of a game, and the scores
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    31-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Clears the stage's variables, then places the sprites and clears the objects and their variables. */
void reset_for_stage(void)
{
	CLEAR_FIELDS(&game, text_colour, players_push_y);
	reset_sprites_and_objects();
}

/* Places the sprites for the flip setting and clears the objects, the scene and object variables, the
   palette jobs and each player's entry status. */
void reset_sprites_and_objects(void)
{
	if (game.flip_screen)
	{
		place_sprites_x(0x255);
		game.sprite_scroll_x = 0x255;
		place_sprites_y(0x71);
		game.sprite_scroll_y = 0x71;
	}
	else
	{
		place_sprites_x(0x15);
		game.sprite_scroll_x = 0x15;
		place_sprites_y(0x261);
		game.sprite_scroll_y = 0x261;
	}
	game.sprite_scroll_x_pad = 0;
	game.sprite_scroll_y_pad = 0;
	clear_objects();
	CLEAR_FIELDS(&game, scene_state, maggie_rescuer);
	CLEAR_FIELDS(&game, least_attacked_player, enemy_random_number);
	CLEAR_FIELDS(&game, back_scroll_line_y, player_balloons_off);
	clear_objects();
	memset(game.palette_job_slots, 0, sizeof(game.palette_job_slots));
	game.player_variables[0].entry_status = 0;
	game.player_variables[1].entry_status = 0;
	game.player_variables[2].entry_status = 0;
	game.player_variables[3].entry_status = 0;
}

/* Clears the four players' scores, then the game's variables. */
void reset_for_game(void)
{
	game.player_variables[0].score = 0;
	game.player_variables[1].score = 0;
	game.player_variables[2].score = 0;
	game.player_variables[3].score = 0;
	reset_for_play();
}

/* Clears the game's variables, name entry, grab hints and gauges, then places the sprites and clears the
   objects and their variables. */
void reset_for_play(void)
{
	CLEAR_FIELDS(&game, rank, players_push_y);
	CLEAR_FIELDS(&game, name_entry_state, name_entry_repeat_waits);
	game.player_variables[0].grab_hints = 0;
	game.player_variables[1].grab_hints = 0;
	game.player_variables[2].grab_hints = 0;
	game.player_variables[3].grab_hints = 0;
	game.player_gauges[0].gauge_step = 0;
	game.player_gauges[0].gauge_delay = 0;
	game.player_gauges[0].unused_04 = 0;
	game.player_gauges[0].unused_06 = 0;
	game.player_gauges[1].gauge_step = 0;
	game.player_gauges[1].gauge_delay = 0;
	game.player_gauges[1].unused_04 = 0;
	game.player_gauges[1].unused_06 = 0;
	game.player_gauges[2].gauge_step = 0;
	game.player_gauges[2].gauge_delay = 0;
	game.player_gauges[2].unused_04 = 0;
	game.player_gauges[2].unused_06 = 0;
	game.player_gauges[3].gauge_step = 0;
	game.player_gauges[3].gauge_delay = 0;
	game.player_gauges[3].unused_04 = 0;
	game.player_gauges[3].unused_06 = 0;
	reset_sprites_and_objects();
}
