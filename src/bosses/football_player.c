/**
 *    Name:        bosses/football_player.c
 *    Description: stage 4's boss (type 19, kind 92), its football and its charge's line
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Runs the football player, stage 4's boss: shows its gauge and runs its state */
void football_player(struct object *object, struct object *enemy_handlers)
{
	uint8_t gauge_number = 0;
	uint16_t piece_health_by_players = 0, states = 0;
	uint8_t phase = 0;

	piece_health_by_players = football_player_gauge_healths_ADDRESS;
	gauge_number = 2u;
	stage_boss_set_gauge(object, piece_health_by_players, gauge_number);
	phase = object->football_player.phase;
	states = football_player_states_ADDRESS;
	switch ((int8_t)(uint8_t)((uint32_t)phase << 1))
	{
	case 0:
		football_player_start(object);
		return;
	case 2:
		leftover_y = states;
		football_player_wait_cue(object);
		return;
	case 4:
	case 38:
		football_player_stand(object, enemy_handlers);
		return;
	case 6:
		football_player_run_at_target(object, enemy_handlers);
		return;
	case 8:
		football_player_wander(object, enemy_handlers);
		return;
	case 10:
		leftover_y = states;
		football_player_appear(object);
		return;
	case 12:
		leftover_y = states;
		football_player_ready(object);
		return;
	case 14:
		football_player_tackle(object, enemy_handlers);
		return;
	case 16:
		football_player_rest(object, enemy_handlers);
		return;
	case 18:
		football_player_throw(object, enemy_handlers);
		return;
	case 20:
		football_player_throwing(object, enemy_handlers);
		return;
	case 22:
		football_player_charge_windup(object, enemy_handlers);
		return;
	case 24:
		football_player_charge(object, enemy_handlers);
		return;
	case 26:
		football_player_hurt_pose(object, enemy_handlers);
		return;
	case 28:
		football_player_hurt_pose_wait(object, enemy_handlers);
		return;
	case 30:
		leftover_y = states;
		football_player_flinch(object);
		return;
	case 32:
		leftover_y = states;
		football_player_knocked_back(object);
		return;
	case 34:
		leftover_y = states;
		football_player_knocked_out(object);
		return;
	case 36:
		leftover_y = states;
		football_player_defeated(object);
		return;
	case 40:
		football_player_start_tackle(object, enemy_handlers);
		return;
	}
}

/* The football it throws: a hit box with damage for 15 frames */
void football_thrown(struct object *object)
{
	uint16_t box = 0;
	uint8_t flight_frames = 0;

	if ((object->flags & 4u) == 0u)
	{
		flight_frames = object->football_thrown.flight_frames;
		object->football_thrown.flight_frames = flight_frames - 1u;
		if (flight_frames == 1u)
			object->flags = 0u;
		return;
	}
	stage_boss_activate(object);
	object->kind = 0x92u;
	object->animation = 0x88u;
	box = football_box_ADDRESS;
	stage_boss_set_hit_box(object, box);
	object->box_dz = 0u;
	object->damage = 8u;
	object->attack = 0xAu;
	object->football_thrown.flight_frames = 0x15u;
}

/* One of the 8 pieces of the line its charge puts in, each from the one before; the 1st, 4th and 7th
   hurt */
struct object *football_line_piece(struct object *object, struct object *child)
{
	uint32_t carry = 0;
	uint8_t dx = 0, flags = 0, piece_number = 0, step = 0;
	uint16_t box = 0, child_object = 0;
	uint8_t piece_step = 0, step_before = 0, pieces_out = 0, pieces_before = 0, early_step_before = 0, life_frames = 0, line_piece_number = 0, piece_index = 0, attributes = 0;
	uint16_t piece_record = 0, shift_x = 0, piece_x = 0, moved_x = 0;
	uint32_t kind_halfword = 0, kind_halfword_2 = 0;

	if ((object->flags & 4u) == 0u)
	{
		piece_step = (uint8_t)object->target_dy;
		step = piece_step;
		if (step == 4u)
		{
			step_before = (uint8_t)object->target_dy;
			object->target_dy = (object->target_dy & 0xFF00u) | (step_before + 1u & 0xFFu);
			pieces_out = io_read8(object_group_count);
			if ((int8_t)pieces_out < 7)
			{
				pieces_before = io_read8(object_group_count);
				io_write8(object_group_count, pieces_before + 1u);
				child_object = football_line_piece_child_ADDRESS;
				spawn_list_2_child(object, child_object, &child, &carry);
			}
		}
		else if ((int8_t)step <= 4)
		{
			early_step_before = (uint8_t)object->target_dy;
			object->target_dy = (object->target_dy & 0xFF00u) | (early_step_before + 1u & 0xFFu);
		}
		life_frames = object->football_line_piece.life_frames;
		object->football_line_piece.life_frames = life_frames - 1u;
		if (life_frames == 1u)
			object->flags = 0u;
		return child;
	}
	flags = 0x80u;
	line_piece_number = io_read8(object_group_count);
	piece_number = line_piece_number;
	if (line_piece_number != 0u && piece_number != 3u && piece_number != 6u)
	{
		object->flags = flags;
		piece_index = io_read8(object_group_count);
		piece_record = football_player_line_pieces_ADDRESS + (int8_t)((uint32_t)piece_index << 1);
		kind_halfword = 0x9200u | LINE_PIECE(piece_record)->animation;
		object->kind = (uint8_t)(kind_halfword >> 8u);
		object->animation = (uint8_t)kind_halfword;
		dx = LINE_PIECE(piece_record)->dx;
		attributes = object->attributes;
		if ((attributes & 0x40u) != 0u)
			dx = 0u - dx;
		shift_x = (int8_t)dx;
		piece_x = object->x;
		moved_x = shift_x + piece_x;
		object->x = moved_x;
		object->football_line_piece.life_frames = 0x13u;
		return child;
	}
	box = football_line_piece_box_ADDRESS;
	stage_boss_set_hit_box(object, box);
	object->box_dz = 1u;
	object->damage = 0xCu;
	object->attack = 5u;
	flags = 0xC0u;
	object->flags = flags;
	piece_index = io_read8(object_group_count);
	piece_record = football_player_line_pieces_ADDRESS + (int8_t)((uint32_t)piece_index << 1);
	kind_halfword_2 = 0x9200u | LINE_PIECE(piece_record)->animation;
	object->kind = (uint8_t)(kind_halfword_2 >> 8u);
	object->animation = (uint8_t)kind_halfword_2;
	dx = LINE_PIECE(piece_record)->dx;
	attributes = object->attributes;
	if ((attributes & 0x40u) != 0u)
		dx = 0u - dx;
	shift_x = (int8_t)dx;
	piece_x = object->x;
	moved_x = shift_x + piece_x;
	object->x = moved_x;
	object->football_line_piece.life_frames = 0x13u;
	return child;
}

/* Sets the football player up: kind, health, its first state, and the marker the story uses */
void football_player_start(struct object *object)
{
	uint32_t carry = 0;
	uint16_t animation_number = 0, ignored16 = 0, ignored16_2 = 0, state_wait = 0;
	struct object *marker = NULL;
	uint8_t old_line_cue = 0;
	uint16_t football_y = 0, lowered_y = 0, z = 0, dropped_z = 0;

	stage_boss_activate(object);
	object->kind = 0x92u;
	object->vitality = 0xA0u;
	object->football_player.flinch_health = 0xA0u;
	object->football_player.attack_health = 0xA0u;
	object->attributes = 0x20u;
	state_wait = 0x100u;
	animation_number = 0x8200u;
	stage_boss_set_state(object, state_wait, animation_number);
	football_y = object->y;
	lowered_y = football_y + 0x30u;
	object->y = lowered_y;
	z = object->z;
	dropped_z = z - 0x30u;
	object->z = dropped_z;
	object->football_player.hurt_pose = 0x14u;
	object->entrance_pending = 0x14u;
	old_line_cue = io_read8(object_group_count);
	io_write8(object_group_count, 0u);
	leftover_y = football_player_child_ADDRESS;
	vector_spawn_child(object, &ignored16, &marker, &ignored16_2, &carry);
	io_write16(stage_kept_object, ADDRESS(marker));
}

/* Waits for the story to set the cue in 184A, then drops to the floor */
void football_player_wait_cue(struct object *object)
{
	uint8_t line_cue = 0;
	uint16_t football_y = 0;

	line_cue = io_read8(object_group_count);
	if (line_cue == 0u)
		return;
	object->football_player.phase = 5u;
	object->football_player.wait = 0x14u;
	football_y = object->y;
	object->y = football_y - 0x30u;
	object->z = 0u;
	object->attributes = 0u;
	object->entrance_pending = 0u;
	leftover_y = 0x514u;
}

/* After its wait, marks the boss entering and starts its entrance animation */
void football_player_appear(struct object *object)
{
	uint16_t animation_number = 0, state_wait = 0;
	uint8_t wait = 0;

	wait = object->football_player.wait;
	object->football_player.wait = wait - 1u;
	if (wait != 1u)
		return;
	ram.boss_arrived = 1u;
	object->football_player.charge_wait = 0x86u - ram.rank - ram.rank;
	leftover_y = 0x600u;
	state_wait = 0x600u;
	animation_number = 0x8300u;
	stage_boss_set_state(object, state_wait, animation_number);
}

/* At its entrance's end takes its stance, hit box and flags and looks for a player to tackle */
void football_player_ready(struct object *object)
{
	uint32_t player_near = 0;
	uint8_t next_state = 0, next_wait = 0, place_high = 0, place_low = 0;
	uint16_t animation_number = 0, box = 0, ignored16 = 0, state_wait = 0;
	struct object *player = NULL;
	uint8_t animation_flags = 0, attack_health = 0, vitality = 0, vitality_2 = 0;

	animation_flags = object->animation_flags;
	if ((animation_flags & 1u) == 0u)
		return;
	ram.boss_arrived = 0u;
	state_wait = 0x214u;
	animation_number = 0x8000u;
	stage_boss_set_state(object, state_wait, animation_number);
	box = football_player_box_ADDRESS;
	stage_boss_set_hit_box(object, box);
	object->flags = (object->flags & ~4u) | 0xC0u;
	place_high = 0u;
	place_low = 0x3Cu;
	ram.reach_x = ((uint32_t)place_high << 8) | place_low;
	ram.reach_y = 0xC;
	stage_boss_find_near_player(object, &player, &ignored16, &player_near);
	if (player_near == 0u)
	{
		football_player_check_hit(object, player);
		return;
	}
	attack_health = object->football_player.attack_health;
	vitality = object->vitality;
	if ((uint8_t)(attack_health - vitality) < 0xCu)
	{
		player = OBJECT(0x7DA5u);
		next_wait = football_player_attack_delays_by_players[(int8_t)ram.player_count - 1];
		next_state = 0x14u;
	}
	else
	{
		vitality_2 = object->vitality;
		object->football_player.attack_health = vitality_2;
		next_state = 0x14u;
		next_wait = 1u;
	}
	object->target_dy = ((uint32_t)next_state << 8) | next_wait;
	object->x_speed = 0;
	object->y_speed = 0;
	football_player_start_tackle(object, player);
}

/* Waits, then rests, charges or runs at the nearest player */
void football_player_stand(struct object *object, struct object *enemy_handlers)
{
	uint8_t wait = 0, runs_to_rest = 0, charge_wait = 0;

	wait = object->football_player.wait;
	object->football_player.wait = wait - 1u;
	if (wait != 1u)
	{
		football_player_check_hit(object, enemy_handlers);
		return;
	}
	runs_to_rest = object->football_player.runs_to_rest;
	object->football_player.runs_to_rest = runs_to_rest - 1u;
	if (runs_to_rest == 1u)
	{
		football_player_start_rest(object, enemy_handlers);
		return;
	}
	charge_wait = object->football_player.charge_wait;
	object->football_player.charge_wait = charge_wait - 1u;
	if (charge_wait == 1u)
	{
		football_player_start_charge(object, enemy_handlers);
		return;
	}
	football_player_start_run(object);
}

/* Runs at the nearest player */
void football_player_start_run(struct object *object)
{
	uint8_t direction = 0;
	uint16_t animation_number = 0, direction_word = 0, state_wait = 0;
	struct object *chase_target = NULL;

	state_wait = 0x300u;
	animation_number = 0x8100u;
	stage_boss_set_state(object, state_wait, animation_number);
	chase_target = vector_choose_nearest_player(object);
	object->football_player.chase_target = ADDRESS(chase_target);
	direction_word = stage_boss_offset_ahead_of(chase_target);
	direction_word = vector_direction_to_offset(object, chase_target, direction_word);
	direction = (uint8_t)(direction_word >> 8);
	object->football_player.direction = direction;
	object->football_player.speed = 0x10u;
	football_player_check_hit(object, chase_target);
}

/* Starts a rest (animation 85); its count of 1E goes to 003C instead of its own field 3C */
void football_player_start_rest(struct object *object, struct object *enemy_handlers)
{
	uint16_t animation_number = 0, state_wait = 0;

	io_write8(0x3Cu, 0x1Eu);
	state_wait = 0x800u;
	animation_number = 0x8500u;
	stage_boss_set_state(object, state_wait, animation_number);
	football_player_check_hit(object, enemy_handlers);
}

/* Runs turning toward its target until its charge is due, now and then wandering */
void football_player_run_at_target(struct object *object, struct object *enemy_handlers)
{
	uint32_t negative = 0, overflow = 0;
	uint8_t direction = 0, turn = 0;
	uint16_t direction_word = 0, heading = 0;
	struct object *target = NULL;
	uint8_t charge_wait = 0, runs_to_rest = 0, direction_2 = 0, direction_3 = 0, speed = 0;
	struct object *chase_target = NULL;

	charge_wait = object->football_player.charge_wait;
	object->football_player.charge_wait = charge_wait - 1u;
	if (charge_wait == 1u)
	{
		football_player_start_charge(object, enemy_handlers);
		return;
	}
	runs_to_rest = object->football_player.runs_to_rest;
	object->football_player.runs_to_rest = runs_to_rest - 1u;
	if (runs_to_rest == 1u)
	{
		football_player_start_rest(object, enemy_handlers);
		return;
	}
	chase_target = OBJECT(object->football_player.chase_target);
	target = chase_target;
	direction_word = stage_boss_offset_ahead_of(target);
	direction_word = vector_direction_to_offset(object, target, direction_word);
	direction = (uint8_t)(direction_word >> 8);
	direction_2 = object->football_player.direction;
	negative = (uint8_t)(direction - direction_2) >> 7;
	overflow = (uint32_t)(int8_t)direction - (int8_t)direction_2 != (uint32_t)(int8_t)(direction - direction_2);
	if (direction == direction_2)
		turn = 0x1Cu;
	else
	{
		if ((negative ^ overflow) == 0u)
		{
			if (overflow)
			{
				turn = 0xF9u;
				object->football_player.turn = turn;
				direction_3 = object->football_player.direction;
				turn += direction_3;
				object->football_player.direction = turn;
				speed = object->football_player.speed;
				heading = ((uint32_t)turn << 8) | speed;
				vector_set_speed_by_direction(object, heading);
				if ((ram.random_number & 0x7Fu) != 0u)
				{
					football_player_run(object, target);
					return;
				}
				object->football_player.phase = 4u;
				object->football_player.wait = 0x78u;
				object->football_player.turn = 5;
				football_player_run(object, target);
				return;
			}
			turn = 7u;
			object->football_player.turn = turn;
			direction_3 = object->football_player.direction;
			turn += direction_3;
			object->football_player.direction = turn;
			speed = object->football_player.speed;
			heading = ((uint32_t)turn << 8) | speed;
			vector_set_speed_by_direction(object, heading);
			if ((ram.random_number & 0x7Fu) != 0u)
			{
				football_player_run(object, target);
				return;
			}
			object->football_player.phase = 4u;
			object->football_player.wait = 0x78u;
			object->football_player.turn = 5;
			football_player_run(object, target);
			return;
		}
		if (overflow)
			turn = 7u;
		else
			turn = 0xF9u;
	}
	object->football_player.turn = turn;
	direction_3 = object->football_player.direction;
	turn += direction_3;
	object->football_player.direction = turn;
	speed = object->football_player.speed;
	heading = ((uint32_t)turn << 8) | speed;
	vector_set_speed_by_direction(object, heading);
	if ((ram.random_number & 0x7Fu) != 0u)
	{
		football_player_run(object, target);
		return;
	}
	object->football_player.phase = 4u;
	object->football_player.wait = 0x78u;
	object->football_player.turn = 5;
	football_player_run(object, target);
}

/* Winds up its charge (unhurtable with three or more players) */
void football_player_start_charge(struct object *object, struct object *hitter)
{
	uint16_t animation_number = 0, state_wait = 0;
	uint8_t new_state = 0, wait_time = 0;

	if ((int8_t)ram.player_count > 2)
		stage_boss_shield(object);
	ram.players_share = ram.player_count >> 1;
	object->football_player.charge_wait = 0x86u - ram.players_share - ram.players_share;
	new_state = 0xBu;
	wait_time = 0x12u;
	state_wait = ((uint32_t)new_state << 8) | wait_time;
	animation_number = 0x8900u;
	stage_boss_set_state(object, state_wait, animation_number);
	football_player_check_hit(object, hitter);
}

/* Runs turning at random for its wait, then at its target again */
void football_player_wander(struct object *object, struct object *chase_target)
{
	uint8_t direction = 0, turn = 0;
	uint16_t heading = 0;
	uint8_t wait = 0, runs_to_rest = 0, turn_2 = 0, turn_3 = 0, direction_2 = 0, speed = 0;

	wait = object->football_player.wait;
	object->football_player.wait = wait - 1u;
	if (wait == 1u)
	{
		object->football_player.phase = 3u;
		chase_target = vector_choose_nearest_player(object);
		object->football_player.chase_target = ADDRESS(chase_target);
	}
	runs_to_rest = object->football_player.runs_to_rest;
	object->football_player.runs_to_rest = runs_to_rest - 1u;
	if (runs_to_rest == 1u)
	{
		football_player_start_rest(object, chase_target);
		return;
	}
	turn_2 = object->football_player.turn;
	turn = turn_2;
	if ((ram.random_number & ~0xFu) == 0u)
		object->football_player.turn = 0u - turn;
	turn_3 = object->football_player.turn;
	direction_2 = object->football_player.direction;
	direction = turn_3 + direction_2;
	object->football_player.direction = direction;
	speed = object->football_player.speed;
	heading = ((uint32_t)direction << 8) | speed;
	vector_set_speed_by_direction(object, heading);
	football_player_run(object, chase_target);
}

/* Moves it on its run, bounces off the screen's sides and decides to pose, throw, taunt or tackle */
void football_player_run(struct object *object, struct object *enemy_handlers)
{
	uint32_t negative = 0, carry = 0;
	uint8_t attributes = 0, cell = 0, next_state = 0, next_wait = 0, place_high = 0, place_low = 0;
	uint16_t animation_number = 0, floor_cell = 0, ignored16 = 0, limit = 0, state_wait = 0;
	struct object *player = NULL;
	uint8_t new_state = 0, wait_time = 0;
	uint8_t attributes_2 = 0, wrong_way = 0, wrong_way_2 = 0, x_fraction = 0, y_fraction = 0, vitality = 0, direction = 0, x_speed_2 = 0, x_high = 0, y_speed = 0, y_high = 0, vitality_2 = 0, hurt_pose = 0, direction_2 = 0, throw_wait = 0, attack_health = 0, vitality_3 = 0, vitality_4 = 0;
	uint16_t x_speed = 0, x_low_and_fraction = 0, x_speed_3 = 0, x_low_fraction = 0, y_low_and_fraction = 0, y_speed_2 = 0, y_low_fraction = 0;

	attributes = 0u;
	x_speed = object->x_speed;
	if ((int16_t)x_speed < 0)
		attributes = 0x40u;
	attributes_2 = object->attributes;
	if (((attributes ^ attributes_2) & 0x40u) == 0u)
		object->football_player.wrong_way = 0u;
	else
	{
		wrong_way = object->football_player.wrong_way;
		object->football_player.wrong_way = wrong_way + 1u;
		wrong_way_2 = object->football_player.wrong_way;
		if (wrong_way_2 >= 0x10u)
		{
			object->attributes = attributes;
			object->football_player.wrong_way = 0u;
		}
	}
	x_fraction = object->x_fraction;
	y_fraction = object->y_fraction;
	if (((x_fraction + y_fraction) & 0x3Cu) == 0u)
	{
		vitality = object->vitality;
		object->football_player.speed = ((uint16_t)((uint32_t)(uint8_t)(((uint8_t)(0xFFu - vitality) >> 1) + football_player_speed_ranges_by_rank[ram.rank >> 1]) * ram.random_number) >> 8) + 0x10u;
	}
	vector_floor_ahead(object, &floor_cell, &negative);
	cell = (uint8_t)(floor_cell >> 8);
	if ((cell & 0xFu) != 0u)
	{
		direction = object->football_player.direction;
		object->football_player.direction = direction - 0x80u;
		object->x_speed = 0;
		object->y_speed = 0;
	}
	else
	{
		x_speed_2 = (uint8_t)(object->x_speed >> 8u);
		ram.players_share = (uint16_t)(int8_t)x_speed_2 >> 8;
		x_low_and_fraction = (((uint32_t)(object->x & 0xFFu) << 8u) | object->x_fraction);
		x_speed_3 = object->x_speed;
		x_low_fraction = x_low_and_fraction;
		carry = (uint16_t)(x_low_fraction + x_speed_3) < x_low_fraction;
		place_low = (uint8_t)((uint16_t)(x_low_fraction + x_speed_3) >> 8);
		x_high = (uint8_t)(object->x >> 8u);
		place_high = x_high + ram.players_share + carry;
		limit = 0x30u;
		if ((int16_t)(((uint32_t)place_high << 8) | place_low) < 0x30)
		{
			object->x = limit;
			direction = object->football_player.direction;
			object->football_player.direction = direction - 0x80u;
			object->x_speed = 0;
			object->y_speed = 0;
		}
		else
		{
			limit = 0x180u;
			if ((int16_t)(((uint32_t)place_high << 8) | place_low) <= 0x180)
			{
				y_speed = (uint8_t)(object->y_speed >> 8u);
				ram.players_share = (uint16_t)(int8_t)y_speed >> 8;
				y_low_and_fraction = (((uint32_t)(object->y & 0xFFu) << 8u) | object->y_fraction);
				y_speed_2 = object->y_speed;
				y_low_fraction = y_low_and_fraction;
				carry = (uint16_t)(y_low_fraction + y_speed_2) < y_low_fraction;
				place_low = (uint8_t)((uint16_t)(y_low_fraction + y_speed_2) >> 8);
				y_high = (uint8_t)(object->y >> 8u);
				place_high = y_high + ram.players_share + carry;
				limit = 0x58u;
				if ((int16_t)(((uint32_t)place_high << 8) | place_low) < 0x58)
				{
					object->y = limit;
					direction = object->football_player.direction;
					object->football_player.direction = direction - 0x80u;
					object->x_speed = 0;
					object->y_speed = 0;
				}
				else
				{
					limit = 0x170u;
					if ((int16_t)(((uint32_t)place_high << 8) | place_low) > 0x170)
					{
						object->y = limit;
						direction = object->football_player.direction;
						object->football_player.direction = direction - 0x80u;
						object->x_speed = 0;
						object->y_speed = 0;
					}
				}
			}
			else
			{
				object->x = limit;
				direction = object->football_player.direction;
				object->football_player.direction = direction - 0x80u;
				object->x_speed = 0;
				object->y_speed = 0;
			}
		}
	}
	vitality_2 = object->vitality;
	if (vitality_2 < 0x60u)
	{
		hurt_pose = object->football_player.hurt_pose;
		if (hurt_pose != 0u)
		{
			object->football_player.hurt_pose = 0u;
			direction_2 = object->football_player.direction;
			if ((direction_2 & 0xE0u) == 0u)
			{
				state_wait = 0xD00u;
				animation_number = (floor_cell & 0xFFu) | 0x8C00u;
				stage_boss_set_state(object, state_wait, animation_number);
				football_player_check_hit(object, enemy_handlers);
				return;
			}
		}
	}
	throw_wait = object->football_player.throw_wait;
	object->football_player.throw_wait = throw_wait - 1u;
	if (throw_wait == 1u)
	{
		ram.players_share = (uint32_t)ram.player_count << 1;
		object->football_player.throw_wait = 0xC6u - ram.players_share - ram.players_share - ram.players_share;
		new_state = 9u;
		wait_time = 0x18u;
		state_wait = ((uint32_t)new_state << 8) | wait_time;
		animation_number = (floor_cell & 0xFFu) | 0x8600u;
		stage_boss_set_state(object, state_wait, animation_number);
		football_player_check_hit(object, enemy_handlers);
		return;
	}
	carry = stage_boss_any_player_down();
	if (carry == 0u)
	{
		place_high = 0u;
		place_low = 0x3Cu;
		ram.reach_x = ((uint32_t)place_high << 8) | place_low;
		ram.reach_y = 0xC;
		stage_boss_find_near_player(object, &player, &ignored16, &carry);
		if (carry == 0u)
		{
			football_player_check_hit(object, player);
			return;
		}
		attack_health = object->football_player.attack_health;
		vitality_3 = object->vitality;
		if ((uint8_t)(attack_health - vitality_3) < 0xCu)
		{
			player = OBJECT(0x7DA5u);
			next_wait = football_player_attack_delays_by_players[(int8_t)ram.player_count - 1];
			next_state = 0x14u;
		}
		else
		{
			vitality_4 = object->vitality;
			object->football_player.attack_health = vitality_4;
			next_state = 0x14u;
			next_wait = 1u;
		}
		object->target_dy = ((uint32_t)next_state << 8) | next_wait;
		object->x_speed = 0;
		object->y_speed = 0;
		football_player_start_tackle(object, player);
		return;
	}
	if (ram.player_count == 1u)
		state_wait = 0x13FEu;
	else
	{
		state_wait = 0x1350u;
		if ((ram.random_number & 3u) == 0u)
			state_wait = 0x1364u;
	}
	animation_number = (floor_cell & 0xFFu) | 0x9000u;
	stage_boss_set_state(object, state_wait, animation_number);
	football_player_check_hit(object, enemy_handlers);
}

/* After its wait, tackles: attack animation, hit box, unhurtable */
void football_player_start_tackle(struct object *object, struct object *enemy_handlers)
{
	uint16_t animation_number = 0, state_wait = 0;
	uint8_t wait = 0;

	wait = object->football_player.wait;
	object->football_player.wait = wait - 1u;
	if (wait != 1u)
	{
		football_player_check_hit(object, enemy_handlers);
		return;
	}
	state_wait = 0x728u;
	animation_number = 0x8400u;
	stage_boss_set_state(object, state_wait, animation_number);
	object->box_width = 0x1Cu;
	object->box_dx = 0x1C;
	stage_boss_shield(object);
	enemy_handlers = stage_boss_face_nearest_player(object);
	object->football_player.wrong_way = 0u;
	if (1u == 0u)
	{
		football_player_check_hit(object, enemy_handlers);
		return;
	}
	football_player_tackle(object, enemy_handlers);
}

/* Its tackle's damage on the attack frames, back to standing when done */
void football_player_tackle(struct object *object, struct object *enemy_handlers)
{
	uint32_t player_near = 0;
	uint8_t next_state = 0, next_wait = 0, place_high = 0, place_low = 0, throw_wait = 0;
	uint16_t animation_number = 0, box = 0, damage = 0, ignored16 = 0, state_wait = 0;
	uint8_t charge_wait = 0, charge_wait_2 = 0, throw_wait_2 = 0, throw_wait_3 = 0, wait = 0, attack_health = 0, vitality = 0, vitality_2 = 0;

	damage = 0xC0Au;
	stage_boss_attack_frame(object, damage);
	throw_wait = 1u;
	charge_wait = object->football_player.charge_wait;
	if (1u != charge_wait)
	{
		charge_wait_2 = object->football_player.charge_wait;
		object->football_player.charge_wait = charge_wait_2 - 1u;
	}
	throw_wait_2 = object->football_player.throw_wait;
	if (throw_wait != throw_wait_2)
	{
		throw_wait_3 = object->football_player.throw_wait;
		object->football_player.throw_wait = throw_wait_3 - 1u;
	}
	wait = object->football_player.wait;
	object->football_player.wait = wait - 1u;
	if (wait != 1u)
	{
		football_player_check_hit(object, enemy_handlers);
		return;
	}
	state_wait = 0x214u;
	animation_number = 0x8000u;
	stage_boss_set_state(object, state_wait, animation_number);
	box = football_player_box_ADDRESS;
	stage_boss_set_hit_box(object, box);
	object->flags = (object->flags & ~4u) | 0xC0u;
	place_high = 0u;
	place_low = 0x3Cu;
	ram.reach_x = ((uint32_t)place_high << 8) | place_low;
	ram.reach_y = 0xC;
	stage_boss_find_near_player(object, &enemy_handlers, &ignored16, &player_near);
	if (player_near == 0u)
	{
		football_player_check_hit(object, enemy_handlers);
		return;
	}
	attack_health = object->football_player.attack_health;
	vitality = object->vitality;
	if ((uint8_t)(attack_health - vitality) < 0xCu)
	{
		enemy_handlers = OBJECT(0x7DA5u);
		next_wait = football_player_attack_delays_by_players[(int8_t)ram.player_count - 1];
		next_state = 0x14u;
	}
	else
	{
		vitality_2 = object->vitality;
		object->football_player.attack_health = vitality_2;
		next_state = 0x14u;
		next_wait = 1u;
	}
	object->target_dy = ((uint32_t)next_state << 8) | next_wait;
	object->x_speed = 0;
	object->y_speed = 0;
	football_player_start_tackle(object, enemy_handlers);
}

/* Rests until its animation ends, then runs again */
void football_player_rest(struct object *object, struct object *hitter)
{
	uint8_t animation_flags = 0;

	animation_flags = object->animation_flags;
	if ((animation_flags & 1u) == 0u)
	{
		football_player_check_hit(object, hitter);
		return;
	}
	football_player_start_run(object);
}

/* After its wait, throws a football */
void football_player_throw(struct object *object, struct object *hitter)
{
	uint32_t carry = 0;
	uint16_t animation_number = 0, command = 0, record = 0, state_wait = 0;
	struct object *ball = NULL;
	uint8_t wait = 0;

	wait = object->football_player.wait;
	object->football_player.wait = wait - 1u;
	if (wait != 1u)
	{
		football_player_shield_if_crowded(object, hitter);
		return;
	}
	state_wait = 0xA00u;
	animation_number = 0x8700u;
	stage_boss_set_state(object, state_wait, animation_number);
	record = football_player_throw_child_ADDRESS;
	spawn_list_2_child(object, record, &ball, &carry);
	command = 0x6D00u;
	vector_queue_sound(command);
	football_player_check_hit(object, ball);
}

/* Makes it unhurtable when three or four play */
void football_player_shield_if_crowded(struct object *object, struct object *hitter)
{
	if ((int8_t)ram.player_count <= 2)
	{
		football_player_check_hit(object, hitter);
		return;
	}
	stage_boss_shield(object);
	football_player_check_hit(object, hitter);
}

/* Its throw's animation, hurting on the attack frames */
void football_player_throwing(struct object *object, struct object *hitter)
{
	uint32_t player_near = 0;
	uint8_t frame_or_reach_high = 0, next_state = 0, next_wait = 0, place_high = 0, place_low = 0;
	uint16_t animation_number = 0, box = 0, ignored16 = 0, state_wait = 0;
	struct object *player = NULL;
	uint8_t animation_flags = 0, attack_health = 0, vitality = 0, vitality_2 = 0;

	object->flags |= 0xC0u;
	animation_flags = object->animation_flags;
	frame_or_reach_high = animation_flags;
	if ((frame_or_reach_high & 1u) == 0u)
	{
		if ((frame_or_reach_high & 2u) == 0u)
		{
			object->damage = 0u;
			object->attack = 0u;
			football_player_check_hit(object, hitter);
			return;
		}
		object->damage = 4u;
		object->attack = 0xAu;
		football_player_check_hit(object, hitter);
		return;
	}
	state_wait = 0x214u;
	animation_number = 0x8000u;
	stage_boss_set_state(object, state_wait, animation_number);
	box = football_player_box_ADDRESS;
	stage_boss_set_hit_box(object, box);
	object->flags = (object->flags & ~4u) | 0xC0u;
	place_high = 0u;
	place_low = 0x3Cu;
	ram.reach_x = ((uint32_t)place_high << 8) | place_low;
	ram.reach_y = 0xC;
	stage_boss_find_near_player(object, &player, &ignored16, &player_near);
	if (player_near == 0u)
	{
		football_player_check_hit(object, player);
		return;
	}
	attack_health = object->football_player.attack_health;
	vitality = object->vitality;
	if ((uint8_t)(attack_health - vitality) < 0xCu)
	{
		player = OBJECT(0x7DA5u);
		next_wait = football_player_attack_delays_by_players[(int8_t)ram.player_count - 1];
		next_state = 0x14u;
	}
	else
	{
		vitality_2 = object->vitality;
		object->football_player.attack_health = vitality_2;
		next_state = 0x14u;
		next_wait = 1u;
	}
	object->target_dy = ((uint32_t)next_state << 8) | next_wait;
	object->x_speed = 0;
	object->y_speed = 0;
	football_player_start_tackle(object, player);
}

/* Waits out the charge's wind-up, then charges */
void football_player_charge_windup(struct object *object, struct object *hitter)
{
	uint16_t animation_number = 0, state_wait = 0;
	uint8_t wait = 0, animation_flags = 0;

	wait = object->football_player.wait;
	object->football_player.wait = wait - 1u;
	if (wait != 1u)
	{
		animation_flags = object->animation_flags;
		if ((animation_flags & 1u) == 0u)
		{
			football_player_shield_if_crowded(object, hitter);
			return;
		}
	}
	state_wait = 0xC00u;
	animation_number = 0x8A00u;
	stage_boss_set_state(object, state_wait, animation_number);
	object->flags = 0xC0u;
	football_player_check_hit(object, hitter);
}

/* Charges, leaving its line of pictures behind */
void football_player_charge(struct object *object, struct object *enemy_handlers)
{
	uint32_t player_near = 0;
	uint8_t frame_or_reach_high = 0, next_state = 0, next_wait = 0, place_high = 0, place_low = 0;
	uint16_t animation_number = 0, box = 0, command = 0, ignored16 = 0, record = 0, state_wait = 0;
	struct object *piece = NULL;
	uint8_t animation_flags = 0, attack_health = 0, vitality = 0, vitality_2 = 0, old_line_pieces = 0;

	object->flags |= 0xC0u;
	animation_flags = object->animation_flags;
	frame_or_reach_high = animation_flags;
	if ((frame_or_reach_high & 1u) != 0u)
	{
		state_wait = 0x214u;
		animation_number = 0x8000u;
		stage_boss_set_state(object, state_wait, animation_number);
		box = football_player_box_ADDRESS;
		stage_boss_set_hit_box(object, box);
		object->flags = (object->flags & ~4u) | 0xC0u;
		place_high = 0u;
		place_low = 0x3Cu;
		ram.reach_x = ((uint32_t)place_high << 8) | place_low;
		ram.reach_y = 0xC;
		stage_boss_find_near_player(object, &enemy_handlers, &ignored16, &player_near);
		if (player_near == 0u)
		{
			football_player_check_hit(object, enemy_handlers);
			return;
		}
		attack_health = object->football_player.attack_health;
		vitality = object->vitality;
		if ((uint8_t)(attack_health - vitality) < 0xCu)
		{
			enemy_handlers = OBJECT(0x7DA5u);
			next_wait = football_player_attack_delays_by_players[(int8_t)ram.player_count - 1];
			next_state = 0x14u;
		}
		else
		{
			vitality_2 = object->vitality;
			object->football_player.attack_health = vitality_2;
			next_state = 0x14u;
			next_wait = 1u;
		}
		object->target_dy = ((uint32_t)next_state << 8) | next_wait;
		object->x_speed = 0;
		object->y_speed = 0;
		football_player_start_tackle(object, enemy_handlers);
		return;
	}
	if ((frame_or_reach_high & 2u) == 0u)
	{
		football_player_check_hit(object, enemy_handlers);
		return;
	}
	record = football_player_charge_child_ADDRESS;
	spawn_list_2_child(object, record, &piece, &player_near);
	old_line_pieces = io_read8(object_group_count);
	io_write8(object_group_count, 0u);
	command = 0x6200u;
	vector_queue_sound(command);
	football_player_check_hit(object, piece);
}

/* The pose it strikes once when its health falls under 60 */
void football_player_hurt_pose(struct object *object, struct object *hitter)
{
	uint16_t animation_number = 0, state_wait = 0;
	uint8_t animation_flags = 0;

	animation_flags = object->animation_flags;
	if ((animation_flags & 1u) == 0u)
	{
		football_player_check_hit(object, hitter);
		return;
	}
	state_wait = 0xE78u;
	animation_number = 0x8200u;
	stage_boss_set_state(object, state_wait, animation_number);
	football_player_check_hit(object, hitter);
}

/* Waits after the pose, then takes its stance again */
void football_player_hurt_pose_wait(struct object *object, struct object *hitter)
{
	uint16_t animation_number = 0, state_wait = 0;
	uint8_t wait = 0;

	wait = object->football_player.wait;
	object->football_player.wait = wait - 1u;
	if (wait == 1u)
	{
		object->football_player.charge_wait = 0x86u - ram.rank - ram.rank;
		leftover_y = 0x600u;
		state_wait = 0x600u;
		animation_number = 0x8300u;
		stage_boss_set_state(object, state_wait, animation_number);
		return;
	}
	football_player_check_hit(object, hitter);
}

/* Flinches until its animation ends */
void football_player_flinch(struct object *object)
{
	uint32_t player_near = 0;
	uint8_t next_state = 0, next_wait = 0, place_high = 0, place_low = 0;
	uint16_t animation_number = 0, box = 0, ignored16 = 0, state_wait = 0;
	struct object *player = NULL;
	uint8_t animation_flags = 0, attack_health = 0, vitality = 0, vitality_2 = 0;

	animation_flags = object->animation_flags;
	if ((animation_flags & 1u) == 0u)
		return;
	state_wait = 0x206u;
	animation_number = 0x8000u;
	stage_boss_set_state(object, state_wait, animation_number);
	box = football_player_box_ADDRESS;
	stage_boss_set_hit_box(object, box);
	object->flags = (object->flags & ~4u) | 0xC0u;
	place_high = 0u;
	place_low = 0x3Cu;
	ram.reach_x = ((uint32_t)place_high << 8) | place_low;
	ram.reach_y = 0xC;
	stage_boss_find_near_player(object, &player, &ignored16, &player_near);
	if (player_near == 0u)
	{
		football_player_check_hit(object, player);
		return;
	}
	attack_health = object->football_player.attack_health;
	vitality = object->vitality;
	if ((uint8_t)(attack_health - vitality) < 0xCu)
	{
		player = OBJECT(0x7DA5u);
		next_wait = football_player_attack_delays_by_players[(int8_t)ram.player_count - 1];
		next_state = 0x14u;
	}
	else
	{
		vitality_2 = object->vitality;
		object->football_player.attack_health = vitality_2;
		next_state = 0x14u;
		next_wait = 1u;
	}
	object->target_dy = ((uint32_t)next_state << 8) | next_wait;
	object->x_speed = 0;
	object->y_speed = 0;
	football_player_start_tackle(object, player);
}

/* Knocked back; stands up when it lands */
void football_player_knocked_back(struct object *object)
{
	uint32_t landed = 0;
	uint16_t animation_number = 0, state_wait = 0;

	landed = stage_boss_move_on_screen(object);
	if (landed == 0u)
		return;
	leftover_y = 0x600u;
	state_wait = 0x600u;
	animation_number = 0x8300u;
	stage_boss_set_state(object, state_wait, animation_number);
}

/* Beaten and thrown; after landing goes to its last state with a cry */
void football_player_knocked_out(struct object *object)
{
	uint32_t landed = 0;
	uint16_t command = 0, state_wait = 0;
	uint8_t wait = 0;

	landed = stage_boss_move_on_screen(object);
	if (landed)
	{
		wait = object->football_player.wait;
		object->football_player.wait = wait - 1u;
		if (wait == 1u)
		{
			state_wait = 0x1278u;
			object->football_player.phase = 0x12u;
			object->football_player.wait = 0x78u;
			command = 0x3F3Au;
			vector_queue_sound(command);
			leftover_y = state_wait;
			return;
		}
	}
}

/* Blinks out; then plays area_clear, marks the boss beaten and moves the stage on */
void football_player_defeated(struct object *object)
{
	uint32_t gone = 0;
	uint16_t command = 0;
	uint8_t old_stage_flag = 0;

	gone = stage_boss_blink_out(object);
	if (gone == 0u)
		return;
	old_stage_flag = io_read8(0x1850u);
	io_write8(0x1850u, 0u);
	command = 0x9600u;
	vector_queue_sound_unless_attract(command);
	ram.boss_beaten = 1u;
	ram.step_phase++;
	ram.step_subphase = 1u;
	ram.step_countdown = 0u;
}

/* Its hits: a flinch, a knock back, or beaten (boss_defeated) and thrown */
void football_player_check_hit(struct object *object, struct object *hitter)
{
	uint32_t not_hit = 0, beaten = 0;
	uint16_t animation_number = 0, command = 0, health_limits = 0, request = 0, state_wait = 0, z_speed = 0;
	uint8_t flinch_health = 0, vitality = 0, vitality_2 = 0, z_low = 0;

	leftover_y = football_player_beaten_vitality_ADDRESS;
	health_limits = football_player_beaten_vitality_ADDRESS;
	stage_boss_check_hit(object, health_limits, &hitter, &not_hit, &beaten);
	if (not_hit)
		return;
	if (beaten)
	{
		command = 0u;
		vector_queue_sound(command);
		command = 0x9800u;
		vector_queue_sound_unless_attract(command);
		state_wait = 0x1178u;
		animation_number = 0x8F00u;
		stage_boss_set_state(object, state_wait, animation_number);
		z_speed = 0x600u;
		leftover_y = 0x400u;
		stage_boss_knock_away(object, z_speed);
		return;
	}
	ram.palette_request_kind = 2u;
	request = 0xEu;
	vector_palette_request(ADDRESS(hitter), request);
	flinch_health = object->football_player.flinch_health;
	vitality = object->vitality;
	if ((uint8_t)(flinch_health - vitality) <= 8u)
	{
		leftover_y = 0xF06u;
		state_wait = 0xF06u;
		animation_number = 0x8D0Eu;
		stage_boss_set_state(object, state_wait, animation_number);
		return;
	}
	vitality_2 = object->vitality;
	object->football_player.flinch_health = vitality_2;
	state_wait = 0x1006u;
	animation_number = 0x8E0Eu;
	stage_boss_set_state(object, state_wait, animation_number);
	z_speed = 0x600u;
	leftover_y = 0x400u;
	stage_boss_knock_away(object, z_speed);
	z_low = (uint8_t)object->z;
	object->z = (object->z & 0xFF00u) | (z_low + 1u & 0xFFu);
	football_player_knocked_back(object);
}
