/**
 *    Name:        objects/krustyland_bear.c
 *    Description: Krustyland's bear and its kind B2 companions
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Sets up the bear. */
void krustyland_bear_start(struct object *object)
{
	vector_object_setup(object, krustyland_bear_setup);
	object->attributes = OBJECT_OWN_COLOUR | OBJECT_PRIORITY_2 | 0xDu;
	object->state++;
}

/* Waits for the camera to reach 1,056. */
void krustyland_bear_wait_camera(struct object *object)
{
	if (ram.camera_x >= 0x420u)
	{
		object->timer = 0x20u;
		object->state++;
	}
}

/* After 32 frames wakes with its sound. */
void krustyland_bear_wake(struct object *object)
{
	if (--object->timer != 0u)
		return;
	vector_queue_sound(SOUND_BEAR_ROARS);
	object->animation = ANIMATION_RESTART | 1u;
	object->timer = 0x40u;
	object->state++;
}

/* After 64 frames starts off up the screen with its sound (its companion leaps off now). */
void krustyland_bear_start_off(struct object *object)
{
	if (--object->timer != 0u)
		return;
	vector_queue_sound(SOUND_BEAR_STARTS_OFF);
	object->y_speed = -0x100;
	object->timer = 0x20u;
	object->animation = ANIMATION_RESTART;
	object->attributes = OBJECT_OWN_COLOUR | OBJECT_PRIORITY_1 | 0xDu;
	object->state++;
}

/* After 32 frames rides across the stage. */
void krustyland_bear_ride(struct object *object)
{
	if (--object->timer == 0u)
	{
		object->x_speed = 0x200;
		object->y_speed = 0;
		object->z = 0;
		object->animation = ANIMATION_RESTART | 0xDu;
		object->shadow_player = 1u;
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_IN_AIR;
		object->state++;
	}
}

/* Does nothing while it rides. */
void krustyland_bear_idle(void)
{
}

/* Sets up the caged gorilla. */
void caged_gorilla_start(struct object *object)
{
	vector_object_setup(object, caged_gorilla_setup);
	object->attributes = OBJECT_PRIORITY_1;
	object->caged_gorilla.idle_frames = 0x10u;
	object->state++;
}

/* Calls out once on screen and switches between its two idle animations, until hit. */
void caged_gorilla_idle(struct object *object)
{
	if (object->caged_gorilla.idle_frames != 0u)
	{
		if (object->x < 0x130u)
		{
			if (object->y < 0x120u)
			{
				object->caged_gorilla.idle_frames = 0u;
				vector_queue_sound(SOUND_BOSS_IDLE);
			}
		}
	}
	if ((object->flags & OBJECT_WAS_HIT) != 0u)
	{
		object->animation = ANIMATION_RESTART | 5u;
		object->caged_gorilla.idle_frames = 0u;
		object->state++;
		return;
	}
	if (object->caged_gorilla.idle_frames == 0u)
	{
		if ((--object->timer & 0x7Fu) == 0u)
		{
			object->caged_gorilla.idle_number++;
			object->animation = caged_gorilla_idle_animations[object->caged_gorilla.idle_number & 1u];
		}
	}
}

/* Hit: takes its hit hit box. */
void caged_gorilla_hit(struct object *object)
{
	vector_set_hit_box(object, caged_gorilla_hit_box);
	object->state++;
}

/* Takes its standing hit box back and waits 128 frames. */
void caged_gorilla_hit_wait(struct object *object)
{
	vector_set_hit_box(object, caged_gorilla_body_box);
	object->timer = 0x80u;
	object->state++;
}

/* Calls out again and gets up. */
void caged_gorilla_recover(struct object *object)
{
	if (--object->timer != 0u)
		return;
	vector_queue_sound(SOUND_BOSS_IDLE);
	object->animation = ANIMATION_RESTART | 1u;
	object->timer = 0x60u;
	object->state++;
}

/* After 96 frames goes back to idling. */
void caged_gorilla_recover_end(struct object *object)
{
	if (--object->timer == 0u)
	{
		object->state = CAGED_GORILLA_IDLE;
		object->timer = 1u;
		object->caged_gorilla.idle_number = 1u;
	}
}
