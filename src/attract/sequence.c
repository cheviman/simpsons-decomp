/**
 *    Name:        attract/sequence.c
 *    Description: the attract mode: its scenes until a credit starts the game
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-11-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* The game's state 1, at each frame: with no credits runs the attract's scene (a coin skips to its scene
   5), with credits starts the game (state 2). */
void attract_4p(uint16_t controls_port)
{
	uint8_t credits_high = 0;
	uint16_t slot_1_credit_count = 0, slot_2_credit_count = 0, slot_3_credit_count = 0, slot_4_credit_count = 0, credit_count = 0;

	in_attract = 1u;
	gauges_shown = 0u;
	if (separate_coin_slots != 0u)
	{
		slot_1_credit_count = slot_credits;
		credits_high = (uint8_t)(slot_1_credit_count >> 8);
		if (slot_1_credit_count == 0u)
		{
			slot_2_credit_count = slot_2_credits;
			credits_high = (uint8_t)(slot_2_credit_count >> 8);
			if (slot_2_credit_count == 0u)
			{
				slot_3_credit_count = slot_3_credits;
				credits_high = (uint8_t)(slot_3_credit_count >> 8);
				if (slot_3_credit_count == 0u)
				{
					slot_4_credit_count = slot_4_credits;
					credits_high = (uint8_t)(slot_4_credit_count >> 8);
					if (slot_4_credit_count == 0u)
					{
						if (coins_inserted != 0u)
						{
							mode_step++;
							mode_phase = 0u;
							game_step = 0u;
							step_phase = 0u;
							step_subphase = 0u;
							step_countdown = 0u;
							mode_step = 5u;
						}
						switch ((int8_t)(uint8_t)((uint32_t)mode_step << 1))
						{
						case 0:
							attract_opening_scene_4p(controls_port);
							break;
						case 2:
							attract_demo_4p(controls_port);
							break;
						case 4:
							attract_title_4p(controls_port);
							break;
						case 6:
							attract_high_scores_4p(controls_port);
							break;
						case 8:
							attract_warning_4p(controls_port);
							break;
						case 10:
							attract_coin_title_4p(controls_port);
							break;
						case 12:
							attract_clear_screen();
							break;
						case 14:
							attract_wait_clear();
							break;
						case 16:
							attract_opening_run(controls_port);
							break;
						case 18:
							attract_next_scene_4p();
							break;
						case 20:
							attract_title_clear_4p();
							break;
						case 22:
							attract_title_wait(controls_port);
							break;
						case 24:
							title_show_notices();
							break;
						case 26:
							title_end();
							break;
						case 28:
							demo_start_4p();
							break;
						case 30:
							demo_play_4p(controls_port);
							break;
						case 32:
							high_scores_start(controls_port);
							break;
						case 34:
							high_scores_draw_background();
							break;
						case 36:
							high_scores_show_4p(controls_port);
							break;
						case 38:
							high_scores_close(controls_port);
							break;
						case 40:
							warning_skip(controls_port);
							break;
						case 42:
							warning_first_page();
							break;
						case 44:
							warning_second_page();
							break;
						case 46:
							warning_end(controls_port);
							break;
						case 48:
							coin_title_start();
							break;
						case 50:
							coin_title_draw_4p();
							break;
						case 52:
							coin_title_blink_4p();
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
		credit_count = credits;
		credits_high = (uint8_t)(credit_count >> 8);
		if (credit_count == 0u)
		{
			if (coins_inserted != 0u)
			{
				mode_step++;
				mode_phase = 0u;
				game_step = 0u;
				step_phase = 0u;
				step_subphase = 0u;
				step_countdown = 0u;
				mode_step = 5u;
			}
			switch ((int8_t)(uint8_t)((uint32_t)mode_step << 1))
			{
			case 0:
				attract_opening_scene_4p(controls_port);
				break;
			case 2:
				attract_demo_4p(controls_port);
				break;
			case 4:
				attract_title_4p(controls_port);
				break;
			case 6:
				attract_high_scores_4p(controls_port);
				break;
			case 8:
				attract_warning_4p(controls_port);
				break;
			case 10:
				attract_coin_title_4p(controls_port);
				break;
			case 12:
				attract_clear_screen();
				break;
			case 14:
				attract_wait_clear();
				break;
			case 16:
				attract_opening_run(controls_port);
				break;
			case 18:
				attract_next_scene_4p();
				break;
			case 20:
				attract_title_clear_4p();
				break;
			case 22:
				attract_title_wait(controls_port);
				break;
			case 24:
				title_show_notices();
				break;
			case 26:
				title_end();
				break;
			case 28:
				demo_start_4p();
				break;
			case 30:
				demo_play_4p(controls_port);
				break;
			case 32:
				high_scores_start(controls_port);
				break;
			case 34:
				high_scores_draw_background();
				break;
			case 36:
				high_scores_show_4p(controls_port);
				break;
			case 38:
				high_scores_close(controls_port);
				break;
			case 40:
				warning_skip(controls_port);
				break;
			case 42:
				warning_first_page();
				break;
			case 44:
				warning_second_page();
				break;
			case 46:
				warning_end(controls_port);
				break;
			case 48:
				coin_title_start();
				break;
			case 50:
				coin_title_draw_4p();
				break;
			case 52:
				coin_title_blink_4p();
				break;
			}
			return;
		}
		players_joined = 0u;
	}
	players_joined = credits_high;
	AT16(player_variables, -1) = 0u;
	homer_lives = 0u;
	bart_lives = 0u;
	lisa_lives = 0u;
	marge_state = 0u;
	homer_state = 0u;
	bart_state = 0u;
	lisa_state = 0u;
	in_attract = 0u;
	players_playing = 0u;
	game_mode++;
	mode_step = 0u;
	mode_phase = 0u;
	game_step = 0u;
	step_phase = 0u;
	step_subphase = 0u;
	step_countdown = 0u;
	game_mode = 2u;
	unused_mode_word = 0u;
	attract_timer = 0u;
	scene_timer &= 0xFFu;
	step_timer = 0u;
	unused_mode_byte = 0u;
}

/* The game's state 1, at each frame: with no credits runs the attract's scene (a coin skips to its scene
   5), with credits starts the game (state 2). */
void attract_2p(uint16_t controls_port)
{
	uint8_t a = 0, b = 0, d = 0;
	uint8_t stack = 0;
	uint16_t slot_2_credit_count = 0, slot_3_credit_count = 0, credit_count = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	in_attract = 1u;
	gauges_shown = 0u;
	if (separate_coin_slots != 0u)
	{
		if (slot_credits != 0u)
		{
			characters_taken = 1u;
			seat_characters(0) = 0u;
			seat_characters(1) = 0xFFu;
			character_seats(0) = 0u;
			marge_state = 2u;
			homer_state = 0u;
			AT16(player_variables, -1) = 0u;
			homer_lives = 0u;
			bart_lives = 0u;
			lisa_lives = 0u;
			in_attract = 0u;
			players_playing = 0u;
			unk_4853 = 0u;
			game_mode++;
			mode_step = 0u;
			mode_phase = 0u;
			game_step = 0u;
			step_phase = 0u;
			step_subphase = 0u;
			step_countdown = 0u;
			game_mode = 2u;
			unused_mode_word = 0u;
			attract_timer = 0u;
			scene_timer &= 0xFFu;
			step_timer = 0u;
			unused_mode_byte = 0u;
			return;
		}
		slot_2_credit_count = slot_2_credits;
		b = (uint8_t)slot_2_credit_count;
		if (slot_2_credit_count != 0u)
		{
			characters_taken = 8u;
			seat_characters(0) = 0xFFu;
			seat_characters(1) = 3u;
			character_seats(3) = 1u;
			marge_state = 0u;
			homer_state = 2u;
			AT16(player_variables, -1) = 0u;
			homer_lives = 0u;
			bart_lives = 0u;
			lisa_lives = 0u;
			in_attract = 0u;
			players_playing = 0u;
			unk_4853 = 0u;
			game_mode++;
			mode_step = 0u;
			mode_phase = 0u;
			game_step = 0u;
			step_phase = 0u;
			step_subphase = 0u;
			step_countdown = 0u;
			game_mode = 2u;
			unused_mode_word = 0u;
			attract_timer = 0u;
			scene_timer &= 0xFFu;
			step_timer = 0u;
			unused_mode_byte = 0u;
			return;
		}
		if (coins_inserted != 0u)
		{
			mode_step++;
			stack = b;
			mode_phase = 0u;
			game_step = 0u;
			step_phase = 0u;
			step_subphase = 0u;
			step_countdown = 0u;
			b = stack;
			mode_step = 5u;
		}
		else if (separate_coin_slots == 0u)
		{
			slot_3_credit_count = credits;
			b = (uint8_t)slot_3_credit_count;
			if (slot_3_credit_count != 0u && mode_step != 5u)
			{
				mode_step++;
				stack = b;
				mode_phase = 0u;
				game_step = 0u;
				step_phase = 0u;
				step_subphase = 0u;
				step_countdown = 0u;
				b = stack;
				mode_step = 5u;
				a = (uint32_t)mode_step << 1;
				d = b;
				switch ((int8_t)a)
				{
				case 0:
					attract_opening_scene_2p(controls_port, d);
					break;
				case 2:
					attract_demo_2p(controls_port, d);
					break;
				case 4:
					attract_title_2p(controls_port, d);
					break;
				case 6:
					attract_high_scores_2p(controls_port, d);
					break;
				case 8:
					attract_warning_2p(controls_port, d);
					break;
				case 10:
					attract_coin_title_2p(controls_port, d);
					break;
				case 12:
					attract_clear_screen();
					break;
				case 14:
					attract_wait_clear();
					break;
				case 16:
					attract_opening_run(controls_port);
					break;
				case 18:
					attract_next_scene_4p();
					break;
				case 20:
					attract_title_clear_4p();
					break;
				case 22:
					attract_title_wait(controls_port);
					break;
				case 24:
					title_show_notices();
					break;
				case 26:
					title_end();
					break;
				case 28:
					demo_start_2p();
					break;
				case 30:
					demo_play_2p(controls_port);
					break;
				case 32:
					high_scores_start(controls_port);
					break;
				case 34:
					high_scores_draw_background();
					break;
				case 36:
					high_scores_show_2p(controls_port, d);
					break;
				case 38:
					high_scores_close(controls_port);
					break;
				case 40:
					warning_skip(controls_port);
					break;
				case 42:
					warning_first_page();
					break;
				case 44:
					warning_second_page();
					break;
				case 46:
					warning_end(controls_port);
					break;
				case 48:
					coin_title_try_start();
					break;
				case 50:
					coin_title_draw_2p();
					break;
				case 52:
					coin_title_blink_2p();
					break;
				}
				return;
			}
		}
		a = (uint32_t)mode_step << 1;
		d = b;
		switch ((int8_t)a)
		{
		case 0:
			attract_opening_scene_2p(controls_port, d);
			break;
		case 2:
			attract_demo_2p(controls_port, d);
			break;
		case 4:
			attract_title_2p(controls_port, d);
			break;
		case 6:
			attract_high_scores_2p(controls_port, d);
			break;
		case 8:
			attract_warning_2p(controls_port, d);
			break;
		case 10:
			attract_coin_title_2p(controls_port, d);
			break;
		case 12:
			attract_clear_screen();
			break;
		case 14:
			attract_wait_clear();
			break;
		case 16:
			attract_opening_run(controls_port);
			break;
		case 18:
			attract_next_scene_4p();
			break;
		case 20:
			attract_title_clear_4p();
			break;
		case 22:
			attract_title_wait(controls_port);
			break;
		case 24:
			title_show_notices();
			break;
		case 26:
			title_end();
			break;
		case 28:
			demo_start_2p();
			break;
		case 30:
			demo_play_2p(controls_port);
			break;
		case 32:
			high_scores_start(controls_port);
			break;
		case 34:
			high_scores_draw_background();
			break;
		case 36:
			high_scores_show_2p(controls_port, d);
			break;
		case 38:
			high_scores_close(controls_port);
			break;
		case 40:
			warning_skip(controls_port);
			break;
		case 42:
			warning_first_page();
			break;
		case 44:
			warning_second_page();
			break;
		case 46:
			warning_end(controls_port);
			break;
		case 48:
			coin_title_try_start();
			break;
		case 50:
			coin_title_draw_2p();
			break;
		case 52:
			coin_title_blink_2p();
			break;
		}
		return;
	}
	credit_count = credits;
	b = (uint8_t)credit_count;
	if (credit_count == 0u)
	{
		if (coins_inserted != 0u)
		{
			mode_step++;
			stack = b;
			mode_phase = 0u;
			game_step = 0u;
			step_phase = 0u;
			step_subphase = 0u;
			step_countdown = 0u;
			b = stack;
			mode_step = 5u;
		}
		else if (separate_coin_slots == 0u)
		{
			slot_3_credit_count = credits;
			b = (uint8_t)slot_3_credit_count;
			if (slot_3_credit_count != 0u && mode_step != 5u)
			{
				mode_step++;
				stack = b;
				mode_phase = 0u;
				game_step = 0u;
				step_phase = 0u;
				step_subphase = 0u;
				step_countdown = 0u;
				b = stack;
				mode_step = 5u;
				a = (uint32_t)mode_step << 1;
				d = b;
				switch ((int8_t)a)
				{
				case 0:
					attract_opening_scene_2p(controls_port, d);
					break;
				case 2:
					attract_demo_2p(controls_port, d);
					break;
				case 4:
					attract_title_2p(controls_port, d);
					break;
				case 6:
					attract_high_scores_2p(controls_port, d);
					break;
				case 8:
					attract_warning_2p(controls_port, d);
					break;
				case 10:
					attract_coin_title_2p(controls_port, d);
					break;
				case 12:
					attract_clear_screen();
					break;
				case 14:
					attract_wait_clear();
					break;
				case 16:
					attract_opening_run(controls_port);
					break;
				case 18:
					attract_next_scene_4p();
					break;
				case 20:
					attract_title_clear_4p();
					break;
				case 22:
					attract_title_wait(controls_port);
					break;
				case 24:
					title_show_notices();
					break;
				case 26:
					title_end();
					break;
				case 28:
					demo_start_2p();
					break;
				case 30:
					demo_play_2p(controls_port);
					break;
				case 32:
					high_scores_start(controls_port);
					break;
				case 34:
					high_scores_draw_background();
					break;
				case 36:
					high_scores_show_2p(controls_port, d);
					break;
				case 38:
					high_scores_close(controls_port);
					break;
				case 40:
					warning_skip(controls_port);
					break;
				case 42:
					warning_first_page();
					break;
				case 44:
					warning_second_page();
					break;
				case 46:
					warning_end(controls_port);
					break;
				case 48:
					coin_title_try_start();
					break;
				case 50:
					coin_title_draw_2p();
					break;
				case 52:
					coin_title_blink_2p();
					break;
				}
				return;
			}
		}
		a = (uint32_t)mode_step << 1;
		d = b;
		switch ((int8_t)a)
		{
		case 0:
			attract_opening_scene_2p(controls_port, d);
			break;
		case 2:
			attract_demo_2p(controls_port, d);
			break;
		case 4:
			attract_title_2p(controls_port, d);
			break;
		case 6:
			attract_high_scores_2p(controls_port, d);
			break;
		case 8:
			attract_warning_2p(controls_port, d);
			break;
		case 10:
			attract_coin_title_2p(controls_port, d);
			break;
		case 12:
			attract_clear_screen();
			break;
		case 14:
			attract_wait_clear();
			break;
		case 16:
			attract_opening_run(controls_port);
			break;
		case 18:
			attract_next_scene_4p();
			break;
		case 20:
			attract_title_clear_4p();
			break;
		case 22:
			attract_title_wait(controls_port);
			break;
		case 24:
			title_show_notices();
			break;
		case 26:
			title_end();
			break;
		case 28:
			demo_start_2p();
			break;
		case 30:
			demo_play_2p(controls_port);
			break;
		case 32:
			high_scores_start(controls_port);
			break;
		case 34:
			high_scores_draw_background();
			break;
		case 36:
			high_scores_show_2p(controls_port, d);
			break;
		case 38:
			high_scores_close(controls_port);
			break;
		case 40:
			warning_skip(controls_port);
			break;
		case 42:
			warning_first_page();
			break;
		case 44:
			warning_second_page();
			break;
		case 46:
			warning_end(controls_port);
			break;
		case 48:
			coin_title_try_start();
			break;
		case 50:
			coin_title_draw_2p();
			break;
		case 52:
			coin_title_blink_2p();
			break;
		}
		return;
	}
	b = players_joined;
	if ((b & 0x40u) != 0u)
	{
		t1 = credits;
		t2 = t1 - 1u;
		credits = t2;
		characters_taken = 1u;
		seat_characters(0) = 0u;
		seat_characters(1) = 0xFFu;
		character_seats(0) = 0u;
		marge_state = 2u;
		homer_state = 0u;
		AT16(player_variables, -1) = 0u;
		homer_lives = 0u;
		bart_lives = 0u;
		lisa_lives = 0u;
		in_attract = 0u;
		players_playing = 0u;
		unk_4853 = 0u;
		game_mode++;
		mode_step = 0u;
		mode_phase = 0u;
		game_step = 0u;
		step_phase = 0u;
		step_subphase = 0u;
		step_countdown = 0u;
		game_mode = 2u;
		unused_mode_word = 0u;
		attract_timer = 0u;
		scene_timer &= 0xFFu;
		step_timer = 0u;
		unused_mode_byte = 0u;
		return;
	}
	if ((b & 0x80u) != 0u)
	{
		t3 = credits;
		t4 = t3 - 1u;
		credits = t4;
		characters_taken = 8u;
		seat_characters(0) = 0xFFu;
		seat_characters(1) = 3u;
		character_seats(3) = 1u;
		marge_state = 0u;
		homer_state = 2u;
		AT16(player_variables, -1) = 0u;
		homer_lives = 0u;
		bart_lives = 0u;
		lisa_lives = 0u;
		in_attract = 0u;
		players_playing = 0u;
		unk_4853 = 0u;
		game_mode++;
		mode_step = 0u;
		mode_phase = 0u;
		game_step = 0u;
		step_phase = 0u;
		step_subphase = 0u;
		step_countdown = 0u;
		game_mode = 2u;
		unused_mode_word = 0u;
		attract_timer = 0u;
		scene_timer &= 0xFFu;
		step_timer = 0u;
		unused_mode_byte = 0u;
		return;
	}
	if (coins_inserted != 0u)
	{
		mode_step++;
		stack = b;
		mode_phase = 0u;
		game_step = 0u;
		step_phase = 0u;
		step_subphase = 0u;
		step_countdown = 0u;
		b = stack;
		mode_step = 5u;
	}
	else if (separate_coin_slots == 0u)
	{
		slot_3_credit_count = credits;
		b = (uint8_t)slot_3_credit_count;
		if (slot_3_credit_count != 0u && mode_step != 5u)
		{
			mode_step++;
			stack = b;
			mode_phase = 0u;
			game_step = 0u;
			step_phase = 0u;
			step_subphase = 0u;
			step_countdown = 0u;
			b = stack;
			mode_step = 5u;
			a = (uint32_t)mode_step << 1;
			d = b;
			switch ((int8_t)a)
			{
			case 0:
				attract_opening_scene_2p(controls_port, d);
				break;
			case 2:
				attract_demo_2p(controls_port, d);
				break;
			case 4:
				attract_title_2p(controls_port, d);
				break;
			case 6:
				attract_high_scores_2p(controls_port, d);
				break;
			case 8:
				attract_warning_2p(controls_port, d);
				break;
			case 10:
				attract_coin_title_2p(controls_port, d);
				break;
			case 12:
				attract_clear_screen();
				break;
			case 14:
				attract_wait_clear();
				break;
			case 16:
				attract_opening_run(controls_port);
				break;
			case 18:
				attract_next_scene_4p();
				break;
			case 20:
				attract_title_clear_4p();
				break;
			case 22:
				attract_title_wait(controls_port);
				break;
			case 24:
				title_show_notices();
				break;
			case 26:
				title_end();
				break;
			case 28:
				demo_start_2p();
				break;
			case 30:
				demo_play_2p(controls_port);
				break;
			case 32:
				high_scores_start(controls_port);
				break;
			case 34:
				high_scores_draw_background();
				break;
			case 36:
				high_scores_show_2p(controls_port, d);
				break;
			case 38:
				high_scores_close(controls_port);
				break;
			case 40:
				warning_skip(controls_port);
				break;
			case 42:
				warning_first_page();
				break;
			case 44:
				warning_second_page();
				break;
			case 46:
				warning_end(controls_port);
				break;
			case 48:
				coin_title_try_start();
				break;
			case 50:
				coin_title_draw_2p();
				break;
			case 52:
				coin_title_blink_2p();
				break;
			}
			return;
		}
	}
	a = (uint32_t)mode_step << 1;
	d = b;
	switch ((int8_t)a)
	{
	case 0:
		attract_opening_scene_2p(controls_port, d);
		break;
	case 2:
		attract_demo_2p(controls_port, d);
		break;
	case 4:
		attract_title_2p(controls_port, d);
		break;
	case 6:
		attract_high_scores_2p(controls_port, d);
		break;
	case 8:
		attract_warning_2p(controls_port, d);
		break;
	case 10:
		attract_coin_title_2p(controls_port, d);
		break;
	case 12:
		attract_clear_screen();
		break;
	case 14:
		attract_wait_clear();
		break;
	case 16:
		attract_opening_run(controls_port);
		break;
	case 18:
		attract_next_scene_4p();
		break;
	case 20:
		attract_title_clear_4p();
		break;
	case 22:
		attract_title_wait(controls_port);
		break;
	case 24:
		title_show_notices();
		break;
	case 26:
		title_end();
		break;
	case 28:
		demo_start_2p();
		break;
	case 30:
		demo_play_2p(controls_port);
		break;
	case 32:
		high_scores_start(controls_port);
		break;
	case 34:
		high_scores_draw_background();
		break;
	case 36:
		high_scores_show_2p(controls_port, d);
		break;
	case 38:
		high_scores_close(controls_port);
		break;
	case 40:
		warning_skip(controls_port);
		break;
	case 42:
		warning_first_page();
		break;
	case 44:
		warning_second_page();
		break;
	case 46:
		warning_end(controls_port);
		break;
	case 48:
		coin_title_try_start();
		break;
	case 50:
		coin_title_draw_2p();
		break;
	case 52:
		coin_title_blink_2p();
		break;
	}
}

/* The game's state 1, at each frame: with no credits runs the attract's scene (a coin skips to its scene
   5), with credits starts the game (state 2). */
void attract_2pj(uint16_t controls_port)
{
	bool L_07995F = false, L_07999D = false, L_0799C5 = false;
	uint8_t b = 0, d = 0;
	uint8_t stack = 0;
	uint16_t credit_count = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, slot_2_credit_count = 0, slot_3_credit_count = 0;

	in_attract = 1u;
	gauges_shown = 0u;
	if (separate_coin_slots == 0u)
	{
		credit_count = credits;
		b = (uint8_t)credit_count;
		L_07995F = credit_count == 0u;
		if (!L_07995F)
		{
			b = players_joined;
			if ((b & 0x40u) != 0u)
			{
				t1 = credits;
				t2 = t1 - 1u;
				credits = t2;
				L_07999D = true;
			}
			if (!L_07999D)
			{
				if ((b & 0x80u) != 0u)
				{
					t3 = credits;
					t4 = t3 - 1u;
					credits = t4;
					L_0799C5 = true;
				}
				if (!L_0799C5)
					L_07995F = true;
			}
		}
	}
	if (!L_07995F)
	{
		if (L_07999D || L_0799C5 || !L_07995F)
		{
			if (L_07999D || !L_0799C5)
			{
				if (L_07999D || slot_credits != 0u)
				{
					characters_taken = 1u;
					seat_characters(0) = 0u;
					seat_characters(1) = 0xFFu;
					character_seats(0) = 0u;
					marge_state = 2u;
					homer_state = 0u;
					AT16(player_variables, -1) = 0u;
					homer_lives = 0u;
					bart_lives = 0u;
					lisa_lives = 0u;
					in_attract = 0u;
					players_playing = 0u;
					unk_4853 = 0u;
					game_mode++;
					mode_step = 0u;
					mode_phase = 0u;
					game_step = 0u;
					step_phase = 0u;
					step_subphase = 0u;
					step_countdown = 0u;
					game_mode = 2u;
					unused_mode_word = 0u;
					attract_timer = 0u;
					scene_timer &= 0xFFu;
					step_timer = 0u;
					unused_mode_byte = 0u;
					return;
				}
				slot_2_credit_count = slot_2_credits;
				b = (uint8_t)slot_2_credit_count;
			}
			if (L_0799C5 || slot_2_credit_count != 0u)
			{
				characters_taken = 8u;
				seat_characters(0) = 0xFFu;
				seat_characters(1) = 3u;
				character_seats(3) = 1u;
				marge_state = 0u;
				homer_state = 2u;
				AT16(player_variables, -1) = 0u;
				homer_lives = 0u;
				bart_lives = 0u;
				lisa_lives = 0u;
				in_attract = 0u;
				players_playing = 0u;
				unk_4853 = 0u;
				game_mode++;
				mode_step = 0u;
				mode_phase = 0u;
				game_step = 0u;
				step_phase = 0u;
				step_subphase = 0u;
				step_countdown = 0u;
				game_mode = 2u;
				unused_mode_word = 0u;
				attract_timer = 0u;
				scene_timer &= 0xFFu;
				step_timer = 0u;
				unused_mode_byte = 0u;
				return;
			}
		}
	}
	if (coins_inserted != 0u)
	{
		mode_step++;
		stack = b;
		mode_phase = 0u;
		game_step = 0u;
		step_phase = 0u;
		step_subphase = 0u;
		step_countdown = 0u;
		b = stack;
		mode_step = 8u;
	}
	else if (separate_coin_slots == 0u)
	{
		slot_3_credit_count = credits;
		b = (uint8_t)slot_3_credit_count;
		if (slot_3_credit_count != 0u && mode_step != 8u)
		{
			mode_step++;
			stack = b;
			mode_phase = 0u;
			game_step = 0u;
			step_phase = 0u;
			step_subphase = 0u;
			step_countdown = 0u;
			b = stack;
			mode_step = 8u;
		}
	}
	switch ((int8_t)(uint8_t)((uint32_t)mode_step << 1))
	{
	case 0:
		d = b;
		attract_opening_scene_2pj(controls_port, d);
		return;
	case 2:
	case 4:
	case 6:
	case 8:
		d = b;
		attract_demo_2pj(controls_port, d);
		return;
	case 10:
		d = b;
		attract_title_2pj(controls_port, d);
		return;
	case 12:
		d = b;
		attract_high_scores_2pj(controls_port, d);
		return;
	case 14:
		d = b;
		attract_warning_2pj(controls_port, d);
		return;
	case 16:
		d = b;
		attract_coin_title_2pj(controls_port, d);
		return;
	case 18:
		attract_clear_screen();
		return;
	case 20:
		attract_wait_clear();
		return;
	case 22:
		attract_opening_run(controls_port);
		return;
	case 24:
		attract_next_scene_2pj();
		return;
	case 26:
		attract_title_clear_2pj();
		return;
	case 28:
		attract_title_wait(controls_port);
		return;
	case 30:
		title_show_notices();
		return;
	case 32:
		title_end();
		return;
	case 34:
		demo_start_2pj();
		return;
	case 36:
		demo_play_2pj(controls_port);
		return;
	case 38:
		high_scores_start(controls_port);
		return;
	case 40:
		high_scores_draw_background();
		return;
	case 42:
		d = b;
		high_scores_show_2p(controls_port, d);
		return;
	case 44:
		high_scores_close(controls_port);
		return;
	case 46:
		warning_start(controls_port);
		return;
	case 48:
		warning_first_page();
		return;
	case 50:
		warning_second_page();
		return;
	case 52:
		warning_end(controls_port);
		return;
	case 54:
		coin_title_try_start();
		return;
	case 56:
		coin_title_draw_2pj();
		return;
	case 58:
		coin_title_blink_2p();
		return;
	}
}

/* The attract's scene 0 by its step: the screens cleared, then bank 20's opening run step by step, then
   the next scene. */
void attract_opening_scene_4p(uint16_t controls_port)
{
	for (;;)
	{
		switch ((int8_t)(uint8_t)((uint32_t)mode_phase << 1))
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
			attract_next_scene_4p();
			return;
		case 8:
			attract_title_clear_4p();
			return;
		case 10:
			attract_title_wait(controls_port);
			return;
		case 12:
			title_show_notices();
			return;
		case 14:
			title_end();
			return;
		case 16:
			demo_start_4p();
			return;
		case 18:
			demo_play_4p(controls_port);
			return;
		case 20:
			high_scores_start(controls_port);
			return;
		case 22:
			high_scores_draw_background();
			return;
		case 24:
			high_scores_show_4p(controls_port);
			return;
		case 26:
			high_scores_close(controls_port);
			return;
		case 28:
			warning_skip(controls_port);
			return;
		case 30:
			warning_first_page();
			return;
		case 32:
			warning_second_page();
			return;
		case 34:
			warning_end(controls_port);
			return;
		case 36:
			coin_title_start();
			return;
		case 38:
			coin_title_draw_4p();
			return;
		case 40:
			break;
		case -12:
			continue;
		case -10:
			attract_demo_4p(controls_port);
			return;
		case -8:
			attract_title_4p(controls_port);
			return;
		case -6:
			attract_high_scores_4p(controls_port);
			return;
		case -4:
			attract_warning_4p(controls_port);
			return;
		case -2:
			attract_coin_title_4p(controls_port);
			return;
		}
		break;
	}
	coin_title_blink_4p();
}

/* The attract's scene 0 by its step: the screens cleared, then bank 20's opening run step by step, then
   the next scene. */
void attract_opening_scene_2p(uint16_t controls_port, uint8_t d)
{
	for (;;)
	{
		switch ((int8_t)(uint8_t)((uint32_t)mode_phase << 1))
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
			attract_next_scene_4p();
			return;
		case 8:
			attract_title_clear_4p();
			return;
		case 10:
			attract_title_wait(controls_port);
			return;
		case 12:
			title_show_notices();
			return;
		case 14:
			title_end();
			return;
		case 16:
			demo_start_2p();
			return;
		case 18:
			demo_play_2p(controls_port);
			return;
		case 20:
			high_scores_start(controls_port);
			return;
		case 22:
			high_scores_draw_background();
			return;
		case 24:
			high_scores_show_2p(controls_port, d);
			return;
		case 26:
			high_scores_close(controls_port);
			return;
		case 28:
			warning_skip(controls_port);
			return;
		case 30:
			warning_first_page();
			return;
		case 32:
			warning_second_page();
			return;
		case 34:
			warning_end(controls_port);
			return;
		case 36:
			coin_title_try_start();
			return;
		case 38:
			coin_title_draw_2p();
			return;
		case 40:
			break;
		case -12:
			continue;
		case -10:
			attract_demo_2p(controls_port, d);
			return;
		case -8:
			attract_title_2p(controls_port, d);
			return;
		case -6:
			attract_high_scores_2p(controls_port, d);
			return;
		case -4:
			attract_warning_2p(controls_port, d);
			return;
		case -2:
			attract_coin_title_2p(controls_port, d);
			return;
		}
		break;
	}
	coin_title_blink_2p();
}

/* The attract's scene 0 by its step: the screens cleared, then bank 20's opening run step by step, then
   the next scene. */
void attract_opening_scene_2pj(uint16_t controls_port, uint8_t d)
{
	for (;;)
	{
		switch ((int8_t)(uint8_t)((uint32_t)mode_phase << 1))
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
			attract_next_scene_2pj();
			return;
		case 8:
			attract_title_clear_2pj();
			return;
		case 10:
			attract_title_wait(controls_port);
			return;
		case 12:
			title_show_notices();
			return;
		case 14:
			title_end();
			return;
		case 16:
			demo_start_2pj();
			return;
		case 18:
			demo_play_2pj(controls_port);
			return;
		case 20:
			high_scores_start(controls_port);
			return;
		case 22:
			high_scores_draw_background();
			return;
		case 24:
			high_scores_show_2p(controls_port, d);
			return;
		case 26:
			high_scores_close(controls_port);
			return;
		case 28:
			warning_start(controls_port);
			return;
		case 30:
			warning_first_page();
			return;
		case 32:
			warning_second_page();
			return;
		case 34:
			warning_end(controls_port);
			return;
		case 36:
			coin_title_try_start();
			return;
		case 38:
			coin_title_draw_2pj();
			return;
		case 40:
			break;
		case -18:
			continue;
		case -16:
		case -14:
		case -12:
		case -10:
			attract_demo_2pj(controls_port, d);
			return;
		case -8:
			attract_title_2pj(controls_port, d);
			return;
		case -6:
			attract_high_scores_2pj(controls_port, d);
			return;
		case -4:
			attract_warning_2pj(controls_port, d);
			return;
		case -2:
			attract_coin_title_2pj(controls_port, d);
			return;
		}
		break;
	}
	coin_title_blink_2p();
}

/* Queues the clearing of the three layers and scrolls both layers to FFF0. */
void attract_clear_screen(void)
{
	uint16_t job = 0;

	job = 0u;
	queue_job(job);
	layer_a_scroll_x = 0xFFF0u;
	layer_b_scroll_x = 0xFFF0u;
	mode_phase++;
}

/* Waits until the screen is cleared, then sets the tile banks for the map's scene 0, area 0. */
void attract_wait_clear(void)
{
	if (layer_clear_pending != 0u)
		return;
	map_scene = 0u;
	map_area = 0u;
	set_area_tile_banks();
	mode_phase++;
}

/* Runs bank 20's opening for its step. */
void attract_opening_run(uint16_t controls_port)
{
	uint8_t step_offset = 0;
	uint16_t move = 0, move_number = 0, object = 0;

	window_bank = 0x20u;
	set_lines(window_bank);
	object = attract_opening_scenes_ADDRESS;
	step_offset = (uint32_t)game_step << 1;
	switch ((int8_t)step_offset)
	{
	case 0:
		attract_opening(controls_port);
		return;
	case 2:
		attract_opening_end(controls_port);
		return;
	case 4:
		attract_bart(controls_port);
		return;
	case 6:
		attract_homer(controls_port);
		return;
	case 8:
		attract_lisa(controls_port);
		return;
	case 10:
		attract_marge(controls_port);
		return;
	case 12:
		attract_leap(controls_port);
		return;
	case 14:
		attract_last_screen(controls_port);
		return;
	case 16:
		attract_opening_start(controls_port);
		return;
	case 18:
		attract_opening_zoom();
		return;
	case 20:
		attract_opening_end_start();
		return;
	case 22:
		attract_opening_end_scroll();
		return;
	case 24:
		attract_opening_end_wait();
		return;
	case 26:
		attract_bart_scene_start();
		return;
	case 28:
		attract_bart_scene_move();
		return;
	case 30:
		attract_bart_scene_wait();
		return;
	case 32:
		attract_bart_profile_start();
		return;
	case 34:
		attract_bart_profile_type();
		return;
	case 36:
		attract_bart_profile_end(controls_port);
		return;
	case 38:
		attract_homer_scene_start();
		return;
	case 40:
		attract_homer_scene_wait();
		return;
	case 42:
		attract_homer_scene_end();
		return;
	case 44:
		attract_homer_profile_start();
		return;
	case 46:
		attract_homer_profile_type();
		return;
	case 48:
		attract_homer_profile_end();
		return;
	case 50:
		attract_lisa_scene_start();
		return;
	case 52:
		attract_lisa_scene_walk();
		return;
	case 54:
		attract_lisa_scene_play();
		return;
	case 56:
		attract_lisa_profile_start();
		return;
	case 58:
		attract_lisa_profile_type();
		return;
	case 60:
		attract_lisa_profile_end(controls_port);
		return;
	case 62:
		attract_marge_scene_start();
		return;
	case 64:
		attract_marge_scene_wait();
		return;
	case 66:
		attract_marge_scene_pose();
		return;
	case 68:
		attract_marge_scene_end();
		return;
	case 70:
		attract_marge_profile_start(controls_port);
		return;
	case 72:
		attract_marge_profile_type();
		return;
	case 74:
		attract_marge_profile_end();
		return;
	case 76:
		attract_leap_start();
		return;
	case 78:
		attract_leap_rise();
		return;
	case 80:
		attract_leap_fall();
		return;
	case 82:
		attract_leap_land();
		return;
	case 84:
		attract_leap_end();
		return;
	case 86:
		attract_last_screen_start(controls_port);
		return;
	case 88:
		attract_last_screen_wait(controls_port);
		return;
	case 90:
		move = (uint16_t)leftover_y;
		move_number = (uint32_t)step_offset << 8;
		attract_profile_move_out(object, move, move_number);
		return;
	case 92:
	case 98:
		attract_profile_move_stop(object);
		return;
	case 94:
		move_number = (uint32_t)step_offset << 8;
		attract_profile_move_pause(object, move_number);
		return;
	case 96:
		move = (uint16_t)leftover_y;
		attract_profile_move_back(object, move);
		return;
	case 100:
		attract_profile_move_done();
		return;
	}
}

/* Puts the layers back at 0, silences the sound and goes on to the attract's next scene. */
void attract_next_scene_4p(void)
{
	uint16_t command = 0;

	layer_a_scroll_x = 0u;
	layer_b_scroll_x = 0u;
	command = 0u;
	queue_sound_4p(command);
	mode_step++;
	mode_phase = 0u;
	game_step = 0u;
	step_phase = 0u;
	step_subphase = 0u;
	step_countdown = 0u;
}

/* Puts the layers back at 0, silences the sound and goes on to the attract's next scene. */
void attract_next_scene_2pj(void)
{
	uint32_t zero = 0, negative = 0, overflow = 0, carry = 0;
	uint16_t command = 0;

	layer_a_scroll_x = 0u;
	layer_b_scroll_x = 0u;
	command = 0u;
	queue_sound_2pj(command, &zero, &negative, &overflow, &carry);
	mode_step++;
	mode_phase = 0u;
	game_step = 0u;
	step_phase = 0u;
	step_subphase = 0u;
	step_countdown = 0u;
}

/* The attract's scene 2 by its step: the title screen with the copyright, then the Life in Hell
   characters' credits. */
void attract_title_4p(uint16_t controls_port)
{
	for (;;)
	{
		switch ((int8_t)(uint8_t)((uint32_t)mode_phase << 1))
		{
		case 0:
			attract_title_clear_4p();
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
		case 8:
			demo_start_4p();
			return;
		case 10:
			demo_play_4p(controls_port);
			return;
		case 12:
			high_scores_start(controls_port);
			return;
		case 14:
			high_scores_draw_background();
			return;
		case 16:
			high_scores_show_4p(controls_port);
			return;
		case 18:
			high_scores_close(controls_port);
			return;
		case 20:
			warning_skip(controls_port);
			return;
		case 22:
			warning_first_page();
			return;
		case 24:
			warning_second_page();
			return;
		case 26:
			warning_end(controls_port);
			return;
		case 28:
			coin_title_start();
			return;
		case 30:
			coin_title_draw_4p();
			return;
		case 32:
			break;
		case -20:
			attract_opening_scene_4p(controls_port);
			return;
		case -18:
			attract_demo_4p(controls_port);
			return;
		case -16:
			continue;
		case -14:
			attract_high_scores_4p(controls_port);
			return;
		case -12:
			attract_warning_4p(controls_port);
			return;
		case -10:
			attract_coin_title_4p(controls_port);
			return;
		case -8:
			attract_clear_screen();
			return;
		case -6:
			attract_wait_clear();
			return;
		case -4:
			attract_opening_run(controls_port);
			return;
		case -2:
			attract_next_scene_4p();
			return;
		}
		break;
	}
	coin_title_blink_4p();
}

/* The attract's scene 2 by its step: the title screen with the copyright, then the Life in Hell
   characters' credits. */
void attract_title_2p(uint16_t controls_port, uint8_t d)
{
	for (;;)
	{
		switch ((int8_t)(uint8_t)((uint32_t)mode_phase << 1))
		{
		case 0:
			attract_title_clear_4p();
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
		case 8:
			demo_start_2p();
			return;
		case 10:
			demo_play_2p(controls_port);
			return;
		case 12:
			high_scores_start(controls_port);
			return;
		case 14:
			high_scores_draw_background();
			return;
		case 16:
			high_scores_show_2p(controls_port, d);
			return;
		case 18:
			high_scores_close(controls_port);
			return;
		case 20:
			warning_skip(controls_port);
			return;
		case 22:
			warning_first_page();
			return;
		case 24:
			warning_second_page();
			return;
		case 26:
			warning_end(controls_port);
			return;
		case 28:
			coin_title_try_start();
			return;
		case 30:
			coin_title_draw_2p();
			return;
		case 32:
			break;
		case -20:
			attract_opening_scene_2p(controls_port, d);
			return;
		case -18:
			attract_demo_2p(controls_port, d);
			return;
		case -16:
			continue;
		case -14:
			attract_high_scores_2p(controls_port, d);
			return;
		case -12:
			attract_warning_2p(controls_port, d);
			return;
		case -10:
			attract_coin_title_2p(controls_port, d);
			return;
		case -8:
			attract_clear_screen();
			return;
		case -6:
			attract_wait_clear();
			return;
		case -4:
			attract_opening_run(controls_port);
			return;
		case -2:
			attract_next_scene_4p();
			return;
		}
		break;
	}
	coin_title_blink_2p();
}

/* The attract's scene 2 by its step: the title screen with the copyright, then the Life in Hell
   characters' credits. */
void attract_title_2pj(uint16_t controls_port, uint8_t d)
{
	for (;;)
	{
		switch ((int8_t)(uint8_t)((uint32_t)mode_phase << 1))
		{
		case 0:
			attract_title_clear_2pj();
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
		case 8:
			demo_start_2pj();
			return;
		case 10:
			demo_play_2pj(controls_port);
			return;
		case 12:
			high_scores_start(controls_port);
			return;
		case 14:
			high_scores_draw_background();
			return;
		case 16:
			high_scores_show_2p(controls_port, d);
			return;
		case 18:
			high_scores_close(controls_port);
			return;
		case 20:
			warning_start(controls_port);
			return;
		case 22:
			warning_first_page();
			return;
		case 24:
			warning_second_page();
			return;
		case 26:
			warning_end(controls_port);
			return;
		case 28:
			coin_title_try_start();
			return;
		case 30:
			coin_title_draw_2pj();
			return;
		case 32:
			break;
		case -26:
			attract_opening_scene_2pj(controls_port, d);
			return;
		case -24:
		case -22:
		case -20:
		case -18:
			attract_demo_2pj(controls_port, d);
			return;
		case -16:
			continue;
		case -14:
			attract_high_scores_2pj(controls_port, d);
			return;
		case -12:
			attract_warning_2pj(controls_port, d);
			return;
		case -10:
			attract_coin_title_2pj(controls_port, d);
			return;
		case -8:
			attract_clear_screen();
			return;
		case -6:
			attract_wait_clear();
			return;
		case -4:
			attract_opening_run(controls_port);
			return;
		case -2:
			attract_next_scene_2pj();
			return;
		}
		break;
	}
	coin_title_blink_2p();
}

/* Silences the sound, clears the objects and queues the clearing of the layers. */
void attract_title_clear_4p(void)
{
	uint16_t command = 0, ignored16 = 0, ignored16_2 = 0, job = 0;

	command = 0u;
	queue_sound_4p(command);
	clear_objects(&ignored16, &ignored16_2);
	job = 0u;
	queue_job(job);
	mode_phase++;
}

/* Silences the sound, clears the objects and queues the clearing of the layers. */
void attract_title_clear_2pj(void)
{
	uint32_t zero = 0, negative = 0, overflow = 0, carry = 0;
	uint16_t command = 0, ignored16 = 0, ignored16_2 = 0, job = 0;

	command = 0u;
	queue_sound_2pj(command, &zero, &negative, &overflow, &carry);
	clear_objects(&ignored16, &ignored16_2);
	job = 0u;
	queue_job(job);
	mode_phase++;
}

/* Waits until the screen is cleared, then draws the title. */
void attract_title_wait(uint16_t palette_job)
{
	if (layer_clear_pending != 0u)
		return;
	attract_title_draw(palette_job);
}

/* Draws the title screen: both layers' picture, the title object (kind 0E), the logo's tiles, MATT
   GROENING and the copyright, and fades the colours in. */
void attract_title_draw(uint16_t palette_job)
{
	uint16_t ignored16 = 0, ignored16_2 = 0, layer_and_columns = 0, request = 0, scroll_x = 0, scroll_y = 0, text_number = 0, u = 0;

	scroll_x = 0x10u;
	set_scroll_x(scroll_x);
	scroll_y = 0u;
	set_scroll_y(scroll_y);
	palette_request_kind = 3u;
	request = 0x7A53u;
	palette_job = palette_request(palette_job, request);
	palette_request_kind = 1u;
	request = 0xF07u;
	palette_request(palette_job, request);
	map_scene = 0u;
	map_area = 0u;
	set_area_tile_banks();
	io_write8(colour_bases_back_sprites_fixed, 0x3Fu);
	io_write8(colour_bases_layers_a_b, 0x36u);
	layer_and_columns = 0x26u;
	draw_layer_columns(layer_and_columns, &ignored16, &ignored16_2);
	layer_and_columns = 0x126u;
	draw_layer_columns(layer_and_columns, &ignored16, &ignored16_2);
	layer_a_scroll_y = 0x20u;
	layer_b_scroll_y = 0x20u;
	io_write8(colour_bases_back_sprites_fixed, 0x13u);
	io_write8(colour_bases_layers_a_b, 0x2Cu);
	OBJECT(OBJECT_ADDRESS(14))->flags = 0x80u;
	OBJECT(OBJECT_ADDRESS(14))->animation_flags = 0x80u;
	OBJECT(OBJECT_ADDRESS(14))->kind = 0xEu;
	OBJECT(OBJECT_ADDRESS(14))->animation = 0x9Fu;
	OBJECT(OBJECT_ADDRESS(14))->x = 0xD0u;
	OBJECT(OBJECT_ADDRESS(14))->y = 0x128u;
	text_number = 0u;
	print_game_text(text_number);
	text_number = 5u;
	print_game_text(text_number);
	text_number = 2u;
	print_game_text(text_number);
	text_number = 0x103u;
	print_game_text(text_number);
	text_number = 0x7304u;
	u = print_game_text(text_number);
	palette_request_kind = 4u;
	request = 0x1640u;
	palette_request(u, request);
	attract_timer = 0u;
	mode_phase++;
}
