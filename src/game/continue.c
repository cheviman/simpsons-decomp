/**
 *    Name:        game/continue.c
 *    Description: the continue
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* The game's continue phase: the objects frozen, the players' handling and the continue screen */
void game_continue_phase(void)
{
	struct object *ignored_object = NULL;
	uint32_t carry = 0;
	uint16_t ignored16 = 0, ignored16_2 = 0, u = 0;

	ram.objects_frozen = 1u;
	update_players(&ignored_object, &u, &ignored16_2, &carry);
	game_phase_check(u);
}

/* By mode_phase: while the stages play, the check that someone still plays; in the continue phase, the
   continue screen */
uint16_t game_phase_check(uint16_t u)
{
	uint16_t ignored16 = 0, ignored16_2 = 0, player = 0;

	player = game_phase_checks_ADDRESS;
	switch ((int8_t)(uint8_t)((uint32_t)ram.mode_phase << 1))
	{
	case 0:
	case 6:
	case 8:
		game_phase_check_none();
		return u;
	case 2:
		check_players_out(0u);
		return u;
	case 4:
		continue_screen(&ignored16, &u, &ignored16_2);
		return u;
	case -12:
		player_out(player, COIN_SLOT(u));
		return u;
	case -10:
	case -2:
		player_join(player, COIN_SLOT(u), 0u);
		return u;
	case -8:
		player_playing(player, COIN_SLOT(u), 0u);
		return u;
	case -6:
		player_continue_countdown(player, COIN_SLOT(u));
		return u;
	case -4:
		player_game_over(player, COIN_SLOT(u));
		return u;
	}
	unreachable();
}

/* Nothing to check in this phase */
void game_phase_check_none(void)
{
}

/* When no player is playing any more: the continue's music, the stall object freed, the objects frozen
   and the game's continue phase */
uint16_t check_players_out(uint8_t d)
{
	uint8_t play_status = 0;
	uint16_t command = 0, play_status_word = 0;

	play_status = ram.marge_play_status;
	if (play_status != 2u)
	{
		play_status = ram.homer_play_status;
		if (play_status != 2u)
		{
			play_status = ram.bart_play_status;
			if (play_status != 2u)
			{
				play_status = ram.lisa_play_status;
				if (play_status == 2u)
				{
					play_status_word = (d & 0xFFu) | ((uint32_t)play_status << 8);
					return play_status_word;
				}
				command = 0u;
				queue_sound_always(command);
				command = 0xA100u;
				queue_sound_always(command);
				if (ram.hurry_up_out != 0u)
				{
					ram.hurry_up_out = 0u;
					mem_write8(ram.hurry_up_object, 0u);
				}
				d = 0u;
				ram.hurry_up_frames = 0u;
				ram.objects_frozen = 1u;
				play_status = 2u;
				ram.mode_phase = 2u;
			}
		}
	}
	play_status_word = (d & 0xFFu) | ((uint32_t)play_status << 8);
	return play_status_word;
}

/* A frame of the continue screen: CONTINUE and its count, a second each 60 frames or each press; a
   player who joins resumes the game and its music; at 0 the waiting players are out and the game over
   phase starts */
void continue_screen(uint16_t *p_player, uint16_t *p_countdown_address, uint16_t *p_d)
{
	struct player_counters *countdown_address = PLAYER_COUNTERS(*p_countdown_address);
	uint8_t d = (uint8_t)*p_d;
	uint32_t carry = 0, half_carry = 0;
	uint8_t a = 0, b = 0, player_number = 0, seconds = 0, state = 0;
	uint16_t command = 0, d_2 = 0, player = 0, x = 0;
	struct player_values *player_vars = NULL;
	uint8_t saved_player_number = 0;
	uint8_t old_seconds = 0, seconds_sum = 0, record_state = 0, old_seconds_2 = 0, seconds_sum_2 = 0, record_state_2 = 0;
	uint16_t credit_given = 0;
	struct player_counters *countdown = NULL, *countdown_2 = NULL, *countdown_3 = NULL;

	b = (uint8_t)d;
	if (ram.marge_play_status == 2u || ram.homer_play_status == 2u || ram.bart_play_status == 2u || ram.lisa_play_status == 2u)
	{
		ram.window_bank = 0x20u;
		set_lines(ram.window_bank);
		continue_end();
		resume_stage_music();
		ram.mode_phase = 1u;
		ram.objects_frozen = 0u;
		clear_text_layer(&x, &d_2);
		a = (uint8_t)(d_2 >> 8);
		b = (uint8_t)d_2;
		d_2 = ((uint32_t)(uint8_t)~a << 8) | b;
		*p_player = x;
		*p_d = d_2;
		return;
	}
	saved_player_number = b;
	ram.window_bank = 0x20u;
	set_lines(ram.window_bank);
	state = saved_player_number;
	continue_draw();
	player = player_records[(int8_t)((uint8_t)((uint32_t)ram.continue_player << 1)) / 2];
	ram.continue_frames++;
	if (ram.continue_frames == 0x3Cu)
	{
		old_seconds = ram.continue_seconds;
		seconds_sum = 0x99u + old_seconds;
		half_carry = ((0x99u ^ old_seconds ^ seconds_sum) >> 4) & 1u;
		carry = (uint8_t)(0x99u + old_seconds) < 0x99u;
		seconds = konami_daa(seconds_sum, half_carry, carry);
		if (seconds == 0x99u)
		{
			player_vars = PLAYER_VALUES(ADDRESS(&ram.player_variables));
			player_number = 0u;
			do
			{
				record_state = player_vars->state;
				if (record_state == 3u)
				{
					saved_player_number = player_number;
					player = player_records[(int8_t)((uint8_t)((uint32_t)player_number << 1)) / 2];
					countdown = PLAYER_COUNTERS(PLAYER(player)->countdown);
					countdown_address = countdown;
					countdown_address->seconds = 0u;
					countdown_address->frames = 0u;
					credit_given = PLAYER(player)->credit_given;
					mem_write8(credit_given, 0u);
					player_vars->state = 4u;
					player_number = saved_player_number;
				}
				player_vars = AFTER(player_vars, 1);
				player_number++;
			} while (player_number != 4u);
			command = 0u;
			queue_sound_always(command);
			command = 0x7F00u;
			queue_sound_always(command);
			command = 0x9200u;
			queue_sound_always(command);
			ram.continue_seconds = 0u;
			ram.continue_player = 0u;
			ram.mode_phase = 3u;
			ram.game_step = 0u;
			leftover_y = ADDRESS(player_vars);
			d_2 = 0x300u;
			*p_player = player;
			*p_countdown_address = ADDRESS(countdown_address);
			*p_d = d_2;
			return;
		}
		ram.continue_seconds = seconds;
		ram.continue_frames = 0u;
	}
	if (((ELEMENT(ram.player_controls, 2) | ELEMENT(ram.player_controls, 6) | ELEMENT(ram.player_controls, 10) | ELEMENT(ram.player_controls, 14)) & 0x10u) == 0u)
	{
		if (ram.continue_seconds == ram.continue_seconds_heard)
		{
			seconds = ram.continue_seconds;
			ram.continue_seconds_heard = seconds;
			d_2 = ((uint32_t)seconds << 8) | state;
			*p_player = player;
			*p_countdown_address = ADDRESS(countdown_address);
			*p_d = d_2;
			return;
		}
		b = 1u;
		command = 0x501u;
		queue_sound_always(command);
		seconds = ram.continue_seconds;
		ram.continue_seconds_heard = seconds;
		d_2 = ((uint32_t)seconds << 8) | b;
		*p_player = player;
		*p_countdown_address = ADDRESS(countdown_address);
		*p_d = d_2;
		return;
	}
	countdown_2 = PLAYER_COUNTERS(PLAYER(player)->countdown);
	countdown_address = countdown_2;
	old_seconds_2 = ram.continue_seconds;
	seconds_sum_2 = 0x99u + old_seconds_2;
	half_carry = ((0x99u ^ old_seconds_2 ^ seconds_sum_2) >> 4) & 1u;
	carry = (uint8_t)(0x99u + old_seconds_2) < 0x99u;
	seconds = konami_daa(seconds_sum_2, half_carry, carry);
	if (seconds == 0x99u)
	{
		player_vars = PLAYER_VALUES(ADDRESS(&ram.player_variables));
		player_number = 0u;
		do
		{
			record_state = player_vars->state;
			if (record_state == 3u)
			{
				saved_player_number = player_number;
				player = player_records[(int8_t)((uint8_t)((uint32_t)player_number << 1)) / 2];
				countdown = PLAYER_COUNTERS(PLAYER(player)->countdown);
				countdown_address = countdown;
				countdown_address->seconds = 0u;
				countdown_address->frames = 0u;
				credit_given = PLAYER(player)->credit_given;
				mem_write8(credit_given, 0u);
				player_vars->state = 4u;
				player_number = saved_player_number;
			}
			player_vars = AFTER(player_vars, 1);
			player_number++;
		} while (player_number != 4u);
		command = 0u;
		queue_sound_always(command);
		command = 0x7F00u;
		queue_sound_always(command);
		command = 0x9200u;
		queue_sound_always(command);
		ram.continue_seconds = 0u;
		ram.continue_player = 0u;
		ram.mode_phase = 3u;
		ram.game_step = 0u;
		leftover_y = ADDRESS(player_vars);
		d_2 = 0x300u;
		*p_player = player;
		*p_countdown_address = ADDRESS(countdown_address);
		*p_d = d_2;
		return;
	}
	ram.continue_frames = 0u;
	ram.continue_seconds = seconds;
	countdown_address->seconds = seconds;
	player_vars = PLAYER_VALUES(ADDRESS(&ram.player_variables));
	player_number = 0u;
	do
	{
		record_state_2 = player_vars->state;
		state = record_state_2;
		if (state == 3u)
		{
			saved_player_number = player_number;
			player = player_records[(int8_t)((uint8_t)((uint32_t)player_number << 1)) / 2];
			countdown_3 = PLAYER_COUNTERS(PLAYER(player)->countdown);
			countdown_address = countdown_3;
			seconds = ram.continue_seconds;
			if (seconds <= countdown_address->seconds)
			{
				countdown_address->seconds = seconds;
				countdown_address->frames = 0u;
			}
			player_number = saved_player_number;
		}
		player_vars = AFTER(player_vars, 1);
		leftover_y = ADDRESS(player_vars);
		player_number++;
	} while (player_number != 4u);
	if (ram.continue_seconds == ram.continue_seconds_heard)
	{
		seconds = ram.continue_seconds;
		ram.continue_seconds_heard = seconds;
		d_2 = ((uint32_t)seconds << 8) | state;
		*p_player = player;
		*p_countdown_address = ADDRESS(countdown_address);
		*p_d = d_2;
		return;
	}
	b = 1u;
	command = 0x501u;
	queue_sound_always(command);
	seconds = ram.continue_seconds;
	ram.continue_seconds_heard = seconds;
	d_2 = ((uint32_t)seconds << 8) | b;
	*p_player = player;
	*p_countdown_address = ADDRESS(countdown_address);
	*p_d = d_2;
}
