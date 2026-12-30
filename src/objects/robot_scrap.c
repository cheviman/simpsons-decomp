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

/* Runs the scrap the beaten robot leaves on the floor by its step: it lies there, can be carried, thrown
   or dropped, and bursts when it hits something or lands; removed off screen. */
void robot_scrap_update(struct object *object, uint8_t state)
{
	switch (state & 0x7F)
	{
	case ROBOT_SCRAP_SETUP:
		robot_scrap_setup(object);
		break;
	case ROBOT_SCRAP_LIE:
	case ROBOT_SCRAP_LIE_2:
		robot_scrap_lie();
		break;
	case ROBOT_SCRAP_PICK_UP:
		robot_scrap_pick_up(object);
		break;
	case ROBOT_SCRAP_THROW:
		robot_scrap_throw(object);
		break;
	case ROBOT_SCRAP_FLY:
		robot_scrap_fly(object);
		break;
	case ROBOT_SCRAP_DROP:
		robot_scrap_drop(object);
		break;
	case ROBOT_SCRAP_DROP_LAND:
		robot_scrap_drop_land(object);
		break;
	case OBJECT_BEATEN & 0x7F:
	case OBJECT_HURT & 0x7F:
		robot_scrap_burst(object);
		break;
	}
	if (!(object->state & 0x80) && object->state > ROBOT_SCRAP_LIE_2)
	{
		object_take_special_hit(object);
		robot_scrap_check_hit(object);
	}
	robot_scrap_keep_on_floor(object);
	remove_off_screen(object, false);
}

/* While the scrap flies (step 5), sends it into its burst (step FF) when it hits something. */
void robot_scrap_check_hit(struct object *object)
{
	if (object->state == ROBOT_SCRAP_FLY && (object->flags & OBJECT_WAS_HIT))
	{
		object->state = OBJECT_HURT;
		object->action = 0;
	}
}

/* The scrap's burst, one step at a time: the burst, then its removal. */
void robot_scrap_burst(struct object *object)
{
	switch (object->action & 0x7F)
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
	throwable_stop(object);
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
	start_object_from_setup(object, robot_piece_object_setup);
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
	object->robot_scrap.lying = 0;
	object->carried = true;
	object->flags = OBJECT_SHOWN;
	object->state--;
}

/* Lets the thrown scrap fly with its hit box, facing the way it goes. */
void robot_scrap_throw(struct object *object)
{
	object->flags = OBJECT_SHOWN;
	object->carried = false;
	object->animation = (object->animation + 1) | ANIMATION_RESTART;
	set_hit_box(object, robot_scrap_throw_box);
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
	object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
	object->z_speed = PIXELS(8);
	uint8_t floor_value = floor_at_offset(object, 0);
	LOW_BYTE(object->floor_z) = (floor_value & 0xF) << 3;
	object->animation = (object->animation + 1) | ANIMATION_RESTART;
	object->state++;
}

/* Pulls the dropped scrap down; it bursts when it lands. */
void robot_scrap_drop_land(struct object *object)
{
	if (apply_gravity(object))
	{
		object->state = OBJECT_HURT;
		object->action = 0;
	}
}

/* Keeps the scrap on the floor under it (or with its holder's priority while carried); off any floor, or
   under a higher one, it bursts. */
void robot_scrap_keep_on_floor(struct object *object)
{
	if (object->robot_scrap.lying)
		return;
	if (thrown_object_stays_on_floor(object))
		return;
	object->y_speed = 0;
	object->state = OBJECT_BEATEN;
}
