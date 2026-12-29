/**
 *    Name:        scenes/story_actor.c
 *    Description: the story actor and its script's operations
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Runs a story actor: starts its script, walks it, and when its wait is over runs its operations */
void story_actor_run(struct object **p_object, struct object **p_operations)
{
	struct object *object = *p_object;
	uint32_t no_floor = 0;
	uint8_t actor_flags = 0, attributes = 0, camera_wait_high = 0, camera_wait_low = 0, cell_value = 0, direction = 0, fill_high = 0, fill_low = 0, height_high = 0, kind = 0, margin = 0, press_bonus = 0, screen_x_high = 0, screen_x_low = 0, script_number = 0, x_wait_high = 0, x_wait_low = 0, z = 0;
	uint16_t cell = 0, command = 0, direction_offset = 0, heading = 0, player_fields = 0, script = 0;
	struct object *awaited = NULL, *parent = NULL;
	uint8_t kept_low = 0, kept_high = 0, saved_script_number = 0;
	uint8_t flags = 0, press_step = 0, press_wait_left = 0, awaited_height = 0, wait_left = 0;
	uint16_t negative_margin = 0, reach_centre = 0, centre_x = 0, reach_left = 0, centre_x_again = 0, reach_right = 0, actor_y = 0, reach_top = 0, actor_y_again = 0, reach_bottom = 0, x_speed_now = 0, old_x_speed = 0, new_x_speed = 0, old_y_speed = 0, new_y_speed = 0, old_z_speed = 0, new_z_speed = 0, push_x = 0, push_y = 0, awaited_actor = 0, awaited_camera_x = 0, controls_offset = 0, pressed_controls = 0, awaited_x = 0, awaited_screen_x = 0, stop_x = 0;
	struct object *walk_target = NULL;

	flags = object->flags;
	actor_flags = flags;
	if (flags != 0u)
	{
		if (actor_flags == 4u)
		{
			object->flags = 0x80u;
			object->zoom_x = 0u;
			object->zoom_y = 0u;
			object->x_speed = 0;
			object->y_speed = 0;
			object->z_speed = 0;
			parent = OBJECT(object->parent);
			kept_high = ADDRESS(object) >> 8;
			kept_low = (uint8_t)ADDRESS(object);
			saved_script_number = object->story_actor.script_number;
			fill_high = 0u;
			fill_low = 0u;
			object = OBJECT(ADDRESS(object) + 0x28u);
			*p_operations = OBJECT(0x18u);
			while (ADDRESS(*p_operations) != 0u)
			{
				mem_write8(ADDRESS(object), fill_high);
				mem_write8(ADDRESS(object) + 1u, fill_low);
				object = OBJECT(ADDRESS(object) + 2u);
				(*p_operations) = OBJECT(ADDRESS((*p_operations)) - 1u);
			}
			script_number = saved_script_number;
			object = OBJECT(((uint32_t)kept_high << 8) | kept_low);
			object->story_actor.script_number = script_number;
			object->parent = ADDRESS(parent);
			object->story_actor.child_actor_11 &= 0xFF00u;
			object->story_actor.wait = 1u;
			object->story_actor.script = story_scripts[script_number & 0x7Fu];
		}
	}
	else
	{
		if (object != OBJECT_NUMBER(32))
			return;
		object->flags = 0x80u;
		object->zoom_x = 0u;
		object->zoom_y = 0u;
		object->x_speed = 0;
		object->y_speed = 0;
		object->z_speed = 0;
		parent = OBJECT(object->parent);
		kept_high = ADDRESS(object) >> 8;
		kept_low = (uint8_t)ADDRESS(object);
		saved_script_number = object->story_actor.script_number;
		fill_high = 0u;
		fill_low = 0u;
		object = OBJECT(ADDRESS(object) + 0x28u);
		*p_operations = OBJECT(0x18u);
		while (ADDRESS(*p_operations) != 0u)
		{
			mem_write8(ADDRESS(object), fill_high);
			mem_write8(ADDRESS(object) + 1u, fill_low);
			object = OBJECT(ADDRESS(object) + 2u);
			(*p_operations) = OBJECT(ADDRESS((*p_operations)) - 1u);
		}
		script_number = saved_script_number;
		object = OBJECT(((uint32_t)kept_high << 8) | kept_low);
		object->story_actor.script_number = script_number;
		object->parent = ADDRESS(parent);
		object->story_actor.child_actor_11 &= 0xFF00u;
		object->story_actor.wait = 1u;
		object->story_actor.script = story_scripts[script_number & 0x7Fu];
	}
	if (object != OBJECT_NUMBER(32))
	{
		walk_target = OBJECT(object->story_actor.script_target);
		*p_operations = walk_target;
		if (ADDRESS(walk_target) != 0u)
		{
			ram.actor_reach = object->box_width;
			negative_margin = (int8_t)(0u - object->story_actor.target_margin);
			reach_centre = negative_margin + object->x;
			ram.actor_reach_centre_x = reach_centre;
			centre_x = ram.actor_reach_centre_x;
			reach_left = centre_x - ram.actor_reach;
			if ((int16_t)reach_left < (int16_t)(*p_operations)->x)
			{
				centre_x_again = ram.actor_reach_centre_x;
				reach_right = centre_x_again + ram.actor_reach;
				if ((int16_t)(*p_operations)->x < (int16_t)reach_right)
				{
					ram.actor_reach = object->box_depth;
					actor_y = object->y;
					reach_top = actor_y - ram.actor_reach;
					if ((int16_t)reach_top < (int16_t)(*p_operations)->y)
					{
						actor_y_again = object->y;
						reach_bottom = actor_y_again + ram.actor_reach;
						if ((int16_t)(*p_operations)->y < (int16_t)reach_bottom)
						{
							object->x_speed = 0;
							object->y_speed = 0;
							object->z_speed = 0;
							object->story_actor.script_target = 0u;
							object->animation_flags |= 0x40u;
							object->story_actor.script_target = 0u;
							script = object->story_actor.script;
							*p_object = object;
							story_actor_next_operation(script, p_object, p_operations);
							return;
						}
					}
				}
			}
			margin = object->story_actor.target_margin;
			kind = object->kind;
			if (kind <= 3u)
			{
				kept_low = (int8_t)object->story_actor.target_margin >> 1;
				margin = (uint32_t)kind * margin - object->story_actor.target_margin - kept_low;
			}
			direction_offset = margin;
			direction_offset = vector_direction_to_offset(object, *p_operations, direction_offset);
			direction = (uint8_t)(direction_offset >> 8);
			heading = ((uint32_t)direction << 8) | object->story_actor.walk_speed;
			vector_set_speed_by_direction(object, heading);
			if ((object->story_actor.script_flags & 1u) == 0u)
			{
				attributes = object->attributes & 0xBFu;
				x_speed_now = object->x_speed;
				*p_operations = OBJECT(x_speed_now);
				if ((int16_t)x_speed_now < 0)
					attributes |= 0x40u;
				object->attributes = attributes;
			}
		}
		old_x_speed = object->x_speed;
		new_x_speed = old_x_speed + object->story_actor.acceleration_x;
		object->x_speed = new_x_speed;
		old_y_speed = object->y_speed;
		new_y_speed = old_y_speed + object->story_actor.acceleration_y;
		object->y_speed = new_y_speed;
		old_z_speed = object->z_speed;
		new_z_speed = old_z_speed + object->story_actor.acceleration_z;
		object->z_speed = new_z_speed;
	}
	else
	{
		object->y = ram.camera_y;
		push_x = object->story_actor.acceleration_x;
		ram.players_push_x = push_x;
		push_y = object->story_actor.acceleration_y;
		ram.players_push_y = push_y;
	}
	if ((object->story_actor.script_flags & 2u) != 0u && (ram.frame_count & 0xFu) == 0u)
	{
		command = 0x4A00u;
		vector_queue_sound(command);
	}
	if ((object->story_actor.script_flags & 4u) != 0u)
	{
		*p_operations = story_actor_finish_frame(object, *p_operations);
		*p_object = object;
		return;
	}
	awaited_actor = object->behaviour;
	awaited = OBJECT(awaited_actor);
	if (awaited_actor != 0u)
	{
		if ((uint8_t)awaited->target_dx != 1u)
		{
			*p_operations = story_actor_finish_frame(object, *p_operations);
			*p_object = object;
			return;
		}
		object->behaviour = 0u;
		object->story_actor.script_target = 0u;
		script = object->story_actor.script;
		*p_object = object;
		story_actor_next_operation(script, p_object, p_operations);
		return;
	}
	if (object->action_step != 0u)
	{
		if (ram.players_all_idle == 0u)
		{
			*p_operations = story_actor_finish_frame(object, *p_operations);
			*p_object = object;
			return;
		}
		object->action_step = 0u;
		kept_high = ADDRESS(object) >> 8;
		kept_low = (uint8_t)ADDRESS(object);
		player_fields = 0x4A68u;
		story_clear_player(player_fields);
		player_fields = 0x4B28u;
		story_clear_player(player_fields);
		player_fields = 0x4BE8u;
		story_clear_player(player_fields);
		player_fields = 0x4CA8u;
		*p_operations = OBJECT(story_clear_player(player_fields));
		object = OBJECT(((uint32_t)kept_high << 8) | kept_low);
		object->story_actor.script_target = 0u;
		script = object->story_actor.script;
		*p_object = object;
		story_actor_next_operation(script, p_object, p_operations);
		return;
	}
	awaited_camera_x = object->story_actor.camera_wait;
	camera_wait_high = (uint8_t)(awaited_camera_x >> 8);
	camera_wait_low = (uint8_t)awaited_camera_x;
	if (awaited_camera_x != 0u)
	{
		if ((int16_t)ram.camera_x <= (int16_t)(((uint32_t)camera_wait_high << 8) | camera_wait_low))
		{
			*p_operations = story_actor_finish_frame(object, *p_operations);
			*p_object = object;
			return;
		}
		object->story_actor.camera_wait = 0u;
		object->story_actor.script_target = 0u;
		script = object->story_actor.script;
		*p_object = object;
		story_actor_next_operation(script, p_object, p_operations);
		return;
	}
	if ((object->story_actor.script_flags & 0x10u) != 0u)
	{
		controls_offset = 4u * object->kind;
		pressed_controls = controls_offset + (ADDRESS(&ram.player_controls) + 0x2u);
		kept_low = pressed_controls;
		kept_high = pressed_controls >> 8;
		*p_operations = OBJECT(((uint32_t)kept_high << 8) | kept_low);
		if (PLAYER_INPUT(ADDRESS(*p_operations))->now != 0u)
		{
			press_step = object->attack;
			press_bonus = press_step;
			if (press_step != 0u)
			{
				press_bonus--;
				object->attack = press_bonus;
				press_bonus += object->damage;
				if (press_bonus <= 0xE0u)
					object->damage = press_bonus;
			}
		}
		press_wait_left = object->damage;
		object->damage = press_wait_left - 1u;
		if (press_wait_left != 1u)
		{
			*p_operations = story_actor_finish_frame(object, *p_operations);
			*p_object = object;
			return;
		}
		object->story_actor.script_flags &= 0xEFu;
		object->story_actor.script_target = 0u;
		script = object->story_actor.script;
		*p_object = object;
		story_actor_next_operation(script, p_object, p_operations);
		return;
	}
	awaited_height = object->story_actor.landing_height;
	z = awaited_height;
	if (awaited_height != 0u)
	{
		height_high = 0u;
		if ((int16_t)z < (int16_t)object->z)
		{
			*p_operations = story_actor_finish_frame(object, *p_operations);
			*p_object = object;
			return;
		}
		object->z = ((uint32_t)height_high << 8) | (uint8_t)(z - 1u);
		object->z_fraction = 0u;
		object->story_actor.landing_height = 0u;
		object->story_actor.script_target = 0u;
		script = object->story_actor.script;
		*p_object = object;
		story_actor_next_operation(script, p_object, p_operations);
		return;
	}
	awaited_x = object->story_actor.x_wait;
	x_wait_high = (uint8_t)(awaited_x >> 8);
	x_wait_low = (uint8_t)awaited_x;
	if (awaited_x != 0u)
	{
		awaited_screen_x = (((uint32_t)x_wait_high << 8) | x_wait_low) - ram.camera_x;
		screen_x_high = (uint8_t)(awaited_screen_x >> 8);
		screen_x_low = (uint8_t)awaited_screen_x;
		if ((int16_t)object->x < (int16_t)(((uint32_t)screen_x_high << 8) | screen_x_low))
		{
			*p_operations = story_actor_finish_frame(object, *p_operations);
			*p_object = object;
			return;
		}
		stop_x = (((uint32_t)screen_x_high << 8) | screen_x_low) - 1u;
		object->x = stop_x;
		object->x_fraction = 0u;
		object->story_actor.x_wait = 0u;
		object->story_actor.script_target = 0u;
		script = object->story_actor.script;
		*p_object = object;
		story_actor_next_operation(script, p_object, p_operations);
		return;
	}
	if ((object->zoom_x | object->zoom_y) == 0u)
	{
		wait_left = object->story_actor.wait;
		object->story_actor.wait = wait_left - 1u;
		if (wait_left != 1u)
		{
			*p_operations = story_actor_finish_frame(object, *p_operations);
			*p_object = object;
			return;
		}
		object->story_actor.script_target = 0u;
		script = object->story_actor.script;
		*p_object = object;
		story_actor_next_operation(script, p_object, p_operations);
		return;
	}
	vector_floor_ahead(object, &cell, &no_floor);
	cell_value = (uint8_t)(cell >> 8);
	if ((cell_value & 0xFu) != object->zoom_y)
	{
		*p_operations = story_actor_finish_frame(object, *p_operations);
		*p_object = object;
		return;
	}
	object->zoom_x = 0u;
	object->zoom_y = 0u;
	object->story_actor.script_target = 0u;
	script = object->story_actor.script;
	*p_object = object;
	story_actor_next_operation(script, p_object, p_operations);
}

/* Clears a player's fields from 28 on, as a story hands the players back */
uint16_t story_clear_player(uint16_t fields)
{
	uint16_t count = 0, fill = 0;

	fill = 0u;
	count = 0x2Fu;
	while (count != 0u)
	{
		mem_write8(fields, fill >> 8);
		fields++;
		count--;
	}
	return count;
}

/* Runs its script's next operation; FF ends it */
void story_actor_next_operation(uint16_t script, struct object **p_object, struct object **p_operations)
{
	uint8_t operation = 0;
	uint16_t operation_at = 0;

	operation_at = script;
	script = operation_at + 1u;
	operation = STORY_OPERATION(operation_at)->operation;
	if (operation == 0xFFu)
	{
		*p_operations = story_actor_remove(*p_object, *p_operations);
		return;
	}
	*p_operations = OBJECT(story_actor_operations_ADDRESS);
	switch ((int8_t)(uint8_t)((uint32_t)operation << 1))
	{
	case 0:
		story_actor_set_kind(script, p_object, p_operations);
		return;
	case 2:
		story_actor_set_animation(script, p_object, p_operations);
		return;
	case 4:
		story_actor_set_place(script, p_object, p_operations);
		return;
	case 6:
		story_actor_set_speeds(script, p_object, p_operations);
		return;
	case 8:
		story_actor_set_accelerations(script, p_object, p_operations);
		return;
	case 10:
		story_actor_walk_to(script, p_object, p_operations);
		return;
	case 12:
		leftover_y = script;
		story_actor_put_in(p_object, p_operations);
		return;
	case 14:
		*p_operations = story_actor_wait(*p_object, script, *p_operations);
		return;
	case 16:
		story_actor_set_accelerations_xy(script, p_object, p_operations);
		return;
	case 18:
		story_actor_line_up_players(script, p_object, p_operations);
		return;
	case 20:
		story_actor_set_hit_box(script, p_object, p_operations);
		return;
	case 22:
		story_actor_play_sound(script, p_object, p_operations);
		return;
	case 24:
		*p_operations = story_actor_halt(*p_object, script, *p_operations);
		return;
	case 26:
		story_actor_set_attributes(script, p_object, p_operations);
		return;
	case 28:
		story_actor_toggle_airborne(script, p_object, p_operations);
		return;
	case 30:
		story_actor_walk_to_partner(script, p_object, p_operations);
		return;
	case 32:
		*p_operations = story_actor_wait_for_object(*p_object, script);
		return;
	case 34:
		story_actor_wait_for_players(script, p_object, p_operations);
		return;
	case 36:
		story_actor_random_player_faces(script, p_object, p_operations);
		return;
	case 38:
		story_actor_set_players_animation(script, p_object, p_operations);
		return;
	case 40:
		story_actor_face_object(script, p_object, p_operations);
		return;
	case 42:
		*p_operations = story_actor_wait_for_height(*p_object, script, *p_operations);
		return;
	case 44:
		leftover_y = script;
		story_actor_put_in_child(p_object, p_operations);
		return;
	case 46:
		*p_operations = story_actor_wait_for_camera(*p_object, script, *p_operations);
		return;
	case 48:
		story_actor_set_variable(script, p_object, p_operations);
		return;
	case 50:
		story_actor_drop_players_held(script, p_object, p_operations);
		return;
	case 52:
		story_actor_walk_to_without_turning(script, p_object, p_operations);
		return;
	case 54:
		*p_operations = story_actor_wait_for_x(*p_object, script, *p_operations);
		return;
	case 56:
		story_actor_place_players(script, p_object, p_operations);
		return;
	case 58:
		story_actor_start_absent_players(script, p_object, p_operations);
		return;
	case 60:
		story_actor_play_kind_sound(script, p_object, p_operations);
		return;
	case 62:
		*p_operations = story_actor_wait_for_floor(*p_object, script, *p_operations);
		return;
	case 64:
		story_actor_play_sound_if_player(script, p_object, p_operations);
		return;
	case 66:
		story_actor_player_speaks(script, p_object, p_operations);
		return;
	case 68:
		story_actor_toggle_repeat_sound(script, p_object, p_operations);
		return;
	case 70:
		story_actor_toggle_flag_08(script, p_object, p_operations);
		return;
	case 72:
		*p_operations = story_actor_wait_or_presses(*p_object, script, *p_operations);
		return;
	case 74:
		story_actor_stop(script, p_object, p_operations);
		return;
	}
}

/* Operation 00: its kind and animation */
void story_actor_set_kind(uint16_t script, struct object **p_object, struct object **p_operations)
{
	uint16_t kind_at = 0;

	kind_at = script;
	script = kind_at + 2u;
	(*p_object)->kind = STORY_KIND_OPERANDS(kind_at)->kind;
	(*p_object)->animation = STORY_KIND_OPERANDS(kind_at)->animation;
	story_actor_continue(script, p_object, p_operations);
}

/* Operation 01: its animation */
void story_actor_set_animation(uint16_t script, struct object **p_object, struct object **p_operations)
{
	uint16_t animation_at = 0;

	animation_at = script;
	script = animation_at + 1u;
	(*p_object)->animation = STORY_ANIMATION_OPERANDS(animation_at)->animation;
	story_actor_continue(script, p_object, p_operations);
}

/* Operation 02: its place */
void story_actor_set_place(uint16_t script, struct object **p_object, struct object **p_operations)
{
	struct object *object = *p_object;
	uint16_t x_at = 0, y_at = 0, z_at = 0;

	x_at = script;
	object->x = STORY_PLACE_OPERANDS(x_at)->x;
	y_at = x_at + 2u;
	object->y = STORY_PLACE_OPERANDS(y_at - 0x2u)->y;
	z_at = y_at + 2u;
	script = z_at + 2u;
	object->z = STORY_PLACE_OPERANDS(z_at - 0x4u)->z;
	*p_object = object;
	story_actor_continue(script, p_object, p_operations);
}

/* Operation 03: its speeds */
void story_actor_set_speeds(uint16_t script, struct object **p_object, struct object **p_operations)
{
	struct object *object = *p_object;
	uint16_t x_speed_at = 0, y_speed_at = 0, z_speed_at = 0;

	x_speed_at = script;
	object->x_speed = STORY_SPEED_OPERANDS(x_speed_at)->x_speed;
	y_speed_at = x_speed_at + 2u;
	object->y_speed = STORY_SPEED_OPERANDS(y_speed_at - 0x2u)->y_speed;
	z_speed_at = y_speed_at + 2u;
	script = z_speed_at + 2u;
	object->z_speed = STORY_SPEED_OPERANDS(z_speed_at - 0x4u)->z_speed;
	*p_object = object;
	story_actor_continue(script, p_object, p_operations);
}

/* Operation 04: what it adds to its speeds each frame */
void story_actor_set_accelerations(uint16_t script, struct object **p_object, struct object **p_operations)
{
	struct object *object = *p_object;
	uint16_t acceleration_x_at = 0, acceleration_y_at = 0, acceleration_z_at = 0;

	acceleration_x_at = script;
	object->story_actor.acceleration_x = STORY_ACCELERATION_OPERANDS(acceleration_x_at)->acceleration_x;
	acceleration_y_at = acceleration_x_at + 2u;
	object->story_actor.acceleration_y = STORY_ACCELERATION_OPERANDS(acceleration_y_at - 0x2u)->acceleration_y;
	acceleration_z_at = acceleration_y_at + 2u;
	script = acceleration_z_at + 2u;
	object->story_actor.acceleration_z = STORY_ACCELERATION_OPERANDS(acceleration_z_at - 0x4u)->acceleration_z;
	*p_object = object;
	story_actor_continue(script, p_object, p_operations);
}

/* Operation 1A: walks to an object without turning to face its way */
void story_actor_walk_to_without_turning(uint16_t script, struct object **p_object, struct object **p_operations)
{
	(*p_object)->story_actor.script_flags |= 1u;
	story_actor_walk_to_object_in(script, p_object, p_operations);
}

/* Operation 0F: walks to its partner object (60 after it) */
void story_actor_walk_to_partner(uint16_t script, struct object **p_object, struct object **p_operations)
{
	struct object *target = NULL;
	struct object *actor_as_number = NULL;

	actor_as_number = *p_object;
	target = AFTER(actor_as_number, 1);
	story_actor_set_target(script, target, p_object, p_operations);
}

/* Operation 05: walks to an object, facing its way */
void story_actor_walk_to(uint16_t script, struct object **p_object, struct object **p_operations)
{
	(*p_object)->story_actor.script_flags &= ~1u;
	story_actor_walk_to_object_in(script, p_object, p_operations);
}

/* Takes as its target the object a variable named in the script holds */
void story_actor_walk_to_object_in(uint16_t script, struct object **p_object, struct object **p_target_address)
{
	struct object *object_2 = NULL;
	uint16_t variable_at = 0;

	variable_at = script;
	script = variable_at + 2u;
	*p_target_address = OBJECT(STORY_VARIABLE_OPERANDS(variable_at)->variable);
	object_2 = OBJECT(OBJECT_VARIABLE(ADDRESS(*p_target_address))->object);
	story_actor_set_target(script, object_2, p_object, p_target_address);
}

/* Its target, how far before it to stop, and its speed */
void story_actor_set_target(uint16_t script, struct object *target, struct object **p_object, struct object **p_operations)
{
	struct object *object = *p_object;
	uint16_t margin_and_speed = 0;
	uint16_t margin_at = 0;

	object->story_actor.script_target = ADDRESS(target);
	margin_at = script;
	script = margin_at + 2u;
	margin_and_speed = (((uint32_t)STORY_TARGET_OPERANDS(margin_at)->margin << 8u) | STORY_TARGET_OPERANDS(margin_at)->walk_speed);
	object->story_actor.target_margin = (uint8_t)(margin_and_speed >> 8u);
	object->story_actor.walk_speed = (uint8_t)margin_and_speed;
	*p_object = object;
	story_actor_continue(script, p_object, p_operations);
}

/* Operation 06: puts in the players, their partners, or a child actor it keeps */
void story_actor_put_in(struct object **p_actor, struct object **p_object)
{
	uint32_t none_left = 0, slot_found = 0;
	uint8_t put_kind = 0;
	uint16_t ignored16 = 0, ignored16_2 = 0, script = 0;
	struct object *player = NULL;
	struct object *saved_actor_or_script = NULL;
	uint8_t slots_left = 0, partners_left = 0, present_bits = 0;
	uint16_t dx_at = 0, offset_dx = 0, child_x = 0, dy_at = 0, offset_dy = 0, child_y = 0, dz_at = 0, child_z = 0, state_at = 0;

	script = leftover_y;
	put_kind = CHILD_OBJECT(script)->list;
	if (put_kind != 4u)
	{
		if (put_kind != 5u)
		{
			saved_actor_or_script = OBJECT(script);
			vector_spawn_child(*p_actor, &ignored16, p_object, &ignored16_2, &slot_found);
			script = ADDRESS(saved_actor_or_script) + 8u;
			if (slot_found == 0u)
			{
				story_actor_continue(script, p_actor, p_object);
				return;
			}
			if (CHILD_OBJECT(script - 0x8u)->list == 2u)
			{
				story_actor_continue(script, p_actor, p_object);
				return;
			}
			ram.story_players_left = 0xBu;
			saved_actor_or_script = *p_actor;
			*p_actor = OBJECT(ADDRESS(*p_actor) + 0x43u);
			do
			{
				if (mem_read16(ADDRESS(*p_actor)) == 0u)
				{
					mem_write16(ADDRESS(*p_actor), ADDRESS(*p_object));
					break;
				}
				*p_actor = OBJECT(ADDRESS(*p_actor) + 2u);
				slots_left = ram.story_players_left;
				ram.story_players_left = slots_left - 1u;
			} while (slots_left != 1u);
			*p_actor = saved_actor_or_script;
			story_actor_continue(script, p_actor, p_object);
			return;
		}
		ram.story_players_left = 4u;
		*p_object = OBJECT_NUMBER(1);
		for (;;)
		{
			if ((*p_object)->flags != 0u)
			{
				*p_object = AFTER(*p_object, 2);
				partners_left = ram.story_players_left;
				ram.story_players_left = partners_left - 1u;
				if (partners_left == 1u)
					break;
				continue;
			}
			(*p_object)->flags = 4u;
			dx_at = script;
			offset_dx = CHILD_OBJECT(dx_at)->dx;
			child_x = offset_dx + (*p_actor)->x;
			(*p_object)->x = child_x;
			dy_at = dx_at + 2u;
			offset_dy = CHILD_OBJECT(dy_at - 0x2u)->dy;
			child_y = offset_dy + (*p_actor)->y;
			(*p_object)->y = child_y;
			dz_at = dy_at + 2u;
			child_z = CHILD_OBJECT(dz_at - 0x4u)->dz + (*p_actor)->z;
			(*p_object)->z = child_z;
			state_at = dz_at + 2u;
			script = state_at + 2u;
			(*p_object)->parameter = CHILD_OBJECT(state_at - 0x6u)->state;
			story_actor_continue(script, p_actor, p_object);
			return;
		}
		script += 8u;
		story_actor_continue(script, p_actor, p_object);
		return;
	}
	ram.story_player_bits = ram.players_present;
	saved_actor_or_script = *p_actor;
	player = story_first_player();
	do
	{
		AFTER(player, 1)->flags = 0u;
		present_bits = ram.story_player_bits;
		ram.story_player_bits = present_bits >> 1;
		if (present_bits & 1u)
			player->flags = 4u;
		player->parameter = CHILD_OBJECT(script)->state;
		player->kind = 4u - ram.story_players_left + CHILD_OBJECT(script)->type;
		story_next_player(&player, &none_left);
	} while (none_left == 0u);
	*p_actor = saved_actor_or_script;
	script += 8u;
	story_actor_continue(script, p_actor, p_object);
}

/* Operation 07: waits that many frames */
struct object *story_actor_wait(struct object *object, uint16_t script, struct object *operations)
{
	uint16_t wait_at = 0;

	wait_at = script;
	object->story_actor.wait = STORY_WAIT_OPERANDS(wait_at)->wait;
	object->story_actor.script = wait_at + 1u;
	return story_actor_finish_frame(object, operations);
}

/* Operation 08: what it adds to its x and y speeds */
void story_actor_set_accelerations_xy(uint16_t script, struct object **p_object, struct object **p_operations)
{
	uint16_t acceleration_x_at = 0, acceleration_y_at = 0;

	acceleration_x_at = script;
	(*p_object)->story_actor.acceleration_x = STORY_ACCELERATION_XY_OPERANDS(acceleration_x_at)->acceleration_x;
	acceleration_y_at = acceleration_x_at + 2u;
	script = acceleration_y_at + 2u;
	(*p_object)->story_actor.acceleration_y = STORY_ACCELERATION_XY_OPERANDS(acceleration_y_at - 0x2u)->acceleration_y;
	story_actor_continue(script, p_object, p_operations);
}

/* Operation 09: lines the four players up in a random order */
void story_actor_line_up_players(uint16_t script, struct object **p_object, struct object **p_line_offsets)
{
	uint32_t none_left = 0;
	uint8_t offset_high = 0, offset_low = 0;
	uint16_t line_offsets = 0;
	struct object *player = NULL;
	struct object *saved_actor = NULL;
	uint8_t x_step = 0;
	uint16_t back_product = 0, back_offset = 0, forward_offset = 0, player_x = 0, line_y = 0, order_at = 0, z_offset = 0, player_z = 0;

	line_offsets = player_line_up_orders_ADDRESS + (ram.random_number & 0xCu);
	saved_actor = *p_object;
	player = story_first_player();
	do
	{
		offset_low = 4u - ram.story_players_left;
		x_step = STORY_LINE_UP_OPERANDS(script)->x_step;
		offset_high = x_step;
		if ((int8_t)x_step < 0)
		{
			back_product = (uint32_t)(uint8_t)(0u - offset_high) * offset_low;
			back_offset = 0u - back_product;
			offset_high = (uint8_t)(back_offset >> 8);
			offset_low = (uint8_t)back_offset;
		}
		else
		{
			forward_offset = (uint32_t)offset_high * offset_low;
			offset_high = (uint8_t)(forward_offset >> 8);
			offset_low = (uint8_t)forward_offset;
		}
		player_x = (((uint32_t)offset_high << 8) | offset_low) + STORY_LINE_UP_OPERANDS(script)->x;
		player->x = player_x;
		line_y = STORY_LINE_UP_OPERANDS(script)->y;
		player->y = line_y;
		order_at = line_offsets;
		line_offsets = order_at + 1u;
		z_offset = (uint32_t)STORY_LINE_UP_OPERANDS(script)->z_step * LINE_UP_ORDER(order_at);
		player_z = z_offset + STORY_LINE_UP_OPERANDS(script)->z;
		player->z = player_z;
		story_next_player(&player, &none_left);
	} while (none_left == 0u);
	*p_object = saved_actor;
	script += 8u;
	*p_line_offsets = OBJECT(line_offsets);
	story_actor_continue(script, p_object, p_line_offsets);
}

/* Operation 0A: a hit box */
void story_actor_set_hit_box(uint16_t script, struct object **p_object, struct object **p_operations)
{
	struct object *object = *p_object;
	uint16_t box_at = 0, width_and_depth = 0, height_at = 0;

	object->flags |= 0x40u;
	box_at = script;
	width_and_depth = (((uint32_t)STORY_HIT_BOX_OPERANDS(box_at)->width << 8u) | STORY_HIT_BOX_OPERANDS(box_at)->depth);
	object->box_width = (uint8_t)(width_and_depth >> 8u);
	object->box_depth = (uint8_t)width_and_depth;
	height_at = box_at + 2u;
	script = height_at + 1u;
	object->box_height = STORY_HIT_BOX_OPERANDS(height_at - 0x2u)->height;
	*p_object = object;
	story_actor_continue(script, p_object, p_operations);
}

/* Operation 20: a sound, if that player's object is in use */
void story_actor_play_sound_if_player(uint16_t script, struct object **p_object, struct object **p_sound)
{
	uint16_t command = 0;
	uint8_t player_object_high = 0, player_object_low = 0;
	struct object *kept_word = NULL;
	uint8_t player_flags = 0;
	uint16_t sound_at = 0, player_at = 0, player_offset = 0, player_object = 0;

	sound_at = script;
	*p_sound = OBJECT(STORY_SOUND_IF_PLAYER_OPERANDS(sound_at)->sound);
	player_at = sound_at + 2u;
	script = player_at + 1u;
	player_offset = 0xC0u * STORY_SOUND_IF_PLAYER_OPERANDS(player_at - 0x2u)->player;
	player_object = player_offset + ADDRESS(OBJECT_NUMBER(0));
	kept_word = *p_object;
	player_object_high = player_object >> 8;
	player_object_low = player_object;
	player_flags = mem_read8(((uint32_t)player_object_high << 8) | player_object_low);
	*p_object = kept_word;
	if (player_flags == 0u)
	{
		story_actor_continue(script, p_object, p_sound);
		return;
	}
	kept_word = *p_sound;
	command = ADDRESS(kept_word);
	vector_queue_sound(command);
	story_actor_continue(script, p_object, p_sound);
}

/* Operation 1E: a sound command plus its kind (a character's voice) */
void story_actor_play_kind_sound(uint16_t script, struct object **p_object, struct object **p_operations)
{
	uint16_t command = 0;
	uint16_t command_at = 0, kind_command = 0;

	command_at = script;
	script = command_at + 2u;
	kind_command = (*p_object)->kind + STORY_SOUND_OPERANDS(command_at)->command;
	command = kind_command;
	vector_queue_sound(command);
	story_actor_continue(script, p_object, p_operations);
}

/* Operation 0B: a sound command */
void story_actor_play_sound(uint16_t script, struct object **p_object, struct object **p_operations)
{
	uint16_t command = 0;
	uint16_t command_at = 0;

	command_at = script;
	script = command_at + 2u;
	command = STORY_SOUND_OPERANDS(command_at)->command;
	vector_queue_sound(command);
	story_actor_continue(script, p_object, p_operations);
}

/* Operation 0C: stops its script for good */
struct object *story_actor_halt(struct object *object, uint16_t script, struct object *operations)
{
	object->story_actor.script_flags |= 4u;
	object->story_actor.script = script;
	return story_actor_finish_frame(object, operations);
}

/* Operation 0D: its sprite attributes, its animation restarted */
void story_actor_set_attributes(uint16_t script, struct object **p_object, struct object **p_operations)
{
	uint16_t attributes_at = 0;

	attributes_at = script;
	script = attributes_at + 1u;
	(*p_object)->attributes = STORY_ATTRIBUTES_OPERANDS(attributes_at)->attributes;
	(*p_object)->animation_flags |= 0x80u;
	story_actor_continue(script, p_object, p_operations);
}

/* Operation 0E: flips the in-the-air bit of its flags */
void story_actor_toggle_airborne(uint16_t script, struct object **p_object, struct object **p_operations)
{
	(*p_object)->flags ^= 8u;
	story_actor_continue(script, p_object, p_operations);
}

/* Operation 10: waits until the object a variable holds has its own wait (field 2D) down to 1 */
struct object *story_actor_wait_for_object(struct object *object, uint16_t script)
{
	struct object_variable *object_variable = NULL;
	uint16_t variable_at = 0;

	variable_at = script;
	object_variable = OBJECT_VARIABLE(STORY_VARIABLE_OPERANDS(variable_at)->variable);
	object->behaviour = object_variable->object;
	object->story_actor.script = variable_at + 2u;
	return story_actor_finish_frame(object, OBJECT(ADDRESS(object_variable)));
}

/* Operation 11: asks for the players and waits for them, then clears their fields */
void story_actor_wait_for_players(uint16_t script, struct object **p_object, struct object **p_operations)
{
	if (ram.players_all_idle != 0u)
	{
		story_actor_continue(script, p_object, p_operations);
		return;
	}
	(*p_object)->action_step = 1u;
	ram.players_stop_request = 1u;
	(*p_object)->story_actor.script = script;
	*p_operations = story_actor_finish_frame(*p_object, *p_operations);
}

/* Operation 12: a random player present takes an animation facing an object */
void story_actor_random_player_faces(uint16_t script, struct object **p_object, struct object **p_target_x)
{
	uint8_t attributes = 0;
	struct object *player = NULL;
	struct object *saved_actor = NULL;
	uint16_t animation_at = 0, variable_at = 0;

	saved_actor = *p_object;
	player = story_random_player();
	animation_at = script;
	player->animation = STORY_FACE_OPERANDS(animation_at)->animation;
	attributes = player->attributes & 0xBFu;
	variable_at = animation_at + 1u;
	script = variable_at + 2u;
	*p_target_x = OBJECT(OBJECT(OBJECT_VARIABLE(STORY_FACE_OPERANDS(variable_at - 0x1u)->variable)->object)->x);
	if ((int16_t)ADDRESS(*p_target_x) < (int16_t)player->x)
		attributes |= 0x40u;
	player->attributes = attributes;
	*p_object = saved_actor;
	story_actor_continue(script, p_object, p_target_x);
}

/* Operation 13: the players not in one animation take another */
void story_actor_set_players_animation(uint16_t script, struct object **p_object, struct object **p_operations)
{
	uint32_t none_left = 0;
	struct object *player = NULL;
	struct object *saved_actor = NULL;

	saved_actor = *p_object;
	player = story_first_player();
	do
	{
		if (player->flags == 0u && player->animation != STORY_PLAYERS_ANIMATION_OPERANDS(script)->when_animation)
			player->animation = STORY_PLAYERS_ANIMATION_OPERANDS(script)->new_animation;
		story_next_player(&player, &none_left);
	} while (none_left == 0u);
	*p_object = saved_actor;
	script += 2u;
	story_actor_continue(script, p_object, p_operations);
}

/* Operation 14: faces the object a variable holds */
void story_actor_face_object(uint16_t script, struct object **p_object, struct object **p_target_x)
{
	struct object *object = *p_object;
	uint8_t attributes = 0;
	uint16_t variable_at = 0;

	attributes = object->attributes & 0xBFu;
	variable_at = script;
	script = variable_at + 2u;
	*p_target_x = OBJECT(OBJECT(OBJECT_VARIABLE(STORY_VARIABLE_OPERANDS(variable_at)->variable)->object)->x);
	if ((int16_t)ADDRESS(*p_target_x) < (int16_t)object->x)
		attributes |= 0x40u;
	object->attributes = attributes;
	object->animation_flags |= 0x80u;
	*p_object = object;
	story_actor_continue(script, p_object, p_target_x);
}

/* Operation 15: waits until it is down to a height */
struct object *story_actor_wait_for_height(struct object *object, uint16_t script, struct object *operations)
{
	uint8_t landing_height = 0;
	uint16_t height_at = 0;

	height_at = script;
	landing_height = STORY_HEIGHT_OPERANDS(height_at)->height + 1u;
	object->story_actor.landing_height = landing_height;
	ram.players_stop_request = landing_height;
	object->story_actor.script = height_at + 1u;
	return story_actor_finish_frame(object, operations);
}

/* Operation 16: puts in a child actor it does not keep */
void story_actor_put_in_child(struct object **p_object, struct object **p_operations)
{
	uint32_t slot_found = 0;
	uint16_t ignored16 = 0, ignored16_2 = 0, script = 0;
	uint16_t saved_leftover_y = 0;

	saved_leftover_y = leftover_y;
	vector_spawn_child(*p_object, &ignored16, p_operations, &ignored16_2, &slot_found);
	script = saved_leftover_y + 8u;
	story_actor_continue(script, p_object, p_operations);
}

/* Operation 17: waits for the camera to reach an x */
struct object *story_actor_wait_for_camera(struct object *object, uint16_t script, struct object *operations)
{
	uint16_t camera_x_at = 0;

	camera_x_at = script;
	object->story_actor.camera_wait = STORY_CAMERA_OPERANDS(camera_x_at)->target_camera_x;
	object->story_actor.script = camera_x_at + 2u;
	return story_actor_finish_frame(object, operations);
}

/* Operation 18: writes a byte to a variable */
void story_actor_set_variable(uint16_t script, struct object **p_object, struct object **p_variable)
{
	uint16_t variable_at = 0, value_at = 0;

	variable_at = script;
	*p_variable = OBJECT(STORY_SET_VARIABLE_OPERANDS(variable_at)->variable);
	value_at = variable_at + 2u;
	script = value_at + 1u;
	BYTE_VARIABLE(ADDRESS(*p_variable))->value = STORY_SET_VARIABLE_OPERANDS(value_at - 0x2u)->value;
	story_actor_continue(script, p_object, p_variable);
}

/* Operation 19: the four players hold nothing any more, then the next operation. */
void story_actor_drop_players_held(uint16_t script, struct object **p_object, struct object **p_operations)
{
	OBJECT_NUMBER(0)->player.held = 0u;
	OBJECT_NUMBER(2)->player.held = 0u;
	OBJECT_NUMBER(4)->player.held = 0u;
	OBJECT_NUMBER(6)->player.held = 0u;
	story_actor_continue(script, p_object, p_operations);
}

/* Operation 1B: waits until it reaches an x on the screen */
struct object *story_actor_wait_for_x(struct object *object, uint16_t script, struct object *operations)
{
	uint16_t x_wait_at = 0;

	x_wait_at = script;
	object->story_actor.x_wait = STORY_X_OPERANDS(x_wait_at)->x + 1u;
	object->story_actor.script = x_wait_at + 2u;
	return story_actor_finish_frame(object, operations);
}

/* Operation 1C: puts the four players at steps from a place, and maybe shows them */
void story_actor_place_players(uint16_t script, struct object **p_object, struct object **p_places)
{
	uint32_t none_left = 0;
	struct object *player = NULL;
	struct object *saved_actor = NULL;
	uint16_t place_x_at = 0, place_y_at = 0, offset_x_at = 0, offset_y_at = 0, run_in_at = 0;

	place_x_at = script;
	ram.place_players_x = STORY_PLACE_PLAYERS_OPERANDS(place_x_at)->x;
	place_y_at = place_x_at + 2u;
	script = place_y_at + 2u;
	ram.place_players_y = STORY_PLACE_PLAYERS_OPERANDS(place_y_at - 0x2u)->y;
	saved_actor = *p_object;
	*p_places = OBJECT(story_player_place_offsets_ADDRESS);
	player = story_first_player();
	do
	{
		offset_x_at = ADDRESS(*p_places);
		player->x = STORY_PLAYER_OFFSET(offset_x_at)->x + ram.place_players_x;
		offset_y_at = offset_x_at + 2u;
		*p_places = OBJECT(offset_y_at + 2u);
		player->y = STORY_PLAYER_OFFSET(offset_y_at - 0x2u)->y + ram.place_players_y;
		story_next_player(&player, &none_left);
	} while (none_left == 0u);
	*p_object = saved_actor;
	run_in_at = script;
	script = run_in_at + 1u;
	if ((uint8_t)(STORY_PLACE_PLAYERS_OPERANDS(run_in_at)->x >> 8u) == 0u)
	{
		story_actor_continue(script, p_object, p_places);
		return;
	}
	OBJECT_NUMBER(0)->flags = 4u;
	OBJECT_NUMBER(2)->flags = 4u;
	OBJECT_NUMBER(4)->flags = 4u;
	OBJECT_NUMBER(6)->flags = 4u;
	story_actor_continue(script, p_object, p_places);
}

/* Operation 1D: the players not playing take one of four scripts at random */
void story_actor_start_absent_players(uint16_t script, struct object **p_object, struct object **p_absent_script)
{
	uint32_t none_left = 0;
	uint8_t playing = 0;
	struct object *player = NULL;
	struct object *saved_actor = NULL;
	uint8_t playing_bits = 0;

	*p_absent_script = OBJECT(story_scripts[64 + (ram.random_number & 6u) / 2u]);
	playing = ram.players_playing;
	saved_actor = *p_object;
	player = story_first_player();
	do
	{
		playing_bits = playing;
		playing = playing_bits >> 1;
		if ((playing_bits & 1u) == 0u)
		{
			player->target_dx = (player->target_dx & 0xFF00u) | 0x1u;
			player->target_dy = ADDRESS(*p_absent_script);
		}
		story_next_player(&player, &none_left);
	} while (none_left == 0u);
	*p_object = saved_actor;
	story_actor_continue(script, p_object, p_absent_script);
}

/* Operation 1F: waits until the floor under it is a given one */
struct object *story_actor_wait_for_floor(struct object *object, uint16_t script, struct object *operations)
{
	uint16_t floor_at = 0;

	floor_at = script;
	object->zoom_y = STORY_FLOOR_OPERANDS(floor_at)->floor;
	object->zoom_x = 1u;
	object->story_actor.script = floor_at + 1u;
	return story_actor_finish_frame(object, operations);
}

/* Operation 21: a random player present speaks the line, its balloon over it */
void story_actor_player_speaks(uint16_t script, struct object **p_object, struct object **p_operations)
{
	uint8_t parameter = 0, voice_high = 0, voice_low = 0;
	uint16_t command = 0;
	struct object *player = NULL;
	uint8_t saved_voice_high = 0, saved_voice_low = 0;
	struct object *saved_actor = NULL;
	uint16_t voice = 0, speaker_x = 0, speaker_y = 0, balloon_y = 0, z = 0, balloon_z = 0;
	uint32_t kind_halfword = 0;

	saved_actor = *p_object;
	player = story_random_player();
	voice = PLAYER_VOICE(script + (int8_t)((uint32_t)player->kind << 1));
	voice_high = (uint8_t)(voice >> 8);
	voice_low = (uint8_t)voice;
	if ((uint16_t)(((uint32_t)voice_high << 8) | voice_low) < 0x3F08u || (uint16_t)(((uint32_t)voice_high << 8) | voice_low) > 0x3F0Bu)
	{
		if ((uint16_t)(((uint32_t)voice_high << 8) | voice_low) < 0x3F14u || (uint16_t)(((uint32_t)voice_high << 8) | voice_low) > 0x3F17u)
		{
			command = ((uint32_t)voice_high << 8) | voice_low;
			vector_queue_sound(command);
			script += 8u;
			*p_object = saved_actor;
			story_actor_continue(script, p_object, p_operations);
			return;
		}
		saved_voice_high = voice_high;
		saved_voice_low = voice_low;
		kind_halfword = 0xB100u | (uint8_t)(player->kind - 0x6Cu);
		AFTER(player, 1)->kind = (uint8_t)(kind_halfword >> 8u);
		AFTER(player, 1)->animation = (uint8_t)kind_halfword;
		parameter = 0x13u;
	}
	else
	{
		saved_voice_high = voice_high;
		saved_voice_low = voice_low;
		parameter = 0x33u;
	}
	AFTER(player, 1)->parameter = parameter;
	AFTER(player, 1)->flags = 4u;
	speaker_x = player->x;
	AFTER(player, 1)->x = speaker_x;
	speaker_y = player->y;
	balloon_y = speaker_y - 2u;
	AFTER(player, 1)->y = balloon_y;
	z = player->z;
	balloon_z = z + 0x42u;
	AFTER(player, 1)->z = balloon_z;
	voice_high = saved_voice_high;
	voice_low = saved_voice_low;
	command = ((uint32_t)voice_high << 8) | voice_low;
	vector_queue_sound(command);
	script += 8u;
	*p_object = saved_actor;
	story_actor_continue(script, p_object, p_operations);
}

/* Operation 22: starts or stops sound 4A00 every 16 frames */
void story_actor_toggle_repeat_sound(uint16_t script, struct object **p_object, struct object **p_operations)
{
	(*p_object)->story_actor.script_flags ^= 2u;
	story_actor_continue(script, p_object, p_operations);
}

/* Operation 23: flips bit 3 of the actor's field 42, then the next operation. */
void story_actor_toggle_flag_08(uint16_t script, struct object **p_object, struct object **p_operations)
{
	(*p_object)->story_actor.script_flags ^= 8u;
	story_actor_continue(script, p_object, p_operations);
}

/* Operation 24: waits, its player's presses shortening the wait */
struct object *story_actor_wait_or_presses(struct object *object, uint16_t script, struct object *operations)
{
	uint16_t wait_at = 0, wait_and_step = 0;

	object->story_actor.script_flags |= 0x10u;
	wait_at = script;
	wait_and_step = (((uint32_t)STORY_WAIT_OR_PRESSES_OPERANDS(wait_at)->frames << 8u) | STORY_WAIT_OR_PRESSES_OPERANDS(wait_at)->step);
	object->damage = (uint8_t)(wait_and_step >> 8u);
	object->attack = (uint8_t)wait_and_step;
	object->story_actor.script = wait_at + 2u;
	return story_actor_finish_frame(object, operations);
}

/* Operation 25: stops it (speeds and accelerations cleared) */
void story_actor_stop(uint16_t script, struct object **p_object, struct object **p_operations)
{
	struct object *object = *p_object;

	object->x_speed = 0;
	object->y_speed = 0;
	object->z_speed = 0;
	object->story_actor.acceleration_x = 0;
	object->story_actor.acceleration_y = 0;
	object->story_actor.acceleration_z = 0;
	*p_object = object;
	story_actor_continue(script, p_object, p_operations);
}

/* Goes on to the next operation */
void story_actor_continue(uint16_t script, struct object **p_object, struct object **p_operations)
{
	story_actor_next_operation(script, p_object, p_operations);
}

/* Runs its children (and the players during a story), and removes it off the screen */
struct object *story_actor_finish_frame(struct object *object, struct object *operations)
{
	uint8_t actor_script = 0, count = 0;
	uint16_t x_now = 0, z_now = 0;
	struct story_child_slot *child_slot = NULL;
	uint8_t child_slots_left = 0;
	struct object *saved_actor = NULL;
	struct story_child_slot *saved_child_slot = NULL;
	uint8_t children_left = 0;
	struct object *slot_child = NULL;
	struct story_child_slot *child_slot_at = NULL;

	if ((int16_t)ADDRESS(object) < 0x4A40 || (int16_t)ADDRESS(object) > 0x4CE0)
	{
		count = 0xBu;
		saved_actor = object;
		child_slot = STORY_CHILD_SLOT(ADDRESS(object) + 0x43u);
		do
		{
			child_slots_left = count;
			child_slot_at = child_slot;
			child_slot = AFTER(child_slot_at, 1);
			slot_child = OBJECT(child_slot_at->child);
			object = slot_child;
			if (ADDRESS(slot_child) != 0u)
			{
				saved_child_slot = child_slot;
				story_actor_run(&object, &operations);
				child_slot = saved_child_slot;
			}
			children_left = child_slots_left;
			count = children_left - 1u;
		} while (children_left != 1u);
		object = saved_actor;
	}
	if (object == OBJECT_NUMBER(32) && ram.players_all_idle != 0u)
	{
		saved_actor = object;
		object = OBJECT_NUMBER(0);
		story_actor_run(&object, &operations);
		object = OBJECT_NUMBER(1);
		story_actor_run(&object, &operations);
		object = OBJECT_NUMBER(2);
		story_actor_run(&object, &operations);
		object = OBJECT_NUMBER(3);
		story_actor_run(&object, &operations);
		object = OBJECT_NUMBER(4);
		story_actor_run(&object, &operations);
		object = OBJECT_NUMBER(5);
		story_actor_run(&object, &operations);
		object = OBJECT_NUMBER(6);
		story_actor_run(&object, &operations);
		object = OBJECT_NUMBER(7);
		story_actor_run(&object, &operations);
		object = saved_actor;
	}
	if (object == OBJECT_NUMBER(32))
		return operations;
	actor_script = object->parameter;
	if (actor_script == 0x21u || actor_script == 0xDu)
		return operations;
	x_now = object->x;
	if ((int16_t)x_now < 0x190 && (int16_t)x_now >= 0)
	{
		z_now = object->z;
		if ((int16_t)z_now < 0x280 && (int16_t)z_now > -0x200)
			return operations;
	}
	return story_actor_remove(object, operations);
}

/* Removes the actor; the one at 5640 ends the story and hands the players back */
struct object *story_actor_remove(struct object *object, struct object *operations)
{
	uint32_t none_left = 0;
	uint8_t fill = 0;
	uint16_t count = 0, ignored16 = 0;
	struct object *parent = NULL, *player = NULL;
	struct story_child_slot *child_slot = NULL;
	struct object *saved_actor = NULL, *saved_player = NULL;
	uint8_t slots_left = 0;
	struct story_child_slot *child_slot_at = NULL;

	if (object == OBJECT_NUMBER(32))
	{
		ram.scene_running = 0u;
		ram.players_stop_request = 0u;
		ram.players_all_idle = 0u;
		ram.stage_kept_object = 0u;
		ram.stage_kept_object_2 = 0u;
		ram.unread_kept_word = 0u;
		ram.player_drop_x = 0u;
		object->flags = 0u;
		saved_actor = object;
		player = story_first_player();
		do
		{
			if (player->flags != 0u)
			{
				player->player.player_state = 0u;
				AFTER(player, 1)->player.player_state = 0u;
				AFTER(player, 1)->flags = 0u;
				player->attributes &= 0xBFu;
				player->x_speed = 0;
				player->y_speed = 0;
				player->z_speed = 0;
				saved_player = player;
				player = OBJECT(ADDRESS(player) + 0x1Cu);
				count = 0x3Du;
				fill = 0u;
				while (count != 0u)
				{
					mem_write8(ADDRESS(player), fill);
					player = OBJECT(ADDRESS(player) + 1u);
					count--;
				}
				player = saved_player;
				player->player.status |= 2u;
			}
			AFTER(player, 1)->flags = 0u;
			AFTER(player, 1)->player.player_state = 0u;
			player->kind = 4u - ram.story_players_left;
			story_next_player(&player, &none_left);
		} while (none_left == 0u);
		parent = saved_actor;
		story_actor_remove_children(&parent, &ignored16);
		return parent;
	}
	object->flags = 0u;
	child_slot = STORY_CHILD_SLOT(object->parent + 0x43u);
	ram.story_players_left = 0xBu;
	for (;;)
	{
		child_slot_at = child_slot;
		child_slot = AFTER(child_slot_at, 1);
		if (ADDRESS(object) == child_slot_at->child)
			break;
		slots_left = ram.story_players_left;
		ram.story_players_left = slots_left - 1u;
		if (slots_left == 1u)
			return operations;
	}
	AFTER(child_slot, -1)->child = 0u;
	return operations;
}

/* Removes an actor's children and theirs */
void story_actor_remove_children(struct object **p_parent, uint16_t *p_outer_slots_left)
{
	uint16_t parent = ADDRESS(*p_parent);
	uint16_t outer_slots_left = (uint16_t)*p_outer_slots_left;
	uint8_t count = 0;
	uint16_t slots_left = 0;
	struct object *child = NULL;
	struct story_child_slot *child_slot = NULL;
	uint8_t callers_count = 0;
	uint8_t children_left = 0;
	struct object *slot_child = NULL;
	struct story_child_slot *child_slot_at = NULL;

	callers_count = outer_slots_left >> 8;
	count = 0xBu;
	child_slot = STORY_CHILD_SLOT(parent + 0x43u);
	do
	{
		child_slot_at = child_slot;
		child_slot = AFTER(child_slot_at, 1);
		slot_child = OBJECT(child_slot_at->child);
		child = slot_child;
		if (ADDRESS(slot_child) != 0u)
		{
			child->flags = 0u;
			slots_left = (uint32_t)count << 8;
			story_actor_remove_children(&child, &slots_left);
			count = (uint8_t)(slots_left >> 8);
		}
		children_left = count;
		count = children_left - 1u;
	} while (children_left != 1u);
	outer_slots_left = (uint32_t)callers_count << 8;
	*p_parent = child;
	*p_outer_slots_left = (*p_outer_slots_left & 0xFFu) | outer_slots_left;
}

/* A random player present (in X), or the first present after it */
struct object *story_random_player(void)
{
	uint32_t none_left = 0;
	uint8_t kind = 0;
	struct object *player = NULL;
	uint8_t random_player_high = 0, random_player_low = 0;
	uint8_t kind_2 = 0, shifts_left = 0, player_bits = 0, first_bits = 0;
	uint16_t player_offset = 0, random_player = 0;

	ram.story_player_bits = ram.players_present;
	player_offset = (ram.random_number & 3u) * 0xC0u;
	random_player = player_offset + ADDRESS(OBJECT_NUMBER(0));
	random_player_high = random_player >> 8;
	random_player_low = random_player;
	player = OBJECT(((uint32_t)random_player_high << 8) | random_player_low);
	kind_2 = player->kind;
	kind = kind_2;
	if (kind_2 != 0u)
	{
		do
		{
			ram.story_player_bits = ram.story_player_bits >> 1;
			shifts_left = kind;
			kind = shifts_left - 1u;
		} while (shifts_left != 1u);
	}
	player_bits = ram.story_player_bits;
	ram.story_player_bits = player_bits >> 1;
	if (player_bits & 1u)
		return player;
	ram.story_player_bits = ram.players_present;
	player = story_first_player();
	do
	{
		first_bits = ram.story_player_bits;
		ram.story_player_bits = first_bits >> 1;
		if (first_bits & 1u)
			break;
		story_next_player(&player, &none_left);
	} while (none_left == 0u);
	return player;
}

/* Marge's object in X and a count of four */
struct object *story_first_player(void)
{
	struct object *player = NULL;

	ram.story_players_left = 4u;
	player = OBJECT_NUMBER(0);
	return player;
}

/* The next player's object, counting down */
void story_next_player(struct object **p_player, uint32_t *p_none_left)
{
	uint32_t none_left = *p_none_left;
	uint8_t players_left = 0;

	*p_player = AFTER(*p_player, 2);
	players_left = ram.story_players_left - 1u;
	none_left = players_left == 0u;
	ram.story_players_left = players_left;
	*p_none_left = none_left;
}
