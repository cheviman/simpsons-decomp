/**
 *    Name:        objects/shaking_scenery.c
 *    Description: the scenery that shakes when hit, and what falls off it
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Sets up a small piece falling off the shaking scenery. */
uint16_t shaken_bit_start(struct object *object)
{
	uint16_t setup = 0;
	uint8_t attributes = 0, parameter = 0, state = 0;

	setup = shaken_bit_setup_ADDRESS;
	vector_object_setup(object, setup);
	attributes = object->attributes;
	object->attributes = (attributes & 0xCFu) | 0x10u;
	object->flags = 0x80u;
	object->timer = 0x20u;
	object->x_speed = 0x20;
	object->z_speed = -0x100;
	parameter = object->parameter;
	if (parameter != 0u)
		object->animation = 0x90u;
	state = object->state;
	object->state = state + 1u;
	return setup;
}

/* Falls for 32 frames or until near the floor, then goes away. */
void shaken_bit_fall(struct object *object)
{
	uint8_t timer = 0;
	uint16_t z = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
	{
		z = object->z;
		if (z < 0x10u)
			object->flags = 0u;
		return;
	}
	object->flags = 0u;
}

/* Sets up the object sitting on the shaking scenery. */
uint16_t shaken_object_start(struct object *object)
{
	uint16_t setup = 0;
	uint8_t attributes = 0, state = 0;

	setup = shaken_object_setup_ADDRESS;
	vector_object_setup(object, setup);
	object->flags = 0x80u;
	attributes = object->attributes;
	object->attributes = (attributes & 0xCFu) | 0x10u;
	object->parameter = 0x1Cu;
	state = object->state;
	object->state = state + 1u;
	return setup;
}

/* Waits until the scenery under it shakes, then starts falling. */
uint16_t shaken_object_wait(struct object *object)
{
	struct object *scenery = NULL;
	uint8_t state = 0;
	struct object *parent = NULL;

	parent = OBJECT(object->parent);
	scenery = parent;
	if ((scenery->flags & 0x40u) == 0u)
	{
		object->flags = 0x88u;
		state = object->state;
		object->state = state + 1u;
	}
	return ADDRESS(scenery);
}

/* Falls and bounces off the floor. */
void shaken_object_fall(struct object *object)
{
	uint32_t landed = 0;
	uint16_t ignored16 = 0;
	uint8_t state = 0;

	vector_apply_gravity(object, &ignored16, &landed);
	if (landed)
	{
		object->flags = 0x88u;
		object->x_speed = 0x200;
		object->z_speed = 0x200;
		state = object->state;
		object->state = state + 1u;
	}
}

/* Lands for good: becomes a throwable (list 1 type 01) and lets out a buzzing chaser. */
uint16_t shaken_object_land(struct object *object, uint16_t states)
{
	uint32_t negative = 0, carry = 0;
	uint16_t child_object = 0, floor_cell = 0, ignored16 = 0;
	struct object *chaser = NULL;

	vector_apply_gravity(object, &ignored16, &carry);
	if (carry == 0u)
		return states;
	object->x_speed = 0;
	floor_cell = 0u;
	vector_floor_at_offset(object, &floor_cell, &negative);
	if ((int8_t)(floor_cell >> 8) >= 0)
	{
		object->type = 1;
		object->state = 0u;
		leftover_y = shaken_object_land_child_ADDRESS;
		child_object = shaken_object_land_child_ADDRESS;
		spawn_list_2_child(object, child_object, &chaser, &carry);
		return ADDRESS(chaser);
	}
	object->flags = 0u;
	return states;
}

/* When hit by something 0050 or more over its floor, starts the reaction to a hit from above. */
struct object *shaking_scenery_check_hit_from_above(struct object *object, struct object *hitter)
{
	uint8_t state = 0;
	uint16_t z = 0, floor_z = 0, height_above_floor = 0;
	struct object *hit_by = NULL;

	state = object->state;
	if ((int8_t)state >= 0 && (object->flags & 0x20u) != 0u)
	{
		hit_by = OBJECT(object->hit_by);
		hitter = hit_by;
		z = hitter->z;
		floor_z = object->floor_z;
		height_above_floor = z - floor_z;
		if (height_above_floor >= 0x50u)
		{
			object->flags = 0x80u;
			object->state = 0xFDu;
			object->action = 0u;
			shaking_scenery_idle();
			return hitter;
		}
	}
	shaking_scenery_idle();
	return hitter;
}

/* Does nothing between hits. */
void shaking_scenery_idle(void)
{
}

/* Sets the scenery up by its spawn's state: its kind, food pattern and shake animations, and what sits
   in it. */
uint16_t shaking_scenery_start(struct object *object)
{
	struct object *ignored_object_2 = NULL;
	uint32_t carry = 0;
	uint8_t parameter = 0, start_animation = 0, variant = 0;
	uint16_t ignored16 = 0, ignored16_2 = 0, ignored16_3 = 0, object_16_animation_run = 0, pattern_start = 0, setup = 0;
	uint8_t parameter_2 = 0, masked_parameter = 0, attributes = 0, parameter_3 = 0, state = 0;
	uint16_t pattern = 0, kind = 0, first = 0, third = 0, old_y = 0, new_y = 0;

	setup = shaking_scenery_setup_ADDRESS;
	vector_object_setup(object, setup);
	parameter_2 = object->parameter;
	variant = parameter_2;
	if ((int8_t)parameter_2 < 0)
	{
		masked_parameter = variant & 0x7Fu;
		parameter = masked_parameter;
		if (masked_parameter == 0u)
		{
			attributes = object->attributes;
			object->attributes = (attributes & 0xCFu) | 0x20u;
			object->flags = 0x80u;
			return setup;
		}
		object->parameter = parameter;
		if (parameter != 1u)
		{
			leftover_y = shaking_scenery_child_4_ADDRESS;
			vector_spawn_child(object, &ignored16, &ignored_object_2, &ignored16_3, &carry);
			variant = 2u;
		}
		else
		{
			leftover_y = shaking_scenery_child_1_ADDRESS;
			vector_spawn_child(object, &ignored16, &ignored_object_2, &ignored16_3, &carry);
			leftover_y = shaking_scenery_child_2_ADDRESS;
			vector_spawn_child(object, &ignored16, &ignored_object_2, &ignored16_3, &carry);
			leftover_y = shaking_scenery_child_3_ADDRESS;
			vector_spawn_child(object, &ignored16, &ignored_object_2, &ignored16_3, &carry);
			variant = 0u;
		}
	}
	object->shaking_scenery.food_flags = object_16_flags[(int8_t)variant];
	pattern_start = object_16_kinds_ADDRESS + (int8_t)(((uint32_t)variant << 1) << 1);
	pattern = PATTERN_START(pattern_start)->pattern;
	object->shaking_scenery.pattern = pattern;
	kind = (((uint32_t)PATTERN_START(pattern_start)->kind << 8u) | PATTERN_START(pattern_start)->animation);
	start_animation = (uint8_t)kind;
	object->kind = kind >> 8;
	object->animation = start_animation;
	object->shaking_scenery.kept_animation = start_animation;
	object->shaking_scenery.standing_animation = start_animation;
	parameter_3 = object->parameter;
	object_16_animation_run = object_16_animation_runs_ADDRESS + (int8_t)(((uint32_t)parameter_3 << 1) << 1);
	first = (((uint32_t)OBJECT_16_ANIMATION_RUN(object_16_animation_run)->first << 8u) | OBJECT_16_ANIMATION_RUN(object_16_animation_run)->second);
	object->shaking_scenery.shake_animation_1 = (uint8_t)(first >> 8u);
	object->shaking_scenery.shake_animation_2 = (uint8_t)first;
	third = (((uint32_t)OBJECT_16_ANIMATION_RUN(object_16_animation_run)->third << 8u) | OBJECT_16_ANIMATION_RUN(object_16_animation_run)->fourth);
	object->shaking_scenery.shake_animation_3 = (uint8_t)(third >> 8u);
	object->shaking_scenery.shake_animation_4 = (uint8_t)third;
	object->shaking_scenery.food_left = 5u;
	state = object->state;
	object->state = state + 1u;
	old_y = object->y;
	new_y = old_y - 2u;
	object->y = new_y;
	return scenery_block_floor(object);
}

/* Marks the 3 floor cells under the object as no floor, keeping the cell's old value and place. */
uint16_t scenery_block_floor(struct object *object)
{
	uint8_t column = 0, control = 0, floor_column = 0, no_floor = 0, old_cell = 0;
	uint16_t floor_cell = 0, floor_place = 0, floor_start = 0;
	uint8_t cell_or_column = 0, floor_row_high = 0;
	uint8_t blocked = 0, floor_column_2 = 0, columns_to_block = 0;
	uint16_t floor_row = 0;

	blocked = object->blocked;
	object->blocked = blocked + 1u;
	floor_cell_under(object, &floor_start, &floor_cell);
	old_cell = (uint8_t)(floor_cell >> 8);
	cell_or_column = old_cell;
	control = ram.board_control | 2u;
	ram.board_control = control;
	io_write8(board_control_register, control);
	object->scenery.floor_cell = cell_or_column;
	object->scenery.floor_start = floor_start;
	floor_row_high = floor_start >> 8;
	cell_or_column = (uint8_t)floor_start;
	floor_column = cell_or_column;
	object->scenery.floor_column = floor_column;
	object->scenery.floor_row = ((uint32_t)floor_row_high << 8) | (floor_column & 0xC0u);
	ram.floor_columns_left = 3u;
	floor_column_2 = object->scenery.floor_column;
	column = floor_column_2 - 2u;
	no_floor = 0xFFu;
	do
	{
		floor_row = object->scenery.floor_row;
		column &= 0x3Fu;
		floor_place = floor_row + column;
		mem_write8(floor_place, no_floor);
		column++;
		columns_to_block = ram.floor_columns_left;
		ram.floor_columns_left = columns_to_block - 1u;
	} while (columns_to_block != 1u);
	control = ram.board_control & ~3u;
	ram.board_control = control;
	io_write8(board_control_register, control);
	return floor_place;
}

/* Runs the scenery's shake by its substep. */
uint16_t shaking_scenery_shake_steps(struct object *object)
{
	uint16_t step_handlers = 0;
	uint8_t action_step = 0;

	step_handlers = shaking_scenery_shake_step_handlers_ADDRESS;
	action_step = object->action_step;
	switch ((int8_t)(uint8_t)((uint32_t)action_step << 1))
	{
	case 0:
		shaking_scenery_shake(object);
		return step_handlers;
	case 2:
		shaking_scenery_shake_second(object);
		return step_handlers;
	case 4:
		shaking_scenery_shake_third(object);
		return step_handlers;
	case 6:
		shaking_scenery_shake_fourth(object);
		return step_handlers;
	case 8:
		shaking_scenery_shake_end(object);
		return step_handlers;
	case 10:
		return shaking_scenery_drop_bit(object);
	case 12:
	case 32:
		shaking_scenery_recover(object);
		return step_handlers;
	}
	unreachable();
}

/* Plays sound 4800 and the shake's first animation. */
void shaking_scenery_shake(struct object *object)
{
	uint16_t command = 0;
	uint8_t shake_animation = 0, action_step = 0;

	command = 0x4800u;
	vector_queue_sound(command);
	shake_animation = object->shaking_scenery.shake_animation_1;
	object->animation = shake_animation;
	action_step = object->action_step;
	object->action_step = action_step + 1u;
}

/* After the first animation, the second; at its mark, sound 0C01. */
void shaking_scenery_shake_second(struct object *object)
{
	uint16_t command = 0;
	uint8_t animation_flags = 0, shake_animation = 0, action_step = 0, animation_flags_2 = 0;

	animation_flags = object->animation_flags;
	if (animation_flags & 1u)
	{
		shake_animation = object->shaking_scenery.shake_animation_2;
		object->animation = shake_animation;
		action_step = object->action_step;
		object->action_step = action_step + 1u;
		return;
	}
	animation_flags_2 = object->animation_flags;
	if ((animation_flags_2 & 2u) == 0u)
		return;
	command = 0xC01u;
	vector_queue_sound(command);
}

/* After the second animation, the third. */
void shaking_scenery_shake_third(struct object *object)
{
	uint8_t animation_flags = 0, shake_animation = 0, action_step = 0;

	animation_flags = object->animation_flags;
	if (animation_flags & 1u)
	{
		shake_animation = object->shaking_scenery.shake_animation_3;
		object->animation = shake_animation;
		action_step = object->action_step;
		object->action_step = action_step + 1u;
	}
}

/* After the third animation, the fourth. */
void shaking_scenery_shake_fourth(struct object *object)
{
	uint8_t animation_flags = 0, shake_animation = 0, action_step = 0;

	animation_flags = object->animation_flags;
	if (animation_flags & 1u)
	{
		shake_animation = object->shaking_scenery.shake_animation_4;
		object->animation = shake_animation;
		action_step = object->action_step;
		object->action_step = action_step + 1u;
	}
}

/* After the fourth animation, goes back to standing. */
void shaking_scenery_shake_end(struct object *object)
{
	uint8_t animation_flags = 0, kept_animation = 0;

	animation_flags = object->animation_flags;
	if (animation_flags & 1u)
	{
		object->flags = 0xC0u;
		kept_animation = object->shaking_scenery.kept_animation;
		object->animation = kept_animation;
		object->state = 1u;
	}
}

/* Runs the reaction to a hit from above by field 28. */
uint16_t shaking_scenery_hit_from_above_steps(struct object *object)
{
	uint16_t action_handlers = 0;
	uint8_t action = 0;

	action_handlers = shaking_scenery_hit_from_above_actions_ADDRESS;
	action = object->action;
	switch ((int8_t)(uint8_t)((uint32_t)action << 1))
	{
	case 0:
		return shaking_scenery_drop_bit(object);
	case 2:
	case 22:
		shaking_scenery_recover(object);
		return action_handlers;
	case -10:
		shaking_scenery_shake(object);
		return action_handlers;
	case -8:
		shaking_scenery_shake_second(object);
		return action_handlers;
	case -6:
		shaking_scenery_shake_third(object);
		return action_handlers;
	case -4:
		shaking_scenery_shake_fourth(object);
		return action_handlers;
	case -2:
		shaking_scenery_shake_end(object);
		return action_handlers;
	}
	unreachable();
}

/* Shows its hit animation and drops a small piece. */
uint16_t shaking_scenery_drop_bit(struct object *object)
{
	uint32_t slot_found = 0;
	uint16_t ignored16 = 0, ignored16_2 = 0;
	struct object *dropped_bit = NULL;
	uint8_t standing_animation = 0, action = 0, kind = 0;

	standing_animation = object->shaking_scenery.standing_animation;
	object->animation = standing_animation + 1u;
	object->timer = 0x20u;
	action = object->action;
	object->action = action + 1u;
	kind = object->kind;
	if (kind != 0xFu)
	{
		leftover_y = shaking_scenery_bit_2_ADDRESS;
		vector_spawn_child(object, &ignored16, &dropped_bit, &ignored16_2, &slot_found);
		return ADDRESS(dropped_bit);
	}
	leftover_y = shaking_scenery_bit_1_ADDRESS;
	vector_spawn_child(object, &ignored16, &dropped_bit, &ignored16_2, &slot_found);
	return ADDRESS(dropped_bit);
}

/* Runs the reaction to a hit by field 28. */
uint16_t shaking_scenery_hit_steps(struct object *object)
{
	uint16_t action_handlers = 0;
	uint8_t action = 0;

	action_handlers = shaking_scenery_hit_actions_ADDRESS;
	action = object->action;
	switch ((int8_t)(uint8_t)((uint32_t)action << 1))
	{
	case 0:
		return ADDRESS(shaking_scenery_drop_food(object));
	case -18:
	case 2:
		shaking_scenery_recover(object);
		return action_handlers;
	}
	unreachable();
}

/* Lets out the next food of its pattern (sound 1C00); after the fifth it can take no more. */
struct object *shaking_scenery_drop_food(struct object *object)
{
	uint32_t slot_found = 0;
	uint8_t food_parameter = 0, pattern_byte = 0;
	uint16_t command = 0, food_data = 0, ignored16 = 0;
	struct object *food = NULL;
	uint8_t standing_animation = 0, action = 0, food_left = 0, food_left_2 = 0, food_flags = 0;
	uint16_t pattern = 0, hit_by = 0;

	leftover_y = shaking_scenery_drop_food_child_ADDRESS;
	vector_spawn_child(object, &food_data, &food, &ignored16, &slot_found);
	if (slot_found == 0u)
	{
		command = 0x1C00u;
		vector_queue_sound(command);
		standing_animation = object->shaking_scenery.standing_animation;
		object->animation = standing_animation + 1u;
		object->timer = 0x20u;
		action = object->action;
		object->action = action + 1u;
		leftover_y = food_data;
		return food;
	}
	pattern = object->shaking_scenery.pattern;
	food_data = pattern;
	food_left = object->shaking_scenery.food_left;
	object->shaking_scenery.food_left = food_left - 1u;
	if (food_left == 1u)
		object->vitality = 0u;
	food_left_2 = object->shaking_scenery.food_left;
	pattern_byte = mem_read8(food_data + (food_left_2 & 0xFu));
	ram.food_state = pattern_byte;
	if (ram.player_count <= (pattern_byte >> 1) >> 1)
	{
		food_flags = object->shaking_scenery.food_flags;
		food_parameter = food_flags;
	}
	else
		food_parameter = ram.food_state;
	food->parameter = food_parameter;
	hit_by = object->hit_by;
	food->behaviour = hit_by;
	command = 0x1C00u;
	vector_queue_sound(command);
	standing_animation = object->shaking_scenery.standing_animation;
	object->animation = standing_animation + 1u;
	object->timer = 0x20u;
	action = object->action;
	object->action = action + 1u;
	leftover_y = food_data;
	return food;
}

/* After 32 frames, goes back to standing. */
void shaking_scenery_recover(struct object *object)
{
	uint8_t timer = 0, standing_animation = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		standing_animation = object->shaking_scenery.standing_animation;
		object->animation = standing_animation;
		object->state = 1u;
		object->flags = 0xC0u;
		object->action = 0u;
	}
}
