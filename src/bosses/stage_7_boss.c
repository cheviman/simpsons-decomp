/**
 *    Name:        bosses/stage_7_boss.c
 *    Description: stage 7's boss (Channel 6)
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Runs stage 7's boss each frame: reacts to a hit, runs its state, keeps it inside its area, sends its
   helpers and draws its health gauge. */
void stage_7_boss_update(struct object *object)
{
	stage_7_boss_check_hit(object);
	switch (object->state & 0x7F)
	{
	case STAGE_7_BOSS_ENTRANCE:
		stage_7_boss_entrance(object);
		break;
	case STAGE_7_BOSS_WALK:
		stage_7_boss_walk(object);
		break;
	case STAGE_7_BOSS_ATTACK:
		stage_7_boss_attack(object);
		break;
	case STAGE_7_BOSS_CHARGE:
		stage_7_boss_charge(object);
		break;
	case STAGE_7_BOSS_JUMP_AWAY:
		stage_7_boss_jump_away(object);
		break;
	case STAGE_7_BOSS_IDLE:
		stage_7_boss_idle(object);
		break;
	case STAGE_7_BOSS_WAIT_TARGET_UP:
		stage_7_boss_wait_target_up(object);
		break;
	case STAGE_7_BOSS_BEATEN & 0x7F:
		stage_7_boss_beaten(object);
		break;
	case STAGE_7_BOSS_KNOCKED_DOWN & 0x7F:
		stage_7_boss_knocked_down(object);
		break;
	case STAGE_7_BOSS_FLINCH & 0x7F:
		stage_7_boss_flinch(object);
		break;
	}
	stage_7_boss_keep_in_x(object);
	stage_7_boss_keep_in_y(object);
	stage_7_boss_order_throws(object);
	boss_shade_by_vitality(object, stage_7_boss_gauge_piece_health_by_players[ram.player_count - 1], 4);
}

/* Stage 7's boss beaten (state FD), by its step. */
void stage_7_boss_beaten(struct object *object)
{
	uint8_t action_index = object->action;

	switch (action_index & 0x7F)
	{
	case STAGE_7_BOSS_BEATEN_WAIT:
		stage_7_boss_beaten_wait(object);
		return;
	case STAGE_7_BOSS_BLINK_OUT:
		stage_7_boss_blink_out(object, (action_index & 0x80) != 0);
		return;
	}
}

/* Stage 7's boss beaten: waits, then cries out. */
void stage_7_boss_beaten_wait(struct object *object)
{
	if (--object->action_step != 0)
		return;
	vector_queue_sound(VOICE_STAGE_7_BOSS_BEATEN);
	object->action++;
}

/* Stage 7's boss beaten: blinks for 192 frames, then it is gone with a sound, the boss counts as beaten
   and the stage step goes on. */
void stage_7_boss_blink_out(struct object *object, bool action_high_bit)
{
	object->flags &= ~OBJECT_SHOWN;
	uint8_t frame_bit = ram.frame_count & 1;
	object->flags |= (frame_bit >> 2) | (frame_bit << 7) | (action_high_bit << 6);
	if (++object->action_step != 192)
		return;
	vector_queue_sound(SONG_AREA_CLEAR);
	object->points |= POINTS_DUE | 1;
	object->flags = OBJECT_FREE;
	stage_boss_is_beaten();
}

/* Stage 7's boss knocked down (state FE), by its step. */
void stage_7_boss_knocked_down(struct object *object)
{
	switch (object->action & 0x7F)
	{
	case STAGE_7_BOSS_FALL:
		stage_7_boss_fall(object);
		return;
	case STAGE_7_BOSS_LIE:
		stage_7_boss_lie(object);
		return;
	case STAGE_7_BOSS_GET_UP:
		stage_7_boss_get_up(object);
		return;
	}
}

/* Stage 7's boss knocked down: falls; landing with too little health it is beaten, else it lies. */
void stage_7_boss_fall(struct object *object)
{
	if (!vector_apply_gravity(object))
		return;
	object->x_speed = 0;
	object->y_speed = 0;
	if (object->vitality <= stage_7_boss_beaten_health_by_players[ram.player_count - 1])
	{
		object->flags = (object->flags & ~OBJECT_HITTABLE) | OBJECT_INVULNERABLE;
		stage_7_boss_set_animation(object, 8);
		ram.ninjas_dismissed++;
		vector_queue_sound(SONG_BOSS_DEFEATED);
		object->points = hitter_of(object)->shadow_player & ~SHADOW;
		object->action_step = 192;
		object->vitality = 0;
		object->state = STAGE_7_BOSS_BEATEN;
		object->action = 0;
		return;
	}
	stage_7_boss_set_animation(object, 11);
	object->action_step = 64;
	object->action++;
}

/* Stage 7's boss knocked down: lies for 64 frames, then starts getting up. */
void stage_7_boss_lie(struct object *object)
{
	if (--object->action_step != 0)
		return;
	stage_7_boss_set_animation(object, 7);
	object->action++;
}

/* Stage 7's boss knocked down: once up, stands and picks its target again. */
void stage_7_boss_get_up(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_ENDED))
		return;
	stage_7_boss_stand(object);
	stage_7_boss_pick_target(object);
}

/* Stage 7's boss hit (state FF), by its step. */
void stage_7_boss_flinch(struct object *object)
{
	switch (object->action & 0x7F)
	{
	case STAGE_7_BOSS_FLINCH_WAIT:
		stage_7_boss_flinch_wait(object);
		return;
	case STAGE_7_BOSS_FLINCH_LAND:
		stage_7_boss_flinch_land(object);
		return;
	}
}

/* Stage 7's boss hit: waits for its flinch's animation to end. */
void stage_7_boss_flinch_wait(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
		object->action++;
}

/* Stage 7's boss hit: once back on the floor, stands and picks its target again. */
void stage_7_boss_flinch_land(struct object *object)
{
	if (!vector_apply_gravity(object))
		return;
	stage_7_boss_stand(object);
	stage_7_boss_pick_target(object);
}

/* Stage 7's boss' entrance (state 0), by its step. */
void stage_7_boss_entrance(struct object *object)
{
	switch (object->action & 0x7F)
	{
	case STAGE_7_BOSS_PUT_IN:
		stage_7_boss_put_in(object);
		return;
	case STAGE_7_BOSS_START_ENTRANCE:
		stage_7_boss_start_entrance(object);
		return;
	case STAGE_7_BOSS_MOVE_HELPERS:
		stage_7_boss_move_helpers(object);
		return;
	case STAGE_7_BOSS_STEP_FORWARD:
		stage_7_boss_step_forward(object);
		return;
	case STAGE_7_BOSS_ARRIVE:
		stage_7_boss_arrive(object);
		return;
	case STAGE_7_BOSS_ENTRANCE_POSE:
		stage_7_boss_entrance_pose(object);
		return;
	case STAGE_7_BOSS_ENTRANCE_END:
		stage_7_boss_entrance_end(object);
		return;
	}
}

/* Stage 7's boss' entrance: puts its four helpers in their places and itself, with its health. */
void stage_7_boss_put_in(struct object *object)
{
	for (ram.boss_helper_number = 0; ram.boss_helper_number != 4; ram.boss_helper_number++)
	{
		struct object *helper;

		vector_find_free_slot(1, &helper);
		helper->flags = OBJECT_SHOWN;
		helper->kind = KIND_CHANNEL_6_SCENERY;
		const struct helper_start *helper_start_record = &stage_7_boss_helper_starts[ram.boss_helper_number];
		helper->animation = helper_start_record->animation;
		helper->attributes = OBJECT_PRIORITY_2;
		helper->x = helper_start_record->x + 2335 - ram.camera_x;
		helper->y = 200 + ram.camera_y;
		helper->z = 32;
		helper->type = 55;
		set_object_in(OBJECT_VARIABLE(ADDRESS(object) + helper_start_record->slot), helper);
	}
	object->flags = OBJECT_SHOWN;
	object->attributes = OBJECT_PRIORITY_2;
	object->entrance_pending = 1;
	object->shadow_player = 1;
	stage_7_boss_set_animation(object, 1);
	object->x = 2415 - ram.camera_x;
	object->vitality = 224;
	object->stage_7_boss.last_health = 224;
	object->floor_z = 32;
	object->action++;
}

/* Stage 7's boss' entrance: once the camera's flag from the stage record clears, says a boss is in and
   sets two helpers moving. */
void stage_7_boss_start_entrance(struct object *object)
{
	if (!ram.stage_scrolls_on)
	{
		object->entrance_pending = 0;
		ram.boss_arrived++;
		helper_1_of(object)->state = STAGE_7_BOSS_HELPER_MOVE_3;
		helper_2_of(object)->state = STAGE_7_BOSS_HELPER_MOVE;
		object->action++;
	}
}

/* Stage 7's boss' entrance: when the first helper is done, sets all four moving. */
void stage_7_boss_move_helpers(struct object *object)
{
	struct object *helper = helper_1_of(object);

	if (helper->state == STAGE_7_BOSS_HELPER_IDLE)
	{
		helper->state = STAGE_7_BOSS_HELPER_MOVE_3;
		helper_2_of(object)->state = STAGE_7_BOSS_HELPER_MOVE;
		helper_3_of(object)->state = STAGE_7_BOSS_HELPER_MOVE_3;
		helper_4_of(object)->state = STAGE_7_BOSS_HELPER_MOVE;
		object->action++;
	}
}

/* Stage 7's boss' entrance: when the helpers are done, comes forward. */
void stage_7_boss_step_forward(struct object *object)
{
	if (helper_1_of(object)->state == STAGE_7_BOSS_HELPER_IDLE)
	{
		object->y_speed = -PIXELS(1) / 4;
		object->action++;
	}
}

/* Stage 7's boss' entrance: stops in its place, poses and sends the helpers to theirs. */
void stage_7_boss_arrive(struct object *object)
{
	if ((int16_t)(object->y - ram.camera_y) > 200)
		return;
	object->attributes = 0;
	object->y_speed = 0;
	stage_7_boss_set_animation(object, 13);
	helper_1_of(object)->state = STAGE_7_BOSS_HELPER_MOVE_6;
	helper_2_of(object)->state = STAGE_7_BOSS_HELPER_MOVE_5;
	helper_3_of(object)->state = STAGE_7_BOSS_HELPER_MOVE_4;
	helper_4_of(object)->state = STAGE_7_BOSS_HELPER_MOVE_2;
	object->action++;
}

/* Stage 7's boss' entrance: waits for its pose to end. */
void stage_7_boss_entrance_pose(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
	{
		object->action_step = 64;
		object->action++;
	}
}

/* Stage 7's boss' entrance: after 64 frames, starts fighting. */
void stage_7_boss_entrance_end(struct object *object)
{
	if (--object->action_step == 0)
	{
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
		object->action = 0;
		object->state = STAGE_7_BOSS_WALK;
	}
}

/* Stage 7's boss walks toward its target at its speed by rank. */
void stage_7_boss_walk(struct object *object)
{
	if (stage_7_boss_approach(object))
		return;
	stage_7_boss_pick_target(object);
	if (object->animation != 0)
		stage_7_boss_set_animation(object, 1);
	stage_7_boss_aim(object);
	vector_set_speed_by_direction(object, object->stage_7_boss.side_direction, stage_7_boss_speeds_by_rank[ram.rank >> 1]);
	stage_7_boss_face_target(object);
}

/* Stage 7's boss attacks (state 2), by its step. */
void stage_7_boss_attack(struct object *object)
{
	switch (object->action & 0x7F)
	{
	case STAGE_7_BOSS_WIND_UP:
		stage_7_boss_wind_up(object);
		return;
	case STAGE_7_BOSS_STRIKE:
		stage_7_boss_strike(object);
		return;
	case STAGE_7_BOSS_RECOVER:
		stage_7_boss_recover(object);
		return;
	}
}

/* Stage 7's boss attacks: after a wait, winds up with a sound, not to be hurt meanwhile. */
void stage_7_boss_wind_up(struct object *object)
{
	if (object->action_step != 0)
	{
		object->action_step--;
		return;
	}
	vector_queue_sound(SOUND_SWING);
	stage_7_boss_set_animation(object, 2);
	object->flags |= OBJECT_INVULNERABLE;
	object->action++;
}

/* Stage 7's boss attacks: hits on the animation's marked frame. */
void stage_7_boss_strike(struct object *object)
{
	uint8_t own_box = 0;

	if (object->animation_flags & ANIMATION_MARK)
		own_box = 1;
	stage_7_boss_set_hit_box(object, own_box);
	if (!(object->animation_flags & ANIMATION_ENDED))
		return;
	stage_7_boss_set_animation(object, 0);
	object->action_step = 16;
	object->action++;
}

/* Stage 7's boss attacks: after 16 frames, stands and picks its target again. */
void stage_7_boss_recover(struct object *object)
{
	if (--object->action_step != 0)
		return;
	stage_7_boss_stand(object);
	stage_7_boss_pick_target(object);
}

/* Stage 7's boss charges (state 3), by its step. */
void stage_7_boss_charge(struct object *object)
{
	switch (object->action & 0x7F)
	{
	case STAGE_7_BOSS_CHARGING:
		stage_7_boss_charging(object);
		return;
	case STAGE_7_BOSS_CHARGE_END:
		stage_7_boss_charge_end(object);
		return;
	}
}

/* Stage 7's boss charges at its target, turning toward it a little each frame, with a sound every 64
   frames, until its time runs out. */
void stage_7_boss_charging(struct object *object)
{
	uint8_t box_number = 0;

	stage_7_boss_set_hit_box(object, box_number);
	if (!(ram.frame_count & 0x3F))
		vector_queue_sound(SOUND_CHARGE);
	uint8_t ignored_distance_low = 0;
	if (--object->stage_7_boss.charge_time == 0 || !find_nearest_player(object, &ignored_distance_low))
	{
		object->action_step = 32;
		object->x_speed = 0;
		object->y_speed = 0;
		stage_7_boss_set_hit_box(object, box_number);
		object->action++;
		return;
	}
	struct object *target_or_box_end = nearest_player_found();
	if (object->animation_flags & ANIMATION_MARK)
	{
		stage_7_boss_set_hit_box(object, 2);
		target_or_box_end = OBJECT(data_place(&stage_7_boss_hit_boxes[2] + 1));
	}
	uint8_t direction = vector_direction_to(object, target_or_box_end);
	uint8_t charge_direction = object->stage_7_boss.charge_direction;
	bool target_below = ((direction - charge_direction) & 0x80) != 0;
	if (direction != charge_direction)
	{
		if (!target_below)
			object->stage_7_boss.charge_direction++;
		else
			object->stage_7_boss.charge_direction--;
	}
	vector_set_speed_by_direction(object, object->stage_7_boss.charge_direction, WALK_PIXELS(4));
	object->attributes &= ~OBJECT_FACES_LEFT;
	if (object->stage_7_boss.charge_direction >= TURN / 4 && object->stage_7_boss.charge_direction < (TURN * 3) / 4)
		object->attributes |= OBJECT_FACES_LEFT;
}

/* Stage 7's boss charges: after a short stop, stands and picks its target again. */
void stage_7_boss_charge_end(struct object *object)
{
	stage_7_boss_recover(object);
}

/* Stage 7's boss jumps away (state 4), by its step. */
void stage_7_boss_jump_away(struct object *object)
{
	switch (object->action & 0x7F)
	{
	case STAGE_7_BOSS_JUMP_RISE:
		stage_7_boss_jump_rise(object);
		return;
	case STAGE_7_BOSS_JUMP_LAND:
		stage_7_boss_jump_land(object);
		return;
	case STAGE_7_BOSS_JUMP_END:
		stage_7_boss_jump_end(object);
		return;
	}
}

/* Stage 7's boss jumps away: in the air until its animation ends. */
void stage_7_boss_jump_rise(struct object *object)
{
	vector_apply_gravity(object);
	if (!(object->animation_flags & ANIMATION_ENDED))
		return;
	stage_7_boss_set_animation(object, 12);
	object->action++;
}

/* Stage 7's boss jumps away: lands. */
void stage_7_boss_jump_land(struct object *object)
{
	if (!vector_apply_gravity(object))
		return;
	object->x_speed = 0;
	object->flags &= ~OBJECT_IN_AIR;
	stage_7_boss_set_animation(object, 10);
	object->action++;
}

/* Stage 7's boss jumps away: when the landing's animation ends, stands. */
void stage_7_boss_jump_end(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
		stage_7_boss_stand(object);
}

/* Stage 7's boss with no target (state 5): waits for a player. */
void stage_7_boss_idle(struct object *object)
{
	object->x_speed = 0;
	object->y_speed = 0;
	uint8_t ignored_distance_low = 0;
	if (find_nearest_player(object, &ignored_distance_low))
	{
		object->flags |= OBJECT_HITTABLE;
		object->state = STAGE_7_BOSS_WALK;
		object->action = 0;
		stage_7_boss_pick_target(object);
	}
}

/* Stage 7's boss waits while its target is down, then stands. */
void stage_7_boss_wait_target_up(struct object *object)
{
	if (!(stage_7_boss_target_of(object)->state & 0x80))
		stage_7_boss_stand(object);
}

/* Stage 7's boss: when hit, takes the hit. */
void stage_7_boss_check_hit(struct object *object)
{
	if ((object->flags & OBJECT_WAS_HIT) && object->hit != HIT_NONE && !(object->hit & 0x80))
		stage_7_boss_take_hit(object);
}

/* Winds up to charge at the nearest player. Gives 1: it walks no more. */
static bool stage_7_boss_start_charge(struct object *object)
{
	object->x_speed = 0;
	object->y_speed = 0;
	object->stage_7_boss.walk_time = 0;
	object->state = STAGE_7_BOSS_CHARGE;
	object->action = STAGE_7_BOSS_WIND_UP;
	stage_7_boss_set_animation(object, 3);
	stage_7_boss_set_hit_box(object, 2);
	uint8_t x_offset = stage_7_boss_hit_boxes[2].box_dz;
	struct object *other = OBJECT(data_place(&stage_7_boss_hit_boxes[2] + 1));
	find_nearest_player(object, &x_offset);
	if (ram.stage_player_count != 0)
		other = nearest_player_found();
	object->stage_7_boss.charge_direction = vector_direction_to_offset(object, other, x_offset);
	vector_set_speed_by_direction(object, object->stage_7_boss.charge_direction, WALK_PIXELS(4));
	object->stage_7_boss.charge_time = 160;
	return true;
}

/* Stage 7's boss walking: at its target, decides how to attack; after walking too long without reaching
   it, charges (true: it did either). */
bool stage_7_boss_approach(struct object *object)
{
	struct object *target = stage_7_boss_target_of(object);

	if ((int16_t)object->x < (int16_t)target->x)
	{
		if (object->attributes & OBJECT_FACES_LEFT)
		{
			object->stage_7_boss.walk_time++;
			return false;
		}
	}
	else if (!(object->attributes & OBJECT_FACES_LEFT))
	{
		object->stage_7_boss.walk_time++;
		return false;
	}
	int16_t x_difference = object->x - target->x;
	int16_t x_distance = x_difference < 0 ? -x_difference : x_difference;
	if (x_distance > 64)
	{
		if (object->stage_7_boss.walk_time < stage_7_boss_charge_waits_by_players[ram.player_count - 1])
		{
			object->stage_7_boss.walk_time++;
			return false;
		}
		return stage_7_boss_start_charge(object);
	}
	int16_t y_difference = object->y - target->y;
	int16_t y_distance = y_difference < 0 ? -y_difference : y_difference;
	if (y_distance > 8)
	{
		object->stage_7_boss.walk_time++;
		return false;
	}
	if (stage_7_boss_target_of(object)->state & 0x80)
		return stage_7_boss_go_idle(object);
	object->action_step = 0;
	object->x_speed = 0;
	object->y_speed = 0;
	object->state = STAGE_7_BOSS_ATTACK;
	object->action = 0;
	stage_7_boss_set_animation(object, 1);
	stage_7_boss_face_target(object);
	if (ram.random_number < stage_7_boss_quick_attack_chances_by_players[ram.player_count - 1] || (uint8_t)(object->stage_7_boss.last_health - object->vitality) >= 20)
	{
		object->stage_7_boss.last_health = object->vitality;
		return true;
	}
	object->action_step = 32;
	return true;
}

/* Stage 7's boss: keeps its target a while, then takes the nearest player; with none present, goes idle. */
void stage_7_boss_pick_target(struct object *object)
{
	uint8_t ignored_distance_low = 0;

	if (!find_nearest_player(object, &ignored_distance_low))
	{
		stage_7_boss_go_idle(object);
		return;
	}
	struct object *nearest = nearest_player_found();
	struct object *target_player = stage_7_boss_target_of(object);
	if (target_player->flags == OBJECT_FREE || (target_player->state & 0x80) || object->stage_7_boss.target_wait == 0)
	{
		object->stage_7_boss.target_wait = 64;
		set_stage_7_boss_target(object, nearest);
		return;
	}
	object->stage_7_boss.target_wait--;
}

/* Stage 7's boss takes the direction to the side of its target and the direction to the target itself. */
void stage_7_boss_aim(struct object *object)
{
	struct object *target_player = stage_7_boss_target_of(object);
	uint8_t side_offset;

	if ((int16_t)target_player->x < (int16_t)object->x)
		side_offset = 32;
	else
		side_offset = -32;
	object->stage_7_boss.side_direction = vector_direction_to_offset(object, target_player, side_offset);
	object->stage_7_boss.direction = vector_direction_to(object, target_player);
}

/* Stage 7's boss: turns to face its target. */
void stage_7_boss_face_target(struct object *object)
{
	if (object->stage_7_boss.direction >= TURN / 4 && object->stage_7_boss.direction < (TURN * 3) / 4)
	{
		object->attributes |= OBJECT_FACES_LEFT;
		return;
	}
	object->attributes &= ~OBJECT_FACES_LEFT;
}

/* Stage 7's boss: sets the given animation (stage_7_boss_animations). */
bool stage_7_boss_set_animation(struct object *object, uint8_t animation_number)
{
	object->kind = stage_7_boss_animations[animation_number & 0x7F].kind;
	object->animation = stage_7_boss_animations[animation_number & 0x7F].animation | ANIMATION_RESTART;
	return (animation_number & 0x80) != 0;
}

/* Stage 7's boss: sets the given hit box (stage_7_boss_hit_boxes). */
void stage_7_boss_set_hit_box(struct object *object, uint8_t box_number)
{
	take_hit_box(object, &stage_7_boss_hit_boxes[box_number]);
}

/* Stage 7's boss: stops it at the left and right edges of its area. */
void stage_7_boss_keep_in_x(struct object *object)
{
	int16_t next_stage_x = stage_boss_next_x(object);

	if (next_stage_x <= 2224 || next_stage_x >= 2575)
		object->x_speed = 0;
}

/* Stage 7's boss: stops it at the front and back edges of its area. */
void stage_7_boss_keep_in_y(struct object *object)
{
	if (object->state != STAGE_7_BOSS_ENTRANCE)
	{
		uint32_t moved_y = (((uint16_t)object->y << 8) | object->y_fraction) + object->y_speed;

		ram.area_next_y_low = moved_y;
		ram.area_next_y_high = moved_y >> 16;
		uint16_t y_low_and_fraction = moved_y;
		uint16_t camera_y_low_and_fraction = ((ram.camera_y & 0xFF) << 8) | ram.camera_y_fraction;
		bool borrow = y_low_and_fraction < camera_y_low_and_fraction;
		ram.area_next_y_low = y_low_and_fraction - camera_y_low_and_fraction;
		int16_t screen_y = (((ram.camera_y >> 8) + (moved_y >> 16) + borrow) << 8) | ram.area_next_y_pixels;
		if (screen_y <= 120 || screen_y >= 200)
			object->y_speed = 0;
	}
}

/* Stage 7's boss: every so often by the rank, sends some of its idle helpers to throw. */
void stage_7_boss_order_throws(struct object *object)
{
	if (object->state != STAGE_7_BOSS_ENTRANCE && object->vitality != 0)
	{
		object->stage_7_boss.throw_wait++;
		if (stage_7_boss_helper_attack_times_by_rank[ram.rank / 2] <= object->stage_7_boss.throw_wait)
		{
			object->stage_7_boss.throw_wait = 0;
			ram.throw_helper = ram.random_number & 3;
			uint8_t other_enemy_count = ram.enemies_present_last_frame - 1;
			uint8_t throws_allowed = ((uint8_t)(ram.player_count - 1) >> 1) + 1;
			uint8_t throws_wanted = throws_allowed - other_enemy_count;
			if (throws_allowed != other_enemy_count && (throws_wanted >> 7) == 0)
			{
				ram.helper_throws_left = throws_wanted;
				do
				{
					stage_7_boss_order_throw(object, ram.throw_helper & 3);
					ram.throw_helper++;
				} while (--ram.helper_throws_left != 0);
			}
		}
	}
}

/* Stage 7's boss: the given helper, if idle, gets its missile and starts throwing. */
void stage_7_boss_order_throw(struct object *object, uint8_t helper_number)
{
	struct object *helper = object_in(AFTER(OBJECT_VARIABLE(ADDRESS(&object->stage_7_boss.helper_3)), helper_number));

	if (helper->state != STAGE_7_BOSS_HELPER_IDLE)
		return;
	if (vector_spawn_child(helper, stage_7_boss_order_throw_child) != NULL)
		helper->state = STAGE_7_BOSS_HELPER_ATTACK;
}

/* Stage 7's boss stands and goes back to walking. */
void stage_7_boss_stand(struct object *object)
{
	stage_7_boss_set_animation(object, 1);
	stage_7_boss_set_hit_box(object, 0);
	object->flags = (object->flags | OBJECT_HITTABLE) & ~OBJECT_INVULNERABLE;
	object->state = STAGE_7_BOSS_WALK;
	object->action = 0;
	object->action_step = 0;
}

/* Stage 7's boss has no target left: waits. */
bool stage_7_boss_go_idle(struct object *object)
{
	object->state = STAGE_7_BOSS_IDLE;
	object->action = 0;
	bool animation_high_bit = stage_7_boss_set_animation(object, 10);
	object->flags &= ~OBJECT_HITTABLE;
	return animation_high_bit;
}

/* Knocks the boss down: it flies up and back from the way it faces. */
static void stage_7_boss_throw_down(struct object *object)
{
	stage_7_boss_set_animation(object, 5);
	object->state = STAGE_7_BOSS_KNOCKED_DOWN;
	object->action = STAGE_7_BOSS_JUMP_RISE;
	object->y_speed = 0;
	object->z_speed = PIXELS(4);
	if (object->stage_7_boss.direction < TURN / 4 || object->stage_7_boss.direction >= (TURN * 3) / 4)
	{
		object->x_speed = -PIXELS(3);
		return;
	}
	object->x_speed = PIXELS(3);
}

/* Stage 7's boss takes a hit: flashes; with no health left it is knocked down; on a heavy hit (or every
   third) it jumps away to the middle or is knocked down, else it flinches. */
void stage_7_boss_take_hit(struct object *object)
{
	stage_boss_stop_struck(object);
	ram.palette_request_kind = PALETTE_REQUEST_EFFECT;
	vector_palette_request(40);
	vector_queue_sound(SOUND_BOSS_HIT);
	stage_7_boss_set_hit_box(object, 0);
	if (object->vitality == 0)
	{
		vector_queue_sound_unless_attract(SOUND_BOSS_HIT);
		stage_7_boss_throw_down(object);
		return;
	}
	if (object->hit != HIT_SEND_FLYING && object->stage_7_boss.hits != 2)
	{
		object->stage_7_boss.hits++;
		stage_7_boss_set_animation(object, 4);
		object->state = STAGE_7_BOSS_FLINCH;
		object->action = STAGE_7_BOSS_JUMP_RISE;
		return;
	}
	object->stage_7_boss.hits = 0;
	if (stage_7_boss_jump_away_chances_by_players[ram.player_count - 1] < ram.random_number)
	{
		stage_7_boss_throw_down(object);
		return;
	}
	object->flags = (object->flags & ~OBJECT_HITTABLE) | OBJECT_IN_AIR;
	if ((int16_t)object->x <= 224)
	{
		object->attributes |= OBJECT_FACES_LEFT;
		object->x_speed = PIXELS(3);
	}
	else
	{
		object->attributes &= ~OBJECT_FACES_LEFT;
		object->x_speed = -PIXELS(3);
	}
	object->z_speed = PIXELS(9);
	stage_7_boss_set_animation(object, 9);
	object->state = STAGE_7_BOSS_JUMP_AWAY;
	object->action = 0;
}
