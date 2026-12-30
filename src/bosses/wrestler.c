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
	uint8_t action_index = object->action;

	switch (action_index & 0x7F)
	{
	case WRESTLER_BEATEN_WAIT:
		wrestler_beaten_wait(object);
		return;
	case WRESTLER_BLINK_OUT:
		wrestler_blink_out(object, state, (action_index & 0x80) != 0);
		return;
	}
}

/* After a wait, a palette flash and the boss's cry. True until then. */
static bool wrestler_wait_to_cry(struct object *object, uint16_t palette_effect)
{
	if (--object->action_step != 0)
		return true;
	ram.palette_request_kind = PALETTE_REQUEST_EFFECT;
	vector_palette_request(palette_effect);
	vector_queue_sound(SOUND_BOSS_CRIES);
	return false;
}

/* The wrestler beaten: waits, then a palette flash and a sound. */
void wrestler_beaten_wait(struct object *object)
{
	if (wrestler_wait_to_cry(object, 32))
		return;
	object->action++;
}

/* The wrestler beaten: blinks for 64 frames, then it and its partner are gone, the boss counts as beaten
   and the step goes on. */
void wrestler_blink_out(struct object *object, uint8_t state, bool action_high_bit)
{
	object->flags &= ~OBJECT_SHOWN;
	uint8_t frame_bit = ram.frame_count & 1;
	object->flags |= (frame_bit >> 2) | (frame_bit << 7) | (action_high_bit << 6);
	if (++object->action_step == 64)
	{
		object->points |= POINTS_DUE | 1;
		object->flags = OBJECT_FREE;
		wrestler_partner_of(object)->flags = OBJECT_FREE;
		ram.boss_beaten = true;
		ram.step_phase++;
		ram.step_subphase = 1;
		ram.step_countdown = state;
	}
}

/* The wrestler knocked down (state FE), by its step: falls, lies, gets up. */
void wrestler_knocked_down(struct object *object)
{
	switch (object->action & 0x7F)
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
	if (!vector_apply_gravity(object))
		return;
	object->x_speed = 0;
	object->y_speed = 0;
	if (object->vitality <= wrestler_beaten_health_by_players[ram.player_count - 1])
	{
		vector_queue_sound_unless_attract(SONG_BOSS_DEFEATED);
		object->flags = (object->flags & ~OBJECT_HITTABLE) | OBJECT_INVULNERABLE;
		wrestler_partner_of(object)->z_speed = PIXELS(1);
		wrestler_set_animation(object, 6);
		object->points = hitter_of(object)->shadow_player & ~SHADOW;
		object->action_step = 64;
		object->vitality = 0;
		object->state = WRESTLER_BEATEN;
		object->action = 0;
		return;
	}
	wrestler_set_animation(object, 13);
	object->action_step = 64;
	object->action++;
}

/* The wrestler knocked down: lies for 64 frames, then starts getting up. */
void wrestler_lie(struct object *object)
{
	if (--object->action_step != 0)
		return;
	wrestler_set_animation(object, 5);
	object->action++;
}

/* The wrestler knocked down: once up, stands and picks its target again. */
void wrestler_get_up(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_ENDED))
		return;
	wrestler_stand(object);
	wrestler_pick_target(object);
}

/* The wrestler hit (state FF), by its step. */
void wrestler_flinch(struct object *object)
{
	switch (object->action & 0x7F)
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
	if (object->animation_flags & ANIMATION_ENDED)
		object->action++;
}

/* The wrestler hit: once back on the floor, stands and picks its target again. */
void wrestler_flinch_land(struct object *object)
{
	if (!vector_apply_gravity(object))
		return;
	wrestler_stand(object);
	wrestler_pick_target(object);
}

/* The wrestler's entrance (state 0), by its step. */
void wrestler_entrance(struct object *object)
{
	switch (object->action & 0x7F)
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
	object->entrance_pending = 1;
	if (ram.stage_scrolls_on)
		return;
	object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
	object->shadow_player = 1;
	wrestler_set_animation(object, 14);
	wrestler_set_hit_box(object, 0);
	object->x = 224;
	object->y = 130;
	object->z = 256 - ram.camera_y;
	object->z_speed = -PIXELS(1);
	object->vitality = 192;
	object->wrestler.last_health = 192;
	ram.boss_arrived++;
	struct object *partner_object;
	vector_find_free_slot(2, &partner_object);
	partner_object->flags = OBJECT_SHOWN;
	partner_object->animation_flags = ANIMATION_DRAW_NOW;
	partner_object->type = 0;
	partner_object->kind = KIND_POLICE_CAR_AND_DOORS;
	partner_object->animation = ANIMATION_RESTART | 17;
	partner_object->x = 224;
	partner_object->y = 128;
	partner_object->z = 344 - ram.camera_y;
	partner_object->z_speed = -PIXELS(1);
	set_wrestler_partner(object, partner_object);
	object->entrance_pending = 0;
	ram.palette_request_kind = PALETTE_REQUEST_EFFECT;
	vector_palette_request(22);
	ram.palette_request_kind = PALETTE_REQUEST_EFFECT;
	vector_palette_request(23);
	object->action++;
}

/* The wrestler's entrance: the two fall until the partner is down, then hold. */
void wrestler_entrance_drop(struct object *object)
{
	struct object *partner_object = wrestler_partner_of(object);

	if ((uint16_t)(partner_object->z + partner_object->y - ram.camera_y) <= 304)
	{
		partner_object->z = 304 + ram.camera_y - partner_object->y;
		object->action_step = 32;
		object->z_speed = 0;
		partner_object->z_speed = 0;
		object->action++;
	}
}

/* The wrestler's entrance: after a wait, a palette flash, a sound and a pose. */
void wrestler_entrance_pose(struct object *object)
{
	if (wrestler_wait_to_cry(object, 12))
		return;
	wrestler_set_animation(object, 15);
	object->action_step = 64;
	object->action++;
}

/* The wrestler's entrance: after the pose, steps out. */
void wrestler_entrance_step_out(struct object *object)
{
	if (--object->action_step != 0)
		return;
	wrestler_set_animation(object, 4);
	object->y_speed = PIXELS(1);
	object->action++;
}

/* The wrestler's entrance: lands with a thud, shaking the screen. */
void wrestler_entrance_land(struct object *object)
{
	if (!vector_apply_gravity(object))
		return;
	ram.palette_request_kind = PALETTE_REQUEST_EFFECT;
	vector_palette_request(33);
	ram.palette_request_kind = PALETTE_REQUEST_EFFECT;
	vector_palette_request(38);
	ram.screen_shake_on = 1;
	vector_queue_sound(SOUND_HEAVY_THUD);
	object->y_speed = 0;
	wrestler_set_animation(object, 11);
	object->action_step = 64;
	object->action++;
}

/* The wrestler's entrance: stands up. */
void wrestler_entrance_stand(struct object *object)
{
	if (--object->action_step != 0)
		return;
	wrestler_set_animation(object, 5);
	object->action++;
}

/* The wrestler's entrance: shouts with its taunt. */
void wrestler_entrance_shout(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_ENDED))
		return;
	vector_queue_sound(VOICE_WRESTLER_SHOUTS);
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	wrestler_set_animation(object, 10);
	object->action_step = 64;
	object->action++;
}

/* The wrestler's entrance: after the taunt, starts walking. */
void wrestler_entrance_end(struct object *object)
{
	if (--object->action_step == 0)
	{
		object->action = 0;
		object->state = WRESTLER_WALK;
	}
}

/* The wrestler walks toward its target at its speed by rank, until it reaches it. */
void wrestler_walk(struct object *object)
{
	if (wrestler_approach(object))
		return;
	wrestler_pick_target(object);
	if (object->animation != 0)
		wrestler_set_animation(object, 1);
	wrestler_aim(object);
	vector_set_speed_by_direction(object, object->wrestler.side_direction, wrestler_speeds_by_rank[ram.rank >> 1]);
	wrestler_face_target(object);
}

/* The wrestler punches (state 2), by its step. */
void wrestler_punch(struct object *object)
{
	switch (object->action & 0x7F)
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
	if (object->action_step != 0)
	{
		object->action_step--;
		return;
	}
	wrestler_set_animation(object, 2);
	object->flags |= OBJECT_INVULNERABLE;
	object->action++;
}

/* The wrestler punches: hits on the animation's marked frame. */
void wrestler_punch_strike(struct object *object)
{
	uint8_t own_box = 0;

	if (object->animation_flags & ANIMATION_MARK)
		own_box = 1;
	wrestler_set_hit_box(object, own_box);
	if (!(object->animation_flags & ANIMATION_ENDED))
		return;
	wrestler_set_animation(object, 0);
	wrestler_set_hit_box(object, 0);
	object->action_step = 16;
	object->action++;
}

/* The wrestler punches: after 16 frames, stands and picks its target again. */
void wrestler_punch_recover(struct object *object)
{
	if (--object->action_step != 0)
		return;
	wrestler_stand(object);
	wrestler_pick_target(object);
}

/* The wrestler guards (state 3). */
void wrestler_guard(struct object *object)
{
	switch (object->action & 0x7F)
	{
	case 0:
		break;
	}
	wrestler_guarding(object);
}

/* The wrestler guards for 64 frames, hitting back on the marked frame, then stands. */
void wrestler_guarding(struct object *object)
{
	if (--object->action_step == 0)
	{
		wrestler_stand(object);
		wrestler_pick_target(object);
		return;
	}
	uint8_t own_box = 0;
	if (object->animation_flags & ANIMATION_MARK)
		own_box = 2;
	wrestler_set_hit_box(object, own_box);
}

/* The wrestler jumps at a player (states 4 and 5), by its step. */
void wrestler_jump(struct object *object)
{
	switch (object->action & 0x7F)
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
	vector_apply_gravity(object);
	if ((object->z_speed >> 8) != 0)
		return;
	wrestler_set_animation(object, 9);
	object->action++;
}

/* The wrestler's jump ends: lands with a thud, shaking the screen and hitting around it. */
void wrestler_jump_land(struct object *object)
{
	if (!vector_apply_gravity(object))
		return;
	object->flags |= OBJECT_HITTABLE;
	ram.screen_shake_on = 1;
	vector_queue_sound(SOUND_HEAVY_THUD);
	object->flags |= OBJECT_HITTABLE;
	wrestler_set_hit_box(object, 3);
	object->x_speed = 0;
	object->action++;
}

/* The wrestler jumps: after landing, recovers. */
void wrestler_jump_recover(struct object *object)
{
	wrestler_set_hit_box(object, 0);
	object->action_step = 48;
	object->flags &= ~OBJECT_HITTABLE;
	if (!(object->flags & OBJECT_WAS_HIT))
		wrestler_set_animation(object, 11);
	else
		wrestler_set_animation(object, 12);
	object->action++;
}

/* The wrestler jumps: after 48 frames, walks again. */
void wrestler_jump_end(struct object *object)
{
	if (--object->action_step == 0)
	{
		object->flags |= OBJECT_HITTABLE;
		object->state = WRESTLER_WALK;
		object->action = 0;
		wrestler_pick_target(object);
	}
}

/* The wrestler with no target (state 6), by its step. */
void wrestler_idle(struct object *object)
{
	switch (object->action & 0x7F)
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
	object->x_speed = 0;
	object->y_speed = 0;
	uint8_t ignored_distance_low = 0;
	if (!find_nearest_player(object, &ignored_distance_low))
		return;
	object->flags |= OBJECT_HITTABLE;
	object->action_step = 96;
	wrestler_set_animation(object, 10);
	object->action++;
}

/* The wrestler with no target: after the taunt, walks again. */
void wrestler_idle_end(struct object *object)
{
	if (--object->action_step == 0)
	{
		object->state = WRESTLER_WALK;
		object->action = 0;
		wrestler_pick_target(object);
	}
}

/* The wrestler waits while its target is down, then stands. */
void wrestler_wait_target_up(struct object *object)
{
	if (!(wrestler_target_of(object)->state & 0x80))
		wrestler_stand(object);
}

/* The wrestler: when hit, takes the hit. */
uint8_t wrestler_check_hit(struct object *object, uint8_t state)
{
	uint8_t state_or_hit = state;

	if (object->flags & OBJECT_WAS_HIT)
	{
		state_or_hit = object->hit;
		if (state_or_hit != 0 && !(object->hit & 0x80))
			state_or_hit = wrestler_take_hit(object);
	}
	return state_or_hit;
}

/* Leaps the way it faces. Gives 1: it walks no more. */
static bool wrestler_start_leap(struct object *object)
{
	object->state = WRESTLER_JUMP;
	object->action = 0;
	wrestler_set_animation(object, 7);
	wrestler_face_target(object);
	int16_t leap_speed;
	if (!(object->attributes & OBJECT_FACES_LEFT))
		leap_speed = PIXELS(3) / 2;
	else
		leap_speed = -PIXELS(3) / 2;
	object->x_speed = leap_speed;
	object->y_speed = 0;
	object->z_speed = PIXELS(7);
	object->flags = (object->flags & ~OBJECT_HITTABLE) | OBJECT_IN_AIR;
	return true;
}

/* The wrestler walking: when facing its target and within reach, decides how to attack (true: it did). */
bool wrestler_approach(struct object *object)
{
	struct object *object_2 = wrestler_target_of(object);

	if ((int16_t)object->x < (int16_t)object_2->x)
	{
		if (object->attributes & OBJECT_FACES_LEFT)
			return false;
	}
	else if (!(object->attributes & OBJECT_FACES_LEFT))
		return false;
	if (!wrestler_within_reach(object, object_2))
		return false;
	if (wrestler_target_of(object)->state & 0x80)
		return wrestler_go_idle(object);
	object->x_speed = 0;
	object->y_speed = 0;
	wrestler_face_target(object);
	object->action_step = 0;
	if (wrestler_quick_attack_chances_by_players[ram.player_count - 1] <= ram.random_number && (uint8_t)(object->wrestler.last_health - object->vitality) < 12)
	{
		object->state = WRESTLER_PUNCH;
		object->action = WRESTLER_JUMP_RISE;
		object->action_step = 32;
		return true;
	}
	object->wrestler.last_health = object->vitality;
	if (wrestler_surrounded(object))
	{
		if (ram.random_number < wrestler_guard_chances_by_players[ram.player_count - 1])
		{
			object->flags |= OBJECT_INVULNERABLE;
			object->action_step = 64;
			object->state = WRESTLER_GUARD;
			object->action = WRESTLER_JUMP_RISE;
			wrestler_set_animation(object, 8);
			wrestler_face_target(object);
			return true;
		}
	}
	ram.attack_roll = ram.random_number + ram.frame_count;
	if (wrestler_jump_chances_by_rank[ram.rank >> 1] <= ram.attack_roll)
	{
		object->state = WRESTLER_PUNCH;
		object->action = WRESTLER_JUMP_RISE;
		return true;
	}
	return wrestler_start_leap(object);
}

/* The wrestler: keeps its target a while, then takes the nearest player; with none present, goes idle. */
void wrestler_pick_target(struct object *object)
{
	uint8_t ignored_distance_low = 0;

	if (!find_nearest_player(object, &ignored_distance_low))
	{
		wrestler_go_idle(object);
		return;
	}
	struct object *nearest = nearest_player_found();
	struct object *target_player = wrestler_target_of(object);
	if (target_player->flags == OBJECT_FREE || (target_player->state & 0x80) || object->wrestler.target_wait == 0)
	{
		object->wrestler.target_wait = 64;
		set_wrestler_target(object, nearest);
		return;
	}
	object->wrestler.target_wait--;
}

/* The wrestler takes the direction to the side of its target and the direction to the target itself. */
void wrestler_aim(struct object *object)
{
	struct object *target_player = wrestler_target_of(object);
	uint8_t side_offset;

	if ((int16_t)target_player->x < (int16_t)object->x)
		side_offset = 32;
	else
		side_offset = -32;
	object->wrestler.side_direction = vector_direction_to_offset(object, target_player, side_offset);
	object->wrestler.direction = vector_direction_to(object, target_player);
}

/* The wrestler: turns to face its target. */
void wrestler_face_target(struct object *object)
{
	if (object->wrestler.direction >= TURN / 4 && object->wrestler.direction < (TURN * 3) / 4)
	{
		object->attributes |= OBJECT_FACES_LEFT;
		return;
	}
	object->attributes &= ~OBJECT_FACES_LEFT;
}

/* The wrestler: sets the given animation (wrestler_animations). */
void wrestler_set_animation(struct object *object, uint8_t animation_number)
{
	uint8_t new_kind = wrestler_animations[animation_number & 0x7F].kind;

	object->animation = wrestler_animations[animation_number & 0x7F].animation | ANIMATION_RESTART;
	object->kind = new_kind;
}

/* The wrestler: sets the given hit box (wrestler_hit_boxes). */
void wrestler_set_hit_box(struct object *object, uint8_t box_number)
{
	const struct hit_box *box_record = &wrestler_hit_boxes[box_number];

	take_hit_box(object, box_record);
}

/* Where the boss's x speed takes it next, on the screen and in the stage. Gives its x in the stage. */
int16_t stage_boss_next_x(struct object *object)
{
	uint32_t moved_x = ((object->x << 8) | object->x_fraction) + object->x_speed;

	ram.area_next_x = moved_x >> 8;
	ram.area_next_x_fraction = moved_x;
	uint32_t moved_stage_x = moved_x + ((ram.camera_x << 8) | ram.camera_x_fraction);
	ram.area_next_stage_x_low = moved_stage_x;
	return moved_stage_x >> 8;
}

/* The wrestler: stops it at the edges of its fighting area. */
void wrestler_keep_in_area(struct object *object)
{
	int16_t next_stage_x = stage_boss_next_x(object);

	if (next_stage_x <= 1407 || next_stage_x >= 1695)
		object->x_speed = 0;
}

/* The wrestler: whether the given object is within its reach. */
bool wrestler_within_reach(struct object *object, struct object *object_2)
{
	int16_t distance = object->x - object_2->x;

	if ((int16_t)(distance < 0 ? -distance : distance) <= 64)
	{
		distance = object->y - object_2->y;
		if ((int16_t)(distance < 0 ? -distance : distance) <= 4)
			return true;
	}
	return false;
}

/* The wrestler: whether it should guard: alone with one player, or with two or more players within reach. */
bool wrestler_surrounded(struct object *object)
{
	if (ram.player_count == 1)
		return true;
	struct object *player = OBJECT_NUMBER(0);
	uint8_t players_in_reach = 0;
	for (uint8_t slots_left = 4; slots_left != 0; slots_left--)
	{
		if (player->flags != OBJECT_FREE && !(player->state & 0x80))
		{
			if (wrestler_within_reach(object, player))
				players_in_reach++;
		}
		player = AFTER(player, 2);
	}
	return players_in_reach >= 2;
}

/* The wrestler stands and goes back to walking. */
void wrestler_stand(struct object *object)
{
	wrestler_set_animation(object, 1);
	object->flags = (object->flags | OBJECT_HITTABLE) & ~OBJECT_INVULNERABLE;
	wrestler_set_hit_box(object, 0);
	object->state = WRESTLER_WALK;
	object->action = 0;
	object->action_step = 0;
}

/* The wrestler has no target left: laughs and waits. */
bool wrestler_go_idle(struct object *object)
{
	vector_queue_sound(SOUND_BOSS_IDLE);
	object->state = WRESTLER_IDLE;
	object->action = 0;
	wrestler_set_animation(object, 1);
	object->flags &= ~OBJECT_HITTABLE;
	return false;
}

/* The boss is struck: the player who did it has the blow noted, and the boss stops and can not be hit. */
void stage_boss_stop_struck(struct object *object)
{
	struct object *striker = hitter_of(object);

	striker->player.blow_landed = 1;
	set_object_hit(striker, object);
	object->flags &= ~(OBJECT_HITTABLE | OBJECT_INVULNERABLE);
	object->x_speed = 0;
	object->y_speed = 0;
	object->z_speed = 0;
}

/* The wrestler takes a hit: flashes; with no health left or on a heavy hit (or every fifth) it is
   knocked down, else it flinches. */
uint8_t wrestler_take_hit(struct object *object)
{
	stage_boss_stop_struck(object);
	ram.palette_request_kind = PALETTE_REQUEST_EFFECT;
	vector_palette_request(2);
	vector_queue_sound(SOUND_BOSS_HIT);
	wrestler_set_hit_box(object, 0);
	if (object->vitality == 0)
		vector_queue_sound_unless_attract(SOUND_BOSS_HIT);
	else
	{
		if (object->hit != HIT_SEND_FLYING && object->wrestler.hits != 4)
		{
			object->wrestler.hits++;
			wrestler_set_animation(object, 3);
			object->state = WRESTLER_FLINCH;
			object->action = WRESTLER_FALL;
			return object->animation;
		}
		vector_queue_sound(SOUND_WRESTLER_HURT);
	}
	object->wrestler.hits = 0;
	wrestler_set_animation(object, 4);
	object->state = WRESTLER_KNOCKED_DOWN;
	object->action = 0;
	object->y_speed = 0;
	object->z_speed = PIXELS(4);
	if (object->wrestler.direction < TURN / 4 || object->wrestler.direction >= (TURN * 3) / 4)
	{
		object->x_speed = -PIXELS(3);
		return 0;
	}
	object->x_speed = PIXELS(3);
	return 0;
}
