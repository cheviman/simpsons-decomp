/**
 *    Name:        bosses/stage_7_boss_helper.c
 *    Description: the four helpers of stage 7's boss
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Runs one of stage 7's boss' four helpers by its state: waits, moves as the boss says, or throws. */
void stage_7_boss_helper_update(struct object *object)
{
	switch (object->state & 0x7Fu)
	{
	case STAGE_7_BOSS_HELPER_IDLE:
		stage_7_boss_helper_idle();
		return;
	case STAGE_7_BOSS_HELPER_MOVE:
	case STAGE_7_BOSS_HELPER_MOVE_2:
	case STAGE_7_BOSS_HELPER_MOVE_3:
	case STAGE_7_BOSS_HELPER_MOVE_4:
	case STAGE_7_BOSS_HELPER_MOVE_5:
	case STAGE_7_BOSS_HELPER_MOVE_6:
		stage_7_boss_helper_move(object);
		return;
	case STAGE_7_BOSS_HELPER_ATTACK:
		stage_7_boss_helper_attack(object);
		return;
	}
	unreachable();
}

/* Stage 7's boss' helper waiting (state 0): does nothing. */
void stage_7_boss_helper_idle(void)
{
}

/* Stage 7's boss' helper moving (states 1 to 6), by its step. */
void stage_7_boss_helper_move(struct object *object)
{
	switch (object->action & 0x7Fu)
	{
	case STAGE_7_BOSS_HELPER_START_MOVE:
		stage_7_boss_helper_start_move(object);
		return;
	case STAGE_7_BOSS_HELPER_MOVING:
		stage_7_boss_helper_moving(object);
		return;
	}
	unreachable();
}

/* Stage 7's boss' helper: starts its move at the state's speed. */
void stage_7_boss_helper_start_move(struct object *object)
{
	object->x_speed = stage_7_boss_helper_speeds[object->state - 1];
	object->stage_7_boss_helper.distance = 0u;
	object->stage_7_boss_helper.target &= 0xFFu;
	object->action++;
}

/* Stage 7's boss' helper: moves until it has gone the state's distance, then waits. */
void stage_7_boss_helper_moving(struct object *object)
{
	const uint16_t *distance = NULL;
	uint16_t distance_gone = 0;
	int16_t signed_distance = 0;
	uint32_t moved_distance = 0;

	distance = &stage_7_boss_helper_distances[object->state - 1];
	moved_distance = ((object->stage_7_boss_helper.distance << 8) | (object->stage_7_boss_helper.target >> 8)) + object->x_speed;
	object->stage_7_boss_helper.distance = moved_distance >> 8;
	object->stage_7_boss_helper.target = (object->stage_7_boss_helper.target & 0xFFu) | ((moved_distance & 0xFFu) << 8);
	signed_distance = ((moved_distance >> 8) & 0xFF00u) | (uint8_t)(moved_distance >> 8);
	distance_gone = signed_distance < 0 ? -signed_distance : signed_distance;
	if (distance_gone == *distance)
	{
		object->x_speed = 0;
		object->state = STAGE_7_BOSS_HELPER_IDLE;
		object->action = 0u;
	}
}

/* Stage 7's boss' helper throwing (state 7), by its step. */
void stage_7_boss_helper_attack(struct object *object)
{
	switch (object->action & 0x7Fu)
	{
	case STAGE_7_BOSS_HELPER_THROW_START:
		stage_7_boss_helper_throw_start(object);
		return;
	case STAGE_7_BOSS_HELPER_THROW_END:
		stage_7_boss_helper_throw_end(object);
		return;
	}
	unreachable();
}

/* The helper of stage 7's boss starts to throw, with a sound. */
void stage_7_boss_helper_throw_start(struct object *object)
{
	vector_queue_sound(SOUND_DOOR_OPENS);
	object->animation = (object->animation - 3u) | ANIMATION_RESTART;
	object->action++;
}

/* Stage 7's boss' helper: when the throw's animation ends, goes back to waiting. */
void stage_7_boss_helper_throw_end(struct object *object)
{
	if ((object->animation_flags & ANIMATION_ENDED) != 0u)
	{
		object->animation -= 0x7Du;
		object->state = STAGE_7_BOSS_HELPER_IDLE;
		object->action = 0u;
	}
}
