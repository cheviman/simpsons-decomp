/**
 *    Name:        players/effects.c
 *    Description: a player's blinking, hit sparks, balloons and voices: the second sprite at +60 and the sounds by character
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Makes the player safe and blinking for 120 frames after it joins, with its mark (its own kind,
   animation 87) above it. */
void player_start_blinking(struct object *player)
{
	uint8_t attributes = 0, kind = 0;

	attributes = player->attributes;
	player->attributes = attributes & 0x4Fu;
	player->player.blink_frames = 0x78u;
	AFTER(player, 1)->player.player_state = 0xCu;
	AFTER(player, 1)->flags = 0x80u;
	kind = player->kind;
	AFTER(player, 1)->kind = kind;
	AFTER(player, 1)->animation = 0x87u;
	AFTER(player, 1)->attributes = 0u;
	player->flags = 0xC4u;
}

/* Compares the player's height after its height speed with its floor (above, at or below). */
void player_next_height_against_floor(struct object *player, uint32_t *p_at_floor, uint32_t *p_below_floor, uint32_t *p_compare_overflow)
{
	uint32_t at_floor = *p_at_floor;
	uint32_t below_floor = *p_below_floor;
	uint32_t compare_overflow = *p_compare_overflow;
	uint32_t carry = 0;
	uint8_t z_speed = 0, z = 0;
	uint16_t z_and_fraction = 0, z_speed_2 = 0, z_low_and_fraction = 0, floor_z = 0, next_z = 0, next_height_above_floor = 0;

	z_speed = (uint8_t)(player->z_speed >> 8u);
	ram.z_speed_sign = (uint16_t)(int8_t)z_speed >> 8;
	z_and_fraction = (((uint32_t)(player->z & 0xFFu) << 8u) | player->z_fraction);
	z_speed_2 = player->z_speed;
	z_low_and_fraction = z_and_fraction;
	carry = (uint16_t)(z_low_and_fraction + z_speed_2) < z_low_and_fraction;
	z = (uint8_t)(player->z >> 8u);
	floor_z = player->floor_z;
	next_z = ((uint32_t)(uint8_t)(z + ram.z_speed_sign + carry) << 8) | ((uint16_t)(z_low_and_fraction + z_speed_2) >> 8);
	next_height_above_floor = next_z - floor_z;
	below_floor = next_height_above_floor >> 15;
	at_floor = next_height_above_floor == 0u;
	compare_overflow = (uint32_t)(int16_t)next_z - (int16_t)floor_z != (uint32_t)(int16_t)(next_z - floor_z);
	*p_at_floor = at_floor;
	*p_below_floor = below_floor;
	*p_compare_overflow = compare_overflow;
}

/* Shows or hides the player every other call, safe meanwhile. */
void player_blink(struct object *player)
{
	player->flags = (player->flags | 4u) ^ 0x80u;
}

/* Faces the heavy object it works at (turned left when right of it) with animation B plus 1: the
   in-between case the code meant, animation B itself, never comes (LEAX for LEAY). */
uint16_t player_face_heavy_object(struct object *player, uint8_t first_animation)
{
	uint8_t animation = 0;
	uint16_t left_of_held = 0;
	struct object *held = NULL;
	uint8_t attributes = 0;
	uint16_t held_x = 0, player_x = 0, rechecked_player_x = 0;
	struct object *held_2 = NULL;

	animation = (uint8_t)first_animation;
	held_2 = OBJECT(player->player.held);
	held = held_2;
	held_x = held->x;
	left_of_held = held_x - 0x18u;
	player_x = player->x;
	if ((int16_t)player_x <= (int16_t)left_of_held)
		animation++;
	else
	{
		rechecked_player_x = player->x;
		if ((int16_t)left_of_held <= (int16_t)rechecked_player_x)
		{
			attributes = player->attributes;
			player->attributes = attributes | 0x40u;
			animation++;
			player->animation = animation;
			return left_of_held;
		}
	}
	player->animation = animation;
	return left_of_held;
}

/* The player's hurt voice and a spark where it was hit. */
void player_hurt_voice(struct object *player)
{
	uint16_t command = 0, ignored16_2 = 0;
	struct object *ignored16 = OBJECT(0u);

	command = 0x3F24u;
	player_play_voice(player, command);
	player_show_hurt_spark(player, &ignored16, &ignored16_2);
}

/* Flashes the player's palette (palette effect 22 plus its character). */
uint16_t player_flash_palette(uint16_t state_handlers, struct object *player)
{
	uint16_t palette = 0;
	uint16_t saved_y = 0;
	uint8_t kind = 0;

	saved_y = state_handlers;
	ram.palette_request_kind = 2u;
	kind = player->kind;
	palette = (uint8_t)(0x22u + kind);
	vector_palette_request(ADDRESS(player), palette);
	state_handlers = saved_y;
	return state_handlers;
}

/* Marks the player in the air. */
void player_set_in_air(struct object *player)
{
	player->flags |= 8u;
}

/* Marks the player on the floor. */
void player_set_on_floor(struct object *player)
{
	player->flags &= ~8u;
}

/* No hit, and the player's box back to its body's (0E by 06). */
uint16_t player_reset_box(struct object *player)
{
	uint16_t box_size = 0;

	player->damage = 0u;
	player->attack = 0u;
	player->box_dx = 0;
	box_size = 0xE06u;
	player->box_width = 0xEu;
	player->box_depth = 6u;
	return box_size;
}

/* A spark (kind 0E, animation BF) on the player's side toward its hitter. */
void player_show_hurt_spark(struct object *player, struct object **p_object, uint16_t *p_effect)
{
	struct object *object = *p_object;
	uint32_t effect_busy = 0;
	uint16_t effect = 0, effect_state = 0, spark_x = 0;
	uint8_t player_state = 0, box_dz = 0;
	uint16_t player_x = 0, hitter_x = 0, player_y = 0, z = 0;
	struct object *hit_by = NULL;

	effect_state = 0x600u;
	effect = 0xEBFu;
	effect_busy = player_start_effect(effect, player, effect_state);
	if (effect_busy == 0u)
	{
		player_state = AFTER(player, 1)->player.player_state;
		if ((int8_t)((uint16_t)((uint32_t)player_state << 8) >> 8) <= 6)
		{
			hit_by = OBJECT(player->hit_by);
			object = hit_by;
			player_x = player->x;
			spark_x = player_x;
			hitter_x = object->x;
			if ((int16_t)hitter_x <= (int16_t)spark_x)
				spark_x -= 0x10u;
			else
				spark_x += 0x10u;
			AFTER(player, 1)->x = spark_x;
			box_dz = player->box_dz;
			player_y = player->y;
			AFTER(player, 1)->y = (int8_t)box_dz + player_y - 0x40u;
			z = player->z;
			AFTER(player, 1)->z = z + 0x40u;
		}
	}
	*p_object = object;
	*p_effect = effect;
}

/* A spark where the player's blow landed: at the x of the object it hit, at its height plus the byte Y
   points at. */
uint16_t player_show_hit_spark(uint16_t spark_height, struct object *player)
{
	uint32_t effect_busy = 0;
	uint16_t effect_state = 0, kind = 0;
	struct object *hit_object = NULL;
	uint16_t saved_spark_height = 0;
	uint16_t player_y = 0, z = 0, hit_x = 0;
	struct object *object_hit = NULL;

	player->player.blow_landed = 0u;
	saved_spark_height = spark_height;
	effect_state = 0x600u;
	kind = 0xEBFu;
	effect_busy = player_start_effect(kind, player, effect_state);
	spark_height = saved_spark_height;
	if (effect_busy)
		return spark_height;
	player_y = player->y;
	AFTER(player, 1)->y = player_y - 0x20u;
	z = player->z;
	AFTER(player, 1)->z = HIT_SPARK_HEIGHT(spark_height) + z + 0x20u;
	object_hit = OBJECT(player->player.object_hit);
	hit_object = object_hit;
	hit_x = hit_object->x;
	AFTER(player, 1)->x = hit_x;
	return ADDRESS(hit_object);
}

/* Shows speech balloon A above the player. */
void player_show_balloon(uint16_t kind, struct object *player, uint16_t balloon_value)
{
	uint16_t effect_state = 0;

	AFTER(player, 1)->player.held = (AFTER(player, 1)->player.held & 0xFF00u) | (balloon_value >> 8 & 0xFFu);
	effect_state = (balloon_value & 0xFFu) | 0x200u;
	player_start_effect(kind, player, effect_state);
}

/* Starts the player's second sprite as effect A (its state in bank 1F) with kind and animation Y, unless
   an effect of a higher number runs (carry). */
uint32_t player_start_effect(uint16_t kind, struct object *player, uint16_t effect_state)
{
	uint32_t effect_busy = 0;
	uint8_t player_state = 0;
	uint8_t player_state_2 = 0;

	player_state = (uint8_t)(effect_state >> 8);
	player_state_2 = AFTER(player, 1)->player.player_state;
	if ((int8_t)player_state < (int8_t)player_state_2)
	{
		effect_busy = 1u;
		return effect_busy;
	}
	AFTER(player, 1)->player.player_state = player_state;
	AFTER(player, 1)->kind = (uint8_t)(kind >> 8u);
	AFTER(player, 1)->animation = (uint8_t)kind;
	AFTER(player, 1)->flags = 0x80u;
	AFTER(player, 1)->animation_flags = 0u;
	AFTER(player, 1)->x_speed = 0;
	AFTER(player, 1)->y_speed = 0;
	effect_busy = 0u;
	AFTER(player, 1)->z_speed = 0;
	return effect_busy;
}

/* Plays the sound in D for the player's character (its number added to B). */
void player_play_voice(struct object *player, uint16_t command)
{
	uint8_t kind = 0;

	kind = player->kind;
	command = (command & ~0xFFu) | (uint8_t)(command + kind);
	vector_queue_sound(command);
}

/* Unused: queues a sound command plus the player's character. */
void unused_player_play_character_sound(struct object *object, uint16_t command)
{
	uint8_t kind = 0;

	kind = object->kind;
	command = (command & 0xFFu) | ((uint32_t)(uint8_t)((command >> 8) + kind) << 8);
	vector_queue_sound(command);
}
