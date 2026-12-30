/**
 *    Name:        objects/robot_scrap.c
 *    Description: what the beaten robot leaves on the floor (5280 type F5)
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* While the scrap flies (step 5), sends it into its burst (step FF) when it hits something. */
void robot_scrap_check_hit(struct object *object)
{
	if (object->state == ROBOT_SCRAP_FLY && (object->flags & OBJECT_WAS_HIT) != 0u)
	{
		object->state = OBJECT_HURT;
		object->action = 0u;
	}
}

/* The scrap's burst, one step at a time: the burst, then its removal. */
void robot_scrap_burst(struct object *object)
{
	switch (object->action & 0x7Fu)
	{
	case ROBOT_SCRAP_BURST_START:
		robot_scrap_burst_start(object);
		return;
	case ROBOT_SCRAP_REMOVE:
		robot_scrap_remove(object);
		return;
	}
	unreachable();
}

/* Stops the scrap, pops it up a little and plays its burst. */
void robot_scrap_burst_start(struct object *object)
{
	object->flags = OBJECT_SHOWN;
	object->x_speed = 0;
	object->z_speed = 0x80;
	object->animation = ANIMATION_RESTART;
	object->action++;
}

/* Frees the scrap's slot when its burst ends. */
void robot_scrap_remove(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
		object->flags = OBJECT_FREE;
}

/* Sets the scrap up with the animation its parameter picks, lying where it is. */
void robot_scrap_setup(struct object *object)
{
	vector_object_setup(object, robot_piece_object_setup);
	object->animation = object->parameter | ANIMATION_RESTART;
	object->robot_scrap.lying++;
	object->state++;
}

/* The scrap lying or carried: nothing to do here. */
void robot_scrap_lie(void)
{
}

/* Marks the scrap carried by its holder, no longer lying and unhittable. */
void robot_scrap_pick_up(struct object *object)
{
	object->robot_scrap.lying = 0u;
	object->carried = 1u;
	object->flags = OBJECT_SHOWN;
	object->state--;
}

/* Lets the thrown scrap fly with its hit box, facing the way it goes. */
void robot_scrap_throw(struct object *object)
{
	object->flags = OBJECT_SHOWN;
	object->carried = 0u;
	object->animation = (object->animation + 1u) | ANIMATION_RESTART;
	vector_set_hit_box(object, robot_scrap_throw_box);
	object->state++;
	face_movement(object);
	robot_scrap_fly(object);
}

/* The scrap flying: nothing to do, it moves by its speed. */
void robot_scrap_fly(struct object *object)
{
	check_hits_with_enemies(object);
}

/* Pops the dropped scrap up toward the floor under it. */
void robot_scrap_drop(struct object *object)
{
	uint32_t no_floor = 0;
	uint8_t floor_value = 0;

	object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
	object->z_speed = 0x800;
	vector_floor_at_offset(object, 0u, &floor_value, &no_floor);
	object->floor_z = (object->floor_z & 0xFF00u) | ((floor_value & 0xFu) << 3);
	object->animation = (object->animation + 1u) | ANIMATION_RESTART;
	object->state++;
}

/* Pulls the dropped scrap down; it bursts when it lands. */
void robot_scrap_drop_land(struct object *object)
{
	if (vector_apply_gravity(object))
	{
		object->state = OBJECT_HURT;
		object->action = 0u;
	}
}

/* Keeps the scrap on the floor under it (or with its holder's priority while carried); off any floor, or
   under a higher one, it bursts. */
void robot_scrap_keep_on_floor(struct object *object)
{
	uint32_t no_floor = 0;
	uint8_t floor_value = 0, value_ahead = 0;
	struct object *holder = NULL;
	uint16_t height_ahead = 0;

	if (object->robot_scrap.lying != 0u)
		return;
	if (object->carried != 0u)
	{
		holder = OBJECT(object->parent);
		ram.thrown_cell_here = holder->attributes & OBJECT_PRIORITY;
		object->attributes = (object->attributes & ~OBJECT_PRIORITY) | ram.thrown_cell_here;
		return;
	}
	vector_floor_at_offset(object, 0u, &floor_value, &no_floor);
	ram.thrown_cell_here = floor_value;
	if ((floor_value & 0x80u) != 0u)
	{
		object->x_speed = 0;
		object->y_speed = 0;
		object->state = OBJECT_BEATEN;
		return;
	}
	object->floor_z = (object->floor_z & 0xFF00u) | ((floor_value & 0xFu) << 3);
	if (object->z != object->floor_z)
		object->flags |= OBJECT_IN_AIR;
	else
		object->flags &= ~OBJECT_IN_AIR;
	vector_floor_ahead(object, &value_ahead, &no_floor);
	ram.thrown_cell_ahead = value_ahead;
	if (value_ahead == ram.thrown_cell_here)
		return;
	if ((value_ahead & 0x80u) == 0u)
	{
		height_ahead = (ram.thrown_cell_ahead & 0xFu) << 3;
		if (height_ahead < (uint16_t)object->z)
		{
			ram.thrown_cell_priority = ram.thrown_cell_ahead & 0x30u;
			object->attributes = (object->attributes & ~OBJECT_PRIORITY) | ram.thrown_cell_priority;
			return;
		}
	}
	object->x_speed = 0;
	object->y_speed = 0;
	object->state = OBJECT_BEATEN;
}
