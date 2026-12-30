/**
 *    Name:        enemies/enemy_facing.c
 *    Description: an enemy facing its target and its walk animation by direction
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Turns the enemy to face its target, by the direction to it. */
void enemy_face_target(struct object *object)
{
	if (object->target_direction >= 0x40u && object->target_direction < 0xC0u)
		object->attributes |= OBJECT_FACES_LEFT;
	else
		object->attributes &= ~OBJECT_FACES_LEFT;
}

/* Sets the enemy's walk animation toward the front or the back by where its target is, faces it, and
   starts the animation again. */
void enemy_restart_walk_animation(struct object *object)
{
	enemy_walk_animation_by_depth(object);
	object->animation |= ANIMATION_RESTART;
}

/* Picks the enemy's walk animation by where its target is: sideways when level with it in depth, toward
   the front or the back otherwise (changed only when the target moves into another quarter), and faces
   it. */
void enemy_pick_walk_animation(struct object *object)
{
	uint8_t walk_quarter = 0;

	if (object->target_dy < 0x10u)
	{
		object->enemy.walk_quarter = object->target_direction & 0xC0u;
		object->animation = 1u;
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
	if ((object->target_direction & 0x80u) == 0u)
		object->animation = 3u;
	else
		object->animation = 2u;
	enemy_face_target(object);
}

/* Keeps the direction to the target (what the moves compare with to aim again) and picks the walk
   animation. */
void enemy_pick_walk_animation_noting_direction(struct object *object)
{
	object->enemy.aimed_direction = object->target_direction;
	enemy_pick_walk_animation(object);
}
