/**
 *    Name:        enemies/enemy_hit_reactions.c
 *    Description: flinching, knocked down, getting up, dying
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Unused: plays the sound of an enemy being hit. */
void unused_enemy_hit_sound(void)
{
	vector_queue_sound(SOUND_HIT);
}

/* Reaction 0, a hit from behind: a hit sound and its flinch, then back to thinking. */
void enemy_flinch_from_behind(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case ENEMY_FLINCH_FROM_BEHIND_START:
		enemy_flinch_from_behind_start(object);
		return;
	case ENEMY_BACK_TO_THINKING_AFTER_ANIMATION:
		enemy_back_to_thinking_after_animation(object);
		return;
	}
	unreachable();
}

/* The hit sound, stopped, the flinch animation from behind. */
void enemy_flinch_from_behind_start(struct object *object)
{
	vector_queue_sound(SOUND_HIT);
	object->x_speed = 0;
	object->y_speed = 0;
	object->animation = ANIMATION_RESTART | 0xBu;
	object->action_step++;
}

/* Once its animation has ended: back in the hit checks with its hit box, thinking. */
void enemy_back_to_thinking_after_animation(struct object *object)
{
	if ((object->animation_flags & ANIMATION_ENDED) == 0u)
		return;
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	vector_set_hit_box(object, DATA_OF(ENEMY_DATA(object), struct hit_box, object->hit_box));
	object->state = ENEMY_THINK;
	object->timer = 0u;
}

/* The reaction to a player's third move from the front: a hit sound and its flinch, then back to
   thinking. */
void enemy_flinch_from_third_move(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case ENEMY_FLINCH_HARD_START:
		enemy_flinch_from_third_move_start(object);
		return;
	case ENEMY_BACK_TO_THINKING_AFTER_ANIMATION:
		enemy_back_to_thinking_after_animation(object);
		return;
	}
	unreachable();
}

/* Plays the hit sound, stops the enemy and starts its flinch from a third move. */
void enemy_flinch_from_third_move_start(struct object *object)
{
	vector_queue_sound(SOUND_HIT);
	object->x_speed = 0;
	object->y_speed = 0;
	object->animation = ANIMATION_RESTART | 0xAu;
	object->action_step++;
}

/* The reaction to a player's first move from the front: a hit sound and its flinch, then back to
   thinking. */
void enemy_flinch_from_first_move(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case ENEMY_FLINCH_START:
		enemy_flinch_from_first_move_start(object);
		return;
	case ENEMY_BACK_TO_THINKING_AFTER_ANIMATION:
		enemy_back_to_thinking_after_animation(object);
		return;
	}
	unreachable();
}

/* Plays the hit sound, stops the enemy and starts its flinch from a first move. */
void enemy_flinch_from_first_move_start(struct object *object)
{
	vector_queue_sound(SOUND_HIT);
	object->x_speed = 0;
	object->y_speed = 0;
	object->animation = ANIMATION_RESTART | 9u;
	object->action_step++;
}

/* Reaction 2: knocked down forward, flying the way it faces; on landing it dies or lies to get up. */
void enemy_knocked_forward(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case ENEMY_KNOCKED_FORWARD_START:
		enemy_knocked_forward_start(object);
		break;
	case ENEMY_KNOCKED_FALL:
		enemy_knocked_fall(object);
		break;
	}
	vector_stop_at_screen_edges(object);
}

/* The hit sound, the knocked-down animation, 2 pixels a frame the way it faces, thrown up when near its
   floor. */
void enemy_knocked_forward_start(struct object *object)
{
	uint16_t height_above_floor = 0;

	vector_queue_sound(SOUND_HIT);
	object->animation = ANIMATION_RESTART | 0xEu;
	object->x_speed = 0x200;
	object->y_speed = 0;
	height_above_floor = object->z - object->floor_z;
	if (height_above_floor < 0x20u)
		object->z_speed = 0x200;
	if ((object->attributes & OBJECT_FACES_LEFT) != 0u)
		object->x_speed = -object->x_speed;
	object->action_step++;
}

/* Falls with gravity; landed, it dies or lies to get up; stopped by a wall in the air, it drops. */
void enemy_knocked_fall(struct object *object)
{
	object->z_speed -= 0x20u;
	if (vector_check_landing(object))
	{
		object->x_speed = 0;
		object->y_speed = 0;
		enemy_die_or_get_up(object);
		return;
	}
	if (object->x_speed != 0u)
		return;
	if ((uint8_t)object->enemy_class != ENEMY_CLASS_NONE)
		object->animation = ANIMATION_RESTART | 0x15u;
	else
		object->animation = ANIMATION_RESTART | 5u;
	object->action = ENEMY_DROP;
	object->action_step = 0u;
}

/* With no life left, dies; otherwise lies 32 frames and gets up. */
void enemy_die_or_get_up(struct object *object)
{
	if (object->vitality != 0u)
	{
		object->action = ENEMY_GET_UP;
		object->action_step = 0u;
		object->timer = 0x20u;
		return;
	}
	object->action = ENEMY_DIE;
	object->action_step = 0u;
}

/* Reaction 3: knocked down backward; on landing it lies on its back, then dies or gets up. */
void enemy_knocked_back(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case ENEMY_KNOCKED_BACK_START:
		enemy_knocked_back_start(object);
		break;
	case ENEMY_KNOCKED_BACK_FALL:
		enemy_knocked_back_fall(object);
		break;
	case ENEMY_LIE_THEN_GET_UP:
		enemy_lie_then_get_up(object);
		break;
	}
	vector_stop_at_screen_edges(object);
}

/* The hit sound, the knocked-back animation, 2 pixels a frame backward, thrown up when near its floor. */
void enemy_knocked_back_start(struct object *object)
{
	uint16_t height_above_floor = 0;

	vector_queue_sound(SOUND_HIT);
	object->animation = ANIMATION_RESTART | 0xCu;
	object->x_speed = -0x200;
	object->y_speed = 0;
	height_above_floor = object->z - object->floor_z;
	if (height_above_floor < 0x20u)
		object->z_speed = 0x200;
	if ((object->attributes & OBJECT_FACES_LEFT) != 0u)
		object->x_speed = -object->x_speed;
	object->action_step++;
}

/* Falls with gravity; landed on its back, it dies with no life left or lies 4 frames; stopped by a wall
   in the air, it drops. */
void enemy_knocked_back_fall(struct object *object)
{
	object->z_speed -= 0x20u;
	if (vector_check_landing(object))
	{
		object->x_speed = 0;
		object->y_speed = 0;
		object->animation = ANIMATION_RESTART | 0xDu;
		if (object->vitality != 0u)
		{
			object->timer = 4u;
			object->action_step++;
			return;
		}
		object->action = ENEMY_DIE;
		object->action_step = 0u;
		return;
	}
	if (object->x_speed != 0u)
		return;
	if ((uint8_t)object->enemy_class != ENEMY_CLASS_NONE)
		object->animation = ANIMATION_RESTART | 0x16u;
	else
		object->animation = ANIMATION_RESTART | 4u;
	object->action = ENEMY_DROP;
	object->action_step = 0u;
}

/* Lies until its timer runs out, then gets up after 16 frames more. */
void enemy_lie_then_get_up(struct object *object)
{
	if (--object->timer == 0u)
	{
		object->timer = 0x10u;
		object->action = ENEMY_GET_UP;
		object->action_step = 0u;
	}
}

/* Reaction 4: lies until its timer runs out, gets up, and thinks again. */
void enemy_get_up(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case ENEMY_GET_UP_START:
		enemy_get_up_start(object);
		return;
	case ENEMY_BACK_TO_THINKING_AFTER_ANIMATION:
		enemy_back_to_thinking_after_animation(object);
		return;
	}
	unreachable();
}

/* Lies until its timer runs out, then the getting-up animation. */
void enemy_get_up_start(struct object *object)
{
	if (--object->timer == 0u)
	{
		object->animation = ANIMATION_RESTART | 0xFu;
		object->action_step++;
	}
}

/* Reaction 5: lies blinking, then is gone, defeated. */
void enemy_die(struct object *object, uint8_t step, uint32_t *p_left_caller)
{
	switch (step & 0x7Fu)
	{
	case 0:
		*p_left_caller = 0u;
		enemy_die_start(object);
		return;
	case ENEMY_DIE_BLINK:
		enemy_die_blink(object, p_left_caller);
		return;
	}
}

/* Starts the dying animation, unless one particular animation is already playing, lets the enemy be hurt
   again and gives it 32 frames to go. */
void enemy_die_start(struct object *object)
{
	if (object->animation != 0xEu)
		object->animation = ANIMATION_RESTART | 8u;
	object->flags &= ~OBJECT_INVULNERABLE;
	object->timer = 0x20u;
	object->action_step++;
}

/* Blinks in its last 16 frames, then is removed and marked defeated, and its handler stops there. */
void enemy_die_blink(struct object *object, uint32_t *p_left_caller)
{
	if (object->timer < 0x10u)
		blink(object);
	if (--object->timer != 0u)
		*p_left_caller = 0u;
	else
	{
		object->flags = OBJECT_FREE;
		vector_enemy_score_and_release(object);
		*p_left_caller = 1u;
	}
}

/* Reaction 6: drops to its floor, then dies or lies to get up. */
void enemy_drop(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case 0:
		break;
	}
	enemy_drop_fall(object);
}

/* Falls with a lighter pull than the knock-downs' (16 a frame against 32); landed, it dies or lies to
   get up. */
void enemy_drop_fall(struct object *object)
{
	object->z_speed -= 0x10u;
	if (vector_check_landing(object))
	{
		enemy_die_or_get_up(object);
		return;
	}
}

/* Reaction 7: sent flying the way it faces, nudged up when it hits a wall, then dies or lies to get up. */
void enemy_sent_flying(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case ENEMY_SENT_FLYING_START:
		enemy_sent_flying_start(object);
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

/* The hit sound, the flying animation, 2 pixels a frame the way it faces for 32 frames, its speed kept. */
void enemy_sent_flying_start(struct object *object)
{
	object->timer = 0x20u;
	vector_queue_sound(SOUND_HIT);
	object->animation = ANIMATION_RESTART | 0x18u;
	object->x_speed = 0x200;
	object->y_speed = 0;
	if ((object->attributes & OBJECT_FACES_LEFT) != 0u)
		object->x_speed = -object->x_speed;
	object->enemy_sent_flying.flight_x_speed = object->x_speed;
	object->action_step++;
}

/* Flies with gravity for its 32 frames; when a step stops it, it is lifted a pixel and keeps its speed. */
void enemy_sent_flying_step(struct object *object)
{
	if (--object->timer == 0u)
		object->action_step++;
	object->z_speed -= 0x20u;
	vector_check_landing(object);
	if ((object->blocked & BLOCKED_BY_WALL) != 0u && (object->blocked & BLOCKED_EVERYWHERE) == 0u)
	{
		object->z = (object->z & 0xFF00u) | (object->z + 1u & 0xFFu);
		object->x_speed = object->enemy_sent_flying.flight_x_speed;
	}
}
