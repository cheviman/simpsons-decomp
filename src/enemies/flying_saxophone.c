/**
 *    Name:        enemies/flying_saxophone.c
 *    Description: stage 6's flying kind B8 thrower (type FC) and its shots (5280 type F3)
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Turns the flyer toward its player by which side of him it is. */
void flying_saxophone_face_player(struct object *object)
{
	struct object *target_player = NULL;

	if (object->flags == OBJECT_FREE)
		return;
	target_player = OBJECT(object->target);
	if (target_player->x <= object->x)
		object->attributes |= OBJECT_FACES_LEFT;
	else
		object->attributes &= ~OBJECT_FACES_LEFT;
}

/* Sets the flyer up leaping in big from the front with a sound, with its heading, sweep and descent from
   the flying_saxophone tables and about 20 seconds to stay. */
void flying_saxophone_setup(struct object *object)
{
	uint8_t variant = 0;

	vector_object_setup(object, flying_saxophone_object_setup);
	object->zoom_x = 0x80u;
	object->zoom_y = 0x80u;
	object->flags = OBJECT_SHOWN | OBJECT_ZOOMED | OBJECT_IN_AIR;
	object->floor_z = 0;
	variant = object->parameter;
	object->flying_saxophone.sweep_way = flying_saxophone_sweep_ways[variant];
	object->flying_saxophone.heading = (object->flying_saxophone.heading & 0xFFu) | (flying_saxophone_headings[variant] << 8);
	object->flying_saxophone.sweep_rate = flying_saxophone_sweep_rates[variant];
	object->flying_saxophone.descent_slowdown = flying_saxophone_descent_slowdowns[variant];
	object->flying_saxophone.descent_y_speed = flying_saxophone_descent_y_speeds[object->parameter];
	object->attributes = OBJECT_PRIORITY_2;
	object->x = 0xE0u;
	vector_queue_sound(SOUND_FALL);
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
	switch (object->action_step & 0x7Fu)
	{
	case FLYING_SAXOPHONE_LEAP_IN:
		flying_saxophone_leap_in(object);
		return;
	case FLYING_SAXOPHONE_DESCEND:
		flying_saxophone_descend(object);
		return;
	case FLYING_SAXOPHONE_HOVER:
		flying_saxophone_hover(object);
		return;
	case FLYING_SAXOPHONE_RISE:
		flying_saxophone_rise(object);
		return;
	case FLYING_SAXOPHONE_TAKE_OFF:
		flying_saxophone_take_off(object);
		return;
	}
}

/* Shrinks the leaping flyer and slows it; once it falls, gives it its y speed
   (flying_saxophone_descent_y_speeds). */
void flying_saxophone_leap_in(struct object *object)
{
	object->flags = OBJECT_SHOWN | OBJECT_ZOOMED | OBJECT_IN_AIR;
	object->zoom_x--;
	object->zoom_y = object->zoom_x;
	object->x_speed -= 0x10u;
	object->z_speed -= 0x10u;
	if (object->z_speed < 0)
	{
		object->y_speed = object->flying_saxophone.descent_y_speed;
		object->attributes = OBJECT_PRIORITY_1;
		object->action_step++;
	}
}

/* Shrinks the flyer to its plain size and slows it as it comes down to its flying height, then stops it
   for 32 frames. */
void flying_saxophone_descend(struct object *object)
{
	uint8_t zoom = 0;

	zoom = object->zoom_x - 2u;
	if (zoom < 0x40u)
		object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
	else
	{
		object->zoom_x = zoom;
		object->zoom_y = zoom;
		object->flags = OBJECT_SHOWN | OBJECT_ZOOMED | OBJECT_IN_AIR;
	}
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
	flying_saxophone_bob_in(object);
	if (--object->timer == 0u)
	{
		object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
		object->timer = 0x12u;
		object->z_speed = 0x100;
		object->action_step++;
	}
}

/* Moves the flyer by its heading while it rises to its flying height. */
void flying_saxophone_rise(struct object *object)
{
	flying_saxophone_set_speeds(object);
	if (--object->timer == 0u)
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
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_IN_AIR;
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
	if (object->flying_saxophone.stay_time == 0u)
	{
		flying_saxophone_steer(object);
		object->z_speed = 0x100;
		if (object->z >= 0x100u)
			object->flags = OBJECT_FREE;
		return;
	}
	object->flying_saxophone.stay_time--;
	flying_saxophone_bob(object);
	flying_saxophone_steer(object);
	if (--object->timer != 0u)
		return;
	object->flying_saxophone.shots_left = 4u;
	object->timer = 1u;
	if ((--object->flying_saxophone.throw_count & 3u) != 0u)
	{
		object->state = FLYING_SAXOPHONE_VOLLEY;
		flying_saxophone_face_player(object);
		return;
	}
	object->state = FLYING_SAXOPHONE_SINGLE_THROW;
	flying_saxophone_face_player(object);
}

/* Throws three shots in a row, 7 frames apart, with a sound at the first, still flying. */
void flying_saxophone_volley(struct object *object)
{
	struct object *ignored_object_2 = NULL;
	uint32_t slot_found = 0;

	flying_saxophone_bob(object);
	flying_saxophone_steer(object);
	if (--object->timer != 0u)
	{
		flying_saxophone_face_player(object);
		return;
	}
	if (object->flying_saxophone.shots_left == 4u)
		vector_queue_sound(SOUND_SAXOPHONE_VOLLEY);
	if (--object->flying_saxophone.shots_left == 0u)
	{
		object->state = FLYING_SAXOPHONE_FLY;
		object->animation = ANIMATION_RESTART;
		flying_saxophone_choose_throw_wait(object);
		return;
	}
	object->animation = ANIMATION_RESTART | 0x15u;
	vector_spawn_child(object, &ignored_object_2, &slot_found, flying_saxophone_volley_shots[object->flying_saxophone.shots_left & 3u]);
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

	flying_saxophone_bob(object);
	flying_saxophone_steer(object);
	if (--object->timer != 0u)
	{
		flying_saxophone_face_player(object);
		return;
	}
	if (--object->flying_saxophone.shots_left == 0u)
	{
		object->state = FLYING_SAXOPHONE_FLY;
		object->animation = ANIMATION_RESTART;
		flying_saxophone_choose_throw_wait(object);
		return;
	}
	object->animation = ANIMATION_RESTART | 0x10u;
	vector_spawn_child(object, &ignored_object_2, &slot_found, flying_saxophone_single_shots[object->flying_saxophone.shots_left & 1u]);
	flying_saxophone_next_throw_wait(object);
}

/* The flyer's hit (step FF), by its action_step. */
void flying_saxophone_hurt(struct object *object)
{
	switch (object->action_step & 0x7Fu)
	{
	case FLYING_SAXOPHONE_HURT_START:
		flying_saxophone_hurt_start(object);
		return;
	case FLYING_SAXOPHONE_HURT_SHAKE:
		flying_saxophone_hurt_shake(object);
		return;
	}
}

/* Stops the hit flyer, keeps its height and plays its hurt animation for 30 frames with its sound. */
void flying_saxophone_hurt_start(struct object *object)
{
	object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
	object->x_speed = 0;
	object->y_speed = 0;
	object->z_speed = 0;
	object->flying_saxophone.kept_height = object->z;
	object->timer = 0x1Eu;
	vector_queue_sound(SOUND_SAXOPHONE_HURT);
	object->animation = ANIMATION_RESTART | 9u;
	object->action_step++;
}

/* Shakes and flashes the hit flyer, then sends it flying again. */
void flying_saxophone_hurt_shake(struct object *object)
{
	flying_saxophone_shake_height(object);
	if (--object->timer != 0u)
	{
		if (object->timer & 1u)
			object->attributes = (object->attributes & OBJECT_PRIORITY) | OBJECT_OWN_COLOUR | 0xFu;
		else
			object->attributes &= ~OBJECT_OWN_COLOUR;
		object->animation_flags = ANIMATION_DRAW_NOW;
		return;
	}
	object->attributes &= ~OBJECT_OWN_COLOUR;
	object->animation = ANIMATION_RESTART;
	object->state = FLYING_SAXOPHONE_FLY;
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_IN_AIR;
	object->animation_flags = ANIMATION_DRAW_NOW;
	object->timer = 0x10u;
}

/* The beaten flyer (step FE), by its action_step. */
void flying_saxophone_die(struct object *object)
{
	switch (object->action_step & 0x7Fu)
	{
	case FLYING_SAXOPHONE_DIE_START:
		flying_saxophone_die_start(object);
		return;
	case FLYING_SAXOPHONE_DIE_FALL:
		flying_saxophone_die_fall(object);
		return;
	case FLYING_SAXOPHONE_DIE_END:
		flying_saxophone_die_end(object);
		return;
	}
}

/* Stops the beaten flyer with its sound and its falling animation. */
void flying_saxophone_die_start(struct object *object)
{
	vector_queue_sound(SOUND_SAXOPHONE_HURT);
	object->x_speed = 0;
	object->y_speed = 0;
	object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
	object->animation = ANIMATION_RESTART | 8u;
	object->action_step++;
}

/* Pulls the beaten flyer down; when it lands, plays a sound. */
void flying_saxophone_die_fall(struct object *object)
{
	if (vector_apply_gravity(object) == 0u)
	{
		flying_saxophone_die_end(object);
		return;
	}
	vector_queue_sound(SOUND_SAXOPHONE_FALLS);
	object->action_step++;
	flying_saxophone_die_end(object);
}

/* Frees the flyer's slot when its animation ends. */
void flying_saxophone_die_end(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
	{
		object->points |= POINTS_DUE;
		object->flags = OBJECT_FREE;
	}
}

/* Sets the hit flyer's height speed toward its kept height plus a shake from
   flying_saxophone_hurt_shakes. */
void flying_saxophone_shake_height(struct object *object)
{
	object->z_speed = (uint8_t)(flying_saxophone_hurt_shakes[object->timer & 3u] + object->flying_saxophone.kept_height - object->z) << 8;
}

/* Steers the flyer around its player: sweeps its heading back and forth on its side of him, follows his
   depth and keeps it on the screen. */
void flying_saxophone_steer(struct object *object)
{
	uint8_t heading_whole = 0;
	uint16_t goal_x = 0, goal_y = 0, new_heading = 0, right_heading_up = 0, left_heading_down = 0, left_heading_up = 0, depth_distance = 0;
	struct object *target_player = NULL;
	int16_t dy = 0;

	target_player = OBJECT(object->target);
	if ((ram.frame_count & 0x7F00u) == 0u)
		target_player = vector_choose_nearest_player(object);
	if (object->x < target_player->x)
	{
		if (object->flying_saxophone.sweep_way != 0u)
		{
			new_heading = -object->flying_saxophone.sweep_rate + object->flying_saxophone.heading;
			heading_whole = (new_heading >> 8) & 0xFu;
			object->flying_saxophone.heading = (heading_whole << 8) | (uint8_t)new_heading;
			if (heading_whole == 0xCu)
				object->flying_saxophone.sweep_way = ~object->flying_saxophone.sweep_way;
		}
		else
		{
			right_heading_up = object->flying_saxophone.sweep_rate + object->flying_saxophone.heading;
			heading_whole = (right_heading_up >> 8) & 0xFu;
			object->flying_saxophone.heading = (heading_whole << 8) | (uint8_t)right_heading_up;
			if (heading_whole == 4u)
				object->flying_saxophone.sweep_way = ~object->flying_saxophone.sweep_way;
		}
	}
	else if (object->flying_saxophone.sweep_way != 0u)
	{
		left_heading_down = -object->flying_saxophone.sweep_rate + object->flying_saxophone.heading;
		heading_whole = (left_heading_down >> 8) & 0xFu;
		object->flying_saxophone.heading = (heading_whole << 8) | (uint8_t)left_heading_down;
		if (heading_whole == 4u)
			object->flying_saxophone.sweep_way = ~object->flying_saxophone.sweep_way;
	}
	else
	{
		left_heading_up = object->flying_saxophone.sweep_rate + object->flying_saxophone.heading;
		heading_whole = (left_heading_up >> 8) & 0xFu;
		object->flying_saxophone.heading = (heading_whole << 8) | (uint8_t)left_heading_up;
		if (heading_whole == 0xCu)
			object->flying_saxophone.sweep_way = ~object->flying_saxophone.sweep_way;
	}
	flying_saxophone_set_speeds(object);
	target_player = OBJECT(object->target);
	dy = object->y - target_player->y;
	ram.steer_dy_high = dy >> 8;
	depth_distance = dy < 0 ? -dy : dy;
	if (depth_distance >= 4u)
	{
		object->y_speed = 0x100;
		if (ram.steer_dy_high >= 0)
			object->y_speed = -object->y_speed;
	}
	goal_x = object->x;
	if (goal_x < 0x40u)
	{
		object->x_speed = (0x40u - object->x) << 8;
		goal_y = object->y;
		if (goal_y < 0x90u)
		{
			object->y_speed = (0x90u - object->y) << 8;
			return;
		}
		if (goal_y >= 0x100u)
			object->y_speed = (0xFFu - object->y) << 8;
		return;
	}
	if (goal_x >= 0x180u)
		object->x_speed = (0x7Fu - object->x) << 8;
	goal_y = object->y;
	if (goal_y < 0x90u)
	{
		object->y_speed = (0x90u - object->y) << 8;
		return;
	}
	if (goal_y >= 0x100u)
		object->y_speed = (0xFFu - object->y) << 8;
}

/* Bobs the arriving flyer's height by flying_saxophone_bob_up. */
void flying_saxophone_bob_in(struct object *object)
{
	object->z_speed = (flying_saxophone_bob_up[object->flying_saxophone.bob_phase] + 0x40u - object->z) << 8;
	object->flying_saxophone.bob_phase = (object->flying_saxophone.bob_phase + 1u) & 0x1Fu;
}

/* Bobs the flying flyer's height up and down by flying_saxophone_bob_down and flying_saxophone_bob_up. */
void flying_saxophone_bob(struct object *object)
{
	uint8_t phase = 0;
	int8_t height = 0;

	phase = object->flying_saxophone.bob_phase;
	if ((phase & 0xE0u) != 0u)
		height = flying_saxophone_bob_up[phase & 0x1Fu];
	else
		height = flying_saxophone_bob_down[phase & 0x1Fu];
	object->z_speed = (height + 0x40u - object->z) << 8;
	object->flying_saxophone.bob_phase++;
}

/* Sets the flyer's x and y speeds by its heading from flying_saxophone_velocities. */
void flying_saxophone_set_speeds(struct object *object)
{
	const struct velocity *speeds = NULL;

	speeds = &flying_saxophone_velocities[object->flying_saxophone.heading >> 8];
	object->x_speed = speeds->x_speed;
	object->y_speed = speeds->y_speed;
}

/* Picks the frames before the flyer's next throw at random from flying_saxophone_shot_waits. */
void flying_saxophone_choose_throw_wait(struct object *object)
{
	object->timer = flying_saxophone_shot_waits[vector_next_random_byte() & 3u];
}

/* Sets the shot up with its animation by its state, thrown up with one of four x speeds at random. */
void flying_saxophone_shot_setup(struct object *object)
{
	vector_object_setup(object, flying_saxophone_shot_object_setup);
	object->flags = OBJECT_SHOWN;
	object->animation = flying_saxophone_shot_animations[object->parameter];
	object->z_speed = 0x400;
	object->x_speed = flying_saxophone_shot_speeds[ram.random_number & 3u];
	if ((object->attributes & OBJECT_FACES_LEFT) != 0u)
		object->x_speed = -object->x_speed;
	object->attributes = (object->attributes & ~(OBJECT_FACES_LEFT | OBJECT_PRIORITY)) | OBJECT_FACES_LEFT | OBJECT_PRIORITY_1;
	object->floor_z = 0;
	object->state++;
}

/* Pulls the shot down; where it lands it bursts (hit sparks), able to hurt for 2 frames. */
void flying_saxophone_shot_fall(struct object *object)
{
	if (vector_apply_gravity(object))
	{
		object->x_speed = 0;
		object->z_speed = 0x100;
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
		object->kind = KIND_HIT_SPARKS;
		object->animation = ANIMATION_RESTART;
		object->timer = 2u;
		object->state++;
	}
}

/* Counts the 2 frames down and makes the burst harmless. */
void flying_saxophone_shot_burst(struct object *object)
{
	if (--object->timer != 0u)
		return;
	object->flags = OBJECT_SHOWN;
	object->state++;
	flying_saxophone_shot_remove(object);
}

/* Frees the shot's slot when its burst ends. */
void flying_saxophone_shot_remove(struct object *object)
{
	if ((object->animation_flags & ANIMATION_ENDED) == 0u)
		return;
	object->flags = OBJECT_FREE;
}
