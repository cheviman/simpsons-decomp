/**
 *    Name:        objects/buzzing_chaser.c
 *    Description: the buzzing thing let out by the object falling off the shaking scenery
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Sets the chaser rising out with sound 7200, ready to spiral out four times. */
uint16_t buzzing_chaser_start(struct object *object)
{
	uint16_t command = 0, setup = 0;

	setup = buzzing_chaser_setup_ADDRESS;
	vector_object_setup(object, setup);
	object->flags = 0x80u;
	object->attributes = (object->attributes & 0xCFu) | 0x10u;
	object->z_speed = 0x40;
	object->timer = 0x20u;
	object->buzzing_chaser.turn = 1u;
	object->buzzing_chaser.speed = 0x40u;
	object->buzzing_chaser.chases_left = 4u;
	command = 0x7200u;
	vector_queue_sound(command);
	object->state++;
	return setup;
}

/* Rises for 32 frames while spiralling, then flies level. */
void buzzing_chaser_rise(struct object *object)
{
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
	{
		buzzing_chaser_spiral(object);
		return;
	}
	object->z_speed = 0;
	object->animation = 0x9Eu;
	object->timer = 0x20u;
	object->state++;
	buzzing_chaser_spiral(object);
}

/* Moves along a widening spiral: its direction turning faster, its speed falling. */
void buzzing_chaser_spiral(struct object *object)
{
	uint8_t direction = 0;
	uint16_t heading = 0;

	if ((object->timer & 1u) == 0u)
		return;
	object->buzzing_chaser.turn++;
	object->buzzing_chaser.speed--;
	direction = object->buzzing_chaser.direction + object->buzzing_chaser.turn;
	object->buzzing_chaser.direction = direction;
	heading = ((uint32_t)direction << 8) | object->buzzing_chaser.speed;
	vector_set_speed_by_direction(object, heading);
}

/* After 32 frames more of spiralling, starts hitting and chasing. */
void buzzing_chaser_spiral_end(struct object *object)
{
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
	{
		buzzing_chaser_spiral(object);
		return;
	}
	object->timer = 1u;
	object->state++;
	object->flags = 0xC0u;
}

/* Chases its target (circling while it is down), buzzing and picking the nearest player every 64 frames,
   four times. */
struct object *buzzing_chaser_chase(struct object *object)
{
	uint8_t direction = 0, z_speed_high = 0, z_speed_low = 0;
	uint16_t command = 0, direction_to_target = 0, heading = 0;
	struct object *target = NULL;
	uint8_t timer = 0, chases_left = 0;
	uint16_t z = 0, target_height = 0;

	target = OBJECT(object->target);
	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
	{
		if ((int8_t)target->state < 0)
		{
			direction = object->buzzing_chaser.direction + 0x10u;
			object->buzzing_chaser.direction = direction;
			heading = ((uint32_t)direction << 8) | 0x40u;
			vector_set_speed_by_direction(object, heading);
			buzzing_chaser_idle();
			return target;
		}
		if ((object->timer & 0xFu) == 0u)
		{
			z = target->z;
			target_height = z + 0x30u;
			if (object->z <= target_height)
			{
				z_speed_high = 0u;
				z_speed_low = 0x40u;
			}
			else
			{
				z_speed_high = 0xFFu;
				z_speed_low = 0xC0u;
			}
			object->z_speed = ((uint32_t)z_speed_high << 8) | z_speed_low;
		}
		if (object->timer >= 0xFu)
		{
			direction_to_target = vector_direction_to(object, target);
			direction = (uint8_t)(direction_to_target >> 8);
			object->buzzing_chaser.direction = direction;
			heading = ((uint32_t)direction << 8) | 0x40u;
			vector_set_speed_by_direction(object, heading);
			return target;
		}
		direction = object->buzzing_chaser.direction + 0x10u;
		object->buzzing_chaser.direction = direction;
		heading = ((uint32_t)direction << 8) | 0x40u;
		vector_set_speed_by_direction(object, heading);
		buzzing_chaser_idle();
		return target;
	}
	command = 0x7200u;
	vector_queue_sound(command);
	object->timer = 0x40u;
	target = vector_choose_nearest_player(object);
	chases_left = object->buzzing_chaser.chases_left;
	object->buzzing_chaser.chases_left = chases_left - 1u;
	if (chases_left == 1u)
	{
		object->flags = 0x80u;
		object->z_speed = 0;
		object->timer = 0x20u;
		object->state++;
		return target;
	}
	direction_to_target = vector_direction_to(object, target);
	direction = (uint8_t)(direction_to_target >> 8);
	object->buzzing_chaser.direction = direction;
	heading = ((uint32_t)direction << 8) | 0x40u;
	vector_set_speed_by_direction(object, heading);
	return target;
}

/* Does nothing. */
void buzzing_chaser_idle(void)
{
}

/* Circles for 32 frames more, then flies off to the left. */
void buzzing_chaser_fly_off(struct object *object)
{
	uint8_t direction = 0;
	uint16_t heading = 0;
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->x_speed = -0x400;
		object->y_speed = 0;
		object->state++;
		return;
	}
	direction = object->buzzing_chaser.direction + 0x10u;
	object->buzzing_chaser.direction = direction;
	heading = ((uint32_t)direction << 8) | 0x40u;
	vector_set_speed_by_direction(object, heading);
	buzzing_chaser_idle();
}
