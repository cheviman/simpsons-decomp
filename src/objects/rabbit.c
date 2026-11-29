/**
 *    Name:        objects/rabbit.c
 *    Description: the kind 95 character of stage 2
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    27-11-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Beaten: cries out (sound 6300) and runs off to the left. */
void rabbit_beaten_4p(uint16_t object)
{
	uint16_t command = 0;

	command = 0x6300u;
	vector_queue_sound_4p(command);
	OBJECT(object)->x_speed = -0x200;
	OBJECT(object)->animation = 0x81u;
	OBJECT(object)->state = 0xFDu;
	face_movement(object);
}

/* Beaten: cries out (sound 6300) and runs off to the left. */
void rabbit_beaten_2pj(uint16_t object)
{
	uint32_t zero = 0, negative = 0, overflow = 0, carry = 0;
	uint16_t command = 0;

	command = 0x6300u;
	vector_queue_sound_2pj(command, &zero, &negative, &overflow, &carry);
	OBJECT(object)->x_speed = -0x200;
	OBJECT(object)->animation = 0x81u;
	OBJECT(object)->state = 0xFDu;
	face_movement(object);
}

/* Runs its reaction to a hit by its substep. */
uint16_t rabbit_hit_steps(uint16_t object)
{
	uint16_t step_handlers = 0;
	uint8_t action_step = 0;

	for (;;)
	{
		step_handlers = rabbit_hit_step_handlers_ADDRESS;
		action_step = OBJECT(object)->action_step;
		switch ((int8_t)(uint8_t)((uint32_t)action_step << 1))
		{
		case 0:
			rabbit_hit(object);
			return step_handlers;
		case 2:
			break;
		case -10:
			rabbit_wait();
			return step_handlers;
		case -8:
			rabbit_beaten(object);
			return step_handlers;
		case -6:
			continue;
		case -4:
			return rabbit_start(object);
		case -2:
			rabbit_stand();
			return step_handlers;
		}
		break;
	}
	rabbit_hit_end(object);
	return step_handlers;
}

/* Shows its hit animation for 64 frames. */
void rabbit_hit(uint16_t object)
{
	uint8_t action_step = 0;

	OBJECT(object)->animation = 0x82u;
	OBJECT(object)->timer = 0x40u;
	action_step = OBJECT(object)->action_step;
	OBJECT(object)->action_step = action_step + 1u;
	rabbit_wait();
}

/* Does nothing. */
void rabbit_wait(void)
{
}

/* After its hit animation, stands again. */
void rabbit_hit_end(uint16_t object)
{
	uint8_t timer = 0;

	timer = OBJECT(object)->timer;
	OBJECT(object)->timer = timer - 1u;
	if (timer == 1u)
	{
		OBJECT(object)->flags = 0xC0u;
		OBJECT(object)->state = 1u;
		OBJECT(object)->animation = 0x80u;
	}
}

/* Sets up the kind 95 character. */
uint16_t rabbit_start(uint16_t object)
{
	uint16_t setup = 0;
	uint8_t state = 0;

	setup = rabbit_setup_ADDRESS;
	vector_object_setup(object, setup);
	state = OBJECT(object)->state;
	OBJECT(object)->state = state + 1u;
	rabbit_stand();
	return setup;
}

/* Does nothing while it stands. */
void rabbit_stand(void)
{
}

/* Runs an item that a hit container let out: it hops up, falls, and on landing turns into the pickup its
   record says (a food, a broom, a hammer, a slingshot, an obstacle). */
uint16_t released_item_update(uint16_t object, uint8_t state)
{
	uint8_t b = 0;
	uint16_t u = 0;

	b = (uint8_t)state;
	u = released_item_states_ADDRESS;
	switch ((int8_t)(uint8_t)((uint32_t)b << 1))
	{
	case 0:
		return released_item_start(object);
	case 2:
		released_item_land(object);
		return u;
	}
	unreachable();
}

/* Runs an invisible hit box in the scenery that, hit by a player, lets out the item its number says (a
   food, a weapon or an obstacle). */
uint16_t hidden_item_update(uint16_t object, uint8_t state)
{
	uint32_t carry = 0;
	uint8_t b = 0;
	uint16_t u = 0;

	b = (uint8_t)state;
	u = hidden_item_states_ADDRESS;
	switch ((int8_t)(uint8_t)((uint32_t)b << 1))
	{
	case 0:
		u = hidden_item_start(object);
		break;
	case 2:
		hidden_item_wait(object);
		break;
	case -4:
	case -2:
		u = hidden_item_hit_steps(object);
		break;
	}
	u = object_take_special_hit_2pj(object, u);
	remove_off_screen(object, carry);
	return u;
}

/* Runs an invisible hit box in the scenery that, hit by a player, drops what its parameter says: two
   high foods, two low foods or an obstacle. */
uint16_t scenery_dropper_update(uint16_t object, uint8_t state)
{
	uint32_t carry = 0;
	uint8_t b = 0;
	uint16_t u = 0;

	b = (uint8_t)state;
	u = scenery_dropper_states_ADDRESS;
	switch ((int8_t)(uint8_t)((uint32_t)b << 1))
	{
	case 0:
		u = scenery_dropper_start(object);
		break;
	case 2:
		scenery_dropper_wait();
		break;
	case -8:
		u = hidden_item_release(object);
		break;
	case -6:
		hidden_item_vanish(object);
		break;
	case -4:
	case -2:
		u = scenery_dropper_hit(object);
		break;
	}
	u = object_take_special_hit_2pj(object, u);
	remove_off_screen(object, carry);
	return u;
}

/* Runs a food that pops out of a scenery dropper: it appears, waits to be hit, then falls and turns into
   a food pickup. */
uint16_t popped_food_update(uint16_t object, uint8_t state)
{
	uint32_t carry = 0;
	uint8_t b = 0;
	uint16_t u = 0;

	b = (uint8_t)state;
	u = popped_food_states_ADDRESS;
	switch ((int8_t)(uint8_t)((uint32_t)b << 1))
	{
	case 0:
		u = popped_food_start(object);
		break;
	case 2:
		u = popped_food_appear(object, u);
		break;
	case 4:
		popped_food_wait();
		break;
	case 6:
		popped_food_hit(object);
		break;
	case 8:
		released_item_land(object);
		break;
	case -10:
		u = scenery_dropper_drop_two_high_foods(object);
		break;
	case -8:
		u = scenery_dropper_drop_two_foods(object);
		break;
	case -6:
		u = scenery_dropper_drop_obstacle(object);
		break;
	case -4:
	case -2:
		u = popped_food_hit_steps(object);
		break;
	}
	u = object_take_special_hit_2pj(object, u);
	remove_off_screen(object, carry);
	return u;
}
