/**
 *    Name:        system/reset.c
 *    Description: clearing the variables of a stage, of a game, and the scores
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Clears the stage's variables (4870-48FF), then the objects and the tile chip's variables. */
uint16_t reset_for_stage(void)
{
	fill_bytes(ADDRESS(&ram.stage_variables), 0u, 0x90u);
	return reset_sprites_and_objects();
}

/* Sets the sprite chip's offsets for the flip setting, clears the objects, the variables the game keeps
   in the tile chip's RAM (1840-18FF) and the palette jobs (3C00-3DFF), and a byte of each player's
   record. */
uint16_t reset_sprites_and_objects(void)
{
	uint16_t count = 0, ignored16 = 0, ignored16_2 = 0;

	if (ram.flip_screen != 0u)
	{
		io_write16(sprite_chip_scroll_x, 0x255u);
		ram.sprite_scroll_x = 0x255u;
		io_write16(sprite_chip_scroll_y, 0x71u);
		ram.sprite_scroll_y = 0x71u;
	}
	else
	{
		io_write16(sprite_chip_scroll_x, 0x15u);
		ram.sprite_scroll_x = 0x15u;
		io_write16(sprite_chip_scroll_y, 0x261u);
		ram.sprite_scroll_y = 0x261u;
	}
	ram.sprite_scroll_x_pad = 0u;
	ram.sprite_scroll_y_pad = 0u;
	clear_objects(&ignored16, &ignored16_2);
	fill_bytes(ADDRESS(&ram.scene_state), 0u, 0x20u);
	fill_bytes(ADDRESS(&ram.object_run_variables), 0u, 0x80u);
	fill_bytes(ADDRESS(&ram.bonus_2_state_and_timer), 0u, 0x20u);
	clear_objects(&ignored16, &ignored16_2);
	fill_bytes(palette_jobs, 0u, 0x200u);
	count = 0u;
	ram.marge_entry_status = 0u;
	ram.homer_entry_status = 0u;
	ram.bart_entry_status = 0u;
	ram.lisa_entry_status = 0u;
	return count;
}

/* Clears the four players' scores, then the game's variables. */
uint16_t reset_for_game(void)
{
	ram.marge_score = 0u;
	ram.homer_score = 0u;
	ram.bart_score = 0u;
	ram.lisa_score = 0u;
	return reset_for_play();
}

/* Clears the game's variables (4860-48FF, 3840-386F, the players' countdowns), then the objects and the
   tile chip's variables. */
uint16_t reset_for_play(void)
{
	fill_bytes(ADDRESS(&ram.play_variables), 0u, 0xA0u);
	fill_bytes(name_entry_state, 0u, 0x30u);
	ram.marge_grab_hints = 0u;
	ram.homer_grab_hints = 0u;
	ram.bart_grab_hints = 0u;
	ram.lisa_grab_hints = 0u;
	ram.marge_gauge_step = 0u;
	ram.marge_gauge_delay = 0u;
	ram.unused_marge_word_2 = 0u;
	ram.unused_marge_byte = 0u;
	ram.homer_gauge_step = 0u;
	ram.homer_gauge_delay = 0u;
	ram.unused_homer_word_2 = 0u;
	ram.unused_homer_byte = 0u;
	ram.bart_gauge_step = 0u;
	ram.bart_gauge_delay = 0u;
	ram.unused_bart_word_2 = 0u;
	ram.unused_bart_byte = 0u;
	ram.lisa_gauge_step = 0u;
	ram.lisa_gauge_delay = 0u;
	ram.unused_lisa_word_2 = 0u;
	ram.unused_lisa_byte = 0u;
	return reset_sprites_and_objects();
}
