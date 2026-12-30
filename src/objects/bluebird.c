/**
 *    Name:        objects/bluebird.c
 *    Description: the small kind A0 creature that comes in or is launched from the shaking scenery
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Sets the creature up by its spawn's state: coming in, sitting still, or hidden on the shaking scenery. */
void bluebird_start(struct object *object)
{
	const struct bluebird_entry *bluebird_entry = NULL;
	uint8_t parameter = 0, masked_parameter = 0;

	vector_object_setup(object, bluebird_setup);
	object->shadow_player = 2u;
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_1;
	parameter = object->parameter;
	if ((parameter & 0x80u) == 0u)
	{
		object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
		bluebird_entry = &bluebird_entries[object->parameter & 0x7Fu];
		object->z_speed = bluebird_entry->z_speed;
		object->x_speed = bluebird_entry->x_speed;
		object->x = bluebird_entry->x;
		object->timer = bluebird_entry->frames;
		bluebird_take_floor(object);
		object->state++;
		face_movement(object);
		return;
	}
	masked_parameter = parameter & 0x7Fu;
	if (masked_parameter == 0u)
	{
		object->animation = ANIMATION_RESTART | 3u;
		object->state = BLUEBIRD_SIT;
		return;
	}
	object->parameter = masked_parameter - 1u;
	object->flags = OBJECT_HIDDEN;
	object->animation = ANIMATION_RESTART | 2u;
	object->state = BLUEBIRD_WAIT_LAUNCH;
}

/* Moves in for its frames, then stops moving across. */
void bluebird_enter(struct object *object)
{
	if (--object->timer != 0u)
	{
		bluebird_take_floor(object);
		return;
	}
	object->x_speed = 0;
	object->state++;
	bluebird_take_floor(object);
}

/* Takes the height of the floor under it. */
void bluebird_take_floor(struct object *object)
{
	uint32_t no_floor = 0;
	uint8_t floor_value = 0;

	vector_floor_at_offset(object, 0u, &floor_value, &no_floor);
	if (no_floor == 0u)
		object->floor_z = (object->floor_z & 0xFF00u) | ((floor_value & 0xFu) << 3);
}

/* Falls and, on landing, sits. */
void bluebird_land(struct object *object)
{
	object->z_speed -= 0x20u;
	if (vector_check_landing(object))
	{
		object->animation = ANIMATION_RESTART | 1u;
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
		object->timer = 0x80u;
		object->state = BLUEBIRD_SIT_FOR_TIME;
	}
}

/* Sits, looking round, until it is hit; then jumps. */
void bluebird_sit(struct object *object)
{
	if ((object->flags & OBJECT_WAS_HIT) == 0u)
	{
		if (object->x >= 0xE0u)
		{
			if ((ram.frame_count & 0x3Fu) == 0u)
			{
				object->animation = (object->animation ^ 2u) | ANIMATION_RESTART;
				object->attributes ^= OBJECT_FACES_LEFT;
			}
			return;
		}
	}
	object->floor_z = 0;
	object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
	object->animation = ANIMATION_RESTART | 2u;
	object->z_speed = 0x200;
	object->timer = 0x10u;
	object->state = BLUEBIRD_JUMP;
}

/* Sits for its time, or until hit, then jumps. */
void bluebird_sit_for_time(struct object *object)
{
	if ((object->flags & OBJECT_WAS_HIT) == 0u)
	{
		if (--object->timer == 0u)
		{
			object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
			object->animation = ANIMATION_RESTART | 2u;
			object->z_speed = 0x200;
			object->timer = 0x10u;
			object->state++;
		}
		return;
	}
	object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
	object->animation = ANIMATION_RESTART | 2u;
	object->z_speed = 0x200;
	object->timer = 0x10u;
	object->state++;
}

/* After its jump's 16 frames, levels off. */
void bluebird_jump(struct object *object)
{
	if (--object->timer == 0u)
	{
		object->z_speed = 0;
		object->timer = 0x20u;
		object->state++;
	}
}

/* After 32 frames runs off to the right with a hop. */
void bluebird_run_off(struct object *object)
{
	if (--object->timer != 0u)
		return;
	object->x_speed = 0x100;
	object->z_speed = 0x80;
	object->state++;
	face_movement(object);
}

/* The bluebird runs faster each frame, up to 2 pixels a frame, keeping to the floor. */
void bluebird_speed_up(struct object *object)
{
	uint16_t x_speed = 0;

	x_speed = object->x_speed + 8u;
	if (x_speed >= 0x200u)
	{
		bluebird_take_floor(object);
		return;
	}
	object->x_speed = x_speed;
	bluebird_take_floor(object);
}

/* Waits hidden until the shaking scenery is left of x 352, then is launched at the speeds
   bluebird_launches gives for its parameter. */
void bluebird_wait_launch(struct object *object)
{
	const struct bluebird_launch *bluebird_launch = NULL;
	struct object *scenery = NULL;

	scenery = OBJECT(object->parent);
	if (scenery->x >= 0x160u)
		return;
	object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
	bluebird_launch = &bluebird_launches[object->parameter];
	object->x_speed = bluebird_launch->x_speed;
	object->y_speed = bluebird_launch->y_speed;
	object->z_speed = bluebird_launch->z_speed;
	object->bluebird.parent_x = bluebird_launch->parent_x;
	if (object->parameter == 2u)
	{
		object->animation = ANIMATION_RESTART | 4u;
		object->zoom_x = 0x10u;
		object->zoom_y = 0x10u;
	}
	object->timer = 0x40u;
	object->state++;
	face_movement(object);
}

/* Flies out of the scenery (the third growing as it comes out), then lands on it, setting it shaking
   from above. */
void bluebird_launch_fly(struct object *object)
{
	uint8_t parameter_or_timer = 0;
	struct object *scenery = NULL;

	if (--object->timer == 0u)
	{
		object->x_speed = 0;
		object->y_speed = 0;
		object->z_speed = 0;
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
		scenery = OBJECT(object->parent);
		scenery->state = 0xFDu;
		if (object->parameter != 0u)
			object->animation = ANIMATION_RESTART | 3u;
		else
			object->animation = ANIMATION_RESTART | 1u;
		object->state++;
		return;
	}
	parameter_or_timer = object->parameter;
	if (parameter_or_timer != 2u)
	{
		if (parameter_or_timer == 8u)
			object->animation = ANIMATION_RESTART | 2u;
		return;
	}
	object->flags = OBJECT_SHOWN | OBJECT_ZOOMED | OBJECT_IN_AIR;
	parameter_or_timer = object->timer;
	if (parameter_or_timer >= 0x30u)
	{
		object->zoom_x += 3u;
		object->zoom_y = object->zoom_x;
		return;
	}
	if (parameter_or_timer == 8u)
		object->animation = ANIMATION_RESTART | 2u;
}

/* Sits on the scenery, looking round, until it stops shaking, is hit, or comes left of its x; then jumps
   off. */
void bluebird_sit_on_scenery(struct object *object)
{
	struct object *scenery = NULL;

	if (((ram.random_number + object->parameter) & 0x3Fu) == 0u)
	{
		object->animation = (object->animation ^ 2u) | ANIMATION_RESTART;
		object->attributes ^= OBJECT_FACES_LEFT;
	}
	scenery = OBJECT(object->parent);
	if ((scenery->flags & OBJECT_HITTABLE) == 0u)
	{
		object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
		object->animation = ANIMATION_RESTART | 2u;
		object->z_speed = 0x200;
		object->timer = 1u;
		object->state = BLUEBIRD_RUN_OFF;
		return;
	}
	if ((object->flags & OBJECT_WAS_HIT) == 0u)
	{
		if (object->bluebird.parent_x <= scenery->x)
			return;
	}
	scenery->state = 0xFDu;
	object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
	object->animation = ANIMATION_RESTART | 2u;
	object->z_speed = 0x200;
	object->timer = 1u;
	object->state = BLUEBIRD_RUN_OFF;
}
