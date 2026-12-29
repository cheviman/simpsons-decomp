/**
 *    Name:        objects/descent_balloon.c
 *    Description: the balloon a descending fat goon lets go of
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Sets up the balloon, hidden until the fat goon lets it go. */
uint16_t descent_balloon_start(struct object *object)
{
	uint16_t setup = 0;

	setup = descent_balloon_setup_ADDRESS;
	vector_object_setup(object, setup);
	object->flags = 4u;
	object->state++;
	descent_balloon_wait();
	return setup;
}

/* Does nothing while the fat goon holds the balloon. */
void descent_balloon_wait(void)
{
}

/* Shows the balloon over the fat goon's place and starts it rising. */
uint16_t descent_balloon_release(struct object *object)
{
	struct object *carrier = NULL;
	uint16_t carrier_x = 0, carrier_y = 0, z = 0, balloon_z = 0;

	object->flags = 0x88u;
	carrier = OBJECT(object->parent);
	ram.priority_bits = carrier->attributes & 0x30u;
	object->attributes = (object->attributes & 0xCFu) | ram.priority_bits;
	carrier_x = carrier->x;
	object->x = carrier_x;
	carrier_y = carrier->y;
	object->y = carrier_y;
	z = carrier->z;
	balloon_z = z + 0x3Cu;
	object->z = balloon_z;
	object->z_speed = 0x100;
	object->state++;
	return ADDRESS(carrier);
}

/* Rises ever faster, gone once high enough. */
void descent_balloon_fly_away(struct object *object)
{
	object->z_speed += 4u;
	if (object->z >= 0xF0u)
		object->flags = 0u;
}
