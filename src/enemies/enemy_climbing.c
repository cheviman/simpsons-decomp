/**
 *    Name:        enemies/enemy_climbing.c
 *    Description: climbing up and hopping down the floor's steps
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Climbs a step toward the front: jumps up to it, moves forward until it lands, waits and thinks again. */
void enemy_climb_up_front(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case ENEMY_CLIMB_UP_FRONT_START:
		enemy_climb_up_front_start(object);
		return;
	case ENEMY_MOVE_FRONT_UNTIL_LANDED:
		enemy_move_front_until_landed(object);
		return;
	case ENEMY_BACK_TO_THINKING_AFTER_WAIT:
		enemy_back_to_thinking_after_wait(object);
		return;
	}
	unreachable();
}

/* Out of the hit checks, the jump animation, the speed up to reach the step's floor, the x speed
   stopped. */
void enemy_climb_up_front_start(struct object *object)
{
	object->flags = OBJECT_SHOWN;
	if ((uint8_t)object->enemy_class != ENEMY_CLASS_NONE)
		object->animation = ANIMATION_RESTART | 4u;
	set_climb_speed(object, object->enemy.step_level);
	object->x_speed = 0;
	object->action_step++;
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
	if (--object->timer != 0u)
		return;
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	object->state = ENEMY_THINK;
	object->timer = 0u;
}

/* Climbs a step toward the back: jumps up to it, moves back until it lands, waits and thinks again. */
void enemy_climb_up_back(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case ENEMY_CLIMB_UP_BACK_START:
		enemy_climb_up_back_start(object);
		return;
	case ENEMY_MOVE_BACK_UNTIL_LANDED:
		enemy_move_back_until_landed(object);
		return;
	case ENEMY_BACK_TO_THINKING_AFTER_WAIT:
		enemy_back_to_thinking_after_wait(object);
		return;
	}
	unreachable();
}

/* Out of the hit checks, the jump animation facing the back, the speed up to reach the step's floor, the
   x speed stopped. */
void enemy_climb_up_back_start(struct object *object)
{
	object->flags = OBJECT_SHOWN;
	if ((uint8_t)object->enemy_class != ENEMY_CLASS_NONE)
		object->animation = ANIMATION_RESTART | 5u;
	set_climb_speed(object, object->enemy.step_level);
	object->x_speed = 0;
	object->action_step++;
}

/* Moves toward the back while it falls until it lands. */
void enemy_move_back_until_landed(struct object *object)
{
	object->y_speed = 0x40;
	enemy_fall_until_landed(object);
}

/* Climbs a step to the left: jumps up to it, moves left until it lands, waits and thinks again. */
void enemy_climb_up_left(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case ENEMY_CLIMB_UP_LEFT_START:
		enemy_climb_up_left_start(object);
		return;
	case ENEMY_MOVE_LEFT_UNTIL_LANDED:
		enemy_move_left_until_landed(object);
		return;
	case ENEMY_BACK_TO_THINKING_AFTER_WAIT:
		enemy_back_to_thinking_after_wait(object);
		return;
	}
	unreachable();
}

/* Out of the hit checks, the jump animation, the speed up to reach the step's floor, the y speed
   stopped. */
void enemy_climb_up_left_start(struct object *object)
{
	object->flags = OBJECT_SHOWN;
	if ((uint8_t)object->enemy_class != ENEMY_CLASS_NONE)
		object->animation = ANIMATION_RESTART | 4u;
	set_climb_speed(object, object->enemy.step_level);
	object->y_speed = 0;
	object->action_step++;
}

/* Moves left while it falls until it lands. */
void enemy_move_left_until_landed(struct object *object)
{
	object->x_speed = -0x80;
	enemy_fall_until_landed(object);
}

/* Climbs a step to the right: jumps up to it, moves right until it lands, waits and thinks again. */
void enemy_climb_up_right(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case ENEMY_CLIMB_UP_RIGHT_START:
		enemy_climb_up_right_start(object);
		return;
	case ENEMY_MOVE_RIGHT_UNTIL_LANDED:
		enemy_move_right_until_landed(object);
		return;
	case ENEMY_BACK_TO_THINKING_AFTER_WAIT:
		enemy_back_to_thinking_after_wait(object);
		return;
	}
	unreachable();
}

/* Out of the hit checks, the jump animation, the speed up to reach the step's floor, the y speed stopped
   (the same as the left climb's start). */
void enemy_climb_up_right_start(struct object *object)
{
	object->flags = OBJECT_SHOWN;
	if ((uint8_t)object->enemy_class != ENEMY_CLASS_NONE)
		object->animation = ANIMATION_RESTART | 4u;
	set_climb_speed(object, object->enemy.step_level);
	object->y_speed = 0;
	object->action_step++;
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
	if (apply_gravity(object))
	{
		object->x_speed = 0;
		object->y_speed = 0;
		object->timer = 4u;
		object->action_step++;
	}
}

/* Hops down a step toward the front: a hop, forward until it lands, waits and thinks again. */
void enemy_hop_down_front(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case ENEMY_HOP_START:
		enemy_hop_start(object);
		return;
	case ENEMY_MOVE_FRONT_UNTIL_LANDED:
		enemy_move_front_until_landed(object);
		return;
	case ENEMY_BACK_TO_THINKING_AFTER_WAIT:
		enemy_back_to_thinking_after_wait(object);
		return;
	}
	unreachable();
}

/* Out of the hit checks, the jump animation and a hop up. */
void enemy_hop_start(struct object *object)
{
	object->flags = OBJECT_SHOWN;
	if ((uint8_t)object->enemy_class != ENEMY_CLASS_NONE)
		object->animation = ANIMATION_RESTART | 4u;
	object->z_speed = 0x600;
	object->action_step++;
}

/* Hops down a step toward the back: a hop, back until it lands, waits and thinks again. */
void enemy_hop_down_back(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case ENEMY_HOP_BACK_START:
		enemy_hop_back_start(object);
		return;
	case ENEMY_MOVE_BACK_UNTIL_LANDED:
		enemy_move_back_until_landed(object);
		return;
	case ENEMY_BACK_TO_THINKING_AFTER_WAIT:
		enemy_back_to_thinking_after_wait(object);
		return;
	}
	unreachable();
}

/* Out of the hit checks, the jump animation facing the back and a hop up. */
void enemy_hop_back_start(struct object *object)
{
	object->flags = OBJECT_SHOWN;
	if ((uint8_t)object->enemy_class != ENEMY_CLASS_NONE)
		object->animation = ANIMATION_RESTART | 5u;
	object->z_speed = 0x600;
	object->action_step++;
}

/* Hops down a step to the left: a hop, left until it lands, waits and thinks again. */
void enemy_hop_down_left(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case ENEMY_HOP_START:
		enemy_hop_start(object);
		return;
	case ENEMY_MOVE_LEFT_UNTIL_LANDED:
		enemy_move_left_until_landed(object);
		return;
	case ENEMY_BACK_TO_THINKING_AFTER_WAIT:
		enemy_back_to_thinking_after_wait(object);
		return;
	}
	unreachable();
}

/* Hops down a step to the right: a hop, right until it lands, waits and thinks again. */
void enemy_hop_down_right(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case ENEMY_HOP_START:
		enemy_hop_start(object);
		return;
	case ENEMY_MOVE_RIGHT_UNTIL_LANDED:
		enemy_move_right_until_landed(object);
		return;
	case ENEMY_BACK_TO_THINKING_AFTER_WAIT:
		enemy_back_to_thinking_after_wait(object);
		return;
	}
	unreachable();
}
