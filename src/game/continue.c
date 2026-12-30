/**
 *    Name:        game/continue.c
 *    Description: the continue
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* The game's continue phase: the objects frozen, the players' handling and the continue screen */
void game_continue_phase(void)
{
	ram.objects_frozen = 1u;
	update_players();
	game_phase_check();
}

/* By mode_phase: while the stages play, the check that someone still plays; in the continue phase, the
   continue screen */
void game_phase_check(void)
{
	switch (ram.mode_phase & 0x7Fu)
	{
	case GAME_START_PHASE:
	case GAME_OVER_PHASE:
	case NAME_ENTRY_PHASE:
		game_phase_check_none();
		return;
	case GAME_RUN_STEP:
		check_players_out();
		return;
	case GAME_CONTINUE_PHASE:
		continue_screen();
		return;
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
	if (ram.marge_play_status == PLAY_STATUS_PLAYING || ram.homer_play_status == PLAY_STATUS_PLAYING || ram.bart_play_status == PLAY_STATUS_PLAYING || ram.lisa_play_status == PLAY_STATUS_PLAYING)
		return;
	queue_sound_always(SOUND_STOP);
	queue_sound_always(SONG_CONTINUE);
	if (ram.hurry_up_out != 0u)
	{
		ram.hurry_up_out = 0u;
		OBJECT(ram.hurry_up_object)->flags = OBJECT_FREE;
	}
	ram.hurry_up_frames = 0u;
	ram.objects_frozen = 1u;
	ram.mode_phase = GAME_CONTINUE_PHASE;
}

/* A frame of the continue screen: CONTINUE and its count, a second each 60 frames or each press; a
   player who joins resumes the game and its music; at 0 the waiting players are out and the game over
   phase starts */
void continue_screen(void)
{
	const struct player *player_record = NULL;
	struct player_counters *countdown_address = NULL;
	uint8_t player_number = 0, seconds = 0;
	struct player_values *player_vars = NULL;

	if (ram.marge_play_status == PLAY_STATUS_PLAYING || ram.homer_play_status == PLAY_STATUS_PLAYING || ram.bart_play_status == PLAY_STATUS_PLAYING || ram.lisa_play_status == PLAY_STATUS_PLAYING)
	{
		ram.window_bank = GAUGES_DATA;
		continue_end();
		resume_stage_music();
		ram.mode_phase = GAME_RUN_STEP;
		ram.objects_frozen = 0u;
		clear_text_layer();
		return;
	}
	ram.window_bank = GAUGES_DATA;
	continue_draw();
	player_record = player_records[ram.continue_player];
	if (++ram.continue_frames == 0x3Cu)
	{
		seconds = bcd_add8(0x99u, ram.continue_seconds);
		if (seconds == 0x99u)
		{
			player_vars = PLAYER_VALUES(ADDRESS(&ram.player_variables));
			for (player_number = 0u; player_number < 4u; player_number++)
			{
				if (player_vars->state == PLAYER_CONTINUE_COUNTDOWN)
				{
					player_record = player_records[player_number];
					countdown_address = PLAYER_COUNTERS(player_record->countdown);
					countdown_address->seconds = 0u;
					countdown_address->frames = 0u;
					BYTE_VARIABLE(player_record->credit_given)->value = 0u;
					player_vars->state = PLAYER_GAME_OVER;
				}
				player_vars = AFTER(player_vars, 1);
			}
			queue_sound_always(SOUND_STOP);
			queue_sound_always(SOUND_CONTINUE_OVER);
			queue_sound_always(SONG_GAME_OVER);
			ram.continue_seconds = 0u;
			ram.continue_player = 0u;
			ram.mode_phase = GAME_OVER_PHASE;
			ram.game_step = 0u;
			return;
		}
		ram.continue_seconds = seconds;
		ram.continue_frames = 0u;
	}
	if (((ELEMENT(ram.player_controls, 2) | ELEMENT(ram.player_controls, 6) | ELEMENT(ram.player_controls, 10) | ELEMENT(ram.player_controls, 14)) & BUTTON_ATTACK) == 0u)
	{
		if (ram.continue_seconds != ram.continue_seconds_heard)
			queue_sound_always(SOUND_CONTINUE_COUNT);
		ram.continue_seconds_heard = ram.continue_seconds;
		return;
	}
	countdown_address = PLAYER_COUNTERS(player_record->countdown);
	seconds = bcd_add8(0x99u, ram.continue_seconds);
	if (seconds == 0x99u)
	{
		player_vars = PLAYER_VALUES(ADDRESS(&ram.player_variables));
		for (player_number = 0u; player_number < 4u; player_number++)
		{
			if (player_vars->state == PLAYER_CONTINUE_COUNTDOWN)
			{
				player_record = player_records[player_number];
				countdown_address = PLAYER_COUNTERS(player_record->countdown);
				countdown_address->seconds = 0u;
				countdown_address->frames = 0u;
				BYTE_VARIABLE(player_record->credit_given)->value = 0u;
				player_vars->state = PLAYER_GAME_OVER;
			}
			player_vars = AFTER(player_vars, 1);
		}
		queue_sound_always(SOUND_STOP);
		queue_sound_always(SOUND_CONTINUE_OVER);
		queue_sound_always(SONG_GAME_OVER);
		ram.continue_seconds = 0u;
		ram.continue_player = 0u;
		ram.mode_phase = GAME_OVER_PHASE;
		ram.game_step = 0u;
		return;
	}
	ram.continue_frames = 0u;
	ram.continue_seconds = seconds;
	countdown_address->seconds = seconds;
	player_vars = PLAYER_VALUES(ADDRESS(&ram.player_variables));
	for (player_number = 0u; player_number < 4u; player_number++)
	{
		if (player_vars->state == PLAYER_CONTINUE_COUNTDOWN)
		{
			countdown_address = PLAYER_COUNTERS(player_records[player_number]->countdown);
			seconds = ram.continue_seconds;
			if (seconds <= countdown_address->seconds)
			{
				countdown_address->seconds = seconds;
				countdown_address->frames = 0u;
			}
		}
		player_vars = AFTER(player_vars, 1);
	}
	if (ram.continue_seconds != ram.continue_seconds_heard)
		queue_sound_always(SOUND_CONTINUE_COUNT);
	ram.continue_seconds_heard = ram.continue_seconds;
}
