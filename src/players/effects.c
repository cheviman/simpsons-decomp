/**
 *    Name:        players/effects.c
 *    Description: a player's blinking, hit sparks, balloons and voices: the second sprite at +60 and the sounds by character
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Makes the player safe and blinking for 120 frames after it joins, with its character's mark above it. */
void player_start_blinking(struct object *player)
{
	player->attributes &= ~(OBJECT_OWN_COLOUR | OBJECT_PRIORITY);
	player->player.blink_frames = 0x78u;
	AFTER(player, 1)->player.player_state = 0xCu;
	AFTER(player, 1)->flags = OBJECT_SHOWN;
	AFTER(player, 1)->kind = player->kind;
	AFTER(player, 1)->animation = ANIMATION_RESTART | 7u;
	AFTER(player, 1)->attributes = 0u;
	player->flags = OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_INVULNERABLE;
}

/* Compares the player's height after its height speed with its floor (above, at or below). */
void player_next_height_against_floor(struct object *player, uint32_t *p_at_floor, uint32_t *p_below_floor, uint32_t *p_compare_overflow)
{
	uint16_t next_height_above_floor = 0;
	int16_t floor_z = 0, next_z = 0;
	uint32_t moved_z = 0;

	ram.z_speed_sign = player->z_speed >> 16;
	moved_z = (((uint16_t)player->z << 8) | player->z_fraction) + player->z_speed;
	floor_z = player->floor_z;
	next_z = ((moved_z >> 8) & 0xFF00u) | (uint8_t)(moved_z >> 8);
	next_height_above_floor = next_z - floor_z;
	*p_at_floor = next_height_above_floor == 0u;
	*p_below_floor = next_height_above_floor >> 15;
	*p_compare_overflow = (uint32_t)next_z - floor_z != (uint32_t)(int16_t)(next_z - floor_z);
}

/* Shows or hides the player every other call, safe meanwhile. */
void player_blink(struct object *player)
{
	player->flags = (player->flags | OBJECT_INVULNERABLE) ^ OBJECT_SHOWN;
}

/* Faces the heavy object it works at (turned left when right of it) with animation B plus 1: the
   in-between case the code meant, animation B itself, never comes (LEAX for LEAY). */
int16_t player_face_heavy_object(struct object *player, uint8_t first_animation)
{
	uint8_t animation = 0;
	int16_t left_of_held = 0;
	struct object *held = NULL;

	animation = first_animation;
	held = OBJECT(player->player.held);
	left_of_held = held->x - 0x18u;
	if ((int16_t)player->x <= left_of_held)
		animation++;
	else if (left_of_held <= (int16_t)player->x)
	{
		player->attributes |= OBJECT_FACES_LEFT;
		animation++;
		player->animation = animation;
		return left_of_held;
	}
	player->animation = animation;
	return left_of_held;
}

/* The player's hurt voice and a spark where it was hit. */
void player_hurt_voice(struct object *player)
{
	uint16_t effect_look = 0;
	struct object *hit_by = NULL;

	player_play_voice(player, VOICE_HURT);
	player_show_hurt_spark(player, &hit_by, &effect_look);
}

/* Flashes the player's palette (palette effect 22 plus its character). */
void player_flash_palette(struct object *player)
{
	uint16_t palette = 0;

	ram.palette_request_kind = PALETTE_REQUEST_EFFECT;
	palette = (uint8_t)(0x22u + player->kind);
	vector_palette_request(palette);
}

/* Marks the player in the air. */
void player_set_in_air(struct object *player)
{
	player->flags |= OBJECT_IN_AIR;
}

/* Marks the player on the floor. */
void player_set_on_floor(struct object *player)
{
	player->flags &= ~OBJECT_IN_AIR;
}

/* Gives the player no attack or damage and puts its box back to its body's, 14 wide and 6 deep. */
uint16_t player_reset_box(struct object *player)
{
	player->damage = 0u;
	player->attack = HIT_NONE;
	player->box_dx = 0;
	player->box_width = 0xEu;
	player->box_depth = 6u;
	return 0xE06u;
}

/* Shows a spark on the side of the player that faces its hitter. */
void player_show_hurt_spark(struct object *player, struct object **p_object, uint16_t *p_effect)
{
	uint32_t effect_busy = 0;
	uint16_t spark_x = 0;

	*p_effect = 0xEBFu;
	effect_busy = player_start_effect(*p_effect, player, 6u);
	if (effect_busy == 0u && (int8_t)AFTER(player, 1)->player.player_state <= 6)
	{
		*p_object = OBJECT(player->hit_by);
		spark_x = player->x;
		if ((int16_t)(*p_object)->x <= (int16_t)spark_x)
			spark_x -= 0x10u;
		else
			spark_x += 0x10u;
		AFTER(player, 1)->x = spark_x;
		AFTER(player, 1)->y = (int8_t)player->box_dz + player->y - 0x40u;
		AFTER(player, 1)->z = player->z + 0x40u;
	}
}

/* A spark where the player's blow landed: at the x of the object it hit, at its height plus the byte Y
   points at. */
uint16_t player_show_hit_spark(const uint8_t *spark_height, struct object *player)
{
	struct object *hit_object = NULL;

	player->player.blow_landed = 0;
	if (player_start_effect(0xEBFu, player, 6u))
		return data_place(spark_height);
	AFTER(player, 1)->y = player->y - 0x20u;
	AFTER(player, 1)->z = *spark_height + player->z + 0x20u;
	hit_object = OBJECT(player->player.object_hit);
	AFTER(player, 1)->x = hit_object->x;
	return ADDRESS(hit_object);
}

/* Shows speech balloon A above the player. */
void player_show_balloon(uint16_t effect_look, struct object *player, uint8_t balloon_kind)
{
	AFTER(player, 1)->player.held = (AFTER(player, 1)->player.held & 0xFF00u) | balloon_kind;
	player_start_effect(effect_look, player, 2u);
}

/* Starts the player's second sprite as the effect asked for with its kind and animation, unless a higher
   ranked effect is running, which it reports. */
uint32_t player_start_effect(uint16_t kind, struct object *player, int8_t effect_state)
{
	if (effect_state < (int8_t)AFTER(player, 1)->player.player_state)
		return 1u;
	AFTER(player, 1)->player.player_state = effect_state;
	AFTER(player, 1)->kind = kind >> 8;
	AFTER(player, 1)->animation = kind;
	AFTER(player, 1)->flags = OBJECT_SHOWN;
	AFTER(player, 1)->animation_flags = 0u;
	AFTER(player, 1)->x_speed = 0;
	AFTER(player, 1)->y_speed = 0;
	AFTER(player, 1)->z_speed = 0;
	return 0u;
}

/* Plays the version of a sound that belongs to the player's character. */
void player_play_voice(struct object *player, uint16_t command)
{
	command = (command & ~0xFFu) | (uint8_t)(command + player->kind);
	vector_queue_sound(command);
}

/* Unused: queues a sound command plus the player's character. */
void unused_player_play_character_sound(struct object *object, uint16_t command)
{
	command = (command & 0xFFu) | (((command >> 8) + object->kind) << 8);
	vector_queue_sound(command);
}
