/**
 *    Name:        enemies/goon_bomb.c
 *    Description: the bomb the goons throw
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* The bomb a goon throws (list 2 type 16): runs its state; a strike breaks it. */
uint16_t goon_bomb(struct object *object, uint8_t state)
{
	uint8_t state_2 = 0;
	uint16_t state_handlers = 0;

	state_2 = (uint8_t)state;
	state_handlers = goon_bomb_states_ADDRESS;
	switch ((int8_t)(uint8_t)((uint32_t)state_2 << 1))
	{
	case 0:
		state_handlers = goon_bomb_set_up(object);
		break;
	case 2:
		goon_bomb_fly(object);
		break;
	case 4:
		goon_bomb_explode(object);
		break;
	case 6:
		goon_bomb_explosion_end(object);
		break;
	case -4:
	case -2:
		state_handlers = goon_bomb_broken(object);
		break;
	}
	state_handlers = object_take_special_hit(object, state_handlers);
	return vector_remove_past_right_edge(object, state_handlers);
}

/* Struck (state -1): runs its step. */
uint16_t goon_bomb_broken(struct object *object)
{
	uint16_t step_handlers = 0;

	step_handlers = goon_bomb_broken_steps_ADDRESS;
	switch ((int8_t)(uint8_t)((uint32_t)object->action_step << 1))
	{
	case 0:
		goon_bomb_break(object);
		return step_handlers;
	case 2:
		goon_bomb_break_end(object);
		return step_handlers;
	}
	unreachable();
}

/* Stops and shows hit sparks. */
void goon_bomb_break(struct object *object)
{
	object->x_speed = 0;
	object->z_speed = 0;
	object->kind = 4u;
	object->animation = 0x80u;
	object->action_step++;
}

/* Gone at the sparks' end. */
void goon_bomb_break_end(struct object *object)
{
	if (object->animation_flags & 1u)
		object->flags = 0u;
}

/* Its state 0: a bomb (the goon set's animation 34) thrown up and forward the way its thrower faces. */
uint16_t goon_bomb_set_up(struct object *object)
{
	uint16_t setup = 0;
	struct object *thrower = NULL;

	setup = goon_bomb_setup_ADDRESS;
	vector_object_setup(object, setup);
	object->z_speed = 0x200;
	object->x_speed = 0x200;
	thrower = OBJECT(object->parent);
	if ((thrower->attributes & 0x40u) != 0u)
		object->x_speed = 0u - object->x_speed;
	object->flags = 0xC8u;
	object->state++;
	return ADDRESS(thrower);
}

/* Flying (state 1): falls with gravity; landing, explodes (kind 9C animation 8A) with a hit box and
   sound 6F00. */
void goon_bomb_fly(struct object *object)
{
	uint32_t landed = 0;
	uint16_t command = 0;

	landed = vector_apply_gravity(object);
	if (landed == 0u)
		return;
	object->x_speed = 0;
	object->kind = 0x9Cu;
	object->animation = 0x8Au;
	object->flags = 0xC0u;
	leftover_y = goon_bomb_fly_box_ADDRESS;
	vector_set_hit_box(object);
	object->state++;
	command = 0x6F00u;
	vector_queue_sound(command);
}

/* Exploding (state 2): its flags back to 80, then waits for the explosion's end. */
void goon_bomb_explode(struct object *object)
{
	object->flags = 0x80u;
	object->state++;
	goon_bomb_explosion_end(object);
}

/* Gone at the explosion's end. */
void goon_bomb_explosion_end(struct object *object)
{
	if (object->animation_flags & 1u)
		object->flags = 0u;
}
