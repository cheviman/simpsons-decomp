/**
 *    Name:        bonus/balloon.c
 *    Description: the bank's jump table, then bonus 1: blow up the balloon (the step after stage 1)
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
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
	uint8_t players_left = 0;

	ram.bonus_draw_x = 0x7Cu;
	ram.bonus_draw_y = 0x98;
	ram.portrait_animation = 0x10u;
	bonus_show_player_portraits();
	players_left = bonus_1_zoom_players();
	switch (ram.scene_state & 0x7Fu)
	{
	case BONUS_1_CONTEST_START:
		bonus_1_contest_start();
		return;
	case BONUS_1_CONTEST_PLAY:
		bonus_1_contest_play();
		return;
	case BONUS_1_FINISH:
		bonus_1_finish(players_left);
		return;
	}
}

/* Runs bonus 2's contest by its state (from 3 on): the players' set up, the countdown, the yelling, the
   results and the end. */
void bonus_2_contest(void)
{
	uint8_t state_number = 0;

	state_number = ram.bonus_2_state;
	if ((int8_t)state_number < BONUS_2_SET_UP)
	{
		state_number = BONUS_2_SET_UP;
		ram.bonus_2_state = BONUS_2_SET_UP;
	}
	switch (state_number & 0x7Fu)
	{
	case BONUS_2_START_MUSIC:
		bonus_2_start_music();
		return;
	case BONUS_2_INTRO_SET_UP:
		bonus_2_intro_set_up();
		return;
	case BONUS_2_INTRO_TRY:
		bonus_2_intro_try();
		return;
	case BONUS_2_SET_UP:
		bonus_2_set_up();
		return;
	case BONUS_2_COUNTDOWN:
		bonus_2_countdown();
		return;
	case BONUS_2_YELL:
		bonus_2_yell();
		return;
	case BONUS_2_RESULTS:
		bonus_2_results();
		return;
	case BONUS_2_END:
		bonus_2_end();
		return;
	}
}

/* Runs stage 1's boss, the wrestler, each frame: reacts to a hit, runs its state, keeps it inside its
   fighting area and draws its health gauge. */
void wrestler_update(struct object *object, uint8_t state)
{
	state = wrestler_check_hit(object, state);
	switch (object->state & 0x7Fu)
	{
	case WRESTLER_ENTRANCE:
		wrestler_entrance(object);
		break;
	case WRESTLER_WALK:
		wrestler_walk(object);
		break;
	case WRESTLER_PUNCH:
		wrestler_punch(object);
		break;
	case WRESTLER_GUARD:
		wrestler_guard(object);
		break;
	case WRESTLER_JUMP:
	case WRESTLER_JUMP_2:
		wrestler_jump(object);
		break;
	case WRESTLER_IDLE:
		wrestler_idle(object);
		break;
	case WRESTLER_WAIT_TARGET_UP:
		wrestler_wait_target_up(object);
		break;
	case WRESTLER_BEATEN & 0x7Fu:
		wrestler_beaten(object, state);
		break;
	case WRESTLER_KNOCKED_DOWN & 0x7Fu:
		wrestler_knocked_down(object);
		break;
	case WRESTLER_FLINCH & 0x7Fu:
		wrestler_flinch(object);
		break;
	}
	wrestler_keep_in_area(object);
	boss_shade_by_vitality(object, wrestler_gauge_piece_health_by_players[ram.player_count - 1], 0u);
}

/* Runs bonus 1's introduction: the title, the camera's pan and a character showing how to blow up the
   balloon. */
void bonus_1_intro(void)
{
	bonus_title(0u);
	switch (ram.scene_state & 0x7Fu)
	{
	case BONUS_1_INTRO_PAN:
		bonus_1_intro_pan();
		return;
	case BONUS_1_INTRO_SET_UP:
		bonus_1_intro_set_up();
		return;
	case BONUS_1_INTRO_SHOW_HOW:
		bonus_1_intro_show_how();
		return;
	}
}

/* Runs bonus 2's introduction by its state (0 to 2): the music, the title and the camera's pan, then the
   first player in the game trying it out. */
void bonus_2_intro(void)
{
	switch (ram.bonus_2_state & 0x7Fu)
	{
	case BONUS_2_START_MUSIC:
		bonus_2_start_music();
		return;
	case BONUS_2_INTRO_SET_UP:
		bonus_2_intro_set_up();
		return;
	case BONUS_2_INTRO_TRY:
		bonus_2_intro_try();
		return;
	case BONUS_2_SET_UP:
		bonus_2_set_up();
		return;
	case BONUS_2_COUNTDOWN:
		bonus_2_countdown();
		return;
	case BONUS_2_YELL:
		bonus_2_yell();
		return;
	case BONUS_2_RESULTS:
		bonus_2_results();
		return;
	case BONUS_2_END:
		bonus_2_end();
		return;
	}
}

/* Runs a speech balloon by its state: put beside its speaker, then carried along with it until its time
   runs out. */
void speech_balloon_update(struct object *object)
{
	switch (object->state & 0x7Fu)
	{
	case SPEECH_BALLOON_START:
		speech_balloon_start(object);
		return;
	case SPEECH_BALLOON_FOLLOW:
		speech_balloon_follow(object);
		return;
	}
	unreachable();
}

/* Bonus 1's introduction, first state: waits for the camera's pan to end. */
void bonus_1_intro_pan(void)
{
	if (bonus_pan())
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
	ram.intro_player_shown = 0u;
	for (ram.intro_player_number = 0u; ram.intro_player_number < 4u; ram.intro_player_number++)
	{
		if (balloon->bonus_1.in_game == 0u || ram.intro_player_shown != 0u)
		{
			balloon->flags = OBJECT_FREE;
			OBJECT(balloon->bonus_1.flyer)->flags = OBJECT_FREE;
			OBJECT(balloon->bonus_1.middle_part)->flags = OBJECT_FREE;
			OBJECT(balloon->bonus_1.blower)->flags = OBJECT_FREE;
		}
		else
		{
			balloon->attributes = OBJECT_PRIORITY_3;
			ram.bonus_1_intro_player = ram.intro_player_number;
			ram.intro_player_shown++;
			balloon->x = 0x9Cu;
			balloon->y = 0xE8;
			balloon->z = 0x28;
			placed_part = OBJECT(balloon->bonus_1.blower);
			placed_part->x = 0xAEu;
			placed_part->y = 0xE8;
			placed_part->z = 0;
			OBJECT(balloon->bonus_1.flyer)->flags = OBJECT_FREE;
			placed_part = OBJECT(balloon->bonus_1.middle_part);
			placed_part->x = 0xAEu;
			placed_part->y = 0xE8;
			placed_part->z = 0;
		}
		balloon = AFTER(balloon, 2);
	}
	ram.scene_state++;
}

/* Bonus 1's introduction: the shown player blows its balloon by itself, a press every 4 frames, while
   the button hints blink. */
void bonus_1_intro_show_how(void)
{
	const struct bonus_player *bonus_player = NULL;
	struct object *player_balloon = NULL;

	bonus_blink_hints();
	bonus_player = bonus_1_player_records[ram.bonus_1_intro_player];
	player_balloon = OBJECT(bonus_player->object);
	player_balloon->flags |= OBJECT_ZOOMED;
	BYTE_VARIABLE(bonus_player->presses)->value = 0u;
	if ((ram.frame_count & 3u) == 0u)
		BYTE_VARIABLE(bonus_player->presses)->value = 0x10u;
	bonus_1_press_sound();
	bonus_1_blow(player_balloon, bonus_player, ram.bonus_1_intro_player);
}

/* Bonus 1's contest, first state: runs its start by the sub-state. */
void bonus_1_contest_start(void)
{
	ram.portrait_animation = 0x10u;
	switch (ram.scene_substate & 0x7Fu)
	{
	case BONUS_1_CONTEST_SET_UP:
		bonus_1_contest_set_up();
		return;
	case BONUS_1_CONTEST_READY:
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
	bonus_show_ready();
	bonus_1_blow_all();
	ram.bonus_draw_x = 0xB8u;
	ram.bonus_draw_y = 0xB8;
	bonus_1_draw_sign();
	ram.bonus_draw_x += 0x28u;
	bonus_draw_timer();
	if (--ram.scene_countdown == 0u)
	{
		ram.scene_state++;
		ram.scene_substate = BONUS_1_START_MUSIC;
	}
}

/* Bonus 1's contest, while it lasts: takes everyone's presses (the absent players' by their rates),
   blows the balloons and runs the sub-state. */
void bonus_1_contest_play(void)
{
	bonus_1_take_presses();
	bonus_1_absent_presses();
	bonus_1_blow_all();
	switch (ram.scene_substate & 0x7Fu)
	{
	case BONUS_1_START_MUSIC:
		bonus_1_start_music();
		return;
	case BONUS_1_BLOW_UNTIL_DONE:
		bonus_1_blow_until_done();
		return;
	}
}

/* The first bonus's contest: starts its music. */
void bonus_1_start_music(void)
{
	vector_queue_sound_unless_attract(SONG_BONUS_1);
	ram.scene_substate++;
}

/* Bonus 1's contest: shows GO and counts the time down; when a balloon is full or the time is up, stops
   the balloons and keeps each player's result (from its balloon's size) for the ranking. */
void bonus_1_blow_until_done(void)
{
	struct object *balloon = NULL, *blower = NULL, *middle_part = NULL;
	uint8_t balloon_count = 0;
	uint16_t size_over_minimum = 0;

	bonus_show_go();
	if (bonus_1_any_balloon_full() == 0u)
	{
		if (bonus_timer_tick() == 0u)
		{
			ram.bonus_draw_x = 0xB8u;
			ram.bonus_draw_y = 0xB8;
			bonus_1_draw_sign();
			ram.bonus_draw_x += 0x28u;
			bonus_draw_timer();
			return;
		}
	}
	balloon = OBJECT_NUMBER(0);
	for (balloon_count = 0u; balloon_count < 4u; balloon_count++)
	{
		blower = OBJECT(balloon->bonus_1.blower);
		blower->animation = ANIMATION_RESTART | 1u;
		if (balloon->bonus_1.in_game == 0u)
			blower->animation = ANIMATION_RESTART | 0x29u;
		middle_part = OBJECT(balloon->bonus_1.middle_part);
		middle_part->animation = ANIMATION_RESTART | 1u;
		size_over_minimum = balloon->bonus_1.size - 0xA0u;
		balloon->type = size_over_minimum >> 2;
		balloon = AFTER(balloon, 2);
	}
	ram.scene_state++;
	ram.scene_substate = BONUS_1_FINISH_MUSIC;
}

/* Bonus 1's end: runs it by the sub-state: the music, the results, the small balloons topped up and the
   flight. */
void bonus_1_finish(uint8_t step_offset_and_b)
{
	uint8_t step_offset = 0;

	step_offset = ram.scene_substate << 1;
	switch (ram.scene_substate & 0x7Fu)
	{
	case BONUS_1_FINISH_MUSIC:
		bonus_1_finish_music();
		return;
	case BONUS_1_RESULTS:
		bonus_1_results();
		return;
	case BONUS_1_TOP_UP_BALLOONS:
		bonus_1_top_up_balloons();
		return;
	case BONUS_1_FLY_AWAY:
		bonus_1_fly_away();
		return;
	case BONUS_1_END:
		bonus_1_end(step_offset, step_offset_and_b);
		return;
	}
}

/* The first bonus's end: starts the results' music. */
void bonus_1_finish_music(void)
{
	vector_queue_sound_unless_attract(SONG_BONUS_END);
	ram.scene_substate++;
}

/* Bonus 1's end: shows the results; when they are done, marks the players whose balloon is too small and
   gives each a wait before its flight by its place. */
void bonus_1_results(void)
{
	struct byte_variable *result_place = NULL, *flight_wait = NULL;
	struct object *balloon = NULL, *blower = NULL, *middle_part_object = NULL;
	uint8_t player_counter = 0;

	if (bonus_results() == 0u)
		return;
	balloon = OBJECT_NUMBER(0);
	result_place = BYTE_VARIABLE(ADDRESS(&ram.results_places));
	flight_wait = BYTE_VARIABLE(ADDRESS(&ram.bonus_1_flight_waits));
	for (player_counter = 0u; player_counter < 4u; player_counter++)
	{
		balloon->bonus_1.flight = 0u;
		balloon->bonus_1.flight_step = 0u;
		balloon->bonus_1.too_small = 0u;
		if (balloon->bonus_1.size <= 0x160u)
		{
			balloon->bonus_1.too_small++;
			blower = OBJECT(balloon->bonus_1.blower);
			blower->animation = ANIMATION_RESTART | 2u;
			if (balloon->bonus_1.in_game == 0u)
				blower->animation = ANIMATION_RESTART | 0x2Au;
			middle_part_object = OBJECT(balloon->bonus_1.middle_part);
			middle_part_object->animation = ANIMATION_RESTART | 1u;
		}
		flight_wait->value = 0xFu * result_place->value;
		result_place = AFTER(result_place, 1);
		flight_wait = AFTER(flight_wait, 1);
		balloon = AFTER(balloon, 2);
	}
	ram.scene_substate++;
}

/* The first bonus's end: the balloons still too small blow up by themselves until big enough to fly,
   then the music that follows the bonus plays. */
void bonus_1_top_up_balloons(void)
{
	const struct bonus_player *bonus_player = NULL;
	struct object *balloon = NULL, *blower = NULL, *middle_part = NULL;
	uint8_t player_counter = 0;

	ram.balloons_growing = 0u;
	balloon = OBJECT_NUMBER(0);
	for (player_counter = 0u; player_counter < 4u; player_counter++)
	{
		if (balloon->bonus_1.too_small != 0u)
		{
			if (balloon->bonus_1.size > 0x160u)
			{
				balloon->bonus_1.too_small = 0u;
				blower = OBJECT(balloon->bonus_1.blower);
				blower->animation = ANIMATION_RESTART | 1u;
				if (balloon->bonus_1.in_game == 0u)
					blower->animation = ANIMATION_RESTART | 0x29u;
				middle_part = OBJECT(balloon->bonus_1.middle_part);
				middle_part->animation = ANIMATION_RESTART | 1u;
			}
			else
			{
				bonus_player = bonus_1_player_records[player_counter];
				BYTE_VARIABLE(bonus_player->presses)->value = 0u;
				if ((ram.frame_count & 1u) == 0u)
					BYTE_VARIABLE(bonus_player->presses)->value = 0x10u;
				bonus_1_blow(balloon, bonus_player, player_counter);
			}
		}
		ram.balloons_growing |= balloon->bonus_1.too_small;
		balloon = AFTER(balloon, 2);
	}
	if (ram.balloons_growing == 0u)
	{
		vector_queue_sound(SONG_AFTER_BONUS_1);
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

	ram.bonus_1_balloons_gone = 0u;
	player_object = OBJECT_NUMBER(0);
	wait_place = BYTE_VARIABLE(ADDRESS(&ram.bonus_1_flight_waits));
	for (player_counter = 0u; player_counter < 4u; player_counter++)
	{
		if (wait_place->value != 0u)
			wait_place->value--;
		else
			bonus_1_flight(player_object);
		player_object = AFTER(player_object, 2);
		wait_place = AFTER(wait_place, 1);
	}
	if (ram.bonus_1_balloons_gone == 4u)
		ram.scene_substate++;
}

/* Bonus 1's last state: gives the winner its health and goes on to the step's next part. */
void bonus_1_end(uint8_t step_offset, uint8_t step_countdown)
{
	bonus_reward_winners();
	ram.step_phase++;
	ram.step_subphase = step_offset;
	ram.step_countdown = step_countdown;
}

/* Bonus 1: blows each player's balloon by its presses. */
void bonus_1_blow_all(void)
{
	const struct bonus_player *record = NULL;
	struct object *player_object = NULL;

	bonus_1_press_sound();
	player_object = OBJECT_NUMBER(0);
	for (ram.blowing_player_number = 0u; ram.blowing_player_number < 4u; ram.blowing_player_number++)
	{
		record = bonus_1_player_records[ram.blowing_player_number];
		bonus_1_blow(player_object, record, ram.blowing_player_number);
		player_object = AFTER(player_object, 2);
	}
}

/* Bonus 1: one player's balloon: a press makes it grow for 16 frames, else it shrinks; its zoom follows
   its size, and at the smallest it shows empty. */
void bonus_1_blow(struct object *object, const struct bonus_player *record, uint8_t player_number)
{
	uint8_t negated_height = 0, negated_width = 0;
	struct object *blower = NULL, *middle_part = NULL, *middle_part_object = NULL;
	uint16_t scaled_box_size = 0;

	ram.blowing_player = player_number;
	if (ram.scene_state == 0u)
	{
		blower = OBJECT(object->bonus_1.blower);
		blower->animation_flags |= ANIMATION_HELD;
		return;
	}
	object->animation_flags &= ~ANIMATION_HELD;
	object->bonus_1.growth = 0;
	if ((BYTE_VARIABLE(record->presses)->value & 0x30u) == 0u)
	{
		if (object->bonus_1.growing == 0u)
		{
			blower = OBJECT(object->bonus_1.blower);
			if ((blower->animation_flags & ANIMATION_ENDED) != 0u)
				object->timer = 1u;
			if (object->timer != 0u)
			{
				blower->animation_flags |= ANIMATION_HELD;
				middle_part_object = OBJECT(object->bonus_1.middle_part);
				middle_part_object->animation = ANIMATION_RESTART | 1u;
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
		blower->animation = 2u;
		if (object->bonus_1.in_game == 0u)
			blower->animation = 0x2Au;
		blower->animation_flags &= ~ANIMATION_HELD;
		middle_part = OBJECT(object->bonus_1.middle_part);
		if (2u != middle_part->animation)
			middle_part->animation = ANIMATION_RESTART | 2u;
		object->bonus_1.growth = 0x1C00;
		object->bonus_1.growing = 0x10u;
	}
	ram.balloon_growing = 0u;
	if (object->bonus_1.growth >= 0)
	{
		if ((object->flags & OBJECT_WAS_HIT) != 0u)
		{
			if (bonus_1_stretch_height(object))
				bonus_1_stretch_width(object);
		}
		else if ((ram.random_number & 3u) != 0u)
		{
			if (bonus_1_stretch_height(object))
				bonus_1_stretch_width(object);
		}
		else
		{
			if (bonus_1_stretch_width(object))
				bonus_1_stretch_height(object);
		}
	}
	else
	{
		object->bonus_1.growth = -object->bonus_1.growth;
		ram.balloon_growing++;
		if ((ram.random_number & 3u) != 0u)
		{
			if (bonus_1_stretch_height(object))
				bonus_1_stretch_width(object);
		}
		else
		{
			if (bonus_1_stretch_width(object))
				bonus_1_stretch_height(object);
		}
	}
	object->zoom_x = object->bonus_1.width_zoom >> 8;
	object->zoom_y = object->bonus_1.height_zoom >> 8;
	negated_width = -(object->bonus_1.width_zoom >> 8);
	negated_height = -(object->bonus_1.height_zoom >> 8);
	object->bonus_1.size = ((negated_height + negated_width) & 0xFF00u) | (uint8_t)(negated_height + negated_width);
	scaled_box_size = konami_divx(0x4000u, object->zoom_x) * 0x20u;
	object->box_width = scaled_box_size >> 8;
	object->box_depth = 0x40u;
	scaled_box_size = konami_divx(0x4000u, object->zoom_x) * 0u;
	object->box_dx = scaled_box_size >> 8;
	object->box_dy = 0x20;
	object->box_height = 1u;
	if (object->bonus_1.in_game != 0u)
	{
		object->animation = ANIMATION_RESTART | 6u;
		if ((object->bonus_1.width_zoom >> 8) == 0xB0u && (object->bonus_1.height_zoom >> 8) == 0xB0u)
		{
			object->animation = ANIMATION_RESTART | 5u;
			object->zoom_x = 0x40u;
			object->zoom_y = 0x40u;
		}
	}
}

/* In the first bonus, grows or shrinks the balloon's width by its growth, held between two limits;
   returns true at a limit. */
uint32_t bonus_1_stretch_width(struct object *object)
{
	uint16_t change = 0, width_zoom = 0;
	uint16_t scaled_growth = 0;

	scaled_growth = object->bonus_1.growth;
	width_zoom = object->bonus_1.width_zoom;
	change = ((((uint32_t)width_zoom * width_zoom) >> 16) * scaled_growth) >> 16;
	if (ram.balloon_growing == 0u)
		change = -change;
	change += object->bonus_1.width_zoom;
	if (change > 0xB000u)
	{
		object->bonus_1.width_zoom = 0xB000u;
		return 1u;
	}
	if (change >= 0x4000u)
	{
		object->bonus_1.width_zoom = change;
		return 0u;
	}
	object->bonus_1.width_zoom = 0x4000u;
	return 1u;
}

/* In the first bonus, grows or shrinks the balloon's height by its growth, held between two limits;
   returns true at a limit. */
uint32_t bonus_1_stretch_height(struct object *object)
{
	uint16_t change = 0, height_zoom = 0;
	uint16_t scaled_growth = 0;

	scaled_growth = object->bonus_1.growth;
	height_zoom = object->bonus_1.height_zoom;
	change = ((((uint32_t)height_zoom * height_zoom) >> 16) * scaled_growth) >> 16;
	if (ram.balloon_growing == 0u)
		change = -change;
	change += object->bonus_1.height_zoom;
	if (change > 0xB000u)
	{
		object->bonus_1.height_zoom = 0xB000u;
		return 1u;
	}
	if (change >= 0x2000u)
	{
		object->bonus_1.height_zoom = change;
		return 0u;
	}
	object->bonus_1.height_zoom = 0x2000u;
	return 1u;
}

/* The first bonus: runs a player's balloon by its flight: flying off, or popped. */
void bonus_1_flight(struct object *object)
{
	switch (object->bonus_1.flight & 0x7Fu)
	{
	case BONUS_1_FLY:
		bonus_1_fly(object);
		return;
	case BONUS_1_POPPED:
		bonus_1_popped(object);
		return;
	}
}

/* The first bonus: runs a flying balloon by its flight step: take off, lift off, speed up, rise. */
void bonus_1_fly(struct object *object)
{
	switch (object->bonus_1.flight_step & 0x7Fu)
	{
	case BONUS_1_TAKE_OFF:
		bonus_1_take_off(object);
		return;
	case BONUS_1_LIFT_OFF:
		bonus_1_lift_off(object);
		return;
	case BONUS_1_SPEED_UP:
		bonus_1_speed_up(object);
		return;
	case BONUS_1_RISE:
		bonus_1_rise(object);
		return;
	}
}

/* Bonus 1: a balloon's flight starts: the player holds on to it. */
void bonus_1_take_off(struct object *object)
{
	struct object *blower = NULL, *flyer = NULL, *middle_part_object = NULL;

	flyer = OBJECT(object->bonus_1.flyer);
	flyer->flags = OBJECT_SHOWN;
	flyer->animation = ANIMATION_RESTART | 3u;
	if (object->bonus_1.in_game == 0u)
		flyer->animation = ANIMATION_RESTART | 0x2Bu;
	middle_part_object = OBJECT(object->bonus_1.middle_part);
	middle_part_object->animation = ANIMATION_RESTART | 3u;
	blower = OBJECT(object->bonus_1.blower);
	blower->kind = KIND_MARGE_PORTRAIT;
	blower->animation = ANIMATION_RESTART | 0xFu;
	object->bonus_1.lift_time = 0x20u;
	object->bonus_1.flight_step++;
}

/* Bonus 1: the player and its balloon start rising. */
void bonus_1_lift_off(struct object *object)
{
	struct object *flyer = NULL;

	object->z_speed = 0xA0;
	if (--object->bonus_1.lift_time == 0u)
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
		object->bonus_1.flight = BONUS_1_POPPED;
		object->bonus_1.flight_step = 0u;
	}
	if (object->z > 0x180u)
	{
		object->flags = OBJECT_FREE;
		OBJECT(object->bonus_1.flyer)->flags = OBJECT_FREE;
		ram.bonus_1_balloons_gone++;
	}
}

/* The first bonus: runs a popped balloon by its step: pop, fall, lie, done. */
void bonus_1_popped(struct object *object)
{
	switch (object->bonus_1.flight_step & 0x7Fu)
	{
	case BONUS_1_POP:
		bonus_1_pop(object);
		break;
	case BONUS_1_FALL:
		bonus_1_fall(object);
		break;
	case BONUS_1_LIE:
		bonus_1_lie(object);
		break;
	case BONUS_1_FALL_DONE:
		bonus_1_fall_done();
		break;
	}
	if ((object->animation_flags & ANIMATION_ENDED) != 0u)
		object->flags = OBJECT_FREE;
}

/* The first bonus: the balloon pops with its sound and the player falls. */
void bonus_1_pop(struct object *object)
{
	struct object *flyer = NULL;

	vector_queue_sound(SOUND_BURST);
	object->kind = KIND_FIREMAN_GOON;
	object->animation = ANIMATION_RESTART | 0x13u;
	object->z_speed = 0;
	flyer = OBJECT(object->bonus_1.flyer);
	flyer->kind = KIND_GOON;
	flyer->attributes |= OBJECT_FACES_LEFT;
	flyer->animation = ANIMATION_RESTART | 0xDu;
	object->bonus_1.flight_step++;
}

/* Bonus 1: the popped balloon's player falls to the floor and lands. */
void bonus_1_fall(struct object *object)
{
	struct object *flyer = NULL, *flyer_object = NULL;

	flyer = OBJECT(object->bonus_1.flyer);
	if (vector_apply_gravity(flyer))
	{
		flyer_object = OBJECT(object->bonus_1.flyer);
		flyer_object->animation = ANIMATION_RESTART | 0xEu;
		object->bonus_1.lie_time = 0x60u;
		object->bonus_1.flight_step++;
	}
}

/* Bonus 1: the fallen player lies for 96 frames. */
void bonus_1_lie(struct object *object)
{
	if (--object->bonus_1.lie_time == 0u)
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
	struct object *balloon = NULL;
	uint8_t balloon_count = 0;

	balloon = OBJECT_NUMBER(0);
	for (balloon_count = 0u; balloon_count < 4u; balloon_count++)
	{
		if (balloon->bonus_1.size >= 0x1A0u)
			return 1u;
		balloon = AFTER(balloon, 2);
	}
	return 0u;
}

/* The bonuses' timer: counts a frame down (carry when the time is up). */
uint32_t bonus_timer_tick(void)
{
	uint8_t frames = 0, seconds = 0, old_frames = 0;

	old_frames = ram.bonus_frames;
	if (old_frames == 0u)
	{
		ram.bonus_frames = old_frames;
		seconds = ram.bonus_seconds;
		if (seconds != 0u)
		{
			ram.bonus_seconds = bcd_add8(seconds, 0x99u);
			ram.bonus_frames = 0x98u;
			return 0u;
		}
		ram.bonus_draw_x = 0xE0u;
		ram.bonus_draw_y = 0xB8;
		bonus_draw_timer();
		return 1u;
	}
	frames = bcd_add8(old_frames, 0x99u);
	if (frames == 0u)
	{
		ram.bonus_frames = frames;
		seconds = ram.bonus_seconds;
		if (seconds != 0u)
		{
			ram.bonus_seconds = bcd_add8(seconds, 0x99u);
			ram.bonus_frames = 0x98u;
			return 0u;
		}
		ram.bonus_draw_x = 0xE0u;
		ram.bonus_draw_y = 0xB8;
		bonus_draw_timer();
		return 1u;
	}
	frames = bcd_add8(frames, 0x99u);
	if (frames != 0u)
	{
		ram.bonus_frames = frames;
		return 0u;
	}
	ram.bonus_frames = frames;
	seconds = ram.bonus_seconds;
	if (seconds != 0u)
	{
		ram.bonus_seconds = bcd_add8(seconds, 0x99u);
		ram.bonus_frames = 0x98u;
		return 0u;
	}
	ram.bonus_draw_x = 0xE0u;
	ram.bonus_draw_y = 0xB8;
	bonus_draw_timer();
	return 1u;
}

/* Does nothing: the bonuses' timer is not drawn (the drawing after it, unused_bonus_draw_timer_digits,
   nothing calls). */
void bonus_draw_timer(void)
{
}

/* Unused: would draw the bonus timer's 4 digits, seconds and frames, as sprites. */
void unused_bonus_draw_timer_digits(void)
{
	struct object *object = NULL;
	uint8_t digit_count = 0, seconds_tens = 0;

	object = OBJECT_NUMBER(9);
	for (digit_count = 4u; digit_count != 0u; digit_count--)
	{
		object->flags = OBJECT_SHOWN;
		object->kind = KIND_SCREEN_PIECES;
		object->x = ram.bonus_draw_x;
		ram.bonus_draw_x += 0x10u;
		object->y = 0xA0;
		object->z = ram.bonus_draw_y;
		if (digit_count == 3u)
			ram.bonus_draw_x += 8u;
		object = AFTER(object, 1);
	}
	object = OBJECT_NUMBER(9);
	seconds_tens = ram.bonus_seconds >> 4;
	if (seconds_tens == 0u)
		object->flags = OBJECT_FREE;
	object->animation = seconds_tens - 0x50u;
	object = AFTER(object, 1);
	object->animation = (ram.bonus_seconds & 0xFu) - 0x50u;
	object = AFTER(object, 1);
	object->animation = (ram.bonus_frames >> 4) - 0x50u;
	AFTER(object, 1)->animation = (ram.bonus_frames & 0xFu) - 0x50u;
}

/* Does nothing: the sign that would go with bonus 1 (unused_bonus_1_put_sign, right after it) is not
   put. */
void bonus_1_draw_sign(void)
{
}

/* Unused: would put a sign at the bonus screen's drawing position. */
void unused_bonus_1_put_sign(void)
{
	OBJECT_NUMBER(8)->flags = OBJECT_SHOWN;
	OBJECT_NUMBER(8)->kind = KIND_SCREEN_PIECES;
	OBJECT_NUMBER(8)->animation = ANIMATION_RESTART | 0xFu;
	OBJECT_NUMBER(8)->x = ram.bonus_draw_x;
	OBJECT_NUMBER(8)->y = 0xA0;
	OBJECT_NUMBER(8)->z = ram.bonus_draw_y;
}

/* Bonus 1: puts each player's balloon and its three parts (the character blowing, the part between and
   the one that flies with it), the absent players' in their own look. */
void bonus_1_put_players(void)
{
	uint8_t player_number = 0, record_number = 0;
	struct object *balloon = NULL, *object = NULL, *placed_part = NULL, *player_object = NULL;
	struct object_variable *part_link = NULL;

	balloon = OBJECT_NUMBER(0);
	for (player_number = 0u; player_number < 4u; player_number++)
	{
		object = bonus_put_placement(balloon, player_number);
		if (balloon->bonus_1.in_game == 0u)
			object = bonus_put_placement(balloon, 0x10u);
		object->flags = object->flags;
		balloon->timer = 1u;
		balloon->zoom_x = 0x40u;
		if (balloon->bonus_1.in_game == 0u)
			balloon->zoom_x = 0xB0u;
		balloon->bonus_1.width_zoom = (balloon->bonus_1.width_zoom & 0xFFu) | 0xB000u;
		balloon->zoom_y = 0x40u;
		if (balloon->bonus_1.in_game == 0u)
			balloon->zoom_y = 0xB0u;
		balloon->bonus_1.height_zoom = (balloon->bonus_1.height_zoom & 0xFFu) | 0xB000u;
		balloon = AFTER(balloon, 2);
	}
	player_object = OBJECT_NUMBER(0);
	for (ram.balloon_player_number = 0u; ram.balloon_player_number != 4u; ram.balloon_player_number++)
	{
		for (ram.balloon_part = 0u; ram.balloon_part != 3u; ram.balloon_part++)
		{
			record_number = (ram.balloon_part << 2) + ram.balloon_player_number + 4u;
			placed_part = bonus_put_placement(player_object, record_number);
			if (player_object->bonus_1.in_game == 0u)
				placed_part = bonus_put_placement(placed_part, 0x11u + ram.balloon_part);
			part_link = OBJECT_VARIABLE(ADDRESS(player_object) + ram.balloon_part * 2 + 0x33);
			part_link->object = ADDRESS(placed_part);
		}
		OBJECT(player_object->bonus_1.flyer)->flags = OBJECT_FREE;
		player_object = AFTER(player_object, 2);
	}
}

/* The bonuses: puts the given record of bonus_placements (its object, or the caller's where it says
   FFFF; its kind, animation, x and height, FFFF keeping the old one) and hands back the object. */
struct object *bonus_put_placement(struct object *default_object, uint8_t record_number)
{
	uint16_t placement_x = 0;
	int16_t z = 0;
	struct object *placed = NULL;
	const struct placement *placement_record = NULL;

	placement_record = bonus_placements[record_number];
	placed = OBJECT(placement_record->object);
	if (ADDRESS(placed) == 0xFFFFu)
		placed = default_object;
	placed->flags |= OBJECT_SHOWN;
	placed->kind = placement_record->kind;
	placed->animation = placement_record->animation | ANIMATION_RESTART;
	placement_x = placement_record->x;
	if (placement_x != 0xFFFFu)
		placed->x = placement_x;
	placed->y = 0xB0;
	z = placement_record->z;
	if (z != -1)
		placed->z = z;
	return placed;
}

/* Bonus 1: copies each player in the game's newly pressed controls into its bonus record. */
void bonus_1_take_presses(void)
{
	const struct bonus_player *bonus_player = NULL;
	struct object *balloon = NULL;
	uint8_t player_counter = 0;

	balloon = OBJECT_NUMBER(0);
	for (player_counter = 0u; player_counter < 4u; player_counter++)
	{
		if (balloon->bonus_1.in_game != 0u)
		{
			bonus_player = bonus_1_player_records[player_counter];
			BYTE_VARIABLE(bonus_player->presses)->value = BYTE_VARIABLE(bonus_player->controls_pressed)->value;
		}
		balloon = AFTER(balloon, 2);
	}
}

/* Bonus 1: gives each absent player a press rate (frames between presses) for its balloon to blow by
   itself. */
void bonus_1_set_absent_rates(void)
{
	struct object *player_object = NULL;
	uint8_t player_counter = 0, record_index = 0;

	ram.absent_player_seen = 0u;
	record_index = ram.random_number & 3u;
	for (player_counter = 0u; player_counter < 4u; player_counter++)
	{
		player_object = OBJECT(bonus_1_player_records[record_index]->object);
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
	}
}

/* Bonus 1: the absent players press by themselves, one press each so many frames. */
void bonus_1_absent_presses(void)
{
	const struct bonus_player *bonus_player = NULL;
	struct object *balloon = NULL;
	uint8_t player_counter = 0;

	balloon = OBJECT_NUMBER(0);
	for (player_counter = 0u; player_counter < 4u; player_counter++)
	{
		if (balloon->bonus_1.in_game == 0u)
		{
			bonus_player = bonus_1_player_records[player_counter];
			if (balloon->bonus_1.press_wait != 0u)
			{
				BYTE_VARIABLE(bonus_player->presses)->value = 0u;
				balloon->bonus_1.press_wait--;
			}
			else
			{
				BYTE_VARIABLE(bonus_player->presses)->value = 0x10u;
				balloon->bonus_1.press_wait = balloon->bonus_1.press_rate;
			}
		}
		balloon = AFTER(balloon, 2);
	}
}

/* The first bonus: plays the press sound when a player presses, at most once each 32 frames. */
void bonus_1_press_sound(void)
{
	const struct bonus_player *bonus_player = NULL;
	uint8_t presses = 0, player_counter = 0;

	if ((ram.bonus_1_press_sound_frames & 0x80u) == 0u)
		ram.bonus_1_press_sound_frames++;
	presses = 0u;
	for (player_counter = 0u; player_counter < 4u; player_counter++)
	{
		bonus_player = bonus_1_player_records[player_counter];
		presses |= BYTE_VARIABLE(bonus_player->presses)->value;
	}
	if ((presses & 0x3Fu) != 0u && ram.bonus_1_press_sound_frames > 0x20u)
	{
		ram.bonus_1_press_sound_frames = 0u;
		vector_queue_sound(SOUND_BONUS_1_BLOW);
	}
}

/* Bonus 1: marks each player's object with whether the player is in the game. */
void bonus_mark_players_in_game(void)
{
	uint8_t player_bit = 0, players_left = 0;
	struct object *balloon = NULL;

	balloon = OBJECT_NUMBER(0);
	player_bit = 1u;
	for (players_left = 4u; players_left != 0u; players_left--)
	{
		balloon->bonus_1.in_game = 0u;
		if ((player_bit & ram.players_playing) != 0u)
			balloon->bonus_1.in_game++;
		player_bit <<= 1;
		balloon = AFTER(balloon, 2);
	}
}

/* Bonus 1: has the 4 players' objects drawn zoomed (by their balloon's size). */
uint8_t bonus_1_zoom_players(void)
{
	uint8_t players_left = 0;
	struct object *object = NULL;

	object = OBJECT_NUMBER(0);
	for (players_left = 4u; players_left != 0u; players_left--)
	{
		object->flags |= OBJECT_ZOOMED;
		object = AFTER(object, 2);
	}
	return players_left;
}

/* The bonuses' introduction: runs the camera's pan by its step; carry when it is over. */
uint32_t bonus_pan(void)
{
	switch (ram.step_subphase & 0x7Fu)
	{
	case BONUS_PAN_START:
		return bonus_pan_start(PLAYER_COUNTERS(gauge_player_records[3]->counters));
	case BONUS_PAN_UP:
		return bonus_pan_up();
	}
	unreachable();
}

/* The bonuses' introduction: shows the title's object and starts the camera's pan. */
uint32_t bonus_pan_start(struct player_counters *player_counters)
{
	player_counters->seconds = 0x80u;
	ACROSS16(AFTER(player_counters, 2)->gauge_delay, 0) = 0x70u;
	AFTER(player_counters, 1)->gauge_step = 0x20u;
	ram.step_subphase++;
	return 0u;
}

/* The bonuses' introduction: pans the view up 3 a frame, the backdrop rising with it, until it has gone
   round (carry). */
uint32_t bonus_pan_up(void)
{
	uint16_t scroll_y_read = 0;

	OBJECT_NUMBER(8)->z_speed = 0x300;
	scroll_y_read = ram.layer_a_scroll_y;
	ram.layer_a_scroll_y = scroll_y_read + 3u;
	if (scroll_y_read <= (uint16_t)(scroll_y_read + 3u))
		return 0u;
	ram.layer_a_scroll_y = 0u;
	OBJECT_NUMBER(8)->z_speed = 0;
	OBJECT_NUMBER(8)->z = 0xCF;
	OBJECT_NUMBER(8)->animation_flags = ANIMATION_DRAW_NOW;
	ram.step_subphase = BONUS_PAN_START;
	return 1u;
}

/* The bonuses' introduction: shows the press hints in turn, one pair after the other with a gap between. */
void bonus_blink_hints(void)
{
	switch ((ram.frame_count & 0x60u) >> 5)
	{
	case BONUS_HIDE_HINTS:
	case BONUS_HIDE_HINTS_2:
		bonus_hide_hints();
		return;
	case BONUS_SHOW_HINTS_1:
		bonus_show_hints_1();
		return;
	case BONUS_SHOW_HINTS_2:
		bonus_show_hints_2();
		return;
	}
}

/* The bonuses' introduction: hides the press hints. */
void bonus_hide_hints(void)
{
	OBJECT_NUMBER(9)->flags = OBJECT_FREE;
	OBJECT_NUMBER(10)->flags = OBJECT_FREE;
}

/* The bonuses' introduction: shows the first pair of press hints. */
void bonus_show_hints_1(void)
{
	struct object *object = NULL;

	object = bonus_put_placement(NULL, 0x15u);
	object->flags = OBJECT_SHOWN;
	object = bonus_put_placement(NULL, 0x16u);
	object->flags = OBJECT_SHOWN;
	object->attributes = OBJECT_PRIORITY_2;
}

/* The bonuses' introduction: shows the second pair of press hints. */
void bonus_show_hints_2(void)
{
	struct object *object = NULL;

	object = bonus_put_placement(NULL, 0x17u);
	object->flags = OBJECT_SHOWN;
	object = bonus_put_placement(NULL, 0x18u);
	object->flags = OBJECT_SHOWN;
	object->attributes = OBJECT_PRIORITY_2;
}

/* The bonuses: puts the backdrop from the bonus placements back when its object is off. */
void bonus_keep_backdrop(void)
{
	struct object *backdrop = NULL, *object = NULL;

	backdrop = OBJECT(bonus_placements[25]->object);
	if (backdrop->flags != OBJECT_FREE)
		return;
	object = bonus_put_placement(backdrop, 0x19u);
	object->flags = OBJECT_SHOWN;
}

/* The bonuses' introduction: shows the bonus' title by its step: a wait, then the title and its sound. */
void bonus_title(uint8_t bonus_number)
{
	switch (ram.bonus_title_step & 0x7Fu)
	{
	case BONUS_TITLE_WAIT:
		bonus_title_wait();
		return;
	case BONUS_TITLE_SHOW:
		bonus_title_show(bonus_number);
		return;
	case BONUS_TITLE_DONE:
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
void bonus_title_show(uint8_t bonus_number)
{
	struct object *title = NULL;
	uint8_t bonus_index = 0;

	if (--ram.bonus_title_frames != 0u)
		return;
	bonus_index = bonus_number;
	bonus_number += 0x1Au;
	title = bonus_put_placement(NULL, bonus_number);
	title->flags = OBJECT_SHOWN;
	vector_queue_sound(bonus_intro_sounds[bonus_index & 0x7Fu]);
	ram.bonus_title_step++;
}

/* The bonuses' introduction: the title is up (nothing more to do). */
void bonus_title_done(void)
{
}

/* The bonuses' end: each player in first place gets 20 health, up to the full 40. */
void bonus_reward_winners(void)
{
	struct player_values *values = NULL;
	struct object *box = NULL;
	uint8_t boxes_to_check = 0;

	box = OBJECT_NUMBER(14);
	values = PLAYER_VALUES(ADDRESS(&ram.player_variables));
	for (boxes_to_check = 0u; boxes_to_check < 4u; boxes_to_check++)
	{
		if (box->bonus_results.look == 3u && box->bonus_results.place == 1u && box->bonus_results.no_points == 0u)
		{
			values->kept_life += 0x14u;
			if (values->kept_life > 0x28u)
				values->kept_life = 0x28u;
		}
		box = AFTER(box, 2);
		values = AFTER(values, 1);
	}
}
