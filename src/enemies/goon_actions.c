/**
 *    Name:        enemies/goon_actions.c
 *    Description: the goons' strikes, jumps, grabs and throws
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Action 00: waits facing its target (longer with fewer players), then strikes (animation A4, hit box
   7BEE). */
uint16_t goon_wait_then_strike(struct object *object, uint8_t step)
{
	uint8_t step_2 = 0;
	uint16_t step_handlers = 0;

	step_2 = (uint8_t)step;
	step_handlers = goon_wait_then_strike_steps_ADDRESS;
	switch ((int8_t)(uint8_t)((uint32_t)step_2 << 1))
	{
	case 0:
		return goon_wait_for_target_on_floor(object);
	case 2:
		goon_wait_then_strike_swing(object);
		return step_handlers;
	case 4:
		goon_strike_hit(object);
		return step_handlers;
	case 6:
		goon_strike_recover(object);
		return step_handlers;
	case 8:
		goon_action_end(object);
		return step_handlers;
	}
	unreachable();
}

/* Action 01: waits facing its target, then strikes the other way (animation B2, hit box 7BEE). */
uint16_t goon_wait_then_strike_2(struct object *object, uint8_t step)
{
	uint8_t step_2 = 0;
	uint16_t step_handlers = 0;

	step_2 = (uint8_t)step;
	step_handlers = goon_wait_then_strike_2_steps_ADDRESS;
	switch ((int8_t)(uint8_t)((uint32_t)step_2 << 1))
	{
	case 0:
		return goon_wait_for_target_on_floor(object);
	case 2:
		goon_wait_then_strike_2_swing(object);
		return step_handlers;
	case 4:
		goon_strike_hit(object);
		return step_handlers;
	case 6:
		goon_strike_recover(object);
		return step_handlers;
	case 8:
		goon_action_end(object);
		return step_handlers;
	}
	unreachable();
}

/* Action 02: strikes at once (animation A5, hit box 7BFE). */
uint16_t goon_quick_strike(struct object *object, uint8_t step)
{
	uint8_t step_2 = 0;
	uint16_t step_handlers = 0;

	step_2 = (uint8_t)step;
	step_handlers = goon_quick_strike_steps_ADDRESS;
	switch ((int8_t)(uint8_t)((uint32_t)step_2 << 1))
	{
	case 0:
		goon_quick_strike_swing(object);
		return step_handlers;
	case 2:
		goon_quick_strike_hit(object);
		return step_handlers;
	case 4:
		goon_strike_recover(object);
		return step_handlers;
	case 6:
		goon_action_end(object);
		return step_handlers;
	}
	unreachable();
}

/* Action 03: strikes at once the other way (animation A3, hit box 7C06). */
uint16_t goon_quick_strike_2(struct object *object, uint8_t step)
{
	uint8_t step_2 = 0;
	uint16_t step_handlers = 0;

	step_2 = (uint8_t)step;
	step_handlers = goon_quick_strike_2_steps_ADDRESS;
	switch ((int8_t)(uint8_t)((uint32_t)step_2 << 1))
	{
	case 0:
		goon_quick_strike_2_swing(object);
		return step_handlers;
	case 2:
		goon_quick_strike_2_hit(object);
		return step_handlers;
	case 4:
		goon_strike_recover(object);
		return step_handlers;
	case 6:
		goon_action_end(object);
		return step_handlers;
	}
	unreachable();
}

/* Action 04: by a chance the game's rank gives, jumps at its target and comes down striking; else runs a
   little. */
uint16_t goon_jump_attack(struct object *object, uint8_t step)
{
	uint8_t step_2 = 0;
	uint16_t step_handlers = 0;

	step_2 = (uint8_t)step;
	step_handlers = goon_jump_attack_steps_ADDRESS;
	switch ((int8_t)(uint8_t)((uint32_t)step_2 << 1))
	{
	case 0:
		return goon_jump_or_run(object);
	case 2:
		goon_jump_attack_leap(object);
		return step_handlers;
	case 4:
		goon_jump_attack_fall(object);
		return step_handlers;
	case 6:
		goon_jump_attack_land(object);
		return step_handlers;
	case 8:
		goon_jump_attack_run_end(object);
		return step_handlers;
	}
	unreachable();
}

/* Action 05: by the rank's chance jumps straight up and comes down striking; else goes for a grab (no
   behaviour picks it). */
uint16_t goon_jump_up_or_grab(struct object *object, uint8_t step)
{
	uint8_t step_2 = 0;
	uint16_t step_handlers = 0;

	step_2 = (uint8_t)step;
	step_handlers = goon_jump_up_or_grab_steps_ADDRESS;
	switch ((int8_t)(uint8_t)((uint32_t)step_2 << 1))
	{
	case 0:
		return goon_jump_or_run(object);
	case 2:
		goon_jump_up_leap(object);
		return step_handlers;
	case 4:
		goon_jump_attack_fall(object);
		return step_handlers;
	case 6:
		goon_jump_attack_land(object);
		return step_handlers;
	}
	unreachable();
}

/* Action 1B: throws a bomb (animation 91). */
uint16_t bomb_goon_throw(struct object *object, uint8_t step)
{
	uint8_t step_2 = 0;
	uint16_t step_handlers = 0;

	step_2 = (uint8_t)step;
	step_handlers = bomb_goon_throw_steps_ADDRESS;
	switch ((int8_t)(uint8_t)((uint32_t)step_2 << 1))
	{
	case 0:
		bomb_goon_throw_start(object);
		return step_handlers;
	case 2:
		return ADDRESS(bomb_goon_throw_release(object, OBJECT(step_handlers)));
	case 4:
		armed_goon_action_end(object);
		return step_handlers;
	}
	unreachable();
}

/* Action 33: waits facing its target (shovel_goon_close_strike_waits_by_players), then strikes with the
   shovel (animation 92, hit box 7E8F). */
uint16_t shovel_goon_close_strike(struct object *object, uint8_t step)
{
	uint8_t step_2 = 0;
	uint16_t step_handlers = 0;

	step_2 = (uint8_t)step;
	step_handlers = shovel_goon_close_strike_steps_ADDRESS;
	switch ((int8_t)(uint8_t)((uint32_t)step_2 << 1))
	{
	case 0:
		return shovel_goon_wait_for_target(object);
	case 2:
		shovel_goon_close_swing(object);
		return step_handlers;
	case 4:
		shovel_goon_close_hit(object);
		return step_handlers;
	case 6:
		armed_goon_strike_recover(object);
		return step_handlers;
	case 8:
		armed_goon_action_end(object);
		return step_handlers;
	}
	unreachable();
}

/* Action 0F: walks up to its target and grabs it, holding and squeezing the player until it breaks free
   or is beaten. */
void goon_grab(struct object *object, uint8_t step, uint16_t *p_step_handlers, uint32_t *p_left_caller)
{
	uint8_t step_2 = 0;

	step_2 = (uint8_t)step;
	*p_step_handlers = goon_grab_steps_ADDRESS;
	switch ((int8_t)(uint8_t)((uint32_t)step_2 << 1))
	{
	case 0:
		*p_step_handlers = goon_grab_approach(object, *p_step_handlers);
		return;
	case 2:
		*p_step_handlers = ADDRESS(goon_grab_try(object));
		return;
	case 4:
		goon_grab_hold(object, p_step_handlers, p_left_caller);
		return;
	case 6:
		goon_grab_squeeze(object, p_step_handlers, p_left_caller);
		return;
	}
}

/* Action 18: with fewer than 3 players present keeps 48 to 80 away from its target for 64 frames, facing
   the way it moves. */
uint16_t goon_keep_distance(struct object *object, uint8_t step)
{
	uint8_t step_2 = 0;
	uint16_t step_handlers = 0;

	step_2 = (uint8_t)step;
	step_handlers = goon_keep_distance_steps_ADDRESS;
	switch ((int8_t)(uint8_t)((uint32_t)step_2 << 1))
	{
	case 0:
		goon_keep_distance_start(object);
		break;
	case 2:
		goon_keep_distance_check(object);
		break;
	case 4:
		goon_keep_distance_closing(object);
		break;
	case 6:
		goon_keep_distance_backing(object);
		break;
	}
	vector_face_direction(object);
	return step_handlers;
}

/* Action 06: throws its hat (animation AB), waits while it flies and catches it (animation AC). */
uint16_t hat_goon_throw_hat(struct object *object, uint8_t step)
{
	uint8_t step_2 = 0;
	uint16_t step_handlers = 0;

	step_2 = (uint8_t)step;
	step_handlers = hat_goon_throw_hat_steps_ADDRESS;
	switch ((int8_t)(uint8_t)((uint32_t)step_2 << 1))
	{
	case 0:
		hat_goon_throw_start(object);
		return step_handlers;
	case 2:
		return ADDRESS(hat_goon_throw_release(object, OBJECT(step_handlers)));
	case 4:
		return ADDRESS(hat_goon_throw_wait(object));
	case 6:
		hat_goon_throw_end(object);
		return step_handlers;
	}
	unreachable();
}

/* Action 11: strikes with the umbrella (animation A0, hit box 7EAF). */
uint16_t umbrella_goon_strike(struct object *object, uint8_t step)
{
	uint8_t step_2 = 0;
	uint16_t step_handlers = 0;

	step_2 = (uint8_t)step;
	step_handlers = umbrella_goon_strike_steps_ADDRESS;
	switch ((int8_t)(uint8_t)((uint32_t)step_2 << 1))
	{
	case 0:
		umbrella_goon_swing(object);
		return step_handlers;
	case 2:
		umbrella_goon_hit(object);
		return step_handlers;
	case 4:
		armed_goon_strike_recover(object);
		return step_handlers;
	case 6:
		armed_goon_action_end(object);
		return step_handlers;
	}
	unreachable();
}

/* Action 12: runs at its target with the umbrella out (hit box 7EB7) for a time by the distance. */
uint16_t umbrella_goon_charge(struct object *object, uint8_t step)
{
	uint8_t step_2 = 0;
	uint16_t step_handlers = 0;

	step_2 = (uint8_t)step;
	step_handlers = umbrella_goon_charge_steps_ADDRESS;
	switch ((int8_t)(uint8_t)((uint32_t)step_2 << 1))
	{
	case 0:
		umbrella_goon_charge_start(object);
		return step_handlers;
	case 2:
		umbrella_goon_charge_hit(object);
		return step_handlers;
	case 4:
		goon_run_through_end(object);
		return step_handlers;
	}
	unreachable();
}

/* Action 13: a long strike with the umbrella (animation 92, hit box 7EC7, held 16 frames), then
   animation A5. */
uint16_t umbrella_goon_long_strike(struct object *object, uint8_t step)
{
	uint8_t step_2 = 0;
	uint16_t step_handlers = 0;

	step_2 = (uint8_t)step;
	step_handlers = umbrella_goon_long_strike_steps_ADDRESS;
	switch ((int8_t)(uint8_t)((uint32_t)step_2 << 1))
	{
	case 0:
		umbrella_goon_long_swing(object);
		return step_handlers;
	case 2:
		umbrella_goon_long_hit(object);
		return step_handlers;
	case 4:
		umbrella_goon_long_recover(object);
		return step_handlers;
	case 6:
		umbrella_goon_long_end(object);
		return step_handlers;
	}
	unreachable();
}

/* Action 14: waits facing its target, then strikes with the shovel (animation A0, hit box 7E97). */
uint16_t shovel_goon_strike(struct object *object, uint8_t step)
{
	uint8_t step_2 = 0;
	uint16_t step_handlers = 0;

	step_2 = (uint8_t)step;
	step_handlers = shovel_goon_strike_steps_ADDRESS;
	switch ((int8_t)(uint8_t)((uint32_t)step_2 << 1))
	{
	case 0:
		return shovel_goon_wait_for_target(object);
	case 2:
		shovel_goon_swing(object);
		return step_handlers;
	case 4:
		shovel_goon_hit(object);
		return step_handlers;
	case 6:
		armed_goon_strike_recover(object);
		return step_handlers;
	case 8:
		armed_goon_action_end(object);
		return step_handlers;
	}
	unreachable();
}

/* Action 15: waits facing its target (shovel_goon_far_strike_waits_by_players), then the long shovel
   strike (animation 91, hit box 7E9F). */
uint16_t shovel_goon_far_strike(struct object *object, uint8_t step)
{
	uint8_t step_2 = 0;
	uint16_t step_handlers = 0;

	step_2 = (uint8_t)step;
	step_handlers = shovel_goon_far_strike_steps_ADDRESS;
	switch ((int8_t)(uint8_t)((uint32_t)step_2 << 1))
	{
	case 0:
		return shovel_goon_far_wait(object);
	case 2:
		shovel_goon_far_swing(object);
		return step_handlers;
	case 4:
		shovel_goon_far_hit(object);
		return step_handlers;
	case 6:
		armed_goon_strike_recover(object);
		return step_handlers;
	case 8:
		armed_goon_action_end(object);
		return step_handlers;
	}
	unreachable();
}

/* Action 3D: walks away from its target for 32 frames. */
uint16_t goon_back_off(struct object *object, uint8_t step)
{
	uint8_t step_2 = 0;
	uint16_t step_handlers = 0;

	step_2 = (uint8_t)step;
	step_handlers = goon_back_off_steps_ADDRESS;
	switch ((int8_t)(uint8_t)((uint32_t)step_2 << 1))
	{
	case 0:
		goon_back_off_start(object);
		return step_handlers;
	case 2:
		goon_back_off_walk(object);
		return step_handlers;
	}
	unreachable();
}

/* Action 07: strikes (animation A4, hit box 7EA7) and runs on through (no behaviour picks it). */
uint16_t goon_strike_and_run(struct object *object, uint8_t step)
{
	uint8_t step_2 = 0;
	uint16_t step_handlers = 0;

	step_2 = (uint8_t)step;
	step_handlers = goon_strike_and_run_steps_ADDRESS;
	switch ((int8_t)(uint8_t)((uint32_t)step_2 << 1))
	{
	case 0:
		goon_strike_and_run_swing(object);
		return step_handlers;
	case 2:
		goon_strike_and_run_hit(object);
		return step_handlers;
	case 4:
		goon_run_through_end(object);
		return step_handlers;
	}
	unreachable();
}

/* Action 16: strikes at once with the umbrella (animation 91, hit box 7EBF). */
uint16_t umbrella_goon_quick_strike(struct object *object, uint8_t step)
{
	uint8_t step_2 = 0;
	uint16_t step_handlers = 0;

	step_2 = (uint8_t)step;
	step_handlers = umbrella_goon_quick_strike_steps_ADDRESS;
	switch ((int8_t)(uint8_t)((uint32_t)step_2 << 1))
	{
	case 0:
		umbrella_goon_quick_swing(object);
		return step_handlers;
	case 2:
		umbrella_goon_quick_hit(object);
		return step_handlers;
	case 4:
		armed_goon_strike_recover(object);
		return step_handlers;
	case 6:
		armed_goon_action_end(object);
		return step_handlers;
	}
	unreachable();
}

/* Action 17: dashes at its target and, when close in line with it, strikes (animation B8, hit box 7C16). */
uint16_t goon_dash_strike(struct object *object, uint8_t step)
{
	uint8_t step_2 = 0;
	uint16_t step_handlers = 0;

	step_2 = (uint8_t)step;
	step_handlers = goon_dash_strike_steps_ADDRESS;
	switch ((int8_t)(uint8_t)((uint32_t)step_2 << 1))
	{
	case 0:
		goon_dash_start(object);
		return step_handlers;
	case 2:
		goon_dash_until_close(object);
		return step_handlers;
	case 4:
		goon_dash_strike_hit(object);
		return step_handlers;
	case 6:
		goon_strike_recover(object);
		return step_handlers;
	case 8:
		goon_action_end(object);
		return step_handlers;
	}
	unreachable();
}

/* Action 27: runs up to its target and, when close in line with it, strikes (animation B9, sound 4800,
   hit box 7C1E), then recovers (animation BA). */
uint16_t goon_approach_strike(struct object *object, uint8_t step)
{
	uint8_t step_2 = 0;
	uint16_t step_handlers = 0;

	step_2 = (uint8_t)step;
	step_handlers = goon_approach_strike_steps_ADDRESS;
	switch ((int8_t)(uint8_t)((uint32_t)step_2 << 1))
	{
	case 0:
		goon_dash_start(object);
		return step_handlers;
	case 2:
		goon_approach_until_close(object);
		return step_handlers;
	case 4:
		goon_approach_strike_hit(object);
		return step_handlers;
	case 6:
		goon_approach_strike_recover(object);
		return step_handlers;
	case 8:
		goon_strike_recover(object);
		return step_handlers;
	case 10:
		goon_action_end(object);
		return step_handlers;
	}
	unreachable();
}

/* Unused: a goon's action step that waits by the rank (unused_goon_waits_by_rank) with animation 86,
   facing its target. */
void unused_goon_wait_by_rank(struct object *object)
{
	object->timer = unused_goon_waits_by_rank[(int8_t)ram.rank];
	object->animation = 0x86u;
	object->action_step++;
	face_target(object);
}

/* Action 27, step 1: runs on until within 64 of its target in x (or its time is up); out of line (8 or
   more in y) gives up, else strikes with sound 4800. */
void goon_approach_until_close(struct object *object)
{
	uint16_t command = 0;
	uint8_t timer = 0;
	uint16_t target_dx = 0, target_dy = 0;

	target_dx = object->target_dx;
	if (target_dx >= 0x40u)
	{
		timer = object->timer;
		object->timer = timer - 1u;
		if (timer != 1u)
			return;
	}
	target_dy = object->target_dy;
	if (target_dy >= 8u)
	{
		object->state = 2u;
		object->timer = 0u;
		return;
	}
	object->animation = 0xB9u;
	command = 0x4800u;
	vector_queue_sound(command);
	object->timer = 0x20u;
	object->action_step++;
}

/* Action 27, step 2: at the animation's event its strike's hit box. */
void goon_approach_strike_hit(struct object *object)
{
	if ((object->animation_flags & 2u) == 0u)
		return;
	leftover_y = goon_approach_strike_hit_box_ADDRESS;
	vector_set_hit_box(object);
	object->action_step++;
}

/* Action 27, step 3: after its time stops (animation BA). */
void goon_approach_strike_recover(struct object *object)
{
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->x_speed = 0;
		object->animation = 0xBAu;
		object->action_step++;
	}
}

/* Action 3D, step 0: faces its target and walks away from it (animation 86) for 32 frames. */
void goon_back_off_start(struct object *object)
{
	face_target(object);
	object->animation = 0x86u;
	object->x_speed = 0x100;
	if ((int8_t)(object->target_direction - 0x40u) < 0)
		object->x_speed = 0u - object->x_speed;
	object->timer = 0x20u;
	object->action_step++;
	vector_face_direction(object);
}

/* Action 3D, step 1: done after its time. */
void goon_back_off_walk(struct object *object)
{
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
		return;
	object->state = 2u;
	object->timer = 0u;
}

/* Actions 17 and 27, step 0: runs at its target (animation 90) for up to 64 frames. */
void goon_dash_start(struct object *object)
{
	face_target(object);
	object->animation = 0x90u;
	object->x_speed = 0x200;
	if ((int8_t)(object->target_direction - 0x40u) >= 0)
		object->x_speed = 0u - object->x_speed;
	object->timer = 0x40u;
	object->action_step++;
	face_movement(object);
}

/* Unused: does nothing. */
void unused_goon_action_no_op(void)
{
}

/* Action 17, step 1: runs on until within 32 of its target in x (or its time is up), stops; out of line
   gives up, else strikes (animation B8). */
void goon_dash_until_close(struct object *object)
{
	uint8_t timer = 0;
	uint16_t target_dx = 0, target_dy = 0;

	target_dx = object->target_dx;
	if (target_dx < 0x20u)
	{
		object->x_speed = 0;
		target_dy = object->target_dy;
		if (target_dy >= 8u)
		{
			object->state = 2u;
			object->timer = 0u;
			return;
		}
		object->animation = 0xB8u;
		object->action_step++;
		return;
	}
	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
		return;
	object->x_speed = 0;
	target_dy = object->target_dy;
	if (target_dy >= 8u)
	{
		object->state = 2u;
		object->timer = 0u;
		return;
	}
	object->animation = 0xB8u;
	object->action_step++;
}

/* Action 17, step 2: at the animation's event its strike's hit box. */
void goon_dash_strike_hit(struct object *object)
{
	if ((object->animation_flags & 2u) == 0u)
		return;
	leftover_y = goon_dash_strike_hit_box_ADDRESS;
	vector_set_hit_box(object);
	object->action_step++;
}

/* Action 18, step 0: with 3 players or more present done at once; else faces its target, standing, for
   up to 64 frames. */
void goon_keep_distance_start(struct object *object)
{
	if (ram.stage_player_count >= 3u)
	{
		object->state = 2u;
		object->timer = 0u;
		return;
	}
	object->animation = 0x86u;
	face_target(object);
	object->timer = 0x40u;
	object->action_step++;
}

/* Action 18, step 1: within 48 of its target steps away, beyond 80 steps closer, between them stands. */
void goon_keep_distance_check(struct object *object)
{
	uint8_t speed = 0, speed_sign = 0;
	uint8_t timer = 0;
	uint16_t target_dx = 0, target_dx_2 = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->state = 2u;
		object->timer = 0u;
		return;
	}
	target_dx = object->target_dx;
	if (target_dx < 0x30u)
	{
		object->action_step++;
		if (object->target_direction >= 0x40u)
		{
			speed = 0x80u;
			speed_sign = 0u;
		}
		else
		{
			speed = 0x80u;
			speed_sign = 0xFFu;
		}
		object->x_speed = ((uint32_t)speed_sign << 8) | (speed & 0xFFu);
		object->action_step++;
		return;
	}
	target_dx_2 = object->target_dx;
	if (target_dx_2 < 0x50u)
	{
		object->x_speed = 0;
		object->y_speed = 0;
		return;
	}
	if (object->target_direction >= 0x40u)
	{
		speed = 0x80u;
		speed_sign = 0xFFu;
		object->x_speed = ((uint32_t)speed_sign << 8) | (speed & 0xFFu);
		object->action_step++;
		return;
	}
	speed = 0x80u;
	speed_sign = 0u;
	object->x_speed = ((uint32_t)speed_sign << 8) | (speed & 0xFFu);
	object->action_step++;
}

/* Action 18, step 2: stepping closer until within 48. */
void goon_keep_distance_closing(struct object *object)
{
	uint8_t timer = 0;
	uint16_t target_dx = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->state = 2u;
		object->timer = 0u;
		return;
	}
	target_dx = object->target_dx;
	if (target_dx < 0x30u)
		object->action_step = 1u;
}

/* Action 18, step 3: stepping away until 80 off. */
void goon_keep_distance_backing(struct object *object)
{
	uint8_t timer = 0;
	uint16_t target_dx = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->state = 2u;
		object->timer = 0u;
		return;
	}
	target_dx = object->target_dx;
	if (target_dx >= 0x50u)
		object->action_step = 1u;
}

/* Actions 00 and 01, step 0: facing its target; with the target on the floor stands for
   goon_strike_waits_by_players' wait, else for a frame. */
uint16_t goon_wait_for_target_on_floor(struct object *object)
{
	uint16_t strike_waits = 0;
	struct object *target_player = NULL;
	uint16_t z = 0;

	target_player = OBJECT(object->target);
	z = target_player->z;
	if (z != target_player->floor_z)
	{
		object->action_step++;
		object->timer = 1u;
		face_target(object);
		return ADDRESS(target_player);
	}
	object->animation = 0x86u;
	strike_waits = goon_strike_waits_by_players_ADDRESS;
	object->timer = goon_strike_waits_by_players[(int8_t)ram.player_count];
	object->action_step++;
	face_target(object);
	return strike_waits;
}

/* Action 00, step 1: after its wait strikes (animation A4) facing its target. */
void goon_wait_then_strike_swing(struct object *object)
{
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
		return;
	object->animation = 0xA4u;
	object->action_step++;
	face_target(object);
}

/* Actions 00 and 01, step 2: at the animation's event its strike's hit box (7BEE). */
void goon_strike_hit(struct object *object)
{
	if ((object->animation_flags & 2u) == 0u)
		return;
	leftover_y = goon_strike_hit_box_ADDRESS;
	vector_set_hit_box(object);
	object->action_step++;
}

/* A strike's end: back to its body's hit box (7BF6), done at the animation's end. */
void goon_strike_recover(struct object *object)
{
	leftover_y = goon_action_body_box_ADDRESS;
	vector_set_hit_box(object);
	object->action_step++;
	goon_action_end(object);
}

/* Done at the animation's end. */
void goon_action_end(struct object *object)
{
	if ((object->animation_flags & 1u) == 0u)
		return;
	object->state = 2u;
	object->timer = 0u;
}

/* Action 01, step 1: after its wait strikes (animation B2) facing its target. */
void goon_wait_then_strike_2_swing(struct object *object)
{
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
		return;
	object->animation = 0xB2u;
	object->action_step++;
	face_target(object);
}

/* Unused: a goon's action step that waits 4 with animation 86, facing its target. */
void unused_goon_short_wait(struct object *object)
{
	object->animation = 0x86u;
	object->timer = 4u;
	object->action_step++;
	face_target(object);
}

/* Action 02, step 0: strikes (animation A5) facing its target. */
void goon_quick_strike_swing(struct object *object)
{
	object->animation = 0xA5u;
	object->action_step++;
	face_target(object);
}

/* Action 02, step 1: at the animation's event its strike's hit box (7BFE). */
void goon_quick_strike_hit(struct object *object)
{
	if ((object->animation_flags & 2u) == 0u)
		return;
	leftover_y = goon_quick_strike_hit_box_ADDRESS;
	vector_set_hit_box(object);
	object->action_step++;
}

/* Action 03, step 0: strikes (animation A3) facing its target. */
void goon_quick_strike_2_swing(struct object *object)
{
	object->animation = 0xA3u;
	face_target(object);
	object->action_step++;
}

/* Action 03, step 1: at the animation's event its strike's hit box (7C06). */
void goon_quick_strike_2_hit(struct object *object)
{
	if ((object->animation_flags & 2u) == 0u)
		return;
	leftover_y = goon_quick_strike_2_hit_box_ADDRESS;
	vector_set_hit_box(object);
	object->action_step++;
}

/* Action 04, step 4: its short run done after its time. */
void goon_jump_attack_run_end(struct object *object)
{
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
		return;
	object->state = 2u;
	object->timer = 0u;
}

/* Actions 04 and 05, step 0: when goon_jump_attack_chances_by_rank's chance comes up crouches to jump
   (animation A6); else runs the way it faces for 16 frames (animation 90). */
uint16_t goon_jump_or_run(struct object *object)
{
	uint16_t jump_chances = 0;

	jump_chances = goon_jump_attack_chances_by_rank_ADDRESS;
	if (ram.random_number <= goon_jump_attack_chances_by_rank[(int8_t)ram.rank])
	{
		object->animation = 0xA6u;
		object->action_step++;
		face_target(object);
		return jump_chances;
	}
	object->animation = 0x90u;
	face_target(object);
	object->x_speed = 0x180;
	if ((object->attributes & 0x40u) != 0u)
		object->x_speed = 0u - object->x_speed;
	object->timer = 0x10u;
	object->action_step = 4u;
	return jump_chances;
}

/* Action 04, step 1: at the animation's end leaps forward (animation A7). */
void goon_jump_attack_leap(struct object *object)
{
	if ((object->animation_flags & 1u) == 0u)
		return;
	object->animation = 0xA7u;
	object->x_speed = 0x200;
	if ((object->attributes & 0x40u) != 0u)
		object->x_speed = 0u - object->x_speed;
	object->z_speed = 0x400;
	object->action_step++;
}

/* Actions 04 and 05, step 2: falls (gravity 40) with its strike's hit box (7C0E) from the animation's
   event; near the floor lands (animation A8) with its body's. */
void goon_jump_attack_fall(struct object *object)
{
	uint16_t z_speed = 0;

	if ((uint16_t)(object->z - object->floor_z) >= 4u)
	{
		if ((object->animation_flags & 2u) != 0u)
		{
			leftover_y = goon_jump_attack_fall_box_ADDRESS;
			vector_set_hit_box(object);
		}
	}
	else
	{
		object->animation = 0xA8u;
		leftover_y = goon_action_body_box_ADDRESS;
		vector_set_hit_box(object);
		object->action_step++;
	}
	z_speed = object->z_speed - 0x40u;
	goon_jump_attack_settle(object, z_speed);
}

/* Actions 04 and 05, step 3: comes down the rest of the way (gravity 10). */
void goon_jump_attack_land(struct object *object)
{
	uint16_t z_speed = 0;

	z_speed = object->z_speed - 0x10u;
	goon_jump_attack_settle(object, z_speed);
}

/* Takes the new z speed and moves; on the floor, animation A8 and done. */
void goon_jump_attack_settle(struct object *object, uint16_t z_speed)
{
	uint32_t landed = 0;

	object->z_speed = z_speed;
	landed = vector_check_landing(object);
	if (landed == 0u)
		return;
	object->animation = 0xA8u;
	object->state = 2u;
	object->timer = 0u;
}

/* Action 05, step 1: at the animation's end leaps straight up (animation A7). */
void goon_jump_up_leap(struct object *object)
{
	if (object->animation_flags & 1u)
	{
		object->animation = 0xA7u;
		object->z_speed = 0x400;
		object->action_step++;
	}
}

/* Action 0F, step 0: when not_behind_target has bit 7 strikes at once instead (action 02); with its
   target down or already held gives up; else walks at it for up to 64 frames. */
uint16_t goon_grab_approach(struct object *object, uint16_t step_handlers)
{
	uint8_t angle = 0;
	uint16_t direction = 0, heading = 0;
	struct object *target_player = NULL;

	if ((int8_t)object->goon.not_behind_target < 0)
	{
		object->action = 2u;
		object->action_step = 0u;
		goon_quick_strike_swing(object);
		return step_handlers;
	}
	target_player = OBJECT(object->target);
	if ((int8_t)target_player->state < 0 || target_player->player.hold_presses != 0u)
	{
		object->state = 2u;
		object->timer = 0u;
		return ADDRESS(target_player);
	}
	face_target(object);
	object->timer = 0x40u;
	direction = vector_direction_to(object, target_player);
	angle = (uint8_t)(direction >> 8);
	heading = ((uint32_t)angle << 8) | 0x30u;
	vector_set_speed_by_direction(object, heading);
	object->action_step++;
	enemy_restart_walk_animation(object);
	return ADDRESS(target_player);
}

/* Action 0F, step 1: touching its target, close and both on the floor: grabs the player (its holder,
   hold_presses, hit and the hit flag), takes its place and shows the animation of holding that player's
   character (goon_hold_animations); else keeps walking at it until its time is up. */
struct object *goon_grab_try(struct object *object)
{
	uint8_t angle = 0, floor_high = 0, floor_low = 0;
	uint16_t direction = 0, heading = 0;
	struct object *target_player = NULL;
	uint8_t target_player_bits = 0;
	uint8_t timer = 0;
	uint16_t target_dx = 0, target_dy = 0, floor_z = 0, player_x = 0, player_y = 0;

	target_player = OBJECT(object->target);
	if ((object->flags & 0x20u) != 0u)
	{
		if (target_player->player.blink_frames != 0u || target_player->player.hold_presses != 0u)
		{
			object->x_speed = 0;
			object->y_speed = 0;
			object->action = 2u;
			object->action_step = 0u;
			return target_player;
		}
		if (ADDRESS(target_player) == object->hit_by)
		{
			target_dx = object->target_dx;
			if (target_dx < 8u)
			{
				target_dy = object->target_dy;
				if (target_dy < 4u)
				{
					floor_z = target_player->floor_z;
					floor_high = (uint8_t)(floor_z >> 8);
					floor_low = (uint8_t)floor_z;
					if ((uint16_t)(((uint32_t)floor_high << 8) | floor_low) == target_player->z && (uint16_t)(((uint32_t)floor_high << 8) | floor_low) == object->floor_z)
					{
						vector_enemy_leave_side(object, target_player);
						target_player->player.holder = ADDRESS(object);
						target_player->player.hold_presses = 0xCu;
						target_player->flags |= 0x20u;
						target_player->hit = 3u;
						object->x_speed = 0;
						object->y_speed = 0;
						player_x = target_player->x;
						object->x = player_x;
						player_y = target_player->y;
						object->y = player_y;
						ram.grab_facing = target_player->attributes & 0x40u;
						object->attributes = (object->attributes & 0xBFu) | ram.grab_facing;
						target_player_bits = target_player->shadow_player & 0x70u;
						object->points = (object->points & 0x8Fu) | target_player_bits;
						object->animation = goon_hold_animations[(((target_player->shadow_player >> 1) >> 1) >> 1) >> 1] | 0x80u;
						object->action_step++;
						leftover_y = goon_hold_animations_ADDRESS;
						return target_player;
					}
				}
			}
		}
	}
	if ((int8_t)target_player->state < 0)
	{
		object->state = 2u;
		object->timer = 0u;
		return target_player;
	}
	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->state = 2u;
		object->timer = 0u;
		return target_player;
	}
	direction = vector_direction_to(object, target_player);
	angle = (uint8_t)(direction >> 8);
	heading = ((uint32_t)angle << 8) | 0x30u;
	vector_set_speed_by_direction(object, heading);
	vector_choose_walk_animation(object);
	return target_player;
}

/* Action 0F, step 2: holds the player; the player breaking free leaves the goon 2 health less and hurt
   (reaction 2 or 3 by chance); the player beaten, done; on its turn squeezes (the next animation). */
void goon_grab_hold(struct object *object, uint16_t *p_target_player, uint32_t *p_left_caller)
{
	uint8_t vitality = 0;

	object->attack = 0u;
	*p_target_player = object->target;
	if (OBJECT(*p_target_player)->player.hold_presses == 0u)
	{
		vitality = object->vitality - 2u;
		object->vitality = vitality;
		if ((int8_t)vitality < 0)
			object->vitality = 0u;
		object->attack = 0u;
		object->flags = 0x88u;
		object->state = 4u;
		object->action = (ram.random_number & 1u) + 2u;
		object->action_step = 0u;
		vector_enemy_react(object, p_target_player, p_left_caller);
		return;
	}
	if (OBJECT(*p_target_player)->vitality == 0u)
	{
		object->state = 2u;
		object->timer = 0u;
	}
	else if (object->goon.squeeze_step == 2u)
	{
		object->goon.squeeze_step++;
		leftover_y = goon_hold_animations_ADDRESS;
		object->animation = (goon_hold_animations[(((OBJECT(*p_target_player)->shadow_player >> 1) >> 1) >> 1) >> 1] + 1u) | 0x80u;
		object->action_step = 3u;
	}
}

/* Action 0F, step 3: at the squeeze's end goes back to holding. */
void goon_grab_squeeze(struct object *object, uint16_t *p_step_handlers, uint32_t *p_left_caller)
{
	if (object->animation_flags & 1u)
	{
		object->goon.squeeze_step = 1u;
		object->action_step--;
	}
	goon_grab_hold(object, p_step_handlers, p_left_caller);
}

/* Action 1B, step 0: winds up (animation 91) facing its target. */
void bomb_goon_throw_start(struct object *object)
{
	object->animation = 0x91u;
	face_target(object);
	object->action_step++;
}

/* Action 1B, step 1: at the animation's event throws a bomb forward. */
struct object *bomb_goon_throw_release(struct object *object, struct object *bomb)
{
	uint32_t child_placed = 0;
	uint16_t child_object = 0;

	if ((object->animation_flags & 2u) == 0u)
		return bomb;
	object->action_step++;
	leftover_y = bomb_goon_throw_release_child_ADDRESS;
	child_object = bomb_goon_throw_release_child_ADDRESS;
	spawn_list_2_child(object, child_object, &bomb, &child_placed);
	if (child_placed)
	{
		bomb->x_speed = 0x300;
		if ((object->attributes & 0x40u) != 0u)
			bomb->x_speed = 0u - bomb->x_speed;
	}
	return bomb;
}

/* Actions 14 and 33, step 0: facing its target; with the target on the floor stands (animation 80) for
   shovel_goon_close_strike_waits_by_players' wait, else a frame. */
uint16_t shovel_goon_wait_for_target(struct object *object)
{
	uint16_t strike_waits = 0;
	struct object *target_player = NULL;
	uint16_t z = 0;

	target_player = OBJECT(object->target);
	z = target_player->z;
	if (z != target_player->floor_z)
	{
		object->action_step++;
		object->timer = 1u;
		face_target(object);
		return ADDRESS(target_player);
	}
	object->animation = 0x80u;
	strike_waits = shovel_goon_close_strike_waits_by_players_ADDRESS;
	object->timer = shovel_goon_close_strike_waits_by_players[(int8_t)ram.player_count];
	object->action_step++;
	face_target(object);
	return strike_waits;
}

/* Action 33, step 1: after its wait strikes (animation 92). */
void shovel_goon_close_swing(struct object *object)
{
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
		return;
	object->animation = 0x92u;
	object->action_step++;
	face_target(object);
}

/* Action 33, step 2: at the animation's event the shovel's hit box (7E8F). */
void shovel_goon_close_hit(struct object *object)
{
	if ((object->animation_flags & 2u) == 0u)
		return;
	leftover_y = shovel_goon_close_hit_box_ADDRESS;
	vector_set_hit_box(object);
	object->action_step++;
}

/* Action 15, step 0: stands (animation 80) facing its target for
   shovel_goon_far_strike_waits_by_players' wait. */
uint16_t shovel_goon_far_wait(struct object *object)
{
	uint16_t strike_waits = 0;

	object->animation = 0x80u;
	strike_waits = shovel_goon_far_strike_waits_by_players_ADDRESS;
	object->timer = shovel_goon_far_strike_waits_by_players[(int8_t)ram.player_count];
	object->action_step++;
	face_target(object);
	return strike_waits;
}

/* Action 15, step 1: after its wait strikes (animation 91). */
void shovel_goon_far_swing(struct object *object)
{
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->animation = 0x91u;
		object->action_step++;
	}
}

/* Action 15, step 2: at the animation's event the long shovel's hit box (7E9F). */
void shovel_goon_far_hit(struct object *object)
{
	if ((object->animation_flags & 2u) == 0u)
		return;
	leftover_y = shovel_goon_far_hit_box_ADDRESS;
	vector_set_hit_box(object);
	object->action_step++;
}

/* An armed goon's strike's end: back to its body's hit box (7E87), done at the animation's end. */
void armed_goon_strike_recover(struct object *object)
{
	leftover_y = armed_goon_body_box_ADDRESS;
	vector_set_hit_box(object);
	object->action_step++;
	armed_goon_action_end(object);
}

/* Done at the animation's end. */
void armed_goon_action_end(struct object *object)
{
	if ((object->animation_flags & 1u) == 0u)
		return;
	object->state = 2u;
	object->timer = 0u;
}

/* Action 14, step 1: after its wait strikes (animation A0). */
void shovel_goon_swing(struct object *object)
{
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
		return;
	object->animation = 0xA0u;
	object->action_step++;
	face_target(object);
}

/* Action 14, step 2: at the animation's event the shovel's hit box (7E97). */
void shovel_goon_hit(struct object *object)
{
	if ((object->animation_flags & 2u) == 0u)
		return;
	leftover_y = shovel_goon_hit_box_ADDRESS;
	vector_set_hit_box(object);
	object->action_step++;
}

/* Action 16, step 0: strikes (animation 91) facing its target. */
void umbrella_goon_quick_swing(struct object *object)
{
	object->animation = 0x91u;
	face_target(object);
	object->action_step++;
}

/* Action 16, step 1: at the animation's event the umbrella's hit box (7EBF). */
void umbrella_goon_quick_hit(struct object *object)
{
	if ((object->animation_flags & 2u) == 0u)
		return;
	leftover_y = umbrella_goon_quick_hit_box_ADDRESS;
	vector_set_hit_box(object);
	object->action_step++;
}

/* Action 13, step 0: strikes (animation 92) facing its target. */
void umbrella_goon_long_swing(struct object *object)
{
	object->animation = 0x92u;
	face_target(object);
	object->action_step++;
}

/* Action 13, step 1: at the animation's event the umbrella's hit box (7EC7), held for 16 frames. */
void umbrella_goon_long_hit(struct object *object)
{
	if ((object->animation_flags & 2u) == 0u)
		return;
	leftover_y = umbrella_goon_long_hit_box_ADDRESS;
	vector_set_hit_box(object);
	object->timer = 0x10u;
	object->action_step++;
}

/* Action 13, step 2: after its time back to its body's hit box, animation A5. */
void umbrella_goon_long_recover(struct object *object)
{
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
		return;
	leftover_y = armed_goon_body_box_ADDRESS;
	vector_set_hit_box(object);
	object->animation = 0xA5u;
	object->action_step++;
}

/* Action 13, step 3: done. */
void umbrella_goon_long_end(struct object *object)
{
	object->state = 2u;
	object->timer = 0u;
}

/* Action 11, step 0: strikes (animation A0) facing its target. */
void umbrella_goon_swing(struct object *object)
{
	object->animation = 0xA0u;
	face_target(object);
	object->action_step++;
}

/* Action 11, step 1: at the animation's event the umbrella's hit box (7EAF). */
void umbrella_goon_hit(struct object *object)
{
	if ((object->animation_flags & 2u) == 0u)
		return;
	leftover_y = umbrella_goon_hit_box_ADDRESS;
	vector_set_hit_box(object);
	object->action_step++;
}

/* Action 12, step 0: faces its target and starts running (animation 90) for 8 frames. */
void umbrella_goon_charge_start(struct object *object)
{
	face_target(object);
	object->animation = 0x90u;
	object->timer = 8u;
	object->action_step++;
}

/* Action 12, step 1: after 8 frames puts the umbrella's hit box (7EB7) out and runs through. */
void umbrella_goon_charge_hit(struct object *object)
{
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
		return;
	leftover_y = umbrella_goon_charge_hit_box_ADDRESS;
	vector_set_hit_box(object);
	goon_run_through(object);
}

/* Runs on the way it faces for 8 frames plus an eighth of the x distance to its target. */
void goon_run_through(struct object *object)
{
	object->timer = ((((uint8_t)object->target_dx >> 1) >> 1) >> 1) + 8u;
	object->y_speed = 0;
	object->x_speed = 0x200;
	if ((object->attributes & 0x40u) != 0u)
		object->x_speed = 0u - object->x_speed;
	object->action_step++;
}

/* After its run back to its body's hit box, done. */
void goon_run_through_end(struct object *object)
{
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
		return;
	leftover_y = armed_goon_body_box_ADDRESS;
	vector_set_hit_box(object);
	object->state = 2u;
	object->timer = 0u;
}

/* Action 07, step 0: strikes (animation A4) facing its target. */
void goon_strike_and_run_swing(struct object *object)
{
	face_target(object);
	object->animation = 0xA4u;
	object->timer = 8u;
	object->action_step++;
}

/* Action 07, step 1: after 8 frames its strike's hit box (7EA7), and runs through. */
void goon_strike_and_run_hit(struct object *object)
{
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
		return;
	leftover_y = goon_strike_and_run_hit_box_ADDRESS;
	vector_set_hit_box(object);
	goon_run_through(object);
}

/* Action 06, step 0: winds up (animation AB) facing its target. */
void hat_goon_throw_start(struct object *object)
{
	object->animation = 0xABu;
	object->action_step++;
	face_target(object);
}

/* Action 06, step 1: at the animation's event throws its hat (list 2 type 02) and keeps it in hat; no
   room, done. */
struct object *hat_goon_throw_release(struct object *object, struct object *hat)
{
	uint32_t child_placed = 0;
	uint16_t child_object = 0;

	if ((object->animation_flags & 2u) == 0u)
		return hat;
	leftover_y = hat_goon_throw_release_child_ADDRESS;
	child_object = hat_goon_throw_release_child_ADDRESS;
	spawn_list_2_child(object, child_object, &hat, &child_placed);
	if (child_placed == 0u)
	{
		object->state = 2u;
		object->timer = 0u;
		return hat;
	}
	object->hat_goon_throw.hat = ADDRESS(hat);
	object->timer = 0x30u;
	object->action_step++;
	return hat;
}

/* Action 06, step 2: done once the hat is gone; after 48 frames catches it (animation AC). */
struct object *hat_goon_throw_wait(struct object *object)
{
	struct object *thrown_hat = NULL;
	uint8_t timer = 0;

	thrown_hat = OBJECT(object->hat_goon_throw.hat);
	if (thrown_hat->flags == 0u)
	{
		object->state = 2u;
		object->timer = 0u;
		return thrown_hat;
	}
	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->animation = 0xACu;
		object->action_step++;
	}
	return thrown_hat;
}

/* Action 06, step 3: done at the animation's end. */
void hat_goon_throw_end(struct object *object)
{
	if ((object->animation_flags & 1u) == 0u)
		return;
	object->state = 2u;
	object->timer = 0u;
}
