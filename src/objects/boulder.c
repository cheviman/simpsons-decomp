/**
 *    Name:        objects/boulder.c
 *    Description: stage 5's gorge: the falling boulders and the rocks
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Sets a boulder up, hidden: whether it bounces away, its floor height and its wait, by its spawn's
   state. */
void boulder_start(struct object *object)
{
	uint32_t no_floor = 0;
	uint8_t cell = 0;
	const struct boulder_drop *boulder_drop = NULL;

	vector_object_setup(object, boulder_setup);
	object->flags = OBJECT_HIDDEN;
	object->shadow_player = OF_NO_PLAYER;
	object->boulder.wait_count = object->parameter;
	boulder_drop = &boulder_drops[(uint8_t)object->boulder.wait_count];
	object->parameter = boulder_drop->bounces;
	object->floor_z = (object->floor_z & 0xFF00u) | boulder_drop->floor;
	object->timer = boulder_drop->wait;
	object->zoom_x = 0x40u;
	object->zoom_y = 0x40u;
	vector_floor_at_offset(object, 0u, &cell, &no_floor);
	if ((cell & 0x80u) == 0u)
		object->floor_z = (object->floor_z & 0xFF00u) | ((cell & 0xFu) << 3);
	object->state++;
}

/* Waits, showing the boulder 16 frames before it falls; a boulder with state bit 7 falls in front. */
void boulder_wait(struct object *object)
{
	if (--object->timer != 0u)
	{
		if (object->boulder.wait_count >= 0 && object->timer == 0x10u)
		{
			object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
			object->animation_flags = ANIMATION_DRAW_NOW;
		}
		return;
	}
	if (object->boulder.wait_count >= 0)
	{
		object->timer = 0x60u;
		object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_1;
		object->state++;
		return;
	}
	object->timer = 0x60u;
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_2;
	object->flags = OBJECT_SHOWN;
	object->state = BOULDER_FALL_IN_FRONT;
}

/* The boulder falls; on landing, with a sound, it bounces, far into the distance or a little, by its
   parameter. */
void boulder_fall(struct object *object)
{
	object->z_speed -= 0x30u;
	if (vector_check_landing(object) == 0u)
	{
		boulder_hurt(object);
		return;
	}
	object->state++;
	vector_queue_sound(SOUND_CRASH);
	if (object->parameter == 0u)
	{
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
		object->y_speed = -0x80;
		object->z_speed = 0x200;
		boulder_hurt(object);
		return;
	}
	object->y_speed = -0x300;
	object->z_speed = 0x400;
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_ZOOMED | OBJECT_IN_AIR;
	boulder_hurt(object);
}

/* Hurts the players and the enemies it touches on alternate frames. */
void boulder_hurt(struct object *object)
{
	if ((ram.frame_count & 1u) == 0u)
	{
		object->flags |= OBJECT_HITTABLE;
		object->attack = HIT_KNOCK_UP;
		return;
	}
	object->flags &= ~OBJECT_HITTABLE;
	object->attack = HIT_KNOCK_BACK;
	check_hits_with_enemies(object);
}

/* Bounces along (shrinking into the distance for one that bounces away) until it falls off the floor. */
void boulder_bounce(struct object *object)
{
	uint32_t no_floor = 0;
	uint8_t cell = 0, z_speed_high = 0, smaller_zoom = 0;
	int16_t dropping_z_speed = 0;

	object->flags = OBJECT_FREE;
	if (object->parameter != 0u)
	{
		object->flags = OBJECT_ZOOMED;
		smaller_zoom = object->zoom_x - 1u;
		if (smaller_zoom >= 0x20u)
		{
			object->zoom_x = smaller_zoom;
			object->zoom_y = smaller_zoom;
		}
	}
	vector_floor_at_offset(object, 0u, &cell, &no_floor);
	if ((cell & 0x80u) != 0u)
	{
		if (object->y < 0x40u)
			object->y_speed = 0;
		object->floor_z &= 0xFF00u;
		object->flags |= OBJECT_SHOWN;
		if (--object->timer != 0u)
		{
			dropping_z_speed = object->z_speed - 0x20u;
			z_speed_high = dropping_z_speed >> 8;
			object->z_speed = dropping_z_speed;
			if (dropping_z_speed >= 0 || z_speed_high >= 0xFCu)
				return;
			object->z_speed = (object->z_speed & 0xFFu) | 0xFC00u;
			return;
		}
		vector_queue_sound(SOUND_CRASH);
		object->flags = OBJECT_FREE;
		return;
	}
	object->floor_z = (object->floor_z & 0xFF00u) | ((cell & 0xFu) << 3);
	object->flags |= OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_IN_AIR;
	object->z_speed -= 0x20u;
	if (vector_check_landing(object) == 0u)
	{
		boulder_hurt(object);
		return;
	}
	vector_queue_sound(SOUND_CRASH);
	object->y_speed = -0x100;
	object->z_speed = 0x200;
	boulder_hurt(object);
}

/* The boulder falls past the floor, growing as if coming towards the screen, and goes away with a sound. */
void boulder_fall_in_front(struct object *object)
{
	uint8_t zoom = 0;
	int16_t z_speed = 0, z = 0;

	z = object->z;
	if (z < 0 && (uint16_t)z < 0xFF80)
	{
		vector_queue_sound(SOUND_CRASH);
		object->flags = OBJECT_FREE;
		return;
	}
	if (--object->timer < 0x20u)
	{
		object->flags = OBJECT_SHOWN | OBJECT_ZOOMED;
		zoom = object->zoom_x + 2u;
		if (zoom < 0x80u)
		{
			object->zoom_x = zoom;
			object->zoom_y = zoom;
		}
	}
	z_speed = object->z_speed - 0x20u;
	object->z_speed = z_speed;
	if (z_speed >= 0 || (uint16_t)z_speed >> 8 >= 0xFCu)
		return;
	object->z_speed = (object->z_speed & 0xFFu) | 0xFC00u;
}

/* Sets a rock up; the first rock also gives each of the four players a new pose animation. */
void gorge_rock_start(struct object *object)
{
	vector_object_setup(object, gorge_rock_setup);
	if (object->parameter == 0u)
	{
		OBJECT_NUMBER(0)->player.pose_animation = 0x97u;
		OBJECT_NUMBER(2)->player.pose_animation = 0x97u;
		OBJECT_NUMBER(4)->player.pose_animation = 0x97u;
		OBJECT_NUMBER(6)->player.pose_animation = 0x97u;
	}
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_1;
	object->state++;
}

/* Waits until something hits the rock, then starts its breaking animation. */
void gorge_rock_wait_hit(struct object *object)
{
	if ((object->flags & OBJECT_WAS_HIT) != 0u)
	{
		object->flags = OBJECT_SHOWN;
		object->animation = ANIMATION_RESTART | 1u;
		object->timer = 0x40u;
		object->state++;
	}
}

/* Takes the rock away when its breaking animation ends. */
void gorge_rock_break_end(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
		object->flags = OBJECT_FREE;
}
