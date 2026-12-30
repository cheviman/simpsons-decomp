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

/* Shows an actor, still and not zoomed, its record cleared but for its parent and its script's number, at
   the start of that script. */
static void story_actor_start_script(struct object *object)
{
	object->flags = OBJECT_SHOWN;
	object->zoom_x = 0;
	object->zoom_y = 0;
	object->x_speed = 0;
	object->y_speed = 0;
	object->z_speed = 0;
	struct object *parent = parent_of(object);
	uint8_t script_number = object->story_actor.script_number;
	CLEAR_FIELDS(object, action, story_actor.child_actor_11);
	object->story_actor.script_number = script_number;
	set_parent(object, parent);
	object->story_actor.wait = 1;
	object->story_actor.script = story_scripts[script_number & 0x7F];
}

/* A press of the player the actor is makes its count longer, by less each time. */
static void story_actor_take_press(struct object *object)
{
	if (ELEMENT(ram.player_controls, 4 * object->kind + 2) != 0)
	{
		uint8_t press_bonus = object->attack;

		if (press_bonus != 0)
		{
			press_bonus--;
			object->attack = press_bonus;
			press_bonus += object->damage;
			if (press_bonus <= 224)
				object->damage = press_bonus;
		}
	}
}

/* True while what the actor's script waits for has not come: another actor, the players standing still, the
   camera at a place, a count that the player's presses may slow, a landing, a place reached, its time, or a
   level of the floor. */
static bool story_actor_waits(struct object *object)
{
	if (object->story_actor.script_flags & 4)
		return true;
	struct object *awaited_actor = OBJECT(object->behaviour);
	if (awaited_actor != NO_OBJECT)
	{
		if (awaited_actor->story_actor.wait != 1)
			return true;
		object->behaviour = 0;
		return false;
	}
	if (object->action_step != 0)
	{
		if (!ram.players_all_idle)
			return true;
		object->action_step = 0;
		story_clear_player(OBJECT_NUMBER(0));
		story_clear_player(OBJECT_NUMBER(2));
		story_clear_player(OBJECT_NUMBER(4));
		story_clear_player(OBJECT_NUMBER(6));
		return false;
	}
	int16_t awaited_camera_x = object->story_actor.camera_wait;
	if (awaited_camera_x != 0)
	{
		if ((int16_t)ram.camera_x <= awaited_camera_x)
			return true;
		object->story_actor.camera_wait = 0;
		return false;
	}
	if (object->story_actor.script_flags & 0x10)
	{
		story_actor_take_press(object);
		if (--object->damage != 0)
			return true;
		object->story_actor.script_flags &= 0xEF;
		return false;
	}
	uint8_t awaited_height = object->story_actor.landing_height;
	if (awaited_height != 0)
	{
		if (awaited_height < object->z)
			return true;
		object->z = (uint8_t)(awaited_height - 1);
		object->z_fraction = 0;
		object->story_actor.landing_height = 0;
		return false;
	}
	int16_t x_wait = object->story_actor.x_wait;
	if (x_wait != 0)
	{
		x_wait -= ram.camera_x;
		if ((int16_t)object->x < x_wait)
			return true;
		object->x = x_wait - 1;
		object->x_fraction = 0;
		object->story_actor.x_wait = 0;
		return false;
	}
	if (!(object->zoom_x | object->zoom_y))
	{
		if (--object->story_actor.wait != 0)
			return true;
		return false;
	}
	if ((vector_floor_ahead(object) & 0xF) != object->zoom_y)
		return true;
	object->zoom_x = 0;
	object->zoom_y = 0;
	return false;
}

/* Walks the actor to its target, looking where it goes. True when it was there already: it has stopped and
   gone on with its script. */
static bool story_actor_walk_to_target(struct object *object, struct object *target)
{
	ram.actor_reach = object->box_width;
	uint16_t negative_margin = (int8_t)-object->story_actor.target_margin;
	ram.actor_reach_centre_x = negative_margin + object->x;
	if ((int16_t)(ram.actor_reach_centre_x - ram.actor_reach) < (int16_t)target->x)
	{
		if ((int16_t)target->x < (int16_t)(ram.actor_reach_centre_x + ram.actor_reach))
		{
			ram.actor_reach = object->box_depth;
			if ((int16_t)(object->y - ram.actor_reach) < target->y)
			{
				if (target->y < (int16_t)(object->y + ram.actor_reach))
				{
					object->x_speed = 0;
					object->y_speed = 0;
					object->z_speed = 0;
					set_script_target(object, NO_OBJECT);
					object->animation_flags |= ANIMATION_HELD;
					set_script_target(object, NO_OBJECT);
					story_actor_next_operation(LIST_OF(STORIES_DATA, uint8_t, object->story_actor.script), object);
					return true;
				}
			}
		}
	}
	int8_t margin = object->story_actor.target_margin;
	uint8_t kind = object->kind;
	if (kind <= KIND_LISA)
		margin = kind * margin - object->story_actor.target_margin - (object->story_actor.target_margin >> 1);
	uint8_t direction = vector_direction_to_offset(object, target, margin);
	vector_set_speed_by_direction(object, direction, object->story_actor.walk_speed);
	if (!(object->story_actor.script_flags & 1))
	{
		object->attributes &= ~OBJECT_FACES_LEFT;
		if (object->x_speed < 0)
			object->attributes |= OBJECT_FACES_LEFT;
	}
	return false;
}

/* Runs a story actor: starts its script, walks it, and when its wait is over runs its operations */
void story_actor_run(struct object *object)
{
	uint8_t flags = object->flags;

	if (flags != OBJECT_FREE)
	{
		if (flags == OBJECT_HIDDEN)
			story_actor_start_script(object);
	}
	else
	{
		if (object != OBJECT_NUMBER(32))
			return;
		story_actor_start_script(object);
	}
	if (object != OBJECT_NUMBER(32))
	{
		struct object *walk_target = script_target_of(object);

		if (walk_target != NO_OBJECT)
		{
			if (story_actor_walk_to_target(object, walk_target))
				return;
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
	if ((object->story_actor.script_flags & 2) && !(ram.frame_count & 0xF))
		vector_queue_sound(SOUND_CAR);
	if (story_actor_waits(object))
	{
		story_actor_finish_frame(object);
		return;
	}
	set_script_target(object, NO_OBJECT);
	story_actor_next_operation(LIST_OF(STORIES_DATA, uint8_t, object->story_actor.script), object);
}

/* Clears a player's fields from 28 on, as a story hands the players back */
void story_clear_player(struct object *player)
{
	CLEAR_FIELDS(player, action, per_kind_56);
}

/* Runs its script's next operation; FF ends it */
void story_actor_next_operation(const uint8_t *script, struct object *object)
{
	uint8_t operation = *script;

	script++;
	if (operation == 0xFF)
	{
		story_actor_remove(object);
		return;
	}
	switch (operation & 0x7F)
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
	object->story_actor.script_flags |= 1;
	story_actor_walk_to_object_in(script, object);
}

/* Script operation: walks to its partner object, its second sprite. */
void story_actor_walk_to_partner(const uint8_t *script, struct object *object)
{
	story_actor_set_target(script, AFTER(object, 1), object);
}

/* Script operation: walks to an object, facing its way. */
void story_actor_walk_to(const uint8_t *script, struct object *object)
{
	object->story_actor.script_flags &= ~1;
	story_actor_walk_to_object_in(script, object);
}

/* Takes as its target the object a variable named in the script holds */
void story_actor_walk_to_object_in(const uint8_t *script, struct object *object)
{
	struct object *target = object_in(OBJECT_VARIABLE(data_word(script)));

	script += 2;
	story_actor_set_target(script, target, object);
}

/* Its target, how far before it to stop, and its speed */
void story_actor_set_target(const uint8_t *script, struct object *target, struct object *object)
{
	set_script_target(object, target);
	object->story_actor.target_margin = *script;
	object->story_actor.walk_speed = script[1];
	script += 2;
	story_actor_continue(script, object);
}

/* Puts the players of the game in a scene, in the state the script says. */
static void story_put_players_in(const struct child_object *child_record)
{
	ram.story_player_bits = ram.players_present;
	struct object *player = story_first_player();
	do
	{
		AFTER(player, 1)->flags = OBJECT_FREE;
		uint8_t present_bits = ram.story_player_bits;
		ram.story_player_bits = present_bits >> 1;
		if (present_bits & 1)
			player->flags = OBJECT_HIDDEN;
		player->parameter = child_record->state;
		player->kind = 4 - ram.story_players_left + child_record->type;
		player = story_next_player(player);
	} while (ram.story_players_left != 0);
}

/* Script operation: puts in the players, their partners, or a child actor that the actor keeps. */
void story_actor_put_in(struct object *actor, const uint8_t *script)
{
	const struct child_object *child_record = DATA_AT(struct child_object, script);
	uint8_t put_kind = child_record->list;

	if (put_kind != 4)
	{
		if (put_kind != 5)
		{
			struct object *object = vector_spawn_child(actor, child_record);

			script += 8;
			if (object != NULL && child_record->list != 2)
			{
				struct story_child_slot *child_slot = STORY_CHILD_SLOT(ADDRESS(&actor->story_actor.child_actor_1));

				for (ram.story_players_left = 11; ram.story_players_left != 0; ram.story_players_left--)
				{
					if (child_in(child_slot) == NO_OBJECT)
					{
						set_child_in(child_slot, object);
						break;
					}
					child_slot = AFTER(child_slot, 1);
				}
			}
			story_actor_continue(script, actor);
			return;
		}
		ram.story_players_left = 4;
		struct object *object = OBJECT_NUMBER(1);
		for (;;)
		{
			if (object->flags != OBJECT_FREE)
			{
				object = AFTER(object, 2);
				if (--ram.story_players_left == 0)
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
	story_put_players_in(child_record);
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
	const uint8_t *line_offsets = &player_line_up_orders[ram.random_number & 0xC];
	struct object *player = story_first_player();

	do
	{
		uint8_t offset_low = 4 - ram.story_players_left;
		uint8_t x_step = script[6];
		uint16_t offset;

		if (x_step & 0x80)
		{
			uint16_t back_product = (uint8_t)-x_step * offset_low;

			offset = -back_product;
		}
		else
			offset = x_step * offset_low;
		player->x = offset + data_word(script);
		player->y = data_word(script + 2);
		uint16_t z_offset = script[7] * *line_offsets;
		line_offsets++;
		player->z = z_offset + data_word(script + 4);
		player = story_next_player(player);
	} while (ram.story_players_left != 0);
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
	uint16_t sound_command = data_word(script);
	struct object *player_object = OBJECT_NUMBER(2 * script[2]);

	script += 3;
	if (player_object->flags != OBJECT_FREE)
		vector_queue_sound(sound_command);
	story_actor_continue(script, object);
}

/* Script operation: plays a sound picked by the actor's kind (a character's voice). */
void story_actor_play_kind_sound(const uint8_t *script, struct object *object)
{
	uint16_t kind_command = object->kind + data_word(script);

	script += 2;
	vector_queue_sound(kind_command);
	story_actor_continue(script, object);
}

/* Script operation: plays a sound. */
void story_actor_play_sound(const uint8_t *script, struct object *object)
{
	uint16_t command = data_word(script);

	script += 2;
	vector_queue_sound(command);
	story_actor_continue(script, object);
}

/* Script operation: stops the actor's script for good. */
void story_actor_halt(struct object *object, const uint8_t *script)
{
	object->story_actor.script_flags |= 4;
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
	object->behaviour = OBJECT_VARIABLE(data_word(script))->object;
	object->story_actor.script = data_place(script + 2);
	story_actor_finish_frame(object);
}

/* Operation 11: asks for the players and waits for them, then clears their fields */
void story_actor_wait_for_players(const uint8_t *script, struct object *object)
{
	if (ram.players_all_idle)
	{
		story_actor_continue(script, object);
		return;
	}
	object->action_step = 1;
	ram.players_stop_request = 1;
	object->story_actor.script = data_place(script);
	story_actor_finish_frame(object);
}

/* Operation 12: a random player present takes an animation facing an object */
void story_actor_random_player_faces(const uint8_t *script, struct object *object)
{
	struct object *player = story_random_player();

	player->animation = *script;
	uint8_t attributes = player->attributes & ~OBJECT_FACES_LEFT;
	int16_t other_x = object_in(OBJECT_VARIABLE(data_word(script + 1)))->x;
	script += 3;
	if (other_x < (int16_t)player->x)
		attributes |= OBJECT_FACES_LEFT;
	player->attributes = attributes;
	story_actor_continue(script, object);
}

/* Operation 13: the players not in one animation take another */
void story_actor_set_players_animation(const uint8_t *script, struct object *object)
{
	struct object *player = story_first_player();

	do
	{
		if (player->flags == OBJECT_FREE && player->animation != *script)
			player->animation = script[1];
		player = story_next_player(player);
	} while (ram.story_players_left != 0);
	script += 2;
	story_actor_continue(script, object);
}

/* Operation 14: faces the object a variable holds */
void story_actor_face_object(const uint8_t *script, struct object *object)
{
	uint8_t attributes = object->attributes & ~OBJECT_FACES_LEFT;
	int16_t other_x = object_in(OBJECT_VARIABLE(data_word(script)))->x;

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
	object->story_actor.landing_height = *script + 1;
	ram.players_stop_request = object->story_actor.landing_height;
	object->story_actor.script = data_place(script + 1);
	story_actor_finish_frame(object);
}

/* Operation 16: puts in a child actor it does not keep */
void story_actor_put_in_child(struct object *object, const uint8_t *script)
{
	vector_spawn_child(object, DATA_AT(struct child_object, script));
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
	set_held_object(OBJECT_NUMBER(0), NO_OBJECT);
	set_held_object(OBJECT_NUMBER(2), NO_OBJECT);
	set_held_object(OBJECT_NUMBER(4), NO_OBJECT);
	set_held_object(OBJECT_NUMBER(6), NO_OBJECT);
	story_actor_continue(script, object);
}

/* Script operation: waits until the actor reaches an x on the screen. */
void story_actor_wait_for_x(struct object *object, const uint8_t *script)
{
	object->story_actor.x_wait = data_word(script) + 1;
	object->story_actor.script = data_place(script + 2);
	story_actor_finish_frame(object);
}

/* Script operation: puts the four players at offsets from a place, and maybe shows them. */
void story_actor_place_players(const uint8_t *script, struct object *object)
{
	ram.place_players_x = data_word(script);
	ram.place_players_y = data_word(script + 2);
	script += 4;
	const struct story_player_offset *place_offset = story_player_place_offsets;
	struct object *player = story_first_player();
	do
	{
		player->x = place_offset->x + ram.place_players_x;
		player->y = place_offset->y + ram.place_players_y;
		place_offset++;
		player = story_next_player(player);
	} while (ram.story_players_left != 0);
	uint8_t run_in = *script;
	script++;
	if (run_in)
	{
		OBJECT_NUMBER(0)->flags = OBJECT_HIDDEN;
		OBJECT_NUMBER(2)->flags = OBJECT_HIDDEN;
		OBJECT_NUMBER(4)->flags = OBJECT_HIDDEN;
		OBJECT_NUMBER(6)->flags = OBJECT_HIDDEN;
	}
	story_actor_continue(script, object);
}

/* Script operation: the players not playing take one of four scripts, picked at random. */
void story_actor_start_absent_players(const uint8_t *script, struct object *object)
{
	uint16_t absent_place = story_scripts[(ram.random_number & 6) / 2 + 64];
	uint8_t playing = ram.players_playing;
	struct object *player = story_first_player();

	do
	{
		uint8_t playing_bits = playing;

		playing >>= 1;
		if (!(playing_bits & 1))
		{
			player->story_actor.wait = 1;
			player->story_actor.script = absent_place;
		}
		player = story_next_player(player);
	} while (ram.story_players_left != 0);
	story_actor_continue(script, object);
}

/* Script operation: waits until the floor under the actor is a given one. */
void story_actor_wait_for_floor(struct object *object, const uint8_t *script)
{
	object->zoom_y = *script;
	object->zoom_x = 1;
	object->story_actor.script = data_place(script + 1);
	story_actor_finish_frame(object);
}

/* Puts a speaker's balloon, the object after it, over its head, hidden yet. */
static void story_put_balloon(struct object *speaker, uint8_t parameter)
{
	AFTER(speaker, 1)->parameter = parameter;
	AFTER(speaker, 1)->flags = OBJECT_HIDDEN;
	AFTER(speaker, 1)->x = speaker->x;
	AFTER(speaker, 1)->y = speaker->y - 2;
	AFTER(speaker, 1)->z = speaker->z + 66;
}

/* Operation 21: a random player present speaks the line, its balloon over it */
void story_actor_player_speaks(const uint8_t *script, struct object *object)
{
	struct object *player = story_random_player();
	uint16_t voice = data_word(script + player->kind * 2);

	if (voice >= VOICE_MAGGIE_MARGE && voice <= VOICE_MAGGIE_LISA)
		story_put_balloon(player, 51);
	else if (voice >= VOICE_STORY_MARGE && voice <= VOICE_STORY_LISA)
	{
		AFTER(player, 1)->animation = player->kind - 0x6C;
		AFTER(player, 1)->kind = KIND_SPEECH_BALLOONS_2;
		story_put_balloon(player, 19);
	}
	vector_queue_sound(voice);
	script += 8;
	story_actor_continue(script, object);
}

/* Script operation: starts or stops a sound that repeats every 16 frames. */
void story_actor_toggle_repeat_sound(const uint8_t *script, struct object *object)
{
	object->story_actor.script_flags ^= 2;
	story_actor_continue(script, object);
}

/* Script operation: flips one of the actor's script flags, then goes on to the next operation. */
void story_actor_toggle_flag_08(const uint8_t *script, struct object *object)
{
	object->story_actor.script_flags ^= 8;
	story_actor_continue(script, object);
}

/* Operation 24: waits, its player's presses shortening the wait */
void story_actor_wait_or_presses(struct object *object, const uint8_t *script)
{
	object->story_actor.script_flags |= 0x10;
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
	if (!is_player(object))
	{
		struct story_child_slot *child_slot = STORY_CHILD_SLOT(ADDRESS(&object->story_actor.child_actor_1));

		for (uint8_t count = 0; count < 11; count++)
		{
			struct object *slot_child = child_in(child_slot);

			child_slot = AFTER(child_slot, 1);
			if (slot_child != NO_OBJECT)
				story_actor_run(slot_child);
		}
	}
	if (object == OBJECT_NUMBER(32) && ram.players_all_idle)
	{
		story_actor_run(OBJECT_NUMBER(0));
		story_actor_run(OBJECT_NUMBER(1));
		story_actor_run(OBJECT_NUMBER(2));
		story_actor_run(OBJECT_NUMBER(3));
		story_actor_run(OBJECT_NUMBER(4));
		story_actor_run(OBJECT_NUMBER(5));
		story_actor_run(OBJECT_NUMBER(6));
		story_actor_run(OBJECT_NUMBER(7));
	}
	if (object == OBJECT_NUMBER(32))
		return;
	uint8_t actor_script = object->parameter;
	if (actor_script == 33 || actor_script == 13)
		return;
	int16_t x_now = object->x;
	if (x_now < 400 && x_now >= 0)
	{
		int16_t z_now = object->z;

		if (z_now < 640 && z_now > -512)
			return;
	}
	story_actor_remove(object);
}

/* Removes the actor and its place in its parent's list; removing the story's main actor ends the story
   and hands the players back. */
void story_actor_remove(struct object *object)
{
	if (object == OBJECT_NUMBER(32))
	{
		ram.scene_running = 0;
		ram.players_stop_request = 0;
		ram.players_all_idle = 0;
		set_stage_kept_object(NO_OBJECT);
		set_stage_kept_object_2(NO_OBJECT);
		ram.unread_kept_word = 0;
		ram.player_drop_x = 0;
		object->flags = OBJECT_FREE;
		struct object *player = story_first_player();
		do
		{
			if (player->flags != OBJECT_FREE)
			{
				player->player.player_state = PLAYER_STAND;
				AFTER(player, 1)->player.player_state = 0;
				AFTER(player, 1)->flags = OBJECT_FREE;
				player->attributes &= ~OBJECT_FACES_LEFT;
				player->x_speed = 0;
				player->y_speed = 0;
				player->z_speed = 0;
				CLEAR_FIELDS(player, damage, per_kind_58);
				player->player.status |= 2;
			}
			AFTER(player, 1)->flags = OBJECT_FREE;
			AFTER(player, 1)->player.player_state = 0;
			player->kind = 4 - ram.story_players_left;
			player = story_next_player(player);
		} while (ram.story_players_left != 0);
		story_actor_remove_children(object);
		return;
	}
	object->flags = OBJECT_FREE;
	struct story_child_slot *child_slot = STORY_CHILD_SLOT(object->parent + 0x43);
	ram.story_players_left = 11;
	for (;;)
	{
		struct story_child_slot *child_slot_at = child_slot;

		child_slot = AFTER(child_slot_at, 1);
		if (object == child_in(child_slot_at))
			break;
		if (--ram.story_players_left == 0)
			return;
	}
	set_child_in(AFTER(child_slot, -1), NO_OBJECT);
}

/* Removes an actor's children and theirs */
void story_actor_remove_children(struct object *parent_2)
{
	struct story_child_slot *child_slot = STORY_CHILD_SLOT(ADDRESS(&parent_2->story_actor.child_actor_1));

	for (uint8_t count = 0; count < 11; count++)
	{
		struct object *child = child_in(child_slot);

		child_slot = AFTER(child_slot, 1);
		if (child != NO_OBJECT)
		{
			child->flags = OBJECT_FREE;
			story_actor_remove_children(child);
		}
	}
}

/* Returns a random player who is present, or else the first one present. */
struct object *story_random_player(void)
{
	ram.story_player_bits = ram.players_present;
	struct object *random_player = OBJECT_NUMBER(2 * (ram.random_number & 3));
	for (uint8_t kind = random_player->kind; kind != KIND_MARGE; kind--)
		ram.story_player_bits >>= 1;
	uint8_t player_bits = ram.story_player_bits;
	ram.story_player_bits = player_bits >> 1;
	if (player_bits & 1)
		return random_player;
	ram.story_player_bits = ram.players_present;
	struct object *player = story_first_player();
	do
	{
		uint8_t first_bits = ram.story_player_bits;

		ram.story_player_bits = first_bits >> 1;
		if (first_bits & 1)
			break;
		player = story_next_player(player);
	} while (ram.story_players_left != 0);
	return player;
}

/* Returns Marge's object and sets the count of players left to four. */
struct object *story_first_player(void)
{
	ram.story_players_left = 4;
	return OBJECT_NUMBER(0);
}

/* The next player's object, counting down */
struct object *story_next_player(struct object *player)
{
	ram.story_players_left--;
	return AFTER(player, 2);
}
