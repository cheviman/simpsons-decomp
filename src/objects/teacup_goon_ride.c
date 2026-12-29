/**
 *    Name:        objects/teacup_goon_ride.c
 *    Description: Krustyland's ride: its hub, its arms, the kind 88 enemies riding it
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Sets up the ride's hub, unseen. */
uint16_t teacup_goon_ride_start(struct object *object)
{
	uint16_t setup = 0;
	uint8_t old_value = 0, attributes = 0, state = 0;
	uint16_t old_x = 0, new_x = 0;

	setup = teacup_goon_ride_setup_ADDRESS;
	vector_object_setup(object, setup);
	object->flags = 4u;
	old_value = io_read8(0x1881u);
	io_write8(0x1881u, 0u);
	attributes = object->attributes;
	object->attributes = (attributes & 0xCFu) | 0x20u;
	old_x = object->x;
	new_x = old_x + 0x40u;
	object->x = new_x;
	state = object->state;
	object->state = state + 1u;
	return setup;
}

/* Holds the scroll until fewer than 2 enemies are left, then puts in its three arms a third of a turn
   apart. */
uint16_t teacup_goon_ride_put_in_arms(struct object *object, uint16_t states)
{
	uint32_t child_placed = 0;
	uint8_t angle = 0;
	uint16_t child_object = 0;
	struct object *arm = NULL;
	uint8_t enemies = 0, state = 0, arms = 0, arms_to_put = 0;

	ram.camera_x_held--;
	enemies = io_read8(enemies_present);
	if (enemies >= 2u)
		return states;
	state = object->state;
	object->state = state + 1u;
	object->teacup_goon_ride.arms = 0u;
	ram.ride_parts_left = 3u;
	ram.ride_part_angle = 0x40u;
	do
	{
		leftover_y = teacup_goon_ride_put_in_arms_child_ADDRESS;
		child_object = teacup_goon_ride_put_in_arms_child_ADDRESS;
		spawn_list_2_child(object, child_object, &arm, &child_placed);
		if (child_placed == 0u)
			break;
		arm->teacup_goon_ride_arm.ride_hub = ADDRESS(object);
		arms = object->teacup_goon_ride.arms;
		object->teacup_goon_ride.arms = arms + 1u;
		arm->teacup_goon_ride_arm.radius = 0x80u;
		angle = ram.ride_part_angle;
		arm->teacup_goon_ride_arm.angle = angle;
		ram.ride_part_angle = angle + 0x55u;
		arm->teacup_goon_ride_arm.frame_offset = (((uint32_t)ram.ride_parts_left << 1) << 1) << 1;
		arms_to_put = ram.ride_parts_left;
		ram.ride_parts_left = arms_to_put - 1u;
	} while (arms_to_put != 1u);
	return ADDRESS(arm);
}

/* Waits until 1884 is set. */
void teacup_goon_ride_wait_signal(struct object *object)
{
	uint8_t stop_signal = 0, state = 0;

	stop_signal = io_read8(police_car_stop_signal);
	if (stop_signal != 0u)
	{
		object->timer = 0x40u;
		state = object->state;
		object->state = state + 1u;
	}
}

/* Waits 64 frames. */
void teacup_goon_ride_wait(struct object *object)
{
	uint8_t timer = 0, state = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		state = object->state;
		object->state = state + 1u;
	}
}

/* Waits until fewer than 2 enemies are left. */
void teacup_goon_ride_wait_enemies(struct object *object)
{
	uint8_t enemies = 0, state = 0;

	enemies = io_read8(enemies_present);
	if (enemies < 2u)
	{
		state = object->state;
		object->state = state + 1u;
	}
}

/* Once its arms and riders are gone, goes away, putting in a last goon. */
uint16_t teacup_goon_ride_end(struct object *object, uint16_t states)
{
	uint32_t slot_found = 0;
	uint16_t ignored16 = 0, ignored16_2 = 0;
	struct object *u = NULL;
	uint8_t arms = 0, riders_out = 0;

	arms = object->teacup_goon_ride.arms;
	if (arms == 0u)
	{
		riders_out = object->teacup_goon_ride.riders_out;
		if (riders_out == 0u)
		{
			object->flags = 0u;
			leftover_y = teacup_goon_ride_end_child_ADDRESS;
			vector_spawn_child(object, &ignored16, &u, &ignored16_2, &slot_found);
			return ADDRESS(u);
		}
	}
	return states;
}

/* Sets up an arm of the ride, unseen, at its place round the hub. */
struct object *teacup_goon_ride_arm_start(struct object *object)
{
	uint16_t setup = 0;
	struct object *hub = NULL;
	uint8_t attributes = 0, action = 0, state = 0;

	setup = teacup_goon_ride_setup_ADDRESS;
	vector_object_setup(object, setup);
	object->flags = 4u;
	attributes = object->attributes;
	object->attributes = (attributes & 0xCFu) | 0x10u;
	object->timer = 1u;
	hub = teacup_goon_ride_arm_orbit(object);
	action = object->action;
	object->action = action + 1u;
	state = object->state;
	object->state = state + 1u;
	return hub;
}

/* Puts in the arm's two kind 88 riders, half a turn apart, counting them in field 3A. */
void teacup_goon_ride_arm_put_in_riders(struct object *object)
{
	uint32_t slot_found = 0;
	uint8_t angle = 0, riders_left = 0;
	uint16_t ignored16 = 0, ignored16_2 = 0;
	struct object *rider = NULL;
	uint8_t riders = 0, riders_on = 0, frame_offset = 0, riders_to_put = 0;

	object->teacup_goon_ride_arm.riders = 0u;
	object->teacup_goon_ride_arm.riders_on = 0u;
	ram.ride_parts_left = 2u;
	ram.ride_part_angle = 0x40u;
	do
	{
		leftover_y = teacup_goon_ride_arm_put_in_riders_child_ADDRESS;
		vector_spawn_child(object, &ignored16, &rider, &ignored16_2, &slot_found);
		if (slot_found == 0u)
			break;
		riders = object->teacup_goon_ride_arm.riders;
		object->teacup_goon_ride_arm.riders = riders + 1u;
		riders_on = object->teacup_goon_ride_arm.riders_on;
		object->teacup_goon_ride_arm.riders_on = riders_on + 1u;
		rider->teacup_goon.radius = 0x40u;
		angle = ram.ride_part_angle;
		rider->teacup_goon.angle = angle;
		ram.ride_part_angle = angle - 0x80u;
		riders_left = ram.ride_parts_left;
		rider->teacup_goon.leave_turn = riders_left;
		frame_offset = object->teacup_goon_ride_arm.frame_offset;
		rider->teacup_goon.frame_offset = riders_left + frame_offset;
		rider->timer = 1u;
		riders_to_put = ram.ride_parts_left;
		ram.ride_parts_left = riders_to_put - 1u;
	} while (riders_to_put != 1u);
}

/* Puts in its riders, then waits until the hub starts the ride. */
struct object *teacup_goon_ride_arm_wait_start(struct object *object)
{
	struct object *hub = NULL;
	uint8_t action = 0, state = 0, state_2 = 0;
	struct object *ride_hub = NULL;

	action = object->action;
	if (action != 0u)
	{
		object->action = 0u;
		teacup_goon_ride_arm_put_in_riders(object);
	}
	ride_hub = OBJECT(object->teacup_goon_ride_arm.ride_hub);
	hub = ride_hub;
	state = hub->state;
	if (state == 2u)
	{
		object->timer = 1u;
		state_2 = object->state;
		object->state = state_2 + 1u;
	}
	return hub;
}

/* Turns round the hub until the hub's next step. */
struct object *teacup_goon_ride_arm_turn(struct object *object)
{
	struct object *hub = NULL;
	uint8_t timer = 0, state = 0, state_2 = 0;
	struct object *ride_hub = NULL;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->timer = 1u;
		teacup_goon_ride_arm_orbit(object);
	}
	ride_hub = OBJECT(object->teacup_goon_ride_arm.ride_hub);
	hub = ride_hub;
	state = hub->state;
	if (state == 3u)
	{
		object->timer = 1u;
		object->teacup_goon_ride_arm.turn_time = 0x40u;
		state_2 = object->state;
		object->state = state_2 + 1u;
	}
	return hub;
}

/* Turns round the hub for 64 frames more. */
struct object *teacup_goon_ride_arm_turn_for_time(struct object *object, struct object *states)
{
	uint8_t timer = 0, turn_time = 0, state = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
		return states;
	object->timer = 1u;
	states = teacup_goon_ride_arm_orbit(object);
	turn_time = object->teacup_goon_ride_arm.turn_time;
	object->teacup_goon_ride_arm.turn_time = turn_time - 1u;
	if (turn_time == 1u)
	{
		state = object->state;
		object->state = state + 1u;
	}
	return states;
}

/* Turns until both its riders are gone, then goes away, counted off the hub's arms. */
struct object *teacup_goon_ride_arm_turn_until_empty(struct object *object, struct object *hub)
{
	uint8_t timer = 0, riders = 0, arms = 0;
	struct object *ride_hub = NULL;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->timer = 1u;
		hub = teacup_goon_ride_arm_orbit(object);
	}
	riders = object->teacup_goon_ride_arm.riders;
	if (riders == 0u)
	{
		ride_hub = OBJECT(object->teacup_goon_ride_arm.ride_hub);
		hub = ride_hub;
		arms = hub->teacup_goon_ride.arms;
		hub->teacup_goon_ride.arms = arms - 1u;
		object->flags = 0u;
	}
	return hub;
}

/* Moves the arm one step round the hub (its angle in field 3E, its radius in 3F). */
struct object *teacup_goon_ride_arm_orbit(struct object *object)
{
	uint16_t angle_and_radius = 0;
	struct object *hub = NULL;
	uint16_t old_angle_and_radius = 0, hub_x = 0, own_x = 0, hub_y = 0, own_y = 0;
	struct object *ride_hub = NULL;

	ride_hub = OBJECT(object->teacup_goon_ride_arm.ride_hub);
	hub = ride_hub;
	old_angle_and_radius = (((uint32_t)object->teacup_goon_ride_arm.angle << 8u) | object->teacup_goon_ride_arm.radius);
	angle_and_radius = (old_angle_and_radius & 0xFFu) | ((uint32_t)(uint8_t)((old_angle_and_radius >> 8) - 1u) << 8);
	object->teacup_goon_ride_arm.angle = angle_and_radius >> 8;
	orbit_offset(angle_and_radius);
	hub_x = hub->x;
	own_x = object->x;
	object->x_speed = (uint32_t)(uint8_t)(hub_x + ram.orbit_x_offset - own_x) << 8;
	ram.orbit_y_offset = (int16_t)ram.orbit_y_offset >> 1;
	hub_y = hub->y;
	own_y = object->y;
	object->y_speed = (uint32_t)(uint8_t)(hub_y + ram.orbit_y_offset - own_y) << 8;
	return hub;
}

/* Sends the piece flying up and away at a random speed, with one of two looks. */
uint16_t teacup_goon_piece_start(struct object *object)
{
	uint8_t random = 0;
	uint16_t setup = 0;
	struct object *rider = NULL;
	uint8_t attributes = 0, second_look = 0, state = 0;
	uint16_t screen_x = 0, x_speed = 0;
	struct object *parent = NULL;

	setup = teacup_goon_piece_setup_ADDRESS;
	vector_object_setup(object, setup);
	parent = OBJECT(object->parent);
	rider = parent;
	attributes = rider->attributes;
	object->attributes = attributes & 0x30u;
	object->flags = 0x88u;
	object->z_speed = 0x400;
	random = ram.random_number;
	object->x_speed = 0x100u | random;
	if (random & 1u)
	{
		second_look = object->teacup_goon_piece.second_look;
		object->teacup_goon_piece.second_look = second_look + 1u;
		object->animation = 0xB9u;
	}
	screen_x = object->x;
	if (screen_x >= 0xE0u)
	{
		x_speed = object->x_speed;
		object->x_speed = 0u - x_speed;
	}
	state = object->state;
	object->state = state + 1u;
	face_movement(object);
	return ADDRESS(rider);
}

/* Falls and lands, lying with its landed look. */
void teacup_goon_piece_fall(struct object *object)
{
	uint32_t landed = 0;
	uint8_t second_look = 0, state = 0;
	uint16_t z_speed = 0, new_z_speed = 0;

	z_speed = object->z_speed;
	new_z_speed = z_speed - 0x18u;
	object->z_speed = new_z_speed;
	landed = vector_check_landing(object);
	if (landed == 0u)
		return;
	second_look = object->teacup_goon_piece.second_look;
	if (second_look == 0u)
		object->animation = 0xBBu;
	else
		object->animation = 0xBAu;
	object->x_speed = 0;
	object->timer = 0x20u;
	state = object->state;
	object->state = state + 1u;
}

/* Blinks for 32 frames and goes away. */
void teacup_goon_piece_blink(struct object *object)
{
	uint8_t timer = 0;

	object->flags = (object->flags ^ 0x80u) | 4u;
	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
		object->flags = 0u;
}

/* Beaten: goes away with sound 6C00, counted off the hub, shedding its piece. */
void teacup_goon_beaten(struct object *object)
{
	struct object *ignored_object = NULL;
	uint32_t carry = 0;
	uint16_t command = 0, ignored16 = 0, piece_record = 0;
	struct object *hub = NULL;
	uint8_t riders_out = 0, riders_out_2 = 0, points = 0;
	struct object *hub_2 = NULL;

	command = 0x6C00u;
	vector_queue_sound(command);
	hub_2 = OBJECT(object->teacup_goon.hub);
	hub = hub_2;
	riders_out = hub->teacup_goon_ride.riders_out;
	hub->teacup_goon_ride.riders_out = riders_out - 1u;
	riders_out_2 = hub->teacup_goon_ride.riders_out;
	if ((int8_t)riders_out_2 < 0)
		hub->teacup_goon_ride.riders_out = 0u;
	object->flags = 0u;
	points = object->points;
	object->points = points | 0x80u;
	piece_record = teacup_goon_beaten_child_ADDRESS;
	spawn_list_2_child(object, piece_record, &ignored_object, &carry);
	spawn_kind_90_effect(object);
}

/* Runs the enemy's knock-back by its substep, keeping it on screen. */
void teacup_goon_hit_steps(struct object *object)
{
	uint8_t action_step = 0;

	action_step = object->action_step;
	switch ((int8_t)(uint8_t)((uint32_t)action_step << 1))
	{
	case 0:
		teacup_goon_knocked(object);
		break;
	case 2:
		teacup_goon_knocked_fall(object);
		break;
	case 4:
		teacup_goon_knocked_wait();
		break;
	}
	teacup_goon_keep_on_screen(object);
}

/* Gives the enemy its weak colour once its life is under 7. */
void teacup_goon_colour_by_health(struct object *object)
{
	uint8_t healthy = 0;
	uint16_t attributes = 0;
	uint8_t vitality = 0, attributes_2 = 0;

	attributes = teacup_goon_attributes_by_health_ADDRESS;
	vitality = object->vitality;
	if (vitality >= 7u)
		healthy = 1u;
	else
		healthy = 0u;
	attributes_2 = object->attributes;
	object->attributes = (attributes_2 & 0x30u) | TEACUP_GOON_ATTRIBUTES(attributes + healthy);
}

/* Knocked back: flies up and away with sound 6300. */
void teacup_goon_knocked(struct object *object)
{
	uint16_t command = 0;
	uint8_t attributes = 0, blocked = 0, action_step = 0;
	uint16_t screen_x = 0, x_speed = 0, x_speed_2 = 0;

	object->animation = 0x84u;
	attributes = object->attributes;
	object->attributes = (attributes & ~0xFu) | 9u;
	object->flags = 0x88u;
	object->timer = 0x10u;
	object->x_speed = 0x200;
	blocked = object->blocked;
	if (blocked != 0u)
	{
		screen_x = object->x;
		if (screen_x >= 0xE0u)
		{
			x_speed = object->x_speed;
			object->x_speed = 0u - x_speed;
		}
	}
	else if (ram.random_number & 1u)
	{
		x_speed_2 = object->x_speed;
		object->x_speed = 0u - x_speed_2;
	}
	object->z_speed = 0x200;
	action_step = object->action_step;
	object->action_step = action_step + 1u;
	command = 0x6300u;
	vector_queue_sound(command);
}

/* Falls back (blinking at the end) and lands with sound 6B00. */
void teacup_goon_knocked_fall(struct object *object)
{
	uint32_t landed = 0;
	uint16_t command = 0;
	uint8_t timer = 0, timer_2 = 0, attributes = 0, animation_flags = 0, action_step = 0;
	uint16_t z_speed = 0, new_z_speed = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	timer_2 = object->timer;
	if (timer_2 > 0x10u)
		teacup_goon_colour_by_health(object);
	else
	{
		attributes = object->attributes;
		object->attributes = attributes ^ 0x80u;
		animation_flags = object->animation_flags;
		object->animation_flags = animation_flags | 0x80u;
	}
	z_speed = object->z_speed;
	new_z_speed = z_speed - 0x20u;
	object->z_speed = new_z_speed;
	landed = vector_check_landing(object);
	if (landed == 0u)
	{
		teacup_goon_knocked_wait();
		return;
	}
	command = 0x6B00u;
	vector_queue_sound(command);
	object->animation = 0x83u;
	action_step = object->action_step;
	object->action_step = action_step + 1u;
	teacup_goon_colour_by_health(object);
}

/* Does nothing after landing. */
void teacup_goon_knocked_wait(void)
{
}

/* Sets up a kind 88 rider, hidden, on its arm. */
void teacup_goon_start(struct object *object)
{
	uint16_t setup = 0;
	struct object *arm = NULL;
	uint8_t entrance_pending = 0, attributes = 0, enemy_class = 0, action = 0, state = 0;
	struct object *parent = NULL, *ride_hub = NULL;

	setup = teacup_goon_setup_ADDRESS;
	vector_object_setup(object, setup);
	parent = OBJECT(object->parent);
	arm = parent;
	ride_hub = OBJECT(arm->teacup_goon_ride_arm.ride_hub);
	object->teacup_goon.hub = ADDRESS(ride_hub);
	object->shadow_player = 1u;
	entrance_pending = object->entrance_pending;
	object->entrance_pending = entrance_pending + 1u;
	attributes = object->attributes;
	object->attributes = (attributes & 0xCFu) | 0x20u;
	object->flags = 4u;
	enemy_class = object->enemy_class;
	object->enemy_class = enemy_class - 1u;
	action = object->action;
	object->action = action + 1u;
	teacup_goon_follow_arm(object);
	state = object->state;
	object->state = state + 1u;
}

/* Waits on its arm until the ride starts. */
void teacup_goon_wait_ride(struct object *object)
{
	struct object *arm = NULL;
	uint8_t action = 0, frame_offset = 0, state = 0, state_2 = 0;
	struct object *parent = NULL;

	action = object->action;
	if (action != 0u)
	{
		frame_offset = object->teacup_goon.frame_offset;
		object->frame_time = frame_offset;
		object->action = 0u;
	}
	parent = OBJECT(object->parent);
	arm = parent;
	state = arm->state;
	if (state != 2u)
		return;
	state_2 = object->state;
	object->state = state_2 + 1u;
	teacup_goon_follow_arm(object);
}

/* Shows the rider and follows its arm until the arm's next step. */
void teacup_goon_shown_on_ride(struct object *object)
{
	struct object *arm = NULL;
	uint8_t timer = 0, state = 0, state_2 = 0;
	struct object *parent = NULL;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->flags = 0x80u;
		object->timer = 1u;
		teacup_goon_follow_arm(object);
	}
	parent = OBJECT(object->parent);
	arm = parent;
	state = arm->state;
	if (state == 3u)
	{
		object->kind = 0x88u;
		object->animation = 0x82u;
		state_2 = object->state;
		object->state = state_2 + 1u;
	}
}

/* Rides round with its arm until the arm turns for good. */
void teacup_goon_riding(struct object *object)
{
	struct object *arm = NULL;
	uint8_t timer = 0, state = 0, state_2 = 0;
	struct object *parent = NULL;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->timer = 1u;
		teacup_goon_follow_arm(object);
	}
	parent = OBJECT(object->parent);
	arm = parent;
	state = arm->state;
	if (state == 4u)
	{
		state_2 = object->state;
		object->state = state_2 + 1u;
	}
}

/* Moves the rider one step round its arm. */
void teacup_goon_follow_arm(struct object *object)
{
	uint8_t angle = 0;
	uint16_t angle_and_radius = 0;
	struct object *arm = NULL;
	uint8_t parameter = 0, angle_2 = 0, angle_3 = 0, radius = 0;
	uint16_t arm_x = 0, own_x = 0, arm_y = 0, own_y = 0;
	struct object *parent = NULL;

	parent = OBJECT(object->parent);
	arm = parent;
	parameter = object->parameter;
	if (parameter != 1u)
	{
		angle_2 = object->teacup_goon.angle;
		angle = angle_2 + 2u;
	}
	else
	{
		angle_3 = object->teacup_goon.angle;
		angle = angle_3 + 4u;
	}
	object->teacup_goon.angle = angle;
	radius = object->teacup_goon.radius;
	object->teacup_goon.angle = angle;
	angle_and_radius = ((uint32_t)angle << 8) | radius;
	orbit_offset(angle_and_radius);
	arm_x = arm->x;
	own_x = object->x;
	angle = (uint8_t)((((uint32_t)angle << 8) | (uint8_t)((((uint32_t)angle << 8) | (uint8_t)arm_x) + ram.orbit_x_offset)) - own_x);
	object->x_speed = (uint32_t)angle << 8;
	ram.orbit_y_offset = (int16_t)ram.orbit_y_offset >> 1;
	ram.orbit_y_offset = (int16_t)ram.orbit_y_offset >> 1;
	arm_y = arm->y;
	own_y = object->y;
	object->y_speed = (uint32_t)(uint8_t)((((uint32_t)angle << 8) | (uint8_t)((((uint32_t)angle << 8) | (uint8_t)arm_y) + ram.orbit_y_offset)) - own_y) << 8;
}

/* Rides round until its turn comes with the arm at the front, then leaps off towards the players. */
void teacup_goon_leap_off(struct object *object)
{
	struct object *arm = NULL, *hub = NULL;
	uint8_t riders = 0, leave_turn = 0, too_many_out = 0, angle = 0, angle_2 = 0, riders_on = 0, riders_out = 0, attributes = 0, state = 0;
	uint16_t random_x_speed = 0, x_speed = 0;
	struct object *parent = NULL, *hub_2 = NULL;

	teacup_goon_follow_arm(object);
	parent = OBJECT(object->parent);
	arm = parent;
	riders = arm->teacup_goon_ride_arm.riders;
	leave_turn = object->teacup_goon.leave_turn;
	if (riders <= leave_turn)
	{
		hub_2 = OBJECT(object->teacup_goon.hub);
		hub = hub_2;
		leftover_y = ADDRESS(hub);
		too_many_out = hub->teacup_goon_ride.too_many_out;
		if (too_many_out == 0u)
		{
			angle = arm->teacup_goon_ride_arm.angle;
			if ((uint8_t)(angle + 0x60u) < 0x40u)
			{
				angle_2 = object->teacup_goon.angle;
				if ((angle_2 & 0x7Fu) < 8u)
					return;
				riders_on = arm->teacup_goon_ride_arm.riders_on;
				arm->teacup_goon_ride_arm.riders_on = riders_on - 1u;
				riders_out = hub->teacup_goon_ride.riders_out;
				hub->teacup_goon_ride.riders_out = riders_out + 1u;
				random_x_speed = (uint32_t)ram.random_number << 1;
				object->x_speed = random_x_speed;
				if (ram.random_number & 1u)
				{
					x_speed = object->x_speed;
					object->x_speed = 0u - x_speed;
				}
				object->y_speed = -0x200;
				object->z_speed = 0x400;
				object->flags = 0xCCu;
				object->entrance_pending = 0u;
				attributes = object->attributes;
				object->attributes = (attributes & 0xCFu) | 0x10u;
				state = object->state;
				object->state = state + 1u;
				leftover_y = teacup_goon_leap_off_box_ADDRESS;
				vector_set_hit_box(object);
				object->box_dz = 0x30u;
			}
		}
	}
}

/* Lands with sound 6B00, counted off its arm, and is in play. */
void teacup_goon_leap_land(struct object *object)
{
	uint32_t landed = 0;
	uint16_t command = 0;
	struct object *arm = NULL;
	uint8_t riders = 0, state = 0;
	uint16_t z_speed = 0, new_z_speed = 0;
	struct object *parent = NULL;

	z_speed = object->z_speed;
	new_z_speed = z_speed - 0x20u;
	object->z_speed = new_z_speed;
	landed = vector_check_landing(object);
	if (landed == 0u)
		return;
	command = 0x6B00u;
	vector_queue_sound(command);
	parent = OBJECT(object->parent);
	arm = parent;
	riders = arm->teacup_goon_ride_arm.riders;
	arm->teacup_goon_ride_arm.riders = riders - 1u;
	object->animation = 0x80u;
	object->enemy_class = 0;
	object->flags = 0xC0u;
	object->box_dz = 0x10u;
	object->timer = 0x40u;
	object->blocked = 0u;
	object->parameter = 0u;
	state = object->state;
	object->state = state + 1u;
}

/* Takes its standing hit box. */
void teacup_goon_ready(struct object *object)
{
	uint8_t state = 0;

	leftover_y = teacup_goon_body_box_ADDRESS;
	vector_set_hit_box(object);
	state = object->state;
	object->state = state + 1u;
	teacup_goon_ready_wait(object);
}

/* After 64 frames faces the nearest player and starts fighting. */
void teacup_goon_ready_wait(struct object *object)
{
	struct object *target = NULL;
	uint8_t timer = 0, state = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
	{
		teacup_goon_keep_on_screen(object);
		return;
	}
	object->animation = 0x81u;
	target = vector_choose_nearest_player(object);
	vector_measure_target(object, target);
	state = object->state;
	object->state = state + 1u;
	object->action_step = 0u;
	teacup_goon_keep_on_screen(object);
}

/* Turns the enemy back with a hop when it goes off the screen's sides, and off walls up and down. */
void teacup_goon_keep_on_screen(struct object *object)
{
	uint32_t negative = 0;
	uint8_t floor_value = 0, random = 0;
	uint16_t floor_cell = 0;
	uint8_t blocked = 0;
	uint16_t screen_x = 0, from_left_edge = 0, y_speed = 0, x_speed = 0, x_speed_2 = 0, y_speed_2 = 0;

	screen_x = object->x;
	from_left_edge = screen_x - 0x40u;
	if (from_left_edge < 0x140u)
		object->blocked = 0u;
	else
	{
		blocked = object->blocked;
		if (blocked != 0u)
		{
			vector_floor_ahead_y(object, &floor_cell, &negative);
			floor_value = (uint8_t)(floor_cell >> 8);
			if ((int8_t)floor_value < 0)
			{
				y_speed = object->y_speed;
				object->y_speed = 0u - y_speed;
			}
			return;
		}
		x_speed = object->x_speed;
		object->x_speed = (int16_t)x_speed >> 1;
		x_speed_2 = object->x_speed;
		object->x_speed = 0u - x_speed_2;
		object->blocked = 1u;
		random = ram.random_number;
		object->y_speed = 0xFF00u | random;
		if ((int8_t)random >= 0)
		{
			y_speed_2 = object->y_speed;
			object->y_speed = 0u - y_speed_2;
		}
		object->z_speed = 0x200;
		object->flags = 0x88u;
		object->state = 9u;
		leftover_y = teacup_goon_body_box_ADDRESS;
		vector_set_hit_box(object);
		object->animation = 0x81u;
	}
	vector_floor_ahead_y(object, &floor_cell, &negative);
	floor_value = (uint8_t)(floor_cell >> 8);
	if ((int8_t)floor_value < 0)
	{
		y_speed = object->y_speed;
		object->y_speed = 0u - y_speed;
	}
}

/* Runs the kind 88 enemy's fight by its substep, keeping track of the nearest player. */
uint32_t teacup_goon_fight_steps(struct object *object, uint32_t left_caller)
{
	uint16_t ignored16 = 0;
	struct object *target = NULL;
	uint8_t action_step = 0;
	struct object *target_2 = NULL;

	action_step = object->action_step;
	switch ((int8_t)(uint8_t)((uint32_t)action_step << 1))
	{
	case 0:
		teacup_goon_switch_side(object);
		break;
	case 2:
		teacup_goon_approach(object);
		break;
	case 4:
		teacup_goon_charge(object);
		break;
	case 6:
		teacup_goon_charge_hit(object);
		break;
	case 8:
		vector_goon_start(object);
		break;
	case 12:
	case 24:
	case 86:
		vector_enemy_think(object, &ignored16, &left_caller);
		break;
	case 14:
	case 26:
	case 88:
		vector_enemy_act(object, &ignored16, &left_caller);
		break;
	case 16:
	case 28:
	case 90:
		enemy_hurt(object);
		break;
	case 18:
	case 30:
	case 92:
		vector_enemy_climb(object, &ignored16, &left_caller);
		break;
	case 20:
		one_eared_rabbit_start(object);
		break;
	case 22:
		one_eared_rabbit_entrance_steps(object);
		break;
	}
	if ((ram.frame_count & 0xFu) == 0u)
		vector_choose_nearest_player(object);
	target_2 = OBJECT(object->target);
	target = target_2;
	vector_measure_target(object, target);
	teacup_goon_keep_on_screen(object);
	return left_caller;
}

/* Switches the side it comes at its target from. */
void teacup_goon_switch_side(struct object *object)
{
	uint8_t approach_side = 0, action_step = 0;

	approach_side = object->teacup_goon.approach_side;
	object->teacup_goon.approach_side = approach_side ^ 0x80u;
	action_step = object->action_step;
	object->action_step = action_step + 1u;
}

/* Walks towards its target, first across then up or down, and stops when close. */
void teacup_goon_approach(struct object *object)
{
	uint8_t approach_side = 0, target_direction = 0, approach_side_2 = 0, action_step = 0, target_direction_2 = 0;
	uint16_t target_dx = 0, x_speed = 0, target_dy = 0, y_speed = 0;

	target_dx = object->target_dx;
	if (target_dx < 0x40u)
	{
		object->y_speed = 0;
		object->x_speed = 0x100;
		approach_side = object->teacup_goon.approach_side;
		if ((int8_t)approach_side < 0)
		{
			x_speed = object->x_speed;
			object->x_speed = 0u - x_speed;
		}
	}
	else
	{
		target_direction = object->target_direction;
		approach_side_2 = object->teacup_goon.approach_side;
		if ((int8_t)(target_direction - 0x40u - approach_side_2) < 0)
		{
			object->y_speed = 0;
			object->x_speed = 0x100;
			approach_side = object->teacup_goon.approach_side;
			if ((int8_t)approach_side < 0)
			{
				x_speed = object->x_speed;
				object->x_speed = 0u - x_speed;
			}
			target_dy = object->target_dy;
			if (target_dy < 3u)
			{
				object->timer = 0x10u;
				object->animation = 0x82u;
				object->x_speed = 0;
				object->y_speed = 0;
				action_step = object->action_step;
				object->action_step = action_step + 1u;
			}
			return;
		}
		object->x_speed = 0;
		object->y_speed = 0x100;
		target_direction_2 = object->target_direction;
		if ((int8_t)target_direction_2 < 0)
		{
			y_speed = object->y_speed;
			object->y_speed = 0u - y_speed;
		}
	}
	target_dy = object->target_dy;
	if (target_dy < 3u)
	{
		object->timer = 0x10u;
		object->animation = 0x82u;
		object->x_speed = 0;
		object->y_speed = 0;
		action_step = object->action_step;
		object->action_step = action_step + 1u;
	}
}

/* After a moment, charges at its target. */
void teacup_goon_charge(struct object *object)
{
	uint8_t timer = 0, blocked = 0, action_step = 0, target_direction = 0, attributes = 0, action_step_2 = 0;
	uint16_t screen_x = 0, x_speed = 0, x_speed_2 = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
		return;
	object->y_speed = 0;
	object->x_speed = 0x300;
	blocked = object->blocked;
	if (blocked != 0u)
	{
		screen_x = object->x;
		if (screen_x >= 0xE0u)
		{
			x_speed = object->x_speed;
			object->x_speed = 0u - x_speed;
		}
		action_step = object->action_step;
		object->action_step = action_step + 1u;
		return;
	}
	target_direction = object->target_direction;
	if ((int8_t)(target_direction - 0x40u) >= 0)
	{
		x_speed_2 = object->x_speed;
		object->x_speed = 0u - x_speed_2;
	}
	face_movement(object);
	attributes = object->attributes;
	object->attributes = attributes ^ 0x40u;
	action_step_2 = object->action_step;
	object->action_step = action_step_2 + 1u;
}

/* Puts out the charging hit box one frame in eight. */
void teacup_goon_charge_hit(struct object *object)
{
	uint8_t timer = 0, timer_2 = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	timer_2 = object->timer;
	if ((timer_2 & 7u) != 0u)
	{
		leftover_y = teacup_goon_body_box_ADDRESS;
		vector_set_hit_box(object);
		return;
	}
	leftover_y = teacup_goon_leap_off_box_ADDRESS;
	vector_set_hit_box(object);
}

/* Lands from its hop with sound 6B00. */
void teacup_goon_hop_land(struct object *object)
{
	uint32_t landed = 0;
	uint16_t command = 0, ignored16 = 0;
	uint8_t state = 0;

	vector_apply_gravity(object, &ignored16, &landed);
	if (landed == 0u)
	{
		teacup_goon_keep_on_screen(object);
		return;
	}
	teacup_goon_colour_by_health(object);
	command = 0x6B00u;
	vector_queue_sound(command);
	object->timer = 0x40u;
	object->flags = 0xC0u;
	state = object->state;
	object->state = state + 1u;
	teacup_goon_keep_on_screen(object);
}

/* After 64 frames, gets ready to fight again. */
void teacup_goon_hop_wait(struct object *object)
{
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->timer = 0x10u;
		object->state = 7u;
	}
	teacup_goon_keep_on_screen(object);
}
