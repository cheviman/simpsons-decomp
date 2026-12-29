/**
 *    Name:        enemies/cloud_devil.c
 *    Description: stage 6's devil on a cloud (type F2) and its lightning bolt (4D40 type 28)
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Sets the lightning bolt up below the cloud with its sound. */
uint16_t lightning_bolt_setup(struct object *object)
{
	uint16_t command = 0, setup = 0;
	uint16_t z = 0, bolt_z = 0;

	setup = lightning_bolt_object_setup_ADDRESS;
	vector_object_setup(object, setup);
	object->attributes = (object->attributes & 0xCFu) | 0x10u;
	z = object->z;
	bolt_z = z - 0x30u;
	object->z = bolt_z;
	command = 0x4C00u;
	vector_queue_sound(command);
	object->state++;
	return setup;
}

/* Frees the bolt's slot when its animation ends. */
void lightning_bolt_end(struct object *object)
{
	if (object->animation_flags & 1u)
		object->flags = 0u;
}

/* Sets the devil up, hidden, at its height, with its x, heading and sweep from the cloud_devil tables by
   its parameter and 600 frames to stay. */
void cloud_devil_setup(struct object *object)
{
	uint8_t variant = 0;
	uint16_t setup = 0;
	uint16_t start_x = 0;

	setup = cloud_devil_object_setup_ADDRESS;
	vector_object_setup(object, setup);
	object->flags = 4u;
	variant = object->parameter;
	object->cloud_devil.sweep_way = cloud_devil_sweep_ways[(int8_t)variant];
	object->cloud_devil.heading = (object->cloud_devil.heading & 0xFFu) | ((cloud_devil_headings[(int8_t)variant] & 0xFFu) << 8u);
	object->cloud_devil.sweep_rate = cloud_devil_sweep_rates[(int8_t)variant];
	start_x = cloud_devil_start_x[(int8_t)((uint8_t)((uint32_t)object->parameter << 1)) / 2];
	object->x = start_x;
	object->z = 0x40u;
	object->timer = 0x80u;
	object->cloud_devil.stay_time = 0x258u;
	vector_choose_nearest_player(object);
	object->state++;
}

/* The devil's way in, by its action_step. */
void cloud_devil_come_in(struct object *object)
{
	switch ((int8_t)(uint8_t)((uint32_t)object->action_step << 1))
	{
	case 0:
		cloud_devil_appear(object);
		return;
	case 2:
		cloud_devil_start_flying(object);
		return;
	case 4:
		cloud_devil_wait_to_fly(object);
		return;
	}
}

/* Shows the devil appearing, bobbing, with a sound. */
void cloud_devil_appear(struct object *object)
{
	uint16_t command = 0;

	cloud_devil_bob_in(object);
	object->flags = 0x88u;
	command = 0x6C00u;
	vector_queue_sound(command);
	object->animation = 0x84u;
	object->action_step++;
}

/* When it has appeared, sets the devil flying at the nearest player with a wait before its first bolt. */
void cloud_devil_start_flying(struct object *object)
{
	uint16_t command = 0;

	if ((object->animation_flags & 1u) == 0u)
		return;
	object->animation = 0x81u;
	if (object->parameter != 3u)
	{
		if (object->parameter == 2u)
		{
			command = 0x4B00u;
			vector_queue_sound(command);
		}
		cloud_devil_take_off(object);
		return;
	}
	object->timer = 8u;
	object->action_step++;
}

/* Counts a short wait down before the devil flies. */
void cloud_devil_wait_to_fly(struct object *object)
{
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
		return;
	cloud_devil_take_off(object);
}

/* Makes the devil hittable and sends it flying at the nearest player, with its first wait before a bolt
   and its speeds. */
void cloud_devil_take_off(struct object *object)
{
	object->flags = 0xC8u;
	vector_choose_nearest_player(object);
	cloud_devil_choose_shot_wait(object);
	cloud_devil_set_speeds(object);
	object->state++;
	object->action = 0u;
	object->action_step = 0u;
}

/* Flies the devil around its player, bobbing, until its next bolt is due, then turns it to face him;
   when its stay (stay_time) is over, it rises off the screen and goes. */
void cloud_devil_fly(struct object *object)
{
	uint8_t attributes = 0;
	uint8_t timer = 0;
	uint16_t z = 0, devil_x = 0;

	if (object->cloud_devil.stay_time == 0u)
	{
		cloud_devil_steer(object);
		object->z_speed = 0x100;
		z = object->z;
		if (z >= 0x100u)
			object->flags = 0u;
		return;
	}
	object->cloud_devil.stay_time--;
	cloud_devil_bob(object);
	cloud_devil_steer(object);
	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
		return;
	object->timer = 1u;
	object->state++;
	if (object->flags == 0u)
		return;
	devil_x = object->x;
	if (OBJECT(object->target)->x <= devil_x)
		attributes = object->attributes | 0x40u;
	else
		attributes = object->attributes & 0xBFu;
	object->attributes = attributes;
}

/* Stops the devil and plays its lightning animation for 64 frames. */
void cloud_devil_stop_to_shoot(struct object *object)
{
	object->x_speed = 0;
	object->y_speed = 0;
	object->z_speed = 0;
	object->animation = 0x83u;
	object->timer = 0x40u;
	object->state++;
}

/* Counts down, then puts in a lightning bolt under the cloud. */
void cloud_devil_drop_bolt(struct object *object)
{
	struct object *ignored_object_2 = NULL;
	uint32_t slot_found = 0;
	uint16_t ignored16 = 0, ignored16_2 = 0, ignored16_3 = 0;
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
		return;
	leftover_y = cloud_devil_drop_bolt_child_ADDRESS;
	vector_spawn_child(object, &ignored16, &ignored_object_2, &ignored16_3, &slot_found);
	object->timer = 0x20u;
	object->state++;
}

/* Counts down, then sends the devil flying again with a new wait before its next bolt. */
void cloud_devil_resume(struct object *object)
{
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->state = 2u;
		object->animation = 0x81u;
		cloud_devil_choose_shot_wait(object);
	}
}

/* The devil's hit (step FF), by its action_step. */
void cloud_devil_hurt(struct object *object)
{
	switch ((int8_t)(uint8_t)((uint32_t)object->action_step << 1))
	{
	case 0:
		cloud_devil_hurt_start(object);
		return;
	case 2:
		cloud_devil_hurt_shake(object);
		return;
	}
}

/* Stops the hit devil, keeps its height and plays its hurt animation for 30 frames, with the hit sound. */
void cloud_devil_hurt_start(struct object *object)
{
	uint16_t command = 0;
	uint16_t z = 0;

	object->flags = 0x88u;
	object->x_speed = 0;
	object->y_speed = 0;
	object->z_speed = 0;
	z = object->z;
	object->cloud_devil.kept_height = z;
	object->timer = 0x1Eu;
	command = 0x6300u;
	vector_queue_sound(command);
	object->animation = 0x85u;
	object->action_step++;
}

/* Shakes and flashes the hit devil, then sends it flying again. */
void cloud_devil_hurt_shake(struct object *object)
{
	uint8_t attributes = 0;
	uint8_t timer = 0;

	cloud_devil_shake_height(object);
	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
	{
		if (object->timer & 1u)
			attributes = (object->attributes & 0x30u) | 0x8Fu;
		else
			attributes = object->attributes & 0x7Fu;
		object->attributes = attributes;
		object->animation_flags = 0x80u;
		return;
	}
	object->attributes &= 0x7Fu;
	object->animation = 0x81u;
	object->state = 2u;
	object->flags = 0xC8u;
	object->animation_flags = 0x80u;
	object->timer = 0x10u;
}

/* The beaten devil (step FE), by its action_step. */
void cloud_devil_die(struct object *object)
{
	switch ((int8_t)(uint8_t)((uint32_t)object->action_step << 1))
	{
	case 0:
		cloud_devil_die_start(object);
		return;
	case 2:
		cloud_devil_die_fall(object);
		return;
	case 4:
		cloud_devil_die_end(object);
		return;
	}
}

/* Stops the beaten devil with the hit sound and its falling animation. */
void cloud_devil_die_start(struct object *object)
{
	uint16_t command = 0;

	object->flags = 0x88u;
	object->x_speed = 0;
	object->y_speed = 0;
	object->z_speed = 0;
	command = 0x6300u;
	vector_queue_sound(command);
	object->animation = 0x86u;
	object->action_step++;
}

/* Pulls the beaten devil down; when it lands, with a sound, plays its last animation. */
void cloud_devil_die_fall(struct object *object)
{
	uint32_t landed = 0;
	uint16_t command = 0;

	landed = vector_apply_gravity(object);
	if (landed == 0u)
		return;
	object->points |= 0x80u;
	command = 0x4800u;
	vector_queue_sound(command);
	object->animation = 0x88u;
	object->action_step++;
}

/* Frees the devil's slot when its last animation ends. */
void cloud_devil_die_end(struct object *object)
{
	if (object->animation_flags & 1u)
		object->flags = 0u;
}

/* Sets the hit devil's height speed toward its kept height plus a shake from cloud_devil_hurt_shakes. */
void cloud_devil_shake_height(struct object *object)
{
	object->z_speed = (uint32_t)(uint8_t)((uint8_t)(cloud_devil_hurt_shakes[object->timer & 3u] + object->cloud_devil.kept_height) - object->z) << 8;
}

/* Steers the devil around its player: sweeps its heading back and forth on its side of him, follows his
   depth and keeps it on the screen. */
void cloud_devil_steer(struct object *object)
{
	uint8_t dy_high = 0, goal_x_high = 0, goal_x_low = 0, goal_y_high = 0, goal_y_low = 0, heading_whole = 0;
	struct object *target_player = NULL;
	uint16_t devil_x = 0, turn = 0, new_heading = 0, right_heading_up = 0, left_minus_rate = 0, left_heading_down = 0, left_heading_up = 0, devil_y = 0, dy = 0, depth_difference = 0, depth_distance = 0, checked_x = 0, checked_y = 0;

	target_player = OBJECT(object->target);
	if ((ram.frame_count & 0x7F00u) == 0u)
		target_player = vector_choose_nearest_player(object);
	devil_x = object->x;
	if (devil_x < target_player->x)
	{
		if (object->cloud_devil.sweep_way != 0u)
		{
			turn = 0u - object->cloud_devil.sweep_rate;
			new_heading = turn + object->cloud_devil.heading;
			heading_whole = (new_heading >> 8) & 0xFu;
			object->cloud_devil.heading = ((uint32_t)heading_whole << 8) | (uint8_t)new_heading;
			if (heading_whole == 0xCu)
				object->cloud_devil.sweep_way = ~object->cloud_devil.sweep_way;
		}
		else
		{
			right_heading_up = object->cloud_devil.sweep_rate + object->cloud_devil.heading;
			heading_whole = (right_heading_up >> 8) & 0xFu;
			object->cloud_devil.heading = ((uint32_t)heading_whole << 8) | (uint8_t)right_heading_up;
			if (heading_whole == 4u)
				object->cloud_devil.sweep_way = ~object->cloud_devil.sweep_way;
		}
	}
	else if (object->cloud_devil.sweep_way != 0u)
	{
		left_minus_rate = 0u - object->cloud_devil.sweep_rate;
		left_heading_down = left_minus_rate + object->cloud_devil.heading;
		heading_whole = (left_heading_down >> 8) & 0xFu;
		object->cloud_devil.heading = ((uint32_t)heading_whole << 8) | (uint8_t)left_heading_down;
		if (heading_whole == 4u)
			object->cloud_devil.sweep_way = ~object->cloud_devil.sweep_way;
	}
	else
	{
		left_heading_up = object->cloud_devil.sweep_rate + object->cloud_devil.heading;
		heading_whole = (left_heading_up >> 8) & 0xFu;
		object->cloud_devil.heading = ((uint32_t)heading_whole << 8) | (uint8_t)left_heading_up;
		if (heading_whole == 0xCu)
			object->cloud_devil.sweep_way = ~object->cloud_devil.sweep_way;
	}
	cloud_devil_set_speeds(object);
	target_player = OBJECT(object->target);
	devil_y = object->y;
	dy = devil_y - target_player->y;
	dy_high = (uint8_t)(dy >> 8);
	ram.steer_dy_high = dy_high;
	depth_difference = ((uint32_t)dy_high << 8) | (uint8_t)dy;
	depth_distance = depth_difference >> 15 ? 0u - depth_difference : depth_difference;
	if (depth_distance >= 4u)
	{
		object->y_speed = 0x100;
		if (ram.steer_dy_high >= 0)
			object->y_speed = 0u - object->y_speed;
	}
	checked_x = object->x;
	goal_x_high = (uint8_t)(checked_x >> 8);
	goal_x_low = (uint8_t)checked_x;
	if ((uint16_t)(((uint32_t)goal_x_high << 8) | goal_x_low) < 0x60u)
	{
		goal_x_low = 0x60u;
		object->x_speed = (uint32_t)(uint8_t)(goal_x_low - object->x) << 8;
		checked_y = object->y;
		goal_y_high = (uint8_t)(checked_y >> 8);
		goal_y_low = (uint8_t)checked_y;
		if ((uint16_t)(((uint32_t)goal_y_high << 8) | goal_y_low) < 0x90u)
		{
			goal_y_low = 0x90u;
			object->y_speed = (uint32_t)(uint8_t)(goal_y_low - object->y) << 8;
			return;
		}
		if ((uint16_t)(((uint32_t)goal_y_high << 8) | goal_y_low) >= 0x100u)
		{
			goal_y_low = 0xFFu;
			object->y_speed = (uint32_t)(uint8_t)(goal_y_low - object->y) << 8;
		}
		return;
	}
	if ((uint16_t)(((uint32_t)goal_x_high << 8) | goal_x_low) >= 0x160u)
	{
		goal_x_low = 0x5Fu;
		object->x_speed = (uint32_t)(uint8_t)(goal_x_low - object->x) << 8;
	}
	checked_y = object->y;
	goal_y_high = (uint8_t)(checked_y >> 8);
	goal_y_low = (uint8_t)checked_y;
	if ((uint16_t)(((uint32_t)goal_y_high << 8) | goal_y_low) < 0x90u)
	{
		goal_y_low = 0x90u;
		object->y_speed = (uint32_t)(uint8_t)(goal_y_low - object->y) << 8;
		return;
	}
	if ((uint16_t)(((uint32_t)goal_y_high << 8) | goal_y_low) >= 0x100u)
	{
		goal_y_low = 0xFFu;
		object->y_speed = (uint32_t)(uint8_t)(goal_y_low - object->y) << 8;
	}
}

/* Bobs the appearing devil's height by cloud_devil_bob_up. */
void cloud_devil_bob_in(struct object *object)
{
	object->z_speed = (uint32_t)(uint8_t)((uint8_t)(cloud_devil_bob_up[(int8_t)(object->cloud_devil.bob_phase)] + 0x40u) - object->z) << 8;
	object->cloud_devil.bob_phase = (object->cloud_devil.bob_phase + 1u) & 0x1Fu;
}

/* Bobs the flying devil's height up and down by cloud_devil_bob_down and cloud_devil_bob_up. */
void cloud_devil_bob(struct object *object)
{
	uint8_t phase = 0;
	uint16_t heights = 0;

	phase = object->cloud_devil.bob_phase;
	if ((phase & 0xE0u) != 0u)
		heights = cloud_devil_bob_up_ADDRESS;
	else
		heights = cloud_devil_bob_down_ADDRESS;
	object->z_speed = (uint32_t)(uint8_t)((uint8_t)((uint8_t)BOB_HEIGHT(heights + (phase & 0x1Fu)) + 0x40u) - object->z) << 8;
	object->cloud_devil.bob_phase++;
}

/* Sets the devil's x and y speeds by its heading, slow while it circles its player, fast otherwise. */
void cloud_devil_set_speeds(struct object *object)
{
	uint16_t speeds = 0;
	uint16_t x_speed = 0, y_speed = 0;

	if (object->state != 2u)
		speeds = cloud_devil_fast_velocities_ADDRESS;
	else
		speeds = cloud_devil_slow_velocities_ADDRESS;
	speeds += (int8_t)(((uint32_t)(uint8_t)(object->cloud_devil.heading >> 8u) << 1) << 1);
	x_speed = VELOCITY(speeds)->x_speed;
	object->x_speed = x_speed;
	y_speed = VELOCITY(speeds)->y_speed;
	object->y_speed = y_speed;
}

/* Picks the frames before the devil's next bolt at random from cloud_devil_shot_waits. */
void cloud_devil_choose_shot_wait(struct object *object)
{
	uint8_t random_byte = 0;
	uint16_t roll = 0;

	roll = vector_next_random_byte(0u);
	random_byte = (uint8_t)(roll >> 8);
	object->timer = (uint8_t)(VELOCITY(cloud_devil_slow_velocities_ADDRESS + (random_byte & 3u) - 0x4u)->x_speed >> 8u);
}
