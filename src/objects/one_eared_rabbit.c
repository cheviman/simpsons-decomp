/**
 *    Name:        objects/one_eared_rabbit.c
 *    Description: Krustyland's kind 98 enemy, let out by the doors
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Sets up the kind 98 enemy: state 0 fights at once, the others walk out of a door first. */
void one_eared_rabbit_start(struct object *object)
{
	uint16_t setup = 0;

	setup = one_eared_rabbit_setup_ADDRESS;
	vector_object_setup(object, setup);
	object->one_eared_rabbit.vanishes = 1u;
	object->one_eared_rabbit.setup_count++;
	object->behaviour = 0x7CE6u;
	object->retarget_time = 0x10u;
	if (object->parameter == 0u)
	{
		object->parameter = 0u;
		object->state = 2u;
		return;
	}
	object->flags = 0x80u;
	object->attributes = 0x20u;
	object->state++;
}

/* Runs the kind 98 enemy's walk out of the door by its substep. */
void one_eared_rabbit_entrance_steps(struct object *object)
{
	switch ((int8_t)(uint8_t)((uint32_t)object->action_step << 1))
	{
	case 0:
		one_eared_rabbit_entrance_show(object);
		return;
	case 2:
		one_eared_rabbit_entrance_next(object);
		return;
	case 4:
		one_eared_rabbit_entrance_wait(object);
		return;
	case 6:
		one_eared_rabbit_entrance_walk(object);
		return;
	case 8:
		one_eared_rabbit_entrance_reach_floor(object);
		return;
	}
}

/* Shows the enemy in the doorway. */
void one_eared_rabbit_entrance_show(struct object *object)
{
	object->timer = 0x40u;
	object->z = 4u;
	object->animation = 0x86u;
	object->floor_z = 0u;
	object->parameter = 0u;
	object->action_step++;
}

/* Goes on to the next substep. */
void one_eared_rabbit_entrance_next(struct object *object)
{
	object->action_step++;
}

/* Waits 64 frames in the doorway. */
void one_eared_rabbit_entrance_wait(struct object *object)
{
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->timer = 0x20u;
		object->action_step++;
	}
}

/* After 32 frames more, walks out. */
void one_eared_rabbit_entrance_walk(struct object *object)
{
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->y_speed = -0x100;
		object->animation = 0x81u;
		object->action_step++;
	}
}

/* Walks until there is floor under it, then fights. */
void one_eared_rabbit_entrance_reach_floor(struct object *object)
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
		object->state = 2u;
	}
}

/* Steps back from its target for 32 frames. */
void one_eared_rabbit_step_back(struct object *object)
{
	object->animation = 0x87u;
	face_target(object);
	object->timer = 0x20u;
	object->x_speed = 0x80;
	if ((object->attributes & 0x40u) != 0u)
		object->x_speed = 0u - object->x_speed;
	object->action_step++;
}

/* Goes back to the fight. */
void one_eared_rabbit_step_back_end(struct object *object)
{
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
		return;
	object->state = 2u;
	object->timer = 0u;
}

/* Starts its strike facing the target. */
void one_eared_rabbit_strike_swing(struct object *object)
{
	object->animation = 0x90u;
	face_target(object);
	object->action_step++;
}

/* At the strike's mark, puts out its hit box. */
void one_eared_rabbit_strike_hit(struct object *object)
{
	if ((object->animation_flags & 2u) == 0u)
		return;
	leftover_y = one_eared_rabbit_strike_hit_box_ADDRESS;
	vector_set_hit_box(object);
	object->action_step++;
}

/* Takes its body's hit box back and waits for the animation's end. */
void one_eared_rabbit_strike_recover(struct object *object)
{
	leftover_y = one_eared_rabbit_body_box_ADDRESS;
	vector_set_hit_box(object);
	object->action_step++;
	one_eared_rabbit_strike_end(object);
}

/* When the animation ends, goes back to the fight. */
void one_eared_rabbit_strike_end(struct object *object)
{
	if (object->animation_flags & 1u)
	{
		object->state = 2u;
		object->timer = 0u;
		return;
	}
}
