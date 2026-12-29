/**
 *    Name:        objects/unused_objects.c
 *    Description: objects nothing puts in
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Unused: sets the kind B7 object moving left; state 0 only slides. */
void unused_kind_b7_start(struct object *object)
{
	uint16_t setup = 0;

	setup = unused_kind_b7_setup_ADDRESS;
	vector_object_setup(object, setup);
	object->flags = 0xC8u;
	object->floor_z = 0u;
	object->x_speed = -0x200;
	if (object->parameter != 0u)
	{
		object->state++;
		return;
	}
	object->state = 3u;
}

/* Unused: falls and bounces high with sound 2000. */
void unused_kind_b7_bounce(struct object *object)
{
	uint32_t landed = 0;
	uint16_t command = 0;

	object->z_speed -= 0x40u;
	landed = vector_check_landing(object);
	if (landed == 0u)
		return;
	object->flags = 0xC8u;
	object->z_speed = 0x600;
	command = 0x2000u;
	vector_queue_sound(command);
	object->state++;
}

/* Unused: falls and lands with sound 2000. */
void unused_kind_b7_land(struct object *object)
{
	uint32_t landed = 0;
	uint16_t command = 0;

	object->z_speed -= 0x40u;
	landed = vector_check_landing(object);
	if (landed == 0u)
		return;
	command = 0x2000u;
	vector_queue_sound(command);
	object->state++;
	unused_kind_b7_speed_up(object);
}

/* Unused: speeds the object up to the left. */
void unused_kind_b7_speed_up(struct object *object)
{
	object->x_speed -= 0x10u;
}

/* Unused: runs the unused obstacle by its state, then takes a special hit. */
void unused_obstacle_update(struct object *object, uint8_t state)
{
	switch ((int8_t)(uint8_t)((uint32_t)state << 1))
	{
	case 0:
		unused_obstacle_start(object);
		break;
	case 2:
		unused_obstacle_idle();
		break;
	case -4:
	case -2:
		unused_obstacle_break_steps(object);
		break;
	}
	object_take_special_hit(object, 0u);
}

/* Unused: runs the obstacle's breaking by its substep. */
void unused_obstacle_break_steps(struct object *object)
{
	switch ((int8_t)(uint8_t)((uint32_t)object->action_step << 1))
	{
	case 0:
		unused_obstacle_break(object);
		return;
	case 2:
		unused_obstacle_break_end(object);
		return;
	}
}

/* Unused: breaks the obstacle with sound 6C00. */
void unused_obstacle_break(struct object *object)
{
	uint16_t command = 0;

	object->animation = 0x80u;
	command = 0x6C00u;
	vector_queue_sound(command);
	object->action_step++;
}

/* Unused: takes the obstacle away when its breaking animation ends. */
void unused_obstacle_break_end(struct object *object)
{
	if (object->animation_flags & 1u)
		object->flags = 0u;
}

/* Unused: sets up an obstacle at x 0200 with sound 6700. */
void unused_obstacle_start(struct object *object)
{
	uint16_t command = 0, setup = 0;

	setup = unused_obstacle_setup_ADDRESS;
	vector_object_setup(object, setup);
	object->x = 0x200u;
	object->attributes = 0x10u;
	command = 0x6700u;
	vector_queue_sound(command);
	object->state++;
}

/* Unused: does nothing. */
void unused_obstacle_idle(void)
{
}
