/**
 *    Name:        objects/fat_goon_actions.c
 *    Description: the fat goons' attacks
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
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
	object->animation = 0x86u;
	object->x_speed = 0x100;
	if ((int8_t)(object->target_direction - 0x40u) < 0)
		object->x_speed = 0u - object->x_speed;
	object->timer = 0x20u;
	object->action_step++;
	vector_face_direction(object);
}

/* When the walk away ends, goes back to the fight. */
void fat_goon_back_off_end(struct object *object)
{
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
		return;
	object->state = 2u;
	object->timer = 0u;
}

/* Starts the bump's wind-up (animation B2), longer the higher the game's rank. */
void fat_goon_bump_wind_up(struct object *object)
{
	object->animation = 0xB2u;
	object->timer = 0x40u + ram.rank;
	object->action_step++;
	face_target(object);
}

/* At the animation's mark, backs the fat goon into its target with the bump's hit box and sound 7600. */
void fat_goon_bump_move(struct object *object)
{
	uint16_t command = 0;

	if ((object->animation_flags & 2u) == 0u)
		return;
	object->x_speed = 0x80;
	if ((object->attributes & 0x40u) != 0u)
		object->x_speed = 0u - object->x_speed;
	object->action_step++;
	face_movement(object);
	object->attributes ^= 0x40u;
	command = 0x7600u;
	vector_queue_sound(command);
	leftover_y = fat_goon_bump_move_box_ADDRESS;
	vector_set_hit_box(object);
}

/* When the bump's time runs out, stops and turns the fat goon round. */
void fat_goon_bump_stop(struct object *object)
{
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
		return;
	object->x_speed = 0;
	object->attributes ^= 0x40u;
	object->animation = 0x93u;
	object->action_step++;
	object->timer = 0x20u;
	leftover_y = fat_goon_body_box_ADDRESS;
	vector_set_hit_box(object);
}

/* After 32 frames goes back to the fight. */
void fat_goon_bump_end(struct object *object)
{
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->state = 2u;
		object->timer = 0u;
		return;
	}
}

/* Starts the fat goon walking towards its target for up to 64 frames. */
void fat_goon_walk_up(struct object *object)
{
	object->animation = 0x90u;
	face_target(object);
	object->x_speed = 0x180;
	object->y_speed = 0;
	if ((int8_t)(object->target_direction - 0x40u) >= 0)
		object->x_speed = 0u - object->x_speed;
	object->timer = 0x40u;
	object->action_step++;
}

/* Walks until near the target, then winds up for a time by the players in the game. */
struct object *fat_goon_walk_up_to_target(struct object *object, uint16_t steps)
{
	struct object *target = NULL;
	uint8_t timer = 0;
	uint16_t target_dx = 0, z = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->state = 2u;
		object->timer = 0u;
		return OBJECT(steps);
	}
	target = OBJECT(object->target);
	vector_measure_target(object, target);
	target_dx = object->target_dx;
	if (target_dx >= 0x20u)
		return target;
	object->x_speed = 0;
	z = target->z;
	if (z != target->floor_z)
	{
		object->timer = 1u;
		object->action_step++;
		return target;
	}
	object->animation = 0xAAu;
	target = OBJECT(fat_goon_strike_waits_by_players_ADDRESS);
	object->timer = fat_goon_strike_waits_by_players[(int8_t)ram.player_count];
	object->action_step++;
	return target;
}

/* When the wind-up ends, swings (animation A4). */
void fat_goon_walk_up_swing(struct object *object)
{
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->animation = 0xA4u;
		object->action_step++;
	}
}

/* At the swing's mark, puts out the strike's hit box. */
void fat_goon_walk_up_hit(struct object *object)
{
	if ((object->animation_flags & 2u) == 0u)
		return;
	object->action_step++;
	leftover_y = fat_goon_walk_up_hit_box_ADDRESS;
	vector_set_hit_box(object);
}

/* Takes the strike's hit box back to the body's, then waits for the animation's end. */
void fat_goon_strike_recover(struct object *object)
{
	leftover_y = fat_goon_body_box_ADDRESS;
	vector_set_hit_box(object);
	object->action_step++;
	fat_goon_strike_end(object);
}

/* When the animation ends, goes back to the fight. */
void fat_goon_strike_end(struct object *object)
{
	if ((object->animation_flags & 1u) == 0u)
		return;
	object->state = 2u;
	object->timer = 0u;
}

/* Starts the body slam's wind-up (animation AA) facing the target. */
void fat_goon_body_slam_wind_up(struct object *object)
{
	object->animation = 0xAAu;
	object->action_step++;
	face_target(object);
}

/* When the wind-up ends, jumps forward (animation A8), keeping the jump's direction. */
void fat_goon_body_slam_jump(struct object *object)
{
	if ((object->animation_flags & 1u) == 0u)
		return;
	object->x_speed = 0x200;
	if ((object->attributes & 0x40u) != 0u)
		object->x_speed = 0u - object->x_speed;
	object->fat_goon.direction = (uint8_t)(object->x_speed >> 8u);
	object->z_speed = 0x600;
	object->animation = 0xA8u;
	object->timer = 0x20u;
	object->action_step++;
}

/* Falls with the body slam's hit box once the jump has risen; on landing takes the body's hit box. */
void fat_goon_body_slam_fall(struct object *object)
{
	uint32_t landed = 0;
	uint8_t timer = 0;

	object->z_speed -= 0x40u;
	landed = vector_check_landing(object);
	if (landed == 0u)
	{
		timer = object->timer;
		object->timer = timer - 1u;
		if (timer != 1u)
			return;
		leftover_y = fat_goon_body_slam_fall_box_ADDRESS;
		vector_set_hit_box(object);
		return;
	}
	object->x_speed = 0;
	leftover_y = fat_goon_body_box_ADDRESS;
	vector_set_hit_box(object);
	object->timer = 4u;
	object->action_step++;
}

/* After landing, bounces back the other way (animation A9). */
void fat_goon_body_slam_bounce(struct object *object)
{
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
		return;
	object->animation = 0xA9u;
	if ((int8_t)object->fat_goon.direction >= 0)
		object->x_speed = 0u - object->x_speed;
	object->timer = 8u;
	object->action_step++;
}

/* After 8 frames goes back to the fight. */
void fat_goon_body_slam_end(struct object *object)
{
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
		return;
	object->state = 2u;
	object->timer = 0u;
}

/* Winds up (animation AA) for a time by the players in the game, at once if the target is in the air. */
uint16_t fat_goon_strike_wind_up(struct object *object)
{
	uint16_t waits = 0;
	struct object *target = NULL;
	uint16_t z = 0;

	target = OBJECT(object->target);
	z = target->z;
	if (z != target->floor_z)
	{
		object->timer = 1u;
		object->action_step++;
		face_target(object);
		return ADDRESS(target);
	}
	object->animation = 0xAAu;
	waits = fat_goon_strike_waits_by_players_ADDRESS;
	object->timer = fat_goon_strike_waits_by_players[(int8_t)ram.player_count];
	object->action_step++;
	face_target(object);
	return waits;
}

/* When the wind-up ends, swings (animation AB). */
void fat_goon_strike_swing(struct object *object)
{
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
		return;
	object->animation = 0xABu;
	object->action_step++;
	face_target(object);
}

/* At the swing's mark, puts out the strike's hit box. */
void fat_goon_strike_hit(struct object *object)
{
	if ((object->animation_flags & 2u) == 0u)
		return;
	leftover_y = fat_goon_strike_hit_box_ADDRESS;
	vector_set_hit_box(object);
	object->action_step++;
}

/* When the wind-up ends, swings further out (animation A3). */
void fat_goon_reach_strike_swing(struct object *object)
{
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
		return;
	object->animation = 0xA3u;
	object->action_step++;
	face_target(object);
}

/* At the swing's mark, puts out the longer strike's hit box. */
void fat_goon_reach_strike_hit(struct object *object)
{
	if ((object->animation_flags & 2u) == 0u)
		return;
	leftover_y = fat_goon_reach_strike_hit_box_ADDRESS;
	vector_set_hit_box(object);
	object->action_step++;
}

/* Does nothing: action 0D starts here and never leaves. */
void fat_goon_action_wait(void)
{
}

/* Starts the heavy strike's swing (animation A3) facing the target. */
void fat_goon_heavy_strike_swing(struct object *object)
{
	object->animation = 0xA3u;
	face_target(object);
	object->action_step++;
}

/* At the swing's mark, puts out the heavy strike's hit box with sound 2000. */
void fat_goon_heavy_strike_hit(struct object *object)
{
	uint16_t command = 0;

	if ((object->animation_flags & 2u) == 0u)
		return;
	leftover_y = fat_goon_heavy_strike_hit_box_ADDRESS;
	vector_set_hit_box(object);
	object->action_step++;
	command = 0x2000u;
	vector_queue_sound(command);
}

/* Heads for its target to grab it, unless the target is gone or already held. */
struct object *fat_goon_grab_approach(struct object *object)
{
	uint8_t direction = 0;
	uint16_t direction_word = 0, heading = 0;
	struct object *target = NULL;

	target = OBJECT(object->target);
	if ((int8_t)target->state < 0 || target->player.hold_presses != 0u)
	{
		object->state = 2u;
		object->timer = 0u;
		return target;
	}
	face_target(object);
	object->timer = 0x40u;
	direction_word = vector_direction_to(object, target);
	direction = (uint8_t)(direction_word >> 8);
	heading = ((uint32_t)direction << 8) | 0x30u;
	vector_set_speed_by_direction(object, heading);
	object->action_step++;
	enemy_restart_walk_animation(object);
	return target;
}

/* Closes in on the target and, when level with it on the floor, holds it (the animation by the held
   character). */
struct object *fat_goon_grab(struct object *object)
{
	uint8_t action_or_floor_high = 0, action_or_floor_low = 0, direction = 0;
	uint16_t direction_word = 0, heading = 0;
	struct object *target = NULL;
	uint8_t target_player_bits = 0;
	uint8_t timer = 0;
	uint16_t target_dx = 0, target_dy = 0, floor_z = 0, target_x = 0, target_y = 0;
	uint32_t action_halfword = 0, action_halfword_2 = 0;

	target = OBJECT(object->target);
	if ((object->flags & 0x20u) == 0u)
	{
		if ((int8_t)target->state < 0)
		{
			object->state = 2u;
			object->timer = 0u;
			return target;
		}
		timer = object->timer;
		object->timer = timer - 1u;
		if (timer == 1u)
		{
			object->state = 2u;
			object->timer = 0u;
			return target;
		}
		direction_word = vector_direction_to(object, target);
		direction = (uint8_t)(direction_word >> 8);
		heading = ((uint32_t)direction << 8) | 0x20u;
		vector_set_speed_by_direction(object, heading);
		vector_choose_walk_animation(object);
		return target;
	}
	if (target->player.blink_frames != 0u)
	{
		action_or_floor_high = 0xBu;
		action_or_floor_low = 0u;
		action_halfword = ((uint32_t)action_or_floor_high << 8) | action_or_floor_low;
		object->action = (uint8_t)(action_halfword >> 8u);
		object->action_step = (uint8_t)action_halfword;
		object->x_speed = 0;
		object->y_speed = 0;
		return target;
	}
	if (target->player.hold_presses != 0u)
	{
		action_or_floor_high = 0xCu;
		action_or_floor_low = 0u;
		action_halfword_2 = ((uint32_t)action_or_floor_high << 8) | action_or_floor_low;
		object->action = (uint8_t)(action_halfword_2 >> 8u);
		object->action_step = (uint8_t)action_halfword_2;
		object->x_speed = 0;
		object->y_speed = 0;
		return target;
	}
	if (ADDRESS(target) != object->hit_by)
	{
		if ((int8_t)target->state < 0)
		{
			object->state = 2u;
			object->timer = 0u;
			return target;
		}
		timer = object->timer;
		object->timer = timer - 1u;
		if (timer == 1u)
		{
			object->state = 2u;
			object->timer = 0u;
			return target;
		}
		direction_word = vector_direction_to(object, target);
		direction = (uint8_t)(direction_word >> 8);
		heading = ((uint32_t)direction << 8) | 0x20u;
		vector_set_speed_by_direction(object, heading);
		vector_choose_walk_animation(object);
		return target;
	}
	target_dx = object->target_dx;
	if (target_dx >= 8u)
	{
		if ((int8_t)target->state < 0)
		{
			object->state = 2u;
			object->timer = 0u;
			return target;
		}
		timer = object->timer;
		object->timer = timer - 1u;
		if (timer == 1u)
		{
			object->state = 2u;
			object->timer = 0u;
			return target;
		}
		direction_word = vector_direction_to(object, target);
		direction = (uint8_t)(direction_word >> 8);
		heading = ((uint32_t)direction << 8) | 0x20u;
		vector_set_speed_by_direction(object, heading);
		vector_choose_walk_animation(object);
		return target;
	}
	target_dy = object->target_dy;
	if (target_dy >= 4u)
	{
		if ((int8_t)target->state < 0)
		{
			object->state = 2u;
			object->timer = 0u;
			return target;
		}
		timer = object->timer;
		object->timer = timer - 1u;
		if (timer == 1u)
		{
			object->state = 2u;
			object->timer = 0u;
			return target;
		}
		direction_word = vector_direction_to(object, target);
		direction = (uint8_t)(direction_word >> 8);
		heading = ((uint32_t)direction << 8) | 0x20u;
		vector_set_speed_by_direction(object, heading);
		vector_choose_walk_animation(object);
		return target;
	}
	floor_z = target->floor_z;
	action_or_floor_high = (uint8_t)(floor_z >> 8);
	action_or_floor_low = (uint8_t)floor_z;
	if ((uint16_t)(((uint32_t)action_or_floor_high << 8) | action_or_floor_low) != target->z || (uint16_t)(((uint32_t)action_or_floor_high << 8) | action_or_floor_low) != object->floor_z)
	{
		if ((int8_t)target->state < 0)
		{
			object->state = 2u;
			object->timer = 0u;
			return target;
		}
		timer = object->timer;
		object->timer = timer - 1u;
		if (timer == 1u)
		{
			object->state = 2u;
			object->timer = 0u;
			return target;
		}
		direction_word = vector_direction_to(object, target);
		direction = (uint8_t)(direction_word >> 8);
		heading = ((uint32_t)direction << 8) | 0x20u;
		vector_set_speed_by_direction(object, heading);
		vector_choose_walk_animation(object);
		return target;
	}
	vector_enemy_leave_side(object, target);
	target->player.holder = ADDRESS(object);
	target->player.hold_presses = 0xCu;
	target->flags |= 0x20u;
	target->hit = 3u;
	object->x_speed = 0;
	object->y_speed = 0;
	target_x = target->x;
	object->x = target_x;
	target_y = target->y;
	object->y = target_y;
	ram.grab_facing = (target->attributes & 0x40u) ^ 0x40u;
	object->attributes = (object->attributes & 0xBFu) | ram.grab_facing;
	target_player_bits = target->shadow_player & 0x70u;
	object->points = (object->points & 0x8Fu) | target_player_bits;
	object->animation = fat_goon_hold_animations[(((target->shadow_player >> 1) >> 1) >> 1) >> 1] | 0x80u;
	object->timer = 6u;
	object->action_step++;
	leftover_y = fat_goon_hold_animations_ADDRESS;
	return target;
}

/* Squeezes the held player (sound 2000 every 16 frames) until it breaks free, which costs the fat goon
   life, or is beaten. */
struct object *fat_goon_squeeze(struct object *object)
{
	uint8_t vitality = 0;
	uint16_t command = 0;
	struct object *target = NULL;

	object->timer--;
	if ((object->timer & 0xFu) == 0u)
	{
		command = 0x2000u;
		vector_queue_sound(command);
	}
	object->attack = 0u;
	target = OBJECT(object->target);
	if (target->player.hold_presses == 0u)
	{
		vitality = object->vitality - 3u;
		object->vitality = vitality;
		if ((int8_t)vitality < 0)
			object->vitality = 0u;
		object->attack = 0u;
		object->flags = 0x88u;
		object->state = 4u;
		object->action = (ram.random_number & 1u) + 2u;
		object->action_step = 0u;
		return target;
	}
	if (target->vitality == 0u)
	{
		object->attack = 0u;
		object->state = 2u;
		object->timer = 0u;
		return target;
	}
	if (object->fat_goon.squeeze_step == 2u)
	{
		object->fat_goon.squeeze_step++;
		object->action_step = 3u;
	}
	return target;
}

/* When the squeeze's animation ends, starts it again, and squeezes. */
struct object *fat_goon_squeeze_again(struct object *object)
{
	if (object->animation_flags & 1u)
	{
		object->fat_goon.squeeze_step = 1u;
		object->action_step--;
	}
	return fat_goon_squeeze(object);
}
