/**
 *    Name:        objects/fat_goon_actions.c
 *    Description: the fat goons' attacks
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Starts the fat goon walking away from its target for 32 frames. */
void fat_goon_back_off(struct object *object)
{
	face_target(object);
	object->animation = ANIMATION_RESTART | 6u;
	object->x_speed = 0x100;
	if (object->target_direction < 0x40u || object->target_direction >= 0xC0u)
		object->x_speed = -object->x_speed;
	object->timer = 0x20u;
	object->action_step++;
	vector_face_direction(object);
}

/* When the walk away ends, goes back to the fight. */
void fat_goon_back_off_end(struct object *object)
{
	if (--object->timer != 0u)
		return;
	object->state = ENEMY_THINK;
	object->timer = 0u;
}

/* Starts the bump's wind-up, longer the higher the game's rank. */
void fat_goon_bump_wind_up(struct object *object)
{
	object->animation = ANIMATION_RESTART | 0x32u;
	object->timer = 0x40u + ram.rank;
	object->action_step++;
	face_target(object);
}

/* At the animation's mark, backs the fat goon into its target with the bump's hit box and sound. */
void fat_goon_bump_move(struct object *object)
{
	if ((object->animation_flags & ANIMATION_MARK) == 0u)
		return;
	object->x_speed = 0x80;
	if ((object->attributes & OBJECT_FACES_LEFT) != 0u)
		object->x_speed = -object->x_speed;
	object->action_step++;
	face_movement(object);
	object->attributes ^= OBJECT_FACES_LEFT;
	vector_queue_sound(SOUND_CHARGE);
	vector_set_hit_box(object, fat_goon_bump_move_box);
}

/* When the bump's time runs out, stops and turns the fat goon round. */
void fat_goon_bump_stop(struct object *object)
{
	if (--object->timer != 0u)
		return;
	object->x_speed = 0;
	object->attributes ^= OBJECT_FACES_LEFT;
	object->animation = ANIMATION_RESTART | 0x13u;
	object->action_step++;
	object->timer = 0x20u;
	vector_set_hit_box(object, fat_goon_body_box);
}

/* After 32 frames goes back to the fight. */
void fat_goon_bump_end(struct object *object)
{
	if (--object->timer == 0u)
	{
		object->state = ENEMY_THINK;
		object->timer = 0u;
		return;
	}
}

/* Starts the fat goon walking towards its target for up to 64 frames. */
void fat_goon_walk_up(struct object *object)
{
	object->animation = ANIMATION_RESTART | 0x10u;
	face_target(object);
	object->x_speed = 0x180;
	object->y_speed = 0;
	if (object->target_direction >= 0x40u && object->target_direction < 0xC0u)
		object->x_speed = -object->x_speed;
	object->timer = 0x40u;
	object->action_step++;
}

/* Walks until near the target, then winds up for a time by the players in the game. */
void fat_goon_walk_up_to_target(struct object *object)
{
	struct object *target = NULL;

	if (--object->timer == 0u)
	{
		object->state = ENEMY_THINK;
		object->timer = 0u;
		return;
	}
	target = OBJECT(object->target);
	vector_measure_target(object, target);
	if (object->target_dx >= 0x20u)
		return;
	object->x_speed = 0;
	if (target->z != target->floor_z)
	{
		object->timer = 1u;
		object->action_step++;
		return;
	}
	object->animation = ANIMATION_RESTART | 0x2Au;
	object->timer = fat_goon_strike_waits_by_players[ram.player_count];
	object->action_step++;
}

/* When the wind-up ends, swings. */
void fat_goon_walk_up_swing(struct object *object)
{
	if (--object->timer == 0u)
	{
		object->animation = ANIMATION_RESTART | 0x24u;
		object->action_step++;
	}
}

/* At the swing's mark, puts out the strike's hit box. */
void fat_goon_walk_up_hit(struct object *object)
{
	if ((object->animation_flags & ANIMATION_MARK) == 0u)
		return;
	object->action_step++;
	vector_set_hit_box(object, fat_goon_walk_up_hit_box);
}

/* Takes the strike's hit box back to the body's, then waits for the animation's end. */
void fat_goon_strike_recover(struct object *object)
{
	vector_set_hit_box(object, fat_goon_body_box);
	object->action_step++;
	fat_goon_strike_end(object);
}

/* When the animation ends, goes back to the fight. */
void fat_goon_strike_end(struct object *object)
{
	if ((object->animation_flags & ANIMATION_ENDED) == 0u)
		return;
	object->state = ENEMY_THINK;
	object->timer = 0u;
}

/* Starts the body slam's wind-up facing the target. */
void fat_goon_body_slam_wind_up(struct object *object)
{
	object->animation = ANIMATION_RESTART | 0x2Au;
	object->action_step++;
	face_target(object);
}

/* When the wind-up ends, jumps forward, keeping the jump's direction. */
void fat_goon_body_slam_jump(struct object *object)
{
	if ((object->animation_flags & ANIMATION_ENDED) == 0u)
		return;
	object->x_speed = 0x200;
	if ((object->attributes & OBJECT_FACES_LEFT) != 0u)
		object->x_speed = -object->x_speed;
	object->fat_goon.direction = object->x_speed >> 8;
	object->z_speed = 0x600;
	object->animation = ANIMATION_RESTART | 0x28u;
	object->timer = 0x20u;
	object->action_step++;
}

/* Falls with the body slam's hit box once the jump has risen; on landing takes the body's hit box. */
void fat_goon_body_slam_fall(struct object *object)
{
	object->z_speed -= 0x40u;
	if (vector_check_landing(object) == 0u)
	{
		if (--object->timer != 0u)
			return;
		vector_set_hit_box(object, fat_goon_body_slam_fall_box);
		return;
	}
	object->x_speed = 0;
	vector_set_hit_box(object, fat_goon_body_box);
	object->timer = 4u;
	object->action_step++;
}

/* After landing, bounces back the other way. */
void fat_goon_body_slam_bounce(struct object *object)
{
	if (--object->timer != 0u)
		return;
	object->animation = ANIMATION_RESTART | 0x29u;
	if (object->fat_goon.direction >= 0)
		object->x_speed = -object->x_speed;
	object->timer = 8u;
	object->action_step++;
}

/* After 8 frames goes back to the fight. */
void fat_goon_body_slam_end(struct object *object)
{
	if (--object->timer != 0u)
		return;
	object->state = ENEMY_THINK;
	object->timer = 0u;
}

/* Winds up for a time that depends on the players in the game, or for just one frame if the target is in
   the air. */
void fat_goon_strike_wind_up(struct object *object)
{
	struct object *target = NULL;

	target = OBJECT(object->target);
	if (target->z != target->floor_z)
	{
		object->timer = 1u;
		object->action_step++;
		face_target(object);
		return;
	}
	object->animation = ANIMATION_RESTART | 0x2Au;
	object->timer = fat_goon_strike_waits_by_players[ram.player_count];
	object->action_step++;
	face_target(object);
}

/* When the wind-up ends, swings. */
void fat_goon_strike_swing(struct object *object)
{
	if (--object->timer != 0u)
		return;
	object->animation = ANIMATION_RESTART | 0x2Bu;
	object->action_step++;
	face_target(object);
}

/* At the swing's mark, puts out the strike's hit box. */
void fat_goon_strike_hit(struct object *object)
{
	if ((object->animation_flags & ANIMATION_MARK) == 0u)
		return;
	vector_set_hit_box(object, fat_goon_strike_hit_box);
	object->action_step++;
}

/* When the wind-up ends, swings further out. */
void fat_goon_reach_strike_swing(struct object *object)
{
	if (--object->timer != 0u)
		return;
	object->animation = ANIMATION_RESTART | 0x23u;
	object->action_step++;
	face_target(object);
}

/* At the swing's mark, puts out the longer strike's hit box. */
void fat_goon_reach_strike_hit(struct object *object)
{
	if ((object->animation_flags & ANIMATION_MARK) == 0u)
		return;
	vector_set_hit_box(object, fat_goon_reach_strike_hit_box);
	object->action_step++;
}

/* Does nothing: the fat goon's action that starts here never leaves. */
void fat_goon_action_wait(void)
{
}

/* Starts the heavy strike's swing facing the target. */
void fat_goon_heavy_strike_swing(struct object *object)
{
	object->animation = ANIMATION_RESTART | 0x23u;
	face_target(object);
	object->action_step++;
}

/* At the swing's mark, puts out the heavy strike's hit box with its sound. */
void fat_goon_heavy_strike_hit(struct object *object)
{
	if ((object->animation_flags & ANIMATION_MARK) == 0u)
		return;
	vector_set_hit_box(object, fat_goon_heavy_strike_hit_box);
	object->action_step++;
	vector_queue_sound(SOUND_THUD);
}

/* Heads for its target to grab it, unless the target is gone or already held. */
void fat_goon_grab_approach(struct object *object)
{
	struct object *target = NULL;

	target = OBJECT(object->target);
	if ((target->state & 0x80u) != 0u || target->player.hold_presses != 0u)
	{
		object->state = ENEMY_THINK;
		object->timer = 0u;
		return;
	}
	face_target(object);
	object->timer = 0x40u;
	vector_set_speed_by_direction(object, vector_direction_to(object, target), 0x30u);
	object->action_step++;
	enemy_restart_walk_animation(object);
}

/* Closes in on the target and, when level with it on the floor, holds it (the animation by the held
   character). */
void fat_goon_grab(struct object *object)
{
	int16_t action_or_floor = 0;
	struct object *target = NULL;

	target = OBJECT(object->target);
	if ((object->flags & OBJECT_WAS_HIT) == 0u)
	{
		if ((target->state & 0x80u) != 0u)
		{
			object->state = ENEMY_THINK;
			object->timer = 0u;
			return;
		}
		if (--object->timer == 0u)
		{
			object->state = ENEMY_THINK;
			object->timer = 0u;
			return;
		}
		vector_set_speed_by_direction(object, vector_direction_to(object, target), 0x20u);
		vector_choose_walk_animation(object);
		return;
	}
	if (target->player.blink_frames != 0u)
	{
		object->action = ATTACK_FAT_GOON_STRIKE;
		object->action_step = 0u;
		object->x_speed = 0;
		object->y_speed = 0;
		return;
	}
	if (target->player.hold_presses != 0u)
	{
		object->action = ATTACK_FAT_GOON_REACH_STRIKE;
		object->action_step = 0u;
		object->x_speed = 0;
		object->y_speed = 0;
		return;
	}
	if (ADDRESS(target) != object->hit_by)
	{
		if ((target->state & 0x80u) != 0u)
		{
			object->state = ENEMY_THINK;
			object->timer = 0u;
			return;
		}
		if (--object->timer == 0u)
		{
			object->state = ENEMY_THINK;
			object->timer = 0u;
			return;
		}
		vector_set_speed_by_direction(object, vector_direction_to(object, target), 0x20u);
		vector_choose_walk_animation(object);
		return;
	}
	if (object->target_dx >= 8u)
	{
		if ((target->state & 0x80u) != 0u)
		{
			object->state = ENEMY_THINK;
			object->timer = 0u;
			return;
		}
		if (--object->timer == 0u)
		{
			object->state = ENEMY_THINK;
			object->timer = 0u;
			return;
		}
		vector_set_speed_by_direction(object, vector_direction_to(object, target), 0x20u);
		vector_choose_walk_animation(object);
		return;
	}
	if (object->target_dy >= 4u)
	{
		if ((target->state & 0x80u) != 0u)
		{
			object->state = ENEMY_THINK;
			object->timer = 0u;
			return;
		}
		if (--object->timer == 0u)
		{
			object->state = ENEMY_THINK;
			object->timer = 0u;
			return;
		}
		vector_set_speed_by_direction(object, vector_direction_to(object, target), 0x20u);
		vector_choose_walk_animation(object);
		return;
	}
	action_or_floor = target->floor_z;
	if (action_or_floor != target->z || action_or_floor != object->floor_z)
	{
		if ((target->state & 0x80u) != 0u)
		{
			object->state = ENEMY_THINK;
			object->timer = 0u;
			return;
		}
		if (--object->timer == 0u)
		{
			object->state = ENEMY_THINK;
			object->timer = 0u;
			return;
		}
		vector_set_speed_by_direction(object, vector_direction_to(object, target), 0x20u);
		vector_choose_walk_animation(object);
		return;
	}
	vector_enemy_leave_side(object, target);
	target->player.holder = ADDRESS(object);
	target->player.hold_presses = 0xCu;
	target->flags |= OBJECT_WAS_HIT;
	target->hit = HIT_GRAB;
	object->x_speed = 0;
	object->y_speed = 0;
	object->x = target->x;
	object->y = target->y;
	ram.grab_facing = (target->attributes & OBJECT_FACES_LEFT) ^ 0x40u;
	object->attributes = (object->attributes & ~OBJECT_FACES_LEFT) | ram.grab_facing;
	object->points = (object->points & ~(POINTS_FOR_NO_ONE | POINTS_PLAYER)) | (target->shadow_player & (POINTS_FOR_NO_ONE | POINTS_PLAYER));
	object->animation = fat_goon_hold_animations[target->shadow_player >> 4] | ANIMATION_RESTART;
	object->timer = 6u;
	object->action_step++;
}

/* Squeezes the held player, with a sound every 16 frames, until it breaks free, which costs the fat goon
   life, or is beaten. */
void fat_goon_squeeze(struct object *object)
{
	struct object *target = NULL;

	if ((--object->timer & 0xFu) == 0u)
		vector_queue_sound(SOUND_THUD);
	object->attack = HIT_NONE;
	target = OBJECT(object->target);
	if (target->player.hold_presses == 0u)
	{
		object->vitality -= 3u;
		if ((object->vitality & 0x80u) != 0u)
			object->vitality = 0u;
		object->attack = HIT_NONE;
		object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
		object->state = 4u;
		object->action = (ram.random_number & 1u) + 2u;
		object->action_step = 0u;
		return;
	}
	if (target->vitality == 0u)
	{
		object->attack = HIT_NONE;
		object->state = ENEMY_THINK;
		object->timer = 0u;
		return;
	}
	if (object->fat_goon.squeeze_step == 2u)
	{
		object->fat_goon.squeeze_step++;
		object->action_step = FAT_GOON_SQUEEZE_AGAIN;
	}
}

/* When the squeeze's animation ends, starts it again, and squeezes. */
void fat_goon_squeeze_again(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
	{
		object->fat_goon.squeeze_step = 1u;
		object->action_step--;
	}
	fat_goon_squeeze(object);
}
