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
void shaken_bit_start(struct object *object)
{
	vector_object_setup(object, shaken_bit_setup);
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_1;
	object->flags = OBJECT_SHOWN;
	object->timer = 0x20u;
	object->x_speed = 0x20;
	object->z_speed = -0x100;
	if (object->parameter != 0u)
		object->animation = ANIMATION_RESTART | 0x10u;
	object->state++;
}

/* Falls for 32 frames or until near the floor, then goes away. */
void shaken_bit_fall(struct object *object)
{
	if (--object->timer == 0u || object->z < 0x10u)
		object->flags = OBJECT_FREE;
}

/* Sets up the object sitting on the shaking scenery. */
void shaken_object_start(struct object *object)
{
	vector_object_setup(object, shaken_object_setup);
	object->flags = OBJECT_SHOWN;
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_1;
	object->parameter = 0x1Cu;
	object->state++;
}

/* Waits until the scenery under it shakes, then starts falling. */
void shaken_object_wait(struct object *object)
{
	struct object *scenery = NULL;

	scenery = OBJECT(object->parent);
	if ((scenery->flags & OBJECT_HITTABLE) == 0u)
	{
		object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
		object->state++;
	}
}

/* Falls and bounces off the floor. */
void shaken_object_fall(struct object *object)
{
	if (vector_apply_gravity(object))
	{
		object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
		object->x_speed = 0x200;
		object->z_speed = 0x200;
		object->state++;
	}
}

/* Lands for good: becomes a throwable and lets out a buzzing chaser, or simply disappears if the floor
   under it does not allow it. */
void shaken_object_land(struct object *object)
{
	uint8_t floor_cell = 0;
	uint32_t no_floor = 0, landed = 0;
	struct object *chaser = NULL;

	landed = vector_apply_gravity(object);
	if (landed == 0u)
		return;
	object->x_speed = 0;
	vector_floor_at_offset(object, 0u, &floor_cell, &no_floor);
	if ((floor_cell & 0x80u) == 0u)
	{
		object->type = OBJECT_TYPE_THROWABLE;
		object->state = 0u;
		spawn_list_2_child(object, shaken_object_land_child, &chaser, &landed);
		return;
	}
	object->flags = OBJECT_FREE;
}

/* When hit by something 80 pixels or more over its floor, starts the reaction to a hit from above;
   otherwise stays idle. */
void shaking_scenery_check_hit_from_above(struct object *object)
{
	struct object *hitter = NULL;
	uint16_t height_above_floor = 0;

	if ((object->state & 0x80u) == 0u && (object->flags & OBJECT_WAS_HIT) != 0u)
	{
		hitter = OBJECT(object->hit_by);
		height_above_floor = hitter->z - object->floor_z;
		if (height_above_floor >= 0x50u)
		{
			object->flags = OBJECT_SHOWN;
			object->state = SHAKING_SCENERY_HIT_FROM_ABOVE_STEPS;
			object->action = 0u;
			shaking_scenery_idle();
			return;
		}
	}
	shaking_scenery_idle();
}

/* Does nothing between hits. */
void shaking_scenery_idle(void)
{
}

/* Sets the scenery up by its spawn's state: its kind, food pattern and shake animations, and what sits
   in it. */
void shaking_scenery_start(struct object *object)
{
	struct object *ignored_object_2 = NULL;
	uint32_t slot_found = 0;
	uint8_t variant = 0, masked_parameter = 0;
	const struct pattern_start *pattern_start = NULL;
	const struct shaking_scenery_animation_run *shaking_scenery_animation_run = NULL;

	vector_object_setup(object, shaking_scenery_setup);
	variant = object->parameter;
	if ((variant & 0x80u) != 0u)
	{
		masked_parameter = variant & 0x7Fu;
		if (masked_parameter == 0u)
		{
			object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_2;
			object->flags = OBJECT_SHOWN;
			return;
		}
		object->parameter = masked_parameter;
		if (masked_parameter != 1u)
		{
			vector_spawn_child(object, &ignored_object_2, &slot_found, shaking_scenery_child_4);
			variant = 2u;
		}
		else
		{
			vector_spawn_child(object, &ignored_object_2, &slot_found, shaking_scenery_child_1);
			vector_spawn_child(object, &ignored_object_2, &slot_found, shaking_scenery_child_2);
			vector_spawn_child(object, &ignored_object_2, &slot_found, shaking_scenery_child_3);
			variant = 0u;
		}
	}
	object->shaking_scenery.food_flags = shaking_scenery_flags[variant];
	pattern_start = &shaking_scenery_kinds[variant];
	object->shaking_scenery.pattern = pattern_start->pattern;
	object->shaking_scenery.kept_animation = pattern_start->animation;
	object->kind = pattern_start->kind;
	object->animation = object->shaking_scenery.kept_animation;
	object->shaking_scenery.standing_animation = object->shaking_scenery.kept_animation;
	shaking_scenery_animation_run = &shaking_scenery_animation_runs[object->parameter & 0x7Fu];
	object->shaking_scenery.shake_animation_1 = shaking_scenery_animation_run->first;
	object->shaking_scenery.shake_animation_2 = shaking_scenery_animation_run->second;
	object->shaking_scenery.shake_animation_3 = shaking_scenery_animation_run->third;
	object->shaking_scenery.shake_animation_4 = shaking_scenery_animation_run->fourth;
	object->shaking_scenery.food_left = 5u;
	object->state++;
	object->y -= 2;
	scenery_block_floor(object);
}

/* Marks the 3 floor cells under the object as no floor, keeping the cell's old value and place. */
void scenery_block_floor(struct object *object)
{
	uint8_t column = 0, old_cell = 0;
	uint16_t cell_address = 0;
	struct floor_cell *floor_place = NULL;

	object->blocked++;
	floor_cell_under(object, &cell_address, &old_cell);
	object->scenery.floor_cell = old_cell;
	object->scenery.floor_start = cell_address;
	object->scenery.floor_column = cell_address;
	object->scenery.floor_row = cell_address & 0xFFC0u;
	column = object->scenery.floor_column - 2u;
	for (ram.floor_columns_left = 3u; ram.floor_columns_left != 0u; ram.floor_columns_left--)
	{
		column &= 0x3Fu;
		floor_place = FLOOR_CELL(object->scenery.floor_row + column);
		floor_place->value = 0xFFu;
		column++;
	}
}

/* Runs the scenery's shake by its substep. */
void shaking_scenery_shake_steps(struct object *object)
{
	switch (object->action_step & 0x7Fu)
	{
	case SHAKING_SCENERY_SHAKE:
		shaking_scenery_shake(object);
		return;
	case SHAKING_SCENERY_SHAKE_SECOND:
		shaking_scenery_shake_second(object);
		return;
	case SHAKING_SCENERY_SHAKE_THIRD:
		shaking_scenery_shake_third(object);
		return;
	case SHAKING_SCENERY_SHAKE_FOURTH:
		shaking_scenery_shake_fourth(object);
		return;
	case SHAKING_SCENERY_SHAKE_END:
		shaking_scenery_shake_end(object);
		return;
	}
	unreachable();
}

/* Plays its shaking sound and the shake's first animation. */
void shaking_scenery_shake(struct object *object)
{
	vector_queue_sound(SOUND_SHAKE);
	object->animation = object->shaking_scenery.shake_animation_1;
	object->action_step++;
}

/* After the first animation of the shake, plays the second; at that one's mark, plays a sound. */
void shaking_scenery_shake_second(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
	{
		object->animation = object->shaking_scenery.shake_animation_2;
		object->action_step++;
		return;
	}
	if ((object->animation_flags & ANIMATION_MARK) == 0u)
		return;
	vector_queue_sound(SOUND_SCENERY_SHAKES);
}

/* After the second animation, the third. */
void shaking_scenery_shake_third(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
	{
		object->animation = object->shaking_scenery.shake_animation_3;
		object->action_step++;
	}
}

/* After the third animation, the fourth. */
void shaking_scenery_shake_fourth(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
	{
		object->animation = object->shaking_scenery.shake_animation_4;
		object->action_step++;
	}
}

/* After the fourth animation, goes back to standing. */
void shaking_scenery_shake_end(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
	{
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
		object->animation = object->shaking_scenery.kept_animation;
		object->state = SHAKING_SCENERY_IDLE;
	}
}

/* Runs the step of the reaction to a hit from above: the drop, then the recovery. */
void shaking_scenery_hit_from_above_steps(struct object *object)
{
	switch (object->action & 0x7Fu)
	{
	case SHAKING_SCENERY_DROP_BIT:
		shaking_scenery_drop_bit(object);
		return;
	case SHAKING_SCENERY_RECOVER:
		shaking_scenery_recover(object);
		return;
	}
	unreachable();
}

/* Shows its hit animation and drops a small piece. */
void shaking_scenery_drop_bit(struct object *object)
{
	uint32_t slot_found = 0;
	struct object *dropped_bit = NULL;

	object->animation = object->shaking_scenery.standing_animation + 1u;
	object->timer = 0x20u;
	object->action++;
	if (object->kind != KIND_POLICE_CAR_AND_DOORS)
	{
		vector_spawn_child(object, &dropped_bit, &slot_found, shaking_scenery_bit_2);
		return;
	}
	vector_spawn_child(object, &dropped_bit, &slot_found, shaking_scenery_bit_1);
}

/* Runs the step of the reaction to a hit: the drop of food, then the recovery. */
void shaking_scenery_hit_steps(struct object *object)
{
	switch (object->action & 0x7Fu)
	{
	case SHAKING_SCENERY_DROP_FOOD:
		shaking_scenery_drop_food(object);
		return;
	case SHAKING_SCENERY_RECOVER:
		shaking_scenery_recover(object);
		return;
	}
	unreachable();
}

/* Lets out the next food of its pattern with a sound, the food chosen by how many are playing; after the
   fifth it can take no more. */
void shaking_scenery_drop_food(struct object *object)
{
	uint32_t slot_found = 0;
	const uint8_t *food_data = NULL;
	struct object *food = NULL;
	struct object *hit_by = NULL;

	vector_spawn_child(object, &food, &slot_found, shaking_scenery_drop_food_child);
	if (slot_found == 0u)
	{
		vector_queue_sound(SOUND_DROP);
		object->animation = object->shaking_scenery.standing_animation + 1u;
		object->timer = 0x20u;
		object->action++;
		return;
	}
	food_data = LIST_OF(OBSTACLES_DATA, uint8_t, object->shaking_scenery.pattern);
	if (--object->shaking_scenery.food_left == 0u)
		object->vitality = 0u;
	ram.food_state = food_data[object->shaking_scenery.food_left & 0xFu];
	if (ram.player_count <= ram.food_state >> 2)
		food->parameter = object->shaking_scenery.food_flags;
	else
		food->parameter = ram.food_state;
	hit_by = OBJECT(object->hit_by);
	food->food_jump_out.source = ADDRESS(hit_by);
	vector_queue_sound(SOUND_DROP);
	object->animation = object->shaking_scenery.standing_animation + 1u;
	object->timer = 0x20u;
	object->action++;
}

/* After 32 frames, goes back to standing. */
void shaking_scenery_recover(struct object *object)
{
	if (--object->timer == 0u)
	{
		object->animation = object->shaking_scenery.standing_animation;
		object->state = SHAKING_SCENERY_IDLE;
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
		object->action = 0u;
	}
}
