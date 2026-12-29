/**
 *    Name:        objects/marge_cloud.c
 *    Description: stage 6's objects of type F9 (kind B9)
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Runs an F9 object by its state, removing it off the screen's left */
void marge_cloud(struct object *object)
{
	uint16_t states = 0;
	uint8_t phase = 0;
	uint16_t screen_x = 0;

	screen_x = object->x;
	if ((int16_t)screen_x < PAST_LEFT(0))
	{
		object->flags = 0u;
		return;
	}
	phase = object->marge_cloud.phase;
	states = bank_1e_states_ADDRESS;
	switch ((int8_t)(uint8_t)((uint32_t)phase << 1))
	{
	case 0:
		leftover_y = states;
		marge_cloud_start(object);
		return;
	case 2:
		leftover_y = states;
		marge_cloud_wait_for_player(object);
		return;
	case 4:
	case 28:
		leftover_y = states;
		marge_cloud_wander(object);
		return;
	case 6:
		leftover_y = states;
		marge_cloud_appear(object);
		return;
	case 8:
	case 10:
		marge_cloud_wait(object);
		return;
	case 12:
		marge_cloud_look(object);
		return;
	case 14:
		marge_cloud_windup(object);
		return;
	case 16:
		marge_cloud_attack(object);
		return;
	case 18:
		marge_cloud_idle(object);
		return;
	case 20:
		marge_cloud_act(object);
		return;
	case 22:
		leftover_y = states;
		marge_cloud_leave(object);
		return;
	case 24:
		leftover_y = states;
		marge_cloud_flinch(object);
		return;
	case 26:
		leftover_y = states;
		marge_cloud_vanish(object);
		return;
	}
}

/* Its state B with that state's wait and animation */
void marge_cloud_set_state(struct object *object, uint8_t new_phase)
{
	uint8_t animation = 0, phase = 0;
	uint16_t state_start = 0;
	uint16_t wait = 0;

	phase = (uint8_t)new_phase;
	state_start = marge_cloud_state_starts_ADDRESS;
	object->marge_cloud.phase = phase;
	wait = (((uint32_t)STATE_START(state_start + (phase & 0x7Fu) * 0x2u)->wait << 8u) | STATE_START(state_start + (phase & 0x7Fu) * 0x2u)->animation);
	animation = (uint8_t)wait;
	object->marge_cloud.wait = ((wait & ~0xFFu) | animation) >> 8;
	object->animation = animation;
	leftover_y = state_start;
}

/* Sets it up: kind, health, where it wanders to */
void marge_cloud_start(struct object *object)
{
	uint16_t camera_position = 0, camera_ahead = 0, screen_x = 0, wander_end = 0;

	object->kind = 0xB9u;
	object->enemy_class = -1;
	object->entrance_pending = 0xFFu;
	object->vitality = 8u;
	camera_position = ram.camera_x;
	camera_ahead = camera_position + 0x60u;
	screen_x = object->x;
	wander_end = camera_ahead + screen_x;
	object->marge_cloud.wander_x = wander_end;
	object->marge_cloud.phase = 1u;
}

/* Waits hidden for a player to come near, then shows itself */
void marge_cloud_wait_for_player(struct object *object)
{
	struct object *ignored_object = NULL;
	uint32_t player_near = 0;
	uint8_t new_phase = 0;
	uint16_t ignored16 = 0, ignored16_2 = 0;

	ram.reach_x = 0x30;
	ram.reach_y = 0x10;
	stage_boss_find_near_player(object, &ignored_object, &ignored16_2, &player_near);
	if (player_near)
	{
		object->flags = 0x80u;
		new_phase = 2u;
		marge_cloud_set_state(object, new_phase);
		return;
	}
}

/* Moves about, then with a sound starts its appearance */
void marge_cloud_wander(struct object *object)
{
	uint32_t negative = 0;
	uint8_t floor_value = 0, new_phase = 0;
	uint16_t command = 0, floor_cell = 0;
	uint8_t wait = 0;
	uint16_t camera_position = 0, screen_x = 0, world_x = 0, wander_x = 0;

	camera_position = ram.camera_x;
	screen_x = object->x;
	world_x = camera_position + screen_x;
	wander_x = object->marge_cloud.wander_x;
	if ((int16_t)wander_x < (int16_t)world_x)
		object->x_speed = 0;
	vector_floor_ahead(object, &floor_cell, &negative);
	floor_value = (uint8_t)(floor_cell >> 8);
	if ((uint8_t)(floor_value + 1u) == 0u)
	{
		object->x_speed = 0;
		object->y_speed = 0;
	}
	wait = object->marge_cloud.wait;
	object->marge_cloud.wait = wait - 1u;
	if (wait != 1u)
		return;
	object->flags = 0x80u;
	command = 0xE00u;
	vector_queue_sound(command);
	object->marge_cloud.actions = 0u;
	object->x_speed = 0;
	object->y_speed = 0;
	new_phase = 3u;
	marge_cloud_set_state(object, new_phase);
}

/* At its animation's end takes its hit box */
void marge_cloud_appear(struct object *object)
{
	uint8_t new_phase = 0;
	uint16_t box = 0;
	uint8_t animation_flags = 0;

	animation_flags = object->animation_flags;
	if ((animation_flags & 1u) == 0u)
		return;
	object->flags |= 0x40u;
	new_phase = 4u;
	marge_cloud_set_state(object, new_phase);
	box = marge_cloud_box_ADDRESS;
	stage_boss_set_hit_box(object, box);
}

/* Waits for its turn (by its x and the frame count), then acts with a sound */
void marge_cloud_idle(struct object *object)
{
	uint8_t new_phase = 0;
	uint16_t command = 0;
	uint8_t frame_phase = 0;
	uint8_t x_low = 0, attributes = 0, actions = 0;

	frame_phase = ((((uint32_t)(uint8_t)ram.frame_count << 1) << 1) << 1) & 0x78u;
	x_low = (uint8_t)object->x;
	if (((x_low - 0x40u) & 0x78u) != frame_phase)
	{
		marge_cloud_check_hit(object);
		return;
	}
	attributes = object->attributes;
	object->attributes = attributes & 0xBFu;
	new_phase = 0xAu;
	marge_cloud_set_state(object, new_phase);
	command = 0x2A01u;
	vector_queue_sound(command);
	actions = object->marge_cloud.actions;
	object->marge_cloud.actions = actions + 1u;
	marge_cloud_check_hit(object);
}

/* Its action's animation, then it looks for a player */
void marge_cloud_act(struct object *object)
{
	uint8_t animation_flags = 0;

	animation_flags = object->animation_flags;
	if (animation_flags & 1u)
	{
		marge_cloud_start_look(object);
		return;
	}
	marge_cloud_check_hit(object);
}

/* Waits, then looks for a player */
void marge_cloud_wait(struct object *object)
{
	uint8_t wait = 0;

	wait = object->marge_cloud.wait;
	object->marge_cloud.wait = wait - 1u;
	if (wait != 1u)
	{
		marge_cloud_check_hit(object);
		return;
	}
	marge_cloud_start_look(object);
}

/* Takes the looking state */
void marge_cloud_start_look(struct object *object)
{
	uint8_t new_phase = 0;

	new_phase = 6u;
	marge_cloud_set_state(object, new_phase);
	object->flags |= 0x40u;
	marge_cloud_check_leave(object);
}

/* Looks for a player in reach to attack, else idles */
void marge_cloud_look(struct object *object)
{
	struct object *ignored_object = NULL;
	uint32_t player_near = 0;
	uint8_t new_phase = 0;
	uint16_t ignored16 = 0, ignored16_2 = 0;
	uint8_t wait = 0;

	ram.reach_x = 0x40;
	ram.reach_y = 0x10;
	stage_boss_find_near_player(object, &ignored_object, &ignored16_2, &player_near);
	if (player_near)
	{
		new_phase = 7u;
		marge_cloud_set_state(object, new_phase);
		if ((ram.random_number & 3u) == 0u)
			object->marge_cloud.wait = 1u;
		marge_cloud_check_leave(object);
		return;
	}
	wait = object->marge_cloud.wait;
	object->marge_cloud.wait = wait - 1u;
	if (wait != 1u)
	{
		marge_cloud_check_leave(object);
		return;
	}
	marge_cloud_start_idle(object);
}

/* Takes the idle state */
void marge_cloud_start_idle(struct object *object)
{
	uint8_t new_phase = 0;

	new_phase = 9u;
	marge_cloud_set_state(object, new_phase);
	marge_cloud_check_hit(object);
}

/* Winds up its attack at the nearest player */
void marge_cloud_windup(struct object *object)
{
	uint8_t new_phase = 0;
	uint16_t box = 0, command = 0;
	uint8_t wait = 0, actions = 0;

	wait = object->marge_cloud.wait;
	object->marge_cloud.wait = wait - 1u;
	if (wait != 1u)
	{
		marge_cloud_check_hit(object);
		return;
	}
	command = 0x1C00u;
	vector_queue_sound(command);
	stage_boss_shield(object);
	new_phase = 8u;
	marge_cloud_set_state(object, new_phase);
	box = marge_cloud_windup_box_ADDRESS;
	stage_boss_set_hit_box(object, box);
	stage_boss_face_nearest_player(object);
	actions = object->marge_cloud.actions;
	object->marge_cloud.actions = actions + 1u;
	marge_cloud_check_hit(object);
}

/* Its attack's damage on the attack frames */
void marge_cloud_attack(struct object *object)
{
	uint32_t animation_ended = 0;
	uint8_t new_phase = 0, new_phase_2 = 0;
	uint16_t box = 0, damage = 0;

	damage = 0x401u;
	animation_ended = stage_boss_attack_frame(object, damage);
	if (animation_ended == 0u)
	{
		marge_cloud_check_hit(object);
		return;
	}
	object->damage = 0u;
	object->attack = 0u;
	new_phase = 5u;
	new_phase_2 = new_phase;
	marge_cloud_set_state(object, new_phase_2);
	box = marge_cloud_box_ADDRESS;
	stage_boss_set_hit_box(object, box);
}

/* Idles when a player is down; leaves after 3 actions */
void marge_cloud_check_leave(struct object *object)
{
	uint32_t player_down = 0;
	uint8_t new_phase = 0;
	uint16_t command = 0;
	uint8_t actions = 0;

	player_down = stage_boss_any_player_down();
	if (player_down)
	{
		marge_cloud_start_idle(object);
		return;
	}
	actions = object->marge_cloud.actions;
	if (actions <= 3u)
	{
		marge_cloud_check_hit(object);
		return;
	}
	command = 0x1900u;
	vector_queue_sound(command);
	new_phase = 0xBu;
	marge_cloud_set_state(object, new_phase);
	stage_boss_shield(object);
	marge_cloud_check_hit(object);
}

/* Its hits: a flinch, or beaten */
void marge_cloud_check_hit(struct object *object)
{
	uint32_t not_hit = 0, beaten = 0;
	uint8_t new_phase = 0;
	uint16_t command = 0, health_limits = 0;
	struct object *ignored16 = OBJECT(0u);

	leftover_y = 0x7FA1u;
	health_limits = 0x7FA1u;
	stage_boss_check_hit(object, health_limits, &ignored16, &not_hit, &beaten);
	if (not_hit)
		return;
	if (beaten == 0u)
	{
		new_phase = 0xCu;
		marge_cloud_set_state(object, new_phase);
		return;
	}
	command = 0x1000u;
	vector_queue_sound(command);
	new_phase = 0xDu;
	marge_cloud_set_state(object, new_phase);
}

/* Flinches, then looks for a player */
void marge_cloud_flinch(struct object *object)
{
	uint8_t animation_flags = 0;

	animation_flags = object->animation_flags;
	if (animation_flags & 1u)
	{
		marge_cloud_start_look(object);
		return;
	}
}

/* Beaten: gone at its animation's end, its score awarded */
void marge_cloud_vanish(struct object *object)
{
	uint8_t animation_flags = 0;

	animation_flags = object->animation_flags;
	if ((animation_flags & 1u) == 0u)
		return;
	object->flags = 0u;
	stage_boss_award_score(object);
}

/* Leaves toward a random player, unhurtable */
void marge_cloud_leave(struct object *object)
{
	uint8_t angle = 0, new_phase = 0;
	uint16_t direction = 0, heading = 0;
	struct object *target_player = NULL;
	uint8_t animation_flags = 0;

	animation_flags = object->animation_flags;
	if ((animation_flags & 1u) == 0u)
		return;
	target_player = stage_boss_pick_random_player();
	direction = vector_direction_to(object, target_player);
	angle = (uint8_t)(direction >> 8);
	heading = ((uint32_t)angle << 8) | 0x60u;
	vector_set_speed_by_direction(object, heading);
	object->flags = 4u;
	new_phase = 0xEu;
	marge_cloud_set_state(object, new_phase);
}
