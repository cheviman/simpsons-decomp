/**
 *    Name:        enemies/donut.c
 *    Description: stage 6's walking donut (type FD), its actions 3A and 3B and what it throws
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Sets the donut up with its behaviour donut_behaviour, turned to its player: with state bit 7 it stays
   hidden for its way in, otherwise it fights at once. */
void donut_setup(struct object *object)
{
	struct object *nearest_player = NULL;

	vector_object_setup(object, donut_object_setup);
	nearest_player = vector_choose_nearest_player(object);
	vector_measure_target(object, nearest_player);
	object->donut.vanishes = 1u;
	object->behaviour = data_place(donut_behaviour);
	object->retarget_time = 0x10u;
	if ((object->parameter & 0x80u) == 0u)
	{
		object->parameter = 0u;
		object->state = ENEMY_THINK;
		return;
	}
	object->flags = OBJECT_HIDDEN;
	object->state++;
}

/* The donut's way in, by its action_step (walking_donut_entrances gives where it starts). */
void donut_come_in(struct object *object)
{
	switch (object->action_step & 0x7Fu)
	{
	case DONUT_CHOOSE_ENTRANCE:
		donut_choose_entrance(object);
		return;
	case DONUT_FALL_IN_START:
		donut_fall_in_start(object);
		return;
	case DONUT_FLY_ACROSS:
		donut_fly_across(object);
		return;
	case DONUT_FLY_INTO_DISTANCE:
		donut_fly_into_distance(object);
		return;
	case DONUT_DROP_DOWN:
		donut_drop_down(object);
		return;
	case DONUT_DROP_SLOW:
		donut_drop_slow(object);
		return;
	case DONUT_LAND:
		donut_land(object);
		return;
	case DONUT_WALK_IN:
		donut_walk_in(object);
		return;
	case DONUT_WALK_IN_END:
		donut_walk_in_end(object);
		return;
	}
}

/* Takes the donut's wait and the step its way in starts at from walking_donut_entrances. */
void donut_choose_entrance(struct object *object)
{
	object->timer = walking_donut_entrances[object->parameter & 0x7Fu].wait;
	object->action_step = walking_donut_entrances[object->parameter & 0x7Fu].step;
	object->parameter = 0u;
}

/* Places the donut, big, at x 224 for its way in. */
void donut_fall_in_start(struct object *object)
{
	object->x = 0xE0u;
	object->animation = ANIMATION_RESTART | 0x12u;
	object->zoom_x = 0x60u;
	object->zoom_y = 0x60u;
	object->action_step++;
}

/* Counts its wait down, then sends the donut flying across with a sound. */
void donut_fly_across(struct object *object)
{
	if (--object->timer != 0u)
		return;
	object->attributes = OBJECT_PRIORITY_1;
	object->flags = OBJECT_SHOWN | OBJECT_ZOOMED;
	object->x_speed = 0x400;
	object->timer = 0x30u;
	vector_queue_sound(SOUND_DONUT_THROWN);
	object->action_step++;
}

/* Shrinks the donut as it rises away, then puts it high over the middle of the screen. */
void donut_fly_into_distance(struct object *object)
{
	uint8_t zoom = 0;

	object->z_speed += 0x20u;
	zoom = object->zoom_x - 1u;
	if (zoom >= 0x10u)
	{
		object->zoom_x = zoom;
		object->zoom_y = zoom;
	}
	object->flags = OBJECT_SHOWN | OBJECT_ZOOMED;
	if (--object->timer == 0u)
	{
		object->x = 0x180u;
		object->y = 0xA0;
		object->z = 0xC0;
		object->x_speed = 0;
		object->z_speed = 0;
		object->timer = 1u;
		object->action_step++;
	}
}

/* Drops the donut down fast toward the middle of the screen. */
void donut_drop_down(struct object *object)
{
	if (--object->timer != 0u)
		return;
	object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
	object->floor_z = 0;
	object->animation = ANIMATION_RESTART | 4u;
	object->z_speed = -0x600;
	object->x_speed = 0x180;
	if (object->x >= 0xE0u)
		object->x_speed = -object->x_speed;
	object->timer = 0x40u;
	object->action_step++;
	face_movement(object);
}

/* Slows the donut's drop, then plays its landing animation. */
void donut_drop_slow(struct object *object)
{
	if (--object->timer != 0u)
	{
		object->z_speed += 0x20u;
		return;
	}
	object->animation = ANIMATION_RESTART | 0x11u;
	object->action_step++;
}

/* Pulls the donut down until it lands, then lets it fight. */
void donut_land(struct object *object)
{
	if (vector_apply_gravity(object))
	{
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
		object->state = ENEMY_THINK;
	}
}

/* Counts its wait down, then walks the donut in from the right for 64 frames. */
void donut_walk_in(struct object *object)
{
	if (--object->timer != 0u)
	{
		face_movement(object);
		return;
	}
	object->x = 0x180u;
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	object->animation = ANIMATION_RESTART | 1u;
	object->x_speed = 0x180;
	if (object->x >= 0xE0u)
		object->x_speed = -object->x_speed;
	object->timer = 0x40u;
	object->action_step++;
	face_movement(object);
}

/* Counts the walk down and lets the donut fight. */
void donut_walk_in_end(struct object *object)
{
	if (--object->timer == 0u)
		object->state = ENEMY_THINK;
}

/* Starts the donut's roll, turned to its player. */
void donut_roll_start(struct object *object)
{
	object->animation = ANIMATION_RESTART | 0x13u;
	object->action_step++;
	face_target(object);
}

/* When the wind-up ends, rolls the donut fast with its attacking hit box for 32 frames. */
void donut_roll_go(struct object *object)
{
	if ((object->animation_flags & ANIMATION_ENDED) == 0u)
		return;
	object->animation = ANIMATION_RESTART | 0x14u;
	object->x_speed = 0x300;
	if ((object->attributes & OBJECT_FACES_LEFT) != 0u)
		object->x_speed = -object->x_speed;
	object->timer = 0x20u;
	object->action_step++;
	vector_set_hit_box(object, donut_roll_go_box);
}

/* Counts the roll down, then stops the donut with its plain hit box and ends the action. */
void donut_roll_end(struct object *object)
{
	if (--object->timer != 0u)
		return;
	object->x_speed = 0;
	vector_set_hit_box(object, donut_body_box);
	object->state = ENEMY_THINK;
	object->timer = 0u;
}

/* Starts the donut's throw, turned to its player. */
void donut_throw_start(struct object *object)
{
	object->animation = ANIMATION_RESTART | 0x10u;
	object->action_step++;
	face_target(object);
}

/* On the marked frame, puts in the small donut; otherwise goes on to the end of the throw. */
void donut_throw_release(struct object *object)
{
	uint32_t slot_found = 0;
	struct object *small_donut = NULL;

	if ((object->animation_flags & ANIMATION_MARK) == 0u)
	{
		donut_throw_end(object);
		return;
	}
	object->action_step++;
	vector_spawn_child(object, &small_donut, &slot_found, donut_throw_release_child);
}

/* Ends the action when the throw ends. */
void donut_throw_end(struct object *object)
{
	if ((object->animation_flags & ANIMATION_ENDED) == 0u)
		return;
	object->state = ENEMY_THINK;
	object->timer = 0u;
}

/* Sets the thrown small donut up flying fast the way it faces, with a sound. */
void donut_shot_setup(struct object *object)
{
	vector_object_setup(object, donut_shot_object_setup);
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_IN_AIR;
	object->x_speed = 0x400;
	if ((object->attributes & OBJECT_FACES_LEFT) != 0u)
		object->x_speed = -object->x_speed;
	vector_queue_sound(SOUND_DONUT_THROWN);
	object->state++;
	donut_shot_fly();
}

/* The thrown donut's flight: nothing to do, it moves by its speed. */
void donut_shot_fly(void)
{
}
