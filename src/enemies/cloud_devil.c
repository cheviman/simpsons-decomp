/**
 *    Name:        enemies/cloud_devil.c
 *    Description: stage 6's devil on a cloud (type F2) and its lightning bolt (4D40 type 28)
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Sets the lightning bolt up below the cloud with its sound. */
void lightning_bolt_setup(struct object *object)
{
	vector_object_setup(object, lightning_bolt_object_setup);
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_1;
	object->z -= 0x30;
	vector_queue_sound(SOUND_LIGHTNING);
	object->state++;
}

/* Frees the bolt's slot when its animation ends. */
void lightning_bolt_end(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
		object->flags = OBJECT_FREE;
}

/* Sets the devil up, hidden, at its height, with its x, heading and sweep from the cloud_devil tables by
   its parameter and 600 frames to stay. */
void cloud_devil_setup(struct object *object)
{
	uint8_t variant = 0;

	vector_object_setup(object, cloud_devil_object_setup);
	object->flags = OBJECT_HIDDEN;
	variant = object->parameter;
	object->cloud_devil.sweep_way = cloud_devil_sweep_ways[variant];
	object->cloud_devil.heading = (object->cloud_devil.heading & 0xFFu) | (cloud_devil_headings[variant] << 8);
	object->cloud_devil.sweep_rate = cloud_devil_sweep_rates[variant];
	object->x = cloud_devil_start_x[object->parameter];
	object->z = 0x40;
	object->timer = 0x80u;
	object->cloud_devil.stay_time = 0x258u;
	vector_choose_nearest_player(object);
	object->state++;
}

/* The devil's way in, by its action_step. */
void cloud_devil_come_in(struct object *object)
{
	switch (object->action_step & 0x7Fu)
	{
	case CLOUD_DEVIL_APPEAR:
		cloud_devil_appear(object);
		return;
	case CLOUD_DEVIL_START_FLYING:
		cloud_devil_start_flying(object);
		return;
	case CLOUD_DEVIL_WAIT_TO_FLY:
		cloud_devil_wait_to_fly(object);
		return;
	}
}

/* Shows the devil appearing, bobbing, with a sound. */
void cloud_devil_appear(struct object *object)
{
	cloud_devil_bob_in(object);
	object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
	vector_queue_sound(SOUND_BURST);
	object->animation = ANIMATION_RESTART | 4u;
	object->action_step++;
}

/* When it has appeared, sets the devil flying at the nearest player with a wait before its first bolt. */
void cloud_devil_start_flying(struct object *object)
{
	if ((object->animation_flags & ANIMATION_ENDED) == 0u)
		return;
	object->animation = ANIMATION_RESTART | 1u;
	if (object->parameter != 3u)
	{
		if (object->parameter == 2u)
			vector_queue_sound(SOUND_CLOUD_DEVIL_FLIES);
		cloud_devil_take_off(object);
		return;
	}
	object->timer = 8u;
	object->action_step++;
}

/* Counts a short wait down before the devil flies. */
void cloud_devil_wait_to_fly(struct object *object)
{
	if (--object->timer != 0u)
		return;
	cloud_devil_take_off(object);
}

/* Makes the devil hittable and sends it flying at the nearest player, with its first wait before a bolt
   and its speeds. */
void cloud_devil_take_off(struct object *object)
{
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_IN_AIR;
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
	if (object->cloud_devil.stay_time == 0u)
	{
		cloud_devil_steer(object);
		object->z_speed = 0x100;
		if (object->z >= 0x100u)
			object->flags = OBJECT_FREE;
		return;
	}
	object->cloud_devil.stay_time--;
	cloud_devil_bob(object);
	cloud_devil_steer(object);
	if (--object->timer != 0u)
		return;
	object->timer = 1u;
	object->state++;
	if (object->flags == OBJECT_FREE)
		return;
	if (OBJECT(object->target)->x <= object->x)
		object->attributes |= OBJECT_FACES_LEFT;
	else
		object->attributes &= ~OBJECT_FACES_LEFT;
}

/* Stops the devil and plays its lightning animation for 64 frames. */
void cloud_devil_stop_to_shoot(struct object *object)
{
	object->x_speed = 0;
	object->y_speed = 0;
	object->z_speed = 0;
	object->animation = ANIMATION_RESTART | 3u;
	object->timer = 0x40u;
	object->state++;
}

/* Counts down, then puts in a lightning bolt under the cloud. */
void cloud_devil_drop_bolt(struct object *object)
{
	struct object *ignored_object_2 = NULL;
	uint32_t slot_found = 0;

	if (--object->timer != 0u)
		return;
	vector_spawn_child(object, &ignored_object_2, &slot_found, cloud_devil_drop_bolt_child);
	object->timer = 0x20u;
	object->state++;
}

/* Counts down, then sends the devil flying again with a new wait before its next bolt. */
void cloud_devil_resume(struct object *object)
{
	if (--object->timer == 0u)
	{
		object->state = CLOUD_DEVIL_FLY;
		object->animation = ANIMATION_RESTART | 1u;
		cloud_devil_choose_shot_wait(object);
	}
}

/* The devil's hit (step FF), by its action_step. */
void cloud_devil_hurt(struct object *object)
{
	switch (object->action_step & 0x7Fu)
	{
	case CLOUD_DEVIL_HURT_START:
		cloud_devil_hurt_start(object);
		return;
	case CLOUD_DEVIL_HURT_SHAKE:
		cloud_devil_hurt_shake(object);
		return;
	}
}

/* Stops the hit devil, keeps its height and plays its hurt animation for 30 frames, with the hit sound. */
void cloud_devil_hurt_start(struct object *object)
{
	object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
	object->x_speed = 0;
	object->y_speed = 0;
	object->z_speed = 0;
	object->cloud_devil.kept_height = object->z;
	object->timer = 0x1Eu;
	vector_queue_sound(SOUND_HIT);
	object->animation = ANIMATION_RESTART | 5u;
	object->action_step++;
}

/* Shakes and flashes the hit devil, then sends it flying again. */
void cloud_devil_hurt_shake(struct object *object)
{
	cloud_devil_shake_height(object);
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
	object->animation = ANIMATION_RESTART | 1u;
	object->state = CLOUD_DEVIL_FLY;
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_IN_AIR;
	object->animation_flags = ANIMATION_DRAW_NOW;
	object->timer = 0x10u;
}

/* The beaten devil (step FE), by its action_step. */
void cloud_devil_die(struct object *object)
{
	switch (object->action_step & 0x7Fu)
	{
	case CLOUD_DEVIL_DIE_START:
		cloud_devil_die_start(object);
		return;
	case CLOUD_DEVIL_DIE_FALL:
		cloud_devil_die_fall(object);
		return;
	case CLOUD_DEVIL_DIE_END:
		cloud_devil_die_end(object);
		return;
	}
}

/* Stops the beaten devil with the hit sound and its falling animation. */
void cloud_devil_die_start(struct object *object)
{
	object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
	object->x_speed = 0;
	object->y_speed = 0;
	object->z_speed = 0;
	vector_queue_sound(SOUND_HIT);
	object->animation = ANIMATION_RESTART | 6u;
	object->action_step++;
}

/* Pulls the beaten devil down; when it lands, with a sound, plays its last animation. */
void cloud_devil_die_fall(struct object *object)
{
	if (vector_apply_gravity(object) == 0u)
		return;
	object->points |= POINTS_DUE;
	vector_queue_sound(SOUND_SHAKE);
	object->animation = ANIMATION_RESTART | 8u;
	object->action_step++;
}

/* Frees the devil's slot when its last animation ends. */
void cloud_devil_die_end(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
		object->flags = OBJECT_FREE;
}

/* Sets the hit devil's height speed toward its kept height plus a shake from cloud_devil_hurt_shakes. */
void cloud_devil_shake_height(struct object *object)
{
	object->z_speed = (uint8_t)(cloud_devil_hurt_shakes[object->timer & 3u] + object->cloud_devil.kept_height - object->z) << 8;
}

/* Steers the devil around its player: sweeps its heading back and forth on its side of him, follows his
   depth and keeps it on the screen. */
void cloud_devil_steer(struct object *object)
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
		if (object->cloud_devil.sweep_way != 0u)
		{
			new_heading = -object->cloud_devil.sweep_rate + object->cloud_devil.heading;
			heading_whole = (new_heading >> 8) & 0xFu;
			object->cloud_devil.heading = (heading_whole << 8) | (uint8_t)new_heading;
			if (heading_whole == 0xCu)
				object->cloud_devil.sweep_way = ~object->cloud_devil.sweep_way;
		}
		else
		{
			right_heading_up = object->cloud_devil.sweep_rate + object->cloud_devil.heading;
			heading_whole = (right_heading_up >> 8) & 0xFu;
			object->cloud_devil.heading = (heading_whole << 8) | (uint8_t)right_heading_up;
			if (heading_whole == 4u)
				object->cloud_devil.sweep_way = ~object->cloud_devil.sweep_way;
		}
	}
	else if (object->cloud_devil.sweep_way != 0u)
	{
		left_heading_down = -object->cloud_devil.sweep_rate + object->cloud_devil.heading;
		heading_whole = (left_heading_down >> 8) & 0xFu;
		object->cloud_devil.heading = (heading_whole << 8) | (uint8_t)left_heading_down;
		if (heading_whole == 4u)
			object->cloud_devil.sweep_way = ~object->cloud_devil.sweep_way;
	}
	else
	{
		left_heading_up = object->cloud_devil.sweep_rate + object->cloud_devil.heading;
		heading_whole = (left_heading_up >> 8) & 0xFu;
		object->cloud_devil.heading = (heading_whole << 8) | (uint8_t)left_heading_up;
		if (heading_whole == 0xCu)
			object->cloud_devil.sweep_way = ~object->cloud_devil.sweep_way;
	}
	cloud_devil_set_speeds(object);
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
	if (goal_x < 0x60u)
	{
		object->x_speed = (0x60u - object->x) << 8;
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
	if (goal_x >= 0x160u)
		object->x_speed = (0x5Fu - object->x) << 8;
	goal_y = object->y;
	if (goal_y < 0x90u)
	{
		object->y_speed = (0x90u - object->y) << 8;
		return;
	}
	if (goal_y >= 0x100u)
		object->y_speed = (0xFFu - object->y) << 8;
}

/* Bobs the appearing devil's height by cloud_devil_bob_up. */
void cloud_devil_bob_in(struct object *object)
{
	object->z_speed = (cloud_devil_bob_up[object->cloud_devil.bob_phase] + 0x40u - object->z) << 8;
	object->cloud_devil.bob_phase = (object->cloud_devil.bob_phase + 1u) & 0x1Fu;
}

/* Bobs the flying devil's height up and down by cloud_devil_bob_down and cloud_devil_bob_up. */
void cloud_devil_bob(struct object *object)
{
	uint8_t phase = 0;
	int8_t height = 0;

	phase = object->cloud_devil.bob_phase;
	if ((phase & 0xE0u) != 0u)
		height = cloud_devil_bob_up[phase & 0x1Fu];
	else
		height = cloud_devil_bob_down[phase & 0x1Fu];
	object->z_speed = (height + 0x40u - object->z) << 8;
	object->cloud_devil.bob_phase++;
}

/* Sets the devil's x and y speeds by its heading, slow while it circles its player, fast otherwise. */
void cloud_devil_set_speeds(struct object *object)
{
	const struct velocity *speeds = NULL;

	if (object->state != CLOUD_DEVIL_FLY)
		speeds = cloud_devil_fast_velocities;
	else
		speeds = cloud_devil_slow_velocities;
	speeds += object->cloud_devil.heading >> 8;
	object->x_speed = speeds->x_speed;
	object->y_speed = speeds->y_speed;
}

/* Picks the frames before the devil's next bolt at random from cloud_devil_shot_waits. */
void cloud_devil_choose_shot_wait(struct object *object)
{
	object->timer = cloud_devil_shot_waits[vector_next_random_byte() & 3u];
}
