/**
 *    Name:        enemies/hurt.c
 *    Description: the hit reaction of the enemies with their own hit animations, and the plain goon they turn into
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Turns the knocked enemy into a plain goon lying on the ground, which then gets up and fights on. */
void enemy_hurt_become_goon(struct object *object)
{
	object->enemy_hurt.kept_attributes = object->attributes;
	enemy_become_goon(object);
	object->animation = ANIMATION_RESTART | 0xDu;
	object->timer = 0x18u;
	object->state = 4u;
	object->action = 4u;
	object->action_step = 0u;
}

/* Starts the reaction to a hit: the hit's sound and the hit animation of its action; a flinch for
   actions 0 and 1, else knocked up and away from the hitter; with no vitality left, the defeat. */
void enemy_hurt_start(struct object *object)
{
	uint8_t reaction = 0;
	const uint8_t *animations = NULL;
	struct object *hitter = NULL;

	queue_sound(SOUND_HIT);
	if (object->vitality == 0u)
	{
		object->action_step = ENEMY_HURT_FALL_DEFEATED;
		enemy_hurt_fall_defeated(object);
		return;
	}
	animations = hit_animations;
	reaction = object->action;
	if (reaction < 2u)
	{
		object->action_step++;
		object->animation = animations[reaction] | ANIMATION_RESTART;
		object->x_speed = 0;
		object->y_speed = 0;
		return;
	}
	object->animation = animations[reaction] | ANIMATION_RESTART;
	object->y_speed = 0;
	object->z_speed = 0x400;
	object->x_speed = -0x200;
	hitter = OBJECT(object->hit_by);
	if (hitter->x_speed < 0)
	{
		object->action_step = ENEMY_HURT_FALL;
		return;
	}
	if (hitter->x_speed == 0u)
	{
		if (hitter->x < object->x)
			object->x_speed = -object->x_speed;
		object->action_step = ENEMY_HURT_FALL;
		return;
	}
	object->x_speed = -object->x_speed;
	object->action_step = ENEMY_HURT_FALL;
}

/* Once the hit animation has run, gives the enemy its hit box back and sends it back to its state 2. */
void enemy_hurt_recover(struct object *object)
{
	if ((object->animation_flags & ANIMATION_ENDED) == 0u)
		return;
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	set_hit_box(object, DATA_OF(ENEMY_DATA(object), struct hit_box, object->hit_box));
	object->state = ENEMY_THINK;
	object->timer = 0u;
}

/* Lets the defeated enemy fall; once it lands it lies down. */
void enemy_hurt_fall_defeated(struct object *object)
{
	if (apply_gravity(object))
	{
		object->x_speed = 0;
		object->y_speed = 0;
		object->animation = ANIMATION_RESTART | 8u;
		object->action_step++;
	}
}

/* Keeps the defeated enemy lying until its animation is over, with its sound on the marked frame; then
   it gets up as a plain goon, or (field vanishes) it starts to blink out. */
void enemy_hurt_lie_defeated(struct object *object)
{
	uint16_t frame_sound = 0;

	if ((object->animation_flags & ANIMATION_ENDED) == 0u)
	{
		if ((object->animation_flags & ANIMATION_MARK) != 0u)
		{
			frame_sound = object->enemy_hurt.frame_sound;
			if (frame_sound != 0u)
			{
				queue_sound(frame_sound);
				return;
			}
		}
		return;
	}
	if (object->enemy_hurt.vanishes == 0u)
	{
		object->x_speed = 0;
		enemy_hurt_become_goon(object);
		return;
	}
	object->timer = 0x10u;
	object->action_step++;
	if ((object->animation_flags & ANIMATION_MARK) != 0u)
	{
		frame_sound = object->enemy_hurt.frame_sound;
		if (frame_sound != 0u)
		{
			queue_sound(frame_sound);
			return;
		}
	}
}

/* Blinks the defeated enemy out; at the end it is gone and its points scored. */
void enemy_hurt_vanish(struct object *object)
{
	if (--object->timer != 0u)
	{
		object->flags = (object->flags ^ OBJECT_SHOWN) | OBJECT_INVULNERABLE;
		return;
	}
	object->flags = OBJECT_FREE;
	enemy_mark_defeated(object);
}

/* Lets the knocked enemy fall; once it lands it stays down for 16 frames. */
void enemy_hurt_fall(struct object *object)
{
	if (apply_gravity(object))
	{
		object->x_speed = 0;
		object->timer = 0x10u;
		object->action_step++;
	}
}

/* After its time down, the knocked enemy gets up with its hit box back and can be hit again. */
void enemy_hurt_get_up(struct object *object)
{
	if (--object->timer != 0u)
		return;
	set_hit_box(object, DATA_OF(ENEMY_DATA(object), struct hit_box, object->hit_box));
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	object->animation = ANIMATION_RESTART | 0xFu;
	object->action_step = ENEMY_HURT_RECOVER;
}
