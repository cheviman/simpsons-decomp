/**
 *    Name:        attract/demo.c
 *    Description: the attract's demo: the recorded inputs played through the game
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-11-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* The attract's demo step: its start, then its frames, by mode_phase */
void attract_demo_4p(uint16_t controls_port)
{
	for (;;)
	{
		switch ((int8_t)(uint8_t)((uint32_t)mode_phase << 1))
		{
		case 0:
			demo_start_4p();
			return;
		case 2:
			demo_play_4p(controls_port);
			return;
		case 4:
			high_scores_start(controls_port);
			return;
		case 6:
			high_scores_draw_background();
			return;
		case 8:
			high_scores_show_4p(controls_port);
			return;
		case 10:
			high_scores_close(controls_port);
			return;
		case 12:
			warning_skip(controls_port);
			return;
		case 14:
			warning_first_page();
			return;
		case 16:
			warning_second_page();
			return;
		case 18:
			warning_end(controls_port);
			return;
		case 20:
			coin_title_start();
			return;
		case 22:
			coin_title_draw_4p();
			return;
		case 24:
			break;
		case -28:
			attract_opening_scene_4p(controls_port);
			return;
		case -26:
			continue;
		case -24:
			attract_title_4p(controls_port);
			return;
		case -22:
			attract_high_scores_4p(controls_port);
			return;
		case -20:
			attract_warning_4p(controls_port);
			return;
		case -18:
			attract_coin_title_4p(controls_port);
			return;
		case -16:
			attract_clear_screen();
			return;
		case -14:
			attract_wait_clear();
			return;
		case -12:
			attract_opening_run(controls_port);
			return;
		case -10:
			attract_next_scene_4p();
			return;
		case -8:
			attract_title_clear_4p();
			return;
		case -6:
			attract_title_wait(controls_port);
			return;
		case -4:
			title_show_notices();
			return;
		case -2:
			title_end();
			return;
		}
		break;
	}
	coin_title_blink_4p();
}

/* The attract's demo step: its start, then its frames, by mode_phase */
void attract_demo_2p(uint16_t controls_port, uint8_t d)
{
	for (;;)
	{
		switch ((int8_t)(uint8_t)((uint32_t)mode_phase << 1))
		{
		case 0:
			demo_start_2p();
			return;
		case 2:
			demo_play_2p(controls_port);
			return;
		case 4:
			high_scores_start(controls_port);
			return;
		case 6:
			high_scores_draw_background();
			return;
		case 8:
			high_scores_show_2p(controls_port, d);
			return;
		case 10:
			high_scores_close(controls_port);
			return;
		case 12:
			warning_skip(controls_port);
			return;
		case 14:
			warning_first_page();
			return;
		case 16:
			warning_second_page();
			return;
		case 18:
			warning_end(controls_port);
			return;
		case 20:
			coin_title_try_start();
			return;
		case 22:
			coin_title_draw_2p();
			return;
		case 24:
			break;
		case -28:
			attract_opening_scene_2p(controls_port, d);
			return;
		case -26:
			continue;
		case -24:
			attract_title_2p(controls_port, d);
			return;
		case -22:
			attract_high_scores_2p(controls_port, d);
			return;
		case -20:
			attract_warning_2p(controls_port, d);
			return;
		case -18:
			attract_coin_title_2p(controls_port, d);
			return;
		case -16:
			attract_clear_screen();
			return;
		case -14:
			attract_wait_clear();
			return;
		case -12:
			attract_opening_run(controls_port);
			return;
		case -10:
			attract_next_scene_4p();
			return;
		case -8:
			attract_title_clear_4p();
			return;
		case -6:
			attract_title_wait(controls_port);
			return;
		case -4:
			title_show_notices();
			return;
		case -2:
			title_end();
			return;
		}
		break;
	}
	coin_title_blink_2p();
}

/* The attract's demo step: its start, then its frames, by mode_phase */
void attract_demo_2pj(uint16_t controls_port, uint8_t d)
{
	for (;;)
	{
		switch ((int8_t)(uint8_t)((uint32_t)mode_phase << 1))
		{
		case 0:
			demo_start_2pj();
			return;
		case 2:
			demo_play_2pj(controls_port);
			return;
		case 4:
			high_scores_start(controls_port);
			return;
		case 6:
			high_scores_draw_background();
			return;
		case 8:
			high_scores_show_2p(controls_port, d);
			return;
		case 10:
			high_scores_close(controls_port);
			return;
		case 12:
			warning_start(controls_port);
			return;
		case 14:
			warning_first_page();
			return;
		case 16:
			warning_second_page();
			return;
		case 18:
			warning_end(controls_port);
			return;
		case 20:
			coin_title_try_start();
			return;
		case 22:
			coin_title_draw_2pj();
			return;
		case 24:
			break;
		case -34:
			attract_opening_scene_2pj(controls_port, d);
			return;
		case -32:
		case -30:
		case -28:
		case -26:
			continue;
		case -24:
			attract_title_2pj(controls_port, d);
			return;
		case -22:
			attract_high_scores_2pj(controls_port, d);
			return;
		case -20:
			attract_warning_2pj(controls_port, d);
			return;
		case -18:
			attract_coin_title_2pj(controls_port, d);
			return;
		case -16:
			attract_clear_screen();
			return;
		case -14:
			attract_wait_clear();
			return;
		case -12:
			attract_opening_run(controls_port);
			return;
		case -10:
			attract_next_scene_2pj();
			return;
		case -8:
			attract_title_clear_2pj();
			return;
		case -6:
			attract_title_wait(controls_port);
			return;
		case -4:
			title_show_notices();
			return;
		case -2:
			title_end();
			return;
		}
		break;
	}
	coin_title_blink_2p();
}

/* Starts the attract's demo: clears the screen, the objects and the game's variables, then from the
   demo's record sets the players who play, its frames, the step it plays and each player's recorded
   inputs */
void demo_start_4p(void)
{
	uint16_t clear_from = 0, clear_to = 0, count = 0, demo_cursor = 0, ignored16 = 0, inputs = 0, playback = 0, player = 0, record = 0, request = 0, u = 0;
	uint8_t saved_player_low = 0, saved_player_high = 0;
	uint8_t frames_2 = 0;
	uint16_t demo_record = 0, frames_at = 0, frames = 0, step_at = 0, state = 0, object_kind = 0, inputs_at = 0, lives = 0, lives_2 = 0, state_2 = 0;

	clear_tile_layers_4p();
	reset_for_play();
	clear_objects(&ignored16, &u);
	palette_request_kind = 1u;
	request = 0x880u;
	palette_request_4p(u, request);
	AT16(random_number, -1) = 0u;
	frame_count = 0u;
	clear_from = demo_frames_ADDRESS;
	clear_to = 0x5801u;
	demo_frames &= 0xFFu;
	count = 0xFFu;
	while (count != 0u)
	{
		mem_write8(clear_to, mem_read8(clear_from));
		clear_from++;
		clear_to++;
		count--;
	}
	demo_record = demos[(int8_t)((uint8_t)((uint32_t)demo_number << 1)) / 2];
	players_playing = DEMO_4p(demo_record)->players;
	frames_at = demo_record + 1u;
	frames = DEMO_4p(frames_at - 0x1u)->frames;
	demo_frames = frames;
	step_at = frames_at + 2u;
	demo_cursor = step_at + 1u;
	game_step = DEMO_4p(step_at - 0x3u)->step;
	step_phase = 0u;
	step_subphase = 0u;
	step_countdown = 0u;
	window_bank = 0x2Cu;
	set_lines(window_bank);
	playback = 0x5810u;
	demo_player = 0u;
	demo_player_bits = players_playing;
	do
	{
		player = player_records[(int8_t)((uint8_t)((uint32_t)demo_player << 1)) / 2];
		state = PLAYER_4p(player)->state;
		BYTE_VARIABLE(state)->value = 0u;
		saved_player_high = player >> 8;
		saved_player_low = (uint8_t)player;
		object_kind = PLAYER_4p(player)->object_kind;
		BYTE_VARIABLE(object_kind)->value = demo_player;
		inputs_at = demo_cursor;
		demo_cursor = inputs_at + 2u;
		inputs = mem_read16(inputs_at);
		DEMO_PLAYBACK(playback)->input = inputs;
		frames_2 = DEMO_INPUT(inputs)->frames;
		DEMO_PLAYBACK(playback)->frames = frames_2;
		DEMO_PLAYBACK(playback)->controls = DEMO_INPUT(inputs)->controls;
		record = ((uint32_t)saved_player_high << 8) | saved_player_low;
		lives = PLAYER_4p(record)->lives;
		BYTE_VARIABLE(lives)->value = 0u;
		if ((demo_player_bits & 1u) != 0u)
		{
			lives_2 = PLAYER_4p(record)->lives;
			BYTE_VARIABLE(lives_2)->value = 2u;
			state_2 = PLAYER_4p(record)->state;
			BYTE_VARIABLE(state_2)->value = 2u;
		}
		playback += 0x10u;
		demo_player_bits = demo_player_bits >> 1;
		demo_player++;
	} while (demo_player != 4u);
	mode_phase++;
}

/* Starts the attract's demo: clears the screen, the objects and the game's variables, then from the
   demo's record sets the players who play, its frames, the step it plays and each player's recorded
   inputs */
void demo_start_2p(void)
{
	uint16_t demo_cursor = 0, ignored16 = 0, inputs = 0, playback = 0, player = 0, record = 0, request = 0, u = 0;
	uint8_t saved_player_low = 0, saved_player_high = 0;
	uint8_t frames_2 = 0;
	uint16_t demo_record = 0, frames_at = 0, frames = 0, step_at = 0, state = 0, lives = 0, inputs_at = 0, lives_2 = 0, state_2 = 0;

	clear_tile_layers_2p();
	reset_for_play();
	clear_objects(&ignored16, &u);
	palette_request_kind = 1u;
	request = 0x880u;
	palette_request_2p(u, request);
	AT16(random_number, -1) = 0u;
	frame_count = 0u;
	demo_record = demos[(int8_t)((uint8_t)((uint32_t)demo_number << 1)) / 2];
	players_playing = DEMO_2p(demo_record)->players;
	frames_at = demo_record + 1u;
	frames = DEMO_2p(frames_at - 0x1u)->frames;
	demo_frames = frames;
	step_at = frames_at + 2u;
	demo_cursor = step_at + 1u;
	game_step = DEMO_2p(step_at - 0x3u)->step;
	step_phase = 0u;
	step_subphase = 0u;
	step_countdown = 0u;
	seat_characters(0) = 0xFFu;
	seat_characters(1) = 0xFFu;
	character_seats(0) = 0xFFu;
	character_seats(1) = 0xFFu;
	character_seats(2) = 0xFFu;
	character_seats(3) = 0xFFu;
	window_bank = 0x2Cu;
	set_lines(window_bank);
	playback = 0x5810u;
	demo_player = 0u;
	demo_player_bits = players_playing;
	unk_48F2 = 0u;
	do
	{
		player = player_records[(int8_t)((uint8_t)((uint32_t)demo_player << 1)) / 2];
		state = PLAYER_2p(player)->state;
		BYTE_VARIABLE(state)->value = 0u;
		lives = PLAYER_2p(player)->lives;
		BYTE_VARIABLE(lives)->value = 0u;
		if ((demo_player_bits & 1u) != 0u)
		{
			saved_player_high = player >> 8;
			saved_player_low = (uint8_t)player;
			inputs_at = demo_cursor;
			demo_cursor = inputs_at + 2u;
			inputs = mem_read16(inputs_at);
			DEMO_PLAYBACK(playback)->input = inputs;
			frames_2 = DEMO_INPUT(inputs)->frames;
			DEMO_PLAYBACK(playback)->frames = frames_2;
			DEMO_PLAYBACK(playback)->controls = DEMO_INPUT(inputs)->controls;
			record = ((uint32_t)saved_player_high << 8) | saved_player_low;
			lives_2 = PLAYER_2p(record)->lives;
			BYTE_VARIABLE(lives_2)->value = 2u;
			saved_player_high = demo_cursor >> 8;
			saved_player_low = (uint8_t)demo_cursor;
			state_2 = PLAYER_2p(player_records[(int8_t)((uint8_t)((uint32_t)unk_48F2 << 1)) / 2])->state;
			BYTE_VARIABLE(state_2)->value = 3u;
			mem_write8(seat_characters_ADDRESS + (int8_t)unk_48F2, demo_player);
			mem_write8(character_seats_ADDRESS + (int8_t)demo_player, unk_48F2);
			demo_cursor = ((uint32_t)saved_player_high << 8) | saved_player_low;
			unk_48F2++;
			playback += 0x10u;
		}
		demo_player_bits = demo_player_bits >> 1;
		demo_player++;
	} while (demo_player != 4u);
	mode_phase++;
}

/* Starts the attract's demo: clears the screen, the objects and the game's variables, then from the
   demo's record sets the players who play, its frames, the step it plays and each player's recorded
   inputs */
void demo_start_2pj(void)
{
	uint16_t demo_cursor = 0, ignored16 = 0, inputs = 0, playback = 0, player = 0, record = 0, request = 0, u = 0;
	uint8_t saved_player_low = 0, saved_player_high = 0;
	uint8_t frames_2 = 0;
	uint16_t demo_record = 0, frames_at = 0, frames = 0, step_at = 0, state = 0, lives = 0, inputs_at = 0, lives_2 = 0, state_2 = 0;

	clear_tile_layers_2p();
	reset_for_play();
	clear_objects(&ignored16, &u);
	palette_request_kind = 1u;
	request = 0x880u;
	palette_request_2pj(u, request);
	AT16(random_number, -1) = 0u;
	frame_count = 0u;
	demo_record = demos[(int8_t)((uint8_t)((mode_step - 1u) << 1)) / 2];
	players_playing = DEMO_2pj(demo_record)->players;
	frames_at = demo_record + 1u;
	frames = DEMO_2pj(frames_at - 0x1u)->frames;
	demo_frames = frames;
	step_at = frames_at + 2u;
	demo_cursor = step_at + 1u;
	game_step = DEMO_2pj(step_at - 0x3u)->step;
	step_phase = 0u;
	step_subphase = 0u;
	step_countdown = 0u;
	seat_characters(0) = 0xFFu;
	seat_characters(1) = 0xFFu;
	character_seats(0) = 0xFFu;
	character_seats(1) = 0xFFu;
	character_seats(2) = 0xFFu;
	character_seats(3) = 0xFFu;
	window_bank = 0x2Cu;
	set_lines(window_bank);
	playback = 0x5810u;
	demo_player = 0u;
	demo_player_bits = players_playing;
	unk_48F2 = 0u;
	do
	{
		player = player_records[(int8_t)((uint8_t)((uint32_t)demo_player << 1)) / 2];
		state = PLAYER_2pj(player)->state;
		BYTE_VARIABLE(state)->value = 0u;
		lives = PLAYER_2pj(player)->lives;
		BYTE_VARIABLE(lives)->value = 0u;
		if ((demo_player_bits & 1u) != 0u)
		{
			saved_player_high = player >> 8;
			saved_player_low = (uint8_t)player;
			inputs_at = demo_cursor;
			demo_cursor = inputs_at + 2u;
			inputs = mem_read16(inputs_at);
			DEMO_PLAYBACK(playback)->input = inputs;
			frames_2 = DEMO_INPUT(inputs)->frames;
			DEMO_PLAYBACK(playback)->frames = frames_2;
			DEMO_PLAYBACK(playback)->controls = DEMO_INPUT(inputs)->controls;
			record = ((uint32_t)saved_player_high << 8) | saved_player_low;
			lives_2 = PLAYER_2pj(record)->lives;
			BYTE_VARIABLE(lives_2)->value = 2u;
			saved_player_high = demo_cursor >> 8;
			saved_player_low = (uint8_t)demo_cursor;
			state_2 = PLAYER_2pj(player_records[(int8_t)((uint8_t)((uint32_t)unk_48F2 << 1)) / 2])->state;
			BYTE_VARIABLE(state_2)->value = 3u;
			mem_write8(seat_characters_ADDRESS + (int8_t)unk_48F2, demo_player);
			mem_write8(character_seats_ADDRESS + (int8_t)demo_player, unk_48F2);
			demo_cursor = ((uint32_t)saved_player_high << 8) | saved_player_low;
			unk_48F2++;
			playback += 0x10u;
		}
		demo_player_bits = demo_player_bits >> 1;
		demo_player++;
	} while (demo_player != 4u);
	mode_phase++;
}

/* A frame of the attract's demo: the recorded inputs become the players' controls and the game's frame
   runs; GAME OVER is shown over it once its stage starts, and when demo_frames runs out the next demo is
   chosen and the attract moves on */
void demo_play_4p(uint16_t palette_job)
{
	uint8_t controls = 0;
	uint16_t controls_2 = 0, input_step = 0, playback = 0, port = 0, request = 0;
	uint8_t step_frames_left = 0, frames = 0;
	uint16_t demo_frames_left = 0, object_kind = 0;

	if (step_phase == 2u)
	{
		window_bank = 0x20u;
		set_lines(window_bank);
		game_over_draw();
		palette_request_kind = 2u;
		request = 0xBu;
		palette_request_4p(palette_job, request);
	}
	demo_frames_left = demo_frames;
	demo_frames = demo_frames_left - 1u;
	if (demo_frames_left == 1u)
	{
		demo_number++;
		if (demo_number >= 3u)
			demo_number = 0u;
		reset_for_play();
		mode_step++;
		mode_phase = 0u;
		game_step = 0u;
		step_phase = 0u;
		step_subphase = 0u;
		step_countdown = 0u;
		return;
	}
	window_bank = 0x2Cu;
	set_lines(window_bank);
	playback = 0x5810u;
	demo_player = 0u;
	demo_player_bits = players_playing;
	do
	{
		object_kind = PLAYER_4p(player_records[(int8_t)((uint8_t)((uint32_t)demo_player << 1)) / 2])->object_kind;
		BYTE_VARIABLE(object_kind)->value = demo_player;
		input_step = DEMO_PLAYBACK(playback)->input;
		DEMO_PLAYBACK(playback)->controls = DEMO_INPUT(input_step)->controls;
		step_frames_left = DEMO_PLAYBACK(playback)->frames;
		DEMO_PLAYBACK(playback)->frames = step_frames_left - 1u;
		if (step_frames_left == 1u)
		{
			input_step += 2u;
			controls = DEMO_INPUT(input_step)->controls;
			DEMO_PLAYBACK(playback)->controls = controls;
			DEMO_PLAYBACK(playback)->controls_inverted = ~controls;
			frames = DEMO_INPUT(input_step)->frames;
			DEMO_PLAYBACK(playback)->frames = frames;
			DEMO_PLAYBACK(playback)->input = input_step;
		}
		playback += 0x10u;
		demo_player_bits = demo_player_bits >> 1;
		demo_player++;
	} while (demo_player != 4u);
	marge_demo_controls = ~marge_demo_controls;
	port = marge_demo_controls_ADDRESS;
	controls_2 = player_controls_ADDRESS;
	update_controls_4p(controls_2, port);
	homer_demo_controls = ~homer_demo_controls;
	port = homer_demo_controls_ADDRESS;
	controls_2 = player_controls_ADDRESS + 0x4u;
	update_controls_4p(controls_2, port);
	bart_demo_controls = ~bart_demo_controls;
	port = bart_demo_controls_ADDRESS;
	controls_2 = player_controls_ADDRESS + 0x8u;
	update_controls_4p(controls_2, port);
	lisa_demo_controls = ~lisa_demo_controls;
	port = lisa_demo_controls_ADDRESS;
	controls_2 = player_controls_ADDRESS + 0xCu;
	update_controls_4p(controls_2, port);
	game_mode_frame_4p(port);
	in_attract = 1u;
}

/* A frame of the attract's demo: the recorded inputs become the players' controls and the game's frame
   runs; GAME OVER is shown over it once its stage starts, and when demo_frames runs out the next demo is
   chosen and the attract moves on */
void demo_play_2p(uint16_t palette_job)
{
	uint8_t controls_2 = 0, kind = 0;
	uint16_t controls = 0, d = 0, input_step = 0, object = 0, playback = 0, port = 0, request = 0;
	uint8_t step_frames_left = 0, frames = 0, t1 = 0;
	uint16_t demo_frames_left = 0;

	if (step_phase == 2u)
	{
		window_bank = 0x20u;
		set_lines(window_bank);
		game_over_draw();
		palette_request_kind = 2u;
		request = 0xBu;
		palette_request_2p(palette_job, request);
	}
	demo_frames_left = demo_frames;
	demo_frames = demo_frames_left - 1u;
	if (demo_frames_left == 1u)
	{
		demo_number++;
		if (demo_number >= 3u)
			demo_number = 0u;
		reset_for_play();
		mode_step++;
		mode_phase = 0u;
		game_step = 0u;
		step_phase = 0u;
		step_subphase = 0u;
		step_countdown = 0u;
		return;
	}
	object = OBJECT_ADDRESS(0);
	kind = 0u;
	do
	{
		OBJECT(object)->kind = kind;
		object += 0xC0u;
		kind++;
	} while (kind != 4u);
	window_bank = 0x2Cu;
	set_lines(window_bank);
	playback = 0x5810u;
	demo_player = 2u;
	do
	{
		input_step = DEMO_PLAYBACK(playback)->input;
		DEMO_PLAYBACK(playback)->controls = DEMO_INPUT(input_step)->controls;
		step_frames_left = DEMO_PLAYBACK(playback)->frames;
		DEMO_PLAYBACK(playback)->frames = step_frames_left - 1u;
		if (step_frames_left == 1u)
		{
			input_step += 2u;
			controls_2 = DEMO_INPUT(input_step)->controls;
			DEMO_PLAYBACK(playback)->controls = controls_2;
			DEMO_PLAYBACK(playback)->controls_inverted = ~controls_2;
			frames = DEMO_INPUT(input_step)->frames;
			DEMO_PLAYBACK(playback)->frames = frames;
			DEMO_PLAYBACK(playback)->input = input_step;
		}
		playback += 0x10u;
		t1 = demo_player;
		demo_player = t1 - 1u;
	} while (t1 != 1u);
	marge_demo_controls = ~marge_demo_controls;
	port = marge_demo_controls_ADDRESS;
	controls = seat_inputs_ADDRESS;
	d = 0u;
	update_controls_2p(controls, &port, &d);
	homer_demo_controls = ~homer_demo_controls;
	port = homer_demo_controls_ADDRESS;
	controls = seat_inputs_ADDRESS + 0x3u;
	d = 0x100u;
	update_controls_2p(controls, &port, &d);
	game_mode_frame_2p();
	in_attract = 1u;
}

/* A frame of the attract's demo: the recorded inputs become the players' controls and the game's frame
   runs; GAME OVER is shown over it once its stage starts, and when demo_frames runs out the next demo is
   chosen and the attract moves on */
void demo_play_2pj(uint16_t palette_job)
{
	uint8_t controls_2 = 0, kind = 0;
	uint16_t controls = 0, d = 0, input_step = 0, object = 0, playback = 0, port = 0, request = 0;
	uint8_t t1 = 0, step_frames_left = 0, frames = 0, t2 = 0;
	uint16_t demo_frames_left = 0;

	if (step_phase == 2u)
	{
		window_bank = 0x20u;
		set_lines(window_bank);
		game_over_draw();
		palette_request_kind = 2u;
		request = 0xBu;
		palette_request_2pj(palette_job, request);
	}
	demo_frames_left = demo_frames;
	demo_frames = demo_frames_left - 1u;
	if (demo_frames_left == 1u)
	{
		t1 = io_read8(tile_chip_scroll_control);
		io_write8(tile_chip_scroll_control, 0u);
		reset_for_play();
		mode_step++;
		mode_phase = 0u;
		game_step = 0u;
		step_phase = 0u;
		step_subphase = 0u;
		step_countdown = 0u;
		return;
	}
	object = OBJECT_ADDRESS(0);
	kind = 0u;
	do
	{
		OBJECT(object)->kind = kind;
		object += 0xC0u;
		kind++;
	} while (kind != 4u);
	window_bank = 0x2Cu;
	set_lines(window_bank);
	playback = 0x5810u;
	demo_player = 2u;
	do
	{
		input_step = DEMO_PLAYBACK(playback)->input;
		DEMO_PLAYBACK(playback)->controls = DEMO_INPUT(input_step)->controls;
		step_frames_left = DEMO_PLAYBACK(playback)->frames;
		DEMO_PLAYBACK(playback)->frames = step_frames_left - 1u;
		if (step_frames_left == 1u)
		{
			input_step += 2u;
			controls_2 = DEMO_INPUT(input_step)->controls;
			DEMO_PLAYBACK(playback)->controls = controls_2;
			DEMO_PLAYBACK(playback)->controls_inverted = ~controls_2;
			frames = DEMO_INPUT(input_step)->frames;
			DEMO_PLAYBACK(playback)->frames = frames;
			DEMO_PLAYBACK(playback)->input = input_step;
		}
		playback += 0x10u;
		t2 = demo_player;
		demo_player = t2 - 1u;
	} while (t2 != 1u);
	marge_demo_controls = ~marge_demo_controls;
	port = marge_demo_controls_ADDRESS;
	controls = seat_inputs_ADDRESS;
	d = 0u;
	update_controls_2p(controls, &port, &d);
	homer_demo_controls = ~homer_demo_controls;
	port = homer_demo_controls_ADDRESS;
	controls = seat_inputs_ADDRESS + 0x3u;
	d = 0x100u;
	update_controls_2p(controls, &port, &d);
	game_mode_frame_2pj();
	in_attract = 1u;
}
