/**
 *    Name:        objects/bystander.c
 *    Description: stage 1's bystanders
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Sets a bystander up by its spawn's state: its kind, facing, place and animations, waiting. */
uint16_t bystander_start(struct object *object)
{
	uint8_t place = 0;
	uint16_t bystander = 0, bystander_animation_set = 0, setup = 0;
	uint16_t kind = 0, trigger_place = 0;

	setup = bystander_setup_ADDRESS;
	vector_object_setup(object, setup);
	object->flags = 0x80u;
	bystander = bystanders_ADDRESS + (int8_t)(((uint32_t)object->parameter << 1) << 1);
	kind = (((uint32_t)BYSTANDER(bystander)->kind << 8u) | BYSTANDER(bystander)->place);
	place = (uint8_t)kind;
	object->kind = kind >> 8;
	if ((int8_t)place < 0)
	{
		object->attributes = 0x40u;
		place &= 0x7Fu;
	}
	trigger_place = (uint32_t)place << 4;
	object->bystander.trigger_x = trigger_place;
	bystander_animation_set = BYSTANDER(bystander)->animations;
	object->bystander.animations = bystander_animation_set;
	object->animation = BYSTANDER_ANIMATION_SET(bystander_animation_set)->waiting;
	object->timer = 0x40u;
	object->state++;
	leftover_y = bystander_animation_set;
	return bystander;
}

/* Waits until the police car stops, then is startled. */
uint16_t bystander_wait_car(struct object *object, uint16_t animations)
{
	if (ram.police_car_stop_signal != 0u)
	{
		animations = object->bystander.animations;
		object->animation = BYSTANDER_ANIMATION_SET(animations)->startled;
		object->state++;
	}
	return animations;
}

/* When the startled animation ends, runs off to the left. */
uint16_t bystander_flee(struct object *object, uint16_t states)
{
	uint16_t animations = 0;

	if ((object->animation_flags & 1u) == 0u)
	{
		bystander_gone();
		return states;
	}
	object->x_speed = -0x200;
	animations = object->bystander.animations;
	object->animation = BYSTANDER_ANIMATION_SET(animations)->fleeing;
	object->state++;
	face_movement(object);
	return animations;
}

/* Does nothing while it runs off. */
void bystander_gone(void)
{
}
