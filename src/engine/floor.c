/**
 *    Name:        engine/floor.c
 *    Description: the floor map (work RAM 4000): the cell under an object or where its speeds take it
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Returns the floor map's cell at the object's place moved by floor_probe_dx across and floor_probe_dy
   on the floor. */
int8_t floor_at_scratch_offset(struct object *object)
{
	ram.floor_offset_x = ram.floor_probe_dx;
	ram.floor_offset_y = ram.floor_probe_dy;
	return FLOOR_CELL(floor_cell_at(object))->value;
}

/* Unused: on a floor, takes the floor cell's height and sprite priority under the object. */
void unused_take_floor_height_and_priority(struct object *object)
{
	uint8_t floor_cell = floor_at_offset(object, 0);

	if (!(floor_cell & 0x80))
	{
		ram.floor_priority_bits = floor_cell;
		LOW_BYTE(object->floor_z) = (floor_cell & 0xF) << 3;
		ram.floor_priority_bits &= 0x30;
		object->attributes = (object->attributes & ~OBJECT_PRIORITY) | ram.floor_priority_bits;
	}
}

/* Gives the place of the floor map's cell under the object. */
uint16_t floor_cell_under(struct object *object)
{
	ram.floor_offset_x = 0;
	ram.floor_offset_y = 0;
	return floor_cell_at(object);
}

/* The floor map's cell at the object's place moved A pixels across and B on the floor: bits 0-3 the
   floor's height in steps of 8, bits 4-5 the sprites' priority there, bit 7 no floor. */
uint8_t floor_at_offset(struct object *object, uint8_t x_offset)
{
	ram.floor_offset_x_pixels = x_offset;
	ram.floor_offset_x_fraction = 0;
	ram.floor_offset_y_pixels = 0;
	ram.floor_offset_y_fraction = 0;
	return FLOOR_CELL(floor_cell_at(object))->value;
}

/* The floor map's cell where the object's x speed takes it next. */
uint8_t floor_ahead_x(struct object *object)
{
	ram.floor_offset_x = object->x_speed;
	ram.floor_offset_y = 0;
	return FLOOR_CELL(floor_cell_at(object))->value;
}

/* The floor map's cell where the object's y speed takes it next. */
uint8_t floor_ahead_y(struct object *object)
{
	ram.floor_offset_x = 0;
	ram.floor_offset_y = object->y_speed;
	return FLOOR_CELL(floor_cell_at(object))->value;
}

/* The floor map's cell where the object's x and y speeds take it next. */
uint8_t floor_ahead(struct object *object)
{
	ram.floor_offset_x = object->x_speed;
	ram.floor_offset_y = object->y_speed;
	return FLOOR_CELL(floor_cell_at(object))->value;
}

/* Gives the place of the floor map's cell (64 cells of 8 pixels a row) at the object's place moved by
   floor_offset_x and floor_offset_y. */
uint16_t floor_cell_at(struct object *object)
{
	ram.floor_offset_x_sign = 0;
	int16_t x_offset_read = ram.floor_offset_x;
	if (x_offset_read < 0)
		ram.floor_offset_x_sign = ~ram.floor_offset_x_sign;
	uint32_t cell_x = ((ram.floor_offset_x_sign << 16) | (uint16_t)x_offset_read) + ((object->x << 8) | object->x_fraction);
	uint16_t map_x = (cell_x >> 8) + ram.camera_x;
	uint16_t map_column_x = map_x - 64;
	ram.floor_offset_x_sign = 0;
	ram.floor_cell_column_low = (map_column_x >> 3) & 0x3F;
	ram.floor_offset_y_sign = 0;
	int16_t y_offset_read = ram.floor_offset_y;
	if (y_offset_read < 0)
		ram.floor_offset_y_sign = ~ram.floor_offset_y_sign;
	uint32_t cell_y = ((ram.floor_offset_y_sign << 16) | (uint16_t)y_offset_read) + (((uint16_t)object->y << 8) | object->y_fraction);
	ram.floor_place_y = cell_y >> 8;
	uint16_t row_offset = LAYER_COLUMNS * ((uint8_t)(112 - (cell_y >> 8) + ram.camera_y) >> 3);
	return ADDRESS(&ram.floor_map) + (row_offset + ram.floor_cell_column);
}

/* Unused: on a floor, takes the floor cell's sprite priority under the object and marks it active. */
void unused_take_floor_priority(struct object *object)
{
	uint8_t floor_cell = floor_at_offset(object, 0);

	if (!(floor_cell & 0x80))
	{
		ram.floor_priority_bits = floor_cell & 0x30;
		object->attributes = (object->attributes & ~OBJECT_PRIORITY) | ram.floor_priority_bits;
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	}
}

/* Sets the object's speed up to jump onto a floor the given level (in steps of 8 pixels) by how many
   steps it is above the one it is on (climb_speeds). */
void set_climb_speed(struct object *object, uint8_t target_level)
{
	uint8_t current_level = (uint8_t)object->floor_z >> 3;

	object->z_speed = climb_speeds[target_level - current_level] << 4;
}

/* Reads the floor map under the object (its cell, its floor's height, its priority) and, while it moves,
   where its speeds take it: on another floor or no floor there, checks the way ahead. */
void check_floor(struct object *object)
{
	object->blocked &= BLOCKED_BEFORE;
	if (object->z != object->floor_z)
	{
		object->blocked |= BLOCKED_IN_AIR;
		object->flags |= OBJECT_IN_AIR;
	}
	object->floor_cell = floor_at_offset(object, 0);
	ram.floor_cell_here = object->floor_cell;
	LOW_BYTE(object->floor_z) = (object->floor_cell & 0xF) << 3;
	ram.floor_cell_probe = ram.floor_cell_here & 0x30;
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | ram.floor_cell_probe;
	if (object->x_speed == 0 && object->y_speed == 0)
	{
		ram.floor_cell_ahead = object->next_floor_cell;
		check_floor_ahead(object);
		return;
	}
	object->next_floor_cell = floor_ahead(object);
	ram.floor_cell_ahead = object->next_floor_cell;
	if (object->next_floor_cell != ram.floor_cell_here)
	{
		check_floor_ahead(object);
		return;
	}
	object->blocked &= ~BLOCKED_BEFORE;
}

/* Notes the level of a step to its side, and tells which side it is on. */
static uint8_t floor_step_across(struct object *object)
{
	object->enemy.step_level = ram.floor_cell_probe & 0xF;
	uint8_t blocked;
	if (object->x_speed >= 0)
		blocked = BLOCKED_BY_WALL | 3;
	else
		blocked = BLOCKED_BY_WALL | 2;
	return blocked;
}

/* Notes the level of a step in front of it or behind it, and tells which. */
static uint8_t floor_step_in_depth(struct object *object)
{
	object->enemy.step_level = ram.floor_cell_probe & 0xF;
	uint8_t blocked;
	if (object->y_speed >= 0)
		blocked = BLOCKED_BY_WALL | 1;
	else
		blocked = BLOCKED_BY_WALL;
	return blocked;
}

/* Checks the floor where the object is going: before a step it notes the step's level and the way it met
   it (front, back, left, right) and stops, and notes whether its target is beyond it; before a gap or a
   wall it stops (sliding along one way first when it was already looking for a way round). */
void check_floor_ahead(struct object *object)
{
	uint8_t blocked;

	if (!(ram.floor_cell_ahead & 0x80))
	{
		ram.floor_cell_probe = floor_ahead_y(object);
		if (!((ram.floor_cell_probe ^ ram.floor_cell_here) & 0xF))
		{
			ram.floor_cell_probe = floor_ahead_x(object);
			if ((ram.floor_cell_probe ^ ram.floor_cell_here) & 0xF)
				blocked = floor_step_across(object);
			else
			{
				if (!((ram.floor_cell_ahead ^ ram.floor_cell_here) & 0xF) || (object->x_speed == 0 && object->y_speed == 0))
					return;
				object->enemy.step_level = ram.floor_cell_ahead & 0xF;
				if (object->y_speed >= 0)
					blocked = BLOCKED_BY_WALL | 1;
				else
					blocked = BLOCKED_BY_WALL;
			}
		}
		else
			blocked = floor_step_in_depth(object);
	}
	else
	{
		uint8_t floor_cell = object->blocked;

		if (!(floor_cell & 0x10))
		{
			object->blocked = floor_cell | BLOCKED_BY_WALL | BLOCKED_EVERYWHERE;
			object->x_speed = 0;
			object->y_speed = 0;
			return;
		}
		floor_cell = floor_ahead_x(object);
		ram.floor_cell_probe = floor_cell;
		if (floor_cell & 0x80)
		{
			floor_cell = floor_ahead_y(object);
			ram.floor_cell_probe = floor_cell;
			if (floor_cell & 0x80)
			{
				object->blocked = floor_cell | BLOCKED_BY_WALL | BLOCKED_EVERYWHERE;
				object->x_speed = 0;
				object->y_speed = 0;
				return;
			}
			object->x_speed = 0;
			ram.floor_cell_ahead = floor_cell;
			if (!((floor_cell ^ ram.floor_cell_here) & 0xF))
				return;
			blocked = floor_step_in_depth(object);
		}
		else
		{
			object->y_speed = 0;
			ram.floor_cell_ahead = floor_cell;
			if (!((floor_cell ^ ram.floor_cell_here) & 0xF))
				return;
			blocked = floor_step_across(object);
		}
	}
	blocked |= object->blocked;
	object->blocked = blocked;
	if (blocked & BLOCKED_IN_AIR)
	{
		object->blocked = blocked & ~BLOCKED_BEFORE;
		if ((uint16_t)object->z <= (object->enemy.step_level << 3))
		{
			object->x_speed = 0;
			object->y_speed = 0;
		}
		return;
	}
	if (target_of(object)->floor_z != object->floor_z)
	{
		object->x_speed = 0;
		object->y_speed = 0;
		object->blocked |= BLOCKED_BY_FLOOR;
		return;
	}
	blocked = object->blocked;
	if (blocked & BLOCKED_BEFORE)
	{
		blocked |= BLOCKED_BY_FLOOR;
		object->blocked = blocked;
	}
	object->blocked = blocked | BLOCKED_BEFORE;
	object->x_speed = 0;
	object->y_speed = 0;
}

/* When the floor check stopped the enemy on the ground at a step it means to take (its target is on
   another floor, or it met the step twice): starts climbing it (state 5), up when the step is higher
   than its floor, hopping down otherwise, the way it met it. */
void enemy_start_climbing(struct object *object)
{
	if (!(object->blocked & BLOCKED_IN_AIR))
	{
		uint8_t blocked = object->blocked;

		if ((blocked & 0x80) && !(blocked & BLOCKED_EVERYWHERE) && (blocked & BLOCKED_BY_FLOOR))
		{
			if ((object->enemy.step_level << 3) <= (uint16_t)object->floor_z)
				object->blocked |= 4;
			object->action = object->blocked & ~(BLOCKED_BY_WALL | BLOCKED_IN_AIR | BLOCKED_BY_FLOOR | BLOCKED_BEFORE | BLOCKED_EVERYWHERE);
			object->action_step = 0;
			object->state = ENEMY_CLIMB;
		}
	}
}
