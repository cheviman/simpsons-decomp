/**
 *    Name:        objects/kent_brockman.c
 *    Description: stage 7's kind B3 object that takes six hits
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Sets up the kind B3 object, good for six hits. */
uint16_t kent_brockman_start(struct object *object)
{
	uint16_t setup = 0;

	setup = kent_brockman_setup_ADDRESS;
	vector_object_setup(object, setup);
	object->attributes = (object->attributes & 0xCFu) | 0x20u;
	object->kent_brockman.hits_left = 6u;
	object->state++;
	return setup;
}

/* Takes a hit, showing the animation of the hits left; the sixth breaks it for good. */
uint16_t kent_brockman_wait_hit(struct object *object, uint16_t states)
{
	uint8_t hits_left = 0;

	if ((object->flags & 0x20u) == 0u)
		return states;
	hits_left = object->kent_brockman.hits_left;
	object->kent_brockman.hits_left = hits_left - 1u;
	if (hits_left == 1u)
	{
		object->animation = 0x83u;
		object->state = 4u;
		return states;
	}
	states = kent_brockman_damage_animations_ADDRESS;
	object->animation = kent_brockman_damage_animations[(int8_t)(object->kent_brockman.hits_left)];
	object->flags = 0x80u;
	object->timer = 0x20u;
	object->state++;
	return states;
}

/* After 32 frames goes back to its standing animation. */
void kent_brockman_hit_end(struct object *object)
{
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->animation = 0x80u;
		object->timer = 0x40u;
		object->state++;
	}
}

/* After 64 frames waits for the next hit. */
void kent_brockman_rest(struct object *object)
{
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
	{
		kent_brockman_broken();
		return;
	}
	object->flags = 0xC0u;
	object->state = 1u;
	kent_brockman_broken();
}

/* Does nothing once broken. */
void kent_brockman_broken(void)
{
}
