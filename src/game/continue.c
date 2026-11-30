/**
 *    Name:        game/continue.c
 *    Description: the continue
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-11-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* The game's continue phase: the objects frozen, the players' handling and the continue screen */
void game_continue_phase_4p(void)
{
	uint16_t u = 0;

	objects_frozen = 1u;
	u = update_players_4p();
	game_phase_check_4p(u);
}

/* The game's continue phase: the objects frozen, the players' handling and the continue screen */
void game_continue_phase_2p(void)
{
	uint16_t u = 0;

	objects_frozen = 1u;
	u = request_absent_player_palettes();
	game_phase_check_2p(u);
}

/* By mode_phase: while the stages play, the check that someone still plays; in the continue phase, the
   continue screen */
uint16_t game_phase_check_4p(uint16_t slot)
{
	uint16_t player = 0;

	player = game_phase_checks_ADDRESS_4p;
	switch ((int8_t)(uint8_t)((uint32_t)mode_phase << 1))
	{
	case 0:
	case 6:
	case 8:
		game_phase_check_none();
		return slot;
	case 2:
		check_players_out_4p();
		return slot;
	case 4:
		return continue_screen_4p(slot);
	case -12:
		player_out_4p(player, slot);
		return slot;
	case -10:
	case -2:
		player_join_4p(player, slot);
		return slot;
	case -8:
		player_playing_4p(player, slot);
		return slot;
	case -6:
		player_continue_countdown_4p(player, slot);
		return slot;
	case -4:
		player_game_over_4p(player, slot);
		return slot;
	}
	unreachable();
}

/* By mode_phase: while the stages play, the check that someone still plays; in the continue phase, the
   continue screen */
uint16_t game_phase_check_2p(uint16_t slot)
{
	uint16_t player = 0;

	player = game_phase_checks_ADDRESS;
	switch ((int8_t)(uint8_t)((uint32_t)mode_phase << 1))
	{
	case 0:
	case 6:
	case 8:
		game_phase_check_none();
		return slot;
	case 2:
		check_players_out_2p_2pj();
		return slot;
	case 4:
		return continue_screen_2p_2pj(slot);
	case 10:
		check_seat_choosing();
		return slot;
	case -14:
		player_out_2p(player, slot);
		return slot;
	case -12:
	case -2:
		player_join_2p(player);
		return slot;
	case -10:
		return seat_choose_character(player, slot);
	case -8:
		player_playing_2p(player, slot);
		return slot;
	case -6:
		player_continue_countdown_2p(player, slot);
		return slot;
	case -4:
		player_game_over_2p(player, slot);
		return slot;
	}
	unreachable();
}

/* Nothing to check in this phase */
void game_phase_check_none(void)
{
}

/* When no player is playing any more: the continue's music, the stall object freed, the objects frozen
   and the game's continue phase */
void check_players_out_4p(void)
{
	uint16_t command = 0;

	if (marge_play_status == 2u || homer_play_status == 2u || bart_play_status == 2u || lisa_play_status == 2u)
		return;
	command = 0u;
	queue_sound_always_4p(command);
	command = 0xA100u;
	queue_sound_always_4p(command);
	if (hurry_up_out != 0u)
	{
		hurry_up_out = 0u;
		mem_write8(hurry_up_object, 0u);
	}
	hurry_up_frames = 0u;
	objects_frozen = 1u;
	mode_phase = 2u;
}

/* When no player is playing any more: the continue's music, the stall object freed, the objects frozen
   and the game's continue phase */
void check_players_out_2p(void)
{
	uint16_t command = 0;

	if (marge_play_status == 2u || homer_play_status == 2u)
		return;
	command = 0xA100u;
	queue_sound_always_4p(command);
	if (hurry_up_out != 0u)
	{
		hurry_up_out = 0u;
		mem_write8(hurry_up_object, 0u);
	}
	hurry_up_frames = 0u;
	objects_frozen = 1u;
	mode_phase = 2u;
}

/* When no player is playing any more: the continue's music, the stall object freed, the objects frozen
   and the game's continue phase */
void check_players_out_2pj(void)
{
	uint32_t zero = 0, negative = 0, overflow = 0, carry = 0;
	uint16_t command = 0;

	if (marge_play_status == 2u || homer_play_status == 2u)
		return;
	command = 0xA100u;
	queue_sound_always_2pj(command, &zero, &negative, &overflow, &carry);
	if (hurry_up_out != 0u)
	{
		hurry_up_out = 0u;
		mem_write8(hurry_up_object, 0u);
	}
	hurry_up_frames = 0u;
	objects_frozen = 1u;
	mode_phase = 2u;
}

/* A frame of the continue screen: CONTINUE and its count, a second each 60 frames or each press; a
   player who joins resumes the game and its music; at 0 the waiting players are out and the game over
   phase starts */
uint16_t continue_screen_4p(uint16_t countdown_address)
{
	uint32_t carry = 0, half_carry = 0;
	uint8_t player_number = 0, seconds = 0;
	uint16_t command = 0, ignored16 = 0, ignored16_2 = 0, player = 0, player_vars = 0;
	uint8_t saved_player_number = 0;
	uint8_t old_seconds = 0, seconds_sum = 0, record_state = 0, old_seconds_2 = 0, seconds_sum_2 = 0, record_state_2 = 0;
	uint16_t countdown = 0, credit_given = 0, countdown_2 = 0, countdown_3 = 0;

	if (marge_play_status == 2u || homer_play_status == 2u || bart_play_status == 2u || lisa_play_status == 2u)
	{
		window_bank = 0x20u;
		set_lines(window_bank);
		continue_end();
		resume_stage_music();
		mode_phase = 1u;
		objects_frozen = 0u;
		clear_text_layer_4p(&ignored16, &ignored16_2);
		return countdown_address;
	}
	window_bank = 0x20u;
	set_lines(window_bank);
	continue_draw_4p();
	player = player_records[(int8_t)((uint8_t)((uint32_t)continue_player << 1)) / 2];
	continue_frames++;
	if (continue_frames == 0x3Cu)
	{
		old_seconds = continue_seconds;
		seconds_sum = 0x99u + old_seconds;
		half_carry = ((0x99u ^ old_seconds ^ seconds_sum) >> 4) & 1u;
		carry = (uint8_t)(0x99u + old_seconds) < 0x99u;
		seconds = konami_daa(seconds_sum, half_carry, carry);
		if (seconds == 0x99u)
		{
			player_vars = player_variables_ADDRESS;
			player_number = 0u;
			do
			{
				record_state = PLAYER_VALUES(player_vars)->state;
				if (record_state == 3u)
				{
					saved_player_number = player_number;
					player = player_records[(int8_t)((uint8_t)((uint32_t)player_number << 1)) / 2];
					countdown = PLAYER_4p(player)->countdown;
					countdown_address = countdown;
					PLAYER_COUNTERS(countdown_address)->seconds = 0u;
					PLAYER_COUNTERS(countdown_address)->frames = 0u;
					credit_given = PLAYER_4p(player)->credit_given;
					BYTE_VARIABLE(credit_given)->value = 0u;
					PLAYER_VALUES(player_vars)->state = 4u;
					player_number = saved_player_number;
				}
				player_vars += 8u;
				player_number++;
			} while (player_number != 4u);
			command = 0u;
			queue_sound_always_4p(command);
			command = 0x7F00u;
			queue_sound_always_4p(command);
			command = 0x9200u;
			queue_sound_always_4p(command);
			continue_seconds = 0u;
			continue_player = 0u;
			mode_phase = 3u;
			game_step = 0u;
			return countdown_address;
		}
		continue_seconds = seconds;
		continue_frames = 0u;
	}
	if (((player_controls(2) | player_controls(6) | player_controls(10) | player_controls(14)) & 0x10u) == 0u)
	{
		if (continue_seconds != continue_seconds_heard)
		{
			command = 0x501u;
			queue_sound_always_4p(command);
		}
		continue_seconds_heard = continue_seconds;
		return countdown_address;
	}
	countdown_2 = PLAYER_4p(player)->countdown;
	countdown_address = countdown_2;
	old_seconds_2 = continue_seconds;
	seconds_sum_2 = 0x99u + old_seconds_2;
	half_carry = ((0x99u ^ old_seconds_2 ^ seconds_sum_2) >> 4) & 1u;
	carry = (uint8_t)(0x99u + old_seconds_2) < 0x99u;
	seconds = konami_daa(seconds_sum_2, half_carry, carry);
	if (seconds == 0x99u)
	{
		player_vars = player_variables_ADDRESS;
		player_number = 0u;
		do
		{
			record_state = PLAYER_VALUES(player_vars)->state;
			if (record_state == 3u)
			{
				saved_player_number = player_number;
				player = player_records[(int8_t)((uint8_t)((uint32_t)player_number << 1)) / 2];
				countdown = PLAYER_4p(player)->countdown;
				countdown_address = countdown;
				PLAYER_COUNTERS(countdown_address)->seconds = 0u;
				PLAYER_COUNTERS(countdown_address)->frames = 0u;
				credit_given = PLAYER_4p(player)->credit_given;
				BYTE_VARIABLE(credit_given)->value = 0u;
				PLAYER_VALUES(player_vars)->state = 4u;
				player_number = saved_player_number;
			}
			player_vars += 8u;
			player_number++;
		} while (player_number != 4u);
		command = 0u;
		queue_sound_always_4p(command);
		command = 0x7F00u;
		queue_sound_always_4p(command);
		command = 0x9200u;
		queue_sound_always_4p(command);
		continue_seconds = 0u;
		continue_player = 0u;
		mode_phase = 3u;
		game_step = 0u;
		return countdown_address;
	}
	continue_frames = 0u;
	continue_seconds = seconds;
	PLAYER_COUNTERS(countdown_address)->seconds = seconds;
	player_vars = player_variables_ADDRESS;
	player_number = 0u;
	do
	{
		record_state_2 = PLAYER_VALUES(player_vars)->state;
		if (record_state_2 == 3u)
		{
			saved_player_number = player_number;
			countdown_3 = PLAYER_4p(player_records[(int8_t)((uint8_t)((uint32_t)player_number << 1)) / 2])->countdown;
			countdown_address = countdown_3;
			seconds = continue_seconds;
			if (seconds <= PLAYER_COUNTERS(countdown_address)->seconds)
			{
				PLAYER_COUNTERS(countdown_address)->seconds = seconds;
				PLAYER_COUNTERS(countdown_address)->frames = 0u;
			}
			player_number = saved_player_number;
		}
		player_vars += 8u;
		player_number++;
	} while (player_number != 4u);
	if (continue_seconds != continue_seconds_heard)
	{
		command = 0x501u;
		queue_sound_always_4p(command);
	}
	continue_seconds_heard = continue_seconds;
	return countdown_address;
}

/* A frame of the continue screen: CONTINUE and its count, a second each 60 frames or each press; a
   player who joins resumes the game and its music; at 0 the waiting players are out and the game over
   phase starts */
uint16_t continue_screen_2p(uint16_t countdown_address)
{
	uint32_t carry = 0, half_carry = 0;
	uint8_t player_number = 0, seconds = 0;
	uint16_t command = 0, player = 0, player_vars = 0;
	uint8_t saved_player_number = 0;
	uint8_t old_seconds = 0, seconds_sum = 0, record_state = 0, old_seconds_2 = 0, seconds_sum_2 = 0, record_state_2 = 0;
	uint16_t countdown = 0, credit_given = 0, countdown_2 = 0, countdown_3 = 0;

	if (marge_play_status != 0u || homer_play_status != 0u)
	{
		window_bank = 0x20u;
		set_lines(window_bank);
		continue_end();
		resume_stage_music();
		mode_phase = 5u;
		clear_text_layer_2p();
		return countdown_address;
	}
	window_bank = 0x20u;
	set_lines(window_bank);
	continue_draw_2p();
	player = player_records[(int8_t)((uint8_t)((uint32_t)continue_player << 1)) / 2];
	continue_frames++;
	if (continue_frames == 0x3Cu)
	{
		old_seconds = continue_seconds;
		seconds_sum = 0x99u + old_seconds;
		half_carry = ((0x99u ^ old_seconds ^ seconds_sum) >> 4) & 1u;
		carry = (uint8_t)(0x99u + old_seconds) < 0x99u;
		seconds = konami_daa(seconds_sum, half_carry, carry);
		if (seconds == 0x99u)
		{
			player_vars = player_variables_ADDRESS;
			player_number = 0u;
			do
			{
				record_state = PLAYER_VALUES(player_vars)->state;
				if (record_state == 4u)
				{
					saved_player_number = player_number;
					player = player_records[(int8_t)((uint8_t)((uint32_t)player_number << 1)) / 2];
					countdown = PLAYER_2p(player)->countdown;
					countdown_address = countdown;
					PLAYER_COUNTERS(countdown_address)->seconds = 0u;
					PLAYER_COUNTERS(countdown_address)->frames = 0u;
					credit_given = PLAYER_2p(player)->credit_given;
					BYTE_VARIABLE(credit_given)->value = 0u;
					PLAYER_VALUES(player_vars)->state = 5u;
					player_number = saved_player_number;
				}
				player_vars += 8u;
				player_number++;
			} while (player_number != 2u);
			command = 0u;
			queue_sound_always_4p(command);
			command = 0x7F00u;
			queue_sound_always_4p(command);
			command = 0x9200u;
			queue_sound_always_4p(command);
			continue_seconds = 0u;
			continue_player = 0u;
			mode_phase = 3u;
			game_step = 0u;
			return countdown_address;
		}
		continue_seconds = seconds;
		continue_frames = 0u;
	}
	if (((seat_inputs(2) | seat_inputs(5)) & 0x10u) == 0u)
	{
		if (continue_seconds != continue_seconds_heard)
		{
			command = 0x501u;
			queue_sound_always_4p(command);
		}
		continue_seconds_heard = continue_seconds;
		return countdown_address;
	}
	countdown_2 = PLAYER_2p(player)->countdown;
	countdown_address = countdown_2;
	old_seconds_2 = continue_seconds;
	seconds_sum_2 = 0x99u + old_seconds_2;
	half_carry = ((0x99u ^ old_seconds_2 ^ seconds_sum_2) >> 4) & 1u;
	carry = (uint8_t)(0x99u + old_seconds_2) < 0x99u;
	seconds = konami_daa(seconds_sum_2, half_carry, carry);
	if (seconds == 0x99u)
	{
		player_vars = player_variables_ADDRESS;
		player_number = 0u;
		do
		{
			record_state = PLAYER_VALUES(player_vars)->state;
			if (record_state == 4u)
			{
				saved_player_number = player_number;
				player = player_records[(int8_t)((uint8_t)((uint32_t)player_number << 1)) / 2];
				countdown = PLAYER_2p(player)->countdown;
				countdown_address = countdown;
				PLAYER_COUNTERS(countdown_address)->seconds = 0u;
				PLAYER_COUNTERS(countdown_address)->frames = 0u;
				credit_given = PLAYER_2p(player)->credit_given;
				BYTE_VARIABLE(credit_given)->value = 0u;
				PLAYER_VALUES(player_vars)->state = 5u;
				player_number = saved_player_number;
			}
			player_vars += 8u;
			player_number++;
		} while (player_number != 2u);
		command = 0u;
		queue_sound_always_4p(command);
		command = 0x7F00u;
		queue_sound_always_4p(command);
		command = 0x9200u;
		queue_sound_always_4p(command);
		continue_seconds = 0u;
		continue_player = 0u;
		mode_phase = 3u;
		game_step = 0u;
		return countdown_address;
	}
	continue_frames = 0u;
	continue_seconds = seconds;
	PLAYER_COUNTERS(countdown_address)->seconds = seconds;
	player_vars = player_variables_ADDRESS;
	player_number = 0u;
	do
	{
		record_state_2 = PLAYER_VALUES(player_vars)->state;
		if (record_state_2 == 4u)
		{
			saved_player_number = player_number;
			countdown_3 = PLAYER_2p(player_records[(int8_t)((uint8_t)((uint32_t)player_number << 1)) / 2])->countdown;
			countdown_address = countdown_3;
			seconds = continue_seconds;
			if (seconds <= PLAYER_COUNTERS(countdown_address)->seconds)
			{
				PLAYER_COUNTERS(countdown_address)->seconds = seconds;
				PLAYER_COUNTERS(countdown_address)->frames = 0u;
			}
			player_number = saved_player_number;
		}
		player_vars += 8u;
		player_number++;
	} while (player_number != 2u);
	if (continue_seconds != continue_seconds_heard)
	{
		command = 0x501u;
		queue_sound_always_4p(command);
	}
	continue_seconds_heard = continue_seconds;
	return countdown_address;
}

/* A frame of the continue screen: CONTINUE and its count, a second each 60 frames or each press; a
   player who joins resumes the game and its music; at 0 the waiting players are out and the game over
   phase starts */
uint16_t continue_screen_2pj(uint16_t countdown_address)
{
	uint32_t zero = 0, negative = 0, overflow = 0, carry = 0, half_carry = 0;
	uint8_t player_number = 0, seconds = 0;
	uint16_t command = 0, player = 0, player_vars = 0;
	uint8_t saved_player_number = 0;
	uint8_t old_seconds = 0, seconds_sum = 0, record_state = 0, old_seconds_2 = 0, seconds_sum_2 = 0, record_state_2 = 0;
	uint16_t countdown = 0, credit_given = 0, countdown_2 = 0, countdown_3 = 0;

	if (marge_play_status != 0u || homer_play_status != 0u)
	{
		window_bank = 0x20u;
		set_lines(window_bank);
		continue_end();
		resume_stage_music();
		mode_phase = 5u;
		clear_text_layer_2p();
		return countdown_address;
	}
	window_bank = 0x20u;
	set_lines(window_bank);
	continue_draw_4p();
	player = player_records[(int8_t)((uint8_t)((uint32_t)continue_player << 1)) / 2];
	continue_frames++;
	if (continue_frames == 0x3Cu)
	{
		old_seconds = continue_seconds;
		seconds_sum = 0x99u + old_seconds;
		half_carry = ((0x99u ^ old_seconds ^ seconds_sum) >> 4) & 1u;
		carry = (uint8_t)(0x99u + old_seconds) < 0x99u;
		seconds = konami_daa(seconds_sum, half_carry, carry);
		if (seconds == 0x99u)
		{
			player_vars = player_variables_ADDRESS;
			player_number = 0u;
			do
			{
				record_state = PLAYER_VALUES(player_vars)->state;
				if (record_state == 4u)
				{
					saved_player_number = player_number;
					player = player_records[(int8_t)((uint8_t)((uint32_t)player_number << 1)) / 2];
					countdown = PLAYER_2pj(player)->countdown;
					countdown_address = countdown;
					PLAYER_COUNTERS(countdown_address)->seconds = 0u;
					PLAYER_COUNTERS(countdown_address)->frames = 0u;
					credit_given = PLAYER_2pj(player)->credit_given;
					BYTE_VARIABLE(credit_given)->value = 0u;
					PLAYER_VALUES(player_vars)->state = 5u;
					player_number = saved_player_number;
				}
				player_vars += 8u;
				player_number++;
			} while (player_number != 2u);
			command = 0u;
			queue_sound_always_2pj(command, &zero, &negative, &overflow, &carry);
			command = 0x7F00u;
			queue_sound_always_2pj(command, &zero, &negative, &overflow, &carry);
			command = 0x9200u;
			queue_sound_always_2pj(command, &zero, &negative, &overflow, &carry);
			continue_seconds = 0u;
			continue_player = 0u;
			mode_phase = 3u;
			game_step = 0u;
			return countdown_address;
		}
		continue_seconds = seconds;
		continue_frames = 0u;
	}
	if (((seat_inputs(2) | seat_inputs(5)) & 0x10u) == 0u)
	{
		if (continue_seconds != continue_seconds_heard)
		{
			command = 0x501u;
			queue_sound_always_2pj(command, &zero, &negative, &overflow, &carry);
		}
		continue_seconds_heard = continue_seconds;
		return countdown_address;
	}
	countdown_2 = PLAYER_2pj(player)->countdown;
	countdown_address = countdown_2;
	old_seconds_2 = continue_seconds;
	seconds_sum_2 = 0x99u + old_seconds_2;
	half_carry = ((0x99u ^ old_seconds_2 ^ seconds_sum_2) >> 4) & 1u;
	carry = (uint8_t)(0x99u + old_seconds_2) < 0x99u;
	seconds = konami_daa(seconds_sum_2, half_carry, carry);
	if (seconds == 0x99u)
	{
		player_vars = player_variables_ADDRESS;
		player_number = 0u;
		do
		{
			record_state = PLAYER_VALUES(player_vars)->state;
			if (record_state == 4u)
			{
				saved_player_number = player_number;
				player = player_records[(int8_t)((uint8_t)((uint32_t)player_number << 1)) / 2];
				countdown = PLAYER_2pj(player)->countdown;
				countdown_address = countdown;
				PLAYER_COUNTERS(countdown_address)->seconds = 0u;
				PLAYER_COUNTERS(countdown_address)->frames = 0u;
				credit_given = PLAYER_2pj(player)->credit_given;
				BYTE_VARIABLE(credit_given)->value = 0u;
				PLAYER_VALUES(player_vars)->state = 5u;
				player_number = saved_player_number;
			}
			player_vars += 8u;
			player_number++;
		} while (player_number != 2u);
		command = 0u;
		queue_sound_always_2pj(command, &zero, &negative, &overflow, &carry);
		command = 0x7F00u;
		queue_sound_always_2pj(command, &zero, &negative, &overflow, &carry);
		command = 0x9200u;
		queue_sound_always_2pj(command, &zero, &negative, &overflow, &carry);
		continue_seconds = 0u;
		continue_player = 0u;
		mode_phase = 3u;
		game_step = 0u;
		return countdown_address;
	}
	continue_frames = 0u;
	continue_seconds = seconds;
	PLAYER_COUNTERS(countdown_address)->seconds = seconds;
	player_vars = player_variables_ADDRESS;
	player_number = 0u;
	do
	{
		record_state_2 = PLAYER_VALUES(player_vars)->state;
		if (record_state_2 == 4u)
		{
			saved_player_number = player_number;
			countdown_3 = PLAYER_2pj(player_records[(int8_t)((uint8_t)((uint32_t)player_number << 1)) / 2])->countdown;
			countdown_address = countdown_3;
			seconds = continue_seconds;
			if (seconds <= PLAYER_COUNTERS(countdown_address)->seconds)
			{
				PLAYER_COUNTERS(countdown_address)->seconds = seconds;
				PLAYER_COUNTERS(countdown_address)->frames = 0u;
			}
			player_number = saved_player_number;
		}
		player_vars += 8u;
		player_number++;
	} while (player_number != 2u);
	if (continue_seconds != continue_seconds_heard)
	{
		command = 0x501u;
		queue_sound_always_2pj(command, &zero, &negative, &overflow, &carry);
	}
	continue_seconds_heard = continue_seconds;
	return countdown_address;
}

/* When either of the first two play statuses (49F0, 49F1) is 2, clears objects_frozen (4879) and sets
   mode_phase (4802) to 1; no scenario reaches it */
void check_seat_choosing(void)
{
	if (marge_play_status == 2u || homer_play_status == 2u)
	{
		objects_frozen = 0u;
		mode_phase = 1u;
		return;
	}
}
