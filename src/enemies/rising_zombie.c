/**
 *    Name:        enemies/rising_zombie.c
 *    Description: the zombie of the list at 5280 (type 18) that rises and drifts toward an object
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Sets the rising zombie up, hidden, with its wait, flags and the step it starts at from
   rising_zombie_appearances, and the object kept in stage_kept_object_2 to drift toward. */
void rising_zombie_setup(struct object *object)
{
	const struct appearance *start = NULL;

	vector_object_setup(object, rising_zombie_object_setup);
	object->flags = OBJECT_HIDDEN;
	object->rising_zombie.drift_target = ram.stage_kept_object_2;
	start = &rising_zombie_appearances[object->parameter];
	object->timer = start->wait;
	object->attributes = start->flags;
	object->state = start->step;
}

/* Counts the zombie's wait down, then shows it rising out of the ground with its sound. */
void rising_zombie_wait(struct object *object)
{
	if (--object->timer != 0u)
		return;
	object->flags = OBJECT_SHOWN;
	object->animation = ANIMATION_RESTART | 0x12u;
	object->state++;
	vector_queue_sound(SOUND_ZOMBIE_RISES);
}

/* When the rising animation ends, plays the climbing-out one. */
void rising_zombie_climb_out(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
	{
		object->animation = ANIMATION_RESTART | 7u;
		object->state++;
	}
}

/* When the climbing-out animation ends, takes the direction toward the object it drifts to
   (drift_target) and waits 64 frames. */
void rising_zombie_aim(struct object *object)
{
	if ((object->animation_flags & ANIMATION_ENDED) == 0u)
		return;
	object->rising_zombie.direction = vector_direction_to(object, OBJECT(object->rising_zombie.drift_target));
	object->timer = 0x40u;
	object->state++;
}

/* Counts the wait down, then plays the zombie's standing animation and goes on for another 128 frames. */
void rising_zombie_stand(struct object *object)
{
	if (--object->timer == 0u)
	{
		object->timer = 0x80u;
		object->animation = ANIMATION_RESTART | 0x14u;
		object->state++;
	}
}

/* When the zombie's animation ends, plays the next one and goes on. */
void rising_zombie_rise_up(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
	{
		object->animation = ANIMATION_RESTART | 0x19u;
		object->state++;
	}
}

/* Counts down, then sets the zombie drifting slowly in its direction for 128 frames. */
void rising_zombie_set_off(struct object *object)
{
	if (--object->timer != 0u)
		return;
	vector_set_speed_by_direction(object, object->rising_zombie.direction, 0xCu);
	object->animation = ANIMATION_RESTART | 0x1Au;
	object->timer = 0x80u;
	object->state++;
}

/* Counts the drift down, then stops its move in depth. */
void rising_zombie_drift(struct object *object)
{
	if (--object->timer == 0u)
	{
		object->y_speed = 0;
		object->state++;
	}
}

/* Counts its timer down, then goes on to the next step. */
void rising_zombie_count_down(struct object *object)
{
	if (--object->timer == 0u)
		object->state++;
}

/* Takes a little off its x speed each frame. */
void rising_zombie_slow_down(struct object *object)
{
	object->x_speed--;
}

/* The second way in: when the rising animation ends, plays the climbing-out one. */
void rising_zombie_climb_out_again(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
	{
		object->animation = ANIMATION_RESTART | 7u;
		object->state++;
	}
}

/* When the climbing-out animation ends, the zombie stands again. */
void rising_zombie_stand_again(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
	{
		object->animation = ANIMATION_RESTART | 0x14u;
		object->state++;
	}
}

/* Counts down, then sets the zombie walking slowly right and goes on to the step that slows it down. */
void rising_zombie_walk_off(struct object *object)
{
	if (--object->timer == 0u)
	{
		object->x_speed = 0x80;
		object->animation = ANIMATION_RESTART | 0x1Au;
		object->state = RISING_ZOMBIE_SLOW_DOWN;
	}
}
