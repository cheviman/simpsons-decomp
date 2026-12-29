/**
 *    Name:        players/second_sprite.c
 *    Description: each player's second sprite (balloons, thrown things)
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Runs each player's second sprite; in the last story moves the players in state 2C on */
struct object *players_update_second_sprites(void)
{
	uint16_t push_speed = 0;
	struct object *held_object = NULL, *object = NULL, *player = NULL;
	uint8_t heavy_workers = 0, player_state = 0, players_before = 0;
	struct object *held = NULL;

	object = OBJECT_NUMBER(0);
	player_second_sprite_run(object);
	object = OBJECT_NUMBER(2);
	player_second_sprite_run(object);
	object = OBJECT_NUMBER(4);
	player_second_sprite_run(object);
	player = OBJECT_NUMBER(6);
	player_second_sprite_run(player);
	heavy_workers = io_read8(heavy_object_workers);
	if ((int8_t)heavy_workers >= 2)
	{
		ram.second_sprites_left = 4u;
		player = OBJECT_NUMBER(0);
		do
		{
			player_state = player->player.player_state;
			if (player_state == 0x2Cu)
			{
				player->player.player_state = 0x2Du;
				player->player.state_timer = 0xFu;
				held = OBJECT(player->player.held);
				held_object = held;
				held_object->state = 3u;
				held_object->z = 0x20u;
				player->animation = 0xCBu;
				player->flags = 0x80u;
				player->player.heavy_object_presses = 0u;
			}
			player = AFTER(player, 2);
			players_before = ram.second_sprites_left;
			ram.second_sprites_left = players_before - 1u;
		} while (players_before != 1u);
	}
	if ((uint16_t)ram.players_push_y == 0u)
		return player;
	if (ram.players_push_y >= 0)
		push_speed = 0x200u;
	else
		push_speed = 0xFE00u;
	ram.players_push_y = push_speed;
	return player;
}

/* Runs the second sprite of the player in U by its state */
void player_second_sprite_run(struct object *object)
{
	uint8_t flags = 0, parameter = 0;

	flags = AFTER(object, 1)->flags;
	if (flags == 0u)
	{
		player_update_class(object);
		return;
	}
	parameter = AFTER(object, 1)->parameter;
	switch ((int8_t)(uint8_t)((uint32_t)parameter << 1))
	{
	case 0:
	case 22:
		player_update_class(object);
		return;
	case 2:
		player_second_sprite_balloon(object);
		return;
	case 4:
		player_second_sprite_start_balloon(object);
		return;
	case 6:
		player_second_sprite_blink(object);
		return;
	case 8:
		player_second_sprite_prompt(object);
		return;
	case 10:
		player_second_sprite_start_prompt(object);
		return;
	case 12:
		player_second_sprite_wait_animation(object);
		return;
	case 14:
		player_second_sprite_fly(object);
		return;
	case 16:
		player_second_sprite_throw_fast(object);
		return;
	case 18:
		player_second_sprite_fall(object);
		return;
	case 20:
		player_second_sprite_throw_slow(object);
		return;
	case 24:
		player_second_sprite_overhead(object);
		return;
	case 26:
		player_second_sprite_off(object);
		return;
	}
}

/* Puts the second sprite over the player's head */
void player_second_sprite_follow(struct object *object)
{
	uint16_t player_x = 0, player_y = 0, z = 0;

	player_x = object->x;
	AFTER(object, 1)->x = player_x;
	player_y = object->y;
	AFTER(object, 1)->y = player_y - 0x40u;
	z = object->z;
	AFTER(object, 1)->z = z + 0x80u;
}

/* Gives the second sprite the player's speeds */
void player_second_sprite_match_speeds(struct object *object)
{
	uint16_t x_speed = 0, y_speed = 0, z_speed = 0;

	x_speed = object->x_speed;
	AFTER(object, 1)->x_speed = x_speed;
	y_speed = object->y_speed;
	AFTER(object, 1)->y_speed = y_speed;
	z_speed = object->z_speed;
	AFTER(object, 1)->z_speed = z_speed;
}

/* Holds the second sprite above the player at its character's height */
void player_second_sprite_overhead(struct object *object)
{
	uint8_t kind = 0;
	uint16_t player_x = 0, player_y = 0, z = 0;

	player_x = object->x;
	AFTER(object, 1)->x = player_x;
	player_y = object->y;
	AFTER(object, 1)->y = player_y - 0x7Fu;
	z = object->z;
	kind = object->kind;
	AFTER(object, 1)->z = z + (int8_t)player_overhead_heights[(int8_t)kind] + 0x7Fu;
	player_second_sprite_match_speeds(object);
	player_update_class(object);
}

/* Throws the second sprite fast (x speed 0A00) */
void player_second_sprite_throw_fast(struct object *object)
{
	uint16_t damage = 0, x_speed = 0;

	AFTER(object, 1)->flags = 0xC0u;
	damage = 0x411u;
	x_speed = 0xA00u;
	player_second_sprite_throw(x_speed, object, damage);
}

/* Throws the second sprite slowly (x speed 0300) */
void player_second_sprite_throw_slow(struct object *object)
{
	uint16_t damage = 0, x_speed = 0;

	AFTER(object, 1)->flags = 0xC8u;
	damage = 0x811u;
	x_speed = 0x300u;
	player_second_sprite_throw(x_speed, object, damage);
}

/* Starts the thrown thing from the player's side at its character's height */
void player_second_sprite_throw(uint16_t x_speed, struct object *object, uint16_t damage)
{
	uint8_t dx = 0;
	uint8_t facing_left_bit = 0, x_speed_low = 0, x_speed_high = 0;
	uint8_t attributes = 0, facing_left = 0, attributes_2 = 0, kind = 0, parameter = 0;
	uint16_t dx_word = 0, player_x = 0, thrown_x = 0, player_y = 0, z = 0;

	AFTER(object, 1)->damage = (uint8_t)(damage >> 8u);
	AFTER(object, 1)->attack = (uint8_t)damage;
	dx = 4u;
	attributes = object->attributes;
	facing_left = attributes & 0x40u;
	facing_left_bit = facing_left;
	if (facing_left != 0u)
	{
		x_speed_high = x_speed >> 8;
		x_speed_low = (uint8_t)x_speed;
		x_speed_high = 0u - x_speed_high;
		x_speed = ((uint32_t)x_speed_high << 8) | x_speed_low;
		dx = 0u - dx;
	}
	attributes_2 = AFTER(object, 1)->attributes;
	AFTER(object, 1)->attributes = (attributes_2 & 0xBFu) | facing_left_bit;
	AFTER(object, 1)->x_speed = x_speed;
	AFTER(object, 1)->y_speed = 0;
	AFTER(object, 1)->z_speed = 0;
	dx_word = (int8_t)dx;
	player_x = object->x;
	thrown_x = dx_word + player_x;
	AFTER(object, 1)->x = thrown_x;
	player_y = object->y;
	AFTER(object, 1)->y = player_y;
	kind = object->kind;
	z = object->z;
	AFTER(object, 1)->z = z + (int8_t)player_throw_heights[(int8_t)kind];
	AFTER(object, 1)->box_width = 4u;
	AFTER(object, 1)->box_depth = 4u;
	AFTER(object, 1)->box_height = 4u;
	parameter = AFTER(object, 1)->parameter;
	AFTER(object, 1)->parameter = parameter - 1u;
	player_second_sprite_fly(object);
}

/* The thrown thing flies until it hits something */
void player_second_sprite_fly(struct object *object)
{
	uint8_t flags = 0;

	flags = AFTER(object, 1)->flags;
	if ((flags & 0x20u) == 0u)
	{
		player_second_sprite_fall(object);
		return;
	}
	player_second_sprite_land(object);
}

/* The thrown thing lands (kind 0E animation BF) and waits for its animation */
void player_second_sprite_land(struct object *object)
{
	uint16_t sprite_y = 0, z = 0;

	AFTER(object, 1)->parameter = 6u;
	AFTER(object, 1)->kind = 0xEu;
	AFTER(object, 1)->animation = 0xBFu;
	sprite_y = AFTER(object, 1)->y;
	AFTER(object, 1)->y = sprite_y - 0x10u;
	z = AFTER(object, 1)->z;
	AFTER(object, 1)->z = z + 0x10u;
	AFTER(object, 1)->x_speed = 0;
	AFTER(object, 1)->y_speed = 0;
	AFTER(object, 1)->z_speed = 0;
	player_update_class(object);
}

/* The thrown thing falls until it leaves the screen or reaches the floor */
void player_second_sprite_fall(struct object *object)
{
	uint32_t negative = 0;
	uint8_t floor_value = 0;
	uint16_t floor_cell = 0, sprite_x = 0;
	struct object *object_2 = NULL;
	uint16_t second_sprite_x = 0, floor_height = 0, z = 0;

	second_sprite_x = AFTER(object, 1)->x;
	sprite_x = second_sprite_x;
	if ((int16_t)sprite_x <= PAST_LEFT(-4) || (int16_t)sprite_x >= PAST_RIGHT(-4))
	{
		player_second_sprite_off(object);
		return;
	}
	object_2 = AFTER(object, 1);
	vector_floor_ahead_x(object_2, &floor_cell, &negative);
	floor_value = (uint8_t)(floor_cell >> 8);
	if ((int8_t)floor_value < 0)
	{
		player_second_sprite_land(object);
		return;
	}
	floor_height = (uint8_t)((((floor_value & 0xFu) << 1) << 1) << 1);
	z = AFTER(object, 1)->z;
	if ((int16_t)floor_height <= (int16_t)z)
	{
		player_update_class(object);
		return;
	}
	player_second_sprite_land(object);
}

/* Off when its animation ends */
void player_second_sprite_wait_animation(struct object *object)
{
	uint8_t animation_flags = 0;

	animation_flags = AFTER(object, 1)->animation_flags;
	if ((animation_flags & 1u) == 0u)
	{
		player_update_class(object);
		return;
	}
	player_second_sprite_off(object);
}

/* Starts the two-picture prompt over the player */
void player_second_sprite_start_prompt(struct object *player)
{
	player_second_sprite_follow(player);
	AFTER(player, 1)->x_speed = 0;
	AFTER(player, 1)->y_speed = 0;
	AFTER(player, 1)->z_speed = 0;
	AFTER(player, 1)->player_second_sprite.player_state = 4u;
	AFTER(player, 1)->player_second_sprite.prompt_frames = 1u;
	player_second_sprite_prompt(player);
}

/* Alternates the balloon's first two pictures over the player every 30 frames */
void player_second_sprite_prompt(struct object *player)
{
	uint8_t prompt_animation = 0, prompt_kind = 0;
	uint8_t prompt_time = 0, animation_flags = 0, prompt_time_now = 0;
	uint32_t kind_halfword = 0, kind_halfword_2 = 0;

	AFTER(player, 1)->attributes = 0u;
	prompt_time = AFTER(player, 1)->player_second_sprite.prompt_frames;
	AFTER(player, 1)->player_second_sprite.prompt_frames = prompt_time - 1u;
	if (prompt_time == 1u)
	{
		AFTER(player, 1)->player_second_sprite.prompt_frames = 0x3Cu;
		prompt_animation = 0x80u;
		prompt_kind = 0xB1u;
		kind_halfword = ((uint32_t)prompt_kind << 8) | (prompt_animation & 0xFFu);
		AFTER(player, 1)->kind = (uint8_t)(kind_halfword >> 8u);
		AFTER(player, 1)->animation = (uint8_t)kind_halfword;
		animation_flags = player->animation_flags;
		player->animation_flags = animation_flags & ~2u;
		player_update_class(player);
		return;
	}
	prompt_time_now = AFTER(player, 1)->player_second_sprite.prompt_frames;
	if (prompt_time_now != 0x1Eu)
	{
		player_update_class(player);
		return;
	}
	prompt_animation = 0x81u;
	prompt_kind = 0xB1u;
	kind_halfword_2 = ((uint32_t)prompt_kind << 8) | (prompt_animation & 0xFFu);
	AFTER(player, 1)->kind = (uint8_t)(kind_halfword_2 >> 8u);
	AFTER(player, 1)->animation = (uint8_t)kind_halfword_2;
	animation_flags = player->animation_flags;
	player->animation_flags = animation_flags & ~2u;
	player_update_class(player);
}

/* Follows the player blinking until its time runs out */
void player_second_sprite_blink(struct object *player)
{
	uint8_t blink_time = 0;
	uint8_t blink_time_before = 0, blink_time_now = 0, blink_phase = 0;

	player_second_sprite_follow(player);
	player_second_sprite_match_speeds(player);
	blink_time_before = AFTER(player, 1)->player_second_sprite.blink_frames;
	AFTER(player, 1)->player_second_sprite.blink_frames = blink_time_before - 1u;
	if (blink_time_before == 1u)
	{
		player_second_sprite_off(player);
		return;
	}
	blink_time_now = AFTER(player, 1)->player_second_sprite.blink_frames;
	blink_phase = blink_time_now & 0x3Fu;
	blink_time = blink_phase;
	if (blink_phase == 0u)
	{
		AFTER(player, 1)->flags = 0x80u;
		player_update_class(player);
		return;
	}
	if (blink_time != 0x10u)
	{
		player_update_class(player);
		return;
	}
	AFTER(player, 1)->flags = 4u;
	player_update_class(player);
}

/* Shows a speech balloon over the player (or over the pair's speaker) */
void player_second_sprite_start_balloon(struct object *player)
{
	uint8_t balloon = 0, balloon_animation = 0;
	struct object *partner = NULL;
	uint8_t balloons_off = 0, balloon_number = 0, kind = 0, kind_2 = 0, kind_3 = 0;
	struct object *partner_2 = NULL;
	uint32_t kind_halfword = 0;

	balloons_off = io_read8(player_balloons_off);
	if (balloons_off != 0u)
	{
		player_second_sprite_off(player);
		return;
	}
	balloon_number = (uint8_t)AFTER(player, 1)->player.held;
	balloon = balloon_number;
	balloon_animation = player_balloon_animations[(int8_t)balloon];
	if (balloon != 3u)
	{
		kind = player->kind;
		balloon_animation += kind;
	}
	else
	{
		partner_2 = OBJECT(player->player.partner);
		partner = partner_2;
		AFTER(partner, 1)->flags = 0u;
		AFTER(partner, 1)->parameter = 0u;
		kind_2 = partner->kind;
		kind_3 = player->kind;
		balloon_animation += pair_balloon_players[(int8_t)((uint8_t)((((uint32_t)kind_2 << 1) << 1) + kind_3))];
	}
	kind_halfword = 0xB100u | balloon_animation;
	AFTER(player, 1)->kind = (uint8_t)(kind_halfword >> 8u);
	AFTER(player, 1)->animation = (uint8_t)kind_halfword;
	AFTER(player, 1)->player.player_state = 1u;
	AFTER(player, 1)->player.heavy_object_presses = 0x50u;
	player_second_sprite_follow(player);
	AFTER(player, 1)->attributes = 0u;
	player_update_class(player);
}

/* Keeps the balloon over its speaker until its time runs out */
void player_second_sprite_balloon(struct object *player)
{
	uint16_t speaker_and_stride = 0;
	struct object *partner = NULL, *team_partner = NULL;
	uint16_t speaker_object = 0;
	uint8_t heavy_object_presses = 0, teamed = 0, team_direction = 0, partner_kind = 0, kind = 0;
	uint16_t speaker_x = 0, speaker_y = 0, z = 0, x_speed = 0, y_speed = 0, z_speed = 0;
	struct object *partner_2 = NULL;

	heavy_object_presses = AFTER(player, 1)->player.heavy_object_presses;
	AFTER(player, 1)->player.heavy_object_presses = heavy_object_presses - 1u;
	if (heavy_object_presses == 1u)
	{
		player_second_sprite_off(player);
		return;
	}
	teamed = player->player.teamed;
	if ((int8_t)teamed >= 0)
	{
		player_second_sprite_follow(player);
		player_second_sprite_match_speeds(player);
		player_update_class(player);
		return;
	}
	team_direction = player->player.team_direction;
	if (team_direction != 0u)
	{
		player_second_sprite_follow(player);
		player_second_sprite_match_speeds(player);
		player_update_class(player);
		return;
	}
	partner_2 = OBJECT(player->player.partner);
	team_partner = partner_2;
	partner_kind = team_partner->kind;
	kind = player->kind;
	speaker_and_stride = ((uint32_t)pair_balloon_players[(int8_t)((uint16_t)((uint32_t)(uint8_t)(((uint16_t)((uint32_t)(uint8_t)((uint32_t)((uint16_t)((uint32_t)(uint8_t)((uint32_t)((uint16_t)((uint32_t)partner_kind << 8) >> 8) << 1) << 8) >> 8) << 1) << 8) >> 8) + kind) << 8) >> 8)] << 8) | 0xC0u;
	speaker_object = (uint32_t)(speaker_and_stride >> 8) * (uint8_t)speaker_and_stride + ADDRESS(OBJECT_NUMBER(0));
	partner = OBJECT(speaker_object);
	speaker_x = partner->x;
	AFTER(player, 1)->x = speaker_x;
	speaker_y = partner->y;
	AFTER(player, 1)->y = speaker_y - 0x40u;
	z = partner->z;
	AFTER(player, 1)->z = z + 0x80u;
	x_speed = partner->x_speed;
	AFTER(player, 1)->x_speed = x_speed;
	y_speed = partner->y_speed;
	AFTER(player, 1)->y_speed = y_speed;
	z_speed = partner->z_speed;
	AFTER(player, 1)->z_speed = z_speed;
	player_update_class(player);
}

/* Turns the second sprite off */
void player_second_sprite_off(struct object *object)
{
	AFTER(object, 1)->flags = 0u;
	AFTER(object, 1)->parameter = 0u;
	player_update_class(object);
}

/* Each frame: the player's class by its state (player_state_classes) into its field 02 */
void player_update_class(struct object *player)
{
	uint8_t shadow_player = 0, vitality = 0, player_state = 0;

	shadow_player = player->shadow_player;
	AFTER(player, 1)->shadow_player = shadow_player & 0x30u;
	vitality = player->vitality;
	player->player.last_life = vitality;
	player_state = player->player.player_state;
	player->state = player_state_classes[(int8_t)player_state];
}
