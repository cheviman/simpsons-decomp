/**
 *    Name:        attract/title.c
 *    Description: the attract's title screen (its end) and the title shown after a coin
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* The title's second phase: the layers keep sliding; when attract_timer runs out the copyright gives way
   to the Binky and Bongo notices */
void title_show_notices(void)
{
	title_scroll_layers();
	if (--ram.attract_timer != 0)
		return;
	print_game_text(0, 0x82);
	print_game_text(0, 16);
	print_game_text(0, 17);
	ram.mode_phase++;
}

/* The title's last phase: when attract_timer runs out again, the scroll, the objects and the background
   colour are reset and the attract moves to its next step */
void title_end(void)
{
	title_scroll_layers();
	if (--ram.attract_timer != 0)
		return;
	ram.layer_a_scroll_y = 0;
	ram.layer_b_scroll_y = 0;
	clear_objects();
	ram.palette_request_kind = PALETTE_REQUEST_BACKGROUND_COLOUR;
	palette_request(0);
	ram.mode_step++;
	ram.mode_phase = HIGH_SCORES_START;
	ram.game_step = 0;
	ram.step_phase = 0;
	ram.step_subphase = 0;
	ram.step_countdown = 0;
}

/* Slides the two tile layers so much of a pixel (of 256) a frame, layer A one way and layer B the other. */
void scroll_layers_apart(uint32_t step)
{
	uint32_t moved_layer_a_x = ((ram.layer_a_scroll_x << 8) | ram.layer_a_scroll_x_fraction) - step;

	ram.layer_a_scroll_x = moved_layer_a_x >> 8;
	ram.layer_a_scroll_x_fraction = moved_layer_a_x;
	uint32_t moved_layer_b_x = ((ram.layer_b_scroll_x << 8) | ram.layer_b_scroll_x_fraction) + step;
	ram.layer_b_scroll_x = moved_layer_b_x >> 8;
	ram.layer_b_scroll_x_fraction = moved_layer_b_x;
}

/* Slides the title's two tile layers a quarter of a pixel a frame, layer A one way and layer B the other */
void title_scroll_layers(void)
{
	scroll_layers_apart(PIXELS(1) / 4);
}

/* The attract's step after a coin that gave no credit yet: the title with INSERT COIN, by mode_phase */
void attract_coin_title(void)
{
	switch (ram.mode_phase & 0x7F)
	{
	case COIN_TITLE_START:
		coin_title_start();
		return;
	case COIN_TITLE_DRAW:
		coin_title_draw();
		return;
	case COIN_TITLE_BLINK:
		coin_title_blink();
		return;
	}
}

/* Queues the tile layers' clear for the title after a coin */
void coin_title_start(void)
{
	queue_job(0, 0);
	ram.mode_phase++;
}

/* Once the layers are clear, clears the scores, the sound and the objects and draws the title with its
   two halves apart */
void coin_title_draw(void)
{
	if (ram.layer_clear_pending)
		return;
	reset_for_game();
	scroll_layer_a_by_lines(false);
	queue_sound(SOUND_STOP);
	clear_objects();
	attract_title_draw();
	ram.layer_a_scroll_x = -128;
	ram.layer_b_scroll_x = 128;
}

/* Makes INSERT COIN blink: printed or erased every 32 frames by frame_count */
void coin_title_blink(void)
{
	uint8_t erase = 0;

	if (ram.frame_count & 0x20)
		erase = 0x80;
	print_game_text(0x80, erase + 18);
}
