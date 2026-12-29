/**
 *    Name:        bosses/stage_bosses.c
 *    Description: what the bosses of stages 3, 4 and 5 share: states, hit checks, the floor, targets
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* True when a player in play is in a state its class marks negative (down or hurt): the bosses taunt
   then */
uint32_t stage_boss_any_player_down(void)
{
	uint32_t player_down = 0;
	uint8_t playing_bits = 0;
	uint8_t bits_from_marge = 0, bits_from_homer = 0, bits_from_bart = 0;

	bits_from_marge = ram.players_playing;
	playing_bits = bits_from_marge >> 1;
	if ((bits_from_marge & 1u) == 0u || (int8_t)OBJECT_NUMBER(0)->state >= 0)
	{
		bits_from_homer = playing_bits;
		playing_bits = bits_from_homer >> 1;
		if ((bits_from_homer & 1u) == 0u || (int8_t)OBJECT_NUMBER(2)->state >= 0)
		{
			bits_from_bart = playing_bits;
			playing_bits = bits_from_bart >> 1;
			if (((bits_from_bart & 1u) == 0u || (int8_t)OBJECT_NUMBER(4)->state >= 0) && ((playing_bits & 1u) == 0u || (int8_t)OBJECT_NUMBER(6)->state >= 0))
			{
				player_down = 0u;
				return player_down;
			}
		}
	}
	player_down = 1u;
	return player_down;
}

/* Stops the boss and gives it an animation, a state and that state's wait */
void stage_boss_set_state(struct object *object, uint16_t state_wait, uint16_t animation_number)
{
	object->animation = animation_number >> 8;
	object->x_speed = 0;
	object->y_speed = 0;
	object->target_dy = state_wait;
}

/* Marks the boss as in the air (bit 3 of its flags) */
void stage_boss_set_airborne(struct object *object)
{
	object->flags |= 8u;
}

/* Clears the in-the-air mark of the boss's flags as it lands */
void stage_boss_clear_airborne(struct object *object)
{
	object->flags &= ~8u;
}

/* Throws the boss up and away from its attacker or the screen's edge, and marks it in the air */
void stage_boss_knock_away(struct object *object, uint16_t z_speed)
{
	uint32_t negative = 0;
	uint16_t floor_cell = 0, x_place = 0;
	uint16_t knock_speed = 0;
	uint8_t attributes = 0;
	uint16_t boss_x = 0, boss_x_at_wall = 0;
	struct object *hit_by = NULL;

	object->z_speed = z_speed;
	vector_floor_ahead_x(object, &floor_cell, &negative);
	if (floor_cell >> 8 == 0u)
	{
		boss_x = object->x;
		x_place = boss_x;
	}
	else
	{
		boss_x_at_wall = object->x;
		x_place = boss_x_at_wall;
		if ((int16_t)x_place > 0xE0)
		{
			if ((int16_t)x_place > 0xE0)
			{
				knock_speed = leftover_y;
				knock_speed = 0u - knock_speed;
				leftover_y = knock_speed;
				object->x_speed = leftover_y;
				stage_boss_set_airborne(object);
				return;
			}
			boss_x = object->x;
			x_place = boss_x;
			if ((int16_t)x_place < 0x78)
			{
				if ((int16_t)leftover_y >= 0)
				{
					object->x_speed = leftover_y;
					stage_boss_set_airborne(object);
					return;
				}
				if ((int16_t)leftover_y < 0)
				{
					knock_speed = leftover_y;
					knock_speed = 0u - knock_speed;
					leftover_y = knock_speed;
					object->x_speed = leftover_y;
					stage_boss_set_airborne(object);
					return;
				}
			}
			if ((int16_t)x_place <= 0x138)
			{
				hit_by = OBJECT(object->hit_by);
				attributes = hit_by->attributes;
				if ((attributes & 0x40u) == 0u)
				{
					object->x_speed = leftover_y;
					stage_boss_set_airborne(object);
					return;
				}
				knock_speed = leftover_y;
				knock_speed = 0u - knock_speed;
				leftover_y = knock_speed;
				object->x_speed = leftover_y;
				stage_boss_set_airborne(object);
				return;
			}
			if ((int16_t)leftover_y >= 0)
			{
				knock_speed = leftover_y;
				knock_speed = 0u - knock_speed;
				leftover_y = knock_speed;
				object->x_speed = leftover_y;
				stage_boss_set_airborne(object);
				return;
			}
			if ((int16_t)leftover_y < 0)
			{
				object->x_speed = leftover_y;
				stage_boss_set_airborne(object);
				return;
			}
			hit_by = OBJECT(object->hit_by);
			attributes = hit_by->attributes;
			if ((attributes & 0x40u) != 0u)
			{
				knock_speed = leftover_y;
				knock_speed = 0u - knock_speed;
				leftover_y = knock_speed;
			}
			object->x_speed = leftover_y;
			stage_boss_set_airborne(object);
			return;
		}
	}
	if ((int16_t)x_place < 0x78)
	{
		if ((int16_t)leftover_y >= 0)
		{
			object->x_speed = leftover_y;
			stage_boss_set_airborne(object);
			return;
		}
		if ((int16_t)leftover_y < 0)
		{
			knock_speed = leftover_y;
			knock_speed = 0u - knock_speed;
			leftover_y = knock_speed;
			object->x_speed = leftover_y;
			stage_boss_set_airborne(object);
			return;
		}
	}
	if ((int16_t)x_place <= 0x138)
	{
		hit_by = OBJECT(object->hit_by);
		attributes = hit_by->attributes;
		if ((attributes & 0x40u) == 0u)
		{
			object->x_speed = leftover_y;
			stage_boss_set_airborne(object);
			return;
		}
		knock_speed = leftover_y;
		knock_speed = 0u - knock_speed;
		leftover_y = knock_speed;
		object->x_speed = leftover_y;
		stage_boss_set_airborne(object);
		return;
	}
	if ((int16_t)leftover_y >= 0)
	{
		knock_speed = leftover_y;
		knock_speed = 0u - knock_speed;
		leftover_y = knock_speed;
		object->x_speed = leftover_y;
		stage_boss_set_airborne(object);
		return;
	}
	if ((int16_t)leftover_y < 0)
	{
		object->x_speed = leftover_y;
		stage_boss_set_airborne(object);
		return;
	}
	hit_by = OBJECT(object->hit_by);
	attributes = hit_by->attributes;
	if ((attributes & 0x40u) != 0u)
	{
		knock_speed = leftover_y;
		knock_speed = 0u - knock_speed;
		leftover_y = knock_speed;
	}
	object->x_speed = leftover_y;
	stage_boss_set_airborne(object);
}

/* Unused: when the boss is beaten by a kind 5 object, marks that object. */
void unused_stage_boss_mark_kind_5_hitter(struct object *object)
{
	uint8_t hit = 0;
	struct object *hitter = NULL;
	uint8_t hit_2 = 0, kind = 0;
	struct object *hit_by = NULL;

	hit_2 = object->hit;
	hit = hit_2;
	if ((int8_t)hit < 0x10)
		return;
	if (hit == 0xFFu)
	{
		hit_by = OBJECT(object->hit_by);
		hitter = hit_by;
		kind = hitter->kind;
		if (kind == 5u)
		{
			hitter->enemy_class = 1;
			return;
		}
	}
}

/* 18 pixels in front of the object in U, by the way it faces */
uint16_t stage_boss_offset_ahead_of(struct object *other)
{
	uint8_t offset = 0, other_attributes = 0;
	uint16_t offset_ahead = 0;
	uint8_t attributes = 0;

	attributes = other->attributes;
	other_attributes = attributes;
	offset = 0x18u;
	if ((other_attributes & 0x40u) != 0u)
		offset = 0u - offset;
	offset_ahead = ((uint32_t)other_attributes << 8) | offset;
	return offset_ahead;
}

/* Stops the boss at the screen's sides and keeps it on the floor */
uint32_t stage_boss_move_on_screen(struct object *object)
{
	uint32_t carry = 0;
	uint16_t next_x = 0, x_and_fraction = 0;
	uint8_t next_x_low = 0;
	uint8_t x_speed_2 = 0, x_high = 0;
	uint16_t x_low_and_fraction = 0, x_speed = 0, x_speed_3 = 0, x_speed_4 = 0;

	x_low_and_fraction = (((uint32_t)(object->x & 0xFFu) << 8u) | object->x_fraction);
	x_and_fraction = x_low_and_fraction;
	x_speed = object->x_speed;
	carry = (uint16_t)(x_and_fraction + x_speed) < x_and_fraction;
	next_x_low = (uint16_t)(x_and_fraction + x_speed) >> 8;
	x_speed_2 = (uint8_t)(object->x_speed >> 8u);
	x_high = (uint8_t)(object->x >> 8u);
	next_x = ((uint32_t)(uint8_t)(((uint16_t)(int8_t)x_speed_2 >> 8) + x_high + carry) << 8) | next_x_low;
	if ((int16_t)next_x >= 0x70)
	{
		if ((int16_t)next_x > 0x140)
		{
			x_speed_3 = object->x_speed;
			if ((int16_t)x_speed_3 >= 0)
				return stage_boss_stop_on_floor(object);
		}
		return stage_boss_follow_floor(object);
	}
	x_speed_4 = object->x_speed;
	if ((int16_t)x_speed_4 >= 0)
		return stage_boss_follow_floor(object);
	return stage_boss_stop_on_floor(object);
}

/* Stops the boss where there is no floor, takes the floor's priority and height, and falls to it */
uint32_t stage_boss_follow_floor(struct object *object)
{
	uint32_t negative = 0;
	uint8_t floor_height_high = 0, floor_height_low = 0, floor_value = 0;
	uint16_t floor_cell = 0, z = 0;
	uint8_t attributes = 0;
	uint16_t floor_height = 0, z_2 = 0;

	vector_floor_ahead(object, &floor_cell, &negative);
	floor_value = (uint8_t)(floor_cell >> 8);
	if ((int8_t)floor_value >= 0)
	{
		ram.priority_bits = floor_value & 0x30u;
		attributes = object->attributes;
		object->attributes = (attributes & 0xCFu) | ram.priority_bits;
		floor_height = (uint8_t)((((floor_value & 0xFu) << 1) << 1) << 1);
		floor_height_high = (uint8_t)(floor_height >> 8);
		floor_height_low = (uint8_t)floor_height;
		z_2 = object->z;
		if ((int16_t)z_2 < (int16_t)(((uint32_t)floor_height_high << 8) | floor_height_low))
		{
			object->y_speed = 0;
			return stage_boss_stop_on_floor(object);
		}
		object->floor_z = ((uint32_t)floor_height_high << 8) | floor_height_low;
		z = ((uint32_t)floor_height_high << 8) | floor_height_low;
		return stage_boss_settle(object, z);
	}
	vector_floor_ahead_x(object, &floor_cell, &negative);
	floor_value = (uint8_t)(floor_cell >> 8);
	if ((int8_t)floor_value >= 0)
	{
		object->y_speed = 0;
		ram.priority_bits = floor_value & 0x30u;
		attributes = object->attributes;
		object->attributes = (attributes & 0xCFu) | ram.priority_bits;
		floor_height = (uint8_t)((((floor_value & 0xFu) << 1) << 1) << 1);
		floor_height_high = (uint8_t)(floor_height >> 8);
		floor_height_low = (uint8_t)floor_height;
		z_2 = object->z;
		if ((int16_t)z_2 < (int16_t)(((uint32_t)floor_height_high << 8) | floor_height_low))
		{
			object->y_speed = 0;
			return stage_boss_stop_on_floor(object);
		}
		object->floor_z = ((uint32_t)floor_height_high << 8) | floor_height_low;
		z = ((uint32_t)floor_height_high << 8) | floor_height_low;
		return stage_boss_settle(object, z);
	}
	object->x_speed = 0;
	vector_floor_ahead_y(object, &floor_cell, &negative);
	floor_value = (uint8_t)(floor_cell >> 8);
	if ((int8_t)floor_value >= 0)
	{
		ram.priority_bits = floor_value & 0x30u;
		attributes = object->attributes;
		object->attributes = (attributes & 0xCFu) | ram.priority_bits;
		floor_height = (uint8_t)((((floor_value & 0xFu) << 1) << 1) << 1);
		floor_height_high = (uint8_t)(floor_height >> 8);
		floor_height_low = (uint8_t)floor_height;
		z_2 = object->z;
		if ((int16_t)z_2 < (int16_t)(((uint32_t)floor_height_high << 8) | floor_height_low))
		{
			object->y_speed = 0;
			return stage_boss_stop_on_floor(object);
		}
		object->floor_z = ((uint32_t)floor_height_high << 8) | floor_height_low;
		z = ((uint32_t)floor_height_high << 8) | floor_height_low;
		return stage_boss_settle(object, z);
	}
	if ((int8_t)floor_value < 0)
	{
		object->y_speed = 0;
		return stage_boss_stop_on_floor(object);
	}
	object->y_speed = 0;
	ram.priority_bits = floor_value & 0x30u;
	attributes = object->attributes;
	object->attributes = (attributes & 0xCFu) | ram.priority_bits;
	floor_height = (uint8_t)((((floor_value & 0xFu) << 1) << 1) << 1);
	floor_height_high = (uint8_t)(floor_height >> 8);
	floor_height_low = (uint8_t)floor_height;
	z_2 = object->z;
	if ((int16_t)z_2 < (int16_t)(((uint32_t)floor_height_high << 8) | floor_height_low))
	{
		object->y_speed = 0;
		return stage_boss_stop_on_floor(object);
	}
	object->floor_z = ((uint32_t)floor_height_high << 8) | floor_height_low;
	z = ((uint32_t)floor_height_high << 8) | floor_height_low;
	return stage_boss_settle(object, z);
}

/* Stops the boss's x speed and settles it on its floor height */
uint32_t stage_boss_stop_on_floor(struct object *object)
{
	uint16_t z = 0;
	uint16_t floor_z = 0;

	object->x_speed = 0;
	floor_z = object->floor_z;
	z = floor_z;
	return stage_boss_settle(object, z);
}

/* Pulls the boss down to its floor; on landing stops it and clears its in-the-air mark */
uint32_t stage_boss_settle(struct object *object, uint16_t z)
{
	uint32_t landed = 0;
	uint16_t z_2 = 0, z_speed = 0, z_speed_2 = 0;

	z_2 = object->z;
	if ((int16_t)z < (int16_t)z_2)
	{
		z_speed = object->z_speed;
		object->z_speed = z_speed - 0x60u;
		landed = 0u;
		return landed;
	}
	object->z = z;
	z_speed_2 = object->z_speed;
	leftover_y = z_speed_2;
	if (z_speed_2 != 0u)
	{
		object->z_speed = 0;
		stage_boss_clear_airborne(object);
	}
	landed = 1u;
	return landed;
}

/* Sets the object active and shown (flags C0) */
void stage_boss_activate(struct object *object)
{
	object->flags = 0xC0u;
}

/* A player's object in U, from a random slot on to the first one in use */
struct object *stage_boss_pick_random_player(void)
{
	uint32_t slot_empty = 0;
	struct object *player = NULL;
	uint8_t start_player_high = 0, start_player_low = 0;
	uint16_t player_offset = 0, start_player = 0;

	player_offset = (ram.random_number & 3u) * 0xC0u;
	start_player = player_offset + ADDRESS(OBJECT_NUMBER(0));
	start_player_high = start_player >> 8;
	start_player_low = start_player;
	player = OBJECT(((uint32_t)start_player_high << 8) | start_player_low);
	stage_boss_next_player_slot(&player, &slot_empty);
	if (slot_empty == 0u)
		return player;
	stage_boss_next_player_slot(&player, &slot_empty);
	if (slot_empty == 0u)
		return player;
	stage_boss_next_player_slot(&player, &slot_empty);
	if (slot_empty)
		stage_boss_next_player_slot(&player, &slot_empty);
	return player;
}

/* The next player's slot after U, wrapping from Lisa's to Marge's, and whether it is in use */
void stage_boss_next_player_slot(struct object **p_player, uint32_t *p_slot_empty)
{
	struct object *player = *p_player;
	uint32_t slot_empty = *p_slot_empty;

	player = AFTER(player, 2);
	if (player == OBJECT_NUMBER(8))
		player = OBJECT_NUMBER(0);
	slot_empty = player->flags == 0u;
	*p_player = player;
	*p_slot_empty = slot_empty;
}

/* Turns the direction in the scratch byte by B toward the object in U */
void stage_boss_turn_toward(struct object *object, struct object *other, uint16_t turn_step)
{
	uint32_t overflow = 0;
	uint8_t turn = 0;
	uint8_t current_direction = 0, wanted_direction = 0;

	turn_step = vector_direction_to_offset(object, other, turn_step);
	turn = (uint8_t)turn_step;
	current_direction = ram.turning_direction;
	wanted_direction = ((turn_step & ~0xFFu) | turn) >> 8;
	overflow = (uint32_t)(int8_t)wanted_direction - (int8_t)current_direction != (uint32_t)(int8_t)(wanted_direction - current_direction);
	if ((int8_t)wanted_direction < (int8_t)current_direction)
	{
		if (overflow == 0u)
			turn = 0u - turn;
	}
	else if (overflow)
	{
		turn = 0u - turn;
		ram.turning_direction += turn;
		return;
	}
	ram.turning_direction += turn;
}

/* Notes in field 27 which player's attack beat the boss, for the score */
struct object *stage_boss_note_beater(struct object *object)
{
	struct object *object_2 = NULL;
	uint8_t shadow_player = 0;
	struct object *hit_by = NULL;

	hit_by = OBJECT(object->hit_by);
	object_2 = hit_by;
	shadow_player = object_2->shadow_player;
	object->points = shadow_player & ~0xFu;
	return object_2;
}

/* Asks the score routine to award the beater one score step */
void stage_boss_award_score(struct object *object)
{
	uint8_t points = 0;

	points = object->points;
	object->points = points | 0x81u;
}

/* The first player in play within the ranges in the scratch words, in U, carry set if one is */
void stage_boss_find_near_player(struct object *object, struct object **p_player, uint16_t *p_playing_bits, uint32_t *p_player_near)
{
	uint32_t player_near = *p_player_near;
	uint16_t playing_bits = 0;
	struct object *player = NULL;

	player = OBJECT_NUMBER(0);
	playing_bits = ram.players_playing;
	stage_boss_player_is_near(object, player, &playing_bits, &player_near);
	if (player_near == 0u)
	{
		player = OBJECT_NUMBER(2);
		stage_boss_player_is_near(object, player, &playing_bits, &player_near);
		if (player_near == 0u)
		{
			player = OBJECT_NUMBER(4);
			stage_boss_player_is_near(object, player, &playing_bits, &player_near);
			if (player_near == 0u)
			{
				player = OBJECT_NUMBER(6);
				stage_boss_player_is_near(object, player, &playing_bits, &player_near);
			}
		}
	}
	*p_player = player;
	*p_playing_bits = playing_bits;
	*p_player_near = player_near;
}

/* Whether the player in U is in play and within the ranges in the scratch words */
void stage_boss_player_is_near(struct object *object, struct object *object_2, uint16_t *p_playing_bits, uint32_t *p_player_near)
{
	uint8_t playing_bits = (uint8_t)*p_playing_bits;
	uint32_t player_near = *p_player_near;
	uint16_t distance = 0, playing_bits_left = 0;
	uint8_t saved_player_bits = 0;
	uint8_t player_bits = 0;
	uint16_t own_x = 0, player_at_x = 0, x_distance = 0, own_y = 0, player_at_y = 0, y_distance = 0;

	player_bits = playing_bits;
	playing_bits_left = player_bits >> 1;
	if ((player_bits & 1u) == 0u)
	{
		player_near = 0u;
		playing_bits_left &= 0xFFu;
	}
	else
	{
		saved_player_bits = (uint8_t)playing_bits_left;
		own_x = object->x;
		player_at_x = object_2->x;
		distance = own_x - player_at_x;
		x_distance = distance >> 15 ? 0u - distance : distance;
		playing_bits_left = saved_player_bits;
		if (ram.reach_x <= (int16_t)x_distance)
		{
			player_near = 0u;
			playing_bits_left &= 0xFFu;
		}
		else
		{
			saved_player_bits = (uint8_t)playing_bits_left;
			own_y = object->y;
			player_at_y = object_2->y;
			distance = own_y - player_at_y;
			distance = (uint16_t)(distance >> 15 ? 0u - distance : distance);
			y_distance = distance;
			playing_bits_left = (distance & ~0xFFu) | saved_player_bits;
			if (ram.reach_y <= (int16_t)y_distance)
			{
				player_near = 0u;
				playing_bits_left &= 0xFFu;
			}
			else
			{
				player_near = 1u;
				playing_bits_left = (playing_bits_left & 0xFFu) | ((uint32_t)(uint8_t)~(playing_bits_left >> 8) << 8);
			}
		}
	}
	*p_playing_bits = playing_bits_left;
	*p_player_near = player_near;
}

/* True when a player's object is in the air (its height not 0) */
void stage_boss_any_player_off_floor(struct object **p_player, uint32_t *p_player_off_floor)
{
	uint32_t player_off_floor = *p_player_off_floor;
	struct object *player = NULL;

	player = OBJECT_NUMBER(0);
	stage_boss_player_off_floor(&player, &player_off_floor);
	if (player_off_floor == 0u)
	{
		player = OBJECT_NUMBER(2);
		stage_boss_player_off_floor(&player, &player_off_floor);
		if (player_off_floor == 0u)
		{
			player = OBJECT_NUMBER(4);
			stage_boss_player_off_floor(&player, &player_off_floor);
			if (player_off_floor == 0u)
			{
				player = OBJECT_NUMBER(6);
				stage_boss_player_off_floor(&player, &player_off_floor);
			}
		}
	}
	*p_player = player;
	*p_player_off_floor = player_off_floor;
}

/* Whether the player in U is in use and off the floor */
void stage_boss_player_off_floor(struct object **p_object, uint32_t *p_player_off_floor)
{
	struct object *object = *p_object;
	uint32_t player_off_floor = *p_player_off_floor;
	uint16_t z = 0;

	if (object->flags == 0u)
		player_off_floor = 0u;
	else
	{
		z = object->z;
		object = OBJECT(z);
		if (z == 0u)
			player_off_floor = 0u;
		else
			player_off_floor = 1u;
	}
	*p_object = object;
	*p_player_off_floor = player_off_floor;
}

/* Makes the boss unhurtable (bit 2 of its flags) */
void stage_boss_shield(struct object *object)
{
	object->flags |= 4u;
}

/* Makes the boss hurtable again */
void stage_boss_unshield(struct object *object)
{
	object->flags &= ~4u;
}

/* Whether the boss was hit this frame: 0 no, 1 hurt, FF beaten (its health at or below its limit for the
   players) */
void stage_boss_check_hit(struct object *object, uint16_t health_limits, struct object **p_object_2, uint32_t *p_not_hit, uint32_t *p_beaten)
{
	struct object *object_2 = *p_object_2;
	uint32_t not_hit = *p_not_hit;
	uint32_t beaten = *p_beaten;
	uint8_t behaviour = 0, health = 0, players = 0;
	uint16_t command = 0;
	uint8_t hit = 0, vitality = 0, vitality_2 = 0;
	struct object *hit_by = NULL;

	if ((object->flags & 0x20u) == 0u)
	{
		beaten = 0u;
		not_hit = 1u;
	}
	else
	{
		hit = object->hit;
		behaviour = hit;
		if ((int8_t)behaviour < 0x11)
		{
			beaten = 0u;
			not_hit = 1u;
		}
		else
		{
			object->damage = 0u;
			object->attack = 0u;
			hit_by = OBJECT(object->hit_by);
			object_2 = hit_by;
			if ((int16_t)ADDRESS(object_2) >= 0x4A40 && (int16_t)ADDRESS(object_2) < 0x4D40)
			{
				object_2->behaviour = (object_2->behaviour & 0xFFu) | ((behaviour & 0xFFu) << 8u);
				ACROSS16(object_2->hit_box, 1) = ADDRESS(object);
			}
			object->flags = 0x80u;
			vitality = object->vitality;
			health = vitality;
			players = ram.player_count;
			if (health <= BEATEN_HEALTH(health_limits + (int8_t)players))
			{
				vitality_2 = object->vitality;
				health = vitality_2;
			}
			if (health <= BEATEN_HEALTH(health_limits + (int8_t)players))
			{
				object->vitality = 0u;
				object_2 = stage_boss_note_beater(object);
				command = 0x6600u;
				vector_queue_sound(command);
				beaten = 1u;
				not_hit = 0xFFu == 0u;
			}
			else
			{
				command = 0x6600u;
				vector_queue_sound(command);
				beaten = 0u;
				not_hit = 1u == 0u;
			}
		}
	}
	*p_object_2 = object_2;
	*p_not_hit = not_hit;
	*p_beaten = beaten;
}

/* Blinks the beaten boss for its wait, then removes it and awards its score (carry set when gone) */
uint32_t stage_boss_blink_out(struct object *object)
{
	uint32_t gone = 0;
	uint8_t blinks_left = 0;

	object->flags = (object->flags ^ 0x80u) | 4u;
	blinks_left = object->stage_boss.wait;
	object->stage_boss.wait = blinks_left - 1u;
	if (blinks_left != 1u)
	{
		gone = 0u;
		return gone;
	}
	object->flags = 0u;
	stage_boss_award_score(object);
	gone = 1u;
	return gone;
}

/* Gives the boss its attack's damage on the animation's attack frames, and says whether the animation
   ended */
uint32_t stage_boss_attack_frame(struct object *object, uint16_t damage)
{
	uint32_t animation_ended = 0;
	uint8_t animation_flags = 0, animation_flags_2 = 0;

	animation_flags = object->animation_flags;
	if ((animation_flags & 2u) != 0u)
		stage_boss_unshield(object);
	else
		damage = 0u;
	object->damage = (uint8_t)(damage >> 8u);
	object->attack = (uint8_t)damage;
	animation_flags_2 = object->animation_flags;
	animation_ended = animation_flags_2 & 1u;
	return animation_ended;
}

/* Copies a hit box record into the boss's fields 1F-24 */
void stage_boss_set_hit_box(struct object *object, uint16_t box)
{
	uint16_t box_rest = 0, height = 0;
	uint16_t box_record = 0;

	box_record = box;
	box_rest = box_record + 2u;
	object->box_width = BOSS_BOX(box_record)->width;
	object->box_depth = BOSS_BOX(box_record)->depth;
	height = (((uint32_t)BOSS_BOX(box_rest - 0x2u)->height << 8u) | (uint8_t)BOSS_BOX(box_rest - 0x2u)->dx);
	object->box_height = (uint8_t)(height >> 8u);
	object->box_dx = (uint8_t)height;
	object->box_dz = height >> 8;
	leftover_y = box_rest;
}

/* Unused: faces the way it moves in x, restarting its animation when it turns. */
void unused_stage_boss_face_motion(struct object *object)
{
	uint8_t facing = 0;
	uint8_t attributes = 0, attributes_2 = 0, animation = 0;
	uint16_t x_speed = 0;

	facing = 0u;
	x_speed = object->x_speed;
	if ((int16_t)x_speed < 0)
		facing = 0x40u;
	attributes = object->attributes;
	if (((facing ^ attributes) & 0x40u) != 0u)
	{
		attributes_2 = object->attributes;
		object->attributes = attributes_2 ^ 0x40u;
		animation = object->animation;
		object->animation = animation | 0x80u;
	}
}

/* Turns the boss toward the nearest player (in U) */
struct object *stage_boss_face_nearest_player(struct object *object)
{
	uint8_t attributes = 0;
	struct object *target_player = NULL;
	uint8_t attributes_2 = 0;
	uint16_t own_x = 0, target_x = 0;

	target_player = vector_choose_nearest_player(object);
	attributes_2 = object->attributes;
	attributes = attributes_2 & 0xBFu;
	own_x = object->x;
	target_x = target_player->x;
	if ((int16_t)target_x < (int16_t)own_x)
		attributes |= 0x40u;
	object->attributes = attributes;
	return target_player;
}

/* Sets the boss's speeds in direction A at the speed the table in Y gives for the rank */
void stage_boss_walk_by_rank(struct object *object, uint16_t speeds_by_rank, uint16_t direction)
{
	uint16_t heading = 0;

	heading = (direction & ~0xFFu) | WALK_SPEED(speeds_by_rank + (ram.rank >> 1));
	vector_set_speed_by_direction(object, heading);
}

/* Unused: tests whether the boss stands still (both speeds zero). */
void unused_stage_boss_is_still(struct object *object)
{
	uint16_t x_speed = 0, y_speed = 0;

	x_speed = object->x_speed;
	if (x_speed == 0u)
	{
		y_speed = object->y_speed;
		if (y_speed == 0u)
			return;
	}
}

/* Shows the boss's health gauge B, a piece standing for the table's health by the players in play */
void stage_boss_set_gauge(struct object *object, uint16_t piece_health_by_players, uint16_t gauge_number)
{
	gauge_number |= (uint32_t)GAUGE_HEALTH(piece_health_by_players + (int8_t)ram.player_count) << 8;
	boss_shade_by_vitality(object, gauge_number);
}
