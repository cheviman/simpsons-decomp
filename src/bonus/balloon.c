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
	ram.bonus_draw_x = 124;
	ram.bonus_draw_y = 152;
	ram.portrait_animation = 16;
	bonus_show_player_portraits();
	uint8_t players_left = bonus_1_zoom_players();
	switch (ram.scene_state & 0x7F)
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
	uint8_t state_number = ram.bonus_2_state;

	if ((int8_t)state_number < BONUS_2_SET_UP)
	{
		state_number = BONUS_2_SET_UP;
		ram.bonus_2_state = BONUS_2_SET_UP;
	}
	switch (state_number & 0x7F)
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
	switch (object->state & 0x7F)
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
	case WRESTLER_BEATEN & 0x7F:
		wrestler_beaten(object, state);
		break;
	case WRESTLER_KNOCKED_DOWN & 0x7F:
		wrestler_knocked_down(object);
		break;
	case WRESTLER_FLINCH & 0x7F:
		wrestler_flinch(object);
		break;
	}
	wrestler_keep_in_area(object);
	boss_shade_by_vitality(object, wrestler_gauge_piece_health_by_players[ram.player_count - 1], 0);
}

/* Runs bonus 1's introduction: the title, the camera's pan and a character showing how to blow up the
   balloon. */
void bonus_1_intro(void)
{
	bonus_title(0);
	switch (ram.scene_state & 0x7F)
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
	switch (ram.bonus_2_state & 0x7F)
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
	switch (object->state & 0x7F)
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
	bonus_keep_backdrop();
	bonus_mark_players_in_game();
	bonus_1_put_players();
	struct object *balloon = OBJECT_NUMBER(0);
	ram.intro_player_shown = 0;
	for (ram.intro_player_number = 0; ram.intro_player_number < 4; ram.intro_player_number++)
	{
		if (!balloon->bonus_1.in_game || ram.intro_player_shown)
		{
			balloon->flags = OBJECT_FREE;
			flyer_of(balloon)->flags = OBJECT_FREE;
			middle_part_of(balloon)->flags = OBJECT_FREE;
			blower_of(balloon)->flags = OBJECT_FREE;
		}
		else
		{
			balloon->attributes = OBJECT_PRIORITY_3;
			ram.bonus_1_intro_player = ram.intro_player_number;
			ram.intro_player_shown++;
			balloon->x = 156;
			balloon->y = 232;
			balloon->z = 40;
			struct object *placed_part = blower_of(balloon);
			placed_part->x = 174;
			placed_part->y = 232;
			placed_part->z = 0;
			flyer_of(balloon)->flags = OBJECT_FREE;
			placed_part = middle_part_of(balloon);
			placed_part->x = 174;
			placed_part->y = 232;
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
	bonus_blink_hints();
	const struct bonus_player *bonus_player = bonus_1_player_records[ram.bonus_1_intro_player];
	struct object *player_balloon = bonus_player_object_of(bonus_player);
	player_balloon->flags |= OBJECT_ZOOMED;
	bonus_player_presses_of(bonus_player)->value = 0;
	if (!(ram.frame_count & 3))
		bonus_player_presses_of(bonus_player)->value = 0x10;
	bonus_1_press_sound();
	bonus_1_blow(player_balloon, bonus_player, ram.bonus_1_intro_player);
}

/* Bonus 1's contest, first state: runs its start by the sub-state. */
void bonus_1_contest_start(void)
{
	ram.portrait_animation = 16;
	switch (ram.scene_substate & 0x7F)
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
	ELEMENT(ram.bonus_1_presses, 0) = 0;
	ELEMENT(ram.bonus_1_presses, 1) = 0;
	ELEMENT(ram.bonus_1_presses, 2) = 0;
	ELEMENT(ram.bonus_1_presses, 3) = 0;
	ram.bonus_seconds = 0x10;
	bonus_mark_players_in_game();
	bonus_1_set_absent_rates();
	bonus_1_put_players();
	ram.scene_countdown = 96;
	ram.scene_substate++;
}

/* Draws the contest's sign and the time beside it. */
static void bonus_1_draw_sign_and_time(void)
{
	ram.bonus_draw_x = 184;
	ram.bonus_draw_y = 184;
	bonus_1_draw_sign();
	ram.bonus_draw_x += 40;
	bonus_draw_timer();
}

/* Bonus 1's contest: shows the READY sign for 96 frames while the balloons stay as they are. */
void bonus_1_contest_ready(void)
{
	bonus_show_ready();
	bonus_1_blow_all();
	bonus_1_draw_sign_and_time();
	if (--ram.scene_countdown == 0)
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
	switch (ram.scene_substate & 0x7F)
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

/* Stops the one who blows a balloon up, and the balloon's middle, at rest. */
static void balloon_stop_blowing(struct object *balloon)
{
	struct object *blower = blower_of(balloon);

	blower->animation = ANIMATION_RESTART | 1;
	if (!balloon->bonus_1.in_game)
		blower->animation = ANIMATION_RESTART | 41;
	middle_part_of(balloon)->animation = ANIMATION_RESTART | 1;
}

/* Bonus 1's contest: shows GO and counts the time down; when a balloon is full or the time is up, stops
   the balloons and keeps each player's result (from its balloon's size) for the ranking. */
void bonus_1_blow_until_done(void)
{
	bonus_show_go();
	if (!bonus_1_any_balloon_full())
	{
		if (!bonus_timer_tick())
		{
			bonus_1_draw_sign_and_time();
			return;
		}
	}
	struct object *balloon = OBJECT_NUMBER(0);
	for (uint8_t balloon_count = 0; balloon_count < 4; balloon_count++)
	{
		balloon_stop_blowing(balloon);
		uint16_t size_over_minimum = balloon->bonus_1.size - 160;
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
	switch (ram.scene_substate & 0x7F)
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
		bonus_1_end(ram.scene_substate << 1, step_offset_and_b);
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
	if (!bonus_results())
		return;
	struct object *balloon = OBJECT_NUMBER(0);
	struct byte_variable *result_place = BYTE_VARIABLE(ADDRESS(&ram.results_places));
	struct byte_variable *flight_wait = BYTE_VARIABLE(ADDRESS(&ram.bonus_1_flight_waits));
	for (uint8_t player_counter = 0; player_counter < 4; player_counter++)
	{
		balloon->bonus_1.flight = 0;
		balloon->bonus_1.flight_step = 0;
		balloon->bonus_1.too_small = 0;
		if (balloon->bonus_1.size <= 352)
		{
			balloon->bonus_1.too_small++;
			struct object *blower = blower_of(balloon);
			blower->animation = ANIMATION_RESTART | 2;
			if (!balloon->bonus_1.in_game)
				blower->animation = ANIMATION_RESTART | 42;
			middle_part_of(balloon)->animation = ANIMATION_RESTART | 1;
		}
		flight_wait->value = 15 * result_place->value;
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
	ram.balloons_growing = 0;
	struct object *balloon = OBJECT_NUMBER(0);
	for (uint8_t player_counter = 0; player_counter < 4; player_counter++)
	{
		if (balloon->bonus_1.too_small != 0)
		{
			if (balloon->bonus_1.size > 352)
			{
				balloon->bonus_1.too_small = 0;
				balloon_stop_blowing(balloon);
			}
			else
			{
				const struct bonus_player *bonus_player = bonus_1_player_records[player_counter];

				bonus_player_presses_of(bonus_player)->value = 0;
				if (!(ram.frame_count & 1))
					bonus_player_presses_of(bonus_player)->value = 0x10;
				bonus_1_blow(balloon, bonus_player, player_counter);
			}
		}
		ram.balloons_growing |= balloon->bonus_1.too_small;
		balloon = AFTER(balloon, 2);
	}
	if (!ram.balloons_growing)
	{
		vector_queue_sound(SONG_AFTER_BONUS_1);
		ram.scene_substate++;
	}
	bonus_1_press_sound();
}

/* Bonus 1's end: after each player's wait, runs its balloon's flight; goes on when all four are gone. */
void bonus_1_fly_away(void)
{
	ram.bonus_1_balloons_gone = 0;
	struct object *player_object = OBJECT_NUMBER(0);
	struct byte_variable *wait_place = BYTE_VARIABLE(ADDRESS(&ram.bonus_1_flight_waits));
	for (uint8_t player_counter = 0; player_counter < 4; player_counter++)
	{
		if (wait_place->value != 0)
			wait_place->value--;
		else
			bonus_1_flight(player_object);
		player_object = AFTER(player_object, 2);
		wait_place = AFTER(wait_place, 1);
	}
	if (ram.bonus_1_balloons_gone == 4)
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
	bonus_1_press_sound();
	struct object *player_object = OBJECT_NUMBER(0);
	for (ram.blowing_player_number = 0; ram.blowing_player_number < 4; ram.blowing_player_number++)
	{
		bonus_1_blow(player_object, bonus_1_player_records[ram.blowing_player_number], ram.blowing_player_number);
		player_object = AFTER(player_object, 2);
	}
}

/* What a press does: the player blows and the balloon grows for 16 frames; without one, after them, it
   shrinks. */
static void bonus_1_take_press(struct object *object, const struct bonus_player *record)
{
	if (!(bonus_player_presses_of(record)->value & 0x30))
	{
		if (object->bonus_1.growing == 0)
		{
			struct object *blower = blower_of(object);

			if (blower->animation_flags & ANIMATION_ENDED)
				object->timer = 1;
			if (object->timer != 0)
			{
				blower->animation_flags |= ANIMATION_HELD;
				middle_part_of(object)->animation = ANIMATION_RESTART | 1;
			}
			object->bonus_1.growth = -0x1800;
		}
		else
			object->bonus_1.growing--;
	}
	else
	{
		object->timer = 0;
		struct object *blower = blower_of(object);
		blower->animation = 2;
		if (!object->bonus_1.in_game)
			blower->animation = 42;
		blower->animation_flags &= ~ANIMATION_HELD;
		struct object *middle_part = middle_part_of(object);
		if (2 != middle_part->animation)
			middle_part->animation = ANIMATION_RESTART | 2;
		object->bonus_1.growth = 0x1C00;
		object->bonus_1.growing = 16;
	}
}

/* Stretches the balloon by its growth, or shrinks it: at random its height first or its width. */
static void bonus_1_stretch(struct object *object)
{
	ram.balloon_growing = 0;
	if (object->bonus_1.growth >= 0)
	{
		if ((object->flags & OBJECT_WAS_HIT) || (ram.random_number & 3))
		{
			if (bonus_1_stretch_height(object))
				bonus_1_stretch_width(object);
		}
		else if (bonus_1_stretch_width(object))
			bonus_1_stretch_height(object);
	}
	else
	{
		object->bonus_1.growth = -object->bonus_1.growth;
		ram.balloon_growing++;
		if (ram.random_number & 3)
		{
			if (bonus_1_stretch_height(object))
				bonus_1_stretch_width(object);
		}
		else if (bonus_1_stretch_width(object))
			bonus_1_stretch_height(object);
	}
}

/* Bonus 1: one player's balloon: a press makes it grow for 16 frames, else it shrinks; its zoom follows
   its size, and at the smallest it shows empty. */
void bonus_1_blow(struct object *object, const struct bonus_player *record, uint8_t player_number)
{
	ram.blowing_player = player_number;
	if (ram.scene_state == 0)
	{
		blower_of(object)->animation_flags |= ANIMATION_HELD;
		return;
	}
	object->animation_flags &= ~ANIMATION_HELD;
	object->bonus_1.growth = 0;
	bonus_1_take_press(object, record);
	bonus_1_stretch(object);
	object->zoom_x = object->bonus_1.width_zoom >> 8;
	object->zoom_y = object->bonus_1.height_zoom >> 8;
	uint8_t negated_width = -(object->bonus_1.width_zoom >> 8);
	uint8_t negated_height = -(object->bonus_1.height_zoom >> 8);
	object->bonus_1.size = negated_height + negated_width;
	uint16_t scaled_box_size = konami_divx(0x4000, object->zoom_x) * 32;
	object->box_width = scaled_box_size >> 8;
	object->box_depth = 64;
	scaled_box_size = konami_divx(0x4000, object->zoom_x) * 0;
	object->box_dx = scaled_box_size >> 8;
	object->box_dy = 32;
	object->box_height = 1;
	if (object->bonus_1.in_game)
	{
		object->animation = ANIMATION_RESTART | 6;
		if ((object->bonus_1.width_zoom >> 8) == (NORMAL_SIZE * 11) / 4 && (object->bonus_1.height_zoom >> 8) == (NORMAL_SIZE * 11) / 4)
		{
			object->animation = ANIMATION_RESTART | 5;
			object->zoom_x = NORMAL_SIZE;
			object->zoom_y = NORMAL_SIZE;
		}
	}
}

/* In the first bonus, grows or shrinks the balloon's width by its growth, held between two limits;
   returns true at a limit. */
bool bonus_1_stretch_width(struct object *object)
{
	uint16_t scaled_growth = object->bonus_1.growth;
	uint16_t width_zoom = object->bonus_1.width_zoom;
	uint16_t change = ((((uint32_t)width_zoom * width_zoom) >> 16) * scaled_growth) >> 16;

	if (!ram.balloon_growing)
		change = -change;
	change += object->bonus_1.width_zoom;
	if (change > (((NORMAL_SIZE * 11) / 4) << 8))
	{
		object->bonus_1.width_zoom = ((NORMAL_SIZE * 11) / 4) << 8;
		return true;
	}
	if (change >= (NORMAL_SIZE << 8))
	{
		object->bonus_1.width_zoom = change;
		return false;
	}
	object->bonus_1.width_zoom = NORMAL_SIZE << 8;
	return true;
}

/* In the first bonus, grows or shrinks the balloon's height by its growth, held between two limits;
   returns true at a limit. */
bool bonus_1_stretch_height(struct object *object)
{
	uint16_t scaled_growth = object->bonus_1.growth;
	uint16_t height_zoom = object->bonus_1.height_zoom;
	uint16_t change = ((((uint32_t)height_zoom * height_zoom) >> 16) * scaled_growth) >> 16;

	if (!ram.balloon_growing)
		change = -change;
	change += object->bonus_1.height_zoom;
	if (change > (((NORMAL_SIZE * 11) / 4) << 8))
	{
		object->bonus_1.height_zoom = ((NORMAL_SIZE * 11) / 4) << 8;
		return true;
	}
	if (change >= ((NORMAL_SIZE / 2) << 8))
	{
		object->bonus_1.height_zoom = change;
		return false;
	}
	object->bonus_1.height_zoom = (NORMAL_SIZE / 2) << 8;
	return true;
}

/* The first bonus: runs a player's balloon by its flight: flying off, or popped. */
void bonus_1_flight(struct object *object)
{
	switch (object->bonus_1.flight & 0x7F)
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
	switch (object->bonus_1.flight_step & 0x7F)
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
	struct object *flyer = flyer_of(object);

	flyer->flags = OBJECT_SHOWN;
	flyer->animation = ANIMATION_RESTART | 3;
	if (!object->bonus_1.in_game)
		flyer->animation = ANIMATION_RESTART | 43;
	middle_part_of(object)->animation = ANIMATION_RESTART | 3;
	struct object *blower = blower_of(object);
	blower->kind = KIND_MARGE_PORTRAIT;
	blower->animation = ANIMATION_RESTART | 15;
	object->bonus_1.lift_time = 32;
	object->bonus_1.flight_step++;
}

/* Bonus 1: the player and its balloon start rising. */
void bonus_1_lift_off(struct object *object)
{
	object->z_speed = PIXELS(5) / 8;
	if (--object->bonus_1.lift_time == 0)
	{
		flyer_of(object)->z_speed = object->z_speed;
		object->bonus_1.flight_step++;
	}
}

/* Bonus 1: the flying player and balloon rise faster. */
void bonus_1_speed_up(struct object *object)
{
	object->z_speed += PIXELS(1) / 32;
	flyer_of(object)->z_speed += PIXELS(1) / 32;
	object->bonus_1.flight_step++;
}

/* Bonus 1: the flying player and balloon rise faster; an absent player's balloon pops on the way up, and
   one past the top is gone. */
void bonus_1_rise(struct object *object)
{
	object->z_speed += PIXELS(1) / 32;
	flyer_of(object)->z_speed += PIXELS(1) / 32;
	if (!object->bonus_1.in_game && object->z > 128u)
	{
		object->bonus_1.flight = BONUS_1_POPPED;
		object->bonus_1.flight_step = 0;
	}
	if (object->z > 384u)
	{
		object->flags = OBJECT_FREE;
		flyer_of(object)->flags = OBJECT_FREE;
		ram.bonus_1_balloons_gone++;
	}
}

/* The first bonus: runs a popped balloon by its step: pop, fall, lie, done. */
void bonus_1_popped(struct object *object)
{
	switch (object->bonus_1.flight_step & 0x7F)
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
	if (object->animation_flags & ANIMATION_ENDED)
		object->flags = OBJECT_FREE;
}

/* The first bonus: the balloon pops with its sound and the player falls. */
void bonus_1_pop(struct object *object)
{
	vector_queue_sound(SOUND_BURST);
	object->kind = KIND_FIREMAN_GOON;
	object->animation = ANIMATION_RESTART | 19;
	object->z_speed = 0;
	struct object *flyer = flyer_of(object);
	flyer->kind = KIND_GOON;
	flyer->attributes |= OBJECT_FACES_LEFT;
	flyer->animation = ANIMATION_RESTART | 13;
	object->bonus_1.flight_step++;
}

/* Bonus 1: the popped balloon's player falls to the floor and lands. */
void bonus_1_fall(struct object *object)
{
	if (vector_apply_gravity(flyer_of(object)))
	{
		flyer_of(object)->animation = ANIMATION_RESTART | 14;
		object->bonus_1.lie_time = 96;
		object->bonus_1.flight_step++;
	}
}

/* Bonus 1: the fallen player lies for 96 frames. */
void bonus_1_lie(struct object *object)
{
	if (--object->bonus_1.lie_time == 0)
		object->bonus_1.flight_step++;
}

/* Bonus 1: counts the fallen player as gone. */
void bonus_1_fall_done(void)
{
	ram.bonus_1_balloons_gone++;
}

/* Bonus 1: whether a player's balloon has grown past its limit. */
bool bonus_1_any_balloon_full(void)
{
	struct object *balloon = OBJECT_NUMBER(0);

	for (uint8_t balloon_count = 0; balloon_count < 4; balloon_count++)
	{
		if (balloon->bonus_1.size >= 416)
			return true;
		balloon = AFTER(balloon, 2);
	}
	return false;
}

/* The bonuses' timer: counts a frame down (true when the time is up). */
bool bonus_timer_tick(void)
{
	uint8_t old_frames = ram.bonus_frames;

	if (old_frames == 0)
		ram.bonus_frames = old_frames;
	else
	{
		uint8_t frames = bcd_add8(old_frames, 0x99);

		if (frames == 0)
			ram.bonus_frames = frames;
		else
		{
			frames = bcd_add8(frames, 0x99);
			ram.bonus_frames = frames;
			if (frames != 0)
				return false;
		}
	}
	uint8_t seconds = ram.bonus_seconds;
	if (seconds != 0)
	{
		ram.bonus_seconds = bcd_add8(seconds, 0x99);
		ram.bonus_frames = 0x98;
		return false;
	}
	ram.bonus_draw_x = 224;
	ram.bonus_draw_y = 184;
	bonus_draw_timer();
	return true;
}

/* Does nothing: the bonuses' timer is not drawn (the drawing after it, unused_bonus_draw_timer_digits,
   nothing calls). */
void bonus_draw_timer(void)
{
}

/* Unused: would draw the bonus timer's 4 digits, seconds and frames, as sprites. */
void unused_bonus_draw_timer_digits(void)
{
	struct object *object = OBJECT_NUMBER(9);

	for (uint8_t digit_count = 4; digit_count != 0; digit_count--)
	{
		object->flags = OBJECT_SHOWN;
		object->kind = KIND_SCREEN_PIECES;
		object->x = ram.bonus_draw_x;
		ram.bonus_draw_x += 16;
		object->y = 160;
		object->z = ram.bonus_draw_y;
		if (digit_count == 3)
			ram.bonus_draw_x += 8;
		object = AFTER(object, 1);
	}
	object = OBJECT_NUMBER(9);
	uint8_t seconds_tens = ram.bonus_seconds >> 4;
	if (seconds_tens == 0)
		object->flags = OBJECT_FREE;
	object->animation = seconds_tens - 0x50;
	object = AFTER(object, 1);
	object->animation = (ram.bonus_seconds & 0xF) - 0x50;
	object = AFTER(object, 1);
	object->animation = (ram.bonus_frames >> 4) - 0x50;
	AFTER(object, 1)->animation = (ram.bonus_frames & 0xF) - 0x50;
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
	OBJECT_NUMBER(8)->animation = ANIMATION_RESTART | 15;
	OBJECT_NUMBER(8)->x = ram.bonus_draw_x;
	OBJECT_NUMBER(8)->y = 160;
	OBJECT_NUMBER(8)->z = ram.bonus_draw_y;
}

/* Bonus 1: puts each player's balloon and its three parts (the character blowing, the part between and
   the one that flies with it), the absent players' in their own look. */
void bonus_1_put_players(void)
{
	struct object *balloon = OBJECT_NUMBER(0);

	for (uint8_t player_number = 0; player_number < 4; player_number++)
	{
		struct object *object = bonus_put_placement(balloon, player_number);

		if (!balloon->bonus_1.in_game)
			object = bonus_put_placement(balloon, 16);
		object->flags = object->flags;
		balloon->timer = 1;
		balloon->zoom_x = NORMAL_SIZE;
		if (!balloon->bonus_1.in_game)
			balloon->zoom_x = (NORMAL_SIZE * 11) / 4;
		HIGH_BYTE(balloon->bonus_1.width_zoom) = 0xB0;
		balloon->zoom_y = NORMAL_SIZE;
		if (!balloon->bonus_1.in_game)
			balloon->zoom_y = (NORMAL_SIZE * 11) / 4;
		HIGH_BYTE(balloon->bonus_1.height_zoom) = 0xB0;
		balloon = AFTER(balloon, 2);
	}
	struct object *player_object = OBJECT_NUMBER(0);
	for (ram.balloon_player_number = 0; ram.balloon_player_number != 4; ram.balloon_player_number++)
	{
		for (ram.balloon_part = 0; ram.balloon_part != 3; ram.balloon_part++)
		{
			struct object *placed_part = bonus_put_placement(player_object, (ram.balloon_part << 2) + ram.balloon_player_number + 4);

			if (!player_object->bonus_1.in_game)
				placed_part = bonus_put_placement(placed_part, 17 + ram.balloon_part);
			set_object_in(OBJECT_VARIABLE(ADDRESS(player_object) + ram.balloon_part * 2 + 0x33), placed_part);
		}
		flyer_of(player_object)->flags = OBJECT_FREE;
		player_object = AFTER(player_object, 2);
	}
}

/* Gives an object what its placement says: what it is, its animation, its x and its height, but for the
   ones the placement leaves as they are (FFFF). */
struct object *take_placement(struct object *object, const struct placement *placement_record, int16_t place_y)
{
	object->kind = placement_record->kind;
	object->animation = placement_record->animation | ANIMATION_RESTART;
	uint16_t placement_x = placement_record->x;
	if (placement_x != 0xFFFF)
		object->x = placement_x;
	object->y = place_y;
	int16_t z = placement_record->z;
	if (z != -1)
		object->z = z;
	return object;
}

/* The bonuses: puts the given record of bonus_placements (its object, or the caller's where it says
   FFFF; its kind, animation, x and height, FFFF keeping the old one) and hands back the object. */
struct object *bonus_put_placement(struct object *default_object, uint8_t record_number)
{
	const struct placement *placement_record = bonus_placements[record_number];
	struct object *placed = placement_object_of(placement_record);

	if (placement_record->object == 0xFFFF)
		placed = default_object;
	placed->flags |= OBJECT_SHOWN;
	return take_placement(placed, placement_record, 176);
}

/* Bonus 1: copies each player in the game's newly pressed controls into its bonus record. */
void bonus_1_take_presses(void)
{
	struct object *balloon = OBJECT_NUMBER(0);

	for (uint8_t player_counter = 0; player_counter < 4; player_counter++)
	{
		if (balloon->bonus_1.in_game)
		{
			const struct bonus_player *bonus_player = bonus_1_player_records[player_counter];

			bonus_player_presses_of(bonus_player)->value = bonus_player_controls_pressed_of(bonus_player)->value;
		}
		balloon = AFTER(balloon, 2);
	}
}

/* Bonus 1: gives each absent player a press rate (frames between presses) for its balloon to blow by
   itself. */
void bonus_1_set_absent_rates(void)
{
	ram.absent_player_seen = 0;
	uint8_t record_index = ram.random_number & 3;
	for (uint8_t player_counter = 0; player_counter < 4; player_counter++)
	{
		struct object *player_object = bonus_player_object_of(bonus_1_player_records[record_index]);

		if (!player_object->bonus_1.in_game)
		{
			if (!ram.absent_player_seen)
			{
				ram.absent_player_seen++;
				player_object->bonus_1.press_rate = 0;
			}
			else
				player_object->bonus_1.press_rate = player_counter + record_index;
		}
		player_object->bonus_1.press_rate += 5;
		record_index = (record_index + 1) & 3;
	}
}

/* Bonus 1: the absent players press by themselves, one press each so many frames. */
void bonus_1_absent_presses(void)
{
	struct object *balloon = OBJECT_NUMBER(0);

	for (uint8_t player_counter = 0; player_counter < 4; player_counter++)
	{
		if (!balloon->bonus_1.in_game)
		{
			const struct bonus_player *bonus_player = bonus_1_player_records[player_counter];

			if (balloon->bonus_1.press_wait != 0)
			{
				bonus_player_presses_of(bonus_player)->value = 0;
				balloon->bonus_1.press_wait--;
			}
			else
			{
				bonus_player_presses_of(bonus_player)->value = 0x10;
				balloon->bonus_1.press_wait = balloon->bonus_1.press_rate;
			}
		}
		balloon = AFTER(balloon, 2);
	}
}

/* The first bonus: plays the press sound when a player presses, at most once each 32 frames. */
void bonus_1_press_sound(void)
{
	if (!(ram.bonus_1_press_sound_frames & 0x80))
		ram.bonus_1_press_sound_frames++;
	uint8_t presses = 0;
	for (uint8_t player_counter = 0; player_counter < 4; player_counter++)
	{
		presses |= bonus_player_presses_of(bonus_1_player_records[player_counter])->value;
	}
	if ((presses & 0x3F) && ram.bonus_1_press_sound_frames > 32)
	{
		ram.bonus_1_press_sound_frames = 0;
		vector_queue_sound(SOUND_BONUS_1_BLOW);
	}
}

/* Bonus 1: marks each player's object with whether the player is in the game. */
void bonus_mark_players_in_game(void)
{
	struct object *balloon = OBJECT_NUMBER(0);
	uint8_t player_bit = 1;

	for (uint8_t players_left = 4; players_left != 0; players_left--)
	{
		balloon->bonus_1.in_game = 0;
		if (player_bit & ram.players_playing)
			balloon->bonus_1.in_game++;
		player_bit <<= 1;
		balloon = AFTER(balloon, 2);
	}
}

/* Bonus 1: has the 4 players' objects drawn zoomed (by their balloon's size). */
uint8_t bonus_1_zoom_players(void)
{
	struct object *object = OBJECT_NUMBER(0);
	uint8_t players_left;

	for (players_left = 4; players_left != 0; players_left--)
	{
		object->flags |= OBJECT_ZOOMED;
		object = AFTER(object, 2);
	}
	return players_left;
}

/* The bonuses' introduction: runs the camera's pan by its step; true when it is over. */
bool bonus_pan(void)
{
	switch (ram.step_subphase & 0x7F)
	{
	case BONUS_PAN_START:
		return bonus_pan_start(gauge_player_counters_of(gauge_player_records[3]));
	case BONUS_PAN_UP:
		return bonus_pan_up();
	}
	unreachable();
}

/* The bonuses' introduction: shows the title's object and starts the camera's pan. */
bool bonus_pan_start(struct player_counters *player_counters)
{
	player_counters->seconds = 0x80;
	ACROSS16(AFTER(player_counters, 2)->gauge_delay, 0) = 0x70;
	AFTER(player_counters, 1)->gauge_step = 32;
	ram.step_subphase++;
	return false;
}

/* The bonuses' introduction: pans the view up 3 a frame, the backdrop rising with it, until it has gone
   round (true). */
bool bonus_pan_up(void)
{
	OBJECT_NUMBER(8)->z_speed = PIXELS(3);
	uint16_t scroll_y_read = ram.layer_a_scroll_y;
	ram.layer_a_scroll_y = scroll_y_read + 3;
	if (scroll_y_read <= (uint16_t)(scroll_y_read + 3))
		return false;
	ram.layer_a_scroll_y = 0;
	OBJECT_NUMBER(8)->z_speed = 0;
	OBJECT_NUMBER(8)->z = 207;
	OBJECT_NUMBER(8)->animation_flags = ANIMATION_DRAW_NOW;
	ram.step_subphase = BONUS_PAN_START;
	return true;
}

/* The bonuses' introduction: shows the press hints in turn, one pair after the other with a gap between. */
void bonus_blink_hints(void)
{
	switch ((ram.frame_count & 0x60) >> 5)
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

/* Shows two of the bonus stage's objects by their placements, the second one behind. */
static void bonus_show_two_hints(uint8_t first, uint8_t second)
{
	struct object *object = bonus_put_placement(NULL, first);

	object->flags = OBJECT_SHOWN;
	object = bonus_put_placement(NULL, second);
	object->flags = OBJECT_SHOWN;
	object->attributes = OBJECT_PRIORITY_2;
}

/* The bonuses' introduction: shows the first pair of press hints. */
void bonus_show_hints_1(void)
{
	bonus_show_two_hints(21, 22);
}

/* The bonuses' introduction: shows the second pair of press hints. */
void bonus_show_hints_2(void)
{
	bonus_show_two_hints(23, 24);
}

/* The bonuses: puts the backdrop from the bonus placements back when its object is off. */
void bonus_keep_backdrop(void)
{
	struct object *backdrop = placement_object_of(bonus_placements[25]);

	if (backdrop->flags != OBJECT_FREE)
		return;
	struct object *object = bonus_put_placement(backdrop, 25);
	object->flags = OBJECT_SHOWN;
}

/* The bonuses' introduction: shows the bonus' title by its step: a wait, then the title and its sound. */
void bonus_title(uint8_t bonus_number)
{
	switch (ram.bonus_title_step & 0x7F)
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
	ram.bonus_title_frames = 192;
	ram.bonus_title_step++;
}

/* The bonuses' introduction: puts the given bonus' title and plays its voice. */
void bonus_title_show(uint8_t bonus_number)
{
	if (--ram.bonus_title_frames != 0)
		return;
	uint8_t bonus_index = bonus_number;
	bonus_number += 26;
	struct object *title = bonus_put_placement(NULL, bonus_number);
	title->flags = OBJECT_SHOWN;
	vector_queue_sound(bonus_intro_sounds[bonus_index & 0x7F]);
	ram.bonus_title_step++;
}

/* The bonuses' introduction: the title is up (nothing more to do). */
void bonus_title_done(void)
{
}

/* The bonuses' end: each player in first place gets 20 health, up to the full 40. */
void bonus_reward_winners(void)
{
	struct object *box = OBJECT_NUMBER(14);
	struct player_values *values = PLAYER_VALUES_NUMBER(0);

	for (uint8_t boxes_to_check = 0; boxes_to_check < 4; boxes_to_check++)
	{
		if (box->bonus_results.look == 3 && box->bonus_results.place == 1 && !box->bonus_results.no_points)
		{
			values->kept_life += 20;
			if (values->kept_life > 40)
				values->kept_life = 40;
		}
		box = AFTER(box, 2);
		values = AFTER(values, 1);
	}
}
