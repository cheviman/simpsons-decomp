/**
 *    Name:        attract/demo.c
 *    Description: the attract's demo: the recorded inputs played through the game
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* The attract's demo step: its start, then its frames, by mode_phase */
void attract_demo(void)
{
	switch (ram.mode_phase & 0x7Fu)
	{
	case DEMO_START:
		demo_start();
		return;
	case DEMO_PLAY:
		demo_play();
		return;
	}
}

/* Starts the attract's demo: clears the screen, the objects and the game's variables, then from the
   demo's record sets the players who play, its frames, the step it plays and each player's recorded
   inputs */
void demo_start(void)
{
	const struct player *player_record = NULL;
	const uint16_t *first_inputs = NULL;
	const struct demo *demo = NULL;
	struct demo_playback *playback = NULL;

	clear_tile_layers();
	reset_for_play();
	clear_objects();
	ram.palette_request_kind = PALETTE_REQUEST_SETS;
	palette_request(0x880u);
	ram.random_state = 0;
	ram.frame_count = 0u;
	fill_bytes(ADDRESS(&ram.demo_frames), 0u, 0x100u);
	demo = DEMO(demos[ram.demo_number]);
	ram.players_playing = demo->players;
	ram.demo_frames = demo->frames;
	first_inputs = DATA_LIST(uint16_t, demos[ram.demo_number] + 4u);
	ram.game_step = demo->step;
	ram.step_phase = 0u;
	ram.step_subphase = 0u;
	ram.step_countdown = 0u;
	ram.window_bank = DEMO_DATA;
	playback = DEMO_PLAYBACK(ADDRESS(&ram.demo_frames) + 0x10u);
	ram.demo_player_bits = ram.players_playing;
	for (ram.demo_player = 0u; ram.demo_player != 4u; ram.demo_player++)
	{
		player_record = player_records[ram.demo_player];
		BYTE_VARIABLE(player_record->state)->value = 0u;
		BYTE_VARIABLE(player_record->object_kind)->value = ram.demo_player;
		playback->input = *first_inputs;
		first_inputs++;
		playback->frames = DATA_OF(DEMO_DATA, struct demo_input, playback->input)->frames;
		playback->controls = DATA_OF(DEMO_DATA, struct demo_input, playback->input)->controls;
		BYTE_VARIABLE(player_record->lives)->value = 0u;
		if ((ram.demo_player_bits & 1u) != 0u)
		{
			BYTE_VARIABLE(player_record->lives)->value = 2u;
			BYTE_VARIABLE(player_record->state)->value = 2u;
		}
		playback = AFTER(playback, 1);
		ram.demo_player_bits >>= 1;
	}
	ram.mode_phase++;
}

/* A frame of the attract's demo: the recorded inputs become the players' controls and the game's frame
   runs; GAME OVER is shown over it once its stage starts, and when demo_frames runs out the next demo is
   chosen and the attract moves on */
void demo_play(void)
{
	struct demo_playback *playback = NULL;

	if (ram.step_phase == 2u)
	{
		ram.window_bank = GAUGES_DATA;
		game_over_draw();
		ram.palette_request_kind = PALETTE_REQUEST_EFFECT;
		palette_request(0xBu);
	}
	if (--ram.demo_frames == 0u)
	{
		if (++ram.demo_number >= 3u)
			ram.demo_number = 0u;
		reset_for_play();
		ram.mode_step++;
		ram.mode_phase = ATTRACT_TITLE_CLEAR;
		ram.game_step = 0u;
		ram.step_phase = 0u;
		ram.step_subphase = 0u;
		ram.step_countdown = 0u;
		return;
	}
	ram.window_bank = DEMO_DATA;
	playback = DEMO_PLAYBACK(ADDRESS(&ram.demo_frames) + 0x10u);
	ram.demo_player_bits = ram.players_playing;
	for (ram.demo_player = 0u; ram.demo_player != 4u; ram.demo_player++)
	{
		BYTE_VARIABLE(player_records[ram.demo_player]->object_kind)->value = ram.demo_player;
		playback->controls = DATA_OF(DEMO_DATA, struct demo_input, playback->input)->controls;
		if (--playback->frames == 0u)
		{
			playback->input += 2u;
			playback->controls = DATA_OF(DEMO_DATA, struct demo_input, playback->input)->controls;
			playback->controls_inverted = ~playback->controls;
			playback->frames = DATA_OF(DEMO_DATA, struct demo_input, playback->input)->frames;
		}
		playback = AFTER(playback, 1);
		ram.demo_player_bits >>= 1;
	}
	ram.marge_demo_controls = ~ram.marge_demo_controls;
	update_controls(PLAYER_INPUT(ADDRESS(&ram.player_controls)), ram.marge_demo_controls);
	ram.homer_demo_controls = ~ram.homer_demo_controls;
	update_controls(AFTER(PLAYER_INPUT(ADDRESS(&ram.player_controls)), 1), ram.homer_demo_controls);
	ram.bart_demo_controls = ~ram.bart_demo_controls;
	update_controls(AFTER(PLAYER_INPUT(ADDRESS(&ram.player_controls)), 2), ram.bart_demo_controls);
	ram.lisa_demo_controls = ~ram.lisa_demo_controls;
	update_controls(AFTER(PLAYER_INPUT(ADDRESS(&ram.player_controls)), 3), ram.lisa_demo_controls);
	game_mode_frame();
	ram.in_attract = 1u;
}
