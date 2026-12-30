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

/* Action 19 of the enemies: does nothing. */
void empty_action_19(void)
{
}

/* Runs the reaction to a hit an enemy is in (flinching, knocked down, getting up, dying...). Not zero if
   the enemy is gone and there is nothing left to do with it. */
static bool enemy_run_reaction(struct object *object)
{
	uint8_t step = object->action_step;
	bool left_caller = false;

	switch (object->action & 0x7F)
	{
	case ENEMY_FLINCH_FROM_BEHIND:
		enemy_flinch_from_behind(object, step);
		break;
	case ENEMY_FLINCH_HARD:
		enemy_flinch_from_third_move(object, step);
		break;
	case ENEMY_KNOCKED_FORWARD:
		enemy_knocked_forward(object, step);
		break;
	case ENEMY_KNOCKED_BACK:
		enemy_knocked_back(object, step);
		break;
	case ENEMY_GET_UP:
		enemy_get_up(object, step);
		break;
	case ENEMY_DIE:
		left_caller = enemy_die(object, step);
		break;
	case ENEMY_DROP:
		enemy_drop(object, step);
		break;
	case ENEMY_SENT_FLYING:
		enemy_sent_flying(object, step);
		break;
	case ENEMY_SPIN_BACKWARD:
		enemy_spin_backward(object, step);
		break;
	case ENEMY_FLINCH:
		enemy_flinch_from_first_move(object, step);
		break;
	case ENEMY_DEFEATED_FORWARD:
		left_caller = enemy_defeated_forward(object, step);
		break;
	case ENEMY_DEFEATED_BACKWARD:
		left_caller = enemy_defeated_backward(object, step);
		break;
	case ENEMY_PIT:
		left_caller = enemy_pit(object, step);
		break;
	}
	return left_caller;
}

/* Runs the enemy's shared hit reaction by action; then, while cemetery_scroll is under 1,280, drops it
   into the pit reaction where there is no floor, else stops it at the walls. */
void enemy_react_with_pits(struct object *object)
{
	if (enemy_run_reaction(object))
		return;
	if (ram.cemetery_scroll >= 1280)
	{
		check_floor(object);
		return;
	}
	if (object->action == ENEMY_PIT)
		return;
	if (floor_at_offset(object, 0) & 0x80)
	{
		object->action = ENEMY_PIT;
		object->action_step = 0;
	}
}

/* Runs the enemy's shared hit reaction by action; then stops it at the walls, unless it is in a defeat
   or pit action. */
void enemy_react_with_walls(struct object *object)
{
	if (enemy_run_reaction(object))
		return;
	if (object->action < ENEMY_DEFEATED_FORWARD)
		check_floor(object);
}

/* Unused: an enemy's action run through tables that hold no code. */
void unused_enemy_run_action(struct object *object)
{
	enemy_look_at_target(object, target_of(object));
	uint8_t action = object->action;
	action <<= 1;
	unused_enemy_run_action_jump(action);
}

/* Unused: jumps to the action's handler through a table that holds no code, so it stops the game. */
void unused_enemy_run_action_jump(uint8_t action)
{
	invalid_jump(action);
}

/* The enemy's target again, every 16 frames: the nearest player, or the one the fewest go after when that
   one has its share. If it is another one it leaves the side it held. Gives the target. */
static struct object *enemy_choose_target_again(struct object *object, struct object *target_player)
{
	object->retarget_time = 16;
	set_previous_target(target_player);
	if (--target_player->player.attackers < 0)
		target_player->player.attackers = 0;
	target_player = enemy_target_nearest_player(object);
	if (ram.attackers_per_player_limit <= (uint8_t)target_player->player.attackers)
	{
		find_least_attacked_player();
		target_player = least_attacked_player();
		set_target(object, target_player);
	}
	target_player->player.attackers++;
	if (target_player != previous_target())
	{
		enemy_leave_side_if_holding(object, previous_target());
		target_player = target_of(object);
	}
	return target_player;
}

/* An enemy's thinking state: looks at its target (every 16 frames the nearest player again, or the one
   the fewest go after when the nearest has its share), takes or gives back a side of it, and, on the
   screen with the target in one of its behaviour's ranges, may start an attack by the range's chance;
   otherwise runs a move its behaviour picks by chance, then checks the floor and any step to climb. */
void enemy_think(struct object *object)
{
	struct object *target_player = target_of(object);

	enemy_look_at_target(object, target_player);
	if (--object->retarget_time == 0)
		target_player = enemy_choose_target_again(object, target_player);
	if (ram.boss_beaten)
	{
		object->flags = OBJECT_FREE;
		return;
	}
	if (object->z != object->floor_z)
		apply_gravity(object);
	if (object->parameter != 0)
	{
		if (object->parameter != 1)
		{
			if (object->parameter == 2 && target_player->player.sides_taken < 0xC0)
			{
				object->parameter = 0;
				object->timer = 0;
			}
			enemy_pick_action(object, target_player);
			return;
		}
		if (object->target_dx < 80)
		{
			if (object->target_dy < 80)
			{
				enemy_pick_action(object, target_player);
				return;
			}
		}
		enemy_leave_side(object, target_player);
		enemy_pick_action(object, target_player);
		return;
	}
	if (target_player->player.sides_taken >= 0xC0)
	{
		object->parameter = 2;
		object->timer = 0;
		enemy_pick_action(object, target_player);
		return;
	}
	if (object->target_dx >= 64 || object->target_dy >= 64)
	{
		enemy_pick_action(object, target_player);
		return;
	}
	object->parameter = 1;
	object->timer = 0;
	if (object->target_direction <= TURN / 4)
	{
		enemy_take_right_side(object, target_player);
		return;
	}
	enemy_take_left_side(object, target_player);
}

/* Takes the left side of its target, marked in sides_taken, or the right one when another enemy already
   has it. */
void enemy_take_left_side(struct object *object, struct object *target_player)
{
	uint8_t taken_sides = target_player->player.sides_taken;

	if (taken_sides & 0x80)
	{
		enemy_take_right_side(object, target_player);
		return;
	}
	target_player->player.sides_taken = taken_sides | 0x80;
	object->enemy.side &= 0x7F;
	enemy_pick_action(object, target_player);
}

/* Takes the right side of its target, marked in sides_taken, or the left one when another enemy already
   has it. */
void enemy_take_right_side(struct object *object, struct object *target_player)
{
	uint8_t sides = target_player->player.sides_taken;

	if (sides & 0x40)
	{
		enemy_take_left_side(object, target_player);
		return;
	}
	target_player->player.sides_taken = sides | 0x40;
	object->enemy.side |= 0x80;
	enemy_pick_action(object, target_player);
}

/* Starts one of the range's attacks, by the chance its behaviour gives each; with none it goes on moving. */
static void enemy_pick_attack(struct object *object, const struct attack_range *range, const struct attack_range *first_range)
{
	uint8_t roll = enemy_random();
	const uint8_t *range_bytes = LIST_OF(ENEMY_DATA(object), uint8_t, object->behaviour + 0x28) + (uint16_t)(range - first_range) * 12;
	uint8_t choice = 4;

	for (;;)
	{
		uint8_t action_chance = range_bytes[7 + choice];
		uint8_t remaining_roll = roll;

		roll -= action_chance;
		if (remaining_roll < action_chance)
			break;
		choice--;
		if (choice == 0)
		{
			enemy_go_on_moving(object);
			return;
		}
	}
	object->action = range_bytes[3 + choice];
	object->state = 3;
	object->action_step = 0;
	object->x_speed = 0;
	object->y_speed = 0;
	object->z_speed = 0;
}

/* An enemy's action: when its target is down it gives the side back; an attack of its behaviour's, by
   the range's chance, when the target is in reach on the same floor; else the action it had, until its
   timer runs out, then one its behaviour picks. */
void enemy_pick_action(struct object *object, struct object *target_player)
{
	if ((target_player->state & 0x80) && object->parameter == 1)
	{
		enemy_leave_side(object, target_player);
		object->parameter = 3;
		object->timer = 0;
		enemy_go_on_moving(object);
		return;
	}
	if (object->timer == 0)
	{
		enemy_pick_move(object);
		return;
	}
	if (!enemy_on_screen(object) || (target_player->state & 0x80))
	{
		enemy_go_on_moving(object);
		return;
	}
	int16_t floor_difference = target_player->floor_z - object->floor_z;
	uint16_t floor_distance = floor_difference < 0 ? -floor_difference : floor_difference;
	if (floor_distance > 32 || object->z != object->floor_z)
	{
		enemy_go_on_moving(object);
		return;
	}
	const struct attack_range *first_range = LIST_OF(ENEMY_DATA(object), struct attack_range, object->behaviour + 0x28);
	const struct attack_range *range = enemy_find_attack_range(object, first_range);
	if (range == NULL || range->chance <= enemy_random())
	{
		enemy_go_on_moving(object);
		return;
	}
	enemy_pick_attack(object, range, first_range);
}

/* No attack this time: the move it had while its timer runs, else another one. */
void enemy_go_on_moving(struct object *object)
{
	if (object->timer != 0)
	{
		enemy_do_move(object);
		return;
	}
	enemy_pick_move(object);
}

/* Picks a move by its behaviour's chances, then does it. */
void enemy_pick_move(struct object *object)
{
	const uint8_t *state_record = LIST_OF(ENEMY_DATA(object), uint8_t, object->behaviour + object->parameter * 8);
	uint8_t roll = enemy_random();
	uint8_t choice = 4;

	state_record += 3;
	for (;;)
	{
		uint8_t action_chance = state_record[choice];
		uint8_t roll_before = roll;

		roll -= action_chance;
		if (roll_before < action_chance)
			break;
		choice--;
		if (choice == 0)
		{
			state_record -= 3;
			object->action = state_record[choice];
			object->action_step = 0;
			enemy_do_move(object);
			return;
		}
	}
	choice--;
	state_record -= 3;
	object->action = state_record[choice];
	object->action_step = 0;
	enemy_do_move(object);
}

/* Runs the enemy's move by its step, then checks the floor and any step to climb. */
void enemy_do_move(struct object *object)
{
	uint8_t step = object->action_step;

	switch (object->action & 0x7F)
	{
	case ENEMY_WALK_TO_TARGET:
		enemy_walk_to_target(object, step);
		break;
	case ENEMY_LINE_UP_WITH_TARGET:
		enemy_line_up_with_target(object, step);
		break;
	case ENEMY_KEEP_DISTANCE:
		enemy_keep_distance(object, step);
		break;
	case ENEMY_BACK_OFF:
		enemy_back_off(object, step);
		break;
	case ENEMY_STAND_STILL:
		enemy_stand_still();
		break;
	case ENEMY_STEP_TOWARD_TARGET:
		enemy_step_toward_target(object, step);
		break;
	case ENEMY_CIRCLE_TARGET:
		enemy_circle_target(object, step);
		break;
	case ENEMY_RUSH_AT_TARGET:
		enemy_rush_at_target(object, step);
		break;
	case ENEMY_LINE_UP_AND_PACE:
		enemy_line_up_and_pace(object, step);
		break;
	case ENEMY_WAIT_WHILE_TARGET_DOWN:
		enemy_wait_while_target_down(object, step);
		break;
	case ENEMY_LINE_UP_NEAR_TARGET:
		enemy_line_up_near_target(object, step);
		break;
	case ENEMY_WANDER:
		enemy_wander(object, step);
		break;
	case ENEMY_WALK_TO_TARGET_SIDE:
		enemy_walk_to_target_side(object, step);
		break;
	case ENEMY_GET_AROUND:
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
	if (object->z != object->floor_z)
		land_if_falling(object);
	enemy_look_at_target(object, target_of(object));
	uint8_t step = object->action_step;
	switch (object->action)
	{
	case ATTACK_GOON_WAIT_THEN_STRIKE:
		goon_wait_then_strike(object, step);
		break;
	case ATTACK_GOON_WAIT_THEN_STRIKE_2:
		goon_wait_then_strike_2(object, step);
		break;
	case ATTACK_GOON_QUICK_STRIKE:
		goon_quick_strike(object, step);
		break;
	case ATTACK_GOON_QUICK_STRIKE_2:
		goon_quick_strike_2(object, step);
		break;
	case ATTACK_GOON_JUMP_ATTACK:
		goon_jump_attack(object, step);
		break;
	case ATTACK_GOON_JUMP_UP_OR_GRAB:
		goon_jump_up_or_grab(object, step);
		break;
	case ATTACK_HAT_GOON_THROW_HAT:
		hat_goon_throw_hat(object, step);
		break;
	case ATTACK_GOON_STRIKE_AND_RUN:
		goon_strike_and_run(object, step);
		break;
	case ATTACK_FIREMAN_GOON_THROW:
		fireman_goon_throw_update(object, step);
		break;
	case ATTACK_FAT_GOON_WALK_UP_STRIKE:
		fat_goon_walk_up_strike_update(object, step);
		break;
	case ATTACK_FAT_GOON_BODY_SLAM:
		fat_goon_body_slam_update(object, step);
		break;
	case ATTACK_FAT_GOON_STRIKE:
		fat_goon_strike_update(object, step);
		break;
	case ATTACK_FAT_GOON_REACH_STRIKE:
		fat_goon_reach_strike_update(object, step);
		break;
	case ATTACK_FAT_GOON_IDLE_ACTION:
		fat_goon_idle_action_update(step);
		break;
	case ATTACK_FAT_GOON_HEAVY_STRIKE:
		fat_goon_heavy_strike_update(object, step);
		break;
	case ATTACK_GOON_GRAB:
		goon_grab(object, step);
		break;
	case ATTACK_ONE_EARED_RABBIT_STRIKE:
		one_eared_rabbit_strike_update(object, step);
		break;
	case ATTACK_UMBRELLA_GOON_STRIKE:
		umbrella_goon_strike(object, step);
		break;
	case ATTACK_UMBRELLA_GOON_CHARGE:
		umbrella_goon_charge(object, step);
		break;
	case ATTACK_UMBRELLA_GOON_LONG_STRIKE:
		umbrella_goon_long_strike(object, step);
		break;
	case ATTACK_SHOVEL_GOON_STRIKE:
		shovel_goon_strike(object, step);
		break;
	case ATTACK_SHOVEL_GOON_FAR_STRIKE:
		shovel_goon_far_strike(object, step);
		break;
	case ATTACK_UMBRELLA_GOON_QUICK_STRIKE:
		umbrella_goon_quick_strike(object, step);
		break;
	case ATTACK_GOON_DASH_STRIKE:
		goon_dash_strike(object, step);
		break;
	case ATTACK_GOON_KEEP_DISTANCE:
		goon_keep_distance(object, step);
		break;
	case ATTACK_NOTHING:
		empty_action_19();
		break;
	case ATTACK_ZOMBIE_SWIPE:
		zombie_swipe_action(object, step);
		break;
	case ATTACK_BOMB_GOON_THROW:
		bomb_goon_throw(object, step);
		break;
	case ATTACK_CLOWN_ON_BALL_STRIKE:
		clown_on_ball_strike_update(object, step);
		break;
	case ATTACK_ZOMBIE_BURROW:
		zombie_burrow_action(object, step);
		break;
	case ATTACK_CLOWN_ON_BALL_JUMP:
		clown_on_ball_jump_update(object, step);
		break;
	case ATTACK_CLOWN_ON_BALL_CHARGE:
		clown_on_ball_charge_update(object, step);
		break;
	case ATTACK_CLOWN_ON_BALL_PAUSE:
		clown_on_ball_pause_update(object, step);
		break;
	case ATTACK_ZOMBIE_LEAP:
		zombie_leap_action(object, step);
		break;
	case ATTACK_LUMBERJACK_AXE:
		lumberjack_axe_action(object, step);
		break;
	case ATTACK_ROBOT_NEAR_SHOCK:
		robot_near_shock_action(object, step);
		break;
	case ATTACK_ROBOT_FAR_SHOCK:
		robot_far_shock_action(object, step);
		break;
	case ATTACK_ROBOT_PUNCH:
		robot_punch_action(object, step);
		break;
	case ATTACK_GORILLA_PUNCH:
		gorilla_punch_action(object, step);
		break;
	case ATTACK_GOON_APPROACH_STRIKE:
		goon_approach_strike(object, step);
		break;
	case ATTACK_ROBOT_COMBO:
		robot_combo_action(object, step);
		break;
	case ATTACK_FAT_GOON_BUMP:
		fat_goon_bump_update(object, step);
		break;
	case ATTACK_ROBOT_LAUNCH_PART:
		robot_launch_part_action(object, step);
		break;
	case ATTACK_NINJA_SLASH:
		ninja_slash_action(object, step);
		break;
	case ATTACK_GORILLA_LEAP:
		gorilla_leap_action(object, step);
		break;
	case ATTACK_NINJA_THROW:
		ninja_throw_action(object, step);
		break;
	case ATTACK_NINJA_JUMP_ATTACK:
		ninja_jump_attack_action(object, step);
		break;
	case ATTACK_NINJA_RUSH:
		ninja_rush_action(object, step);
		break;
	case ATTACK_NINJA_HOP_STRIKE:
		ninja_hop_strike_action(object, step);
		break;
	case ATTACK_ZOMBIE_GRAB:
		zombie_grab_action(object, step);
		break;
	case ATTACK_NINJA_VANISH:
		ninja_vanish_action(object, step);
		break;
	case ATTACK_SHOVEL_GOON_CLOSE_STRIKE:
		shovel_goon_close_strike(object, step);
		break;
	case ATTACK_CLOWN_ON_BALL_HOP:
		clown_on_ball_hop_update(object, step);
		break;
	case ATTACK_GORILLA_BACK_OFF:
		gorilla_back_off_action(object, step);
		break;
	case ATTACK_ONE_EARED_RABBIT_STEP_BACK:
		one_eared_rabbit_step_back_update(object, step);
		break;
	case ATTACK_NINJA_CROUCH_STRIKE:
		ninja_crouch_strike_action(object, step);
		break;
	case ATTACK_FAT_GOON_GRAB:
		fat_goon_grab_update(object, step);
		break;
	case ATTACK_ROBOT_ADVANCE_SHOCK:
		robot_advance_shock_action(object, step);
		break;
	case ATTACK_DONUT_ROLL:
		donut_roll_action(object, step);
		break;
	case ATTACK_DONUT_THROW:
		donut_throw_action(object, step);
		break;
	case ATTACK_KNIGHT_STRIKE:
		knight_strike_action(object, step);
		break;
	case ATTACK_GOON_BACK_OFF:
		goon_back_off(object, step);
		break;
	case ATTACK_FAT_GOON_BACK_OFF:
		fat_goon_back_off_update(object, step);
		break;
	}
	check_floor(object);
}

/* An enemy's hit reaction state: runs the reaction it is in (flinching, knocked down, getting up,
   dying...) and, unless it is gone, checks the floor. */
void enemy_hit_reaction(struct object *object)
{
	if (!enemy_run_reaction(object))
	{
		if (object->flags != OBJECT_FREE)
			check_floor(object);
	}
}

/* An enemy's climbing state: runs the climb up or the hop down a step the floor check started, the way
   it met the step, and checks the floor. */
void enemy_climb(struct object *object)
{
	uint8_t step = object->action_step;

	switch (object->action & 0x7F)
	{
	case ENEMY_CLIMB_UP_FRONT:
		enemy_climb_up_front(object, step);
		break;
	case ENEMY_CLIMB_UP_BACK:
		enemy_climb_up_back(object, step);
		break;
	case ENEMY_CLIMB_UP_LEFT:
		enemy_climb_up_left(object, step);
		break;
	case ENEMY_CLIMB_UP_RIGHT:
		enemy_climb_up_right(object, step);
		break;
	case ENEMY_HOP_DOWN_FRONT:
		enemy_hop_down_front(object, step);
		break;
	case ENEMY_HOP_DOWN_BACK:
		enemy_hop_down_back(object, step);
		break;
	case ENEMY_HOP_DOWN_LEFT:
		enemy_hop_down_left(object, step);
		break;
	case ENEMY_HOP_DOWN_RIGHT:
		enemy_hop_down_right(object, step);
		break;
	}
	check_floor(object);
}
