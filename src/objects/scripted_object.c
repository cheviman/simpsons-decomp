/**
 *    Name:        objects/scripted_object.c
 *    Description: the object that runs a script of commands (types E8, E9, 2A)
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Runs a scripted object: moves it, then runs its script's commands until one waits */
uint16_t scripted_object(struct object *object, uint16_t left_in_u)
{
	bool L_03DC18 = false;
	uint32_t no_floor = 0;
	uint8_t floor_height = 0, floor_value = 0, landing_height = 0, landing_z_high = 0, landing_z_low = 0, wait_x_high = 0, wait_x_low = 0, x_high = 0, x_low = 0, zoom = 0, zoom_bits = 0;
	uint16_t command_handlers = 0, floor_cell = 0, script_cursor = 0;
	uint8_t zoom_flags = 0, landing_floor = 0, wait = 0;
	uint16_t screen_x = 0, acceleration_x = 0, new_x_speed = 0, acceleration_y = 0, new_y_speed = 0, acceleration_z = 0, new_z_speed = 0, new_floor_z = 0, wait_x = 0, landing_z = 0, command_place = 0;

	screen_x = object->x;
	x_high = (uint8_t)(screen_x >> 8);
	x_low = (uint8_t)screen_x;
	if (!X_BETWEEN((uint16_t)(((uint32_t)x_high << 8) | x_low), PAST_LEFT(0x40), PAST_RIGHT(0x21)) || (int16_t)(((uint32_t)x_high << 8) | x_low) < PAST_LEFT(0x20))
	{
		object->flags = 0u;
		return left_in_u;
	}
	if (object->kind == 0u)
	{
		object->scripted_object.script = scripted_object_scripts[(int8_t)((uint8_t)((uint32_t)object->parameter << 1)) / 2];
		object->flags = 0x80u;
		object->scripted_object.landing_floor = -1;
		L_03DC18 = true;
	}
	if (!L_03DC18)
	{
		acceleration_x = object->scripted_object.acceleration_x;
		new_x_speed = acceleration_x + object->x_speed;
		object->x_speed = new_x_speed;
		acceleration_y = object->scripted_object.acceleration_y;
		new_y_speed = acceleration_y + object->y_speed;
		object->y_speed = new_y_speed;
		acceleration_z = object->scripted_object.acceleration_z;
		new_z_speed = acceleration_z + object->z_speed;
		object->z_speed = new_z_speed;
		zoom_flags = object->scripted_object.zoom_flags;
		zoom_bits = zoom_flags;
		if (zoom_flags != 0u)
		{
			object->flags |= zoom_bits;
			zoom = object->scripted_object.zoom_step + object->zoom_x;
			object->zoom_x = zoom;
			object->zoom_y = zoom;
		}
		vector_floor_ahead(object, &floor_cell, &no_floor);
		floor_value = (uint8_t)(floor_cell >> 8);
		floor_height = 0u;
		if ((int8_t)floor_value >= 0)
			floor_height = (((floor_value & 0xFu) << 1) << 1) << 1;
		new_floor_z = floor_height;
		object->floor_z = new_floor_z;
		wait_x = object->scripted_object.wait_x;
		wait_x_high = (uint8_t)(wait_x >> 8);
		wait_x_low = (uint8_t)wait_x;
		if (wait_x != 0u)
		{
			if ((int16_t)(((uint32_t)wait_x_high << 8) | wait_x_low) < (int16_t)object->x)
				return left_in_u;
			object->scripted_object.wait_x = 0u;
			L_03DC18 = true;
		}
		if (!L_03DC18)
		{
			landing_floor = object->scripted_object.landing_floor;
			landing_height = landing_floor;
			if ((int8_t)landing_floor >= 0)
			{
				left_in_u = object->z_speed;
				if ((int16_t)left_in_u > 0)
					return left_in_u;
				landing_z = (int8_t)landing_height;
				landing_z_high = (uint8_t)(landing_z >> 8);
				landing_z_low = (uint8_t)landing_z;
				if ((int16_t)(((uint32_t)landing_z_high << 8) | landing_z_low) < (int16_t)object->z)
					return left_in_u;
				object->z = ((uint32_t)landing_z_high << 8) | landing_z_low;
				object->scripted_object.landing_floor = -1;
				object->x_speed = 0;
				object->y_speed = 0;
				object->z_speed = 0;
				object->scripted_object.acceleration_x = 0;
				object->scripted_object.acceleration_y = 0;
				object->scripted_object.acceleration_z = 0;
				L_03DC18 = true;
			}
			if (!L_03DC18)
			{
				wait = object->scripted_object.wait;
				object->scripted_object.wait = wait - 1u;
				if (wait != 1u)
					return left_in_u;
			}
		}
	}
	command_place = object->scripted_object.script;
	leftover_y = command_place + 1u;
	command_handlers = scripted_object_commands_ADDRESS;
	switch ((int8_t)(uint8_t)((uint32_t)SCRIPT_COMMAND(command_place) << 1))
	{
	case 0:
		return scripted_object_set_attributes(object);
	case 2:
		script_cursor = (uint16_t)leftover_y;
		scripted_object_wait(object, script_cursor);
		return command_handlers;
	case 4:
		scripted_object_end(object);
		return command_handlers;
	case 6:
		return scripted_object_set_kind(object);
	case 8:
		return scripted_object_set_animation(object);
	case 10:
		return scripted_object_set_place(object);
	case 12:
		return scripted_object_set_speeds(object);
	case 14:
		return scripted_object_set_accelerations(object);
	case 16:
		return scripted_object_toggle_airborne(object);
	case 18:
		return scripted_object_set_shadow(object);
	case 20:
		script_cursor = (uint16_t)leftover_y;
		scripted_object_wait_landing(object, script_cursor);
		return command_handlers;
	case 22:
		return scripted_object_play_sound(object);
	case 24:
		return scripted_object_set_zoom(object);
	case 26:
		return scripted_object_set_zoom_step(object);
	case 28:
		return scripted_object_stop(object);
	case 30:
		script_cursor = (uint16_t)leftover_y;
		scripted_object_wait_x(object, script_cursor);
		return command_handlers;
	}
	unreachable();
}

/* Command 00: its sprite attributes (field 09) */
uint16_t scripted_object_set_attributes(struct object *object)
{
	uint16_t command_handlers = 0, script_cursor = 0;
	uint16_t operand_place = 0, command_place = 0;

	for (;;)
	{
		operand_place = leftover_y;
		script_cursor = operand_place + 1u;
		object->attributes = SCRIPT_COMMAND(operand_place);
		command_place = script_cursor;
		script_cursor = command_place + 1u;
		leftover_y = script_cursor;
		command_handlers = scripted_object_commands_ADDRESS;
		switch ((int8_t)(uint8_t)((uint32_t)SCRIPT_COMMAND(command_place) << 1))
		{
		case 0:
			continue;
		case 2:
			scripted_object_wait(object, script_cursor);
			return command_handlers;
		case 4:
			scripted_object_end(object);
			return command_handlers;
		case 6:
			return scripted_object_set_kind(object);
		case 8:
			return scripted_object_set_animation(object);
		case 10:
			return scripted_object_set_place(object);
		case 12:
			return scripted_object_set_speeds(object);
		case 14:
			return scripted_object_set_accelerations(object);
		case 16:
			return scripted_object_toggle_airborne(object);
		case 18:
			return scripted_object_set_shadow(object);
		case 20:
			scripted_object_wait_landing(object, script_cursor);
			return command_handlers;
		case 22:
			return scripted_object_play_sound(object);
		case 24:
			return scripted_object_set_zoom(object);
		case 26:
			return scripted_object_set_zoom_step(object);
		case 28:
			return scripted_object_stop(object);
		case 30:
			break;
		}
		break;
	}
	scripted_object_wait_x(object, script_cursor);
	return command_handlers;
}

/* Command 01: waits that many frames */
void scripted_object_wait(struct object *object, uint16_t script_cursor)
{
	uint16_t script = 0;
	uint16_t operand_place = 0;

	operand_place = script_cursor;
	script = operand_place + 1u;
	object->scripted_object.wait = SCRIPT_OPERAND(operand_place);
	object->scripted_object.script = script;
	leftover_y = script;
}

/* Command 02: removes the object */
void scripted_object_end(struct object *object)
{
	object->flags = 0u;
}

/* Command 03: its kind and animation */
uint16_t scripted_object_set_kind(struct object *object)
{
	uint16_t command_handlers = 0, script_cursor = 0;
	uint16_t operand_place = 0, kind_with_animation = 0, command_place = 0;

	for (;;)
	{
		operand_place = leftover_y;
		script_cursor = operand_place + 2u;
		kind_with_animation = SCRIPT_COMMAND_16(operand_place);
		object->kind = (uint8_t)(kind_with_animation >> 8u);
		object->animation = (uint8_t)kind_with_animation;
		command_place = script_cursor;
		script_cursor = command_place + 1u;
		leftover_y = script_cursor;
		command_handlers = scripted_object_commands_ADDRESS;
		switch ((int8_t)(uint8_t)((uint32_t)SCRIPT_COMMAND(command_place) << 1))
		{
		case 0:
			return scripted_object_set_attributes(object);
		case 2:
			scripted_object_wait(object, script_cursor);
			return command_handlers;
		case 4:
			scripted_object_end(object);
			return command_handlers;
		case 6:
			continue;
		case 8:
			return scripted_object_set_animation(object);
		case 10:
			return scripted_object_set_place(object);
		case 12:
			return scripted_object_set_speeds(object);
		case 14:
			return scripted_object_set_accelerations(object);
		case 16:
			return scripted_object_toggle_airborne(object);
		case 18:
			return scripted_object_set_shadow(object);
		case 20:
			scripted_object_wait_landing(object, script_cursor);
			return command_handlers;
		case 22:
			return scripted_object_play_sound(object);
		case 24:
			return scripted_object_set_zoom(object);
		case 26:
			return scripted_object_set_zoom_step(object);
		case 28:
			return scripted_object_stop(object);
		case 30:
			break;
		}
		break;
	}
	scripted_object_wait_x(object, script_cursor);
	return command_handlers;
}

/* Command 04: its animation */
uint16_t scripted_object_set_animation(struct object *object)
{
	uint16_t command_handlers = 0, script_cursor = 0;
	uint16_t operand_place = 0, command_place = 0;

	for (;;)
	{
		operand_place = leftover_y;
		script_cursor = operand_place + 1u;
		object->animation = SCRIPT_COMMAND(operand_place);
		command_place = script_cursor;
		script_cursor = command_place + 1u;
		leftover_y = script_cursor;
		command_handlers = scripted_object_commands_ADDRESS;
		switch ((int8_t)(uint8_t)((uint32_t)SCRIPT_COMMAND(command_place) << 1))
		{
		case 0:
			return scripted_object_set_attributes(object);
		case 2:
			scripted_object_wait(object, script_cursor);
			return command_handlers;
		case 4:
			scripted_object_end(object);
			return command_handlers;
		case 6:
			return scripted_object_set_kind(object);
		case 8:
			continue;
		case 10:
			return scripted_object_set_place(object);
		case 12:
			return scripted_object_set_speeds(object);
		case 14:
			return scripted_object_set_accelerations(object);
		case 16:
			return scripted_object_toggle_airborne(object);
		case 18:
			return scripted_object_set_shadow(object);
		case 20:
			scripted_object_wait_landing(object, script_cursor);
			return command_handlers;
		case 22:
			return scripted_object_play_sound(object);
		case 24:
			return scripted_object_set_zoom(object);
		case 26:
			return scripted_object_set_zoom_step(object);
		case 28:
			return scripted_object_stop(object);
		case 30:
			break;
		}
		break;
	}
	scripted_object_wait_x(object, script_cursor);
	return command_handlers;
}

/* Command 05: its place, y from the camera's */
uint16_t scripted_object_set_place(struct object *object)
{
	uint16_t command_handlers = 0, script_cursor = 0;
	uint16_t x_place = 0, y_place = 0, z_place = 0, command_place = 0;

	for (;;)
	{
		x_place = leftover_y;
		object->x = SCRIPT_COMMAND_16(x_place);
		y_place = x_place + 2u;
		object->y = SCRIPT_COMMAND_16(y_place) + ram.camera_y;
		z_place = y_place + 2u;
		script_cursor = z_place + 2u;
		object->z = SCRIPT_COMMAND_16(z_place);
		command_place = script_cursor;
		script_cursor = command_place + 1u;
		leftover_y = script_cursor;
		command_handlers = scripted_object_commands_ADDRESS;
		switch ((int8_t)(uint8_t)((uint32_t)SCRIPT_COMMAND(command_place) << 1))
		{
		case 0:
			return scripted_object_set_attributes(object);
		case 2:
			scripted_object_wait(object, script_cursor);
			return command_handlers;
		case 4:
			scripted_object_end(object);
			return command_handlers;
		case 6:
			return scripted_object_set_kind(object);
		case 8:
			return scripted_object_set_animation(object);
		case 10:
			continue;
		case 12:
			return scripted_object_set_speeds(object);
		case 14:
			return scripted_object_set_accelerations(object);
		case 16:
			return scripted_object_toggle_airborne(object);
		case 18:
			return scripted_object_set_shadow(object);
		case 20:
			scripted_object_wait_landing(object, script_cursor);
			return command_handlers;
		case 22:
			return scripted_object_play_sound(object);
		case 24:
			return scripted_object_set_zoom(object);
		case 26:
			return scripted_object_set_zoom_step(object);
		case 28:
			return scripted_object_stop(object);
		case 30:
			break;
		}
		break;
	}
	scripted_object_wait_x(object, script_cursor);
	return command_handlers;
}

/* Command 06: its three speeds */
uint16_t scripted_object_set_speeds(struct object *object)
{
	uint16_t command_handlers = 0, script_cursor = 0;
	uint16_t x_speed_place = 0, y_speed_place = 0, z_speed_place = 0, command_place = 0;

	for (;;)
	{
		x_speed_place = leftover_y;
		object->x_speed = SCRIPT_COMMAND_16(x_speed_place);
		y_speed_place = x_speed_place + 2u;
		object->y_speed = SCRIPT_COMMAND_16(y_speed_place);
		z_speed_place = y_speed_place + 2u;
		script_cursor = z_speed_place + 2u;
		object->z_speed = SCRIPT_COMMAND_16(z_speed_place);
		command_place = script_cursor;
		script_cursor = command_place + 1u;
		leftover_y = script_cursor;
		command_handlers = scripted_object_commands_ADDRESS;
		switch ((int8_t)(uint8_t)((uint32_t)SCRIPT_COMMAND(command_place) << 1))
		{
		case 0:
			return scripted_object_set_attributes(object);
		case 2:
			scripted_object_wait(object, script_cursor);
			return command_handlers;
		case 4:
			scripted_object_end(object);
			return command_handlers;
		case 6:
			return scripted_object_set_kind(object);
		case 8:
			return scripted_object_set_animation(object);
		case 10:
			return scripted_object_set_place(object);
		case 12:
			continue;
		case 14:
			return scripted_object_set_accelerations(object);
		case 16:
			return scripted_object_toggle_airborne(object);
		case 18:
			return scripted_object_set_shadow(object);
		case 20:
			scripted_object_wait_landing(object, script_cursor);
			return command_handlers;
		case 22:
			return scripted_object_play_sound(object);
		case 24:
			return scripted_object_set_zoom(object);
		case 26:
			return scripted_object_set_zoom_step(object);
		case 28:
			return scripted_object_stop(object);
		case 30:
			break;
		}
		break;
	}
	scripted_object_wait_x(object, script_cursor);
	return command_handlers;
}

/* Command 07: what is added to its speeds each frame */
uint16_t scripted_object_set_accelerations(struct object *object)
{
	uint16_t command_handlers = 0, script_cursor = 0;
	uint16_t x_acceleration_place = 0, y_acceleration_place = 0, z_acceleration_place = 0, command_place = 0;

	for (;;)
	{
		x_acceleration_place = leftover_y;
		object->scripted_object.acceleration_x = SCRIPT_COMMAND_16(x_acceleration_place);
		y_acceleration_place = x_acceleration_place + 2u;
		object->scripted_object.acceleration_y = SCRIPT_COMMAND_16(y_acceleration_place);
		z_acceleration_place = y_acceleration_place + 2u;
		script_cursor = z_acceleration_place + 2u;
		object->scripted_object.acceleration_z = SCRIPT_COMMAND_16(z_acceleration_place);
		command_place = script_cursor;
		script_cursor = command_place + 1u;
		leftover_y = script_cursor;
		command_handlers = scripted_object_commands_ADDRESS;
		switch ((int8_t)(uint8_t)((uint32_t)SCRIPT_COMMAND(command_place) << 1))
		{
		case 0:
			return scripted_object_set_attributes(object);
		case 2:
			scripted_object_wait(object, script_cursor);
			return command_handlers;
		case 4:
			scripted_object_end(object);
			return command_handlers;
		case 6:
			return scripted_object_set_kind(object);
		case 8:
			return scripted_object_set_animation(object);
		case 10:
			return scripted_object_set_place(object);
		case 12:
			return scripted_object_set_speeds(object);
		case 14:
			continue;
		case 16:
			return scripted_object_toggle_airborne(object);
		case 18:
			return scripted_object_set_shadow(object);
		case 20:
			scripted_object_wait_landing(object, script_cursor);
			return command_handlers;
		case 22:
			return scripted_object_play_sound(object);
		case 24:
			return scripted_object_set_zoom(object);
		case 26:
			return scripted_object_set_zoom_step(object);
		case 28:
			return scripted_object_stop(object);
		case 30:
			break;
		}
		break;
	}
	scripted_object_wait_x(object, script_cursor);
	return command_handlers;
}

/* Command 08: flips the in-the-air bit of its flags */
uint16_t scripted_object_toggle_airborne(struct object *object)
{
	uint16_t command_handlers = 0, script_cursor = 0;
	uint16_t command_place = 0;

	for (;;)
	{
		script_cursor = leftover_y;
		object->flags ^= 8u;
		command_place = script_cursor;
		script_cursor = command_place + 1u;
		leftover_y = script_cursor;
		command_handlers = scripted_object_commands_ADDRESS;
		switch ((int8_t)(uint8_t)((uint32_t)SCRIPT_COMMAND(command_place) << 1))
		{
		case 0:
			return scripted_object_set_attributes(object);
		case 2:
			scripted_object_wait(object, script_cursor);
			return command_handlers;
		case 4:
			scripted_object_end(object);
			return command_handlers;
		case 6:
			return scripted_object_set_kind(object);
		case 8:
			return scripted_object_set_animation(object);
		case 10:
			return scripted_object_set_place(object);
		case 12:
			return scripted_object_set_speeds(object);
		case 14:
			return scripted_object_set_accelerations(object);
		case 16:
			continue;
		case 18:
			return scripted_object_set_shadow(object);
		case 20:
			scripted_object_wait_landing(object, script_cursor);
			return command_handlers;
		case 22:
			return scripted_object_play_sound(object);
		case 24:
			return scripted_object_set_zoom(object);
		case 26:
			return scripted_object_set_zoom_step(object);
		case 28:
			return scripted_object_stop(object);
		case 30:
			break;
		}
		break;
	}
	scripted_object_wait_x(object, script_cursor);
	return command_handlers;
}

/* Command 09: its field 5B (the shadow it shows) */
uint16_t scripted_object_set_shadow(struct object *object)
{
	uint16_t command_handlers = 0, script_cursor = 0;
	uint16_t operand_place = 0, command_place = 0;

	for (;;)
	{
		operand_place = leftover_y;
		script_cursor = operand_place + 1u;
		object->shadow_player = SCRIPT_COMMAND(operand_place);
		command_place = script_cursor;
		script_cursor = command_place + 1u;
		leftover_y = script_cursor;
		command_handlers = scripted_object_commands_ADDRESS;
		switch ((int8_t)(uint8_t)((uint32_t)SCRIPT_COMMAND(command_place) << 1))
		{
		case 0:
			return scripted_object_set_attributes(object);
		case 2:
			scripted_object_wait(object, script_cursor);
			return command_handlers;
		case 4:
			scripted_object_end(object);
			return command_handlers;
		case 6:
			return scripted_object_set_kind(object);
		case 8:
			return scripted_object_set_animation(object);
		case 10:
			return scripted_object_set_place(object);
		case 12:
			return scripted_object_set_speeds(object);
		case 14:
			return scripted_object_set_accelerations(object);
		case 16:
			return scripted_object_toggle_airborne(object);
		case 18:
			continue;
		case 20:
			scripted_object_wait_landing(object, script_cursor);
			return command_handlers;
		case 22:
			return scripted_object_play_sound(object);
		case 24:
			return scripted_object_set_zoom(object);
		case 26:
			return scripted_object_set_zoom_step(object);
		case 28:
			return scripted_object_stop(object);
		case 30:
			break;
		}
		break;
	}
	scripted_object_wait_x(object, script_cursor);
	return command_handlers;
}

/* Command 0A: waits until it falls to that floor height */
void scripted_object_wait_landing(struct object *object, uint16_t script_cursor)
{
	uint16_t script = 0;
	uint16_t operand_place = 0;

	operand_place = script_cursor;
	script = operand_place + 1u;
	object->scripted_object.landing_floor = SCRIPT_OPERAND(operand_place);
	object->scripted_object.script = script;
	leftover_y = script;
}

/* Command 0B: queues a sound command, unless its field 30 is negative */
uint16_t scripted_object_play_sound(struct object *object)
{
	uint8_t sound = 0, sound_argument = 0;
	uint16_t command = 0, command_handlers = 0, script_cursor = 0;
	uint16_t saved_script_cursor = 0;
	uint16_t operand_place = 0, sound_word = 0, command_place = 0;

	for (;;)
	{
		operand_place = leftover_y;
		script_cursor = operand_place + 2u;
		sound_word = SCRIPT_COMMAND_16(operand_place);
		sound_argument = (uint8_t)sound_word;
		sound = (uint8_t)(sound_word >> 8);
		if ((int8_t)object->parameter >= 0)
		{
			saved_script_cursor = script_cursor;
			command = (sound_argument & 0xFFu) | ((uint32_t)sound << 8);
			vector_queue_sound(command);
			script_cursor = saved_script_cursor;
		}
		command_place = script_cursor;
		script_cursor = command_place + 1u;
		leftover_y = script_cursor;
		command_handlers = scripted_object_commands_ADDRESS;
		switch ((int8_t)(uint8_t)((uint32_t)SCRIPT_COMMAND(command_place) << 1))
		{
		case 0:
			return scripted_object_set_attributes(object);
		case 2:
			scripted_object_wait(object, script_cursor);
			return command_handlers;
		case 4:
			scripted_object_end(object);
			return command_handlers;
		case 6:
			return scripted_object_set_kind(object);
		case 8:
			return scripted_object_set_animation(object);
		case 10:
			return scripted_object_set_place(object);
		case 12:
			return scripted_object_set_speeds(object);
		case 14:
			return scripted_object_set_accelerations(object);
		case 16:
			return scripted_object_toggle_airborne(object);
		case 18:
			return scripted_object_set_shadow(object);
		case 20:
			scripted_object_wait_landing(object, script_cursor);
			return command_handlers;
		case 22:
			continue;
		case 24:
			return scripted_object_set_zoom(object);
		case 26:
			return scripted_object_set_zoom_step(object);
		case 28:
			return scripted_object_stop(object);
		case 30:
			break;
		}
		break;
	}
	scripted_object_wait_x(object, script_cursor);
	return command_handlers;
}

/* Command 0C: its zoom, and starts or stops it growing */
uint16_t scripted_object_set_zoom(struct object *object)
{
	uint8_t zoom = 0;
	uint16_t command_handlers = 0, script_cursor = 0;
	uint16_t operand_place = 0, command_place = 0;

	for (;;)
	{
		operand_place = leftover_y;
		script_cursor = operand_place + 1u;
		zoom = SCRIPT_COMMAND(operand_place);
		object->zoom_x = zoom;
		object->zoom_y = zoom;
		object->scripted_object.zoom_flags ^= 0x10u;
		command_place = script_cursor;
		script_cursor = command_place + 1u;
		leftover_y = script_cursor;
		command_handlers = scripted_object_commands_ADDRESS;
		switch ((int8_t)(uint8_t)((uint32_t)SCRIPT_COMMAND(command_place) << 1))
		{
		case 0:
			return scripted_object_set_attributes(object);
		case 2:
			scripted_object_wait(object, script_cursor);
			return command_handlers;
		case 4:
			scripted_object_end(object);
			return command_handlers;
		case 6:
			return scripted_object_set_kind(object);
		case 8:
			return scripted_object_set_animation(object);
		case 10:
			return scripted_object_set_place(object);
		case 12:
			return scripted_object_set_speeds(object);
		case 14:
			return scripted_object_set_accelerations(object);
		case 16:
			return scripted_object_toggle_airborne(object);
		case 18:
			return scripted_object_set_shadow(object);
		case 20:
			scripted_object_wait_landing(object, script_cursor);
			return command_handlers;
		case 22:
			return scripted_object_play_sound(object);
		case 24:
			continue;
		case 26:
			return scripted_object_set_zoom_step(object);
		case 28:
			return scripted_object_stop(object);
		case 30:
			break;
		}
		break;
	}
	scripted_object_wait_x(object, script_cursor);
	return command_handlers;
}

/* Command 0D: what its zoom grows by each frame */
uint16_t scripted_object_set_zoom_step(struct object *object)
{
	uint16_t command_handlers = 0, script_cursor = 0;
	uint16_t operand_place = 0, command_place = 0;

	for (;;)
	{
		operand_place = leftover_y;
		script_cursor = operand_place + 1u;
		object->scripted_object.zoom_step = SCRIPT_COMMAND(operand_place);
		command_place = script_cursor;
		script_cursor = command_place + 1u;
		leftover_y = script_cursor;
		command_handlers = scripted_object_commands_ADDRESS;
		switch ((int8_t)(uint8_t)((uint32_t)SCRIPT_COMMAND(command_place) << 1))
		{
		case 0:
			return scripted_object_set_attributes(object);
		case 2:
			scripted_object_wait(object, script_cursor);
			return command_handlers;
		case 4:
			scripted_object_end(object);
			return command_handlers;
		case 6:
			return scripted_object_set_kind(object);
		case 8:
			return scripted_object_set_animation(object);
		case 10:
			return scripted_object_set_place(object);
		case 12:
			return scripted_object_set_speeds(object);
		case 14:
			return scripted_object_set_accelerations(object);
		case 16:
			return scripted_object_toggle_airborne(object);
		case 18:
			return scripted_object_set_shadow(object);
		case 20:
			scripted_object_wait_landing(object, script_cursor);
			return command_handlers;
		case 22:
			return scripted_object_play_sound(object);
		case 24:
			return scripted_object_set_zoom(object);
		case 26:
			continue;
		case 28:
			return scripted_object_stop(object);
		case 30:
			break;
		}
		break;
	}
	scripted_object_wait_x(object, script_cursor);
	return command_handlers;
}

/* Command 0E: stops it */
uint16_t scripted_object_stop(struct object *object)
{
	uint16_t command_handlers = 0, script_cursor = 0;
	uint16_t command_place = 0;

	for (;;)
	{
		script_cursor = leftover_y;
		object->x_speed = 0;
		object->y_speed = 0;
		object->z_speed = 0;
		object->scripted_object.acceleration_x = 0;
		object->scripted_object.acceleration_y = 0;
		object->scripted_object.acceleration_z = 0;
		command_place = script_cursor;
		script_cursor = command_place + 1u;
		leftover_y = script_cursor;
		command_handlers = scripted_object_commands_ADDRESS;
		switch ((int8_t)(uint8_t)((uint32_t)SCRIPT_COMMAND(command_place) << 1))
		{
		case 0:
			return scripted_object_set_attributes(object);
		case 2:
			scripted_object_wait(object, script_cursor);
			return command_handlers;
		case 4:
			scripted_object_end(object);
			return command_handlers;
		case 6:
			return scripted_object_set_kind(object);
		case 8:
			return scripted_object_set_animation(object);
		case 10:
			return scripted_object_set_place(object);
		case 12:
			return scripted_object_set_speeds(object);
		case 14:
			return scripted_object_set_accelerations(object);
		case 16:
			return scripted_object_toggle_airborne(object);
		case 18:
			return scripted_object_set_shadow(object);
		case 20:
			scripted_object_wait_landing(object, script_cursor);
			return command_handlers;
		case 22:
			return scripted_object_play_sound(object);
		case 24:
			return scripted_object_set_zoom(object);
		case 26:
			return scripted_object_set_zoom_step(object);
		case 28:
			continue;
		case 30:
			break;
		}
		break;
	}
	scripted_object_wait_x(object, script_cursor);
	return command_handlers;
}

/* Command 0F: waits until its x reaches that place */
void scripted_object_wait_x(struct object *object, uint16_t script_cursor)
{
	uint16_t script = 0;
	uint16_t operand_place = 0;

	operand_place = script_cursor;
	script = operand_place + 2u;
	object->scripted_object.wait_x = SCRIPT_OPERAND_16(operand_place);
	object->scripted_object.script = script;
	leftover_y = script;
}
