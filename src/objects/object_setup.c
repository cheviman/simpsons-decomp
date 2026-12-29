/**
 *    Name:        objects/object_setup.c
 *    Description: an object's setup and hit box, gravity and landing, the screen's edges
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Starts the object from a setup record: on and in the hit checks, its kind and animation (started
   again), its hit box, its life and its points, and its sprites' priority from the floor map where it
   stands. */
void start_object_from_setup(struct object *object, uint16_t setup)
{
	uint32_t no_floor = 0;
	uint8_t floor_value = 0;
	uint16_t box = 0, floor_cell = 0;
	uint16_t kind_and_animation = 0;
	uint32_t kind_halfword = 0;

	object->flags = 0xC0u;
	kind_and_animation = OBJECT_SETUP(setup)->kind_and_animation;
	kind_halfword = ((uint32_t)(kind_and_animation >> 8) << 8) | (uint8_t)(kind_and_animation | 0x80u);
	object->kind = (uint8_t)(kind_halfword >> 8u);
	object->animation = (uint8_t)kind_halfword;
	box = OBJECT_SETUP(setup)->box;
	object->hit_box = box;
	set_hit_box(object, box);
	object->vitality = OBJECT_SETUP(setup)->life;
	object->points = OBJECT_SETUP(setup)->points & 0x7Fu;
	ram.setup_attributes = object->attributes & 0xCFu;
	floor_cell = 0u;
	floor_at_offset(object, &floor_cell, &no_floor);
	floor_value = (uint8_t)(floor_cell >> 8);
	object->next_floor_cell = floor_value;
	object->attributes = (floor_value & 0x30u) | ram.setup_attributes;
	leftover_y = box;
}

/* Pulls the object's height speed down by gravity and, once it falls, caps its fall and lands it on its
   floor (carry set when it lands). */
uint32_t apply_gravity(struct object *object)
{
	uint32_t landed = 0;
	uint8_t z_speed_2 = 0;
	uint16_t z_speed = 0;

	z_speed = object->z_speed - 0x60u;
	object->z_speed = z_speed;
	if ((int16_t)z_speed >= 0)
	{
		landed = 0u;
		return landed;
	}
	z_speed_2 = (uint8_t)(z_speed >> 8);
	return cap_fall_and_land(object, z_speed_2);
}

/* Caps the object's fall at 8 pixels a frame and, once it is within 7 pixels of its floor, lands it
   there (carry set): its height speed stopped, no longer in the air. */
uint32_t cap_fall_and_land(struct object *object, uint8_t z_speed)
{
	uint32_t landed = 0;
	uint16_t floor_z = 0, landing_z = 0, z = 0, floor_z_2 = 0;

	if (z_speed < 0xF8u)
		object->z_speed = (object->z_speed & 0xFFu) | 0xF800u;
	floor_z = object->floor_z;
	landing_z = floor_z + 7u;
	ram.land_at_height = landing_z;
	z = object->z;
	if (ram.land_at_height < z)
	{
		landed = 0u;
		return landed;
	}
	object->z_speed = 0;
	floor_z_2 = object->floor_z;
	object->z = floor_z_2;
	object->flags &= ~8u;
	object->animation_flags |= 0x80u;
	landed = 1u;
	return landed;
}

/* While the object falls (its height speed below 0), caps its fall and lands it on its floor (carry set
   when it lands). */
uint32_t land_if_falling(struct object *object)
{
	uint32_t landed = 0;
	uint8_t z_speed_high = 0;
	uint8_t z_speed = 0;

	z_speed = (uint8_t)(object->z_speed >> 8u);
	z_speed_high = z_speed;
	if ((int8_t)z_speed >= 0)
	{
		landed = 0u;
		return landed;
	}
	return cap_fall_and_land(object, z_speed_high);
}

/* Copies a hit box record into the object: its power and kind of hit, its half sizes and its offsets. */
void set_hit_box(struct object *object, uint16_t box)
{
	uint32_t damage_halfword = 0, box_width_halfword = 0, box_height_halfword = 0, box_dy_halfword = 0;

	damage_halfword = HIT_BOX(box)->damage_attack;
	object->damage = (uint8_t)(damage_halfword >> 8u);
	object->attack = (uint8_t)damage_halfword;
	box_width_halfword = HIT_BOX(box)->width_depth;
	object->box_width = (uint8_t)(box_width_halfword >> 8u);
	object->box_depth = (uint8_t)box_width_halfword;
	box_height_halfword = HIT_BOX(box)->height_dx;
	object->box_height = (uint8_t)(box_height_halfword >> 8u);
	object->box_dx = (uint8_t)box_height_halfword;
	box_dy_halfword = HIT_BOX(box)->dy_dz;
	object->box_dy = (uint8_t)(box_dy_halfword >> 8u);
	object->box_dz = (uint8_t)box_dy_halfword;
}

/* Stops the object's x speed when it is more than 48 pixels off either side of the screen (objects' x
   runs 40-17F across it). */
void stop_beyond_screen_edge(struct object *object)
{
	if (object->flags != 0u && !X_BETWEEN(object->x, PAST_LEFT(0x30), PAST_RIGHT(0x30)))
		object->x_speed = 0;
}

/* Removes the object once it is more than 64 pixels off either side of the screen; an enemy also lets go
   of its target, and one with no life left is marked defeated. */
uint16_t enemy_remove_off_screen(struct object *object, uint16_t target)
{
	uint16_t screen_x = 0;

	if (object->flags == 0u)
		return target;
	screen_x = object->x;
	if (X_BETWEEN(screen_x, PAST_LEFT(0x40), PAST_RIGHT(0x40)))
		return target;
	object->flags = 0u;
	if (ADDRESS(object) >= ADDRESS(OBJECT_NUMBER(22)))
		return target;
	if (object->vitality == 0u)
		return enemy_mark_defeated(object, target);
	return enemy_release_target(object, OBJECT(target));
}

/* Whether the enemy is on the screen, 16 pixels in from its edges (carry set). */
uint32_t enemy_on_screen(struct object *object)
{
	uint32_t on_screen = 0;

	on_screen = X_BETWEEN(object->x, PAST_LEFT(-0x10), PAST_RIGHT(-0x10));
	return on_screen;
}
