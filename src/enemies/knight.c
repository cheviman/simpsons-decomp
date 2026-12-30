/**
 *    Name:        enemies/knight.c
 *    Description: stage 6's knight (type F5) and its action 3C
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* The knight beaten in its first form, by its action_step: it falls and comes back as its fighting kind. */
void knight_lose_first_form(struct object *object)
{
	switch (object->action_step & 0x7Fu)
	{
	case KNIGHT_FALL:
		knight_fall(object);
		return;
	case KNIGHT_GET_UP:
		knight_get_up(object);
		return;
	}
}

/* Pulls the beaten knight down; when it lands, puts in what it leaves behind, plays its next animation
   and sends it off to a side. */
void knight_fall(struct object *object)
{
	struct object *ignored_object_2 = NULL;
	uint32_t landed = 0;
	struct object *target_player = NULL;

	object->x_speed = 0;
	object->y_speed = 0;
	landed = vector_apply_gravity(object);
	if (landed == 0u)
		return;
	vector_spawn_child(object, &ignored_object_2, &landed, knight_fall_child);
	object->animation = ANIMATION_RESTART | 8u;
	object->action_step++;
	target_player = OBJECT(object->target);
	vector_enemy_leave_side(object, target_player);
}

/* When that animation ends, the knight takes its fighting kind (fighting_kind) with one vitality point
   and fights again. */
void knight_get_up(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
	{
		object->kind = object->knight.fighting_kind;
		object->animation = ANIMATION_RESTART;
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
		object->state = ENEMY_THINK;
		object->vitality = 1u;
		object->action = 0u;
		object->action_step = 0u;
		object->parameter = 0u;
		object->knight.first_form = 0u;
	}
}

/* Sets the knight up with its behaviour knight_behaviour in its first form: with its parameter's bit 7
   hidden, with the entrance kind, wait, fighting kind and x from knight_entrances; otherwise fighting at
   once. */
void knight_setup(struct object *object)
{
	const struct knight_entrance *entrance = NULL;
	uint8_t parameter = 0;

	vector_object_setup(object, knight_object_setup);
	object->knight.vanishes = 1u;
	object->knight.first_form++;
	object->behaviour = data_place(knight_behaviour);
	object->retarget_time = 0x10u;
	object->floor_z = 0;
	entrance = knight_entrances;
	parameter = object->parameter;
	if ((parameter & 0x80u) == 0u)
	{
		entrance += parameter;
		object->knight.fighting_kind = entrance->kind;
		object->parameter = 0u;
		object->state = ENEMY_THINK;
		return;
	}
	object->flags = OBJECT_HIDDEN;
	entrance += object->parameter & 0x7Fu;
	object->timer = entrance->wait;
	object->kind = entrance->entrance_kind;
	object->knight.fighting_kind = entrance->kind;
	object->x = entrance->x << 4;
	object->state++;
}

/* The knight's way in, by its action_step (knight_entrance_styles gives where it starts). */
void knight_come_in(struct object *object)
{
	switch (object->action_step & 0x7Fu)
	{
	case KNIGHT_CHOOSE_ENTRANCE:
		knight_choose_entrance(object);
		return;
	case KNIGHT_JUMP_IN:
		knight_jump_in(object);
		return;
	case KNIGHT_JUMP_RISE:
	case KNIGHT_JUMP_RISE_2:
		knight_jump_rise(object);
		return;
	case KNIGHT_JUMP_LAND:
	case KNIGHT_JUMP_LAND_2:
		knight_jump_land(object);
		return;
	case KNIGHT_WALK_IN_START:
		knight_walk_in_start(object);
		return;
	case KNIGHT_WALK_IN:
		knight_walk_in(object);
		return;
	case KNIGHT_WALK_IN_END:
		knight_walk_in_end(object);
		return;
	case KNIGHT_JUMP_IN_STRAIGHT:
		knight_jump_in_straight(object);
		return;
	case KNIGHT_LEAP_IN:
		knight_leap_in(object);
		return;
	case KNIGHT_LEAP_RISE:
		knight_leap_rise(object);
		return;
	case KNIGHT_LEAP_LAND:
		knight_leap_land(object);
		return;
	}
}

/* Takes the step the knight's way in starts at and its slowdown from knight_entrance_styles. */
void knight_choose_entrance(struct object *object)
{
	object->action_step = knight_entrance_styles[object->parameter & 0x7Fu].step;
	object->knight.entrance_slowdown = knight_entrance_styles[object->parameter & 0x7Fu].slowdown;
	object->parameter = 0u;
}

/* After its wait, the knight jumps in from the front, drawn big, with a sound. */
void knight_jump_in(struct object *object)
{
	if (--object->timer != 0u)
		return;
	vector_queue_sound(SOUND_FALL);
	object->flags = OBJECT_SHOWN | OBJECT_ZOOMED | OBJECT_IN_AIR;
	object->zoom_x = 0x80u;
	object->zoom_y = 0x80u;
	object->attributes = OBJECT_PRIORITY_2;
	object->x_speed = 0x80;
	object->z_speed = 0x300;
	object->action_step++;
}

/* Shrinks the jumping knight and slows its rise; once it falls, moves it toward the front. */
void knight_jump_rise(struct object *object)
{
	knight_shrink(object);
	object->z_speed -= 0x10u;
	if (object->z_speed < 0)
	{
		object->y_speed = -0x80;
		object->attributes = OBJECT_PRIORITY_1;
		object->action_step++;
	}
}

/* Shrinks the knight and pulls it down until it lands with a sound, then makes it hittable and lets it
   fight. */
void knight_jump_land(struct object *object)
{
	knight_shrink(object);
	object->z_speed -= 0x20u;
	if (vector_check_landing(object) == 0u)
		return;
	vector_queue_sound(SOUND_THUD);
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	object->x_speed = 0;
	object->y_speed = 0;
	object->z_speed = 0;
	object->action = 0u;
	object->action_step = 0u;
	object->state++;
}

/* Shrinks the jumping knight by a step each frame until it is back to its normal size. */
void knight_shrink(struct object *object)
{
	uint8_t zoom = 0;

	zoom = object->zoom_x - 1u;
	if (zoom < 0x40u)
		object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
	else
	{
		object->zoom_x = zoom;
		object->zoom_y = zoom;
		object->flags = OBJECT_SHOWN | OBJECT_ZOOMED | OBJECT_IN_AIR;
	}
}

/* Shows the knight that walks in from the right. */
void knight_walk_in_start(struct object *object)
{
	object->flags = OBJECT_SHOWN;
	object->attributes = OBJECT_FACES_LEFT | OBJECT_PRIORITY_1;
	object->action_step++;
}

/* When the scroll brings the knight on, walks it in from the right toward the front for 32 frames. */
void knight_walk_in(struct object *object)
{
	if (object->x < 0x160u)
	{
		object->x_speed = -0x40;
		object->y_speed = -0x80;
		object->animation = ANIMATION_RESTART | 1u;
		object->timer = 0x20u;
		object->action_step++;
	}
}

/* Counts the walk down, then makes the knight hittable and lets it fight. */
void knight_walk_in_end(struct object *object)
{
	if (--object->timer == 0u)
	{
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
		object->state = ENEMY_THINK;
	}
}

/* After its wait, the knight jumps in from the front straight up, big, with a sound. */
void knight_jump_in_straight(struct object *object)
{
	if (--object->timer != 0u)
		return;
	vector_queue_sound(SOUND_FALL);
	object->flags = OBJECT_SHOWN | OBJECT_ZOOMED | OBJECT_IN_AIR;
	object->zoom_x = 0x80u;
	object->zoom_y = 0x80u;
	object->attributes = OBJECT_PRIORITY_2;
	object->z_speed = 0x300;
	object->action_step++;
}

/* After its wait, the knight leaps in from the front fast across, big, with a sound. */
void knight_leap_in(struct object *object)
{
	if (--object->timer != 0u)
		return;
	vector_queue_sound(SOUND_FALL);
	object->flags = OBJECT_SHOWN | OBJECT_ZOOMED | OBJECT_IN_AIR;
	object->zoom_x = 0x80u;
	object->zoom_y = 0x80u;
	object->attributes = OBJECT_PRIORITY_2;
	object->x_speed = 0x400;
	object->z_speed = 0x200;
	object->action_step++;
}

/* Shrinks the leaping knight and slows it; once it falls, moves it toward the front with a sound. */
void knight_leap_rise(struct object *object)
{
	knight_shrink(object);
	object->x_speed -= 0x10u;
	object->z_speed -= 0x10u;
	if (object->z_speed >= 0)
		return;
	vector_queue_sound(SOUND_THUD);
	object->y_speed = -0x80;
	object->attributes = OBJECT_PRIORITY_1;
	object->action_step++;
}

/* Shrinks the knight, slows it by its slowdown (entrance_slowdown) and pulls it down until it lands with
   a sound, then lets it fight. */
void knight_leap_land(struct object *object)
{
	knight_shrink(object);
	object->x_speed -= object->knight.entrance_slowdown;
	object->z_speed -= 0x20u;
	if (vector_check_landing(object) == 0u)
		return;
	vector_queue_sound(SOUND_THUD);
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	object->x_speed = 0;
	object->y_speed = 0;
	object->z_speed = 0;
	object->action = 0u;
	object->action_step = 0u;
	object->state++;
}

/* Starts the knight's blow, turned to its player. */
void knight_strike_start(struct object *object)
{
	object->animation = ANIMATION_RESTART | 0x10u;
	object->action_step++;
	face_target(object);
}

/* On the blow's marked frame, gives the knight its attacking hit box. */
void knight_strike_hit(struct object *object)
{
	if ((object->animation_flags & ANIMATION_MARK) == 0u)
		return;
	vector_set_hit_box(object, knight_strike_hit_box);
	object->action_step++;
	knight_strike_end(object);
}

/* When the blow ends, gives the knight back its plain hit box and ends the action. */
void knight_strike_end(struct object *object)
{
	if ((object->animation_flags & ANIMATION_ENDED) == 0u)
		return;
	vector_set_hit_box(object, knight_body_box);
	object->state = ENEMY_THINK;
	object->timer = 0u;
}
