/**
 *    Name:        enemies/zombies.c
 *    Description: the zombies of stage 3 and their actions: kinds 91 and 97 (types 10, 14, 23, 5280 18)
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* When a wandering zombie is hit: by field 28 it starts sinking, then goes when that ends. */
void wandering_zombie_hit(struct object *object)
{
	uint8_t action = 0;

	for (;;)
	{
		action = object->action;
		switch ((int8_t)(uint8_t)((uint32_t)action << 1))
		{
		case 0:
			wandering_zombie_start_sinking(object);
			return;
		case 2:
			break;
		case -14:
		case -12:
			continue;
		case -10:
			wandering_zombie_setup(object);
			return;
		case -8:
			wandering_zombie_wait(object);
			return;
		case -6:
			wandering_zombie_set_off(object);
			return;
		case -4:
			wandering_zombie_walk(object);
			return;
		case -2:
			wandering_zombie_remove_when_gone(object);
			return;
		}
		break;
	}
	wandering_zombie_remove_when_sunk(object);
}

/* Starts the wandering zombie's sinking animation (its base animation in field 30, plus 2). */
void wandering_zombie_start_sinking(struct object *object)
{
	uint8_t parameter = 0, action = 0;

	parameter = object->parameter;
	object->animation = (parameter + 2u) | 0x80u;
	action = object->action;
	object->action = action + 1u;
}

/* Frees the wandering zombie's slot when its sinking animation ends. */
void wandering_zombie_remove_when_sunk(struct object *object)
{
	uint8_t animation_flags = 0;

	animation_flags = object->animation_flags;
	if (animation_flags & 1u)
		object->flags = 0u;
}

/* Sets the wandering zombie up, hidden, with its wait, how long it walks, its direction and its
   animation from kind_97_timed_moves by its state. */
void wandering_zombie_setup(struct object *object)
{
	uint8_t start_animation = 0;
	uint16_t move = 0, setup = 0;
	uint8_t parameter = 0, state = 0;
	uint16_t delay = 0, direction = 0;

	setup = wandering_zombie_object_setup_ADDRESS;
	vector_object_setup(object, setup);
	object->flags = 4u;
	parameter = object->parameter;
	move = kind_97_timed_moves_ADDRESS + (int8_t)(((uint32_t)parameter << 1) << 1);
	delay = (((uint32_t)TIMED_MOVE(move)->delay << 8u) | TIMED_MOVE(move)->travel);
	object->wandering_zombie.wait = delay >> 8;
	object->timer = delay;
	direction = (((uint32_t)TIMED_MOVE(move)->direction << 8u) | TIMED_MOVE(move)->animation);
	start_animation = (uint8_t)direction;
	object->wandering_zombie.direction = direction >> 8;
	object->parameter = start_animation;
	object->animation = start_animation;
	state = object->state;
	object->state = state + 1u;
}

/* Counts the wandering zombie's wait down, then shows it rising, turned to the nearest player. */
void wandering_zombie_wait(struct object *object)
{
	struct object *nearest_player = NULL;
	uint8_t wait = 0, animation = 0, state = 0;

	wait = object->wandering_zombie.wait;
	object->wandering_zombie.wait = wait - 1u;
	if (wait != 1u)
		return;
	nearest_player = vector_choose_nearest_player(object);
	vector_measure_target(object, nearest_player);
	object->flags = 0x80u;
	animation = object->animation;
	object->animation = animation | 0x80u;
	state = object->state;
	object->state = state + 1u;
	vector_face_direction(object);
}

/* When the rising animation ends, sets the wandering zombie walking in its direction (field 3E), facing
   the way it goes. */
void wandering_zombie_set_off(struct object *object)
{
	uint16_t direction = 0;
	uint8_t animation_flags = 0, direction_2 = 0, parameter = 0, state = 0;

	animation_flags = object->animation_flags;
	if ((animation_flags & 1u) == 0u)
		return;
	object->flags = 0xC0u;
	direction_2 = object->wandering_zombie.direction;
	direction = (uint32_t)direction_2 << 8;
	vector_set_walk_speed_by_direction(object, direction);
	parameter = object->parameter;
	object->animation = (parameter + 1u) | 0x80u;
	state = object->state;
	object->state = state + 1u;
	face_movement(object);
}

/* Counts the wandering zombie's walk down, then stops it and starts it sinking. */
void wandering_zombie_walk(struct object *object)
{
	uint8_t walk_animation = 0;
	uint8_t timer = 0, parameter = 0, state = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->x_speed = 0;
		object->y_speed = 0;
		parameter = object->parameter;
		walk_animation = (parameter + 2u) | 0x80u;
		object->animation = walk_animation;
		object->flags = walk_animation;
		state = object->state;
		object->state = state + 1u;
	}
}

/* Frees the wandering zombie's slot when its sinking animation ends. */
void wandering_zombie_remove_when_gone(struct object *object)
{
	uint8_t animation_flags = 0;

	animation_flags = object->animation_flags;
	if (animation_flags & 1u)
		object->flags = 0u;
}

/* Sets a zombie up: with field 30 bit 7 it comes in at once with the behaviour zombie_behaviour, turned
   to its player; otherwise it stays hidden and takes its next state, flags and behaviour from
   object_18_behaviours. */
void zombie_setup(struct object *object)
{
	uint16_t choice = 0, setup = 0;
	struct object *nearest_player = NULL;
	uint8_t parameter = 0, parameter_2 = 0, attributes = 0, state_2 = 0;
	uint16_t state = 0, behaviour = 0;

	setup = zombie_object_setup_ADDRESS;
	vector_object_setup(object, setup);
	object->zombie.vanishes = 1u;
	parameter = object->parameter;
	if ((int8_t)parameter < 0)
	{
		object->behaviour = 0x78C0u;
		nearest_player = vector_choose_nearest_player(object);
		vector_measure_target(object, nearest_player);
		object->parameter = 0u;
		object->state = 2u;
		return;
	}
	object->flags = 4u;
	parameter_2 = object->parameter;
	choice = object_18_behaviours_ADDRESS + (int8_t)(((uint32_t)parameter_2 << 1) << 1);
	state = (((uint32_t)BEHAVIOUR_CHOICE(choice)->state << 8u) | BEHAVIOUR_CHOICE(choice)->flags);
	object->parameter = state >> 8;
	attributes = object->attributes;
	ram.priority_bits = attributes & 0x30u;
	object->attributes = state | ram.priority_bits;
	behaviour = BEHAVIOUR_CHOICE(choice)->behaviour;
	object->behaviour = behaviour;
	state_2 = object->state;
	object->state = state_2 + 1u;
}

/* The zombie's way in, by field 28: rising out of the ground (or walking in as kind 97) until it joins
   the fight. */
void zombie_come_out(struct object *object)
{
	uint8_t action = 0;

	action = object->action;
	switch ((int8_t)(uint8_t)((uint32_t)action << 1))
	{
	case 0:
		zombie_start_coming_out(object);
		return;
	case 2:
		zombie_finish_rising(object);
		return;
	case 4:
		zombie_finish_climbing(object);
		return;
	case 6:
		zombie_remove_when_sunk(object);
		return;
	case 8:
		zombie_walk_in(object);
		return;
	case 10:
		zombie_burrow_start(object);
		return;
	case 12:
		zombie_burrow_move(object);
		return;
	case 14:
		zombie_burrow_surface(object);
		return;
	case 16:
		zombie_burrow_end(object);
		return;
	case 18:
		zombie_leap_start(object);
		return;
	case 20:
		zombie_leap_take_off(object);
		return;
	case 22:
		zombie_leap_rise(object);
		return;
	case 24:
		zombie_leap_fall(object);
		return;
	case 26:
		zombie_leap_turn(object);
		return;
	case 28:
		zombie_leap_end(object);
		return;
	case 30:
		zombie_swipe_start(object);
		return;
	case 32:
		zombie_swipe_hit(object);
		return;
	case 34:
		zombie_swipe_recover(object);
		return;
	case 36:
		zombie_swipe_step_back(object);
		return;
	case 38:
		zombie_swipe_end(object);
		return;
	case 40:
		ghost_on_rope_fall(object, 0u);
		return;
	case 42:
		ghost_on_rope_hurt(object);
		return;
	case 44:
		ghost_on_rope_setup(object);
		return;
	case 46:
		ghost_on_rope_wait_mode(object);
		return;
	case 48:
		ghost_on_rope_watch(object, 0u);
		return;
	case 50:
		ghost_on_rope_drop(object, 0u);
		return;
	case 52:
		ghost_on_rope_hang(object);
		return;
	case 54:
		ghost_on_rope_climb(object);
		return;
	case 56:
		ghost_on_rope_hurt_start(object);
		return;
	case 58:
		ghost_on_rope_hurt_flash(object);
		return;
	}
}

/* Starts the zombie's way in: either walking in from the side's edge with kind 97's walk, or rising out
   of the ground with its sound. */
uint16_t zombie_start_coming_out(struct object *object)
{
	uint8_t start_parameter = 0;
	uint16_t command = 0, nearest_player = 0;
	uint8_t parameter = 0, parameter_2 = 0, action = 0;
	uint16_t zombie_x = 0, x_speed = 0;

	parameter = object->parameter;
	if ((parameter & 3u) == 3u)
		object->vitality = 8u;
	nearest_player = ADDRESS(vector_choose_nearest_player(object));
	vector_measure_target(object, OBJECT(nearest_player));
	parameter_2 = object->parameter;
	start_parameter = parameter_2;
	if ((int8_t)parameter_2 < 0)
	{
		object->flags = 0x80u;
		object->kind = 0x97u;
		object->animation = 0x90u;
		object->x_speed = 0x100;
		zombie_x = object->x;
		if (zombie_x >= 0xE0u)
		{
			x_speed = object->x_speed;
			object->x_speed = 0u - x_speed;
		}
		object->timer = 0x80u;
		object->action = 4u;
		return nearest_player;
	}
	object->parameter = start_parameter & 0x7Fu;
	object->flags = 0x80u;
	object->animation = 0x92u;
	action = object->action;
	object->action = action + 1u;
	command = 0x7B00u;
	vector_queue_sound(command);
	return nearest_player;
}

/* Unused: does nothing. */
void unused_zombie_no_op(void)
{
}

/* When the zombie's rising animation ends, makes it hittable and, for states 0-1, plays its climbing-out
   animation; others join the fight at once. */
void zombie_finish_rising(struct object *object)
{
	uint8_t animation_flags = 0, parameter = 0, state = 0, action = 0;

	animation_flags = object->animation_flags;
	if ((animation_flags & 1u) == 0u)
		return;
	object->flags = 0xC0u;
	parameter = object->parameter;
	if (parameter >= 2u)
	{
		object->retarget_time = 0x10u;
		object->parameter = 0u;
		state = object->state;
		object->state = state + 1u;
		return;
	}
	object->animation = 0x87u;
	action = object->action;
	object->action = action + 1u;
}

/* When the climbing-out animation ends, a zombie of state 1 joins the fight (step 2); one of state 0
   sinks back into the ground (animation 93), out of reach. */
void zombie_finish_climbing(struct object *object)
{
	uint8_t animation_flags = 0, parameter = 0, action = 0, state = 0;

	animation_flags = object->animation_flags;
	if ((animation_flags & 1u) == 0u)
		return;
	parameter = object->parameter;
	if (parameter == 0u)
	{
		object->flags = 0x80u;
		object->animation = 0x93u;
		action = object->action;
		object->action = action + 1u;
		return;
	}
	object->retarget_time = 0x10u;
	object->parameter = 0u;
	state = object->state;
	object->state = state + 1u;
}

/* Frees the zombie's slot when its sinking animation ends. */
void zombie_remove_when_sunk(struct object *object)
{
	uint8_t animation_flags = 0;

	animation_flags = object->animation_flags;
	if (animation_flags & 1u)
		object->flags = 0u;
}

/* Walks the zombie in for a while (field 3B), then turns it back into kind 91 rising out of the ground,
   with its sound. */
void zombie_walk_in(struct object *object)
{
	uint16_t command = 0;
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
		return;
	object->x_speed = 0;
	object->kind = 0x91u;
	object->animation = 0x92u;
	object->action = 1u;
	command = 0x7B00u;
	vector_queue_sound(command);
}

/* Starts the zombie sinking into the ground (animation 93). */
void zombie_burrow_start(struct object *object)
{
	uint8_t action_step = 0;

	object->animation = 0x93u;
	action_step = object->action_step;
	object->action_step = action_step + 1u;
}

/* When the zombie has sunk, moves it under the ground toward its player: across if it is far, along the
   depth if it is near. */
void zombie_burrow_move(struct object *object)
{
	uint8_t frame_flags = 0;
	uint8_t animation_flags = 0, target_direction = 0, action_step = 0, target_direction_2 = 0;
	uint16_t target_dx = 0, y_speed = 0, x_speed = 0;

	animation_flags = object->animation_flags;
	frame_flags = animation_flags;
	if ((frame_flags & 2u) != 0u)
		object->flags = 0x80u;
	if ((frame_flags & 1u) == 0u)
		return;
	target_dx = object->target_dx;
	if (target_dx < 0x40u)
	{
		object->timer = 0x20u;
		object->y_speed = 0x80;
		target_direction = object->target_direction;
		if ((int8_t)target_direction < 0)
		{
			y_speed = object->y_speed;
			object->y_speed = 0u - y_speed;
		}
		action_step = object->action_step;
		object->action_step = action_step + 1u;
		return;
	}
	object->x_speed = 0x180;
	target_direction_2 = object->target_direction;
	if ((int8_t)(target_direction_2 - 0x40u) >= 0)
	{
		x_speed = object->x_speed;
		object->x_speed = 0u - x_speed;
	}
	object->timer = 0x50u;
	action_step = object->action_step;
	object->action_step = action_step + 1u;
}

/* When the zombie's move under the ground is over, stops it and brings it up again with its sound,
   facing its player. */
void zombie_burrow_surface(struct object *object)
{
	uint16_t command = 0;
	uint8_t timer = 0, action_step = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
		return;
	object->flags = 0x80u;
	object->x_speed = 0;
	object->y_speed = 0;
	object->animation = 0x92u;
	action_step = object->action_step;
	object->action_step = action_step + 1u;
	command = 0x7B00u;
	vector_queue_sound(command);
	vector_face_direction(object);
}

/* Makes the zombie hittable on the rising animation's marked frame and ends the action when it ends. */
void zombie_burrow_end(struct object *object)
{
	uint8_t frame_flags = 0;
	uint8_t animation_flags = 0;

	animation_flags = object->animation_flags;
	frame_flags = animation_flags;
	if ((frame_flags & 2u) != 0u)
		object->flags = 0xC0u;
	if (frame_flags & 1u)
	{
		object->state = 2u;
		object->timer = 0u;
		return;
	}
}

/* Turns the zombie to its player and starts its crouch before the leap. */
void zombie_leap_start(struct object *object)
{
	uint8_t action_step = 0;

	face_target(object);
	object->animation = 0x91u;
	action_step = object->action_step;
	object->action_step = action_step + 1u;
}

/* On the crouch's marked frame, sends the zombie leaping toward its player with a sound. */
void zombie_leap_take_off(struct object *object)
{
	uint16_t command = 0;
	uint8_t animation_flags = 0, target_direction = 0, action_step = 0;
	uint16_t x_speed = 0;

	animation_flags = object->animation_flags;
	if ((animation_flags & 2u) == 0u)
		return;
	command = 0x301u;
	vector_queue_sound(command);
	object->x_speed = 0x100;
	object->z_speed = 0x400;
	target_direction = object->target_direction;
	if ((int8_t)(target_direction - 0x40u) >= 0)
	{
		x_speed = object->x_speed;
		object->x_speed = 0u - x_speed;
	}
	object->flags = 0xC8u;
	object->animation_flags = 0x80u;
	action_step = object->action_step;
	object->action_step = action_step + 1u;
}

/* Slows the zombie's leap as it rises; once it falls, gives it its attacking hit box. */
void zombie_leap_rise(struct object *object)
{
	uint8_t action_step = 0;
	uint16_t z_speed = 0, z_speed_2 = 0;

	z_speed = object->z_speed;
	if ((int16_t)z_speed >= 0)
	{
		z_speed_2 = object->z_speed;
		object->z_speed = z_speed_2 - 0x10u;
		zombie_leap_land(object);
		return;
	}
	leftover_y = zombie_leap_rise_box_ADDRESS;
	vector_set_hit_box(object);
	action_step = object->action_step;
	object->action_step = action_step + 1u;
	zombie_leap_fall(object);
}

/* Pulls the zombie down faster as it falls, then checks its landing. */
void zombie_leap_fall(struct object *object)
{
	uint16_t z_speed = 0;

	z_speed = object->z_speed;
	object->z_speed = z_speed - 0x40u;
	zombie_leap_land(object);
}

/* When the leaping zombie lands, gives it back its plain hit box and stops it with the landing sound and
   a wait. */
void zombie_leap_land(struct object *object)
{
	uint32_t landed = 0;
	uint16_t command = 0;
	uint8_t action_step = 0;

	landed = vector_check_landing(object);
	if (landed == 0u)
		return;
	leftover_y = zombie_body_box_ADDRESS;
	vector_set_hit_box(object);
	object->x_speed = 0;
	command = 0x2000u;
	vector_queue_sound(command);
	object->timer = 0x20u;
	action_step = object->action_step;
	object->action_step = action_step + 1u;
}

/* Holds the zombie still after landing, then turns it round. */
void zombie_leap_turn(struct object *object)
{
	uint8_t timer = 0, action_step = 0, attributes = 0;

	object->animation = 0x90u;
	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->timer = 0x20u;
		action_step = object->action_step;
		object->action_step = action_step + 1u;
		attributes = object->attributes;
		object->attributes = attributes ^ 0x40u;
	}
}

/* Holds the zombie still a moment more and ends the action. */
void zombie_leap_end(struct object *object)
{
	uint8_t timer = 0;

	object->animation = 0x90u;
	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->state = 2u;
		object->timer = 0u;
		return;
	}
}

/* Starts the zombie's swipe, turned to its player. */
void zombie_swipe_start(struct object *object)
{
	uint8_t action_step = 0;

	object->animation = 0x90u;
	action_step = object->action_step;
	object->action_step = action_step + 1u;
	face_target(object);
}

/* On the swipe's marked frame, gives the zombie its attacking hit box. */
void zombie_swipe_hit(struct object *object)
{
	uint8_t animation_flags = 0, action_step = 0;

	animation_flags = object->animation_flags;
	if ((animation_flags & 2u) == 0u)
		return;
	action_step = object->action_step;
	object->action_step = action_step + 1u;
	leftover_y = zombie_swipe_hit_box_ADDRESS;
	vector_set_hit_box(object);
}

/* Gives the zombie back its plain hit box and goes on to its step back. */
void zombie_swipe_recover(struct object *object)
{
	uint8_t action_step = 0;

	leftover_y = zombie_body_box_ADDRESS;
	vector_set_hit_box(object);
	action_step = object->action_step;
	object->action_step = action_step + 1u;
	zombie_swipe_step_back(object);
}

/* When the swipe ends, walks the zombie backwards for 32 frames. */
void zombie_swipe_step_back(struct object *object)
{
	uint8_t animation_flags = 0, attributes = 0, action_step = 0;
	uint16_t x_speed = 0;

	animation_flags = object->animation_flags;
	if ((animation_flags & 1u) == 0u)
		return;
	object->animation = 0x81u;
	object->x_speed = -0x100;
	attributes = object->attributes;
	if ((attributes & 0x40u) != 0u)
	{
		x_speed = object->x_speed;
		object->x_speed = 0u - x_speed;
	}
	object->timer = 0x20u;
	action_step = object->action_step;
	object->action_step = action_step + 1u;
}

/* Stops the zombie's step back when its time is up and ends the action. */
void zombie_swipe_end(struct object *object)
{
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
		return;
	object->x_speed = 0;
	object->state = 2u;
	object->timer = 0u;
}

/* Unused: when its animation ends, its timer at 1 and back to state 1. */
void unused_zombie_restart_at_animation_end(struct object *object)
{
	uint8_t animation_flags = 0;

	animation_flags = object->animation_flags;
	if (animation_flags & 1u)
	{
		object->timer = 1u;
		object->state = 1u;
	}
}
