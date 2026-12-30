/**
 *    Name:        scenes/story_actor.c
 *    Description: the story actor and its script's operations
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Runs a story actor: starts its script, walks it, and when its wait is over runs its operations */
void story_actor_run(struct object *object)
{
	uint32_t no_floor = 0;
	uint8_t attributes = 0, cell_value = 0, direction = 0, kind = 0, margin = 0, press_bonus = 0, script_number = 0;
	uint16_t cell = 0, direction_offset = 0, heading = 0, script = 0, x_wait = 0;
	struct object *parent = NULL, *operations = NULL;
	uint8_t half_margin = 0;
	uint16_t controls_at = 0;
	uint8_t flags = 0, press_wait_left = 0, awaited_height = 0, wait_left = 0;
	uint16_t negative_margin = 0, reach_centre = 0, centre_x = 0, reach_left = 0, centre_x_again = 0, reach_right = 0, actor_y = 0, reach_top = 0, actor_y_again = 0, reach_bottom = 0, x_speed_now = 0, old_x_speed = 0, new_x_speed = 0, old_y_speed = 0, new_y_speed = 0, old_z_speed = 0, new_z_speed = 0, push_x = 0, push_y = 0, awaited_camera_x = 0, controls_offset = 0, stop_x = 0;
	struct object *walk_target = NULL, *awaited_actor = NULL;

	flags = object->flags;
	if (flags != 0u)
	{
		if (flags == 4u)
		{
			object->flags = 0x80u;
			object->zoom_x = 0u;
			object->zoom_y = 0u;
			object->x_speed = 0;
			object->y_speed = 0;
			object->z_speed = 0;
			parent = OBJECT(object->parent);
			script_number = object->story_actor.script_number;
			fill_words(ADDRESS(object) + 0x28u, 0u, 0x18u);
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
		script_number = object->story_actor.script_number;
		fill_words(ADDRESS(object) + 0x28u, 0u, 0x18u);
		object->story_actor.script_number = script_number;
		object->parent = ADDRESS(parent);
		object->story_actor.child_actor_11 &= 0xFF00u;
		object->story_actor.wait = 1u;
		object->story_actor.script = story_scripts[script_number & 0x7Fu];
	}
	if (object != OBJECT_NUMBER(32))
	{
		walk_target = OBJECT(object->story_actor.script_target);
		operations = walk_target;
		if (ADDRESS(walk_target) != 0u)
		{
			ram.actor_reach = object->box_width;
			negative_margin = (int8_t)-object->story_actor.target_margin;
			reach_centre = negative_margin + object->x;
			ram.actor_reach_centre_x = reach_centre;
			centre_x = ram.actor_reach_centre_x;
			reach_left = centre_x - ram.actor_reach;
			if ((int16_t)reach_left < (int16_t)operations->x)
			{
				centre_x_again = ram.actor_reach_centre_x;
				reach_right = centre_x_again + ram.actor_reach;
				if ((int16_t)operations->x < (int16_t)reach_right)
				{
					ram.actor_reach = object->box_depth;
					actor_y = object->y;
					reach_top = actor_y - ram.actor_reach;
					if ((int16_t)reach_top < (int16_t)operations->y)
					{
						actor_y_again = object->y;
						reach_bottom = actor_y_again + ram.actor_reach;
						if ((int16_t)operations->y < (int16_t)reach_bottom)
						{
							object->x_speed = 0;
							object->y_speed = 0;
							object->z_speed = 0;
							object->story_actor.script_target = 0u;
							object->animation_flags |= 0x40u;
							object->story_actor.script_target = 0u;
							script = object->story_actor.script;
							story_actor_next_operation(script, object);
							return;
						}
					}
				}
			}
			margin = object->story_actor.target_margin;
			kind = object->kind;
			if (kind <= 3u)
			{
				half_margin = (int8_t)object->story_actor.target_margin >> 1;
				margin = (uint32_t)kind * margin - object->story_actor.target_margin - half_margin;
			}
			direction_offset = margin;
			direction_offset = vector_direction_to_offset(object, operations, direction_offset);
			direction = (uint8_t)(direction_offset >> 8);
			heading = (direction << 8) | object->story_actor.walk_speed;
			vector_set_speed_by_direction(object, heading);
			if ((object->story_actor.script_flags & 1u) == 0u)
			{
				attributes = object->attributes & 0xBFu;
				x_speed_now = object->x_speed;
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
		vector_queue_sound(0x4A00u);
	if ((object->story_actor.script_flags & 4u) != 0u)
	{
		story_actor_finish_frame(object);
		return;
	}
	awaited_actor = OBJECT(object->behaviour);
	if (ADDRESS(awaited_actor) != 0u)
	{
		if ((uint8_t)awaited_actor->target_dx != 1u)
		{
			story_actor_finish_frame(object);
			return;
		}
		object->behaviour = 0u;
		object->story_actor.script_target = 0u;
		script = object->story_actor.script;
		story_actor_next_operation(script, object);
		return;
	}
	if (object->action_step != 0u)
	{
		if (ram.players_all_idle == 0u)
		{
			story_actor_finish_frame(object);
			return;
		}
		object->action_step = 0u;
		story_clear_player(0x4A68u);
		story_clear_player(0x4B28u);
		story_clear_player(0x4BE8u);
		story_clear_player(0x4CA8u);
		object->story_actor.script_target = 0u;
		script = object->story_actor.script;
		story_actor_next_operation(script, object);
		return;
	}
	awaited_camera_x = object->story_actor.camera_wait;
	if (awaited_camera_x != 0u)
	{
		if ((int16_t)ram.camera_x <= (int16_t)awaited_camera_x)
		{
			story_actor_finish_frame(object);
			return;
		}
		object->story_actor.camera_wait = 0u;
		object->story_actor.script_target = 0u;
		script = object->story_actor.script;
		story_actor_next_operation(script, object);
		return;
	}
	if ((object->story_actor.script_flags & 0x10u) != 0u)
	{
		controls_offset = 4u * object->kind;
		controls_at = controls_offset + (ADDRESS(&ram.player_controls) + 0x2u);
		operations = OBJECT(controls_at);
		if (PLAYER_INPUT(ADDRESS(operations))->now != 0u)
		{
			press_bonus = object->attack;
			if (press_bonus != 0u)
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
			story_actor_finish_frame(object);
			return;
		}
		object->story_actor.script_flags &= 0xEFu;
		object->story_actor.script_target = 0u;
		script = object->story_actor.script;
		story_actor_next_operation(script, object);
		return;
	}
	awaited_height = object->story_actor.landing_height;
	if (awaited_height != 0u)
	{
		if ((int16_t)awaited_height < (int16_t)object->z)
		{
			story_actor_finish_frame(object);
			return;
		}
		object->z = (uint8_t)(awaited_height - 1u);
		object->z_fraction = 0u;
		object->story_actor.landing_height = 0u;
		object->story_actor.script_target = 0u;
		script = object->story_actor.script;
		story_actor_next_operation(script, object);
		return;
	}
	x_wait = object->story_actor.x_wait;
	if (x_wait != 0u)
	{
		x_wait -= ram.camera_x;
		if ((int16_t)object->x < (int16_t)x_wait)
		{
			story_actor_finish_frame(object);
			return;
		}
		stop_x = x_wait - 1u;
		object->x = stop_x;
		object->x_fraction = 0u;
		object->story_actor.x_wait = 0u;
		object->story_actor.script_target = 0u;
		script = object->story_actor.script;
		story_actor_next_operation(script, object);
		return;
	}
	if ((object->zoom_x | object->zoom_y) == 0u)
	{
		wait_left = object->story_actor.wait;
		object->story_actor.wait = wait_left - 1u;
		if (wait_left != 1u)
		{
			story_actor_finish_frame(object);
			return;
		}
		object->story_actor.script_target = 0u;
		script = object->story_actor.script;
		story_actor_next_operation(script, object);
		return;
	}
	vector_floor_ahead(object, &cell, &no_floor);
	cell_value = (uint8_t)(cell >> 8);
	if ((cell_value & 0xFu) != object->zoom_y)
	{
		story_actor_finish_frame(object);
		return;
	}
	object->zoom_x = 0u;
	object->zoom_y = 0u;
	object->story_actor.script_target = 0u;
	script = object->story_actor.script;
	story_actor_next_operation(script, object);
}

/* Clears a player's fields from 28 on, as a story hands the players back */
void story_clear_player(uint16_t fields)
{
	fill_bytes(fields, 0u, 0x2Fu);
}

/* Runs its script's next operation; FF ends it */
void story_actor_next_operation(uint16_t script, struct object *object)
{
	uint8_t operation = 0;

	operation = STORY_OPERATION(script)->operation;
	script++;
	if (operation == 0xFFu)
	{
		story_actor_remove(object);
		return;
	}
	switch (operation & 0x7Fu)
	{
	case 0:
		story_actor_set_kind(script, object);
		return;
	case 1:
		story_actor_set_animation(script, object);
		return;
	case 2:
		story_actor_set_place(script, object);
		return;
	case 3:
		story_actor_set_speeds(script, object);
		return;
	case 4:
		story_actor_set_accelerations(script, object);
		return;
	case 5:
		story_actor_walk_to(script, object);
		return;
	case 6:
		story_actor_put_in(object, script);
		return;
	case 7:
		story_actor_wait(object, script);
		return;
	case 8:
		story_actor_set_accelerations_xy(script, object);
		return;
	case 9:
		story_actor_line_up_players(script, object);
		return;
	case 0xA:
		story_actor_set_hit_box(script, object);
		return;
	case 0xB:
		story_actor_play_sound(script, object);
		return;
	case 0xC:
		story_actor_halt(object, script);
		return;
	case 0xD:
		story_actor_set_attributes(script, object);
		return;
	case 0xE:
		story_actor_toggle_airborne(script, object);
		return;
	case 0xF:
		story_actor_walk_to_partner(script, object);
		return;
	case 0x10:
		story_actor_wait_for_object(object, script);
		return;
	case 0x11:
		story_actor_wait_for_players(script, object);
		return;
	case 0x12:
		story_actor_random_player_faces(script, object);
		return;
	case 0x13:
		story_actor_set_players_animation(script, object);
		return;
	case 0x14:
		story_actor_face_object(script, object);
		return;
	case 0x15:
		story_actor_wait_for_height(object, script);
		return;
	case 0x16:
		story_actor_put_in_child(object, script);
		return;
	case 0x17:
		story_actor_wait_for_camera(object, script);
		return;
	case 0x18:
		story_actor_set_variable(script, object);
		return;
	case 0x19:
		story_actor_drop_players_held(script, object);
		return;
	case 0x1A:
		story_actor_walk_to_without_turning(script, object);
		return;
	case 0x1B:
		story_actor_wait_for_x(object, script);
		return;
	case 0x1C:
		story_actor_place_players(script, object);
		return;
	case 0x1D:
		story_actor_start_absent_players(script, object);
		return;
	case 0x1E:
		story_actor_play_kind_sound(script, object);
		return;
	case 0x1F:
		story_actor_wait_for_floor(object, script);
		return;
	case 0x20:
		story_actor_play_sound_if_player(script, object);
		return;
	case 0x21:
		story_actor_player_speaks(script, object);
		return;
	case 0x22:
		story_actor_toggle_repeat_sound(script, object);
		return;
	case 0x23:
		story_actor_toggle_flag_08(script, object);
		return;
	case 0x24:
		story_actor_wait_or_presses(object, script);
		return;
	case 0x25:
		story_actor_stop(script, object);
		return;
	}
}

/* Operation 00: its kind and animation */
void story_actor_set_kind(uint16_t script, struct object *object)
{
	object->kind = STORY_KIND_OPERANDS(script)->kind;
	object->animation = STORY_KIND_OPERANDS(script)->animation;
	script += 2u;
	story_actor_continue(script, object);
}

/* Operation 01: its animation */
void story_actor_set_animation(uint16_t script, struct object *object)
{
	object->animation = STORY_ANIMATION_OPERANDS(script)->animation;
	script++;
	story_actor_continue(script, object);
}

/* Operation 02: its place */
void story_actor_set_place(uint16_t script, struct object *object)
{
	uint16_t y_at = 0, z_at = 0;

	object->x = STORY_PLACE_OPERANDS(script)->x;
	y_at = script + 2u;
	object->y = STORY_PLACE_OPERANDS(y_at - 0x2u)->y;
	z_at = y_at + 2u;
	script = z_at + 2u;
	object->z = STORY_PLACE_OPERANDS(z_at - 0x4u)->z;
	story_actor_continue(script, object);
}

/* Operation 03: its speeds */
void story_actor_set_speeds(uint16_t script, struct object *object)
{
	uint16_t y_speed_at = 0, z_speed_at = 0;

	object->x_speed = STORY_SPEED_OPERANDS(script)->x_speed;
	y_speed_at = script + 2u;
	object->y_speed = STORY_SPEED_OPERANDS(y_speed_at - 0x2u)->y_speed;
	z_speed_at = y_speed_at + 2u;
	script = z_speed_at + 2u;
	object->z_speed = STORY_SPEED_OPERANDS(z_speed_at - 0x4u)->z_speed;
	story_actor_continue(script, object);
}

/* Operation 04: what it adds to its speeds each frame */
void story_actor_set_accelerations(uint16_t script, struct object *object)
{
	uint16_t acceleration_y_at = 0, acceleration_z_at = 0;

	object->story_actor.acceleration_x = STORY_ACCELERATION_OPERANDS(script)->acceleration_x;
	acceleration_y_at = script + 2u;
	object->story_actor.acceleration_y = STORY_ACCELERATION_OPERANDS(acceleration_y_at - 0x2u)->acceleration_y;
	acceleration_z_at = acceleration_y_at + 2u;
	script = acceleration_z_at + 2u;
	object->story_actor.acceleration_z = STORY_ACCELERATION_OPERANDS(acceleration_z_at - 0x4u)->acceleration_z;
	story_actor_continue(script, object);
}

/* Operation 1A: walks to an object without turning to face its way */
void story_actor_walk_to_without_turning(uint16_t script, struct object *object)
{
	object->story_actor.script_flags |= 1u;
	story_actor_walk_to_object_in(script, object);
}

/* Operation 0F: walks to its partner object (60 after it) */
void story_actor_walk_to_partner(uint16_t script, struct object *object)
{
	struct object *target = NULL;
	struct object *actor_as_number = NULL;

	actor_as_number = object;
	target = AFTER(actor_as_number, 1);
	story_actor_set_target(script, target, object);
}

/* Operation 05: walks to an object, facing its way */
void story_actor_walk_to(uint16_t script, struct object *object)
{
	object->story_actor.script_flags &= ~1u;
	story_actor_walk_to_object_in(script, object);
}

/* Takes as its target the object a variable named in the script holds */
void story_actor_walk_to_object_in(uint16_t script, struct object *object)
{
	struct object *object_2 = NULL, *target_address = NULL;

	target_address = OBJECT(STORY_VARIABLE_OPERANDS(script)->variable);
	script += 2u;
	object_2 = OBJECT(OBJECT_VARIABLE(ADDRESS(target_address))->object);
	story_actor_set_target(script, object_2, object);
}

/* Its target, how far before it to stop, and its speed */
void story_actor_set_target(uint16_t script, struct object *target, struct object *object)
{
	uint16_t margin_and_speed = 0;

	object->story_actor.script_target = ADDRESS(target);
	margin_and_speed = ((STORY_TARGET_OPERANDS(script)->margin << 8) | STORY_TARGET_OPERANDS(script)->walk_speed);
	script += 2u;
	object->story_actor.target_margin = (uint8_t)(margin_and_speed >> 8);
	object->story_actor.walk_speed = (uint8_t)margin_and_speed;
	story_actor_continue(script, object);
}

/* Operation 06: puts in the players, their partners, or a child actor it keeps */
void story_actor_put_in(struct object *actor, uint16_t script)
{
	uint32_t none_left = 0, slot_found = 0;
	uint8_t put_kind = 0;
	uint16_t ignored16 = 0, ignored16_2 = 0;
	struct object *player = NULL, *object = NULL;
	struct object *saved_actor_or_script = NULL;
	uint8_t slots_left = 0, partners_left = 0, present_bits = 0;
	uint16_t offset_dx = 0, child_x = 0, dy_at = 0, offset_dy = 0, child_y = 0, dz_at = 0, child_z = 0, state_at = 0;

	put_kind = CHILD_OBJECT(script)->list;
	if (put_kind != 4u)
	{
		if (put_kind != 5u)
		{
			vector_spawn_child(actor, &ignored16, &object, &ignored16_2, &slot_found, script);
			script += 8u;
			if (slot_found == 0u)
			{
				story_actor_continue(script, actor);
				return;
			}
			if (CHILD_OBJECT(script - 0x8u)->list == 2u)
			{
				story_actor_continue(script, actor);
				return;
			}
			ram.story_players_left = 0xBu;
			saved_actor_or_script = actor;
			actor = OBJECT(ADDRESS(actor) + 0x43u);
			do
			{
				if (STORY_CHILD_SLOT(ADDRESS(actor))->child == 0u)
				{
					STORY_CHILD_SLOT(ADDRESS(actor))->child = ADDRESS(object);
					break;
				}
				actor = OBJECT(ADDRESS(actor) + 2u);
				slots_left = ram.story_players_left;
				ram.story_players_left = slots_left - 1u;
			} while (slots_left != 1u);
			actor = saved_actor_or_script;
			story_actor_continue(script, actor);
			return;
		}
		ram.story_players_left = 4u;
		object = OBJECT_NUMBER(1);
		for (;;)
		{
			if (object->flags != 0u)
			{
				object = AFTER(object, 2);
				partners_left = ram.story_players_left;
				ram.story_players_left = partners_left - 1u;
				if (partners_left == 1u)
					break;
				continue;
			}
			object->flags = 4u;
			offset_dx = CHILD_OBJECT(script)->dx;
			child_x = offset_dx + actor->x;
			object->x = child_x;
			dy_at = script + 2u;
			offset_dy = CHILD_OBJECT(dy_at - 0x2u)->dy;
			child_y = offset_dy + actor->y;
			object->y = child_y;
			dz_at = dy_at + 2u;
			child_z = CHILD_OBJECT(dz_at - 0x4u)->dz + actor->z;
			object->z = child_z;
			state_at = dz_at + 2u;
			script = state_at + 2u;
			object->parameter = CHILD_OBJECT(state_at - 0x6u)->state;
			story_actor_continue(script, actor);
			return;
		}
		script += 8u;
		story_actor_continue(script, actor);
		return;
	}
	ram.story_player_bits = ram.players_present;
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
	script += 8u;
	story_actor_continue(script, actor);
}

/* Operation 07: waits that many frames */
void story_actor_wait(struct object *object, uint16_t script)
{
	object->story_actor.wait = STORY_WAIT_OPERANDS(script)->wait;
	object->story_actor.script = script + 1u;
	story_actor_finish_frame(object);
}

/* Operation 08: what it adds to its x and y speeds */
void story_actor_set_accelerations_xy(uint16_t script, struct object *object)
{
	uint16_t acceleration_y_at = 0;

	object->story_actor.acceleration_x = STORY_ACCELERATION_XY_OPERANDS(script)->acceleration_x;
	acceleration_y_at = script + 2u;
	script = acceleration_y_at + 2u;
	object->story_actor.acceleration_y = STORY_ACCELERATION_XY_OPERANDS(acceleration_y_at - 0x2u)->acceleration_y;
	story_actor_continue(script, object);
}

/* Operation 09: lines the four players up in a random order */
void story_actor_line_up_players(uint16_t script, struct object *object)
{
	uint32_t none_left = 0;
	uint8_t offset_low = 0;
	uint16_t line_offsets = 0, offset = 0;
	struct object *player = NULL;
	uint8_t x_step = 0;
	uint16_t back_product = 0, player_x = 0, line_y = 0, z_offset = 0, player_z = 0;

	line_offsets = player_line_up_orders_ADDRESS + (ram.random_number & 0xCu);
	player = story_first_player();
	do
	{
		offset_low = 4u - ram.story_players_left;
		x_step = STORY_LINE_UP_OPERANDS(script)->x_step;
		if ((int8_t)x_step < 0)
		{
			back_product = (uint32_t)(uint8_t)-x_step * offset_low;
			offset = -back_product;
		}
		else
			offset = (uint32_t)x_step * offset_low;
		player_x = offset + STORY_LINE_UP_OPERANDS(script)->x;
		player->x = player_x;
		line_y = STORY_LINE_UP_OPERANDS(script)->y;
		player->y = line_y;
		z_offset = (uint32_t)STORY_LINE_UP_OPERANDS(script)->z_step * LINE_UP_ORDER(line_offsets);
		line_offsets++;
		player_z = z_offset + STORY_LINE_UP_OPERANDS(script)->z;
		player->z = player_z;
		story_next_player(&player, &none_left);
	} while (none_left == 0u);
	script += 8u;
	story_actor_continue(script, object);
}

/* Operation 0A: a hit box */
void story_actor_set_hit_box(uint16_t script, struct object *object)
{
	uint16_t width_and_depth = 0, height_at = 0;

	object->flags |= 0x40u;
	width_and_depth = ((STORY_HIT_BOX_OPERANDS(script)->width << 8) | STORY_HIT_BOX_OPERANDS(script)->depth);
	object->box_width = (uint8_t)(width_and_depth >> 8);
	object->box_depth = (uint8_t)width_and_depth;
	height_at = script + 2u;
	script = height_at + 1u;
	object->box_height = STORY_HIT_BOX_OPERANDS(height_at - 0x2u)->height;
	story_actor_continue(script, object);
}

/* Operation 20: a sound, if that player's object is in use */
void story_actor_play_sound_if_player(uint16_t script, struct object *object)
{
	struct object *command = NULL, *player_object = NULL, *sound = NULL;
	uint8_t player_flags = 0;
	uint16_t player_at = 0, player_offset = 0;

	sound = OBJECT(STORY_SOUND_IF_PLAYER_OPERANDS(script)->sound);
	player_at = script + 2u;
	script = player_at + 1u;
	player_offset = 0xC0u * STORY_SOUND_IF_PLAYER_OPERANDS(player_at - 0x2u)->player;
	player_object = OBJECT(player_offset + ADDRESS(OBJECT_NUMBER(0)));
	player_flags = player_object->flags;
	if (player_flags == 0u)
	{
		story_actor_continue(script, object);
		return;
	}
	command = sound;
	vector_queue_sound(ADDRESS(command));
	story_actor_continue(script, object);
}

/* Operation 1E: a sound command plus its kind (a character's voice) */
void story_actor_play_kind_sound(uint16_t script, struct object *object)
{
	uint16_t kind_command = 0;

	kind_command = object->kind + STORY_SOUND_OPERANDS(script)->command;
	script += 2u;
	vector_queue_sound(kind_command);
	story_actor_continue(script, object);
}

/* Operation 0B: a sound command */
void story_actor_play_sound(uint16_t script, struct object *object)
{
	uint16_t command = 0;

	command = STORY_SOUND_OPERANDS(script)->command;
	script += 2u;
	vector_queue_sound(command);
	story_actor_continue(script, object);
}

/* Operation 0C: stops its script for good */
void story_actor_halt(struct object *object, uint16_t script)
{
	object->story_actor.script_flags |= 4u;
	object->story_actor.script = script;
	story_actor_finish_frame(object);
}

/* Operation 0D: its sprite attributes, its animation restarted */
void story_actor_set_attributes(uint16_t script, struct object *object)
{
	object->attributes = STORY_ATTRIBUTES_OPERANDS(script)->attributes;
	script++;
	object->animation_flags |= 0x80u;
	story_actor_continue(script, object);
}

/* Operation 0E: flips the in-the-air bit of its flags */
void story_actor_toggle_airborne(uint16_t script, struct object *object)
{
	object->flags ^= 8u;
	story_actor_continue(script, object);
}

/* Operation 10: waits until the object a variable holds has its own wait (field 2D) down to 1 */
void story_actor_wait_for_object(struct object *object, uint16_t script)
{
	struct object_variable *object_variable = NULL;

	object_variable = OBJECT_VARIABLE(STORY_VARIABLE_OPERANDS(script)->variable);
	object->behaviour = object_variable->object;
	object->story_actor.script = script + 2u;
	story_actor_finish_frame(object);
}

/* Operation 11: asks for the players and waits for them, then clears their fields */
void story_actor_wait_for_players(uint16_t script, struct object *object)
{
	if (ram.players_all_idle != 0u)
	{
		story_actor_continue(script, object);
		return;
	}
	object->action_step = 1u;
	ram.players_stop_request = 1u;
	object->story_actor.script = script;
	story_actor_finish_frame(object);
}

/* Operation 12: a random player present takes an animation facing an object */
void story_actor_random_player_faces(uint16_t script, struct object *object)
{
	uint8_t attributes = 0;
	struct object *player = NULL, *target_x = NULL;
	uint16_t variable_at = 0;

	player = story_random_player();
	player->animation = STORY_FACE_OPERANDS(script)->animation;
	attributes = player->attributes & 0xBFu;
	variable_at = script + 1u;
	script = variable_at + 2u;
	target_x = OBJECT(OBJECT(OBJECT_VARIABLE(STORY_FACE_OPERANDS(variable_at - 0x1u)->variable)->object)->x);
	if ((int16_t)ADDRESS(target_x) < (int16_t)player->x)
		attributes |= 0x40u;
	player->attributes = attributes;
	story_actor_continue(script, object);
}

/* Operation 13: the players not in one animation take another */
void story_actor_set_players_animation(uint16_t script, struct object *object)
{
	uint32_t none_left = 0;
	struct object *player = NULL;

	player = story_first_player();
	do
	{
		if (player->flags == 0u && player->animation != STORY_PLAYERS_ANIMATION_OPERANDS(script)->when_animation)
			player->animation = STORY_PLAYERS_ANIMATION_OPERANDS(script)->new_animation;
		story_next_player(&player, &none_left);
	} while (none_left == 0u);
	script += 2u;
	story_actor_continue(script, object);
}

/* Operation 14: faces the object a variable holds */
void story_actor_face_object(uint16_t script, struct object *object)
{
	struct object *target_x = NULL;
	uint8_t attributes = 0;

	attributes = object->attributes & 0xBFu;
	target_x = OBJECT(OBJECT(OBJECT_VARIABLE(STORY_VARIABLE_OPERANDS(script)->variable)->object)->x);
	script += 2u;
	if ((int16_t)ADDRESS(target_x) < (int16_t)object->x)
		attributes |= 0x40u;
	object->attributes = attributes;
	object->animation_flags |= 0x80u;
	story_actor_continue(script, object);
}

/* Operation 15: waits until it is down to a height */
void story_actor_wait_for_height(struct object *object, uint16_t script)
{
	uint8_t landing_height = 0;

	landing_height = STORY_HEIGHT_OPERANDS(script)->height + 1u;
	object->story_actor.landing_height = landing_height;
	ram.players_stop_request = landing_height;
	object->story_actor.script = script + 1u;
	story_actor_finish_frame(object);
}

/* Operation 16: puts in a child actor it does not keep */
void story_actor_put_in_child(struct object *object, uint16_t script)
{
	struct object *operations = NULL;
	uint32_t slot_found = 0;
	uint16_t ignored16 = 0, ignored16_2 = 0;

	vector_spawn_child(object, &ignored16, &operations, &ignored16_2, &slot_found, script);
	script += 8u;
	story_actor_continue(script, object);
}

/* Operation 17: waits for the camera to reach an x */
void story_actor_wait_for_camera(struct object *object, uint16_t script)
{
	object->story_actor.camera_wait = STORY_CAMERA_OPERANDS(script)->target_camera_x;
	object->story_actor.script = script + 2u;
	story_actor_finish_frame(object);
}

/* Operation 18: writes a byte to a variable */
void story_actor_set_variable(uint16_t script, struct object *object)
{
	struct object *variable = NULL;
	uint16_t value_at = 0;

	variable = OBJECT(STORY_SET_VARIABLE_OPERANDS(script)->variable);
	value_at = script + 2u;
	script = value_at + 1u;
	BYTE_VARIABLE(ADDRESS(variable))->value = STORY_SET_VARIABLE_OPERANDS(value_at - 0x2u)->value;
	story_actor_continue(script, object);
}

/* Operation 19: the four players hold nothing any more, then the next operation. */
void story_actor_drop_players_held(uint16_t script, struct object *object)
{
	OBJECT_NUMBER(0)->player.held = 0u;
	OBJECT_NUMBER(2)->player.held = 0u;
	OBJECT_NUMBER(4)->player.held = 0u;
	OBJECT_NUMBER(6)->player.held = 0u;
	story_actor_continue(script, object);
}

/* Operation 1B: waits until it reaches an x on the screen */
void story_actor_wait_for_x(struct object *object, uint16_t script)
{
	object->story_actor.x_wait = STORY_X_OPERANDS(script)->x + 1u;
	object->story_actor.script = script + 2u;
	story_actor_finish_frame(object);
}

/* Operation 1C: puts the four players at steps from a place, and maybe shows them */
void story_actor_place_players(uint16_t script, struct object *object)
{
	uint32_t none_left = 0;
	struct object *player = NULL, *places = NULL;
	uint16_t place_y_at = 0, offset_x_at = 0, offset_y_at = 0, run_in_at = 0;

	ram.place_players_x = STORY_PLACE_PLAYERS_OPERANDS(script)->x;
	place_y_at = script + 2u;
	script = place_y_at + 2u;
	ram.place_players_y = STORY_PLACE_PLAYERS_OPERANDS(place_y_at - 0x2u)->y;
	places = OBJECT(story_player_place_offsets_ADDRESS);
	player = story_first_player();
	do
	{
		offset_x_at = ADDRESS(places);
		player->x = STORY_PLAYER_OFFSET(offset_x_at)->x + ram.place_players_x;
		offset_y_at = offset_x_at + 2u;
		places = OBJECT(offset_y_at + 2u);
		player->y = STORY_PLAYER_OFFSET(offset_y_at - 0x2u)->y + ram.place_players_y;
		story_next_player(&player, &none_left);
	} while (none_left == 0u);
	run_in_at = script;
	script = run_in_at + 1u;
	if ((uint8_t)(STORY_PLACE_PLAYERS_OPERANDS(run_in_at)->x >> 8) == 0u)
	{
		story_actor_continue(script, object);
		return;
	}
	OBJECT_NUMBER(0)->flags = 4u;
	OBJECT_NUMBER(2)->flags = 4u;
	OBJECT_NUMBER(4)->flags = 4u;
	OBJECT_NUMBER(6)->flags = 4u;
	story_actor_continue(script, object);
}

/* Operation 1D: the players not playing take one of four scripts at random */
void story_actor_start_absent_players(uint16_t script, struct object *object)
{
	uint32_t none_left = 0;
	uint8_t playing = 0;
	struct object *player = NULL, *absent_script = NULL;
	uint8_t playing_bits = 0;

	absent_script = OBJECT(story_scripts[64 + (ram.random_number & 6u) / 2u]);
	playing = ram.players_playing;
	player = story_first_player();
	do
	{
		playing_bits = playing;
		playing = playing_bits >> 1;
		if ((playing_bits & 1u) == 0u)
		{
			player->target_dx = (player->target_dx & 0xFF00u) | 0x1u;
			player->target_dy = ADDRESS(absent_script);
		}
		story_next_player(&player, &none_left);
	} while (none_left == 0u);
	story_actor_continue(script, object);
}

/* Operation 1F: waits until the floor under it is a given one */
void story_actor_wait_for_floor(struct object *object, uint16_t script)
{
	object->zoom_y = STORY_FLOOR_OPERANDS(script)->floor;
	object->zoom_x = 1u;
	object->story_actor.script = script + 1u;
	story_actor_finish_frame(object);
}

/* Operation 21: a random player present speaks the line, its balloon over it */
void story_actor_player_speaks(uint16_t script, struct object *object)
{
	uint16_t voice = 0;
	struct object *player = NULL;
	uint16_t speaker_x = 0, speaker_y = 0, balloon_y = 0, z = 0, balloon_z = 0;
	uint32_t kind_halfword = 0;

	player = story_random_player();
	voice = PLAYER_VOICE(script + (int8_t)(player->kind << 1));
	if (voice >= 0x3F08u && voice <= 0x3F0Bu)
	{
		AFTER(player, 1)->parameter = 0x33u;
		AFTER(player, 1)->flags = 4u;
		speaker_x = player->x;
		AFTER(player, 1)->x = speaker_x;
		speaker_y = player->y;
		balloon_y = speaker_y - 2u;
		AFTER(player, 1)->y = balloon_y;
		z = player->z;
		balloon_z = z + 0x42u;
		AFTER(player, 1)->z = balloon_z;
		vector_queue_sound(voice);
		script += 8u;
		story_actor_continue(script, object);
		return;
	}
	if (voice < 0x3F14u || voice > 0x3F17u)
	{
		vector_queue_sound(voice);
		script += 8u;
		story_actor_continue(script, object);
		return;
	}
	kind_halfword = 0xB100u | (uint8_t)(player->kind - 0x6Cu);
	AFTER(player, 1)->kind = (uint8_t)(kind_halfword >> 8);
	AFTER(player, 1)->animation = (uint8_t)kind_halfword;
	AFTER(player, 1)->parameter = 0x13u;
	AFTER(player, 1)->flags = 4u;
	speaker_x = player->x;
	AFTER(player, 1)->x = speaker_x;
	speaker_y = player->y;
	balloon_y = speaker_y - 2u;
	AFTER(player, 1)->y = balloon_y;
	z = player->z;
	balloon_z = z + 0x42u;
	AFTER(player, 1)->z = balloon_z;
	vector_queue_sound(voice);
	script += 8u;
	story_actor_continue(script, object);
}

/* Operation 22: starts or stops sound 4A00 every 16 frames */
void story_actor_toggle_repeat_sound(uint16_t script, struct object *object)
{
	object->story_actor.script_flags ^= 2u;
	story_actor_continue(script, object);
}

/* Operation 23: flips bit 3 of the actor's field 42, then the next operation. */
void story_actor_toggle_flag_08(uint16_t script, struct object *object)
{
	object->story_actor.script_flags ^= 8u;
	story_actor_continue(script, object);
}

/* Operation 24: waits, its player's presses shortening the wait */
void story_actor_wait_or_presses(struct object *object, uint16_t script)
{
	uint16_t wait_and_step = 0;

	object->story_actor.script_flags |= 0x10u;
	wait_and_step = ((STORY_WAIT_OR_PRESSES_OPERANDS(script)->frames << 8) | STORY_WAIT_OR_PRESSES_OPERANDS(script)->step);
	object->damage = (uint8_t)(wait_and_step >> 8);
	object->attack = (uint8_t)wait_and_step;
	object->story_actor.script = script + 2u;
	story_actor_finish_frame(object);
}

/* Operation 25: stops it (speeds and accelerations cleared) */
void story_actor_stop(uint16_t script, struct object *object)
{
	object->x_speed = 0;
	object->y_speed = 0;
	object->z_speed = 0;
	object->story_actor.acceleration_x = 0;
	object->story_actor.acceleration_y = 0;
	object->story_actor.acceleration_z = 0;
	story_actor_continue(script, object);
}

/* Goes on to the next operation */
void story_actor_continue(uint16_t script, struct object *object)
{
	story_actor_next_operation(script, object);
}

/* Runs its children (and the players during a story), and removes it off the screen */
void story_actor_finish_frame(struct object *object)
{
	uint8_t actor_script = 0, count = 0;
	uint16_t x_now = 0, z_now = 0;
	struct story_child_slot *child_slot = NULL;
	struct object *saved_actor = NULL;
	struct object *slot_child = NULL;

	if ((int16_t)ADDRESS(object) < 0x4A40 || (int16_t)ADDRESS(object) > 0x4CE0)
	{
		count = 0xBu;
		saved_actor = object;
		child_slot = STORY_CHILD_SLOT(ADDRESS(object) + 0x43u);
		do
		{
			slot_child = OBJECT(child_slot->child);
			child_slot = AFTER(child_slot, 1);
			object = slot_child;
			if (ADDRESS(slot_child) != 0u)
				story_actor_run(object);
			count--;
		} while (count != 0u);
		object = saved_actor;
	}
	if (object == OBJECT_NUMBER(32) && ram.players_all_idle != 0u)
	{
		saved_actor = object;
		object = OBJECT_NUMBER(0);
		story_actor_run(object);
		object = OBJECT_NUMBER(1);
		story_actor_run(object);
		object = OBJECT_NUMBER(2);
		story_actor_run(object);
		object = OBJECT_NUMBER(3);
		story_actor_run(object);
		object = OBJECT_NUMBER(4);
		story_actor_run(object);
		object = OBJECT_NUMBER(5);
		story_actor_run(object);
		object = OBJECT_NUMBER(6);
		story_actor_run(object);
		object = OBJECT_NUMBER(7);
		story_actor_run(object);
		object = saved_actor;
	}
	if (object == OBJECT_NUMBER(32))
		return;
	actor_script = object->parameter;
	if (actor_script == 0x21u || actor_script == 0xDu)
		return;
	x_now = object->x;
	if ((int16_t)x_now < 0x190 && (int16_t)x_now >= 0)
	{
		z_now = object->z;
		if ((int16_t)z_now < 0x280 && (int16_t)z_now > -0x200)
			return;
	}
	story_actor_remove(object);
}

/* Removes the actor; the one at 5640 ends the story and hands the players back */
void story_actor_remove(struct object *object)
{
	uint32_t none_left = 0;
	uint16_t ignored16 = 0;
	struct object *parent = NULL, *player = NULL;
	struct story_child_slot *child_slot = NULL;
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
				fill_bytes(ADDRESS(player) + 0x1Cu, 0u, 0x3Du);
				player->player.status |= 2u;
			}
			AFTER(player, 1)->flags = 0u;
			AFTER(player, 1)->player.player_state = 0u;
			player->kind = 4u - ram.story_players_left;
			story_next_player(&player, &none_left);
		} while (none_left == 0u);
		parent = object;
		story_actor_remove_children(parent, &ignored16);
		return;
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
			return;
	}
	AFTER(child_slot, -1)->child = 0u;
}

/* Removes an actor's children and theirs */
void story_actor_remove_children(struct object *parent_2, uint16_t *p_outer_slots_left)
{
	uint16_t parent = ADDRESS(parent_2);
	uint16_t outer_slots_left = (uint16_t)*p_outer_slots_left;
	uint8_t count = 0;
	uint16_t slots_left = 0;
	struct object *child = NULL;
	struct story_child_slot *child_slot = NULL;
	uint8_t callers_count = 0;

	callers_count = outer_slots_left >> 8;
	count = 0xBu;
	child_slot = STORY_CHILD_SLOT(parent + 0x43u);
	do
	{
		child = OBJECT(child_slot->child);
		child_slot = AFTER(child_slot, 1);
		if (ADDRESS(child) != 0u)
		{
			child->flags = 0u;
			slots_left = count << 8;
			story_actor_remove_children(child, &slots_left);
			count = (uint8_t)(slots_left >> 8);
		}
		count--;
	} while (count != 0u);
	outer_slots_left = callers_count << 8;
	*p_outer_slots_left = (*p_outer_slots_left & 0xFFu) | outer_slots_left;
}

/* A random player present (in X), or the first present after it */
struct object *story_random_player(void)
{
	uint32_t none_left = 0;
	uint8_t kind = 0;
	struct object *player = NULL;
	struct object *random_player = NULL;
	uint8_t player_bits = 0, first_bits = 0;
	uint16_t player_offset = 0;

	ram.story_player_bits = ram.players_present;
	player_offset = (ram.random_number & 3u) * 0xC0u;
	random_player = OBJECT(player_offset + ADDRESS(OBJECT_NUMBER(0)));
	kind = random_player->kind;
	if (kind != 0u)
	{
		do
		{
			ram.story_player_bits = ram.story_player_bits >> 1;
			kind--;
		} while (kind != 0u);
	}
	player_bits = ram.story_player_bits;
	ram.story_player_bits = player_bits >> 1;
	if (player_bits & 1u)
		return random_player;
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
	ram.story_players_left = 4u;
	return OBJECT_NUMBER(0);
}

/* The next player's object, counting down */
void story_next_player(struct object **p_player, uint32_t *p_none_left)
{
	uint32_t none_left = 0;
	uint8_t players_left = 0;

	*p_player = AFTER(*p_player, 2);
	players_left = ram.story_players_left - 1u;
	none_left = players_left == 0u;
	ram.story_players_left = players_left;
	*p_none_left = none_left;
}
