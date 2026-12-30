/**
 *    Name:        objects/bird_item.c
 *    Description: the bird that rises, flutters and turns into an object to pick up
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Sets the bird up under the floor, rising. */
void bird_item_start(struct object *object)
{
	vector_object_setup(object, bird_item_setup);
	object->z = -0x80;
	object->flags = OBJECT_SHOWN;
	object->attributes = OBJECT_PRIORITY_2;
	object->z_speed = 0xC0;
	object->state++;
}

/* Rises until 112 pixels over the floor, then starts down at 1 pixel a frame for 48 frames. */
void bird_item_rise(struct object *object)
{
	int16_t z = 0;

	z = object->z;
	if (z >= 0 && z >= 0x70u)
	{
		object->z_speed = -0x100;
		object->timer = 0x30u;
		object->state++;
	}
}

/* Flutters in place for 48 frames, then flies up the screen. */
void bird_item_flutter(struct object *object)
{
	if (--object->timer != 0u)
	{
		object->z_speed = -object->z_speed;
		return;
	}
	object->attributes = OBJECT_PRIORITY_1;
	object->y_speed = -0x100;
	object->z_speed = 0x200;
	object->floor_z = 0x50;
	object->animation = ANIMATION_RESTART | 1u;
	object->state++;
}

/* On landing it becomes an obstacle object lying there as something to pick up and throw. */
void bird_item_land(struct object *object)
{
	if (vector_apply_gravity(object))
	{
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
		object->y_speed = 0;
		object->kind = KIND_OBSTACLES;
		object->animation = ANIMATION_RESTART | 0xCu;
		object->type = OBJECT_TYPE_THROWABLE;
		object->state = 2u;
		object->blocked = 1u;
		object->carried = 0u;
	}
}
