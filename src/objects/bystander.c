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
	uint8_t parameter = 0, state = 0;
	uint16_t kind = 0, trigger_place = 0, animations = 0;

	setup = bystander_setup_ADDRESS;
	vector_object_setup(object, setup);
	object->flags = 0x80u;
	parameter = object->parameter;
	bystander = bystanders_ADDRESS + (int8_t)(((uint32_t)parameter << 1) << 1);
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
	animations = BYSTANDER(bystander)->animations;
	bystander_animation_set = animations;
	object->bystander.animations = bystander_animation_set;
	object->animation = BYSTANDER_ANIMATION_SET(bystander_animation_set)->waiting;
	object->timer = 0x40u;
	state = object->state;
	object->state = state + 1u;
	leftover_y = bystander_animation_set;
	return bystander;
}

/* Waits until the police car stops, then is startled. */
uint16_t bystander_wait_car(struct object *object, uint16_t animations)
{
	uint8_t car_stopped = 0, startled = 0, state = 0;
	uint16_t animations_2 = 0;

	car_stopped = io_read8(police_car_stop_signal);
	if (car_stopped != 0u)
	{
		animations_2 = object->bystander.animations;
		animations = animations_2;
		startled = BYSTANDER_ANIMATION_SET(animations)->startled;
		object->animation = startled;
		state = object->state;
		object->state = state + 1u;
	}
	return animations;
}

/* When the startled animation ends, runs off to the left. */
uint16_t bystander_flee(struct object *object, uint16_t states)
{
	uint16_t animations = 0;
	uint8_t animation_flags = 0, fleeing = 0, state = 0;
	uint16_t animations_2 = 0;

	animation_flags = object->animation_flags;
	if ((animation_flags & 1u) == 0u)
	{
		bystander_gone();
		return states;
	}
	object->x_speed = -0x200;
	animations_2 = object->bystander.animations;
	animations = animations_2;
	fleeing = BYSTANDER_ANIMATION_SET(animations)->fleeing;
	object->animation = fleeing;
	state = object->state;
	object->state = state + 1u;
	face_movement(object);
	return animations;
}

/* Does nothing while it runs off. */
void bystander_gone(void)
{
}
