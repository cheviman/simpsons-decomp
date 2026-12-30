/**
 *    Name:        objects/object_setup.c
 *    Description: an object's setup and hit box, gravity and landing, the screen's edges
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Starts the object from a setup record: on and in the hit checks, its kind and animation (started
   again), its hit box, its life and its points, and its sprites' priority from the floor map where it
   stands. */
void start_object_from_setup(struct object *object, const struct object_setup *setup)
{
	uint32_t no_floor = 0;
	uint8_t floor_value = 0;

	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	object->kind = setup->kind;
	object->animation = setup->animation | ANIMATION_RESTART;
	object->hit_box = setup->box;
	set_hit_box(object, DATA_BESIDE(setup, struct hit_box, object->hit_box));
	object->vitality = setup->life;
	object->points = setup->points & 0x7Fu;
	ram.setup_attributes = object->attributes & ~OBJECT_PRIORITY;
	floor_at_offset(object, 0u, &floor_value, &no_floor);
	object->next_floor_cell = floor_value;
	object->attributes = (floor_value & OBJECT_PRIORITY) | ram.setup_attributes;
}

/* Pulls the object's height speed down by gravity and, once it falls, caps its fall and lands it on its
   floor (carry set when it lands). */
uint32_t apply_gravity(struct object *object)
{
	uint8_t z_speed_2 = 0;
	int16_t z_speed = 0;

	z_speed = object->z_speed - 0x60u;
	object->z_speed = z_speed;
	if (z_speed >= 0)
		return 0u;
	z_speed_2 = z_speed >> 8;
	return cap_fall_and_land(object, z_speed_2);
}

/* Caps the object's fall at 8 pixels a frame and, once it is within 7 pixels of its floor, lands it
   there (carry set): its height speed stopped, no longer in the air. */
uint32_t cap_fall_and_land(struct object *object, uint8_t z_speed)
{
	if (z_speed < 0xF8u)
		object->z_speed = (object->z_speed & 0xFFu) | 0xF800u;
	ram.land_at_height = object->floor_z + 7u;
	if (ram.land_at_height < (uint16_t)object->z)
		return 0u;
	object->z_speed = 0;
	object->z = object->floor_z;
	object->flags &= ~OBJECT_IN_AIR;
	object->animation_flags |= ANIMATION_DRAW_NOW;
	return 1u;
}

/* While the object falls (its height speed below 0), caps its fall and lands it on its floor (carry set
   when it lands). */
uint32_t land_if_falling(struct object *object)
{
	int8_t z_speed = 0;

	z_speed = object->z_speed >> 8;
	if (z_speed >= 0)
		return 0u;
	return cap_fall_and_land(object, z_speed);
}

/* Copies a hit box record into the object: its power and kind of hit, its half sizes and its offsets. */
void set_hit_box(struct object *object, const struct hit_box *box)
{
	object->damage = box->damage;
	object->attack = box->attack;
	object->box_width = box->box_width;
	object->box_depth = box->box_depth;
	object->box_height = box->box_height;
	object->box_dx = box->box_dx;
	object->box_dy = box->box_dy;
	object->box_dz = box->box_dz;
}

/* Stops the object's x speed when it is more than 48 pixels off either side of the screen (objects' x
   runs 40-17F across it). */
void stop_beyond_screen_edge(struct object *object)
{
	if (object->flags != OBJECT_FREE && !X_BETWEEN(object->x, PAST_LEFT(0x30), PAST_RIGHT(0x30)))
		object->x_speed = 0;
}

/* Removes the object once it is more than 64 pixels off either side of the screen; an enemy also lets go
   of its target, and one with no life left is marked defeated. */
void enemy_remove_off_screen(struct object *object)
{
	if (object->flags == OBJECT_FREE)
		return;
	if (X_BETWEEN(object->x, PAST_LEFT(0x40), PAST_RIGHT(0x40)))
		return;
	object->flags = OBJECT_FREE;
	if (ADDRESS(object) >= ADDRESS(OBJECT_NUMBER(22)))
		return;
	if (object->vitality == 0u)
	{
		enemy_mark_defeated(object);
		return;
	}
	enemy_release_target(object);
}

/* Whether the enemy is on the screen, 16 pixels in from its edges (carry set). */
uint32_t enemy_on_screen(struct object *object)
{
	return X_BETWEEN(object->x, PAST_LEFT(-0x10), PAST_RIGHT(-0x10));
}
