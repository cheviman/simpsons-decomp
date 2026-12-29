/**
 *    Name:        enemies/enemy_targets.c
 *    Description: the nearest player, the direction and distance to it, the attack ranges, the random number
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Makes the nearest player in play (by the x and the y distance added) the enemy's target; with no
   players, the last one found. */
struct object *enemy_target_nearest_player(struct object *object)
{
	uint16_t distance = 0;
	struct object *object_2 = NULL, *target = NULL;
	uint8_t slots_left = 0;
	uint16_t x_distance = 0;
	uint8_t slots_before = 0;
	uint16_t dx = 0, dy = 0;

	if (ram.stage_player_count == 0u)
	{
		target = OBJECT(ram.nearest_player_found);
		object->target = ADDRESS(target);
		return target;
	}
	slots_left = 4u;
	object_2 = OBJECT_NUMBER(0);
	ram.nearest_player_distance = 0x7FFFu;
	do
	{
		if (object_2->flags != 0u)
		{
			dx = object->x - object_2->x;
			distance = dx;
			if ((int16_t)dx < 0)
				distance = 0u - distance;
			x_distance = distance;
			dy = object->y - object_2->y;
			distance = dy;
			if ((int16_t)dy < 0)
				distance = 0u - distance;
			distance += x_distance;
			if (distance < ram.nearest_player_distance)
			{
				ram.nearest_player_distance = distance;
				ram.nearest_player_found = ADDRESS(object_2);
			}
		}
		object_2 = AFTER(object_2, 2);
		slots_before = slots_left;
		slots_left = slots_before - 1u;
	} while (slots_before != 1u);
	target = OBJECT(ram.nearest_player_found);
	object->target = ADDRESS(target);
	return target;
}

/* A random number for the enemies' choices: the frame's random number added to the last one. */
uint16_t enemy_random(uint8_t kept_b)
{
	uint8_t value = 0;
	uint16_t roll = 0;

	value = ram.enemy_random_number + ram.random_number;
	ram.enemy_random_number = value;
	roll = (kept_b & 0xFFu) | ((uint32_t)value << 8);
	return roll;
}

/* Measures the enemy's distance to its target in x and in depth, the direction to it in eighths of a
   turn, and whether it stands close behind a target that faces away. */
void enemy_look_at_target(struct object *object, struct object *target)
{
	uint8_t distance_high = 0, distance_low = 0;
	uint16_t target_x = 0, dx = 0, x_distance = 0, target_y = 0, dy = 0, y_distance = 0, target_dx = 0, target_dx_2 = 0, target_dy = 0, target_dx_3 = 0;

	ram.target_left_bit = 0u;
	object->target_direction = 0u;
	target_x = target->x;
	dx = target_x - object->x;
	distance_low = (uint8_t)dx;
	distance_high = (uint8_t)(dx >> 8);
	if ((int16_t)dx >= 0)
		object->target_dx = ((uint32_t)distance_high << 8) | (distance_low & 0xFFu);
	else
	{
		x_distance = 0u - (((uint32_t)distance_high << 8) | (distance_low & 0xFFu));
		object->target_dx = x_distance;
		object->target_direction = 0x40u;
		ram.target_left_bit = 0x40u;
	}
	target_y = target->y;
	dy = target_y - object->y;
	distance_low = (uint8_t)dy;
	distance_high = (uint8_t)(dy >> 8);
	if ((int16_t)dy >= 0)
		object->target_dy = ((uint32_t)distance_high << 8) | (distance_low & 0xFFu);
	else
	{
		y_distance = 0u - (((uint32_t)distance_high << 8) | (distance_low & 0xFFu));
		object->target_dy = y_distance;
		object->target_direction ^= 0xC0u;
	}
	if ((object->target_direction & 0x40u) != 0u)
	{
		target_dx = object->target_dx;
		if (object->target_dy <= target_dx)
			object->target_direction |= 0x20u;
	}
	else
	{
		target_dx_2 = object->target_dx;
		if (target_dx_2 < object->target_dy)
		{
			object->target_direction |= 0x20u;
			if ((int8_t)((uint32_t)(ram.target_left_bit ^ target->attributes) << 1) >= 0)
			{
				target_dy = object->target_dy;
				if (target_dy < 8u)
				{
					target_dx_3 = object->target_dx;
					if (target_dx_3 < 0x40u)
					{
						object->enemy.not_behind_target = 0u;
						return;
					}
				}
			}
			object->enemy.not_behind_target = 0x80u;
			return;
		}
	}
	if ((int8_t)((uint32_t)(ram.target_left_bit ^ target->attributes) << 1) >= 0)
	{
		target_dy = object->target_dy;
		if (target_dy < 8u)
		{
			target_dx_3 = object->target_dx;
			if (target_dx_3 < 0x40u)
			{
				object->enemy.not_behind_target = 0u;
				return;
			}
		}
	}
	object->enemy.not_behind_target = 0x80u;
}

/* Finds the first of its behaviour's 4 attack ranges its target is in (within the range's depth and
   between its least and most x distance): carry set, with the range's chance to attack. */
void enemy_find_attack_range(struct object *object, uint16_t *p_range, uint16_t *p_chance, uint32_t *p_in_range)
{
	uint16_t range = (uint16_t)*p_range;
	uint32_t in_range = *p_in_range;
	uint8_t distance_high = 0, x_distance = 0;
	uint16_t chance = 0;
	uint8_t ranges_before = 0;
	uint16_t target_dx = 0, target_dy = 0;

	target_dx = object->target_dx;
	distance_high = (uint8_t)(target_dx >> 8);
	if ((uint16_t)(((uint32_t)distance_high << 8) | (uint8_t)target_dx) >= 0x100u)
	{
		in_range = 0u;
		chance = (uint32_t)distance_high << 8;
	}
	else
	{
		target_dy = object->target_dy;
		distance_high = (uint8_t)(target_dy >> 8);
		if ((uint16_t)(((uint32_t)distance_high << 8) | (uint8_t)target_dy) >= 0x100u)
		{
			in_range = 0u;
			chance = (uint32_t)distance_high << 8;
		}
		else
		{
			distance_high = 4u;
			for (;;)
			{
				if (ATTACK_RANGE(range)->most_dy < (uint8_t)object->target_dy)
				{
					in_range = 0u;
					chance = (uint32_t)distance_high << 8;
					break;
				}
				x_distance = (uint8_t)object->target_dx;
				if (x_distance < ATTACK_RANGE(range)->least_dx || ATTACK_RANGE(range)->most_dx < x_distance)
				{
					range += 0xCu;
					ranges_before = distance_high;
					distance_high = ranges_before - 1u;
					if (ranges_before != 1u)
						continue;
					in_range = 0u;
					chance = (uint32_t)distance_high << 8;
					break;
				}
				in_range = 1u;
				chance = ((uint32_t)ATTACK_RANGE(range)->chance << 8) | (uint8_t)~x_distance;
				break;
			}
		}
	}
	*p_range = range;
	*p_chance = chance;
	*p_in_range = in_range;
}
