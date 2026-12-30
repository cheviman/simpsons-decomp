/**
 *    Name:        enemies/ghost_on_rope.c
 *    Description: stage 3's kind 9A object that hangs above and drops on the players
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* The hit on the ghost on a rope, by its action_step: it shakes, then falls. */
void ghost_on_rope_hurt(struct object *object)
{
	switch (object->action_step & 0x7Fu)
	{
	case GHOST_ON_ROPE_HURT_START:
		ghost_on_rope_hurt_start(object);
		return;
	case GHOST_ON_ROPE_HURT_FLASH:
		ghost_on_rope_hurt_flash(object);
		return;
	}
	unreachable();
}

/* Stops the hit object with the hit sound and a short wait. */
void ghost_on_rope_hurt_start(struct object *object)
{
	object->z_speed = 0;
	object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
	object->timer = 8u;
	object->action_step++;
	vector_queue_sound(SOUND_HIT);
}

/* Flashes the hit object for 8 frames, then lets it fall (step FE). */
void ghost_on_rope_hurt_flash(struct object *object)
{
	if (--object->timer != 0u)
	{
		object->attributes ^= OBJECT_OWN_COLOUR;
		object->animation_flags = ANIMATION_DRAW_NOW;
		return;
	}
	object->state = OBJECT_BEATEN;
	object->timer = 1u;
	object->attributes &= ~OBJECT_OWN_COLOUR;
	object->animation_flags = ANIMATION_DRAW_NOW;
}

/* Pulls the beaten object down; when it lands, with a thud, it is knocked out like a beaten enemy (stars
   and the knocked-down animation), left one vitality point. */
void ghost_on_rope_fall(struct object *object)
{
	struct object *nearest_player = NULL;

	if (vector_apply_gravity(object) == 0u)
		return;
	object->entrance_pending = 0u;
	object->x_speed = 0;
	object->z_speed = 0;
	object->shadow_player = 0u;
	object->enemy_class = ENEMY_CLASS_NONE;
	nearest_player = vector_choose_nearest_player(object);
	vector_queue_sound(SOUND_BURST);
	vector_measure_target(object, nearest_player);
	spawn_fireman_goon_effect(object);
	vector_enemy_hurt_become_goon(object);
	object->vitality = 1u;
}

/* Sets the ghost on a rope up out of the enemy count, with its x offset and its mode from
   ghost_on_rope_drop_starts, keeping its place along the stage in stage_x. */
void ghost_on_rope_setup(struct object *object)
{
	const struct drop_start *start = NULL;

	vector_object_setup(object, ghost_on_rope_object_setup);
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_IN_AIR;
	object->box_depth = 0x10u;
	object->shadow_player = 1u;
	object->floor_z = 0;
	object->entrance_pending = 1u;
	object->enemy_class--;
	start = &ghost_on_rope_drop_starts[object->parameter];
	object->ghost_on_rope.drop_x_offset = start->x_offset;
	object->ghost_on_rope.drop_unused = start->unused;
	object->parameter = start->mode;
	object->ghost_on_rope.stage_x = object->x + ram.camera_x;
	object->state++;
}

/* In mode 0 starts watching for players; in mode 1 lets it fall (step FE) once it comes onto the
   screen's left part. */
void ghost_on_rope_wait_mode(struct object *object)
{
	if (object->parameter == 0u)
	{
		object->state++;
		return;
	}
	if (object->x < 0x100u)
		object->state = OBJECT_BEATEN;
}

/* Every 4 frames looks for the nearest player; within 64 pixels across and in depth, drops toward him
   from its place, with a sound. */
void ghost_on_rope_watch(struct object *object)
{
	struct object *nearest_player = NULL;

	if ((ram.frame_count & 3u) != 0u)
		return;
	nearest_player = vector_choose_nearest_player(object);
	vector_measure_target(object, nearest_player);
	if (object->target_dx >= 0x40u || object->target_dy >= 0x40u)
		return;
	object->animation_flags = ANIMATION_DRAW_NOW;
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_IN_AIR;
	object->x = object->ghost_on_rope.stage_x - ram.camera_x + object->ghost_on_rope.drop_x_offset;
	object->ghost_on_rope.drop_x_offset = -object->ghost_on_rope.drop_x_offset;
	object->z_speed = -0x200;
	vector_queue_sound(SOUND_GHOST_DROPS);
	object->state++;
	vector_face_direction(object);
}

/* When it has dropped near the ground, stops it there for a random 8 to 39 frames with its attacking hit
   box, facing the player. */
void ghost_on_rope_drop(struct object *object)
{
	struct object *nearest_player = NULL;

	if (object->z >= 0x10u)
		return;
	object->timer = (ram.random_number & 0x1Fu) + 8u;
	object->z_speed = 0;
	object->animation = ANIMATION_RESTART;
	vector_set_hit_box(object, ghost_on_rope_drop_box);
	object->state++;
	nearest_player = vector_choose_nearest_player(object);
	vector_measure_target(object, nearest_player);
	vector_face_direction(object);
}

/* Counts its time down at the bottom, then sends it climbing back up with its plain hit box. */
void ghost_on_rope_hang(struct object *object)
{
	if (--object->timer != 0u)
		return;
	vector_set_hit_box(object, ghost_on_rope_body_box);
	object->animation = ANIMATION_RESTART | 1u;
	object->x_speed = 0;
	object->z_speed = 0x200;
	object->state++;
}

/* Stops it at the top and makes it watch for players again. */
void ghost_on_rope_climb(struct object *object)
{
	if (object->z >= 0x80u)
	{
		object->z_speed = 0;
		object->state = GHOST_ON_ROPE_WATCH;
	}
}
