/**
 *    Name:        game/game_over.c
 *    Description: GAME OVER and the high score check
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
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
	case 0:
		game_over_start();
		return;
	case 1:
		game_over_show();
		return;
	case 2:
		game_over_wait();
		return;
	}
}

/* Starts GAME OVER: the fixed layer's texts cleared, every palette job stopped, a palette effect and the
   screen darkened */
void game_over_start(void)
{
	uint8_t delay = 0;
	uint16_t count = 0, job = 0, request = 0;

	delay = 0u;
	do
	{
		delay++;
	} while (delay != 4u);
	job = 1u;
	queue_job(job);
	fill_bytes(palette_jobs, 0u, 0x200u);
	count = 0u;
	ram.palette_request_kind = 2u;
	request = 0xBu;
	count = palette_request(count, request);
	ram.palette_request_kind = 4u;
	request = 0x1E80u;
	palette_request(count, request);
	ram.game_step++;
}

/* Once the fixed layer is clear, shows GAME OVER for scene_timer's 384 frames */
void game_over_show(void)
{
	if (ram.layer_clear_pending != 0u)
		return;
	ram.window_bank = 0x20u;
	set_lines(ram.window_bank);
	game_over_draw();
	ram.scene_timer = 0x180u;
	ram.game_step++;
}

/* Waits for scene_timer, then the game's end */
void game_over_wait(void)
{
	uint16_t timer_before = 0;

	timer_before = ram.scene_timer;
	ram.scene_timer = timer_before - 1u;
	if (timer_before != 1u)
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
	uint8_t old_scroll_control = 0, scores_left = 0;

	old_scroll_control = io_read8(tile_chip_scroll_control);
	io_write8(tile_chip_scroll_control, 0u);
	clear_sprites();
	clear_tile_layers();
	score_address = WORD_VARIABLE(ADDRESS(&ram.marge_score));
	ram.finish_scores_left = 4u;
	do
	{
		score = score_address->value;
		high_score_rank(&score, &in_high_scores);
		if (in_high_scores)
		{
			reset_for_stage();
			ram.mode_phase = 4u;
			ram.game_step = 0u;
			return;
		}
		score_address = AFTER(score_address, 4);
		scores_left = ram.finish_scores_left;
		ram.finish_scores_left = scores_left - 1u;
	} while (scores_left != 1u);
	end_game();
}
