/**
 *    Name:        enemies/reactions.c
 *    Description: the enemies' shared reactions: spun away, defeated and knocked into the distance, fallen into a pit
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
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
	object->z_speed -= 0x20u;
	if (vector_check_landing(object) == 0u)
		return;
	object->x_speed = 0;
	object->y_speed = 0;
	enemy_die_or_get_up(object);
}

/* The enemy hit from the front by a certain kind of attack spins away backwards, step by step, stopped
   by the screen's edges. */
void enemy_spin_backward(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case ENEMY_SPIN_BACKWARD_START:
		enemy_spin_backward_start(object);
		break;
	case ENEMY_SENT_FLYING_STEP:
		enemy_sent_flying_step(object);
		break;
	case ENEMY_SPIN_LAND:
		enemy_spin_land(object);
		break;
	}
	vector_stop_at_screen_edges(object);
}

/* Starts the backward spin: the hit's sound, the spin animation (97), x speed 2 backwards (kept to start
   it again after a wall) and a time of 32 frames. */
void enemy_spin_backward_start(struct object *object)
{
	object->timer = 0x20u;
	vector_queue_sound(SOUND_HIT);
	object->animation = ANIMATION_RESTART | 0x17u;
	object->x_speed = -0x200;
	object->y_speed = 0;
	if ((object->attributes & OBJECT_FACES_LEFT) != 0u)
		object->x_speed = -object->x_speed;
	object->enemy_spin.spin_x_speed = object->x_speed;
	object->action_step++;
}

/* The enemy defeated from behind is knocked forwards and away, by its step. */
void enemy_defeated_forward(struct object *object, uint8_t step, uint32_t *p_left_caller)
{
	switch (step & 0x7Fu)
	{
	case 0:
		*p_left_caller = 0u;
		enemy_defeated_forward_start(object);
		return;
	case 1:
		*p_left_caller = 0u;
		enemy_defeated_fly(object);
		return;
	case ENEMY_DEFEATED_SHRINK:
		enemy_defeated_shrink(object, p_left_caller);
		return;
	}
}

/* Starts the forward knock: the enemy's falling animation and a push of half a pixel a frame forwards. */
void enemy_defeated_forward_start(struct object *object)
{
	object->animation = ANIMATION_RESTART | 0xEu;
	object->x_speed = 0x80;
	enemy_defeated_launch(object);
}

/* Launches the defeated enemy, no longer hittable, with its hit sound: up at 2 pixels a frame and across
   the floor at 1, the other way and for less time when it is within 160 pixels of the camera's y. */
void enemy_defeated_launch(struct object *object)
{
	uint16_t screen_y = 0;

	object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
	vector_queue_sound(SOUND_HIT);
	object->z_speed = 0x200;
	object->y_speed = 0x100;
	object->timer = 0x68u;
	screen_y = object->y - ram.camera_y;
	if (screen_y < 0xA0u)
	{
		object->timer = 0x48u;
		object->y_speed = -object->y_speed;
	}
	if ((object->attributes & OBJECT_FACES_LEFT) != 0u)
		object->x_speed = -object->x_speed;
	object->action_step++;
}

/* Flies the defeated enemy: when it lands it blinks out; when it is over a place with no floor it starts
   going into the distance, without its shadow, at the sprites' priority 20 when its y speed is not
   negative. */
void enemy_defeated_fly(struct object *object)
{
	uint32_t no_floor = 0;
	uint8_t floor_value = 0;

	object->z_speed -= 0x20u;
	if (vector_check_landing(object))
	{
		object->x_speed = 0;
		object->y_speed = 0;
		object->action = ENEMY_DIE;
		object->action_step = 0u;
		return;
	}
	vector_floor_at_offset(object, 0u, &floor_value, &no_floor);
	if ((floor_value & 0x80u) == 0u)
		return;
	if (object->y_speed >= 0)
		object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_2;
	object->flags = OBJECT_SHOWN;
	object->zoom_x = 0x40u;
	object->zoom_y = 0x40u;
	object->action_step++;
}

/* Lets the defeated enemy fall into the distance, smaller each frame for its last 23 frames, with the
   falling sound at 64; at the end it is gone and its points scored. */
void enemy_defeated_shrink(struct object *object, uint32_t *p_left_caller)
{
	int16_t falling_z_speed = 0;

	falling_z_speed = object->z_speed - 0x20u;
	if (falling_z_speed >= 0 || (uint16_t)falling_z_speed >= 0xFC00)
		object->z_speed = falling_z_speed;
	if (--object->timer != 0u)
	{
		if (object->timer < 0x18u)
		{
			object->y_speed = 0;
			object->flags = OBJECT_SHOWN | OBJECT_ZOOMED;
			object->zoom_x++;
			object->zoom_y = object->zoom_x;
		}
		if (object->timer == 0x40u)
		{
			*p_left_caller = 0u;
			vector_queue_sound(SOUND_FALL);
			return;
		}
		*p_left_caller = 0u;
	}
	else
	{
		object->flags = OBJECT_FREE;
		vector_enemy_score_and_release(object);
		*p_left_caller = 1u;
	}
}

/* The enemy defeated from the front is knocked backwards and away, by its step. */
void enemy_defeated_backward(struct object *object, uint8_t step, uint32_t *p_left_caller)
{
	switch (step & 0x7Fu)
	{
	case 0:
		*p_left_caller = 0u;
		enemy_defeated_backward_start(object);
		return;
	case 1:
		*p_left_caller = 0u;
		enemy_defeated_fly(object);
		return;
	case ENEMY_DEFEATED_SHRINK:
		enemy_defeated_shrink(object, p_left_caller);
		return;
	}
}

/* Starts the backward knock: the enemy's falling animation and a push of half a pixel a frame backwards. */
void enemy_defeated_backward_start(struct object *object)
{
	object->animation = ANIMATION_RESTART | 0xCu;
	object->x_speed = -0x80;
	enemy_defeated_launch(object);
}

/* The enemy over a place with no floor falls into the pit, by its step. */
void enemy_pit(struct object *object, uint8_t step, uint32_t *p_left_caller)
{
	switch (step & 0x7Fu)
	{
	case 0:
		*p_left_caller = 0u;
		enemy_pit_start(object);
		return;
	case ENEMY_PIT_FALL:
		enemy_pit_fall(object, p_left_caller);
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
void enemy_pit_fall(struct object *object, uint32_t *p_left_caller)
{
	int16_t falling_z_speed = 0;

	if (--object->timer != 0u)
	{
		if (object->timer == 0x38u)
			vector_queue_sound(SOUND_FALL);
		falling_z_speed = object->z_speed - 0x40u;
		if (falling_z_speed >= 0 || (uint16_t)falling_z_speed >= 0xFC00)
			object->z_speed = falling_z_speed;
		if (object->z < 0)
			object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_2;
		*p_left_caller = 0u;
	}
	else
	{
		object->flags = OBJECT_FREE;
		vector_enemy_score_and_release(object);
		*p_left_caller = 1u;
	}
}
