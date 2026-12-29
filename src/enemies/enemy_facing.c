/**
 *    Name:        enemies/enemy_facing.c
 *    Description: an enemy facing its target and its walk animation by direction
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Turns the enemy to face its target, by the direction to it. */
void enemy_face_target(struct object *object)
{
	uint8_t attributes = 0;

	attributes = object->attributes;
	if ((int8_t)(object->target_direction - 0x40u) >= 0)
		attributes |= 0x40u;
	else
		attributes &= 0xBFu;
	object->attributes = attributes;
}

/* Sets the enemy's walk animation toward the front or the back by where its target is, faces it, and
   starts the animation again. */
void enemy_restart_walk_animation(struct object *object)
{
	enemy_walk_animation_by_depth(object);
	object->animation |= 0x80u;
}

/* Picks the enemy's walk animation by where its target is: sideways when level with it in depth, toward
   the front or the back otherwise (changed only when the target moves into another quarter), and faces
   it. */
void enemy_pick_walk_animation(struct object *object)
{
	uint8_t animation = 0, walk_quarter = 0;
	uint16_t target_dy = 0;

	target_dy = object->target_dy;
	if (target_dy < 0x10u)
	{
		object->enemy.walk_quarter = object->target_direction & 0xC0u;
		animation = 1u;
		object->animation = animation;
		enemy_face_target(object);
		return;
	}
	walk_quarter = object->target_direction & 0xC0u;
	if (walk_quarter != object->enemy.walk_quarter)
	{
		object->enemy.walk_quarter = walk_quarter;
		enemy_walk_animation_by_depth(object);
		return;
	}
	if (object->animation == 1u)
	{
		enemy_walk_animation_by_depth(object);
		return;
	}
}

/* Sets the enemy's walk animation toward the front or the back by where its target is, and faces it. */
void enemy_walk_animation_by_depth(struct object *object)
{
	uint8_t animation = 0;

	if ((int8_t)object->target_direction >= 0)
		animation = 3u;
	else
		animation = 2u;
	object->animation = animation;
	enemy_face_target(object);
}

/* Keeps the direction to the target (what the moves compare with to aim again) and picks the walk
   animation. */
void enemy_pick_walk_animation_noting_direction(struct object *object)
{
	object->enemy.aimed_direction = object->target_direction;
	enemy_pick_walk_animation(object);
}
