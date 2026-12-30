/**
 *    Name:        enemies/enemy_states.c
 *    Description: an enemy's states: thinking, attacking, the hit reactions, climbing
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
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
	struct object *target = NULL;

	target = OBJECT(object->target);
	enemy_look_at_target(object, target);
	action = (uint8_t)(((object->action << 8) | object->action_step) >> 8);
	ram.window_bank = unused_object_banks[(int8_t)action];
	select_data_bank(ram.window_bank);
	action <<= 1;
	unused_enemy_run_action_jump(unused_object_handlers_ADDRESS, action);
}

/* Unused: jumps to the action's handler through a table that holds no code, so it stops the game. */
void unused_enemy_run_action_jump(uint16_t action_handlers, uint8_t action)
{
	invalid_jump(UNUSED_HANDLER_ADDRESS(action_handlers + (int8_t)action));
}

/* An enemy's thinking state: looks at its target (every 16 frames the nearest player again, or the one
   the fewest go after when the nearest has its share), takes or gives back a side of it, and, on the
   screen with the target in one of its behaviour's ranges, may start an attack by the range's chance;
   otherwise runs a move its behaviour picks by chance, then checks the floor and any step to climb. */
void enemy_think(struct object *object)
{
	struct object *target = NULL, *target_player = NULL;
	uint8_t retarget_time = 0, attackers_left = 0;
	uint16_t z = 0, target_dx = 0, target_dy = 0, target_dx_2 = 0, target_dy_2 = 0;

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
		return;
	}
	z = object->z;
	if (z != object->floor_z)
		apply_gravity(object);
	if (object->parameter != 0u)
	{
		if (object->parameter != 1u)
		{
			if (object->parameter != 2u || target_player->player.sides_taken >= 0xC0u)
			{
				enemy_pick_action(object, target_player);
				return;
			}
			object->parameter = 0u;
			object->timer = 0u;
			enemy_pick_action(object, target_player);
			return;
		}
		target_dx = object->target_dx;
		if (target_dx < 0x50u)
		{
			target_dy = object->target_dy;
			if (target_dy < 0x50u)
			{
				enemy_pick_action(object, target_player);
				return;
			}
		}
		enemy_leave_side(object, target_player);
		enemy_pick_action(object, target_player);
		return;
	}
	if (target_player->player.sides_taken >= 0xC0u)
	{
		object->parameter = 2u;
		object->timer = 0u;
		enemy_pick_action(object, target_player);
		return;
	}
	target_dx_2 = object->target_dx;
	if (target_dx_2 >= 0x40u)
	{
		enemy_pick_action(object, target_player);
		return;
	}
	target_dy_2 = object->target_dy;
	if (target_dy_2 >= 0x40u)
	{
		enemy_pick_action(object, target_player);
		return;
	}
	object->parameter = 1u;
	object->timer = 0u;
	if (object->target_direction <= 0x40u)
	{
		enemy_take_right_side(object, target_player);
		return;
	}
	enemy_take_left_side(object, target_player);
}

/* Takes the side of its target that sets bit 80 of sides_taken, or the other one when another enemy has
   it. */
void enemy_take_left_side(struct object *object, struct object *target_player)
{
	uint8_t taken_sides = 0;

	taken_sides = target_player->player.sides_taken;
	if ((int8_t)taken_sides < 0)
	{
		enemy_take_right_side(object, target_player);
		return;
	}
	target_player->player.sides_taken = taken_sides | 0x80u;
	object->enemy.side &= 0x7Fu;
	enemy_pick_action(object, target_player);
}

/* Takes the side of its target that sets bit 40 of sides_taken, or the other one when another enemy has
   it. */
void enemy_take_right_side(struct object *object, struct object *target_player)
{
	uint8_t sides = 0;

	sides = target_player->player.sides_taken;
	if ((sides & 0x40u) != 0u)
	{
		enemy_take_left_side(object, target_player);
		return;
	}
	target_player->player.sides_taken = sides | 0x40u;
	object->enemy.side |= 0x80u;
	enemy_pick_action(object, target_player);
}

/* An enemy's action: when its target is down it gives the side back; an attack of its behaviour's, by
   the range's chance, when the target is in reach on the same floor; else the action it had, until its
   timer runs out, then one its behaviour picks. */
void enemy_pick_action(struct object *object, struct object *target_player)
{
	uint32_t may_attack = 0;
	uint8_t attack_chance = 0, choice = 0, roll = 0;
	uint16_t range = 0, roll_word = 0;
	uint8_t action_chance = 0, remaining_roll = 0;
	uint16_t target_floor = 0, floor_difference = 0, floor_distance = 0, z = 0;

	if ((int8_t)target_player->state < 0 && object->parameter == 1u)
	{
		enemy_leave_side(object, target_player);
		object->parameter = 3u;
		object->timer = 0u;
		enemy_go_on_moving(object);
		return;
	}
	if (object->timer == 0u)
	{
		enemy_pick_move(object);
		return;
	}
	may_attack = enemy_on_screen(object);
	if (may_attack == 0u || (int8_t)target_player->state < 0)
	{
		enemy_go_on_moving(object);
		return;
	}
	target_floor = target_player->floor_z;
	floor_difference = target_floor - object->floor_z;
	floor_distance = floor_difference >> 15 ? 0u - floor_difference : floor_difference;
	if (floor_distance > 0x20u)
	{
		enemy_go_on_moving(object);
		return;
	}
	z = object->z;
	if (z != object->floor_z)
	{
		enemy_go_on_moving(object);
		return;
	}
	range = object->behaviour + 0x28u;
	enemy_find_attack_range(object, &range, &roll_word, &may_attack);
	attack_chance = (uint8_t)(roll_word >> 8);
	if (may_attack == 0u)
	{
		enemy_go_on_moving(object);
		return;
	}
	roll_word = enemy_random((uint8_t)roll_word);
	roll = (uint8_t)(roll_word >> 8);
	if (attack_chance <= roll)
	{
		enemy_go_on_moving(object);
		return;
	}
	roll_word = enemy_random((uint8_t)roll_word);
	roll = (uint8_t)(roll_word >> 8);
	choice = 4u;
	range += 7u;
	for (;;)
	{
		action_chance = BEHAVIOUR_CHANCE(range + (int8_t)choice);
		remaining_roll = roll;
		roll = remaining_roll - action_chance;
		if (remaining_roll < action_chance)
			break;
		choice--;
		if (choice == 0u)
		{
			enemy_go_on_moving(object);
			return;
		}
	}
	range -= 4u;
	object->action = BEHAVIOUR_ACTION(range + (int8_t)choice);
	object->state = 3u;
	object->action_step = 0u;
	object->x_speed = 0;
	object->y_speed = 0;
	object->z_speed = 0;
}

/* No attack this time: the move it had while its timer runs, else another one. */
void enemy_go_on_moving(struct object *object)
{
	if (object->timer != 0u)
	{
		enemy_do_move(object);
		return;
	}
	enemy_pick_move(object);
}

/* Picks a move by its behaviour's chances, then does it. */
void enemy_pick_move(struct object *object)
{
	uint8_t choice = 0, roll = 0;
	uint16_t roll_word = 0, state_record = 0;
	uint8_t action_chance = 0, roll_before = 0;

	state_record = object->behaviour + (int8_t)(object->parameter << 3);
	roll_word = enemy_random(0u);
	roll = (uint8_t)(roll_word >> 8);
	choice = 4u;
	state_record += 3u;
	for (;;)
	{
		action_chance = BEHAVIOUR_CHANCE(state_record + (int8_t)choice);
		roll_before = roll;
		roll = roll_before - action_chance;
		if (roll_before < action_chance)
			break;
		choice--;
		if (choice == 0u)
		{
			state_record -= 3u;
			object->action = BEHAVIOUR_ACTION(state_record + (int8_t)choice);
			object->action_step = 0u;
			enemy_do_move(object);
			return;
		}
	}
	choice--;
	state_record -= 3u;
	object->action = BEHAVIOUR_ACTION(state_record + (int8_t)choice);
	object->action_step = 0u;
	enemy_do_move(object);
}

/* Runs the enemy's move by its step, then checks the floor and any step to climb. */
void enemy_do_move(struct object *object)
{
	uint8_t step = 0;
	uint16_t action = 0;

	action = ((object->action << 8) | object->action_step);
	step = (uint8_t)action;
	switch ((action >> 8) & 0x7Fu)
	{
	case 0:
		enemy_walk_to_target(object, step);
		break;
	case 1:
		enemy_line_up_with_target(object, step);
		break;
	case 2:
		enemy_keep_distance(object, step);
		break;
	case 3:
		enemy_back_off(object, step);
		break;
	case 4:
		enemy_stand_still();
		break;
	case 5:
		enemy_step_toward_target(object, step);
		break;
	case 6:
		enemy_circle_target(object, step);
		break;
	case 7:
		enemy_rush_at_target(object, step);
		break;
	case 8:
		enemy_line_up_and_pace(object, step);
		break;
	case 9:
		enemy_wait_while_target_down(object, step);
		break;
	case 0xA:
		enemy_line_up_near_target(object, step);
		break;
	case 0xB:
		enemy_wander(object, step);
		break;
	case 0xC:
		enemy_walk_to_target_side(object, step);
		break;
	case 0xD:
		enemy_get_around(object, step);
		break;
	}
	check_floor(object);
	enemy_start_climbing(object);
}

/* An enemy's attacking state: lands it if it falls, looks at its target, runs the attack in its bank
   (action_banks and the handlers after them) and checks the floor. */
void enemy_attack(struct object *object)
{
	uint8_t attack = 0, step = 0;
	struct object *target = NULL;
	uint16_t z = 0, action = 0;

	z = object->z;
	if (z != object->floor_z)
		land_if_falling(object);
	target = OBJECT(object->target);
	enemy_look_at_target(object, target);
	action = ((object->action << 8) | object->action_step);
	attack = (uint8_t)(action >> 8);
	step = action;
	ram.window_bank = action_banks[(int8_t)attack];
	select_data_bank(ram.window_bank);
	attack <<= 1;
	switch ((int8_t)attack)
	{
	case 0:
		goon_wait_then_strike(object, step);
		break;
	case 2:
		goon_wait_then_strike_2(object, step);
		break;
	case 4:
		goon_quick_strike(object, step);
		break;
	case 6:
		goon_quick_strike_2(object, step);
		break;
	case 8:
		goon_jump_attack(object, step);
		break;
	case 10:
		goon_jump_up_or_grab(object, step);
		break;
	case 12:
		hat_goon_throw_hat(object, step);
		break;
	case 14:
		goon_strike_and_run(object, step);
		break;
	case 16:
		fireman_goon_throw_update(object, step);
		break;
	case 18:
		fat_goon_walk_up_strike_update(object, step);
		break;
	case 20:
		fat_goon_body_slam_update(object, step);
		break;
	case 22:
		fat_goon_strike_update(object, step);
		break;
	case 24:
		fat_goon_reach_strike_update(object, step);
		break;
	case 26:
		fat_goon_idle_action_update(step);
		break;
	case 28:
		fat_goon_heavy_strike_update(object, step);
		break;
	case 30:
		goon_grab(object, step);
		break;
	case 32:
		one_eared_rabbit_strike_update(object, step);
		break;
	case 34:
		umbrella_goon_strike(object, step);
		break;
	case 36:
		umbrella_goon_charge(object, step);
		break;
	case 38:
		umbrella_goon_long_strike(object, step);
		break;
	case 40:
		shovel_goon_strike(object, step);
		break;
	case 42:
		shovel_goon_far_strike(object, step);
		break;
	case 44:
		umbrella_goon_quick_strike(object, step);
		break;
	case 46:
		goon_dash_strike(object, step);
		break;
	case 48:
		goon_keep_distance(object, step);
		break;
	case 50:
		empty_action_19();
		break;
	case 52:
		zombie_swipe_action(object, step);
		break;
	case 54:
		bomb_goon_throw(object, step);
		break;
	case 56:
		clown_on_ball_strike_update(object, step);
		break;
	case 58:
		zombie_burrow_action(object, step);
		break;
	case 60:
		clown_on_ball_jump_update(object, step);
		break;
	case 62:
		clown_on_ball_charge_update(object, step);
		break;
	case 64:
		clown_on_ball_pause_update(object, step);
		break;
	case 66:
		zombie_leap_action(object, step);
		break;
	case 68:
		lumberjack_axe_action(object, step);
		break;
	case 70:
		robot_shock_92_action(object, step);
		break;
	case 72:
		robot_shock_91_action(object, step);
		break;
	case 74:
		robot_punch_action(object, step);
		break;
	case 76:
		gorilla_punch_action(object, step);
		break;
	case 78:
		goon_approach_strike(object, step);
		break;
	case 80:
		robot_combo_action(object, step);
		break;
	case 82:
		fat_goon_bump_update(object, step);
		break;
	case 84:
		robot_launch_part_action(object, step);
		break;
	case 86:
		ninja_slash_action(object, step);
		break;
	case 88:
		gorilla_leap_action(object, step);
		break;
	case 90:
		ninja_throw_action(object, step);
		break;
	case 92:
		ninja_jump_attack_action(object, step);
		break;
	case 94:
		ninja_rush_action(object, step);
		break;
	case 96:
		ninja_hop_strike_action(object, step);
		break;
	case 98:
		zombie_grab_action(object, step);
		break;
	case 100:
		ninja_vanish_action(object, step);
		break;
	case 102:
		shovel_goon_close_strike(object, step);
		break;
	case 104:
		clown_on_ball_hop_update(object, step);
		break;
	case 106:
		gorilla_back_off_action(object, step);
		break;
	case 108:
		one_eared_rabbit_step_back_update(object, step);
		break;
	case 110:
		ninja_crouch_strike_action(object, step);
		break;
	case 112:
		fat_goon_grab_update(object, step);
		break;
	case 114:
		robot_advance_shock_action(object, step);
		break;
	case 116:
		donut_roll_action(object, step);
		break;
	case 118:
		donut_throw_action(object, step);
		break;
	case 120:
		knight_strike_action(object, step);
		break;
	case 122:
		goon_back_off(object, step);
		break;
	case 124:
		fat_goon_back_off_update(object, step);
		break;
	}
	check_floor(object);
}

/* An enemy's hit reaction state: runs the reaction it is in (flinching, knocked down, getting up,
   dying...) and, unless it is gone, checks the floor. */
void enemy_hit_reaction(struct object *object)
{
	uint8_t step = 0;
	uint32_t left_caller = 0;
	uint16_t action = 0;

	action = ((object->action << 8) | object->action_step);
	step = (uint8_t)action;
	left_caller = 0u;
	switch ((action >> 8) & 0x7Fu)
	{
	case 0:
		enemy_flinch_from_behind(object, step);
		break;
	case 1:
		enemy_flinch_kind_12(object, step);
		break;
	case 2:
		enemy_knocked_forward(object, step);
		break;
	case 3:
		enemy_knocked_back(object, step);
		break;
	case 4:
		enemy_get_up(object, step);
		break;
	case 5:
		enemy_die(object, step, &left_caller);
		break;
	case 6:
		enemy_drop(object, step);
		break;
	case 7:
		enemy_sent_flying(object, step);
		break;
	case 8:
		enemy_spin_backward(object, step);
		break;
	case 9:
		enemy_flinch_kind_11(object, step);
		break;
	case 0xA:
		enemy_defeated_forward(object, step, &left_caller);
		break;
	case 0xB:
		enemy_defeated_backward(object, step, &left_caller);
		break;
	case 0xC:
		enemy_pit(object, step, &left_caller);
		break;
	}
	if (left_caller == 0u)
	{
		if (object->flags != 0u)
			check_floor(object);
	}
}

/* An enemy's climbing state: runs the climb up or the hop down a step the floor check started, the way
   it met the step, and checks the floor. */
void enemy_climb(struct object *object)
{
	uint8_t step = 0;
	uint16_t action = 0;

	action = ((object->action << 8) | object->action_step);
	step = (uint8_t)action;
	switch ((action >> 8) & 0x7Fu)
	{
	case 0:
		enemy_climb_up_front(object, step);
		break;
	case 1:
		enemy_climb_up_back(object, step);
		break;
	case 2:
		enemy_climb_up_left(object, step);
		break;
	case 3:
		enemy_climb_up_right(object, step);
		break;
	case 4:
		enemy_hop_down_front(object, step);
		break;
	case 5:
		enemy_hop_down_back(object, step);
		break;
	case 6:
		enemy_hop_down_left(object, step);
		break;
	case 7:
		enemy_hop_down_right(object, step);
		break;
	}
	check_floor(object);
}
