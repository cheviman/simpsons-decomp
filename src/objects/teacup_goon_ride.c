/**
 *    Name:        objects/teacup_goon_ride.c
 *    Description: Krustyland's ride: its hub, its arms, the kind 88 enemies riding it
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Sets up the ride's hub, unseen. */
void teacup_goon_ride_start(struct object *object)
{
	vector_object_setup(object, teacup_goon_ride_setup);
	object->flags = OBJECT_HIDDEN;
	ram.unread_teacup_byte = 0u;
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_2;
	object->x += 0x40u;
	object->state++;
}

/* Holds the scroll until fewer than 2 enemies are left, then puts in its three arms a third of a turn
   apart. */
void teacup_goon_ride_put_in_arms(struct object *object)
{
	uint32_t child_placed = 0;
	struct object *arm = NULL;

	ram.camera_x_held--;
	if (ram.enemies_present >= 2u)
		return;
	object->state++;
	object->teacup_goon_ride.arms = 0u;
	ram.ride_part_angle = 0x40u;
	for (ram.ride_parts_left = 3u; ram.ride_parts_left != 0u; ram.ride_parts_left--)
	{
		spawn_list_2_child(object, teacup_goon_ride_put_in_arms_child, &arm, &child_placed);
		if (child_placed == 0u)
			break;
		arm->teacup_goon_ride_arm.ride_hub = ADDRESS(object);
		object->teacup_goon_ride.arms++;
		arm->teacup_goon_ride_arm.radius = 0x80u;
		arm->teacup_goon_ride_arm.angle = ram.ride_part_angle;
		ram.ride_part_angle += 0x55u;
		arm->teacup_goon_ride_arm.frame_offset = ram.ride_parts_left << 3;
	}
}

/* Waits until the police car stop signal is set. */
void teacup_goon_ride_wait_signal(struct object *object)
{
	if (ram.police_car_stop_signal != 0u)
	{
		object->timer = 0x40u;
		object->state++;
	}
}

/* Waits 64 frames. */
void teacup_goon_ride_wait(struct object *object)
{
	if (--object->timer == 0u)
		object->state++;
}

/* Waits until fewer than 2 enemies are left. */
void teacup_goon_ride_wait_enemies(struct object *object)
{
	if (ram.enemies_present < 2u)
		object->state++;
}

/* Once its arms and riders are gone, goes away, putting in a last goon. */
void teacup_goon_ride_end(struct object *object)
{
	uint32_t slot_found = 0;
	struct object *last_goon = NULL;

	if (object->teacup_goon_ride.arms != 0u || object->teacup_goon_ride.riders_out != 0u)
		return;
	object->flags = OBJECT_FREE;
	vector_spawn_child(object, &last_goon, &slot_found, teacup_goon_ride_end_child);
}

/* Sets up an arm of the ride, unseen, at its place round the hub. */
void teacup_goon_ride_arm_start(struct object *object)
{
	vector_object_setup(object, teacup_goon_ride_setup);
	object->flags = OBJECT_HIDDEN;
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_1;
	object->timer = 1u;
	teacup_goon_ride_arm_orbit(object);
	object->action++;
	object->state++;
}

/* Puts in the arm's two fat goons in teacups, half a turn apart, and counts the riders on it. */
void teacup_goon_ride_arm_put_in_riders(struct object *object)
{
	uint32_t slot_found = 0;
	struct object *rider = NULL;

	object->teacup_goon_ride_arm.riders = 0u;
	object->teacup_goon_ride_arm.riders_on = 0u;
	ram.ride_part_angle = 0x40u;
	for (ram.ride_parts_left = 2u; ram.ride_parts_left != 0u; ram.ride_parts_left--)
	{
		vector_spawn_child(object, &rider, &slot_found, teacup_goon_ride_arm_put_in_riders_child);
		if (slot_found == 0u)
			break;
		object->teacup_goon_ride_arm.riders++;
		object->teacup_goon_ride_arm.riders_on++;
		rider->teacup_goon.radius = 0x40u;
		rider->teacup_goon.angle = ram.ride_part_angle;
		ram.ride_part_angle -= 0x80u;
		rider->teacup_goon.leave_turn = ram.ride_parts_left;
		rider->teacup_goon.frame_offset = rider->teacup_goon.leave_turn + object->teacup_goon_ride_arm.frame_offset;
		rider->timer = 1u;
	}
}

/* Puts in its riders, then waits until the hub starts the ride. */
void teacup_goon_ride_arm_wait_start(struct object *object)
{
	struct object *hub = NULL;

	if (object->action != 0u)
	{
		object->action = 0u;
		teacup_goon_ride_arm_put_in_riders(object);
	}
	hub = OBJECT(object->teacup_goon_ride_arm.ride_hub);
	if (hub->state == TEACUP_GOON_RIDE_WAIT_SIGNAL)
	{
		object->timer = 1u;
		object->state++;
	}
}

/* Turns round the hub until the hub's next step. */
void teacup_goon_ride_arm_turn(struct object *object)
{
	struct object *hub = NULL;

	if (--object->timer == 0u)
	{
		object->timer = 1u;
		teacup_goon_ride_arm_orbit(object);
	}
	hub = OBJECT(object->teacup_goon_ride_arm.ride_hub);
	if (hub->state == TEACUP_GOON_RIDE_WAIT)
	{
		object->timer = 1u;
		object->teacup_goon_ride_arm.turn_time = 0x40u;
		object->state++;
	}
}

/* Turns round the hub for 64 frames more. */
void teacup_goon_ride_arm_turn_for_time(struct object *object)
{
	if (--object->timer != 0u)
		return;
	object->timer = 1u;
	teacup_goon_ride_arm_orbit(object);
	if (--object->teacup_goon_ride_arm.turn_time == 0u)
		object->state++;
}

/* Turns until both its riders are gone, then goes away, counted off the hub's arms. */
void teacup_goon_ride_arm_turn_until_empty(struct object *object)
{
	struct object *hub = NULL;

	if (--object->timer == 0u)
	{
		object->timer = 1u;
		teacup_goon_ride_arm_orbit(object);
	}
	if (object->teacup_goon_ride_arm.riders == 0u)
	{
		hub = OBJECT(object->teacup_goon_ride_arm.ride_hub);
		hub->teacup_goon_ride.arms--;
		object->flags = OBJECT_FREE;
	}
}

/* Moves the arm one step round the hub, by its angle and radius. */
void teacup_goon_ride_arm_orbit(struct object *object)
{
	struct object *hub = NULL;

	hub = OBJECT(object->teacup_goon_ride_arm.ride_hub);
	object->teacup_goon_ride_arm.angle -= 1u;
	orbit_offset(object->teacup_goon_ride_arm.angle, object->teacup_goon_ride_arm.radius);
	object->x_speed = (uint8_t)(hub->x + ram.orbit_x_offset - object->x) << 8;
	ram.orbit_y_offset = ram.orbit_y_offset >> 1;
	object->y_speed = (uint8_t)(hub->y + ram.orbit_y_offset - object->y) << 8;
}

/* Sends the piece flying up and away at a random speed, with one of two looks. */
void teacup_goon_piece_start(struct object *object)
{
	uint8_t random = 0;
	struct object *rider = NULL;

	vector_object_setup(object, teacup_goon_piece_setup);
	rider = OBJECT(object->parent);
	object->attributes = rider->attributes & OBJECT_PRIORITY;
	object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
	object->z_speed = 0x400;
	random = ram.random_number;
	object->x_speed = 0x100u | random;
	if (random & 1u)
	{
		object->teacup_goon_piece.second_look++;
		object->animation = ANIMATION_RESTART | 0x39u;
	}
	if (object->x >= 0xE0u)
		object->x_speed = -object->x_speed;
	object->state++;
	face_movement(object);
}

/* Falls and lands, lying with its landed look. */
void teacup_goon_piece_fall(struct object *object)
{
	object->z_speed -= 0x18u;
	if (vector_check_landing(object) == 0u)
		return;
	if (object->teacup_goon_piece.second_look == 0u)
		object->animation = ANIMATION_RESTART | 0x3Bu;
	else
		object->animation = ANIMATION_RESTART | 0x3Au;
	object->x_speed = 0;
	object->timer = 0x20u;
	object->state++;
}

/* Blinks for 32 frames and goes away. */
void teacup_goon_piece_blink(struct object *object)
{
	object->flags = (object->flags ^ OBJECT_SHOWN) | OBJECT_INVULNERABLE;
	if (--object->timer == 0u)
		object->flags = OBJECT_FREE;
}

/* Beaten: the goon goes away with a sound, is counted off the hub and sheds its piece. */
void teacup_goon_beaten(struct object *object)
{
	uint32_t child_placed = 0;
	struct object *hub = NULL, *ignored16 = NULL;

	vector_queue_sound(SOUND_BURST);
	hub = OBJECT(object->teacup_goon.hub);
	if ((int8_t)--hub->teacup_goon_ride.riders_out < 0)
		hub->teacup_goon_ride.riders_out = 0u;
	object->flags = OBJECT_FREE;
	object->points |= POINTS_DUE;
	spawn_list_2_child(object, teacup_goon_beaten_child, &ignored16, &child_placed);
	spawn_fireman_goon_effect(object);
}

/* Runs the enemy's knock-back by its substep, keeping it on screen. */
void teacup_goon_hit_steps(struct object *object)
{
	switch (object->action_step & 0x7Fu)
	{
	case TEACUP_GOON_KNOCKED:
		teacup_goon_knocked(object);
		break;
	case TEACUP_GOON_KNOCKED_FALL:
		teacup_goon_knocked_fall(object);
		break;
	case TEACUP_GOON_KNOCKED_WAIT:
		teacup_goon_knocked_wait();
		break;
	}
	teacup_goon_keep_on_screen(object);
}

/* Gives the enemy its weak colour once its life is under 7. */
void teacup_goon_colour_by_health(struct object *object)
{
	uint8_t healthy = 0;
	const uint8_t *attributes = NULL;

	attributes = teacup_goon_attributes_by_health;
	healthy = object->vitality >= 7u;
	object->attributes = (object->attributes & OBJECT_PRIORITY) | attributes[healthy];
}

/* Knocked back: flies up and away with a sound. */
void teacup_goon_knocked(struct object *object)
{
	object->animation = ANIMATION_RESTART | 4u;
	object->attributes = (object->attributes & ~0xFu) | 9u;
	object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
	object->timer = 0x10u;
	object->x_speed = 0x200;
	if (object->blocked != 0u)
	{
		if (object->x >= 0xE0u)
			object->x_speed = -object->x_speed;
	}
	else if (ram.random_number & 1u)
		object->x_speed = -object->x_speed;
	object->z_speed = 0x200;
	object->action_step++;
	vector_queue_sound(SOUND_HIT);
}

/* Falls back, blinking at the end, and lands with a sound. */
void teacup_goon_knocked_fall(struct object *object)
{
	if (--object->timer > 0x10u)
		teacup_goon_colour_by_health(object);
	else
	{
		object->attributes ^= OBJECT_OWN_COLOUR;
		object->animation_flags |= ANIMATION_DRAW_NOW;
	}
	object->z_speed -= 0x20u;
	if (vector_check_landing(object) == 0u)
	{
		teacup_goon_knocked_wait();
		return;
	}
	vector_queue_sound(SOUND_TEACUP_LANDS);
	object->animation = ANIMATION_RESTART | 3u;
	object->action_step++;
	teacup_goon_colour_by_health(object);
}

/* Does nothing after landing. */
void teacup_goon_knocked_wait(void)
{
}

/* Sets up a fat goon in a teacup, hidden, riding on its arm. */
void teacup_goon_start(struct object *object)
{
	struct object *arm = NULL;

	vector_object_setup(object, teacup_goon_setup);
	arm = OBJECT(object->parent);
	object->teacup_goon.hub = arm->teacup_goon_ride_arm.ride_hub;
	object->shadow_player = 1u;
	object->entrance_pending++;
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_2;
	object->flags = OBJECT_HIDDEN;
	object->enemy_class--;
	object->action++;
	teacup_goon_follow_arm(object);
	object->state++;
}

/* Waits on its arm until the ride starts. */
void teacup_goon_wait_ride(struct object *object)
{
	struct object *arm = NULL;

	if (object->action != 0u)
	{
		object->frame_time = object->teacup_goon.frame_offset;
		object->action = 0u;
	}
	arm = OBJECT(object->parent);
	if (arm->state != TEACUP_GOON_RIDE_ARM_TURN)
		return;
	object->state++;
	teacup_goon_follow_arm(object);
}

/* Shows the rider and follows its arm until the arm's next step. */
void teacup_goon_shown_on_ride(struct object *object)
{
	struct object *arm = NULL;

	if (--object->timer == 0u)
	{
		object->flags = OBJECT_SHOWN;
		object->timer = 1u;
		teacup_goon_follow_arm(object);
	}
	arm = OBJECT(object->parent);
	if (arm->state == TEACUP_GOON_RIDE_ARM_TURN_FOR_TIME)
	{
		object->kind = KIND_FAT_GOON_IN_TEACUP;
		object->animation = ANIMATION_RESTART | 2u;
		object->state++;
	}
}

/* Rides round with its arm until the arm turns for good. */
void teacup_goon_riding(struct object *object)
{
	struct object *arm = NULL;

	if (--object->timer == 0u)
	{
		object->timer = 1u;
		teacup_goon_follow_arm(object);
	}
	arm = OBJECT(object->parent);
	if (arm->state == TEACUP_GOON_RIDE_ARM_TURN_UNTIL_EMPTY)
		object->state++;
}

/* Moves the rider one step round its arm. */
void teacup_goon_follow_arm(struct object *object)
{
	uint8_t angle = 0;
	struct object *arm = NULL;

	arm = OBJECT(object->parent);
	if (object->parameter != 1u)
		angle = object->teacup_goon.angle + 2u;
	else
		angle = object->teacup_goon.angle + 4u;
	object->teacup_goon.angle = angle;
	object->teacup_goon.angle = angle;
	orbit_offset(angle, object->teacup_goon.radius);
	object->x_speed = (uint8_t)(arm->x + ram.orbit_x_offset - object->x) << 8;
	ram.orbit_y_offset = ram.orbit_y_offset >> 1;
	ram.orbit_y_offset = ram.orbit_y_offset >> 1;
	object->y_speed = (uint8_t)(arm->y + ram.orbit_y_offset - object->y) << 8;
}

/* Rides round until its turn comes with the arm at the front, then leaps off towards the players. */
void teacup_goon_leap_off(struct object *object)
{
	struct object *arm = NULL, *hub = NULL;

	teacup_goon_follow_arm(object);
	arm = OBJECT(object->parent);
	if (arm->teacup_goon_ride_arm.riders <= object->teacup_goon.leave_turn)
	{
		hub = OBJECT(object->teacup_goon.hub);
		if (hub->teacup_goon_ride.too_many_out != 0u || arm->teacup_goon_ride_arm.angle < 0xA0u || arm->teacup_goon_ride_arm.angle >= 0xE0u || (object->teacup_goon.angle & 0x7Fu) < 8u)
			return;
		arm->teacup_goon_ride_arm.riders_on--;
		hub->teacup_goon_ride.riders_out++;
		object->x_speed = ram.random_number << 1;
		if (ram.random_number & 1u)
			object->x_speed = -object->x_speed;
		object->y_speed = -0x200;
		object->z_speed = 0x400;
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_IN_AIR | OBJECT_INVULNERABLE;
		object->entrance_pending = 0u;
		object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_1;
		object->state++;
		vector_set_hit_box(object, teacup_goon_leap_off_box);
		object->box_dz = 0x30u;
	}
}

/* Lands from its leap with a sound, is counted off its arm and is in play. */
void teacup_goon_leap_land(struct object *object)
{
	struct object *arm = NULL;

	object->z_speed -= 0x20u;
	if (vector_check_landing(object) == 0u)
		return;
	vector_queue_sound(SOUND_TEACUP_LANDS);
	arm = OBJECT(object->parent);
	arm->teacup_goon_ride_arm.riders--;
	object->animation = ANIMATION_RESTART;
	object->enemy_class = ENEMY_CLASS_NONE;
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	object->box_dz = 0x10u;
	object->timer = 0x40u;
	object->blocked = 0u;
	object->parameter = 0u;
	object->state++;
}

/* Takes its standing hit box. */
void teacup_goon_ready(struct object *object)
{
	vector_set_hit_box(object, teacup_goon_body_box);
	object->state++;
	teacup_goon_ready_wait(object);
}

/* After 64 frames faces the nearest player and starts fighting. */
void teacup_goon_ready_wait(struct object *object)
{
	struct object *target = NULL;

	if (--object->timer != 0u)
	{
		teacup_goon_keep_on_screen(object);
		return;
	}
	object->animation = ANIMATION_RESTART | 1u;
	target = vector_choose_nearest_player(object);
	vector_measure_target(object, target);
	object->state++;
	object->action_step = 0u;
	teacup_goon_keep_on_screen(object);
}

/* Turns the enemy back with a hop when it goes off the screen's sides, and off walls up and down. */
void teacup_goon_keep_on_screen(struct object *object)
{
	uint32_t no_floor = 0;
	uint8_t floor_value = 0, random = 0;
	uint16_t from_left_edge = 0;

	from_left_edge = object->x - 0x40u;
	if (from_left_edge < 0x140u)
		object->blocked = 0u;
	else
	{
		if (object->blocked != 0u)
		{
			vector_floor_ahead_y(object, &floor_value, &no_floor);
			if ((floor_value & 0x80u) != 0u)
				object->y_speed = -object->y_speed;
			return;
		}
		object->x_speed = object->x_speed >> 1;
		object->x_speed = -object->x_speed;
		object->blocked = 1u;
		random = ram.random_number;
		object->y_speed = 0xFF00u | random;
		if ((random & 0x80u) == 0u)
			object->y_speed = -object->y_speed;
		object->z_speed = 0x200;
		object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
		object->state = TEACUP_GOON_HOP_LAND;
		vector_set_hit_box(object, teacup_goon_body_box);
		object->animation = ANIMATION_RESTART | 1u;
	}
	vector_floor_ahead_y(object, &floor_value, &no_floor);
	if ((floor_value & 0x80u) != 0u)
		object->y_speed = -object->y_speed;
}

/* Runs the current step of the teacup goon's fight, keeping track of the nearest player. */
void teacup_goon_fight_steps(struct object *object)
{
	struct object *target = NULL;

	switch (object->action_step & 0x7Fu)
	{
	case TEACUP_GOON_SWITCH_SIDE:
		teacup_goon_switch_side(object);
		break;
	case TEACUP_GOON_APPROACH:
		teacup_goon_approach(object);
		break;
	case TEACUP_GOON_CHARGE:
		teacup_goon_charge(object);
		break;
	case TEACUP_GOON_CHARGE_HIT:
		teacup_goon_charge_hit(object);
		break;
	}
	if ((ram.frame_count & 0xFu) == 0u)
		vector_choose_nearest_player(object);
	target = OBJECT(object->target);
	vector_measure_target(object, target);
	teacup_goon_keep_on_screen(object);
}

/* Switches the side it comes at its target from. */
void teacup_goon_switch_side(struct object *object)
{
	object->teacup_goon.approach_side ^= 0x80u;
	object->action_step++;
}

/* Walks towards its target, first across then up or down, and stops when close. */
void teacup_goon_approach(struct object *object)
{
	uint16_t target_dx = 0;

	target_dx = object->target_dx;
	if (target_dx < 0x40u || (int8_t)(object->target_direction - 0x40u - object->teacup_goon.approach_side) < 0)
	{
		object->y_speed = 0;
		object->x_speed = 0x100;
		if ((object->teacup_goon.approach_side & 0x80u) != 0u)
			object->x_speed = -object->x_speed;
	}
	else
	{
		object->x_speed = 0;
		object->y_speed = 0x100;
		if ((object->target_direction & 0x80u) != 0u)
			object->y_speed = -object->y_speed;
	}
	if (object->target_dy < 3u)
	{
		object->timer = 0x10u;
		object->animation = ANIMATION_RESTART | 2u;
		object->x_speed = 0;
		object->y_speed = 0;
		object->action_step++;
	}
}

/* After a moment, charges at its target. */
void teacup_goon_charge(struct object *object)
{
	if (--object->timer != 0u)
		return;
	object->y_speed = 0;
	object->x_speed = 0x300;
	if (object->blocked != 0u)
	{
		if (object->x >= 0xE0u)
			object->x_speed = -object->x_speed;
		object->action_step++;
		return;
	}
	if (object->target_direction >= 0x40u && object->target_direction < 0xC0u)
		object->x_speed = -object->x_speed;
	face_movement(object);
	object->attributes ^= OBJECT_FACES_LEFT;
	object->action_step++;
}

/* Puts out the charging hit box one frame in eight. */
void teacup_goon_charge_hit(struct object *object)
{
	if ((--object->timer & 7u) != 0u)
	{
		vector_set_hit_box(object, teacup_goon_body_box);
		return;
	}
	vector_set_hit_box(object, teacup_goon_leap_off_box);
}

/* Lands from its hop with a sound. */
void teacup_goon_hop_land(struct object *object)
{
	if (vector_apply_gravity(object) == 0u)
	{
		teacup_goon_keep_on_screen(object);
		return;
	}
	teacup_goon_colour_by_health(object);
	vector_queue_sound(SOUND_TEACUP_LANDS);
	object->timer = 0x40u;
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	object->state++;
	teacup_goon_keep_on_screen(object);
}

/* After 64 frames, gets ready to fight again. */
void teacup_goon_hop_wait(struct object *object)
{
	if (--object->timer == 0u)
	{
		object->timer = 0x10u;
		object->state = TEACUP_GOON_READY_WAIT;
	}
	teacup_goon_keep_on_screen(object);
}
