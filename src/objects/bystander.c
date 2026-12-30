/**
 *    Name:        objects/bystander.c
 *    Description: stage 1's bystanders
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Sets a bystander up by its spawn's state: its kind, facing, place and animations, waiting. */
void bystander_start(struct object *object)
{
	uint8_t place = 0;
	const struct bystander *bystander = NULL;

	vector_object_setup(object, bystander_setup);
	object->flags = OBJECT_SHOWN;
	bystander = &bystanders[object->parameter];
	place = bystander->place;
	object->kind = bystander->kind;
	if ((place & 0x80u) != 0u)
	{
		object->attributes = OBJECT_FACES_LEFT;
		place &= 0x7Fu;
	}
	object->bystander.trigger_x = place << 4;
	object->bystander.animations = bystander->animations;
	object->animation = DATA_OF(ITEMS_DATA, struct bystander_animation_set, object->bystander.animations)->waiting;
	object->timer = 0x40u;
	object->state++;
}

/* Waits until the police car stops, then is startled. */
void bystander_wait_car(struct object *object)
{
	const struct bystander_animation_set *animations = NULL;

	if (ram.police_car_stop_signal != 0u)
	{
		animations = DATA_OF(ITEMS_DATA, struct bystander_animation_set, object->bystander.animations);
		object->animation = animations->startled;
		object->state++;
	}
}

/* When the startled animation ends, runs off to the left. */
void bystander_flee(struct object *object)
{
	const struct bystander_animation_set *animations = NULL;

	if ((object->animation_flags & ANIMATION_ENDED) == 0u)
	{
		bystander_gone();
		return;
	}
	object->x_speed = -0x200;
	animations = DATA_OF(ITEMS_DATA, struct bystander_animation_set, object->bystander.animations);
	object->animation = animations->fleeing;
	object->state++;
	face_movement(object);
}

/* Does nothing while it runs off. */
void bystander_gone(void)
{
}
