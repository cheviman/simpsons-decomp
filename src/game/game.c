/**
 *    Name:        game/game.c
 *    Description: the game mode's frame and its first phase
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* The game mode's frame: the random number, the gauges shown, the players counted, the game's phase by
   mode_phase, the points of the beaten enemies; in_attract cleared */
void game_mode_frame(void)
{
	next_random();
	ram.gauges_shown = true;
	ram.window_bank = GAUGES_DATA;
	gauges_count_delays();
	count_players_in_game();
	switch (ram.mode_phase & 0x7F)
	{
	case GAME_START_PHASE:
		game_start_phase();
		break;
	case GAME_RUN_STEP:
		game_run_step();
		break;
	case GAME_CONTINUE_PHASE:
		game_continue_phase();
		break;
	case GAME_OVER_PHASE:
		game_over_phase();
		break;
	case NAME_ENTRY_PHASE:
		name_entry_phase();
		break;
	}
	award_enemy_points();
	ram.in_attract = false;
}

/* The game's first phase, by game_step: the screen cleared, then the palettes */
void game_start_phase(void)
{
	ram.gauges_shown = false;
	switch (ram.game_step & 0x7F)
	{
	case GAME_START_CLEAR:
		game_start_clear();
		return;
	case GAME_START_PALETTES:
		game_start_palettes();
		return;
	}
}

/* Clears the sprites, the scores and the sound and queues the tile layers' clear as a game starts */
void game_start_clear(void)
{
	if (ram.layer_clear_pending)
		return;
	scroll_layer_a_by_lines(false);
	queue_job(0, 0);
	clear_sprites();
	reset_for_game();
	queue_sound_always(SOUND_STOP);
	ram.game_step++;
}

/* Once the layers are clear, sets the background colour and the palettes and moves the game on to its
   steps, from the portraits */
void game_start_palettes(void)
{
	if (ram.layer_clear_pending)
		return;
	ram.palette_request_kind = PALETTE_REQUEST_BACKGROUND_COLOUR;
	palette_request(0);
	ram.palette_request_kind = PALETTE_REQUEST_SETS;
	palette_request(0xF << 8);
	ram.mode_phase++;
	ram.game_step = STEP_PORTRAITS;
	ram.step_phase = 0;
	ram.step_subphase = 0;
	ram.step_countdown = 0;
}

/* Runs the game's step, by game_step: the portraits, the stories, the stages, the bonus stages and the
   ending */
void game_run_step(void)
{
	switch (ram.game_step & 0x7F)
	{
	case STEP_PORTRAITS:
		step_portraits();
		return;
	case STEP_STORY_1:
		step_story_1();
		return;
	case STEP_STAGE_1:
		step_stage_1();
		return;
	case STEP_BONUS_1:
		step_bonus_1();
		return;
	case STEP_STAGE_2:
		step_stage_2();
		return;
	case STEP_STORY_2:
		step_story_2();
		return;
	case STEP_STAGE_3_FOREST:
		step_stage_3_forest();
		return;
	case STEP_STAGE_3_CEMETERY:
		step_stage_3_cemetery();
		return;
	case STEP_STAGE_4:
		step_stage_4();
		return;
	case STEP_STAGE_5:
		step_stage_5();
		return;
	case STEP_STORY_3:
		step_story_3();
		return;
	case STEP_STAGE_6:
		step_stage_6();
		return;
	case STEP_BONUS_2:
		step_bonus_2();
		return;
	case STEP_STAGE_7:
		step_stage_7();
		return;
	case STEP_STORY_4:
		step_story_4();
		return;
	case STEP_STAGE_8:
		step_stage_8();
		return;
	case STEP_ENDING:
		step_ending();
		return;
	}
	unreachable();
}

/* Puts the steps of the game's mode back to the first. */
void game_mode_start_over(void)
{
	ram.mode_phase = 0;
	ram.game_step = 0;
	ram.step_phase = 0;
	ram.step_subphase = 0;
	ram.step_countdown = 0;
}

/* The game's end: back to the attract, or a new game from the first story for the players who joined
   meanwhile */
void end_game(void)
{
	ram.mode_step = ATTRACT_OPENING_SCENE;
	game_mode_start_over();
	ram.players_going_on = 0;
	struct byte_variable *status = BYTE_VARIABLE(ADDRESS(&ram.marge_play_status));
	struct player_values *values = PLAYER_VALUES_NUMBER(0);
	for (uint8_t players_left = 4; players_left != 0; players_left--)
	{
		if (status->value == PLAY_STATUS_PLAYING)
		{
			values->kept_life = 40;
			ram.players_going_on++;
		}
		status = AFTER(status, 1);
		values = AFTER(values, 1);
	}
	if (ram.players_going_on != 0)
	{
		reset_for_game();
		ram.palette_request_kind = PALETTE_REQUEST_SETS;
		palette_request(0xF00);
		ram.game_mode = MODE_GAME;
		ram.mode_phase = GAME_RUN_STEP;
		ram.game_step = 1;
		return;
	}
	reset_for_play();
	ram.game_mode = MODE_ATTRACT;
	ram.marge_state = 0;
	ram.homer_state = 0;
	ram.bart_state = 0;
	ram.lisa_state = 0;
}
