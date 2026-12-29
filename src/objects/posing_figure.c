/**
 *    Name:        objects/posing_figure.c
 *    Description: the posing figure and the unused Homer object
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Sets a figure up by its spawn's state: its kind, attributes and four poses. */
uint16_t random_pose_figure_start(struct object *object)
{
	uint16_t random_pose_figure = 0, setup = 0;
	uint8_t parameter = 0, state = 0;
	uint16_t kind = 0, poses = 0;

	setup = random_pose_figure_setup_ADDRESS;
	vector_object_setup(object, setup);
	object->flags = 0x80u;
	parameter = object->parameter;
	random_pose_figure = random_pose_figures_ADDRESS + (int8_t)(((uint32_t)parameter << 1) << 1);
	kind = (((uint32_t)RANDOM_POSE_FIGURE(random_pose_figure)->kind << 8u) | RANDOM_POSE_FIGURE(random_pose_figure)->attributes);
	object->kind = kind >> 8;
	object->attributes = kind;
	poses = RANDOM_POSE_FIGURE(random_pose_figure)->poses;
	object->behaviour = poses;
	object->timer = 1u;
	state = object->state;
	object->state = state + 1u;
	return random_pose_figure_pose(object, random_pose_figure);
}

/* Strikes one of its four poses at random. */
uint16_t random_pose_figure_pose(struct object *object, uint16_t figure_poses)
{
	uint8_t timer = 0, x_low = 0;
	uint16_t behaviour = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		behaviour = object->behaviour;
		figure_poses = behaviour;
		x_low = (uint8_t)object->x;
		object->animation = FIGURE_POSE(figure_poses + ((ram.random_number + x_low) & 3u)) | 0x80u;
	}
	return figure_poses;
}

/* Unused: lets go and stays. */
void unused_homer_object_let_go(struct object *object)
{
	object->animation = 0x81u;
	object->state = 0xFEu;
	unused_homer_object_idle();
}

/* Unused: does nothing. */
void unused_homer_object_idle(void)
{
}

/* Unused: sets up the object with Homer's sprites. */
uint16_t unused_homer_object_start(struct object *object)
{
	uint16_t setup = 0;
	uint8_t state = 0;

	setup = unused_homer_object_setup_ADDRESS;
	vector_object_setup(object, setup);
	object->timer = 1u;
	state = object->state;
	object->state = state + 1u;
	return setup;
}

/* Unused: waits until the nearest player is close, then gets ready. */
uint16_t unused_homer_object_wait_near(struct object *object)
{
	struct object *target = NULL;
	uint8_t timer = 0, state = 0;
	uint16_t target_dy = 0, target_dx = 0, target_distance = 0;
	struct object *target_2 = NULL;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->timer = 0x10u;
		vector_choose_nearest_player(object);
	}
	target_2 = OBJECT(object->target);
	target = target_2;
	vector_measure_target(object, target);
	target_dy = object->target_dy;
	target_dx = object->target_dx;
	target_distance = target_dy + target_dx;
	if (target_distance < 0x40u)
	{
		object->flags = 0xC0u;
		object->animation = 0xAFu;
		state = object->state;
		object->state = state + 1u;
	}
	return ADDRESS(target);
}

/* Unused: when a player hits it, holds that player. */
struct object *unused_homer_object_wait_hit(struct object *object, struct object *hitter)
{
	uint8_t animation_flags = 0, state = 0;
	struct object *hit_by = NULL;

	if ((object->flags & 0x20u) == 0u)
	{
		animation_flags = object->animation_flags;
		if (animation_flags & 1u)
		{
			object->animation = 0xAFu;
			state = object->state;
			object->state = state + 1u;
		}
		return hitter;
	}
	hit_by = OBJECT(object->hit_by);
	hitter = hit_by;
	if (ADDRESS(hitter) >= ADDRESS(OBJECT_NUMBER(14)))
	{
		animation_flags = object->animation_flags;
		if (animation_flags & 1u)
		{
			object->animation = 0xAFu;
			state = object->state;
			object->state = state + 1u;
		}
		return hitter;
	}
	object->target = ADDRESS(hitter);
	object->animation = 0xB8u;
	hitter->player.state_timer = 0x10u;
	hitter->player.hold_presses = 6u;
	object->state = 5u;
	return hitter;
}

/* Unused: holds the player until it breaks free or is beaten. */
struct object *unused_homer_object_hold(struct object *object)
{
	struct object *held = NULL;
	uint8_t vitality = 0, hold_presses = 0;
	struct object *target = NULL;

	target = OBJECT(object->target);
	held = target;
	vitality = held->vitality;
	if (vitality != 0u)
	{
		hold_presses = held->player.hold_presses;
		if (hold_presses == 0u)
		{
			object->animation = 0xAFu;
			object->state = 3u;
		}
		return held;
	}
	object->animation = 0xAFu;
	object->state = 3u;
	return held;
}

/* Unused: when its animation ends, stands for 64 frames. */
void unused_homer_object_release(struct object *object)
{
	uint8_t animation_flags = 0, state = 0;

	animation_flags = object->animation_flags;
	if (animation_flags & 1u)
	{
		object->animation = 0x80u;
		object->timer = 0x40u;
		state = object->state;
		object->state = state + 1u;
	}
}

/* Unused: after its rest, waits for a player again. */
void unused_homer_object_rest(struct object *object)
{
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
		object->state = 1u;
}
