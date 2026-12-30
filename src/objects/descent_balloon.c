/**
 *    Name:        objects/descent_balloon.c
 *    Description: the balloon a descending fat goon lets go of
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Sets up the balloon, hidden until the fat goon lets it go. */
void descent_balloon_start(struct object *object)
{
	vector_object_setup(object, descent_balloon_setup);
	object->flags = OBJECT_HIDDEN;
	object->state++;
	descent_balloon_wait();
}

/* Does nothing while the fat goon holds the balloon. */
void descent_balloon_wait(void)
{
}

/* Shows the balloon over the fat goon's place and starts it rising. */
void descent_balloon_release(struct object *object)
{
	struct object *carrier = NULL;

	object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
	carrier = OBJECT(object->parent);
	ram.priority_bits = carrier->attributes & OBJECT_PRIORITY;
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | ram.priority_bits;
	object->x = carrier->x;
	object->y = carrier->y;
	object->z = carrier->z + 0x3Cu;
	object->z_speed = 0x100;
	object->state++;
}

/* Rises ever faster, gone once high enough. */
void descent_balloon_fly_away(struct object *object)
{
	object->z_speed += 4u;
	if (object->z >= 0xF0u)
		object->flags = OBJECT_FREE;
}
