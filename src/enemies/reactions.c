/**
 *    Name:        enemies/reactions.c
 *    Description: the enemies' shared reactions: spun away, defeated and knocked into the distance, fallen into a pit
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Lets the spinning enemy fall; once it lands it stops and lies down (it gets up, or dies with no
   vitality left). */
void enemy_spin_land(struct object *object)
{
	uint32_t landed = 0;

	object->z_speed -= 0x20u;
	landed = vector_check_landing(object);
	if (landed == 0u)
		return;
	object->x_speed = 0;
	object->y_speed = 0;
	enemy_die_or_get_up(object);
}

/* Action 8: the enemy hit from the front by an attack of kind 13 spins away backwards, by its step. */
uint16_t enemy_spin_backward(struct object *object, uint8_t step)
{
	uint16_t step_handlers = 0;

	step_handlers = enemy_spin_backward_steps_ADDRESS;
	switch ((int8_t)(uint8_t)((uint32_t)step << 1))
	{
	case 0:
		enemy_spin_backward_start(object);
		break;
	case 2:
		enemy_sent_flying_step(object);
		break;
	case 4:
		enemy_spin_land(object);
		break;
	}
	vector_stop_at_screen_edges(object);
	return step_handlers;
}

/* Starts the backward spin: the hit's sound, the spin animation (97), x speed 2 backwards (kept to start
   it again after a wall) and a time of 32 frames. */
void enemy_spin_backward_start(struct object *object)
{
	uint16_t command = 0;
	uint16_t x_speed = 0;

	object->timer = 0x20u;
	command = 0x6300u;
	vector_queue_sound(command);
	object->animation = 0x97u;
	object->x_speed = -0x200;
	object->y_speed = 0;
	if ((object->attributes & 0x40u) != 0u)
		object->x_speed = 0u - object->x_speed;
	x_speed = object->x_speed;
	object->enemy_spin.spin_x_speed = x_speed;
	object->action_step++;
}

/* Action 0A: the enemy defeated from behind is knocked forwards and away, by its step. */
void enemy_defeated_forward(struct object *object, uint8_t step, uint16_t *p_step_handlers, uint32_t *p_left_caller)
{
	*p_step_handlers = enemy_defeated_forward_steps_ADDRESS;
	switch ((int8_t)(uint8_t)((uint32_t)step << 1))
	{
	case 0:
		*p_left_caller = 0u;
		enemy_defeated_forward_start(object);
		return;
	case 2:
		*p_left_caller = 0u;
		enemy_defeated_fly(object);
		return;
	case 4:
		enemy_defeated_shrink(object, p_step_handlers, p_left_caller);
		return;
	}
}

/* Starts the forward knock: animation 8E and x speed 0080 forwards. */
void enemy_defeated_forward_start(struct object *object)
{
	object->animation = 0x8Eu;
	object->x_speed = 0x80;
	enemy_defeated_launch(object);
}

/* Launches the defeated enemy: shown with its shadow and not hit any more, the hit's sound, up at z
   speed 0200, along the floor at y speed 0100 (the other way, and for less time, when its y is less than
   00A0 from the camera's), across the way it was knocked. */
void enemy_defeated_launch(struct object *object)
{
	uint16_t command = 0;
	uint16_t enemy_y = 0, screen_y = 0;

	object->flags = 0x88u;
	command = 0x6300u;
	vector_queue_sound(command);
	object->z_speed = 0x200;
	object->y_speed = 0x100;
	object->timer = 0x68u;
	enemy_y = object->y;
	screen_y = enemy_y - ram.camera_y;
	if (screen_y < 0xA0u)
	{
		object->timer = 0x48u;
		object->y_speed = 0u - object->y_speed;
	}
	if ((object->attributes & 0x40u) != 0u)
		object->x_speed = 0u - object->x_speed;
	object->action_step++;
}

/* Flies the defeated enemy: when it lands it blinks out; when it is over a place with no floor it starts
   going into the distance, without its shadow, at the sprites' priority 20 when its y speed is not
   negative. */
void enemy_defeated_fly(struct object *object)
{
	uint32_t no_floor = 0, landed = 0;
	uint8_t floor_value = 0;
	uint16_t floor_cell = 0;
	uint16_t z_speed = 0, falling_z_speed = 0;

	z_speed = object->z_speed;
	falling_z_speed = z_speed - 0x20u;
	object->z_speed = falling_z_speed;
	landed = vector_check_landing(object);
	if (landed)
	{
		object->x_speed = 0;
		object->y_speed = 0;
		object->action = 5u;
		object->action_step = 0u;
		return;
	}
	floor_cell = 0u;
	vector_floor_at_offset(object, &floor_cell, &no_floor);
	floor_value = (uint8_t)(floor_cell >> 8);
	if ((int8_t)floor_value >= 0)
		return;
	if ((int8_t)(uint8_t)(object->y_speed >> 8u) >= 0)
		object->attributes = (object->attributes & 0xCFu) | 0x20u;
	object->flags = 0x80u;
	object->zoom_x = 0x40u;
	object->zoom_y = 0x40u;
	object->action_step++;
}

/* Lets the defeated enemy fall into the distance, smaller each frame for its last 23 frames, with the
   falling sound at 64; at the end it is gone and its points scored. */
void enemy_defeated_shrink(struct object *object, uint16_t *p_step_handlers, uint32_t *p_left_caller)
{
	uint16_t command = 0, z_speed = 0;
	uint8_t timer = 0;
	uint16_t falling_z_speed = 0;
	uint32_t zoom_x_halfword = 0;

	falling_z_speed = object->z_speed - 0x20u;
	z_speed = falling_z_speed;
	if ((int16_t)falling_z_speed >= 0 || z_speed >= 0xFC00u)
		object->z_speed = z_speed;
	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
	{
		if (object->timer < 0x18u)
		{
			object->y_speed = 0;
			object->flags = 0x90u;
			zoom_x_halfword = (((uint32_t)object->zoom_x << 8u) | object->zoom_y) + 0x101u;
			object->zoom_x = (uint8_t)(zoom_x_halfword >> 8u);
			object->zoom_y = (uint8_t)zoom_x_halfword;
		}
		if (object->timer == 0x40u)
		{
			command = 0x301u;
			*p_left_caller = 0u;
			vector_queue_sound(command);
			return;
		}
		*p_left_caller = 0u;
	}
	else
	{
		object->flags = 0u;
		*p_step_handlers = vector_enemy_score_and_release(object, *p_step_handlers);
		*p_left_caller = 1u;
	}
}

/* Action 0B: the enemy defeated from the front is knocked backwards and away, by its step. */
void enemy_defeated_backward(struct object *object, uint8_t step, uint16_t *p_step_handlers, uint32_t *p_left_caller)
{
	*p_step_handlers = enemy_defeated_backward_steps_ADDRESS;
	switch ((int8_t)(uint8_t)((uint32_t)step << 1))
	{
	case 0:
		*p_left_caller = 0u;
		enemy_defeated_backward_start(object);
		return;
	case 2:
		*p_left_caller = 0u;
		enemy_defeated_fly(object);
		return;
	case 4:
		enemy_defeated_shrink(object, p_step_handlers, p_left_caller);
		return;
	}
}

/* Starts the backward knock: animation 8C and x speed 0080 backwards. */
void enemy_defeated_backward_start(struct object *object)
{
	object->animation = 0x8Cu;
	object->x_speed = -0x80;
	enemy_defeated_launch(object);
}

/* Action 0C: the enemy over a place with no floor falls into the pit, by its step. */
void enemy_pit(struct object *object, uint8_t step, uint16_t *p_step_handlers, uint32_t *p_left_caller)
{
	*p_step_handlers = enemy_pit_steps_ADDRESS;
	switch ((int8_t)(uint8_t)((uint32_t)step << 1))
	{
	case 0:
		*p_left_caller = 0u;
		enemy_pit_start(object);
		return;
	case 2:
		enemy_pit_fall(object, p_step_handlers, p_left_caller);
		return;
	}
}

/* Starts the fall into the pit: no vitality left, a time of 64 frames. */
void enemy_pit_start(struct object *object)
{
	object->timer = 0x40u;
	object->vitality = 0u;
	object->action_step++;
}

/* Drops the enemy into the pit, with the falling sound, at the sprites' priority 20 once below the
   floor; at the end it is gone and its points scored. */
void enemy_pit_fall(struct object *object, uint16_t *p_step_handlers, uint32_t *p_left_caller)
{
	uint8_t z_speed_high = 0, z_speed_low = 0;
	uint16_t command = 0;
	uint8_t timer = 0;
	uint16_t z_speed = 0, falling_z_speed = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
	{
		if (object->timer == 0x38u)
		{
			command = 0x301u;
			vector_queue_sound(command);
		}
		z_speed = object->z_speed;
		falling_z_speed = z_speed - 0x40u;
		z_speed_low = (uint8_t)falling_z_speed;
		z_speed_high = (uint8_t)(falling_z_speed >> 8);
		if ((int16_t)falling_z_speed >= 0 || (uint16_t)(((uint32_t)z_speed_high << 8) | (z_speed_low & 0xFFu)) >= 0xFC00u)
			object->z_speed = ((uint32_t)z_speed_high << 8) | (z_speed_low & 0xFFu);
		if ((int16_t)object->z < 0)
			object->attributes = (object->attributes & 0xCFu) | 0x20u;
		*p_left_caller = 0u;
	}
	else
	{
		object->flags = 0u;
		*p_step_handlers = vector_enemy_score_and_release(object, *p_step_handlers);
		*p_left_caller = 1u;
	}
}
