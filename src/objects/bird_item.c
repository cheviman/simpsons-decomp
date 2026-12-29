/**
 *    Name:        objects/bird_item.c
 *    Description: the bird that rises, flutters and turns into an object to pick up
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Sets the bird up under the floor, rising. */
uint16_t bird_item_start(struct object *object)
{
	uint16_t setup = 0;
	uint8_t state = 0;

	setup = bird_item_setup_ADDRESS;
	vector_object_setup(object, setup);
	object->z = 0xFF80u;
	object->flags = 0x80u;
	object->attributes = 0x20u;
	object->z_speed = 0xC0;
	state = object->state;
	object->state = state + 1u;
	return setup;
}

/* Rises until 0070 over the floor. */
void bird_item_rise(struct object *object)
{
	uint16_t height = 0;
	uint8_t state = 0;
	uint16_t z = 0;

	z = object->z;
	height = z;
	if ((int16_t)z >= 0 && height >= 0x70u)
	{
		object->z_speed = -0x100;
		object->timer = 0x30u;
		state = object->state;
		object->state = state + 1u;
	}
}

/* Flutters in place for 48 frames, then flies up the screen. */
void bird_item_flutter(struct object *object)
{
	uint8_t timer = 0, state = 0;
	uint16_t z_speed = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
	{
		z_speed = object->z_speed;
		object->z_speed = 0u - z_speed;
		return;
	}
	object->attributes = 0x10u;
	object->y_speed = -0x100;
	object->z_speed = 0x200;
	object->floor_z = 0x50u;
	object->animation = 0x81u;
	state = object->state;
	object->state = state + 1u;
}

/* Comes down as a kind 05 object (animation 8C) lying as a throwable (list 1 type 01). */
void bird_item_land(struct object *object)
{
	uint32_t landed = 0;
	uint16_t ignored16 = 0;

	vector_apply_gravity(object, &ignored16, &landed);
	if (landed)
	{
		object->flags = 0xC0u;
		object->y_speed = 0;
		object->kind = 5u;
		object->animation = 0x8Cu;
		object->type = 1;
		object->state = 2u;
		object->blocked = 1u;
		object->carried = 0u;
	}
}
