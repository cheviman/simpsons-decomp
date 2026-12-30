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

/* Runs an animal that runs across the stage, which a player can pick up and throw. */
void running_animal_update(struct object *object, uint8_t state)
{
	switch (state & 0x7F)
	{
	case RUNNING_ANIMAL_START:
		running_animal_start(object);
		break;
	case RUNNING_ANIMAL_RUN:
		running_animal_run(object);
		break;
	case RUNNING_ANIMAL_STOP:
		running_animal_stop(object);
		break;
	case RUNNING_ANIMAL_PICKED_UP:
		running_animal_picked_up(object);
		break;
	case RUNNING_ANIMAL_THROWN:
		running_animal_thrown(object);
		break;
	case RUNNING_ANIMAL_HURT_ENEMIES:
		running_animal_hurt_enemies(object);
		break;
	case RUNNING_ANIMAL_LAND:
		running_animal_land(object);
		break;
	case RUNNING_ANIMAL_IDLE:
		running_animal_idle();
		break;
	case RUNNING_ANIMAL_HIT_STEPS & 0x7F:
	case RUNNING_ANIMAL_HIT_STEPS_2 & 0x7F:
		running_animal_hit_steps(object);
		break;
	}
	if (!(object->state & 0x80))
	{
		face_movement(object);
		throwable_follow_floor(object);
	}
	remove_off_screen(object, false);
}

/* Runs the animal's knock-away by its substep. */
void running_animal_hit_steps(struct object *object)
{
	switch (object->action_step & 0x7F)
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
	object->animation = object->running_animal.look + 1;
	object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
	object->y_speed = -PIXELS(3);
	object->z_speed = PIXELS(1) / 2;
	object->zoom_x = NORMAL_SIZE;
	object->zoom_y = NORMAL_SIZE;
	object->action_step++;
	running_animal_knocked_away(object);
}

/* Flies away shrinking until there is no floor ahead, then drops. */
void running_animal_knocked_away(struct object *object)
{
	object->flags = OBJECT_SHOWN | OBJECT_ZOOMED | OBJECT_IN_AIR;
	uint8_t smaller_zoom = object->zoom_x - 1;
	if (smaller_zoom >= NORMAL_SIZE / 2)
	{
		object->zoom_x = smaller_zoom;
		object->zoom_y = smaller_zoom;
	}
	if (!(floor_ahead_y(object) & 0x80))
		return;
	uint8_t floor_value = floor_at_offset(object, 0);
	LOW_BYTE(object->floor_z) = (floor_value & 0xF) << 3;
	object->y_speed = 0;
	object->z_speed = -PIXELS(1) / 2;
	object->action_step++;
}

/* Grows back and, on landing at full size, runs off again. */
void running_animal_knocked_back(struct object *object)
{
	object->flags = OBJECT_SHOWN | OBJECT_ZOOMED | OBJECT_IN_AIR;
	uint8_t bigger_zoom = object->zoom_x + 1;
	if (bigger_zoom <= NORMAL_SIZE)
	{
		object->zoom_x = bigger_zoom;
		object->zoom_y = bigger_zoom;
	}
	object->z_speed -= PIXELS(1) / 16;
	if (!land_if_falling(object) || object->zoom_x < NORMAL_SIZE)
	{
		running_animal_gone();
		return;
	}
	object->kind = object->running_animal.look >> 8;
	object->animation = ANIMATION_RESTART;
	object->x_speed = PIXELS(2);
	if (object->x < 224)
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
	start_object_from_setup(object, running_animal_setup);
	const struct running_animal *running_animal = &running_animals[object->parameter];
	object->kind = running_animal->kind;
	object->running_animal.look = (object->kind << 8) | running_animal->animation;
	object->attributes = running_animal->attributes;
	object->running_animal.quiet = running_animal->quiet;
	object->running_animal.stop_frames = running_animal_timings[object->parameter].wait;
	object->running_animal.fast = running_animal_timings[object->parameter].fast;
	object->flags = OBJECT_SHOWN;
	object->carried = false;
	object->timer = 64;
	object->running_animal.stops_left = 2;
	object->x_speed = PIXELS(1);
	if (object->x >= 224)
		object->x_speed = -object->x_speed;
	object->running_animal.run_speed = object->x_speed;
	object->state++;
}

/* Runs for 64 frames, then stops for its stop time. */
void running_animal_run(struct object *object)
{
	if (--object->timer == 0)
	{
		object->timer = object->running_animal.stop_frames;
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
		object->attack = 0xFF;
		object->x_speed = 0;
		object->animation = ANIMATION_RESTART | 1;
		object->state++;
	}
}

/* After its stop, runs again; after its second run it runs off for good. */
void running_animal_stop(struct object *object)
{
	if (object->carried || --object->timer != 0)
	{
		running_animal_idle();
		return;
	}
	object->flags = OBJECT_SHOWN;
	object->timer = 64;
	object->attack = HIT_NONE;
	object->kind = object->running_animal.look >> 8;
	object->animation = ANIMATION_RESTART;
	object->x_speed = object->running_animal.run_speed;
	if (--object->running_animal.stops_left != 0)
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
	object->carried = true;
	object->flags = OBJECT_SHOWN;
	object->kind = KIND_HIT_SPARKS;
	object->animation = object->running_animal.look;
	object->state--;
}

/* Thrown: yelps unless quiet, at half speed unless fast, with its hit box, hurting enemies. */
void running_animal_thrown(struct object *object)
{
	if (!object->running_animal.quiet)
		queue_sound(SOUND_ANIMAL_THROWN);
	if (!object->running_animal.fast)
		object->x_speed = object->x_speed >> 1;
	object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
	object->carried = false;
	object->animation = object->running_animal.look + 1;
	set_hit_box(object, running_animal_thrown_box);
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
