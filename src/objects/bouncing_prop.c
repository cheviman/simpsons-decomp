/**
 *    Name:        objects/bouncing_prop.c
 *    Description: the kind 05 prop a stage event drops in (5280 type FB)
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Marks the prop done (field 37) once the object in field 2A has gone. */
uint16_t bouncing_prop_check_owner(struct object *object, struct object *owner)
{
	uint8_t done = 0, done_2 = 0;
	struct object *owner_2 = NULL;

	done = object->bouncing_prop.done;
	if (done == 0u)
	{
		owner_2 = OBJECT(object->bouncing_prop.owner);
		owner = owner_2;
		if (owner->flags == 0u)
		{
			done_2 = object->bouncing_prop.done;
			object->bouncing_prop.done = done_2 + 1u;
		}
	}
	return ADDRESS(owner);
}

/* The prop leaving (step FE), by field 29: it flies off into the distance. */
uint16_t bouncing_prop_leave(struct object *object)
{
	uint16_t steps = 0;
	uint8_t action_step = 0;

	for (;;)
	{
		steps = bouncing_prop_leave_steps_ADDRESS;
		action_step = object->action_step;
		switch ((int8_t)(uint8_t)((uint32_t)action_step << 1))
		{
		case 0:
			bouncing_prop_leave_start(object);
			return steps;
		case 2:
			bouncing_prop_fly_away(object);
			return steps;
		case 4:
			bouncing_prop_shrink_away(object);
			return steps;
		case 6:
			break;
		case -18:
			continue;
		case -16:
			bouncing_prop_fall_in(object);
			return steps;
		case -14:
			return bouncing_prop_setup(object);
		case -12:
		case -10:
			return ADDRESS(bouncing_prop_follow(object, OBJECT(steps)));
		case -8:
			bouncing_prop_stop(object);
			return steps;
		case -6:
			bouncing_prop_bounce_start(object);
			return steps;
		case -4:
			return bouncing_prop_bounce(object);
		case -2:
			bouncing_prop_knocked(object);
			return steps;
		}
		break;
	}
	bouncing_prop_rise_out(object);
	return steps;
}

/* Stops the prop at its plain size and throws it up. */
void bouncing_prop_leave_start(struct object *object)
{
	uint8_t action_step = 0;

	object->zoom_x = 0x40u;
	object->zoom_y = 0x40u;
	object->x_speed = 0;
	object->y_speed = 0;
	object->z_speed = 0x200;
	action_step = object->action_step;
	object->action_step = action_step + 1u;
	bouncing_prop_fly_away(object);
}

/* Once high enough, sends the prop flying into the back for 64 frames; past scroll 03A2 it just rises
   out of the screen. */
void bouncing_prop_fly_away(struct object *object)
{
	uint8_t action_step = 0;
	uint16_t z = 0, camera_x_now = 0;

	z = object->z;
	if (z < 0x40u)
		return;
	camera_x_now = ram.camera_x;
	if (camera_x_now > 0x3A2u)
	{
		object->animation = 0x95u;
		object->action_step = 3u;
		return;
	}
	object->animation = 0x94u;
	object->y_speed = 0x100;
	object->timer = 0x40u;
	action_step = object->action_step;
	object->action_step = action_step + 1u;
}

/* Slows the prop's rise and grows its zoom as it goes away, then frees its slot. */
void bouncing_prop_shrink_away(struct object *object)
{
	uint8_t timer = 0;
	uint16_t z_speed = 0, zoom_x = 0;
	uint32_t zoom_x_halfword = 0;

	z_speed = object->z_speed;
	object->z_speed = z_speed - 0x10u;
	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
	{
		zoom_x = (((uint32_t)object->zoom_x << 8u) | object->zoom_y);
		zoom_x_halfword = zoom_x + 0x303u;
		object->zoom_x = (uint8_t)(zoom_x_halfword >> 8u);
		object->zoom_y = (uint8_t)zoom_x_halfword;
		object->flags = 0x90u;
		return;
	}
	object->flags = 0u;
}

/* Frees the prop's slot once it has risen out of the screen. */
void bouncing_prop_rise_out(struct object *object)
{
	uint16_t z = 0;

	z = object->z;
	if (z >= 0xF0u)
		object->flags = 0u;
}

/* Stops the prop, unhittable, and sends it back to moving at the players. */
void bouncing_prop_stop(struct object *object)
{
	object->x_speed = 0;
	object->y_speed = 0;
	object->flags = 0x80u;
	object->state = 2u;
}

/* Sends the hit prop off one way at random. */
void bouncing_prop_knocked(struct object *object)
{
	uint16_t x_speed = 0;

	object->x_speed = 0x200;
	if ((int8_t)ram.random_number >= 0)
	{
		bouncing_prop_bounce_start(object);
		return;
	}
	x_speed = object->x_speed;
	object->x_speed = 0u - x_speed;
	bouncing_prop_bounce_start(object);
}

/* Starts the prop's bounce (step 5) with its bouncing hit box; past scroll 03A2 it leaves instead. */
void bouncing_prop_bounce_start(struct object *object)
{
	uint16_t camera_x_now = 0;

	camera_x_now = ram.camera_x;
	if (camera_x_now > 0x3A2u)
	{
		object->state = 0xFEu;
		object->action = 0u;
		object->action_step = 0u;
		return;
	}
	object->flags = 0x80u;
	object->animation = 0x93u;
	leftover_y = bouncing_prop_bounce_start_box_ADDRESS;
	vector_set_hit_box(object);
	face_movement(object);
	object->z_speed = -0x100;
	object->state = 5u;
	object->action = 0u;
	object->action_step = 0u;
}

/* Sets the prop up with three bounces, thrown up big from the back, falling in (step FF). */
uint16_t bouncing_prop_setup(struct object *object)
{
	uint16_t setup = 0;

	setup = bouncing_prop_object_setup_ADDRESS;
	vector_object_setup(object, setup);
	object->bouncing_prop.bounces_left = 3u;
	object->floor_z = 0u;
	object->attributes = 0x10u;
	object->flags = 0x90u;
	object->y_speed = -0x80;
	object->z_speed = 0x200;
	object->zoom_x = 0xFFu;
	object->zoom_y = 0xFFu;
	object->state = 0xFFu;
	return setup;
}

/* Pulls the prop down, shrinking it to its plain size, until it lands; then it can be hit and moves at
   the players. */
void bouncing_prop_fall_in(struct object *object)
{
	uint32_t landed = 0;
	uint16_t zoom_x = 0;
	uint16_t z_speed = 0, zoom_x_2 = 0;

	z_speed = object->z_speed;
	object->z_speed = z_speed - 0x10u;
	landed = vector_check_landing(object);
	if (landed)
	{
		object->y_speed = 0;
		object->flags = 0xC0u;
		object->state = 1u;
		return;
	}
	zoom_x_2 = (((uint32_t)object->zoom_x << 8u) | object->zoom_y);
	zoom_x = zoom_x_2 - 0x808u;
	if (zoom_x >= 0x4040u)
	{
		object->zoom_x = (uint8_t)(zoom_x >> 8u);
		object->zoom_y = (uint8_t)zoom_x;
		object->flags = 0x90u;
	}
}

/* Every 64 frames sets the prop moving slowly at the nearest player unless it is close; stops it at the
   floor's edge; once done (field 37) it leaves. */
struct object *bouncing_prop_follow(struct object *object, struct object *player)
{
	uint32_t negative = 0;
	uint8_t cell = 0, direction = 0;
	uint16_t direction_offset = 0, floor_cell = 0, heading = 0;
	uint8_t carrier_kind = 0, done = 0, parameter = 0;
	uint16_t prop_x = 0, nearest_x = 0, difference_x = 0, signed_dx = 0, distance_x = 0, prop_y = 0, nearest_y = 0, difference_y = 0, signed_dy = 0, distance_y = 0, x_speed = 0, y_speed = 0;

	carrier_kind = object->bouncing_prop.carrier_kind;
	if (carrier_kind != 0u)
		return player;
	if ((ram.frame_count & 0x3Fu) == 0u)
	{
		player = vector_choose_nearest_player(object);
		prop_x = object->x;
		nearest_x = player->x;
		difference_x = prop_x - nearest_x;
		signed_dx = difference_x;
		distance_x = signed_dx >> 15 ? 0u - signed_dx : signed_dx;
		if (distance_x < 0x40u)
		{
			prop_y = object->y;
			nearest_y = player->y;
			difference_y = prop_y - nearest_y;
			signed_dy = difference_y;
			distance_y = signed_dy >> 15 ? 0u - signed_dy : signed_dy;
			if (distance_y < 0x40u)
			{
				object->x_speed = 0;
				object->y_speed = 0;
				done = object->bouncing_prop.done;
				if (done != 0u)
				{
					object->flags = 0x80u;
					object->state = 0xFEu;
					object->action = 0u;
					object->action_step = 0u;
				}
				return player;
			}
		}
		parameter = object->parameter;
		direction_offset = parameter;
		direction_offset = vector_direction_to_offset(object, player, direction_offset);
		direction = (uint8_t)(direction_offset >> 8);
		heading = ((uint32_t)direction << 8) | 0x10u;
		vector_set_speed_by_direction(object, heading);
	}
	x_speed = object->x_speed;
	if (x_speed == 0u)
	{
		done = object->bouncing_prop.done;
		if (done != 0u)
		{
			object->flags = 0x80u;
			object->state = 0xFEu;
			object->action = 0u;
			object->action_step = 0u;
		}
		return player;
	}
	y_speed = object->y_speed;
	if (y_speed == 0u)
	{
		done = object->bouncing_prop.done;
		if (done != 0u)
		{
			object->flags = 0x80u;
			object->state = 0xFEu;
			object->action = 0u;
			object->action_step = 0u;
		}
		return player;
	}
	vector_floor_ahead(object, &floor_cell, &negative);
	cell = (uint8_t)(floor_cell >> 8);
	if ((int8_t)cell >= 0)
	{
		done = object->bouncing_prop.done;
		if (done != 0u)
		{
			object->flags = 0x80u;
			object->state = 0xFEu;
			object->action = 0u;
			object->action_step = 0u;
		}
		return player;
	}
	object->x_speed = 0;
	object->y_speed = 0;
	done = object->bouncing_prop.done;
	if (done != 0u)
	{
		object->flags = 0x80u;
		object->state = 0xFEu;
		object->action = 0u;
		object->action_step = 0u;
	}
	return player;
}

/* The prop's bounce (step 5), by field 29. */
uint16_t bouncing_prop_bounce(struct object *object)
{
	uint16_t steps = 0;
	uint8_t action_step = 0;

	steps = bouncing_prop_bounce_steps_ADDRESS;
	action_step = object->action_step;
	switch ((int8_t)(uint8_t)((uint32_t)action_step << 1))
	{
	case 0:
		bouncing_prop_bounce_off_edge(object);
		return steps;
	case 2:
		bouncing_prop_land(object);
		return steps;
	}
	unreachable();
}

/* Moves the knocked prop; at the screen's edge it bounces back up with its hit box. */
void bouncing_prop_bounce_off_edge(struct object *object)
{
	uint8_t action_step = 0;
	uint16_t prop_x = 0, z_speed = 0, x_speed = 0;

	prop_x = object->x;
	if (prop_x >= 0x60 && prop_x <= 0x15F)
	{
		z_speed = object->z_speed;
		object->z_speed = z_speed + 0x18u;
		check_hits_with_enemies(object);
		return;
	}
	x_speed = object->x_speed;
	object->x_speed = 0u - x_speed;
	object->z_speed = 0x180;
	action_step = object->action_step;
	object->action_step = action_step + 1u;
	object->animation = 0x95u;
	object->bouncing_prop.carrier_kind = 0u;
	object->flags = 0x88u;
	leftover_y = bouncing_prop_bounce_off_edge_box_ADDRESS;
	vector_set_hit_box(object);
}

/* Pulls the prop down; when it lands, counts a bounce: after the third it is done, otherwise it can be
   hit again and moves at the players. */
void bouncing_prop_land(struct object *object)
{
	uint32_t landed = 0;
	uint16_t ignored16 = 0;
	uint8_t bounces_left = 0;

	vector_apply_gravity(object, &ignored16, &landed);
	if (landed == 0u)
		return;
	object->x_speed = 0;
	bounces_left = object->bouncing_prop.bounces_left;
	object->bouncing_prop.bounces_left = bounces_left - 1u;
	if (bounces_left != 1u)
		object->flags = 0xC0u;
	else
		object->bouncing_prop.done = 1u;
	object->animation = 0x92u;
	object->state = 2u;
}
