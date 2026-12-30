/**
 *    Name:        objects/running_animal.c
 *    Description: the dogs and squirrels running across the stages
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Runs the animal's knock-away by its substep. */
void running_animal_hit_steps(struct object *object)
{
	switch (object->action_step & 0x7Fu)
	{
	case RUNNING_ANIMAL_KNOCKED:
		running_animal_knocked(object);
		return;
	case RUNNING_ANIMAL_KNOCKED_AWAY:
		running_animal_knocked_away(object);
		return;
	case RUNNING_ANIMAL_KNOCKED_BACK:
		running_animal_knocked_back(object);
		return;
	case RUNNING_ANIMAL_GONE:
		running_animal_gone();
		return;
	}
	unreachable();
}

/* Knocked away: shows its knocked look and flies up the screen. */
void running_animal_knocked(struct object *object)
{
	object->kind = KIND_HIT_SPARKS;
	object->animation = object->running_animal.look + 1u;
	object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
	object->y_speed = -0x300;
	object->z_speed = 0x80;
	object->zoom_x = 0x40u;
	object->zoom_y = 0x40u;
	object->action_step++;
	running_animal_knocked_away(object);
}

/* Flies away shrinking until there is no floor ahead, then drops. */
void running_animal_knocked_away(struct object *object)
{
	uint32_t no_floor = 0;
	uint8_t floor_value = 0, value_ahead = 0, smaller_zoom = 0;

	object->flags = OBJECT_SHOWN | OBJECT_ZOOMED | OBJECT_IN_AIR;
	smaller_zoom = object->zoom_x - 1u;
	if (smaller_zoom >= 0x20u)
	{
		object->zoom_x = smaller_zoom;
		object->zoom_y = smaller_zoom;
	}
	vector_floor_ahead_y(object, &value_ahead, &no_floor);
	if ((value_ahead & 0x80u) == 0u)
		return;
	vector_floor_at_offset(object, 0u, &floor_value, &no_floor);
	object->floor_z = (object->floor_z & 0xFF00u) | ((floor_value & 0xFu) << 3);
	object->y_speed = 0;
	object->z_speed = -0x80;
	object->action_step++;
}

/* Grows back and, on landing at full size, runs off again. */
void running_animal_knocked_back(struct object *object)
{
	uint8_t bigger_zoom = 0;

	object->flags = OBJECT_SHOWN | OBJECT_ZOOMED | OBJECT_IN_AIR;
	bigger_zoom = object->zoom_x + 1u;
	if (bigger_zoom <= 0x40u)
	{
		object->zoom_x = bigger_zoom;
		object->zoom_y = bigger_zoom;
	}
	object->z_speed -= 0x10u;
	if (vector_check_landing(object) == 0u || object->zoom_x < 0x40u)
	{
		running_animal_gone();
		return;
	}
	object->kind = object->running_animal.look >> 8;
	object->animation = ANIMATION_RESTART;
	object->x_speed = 0x200;
	if (object->x < 0xE0u)
		object->x_speed = -object->x_speed;
	object->flags = OBJECT_SHOWN;
	object->action_step++;
	face_movement(object);
}

/* Does nothing (after it ran off). */
void running_animal_gone(void)
{
}

/* Sets an animal up by its spawn's state: its kind, look, timings, and runs it in from its side. */
void running_animal_start(struct object *object)
{
	const struct running_animal *running_animal = NULL;

	vector_object_setup(object, running_animal_setup);
	running_animal = &running_animals[object->parameter];
	object->kind = running_animal->kind;
	object->running_animal.look = (object->kind << 8) | running_animal->animation;
	object->attributes = running_animal->attributes;
	object->running_animal.quiet = running_animal->quiet;
	object->running_animal.stop_frames = running_animal_timings[object->parameter].wait;
	object->running_animal.fast = running_animal_timings[object->parameter].fast;
	object->flags = OBJECT_SHOWN;
	object->carried = 0u;
	object->timer = 0x40u;
	object->running_animal.stops_left = 2u;
	object->x_speed = 0x100;
	if (object->x >= 0xE0u)
		object->x_speed = -object->x_speed;
	object->running_animal.run_speed = object->x_speed;
	object->state++;
}

/* Runs for 64 frames, then stops for its stop time. */
void running_animal_run(struct object *object)
{
	if (--object->timer == 0u)
	{
		object->timer = object->running_animal.stop_frames;
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
		object->attack = 0xFFu;
		object->x_speed = 0;
		object->animation = ANIMATION_RESTART | 1u;
		object->state++;
	}
}

/* After its stop, runs again; after its second run it runs off for good. */
void running_animal_stop(struct object *object)
{
	if (object->carried != 0u)
	{
		running_animal_idle();
		return;
	}
	if (--object->timer != 0u)
	{
		running_animal_idle();
		return;
	}
	object->flags = OBJECT_SHOWN;
	object->timer = 0x40u;
	object->attack = HIT_NONE;
	object->kind = object->running_animal.look >> 8;
	object->animation = ANIMATION_RESTART;
	object->x_speed = object->running_animal.run_speed;
	if (--object->running_animal.stops_left != 0u)
	{
		object->state--;
		running_animal_idle();
		return;
	}
	object->state = RUNNING_ANIMAL_IDLE;
}

/* Does nothing. */
void running_animal_idle(void)
{
}

/* Picked up: marked carried, with its carried look. */
void running_animal_picked_up(struct object *object)
{
	object->carried = 1u;
	object->flags = OBJECT_SHOWN;
	object->kind = KIND_HIT_SPARKS;
	object->animation = object->running_animal.look;
	object->state--;
}

/* Thrown: yelps unless quiet, at half speed unless fast, with its hit box, hurting enemies. */
void running_animal_thrown(struct object *object)
{
	if (object->running_animal.quiet == 0u)
		vector_queue_sound(SOUND_ANIMAL_THROWN);
	if (object->running_animal.fast == 0u)
		object->x_speed = object->x_speed >> 1;
	object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
	object->carried = 0u;
	object->animation = object->running_animal.look + 1u;
	vector_set_hit_box(object, running_animal_thrown_box);
	object->state++;
	running_animal_hurt_enemies(object);
}

/* Hurts the enemies the thrown animal touches. */
void running_animal_hurt_enemies(struct object *object)
{
	check_hits_with_enemies(object);
}

/* Lands from the throw back in its own look, and is knocked away. */
void running_animal_land(struct object *object)
{
	object->kind = object->running_animal.look >> 8;
	object->animation = ANIMATION_RESTART;
	object->state = RUNNING_ANIMAL_HIT_STEPS;
	object->y += 2;
	object->animation_flags = ANIMATION_DRAW_NOW;
}
