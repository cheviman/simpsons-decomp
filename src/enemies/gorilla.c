/**
 *    Name:        enemies/gorilla.c
 *    Description: stage 5's gorilla (type 31) and its actions 26, 2C, 35
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Sets the gorilla up with its behaviour gorilla_behaviour, turned to its player: state 0 joins the
   fight at once, the others come in first, out of the enemy count. */
void gorilla_setup(struct object *object)
{
	struct object *nearest_player = NULL;

	vector_object_setup(object, gorilla_object_setup);
	nearest_player = vector_choose_nearest_player(object);
	vector_measure_target(object, nearest_player);
	object->gorilla.vanishes = 1u;
	object->behaviour = data_place(gorilla_behaviour);
	object->retarget_time = 0x10u;
	if (object->parameter == 0u)
	{
		object->parameter = 0u;
		object->state = ENEMY_THINK;
		return;
	}
	object->enemy_class = -1;
	object->state++;
}

/* The gorilla's way in, by its action_step: the steps its entrance (gorilla_entrances) starts it at. */
void gorilla_come_in(struct object *object)
{
	switch (object->action_step & 0x7Fu)
	{
	case GORILLA_ENTRANCE_SETUP:
		gorilla_entrance_setup(object);
		return;
	case GORILLA_WAIT_FOR_PLACE:
		gorilla_wait_for_place(object);
		return;
	case GORILLA_STEP_FORWARD:
		gorilla_step_forward(object);
		return;
	case GORILLA_REACH_FLOOR:
	case GORILLA_REACH_FLOOR_2:
	case GORILLA_REACH_FLOOR_3:
		gorilla_reach_floor(object);
		return;
	case GORILLA_WALK_RIGHT_IN:
		gorilla_walk_right_in(object);
		return;
	case GORILLA_STOP:
	case GORILLA_STOP_2:
		gorilla_stop(object);
		return;
	case GORILLA_TURN_TO_FRONT:
	case GORILLA_TURN_TO_FRONT_2:
		gorilla_turn_to_front(object);
		return;
	case GORILLA_WALK_LEFT_IN:
		gorilla_walk_left_in(object);
		return;
	}
}

/* Takes the gorilla's flags, the x it comes to, the step it starts at (hidden with bit 7) and its
   animation from gorilla_entrances. */
void gorilla_entrance_setup(struct object *object)
{
	const struct gorilla_entrance *entrance = NULL;

	object->flags = OBJECT_SHOWN;
	object->entrance_pending = 0x80u;
	entrance = &gorilla_entrances[object->parameter];
	object->attributes = entrance->flags;
	object->gorilla.entrance_x = entrance->x << 4;
	object->action_step = entrance->step;
	if ((object->action_step & 0x80u) != 0u)
	{
		object->action_step &= 0x7Fu;
		object->flags = OBJECT_HIDDEN;
	}
	object->animation = entrance->animation;
}

/* Waits for the scroll to bring the gorilla to its entrance x, then plays its next animation for 16
   frames. */
void gorilla_wait_for_place(struct object *object)
{
	if (object->x < object->gorilla.entrance_x)
	{
		object->animation = ANIMATION_RESTART | 0x13u;
		object->timer = 0x10u;
		object->action_step++;
	}
}

/* Counts down, then moves the gorilla toward the front. */
void gorilla_step_forward(struct object *object)
{
	if (--object->timer == 0u)
	{
		object->y_speed = -0x100;
		object->timer = 4u;
		object->action_step++;
	}
}

/* Moves the gorilla toward the front until it is on the floor it walks on, then makes it hittable,
   counts it as an enemy and lets it fight. */
void gorilla_reach_floor(struct object *object)
{
	uint32_t no_floor = 0;
	uint8_t floor_value = 0;

	vector_floor_at_offset(object, 0u, &floor_value, &no_floor);
	if (((floor_value & 0xFu) << 3) == (uint8_t)object->floor_z)
	{
		object->parameter = 0u;
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
		object->entrance_pending = 0u;
		object->enemy_class = ENEMY_CLASS_NONE;
		object->state++;
	}
	if (--object->timer == 0u)
		object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_1;
}

/* When the scroll brings the gorilla to its x, walks it right for 64 frames. */
void gorilla_walk_right_in(struct object *object)
{
	if (object->gorilla.entrance_x <= object->x)
		return;
	object->flags = OBJECT_SHOWN;
	object->animation = ANIMATION_RESTART | 1u;
	object->x_speed = 0x100;
	object->timer = 0x40u;
	object->action_step++;
	face_movement(object);
}

/* Counts the walk down, then stops the gorilla and changes its animation. */
void gorilla_stop(struct object *object)
{
	if (--object->timer == 0u)
	{
		object->x_speed = 0;
		object->animation = ANIMATION_RESTART | 6u;
		object->action_step++;
	}
}

/* When that animation ends, walks the gorilla toward the front. */
void gorilla_turn_to_front(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
	{
		object->animation = ANIMATION_RESTART | 1u;
		object->y_speed = -0x100;
		object->timer = 4u;
		object->action_step++;
	}
}

/* When the scroll brings the gorilla to its x, walks it left for 64 frames. */
void gorilla_walk_left_in(struct object *object)
{
	if (object->gorilla.entrance_x <= object->x)
		return;
	object->flags = OBJECT_SHOWN;
	object->animation = ANIMATION_RESTART | 1u;
	object->x_speed = -0x100;
	object->timer = 0x40u;
	object->action_step++;
	face_movement(object);
}

/* Starts the gorilla's blow, turned to its player. */
void gorilla_punch_start(struct object *object)
{
	object->animation = ANIMATION_RESTART | 0x10u;
	object->action_step++;
	face_target(object);
}

/* On the blow's marked frame, gives the gorilla its attacking hit box. */
void gorilla_punch_hit(struct object *object)
{
	if ((object->animation_flags & ANIMATION_MARK) == 0u)
		return;
	object->action_step++;
	vector_set_hit_box(object, gorilla_punch_hit_box);
}

/* Gives the gorilla back its plain hit box and ends the action when the blow ends. */
void gorilla_punch_end(struct object *object)
{
	vector_set_hit_box(object, gorilla_body_box);
	object->action_step++;
	if ((object->animation_flags & ANIMATION_ENDED) == 0u)
		return;
	object->state = ENEMY_THINK;
	object->timer = 0u;
}

/* Sends the gorilla leaping at its player, as high as gorilla_leap_speeds gives for the stage's
   difficulty. */
void gorilla_leap_take_off(struct object *object)
{
	object->animation = ANIMATION_RESTART | 0x11u;
	object->timer = 8u;
	object->x_speed = 0x200;
	object->z_speed = gorilla_leap_speeds[ram.difficulty];
	face_target(object);
	if ((object->attributes & OBJECT_FACES_LEFT) != 0u)
		object->x_speed = -object->x_speed;
	object->action_step++;
}

/* Pulls the gorilla down; 8 frames into the leap gives it its attacking hit box. */
void gorilla_leap_rise(struct object *object)
{
	object->z_speed -= 0x30u;
	if (vector_check_landing(object))
	{
		gorilla_leap_land(object);
		return;
	}
	if (--object->timer != 0u)
		return;
	object->action_step++;
	vector_set_hit_box(object, gorilla_leap_rise_box);
}

/* Pulls the gorilla down until it lands. */
void gorilla_leap_fall(struct object *object)
{
	object->z_speed -= 0x30u;
	if (vector_check_landing(object) == 0u)
		return;
	gorilla_leap_land(object);
}

/* Stops the landed gorilla with its plain hit box and ends the action. */
void gorilla_leap_land(struct object *object)
{
	object->x_speed = 0;
	vector_set_hit_box(object, gorilla_body_box);
	object->state = ENEMY_THINK;
	object->timer = 0u;
}

/* Walks the gorilla away from its player for 32 frames. */
void gorilla_back_off_start(struct object *object)
{
	object->animation = ANIMATION_RESTART | 1u;
	object->timer = 0x20u;
	object->x_speed = -0x180;
	face_target(object);
	if ((object->attributes & OBJECT_FACES_LEFT) != 0u)
		object->x_speed = -object->x_speed;
	object->action_step++;
}

/* Ends the action when the walk's time is up. */
void gorilla_back_off_end(struct object *object)
{
	if (--object->timer != 0u)
		return;
	object->state = ENEMY_THINK;
	object->timer = 0u;
}
