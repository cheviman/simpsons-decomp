/**
 *    Name:        bosses/stage_7_boss_helper.c
 *    Description: the four helpers of stage 7's boss
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Runs one of stage 7's boss' four helpers by its state: waits, moves as the boss says, or throws. */
uint16_t stage_7_boss_helper_update(struct object *object)
{
	uint16_t helper_states = 0;

	helper_states = stage_7_boss_helper_states_ADDRESS;
	switch ((int8_t)(uint8_t)((uint32_t)object->state << 1))
	{
	case 0:
		stage_7_boss_helper_idle();
		return helper_states;
	case 2:
	case 4:
	case 6:
	case 8:
	case 10:
	case 12:
		return stage_7_boss_helper_move(object);
	case 14:
		return stage_7_boss_helper_attack(object);
	}
	unreachable();
}

/* Stage 7's boss' helper waiting (state 0): does nothing. */
void stage_7_boss_helper_idle(void)
{
}

/* Stage 7's boss' helper moving (states 1 to 6), by its step. */
uint16_t stage_7_boss_helper_move(struct object *object)
{
	uint16_t action_handlers = 0;

	action_handlers = stage_7_boss_helper_move_actions_ADDRESS;
	switch ((int8_t)(uint8_t)((uint32_t)object->action << 1))
	{
	case 0:
		return stage_7_boss_helper_start_move(object);
	case 2:
		stage_7_boss_helper_moving(object);
		return action_handlers;
	}
	unreachable();
}

/* Stage 7's boss' helper: starts its move at the state's speed. */
uint16_t stage_7_boss_helper_start_move(struct object *object)
{
	uint16_t speed_table = 0;
	uint16_t move_speed = 0;

	speed_table = stage_7_boss_helper_speeds_ADDRESS;
	move_speed = stage_7_boss_helper_speeds[(int8_t)((uint8_t)((object->state - 1u) << 1)) / 2];
	object->x_speed = move_speed;
	object->stage_7_boss_helper.distance = 0u;
	object->stage_7_boss_helper.target &= 0xFFu;
	object->action++;
	return speed_table;
}

/* Stage 7's boss' helper: moves until it has gone the state's distance, then waits. */
void stage_7_boss_helper_moving(struct object *object)
{
	uint16_t distance = 0;
	uint16_t signed_distance = 0, distance_gone = 0;
	uint32_t moved_distance = 0;

	distance = stage_7_boss_helper_distances_ADDRESS + (int8_t)((object->state - 1u) << 1);
	moved_distance = (((uint32_t)object->stage_7_boss_helper.distance << 8) | (uint8_t)(object->stage_7_boss_helper.target >> 8u)) + object->x_speed;
	object->stage_7_boss_helper.distance = moved_distance >> 8;
	object->stage_7_boss_helper.target = (object->stage_7_boss_helper.target & 0xFFu) | ((moved_distance & 0xFFu) << 8u);
	signed_distance = ((uint32_t)((uint16_t)(moved_distance >> 8) >> 8) << 8) | (uint8_t)(moved_distance >> 8);
	distance_gone = signed_distance >> 15 ? 0u - signed_distance : signed_distance;
	if (distance_gone == HELPER_DISTANCE(distance))
	{
		object->x_speed = 0;
		object->state = 0u;
		object->action = 0u;
	}
	leftover_y = distance;
}

/* Stage 7's boss' helper throwing (state 7), by its step. */
uint16_t stage_7_boss_helper_attack(struct object *object)
{
	uint16_t action_handlers = 0;

	action_handlers = stage_7_boss_helper_attack_actions_ADDRESS;
	switch ((int8_t)(uint8_t)((uint32_t)object->action << 1))
	{
	case 0:
		stage_7_boss_helper_throw_start(object);
		return action_handlers;
	case 2:
		stage_7_boss_helper_throw_end(object);
		return action_handlers;
	}
	unreachable();
}

/* Stage 7's boss' helper: throws (sound 6000). */
void stage_7_boss_helper_throw_start(struct object *object)
{
	uint16_t command = 0;

	command = 0x6000u;
	vector_queue_sound(command);
	object->animation = (object->animation - 3u) | 0x80u;
	object->action++;
}

/* Stage 7's boss' helper: when the throw's animation ends, goes back to waiting. */
void stage_7_boss_helper_throw_end(struct object *object)
{
	if ((object->animation_flags & 1u) != 0u)
	{
		object->animation -= 0x7Du;
		object->state = 0u;
		object->action = 0u;
	}
}
