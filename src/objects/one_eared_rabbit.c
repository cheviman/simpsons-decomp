/**
 *    Name:        objects/one_eared_rabbit.c
 *    Description: Krustyland's kind 98 enemy, let out by the doors
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Sets up the one-eared rabbit: with a zero parameter it fights at once, otherwise it walks out of a
   door first. */
void one_eared_rabbit_start(struct object *object)
{
	vector_object_setup(object, one_eared_rabbit_setup);
	object->one_eared_rabbit.vanishes = 1u;
	object->one_eared_rabbit.setup_count++;
	object->behaviour = data_place(one_eared_rabbit_behaviour);
	object->retarget_time = 0x10u;
	if (object->parameter == 0u)
	{
		object->parameter = 0u;
		object->state = ENEMY_THINK;
		return;
	}
	object->flags = OBJECT_SHOWN;
	object->attributes = OBJECT_PRIORITY_2;
	object->state++;
}

/* Runs the one-eared rabbit's walk out of the door, one step at a time. */
void one_eared_rabbit_entrance_steps(struct object *object)
{
	switch (object->action_step & 0x7Fu)
	{
	case ONE_EARED_RABBIT_ENTRANCE_SHOW:
		one_eared_rabbit_entrance_show(object);
		return;
	case ONE_EARED_RABBIT_ENTRANCE_NEXT:
		one_eared_rabbit_entrance_next(object);
		return;
	case ONE_EARED_RABBIT_ENTRANCE_WAIT:
		one_eared_rabbit_entrance_wait(object);
		return;
	case ONE_EARED_RABBIT_ENTRANCE_WALK:
		one_eared_rabbit_entrance_walk(object);
		return;
	case ONE_EARED_RABBIT_ENTRANCE_REACH_FLOOR:
		one_eared_rabbit_entrance_reach_floor(object);
		return;
	}
}

/* Shows the enemy in the doorway. */
void one_eared_rabbit_entrance_show(struct object *object)
{
	object->timer = 0x40u;
	object->z = 4;
	object->animation = ANIMATION_RESTART | 6u;
	object->floor_z = 0;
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
	if (--object->timer == 0u)
	{
		object->timer = 0x20u;
		object->action_step++;
	}
}

/* After 32 frames more, walks out. */
void one_eared_rabbit_entrance_walk(struct object *object)
{
	if (--object->timer == 0u)
	{
		object->y_speed = -0x100;
		object->animation = ANIMATION_RESTART | 1u;
		object->action_step++;
	}
}

/* Walks until there is floor under it, then fights. */
void one_eared_rabbit_entrance_reach_floor(struct object *object)
{
	uint32_t no_floor = 0;
	uint8_t floor_value = 0;

	vector_floor_at_offset(object, 0u, &floor_value, &no_floor);
	if ((floor_value & 0x80u) == 0u)
	{
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
		object->state = ENEMY_THINK;
	}
}

/* Steps back from its target for 32 frames. */
void one_eared_rabbit_step_back(struct object *object)
{
	object->animation = ANIMATION_RESTART | 7u;
	face_target(object);
	object->timer = 0x20u;
	object->x_speed = 0x80;
	if ((object->attributes & OBJECT_FACES_LEFT) != 0u)
		object->x_speed = -object->x_speed;
	object->action_step++;
}

/* Goes back to the fight. */
void one_eared_rabbit_step_back_end(struct object *object)
{
	if (--object->timer != 0u)
		return;
	object->state = ENEMY_THINK;
	object->timer = 0u;
}

/* Starts its strike facing the target. */
void one_eared_rabbit_strike_swing(struct object *object)
{
	object->animation = ANIMATION_RESTART | 0x10u;
	face_target(object);
	object->action_step++;
}

/* At the strike's mark, puts out its hit box. */
void one_eared_rabbit_strike_hit(struct object *object)
{
	if ((object->animation_flags & ANIMATION_MARK) == 0u)
		return;
	vector_set_hit_box(object, one_eared_rabbit_strike_hit_box);
	object->action_step++;
}

/* Takes its body's hit box back and waits for the animation's end. */
void one_eared_rabbit_strike_recover(struct object *object)
{
	vector_set_hit_box(object, one_eared_rabbit_body_box);
	object->action_step++;
	one_eared_rabbit_strike_end(object);
}

/* When the animation ends, goes back to the fight. */
void one_eared_rabbit_strike_end(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
	{
		object->state = ENEMY_THINK;
		object->timer = 0u;
		return;
	}
}
