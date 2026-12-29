/**
 *    Name:        enemies/gorilla.c
 *    Description: stage 5's gorilla (type 31) and its actions 26, 2C, 35
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Sets the gorilla up with its behaviour gorilla_behaviour, turned to its player: state 0 joins the
   fight at once, the others come in first, out of the enemy count. */
void gorilla_setup(struct object *object)
{
	uint16_t setup = 0;
	struct object *nearest_player = NULL;
	uint8_t parameter = 0, state = 0;

	setup = gorilla_object_setup_ADDRESS;
	vector_object_setup(object, setup);
	nearest_player = vector_choose_nearest_player(object);
	vector_measure_target(object, nearest_player);
	object->gorilla.vanishes = 1u;
	object->behaviour = 0x7B8Eu;
	object->retarget_time = 0x10u;
	parameter = object->parameter;
	if (parameter == 0u)
	{
		object->parameter = 0u;
		object->state = 2u;
		return;
	}
	object->enemy_class = -1;
	state = object->state;
	object->state = state + 1u;
}

/* The gorilla's way in, by field 29: the steps its entrance (gorilla_entrances) starts it at. */
void gorilla_come_in(struct object *object)
{
	uint8_t action_step = 0;

	action_step = object->action_step;
	switch ((int8_t)(uint8_t)((uint32_t)action_step << 1))
	{
	case 0:
		gorilla_entrance_setup(object);
		return;
	case 2:
		gorilla_wait_for_place(object);
		return;
	case 4:
		gorilla_step_forward(object);
		return;
	case 6:
	case 14:
	case 22:
		gorilla_reach_floor(object);
		return;
	case 8:
		gorilla_walk_right_in(object);
		return;
	case 10:
	case 18:
		gorilla_stop(object);
		return;
	case 12:
	case 20:
		gorilla_turn_to_front(object);
		return;
	case 16:
		gorilla_walk_left_in(object);
		return;
	}
}

/* Takes the gorilla's flags, the x it comes to, the step it starts at (hidden with bit 7) and its
   animation from gorilla_entrances. */
void gorilla_entrance_setup(struct object *object)
{
	uint8_t action_step = 0;
	uint16_t entrance = 0;
	uint8_t parameter = 0, step = 0, animation = 0;
	uint16_t flags = 0, scaled_entrance_x = 0;

	object->flags = 0x80u;
	object->entrance_pending = 0x80u;
	parameter = object->parameter;
	entrance = gorilla_entrances_ADDRESS + (int8_t)(((uint32_t)parameter << 1) << 1);
	flags = (((uint32_t)GORILLA_ENTRANCE(entrance)->flags << 8u) | GORILLA_ENTRANCE(entrance)->x);
	object->attributes = flags >> 8;
	scaled_entrance_x = (uint32_t)(uint8_t)flags << 4;
	object->gorilla.entrance_x = scaled_entrance_x;
	step = GORILLA_ENTRANCE(entrance)->step;
	action_step = step;
	if ((int8_t)step < 0)
	{
		action_step &= 0x7Fu;
		object->flags = 4u;
	}
	object->action_step = action_step;
	animation = GORILLA_ENTRANCE(entrance)->animation;
	object->animation = animation;
}

/* Waits for the scroll to bring the gorilla to its x, then plays animation 93 for 16 frames. */
void gorilla_wait_for_place(struct object *object)
{
	uint8_t action_step = 0;
	uint16_t gorilla_x = 0, entrance_x = 0;

	gorilla_x = object->x;
	entrance_x = object->gorilla.entrance_x;
	if (gorilla_x < entrance_x)
	{
		object->animation = 0x93u;
		object->timer = 0x10u;
		action_step = object->action_step;
		object->action_step = action_step + 1u;
	}
}

/* Counts down, then moves the gorilla toward the front. */
void gorilla_step_forward(struct object *object)
{
	uint8_t timer = 0, action_step = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->y_speed = -0x100;
		object->timer = 4u;
		action_step = object->action_step;
		object->action_step = action_step + 1u;
	}
}

/* Moves the gorilla toward the front until it is on the floor it walks on, then makes it hittable,
   counts it as an enemy and lets it fight. */
void gorilla_reach_floor(struct object *object)
{
	uint32_t negative = 0;
	uint8_t floor_value = 0;
	uint16_t floor_cell = 0;
	uint8_t own_floor = 0, state = 0, timer = 0, attributes = 0;

	floor_cell = 0u;
	vector_floor_at_offset(object, &floor_cell, &negative);
	floor_value = (uint8_t)(floor_cell >> 8);
	own_floor = (uint8_t)object->floor_z;
	if ((uint8_t)((((floor_value & 0xFu) << 1) << 1) << 1) == own_floor)
	{
		object->parameter = 0u;
		object->flags = 0xC0u;
		object->entrance_pending = 0u;
		object->enemy_class = 0;
		state = object->state;
		object->state = state + 1u;
	}
	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		attributes = object->attributes;
		object->attributes = (attributes & 0xCFu) | 0x10u;
	}
}

/* When the scroll brings the gorilla to its x, walks it right for 64 frames. */
void gorilla_walk_right_in(struct object *object)
{
	uint8_t action_step = 0;
	uint16_t gorilla_x = 0, entrance_x = 0;

	gorilla_x = object->x;
	entrance_x = object->gorilla.entrance_x;
	if (entrance_x <= gorilla_x)
		return;
	object->flags = 0x80u;
	object->animation = 0x81u;
	object->x_speed = 0x100;
	object->timer = 0x40u;
	action_step = object->action_step;
	object->action_step = action_step + 1u;
	face_movement(object);
}

/* Counts the walk down, then stops the gorilla with animation 86. */
void gorilla_stop(struct object *object)
{
	uint8_t timer = 0, action_step = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->x_speed = 0;
		object->animation = 0x86u;
		action_step = object->action_step;
		object->action_step = action_step + 1u;
	}
}

/* When that animation ends, walks the gorilla toward the front. */
void gorilla_turn_to_front(struct object *object)
{
	uint8_t animation_flags = 0, action_step = 0;

	animation_flags = object->animation_flags;
	if (animation_flags & 1u)
	{
		object->animation = 0x81u;
		object->y_speed = -0x100;
		object->timer = 4u;
		action_step = object->action_step;
		object->action_step = action_step + 1u;
	}
}

/* When the scroll brings the gorilla to its x, walks it left for 64 frames. */
void gorilla_walk_left_in(struct object *object)
{
	uint8_t action_step = 0;
	uint16_t gorilla_x = 0, entrance_x = 0;

	gorilla_x = object->x;
	entrance_x = object->gorilla.entrance_x;
	if (entrance_x <= gorilla_x)
		return;
	object->flags = 0x80u;
	object->animation = 0x81u;
	object->x_speed = -0x100;
	object->timer = 0x40u;
	action_step = object->action_step;
	object->action_step = action_step + 1u;
	face_movement(object);
}

/* Starts the gorilla's blow, turned to its player. */
void gorilla_punch_start(struct object *object)
{
	uint8_t action_step = 0;

	object->animation = 0x90u;
	action_step = object->action_step;
	object->action_step = action_step + 1u;
	face_target(object);
}

/* On the blow's marked frame, gives the gorilla its attacking hit box. */
void gorilla_punch_hit(struct object *object)
{
	uint8_t animation_flags = 0, action_step = 0;

	animation_flags = object->animation_flags;
	if ((animation_flags & 2u) == 0u)
		return;
	action_step = object->action_step;
	object->action_step = action_step + 1u;
	leftover_y = gorilla_punch_hit_box_ADDRESS;
	vector_set_hit_box(object);
}

/* Gives the gorilla back its plain hit box and ends the action when the blow ends. */
void gorilla_punch_end(struct object *object)
{
	uint8_t action_step = 0, animation_flags = 0;

	leftover_y = gorilla_body_box_ADDRESS;
	vector_set_hit_box(object);
	action_step = object->action_step;
	object->action_step = action_step + 1u;
	animation_flags = object->animation_flags;
	if ((animation_flags & 1u) == 0u)
		return;
	object->state = 2u;
	object->timer = 0u;
}

/* Sends the gorilla leaping at its player, as high as gorilla_leap_speeds gives for the stage's
   difficulty. */
uint16_t gorilla_leap_take_off(struct object *object)
{
	uint16_t leap_speeds = 0;
	uint8_t attributes = 0, action_step = 0;
	uint16_t leap_speed = 0, x_speed = 0;

	object->animation = 0x91u;
	object->timer = 8u;
	object->x_speed = 0x200;
	leap_speeds = gorilla_leap_speeds_ADDRESS;
	leap_speed = gorilla_leap_speeds[(int8_t)((uint8_t)((uint32_t)ram.difficulty << 1)) / 2];
	object->z_speed = leap_speed;
	face_target(object);
	attributes = object->attributes;
	if ((attributes & 0x40u) != 0u)
	{
		x_speed = object->x_speed;
		object->x_speed = 0u - x_speed;
	}
	action_step = object->action_step;
	object->action_step = action_step + 1u;
	return leap_speeds;
}

/* Pulls the gorilla down; 8 frames into the leap gives it its attacking hit box. */
void gorilla_leap_rise(struct object *object)
{
	uint32_t landed = 0;
	uint8_t timer = 0, action_step = 0;
	uint16_t z_speed = 0;

	z_speed = object->z_speed;
	object->z_speed = z_speed - 0x30u;
	landed = vector_check_landing(object);
	if (landed)
	{
		gorilla_leap_land(object);
		return;
	}
	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
		return;
	action_step = object->action_step;
	object->action_step = action_step + 1u;
	leftover_y = gorilla_leap_rise_box_ADDRESS;
	vector_set_hit_box(object);
}

/* Pulls the gorilla down until it lands. */
void gorilla_leap_fall(struct object *object)
{
	uint32_t landed = 0;
	uint16_t z_speed = 0;

	z_speed = object->z_speed;
	object->z_speed = z_speed - 0x30u;
	landed = vector_check_landing(object);
	if (landed == 0u)
		return;
	gorilla_leap_land(object);
}

/* Stops the landed gorilla with its plain hit box and ends the action. */
void gorilla_leap_land(struct object *object)
{
	object->x_speed = 0;
	leftover_y = gorilla_body_box_ADDRESS;
	vector_set_hit_box(object);
	object->state = 2u;
	object->timer = 0u;
}

/* Walks the gorilla away from its player for 32 frames. */
void gorilla_back_off_start(struct object *object)
{
	uint8_t attributes = 0, action_step = 0;
	uint16_t x_speed = 0;

	object->animation = 0x81u;
	object->timer = 0x20u;
	object->x_speed = -0x180;
	face_target(object);
	attributes = object->attributes;
	if ((attributes & 0x40u) != 0u)
	{
		x_speed = object->x_speed;
		object->x_speed = 0u - x_speed;
	}
	action_step = object->action_step;
	object->action_step = action_step + 1u;
}

/* Ends the action when the walk's time is up. */
void gorilla_back_off_end(struct object *object)
{
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
		return;
	object->state = 2u;
	object->timer = 0u;
}
