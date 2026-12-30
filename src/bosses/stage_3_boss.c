/**
 *    Name:        bosses/stage_3_boss.c
 *    Description: stage 3's two bosses (type 3E, kinds C4 and C3)
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Runs one of stage 3's two bosses by its state */
void stage_3_boss(struct object *object)
{
	object->damage = 0u;
	object->attack = HIT_NONE;
	switch (object->stage_3_boss.phase & 0x7Fu)
	{
	case STAGE_3_BOSS_START:
		stage_3_boss_start(object);
		return;
	case STAGE_3_BOSS_ENTER:
		stage_3_boss_enter(object);
		return;
	case STAGE_3_BOSS_ARRIVE:
		stage_3_boss_arrive(object);
		return;
	case STAGE_3_BOSS_WAIT:
		stage_3_boss_wait(object);
		return;
	case STAGE_3_BOSS_WALK:
		stage_3_boss_walk(object);
		return;
	case STAGE_3_BOSS_LEAP:
		stage_3_boss_leap(object);
		return;
	case STAGE_3_BOSS_ATTACK:
		stage_3_boss_attack(object);
		return;
	case STAGE_3_BOSS_STRIKE:
	case STAGE_3_BOSS_STRIKE_2:
		stage_3_boss_strike(object);
		return;
	case STAGE_3_BOSS_FOLLOW_UP:
		stage_3_boss_follow_up(object);
		return;
	case STAGE_3_BOSS_REACH_PARTNER:
		stage_3_boss_reach_partner(object);
		return;
	case STAGE_3_BOSS_FOLLOW_PARTNER:
		stage_3_boss_follow_partner(object);
		return;
	case STAGE_3_BOSS_JOIN:
		stage_3_boss_join(object);
		return;
	case STAGE_3_BOSS_JUMP_ON:
		stage_3_boss_jump_on(object);
		return;
	case STAGE_3_BOSS_TOGETHER:
		stage_3_boss_together(object);
		return;
	case STAGE_3_BOSS_PARTNER_READY:
		stage_3_boss_partner_ready(object);
		return;
	case STAGE_3_BOSS_PAUSE:
		stage_3_boss_pause(object);
		return;
	case STAGE_3_BOSS_FLINCH:
		stage_3_boss_flinch(object);
		return;
	case STAGE_3_BOSS_KNOCKED:
		stage_3_boss_knocked(object);
		return;
	case STAGE_3_BOSS_DOWN:
		stage_3_boss_down(object);
		return;
	case STAGE_3_BOSS_DEFEATED:
		stage_3_boss_defeated(object);
		return;
	case STAGE_3_BOSS_PUSH:
		stage_3_boss_push(object);
		return;
	}
}

/* Sets a boss up; the first puts in the second and links them */
void stage_3_boss_start(struct object *object)
{
	uint32_t slot_found = 0;
	struct object *object_2 = NULL;

	if (object->stage_3_boss.second != 0u)
	{
		object->vitality = 0x80u;
		object->kind = KIND_GANGSTER_2;
		if (object->stage_3_boss.second != 0u)
		{
			object->vitality = 0xC0u;
			object->kind = KIND_GANGSTER;
		}
		object->attributes = OBJECT_FACES_LEFT;
		object->stage_3_boss.phase++;
		object->entrance_pending = 1u;
		return;
	}
	vector_spawn_child(object, &object_2, &slot_found, stage_3_boss_child);
	object->stage_3_boss.partner = ADDRESS(object_2);
	object_2->parent = (object_2->parent & 0xFF00u) | (ADDRESS(object) >> 8);
	object_2->enemy_class = ADDRESS(object);
	object->vitality = 0x80u;
	object->kind = KIND_GANGSTER_2;
	if (object->stage_3_boss.second != 0u)
	{
		object->vitality = 0xC0u;
		object->kind = KIND_GANGSTER;
	}
	object->attributes = OBJECT_FACES_LEFT;
	object->stage_3_boss.phase++;
	object->entrance_pending = 1u;
}

/* When the stage lets it, comes in from the right and tells the story's object */
void stage_3_boss_enter(struct object *object)
{
	int16_t x_speed = 0;
	struct object *marker = NULL;

	if (ram.stage_scrolls_on != 0u)
		return;
	object->entrance_pending = 0u;
	ram.boss_arrived = 1u;
	object->flags = OBJECT_SHOWN;
	object->attributes = OBJECT_FACES_LEFT | OBJECT_PRIORITY_2;
	object->x = 0x1A0u;
	object->y = 0xE8;
	stage_boss_set_state(object, 0x2E0u, ANIMATION_RESTART | 1u);
	x_speed = -0xC0;
	if (object->stage_3_boss.second != 0u)
		x_speed = -0x120;
	object->x_speed = x_speed;
	object->y_speed = -0x20;
	marker = OBJECT(ram.stage_kept_object);
	marker->behaviour = (marker->behaviour & 0xFFu) | 0x100u;
	vector_queue_sound(SOUND_DOOR_OPENS);
}

/* Arrives, with its cry, and waits */
void stage_3_boss_arrive(struct object *object)
{
	uint32_t child_placed = 0;
	struct object *child = NULL, *marker = NULL;

	if (--object->stage_3_boss.wait != 0u)
	{
		if (object->stage_3_boss.wait != 0x14u)
			return;
		marker = OBJECT(ram.stage_kept_object);
		marker->behaviour &= 0xFFu;
		vector_queue_sound(SOUND_DOOR_OPENS);
		return;
	}
	stage_boss_set_state(object, 0x3C0u, ANIMATION_RESTART | 9u);
	if (object->stage_3_boss.second != 0u)
		return;
	vector_queue_sound(VOICE_BOSS_ARRIVES);
	spawn_list_2_child(object, stage_3_boss_arrive_child, &child, &child_placed);
}

/* Waits, then walks */
void stage_3_boss_wait(struct object *object)
{
	if (--object->stage_3_boss.wait == 0u)
	{
		stage_3_boss_start_walk(object);
		return;
	}
}

/* Takes the carrying state (13) and picks a target */
void stage_3_boss_start_together(struct object *object)
{
	stage_boss_set_state(object, 0xD00u, ANIMATION_RESTART | 7u);
	stage_3_boss_pick_target(object);
}

/* Starts walking and picks a target */
void stage_3_boss_start_walk(struct object *object)
{
	object->attributes &= ~OBJECT_PRIORITY;
	stage_boss_set_state(object, 0x400u, ANIMATION_RESTART | 1u);
	stage_3_boss_pick_target(object);
}

/* Its hit box, then its target: the nearest player for the first, a random one for the second */
void stage_3_boss_pick_target(struct object *object)
{
	struct object *chase_target = NULL;

	stage_3_boss_set_hit_box(object, stage_3_boss_box);
	object->flags = (object->flags | OBJECT_SHOWN | OBJECT_HITTABLE) & ~OBJECT_INVULNERABLE;
	if (object->stage_3_boss.second != 0u)
		chase_target = stage_boss_pick_random_player();
	else
		chase_target = vector_choose_nearest_player(object);
	object->stage_3_boss.chase_target = ADDRESS(chase_target);
	object->stage_3_boss.direction = vector_direction_to(object, chase_target);
	stage_3_boss_taunt(object);
}

/* Walks carrying its partner, and attacks a player in reach at random */
void stage_3_boss_together(struct object *object)
{
	int16_t distance = 0;
	struct object *target = NULL;

	if (object->stage_3_boss.second != 0u)
	{
		stage_3_boss_update(object);
		return;
	}
	copy_bytes(object->stage_3_boss.partner + 0xCu, ADDRESS(object) + 0xCu, 0xFu);
	target = OBJECT(object->stage_3_boss.chase_target);
	distance = object->x - target->x;
	if ((int16_t)(distance < 0 ? -distance : distance) < 0x4A)
	{
		distance = object->y - target->y;
		if ((int16_t)(distance < 0 ? -distance : distance) < 0x12 && (ram.random_number & 0x30u) != 0u)
		{
			stage_3_boss_attack_or_wait(object, target);
			return;
		}
	}
	stage_3_boss_move(object, target);
}

/* Walks at its target, stopping after a while, and attacks it in reach */
void stage_3_boss_walk(struct object *object)
{
	int16_t distance = 0;
	struct object *target = NULL;

	if (--object->stage_3_boss.walk_time != 0u)
	{
		target = OBJECT(object->stage_3_boss.chase_target);
		distance = object->x - target->x;
		if ((int16_t)(distance < 0 ? -distance : distance) < 0x3A)
		{
			distance = object->y - target->y;
			if ((int16_t)(distance < 0 ? -distance : distance) < 0xA && ((ram.random_number + object->stage_3_boss.second) & 0x30u) != 0u)
			{
				stage_3_boss_attack_or_wait(object, target);
				return;
			}
		}
		stage_3_boss_move(object, target);
		return;
	}
	stage_boss_set_state(object, 0x1500u, ANIMATION_RESTART | 3u);
	stage_3_boss_push(object);
}

/* Faces its target and attacks now or after a pause */
void stage_3_boss_attack_or_wait(struct object *object, struct object *target)
{
	stage_3_boss_set_hit_box(object, stage_3_boss_attack_box);
	object->attributes |= OBJECT_FACES_LEFT;
	if ((int16_t)object->x < (int16_t)target->x)
		object->attributes &= ~OBJECT_FACES_LEFT;
	object->x_speed = 0;
	object->y_speed = 0;
	if ((ram.player_count == 1u || target->z == 0u) && ((ram.random_number ^ object->stage_3_boss.second) & 0xFu) <= stage_3_boss_slow_attack_chances_by_players[ram.player_count - 1])
	{
		object->stage_3_boss.phase = STAGE_3_BOSS_ATTACK;
		object->stage_3_boss.wait = 0xEu;
		stage_3_boss_update(object);
		return;
	}
	object->stage_3_boss.phase = STAGE_3_BOSS_ATTACK;
	object->stage_3_boss.wait = 1u;
	stage_3_boss_update(object);
}

/* Turns toward its target and moves on */
void stage_3_boss_move(struct object *object, struct object *target)
{
	uint8_t facing = 0;

	facing = object->attributes & OBJECT_FACES_LEFT;
	if ((int16_t)target->x <= (int16_t)object->x)
	{
		if (facing == 0u)
		{
			object->attributes |= OBJECT_FACES_LEFT;
			object->animation_flags |= ANIMATION_DRAW_NOW;
		}
	}
	else if (facing != 0u)
	{
		object->attributes &= ~OBJECT_FACES_LEFT;
		object->animation_flags |= ANIMATION_DRAW_NOW;
	}
	ram.turning_direction = object->stage_3_boss.direction;
	stage_boss_turn_toward(object, target);
	object->stage_3_boss.direction = ram.turning_direction;
	stage_3_boss_walk_speed(object, object->stage_3_boss.direction);
	object->x_speed = object->x_speed + object->x_speed;
	stage_boss_move_on_screen(object);
	stage_3_boss_taunt(object);
}

/* Picks its attack: a strike, a leap (the second, at a player down) or the carried one's */
void stage_3_boss_attack(struct object *object)
{
	struct object *other_object = NULL;

	if (--object->stage_3_boss.wait != 0u)
	{
		stage_3_boss_update(object);
		return;
	}
	stage_boss_shield(object);
	if (object->stage_3_boss.together != 0u)
	{
		stage_boss_set_state(object, 0xE00u, ANIMATION_RESTART | 8u);
		other_object = OBJECT(object->stage_3_boss.partner);
		other_object->x_speed = 0;
		other_object->y_speed = 0;
		other_object->z_speed = 0;
		stage_3_boss_update(object);
		return;
	}
	other_object = OBJECT(object->stage_3_boss.chase_target);
	if (other_object->state != 1u)
	{
		stage_boss_face_nearest_player(object);
		stage_boss_set_state(object, 0x700u, ANIMATION_RESTART | 3u);
		stage_3_boss_strike(object);
		return;
	}
	if (object->stage_3_boss.second != 1u)
	{
		stage_boss_set_hit_box(object, stage_3_boss_strike_box);
		stage_boss_set_state(object, 0x800u, ANIMATION_RESTART | 4u);
		return;
	}
	stage_boss_set_state(object, 0x500u, ANIMATION_RESTART | 2u);
	stage_boss_set_airborne(object);
	object->flags = OBJECT_SHOWN;
	object->z = (object->z & 0xFF00u) | (object->z + 1u & 0xFFu);
	stage_boss_knock_away(object, 0x580u, 0x400u);
	stage_boss_move_on_screen(object);
}

/* A strike that pushes without damage */
void stage_3_boss_push(struct object *object)
{
	stage_3_boss_strike_frames(object, 0u, HIT_FLINCH);
}

/* Its follow-up strike (damage 4) */
void stage_3_boss_follow_up(struct object *object)
{
	stage_3_boss_strike_frames(object, 4u, HIT_BLOW);
}

/* Its strike (damage 8) */
void stage_3_boss_strike(struct object *object)
{
	stage_3_boss_strike_frames(object, 8u, HIT_BLOW);
}

/* A strike's damage on its attack frames, then walking or a follow-up */
void stage_3_boss_strike_frames(struct object *object, uint8_t damage, uint8_t attack)
{
	if (stage_boss_attack_frame(object, damage, attack) == 0u)
	{
		stage_3_boss_update(object);
		return;
	}
	object->damage = 0u;
	object->attack = HIT_NONE;
	if (object->stage_3_boss.together != 0u)
	{
		stage_3_boss_start_together(object);
		return;
	}
	if (object->stage_3_boss.second == 1u || object->stage_3_boss.phase == STAGE_3_BOSS_FOLLOW_UP || stage_3_boss_follow_up_chances_by_players[ram.player_count] < ram.random_number)
	{
		stage_3_boss_start_walk(object);
		return;
	}
	stage_boss_set_hit_box(object, stage_3_boss_strike_box);
	stage_boss_set_state(object, 0x800u, ANIMATION_RESTART | 4u);
}

/* Waits, then walks (or carries) */
void stage_3_boss_pause(struct object *object)
{
	if (--object->stage_3_boss.wait != 0u)
	{
		stage_3_boss_update(object);
		return;
	}
	if (object->stage_3_boss.together != 0u)
	{
		stage_3_boss_start_together(object);
		return;
	}
	stage_3_boss_start_walk(object);
}

/* In the air on its leap; walks on landing */
void stage_3_boss_leap(struct object *object)
{
	if (stage_boss_move_on_screen(object))
	{
		stage_3_boss_start_walk(object);
		return;
	}
}

/* Flinches until its animation ends */
void stage_3_boss_flinch(struct object *object)
{
	if ((object->animation_flags & ANIMATION_ENDED) != 0u)
	{
		stage_3_boss_start_walk(object);
		return;
	}
}

/* Knocked away; walks on landing, or lies beaten */
void stage_3_boss_knocked(struct object *object)
{
	struct object *partner_boss = NULL;

	if (stage_boss_move_on_screen(object) == 0u)
		return;
	if (object->vitality != 0u)
	{
		stage_3_boss_start_walk(object);
		return;
	}
	partner_boss = OBJECT(object->stage_3_boss.partner);
	if ((int8_t)partner_boss->stage_3_boss.phase >= 0x13)
	{
		vector_queue_sound(SOUND_STOP);
		vector_queue_sound_unless_attract(SONG_BOSS_DEFEATED);
	}
	stage_boss_set_state(object, 0x133Cu, ANIMATION_RESTART | 6u);
	object->flags = OBJECT_SHOWN;
	object->damage = 0u;
	object->attack = HIT_NONE;
}

/* Lies beaten, then blinks out */
void stage_3_boss_down(struct object *object)
{
	if (--object->stage_3_boss.wait == 0u)
	{
		object->stage_3_boss.phase = STAGE_3_BOSS_DEFEATED;
		object->stage_3_boss.wait = 0x3Cu;
		return;
	}
}

/* Blinks out; the last of the two marks the bosses beaten and moves the stage on */
void stage_3_boss_defeated(struct object *object)
{
	struct object *other_object = NULL;

	if (stage_boss_blink_out(object) == 0u)
		return;
	object->flags = OBJECT_FREE;
	other_object = OBJECT(object->stage_3_boss.partner);
	if (other_object->flags != OBJECT_FREE)
		return;
	vector_queue_sound(SOUND_DOOR_OPENS);
	other_object = OBJECT(ram.stage_kept_object);
	other_object->behaviour = (other_object->behaviour & 0xFFu) | 0x100u;
	ram.boss_beaten = 1u;
	ram.step_phase++;
	ram.step_subphase = 1u;
	ram.step_countdown = 0u;
}

/* Taunts when a player is down */
void stage_3_boss_taunt(struct object *object)
{
	if (stage_boss_any_player_down() == 0u)
	{
		stage_3_boss_update(object);
		return;
	}
	if (object->stage_3_boss.together != 0u)
	{
		stage_boss_set_state(object, 0x1028u, ANIMATION_RESTART | 0xBu);
		stage_3_boss_update(object);
		return;
	}
	stage_boss_set_state(object, 0x1028u, ANIMATION_RESTART);
	stage_3_boss_update(object);
}

/* Each frame: its floor, joining its partner again, and its hits */
void stage_3_boss_update(struct object *boss)
{
	uint32_t not_hit = 0, beaten = 0;
	struct object *ignored16 = NULL, *other_object = NULL, *partner = NULL;

	stage_boss_follow_floor(boss);
	if (--boss->stage_3_boss.join_wait == 0u && boss->stage_3_boss.together == 0u && boss->stage_3_boss.second == 0u)
	{
		if (stage_3_boss_partner_ready(boss))
		{
			other_object = OBJECT(boss->stage_3_boss.partner);
			if (other_object->z == 0u && (uint8_t)(0x64u - ram.rank - ram.rank) <= boss->stage_3_boss.apart_time)
			{
				boss->stage_3_boss.apart_time = 0u;
				boss->flags = OBJECT_SHOWN;
				stage_boss_set_state(boss, 0x900u, ANIMATION_RESTART | 1u);
				partner = OBJECT(boss->stage_3_boss.partner);
				partner->flags = OBJECT_SHOWN;
				partner->z_speed = 0;
				stage_boss_set_state(partner, 0xA00u, ANIMATION_RESTART | 1u);
			}
		}
	}
	if (boss->stage_3_boss.apart_time != 0xFFu)
		boss->stage_3_boss.apart_time++;
	stage_boss_check_hit(boss, stage_3_boss_beaten_vitality, &ignored16, &not_hit, &beaten);
	if (not_hit)
		return;
	boss->stage_3_boss.join_wait = 0x10u;
	if (boss->stage_3_boss.together != 0u)
	{
		partner = OBJECT(boss->stage_3_boss.partner);
		partner->x = boss->x;
		partner->y = boss->y;
		partner->z = 0x24;
		partner->flags = OBJECT_SHOWN;
		stage_boss_set_state(partner, 0x1200u, ANIMATION_RESTART | 5u);
		stage_boss_knock_away(partner, 0x700u, 0x200u);
		stage_boss_move_on_screen(partner);
		partner->stage_3_boss.together = 0u;
		boss->stage_3_boss.together = 0u;
		stage_boss_set_state(boss, 0x1200u, ANIMATION_RESTART | 5u);
		stage_boss_knock_away(boss, 0x500u, 0x380u);
		boss->z = (boss->z & 0xFF00u) | 0x1u;
		stage_boss_move_on_screen(boss);
		return;
	}
	if (boss->vitality == 0u || boss->hit >= HIT_FLINCH_HARD)
	{
		stage_boss_set_state(boss, 0x1200u, ANIMATION_RESTART | 5u);
		stage_boss_knock_away(boss, 0x500u, 0x380u);
		boss->z = (boss->z & 0xFF00u) | 0x1u;
		stage_boss_move_on_screen(boss);
		return;
	}
	stage_boss_set_state(boss, 0x1100u, ANIMATION_RESTART | 5u);
}

/* Walks to its partner */
void stage_3_boss_follow_partner(struct object *object)
{
	stage_3_boss_head_to_partner(object);
}

/* Walks to its partner; reaching it, the partner jumps onto it */
void stage_3_boss_reach_partner(struct object *object)
{
	int16_t low_x = 0, low_y = 0;
	struct object *partner = NULL, *partner_2 = NULL;

	stage_3_boss_head_to_partner(object);
	partner = OBJECT(object->stage_3_boss.partner);
	low_x = object->x - 0xAu;
	if ((int16_t)partner->x <= low_x || (int16_t)(low_x + 0x14u) <= (int16_t)partner->x)
		return;
	low_y = object->y - 0xAu;
	if (partner->y <= low_y || (int16_t)(low_y + 0x14u) < partner->y)
		return;
	stage_boss_set_state(object, 0xB1Cu, ANIMATION_RESTART);
	partner_2 = OBJECT(object->stage_3_boss.partner);
	partner_2->z_speed = 0x700;
	partner_2->z = (partner_2->z & 0xFF00u) | 0x7u;
	partner_2->z_fraction = 0u;
	stage_boss_set_state(partner_2, 0xC00u, ANIMATION_RESTART | 2u);
}

/* Turns and moves toward its partner */
void stage_3_boss_head_to_partner(struct object *object)
{
	struct object *partner = NULL;

	partner = OBJECT(object->stage_3_boss.partner);
	stage_3_boss_walk_speed(object, vector_direction_to(object, partner));
	object->attributes &= ~OBJECT_FACES_LEFT;
	if (object->x_speed < 0)
		object->attributes |= OBJECT_FACES_LEFT;
}

/* In the air jumping onto its partner */
void stage_3_boss_jump_on(struct object *object)
{
	stage_boss_move_on_screen(object);
}

/* After its wait the two are one: the partner carried, a shared hit box */
void stage_3_boss_join(struct object *object)
{
	struct object *partner = NULL;

	if (--object->stage_3_boss.wait != 0u)
		return;
	partner = OBJECT(object->stage_3_boss.partner);
	partner->stage_3_boss.phase = 0xDu;
	partner->stage_3_boss.wait = 0u;
	partner->animation = ANIMATION_RESTART | 7u;
	partner->x_speed = 0;
	partner->y_speed = 0;
	partner->z_speed = 0;
	partner->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	object->stage_3_boss.together = 1u;
	partner->stage_3_boss.together = 1u;
	stage_boss_set_hit_box(object, stage_3_bosses_joined_box);
	stage_3_boss_start_together(object);
}

/* Whether its partner is still a boss standing (carry set) */
uint32_t stage_3_boss_partner_ready(struct object *object)
{
	struct object *partner = NULL;

	partner = OBJECT(object->stage_3_boss.partner);
	if (partner->type != 0x3Eu || partner->flags == OBJECT_FREE || (int8_t)partner->stage_3_boss.phase >= 0x13)
		return 0u;
	return 1u;
}

/* Gives its hit box from boxes, taking the next record for the first boss and one more when they are
   together. */
void stage_3_boss_set_hit_box(struct object *object, const struct boss_box *boxes)
{
	if (object->stage_3_boss.second == 0u)
	{
		boxes++;
		if (object->stage_3_boss.together != 0u)
			boxes++;
	}
	stage_boss_set_hit_box(object, boxes);
}

/* Its speed by the rank, one table for each of the two */
void stage_3_boss_walk_speed(struct object *object, uint8_t direction)
{
	if (object->stage_3_boss.second == 0u)
	{
		stage_boss_walk_by_rank(object, stage_3_boss_walk_speeds_1, direction);
		return;
	}
	stage_boss_walk_by_rank(object, stage_3_boss_walk_speeds_2, direction);
}
