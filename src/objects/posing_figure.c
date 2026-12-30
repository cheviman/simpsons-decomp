/**
 *    Name:        objects/posing_figure.c
 *    Description: the posing figure and the unused Homer object
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Sets a figure up by its spawn's state: its kind, attributes and four poses. */
void random_pose_figure_start(struct object *object)
{
	const struct random_pose_figure *random_pose_figure = NULL;

	vector_object_setup(object, random_pose_figure_setup);
	object->flags = OBJECT_SHOWN;
	random_pose_figure = &random_pose_figures[object->parameter];
	object->kind = random_pose_figure->kind;
	object->attributes = random_pose_figure->attributes;
	object->random_pose_figure.poses = random_pose_figure->poses;
	object->timer = 1u;
	object->state++;
	random_pose_figure_pose(object);
}

/* Strikes one of its four poses at random. */
void random_pose_figure_pose(struct object *object)
{
	const uint8_t *figure_poses = NULL;

	if (--object->timer == 0u)
	{
		figure_poses = LIST_OF(ITEMS_DATA, uint8_t, object->random_pose_figure.poses);
		object->animation = figure_poses[(ram.random_number + object->x) & 3u] | ANIMATION_RESTART;
	}
}

/* Unused: lets go and stays. */
void unused_homer_object_let_go(struct object *object)
{
	object->animation = ANIMATION_RESTART | 1u;
	object->state = OBJECT_BEATEN;
	unused_homer_object_idle();
}

/* Unused: does nothing. */
void unused_homer_object_idle(void)
{
}

/* Unused: sets up the object with Homer's sprites. */
void unused_homer_object_start(struct object *object)
{
	vector_object_setup(object, unused_homer_object_setup);
	object->timer = 1u;
	object->state++;
}

/* Unused: waits until the nearest player is close, then gets ready. */
void unused_homer_object_wait_near(struct object *object)
{
	struct object *target = NULL;
	uint16_t target_distance = 0;

	if (--object->timer == 0u)
	{
		object->timer = 0x10u;
		vector_choose_nearest_player(object);
	}
	target = OBJECT(object->target);
	vector_measure_target(object, target);
	target_distance = object->target_dy + object->target_dx;
	if (target_distance < 0x40u)
	{
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
		object->animation = ANIMATION_RESTART | 0x2Fu;
		object->state++;
	}
}

/* Unused: when a player hits it, holds that player. */
void unused_homer_object_wait_hit(struct object *object)
{
	struct object *hitter = NULL;

	if ((object->flags & OBJECT_WAS_HIT) == 0u)
	{
		if (object->animation_flags & ANIMATION_ENDED)
		{
			object->animation = ANIMATION_RESTART | 0x2Fu;
			object->state++;
		}
		return;
	}
	hitter = OBJECT(object->hit_by);
	if (ADDRESS(hitter) >= ADDRESS(OBJECT_NUMBER(14)))
	{
		if (object->animation_flags & ANIMATION_ENDED)
		{
			object->animation = ANIMATION_RESTART | 0x2Fu;
			object->state++;
		}
		return;
	}
	object->target = ADDRESS(hitter);
	object->animation = ANIMATION_RESTART | 0x38u;
	hitter->player.state_timer = 0x10;
	hitter->player.hold_presses = 6u;
	object->state = UNUSED_HOMER_OBJECT_HOLD;
}

/* Unused: holds the player until it breaks free or is beaten. */
void unused_homer_object_hold(struct object *object)
{
	struct object *held = NULL;

	held = OBJECT(object->target);
	if (held->vitality == 0u || held->player.hold_presses == 0u)
	{
		object->animation = ANIMATION_RESTART | 0x2Fu;
		object->state = UNUSED_HOMER_OBJECT_RELEASE;
	}
}

/* Unused: when its animation ends, stands for 64 frames. */
void unused_homer_object_release(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
	{
		object->animation = ANIMATION_RESTART;
		object->timer = 0x40u;
		object->state++;
	}
}

/* Unused: after its rest, waits for a player again. */
void unused_homer_object_rest(struct object *object)
{
	if (--object->timer == 0u)
		object->state = UNUSED_HOMER_OBJECT_WAIT_NEAR;
}
