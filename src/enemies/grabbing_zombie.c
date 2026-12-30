/**
 *    Name:        enemies/grabbing_zombie.c
 *    Description: stage 3's zombie that takes hold of the players (type 14, action 31)
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Sets the grabbing zombie up with its behaviour grabbing_zombie_behaviour, turned to its player: state
   0 joins the fight at once, the others stay hidden for their way out. */
void grabbing_zombie_setup(struct object *object)
{
	struct object *nearest_player = NULL;

	vector_object_setup(object, grabbing_zombie_object_setup);
	nearest_player = vector_choose_nearest_player(object);
	vector_measure_target(object, nearest_player);
	object->grabbing_zombie.frame_sound = 0x5100u;
	object->grabbing_zombie.vanishes = 1u;
	object->behaviour = data_place(grabbing_zombie_behaviour);
	object->retarget_time = 0x10u;
	if (object->parameter == 0u)
	{
		object->parameter = 0u;
		object->state = ENEMY_THINK;
		return;
	}
	object->flags = OBJECT_HIDDEN;
	object->state++;
}

/* The grabbing zombie's way out of the ground, by its action_step. */
void grabbing_zombie_come_out(struct object *object)
{
	switch (object->action_step & 0x7Fu)
	{
	case GRABBING_ZOMBIE_PLACE:
		grabbing_zombie_place(object);
		return;
	case GRABBING_ZOMBIE_RISE:
		grabbing_zombie_rise(object);
		return;
	case GRABBING_ZOMBIE_JOIN_FIGHT:
		grabbing_zombie_join_fight(object);
		return;
	}
}

/* Shows the zombie's hand coming out at its place from grabbing_zombie_entrances, for its wait. */
void grabbing_zombie_place(struct object *object)
{
	object->flags = OBJECT_SHOWN;
	object->timer = grabbing_zombie_entrances[object->parameter].wait;
	object->x = grabbing_zombie_entrances[object->parameter].x << 4;
	object->animation = ANIMATION_RESTART | 0x10u;
	object->action_step++;
}

/* Counts the wait down, then plays the zombie climbing out, with a sound. */
void grabbing_zombie_rise(struct object *object)
{
	if (--object->timer != 0u)
		return;
	object->animation = ANIMATION_RESTART | 0x11u;
	object->action_step++;
	vector_queue_sound(SOUND_SHAKE);
}

/* When the climbing-out animation ends, makes the zombie hittable and lets it join the fight. */
void grabbing_zombie_join_fight(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
	{
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
		object->parameter = 0u;
		object->state++;
	}
}

/* Starts the grab when its player is free (not hurt, not held): walks at him for 64 frames; otherwise
   ends the action. */
void zombie_grab_start(struct object *object)
{
	struct object *target_player = NULL;

	target_player = OBJECT(object->target);
	if ((target_player->state & 0x80u) != 0u || target_player->player.hold_presses != 0u)
	{
		object->state = ENEMY_THINK;
		object->timer = 0u;
		return;
	}
	face_target(object);
	object->timer = 0x40u;
	vector_set_speed_by_direction(object, vector_direction_to(object, target_player), 0x30u);
	object->action_step++;
	enemy_restart_walk_animation(object);
}

/* Walks the zombie at its player; when it touches him on the ground, takes hold of him (the player's
   holder points to it), puts itself on his place and plays the hold for his character; gives up after
   its time. */
void zombie_grab_reach(struct object *object)
{
	int16_t floor = 0;
	struct object *target_player = NULL;

	target_player = OBJECT(object->target);
	if ((object->flags & OBJECT_WAS_HIT) != 0u && target_player->player.blink_frames == 0u && target_player->player.hold_presses == 0u && ADDRESS(target_player) == object->hit_by)
	{
		if (object->target_dx < 8u)
		{
			if (object->target_dy < 4u)
			{
				floor = target_player->floor_z;
				if (floor == target_player->z && floor == object->floor_z)
				{
					vector_enemy_leave_side(object, target_player);
					target_player->player.holder = ADDRESS(object);
					target_player->player.hold_presses = 0xCu;
					target_player->flags |= OBJECT_WAS_HIT;
					target_player->hit = HIT_GRAB;
					object->x_speed = 0;
					object->y_speed = 0;
					object->x = target_player->x;
					object->y = target_player->y;
					ram.grab_facing = target_player->attributes & OBJECT_FACES_LEFT;
					object->attributes = (object->attributes & ~OBJECT_FACES_LEFT) | ram.grab_facing;
					object->points = (object->points & ~(POINTS_FOR_NO_ONE | POINTS_PLAYER)) | (target_player->shadow_player & (POINTS_FOR_NO_ONE | POINTS_PLAYER));
					object->animation = grabbing_zombie_hold_animations[target_player->shadow_player >> 4] | ANIMATION_RESTART;
					object->action_step++;
					return;
				}
			}
		}
	}
	if ((target_player->state & 0x80u) != 0u)
	{
		object->state = ENEMY_THINK;
		object->timer = 0u;
		return;
	}
	if (--object->timer == 0u)
	{
		object->state = ENEMY_THINK;
		object->timer = 0u;
		return;
	}
	vector_set_speed_by_direction(object, vector_direction_to(object, target_player), 0x30u);
	vector_choose_walk_animation(object);
}

/* Holds the player while he is held; when he breaks free the zombie loses 3 vitality and is thrown off
   into the hit reaction; if the player is beaten, it ends the action. */
void zombie_grab_hold(struct object *object)
{
	struct object *held_player = NULL;

	object->attack = HIT_NONE;
	held_player = OBJECT(object->target);
	if (held_player->player.hold_presses == 0u)
	{
		object->vitality -= 3u;
		if ((object->vitality & 0x80u) != 0u)
			object->vitality = 0u;
		object->attack = HIT_NONE;
		object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
		object->state = 4u;
		object->action = (ram.random_number & 1u) + 2u;
		object->action_step = 0u;
		return;
	}
	if (held_player->vitality == 0u)
	{
		object->attack = HIT_NONE;
		object->state = ENEMY_THINK;
		object->timer = 0u;
		return;
	}
	if (object->zombie_grab.squeeze_step == 2u)
	{
		object->zombie_grab.squeeze_step++;
		object->action_step = ZOMBIE_GRAB_HOLD_LOOP;
	}
}

/* Plays the hold again when it ends, then goes on holding. */
void zombie_grab_hold_loop(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
	{
		object->zombie_grab.squeeze_step = 1u;
		object->action_step--;
	}
	zombie_grab_hold(object);
}
