/**
 *    Name:        objects/woman_in_apron.c
 *    Description: the kind 87 character of stage 1 and its device
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Sets up the device. */
void woman_in_apron_device_start(struct object *object)
{
	vector_object_setup(object, woman_in_apron_device_setup);
	object->attributes = 0u;
	object->state++;
}

/* Checks every 16 frames whether a player hit the device, and then calls its keeper over. */
void woman_in_apron_device_wait_hit(struct object *object)
{
	struct object *keeper = NULL;

	if ((ram.frame_count & 0xFu) != 0u || (object->flags & OBJECT_WAS_HIT) == 0u)
	{
		woman_in_apron_device_idle();
		return;
	}
	keeper = OBJECT(object->woman_in_apron_device.keeper);
	keeper->state = WOMAN_IN_APRON_RUN_TO_DEVICE;
	object->state++;
	woman_in_apron_device_idle();
}

/* Does nothing. */
void woman_in_apron_device_idle(void)
{
}

/* Worked by its keeper: the device strikes with a sound, harder every other time. */
void woman_in_apron_device_strike(struct object *object)
{
	vector_set_hit_box(object, woman_in_apron_device_strike_box);
	if (--object->woman_in_apron_device.strike_frames & 1u)
		object->attack = HIT_FLING;
	vector_queue_sound(SOUND_DOOR_OPENS);
	object->animation = ANIMATION_RESTART | 7u;
	object->state++;
}

/* When the strike's animation ends, takes its standing hit box back. */
void woman_in_apron_device_strike_end(struct object *object)
{
	if ((object->animation_flags & ANIMATION_ENDED) == 0u)
		return;
	vector_set_hit_box(object, woman_in_apron_body_box);
	object->timer = 0x20u;
	object->state++;
}

/* After 32 frames, starts its reset animation. */
void woman_in_apron_device_reset(struct object *object)
{
	if (--object->timer == 0u)
	{
		object->animation = ANIMATION_RESTART | 8u;
		object->state++;
	}
}

/* When the reset ends, waits 64 frames. */
void woman_in_apron_device_reset_end(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
	{
		object->timer = 0x40u;
		object->state++;
	}
}

/* After its rest, waits for the next hit. */
void woman_in_apron_device_rest(struct object *object)
{
	if (--object->timer == 0u)
		object->state = WOMAN_IN_APRON_DEVICE_WAIT_HIT;
}

/* Sets up the woman in an apron with her device, walking in from the right edge. */
void woman_in_apron_start(struct object *object)
{
	uint32_t slot_found = 0;
	struct object *child = NULL;

	vector_object_setup(object, woman_in_apron_setup);
	object->flags = OBJECT_SHOWN;
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_2;
	object->woman_in_apron.home_x = object->x + ram.camera_x - 0x30u;
	vector_spawn_child(object, &child, &slot_found, woman_in_apron_child);
	object->woman_in_apron.device = ADDRESS(child);
	object->x = 0x18Eu;
	object->y -= 6;
	object->x_speed = -0x100;
	object->timer = 0x40u;
	object->state++;
	face_movement(object);
}

/* After 64 frames stops. */
void woman_in_apron_stop(struct object *object)
{
	if (--object->timer == 0u)
	{
		object->timer = 0x20u;
		object->x_speed = 0;
		object->animation = ANIMATION_RESTART;
		object->state++;
	}
}

/* After a random wait, walks a random way, or back towards its home. */
void woman_in_apron_wander(struct object *object)
{
	uint16_t world_x = 0;

	if (--object->timer != 0u)
		return;
	object->timer = (ram.random_number & 0x3Fu) + 0x10u;
	if (object->blocked == 0u)
	{
		object->x_speed = -0x100;
		if ((ram.random_number & 0x80u) == 0u)
			object->x_speed = -object->x_speed;
	}
	else
	{
		world_x = object->x + ram.camera_x;
		if (object->woman_in_apron.home_x <= world_x)
			object->x_speed = -0x100;
		else
			object->x_speed = 0x100;
	}
	object->animation = ANIMATION_RESTART | 1u;
	object->state--;
	face_movement(object);
}

/* Runs to its device. */
void woman_in_apron_run_to_device(struct object *object)
{
	struct object *device = NULL;

	object->x_speed = 0x400;
	device = OBJECT(object->woman_in_apron.device);
	if (device->x <= object->x)
	{
		object->x_speed = -object->x_speed;
		object->blocked++;
	}
	object->animation = ANIMATION_RESTART | 1u;
	object->state++;
	face_movement(object);
}

/* At the device, steps behind it and works it. */
void woman_in_apron_reach_device(struct object *object)
{
	struct object *device = NULL;
	uint16_t x_distance = 0;
	int16_t x_difference = 0;

	device = OBJECT(object->woman_in_apron.device);
	x_difference = object->x - device->x;
	x_distance = x_difference < 0 ? -x_difference : x_difference;
	if (x_distance < 4u)
	{
		object->x_speed = 0;
		object->y_speed = -0x100;
		object->timer = 8u;
		device = OBJECT(object->woman_in_apron.device);
		device->state = WOMAN_IN_APRON_DEVICE_STRIKE;
		object->animation = ANIMATION_RESTART | 1u;
		object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_1;
		object->state++;
	}
}

/* Stands behind the device for 32 frames. */
void woman_in_apron_behind_device(struct object *object)
{
	if (--object->timer == 0u)
	{
		object->y_speed = 0;
		object->timer = 0x20u;
		object->animation = ANIMATION_RESTART;
		object->state++;
	}
}

/* Steps back out from behind the device. */
void woman_in_apron_come_back(struct object *object)
{
	if (--object->timer == 0u)
	{
		object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_2;
		object->x_speed = 0;
		object->y_speed = 0x100;
		object->timer = 8u;
		object->animation = ANIMATION_RESTART | 1u;
		object->state++;
	}
}

/* Back in front of the device: wanders again. */
void woman_in_apron_back(struct object *object)
{
	if (--object->timer == 0u)
	{
		object->y_speed = 0;
		object->state = WOMAN_IN_APRON_STOP;
		object->timer = 1u;
	}
}
