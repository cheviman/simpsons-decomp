/**
 *    Name:        attract/sequence.c
 *    Description: the attract mode: its scenes until a credit starts the game
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* The game's state 1, at each frame: with no credits runs the attract's scene (a coin skips to its scene
   5), with credits starts the game (state 2). */
void attract(uint16_t controls_port)
{
	uint8_t credits_high = 0;
	uint16_t slot_1_credit_count = 0, slot_2_credit_count = 0, slot_3_credit_count = 0, slot_4_credit_count = 0, credit_count = 0;

	ram.in_attract = 1u;
	ram.gauges_shown = 0u;
	if (ram.separate_coin_slots != 0u)
	{
		slot_1_credit_count = ram.slot_credits;
		credits_high = (uint8_t)(slot_1_credit_count >> 8);
		if (slot_1_credit_count == 0u)
		{
			slot_2_credit_count = ram.slot_2_credits;
			credits_high = (uint8_t)(slot_2_credit_count >> 8);
			if (slot_2_credit_count == 0u)
			{
				slot_3_credit_count = ram.slot_3_credits;
				credits_high = (uint8_t)(slot_3_credit_count >> 8);
				if (slot_3_credit_count == 0u)
				{
					slot_4_credit_count = ram.slot_4_credits;
					credits_high = (uint8_t)(slot_4_credit_count >> 8);
					if (slot_4_credit_count == 0u)
					{
						if (ram.coins_inserted != 0u)
						{
							ram.mode_step++;
							ram.mode_phase = 0u;
							ram.game_step = 0u;
							ram.step_phase = 0u;
							ram.step_subphase = 0u;
							ram.step_countdown = 0u;
							ram.mode_step = 5u;
						}
						switch ((int8_t)(uint8_t)((uint32_t)ram.mode_step << 1))
						{
						case 0:
							attract_opening_scene(controls_port);
							break;
						case 2:
							attract_demo(controls_port);
							break;
						case 4:
							attract_title(controls_port);
							break;
						case 6:
							attract_high_scores(controls_port);
							break;
						case 8:
							attract_warning(controls_port);
							break;
						case 10:
							attract_coin_title();
							break;
						}
						return;
					}
				}
			}
		}
	}
	else
	{
		credit_count = ram.credits;
		credits_high = (uint8_t)(credit_count >> 8);
		if (credit_count == 0u)
		{
			if (ram.coins_inserted != 0u)
			{
				ram.mode_step++;
				ram.mode_phase = 0u;
				ram.game_step = 0u;
				ram.step_phase = 0u;
				ram.step_subphase = 0u;
				ram.step_countdown = 0u;
				ram.mode_step = 5u;
			}
			switch ((int8_t)(uint8_t)((uint32_t)ram.mode_step << 1))
			{
			case 0:
				attract_opening_scene(controls_port);
				break;
			case 2:
				attract_demo(controls_port);
				break;
			case 4:
				attract_title(controls_port);
				break;
			case 6:
				attract_high_scores(controls_port);
				break;
			case 8:
				attract_warning(controls_port);
				break;
			case 10:
				attract_coin_title();
				break;
			}
			return;
		}
		ram.players_joined = 0u;
	}
	ram.players_joined = credits_high;
	ACROSS16(ram.player_variables, 0) = 0u;
	ram.homer_lives = 0u;
	ram.bart_lives = 0u;
	ram.lisa_lives = 0u;
	ram.marge_state = 0u;
	ram.homer_state = 0u;
	ram.bart_state = 0u;
	ram.lisa_state = 0u;
	ram.in_attract = 0u;
	ram.players_playing = 0u;
	ram.game_mode++;
	ram.mode_step = 0u;
	ram.mode_phase = 0u;
	ram.game_step = 0u;
	ram.step_phase = 0u;
	ram.step_subphase = 0u;
	ram.step_countdown = 0u;
	ram.game_mode = 2u;
	ram.unused_mode_word = 0u;
	ram.attract_timer = 0u;
	ram.scene_timer &= 0xFFu;
	ram.step_timer = 0u;
	ram.unused_mode_byte = 0u;
}

/* The attract's scene 0 by its step: the screens cleared, then bank 20's opening run step by step, then
   the next scene. */
void attract_opening_scene(uint16_t controls_port)
{
	switch ((int8_t)(uint8_t)((uint32_t)ram.mode_phase << 1))
	{
	case 0:
		attract_clear_screen();
		return;
	case 2:
		attract_wait_clear();
		return;
	case 4:
		attract_opening_run(controls_port);
		return;
	case 6:
		attract_next_scene();
		return;
	}
}

/* Queues the clearing of the three layers and scrolls both layers to FFF0. */
void attract_clear_screen(void)
{
	uint16_t job = 0;

	job = 0u;
	queue_job(job);
	ram.layer_a_scroll_x = 0xFFF0u;
	ram.layer_b_scroll_x = 0xFFF0u;
	ram.mode_phase++;
}

/* Waits until the screen is cleared, then sets the tile banks for the map's scene 0, area 0. */
void attract_wait_clear(void)
{
	if (ram.layer_clear_pending != 0u)
		return;
	ram.map_scene = 0u;
	ram.map_area = 0u;
	set_area_tile_banks();
	ram.mode_phase++;
}

/* Runs bank 20's opening for its step. */
void attract_opening_run(uint16_t controls_port)
{
	ram.window_bank = 0x20u;
	set_lines(ram.window_bank);
	switch ((int8_t)(uint8_t)((uint32_t)ram.game_step << 1))
	{
	case 0:
		attract_opening(controls_port);
		return;
	case 2:
		attract_opening_end();
		return;
	case 4:
		attract_bart(controls_port);
		return;
	case 6:
		attract_homer();
		return;
	case 8:
		attract_lisa(controls_port);
		return;
	case 10:
		attract_marge(controls_port);
		return;
	case 12:
		attract_leap();
		return;
	case 14:
		attract_last_screen(controls_port);
		return;
	}
}

/* Puts the layers back at 0, silences the sound and goes on to the attract's next scene. */
void attract_next_scene(void)
{
	uint16_t command = 0;

	ram.layer_a_scroll_x = 0u;
	ram.layer_b_scroll_x = 0u;
	command = 0u;
	queue_sound(command);
	ram.mode_step++;
	ram.mode_phase = 0u;
	ram.game_step = 0u;
	ram.step_phase = 0u;
	ram.step_subphase = 0u;
	ram.step_countdown = 0u;
}

/* The attract's scene 2 by its step: the title screen with the copyright, then the Life in Hell
   characters' credits. */
void attract_title(uint16_t controls_port)
{
	switch ((int8_t)(uint8_t)((uint32_t)ram.mode_phase << 1))
	{
	case 0:
		attract_title_clear();
		return;
	case 2:
		attract_title_wait(controls_port);
		return;
	case 4:
		title_show_notices();
		return;
	case 6:
		title_end();
		return;
	}
}

/* Silences the sound, clears the objects and queues the clearing of the layers. */
void attract_title_clear(void)
{
	uint16_t command = 0, ignored16 = 0, ignored16_2 = 0, job = 0;

	command = 0u;
	queue_sound(command);
	clear_objects(&ignored16, &ignored16_2);
	job = 0u;
	queue_job(job);
	ram.mode_phase++;
}

/* Waits until the screen is cleared, then draws the title. */
void attract_title_wait(uint16_t palette_job)
{
	if (ram.layer_clear_pending != 0u)
		return;
	attract_title_draw(palette_job);
}

/* Draws the title screen: both layers' picture, the title object (kind 0E), the logo's tiles, MATT
   GROENING and the copyright, and fades the colours in. */
void attract_title_draw(uint16_t palette_job)
{
	uint16_t ignored16 = 0, ignored16_2 = 0, layer_and_columns = 0, request = 0, scroll_x = 0, scroll_y = 0, text_end = 0, text_number = 0;

	scroll_x = 0x10u;
	set_scroll_x(scroll_x);
	scroll_y = 0u;
	set_scroll_y(scroll_y);
	ram.palette_request_kind = 3u;
	request = 0x7A53u;
	palette_job = palette_request(palette_job, request);
	ram.palette_request_kind = 1u;
	request = 0xF07u;
	palette_request(palette_job, request);
	ram.map_scene = 0u;
	ram.map_area = 0u;
	set_area_tile_banks();
	io_write8(colour_bases_back_sprites_fixed, 0x3Fu);
	io_write8(colour_bases_layers_a_b, 0x36u);
	layer_and_columns = 0x26u;
	draw_layer_columns(layer_and_columns, &ignored16, &ignored16_2);
	layer_and_columns = 0x126u;
	draw_layer_columns(layer_and_columns, &ignored16, &ignored16_2);
	ram.layer_a_scroll_y = 0x20u;
	ram.layer_b_scroll_y = 0x20u;
	io_write8(colour_bases_back_sprites_fixed, 0x13u);
	io_write8(colour_bases_layers_a_b, 0x2Cu);
	OBJECT_NUMBER(14)->flags = 0x80u;
	OBJECT_NUMBER(14)->animation_flags = 0x80u;
	OBJECT_NUMBER(14)->kind = 0xEu;
	OBJECT_NUMBER(14)->animation = 0x9Fu;
	OBJECT_NUMBER(14)->x = 0xD0u;
	OBJECT_NUMBER(14)->y = 0x128u;
	text_number = 0u;
	print_game_text(text_number);
	text_number = 5u;
	print_game_text(text_number);
	text_number = 2u;
	print_game_text(text_number);
	text_number = 0x103u;
	print_game_text(text_number);
	text_number = 0x7304u;
	text_end = print_game_text(text_number);
	ram.palette_request_kind = 4u;
	request = 0x1640u;
	palette_request(text_end, request);
	ram.attract_timer = 0u;
	ram.mode_phase++;
}
