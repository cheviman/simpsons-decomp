/**
 *    Name:        objects/bluebird.c
 *    Description: the small kind A0 creature that comes in or is launched from the shaking scenery
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Sets the creature up by its spawn's state: coming in, sitting still, or hidden on the shaking scenery. */
uint16_t bluebird_start(struct object *object)
{
	uint8_t parameter_low = 0, spawn_parameter = 0;
	uint16_t bluebird_entry = 0, u = 0;
	uint8_t attributes = 0, parameter = 0, parameter_2 = 0, frames = 0, state = 0, masked_parameter = 0;
	uint16_t z_speed = 0, x_speed = 0, entry_x = 0;

	u = bluebird_setup_ADDRESS;
	vector_object_setup(object, u);
	object->shadow_player = 2u;
	attributes = object->attributes;
	object->attributes = (attributes & 0xCFu) | 0x10u;
	parameter = object->parameter;
	spawn_parameter = parameter;
	if ((int8_t)parameter >= 0)
	{
		object->flags = 0x88u;
		parameter_2 = object->parameter;
		bluebird_entry = bluebird_entries_ADDRESS + (int8_t)((((uint32_t)parameter_2 << 1) << 1) << 1);
		z_speed = BLUEBIRD_ENTRY(bluebird_entry)->z_speed;
		object->z_speed = z_speed;
		x_speed = BLUEBIRD_ENTRY(bluebird_entry)->x_speed;
		object->x_speed = x_speed;
		entry_x = BLUEBIRD_ENTRY(bluebird_entry)->x;
		object->x = entry_x;
		frames = BLUEBIRD_ENTRY(bluebird_entry)->frames;
		object->timer = frames;
		bluebird_take_floor(object);
		state = object->state;
		object->state = state + 1u;
		face_movement(object);
		return bluebird_entry;
	}
	masked_parameter = spawn_parameter & 0x7Fu;
	parameter_low = masked_parameter;
	if (masked_parameter == 0u)
	{
		object->animation = 0x83u;
		object->state = 3u;
		return u;
	}
	object->parameter = parameter_low - 1u;
	object->flags = 4u;
	object->animation = 0x82u;
	object->state = 8u;
	return u;
}

/* Moves in for its frames, then stops moving across. */
void bluebird_enter(struct object *object)
{
	uint8_t timer = 0, state = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
	{
		bluebird_take_floor(object);
		return;
	}
	object->x_speed = 0;
	state = object->state;
	object->state = state + 1u;
	bluebird_take_floor(object);
}

/* Takes the height of the floor under it. */
void bluebird_take_floor(struct object *object)
{
	uint32_t no_floor = 0;
	uint8_t floor_value = 0;
	uint16_t floor_cell = 0;

	floor_cell = 0u;
	vector_floor_at_offset(object, &floor_cell, &no_floor);
	floor_value = (uint8_t)(floor_cell >> 8);
	if (no_floor == 0u)
		object->floor_z = (object->floor_z & 0xFF00u) | ((((floor_value & 0xFu) << 1) << 1) << 1 & 0xFFu);
}

/* Falls and, on landing, sits. */
void bluebird_land(struct object *object)
{
	uint32_t landed = 0;
	uint16_t z_speed = 0, new_z_speed = 0;

	z_speed = object->z_speed;
	new_z_speed = z_speed - 0x20u;
	object->z_speed = new_z_speed;
	landed = vector_check_landing(object);
	if (landed)
	{
		object->animation = 0x81u;
		object->flags = 0xC0u;
		object->timer = 0x80u;
		object->state = 4u;
	}
}

/* Sits, looking round, until it is hit; then jumps. */
void bluebird_sit(struct object *object)
{
	uint8_t animation = 0, attributes = 0;
	uint16_t screen_x = 0;

	if ((object->flags & 0x20u) == 0u)
	{
		screen_x = object->x;
		if (screen_x >= 0xE0u)
		{
			if ((ram.frame_count & 0x3Fu) == 0u)
			{
				animation = object->animation;
				object->animation = (animation ^ 2u) | 0x80u;
				attributes = object->attributes;
				object->attributes = attributes ^ 0x40u;
			}
			return;
		}
	}
	object->floor_z = 0u;
	object->flags = 0x88u;
	object->animation = 0x82u;
	object->z_speed = 0x200;
	object->timer = 0x10u;
	object->state = 5u;
}

/* Sits for its time, or until hit, then jumps. */
void bluebird_sit_for_time(struct object *object)
{
	uint8_t timer = 0, state = 0;

	if ((object->flags & 0x20u) == 0u)
	{
		timer = object->timer;
		object->timer = timer - 1u;
		if (timer == 1u)
		{
			object->flags = 0x88u;
			object->animation = 0x82u;
			object->z_speed = 0x200;
			object->timer = 0x10u;
			state = object->state;
			object->state = state + 1u;
		}
		return;
	}
	object->flags = 0x88u;
	object->animation = 0x82u;
	object->z_speed = 0x200;
	object->timer = 0x10u;
	state = object->state;
	object->state = state + 1u;
}

/* After its jump's 16 frames, levels off. */
void bluebird_jump(struct object *object)
{
	uint8_t timer = 0, state = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->z_speed = 0;
		object->timer = 0x20u;
		state = object->state;
		object->state = state + 1u;
	}
}

/* After 32 frames runs off to the right with a hop. */
void bluebird_run_off(struct object *object)
{
	uint8_t timer = 0, state = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
		return;
	object->x_speed = 0x100;
	object->z_speed = 0x80;
	state = object->state;
	object->state = state + 1u;
	face_movement(object);
}

/* Runs faster each frame up to 0200. */
void bluebird_speed_up(struct object *object)
{
	uint16_t x_speed = 0;
	uint16_t x_speed_2 = 0;

	x_speed_2 = object->x_speed;
	x_speed = x_speed_2 + 8u;
	if (x_speed >= 0x200u)
	{
		bluebird_take_floor(object);
		return;
	}
	object->x_speed = x_speed;
	bluebird_take_floor(object);
}

/* Waits hidden until the shaking scenery comes left of x 0160, then is launched by its state. */
uint16_t bluebird_wait_launch(struct object *object)
{
	uint16_t bluebird_launch = 0;
	struct object *scenery = NULL;
	uint8_t parameter = 0, parameter_2 = 0, state = 0;
	uint16_t scenery_x = 0, x_speed = 0, y_speed = 0, z_speed = 0, parent_x = 0;
	struct object *parent = NULL;

	parent = OBJECT(object->parent);
	scenery = parent;
	scenery_x = scenery->x;
	if (scenery_x >= 0x160u)
		return ADDRESS(scenery);
	object->flags = 0x88u;
	parameter = object->parameter;
	bluebird_launch = bluebird_launches_ADDRESS + (int8_t)((((uint32_t)parameter << 1) << 1) << 1);
	x_speed = BLUEBIRD_LAUNCH(bluebird_launch)->x_speed;
	object->x_speed = x_speed;
	y_speed = BLUEBIRD_LAUNCH(bluebird_launch)->y_speed;
	object->y_speed = y_speed;
	z_speed = BLUEBIRD_LAUNCH(bluebird_launch)->z_speed;
	object->z_speed = z_speed;
	parent_x = BLUEBIRD_LAUNCH(bluebird_launch)->parent_x;
	object->bluebird.parent_x = parent_x;
	parameter_2 = object->parameter;
	if (parameter_2 == 2u)
	{
		object->animation = 0x84u;
		object->zoom_x = 0x10u;
		object->zoom_y = 0x10u;
	}
	object->timer = 0x40u;
	state = object->state;
	object->state = state + 1u;
	face_movement(object);
	return bluebird_launch;
}

/* Flies out of the scenery (the third growing as it comes out), then lands on it, setting it shaking
   from above. */
uint16_t bluebird_launch_fly(struct object *object, uint16_t states)
{
	uint8_t parameter_or_timer = 0;
	struct object *scenery = NULL;
	uint8_t timer = 0, parameter = 0, state = 0, parameter_2 = 0, timer_2 = 0;
	uint16_t zoom_x = 0, new_zoom = 0;
	struct object *parent = NULL;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->x_speed = 0;
		object->y_speed = 0;
		object->z_speed = 0;
		object->flags = 0xC0u;
		parent = OBJECT(object->parent);
		scenery = parent;
		scenery->state = 0xFDu;
		parameter = object->parameter;
		if (parameter != 0u)
			object->animation = 0x83u;
		else
			object->animation = 0x81u;
		state = object->state;
		object->state = state + 1u;
		return ADDRESS(scenery);
	}
	parameter_2 = object->parameter;
	parameter_or_timer = parameter_2;
	if (parameter_or_timer != 2u)
	{
		if (parameter_or_timer == 8u)
			object->animation = 0x82u;
		return states;
	}
	object->flags = 0x98u;
	timer_2 = object->timer;
	parameter_or_timer = timer_2;
	if (parameter_or_timer >= 0x30u)
	{
		zoom_x = (((uint32_t)object->zoom_x << 8u) | object->zoom_y);
		new_zoom = zoom_x + 0x303u;
		object->zoom_x = (uint8_t)(new_zoom >> 8u);
		object->zoom_y = (uint8_t)new_zoom;
		return states;
	}
	if (parameter_or_timer == 8u)
		object->animation = 0x82u;
	return states;
}

/* Sits on the scenery, looking round, until it stops shaking, is hit, or comes left of its x; then jumps
   off. */
struct object *bluebird_sit_on_scenery(struct object *object)
{
	struct object *scenery = NULL;
	uint8_t parameter = 0, animation = 0, attributes = 0;
	uint16_t scenery_x = 0, parent_x = 0;
	struct object *parent = NULL;

	parameter = object->parameter;
	if (((ram.random_number + parameter) & 0x3Fu) == 0u)
	{
		animation = object->animation;
		object->animation = (animation ^ 2u) | 0x80u;
		attributes = object->attributes;
		object->attributes = attributes ^ 0x40u;
	}
	parent = OBJECT(object->parent);
	scenery = parent;
	if ((scenery->flags & 0x40u) == 0u)
	{
		object->flags = 0x88u;
		object->animation = 0x82u;
		object->z_speed = 0x200;
		object->timer = 1u;
		object->state = 6u;
		return scenery;
	}
	if ((object->flags & 0x20u) == 0u)
	{
		scenery_x = scenery->x;
		parent_x = object->bluebird.parent_x;
		if (parent_x <= scenery_x)
			return scenery;
	}
	scenery->state = 0xFDu;
	object->flags = 0x88u;
	object->animation = 0x82u;
	object->z_speed = 0x200;
	object->timer = 1u;
	object->state = 6u;
	return scenery;
}
