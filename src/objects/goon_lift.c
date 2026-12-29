/**
 *    Name:        objects/goon_lift.c
 *    Description: stage 7's lift that brings goons down (5280 types 39 and 3A)
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Sets the lift up hidden and puts in its two parts (type 3A). */
uint16_t goon_lift_setup(struct object *object)
{
	struct object *ignored_object_2 = NULL;
	uint32_t slot_found = 0;
	uint16_t ignored16 = 0, ignored16_2 = 0, ignored16_3 = 0, setup = 0;
	struct object *part = NULL;
	uint8_t state = 0;

	setup = goon_lift_object_setup_ADDRESS;
	vector_object_setup(object, setup);
	object->flags = 4u;
	object->attributes = 0x20u;
	state = object->state;
	object->state = state + 1u;
	leftover_y = goon_lift_part_child_1_ADDRESS;
	vector_spawn_child(object, &ignored16, &ignored_object_2, &ignored16_3, &slot_found);
	leftover_y = goon_lift_part_child_2_ADDRESS;
	vector_spawn_child(object, &ignored16, &part, &ignored16_3, &slot_found);
	return ADDRESS(part);
}

/* When the scroll brings it on, shows the lift coming down with its two goons (4F80 type 13). */
uint16_t goon_lift_arrive(struct object *object, uint16_t states)
{
	struct object *ignored_object_2 = NULL;
	uint32_t slot_found = 0;
	uint16_t ignored16 = 0, ignored16_2 = 0, ignored16_3 = 0;
	struct object *goon = NULL;
	uint8_t state = 0;
	uint16_t lift_x = 0;

	lift_x = object->x;
	if (lift_x >= 0x140u)
		return states;
	object->flags = 0x80u;
	object->z_speed = -0x100;
	object->timer = 0x60u;
	state = object->state;
	object->state = state + 1u;
	leftover_y = goon_lift_goon_1_ADDRESS;
	vector_spawn_child(object, &ignored16, &ignored_object_2, &ignored16_3, &slot_found);
	leftover_y = goon_lift_goon_2_ADDRESS;
	vector_spawn_child(object, &ignored16, &goon, &ignored16_3, &slot_found);
	return ADDRESS(goon);
}

/* Counts the descent down, then stops the lift for 128 frames. */
void goon_lift_stop(struct object *object)
{
	uint8_t timer = 0, state = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->z_speed = 0;
		object->timer = 0x80u;
		state = object->state;
		object->state = state + 1u;
	}
}

/* Counts down, then moves the lift down again for 96 frames. */
void goon_lift_descend(struct object *object)
{
	uint8_t timer = 0, state = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->z_speed = -0x100;
		object->timer = 0x60u;
		state = object->state;
		object->state = state + 1u;
	}
}

/* Counts down, then stops the lift for 32 frames. */
void goon_lift_settle(struct object *object)
{
	uint8_t timer = 0, state = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
		return;
	object->z_speed = 0;
	object->timer = 0x20u;
	state = object->state;
	object->state = state + 1u;
}

/* Counts down, then makes the lift hittable for 96 frames. */
void goon_lift_open(struct object *object)
{
	uint8_t timer = 0, state = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->flags = 0xC0u;
		object->timer = 0x60u;
		state = object->state;
		object->state = state + 1u;
	}
}

/* Counts down, then sends the lift back up, unhittable. */
void goon_lift_rise(struct object *object)
{
	uint8_t timer = 0, state = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->flags = 0x80u;
		object->z_speed = 0x100;
		state = object->state;
		object->state = state + 1u;
	}
}

/* Counts the rise down and frees the lift's slot. */
void goon_lift_remove(struct object *object)
{
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
		object->flags = 0u;
}

/* Sets the lift's part up with the lift's step it changes at, its wait and its height from
   channel_6_scenery_parts. */
uint16_t goon_lift_part_setup(struct object *object)
{
	uint16_t part = 0, setup = 0;
	uint8_t parameter = 0, height = 0, state = 0;
	uint16_t parent_step = 0;

	setup = goon_lift_part_object_setup_ADDRESS;
	vector_object_setup(object, setup);
	object->flags = 0x80u;
	object->attributes = 0x20u;
	parameter = object->parameter;
	part = channel_6_scenery_parts_ADDRESS + (int8_t)(((uint32_t)parameter << 1) << 1);
	parent_step = (((uint32_t)CHANNEL_6_SCENERY_PART(part)->parent_step << 8u) | CHANNEL_6_SCENERY_PART(part)->wait);
	object->goon_lift_part.lift_step = parent_step >> 8;
	object->goon_lift_part.wait = parent_step;
	height = CHANNEL_6_SCENERY_PART(part)->height;
	object->z = height;
	state = object->state;
	object->state = state + 1u;
	return part;
}

/* Waits for the lift (field 40) to reach its step, then plays animation 82. */
uint16_t goon_lift_part_wait_for_lift(struct object *object)
{
	struct object *lift = NULL;
	uint8_t state = 0, lift_step = 0, state_2 = 0;
	struct object *parent = NULL;

	parent = OBJECT(object->parent);
	lift = parent;
	state = lift->state;
	lift_step = object->goon_lift_part.lift_step;
	if (state == lift_step)
	{
		object->animation = 0x82u;
		state_2 = object->state;
		object->state = state_2 + 1u;
	}
	return ADDRESS(lift);
}

/* Counts its wait down, then plays animation 8F. */
void goon_lift_part_change(struct object *object)
{
	uint8_t wait = 0, state = 0;

	wait = object->goon_lift_part.wait;
	object->goon_lift_part.wait = wait - 1u;
	if (wait != 1u)
	{
		goon_lift_part_idle();
		return;
	}
	object->animation = 0x8Fu;
	state = object->state;
	object->state = state + 1u;
	goon_lift_part_idle();
}

/* The part after its change: nothing to do. */
void goon_lift_part_idle(void)
{
}
