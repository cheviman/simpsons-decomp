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
	uint8_t cell_value = 0, direction = 0, kind = 0, press_bonus = 0, script_number = 0, half_margin = 0, flags = 0, awaited_height = 0;
	int8_t margin = 0;
	int16_t x_wait = 0, awaited_camera_x = 0;
	struct object *parent = NULL, *operations = NULL;
	uint16_t negative_margin = 0;
	struct object *walk_target = NULL, *awaited_actor = NULL;

	flags = object->flags;
	if (flags != OBJECT_FREE)
	{
		if (flags == OBJECT_HIDDEN)
		{
			object->flags = OBJECT_SHOWN;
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
		object->flags = OBJECT_SHOWN;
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
			ram.actor_reach_centre_x = negative_margin + object->x;
			if ((int16_t)(ram.actor_reach_centre_x - ram.actor_reach) < (int16_t)operations->x)
			{
				if ((int16_t)operations->x < (int16_t)(ram.actor_reach_centre_x + ram.actor_reach))
				{
					ram.actor_reach = object->box_depth;
					if ((int16_t)(object->y - ram.actor_reach) < operations->y)
					{
						if (operations->y < (int16_t)(object->y + ram.actor_reach))
						{
							object->x_speed = 0;
							object->y_speed = 0;
							object->z_speed = 0;
							object->story_actor.script_target = 0u;
							object->animation_flags |= ANIMATION_HELD;
							object->story_actor.script_target = 0u;
							story_actor_next_operation(LIST_OF(STORIES_DATA, uint8_t, object->story_actor.script), object);
							return;
						}
					}
				}
			}
			margin = object->story_actor.target_margin;
			kind = object->kind;
			if (kind <= KIND_LISA)
			{
				half_margin = object->story_actor.target_margin >> 1;
				margin = kind * margin - object->story_actor.target_margin - half_margin;
			}
			direction = vector_direction_to_offset(object, operations, margin);
			vector_set_speed_by_direction(object, direction, object->story_actor.walk_speed);
			if ((object->story_actor.script_flags & 1u) == 0u)
			{
				object->attributes &= ~OBJECT_FACES_LEFT;
				if (object->x_speed < 0)
					object->attributes |= OBJECT_FACES_LEFT;
			}
		}
		object->x_speed += object->story_actor.acceleration_x;
		object->y_speed += object->story_actor.acceleration_y;
		object->z_speed += object->story_actor.acceleration_z;
	}
	else
	{
		object->y = ram.camera_y;
		ram.players_push_x = object->story_actor.acceleration_x;
		ram.players_push_y = object->story_actor.acceleration_y;
	}
	if ((object->story_actor.script_flags & 2u) != 0u && (ram.frame_count & 0xFu) == 0u)
		vector_queue_sound(SOUND_CAR);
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
		story_actor_next_operation(LIST_OF(STORIES_DATA, uint8_t, object->story_actor.script), object);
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
		story_clear_player(ADDRESS(OBJECT_NUMBER(0)) + 0x28u);
		story_clear_player(ADDRESS(OBJECT_NUMBER(2)) + 0x28u);
		story_clear_player(ADDRESS(OBJECT_NUMBER(4)) + 0x28u);
		story_clear_player(ADDRESS(OBJECT_NUMBER(6)) + 0x28u);
		object->story_actor.script_target = 0u;
		story_actor_next_operation(LIST_OF(STORIES_DATA, uint8_t, object->story_actor.script), object);
		return;
	}
	awaited_camera_x = object->story_actor.camera_wait;
	if (awaited_camera_x != 0u)
	{
		if ((int16_t)ram.camera_x <= awaited_camera_x)
		{
			story_actor_finish_frame(object);
			return;
		}
		object->story_actor.camera_wait = 0;
		object->story_actor.script_target = 0u;
		story_actor_next_operation(LIST_OF(STORIES_DATA, uint8_t, object->story_actor.script), object);
		return;
	}
	if ((object->story_actor.script_flags & 0x10u) != 0u)
	{
		if (ELEMENT(ram.player_controls, 4u * object->kind + 2u) != 0u)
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
		if (--object->damage != 0u)
		{
			story_actor_finish_frame(object);
			return;
		}
		object->story_actor.script_flags &= 0xEFu;
		object->story_actor.script_target = 0u;
		story_actor_next_operation(LIST_OF(STORIES_DATA, uint8_t, object->story_actor.script), object);
		return;
	}
	awaited_height = object->story_actor.landing_height;
	if (awaited_height != 0u)
	{
		if (awaited_height < object->z)
		{
			story_actor_finish_frame(object);
			return;
		}
		object->z = (uint8_t)(awaited_height - 1u);
		object->z_fraction = 0u;
		object->story_actor.landing_height = 0u;
		object->story_actor.script_target = 0u;
		story_actor_next_operation(LIST_OF(STORIES_DATA, uint8_t, object->story_actor.script), object);
		return;
	}
	x_wait = object->story_actor.x_wait;
	if (x_wait != 0u)
	{
		x_wait -= ram.camera_x;
		if ((int16_t)object->x < x_wait)
		{
			story_actor_finish_frame(object);
			return;
		}
		object->x = x_wait - 1u;
		object->x_fraction = 0u;
		object->story_actor.x_wait = 0;
		object->story_actor.script_target = 0u;
		story_actor_next_operation(LIST_OF(STORIES_DATA, uint8_t, object->story_actor.script), object);
		return;
	}
	if ((object->zoom_x | object->zoom_y) == 0u)
	{
		if (--object->story_actor.wait != 0u)
		{
			story_actor_finish_frame(object);
			return;
		}
		object->story_actor.script_target = 0u;
		story_actor_next_operation(LIST_OF(STORIES_DATA, uint8_t, object->story_actor.script), object);
		return;
	}
	vector_floor_ahead(object, &cell_value, &no_floor);
	if ((cell_value & 0xFu) != object->zoom_y)
	{
		story_actor_finish_frame(object);
		return;
	}
	object->zoom_x = 0u;
	object->zoom_y = 0u;
	object->story_actor.script_target = 0u;
	story_actor_next_operation(LIST_OF(STORIES_DATA, uint8_t, object->story_actor.script), object);
}

/* Clears a player's fields from 28 on, as a story hands the players back */
void story_clear_player(uint16_t fields)
{
	fill_bytes(fields, 0u, 0x2Fu);
}

/* Runs its script's next operation; FF ends it */
void story_actor_next_operation(const uint8_t *script, struct object *object)
{
	uint8_t operation = 0;

	operation = *script;
	script++;
	if (operation == 0xFFu)
	{
		story_actor_remove(object);
		return;
	}
	switch (operation & 0x7Fu)
	{
	case STORY_ACTOR_SET_KIND:
		story_actor_set_kind(script, object);
		return;
	case STORY_ACTOR_SET_ANIMATION:
		story_actor_set_animation(script, object);
		return;
	case STORY_ACTOR_SET_PLACE:
		story_actor_set_place(script, object);
		return;
	case STORY_ACTOR_SET_SPEEDS:
		story_actor_set_speeds(script, object);
		return;
	case STORY_ACTOR_SET_ACCELERATIONS:
		story_actor_set_accelerations(script, object);
		return;
	case STORY_ACTOR_WALK_TO:
		story_actor_walk_to(script, object);
		return;
	case STORY_ACTOR_PUT_IN:
		story_actor_put_in(object, script);
		return;
	case STORY_ACTOR_WAIT:
		story_actor_wait(object, script);
		return;
	case STORY_ACTOR_SET_ACCELERATIONS_XY:
		story_actor_set_accelerations_xy(script, object);
		return;
	case STORY_ACTOR_LINE_UP_PLAYERS:
		story_actor_line_up_players(script, object);
		return;
	case STORY_ACTOR_SET_HIT_BOX:
		story_actor_set_hit_box(script, object);
		return;
	case STORY_ACTOR_PLAY_SOUND:
		story_actor_play_sound(script, object);
		return;
	case STORY_ACTOR_HALT:
		story_actor_halt(object, script);
		return;
	case STORY_ACTOR_SET_ATTRIBUTES:
		story_actor_set_attributes(script, object);
		return;
	case STORY_ACTOR_TOGGLE_AIRBORNE:
		story_actor_toggle_airborne(script, object);
		return;
	case STORY_ACTOR_WALK_TO_PARTNER:
		story_actor_walk_to_partner(script, object);
		return;
	case STORY_ACTOR_WAIT_FOR_OBJECT:
		story_actor_wait_for_object(object, script);
		return;
	case STORY_ACTOR_WAIT_FOR_PLAYERS:
		story_actor_wait_for_players(script, object);
		return;
	case STORY_ACTOR_RANDOM_PLAYER_FACES:
		story_actor_random_player_faces(script, object);
		return;
	case STORY_ACTOR_SET_PLAYERS_ANIMATION:
		story_actor_set_players_animation(script, object);
		return;
	case STORY_ACTOR_FACE_OBJECT:
		story_actor_face_object(script, object);
		return;
	case STORY_ACTOR_WAIT_FOR_HEIGHT:
		story_actor_wait_for_height(object, script);
		return;
	case STORY_ACTOR_PUT_IN_CHILD:
		story_actor_put_in_child(object, script);
		return;
	case STORY_ACTOR_WAIT_FOR_CAMERA:
		story_actor_wait_for_camera(object, script);
		return;
	case STORY_ACTOR_SET_VARIABLE:
		story_actor_set_variable(script, object);
		return;
	case STORY_ACTOR_DROP_PLAYERS_HELD:
		story_actor_drop_players_held(script, object);
		return;
	case STORY_ACTOR_WALK_TO_WITHOUT_TURNING:
		story_actor_walk_to_without_turning(script, object);
		return;
	case STORY_ACTOR_WAIT_FOR_X:
		story_actor_wait_for_x(object, script);
		return;
	case STORY_ACTOR_PLACE_PLAYERS:
		story_actor_place_players(script, object);
		return;
	case STORY_ACTOR_START_ABSENT_PLAYERS:
		story_actor_start_absent_players(script, object);
		return;
	case STORY_ACTOR_PLAY_KIND_SOUND:
		story_actor_play_kind_sound(script, object);
		return;
	case STORY_ACTOR_WAIT_FOR_FLOOR:
		story_actor_wait_for_floor(object, script);
		return;
	case STORY_ACTOR_PLAY_SOUND_IF_PLAYER:
		story_actor_play_sound_if_player(script, object);
		return;
	case STORY_ACTOR_PLAYER_SPEAKS:
		story_actor_player_speaks(script, object);
		return;
	case STORY_ACTOR_TOGGLE_REPEAT_SOUND:
		story_actor_toggle_repeat_sound(script, object);
		return;
	case STORY_ACTOR_TOGGLE_FLAG:
		story_actor_toggle_flag_08(script, object);
		return;
	case STORY_ACTOR_WAIT_OR_PRESSES:
		story_actor_wait_or_presses(object, script);
		return;
	case STORY_ACTOR_STOP:
		story_actor_stop(script, object);
		return;
	}
}

/* Script operation: sets the actor's kind and animation. */
void story_actor_set_kind(const uint8_t *script, struct object *object)
{
	object->kind = *script;
	object->animation = script[1];
	script += 2;
	story_actor_continue(script, object);
}

/* Script operation: sets the actor's animation. */
void story_actor_set_animation(const uint8_t *script, struct object *object)
{
	object->animation = *script;
	script++;
	story_actor_continue(script, object);
}

/* Script operation: sets the actor's place. */
void story_actor_set_place(const uint8_t *script, struct object *object)
{
	object->x = data_word(script);
	object->y = data_word(script + 2);
	object->z = data_word(script + 4);
	script += 6;
	story_actor_continue(script, object);
}

/* Script operation: sets the actor's speeds. */
void story_actor_set_speeds(const uint8_t *script, struct object *object)
{
	object->x_speed = data_word(script);
	object->y_speed = data_word(script + 2);
	object->z_speed = data_word(script + 4);
	script += 6;
	story_actor_continue(script, object);
}

/* Script operation: sets what the actor adds to its speeds each frame. */
void story_actor_set_accelerations(const uint8_t *script, struct object *object)
{
	object->story_actor.acceleration_x = data_word(script);
	object->story_actor.acceleration_y = data_word(script + 2);
	object->story_actor.acceleration_z = data_word(script + 4);
	script += 6;
	story_actor_continue(script, object);
}

/* Script operation: walks to an object without turning to face its way. */
void story_actor_walk_to_without_turning(const uint8_t *script, struct object *object)
{
	object->story_actor.script_flags |= 1u;
	story_actor_walk_to_object_in(script, object);
}

/* Script operation: walks to its partner object, its second sprite. */
void story_actor_walk_to_partner(const uint8_t *script, struct object *object)
{
	struct object *target = NULL;
	struct object *actor_as_number = NULL;

	actor_as_number = object;
	target = AFTER(actor_as_number, 1);
	story_actor_set_target(script, target, object);
}

/* Script operation: walks to an object, facing its way. */
void story_actor_walk_to(const uint8_t *script, struct object *object)
{
	object->story_actor.script_flags &= ~1u;
	story_actor_walk_to_object_in(script, object);
}

/* Takes as its target the object a variable named in the script holds */
void story_actor_walk_to_object_in(const uint8_t *script, struct object *object)
{
	struct object *object_2 = NULL;

	object_2 = OBJECT(OBJECT_VARIABLE(data_word(script))->object);
	script += 2;
	story_actor_set_target(script, object_2, object);
}

/* Its target, how far before it to stop, and its speed */
void story_actor_set_target(const uint8_t *script, struct object *target, struct object *object)
{
	object->story_actor.script_target = ADDRESS(target);
	object->story_actor.target_margin = *script;
	object->story_actor.walk_speed = script[1];
	script += 2;
	story_actor_continue(script, object);
}

/* Script operation: puts in the players, their partners, or a child actor that the actor keeps. */
void story_actor_put_in(struct object *actor, const uint8_t *script)
{
	struct story_child_slot *child_slot = NULL;
	const struct child_object *child_record = NULL;
	uint32_t none_left = 0, slot_found = 0;
	uint8_t put_kind = 0, present_bits = 0;
	struct object *player = NULL, *object = NULL;

	child_record = DATA_AT(struct child_object, script);
	put_kind = child_record->list;
	if (put_kind != 4u)
	{
		if (put_kind != 5u)
		{
			vector_spawn_child(actor, &object, &slot_found, child_record);
			script += 8;
			if (slot_found == 0u)
			{
				story_actor_continue(script, actor);
				return;
			}
			if (child_record->list == 2u)
			{
				story_actor_continue(script, actor);
				return;
			}
			child_slot = STORY_CHILD_SLOT(ADDRESS(&actor->story_actor.child_actor_1));
			for (ram.story_players_left = 0xBu; ram.story_players_left != 0u; ram.story_players_left--)
			{
				if (child_slot->child == 0u)
				{
					child_slot->child = ADDRESS(object);
					break;
				}
				child_slot = AFTER(child_slot, 1);
			}
			story_actor_continue(script, actor);
			return;
		}
		ram.story_players_left = 4u;
		object = OBJECT_NUMBER(1);
		for (;;)
		{
			if (object->flags != OBJECT_FREE)
			{
				object = AFTER(object, 2);
				if (--ram.story_players_left == 0u)
					break;
				continue;
			}
			object->flags = OBJECT_HIDDEN;
			object->x = child_record->dx + actor->x;
			object->y = child_record->dy + actor->y;
			object->z = child_record->dz + actor->z;
			object->parameter = child_record->state;
			script += 8;
			story_actor_continue(script, actor);
			return;
		}
		script += 8;
		story_actor_continue(script, actor);
		return;
	}
	ram.story_player_bits = ram.players_present;
	player = story_first_player();
	do
	{
		AFTER(player, 1)->flags = OBJECT_FREE;
		present_bits = ram.story_player_bits;
		ram.story_player_bits = present_bits >> 1;
		if (present_bits & 1u)
			player->flags = OBJECT_HIDDEN;
		player->parameter = child_record->state;
		player->kind = 4u - ram.story_players_left + child_record->type;
		story_next_player(&player, &none_left);
	} while (none_left == 0u);
	script += 8;
	story_actor_continue(script, actor);
}

/* Script operation: waits the given number of frames. */
void story_actor_wait(struct object *object, const uint8_t *script)
{
	object->story_actor.wait = *script;
	object->story_actor.script = data_place(script + 1);
	story_actor_finish_frame(object);
}

/* Script operation: sets what the actor adds to its x and y speeds. */
void story_actor_set_accelerations_xy(const uint8_t *script, struct object *object)
{
	object->story_actor.acceleration_x = data_word(script);
	object->story_actor.acceleration_y = data_word(script + 2);
	script += 4;
	story_actor_continue(script, object);
}

/* Script operation: lines the four players up in a random order. */
void story_actor_line_up_players(const uint8_t *script, struct object *object)
{
	uint32_t none_left = 0;
	uint8_t offset_low = 0, x_step = 0;
	uint16_t offset = 0, back_product = 0, z_offset = 0;
	const uint8_t *line_offsets = NULL;
	struct object *player = NULL;

	line_offsets = &player_line_up_orders[ram.random_number & 0xCu];
	player = story_first_player();
	do
	{
		offset_low = 4u - ram.story_players_left;
		x_step = script[6];
		if ((x_step & 0x80u) != 0u)
		{
			back_product = (uint8_t)-x_step * offset_low;
			offset = -back_product;
		}
		else
			offset = x_step * offset_low;
		player->x = offset + data_word(script);
		player->y = data_word(script + 2);
		z_offset = script[7] * *line_offsets;
		line_offsets++;
		player->z = z_offset + data_word(script + 4);
		story_next_player(&player, &none_left);
	} while (none_left == 0u);
	script += 8;
	story_actor_continue(script, object);
}

/* Script operation: gives the actor a hit box. */
void story_actor_set_hit_box(const uint8_t *script, struct object *object)
{
	object->flags |= OBJECT_HITTABLE;
	object->box_width = *script;
	object->box_depth = script[1];
	object->box_height = script[2];
	script += 3;
	story_actor_continue(script, object);
}

/* Operation 20: a sound, if that player's object is in use */
void story_actor_play_sound_if_player(const uint8_t *script, struct object *object)
{
	struct object *player_object = NULL;
	uint16_t sound_command = 0;

	sound_command = data_word(script);
	player_object = AFTER(OBJECT_NUMBER(0), 2u * script[2]);
	script += 3;
	if (player_object->flags == OBJECT_FREE)
	{
		story_actor_continue(script, object);
		return;
	}
	vector_queue_sound(sound_command);
	story_actor_continue(script, object);
}

/* Script operation: plays a sound picked by the actor's kind (a character's voice). */
void story_actor_play_kind_sound(const uint8_t *script, struct object *object)
{
	uint16_t kind_command = 0;

	kind_command = object->kind + data_word(script);
	script += 2;
	vector_queue_sound(kind_command);
	story_actor_continue(script, object);
}

/* Script operation: plays a sound. */
void story_actor_play_sound(const uint8_t *script, struct object *object)
{
	uint16_t command = 0;

	command = data_word(script);
	script += 2;
	vector_queue_sound(command);
	story_actor_continue(script, object);
}

/* Script operation: stops the actor's script for good. */
void story_actor_halt(struct object *object, const uint8_t *script)
{
	object->story_actor.script_flags |= 4u;
	object->story_actor.script = data_place(script);
	story_actor_finish_frame(object);
}

/* Script operation: sets the actor's sprite attributes and restarts its animation. */
void story_actor_set_attributes(const uint8_t *script, struct object *object)
{
	object->attributes = *script;
	script++;
	object->animation_flags |= ANIMATION_DRAW_NOW;
	story_actor_continue(script, object);
}

/* Script operation: flips the actor's in-the-air flag. */
void story_actor_toggle_airborne(const uint8_t *script, struct object *object)
{
	object->flags ^= OBJECT_IN_AIR;
	story_actor_continue(script, object);
}

/* Script operation: waits until the object a script variable holds has its own wait down to 1. */
void story_actor_wait_for_object(struct object *object, const uint8_t *script)
{
	struct object_variable *object_variable = NULL;

	object_variable = OBJECT_VARIABLE(data_word(script));
	object->behaviour = object_variable->object;
	object->story_actor.script = data_place(script + 2);
	story_actor_finish_frame(object);
}

/* Operation 11: asks for the players and waits for them, then clears their fields */
void story_actor_wait_for_players(const uint8_t *script, struct object *object)
{
	if (ram.players_all_idle != 0u)
	{
		story_actor_continue(script, object);
		return;
	}
	object->action_step = 1u;
	ram.players_stop_request = 1u;
	object->story_actor.script = data_place(script);
	story_actor_finish_frame(object);
}

/* Operation 12: a random player present takes an animation facing an object */
void story_actor_random_player_faces(const uint8_t *script, struct object *object)
{
	uint8_t attributes = 0;
	struct object *player = NULL;
	int16_t other_x = 0;

	player = story_random_player();
	player->animation = *script;
	attributes = player->attributes & ~OBJECT_FACES_LEFT;
	other_x = OBJECT(OBJECT_VARIABLE(data_word(script + 1))->object)->x;
	script += 3;
	if (other_x < (int16_t)player->x)
		attributes |= OBJECT_FACES_LEFT;
	player->attributes = attributes;
	story_actor_continue(script, object);
}

/* Operation 13: the players not in one animation take another */
void story_actor_set_players_animation(const uint8_t *script, struct object *object)
{
	uint32_t none_left = 0;
	struct object *player = NULL;

	player = story_first_player();
	do
	{
		if (player->flags == OBJECT_FREE && player->animation != *script)
			player->animation = script[1];
		story_next_player(&player, &none_left);
	} while (none_left == 0u);
	script += 2;
	story_actor_continue(script, object);
}

/* Operation 14: faces the object a variable holds */
void story_actor_face_object(const uint8_t *script, struct object *object)
{
	int16_t other_x = 0;
	uint8_t attributes = 0;

	attributes = object->attributes & ~OBJECT_FACES_LEFT;
	other_x = OBJECT(OBJECT_VARIABLE(data_word(script))->object)->x;
	script += 2;
	if (other_x < (int16_t)object->x)
		attributes |= OBJECT_FACES_LEFT;
	object->attributes = attributes;
	object->animation_flags |= ANIMATION_DRAW_NOW;
	story_actor_continue(script, object);
}

/* Operation 15: waits until it is down to a height */
void story_actor_wait_for_height(struct object *object, const uint8_t *script)
{
	object->story_actor.landing_height = *script + 1u;
	ram.players_stop_request = object->story_actor.landing_height;
	object->story_actor.script = data_place(script + 1);
	story_actor_finish_frame(object);
}

/* Operation 16: puts in a child actor it does not keep */
void story_actor_put_in_child(struct object *object, const uint8_t *script)
{
	struct object *operations = NULL;
	uint32_t slot_found = 0;

	vector_spawn_child(object, &operations, &slot_found, DATA_AT(struct child_object, script));
	script += 8;
	story_actor_continue(script, object);
}

/* Operation 17: waits for the camera to reach an x */
void story_actor_wait_for_camera(struct object *object, const uint8_t *script)
{
	object->story_actor.camera_wait = data_word(script);
	object->story_actor.script = data_place(script + 2);
	story_actor_finish_frame(object);
}

/* Operation 18: writes a byte to a variable */
void story_actor_set_variable(const uint8_t *script, struct object *object)
{
	BYTE_VARIABLE(data_word(script))->value = script[2];
	script += 3;
	story_actor_continue(script, object);
}

/* Operation 19: the four players hold nothing any more, then the next operation. */
void story_actor_drop_players_held(const uint8_t *script, struct object *object)
{
	OBJECT_NUMBER(0)->player.held = 0u;
	OBJECT_NUMBER(2)->player.held = 0u;
	OBJECT_NUMBER(4)->player.held = 0u;
	OBJECT_NUMBER(6)->player.held = 0u;
	story_actor_continue(script, object);
}

/* Script operation: waits until the actor reaches an x on the screen. */
void story_actor_wait_for_x(struct object *object, const uint8_t *script)
{
	object->story_actor.x_wait = data_word(script) + 1u;
	object->story_actor.script = data_place(script + 2);
	story_actor_finish_frame(object);
}

/* Script operation: puts the four players at offsets from a place, and maybe shows them. */
void story_actor_place_players(const uint8_t *script, struct object *object)
{
	uint8_t run_in = 0;
	uint32_t none_left = 0;
	struct object *player = NULL;
	const struct story_player_offset *place_offset = NULL;

	ram.place_players_x = data_word(script);
	ram.place_players_y = data_word(script + 2);
	script += 4;
	place_offset = story_player_place_offsets;
	player = story_first_player();
	do
	{
		player->x = place_offset->x + ram.place_players_x;
		player->y = place_offset->y + ram.place_players_y;
		place_offset++;
		story_next_player(&player, &none_left);
	} while (none_left == 0u);
	run_in = *script;
	script++;
	if (run_in == 0u)
	{
		story_actor_continue(script, object);
		return;
	}
	OBJECT_NUMBER(0)->flags = OBJECT_HIDDEN;
	OBJECT_NUMBER(2)->flags = OBJECT_HIDDEN;
	OBJECT_NUMBER(4)->flags = OBJECT_HIDDEN;
	OBJECT_NUMBER(6)->flags = OBJECT_HIDDEN;
	story_actor_continue(script, object);
}

/* Script operation: the players not playing take one of four scripts, picked at random. */
void story_actor_start_absent_players(const uint8_t *script, struct object *object)
{
	uint16_t absent_place = 0;
	uint32_t none_left = 0;
	uint8_t playing = 0;
	struct object *player = NULL;
	uint8_t playing_bits = 0;

	absent_place = story_scripts[(ram.random_number & 6u) / 2u + 0x40];
	playing = ram.players_playing;
	player = story_first_player();
	do
	{
		playing_bits = playing;
		playing = playing_bits >> 1;
		if ((playing_bits & 1u) == 0u)
		{
			player->target_dx = (player->target_dx & 0xFF00u) | 0x1u;
			player->target_dy = absent_place;
		}
		story_next_player(&player, &none_left);
	} while (none_left == 0u);
	story_actor_continue(script, object);
}

/* Script operation: waits until the floor under the actor is a given one. */
void story_actor_wait_for_floor(struct object *object, const uint8_t *script)
{
	object->zoom_y = *script;
	object->zoom_x = 1u;
	object->story_actor.script = data_place(script + 1);
	story_actor_finish_frame(object);
}

/* Operation 21: a random player present speaks the line, its balloon over it */
void story_actor_player_speaks(const uint8_t *script, struct object *object)
{
	uint16_t voice = 0;
	struct object *player = NULL;

	player = story_random_player();
	voice = data_word(script + player->kind * 2);
	if (voice >= VOICE_MAGGIE_MARGE && voice <= VOICE_MAGGIE_LISA)
	{
		AFTER(player, 1)->parameter = 0x33u;
		AFTER(player, 1)->flags = OBJECT_HIDDEN;
		AFTER(player, 1)->x = player->x;
		AFTER(player, 1)->y = player->y - 2u;
		AFTER(player, 1)->z = player->z + 0x42u;
		vector_queue_sound(voice);
		script += 8;
		story_actor_continue(script, object);
		return;
	}
	if (voice < VOICE_STORY_MARGE || voice > VOICE_STORY_LISA)
	{
		vector_queue_sound(voice);
		script += 8;
		story_actor_continue(script, object);
		return;
	}
	AFTER(player, 1)->animation = player->kind - 0x6Cu;
	AFTER(player, 1)->kind = KIND_SPEECH_BALLOONS_2;
	AFTER(player, 1)->parameter = 0x13u;
	AFTER(player, 1)->flags = OBJECT_HIDDEN;
	AFTER(player, 1)->x = player->x;
	AFTER(player, 1)->y = player->y - 2u;
	AFTER(player, 1)->z = player->z + 0x42u;
	vector_queue_sound(voice);
	script += 8;
	story_actor_continue(script, object);
}

/* Script operation: starts or stops a sound that repeats every 16 frames. */
void story_actor_toggle_repeat_sound(const uint8_t *script, struct object *object)
{
	object->story_actor.script_flags ^= 2u;
	story_actor_continue(script, object);
}

/* Script operation: flips one of the actor's script flags, then goes on to the next operation. */
void story_actor_toggle_flag_08(const uint8_t *script, struct object *object)
{
	object->story_actor.script_flags ^= 8u;
	story_actor_continue(script, object);
}

/* Operation 24: waits, its player's presses shortening the wait */
void story_actor_wait_or_presses(struct object *object, const uint8_t *script)
{
	object->story_actor.script_flags |= 0x10u;
	object->damage = *script;
	object->attack = script[1];
	object->story_actor.script = data_place(script + 2);
	story_actor_finish_frame(object);
}

/* Operation 25: stops it (speeds and accelerations cleared) */
void story_actor_stop(const uint8_t *script, struct object *object)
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
void story_actor_continue(const uint8_t *script, struct object *object)
{
	story_actor_next_operation(script, object);
}

/* Runs its children (and the players during a story), and removes it off the screen */
void story_actor_finish_frame(struct object *object)
{
	uint8_t actor_script = 0, count = 0;
	int16_t x_now = 0, z_now = 0;
	struct story_child_slot *child_slot = NULL;
	struct object *saved_actor = NULL;
	struct object *slot_child = NULL;

	if (ADDRESS(object) < ADDRESS(OBJECT_NUMBER(0)) || ADDRESS(object) > ADDRESS(OBJECT_NUMBER(7)))
	{
		saved_actor = object;
		child_slot = STORY_CHILD_SLOT(ADDRESS(&object->story_actor.child_actor_1));
		for (count = 0u; count < 0xBu; count++)
		{
			slot_child = OBJECT(child_slot->child);
			child_slot = AFTER(child_slot, 1);
			object = slot_child;
			if (ADDRESS(slot_child) != 0u)
				story_actor_run(object);
		}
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
	if (x_now < 0x190 && x_now >= 0)
	{
		z_now = object->z;
		if (z_now < 0x280 && z_now > -0x200)
			return;
	}
	story_actor_remove(object);
}

/* Removes the actor and its place in its parent's list; removing the story's main actor ends the story
   and hands the players back. */
void story_actor_remove(struct object *object)
{
	uint32_t none_left = 0;
	struct object *parent = NULL, *player = NULL;
	struct story_child_slot *child_slot = NULL;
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
		object->flags = OBJECT_FREE;
		player = story_first_player();
		do
		{
			if (player->flags != OBJECT_FREE)
			{
				player->player.player_state = 0u;
				AFTER(player, 1)->player.player_state = 0u;
				AFTER(player, 1)->flags = OBJECT_FREE;
				player->attributes &= ~OBJECT_FACES_LEFT;
				player->x_speed = 0;
				player->y_speed = 0;
				player->z_speed = 0;
				fill_bytes(ADDRESS(player) + 0x1Cu, 0u, 0x3Du);
				player->player.status |= 2u;
			}
			AFTER(player, 1)->flags = OBJECT_FREE;
			AFTER(player, 1)->player.player_state = 0u;
			player->kind = 4u - ram.story_players_left;
			story_next_player(&player, &none_left);
		} while (none_left == 0u);
		parent = object;
		story_actor_remove_children(parent);
		return;
	}
	object->flags = OBJECT_FREE;
	child_slot = STORY_CHILD_SLOT(object->parent + 0x43u);
	ram.story_players_left = 0xBu;
	for (;;)
	{
		child_slot_at = child_slot;
		child_slot = AFTER(child_slot_at, 1);
		if (ADDRESS(object) == child_slot_at->child)
			break;
		if (--ram.story_players_left == 0u)
			return;
	}
	AFTER(child_slot, -1)->child = 0u;
}

/* Removes an actor's children and theirs */
void story_actor_remove_children(struct object *parent_2)
{
	uint8_t count = 0;
	struct object *child = NULL;
	struct story_child_slot *child_slot = NULL;

	child_slot = STORY_CHILD_SLOT(ADDRESS(&parent_2->story_actor.child_actor_1));
	for (count = 0u; count < 0xBu; count++)
	{
		child = OBJECT(child_slot->child);
		child_slot = AFTER(child_slot, 1);
		if (ADDRESS(child) != 0u)
		{
			child->flags = OBJECT_FREE;
			story_actor_remove_children(child);
		}
	}
}

/* Returns a random player who is present, or else the first one present. */
struct object *story_random_player(void)
{
	uint32_t none_left = 0;
	uint8_t kind = 0;
	struct object *player = NULL;
	struct object *random_player = NULL;
	uint8_t player_bits = 0, first_bits = 0;

	ram.story_player_bits = ram.players_present;
	random_player = OBJECT_NUMBER(2u * (ram.random_number & 3u));
	for (kind = random_player->kind; kind != KIND_MARGE; kind--)
		ram.story_player_bits >>= 1;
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

/* Returns Marge's object and sets the count of players left to four. */
struct object *story_first_player(void)
{
	ram.story_players_left = 4u;
	return OBJECT_NUMBER(0);
}

/* The next player's object, counting down */
void story_next_player(struct object **p_player, uint32_t *p_none_left)
{
	*p_player = AFTER(*p_player, 2);
	ram.story_players_left--;
	*p_none_left = ram.story_players_left == 0u;
}
