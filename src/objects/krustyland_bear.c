/**
 *    Name:        objects/krustyland_bear.c
 *    Description: Krustyland's bear and its kind B2 companions
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Sets up the bear. */
uint16_t krustyland_bear_start(struct object *object)
{
	uint16_t setup = 0;

	setup = krustyland_bear_setup_ADDRESS;
	vector_object_setup(object, setup);
	object->attributes = 0xADu;
	object->state++;
	return setup;
}

/* Waits for the camera to reach 0420. */
void krustyland_bear_wait_camera(struct object *object)
{
	uint16_t camera_position = 0;

	camera_position = ram.camera_x;
	if (camera_position >= 0x420u)
	{
		object->timer = 0x20u;
		object->state++;
	}
}

/* After 32 frames wakes with sound 7400. */
void krustyland_bear_wake(struct object *object)
{
	uint16_t command = 0;
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
		return;
	command = 0x7400u;
	vector_queue_sound(command);
	object->animation = 0x81u;
	object->timer = 0x40u;
	object->state++;
}

/* After 64 frames starts off up the screen with sound 7300 (its kind B2 companion leaps off now). */
void krustyland_bear_start_off(struct object *object)
{
	uint16_t command = 0;
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
		return;
	command = 0x7300u;
	vector_queue_sound(command);
	object->y_speed = -0x100;
	object->timer = 0x20u;
	object->animation = 0x80u;
	object->attributes = 0x9Du;
	object->state++;
}

/* After 32 frames rides across the stage. */
void krustyland_bear_ride(struct object *object)
{
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->x_speed = 0x200;
		object->y_speed = 0;
		object->z = 0u;
		object->animation = 0x8Du;
		object->shadow_player = 1u;
		object->flags = 0xC8u;
		object->state++;
	}
}

/* Does nothing while it rides. */
void krustyland_bear_idle(void)
{
}

/* Sets up the kind B2 object. */
uint16_t caged_gorilla_start(struct object *object)
{
	uint16_t setup = 0;

	setup = caged_gorilla_setup_ADDRESS;
	vector_object_setup(object, setup);
	object->attributes = 0x10u;
	object->caged_gorilla.idle_frames = 0x10u;
	object->state++;
	return setup;
}

/* Calls out (sound 6800) once on screen, switches between its two idle animations, until hit. */
uint16_t caged_gorilla_idle(struct object *object, uint16_t states)
{
	uint16_t command = 0;
	uint16_t screen_x = 0, own_y = 0;

	if (object->caged_gorilla.idle_frames != 0u)
	{
		screen_x = object->x;
		if (screen_x < 0x130u)
		{
			own_y = object->y;
			if (own_y < 0x120u)
			{
				object->caged_gorilla.idle_frames = 0u;
				command = 0x6800u;
				vector_queue_sound(command);
			}
		}
	}
	if ((object->flags & 0x20u) != 0u)
	{
		object->animation = 0x85u;
		object->caged_gorilla.idle_frames = 0u;
		object->state++;
		return states;
	}
	if (object->caged_gorilla.idle_frames == 0u)
	{
		object->timer--;
		if ((object->timer & 0x7Fu) == 0u)
		{
			states = caged_gorilla_idle_animations_ADDRESS;
			object->caged_gorilla.idle_number++;
			object->animation = caged_gorilla_idle_animations[object->caged_gorilla.idle_number & 1u];
		}
	}
	return states;
}

/* Hit: takes its hit hit box. */
void caged_gorilla_hit(struct object *object)
{
	leftover_y = caged_gorilla_hit_box_ADDRESS;
	vector_set_hit_box(object);
	object->state++;
}

/* Takes its standing hit box back and waits 128 frames. */
void caged_gorilla_hit_wait(struct object *object)
{
	leftover_y = caged_gorilla_body_box_ADDRESS;
	vector_set_hit_box(object);
	object->timer = 0x80u;
	object->state++;
}

/* Calls out again (sound 6800) and gets up. */
void caged_gorilla_recover(struct object *object)
{
	uint16_t command = 0;
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
		return;
	command = 0x6800u;
	vector_queue_sound(command);
	object->animation = 0x81u;
	object->timer = 0x60u;
	object->state++;
}

/* After 96 frames goes back to idling. */
void caged_gorilla_recover_end(struct object *object)
{
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->state = 1u;
		object->timer = 1u;
		object->caged_gorilla.idle_number = 1u;
	}
}
