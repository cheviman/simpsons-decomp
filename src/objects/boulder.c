/**
 *    Name:        objects/boulder.c
 *    Description: stage 5's gorge: the falling boulders and the rocks
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Sets a boulder up, hidden: whether it bounces away, its floor height and its wait, by its spawn's
   state. */
uint16_t boulder_start(struct object *object)
{
	uint32_t negative = 0;
	uint8_t cell = 0, drop_number = 0;
	uint16_t boulder_drop = 0, floor_cell = 0, setup = 0;
	uint8_t parameter = 0, wait = 0, state = 0;
	uint16_t bounces = 0;

	setup = boulder_setup_ADDRESS;
	vector_object_setup(object, setup);
	object->flags = 4u;
	object->shadow_player = 0x40u;
	parameter = object->parameter;
	drop_number = parameter;
	object->boulder.wait_count = drop_number;
	boulder_drop = boulder_drops_ADDRESS + (int8_t)(((uint32_t)drop_number << 1) << 1);
	bounces = (((uint32_t)BOULDER_DROP(boulder_drop)->bounces << 8u) | BOULDER_DROP(boulder_drop)->floor);
	object->parameter = bounces >> 8;
	object->floor_z = (object->floor_z & 0xFF00u) | (bounces & 0xFFu);
	wait = BOULDER_DROP(boulder_drop)->wait;
	object->timer = wait;
	object->zoom_x = 0x40u;
	object->zoom_y = 0x40u;
	floor_cell = 0u;
	vector_floor_at_offset(object, &floor_cell, &negative);
	cell = (uint8_t)(floor_cell >> 8);
	if ((int8_t)cell >= 0)
		object->floor_z = (object->floor_z & 0xFF00u) | ((((cell & 0xFu) << 1) << 1) << 1 & 0xFFu);
	state = object->state;
	object->state = state + 1u;
	return boulder_drop;
}

/* Waits, showing the boulder 16 frames before it falls; a boulder with state bit 7 falls in front. */
void boulder_wait(struct object *object)
{
	uint8_t timer = 0, wait_count = 0, timer_2 = 0, wait_count_2 = 0, attributes = 0, state = 0, attributes_2 = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
	{
		wait_count = object->boulder.wait_count;
		if ((int8_t)wait_count >= 0)
		{
			timer_2 = object->timer;
			if (timer_2 == 0x10u)
			{
				object->flags = 0x88u;
				object->animation_flags = 0x80u;
			}
		}
		return;
	}
	wait_count_2 = object->boulder.wait_count;
	if ((int8_t)wait_count_2 >= 0)
	{
		object->timer = 0x60u;
		attributes = object->attributes;
		object->attributes = (attributes & 0xCFu) | 0x10u;
		state = object->state;
		object->state = state + 1u;
		return;
	}
	object->timer = 0x60u;
	attributes_2 = object->attributes;
	object->attributes = (attributes_2 & 0xCFu) | 0x20u;
	object->flags = 0x80u;
	object->state = 4u;
}

/* Falls; on landing (sound 6500) bounces, far into the distance or a little. */
void boulder_fall(struct object *object)
{
	uint32_t landed = 0;
	uint16_t command = 0;
	uint8_t state = 0, parameter = 0;
	uint16_t z_speed = 0;

	z_speed = object->z_speed;
	object->z_speed = z_speed - 0x30u;
	landed = vector_check_landing(object);
	if (landed == 0u)
	{
		boulder_hurt(object);
		return;
	}
	state = object->state;
	object->state = state + 1u;
	command = 0x6500u;
	vector_queue_sound(command);
	parameter = object->parameter;
	if (parameter == 0u)
	{
		object->flags = 0xC0u;
		object->y_speed = -0x80;
		object->z_speed = 0x200;
		boulder_hurt(object);
		return;
	}
	object->y_speed = -0x300;
	object->z_speed = 0x400;
	object->flags = 0xD8u;
	boulder_hurt(object);
}

/* Hurts the players and the enemies it touches on alternate frames. */
void boulder_hurt(struct object *object)
{
	if (((uint8_t)ram.frame_count & 1u) == 0u)
	{
		object->flags |= 0x40u;
		object->attack = 0xAu;
		return;
	}
	object->flags &= 0xBFu;
	object->attack = 0x14u;
	check_hits_with_enemies(object);
}

/* Bounces along (shrinking into the distance for one that bounces away) until it falls off the floor. */
void boulder_bounce(struct object *object)
{
	uint32_t negative = 0, landed = 0;
	uint8_t cell = 0, new_zoom_x = 0, new_zoom_y = 0, z_speed_high = 0;
	uint16_t command = 0, floor_cell = 0;
	uint8_t parameter = 0, timer = 0;
	uint16_t zoom_x = 0, smaller_zoom = 0, boulder_y = 0, z_speed = 0, dropping_z_speed = 0, kept_z_speed = 0, z_speed_2 = 0, next_z_speed = 0;
	uint32_t zoom_x_halfword = 0;

	object->flags = 0u;
	parameter = object->parameter;
	if (parameter != 0u)
	{
		object->flags = 0x10u;
		zoom_x = (((uint32_t)object->zoom_x << 8u) | object->zoom_y);
		smaller_zoom = zoom_x - 0x101u;
		new_zoom_y = (uint8_t)smaller_zoom;
		new_zoom_x = (uint8_t)(smaller_zoom >> 8);
		if ((uint16_t)(((uint32_t)new_zoom_x << 8) | (new_zoom_y & 0xFFu)) >= 0x2020u)
		{
			zoom_x_halfword = ((uint32_t)new_zoom_x << 8) | (new_zoom_y & 0xFFu);
			object->zoom_x = (uint8_t)(zoom_x_halfword >> 8u);
			object->zoom_y = (uint8_t)zoom_x_halfword;
		}
	}
	floor_cell = 0u;
	vector_floor_at_offset(object, &floor_cell, &negative);
	cell = (uint8_t)(floor_cell >> 8);
	if ((int8_t)cell < 0)
	{
		boulder_y = object->y;
		if (boulder_y < 0x40u)
			object->y_speed = 0;
		object->floor_z &= 0xFF00u;
		object->flags |= 0x80u;
		timer = object->timer;
		object->timer = timer - 1u;
		if (timer != 1u)
		{
			z_speed = object->z_speed;
			dropping_z_speed = z_speed - 0x20u;
			z_speed_high = (uint8_t)(dropping_z_speed >> 8);
			kept_z_speed = ((uint32_t)z_speed_high << 8) | (dropping_z_speed & 0xFFu);
			object->z_speed = kept_z_speed;
			if ((int16_t)kept_z_speed >= 0 || z_speed_high >= 0xFCu)
				return;
			object->z_speed = (object->z_speed & 0xFFu) | 0xFC00u;
			return;
		}
		command = 0x6500u;
		vector_queue_sound(command);
		object->flags = 0u;
		return;
	}
	object->floor_z = (object->floor_z & 0xFF00u) | ((((cell & 0xFu) << 1) << 1) << 1 & 0xFFu);
	object->flags |= 0xC8u;
	z_speed_2 = object->z_speed;
	next_z_speed = z_speed_2 - 0x20u;
	object->z_speed = next_z_speed;
	landed = vector_check_landing(object);
	if (landed == 0u)
	{
		boulder_hurt(object);
		return;
	}
	command = 0x6500u;
	vector_queue_sound(command);
	object->y_speed = -0x100;
	object->z_speed = 0x200;
	boulder_hurt(object);
}

/* Falls past the floor growing bigger, as if towards the screen, and goes away with sound 6500. */
void boulder_fall_in_front(struct object *object)
{
	uint16_t command = 0, height = 0, z_speed = 0, zoom_x = 0;
	uint8_t timer = 0, timer_2 = 0;
	uint16_t z = 0, zoom_x_2 = 0, z_speed_2 = 0;

	z = object->z;
	height = z;
	if ((int16_t)z < 0 && height < 0xFF80u)
	{
		command = 0x6500u;
		vector_queue_sound(command);
		object->flags = 0u;
		return;
	}
	timer = object->timer;
	object->timer = timer - 1u;
	timer_2 = object->timer;
	if ((uint16_t)((uint32_t)timer_2 << 8) >> 8 < 0x20u)
	{
		object->flags = 0x90u;
		zoom_x_2 = (((uint32_t)object->zoom_x << 8u) | object->zoom_y);
		zoom_x = zoom_x_2 + 0x202u;
		if (zoom_x < 0x8080u)
		{
			object->zoom_x = (uint8_t)(zoom_x >> 8u);
			object->zoom_y = (uint8_t)zoom_x;
		}
	}
	z_speed_2 = object->z_speed;
	z_speed = z_speed_2 - 0x20u;
	object->z_speed = z_speed;
	if ((int16_t)z_speed >= 0 || z_speed >> 8 >= 0xFCu)
		return;
	object->z_speed = (object->z_speed & 0xFFu) | 0xFC00u;
}

/* Sets a rock up; the first also sets the four players' field 44 to 97. */
uint16_t gorge_rock_start(struct object *object)
{
	uint16_t setup = 0;
	uint8_t parameter = 0, attributes = 0, state = 0;

	setup = gorge_rock_setup_ADDRESS;
	vector_object_setup(object, setup);
	parameter = object->parameter;
	if (parameter == 0u)
	{
		OBJECT_NUMBER(0)->player.pose_animation = 0x97u;
		OBJECT_NUMBER(2)->player.pose_animation = 0x97u;
		OBJECT_NUMBER(4)->player.pose_animation = 0x97u;
		OBJECT_NUMBER(6)->player.pose_animation = 0x97u;
	}
	attributes = object->attributes;
	object->attributes = (attributes & 0xCFu) | 0x10u;
	state = object->state;
	object->state = state + 1u;
	return setup;
}

/* Waits until something hits the rock, then starts its breaking animation. */
void gorge_rock_wait_hit(struct object *object)
{
	uint8_t state = 0;

	if ((object->flags & 0x20u) != 0u)
	{
		object->flags = 0x80u;
		object->animation = 0x81u;
		object->timer = 0x40u;
		state = object->state;
		object->state = state + 1u;
	}
}

/* Takes the rock away when its breaking animation ends. */
void gorge_rock_break_end(struct object *object)
{
	uint8_t animation_flags = 0;

	animation_flags = object->animation_flags;
	if (animation_flags & 1u)
		object->flags = 0u;
}
