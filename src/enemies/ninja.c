/**
 *    Name:        enemies/ninja.c
 *    Description: stage 7's ninjas (types 32, 33, 3D), their way in, their actions and their star
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Sets a star-throwing ninja up with its behaviour ninja_thrower_behaviour. */
void ninja_thrower_setup(struct object *object)
{
	uint16_t setup = 0;

	setup = ninja_object_setup_ADDRESS;
	vector_object_setup(object, setup);
	object->behaviour = 0x79B0u;
	object->attributes = (object->attributes & 0x30u) | 0x86u;
	ninja_setup_common(object);
}

/* Sets a hand-to-hand ninja up with its behaviour ninja_fighter_behaviour. */
void ninja_fighter_setup(struct object *object)
{
	uint16_t setup = 0;

	setup = ninja_object_setup_ADDRESS;
	vector_object_setup(object, setup);
	object->behaviour = 0x7900u;
	object->attributes = (object->attributes & 0x30u) | 0x86u;
	ninja_setup_common(object);
}

/* The ninja called away (step 6), by its action_step: it vanishes in smoke. */
void ninja_leave(struct object *object)
{
	switch ((int8_t)(uint8_t)((uint32_t)object->action_step << 1))
	{
	case 0:
		ninja_leave_start(object);
		return;
	case 2:
		ninja_leave_end(object);
		return;
	}
}

/* Plays the ninja vanishing in a puff of smoke. */
void ninja_leave_start(struct object *object)
{
	object->animation = 0x95u;
	object->action_step++;
}

/* Frees the ninja's slot when the smoke ends. */
void ninja_leave_end(struct object *object)
{
	if (object->animation_flags & 1u)
		object->flags = 0u;
}

/* Sets a ninja of type 32 up with its behaviour ninja_behaviour. */
void ninja_setup(struct object *object)
{
	uint16_t setup = 0;

	setup = ninja_object_setup_ADDRESS;
	vector_object_setup(object, setup);
	object->behaviour = 0x7958u;
	ninja_setup_common(object);
}

/* The ninjas' common setup: turned to the nearest player; state 0 fights at once, the others stay hidden
   for their way in. */
void ninja_setup_common(struct object *object)
{
	struct object *nearest_player = NULL;

	object->enemy_class = 1;
	nearest_player = vector_choose_nearest_player(object);
	vector_measure_target(object, nearest_player);
	object->ninja.vanishes = 1u;
	object->retarget_time = 0x10u;
	if (object->parameter == 0u)
	{
		object->parameter = 0u;
		object->state = 2u;
		return;
	}
	object->flags = 4u;
	object->state++;
}

/* The ninja's way in, by its action_step (ninja_entrance_steps gives the step it starts at). */
void ninja_come_in(struct object *object)
{
	switch ((int8_t)(uint8_t)((uint32_t)object->action_step << 1))
	{
	case 0:
		ninja_choose_entrance(object);
		return;
	case 2:
		ninja_run_in(object);
		return;
	case 4:
		ninja_run_in_end(object);
		return;
	case 6:
	case 34:
		ninja_appear(object);
		return;
	case 8:
		ninja_appear_end(object);
		return;
	case 10:
		ninja_drop_in(object);
		return;
	case 12:
		ninja_drop_forward(object);
		return;
	case 14:
		ninja_drop_land(object);
		return;
	case 16:
		ninja_leap_in(object);
		return;
	case 18:
		ninja_leap_forward(object);
		return;
	case 20:
	case 30:
		ninja_leap_stop_forward(object);
		return;
	case 22:
	case 32:
		ninja_leap_land(object);
		return;
	case 24:
		ninja_run_and_jump_in(object);
		return;
	case 26:
		ninja_jump_onto_ledge(object);
		return;
	case 28:
		ninja_jump_back(object);
		return;
	case 36:
		ninja_split(object);
		return;
	case 38:
		ninja_split_move(object);
		return;
	case 40:
		ninja_split_flicker(object);
		return;
	case 42:
		ninja_split_copy(object);
		return;
	case 44:
		ninja_wait_to_step_out(object);
		return;
	case 46:
		ninja_step_out(object);
		return;
	case 48:
		ninja_step_out_end(object);
		return;
	case 50:
		ninja_dash_in(object);
		return;
	case 52:
		ninja_dash_in_end(object);
		return;
	case 54:
		ninja_fall_in(object);
		return;
	case 56:
		ninja_fall_in_land(object);
		return;
	}
}

/* Takes the step the ninja's way in starts at from ninja_entrance_steps by its parameter. */
void ninja_choose_entrance(struct object *object)
{
	object->action_step = ninja_entrance_steps[(int8_t)(object->parameter)];
	object->parameter = 0u;
}

/* Shows the ninja running in at its player for 48 frames. */
void ninja_run_in(struct object *object)
{
	object->flags = 0xC0u;
	object->timer = 0x30u;
	object->animation = 0x90u;
	object->x_speed = 0x200;
	if ((int8_t)(object->target_direction - 0x40u) >= 0)
		object->x_speed = 0u - object->x_speed;
	object->action_step++;
	face_movement(object);
}

/* Counts the run down, then lets the ninja fight. */
void ninja_run_in_end(struct object *object)
{
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
		object->state++;
}

/* Shows the ninja appearing in a puff of smoke, with its sound. */
void ninja_appear(struct object *object)
{
	uint16_t command = 0;

	object->flags = 0x80u;
	object->animation = 0x96u;
	object->action_step++;
	command = 0x6C00u;
	vector_queue_sound(command);
}

/* When the smoke ends, makes the ninja hittable and lets it fight. */
void ninja_appear_end(struct object *object)
{
	if (object->animation_flags & 1u)
	{
		object->flags = 0xC0u;
		object->state++;
	}
}

/* Shows the ninja coming down from the top, slowly, for 128 frames. */
void ninja_drop_in(struct object *object)
{
	object->flags = 0x80u;
	object->attributes = (object->attributes & 0xCFu) | 0x20u;
	object->animation = 0xA6u;
	object->z_speed = 0x100;
	object->timer = 0x80u;
	object->action_step++;
}

/* Counts down, then moves the dropping ninja toward the front. */
void ninja_drop_forward(struct object *object)
{
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->attributes = (object->attributes & 0xCFu) | 0x10u;
		object->y_speed = -0x200;
		object->z_speed = 0x100;
		object->animation = 0x84u;
		object->action_step++;
	}
}

/* Pulls the ninja down onto the floor under it; when it lands it can be hit and fights. */
void ninja_drop_land(struct object *object)
{
	uint32_t no_floor = 0, landed = 0;
	uint8_t floor_value = 0;
	uint16_t floor_cell = 0;
	uint16_t z_speed = 0, falling_z_speed = 0;

	z_speed = object->z_speed;
	falling_z_speed = z_speed - 0x20u;
	object->z_speed = falling_z_speed;
	landed = vector_check_landing(object);
	if (landed)
	{
		object->flags = 0xC0u;
		object->y_speed = 0;
		object->state++;
		return;
	}
	if ((uint16_t)object->y_speed == 0u)
		return;
	floor_cell = 0u;
	vector_floor_at_offset(object, &floor_cell, &no_floor);
	floor_value = (uint8_t)(floor_cell >> 8);
	if ((int8_t)floor_value >= 0)
	{
		object->floor_z = (object->floor_z & 0xFF00u) | ((((floor_value & 0xFu) << 1) << 1) << 1 & 0xFFu);
		object->y_speed = 0;
	}
}

/* Shows the ninja leaping in high from behind. */
void ninja_leap_in(struct object *object)
{
	object->flags = 0x80u;
	object->attributes = (object->attributes & 0xCFu) | 0x20u;
	object->animation = 0x84u;
	object->z_speed = 0x600;
	object->action_step++;
}

/* Moves the leaping ninja toward the front. */
void ninja_leap_forward(struct object *object)
{
	object->y_speed = -0x200;
	ninja_leap_find_floor(object);
}

/* Takes the floor under the leaping ninja once it is below its height. */
void ninja_leap_find_floor(struct object *object)
{
	uint32_t no_floor = 0;
	uint8_t floor_value = 0;
	uint16_t floor_cell = 0;

	floor_cell = 0u;
	vector_floor_at_offset(object, &floor_cell, &no_floor);
	floor_value = (uint8_t)(floor_cell >> 8);
	if ((int8_t)floor_value < 0)
	{
		ninja_leap_land(object);
		return;
	}
	floor_value = (((floor_value & 0xFu) << 1) << 1) << 1;
	if ((uint8_t)object->z <= floor_value)
	{
		ninja_leap_stop_forward(object);
		return;
	}
	object->floor_z = (object->floor_z & 0xFF00u) | (floor_value & 0xFFu);
	object->flags = 0x88u;
	object->attributes = (object->attributes & 0xCFu) | 0x10u;
	object->action_step++;
}

/* Stops the ninja's move toward the front and lets it fall. */
void ninja_leap_stop_forward(struct object *object)
{
	object->y_speed = 0;
	ninja_leap_land(object);
}

/* Pulls the ninja down until it lands crouching, then lets it fight. */
void ninja_leap_land(struct object *object)
{
	uint32_t landed = 0;
	uint16_t z_speed = 0, falling_z_speed = 0;

	z_speed = object->z_speed;
	falling_z_speed = z_speed - 0x20u;
	object->z_speed = falling_z_speed;
	landed = vector_check_landing(object);
	if (landed)
	{
		object->animation = 0x9Eu;
		object->flags = 0xC0u;
		object->state++;
	}
}

/* Shows the ninja running in from the side for 32 frames. */
void ninja_run_and_jump_in(struct object *object)
{
	uint16_t ninja_x = 0;

	object->flags = 0x80u;
	object->attributes = (object->attributes & 0xCFu) | 0x10u;
	object->timer = 0x20u;
	object->animation = 0x90u;
	object->x_speed = 0x200;
	ninja_x = object->x;
	if (ninja_x >= 0xE0u)
		object->x_speed = 0u - object->x_speed;
	object->action_step++;
	face_movement(object);
}

/* Counts the run down, then jumps the ninja up toward a floor 32 high. */
void ninja_jump_onto_ledge(struct object *object)
{
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->x_speed = 0;
		object->z_speed = 0x400;
		object->animation = 0x98u;
		object->floor_z = 0x20u;
		object->action_step++;
	}
}

/* Moves the jumping ninja toward the back once it is high enough. */
void ninja_jump_back(struct object *object)
{
	if (object->z < 0x28u)
	{
		ninja_leap_find_floor(object);
		return;
	}
	object->y_speed = 0x400;
	ninja_leap_find_floor(object);
}

/* When its animation ends, puts in another ninja (type 32, state 7) at its place; with no free slot it
   fights at once. */
void ninja_split(struct object *object)
{
	struct object *ignored_object_2 = NULL;
	uint32_t slot_found = 0;
	uint16_t ignored16 = 0, ignored16_2 = 0, ignored16_3 = 0;

	if ((object->animation_flags & 1u) == 0u)
		return;
	leftover_y = ninja_split_child_ADDRESS;
	vector_spawn_child(object, &ignored16, &ignored_object_2, &ignored16_3, &slot_found);
	if (slot_found == 0u)
	{
		object->flags = 0xC0u;
		object->state++;
		return;
	}
	object->action_step++;
}

/* Moves the ninja right for 64 frames with a sound. */
void ninja_split_move(struct object *object)
{
	uint16_t command = 0;

	command = 0x2800u;
	vector_queue_sound(command);
	object->timer = 0x40u;
	object->x_speed = 0x100;
	object->action_step++;
}

/* Flickers the ninja in and out of sight, then makes it hittable and lets it fight. */
void ninja_split_flicker(struct object *object)
{
	uint8_t timer = 0;

	object->flags ^= 0x84u;
	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->flags = 0xC0u;
		object->state++;
	}
}

/* The ninja put in by another: shows it leaving the first one, moving left, flickering. */
void ninja_split_copy(struct object *object)
{
	object->flags = 0x80u;
	object->animation = 0x97u;
	object->timer = 0x40u;
	object->x_speed = -0x100;
	object->action_step--;
}

/* Waits 8 frames. */
void ninja_wait_to_step_out(struct object *object)
{
	object->timer = 8u;
	object->action_step++;
}

/* Counts down, then shows the ninja walking toward the front. */
void ninja_step_out(struct object *object)
{
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->flags = 0x80u;
		object->animation = 0x81u;
		object->y_speed = -0x100;
		object->action_step++;
	}
}

/* Once the ninja is on a floor, makes it hittable and lets it fight. */
void ninja_step_out_end(struct object *object)
{
	uint32_t no_floor = 0;
	uint8_t floor_value = 0;
	uint16_t floor_cell = 0;

	floor_cell = 0u;
	vector_floor_at_offset(object, &floor_cell, &no_floor);
	floor_value = (uint8_t)(floor_cell >> 8);
	if ((int8_t)floor_value >= 0)
	{
		object->flags = 0xC0u;
		object->state++;
	}
}

/* Shows the ninja dashing in at its player for three runs of its animation. */
void ninja_dash_in(struct object *object)
{
	object->flags = 0xC0u;
	object->ninja.loops = 3u;
	object->animation = 0xA2u;
	object->x_speed = 0x200;
	if ((int8_t)(object->target_direction - 0x40u) >= 0)
		object->x_speed = 0u - object->x_speed;
	object->action_step++;
	face_movement(object);
}

/* Counts the dash's runs down, then stops the ninja and lets it fight. */
void ninja_dash_in_end(struct object *object)
{
	uint8_t loops = 0;

	if (object->animation_flags & 1u)
	{
		loops = object->ninja.loops;
		object->ninja.loops = loops - 1u;
		if (loops == 1u)
		{
			object->x_speed = 0;
			object->state++;
		}
	}
}

/* Shows the ninja falling in, facing the nearest player, onto the floor under it. */
void ninja_fall_in(struct object *object)
{
	uint32_t no_floor = 0;
	uint8_t floor_value = 0;
	uint16_t floor_cell = 0;
	struct object *nearest_player = NULL;

	object->flags = 0xC8u;
	object->animation = 0x84u;
	nearest_player = vector_choose_nearest_player(object);
	vector_measure_target(object, nearest_player);
	floor_cell = 0u;
	vector_floor_at_offset(object, &floor_cell, &no_floor);
	floor_value = (uint8_t)(floor_cell >> 8);
	object->floor_z = (object->floor_z & 0xFF00u) | ((((floor_value & 0xFu) << 1) << 1) << 1 & 0xFFu);
	object->action_step++;
	vector_face_direction(object);
}

/* Pulls the ninja down until it lands, then lets it fight. */
void ninja_fall_in_land(struct object *object)
{
	uint32_t landed = 0;

	object->z_speed -= 0x20u;
	landed = vector_check_landing(object);
	if (landed)
		object->state++;
}

/* Starts the ninja's strike, turned to its player. */
void ninja_hop_strike_start(struct object *object)
{
	object->animation = 0x99u;
	object->action_step++;
	face_target(object);
}

/* On the marked frame, hops the ninja back with its attacking hit box. */
void ninja_hop_strike_hit(struct object *object)
{
	if ((object->animation_flags & 2u) == 0u)
		return;
	object->action_step++;
	object->x_speed = 0x200;
	if ((object->attributes & 0x40u) == 0u)
		object->x_speed = 0u - object->x_speed;
	leftover_y = ninja_hop_strike_hit_box_ADDRESS;
	vector_set_hit_box(object);
}

/* Starts the ninja's throw, turned to its player. */
void ninja_throw_start(struct object *object)
{
	object->animation = 0x92u;
	object->action_step++;
	face_target(object);
}

/* On the marked frame, puts in the star (4D40 type 19). */
uint16_t ninja_throw_release(struct object *object, uint16_t steps)
{
	uint32_t child_placed = 0;
	uint16_t child_object = 0;
	struct object *star = OBJECT(0u);

	if ((object->animation_flags & 2u) == 0u)
		return steps;
	object->action_step++;
	leftover_y = ninja_throw_release_child_ADDRESS;
	child_object = ninja_throw_release_child_ADDRESS;
	spawn_list_2_child(object, child_object, &star, &child_placed);
	return ADDRESS(star);
}

/* Sets the star up on its thrower's floor, flying fast the way it faces. */
uint16_t ninja_star_setup(struct object *object)
{
	uint8_t floor_level = 0;
	uint16_t setup = 0;
	uint8_t next_floor_cell = 0;

	setup = ninja_star_object_setup_ADDRESS;
	vector_object_setup(object, setup);
	next_floor_cell = object->next_floor_cell;
	floor_level = next_floor_cell;
	if ((int8_t)next_floor_cell >= 0)
		object->floor_z = (object->floor_z & 0xFF00u) | ((((floor_level & 0xFu) << 1) << 1) << 1 & 0xFFu);
	object->x_speed = 0x400;
	if ((object->attributes & 0x40u) != 0u)
		object->x_speed = 0u - object->x_speed;
	object->state++;
	ninja_star_fly();
	return setup;
}

/* The star's flight: nothing to do, it moves by its speed. */
void ninja_star_fly(void)
{
}

/* Starts the ninja's slash, turned to its player. */
void ninja_slash_start(struct object *object)
{
	object->animation = 0x91u;
	object->action_step++;
	face_target(object);
}

/* On the marked frame, gives the ninja its attacking hit box. */
void ninja_slash_hit(struct object *object)
{
	if ((object->animation_flags & 2u) == 0u)
		return;
	object->action_step++;
	leftover_y = ninja_hop_strike_hit_box_ADDRESS;
	vector_set_hit_box(object);
}

/* Shows the ninja crouching for the wait ninja_attack_delays_by_players gives. */
uint16_t ninja_crouch(struct object *object)
{
	uint16_t attack_delays = 0;

	object->animation = 0xA7u;
	attack_delays = ninja_attack_delays_by_players_ADDRESS;
	object->timer = ninja_attack_delays_by_players[(int8_t)ram.player_count];
	object->action_step++;
	return attack_delays;
}

/* Counts the crouch down, then starts the strike, turned to its player. */
void ninja_crouch_strike_start(struct object *object)
{
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
		return;
	object->animation = 0xA4u;
	object->action_step++;
	face_target(object);
}

/* On the marked frame, gives the ninja its low attacking hit box. */
void ninja_crouch_strike_hit(struct object *object)
{
	if ((object->animation_flags & 2u) == 0u)
		return;
	object->action_step++;
	leftover_y = ninja_crouch_strike_hit_box_ADDRESS;
	vector_set_hit_box(object);
}

/* Gives the ninja back its plain hit box and ends the action when the attack ends. */
void ninja_attack_recover(struct object *object)
{
	leftover_y = ninja_body_box_ADDRESS;
	vector_set_hit_box(object);
	object->action_step++;
	ninja_attack_end(object);
}

/* Ends the ninja's action when its animation ends. */
void ninja_attack_end(struct object *object)
{
	if ((object->animation_flags & 1u) == 0u)
		return;
	object->state = 2u;
	object->timer = 0u;
}

/* Crouches the ninja, turned to its player, keeping the direction to jump in. */
uint16_t ninja_jump_attack_start(struct object *object)
{
	struct object *target_player = NULL;

	object->animation = 0x9Au;
	face_target(object);
	target_player = OBJECT(object->target);
	vector_measure_target(object, target_player);
	object->ninja.jump_direction = object->target_direction;
	object->ninja.loops = 2u;
	object->action_step++;
	return ADDRESS(target_player);
}

/* When the crouch ends, jumps the ninja high toward its player. */
void ninja_jump_attack_take_off(struct object *object)
{
	if ((object->animation_flags & 1u) == 0u)
		return;
	object->animation = 0x98u;
	object->x_speed = 0x100;
	if ((int8_t)(object->ninja.jump_direction - 0x40u) >= 0)
		object->x_speed = 0u - object->x_speed;
	object->z_speed = 0x600;
	object->action_step++;
}

/* Plays the jump's somersault twice, then the dive. */
void ninja_jump_attack_spin(struct object *object)
{
	uint8_t loops = 0;

	if (object->animation_flags & 1u)
	{
		loops = object->ninja.loops;
		object->ninja.loops = loops - 1u;
		if (loops == 1u)
		{
			object->animation = 0x9Cu;
			object->action_step++;
			ninja_jump_attack_dive(object);
			return;
		}
	}
	ninja_jump_attack_dive(object);
}

/* Pulls the diving ninja down, with its attacking hit box on the marked frame; near the floor it lands. */
void ninja_jump_attack_dive(struct object *object)
{
	uint16_t z_speed = 0;

	if ((uint16_t)(object->z - object->floor_z) >= 4u)
	{
		if ((object->animation_flags & 2u) != 0u)
		{
			leftover_y = ninja_jump_attack_dive_box_ADDRESS;
			vector_set_hit_box(object);
		}
	}
	else
	{
		object->animation = 0x9Du;
		leftover_y = ninja_body_box_ADDRESS;
		vector_set_hit_box(object);
		object->action_step++;
	}
	z_speed = object->z_speed - 0x20u;
	ninja_jump_attack_land(object, z_speed);
}

/* Pulls the ninja down slowly. */
void ninja_jump_attack_fall(struct object *object)
{
	uint16_t z_speed = 0;

	z_speed = object->z_speed - 0x10u;
	ninja_jump_attack_land(object, z_speed);
}

/* When the ninja lands, gives it back its plain hit box and ends the action. */
void ninja_jump_attack_land(struct object *object, uint16_t z_speed)
{
	uint32_t landed = 0;

	object->z_speed = z_speed;
	landed = vector_check_landing(object);
	if (landed == 0u)
		return;
	leftover_y = ninja_body_box_ADDRESS;
	vector_set_hit_box(object);
	object->animation = 0x9Du;
	object->state = 2u;
	object->timer = 0u;
}

/* Near its player leaps at him at once; otherwise starts running at him. */
void ninja_rush_start(struct object *object)
{
	uint16_t ninja_x = 0, screen_offset = 0, target_dx = 0;

	object->ninja.bounced = 0u;
	ninja_x = object->x;
	screen_offset = ninja_x - PAST_LEFT(0);
	if (screen_offset >= SCREEN_SPAN(0, 0))
		object->ninja.bounced++;
	target_dx = object->target_dx;
	if (target_dx >= 0x80u)
	{
		object->animation = 0xA2u;
		object->action_step++;
	}
	else
	{
		object->animation = 0x98u;
		object->z_speed = 0x500;
		object->action_step = 2u;
	}
	face_target(object);
	object->x_speed = 0x200;
	if ((object->attributes & 0x40u) != 0u)
		object->x_speed = 0u - object->x_speed;
	object->timer = 3u;
}

/* Runs the ninja at its player; once near, leaps at him; after three runs of the animation gives up. */
void ninja_rush_run(struct object *object)
{
	uint8_t timer = 0;
	uint16_t target_dx = 0;

	if ((object->animation_flags & 1u) == 0u)
		return;
	target_dx = object->target_dx;
	if (target_dx >= 0x80u)
	{
		timer = object->timer;
		object->timer = timer - 1u;
		if (timer == 1u)
			object->action_step = 3u;
		return;
	}
	object->z_speed = 0x500;
	object->animation = 0x98u;
	object->action_step++;
}

/* Pulls the leaping ninja down; it bounces once off the screen's edge, and when it lands it goes on with
   a slash (action 2B). */
void ninja_rush_leap(struct object *object)
{
	uint32_t landed = 0;

	object->z_speed -= 0x20u;
	landed = vector_check_landing(object);
	if (landed)
	{
		object->x_speed = 0;
		object->action = 0x2Bu;
		object->action_step = 0u;
		leftover_y = ninja_body_box_ADDRESS;
		vector_set_hit_box(object);
		return;
	}
	if (object->ninja.bounced != 0u || X_BETWEEN(object->x, PAST_LEFT(-8), PAST_RIGHT(-8)))
		return;
	object->x_speed = 0u - object->x_speed;
	object->z_speed = 0x200;
	object->animation = 0x84u;
	leftover_y = ninja_jump_attack_dive_box_ADDRESS;
	vector_set_hit_box(object);
	object->ninja.bounced++;
	face_movement(object);
}

/* Ends the ninja's action when its animation ends. */
void ninja_rush_end(struct object *object)
{
	if ((object->animation_flags & 1u) == 0u)
		return;
	object->state = 2u;
	object->timer = 0u;
}

/* Starts the ninja vanishing in smoke. */
void ninja_vanish_start(struct object *object)
{
	object->animation = 0x95u;
	object->action_step++;
}

/* On the marked frame, makes the ninja unhittable with the smoke's sound. */
void ninja_vanish_puff(struct object *object)
{
	uint16_t command = 0;

	if ((object->animation_flags & 2u) == 0u)
		return;
	object->flags = 0x80u;
	object->action_step++;
	command = 0x6C00u;
	vector_queue_sound(command);
}

/* When the smoke ends, hides the ninja and moves it toward its player for 64 frames. */
void ninja_vanish_move(struct object *object)
{
	if ((object->animation_flags & 1u) == 0u)
		return;
	object->flags = 4u;
	object->x_speed = 0x200;
	if ((int8_t)(object->target_direction - 0x40u) >= 0)
		object->x_speed = 0u - object->x_speed;
	object->timer = 0x40u;
	object->action_step++;
}

/* Counts the move down, then shows the ninja appearing in smoke, with its sound. */
void ninja_vanish_reappear(struct object *object)
{
	uint16_t command = 0;
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
		return;
	object->x_speed = 0;
	object->flags = 0x80u;
	object->animation = 0x96u;
	object->action_step++;
	command = 0x6C00u;
	vector_queue_sound(command);
}

/* On the marked frame, makes the ninja hittable again. */
void ninja_vanish_solid(struct object *object)
{
	if ((object->animation_flags & 2u) != 0u)
	{
		object->flags = 0xC0u;
		object->action_step++;
	}
}

/* Ends the action when the appearing animation ends. */
void ninja_vanish_end(struct object *object)
{
	if ((object->animation_flags & 1u) == 0u)
		return;
	object->state = 2u;
	object->timer = 0u;
}
