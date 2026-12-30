/**
 *    Name:        objects/collisions.c
 *    Description: the hit checks: the players against the enemies, the child objects, list 1's objects and each other
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Each frame of play: clears last frame's hits, then checks the players and their partners against the
   enemies, the players against the child objects, the players and partners against list 1's objects, and
   the players against each other. */
void check_collisions(void)
{
	clear_hits();
	collide_players_with_enemies();
	collide_players_with_child_objects();
	collide_players_with_list_1_objects();
	collide_players_with_players();
}

/* Clears the hit flag and the kind of hit taken of the 32 objects from the players' on (all but the
   stage's event object). */
void clear_hits(void)
{
	uint8_t count = 0;
	struct object *object = NULL;

	object = OBJECT_NUMBER(0);
	count = 0x20u;
	do
	{
		object->flags &= 0xDFu;
		object->hit = 0u;
		object = AFTER(object, 1);
		count--;
	} while (count != 0u);
}

/* Every player and partner in the hit checks against every enemy in them: where their boxes overlap,
   they trade hits. */
void collide_players_with_enemies(void)
{
	uint32_t overlapping = 0;
	struct object *object = NULL, *object_2 = NULL;
	uint8_t enemy_checks_left = 0, players_left = 0;

	object = OBJECT_NUMBER(0);
	ram.hit_check_players_left = 8u;
	do
	{
		if ((object->flags & 0x40u) != 0u)
		{
			object_2 = OBJECT_NUMBER(14);
			ram.hit_check_enemies_left = 8u;
			do
			{
				if ((object_2->flags & 0x40u) != 0u)
				{
					overlapping = boxes_overlap(object, object_2);
					if (overlapping)
						trade_hits_with_enemy(object, object_2);
				}
				object_2 = AFTER(object_2, 1);
				enemy_checks_left = ram.hit_check_enemies_left;
				ram.hit_check_enemies_left = enemy_checks_left - 1u;
			} while (enemy_checks_left != 1u);
		}
		object = AFTER(object, 1);
		players_left = ram.hit_check_players_left;
		ram.hit_check_players_left = players_left - 1u;
	} while (players_left != 1u);
}

/* Every player in the hit checks against every child object in them: where their boxes overlap, they
   trade hits unless the player is attacking. */
void collide_players_with_child_objects(void)
{
	uint32_t overlapping = 0;
	struct object *object = NULL, *object_2 = NULL;
	uint8_t children_left = 0, players_left = 0;

	object = OBJECT_NUMBER(0);
	ram.hit_check_players_left = 4u;
	do
	{
		if ((object->flags & 0x40u) != 0u)
		{
			object_2 = OBJECT_NUMBER(8);
			ram.hit_check_children_left = 6u;
			do
			{
				if ((object_2->flags & 0x40u) != 0u)
				{
					overlapping = boxes_overlap(object, object_2);
					if (overlapping)
						trade_hits_unless_attacking(object, object_2);
				}
				object_2 = AFTER(object_2, 1);
				children_left = ram.hit_check_children_left;
				ram.hit_check_children_left = children_left - 1u;
			} while (children_left != 1u);
		}
		object = AFTER(object, 2);
		players_left = ram.hit_check_players_left;
		ram.hit_check_players_left = players_left - 1u;
	} while (players_left != 1u);
}

/* Every player and partner in the hit checks against every object of list 1 in them: where their boxes
   overlap, they trade hits unless the player is attacking. */
void collide_players_with_list_1_objects(void)
{
	uint32_t overlapping = 0;
	struct object *object = NULL, *object_2 = NULL;
	uint8_t list_1_left = 0, players_left = 0;

	object = OBJECT_NUMBER(0);
	ram.hit_check_players_left = 8u;
	do
	{
		if ((object->flags & 0x40u) != 0u)
		{
			object_2 = OBJECT_NUMBER(22);
			ram.hit_check_list_1_left = 0xAu;
			do
			{
				if ((object_2->flags & 0x40u) != 0u)
				{
					overlapping = boxes_overlap(object, object_2);
					if (overlapping)
						trade_hits_unless_attacking(object, object_2);
				}
				object_2 = AFTER(object_2, 1);
				list_1_left = ram.hit_check_list_1_left;
				ram.hit_check_list_1_left = list_1_left - 1u;
			} while (list_1_left != 1u);
		}
		object = AFTER(object, 1);
		players_left = ram.hit_check_players_left;
		ram.hit_check_players_left = players_left - 1u;
	} while (players_left != 1u);
}

/* Unused: checks the object's box against list 1's objects, trading hits with each it touches. */
void unused_collide_with_list_1_objects(struct object *checked)
{
	uint32_t overlapping = 0;
	struct object *object = NULL;
	uint8_t list_1_left = 0;

	checked->flags &= 0xDFu;
	checked->hit = 0u;
	object = OBJECT_NUMBER(22);
	ram.hit_check_list_1_left = 0xAu;
	do
	{
		if ((object->flags & 0x40u) != 0u)
		{
			overlapping = boxes_overlap(checked, object);
			if (overlapping)
				trade_hits_unless_attacking(checked, object);
		}
		object = AFTER(object, 1);
		list_1_left = ram.hit_check_list_1_left;
		ram.hit_check_list_1_left = list_1_left - 1u;
	} while (list_1_left != 1u);
}

/* Whether two objects' hit boxes overlap (carry set): in depth, in x (the box's x offset mirrored by the
   facing) and in height, each the distance between the boxes' centres against their two half sizes. */
uint32_t boxes_overlap(struct object *object, struct object *other)
{
	uint16_t box_x = 0, distance = 0;

	ram.box_distance = object->box_dy + object->y;
	distance = other->box_dy + other->y - ram.box_distance;
	if ((int16_t)distance < 0)
		distance = -distance;
	ram.box_distance = distance;
	if ((uint16_t)(object->box_depth + other->box_depth) < ram.box_distance)
		return 0u;
	ram.box_x_offset = object->box_dx;
	if ((object->attributes & 0x40u) == 0u)
		box_x = object->x + ram.box_x_offset;
	else
		box_x = object->x - ram.box_x_offset;
	ram.box_distance = box_x;
	ram.box_x_offset = other->box_dx;
	if ((other->attributes & 0x40u) == 0u)
		box_x = other->x + ram.box_x_offset;
	else
		box_x = other->x - ram.box_x_offset;
	distance = box_x - ram.box_distance;
	if ((int16_t)distance < 0)
		distance = -distance;
	ram.box_distance = distance;
	if ((uint16_t)(object->box_width + other->box_width) < ram.box_distance)
		return 0u;
	ram.box_distance = object->box_dz + object->z;
	distance = other->box_dz + other->z - ram.box_distance;
	if ((int16_t)distance < 0)
		distance = -distance;
	ram.box_distance = distance;
	if (ram.box_distance <= (uint16_t)(object->box_height + other->box_height))
		return 1u;
	return 0u;
}

/* Every pair of the four players in the hit checks: where their boxes overlap, they touch (what bank
   1C's team moves start from). */
void collide_players_with_players(void)
{
	uint32_t overlapping = 0;
	struct object *object_2 = NULL;
	uint8_t players_left = 0, later_players_left = 0;

	object_2 = OBJECT_NUMBER(2);
	if ((OBJECT_NUMBER(0)->flags & 0x40u) != 0u)
	{
		ram.hit_check_players_left = 2u;
		do
		{
			if ((object_2->flags & 0x40u) != 0u)
			{
				overlapping = boxes_overlap(OBJECT_NUMBER(0), object_2);
				if (overlapping)
					players_touch(OBJECT_NUMBER(0), object_2);
			}
			object_2 = AFTER(object_2, 2);
			players_left = ram.hit_check_players_left;
			ram.hit_check_players_left = players_left - 1u;
		} while (players_left != 1u);
	}
	object_2 = OBJECT_NUMBER(4);
	if ((OBJECT_NUMBER(2)->flags & 0x40u) != 0u)
	{
		ram.hit_check_players_left = 2u;
		do
		{
			if ((object_2->flags & 0x40u) != 0u)
			{
				overlapping = boxes_overlap(OBJECT_NUMBER(2), object_2);
				if (overlapping)
					players_touch(OBJECT_NUMBER(2), object_2);
			}
			object_2 = AFTER(object_2, 2);
			later_players_left = ram.hit_check_players_left;
			ram.hit_check_players_left = later_players_left - 1u;
		} while (later_players_left != 1u);
	}
	object_2 = OBJECT_NUMBER(6);
	if ((OBJECT_NUMBER(4)->flags & 0x40u) != 0u && (object_2->flags & 0x40u) != 0u)
	{
		overlapping = boxes_overlap(OBJECT_NUMBER(4), object_2);
		if (overlapping)
			players_touch(OBJECT_NUMBER(4), object_2);
	}
	object_2 = OBJECT_NUMBER(0);
	if ((OBJECT_NUMBER(6)->flags & 0x40u) == 0u || (object_2->flags & 0x40u) == 0u)
		return;
	overlapping = boxes_overlap(OBJECT_NUMBER(6), object_2);
	if (overlapping)
		players_touch(OBJECT_NUMBER(6), object_2);
}

/* The object and the one it overlaps hit each other: each loses the other's power from its life unless
   it takes no damage, keeps the strongest kind of hit and who gave it, and is marked hit. */
void trade_hits_with_enemy(struct object *object, struct object *other)
{
	uint8_t vitality = 0;
	uint8_t damage = 0, old_vitality = 0, hit = 0;

	if ((object->flags & 4u) != 0u)
	{
		give_hit(object, other);
		return;
	}
	damage = other->damage;
	old_vitality = object->vitality;
	vitality = old_vitality - damage;
	if (old_vitality < damage)
		vitality = 0u;
	object->vitality = vitality;
	hit = object->hit;
	if (hit == 0u || (int8_t)hit <= (int8_t)other->attack)
	{
		object->hit = other->attack;
		object->hit_by = ADDRESS(other);
	}
	object->flags |= 0x20u;
	give_hit(object, other);
}

/* The object's box hits the other: unless the other takes no damage, it loses the object's power from
   its life, keeps the stronger of its kind of hit and the object's, with the object as the one that hit
   it, and is marked hit. */
void give_hit(struct object *hitter, struct object *target)
{
	uint8_t vitality = 0;
	uint8_t damage = 0, hit = 0, damage_dealt = 0, old_vitality = 0;

	if ((target->flags & 4u) != 0u)
		return;
	damage = hitter->damage;
	if (damage == 0u)
	{
		hit = target->hit;
		if (hit == 0u || (int8_t)hit <= (int8_t)hitter->attack)
		{
			target->hit = hitter->attack;
			target->hit_by = ADDRESS(hitter);
		}
		target->flags |= 0x20u;
		return;
	}
	ram.hit_damage = damage;
	damage_dealt = ram.hit_damage;
	old_vitality = target->vitality;
	vitality = old_vitality - damage_dealt;
	if (old_vitality < damage_dealt)
		vitality = 0u;
	target->vitality = vitality;
	hit = target->hit;
	if (hit == 0u || (int8_t)hit <= (int8_t)hitter->attack)
	{
		target->hit = hitter->attack;
		target->hit_by = ADDRESS(hitter);
	}
	target->flags |= 0x20u;
}

/* A player against an object of list 1 or a child object: while the player is attacking only its hit
   lands, otherwise they trade hits. */
void trade_hits_unless_attacking(struct object *object, struct object *other)
{
	if ((object->flags & 2u) != 0u)
	{
		give_hit(object, other);
		return;
	}
	trade_hits(object, other);
}

/* The object and the one it overlaps hit each other: each loses the other's power from its life unless
   it takes no damage, keeps the strongest kind of hit and who gave it, and is marked hit. */
void trade_hits(struct object *object, struct object *other)
{
	uint8_t previous_hit = 0, vitality = 0;
	uint8_t damage = 0, old_vitality = 0, hit = 0, damage_2 = 0, other_old_vitality = 0;

	if ((object->flags & 4u) == 0u)
	{
		damage = other->damage;
		old_vitality = object->vitality;
		vitality = old_vitality - damage;
		if (old_vitality < damage)
			vitality = 0u;
		object->vitality = vitality;
		hit = object->hit;
		if (hit == 0u || (int8_t)hit <= (int8_t)other->attack)
		{
			object->hit = other->attack;
			object->hit_by = ADDRESS(other);
		}
		object->flags |= 0x20u;
	}
	if ((other->flags & 4u) != 0u)
		return;
	damage_2 = object->damage;
	other_old_vitality = other->vitality;
	vitality = other_old_vitality - damage_2;
	if (other_old_vitality < damage_2)
		vitality = 0u;
	other->vitality = vitality;
	previous_hit = other->hit;
	if (previous_hit == 0u || (int8_t)previous_hit <= (int8_t)object->attack)
	{
		other->hit = object->attack;
		other->hit_by = ADDRESS(object);
	}
	other->flags |= 0x20u;
}

/* Two players whose boxes overlap, unless either was hit this frame: each takes the other's kind of hit
   and the other as the one that touched it, with no damage, and both are marked hit (what the team moves
   start from). */
void players_touch(struct object *object, struct object *other)
{
	if ((object->flags & 0x20u) == 0u && (other->flags & 0x20u) == 0u)
	{
		object->hit = other->attack;
		object->hit_by = ADDRESS(other);
		object->flags |= 0x20u;
		other->hit = object->attack;
		other->hit_by = ADDRESS(object);
		other->flags |= 0x20u;
	}
}
