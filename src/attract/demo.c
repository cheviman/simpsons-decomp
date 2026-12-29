/**
 *    Name:        attract/demo.c
 *    Description: the attract's demo: the recorded inputs played through the game
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* The attract's demo step: its start, then its frames, by mode_phase */
void attract_demo(uint16_t controls_port)
{
	switch ((int8_t)(uint8_t)((uint32_t)ram.mode_phase << 1))
	{
	case 0:
		demo_start();
		return;
	case 2:
		demo_play(controls_port);
		return;
	}
}

/* Starts the attract's demo: clears the screen, the objects and the game's variables, then from the
   demo's record sets the players who play, its frames, the step it plays and each player's recorded
   inputs */
void demo_start(void)
{
	uint16_t clear_from = 0, clear_to = 0, count = 0, demo_cursor = 0, ignored16 = 0, inputs = 0, player = 0, record = 0, request = 0, u = 0;
	struct demo_playback *playback = NULL;
	uint8_t saved_player_low = 0, saved_player_high = 0;
	uint8_t frames_2 = 0;
	uint16_t demo_record = 0, frames_at = 0, frames = 0, step_at = 0, inputs_at = 0;
	struct byte_variable *state = NULL, *object_kind = NULL, *lives = NULL, *lives_2 = NULL, *state_2 = NULL;

	clear_tile_layers();
	reset_for_play();
	clear_objects(&ignored16, &u);
	ram.palette_request_kind = 1u;
	request = 0x880u;
	palette_request(u, request);
	ACROSS16(ram.random_number, 0) = 0u;
	ram.frame_count = 0u;
	clear_from = ADDRESS(&ram.demo_frames);
	clear_to = 0x5801u;
	ram.demo_frames &= 0xFFu;
	count = 0xFFu;
	while (count != 0u)
	{
		mem_write8(clear_to, mem_read8(clear_from));
		clear_from++;
		clear_to++;
		count--;
	}
	demo_record = demos[(int8_t)((uint8_t)((uint32_t)ram.demo_number << 1)) / 2];
	ram.players_playing = DEMO(demo_record)->players;
	frames_at = demo_record + 1u;
	frames = DEMO(frames_at - 0x1u)->frames;
	ram.demo_frames = frames;
	step_at = frames_at + 2u;
	demo_cursor = step_at + 1u;
	ram.game_step = DEMO(step_at - 0x3u)->step;
	ram.step_phase = 0u;
	ram.step_subphase = 0u;
	ram.step_countdown = 0u;
	ram.window_bank = 0x2Cu;
	set_lines(ram.window_bank);
	playback = DEMO_PLAYBACK(0x5810u);
	ram.demo_player = 0u;
	ram.demo_player_bits = ram.players_playing;
	do
	{
		player = player_records[(int8_t)((uint8_t)((uint32_t)ram.demo_player << 1)) / 2];
		state = BYTE_VARIABLE(PLAYER(player)->state);
		state->value = 0u;
		saved_player_high = player >> 8;
		saved_player_low = (uint8_t)player;
		object_kind = BYTE_VARIABLE(PLAYER(player)->object_kind);
		object_kind->value = ram.demo_player;
		inputs_at = demo_cursor;
		demo_cursor = inputs_at + 2u;
		inputs = mem_read16(inputs_at);
		playback->input = inputs;
		frames_2 = DEMO_INPUT(inputs)->frames;
		playback->frames = frames_2;
		playback->controls = DEMO_INPUT(inputs)->controls;
		record = ((uint32_t)saved_player_high << 8) | saved_player_low;
		lives = BYTE_VARIABLE(PLAYER(record)->lives);
		lives->value = 0u;
		if ((ram.demo_player_bits & 1u) != 0u)
		{
			lives_2 = BYTE_VARIABLE(PLAYER(record)->lives);
			lives_2->value = 2u;
			state_2 = BYTE_VARIABLE(PLAYER(record)->state);
			state_2->value = 2u;
		}
		playback = AFTER(playback, 1);
		ram.demo_player_bits = ram.demo_player_bits >> 1;
		ram.demo_player++;
	} while (ram.demo_player != 4u);
	ram.mode_phase++;
}

/* A frame of the attract's demo: the recorded inputs become the players' controls and the game's frame
   runs; GAME OVER is shown over it once its stage starts, and when demo_frames runs out the next demo is
   chosen and the attract moves on */
void demo_play(uint16_t palette_job)
{
	uint8_t controls = 0;
	uint16_t controls_2 = 0, input_step = 0, port = 0, request = 0;
	struct demo_playback *playback = NULL;
	uint8_t step_frames_left = 0, frames = 0;
	uint16_t demo_frames_left = 0;
	struct byte_variable *object_kind = NULL;

	if (ram.step_phase == 2u)
	{
		ram.window_bank = 0x20u;
		set_lines(ram.window_bank);
		game_over_draw();
		ram.palette_request_kind = 2u;
		request = 0xBu;
		palette_request(palette_job, request);
	}
	demo_frames_left = ram.demo_frames;
	ram.demo_frames = demo_frames_left - 1u;
	if (demo_frames_left == 1u)
	{
		ram.demo_number++;
		if (ram.demo_number >= 3u)
			ram.demo_number = 0u;
		reset_for_play();
		ram.mode_step++;
		ram.mode_phase = 0u;
		ram.game_step = 0u;
		ram.step_phase = 0u;
		ram.step_subphase = 0u;
		ram.step_countdown = 0u;
		return;
	}
	ram.window_bank = 0x2Cu;
	set_lines(ram.window_bank);
	playback = DEMO_PLAYBACK(0x5810u);
	ram.demo_player = 0u;
	ram.demo_player_bits = ram.players_playing;
	do
	{
		object_kind = BYTE_VARIABLE(PLAYER(player_records[(int8_t)((uint8_t)((uint32_t)ram.demo_player << 1)) / 2])->object_kind);
		object_kind->value = ram.demo_player;
		input_step = playback->input;
		playback->controls = DEMO_INPUT(input_step)->controls;
		step_frames_left = playback->frames;
		playback->frames = step_frames_left - 1u;
		if (step_frames_left == 1u)
		{
			input_step += 2u;
			controls = DEMO_INPUT(input_step)->controls;
			playback->controls = controls;
			playback->controls_inverted = ~controls;
			frames = DEMO_INPUT(input_step)->frames;
			playback->frames = frames;
			playback->input = input_step;
		}
		playback = AFTER(playback, 1);
		ram.demo_player_bits = ram.demo_player_bits >> 1;
		ram.demo_player++;
	} while (ram.demo_player != 4u);
	ram.marge_demo_controls = ~ram.marge_demo_controls;
	port = ADDRESS(&ram.marge_demo_controls);
	controls_2 = ADDRESS(&ram.player_controls);
	update_controls(PLAYER_INPUT(controls_2), port);
	ram.homer_demo_controls = ~ram.homer_demo_controls;
	port = ADDRESS(&ram.homer_demo_controls);
	controls_2 = ADDRESS(&ram.player_controls) + 0x4u;
	update_controls(PLAYER_INPUT(controls_2), port);
	ram.bart_demo_controls = ~ram.bart_demo_controls;
	port = ADDRESS(&ram.bart_demo_controls);
	controls_2 = ADDRESS(&ram.player_controls) + 0x8u;
	update_controls(PLAYER_INPUT(controls_2), port);
	ram.lisa_demo_controls = ~ram.lisa_demo_controls;
	port = ADDRESS(&ram.lisa_demo_controls);
	controls_2 = ADDRESS(&ram.player_controls) + 0xCu;
	update_controls(PLAYER_INPUT(controls_2), port);
	game_mode_frame(port);
	ram.in_attract = 1u;
}
