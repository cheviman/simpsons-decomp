/**
 *    Name:        enemies/enemy_moves.c
 *    Description: the moves an enemy's behaviour picks while it thinks
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Faces the target; an enemy with walk animations by direction also keeps the direction and picks its
   walk animation. */
void enemy_face_noting_direction(struct object *object)
{
	if ((uint8_t)object->enemy_class != 0u)
	{
		enemy_pick_walk_animation_noting_direction(object);
		return;
	}
	enemy_face_target(object);
}

/* Faces the target; an enemy with walk animations by direction also picks its walk animation. */
void enemy_face_with_animation(struct object *object)
{
	if ((uint8_t)object->enemy_class != 0u)
	{
		enemy_pick_walk_animation(object);
		return;
	}
	enemy_face_target(object);
}

/* Unused: moves the enemy at an angle to its target's direction, slower in depth. */
void unused_enemy_move_aside(struct object *object)
{
	uint8_t angle = 0;
	uint16_t heading = 0;

	angle = object->target_direction;
	if (object->enemy.way_round != 0u)
		angle += 0x60u;
	else
		angle -= 0x20u;
	heading = ((uint32_t)angle << 8) | 0x30u;
	set_speeds_from_direction(object, heading);
	object->y_speed = (int16_t)object->y_speed >> 1;
}

/* Move 13, taken before ground it cannot walk on: walks at an angle to its target, the other way round
   each time it is stopped, then a stretch straight on. */
uint16_t enemy_get_around(struct object *object, uint8_t step)
{
	uint16_t step_handlers = 0;

	step_handlers = enemy_get_around_steps_ADDRESS;
	switch ((int8_t)(uint8_t)((uint32_t)step << 1))
	{
	case 0:
		step_handlers = enemy_get_around_start(object, step_handlers);
		break;
	case 2:
		step_handlers = enemy_get_around_step(object, step_handlers);
		break;
	case 4:
		enemy_go_straight(object);
		break;
	}
	if (object->action_step != 0u)
	{
		enemy_face_noting_direction(object);
		return step_handlers;
	}
	return step_handlers;
}

/* Walks for 96 frames, 3 tries, at an angle to its target to a random side. */
uint16_t enemy_get_around_start(struct object *object, uint16_t step_handlers)
{
	if ((uint8_t)object->enemy_class == 0u)
		object->animation = 0x81u;
	else
		enemy_restart_walk_animation(object);
	object->timer = 0x60u;
	object->enemy.count = 3u;
	if ((int8_t)ram.random_number >= 0)
		object->enemy.way_round = 0xFFu;
	else
		object->enemy.way_round = 0u;
	object->action_step++;
	return enemy_aim_beside_target(object, step_handlers);
}

/* Aims again at the angle when the direction to its target changes, the other way round when stopped;
   after 3 stops goes straight for 16 frames; out of time, gives the target's side back. */
uint16_t enemy_get_around_step(struct object *object, uint16_t step_handlers)
{
	struct object *target = NULL;
	uint8_t timer = 0, count = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		target = OBJECT(object->target);
		enemy_leave_side_if_holding(object, target);
		return ADDRESS(target);
	}
	if ((int8_t)object->blocked >= 0)
	{
		if (object->target_direction != object->enemy.aimed_direction)
			return enemy_aim_beside_target(object, step_handlers);
		return step_handlers;
	}
	count = object->enemy.count;
	object->enemy.count = count - 1u;
	if (count != 1u)
	{
		object->enemy.way_round = ~object->enemy.way_round;
		return enemy_aim_beside_target(object, step_handlers);
	}
	object->timer = 0x10u;
	if ((object->blocked & 2u) != 0u)
	{
		object->x_speed = 0;
		object->y_speed = -0x100;
	}
	else
	{
		object->x_speed = 0x100;
		object->y_speed = 0;
	}
	object->action_step++;
	return step_handlers;
}

/* Goes on as it is while its timer runs. */
void enemy_go_straight(struct object *object)
{
	object->timer--;
}

/* Move 12: walks to a point 80 pixels to the side of its target, then at it once level with it in depth. */
uint16_t enemy_walk_to_target_side(struct object *object, uint8_t step)
{
	uint16_t step_handlers = 0;

	step_handlers = enemy_walk_to_target_side_steps_ADDRESS;
	switch ((int8_t)(uint8_t)((uint32_t)step << 1))
	{
	case 0:
		enemy_walk_start_in_turn(object);
		return step_handlers;
	case 2:
		return enemy_walk_to_target_side_step(object);
	}
	unreachable();
}

/* Every 8 frames aims at the point 80 pixels to the side of its target (at the target itself once level
   with it in depth); on another floor, walks its way and looks for a way up. */
uint16_t enemy_walk_to_target_side_step(struct object *object)
{
	uint8_t angle = 0, heading = 0, side_offset = 0;
	uint16_t direction = 0, target_address = 0;
	uint8_t timer = 0, timer_2 = 0;
	uint16_t floor_z = 0, target_dy = 0;

	enemy_face_with_animation(object);
	target_address = object->target;
	floor_z = object->floor_z;
	if (floor_z == OBJECT(target_address)->floor_z)
	{
		target_dy = object->target_dy;
		if (target_dy >= 8u)
		{
			timer = object->timer;
			object->timer = timer - 1u;
			if (timer != 1u)
			{
				if ((object->blocked & 8u) != 0u)
				{
					object->action = 0xDu;
					object->action_step = 0u;
				}
				return target_address;
			}
			object->timer = 8u;
			side_offset = 0x50u;
			if ((int8_t)(object->target_direction - 0x40u) < 0)
				side_offset = 0u - side_offset;
			direction = side_offset;
			direction = direction_to_beside(object, OBJECT(target_address), (uint8_t)direction);
			angle = (uint8_t)(direction >> 8);
			target_address = set_walk_speeds_from_direction(object, target_address, angle);
			if ((object->blocked & 8u) != 0u)
			{
				object->action = 0xDu;
				object->action_step = 0u;
			}
			return target_address;
		}
		timer_2 = object->timer;
		object->timer = timer_2 - 1u;
		if (timer_2 != 1u)
		{
			if ((object->blocked & 8u) != 0u)
			{
				object->action = 0xDu;
				object->action_step = 0u;
			}
			return target_address;
		}
		object->timer = 8u;
		direction = direction_to(object, OBJECT(target_address));
		heading = (uint8_t)(direction >> 8);
		return set_walk_speeds_from_direction(object, target_address, heading);
	}
	object->blocked |= 0x10u;
	angle = object->target_direction;
	target_address = set_walk_speeds_from_direction(object, target_address, angle);
	if ((object->blocked & 8u) != 0u)
	{
		object->action = 0xDu;
		object->action_step = 0u;
	}
	return target_address;
}

/* Move 10: walks level with its target in depth, then toward it in x, stopping 32 pixels short, at 1
   pixel a frame. */
uint16_t enemy_line_up_near_target(struct object *object, uint8_t step)
{
	uint16_t step_handlers = 0;

	step_handlers = enemy_line_up_near_target_steps_ADDRESS;
	switch ((int8_t)(uint8_t)((uint32_t)step << 1))
	{
	case 0:
		enemy_line_up_near_start(object);
		return step_handlers;
	case 2:
		enemy_line_up_near_in_depth(object);
		return step_handlers;
	case 4:
		return ADDRESS(enemy_line_up_near_in_x(object, OBJECT(step_handlers)));
	}
	unreachable();
}

/* A long timer, the next step, and the walk animation. */
void enemy_line_up_near_start(struct object *object)
{
	object->timer = 0xFFu;
	object->action_step++;
	enemy_restart_walk_animation(object);
}

/* Walks to its target's depth at 1 pixel a frame (sideways first when close in x), on to the next step
   once within 3. */
void enemy_line_up_near_in_depth(struct object *object)
{
	uint16_t target_dx = 0, target_dy = 0;

	enemy_face_with_animation(object);
	object->timer--;
	target_dx = object->target_dx;
	if (target_dx < 0x40u || (int8_t)(object->target_direction - 0x40u - object->enemy.side) < 0)
	{
		object->y_speed = 0;
		object->x_speed = 0x100;
		if ((int8_t)object->enemy.side < 0)
			object->x_speed = 0u - object->x_speed;
	}
	else
	{
		object->x_speed = 0;
		object->y_speed = 0x100;
		if ((int8_t)object->target_direction < 0)
			object->y_speed = 0u - object->y_speed;
	}
	target_dy = object->target_dy;
	if (target_dy < 3u)
		object->action_step++;
	if ((object->blocked & 8u) != 0u)
	{
		object->action = 0xDu;
		object->action_step = 0u;
	}
}

/* Walks toward its target in x at 1 pixel a frame until 32 pixels short, back a step when out of line in
   depth; close but on another floor, it walks at the target instead. */
struct object *enemy_line_up_near_in_x(struct object *object, struct object *object_2)
{
	enemy_face_with_animation(object);
	object->timer--;
	if (object->target_dx >= 0x20u)
	{
		object->y_speed = 0;
		object->x_speed = 0x100;
		if ((int8_t)(object->target_direction - 0x40u) >= 0)
			object->x_speed = 0u - object->x_speed;
	}
	else
		object->x_speed = 0;
	if (object->target_dy >= 3u)
	{
		object->action_step--;
		return object_2;
	}
	if (object->target_dx < 0x20u)
	{
		object_2 = OBJECT(object->target);
		if (object->floor_z != object_2->floor_z)
		{
			object->action = 0u;
			object->action_step = 0u;
		}
	}
	return object_2;
}

/* Move 0: walks straight at its target, aiming again every 8 frames, after a delay each enemy gets in
   turn. */
uint16_t enemy_walk_to_target(struct object *object, uint8_t step)
{
	uint16_t step_handlers = 0;

	step_handlers = enemy_walk_to_target_steps_ADDRESS;
	switch ((int8_t)(uint8_t)((uint32_t)step << 1))
	{
	case 0:
		enemy_walk_start_in_turn(object);
		return step_handlers;
	case 2:
		return ADDRESS(enemy_walk_to_target_step(object));
	case 4:
		enemy_line_up_start(object);
		return step_handlers;
	case 6:
		enemy_line_up_in_depth(object);
		return step_handlers;
	case 8:
		return enemy_line_up_in_x(object, OBJECT(step_handlers));
	case 10:
		enemy_keep_distance_start(object);
		return step_handlers;
	case 12:
		return enemy_keep_distance_step(object, step_handlers);
	case 14:
		enemy_keep_distance_back_off(object);
		return step_handlers;
	case 16:
		return enemy_keep_distance_close_in(object, step_handlers);
	case 18:
		enemy_wait_start(object);
		return step_handlers;
	case 20:
	case 26:
		return enemy_wait_for_target_to_stand(object);
	case 22:
		enemy_back_off_start(object);
		return step_handlers;
	case 24:
		return ADDRESS(enemy_back_off_step(object, OBJECT(step_handlers)));
	}
	unreachable();
}

/* Takes the next of the delays the enemies take in turn this frame and starts the walk animation. */
void enemy_walk_start_in_turn(struct object *object)
{
	ram.walk_delay_turn++;
	object->timer = ram.walk_delay_turn;
	object->animation = 0x81u;
	object->action_step++;
	if ((uint8_t)object->enemy_class != 0u)
	{
		enemy_restart_walk_animation(object);
		return;
	}
	object->animation = 0x81u;
}

/* Every 8 frames aims at its target and walks that way, stopping within 32 pixels of it; on another
   floor, walks its way and looks for a way up. */
struct object *enemy_walk_to_target_step(struct object *object)
{
	uint8_t angle = 0;
	uint16_t direction = 0;
	struct object *target_player = NULL;
	uint8_t timer = 0;
	uint16_t floor_z = 0, target_dx = 0, target_dy = 0;

	enemy_face_with_animation(object);
	target_player = OBJECT(object->target);
	floor_z = object->floor_z;
	if (floor_z == target_player->floor_z)
	{
		target_dx = object->target_dx;
		if (target_dx < 0x20u)
		{
			target_dy = object->target_dy;
			if (target_dy < 0x20u)
			{
				object->x_speed = 0;
				object->y_speed = 0;
				return target_player;
			}
		}
		timer = object->timer;
		object->timer = timer - 1u;
		if (timer != 1u)
		{
			if ((object->blocked & 8u) != 0u)
			{
				object->action = 0xDu;
				object->action_step = 0u;
			}
			return target_player;
		}
		object->timer = 8u;
		direction = direction_to(object, target_player);
		angle = (uint8_t)(direction >> 8);
	}
	else
	{
		object->blocked |= 0x10u;
		angle = object->target_direction;
	}
	target_player = OBJECT(set_walk_speeds_from_direction(object, ADDRESS(target_player), angle));
	if ((object->blocked & 8u) != 0u)
	{
		object->action = 0xDu;
		object->action_step = 0u;
	}
	return target_player;
}

/* Move 1: walks level with its target in depth, then toward it in x until 16 pixels short, at the
   enemies' speed. */
uint16_t enemy_line_up_with_target(struct object *object, uint8_t step)
{
	uint16_t step_handlers = 0;

	step_handlers = enemy_line_up_with_target_steps_ADDRESS;
	switch ((int8_t)(uint8_t)((uint32_t)step << 1))
	{
	case 0:
		enemy_line_up_start(object);
		return step_handlers;
	case 2:
		enemy_line_up_in_depth(object);
		return step_handlers;
	case 4:
		return enemy_line_up_in_x(object, OBJECT(step_handlers));
	}
	unreachable();
}

/* A long timer, the next step, and the walk animation. */
void enemy_line_up_start(struct object *object)
{
	object->timer = 0xFFu;
	object->action_step++;
	enemy_restart_walk_animation(object);
}

/* Walks to its target's depth at the enemies' speed (sideways first when close in x), on to the next
   step once within 3. */
void enemy_line_up_in_depth(struct object *object)
{
	uint16_t target_dx = 0, walk_speed_now = 0, depth_walk_speed = 0, target_dy = 0;

	enemy_face_with_animation(object);
	object->timer--;
	target_dx = object->target_dx;
	if (target_dx < 0x20u || (int8_t)(object->target_direction - 0x40u - object->enemy.side) < 0)
	{
		object->y_speed = 0;
		walk_speed_now = ram.enemy_walk_speed;
		object->x_speed = walk_speed_now;
		if ((int8_t)object->enemy.side < 0)
			object->x_speed = 0u - object->x_speed;
	}
	else
	{
		object->x_speed = 0;
		depth_walk_speed = ram.enemy_walk_speed;
		object->y_speed = depth_walk_speed;
		if ((int8_t)object->target_direction < 0)
			object->y_speed = 0u - object->y_speed;
	}
	target_dy = object->target_dy;
	if (target_dy < 3u)
		object->action_step++;
	if ((object->blocked & 8u) != 0u)
	{
		object->action = 0xDu;
		object->action_step = 0u;
	}
}

/* Walks toward its target in x at the enemies' speed until 16 pixels short, back a step when out of line
   in depth; close but on another floor, it walks at the target instead. */
uint16_t enemy_line_up_in_x(struct object *object, struct object *object_2)
{
	enemy_face_with_animation(object);
	object->timer--;
	if (object->target_dx >= 0x10u)
	{
		object->y_speed = 0;
		object->x_speed = ram.enemy_walk_speed;
		if ((int8_t)(object->target_direction - 0x40u) >= 0)
			object->x_speed = 0u - object->x_speed;
	}
	else
		object->x_speed = 0;
	if (object->target_dy >= 3u)
	{
		object->action_step--;
		return ADDRESS(object_2);
	}
	if (object->target_dx < 0x10u)
	{
		object_2 = OBJECT(object->target);
		if (object->floor_z != object_2->floor_z)
		{
			object->action = 0u;
			object->action_step = 0u;
		}
	}
	return ADDRESS(object_2);
}

/* Move 2: keeps its distance from its target: backs off when it is too close, comes closer when it is
   far, and stands facing it in between. */
uint16_t enemy_keep_distance(struct object *object, uint8_t step)
{
	uint16_t step_handlers = 0;

	step_handlers = enemy_keep_distance_steps_ADDRESS;
	switch ((int8_t)(uint8_t)((uint32_t)step << 1))
	{
	case 0:
		enemy_keep_distance_start(object);
		return step_handlers;
	case 2:
		return enemy_keep_distance_step(object, step_handlers);
	case 4:
		enemy_keep_distance_back_off(object);
		return step_handlers;
	case 6:
		return enemy_keep_distance_close_in(object, step_handlers);
	}
	unreachable();
}

/* A long timer, the next step, and the walk animation. */
void enemy_keep_distance_start(struct object *object)
{
	object->timer = 0xFFu;
	object->action_step++;
	if ((uint8_t)object->enemy_class != 0u)
	{
		enemy_restart_walk_animation(object);
		return;
	}
	object->animation = 0x81u;
}

/* Within 80 pixels in x and 32 in depth of its target, walks away from it; beyond 112 in x or 64 in
   depth, walks at it; in between, stands facing it. */
uint16_t enemy_keep_distance_step(struct object *object, uint16_t step_handlers)
{
	uint8_t angle = 0, animation = 0;
	uint16_t target_dx = 0, target_dy = 0, target_dx_2 = 0, target_dy_2 = 0;

	enemy_face_with_animation(object);
	object->timer--;
	target_dx = object->target_dx;
	if (target_dx < 0x50u)
	{
		target_dy = object->target_dy;
		if (target_dy < 0x20u)
		{
			angle = object->target_direction - 0x80u;
			step_handlers = set_walk_speeds_from_direction(object, step_handlers, angle);
			object->animation = 0x81u;
			object->action_step++;
			return step_handlers;
		}
	}
	target_dx_2 = object->target_dx;
	if (target_dx_2 >= 0x70u)
	{
		object->action_step++;
		angle = object->target_direction;
		step_handlers = set_walk_speeds_from_direction(object, step_handlers, angle);
		object->animation = 0x81u;
		object->action_step++;
		return step_handlers;
	}
	target_dy_2 = object->target_dy;
	if (target_dy_2 >= 0x40u)
	{
		object->action_step++;
		angle = object->target_direction;
		step_handlers = set_walk_speeds_from_direction(object, step_handlers, angle);
		object->animation = 0x81u;
		object->action_step++;
		return step_handlers;
	}
	if ((uint8_t)object->enemy_class != 0u)
	{
		if ((int8_t)object->target_direction >= 0)
			animation = 0x94u;
		else
			animation = 0x86u;
	}
	else
		animation = 0x87u;
	object->animation = animation;
	object->x_speed = 0;
	object->y_speed = 0;
	return step_handlers;
}

/* Walks away from its target until it is no longer too close, then looks again. */
void enemy_keep_distance_back_off(struct object *object)
{
	enemy_face_with_animation(object);
	if (object->target_dx >= 0x50u || object->target_dy >= 0x20u)
		object->action_step = 0u;
}

/* Walks at its target, aiming again every 16 frames, until it is no longer far, then looks again. */
uint16_t enemy_keep_distance_close_in(struct object *object, uint16_t step_handlers)
{
	uint8_t target_direction = 0;
	uint16_t target_dx = 0, target_dy = 0;

	enemy_face_with_animation(object);
	target_dx = object->target_dx;
	if (target_dx >= 0x70u)
	{
		if ((ram.frame_count & 0xFu) == 0u)
		{
			target_direction = object->target_direction;
			step_handlers = set_walk_speeds_from_direction(object, step_handlers, target_direction);
		}
		return step_handlers;
	}
	target_dy = object->target_dy;
	if (target_dy < 0x40u)
	{
		object->action_step = 0u;
		return step_handlers;
	}
	if ((ram.frame_count & 0xFu) == 0u)
	{
		target_direction = object->target_direction;
		step_handlers = set_walk_speeds_from_direction(object, step_handlers, target_direction);
	}
	return step_handlers;
}

/* Move 9: stands still while its target is down, stopped when off the screen. */
uint16_t enemy_wait_while_target_down(struct object *object, uint8_t step)
{
	uint16_t step_handlers = 0;

	step_handlers = enemy_wait_while_target_down_steps_ADDRESS;
	switch ((int8_t)(uint8_t)((uint32_t)step << 1))
	{
	case 0:
		enemy_wait_start(object);
		break;
	case 2:
		step_handlers = enemy_wait_for_target_to_stand(object);
		break;
	}
	if (!X_BETWEEN(object->x, PAST_LEFT(0), PAST_RIGHT(0)))
	{
		object->x_speed = 0;
		object->y_speed = 0;
	}
	return step_handlers;
}

/* Move 3: backs away from its target for 32 frames, then stands while its target is down, stopped when
   off the screen. */
uint16_t enemy_back_off(struct object *object, uint8_t step)
{
	uint16_t step_handlers = 0;

	step_handlers = enemy_back_off_steps_ADDRESS;
	switch ((int8_t)(uint8_t)((uint32_t)step << 1))
	{
	case 0:
		enemy_back_off_start(object);
		break;
	case 2:
		step_handlers = ADDRESS(enemy_back_off_step(object, OBJECT(step_handlers)));
		break;
	case 4:
		step_handlers = enemy_wait_for_target_to_stand(object);
		break;
	}
	if (!X_BETWEEN(object->x, PAST_LEFT(0), PAST_RIGHT(0)))
	{
		object->x_speed = 0;
		object->y_speed = 0;
	}
	return step_handlers;
}

/* Walks away from its target at 1 pixel a frame for 32 frames, with the walk animation. */
void enemy_back_off_start(struct object *object)
{
	uint16_t heading = 0;

	object->timer = 0x20u;
	heading = ((uint32_t)(uint8_t)(object->target_direction - 0x80u) << 8) | 0x20u;
	set_speeds_from_direction(object, heading);
	object->action_step++;
	if ((uint8_t)object->enemy_class != 0u)
	{
		enemy_restart_walk_animation(object);
		return;
	}
	object->animation = 0x81u;
}

/* When the 32 frames are up: stops and stands for 64 frames, in a pose by whether its target has life
   left. */
struct object *enemy_back_off_step(struct object *object, struct object *target)
{
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
		return target;
	target = OBJECT(object->target);
	if (target->vitality != 0u)
	{
		object->animation = 0x80u;
		object->x_speed = 0;
		object->y_speed = 0;
		object->timer = 0x40u;
		object->action_step++;
		return target;
	}
	if ((uint8_t)object->enemy_class == 0u)
	{
		object->animation = 0x87u;
		object->x_speed = 0;
		object->y_speed = 0;
		object->timer = 0x40u;
		object->action_step++;
		return target;
	}
	if ((int8_t)(uint8_t)ram.frame_count < 0)
	{
		enemy_wait_start(object);
		return target;
	}
	object->animation = 0x93u;
	object->x_speed = 0;
	object->y_speed = 0;
	object->timer = 0x40u;
	object->action_step++;
	return target;
}

/* Stops and stands for 64 frames. */
void enemy_wait_start(struct object *object)
{
	object->animation = 0x87u;
	object->x_speed = 0;
	object->y_speed = 0;
	object->timer = 0x40u;
	object->action_step++;
}

/* Once its target is no longer down, comes at it again and ends the move. */
uint16_t enemy_wait_for_target_to_stand(struct object *object)
{
	struct object *target = NULL;

	target = OBJECT(object->target);
	if ((int8_t)target->state >= 0)
	{
		object->parameter = 0u;
		object->timer = 0u;
	}
	return ADDRESS(target);
}

/* Move 4: does nothing while its timer runs. */
void enemy_stand_still(void)
{
}

/* Move 5: walks toward its target in x for 64 frames. */
uint16_t enemy_step_toward_target(struct object *object, uint8_t step)
{
	uint16_t step_handlers = 0;

	step_handlers = enemy_step_toward_target_steps_ADDRESS;
	switch ((int8_t)(uint8_t)((uint32_t)step << 1))
	{
	case 0:
		enemy_step_toward_target_start(object);
		return step_handlers;
	case 2:
		enemy_step_toward_target_step(object);
		return step_handlers;
	}
	unreachable();
}

/* Walks toward its target in x at 3/4 of a pixel a frame for 64 frames, with the walk animation. */
void enemy_step_toward_target_start(struct object *object)
{
	object->animation = 0x87u;
	object->timer = 0x40u;
	object->x_speed = 0xC0;
	if ((int8_t)(object->target_direction - 0x40u) >= 0)
		object->x_speed = 0u - object->x_speed;
	object->y_speed = 0;
	object->action_step++;
	if ((uint8_t)object->enemy_class != 0u)
	{
		enemy_restart_walk_animation(object);
		return;
	}
	object->animation = 0x81u;
}

/* Stops when the 64 frames are up. */
void enemy_step_toward_target_step(struct object *object)
{
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
		object->x_speed = 0;
}

/* Move 6: walks round its target at an angle to it, to a random side, turning the other way when
   stopped. */
uint16_t enemy_circle_target(struct object *object, uint8_t step)
{
	uint16_t step_handlers = 0;

	step_handlers = enemy_circle_target_steps_ADDRESS;
	switch ((int8_t)(uint8_t)((uint32_t)step << 1))
	{
	case 0:
		step_handlers = enemy_circle_target_start(object, step_handlers);
		break;
	case 2:
		step_handlers = enemy_circle_target_step(object, step_handlers);
		break;
	}
	if (object->action_step != 0u)
	{
		enemy_face_noting_direction(object);
		return step_handlers;
	}
	return step_handlers;
}

/* A long timer, a random side, the walk animation, and the walk at an angle to its target. */
uint16_t enemy_circle_target_start(struct object *object, uint16_t step_handlers)
{
	if ((uint8_t)object->enemy_class == 0u)
		object->animation = 0x81u;
	else
		enemy_restart_walk_animation(object);
	object->timer = 0xFFu;
	if ((int8_t)ram.random_number >= 0)
		object->enemy.way_round = 0xFFu;
	else
		object->enemy.way_round = 0u;
	object->action_step++;
	return enemy_aim_beside_target(object, step_handlers);
}

/* Walks at an angle to its target, to one side or the other, at half speed in depth. */
uint16_t enemy_aim_beside_target(struct object *object, uint16_t step_handlers)
{
	uint8_t angle = 0;

	angle = object->target_direction;
	if (object->enemy.way_round != 0u)
		angle += 0x50u;
	else
		angle -= 0x30u;
	step_handlers = set_walk_speeds_from_direction(object, step_handlers, angle);
	object->y_speed = (int16_t)object->y_speed >> 1;
	return step_handlers;
}

/* Aims again when the direction to its target changes, the other way round when stopped. */
uint16_t enemy_circle_target_step(struct object *object, uint16_t step_handlers)
{
	object->timer--;
	if ((int8_t)object->blocked < 0)
	{
		object->enemy.way_round = ~object->enemy.way_round;
		return enemy_aim_beside_target(object, step_handlers);
	}
	if (object->target_direction != object->enemy.aimed_direction)
		return enemy_aim_beside_target(object, step_handlers);
	return step_handlers;
}

/* Move 11: walks in short turning stretches, a random way round, resting a while after each run of them. */
uint16_t enemy_wander(struct object *object, uint8_t step)
{
	uint16_t step_handlers = 0;

	step_handlers = enemy_wander_steps_ADDRESS;
	switch ((int8_t)(uint8_t)((uint32_t)step << 1))
	{
	case 0:
		return enemy_wander_start(object, step_handlers);
	case 2:
		return enemy_wander_walk(object, step_handlers);
	case 4:
		return enemy_wander_rest(object, step_handlers);
	}
	unreachable();
}

/* Starts from the direction to its target, a random way round, 7 frames a stretch. */
uint16_t enemy_wander_start(struct object *object, uint16_t step_handlers)
{
	object->timer = 7u;
	object->enemy_wander.wander_direction = object->target_direction;
	if ((int8_t)ram.random_number >= 0)
		object->enemy_wander.way_round = 0xFFu;
	else
		object->enemy_wander.way_round = 0u;
	object->action_step++;
	return enemy_wander_turn(object, step_handlers);
}

/* Turns its heading one way or the other and walks that way. */
uint16_t enemy_wander_turn(struct object *object, uint16_t step_handlers)
{
	uint8_t angle = 0;

	object->animation = 0x81u;
	angle = object->enemy_wander.wander_direction;
	if (object->enemy_wander.way_round != 0u)
		angle += 0x50u;
	else
		angle -= 0x30u;
	object->enemy_wander.wander_direction = angle;
	return set_walk_speeds_from_direction(object, step_handlers, angle);
}

/* Walks its stretch (turning the other way when stopped), then stands for 72 frames. */
uint16_t enemy_wander_walk(struct object *object, uint16_t step_handlers)
{
	uint8_t timer = 0;

	if ((int8_t)object->blocked < 0)
	{
		object->enemy_wander.way_round = ~object->enemy_wander.way_round;
		return enemy_wander_turn(object, step_handlers);
	}
	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->timer = 0x48u;
		object->x_speed = 0;
		object->y_speed = 0;
		object->animation = 0x86u;
		object->action_step++;
	}
	return step_handlers;
}

/* Stands until its timer runs out, then turns and walks again. */
uint16_t enemy_wander_rest(struct object *object, uint16_t step_handlers)
{
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
		return step_handlers;
	object->timer = 7u;
	object->action_step--;
	return enemy_wander_turn(object, step_handlers);
}

/* Move 7: runs at its target in x and slows down to a stop near it. */
uint16_t enemy_rush_at_target(struct object *object, uint8_t step)
{
	uint16_t step_handlers = 0;

	step_handlers = enemy_rush_at_target_steps_ADDRESS;
	switch ((int8_t)(uint8_t)((uint32_t)step << 1))
	{
	case 0:
		enemy_rush_start(object);
		return step_handlers;
	case 2:
		enemy_rush_step(object);
		return step_handlers;
	case 4:
		enemy_rush_slow_down(object);
		return step_handlers;
	}
	unreachable();
}

/* The run animation, 2 pixels a frame toward its target in x, and the slowing down kept for later,
   facing it. */
void enemy_rush_start(struct object *object)
{
	object->animation = 0x90u;
	object->timer = 0x40u;
	object->y_speed = 0;
	object->x_speed = 0x200;
	object->enemy_rush.slow_down = -0x20;
	if ((int8_t)(object->target_direction - 0x40u) >= 0)
	{
		object->x_speed = 0u - object->x_speed;
		object->enemy_rush.slow_down = 0u - object->enemy_rush.slow_down;
	}
	enemy_face_target(object);
	object->action_step++;
}

/* Once within 64 pixels of its target in x, slows down over 8 frames (40 at times when out of line in
   depth). */
void enemy_rush_step(struct object *object)
{
	uint8_t timer = 0;
	uint16_t target_dx = 0, target_dy = 0;

	object->timer--;
	target_dx = object->target_dx;
	if (target_dx > 0x40u)
		return;
	target_dy = object->target_dy;
	if (target_dy < 0x10u || (int8_t)(uint8_t)ram.frame_count >= 0)
		timer = 8u;
	else
		timer = 0x28u;
	object->timer = timer;
	object->action_step++;
}

/* Slows down in its last 8 frames. */
void enemy_rush_slow_down(struct object *object)
{
	object->timer--;
	if (object->timer < 8u)
		object->x_speed += object->enemy_rush.slow_down;
}

/* Move 8: walks level with its target in depth, then paces back and forth 4 times in front of it. */
uint16_t enemy_line_up_and_pace(struct object *object, uint8_t step)
{
	uint16_t step_handlers = 0;

	step_handlers = enemy_line_up_and_pace_steps_ADDRESS;
	switch ((int8_t)(uint8_t)((uint32_t)step << 1))
	{
	case 0:
		enemy_line_up_start(object);
		return step_handlers;
	case 2:
		enemy_line_up_in_depth(object);
		return step_handlers;
	case 4:
		enemy_pace_start(object);
		return step_handlers;
	case 6:
		enemy_pace_step(object);
		return step_handlers;
	case 8:
		enemy_pace_end(object);
		return step_handlers;
	}
	unreachable();
}

/* Walks toward its target in x at 1 pixel a frame, 32 frames a way, 4 ways. */
void enemy_pace_start(struct object *object)
{
	enemy_face_with_animation(object);
	object->timer = 0x20u;
	object->enemy.count = 4u;
	object->y_speed = 0;
	object->x_speed = 0x100;
	if ((int8_t)(object->target_direction - 0x40u) >= 0)
		object->x_speed = 0u - object->x_speed;
	object->action_step++;
}

/* Turns round every 32 frames, 4 times. */
void enemy_pace_step(struct object *object)
{
	uint8_t timer = 0, count = 0;

	enemy_face_with_animation(object);
	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->timer = 0x20u;
		object->x_speed = 0u - object->x_speed;
		count = object->enemy.count;
		object->enemy.count = count - 1u;
		if (count == 1u)
			object->action_step++;
	}
}

/* Ends the move. */
void enemy_pace_end(struct object *object)
{
	object->timer = 0u;
}
