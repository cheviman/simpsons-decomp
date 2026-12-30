/**
 *    Name:        bosses/stage_bosses.c
 *    Description: what the bosses of stages 3, 4 and 5 share: states, hit checks, the floor, targets
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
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
	uint8_t playing_bits = 0, bits_from_marge = 0, bits_from_homer = 0, bits_from_bart = 0;

	bits_from_marge = ram.players_playing;
	if ((bits_from_marge & 1u) == 0u || (OBJECT_NUMBER(0)->state & 0x80u) == 0u)
	{
		bits_from_homer = bits_from_marge >> 1;
		if ((bits_from_homer & 1u) == 0u || (OBJECT_NUMBER(2)->state & 0x80u) == 0u)
		{
			bits_from_bart = bits_from_homer >> 1;
			playing_bits = bits_from_bart >> 1;
			if (((bits_from_bart & 1u) == 0u || (OBJECT_NUMBER(4)->state & 0x80u) == 0u) && ((playing_bits & 1u) == 0u || (OBJECT_NUMBER(6)->state & 0x80u) == 0u))
				return 0u;
		}
	}
	return 1u;
}

/* Stops the boss and gives it an animation, a state and that state's wait */
void stage_boss_set_state(struct object *object, uint16_t state_wait, uint8_t animation_number)
{
	object->animation = animation_number;
	object->x_speed = 0;
	object->y_speed = 0;
	object->target_dy = state_wait;
}

/* Marks the boss as in the air (bit 3 of its flags) */
void stage_boss_set_airborne(struct object *object)
{
	object->flags |= OBJECT_IN_AIR;
}

/* Clears the in-the-air mark of the boss's flags as it lands */
void stage_boss_clear_airborne(struct object *object)
{
	object->flags &= ~OBJECT_IN_AIR;
}

/* Throws the boss up and away from its attacker or the screen's edge, and marks it in the air */
void stage_boss_knock_away(struct object *object, int16_t z_speed, int16_t knock_speed)
{
	uint8_t floor_cell = 0;
	uint32_t no_floor = 0;
	int16_t x_place = 0;

	object->z_speed = z_speed;
	vector_floor_ahead_x(object, &floor_cell, &no_floor);
	if (floor_cell == 0u)
		x_place = object->x;
	else
	{
		x_place = object->x;
		if (x_place > 0xE0)
		{
			if (x_place > 0xE0)
			{
				object->x_speed = -knock_speed;
				stage_boss_set_airborne(object);
				return;
			}
			x_place = object->x;
			if (x_place < 0x78)
			{
				if (knock_speed >= 0)
				{
					object->x_speed = knock_speed;
					stage_boss_set_airborne(object);
					return;
				}
				if (knock_speed < 0)
				{
					object->x_speed = -knock_speed;
					stage_boss_set_airborne(object);
					return;
				}
			}
			if (x_place <= 0x138)
			{
				if ((OBJECT(object->hit_by)->attributes & OBJECT_FACES_LEFT) == 0u)
				{
					object->x_speed = knock_speed;
					stage_boss_set_airborne(object);
					return;
				}
				object->x_speed = -knock_speed;
				stage_boss_set_airborne(object);
				return;
			}
			if (knock_speed >= 0)
			{
				object->x_speed = -knock_speed;
				stage_boss_set_airborne(object);
				return;
			}
			if (knock_speed < 0)
			{
				object->x_speed = knock_speed;
				stage_boss_set_airborne(object);
				return;
			}
			if ((OBJECT(object->hit_by)->attributes & OBJECT_FACES_LEFT) != 0u)
				knock_speed = -knock_speed;
			object->x_speed = knock_speed;
			stage_boss_set_airborne(object);
			return;
		}
	}
	if (x_place < 0x78)
	{
		if (knock_speed >= 0)
		{
			object->x_speed = knock_speed;
			stage_boss_set_airborne(object);
			return;
		}
		if (knock_speed < 0)
		{
			object->x_speed = -knock_speed;
			stage_boss_set_airborne(object);
			return;
		}
	}
	if (x_place <= 0x138)
	{
		if ((OBJECT(object->hit_by)->attributes & OBJECT_FACES_LEFT) == 0u)
		{
			object->x_speed = knock_speed;
			stage_boss_set_airborne(object);
			return;
		}
		object->x_speed = -knock_speed;
		stage_boss_set_airborne(object);
		return;
	}
	if (knock_speed >= 0)
	{
		object->x_speed = -knock_speed;
		stage_boss_set_airborne(object);
		return;
	}
	if (knock_speed < 0)
	{
		object->x_speed = knock_speed;
		stage_boss_set_airborne(object);
		return;
	}
	if ((OBJECT(object->hit_by)->attributes & OBJECT_FACES_LEFT) != 0u)
		knock_speed = -knock_speed;
	object->x_speed = knock_speed;
	stage_boss_set_airborne(object);
}

/* Unused: meant to mark the obstacle that beat the boss, though its two tests of the hit can never both
   pass. */
void unused_stage_boss_mark_obstacle_hitter(struct object *object)
{
	int8_t hit = 0;
	struct object *hitter = NULL;

	hit = object->hit;
	if (hit < 0x10)
		return;
	if (hit == -1)
	{
		hitter = OBJECT(object->hit_by);
		if (hitter->kind == KIND_OBSTACLES)
		{
			hitter->enemy_class = ENEMY_CLASS_GOON;
			return;
		}
	}
}

/* Gives the offset 24 pixels in front of the other object, by the way it faces. */
uint8_t stage_boss_offset_ahead_of(struct object *other)
{
	uint8_t offset = 0;

	offset = 0x18u;
	if ((other->attributes & OBJECT_FACES_LEFT) != 0u)
		offset = -offset;
	return offset;
}

/* Stops the boss at the screen's sides and keeps it on the floor */
uint32_t stage_boss_move_on_screen(struct object *object)
{
	int16_t next_x = 0;

	next_x = (((object->x << 8) | object->x_fraction) + object->x_speed) >> 8;
	if (next_x >= 0x70)
	{
		if (next_x <= 0x140 || object->x_speed < 0)
			return stage_boss_follow_floor(object);
		return stage_boss_stop_on_floor(object);
	}
	if (object->x_speed >= 0)
		return stage_boss_follow_floor(object);
	return stage_boss_stop_on_floor(object);
}

/* Stops the boss where there is no floor, takes the floor's priority and height, and falls to it */
uint32_t stage_boss_follow_floor(struct object *object)
{
	uint32_t no_floor = 0;
	uint8_t floor_value = 0;
	int16_t floor_height = 0;

	vector_floor_ahead(object, &floor_value, &no_floor);
	if ((floor_value & 0x80u) == 0u)
	{
		ram.priority_bits = floor_value & OBJECT_PRIORITY;
		object->attributes = (object->attributes & ~OBJECT_PRIORITY) | ram.priority_bits;
		floor_height = (floor_value & 0xFu) << 3;
		if (object->z < floor_height)
		{
			object->y_speed = 0;
			return stage_boss_stop_on_floor(object);
		}
		object->floor_z = floor_height;
		return stage_boss_settle(object, floor_height);
	}
	vector_floor_ahead_x(object, &floor_value, &no_floor);
	if ((floor_value & 0x80u) == 0u)
	{
		object->y_speed = 0;
		ram.priority_bits = floor_value & OBJECT_PRIORITY;
		object->attributes = (object->attributes & ~OBJECT_PRIORITY) | ram.priority_bits;
		floor_height = (floor_value & 0xFu) << 3;
		if (object->z < floor_height)
		{
			object->y_speed = 0;
			return stage_boss_stop_on_floor(object);
		}
		object->floor_z = floor_height;
		return stage_boss_settle(object, floor_height);
	}
	object->x_speed = 0;
	vector_floor_ahead_y(object, &floor_value, &no_floor);
	if ((floor_value & 0x80u) == 0u)
	{
		ram.priority_bits = floor_value & OBJECT_PRIORITY;
		object->attributes = (object->attributes & ~OBJECT_PRIORITY) | ram.priority_bits;
		floor_height = (floor_value & 0xFu) << 3;
		if (object->z < floor_height)
		{
			object->y_speed = 0;
			return stage_boss_stop_on_floor(object);
		}
		object->floor_z = floor_height;
		return stage_boss_settle(object, floor_height);
	}
	if ((floor_value & 0x80u) != 0u)
	{
		object->y_speed = 0;
		return stage_boss_stop_on_floor(object);
	}
	object->y_speed = 0;
	ram.priority_bits = floor_value & OBJECT_PRIORITY;
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | ram.priority_bits;
	floor_height = (floor_value & 0xFu) << 3;
	if (object->z < floor_height)
	{
		object->y_speed = 0;
		return stage_boss_stop_on_floor(object);
	}
	object->floor_z = floor_height;
	return stage_boss_settle(object, floor_height);
}

/* Stops the boss's x speed and settles it on its floor height */
uint32_t stage_boss_stop_on_floor(struct object *object)
{
	object->x_speed = 0;
	return stage_boss_settle(object, object->floor_z);
}

/* Pulls the boss down to its floor; on landing stops it and clears its in-the-air mark */
uint32_t stage_boss_settle(struct object *object, int16_t z)
{
	int16_t z_speed = 0;

	if (z < object->z)
	{
		object->z_speed -= 0x60u;
		return 0u;
	}
	object->z = z;
	z_speed = object->z_speed;
	if (z_speed != 0u)
	{
		object->z_speed = 0;
		stage_boss_clear_airborne(object);
	}
	return 1u;
}

/* Sets the object active and shown. */
void stage_boss_activate(struct object *object)
{
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
}

/* Returns a player's object, taking a random slot and going on from it to the first one in use. */
struct object *stage_boss_pick_random_player(void)
{
	uint32_t slot_empty = 0;
	struct object *player = NULL;

	player = OBJECT_NUMBER((ram.random_number & 3u) * 2u);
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

	player = AFTER(player, 2);
	if (player == OBJECT_NUMBER(8))
		player = OBJECT_NUMBER(0);
	*p_player = player;
	*p_slot_empty = player->flags == OBJECT_FREE;
}

/* Turns ram.turning_direction by turn_step toward the other object. */
void stage_boss_turn_toward(struct object *object, struct object *other)
{
	uint8_t turn = 0, side_direction = 0;

	side_direction = vector_direction_to_offset(object, other, 5u);
	turn = 5u;
	if ((int8_t)(side_direction - ram.turning_direction) < 0)
		turn = -turn;
	ram.turning_direction += turn;
}

/* Notes which player's attack beat the boss, for the score, and returns the object that hit it. */
struct object *stage_boss_note_beater(struct object *object)
{
	struct object *object_2 = NULL;

	object_2 = OBJECT(object->hit_by);
	object->points = object_2->shadow_player & ~SHADOW;
	return object_2;
}

/* Asks the score routine to award the beater one score step */
void stage_boss_award_score(struct object *object)
{
	object->points |= POINTS_DUE | 1u;
}

/* Looks for the first player in play within reach_x and reach_y of the boss; says whether there is one. */
void stage_boss_find_near_player(struct object *object, uint8_t *p_playing_bits, uint32_t *p_player_near)
{
	uint32_t player_near = 0;
	struct object *player = NULL;

	player = OBJECT_NUMBER(0);
	*p_playing_bits = ram.players_playing;
	stage_boss_player_is_near(object, player, *p_playing_bits, p_playing_bits, &player_near);
	if (player_near == 0u)
	{
		player = OBJECT_NUMBER(2);
		stage_boss_player_is_near(object, player, *p_playing_bits, p_playing_bits, &player_near);
		if (player_near == 0u)
		{
			player = OBJECT_NUMBER(4);
			stage_boss_player_is_near(object, player, *p_playing_bits, p_playing_bits, &player_near);
			if (player_near == 0u)
			{
				player = OBJECT_NUMBER(6);
				stage_boss_player_is_near(object, player, *p_playing_bits, p_playing_bits, &player_near);
			}
		}
	}
	*p_player_near = player_near;
}

/* Says whether the given player is in play and within reach_x and reach_y. */
void stage_boss_player_is_near(struct object *object, struct object *object_2, uint8_t playing_bits, uint8_t *p_playing_bits, uint32_t *p_player_near)
{
	uint32_t player_near = 0;
	int16_t distance = 0, x_distance = 0;

	if ((playing_bits & 1u) == 0u)
		player_near = 0u;
	else
	{
		distance = object->x - object_2->x;
		x_distance = distance < 0 ? -distance : distance;
		if (ram.reach_x <= x_distance)
			player_near = 0u;
		else
		{
			distance = object->y - object_2->y;
			distance = distance < 0 ? -distance : distance;
			player_near = ram.reach_y > distance;
		}
	}
	*p_playing_bits = playing_bits >> 1;
	*p_player_near = player_near;
}

/* True when a player's object is in the air (its height not 0) */
void stage_boss_any_player_off_floor(uint32_t *p_player_off_floor)
{
	uint32_t player_off_floor = 0;
	struct object *player = NULL;

	player = OBJECT_NUMBER(0);
	stage_boss_player_off_floor(player, &player_off_floor);
	if (player_off_floor == 0u)
	{
		player = OBJECT_NUMBER(2);
		stage_boss_player_off_floor(player, &player_off_floor);
		if (player_off_floor == 0u)
		{
			player = OBJECT_NUMBER(4);
			stage_boss_player_off_floor(player, &player_off_floor);
			if (player_off_floor == 0u)
			{
				player = OBJECT_NUMBER(6);
				stage_boss_player_off_floor(player, &player_off_floor);
			}
		}
	}
	*p_player_off_floor = player_off_floor;
}

/* Says whether the given player is in use and off the floor. */
void stage_boss_player_off_floor(struct object *object, uint32_t *p_player_off_floor)
{
	uint32_t player_off_floor = 0;

	if (object->flags == OBJECT_FREE)
		player_off_floor = 0u;
	else
	{
		object = OBJECT(object->z);
		if (ADDRESS(object) == 0u)
			player_off_floor = 0u;
		else
			player_off_floor = 1u;
	}
	*p_player_off_floor = player_off_floor;
}

/* Makes the boss unhurtable (bit 2 of its flags) */
void stage_boss_shield(struct object *object)
{
	object->flags |= OBJECT_INVULNERABLE;
}

/* Makes the boss hurtable again */
void stage_boss_unshield(struct object *object)
{
	object->flags &= ~OBJECT_INVULNERABLE;
}

/* Whether the boss was hit this frame: 0 no, 1 hurt, FF beaten (its health at or below its limit for the
   players) */
void stage_boss_check_hit(struct object *object, const uint8_t *health_limits, struct object **p_striker, uint32_t *p_not_hit, uint32_t *p_beaten)
{
	struct object *striker = *p_striker;
	uint32_t not_hit = 0, beaten = 0;
	uint8_t health = 0, players = 0;
	int8_t hit = 0;

	if ((object->flags & OBJECT_WAS_HIT) == 0u)
	{
		beaten = 0u;
		not_hit = 1u;
	}
	else
	{
		hit = object->hit;
		if (hit < 0x11)
		{
			beaten = 0u;
			not_hit = 1u;
		}
		else
		{
			object->damage = 0u;
			object->attack = HIT_NONE;
			striker = OBJECT(object->hit_by);
			if (ADDRESS(striker) >= ADDRESS(OBJECT_NUMBER(0)) && ADDRESS(striker) < ADDRESS(OBJECT_NUMBER(8)))
			{
				striker->player.blow_landed = hit;
				striker->player.object_hit = ADDRESS(object);
			}
			object->flags = OBJECT_SHOWN;
			health = object->vitality;
			players = ram.player_count;
			if (health <= health_limits[players])
				health = object->vitality;
			if (health <= health_limits[players])
			{
				object->vitality = 0u;
				striker = stage_boss_note_beater(object);
				vector_queue_sound(SOUND_BOSS_HIT);
				beaten = 1u;
				not_hit = 0u;
			}
			else
			{
				vector_queue_sound(SOUND_BOSS_HIT);
				beaten = 0u;
				not_hit = 0u;
			}
		}
	}
	*p_striker = striker;
	*p_not_hit = not_hit;
	*p_beaten = beaten;
}

/* Blinks the beaten boss for its wait, then removes it and awards its score (carry set when gone) */
uint32_t stage_boss_blink_out(struct object *object)
{
	object->flags = (object->flags ^ OBJECT_SHOWN) | OBJECT_INVULNERABLE;
	if (--object->stage_boss.wait != 0u)
		return 0u;
	object->flags = OBJECT_FREE;
	stage_boss_award_score(object);
	return 1u;
}

/* Gives the boss its attack's damage on the animation's attack frames, and says whether the animation
   ended */
uint32_t stage_boss_attack_frame(struct object *object, uint8_t damage, uint8_t attack)
{
	if ((object->animation_flags & ANIMATION_MARK) != 0u)
		stage_boss_unshield(object);
	else
	{
		damage = 0u;
		attack = HIT_NONE;
	}
	object->damage = damage;
	object->attack = attack;
	return object->animation_flags & ANIMATION_ENDED;
}

/* Copies a hit box record into the boss's hit box. */
void stage_boss_set_hit_box(struct object *object, const struct boss_box *box)
{
	object->box_width = box->width;
	object->box_depth = box->depth;
	object->box_height = box->height;
	object->box_dx = box->dx;
	object->box_dz = box->height;
}

/* Unused: faces the way it moves in x, restarting its animation when it turns. */
void unused_stage_boss_face_motion(struct object *object)
{
	uint8_t facing = 0;

	facing = 0u;
	if (object->x_speed < 0)
		facing = 0x40u;
	if (((facing ^ object->attributes) & 0x40u) != 0u)
	{
		object->attributes ^= OBJECT_FACES_LEFT;
		object->animation |= ANIMATION_RESTART;
	}
}

/* Turns the boss toward the nearest player. */
void stage_boss_face_nearest_player(struct object *object)
{
	struct object *target_player = NULL;

	target_player = vector_choose_nearest_player(object);
	object->attributes &= ~OBJECT_FACES_LEFT;
	if ((int16_t)target_player->x < (int16_t)object->x)
		object->attributes |= OBJECT_FACES_LEFT;
}

/* Sets the boss's speeds toward direction, at the speed the table gives for the rank. */
void stage_boss_walk_by_rank(struct object *object, const uint8_t *speeds_by_rank, uint8_t direction)
{
	vector_set_speed_by_direction(object, direction, speeds_by_rank[ram.rank >> 1]);
}

/* Unused: tests whether the boss stands still (both speeds zero). */
void unused_stage_boss_is_still(struct object *object)
{
	if (object->x_speed != 0u || object->y_speed != 0u)
		return;
}

/* Shows the boss's health gauge B, a piece standing for the table's health by the players in play */
void stage_boss_set_gauge(struct object *object, const uint8_t *piece_health_by_players, uint8_t gauge_number)
{
	boss_shade_by_vitality(object, piece_health_by_players[ram.player_count], gauge_number);
}
