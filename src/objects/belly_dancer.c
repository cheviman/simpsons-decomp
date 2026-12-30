/**
 *    Name:        objects/belly_dancer.c
 *    Description: the kind 8E figures (types 24, 5280 20) and the shot type 24 throws (4D40 type 11)
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* The shot that has hit stops, bursts and goes, by its action step. */
void spark_shot_burst(struct object *object)
{
	switch (object->action_step & 0x7Fu)
	{
	case SPARK_SHOT_BURST_START:
		spark_shot_burst_start(object);
		return;
	case SPARK_SHOT_REMOVE:
		spark_shot_remove(object);
		return;
	}
	unreachable();
}

/* Stops the shot and plays its burst. */
void spark_shot_burst_start(struct object *object)
{
	object->x_speed = 0;
	object->animation = ANIMATION_RESTART;
	object->action_step++;
}

/* Frees the shot's slot when its burst ends. */
void spark_shot_remove(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
		object->flags = OBJECT_FREE;
}

/* Sets the shot up flying left fast, able to hurt. */
void spark_shot_setup(struct object *object)
{
	vector_object_setup(object, spark_shot_object_setup);
	object->attack = HIT_BLOW;
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_IN_AIR;
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_1;
	object->x_speed = -0x300;
	object->state++;
	spark_shot_fly();
}

/* The shot's flight: nothing to do, it moves by its speed. */
void spark_shot_fly(void)
{
}

/* Sends the thrower into its hit step (FF) when it is hit. */
void belly_dancer_thrower_check_hit(struct object *object)
{
	if ((object->state & 0x80u) == 0u && (object->flags & OBJECT_WAS_HIT) != 0u)
		object->state = BELLY_DANCER_THROWER_HURT;
}

/* The belly dancer who throws shots, when hit, runs off. */
void belly_dancer_thrower_hurt(struct object *object)
{
	switch (object->action_step & 0x7Fu)
	{
	case BELLY_DANCER_THROWER_RUN_OFF:
		belly_dancer_thrower_run_off(object);
		return;
	case BELLY_DANCER_THROWER_RUNNING:
		belly_dancer_thrower_running();
		return;
	}
}

/* Sends the hit thrower running off to the right. */
void belly_dancer_thrower_run_off(struct object *object)
{
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_1;
	object->x_speed = 0x100;
	object->animation = ANIMATION_RESTART | 2u;
	object->action_step++;
	face_movement(object);
}

/* The thrower running off: nothing to do until it leaves the screen. */
void belly_dancer_thrower_running(void)
{
}

/* Unused: runs the belly dancer thrower by its action step: staggering, then recovering. */
void unused_belly_dancer_thrower_run_step(struct object *object)
{
	switch (object->action_step & 0x7Fu)
	{
	case BELLY_DANCER_THROWER_STAGGER:
		belly_dancer_thrower_stagger(object);
		return;
	case BELLY_DANCER_THROWER_RECOVER:
		belly_dancer_thrower_recover(object);
		return;
	}
}

/* Plays the thrower's staggering animation and goes to the next step. */
void belly_dancer_thrower_stagger(struct object *object)
{
	object->animation = ANIMATION_RESTART | 4u;
	object->action_step++;
}

/* When that animation ends, makes the thrower hittable and starts it throwing again. */
void belly_dancer_thrower_recover(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
	{
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
		object->state = 2u;
	}
}

/* Sets the thrower up facing left. */
void belly_dancer_thrower_setup(struct object *object)
{
	vector_object_setup(object, belly_dancer_thrower_object_setup);
	object->attributes |= OBJECT_FACES_LEFT;
	object->state++;
}

/* Waits for the scroll to bring the thrower on the screen. */
void belly_dancer_thrower_wait(struct object *object)
{
	if (object->x < 0x150u)
		object->state++;
}

/* Starts the thrower's throw. */
void belly_dancer_thrower_wind_up(struct object *object)
{
	object->animation = ANIMATION_RESTART | 3u;
	object->state++;
}

/* On the throw's marked frame, puts in the shot. */
void belly_dancer_thrower_throw(struct object *object)
{
	uint32_t child_placed = 0;
	struct object *ignored16 = NULL;

	if ((object->animation_flags & ANIMATION_MARK) == 0u)
		return;
	spawn_list_2_child(object, belly_dancer_thrower_throw_child, &ignored16, &child_placed);
	object->state++;
	belly_dancer_thrower_follow_through(object);
}

/* When the throw ends, plays the thrower's next animation and goes on. */
void belly_dancer_thrower_follow_through(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
	{
		object->animation = ANIMATION_RESTART | 1u;
		object->state++;
	}
}

/* When that animation ends, starts another throw. */
void belly_dancer_thrower_repeat(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
		object->state = BELLY_DANCER_THROWER_WIND_UP;
}
