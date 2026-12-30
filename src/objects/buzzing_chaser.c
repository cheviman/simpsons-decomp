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
	object->z_speed = PIXELS(1) / 4;
	object->timer = 32;
	object->buzzing_chaser.turn = 1;
	object->buzzing_chaser.speed = WALK_PIXELS(4);
	object->buzzing_chaser.chases_left = 4;
	vector_queue_sound(SOUND_BUZZING);
	object->state++;
}

/* Rises for 32 frames while spiralling, then flies level. */
void buzzing_chaser_rise(struct object *object)
{
	if (--object->timer == 0)
	{
		object->z_speed = 0;
		object->animation = ANIMATION_RESTART | 30;
		object->timer = 32;
		object->state++;
	}
	buzzing_chaser_spiral(object);
}

/* Moves along a widening spiral: its direction turning faster, its speed falling. */
void buzzing_chaser_spiral(struct object *object)
{
	if (!(object->timer & 1))
		return;
	object->buzzing_chaser.turn++;
	object->buzzing_chaser.speed--;
	object->buzzing_chaser.direction += object->buzzing_chaser.turn;
	vector_set_speed_by_direction(object, object->buzzing_chaser.direction, object->buzzing_chaser.speed);
}

/* After 32 frames more of spiralling, starts hitting and chasing. */
void buzzing_chaser_spiral_end(struct object *object)
{
	if (--object->timer != 0)
	{
		buzzing_chaser_spiral(object);
		return;
	}
	object->timer = 1;
	object->state++;
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
}

/* Chases its target (circling while it is down), buzzing and picking the nearest player every 64 frames,
   four times. */
void buzzing_chaser_chase(struct object *object)
{
	struct object *target = target_of(object);

	if (--object->timer != 0)
	{
		if (!(target->state & 0x80))
		{
			if (!(object->timer & 0xF))
			{
				uint16_t target_height = target->z + 48;
				int16_t z_speed;

				if ((uint16_t)object->z <= target_height)
					z_speed = PIXELS(1) / 4;
				else
					z_speed = -PIXELS(1) / 4;
				object->z_speed = z_speed;
			}
			if (object->timer >= 15)
			{
				object->buzzing_chaser.direction = vector_direction_to(object, target);
				vector_set_speed_by_direction(object, object->buzzing_chaser.direction, WALK_PIXELS(4));
				return;
			}
		}
		object->buzzing_chaser.direction += TURN / 16;
		vector_set_speed_by_direction(object, object->buzzing_chaser.direction, WALK_PIXELS(4));
		buzzing_chaser_idle();
		return;
	}
	vector_queue_sound(SOUND_BUZZING);
	object->timer = 64;
	target = vector_choose_nearest_player(object);
	if (--object->buzzing_chaser.chases_left == 0)
	{
		object->flags = OBJECT_SHOWN;
		object->z_speed = 0;
		object->timer = 32;
		object->state++;
		return;
	}
	object->buzzing_chaser.direction = vector_direction_to(object, target);
	vector_set_speed_by_direction(object, object->buzzing_chaser.direction, WALK_PIXELS(4));
}

/* Does nothing. */
void buzzing_chaser_idle(void)
{
}

/* Circles for 32 frames more, then flies off to the left. */
void buzzing_chaser_fly_off(struct object *object)
{
	if (--object->timer == 0)
	{
		object->x_speed = -PIXELS(4);
		object->y_speed = 0;
		object->state++;
		return;
	}
	object->buzzing_chaser.direction += TURN / 16;
	vector_set_speed_by_direction(object, object->buzzing_chaser.direction, WALK_PIXELS(4));
	buzzing_chaser_idle();
}
