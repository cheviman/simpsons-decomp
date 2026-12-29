/**
 *    Name:        enemies/knight.c
 *    Description: stage 6's knight (type F5) and its action 3C
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* The knight beaten in its first form, by its action_step: it falls and comes back as its fighting kind. */
void knight_lose_first_form(struct object *object)
{
	switch ((int8_t)(uint8_t)((uint32_t)object->action_step << 1))
	{
	case 0:
		knight_fall(object);
		return;
	case 2:
		knight_get_up(object);
		return;
	}
}

/* Pulls the beaten knight down; when it lands, puts in what it leaves behind (4D40 type 09) and plays
   animation 88. */
void knight_fall(struct object *object)
{
	struct object *ignored_object_2 = NULL;
	uint32_t landed = 0;
	uint16_t ignored16 = 0, ignored16_2 = 0, ignored16_3 = 0;
	struct object *target_player = NULL;

	object->x_speed = 0;
	object->y_speed = 0;
	landed = vector_apply_gravity(object);
	if (landed == 0u)
		return;
	leftover_y = knight_fall_child_ADDRESS;
	vector_spawn_child(object, &ignored16, &ignored_object_2, &ignored16_3, &landed);
	object->animation = 0x88u;
	object->action_step++;
	target_player = OBJECT(object->target);
	vector_enemy_leave_side(object, target_player);
}

/* When that animation ends, the knight takes its fighting kind (fighting_kind) with one vitality point
   and fights again. */
void knight_get_up(struct object *object)
{
	if (object->animation_flags & 1u)
	{
		object->kind = object->knight.fighting_kind;
		object->animation = 0x80u;
		object->flags = 0xC0u;
		object->state = 2u;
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
	uint8_t variant = 0;
	uint16_t entrance = 0, setup = 0;
	uint8_t parameter = 0;
	uint16_t wait = 0, kind = 0, start_x = 0;

	setup = knight_object_setup_ADDRESS;
	vector_object_setup(object, setup);
	object->knight.vanishes = 1u;
	object->knight.first_form++;
	object->behaviour = 0x7C7Fu;
	object->retarget_time = 0x10u;
	object->floor_z = 0u;
	entrance = knight_entrances_ADDRESS;
	parameter = object->parameter;
	variant = parameter;
	if ((int8_t)parameter >= 0)
	{
		entrance += (int8_t)(((uint32_t)variant << 1) << 1);
		object->knight.fighting_kind = KNIGHT_ENTRANCE(entrance)->kind;
		object->parameter = 0u;
		object->state = 2u;
		return;
	}
	object->flags = 4u;
	entrance += (int8_t)(((uint32_t)object->parameter << 1) << 1);
	wait = (((uint32_t)KNIGHT_ENTRANCE(entrance)->wait << 8u) | KNIGHT_ENTRANCE(entrance)->entrance_kind);
	object->timer = wait >> 8;
	object->kind = wait;
	kind = (((uint32_t)KNIGHT_ENTRANCE(entrance)->kind << 8u) | KNIGHT_ENTRANCE(entrance)->x);
	object->knight.fighting_kind = kind >> 8;
	start_x = (kind & 0xFFu) << 4;
	object->x = start_x;
	object->state++;
}

/* The knight's way in, by its action_step (knight_entrance_styles gives where it starts). */
void knight_come_in(struct object *object)
{
	switch ((int8_t)(uint8_t)((uint32_t)object->action_step << 1))
	{
	case 0:
		knight_choose_entrance(object);
		return;
	case 2:
		knight_jump_in(object);
		return;
	case 4:
	case 16:
		knight_jump_rise(object);
		return;
	case 6:
	case 18:
		knight_jump_land(object);
		return;
	case 8:
		knight_walk_in_start(object);
		return;
	case 10:
		knight_walk_in(object);
		return;
	case 12:
		knight_walk_in_end(object);
		return;
	case 14:
		knight_jump_in_straight(object);
		return;
	case 20:
		knight_leap_in(object);
		return;
	case 22:
		knight_leap_rise(object);
		return;
	case 24:
		knight_leap_land(object);
		return;
	}
}

/* Takes the step the knight's way in starts at and its slowdown from knight_entrance_styles. */
void knight_choose_entrance(struct object *object)
{
	uint16_t step = 0;

	step = (((uint32_t)knight_entrance_styles[(int8_t)((uint32_t)object->parameter << 1) / 2].step << 8u) | knight_entrance_styles[(int8_t)((uint32_t)object->parameter << 1) / 2].slowdown);
	object->action_step = step >> 8;
	object->knight.entrance_slowdown = step & 0xFFu;
	object->parameter = 0u;
}

/* After its wait, the knight jumps in from the front, big (zoom 8080), with a sound. */
void knight_jump_in(struct object *object)
{
	uint16_t command = 0;
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
		return;
	command = 0x301u;
	vector_queue_sound(command);
	object->flags = 0x98u;
	object->zoom_x = 0x80u;
	object->zoom_y = 0x80u;
	object->attributes = 0x20u;
	object->x_speed = 0x80;
	object->z_speed = 0x300;
	object->action_step++;
}

/* Shrinks the jumping knight and slows its rise; once it falls, moves it toward the front. */
void knight_jump_rise(struct object *object)
{
	uint16_t z_speed = 0;

	knight_shrink(object);
	z_speed = object->z_speed - 0x10u;
	object->z_speed = z_speed;
	if ((int16_t)z_speed < 0)
	{
		object->y_speed = -0x80;
		object->attributes = 0x10u;
		object->action_step++;
	}
}

/* Shrinks the knight and pulls it down until it lands with a sound, then makes it hittable and lets it
   fight. */
void knight_jump_land(struct object *object)
{
	uint32_t landed = 0;
	uint16_t command = 0;

	knight_shrink(object);
	object->z_speed -= 0x20u;
	landed = vector_check_landing(object);
	if (landed == 0u)
		return;
	command = 0x2000u;
	vector_queue_sound(command);
	object->flags = 0xC0u;
	object->x_speed = 0;
	object->y_speed = 0;
	object->z_speed = 0;
	object->action = 0u;
	object->action_step = 0u;
	object->state++;
}

/* Shrinks the jumping knight a step until its zoom is back to 4040. */
void knight_shrink(struct object *object)
{
	uint16_t new_flags = 0, zoom_x = 0;

	zoom_x = (((uint32_t)object->zoom_x << 8u) | object->zoom_y) - 0x101u;
	if (zoom_x < 0x4040u)
		new_flags = 0x8800u;
	else
	{
		object->zoom_x = (uint8_t)(zoom_x >> 8u);
		object->zoom_y = (uint8_t)zoom_x;
		new_flags = 0x9800u;
	}
	object->flags = new_flags >> 8;
}

/* Shows the knight that walks in from the right. */
void knight_walk_in_start(struct object *object)
{
	object->flags = 0x80u;
	object->attributes = 0x50u;
	object->action_step++;
}

/* When the scroll brings the knight on, walks it in from the right toward the front for 32 frames. */
void knight_walk_in(struct object *object)
{
	uint16_t knight_x = 0;

	knight_x = object->x;
	if (knight_x < 0x160u)
	{
		object->x_speed = -0x40;
		object->y_speed = -0x80;
		object->animation = 0x81u;
		object->timer = 0x20u;
		object->action_step++;
	}
}

/* Counts the walk down, then makes the knight hittable and lets it fight. */
void knight_walk_in_end(struct object *object)
{
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->flags = 0xC0u;
		object->state = 2u;
	}
}

/* After its wait, the knight jumps in from the front straight up, big, with a sound. */
void knight_jump_in_straight(struct object *object)
{
	uint16_t command = 0;
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
		return;
	command = 0x301u;
	vector_queue_sound(command);
	object->flags = 0x98u;
	object->zoom_x = 0x80u;
	object->zoom_y = 0x80u;
	object->attributes = 0x20u;
	object->z_speed = 0x300;
	object->action_step++;
}

/* After its wait, the knight leaps in from the front fast across, big, with a sound. */
void knight_leap_in(struct object *object)
{
	uint16_t command = 0;
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
		return;
	command = 0x301u;
	vector_queue_sound(command);
	object->flags = 0x98u;
	object->zoom_x = 0x80u;
	object->zoom_y = 0x80u;
	object->attributes = 0x20u;
	object->x_speed = 0x400;
	object->z_speed = 0x200;
	object->action_step++;
}

/* Shrinks the leaping knight and slows it; once it falls, moves it toward the front with a sound. */
void knight_leap_rise(struct object *object)
{
	uint16_t command = 0, z_speed = 0;

	knight_shrink(object);
	object->x_speed -= 0x10u;
	z_speed = object->z_speed - 0x10u;
	object->z_speed = z_speed;
	if ((int16_t)z_speed >= 0)
		return;
	command = 0x2000u;
	vector_queue_sound(command);
	object->y_speed = -0x80;
	object->attributes = 0x10u;
	object->action_step++;
}

/* Shrinks the knight, slows it by its slowdown (entrance_slowdown) and pulls it down until it lands with
   a sound, then lets it fight. */
void knight_leap_land(struct object *object)
{
	uint32_t landed = 0;
	uint16_t command = 0;

	knight_shrink(object);
	object->x_speed -= object->knight.entrance_slowdown;
	object->z_speed -= 0x20u;
	landed = vector_check_landing(object);
	if (landed == 0u)
		return;
	command = 0x2000u;
	vector_queue_sound(command);
	object->flags = 0xC0u;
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
	object->animation = 0x90u;
	object->action_step++;
	face_target(object);
}

/* On the blow's marked frame, gives the knight its attacking hit box. */
void knight_strike_hit(struct object *object)
{
	if ((object->animation_flags & 2u) == 0u)
		return;
	leftover_y = knight_strike_hit_box_ADDRESS;
	vector_set_hit_box(object);
	object->action_step++;
	knight_strike_end(object);
}

/* When the blow ends, gives the knight back its plain hit box and ends the action. */
void knight_strike_end(struct object *object)
{
	if ((object->animation_flags & 1u) == 0u)
		return;
	leftover_y = knight_body_box_ADDRESS;
	vector_set_hit_box(object);
	object->state = 2u;
	object->timer = 0u;
}
