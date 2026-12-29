/**
 *    Name:        objects/robot_scrap.c
 *    Description: what the beaten robot leaves on the floor (5280 type F5)
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* While the scrap flies (step 5), sends it into its burst (step FF) when it hits something. */
void robot_scrap_check_hit(struct object *object)
{
	if (object->state == 5u && (object->flags & 0x20u) != 0u)
	{
		object->state = 0xFFu;
		object->action = 0u;
	}
}

/* The scrap's burst (steps FE, FF), by field 28. */
uint16_t robot_scrap_burst(struct object *object)
{
	uint16_t action_handlers = 0;

	action_handlers = robot_scrap_burst_steps_ADDRESS;
	switch ((int8_t)(uint8_t)((uint32_t)object->action << 1))
	{
	case 0:
		robot_scrap_burst_start(object);
		return action_handlers;
	case 2:
		robot_scrap_remove(object);
		return action_handlers;
	}
	unreachable();
}

/* Stops the scrap, pops it up a little and plays its burst. */
void robot_scrap_burst_start(struct object *object)
{
	object->flags = 0x80u;
	object->x_speed = 0;
	object->z_speed = 0x80;
	object->animation = 0x80u;
	object->action++;
}

/* Frees the scrap's slot when its burst ends. */
void robot_scrap_remove(struct object *object)
{
	if (object->animation_flags & 1u)
		object->flags = 0u;
}

/* Sets the scrap up with its animation from its state, held where it lies (field 31). */
uint16_t robot_scrap_setup(struct object *object)
{
	uint16_t setup = 0;

	setup = robot_piece_object_setup_ADDRESS;
	vector_object_setup(object, setup);
	object->animation = object->parameter | 0x80u;
	object->robot_scrap.lying++;
	object->state++;
	return setup;
}

/* The scrap lying or carried: nothing to do here. */
void robot_scrap_lie(void)
{
}

/* Marks the scrap carried by its holder (field 3D), unhittable. */
void robot_scrap_pick_up(struct object *object)
{
	object->robot_scrap.lying = 0u;
	object->carried = 1u;
	object->flags = 0x80u;
	object->state--;
}

/* Lets the thrown scrap fly with its hit box, facing the way it goes. */
void robot_scrap_throw(struct object *object)
{
	object->flags = 0x80u;
	object->carried = 0u;
	object->animation = (object->animation + 1u) | 0x80u;
	leftover_y = robot_scrap_throw_box_ADDRESS;
	vector_set_hit_box(object);
	object->state++;
	face_movement(object);
	robot_scrap_fly(object);
}

/* The scrap flying: nothing to do, it moves by its speed. */
void robot_scrap_fly(struct object *object)
{
	check_hits_with_enemies(object);
}

/* Pops the dropped scrap up toward the floor under it. */
void robot_scrap_drop(struct object *object)
{
	uint32_t no_floor = 0;
	uint8_t floor_value = 0;
	uint16_t floor_cell = 0;

	object->flags = 0x88u;
	object->z_speed = 0x800;
	floor_cell = 0u;
	vector_floor_at_offset(object, &floor_cell, &no_floor);
	floor_value = (uint8_t)(floor_cell >> 8);
	object->floor_z = (object->floor_z & 0xFF00u) | ((((floor_value & 0xFu) << 1) << 1) << 1 & 0xFFu);
	object->animation = (object->animation + 1u) | 0x80u;
	object->state++;
}

/* Pulls the dropped scrap down; it bursts when it lands. */
void robot_scrap_drop_land(struct object *object)
{
	uint32_t landed = 0;

	landed = vector_apply_gravity(object);
	if (landed)
	{
		object->state = 0xFFu;
		object->action = 0u;
	}
}

/* Keeps the scrap on the floor under it (or with its holder's priority while carried); off any floor, or
   under a higher one, it bursts. */
uint16_t robot_scrap_keep_on_floor(struct object *object, uint16_t states)
{
	uint32_t no_floor = 0;
	uint8_t flags = 0, floor_value = 0, value_ahead = 0;
	uint16_t floor_cell = 0;
	struct object *holder = NULL;
	uint16_t z = 0, height_ahead = 0;

	if (object->robot_scrap.lying != 0u)
		return states;
	if (object->carried != 0u)
	{
		holder = OBJECT(object->parent);
		ram.thrown_cell_here = holder->attributes & 0x30u;
		object->attributes = (object->attributes & 0xCFu) | ram.thrown_cell_here;
		return ADDRESS(holder);
	}
	floor_cell = 0u;
	vector_floor_at_offset(object, &floor_cell, &no_floor);
	floor_value = (uint8_t)(floor_cell >> 8);
	ram.thrown_cell_here = floor_value;
	if ((int8_t)floor_value < 0)
	{
		object->x_speed = 0;
		object->y_speed = 0;
		object->state = 0xFEu;
		return states;
	}
	object->floor_z = (object->floor_z & 0xFF00u) | ((((floor_value & 0xFu) << 1) << 1) << 1 & 0xFFu);
	z = object->z;
	if (z != object->floor_z)
		flags = object->flags | 8u;
	else
		flags = object->flags & ~8u;
	object->flags = flags;
	vector_floor_ahead(object, &floor_cell, &no_floor);
	value_ahead = (uint8_t)(floor_cell >> 8);
	ram.thrown_cell_ahead = value_ahead;
	if (value_ahead == ram.thrown_cell_here)
		return states;
	if ((int8_t)value_ahead >= 0)
	{
		height_ahead = (ram.thrown_cell_ahead & 0xFu) << 3;
		if (height_ahead < object->z)
		{
			ram.thrown_cell_priority = ram.thrown_cell_ahead & 0x30u;
			object->attributes = (object->attributes & 0xCFu) | ram.thrown_cell_priority;
			return states;
		}
	}
	object->x_speed = 0;
	object->y_speed = 0;
	object->state = 0xFEu;
	return states;
}
