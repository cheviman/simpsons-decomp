/**
 *    Name:        objects/clown_on_ball.c
 *    Description: Krustyland's clown on a ball, its attacks, and its ball
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Runs the step the ball's burst is in: the burst, then its end. */
void clown_ball_burst_steps(struct object *object)
{
	switch (object->action & 0x7Fu)
	{
	case CLOWN_BALL_BURST:
		clown_ball_burst(object);
		return;
	case CLOWN_BALL_BURST_END:
		clown_ball_burst_end(object);
		return;
	}
	unreachable();
}

/* Turns the ball into a burst. */
void clown_ball_burst(struct object *object)
{
	object->kind = KIND_HIT_SPARKS;
	object->animation = ANIMATION_RESTART;
	object->action++;
}

/* Takes the burst away when its animation ends. */
void clown_ball_burst_end(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
		object->flags = OBJECT_FREE;
}

/* Sends the ball flying up the screen. */
void clown_ball_start(struct object *object)
{
	vector_object_setup(object, clown_ball_setup);
	if ((object->parameter & 1u) == 0u)
	{
		object->kind = KIND_KNIGHT_5;
		object->animation = ANIMATION_RESTART | 0x11u;
	}
	object->y_speed = -0x40;
	object->z_speed = 0x400;
	object->state = CLOWN_BALL_FALL_2;
	object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
}

/* Falls and bursts on landing. */
void clown_ball_fall(struct object *object)
{
	if (vector_apply_gravity(object))
	{
		object->kind = KIND_HIT_SPARKS;
		object->animation = ANIMATION_RESTART;
		object->state++;
	}
}

/* Takes the burst away when its animation ends. */
void clown_ball_vanish(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
		object->flags = OBJECT_FREE;
}

/* Sets up the clown on a ball: fighting at once, or posing out of play by its spawn's state. */
void clown_on_ball_start(struct object *object)
{
	const struct clown_pose *clown_pose = NULL;
	uint8_t parameter = 0;

	vector_object_setup(object, clown_on_ball_setup);
	object->clown_on_ball.vanishes = 1u;
	object->clown_on_ball.setup_count++;
	object->behaviour = data_place(clown_on_ball_start_enemy_behaviour);
	object->retarget_time = 0x10u;
	clown_pose = clown_on_ball_poses;
	parameter = object->parameter;
	if ((parameter & 0x80u) == 0u)
	{
		object->parameter = 0u;
		object->state = ENEMY_THINK;
		return;
	}
	clown_pose += parameter & 0x7Fu;
	object->animation = clown_pose->animation;
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | clown_pose->attributes;
	object->parameter = 0u;
	object->entrance_pending = 0xFFu;
	object->enemy_class = -1;
	object->state++;
}

/* Poses until it comes left of x 224, then fights. */
void clown_on_ball_pose(struct object *object)
{
	if (object->x < 0xE0u)
	{
		object->enemy_class = ENEMY_CLASS_NONE;
		object->entrance_pending = 0u;
		object->state++;
	}
}

/* Starts its strike. */
void clown_on_ball_strike_swing(struct object *object)
{
	object->animation = ANIMATION_RESTART | 0x10u;
	object->action_step++;
}

/* Puts out the strike's hit box at its mark and goes back to the fight when the animation ends. */
void clown_on_ball_strike(struct object *object)
{
	if ((object->animation_flags & ANIMATION_ENDED) == 0u)
	{
		if ((object->animation_flags & ANIMATION_MARK) == 0u)
		{
			vector_set_hit_box(object, clown_on_ball_body_box);
			return;
		}
		vector_set_hit_box(object, clown_on_ball_strike_box);
		return;
	}
	vector_set_hit_box(object, clown_on_ball_body_box);
	object->state = ENEMY_THINK;
	object->timer = 0u;
}

/* Jumps: straight up when near its target, towards it when far. */
void clown_on_ball_jump(struct object *object)
{
	object->animation = ANIMATION_RESTART | 0x10u;
	object->z_speed = 0x600;
	if (object->target_dx >= 0x20u)
	{
		object->z_speed = 0x400;
		object->x_speed = 0x180;
		if (object->target_direction >= 0x40u && object->target_direction < 0xC0u)
			object->x_speed = -object->x_speed;
	}
	object->action_step++;
}

/* Falls with its hit box and goes back to the fight on landing. */
void clown_on_ball_jump_fall(struct object *object)
{
	object->z_speed -= 0x20u;
	if (vector_check_landing(object) == 0u)
	{
		if ((object->animation_flags & ANIMATION_MARK) == 0u)
		{
			vector_set_hit_box(object, clown_on_ball_body_box);
			return;
		}
		vector_set_hit_box(object, clown_on_ball_strike_box);
		return;
	}
	vector_set_hit_box(object, clown_on_ball_body_box);
	object->state = ENEMY_THINK;
	object->timer = 0u;
}

/* Winds up for 32 frames. */
void clown_on_ball_charge_wind_up(struct object *object)
{
	object->animation = ANIMATION_RESTART | 0x10u;
	object->timer = 0x20u;
	object->action_step++;
	if ((object->animation_flags & ANIMATION_MARK) == 0u)
	{
		vector_set_hit_box(object, clown_on_ball_body_box);
		return;
	}
	vector_set_hit_box(object, clown_on_ball_strike_box);
}

/* Rolls at its target for 32 frames. */
void clown_on_ball_charge(struct object *object)
{
	if (--object->timer != 0u)
	{
		if ((object->animation_flags & ANIMATION_MARK) == 0u)
		{
			vector_set_hit_box(object, clown_on_ball_body_box);
			return;
		}
		vector_set_hit_box(object, clown_on_ball_strike_box);
		return;
	}
	object->timer = 0x20u;
	object->x_speed = 0x200;
	if (object->target_direction >= 0x40u && object->target_direction < 0xC0u)
		object->x_speed = -object->x_speed;
	object->action_step++;
	if ((object->animation_flags & ANIMATION_MARK) == 0u)
	{
		vector_set_hit_box(object, clown_on_ball_body_box);
		return;
	}
	vector_set_hit_box(object, clown_on_ball_strike_box);
}

/* Turns round half the time and rolls on for 40 frames. */
void clown_on_ball_charge_turn(struct object *object)
{
	if (--object->timer != 0u)
	{
		if ((object->animation_flags & ANIMATION_MARK) == 0u)
		{
			vector_set_hit_box(object, clown_on_ball_body_box);
			return;
		}
		vector_set_hit_box(object, clown_on_ball_strike_box);
		return;
	}
	if (ram.random_number & 1u)
		object->x_speed = -object->x_speed;
	object->timer = 0x28u;
	object->action_step++;
	if ((object->animation_flags & ANIMATION_MARK) == 0u)
	{
		vector_set_hit_box(object, clown_on_ball_body_box);
		return;
	}
	vector_set_hit_box(object, clown_on_ball_strike_box);
}

/* Stops and goes back to the fight. */
void clown_on_ball_charge_end(struct object *object)
{
	if (--object->timer != 0u)
		return;
	object->x_speed = 0;
	vector_set_hit_box(object, clown_on_ball_body_box);
	object->state = ENEMY_THINK;
	object->timer = 0u;
}

/* Pauses (one of two animations) for a time by the game's rank. */
void clown_on_ball_pause(struct object *object)
{
	object->animation = ANIMATION_RESTART | 6u;
	if (ram.random_number & 1u)
		object->animation = (object->animation + 1u) | ANIMATION_RESTART;
	object->timer = clown_on_ball_pause_waits_by_rank[ram.rank >> 3];
	object->action_step++;
}

/* Goes back to the fight. */
void clown_on_ball_pause_end(struct object *object)
{
	if (--object->timer == 0u)
	{
		object->state = ENEMY_THINK;
		object->timer = 0u;
		return;
	}
}

/* Starts hopping away from its target, four hops. */
void clown_on_ball_hop_away(struct object *object)
{
	object->animation = ANIMATION_RESTART | 0x10u;
	object->clown_on_ball.hops_left = 4u;
	object->z_speed = 0x600;
	object->x_speed = -0x80;
	if (object->target_direction >= 0x40u && object->target_direction < 0xC0u)
		object->x_speed = -object->x_speed;
	object->action_step++;
}

/* Hops on until the fourth landing, staying within the screen, then goes back to the fight. */
void clown_on_ball_hop(struct object *object)
{
	if (vector_apply_gravity(object) == 0u)
	{
		if (!X_BETWEEN(object->x, PAST_LEFT(0), PAST_RIGHT(0)))
			object->x_speed = 0;
		return;
	}
	if (--object->clown_on_ball.hops_left == 0u)
	{
		object->state = ENEMY_THINK;
		object->timer = 0u;
		return;
	}
	object->z_speed = 0x400;
	if (!X_BETWEEN(object->x, PAST_LEFT(0), PAST_RIGHT(0)))
		object->x_speed = 0;
}

/* Works out the x and y offsets of a point at a given angle and radius round a centre. */
void orbit_offset(uint8_t angle_2, uint8_t radius)
{
	uint8_t swap = 0, quadrant_bits = 0;

	ram.orbit_quarter_angle = angle_2;
	ram.orbit_angle_and_radius = (angle_2 << 8) | radius;
	ram.orbit_quarter_angle &= 0x3Fu;
	ram.orbit_x_offset_low = (orbit_cosines[ram.orbit_quarter_angle] * radius) >> 8;
	ram.orbit_y_offset_low = (orbit_cosines[0x3F - ram.orbit_quarter_angle] * ram.orbit_radius) >> 8;
	ram.orbit_x_offset_high = 0u;
	ram.orbit_y_offset_high = 0u;
	if ((ram.orbit_angle & 0x40u) != 0u)
	{
		swap = ram.orbit_y_offset_low;
		ram.orbit_y_offset_low = ram.orbit_x_offset_low;
		ram.orbit_x_offset_low = swap;
	}
	if ((ram.orbit_angle & 0x80u) != 0u)
		ram.orbit_y_offset = -ram.orbit_y_offset;
	quadrant_bits = ram.orbit_angle & 0xC0u;
	if (quadrant_bits != 0u && quadrant_bits != 0xC0u)
		ram.orbit_x_offset = -ram.orbit_x_offset;
}
