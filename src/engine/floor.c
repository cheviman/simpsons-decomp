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

/* The floor map's cell at the object's place moved A pixels across and B on the floor: bits 0-3 the
   floor's height in steps of 8, bits 4-5 the sprites' priority there, bit 7 no floor. */
void floor_at_offset(struct object *object, uint8_t x_offset, uint8_t *p_floor_cell, uint32_t *p_no_floor)
{
	uint32_t no_floor = 0;
	uint16_t ignored16 = 0;

	ram.floor_offset_x_pixels = x_offset;
	ram.floor_offset_x_fraction = 0u;
	ram.floor_offset_y_pixels = 0u;
	ram.floor_offset_y_fraction = 0u;
	floor_cell_at(object, &ignored16, p_floor_cell, &no_floor);
	*p_no_floor = no_floor;
}

/* The floor map's cell where the object's x speed takes it next. */
void floor_ahead_x(struct object *object, uint8_t *p_cell, uint32_t *p_no_floor)
{
	uint32_t no_floor = 0;
	uint16_t ignored16 = 0;

	ram.floor_offset_x = object->x_speed;
	ram.floor_offset_y = 0;
	floor_cell_at(object, &ignored16, p_cell, &no_floor);
	*p_no_floor = no_floor;
}

/* The floor map's cell where the object's y speed takes it next. */
void floor_ahead_y(struct object *object, uint8_t *p_cell, uint32_t *p_no_floor)
{
	uint32_t no_floor = 0;
	uint16_t ignored16 = 0;

	ram.floor_offset_x = 0;
	ram.floor_offset_y = object->y_speed;
	floor_cell_at(object, &ignored16, p_cell, &no_floor);
	*p_no_floor = no_floor;
}

/* The floor map's cell where the object's x and y speeds take it next. */
void floor_ahead(struct object *object, uint8_t *p_cell, uint32_t *p_no_floor)
{
	uint32_t no_floor = 0;
	uint16_t ignored16 = 0;

	ram.floor_offset_x = object->x_speed;
	ram.floor_offset_y = object->y_speed;
	floor_cell_at(object, &ignored16, p_cell, &no_floor);
	*p_no_floor = no_floor;
}

/* Finds the floor map's cell (64 cells of 8 pixels a row) at the object's place moved by floor_offset_x
   and floor_offset_y: gives its address and value, and flags where there is no floor. */
void floor_cell_at(struct object *object, uint16_t *p_cell_address, uint8_t *p_cell, uint32_t *p_no_floor)
{
	uint8_t cell_byte = 0;
	uint16_t map_x = 0, map_column_x = 0, row_offset = 0, cell_offset = 0;
	int16_t x_offset_read = 0, y_offset_read = 0;
	uint32_t cell_x = 0, cell_y = 0;

	ram.floor_offset_x_sign = 0u;
	x_offset_read = ram.floor_offset_x;
	if (x_offset_read < 0)
		ram.floor_offset_x_sign = ~ram.floor_offset_x_sign;
	cell_x = ((ram.floor_offset_x_sign << 16) | (uint16_t)x_offset_read) + ((object->x << 8) | object->x_fraction);
	map_x = (((cell_x >> 8) & 0xFF00u) | (uint8_t)(cell_x >> 8)) + ram.camera_x;
	map_column_x = map_x - 0x40u;
	ram.floor_offset_x_sign = 0u;
	ram.floor_cell_column_low = (uint8_t)(map_column_x >> 1) >> 2;
	ram.floor_offset_y_sign = 0u;
	y_offset_read = ram.floor_offset_y;
	if (y_offset_read < 0)
		ram.floor_offset_y_sign = ~ram.floor_offset_y_sign;
	cell_y = ((ram.floor_offset_y_sign << 16) | (uint16_t)y_offset_read) + (((uint16_t)object->y << 8) | object->y_fraction);
	ram.floor_place_y = ((cell_y >> 8) & 0xFF00u) | (uint8_t)(cell_y >> 8);
	row_offset = 0x40u * ((uint8_t)(0x70u - (cell_y >> 8) + ram.camera_y) >> 3);
	cell_offset = row_offset + ram.floor_cell_column;
	*p_cell_address = ADDRESS(&ram.floor_map) + cell_offset;
	cell_byte = FLOOR_CELL(ADDRESS(&ram.floor_map) + cell_offset)->value;
	*p_cell = cell_byte;
	*p_no_floor = cell_byte >> 7;
}

/* Unused: on a floor, takes the floor cell's sprite priority under the object and marks it active. */
void unused_take_floor_priority(struct object *object)
{
	uint32_t no_floor = 0;
	uint8_t floor_cell = 0;

	floor_at_offset(object, 0u, &floor_cell, &no_floor);
	if ((floor_cell & 0x80u) == 0u)
	{
		ram.floor_priority_bits = floor_cell & 0x30u;
		object->attributes = (object->attributes & ~OBJECT_PRIORITY) | ram.floor_priority_bits;
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	}
}

/* Sets the object's speed up to jump onto a floor the given level (in steps of 8 pixels) by how many
   steps it is above the one it is on (climb_speeds). */
void set_climb_speed(struct object *object, uint8_t target_level)
{
	uint8_t current_level = 0;

	current_level = (uint8_t)object->floor_z >> 3;
	object->z_speed = climb_speeds[target_level - current_level] << 4;
}

/* Reads the floor map under the object (its cell, its floor's height, its priority) and, while it moves,
   where its speeds take it: on another floor or no floor there, checks the way ahead. */
void check_floor(struct object *object)
{
	uint32_t no_floor = 0;
	uint8_t floor_cell = 0;

	object->blocked &= BLOCKED_BEFORE;
	if (object->z != object->floor_z)
	{
		object->blocked |= BLOCKED_IN_AIR;
		object->flags |= OBJECT_IN_AIR;
	}
	floor_at_offset(object, 0u, &floor_cell, &no_floor);
	ram.floor_cell_here = floor_cell;
	object->floor_cell = floor_cell;
	object->floor_z = (object->floor_z & 0xFF00u) | ((floor_cell & 0xFu) << 3);
	ram.floor_cell_probe = ram.floor_cell_here & 0x30u;
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | ram.floor_cell_probe;
	if (object->x_speed == 0u && object->y_speed == 0u)
	{
		ram.floor_cell_ahead = object->next_floor_cell;
		check_floor_ahead(object);
		return;
	}
	floor_ahead(object, &floor_cell, &no_floor);
	ram.floor_cell_ahead = floor_cell;
	object->next_floor_cell = floor_cell;
	if (floor_cell != ram.floor_cell_here)
	{
		check_floor_ahead(object);
		return;
	}
	object->blocked &= ~BLOCKED_BEFORE;
}

/* Checks the floor where the object is going: before a step it notes the step's level and the way it met
   it (front, back, left, right) and stops, and notes whether its target is beyond it; before a gap or a
   wall it stops (sliding along one way first when it was already looking for a way round). */
void check_floor_ahead(struct object *object)
{
	struct object *object_2 = NULL;
	uint32_t no_floor = 0;
	uint8_t blocked = 0, floor_cell = 0;

	if ((ram.floor_cell_ahead & 0x80u) == 0u)
	{
		floor_ahead_y(object, &floor_cell, &no_floor);
		ram.floor_cell_probe = floor_cell;
		if (((floor_cell ^ ram.floor_cell_here) & 0xFu) == 0u)
		{
			floor_ahead_x(object, &floor_cell, &no_floor);
			ram.floor_cell_probe = floor_cell;
			if (((floor_cell ^ ram.floor_cell_here) & 0xFu) != 0u)
			{
				object->enemy.step_level = ram.floor_cell_probe & 0xFu;
				if (object->x_speed >= 0)
					blocked = BLOCKED_BY_WALL | 3u;
				else
					blocked = BLOCKED_BY_WALL | 2u;
			}
			else
			{
				if (((ram.floor_cell_ahead ^ ram.floor_cell_here) & 0xFu) == 0u || (object->x_speed == 0u && object->y_speed == 0u))
					return;
				object->enemy.step_level = ram.floor_cell_ahead & 0xFu;
				if (object->y_speed >= 0)
					blocked = BLOCKED_BY_WALL | 1u;
				else
					blocked = BLOCKED_BY_WALL;
			}
		}
		else
		{
			object->enemy.step_level = ram.floor_cell_probe & 0xFu;
			if (object->y_speed >= 0)
				blocked = BLOCKED_BY_WALL | 1u;
			else
				blocked = BLOCKED_BY_WALL;
		}
	}
	else
	{
		floor_cell = object->blocked;
		if ((floor_cell & 0x10u) == 0u)
		{
			object->blocked = floor_cell | BLOCKED_BY_WALL | BLOCKED_EVERYWHERE;
			object->x_speed = 0;
			object->y_speed = 0;
			return;
		}
		floor_ahead_x(object, &floor_cell, &no_floor);
		ram.floor_cell_probe = floor_cell;
		if ((floor_cell & 0x80u) != 0u)
		{
			floor_ahead_y(object, &floor_cell, &no_floor);
			ram.floor_cell_probe = floor_cell;
			if ((floor_cell & 0x80u) != 0u)
			{
				object->blocked = floor_cell | BLOCKED_BY_WALL | BLOCKED_EVERYWHERE;
				object->x_speed = 0;
				object->y_speed = 0;
				return;
			}
			object->x_speed = 0;
			ram.floor_cell_ahead = floor_cell;
			if (((floor_cell ^ ram.floor_cell_here) & 0xFu) == 0u)
				return;
			object->enemy.step_level = ram.floor_cell_probe & 0xFu;
			if (object->y_speed >= 0)
				blocked = BLOCKED_BY_WALL | 1u;
			else
				blocked = BLOCKED_BY_WALL;
		}
		else
		{
			object->y_speed = 0;
			ram.floor_cell_ahead = floor_cell;
			if (((floor_cell ^ ram.floor_cell_here) & 0xFu) == 0u)
				return;
			object->enemy.step_level = ram.floor_cell_probe & 0xFu;
			if (object->x_speed >= 0)
				blocked = BLOCKED_BY_WALL | 3u;
			else
				blocked = BLOCKED_BY_WALL | 2u;
		}
	}
	blocked |= object->blocked;
	object->blocked = blocked;
	if ((blocked & BLOCKED_IN_AIR) != 0u)
	{
		object->blocked = blocked & ~BLOCKED_BEFORE;
		if ((uint16_t)object->z <= object->enemy.step_level << 3)
		{
			object->x_speed = 0;
			object->y_speed = 0;
			return;
		}
		return;
	}
	object_2 = OBJECT(object->target);
	if (object_2->floor_z != object->floor_z)
	{
		object->x_speed = 0;
		object->y_speed = 0;
		object->blocked |= BLOCKED_BY_FLOOR;
		return;
	}
	blocked = object->blocked;
	if ((blocked & BLOCKED_BEFORE) != 0u)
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
	uint8_t blocked = 0;

	if ((object->blocked & BLOCKED_IN_AIR) == 0u)
	{
		blocked = object->blocked;
		if ((blocked & 0x80u) != 0u && (blocked & BLOCKED_EVERYWHERE) == 0u && (blocked & BLOCKED_BY_FLOOR) != 0u)
		{
			if (object->enemy.step_level << 3 <= (uint16_t)object->floor_z)
				object->blocked |= 4u;
			object->action = object->blocked & ~(BLOCKED_BY_WALL | BLOCKED_IN_AIR | BLOCKED_BY_FLOOR | BLOCKED_BEFORE | BLOCKED_EVERYWHERE);
			object->action_step = 0u;
			object->state = ENEMY_CLIMB;
		}
	}
}
