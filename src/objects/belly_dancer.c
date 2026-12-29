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

	step_handlers = spark_shot_burst_steps_ADDRESS;
	switch ((int8_t)(uint8_t)((uint32_t)object->action_step << 1))
	{
	case 0:
		spark_shot_burst_start(object);
		return step_handlers;
	case 2:
		spark_shot_remove(object);
		return step_handlers;
	}
	unreachable();
}

/* Stops the shot and plays its burst. */
void spark_shot_burst_start(struct object *object)
{
	object->x_speed = 0;
	object->animation = 0x80u;
	object->action_step++;
}

/* Frees the shot's slot when its burst ends. */
void spark_shot_remove(struct object *object)
{
	if (object->animation_flags & 1u)
		object->flags = 0u;
}

/* Sets the shot up flying left fast, able to hurt. */
uint16_t spark_shot_setup(struct object *object)
{
	uint16_t setup = 0;

	setup = spark_shot_object_setup_ADDRESS;
	vector_object_setup(object, setup);
	object->attack = 1u;
	object->flags = 0xC8u;
	object->attributes = (object->attributes & 0xCFu) | 0x10u;
	object->x_speed = -0x300;
	object->state++;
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
	if ((int8_t)object->state >= 0 && (object->flags & 0x20u) != 0u)
		object->state = 0xFFu;
}

/* The thrower when hit (step FF), by field 29: it runs off. */
void belly_dancer_thrower_hurt(struct object *object)
{
	switch ((int8_t)(uint8_t)((uint32_t)object->action_step << 1))
	{
	case 0:
		belly_dancer_thrower_run_off(object);
		return;
	case 2:
		belly_dancer_thrower_running();
		return;
	}
}

/* Sends the hit thrower running off to the right. */
void belly_dancer_thrower_run_off(struct object *object)
{
	object->attributes = (object->attributes & 0xCFu) | 0x10u;
	object->x_speed = 0x100;
	object->animation = 0x82u;
	object->action_step++;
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
	switch ((int8_t)(uint8_t)((uint32_t)object->action_step << 1))
	{
	case 0:
		belly_dancer_thrower_stagger(object);
		return;
	case 2:
		belly_dancer_thrower_recover(object);
		return;
	}
}

/* Plays the thrower's animation 84. */
void belly_dancer_thrower_stagger(struct object *object)
{
	object->animation = 0x84u;
	object->action_step++;
}

/* When that animation ends, makes the thrower hittable and starts it throwing again. */
void belly_dancer_thrower_recover(struct object *object)
{
	if (object->animation_flags & 1u)
	{
		object->flags = 0xC0u;
		object->state = 2u;
	}
}

/* Sets the thrower up facing left. */
void belly_dancer_thrower_setup(struct object *object)
{
	uint16_t setup = 0;

	setup = belly_dancer_thrower_object_setup_ADDRESS;
	vector_object_setup(object, setup);
	object->attributes |= 0x40u;
	object->state++;
}

/* Waits for the scroll to bring the thrower on the screen. */
void belly_dancer_thrower_wait(struct object *object)
{
	if (object->x < 0x150u)
		object->state++;
}

/* Starts the thrower's throw. */
void belly_dancer_thrower_wind_up(struct object *object)
{
	object->animation = 0x83u;
	object->state++;
}

/* On the throw's marked frame, puts in the shot. */
void belly_dancer_thrower_throw(struct object *object)
{
	uint32_t child_placed = 0;
	uint16_t child_object = 0;
	struct object *ignored16 = OBJECT(0u);

	if ((object->animation_flags & 2u) == 0u)
		return;
	leftover_y = belly_dancer_thrower_throw_child_ADDRESS;
	child_object = belly_dancer_thrower_throw_child_ADDRESS;
	spawn_list_2_child(object, child_object, &ignored16, &child_placed);
	object->state++;
	belly_dancer_thrower_follow_through(object);
}

/* When the throw ends, plays the thrower's animation 81. */
void belly_dancer_thrower_follow_through(struct object *object)
{
	if (object->animation_flags & 1u)
	{
		object->animation = 0x81u;
		object->state++;
	}
}

/* When that animation ends, starts another throw. */
void belly_dancer_thrower_repeat(struct object *object)
{
	if (object->animation_flags & 1u)
		object->state = 2u;
}
