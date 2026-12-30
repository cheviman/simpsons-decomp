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

/* Runs the rabbit of stage 2, which flinches when hit and runs off when beaten. */
void rabbit_update(struct object *object, uint8_t state)
{
	switch (state & 0x7F)
	{
	case RABBIT_START:
		rabbit_start(object);
		break;
	case RABBIT_STAND:
		rabbit_stand();
		break;
	case RABBIT_WAIT & 0x7F:
		rabbit_wait();
		break;
	case OBJECT_BEATEN & 0x7F:
		rabbit_beaten(object);
		break;
	case OBJECT_HURT & 0x7F:
		rabbit_hit_steps(object);
		break;
	}
	object_take_special_hit(object);
	remove_off_screen(object, false);
}

/* Beaten: cries out and runs off to the left. */
void rabbit_beaten(struct object *object)
{
	queue_sound(SOUND_HIT);
	object->x_speed = -PIXELS(2);
	object->animation = ANIMATION_RESTART | 1;
	object->state = RABBIT_WAIT;
	face_movement(object);
}

/* Runs its reaction to a hit by its substep. */
void rabbit_hit_steps(struct object *object)
{
	switch (object->action_step & 0x7F)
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
	object->animation = ANIMATION_RESTART | 2;
	object->timer = 64;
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
	if (--object->timer == 0)
	{
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
		object->state = RABBIT_STAND;
		object->animation = ANIMATION_RESTART;
	}
}

/* Sets up the rabbit and has it stand. */
void rabbit_start(struct object *object)
{
	start_object_from_setup(object, rabbit_setup);
	object->state++;
	rabbit_stand();
}

/* Does nothing while it stands. */
void rabbit_stand(void)
{
}
