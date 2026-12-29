/**
 *    Name:        objects/woman_in_apron.c
 *    Description: the kind 87 character of stage 1 and its device
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Sets up the device. */
uint16_t woman_in_apron_device_start(struct object *object)
{
	uint16_t setup = 0;
	uint8_t state = 0;

	setup = woman_in_apron_device_setup_ADDRESS;
	vector_object_setup(object, setup);
	object->attributes = 0u;
	state = object->state;
	object->state = state + 1u;
	return setup;
}

/* Checks every 16 frames whether a player hit the device, and then calls its keeper over. */
uint16_t woman_in_apron_device_wait_hit(struct object *object, uint16_t states)
{
	struct object *keeper = NULL;
	uint8_t state = 0;
	struct object *keeper_2 = NULL;

	if ((ram.frame_count & 0xFu) != 0u || (object->flags & 0x20u) == 0u)
	{
		woman_in_apron_device_idle();
		return states;
	}
	keeper_2 = OBJECT(object->woman_in_apron_device.keeper);
	keeper = keeper_2;
	keeper->state = 3u;
	state = object->state;
	object->state = state + 1u;
	woman_in_apron_device_idle();
	return ADDRESS(keeper);
}

/* Does nothing. */
void woman_in_apron_device_idle(void)
{
}

/* Worked by its keeper: strikes (sound 6000), harder every other time. */
void woman_in_apron_device_strike(struct object *object)
{
	uint16_t command = 0;
	uint8_t strike_frames = 0, strike_frames_2 = 0, state = 0;

	leftover_y = woman_in_apron_device_strike_box_ADDRESS;
	vector_set_hit_box(object);
	strike_frames = object->woman_in_apron_device.strike_frames;
	object->woman_in_apron_device.strike_frames = strike_frames - 1u;
	strike_frames_2 = object->woman_in_apron_device.strike_frames;
	if (strike_frames_2 & 1u)
		object->attack = 8u;
	command = 0x6000u;
	vector_queue_sound(command);
	object->animation = 0x87u;
	state = object->state;
	object->state = state + 1u;
}

/* When the strike's animation ends, takes its standing hit box back. */
void woman_in_apron_device_strike_end(struct object *object)
{
	uint8_t animation_flags = 0, state = 0;

	animation_flags = object->animation_flags;
	if ((animation_flags & 1u) == 0u)
		return;
	leftover_y = woman_in_apron_body_box_ADDRESS;
	vector_set_hit_box(object);
	object->timer = 0x20u;
	state = object->state;
	object->state = state + 1u;
}

/* After 32 frames, starts its reset animation. */
void woman_in_apron_device_reset(struct object *object)
{
	uint8_t timer = 0, state = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->animation = 0x88u;
		state = object->state;
		object->state = state + 1u;
	}
}

/* When the reset ends, waits 64 frames. */
void woman_in_apron_device_reset_end(struct object *object)
{
	uint8_t animation_flags = 0, state = 0;

	animation_flags = object->animation_flags;
	if (animation_flags & 1u)
	{
		object->timer = 0x40u;
		state = object->state;
		object->state = state + 1u;
	}
}

/* After its rest, waits for the next hit. */
void woman_in_apron_device_rest(struct object *object)
{
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
		object->state = 1u;
}

/* Sets up the kind 87 character with its device, walking in from the right edge. */
uint16_t woman_in_apron_start(struct object *object)
{
	uint32_t carry = 0;
	uint16_t ignored16 = 0, ignored16_2 = 0, setup = 0;
	struct object *device = NULL;
	uint8_t attributes = 0, state = 0;
	uint16_t screen_x = 0, world_x = 0, home_place = 0, old_y = 0, new_y = 0;

	setup = woman_in_apron_setup_ADDRESS;
	vector_object_setup(object, setup);
	object->flags = 0x80u;
	attributes = object->attributes;
	object->attributes = (attributes & 0xCFu) | 0x20u;
	screen_x = object->x;
	world_x = screen_x + ram.camera_x;
	home_place = world_x - 0x30u;
	object->woman_in_apron.home_x = home_place;
	leftover_y = woman_in_apron_child_ADDRESS;
	vector_spawn_child(object, &ignored16, &device, &ignored16_2, &carry);
	object->woman_in_apron.device = ADDRESS(device);
	object->x = 0x18Eu;
	old_y = object->y;
	new_y = old_y - 6u;
	object->y = new_y;
	object->x_speed = -0x100;
	object->timer = 0x40u;
	state = object->state;
	object->state = state + 1u;
	face_movement(object);
	return ADDRESS(device);
}

/* After 64 frames stops. */
void woman_in_apron_stop(struct object *object)
{
	uint8_t timer = 0, state = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->timer = 0x20u;
		object->x_speed = 0;
		object->animation = 0x80u;
		state = object->state;
		object->state = state + 1u;
	}
}

/* After a random wait, walks a random way, or back towards its home. */
void woman_in_apron_wander(struct object *object)
{
	uint8_t timer = 0, blocked = 0, state = 0;
	uint16_t x_speed = 0, screen_x = 0, world_x = 0, home_x = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
		return;
	object->timer = (ram.random_number & 0x3Fu) + 0x10u;
	blocked = object->blocked;
	if (blocked == 0u)
	{
		object->x_speed = -0x100;
		if ((int8_t)ram.random_number >= 0)
		{
			x_speed = object->x_speed;
			object->x_speed = 0u - x_speed;
		}
	}
	else
	{
		screen_x = object->x;
		world_x = screen_x + ram.camera_x;
		home_x = object->woman_in_apron.home_x;
		if (home_x <= world_x)
			object->x_speed = -0x100;
		else
			object->x_speed = 0x100;
	}
	object->animation = 0x81u;
	state = object->state;
	object->state = state - 1u;
	face_movement(object);
}

/* Runs to its device. */
uint16_t woman_in_apron_run_to_device(struct object *object)
{
	struct object *device = NULL;
	uint8_t blocked = 0, state = 0;
	uint16_t own_x = 0, device_x = 0, x_speed = 0;
	struct object *device_2 = NULL;

	object->x_speed = 0x400;
	device_2 = OBJECT(object->woman_in_apron.device);
	device = device_2;
	own_x = object->x;
	device_x = device->x;
	if (device_x <= own_x)
	{
		x_speed = object->x_speed;
		object->x_speed = 0u - x_speed;
		blocked = object->blocked;
		object->blocked = blocked + 1u;
	}
	object->animation = 0x81u;
	state = object->state;
	object->state = state + 1u;
	face_movement(object);
	return ADDRESS(device);
}

/* At the device, steps behind it and works it. */
uint16_t woman_in_apron_reach_device(struct object *object)
{
	struct object *device = NULL;
	uint8_t attributes = 0, state = 0;
	uint16_t own_x = 0, device_x = 0, x_difference = 0, signed_x_difference = 0, x_distance = 0;
	struct object *device_2 = NULL, *device_3 = NULL;

	device_2 = OBJECT(object->woman_in_apron.device);
	device = device_2;
	own_x = object->x;
	device_x = device->x;
	x_difference = own_x - device_x;
	signed_x_difference = x_difference;
	x_distance = signed_x_difference >> 15 ? 0u - signed_x_difference : signed_x_difference;
	if (x_distance < 4u)
	{
		object->x_speed = 0;
		object->y_speed = -0x100;
		object->timer = 8u;
		device_3 = OBJECT(object->woman_in_apron.device);
		device = device_3;
		device->state = 3u;
		object->animation = 0x81u;
		attributes = object->attributes;
		object->attributes = (attributes & 0xCFu) | 0x10u;
		state = object->state;
		object->state = state + 1u;
	}
	return ADDRESS(device);
}

/* Stands behind the device for 32 frames. */
void woman_in_apron_behind_device(struct object *object)
{
	uint8_t timer = 0, state = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->y_speed = 0;
		object->timer = 0x20u;
		object->animation = 0x80u;
		state = object->state;
		object->state = state + 1u;
	}
}

/* Steps back out from behind the device. */
void woman_in_apron_come_back(struct object *object)
{
	uint8_t timer = 0, attributes = 0, state = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		attributes = object->attributes;
		object->attributes = (attributes & 0xCFu) | 0x20u;
		object->x_speed = 0;
		object->y_speed = 0x100;
		object->timer = 8u;
		object->animation = 0x81u;
		state = object->state;
		object->state = state + 1u;
	}
}

/* Back in front of the device: wanders again. */
void woman_in_apron_back(struct object *object)
{
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->y_speed = 0;
		object->state = 1u;
		object->timer = 1u;
	}
}
