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

	piece_health_by_players = football_player_gauge_healths_ADDRESS;
	gauge_number = 2u;
	stage_boss_set_gauge(object, piece_health_by_players, gauge_number);
	states = football_player_states_ADDRESS;
	switch ((int8_t)(uint8_t)((uint32_t)object->football_player.phase << 1))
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
	uint32_t child_placed = 0;
	uint8_t dx = 0, flags = 0, piece_number = 0, step = 0;
	uint16_t box = 0, child_object = 0;
	uint8_t life_frames = 0, line_piece_number = 0;
	uint16_t piece_record = 0, shift_x = 0, moved_x = 0;
	uint32_t kind_halfword = 0, kind_halfword_2 = 0;

	if ((object->flags & 4u) == 0u)
	{
		step = (uint8_t)object->target_dy;
		if (step == 4u)
		{
			object->target_dy = (object->target_dy & 0xFF00u) | ((uint8_t)object->target_dy + 1u & 0xFFu);
			if ((int8_t)ram.object_group_count < 7)
			{
				ram.object_group_count++;
				child_object = football_line_piece_child_ADDRESS;
				spawn_list_2_child(object, child_object, &child, &child_placed);
			}
		}
		else if ((int8_t)step <= 4)
			object->target_dy = (object->target_dy & 0xFF00u) | ((uint8_t)object->target_dy + 1u & 0xFFu);
		life_frames = object->football_line_piece.life_frames;
		object->football_line_piece.life_frames = life_frames - 1u;
		if (life_frames == 1u)
			object->flags = 0u;
		return child;
	}
	flags = 0x80u;
	line_piece_number = ram.object_group_count;
	piece_number = line_piece_number;
	if (line_piece_number != 0u && piece_number != 3u && piece_number != 6u)
	{
		object->flags = flags;
		piece_record = football_player_line_pieces_ADDRESS + (int8_t)((uint32_t)ram.object_group_count << 1);
		kind_halfword = 0x9200u | LINE_PIECE(piece_record)->animation;
		object->kind = (uint8_t)(kind_halfword >> 8u);
		object->animation = (uint8_t)kind_halfword;
		dx = LINE_PIECE(piece_record)->dx;
		if ((object->attributes & 0x40u) != 0u)
			dx = 0u - dx;
		shift_x = (int8_t)dx;
		moved_x = shift_x + object->x;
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
	piece_record = football_player_line_pieces_ADDRESS + (int8_t)((uint32_t)ram.object_group_count << 1);
	kind_halfword_2 = 0x9200u | LINE_PIECE(piece_record)->animation;
	object->kind = (uint8_t)(kind_halfword_2 >> 8u);
	object->animation = (uint8_t)kind_halfword_2;
	dx = LINE_PIECE(piece_record)->dx;
	if ((object->attributes & 0x40u) != 0u)
		dx = 0u - dx;
	shift_x = (int8_t)dx;
	moved_x = shift_x + object->x;
	object->x = moved_x;
	object->football_line_piece.life_frames = 0x13u;
	return child;
}

/* Sets the football player up: kind, health, its first state, and the marker the story uses */
void football_player_start(struct object *object)
{
	uint32_t slot_found = 0;
	uint8_t animation_number = 0;
	uint16_t ignored16 = 0, ignored16_2 = 0, state_wait = 0;
	struct object *marker = OBJECT(0u);
	uint16_t football_y = 0, lowered_y = 0, z = 0, dropped_z = 0;

	stage_boss_activate(object);
	object->kind = 0x92u;
	object->vitality = 0xA0u;
	object->football_player.flinch_health = 0xA0u;
	object->football_player.attack_health = 0xA0u;
	object->attributes = 0x20u;
	state_wait = 0x100u;
	animation_number = 0x82u;
	stage_boss_set_state(object, state_wait, animation_number);
	football_y = object->y;
	lowered_y = football_y + 0x30u;
	object->y = lowered_y;
	z = object->z;
	dropped_z = z - 0x30u;
	object->z = dropped_z;
	object->football_player.hurt_pose = 0x14u;
	object->entrance_pending = 0x14u;
	ram.object_group_count = 0u;
	leftover_y = football_player_child_ADDRESS;
	vector_spawn_child(object, &ignored16, &marker, &ignored16_2, &slot_found);
	ram.stage_kept_object = ADDRESS(marker);
}

/* Waits for the story to set the cue in 184A, then drops to the floor */
void football_player_wait_cue(struct object *object)
{
	if (ram.object_group_count == 0u)
		return;
	object->football_player.phase = 5u;
	object->football_player.wait = 0x14u;
	object->y -= 0x30u;
	object->z = 0u;
	object->attributes = 0u;
	object->entrance_pending = 0u;
	leftover_y = 0x514u;
}

/* After its wait, marks the boss entering and starts its entrance animation */
void football_player_appear(struct object *object)
{
	uint8_t animation_number = 0;
	uint16_t state_wait = 0;
	uint8_t wait = 0;

	wait = object->football_player.wait;
	object->football_player.wait = wait - 1u;
	if (wait != 1u)
		return;
	ram.boss_arrived = 1u;
	object->football_player.charge_wait = 0x86u - ram.rank - ram.rank;
	leftover_y = 0x600u;
	animation_number = 0x83u;
	state_wait = 0x600u;
	stage_boss_set_state(object, state_wait, animation_number);
}

/* At its entrance's end takes its stance, hit box and flags and looks for a player to tackle */
void football_player_ready(struct object *object)
{
	uint32_t player_near = 0;
	uint8_t animation_number = 0, next_state = 0, next_wait = 0, place_high = 0, place_low = 0;
	uint16_t box = 0, ignored16 = 0, state_wait = 0;
	struct object *player = NULL;

	if ((object->animation_flags & 1u) == 0u)
		return;
	ram.boss_arrived = 0u;
	state_wait = 0x214u;
	animation_number = 0x80u;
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
	if ((uint8_t)(object->football_player.attack_health - object->vitality) < 0xCu)
	{
		player = OBJECT(0x7DA5u);
		next_wait = football_player_attack_delays_by_players[(int8_t)ram.player_count - 1];
		next_state = 0x14u;
	}
	else
	{
		object->football_player.attack_health = object->vitality;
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
	uint8_t animation_number = 0, direction = 0;
	uint16_t direction_word = 0, state_wait = 0;
	struct object *chase_target = NULL;

	state_wait = 0x300u;
	animation_number = 0x81u;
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
	uint8_t animation_number = 0;
	uint16_t state_wait = 0;

	io_write8(0x3Cu, 0x1Eu);
	state_wait = 0x800u;
	animation_number = 0x85u;
	stage_boss_set_state(object, state_wait, animation_number);
	football_player_check_hit(object, enemy_handlers);
}

/* Runs turning toward its target until its charge is due, now and then wandering */
void football_player_run_at_target(struct object *object, struct object *enemy_handlers)
{
	uint32_t overflow = 0;
	uint8_t direction = 0, turn = 0;
	uint16_t direction_word = 0, heading = 0;
	struct object *target = NULL;
	uint8_t charge_wait = 0, runs_to_rest = 0, direction_2 = 0;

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
	target = OBJECT(object->football_player.chase_target);
	direction_word = stage_boss_offset_ahead_of(target);
	direction_word = vector_direction_to_offset(object, target, direction_word);
	direction = (uint8_t)(direction_word >> 8);
	direction_2 = object->football_player.direction;
	overflow = (uint32_t)(int8_t)direction - (int8_t)direction_2 != (uint32_t)(int8_t)(direction - direction_2);
	if (direction == direction_2)
		turn = 0x1Cu;
	else
	{
		if ((int8_t)object->football_player.direction <= (int8_t)direction)
		{
			if (overflow)
			{
				turn = 0xF9u;
				object->football_player.turn = turn;
				turn += object->football_player.direction;
				object->football_player.direction = turn;
				heading = ((uint32_t)turn << 8) | object->football_player.speed;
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
			turn += object->football_player.direction;
			object->football_player.direction = turn;
			heading = ((uint32_t)turn << 8) | object->football_player.speed;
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
	turn += object->football_player.direction;
	object->football_player.direction = turn;
	heading = ((uint32_t)turn << 8) | object->football_player.speed;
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
	uint8_t animation_number = 0;
	uint16_t state_wait = 0;
	uint8_t new_state = 0, wait_time = 0;

	if ((int8_t)ram.player_count > 2)
		stage_boss_shield(object);
	ram.players_share = ram.player_count >> 1;
	object->football_player.charge_wait = 0x86u - ram.players_share - ram.players_share;
	new_state = 0xBu;
	wait_time = 0x12u;
	state_wait = ((uint32_t)new_state << 8) | wait_time;
	animation_number = 0x89u;
	stage_boss_set_state(object, state_wait, animation_number);
	football_player_check_hit(object, hitter);
}

/* Runs turning at random for its wait, then at its target again */
void football_player_wander(struct object *object, struct object *chase_target)
{
	uint8_t direction = 0, turn = 0;
	uint16_t heading = 0;
	uint8_t wait = 0, runs_to_rest = 0;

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
	turn = object->football_player.turn;
	if ((ram.random_number & ~0xFu) == 0u)
		object->football_player.turn = 0u - turn;
	direction = object->football_player.turn + object->football_player.direction;
	object->football_player.direction = direction;
	heading = ((uint32_t)direction << 8) | object->football_player.speed;
	vector_set_speed_by_direction(object, heading);
	football_player_run(object, chase_target);
}

/* Moves it on its run, bounces off the screen's sides and decides to pose, throw, taunt or tackle */
void football_player_run(struct object *object, struct object *enemy_handlers)
{
	uint32_t no_floor = 0, carry = 0;
	uint8_t animation_number = 0, attributes = 0, cell = 0, next_state = 0, next_wait = 0, next_x_low = 0, next_y_low = 0, place_high = 0, place_low = 0, speed_sign = 0, y_speed_sign = 0;
	uint16_t floor_cell = 0, ignored16 = 0, limit = 0, state_wait = 0;
	struct object *player = NULL;
	uint8_t new_state = 0, wait_time = 0;
	uint8_t throw_wait = 0;
	uint32_t moved_x = 0, moved_y = 0;

	attributes = 0u;
	if (object->x_speed < 0)
		attributes = 0x40u;
	if (((attributes ^ object->attributes) & 0x40u) == 0u)
		object->football_player.wrong_way = 0u;
	else
	{
		object->football_player.wrong_way++;
		if (object->football_player.wrong_way >= 0x10u)
		{
			object->attributes = attributes;
			object->football_player.wrong_way = 0u;
		}
	}
	if (((object->x_fraction + object->y_fraction) & 0x3Cu) == 0u)
		object->football_player.speed = ((uint16_t)((uint32_t)(uint8_t)(((uint8_t)(0xFFu - object->vitality) >> 1) + football_player_speed_ranges_by_rank[ram.rank >> 1]) * ram.random_number) >> 8) + 0x10u;
	vector_floor_ahead(object, &floor_cell, &no_floor);
	cell = (uint8_t)(floor_cell >> 8);
	if ((cell & 0xFu) != 0u)
	{
		object->football_player.direction -= 0x80u;
		object->x_speed = 0;
		object->y_speed = 0;
	}
	else
	{
		speed_sign = (uint8_t)((uint16_t)(int8_t)(uint8_t)(object->x_speed >> 8u) >> 8);
		ram.players_share = speed_sign;
		moved_x = (((uint32_t)object->x << 8) | object->x_fraction) + (((uint32_t)speed_sign << 16) | (uint16_t)object->x_speed);
		place_high = (uint8_t)((uint16_t)(moved_x >> 8) >> 8);
		next_x_low = (uint8_t)(moved_x >> 8);
		limit = 0x30u;
		if ((int16_t)(((uint32_t)place_high << 8) | next_x_low) < 0x30)
		{
			object->x = limit;
			object->football_player.direction -= 0x80u;
			object->x_speed = 0;
			object->y_speed = 0;
		}
		else
		{
			limit = 0x180u;
			if ((int16_t)(((uint32_t)place_high << 8) | next_x_low) <= 0x180)
			{
				y_speed_sign = (uint8_t)((uint16_t)(int8_t)(uint8_t)(object->y_speed >> 8u) >> 8);
				ram.players_share = y_speed_sign;
				moved_y = (((uint32_t)object->y << 8) | object->y_fraction) + (((uint32_t)y_speed_sign << 16) | (uint16_t)object->y_speed);
				place_high = (uint8_t)((uint16_t)(moved_y >> 8) >> 8);
				next_y_low = (uint8_t)(moved_y >> 8);
				limit = 0x58u;
				if ((int16_t)(((uint32_t)place_high << 8) | next_y_low) < 0x58)
				{
					object->y = limit;
					object->football_player.direction -= 0x80u;
					object->x_speed = 0;
					object->y_speed = 0;
				}
				else
				{
					limit = 0x170u;
					if ((int16_t)(((uint32_t)place_high << 8) | next_y_low) > 0x170)
					{
						object->y = limit;
						object->football_player.direction -= 0x80u;
						object->x_speed = 0;
						object->y_speed = 0;
					}
				}
			}
			else
			{
				object->x = limit;
				object->football_player.direction -= 0x80u;
				object->x_speed = 0;
				object->y_speed = 0;
			}
		}
	}
	if (object->vitality < 0x60u && object->football_player.hurt_pose != 0u)
	{
		object->football_player.hurt_pose = 0u;
		if ((object->football_player.direction & 0xE0u) == 0u)
		{
			state_wait = 0xD00u;
			animation_number = 0x8Cu;
			stage_boss_set_state(object, state_wait, animation_number);
			football_player_check_hit(object, enemy_handlers);
			return;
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
		animation_number = 0x86u;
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
		if ((uint8_t)(object->football_player.attack_health - object->vitality) < 0xCu)
		{
			player = OBJECT(0x7DA5u);
			next_wait = football_player_attack_delays_by_players[(int8_t)ram.player_count - 1];
			next_state = 0x14u;
		}
		else
		{
			object->football_player.attack_health = object->vitality;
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
	animation_number = 0x90u;
	stage_boss_set_state(object, state_wait, animation_number);
	football_player_check_hit(object, enemy_handlers);
}

/* After its wait, tackles: attack animation, hit box, unhurtable */
void football_player_start_tackle(struct object *object, struct object *enemy_handlers)
{
	uint8_t animation_number = 0;
	uint16_t state_wait = 0;
	uint8_t wait = 0;

	wait = object->football_player.wait;
	object->football_player.wait = wait - 1u;
	if (wait != 1u)
	{
		football_player_check_hit(object, enemy_handlers);
		return;
	}
	state_wait = 0x728u;
	animation_number = 0x84u;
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
	uint8_t animation_number = 0, next_state = 0, next_wait = 0, place_high = 0, place_low = 0, throw_wait = 0;
	uint16_t box = 0, damage = 0, ignored16 = 0, state_wait = 0;
	uint8_t wait = 0;

	damage = 0xC0Au;
	stage_boss_attack_frame(object, damage);
	throw_wait = 1u;
	if (1u != object->football_player.charge_wait)
		object->football_player.charge_wait--;
	if (throw_wait != object->football_player.throw_wait)
		object->football_player.throw_wait--;
	wait = object->football_player.wait;
	object->football_player.wait = wait - 1u;
	if (wait != 1u)
	{
		football_player_check_hit(object, enemy_handlers);
		return;
	}
	state_wait = 0x214u;
	animation_number = 0x80u;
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
	if ((uint8_t)(object->football_player.attack_health - object->vitality) < 0xCu)
	{
		enemy_handlers = OBJECT(0x7DA5u);
		next_wait = football_player_attack_delays_by_players[(int8_t)ram.player_count - 1];
		next_state = 0x14u;
	}
	else
	{
		object->football_player.attack_health = object->vitality;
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
	if ((object->animation_flags & 1u) == 0u)
	{
		football_player_check_hit(object, hitter);
		return;
	}
	football_player_start_run(object);
}

/* After its wait, throws a football */
void football_player_throw(struct object *object, struct object *hitter)
{
	uint32_t child_placed = 0;
	uint8_t animation_number = 0;
	uint16_t command = 0, record = 0, state_wait = 0;
	struct object *ball = OBJECT(0u);
	uint8_t wait = 0;

	wait = object->football_player.wait;
	object->football_player.wait = wait - 1u;
	if (wait != 1u)
	{
		football_player_shield_if_crowded(object, hitter);
		return;
	}
	state_wait = 0xA00u;
	animation_number = 0x87u;
	stage_boss_set_state(object, state_wait, animation_number);
	record = football_player_throw_child_ADDRESS;
	spawn_list_2_child(object, record, &ball, &child_placed);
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
	uint8_t animation_number = 0, frame_or_reach_high = 0, next_state = 0, next_wait = 0, place_high = 0, place_low = 0;
	uint16_t box = 0, ignored16 = 0, state_wait = 0;
	struct object *player = NULL;

	object->flags |= 0xC0u;
	frame_or_reach_high = object->animation_flags;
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
	animation_number = 0x80u;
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
	if ((uint8_t)(object->football_player.attack_health - object->vitality) < 0xCu)
	{
		player = OBJECT(0x7DA5u);
		next_wait = football_player_attack_delays_by_players[(int8_t)ram.player_count - 1];
		next_state = 0x14u;
	}
	else
	{
		object->football_player.attack_health = object->vitality;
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
	uint8_t animation_number = 0;
	uint16_t state_wait = 0;
	uint8_t wait = 0;

	wait = object->football_player.wait;
	object->football_player.wait = wait - 1u;
	if (wait != 1u && (object->animation_flags & 1u) == 0u)
	{
		football_player_shield_if_crowded(object, hitter);
		return;
	}
	state_wait = 0xC00u;
	animation_number = 0x8Au;
	stage_boss_set_state(object, state_wait, animation_number);
	object->flags = 0xC0u;
	football_player_check_hit(object, hitter);
}

/* Charges, leaving its line of pictures behind */
void football_player_charge(struct object *object, struct object *enemy_handlers)
{
	uint32_t player_near = 0;
	uint8_t animation_number = 0, frame_or_reach_high = 0, next_state = 0, next_wait = 0, place_high = 0, place_low = 0;
	uint16_t box = 0, command = 0, ignored16 = 0, record = 0, state_wait = 0;
	struct object *piece = OBJECT(0u);

	object->flags |= 0xC0u;
	frame_or_reach_high = object->animation_flags;
	if ((frame_or_reach_high & 1u) != 0u)
	{
		state_wait = 0x214u;
		animation_number = 0x80u;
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
		if ((uint8_t)(object->football_player.attack_health - object->vitality) < 0xCu)
		{
			enemy_handlers = OBJECT(0x7DA5u);
			next_wait = football_player_attack_delays_by_players[(int8_t)ram.player_count - 1];
			next_state = 0x14u;
		}
		else
		{
			object->football_player.attack_health = object->vitality;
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
	ram.object_group_count = 0u;
	command = 0x6200u;
	vector_queue_sound(command);
	football_player_check_hit(object, piece);
}

/* The pose it strikes once when its health falls under 60 */
void football_player_hurt_pose(struct object *object, struct object *hitter)
{
	uint8_t animation_number = 0;
	uint16_t state_wait = 0;

	if ((object->animation_flags & 1u) == 0u)
	{
		football_player_check_hit(object, hitter);
		return;
	}
	state_wait = 0xE78u;
	animation_number = 0x82u;
	stage_boss_set_state(object, state_wait, animation_number);
	football_player_check_hit(object, hitter);
}

/* Waits after the pose, then takes its stance again */
void football_player_hurt_pose_wait(struct object *object, struct object *hitter)
{
	uint8_t animation_number = 0;
	uint16_t state_wait = 0;
	uint8_t wait = 0;

	wait = object->football_player.wait;
	object->football_player.wait = wait - 1u;
	if (wait == 1u)
	{
		object->football_player.charge_wait = 0x86u - ram.rank - ram.rank;
		leftover_y = 0x600u;
		animation_number = 0x83u;
		state_wait = 0x600u;
		stage_boss_set_state(object, state_wait, animation_number);
		return;
	}
	football_player_check_hit(object, hitter);
}

/* Flinches until its animation ends */
void football_player_flinch(struct object *object)
{
	uint32_t player_near = 0;
	uint8_t animation_number = 0, next_state = 0, next_wait = 0, place_high = 0, place_low = 0;
	uint16_t box = 0, ignored16 = 0, state_wait = 0;
	struct object *player = NULL;

	if ((object->animation_flags & 1u) == 0u)
		return;
	state_wait = 0x206u;
	animation_number = 0x80u;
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
	if ((uint8_t)(object->football_player.attack_health - object->vitality) < 0xCu)
	{
		player = OBJECT(0x7DA5u);
		next_wait = football_player_attack_delays_by_players[(int8_t)ram.player_count - 1];
		next_state = 0x14u;
	}
	else
	{
		object->football_player.attack_health = object->vitality;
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
	uint8_t animation_number = 0;
	uint16_t state_wait = 0;

	landed = stage_boss_move_on_screen(object);
	if (landed == 0u)
		return;
	leftover_y = 0x600u;
	animation_number = 0x83u;
	state_wait = 0x600u;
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

	gone = stage_boss_blink_out(object);
	if (gone == 0u)
		return;
	ram.unused_stage_flag = 0u;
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
	uint8_t animation_number = 0;
	uint16_t command = 0, health_limits = 0, request = 0, state_wait = 0, z_speed = 0;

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
		animation_number = 0x8Fu;
		stage_boss_set_state(object, state_wait, animation_number);
		z_speed = 0x600u;
		leftover_y = 0x400u;
		stage_boss_knock_away(object, z_speed);
		return;
	}
	ram.palette_request_kind = 2u;
	request = 0xEu;
	vector_palette_request(ADDRESS(hitter), request);
	if ((uint8_t)(object->football_player.flinch_health - object->vitality) <= 8u)
	{
		leftover_y = 0xF06u;
		animation_number = 0x8Du;
		state_wait = 0xF06u;
		stage_boss_set_state(object, state_wait, animation_number);
		return;
	}
	object->football_player.flinch_health = object->vitality;
	state_wait = 0x1006u;
	animation_number = 0x8Eu;
	stage_boss_set_state(object, state_wait, animation_number);
	z_speed = 0x600u;
	leftover_y = 0x400u;
	stage_boss_knock_away(object, z_speed);
	object->z = (object->z & 0xFF00u) | ((uint8_t)object->z + 1u & 0xFFu);
	football_player_knocked_back(object);
}
