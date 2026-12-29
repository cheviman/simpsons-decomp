/**
 *    Name:        engine/floor.c
 *    Description: the floor map (work RAM 4000): the cell under an object or where its speeds take it
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* The floor map's cell at the object's place moved A pixels across and B on the floor: bits 0-3 the
   floor's height in steps of 8, bits 4-5 the sprites' priority there, bit 7 no floor. */
void floor_at_offset(struct object *object, uint16_t *p_offsets, uint32_t *p_no_floor)
{
	uint32_t no_floor = *p_no_floor;
	uint16_t ignored16 = 0;

	ram.floor_offset_x_pixels = *p_offsets >> 8;
	ram.floor_offset_x_fraction = 0u;
	ram.floor_offset_y_pixels = (uint8_t)*p_offsets;
	ram.floor_offset_y_fraction = 0u;
	floor_cell_at(object, &ignored16, p_offsets, &no_floor);
	*p_no_floor = no_floor;
}

/* The floor map's cell where the object's x speed takes it next. */
void floor_ahead_x(struct object *object, uint16_t *p_cell, uint32_t *p_no_floor)
{
	uint32_t no_floor = *p_no_floor;
	uint16_t ignored16 = 0;

	ram.floor_offset_x = object->x_speed;
	ram.floor_offset_y = 0;
	floor_cell_at(object, &ignored16, p_cell, &no_floor);
	*p_no_floor = no_floor;
}

/* The floor map's cell where the object's y speed takes it next. */
void floor_ahead_y(struct object *object, uint16_t *p_cell, uint32_t *p_no_floor)
{
	uint32_t no_floor = *p_no_floor;
	uint16_t ignored16 = 0;

	ram.floor_offset_x = 0;
	ram.floor_offset_y = object->y_speed;
	floor_cell_at(object, &ignored16, p_cell, &no_floor);
	*p_no_floor = no_floor;
}

/* The floor map's cell where the object's x and y speeds take it next. */
void floor_ahead(struct object *object, uint16_t *p_cell, uint32_t *p_no_floor)
{
	uint32_t no_floor = *p_no_floor;
	uint16_t ignored16 = 0;

	ram.floor_offset_x = object->x_speed;
	ram.floor_offset_y = object->y_speed;
	floor_cell_at(object, &ignored16, p_cell, &no_floor);
	*p_no_floor = no_floor;
}

/* The floor map's cell (work RAM 4000: 40 cells of 8 pixels a row) at the object's place moved by the
   8.8 offsets at 48E9 (across) and 48ED (on the floor): its address in U, its value in A (negative: no
   floor). */
void floor_cell_at(struct object *object, uint16_t *p_cell_address, uint16_t *p_cell, uint32_t *p_no_floor)
{
	uint32_t no_floor = *p_no_floor;
	uint32_t carry = 0;
	uint8_t offset_high = 0, offset_low = 0;
	uint8_t cell_byte = 0;
	uint16_t x_offset_read = 0, map_x = 0, map_column_x = 0, y_offset_read = 0, row_offset = 0, cell_offset = 0;
	uint32_t cell_x = 0, cell_y = 0;

	ram.floor_offset_x_sign = 0u;
	x_offset_read = ram.floor_offset_x;
	offset_high = (uint8_t)(x_offset_read >> 8);
	offset_low = (uint8_t)x_offset_read;
	if ((int16_t)x_offset_read < 0)
		ram.floor_offset_x_sign = ~ram.floor_offset_x_sign;
	cell_x = (((uint32_t)ram.floor_offset_x_sign << 16) | (uint16_t)(((uint32_t)offset_high << 8) | offset_low)) + (((uint32_t)object->x << 8) | object->x_fraction);
	map_x = (((uint32_t)((uint16_t)(cell_x >> 8) >> 8) << 8) | (uint8_t)(cell_x >> 8)) + ram.camera_x;
	map_column_x = map_x - 0x40u;
	carry = (map_column_x >> 8) & 1u;
	ram.floor_offset_x_sign = 0u;
	ram.floor_cell_column_low = ((uint8_t)(((uint8_t)map_column_x >> 1) | (carry << 7)) >> 1) >> 1;
	ram.floor_offset_y_sign = 0u;
	y_offset_read = ram.floor_offset_y;
	offset_high = (uint8_t)(y_offset_read >> 8);
	offset_low = (uint8_t)y_offset_read;
	if ((int16_t)y_offset_read < 0)
		ram.floor_offset_y_sign = ~ram.floor_offset_y_sign;
	cell_y = (((uint32_t)ram.floor_offset_y_sign << 16) | (uint16_t)(((uint32_t)offset_high << 8) | offset_low)) + (((uint32_t)object->y << 8) | object->y_fraction);
	ram.floor_place_y = ((uint32_t)((uint16_t)(cell_y >> 8) >> 8) << 8) | (uint8_t)(cell_y >> 8);
	row_offset = 0x40u * ((((uint8_t)((uint8_t)(0x70u - (cell_y >> 8)) + ram.camera_y) >> 1) >> 1) >> 1);
	cell_offset = row_offset + ram.floor_cell_column;
	offset_low = (uint8_t)cell_offset;
	*p_cell_address = ADDRESS(&ram.floor_map) + (((uint32_t)(cell_offset >> 8) << 8) | offset_low);
	cell_byte = FLOOR_CELL(*p_cell_address)->value;
	no_floor = cell_byte >> 7;
	*p_cell = ((uint32_t)cell_byte << 8) | offset_low;
	*p_no_floor = no_floor;
}

/* Unused: on a floor, takes the floor cell's sprite priority under the object and marks it active. */
void unused_take_floor_priority(struct object *object)
{
	uint32_t no_floor = 0;
	uint8_t floor_cell = 0;
	uint16_t cell = 0;

	cell = 0u;
	floor_at_offset(object, &cell, &no_floor);
	floor_cell = (uint8_t)(cell >> 8);
	if ((int8_t)floor_cell >= 0)
	{
		ram.floor_priority_bits = floor_cell & 0x30u;
		object->attributes = (object->attributes & 0xCFu) | ram.floor_priority_bits;
		object->flags = 0xC0u;
	}
}

/* Sets the object's speed up to jump onto a floor the given level (in steps of 8 pixels) by how many
   steps it is above the one it is on (climb_speeds). */
uint16_t set_climb_speed(struct object *object, uint8_t target_level)
{
	uint16_t climb_speed_table = 0;
	uint8_t current_level = 0;
	uint16_t climb_z_speed = 0;

	climb_speed_table = climb_speeds_ADDRESS;
	current_level = (((uint8_t)object->floor_z >> 1) >> 1) >> 1;
	climb_z_speed = (uint32_t)climb_speeds[(int8_t)((uint8_t)(target_level - current_level))] << 4;
	object->z_speed = climb_z_speed;
	return climb_speed_table;
}

/* Reads the floor map under the object (its cell, its floor's height, its priority) and, while it moves,
   where its speeds take it: on another floor or no floor there, checks the way ahead. */
uint16_t check_floor(struct object *object, uint16_t object_2)
{
	uint32_t no_floor = 0;
	uint8_t floor_cell = 0;
	uint16_t cell = 0, cell_here = 0;
	uint16_t z = 0;

	object->blocked &= 0x10u;
	z = object->z;
	if (z != object->floor_z)
	{
		object->blocked |= 0x40u;
		object->flags |= 8u;
	}
	cell_here = 0u;
	floor_at_offset(object, &cell_here, &no_floor);
	floor_cell = (uint8_t)(cell_here >> 8);
	ram.floor_cell_here = floor_cell;
	object->floor_cell = floor_cell;
	object->floor_z = (object->floor_z & 0xFF00u) | ((((floor_cell & 0xFu) << 1) << 1) << 1 & 0xFFu);
	ram.floor_cell_probe = ram.floor_cell_here & 0x30u;
	object->attributes = (object->attributes & 0xCFu) | ram.floor_cell_probe;
	if ((uint16_t)object->x_speed == 0u && (uint16_t)object->y_speed == 0u)
	{
		ram.floor_cell_ahead = object->next_floor_cell;
		return ADDRESS(check_floor_ahead(object, OBJECT(object_2)));
	}
	floor_ahead(object, &cell, &no_floor);
	floor_cell = (uint8_t)(cell >> 8);
	ram.floor_cell_ahead = floor_cell;
	object->next_floor_cell = floor_cell;
	if (floor_cell != ram.floor_cell_here)
		return ADDRESS(check_floor_ahead(object, OBJECT(object_2)));
	object->blocked &= 0xEFu;
	return object_2;
}

/* Checks the floor where the object is going: before a step it notes the step's level and the way it met
   it (front, back, left, right) and stops, and notes whether its target is beyond it; before a gap or a
   wall it stops (sliding along one way first when it was already looking for a way round). */
struct object *check_floor_ahead(struct object *object, struct object *object_2)
{
	uint32_t no_floor = 0;
	uint8_t blocked = 0, floor_cell = 0;
	uint16_t cell = 0;
	uint16_t step_height = 0, floor_z = 0;

	if ((int8_t)ram.floor_cell_ahead >= 0)
	{
		floor_ahead_y(object, &cell, &no_floor);
		floor_cell = (uint8_t)(cell >> 8);
		ram.floor_cell_probe = floor_cell;
		if (((floor_cell ^ ram.floor_cell_here) & 0xFu) == 0u)
		{
			floor_ahead_x(object, &cell, &no_floor);
			floor_cell = (uint8_t)(cell >> 8);
			ram.floor_cell_probe = floor_cell;
			if (((floor_cell ^ ram.floor_cell_here) & 0xFu) != 0u)
			{
				object->enemy.step_level = ram.floor_cell_probe & 0xFu;
				if ((int8_t)(uint8_t)(object->x_speed >> 8u) >= 0)
					blocked = 0x83u;
				else
					blocked = 0x82u;
			}
			else
			{
				if (((ram.floor_cell_ahead ^ ram.floor_cell_here) & 0xFu) == 0u || ((uint16_t)object->x_speed == 0u && (uint16_t)object->y_speed == 0u))
					return object_2;
				floor_cell = ram.floor_cell_ahead;
				object->enemy.step_level = floor_cell & 0xFu;
				if ((int8_t)(uint8_t)(object->y_speed >> 8u) >= 0)
					blocked = 0x81u;
				else
					blocked = 0x80u;
			}
		}
		else
		{
			floor_cell = ram.floor_cell_probe;
			object->enemy.step_level = floor_cell & 0xFu;
			if ((int8_t)(uint8_t)(object->y_speed >> 8u) >= 0)
				blocked = 0x81u;
			else
				blocked = 0x80u;
		}
	}
	else
	{
		floor_cell = object->blocked;
		if ((floor_cell & 0x10u) == 0u)
		{
			object->blocked = floor_cell | 0x88u;
			object->x_speed = 0;
			object->y_speed = 0;
			return object_2;
		}
		floor_ahead_x(object, &cell, &no_floor);
		floor_cell = (uint8_t)(cell >> 8);
		ram.floor_cell_probe = floor_cell;
		if ((int8_t)floor_cell < 0)
		{
			floor_ahead_y(object, &cell, &no_floor);
			floor_cell = (uint8_t)(cell >> 8);
			ram.floor_cell_probe = floor_cell;
			if ((int8_t)floor_cell < 0)
			{
				object->blocked = floor_cell | 0x88u;
				object->x_speed = 0;
				object->y_speed = 0;
				return object_2;
			}
			object->x_speed = 0;
			ram.floor_cell_ahead = floor_cell;
			if (((floor_cell ^ ram.floor_cell_here) & 0xFu) == 0u)
				return object_2;
			floor_cell = ram.floor_cell_probe;
			object->enemy.step_level = floor_cell & 0xFu;
			if ((int8_t)(uint8_t)(object->y_speed >> 8u) >= 0)
				blocked = 0x81u;
			else
				blocked = 0x80u;
		}
		else
		{
			object->y_speed = 0;
			ram.floor_cell_ahead = floor_cell;
			if (((floor_cell ^ ram.floor_cell_here) & 0xFu) == 0u)
				return object_2;
			object->enemy.step_level = ram.floor_cell_probe & 0xFu;
			if ((int8_t)(uint8_t)(object->x_speed >> 8u) >= 0)
				blocked = 0x83u;
			else
				blocked = 0x82u;
		}
	}
	blocked |= object->blocked;
	object->blocked = blocked;
	if ((blocked & 0x40u) != 0u)
	{
		object->blocked = blocked & 0xEFu;
		step_height = (uint32_t)object->enemy.step_level << 3;
		if (object->z <= step_height)
		{
			object->x_speed = 0;
			object->y_speed = 0;
			return object_2;
		}
		return object_2;
	}
	object_2 = OBJECT(object->target);
	floor_z = object_2->floor_z;
	if (floor_z != object->floor_z)
	{
		object->x_speed = 0;
		object->y_speed = 0;
		object->blocked |= 0x20u;
		return object_2;
	}
	blocked = object->blocked;
	if ((blocked & 0x10u) != 0u)
	{
		blocked |= 0x20u;
		object->blocked = blocked;
	}
	object->blocked = blocked | 0x10u;
	object->x_speed = 0;
	object->y_speed = 0;
	return object_2;
}

/* When the floor check stopped the enemy on the ground at a step it means to take (its target is on
   another floor, or it met the step twice): starts climbing it (state 5), up when the step is higher
   than its floor, hopping down otherwise, the way it met it. */
void enemy_start_climbing(struct object *object)
{
	uint8_t blocked_bits = 0;
	uint8_t blocked = 0;
	uint16_t step_height = 0;

	if ((object->blocked & 0x40u) == 0u)
	{
		blocked = object->blocked;
		blocked_bits = blocked;
		if ((int8_t)blocked < 0 && (blocked_bits & 8u) == 0u && (blocked_bits & 0x20u) != 0u)
		{
			step_height = (uint32_t)object->enemy.step_level << 3;
			if (step_height <= object->floor_z)
				object->blocked |= 4u;
			object->action = object->blocked & 7u;
			object->action_step = 0u;
			object->state = 5u;
		}
	}
}
