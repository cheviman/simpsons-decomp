/**
 *    Name:        objects/buzzing_chaser.c
 *    Description: the buzzing thing let out by the object falling off the shaking scenery
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Sets the chaser rising out with its sound, ready to spiral out four times. */
void buzzing_chaser_start(struct object *object)
{
	vector_object_setup(object, buzzing_chaser_setup);
	object->flags = OBJECT_SHOWN;
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_1;
	object->z_speed = 0x40;
	object->timer = 0x20u;
	object->buzzing_chaser.turn = 1u;
	object->buzzing_chaser.speed = 0x40u;
	object->buzzing_chaser.chases_left = 4u;
	vector_queue_sound(SOUND_BUZZING);
	object->state++;
}

/* Rises for 32 frames while spiralling, then flies level. */
void buzzing_chaser_rise(struct object *object)
{
	if (--object->timer != 0u)
	{
		buzzing_chaser_spiral(object);
		return;
	}
	object->z_speed = 0;
	object->animation = ANIMATION_RESTART | 0x1Eu;
	object->timer = 0x20u;
	object->state++;
	buzzing_chaser_spiral(object);
}

/* Moves along a widening spiral: its direction turning faster, its speed falling. */
void buzzing_chaser_spiral(struct object *object)
{
	if ((object->timer & 1u) == 0u)
		return;
	object->buzzing_chaser.turn++;
	object->buzzing_chaser.speed--;
	object->buzzing_chaser.direction += object->buzzing_chaser.turn;
	vector_set_speed_by_direction(object, object->buzzing_chaser.direction, object->buzzing_chaser.speed);
}

/* After 32 frames more of spiralling, starts hitting and chasing. */
void buzzing_chaser_spiral_end(struct object *object)
{
	if (--object->timer != 0u)
	{
		buzzing_chaser_spiral(object);
		return;
	}
	object->timer = 1u;
	object->state++;
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
}

/* Chases its target (circling while it is down), buzzing and picking the nearest player every 64 frames,
   four times. */
void buzzing_chaser_chase(struct object *object)
{
	int16_t z_speed = 0;
	struct object *target = NULL;
	uint16_t target_height = 0;

	target = OBJECT(object->target);
	if (--object->timer != 0u)
	{
		if ((target->state & 0x80u) != 0u)
		{
			object->buzzing_chaser.direction += 0x10u;
			vector_set_speed_by_direction(object, object->buzzing_chaser.direction, 0x40u);
			buzzing_chaser_idle();
			return;
		}
		if ((object->timer & 0xFu) == 0u)
		{
			target_height = target->z + 0x30u;
			if ((uint16_t)object->z <= target_height)
				z_speed = 0x40;
			else
				z_speed = -0x40;
			object->z_speed = z_speed;
		}
		if (object->timer >= 0xFu)
		{
			object->buzzing_chaser.direction = vector_direction_to(object, target);
			vector_set_speed_by_direction(object, object->buzzing_chaser.direction, 0x40u);
			return;
		}
		object->buzzing_chaser.direction += 0x10u;
		vector_set_speed_by_direction(object, object->buzzing_chaser.direction, 0x40u);
		buzzing_chaser_idle();
		return;
	}
	vector_queue_sound(SOUND_BUZZING);
	object->timer = 0x40u;
	target = vector_choose_nearest_player(object);
	if (--object->buzzing_chaser.chases_left == 0u)
	{
		object->flags = OBJECT_SHOWN;
		object->z_speed = 0;
		object->timer = 0x20u;
		object->state++;
		return;
	}
	object->buzzing_chaser.direction = vector_direction_to(object, target);
	vector_set_speed_by_direction(object, object->buzzing_chaser.direction, 0x40u);
}

/* Does nothing. */
void buzzing_chaser_idle(void)
{
}

/* Circles for 32 frames more, then flies off to the left. */
void buzzing_chaser_fly_off(struct object *object)
{
	if (--object->timer == 0u)
	{
		object->x_speed = -0x400;
		object->y_speed = 0;
		object->state++;
		return;
	}
	object->buzzing_chaser.direction += 0x10u;
	vector_set_speed_by_direction(object, object->buzzing_chaser.direction, 0x40u);
	buzzing_chaser_idle();
}
