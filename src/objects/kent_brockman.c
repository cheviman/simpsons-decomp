/**
 *    Name:        objects/kent_brockman.c
 *    Description: stage 7's kind B3 object that takes six hits
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Sets up Kent Brockman, good for six hits. */
void kent_brockman_start(struct object *object)
{
	vector_object_setup(object, kent_brockman_setup);
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_2;
	object->kent_brockman.hits_left = 6u;
	object->state++;
}

/* Takes a hit, showing the animation of the hits left; the sixth breaks it for good. */
void kent_brockman_wait_hit(struct object *object)
{
	if ((object->flags & OBJECT_WAS_HIT) == 0u)
		return;
	if (--object->kent_brockman.hits_left == 0u)
	{
		object->animation = ANIMATION_RESTART | 3u;
		object->state = KENT_BROCKMAN_BROKEN;
		return;
	}
	object->animation = kent_brockman_damage_animations[object->kent_brockman.hits_left];
	object->flags = OBJECT_SHOWN;
	object->timer = 0x20u;
	object->state++;
}

/* After 32 frames goes back to its standing animation. */
void kent_brockman_hit_end(struct object *object)
{
	if (--object->timer == 0u)
	{
		object->animation = ANIMATION_RESTART;
		object->timer = 0x40u;
		object->state++;
	}
}

/* After 64 frames waits for the next hit. */
void kent_brockman_rest(struct object *object)
{
	if (--object->timer != 0u)
	{
		kent_brockman_broken();
		return;
	}
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	object->state = KENT_BROCKMAN_WAIT_HIT;
	kent_brockman_broken();
}

/* Does nothing once broken. */
void kent_brockman_broken(void)
{
}
