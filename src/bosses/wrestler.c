/**
 *    Name:        bosses/wrestler.c
 *    Description: stage 1's boss, the wrestler
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* The wrestler beaten (state FD), by its step: a wait, then it blinks out. */
void wrestler_beaten(struct object *object, uint8_t state)
{
	uint32_t action_high_bit = 0;
	uint8_t action_index = 0;

	action_index = object->action;
	action_high_bit = (action_index & 0x80u) != 0u;
	switch (action_index & 0x7Fu)
	{
	case WRESTLER_BEATEN_WAIT:
		wrestler_beaten_wait(object);
		return;
	case WRESTLER_BLINK_OUT:
		wrestler_blink_out(object, state, action_high_bit);
		return;
	}
}

/* The wrestler beaten: waits, then a palette flash and a sound. */
void wrestler_beaten_wait(struct object *object)
{
	if (--object->action_step != 0u)
		return;
	ram.palette_request_kind = PALETTE_REQUEST_EFFECT;
	vector_palette_request(0x20u);
	vector_queue_sound(SOUND_BOSS_CRIES);
	object->action++;
}

/* The wrestler beaten: blinks for 64 frames, then it and its partner are gone, the boss counts as beaten
   and the step goes on. */
void wrestler_blink_out(struct object *object, uint8_t state, uint32_t action_high_bit)
{
	uint8_t frame_bit = 0;
	struct object *partner_object = NULL;

	object->flags &= ~OBJECT_SHOWN;
	frame_bit = ram.frame_count & 1u;
	object->flags |= (frame_bit >> 2) | (frame_bit << 7) | (action_high_bit << 6);
	if (++object->action_step == 0x40u)
	{
		object->points |= POINTS_DUE | 1u;
		object->flags = OBJECT_FREE;
		partner_object = OBJECT(object->wrestler.partner);
		partner_object->flags = OBJECT_FREE;
		ram.boss_beaten = 1u;
		ram.step_phase++;
		ram.step_subphase = 1u;
		ram.step_countdown = state;
	}
}

/* The wrestler knocked down (state FE), by its step: falls, lies, gets up. */
void wrestler_knocked_down(struct object *object)
{
	switch (object->action & 0x7Fu)
	{
	case WRESTLER_FALL:
		wrestler_fall(object);
		return;
	case WRESTLER_LIE:
		wrestler_lie(object);
		return;
	case WRESTLER_GET_UP:
		wrestler_get_up(object);
		return;
	}
}

/* The wrestler knocked down: falls; landing with too little health it is beaten, else it lies. */
void wrestler_fall(struct object *object)
{
	uint32_t landed = 0;
	struct object *partner_object = NULL;

	landed = vector_apply_gravity(object);
	if (landed == 0u)
		return;
	object->x_speed = 0;
	object->y_speed = 0;
	if (object->vitality <= wrestler_beaten_health_by_players[ram.player_count - 1])
	{
		vector_queue_sound_unless_attract(SONG_BOSS_DEFEATED);
		object->flags = (object->flags & ~OBJECT_HITTABLE) | OBJECT_INVULNERABLE;
		partner_object = OBJECT(object->wrestler.partner);
		partner_object->z_speed = 0x100;
		wrestler_set_animation(object, 6u, &landed);
		object->points = OBJECT(object->hit_by)->shadow_player & ~SHADOW;
		object->action_step = 0x40u;
		object->vitality = 0u;
		object->state = WRESTLER_BEATEN;
		object->action = 0u;
		return;
	}
	wrestler_set_animation(object, 0xDu, &landed);
	object->action_step = 0x40u;
	object->action++;
}

/* The wrestler knocked down: lies for 64 frames, then starts getting up. */
void wrestler_lie(struct object *object)
{
	uint32_t animation_high_bit = 0;

	if (--object->action_step != 0u)
		return;
	wrestler_set_animation(object, 5u, &animation_high_bit);
	object->action++;
}

/* The wrestler knocked down: once up, stands and picks its target again. */
void wrestler_get_up(struct object *object)
{
	if ((object->animation_flags & ANIMATION_ENDED) == 0u)
		return;
	wrestler_stand(object);
	wrestler_pick_target(object);
}

/* The wrestler hit (state FF), by its step. */
void wrestler_flinch(struct object *object)
{
	switch (object->action & 0x7Fu)
	{
	case WRESTLER_FLINCH_WAIT:
		wrestler_flinch_wait(object);
		return;
	case WRESTLER_FLINCH_LAND:
		wrestler_flinch_land(object);
		return;
	}
}

/* The wrestler hit: waits for its flinch's animation to end. */
void wrestler_flinch_wait(struct object *object)
{
	if ((object->animation_flags & ANIMATION_ENDED) != 0u)
		object->action++;
}

/* The wrestler hit: once back on the floor, stands and picks its target again. */
void wrestler_flinch_land(struct object *object)
{
	if (vector_apply_gravity(object) == 0u)
		return;
	wrestler_stand(object);
	wrestler_pick_target(object);
}

/* The wrestler's entrance (state 0), by its step. */
void wrestler_entrance(struct object *object)
{
	switch (object->action & 0x7Fu)
	{
	case WRESTLER_PUT_IN:
		wrestler_put_in(object);
		return;
	case WRESTLER_ENTRANCE_DROP:
		wrestler_entrance_drop(object);
		return;
	case WRESTLER_ENTRANCE_POSE:
		wrestler_entrance_pose(object);
		return;
	case WRESTLER_ENTRANCE_STEP_OUT:
		wrestler_entrance_step_out(object);
		return;
	case WRESTLER_ENTRANCE_LAND:
		wrestler_entrance_land(object);
		return;
	case WRESTLER_ENTRANCE_STAND:
		wrestler_entrance_stand(object);
		return;
	case WRESTLER_ENTRANCE_SHOUT:
		wrestler_entrance_shout(object);
		return;
	case WRESTLER_ENTRANCE_END:
		wrestler_entrance_end(object);
		return;
	}
}

/* The wrestler's entrance: once the camera's flag from the stage record clears, drops it in from above
   with its partner object, sets its health and says a boss is in. */
void wrestler_put_in(struct object *object)
{
	uint32_t animation_high_bit = 0, slot_found = 0;
	struct object *partner_object = NULL;

	object->entrance_pending = 1u;
	if (ram.stage_scrolls_on != 0u)
		return;
	object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
	object->shadow_player = 1u;
	wrestler_set_animation(object, 0xEu, &animation_high_bit);
	wrestler_set_hit_box(object, 0u);
	object->x = 0xE0u;
	object->y = 0x82;
	object->z = 0x100u - ram.camera_y;
	object->z_speed = -0x100;
	object->vitality = 0xC0u;
	object->wrestler.last_health = 0xC0u;
	ram.boss_arrived++;
	vector_find_free_slot(2u, &partner_object, &slot_found);
	partner_object->flags = OBJECT_SHOWN;
	partner_object->animation_flags = ANIMATION_DRAW_NOW;
	partner_object->type = 0;
	partner_object->kind = KIND_POLICE_CAR_AND_DOORS;
	partner_object->animation = ANIMATION_RESTART | 0x11u;
	partner_object->x = 0xE0u;
	partner_object->y = 0x80;
	partner_object->z = 0x158u - ram.camera_y;
	partner_object->z_speed = -0x100;
	object->wrestler.partner = ADDRESS(partner_object);
	object->entrance_pending = 0u;
	ram.palette_request_kind = PALETTE_REQUEST_EFFECT;
	vector_palette_request(0x16u);
	ram.palette_request_kind = PALETTE_REQUEST_EFFECT;
	vector_palette_request(0x17u);
	object->action++;
}

/* The wrestler's entrance: the two fall until the partner is down, then hold. */
void wrestler_entrance_drop(struct object *object)
{
	struct object *partner_object = NULL;

	partner_object = OBJECT(object->wrestler.partner);
	if ((uint16_t)(partner_object->z + partner_object->y - ram.camera_y) <= 0x130u)
	{
		partner_object->z = 0x130u + ram.camera_y - partner_object->y;
		object->action_step = 0x20u;
		object->z_speed = 0;
		partner_object->z_speed = 0;
		object->action++;
	}
}

/* The wrestler's entrance: after a wait, a palette flash, a sound and a pose. */
void wrestler_entrance_pose(struct object *object)
{
	uint32_t animation_high_bit = 0;

	if (--object->action_step != 0u)
		return;
	ram.palette_request_kind = PALETTE_REQUEST_EFFECT;
	vector_palette_request(0xCu);
	vector_queue_sound(SOUND_BOSS_CRIES);
	wrestler_set_animation(object, 0xFu, &animation_high_bit);
	object->action_step = 0x40u;
	object->action++;
}

/* The wrestler's entrance: after the pose, steps out. */
void wrestler_entrance_step_out(struct object *object)
{
	uint32_t animation_high_bit = 0;

	if (--object->action_step != 0u)
		return;
	wrestler_set_animation(object, 4u, &animation_high_bit);
	object->y_speed = 0x100;
	object->action++;
}

/* The wrestler's entrance: lands with a thud, shaking the screen. */
void wrestler_entrance_land(struct object *object)
{
	uint32_t landed = 0;

	landed = vector_apply_gravity(object);
	if (landed == 0u)
		return;
	ram.palette_request_kind = PALETTE_REQUEST_EFFECT;
	vector_palette_request(0x21u);
	ram.palette_request_kind = PALETTE_REQUEST_EFFECT;
	vector_palette_request(0x26u);
	ram.screen_shake_on = 1u;
	vector_queue_sound(SOUND_HEAVY_THUD);
	object->y_speed = 0;
	wrestler_set_animation(object, 0xBu, &landed);
	object->action_step = 0x40u;
	object->action++;
}

/* The wrestler's entrance: stands up. */
void wrestler_entrance_stand(struct object *object)
{
	uint32_t animation_high_bit = 0;

	if (--object->action_step != 0u)
		return;
	wrestler_set_animation(object, 5u, &animation_high_bit);
	object->action++;
}

/* The wrestler's entrance: shouts with its taunt. */
void wrestler_entrance_shout(struct object *object)
{
	uint32_t animation_high_bit = 0;

	if ((object->animation_flags & ANIMATION_ENDED) == 0u)
		return;
	vector_queue_sound(VOICE_WRESTLER_SHOUTS);
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	wrestler_set_animation(object, 0xAu, &animation_high_bit);
	object->action_step = 0x40u;
	object->action++;
}

/* The wrestler's entrance: after the taunt, starts walking. */
void wrestler_entrance_end(struct object *object)
{
	if (--object->action_step == 0u)
	{
		object->action = 0u;
		object->state = WRESTLER_WALK;
	}
}

/* The wrestler walks toward its target at its speed by rank, until it reaches it. */
void wrestler_walk(struct object *object)
{
	uint32_t action_started = 0;

	action_started = wrestler_approach(object);
	if (action_started)
		return;
	wrestler_pick_target(object);
	if (object->animation != 0u)
		wrestler_set_animation(object, 1u, &action_started);
	wrestler_aim(object);
	vector_set_speed_by_direction(object, object->wrestler.side_direction, wrestler_speeds_by_rank[ram.rank >> 1]);
	wrestler_face_target(object);
}

/* The wrestler punches (state 2), by its step. */
void wrestler_punch(struct object *object)
{
	switch (object->action & 0x7Fu)
	{
	case WRESTLER_PUNCH_WIND_UP:
		wrestler_punch_wind_up(object);
		return;
	case WRESTLER_PUNCH_STRIKE:
		wrestler_punch_strike(object);
		return;
	case WRESTLER_PUNCH_RECOVER:
		wrestler_punch_recover(object);
		return;
	}
}

/* The wrestler punches: after a wait, winds up, not to be hurt meanwhile. */
void wrestler_punch_wind_up(struct object *object)
{
	uint32_t animation_high_bit = 0;

	if (object->action_step != 0u)
	{
		object->action_step--;
		return;
	}
	wrestler_set_animation(object, 2u, &animation_high_bit);
	object->flags |= OBJECT_INVULNERABLE;
	object->action++;
}

/* The wrestler punches: hits on the animation's marked frame. */
void wrestler_punch_strike(struct object *object)
{
	uint32_t animation_high_bit = 0;
	uint8_t own_box = 0;

	own_box = 0u;
	if ((object->animation_flags & ANIMATION_MARK) != 0u)
		own_box = 1u;
	wrestler_set_hit_box(object, own_box);
	if ((object->animation_flags & ANIMATION_ENDED) == 0u)
		return;
	wrestler_set_animation(object, 0u, &animation_high_bit);
	wrestler_set_hit_box(object, 0u);
	object->action_step = 0x10u;
	object->action++;
}

/* The wrestler punches: after 16 frames, stands and picks its target again. */
void wrestler_punch_recover(struct object *object)
{
	if (--object->action_step != 0u)
		return;
	wrestler_stand(object);
	wrestler_pick_target(object);
}

/* The wrestler guards (state 3). */
void wrestler_guard(struct object *object)
{
	switch (object->action & 0x7Fu)
	{
	case 0:
		break;
	}
	wrestler_guarding(object);
}

/* The wrestler guards for 64 frames, hitting back on the marked frame, then stands. */
void wrestler_guarding(struct object *object)
{
	uint8_t own_box = 0;

	if (--object->action_step == 0u)
	{
		wrestler_stand(object);
		wrestler_pick_target(object);
		return;
	}
	own_box = 0u;
	if ((object->animation_flags & ANIMATION_MARK) != 0u)
		own_box = 2u;
	wrestler_set_hit_box(object, own_box);
}

/* The wrestler jumps at a player (states 4 and 5), by its step. */
void wrestler_jump(struct object *object)
{
	switch (object->action & 0x7Fu)
	{
	case WRESTLER_JUMP_RISE:
		wrestler_jump_rise(object);
		return;
	case WRESTLER_JUMP_LAND:
		wrestler_jump_land(object);
		return;
	case WRESTLER_JUMP_RECOVER:
		wrestler_jump_recover(object);
		return;
	case WRESTLER_JUMP_END:
		wrestler_jump_end(object);
		return;
	}
}

/* The wrestler jumps: rises; at the top, turns to come down. */
void wrestler_jump_rise(struct object *object)
{
	uint32_t animation_high_bit = 0;

	vector_apply_gravity(object);
	if ((object->z_speed >> 8) != 0u)
		return;
	wrestler_set_animation(object, 9u, &animation_high_bit);
	object->action++;
}

/* The wrestler's jump ends: lands with a thud, shaking the screen and hitting around it. */
void wrestler_jump_land(struct object *object)
{
	if (vector_apply_gravity(object) == 0u)
		return;
	object->flags |= OBJECT_HITTABLE;
	ram.screen_shake_on = 1u;
	vector_queue_sound(SOUND_HEAVY_THUD);
	object->flags |= OBJECT_HITTABLE;
	wrestler_set_hit_box(object, 3u);
	object->x_speed = 0;
	object->action++;
}

/* The wrestler jumps: after landing, recovers. */
void wrestler_jump_recover(struct object *object)
{
	uint32_t animation_high_bit = 0;

	wrestler_set_hit_box(object, 0u);
	object->action_step = 0x30u;
	object->flags &= ~OBJECT_HITTABLE;
	if ((object->flags & OBJECT_WAS_HIT) == 0u)
	{
		wrestler_set_animation(object, 0xBu, &animation_high_bit);
		object->action++;
		return;
	}
	wrestler_set_animation(object, 0xCu, &animation_high_bit);
	object->action++;
}

/* The wrestler jumps: after 48 frames, walks again. */
void wrestler_jump_end(struct object *object)
{
	if (--object->action_step == 0u)
	{
		object->flags |= OBJECT_HITTABLE;
		object->state = WRESTLER_WALK;
		object->action = 0u;
		wrestler_pick_target(object);
	}
}

/* The wrestler with no target (state 6), by its step. */
void wrestler_idle(struct object *object)
{
	switch (object->action & 0x7Fu)
	{
	case WRESTLER_IDLE_LOOK:
		wrestler_idle_look(object);
		return;
	case WRESTLER_IDLE_END:
		wrestler_idle_end(object);
		return;
	}
}

/* The wrestler with no target: waits for a player; one there, taunts. */
void wrestler_idle_look(struct object *object)
{
	uint8_t ignored8 = 0;
	struct object *ignored_object = NULL;
	uint32_t player_found = 0;

	object->x_speed = 0;
	object->y_speed = 0;
	find_nearest_player(object, &ignored_object, ignored8, &ignored8, &player_found);
	if (player_found == 0u)
		return;
	object->flags |= OBJECT_HITTABLE;
	object->action_step = 0x60u;
	wrestler_set_animation(object, 0xAu, &player_found);
	object->action++;
}

/* The wrestler with no target: after the taunt, walks again. */
void wrestler_idle_end(struct object *object)
{
	if (--object->action_step == 0u)
	{
		object->state = WRESTLER_WALK;
		object->action = 0u;
		wrestler_pick_target(object);
	}
}

/* The wrestler waits while its target is down, then stands. */
void wrestler_wait_target_up(struct object *object)
{
	struct object *target_player = NULL;

	target_player = OBJECT(object->wrestler.target);
	if ((target_player->state & 0x80u) == 0u)
	{
		wrestler_stand(object);
		return;
	}
}

/* The wrestler: when hit, takes the hit. */
uint8_t wrestler_check_hit(struct object *object, uint8_t state)
{
	uint8_t state_or_hit = 0;

	state_or_hit = state;
	if ((object->flags & OBJECT_WAS_HIT) != 0u)
	{
		state_or_hit = object->hit;
		if (state_or_hit != 0u && (object->hit & 0x80u) == 0u)
			state_or_hit = wrestler_take_hit(object);
	}
	return state_or_hit;
}

/* The wrestler walking: when facing its target and within reach, decides how to attack (carry: it did). */
uint32_t wrestler_approach(struct object *object)
{
	struct object *object_2 = NULL;
	uint32_t attacking = 0;
	int16_t leap_speed = 0;

	object_2 = OBJECT(object->wrestler.target);
	if ((int16_t)object->x < (int16_t)object_2->x)
	{
		if ((object->attributes & OBJECT_FACES_LEFT) != 0u)
			return 0u;
	}
	else if ((object->attributes & OBJECT_FACES_LEFT) == 0u)
		return 0u;
	attacking = wrestler_within_reach(object, object_2);
	if (attacking == 0u)
		return attacking;
	object_2 = OBJECT(object->wrestler.target);
	if ((object_2->state & 0x80u) != 0u)
		return wrestler_go_idle(object);
	object->x_speed = 0;
	object->y_speed = 0;
	wrestler_face_target(object);
	object->action_step = 0u;
	if (wrestler_quick_attack_chances_by_players[ram.player_count - 1] <= ram.random_number && (uint8_t)(object->wrestler.last_health - object->vitality) < 0xCu)
	{
		object->state = WRESTLER_PUNCH;
		object->action = WRESTLER_JUMP_RISE;
		object->action_step = 0x20u;
		return 1u;
	}
	object->wrestler.last_health = object->vitality;
	attacking = wrestler_surrounded(object);
	if (attacking)
	{
		if (ram.random_number < wrestler_guard_chances_by_players[ram.player_count - 1])
		{
			object->flags |= OBJECT_INVULNERABLE;
			object->action_step = 0x40u;
			object->state = WRESTLER_GUARD;
			object->action = WRESTLER_JUMP_RISE;
			wrestler_set_animation(object, 8u, &attacking);
			wrestler_face_target(object);
			return 1u;
		}
	}
	ram.attack_roll = ram.random_number + ram.frame_count;
	if (wrestler_jump_chances_by_rank[ram.rank >> 1] <= ram.attack_roll)
	{
		object->state = WRESTLER_PUNCH;
		object->action = WRESTLER_JUMP_RISE;
		return 1u;
	}
	object->state = WRESTLER_JUMP;
	object->action = 0u;
	wrestler_set_animation(object, 7u, &attacking);
	wrestler_face_target(object);
	if ((object->attributes & OBJECT_FACES_LEFT) == 0u)
		leap_speed = 0x180;
	else
		leap_speed = -0x180;
	object->x_speed = leap_speed;
	object->y_speed = 0;
	object->z_speed = 0x700;
	object->flags = (object->flags & ~OBJECT_HITTABLE) | OBJECT_IN_AIR;
	return 1u;
}

/* The wrestler: keeps its target a while, then takes the nearest player; with none present, goes idle. */
void wrestler_pick_target(struct object *object)
{
	uint8_t ignored8 = 0;
	uint32_t player_found = 0;
	struct object *target_player = NULL, *nearest = NULL;

	find_nearest_player(object, &nearest, ignored8, &ignored8, &player_found);
	if (player_found == 0u)
	{
		wrestler_go_idle(object);
		return;
	}
	target_player = OBJECT(object->wrestler.target);
	if (target_player->flags == OBJECT_FREE || (target_player->state & 0x80u) != 0u || object->wrestler.target_wait == 0u)
	{
		object->wrestler.target_wait = 0x40u;
		object->wrestler.target = ADDRESS(nearest);
		return;
	}
	object->wrestler.target_wait--;
}

/* The wrestler takes the direction to the side of its target and the direction to the target itself. */
void wrestler_aim(struct object *object)
{
	uint8_t side_offset = 0;
	struct object *target_player = NULL;

	target_player = OBJECT(object->wrestler.target);
	if ((int16_t)target_player->x < (int16_t)object->x)
		side_offset = 0x20u;
	else
		side_offset = 0xE0u;
	object->wrestler.side_direction = vector_direction_to_offset(object, target_player, side_offset);
	object->wrestler.direction = vector_direction_to(object, target_player);
}

/* The wrestler: turns to face its target. */
void wrestler_face_target(struct object *object)
{
	if (object->wrestler.direction >= 0x40u && object->wrestler.direction < 0xC0u)
	{
		object->attributes |= OBJECT_FACES_LEFT;
		return;
	}
	object->attributes &= ~OBJECT_FACES_LEFT;
}

/* The wrestler: sets the given animation (wrestler_animations). */
void wrestler_set_animation(struct object *object, uint8_t animation_number, uint32_t *p_animation_high_bit)
{
	uint8_t new_kind = 0;

	new_kind = wrestler_animations[animation_number & 0x7Fu].kind;
	object->animation = wrestler_animations[animation_number & 0x7Fu].animation | ANIMATION_RESTART;
	object->kind = new_kind;
	*p_animation_high_bit = (animation_number & 0x80u) != 0u;
}

/* The wrestler: sets the given hit box (wrestler_hit_boxes). */
void wrestler_set_hit_box(struct object *object, uint8_t box_number)
{
	const struct hit_box *box_record = NULL;

	box_record = &wrestler_hit_boxes[box_number];
	object->damage = box_record->damage;
	object->attack = box_record->attack;
	object->box_width = box_record->box_width;
	object->box_depth = box_record->box_depth;
	object->box_height = box_record->box_height;
	object->box_dx = box_record->box_dx;
	object->box_dy = box_record->box_dy;
	object->box_dz = box_record->box_dz;
}

/* The wrestler: stops it at the edges of its fighting area. */
void wrestler_keep_in_area(struct object *object)
{
	int16_t next_stage_x = 0;
	uint32_t moved_x = 0, moved_stage_x = 0;

	moved_x = ((object->x << 8) | object->x_fraction) + object->x_speed;
	ram.area_next_x = moved_x >> 8;
	ram.area_next_x_fraction = moved_x;
	moved_stage_x = moved_x + ((ram.camera_x << 8) | ram.camera_x_fraction);
	ram.area_next_stage_x_low = moved_stage_x;
	next_stage_x = moved_stage_x >> 8;
	if (next_stage_x <= 0x57F || next_stage_x >= 0x69F)
		object->x_speed = 0;
}

/* The wrestler: whether the given object is within its reach (carry). */
uint32_t wrestler_within_reach(struct object *object, struct object *object_2)
{
	int16_t distance = 0;

	distance = object->x - object_2->x;
	if ((int16_t)(distance < 0 ? -distance : distance) <= 0x40)
	{
		distance = object->y - object_2->y;
		if ((int16_t)(distance < 0 ? -distance : distance) <= 4)
			return 1u;
	}
	return 0u;
}

/* The wrestler: whether it should guard: alone with one player, or with two or more players within reach
   (carry). */
uint32_t wrestler_surrounded(struct object *object)
{
	struct object *object_2 = NULL;
	uint8_t players_in_reach = 0, slots_left = 0;

	if (ram.player_count == 1u)
		return 1u;
	object_2 = OBJECT_NUMBER(0);
	players_in_reach = 0u;
	for (slots_left = 4u; slots_left != 0u; slots_left--)
	{
		if (object_2->flags != OBJECT_FREE && (object_2->state & 0x80u) == 0u)
		{
			if (wrestler_within_reach(object, object_2))
				players_in_reach++;
		}
		object_2 = AFTER(object_2, 2);
	}
	if (players_in_reach < 2u)
		return 0u;
	return 1u;
}

/* The wrestler stands and goes back to walking. */
void wrestler_stand(struct object *object)
{
	uint32_t animation_high_bit = 0;

	wrestler_set_animation(object, 1u, &animation_high_bit);
	object->flags = (object->flags | OBJECT_HITTABLE) & ~OBJECT_INVULNERABLE;
	wrestler_set_hit_box(object, 0u);
	object->state = WRESTLER_WALK;
	object->action = 0u;
	object->action_step = 0u;
}

/* The wrestler has no target left: laughs and waits. */
uint32_t wrestler_go_idle(struct object *object)
{
	uint32_t animation_high_bit = 0;

	vector_queue_sound(SOUND_BOSS_IDLE);
	object->state = WRESTLER_IDLE;
	object->action = 0u;
	wrestler_set_animation(object, 1u, &animation_high_bit);
	object->flags &= ~OBJECT_HITTABLE;
	return animation_high_bit;
}

/* The wrestler takes a hit: flashes; with no health left or on a heavy hit (or every fifth) it is
   knocked down, else it flinches. */
uint8_t wrestler_take_hit(struct object *object)
{
	uint32_t animation_high_bit = 0;
	struct object *striker = NULL;

	striker = OBJECT(object->hit_by);
	striker->player.blow_landed = 1;
	striker->player.object_hit = ADDRESS(object);
	object->flags &= ~(OBJECT_HITTABLE | OBJECT_INVULNERABLE);
	object->x_speed = 0;
	object->y_speed = 0;
	object->z_speed = 0;
	ram.palette_request_kind = PALETTE_REQUEST_EFFECT;
	vector_palette_request(2u);
	vector_queue_sound(SOUND_BOSS_HIT);
	wrestler_set_hit_box(object, 0u);
	if (object->vitality == 0u)
		vector_queue_sound_unless_attract(SOUND_BOSS_HIT);
	else
	{
		if (object->hit != HIT_SEND_FLYING && object->wrestler.hits != 4u)
		{
			object->wrestler.hits++;
			wrestler_set_animation(object, 3u, &animation_high_bit);
			object->state = WRESTLER_FLINCH;
			object->action = WRESTLER_FALL;
			return object->animation;
		}
		vector_queue_sound(SOUND_WRESTLER_HURT);
	}
	object->wrestler.hits = 0u;
	wrestler_set_animation(object, 4u, &animation_high_bit);
	object->state = WRESTLER_KNOCKED_DOWN;
	object->action = 0u;
	object->y_speed = 0;
	object->z_speed = 0x400;
	if (object->wrestler.direction < 0x40u || object->wrestler.direction >= 0xC0u)
	{
		object->x_speed = -0x300;
		return 0u;
	}
	object->x_speed = 0x300;
	return 0u;
}
