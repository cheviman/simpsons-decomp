/**
 *    Name:        enemies/enemy_states.c
 *    Description: an enemy's states: thinking, attacking, the hit reactions, climbing
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Unused: an enemy's action run through tables that hold no code. */
void unused_enemy_run_action(struct object *object)
{
	uint8_t action = 0;
	uint16_t action_handlers = 0;
	struct object *target = NULL;

	target = OBJECT(object->target);
	enemy_look_at_target(object, target);
	action = (uint8_t)((((uint32_t)object->action << 8u) | object->action_step) >> 8);
	ram.window_bank = unused_object_banks[(int8_t)action];
	set_lines(ram.window_bank);
	action_handlers = unused_object_handlers_ADDRESS;
	action = (uint32_t)action << 1;
	unused_enemy_run_action_jump(action_handlers, action);
}

/* Unused: jumps to the action's handler through a table that holds no code, so it stops the game. */
void unused_enemy_run_action_jump(uint16_t action_handlers, uint8_t action)
{
	invalid_jump(mem_read16(action_handlers + (int8_t)action));
}

/* An enemy's thinking state: looks at its target (every 16 frames the nearest player again, or the one
   the fewest go after when the nearest has its share), takes or gives back a side of it, and, on the
   screen with the target in one of its behaviour's ranges, may start an attack by the range's chance;
   otherwise runs a move its behaviour picks by chance, then checks the floor and any step to climb. */
uint16_t enemy_think(struct object *object)
{
	bool L_07D53B = false;
	uint32_t may_attack = 0;
	uint8_t action_offset = 0, attack_chance = 0, choice = 0, roll = 0, sides = 0, step = 0;
	uint16_t action_handlers = 0, range = 0, roll_word = 0, state_record = 0;
	struct object *target = NULL, *target_player = NULL;
	uint8_t attack_odds = 0;
	uint8_t retarget_time = 0, attackers_left = 0, taken_sides = 0, action_chance = 0, remaining_roll = 0, choices_left = 0, behaviour_chance = 0, roll_before = 0, choice_before = 0;
	uint16_t z = 0, target_dx = 0, target_dy = 0, target_dx_2 = 0, target_dy_2 = 0, target_floor = 0, floor_difference = 0, floor_gap = 0, floor_distance = 0, z_2 = 0, action = 0;

	target_player = OBJECT(object->target);
	enemy_look_at_target(object, target_player);
	retarget_time = object->retarget_time;
	object->retarget_time = retarget_time - 1u;
	if (retarget_time == 1u)
	{
		object->retarget_time = 0x10u;
		ram.previous_target = ADDRESS(target_player);
		attackers_left = target_player->player.attackers - 1u;
		target_player->player.attackers = attackers_left;
		if ((int8_t)attackers_left < 0)
			target_player->player.attackers = 0u;
		target_player = enemy_target_nearest_player(object);
		if (ram.attackers_per_player_limit <= target_player->player.attackers)
		{
			find_least_attacked_player();
			target_player = OBJECT(ram.least_attacked_player);
			object->target = ADDRESS(target_player);
		}
		target_player->player.attackers++;
		if (ADDRESS(target_player) != ram.previous_target)
		{
			target = OBJECT(ram.previous_target);
			enemy_leave_side_if_holding(object, target);
			target_player = OBJECT(object->target);
		}
	}
	if (ram.boss_beaten != 0u)
	{
		object->flags = 0u;
		return ADDRESS(target_player);
	}
	z = object->z;
	if (z != object->floor_z)
		apply_gravity(object);
	if (object->parameter != 0u)
	{
		if (object->parameter != 1u)
		{
			if (object->parameter == 2u && target_player->player.sides_taken < 0xC0u)
			{
				object->parameter = 0u;
				object->timer = 0u;
			}
		}
		else
		{
			target_dx = object->target_dx;
			if (target_dx >= 0x50u)
				enemy_leave_side(object, target_player);
			else
			{
				target_dy = object->target_dy;
				if (target_dy >= 0x50u)
					enemy_leave_side(object, target_player);
			}
		}
	}
	else if (target_player->player.sides_taken < 0xC0u)
	{
		target_dx_2 = object->target_dx;
		if (target_dx_2 < 0x40u)
		{
			target_dy_2 = object->target_dy;
			if (target_dy_2 < 0x40u)
			{
				object->parameter = 1u;
				object->timer = 0u;
				do
				{
					if (L_07D53B || object->target_direction <= 0x40u)
					{
						for (;;)
						{
							L_07D53B = false;
							sides = target_player->player.sides_taken;
							if ((sides & 0x40u) != 0u)
							{
								taken_sides = target_player->player.sides_taken;
								sides = taken_sides;
								if ((int8_t)taken_sides < 0)
									continue;
								target_player->player.sides_taken = sides | 0x80u;
								object->enemy.side &= 0x7Fu;
								break;
							}
							target_player->player.sides_taken = sides | 0x40u;
							object->enemy.side |= 0x80u;
							break;
						}
					}
					else
					{
						taken_sides = target_player->player.sides_taken;
						sides = taken_sides;
						L_07D53B = (int8_t)taken_sides < 0;
						if (!L_07D53B)
						{
							target_player->player.sides_taken = sides | 0x80u;
							object->enemy.side &= 0x7Fu;
						}
					}
				} while (L_07D53B);
			}
		}
	}
	else
	{
		object->parameter = 2u;
		object->timer = 0u;
	}
	if ((int8_t)target_player->state >= 0 || object->parameter != 1u)
	{
		if (object->timer != 0u)
		{
			may_attack = enemy_on_screen(object);
			if (may_attack && (int8_t)target_player->state >= 0)
			{
				target_floor = target_player->floor_z;
				floor_difference = target_floor - object->floor_z;
				floor_gap = floor_difference;
				floor_distance = floor_gap >> 15 ? 0u - floor_gap : floor_gap;
				if (floor_distance <= 0x20u)
				{
					z_2 = object->z;
					if (z_2 == object->floor_z)
					{
						range = object->behaviour + 0x28u;
						enemy_find_attack_range(object, &range, &roll_word, &may_attack);
						attack_chance = (uint8_t)(roll_word >> 8);
						if (may_attack)
						{
							attack_odds = attack_chance;
							roll_word = enemy_random((uint8_t)roll_word);
							roll = (uint8_t)(roll_word >> 8);
							if (roll < attack_odds)
							{
								roll_word = enemy_random((uint8_t)roll_word);
								roll = (uint8_t)(roll_word >> 8);
								choice = 4u;
								range += 7u;
								do
								{
									action_chance = BEHAVIOUR_CHANCE(range + (int8_t)choice);
									remaining_roll = roll;
									roll = remaining_roll - action_chance;
									if (remaining_roll < action_chance)
									{
										range -= 4u;
										object->action = BEHAVIOUR_ACTION(range + (int8_t)choice);
										object->state = 3u;
										object->action_step = 0u;
										object->x_speed = 0;
										object->y_speed = 0;
										object->z_speed = 0;
										return range;
									}
									choices_left = choice;
									choice = choices_left - 1u;
								} while (choices_left != 1u);
							}
						}
					}
				}
			}
			if (object->timer != 0u)
			{
				action = (((uint32_t)object->action << 8u) | object->action_step);
				action_handlers = enemy_think_actions_ADDRESS;
				action_offset = (uint32_t)(action >> 8) << 1;
				step = (uint8_t)action;
				switch ((int8_t)action_offset)
				{
				case 0:
					action_handlers = enemy_walk_to_target(object, step);
					break;
				case 2:
					action_handlers = enemy_line_up_with_target(object, step);
					break;
				case 4:
					action_handlers = enemy_keep_distance(object, step);
					break;
				case 6:
					action_handlers = enemy_back_off(object, step);
					break;
				case 8:
					enemy_stand_still();
					break;
				case 10:
					action_handlers = enemy_step_toward_target(object, step);
					break;
				case 12:
					action_handlers = enemy_circle_target(object, step);
					break;
				case 14:
					action_handlers = enemy_rush_at_target(object, step);
					break;
				case 16:
					action_handlers = enemy_line_up_and_pace(object, step);
					break;
				case 18:
					action_handlers = enemy_wait_while_target_down(object, step);
					break;
				case 20:
					action_handlers = enemy_line_up_near_target(object, step);
					break;
				case 22:
					action_handlers = enemy_wander(object, step);
					break;
				case 24:
					action_handlers = enemy_walk_to_target_side(object, step);
					break;
				case 26:
					action_handlers = enemy_get_around(object, step);
					break;
				}
				action_handlers = check_floor(object, action_handlers);
				enemy_start_climbing(object);
				return action_handlers;
			}
		}
	}
	else
	{
		enemy_leave_side(object, target_player);
		object->parameter = 3u;
		object->timer = 0u;
		if (object->timer != 0u)
		{
			action = (((uint32_t)object->action << 8u) | object->action_step);
			action_handlers = enemy_think_actions_ADDRESS;
			action_offset = (uint32_t)(action >> 8) << 1;
			step = (uint8_t)action;
			switch ((int8_t)action_offset)
			{
			case 0:
				action_handlers = enemy_walk_to_target(object, step);
				break;
			case 2:
				action_handlers = enemy_line_up_with_target(object, step);
				break;
			case 4:
				action_handlers = enemy_keep_distance(object, step);
				break;
			case 6:
				action_handlers = enemy_back_off(object, step);
				break;
			case 8:
				enemy_stand_still();
				break;
			case 10:
				action_handlers = enemy_step_toward_target(object, step);
				break;
			case 12:
				action_handlers = enemy_circle_target(object, step);
				break;
			case 14:
				action_handlers = enemy_rush_at_target(object, step);
				break;
			case 16:
				action_handlers = enemy_line_up_and_pace(object, step);
				break;
			case 18:
				action_handlers = enemy_wait_while_target_down(object, step);
				break;
			case 20:
				action_handlers = enemy_line_up_near_target(object, step);
				break;
			case 22:
				action_handlers = enemy_wander(object, step);
				break;
			case 24:
				action_handlers = enemy_walk_to_target_side(object, step);
				break;
			case 26:
				action_handlers = enemy_get_around(object, step);
				break;
			}
			action_handlers = check_floor(object, action_handlers);
			enemy_start_climbing(object);
			return action_handlers;
		}
	}
	state_record = object->behaviour + (int8_t)((((uint32_t)object->parameter << 1) << 1) << 1);
	roll_word = enemy_random((uint8_t)roll_word);
	roll = (uint8_t)(roll_word >> 8);
	choice = 4u;
	state_record += 3u;
	do
	{
		behaviour_chance = BEHAVIOUR_CHANCE(state_record + (int8_t)choice);
		roll_before = roll;
		roll = roll_before - behaviour_chance;
		if (roll_before < behaviour_chance)
		{
			choice--;
			break;
		}
		choice_before = choice;
		choice = choice_before - 1u;
	} while (choice_before != 1u);
	state_record -= 3u;
	object->action = BEHAVIOUR_ACTION(state_record + (int8_t)choice);
	object->action_step = 0u;
	action = (((uint32_t)object->action << 8u) | object->action_step);
	action_handlers = enemy_think_actions_ADDRESS;
	action_offset = (uint32_t)(action >> 8) << 1;
	step = (uint8_t)action;
	switch ((int8_t)action_offset)
	{
	case 0:
		action_handlers = enemy_walk_to_target(object, step);
		break;
	case 2:
		action_handlers = enemy_line_up_with_target(object, step);
		break;
	case 4:
		action_handlers = enemy_keep_distance(object, step);
		break;
	case 6:
		action_handlers = enemy_back_off(object, step);
		break;
	case 8:
		enemy_stand_still();
		break;
	case 10:
		action_handlers = enemy_step_toward_target(object, step);
		break;
	case 12:
		action_handlers = enemy_circle_target(object, step);
		break;
	case 14:
		action_handlers = enemy_rush_at_target(object, step);
		break;
	case 16:
		action_handlers = enemy_line_up_and_pace(object, step);
		break;
	case 18:
		action_handlers = enemy_wait_while_target_down(object, step);
		break;
	case 20:
		action_handlers = enemy_line_up_near_target(object, step);
		break;
	case 22:
		action_handlers = enemy_wander(object, step);
		break;
	case 24:
		action_handlers = enemy_walk_to_target_side(object, step);
		break;
	case 26:
		action_handlers = enemy_get_around(object, step);
		break;
	}
	action_handlers = check_floor(object, action_handlers);
	enemy_start_climbing(object);
	return action_handlers;
}

/* An enemy's attacking state: lands it if it falls, looks at its target, runs the attack in its bank
   (action_banks and the handlers after them) and checks the floor. */
void enemy_attack(struct object *object, uint16_t *p_attack_handlers, uint32_t *p_left_caller)
{
	uint8_t attack = 0, step = 0;
	uint16_t attack_handlers = 0;
	struct object *target = NULL;
	uint8_t saved_action_step = 0;
	uint16_t z = 0, action = 0;

	z = object->z;
	if (z != object->floor_z)
		land_if_falling(object);
	target = OBJECT(object->target);
	enemy_look_at_target(object, target);
	action = (((uint32_t)object->action << 8u) | object->action_step);
	attack = (uint8_t)(action >> 8);
	saved_action_step = action;
	ram.window_bank = action_banks[(int8_t)attack];
	set_lines(ram.window_bank);
	attack_handlers = enemy_action_handlers_ADDRESS;
	attack = (uint32_t)attack << 1;
	step = saved_action_step;
	switch ((int8_t)attack)
	{
	case 0:
		attack_handlers = goon_wait_then_strike(object, step);
		break;
	case 2:
		attack_handlers = goon_wait_then_strike_2(object, step);
		break;
	case 4:
		attack_handlers = goon_quick_strike(object, step);
		break;
	case 6:
		attack_handlers = goon_quick_strike_2(object, step);
		break;
	case 8:
		attack_handlers = goon_jump_attack(object, step);
		break;
	case 10:
		attack_handlers = goon_jump_up_or_grab(object, step);
		break;
	case 12:
		attack_handlers = hat_goon_throw_hat(object, step);
		break;
	case 14:
		attack_handlers = goon_strike_and_run(object, step);
		break;
	case 16:
		attack_handlers = fireman_goon_throw_update(object, step);
		break;
	case 18:
		attack_handlers = fat_goon_walk_up_strike_update(object, step);
		break;
	case 20:
		attack_handlers = fat_goon_body_slam_update(object, step);
		break;
	case 22:
		attack_handlers = fat_goon_strike_update(object, step);
		break;
	case 24:
		attack_handlers = fat_goon_reach_strike_update(object, step);
		break;
	case 26:
		attack_handlers = fat_goon_idle_action_update(step);
		break;
	case 28:
		attack_handlers = fat_goon_heavy_strike_update(object, step);
		break;
	case 30:
		goon_grab(object, step, &attack_handlers, p_left_caller);
		break;
	case 32:
		attack_handlers = one_eared_rabbit_strike_update(object, step);
		break;
	case 34:
		attack_handlers = umbrella_goon_strike(object, step);
		break;
	case 36:
		attack_handlers = umbrella_goon_charge(object, step);
		break;
	case 38:
		attack_handlers = umbrella_goon_long_strike(object, step);
		break;
	case 40:
		attack_handlers = shovel_goon_strike(object, step);
		break;
	case 42:
		attack_handlers = shovel_goon_far_strike(object, step);
		break;
	case 44:
		attack_handlers = umbrella_goon_quick_strike(object, step);
		break;
	case 46:
		attack_handlers = goon_dash_strike(object, step);
		break;
	case 48:
		attack_handlers = goon_keep_distance(object, step);
		break;
	case 50:
		empty_action_19();
		break;
	case 52:
		attack_handlers = zombie_swipe_action(object, step);
		break;
	case 54:
		attack_handlers = bomb_goon_throw(object, step);
		break;
	case 56:
		attack_handlers = clown_on_ball_strike_update(object, step);
		break;
	case 58:
		attack_handlers = zombie_burrow_action(object, step);
		break;
	case 60:
		attack_handlers = clown_on_ball_jump_update(object, step);
		break;
	case 62:
		attack_handlers = clown_on_ball_charge_update(object, step);
		break;
	case 64:
		attack_handlers = clown_on_ball_pause_update(object, step);
		break;
	case 66:
		attack_handlers = zombie_leap_action(object, step);
		break;
	case 68:
		attack_handlers = lumberjack_axe_action(object, step);
		break;
	case 70:
		attack_handlers = robot_shock_92_action(object, step);
		break;
	case 72:
		attack_handlers = robot_shock_91_action(object, step);
		break;
	case 74:
		attack_handlers = robot_punch_action(object, step);
		break;
	case 76:
		attack_handlers = gorilla_punch_action(object, step);
		break;
	case 78:
		attack_handlers = goon_approach_strike(object, step);
		break;
	case 80:
		attack_handlers = robot_combo_action(object, step);
		break;
	case 82:
		attack_handlers = fat_goon_bump_update(object, step);
		break;
	case 84:
		attack_handlers = robot_launch_part_action(object, step);
		break;
	case 86:
		attack_handlers = ninja_slash_action(object, step);
		break;
	case 88:
		attack_handlers = gorilla_leap_action(object, step);
		break;
	case 90:
		attack_handlers = ninja_throw_action(object, step);
		break;
	case 92:
		attack_handlers = ninja_jump_attack_action(object, step);
		break;
	case 94:
		attack_handlers = ninja_rush_action(object, step);
		break;
	case 96:
		attack_handlers = ninja_hop_strike_action(object, step);
		break;
	case 98:
		attack_handlers = ADDRESS(zombie_grab_action(object, step));
		break;
	case 100:
		attack_handlers = ninja_vanish_action(object, step);
		break;
	case 102:
		attack_handlers = shovel_goon_close_strike(object, step);
		break;
	case 104:
		attack_handlers = clown_on_ball_hop_update(object, step);
		break;
	case 106:
		attack_handlers = gorilla_back_off_action(object, step);
		break;
	case 108:
		attack_handlers = one_eared_rabbit_step_back_update(object, step);
		break;
	case 110:
		attack_handlers = ninja_crouch_strike_action(object, step);
		break;
	case 112:
		attack_handlers = ADDRESS(fat_goon_grab_update(object, step));
		break;
	case 114:
		attack_handlers = robot_advance_shock_action(object, step);
		break;
	case 116:
		attack_handlers = donut_roll_action(object, step);
		break;
	case 118:
		attack_handlers = donut_throw_action(object, step);
		break;
	case 120:
		attack_handlers = knight_strike_action(object, step);
		break;
	case 122:
		attack_handlers = goon_back_off(object, step);
		break;
	case 124:
		attack_handlers = fat_goon_back_off_update(object, step);
		break;
	}
	attack_handlers = check_floor(object, attack_handlers);
	*p_attack_handlers = attack_handlers;
}

/* An enemy's hit reaction state: runs the reaction it is in (flinching, knocked down, getting up,
   dying...) and, unless it is gone, checks the floor. */
void enemy_hit_reaction(struct object *object, uint16_t *p_step_handlers, uint32_t *p_left_caller)
{
	uint8_t step = 0;
	uint16_t step_handlers = 0;
	uint32_t left_caller = 0;
	uint16_t action = 0;

	action = (((uint32_t)object->action << 8u) | object->action_step);
	step = (uint8_t)action;
	left_caller = 0u;
	switch ((int8_t)(uint8_t)((uint32_t)(action >> 8) << 1))
	{
	case 0:
		step_handlers = enemy_flinch_from_behind(object, step);
		break;
	case 2:
		step_handlers = enemy_flinch_kind_12(object, step);
		break;
	case 4:
		step_handlers = enemy_knocked_forward(object, step);
		break;
	case 6:
		step_handlers = enemy_knocked_back(object, step);
		break;
	case 8:
		step_handlers = enemy_get_up(object, step);
		break;
	case 10:
		enemy_die(object, step, &step_handlers, &left_caller);
		break;
	case 12:
		step_handlers = enemy_drop(object, step);
		break;
	case 14:
		step_handlers = enemy_sent_flying(object, step);
		break;
	case 16:
		step_handlers = enemy_spin_backward(object, step);
		break;
	case 18:
		step_handlers = enemy_flinch_kind_11(object, step);
		break;
	case 20:
		enemy_defeated_forward(object, step, &step_handlers, &left_caller);
		break;
	case 22:
		enemy_defeated_backward(object, step, &step_handlers, &left_caller);
		break;
	case 24:
		enemy_pit(object, step, &step_handlers, &left_caller);
		break;
	}
	if (left_caller != 0u)
		left_caller = 0u;
	else if (object->flags != 0u)
		step_handlers = check_floor(object, step_handlers);
	*p_step_handlers = step_handlers;
	*p_left_caller = left_caller;
}

/* An enemy's climbing state: runs the climb up or the hop down a step the floor check started, the way
   it met the step, and checks the floor. */
uint16_t enemy_climb(struct object *object)
{
	uint8_t step = 0;
	uint16_t step_handlers = 0;
	uint16_t action = 0;

	action = (((uint32_t)object->action << 8u) | object->action_step);
	step = (uint8_t)action;
	switch ((int8_t)(uint8_t)((uint32_t)(action >> 8) << 1))
	{
	case 0:
		step_handlers = enemy_climb_up_front(object, step);
		break;
	case 2:
		step_handlers = enemy_climb_up_back(object, step);
		break;
	case 4:
		step_handlers = enemy_climb_up_left(object, step);
		break;
	case 6:
		step_handlers = enemy_climb_up_right(object, step);
		break;
	case 8:
		step_handlers = enemy_hop_down_front(object, step);
		break;
	case 10:
		step_handlers = enemy_hop_down_back(object, step);
		break;
	case 12:
		step_handlers = enemy_hop_down_left(object, step);
		break;
	case 14:
		step_handlers = enemy_hop_down_right(object, step);
		break;
	}
	return check_floor(object, step_handlers);
}
