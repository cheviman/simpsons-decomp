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
	vector_object_setup(object, gorilla_object_setup);
	vector_measure_target(object, vector_choose_nearest_player(object));
	object->gorilla.vanishes = 1;
	object->behaviour = data_place(gorilla_behaviour);
	if (enemy_start_fighting(object))
		return;
	object->enemy_class = -1;
	object->state++;
}

/* The gorilla's way in, by its action_step: the steps its entrance (gorilla_entrances) starts it at. */
void gorilla_come_in(struct object *object)
{
	switch (object->action_step & 0x7F)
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
	object->flags = OBJECT_SHOWN;
	object->entrance_pending = 0x80;
	const struct gorilla_entrance *entrance = &gorilla_entrances[object->parameter];
	object->attributes = entrance->flags;
	object->gorilla.entrance_x = entrance->x << 4;
	object->action_step = entrance->step;
	if (object->action_step & 0x80)
	{
		object->action_step &= 0x7F;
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
		object->animation = ANIMATION_RESTART | 19;
		object->timer = 16;
		object->action_step++;
	}
}

/* Counts down, then moves the gorilla toward the front. */
void gorilla_step_forward(struct object *object)
{
	if (--object->timer == 0)
	{
		object->y_speed = -PIXELS(1);
		object->timer = 4;
		object->action_step++;
	}
}

/* Moves the gorilla toward the front until it is on the floor it walks on, then makes it hittable,
   counts it as an enemy and lets it fight. */
void gorilla_reach_floor(struct object *object)
{
	if (((vector_floor_at_offset(object, 0) & 0xF) << 3) == (uint8_t)object->floor_z)
	{
		object->parameter = 0;
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
		object->entrance_pending = 0;
		object->enemy_class = ENEMY_CLASS_NONE;
		object->state++;
	}
	if (--object->timer == 0)
		object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_1;
}

/* When the scroll brings the gorilla to its x, walks it right for 64 frames. */
void gorilla_walk_right_in(struct object *object)
{
	if (object->gorilla.entrance_x <= object->x)
		return;
	object->flags = OBJECT_SHOWN;
	object->animation = ANIMATION_RESTART | 1;
	object->x_speed = PIXELS(1);
	object->timer = 64;
	object->action_step++;
	face_movement(object);
}

/* Counts the walk down, then stops the gorilla and changes its animation. */
void gorilla_stop(struct object *object)
{
	if (--object->timer == 0)
	{
		object->x_speed = 0;
		object->animation = ANIMATION_RESTART | 6;
		object->action_step++;
	}
}

/* When that animation ends, walks the gorilla toward the front. */
void gorilla_turn_to_front(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
	{
		object->animation = ANIMATION_RESTART | 1;
		object->y_speed = -PIXELS(1);
		object->timer = 4;
		object->action_step++;
	}
}

/* When the scroll brings the gorilla to its x, walks it left for 64 frames. */
void gorilla_walk_left_in(struct object *object)
{
	if (object->gorilla.entrance_x <= object->x)
		return;
	object->flags = OBJECT_SHOWN;
	object->animation = ANIMATION_RESTART | 1;
	object->x_speed = -PIXELS(1);
	object->timer = 64;
	object->action_step++;
	face_movement(object);
}

/* Starts the gorilla's blow, turned to its player. */
void gorilla_punch_start(struct object *object)
{
	object->animation = ANIMATION_RESTART | 16;
	object->action_step++;
	face_target(object);
}

/* On the blow's marked frame, gives the gorilla its attacking hit box. */
void gorilla_punch_hit(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_MARK))
		return;
	object->action_step++;
	vector_set_hit_box(object, gorilla_punch_hit_box);
}

/* Gives the gorilla back its plain hit box and ends the action when the blow ends. */
void gorilla_punch_end(struct object *object)
{
	vector_set_hit_box(object, gorilla_body_box);
	object->action_step++;
	if (!(object->animation_flags & ANIMATION_ENDED))
		return;
	object->state = ENEMY_THINK;
	object->timer = 0;
}

/* Sends the gorilla leaping at its player, as high as gorilla_leap_speeds gives for the stage's
   difficulty. */
void gorilla_leap_take_off(struct object *object)
{
	object->animation = ANIMATION_RESTART | 17;
	object->timer = 8;
	object->x_speed = PIXELS(2);
	object->z_speed = gorilla_leap_speeds[ram.difficulty];
	face_target(object);
	if (object->attributes & OBJECT_FACES_LEFT)
		object->x_speed = -object->x_speed;
	object->action_step++;
}

/* Pulls the gorilla down; 8 frames into the leap gives it its attacking hit box. */
void gorilla_leap_rise(struct object *object)
{
	object->z_speed -= PIXELS(3) / 16;
	if (vector_check_landing(object))
	{
		gorilla_leap_land(object);
		return;
	}
	if (--object->timer != 0)
		return;
	object->action_step++;
	vector_set_hit_box(object, gorilla_leap_rise_box);
}

/* Pulls the gorilla down until it lands. */
void gorilla_leap_fall(struct object *object)
{
	object->z_speed -= PIXELS(3) / 16;
	if (!vector_check_landing(object))
		return;
	gorilla_leap_land(object);
}

/* Stops the landed gorilla with its plain hit box and ends the action. */
void gorilla_leap_land(struct object *object)
{
	object->x_speed = 0;
	vector_set_hit_box(object, gorilla_body_box);
	object->state = ENEMY_THINK;
	object->timer = 0;
}

/* Walks the gorilla away from its player for 32 frames. */
void gorilla_back_off_start(struct object *object)
{
	object->animation = ANIMATION_RESTART | 1;
	object->timer = 32;
	object->x_speed = -PIXELS(3) / 2;
	face_target(object);
	if (object->attributes & OBJECT_FACES_LEFT)
		object->x_speed = -object->x_speed;
	object->action_step++;
}

/* Ends the action when the walk's time is up. */
void gorilla_back_off_end(struct object *object)
{
	enemy_end_action_with_time(object);
}
