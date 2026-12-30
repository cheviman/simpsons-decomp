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

/* Runs a knight of stage 6: its setup, its way in and the shared enemy steps; beaten while in its first
   form, it falls instead of dying. */
void knight_update(struct object *object, uint8_t state)
{
	switch (state & 0x7F)
	{
	case KNIGHT_SETUP:
		knight_setup(object);
		break;
	case KNIGHT_COME_IN:
		knight_come_in(object);
		break;
	case ENEMY_THINK:
		enemy_think(object);
		break;
	case ENEMY_ACT:
		enemy_attack(object);
		break;
	case ENEMY_HURT:
		enemy_hurt(object);
		break;
	case ENEMY_CLIMB:
		enemy_climb(object);
		break;
	case KNIGHT_LOSE_FIRST_FORM & 0x7F:
		knight_lose_first_form(object);
		break;
	}
	if (!object->knight.first_form || object->vitality != 0 || (object->state & 0x80))
	{
		enemy_check_hit(object);
		enemy_remove_off_screen(object);
		return;
	}
	set_hit_box(object, knight_body_box);
	queue_sound(SOUND_HIT);
	object->flags = OBJECT_SHOWN;
	object->state = KNIGHT_LOSE_FIRST_FORM;
	object->action_step = 0;
	enemy_remove_off_screen(object);
}

/* The knight's attack by its step: a blow on the animation's marked frame. */
void knight_strike_action(struct object *object, uint8_t step)
{
	switch (step & 0x7F)
	{
	case KNIGHT_STRIKE_START:
		knight_strike_start(object);
		return;
	case KNIGHT_STRIKE_HIT:
		knight_strike_hit(object);
		return;
	case KNIGHT_STRIKE_END:
		knight_strike_end(object);
		return;
	}
	unreachable();
}

/* The knight beaten in its first form, by its action_step: it falls and comes back as its fighting kind. */
void knight_lose_first_form(struct object *object)
{
	switch (object->action_step & 0x7F)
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
	object->x_speed = 0;
	object->y_speed = 0;
	if (!apply_gravity(object))
		return;
	spawn_child_object(object, knight_fall_child);
	object->animation = ANIMATION_RESTART | 8;
	object->action_step++;
	enemy_leave_side_if_holding(object, target_of(object));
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
		object->vitality = 1;
		object->action = 0;
		object->action_step = 0;
		object->parameter = 0;
		object->knight.first_form = 0;
	}
}

/* Sets the knight up with its behaviour knight_behaviour in its first form: with its parameter's bit 7
   hidden, with the entrance kind, wait, fighting kind and x from knight_entrances; otherwise fighting at
   once. */
void knight_setup(struct object *object)
{
	start_object_from_setup(object, knight_object_setup);
	object->knight.vanishes = 1;
	object->knight.first_form++;
	object->behaviour = data_place(knight_behaviour);
	object->retarget_time = 16;
	object->floor_z = 0;
	const struct knight_entrance *entrance = knight_entrances;
	uint8_t parameter = object->parameter;
	if (!(parameter & 0x80))
	{
		entrance += parameter;
		object->knight.fighting_kind = entrance->kind;
		object->parameter = 0;
		object->state = ENEMY_THINK;
		return;
	}
	object->flags = OBJECT_HIDDEN;
	entrance += object->parameter & 0x7F;
	object->timer = entrance->wait;
	object->kind = entrance->entrance_kind;
	object->knight.fighting_kind = entrance->kind;
	object->x = entrance->x << 4;
	object->state++;
}

/* The knight's way in, by its action_step (knight_entrance_styles gives where it starts). */
void knight_come_in(struct object *object)
{
	switch (object->action_step & 0x7F)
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
	object->action_step = knight_entrance_styles[object->parameter & 0x7F].step;
	object->knight.entrance_slowdown = knight_entrance_styles[object->parameter & 0x7F].slowdown;
	object->parameter = 0;
}

/* Counts the knight's wait down; when it is over the knight appears in front, big, with a sound. True while
   it waits. */
static bool knight_waits_to_jump_in(struct object *object)
{
	if (--object->timer != 0)
		return true;
	queue_sound(SOUND_FALL);
	object->flags = OBJECT_SHOWN | OBJECT_ZOOMED | OBJECT_IN_AIR;
	object->zoom_x = NORMAL_SIZE * 2;
	object->zoom_y = NORMAL_SIZE * 2;
	object->attributes = OBJECT_PRIORITY_2;
	return false;
}

/* After its wait, the knight jumps in from the front, drawn big, with a sound. */
void knight_jump_in(struct object *object)
{
	if (knight_waits_to_jump_in(object))
		return;
	object->x_speed = PIXELS(1) / 2;
	object->z_speed = PIXELS(3);
	object->action_step++;
}

/* Shrinks the jumping knight and slows its rise; once it falls, moves it toward the front. */
void knight_jump_rise(struct object *object)
{
	knight_shrink(object);
	object->z_speed -= PIXELS(1) / 16;
	if (object->z_speed < 0)
	{
		object->y_speed = -PIXELS(1) / 2;
		object->attributes = OBJECT_PRIORITY_1;
		object->action_step++;
	}
}

/* Pulls the knight down until it lands with a sound, then lets it be hit and fight. */
static void knight_fall_to_fight(struct object *object)
{
	object->z_speed -= PIXELS(1) / 8;
	if (!land_if_falling(object))
		return;
	queue_sound(SOUND_THUD);
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	object->x_speed = 0;
	object->y_speed = 0;
	object->z_speed = 0;
	object->action = 0;
	object->action_step = 0;
	object->state++;
}

/* Shrinks the knight and pulls it down until it lands with a sound, then makes it hittable and lets it
   fight. */
void knight_jump_land(struct object *object)
{
	knight_shrink(object);
	knight_fall_to_fight(object);
}

/* Shows an enemy that comes down from the front at its zoom, or plain once it is back to its size. */
void show_coming_down(struct object *object, uint8_t zoom)
{
	if (zoom < NORMAL_SIZE)
		object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
	else
	{
		object->zoom_x = zoom;
		object->zoom_y = zoom;
		object->flags = OBJECT_SHOWN | OBJECT_ZOOMED | OBJECT_IN_AIR;
	}
}

/* Shrinks the jumping knight by a step each frame until it is back to its normal size. */
void knight_shrink(struct object *object)
{
	show_coming_down(object, object->zoom_x - 1);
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
	if (object->x < 352)
	{
		object->x_speed = -PIXELS(1) / 4;
		object->y_speed = -PIXELS(1) / 2;
		object->animation = ANIMATION_RESTART | 1;
		object->timer = 32;
		object->action_step++;
	}
}

/* Counts the walk down, then makes the knight hittable and lets it fight. */
void knight_walk_in_end(struct object *object)
{
	if (--object->timer == 0)
	{
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
		object->state = ENEMY_THINK;
	}
}

/* After its wait, the knight jumps in from the front straight up, big, with a sound. */
void knight_jump_in_straight(struct object *object)
{
	if (knight_waits_to_jump_in(object))
		return;
	object->z_speed = PIXELS(3);
	object->action_step++;
}

/* After its wait, the knight leaps in from the front fast across, big, with a sound. */
void knight_leap_in(struct object *object)
{
	if (knight_waits_to_jump_in(object))
		return;
	object->x_speed = PIXELS(4);
	object->z_speed = PIXELS(2);
	object->action_step++;
}

/* Shrinks the leaping knight and slows it; once it falls, moves it toward the front with a sound. */
void knight_leap_rise(struct object *object)
{
	knight_shrink(object);
	object->x_speed -= PIXELS(1) / 16;
	object->z_speed -= PIXELS(1) / 16;
	if (object->z_speed >= 0)
		return;
	queue_sound(SOUND_THUD);
	object->y_speed = -PIXELS(1) / 2;
	object->attributes = OBJECT_PRIORITY_1;
	object->action_step++;
}

/* Shrinks the knight, slows it by its slowdown (entrance_slowdown) and pulls it down until it lands with
   a sound, then lets it fight. */
void knight_leap_land(struct object *object)
{
	knight_shrink(object);
	object->x_speed -= object->knight.entrance_slowdown;
	knight_fall_to_fight(object);
}

/* Starts the knight's blow, turned to its player. */
void knight_strike_start(struct object *object)
{
	object->animation = ANIMATION_RESTART | 16;
	object->action_step++;
	face_target(object);
}

/* On the blow's marked frame, gives the knight its attacking hit box. */
void knight_strike_hit(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_MARK))
		return;
	set_hit_box(object, knight_strike_hit_box);
	object->action_step++;
	knight_strike_end(object);
}

/* When the blow ends, gives the knight back its plain hit box and ends the action. */
void knight_strike_end(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_ENDED))
		return;
	set_hit_box(object, knight_body_box);
	object->state = ENEMY_THINK;
	object->timer = 0;
}
