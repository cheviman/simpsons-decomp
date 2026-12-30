/**
 *    Name:        enemies/enemy_targets.c
 *    Description: the nearest player, the direction and distance to it, the attack ranges, the random number
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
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
	int16_t distance = 0, x_distance = 0;
	struct object *object_2 = NULL, *target = NULL;
	uint8_t slots_left = 0;

	if (ram.stage_player_count == 0u)
	{
		target = OBJECT(ram.nearest_player_found);
		object->target = ADDRESS(target);
		return target;
	}
	object_2 = OBJECT_NUMBER(0);
	ram.nearest_player_distance = 0x7FFFu;
	for (slots_left = 4u; slots_left != 0u; slots_left--)
	{
		if (object_2->flags != OBJECT_FREE)
		{
			distance = object->x - object_2->x;
			if (distance < 0)
				distance = -distance;
			x_distance = distance;
			distance = object->y - object_2->y;
			if (distance < 0)
				distance = -distance;
			distance += x_distance;
			if ((uint16_t)distance < ram.nearest_player_distance)
			{
				ram.nearest_player_distance = distance;
				ram.nearest_player_found = ADDRESS(object_2);
			}
		}
		object_2 = AFTER(object_2, 2);
	}
	target = OBJECT(ram.nearest_player_found);
	object->target = ADDRESS(target);
	return target;
}

/* A random number for the enemies' choices: the frame's random number added to the last one. */
uint8_t enemy_random(void)
{
	ram.enemy_random_number += ram.random_number;
	return ram.enemy_random_number;
}

/* Measures the enemy's distance to its target in x and in depth, the direction to it in eighths of a
   turn, and whether it stands close behind a target that faces away. */
void enemy_look_at_target(struct object *object, struct object *target)
{
	int16_t dx = 0, dy = 0;

	ram.target_left_bit = 0u;
	object->target_direction = 0u;
	dx = target->x - object->x;
	if (dx >= 0)
		object->target_dx = dx;
	else
	{
		object->target_dx = -dx;
		object->target_direction = 0x40u;
		ram.target_left_bit = 0x40u;
	}
	dy = target->y - object->y;
	if (dy >= 0)
		object->target_dy = dy;
	else
	{
		object->target_dy = -dy;
		object->target_direction ^= 0xC0u;
	}
	if ((object->target_direction & 0x40u) != 0u)
	{
		if (object->target_dy <= object->target_dx)
			object->target_direction |= 0x20u;
	}
	else
	{
		if (object->target_dx < object->target_dy)
		{
			object->target_direction |= 0x20u;
			if ((int8_t)((ram.target_left_bit ^ target->attributes) << 1) >= 0)
			{
				if (object->target_dy < 8u)
				{
					if (object->target_dx < 0x40u)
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
	if ((int8_t)((ram.target_left_bit ^ target->attributes) << 1) >= 0)
	{
		if (object->target_dy < 8u)
		{
			if (object->target_dx < 0x40u)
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
void enemy_find_attack_range(struct object *object, const struct attack_range **p_range, uint8_t *p_distance_high, uint32_t *p_in_range)
{
	const struct attack_range *range = *p_range;
	uint32_t in_range = 0;
	uint8_t distance_high = 0, x_distance = 0, distance_high_2 = 0, target_dx = 0, target_dy = 0;

	target_dx = object->target_dx >> 8;
	if (target_dx >= 1u)
	{
		in_range = 0u;
		distance_high_2 = target_dx;
	}
	else
	{
		target_dy = object->target_dy >> 8;
		if (target_dy >= 1u)
		{
			in_range = 0u;
			distance_high_2 = target_dy;
		}
		else
		{
			distance_high = 4u;
			for (;;)
			{
				if (range->most_dy < (uint8_t)object->target_dy)
				{
					in_range = 0u;
					distance_high_2 = distance_high;
					break;
				}
				x_distance = object->target_dx;
				if (x_distance < range->least_dx || range->most_dx < x_distance)
				{
					range++;
					distance_high--;
					if (distance_high != 0u)
						continue;
					in_range = 0u;
					distance_high_2 = distance_high;
					break;
				}
				in_range = 1u;
				distance_high_2 = range->chance;
				break;
			}
		}
	}
	*p_range = range;
	*p_distance_high = distance_high_2;
	*p_in_range = in_range;
}
