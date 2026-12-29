/**
 *    Name:        objects/fireman_goon.c
 *    Description: stage 1's kind 90 enemy that throws, and what it throws
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Sets up the hidden kind 90 enemy, out of play: its x and facing, its wait and its throws by its
   spawn's state. */
void fireman_goon_setup(struct object *object)
{
	uint8_t attributes = 0, start_x_high = 0, start_x_low = 0;
	uint16_t fireman_goon_start = 0, setup = 0;
	uint16_t old_y = 0, new_y = 0, entry_x = 0, wait = 0;

	setup = fireman_goon_object_setup_ADDRESS;
	vector_object_setup(object, setup);
	old_y = object->y;
	new_y = old_y + 2u;
	object->y = new_y;
	object->floor_z = 0u;
	object->attributes = (object->attributes & 0xCFu) | 0x20u;
	object->entrance_pending = 0xFFu;
	object->flags = 4u;
	object->enemy_class = -1;
	object->fireman_goon.vanishes = 1u;
	object->behaviour = 0x7BEFu;
	object->retarget_time = 0x10u;
	fireman_goon_start = fireman_goon_starts_ADDRESS + (int8_t)(((uint32_t)object->parameter << 1) << 1);
	entry_x = FIREMAN_GOON_START(fireman_goon_start)->x;
	start_x_low = (uint8_t)entry_x;
	start_x_high = (uint8_t)(entry_x >> 8);
	object->fireman_goon.start_x = ((uint32_t)start_x_high << 8) | (start_x_low & 0xFFu);
	if ((uint16_t)(((uint32_t)start_x_high << 8) | (start_x_low & 0xFFu)) >= 0x100u)
		attributes = object->attributes | 0x40u;
	else
		attributes = object->attributes & 0xBFu;
	object->attributes = attributes;
	wait = (((uint32_t)FIREMAN_GOON_START(fireman_goon_start)->wait << 8u) | FIREMAN_GOON_START(fireman_goon_start)->throws);
	object->timer = (uint8_t)(wait >> 8u);
	object->fireman_goon.throws_left = (uint8_t)wait;
	object->parameter = 0u;
	object->state++;
}

/* Runs the kind 90 enemy's entrance by its substep. */
void fireman_goon_entrance_steps(struct object *object)
{
	switch ((int8_t)(uint8_t)((uint32_t)object->action_step << 1))
	{
	case 0:
		fireman_goon_wait_camera(object);
		return;
	case 2:
		fireman_goon_walk_out(object);
		return;
	case 4:
		fireman_goon_find_floor(object);
		return;
	case 6:
		fireman_goon_land(object);
		return;
	}
}

/* Waits for the camera to reach 03D0, then shows the enemy in play facing the nearest player. */
void fireman_goon_wait_camera(struct object *object)
{
	struct object *target = NULL;
	uint16_t camera_position = 0;

	camera_position = ram.camera_x;
	if (camera_position < 0x3D0u)
		return;
	object->flags = 0x80u;
	object->entrance_pending = 0u;
	target = vector_choose_nearest_player(object);
	vector_measure_target(object, target);
	object->animation = 0x86u;
	object->action_step++;
}

/* After its wait, walks out diagonally (direction E0, speed 40). */
void fireman_goon_walk_out(struct object *object)
{
	uint16_t heading = 0;
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
		return;
	object->enemy_class = 0;
	heading = 0xE040u;
	vector_set_speed_by_direction(object, heading);
	object->attributes = (object->attributes & 0xCFu) | 0x10u;
	object->animation = 0x82u;
	object->action_step++;
}

/* Walks until there is floor under it. */
void fireman_goon_find_floor(struct object *object)
{
	uint32_t no_floor = 0;
	uint16_t floor_cell = 0;

	floor_cell = 0u;
	vector_floor_at_offset(object, &floor_cell, &no_floor);
	if ((int8_t)(floor_cell >> 8) >= 0)
		object->action_step++;
}

/* Lands on the floor and starts fighting. */
void fireman_goon_land(struct object *object)
{
	uint32_t landed = 0;

	landed = vector_apply_gravity(object);
	if (landed == 0u)
		return;
	object->flags = 0xC0u;
	object->x_speed = 0;
	object->y_speed = 0;
	object->state = 2u;
	object->timer = 0u;
}

/* Starts the throwing animation. */
void fireman_goon_throw_wind_up(struct object *object)
{
	object->animation = 0x90u;
	object->action_step++;
}

/* When the animation ends, throws (sound 6100): always from difficulty 3, else three times out of four. */
struct object *fireman_goon_throw(struct object *object, struct object *throw_steps)
{
	uint32_t child_placed = 0;
	uint16_t command = 0;

	if ((object->animation_flags & 1u) == 0u)
		return throw_steps;
	if (ram.difficulty >= 3u)
	{
		fireman_goon_put_in_missile(object, &throw_steps, &child_placed);
		if (child_placed == 0u)
		{
			fireman_goon_throw_end(object);
			return throw_steps;
		}
		object->action_step++;
		command = 0x6100u;
		vector_queue_sound(command);
		return throw_steps;
	}
	object->fireman_goon.throws_left--;
	if ((object->fireman_goon.throws_left & 3u) == 0u)
	{
		fireman_goon_throw_end(object);
		return throw_steps;
	}
	fireman_goon_put_in_missile(object, &throw_steps, &child_placed);
	if (child_placed == 0u)
	{
		fireman_goon_throw_end(object);
		return throw_steps;
	}
	object->action_step++;
	command = 0x6100u;
	vector_queue_sound(command);
	return throw_steps;
}

/* Ends the throw and goes back to the fight. */
void fireman_goon_throw_end(struct object *object)
{
	object->animation = 0x81u;
	object->state = 2u;
	object->timer = 0u;
}

/* Puts in what the kind 90 enemy throws. */
void fireman_goon_put_in_missile(struct object *object, struct object **p_object_2, uint32_t *p_child_placed)
{
	uint32_t child_placed = *p_child_placed;
	uint16_t child_object = 0;
	struct object *ignored16 = OBJECT(0u);

	leftover_y = fireman_goon_put_in_missile_child_ADDRESS;
	child_object = fireman_goon_put_in_missile_child_ADDRESS;
	spawn_list_2_child(object, child_object, &ignored16, &child_placed);
	*p_object_2 = OBJECT(object->parent);
	ram.priority_bits = (*p_object_2)->attributes & 0x30u;
	object->attributes = (object->attributes & 0xCFu) | ram.priority_bits;
	*p_child_placed = child_placed;
}

/* Sets up the thrown thing at its thrower's priority. */
uint16_t fireman_goon_missile_start(struct object *object)
{
	uint16_t setup = 0;
	struct object *thrower = NULL;

	setup = fireman_goon_missile_setup_ADDRESS;
	vector_object_setup(object, setup);
	object->flags = 0x80u;
	thrower = OBJECT(object->parent);
	ram.priority_bits = thrower->attributes & 0x70u;
	object->attributes = (object->attributes & 0x8Fu) | ram.priority_bits;
	object->state++;
	return ADDRESS(thrower);
}

/* At its animation's mark, starts hitting. */
void fireman_goon_missile_fly(struct object *object)
{
	if ((object->animation_flags & 2u) != 0u)
	{
		object->flags = 0xC0u;
		object->state++;
	}
}

/* Stops hitting and waits for its animation's end. */
void fireman_goon_missile_spent(struct object *object)
{
	object->flags = 0x80u;
	object->state++;
	fireman_goon_missile_end(object);
}

/* Goes away when its animation ends. */
void fireman_goon_missile_end(struct object *object)
{
	if (object->animation_flags & 1u)
		object->flags = 0u;
}
