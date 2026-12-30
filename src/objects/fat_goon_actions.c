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
	goon_back_off_start(object);
}

/* When the walk away ends, goes back to the fight. */
void fat_goon_back_off_end(struct object *object)
{
	enemy_end_action_with_time(object);
}

/* Starts the bump's wind-up, longer the higher the game's rank. */
void fat_goon_bump_wind_up(struct object *object)
{
	object->animation = ANIMATION_RESTART | 50;
	object->timer = 64 + ram.rank;
	object->action_step++;
	face_target(object);
}

/* At the animation's mark, backs the fat goon into its target with the bump's hit box and sound. */
void fat_goon_bump_move(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_MARK))
		return;
	object->x_speed = PIXELS(1) / 2;
	if (object->attributes & OBJECT_FACES_LEFT)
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
	if (--object->timer != 0)
		return;
	object->x_speed = 0;
	object->attributes ^= OBJECT_FACES_LEFT;
	object->animation = ANIMATION_RESTART | 19;
	object->action_step++;
	object->timer = 32;
	vector_set_hit_box(object, fat_goon_body_box);
}

/* After 32 frames goes back to the fight. */
void fat_goon_bump_end(struct object *object)
{
	if (--object->timer == 0)
	{
		object->state = ENEMY_THINK;
		object->timer = 0;
	}
}

/* Starts the fat goon walking towards its target for up to 64 frames. */
void fat_goon_walk_up(struct object *object)
{
	object->animation = ANIMATION_RESTART | 16;
	face_target(object);
	object->x_speed = PIXELS(3) / 2;
	object->y_speed = 0;
	if (object->target_direction >= TURN / 4 && object->target_direction < (TURN * 3) / 4)
		object->x_speed = -object->x_speed;
	object->timer = 64;
	object->action_step++;
}

/* Winds up for a time by the players in the game, or strikes at once if the target is in the air. */
static void fat_goon_wind_up(struct object *object, struct object *target)
{
	if (target->z != target->floor_z)
		object->timer = 1;
	else
	{
		object->animation = ANIMATION_RESTART | 42;
		object->timer = fat_goon_strike_waits_by_players[ram.player_count];
	}
	object->action_step++;
}

/* Walks until near the target, then winds up for a time by the players in the game. */
void fat_goon_walk_up_to_target(struct object *object)
{
	if (--object->timer == 0)
	{
		object->state = ENEMY_THINK;
		object->timer = 0;
		return;
	}
	struct object *target = target_of(object);
	vector_measure_target(object, target);
	if (object->target_dx >= 32)
		return;
	object->x_speed = 0;
	fat_goon_wind_up(object, target);
}

/* When the wind-up ends, swings. */
void fat_goon_walk_up_swing(struct object *object)
{
	if (--object->timer == 0)
	{
		object->animation = ANIMATION_RESTART | 36;
		object->action_step++;
	}
}

/* At the swing's mark, puts out the strike's hit box. */
void fat_goon_walk_up_hit(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_MARK))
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
	enemy_end_action_with_animation(object);
}

/* Starts the body slam's wind-up facing the target. */
void fat_goon_body_slam_wind_up(struct object *object)
{
	object->animation = ANIMATION_RESTART | 42;
	object->action_step++;
	face_target(object);
}

/* When the wind-up ends, jumps forward, keeping the jump's direction. */
void fat_goon_body_slam_jump(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_ENDED))
		return;
	object->x_speed = PIXELS(2);
	if (object->attributes & OBJECT_FACES_LEFT)
		object->x_speed = -object->x_speed;
	object->fat_goon.direction = object->x_speed >> 8;
	object->z_speed = PIXELS(6);
	object->animation = ANIMATION_RESTART | 40;
	object->timer = 32;
	object->action_step++;
}

/* Falls with the body slam's hit box once the jump has risen; on landing takes the body's hit box. */
void fat_goon_body_slam_fall(struct object *object)
{
	object->z_speed -= PIXELS(1) / 4;
	if (!vector_check_landing(object))
	{
		if (--object->timer != 0)
			return;
		vector_set_hit_box(object, fat_goon_body_slam_fall_box);
		return;
	}
	object->x_speed = 0;
	vector_set_hit_box(object, fat_goon_body_box);
	object->timer = 4;
	object->action_step++;
}

/* After landing, bounces back the other way. */
void fat_goon_body_slam_bounce(struct object *object)
{
	if (--object->timer != 0)
		return;
	object->animation = ANIMATION_RESTART | 41;
	if (object->fat_goon.direction >= 0)
		object->x_speed = -object->x_speed;
	object->timer = 8;
	object->action_step++;
}

/* After 8 frames goes back to the fight. */
void fat_goon_body_slam_end(struct object *object)
{
	enemy_end_action_with_time(object);
}

/* Winds up for a time that depends on the players in the game, or for just one frame if the target is in
   the air. */
void fat_goon_strike_wind_up(struct object *object)
{
	fat_goon_wind_up(object, target_of(object));
	face_target(object);
}

/* When the wind-up ends, swings. */
void fat_goon_strike_swing(struct object *object)
{
	if (--object->timer != 0)
		return;
	object->animation = ANIMATION_RESTART | 43;
	object->action_step++;
	face_target(object);
}

/* At the swing's mark, puts out the strike's hit box. */
void fat_goon_strike_hit(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_MARK))
		return;
	vector_set_hit_box(object, fat_goon_strike_hit_box);
	object->action_step++;
}

/* When the wind-up ends, swings further out. */
void fat_goon_reach_strike_swing(struct object *object)
{
	enemy_strike_after_wait(object, ANIMATION_RESTART | 35);
}

/* At the swing's mark, puts out the longer strike's hit box. */
void fat_goon_reach_strike_hit(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_MARK))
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
	object->animation = ANIMATION_RESTART | 35;
	face_target(object);
	object->action_step++;
}

/* At the swing's mark, puts out the heavy strike's hit box with its sound. */
void fat_goon_heavy_strike_hit(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_MARK))
		return;
	vector_set_hit_box(object, fat_goon_heavy_strike_hit_box);
	object->action_step++;
	vector_queue_sound(SOUND_THUD);
}

/* Heads for its target to grab it, unless the target is gone or already held. */
void fat_goon_grab_approach(struct object *object)
{
	enemy_start_grab(object);
}

/* Closes in on the target and, when level with it on the floor, holds it (the animation by the held
   character). */
void fat_goon_grab(struct object *object)
{
	struct object *target = target_of(object);

	if (!(object->flags & OBJECT_WAS_HIT))
	{
		enemy_walk_to_grab(object, target, WALK_PIXELS(2));
		return;
	}
	if (target->player.blink_frames != 0)
	{
		object->action = ATTACK_FAT_GOON_STRIKE;
		object->action_step = 0;
		object->x_speed = 0;
		object->y_speed = 0;
		return;
	}
	if (target->player.hold_presses != 0)
	{
		object->action = ATTACK_FAT_GOON_REACH_STRIKE;
		object->action_step = 0;
		object->x_speed = 0;
		object->y_speed = 0;
		return;
	}
	if (target != hitter_of(object) || object->target_dx >= 8 || object->target_dy >= 4)
	{
		enemy_walk_to_grab(object, target, WALK_PIXELS(2));
		return;
	}
	int16_t action_or_floor = target->floor_z;
	if (action_or_floor != target->z || action_or_floor != object->floor_z)
	{
		enemy_walk_to_grab(object, target, WALK_PIXELS(2));
		return;
	}
	enemy_hold_player(object, target);
	ram.grab_facing = (target->attributes & OBJECT_FACES_LEFT) ^ 0x40;
	object->attributes = (object->attributes & ~OBJECT_FACES_LEFT) | ram.grab_facing;
	object->points = (object->points & ~(POINTS_FOR_NO_ONE | POINTS_PLAYER)) | (target->shadow_player & (POINTS_FOR_NO_ONE | POINTS_PLAYER));
	object->animation = fat_goon_hold_animations[target->shadow_player >> 4] | ANIMATION_RESTART;
	object->timer = 6;
	object->action_step++;
}

/* Squeezes the held player, with a sound every 16 frames, until it breaks free, which costs the fat goon
   life, or is beaten. */
void fat_goon_squeeze(struct object *object)
{
	if (!(--object->timer & 0xF))
		vector_queue_sound(SOUND_THUD);
	if (enemy_check_held_player(object))
		return;
	if (object->fat_goon.squeeze_step == 2)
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
		object->fat_goon.squeeze_step = 1;
		object->action_step--;
	}
	fat_goon_squeeze(object);
}
