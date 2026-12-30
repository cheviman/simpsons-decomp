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
	switch (ram.mode_phase & 0x7F)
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
	clear_tile_layers();
	reset_for_play();
	clear_objects();
	ram.palette_request_kind = PALETTE_REQUEST_SETS;
	palette_request((8 << 8) | 128);
	ram.random_state = 0;
	ram.frame_count = 0;
	memset(ram.demo_variables, 0, sizeof(ram.demo_variables));
	const struct demo *demo = DEMO(demos[ram.demo_number]);
	ram.players_playing = demo->players;
	ram.demo_frames = demo->frames;
	const uint16_t *first_inputs = DATA_LIST(uint16_t, demos[ram.demo_number] + 4);
	ram.game_step = demo->step;
	ram.step_phase = 0;
	ram.step_subphase = 0;
	ram.step_countdown = 0;
	struct demo_playback *playback = DEMO_PLAYBACK_NUMBER(1);
	ram.demo_player_bits = ram.players_playing;
	for (ram.demo_player = 0; ram.demo_player != 4; ram.demo_player++)
	{
		const struct player *player_record = player_records[ram.demo_player];

		player_state_of(player_record)->value = 0;
		player_object_kind_of(player_record)->value = ram.demo_player;
		playback->input = *first_inputs;
		first_inputs++;
		playback->frames = DATA_OF(DEMO_DATA, struct demo_input, playback->input)->frames;
		playback->controls = DATA_OF(DEMO_DATA, struct demo_input, playback->input)->controls;
		player_lives_of(player_record)->value = 0;
		if (ram.demo_player_bits & 1)
		{
			player_lives_of(player_record)->value = 2;
			player_state_of(player_record)->value = 2;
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
	if (ram.step_phase == 2)
	{
		ram.window_bank = GAUGES_DATA;
		game_over_draw();
		ram.palette_request_kind = PALETTE_REQUEST_EFFECT;
		palette_request(11);
	}
	if (--ram.demo_frames == 0)
	{
		if (++ram.demo_number >= 3)
			ram.demo_number = 0;
		reset_for_play();
		ram.mode_step++;
		ram.mode_phase = ATTRACT_TITLE_CLEAR;
		ram.game_step = 0;
		ram.step_phase = 0;
		ram.step_subphase = 0;
		ram.step_countdown = 0;
		return;
	}
	struct demo_playback *playback = DEMO_PLAYBACK_NUMBER(1);
	ram.demo_player_bits = ram.players_playing;
	for (ram.demo_player = 0; ram.demo_player != 4; ram.demo_player++)
	{
		player_object_kind_of(player_records[ram.demo_player])->value = ram.demo_player;
		playback->controls = DATA_OF(DEMO_DATA, struct demo_input, playback->input)->controls;
		if (--playback->frames == 0)
		{
			playback->input += 2;
			playback->controls = DATA_OF(DEMO_DATA, struct demo_input, playback->input)->controls;
			playback->controls_inverted = ~playback->controls;
			playback->frames = DATA_OF(DEMO_DATA, struct demo_input, playback->input)->frames;
		}
		playback = AFTER(playback, 1);
		ram.demo_player_bits >>= 1;
	}
	ram.marge_demo_controls = ~ram.marge_demo_controls;
	update_controls(PLAYER_INPUT_NUMBER(0), ram.marge_demo_controls);
	ram.homer_demo_controls = ~ram.homer_demo_controls;
	update_controls(PLAYER_INPUT_NUMBER(1), ram.homer_demo_controls);
	ram.bart_demo_controls = ~ram.bart_demo_controls;
	update_controls(PLAYER_INPUT_NUMBER(2), ram.bart_demo_controls);
	ram.lisa_demo_controls = ~ram.lisa_demo_controls;
	update_controls(PLAYER_INPUT_NUMBER(3), ram.lisa_demo_controls);
	game_mode_frame();
	ram.in_attract = true;
}
