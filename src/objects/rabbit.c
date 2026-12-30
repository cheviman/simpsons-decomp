/**
 *    Name:        objects/rabbit.c
 *    Description: the kind 95 character of stage 2
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Beaten: cries out and runs off to the left. */
void rabbit_beaten(struct object *object)
{
	vector_queue_sound(SOUND_HIT);
	object->x_speed = -0x200;
	object->animation = ANIMATION_RESTART | 1u;
	object->state = RABBIT_WAIT;
	face_movement(object);
}

/* Runs its reaction to a hit by its substep. */
void rabbit_hit_steps(struct object *object)
{
	switch (object->action_step & 0x7Fu)
	{
	case RABBIT_HIT:
		rabbit_hit(object);
		return;
	case RABBIT_HIT_END:
		rabbit_hit_end(object);
		return;
	}
	unreachable();
}

/* Shows its hit animation for 64 frames. */
void rabbit_hit(struct object *object)
{
	object->animation = ANIMATION_RESTART | 2u;
	object->timer = 0x40u;
	object->action_step++;
	rabbit_wait();
}

/* Does nothing. */
void rabbit_wait(void)
{
}

/* After its hit animation, stands again. */
void rabbit_hit_end(struct object *object)
{
	if (--object->timer == 0u)
	{
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
		object->state = RABBIT_STAND;
		object->animation = ANIMATION_RESTART;
	}
}

/* Sets up the rabbit and has it stand. */
void rabbit_start(struct object *object)
{
	vector_object_setup(object, rabbit_setup);
	object->state++;
	rabbit_stand();
}

/* Does nothing while it stands. */
void rabbit_stand(void)
{
}
