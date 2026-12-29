/**
 *    Name:        objects/hurry_up.c
 *    Description: the HURRY UP that comes for idle players
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Runs the HURRY UP: set up on its first frame, then by its step */
struct object *hurry_up(struct object *object, struct object *child_handlers)
{
	uint16_t player_offset = 0, player_object = 0, camera_x_now = 0;

	if (object->flags == 4u)
	{
		object->hurry_up.step = 0u;
		object->hurry_up.time &= 0xFFu;
		object->flags = 0x80u;
		object->kind = 0xAEu;
		object->animation = 0x80u;
		object->x_speed = 0;
		object->y_speed = 0;
		object->z_speed = 0;
		object->box_width = 0x24u;
		object->box_depth = 0x24u;
		object->box_height = 0x24u;
		object->box_dz = 0x24u;
		object->hurry_up.time = 0x200u;
		player_offset = (ram.random_number & 3u) * 0xC0u;
		player_object = player_offset + ADDRESS(OBJECT_NUMBER(0));
		object->hurry_up.player = player_object;
		object->hurry_up.tries = 0u;
		camera_x_now = ram.camera_x;
		object->hurry_up.scroll_x = camera_x_now;
	}
	switch ((int8_t)(uint8_t)((uint32_t)object->hurry_up.step << 1))
	{
	case 0:
	case 2:
	case 4:
		hurry_up_enter(object);
		return child_handlers;
	case 6:
	case 8:
		return hurry_up_next_player(object);
	case 10:
		return hurry_up_go_to_player(object);
	case 12:
		hurry_up_hit(object);
		return child_handlers;
	case 14:
		hurry_up_vanish(object);
		return child_handlers;
	}
	unreachable();
}

/* Comes in with its sound, keeping pace with the camera */
void hurry_up_enter(struct object *object)
{
	uint16_t command = 0;
	uint16_t camera_speed = 0, against_camera = 0, time = 0;

	object->x = 0x148u;
	object->y = 0x80u;
	object->z = 0x80u;
	camera_speed = ram.camera_y_speed;
	against_camera = 0u - camera_speed;
	object->y_speed = against_camera;
	if (object->animation_flags == 2u)
	{
		command = 0x1F00u;
		vector_queue_sound(command);
	}
	time = object->hurry_up.time;
	object->hurry_up.time = time - 1u;
	if (time == 1u)
	{
		object->hurry_up.step++;
		object->animation = (object->animation + 1u) | 0x80u;
		object->hurry_up.time = 0x140u;
	}
	hurry_up_check_scroll(object);
}

/* Picks the next player in use to go to; leaves after 5 */
struct object *hurry_up_next_player(struct object *object)
{
	struct object *candidate = NULL;

	object->hurry_up.step = 5u;
	candidate = OBJECT(object->hurry_up.player);
	do
	{
		object->hurry_up.tries++;
		if (object->hurry_up.tries == 5u)
		{
			object->hurry_up.step = 7u;
			object->kind = 4u;
			object->animation = 0x80u;
			return candidate;
		}
		candidate = AFTER(candidate, 2);
		if (candidate == OBJECT_NUMBER(8))
			candidate = OBJECT_NUMBER(0);
	} while (candidate->flags == 0u);
	object->hurry_up.player = ADDRESS(candidate);
	object->hurry_up.time = 0xC8u;
	return hurry_up_go_to_player(object);
}

/* Flies to its player and hits it on reaching it */
struct object *hurry_up_go_to_player(struct object *object)
{
	uint16_t edge_or_direction = 0, heading = 0, player_y = 0, x_offset = 0, z = 0;
	struct object *target = NULL;
	uint16_t time = 0;

	target = OBJECT(object->hurry_up.player);
	if (target->flags == 0u)
	{
		hurry_up_after_hit(object);
		return target;
	}
	time = object->hurry_up.time;
	object->hurry_up.time = time - 1u;
	if (time == 1u)
	{
		hurry_up_after_hit(object);
		return target;
	}
	target->y = target->y + target->z - 0x80u;
	edge_or_direction = object->x + 0x18u;
	if ((int16_t)edge_or_direction <= (int16_t)target->x || (int16_t)target->x <= (int16_t)(edge_or_direction - 0x30u))
	{
		target = OBJECT(object->hurry_up.player);
		x_offset = 0xF6u;
		x_offset = vector_direction_to_offset(object, target, x_offset);
		heading = (x_offset & ~0xFFu) | 0x80u;
		vector_set_speed_by_direction(object, heading);
		target->y = target->y - target->z + 0x80u;
		target->animation_flags = 0x80u;
		hurry_up_check_scroll(object);
		return target;
	}
	edge_or_direction = object->y + 0x10u;
	if ((int16_t)edge_or_direction <= (int16_t)target->y || (int16_t)target->y <= (int16_t)(edge_or_direction - 0x20u))
	{
		target = OBJECT(object->hurry_up.player);
		x_offset = 0xF6u;
		x_offset = vector_direction_to_offset(object, target, x_offset);
		heading = (x_offset & ~0xFFu) | 0x80u;
		vector_set_speed_by_direction(object, heading);
		target->y = target->y - target->z + 0x80u;
		target->animation_flags = 0x80u;
		hurry_up_check_scroll(object);
		return target;
	}
	object->x_speed = 0;
	object->y_speed = 0;
	target->y = target->y - target->z + 0x80u;
	object->animation = 0x84u;
	object->x_speed = 0;
	object->y_speed = 0;
	object->z_speed = 0;
	object->flags = 0xC0u;
	target = OBJECT(object->hurry_up.player);
	player_y = object->y;
	object->hurry_up.player_y = player_y;
	object->y = player_y - target->z + 0x80u;
	z = object->z;
	object->hurry_up.player_height = z;
	object->z = z + target->z - 0x80u;
	object->damage = 0x14u;
	object->attack = 6u;
	object->hurry_up.step++;
	return target;
}

/* Waits for its hit's animation to end */
void hurry_up_hit(struct object *object)
{
	if ((object->animation_flags & 1u) != 0u)
	{
		hurry_up_after_hit(object);
		return;
	}
}

/* After its hit, goes back to its place and on to the next player */
void hurry_up_after_hit(struct object *object)
{
	uint16_t player_y = 0, player_height = 0;

	object->flags = 0x80u;
	object->hurry_up.step = 4u;
	object->z = 0u;
	object->damage = 0u;
	object->attack = 0u;
	player_y = object->hurry_up.player_y;
	object->y = player_y;
	player_height = object->hurry_up.player_height;
	object->z = player_height;
	object->animation_flags = 0x80u;
}

/* Vanishes in a puff when the camera moves on */
void hurry_up_check_scroll(struct object *object)
{
	uint16_t scroll_x = 0;

	scroll_x = ram.camera_x;
	if (scroll_x == object->hurry_up.scroll_x)
	{
		object->hurry_up.scroll_x = scroll_x;
		return;
	}
	object->hurry_up.step = 7u;
	object->kind = 4u;
	object->animation = 0x80u;
}

/* Gone at its puff's end, letting the timer start again */
void hurry_up_vanish(struct object *object)
{
	if ((object->animation_flags & 1u) != 0u)
	{
		object->flags = 0u;
		ram.hurry_up_out = 0u;
	}
	object->x_speed = ram.camera_x_speed;
	object->y_speed = 0u - ram.camera_y_speed;
}

/* Unused: does nothing. */
void unused_hurry_up_no_op(void)
{
}
