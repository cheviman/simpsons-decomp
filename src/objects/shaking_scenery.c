/**
 *    Name:        objects/shaking_scenery.c
 *    Description: the scenery that shakes when hit, and what falls off it
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Sets up a small piece falling off the shaking scenery. */
uint16_t shaken_bit_start(struct object *object)
{
	vector_object_setup(object, shaken_bit_setup_ADDRESS);
	object->attributes = (object->attributes & 0xCFu) | 0x10u;
	object->flags = 0x80u;
	object->timer = 0x20u;
	object->x_speed = 0x20;
	object->z_speed = -0x100;
	if (object->parameter != 0u)
		object->animation = 0x90u;
	object->state++;
	return shaken_bit_setup_ADDRESS;
}

/* Falls for 32 frames or until near the floor, then goes away. */
void shaken_bit_fall(struct object *object)
{
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u || object->z < 0x10u)
		object->flags = 0u;
}

/* Sets up the object sitting on the shaking scenery. */
uint16_t shaken_object_start(struct object *object)
{
	vector_object_setup(object, shaken_object_setup_ADDRESS);
	object->flags = 0x80u;
	object->attributes = (object->attributes & 0xCFu) | 0x10u;
	object->parameter = 0x1Cu;
	object->state++;
	return shaken_object_setup_ADDRESS;
}

/* Waits until the scenery under it shakes, then starts falling. */
uint16_t shaken_object_wait(struct object *object)
{
	struct object *scenery = NULL;

	scenery = OBJECT(object->parent);
	if ((scenery->flags & 0x40u) == 0u)
	{
		object->flags = 0x88u;
		object->state++;
	}
	return ADDRESS(scenery);
}

/* Falls and bounces off the floor. */
void shaken_object_fall(struct object *object)
{
	uint32_t landed = 0;

	landed = vector_apply_gravity(object);
	if (landed)
	{
		object->flags = 0x88u;
		object->x_speed = 0x200;
		object->z_speed = 0x200;
		object->state++;
	}
}

/* Lands for good: becomes a throwable (list 1 type 01) and lets out a buzzing chaser. */
uint16_t shaken_object_land(struct object *object, uint16_t states)
{
	uint32_t no_floor = 0, landed = 0;
	uint16_t floor_cell = 0;
	struct object *chaser = OBJECT(0u);

	landed = vector_apply_gravity(object);
	if (landed == 0u)
		return states;
	object->x_speed = 0;
	floor_cell = 0u;
	vector_floor_at_offset(object, &floor_cell, &no_floor);
	if ((int8_t)(floor_cell >> 8) >= 0)
	{
		object->type = 1;
		object->state = 0u;
		leftover_y = shaken_object_land_child_ADDRESS;
		spawn_list_2_child(object, shaken_object_land_child_ADDRESS, &chaser, &landed);
		return ADDRESS(chaser);
	}
	object->flags = 0u;
	return states;
}

/* When hit by something 0050 or more over its floor, starts the reaction to a hit from above. */
struct object *shaking_scenery_check_hit_from_above(struct object *object, struct object *hitter)
{
	uint16_t z = 0, height_above_floor = 0;

	if ((int8_t)object->state >= 0 && (object->flags & 0x20u) != 0u)
	{
		hitter = OBJECT(object->hit_by);
		z = hitter->z;
		height_above_floor = z - object->floor_z;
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
	uint32_t slot_found = 0;
	uint8_t start_animation = 0, variant = 0;
	uint16_t ignored16 = 0, ignored16_2 = 0, ignored16_3 = 0, object_16_animation_run = 0, pattern_start = 0;
	uint8_t masked_parameter = 0;
	uint16_t pattern = 0, kind = 0, first = 0, third = 0, old_y = 0, new_y = 0;

	vector_object_setup(object, shaking_scenery_setup_ADDRESS);
	variant = object->parameter;
	if ((int8_t)variant < 0)
	{
		masked_parameter = variant & 0x7Fu;
		if (masked_parameter == 0u)
		{
			object->attributes = (object->attributes & 0xCFu) | 0x20u;
			object->flags = 0x80u;
			return shaking_scenery_setup_ADDRESS;
		}
		object->parameter = masked_parameter;
		if (masked_parameter != 1u)
		{
			leftover_y = shaking_scenery_child_4_ADDRESS;
			vector_spawn_child(object, &ignored16, &ignored_object_2, &ignored16_3, &slot_found);
			variant = 2u;
		}
		else
		{
			leftover_y = shaking_scenery_child_1_ADDRESS;
			vector_spawn_child(object, &ignored16, &ignored_object_2, &ignored16_3, &slot_found);
			leftover_y = shaking_scenery_child_2_ADDRESS;
			vector_spawn_child(object, &ignored16, &ignored_object_2, &ignored16_3, &slot_found);
			leftover_y = shaking_scenery_child_3_ADDRESS;
			vector_spawn_child(object, &ignored16, &ignored_object_2, &ignored16_3, &slot_found);
			variant = 0u;
		}
	}
	object->shaking_scenery.food_flags = object_16_flags[(int8_t)variant];
	pattern_start = object_16_kinds_ADDRESS + (int8_t)(variant << 2);
	pattern = PATTERN_START(pattern_start)->pattern;
	object->shaking_scenery.pattern = pattern;
	kind = ((PATTERN_START(pattern_start)->kind << 8) | PATTERN_START(pattern_start)->animation);
	start_animation = (uint8_t)kind;
	object->kind = kind >> 8;
	object->animation = start_animation;
	object->shaking_scenery.kept_animation = start_animation;
	object->shaking_scenery.standing_animation = start_animation;
	object_16_animation_run = object_16_animation_runs_ADDRESS + (int8_t)(object->parameter << 2);
	first = ((OBJECT_16_ANIMATION_RUN(object_16_animation_run)->first << 8) | OBJECT_16_ANIMATION_RUN(object_16_animation_run)->second);
	object->shaking_scenery.shake_animation_1 = (uint8_t)(first >> 8);
	object->shaking_scenery.shake_animation_2 = (uint8_t)first;
	third = ((OBJECT_16_ANIMATION_RUN(object_16_animation_run)->third << 8) | OBJECT_16_ANIMATION_RUN(object_16_animation_run)->fourth);
	object->shaking_scenery.shake_animation_3 = (uint8_t)(third >> 8);
	object->shaking_scenery.shake_animation_4 = (uint8_t)third;
	object->shaking_scenery.food_left = 5u;
	object->state++;
	old_y = object->y;
	new_y = old_y - 2u;
	object->y = new_y;
	return scenery_block_floor(object);
}

/* Marks the 3 floor cells under the object as no floor, keeping the cell's old value and place. */
uint16_t scenery_block_floor(struct object *object)
{
	uint8_t column = 0, control = 0, old_cell = 0;
	uint16_t cell_address = 0, floor_cell = 0;
	struct floor_cell *floor_place = NULL;
	uint8_t cell_or_column = 0, floor_row_high = 0;
	uint8_t columns_to_block = 0;

	object->blocked++;
	floor_cell_under(object, &cell_address, &floor_cell);
	old_cell = (uint8_t)(floor_cell >> 8);
	control = ram.board_control | 2u;
	ram.board_control = control;
	io_write8(board_control_register, control);
	object->scenery.floor_cell = old_cell;
	object->scenery.floor_start = cell_address;
	floor_row_high = cell_address >> 8;
	cell_or_column = (uint8_t)cell_address;
	object->scenery.floor_column = cell_or_column;
	object->scenery.floor_row = (floor_row_high << 8) | (cell_or_column & 0xC0u);
	ram.floor_columns_left = 3u;
	column = object->scenery.floor_column - 2u;
	do
	{
		column &= 0x3Fu;
		floor_place = FLOOR_CELL(object->scenery.floor_row + column);
		floor_place->value = 0xFFu;
		column++;
		columns_to_block = ram.floor_columns_left;
		ram.floor_columns_left = columns_to_block - 1u;
	} while (columns_to_block != 1u);
	control = ram.board_control & ~3u;
	ram.board_control = control;
	io_write8(board_control_register, control);
	return ADDRESS(floor_place);
}

/* Runs the scenery's shake by its substep. */
uint16_t shaking_scenery_shake_steps(struct object *object)
{
	switch (object->action_step & 0x7Fu)
	{
	case 0:
		shaking_scenery_shake(object);
		return shaking_scenery_shake_step_handlers_ADDRESS;
	case 1:
		shaking_scenery_shake_second(object);
		return shaking_scenery_shake_step_handlers_ADDRESS;
	case 2:
		shaking_scenery_shake_third(object);
		return shaking_scenery_shake_step_handlers_ADDRESS;
	case 3:
		shaking_scenery_shake_fourth(object);
		return shaking_scenery_shake_step_handlers_ADDRESS;
	case 4:
		shaking_scenery_shake_end(object);
		return shaking_scenery_shake_step_handlers_ADDRESS;
	}
	unreachable();
}

/* Plays sound 4800 and the shake's first animation. */
void shaking_scenery_shake(struct object *object)
{
	vector_queue_sound(0x4800u);
	object->animation = object->shaking_scenery.shake_animation_1;
	object->action_step++;
}

/* After the first animation, the second; at its mark, sound 0C01. */
void shaking_scenery_shake_second(struct object *object)
{
	if (object->animation_flags & 1u)
	{
		object->animation = object->shaking_scenery.shake_animation_2;
		object->action_step++;
		return;
	}
	if ((object->animation_flags & 2u) == 0u)
		return;
	vector_queue_sound(0xC01u);
}

/* After the second animation, the third. */
void shaking_scenery_shake_third(struct object *object)
{
	if (object->animation_flags & 1u)
	{
		object->animation = object->shaking_scenery.shake_animation_3;
		object->action_step++;
	}
}

/* After the third animation, the fourth. */
void shaking_scenery_shake_fourth(struct object *object)
{
	if (object->animation_flags & 1u)
	{
		object->animation = object->shaking_scenery.shake_animation_4;
		object->action_step++;
	}
}

/* After the fourth animation, goes back to standing. */
void shaking_scenery_shake_end(struct object *object)
{
	if (object->animation_flags & 1u)
	{
		object->flags = 0xC0u;
		object->animation = object->shaking_scenery.kept_animation;
		object->state = 1u;
	}
}

/* Runs the reaction to a hit from above by field 28. */
uint16_t shaking_scenery_hit_from_above_steps(struct object *object)
{
	switch (object->action & 0x7Fu)
	{
	case 0:
		return ADDRESS(shaking_scenery_drop_bit(object));
	case 1:
		shaking_scenery_recover(object);
		return shaking_scenery_hit_from_above_actions_ADDRESS;
	}
	unreachable();
}

/* Shows its hit animation and drops a small piece. */
struct object *shaking_scenery_drop_bit(struct object *object)
{
	uint32_t slot_found = 0;
	uint16_t ignored16 = 0, ignored16_2 = 0;
	struct object *dropped_bit = OBJECT(0u);

	object->animation = object->shaking_scenery.standing_animation + 1u;
	object->timer = 0x20u;
	object->action++;
	if (object->kind != 0xFu)
	{
		leftover_y = shaking_scenery_bit_2_ADDRESS;
		vector_spawn_child(object, &ignored16, &dropped_bit, &ignored16_2, &slot_found);
		return dropped_bit;
	}
	leftover_y = shaking_scenery_bit_1_ADDRESS;
	vector_spawn_child(object, &ignored16, &dropped_bit, &ignored16_2, &slot_found);
	return dropped_bit;
}

/* Runs the reaction to a hit by field 28. */
uint16_t shaking_scenery_hit_steps(struct object *object)
{
	switch (object->action & 0x7Fu)
	{
	case 0:
		return ADDRESS(shaking_scenery_drop_food(object));
	case 1:
		shaking_scenery_recover(object);
		return shaking_scenery_hit_actions_ADDRESS;
	}
	unreachable();
}

/* Lets out the next food of its pattern (sound 1C00); after the fifth it can take no more. */
struct object *shaking_scenery_drop_food(struct object *object)
{
	uint32_t slot_found = 0;
	uint8_t food_parameter = 0, pattern_byte = 0;
	uint16_t food_data = 0, ignored16 = 0;
	struct object *food = OBJECT(0u);
	uint8_t food_left = 0;
	struct object *hit_by = NULL;

	leftover_y = shaking_scenery_drop_food_child_ADDRESS;
	vector_spawn_child(object, &food_data, &food, &ignored16, &slot_found);
	if (slot_found == 0u)
	{
		vector_queue_sound(0x1C00u);
		object->animation = object->shaking_scenery.standing_animation + 1u;
		object->timer = 0x20u;
		object->action++;
		leftover_y = food_data;
		return food;
	}
	food_data = object->shaking_scenery.pattern;
	food_left = object->shaking_scenery.food_left;
	object->shaking_scenery.food_left = food_left - 1u;
	if (food_left == 1u)
		object->vitality = 0u;
	pattern_byte = FOOD_PATTERN(food_data + (object->shaking_scenery.food_left & 0xFu));
	ram.food_state = pattern_byte;
	if (ram.player_count <= pattern_byte >> 2)
		food_parameter = object->shaking_scenery.food_flags;
	else
		food_parameter = ram.food_state;
	food->parameter = food_parameter;
	hit_by = OBJECT(object->hit_by);
	food->food_jump_out.source = ADDRESS(hit_by);
	vector_queue_sound(0x1C00u);
	object->animation = object->shaking_scenery.standing_animation + 1u;
	object->timer = 0x20u;
	object->action++;
	leftover_y = food_data;
	return food;
}

/* After 32 frames, goes back to standing. */
void shaking_scenery_recover(struct object *object)
{
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->animation = object->shaking_scenery.standing_animation;
		object->state = 1u;
		object->flags = 0xC0u;
		object->action = 0u;
	}
}
