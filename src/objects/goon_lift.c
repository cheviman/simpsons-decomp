/**
 *    Name:        objects/goon_lift.c
 *    Description: stage 7's lift that brings goons down (5280 types 39 and 3A)
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Sets the lift up hidden and puts in its two parts. */
void goon_lift_setup(struct object *object)
{
	vector_object_setup(object, goon_lift_object_setup);
	object->flags = OBJECT_HIDDEN;
	object->attributes = OBJECT_PRIORITY_2;
	object->state++;
	vector_spawn_child(object, goon_lift_part_child_1);
	vector_spawn_child(object, goon_lift_part_child_2);
}

/* When the scroll brings it on, shows the lift coming down with its two goons. */
void goon_lift_arrive(struct object *object)
{
	if (object->x >= 320)
		return;
	object->flags = OBJECT_SHOWN;
	object->z_speed = -PIXELS(1);
	object->timer = 96;
	object->state++;
	vector_spawn_child(object, goon_lift_goon_1);
	vector_spawn_child(object, goon_lift_goon_2);
}

/* Counts the descent down, then stops the lift for 128 frames. */
void goon_lift_stop(struct object *object)
{
	if (--object->timer == 0)
	{
		object->z_speed = 0;
		object->timer = 128;
		object->state++;
	}
}

/* Counts down, then moves the lift down again for 96 frames. */
void goon_lift_descend(struct object *object)
{
	if (--object->timer == 0)
	{
		object->z_speed = -PIXELS(1);
		object->timer = 96;
		object->state++;
	}
}

/* Counts down, then stops the lift for 32 frames. */
void goon_lift_settle(struct object *object)
{
	if (--object->timer != 0)
		return;
	object->z_speed = 0;
	object->timer = 32;
	object->state++;
}

/* Counts down, then makes the lift hittable for 96 frames. */
void goon_lift_open(struct object *object)
{
	if (--object->timer == 0)
	{
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
		object->timer = 96;
		object->state++;
	}
}

/* Counts down, then sends the lift back up, unhittable. */
void goon_lift_rise(struct object *object)
{
	if (--object->timer == 0)
	{
		object->flags = OBJECT_SHOWN;
		object->z_speed = PIXELS(1);
		object->state++;
	}
}

/* Counts the rise down and frees the lift's slot. */
void goon_lift_remove(struct object *object)
{
	if (--object->timer == 0)
		object->flags = OBJECT_FREE;
}

/* Sets the lift's part up with the lift's step it changes at, its wait and its height from
   channel_6_scenery_parts. */
void goon_lift_part_setup(struct object *object)
{
	vector_object_setup(object, goon_lift_part_object_setup);
	object->flags = OBJECT_SHOWN;
	object->attributes = OBJECT_PRIORITY_2;
	const struct channel_6_scenery_part *part = &channel_6_scenery_parts[object->parameter];
	object->goon_lift_part.lift_step = part->parent_step;
	object->goon_lift_part.wait = part->wait;
	object->z = part->height;
	object->state++;
}

/* Waits for the lift to reach the part's step, then plays its next animation. */
void goon_lift_part_wait_for_lift(struct object *object)
{
	if (parent_of(object)->state == object->goon_lift_part.lift_step)
	{
		object->animation = ANIMATION_RESTART | 2;
		object->state++;
	}
}

/* Counts its wait down, then plays its next animation. */
void goon_lift_part_change(struct object *object)
{
	if (--object->goon_lift_part.wait == 0)
	{
		object->animation = ANIMATION_RESTART | 15;
		object->state++;
	}
	goon_lift_part_idle();
}

/* The part after its change: nothing to do. */
void goon_lift_part_idle(void)
{
}
