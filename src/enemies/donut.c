/**
 *    Name:        enemies/donut.c
 *    Description: stage 6's walking donut (type FD), its actions 3A and 3B and what it throws
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Sets the donut up with its behaviour donut_behaviour, turned to its player: with state bit 7 it stays
   hidden for its way in, otherwise it fights at once. */
void donut_setup(struct object *object)
{
	uint16_t setup = 0;
	struct object *nearest_player = NULL;
	uint8_t parameter = 0, state = 0;

	setup = donut_object_setup_ADDRESS;
	vector_object_setup(object, setup);
	nearest_player = vector_choose_nearest_player(object);
	vector_measure_target(object, nearest_player);
	object->donut.vanishes = 1u;
	object->behaviour = 0x7DB6u;
	object->retarget_time = 0x10u;
	parameter = object->parameter;
	if ((int8_t)parameter >= 0)
	{
		object->parameter = 0u;
		object->state = 2u;
		return;
	}
	object->flags = 4u;
	state = object->state;
	object->state = state + 1u;
}

/* The donut's way in, by field 29 (kind_b7_entrances gives where it starts). */
void donut_come_in(struct object *object)
{
	uint8_t action_step = 0;

	action_step = object->action_step;
	switch ((int8_t)(uint8_t)((uint32_t)action_step << 1))
	{
	case 0:
		donut_choose_entrance(object);
		return;
	case 2:
		donut_fall_in_start(object);
		return;
	case 4:
		donut_fly_across(object);
		return;
	case 6:
		donut_fly_into_distance(object);
		return;
	case 8:
		donut_drop_down(object);
		return;
	case 10:
		donut_drop_slow(object);
		return;
	case 12:
		donut_land(object);
		return;
	case 14:
		donut_walk_in(object);
		return;
	case 16:
		donut_walk_in_end(object);
		return;
	}
}

/* Takes the donut's wait and the step its way in starts at from kind_b7_entrances. */
void donut_choose_entrance(struct object *object)
{
	uint8_t parameter = 0;
	uint16_t wait = 0;

	parameter = object->parameter;
	wait = (((uint32_t)kind_b7_entrances[(int8_t)((uint32_t)parameter << 1) / 2].wait << 8u) | kind_b7_entrances[(int8_t)((uint32_t)parameter << 1) / 2].step);
	object->timer = wait >> 8;
	object->action_step = wait;
	object->parameter = 0u;
}

/* Places the donut, big (zoom 6060), at x 00E0 for its way in. */
void donut_fall_in_start(struct object *object)
{
	uint8_t action_step = 0;

	object->x = 0xE0u;
	object->animation = 0x92u;
	object->zoom_x = 0x60u;
	object->zoom_y = 0x60u;
	action_step = object->action_step;
	object->action_step = action_step + 1u;
}

/* Counts its wait down, then sends the donut flying across with a sound. */
void donut_fly_across(struct object *object)
{
	uint16_t command = 0;
	uint8_t timer = 0, action_step = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
		return;
	object->attributes = 0x10u;
	object->flags = 0x90u;
	object->x_speed = 0x400;
	object->timer = 0x30u;
	command = 0x2600u;
	vector_queue_sound(command);
	action_step = object->action_step;
	object->action_step = action_step + 1u;
}

/* Shrinks the donut as it rises away, then puts it high over the middle of the screen. */
void donut_fly_into_distance(struct object *object)
{
	uint16_t zoom_x = 0;
	uint8_t timer = 0, action_step = 0;
	uint16_t z_speed = 0, zoom_x_2 = 0;

	z_speed = object->z_speed;
	object->z_speed = z_speed + 0x20u;
	zoom_x_2 = (((uint32_t)object->zoom_x << 8u) | object->zoom_y);
	zoom_x = zoom_x_2 - 0x101u;
	if (zoom_x >= 0x1010u)
	{
		object->zoom_x = (uint8_t)(zoom_x >> 8u);
		object->zoom_y = (uint8_t)zoom_x;
	}
	object->flags = 0x90u;
	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->x = 0x180u;
		object->y = 0xA0u;
		object->z = 0xC0u;
		object->x_speed = 0;
		object->z_speed = 0;
		object->timer = 1u;
		action_step = object->action_step;
		object->action_step = action_step + 1u;
	}
}

/* Drops the donut down fast toward the middle of the screen. */
void donut_drop_down(struct object *object)
{
	uint8_t timer = 0, action_step = 0;
	uint16_t donut_x = 0, x_speed = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
		return;
	object->flags = 0x88u;
	object->floor_z = 0u;
	object->animation = 0x84u;
	object->z_speed = -0x600;
	object->x_speed = 0x180;
	donut_x = object->x;
	if (donut_x >= 0xE0u)
	{
		x_speed = object->x_speed;
		object->x_speed = 0u - x_speed;
	}
	object->timer = 0x40u;
	action_step = object->action_step;
	object->action_step = action_step + 1u;
	face_movement(object);
}

/* Slows the donut's drop, then plays its landing animation. */
void donut_drop_slow(struct object *object)
{
	uint8_t timer = 0, action_step = 0;
	uint16_t z_speed = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
	{
		z_speed = object->z_speed;
		object->z_speed = z_speed + 0x20u;
		return;
	}
	object->animation = 0x91u;
	action_step = object->action_step;
	object->action_step = action_step + 1u;
}

/* Pulls the donut down until it lands, then lets it fight. */
void donut_land(struct object *object)
{
	uint32_t landed = 0;
	uint16_t ignored16 = 0;

	vector_apply_gravity(object, &ignored16, &landed);
	if (landed)
	{
		object->flags = 0xC0u;
		object->state = 2u;
	}
}

/* Counts its wait down, then walks the donut in from the right for 64 frames. */
void donut_walk_in(struct object *object)
{
	uint8_t timer = 0, action_step = 0;
	uint16_t donut_x = 0, x_speed = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
	{
		face_movement(object);
		return;
	}
	object->x = 0x180u;
	object->flags = 0xC0u;
	object->animation = 0x81u;
	object->x_speed = 0x180;
	donut_x = object->x;
	if (donut_x >= 0xE0u)
	{
		x_speed = object->x_speed;
		object->x_speed = 0u - x_speed;
	}
	object->timer = 0x40u;
	action_step = object->action_step;
	object->action_step = action_step + 1u;
	face_movement(object);
}

/* Counts the walk down and lets the donut fight. */
void donut_walk_in_end(struct object *object)
{
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
		object->state = 2u;
}

/* Starts the donut's roll, turned to its player. */
void donut_roll_start(struct object *object)
{
	uint8_t action_step = 0;

	object->animation = 0x93u;
	action_step = object->action_step;
	object->action_step = action_step + 1u;
	face_target(object);
}

/* When the wind-up ends, rolls the donut fast with its attacking hit box for 32 frames. */
void donut_roll_go(struct object *object)
{
	uint8_t animation_flags = 0, attributes = 0, action_step = 0;
	uint16_t x_speed = 0;

	animation_flags = object->animation_flags;
	if ((animation_flags & 1u) == 0u)
		return;
	object->animation = 0x94u;
	object->x_speed = 0x300;
	attributes = object->attributes;
	if ((attributes & 0x40u) != 0u)
	{
		x_speed = object->x_speed;
		object->x_speed = 0u - x_speed;
	}
	object->timer = 0x20u;
	action_step = object->action_step;
	object->action_step = action_step + 1u;
	leftover_y = donut_roll_go_box_ADDRESS;
	vector_set_hit_box(object);
}

/* Counts the roll down, then stops the donut with its plain hit box and ends the action. */
void donut_roll_end(struct object *object)
{
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
		return;
	object->x_speed = 0;
	leftover_y = donut_body_box_ADDRESS;
	vector_set_hit_box(object);
	object->state = 2u;
	object->timer = 0u;
}

/* Starts the donut's throw, turned to its player. */
void donut_throw_start(struct object *object)
{
	uint8_t action_step = 0;

	object->animation = 0x90u;
	action_step = object->action_step;
	object->action_step = action_step + 1u;
	face_target(object);
}

/* On the marked frame, puts in the small donut (5280 type DE). */
uint16_t donut_throw_release(struct object *object, uint16_t steps)
{
	uint32_t slot_found = 0;
	uint16_t ignored16 = 0, ignored16_2 = 0;
	struct object *small_donut = NULL;
	uint8_t animation_flags = 0, action_step = 0;

	animation_flags = object->animation_flags;
	if ((animation_flags & 2u) == 0u)
	{
		donut_throw_end(object);
		return steps;
	}
	action_step = object->action_step;
	object->action_step = action_step + 1u;
	leftover_y = donut_throw_release_child_ADDRESS;
	vector_spawn_child(object, &ignored16, &small_donut, &ignored16_2, &slot_found);
	return ADDRESS(small_donut);
}

/* Ends the action when the throw ends. */
void donut_throw_end(struct object *object)
{
	uint8_t animation_flags = 0;

	animation_flags = object->animation_flags;
	if ((animation_flags & 1u) == 0u)
		return;
	object->state = 2u;
	object->timer = 0u;
}

/* Sets the thrown small donut up flying fast the way it faces, with a sound. */
uint16_t donut_shot_setup(struct object *object)
{
	uint16_t command = 0, setup = 0;
	uint8_t attributes = 0, state = 0;
	uint16_t x_speed = 0;

	setup = donut_shot_object_setup_ADDRESS;
	vector_object_setup(object, setup);
	object->flags = 0xC8u;
	object->x_speed = 0x400;
	attributes = object->attributes;
	if ((attributes & 0x40u) != 0u)
	{
		x_speed = object->x_speed;
		object->x_speed = 0u - x_speed;
	}
	command = 0x2600u;
	vector_queue_sound(command);
	state = object->state;
	object->state = state + 1u;
	donut_shot_fly();
	return setup;
}

/* The thrown donut's flight: nothing to do, it moves by its speed. */
void donut_shot_fly(void)
{
}
