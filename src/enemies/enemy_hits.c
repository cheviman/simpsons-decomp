/**
 *    Name:        enemies/enemy_hits.c
 *    Description: an enemy taking a hit, the reaction it starts, letting go of its target
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* When a player's attack hits an enemy not going down: credits the player, takes it out of the hit
   checks into its hit reactions, and notes which way it is pushed and who scores; else the caller
   returns at once. */
void enemy_take_hit(struct object *object, uint32_t *p_left_caller)
{
	struct object *hitter = NULL;
	struct object *hitter_player = NULL;
	uint16_t x_speed = 0;

	if ((object->flags & OBJECT_WAS_HIT) == 0u || object->hit < HIT_FLINCH || object->hit > HIT_KNOCK_BACK || (object->state & 0x80u) != 0u)
		*p_left_caller = 1u;
	else
	{
		hitter_player = OBJECT(object->hit_by);
		if ((object->kind & 0x80u) != 0u && hitter_player->kind <= KIND_LISA)
		{
			hitter_player->player.blow_landed++;
			hitter_player->player.object_hit = ADDRESS(object);
		}
		object->flags = OBJECT_SHOWN;
		object->state = 4u;
		object->hit_from_behind = object->attributes & OBJECT_FACES_LEFT;
		hitter = OBJECT(object->hit_by);
		x_speed = hitter->x_speed;
		*p_left_caller = 0u;
		enemy_set_knock_direction(object, hitter, x_speed == 0u, x_speed >> 15);
	}
}

/* Notes whether the hit pushes the enemy the way it faces (by the hitter's x speed, or by the side the
   hitter stands when it does not move) and takes the hitter's player number for its score. */
void enemy_set_knock_direction(struct object *object, struct object *hitter, uint32_t hitter_still, uint32_t hitter_moving_left)
{
	if (hitter_moving_left)
	{
		object->points = (object->points & ~(POINTS_FOR_NO_ONE | POINTS_PLAYER)) | (hitter->shadow_player & (POINTS_FOR_NO_ONE | POINTS_PLAYER));
		return;
	}
	if (hitter_still)
	{
		if (hitter->x < object->x)
			object->hit_from_behind ^= 0x40u;
		object->points = (object->points & ~(POINTS_FOR_NO_ONE | POINTS_PLAYER)) | (hitter->shadow_player & (POINTS_FOR_NO_ONE | POINTS_PLAYER));
		return;
	}
	object->hit_from_behind ^= 0x40u;
	object->points = (object->points & ~(POINTS_FOR_NO_ONE | POINTS_PLAYER)) | (hitter->shadow_player & (POINTS_FOR_NO_ONE | POINTS_PLAYER));
}

/* When the enemy was hit by an attack: takes the hit and, by the kind of hit, makes it flinch or fall,
   sends it flying or knocks it down. */
void enemy_check_hit(struct object *object)
{
	uint32_t left_caller = 0;

	enemy_take_hit(object, &left_caller);
	if (left_caller == 0u)
	{
		switch (object->hit & 0x7Fu)
		{
		case HIT_FLINCH:
		case HIT_FLINCH_HARD:
			enemy_react_to_hit(object);
			return;
		case HIT_SEND_FLYING:
			enemy_react_sent_flying(object);
			return;
		case HIT_KNOCK_BACK:
			enemy_react_knocked_down(object);
			return;
		}
	}
}

/* Reaction to a lighter hit: with no life left or in the air, knocked down or sent flying by turns; hit
   from behind, the flinch for that; else the flinch for the kind of hit. */
void enemy_react_to_hit(struct object *object)
{
	if (object->vitality == 0u || object->z_speed != 0u)
	{
		if ((--ram.knockdown_turn & 1u) == 0u)
		{
			enemy_react_knocked_down(object);
			return;
		}
		enemy_react_sent_flying(object);
		return;
	}
	if (object->hit_from_behind == 0u)
	{
		if (object->hit == HIT_FLINCH)
			object->action = ENEMY_FLINCH;
		else
			object->action = ENEMY_FLINCH_HARD;
	}
	else
		object->action = ENEMY_FLINCH_FROM_BEHIND;
	object->action_step = 0u;
}

/* Starts the hit reaction of being sent flying, forward or backward by which way the hit pushes it. */
void enemy_react_sent_flying(struct object *object)
{
	if (object->hit_from_behind == 0u)
		object->action = ENEMY_SPIN_BACKWARD;
	else
		object->action = ENEMY_SENT_FLYING;
	object->action_step = 0u;
}

/* Starts the hit reaction of being knocked down, forward or backward by which way the hit pushes it. */
void enemy_react_knocked_down(struct object *object)
{
	if (object->hit_from_behind == 0u)
		object->action = ENEMY_KNOCKED_BACK;
	else
		object->action = ENEMY_KNOCKED_FORWARD;
	object->action_step = 0u;
}

/* Marks the enemy defeated (its score is given) and lets go of its target. */
void enemy_mark_defeated(struct object *object)
{
	object->points |= POINTS_DUE;
	enemy_release_target(object);
}

/* An enemy that counts as one goes off its target: one attacker fewer on that player, and the side it
   took given back. */
void enemy_release_target(struct object *object)
{
	struct object *target = NULL;

	if (object->enemy_class < 0)
		return;
	target = OBJECT(object->target);
	if (--target->player.attackers < 0)
		target->player.attackers = 0;
	enemy_leave_side(object, target);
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
	uint8_t side = 0;

	side = object->enemy.side;
	if ((side & 0x80u) == 0u)
		target->player.sides_taken &= 0x7Fu;
	else
	{
		object->enemy.side = side & 0x7Fu;
		target->player.sides_taken &= 0xBFu;
	}
	object->parameter = 0u;
	object->timer = 0u;
}
