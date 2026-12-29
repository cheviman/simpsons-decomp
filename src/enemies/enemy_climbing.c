/**
 *    Name:        enemies/enemy_climbing.c
 *    Description: climbing up and hopping down the floor's steps
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Climbs a step toward the front: jumps up to it, moves forward until it lands, waits and thinks again. */
uint16_t enemy_climb_up_front(struct object *object, uint8_t step)
{
	uint16_t step_handlers = 0;

	step_handlers = enemy_climb_up_front_steps_ADDRESS;
	switch ((int8_t)(uint8_t)((uint32_t)step << 1))
	{
	case 0:
		return enemy_climb_up_front_start(object);
	case 2:
		enemy_move_front_until_landed(object);
		return step_handlers;
	case 4:
		enemy_back_to_thinking_after_wait(object);
		return step_handlers;
	}
	unreachable();
}

/* Out of the hit checks, the jump animation, the speed up to reach the step's floor, the x speed
   stopped. */
uint16_t enemy_climb_up_front_start(struct object *object)
{
	uint16_t floor_level = 0, speeds_table = 0;
	uint8_t enemy_class = 0, step_level = 0, action_step = 0;

	object->flags = 0x80u;
	enemy_class = object->enemy_class;
	if (enemy_class != 0u)
		object->animation = 0x84u;
	step_level = object->enemy.step_level;
	floor_level = (uint32_t)step_level << 8;
	speeds_table = set_climb_speed(object, floor_level);
	object->x_speed = 0;
	action_step = object->action_step;
	object->action_step = action_step + 1u;
	return speeds_table;
}

/* Moves toward the front while it falls until it lands. */
void enemy_move_front_until_landed(struct object *object)
{
	object->y_speed = -0x40;
	enemy_fall_until_landed(object);
}

/* Once its timer runs out, back in the hit checks and thinking. */
void enemy_back_to_thinking_after_wait(struct object *object)
{
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
		return;
	object->flags = 0xC0u;
	object->state = 2u;
	object->timer = 0u;
}

/* Climbs a step toward the back: jumps up to it, moves back until it lands, waits and thinks again. */
uint16_t enemy_climb_up_back(struct object *object, uint8_t step)
{
	uint16_t step_handlers = 0;

	step_handlers = enemy_climb_up_back_steps_ADDRESS;
	switch ((int8_t)(uint8_t)((uint32_t)step << 1))
	{
	case 0:
		return enemy_climb_up_back_start(object);
	case 2:
		enemy_move_back_until_landed(object);
		return step_handlers;
	case 4:
		enemy_back_to_thinking_after_wait(object);
		return step_handlers;
	}
	unreachable();
}

/* Out of the hit checks, the jump animation facing the back, the speed up to reach the step's floor, the
   x speed stopped. */
uint16_t enemy_climb_up_back_start(struct object *object)
{
	uint16_t floor_level = 0, speeds_table = 0;
	uint8_t enemy_class = 0, step_level = 0, action_step = 0;

	object->flags = 0x80u;
	enemy_class = object->enemy_class;
	if (enemy_class != 0u)
		object->animation = 0x85u;
	step_level = object->enemy.step_level;
	floor_level = (uint32_t)step_level << 8;
	speeds_table = set_climb_speed(object, floor_level);
	object->x_speed = 0;
	action_step = object->action_step;
	object->action_step = action_step + 1u;
	return speeds_table;
}

/* Moves toward the back while it falls until it lands. */
void enemy_move_back_until_landed(struct object *object)
{
	object->y_speed = 0x40;
	enemy_fall_until_landed(object);
}

/* Climbs a step to the left: jumps up to it, moves left until it lands, waits and thinks again. */
uint16_t enemy_climb_up_left(struct object *object, uint8_t step)
{
	uint16_t step_handlers = 0;

	step_handlers = enemy_climb_up_left_steps_ADDRESS;
	switch ((int8_t)(uint8_t)((uint32_t)step << 1))
	{
	case 0:
		return enemy_climb_up_left_start(object);
	case 2:
		enemy_move_left_until_landed(object);
		return step_handlers;
	case 4:
		enemy_back_to_thinking_after_wait(object);
		return step_handlers;
	}
	unreachable();
}

/* Out of the hit checks, the jump animation, the speed up to reach the step's floor, the y speed
   stopped. */
uint16_t enemy_climb_up_left_start(struct object *object)
{
	uint16_t floor_level = 0, speeds_table = 0;
	uint8_t enemy_class = 0, step_level = 0, action_step = 0;

	object->flags = 0x80u;
	enemy_class = object->enemy_class;
	if (enemy_class != 0u)
		object->animation = 0x84u;
	step_level = object->enemy.step_level;
	floor_level = (uint32_t)step_level << 8;
	speeds_table = set_climb_speed(object, floor_level);
	object->y_speed = 0;
	action_step = object->action_step;
	object->action_step = action_step + 1u;
	return speeds_table;
}

/* Moves left while it falls until it lands. */
void enemy_move_left_until_landed(struct object *object)
{
	object->x_speed = -0x80;
	enemy_fall_until_landed(object);
}

/* Climbs a step to the right: jumps up to it, moves right until it lands, waits and thinks again. */
uint16_t enemy_climb_up_right(struct object *object, uint8_t step)
{
	uint16_t step_handlers = 0;

	step_handlers = enemy_climb_up_right_steps_ADDRESS;
	switch ((int8_t)(uint8_t)((uint32_t)step << 1))
	{
	case 0:
		return enemy_climb_up_right_start(object);
	case 2:
		enemy_move_right_until_landed(object);
		return step_handlers;
	case 4:
		enemy_back_to_thinking_after_wait(object);
		return step_handlers;
	}
	unreachable();
}

/* Out of the hit checks, the jump animation, the speed up to reach the step's floor, the y speed stopped
   (the same as the left climb's start). */
uint16_t enemy_climb_up_right_start(struct object *object)
{
	uint16_t floor_level = 0, speeds_table = 0;
	uint8_t enemy_class = 0, step_level = 0, action_step = 0;

	object->flags = 0x80u;
	enemy_class = object->enemy_class;
	if (enemy_class != 0u)
		object->animation = 0x84u;
	step_level = object->enemy.step_level;
	floor_level = (uint32_t)step_level << 8;
	speeds_table = set_climb_speed(object, floor_level);
	object->y_speed = 0;
	action_step = object->action_step;
	object->action_step = action_step + 1u;
	return speeds_table;
}

/* Moves right while it falls until it lands. */
void enemy_move_right_until_landed(struct object *object)
{
	object->x_speed = 0x80;
	enemy_fall_until_landed(object);
}

/* Falls with gravity; once it lands, stops and waits 4 frames. */
void enemy_fall_until_landed(struct object *object)
{
	uint32_t landed = 0;
	uint8_t action_step = 0;

	landed = apply_gravity(object);
	if (landed)
	{
		object->x_speed = 0;
		object->y_speed = 0;
		object->timer = 4u;
		action_step = object->action_step;
		object->action_step = action_step + 1u;
	}
}

/* Hops down a step toward the front: a hop, forward until it lands, waits and thinks again. */
uint16_t enemy_hop_down_front(struct object *object, uint8_t step)
{
	uint16_t step_handlers = 0;

	step_handlers = enemy_hop_down_front_steps_ADDRESS;
	switch ((int8_t)(uint8_t)((uint32_t)step << 1))
	{
	case 0:
		enemy_hop_start(object);
		return step_handlers;
	case 2:
		enemy_move_front_until_landed(object);
		return step_handlers;
	case 4:
		enemy_back_to_thinking_after_wait(object);
		return step_handlers;
	}
	unreachable();
}

/* Out of the hit checks, the jump animation and a hop up. */
void enemy_hop_start(struct object *object)
{
	uint8_t enemy_class = 0, action_step = 0;

	object->flags = 0x80u;
	enemy_class = object->enemy_class;
	if (enemy_class != 0u)
		object->animation = 0x84u;
	object->z_speed = 0x600;
	action_step = object->action_step;
	object->action_step = action_step + 1u;
}

/* Hops down a step toward the back: a hop, back until it lands, waits and thinks again. */
uint16_t enemy_hop_down_back(struct object *object, uint8_t step)
{
	uint16_t step_handlers = 0;

	step_handlers = enemy_hop_down_back_steps_ADDRESS;
	switch ((int8_t)(uint8_t)((uint32_t)step << 1))
	{
	case 0:
		enemy_hop_back_start(object);
		return step_handlers;
	case 2:
		enemy_move_back_until_landed(object);
		return step_handlers;
	case 4:
		enemy_back_to_thinking_after_wait(object);
		return step_handlers;
	}
	unreachable();
}

/* Out of the hit checks, the jump animation facing the back and a hop up. */
void enemy_hop_back_start(struct object *object)
{
	uint8_t enemy_class = 0, action_step = 0;

	object->flags = 0x80u;
	enemy_class = object->enemy_class;
	if (enemy_class != 0u)
		object->animation = 0x85u;
	object->z_speed = 0x600;
	action_step = object->action_step;
	object->action_step = action_step + 1u;
}

/* Hops down a step to the left: a hop, left until it lands, waits and thinks again. */
uint16_t enemy_hop_down_left(struct object *object, uint8_t step)
{
	uint16_t step_handlers = 0;

	step_handlers = enemy_hop_down_left_steps_ADDRESS;
	switch ((int8_t)(uint8_t)((uint32_t)step << 1))
	{
	case 0:
		enemy_hop_start(object);
		return step_handlers;
	case 2:
		enemy_move_left_until_landed(object);
		return step_handlers;
	case 4:
		enemy_back_to_thinking_after_wait(object);
		return step_handlers;
	}
	unreachable();
}

/* Hops down a step to the right: a hop, right until it lands, waits and thinks again. */
uint16_t enemy_hop_down_right(struct object *object, uint8_t step)
{
	uint16_t step_handlers = 0;

	step_handlers = enemy_hop_down_right_steps_ADDRESS;
	switch ((int8_t)(uint8_t)((uint32_t)step << 1))
	{
	case 0:
		enemy_hop_start(object);
		return step_handlers;
	case 2:
		enemy_move_right_until_landed(object);
		return step_handlers;
	case 4:
		enemy_back_to_thinking_after_wait(object);
		return step_handlers;
	}
	unreachable();
}
