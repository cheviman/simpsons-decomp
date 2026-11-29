/**
 *    Name:        attract/title.c
 *    Description: the attract's title screen (its end) and the title shown after a coin
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    27-11-2026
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
	uint16_t text_number = 0;
	uint8_t wait_left = 0;

	title_scroll_layers();
	wait_left = attract_timer;
	attract_timer = wait_left - 1u;
	if (wait_left != 1u)
		return;
	text_number = 0x82u;
	print_game_text(text_number);
	text_number = 0x10u;
	print_game_text(text_number);
	text_number = 0x11u;
	print_game_text(text_number);
	mode_phase++;
}

/* The title's last phase: when attract_timer runs out again, the scroll, the objects and the background
   colour are reset and the attract moves to its next step */
void title_end(void)
{
	uint16_t ignored16 = 0, request = 0, u = 0;
	uint8_t wait_left = 0;

	title_scroll_layers();
	wait_left = attract_timer;
	attract_timer = wait_left - 1u;
	if (wait_left != 1u)
		return;
	layer_a_scroll_y = 0u;
	layer_b_scroll_y = 0u;
	clear_objects(&ignored16, &u);
	palette_request_kind = 3u;
	request = 0u;
	palette_request(u, request);
	mode_step++;
	mode_phase = 0u;
	game_step = 0u;
	step_phase = 0u;
	step_subphase = 0u;
	step_countdown = 0u;
}

/* Slides the title's two tile layers a quarter of a pixel a frame, layer A one way and layer B the other */
void title_scroll_layers(void)
{
	uint32_t carry = 0;
	uint16_t layer_a_x_low = 0, old_layer_a_x_low = 0, new_layer_a_x_low = 0, layer_b_x_low = 0, old_layer_b_x_low = 0;

	layer_a_x_low = AT16(layer_a_scroll_x, -1);
	old_layer_a_x_low = layer_a_x_low;
	new_layer_a_x_low = old_layer_a_x_low - 0x40u;
	carry = old_layer_a_x_low < 0x40u;
	AT16(layer_a_scroll_x, -1) = new_layer_a_x_low;
	layer_a_scroll_x = (layer_a_scroll_x & 0xFFu) | (((uint8_t)(layer_a_scroll_x >> 8u) - carry & 0xFFu) << 8u);
	layer_b_x_low = AT16(layer_b_scroll_x, -1);
	old_layer_b_x_low = layer_b_x_low;
	carry = (uint16_t)(old_layer_b_x_low + 0x40u) < old_layer_b_x_low;
	AT16(layer_b_scroll_x, -1) = old_layer_b_x_low + 0x40u;
	layer_b_scroll_x = (layer_b_scroll_x & 0xFFu) | (((uint8_t)(layer_b_scroll_x >> 8u) + carry & 0xFFu) << 8u);
}

/* The attract's step after a coin that gave no credit yet: the title with INSERT COIN, by mode_phase */
void attract_coin_title_4p(uint16_t u)
{
	for (;;)
	{
		switch ((int8_t)(uint8_t)((uint32_t)mode_phase << 1))
		{
		case 0:
			coin_title_start();
			return;
		case 2:
			coin_title_draw_4p();
			return;
		case 4:
			break;
		case -48:
			attract_opening_scene_4p(u);
			return;
		case -46:
			attract_demo_4p(u);
			return;
		case -44:
			attract_title_4p(u);
			return;
		case -42:
			attract_high_scores_4p(u);
			return;
		case -40:
			attract_warning_4p(u);
			return;
		case -38:
			continue;
		case -36:
			attract_clear_screen();
			return;
		case -34:
			attract_wait_clear();
			return;
		case -32:
			attract_opening_run(u);
			return;
		case -30:
			attract_next_scene_4p();
			return;
		case -28:
			attract_title_clear_4p();
			return;
		case -26:
			attract_title_wait(u);
			return;
		case -24:
			title_show_notices();
			return;
		case -22:
			title_end();
			return;
		case -20:
			demo_start_4p();
			return;
		case -18:
			demo_play_4p(u);
			return;
		case -16:
			high_scores_start(u);
			return;
		case -14:
			high_scores_draw_background();
			return;
		case -12:
			high_scores_show_4p(u);
			return;
		case -10:
			high_scores_close(u);
			return;
		case -8:
			warning_skip(u);
			return;
		case -6:
			warning_first_page();
			return;
		case -4:
			warning_second_page();
			return;
		case -2:
			warning_end(u);
			return;
		}
		break;
	}
	coin_title_blink_4p();
}

/* The attract's step after a coin that gave no credit yet: the title with INSERT COIN, by mode_phase */
void attract_coin_title_2p(uint16_t u, uint8_t d)
{
	for (;;)
	{
		switch ((int8_t)(uint8_t)((uint32_t)mode_phase << 1))
		{
		case 0:
			coin_title_try_start();
			return;
		case 2:
			coin_title_draw_2p();
			return;
		case 4:
			break;
		case -48:
			attract_opening_scene_2p(u, d);
			return;
		case -46:
			attract_demo_2p(u, d);
			return;
		case -44:
			attract_title_2p(u, d);
			return;
		case -42:
			attract_high_scores_2p(u, d);
			return;
		case -40:
			attract_warning_2p(u, d);
			return;
		case -38:
			continue;
		case -36:
			attract_clear_screen();
			return;
		case -34:
			attract_wait_clear();
			return;
		case -32:
			attract_opening_run(u);
			return;
		case -30:
			attract_next_scene_4p();
			return;
		case -28:
			attract_title_clear_4p();
			return;
		case -26:
			attract_title_wait(u);
			return;
		case -24:
			title_show_notices();
			return;
		case -22:
			title_end();
			return;
		case -20:
			demo_start_2p();
			return;
		case -18:
			demo_play_2p(u);
			return;
		case -16:
			high_scores_start(u);
			return;
		case -14:
			high_scores_draw_background();
			return;
		case -12:
			high_scores_show_2p(u, d);
			return;
		case -10:
			high_scores_close(u);
			return;
		case -8:
			warning_skip(u);
			return;
		case -6:
			warning_first_page();
			return;
		case -4:
			warning_second_page();
			return;
		case -2:
			warning_end(u);
			return;
		}
		break;
	}
	coin_title_blink_2p();
}

/* The attract's step after a coin that gave no credit yet: the title with INSERT COIN, by mode_phase */
void attract_coin_title_2pj(uint16_t u, uint8_t d)
{
	for (;;)
	{
		switch ((int8_t)(uint8_t)((uint32_t)mode_phase << 1))
		{
		case 0:
			coin_title_try_start();
			return;
		case 2:
			coin_title_draw_2pj();
			return;
		case 4:
			break;
		case -54:
			attract_opening_scene_2pj(u, d);
			return;
		case -52:
		case -50:
		case -48:
		case -46:
			attract_demo_2pj(u, d);
			return;
		case -44:
			attract_title_2pj(u, d);
			return;
		case -42:
			attract_high_scores_2pj(u, d);
			return;
		case -40:
			attract_warning_2pj(u, d);
			return;
		case -38:
			continue;
		case -36:
			attract_clear_screen();
			return;
		case -34:
			attract_wait_clear();
			return;
		case -32:
			attract_opening_run(u);
			return;
		case -30:
			attract_next_scene_2pj();
			return;
		case -28:
			attract_title_clear_2pj();
			return;
		case -26:
			attract_title_wait(u);
			return;
		case -24:
			title_show_notices();
			return;
		case -22:
			title_end();
			return;
		case -20:
			demo_start_2pj();
			return;
		case -18:
			demo_play_2pj(u);
			return;
		case -16:
			high_scores_start(u);
			return;
		case -14:
			high_scores_draw_background();
			return;
		case -12:
			high_scores_show_2pj(u, d);
			return;
		case -10:
			high_scores_close(u);
			return;
		case -8:
			warning_start(u);
			return;
		case -6:
			warning_first_page();
			return;
		case -4:
			warning_second_page();
			return;
		case -2:
			warning_end(u);
			return;
		}
		break;
	}
	coin_title_blink_2pj();
}

/* Queues the tile layers' clear for the title after a coin */
void coin_title_start(void)
{
	uint16_t job = 0;

	job = 0u;
	queue_job(job);
	mode_phase++;
}

/* Once the layers are clear, clears the scores, the sound and the objects and draws the title with its
   two halves apart */
void coin_title_draw_4p(void)
{
	uint16_t command = 0, ignored16 = 0, u = 0;
	uint8_t discarded_read = 0;

	if (layer_clear_pending != 0u)
		return;
	reset_for_game();
	discarded_read = io_read8(tile_chip_scroll_control);
	io_write8(tile_chip_scroll_control, 0u);
	command = 0u;
	queue_sound_4p(command);
	clear_objects(&ignored16, &u);
	attract_title_draw(u);
	layer_a_scroll_x = 0xFF80u;
	layer_b_scroll_x = 0x80u;
}

/* Once the layers are clear, clears the scores, the sound and the objects and draws the title with its
   two halves apart */
void coin_title_draw_2p(void)
{
	uint32_t past_99 = 0;
	uint8_t a = 0, b = 0;
	uint16_t command = 0, d = 0, ignored16 = 0, place = 0, text_number = 0, u = 0;
	uint8_t stack = 0;
	uint8_t discarded_read = 0;
	uint16_t t1 = 0;

	if (layer_clear_pending != 0u)
		return;
	reset_for_game_from_dark();
	discarded_read = io_read8(tile_chip_scroll_control);
	io_write8(tile_chip_scroll_control, 0u);
	command = 0u;
	queue_sound_4p(command);
	clear_objects(&ignored16, &u);
	attract_title_draw(u);
	if (separate_coin_slots != 0u)
	{
		layer_a_scroll_x = 0xFF80u;
		layer_b_scroll_x = 0x80u;
		return;
	}
	text_number = 0x14u;
	print_game_text(text_number);
	t1 = credits;
	b = (uint8_t)t1;
	if ((uint16_t)(((uint32_t)(t1 >> 8) << 8) | b) > 0xFFu)
		b = 0xFFu;
	stack = b;
	window_bank = 0x20u;
	set_lines(window_bank);
	d = stack;
	byte_to_bcd(&d, &past_99);
	a = (uint8_t)(d >> 8);
	if (past_99)
		a = 0x99u;
	place = 0x2756u;
	d = (uint32_t)a << 8;
	print_two_digits(place, d);
	layer_a_scroll_x = 0xFF80u;
	layer_b_scroll_x = 0x80u;
}

/* Once the layers are clear, clears the scores, the sound and the objects and draws the title with its
   two halves apart */
void coin_title_draw_2pj(void)
{
	uint32_t zero = 0, negative = 0, overflow = 0, past_99 = 0;
	uint8_t a = 0, b = 0;
	uint16_t command = 0, d = 0, ignored16 = 0, place = 0, text_number = 0, u = 0;
	uint8_t stack = 0;
	uint8_t discarded_read = 0;
	uint16_t t1 = 0;

	if (layer_clear_pending != 0u)
		return;
	reset_for_game_from_dark();
	discarded_read = io_read8(tile_chip_scroll_control);
	io_write8(tile_chip_scroll_control, 0u);
	command = 0u;
	queue_sound_2pj(command, &zero, &negative, &overflow, &past_99);
	clear_objects(&ignored16, &u);
	attract_title_draw(u);
	if (separate_coin_slots != 0u)
	{
		layer_a_scroll_x = 0xFF80u;
		layer_b_scroll_x = 0x80u;
		return;
	}
	text_number = 0x14u;
	print_game_text(text_number);
	t1 = credits;
	b = (uint8_t)t1;
	if ((uint16_t)(((uint32_t)(t1 >> 8) << 8) | b) > 0xFFu)
		b = 0xFFu;
	stack = b;
	window_bank = 0x20u;
	set_lines(window_bank);
	d = stack;
	byte_to_bcd(&d, &past_99);
	a = (uint8_t)(d >> 8);
	if (past_99)
		a = 0x99u;
	place = 0x2756u;
	d = (uint32_t)a << 8;
	print_two_digits(place, d);
	layer_a_scroll_x = 0xFF80u;
	layer_b_scroll_x = 0x80u;
}

/* Makes INSERT COIN blink: printed or erased every 32 frames by frame_count */
void coin_title_blink_4p(void)
{
	uint8_t erase = 0;
	uint16_t text_number = 0;

	erase = 0u;
	if ((frame_count & 0x20u) != 0u)
		erase = 0x80u;
	text_number = 0x8000u | (uint8_t)(erase + 0x12u);
	print_game_text(text_number);
}

/* Makes INSERT COIN blink: printed or erased every 32 frames by frame_count */
void coin_title_blink_2p(void)
{
	uint8_t erase = 0;
	uint16_t text_number = 0;

	erase = 0u;
	if ((frame_count & 0x20u) != 0u)
		erase = 0x80u;
	erase += 0x12u;
	if (((uint8_t)(credits >> 8u) | (uint8_t)credits) != 0u)
		erase++;
	text_number = 0x8000u | erase;
	print_game_text(text_number);
}

/* Makes INSERT COIN blink: printed or erased every 32 frames by frame_count */
void coin_title_blink_2pj(void)
{
	uint8_t erase = 0;
	uint16_t text_number = 0;

	erase = 0u;
	if ((frame_count & 0x20u) != 0u)
		erase = 0x80u;
	erase += 0x12u;
	if (((uint8_t)(credits >> 8u) | (uint8_t)credits) != 0u)
		erase++;
	text_number = 0x8000u | erase;
	vector_print_game_text(text_number);
}

/* Goes on into coin_title_start unless a layer clear is pending (layer_clear_pending, 485D), in which
   case it moves mode_phase (4802) on */
void coin_title_try_start(void)
{
	if (layer_clear_pending != 0u)
	{
		mode_phase++;
		return;
	}
	coin_title_start();
}

/* Jumps to print_game_text. */
void vector_print_game_text(uint16_t text_number)
{
	print_game_text(text_number);
}
