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
	uint16_t ignored16 = 0;

	ram.objects_frozen = 1u;
	update_players();
	game_phase_check(ignored16);
}

/* By mode_phase: while the stages play, the check that someone still plays; in the continue phase, the
   continue screen */
uint16_t game_phase_check(uint16_t slot)
{
	switch ((int8_t)(uint8_t)((uint32_t)ram.mode_phase << 1))
	{
	case 0:
	case 6:
	case 8:
		game_phase_check_none();
		return slot;
	case 2:
		check_players_out();
		return slot;
	case 4:
		return ADDRESS(continue_screen(PLAYER_COUNTERS(slot)));
	}
	unreachable();
}

/* Nothing to check in this phase */
void game_phase_check_none(void)
{
}

/* When no player is playing any more: the continue's music, the stall object freed, the objects frozen
   and the game's continue phase */
void check_players_out(void)
{
	uint16_t command = 0;

	if (ram.marge_play_status == 2u || ram.homer_play_status == 2u || ram.bart_play_status == 2u || ram.lisa_play_status == 2u)
		return;
	command = 0u;
	queue_sound_always(command);
	command = 0xA100u;
	queue_sound_always(command);
	if (ram.hurry_up_out != 0u)
	{
		ram.hurry_up_out = 0u;
		OBJECT(ram.hurry_up_object)->flags = 0u;
	}
	ram.hurry_up_frames = 0u;
	ram.objects_frozen = 1u;
	ram.mode_phase = 2u;
}

/* A frame of the continue screen: CONTINUE and its count, a second each 60 frames or each press; a
   player who joins resumes the game and its music; at 0 the waiting players are out and the game over
   phase starts */
struct player_counters *continue_screen(struct player_counters *countdown_address)
{
	uint8_t player_number = 0, seconds = 0;
	uint16_t command = 0, ignored16 = 0, ignored16_2 = 0, player = 0;
	struct player_values *player_vars = NULL;
	uint8_t saved_player_number = 0;

	if (ram.marge_play_status == 2u || ram.homer_play_status == 2u || ram.bart_play_status == 2u || ram.lisa_play_status == 2u)
	{
		ram.window_bank = 0x20u;
		set_lines(ram.window_bank);
		continue_end();
		resume_stage_music();
		ram.mode_phase = 1u;
		ram.objects_frozen = 0u;
		clear_text_layer(&ignored16, &ignored16_2);
		return countdown_address;
	}
	ram.window_bank = 0x20u;
	set_lines(ram.window_bank);
	continue_draw();
	player = player_records[(int8_t)((uint8_t)((uint32_t)ram.continue_player << 1)) / 2];
	ram.continue_frames++;
	if (ram.continue_frames == 0x3Cu)
	{
		seconds = bcd_add8(0x99u, ram.continue_seconds);
		if (seconds == 0x99u)
		{
			player_vars = PLAYER_VALUES(ADDRESS(&ram.player_variables));
			player_number = 0u;
			do
			{
				if (player_vars->state == 3u)
				{
					saved_player_number = player_number;
					player = player_records[(int8_t)((uint8_t)((uint32_t)player_number << 1)) / 2];
					countdown_address = PLAYER_COUNTERS(PLAYER(player)->countdown);
					countdown_address->seconds = 0u;
					countdown_address->frames = 0u;
					BYTE_VARIABLE(PLAYER(player)->credit_given)->value = 0u;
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
			return countdown_address;
		}
		ram.continue_seconds = seconds;
		ram.continue_frames = 0u;
	}
	if (((ELEMENT(ram.player_controls, 2) | ELEMENT(ram.player_controls, 6) | ELEMENT(ram.player_controls, 10) | ELEMENT(ram.player_controls, 14)) & BUTTON_ATTACK) == 0u)
	{
		if (ram.continue_seconds != ram.continue_seconds_heard)
		{
			command = 0x501u;
			queue_sound_always(command);
		}
		ram.continue_seconds_heard = ram.continue_seconds;
		return countdown_address;
	}
	countdown_address = PLAYER_COUNTERS(PLAYER(player)->countdown);
	seconds = bcd_add8(0x99u, ram.continue_seconds);
	if (seconds == 0x99u)
	{
		player_vars = PLAYER_VALUES(ADDRESS(&ram.player_variables));
		player_number = 0u;
		do
		{
			if (player_vars->state == 3u)
			{
				saved_player_number = player_number;
				player = player_records[(int8_t)((uint8_t)((uint32_t)player_number << 1)) / 2];
				countdown_address = PLAYER_COUNTERS(PLAYER(player)->countdown);
				countdown_address->seconds = 0u;
				countdown_address->frames = 0u;
				BYTE_VARIABLE(PLAYER(player)->credit_given)->value = 0u;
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
		return countdown_address;
	}
	ram.continue_frames = 0u;
	ram.continue_seconds = seconds;
	countdown_address->seconds = seconds;
	player_vars = PLAYER_VALUES(ADDRESS(&ram.player_variables));
	player_number = 0u;
	do
	{
		if (player_vars->state == 3u)
		{
			saved_player_number = player_number;
			countdown_address = PLAYER_COUNTERS(PLAYER(player_records[(int8_t)((uint8_t)((uint32_t)player_number << 1)) / 2])->countdown);
			seconds = ram.continue_seconds;
			if (seconds <= countdown_address->seconds)
			{
				countdown_address->seconds = seconds;
				countdown_address->frames = 0u;
			}
			player_number = saved_player_number;
		}
		player_vars = AFTER(player_vars, 1);
		player_number++;
	} while (player_number != 4u);
	if (ram.continue_seconds != ram.continue_seconds_heard)
	{
		command = 0x501u;
		queue_sound_always(command);
	}
	ram.continue_seconds_heard = ram.continue_seconds;
	return countdown_address;
}
