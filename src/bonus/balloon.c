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
	uint16_t flags_and_players_left = 0;

	ram.bonus_draw_x = 0x7Cu;
	ram.bonus_draw_y = 0x98u;
	ram.portrait_animation = 0x10u;
	bonus_show_player_portraits();
	flags_and_players_left = bonus_1_zoom_players();
	switch ((int8_t)(uint8_t)((uint32_t)ram.scene_state << 1))
	{
	case 0:
		bonus_1_contest_start();
		return;
	case 2:
		bonus_1_contest_play();
		return;
	case 4:
		bonus_1_finish((uint8_t)flags_and_players_left);
		return;
	}
}

/* Runs bonus 2's contest by its state (from 3 on): the players' set up, the countdown, the yelling, the
   results and the end. */
void bonus_2_contest(void)
{
	uint8_t state_number = 0;

	state_number = ram.bonus_2_state;
	if ((int8_t)state_number < 3)
	{
		state_number = 3u;
		ram.bonus_2_state = 3u;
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

	state = wrestler_check_hit(object, (uint8_t)state);
	switch ((int8_t)(uint8_t)((uint32_t)object->state << 1))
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
	uint8_t bonus_number = 0;

	bonus_number = 0u;
	bonus_title(bonus_number);
	switch ((int8_t)(uint8_t)((uint32_t)ram.scene_state << 1))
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
	switch ((int8_t)(uint8_t)((uint32_t)ram.bonus_2_state << 1))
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
	switch ((int8_t)(uint8_t)((uint32_t)object->state << 1))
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

	pan_done = bonus_pan();
	if (pan_done)
		ram.scene_state++;
}

/* Bonus 1's introduction: puts the players' bonus objects and shows the first player in the game alone
   in the middle, the others hidden. */
void bonus_1_intro_set_up(void)
{
	struct object *balloon = NULL, *placed_part = NULL;

	bonus_keep_backdrop();
	bonus_mark_players_in_game();
	bonus_1_put_players();
	balloon = OBJECT_NUMBER(0);
	ram.intro_player_number = 0u;
	ram.intro_player_shown = 0u;
	do
	{
		if (balloon->bonus_1.in_game == 0u || ram.intro_player_shown != 0u)
		{
			balloon->flags = 0u;
			mem_write8(balloon->bonus_1.flyer, 0u);
			mem_write8(balloon->bonus_1.middle_part, 0u);
			mem_write8(balloon->bonus_1.blower, 0u);
		}
		else
		{
			balloon->attributes = 0x30u;
			ram.bonus_1_intro_player = ram.intro_player_number;
			ram.intro_player_shown++;
			balloon->x = 0x9Cu;
			balloon->y = 0xE8u;
			balloon->z = 0x28u;
			placed_part = OBJECT(balloon->bonus_1.blower);
			placed_part->x = 0xAEu;
			placed_part->y = 0xE8u;
			placed_part->z = 0u;
			mem_write8(balloon->bonus_1.flyer, 0u);
			placed_part = OBJECT(balloon->bonus_1.middle_part);
			placed_part->x = 0xAEu;
			placed_part->y = 0xE8u;
			placed_part->z = 0u;
		}
		balloon = AFTER(balloon, 2);
		ram.intro_player_number++;
	} while (ram.intro_player_number != 4u);
	ram.scene_state++;
}

/* Bonus 1's introduction: the shown player blows its balloon by itself, a press every 4 frames, while
   the button hints blink. */
void bonus_1_intro_show_how(void)
{
	uint8_t player_number = 0;
	uint16_t bonus_player = 0, record = 0;
	struct object *player_balloon = NULL;
	uint16_t saved_bonus_player = 0;
	struct object *saved_player_balloon = NULL;

	bonus_blink_hints();
	bonus_player = bonus_1_player_records[(int8_t)((uint8_t)((uint32_t)ram.bonus_1_intro_player << 1)) / 2];
	player_balloon = OBJECT(BONUS_PLAYER(bonus_player)->object);
	player_balloon->flags |= 0x10u;
	BYTE_VARIABLE(BONUS_PLAYER(bonus_player)->presses)->value = 0u;
	if ((ram.frame_count & 3u) == 0u)
		BYTE_VARIABLE(BONUS_PLAYER(bonus_player)->presses)->value = 0x10u;
	saved_bonus_player = bonus_player;
	saved_player_balloon = player_balloon;
	bonus_1_press_sound();
	player_balloon = saved_player_balloon;
	record = saved_bonus_player;
	player_number = ram.bonus_1_intro_player;
	bonus_1_blow(player_balloon, record, player_number);
}

/* Bonus 1's contest, first state: runs its start by the sub-state. */
void bonus_1_contest_start(void)
{
	ram.portrait_animation = 0x10u;
	switch ((int8_t)(uint8_t)((uint32_t)ram.scene_substate << 1))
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
	ELEMENT(ram.bonus_1_presses, 0) = 0u;
	ELEMENT(ram.bonus_1_presses, 1) = 0u;
	ELEMENT(ram.bonus_1_presses, 2) = 0u;
	ELEMENT(ram.bonus_1_presses, 3) = 0u;
	ram.bonus_seconds = 0x10u;
	bonus_mark_players_in_game();
	bonus_1_set_absent_rates();
	bonus_1_put_players();
	ram.scene_countdown = 0x60u;
	ram.scene_substate++;
}

/* Bonus 1's contest: shows the READY sign for 96 frames while the balloons stay as they are. */
void bonus_1_contest_ready(void)
{
	uint8_t ready_frames = 0;

	bonus_show_ready();
	bonus_1_blow_all();
	ram.bonus_draw_x = 0xB8u;
	ram.bonus_draw_y = 0xB8u;
	bonus_1_draw_sign();
	ram.bonus_draw_x += 0x28u;
	bonus_draw_timer();
	ready_frames = ram.scene_countdown;
	ram.scene_countdown = ready_frames - 1u;
	if (ready_frames == 1u)
	{
		ram.scene_state++;
		ram.scene_substate = 0u;
	}
}

/* Bonus 1's contest, while it lasts: takes everyone's presses (the absent players' by their rates),
   blows the balloons and runs the sub-state. */
void bonus_1_contest_play(void)
{
	bonus_1_take_presses();
	bonus_1_absent_presses();
	bonus_1_blow_all();
	switch ((int8_t)(uint8_t)((uint32_t)ram.scene_substate << 1))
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

	music_command = 0x8900u;
	vector_queue_sound_unless_attract(music_command);
	ram.scene_substate++;
}

/* Bonus 1's contest: shows GO and counts the time down; when a balloon is full or the time is up, stops
   the balloons and keeps each player's result (from its balloon's size) for the ranking. */
void bonus_1_blow_until_done(void)
{
	uint32_t contest_over = 0;
	uint8_t animation = 0;
	struct object *balloon = NULL, *blower = NULL, *middle_part = NULL;
	uint8_t balloon_count = 0;
	uint8_t balloons_left = 0;
	uint16_t sign_x = 0, timer_x = 0, size = 0, size_over_minimum = 0;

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
		blower = OBJECT(balloon->bonus_1.blower);
		animation = 0x81u;
		if (balloon->bonus_1.in_game == 0u)
			animation = 0xA9u;
		blower->animation = animation;
		middle_part = OBJECT(balloon->bonus_1.middle_part);
		middle_part->animation = 0x81u;
		size = balloon->bonus_1.size;
		size_over_minimum = size - 0xA0u;
		balloon->type = size_over_minimum >> 2;
		balloon = AFTER(balloon, 2);
		balloons_left = balloon_count;
		balloon_count = balloons_left - 1u;
	} while (balloons_left != 1u);
	ram.scene_state++;
	ram.scene_substate = 0u;
}

/* Bonus 1's end: runs it by the sub-state: the music, the results, the small balloons topped up and the
   flight. */
void bonus_1_finish(uint8_t step_offset_and_b)
{
	uint8_t step_offset = 0;
	uint16_t step_and_carried = 0;

	step_offset = (uint32_t)ram.scene_substate << 1;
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
		step_and_carried = (step_offset_and_b & 0xFFu) | ((uint32_t)step_offset << 8);
		bonus_1_end(step_and_carried);
		return;
	}
}

/* Bonus 1's end: starts the results' music (sound 8800). */
void bonus_1_finish_music(void)
{
	uint16_t music_command = 0;

	music_command = 0x8800u;
	vector_queue_sound_unless_attract(music_command);
	ram.scene_substate++;
}

/* Bonus 1's end: shows the results; when they are done, marks the players whose balloon is too small and
   gives each a wait before its flight by its place. */
void bonus_1_results(void)
{
	uint32_t results_done = 0;
	uint8_t animation = 0;
	uint16_t places = 0, wait_place = 0;
	struct object *balloon = NULL, *blower = NULL, *middle_part_object = NULL;
	uint8_t player_counter = 0;
	uint16_t saved_wait_place = 0;
	uint16_t size = 0;
	struct byte_variable *place_address = NULL;

	results_done = bonus_results();
	if (results_done == 0u)
		return;
	balloon = OBJECT_NUMBER(0);
	places = ADDRESS(&ram.results_places);
	wait_place = ADDRESS(&ram.bonus_1_flight_waits);
	player_counter = 0u;
	do
	{
		balloon->bonus_1.flight = 0u;
		balloon->bonus_1.flight_step = 0u;
		balloon->bonus_1.too_small = 0u;
		size = balloon->bonus_1.size;
		if (size <= 0x160u)
		{
			balloon->bonus_1.too_small++;
			saved_wait_place = wait_place;
			blower = OBJECT(balloon->bonus_1.blower);
			animation = 0x82u;
			if (balloon->bonus_1.in_game == 0u)
				animation = 0xAAu;
			blower->animation = animation;
			middle_part_object = OBJECT(balloon->bonus_1.middle_part);
			middle_part_object->animation = 0x81u;
			wait_place = saved_wait_place;
		}
		place_address = BYTE_VARIABLE(places);
		places = ADDRESS(place_address) + 1u;
		BYTE_VARIABLE(wait_place)->value = 0xFu * place_address->value;
		wait_place++;
		balloon = AFTER(balloon, 2);
		player_counter = player_counter + 1u;
	} while (player_counter != 4u);
	ram.scene_substate++;
}

/* Bonus 1's end: the balloons too small blow up by themselves until big enough to fly, then a sound
   (AD00). */
void bonus_1_top_up_balloons(void)
{
	uint8_t animation = 0, player_number = 0;
	uint16_t bonus_player = 0, command = 0;
	struct object *balloon = NULL, *blower = NULL, *middle_part = NULL;
	uint8_t player_counter = 0;
	uint16_t size = 0;

	ram.balloons_growing = 0u;
	balloon = OBJECT_NUMBER(0);
	player_counter = 0u;
	do
	{
		if (balloon->bonus_1.too_small != 0u)
		{
			size = balloon->bonus_1.size;
			if (size > 0x160u)
			{
				balloon->bonus_1.too_small = 0u;
				blower = OBJECT(balloon->bonus_1.blower);
				animation = 0x81u;
				if (balloon->bonus_1.in_game == 0u)
					animation = 0xA9u;
				blower->animation = animation;
				middle_part = OBJECT(balloon->bonus_1.middle_part);
				middle_part->animation = 0x81u;
			}
			else
			{
				bonus_player = bonus_1_player_records[(int8_t)((uint8_t)((uint32_t)player_counter << 1)) / 2];
				BYTE_VARIABLE(BONUS_PLAYER(bonus_player)->presses)->value = 0u;
				if ((ram.frame_count & 1u) == 0u)
					BYTE_VARIABLE(BONUS_PLAYER(bonus_player)->presses)->value = 0x10u;
				player_number = player_counter;
				balloon = bonus_1_blow(balloon, bonus_player, player_number);
			}
		}
		ram.balloons_growing |= balloon->bonus_1.too_small;
		balloon = AFTER(balloon, 2);
		player_counter = player_counter + 1u;
	} while (player_counter != 4u);
	if (ram.balloons_growing == 0u)
	{
		command = 0xAD00u;
		vector_queue_sound(command);
		ram.scene_substate++;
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

	ram.bonus_1_balloons_gone = 0u;
	player_object = OBJECT_NUMBER(0);
	wait_place = BYTE_VARIABLE(ADDRESS(&ram.bonus_1_flight_waits));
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
	if (ram.bonus_1_balloons_gone == 4u)
		ram.scene_substate++;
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
	uint8_t player_number = 0;
	uint16_t record = 0;
	struct object *player_object = NULL;

	bonus_1_press_sound();
	player_object = OBJECT_NUMBER(0);
	ram.blowing_player_number = 0u;
	do
	{
		record = bonus_1_player_records[(int8_t)((uint8_t)((uint32_t)ram.blowing_player_number << 1)) / 2];
		player_number = ram.blowing_player_number;
		player_object = bonus_1_blow(player_object, record, player_number);
		player_object = AFTER(player_object, 2);
		ram.blowing_player_number++;
	} while (ram.blowing_player_number != 4u);
}

/* Bonus 1: one player's balloon: a press makes it grow for 16 frames, else it shrinks; its zoom follows
   its size, and at the smallest it shows empty. */
struct object *bonus_1_blow(struct object *object, uint16_t record, uint8_t player_number)
{
	uint32_t at_limit = 0;
	uint8_t animation = 0, negated_height = 0;
	struct object *balloon = NULL, *blower = NULL, *middle_part = NULL, *middle_part_object = NULL;
	uint8_t negated_width_high = 0, negated_width = 0;
	uint16_t scaled_box_size = 0;
	struct object *saved_balloon = NULL;

	ram.blowing_player = player_number;
	if (ram.scene_state == 0u)
	{
		blower = OBJECT(object->bonus_1.blower);
		blower->animation_flags |= 0x40u;
		return object;
	}
	object->animation_flags &= 0xBFu;
	object->bonus_1.growth = 0;
	if ((BYTE_VARIABLE(BONUS_PLAYER(record)->presses)->value & 0x30u) == 0u)
	{
		if (object->bonus_1.growing == 0u)
		{
			blower = OBJECT(object->bonus_1.blower);
			if ((blower->animation_flags & 1u) != 0u)
				object->timer = 1u;
			if (object->timer != 0u)
			{
				blower->animation_flags |= 0x40u;
				middle_part_object = OBJECT(object->bonus_1.middle_part);
				middle_part_object->animation = 0x81u;
			}
			object->bonus_1.growth = -0x1800;
		}
		else
			object->bonus_1.growing--;
	}
	else
	{
		object->timer = 0u;
		blower = OBJECT(object->bonus_1.blower);
		animation = 2u;
		if (object->bonus_1.in_game == 0u)
			animation = 0x2Au;
		blower->animation = animation;
		blower->animation_flags &= 0xBFu;
		middle_part = OBJECT(object->bonus_1.middle_part);
		animation = 2u;
		if (2u != middle_part->animation)
			middle_part->animation = animation | 0x80u;
		object->bonus_1.growth = 0x1C00;
		object->bonus_1.growing = 0x10u;
	}
	ram.balloon_growing = 0u;
	if (object->bonus_1.growth >= 0)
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
		object->bonus_1.growth = 0u - object->bonus_1.growth;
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
	object->zoom_x = (uint8_t)(object->bonus_1.width_zoom >> 8u);
	object->zoom_y = (uint8_t)(object->bonus_1.height_zoom >> 8u);
	negated_width_high = 0u;
	negated_width = 0u - (uint8_t)(object->bonus_1.width_zoom >> 8u);
	negated_height = 0u - (uint8_t)(object->bonus_1.height_zoom >> 8u);
	object->bonus_1.size = ((uint32_t)((uint16_t)(negated_height + (((uint32_t)negated_width_high << 8) | negated_width)) >> 8) << 8) | (uint8_t)(negated_height + negated_width);
	saved_balloon = object;
	scaled_box_size = konami_divx(0x4000u, object->zoom_x) * 0x20u;
	balloon = saved_balloon;
	balloon->box_width = scaled_box_size >> 8;
	balloon->box_depth = 0x40u;
	saved_balloon = balloon;
	scaled_box_size = konami_divx(0x4000u, balloon->zoom_x) * 0u;
	balloon = saved_balloon;
	balloon->box_dx = scaled_box_size >> 8;
	balloon->box_dy = 0x20;
	balloon->box_height = 1u;
	if (balloon->bonus_1.in_game != 0u)
	{
		balloon->animation = 0x86u;
		if ((uint8_t)(balloon->bonus_1.width_zoom >> 8u) == 0xB0u && (uint8_t)(balloon->bonus_1.height_zoom >> 8u) == 0xB0u)
		{
			balloon->animation = 0x85u;
			balloon->zoom_x = 0x40u;
			balloon->zoom_y = 0x40u;
		}
	}
	return balloon;
}

/* Bonus 1: grows or shrinks the balloon's width by its speed, between 4000 and B000 (carry: at a limit). */
uint32_t bonus_1_stretch_width(struct object *object)
{
	uint32_t at_limit = 0;
	uint16_t change = 0, width_zoom = 0;
	struct object *balloon = NULL;
	uint16_t scaled_growth = 0;
	struct object *saved_balloon = NULL;

	saved_balloon = object;
	scaled_growth = object->bonus_1.growth;
	width_zoom = object->bonus_1.width_zoom;
	scaled_growth = ((((uint32_t)width_zoom * width_zoom) >> 16) * scaled_growth) >> 16;
	change = scaled_growth;
	balloon = saved_balloon;
	if (ram.balloon_growing == 0u)
		change = 0u - change;
	change += balloon->bonus_1.width_zoom;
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
	uint16_t change = 0, height_zoom = 0;
	struct object *balloon = NULL;
	uint16_t scaled_growth = 0;
	struct object *saved_balloon = NULL;

	saved_balloon = object;
	scaled_growth = object->bonus_1.growth;
	height_zoom = object->bonus_1.height_zoom;
	scaled_growth = ((((uint32_t)height_zoom * height_zoom) >> 16) * scaled_growth) >> 16;
	change = scaled_growth;
	balloon = saved_balloon;
	if (ram.balloon_growing == 0u)
		change = 0u - change;
	change += balloon->bonus_1.height_zoom;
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
	switch ((int8_t)(uint8_t)((uint32_t)object->bonus_1.flight << 1))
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
	switch ((int8_t)(uint8_t)((uint32_t)object->bonus_1.flight_step << 1))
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

	flyer = OBJECT(object->bonus_1.flyer);
	flyer->flags = 0x80u;
	animation = 0x83u;
	if (object->bonus_1.in_game == 0u)
		animation = 0xABu;
	flyer->animation = animation;
	middle_part_object = OBJECT(object->bonus_1.middle_part);
	middle_part_object->animation = 0x83u;
	blower = OBJECT(object->bonus_1.blower);
	blower->kind = 0xAu;
	blower->animation = 0x8Fu;
	object->bonus_1.lift_time = 0x20u;
	object->bonus_1.flight_step++;
}

/* Bonus 1: the player and its balloon start rising. */
void bonus_1_lift_off(struct object *object)
{
	struct object *flyer = NULL;
	uint8_t lift_time = 0;

	object->z_speed = 0xA0;
	lift_time = object->bonus_1.lift_time;
	object->bonus_1.lift_time = lift_time - 1u;
	if (lift_time == 1u)
	{
		flyer = OBJECT(object->bonus_1.flyer);
		flyer->z_speed = object->z_speed;
		object->bonus_1.flight_step++;
	}
}

/* Bonus 1: the flying player and balloon rise faster. */
void bonus_1_speed_up(struct object *object)
{
	struct object *flyer = NULL;

	object->z_speed += 8u;
	flyer = OBJECT(object->bonus_1.flyer);
	flyer->z_speed += 8u;
	object->bonus_1.flight_step++;
}

/* Bonus 1: the flying player and balloon rise faster; an absent player's balloon pops on the way up, and
   one past the top is gone. */
void bonus_1_rise(struct object *object)
{
	struct object *flyer = NULL;

	object->z_speed += 8u;
	flyer = OBJECT(object->bonus_1.flyer);
	flyer->z_speed += 8u;
	if (object->bonus_1.in_game == 0u && object->z > 0x80u)
	{
		object->bonus_1.flight = 1u;
		object->bonus_1.flight_step = 0u;
	}
	if (object->z > 0x180u)
	{
		object->flags = 0u;
		mem_write8(object->bonus_1.flyer, 0u);
		ram.bonus_1_balloons_gone++;
	}
}

/* Bonus 1: runs a popped balloon by its step (field 44); never seen in the scenarios. */
void bonus_1_popped(struct object *object)
{
	switch ((int8_t)(uint8_t)((uint32_t)object->bonus_1.flight_step << 1))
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
	if ((object->animation_flags & 1u) != 0u)
		object->flags = 0u;
}

/* Bonus 1: the balloon pops (sound 6C00) and the player falls. */
void bonus_1_pop(struct object *object)
{
	uint16_t command = 0;
	struct object *flyer = NULL;

	command = 0x6C00u;
	vector_queue_sound(command);
	object->kind = 0x90u;
	object->animation = 0x93u;
	object->z_speed = 0;
	flyer = OBJECT(object->bonus_1.flyer);
	flyer->kind = 0x80u;
	flyer->attributes |= 0x40u;
	flyer->animation = 0x8Du;
	object->bonus_1.flight_step++;
}

/* Bonus 1: the popped balloon's player falls to the floor and lands. */
void bonus_1_fall(struct object *object)
{
	uint32_t landed = 0;
	struct object *balloon = NULL, *flyer = NULL, *flyer_object = NULL;
	struct object *saved_balloon = NULL;

	saved_balloon = object;
	flyer = OBJECT(object->bonus_1.flyer);
	landed = vector_apply_gravity(flyer);
	balloon = saved_balloon;
	if (landed)
	{
		flyer_object = OBJECT(balloon->bonus_1.flyer);
		flyer_object->animation = 0x8Eu;
		balloon->bonus_1.lie_time = 0x60u;
		balloon->bonus_1.flight_step++;
	}
}

/* Bonus 1: the fallen player lies for 96 frames. */
void bonus_1_lie(struct object *object)
{
	uint8_t lie_time = 0;

	lie_time = object->bonus_1.lie_time;
	object->bonus_1.lie_time = lie_time - 1u;
	if (lie_time == 1u)
		object->bonus_1.flight_step++;
}

/* Bonus 1: counts the fallen player as gone. */
void bonus_1_fall_done(void)
{
	ram.bonus_1_balloons_gone++;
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
	uint32_t time_up = 0;
	uint8_t frames = 0, seconds = 0;
	uint8_t old_frames = 0, old_seconds = 0;

	old_frames = ram.bonus_frames;
	frames = old_frames;
	if (old_frames == 0u)
	{
		ram.bonus_frames = frames;
		old_seconds = ram.bonus_seconds;
		seconds = old_seconds;
		if (old_seconds != 0u)
		{
			ram.bonus_seconds = bcd_add8(seconds, 0x99u);
			ram.bonus_frames = 0x98u;
			time_up = 0u;
			return time_up;
		}
		ram.bonus_draw_x = 0xE0u;
		ram.bonus_draw_y = 0xB8u;
		bonus_draw_timer();
		time_up = 1u;
		return time_up;
	}
	frames = bcd_add8(frames, 0x99u);
	if (frames == 0u)
	{
		ram.bonus_frames = frames;
		old_seconds = ram.bonus_seconds;
		seconds = old_seconds;
		if (old_seconds != 0u)
		{
			ram.bonus_seconds = bcd_add8(seconds, 0x99u);
			ram.bonus_frames = 0x98u;
			time_up = 0u;
			return time_up;
		}
		ram.bonus_draw_x = 0xE0u;
		ram.bonus_draw_y = 0xB8u;
		bonus_draw_timer();
		time_up = 1u;
		return time_up;
	}
	frames = bcd_add8(frames, 0x99u);
	if (frames != 0u)
	{
		ram.bonus_frames = frames;
		time_up = 0u;
		return time_up;
	}
	ram.bonus_frames = frames;
	old_seconds = ram.bonus_seconds;
	seconds = old_seconds;
	if (old_seconds != 0u)
	{
		ram.bonus_seconds = bcd_add8(seconds, 0x99u);
		ram.bonus_frames = 0x98u;
		time_up = 0u;
		return time_up;
	}
	ram.bonus_draw_x = 0xE0u;
	ram.bonus_draw_y = 0xB8u;
	bonus_draw_timer();
	time_up = 1u;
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
	uint8_t digit_x_high = 0, digit_x_low = 0, tens_digit = 0;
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
		digit_x_high = (uint8_t)(digit_x >> 8);
		object->x = ((uint32_t)digit_x_high << 8) | (digit_x_low & 0xFFu);
		next_digit_x = (((uint32_t)digit_x_high << 8) | (digit_x_low & 0xFFu)) + 0x10u;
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
	tens_digit = seconds_tens;
	if (seconds_tens == 0u)
		object->flags = 0u;
	object->animation = tens_digit - 0x50u;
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
	uint8_t player_number = 0, record_number = 0, zoom_x = 0, zoom_y = 0;
	struct object *balloon = NULL, *default_object = NULL, *object = NULL, *placed_part = NULL, *player_object = NULL;
	uint8_t player_or_object_low = 0, saved_player_object_high = 0;

	balloon = OBJECT_NUMBER(0);
	player_number = 0u;
	do
	{
		player_or_object_low = player_number;
		object = bonus_put_placement(balloon, player_number);
		if (balloon->bonus_1.in_game == 0u)
		{
			record_number = 0x10u;
			object = bonus_put_placement(balloon, record_number);
		}
		object->flags = object->flags;
		balloon->timer = 1u;
		zoom_x = 0x40u;
		if (balloon->bonus_1.in_game == 0u)
			zoom_x = 0xB0u;
		balloon->zoom_x = zoom_x;
		balloon->bonus_1.width_zoom = (balloon->bonus_1.width_zoom & 0xFFu) | 0xB000u;
		zoom_y = 0x40u;
		if (balloon->bonus_1.in_game == 0u)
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
			record_number = (((uint32_t)ram.balloon_part << 1) << 1) + ram.balloon_player_number + 4u;
			placed_part = bonus_put_placement(player_object, record_number);
			if (player_object->bonus_1.in_game == 0u)
			{
				saved_player_object_high = ADDRESS(player_object) >> 8;
				player_or_object_low = (uint8_t)ADDRESS(player_object);
				default_object = placed_part;
				record_number = 0x11u + ram.balloon_part;
				placed_part = bonus_put_placement(default_object, record_number);
				player_object = OBJECT(((uint32_t)saved_player_object_high << 8) | player_or_object_low);
			}
			mem_write16(ADDRESS(player_object) + (int8_t)(((uint32_t)ram.balloon_part << 1) + 0x33u), ADDRESS(placed_part));
			ram.balloon_part++;
		} while (ram.balloon_part != 3u);
		mem_write8(player_object->bonus_1.flyer, 0u);
		player_object = AFTER(player_object, 2);
		ram.balloon_player_number++;
	} while (ram.balloon_player_number != 4u);
}

/* The bonuses: puts the given record of bonus_placements (its object, or the caller's where it says
   FFFF; its kind, animation, x and height, FFFF keeping the old one) and hands back the object. */
struct object *bonus_put_placement(struct object *default_object, uint8_t record_number)
{
	uint16_t kind = 0, placement = 0, placement_x = 0, record_cursor = 0, z = 0;
	struct object *placed = NULL;
	uint16_t placement_record = 0, kind_cursor = 0, x_cursor = 0;
	uint32_t kind_halfword = 0;

	placement_record = bonus_placements[(int8_t)((uint8_t)((uint32_t)record_number << 1)) / 2];
	record_cursor = placement_record + 2u;
	placed = OBJECT(PLACEMENT(placement_record)->object);
	if (ADDRESS(placed) == 0xFFFFu)
		placed = default_object;
	placed->flags |= 0x80u;
	kind_cursor = record_cursor;
	kind = PLACEMENT(kind_cursor - 0x2u)->kind;
	kind_halfword = kind | 0x80u;
	placed->kind = (uint8_t)(kind_halfword >> 8u);
	placed->animation = (uint8_t)kind_halfword;
	x_cursor = kind_cursor + 2u;
	placement = x_cursor + 2u;
	placement_x = PLACEMENT(x_cursor - 0x4u)->x;
	if (placement_x != 0xFFFFu)
		placed->x = placement_x;
	placed->y = 0xB0u;
	z = PLACEMENT(placement - 0x6u)->z;
	if (z != 0xFFFFu)
		placed->z = z;
	return placed;
}

/* Bonus 1: copies each player in the game's newly pressed controls into its bonus record. */
void bonus_1_take_presses(void)
{
	uint16_t bonus_player = 0;
	struct object *balloon = NULL;
	uint8_t player_counter = 0;

	balloon = OBJECT_NUMBER(0);
	player_counter = 0u;
	do
	{
		if (balloon->bonus_1.in_game != 0u)
		{
			bonus_player = bonus_1_player_records[(int8_t)((uint8_t)((uint32_t)player_counter << 1)) / 2];
			BYTE_VARIABLE(BONUS_PLAYER(bonus_player)->presses)->value = BYTE_VARIABLE(BONUS_PLAYER(bonus_player)->controls_pressed)->value;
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

	ram.absent_player_seen = 0u;
	player_counter = 0u;
	record_index = ram.random_number & 3u;
	do
	{
		player_object = OBJECT(BONUS_PLAYER(bonus_1_player_records[record_index & 0x7Fu])->object);
		if (player_object->bonus_1.in_game == 0u)
		{
			if (ram.absent_player_seen == 0u)
			{
				ram.absent_player_seen++;
				player_object->bonus_1.press_rate = 0u;
			}
			else
				player_object->bonus_1.press_rate = player_counter + record_index;
		}
		player_object->bonus_1.press_rate += 5u;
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

	balloon = OBJECT_NUMBER(0);
	player_counter = 0u;
	do
	{
		if (balloon->bonus_1.in_game == 0u)
		{
			bonus_player = bonus_1_player_records[(int8_t)((uint8_t)((uint32_t)player_counter << 1)) / 2];
			if (balloon->bonus_1.press_wait != 0u)
			{
				BYTE_VARIABLE(BONUS_PLAYER(bonus_player)->presses)->value = 0u;
				balloon->bonus_1.press_wait--;
			}
			else
			{
				BYTE_VARIABLE(BONUS_PLAYER(bonus_player)->presses)->value = 0x10u;
				balloon->bonus_1.press_wait = balloon->bonus_1.press_rate;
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

	if ((int8_t)ram.bonus_1_press_sound_frames >= 0)
		ram.bonus_1_press_sound_frames++;
	presses = 0u;
	player_counter = 0u;
	player_records_place = bonus_1_player_records_ADDRESS;
	do
	{
		record = BONUS_PLAYER_RECORD(player_records_place);
		if (BONUS_PLAYER_RECORD_8(player_records_place + 0x3Eu) != 0u)
			presses |= BYTE_VARIABLE(BONUS_PLAYER(record)->presses)->value;
		player_records_place += 2u;
		player_counter = player_counter + 1u;
	} while (player_counter != 4u);
	if ((presses & 0x3Fu) != 0u && ram.bonus_1_press_sound_frames > 0x20u)
	{
		ram.bonus_1_press_sound_frames = 0u;
		command = 0x2900u;
		vector_queue_sound(command);
	}
}

/* Bonus 1: marks each player's object with whether the player is in the game. */
void bonus_mark_players_in_game(void)
{
	uint8_t player_bit = 0, players_left = 0;
	struct object *balloon = NULL;
	uint8_t players_left_before = 0;

	balloon = OBJECT_NUMBER(0);
	player_bit = 1u;
	players_left = 4u;
	do
	{
		balloon->bonus_1.in_game = 0u;
		if ((player_bit & ram.players_playing) != 0u)
			balloon->bonus_1.in_game++;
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
	uint16_t flags_and_count = 0;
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
	flags_and_count = ((uint32_t)flags << 8) | players_left;
	return flags_and_count;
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
	uint8_t record_number = 0;
	struct object *object = NULL;

	record_number = 0x15u;
	object = bonus_put_placement(default_object, record_number);
	object->flags = 0x80u;
	record_number = 0x16u;
	object = bonus_put_placement(default_object, record_number);
	object->flags = 0x80u;
	object->attributes = 0x20u;
}

/* The bonuses' introduction: shows the second pair of press hints. */
void bonus_show_hints_2(struct object *default_object)
{
	uint8_t record_number = 0;
	struct object *object = NULL;

	record_number = 0x17u;
	object = bonus_put_placement(default_object, record_number);
	object->flags = 0x80u;
	record_number = 0x18u;
	object = bonus_put_placement(default_object, record_number);
	object->flags = 0x80u;
	object->attributes = 0x20u;
}

/* The bonuses: puts bonus_placements' record 25 (kind 0E animation 48) back when its object is off. */
void bonus_keep_backdrop(void)
{
	uint8_t record_number = 0;
	struct object *backdrop = NULL, *object = NULL;

	backdrop = OBJECT(mem_read16(bonus_placements[25]));
	if (backdrop->flags != 0u)
		return;
	record_number = 0x19u;
	object = bonus_put_placement(backdrop, record_number);
	object->flags = 0x80u;
}

/* The bonuses' introduction: shows the bonus' title by its step: a wait, then the title and its sound. */
void bonus_title(uint8_t bonus_number)
{
	uint16_t step_table = 0;

	step_table = bonus_title_steps_ADDRESS;
	switch ((int8_t)(uint8_t)((uint32_t)ram.bonus_title_step << 1))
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
	ram.bonus_title_frames = 0xC0u;
	ram.bonus_title_step++;
}

/* The bonuses' introduction: puts the given bonus' title and plays its voice. */
void bonus_title_show(uint16_t default_object, uint8_t bonus_number)
{
	uint16_t title_object = 0, voice = 0;
	uint8_t bonus_index = 0;
	uint16_t title_frames_left = 0;

	title_frames_left = ram.bonus_title_frames;
	ram.bonus_title_frames = title_frames_left - 1u;
	if (title_frames_left != 1u)
		return;
	bonus_index = bonus_number;
	bonus_number += 0x1Au;
	title_object = ADDRESS(bonus_put_placement(OBJECT(default_object), bonus_number));
	leftover_y = title_object;
	OBJECT(leftover_y)->flags = 0x80u;
	voice = bonus_intro_sounds[bonus_index & 0x7Fu];
	vector_queue_sound(voice);
	ram.bonus_title_step++;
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
	uint8_t boxes_left = 0;

	saved_state_offset = step_offset_and_b >> 8;
	box = OBJECT_NUMBER(14);
	health_address = BYTE_VARIABLE(0x49D2u);
	boxes_to_check = 4u;
	do
	{
		if (box->bonus_results.look == 3u && box->bonus_results.place == 1u && box->bonus_results.no_points == 0u)
		{
			health = health_address->value + 0x14u;
			if (health > 0x28u)
				health = 0x28u;
			health_address->value = health;
		}
		box = AFTER(box, 2);
		health_address = AFTER(health_address, 8);
		boxes_left = boxes_to_check;
		boxes_to_check = boxes_left - 1u;
	} while (boxes_left != 1u);
	step_offset_and_b = (step_offset_and_b & 0xFFu) | ((uint32_t)saved_state_offset << 8);
	return step_offset_and_b;
}
