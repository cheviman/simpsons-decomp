/**
 *    Name:        enemies/enemy_hits.c
 *    Description: an enemy taking a hit, the reaction it starts, letting go of its target
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* When the enemy was hit by an attack (kinds 11-14) and is not going down: credits the player that hit
   it, takes it out of the hit checks into its hit reactions (state 4) and notes which way the hit pushes
   it and who gets its score; otherwise its caller returns at once. */
void enemy_take_hit(struct object *object, uint16_t *p_hitter, uint32_t *p_left_caller)
{
	struct object *hitter = OBJECT(*p_hitter);
	uint32_t hitter_still = 0, hitter_moving_left = 0;
	struct object *hitter_player = NULL;
	uint16_t x_speed = 0;

	if ((object->flags & 0x20u) == 0u || object->hit < 0x11 || object->hit > 0x14 || (int8_t)object->state < 0)
		*p_left_caller = 1u;
	else
	{
		hitter_player = OBJECT(object->hit_by);
		if ((int8_t)object->kind < 0 && hitter_player->kind <= 3u)
		{
			hitter_player->player.blow_landed++;
			hitter_player->player.object_hit = ADDRESS(object);
		}
		object->flags = 0x80u;
		object->state = 4u;
		object->hit_from_behind = object->attributes & 0x40u;
		hitter = OBJECT(object->hit_by);
		x_speed = hitter->x_speed;
		hitter_moving_left = x_speed >> 15;
		hitter_still = x_speed == 0u;
		*p_left_caller = 0u;
		enemy_set_knock_direction(object, hitter, hitter_still, hitter_moving_left);
	}
	*p_hitter = ADDRESS(hitter);
}

/* Notes whether the hit pushes the enemy the way it faces (by the hitter's x speed, or by the side the
   hitter stands when it does not move) and takes the hitter's player number for its score. */
void enemy_set_knock_direction(struct object *object, struct object *hitter, uint32_t hitter_still, uint32_t hitter_moving_left)
{
	uint8_t hitter_player_bits = 0;
	uint16_t hitter_x = 0;

	if (hitter_moving_left)
	{
		hitter_player_bits = hitter->shadow_player & 0x70u;
		object->points = (object->points & 0x8Fu) | hitter_player_bits;
		return;
	}
	if (hitter_still)
	{
		hitter_x = hitter->x;
		if (hitter_x < object->x)
			object->hit_from_behind ^= 0x40u;
		hitter_player_bits = hitter->shadow_player & 0x70u;
		object->points = (object->points & 0x8Fu) | hitter_player_bits;
		return;
	}
	object->hit_from_behind ^= 0x40u;
	hitter_player_bits = hitter->shadow_player & 0x70u;
	object->points = (object->points & 0x8Fu) | hitter_player_bits;
}

/* When the enemy was hit by an attack: takes the hit and starts the hit reaction its kind gives (kinds
   11 and 12 a flinch or a fall, 13 sent flying, 14 knocked down). */
void enemy_check_hit(struct object *object, uint16_t *p_reaction_handlers, uint32_t *p_left_caller)
{
	enemy_take_hit(object, p_reaction_handlers, p_left_caller);
	if (*p_left_caller == 0u)
	{
		*p_reaction_handlers = enemy_hit_kind_reactions_ADDRESS;
		switch ((int8_t)(uint8_t)((object->hit - 0x11u) << 1))
		{
		case 0:
		case 2:
			enemy_react_to_hit(object);
			return;
		case 4:
			enemy_react_sent_flying(object);
			return;
		case 6:
			enemy_react_knocked_down(object);
			return;
		}
	}
	*p_left_caller = 0u;
}

/* Picks the reaction to a hit of kind 11 or 12: with no life left or in the air, knocked down or sent
   flying by turns; pushed the way it faces, the flinch from behind; else the flinch of its kind. */
void enemy_react_to_hit(struct object *object)
{
	uint8_t action = 0;

	if (object->vitality == 0u || (uint16_t)object->z_speed != 0u)
	{
		ram.knockdown_turn--;
		if ((ram.knockdown_turn & 1u) == 0u)
		{
			enemy_react_knocked_down(object);
			return;
		}
		enemy_react_sent_flying(object);
		return;
	}
	if (object->hit_from_behind == 0u)
	{
		if (object->hit == 0x11u)
			action = 9u;
		else
			action = 1u;
	}
	else
		action = 0u;
	object->action = action;
	object->action_step = 0u;
}

/* Starts the hit reaction of being sent flying, forward or backward by which way the hit pushes it. */
void enemy_react_sent_flying(struct object *object)
{
	uint8_t action = 0;

	if (object->hit_from_behind == 0u)
		action = 8u;
	else
		action = 7u;
	object->action = action;
	object->action_step = 0u;
}

/* Starts the hit reaction of being knocked down, forward or backward by which way the hit pushes it. */
void enemy_react_knocked_down(struct object *object)
{
	uint8_t action = 0;

	if (object->hit_from_behind == 0u)
		action = 3u;
	else
		action = 2u;
	object->action = action;
	object->action_step = 0u;
}

/* Marks the enemy defeated (its score is given) and lets go of its target. */
uint16_t enemy_mark_defeated(struct object *object, uint16_t target)
{
	object->points |= 0x80u;
	return enemy_release_target(object, OBJECT(target));
}

/* An enemy that counts as one goes off its target: one attacker fewer on that player, and the side it
   took given back. */
uint16_t enemy_release_target(struct object *object, struct object *target)
{
	uint8_t attackers_left = 0;

	if (object->enemy_class < 0)
		return ADDRESS(target);
	target = OBJECT(object->target);
	attackers_left = target->player.attackers - 1u;
	target->player.attackers = attackers_left;
	if ((int8_t)attackers_left < 0)
		target->player.attackers = 0u;
	enemy_leave_side(object, target);
	return ADDRESS(target);
}

/* Gives the target's side back when the enemy holds one. */
void enemy_leave_side_if_holding(struct object *object, struct object *target)
{
	if (object->parameter != 1u)
		return;
	enemy_leave_side(object, target);
}

/* Gives back the side of its target the enemy took (one of the player's two attack slots) and goes back
   to coming at it. */
void enemy_leave_side(struct object *object, struct object *target)
{
	uint8_t side_flags = 0, target_sides = 0;
	uint8_t side = 0;

	target_sides = target->player.sides_taken;
	side = object->enemy.side;
	side_flags = side;
	if ((int8_t)side >= 0)
		target_sides &= 0x7Fu;
	else
	{
		object->enemy.side = side_flags & 0x7Fu;
		target_sides &= 0xBFu;
	}
	target->player.sides_taken = target_sides;
	object->parameter = 0u;
	object->timer = 0u;
}
