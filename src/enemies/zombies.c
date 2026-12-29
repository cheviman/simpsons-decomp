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

/* When a wandering zombie is hit: by its action it starts sinking, then goes when that ends. */
void wandering_zombie_hit(struct object *object)
{
	switch ((int8_t)(uint8_t)((uint32_t)object->action << 1))
	{
	case 0:
		wandering_zombie_start_sinking(object);
		return;
	case 2:
		wandering_zombie_remove_when_sunk(object);
		return;
	}
}

/* Starts the wandering zombie's sinking animation (its base animation in its parameter, plus 2). */
void wandering_zombie_start_sinking(struct object *object)
{
	object->animation = (object->parameter + 2u) | 0x80u;
	object->action++;
}

/* Frees the wandering zombie's slot when its sinking animation ends. */
void wandering_zombie_remove_when_sunk(struct object *object)
{
	if (object->animation_flags & 1u)
		object->flags = 0u;
}

/* Sets the wandering zombie up, hidden, with its wait, how long it walks, its direction and its
   animation from wandering_zombie_moves by its parameter. */
void wandering_zombie_setup(struct object *object)
{
	uint8_t start_animation = 0;
	uint16_t move = 0, setup = 0;
	uint16_t delay = 0, direction = 0;

	setup = wandering_zombie_object_setup_ADDRESS;
	vector_object_setup(object, setup);
	object->flags = 4u;
	move = wandering_zombie_moves_ADDRESS + (int8_t)(((uint32_t)object->parameter << 1) << 1);
	delay = (((uint32_t)TIMED_MOVE(move)->delay << 8u) | TIMED_MOVE(move)->travel);
	object->wandering_zombie.wait = delay >> 8;
	object->timer = delay;
	direction = (((uint32_t)TIMED_MOVE(move)->direction << 8u) | TIMED_MOVE(move)->animation);
	start_animation = (uint8_t)direction;
	object->wandering_zombie.direction = direction >> 8;
	object->parameter = start_animation;
	object->animation = start_animation;
	object->state++;
}

/* Counts the wandering zombie's wait down, then shows it rising, turned to the nearest player. */
void wandering_zombie_wait(struct object *object)
{
	struct object *nearest_player = NULL;
	uint8_t wait = 0;

	wait = object->wandering_zombie.wait;
	object->wandering_zombie.wait = wait - 1u;
	if (wait != 1u)
		return;
	nearest_player = vector_choose_nearest_player(object);
	vector_measure_target(object, nearest_player);
	object->flags = 0x80u;
	object->animation |= 0x80u;
	object->state++;
	vector_face_direction(object);
}

/* When the rising animation ends, sets the wandering zombie walking in its direction
   (wandering_zombie.direction), facing the way it goes. */
void wandering_zombie_set_off(struct object *object)
{
	uint8_t direction = 0;

	if ((object->animation_flags & 1u) == 0u)
		return;
	object->flags = 0xC0u;
	direction = object->wandering_zombie.direction;
	vector_set_walk_speed_by_direction(object, direction);
	object->animation = (object->parameter + 1u) | 0x80u;
	object->state++;
	face_movement(object);
}

/* Counts the wandering zombie's walk down, then stops it and starts it sinking. */
void wandering_zombie_walk(struct object *object)
{
	uint8_t walk_animation = 0;
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->x_speed = 0;
		object->y_speed = 0;
		walk_animation = (object->parameter + 2u) | 0x80u;
		object->animation = walk_animation;
		object->flags = walk_animation;
		object->state++;
	}
}

/* Frees the wandering zombie's slot when its sinking animation ends. */
void wandering_zombie_remove_when_gone(struct object *object)
{
	if (object->animation_flags & 1u)
		object->flags = 0u;
}

/* Sets a zombie up: with its parameter's bit 7 it comes in at once with the behaviour zombie_behaviour,
   turned to its player; otherwise it stays hidden and takes its parameter, sprite attributes and
   behaviour from object_18_behaviours by its parameter. */
void zombie_setup(struct object *object)
{
	uint16_t choice = 0, setup = 0;
	struct object *nearest_player = NULL;
	uint16_t state = 0, behaviour = 0;

	setup = zombie_object_setup_ADDRESS;
	vector_object_setup(object, setup);
	object->zombie.vanishes = 1u;
	if ((int8_t)object->parameter < 0)
	{
		object->behaviour = 0x78C0u;
		nearest_player = vector_choose_nearest_player(object);
		vector_measure_target(object, nearest_player);
		object->parameter = 0u;
		object->state = 2u;
		return;
	}
	object->flags = 4u;
	choice = object_18_behaviours_ADDRESS + (int8_t)(((uint32_t)object->parameter << 1) << 1);
	state = (((uint32_t)BEHAVIOUR_CHOICE(choice)->state << 8u) | BEHAVIOUR_CHOICE(choice)->flags);
	object->parameter = state >> 8;
	ram.priority_bits = object->attributes & 0x30u;
	object->attributes = state | ram.priority_bits;
	behaviour = BEHAVIOUR_CHOICE(choice)->behaviour;
	object->behaviour = behaviour;
	object->state++;
}

/* The zombie's way in, by its action: rising out of the ground (or walking in as kind 97) until it joins
   the fight. */
void zombie_come_out(struct object *object)
{
	switch ((int8_t)(uint8_t)((uint32_t)object->action << 1))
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
	}
}

/* Starts the zombie's way in: either walking in from the side's edge with kind 97's walk, or rising out
   of the ground with its sound. */
void zombie_start_coming_out(struct object *object)
{
	uint8_t start_parameter = 0;
	uint16_t command = 0;
	struct object *nearest_player = NULL;
	uint8_t parameter = 0;
	uint16_t zombie_x = 0;

	if ((object->parameter & 3u) == 3u)
		object->vitality = 8u;
	nearest_player = vector_choose_nearest_player(object);
	vector_measure_target(object, nearest_player);
	parameter = object->parameter;
	start_parameter = parameter;
	if ((int8_t)parameter < 0)
	{
		object->flags = 0x80u;
		object->kind = 0x97u;
		object->animation = 0x90u;
		object->x_speed = 0x100;
		zombie_x = object->x;
		if (zombie_x >= 0xE0u)
			object->x_speed = 0u - object->x_speed;
		object->timer = 0x80u;
		object->action = 4u;
		return;
	}
	object->parameter = start_parameter & 0x7Fu;
	object->flags = 0x80u;
	object->animation = 0x92u;
	object->action++;
	command = 0x7B00u;
	vector_queue_sound(command);
}

/* Unused: does nothing. */
void unused_zombie_no_op(void)
{
}

/* When the zombie's rising animation ends, makes it hittable and, for parameter 0-1, plays its
   climbing-out animation; others join the fight at once. */
void zombie_finish_rising(struct object *object)
{
	if ((object->animation_flags & 1u) == 0u)
		return;
	object->flags = 0xC0u;
	if (object->parameter >= 2u)
	{
		object->retarget_time = 0x10u;
		object->parameter = 0u;
		object->state++;
		return;
	}
	object->animation = 0x87u;
	object->action++;
}

/* When the climbing-out animation ends, a zombie of parameter 1 joins the fight (step 2); one of
   parameter 0 sinks back into the ground (animation 93), out of reach. */
void zombie_finish_climbing(struct object *object)
{
	if ((object->animation_flags & 1u) == 0u)
		return;
	if (object->parameter == 0u)
	{
		object->flags = 0x80u;
		object->animation = 0x93u;
		object->action++;
		return;
	}
	object->retarget_time = 0x10u;
	object->parameter = 0u;
	object->state++;
}

/* Frees the zombie's slot when its sinking animation ends. */
void zombie_remove_when_sunk(struct object *object)
{
	if (object->animation_flags & 1u)
		object->flags = 0u;
}

/* Walks the zombie in for a while (its timer), then turns it back into kind 91 rising out of the ground,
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
	object->animation = 0x93u;
	object->action_step++;
}

/* When the zombie has sunk, moves it under the ground toward its player: across if it is far, along the
   depth if it is near. */
void zombie_burrow_move(struct object *object)
{
	uint8_t frame_flags = 0;
	uint16_t target_dx = 0;

	frame_flags = object->animation_flags;
	if ((frame_flags & 2u) != 0u)
		object->flags = 0x80u;
	if ((frame_flags & 1u) == 0u)
		return;
	target_dx = object->target_dx;
	if (target_dx < 0x40u)
	{
		object->timer = 0x20u;
		object->y_speed = 0x80;
		if ((int8_t)object->target_direction < 0)
			object->y_speed = 0u - object->y_speed;
		object->action_step++;
		return;
	}
	object->x_speed = 0x180;
	if ((int8_t)(object->target_direction - 0x40u) >= 0)
		object->x_speed = 0u - object->x_speed;
	object->timer = 0x50u;
	object->action_step++;
}

/* When the zombie's move under the ground is over, stops it and brings it up again with its sound,
   facing its player. */
void zombie_burrow_surface(struct object *object)
{
	uint16_t command = 0;
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
		return;
	object->flags = 0x80u;
	object->x_speed = 0;
	object->y_speed = 0;
	object->animation = 0x92u;
	object->action_step++;
	command = 0x7B00u;
	vector_queue_sound(command);
	vector_face_direction(object);
}

/* Makes the zombie hittable on the rising animation's marked frame and ends the action when it ends. */
void zombie_burrow_end(struct object *object)
{
	uint8_t frame_flags = 0;

	frame_flags = object->animation_flags;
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
	face_target(object);
	object->animation = 0x91u;
	object->action_step++;
}

/* On the crouch's marked frame, sends the zombie leaping toward its player with a sound. */
void zombie_leap_take_off(struct object *object)
{
	uint16_t command = 0;

	if ((object->animation_flags & 2u) == 0u)
		return;
	command = 0x301u;
	vector_queue_sound(command);
	object->x_speed = 0x100;
	object->z_speed = 0x400;
	if ((int8_t)(object->target_direction - 0x40u) >= 0)
		object->x_speed = 0u - object->x_speed;
	object->flags = 0xC8u;
	object->animation_flags = 0x80u;
	object->action_step++;
}

/* Slows the zombie's leap as it rises; once it falls, gives it its attacking hit box. */
void zombie_leap_rise(struct object *object)
{
	if (object->z_speed >= 0)
	{
		object->z_speed -= 0x10u;
		zombie_leap_land(object);
		return;
	}
	leftover_y = zombie_leap_rise_box_ADDRESS;
	vector_set_hit_box(object);
	object->action_step++;
	zombie_leap_fall(object);
}

/* Pulls the zombie down faster as it falls, then checks its landing. */
void zombie_leap_fall(struct object *object)
{
	object->z_speed -= 0x40u;
	zombie_leap_land(object);
}

/* When the leaping zombie lands, gives it back its plain hit box and stops it with the landing sound and
   a wait. */
void zombie_leap_land(struct object *object)
{
	uint32_t landed = 0;
	uint16_t command = 0;

	landed = vector_check_landing(object);
	if (landed == 0u)
		return;
	leftover_y = zombie_body_box_ADDRESS;
	vector_set_hit_box(object);
	object->x_speed = 0;
	command = 0x2000u;
	vector_queue_sound(command);
	object->timer = 0x20u;
	object->action_step++;
}

/* Holds the zombie still after landing, then turns it round. */
void zombie_leap_turn(struct object *object)
{
	uint8_t timer = 0;

	object->animation = 0x90u;
	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->timer = 0x20u;
		object->action_step++;
		object->attributes ^= 0x40u;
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
	object->animation = 0x90u;
	object->action_step++;
	face_target(object);
}

/* On the swipe's marked frame, gives the zombie its attacking hit box. */
void zombie_swipe_hit(struct object *object)
{
	if ((object->animation_flags & 2u) == 0u)
		return;
	object->action_step++;
	leftover_y = zombie_swipe_hit_box_ADDRESS;
	vector_set_hit_box(object);
}

/* Gives the zombie back its plain hit box and goes on to its step back. */
void zombie_swipe_recover(struct object *object)
{
	leftover_y = zombie_body_box_ADDRESS;
	vector_set_hit_box(object);
	object->action_step++;
	zombie_swipe_step_back(object);
}

/* When the swipe ends, walks the zombie backwards for 32 frames. */
void zombie_swipe_step_back(struct object *object)
{
	if ((object->animation_flags & 1u) == 0u)
		return;
	object->animation = 0x81u;
	object->x_speed = -0x100;
	if ((object->attributes & 0x40u) != 0u)
		object->x_speed = 0u - object->x_speed;
	object->timer = 0x20u;
	object->action_step++;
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
	if (object->animation_flags & 1u)
	{
		object->timer = 1u;
		object->state = 1u;
	}
}
