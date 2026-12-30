/**
 *    Name:        objects/hurry_up.c
 *    Description: the HURRY UP that comes for idle players
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Runs the HURRY UP: set up on its first frame, then by its step */
void hurry_up(struct object *object)
{
	uint16_t player_offset = 0;

	if (object->flags == OBJECT_HIDDEN)
	{
		object->hurry_up.step = HURRY_UP_ENTER;
		object->hurry_up.time &= 0xFFu;
		object->flags = OBJECT_SHOWN;
		object->kind = KIND_HURRY_UP;
		object->animation = ANIMATION_RESTART;
		object->x_speed = 0;
		object->y_speed = 0;
		object->z_speed = 0;
		object->box_width = 0x24u;
		object->box_depth = 0x24u;
		object->box_height = 0x24u;
		object->box_dz = 0x24u;
		object->hurry_up.time = 0x200u;
		player_offset = (ram.random_number & 3u) * 0xC0u;
		object->hurry_up.player = player_offset + ADDRESS(OBJECT_NUMBER(0));
		object->hurry_up.tries = 0u;
		object->hurry_up.scroll_x = ram.camera_x;
	}
	switch (object->hurry_up.step & 0x7Fu)
	{
	case HURRY_UP_ENTER:
	case HURRY_UP_ENTER_2:
	case HURRY_UP_ENTER_3:
		hurry_up_enter(object);
		return;
	case HURRY_UP_NEXT_PLAYER:
	case HURRY_UP_NEXT_PLAYER_2:
		hurry_up_next_player(object);
		return;
	case HURRY_UP_GO_TO_PLAYER:
		hurry_up_go_to_player(object);
		return;
	case HURRY_UP_HIT:
		hurry_up_hit(object);
		return;
	case HURRY_UP_VANISH:
		hurry_up_vanish(object);
		return;
	}
	unreachable();
}

/* Comes in with its sound, keeping pace with the camera */
void hurry_up_enter(struct object *object)
{
	object->x = 0x148u;
	object->y = 0x80;
	object->z = 0x80;
	object->y_speed = -ram.camera_y_speed;
	if (object->animation_flags == ANIMATION_MARK)
		vector_queue_sound(SOUND_HURRY_UP);
	if (--object->hurry_up.time == 0u)
	{
		object->hurry_up.step++;
		object->animation = (object->animation + 1u) | ANIMATION_RESTART;
		object->hurry_up.time = 0x140u;
	}
	hurry_up_check_scroll(object);
}

/* Picks the next player in use to go to; leaves after 5 */
void hurry_up_next_player(struct object *object)
{
	struct object *candidate = NULL;

	object->hurry_up.step = HURRY_UP_GO_TO_PLAYER;
	candidate = OBJECT(object->hurry_up.player);
	do
	{
		if (++object->hurry_up.tries == 5u)
		{
			object->hurry_up.step = HURRY_UP_VANISH;
			object->kind = KIND_HIT_SPARKS;
			object->animation = ANIMATION_RESTART;
			return;
		}
		candidate = AFTER(candidate, 2);
		if (candidate == OBJECT_NUMBER(8))
			candidate = OBJECT_NUMBER(0);
	} while (candidate->flags == OBJECT_FREE);
	object->hurry_up.player = ADDRESS(candidate);
	object->hurry_up.time = 0xC8u;
	hurry_up_go_to_player(object);
}

/* Flies to its player and hits it on reaching it */
void hurry_up_go_to_player(struct object *object)
{
	int16_t edge_or_direction = 0;
	struct object *target = NULL;

	target = OBJECT(object->hurry_up.player);
	if (target->flags == OBJECT_FREE)
	{
		hurry_up_after_hit(object);
		return;
	}
	if (--object->hurry_up.time == 0u)
	{
		hurry_up_after_hit(object);
		return;
	}
	target->y = target->y + target->z - 0x80u;
	edge_or_direction = object->x + 0x18u;
	if (edge_or_direction <= (int16_t)target->x || (int16_t)target->x <= (int16_t)(edge_or_direction - 0x30u))
	{
		target = OBJECT(object->hurry_up.player);
		vector_set_speed_by_direction(object, vector_direction_to_offset(object, target, 0xF6u), 0x80u);
		target->y = target->y - target->z + 0x80u;
		target->animation_flags = ANIMATION_DRAW_NOW;
		hurry_up_check_scroll(object);
		return;
	}
	edge_or_direction = object->y + 0x10u;
	if (edge_or_direction <= target->y || target->y <= (int16_t)(edge_or_direction - 0x20u))
	{
		target = OBJECT(object->hurry_up.player);
		vector_set_speed_by_direction(object, vector_direction_to_offset(object, target, 0xF6u), 0x80u);
		target->y = target->y - target->z + 0x80u;
		target->animation_flags = ANIMATION_DRAW_NOW;
		hurry_up_check_scroll(object);
		return;
	}
	object->x_speed = 0;
	object->y_speed = 0;
	target->y = target->y - target->z + 0x80u;
	object->animation = ANIMATION_RESTART | 4u;
	object->x_speed = 0;
	object->y_speed = 0;
	object->z_speed = 0;
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	target = OBJECT(object->hurry_up.player);
	object->hurry_up.player_y = object->y;
	object->y = object->hurry_up.player_y - target->z + 0x80u;
	object->hurry_up.player_height = object->z;
	object->z = object->hurry_up.player_height + target->z - 0x80u;
	object->damage = 0x14u;
	object->attack = HIT_KNOCK_AWAY;
	object->hurry_up.step++;
}

/* Waits for its hit's animation to end */
void hurry_up_hit(struct object *object)
{
	if ((object->animation_flags & ANIMATION_ENDED) != 0u)
	{
		hurry_up_after_hit(object);
		return;
	}
}

/* After its hit, goes back to its place and on to the next player */
void hurry_up_after_hit(struct object *object)
{
	object->flags = OBJECT_SHOWN;
	object->hurry_up.step = HURRY_UP_NEXT_PLAYER_2;
	object->z = 0;
	object->damage = 0u;
	object->attack = HIT_NONE;
	object->y = object->hurry_up.player_y;
	object->z = object->hurry_up.player_height;
	object->animation_flags = ANIMATION_DRAW_NOW;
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
	object->hurry_up.step = HURRY_UP_VANISH;
	object->kind = KIND_HIT_SPARKS;
	object->animation = ANIMATION_RESTART;
}

/* Gone at its puff's end, letting the timer start again */
void hurry_up_vanish(struct object *object)
{
	if ((object->animation_flags & ANIMATION_ENDED) != 0u)
	{
		object->flags = OBJECT_FREE;
		ram.hurry_up_out = 0u;
	}
	object->x_speed = ram.camera_x_speed;
	object->y_speed = -ram.camera_y_speed;
}

/* Unused: does nothing. */
void unused_hurry_up_no_op(void)
{
}
