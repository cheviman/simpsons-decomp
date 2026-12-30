/**
 *    Name:        enemies/enemy_moves.c
 *    Description: the moves an enemy's behaviour picks while it thinks
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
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
	if ((uint8_t)object->enemy_class != ENEMY_CLASS_NONE)
	{
		enemy_pick_walk_animation_noting_direction(object);
		return;
	}
	enemy_face_target(object);
}

/* Faces the target; an enemy with walk animations by direction also picks its walk animation. */
void enemy_face_with_animation(struct object *object)
{
	if ((uint8_t)object->enemy_class != ENEMY_CLASS_NONE)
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

	angle = object->target_direction;
	if (object->enemy.way_round != 0u)
		angle += 0x60u;
	else
		angle -= 0x20u;
	set_speeds_from_direction(object, angle, 0x30u);
	object->y_speed = object->y_speed >> 1;
}

/* Move 13, taken before ground it cannot walk on: walks at an angle to its target, the other way round
   each time it is stopped, then a stretch straight on. */
void enemy_get_around(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case ENEMY_GET_AROUND_START:
		enemy_get_around_start(object);
		break;
	case ENEMY_GET_AROUND_STEP:
		enemy_get_around_step(object);
		break;
	case ENEMY_GO_STRAIGHT:
		enemy_go_straight(object);
		break;
	}
	if (object->action_step != ENEMY_GET_AROUND_START)
	{
		enemy_face_noting_direction(object);
		return;
	}
}

/* Walks for 96 frames, 3 tries, at an angle to its target to a random side. */
void enemy_get_around_start(struct object *object)
{
	if ((uint8_t)object->enemy_class == ENEMY_CLASS_NONE)
		object->animation = ANIMATION_RESTART | 1u;
	else
		enemy_restart_walk_animation(object);
	object->timer = 0x60u;
	object->enemy.count = 3u;
	if ((ram.random_number & 0x80u) == 0u)
		object->enemy.way_round = 0xFFu;
	else
		object->enemy.way_round = 0u;
	object->action_step++;
	enemy_aim_beside_target(object);
}

/* Aims again at the angle when the direction to its target changes, the other way round when stopped;
   after 3 stops goes straight for 16 frames; out of time, gives the target's side back. */
void enemy_get_around_step(struct object *object)
{
	struct object *target = NULL;

	if (--object->timer == 0u)
	{
		target = OBJECT(object->target);
		enemy_leave_side_if_holding(object, target);
		return;
	}
	if ((object->blocked & 0x80u) == 0u)
	{
		if (object->target_direction != object->enemy.aimed_direction)
		{
			enemy_aim_beside_target(object);
			return;
		}
		return;
	}
	if (--object->enemy.count != 0u)
	{
		object->enemy.way_round = ~object->enemy.way_round;
		enemy_aim_beside_target(object);
		return;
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
}

/* Goes on as it is while its timer runs. */
void enemy_go_straight(struct object *object)
{
	object->timer--;
}

/* Move 12: walks to a point 80 pixels to the side of its target, then at it once level with it in depth. */
void enemy_walk_to_target_side(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case ENEMY_WALK_START_IN_TURN:
		enemy_walk_start_in_turn(object);
		return;
	case ENEMY_WALK_TO_TARGET_SIDE_STEP:
		enemy_walk_to_target_side_step(object);
		return;
	}
	unreachable();
}

/* Every 8 frames aims at the point 80 pixels to the side of its target (at the target itself once level
   with it in depth); on another floor, walks its way and looks for a way up. */
void enemy_walk_to_target_side_step(struct object *object)
{
	struct object *target = NULL;
	int8_t side_offset = 0;

	enemy_face_with_animation(object);
	target = OBJECT(object->target);
	if (object->floor_z == target->floor_z)
	{
		if (object->target_dy >= 8u)
		{
			if (--object->timer != 0u)
			{
				if ((object->blocked & BLOCKED_EVERYWHERE) != 0u)
				{
					object->action = ENEMY_GET_AROUND;
					object->action_step = 0u;
				}
				return;
			}
			object->timer = 8u;
			side_offset = 0x50;
			if (object->target_direction < 0x40u || object->target_direction >= 0xC0u)
				side_offset = -side_offset;
			set_walk_speeds_from_direction(object, direction_to_beside(object, target, side_offset));
			if ((object->blocked & BLOCKED_EVERYWHERE) != 0u)
			{
				object->action = ENEMY_GET_AROUND;
				object->action_step = 0u;
			}
			return;
		}
		if (--object->timer != 0u)
		{
			if ((object->blocked & BLOCKED_EVERYWHERE) != 0u)
			{
				object->action = ENEMY_GET_AROUND;
				object->action_step = 0u;
			}
			return;
		}
		object->timer = 8u;
		set_walk_speeds_from_direction(object, direction_to(object, target));
		return;
	}
	object->blocked |= BLOCKED_BEFORE;
	set_walk_speeds_from_direction(object, object->target_direction);
	if ((object->blocked & BLOCKED_EVERYWHERE) != 0u)
	{
		object->action = ENEMY_GET_AROUND;
		object->action_step = 0u;
	}
}

/* Move 10: walks level with its target in depth, then toward it in x, stopping 32 pixels short, at 1
   pixel a frame. */
void enemy_line_up_near_target(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case ENEMY_LINE_UP_NEAR_START:
		enemy_line_up_near_start(object);
		return;
	case ENEMY_LINE_UP_NEAR_IN_DEPTH:
		enemy_line_up_near_in_depth(object);
		return;
	case ENEMY_LINE_UP_NEAR_IN_X:
		enemy_line_up_near_in_x(object);
		return;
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
	uint16_t target_dx = 0;

	enemy_face_with_animation(object);
	object->timer--;
	target_dx = object->target_dx;
	if (target_dx < 0x40u || (int8_t)(object->target_direction - 0x40u - object->enemy.side) < 0)
	{
		object->y_speed = 0;
		object->x_speed = 0x100;
		if ((object->enemy.side & 0x80u) != 0u)
			object->x_speed = -object->x_speed;
	}
	else
	{
		object->x_speed = 0;
		object->y_speed = 0x100;
		if ((object->target_direction & 0x80u) != 0u)
			object->y_speed = -object->y_speed;
	}
	if (object->target_dy < 3u)
		object->action_step++;
	if ((object->blocked & BLOCKED_EVERYWHERE) != 0u)
	{
		object->action = ENEMY_GET_AROUND;
		object->action_step = 0u;
	}
}

/* Walks toward its target in x at 1 pixel a frame until 32 pixels short, back a step when out of line in
   depth; close but on another floor, it walks at the target instead. */
void enemy_line_up_near_in_x(struct object *object)
{
	struct object *object_2 = NULL;

	enemy_face_with_animation(object);
	object->timer--;
	if (object->target_dx >= 0x20u)
	{
		object->y_speed = 0;
		object->x_speed = 0x100;
		if (object->target_direction >= 0x40u && object->target_direction < 0xC0u)
			object->x_speed = -object->x_speed;
	}
	else
		object->x_speed = 0;
	if (object->target_dy >= 3u)
	{
		object->action_step--;
		return;
	}
	if (object->target_dx < 0x20u)
	{
		object_2 = OBJECT(object->target);
		if (object->floor_z != object_2->floor_z)
		{
			object->action = ENEMY_WALK_TO_TARGET;
			object->action_step = 0u;
		}
	}
}

/* Move 0: walks straight at its target, aiming again every 8 frames, after a delay each enemy gets in
   turn. */
void enemy_walk_to_target(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case ENEMY_WALK_START_IN_TURN:
		enemy_walk_start_in_turn(object);
		return;
	case ENEMY_WALK_TO_TARGET_STEP:
		enemy_walk_to_target_step(object);
		return;
	case ENEMY_WALK_TO_TARGET_LINE_UP_START:
		enemy_line_up_start(object);
		return;
	case ENEMY_WALK_TO_TARGET_LINE_UP_IN_DEPTH:
		enemy_line_up_in_depth(object);
		return;
	case ENEMY_WALK_TO_TARGET_LINE_UP_IN_X:
		enemy_line_up_in_x(object);
		return;
	case ENEMY_WALK_TO_TARGET_KEEP_DISTANCE_START:
		enemy_keep_distance_start(object);
		return;
	case ENEMY_WALK_TO_TARGET_KEEP_DISTANCE_STEP:
		enemy_keep_distance_step(object);
		return;
	case ENEMY_WALK_TO_TARGET_KEEP_DISTANCE_BACK_OFF:
		enemy_keep_distance_back_off(object);
		return;
	case ENEMY_WALK_TO_TARGET_KEEP_DISTANCE_CLOSE_IN:
		enemy_keep_distance_close_in(object);
		return;
	case ENEMY_WALK_TO_TARGET_WAIT_START:
		enemy_wait_start(object);
		return;
	case ENEMY_WALK_TO_TARGET_WAIT_FOR_TARGET_TO_STAND:
	case ENEMY_WALK_TO_TARGET_WAIT_FOR_TARGET_TO_STAND_2:
		enemy_wait_for_target_to_stand(object);
		return;
	case ENEMY_WALK_TO_TARGET_BACK_OFF_START:
		enemy_back_off_start(object);
		return;
	case ENEMY_WALK_TO_TARGET_BACK_OFF_STEP:
		enemy_back_off_step(object);
		return;
	}
	unreachable();
}

/* Takes the next of the delays the enemies take in turn this frame and starts the walk animation. */
void enemy_walk_start_in_turn(struct object *object)
{
	ram.walk_delay_turn++;
	object->timer = ram.walk_delay_turn;
	object->animation = ANIMATION_RESTART | 1u;
	object->action_step++;
	if ((uint8_t)object->enemy_class != ENEMY_CLASS_NONE)
	{
		enemy_restart_walk_animation(object);
		return;
	}
	object->animation = ANIMATION_RESTART | 1u;
}

/* Every 8 frames aims at its target and walks that way, stopping within 32 pixels of it; on another
   floor, walks its way and looks for a way up. */
void enemy_walk_to_target_step(struct object *object)
{
	uint8_t angle = 0;
	struct object *target_player = NULL;

	enemy_face_with_animation(object);
	target_player = OBJECT(object->target);
	if (object->floor_z == target_player->floor_z)
	{
		if (object->target_dx < 0x20u)
		{
			if (object->target_dy < 0x20u)
			{
				object->x_speed = 0;
				object->y_speed = 0;
				return;
			}
		}
		if (--object->timer != 0u)
		{
			if ((object->blocked & BLOCKED_EVERYWHERE) != 0u)
			{
				object->action = ENEMY_GET_AROUND;
				object->action_step = 0u;
			}
			return;
		}
		object->timer = 8u;
		angle = direction_to(object, target_player);
	}
	else
	{
		object->blocked |= BLOCKED_BEFORE;
		angle = object->target_direction;
	}
	set_walk_speeds_from_direction(object, angle);
	if ((object->blocked & BLOCKED_EVERYWHERE) != 0u)
	{
		object->action = ENEMY_GET_AROUND;
		object->action_step = 0u;
	}
}

/* Move 1: walks level with its target in depth, then toward it in x until 16 pixels short, at the
   enemies' speed. */
void enemy_line_up_with_target(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case ENEMY_LINE_UP_START:
		enemy_line_up_start(object);
		return;
	case ENEMY_LINE_UP_IN_DEPTH:
		enemy_line_up_in_depth(object);
		return;
	case ENEMY_LINE_UP_WITH_TARGET_IN_X:
		enemy_line_up_in_x(object);
		return;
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
	uint16_t target_dx = 0;

	enemy_face_with_animation(object);
	object->timer--;
	target_dx = object->target_dx;
	if (target_dx < 0x20u || (int8_t)(object->target_direction - 0x40u - object->enemy.side) < 0)
	{
		object->y_speed = 0;
		object->x_speed = ram.enemy_walk_speed;
		if ((object->enemy.side & 0x80u) != 0u)
			object->x_speed = -object->x_speed;
	}
	else
	{
		object->x_speed = 0;
		object->y_speed = ram.enemy_walk_speed;
		if ((object->target_direction & 0x80u) != 0u)
			object->y_speed = -object->y_speed;
	}
	if (object->target_dy < 3u)
		object->action_step++;
	if ((object->blocked & BLOCKED_EVERYWHERE) != 0u)
	{
		object->action = ENEMY_GET_AROUND;
		object->action_step = 0u;
	}
}

/* Walks toward its target in x at the enemies' speed until 16 pixels short, back a step when out of line
   in depth; close but on another floor, it walks at the target instead. */
void enemy_line_up_in_x(struct object *object)
{
	enemy_face_with_animation(object);
	object->timer--;
	if (object->target_dx >= 0x10u)
	{
		object->y_speed = 0;
		object->x_speed = ram.enemy_walk_speed;
		if (object->target_direction >= 0x40u && object->target_direction < 0xC0u)
			object->x_speed = -object->x_speed;
	}
	else
		object->x_speed = 0;
	if (object->target_dy >= 3u)
	{
		object->action_step--;
		return;
	}
	if (object->target_dx < 0x10u)
	{
		if (object->floor_z != OBJECT(object->target)->floor_z)
		{
			object->action = ENEMY_WALK_TO_TARGET;
			object->action_step = 0u;
		}
	}
}

/* Move 2: keeps its distance from its target: backs off when it is too close, comes closer when it is
   far, and stands facing it in between. */
void enemy_keep_distance(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case ENEMY_KEEP_DISTANCE_START:
		enemy_keep_distance_start(object);
		return;
	case ENEMY_KEEP_DISTANCE_STEP:
		enemy_keep_distance_step(object);
		return;
	case ENEMY_KEEP_DISTANCE_BACK_OFF:
		enemy_keep_distance_back_off(object);
		return;
	case ENEMY_KEEP_DISTANCE_CLOSE_IN:
		enemy_keep_distance_close_in(object);
		return;
	}
	unreachable();
}

/* A long timer, the next step, and the walk animation. */
void enemy_keep_distance_start(struct object *object)
{
	object->timer = 0xFFu;
	object->action_step++;
	if ((uint8_t)object->enemy_class != ENEMY_CLASS_NONE)
	{
		enemy_restart_walk_animation(object);
		return;
	}
	object->animation = ANIMATION_RESTART | 1u;
}

/* Within 80 pixels in x and 32 in depth of its target, walks away from it; beyond 112 in x or 64 in
   depth, walks at it; in between, stands facing it. */
void enemy_keep_distance_step(struct object *object)
{
	enemy_face_with_animation(object);
	object->timer--;
	if (object->target_dx < 0x50u)
	{
		if (object->target_dy < 0x20u)
		{
			set_walk_speeds_from_direction(object, object->target_direction - 0x80u);
			object->animation = ANIMATION_RESTART | 1u;
			object->action_step++;
			return;
		}
	}
	if (object->target_dx >= 0x70u)
	{
		object->action_step++;
		set_walk_speeds_from_direction(object, object->target_direction);
		object->animation = ANIMATION_RESTART | 1u;
		object->action_step++;
		return;
	}
	if (object->target_dy >= 0x40u)
	{
		object->action_step++;
		set_walk_speeds_from_direction(object, object->target_direction);
		object->animation = ANIMATION_RESTART | 1u;
		object->action_step++;
		return;
	}
	if ((uint8_t)object->enemy_class != ENEMY_CLASS_NONE)
	{
		if ((object->target_direction & 0x80u) == 0u)
			object->animation = ANIMATION_RESTART | 0x14u;
		else
			object->animation = ANIMATION_RESTART | 6u;
	}
	else
		object->animation = ANIMATION_RESTART | 7u;
	object->x_speed = 0;
	object->y_speed = 0;
}

/* Walks away from its target until it is no longer too close, then looks again. */
void enemy_keep_distance_back_off(struct object *object)
{
	enemy_face_with_animation(object);
	if (object->target_dx >= 0x50u || object->target_dy >= 0x20u)
		object->action_step = 0u;
}

/* Walks at its target, aiming again every 16 frames, until it is no longer far, then looks again. */
void enemy_keep_distance_close_in(struct object *object)
{
	enemy_face_with_animation(object);
	if (object->target_dx >= 0x70u)
	{
		if ((ram.frame_count & 0xFu) == 0u)
			set_walk_speeds_from_direction(object, object->target_direction);
		return;
	}
	if (object->target_dy < 0x40u)
	{
		object->action_step = 0u;
		return;
	}
	if ((ram.frame_count & 0xFu) == 0u)
		set_walk_speeds_from_direction(object, object->target_direction);
}

/* Move 9: stands still while its target is down, stopped when off the screen. */
void enemy_wait_while_target_down(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case ENEMY_WAIT_WHILE_TARGET_DOWN_START:
		enemy_wait_start(object);
		break;
	case ENEMY_WAIT_WHILE_TARGET_DOWN_FOR_TARGET_TO_STAND:
		enemy_wait_for_target_to_stand(object);
		break;
	}
	if (!X_BETWEEN(object->x, PAST_LEFT(0), PAST_RIGHT(0)))
	{
		object->x_speed = 0;
		object->y_speed = 0;
	}
}

/* Move 3: backs away from its target for 32 frames, then stands while its target is down, stopped when
   off the screen. */
void enemy_back_off(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case ENEMY_BACK_OFF_START:
		enemy_back_off_start(object);
		break;
	case ENEMY_BACK_OFF_STEP:
		enemy_back_off_step(object);
		break;
	case ENEMY_BACK_OFF_WAIT_FOR_TARGET_TO_STAND:
		enemy_wait_for_target_to_stand(object);
		break;
	}
	if (!X_BETWEEN(object->x, PAST_LEFT(0), PAST_RIGHT(0)))
	{
		object->x_speed = 0;
		object->y_speed = 0;
	}
}

/* Walks away from its target at 1 pixel a frame for 32 frames, with the walk animation. */
void enemy_back_off_start(struct object *object)
{
	object->timer = 0x20u;
	set_speeds_from_direction(object, object->target_direction - 0x80u, 0x20u);
	object->action_step++;
	if ((uint8_t)object->enemy_class != ENEMY_CLASS_NONE)
	{
		enemy_restart_walk_animation(object);
		return;
	}
	object->animation = ANIMATION_RESTART | 1u;
}

/* When the 32 frames are up: stops and stands for 64 frames, in a pose by whether its target has life
   left. */
void enemy_back_off_step(struct object *object)
{
	if (--object->timer != 0u)
		return;
	if (OBJECT(object->target)->vitality != 0u)
	{
		object->animation = ANIMATION_RESTART;
		object->x_speed = 0;
		object->y_speed = 0;
		object->timer = 0x40u;
		object->action_step++;
		return;
	}
	if ((uint8_t)object->enemy_class == ENEMY_CLASS_NONE)
	{
		object->animation = ANIMATION_RESTART | 7u;
		object->x_speed = 0;
		object->y_speed = 0;
		object->timer = 0x40u;
		object->action_step++;
		return;
	}
	if ((int8_t)ram.frame_count < 0)
	{
		enemy_wait_start(object);
		return;
	}
	object->animation = ANIMATION_RESTART | 0x13u;
	object->x_speed = 0;
	object->y_speed = 0;
	object->timer = 0x40u;
	object->action_step++;
}

/* Stops and stands for 64 frames. */
void enemy_wait_start(struct object *object)
{
	object->animation = ANIMATION_RESTART | 7u;
	object->x_speed = 0;
	object->y_speed = 0;
	object->timer = 0x40u;
	object->action_step++;
}

/* Once its target is no longer down, comes at it again and ends the move. */
void enemy_wait_for_target_to_stand(struct object *object)
{
	struct object *target = NULL;

	target = OBJECT(object->target);
	if ((target->state & 0x80u) == 0u)
	{
		object->parameter = 0u;
		object->timer = 0u;
	}
}

/* Move 4: does nothing while its timer runs. */
void enemy_stand_still(void)
{
}

/* Move 5: walks toward its target in x for 64 frames. */
void enemy_step_toward_target(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case ENEMY_STEP_TOWARD_TARGET_START:
		enemy_step_toward_target_start(object);
		return;
	case ENEMY_STEP_TOWARD_TARGET_STEP:
		enemy_step_toward_target_step(object);
		return;
	}
	unreachable();
}

/* Walks toward its target in x at 3/4 of a pixel a frame for 64 frames, with the walk animation. */
void enemy_step_toward_target_start(struct object *object)
{
	object->animation = ANIMATION_RESTART | 7u;
	object->timer = 0x40u;
	object->x_speed = 0xC0;
	if (object->target_direction >= 0x40u && object->target_direction < 0xC0u)
		object->x_speed = -object->x_speed;
	object->y_speed = 0;
	object->action_step++;
	if ((uint8_t)object->enemy_class != ENEMY_CLASS_NONE)
	{
		enemy_restart_walk_animation(object);
		return;
	}
	object->animation = ANIMATION_RESTART | 1u;
}

/* Stops when the 64 frames are up. */
void enemy_step_toward_target_step(struct object *object)
{
	if (--object->timer == 0u)
		object->x_speed = 0;
}

/* Move 6: walks round its target at an angle to it, to a random side, turning the other way when
   stopped. */
void enemy_circle_target(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case ENEMY_CIRCLE_TARGET_START:
		enemy_circle_target_start(object);
		break;
	case ENEMY_CIRCLE_TARGET_STEP:
		enemy_circle_target_step(object);
		break;
	}
	if (object->action_step != ENEMY_CIRCLE_TARGET_START)
	{
		enemy_face_noting_direction(object);
		return;
	}
}

/* A long timer, a random side, the walk animation, and the walk at an angle to its target. */
void enemy_circle_target_start(struct object *object)
{
	if ((uint8_t)object->enemy_class == ENEMY_CLASS_NONE)
		object->animation = ANIMATION_RESTART | 1u;
	else
		enemy_restart_walk_animation(object);
	object->timer = 0xFFu;
	if ((ram.random_number & 0x80u) == 0u)
		object->enemy.way_round = 0xFFu;
	else
		object->enemy.way_round = 0u;
	object->action_step++;
	enemy_aim_beside_target(object);
}

/* Walks at an angle to its target, to one side or the other, at half speed in depth. */
void enemy_aim_beside_target(struct object *object)
{
	uint8_t angle = 0;

	angle = object->target_direction;
	if (object->enemy.way_round != 0u)
		angle += 0x50u;
	else
		angle -= 0x30u;
	set_walk_speeds_from_direction(object, angle);
	object->y_speed = object->y_speed >> 1;
}

/* Aims again when the direction to its target changes, the other way round when stopped. */
void enemy_circle_target_step(struct object *object)
{
	object->timer--;
	if ((object->blocked & 0x80u) != 0u)
	{
		object->enemy.way_round = ~object->enemy.way_round;
		enemy_aim_beside_target(object);
		return;
	}
	if (object->target_direction != object->enemy.aimed_direction)
	{
		enemy_aim_beside_target(object);
		return;
	}
}

/* Move 11: walks in short turning stretches, a random way round, resting a while after each run of them. */
void enemy_wander(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case ENEMY_WANDER_START:
		enemy_wander_start(object);
		return;
	case ENEMY_WANDER_WALK:
		enemy_wander_walk(object);
		return;
	case ENEMY_WANDER_REST:
		enemy_wander_rest(object);
		return;
	}
	unreachable();
}

/* Starts from the direction to its target, a random way round, 7 frames a stretch. */
void enemy_wander_start(struct object *object)
{
	object->timer = 7u;
	object->enemy_wander.wander_direction = object->target_direction;
	if ((ram.random_number & 0x80u) == 0u)
		object->enemy_wander.way_round = 0xFFu;
	else
		object->enemy_wander.way_round = 0u;
	object->action_step++;
	enemy_wander_turn(object);
}

/* Turns its heading one way or the other and walks that way. */
void enemy_wander_turn(struct object *object)
{
	object->animation = ANIMATION_RESTART | 1u;
	if (object->enemy_wander.way_round != 0u)
		object->enemy_wander.wander_direction += 0x50u;
	else
		object->enemy_wander.wander_direction -= 0x30u;
}

/* Walks its stretch (turning the other way when stopped), then stands for 72 frames. */
void enemy_wander_walk(struct object *object)
{
	if ((object->blocked & 0x80u) != 0u)
	{
		object->enemy_wander.way_round = ~object->enemy_wander.way_round;
		enemy_wander_turn(object);
		return;
	}
	if (--object->timer == 0u)
	{
		object->timer = 0x48u;
		object->x_speed = 0;
		object->y_speed = 0;
		object->animation = ANIMATION_RESTART | 6u;
		object->action_step++;
	}
}

/* Stands until its timer runs out, then turns and walks again. */
void enemy_wander_rest(struct object *object)
{
	if (--object->timer != 0u)
		return;
	object->timer = 7u;
	object->action_step--;
	enemy_wander_turn(object);
}

/* Move 7: runs at its target in x and slows down to a stop near it. */
void enemy_rush_at_target(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case ENEMY_RUSH_START:
		enemy_rush_start(object);
		return;
	case ENEMY_RUSH_STEP:
		enemy_rush_step(object);
		return;
	case ENEMY_RUSH_SLOW_DOWN:
		enemy_rush_slow_down(object);
		return;
	}
	unreachable();
}

/* The run animation, 2 pixels a frame toward its target in x, and the slowing down kept for later,
   facing it. */
void enemy_rush_start(struct object *object)
{
	object->animation = ANIMATION_RESTART | 0x10u;
	object->timer = 0x40u;
	object->y_speed = 0;
	object->x_speed = 0x200;
	object->enemy_rush.slow_down = -0x20;
	if (object->target_direction >= 0x40u && object->target_direction < 0xC0u)
	{
		object->x_speed = -object->x_speed;
		object->enemy_rush.slow_down = -object->enemy_rush.slow_down;
	}
	enemy_face_target(object);
	object->action_step++;
}

/* Once within 64 pixels of its target in x, slows down over 8 frames (40 at times when out of line in
   depth). */
void enemy_rush_step(struct object *object)
{
	object->timer--;
	if (object->target_dx > 0x40u)
		return;
	if (object->target_dy < 0x10u || (int8_t)ram.frame_count >= 0)
		object->timer = 8u;
	else
		object->timer = 0x28u;
	object->action_step++;
}

/* Slows down in its last 8 frames. */
void enemy_rush_slow_down(struct object *object)
{
	if (--object->timer < 8u)
		object->x_speed += object->enemy_rush.slow_down;
}

/* Move 8: walks level with its target in depth, then paces back and forth 4 times in front of it. */
void enemy_line_up_and_pace(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case ENEMY_LINE_UP_START:
		enemy_line_up_start(object);
		return;
	case ENEMY_LINE_UP_IN_DEPTH:
		enemy_line_up_in_depth(object);
		return;
	case ENEMY_PACE_START:
		enemy_pace_start(object);
		return;
	case ENEMY_PACE_STEP:
		enemy_pace_step(object);
		return;
	case ENEMY_PACE_END:
		enemy_pace_end(object);
		return;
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
	if (object->target_direction >= 0x40u && object->target_direction < 0xC0u)
		object->x_speed = -object->x_speed;
	object->action_step++;
}

/* Turns round every 32 frames, 4 times. */
void enemy_pace_step(struct object *object)
{
	enemy_face_with_animation(object);
	if (--object->timer == 0u)
	{
		object->timer = 0x20u;
		object->x_speed = -object->x_speed;
		if (--object->enemy.count == 0u)
			object->action_step++;
	}
}

/* Ends the move. */
void enemy_pace_end(struct object *object)
{
	object->timer = 0u;
}
