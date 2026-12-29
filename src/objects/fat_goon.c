/**
 *    Name:        objects/fat_goon.c
 *    Description: the fat goons (kind 81): their setups, entrances and starts
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Sets a fat goon up: its sprite, hit box and life, facing the nearest player, the plain fat goon's
   behaviour. */
void fat_goon_setup(struct object *object)
{
	uint16_t setup = 0;
	struct object *player = NULL;
	uint8_t attributes = 0;

	setup = fat_goon_object_setup_ADDRESS;
	vector_object_setup(object, setup);
	attributes = object->attributes;
	object->attributes = attributes | 0x40u;
	object->enemy_class = 2;
	player = vector_choose_nearest_player(object);
	vector_measure_target(object, player);
	object->behaviour = 0x75E8u;
	object->retarget_time = 0x10u;
}

/* Sets up the plain fat goon (with less life when its spawn's state is set) and lets it fight at once. */
void fat_goon_start(struct object *object)
{
	uint8_t parameter = 0;

	fat_goon_setup(object);
	parameter = object->parameter;
	if (parameter != 0u)
		object->vitality = 8u;
	object->parameter = 0u;
	object->state = 2u;
}

/* Unused: turns the object into a fat goon: its setup and behaviour, its old target's side given back,
   thinking as enemy type 0E. */
void unused_become_fat_goon(struct object *enemy)
{
	uint16_t setup = 0;
	struct object *target = NULL;
	uint8_t old_class = 0;
	struct object *old_target = NULL;

	setup = fat_goon_object_setup_ADDRESS;
	vector_object_setup(enemy, setup);
	old_class = enemy->enemy_class;
	if ((int8_t)old_class >= 0)
	{
		old_target = OBJECT(enemy->target);
		target = old_target;
		vector_enemy_leave_side(enemy, target);
	}
	enemy->enemy_class = 2;
	enemy->behaviour = 0x75E8u;
	enemy->retarget_time = 0x10u;
	enemy->parameter = 0u;
	enemy->timer = 0u;
	enemy->type = 0xE;
	enemy->state = 2u;
}

/* Sets a fat goon up with the grabbing behaviour. */
void fat_goon_grabber_setup(struct object *object)
{
	fat_goon_base_setup(object);
	object->behaviour = 0x765Au;
}

/* Sets up the grabbing fat goon and lets it fight at once. */
void fat_goon_grabber_start(struct object *object)
{
	uint8_t parameter = 0;

	fat_goon_grabber_setup(object);
	fat_goon_weaken(object);
	parameter = object->parameter;
	if (parameter != 0u)
		object->vitality = 8u;
	object->parameter = 0u;
	object->state = 2u;
}

/* Sets a fat goon up with the striking behaviour. */
void fat_goon_puncher_setup(struct object *object)
{
	fat_goon_base_setup(object);
	object->behaviour = 0x76B2u;
}

/* Sets up the striking fat goon and lets it fight at once. */
void fat_goon_puncher_start(struct object *object)
{
	fat_goon_puncher_setup(object);
	fat_goon_weaken(object);
	object->parameter = 0u;
	object->state = 2u;
}

/* Sets a fat goon up without a behaviour: its sprite, hit box and life, facing the nearest player. */
void fat_goon_base_setup(struct object *object)
{
	uint16_t setup = 0;
	struct object *player = NULL;
	uint8_t attributes = 0;

	setup = fat_goon_base_object_setup_ADDRESS;
	vector_object_setup(object, setup);
	object->retarget_time = 0x10u;
	attributes = object->attributes;
	object->attributes = attributes | 0x40u;
	object->enemy_class = 2;
	player = vector_choose_nearest_player(object);
	vector_measure_target(object, player);
}

/* Gives the fat goon less life when its spawn's state is set. */
void fat_goon_weaken(struct object *object)
{
	uint8_t parameter = 0;

	parameter = object->parameter;
	if (parameter != 0u)
		object->vitality = 8u;
}

/* Sets a fat goon up with the grabbing and body-slamming behaviour. */
void fat_goon_jumper_setup(struct object *object)
{
	fat_goon_base_setup(object);
	object->behaviour = 0x770Au;
}

/* Sets up the grabbing and body-slamming fat goon and lets it fight at once. */
void fat_goon_jumper_start(struct object *object)
{
	fat_goon_jumper_setup(object);
	fat_goon_weaken(object);
	object->parameter = 0u;
	object->state = 2u;
}

/* Sets the kind 85 fighter up on a fat goon's setup: its own sprites and a behaviour of heavy strikes
   only. */
void kind_85_setup(struct object *object)
{
	fat_goon_base_setup(object);
	fat_goon_weaken(object);
	object->kind = 0x85u;
	object->behaviour = 0x7762u;
}

/* Sets up the kind 85 fighter and lets it fight at once. */
void kind_85_start(struct object *object)
{
	kind_85_setup(object);
	fat_goon_weaken(object);
	object->parameter = 0u;
	object->state = 2u;
}

/* Sets up the fat goon that stands still (animation B3) out of play. */
void fat_goon_waiting_start(struct object *object)
{
	uint8_t state = 0;

	fat_goon_setup(object);
	object->animation = 0xB3u;
	object->entrance_pending = 1u;
	object->parameter = 0u;
	object->retarget_time = 0x10u;
	state = object->state;
	object->state = state + 1u;
}

/* Keeps the standing fat goon out of play until it is hit or comes past x 0100, then lets it fight. */
void fat_goon_waiting(struct object *object)
{
	uint8_t state = 0;
	uint16_t goon_x = 0;

	if ((object->flags & 0x20u) == 0u)
	{
		goon_x = object->x;
		if (goon_x < 0x100u)
		{
			object->entrance_pending = 0u;
			state = object->state;
			object->state = state + 1u;
		}
		return;
	}
	object->entrance_pending = 0u;
	state = object->state;
	object->state = state + 1u;
}

/* Sets up the dropping fat goon, shown at once. */
void fat_goon_drop_start(struct object *object)
{
	uint8_t state = 0;

	fat_goon_setup(object);
	object->flags = 0x80u;
	object->attributes = 0x20u;
	object->animation = 0xB3u;
	state = object->state;
	object->state = state + 1u;
}

/* Runs the dropping fat goon's route by its substep. */
void fat_goon_drop_route_update(struct object *object)
{
	uint16_t ignored16 = 0;
	uint32_t ignored = 0;
	uint8_t action_step = 0;

	for (;;)
	{
		action_step = object->action_step;
		switch ((int8_t)(uint8_t)((uint32_t)action_step << 1))
		{
		case 0:
			fat_goon_drop_fall(object);
			return;
		case 2:
			fat_goon_drop_take_route(object);
			return;
		case 4:
			fat_goon_drop_walk_up_left(object);
			return;
		case 6:
		case 16:
			fat_goon_drop_walk_to_floor(object);
			return;
		case 8:
			fat_goon_drop_walk_right(object);
			return;
		case 10:
			fat_goon_drop_stop(object);
			return;
		case 12:
			fat_goon_drop_fall_again(object);
			return;
		case 14:
			break;
		case -82:
		case -64:
		case -52:
		case -40:
		case -20:
		case -8:
		case 30:
		case 50:
		case 98:
		case 114:
			vector_enemy_think(object, &ignored16, &ignored);
			return;
		case -80:
		case -62:
		case -50:
		case -38:
		case -18:
		case -6:
		case 32:
		case 52:
		case 100:
		case 116:
			vector_enemy_act(object, &ignored16, &ignored);
			return;
		case -78:
		case -60:
		case -48:
		case -36:
		case -16:
		case -4:
		case 34:
		case 54:
		case 102:
		case 118:
			vector_enemy_react(object, &ignored16, &ignored);
			return;
		case -76:
		case -58:
		case -46:
		case -34:
		case -14:
		case -2:
		case 36:
		case 56:
		case 104:
		case 120:
			vector_enemy_climb(object, &ignored16, &ignored);
			return;
		case -24:
			fat_goon_waiting_start(object);
			return;
		case -22:
			fat_goon_waiting(object);
			return;
		case -12:
			fat_goon_drop_start(object);
			return;
		case -10:
			continue;
		}
		break;
	}
	fat_goon_drop_walk_up(object);
}

/* Starts the fat goon falling for 96 frames. */
void fat_goon_drop_fall(struct object *object)
{
	uint8_t action_step = 0;

	object->z_speed = -0x100;
	object->timer = 0x60u;
	action_step = object->action_step;
	object->action_step = action_step + 1u;
}

/* When the fall ends, takes its route by its spawn's state: the substep to go on with, the floor to walk
   to, the wait. */
void fat_goon_drop_take_route(struct object *object)
{
	uint8_t floor = 0;
	uint16_t fat_goon_drop_route = 0;
	uint8_t timer = 0, parameter = 0, wait = 0;
	uint16_t next_step = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->z_speed = 0;
		parameter = object->parameter;
		fat_goon_drop_route = fat_goon_drop_routes_ADDRESS + (int8_t)(((uint32_t)parameter << 1) << 1);
		next_step = (((uint32_t)FAT_GOON_DROP_ROUTE(fat_goon_drop_route)->next_step << 8u) | FAT_GOON_DROP_ROUTE(fat_goon_drop_route)->floor);
		floor = (uint8_t)next_step;
		object->action_step = next_step >> 8;
		object->fat_goon_drop.route_floor = floor;
		object->floor_z = (object->floor_z & 0xFF00u) | (floor & 0xFFu);
		wait = FAT_GOON_DROP_ROUTE(fat_goon_drop_route)->wait;
		object->fat_goon_drop.route_wait = wait;
	}
}

/* Starts the fat goon walking up and to the left. */
void fat_goon_drop_walk_up_left(struct object *object)
{
	uint8_t action_step = 0;

	object->x_speed = -0x80;
	object->y_speed = -0x80;
	object->animation = 0x91u;
	action_step = object->action_step;
	object->action_step = action_step + 1u;
}

/* Walks until the floor under it is the route's floor, then lets the fat goon fight. */
void fat_goon_drop_walk_to_floor(struct object *object)
{
	uint32_t negative = 0;
	uint8_t cell = 0;
	uint16_t floor_cell = 0;
	uint8_t route_floor = 0, route_wait = 0;

	floor_cell = 0u;
	vector_floor_at_offset(object, &floor_cell, &negative);
	cell = (uint8_t)(floor_cell >> 8);
	route_floor = object->fat_goon_drop.route_floor;
	if ((uint8_t)((((cell & 0xFu) << 1) << 1) << 1) != route_floor)
	{
		route_wait = object->fat_goon_drop.route_wait;
		object->fat_goon_drop.route_wait = route_wait - 1u;
		if (route_wait == 1u)
			object->attributes = 0x10u;
		return;
	}
	object->parameter = 0u;
	object->flags = 0xC0u;
	object->state = 2u;
	object->timer = 0u;
}

/* Starts the fat goon walking right for 32 frames. */
void fat_goon_drop_walk_right(struct object *object)
{
	uint8_t action_step = 0;

	object->x_speed = 0x80;
	object->timer = 0x20u;
	action_step = object->action_step;
	object->action_step = action_step + 1u;
}

/* Stops the fat goon after its walk and waits 96 frames. */
void fat_goon_drop_stop(struct object *object)
{
	uint8_t timer = 0, action_step = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->x_speed = 0;
		object->timer = 0x60u;
		action_step = object->action_step;
		object->action_step = action_step + 1u;
	}
}

/* After the wait, starts the fat goon falling again. */
void fat_goon_drop_fall_again(struct object *object)
{
	uint8_t timer = 0, action_step = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->z_speed = -0x100;
		object->timer = 0x60u;
		action_step = object->action_step;
		object->action_step = action_step + 1u;
	}
}

/* After the second fall, starts the fat goon walking up. */
void fat_goon_drop_walk_up(struct object *object)
{
	uint8_t timer = 0, action_step = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->y_speed = -0x80;
		object->z_speed = 0;
		object->animation = 0x91u;
		action_step = object->action_step;
		object->action_step = action_step + 1u;
	}
}

/* Runs the steps of the fat goon that walks up onto any floor, by its substep. */
void fat_goon_entrance_to_floor_steps(struct object *object)
{
	uint16_t ignored16 = 0;
	uint32_t ignored = 0;
	uint8_t action_step = 0;

	for (;;)
	{
		action_step = object->action_step;
		switch ((int8_t)(uint8_t)((uint32_t)action_step << 1))
		{
		case 0:
			fat_goon_entrance_show(object);
			return;
		case 2:
		case 50:
			fat_goon_entrance_walk_out(object);
			return;
		case 4:
			fat_goon_reach_any_floor(object);
			return;
		case 6:
		case 54:
			fat_goon_entrance_end(object);
			return;
		case -12:
		case 8:
			fat_goon_entrance_start(object);
			return;
		case 10:
			break;
		case -120:
		case -102:
		case -90:
		case -78:
		case -58:
		case -46:
		case -8:
		case 12:
		case 60:
		case 76:
		case 102:
			vector_enemy_think(object, &ignored16, &ignored);
			return;
		case -118:
		case -100:
		case -88:
		case -76:
		case -56:
		case -44:
		case -6:
		case 14:
		case 62:
		case 78:
		case 104:
			vector_enemy_act(object, &ignored16, &ignored);
			return;
		case -116:
		case -98:
		case -86:
		case -74:
		case -54:
		case -42:
		case -4:
		case 16:
		case 64:
		case 80:
		case 106:
			vector_enemy_react(object, &ignored16, &ignored);
			return;
		case -114:
		case -96:
		case -84:
		case -72:
		case -52:
		case -40:
		case -2:
		case 18:
		case 66:
		case 82:
		case 108:
			vector_enemy_climb(object, &ignored16, &ignored);
			return;
		case -10:
			continue;
		}
		break;
	}
	fat_goon_entrance_steps(object);
}

/* Shows the fat goon with sprite priority 1 (field 09 bits 4-5). */
void fat_goon_entrance_show(struct object *object)
{
	uint8_t action_step = 0;

	object->flags = 0x80u;
	object->attributes = 0x10u;
	action_step = object->action_step;
	object->action_step = action_step + 1u;
}

/* Waits until there is floor under the fat goon, then takes that floor's height and priority. */
void fat_goon_reach_any_floor(struct object *object)
{
	uint32_t negative = 0;
	uint8_t cell = 0;
	uint16_t floor_cell = 0;
	uint8_t attributes = 0, action_step = 0;

	floor_cell = 0u;
	vector_floor_at_offset(object, &floor_cell, &negative);
	cell = (uint8_t)(floor_cell >> 8);
	if ((int8_t)cell >= 0)
	{
		ram.cell_seen = cell;
		object->next_floor_cell = cell;
		ram.priority_bits = cell & 0x30u;
		attributes = object->attributes;
		object->attributes = (attributes & 0xCFu) | ram.priority_bits;
		object->floor_z = (object->floor_z & 0xFF00u) | ((((ram.cell_seen & 0xFu) << 1) << 1) << 1 & 0xFFu);
		action_step = object->action_step;
		object->action_step = action_step + 1u;
	}
}

/* Sets up the entering fat goon: its wait and attributes by its spawn's state. */
void fat_goon_entrance_start(struct object *object)
{
	uint8_t parameter = 0, state = 0;
	uint16_t wait = 0;

	fat_goon_setup(object);
	object->flags = 0x80u;
	object->animation = 0x91u;
	parameter = object->parameter;
	wait = (((uint32_t)fat_goon_entrances[(int8_t)((uint32_t)parameter << 1) / 2].wait << 8u) | fat_goon_entrances[(int8_t)((uint32_t)parameter << 1) / 2].attributes);
	object->fat_goon_entrance.entrance_wait = wait >> 8;
	object->attributes = wait;
	object->timer = 8u;
	state = object->state;
	object->state = state + 1u;
}

/* Runs the steps of the fat goon stepping out onto the ground, by its substep. */
void fat_goon_entrance_steps(struct object *object)
{
	uint16_t ignored16 = 0;
	uint32_t ignored = 0;
	uint8_t action_step = 0;

	action_step = object->action_step;
	switch ((int8_t)(uint8_t)((uint32_t)action_step << 1))
	{
	case 0:
		fat_goon_entrance_appear(object);
		return;
	case 2:
		fat_goon_entrance_pose(object);
		return;
	case 4:
		fat_goon_entrance_pose_end(object);
		return;
	case -42:
	case 6:
		fat_goon_entrance_walk_out(object);
		return;
	case 8:
	case 112:
		fat_goon_reach_ground(object);
		return;
	case -38:
	case 10:
	case 114:
		fat_goon_entrance_end(object);
		return;
	case 12:
		fat_goon_walk_in_start(object);
		return;
	case 14:
		fat_goon_walk_in_steps(object);
		return;
	case -122:
	case -102:
	case -90:
	case -52:
	case -32:
	case 16:
	case 32:
	case 58:
	case 86:
	case 120:
		vector_enemy_think(object, &ignored16, &ignored);
		return;
	case -120:
	case -100:
	case -88:
	case -50:
	case -30:
	case 18:
	case 34:
	case 60:
	case 88:
	case 122:
		vector_enemy_act(object, &ignored16, &ignored);
		return;
	case -118:
	case -98:
	case -86:
	case -48:
	case -28:
	case 20:
	case 36:
	case 62:
	case 90:
	case 124:
		vector_enemy_react(object, &ignored16, &ignored);
		return;
	case -128:
	case -116:
	case -96:
	case -84:
	case -46:
	case -26:
	case 22:
	case 38:
	case 64:
	case 92:
	case 126:
		vector_enemy_climb(object, &ignored16, &ignored);
		return;
	case 24:
		fat_goon_walk_in_go(object);
		return;
	case 26:
		fat_goon_walk_in_end(object);
		return;
	case 28:
		fat_goon_from_back_start(object);
		return;
	case 30:
		fat_goon_from_back_steps(object);
		return;
	case 40:
		fat_goon_from_back_place(object);
		return;
	case 42:
		fat_goon_from_back_walk(object);
		return;
	case 44:
		fat_goon_from_back_wait(object);
		return;
	}
}

/* Shows the fat goon; without a pose in its spawn's state it goes straight to walking out. */
void fat_goon_entrance_appear(struct object *object)
{
	uint8_t parameter = 0, action_step = 0;

	object->flags = 0x80u;
	parameter = object->parameter;
	if ((int8_t)parameter >= 0)
	{
		object->action_step = 3u;
		return;
	}
	action_step = object->action_step;
	object->action_step = action_step + 1u;
}

/* After its wait, starts the fat goon's pose (animation B1). */
void fat_goon_entrance_pose(struct object *object)
{
	uint8_t entrance_wait = 0, action_step = 0;

	entrance_wait = object->fat_goon_entrance.entrance_wait;
	object->fat_goon_entrance.entrance_wait = entrance_wait - 1u;
	if (entrance_wait == 1u)
	{
		object->animation = 0xB1u;
		action_step = object->action_step;
		object->action_step = action_step + 1u;
	}
}

/* When the pose ends, starts the walking animation. */
void fat_goon_entrance_pose_end(struct object *object)
{
	uint8_t animation_flags = 0, action_step = 0;

	animation_flags = object->animation_flags;
	if (animation_flags & 1u)
	{
		object->fat_goon_entrance.entrance_wait = 1u;
		object->animation = 0x91u;
		action_step = object->action_step;
		object->action_step = action_step + 1u;
	}
}

/* After its wait, starts the fat goon walking up the screen. */
void fat_goon_entrance_walk_out(struct object *object)
{
	uint8_t entrance_wait = 0, action_step = 0;

	entrance_wait = object->fat_goon_entrance.entrance_wait;
	object->fat_goon_entrance.entrance_wait = entrance_wait - 1u;
	if (entrance_wait == 1u)
	{
		object->y_speed = -0x100;
		action_step = object->action_step;
		object->action_step = action_step + 1u;
	}
}

/* Sets up the fat goon that walks in for as many frames as its spawn's state says. */
void fat_goon_walk_in_start(struct object *object)
{
	uint8_t parameter = 0, state = 0;

	fat_goon_setup(object);
	parameter = object->parameter;
	object->timer = parameter;
	object->parameter = 0u;
	state = object->state;
	object->state = state + 1u;
}

/* Runs the steps of the walking-in fat goon by its substep, keeping its priority by the floor. */
void fat_goon_walk_in_steps(struct object *object)
{
	uint32_t negative = 0;
	uint8_t cell = 0;
	uint16_t floor_cell = 0, ignored16 = 0;
	uint32_t ignored = 0;
	uint8_t action_step = 0, attributes = 0;

	action_step = object->action_step;
	switch ((int8_t)(uint8_t)((uint32_t)action_step << 1))
	{
	case 0:
		fat_goon_walk_in_go(object);
		break;
	case 2:
		fat_goon_walk_in_end(object);
		break;
	case 4:
		fat_goon_from_back_start(object);
		break;
	case 6:
		fat_goon_from_back_steps(object);
		break;
	case -126:
	case -114:
	case -76:
	case -56:
	case -8:
	case 8:
	case 34:
	case 62:
	case 96:
		vector_enemy_think(object, &ignored16, &ignored);
		break;
	case -124:
	case -112:
	case -74:
	case -54:
	case -6:
	case 10:
	case 36:
	case 64:
	case 98:
		vector_enemy_act(object, &ignored16, &ignored);
		break;
	case -122:
	case -110:
	case -72:
	case -52:
	case -4:
	case 12:
	case 38:
	case 66:
	case 100:
		vector_enemy_react(object, &ignored16, &ignored);
		break;
	case -120:
	case -108:
	case -70:
	case -50:
	case -2:
	case 14:
	case 40:
	case 68:
	case 102:
		vector_enemy_climb(object, &ignored16, &ignored);
		break;
	case 16:
		fat_goon_from_back_place(object);
		break;
	case 18:
		fat_goon_from_back_walk(object);
		break;
	case 20:
		fat_goon_from_back_wait(object);
		break;
	case -16:
	case 88:
		fat_goon_reach_ground(object);
		break;
	case -62:
	case -14:
	case 90:
		fat_goon_entrance_end(object);
		break;
	case -66:
	case -18:
		fat_goon_entrance_walk_out(object);
		break;
	case -24:
		fat_goon_entrance_appear(object);
		break;
	case -22:
		fat_goon_entrance_pose(object);
		break;
	case -20:
		fat_goon_entrance_pose_end(object);
		break;
	case -12:
		fat_goon_walk_in_start(object);
		break;
	case -10:
		fat_goon_walk_in_steps(object);
		break;
	}
	floor_cell = 0u;
	vector_floor_at_offset(object, &floor_cell, &negative);
	cell = (uint8_t)(floor_cell >> 8);
	if ((int8_t)cell >= 0)
	{
		ram.cell_seen = cell;
		ram.priority_bits = cell & 0x30u;
		attributes = object->attributes;
		object->attributes = (attributes & 0xCFu) | ram.priority_bits;
		object->floor_z = (object->floor_z & 0xFF00u) | ((((ram.cell_seen & 0xFu) << 1) << 1) << 1 & 0xFFu);
	}
}

/* Starts the fat goon walking towards its target. */
void fat_goon_walk_in_go(struct object *object)
{
	uint8_t target_direction = 0, action_step = 0;
	uint16_t x_speed = 0;

	object->animation = 0x90u;
	object->x_speed = 0x200;
	target_direction = object->target_direction;
	if ((int8_t)(target_direction - 0x40u) >= 0)
	{
		x_speed = object->x_speed;
		object->x_speed = 0u - x_speed;
	}
	action_step = object->action_step;
	object->action_step = action_step + 1u;
	vector_face_direction(object);
}

/* When the walk's frames run out, faces the nearest player and lets the fat goon fight. */
void fat_goon_walk_in_end(struct object *object)
{
	uint16_t heading = 0;
	struct object *player = NULL;
	uint8_t timer = 0, target_direction = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
		return;
	player = vector_choose_nearest_player(object);
	vector_measure_target(object, player);
	target_direction = object->target_direction;
	heading = (uint32_t)target_direction << 8;
	vector_set_walk_speed_by_direction(object, heading);
	vector_face_direction(object);
	object->state = 2u;
	object->timer = 0u;
}

/* Sets up the fat goon coming from the back of the stage, facing the nearest player. */
void fat_goon_from_back_start(struct object *object)
{
	struct object *player = NULL;
	uint8_t state = 0, attributes = 0;

	fat_goon_setup(object);
	state = object->state;
	object->state = state + 1u;
	object->animation = 0x83u;
	object->flags = 0x80u;
	attributes = object->attributes;
	object->attributes = (attributes & 0xCFu) | 0x10u;
	player = vector_choose_nearest_player(object);
	vector_measure_target(object, player);
	vector_face_direction(object);
}

/* Runs the steps of the fat goon coming from the back, by its substep. */
void fat_goon_from_back_steps(struct object *object)
{
	uint16_t ignored16 = 0;
	uint32_t ignored = 0;
	uint8_t action_step = 0;

	for (;;)
	{
		action_step = object->action_step;
		switch ((int8_t)(uint8_t)((uint32_t)action_step << 1))
		{
		case 0:
			fat_goon_from_back_place(object);
			return;
		case 2:
			fat_goon_from_back_walk(object);
			return;
		case 4:
			break;
		case -92:
		case -72:
		case -24:
		case -8:
		case 18:
		case 46:
		case 80:
			vector_enemy_think(object, &ignored16, &ignored);
			return;
		case -128:
		case -90:
		case -70:
		case -22:
		case -6:
		case 20:
		case 48:
		case 82:
			vector_enemy_act(object, &ignored16, &ignored);
			return;
		case -126:
		case -88:
		case -68:
		case -20:
		case -4:
		case 22:
		case 50:
		case 84:
			vector_enemy_react(object, &ignored16, &ignored);
			return;
		case -124:
		case -86:
		case -66:
		case -18:
		case -2:
		case 24:
		case 52:
		case 86:
			vector_enemy_climb(object, &ignored16, &ignored);
			return;
		case -32:
		case 72:
			fat_goon_reach_ground(object);
			return;
		case -78:
		case -30:
		case 74:
			fat_goon_entrance_end(object);
			return;
		case -82:
		case -34:
			fat_goon_entrance_walk_out(object);
			return;
		case -40:
			fat_goon_entrance_appear(object);
			return;
		case -38:
			fat_goon_entrance_pose(object);
			return;
		case -36:
			fat_goon_entrance_pose_end(object);
			return;
		case -28:
			fat_goon_walk_in_start(object);
			return;
		case -26:
			fat_goon_walk_in_steps(object);
			return;
		case -16:
			fat_goon_walk_in_go(object);
			return;
		case -14:
			fat_goon_walk_in_end(object);
			return;
		case -12:
			fat_goon_from_back_start(object);
			return;
		case -10:
			continue;
		}
		break;
	}
	fat_goon_from_back_wait(object);
}

/* Puts the fat goon at the back of the stage, at the x its spawn's state picks, walking down. */
void fat_goon_from_back_place(struct object *object)
{
	uint8_t parameter = 0, action_step = 0;
	uint16_t first_x = 0;

	object->flags = 0x80u;
	parameter = object->parameter;
	first_x = fat_goon_from_back_xs[(int8_t)((uint8_t)((uint32_t)parameter << 1)) / 2];
	object->x = first_x;
	object->y = 0x40u;
	object->y_speed = 0x100;
	action_step = object->action_step;
	object->action_step = action_step + 1u;
}

/* Walks down until there is floor under it, facing its target every 8 frames. */
void fat_goon_from_back_walk(struct object *object)
{
	uint32_t negative = 0;
	uint8_t cell = 0;
	uint16_t floor_cell = 0;
	struct object *target = NULL;
	uint8_t action_step = 0;
	struct object *target_2 = NULL;

	floor_cell = 0u;
	vector_floor_at_offset(object, &floor_cell, &negative);
	cell = (uint8_t)(floor_cell >> 8);
	if ((int8_t)cell >= 0)
	{
		object->next_floor_cell = cell;
		object->floor_z = (object->floor_z & 0xFF00u) | ((((cell & 0xFu) << 1) << 1) << 1 & 0xFFu);
		object->parameter = 0u;
		object->flags = 0xC0u;
		object->timer = 0x20u;
		action_step = object->action_step;
		object->action_step = action_step + 1u;
	}
	if ((ram.frame_count & 7u) != 0u)
		return;
	target_2 = OBJECT(object->target);
	target = target_2;
	vector_measure_target(object, target);
	vector_face_direction(object);
}

/* Waits 32 frames on the floor facing its target, then lets the fat goon fight. */
void fat_goon_from_back_wait(struct object *object)
{
	struct object *target = NULL;
	uint8_t timer = 0, state = 0;
	struct object *target_2 = NULL;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
	{
		if ((ram.frame_count & 7u) != 0u)
			return;
		target_2 = OBJECT(object->target);
		target = target_2;
		vector_measure_target(object, target);
		vector_face_direction(object);
		return;
	}
	state = object->state;
	object->state = state + 1u;
}

/* Sets up the fat goon that carries an obstacle, walking for as many steps as its spawn's state says. */
void fat_goon_thrower_start(struct object *object)
{
	uint32_t negative = 0;
	uint8_t cell = 0;
	uint16_t floor_cell = 0;
	uint8_t parameter = 0, state = 0;

	parameter = object->parameter;
	object->fat_goon_thrower.carry_time = parameter;
	fat_goon_setup(object);
	object->animation = 0xA6u;
	floor_cell = 0u;
	vector_floor_at_offset(object, &floor_cell, &negative);
	cell = (uint8_t)(floor_cell >> 8);
	object->fat_goon_thrower.start_cell = cell;
	object->parameter = 0u;
	state = object->state;
	object->state = state + 1u;
}

/* Runs the thrower's steps by its substep, stopping where the floor ahead changes. */
void fat_goon_thrower_steps(struct object *object)
{
	uint32_t negative = 0;
	uint8_t cell = 0;
	uint16_t floor_cell = 0, ignored16 = 0;
	uint32_t ignored = 0;
	uint8_t action_step = 0, start_cell = 0;

	action_step = object->action_step;
	switch ((int8_t)(uint8_t)((uint32_t)action_step << 1))
	{
	case 0:
		fat_goon_thrower_pick_up(object);
		break;
	case 2:
		fat_goon_thrower_carry(object);
		break;
	case 4:
		fat_goon_thrower_throw(object);
		break;
	case 6:
		fat_goon_thrower_end(object);
		break;
	case -118:
	case -98:
	case -50:
	case -34:
	case -8:
	case 20:
	case 54:
		vector_enemy_think(object, &ignored16, &ignored);
		break;
	case -116:
	case -96:
	case -48:
	case -32:
	case -6:
	case 22:
	case 56:
		vector_enemy_act(object, &ignored16, &ignored);
		break;
	case -114:
	case -94:
	case -46:
	case -30:
	case -4:
	case 24:
	case 58:
		vector_enemy_react(object, &ignored16, &ignored);
		break;
	case -112:
	case -92:
	case -44:
	case -28:
	case -2:
	case 26:
	case 60:
		vector_enemy_climb(object, &ignored16, &ignored);
		break;
	case -12:
		fat_goon_thrower_start(object);
		break;
	case -10:
		fat_goon_thrower_steps(object);
		break;
	}
	vector_floor_ahead(object, &floor_cell, &negative);
	cell = (uint8_t)(floor_cell >> 8);
	start_cell = object->fat_goon_thrower.start_cell;
	if (cell != start_cell)
	{
		object->x_speed = 0;
		object->y_speed = 0;
	}
}

/* Puts in the obstacle the fat goon carries on its head and starts it walking; without a free slot it
   fights at once. */
void fat_goon_thrower_pick_up(struct object *object)
{
	uint32_t slot_found = 0;
	uint8_t x_speed_high = 0, x_speed_low = 0;
	uint16_t ignored16 = 0, ignored16_2 = 0;
	struct object *carried = NULL;
	uint8_t target_direction = 0, carry_time = 0, action_step = 0;

	object->timer = 0x40u;
	target_direction = object->target_direction;
	if ((int8_t)(target_direction - 0x40u) < 0)
	{
		x_speed_low = 0u;
		x_speed_high = 2u;
	}
	else
	{
		x_speed_low = 0u;
		x_speed_high = 0xFFu;
	}
	object->x_speed = (uint32_t)x_speed_high << 8;
	leftover_y = fat_goon_thrower_pick_up_child_ADDRESS;
	vector_spawn_child(object, &ignored16, &carried, &ignored16_2, &slot_found);
	if (slot_found == 0u)
	{
		object->state = 2u;
		object->timer = 0u;
		return;
	}
	object->fat_goon_thrower.carried_object = ADDRESS(carried);
	carry_time = object->fat_goon_thrower.carry_time;
	carried->parameter = carry_time;
	carried->carried = 1u;
	object->fat_goon_thrower.carry_time = 8u;
	action_step = object->action_step;
	object->action_step = action_step + 1u;
}

/* Walks with the obstacle on its head, and starts the throw when its steps run out or the target is
   near. */
void fat_goon_thrower_carry(struct object *object)
{
	struct object *carried = NULL, *u = NULL;
	uint8_t state = 0, timer = 0, carry_time = 0, action_step = 0, target_direction = 0, animation_flags = 0;
	uint16_t carried_object = 0, y_speed = 0, carried_object_2 = 0, thrower_x = 0, thrower_y = 0, z = 0, carried_z = 0, target_dy = 0, target_dx = 0, thrower_x_now = 0, screen_offset = 0;

	carried_object = object->fat_goon_thrower.carried_object;
	carried = OBJECT(carried_object);
	carried->carried = 1u;
	state = carried->state;
	if ((int8_t)state < 0)
	{
		object->state = 4u;
		object->action = 0u;
		object->action_step = 0u;
		return;
	}
	u = vector_choose_nearest_player(object);
	vector_measure_target(object, u);
	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->timer = 0x10u;
		carry_time = object->fat_goon_thrower.carry_time;
		object->fat_goon_thrower.carry_time = carry_time - 1u;
		if (carry_time == 1u)
		{
			object->animation = 0xA7u;
			object->timer = 0x10u;
			object->x_speed = 0;
			object->y_speed = 0;
			action_step = object->action_step;
			object->action_step = action_step + 1u;
			vector_face_direction(object);
			return;
		}
		object->x_speed = 4;
		object->y_speed = 0x40;
		target_direction = object->target_direction;
		if ((int8_t)target_direction < 0)
		{
			y_speed = object->y_speed;
			object->y_speed = 0u - y_speed;
		}
	}
	carried_object_2 = object->fat_goon_thrower.carried_object;
	carried = OBJECT(carried_object_2);
	animation_flags = carried->animation_flags;
	carried->animation_flags = animation_flags | 0x80u;
	thrower_x = object->x;
	carried->x = thrower_x;
	thrower_y = object->y;
	carried->y = thrower_y;
	z = object->z;
	carried_z = z + 0x44u;
	carried->z = carried_z;
	target_dy = object->target_dy;
	if (target_dy >= 0x10u)
	{
		vector_face_direction(object);
		return;
	}
	target_dx = object->target_dx;
	if (target_dx >= 0x60u)
	{
		vector_face_direction(object);
		return;
	}
	thrower_x_now = object->x;
	screen_offset = thrower_x_now - 0x60u;
	if (screen_offset >= 0x100u)
	{
		vector_face_direction(object);
		return;
	}
	object->animation = 0xA7u;
	object->timer = 0x10u;
	object->x_speed = 0;
	object->y_speed = 0;
	action_step = object->action_step;
	object->action_step = action_step + 1u;
	vector_face_direction(object);
}

/* At the throw's frame, sends the carried obstacle flying the way the fat goon faces. */
void fat_goon_thrower_throw(struct object *object)
{
	struct object *carried = NULL;
	uint8_t animation_flags = 0, attributes = 0, action_step = 0;
	uint16_t carried_object = 0, x_speed = 0;

	animation_flags = object->animation_flags;
	if ((animation_flags & 2u) == 0u)
		return;
	carried_object = object->fat_goon_thrower.carried_object;
	carried = OBJECT(carried_object);
	carried->state = 2u;
	carried->x_speed = 0x380;
	carried->z_speed = 0x100;
	attributes = object->attributes;
	if ((attributes & 0x40u) != 0u)
	{
		x_speed = carried->x_speed;
		carried->x_speed = 0u - x_speed;
	}
	object->timer = 0x20u;
	action_step = object->action_step;
	object->action_step = action_step + 1u;
}

/* After the throw, waits 32 frames and lets the fat goon fight. */
void fat_goon_thrower_end(struct object *object)
{
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
		return;
	object->state = 2u;
	object->timer = 0u;
}

/* Waits until the fat goon is over the ground floor, then takes its priority and height. */
void fat_goon_reach_ground(struct object *object)
{
	uint32_t negative = 0;
	uint8_t cell = 0;
	uint16_t floor_cell = 0;
	uint8_t attributes = 0, action_step = 0;

	floor_cell = 0u;
	vector_floor_at_offset(object, &floor_cell, &negative);
	cell = (uint8_t)(floor_cell >> 8);
	if ((int8_t)cell >= 0 && (cell & 0xFu) == 0u)
	{
		ram.cell_seen = cell;
		object->next_floor_cell = cell;
		ram.priority_bits = cell & 0x30u;
		attributes = object->attributes;
		object->attributes = (attributes & 0xCFu) | ram.priority_bits;
		object->floor_z = (object->floor_z & 0xFF00u) | ((((ram.cell_seen & 0xFu) << 1) << 1) << 1 & 0xFFu);
		action_step = object->action_step;
		object->action_step = action_step + 1u;
	}
}

/* After its last wait, stops the fat goon and lets it fight. */
void fat_goon_entrance_end(struct object *object)
{
	uint8_t timer = 0, state = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->parameter = 0u;
		object->flags = 0xC0u;
		object->x_speed = 0;
		object->y_speed = 0;
		state = object->state;
		object->state = state + 1u;
	}
}

/* Sets up the hidden fat goon: its wait, its floor wait and the direction and speed it comes in by. */
void fat_goon_delayed_start(struct object *object)
{
	uint16_t delayed_start = 0;
	uint8_t state = 0, attributes = 0, parameter = 0;
	uint16_t wait = 0, direction = 0;

	fat_goon_puncher_setup(object);
	state = object->state;
	object->state = state + 1u;
	object->animation = 0x82u;
	attributes = object->attributes;
	object->attributes = (attributes & 0xCFu) | 0x20u;
	object->flags = 8u;
	parameter = object->parameter;
	delayed_start = delayed_fat_goon_starts_ADDRESS + (int8_t)(((uint32_t)parameter << 1) << 1);
	wait = (((uint32_t)DELAYED_START(delayed_start)->wait << 8u) | DELAYED_START(delayed_start)->floor_wait);
	object->fat_goon_delayed.appear_wait = wait >> 8;
	object->timer = wait;
	direction = (((uint32_t)DELAYED_START(delayed_start)->direction << 8u) | DELAYED_START(delayed_start)->speed);
	object->fat_goon_delayed.direction = (uint8_t)(direction >> 8u);
	object->fat_goon_delayed.speed = (uint8_t)direction;
	object->parameter = 0u;
}

/* Runs the delayed fat goon's steps by its substep. */
void fat_goon_delayed_steps(struct object *object)
{
	uint32_t zero = 0, negative = 0;
	uint16_t ignored16 = 0, steps = 0;
	uint32_t ignored = 0;
	uint8_t action_step = 0, step_offset = 0;

	steps = fat_goon_delayed_step_handlers_ADDRESS;
	action_step = object->action_step;
	step_offset = (uint32_t)action_step << 1;
	negative = step_offset >> 7;
	zero = step_offset == 0u;
	switch ((int8_t)step_offset)
	{
	case 0:
		fat_goon_delayed_appear(object);
		return;
	case -102:
	case 2:
		fat_goon_reach_ground(object);
		return;
	case -100:
	case 4:
		fat_goon_entrance_end(object);
		return;
	case 6:
		fat_goon_descent_start(object);
		return;
	case 8:
		fat_goon_descent_steps(object);
		return;
	case -94:
	case -78:
	case -52:
	case -24:
	case 10:
		vector_enemy_think(object, &ignored16, &ignored);
		return;
	case -92:
	case -76:
	case -50:
	case -22:
	case 12:
		vector_enemy_act(object, &ignored16, &ignored);
		return;
	case -90:
	case -74:
	case -48:
	case -20:
	case 14:
		vector_enemy_react(object, &ignored16, &ignored);
		return;
	case -88:
	case -72:
	case -46:
	case -18:
	case 16:
		vector_enemy_climb(object, &ignored16, &ignored);
		return;
	case 18:
		fat_goon_descent_fall(object);
		return;
	case 20:
		fat_goon_descent_land(object);
		return;
	case -14:
	case -10:
	case -6:
	case -2:
		enemy_set_knock_direction(object, OBJECT(steps), zero, negative);
		return;
	}
}

/* When its wait runs out, shows the fat goon and starts it moving by its direction and speed. */
void fat_goon_delayed_appear(struct object *object)
{
	uint16_t heading = 0;
	uint8_t appear_wait = 0, action_step = 0;
	uint16_t direction_and_speed = 0;

	appear_wait = object->fat_goon_delayed.appear_wait;
	object->fat_goon_delayed.appear_wait = appear_wait - 1u;
	if (appear_wait != 1u)
		return;
	object->flags = 0x80u;
	direction_and_speed = (((uint32_t)object->fat_goon_delayed.direction << 8u) | object->fat_goon_delayed.speed);
	heading = direction_and_speed;
	vector_set_speed_by_direction(object, heading);
	action_step = object->action_step;
	object->action_step = action_step + 1u;
}

/* Sets up the fat goon coming down from far away, small and high, with the balloon it will let go of. */
void fat_goon_descent_start(struct object *object)
{
	uint32_t slot_found = 0;
	uint16_t descent_start = 0, ignored16 = 0, ignored16_2 = 0;
	struct object *carried_object = NULL;
	uint8_t parameter = 0, state = 0;
	uint16_t first_x = 0, x_speed = 0;

	fat_goon_setup(object);
	leftover_y = fat_goon_descent_child_ADDRESS;
	vector_spawn_child(object, &ignored16, &carried_object, &ignored16_2, &slot_found);
	if (slot_found == 0u)
	{
		object->timer = 0u;
		object->parameter = 0u;
		object->state = 2u;
		return;
	}
	object->fat_goon.carried_object = ADDRESS(carried_object);
	object->animation = 0xAFu;
	object->timer = 0x68u;
	parameter = object->parameter;
	descent_start = fat_goon_descent_starts_ADDRESS + (int8_t)(((uint32_t)parameter << 1) << 1);
	first_x = DESCENT_START(descent_start)->x;
	object->x = first_x;
	object->y = 0x60u;
	object->z = 0xE0u;
	x_speed = DESCENT_START(descent_start)->x_speed;
	object->x_speed = x_speed;
	object->y_speed = 0x100;
	object->z_speed = -0x200;
	object->floor_z = 0u;
	object->zoom_x = 0x10u;
	object->zoom_y = 0x10u;
	object->parameter = 0u;
	state = object->state;
	object->state = state + 1u;
}

/* Runs the descending fat goon's steps by its substep, facing its target. */
void fat_goon_descent_steps(struct object *object)
{
	uint32_t zero = 0, negative = 0;
	uint16_t steps = 0;
	uint32_t ignored = 0;
	uint8_t action_step = 0, step_offset = 0;

	steps = fat_goon_descent_step_handlers_ADDRESS;
	action_step = object->action_step;
	step_offset = (uint32_t)action_step << 1;
	negative = step_offset >> 7;
	zero = step_offset == 0u;
	switch ((int8_t)step_offset)
	{
	case 0:
		fat_goon_descent_fall(object);
		break;
	case 2:
		fat_goon_descent_land(object);
		break;
	case -120:
	case -16:
		fat_goon_reach_ground(object);
		break;
	case -118:
	case -14:
		fat_goon_entrance_end(object);
		break;
	case -112:
	case -96:
	case -70:
	case -42:
	case -8:
		vector_enemy_think(object, &steps, &ignored);
		break;
	case -110:
	case -94:
	case -68:
	case -40:
	case -6:
		vector_enemy_act(object, &steps, &ignored);
		break;
	case -108:
	case -92:
	case -66:
	case -38:
	case -4:
		vector_enemy_react(object, &steps, &ignored);
		break;
	case -106:
	case -90:
	case -64:
	case -36:
	case -2:
		vector_enemy_climb(object, &steps, &ignored);
		break;
	case -32:
	case -28:
	case -24:
	case -20:
		enemy_set_knock_direction(object, OBJECT(steps), zero, negative);
		break;
	case -18:
		fat_goon_delayed_appear(object);
		break;
	case -12:
		fat_goon_descent_start(object);
		break;
	case -10:
		fat_goon_descent_steps(object);
		break;
	}
	vector_face_direction(object);
}

/* Grows the fat goon as it comes nearer, and after its time lets the balloon go. */
void fat_goon_descent_fall(struct object *object)
{
	uint32_t negative = 0;
	uint8_t cell = 0, new_zoom_x = 0, new_zoom_y = 0;
	uint16_t floor_cell = 0;
	struct object *balloon = NULL;
	uint8_t timer = 0, action_step = 0;
	uint16_t zoom_x = 0, bigger_zoom = 0;
	struct object *carried_object = NULL;
	uint32_t zoom_x_halfword = 0;

	floor_cell = 0u;
	vector_floor_at_offset(object, &floor_cell, &negative);
	cell = (uint8_t)(floor_cell >> 8);
	if ((int8_t)cell >= 0)
		object->floor_z = (object->floor_z & 0xFF00u) | ((((cell & 0xFu) << 1) << 1) << 1 & 0xFFu);
	zoom_x = (((uint32_t)object->zoom_x << 8u) | object->zoom_y);
	bigger_zoom = zoom_x + 0x101u;
	new_zoom_y = (uint8_t)bigger_zoom;
	new_zoom_x = (uint8_t)(bigger_zoom >> 8);
	if ((uint16_t)(((uint32_t)new_zoom_x << 8) | (new_zoom_y & 0xFFu)) <= 0x4040u)
	{
		zoom_x_halfword = ((uint32_t)new_zoom_x << 8) | (new_zoom_y & 0xFFu);
		object->zoom_x = (uint8_t)(zoom_x_halfword >> 8u);
		object->zoom_y = (uint8_t)zoom_x_halfword;
		object->flags = 0x98u;
	}
	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->y_speed = 0;
		carried_object = OBJECT(object->fat_goon.carried_object);
		balloon = carried_object;
		balloon->state = 2u;
		object->flags = 0xC8u;
		object->animation = 0xA8u;
		action_step = object->action_step;
		object->action_step = action_step + 1u;
	}
	vector_check_landing(object);
}

/* Falls to the floor, then faces the nearest player and lets the fat goon fight. */
void fat_goon_descent_land(struct object *object)
{
	uint32_t landed = 0;
	uint16_t d = 0, heading = 0;
	struct object *player = NULL;
	uint8_t target_direction = 0;

	vector_apply_gravity(object, &d, &landed);
	if (landed == 0u)
		return;
	player = vector_choose_nearest_player(object);
	vector_measure_target(object, player);
	target_direction = object->target_direction;
	heading = (d & 0xFFu) | ((uint32_t)target_direction << 8);
	vector_set_walk_speed_by_direction(object, heading);
	vector_face_direction(object);
	object->state = 2u;
	object->timer = 0u;
}

/* Sets up the fat goon coming in from a side of the cemetery, walking in. */
void fat_goon_jump_in_start(struct object *object)
{
	uint8_t parameter = 0, parameter_2 = 0, state = 0;
	uint16_t first_x = 0, goon_x = 0, x_speed = 0, scroll_z_speed = 0;

	parameter = object->parameter;
	first_x = fat_goon_jump_in_xs[(int8_t)((uint8_t)((uint32_t)parameter << 1)) / 2];
	object->x = first_x;
	parameter_2 = object->parameter;
	if ((int8_t)parameter_2 < 0)
		object->vitality = 1u;
	object->parameter = 0u;
	fat_goon_puncher_setup(object);
	object->flags = 0x80u;
	object->attributes = 0x20u;
	object->animation = 0x90u;
	object->x_speed = 0x200;
	goon_x = object->x;
	if (goon_x >= 0xE0u)
	{
		x_speed = object->x_speed;
		object->x_speed = 0u - x_speed;
	}
	state = object->state;
	object->state = state + 1u;
	face_movement(object);
	scroll_z_speed = ram.cemetery_scroll_speed;
	object->z_speed = scroll_z_speed;
}

/* Runs the steps of the fat goon jumping in, by its substep. */
void fat_goon_jump_in_steps(struct object *object)
{
	uint16_t ignored16 = 0;
	uint32_t ignored = 0;
	uint8_t action_step = 0;

	action_step = object->action_step;
	switch ((int8_t)(uint8_t)((uint32_t)action_step << 1))
	{
	case 0:
		fat_goon_jump_in_jump(object);
		return;
	case 2:
		fat_goon_jump_in_land(object);
		return;
	case 4:
		fat_goon_from_below_start(object);
		return;
	case 6:
		fat_goon_from_below_steps(object);
		return;
	case -12:
	case 8:
		vector_enemy_think(object, &ignored16, &ignored);
		return;
	case -10:
	case 10:
		vector_enemy_act(object, &ignored16, &ignored);
		return;
	case -8:
	case 12:
		enemy_react_with_pits(object);
		return;
	case -6:
	case 14:
		vector_enemy_climb(object, &ignored16, &ignored);
		return;
	}
}

/* Walks in until there is floor ahead, then jumps onto it. */
void fat_goon_jump_in_jump(struct object *object)
{
	uint32_t negative = 0;
	uint8_t cell = 0;
	uint16_t floor_cell = 0;
	uint8_t attributes = 0, action_step = 0;
	uint16_t scroll_z_speed = 0;

	vector_floor_ahead_x(object, &floor_cell, &negative);
	cell = (uint8_t)(floor_cell >> 8);
	ram.priority_bits = cell;
	object->floor_cell = cell;
	if ((int8_t)cell < 0)
	{
		scroll_z_speed = ram.cemetery_scroll_speed;
		object->z_speed = scroll_z_speed;
		return;
	}
	object->floor_z = (object->floor_z & 0xFF00u) | ((((cell & 0xFu) << 1) << 1) << 1 & 0xFFu);
	ram.priority_bits &= 0x30u;
	attributes = object->attributes;
	object->attributes = attributes & 0xC0u;
	object->z_speed = 0x400;
	object->flags = 0x88u;
	object->animation = 0x84u;
	action_step = object->action_step;
	object->action_step = action_step + 1u;
}

/* Lands, then finds the nearest player and fights. */
void fat_goon_jump_in_land(struct object *object)
{
	uint32_t landed = 0;
	uint16_t ignored16 = 0;

	vector_apply_gravity(object, &ignored16, &landed);
	if (landed == 0u)
		return;
	object->flags = 0xC0u;
	vector_choose_nearest_player(object);
	object->state = 2u;
}

/* Sets up the fat goon under the cemetery's floor, at the x its spawn's state picks. */
void fat_goon_from_below_start(struct object *object)
{
	uint8_t parameter = 0, attributes = 0, state = 0;
	uint16_t first_x = 0, goon_x = 0, scroll_z_speed = 0;

	parameter = object->parameter;
	first_x = fat_goon_from_below_xs[(int8_t)((uint8_t)((uint32_t)parameter << 1)) / 2];
	object->x = first_x;
	object->parameter = 0u;
	object->z = 0xFF80u;
	fat_goon_grabber_setup(object);
	object->flags = 0x80u;
	object->attributes = 0x20u;
	object->animation = 0x86u;
	object->floor_z = 0u;
	goon_x = object->x;
	if (goon_x >= 0xE0u)
	{
		attributes = object->attributes;
		object->attributes = attributes | 0x40u;
	}
	scroll_z_speed = ram.cemetery_scroll_speed;
	object->z_speed = scroll_z_speed;
	state = object->state;
	object->state = state + 1u;
}

/* Runs the steps of the fat goon coming up from below, by its substep. */
void fat_goon_from_below_steps(struct object *object)
{
	uint8_t action_step = 0;

	action_step = object->action_step;
	switch ((int8_t)(uint8_t)((uint32_t)action_step << 1))
	{
	case 0:
		fat_goon_from_below_rise(object);
		return;
	case 2:
		fat_goon_from_below_land(object);
		return;
	case 4:
		cleared_wave_start(object);
		return;
	case 6:
		cleared_wave_wait(object);
		return;
	}
}

/* Rises until out of the floor, then jumps out forward. */
void fat_goon_from_below_rise(struct object *object)
{
	uint8_t z_high = 0, z_low = 0;
	uint8_t attributes = 0, attributes_2 = 0, action_step = 0;
	uint16_t z = 0, scroll_z_speed = 0, x_speed = 0;

	z = object->z;
	z_low = (uint8_t)z;
	z_high = (uint8_t)(z >> 8);
	if ((int16_t)z < 0 || (uint16_t)(((uint32_t)z_high << 8) | (z_low & 0xFFu)) < 0u)
	{
		scroll_z_speed = ram.cemetery_scroll_speed;
		object->z_speed = scroll_z_speed;
		return;
	}
	attributes = object->attributes;
	object->attributes = (attributes & 0xCFu) | 0x10u;
	object->z_speed = 0x400;
	object->x_speed = 0x200;
	attributes_2 = object->attributes;
	if ((attributes_2 & 0x40u) != 0u)
	{
		x_speed = object->x_speed;
		object->x_speed = 0u - x_speed;
	}
	object->flags = 0x88u;
	object->animation = 0x84u;
	action_step = object->action_step;
	object->action_step = action_step + 1u;
}

/* Lands, then finds the nearest player and fights. */
void fat_goon_from_below_land(struct object *object)
{
	uint32_t landed = 0;
	uint16_t ignored16 = 0;

	vector_apply_gravity(object, &ignored16, &landed);
	if (landed == 0u)
		return;
	object->flags = 0xC0u;
	vector_choose_nearest_player(object);
	object->state = 2u;
}
