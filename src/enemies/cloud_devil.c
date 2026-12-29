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
	uint8_t attributes = 0, state = 0;
	uint16_t z = 0, bolt_z = 0;

	setup = lightning_bolt_object_setup_ADDRESS;
	vector_object_setup(object, setup);
	attributes = object->attributes;
	object->attributes = (attributes & 0xCFu) | 0x10u;
	z = object->z;
	bolt_z = z - 0x30u;
	object->z = bolt_z;
	command = 0x4C00u;
	vector_queue_sound(command);
	state = object->state;
	object->state = state + 1u;
	return setup;
}

/* Frees the bolt's slot when its animation ends. */
void lightning_bolt_end(struct object *object)
{
	uint8_t animation_flags = 0;

	animation_flags = object->animation_flags;
	if (animation_flags & 1u)
		object->flags = 0u;
}

/* Sets the devil up, hidden, at its height, with its x, heading and sweep from the kind_c7 tables by its
   state and 600 frames to stay. */
void cloud_devil_setup(struct object *object)
{
	uint8_t variant = 0;
	uint16_t setup = 0;
	uint8_t parameter = 0, parameter_2 = 0, state = 0;
	uint16_t start_x = 0;

	setup = cloud_devil_object_setup_ADDRESS;
	vector_object_setup(object, setup);
	object->flags = 4u;
	parameter = object->parameter;
	variant = parameter;
	object->cloud_devil.sweep_way = kind_c7_sweep_ways[(int8_t)variant];
	object->cloud_devil.heading = (object->cloud_devil.heading & 0xFFu) | ((kind_c7_headings[(int8_t)variant] & 0xFFu) << 8u);
	object->cloud_devil.sweep_rate = kind_c7_sweep_rates[(int8_t)variant];
	parameter_2 = object->parameter;
	start_x = kind_c7_start_x[(int8_t)((uint8_t)((uint32_t)parameter_2 << 1)) / 2];
	object->x = start_x;
	object->z = 0x40u;
	object->timer = 0x80u;
	object->cloud_devil.stay_time = 0x258u;
	vector_choose_nearest_player(object);
	state = object->state;
	object->state = state + 1u;
}

/* The devil's way in, by field 29. */
void cloud_devil_come_in(struct object *object)
{
	uint8_t action_step = 0;

	action_step = object->action_step;
	switch ((int8_t)(uint8_t)((uint32_t)action_step << 1))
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
	case 6:
		cloud_devil_hurt_start(object);
		return;
	case 8:
		cloud_devil_hurt_shake(object);
		return;
	case 10:
		cloud_devil_die_start(object);
		return;
	case 12:
		cloud_devil_die_fall(object);
		return;
	case 14:
		cloud_devil_die_end(object);
		return;
	}
}

/* Shows the devil appearing, bobbing, with a sound. */
void cloud_devil_appear(struct object *object)
{
	uint16_t command = 0;
	uint8_t action_step = 0;

	cloud_devil_bob_in(object);
	object->flags = 0x88u;
	command = 0x6C00u;
	vector_queue_sound(command);
	object->animation = 0x84u;
	action_step = object->action_step;
	object->action_step = action_step + 1u;
}

/* When it has appeared, sets the devil flying at the nearest player with a wait before its first bolt. */
void cloud_devil_start_flying(struct object *object)
{
	uint16_t command = 0;
	uint8_t animation_flags = 0, parameter = 0, parameter_2 = 0, action_step = 0;

	animation_flags = object->animation_flags;
	if ((animation_flags & 1u) == 0u)
		return;
	object->animation = 0x81u;
	parameter = object->parameter;
	if (parameter != 3u)
	{
		parameter_2 = object->parameter;
		if (parameter_2 == 2u)
		{
			command = 0x4B00u;
			vector_queue_sound(command);
		}
		cloud_devil_take_off(object);
		return;
	}
	object->timer = 8u;
	action_step = object->action_step;
	object->action_step = action_step + 1u;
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
	uint8_t state = 0;

	object->flags = 0xC8u;
	vector_choose_nearest_player(object);
	cloud_devil_choose_shot_wait(object);
	cloud_devil_set_speeds(object);
	state = object->state;
	object->state = state + 1u;
	object->action = 0u;
	object->action_step = 0u;
}

/* Flies the devil around its player, bobbing, until its next bolt is due, then turns it to face him;
   when its stay (field 2C) is over, it rises off the screen and goes. */
void cloud_devil_fly(struct object *object)
{
	uint8_t attributes = 0;
	uint8_t timer = 0, state = 0, attributes_2 = 0, attributes_3 = 0;
	uint16_t stay_time = 0, z = 0, stay_time_2 = 0, devil_x = 0, player_x = 0;
	struct object *target = NULL;

	stay_time = object->cloud_devil.stay_time;
	if (stay_time == 0u)
	{
		cloud_devil_steer(object);
		object->z_speed = 0x100;
		z = object->z;
		if (z >= 0x100u)
			object->flags = 0u;
		return;
	}
	stay_time_2 = object->cloud_devil.stay_time;
	object->cloud_devil.stay_time = stay_time_2 - 1u;
	cloud_devil_bob(object);
	cloud_devil_steer(object);
	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
		return;
	object->timer = 1u;
	state = object->state;
	object->state = state + 1u;
	if (object->flags == 0u)
		return;
	target = OBJECT(object->target);
	devil_x = object->x;
	player_x = target->x;
	if (player_x <= devil_x)
	{
		attributes_2 = object->attributes;
		attributes = attributes_2 | 0x40u;
	}
	else
	{
		attributes_3 = object->attributes;
		attributes = attributes_3 & 0xBFu;
	}
	object->attributes = attributes;
}

/* Stops the devil and plays its lightning animation for 64 frames. */
void cloud_devil_stop_to_shoot(struct object *object)
{
	uint8_t state = 0;

	object->x_speed = 0;
	object->y_speed = 0;
	object->z_speed = 0;
	object->animation = 0x83u;
	object->timer = 0x40u;
	state = object->state;
	object->state = state + 1u;
}

/* Counts down, then puts in a lightning bolt under the cloud. */
void cloud_devil_drop_bolt(struct object *object)
{
	struct object *ignored_object_2 = NULL;
	uint32_t carry = 0;
	uint16_t ignored16 = 0, ignored16_2 = 0, ignored16_3 = 0;
	uint8_t timer = 0, state = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
		return;
	leftover_y = cloud_devil_drop_bolt_child_ADDRESS;
	vector_spawn_child(object, &ignored16, &ignored_object_2, &ignored16_3, &carry);
	object->timer = 0x20u;
	state = object->state;
	object->state = state + 1u;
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

/* The devil's hit (step FF), by field 29. */
void cloud_devil_hurt(struct object *object)
{
	uint8_t action_step = 0;

	action_step = object->action_step;
	switch ((int8_t)(uint8_t)((uint32_t)action_step << 1))
	{
	case 0:
		cloud_devil_hurt_start(object);
		return;
	case 2:
		cloud_devil_hurt_shake(object);
		return;
	case 4:
		cloud_devil_die_start(object);
		return;
	case 6:
		cloud_devil_die_fall(object);
		return;
	case 8:
		cloud_devil_die_end(object);
		return;
	case -6:
		cloud_devil_appear(object);
		return;
	case -4:
		cloud_devil_start_flying(object);
		return;
	case -2:
		cloud_devil_wait_to_fly(object);
		return;
	}
}

/* Stops the hit devil, keeps its height and plays its hurt animation for 30 frames, with the hit sound. */
void cloud_devil_hurt_start(struct object *object)
{
	uint16_t command = 0;
	uint8_t action_step = 0;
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
	action_step = object->action_step;
	object->action_step = action_step + 1u;
}

/* Shakes and flashes the hit devil, then sends it flying again. */
void cloud_devil_hurt_shake(struct object *object)
{
	uint8_t attributes = 0;
	uint8_t timer = 0, timer_2 = 0, attributes_2 = 0, attributes_3 = 0, attributes_4 = 0;

	cloud_devil_shake_height(object);
	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
	{
		timer_2 = object->timer;
		if (timer_2 & 1u)
		{
			attributes_2 = object->attributes;
			attributes = (attributes_2 & 0x30u) | 0x8Fu;
		}
		else
		{
			attributes_3 = object->attributes;
			attributes = attributes_3 & 0x7Fu;
		}
		object->attributes = attributes;
		object->animation_flags = 0x80u;
		return;
	}
	attributes_4 = object->attributes;
	object->attributes = attributes_4 & 0x7Fu;
	object->animation = 0x81u;
	object->state = 2u;
	object->flags = 0xC8u;
	object->animation_flags = 0x80u;
	object->timer = 0x10u;
}

/* The beaten devil (step FE), by field 29. */
void cloud_devil_die(struct object *object)
{
	uint8_t action_step = 0;

	action_step = object->action_step;
	switch ((int8_t)(uint8_t)((uint32_t)action_step << 1))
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
	case -10:
		cloud_devil_appear(object);
		return;
	case -8:
		cloud_devil_start_flying(object);
		return;
	case -6:
		cloud_devil_wait_to_fly(object);
		return;
	case -4:
		cloud_devil_hurt_start(object);
		return;
	case -2:
		cloud_devil_hurt_shake(object);
		return;
	}
}

/* Stops the beaten devil with the hit sound and its falling animation. */
void cloud_devil_die_start(struct object *object)
{
	uint16_t command = 0;
	uint8_t action_step = 0;

	object->flags = 0x88u;
	object->x_speed = 0;
	object->y_speed = 0;
	object->z_speed = 0;
	command = 0x6300u;
	vector_queue_sound(command);
	object->animation = 0x86u;
	action_step = object->action_step;
	object->action_step = action_step + 1u;
}

/* Pulls the beaten devil down; when it lands, with a sound, plays its last animation. */
void cloud_devil_die_fall(struct object *object)
{
	uint32_t landed = 0;
	uint16_t command = 0, ignored16 = 0;
	uint8_t points = 0, action_step = 0;

	vector_apply_gravity(object, &ignored16, &landed);
	if (landed == 0u)
		return;
	points = object->points;
	object->points = points | 0x80u;
	command = 0x4800u;
	vector_queue_sound(command);
	object->animation = 0x88u;
	action_step = object->action_step;
	object->action_step = action_step + 1u;
}

/* Frees the devil's slot when its last animation ends. */
void cloud_devil_die_end(struct object *object)
{
	uint8_t animation_flags = 0;

	animation_flags = object->animation_flags;
	if (animation_flags & 1u)
		object->flags = 0u;
}

/* Sets the hit devil's height speed toward its kept height plus a shake from kind_c7_hurt_shakes. */
void cloud_devil_shake_height(struct object *object)
{
	uint8_t a = 0;
	uint8_t timer = 0;
	uint16_t kept_height = 0, z = 0;

	timer = object->timer;
	kept_height = object->cloud_devil.kept_height;
	z = object->z;
	object->z_speed = (uint32_t)(uint16_t)(((uint32_t)a << 8) | (uint8_t)((((uint32_t)a << 8) | (uint8_t)((((uint32_t)a << 8) | kind_c7_hurt_shakes[timer & 3u]) + kept_height)) - z)) << 8;
}

/* Steers the devil around its player: sweeps its heading back and forth on its side of him, follows his
   depth and keeps it on the screen. */
void cloud_devil_steer(struct object *object)
{
	uint8_t dy_high = 0, goal_x_high = 0, goal_x_low = 0, goal_y_high = 0, goal_y_low = 0, heading_whole = 0;
	struct object *target_player = NULL;
	uint8_t sweep_way = 0, sweep_rate = 0, sweep_way_2 = 0, sweep_rate_2 = 0, sweep_way_3 = 0, sweep_way_4 = 0, sweep_rate_3 = 0, sweep_way_5 = 0, sweep_rate_4 = 0, sweep_way_6 = 0;
	uint16_t devil_x = 0, player_x = 0, turn = 0, heading = 0, new_heading = 0, heading_2 = 0, right_heading_up = 0, left_minus_rate = 0, heading_3 = 0, left_heading_down = 0, heading_4 = 0, left_heading_up = 0, devil_y = 0, player_y = 0, dy = 0, depth_difference = 0, depth_distance = 0, y_speed = 0, checked_x = 0, old_x = 0, checked_y = 0, old_y = 0;
	struct object *target = NULL, *target_2 = NULL;

	target = OBJECT(object->target);
	target_player = target;
	if ((ram.frame_count & 0x7F00u) == 0u)
		target_player = vector_choose_nearest_player(object);
	devil_x = object->x;
	player_x = target_player->x;
	if (devil_x < player_x)
	{
		sweep_way = object->cloud_devil.sweep_way;
		if (sweep_way != 0u)
		{
			sweep_rate = object->cloud_devil.sweep_rate;
			turn = 0u - sweep_rate;
			heading = object->cloud_devil.heading;
			new_heading = turn + heading;
			heading_whole = (new_heading >> 8) & 0xFu;
			object->cloud_devil.heading = ((uint32_t)heading_whole << 8) | (uint8_t)new_heading;
			if (heading_whole == 0xCu)
			{
				sweep_way_2 = object->cloud_devil.sweep_way;
				object->cloud_devil.sweep_way = ~sweep_way_2;
			}
		}
		else
		{
			sweep_rate_2 = object->cloud_devil.sweep_rate;
			heading_2 = object->cloud_devil.heading;
			right_heading_up = sweep_rate_2 + heading_2;
			heading_whole = (right_heading_up >> 8) & 0xFu;
			object->cloud_devil.heading = ((uint32_t)heading_whole << 8) | (uint8_t)right_heading_up;
			if (heading_whole == 4u)
			{
				sweep_way_3 = object->cloud_devil.sweep_way;
				object->cloud_devil.sweep_way = ~sweep_way_3;
			}
		}
	}
	else
	{
		sweep_way_4 = object->cloud_devil.sweep_way;
		if (sweep_way_4 != 0u)
		{
			sweep_rate_3 = object->cloud_devil.sweep_rate;
			left_minus_rate = 0u - sweep_rate_3;
			heading_3 = object->cloud_devil.heading;
			left_heading_down = left_minus_rate + heading_3;
			heading_whole = (left_heading_down >> 8) & 0xFu;
			object->cloud_devil.heading = ((uint32_t)heading_whole << 8) | (uint8_t)left_heading_down;
			if (heading_whole == 4u)
			{
				sweep_way_5 = object->cloud_devil.sweep_way;
				object->cloud_devil.sweep_way = ~sweep_way_5;
			}
		}
		else
		{
			sweep_rate_4 = object->cloud_devil.sweep_rate;
			heading_4 = object->cloud_devil.heading;
			left_heading_up = sweep_rate_4 + heading_4;
			heading_whole = (left_heading_up >> 8) & 0xFu;
			object->cloud_devil.heading = ((uint32_t)heading_whole << 8) | (uint8_t)left_heading_up;
			if (heading_whole == 0xCu)
			{
				sweep_way_6 = object->cloud_devil.sweep_way;
				object->cloud_devil.sweep_way = ~sweep_way_6;
			}
		}
	}
	cloud_devil_set_speeds(object);
	target_2 = OBJECT(object->target);
	target_player = target_2;
	devil_y = object->y;
	player_y = target_player->y;
	dy = devil_y - player_y;
	dy_high = (uint8_t)(dy >> 8);
	ram.steer_dy_high = dy_high;
	depth_difference = ((uint32_t)dy_high << 8) | (uint8_t)dy;
	depth_distance = depth_difference >> 15 ? 0u - depth_difference : depth_difference;
	if (depth_distance >= 4u)
	{
		object->y_speed = 0x100;
		if (ram.steer_dy_high >= 0)
		{
			y_speed = object->y_speed;
			object->y_speed = 0u - y_speed;
		}
	}
	checked_x = object->x;
	goal_x_high = (uint8_t)(checked_x >> 8);
	goal_x_low = (uint8_t)checked_x;
	if ((uint16_t)(((uint32_t)goal_x_high << 8) | goal_x_low) < 0x60u)
	{
		goal_x_low = 0x60u;
		old_x = object->x;
		object->x_speed = (uint32_t)(uint8_t)((((uint32_t)goal_x_high << 8) | goal_x_low) - old_x) << 8;
		checked_y = object->y;
		goal_y_high = (uint8_t)(checked_y >> 8);
		goal_y_low = (uint8_t)checked_y;
		if ((uint16_t)(((uint32_t)goal_y_high << 8) | goal_y_low) < 0x90u)
		{
			goal_y_low = 0x90u;
			old_y = object->y;
			object->y_speed = (uint32_t)(uint8_t)((((uint32_t)goal_y_high << 8) | goal_y_low) - old_y) << 8;
			return;
		}
		if ((uint16_t)(((uint32_t)goal_y_high << 8) | goal_y_low) >= 0x100u)
		{
			goal_y_low = 0xFFu;
			old_y = object->y;
			object->y_speed = (uint32_t)(uint8_t)((((uint32_t)goal_y_high << 8) | goal_y_low) - old_y) << 8;
		}
		return;
	}
	if ((uint16_t)(((uint32_t)goal_x_high << 8) | goal_x_low) >= 0x160u)
	{
		goal_x_low = 0x5Fu;
		old_x = object->x;
		object->x_speed = (uint32_t)(uint8_t)((((uint32_t)goal_x_high << 8) | goal_x_low) - old_x) << 8;
	}
	checked_y = object->y;
	goal_y_high = (uint8_t)(checked_y >> 8);
	goal_y_low = (uint8_t)checked_y;
	if ((uint16_t)(((uint32_t)goal_y_high << 8) | goal_y_low) < 0x90u)
	{
		goal_y_low = 0x90u;
		old_y = object->y;
		object->y_speed = (uint32_t)(uint8_t)((((uint32_t)goal_y_high << 8) | goal_y_low) - old_y) << 8;
		return;
	}
	if ((uint16_t)(((uint32_t)goal_y_high << 8) | goal_y_low) >= 0x100u)
	{
		goal_y_low = 0xFFu;
		old_y = object->y;
		object->y_speed = (uint32_t)(uint8_t)((((uint32_t)goal_y_high << 8) | goal_y_low) - old_y) << 8;
	}
}

/* Bobs the appearing devil's height by kind_c7_bob_up. */
void cloud_devil_bob_in(struct object *object)
{
	uint8_t a = 0;
	uint8_t bob_phase = 0, bob_phase_2 = 0;
	uint16_t z = 0;

	bob_phase = object->cloud_devil.bob_phase;
	z = object->z;
	object->z_speed = (uint32_t)(uint16_t)(((uint32_t)a << 8) | (uint8_t)((((uint32_t)a << 8) | (uint8_t)((((uint32_t)a << 8) | kind_c7_bob_up[(int8_t)bob_phase]) + 0x40u)) - z)) << 8;
	bob_phase_2 = object->cloud_devil.bob_phase;
	object->cloud_devil.bob_phase = (bob_phase_2 + 1u) & 0x1Fu;
}

/* Bobs the flying devil's height up and down by kind_c7_bob_down and kind_c7_bob_up. */
void cloud_devil_bob(struct object *object)
{
	uint8_t a = 0, phase = 0;
	uint16_t heights = 0;
	uint8_t bob_phase = 0, bob_phase_2 = 0;
	uint16_t z = 0;

	bob_phase = object->cloud_devil.bob_phase;
	phase = bob_phase;
	if ((phase & 0xE0u) != 0u)
		heights = kind_c7_bob_up_ADDRESS;
	else
		heights = kind_c7_bob_down_ADDRESS;
	z = object->z;
	object->z_speed = (uint32_t)(uint16_t)(((uint32_t)a << 8) | (uint8_t)((((uint32_t)a << 8) | (uint8_t)((((uint32_t)a << 8) | (uint8_t)BOB_HEIGHT(heights + (phase & 0x1Fu))) + 0x40u)) - z)) << 8;
	bob_phase_2 = object->cloud_devil.bob_phase;
	object->cloud_devil.bob_phase = bob_phase_2 + 1u;
}

/* Sets the devil's x and y speeds by its heading, slow while it circles its player, fast otherwise. */
void cloud_devil_set_speeds(struct object *object)
{
	uint16_t speeds = 0;
	uint8_t state = 0, heading_whole = 0;
	uint16_t x_speed = 0, y_speed = 0;

	state = object->state;
	if (state != 2u)
		speeds = kind_c7_fast_velocities_ADDRESS;
	else
		speeds = kind_c7_slow_velocities_ADDRESS;
	heading_whole = (uint8_t)(object->cloud_devil.heading >> 8u);
	speeds += (int8_t)(((uint32_t)heading_whole << 1) << 1);
	x_speed = VELOCITY(speeds)->x_speed;
	object->x_speed = x_speed;
	y_speed = VELOCITY(speeds)->y_speed;
	object->y_speed = y_speed;
}

/* Picks the frames before the devil's next bolt at random from kind_c7_shot_waits. */
void cloud_devil_choose_shot_wait(struct object *object)
{
	uint8_t random_byte = 0;
	uint16_t roll = 0;

	roll = vector_next_random_byte(0u);
	random_byte = (uint8_t)(roll >> 8);
	object->timer = (uint8_t)(VELOCITY(kind_c7_slow_velocities_ADDRESS + (random_byte & 3u) - 0x4u)->x_speed >> 8u);
}
