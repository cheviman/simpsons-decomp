/**
 *    Name:        objects/fireman_goon_effect.c
 *    Description: an object that shows kind 90's animation 11 once
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Puts in a fireman_goon_effect object at the object's place. */
void spawn_fireman_goon_effect(struct object *object)
{
	spawn_child_object(object, fireman_goon_effect_child);
}

/* The object that shows an effect animation of the firefighter goon once, by its state. */
void fireman_goon_effect(struct object *object, uint8_t state)
{
	switch (state & 0x7F)
	{
	case FIREMAN_GOON_EFFECT_START:
		fireman_goon_effect_start(object);
		return;
	case FIREMAN_GOON_EFFECT_WAIT:
		fireman_goon_effect_wait(object);
		return;
	}
	unreachable();
}

/* Sets up the firefighter goon's effect and shows it. */
void fireman_goon_effect_start(struct object *object)
{
	start_object_from_setup(object, fireman_goon_effect_setup);
	object->flags = OBJECT_SHOWN;
	object->state++;
}

/* Removes it once its animation has run to its end. */
void fireman_goon_effect_wait(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
		object->flags = OBJECT_FREE;
}
