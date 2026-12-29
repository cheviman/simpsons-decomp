/**
 *    Name:        objects/items.c
 *    Description: the items and the food lying in the stages, and who brings them
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Sets up the item its spawn's state picks. */
uint16_t item_start(struct object *object)
{
	uint16_t setup = 0;

	setup = item_setups[(int8_t)((uint8_t)((uint32_t)object->parameter << 1)) / 2];
	vector_object_setup(object, setup);
	object->state++;
	item_lie();
	return setup;
}

/* Does nothing while the item lies. */
void item_lie(void)
{
}

/* Taken: the item goes away. */
void item_taken(struct object *object)
{
	object->flags = 0u;
}

/* Sets food jumping out: its animation, hit kind, gravity and speeds by its spawn's state, away from
   where it came from. */
uint16_t food_jump_out_start(struct object *object)
{
	uint8_t half_roll = 0;
	uint16_t chosen_move = 0, setup = 0;
	struct object *source = NULL;
	uint8_t roll = 0;
	uint16_t animation_and_hit = 0, move_gravity = 0, move_x_speed = 0, move_z_speed = 0, source_x = 0;

	setup = food_jump_out_setup_ADDRESS;
	vector_object_setup(object, setup);
	object->flags = 0x80u;
	chosen_move = (((uint32_t)FOOD_MOVE(food_moves_ADDRESS + (uint8_t)((object->parameter & 3u) << 1) - 0x8u)->animation << 8u) | FOOD_MOVE(food_moves_ADDRESS + (uint8_t)((object->parameter & 3u) << 1) - 0x8u)->hit_kind);
	animation_and_hit = (((uint32_t)FOOD_MOVE(chosen_move)->animation << 8u) | FOOD_MOVE(chosen_move)->hit_kind);
	object->animation = (animation_and_hit >> 8) | 0x80u;
	object->attack = animation_and_hit;
	move_gravity = FOOD_MOVE(chosen_move)->gravity;
	object->food_jump_out.bounce_speed = move_gravity;
	move_x_speed = FOOD_MOVE(chosen_move)->x_speed;
	object->x_speed = move_x_speed;
	roll = ram.random_number;
	half_roll = roll >> 1;
	if ((roll & 1u) == 0u)
		object->x_speed = (object->x_speed & 0xFF00u) | (half_roll & 0xFFu);
	move_z_speed = FOOD_MOVE(chosen_move)->z_speed;
	object->z_speed = move_z_speed;
	object->zoom_x = 0x40u;
	object->zoom_y = 0x40u;
	object->attributes = (object->attributes & 0xCFu) | 0x10u;
	source = OBJECT(object->food_jump_out.source);
	source_x = source->x;
	if (source_x < object->x)
		object->x_speed = 0u - object->x_speed;
	object->food_jump_out.bounces_left = 3u;
	object->state++;
	return ADDRESS(source);
}

/* Falls and bounces three times, lower each time, then lies for 64 frames (states 0 and 1 vanish on
   landing). */
void food_jump_out_bounce(struct object *object)
{
	uint32_t landed = 0;
	uint8_t bounces_left = 0;
	uint16_t z_speed = 0, next_z_speed = 0;

	z_speed = object->z_speed;
	next_z_speed = z_speed - object->food_jump_out.bounce_speed;
	object->z_speed = next_z_speed;
	landed = vector_check_landing(object);
	if (landed == 0u)
		return;
	if (object->parameter < 2u)
	{
		object->flags = 0u;
		return;
	}
	object->flags = 0xC0u;
	bounces_left = object->food_jump_out.bounces_left;
	object->food_jump_out.bounces_left = bounces_left - 1u;
	if (bounces_left == 1u)
	{
		object->x_speed = 0;
		object->timer = 0x40u;
		object->state = 5u;
		return;
	}
	object->z_speed = (object->z_speed & 0xFFu) | (((uint32_t)object->food_jump_out.bounces_left << 1 & 0xFFu) << 8u);
}

/* When its time runs out uneaten, turns into a puff. */
void food_jump_out_expire(struct object *object)
{
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->kind = 4u;
		object->animation = 0x80u;
		object->flags = 0x80u;
		object->state++;
	}
}

/* Takes the puff away when its animation ends. */
void food_jump_out_vanish(struct object *object)
{
	if (object->animation_flags & 1u)
		object->flags = 0u;
}

/* Sets up a piece of food: its animation and hit kind by its spawn's state. */
uint16_t food_start(struct object *object)
{
	uint16_t hit_kinds = 0, setup = 0;

	setup = food_setup_ADDRESS;
	vector_object_setup(object, setup);
	hit_kinds = food_set_hit_kind(object);
	object->zoom_x = 0x40u;
	object->zoom_y = 0x40u;
	object->animation = object->parameter | 0x80u;
	object->state++;
	food_lie();
	return hit_kinds;
}

/* Does nothing while the food lies. */
void food_lie(void)
{
}

/* Gives the food the hit kind of its animation (what touching it does). */
uint16_t food_set_hit_kind(struct object *object)
{
	uint16_t hit_kinds = 0;

	hit_kinds = food_hit_kinds_ADDRESS;
	object->attack = food_hit_kinds[(object->parameter & 0x7Fu) >> 1];
	return hit_kinds;
}

/* Eaten: pops up with sound 2401. */
void food_eaten(struct object *object)
{
	uint16_t command = 0;

	object->attributes &= 0xBFu;
	object->flags = 0x80u;
	command = 0x2401u;
	vector_queue_sound(command);
	object->x_speed = 0;
	object->y_speed = -0x80;
	object->z_speed = 0x300;
	object->timer = 0x20u;
	object->state++;
}

/* Shrinks for 32 frames, then stops. */
void food_eaten_shrink(struct object *object)
{
	uint8_t timer = 0;
	uint16_t zoom_x = 0, smaller_zoom = 0;

	object->flags = 0x90u;
	zoom_x = (((uint32_t)object->zoom_x << 8u) | object->zoom_y);
	smaller_zoom = zoom_x - 0x101u;
	object->zoom_x = (uint8_t)(smaller_zoom >> 8u);
	object->zoom_y = (uint8_t)smaller_zoom;
	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->timer = 0x10u;
		object->y_speed = 0;
		object->z_speed = 0;
		object->state++;
	}
}

/* Vanishes after 16 frames. */
void food_eaten_vanish(struct object *object)
{
	uint8_t timer = 0;

	object->flags = 0x90u;
	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
		object->flags = 0u;
}

/* Sets up dropped food with the animation its spawn's state gives. */
uint16_t dropped_food_start(struct object *object)
{
	uint16_t setup = 0;

	setup = food_setup_ADDRESS;
	vector_object_setup(object, setup);
	object->flags = 0x80u;
	object->attributes = 0x10u;
	object->zoom_x = 0x40u;
	object->zoom_y = 0x40u;
	object->animation = object->parameter | 0x80u;
	object->state++;
	return setup;
}

/* Sets up the kind A5 character walking in from the right, with a partner when more than 2 players are
   present. */
uint16_t girl_with_food_start(struct object *object)
{
	uint32_t slot_found = 0;
	uint8_t partner_number = 0;
	uint16_t ignored16 = 0, ignored16_2 = 0, setup = 0;
	struct object *partner_or_hit_kinds = NULL;
	uint8_t parameter = 0;

	setup = girl_with_food_setup_ADDRESS;
	vector_object_setup(object, setup);
	partner_or_hit_kinds = OBJECT(food_set_hit_kind(object));
	object->attributes = (object->attributes & 0xCFu) | 0x10u;
	ram.girl_with_food_drop_count = 0u;
	ram.girl_with_food_leave_count = 0u;
	object->girl_with_food.food_dropped = 0u;
	parameter = object->parameter;
	partner_number = parameter;
	if ((int8_t)parameter >= 0 && ram.stage_player_count > 2u)
	{
		leftover_y = girl_with_food_partners[partner_number & 3u];
		vector_spawn_child(object, &ignored16, &partner_or_hit_kinds, &ignored16_2, &slot_found);
	}
	object->animation = ((uint32_t)object->parameter << 1) | 0x80u;
	object->timer = 0x40u;
	object->x_speed = -0x100;
	object->state++;
	face_movement(object);
	return ADDRESS(partner_or_hit_kinds);
}

/* Walks in for 64 frames and stops, or stops at once when another one has dropped food. */
void girl_with_food_walk_in(struct object *object)
{
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->x_speed = 0;
		object->state = 5u;
		return;
	}
	if (ram.girl_with_food_drop_count != 0u)
		object->state++;
}

/* Drops its food (counted in 187C) and shows its dropping animation. */
uint16_t girl_with_food_drop_food(struct object *object, uint16_t states)
{
	uint32_t slot_found = 0;
	uint16_t ignored16 = 0, ignored16_2 = 0;
	struct object *food = OBJECT(0u);

	object->x_speed = 0;
	if (object->girl_with_food.food_dropped == 0u)
	{
		object->timer = 0u;
		object->state = 5u;
		return states;
	}
	ram.girl_with_food_drop_count++;
	leftover_y = girl_with_food_food_drops[(int8_t)((uint8_t)((uint32_t)object->parameter << 1)) / 2];
	vector_spawn_child(object, &ignored16, &food, &ignored16_2, &slot_found);
	object->flags = 0x80u;
	object->animation = 0x8Au;
	object->state++;
	return ADDRESS(food);
}

/* When the dropping animation ends, walks off, or waits. */
void girl_with_food_after_drop(struct object *object)
{
	if ((object->animation_flags & 1u) == 0u)
	{
		girl_with_food_walking();
		return;
	}
	if (object->girl_with_food.food_dropped != 0u)
	{
		object->state++;
		object->animation = 0x88u;
		girl_with_food_walk_off(object);
		return;
	}
	object->state = 6u;
}

/* Walks off (counted in 187D), the first one and the partner going opposite ways. */
void girl_with_food_walk_off(struct object *object)
{
	object->x_speed = 0x180;
	ram.girl_with_food_leave_count++;
	if (ram.girl_with_food_leave_count == 1u)
	{
		if ((int8_t)object->parameter < 0)
		{
			face_movement(object);
			return;
		}
		object->x_speed = 0u - object->x_speed;
		face_movement(object);
		return;
	}
	if ((int8_t)object->parameter >= 0)
	{
		face_movement(object);
		return;
	}
	object->x_speed = 0u - object->x_speed;
	face_movement(object);
}

/* Does nothing while it walks. */
void girl_with_food_walking(void)
{
}

/* Shows its next animation. */
void girl_with_food_turn(struct object *object)
{
	object->animation = (object->animation + 1u) | 0x80u;
	object->state++;
}

/* After its wait, walks off. */
void girl_with_food_wait(struct object *object)
{
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
		return;
	object->animation = ((uint32_t)object->parameter << 1) | 0x80u;
	object->state = 4u;
	girl_with_food_walk_off(object);
}

/* Sets up the kind A9 character walking in from the right. */
uint16_t sideshow_bob_start(struct object *object)
{
	uint16_t setup = 0;

	setup = sideshow_bob_setup_ADDRESS;
	vector_object_setup(object, setup);
	object->x_speed = -0x100;
	object->timer = 0x40u;
	object->state++;
	face_movement(object);
	return setup;
}

/* Walks in for 64 frames and stops. */
void sideshow_bob_walk_in(struct object *object)
{
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->x_speed = 0;
		object->state = 5u;
	}
}

/* Once told to (field 3D), drops its food and shows its dropping animation. */
struct object *sideshow_bob_drop_food(struct object *object, struct object *food)
{
	uint32_t slot_found = 0;
	uint16_t ignored16 = 0, ignored16_2 = 0;

	object->x_speed = 0;
	if (object->sideshow_bob.food_dropped == 0u)
		return food;
	leftover_y = sideshow_bob_drop_food_child_ADDRESS;
	vector_spawn_child(object, &ignored16, &food, &ignored16_2, &slot_found);
	object->flags = 0x80u;
	object->animation = 0x82u;
	object->state++;
	return food;
}

/* After the drop, walks off to the left. */
void sideshow_bob_leave(struct object *object)
{
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
	{
		sideshow_bob_walking();
		return;
	}
	object->x_speed = -0x200;
	object->animation = 0x80u;
	object->state++;
	sideshow_bob_walking();
}

/* Does nothing while it walks. */
void sideshow_bob_walking(void)
{
}

/* Stops and shows its waiting animation. */
void sideshow_bob_pause(struct object *object)
{
	object->animation = 0x83u;
	object->state++;
}

/* After its wait, walks on to the left. */
void sideshow_bob_pause_end(struct object *object)
{
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->animation = 0x81u;
		object->x_speed = -0x100;
		object->state = 4u;
	}
}

/* Sets up the item carrier its spawn's state picks, walking in from the right. */
uint16_t item_carrier_start(struct object *object)
{
	uint16_t setup = 0;

	setup = item_carrier_setups[(int8_t)((uint8_t)((uint32_t)object->parameter << 1)) / 2];
	vector_object_setup(object, setup);
	object->item_carrier.food_dropped = 0u;
	object->timer = 0x40u;
	object->x_speed = -0x100;
	object->state++;
	face_movement(object);
	return setup;
}

/* Walks in for 64 frames and stops. */
void item_carrier_walk_in(struct object *object)
{
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->x_speed = 0;
		object->state = 5u;
	}
}

/* Puts down its item and shows its putting-down animation (without a free slot it just walks off). */
struct object *item_carrier_put_down(struct object *object)
{
	uint32_t slot_found = 0;
	uint16_t ignored16 = 0, ignored16_2 = 0;
	struct object *item = OBJECT(0u);

	object->x_speed = 0;
	leftover_y = item_carrier_items[(int8_t)((uint8_t)((uint32_t)object->parameter << 1)) / 2];
	vector_spawn_child(object, &ignored16, &item, &ignored16_2, &slot_found);
	if (slot_found == 0u)
	{
		object->target = 0xFFFFu;
		object->x_speed = -0x180;
		object->state = 4u;
		return item;
	}
	object->target = ADDRESS(item);
	object->flags = 0x80u;
	object->animation = 0x84u;
	object->state++;
	return item;
}

/* When the putting-down animation ends, walks off to the left. */
void item_carrier_leave(struct object *object)
{
	if ((object->animation_flags & 1u) == 0u)
	{
		item_carrier_walking();
		return;
	}
	object->animation = 0x80u;
	object->x_speed = -0x180;
	object->state++;
	item_carrier_walking();
}

/* Does nothing while it walks. */
void item_carrier_walking(void)
{
}

/* Shows its next animation. */
void item_carrier_pause(struct object *object)
{
	object->animation = (object->animation + 1u) | 0x80u;
	object->state++;
}

/* After its wait, walks on to the left. */
void item_carrier_pause_end(struct object *object)
{
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->animation = 0x81u;
		object->x_speed = -0x100;
		object->state = 4u;
	}
}

/* Sets up the item a carrier puts down, with the kind its spawn's state picks. */
uint16_t carried_item_start(struct object *object)
{
	uint16_t kinds = 0, setup = 0;

	setup = carried_item_setup_ADDRESS;
	vector_object_setup(object, setup);
	object->animation = 0x80u;
	kinds = carried_item_kinds_ADDRESS;
	object->kind = carried_item_kinds[(int8_t)(object->parameter)];
	object->flags = 0x80u;
	object->zoom_x = 0x40u;
	object->zoom_y = 0x40u;
	object->state++;
	return kinds;
}

/* Pops up with sound 2401, then shrinks and vanishes like eaten food. */
void carried_item_pop(struct object *object)
{
	uint16_t command = 0;

	object->animation = (object->animation + 1u) | 0x80u;
	object->attributes &= 0xBFu;
	object->flags = 0x80u;
	command = 0x2401u;
	vector_queue_sound(command);
	object->x_speed = 0;
	object->y_speed = -0x80;
	object->z_speed = 0x100;
	object->timer = 0x20u;
	object->state++;
}
