/**
 *    Name:        enemies/flying_saxophone.c
 *    Description: stage 6's flying kind B8 thrower (type FC) and its shots (5280 type F3)
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Turns the flyer toward its player by which side of him it is. */
void flying_saxophone_face_player(struct object *object)
{
	uint8_t attributes = 0;
	struct object *target_player = NULL;
	uint16_t flyer_x = 0;

	if (object->flags == 0u)
		return;
	target_player = OBJECT(object->target);
	flyer_x = object->x;
	if (target_player->x <= flyer_x)
		attributes = object->attributes | 0x40u;
	else
		attributes = object->attributes & 0xBFu;
	object->attributes = attributes;
}

/* Sets the flyer up leaping in big from the front with a sound, with its heading, sweep and descent from
   the flying_saxophone tables and 1200 frames to stay. */
void flying_saxophone_setup(struct object *object)
{
	uint8_t variant = 0;
	uint16_t command = 0, setup = 0;
	uint16_t descent_slowdown_value = 0, descent_speed = 0;

	setup = flying_saxophone_object_setup_ADDRESS;
	vector_object_setup(object, setup);
	object->zoom_x = 0x80u;
	object->zoom_y = 0x80u;
	object->flags = 0x98u;
	object->floor_z = 0u;
	variant = object->parameter;
	object->flying_saxophone.sweep_way = flying_saxophone_sweep_ways[(int8_t)variant];
	object->flying_saxophone.heading = (object->flying_saxophone.heading & 0xFFu) | ((flying_saxophone_headings[(int8_t)variant] & 0xFFu) << 8u);
	object->flying_saxophone.sweep_rate = flying_saxophone_sweep_rates[(int8_t)variant];
	descent_slowdown_value = flying_saxophone_descent_slowdowns[(int8_t)((uint8_t)((uint32_t)variant << 1)) / 2];
	object->flying_saxophone.descent_slowdown = descent_slowdown_value;
	descent_speed = flying_saxophone_descent_y_speeds[(int8_t)((uint8_t)((uint32_t)object->parameter << 1)) / 2];
	object->flying_saxophone.descent_y_speed = descent_speed;
	object->attributes = 0x20u;
	object->x = 0xE0u;
	command = 0x301u;
	vector_queue_sound(command);
	object->x_speed = 0x300;
	object->y_speed = -0x80;
	object->z_speed = 0x200;
	object->flying_saxophone.stay_time = 0x4B0u;
	vector_choose_nearest_player(object);
	object->state++;
}

/* The flyer's way in, by its action_step. */
void flying_saxophone_come_in(struct object *object)
{
	switch ((int8_t)(uint8_t)((uint32_t)object->action_step << 1))
	{
	case 0:
		flying_saxophone_leap_in(object);
		return;
	case 2:
		flying_saxophone_descend(object);
		return;
	case 4:
		flying_saxophone_hover(object);
		return;
	case 6:
		flying_saxophone_rise(object);
		return;
	case 8:
		flying_saxophone_take_off(object);
		return;
	}
}

/* Shrinks the leaping flyer and slows it; once it falls, gives it its y speed
   (flying_saxophone_descent_y_speeds). */
void flying_saxophone_leap_in(struct object *object)
{
	uint16_t z_speed = 0;
	uint32_t zoom_x_halfword = 0;

	object->flags = 0x98u;
	zoom_x_halfword = (((uint32_t)object->zoom_x << 8u) | object->zoom_y) - 0x101u;
	object->zoom_x = (uint8_t)(zoom_x_halfword >> 8u);
	object->zoom_y = (uint8_t)zoom_x_halfword;
	object->x_speed -= 0x10u;
	z_speed = object->z_speed - 0x10u;
	object->z_speed = z_speed;
	if ((int16_t)z_speed < 0)
	{
		object->y_speed = object->flying_saxophone.descent_y_speed;
		object->attributes = 0x10u;
		object->action_step++;
	}
}

/* Shrinks the flyer to its plain size and slows it as it comes down to its flying height, then stops it
   for 32 frames. */
void flying_saxophone_descend(struct object *object)
{
	uint16_t new_flags = 0, zoom_x = 0;

	zoom_x = (((uint32_t)object->zoom_x << 8u) | object->zoom_y) - 0x202u;
	if (zoom_x < 0x4040u)
		new_flags = 0x8800u;
	else
	{
		object->zoom_x = (uint8_t)(zoom_x >> 8u);
		object->zoom_y = (uint8_t)zoom_x;
		new_flags = 0x9800u;
	}
	object->flags = new_flags >> 8;
	if (object->z > 0x40u)
	{
		object->x_speed -= object->flying_saxophone.descent_slowdown;
		object->z_speed -= 0x20u;
		return;
	}
	object->x_speed = 0;
	object->y_speed = 0;
	object->z_speed = 0;
	object->timer = 0x20u;
	object->action_step++;
}

/* Bobs the flyer for its wait, then lifts it a little. */
void flying_saxophone_hover(struct object *object)
{
	uint8_t timer = 0;

	flying_saxophone_bob_in(object);
	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->flags = 0x88u;
		object->timer = 0x12u;
		object->z_speed = 0x100;
		object->action_step++;
	}
}

/* Moves the flyer by its heading while it rises to its flying height. */
void flying_saxophone_rise(struct object *object)
{
	uint8_t timer = 0;

	flying_saxophone_set_speeds(object);
	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->z_speed = 0;
		object->action_step++;
		return;
	}
	if (object->z >= 0x40u)
		object->z_speed = 0;
}

/* Makes the flyer hittable and sends it flying at the nearest player with a wait before its first throw. */
void flying_saxophone_take_off(struct object *object)
{
	object->flags = 0xC8u;
	vector_choose_nearest_player(object);
	flying_saxophone_choose_throw_wait(object);
	object->state++;
	object->action = 0u;
	object->action_step = 0u;
}

/* Flies the flyer around its player, bobbing, until its next throw (a volley three times in four, else
   single shots); when its stay is over it rises off the screen and goes. */
void flying_saxophone_fly(struct object *object)
{
	uint8_t timer = 0;
	uint16_t z = 0;

	if (object->flying_saxophone.stay_time == 0u)
	{
		flying_saxophone_steer(object);
		object->z_speed = 0x100;
		z = object->z;
		if (z >= 0x100u)
			object->flags = 0u;
		return;
	}
	object->flying_saxophone.stay_time--;
	flying_saxophone_bob(object);
	flying_saxophone_steer(object);
	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
		return;
	object->flying_saxophone.shots_left = 4u;
	object->timer = 1u;
	object->flying_saxophone.throw_count--;
	if ((object->flying_saxophone.throw_count & 3u) != 0u)
	{
		object->state = 3u;
		flying_saxophone_face_player(object);
		return;
	}
	object->state = 4u;
	flying_saxophone_face_player(object);
}

/* Throws three shots in a row, 7 frames apart, with a sound at the first, still flying. */
void flying_saxophone_volley(struct object *object)
{
	struct object *ignored_object_2 = NULL;
	uint32_t slot_found = 0;
	uint16_t command = 0, ignored16 = 0, ignored16_2 = 0, ignored16_3 = 0;
	uint8_t timer = 0, shots_left = 0;

	flying_saxophone_bob(object);
	flying_saxophone_steer(object);
	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
	{
		flying_saxophone_face_player(object);
		return;
	}
	if (object->flying_saxophone.shots_left == 4u)
	{
		command = 0xF00u;
		vector_queue_sound(command);
	}
	shots_left = object->flying_saxophone.shots_left;
	object->flying_saxophone.shots_left = shots_left - 1u;
	if (shots_left == 1u)
	{
		object->state = 2u;
		object->animation = 0x80u;
		flying_saxophone_choose_throw_wait(object);
		return;
	}
	object->animation = 0x95u;
	leftover_y = flying_saxophone_volley_shots[object->flying_saxophone.shots_left & 3u];
	vector_spawn_child(object, &ignored16, &ignored_object_2, &ignored16_3, &slot_found);
	flying_saxophone_next_throw_wait(object);
}

/* Waits 7 frames before the next shot and turns the flyer to its player. */
void flying_saxophone_next_throw_wait(struct object *object)
{
	object->timer = 7u;
	flying_saxophone_face_player(object);
}

/* Throws its single shots one after the other, still flying, then sends it flying again with a new wait. */
void flying_saxophone_single_throw(struct object *object)
{
	struct object *ignored_object_2 = NULL;
	uint32_t slot_found = 0;
	uint16_t ignored16 = 0, ignored16_2 = 0, ignored16_3 = 0;
	uint8_t timer = 0, shots_left = 0;

	flying_saxophone_bob(object);
	flying_saxophone_steer(object);
	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
	{
		flying_saxophone_face_player(object);
		return;
	}
	shots_left = object->flying_saxophone.shots_left;
	object->flying_saxophone.shots_left = shots_left - 1u;
	if (shots_left == 1u)
	{
		object->state = 2u;
		object->animation = 0x80u;
		flying_saxophone_choose_throw_wait(object);
		return;
	}
	object->animation = 0x90u;
	leftover_y = flying_saxophone_single_shots[object->flying_saxophone.shots_left & 1u];
	vector_spawn_child(object, &ignored16, &ignored_object_2, &ignored16_3, &slot_found);
	flying_saxophone_next_throw_wait(object);
}

/* The flyer's hit (step FF), by its action_step. */
void flying_saxophone_hurt(struct object *object)
{
	switch ((int8_t)(uint8_t)((uint32_t)object->action_step << 1))
	{
	case 0:
		flying_saxophone_hurt_start(object);
		return;
	case 2:
		flying_saxophone_hurt_shake(object);
		return;
	}
}

/* Stops the hit flyer, keeps its height and plays its hurt animation for 30 frames with its sound. */
void flying_saxophone_hurt_start(struct object *object)
{
	uint16_t command = 0;
	uint16_t z = 0;

	object->flags = 0x88u;
	object->x_speed = 0;
	object->y_speed = 0;
	object->z_speed = 0;
	z = object->z;
	object->flying_saxophone.kept_height = z;
	object->timer = 0x1Eu;
	command = 0x5300u;
	vector_queue_sound(command);
	object->animation = 0x89u;
	object->action_step++;
}

/* Shakes and flashes the hit flyer, then sends it flying again. */
void flying_saxophone_hurt_shake(struct object *object)
{
	uint8_t attributes = 0;
	uint8_t timer = 0;

	flying_saxophone_shake_height(object);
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
	object->animation = 0x80u;
	object->state = 2u;
	object->flags = 0xC8u;
	object->animation_flags = 0x80u;
	object->timer = 0x10u;
}

/* The beaten flyer (step FE), by its action_step. */
void flying_saxophone_die(struct object *object)
{
	switch ((int8_t)(uint8_t)((uint32_t)object->action_step << 1))
	{
	case 0:
		flying_saxophone_die_start(object);
		return;
	case 2:
		flying_saxophone_die_fall(object);
		return;
	case 4:
		flying_saxophone_die_end(object);
		return;
	}
}

/* Stops the beaten flyer with its sound and its falling animation. */
void flying_saxophone_die_start(struct object *object)
{
	uint16_t command = 0;

	command = 0x5300u;
	vector_queue_sound(command);
	object->x_speed = 0;
	object->y_speed = 0;
	object->flags = 0x88u;
	object->animation = 0x88u;
	object->action_step++;
}

/* Pulls the beaten flyer down; when it lands, plays a sound. */
void flying_saxophone_die_fall(struct object *object)
{
	uint32_t landed = 0;
	uint16_t command = 0;

	landed = vector_apply_gravity(object);
	if (landed == 0u)
	{
		flying_saxophone_die_end(object);
		return;
	}
	command = 0x7700u;
	vector_queue_sound(command);
	object->action_step++;
	flying_saxophone_die_end(object);
}

/* Frees the flyer's slot when its animation ends. */
void flying_saxophone_die_end(struct object *object)
{
	if (object->animation_flags & 1u)
	{
		object->points |= 0x80u;
		object->flags = 0u;
	}
}

/* Sets the hit flyer's height speed toward its kept height plus a shake from
   flying_saxophone_hurt_shakes. */
void flying_saxophone_shake_height(struct object *object)
{
	object->z_speed = (uint32_t)(uint8_t)((uint8_t)(flying_saxophone_hurt_shakes[object->timer & 3u] + object->flying_saxophone.kept_height) - object->z) << 8;
}

/* Steers the flyer around its player: sweeps its heading back and forth on its side of him, follows his
   depth and keeps it on the screen. */
void flying_saxophone_steer(struct object *object)
{
	uint8_t dy_high = 0, goal_x_high = 0, goal_x_low = 0, goal_y_high = 0, goal_y_low = 0, heading_whole = 0;
	struct object *target_player = NULL;
	uint16_t flyer_x = 0, turn = 0, new_heading = 0, right_heading_up = 0, left_minus_rate = 0, left_heading_down = 0, left_heading_up = 0, flyer_y = 0, dy = 0, depth_difference = 0, depth_distance = 0, checked_x = 0, checked_y = 0;

	target_player = OBJECT(object->target);
	if ((ram.frame_count & 0x7F00u) == 0u)
		target_player = vector_choose_nearest_player(object);
	flyer_x = object->x;
	if (flyer_x < target_player->x)
	{
		if (object->flying_saxophone.sweep_way != 0u)
		{
			turn = 0u - object->flying_saxophone.sweep_rate;
			new_heading = turn + object->flying_saxophone.heading;
			heading_whole = (new_heading >> 8) & 0xFu;
			object->flying_saxophone.heading = ((uint32_t)heading_whole << 8) | (uint8_t)new_heading;
			if (heading_whole == 0xCu)
				object->flying_saxophone.sweep_way = ~object->flying_saxophone.sweep_way;
		}
		else
		{
			right_heading_up = object->flying_saxophone.sweep_rate + object->flying_saxophone.heading;
			heading_whole = (right_heading_up >> 8) & 0xFu;
			object->flying_saxophone.heading = ((uint32_t)heading_whole << 8) | (uint8_t)right_heading_up;
			if (heading_whole == 4u)
				object->flying_saxophone.sweep_way = ~object->flying_saxophone.sweep_way;
		}
	}
	else if (object->flying_saxophone.sweep_way != 0u)
	{
		left_minus_rate = 0u - object->flying_saxophone.sweep_rate;
		left_heading_down = left_minus_rate + object->flying_saxophone.heading;
		heading_whole = (left_heading_down >> 8) & 0xFu;
		object->flying_saxophone.heading = ((uint32_t)heading_whole << 8) | (uint8_t)left_heading_down;
		if (heading_whole == 4u)
			object->flying_saxophone.sweep_way = ~object->flying_saxophone.sweep_way;
	}
	else
	{
		left_heading_up = object->flying_saxophone.sweep_rate + object->flying_saxophone.heading;
		heading_whole = (left_heading_up >> 8) & 0xFu;
		object->flying_saxophone.heading = ((uint32_t)heading_whole << 8) | (uint8_t)left_heading_up;
		if (heading_whole == 0xCu)
			object->flying_saxophone.sweep_way = ~object->flying_saxophone.sweep_way;
	}
	flying_saxophone_set_speeds(object);
	target_player = OBJECT(object->target);
	flyer_y = object->y;
	dy = flyer_y - target_player->y;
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
	if ((uint16_t)(((uint32_t)goal_x_high << 8) | goal_x_low) < 0x40u)
	{
		goal_x_low = 0x40u;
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
	if ((uint16_t)(((uint32_t)goal_x_high << 8) | goal_x_low) >= 0x180u)
	{
		goal_x_low = 0x7Fu;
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

/* Bobs the arriving flyer's height by flying_saxophone_bob_up. */
void flying_saxophone_bob_in(struct object *object)
{
	object->z_speed = (uint32_t)(uint8_t)((uint8_t)(flying_saxophone_bob_up[(int8_t)(object->flying_saxophone.bob_phase)] + 0x40u) - object->z) << 8;
	object->flying_saxophone.bob_phase = (object->flying_saxophone.bob_phase + 1u) & 0x1Fu;
}

/* Bobs the flying flyer's height up and down by flying_saxophone_bob_down and flying_saxophone_bob_up. */
void flying_saxophone_bob(struct object *object)
{
	uint8_t phase = 0;
	uint16_t heights = 0;

	phase = object->flying_saxophone.bob_phase;
	if ((phase & 0xE0u) != 0u)
		heights = flying_saxophone_bob_up_ADDRESS;
	else
		heights = flying_saxophone_bob_down_ADDRESS;
	object->z_speed = (uint32_t)(uint8_t)((uint8_t)((uint8_t)BOB_HEIGHT(heights + (phase & 0x1Fu)) + 0x40u) - object->z) << 8;
	object->flying_saxophone.bob_phase++;
}

/* Sets the flyer's x and y speeds by its heading from flying_saxophone_velocities. */
void flying_saxophone_set_speeds(struct object *object)
{
	uint16_t speeds = 0;
	uint16_t x_speed = 0, y_speed = 0;

	speeds = flying_saxophone_velocities_ADDRESS + (int8_t)(((uint32_t)(uint8_t)(object->flying_saxophone.heading >> 8u) << 1) << 1);
	x_speed = VELOCITY(speeds)->x_speed;
	object->x_speed = x_speed;
	y_speed = VELOCITY(speeds)->y_speed;
	object->y_speed = y_speed;
}

/* Picks the frames before the flyer's next throw at random from flying_saxophone_shot_waits. */
void flying_saxophone_choose_throw_wait(struct object *object)
{
	uint8_t random_byte = 0;
	uint16_t roll = 0;

	roll = vector_next_random_byte(0u);
	random_byte = (uint8_t)(roll >> 8);
	object->timer = (uint8_t)(VELOCITY(flying_saxophone_velocities_ADDRESS + (random_byte & 3u) - 0x4u)->x_speed >> 8u);
}

/* Sets the shot up with its animation by its state, thrown up with one of four x speeds at random. */
uint16_t flying_saxophone_shot_setup(struct object *object)
{
	uint16_t setup = 0, shot_speeds = 0;
	uint16_t shot_x_speed = 0;

	setup = flying_saxophone_shot_object_setup_ADDRESS;
	vector_object_setup(object, setup);
	object->flags = 0x80u;
	object->animation = flying_saxophone_shot_animations[(int8_t)(object->parameter)];
	object->z_speed = 0x400;
	shot_speeds = flying_saxophone_shot_speeds_ADDRESS;
	shot_x_speed = flying_saxophone_shot_speeds[ram.random_number & 3u];
	object->x_speed = shot_x_speed;
	if ((object->attributes & 0x40u) != 0u)
		object->x_speed = 0u - object->x_speed;
	object->attributes = (object->attributes & 0x8Fu) | 0x50u;
	object->floor_z = 0u;
	object->state++;
	return shot_speeds;
}

/* Pulls the shot down; where it lands it bursts (hit sparks), able to hurt for 2 frames. */
void flying_saxophone_shot_fall(struct object *object)
{
	uint32_t landed = 0;

	landed = vector_apply_gravity(object);
	if (landed)
	{
		object->x_speed = 0;
		object->z_speed = 0x100;
		object->flags = 0xC0u;
		object->kind = 4u;
		object->animation = 0x80u;
		object->timer = 2u;
		object->state++;
	}
}

/* Counts the 2 frames down and makes the burst harmless. */
void flying_saxophone_shot_burst(struct object *object)
{
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
		return;
	object->flags = 0x80u;
	object->state++;
	flying_saxophone_shot_remove(object);
}

/* Frees the shot's slot when its burst ends. */
void flying_saxophone_shot_remove(struct object *object)
{
	if ((object->animation_flags & 1u) == 0u)
		return;
	object->flags = 0u;
}
