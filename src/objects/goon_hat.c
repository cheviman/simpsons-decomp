/**
 *    Name:        objects/goon_hat.c
 *    Description: the hat a goon with a hat throws
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* When the burst's animation ends, the hat goes away. */
void goon_hat_burst_end(struct object *object)
{
	uint8_t animation_flags = 0;

	animation_flags = object->animation_flags;
	if (animation_flags & 1u)
		object->flags = 0u;
}

/* Runs the hat's burst after a hit, by its substep. */
struct object *goon_hat_burst_steps(struct object *object)
{
	struct object *steps = NULL;
	uint8_t action_step = 0;

	for (;;)
	{
		steps = OBJECT(0x7F2Fu);
		action_step = object->action_step;
		switch ((int8_t)(uint8_t)((uint32_t)action_step << 1))
		{
		case 0:
			goon_hat_burst(object);
			return steps;
		case 2:
			goon_hat_burst_end(object);
			return steps;
		case 4:
		case 6:
			continue;
		case 8:
			return goon_hat_throw_start(object);
		case 10:
			goon_hat_turn_back(object);
			return steps;
		case 12:
			return goon_hat_return(object, steps);
		case 14:
			break;
		}
		break;
	}
	goon_hat_done();
	return steps;
}

/* Turns the hat into a burst of hit sparks and stops it. */
void goon_hat_burst(struct object *object)
{
	uint8_t action_step = 0;

	object->kind = 4u;
	object->animation = 0x80u;
	object->x_speed = 0;
	action_step = object->action_step;
	object->action_step = action_step + 1u;
}

/* Gives the hat the priority of the floor under it. */
void goon_hat_floor_priority(struct object *object)
{
	uint32_t negative = 0;
	uint8_t cell = 0;
	uint16_t floor_cell = 0;
	uint8_t attributes = 0;

	floor_cell = 0u;
	vector_floor_at_offset(object, &floor_cell, &negative);
	cell = (uint8_t)(floor_cell >> 8);
	if ((int8_t)cell >= 0)
	{
		ram.priority_bits = cell;
		object->floor_z = (object->floor_z & 0xFFu) | (((((cell & 0xFu) << 1) << 1) << 1 & 0xFFu) << 8u);
		ram.priority_bits &= 0x30u;
		attributes = object->attributes;
		object->attributes = (attributes & 0xCFu) | ram.priority_bits;
	}
}

/* Sets the hat flying fast the way its thrower faces, at the thrower's floor. */
struct object *goon_hat_throw_start(struct object *object)
{
	uint16_t setup = 0;
	struct object *thrower = NULL;
	uint8_t attributes = 0, state = 0;
	uint16_t floor_z = 0, x_speed = 0;
	struct object *parent = NULL;

	setup = goon_hat_throw_setup_ADDRESS;
	vector_object_setup(object, setup);
	object->flags = 0xC8u;
	object->timer = 0x20u;
	object->goon_hat.flight = 0x20u;
	parent = OBJECT(object->parent);
	thrower = parent;
	floor_z = thrower->floor_z;
	object->floor_z = floor_z;
	object->x_speed = 0x480;
	attributes = thrower->attributes;
	if ((attributes & 0x40u) != 0u)
	{
		x_speed = object->x_speed;
		object->x_speed = 0u - x_speed;
	}
	state = object->state;
	object->state = state + 1u;
	face_movement(object);
	return thrower;
}

/* Does nothing once the hat's flight has ended. */
void goon_hat_done(void)
{
}

/* After 32 frames turns the hat back towards its thrower. */
void goon_hat_turn_back(struct object *object)
{
	uint8_t timer = 0, flight = 0, state = 0;
	uint16_t x_speed = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
		return;
	object->timer = 0x20u;
	flight = object->goon_hat.flight;
	if (flight == 0u)
	{
		object->state = 3u;
		return;
	}
	x_speed = object->x_speed;
	object->x_speed = 0u - x_speed;
	state = object->state;
	object->state = state + 1u;
	face_movement(object);
}

/* Flies back; when its time runs out it goes away unless its thrower still throws. */
struct object *goon_hat_return(struct object *object, struct object *thrower)
{
	uint8_t flight = 0, timer = 0, state = 0, state_2 = 0;
	struct object *parent = NULL;

	flight = object->goon_hat.flight;
	if (flight == 0u)
	{
		object->state = 3u;
		return thrower;
	}
	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
		return thrower;
	parent = OBJECT(object->parent);
	thrower = parent;
	state = thrower->state;
	if (state != 4u)
	{
		object->flags = 0u;
		return thrower;
	}
	state_2 = object->state;
	object->state = state_2 + 1u;
	return thrower;
}

/* Ends the hat's flight once its thrower is back at its throwing step. */
struct object *goon_hat_check_thrower(struct object *object, struct object *thrower)
{
	uint8_t flight = 0, state = 0;
	struct object *parent = NULL;

	flight = object->goon_hat.flight;
	if (flight != 0u)
	{
		parent = OBJECT(object->parent);
		thrower = parent;
		state = thrower->state;
		if (state == 4u)
			object->goon_hat.flight = 0u;
	}
	return thrower;
}
