/**
 *    Name:        bonus/balloon.c
 *    Description: the bank's jump table, then bonus 1: blow up the balloon (the step after stage 1)
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Runs bonus 1's contest by the scene's state: the players' portraits along the bottom, then the start,
   the blowing, the result and the flight of the balloons. */
void bonus_1_contest(void)
{
	uint16_t d = 0;
	uint8_t state_number = 0;

	ram.bonus_draw_x = 0x7Cu;
	ram.bonus_draw_y = 0x98u;
	ram.portrait_animation = 0x10u;
	bonus_show_player_portraits();
	d = bonus_1_zoom_players();
	state_number = io_read8(scene_state);
	switch ((int8_t)(uint8_t)((uint32_t)state_number << 1))
	{
	case 0:
		bonus_1_contest_start();
		return;
	case 2:
		bonus_1_contest_play();
		return;
	case 4:
		bonus_1_finish((uint8_t)d);
		return;
	}
}

/* Runs bonus 2's contest by its state (from 3 on): the players' set up, the countdown, the yelling, the
   results and the end. */
void bonus_2_contest(void)
{
	uint8_t state_number = 0;
	uint8_t read_state = 0;

	read_state = io_read8(bonus_2_state);
	state_number = read_state;
	if ((int8_t)state_number < 3)
	{
		state_number = 3u;
		io_write8(bonus_2_state, 3u);
	}
	switch ((int8_t)(uint8_t)((uint32_t)state_number << 1))
	{
	case 0:
		bonus_2_start_music();
		return;
	case 2:
		bonus_2_intro_set_up();
		return;
	case 4:
		bonus_2_intro_try();
		return;
	case 6:
		bonus_2_set_up();
		return;
	case 8:
		bonus_2_countdown();
		return;
	case 10:
		bonus_2_yell();
		return;
	case 12:
		bonus_2_results();
		return;
	case 14:
		bonus_2_end();
		return;
	}
}

/* Runs stage 1's boss, the wrestler, each frame: reacts to a hit, runs its state, keeps it inside its
   fighting area and draws its health gauge. */
void wrestler_update(struct object *object, uint16_t state)
{
	uint16_t step_and_row = 0;
	uint8_t state_2 = 0;

	state = wrestler_check_hit(object, (uint8_t)state);
	state_2 = object->state;
	switch ((int8_t)(uint8_t)((uint32_t)state_2 << 1))
	{
	case 0:
		wrestler_entrance(object);
		break;
	case 2:
		wrestler_walk(object);
		break;
	case 4:
		wrestler_punch(object);
		break;
	case 6:
		wrestler_guard(object);
		break;
	case 8:
	case 10:
		wrestler_jump(object);
		break;
	case 12:
		wrestler_idle(object);
		break;
	case 14:
		wrestler_wait_target_up(object);
		break;
	case -6:
		wrestler_beaten(object, (uint8_t)state);
		break;
	case -4:
		wrestler_knocked_down(object);
		break;
	case -2:
		wrestler_flinch(object);
		break;
	}
	wrestler_keep_in_area(object);
	step_and_row = (uint32_t)wrestler_gauge_piece_health_by_players[(int8_t)((uint8_t)(ram.player_count - 1u))] << 8;
	boss_shade_by_vitality(object, step_and_row);
}

/* Runs bonus 1's introduction: the title, the camera's pan and a character showing how to blow up the
   balloon. */
void bonus_1_intro(void)
{
	uint16_t bonus_number = 0;
	uint8_t state_number = 0;

	bonus_number = 0u;
	bonus_title(bonus_number);
	state_number = io_read8(scene_state);
	switch ((int8_t)(uint8_t)((uint32_t)state_number << 1))
	{
	case 0:
		bonus_1_intro_pan();
		return;
	case 2:
		bonus_1_intro_set_up();
		return;
	case 4:
		bonus_1_intro_show_how();
		return;
	}
}

/* Runs bonus 2's introduction by its state (0 to 2): the music, the title and the camera's pan, then the
   first player in the game trying it out. */
void bonus_2_intro(void)
{
	uint8_t state_number = 0;

	state_number = io_read8(bonus_2_state);
	switch ((int8_t)(uint8_t)((uint32_t)state_number << 1))
	{
	case 0:
		bonus_2_start_music();
		return;
	case 2:
		bonus_2_intro_set_up();
		return;
	case 4:
		bonus_2_intro_try();
		return;
	case 6:
		bonus_2_set_up();
		return;
	case 8:
		bonus_2_countdown();
		return;
	case 10:
		bonus_2_yell();
		return;
	case 12:
		bonus_2_results();
		return;
	case 14:
		bonus_2_end();
		return;
	}
}

/* Runs a speech balloon (kind B0) by its state: put beside its speaker, then carried along with it until
   its time runs out. */
struct object *speech_balloon_update(struct object *object)
{
	uint8_t state = 0;

	state = object->state;
	switch ((int8_t)(uint8_t)((uint32_t)state << 1))
	{
	case 0:
		return speech_balloon_start(object);
	case 2:
		return speech_balloon_follow(object);
	}
	unreachable();
}

/* Bonus 1's introduction, first state: waits for the camera's pan to end. */
void bonus_1_intro_pan(void)
{
	uint32_t pan_done = 0;
	uint8_t state_number = 0;

	pan_done = bonus_pan();
	if (pan_done)
	{
		state_number = io_read8(scene_state);
		io_write8(scene_state, state_number + 1u);
	}
}

/* Bonus 1's introduction: puts the players' bonus objects and shows the first player in the game alone
   in the middle, the others hidden. */
void bonus_1_intro_set_up(void)
{
	struct object *balloon = NULL, *placed_part = NULL;
	uint8_t in_game = 0, state_number = 0;
	uint16_t flyer = 0, middle_part = 0, blower = 0, flyer_2 = 0;
	struct object *blower_2 = NULL, *middle_part_2 = NULL;

	bonus_keep_backdrop();
	bonus_mark_players_in_game();
	bonus_1_put_players();
	balloon = OBJECT_NUMBER(0);
	ram.intro_player_number = 0u;
	ram.intro_player_shown = 0u;
	do
	{
		in_game = balloon->bonus_1.in_game;
		if (in_game == 0u || ram.intro_player_shown != 0u)
		{
			balloon->flags = 0u;
			flyer = balloon->bonus_1.flyer;
			mem_write8(flyer, 0u);
			middle_part = balloon->bonus_1.middle_part;
			mem_write8(middle_part, 0u);
			blower = balloon->bonus_1.blower;
			mem_write8(blower, 0u);
		}
		else
		{
			balloon->attributes = 0x30u;
			io_write8(scene_shared_value, ram.intro_player_number);
			ram.intro_player_shown++;
			balloon->x = 0x9Cu;
			balloon->y = 0xE8u;
			balloon->z = 0x28u;
			blower_2 = OBJECT(balloon->bonus_1.blower);
			placed_part = blower_2;
			placed_part->x = 0xAEu;
			placed_part->y = 0xE8u;
			placed_part->z = 0u;
			flyer_2 = balloon->bonus_1.flyer;
			mem_write8(flyer_2, 0u);
			middle_part_2 = OBJECT(balloon->bonus_1.middle_part);
			placed_part = middle_part_2;
			placed_part->x = 0xAEu;
			placed_part->y = 0xE8u;
			placed_part->z = 0u;
		}
		balloon = AFTER(balloon, 2);
		ram.intro_player_number++;
	} while (ram.intro_player_number != 4u);
	state_number = io_read8(scene_state);
	io_write8(scene_state, state_number + 1u);
}

/* Bonus 1's introduction: the shown player blows its balloon by itself, a press every 4 frames, while
   the button hints blink. */
void bonus_1_intro_show_how(void)
{
	uint16_t bonus_player = 0, player_number = 0, record = 0;
	struct object *player_balloon = NULL;
	uint16_t saved_bonus_player = 0;
	struct object *saved_player_balloon = NULL;
	uint8_t shown_player_number = 0, blowing_player = 0;
	uint16_t object = 0;

	bonus_blink_hints();
	shown_player_number = io_read8(scene_shared_value);
	bonus_player = bonus_1_player_records[(int8_t)((uint8_t)((uint32_t)shown_player_number << 1)) / 2];
	object = BONUS_PLAYER(bonus_player)->object;
	player_balloon = OBJECT(object);
	player_balloon->flags |= 0x10u;
	BYTE_VARIABLE(BONUS_PLAYER(bonus_player)->presses)->value = 0u;
	if ((ram.frame_count & 3u) == 0u)
		BYTE_VARIABLE(BONUS_PLAYER(bonus_player)->presses)->value = 0x10u;
	saved_bonus_player = bonus_player;
	saved_player_balloon = player_balloon;
	bonus_1_press_sound();
	player_balloon = saved_player_balloon;
	record = saved_bonus_player;
	blowing_player = io_read8(scene_shared_value);
	player_number = (uint32_t)blowing_player << 8;
	bonus_1_blow(player_balloon, record, player_number);
}

/* Bonus 1's contest, first state: runs its start by the sub-state. */
void bonus_1_contest_start(void)
{
	uint8_t step_number = 0;

	ram.portrait_animation = 0x10u;
	step_number = io_read8(scene_substate);
	switch ((int8_t)(uint8_t)((uint32_t)step_number << 1))
	{
	case 0:
		bonus_1_contest_set_up();
		return;
	case 2:
		bonus_1_contest_ready();
		return;
	}
}

/* Bonus 1's contest: sets the timer to 10 seconds, marks the players in the game, gives the absent
   players their press rates and puts everyone's balloon and its parts. */
void bonus_1_contest_set_up(void)
{
	uint8_t old_marge_presses = 0, old_homer_presses = 0, old_bart_presses = 0, old_lisa_presses = 0, step_number = 0;

	old_marge_presses = io_read8(bonus_1_presses);
	io_write8(bonus_1_presses, 0u);
	old_homer_presses = io_read8(ending_family_step);
	io_write8(ending_family_step, 0u);
	old_bart_presses = io_read8(dream_wave_line);
	io_write8(dream_wave_line, 0u);
	old_lisa_presses = io_read8(scene_layer_b_speed);
	io_write8(scene_layer_b_speed, 0u);
	ram.bonus_seconds = 0x10u;
	bonus_mark_players_in_game();
	bonus_1_set_absent_rates();
	bonus_1_put_players();
	io_write8(scene_wait, 0x60u);
	step_number = io_read8(scene_substate);
	io_write8(scene_substate, step_number + 1u);
}

/* Bonus 1's contest: shows the READY sign for 96 frames while the balloons stay as they are. */
void bonus_1_contest_ready(void)
{
	uint8_t ready_frames = 0, state_number = 0, old_step = 0;

	bonus_show_ready();
	bonus_1_blow_all();
	ram.bonus_draw_x = 0xB8u;
	ram.bonus_draw_y = 0xB8u;
	bonus_1_draw_sign();
	ram.bonus_draw_x += 0x28u;
	bonus_draw_timer();
	ready_frames = io_read8(scene_wait);
	io_write8(scene_wait, ready_frames - 1u);
	if (ready_frames == 1u)
	{
		state_number = io_read8(scene_state);
		io_write8(scene_state, state_number + 1u);
		old_step = io_read8(scene_substate);
		io_write8(scene_substate, 0u);
	}
}

/* Bonus 1's contest, while it lasts: takes everyone's presses (the absent players' by their rates),
   blows the balloons and runs the sub-state. */
void bonus_1_contest_play(void)
{
	uint8_t step_number = 0;

	bonus_1_take_presses();
	bonus_1_absent_presses();
	bonus_1_blow_all();
	step_number = io_read8(scene_substate);
	switch ((int8_t)(uint8_t)((uint32_t)step_number << 1))
	{
	case 0:
		bonus_1_start_music();
		return;
	case 2:
		bonus_1_blow_until_done();
		return;
	}
}

/* Bonus 1's contest: starts its music (sound 8900). */
void bonus_1_start_music(void)
{
	uint16_t music_command = 0;
	uint8_t step_number = 0;

	music_command = 0x8900u;
	vector_queue_sound_unless_attract(music_command);
	step_number = io_read8(scene_substate);
	io_write8(scene_substate, step_number + 1u);
}

/* Bonus 1's contest: shows GO and counts the time down; when a balloon is full or the time is up, stops
   the balloons and keeps each player's result (from its balloon's size) for the ranking. */
void bonus_1_blow_until_done(void)
{
	uint32_t contest_over = 0;
	uint8_t animation = 0;
	struct object *balloon = NULL, *blower = NULL, *middle_part = NULL;
	uint8_t balloon_count = 0;
	uint8_t in_game = 0, balloons_left = 0, state_number = 0, old_step = 0;
	uint16_t sign_x = 0, timer_x = 0, size = 0, size_over_minimum = 0;
	struct object *blower_2 = NULL, *middle_part_2 = NULL;

	bonus_show_go();
	contest_over = bonus_1_any_balloon_full();
	if (contest_over == 0u)
	{
		contest_over = bonus_timer_tick();
		if (contest_over == 0u)
		{
			ram.bonus_draw_x = 0xB8u;
			ram.bonus_draw_y = 0xB8u;
			bonus_1_draw_sign();
			sign_x = ram.bonus_draw_x;
			timer_x = sign_x + 0x28u;
			ram.bonus_draw_x = timer_x;
			bonus_draw_timer();
			return;
		}
	}
	balloon = OBJECT_NUMBER(0);
	balloon_count = 4u;
	do
	{
		blower_2 = OBJECT(balloon->bonus_1.blower);
		blower = blower_2;
		animation = 0x81u;
		in_game = balloon->bonus_1.in_game;
		if (in_game == 0u)
			animation = 0xA9u;
		blower->animation = animation;
		middle_part_2 = OBJECT(balloon->bonus_1.middle_part);
		middle_part = middle_part_2;
		middle_part->animation = 0x81u;
		size = balloon->bonus_1.size;
		size_over_minimum = size - 0xA0u;
		balloon->type = size_over_minimum >> 2;
		balloon = AFTER(balloon, 2);
		balloons_left = balloon_count;
		balloon_count = balloons_left - 1u;
	} while (balloons_left != 1u);
	state_number = io_read8(scene_state);
	io_write8(scene_state, state_number + 1u);
	old_step = io_read8(scene_substate);
	io_write8(scene_substate, 0u);
}

/* Bonus 1's end: runs it by the sub-state: the music, the results, the small balloons topped up and the
   flight. */
void bonus_1_finish(uint8_t step_offset_and_b)
{
	uint8_t step_offset = 0;
	uint16_t d = 0;
	uint8_t step_number = 0;

	step_number = io_read8(scene_substate);
	step_offset = (uint32_t)step_number << 1;
	switch ((int8_t)step_offset)
	{
	case 0:
		bonus_1_finish_music();
		return;
	case 2:
		bonus_1_results();
		return;
	case 4:
		bonus_1_top_up_balloons();
		return;
	case 6:
		bonus_1_fly_away();
		return;
	case 8:
		d = (step_offset_and_b & 0xFFu) | ((uint32_t)step_offset << 8);
		bonus_1_end(d);
		return;
	}
}

/* Bonus 1's end: starts the results' music (sound 8800). */
void bonus_1_finish_music(void)
{
	uint16_t music_command = 0;
	uint8_t step_number = 0;

	music_command = 0x8800u;
	vector_queue_sound_unless_attract(music_command);
	step_number = io_read8(scene_substate);
	io_write8(scene_substate, step_number + 1u);
}

/* Bonus 1's end: shows the results; when they are done, marks the players whose balloon is too small and
   gives each a wait before its flight by its place. */
void bonus_1_results(void)
{
	uint32_t results_done = 0;
	uint8_t animation = 0;
	uint16_t places = 0;
	struct byte_variable *wait_place = NULL;
	struct object *balloon = NULL, *blower = NULL, *middle_part_object = NULL;
	uint8_t player_counter = 0;
	struct byte_variable *saved_wait_place = NULL;
	uint8_t too_small = 0, in_game = 0, step_number = 0;
	uint16_t size = 0;
	struct byte_variable *place_address = NULL;
	struct object *blower_2 = NULL, *middle_part = NULL;

	results_done = bonus_results();
	if (results_done == 0u)
		return;
	balloon = OBJECT_NUMBER(0);
	places = ADDRESS(&ram.results_places);
	wait_place = BYTE_VARIABLE(scene_palette_effect);
	player_counter = 0u;
	do
	{
		balloon->bonus_1.flight = 0u;
		balloon->bonus_1.flight_step = 0u;
		balloon->bonus_1.too_small = 0u;
		size = balloon->bonus_1.size;
		if (size <= 0x160u)
		{
			too_small = balloon->bonus_1.too_small;
			balloon->bonus_1.too_small = too_small + 1u;
			saved_wait_place = wait_place;
			blower_2 = OBJECT(balloon->bonus_1.blower);
			blower = blower_2;
			animation = 0x82u;
			in_game = balloon->bonus_1.in_game;
			if (in_game == 0u)
				animation = 0xAAu;
			blower->animation = animation;
			middle_part = OBJECT(balloon->bonus_1.middle_part);
			middle_part_object = middle_part;
			middle_part_object->animation = 0x81u;
			wait_place = saved_wait_place;
		}
		place_address = BYTE_VARIABLE(places);
		places = ADDRESS(place_address) + 1u;
		wait_place->value = 0xFu * place_address->value;
		wait_place = BYTE_VARIABLE(ADDRESS(wait_place) + 1u);
		balloon = AFTER(balloon, 2);
		player_counter = player_counter + 1u;
	} while (player_counter != 4u);
	step_number = io_read8(scene_substate);
	io_write8(scene_substate, step_number + 1u);
}

/* Bonus 1's end: the balloons too small blow up by themselves until big enough to fly, then a sound
   (AD00). */
void bonus_1_top_up_balloons(void)
{
	uint8_t animation = 0;
	uint16_t bonus_player = 0, command = 0, player_number = 0;
	struct object *balloon = NULL, *blower = NULL, *middle_part = NULL;
	uint8_t player_counter = 0;
	uint8_t too_small = 0, in_game = 0, still_too_small = 0, step_number = 0;
	uint16_t size = 0;
	struct object *blower_2 = NULL, *middle_part_2 = NULL;

	ram.balloons_growing = 0u;
	balloon = OBJECT_NUMBER(0);
	player_counter = 0u;
	do
	{
		too_small = balloon->bonus_1.too_small;
		if (too_small != 0u)
		{
			size = balloon->bonus_1.size;
			if (size > 0x160u)
			{
				balloon->bonus_1.too_small = 0u;
				blower_2 = OBJECT(balloon->bonus_1.blower);
				blower = blower_2;
				animation = 0x81u;
				in_game = balloon->bonus_1.in_game;
				if (in_game == 0u)
					animation = 0xA9u;
				blower->animation = animation;
				middle_part_2 = OBJECT(balloon->bonus_1.middle_part);
				middle_part = middle_part_2;
				middle_part->animation = 0x81u;
			}
			else
			{
				bonus_player = bonus_1_player_records[(int8_t)((uint8_t)((uint32_t)player_counter << 1)) / 2];
				BYTE_VARIABLE(BONUS_PLAYER(bonus_player)->presses)->value = 0u;
				if ((ram.frame_count & 1u) == 0u)
					BYTE_VARIABLE(BONUS_PLAYER(bonus_player)->presses)->value = 0x10u;
				player_number = (uint32_t)player_counter << 8;
				balloon = bonus_1_blow(balloon, bonus_player, player_number);
			}
		}
		still_too_small = balloon->bonus_1.too_small;
		ram.balloons_growing |= still_too_small;
		balloon = AFTER(balloon, 2);
		player_counter = player_counter + 1u;
	} while (player_counter != 4u);
	if (ram.balloons_growing == 0u)
	{
		command = 0xAD00u;
		vector_queue_sound(command);
		step_number = io_read8(scene_substate);
		io_write8(scene_substate, step_number + 1u);
	}
	bonus_1_press_sound();
}

/* Bonus 1's end: after each player's wait, runs its balloon's flight; goes on when all four are gone. */
void bonus_1_fly_away(void)
{
	struct byte_variable *wait_place = NULL;
	struct object *player_object = NULL;
	uint8_t player_counter = 0;
	struct byte_variable *saved_wait_place = NULL;
	uint8_t old_flown = 0, flown_count = 0, step_number = 0;

	old_flown = io_read8(dream_wave_step);
	io_write8(dream_wave_step, 0u);
	player_object = OBJECT_NUMBER(0);
	wait_place = BYTE_VARIABLE(scene_palette_effect);
	player_counter = 0u;
	do
	{
		if (wait_place->value != 0u)
			wait_place->value--;
		else
		{
			saved_wait_place = wait_place;
			bonus_1_flight(player_object);
			wait_place = saved_wait_place;
		}
		player_object = AFTER(player_object, 2);
		wait_place = BYTE_VARIABLE(ADDRESS(wait_place) + 1u);
		player_counter = player_counter + 1u;
	} while (player_counter != 4u);
	flown_count = io_read8(dream_wave_step);
	if (flown_count == 4u)
	{
		step_number = io_read8(scene_substate);
		io_write8(scene_substate, step_number + 1u);
	}
}

/* Bonus 1's last state: gives the winner its health and goes on to the step's next part. */
void bonus_1_end(uint16_t step_offset_and_b)
{
	step_offset_and_b = bonus_reward_winners(step_offset_and_b);
	ram.step_phase++;
	ram.step_subphase = (uint8_t)(step_offset_and_b >> 8u);
	ram.step_countdown = (uint8_t)step_offset_and_b;
}

/* Bonus 1: blows each player's balloon by its presses. */
void bonus_1_blow_all(void)
{
	uint16_t player_number = 0, record = 0;
	struct object *player_object = NULL;

	bonus_1_press_sound();
	player_object = OBJECT_NUMBER(0);
	ram.blowing_player_number = 0u;
	do
	{
		record = bonus_1_player_records[(int8_t)((uint8_t)((uint32_t)ram.blowing_player_number << 1)) / 2];
		player_number = (uint32_t)ram.blowing_player_number << 8;
		player_object = bonus_1_blow(player_object, record, player_number);
		player_object = AFTER(player_object, 2);
		ram.blowing_player_number++;
	} while (ram.blowing_player_number != 4u);
}

/* Bonus 1: one player's balloon: a press makes it grow for 16 frames, else it shrinks; its zoom follows
   its size, and at the smallest it shows empty. */
struct object *bonus_1_blow(struct object *object, uint16_t record, uint16_t player_number)
{
	uint32_t at_limit = 0;
	uint8_t animation = 0, b = 0;
	struct object *balloon = NULL, *blower = NULL, *middle_part = NULL, *middle_part_object = NULL;
	uint8_t negated_width_high = 0, negated_width = 0;
	uint16_t scaled_box_size = 0;
	struct object *saved_balloon = NULL;
	uint8_t state_number = 0, animation_flags = 0, animation_flags_2 = 0, growing = 0, animation_flags_3 = 0, timer = 0, animation_flags_4 = 0, growing_2 = 0, in_game = 0, animation_flags_5 = 0, animation_2 = 0, zoom_width = 0, zoom_height = 0, size_width = 0, size_height = 0, zoom_x = 0, zoom_x_2 = 0, in_game_2 = 0, checked_width = 0, checked_height = 0;
	uint16_t growth = 0, growth_2 = 0;
	struct object *blower_2 = NULL, *blower_3 = NULL, *middle_part_2 = NULL, *blower_4 = NULL, *middle_part_3 = NULL;

	ram.blowing_player = player_number >> 8;
	state_number = io_read8(scene_state);
	if (state_number == 0u)
	{
		blower_2 = OBJECT(object->bonus_1.blower);
		blower = blower_2;
		animation_flags = blower->animation_flags;
		blower->animation_flags = animation_flags | 0x40u;
		return object;
	}
	animation_flags_2 = object->animation_flags;
	object->animation_flags = animation_flags_2 & 0xBFu;
	object->bonus_1.growth = 0;
	if ((BYTE_VARIABLE(BONUS_PLAYER(record)->presses)->value & 0x30u) == 0u)
	{
		growing = object->bonus_1.growing;
		if (growing == 0u)
		{
			blower_3 = OBJECT(object->bonus_1.blower);
			blower = blower_3;
			animation_flags_3 = blower->animation_flags;
			if ((animation_flags_3 & 1u) != 0u)
				object->timer = 1u;
			timer = object->timer;
			if (timer != 0u)
			{
				animation_flags_4 = blower->animation_flags;
				blower->animation_flags = animation_flags_4 | 0x40u;
				middle_part_2 = OBJECT(object->bonus_1.middle_part);
				middle_part_object = middle_part_2;
				middle_part_object->animation = 0x81u;
			}
			object->bonus_1.growth = -0x1800;
		}
		else
		{
			growing_2 = object->bonus_1.growing;
			object->bonus_1.growing = growing_2 - 1u;
		}
	}
	else
	{
		object->timer = 0u;
		blower_4 = OBJECT(object->bonus_1.blower);
		blower = blower_4;
		animation = 2u;
		in_game = object->bonus_1.in_game;
		if (in_game == 0u)
			animation = 0x2Au;
		blower->animation = animation;
		animation_flags_5 = blower->animation_flags;
		blower->animation_flags = animation_flags_5 & 0xBFu;
		middle_part_3 = OBJECT(object->bonus_1.middle_part);
		middle_part = middle_part_3;
		animation = 2u;
		animation_2 = middle_part->animation;
		if (2u != animation_2)
			middle_part->animation = animation | 0x80u;
		object->bonus_1.growth = 0x1C00;
		object->bonus_1.growing = 0x10u;
	}
	ram.balloon_growing = 0u;
	growth = object->bonus_1.growth;
	if ((int16_t)growth >= 0)
	{
		if ((object->flags & 0x20u) != 0u)
		{
			at_limit = bonus_1_stretch_height(object);
			if (at_limit)
				bonus_1_stretch_width(object);
		}
		else if ((ram.random_number & 3u) != 0u)
		{
			at_limit = bonus_1_stretch_height(object);
			if (at_limit)
				bonus_1_stretch_width(object);
		}
		else
		{
			at_limit = bonus_1_stretch_width(object);
			if (at_limit)
				bonus_1_stretch_height(object);
		}
	}
	else
	{
		growth_2 = object->bonus_1.growth;
		object->bonus_1.growth = 0u - growth_2;
		ram.balloon_growing++;
		if ((ram.random_number & 3u) != 0u)
		{
			at_limit = bonus_1_stretch_height(object);
			if (at_limit)
				bonus_1_stretch_width(object);
		}
		else
		{
			at_limit = bonus_1_stretch_width(object);
			if (at_limit)
				bonus_1_stretch_height(object);
		}
	}
	zoom_width = (uint8_t)(object->bonus_1.width_zoom >> 8u);
	object->zoom_x = zoom_width;
	zoom_height = (uint8_t)(object->bonus_1.height_zoom >> 8u);
	object->zoom_y = zoom_height;
	size_width = (uint8_t)(object->bonus_1.width_zoom >> 8u);
	negated_width_high = 0u;
	negated_width = 0u - size_width;
	size_height = (uint8_t)(object->bonus_1.height_zoom >> 8u);
	b = 0u - size_height;
	object->bonus_1.size = b + (((uint32_t)negated_width_high << 8) | negated_width);
	saved_balloon = object;
	zoom_x = object->zoom_x;
	scaled_box_size = konami_divx(0x4000u, zoom_x) * 0x20u;
	balloon = saved_balloon;
	balloon->box_width = scaled_box_size >> 8;
	balloon->box_depth = 0x40u;
	saved_balloon = balloon;
	zoom_x_2 = balloon->zoom_x;
	scaled_box_size = konami_divx(0x4000u, zoom_x_2) * 0u;
	balloon = saved_balloon;
	balloon->box_dx = scaled_box_size >> 8;
	balloon->box_dy = 0x20;
	balloon->box_height = 1u;
	in_game_2 = balloon->bonus_1.in_game;
	if (in_game_2 != 0u)
	{
		balloon->animation = 0x86u;
		checked_width = (uint8_t)(balloon->bonus_1.width_zoom >> 8u);
		if (checked_width == 0xB0u)
		{
			checked_height = (uint8_t)(balloon->bonus_1.height_zoom >> 8u);
			if (checked_height == 0xB0u)
			{
				balloon->animation = 0x85u;
				balloon->zoom_x = 0x40u;
				balloon->zoom_y = 0x40u;
			}
		}
	}
	return balloon;
}

/* Bonus 1: grows or shrinks the balloon's width by its speed, between 4000 and B000 (carry: at a limit). */
uint32_t bonus_1_stretch_width(struct object *object)
{
	uint32_t at_limit = 0;
	uint16_t change = 0;
	struct object *balloon = NULL;
	uint16_t scaled_growth = 0;
	struct object *saved_balloon = NULL;
	uint16_t growth = 0, width_zoom = 0, width_zoom_2 = 0;

	saved_balloon = object;
	growth = object->bonus_1.growth;
	scaled_growth = growth;
	width_zoom = object->bonus_1.width_zoom;
	scaled_growth = ((((uint32_t)width_zoom * width_zoom) >> 16) * scaled_growth) >> 16;
	change = scaled_growth;
	balloon = saved_balloon;
	if (ram.balloon_growing == 0u)
		change = 0u - change;
	width_zoom_2 = balloon->bonus_1.width_zoom;
	change += width_zoom_2;
	if (change > 0xB000u)
	{
		balloon->bonus_1.width_zoom = 0xB000u;
		at_limit = 1u;
		return at_limit;
	}
	if (change >= 0x4000u)
	{
		balloon->bonus_1.width_zoom = change;
		at_limit = 0u;
		return at_limit;
	}
	balloon->bonus_1.width_zoom = 0x4000u;
	at_limit = 1u;
	return at_limit;
}

/* Bonus 1: grows or shrinks the balloon's height by its speed, between 2000 and B000 (carry: at a
   limit). */
uint32_t bonus_1_stretch_height(struct object *object)
{
	uint32_t at_limit = 0;
	uint16_t change = 0;
	struct object *balloon = NULL;
	uint16_t scaled_growth = 0;
	struct object *saved_balloon = NULL;
	uint16_t growth = 0, height_zoom = 0, old_height_zoom = 0;

	saved_balloon = object;
	growth = object->bonus_1.growth;
	scaled_growth = growth;
	height_zoom = object->bonus_1.height_zoom;
	scaled_growth = ((((uint32_t)height_zoom * height_zoom) >> 16) * scaled_growth) >> 16;
	change = scaled_growth;
	balloon = saved_balloon;
	if (ram.balloon_growing == 0u)
		change = 0u - change;
	old_height_zoom = balloon->bonus_1.height_zoom;
	change += old_height_zoom;
	if (change > 0xB000u)
	{
		balloon->bonus_1.height_zoom = 0xB000u;
		at_limit = 1u;
		return at_limit;
	}
	if (change >= 0x2000u)
	{
		balloon->bonus_1.height_zoom = change;
		at_limit = 0u;
		return at_limit;
	}
	balloon->bonus_1.height_zoom = 0x2000u;
	at_limit = 1u;
	return at_limit;
}

/* Bonus 1: runs a player's balloon by its flight (field 43): flying off, or popped. */
void bonus_1_flight(struct object *object)
{
	uint8_t flight = 0;

	flight = object->bonus_1.flight;
	switch ((int8_t)(uint8_t)((uint32_t)flight << 1))
	{
	case 0:
		bonus_1_fly(object);
		return;
	case 2:
		bonus_1_popped(object);
		return;
	}
}

/* Bonus 1: runs a flying balloon by its step (field 44). */
void bonus_1_fly(struct object *object)
{
	uint8_t flight_step = 0;

	flight_step = object->bonus_1.flight_step;
	switch ((int8_t)(uint8_t)((uint32_t)flight_step << 1))
	{
	case 0:
		bonus_1_take_off(object);
		return;
	case 2:
		bonus_1_lift_off(object);
		return;
	case 4:
		bonus_1_speed_up(object);
		return;
	case 6:
		bonus_1_rise(object);
		return;
	}
}

/* Bonus 1: a balloon's flight starts: the player holds on to it. */
void bonus_1_take_off(struct object *object)
{
	uint8_t animation = 0;
	struct object *blower = NULL, *flyer = NULL, *middle_part_object = NULL;
	uint8_t in_game = 0, flight_step = 0;
	struct object *flyer_2 = NULL, *middle_part = NULL, *blower_2 = NULL;

	flyer_2 = OBJECT(object->bonus_1.flyer);
	flyer = flyer_2;
	flyer->flags = 0x80u;
	animation = 0x83u;
	in_game = object->bonus_1.in_game;
	if (in_game == 0u)
		animation = 0xABu;
	flyer->animation = animation;
	middle_part = OBJECT(object->bonus_1.middle_part);
	middle_part_object = middle_part;
	middle_part_object->animation = 0x83u;
	blower_2 = OBJECT(object->bonus_1.blower);
	blower = blower_2;
	blower->kind = 0xAu;
	blower->animation = 0x8Fu;
	object->bonus_1.lift_time = 0x20u;
	flight_step = object->bonus_1.flight_step;
	object->bonus_1.flight_step = flight_step + 1u;
}

/* Bonus 1: the player and its balloon start rising. */
void bonus_1_lift_off(struct object *object)
{
	struct object *flyer = NULL;
	uint8_t lift_time = 0, flight_step = 0;
	uint16_t z_speed = 0;
	struct object *flyer_2 = NULL;

	object->z_speed = 0xA0;
	lift_time = object->bonus_1.lift_time;
	object->bonus_1.lift_time = lift_time - 1u;
	if (lift_time == 1u)
	{
		flyer_2 = OBJECT(object->bonus_1.flyer);
		flyer = flyer_2;
		z_speed = object->z_speed;
		flyer->z_speed = z_speed;
		flight_step = object->bonus_1.flight_step;
		object->bonus_1.flight_step = flight_step + 1u;
	}
}

/* Bonus 1: the flying player and balloon rise faster. */
void bonus_1_speed_up(struct object *object)
{
	struct object *flyer = NULL;
	uint8_t flight_step = 0;
	uint16_t z_speed = 0, z_speed_2 = 0;
	struct object *flyer_2 = NULL;

	z_speed = object->z_speed;
	object->z_speed = z_speed + 8u;
	flyer_2 = OBJECT(object->bonus_1.flyer);
	flyer = flyer_2;
	z_speed_2 = flyer->z_speed;
	flyer->z_speed = z_speed_2 + 8u;
	flight_step = object->bonus_1.flight_step;
	object->bonus_1.flight_step = flight_step + 1u;
}

/* Bonus 1: the flying player and balloon rise faster; an absent player's balloon pops on the way up, and
   one past the top is gone. */
void bonus_1_rise(struct object *object)
{
	struct object *flyer = NULL;
	uint8_t in_game = 0, flown_count = 0;
	uint16_t z_speed = 0, z_speed_2 = 0, z = 0, z_2 = 0, flyer_3 = 0;
	struct object *flyer_2 = NULL;

	z_speed = object->z_speed;
	object->z_speed = z_speed + 8u;
	flyer_2 = OBJECT(object->bonus_1.flyer);
	flyer = flyer_2;
	z_speed_2 = flyer->z_speed;
	flyer->z_speed = z_speed_2 + 8u;
	in_game = object->bonus_1.in_game;
	if (in_game == 0u)
	{
		z = object->z;
		if (z > 0x80u)
		{
			object->bonus_1.flight = 1u;
			object->bonus_1.flight_step = 0u;
		}
	}
	z_2 = object->z;
	if (z_2 > 0x180u)
	{
		object->flags = 0u;
		flyer_3 = object->bonus_1.flyer;
		mem_write8(flyer_3, 0u);
		flown_count = io_read8(dream_wave_step);
		io_write8(dream_wave_step, flown_count + 1u);
	}
}

/* Bonus 1: runs a popped balloon by its step (field 44); never seen in the scenarios. */
void bonus_1_popped(struct object *object)
{
	uint8_t flight_step = 0, popped_flags = 0;

	flight_step = object->bonus_1.flight_step;
	switch ((int8_t)(uint8_t)((uint32_t)flight_step << 1))
	{
	case 0:
		bonus_1_pop(object);
		break;
	case 2:
		bonus_1_fall(object);
		break;
	case 4:
		bonus_1_lie(object);
		break;
	case 6:
		bonus_1_fall_done();
		break;
	}
	popped_flags = object->animation_flags;
	if ((popped_flags & 1u) != 0u)
		object->flags = 0u;
}

/* Bonus 1: the balloon pops (sound 6C00) and the player falls. */
void bonus_1_pop(struct object *object)
{
	uint16_t command = 0;
	struct object *flyer = NULL;
	uint8_t attributes = 0, flight_step = 0;
	struct object *flyer_2 = NULL;

	command = 0x6C00u;
	vector_queue_sound(command);
	object->kind = 0x90u;
	object->animation = 0x93u;
	object->z_speed = 0;
	flyer_2 = OBJECT(object->bonus_1.flyer);
	flyer = flyer_2;
	flyer->kind = 0x80u;
	attributes = flyer->attributes;
	flyer->attributes = attributes | 0x40u;
	flyer->animation = 0x8Du;
	flight_step = object->bonus_1.flight_step;
	object->bonus_1.flight_step = flight_step + 1u;
}

/* Bonus 1: the popped balloon's player falls to the floor and lands. */
void bonus_1_fall(struct object *object)
{
	uint32_t landed = 0;
	struct object *balloon = NULL, *flyer_object = NULL;
	struct object *saved_balloon = NULL;
	uint8_t flight_step = 0;
	struct object *flyer = NULL, *flyer_2 = NULL;

	flyer = OBJECT(object->bonus_1.flyer);
	saved_balloon = object;
	object = flyer;
	landed = vector_apply_gravity(object);
	balloon = saved_balloon;
	if (landed)
	{
		flyer_2 = OBJECT(balloon->bonus_1.flyer);
		flyer_object = flyer_2;
		flyer_object->animation = 0x8Eu;
		balloon->bonus_1.lie_time = 0x60u;
		flight_step = balloon->bonus_1.flight_step;
		balloon->bonus_1.flight_step = flight_step + 1u;
	}
}

/* Bonus 1: the fallen player lies for 96 frames. */
void bonus_1_lie(struct object *object)
{
	uint8_t lie_time = 0, flight_step = 0;

	lie_time = object->bonus_1.lie_time;
	object->bonus_1.lie_time = lie_time - 1u;
	if (lie_time == 1u)
	{
		flight_step = object->bonus_1.flight_step;
		object->bonus_1.flight_step = flight_step + 1u;
	}
}

/* Bonus 1: counts the fallen player as gone. */
void bonus_1_fall_done(void)
{
	uint8_t flown_count = 0;

	flown_count = io_read8(dream_wave_step);
	io_write8(dream_wave_step, flown_count + 1u);
}

/* Bonus 1: whether a player's balloon has grown past its limit (carry). */
uint32_t bonus_1_any_balloon_full(void)
{
	uint32_t balloon_full = 0;
	struct object *balloon = NULL;
	uint8_t balloon_count = 0;
	uint8_t balloons_left = 0;
	uint16_t size = 0;

	balloon = OBJECT_NUMBER(0);
	balloon_count = 4u;
	do
	{
		size = balloon->bonus_1.size;
		if (size >= 0x1A0u)
		{
			balloon_full = 1u;
			return balloon_full;
		}
		balloon = AFTER(balloon, 2);
		balloons_left = balloon_count;
		balloon_count = balloons_left - 1u;
	} while (balloons_left != 1u);
	balloon_full = 0u;
	return balloon_full;
}

/* The bonuses' timer: counts a frame down (carry when the time is up). */
uint32_t bonus_timer_tick(void)
{
	uint32_t time_up = 0, half_carry = 0;
	uint8_t frames = 0, seconds = 0;
	uint8_t old_frames = 0, old_seconds = 0;

	old_frames = ram.bonus_frames;
	frames = old_frames;
	if (old_frames == 0u)
	{
		ram.bonus_frames = frames;
		old_seconds = ram.bonus_seconds;
		seconds = old_seconds;
		if (old_seconds == 0u)
		{
			ram.bonus_draw_x = 0xE0u;
			ram.bonus_draw_y = 0xB8u;
			bonus_draw_timer();
			time_up = 1u;
			return time_up;
		}
		half_carry = ((uint8_t)(seconds ^ 0x99u ^ (seconds - 0x67u)) >> 4) & 1u;
		time_up = (uint8_t)(seconds - 0x67u) < seconds;
		ram.bonus_seconds = konami_daa((uint8_t)(seconds - 0x67u), half_carry, time_up);
		ram.bonus_frames = 0x98u;
		time_up = 0u;
		return time_up;
	}
	half_carry = ((uint8_t)(frames ^ 0x99u ^ (frames - 0x67u)) >> 4) & 1u;
	time_up = (uint8_t)(frames - 0x67u) < frames;
	frames = konami_daa((uint8_t)(frames - 0x67u), half_carry, time_up);
	if (frames == 0u)
	{
		ram.bonus_frames = frames;
		old_seconds = ram.bonus_seconds;
		seconds = old_seconds;
		if (old_seconds == 0u)
		{
			ram.bonus_draw_x = 0xE0u;
			ram.bonus_draw_y = 0xB8u;
			bonus_draw_timer();
			time_up = 1u;
			return time_up;
		}
		half_carry = ((uint8_t)(seconds ^ 0x99u ^ (seconds - 0x67u)) >> 4) & 1u;
		time_up = (uint8_t)(seconds - 0x67u) < seconds;
		ram.bonus_seconds = konami_daa((uint8_t)(seconds - 0x67u), half_carry, time_up);
		ram.bonus_frames = 0x98u;
		time_up = 0u;
		return time_up;
	}
	half_carry = ((uint8_t)(frames ^ 0x99u ^ (frames - 0x67u)) >> 4) & 1u;
	time_up = (uint8_t)(frames - 0x67u) < frames;
	frames = konami_daa((uint8_t)(frames - 0x67u), half_carry, time_up);
	if (frames != 0u)
	{
		ram.bonus_frames = frames;
		time_up = 0u;
		return time_up;
	}
	ram.bonus_frames = frames;
	old_seconds = ram.bonus_seconds;
	seconds = old_seconds;
	if (old_seconds == 0u)
	{
		ram.bonus_draw_x = 0xE0u;
		ram.bonus_draw_y = 0xB8u;
		bonus_draw_timer();
		time_up = 1u;
		return time_up;
	}
	half_carry = ((uint8_t)(seconds ^ 0x99u ^ (seconds - 0x67u)) >> 4) & 1u;
	time_up = (uint8_t)(seconds - 0x67u) < seconds;
	ram.bonus_seconds = konami_daa((uint8_t)(seconds - 0x67u), half_carry, time_up);
	ram.bonus_frames = 0x98u;
	time_up = 0u;
	return time_up;
}

/* Does nothing: the bonuses' timer is not drawn (the drawing after it, unused_bonus_draw_timer_digits,
   nothing calls). */
void bonus_draw_timer(void)
{
}

/* Unused: would draw the bonus timer's 4 digits as sprites (kind 0E, animations B0-B9). */
void unused_bonus_draw_timer_digits(void)
{
	uint8_t a = 0, digit_x_low = 0;
	struct object *object = NULL;
	uint8_t digit_count = 0;
	uint8_t digits_left = 0, seconds_tens = 0;
	uint16_t digit_x = 0, next_digit_x = 0, digit_z = 0, x_before_gap = 0, x_after_gap = 0;

	object = OBJECT_NUMBER(9);
	digit_count = 4u;
	do
	{
		object->flags = 0x80u;
		object->kind = 0xEu;
		digit_x = ram.bonus_draw_x;
		digit_x_low = (uint8_t)digit_x;
		a = (uint8_t)(digit_x >> 8);
		object->x = ((uint32_t)a << 8) | (digit_x_low & 0xFFu);
		next_digit_x = (((uint32_t)a << 8) | (digit_x_low & 0xFFu)) + 0x10u;
		ram.bonus_draw_x = next_digit_x;
		object->y = 0xA0u;
		digit_z = ram.bonus_draw_y;
		object->z = digit_z;
		if (digit_count == 3u)
		{
			x_before_gap = ram.bonus_draw_x;
			x_after_gap = x_before_gap + 8u;
			ram.bonus_draw_x = x_after_gap;
		}
		object = AFTER(object, 1);
		digits_left = digit_count;
		digit_count = digits_left - 1u;
	} while (digits_left != 1u);
	object = OBJECT_NUMBER(9);
	seconds_tens = (((ram.bonus_seconds >> 1) >> 1) >> 1) >> 1;
	a = seconds_tens;
	if (seconds_tens == 0u)
		object->flags = 0u;
	object->animation = a - 0x50u;
	object = AFTER(object, 1);
	object->animation = (ram.bonus_seconds & 0xFu) - 0x50u;
	object = AFTER(object, 1);
	object->animation = ((((ram.bonus_frames >> 1) >> 1) >> 1) >> 1) - 0x50u;
	AFTER(object, 1)->animation = (ram.bonus_frames & 0xFu) - 0x50u;
}

/* Does nothing: the sign that would go with bonus 1 (unused_bonus_1_put_sign, right after it) is not
   put. */
void bonus_1_draw_sign(void)
{
}

/* Unused: would put a kind 0E sign (animation 8F) at the given place. */
void unused_bonus_1_put_sign(void)
{
	uint16_t sign_x = 0, sign_z = 0;

	OBJECT_NUMBER(8)->flags = 0x80u;
	OBJECT_NUMBER(8)->kind = 0xEu;
	OBJECT_NUMBER(8)->animation = 0x8Fu;
	sign_x = ram.bonus_draw_x;
	OBJECT_NUMBER(8)->x = sign_x;
	OBJECT_NUMBER(8)->y = 0xA0u;
	sign_z = ram.bonus_draw_y;
	OBJECT_NUMBER(8)->z = sign_z;
}

/* Bonus 1: puts each player's balloon and its three parts (the character blowing, the part between and
   the one that flies with it), the absent players' in their own look. */
void bonus_1_put_players(void)
{
	uint8_t player_number = 0, zoom_x = 0, zoom_y = 0;
	uint16_t record_number = 0;
	struct object *balloon = NULL, *default_object = NULL, *object = NULL, *placed_part = NULL, *player_object = NULL;
	uint8_t player_or_object_low = 0, saved_player_object_high = 0;
	uint8_t in_game = 0, in_game_2 = 0, in_game_3 = 0, player_in_game = 0;
	uint16_t flyer = 0;

	balloon = OBJECT_NUMBER(0);
	player_number = 0u;
	do
	{
		player_or_object_low = player_number;
		record_number = (uint32_t)player_number << 8;
		object = bonus_put_placement(balloon, record_number);
		in_game = balloon->bonus_1.in_game;
		if (in_game == 0u)
		{
			record_number = 0x1000u;
			object = bonus_put_placement(balloon, record_number);
		}
		object->flags = object->flags;
		balloon->timer = 1u;
		zoom_x = 0x40u;
		in_game_2 = balloon->bonus_1.in_game;
		if (in_game_2 == 0u)
			zoom_x = 0xB0u;
		balloon->zoom_x = zoom_x;
		balloon->bonus_1.width_zoom = (balloon->bonus_1.width_zoom & 0xFFu) | 0xB000u;
		zoom_y = 0x40u;
		in_game_3 = balloon->bonus_1.in_game;
		if (in_game_3 == 0u)
			zoom_y = 0xB0u;
		balloon->zoom_y = zoom_y;
		balloon->bonus_1.height_zoom = (balloon->bonus_1.height_zoom & 0xFFu) | 0xB000u;
		balloon = AFTER(balloon, 2);
		player_number = player_or_object_low + 1u;
	} while (player_number != 4u);
	player_object = OBJECT_NUMBER(0);
	ram.balloon_player_number = 0u;
	do
	{
		ram.balloon_part = 0u;
		do
		{
			record_number = (uint32_t)(uint8_t)((((uint32_t)ram.balloon_part << 1) << 1) + ram.balloon_player_number + 4u) << 8;
			placed_part = bonus_put_placement(player_object, record_number);
			player_in_game = player_object->bonus_1.in_game;
			if (player_in_game == 0u)
			{
				saved_player_object_high = ADDRESS(player_object) >> 8;
				player_or_object_low = (uint8_t)ADDRESS(player_object);
				default_object = placed_part;
				record_number = (uint32_t)(uint8_t)(0x11u + ram.balloon_part) << 8;
				placed_part = bonus_put_placement(default_object, record_number);
				player_object = OBJECT(((uint32_t)saved_player_object_high << 8) | player_or_object_low);
			}
			mem_write16(ADDRESS(player_object) + (int8_t)(((uint32_t)ram.balloon_part << 1) + 0x33u), ADDRESS(placed_part));
			ram.balloon_part++;
		} while (ram.balloon_part != 3u);
		flyer = player_object->bonus_1.flyer;
		mem_write8(flyer, 0u);
		player_object = AFTER(player_object, 2);
		ram.balloon_player_number++;
	} while (ram.balloon_player_number != 4u);
}

/* The bonuses: puts the given record of bonus_placements (its object, or the caller's where it says
   FFFF; its kind, animation, x and height, FFFF keeping the old one) and hands back the object. */
struct object *bonus_put_placement(struct object *default_object, uint16_t record_number)
{
	uint8_t coordinate_high = 0, coordinate_low = 0;
	uint16_t placement = 0, record_cursor = 0;
	struct object *placed = NULL;
	uint16_t placement_record = 0, kind_cursor = 0, kind = 0, x_cursor = 0, new_x = 0, z = 0;
	uint32_t kind_halfword = 0;

	placement_record = bonus_placements[(int8_t)((uint8_t)((uint32_t)(record_number >> 8) << 1)) / 2];
	record_cursor = placement_record + 2u;
	placed = OBJECT(PLACEMENT(placement_record)->object);
	if (ADDRESS(placed) == 0xFFFFu)
		placed = default_object;
	placed->flags |= 0x80u;
	kind_cursor = record_cursor;
	kind = PLACEMENT(kind_cursor - 0x2u)->kind;
	kind_halfword = ((uint32_t)(kind >> 8) << 8) | (uint8_t)(kind | 0x80u);
	placed->kind = (uint8_t)(kind_halfword >> 8u);
	placed->animation = (uint8_t)kind_halfword;
	x_cursor = kind_cursor + 2u;
	placement = x_cursor + 2u;
	new_x = PLACEMENT(x_cursor - 0x4u)->x;
	coordinate_high = (uint8_t)(new_x >> 8);
	coordinate_low = (uint8_t)new_x;
	if ((uint16_t)(((uint32_t)coordinate_high << 8) | coordinate_low) != 0xFFFFu)
		placed->x = ((uint32_t)coordinate_high << 8) | coordinate_low;
	placed->y = 0xB0u;
	z = PLACEMENT(placement - 0x6u)->z;
	coordinate_high = (uint8_t)(z >> 8);
	coordinate_low = (uint8_t)z;
	if ((uint16_t)(((uint32_t)coordinate_high << 8) | coordinate_low) != 0xFFFFu)
		placed->z = ((uint32_t)coordinate_high << 8) | coordinate_low;
	return placed;
}

/* Bonus 1: copies each player in the game's newly pressed controls into its bonus record. */
void bonus_1_take_presses(void)
{
	uint16_t bonus_player = 0;
	struct object *balloon = NULL;
	uint8_t player_counter = 0;
	uint8_t in_game = 0;
	struct byte_variable *controls_pressed = NULL;

	balloon = OBJECT_NUMBER(0);
	player_counter = 0u;
	do
	{
		in_game = balloon->bonus_1.in_game;
		if (in_game != 0u)
		{
			bonus_player = bonus_1_player_records[(int8_t)((uint8_t)((uint32_t)player_counter << 1)) / 2];
			controls_pressed = BYTE_VARIABLE(BONUS_PLAYER(bonus_player)->controls_pressed);
			BYTE_VARIABLE(BONUS_PLAYER(bonus_player)->presses)->value = controls_pressed->value;
		}
		balloon = AFTER(balloon, 2);
		player_counter = player_counter + 1u;
	} while (player_counter != 4u);
}

/* Bonus 1: gives each absent player a press rate (frames between presses) for its balloon to blow by
   itself. */
void bonus_1_set_absent_rates(void)
{
	struct object *player_object = NULL;
	uint8_t player_counter = 0, record_index = 0;
	uint8_t player_in_game = 0, press_rate = 0;
	uint16_t object = 0;

	ram.absent_player_seen = 0u;
	player_counter = 0u;
	record_index = ram.random_number & 3u;
	do
	{
		object = BONUS_PLAYER(bonus_1_player_records[record_index & 0x7Fu])->object;
		player_object = OBJECT(object);
		player_in_game = player_object->bonus_1.in_game;
		if (player_in_game == 0u)
		{
			if (ram.absent_player_seen == 0u)
			{
				ram.absent_player_seen++;
				player_object->bonus_1.press_rate = 0u;
			}
			else
				player_object->bonus_1.press_rate = player_counter + record_index;
		}
		press_rate = player_object->bonus_1.press_rate;
		player_object->bonus_1.press_rate = press_rate + 5u;
		record_index = (record_index + 1u) & 3u;
		player_counter = player_counter + 1u;
	} while (player_counter != 4u);
}

/* Bonus 1: the absent players press by themselves, one press each so many frames. */
void bonus_1_absent_presses(void)
{
	uint16_t bonus_player = 0;
	struct object *balloon = NULL;
	uint8_t player_counter = 0;
	uint8_t in_game = 0, press_wait = 0, press_wait_2 = 0, press_rate = 0;

	balloon = OBJECT_NUMBER(0);
	player_counter = 0u;
	do
	{
		in_game = balloon->bonus_1.in_game;
		if (in_game == 0u)
		{
			bonus_player = bonus_1_player_records[(int8_t)((uint8_t)((uint32_t)player_counter << 1)) / 2];
			press_wait = balloon->bonus_1.press_wait;
			if (press_wait != 0u)
			{
				BYTE_VARIABLE(BONUS_PLAYER(bonus_player)->presses)->value = 0u;
				press_wait_2 = balloon->bonus_1.press_wait;
				balloon->bonus_1.press_wait = press_wait_2 - 1u;
			}
			else
			{
				BYTE_VARIABLE(BONUS_PLAYER(bonus_player)->presses)->value = 0x10u;
				press_rate = balloon->bonus_1.press_rate;
				balloon->bonus_1.press_wait = press_rate;
			}
		}
		balloon = AFTER(balloon, 2);
		player_counter = player_counter + 1u;
	} while (player_counter != 4u);
}

/* Bonus 1: plays the press sound (2900) when a player in the game presses, at most once each 32 frames. */
void bonus_1_press_sound(void)
{
	uint8_t presses = 0;
	uint16_t command = 0, player_records_place = 0, record = 0;
	uint8_t player_counter = 0;
	uint8_t frames_since_sound = 0, counted_frames = 0, slot_in_game = 0, waited_frames = 0, old_waited_frames = 0;

	frames_since_sound = io_read8(dream_wave_size);
	if ((int8_t)frames_since_sound >= 0)
	{
		counted_frames = io_read8(dream_wave_size);
		io_write8(dream_wave_size, counted_frames + 1u);
	}
	presses = 0u;
	player_counter = 0u;
	player_records_place = bonus_1_player_records_ADDRESS;
	do
	{
		record = BONUS_PLAYER_RECORD(player_records_place);
		slot_in_game = BONUS_PLAYER_RECORD_8(player_records_place + 0x3Eu);
		if (slot_in_game != 0u)
			presses |= BYTE_VARIABLE(BONUS_PLAYER(record)->presses)->value;
		player_records_place += 2u;
		player_counter = player_counter + 1u;
	} while (player_counter != 4u);
	if ((presses & 0x3Fu) != 0u)
	{
		waited_frames = io_read8(dream_wave_size);
		if (waited_frames > 0x20u)
		{
			old_waited_frames = io_read8(dream_wave_size);
			io_write8(dream_wave_size, 0u);
			command = 0x2900u;
			vector_queue_sound(command);
		}
	}
}

/* Bonus 1: marks each player's object with whether the player is in the game. */
void bonus_mark_players_in_game(void)
{
	uint8_t player_bit = 0, players_left = 0;
	struct object *balloon = NULL;
	uint8_t in_game = 0, players_left_before = 0;

	balloon = OBJECT_NUMBER(0);
	player_bit = 1u;
	players_left = 4u;
	do
	{
		balloon->bonus_1.in_game = 0u;
		if ((player_bit & ram.players_playing) != 0u)
		{
			in_game = balloon->bonus_1.in_game;
			balloon->bonus_1.in_game = in_game + 1u;
		}
		player_bit = (uint32_t)player_bit << 1;
		balloon = AFTER(balloon, 2);
		players_left_before = players_left;
		players_left = players_left_before - 1u;
	} while (players_left_before != 1u);
}

/* Bonus 1: has the 4 players' objects drawn zoomed (by their balloon's size). */
uint16_t bonus_1_zoom_players(void)
{
	uint8_t flags = 0, players_left = 0;
	uint16_t d = 0;
	struct object *object = NULL;
	uint8_t players_left_before = 0;

	object = OBJECT_NUMBER(0);
	players_left = 4u;
	do
	{
		flags = object->flags | 0x10u;
		object->flags = flags;
		object = AFTER(object, 2);
		players_left_before = players_left;
		players_left = players_left_before - 1u;
	} while (players_left_before != 1u);
	d = ((uint32_t)flags << 8) | players_left;
	return d;
}

/* The bonuses' introduction: runs the camera's pan by its step; carry when it is over. */
uint32_t bonus_pan(void)
{
	uint16_t player_counters = 0;

	switch ((int8_t)(uint8_t)((uint32_t)ram.step_subphase << 1))
	{
	case 0:
		player_counters = (uint16_t)leftover_y;
		return bonus_pan_start(PLAYER_COUNTERS(player_counters));
	case 2:
		return bonus_pan_up();
	}
	unreachable();
}

/* The bonuses' introduction: shows the title's object and starts the camera's pan. */
uint32_t bonus_pan_start(struct player_counters *player_counters)
{
	uint32_t pan_done = 0;

	player_counters->seconds = 0x80u;
	ACROSS16(AFTER(player_counters, 2)->gauge_delay, 0) = 0x70u;
	AFTER(player_counters, 1)->gauge_step = 0x20u;
	ram.step_subphase++;
	pan_done = 0u;
	return pan_done;
}

/* The bonuses' introduction: pans the view up 3 a frame, the backdrop rising with it, until it has gone
   round (carry). */
uint32_t bonus_pan_up(void)
{
	uint32_t pan_done = 0;
	uint16_t scroll_y_read = 0, old_scroll_y = 0;

	OBJECT_NUMBER(8)->z_speed = 0x300;
	scroll_y_read = ram.layer_a_scroll_y;
	old_scroll_y = scroll_y_read;
	ram.layer_a_scroll_y = old_scroll_y + 3u;
	if (old_scroll_y <= (uint16_t)(old_scroll_y + 3u))
	{
		pan_done = 0u;
		return pan_done;
	}
	ram.layer_a_scroll_y = 0u;
	OBJECT_NUMBER(8)->z_speed = 0;
	OBJECT_NUMBER(8)->z = 0xCFu;
	OBJECT_NUMBER(8)->animation_flags = 0x80u;
	ram.step_subphase = 0u;
	pan_done = 1u;
	return pan_done;
}

/* The bonuses' introduction: shows the press hints in turn, one pair after the other with a gap between. */
void bonus_blink_hints(void)
{
	uint16_t step_table = 0;

	step_table = bonus_hint_blink_steps_ADDRESS;
	switch ((int8_t)(uint8_t)((((uint8_t)ram.frame_count & 0x60u) >> 5) << 1))
	{
	case 0:
	case 4:
		bonus_hide_hints();
		return;
	case 2:
		bonus_show_hints_1(OBJECT(step_table));
		return;
	case 6:
		bonus_show_hints_2(OBJECT(step_table));
		return;
	}
}

/* The bonuses' introduction: hides the press hints. */
void bonus_hide_hints(void)
{
	OBJECT_NUMBER(9)->flags = 0u;
	OBJECT_NUMBER(10)->flags = 0u;
}

/* The bonuses' introduction: shows the first pair of press hints. */
void bonus_show_hints_1(struct object *default_object)
{
	uint16_t record_number = 0;
	struct object *object = NULL;

	record_number = 0x1500u;
	object = bonus_put_placement(default_object, record_number);
	object->flags = 0x80u;
	record_number = 0x1600u;
	object = bonus_put_placement(default_object, record_number);
	object->flags = 0x80u;
	object->attributes = 0x20u;
}

/* The bonuses' introduction: shows the second pair of press hints. */
void bonus_show_hints_2(struct object *default_object)
{
	uint16_t record_number = 0;
	struct object *object = NULL;

	record_number = 0x1700u;
	object = bonus_put_placement(default_object, record_number);
	object->flags = 0x80u;
	record_number = 0x1800u;
	object = bonus_put_placement(default_object, record_number);
	object->flags = 0x80u;
	object->attributes = 0x20u;
}

/* The bonuses: puts bonus_placements' record 25 (kind 0E animation 48) back when its object is off. */
void bonus_keep_backdrop(void)
{
	uint16_t record_number = 0;
	struct object *backdrop = NULL, *object = NULL;

	backdrop = OBJECT(mem_read16(bonus_placements[25]));
	if (backdrop->flags != 0u)
		return;
	record_number = 0x1900u;
	object = bonus_put_placement(backdrop, record_number);
	object->flags = 0x80u;
}

/* The bonuses' introduction: shows the bonus' title by its step: a wait, then the title and its sound. */
void bonus_title(uint16_t bonus_number)
{
	uint16_t step_table = 0;
	uint8_t title_step = 0;

	step_table = bonus_title_steps_ADDRESS;
	title_step = io_read8(bonus_title_step);
	switch ((int8_t)(uint8_t)((uint32_t)title_step << 1))
	{
	case 0:
		bonus_title_wait();
		return;
	case 2:
		bonus_title_show(step_table, bonus_number);
		return;
	case 4:
		bonus_title_done();
		return;
	}
}

/* The bonuses' introduction: waits 192 frames before the title. */
void bonus_title_wait(void)
{
	uint8_t title_step = 0;

	io_write16(bonus_title_frames, 0xC0u);
	title_step = io_read8(bonus_title_step);
	io_write8(bonus_title_step, title_step + 1u);
}

/* The bonuses' introduction: puts the given bonus' title and plays its voice. */
void bonus_title_show(uint16_t default_object, uint16_t bonus_number)
{
	uint8_t a = 0;
	uint16_t record_number = 0, voice = 0, y = 0;
	uint8_t bonus_index = 0;
	uint8_t title_step = 0;
	uint16_t title_frames_left = 0;

	a = (uint8_t)(bonus_number >> 8);
	title_frames_left = io_read16(bonus_title_frames);
	io_write16(bonus_title_frames, title_frames_left - 1u);
	if (title_frames_left != 1u)
		return;
	bonus_index = a;
	record_number = (uint32_t)(uint8_t)(a + 0x1Au) << 8;
	y = ADDRESS(bonus_put_placement(OBJECT(default_object), record_number));
	leftover_y = y;
	OBJECT(leftover_y)->flags = 0x80u;
	voice = bonus_intro_sounds[bonus_index & 0x7Fu];
	vector_queue_sound(voice);
	title_step = io_read8(bonus_title_step);
	io_write8(bonus_title_step, title_step + 1u);
}

/* The bonuses' introduction: the title is up (nothing more to do). */
void bonus_title_done(void)
{
}

/* The bonuses' end: each player in first place gets 20 health, up to the full 40. */
uint16_t bonus_reward_winners(uint16_t step_offset_and_b)
{
	uint8_t health = 0;
	struct byte_variable *health_address = NULL;
	struct object *box = NULL;
	uint8_t saved_state_offset = 0, boxes_to_check = 0;
	uint8_t look = 0, place = 0, no_points = 0, boxes_left = 0;

	saved_state_offset = step_offset_and_b >> 8;
	box = OBJECT_NUMBER(14);
	health_address = BYTE_VARIABLE(0x49D2u);
	boxes_to_check = 4u;
	do
	{
		look = box->bonus_results.look;
		if (look == 3u)
		{
			place = box->bonus_results.place;
			if (place == 1u)
			{
				no_points = box->bonus_results.no_points;
				if (no_points == 0u)
				{
					health = health_address->value + 0x14u;
					if (health > 0x28u)
						health = 0x28u;
					health_address->value = health;
				}
			}
		}
		box = AFTER(box, 2);
		health_address = AFTER(health_address, 8);
		boxes_left = boxes_to_check;
		boxes_to_check = boxes_left - 1u;
	} while (boxes_left != 1u);
	step_offset_and_b = (step_offset_and_b & 0xFFu) | ((uint32_t)saved_state_offset << 8);
	return step_offset_and_b;
}
