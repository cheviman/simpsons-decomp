/**
 *    Name:        objects/boss_door.c
 *    Description: the door stage 3's boss comes out of
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* The door stage 3's boss comes out of in the cemetery (list 1 type ED): runs its state (field 02: 0 set
   up, 1 closed, 2 open). */
struct object *boss_door(struct object *object)
{
	uint16_t states = 0;

	states = boss_door_states_ADDRESS;
	switch ((int8_t)(uint8_t)((uint32_t)object->state << 1))
	{
	case 0:
		return boss_door_set_up(object);
	case 2:
		return boss_door_closed(object, OBJECT(states));
	case 4:
		return boss_door_open(object, OBJECT(states));
	}
	unreachable();
}

/* The same door at the start of stage 8 (list 2 type 1F, scene 0B's spawn list): runs its state and goes
   once the camera's x reaches 0320. */
struct object *boss_door_stage_8(struct object *object)
{
	struct object *states = NULL;
	uint16_t camera_x_now = 0;

	states = OBJECT(boss_door_stage_8_states_ADDRESS);
	switch ((int8_t)(uint8_t)((uint32_t)object->state << 1))
	{
	case 0:
		states = boss_door_stage_8_set_up(object);
		break;
	case 2:
		states = boss_door_closed(object, states);
		break;
	case 4:
		states = boss_door_open(object, states);
		break;
	}
	camera_x_now = ram.camera_x;
	if ((int16_t)camera_x_now >= 0x320)
		object->flags = 0u;
	return states;
}

/* Keeps itself in 1852 and puts in its other half (list 1 type F4, which has no handler) in front of it,
   both kind 13, closed (animation 85). */
struct object *boss_door_set_up(struct object *object)
{
	uint32_t slot_found = 0;
	uint8_t list = 0;
	struct object *other_half = OBJECT(0u);
	uint16_t door_x = 0, other_half_x = 0, door_y = 0, other_half_y = 0;

	ram.stage_kept_object = ADDRESS(object);
	list = 1u;
	vector_find_free_slot(list, &other_half, &slot_found);
	if (slot_found)
	{
		other_half->type = -0xC;
		object->boss_door.other_half = ADDRESS(other_half);
		object->flags = 0x80u;
		door_x = 0x2E0u - ram.camera_x;
		object->x = door_x;
		other_half_x = 0x2E8u - ram.camera_x;
		other_half->x = other_half_x;
		door_y = 0x108u + ram.camera_y;
		object->y = door_y;
		other_half_y = 0xC8u + ram.camera_y;
		other_half->y = other_half_y;
		object->z = 0xFFE0u;
		other_half->z = 0x20u;
		object->kind = 0x13u;
		other_half->kind = 0x13u;
		object->animation = 0x85u;
		object->attributes = 0x60u;
		other_half->attributes = 0x60u;
		object->state++;
	}
	return other_half;
}

/* Closed (state 1): once its field 2A is set opens: animation 86 and its other half shown with animation
   87. */
struct object *boss_door_closed(struct object *object, struct object *half)
{
	if (object->boss_door.open != 0u)
	{
		object->animation = 0x86u;
		half = OBJECT(object->boss_door.other_half);
		half->flags = 0x80u;
		half->animation = 0x87u;
		object->state++;
	}
	return half;
}

/* Open (state 2): once its field 2A is clear closes: animation 85 and its other half hidden. */
struct object *boss_door_open(struct object *object, struct object *half)
{
	if (object->boss_door.open == 0u)
	{
		object->animation = 0x85u;
		half = OBJECT(object->boss_door.other_half);
		half->flags = 4u;
		object->state--;
	}
	return half;
}

/* Stage 8's door: keeps itself in 1852 and puts in its other half in list 2, both kind 13, closed. */
struct object *boss_door_stage_8_set_up(struct object *object)
{
	uint32_t slot_found = 0;
	uint8_t list = 0;
	struct object *other_half = OBJECT(0u);
	uint16_t door_x = 0, other_half_x = 0, door_y = 0, other_half_y = 0;

	ram.stage_kept_object = ADDRESS(object);
	list = 2u;
	vector_find_free_slot(list, &other_half, &slot_found);
	if (slot_found)
	{
		object->boss_door.other_half = ADDRESS(other_half);
		object->flags = 0x80u;
		door_x = 0x330u - ram.camera_x;
		object->x = door_x;
		other_half_x = 0x328u - ram.camera_x;
		other_half->x = other_half_x;
		door_y = 0xD0u + ram.camera_y;
		object->y = door_y;
		other_half_y = 0x90u + ram.camera_y;
		other_half->y = other_half_y;
		object->z = 0xFFE0u;
		other_half->z = 0x20u;
		object->kind = 0x13u;
		other_half->kind = 0x13u;
		object->animation = 0x85u;
		object->attributes = 0x20u;
		other_half->attributes = 0x20u;
		object->state++;
	}
	return other_half;
}
