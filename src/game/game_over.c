/**
 *    Name:        game/game_over.c
 *    Description: GAME OVER and the high score check
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* The game over phase, by game_step, the gauges hidden */
void game_over_phase(void)
{
	ram.gauges_shown = 0u;
	switch (ram.game_step & 0x7Fu)
	{
	case GAME_OVER_START:
		game_over_start();
		return;
	case GAME_OVER_SHOW:
		game_over_show();
		return;
	case GAME_OVER_WAIT:
		game_over_wait();
		return;
	}
}

/* Starts GAME OVER: the fixed layer's texts cleared, every palette job stopped, a palette effect and the
   screen darkened */
void game_over_start(void)
{
	queue_job(0u, 1u);
	fill_bytes(palette_jobs, 0u, 0x200u);
	ram.palette_request_kind = PALETTE_REQUEST_EFFECT;
	palette_request(0xBu);
	ram.palette_request_kind = PALETTE_REQUEST_DARKEN;
	palette_request(0x1E80u);
	ram.game_step++;
}

/* Once the fixed layer is clear, shows GAME OVER for scene_timer's 384 frames */
void game_over_show(void)
{
	if (ram.layer_clear_pending != 0u)
		return;
	ram.window_bank = GAUGES_DATA;
	game_over_draw();
	ram.scene_timer = 0x180u;
	ram.game_step++;
}

/* Waits for scene_timer, then the game's end */
void game_over_wait(void)
{
	if (--ram.scene_timer != 0u)
		return;
	game_finish();
}

/* Clears the screen and checks each player's score against the high scores: the name entry when one gets
   in, else the game's end */
void game_finish(void)
{
	uint32_t in_high_scores = 0;
	uint16_t score = 0;
	struct word_variable *score_address = NULL;

	scroll_layer_a_by_lines(0u);
	clear_sprites();
	clear_tile_layers();
	score_address = WORD_VARIABLE(ADDRESS(&ram.marge_score));
	for (ram.finish_scores_left = 4u; ram.finish_scores_left != 0u; ram.finish_scores_left--)
	{
		score = score_address->value;
		high_score_rank(&score, &in_high_scores);
		if (in_high_scores)
		{
			reset_for_stage();
			ram.mode_phase = NAME_ENTRY_PHASE;
			ram.game_step = 0u;
			return;
		}
		score_address = AFTER(score_address, 4);
	}
	end_game();
}
