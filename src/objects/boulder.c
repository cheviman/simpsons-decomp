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

/* Runs a rock of stage 5's gorge that breaks when hit. */
void gorge_rock_update(struct object *object, uint8_t state)
{
	switch (state & 0x7F)
	{
	case GORGE_ROCK_START:
		gorge_rock_start(object);
		break;
	case GORGE_ROCK_WAIT_HIT:
		gorge_rock_wait_hit(object);
		break;
	case GORGE_ROCK_BREAK_END:
		gorge_rock_break_end(object);
		break;
	}
	remove_off_screen(object, false);
}

/* Runs a boulder of stage 5's gorge that falls and bounces through the stage. */
void boulder_update(struct object *object, uint8_t state)
{
	switch (state & 0x7F)
	{
	case BOULDER_START:
		boulder_start(object);
		break;
	case BOULDER_WAIT:
		boulder_wait(object);
		break;
	case BOULDER_FALL:
		boulder_fall(object);
		break;
	case BOULDER_BOUNCE:
		boulder_bounce(object);
		break;
	case BOULDER_FALL_IN_FRONT:
		boulder_fall_in_front(object);
		break;
	}
	remove_off_screen(object, false);
}

/* Sets a boulder up, hidden: whether it bounces away, its floor height and its wait, by its spawn's
   state. */
void boulder_start(struct object *object)
{
	start_object_from_setup(object, boulder_setup);
	object->flags = OBJECT_HIDDEN;
	object->shadow_player = OF_NO_PLAYER;
	object->boulder.wait_count = object->parameter;
	const struct boulder_drop *boulder_drop = &boulder_drops[(uint8_t)object->boulder.wait_count];
	object->parameter = boulder_drop->bounces;
	LOW_BYTE(object->floor_z) = boulder_drop->floor;
	object->timer = boulder_drop->wait;
	object->zoom_x = NORMAL_SIZE;
	object->zoom_y = NORMAL_SIZE;
	uint8_t cell = floor_at_offset(object, 0);
	if (!(cell & 0x80))
		LOW_BYTE(object->floor_z) = (cell & 0xF) << 3;
	object->state++;
}

/* Waits, showing the boulder 16 frames before it falls; a boulder with state bit 7 falls in front. */
void boulder_wait(struct object *object)
{
	if (--object->timer != 0)
	{
		if (object->boulder.wait_count >= 0 && object->timer == 16)
		{
			object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
			object->animation_flags = ANIMATION_DRAW_NOW;
		}
		return;
	}
	if (object->boulder.wait_count >= 0)
	{
		object->timer = 96;
		object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_1;
		object->state++;
		return;
	}
	object->timer = 96;
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_2;
	object->flags = OBJECT_SHOWN;
	object->state = BOULDER_FALL_IN_FRONT;
}

/* The boulder falls; on landing, with a sound, it bounces, far into the distance or a little, by its
   parameter. */
void boulder_fall(struct object *object)
{
	object->z_speed -= PIXELS(3) / 16;
	if (!land_if_falling(object))
	{
		boulder_hurt(object);
		return;
	}
	object->state++;
	queue_sound(SOUND_CRASH);
	if (object->parameter == 0)
	{
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
		object->y_speed = -PIXELS(1) / 2;
		object->z_speed = PIXELS(2);
	}
	else
	{
		object->y_speed = -PIXELS(3);
		object->z_speed = PIXELS(4);
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_ZOOMED | OBJECT_IN_AIR;
	}
	boulder_hurt(object);
}

/* Hurts the players and the enemies it touches on alternate frames. */
void boulder_hurt(struct object *object)
{
	if (!(ram.frame_count & 1))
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
	object->flags = OBJECT_FREE;
	if (object->parameter != 0)
	{
		object->flags = OBJECT_ZOOMED;
		uint8_t smaller_zoom = object->zoom_x - 1;
		if (smaller_zoom >= NORMAL_SIZE / 2)
		{
			object->zoom_x = smaller_zoom;
			object->zoom_y = smaller_zoom;
		}
	}
	uint8_t cell = floor_at_offset(object, 0);
	if (cell & 0x80)
	{
		if (object->y < 64u)
			object->y_speed = 0;
		object->floor_z &= 0xFF00;
		object->flags |= OBJECT_SHOWN;
		if (--object->timer != 0)
		{
			int16_t dropping_z_speed = object->z_speed - PIXELS(1) / 8;
			uint8_t z_speed_high = dropping_z_speed >> 8;

			object->z_speed = dropping_z_speed;
			if (dropping_z_speed >= 0 || z_speed_high >= 252)
				return;
			HIGH_BYTE(object->z_speed) = 0xFC;
			return;
		}
		queue_sound(SOUND_CRASH);
		object->flags = OBJECT_FREE;
		return;
	}
	LOW_BYTE(object->floor_z) = (cell & 0xF) << 3;
	object->flags |= OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_IN_AIR;
	object->z_speed -= PIXELS(1) / 8;
	if (land_if_falling(object))
	{
		queue_sound(SOUND_CRASH);
		object->y_speed = -PIXELS(1);
		object->z_speed = PIXELS(2);
	}
	boulder_hurt(object);
}

/* The boulder falls past the floor, growing as if coming towards the screen, and goes away with a sound. */
void boulder_fall_in_front(struct object *object)
{
	int16_t z = object->z;

	if (z < 0 && (uint16_t)z < 0xFF80)
	{
		queue_sound(SOUND_CRASH);
		object->flags = OBJECT_FREE;
		return;
	}
	if (--object->timer < 32)
	{
		object->flags = OBJECT_SHOWN | OBJECT_ZOOMED;
		uint8_t zoom = object->zoom_x + 2;
		if (zoom < NORMAL_SIZE * 2)
		{
			object->zoom_x = zoom;
			object->zoom_y = zoom;
		}
	}
	int16_t z_speed = object->z_speed - PIXELS(1) / 8;
	object->z_speed = z_speed;
	if (z_speed >= 0 || ((uint16_t)z_speed >> 8) >= 252)
		return;
	HIGH_BYTE(object->z_speed) = 0xFC;
}

/* Sets a rock up; the first rock also gives each of the four players a new pose animation. */
void gorge_rock_start(struct object *object)
{
	start_object_from_setup(object, gorge_rock_setup);
	if (object->parameter == 0)
	{
		OBJECT_NUMBER(0)->player.pose_animation = ANIMATION_RESTART | 23;
		OBJECT_NUMBER(2)->player.pose_animation = ANIMATION_RESTART | 23;
		OBJECT_NUMBER(4)->player.pose_animation = ANIMATION_RESTART | 23;
		OBJECT_NUMBER(6)->player.pose_animation = ANIMATION_RESTART | 23;
	}
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_1;
	object->state++;
}

/* Waits until something hits the rock, then starts its breaking animation. */
void gorge_rock_wait_hit(struct object *object)
{
	if (object->flags & OBJECT_WAS_HIT)
	{
		object->flags = OBJECT_SHOWN;
		object->animation = ANIMATION_RESTART | 1;
		object->timer = 64;
		object->state++;
	}
}

/* Takes the rock away when its breaking animation ends. */
void gorge_rock_break_end(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
		object->flags = OBJECT_FREE;
}
