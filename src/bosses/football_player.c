/**
 *    Name:        bosses/football_player.c
 *    Description: stage 4's boss (type 19, kind 92), its football and its charge's line
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Runs the football player, stage 4's boss: shows its gauge and runs its state */
void football_player(struct object *object)
{
	stage_boss_set_gauge(object, football_player_gauge_healths, 2u);
	switch (object->football_player.phase & 0x7Fu)
	{
	case FOOTBALL_PLAYER_START:
		football_player_start(object);
		return;
	case FOOTBALL_PLAYER_WAIT_CUE:
		football_player_wait_cue(object);
		return;
	case FOOTBALL_PLAYER_STAND:
	case FOOTBALL_PLAYER_STAND_2:
		football_player_stand(object);
		return;
	case FOOTBALL_PLAYER_RUN_AT_TARGET:
		football_player_run_at_target(object);
		return;
	case FOOTBALL_PLAYER_WANDER:
		football_player_wander(object);
		return;
	case FOOTBALL_PLAYER_APPEAR:
		football_player_appear(object);
		return;
	case FOOTBALL_PLAYER_READY:
		football_player_ready(object);
		return;
	case FOOTBALL_PLAYER_TACKLE:
		football_player_tackle(object);
		return;
	case FOOTBALL_PLAYER_REST:
		football_player_rest(object);
		return;
	case FOOTBALL_PLAYER_THROW:
		football_player_throw(object);
		return;
	case FOOTBALL_PLAYER_THROWING:
		football_player_throwing(object);
		return;
	case FOOTBALL_PLAYER_CHARGE_WINDUP:
		football_player_charge_windup(object);
		return;
	case FOOTBALL_PLAYER_CHARGE:
		football_player_charge(object);
		return;
	case FOOTBALL_PLAYER_HURT_POSE:
		football_player_hurt_pose(object);
		return;
	case FOOTBALL_PLAYER_HURT_POSE_WAIT:
		football_player_hurt_pose_wait(object);
		return;
	case FOOTBALL_PLAYER_FLINCH:
		football_player_flinch(object);
		return;
	case FOOTBALL_PLAYER_KNOCKED_BACK:
		football_player_knocked_back(object);
		return;
	case FOOTBALL_PLAYER_KNOCKED_OUT:
		football_player_knocked_out(object);
		return;
	case FOOTBALL_PLAYER_DEFEATED:
		football_player_defeated(object);
		return;
	case FOOTBALL_PLAYER_START_TACKLE:
		football_player_start_tackle(object);
		return;
	}
}

/* The football it throws: a hit box with damage for 15 frames */
void football_thrown(struct object *object)
{
	if ((object->flags & OBJECT_INVULNERABLE) == 0u)
	{
		if (--object->football_thrown.flight_frames == 0u)
			object->flags = OBJECT_FREE;
		return;
	}
	stage_boss_activate(object);
	object->kind = KIND_FOOTBALL_PLAYER;
	object->animation = ANIMATION_RESTART | 8u;
	stage_boss_set_hit_box(object, football_box);
	object->box_dz = 0u;
	object->damage = 8u;
	object->attack = HIT_KNOCK_UP;
	object->football_thrown.flight_frames = 0x15u;
}

/* One of the 8 pieces of the line its charge puts in, each from the one before; the 1st, 4th and 7th
   hurt */
void football_line_piece(struct object *object)
{
	struct object *child = NULL;
	uint32_t child_placed = 0;
	int8_t dx = 0, step = 0;
	uint8_t line_piece_number = 0;
	const struct line_piece *piece_record = NULL;

	if ((object->flags & OBJECT_INVULNERABLE) == 0u)
	{
		step = object->target_dy;
		if (step == 4u)
		{
			object->target_dy = (object->target_dy & 0xFF00u) | (object->target_dy + 1u & 0xFFu);
			if ((int8_t)ram.object_group_count < 7)
			{
				ram.object_group_count++;
				spawn_list_2_child(object, football_line_piece_child, &child, &child_placed);
			}
		}
		else if (step <= 4)
			object->target_dy = (object->target_dy & 0xFF00u) | (object->target_dy + 1u & 0xFFu);
		if (--object->football_line_piece.life_frames == 0u)
			object->flags = OBJECT_FREE;
		return;
	}
	line_piece_number = ram.object_group_count;
	if (line_piece_number != 0u && line_piece_number != 3u && line_piece_number != 6u)
	{
		object->flags = OBJECT_SHOWN;
		piece_record = &football_player_line_pieces[ram.object_group_count];
		object->kind = KIND_FOOTBALL_PLAYER;
		object->animation = piece_record->animation;
		dx = piece_record->dx;
		if ((object->attributes & OBJECT_FACES_LEFT) != 0u)
			dx = -dx;
		object->x += dx;
		object->football_line_piece.life_frames = 0x13u;
		return;
	}
	stage_boss_set_hit_box(object, football_line_piece_box);
	object->box_dz = 1u;
	object->damage = 0xCu;
	object->attack = HIT_STUN_2;
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	piece_record = &football_player_line_pieces[ram.object_group_count];
	object->kind = KIND_FOOTBALL_PLAYER;
	object->animation = piece_record->animation;
	dx = piece_record->dx;
	if ((object->attributes & OBJECT_FACES_LEFT) != 0u)
		dx = -dx;
	object->x += dx;
	object->football_line_piece.life_frames = 0x13u;
}

/* Sets the football player up: kind, health, its first state, and the marker the story uses */
void football_player_start(struct object *object)
{
	uint32_t slot_found = 0;
	struct object *marker = NULL;

	stage_boss_activate(object);
	object->kind = KIND_FOOTBALL_PLAYER;
	object->vitality = 0xA0u;
	object->football_player.flinch_health = 0xA0u;
	object->football_player.attack_health = 0xA0u;
	object->attributes = OBJECT_PRIORITY_2;
	stage_boss_set_state(object, 0x100u, ANIMATION_RESTART | 2u);
	object->y += 0x30;
	object->z -= 0x30;
	object->football_player.hurt_pose = 0x14u;
	object->entrance_pending = 0x14u;
	ram.object_group_count = 0u;
	vector_spawn_child(object, &marker, &slot_found, football_player_child);
	ram.stage_kept_object = ADDRESS(marker);
}

/* Waits for the story's cue that a group of objects is there, then drops to the floor. */
void football_player_wait_cue(struct object *object)
{
	if (ram.object_group_count == 0u)
		return;
	object->football_player.phase = FOOTBALL_PLAYER_APPEAR;
	object->football_player.wait = 0x14u;
	object->y -= 0x30;
	object->z = 0;
	object->attributes = 0u;
	object->entrance_pending = 0u;
}

/* After its wait, marks the boss entering and starts its entrance animation */
void football_player_appear(struct object *object)
{
	if (--object->football_player.wait != 0u)
		return;
	ram.boss_arrived = 1u;
	object->football_player.charge_wait = 0x86u - ram.rank - ram.rank;
	stage_boss_set_state(object, 0x600u, ANIMATION_RESTART | 3u);
}

/* At its entrance's end takes its stance, hit box and flags and looks for a player to tackle */
void football_player_ready(struct object *object)
{
	uint32_t player_near = 0;
	uint8_t next_state = 0, next_wait = 0, ignored8 = 0;

	if ((object->animation_flags & ANIMATION_ENDED) == 0u)
		return;
	ram.boss_arrived = 0u;
	stage_boss_set_state(object, 0x214u, ANIMATION_RESTART);
	stage_boss_set_hit_box(object, football_player_box);
	object->flags = (object->flags & ~OBJECT_INVULNERABLE) | OBJECT_SHOWN | OBJECT_HITTABLE;
	ram.reach_x = 0x3Cu;
	ram.reach_y = 0xC;
	stage_boss_find_near_player(object, &ignored8, &player_near);
	if (player_near == 0u)
	{
		football_player_check_hit(object);
		return;
	}
	if ((uint8_t)(object->football_player.attack_health - object->vitality) < 0xCu)
	{
		next_wait = football_player_attack_delays_by_players[ram.player_count - 1];
		next_state = 0x14u;
	}
	else
	{
		object->football_player.attack_health = object->vitality;
		next_state = 0x14u;
		next_wait = 1u;
	}
	object->target_dy = (next_state << 8) | next_wait;
	object->x_speed = 0;
	object->y_speed = 0;
	football_player_start_tackle(object);
}

/* Waits, then rests, charges or runs at the nearest player */
void football_player_stand(struct object *object)
{
	if (--object->football_player.wait != 0u)
	{
		football_player_check_hit(object);
		return;
	}
	if (--object->football_player.runs_to_rest == 0u)
	{
		football_player_start_rest(object);
		return;
	}
	if (--object->football_player.charge_wait == 0u)
	{
		football_player_start_charge(object);
		return;
	}
	football_player_start_run(object);
}

/* Runs at the nearest player */
void football_player_start_run(struct object *object)
{
	uint8_t direction_2 = 0;
	struct object *chase_target = NULL;

	stage_boss_set_state(object, 0x300u, ANIMATION_RESTART | 1u);
	chase_target = vector_choose_nearest_player(object);
	object->football_player.chase_target = ADDRESS(chase_target);
	direction_2 = stage_boss_offset_ahead_of(chase_target);
	object->football_player.direction = vector_direction_to_offset(object, chase_target, direction_2);
	object->football_player.speed = 0x10u;
	football_player_check_hit(object);
}

/* Starts a rest and checks for hits; the rest's count is written into a tile's colour instead of its own
   wait. */
void football_player_start_rest(struct object *object)
{
	put_tile_colour(TEXT_AT(60, 0), 0x1Eu);
	stage_boss_set_state(object, 0x800u, ANIMATION_RESTART | 5u);
	football_player_check_hit(object);
}

/* Runs turning toward its target until its charge is due, now and then wandering */
void football_player_run_at_target(struct object *object)
{
	uint8_t direction = 0, turn = 0;
	struct object *target = NULL;

	if (--object->football_player.charge_wait == 0u)
	{
		football_player_start_charge(object);
		return;
	}
	if (--object->football_player.runs_to_rest == 0u)
	{
		football_player_start_rest(object);
		return;
	}
	target = OBJECT(object->football_player.chase_target);
	direction = vector_direction_to_offset(object, target, stage_boss_offset_ahead_of(target));
	if (direction == object->football_player.direction)
		turn = 0x1Cu;
	else if ((int8_t)(direction - object->football_player.direction) < 0)
		turn = 0xF9u;
	else
		turn = 7u;
	object->football_player.turn = turn;
	turn += object->football_player.direction;
	object->football_player.direction = turn;
	vector_set_speed_by_direction(object, turn, object->football_player.speed);
	if ((ram.random_number & 0x7Fu) != 0u)
	{
		football_player_run(object);
		return;
	}
	object->football_player.phase = FOOTBALL_PLAYER_WANDER;
	object->football_player.wait = 0x78u;
	object->football_player.turn = 5;
	football_player_run(object);
}

/* Winds up its charge (unhurtable with three or more players) */
void football_player_start_charge(struct object *object)
{
	if (ram.player_count > 2)
		stage_boss_shield(object);
	ram.players_share = ram.player_count >> 1;
	object->football_player.charge_wait = 0x86u - ram.players_share - ram.players_share;
	stage_boss_set_state(object, 0xB12u, ANIMATION_RESTART | 9u);
	football_player_check_hit(object);
}

/* Runs turning at random for its wait, then at its target again */
void football_player_wander(struct object *object)
{
	struct object *chase_target = NULL;
	int8_t turn = 0;

	if (--object->football_player.wait == 0u)
	{
		object->football_player.phase = FOOTBALL_PLAYER_RUN_AT_TARGET;
		chase_target = vector_choose_nearest_player(object);
		object->football_player.chase_target = ADDRESS(chase_target);
	}
	if (--object->football_player.runs_to_rest == 0u)
	{
		football_player_start_rest(object);
		return;
	}
	turn = object->football_player.turn;
	if ((ram.random_number & ~0xFu) == 0u)
		object->football_player.turn = -turn;
	object->football_player.direction += object->football_player.turn;
	vector_set_speed_by_direction(object, object->football_player.direction, object->football_player.speed);
	football_player_run(object);
}

/* Moves it on its run, bounces off the screen's sides and decides to pose, throw, taunt or tackle */
void football_player_run(struct object *object)
{
	uint32_t no_floor = 0, player_near = 0;
	uint8_t attributes = 0, cell = 0, next_state = 0, next_wait = 0, speed_sign = 0, y_speed_sign = 0, ignored8 = 0;
	uint16_t state_wait = 0;
	int16_t next_x = 0, next_y = 0;

	attributes = 0u;
	if (object->x_speed < 0)
		attributes = OBJECT_FACES_LEFT;
	if (((attributes ^ object->attributes) & 0x40u) == 0u)
		object->football_player.wrong_way = 0u;
	else
	{
		if (++object->football_player.wrong_way >= 0x10u)
		{
			object->attributes = attributes;
			object->football_player.wrong_way = 0u;
		}
	}
	if (((object->x_fraction + object->y_fraction) & 0x3Cu) == 0u)
		object->football_player.speed = (((uint8_t)(((0xFFu - object->vitality) >> 1) + football_player_speed_ranges_by_rank[ram.rank >> 1]) * ram.random_number) >> 8) + 0x10u;
	vector_floor_ahead(object, &cell, &no_floor);
	if ((cell & 0xFu) != 0u)
	{
		object->football_player.direction -= 0x80u;
		object->x_speed = 0;
		object->y_speed = 0;
	}
	else
	{
		speed_sign = object->x_speed >> 16;
		ram.players_share = speed_sign;
		next_x = (((object->x << 8) | object->x_fraction) + ((speed_sign << 16) | (uint16_t)object->x_speed)) >> 8;
		if (next_x < 0x30)
		{
			object->x = 0x30u;
			object->football_player.direction -= 0x80u;
			object->x_speed = 0;
			object->y_speed = 0;
		}
		else
		{
			if (next_x <= 0x180)
			{
				y_speed_sign = object->y_speed >> 16;
				ram.players_share = y_speed_sign;
				next_y = ((((uint16_t)object->y << 8) | object->y_fraction) + ((y_speed_sign << 16) | (uint16_t)object->y_speed)) >> 8;
				if (next_y < 0x58)
				{
					object->y = 0x58;
					object->football_player.direction -= 0x80u;
					object->x_speed = 0;
					object->y_speed = 0;
				}
				else
				{
					if (next_y > 0x170)
					{
						object->y = 0x170;
						object->football_player.direction -= 0x80u;
						object->x_speed = 0;
						object->y_speed = 0;
					}
				}
			}
			else
			{
				object->x = 0x180u;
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
			stage_boss_set_state(object, 0xD00u, ANIMATION_RESTART | 0xCu);
			football_player_check_hit(object);
			return;
		}
	}
	if (--object->football_player.throw_wait == 0u)
	{
		ram.players_share = ram.player_count << 1;
		object->football_player.throw_wait = 0xC6u - ram.players_share - ram.players_share - ram.players_share;
		stage_boss_set_state(object, 0x918u, ANIMATION_RESTART | 6u);
		football_player_check_hit(object);
		return;
	}
	if (stage_boss_any_player_down() == 0u)
	{
		ram.reach_x = 0x3Cu;
		ram.reach_y = 0xC;
		stage_boss_find_near_player(object, &ignored8, &player_near);
		if (player_near == 0u)
		{
			football_player_check_hit(object);
			return;
		}
		if ((uint8_t)(object->football_player.attack_health - object->vitality) < 0xCu)
		{
			next_wait = football_player_attack_delays_by_players[ram.player_count - 1];
			next_state = 0x14u;
		}
		else
		{
			object->football_player.attack_health = object->vitality;
			next_state = 0x14u;
			next_wait = 1u;
		}
		object->target_dy = (next_state << 8) | next_wait;
		object->x_speed = 0;
		object->y_speed = 0;
		football_player_start_tackle(object);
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
	stage_boss_set_state(object, state_wait, ANIMATION_RESTART | 0x10u);
	football_player_check_hit(object);
}

/* After its wait, tackles: attack animation, hit box, unhurtable */
void football_player_start_tackle(struct object *object)
{
	if (--object->football_player.wait != 0u)
	{
		football_player_check_hit(object);
		return;
	}
	stage_boss_set_state(object, 0x728u, ANIMATION_RESTART | 4u);
	object->box_width = 0x1Cu;
	object->box_dx = 0x1C;
	stage_boss_shield(object);
	stage_boss_face_nearest_player(object);
	object->football_player.wrong_way = 0u;
	football_player_tackle(object);
}

/* Its tackle's damage on the attack frames, back to standing when done */
void football_player_tackle(struct object *object)
{
	uint32_t player_near = 0;
	uint8_t next_state = 0, next_wait = 0, ignored8 = 0;

	stage_boss_attack_frame(object, 0xCu, HIT_KNOCK_UP);
	if (1u != object->football_player.charge_wait)
		object->football_player.charge_wait--;
	if (1u != object->football_player.throw_wait)
		object->football_player.throw_wait--;
	if (--object->football_player.wait != 0u)
	{
		football_player_check_hit(object);
		return;
	}
	stage_boss_set_state(object, 0x214u, ANIMATION_RESTART);
	stage_boss_set_hit_box(object, football_player_box);
	object->flags = (object->flags & ~OBJECT_INVULNERABLE) | OBJECT_SHOWN | OBJECT_HITTABLE;
	ram.reach_x = 0x3Cu;
	ram.reach_y = 0xC;
	stage_boss_find_near_player(object, &ignored8, &player_near);
	if (player_near == 0u)
	{
		football_player_check_hit(object);
		return;
	}
	if ((uint8_t)(object->football_player.attack_health - object->vitality) < 0xCu)
	{
		next_wait = football_player_attack_delays_by_players[ram.player_count - 1];
		next_state = 0x14u;
	}
	else
	{
		object->football_player.attack_health = object->vitality;
		next_state = 0x14u;
		next_wait = 1u;
	}
	object->target_dy = (next_state << 8) | next_wait;
	object->x_speed = 0;
	object->y_speed = 0;
	football_player_start_tackle(object);
}

/* Rests until its animation ends, then runs again */
void football_player_rest(struct object *object)
{
	if ((object->animation_flags & ANIMATION_ENDED) == 0u)
	{
		football_player_check_hit(object);
		return;
	}
	football_player_start_run(object);
}

/* After its wait, throws a football */
void football_player_throw(struct object *object)
{
	uint32_t child_placed = 0;
	struct object *ball = NULL;

	if (--object->football_player.wait != 0u)
	{
		football_player_shield_if_crowded(object);
		return;
	}
	stage_boss_set_state(object, 0xA00u, ANIMATION_RESTART | 7u);
	spawn_list_2_child(object, football_player_throw_child, &ball, &child_placed);
	vector_queue_sound(SOUND_FOOTBALL_THROWN);
	football_player_check_hit(object);
}

/* Makes it unhurtable when three or four play */
void football_player_shield_if_crowded(struct object *object)
{
	if (ram.player_count <= 2)
	{
		football_player_check_hit(object);
		return;
	}
	stage_boss_shield(object);
	football_player_check_hit(object);
}

/* Its throw's animation, hurting on the attack frames */
void football_player_throwing(struct object *object)
{
	uint32_t player_near = 0;
	uint8_t frame = 0, next_state = 0, next_wait = 0, ignored8 = 0;

	object->flags |= OBJECT_SHOWN | OBJECT_HITTABLE;
	frame = object->animation_flags;
	if ((frame & ANIMATION_ENDED) == 0u)
	{
		if ((frame & ANIMATION_MARK) == 0u)
		{
			object->damage = 0u;
			object->attack = HIT_NONE;
			football_player_check_hit(object);
			return;
		}
		object->damage = 4u;
		object->attack = HIT_KNOCK_UP;
		football_player_check_hit(object);
		return;
	}
	stage_boss_set_state(object, 0x214u, ANIMATION_RESTART);
	stage_boss_set_hit_box(object, football_player_box);
	object->flags = (object->flags & ~OBJECT_INVULNERABLE) | OBJECT_SHOWN | OBJECT_HITTABLE;
	ram.reach_x = 0x3Cu;
	ram.reach_y = 0xC;
	stage_boss_find_near_player(object, &ignored8, &player_near);
	if (player_near == 0u)
	{
		football_player_check_hit(object);
		return;
	}
	if ((uint8_t)(object->football_player.attack_health - object->vitality) < 0xCu)
	{
		next_wait = football_player_attack_delays_by_players[ram.player_count - 1];
		next_state = 0x14u;
	}
	else
	{
		object->football_player.attack_health = object->vitality;
		next_state = 0x14u;
		next_wait = 1u;
	}
	object->target_dy = (next_state << 8) | next_wait;
	object->x_speed = 0;
	object->y_speed = 0;
	football_player_start_tackle(object);
}

/* Waits out the charge's wind-up, then charges */
void football_player_charge_windup(struct object *object)
{
	if (--object->football_player.wait != 0u && (object->animation_flags & ANIMATION_ENDED) == 0u)
	{
		football_player_shield_if_crowded(object);
		return;
	}
	stage_boss_set_state(object, 0xC00u, ANIMATION_RESTART | 0xAu);
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	football_player_check_hit(object);
}

/* Charges, leaving its line of pictures behind */
void football_player_charge(struct object *object)
{
	uint32_t player_near = 0;
	uint8_t frame = 0, next_state = 0, next_wait = 0, ignored8 = 0;
	struct object *piece = NULL;

	object->flags |= OBJECT_SHOWN | OBJECT_HITTABLE;
	frame = object->animation_flags;
	if ((frame & ANIMATION_ENDED) != 0u)
	{
		stage_boss_set_state(object, 0x214u, ANIMATION_RESTART);
		stage_boss_set_hit_box(object, football_player_box);
		object->flags = (object->flags & ~OBJECT_INVULNERABLE) | OBJECT_SHOWN | OBJECT_HITTABLE;
		ram.reach_x = 0x3Cu;
		ram.reach_y = 0xC;
		stage_boss_find_near_player(object, &ignored8, &player_near);
		if (player_near == 0u)
		{
			football_player_check_hit(object);
			return;
		}
		if ((uint8_t)(object->football_player.attack_health - object->vitality) < 0xCu)
		{
			next_wait = football_player_attack_delays_by_players[ram.player_count - 1];
			next_state = 0x14u;
		}
		else
		{
			object->football_player.attack_health = object->vitality;
			next_state = 0x14u;
			next_wait = 1u;
		}
		object->target_dy = (next_state << 8) | next_wait;
		object->x_speed = 0;
		object->y_speed = 0;
		football_player_start_tackle(object);
		return;
	}
	if ((frame & ANIMATION_MARK) == 0u)
	{
		football_player_check_hit(object);
		return;
	}
	spawn_list_2_child(object, football_player_charge_child, &piece, &player_near);
	ram.object_group_count = 0u;
	vector_queue_sound(SOUND_FOOTBALL_PLAYER_CHARGES);
	football_player_check_hit(object);
}

/* The pose it strikes once when its health falls under 60 */
void football_player_hurt_pose(struct object *object)
{
	if ((object->animation_flags & ANIMATION_ENDED) == 0u)
	{
		football_player_check_hit(object);
		return;
	}
	stage_boss_set_state(object, 0xE78u, ANIMATION_RESTART | 2u);
	football_player_check_hit(object);
}

/* Waits after the pose, then takes its stance again */
void football_player_hurt_pose_wait(struct object *object)
{
	if (--object->football_player.wait == 0u)
	{
		object->football_player.charge_wait = 0x86u - ram.rank - ram.rank;
		stage_boss_set_state(object, 0x600u, ANIMATION_RESTART | 3u);
		return;
	}
	football_player_check_hit(object);
}

/* Flinches until its animation ends */
void football_player_flinch(struct object *object)
{
	uint32_t player_near = 0;
	uint8_t next_state = 0, next_wait = 0, ignored8 = 0;

	if ((object->animation_flags & ANIMATION_ENDED) == 0u)
		return;
	stage_boss_set_state(object, 0x206u, ANIMATION_RESTART);
	stage_boss_set_hit_box(object, football_player_box);
	object->flags = (object->flags & ~OBJECT_INVULNERABLE) | OBJECT_SHOWN | OBJECT_HITTABLE;
	ram.reach_x = 0x3Cu;
	ram.reach_y = 0xC;
	stage_boss_find_near_player(object, &ignored8, &player_near);
	if (player_near == 0u)
	{
		football_player_check_hit(object);
		return;
	}
	if ((uint8_t)(object->football_player.attack_health - object->vitality) < 0xCu)
	{
		next_wait = football_player_attack_delays_by_players[ram.player_count - 1];
		next_state = 0x14u;
	}
	else
	{
		object->football_player.attack_health = object->vitality;
		next_state = 0x14u;
		next_wait = 1u;
	}
	object->target_dy = (next_state << 8) | next_wait;
	object->x_speed = 0;
	object->y_speed = 0;
	football_player_start_tackle(object);
}

/* Knocked back; stands up when it lands */
void football_player_knocked_back(struct object *object)
{
	if (stage_boss_move_on_screen(object) == 0u)
		return;
	stage_boss_set_state(object, 0x600u, ANIMATION_RESTART | 3u);
}

/* Beaten and thrown; after landing goes to its last state with a cry */
void football_player_knocked_out(struct object *object)
{
	if (stage_boss_move_on_screen(object))
	{
		if (--object->football_player.wait == 0u)
		{
			object->football_player.phase = FOOTBALL_PLAYER_DEFEATED;
			object->football_player.wait = 0x78u;
			vector_queue_sound(VOICE_FOOTBALL_PLAYER_OUT);
			return;
		}
	}
}

/* Blinks out; then plays area_clear, marks the boss beaten and moves the stage on */
void football_player_defeated(struct object *object)
{
	if (stage_boss_blink_out(object) == 0u)
		return;
	ram.unused_stage_flag = 0u;
	vector_queue_sound_unless_attract(SONG_AREA_CLEAR);
	ram.boss_beaten = 1u;
	ram.step_phase++;
	ram.step_subphase = 1u;
	ram.step_countdown = 0u;
}

/* Its hits: a flinch, a knock back, or beaten (boss_defeated) and thrown */
void football_player_check_hit(struct object *object)
{
	struct object *hitter = NULL;
	uint32_t not_hit = 0, beaten = 0;

	stage_boss_check_hit(object, football_player_beaten_vitality, &hitter, &not_hit, &beaten);
	if (not_hit)
		return;
	if (beaten)
	{
		vector_queue_sound(SOUND_STOP);
		vector_queue_sound_unless_attract(SONG_BOSS_DEFEATED);
		stage_boss_set_state(object, 0x1178u, ANIMATION_RESTART | 0xFu);
		stage_boss_knock_away(object, 0x600u, 0x400u);
		return;
	}
	ram.palette_request_kind = PALETTE_REQUEST_EFFECT;
	vector_palette_request(0xEu);
	if ((uint8_t)(object->football_player.flinch_health - object->vitality) <= 8u)
	{
		stage_boss_set_state(object, 0xF06u, ANIMATION_RESTART | 0xDu);
		return;
	}
	object->football_player.flinch_health = object->vitality;
	stage_boss_set_state(object, 0x1006u, ANIMATION_RESTART | 0xEu);
	stage_boss_knock_away(object, 0x600u, 0x400u);
	object->z = (object->z & 0xFF00u) | (object->z + 1u & 0xFFu);
	football_player_knocked_back(object);
}
