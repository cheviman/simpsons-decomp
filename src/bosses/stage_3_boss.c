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
	object->attack = 0u;
	switch (object->stage_3_boss.phase & 0x7Fu)
	{
	case 0:
		leftover_y = stage_3_boss_states_ADDRESS;
		stage_3_boss_start(object);
		return;
	case 1:
		leftover_y = stage_3_boss_states_ADDRESS;
		stage_3_boss_enter(object);
		return;
	case 2:
		leftover_y = stage_3_boss_states_ADDRESS;
		stage_3_boss_arrive(object);
		return;
	case 3:
		leftover_y = stage_3_boss_states_ADDRESS;
		stage_3_boss_wait(object);
		return;
	case 4:
		stage_3_boss_walk(object);
		return;
	case 5:
		leftover_y = stage_3_boss_states_ADDRESS;
		stage_3_boss_leap(object);
		return;
	case 6:
		stage_3_boss_attack(object);
		return;
	case 7:
	case 0xE:
		stage_3_boss_strike(object);
		return;
	case 8:
		stage_3_boss_follow_up(object);
		return;
	case 9:
		stage_3_boss_reach_partner(object);
		return;
	case 0xA:
		stage_3_boss_follow_partner(object);
		return;
	case 0xB:
		leftover_y = stage_3_boss_states_ADDRESS;
		stage_3_boss_join(object);
		return;
	case 0xC:
		leftover_y = stage_3_boss_states_ADDRESS;
		stage_3_boss_jump_on(object);
		return;
	case 0xD:
		stage_3_boss_together(object);
		return;
	case 0xF:
		leftover_y = stage_3_boss_states_ADDRESS;
		stage_3_boss_partner_ready(object);
		return;
	case 0x10:
		stage_3_boss_pause(object);
		return;
	case 0x11:
		leftover_y = stage_3_boss_states_ADDRESS;
		stage_3_boss_flinch(object);
		return;
	case 0x12:
		leftover_y = stage_3_boss_states_ADDRESS;
		stage_3_boss_knocked(object);
		return;
	case 0x13:
		leftover_y = stage_3_boss_states_ADDRESS;
		stage_3_boss_down(object);
		return;
	case 0x14:
		leftover_y = stage_3_boss_states_ADDRESS;
		stage_3_boss_defeated(object);
		return;
	case 0x15:
		stage_3_boss_push(object);
		return;
	}
}

/* Sets a boss up; the first puts in the second and links them */
void stage_3_boss_start(struct object *object)
{
	uint32_t slot_found = 0;
	uint8_t kind = 0, vitality = 0;
	uint16_t ignored16 = 0, ignored16_2 = 0;
	struct object *object_2 = OBJECT(0u);

	if (object->stage_3_boss.second != 0u)
	{
		vitality = 0x80u;
		kind = 0xC4u;
		if (object->stage_3_boss.second != 0u)
		{
			vitality = 0xC0u;
			kind = 0xC3u;
		}
		object->kind = kind;
		object->vitality = vitality;
		object->attributes = 0x40u;
		object->stage_3_boss.phase++;
		object->entrance_pending = 1u;
		return;
	}
	leftover_y = stage_3_boss_child_ADDRESS;
	vector_spawn_child(object, &ignored16, &object_2, &ignored16_2, &slot_found);
	object->stage_3_boss.partner = ADDRESS(object_2);
	object_2->parent = (object_2->parent & 0xFF00u) | ((ADDRESS(object) >> 8) & 0xFFu);
	object_2->enemy_class = (uint8_t)ADDRESS(object);
	vitality = 0x80u;
	kind = 0xC4u;
	if (object->stage_3_boss.second != 0u)
	{
		vitality = 0xC0u;
		kind = 0xC3u;
	}
	object->kind = kind;
	object->vitality = vitality;
	object->attributes = 0x40u;
	object->stage_3_boss.phase++;
	object->entrance_pending = 1u;
}

/* When the stage lets it, comes in from the right and tells the story's object */
void stage_3_boss_enter(struct object *object)
{
	uint16_t x_speed = 0;
	struct object *marker = NULL;

	if (ram.stage_scrolls_on != 0u)
		return;
	object->entrance_pending = 0u;
	ram.boss_arrived = 1u;
	object->flags = 0x80u;
	object->attributes = 0x60u;
	object->x = 0x1A0u;
	object->y = 0xE8u;
	stage_boss_set_state(object, 0x2E0u, 0x81u);
	x_speed = 0xFF40u;
	if (object->stage_3_boss.second != 0u)
		x_speed = 0xFEE0u;
	object->x_speed = x_speed;
	object->y_speed = -0x20;
	marker = OBJECT(ram.stage_kept_object);
	marker->behaviour = (marker->behaviour & 0xFFu) | 0x100u;
	vector_queue_sound(0x6000u);
	leftover_y = ADDRESS(marker);
}

/* Arrives, with its cry, and waits */
void stage_3_boss_arrive(struct object *object)
{
	uint32_t child_placed = 0;
	struct object *child = OBJECT(0u), *marker = NULL;
	uint8_t wait = 0;

	wait = object->stage_3_boss.wait;
	object->stage_3_boss.wait = wait - 1u;
	if (wait != 1u)
	{
		if (object->stage_3_boss.wait != 0x14u)
			return;
		marker = OBJECT(ram.stage_kept_object);
		marker->behaviour &= 0xFFu;
		vector_queue_sound(0x6000u);
		leftover_y = ADDRESS(marker);
		return;
	}
	leftover_y = 0x3C0u;
	stage_boss_set_state(object, 0x3C0u, 0x89u);
	if (object->stage_3_boss.second != 0u)
		return;
	vector_queue_sound(0x3F35u);
	leftover_y = stage_3_boss_arrive_child_ADDRESS;
	spawn_list_2_child(object, stage_3_boss_arrive_child_ADDRESS, &child, &child_placed);
}

/* Waits, then walks */
void stage_3_boss_wait(struct object *object)
{
	uint8_t wait = 0;

	wait = object->stage_3_boss.wait;
	object->stage_3_boss.wait = wait - 1u;
	if (wait == 1u)
	{
		stage_3_boss_start_walk(object);
		return;
	}
}

/* Takes the carrying state (13) and picks a target */
void stage_3_boss_start_together(struct object *object)
{
	stage_boss_set_state(object, 0xD00u, 0x87u);
	stage_3_boss_pick_target(object);
}

/* Starts walking and picks a target */
void stage_3_boss_start_walk(struct object *object)
{
	object->attributes &= 0xCFu;
	stage_boss_set_state(object, 0x400u, 0x81u);
	stage_3_boss_pick_target(object);
}

/* Its hit box, then its target: the nearest player for the first, a random one for the second */
void stage_3_boss_pick_target(struct object *object)
{
	uint8_t direction_2 = 0;
	uint16_t direction = 0;
	struct object *chase_target = NULL;

	stage_3_boss_set_hit_box(object, stage_3_boss_box_ADDRESS);
	object->flags = (object->flags | 0xC0u) & ~4u;
	if (object->stage_3_boss.second != 0u)
		chase_target = stage_boss_pick_random_player();
	else
		chase_target = vector_choose_nearest_player(object);
	object->stage_3_boss.chase_target = ADDRESS(chase_target);
	direction = vector_direction_to(object, chase_target);
	direction_2 = (uint8_t)(direction >> 8);
	object->stage_3_boss.direction = direction_2;
	stage_3_boss_taunt(object);
}

/* Walks carrying its partner, and attacks a player in reach at random */
void stage_3_boss_together(struct object *object)
{
	uint16_t distance = 0;
	struct object *target = NULL;

	if (object->stage_3_boss.second != 0u)
	{
		stage_3_boss_update(object);
		return;
	}
	copy_bytes(object->stage_3_boss.partner + 0xCu, ADDRESS(object) + 0xCu, 0xFu);
	target = OBJECT(object->stage_3_boss.chase_target);
	distance = object->x - target->x;
	if ((int16_t)(distance >> 15 ? 0u - distance : distance) < 0x4A)
	{
		distance = object->y - target->y;
		if ((int16_t)(distance >> 15 ? 0u - distance : distance) < 0x12 && (ram.random_number & 0x30u) != 0u)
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
	uint16_t distance = 0;
	struct object *target = NULL;
	uint8_t walk_time = 0;

	walk_time = object->stage_3_boss.walk_time;
	object->stage_3_boss.walk_time = walk_time - 1u;
	if (walk_time != 1u)
	{
		target = OBJECT(object->stage_3_boss.chase_target);
		distance = object->x - target->x;
		if ((int16_t)(distance >> 15 ? 0u - distance : distance) < 0x3A)
		{
			distance = object->y - target->y;
			if ((int16_t)(distance >> 15 ? 0u - distance : distance) < 0xA && ((ram.random_number + object->stage_3_boss.second) & 0x30u) != 0u)
			{
				stage_3_boss_attack_or_wait(object, target);
				return;
			}
		}
		stage_3_boss_move(object, target);
		return;
	}
	stage_boss_set_state(object, 0x1500u, 0x83u);
	stage_3_boss_push(object);
}

/* Faces its target and attacks now or after a pause */
void stage_3_boss_attack_or_wait(struct object *object, struct object *target)
{
	uint8_t attributes = 0;

	stage_3_boss_set_hit_box(object, stage_3_boss_attack_box_ADDRESS);
	attributes = object->attributes | 0x40u;
	if ((int16_t)object->x < (int16_t)target->x)
		attributes &= 0xBFu;
	object->attributes = attributes;
	object->x_speed = 0;
	object->y_speed = 0;
	if ((ram.player_count == 1u || target->z == 0u) && ((ram.random_number ^ object->stage_3_boss.second) & 0xFu) <= stage_3_boss_slow_attack_chances_by_players[(int8_t)ram.player_count - 1])
	{
		object->stage_3_boss.phase = 6u;
		object->stage_3_boss.wait = 0xEu;
		stage_3_boss_update(object);
		return;
	}
	object->stage_3_boss.phase = 6u;
	object->stage_3_boss.wait = 1u;
	stage_3_boss_update(object);
}

/* Turns toward its target and moves on */
void stage_3_boss_move(struct object *object, struct object *target)
{
	uint8_t direction = 0, facing = 0;
	uint16_t x_speed = 0, doubled_x_speed = 0;

	facing = object->attributes & 0x40u;
	if ((int16_t)target->x <= (int16_t)object->x)
	{
		if (facing == 0u)
		{
			object->attributes |= 0x40u;
			object->animation_flags |= 0x80u;
		}
	}
	else if (facing != 0u)
	{
		object->attributes &= 0xBFu;
		object->animation_flags |= 0x80u;
	}
	ram.turning_direction = object->stage_3_boss.direction;
	stage_boss_turn_toward(object, target, 5u);
	direction = ram.turning_direction;
	object->stage_3_boss.direction = direction;
	stage_3_boss_walk_speed(object, direction);
	x_speed = object->x_speed;
	doubled_x_speed = x_speed + object->x_speed;
	object->x_speed = doubled_x_speed;
	stage_boss_move_on_screen(object);
	stage_3_boss_taunt(object);
}

/* Picks its attack: a strike, a leap (the second, at a player down) or the carried one's */
void stage_3_boss_attack(struct object *object)
{
	struct object *other_object = NULL;
	uint8_t wait = 0;

	wait = object->stage_3_boss.wait;
	object->stage_3_boss.wait = wait - 1u;
	if (wait != 1u)
	{
		stage_3_boss_update(object);
		return;
	}
	stage_boss_shield(object);
	if (object->stage_3_boss.together != 0u)
	{
		stage_boss_set_state(object, 0xE00u, 0x88u);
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
		stage_boss_set_state(object, 0x700u, 0x83u);
		stage_3_boss_strike(object);
		return;
	}
	if (object->stage_3_boss.second != 1u)
	{
		stage_boss_set_hit_box(object, stage_3_boss_strike_box_ADDRESS);
		leftover_y = 0x800u;
		stage_boss_set_state(object, 0x800u, 0x84u);
		return;
	}
	stage_boss_set_state(object, 0x500u, 0x82u);
	stage_boss_set_airborne(object);
	object->flags = 0x80u;
	leftover_y = 0x400u;
	object->z = (object->z & 0xFF00u) | ((uint8_t)object->z + 1u & 0xFFu);
	stage_boss_knock_away(object, 0x580u);
	stage_boss_move_on_screen(object);
}

/* A strike that pushes without damage */
void stage_3_boss_push(struct object *object)
{
	stage_3_boss_strike_frames(object, 0x11u);
}

/* Its follow-up strike (damage 4) */
void stage_3_boss_follow_up(struct object *object)
{
	stage_3_boss_strike_frames(object, 0x401u);
}

/* Its strike (damage 8) */
void stage_3_boss_strike(struct object *object)
{
	stage_3_boss_strike_frames(object, 0x801u);
}

/* A strike's damage on its attack frames, then walking or a follow-up */
void stage_3_boss_strike_frames(struct object *object, uint16_t damage)
{
	uint32_t animation_ended = 0;

	animation_ended = stage_boss_attack_frame(object, damage);
	if (animation_ended == 0u)
	{
		stage_3_boss_update(object);
		return;
	}
	object->damage = 0u;
	object->attack = 0u;
	if (object->stage_3_boss.together != 0u)
	{
		stage_3_boss_start_together(object);
		return;
	}
	if (object->stage_3_boss.second == 1u || object->stage_3_boss.phase == 8u || stage_3_boss_follow_up_chances_by_players[(int8_t)ram.player_count] < ram.random_number)
	{
		stage_3_boss_start_walk(object);
		return;
	}
	stage_boss_set_hit_box(object, stage_3_boss_strike_box_ADDRESS);
	leftover_y = 0x800u;
	stage_boss_set_state(object, 0x800u, 0x84u);
}

/* Waits, then walks (or carries) */
void stage_3_boss_pause(struct object *object)
{
	uint8_t wait = 0;

	wait = object->stage_3_boss.wait;
	object->stage_3_boss.wait = wait - 1u;
	if (wait != 1u)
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
	uint32_t landed = 0;

	landed = stage_boss_move_on_screen(object);
	if (landed)
	{
		stage_3_boss_start_walk(object);
		return;
	}
}

/* Flinches until its animation ends */
void stage_3_boss_flinch(struct object *object)
{
	if ((object->animation_flags & 1u) != 0u)
	{
		stage_3_boss_start_walk(object);
		return;
	}
}

/* Knocked away; walks on landing, or lies beaten */
void stage_3_boss_knocked(struct object *object)
{
	uint32_t landed = 0;
	struct object *partner_boss = NULL;

	landed = stage_boss_move_on_screen(object);
	if (landed == 0u)
		return;
	if (object->vitality != 0u)
	{
		stage_3_boss_start_walk(object);
		return;
	}
	partner_boss = OBJECT(object->stage_3_boss.partner);
	if ((int8_t)partner_boss->stage_3_boss.phase >= 0x13)
	{
		vector_queue_sound(0u);
		vector_queue_sound_unless_attract(0x9800u);
	}
	leftover_y = 0x133Cu;
	stage_boss_set_state(object, 0x133Cu, 0x86u);
	object->flags = 0x80u;
	object->damage = 0u;
	object->attack = 0u;
}

/* Lies beaten, then blinks out */
void stage_3_boss_down(struct object *object)
{
	uint8_t wait = 0;

	wait = object->stage_3_boss.wait;
	object->stage_3_boss.wait = wait - 1u;
	if (wait == 1u)
	{
		object->stage_3_boss.phase = 0x14u;
		object->stage_3_boss.wait = 0x3Cu;
		leftover_y = 0x143Cu;
		return;
	}
}

/* Blinks out; the last of the two marks the bosses beaten and moves the stage on */
void stage_3_boss_defeated(struct object *object)
{
	uint32_t gone = 0;
	struct object *other_object = NULL;

	gone = stage_boss_blink_out(object);
	if (gone == 0u)
		return;
	object->flags = 0u;
	other_object = OBJECT(object->stage_3_boss.partner);
	if (other_object->flags != 0u)
	{
		leftover_y = ADDRESS(other_object);
		return;
	}
	vector_queue_sound(0x6000u);
	other_object = OBJECT(ram.stage_kept_object);
	other_object->behaviour = (other_object->behaviour & 0xFFu) | 0x100u;
	ram.boss_beaten = 1u;
	ram.step_phase++;
	ram.step_subphase = 1u;
	ram.step_countdown = 0u;
	leftover_y = ADDRESS(other_object);
}

/* Taunts when a player is down */
void stage_3_boss_taunt(struct object *object)
{
	uint32_t player_down = 0;

	player_down = stage_boss_any_player_down();
	if (player_down == 0u)
	{
		stage_3_boss_update(object);
		return;
	}
	if (object->stage_3_boss.together != 0u)
	{
		stage_boss_set_state(object, 0x1028u, 0x8Bu);
		stage_3_boss_update(object);
		return;
	}
	stage_boss_set_state(object, 0x1028u, 0x80u);
	stage_3_boss_update(object);
}

/* Each frame: its floor, joining its partner again, and its hits */
void stage_3_boss_update(struct object *boss)
{
	uint32_t not_hit = 0, beaten = 0, partner_ready = 0;
	uint16_t boss_x = 0, boss_y = 0;
	struct object *ignored16 = OBJECT(0u), *other_object = NULL, *partner = NULL;
	uint8_t join_wait = 0;

	stage_boss_follow_floor(boss);
	join_wait = boss->stage_3_boss.join_wait;
	boss->stage_3_boss.join_wait = join_wait - 1u;
	if (join_wait == 1u && boss->stage_3_boss.together == 0u && boss->stage_3_boss.second == 0u)
	{
		partner_ready = stage_3_boss_partner_ready(boss);
		if (partner_ready)
		{
			other_object = OBJECT(boss->stage_3_boss.partner);
			if (other_object->z == 0u && (uint8_t)(0x64u - ram.rank - ram.rank) <= boss->stage_3_boss.apart_time)
			{
				boss->stage_3_boss.apart_time = 0u;
				boss->flags = 0x80u;
				stage_boss_set_state(boss, 0x900u, 0x81u);
				partner = OBJECT(boss->stage_3_boss.partner);
				partner->flags = 0x80u;
				partner->z_speed = 0;
				stage_boss_set_state(partner, 0xA00u, 0x81u);
			}
		}
	}
	if (boss->stage_3_boss.apart_time != 0xFFu)
		boss->stage_3_boss.apart_time++;
	leftover_y = stage_3_boss_beaten_vitality_ADDRESS;
	stage_boss_check_hit(boss, stage_3_boss_beaten_vitality_ADDRESS, &ignored16, &not_hit, &beaten);
	if (not_hit)
		return;
	boss->stage_3_boss.join_wait = 0x10u;
	if (boss->stage_3_boss.together != 0u)
	{
		boss_x = boss->x;
		boss_y = boss->y;
		partner = OBJECT(boss->stage_3_boss.partner);
		partner->x = boss_x;
		partner->y = boss_y;
		partner->z = 0x24u;
		partner->flags = 0x80u;
		stage_boss_set_state(partner, 0x1200u, 0x85u);
		leftover_y = 0x200u;
		stage_boss_knock_away(partner, 0x700u);
		stage_boss_move_on_screen(partner);
		partner->stage_3_boss.together = 0u;
		boss->stage_3_boss.together = 0u;
		stage_boss_set_state(boss, 0x1200u, 0x85u);
		leftover_y = 0x380u;
		stage_boss_knock_away(boss, 0x500u);
		boss->z = (boss->z & 0xFF00u) | 0x1u;
		stage_boss_move_on_screen(boss);
		return;
	}
	if (boss->vitality == 0u || boss->hit >= 0x12u)
	{
		stage_boss_set_state(boss, 0x1200u, 0x85u);
		leftover_y = 0x380u;
		stage_boss_knock_away(boss, 0x500u);
		boss->z = (boss->z & 0xFF00u) | 0x1u;
		stage_boss_move_on_screen(boss);
		return;
	}
	leftover_y = 0x1100u;
	stage_boss_set_state(boss, 0x1100u, 0x85u);
}

/* Walks to its partner */
void stage_3_boss_follow_partner(struct object *object)
{
	stage_3_boss_head_to_partner(object);
}

/* Walks to its partner; reaching it, the partner jumps onto it */
void stage_3_boss_reach_partner(struct object *object)
{
	uint16_t low_x = 0, low_y = 0;
	struct object *partner = NULL, *partner_2 = NULL;

	stage_3_boss_head_to_partner(object);
	partner = OBJECT(object->stage_3_boss.partner);
	low_x = object->x - 0xAu;
	if ((int16_t)partner->x <= (int16_t)low_x || (int16_t)(low_x + 0x14u) <= (int16_t)partner->x)
		return;
	low_y = object->y - 0xAu;
	if ((int16_t)partner->y <= (int16_t)low_y || (int16_t)(low_y + 0x14u) < (int16_t)partner->y)
		return;
	stage_boss_set_state(object, 0xB1Cu, 0x80u);
	partner_2 = OBJECT(object->stage_3_boss.partner);
	partner_2->z_speed = 0x700;
	partner_2->z = (partner_2->z & 0xFF00u) | 0x7u;
	partner_2->z_fraction = 0u;
	leftover_y = 0xC00u;
	stage_boss_set_state(partner_2, 0xC00u, 0x82u);
}

/* Turns and moves toward its partner */
void stage_3_boss_head_to_partner(struct object *object)
{
	uint8_t attributes = 0, heading = 0;
	uint16_t direction = 0;
	struct object *partner = NULL;
	uint16_t x_speed = 0;

	partner = OBJECT(object->stage_3_boss.partner);
	direction = vector_direction_to(object, partner);
	heading = (uint8_t)(direction >> 8);
	stage_3_boss_walk_speed(object, heading);
	attributes = object->attributes & 0xBFu;
	x_speed = object->x_speed;
	leftover_y = x_speed;
	if ((int16_t)x_speed < 0)
		attributes |= 0x40u;
	object->attributes = attributes;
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
	uint8_t wait = 0;

	wait = object->stage_3_boss.wait;
	object->stage_3_boss.wait = wait - 1u;
	if (wait != 1u)
		return;
	partner = OBJECT(object->stage_3_boss.partner);
	partner->stage_3_boss.phase = 0xDu;
	partner->stage_3_boss.wait = 0u;
	partner->animation = 0x87u;
	partner->x_speed = 0;
	partner->y_speed = 0;
	partner->z_speed = 0;
	partner->flags = 0xC0u;
	object->stage_3_boss.together = 1u;
	partner->stage_3_boss.together = 1u;
	stage_boss_set_hit_box(object, stage_3_bosses_joined_box_ADDRESS);
	stage_3_boss_start_together(object);
}

/* Whether its partner is still a boss standing (carry set) */
uint32_t stage_3_boss_partner_ready(struct object *object)
{
	struct object *partner = NULL;

	partner = OBJECT(object->stage_3_boss.partner);
	if ((uint8_t)partner->type != 0x3Eu || partner->flags == 0u || (int8_t)partner->stage_3_boss.phase >= 0x13)
		return 0u;
	return 1u;
}

/* Its hit box from the record in Y, the next ones for the first and the carrying one */
void stage_3_boss_set_hit_box(struct object *object, uint16_t boxes)
{
	if (object->stage_3_boss.second == 0u)
	{
		boxes += 4u;
		if (object->stage_3_boss.together != 0u)
			boxes += 4u;
	}
	stage_boss_set_hit_box(object, boxes);
}

/* Its speed by the rank, one table for each of the two */
void stage_3_boss_walk_speed(struct object *object, uint8_t direction)
{
	if (object->stage_3_boss.second == 0u)
	{
		stage_boss_walk_by_rank(object, stage_3_boss_walk_speeds_1_ADDRESS, direction);
		return;
	}
	stage_boss_walk_by_rank(object, stage_3_boss_walk_speeds_2_ADDRESS, direction);
}
