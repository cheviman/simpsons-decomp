/**
 *    Name:        enemies/zombies.c
 *    Description: the zombies of stage 3 and their actions: kinds 91 and 97 (types 10, 14, 23, 5280 18)
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* When a wandering zombie is hit: by its action it starts sinking, then goes when that ends. */
void wandering_zombie_hit(struct object *object)
{
	switch (object->action & 0x7Fu)
	{
	case WANDERING_ZOMBIE_START_SINKING:
		wandering_zombie_start_sinking(object);
		return;
	case WANDERING_ZOMBIE_REMOVE_WHEN_SUNK:
		wandering_zombie_remove_when_sunk(object);
		return;
	}
}

/* Starts the wandering zombie's sinking animation (its base animation in its parameter, plus 2). */
void wandering_zombie_start_sinking(struct object *object)
{
	object->animation = (object->parameter + 2u) | ANIMATION_RESTART;
	object->action++;
}

/* Frees the wandering zombie's slot when its sinking animation ends. */
void wandering_zombie_remove_when_sunk(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
		object->flags = OBJECT_FREE;
}

/* Sets the wandering zombie up, hidden, with its wait, how long it walks, its direction and its
   animation from wandering_zombie_moves by its parameter. */
void wandering_zombie_setup(struct object *object)
{
	const struct timed_move *move = NULL;

	vector_object_setup(object, wandering_zombie_object_setup);
	object->flags = OBJECT_HIDDEN;
	move = &wandering_zombie_moves[object->parameter];
	object->wandering_zombie.wait = move->delay;
	object->timer = move->travel;
	object->parameter = move->animation;
	object->wandering_zombie.direction = move->direction;
	object->animation = object->parameter;
	object->state++;
}

/* Counts the wandering zombie's wait down, then shows it rising, turned to the nearest player. */
void wandering_zombie_wait(struct object *object)
{
	struct object *nearest_player = NULL;

	if (--object->wandering_zombie.wait != 0u)
		return;
	nearest_player = vector_choose_nearest_player(object);
	vector_measure_target(object, nearest_player);
	object->flags = OBJECT_SHOWN;
	object->animation |= ANIMATION_RESTART;
	object->state++;
	vector_face_direction(object);
}

/* When the rising animation ends, sets the wandering zombie walking in its direction
   (wandering_zombie.direction), facing the way it goes. */
void wandering_zombie_set_off(struct object *object)
{
	if ((object->animation_flags & ANIMATION_ENDED) == 0u)
		return;
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	vector_set_walk_speed_by_direction(object, object->wandering_zombie.direction);
	object->animation = (object->parameter + 1u) | ANIMATION_RESTART;
	object->state++;
	face_movement(object);
}

/* Counts the wandering zombie's walk down, then stops it and starts it sinking. */
void wandering_zombie_walk(struct object *object)
{
	if (--object->timer == 0u)
	{
		object->x_speed = 0;
		object->y_speed = 0;
		object->animation = (object->parameter + 2u) | ANIMATION_RESTART;
		object->flags = object->animation;
		object->state++;
	}
}

/* Frees the wandering zombie's slot when its sinking animation ends. */
void wandering_zombie_remove_when_gone(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
		object->flags = OBJECT_FREE;
}

/* Sets a zombie up: with its parameter's bit 7 it comes in at once with the behaviour zombie_behaviour,
   turned to its player; otherwise it stays hidden and takes its parameter, sprite attributes and
   behaviour from zombie_behaviours by its parameter. */
void zombie_setup(struct object *object)
{
	const struct behaviour_choice *choice = NULL;
	struct object *nearest_player = NULL;

	vector_object_setup(object, zombie_object_setup);
	object->zombie.vanishes = 1u;
	if ((object->parameter & 0x80u) != 0u)
	{
		object->behaviour = data_place(zombie_behaviour);
		nearest_player = vector_choose_nearest_player(object);
		vector_measure_target(object, nearest_player);
		object->parameter = 0u;
		object->state = ENEMY_THINK;
		return;
	}
	object->flags = OBJECT_HIDDEN;
	choice = &zombie_behaviours[object->parameter & 0x7Fu];
	object->parameter = choice->state;
	ram.priority_bits = object->attributes & OBJECT_PRIORITY;
	object->attributes = choice->flags | ram.priority_bits;
	object->behaviour = choice->behaviour;
	object->state++;
}

/* The zombie's way in, by its action: rising out of the ground, or walking in as a grabbing zombie,
   until it joins the fight. */
void zombie_come_out(struct object *object)
{
	switch (object->action & 0x7Fu)
	{
	case ZOMBIE_START_COMING_OUT:
		zombie_start_coming_out(object);
		return;
	case ZOMBIE_FINISH_RISING:
		zombie_finish_rising(object);
		return;
	case ZOMBIE_FINISH_CLIMBING:
		zombie_finish_climbing(object);
		return;
	case ZOMBIE_REMOVE_WHEN_SUNK:
		zombie_remove_when_sunk(object);
		return;
	case ZOMBIE_WALK_IN:
		zombie_walk_in(object);
		return;
	}
}

/* Starts the zombie's way in: either walking in from the side's edge as a grabbing zombie, or rising out
   of the ground with its sound. */
void zombie_start_coming_out(struct object *object)
{
	struct object *nearest_player = NULL;
	uint8_t parameter = 0;

	if ((object->parameter & 3u) == 3u)
		object->vitality = 8u;
	nearest_player = vector_choose_nearest_player(object);
	vector_measure_target(object, nearest_player);
	parameter = object->parameter;
	if ((parameter & 0x80u) != 0u)
	{
		object->flags = OBJECT_SHOWN;
		object->kind = KIND_GRABBING_ZOMBIE;
		object->animation = ANIMATION_RESTART | 0x10u;
		object->x_speed = 0x100;
		if (object->x >= 0xE0u)
			object->x_speed = -object->x_speed;
		object->timer = 0x80u;
		object->action = ZOMBIE_WALK_IN;
		return;
	}
	object->parameter = parameter & 0x7Fu;
	object->flags = OBJECT_SHOWN;
	object->animation = ANIMATION_RESTART | 0x12u;
	object->action++;
	vector_queue_sound(SOUND_ZOMBIE_RISES);
}

/* Unused: does nothing. */
void unused_zombie_no_op(void)
{
}

/* When the zombie's rising animation ends, makes it hittable and, for parameter 0-1, plays its
   climbing-out animation; others join the fight at once. */
void zombie_finish_rising(struct object *object)
{
	if ((object->animation_flags & ANIMATION_ENDED) == 0u)
		return;
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	if (object->parameter >= 2u)
	{
		object->retarget_time = 0x10u;
		object->parameter = 0u;
		object->state++;
		return;
	}
	object->animation = ANIMATION_RESTART | 7u;
	object->action++;
}

/* When the climbing-out animation ends, a zombie with parameter 1 joins the fight; one with parameter 0
   sinks back into the ground, out of reach. */
void zombie_finish_climbing(struct object *object)
{
	if ((object->animation_flags & ANIMATION_ENDED) == 0u)
		return;
	if (object->parameter == 0u)
	{
		object->flags = OBJECT_SHOWN;
		object->animation = ANIMATION_RESTART | 0x13u;
		object->action++;
		return;
	}
	object->retarget_time = 0x10u;
	object->parameter = 0u;
	object->state++;
}

/* Frees the zombie's slot when its sinking animation ends. */
void zombie_remove_when_sunk(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
		object->flags = OBJECT_FREE;
}

/* Walks the zombie in for the time of its timer, then turns it back into a zombie rising out of the
   ground, with its sound. */
void zombie_walk_in(struct object *object)
{
	if (--object->timer != 0u)
		return;
	object->x_speed = 0;
	object->kind = KIND_ZOMBIE;
	object->animation = ANIMATION_RESTART | 0x12u;
	object->action = ZOMBIE_FINISH_RISING;
	vector_queue_sound(SOUND_ZOMBIE_RISES);
}

/* Starts the zombie sinking into the ground. */
void zombie_burrow_start(struct object *object)
{
	object->animation = ANIMATION_RESTART | 0x13u;
	object->action_step++;
}

/* When the zombie has sunk, moves it under the ground toward its player: across if it is far, along the
   depth if it is near. */
void zombie_burrow_move(struct object *object)
{
	uint8_t frame_flags = 0;

	frame_flags = object->animation_flags;
	if ((frame_flags & ANIMATION_MARK) != 0u)
		object->flags = OBJECT_SHOWN;
	if ((frame_flags & ANIMATION_ENDED) == 0u)
		return;
	if (object->target_dx < 0x40u)
	{
		object->timer = 0x20u;
		object->y_speed = 0x80;
		if ((object->target_direction & 0x80u) != 0u)
			object->y_speed = -object->y_speed;
		object->action_step++;
		return;
	}
	object->x_speed = 0x180;
	if (object->target_direction >= 0x40u && object->target_direction < 0xC0u)
		object->x_speed = -object->x_speed;
	object->timer = 0x50u;
	object->action_step++;
}

/* When the zombie's move under the ground is over, stops it and brings it up again with its sound,
   facing its player. */
void zombie_burrow_surface(struct object *object)
{
	if (--object->timer != 0u)
		return;
	object->flags = OBJECT_SHOWN;
	object->x_speed = 0;
	object->y_speed = 0;
	object->animation = ANIMATION_RESTART | 0x12u;
	object->action_step++;
	vector_queue_sound(SOUND_ZOMBIE_RISES);
	vector_face_direction(object);
}

/* Makes the zombie hittable on the rising animation's marked frame and ends the action when it ends. */
void zombie_burrow_end(struct object *object)
{
	uint8_t frame_flags = 0;

	frame_flags = object->animation_flags;
	if ((frame_flags & ANIMATION_MARK) != 0u)
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	if (frame_flags & ANIMATION_ENDED)
	{
		object->state = ENEMY_THINK;
		object->timer = 0u;
		return;
	}
}

/* Turns the zombie to its player and starts its crouch before the leap. */
void zombie_leap_start(struct object *object)
{
	face_target(object);
	object->animation = ANIMATION_RESTART | 0x11u;
	object->action_step++;
}

/* On the crouch's marked frame, sends the zombie leaping toward its player with a sound. */
void zombie_leap_take_off(struct object *object)
{
	if ((object->animation_flags & ANIMATION_MARK) == 0u)
		return;
	vector_queue_sound(SOUND_FALL);
	object->x_speed = 0x100;
	object->z_speed = 0x400;
	if (object->target_direction >= 0x40u && object->target_direction < 0xC0u)
		object->x_speed = -object->x_speed;
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_IN_AIR;
	object->animation_flags = ANIMATION_DRAW_NOW;
	object->action_step++;
}

/* Slows the zombie's leap as it rises; once it falls, gives it its attacking hit box. */
void zombie_leap_rise(struct object *object)
{
	if (object->z_speed >= 0)
	{
		object->z_speed -= 0x10u;
		zombie_leap_land(object);
		return;
	}
	vector_set_hit_box(object, zombie_leap_rise_box);
	object->action_step++;
	zombie_leap_fall(object);
}

/* Pulls the zombie down faster as it falls, then checks its landing. */
void zombie_leap_fall(struct object *object)
{
	object->z_speed -= 0x40u;
	zombie_leap_land(object);
}

/* When the leaping zombie lands, gives it back its plain hit box and stops it with the landing sound and
   a wait. */
void zombie_leap_land(struct object *object)
{
	if (vector_check_landing(object) == 0u)
		return;
	vector_set_hit_box(object, zombie_body_box);
	object->x_speed = 0;
	vector_queue_sound(SOUND_THUD);
	object->timer = 0x20u;
	object->action_step++;
}

/* Holds the zombie still after landing, then turns it round. */
void zombie_leap_turn(struct object *object)
{
	object->animation = ANIMATION_RESTART | 0x10u;
	if (--object->timer == 0u)
	{
		object->timer = 0x20u;
		object->action_step++;
		object->attributes ^= OBJECT_FACES_LEFT;
	}
}

/* Holds the zombie still a moment more and ends the action. */
void zombie_leap_end(struct object *object)
{
	object->animation = ANIMATION_RESTART | 0x10u;
	if (--object->timer == 0u)
	{
		object->state = ENEMY_THINK;
		object->timer = 0u;
		return;
	}
}

/* Starts the zombie's swipe, turned to its player. */
void zombie_swipe_start(struct object *object)
{
	object->animation = ANIMATION_RESTART | 0x10u;
	object->action_step++;
	face_target(object);
}

/* On the swipe's marked frame, gives the zombie its attacking hit box. */
void zombie_swipe_hit(struct object *object)
{
	if ((object->animation_flags & ANIMATION_MARK) == 0u)
		return;
	object->action_step++;
	vector_set_hit_box(object, zombie_swipe_hit_box);
}

/* Gives the zombie back its plain hit box and goes on to its step back. */
void zombie_swipe_recover(struct object *object)
{
	vector_set_hit_box(object, zombie_body_box);
	object->action_step++;
	zombie_swipe_step_back(object);
}

/* When the swipe ends, walks the zombie backwards for 32 frames. */
void zombie_swipe_step_back(struct object *object)
{
	if ((object->animation_flags & ANIMATION_ENDED) == 0u)
		return;
	object->animation = ANIMATION_RESTART | 1u;
	object->x_speed = -0x100;
	if ((object->attributes & OBJECT_FACES_LEFT) != 0u)
		object->x_speed = -object->x_speed;
	object->timer = 0x20u;
	object->action_step++;
}

/* Stops the zombie's step back when its time is up and ends the action. */
void zombie_swipe_end(struct object *object)
{
	if (--object->timer != 0u)
		return;
	object->x_speed = 0;
	object->state = ENEMY_THINK;
	object->timer = 0u;
}

/* Unused: when its animation ends, its timer at 1 and back to state 1. */
void unused_zombie_restart_at_animation_end(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
	{
		object->timer = 1u;
		object->state = 1u;
	}
}
