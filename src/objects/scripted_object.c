/**
 *    Name:        objects/scripted_object.c
 *    Description: the object that runs a script of commands (types E8, E9, 2A)
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Runs a scripted object: moves it, then runs its script's commands until one waits */
void scripted_object(struct object *object)
{
	uint32_t no_floor = 0;
	uint8_t floor_value = 0, zoom_flags = 0;
	int8_t floor_height = 0, landing_floor = 0;
	int16_t landing_z = 0, object_x = 0, wait_x = 0;

	object_x = object->x;
	if (!X_BETWEEN(object_x, PAST_LEFT(0x40), PAST_RIGHT(0x21)) || object_x < PAST_LEFT(0x20))
	{
		object->flags = OBJECT_FREE;
		return;
	}
	if (object->kind == KIND_MARGE)
	{
		object->scripted_object.script = scripted_object_scripts[object->parameter & 0x7Fu];
		object->flags = OBJECT_SHOWN;
		object->scripted_object.landing_floor = -1;
		scripted_object_run_script(object);
		return;
	}
	object->x_speed += object->scripted_object.acceleration_x;
	object->y_speed += object->scripted_object.acceleration_y;
	object->z_speed += object->scripted_object.acceleration_z;
	zoom_flags = object->scripted_object.zoom_flags;
	if (zoom_flags != 0u)
	{
		object->flags |= zoom_flags;
		object->zoom_x += object->scripted_object.zoom_step;
		object->zoom_y = object->zoom_x;
	}
	vector_floor_ahead(object, &floor_value, &no_floor);
	floor_height = 0;
	if ((floor_value & 0x80u) == 0u)
		floor_height = (floor_value & 0xFu) << 3;
	object->floor_z = floor_height;
	wait_x = object->scripted_object.wait_x;
	if (wait_x != 0u)
	{
		if (wait_x < (int16_t)object->x)
			return;
		object->scripted_object.wait_x = 0;
		scripted_object_run_script(object);
		return;
	}
	landing_floor = object->scripted_object.landing_floor;
	if (landing_floor < 0)
	{
		if (--object->scripted_object.wait == 0u)
		{
			scripted_object_run_script(object);
			return;
		}
		return;
	}
	if (object->z_speed > 0)
		return;
	landing_z = landing_floor;
	if (landing_z < object->z)
		return;
	object->z = landing_z;
	object->scripted_object.landing_floor = -1;
	object->x_speed = 0;
	object->y_speed = 0;
	object->z_speed = 0;
	object->scripted_object.acceleration_x = 0;
	object->scripted_object.acceleration_y = 0;
	object->scripted_object.acceleration_z = 0;
	scripted_object_run_script(object);
}

/* Runs the object's script from where it was, command by command until one waits. */
void scripted_object_run_script(struct object *object)
{
	uint8_t command = 0;
	const uint8_t *script = NULL;

	script = LIST_OF(STAGE_BOSSES_DATA, uint8_t, object->scripted_object.script);
	command = *script;
	script++;
	switch (command & 0x7Fu)
	{
	case SCRIPTED_OBJECT_SET_ATTRIBUTES:
		scripted_object_set_attributes(object, script);
		return;
	case SCRIPTED_OBJECT_WAIT:
		scripted_object_wait(object, script);
		return;
	case SCRIPTED_OBJECT_END:
		scripted_object_end(object);
		return;
	case SCRIPTED_OBJECT_SET_KIND:
		scripted_object_set_kind(object, script);
		return;
	case SCRIPTED_OBJECT_SET_ANIMATION:
		scripted_object_set_animation(object, script);
		return;
	case SCRIPTED_OBJECT_SET_PLACE:
		scripted_object_set_place(object, script);
		return;
	case SCRIPTED_OBJECT_SET_SPEEDS:
		scripted_object_set_speeds(object, script);
		return;
	case SCRIPTED_OBJECT_SET_ACCELERATIONS:
		scripted_object_set_accelerations(object, script);
		return;
	case SCRIPTED_OBJECT_TOGGLE_AIRBORNE:
		scripted_object_toggle_airborne(object, script);
		return;
	case SCRIPTED_OBJECT_SET_SHADOW:
		scripted_object_set_shadow(object, script);
		return;
	case SCRIPTED_OBJECT_WAIT_LANDING:
		scripted_object_wait_landing(object, script);
		return;
	case SCRIPTED_OBJECT_PLAY_SOUND:
		scripted_object_play_sound(object, script);
		return;
	case SCRIPTED_OBJECT_SET_ZOOM:
		scripted_object_set_zoom(object, script);
		return;
	case SCRIPTED_OBJECT_SET_ZOOM_STEP:
		scripted_object_set_zoom_step(object, script);
		return;
	case SCRIPTED_OBJECT_STOP:
		scripted_object_stop(object, script);
		return;
	case SCRIPTED_OBJECT_WAIT_X:
		scripted_object_wait_x(object, script);
		return;
	}
	unreachable();
}

/* Script command: sets the object's sprite attributes, then runs the next command. */
void scripted_object_set_attributes(struct object *object, const uint8_t *script)
{
	uint8_t command = 0;

	for (;;)
	{
		object->attributes = *script;
		command = script[1];
		script += 2;
		switch (command & 0x7Fu)
		{
		case SCRIPTED_OBJECT_SET_ATTRIBUTES:
			continue;
		case SCRIPTED_OBJECT_WAIT:
			scripted_object_wait(object, script);
			return;
		case SCRIPTED_OBJECT_END:
			scripted_object_end(object);
			return;
		case SCRIPTED_OBJECT_SET_KIND:
			scripted_object_set_kind(object, script);
			return;
		case SCRIPTED_OBJECT_SET_ANIMATION:
			scripted_object_set_animation(object, script);
			return;
		case SCRIPTED_OBJECT_SET_PLACE:
			scripted_object_set_place(object, script);
			return;
		case SCRIPTED_OBJECT_SET_SPEEDS:
			scripted_object_set_speeds(object, script);
			return;
		case SCRIPTED_OBJECT_SET_ACCELERATIONS:
			scripted_object_set_accelerations(object, script);
			return;
		case SCRIPTED_OBJECT_TOGGLE_AIRBORNE:
			scripted_object_toggle_airborne(object, script);
			return;
		case SCRIPTED_OBJECT_SET_SHADOW:
			scripted_object_set_shadow(object, script);
			return;
		case SCRIPTED_OBJECT_WAIT_LANDING:
			scripted_object_wait_landing(object, script);
			return;
		case SCRIPTED_OBJECT_PLAY_SOUND:
			scripted_object_play_sound(object, script);
			return;
		case SCRIPTED_OBJECT_SET_ZOOM:
			scripted_object_set_zoom(object, script);
			return;
		case SCRIPTED_OBJECT_SET_ZOOM_STEP:
			scripted_object_set_zoom_step(object, script);
			return;
		case SCRIPTED_OBJECT_STOP:
			scripted_object_stop(object, script);
			return;
		case SCRIPTED_OBJECT_WAIT_X:
			break;
		}
		break;
	}
	scripted_object_wait_x(object, script);
}

/* Script command: waits the given number of frames. */
void scripted_object_wait(struct object *object, const uint8_t *script_cursor)
{
	object->scripted_object.wait = *script_cursor;
	object->scripted_object.script = data_place(script_cursor + 1);
}

/* Script command: removes the object. */
void scripted_object_end(struct object *object)
{
	object->flags = OBJECT_FREE;
}

/* Script command: sets the object's kind and animation, then runs the next command. */
void scripted_object_set_kind(struct object *object, const uint8_t *script)
{
	uint8_t command = 0;

	for (;;)
	{
		object->kind = *script;
		object->animation = script[1];
		command = script[2];
		script += 3;
		switch (command & 0x7Fu)
		{
		case SCRIPTED_OBJECT_SET_ATTRIBUTES:
			scripted_object_set_attributes(object, script);
			return;
		case SCRIPTED_OBJECT_WAIT:
			scripted_object_wait(object, script);
			return;
		case SCRIPTED_OBJECT_END:
			scripted_object_end(object);
			return;
		case SCRIPTED_OBJECT_SET_KIND:
			continue;
		case SCRIPTED_OBJECT_SET_ANIMATION:
			scripted_object_set_animation(object, script);
			return;
		case SCRIPTED_OBJECT_SET_PLACE:
			scripted_object_set_place(object, script);
			return;
		case SCRIPTED_OBJECT_SET_SPEEDS:
			scripted_object_set_speeds(object, script);
			return;
		case SCRIPTED_OBJECT_SET_ACCELERATIONS:
			scripted_object_set_accelerations(object, script);
			return;
		case SCRIPTED_OBJECT_TOGGLE_AIRBORNE:
			scripted_object_toggle_airborne(object, script);
			return;
		case SCRIPTED_OBJECT_SET_SHADOW:
			scripted_object_set_shadow(object, script);
			return;
		case SCRIPTED_OBJECT_WAIT_LANDING:
			scripted_object_wait_landing(object, script);
			return;
		case SCRIPTED_OBJECT_PLAY_SOUND:
			scripted_object_play_sound(object, script);
			return;
		case SCRIPTED_OBJECT_SET_ZOOM:
			scripted_object_set_zoom(object, script);
			return;
		case SCRIPTED_OBJECT_SET_ZOOM_STEP:
			scripted_object_set_zoom_step(object, script);
			return;
		case SCRIPTED_OBJECT_STOP:
			scripted_object_stop(object, script);
			return;
		case SCRIPTED_OBJECT_WAIT_X:
			break;
		}
		break;
	}
	scripted_object_wait_x(object, script);
}

/* Script command: sets the object's animation, then runs the next command. */
void scripted_object_set_animation(struct object *object, const uint8_t *script)
{
	uint8_t command = 0;

	for (;;)
	{
		object->animation = *script;
		command = script[1];
		script += 2;
		switch (command & 0x7Fu)
		{
		case SCRIPTED_OBJECT_SET_ATTRIBUTES:
			scripted_object_set_attributes(object, script);
			return;
		case SCRIPTED_OBJECT_WAIT:
			scripted_object_wait(object, script);
			return;
		case SCRIPTED_OBJECT_END:
			scripted_object_end(object);
			return;
		case SCRIPTED_OBJECT_SET_KIND:
			scripted_object_set_kind(object, script);
			return;
		case SCRIPTED_OBJECT_SET_ANIMATION:
			continue;
		case SCRIPTED_OBJECT_SET_PLACE:
			scripted_object_set_place(object, script);
			return;
		case SCRIPTED_OBJECT_SET_SPEEDS:
			scripted_object_set_speeds(object, script);
			return;
		case SCRIPTED_OBJECT_SET_ACCELERATIONS:
			scripted_object_set_accelerations(object, script);
			return;
		case SCRIPTED_OBJECT_TOGGLE_AIRBORNE:
			scripted_object_toggle_airborne(object, script);
			return;
		case SCRIPTED_OBJECT_SET_SHADOW:
			scripted_object_set_shadow(object, script);
			return;
		case SCRIPTED_OBJECT_WAIT_LANDING:
			scripted_object_wait_landing(object, script);
			return;
		case SCRIPTED_OBJECT_PLAY_SOUND:
			scripted_object_play_sound(object, script);
			return;
		case SCRIPTED_OBJECT_SET_ZOOM:
			scripted_object_set_zoom(object, script);
			return;
		case SCRIPTED_OBJECT_SET_ZOOM_STEP:
			scripted_object_set_zoom_step(object, script);
			return;
		case SCRIPTED_OBJECT_STOP:
			scripted_object_stop(object, script);
			return;
		case SCRIPTED_OBJECT_WAIT_X:
			break;
		}
		break;
	}
	scripted_object_wait_x(object, script);
}

/* Script command: puts the object at a place, with y counted from the camera's, then runs the next
   command. */
void scripted_object_set_place(struct object *object, const uint8_t *script)
{
	uint8_t command = 0;

	for (;;)
	{
		object->x = data_word(script);
		object->y = data_word(script + 2) + ram.camera_y;
		object->z = data_word(script + 4);
		command = script[6];
		script += 7;
		switch (command & 0x7Fu)
		{
		case SCRIPTED_OBJECT_SET_ATTRIBUTES:
			scripted_object_set_attributes(object, script);
			return;
		case SCRIPTED_OBJECT_WAIT:
			scripted_object_wait(object, script);
			return;
		case SCRIPTED_OBJECT_END:
			scripted_object_end(object);
			return;
		case SCRIPTED_OBJECT_SET_KIND:
			scripted_object_set_kind(object, script);
			return;
		case SCRIPTED_OBJECT_SET_ANIMATION:
			scripted_object_set_animation(object, script);
			return;
		case SCRIPTED_OBJECT_SET_PLACE:
			continue;
		case SCRIPTED_OBJECT_SET_SPEEDS:
			scripted_object_set_speeds(object, script);
			return;
		case SCRIPTED_OBJECT_SET_ACCELERATIONS:
			scripted_object_set_accelerations(object, script);
			return;
		case SCRIPTED_OBJECT_TOGGLE_AIRBORNE:
			scripted_object_toggle_airborne(object, script);
			return;
		case SCRIPTED_OBJECT_SET_SHADOW:
			scripted_object_set_shadow(object, script);
			return;
		case SCRIPTED_OBJECT_WAIT_LANDING:
			scripted_object_wait_landing(object, script);
			return;
		case SCRIPTED_OBJECT_PLAY_SOUND:
			scripted_object_play_sound(object, script);
			return;
		case SCRIPTED_OBJECT_SET_ZOOM:
			scripted_object_set_zoom(object, script);
			return;
		case SCRIPTED_OBJECT_SET_ZOOM_STEP:
			scripted_object_set_zoom_step(object, script);
			return;
		case SCRIPTED_OBJECT_STOP:
			scripted_object_stop(object, script);
			return;
		case SCRIPTED_OBJECT_WAIT_X:
			break;
		}
		break;
	}
	scripted_object_wait_x(object, script);
}

/* Script command: sets the object's three speeds, then runs the next command. */
void scripted_object_set_speeds(struct object *object, const uint8_t *script)
{
	uint8_t command = 0;

	for (;;)
	{
		object->x_speed = data_word(script);
		object->y_speed = data_word(script + 2);
		object->z_speed = data_word(script + 4);
		command = script[6];
		script += 7;
		switch (command & 0x7Fu)
		{
		case SCRIPTED_OBJECT_SET_ATTRIBUTES:
			scripted_object_set_attributes(object, script);
			return;
		case SCRIPTED_OBJECT_WAIT:
			scripted_object_wait(object, script);
			return;
		case SCRIPTED_OBJECT_END:
			scripted_object_end(object);
			return;
		case SCRIPTED_OBJECT_SET_KIND:
			scripted_object_set_kind(object, script);
			return;
		case SCRIPTED_OBJECT_SET_ANIMATION:
			scripted_object_set_animation(object, script);
			return;
		case SCRIPTED_OBJECT_SET_PLACE:
			scripted_object_set_place(object, script);
			return;
		case SCRIPTED_OBJECT_SET_SPEEDS:
			continue;
		case SCRIPTED_OBJECT_SET_ACCELERATIONS:
			scripted_object_set_accelerations(object, script);
			return;
		case SCRIPTED_OBJECT_TOGGLE_AIRBORNE:
			scripted_object_toggle_airborne(object, script);
			return;
		case SCRIPTED_OBJECT_SET_SHADOW:
			scripted_object_set_shadow(object, script);
			return;
		case SCRIPTED_OBJECT_WAIT_LANDING:
			scripted_object_wait_landing(object, script);
			return;
		case SCRIPTED_OBJECT_PLAY_SOUND:
			scripted_object_play_sound(object, script);
			return;
		case SCRIPTED_OBJECT_SET_ZOOM:
			scripted_object_set_zoom(object, script);
			return;
		case SCRIPTED_OBJECT_SET_ZOOM_STEP:
			scripted_object_set_zoom_step(object, script);
			return;
		case SCRIPTED_OBJECT_STOP:
			scripted_object_stop(object, script);
			return;
		case SCRIPTED_OBJECT_WAIT_X:
			break;
		}
		break;
	}
	scripted_object_wait_x(object, script);
}

/* Script command: sets what is added to the object's speeds each frame, then runs the next command. */
void scripted_object_set_accelerations(struct object *object, const uint8_t *script)
{
	uint8_t command = 0;

	for (;;)
	{
		object->scripted_object.acceleration_x = data_word(script);
		object->scripted_object.acceleration_y = data_word(script + 2);
		object->scripted_object.acceleration_z = data_word(script + 4);
		command = script[6];
		script += 7;
		switch (command & 0x7Fu)
		{
		case SCRIPTED_OBJECT_SET_ATTRIBUTES:
			scripted_object_set_attributes(object, script);
			return;
		case SCRIPTED_OBJECT_WAIT:
			scripted_object_wait(object, script);
			return;
		case SCRIPTED_OBJECT_END:
			scripted_object_end(object);
			return;
		case SCRIPTED_OBJECT_SET_KIND:
			scripted_object_set_kind(object, script);
			return;
		case SCRIPTED_OBJECT_SET_ANIMATION:
			scripted_object_set_animation(object, script);
			return;
		case SCRIPTED_OBJECT_SET_PLACE:
			scripted_object_set_place(object, script);
			return;
		case SCRIPTED_OBJECT_SET_SPEEDS:
			scripted_object_set_speeds(object, script);
			return;
		case SCRIPTED_OBJECT_SET_ACCELERATIONS:
			continue;
		case SCRIPTED_OBJECT_TOGGLE_AIRBORNE:
			scripted_object_toggle_airborne(object, script);
			return;
		case SCRIPTED_OBJECT_SET_SHADOW:
			scripted_object_set_shadow(object, script);
			return;
		case SCRIPTED_OBJECT_WAIT_LANDING:
			scripted_object_wait_landing(object, script);
			return;
		case SCRIPTED_OBJECT_PLAY_SOUND:
			scripted_object_play_sound(object, script);
			return;
		case SCRIPTED_OBJECT_SET_ZOOM:
			scripted_object_set_zoom(object, script);
			return;
		case SCRIPTED_OBJECT_SET_ZOOM_STEP:
			scripted_object_set_zoom_step(object, script);
			return;
		case SCRIPTED_OBJECT_STOP:
			scripted_object_stop(object, script);
			return;
		case SCRIPTED_OBJECT_WAIT_X:
			break;
		}
		break;
	}
	scripted_object_wait_x(object, script);
}

/* Script command: flips the in-the-air flag of the object, then runs the next command. */
void scripted_object_toggle_airborne(struct object *object, const uint8_t *script)
{
	uint8_t command = 0;

	for (;;)
	{
		object->flags ^= OBJECT_IN_AIR;
		command = *script;
		script++;
		switch (command & 0x7Fu)
		{
		case SCRIPTED_OBJECT_SET_ATTRIBUTES:
			scripted_object_set_attributes(object, script);
			return;
		case SCRIPTED_OBJECT_WAIT:
			scripted_object_wait(object, script);
			return;
		case SCRIPTED_OBJECT_END:
			scripted_object_end(object);
			return;
		case SCRIPTED_OBJECT_SET_KIND:
			scripted_object_set_kind(object, script);
			return;
		case SCRIPTED_OBJECT_SET_ANIMATION:
			scripted_object_set_animation(object, script);
			return;
		case SCRIPTED_OBJECT_SET_PLACE:
			scripted_object_set_place(object, script);
			return;
		case SCRIPTED_OBJECT_SET_SPEEDS:
			scripted_object_set_speeds(object, script);
			return;
		case SCRIPTED_OBJECT_SET_ACCELERATIONS:
			scripted_object_set_accelerations(object, script);
			return;
		case SCRIPTED_OBJECT_TOGGLE_AIRBORNE:
			continue;
		case SCRIPTED_OBJECT_SET_SHADOW:
			scripted_object_set_shadow(object, script);
			return;
		case SCRIPTED_OBJECT_WAIT_LANDING:
			scripted_object_wait_landing(object, script);
			return;
		case SCRIPTED_OBJECT_PLAY_SOUND:
			scripted_object_play_sound(object, script);
			return;
		case SCRIPTED_OBJECT_SET_ZOOM:
			scripted_object_set_zoom(object, script);
			return;
		case SCRIPTED_OBJECT_SET_ZOOM_STEP:
			scripted_object_set_zoom_step(object, script);
			return;
		case SCRIPTED_OBJECT_STOP:
			scripted_object_stop(object, script);
			return;
		case SCRIPTED_OBJECT_WAIT_X:
			break;
		}
		break;
	}
	scripted_object_wait_x(object, script);
}

/* Script command: sets the shadow the object shows (shadow_player), then runs the next command. */
void scripted_object_set_shadow(struct object *object, const uint8_t *script)
{
	uint8_t command = 0;

	for (;;)
	{
		object->shadow_player = *script;
		command = script[1];
		script += 2;
		switch (command & 0x7Fu)
		{
		case SCRIPTED_OBJECT_SET_ATTRIBUTES:
			scripted_object_set_attributes(object, script);
			return;
		case SCRIPTED_OBJECT_WAIT:
			scripted_object_wait(object, script);
			return;
		case SCRIPTED_OBJECT_END:
			scripted_object_end(object);
			return;
		case SCRIPTED_OBJECT_SET_KIND:
			scripted_object_set_kind(object, script);
			return;
		case SCRIPTED_OBJECT_SET_ANIMATION:
			scripted_object_set_animation(object, script);
			return;
		case SCRIPTED_OBJECT_SET_PLACE:
			scripted_object_set_place(object, script);
			return;
		case SCRIPTED_OBJECT_SET_SPEEDS:
			scripted_object_set_speeds(object, script);
			return;
		case SCRIPTED_OBJECT_SET_ACCELERATIONS:
			scripted_object_set_accelerations(object, script);
			return;
		case SCRIPTED_OBJECT_TOGGLE_AIRBORNE:
			scripted_object_toggle_airborne(object, script);
			return;
		case SCRIPTED_OBJECT_SET_SHADOW:
			continue;
		case SCRIPTED_OBJECT_WAIT_LANDING:
			scripted_object_wait_landing(object, script);
			return;
		case SCRIPTED_OBJECT_PLAY_SOUND:
			scripted_object_play_sound(object, script);
			return;
		case SCRIPTED_OBJECT_SET_ZOOM:
			scripted_object_set_zoom(object, script);
			return;
		case SCRIPTED_OBJECT_SET_ZOOM_STEP:
			scripted_object_set_zoom_step(object, script);
			return;
		case SCRIPTED_OBJECT_STOP:
			scripted_object_stop(object, script);
			return;
		case SCRIPTED_OBJECT_WAIT_X:
			break;
		}
		break;
	}
	scripted_object_wait_x(object, script);
}

/* Script command: waits until the object falls to the given floor height. */
void scripted_object_wait_landing(struct object *object, const uint8_t *script_cursor)
{
	object->scripted_object.landing_floor = *script_cursor;
	object->scripted_object.script = data_place(script_cursor + 1);
}

/* Script command: queues a sound unless the object's parameter is negative, then runs the next command. */
void scripted_object_play_sound(struct object *object, const uint8_t *script)
{
	uint8_t command = 0;
	uint16_t sound_word = 0;

	for (;;)
	{
		sound_word = data_word(script);
		script += 2;
		if ((object->parameter & 0x80u) == 0u)
			vector_queue_sound(sound_word);
		command = *script;
		script++;
		switch (command & 0x7Fu)
		{
		case SCRIPTED_OBJECT_SET_ATTRIBUTES:
			scripted_object_set_attributes(object, script);
			return;
		case SCRIPTED_OBJECT_WAIT:
			scripted_object_wait(object, script);
			return;
		case SCRIPTED_OBJECT_END:
			scripted_object_end(object);
			return;
		case SCRIPTED_OBJECT_SET_KIND:
			scripted_object_set_kind(object, script);
			return;
		case SCRIPTED_OBJECT_SET_ANIMATION:
			scripted_object_set_animation(object, script);
			return;
		case SCRIPTED_OBJECT_SET_PLACE:
			scripted_object_set_place(object, script);
			return;
		case SCRIPTED_OBJECT_SET_SPEEDS:
			scripted_object_set_speeds(object, script);
			return;
		case SCRIPTED_OBJECT_SET_ACCELERATIONS:
			scripted_object_set_accelerations(object, script);
			return;
		case SCRIPTED_OBJECT_TOGGLE_AIRBORNE:
			scripted_object_toggle_airborne(object, script);
			return;
		case SCRIPTED_OBJECT_SET_SHADOW:
			scripted_object_set_shadow(object, script);
			return;
		case SCRIPTED_OBJECT_WAIT_LANDING:
			scripted_object_wait_landing(object, script);
			return;
		case SCRIPTED_OBJECT_PLAY_SOUND:
			continue;
		case SCRIPTED_OBJECT_SET_ZOOM:
			scripted_object_set_zoom(object, script);
			return;
		case SCRIPTED_OBJECT_SET_ZOOM_STEP:
			scripted_object_set_zoom_step(object, script);
			return;
		case SCRIPTED_OBJECT_STOP:
			scripted_object_stop(object, script);
			return;
		case SCRIPTED_OBJECT_WAIT_X:
			break;
		}
		break;
	}
	scripted_object_wait_x(object, script);
}

/* Script command: sets the object's zoom from the script and starts or stops it growing, then goes on
   with the next command. */
void scripted_object_set_zoom(struct object *object, const uint8_t *script)
{
	uint8_t command = 0;

	for (;;)
	{
		object->zoom_x = *script;
		script++;
		object->zoom_y = object->zoom_x;
		object->scripted_object.zoom_flags ^= 0x10u;
		command = *script;
		script++;
		switch (command & 0x7Fu)
		{
		case SCRIPTED_OBJECT_SET_ATTRIBUTES:
			scripted_object_set_attributes(object, script);
			return;
		case SCRIPTED_OBJECT_WAIT:
			scripted_object_wait(object, script);
			return;
		case SCRIPTED_OBJECT_END:
			scripted_object_end(object);
			return;
		case SCRIPTED_OBJECT_SET_KIND:
			scripted_object_set_kind(object, script);
			return;
		case SCRIPTED_OBJECT_SET_ANIMATION:
			scripted_object_set_animation(object, script);
			return;
		case SCRIPTED_OBJECT_SET_PLACE:
			scripted_object_set_place(object, script);
			return;
		case SCRIPTED_OBJECT_SET_SPEEDS:
			scripted_object_set_speeds(object, script);
			return;
		case SCRIPTED_OBJECT_SET_ACCELERATIONS:
			scripted_object_set_accelerations(object, script);
			return;
		case SCRIPTED_OBJECT_TOGGLE_AIRBORNE:
			scripted_object_toggle_airborne(object, script);
			return;
		case SCRIPTED_OBJECT_SET_SHADOW:
			scripted_object_set_shadow(object, script);
			return;
		case SCRIPTED_OBJECT_WAIT_LANDING:
			scripted_object_wait_landing(object, script);
			return;
		case SCRIPTED_OBJECT_PLAY_SOUND:
			scripted_object_play_sound(object, script);
			return;
		case SCRIPTED_OBJECT_SET_ZOOM:
			continue;
		case SCRIPTED_OBJECT_SET_ZOOM_STEP:
			scripted_object_set_zoom_step(object, script);
			return;
		case SCRIPTED_OBJECT_STOP:
			scripted_object_stop(object, script);
			return;
		case SCRIPTED_OBJECT_WAIT_X:
			break;
		}
		break;
	}
	scripted_object_wait_x(object, script);
}

/* Script command: sets how much the object's zoom grows each frame, then goes on with the next command. */
void scripted_object_set_zoom_step(struct object *object, const uint8_t *script)
{
	uint8_t command = 0;

	for (;;)
	{
		object->scripted_object.zoom_step = *script;
		command = script[1];
		script += 2;
		switch (command & 0x7Fu)
		{
		case SCRIPTED_OBJECT_SET_ATTRIBUTES:
			scripted_object_set_attributes(object, script);
			return;
		case SCRIPTED_OBJECT_WAIT:
			scripted_object_wait(object, script);
			return;
		case SCRIPTED_OBJECT_END:
			scripted_object_end(object);
			return;
		case SCRIPTED_OBJECT_SET_KIND:
			scripted_object_set_kind(object, script);
			return;
		case SCRIPTED_OBJECT_SET_ANIMATION:
			scripted_object_set_animation(object, script);
			return;
		case SCRIPTED_OBJECT_SET_PLACE:
			scripted_object_set_place(object, script);
			return;
		case SCRIPTED_OBJECT_SET_SPEEDS:
			scripted_object_set_speeds(object, script);
			return;
		case SCRIPTED_OBJECT_SET_ACCELERATIONS:
			scripted_object_set_accelerations(object, script);
			return;
		case SCRIPTED_OBJECT_TOGGLE_AIRBORNE:
			scripted_object_toggle_airborne(object, script);
			return;
		case SCRIPTED_OBJECT_SET_SHADOW:
			scripted_object_set_shadow(object, script);
			return;
		case SCRIPTED_OBJECT_WAIT_LANDING:
			scripted_object_wait_landing(object, script);
			return;
		case SCRIPTED_OBJECT_PLAY_SOUND:
			scripted_object_play_sound(object, script);
			return;
		case SCRIPTED_OBJECT_SET_ZOOM:
			scripted_object_set_zoom(object, script);
			return;
		case SCRIPTED_OBJECT_SET_ZOOM_STEP:
			continue;
		case SCRIPTED_OBJECT_STOP:
			scripted_object_stop(object, script);
			return;
		case SCRIPTED_OBJECT_WAIT_X:
			break;
		}
		break;
	}
	scripted_object_wait_x(object, script);
}

/* Script command: stops the object, clearing its speeds and accelerations, then goes on with the next
   command. */
void scripted_object_stop(struct object *object, const uint8_t *script)
{
	uint8_t command = 0;

	for (;;)
	{
		object->x_speed = 0;
		object->y_speed = 0;
		object->z_speed = 0;
		object->scripted_object.acceleration_x = 0;
		object->scripted_object.acceleration_y = 0;
		object->scripted_object.acceleration_z = 0;
		command = *script;
		script++;
		switch (command & 0x7Fu)
		{
		case SCRIPTED_OBJECT_SET_ATTRIBUTES:
			scripted_object_set_attributes(object, script);
			return;
		case SCRIPTED_OBJECT_WAIT:
			scripted_object_wait(object, script);
			return;
		case SCRIPTED_OBJECT_END:
			scripted_object_end(object);
			return;
		case SCRIPTED_OBJECT_SET_KIND:
			scripted_object_set_kind(object, script);
			return;
		case SCRIPTED_OBJECT_SET_ANIMATION:
			scripted_object_set_animation(object, script);
			return;
		case SCRIPTED_OBJECT_SET_PLACE:
			scripted_object_set_place(object, script);
			return;
		case SCRIPTED_OBJECT_SET_SPEEDS:
			scripted_object_set_speeds(object, script);
			return;
		case SCRIPTED_OBJECT_SET_ACCELERATIONS:
			scripted_object_set_accelerations(object, script);
			return;
		case SCRIPTED_OBJECT_TOGGLE_AIRBORNE:
			scripted_object_toggle_airborne(object, script);
			return;
		case SCRIPTED_OBJECT_SET_SHADOW:
			scripted_object_set_shadow(object, script);
			return;
		case SCRIPTED_OBJECT_WAIT_LANDING:
			scripted_object_wait_landing(object, script);
			return;
		case SCRIPTED_OBJECT_PLAY_SOUND:
			scripted_object_play_sound(object, script);
			return;
		case SCRIPTED_OBJECT_SET_ZOOM:
			scripted_object_set_zoom(object, script);
			return;
		case SCRIPTED_OBJECT_SET_ZOOM_STEP:
			scripted_object_set_zoom_step(object, script);
			return;
		case SCRIPTED_OBJECT_STOP:
			continue;
		case SCRIPTED_OBJECT_WAIT_X:
			break;
		}
		break;
	}
	scripted_object_wait_x(object, script);
}

/* Script command: makes the script wait until the object's x reaches the place given. */
void scripted_object_wait_x(struct object *object, const uint8_t *script_cursor)
{
	object->scripted_object.wait_x = data_word(script_cursor);
	object->scripted_object.script = data_place(script_cursor + 2);
}
