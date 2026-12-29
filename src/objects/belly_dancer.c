/**
 *    Name:        objects/belly_dancer.c
 *    Description: the kind 8E figures (types 24, 5280 20) and the shot type 24 throws (4D40 type 11)
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* The shot that has hit (steps FE, FF), by field 29: it stops, bursts and goes. */
uint16_t spark_shot_burst(struct object *object)
{
	uint16_t step_handlers = 0;
	uint8_t action_step = 0;

	for (;;)
	{
		step_handlers = spark_shot_burst_steps_ADDRESS;
		action_step = object->action_step;
		switch ((int8_t)(uint8_t)((uint32_t)action_step << 1))
		{
		case 0:
			spark_shot_burst_start(object);
			return step_handlers;
		case 2:
			break;
		case -8:
		case -6:
			continue;
		case -4:
			return spark_shot_setup(object);
		case -2:
			spark_shot_fly();
			return step_handlers;
		}
		break;
	}
	spark_shot_remove(object);
	return step_handlers;
}

/* Stops the shot and plays its burst. */
void spark_shot_burst_start(struct object *object)
{
	uint8_t action_step = 0;

	object->x_speed = 0;
	object->animation = 0x80u;
	action_step = object->action_step;
	object->action_step = action_step + 1u;
}

/* Frees the shot's slot when its burst ends. */
void spark_shot_remove(struct object *object)
{
	uint8_t animation_flags = 0;

	animation_flags = object->animation_flags;
	if (animation_flags & 1u)
		object->flags = 0u;
}

/* Sets the shot up flying left fast, able to hurt. */
uint16_t spark_shot_setup(struct object *object)
{
	uint16_t setup = 0;
	uint8_t attributes = 0, state = 0;

	setup = spark_shot_object_setup_ADDRESS;
	vector_object_setup(object, setup);
	object->attack = 1u;
	object->flags = 0xC8u;
	attributes = object->attributes;
	object->attributes = (attributes & 0xCFu) | 0x10u;
	object->x_speed = -0x300;
	state = object->state;
	object->state = state + 1u;
	spark_shot_fly();
	return setup;
}

/* The shot's flight: nothing to do, it moves by its speed. */
void spark_shot_fly(void)
{
}

/* Sends the thrower into its hit step (FF) when it is hit. */
void belly_dancer_thrower_check_hit(struct object *object)
{
	uint8_t state = 0;

	state = object->state;
	if ((int8_t)state >= 0 && (object->flags & 0x20u) != 0u)
		object->state = 0xFFu;
}

/* The thrower when hit (step FF), by field 29: it runs off. */
void belly_dancer_thrower_hurt(struct object *object)
{
	uint8_t action_step = 0;

	for (;;)
	{
		action_step = object->action_step;
		switch ((int8_t)(uint8_t)((uint32_t)action_step << 1))
		{
		case 0:
			belly_dancer_thrower_run_off(object);
			return;
		case 2:
			belly_dancer_thrower_running();
			return;
		case 4:
			belly_dancer_thrower_stagger(object);
			return;
		case 6:
			break;
		case -14:
			continue;
		case -12:
			belly_dancer_thrower_setup(object);
			return;
		case -10:
			belly_dancer_thrower_wait(object);
			return;
		case -8:
			belly_dancer_thrower_wind_up(object);
			return;
		case -6:
			belly_dancer_thrower_throw(object);
			return;
		case -4:
			belly_dancer_thrower_follow_through(object);
			return;
		case -2:
			belly_dancer_thrower_repeat(object);
			return;
		}
		break;
	}
	belly_dancer_thrower_recover(object);
}

/* Sends the hit thrower running off to the right. */
void belly_dancer_thrower_run_off(struct object *object)
{
	uint8_t attributes = 0, action_step = 0;

	attributes = object->attributes;
	object->attributes = (attributes & 0xCFu) | 0x10u;
	object->x_speed = 0x100;
	object->animation = 0x82u;
	action_step = object->action_step;
	object->action_step = action_step + 1u;
	face_movement(object);
}

/* The thrower running off: nothing to do until it leaves the screen. */
void belly_dancer_thrower_running(void)
{
}

/* Unused: runs the kind 8E thrower by its step: stagger or recover, the negative steps its other
   handlers. */
void unused_kind_8e_thrower_run_step(struct object *object)
{
	uint8_t action_step = 0;

	action_step = object->action_step;
	switch ((int8_t)(uint8_t)((uint32_t)action_step << 1))
	{
	case 0:
		belly_dancer_thrower_stagger(object);
		return;
	case 2:
		belly_dancer_thrower_recover(object);
		return;
	case -18:
		belly_dancer_thrower_hurt(object);
		return;
	case -16:
		belly_dancer_thrower_setup(object);
		return;
	case -14:
		belly_dancer_thrower_wait(object);
		return;
	case -12:
		belly_dancer_thrower_wind_up(object);
		return;
	case -10:
		belly_dancer_thrower_throw(object);
		return;
	case -8:
		belly_dancer_thrower_follow_through(object);
		return;
	case -6:
		belly_dancer_thrower_repeat(object);
		return;
	case -4:
		belly_dancer_thrower_run_off(object);
		return;
	case -2:
		belly_dancer_thrower_running();
		return;
	}
}

/* Plays the thrower's animation 84. */
void belly_dancer_thrower_stagger(struct object *object)
{
	uint8_t action_step = 0;

	object->animation = 0x84u;
	action_step = object->action_step;
	object->action_step = action_step + 1u;
}

/* When that animation ends, makes the thrower hittable and starts it throwing again. */
void belly_dancer_thrower_recover(struct object *object)
{
	uint8_t animation_flags = 0;

	animation_flags = object->animation_flags;
	if (animation_flags & 1u)
	{
		object->flags = 0xC0u;
		object->state = 2u;
	}
}

/* Sets the thrower up facing left. */
void belly_dancer_thrower_setup(struct object *object)
{
	uint16_t setup = 0;
	uint8_t attributes = 0, state = 0;

	setup = belly_dancer_thrower_object_setup_ADDRESS;
	vector_object_setup(object, setup);
	attributes = object->attributes;
	object->attributes = attributes | 0x40u;
	state = object->state;
	object->state = state + 1u;
}

/* Waits for the scroll to bring the thrower on the screen. */
void belly_dancer_thrower_wait(struct object *object)
{
	uint8_t state = 0;
	uint16_t screen_x = 0;

	screen_x = object->x;
	if (screen_x < 0x150u)
	{
		state = object->state;
		object->state = state + 1u;
	}
}

/* Starts the thrower's throw. */
void belly_dancer_thrower_wind_up(struct object *object)
{
	uint8_t state = 0;

	object->animation = 0x83u;
	state = object->state;
	object->state = state + 1u;
}

/* On the throw's marked frame, puts in the shot. */
void belly_dancer_thrower_throw(struct object *object)
{
	struct object *ignored_object = NULL;
	uint32_t carry = 0;
	uint16_t child_object = 0, ignored16 = 0;
	uint8_t animation_flags = 0, state = 0;

	animation_flags = object->animation_flags;
	if ((animation_flags & 2u) == 0u)
		return;
	leftover_y = belly_dancer_thrower_throw_child_ADDRESS;
	child_object = belly_dancer_thrower_throw_child_ADDRESS;
	spawn_list_2_child(object, child_object, &ignored_object, &carry);
	state = object->state;
	object->state = state + 1u;
	belly_dancer_thrower_follow_through(object);
}

/* When the throw ends, plays the thrower's animation 81. */
void belly_dancer_thrower_follow_through(struct object *object)
{
	uint8_t animation_flags = 0, state = 0;

	animation_flags = object->animation_flags;
	if (animation_flags & 1u)
	{
		object->animation = 0x81u;
		state = object->state;
		object->state = state + 1u;
	}
}

/* When that animation ends, starts another throw. */
void belly_dancer_thrower_repeat(struct object *object)
{
	uint8_t animation_flags = 0;

	animation_flags = object->animation_flags;
	if (animation_flags & 1u)
		object->state = 2u;
}
