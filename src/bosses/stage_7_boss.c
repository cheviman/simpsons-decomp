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
	switch (object->state & 0x7Fu)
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
	case STAGE_7_BOSS_BEATEN & 0x7Fu:
		stage_7_boss_beaten(object);
		break;
	case STAGE_7_BOSS_KNOCKED_DOWN & 0x7Fu:
		stage_7_boss_knocked_down(object);
		break;
	case STAGE_7_BOSS_FLINCH & 0x7Fu:
		stage_7_boss_flinch(object);
		break;
	}
	stage_7_boss_keep_in_x(object);
	stage_7_boss_keep_in_y(object);
	stage_7_boss_order_throws(object);
	boss_shade_by_vitality(object, stage_7_boss_gauge_piece_health_by_players[ram.player_count - 1], 4u);
}

/* Stage 7's boss beaten (state FD), by its step. */
void stage_7_boss_beaten(struct object *object)
{
	uint32_t action_high_bit = 0;
	uint8_t action_index = 0;

	action_index = object->action;
	action_high_bit = (action_index & 0x80u) != 0u;
	switch (action_index & 0x7Fu)
	{
	case STAGE_7_BOSS_BEATEN_WAIT:
		stage_7_boss_beaten_wait(object);
		return;
	case STAGE_7_BOSS_BLINK_OUT:
		stage_7_boss_blink_out(object, action_high_bit);
		return;
	}
}

/* Stage 7's boss beaten: waits, then cries out. */
void stage_7_boss_beaten_wait(struct object *object)
{
	if (--object->action_step != 0u)
		return;
	vector_queue_sound(VOICE_STAGE_7_BOSS_BEATEN);
	object->action++;
}

/* Stage 7's boss beaten: blinks for 192 frames, then it is gone with a sound, the boss counts as beaten
   and the stage step goes on. */
void stage_7_boss_blink_out(struct object *object, uint32_t action_high_bit)
{
	uint8_t frame_bit = 0;

	object->flags &= ~OBJECT_SHOWN;
	frame_bit = ram.frame_count & 1u;
	object->flags |= (frame_bit >> 2) | (frame_bit << 7) | (action_high_bit << 6);
	if (++object->action_step != 0xC0u)
		return;
	vector_queue_sound(SONG_AREA_CLEAR);
	object->points |= POINTS_DUE | 1u;
	object->flags = OBJECT_FREE;
	ram.boss_beaten = 1u;
	ram.step_phase++;
	ram.step_subphase = 1u;
	ram.step_countdown = 0u;
}

/* Stage 7's boss knocked down (state FE), by its step. */
void stage_7_boss_knocked_down(struct object *object)
{
	switch (object->action & 0x7Fu)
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
	if (vector_apply_gravity(object) == 0u)
		return;
	object->x_speed = 0;
	object->y_speed = 0;
	if (object->vitality <= stage_7_boss_beaten_health_by_players[ram.player_count - 1])
	{
		object->flags = (object->flags & ~OBJECT_HITTABLE) | OBJECT_INVULNERABLE;
		stage_7_boss_set_animation(object, 8u);
		ram.ninjas_dismissed++;
		vector_queue_sound(SONG_BOSS_DEFEATED);
		object->points = OBJECT(object->hit_by)->shadow_player & ~SHADOW;
		object->action_step = 0xC0u;
		object->vitality = 0u;
		object->state = STAGE_7_BOSS_BEATEN;
		object->action = 0u;
		return;
	}
	stage_7_boss_set_animation(object, 0xBu);
	object->action_step = 0x40u;
	object->action++;
}

/* Stage 7's boss knocked down: lies for 64 frames, then starts getting up. */
void stage_7_boss_lie(struct object *object)
{
	if (--object->action_step != 0u)
		return;
	stage_7_boss_set_animation(object, 7u);
	object->action++;
}

/* Stage 7's boss knocked down: once up, stands and picks its target again. */
void stage_7_boss_get_up(struct object *object)
{
	if ((object->animation_flags & ANIMATION_ENDED) == 0u)
		return;
	stage_7_boss_stand(object);
	stage_7_boss_pick_target(object);
}

/* Stage 7's boss hit (state FF), by its step. */
void stage_7_boss_flinch(struct object *object)
{
	switch (object->action & 0x7Fu)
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
	if ((object->animation_flags & ANIMATION_ENDED) != 0u)
		object->action++;
}

/* Stage 7's boss hit: once back on the floor, stands and picks its target again. */
void stage_7_boss_flinch_land(struct object *object)
{
	if (vector_apply_gravity(object) == 0u)
		return;
	stage_7_boss_stand(object);
	stage_7_boss_pick_target(object);
}

/* Stage 7's boss' entrance (state 0), by its step. */
void stage_7_boss_entrance(struct object *object)
{
	switch (object->action & 0x7Fu)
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
	uint32_t slot_found = 0;
	struct object *helper = NULL;
	const struct helper_start *helper_start_record = NULL;
	struct object_variable *helper_link = NULL;

	for (ram.boss_helper_number = 0u; ram.boss_helper_number != 4u; ram.boss_helper_number++)
	{
		vector_find_free_slot(1u, &helper, &slot_found);
		helper->flags = OBJECT_SHOWN;
		helper->kind = KIND_CHANNEL_6_SCENERY;
		helper_start_record = &stage_7_boss_helper_starts[ram.boss_helper_number];
		helper->animation = helper_start_record->animation;
		helper->attributes = OBJECT_PRIORITY_2;
		helper->x = helper_start_record->x + 0x91Fu - ram.camera_x;
		helper->y = 0xC8u + ram.camera_y;
		helper->z = 0x20;
		helper->type = 0x37;
		helper_link = OBJECT_VARIABLE(ADDRESS(object) + helper_start_record->slot);
		helper_link->object = ADDRESS(helper);
	}
	object->flags = OBJECT_SHOWN;
	object->attributes = OBJECT_PRIORITY_2;
	object->entrance_pending = 1u;
	object->shadow_player = 1u;
	stage_7_boss_set_animation(object, 1u);
	object->x = 0x96Fu - ram.camera_x;
	object->vitality = 0xE0u;
	object->stage_7_boss.last_health = 0xE0u;
	object->floor_z = 0x20;
	object->action++;
}

/* Stage 7's boss' entrance: once the camera's flag from the stage record clears, says a boss is in and
   sets two helpers moving. */
void stage_7_boss_start_entrance(struct object *object)
{
	struct object *first_helper = NULL, *second_helper = NULL;

	if (ram.stage_scrolls_on == 0u)
	{
		object->entrance_pending = 0u;
		ram.boss_arrived++;
		first_helper = OBJECT(object->stage_7_boss.helper_1);
		first_helper->state = STAGE_7_BOSS_HELPER_MOVE_3;
		second_helper = OBJECT(object->stage_7_boss.helper_2);
		second_helper->state = STAGE_7_BOSS_HELPER_MOVE;
		object->action++;
	}
}

/* Stage 7's boss' entrance: when the first helper is done, sets all four moving. */
void stage_7_boss_move_helpers(struct object *object)
{
	struct object *fourth_helper = NULL, *helper = NULL, *second_helper = NULL, *third_helper = NULL;

	helper = OBJECT(object->stage_7_boss.helper_1);
	if (helper->state == STAGE_7_BOSS_HELPER_IDLE)
	{
		helper->state = STAGE_7_BOSS_HELPER_MOVE_3;
		second_helper = OBJECT(object->stage_7_boss.helper_2);
		second_helper->state = STAGE_7_BOSS_HELPER_MOVE;
		third_helper = OBJECT(object->stage_7_boss.helper_3);
		third_helper->state = STAGE_7_BOSS_HELPER_MOVE_3;
		fourth_helper = OBJECT(object->stage_7_boss.helper_4);
		fourth_helper->state = STAGE_7_BOSS_HELPER_MOVE;
		object->action++;
	}
}

/* Stage 7's boss' entrance: when the helpers are done, comes forward. */
void stage_7_boss_step_forward(struct object *object)
{
	struct object *first_helper = NULL;

	first_helper = OBJECT(object->stage_7_boss.helper_1);
	if (first_helper->state == STAGE_7_BOSS_HELPER_IDLE)
	{
		object->y_speed = -0x40;
		object->action++;
	}
}

/* Stage 7's boss' entrance: stops in its place, poses and sends the helpers to theirs. */
void stage_7_boss_arrive(struct object *object)
{
	struct object *first_helper = NULL, *fourth_helper = NULL, *second_helper = NULL, *third_helper = NULL;

	if ((int16_t)(object->y - ram.camera_y) > 0xC8)
		return;
	object->attributes = 0u;
	object->y_speed = 0;
	stage_7_boss_set_animation(object, 0xDu);
	first_helper = OBJECT(object->stage_7_boss.helper_1);
	first_helper->state = STAGE_7_BOSS_HELPER_MOVE_6;
	second_helper = OBJECT(object->stage_7_boss.helper_2);
	second_helper->state = STAGE_7_BOSS_HELPER_MOVE_5;
	third_helper = OBJECT(object->stage_7_boss.helper_3);
	third_helper->state = STAGE_7_BOSS_HELPER_MOVE_4;
	fourth_helper = OBJECT(object->stage_7_boss.helper_4);
	fourth_helper->state = STAGE_7_BOSS_HELPER_MOVE_2;
	object->action++;
}

/* Stage 7's boss' entrance: waits for its pose to end. */
void stage_7_boss_entrance_pose(struct object *object)
{
	if ((object->animation_flags & ANIMATION_ENDED) != 0u)
	{
		object->action_step = 0x40u;
		object->action++;
	}
}

/* Stage 7's boss' entrance: after 64 frames, starts fighting. */
void stage_7_boss_entrance_end(struct object *object)
{
	if (--object->action_step == 0u)
	{
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
		object->action = 0u;
		object->state = STAGE_7_BOSS_WALK;
	}
}

/* Stage 7's boss walks toward its target at its speed by rank. */
void stage_7_boss_walk(struct object *object)
{
	if (stage_7_boss_approach(object))
		return;
	stage_7_boss_pick_target(object);
	if (object->animation != 0u)
		stage_7_boss_set_animation(object, 1u);
	stage_7_boss_aim(object);
	vector_set_speed_by_direction(object, object->stage_7_boss.side_direction, stage_7_boss_speeds_by_rank[ram.rank >> 1]);
	stage_7_boss_face_target(object);
}

/* Stage 7's boss attacks (state 2), by its step. */
void stage_7_boss_attack(struct object *object)
{
	switch (object->action & 0x7Fu)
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
	if (object->action_step != 0u)
	{
		object->action_step--;
		return;
	}
	vector_queue_sound(SOUND_SWING);
	stage_7_boss_set_animation(object, 2u);
	object->flags |= OBJECT_INVULNERABLE;
	object->action++;
}

/* Stage 7's boss attacks: hits on the animation's marked frame. */
void stage_7_boss_strike(struct object *object)
{
	struct object *ignored_object = NULL;
	uint8_t own_box = 0, box_number = 0;

	own_box = 0u;
	if ((object->animation_flags & ANIMATION_MARK) != 0u)
		own_box = 1u;
	stage_7_boss_set_hit_box(object, own_box, &ignored_object, &box_number);
	if ((object->animation_flags & ANIMATION_ENDED) == 0u)
		return;
	stage_7_boss_set_animation(object, 0u);
	object->action_step = 0x10u;
	object->action++;
}

/* Stage 7's boss attacks: after 16 frames, stands and picks its target again. */
void stage_7_boss_recover(struct object *object)
{
	if (--object->action_step != 0u)
		return;
	stage_7_boss_stand(object);
	stage_7_boss_pick_target(object);
}

/* Stage 7's boss charges (state 3), by its step. */
void stage_7_boss_charge(struct object *object)
{
	switch (object->action & 0x7Fu)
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
	struct object *ignored_object_2 = NULL;
	uint32_t target_below = 0, player_found = 0;
	uint8_t box_number = 0, charge_direction = 0, ignored8 = 0, charge_direction_2 = 0;
	struct object *target_or_box_end = NULL;

	box_number = 0u;
	stage_7_boss_set_hit_box(object, box_number, &target_or_box_end, &ignored8);
	if ((ram.frame_count & 0x3Fu) == 0u)
		vector_queue_sound(SOUND_CHARGE);
	if (--object->stage_7_boss.charge_time == 0u)
	{
		object->action_step = 0x20u;
		object->x_speed = 0;
		object->y_speed = 0;
		stage_7_boss_set_hit_box(object, box_number, &ignored_object_2, &ignored8);
		object->action++;
		return;
	}
	find_nearest_player(object, &target_or_box_end, ignored8, &ignored8, &player_found);
	if (player_found == 0u)
	{
		object->action_step = 0x20u;
		object->x_speed = 0;
		object->y_speed = 0;
		stage_7_boss_set_hit_box(object, box_number, &ignored_object_2, &ignored8);
		object->action++;
		return;
	}
	if ((object->animation_flags & ANIMATION_MARK) != 0u)
		stage_7_boss_set_hit_box(object, 2u, &target_or_box_end, &ignored8);
	charge_direction = vector_direction_to(object, target_or_box_end);
	charge_direction_2 = object->stage_7_boss.charge_direction;
	target_below = (uint8_t)(charge_direction - charge_direction_2) >> 7;
	if (charge_direction == charge_direction_2)
	{
		vector_set_speed_by_direction(object, object->stage_7_boss.charge_direction, 0x40u);
		object->attributes &= ~OBJECT_FACES_LEFT;
		if (object->stage_7_boss.charge_direction >= 0x40u && object->stage_7_boss.charge_direction < 0xC0u)
			object->attributes |= OBJECT_FACES_LEFT;
		return;
	}
	if (target_below == 0u)
	{
		object->stage_7_boss.charge_direction++;
		vector_set_speed_by_direction(object, object->stage_7_boss.charge_direction, 0x40u);
		object->attributes &= ~OBJECT_FACES_LEFT;
		if (object->stage_7_boss.charge_direction >= 0x40u && object->stage_7_boss.charge_direction < 0xC0u)
			object->attributes |= OBJECT_FACES_LEFT;
		return;
	}
	object->stage_7_boss.charge_direction--;
	vector_set_speed_by_direction(object, object->stage_7_boss.charge_direction, 0x40u);
	object->attributes &= ~OBJECT_FACES_LEFT;
	if (object->stage_7_boss.charge_direction >= 0x40u && object->stage_7_boss.charge_direction < 0xC0u)
		object->attributes |= OBJECT_FACES_LEFT;
}

/* Stage 7's boss charges: after a short stop, stands and picks its target again. */
void stage_7_boss_charge_end(struct object *object)
{
	if (--object->action_step != 0u)
		return;
	stage_7_boss_stand(object);
	stage_7_boss_pick_target(object);
}

/* Stage 7's boss jumps away (state 4), by its step. */
void stage_7_boss_jump_away(struct object *object)
{
	switch (object->action & 0x7Fu)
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
	if ((object->animation_flags & ANIMATION_ENDED) == 0u)
		return;
	stage_7_boss_set_animation(object, 0xCu);
	object->action++;
}

/* Stage 7's boss jumps away: lands. */
void stage_7_boss_jump_land(struct object *object)
{
	if (vector_apply_gravity(object) == 0u)
		return;
	object->x_speed = 0;
	object->flags &= ~OBJECT_IN_AIR;
	stage_7_boss_set_animation(object, 0xAu);
	object->action++;
}

/* Stage 7's boss jumps away: when the landing's animation ends, stands. */
void stage_7_boss_jump_end(struct object *object)
{
	if ((object->animation_flags & ANIMATION_ENDED) != 0u)
	{
		stage_7_boss_stand(object);
		return;
	}
}

/* Stage 7's boss with no target (state 5): waits for a player. */
void stage_7_boss_idle(struct object *object)
{
	uint8_t ignored8 = 0;
	struct object *nearest = NULL;
	uint32_t player_found = 0;

	object->x_speed = 0;
	object->y_speed = 0;
	find_nearest_player(object, &nearest, ignored8, &ignored8, &player_found);
	if (player_found)
	{
		object->flags |= OBJECT_HITTABLE;
		object->state = STAGE_7_BOSS_WALK;
		object->action = 0u;
		stage_7_boss_pick_target(object);
	}
}

/* Stage 7's boss waits while its target is down, then stands. */
void stage_7_boss_wait_target_up(struct object *object)
{
	struct object *target_player = NULL;

	target_player = OBJECT(object->stage_7_boss.target);
	if ((target_player->state & 0x80u) == 0u)
	{
		stage_7_boss_stand(object);
		return;
	}
}

/* Stage 7's boss: when hit, takes the hit. */
void stage_7_boss_check_hit(struct object *object)
{
	if ((object->flags & OBJECT_WAS_HIT) != 0u && object->hit != HIT_NONE && (object->hit & 0x80u) == 0u)
		stage_7_boss_take_hit(object);
}

/* Stage 7's boss walking: at its target, decides how to attack; after walking too long without reaching
   it, charges (carry: it did either). */
uint32_t stage_7_boss_approach(struct object *object)
{
	struct object *object_2 = NULL;
	uint32_t action_started = 0;
	uint8_t x_offset = 0;
	int16_t x_difference = 0, x_distance = 0, walk_time = 0, y_difference = 0, y_distance = 0;

	object_2 = OBJECT(object->stage_7_boss.target);
	if ((int16_t)object->x < (int16_t)object_2->x)
	{
		if ((object->attributes & OBJECT_FACES_LEFT) != 0u)
		{
			object->stage_7_boss.walk_time++;
			return 0u;
		}
	}
	else if ((object->attributes & OBJECT_FACES_LEFT) == 0u)
	{
		object->stage_7_boss.walk_time++;
		return 0u;
	}
	x_difference = object->x - object_2->x;
	x_distance = x_difference < 0 ? -x_difference : x_difference;
	if (x_distance > 0x40)
	{
		walk_time = object->stage_7_boss.walk_time;
		if (walk_time < stage_7_boss_charge_waits_by_players[ram.player_count - 1])
		{
			object->stage_7_boss.walk_time++;
			return 0u;
		}
		object->x_speed = 0;
		object->y_speed = 0;
		object->stage_7_boss.walk_time = 0;
		object->state = STAGE_7_BOSS_CHARGE;
		object->action = STAGE_7_BOSS_WIND_UP;
		stage_7_boss_set_animation(object, 3u);
		stage_7_boss_set_hit_box(object, 2u, &object_2, &x_offset);
		find_nearest_player(object, &object_2, x_offset, &x_offset, &action_started);
		object->stage_7_boss.charge_direction = vector_direction_to_offset(object, object_2, x_offset);
		vector_set_speed_by_direction(object, object->stage_7_boss.charge_direction, 0x40u);
		object->stage_7_boss.charge_time = 0xA0u;
		return 1u;
	}
	y_difference = object->y - object_2->y;
	y_distance = y_difference < 0 ? -y_difference : y_difference;
	if (y_distance > 8)
	{
		object->stage_7_boss.walk_time++;
		return 0u;
	}
	object_2 = OBJECT(object->stage_7_boss.target);
	if ((object_2->state & 0x80u) != 0u)
		return stage_7_boss_go_idle(object);
	object->action_step = 0u;
	object->x_speed = 0;
	object->y_speed = 0;
	object->state = STAGE_7_BOSS_ATTACK;
	object->action = 0u;
	stage_7_boss_set_animation(object, 1u);
	stage_7_boss_face_target(object);
	if (ram.random_number < stage_7_boss_quick_attack_chances_by_players[ram.player_count - 1] || (uint8_t)(object->stage_7_boss.last_health - object->vitality) >= 0x14u)
	{
		object->stage_7_boss.last_health = object->vitality;
		return 1u;
	}
	object->action_step = 0x20u;
	return 1u;
}

/* Stage 7's boss: keeps its target a while, then takes the nearest player; with none present, goes idle. */
void stage_7_boss_pick_target(struct object *object)
{
	uint8_t ignored8 = 0;
	uint32_t player_found = 0;
	struct object *target_player = NULL, *nearest = NULL;

	find_nearest_player(object, &nearest, ignored8, &ignored8, &player_found);
	if (player_found == 0u)
	{
		stage_7_boss_go_idle(object);
		return;
	}
	target_player = OBJECT(object->stage_7_boss.target);
	if (target_player->flags == OBJECT_FREE || (target_player->state & 0x80u) != 0u || object->stage_7_boss.target_wait == 0u)
	{
		object->stage_7_boss.target_wait = 0x40u;
		object->stage_7_boss.target = ADDRESS(nearest);
		return;
	}
	object->stage_7_boss.target_wait--;
}

/* Stage 7's boss takes the direction to the side of its target and the direction to the target itself. */
void stage_7_boss_aim(struct object *object)
{
	uint8_t side_offset = 0;
	struct object *target_player = NULL;

	target_player = OBJECT(object->stage_7_boss.target);
	if ((int16_t)target_player->x < (int16_t)object->x)
		side_offset = 0x20u;
	else
		side_offset = 0xE0u;
	object->stage_7_boss.side_direction = vector_direction_to_offset(object, target_player, side_offset);
	object->stage_7_boss.direction = vector_direction_to(object, target_player);
}

/* Stage 7's boss: turns to face its target. */
void stage_7_boss_face_target(struct object *object)
{
	if (object->stage_7_boss.direction >= 0x40u && object->stage_7_boss.direction < 0xC0u)
	{
		object->attributes |= OBJECT_FACES_LEFT;
		return;
	}
	object->attributes &= ~OBJECT_FACES_LEFT;
}

/* Stage 7's boss: sets the given animation (stage_7_boss_animations). */
uint32_t stage_7_boss_set_animation(struct object *object, uint8_t animation_number)
{
	object->kind = stage_7_boss_animations[animation_number & 0x7Fu].kind;
	object->animation = stage_7_boss_animations[animation_number & 0x7Fu].animation | ANIMATION_RESTART;
	return (animation_number & 0x80u) != 0u;
}

/* Stage 7's boss: sets the given hit box (stage_7_boss_hit_boxes). */
void stage_7_boss_set_hit_box(struct object *object, uint8_t box_number, struct object **p_box_end, uint8_t *p_box_number)
{
	const struct hit_box *box_record = NULL;

	box_record = &stage_7_boss_hit_boxes[box_number];
	object->damage = box_record->damage;
	object->attack = box_record->attack;
	object->box_width = box_record->box_width;
	object->box_depth = box_record->box_depth;
	object->box_height = box_record->box_height;
	object->box_dx = box_record->box_dx;
	*p_box_end = OBJECT(data_place(box_record + 1));
	object->box_dy = box_record->box_dy;
	object->box_dz = box_record->box_dz;
	*p_box_number = box_record->box_dz;
}

/* Stage 7's boss: stops it at the left and right edges of its area. */
void stage_7_boss_keep_in_x(struct object *object)
{
	int16_t next_stage_x = 0;
	uint32_t moved_x = 0, moved_stage_x = 0;

	moved_x = ((object->x << 8) | object->x_fraction) + object->x_speed;
	ram.area_next_x = moved_x >> 8;
	ram.area_next_x_fraction = moved_x;
	moved_stage_x = moved_x + ((ram.camera_x << 8) | ram.camera_x_fraction);
	ram.area_next_stage_x_low = moved_stage_x;
	next_stage_x = moved_stage_x >> 8;
	if (next_stage_x <= 0x8B0 || next_stage_x >= 0xA0F)
		object->x_speed = 0;
}

/* Stage 7's boss: stops it at the front and back edges of its area. */
void stage_7_boss_keep_in_y(struct object *object)
{
	uint32_t borrow = 0, moved_y = 0;
	uint16_t y_low_and_fraction = 0, camera_y_low_and_fraction = 0;
	int16_t screen_y = 0;

	if (object->state != STAGE_7_BOSS_ENTRANCE)
	{
		moved_y = (((uint16_t)object->y << 8) | object->y_fraction) + object->y_speed;
		ram.area_next_y_low = moved_y;
		ram.area_next_y_high = moved_y >> 16;
		y_low_and_fraction = moved_y;
		camera_y_low_and_fraction = (((ram.camera_y & 0xFFu) << 8) | ram.camera_y_fraction);
		borrow = y_low_and_fraction < camera_y_low_and_fraction;
		ram.area_next_y_low = y_low_and_fraction - camera_y_low_and_fraction;
		screen_y = (((ram.camera_y >> 8) + (moved_y >> 16) + borrow) << 8) | ram.area_next_y_pixels;
		if (screen_y <= 0x78 || screen_y >= 0xC8)
			object->y_speed = 0;
	}
}

/* Stage 7's boss: every so often by the rank, sends some of its idle helpers to throw. */
void stage_7_boss_order_throws(struct object *object)
{
	uint8_t other_enemy_count = 0, throws_allowed = 0, throws_wanted = 0;
	int16_t attack_time = 0;

	if (object->state != STAGE_7_BOSS_ENTRANCE && object->vitality != 0u)
	{
		object->stage_7_boss.throw_wait++;
		attack_time = stage_7_boss_helper_attack_times_by_rank[ram.rank / 2];
		if (attack_time <= object->stage_7_boss.throw_wait)
		{
			object->stage_7_boss.throw_wait = 0;
			ram.throw_helper = ram.random_number & 3u;
			other_enemy_count = ram.enemies_present_last_frame - 1u;
			throws_allowed = ((uint8_t)(ram.player_count - 1u) >> 1) + 1u;
			throws_wanted = throws_allowed - other_enemy_count;
			if (throws_allowed != other_enemy_count && throws_wanted >> 7 == 0u)
			{
				ram.helper_throws_left = throws_wanted;
				do
				{
					stage_7_boss_order_throw(object, ram.throw_helper & 3u);
					ram.throw_helper++;
				} while (--ram.helper_throws_left != 0u);
			}
		}
	}
}

/* Stage 7's boss: the given helper, if idle, gets its missile and starts throwing. */
void stage_7_boss_order_throw(struct object *object, uint8_t helper_number)
{
	struct object *ignored_object_2 = NULL;
	uint32_t slot_found = 0;
	struct object *helper = NULL;
	struct object_variable *helper_link = NULL;

	helper_link = AFTER(OBJECT_VARIABLE(ADDRESS(&object->stage_7_boss.helper_3)), helper_number);
	helper = OBJECT(helper_link->object);
	if (helper->state != STAGE_7_BOSS_HELPER_IDLE)
		return;
	vector_spawn_child(helper, &ignored_object_2, &slot_found, stage_7_boss_order_throw_child);
	if (slot_found)
		helper->state = STAGE_7_BOSS_HELPER_ATTACK;
}

/* Stage 7's boss stands and goes back to walking. */
void stage_7_boss_stand(struct object *object)
{
	uint8_t ignored8 = 0;
	struct object *box_end = NULL;

	stage_7_boss_set_animation(object, 1u);
	stage_7_boss_set_hit_box(object, 0u, &box_end, &ignored8);
	object->flags = (object->flags | OBJECT_HITTABLE) & ~OBJECT_INVULNERABLE;
	object->state = STAGE_7_BOSS_WALK;
	object->action = 0u;
	object->action_step = 0u;
}

/* Stage 7's boss has no target left: waits. */
uint32_t stage_7_boss_go_idle(struct object *object)
{
	uint32_t animation_high_bit = 0;

	object->state = STAGE_7_BOSS_IDLE;
	object->action = 0u;
	animation_high_bit = stage_7_boss_set_animation(object, 0xAu);
	object->flags &= ~OBJECT_HITTABLE;
	return animation_high_bit;
}

/* Stage 7's boss takes a hit: flashes; with no health left it is knocked down; on a heavy hit (or every
   third) it jumps away to the middle or is knocked down, else it flinches. */
void stage_7_boss_take_hit(struct object *object)
{
	uint8_t box_number = 0;
	struct object *ignored_object = NULL;
	struct object *striker = NULL;

	striker = OBJECT(object->hit_by);
	striker->player.blow_landed = 1;
	striker->player.object_hit = ADDRESS(object);
	object->flags &= ~(OBJECT_HITTABLE | OBJECT_INVULNERABLE);
	object->x_speed = 0;
	object->y_speed = 0;
	object->z_speed = 0;
	ram.palette_request_kind = PALETTE_REQUEST_EFFECT;
	vector_palette_request(0x28u);
	vector_queue_sound(SOUND_BOSS_HIT);
	stage_7_boss_set_hit_box(object, 0u, &ignored_object, &box_number);
	if (object->vitality == 0u)
	{
		vector_queue_sound_unless_attract(SOUND_BOSS_HIT);
		stage_7_boss_set_animation(object, 5u);
		object->state = STAGE_7_BOSS_KNOCKED_DOWN;
		object->action = STAGE_7_BOSS_JUMP_RISE;
		object->y_speed = 0;
		object->z_speed = 0x400;
		if (object->stage_7_boss.direction < 0x40u || object->stage_7_boss.direction >= 0xC0u)
		{
			object->x_speed = -0x300;
			return;
		}
		object->x_speed = 0x300;
		return;
	}
	if (object->hit != HIT_SEND_FLYING && object->stage_7_boss.hits != 2u)
	{
		object->stage_7_boss.hits++;
		stage_7_boss_set_animation(object, 4u);
		object->state = STAGE_7_BOSS_FLINCH;
		object->action = STAGE_7_BOSS_JUMP_RISE;
		return;
	}
	object->stage_7_boss.hits = 0u;
	if (stage_7_boss_jump_away_chances_by_players[ram.player_count - 1] < ram.random_number)
	{
		stage_7_boss_set_animation(object, 5u);
		object->state = STAGE_7_BOSS_KNOCKED_DOWN;
		object->action = STAGE_7_BOSS_JUMP_RISE;
		object->y_speed = 0;
		object->z_speed = 0x400;
		if (object->stage_7_boss.direction < 0x40u || object->stage_7_boss.direction >= 0xC0u)
		{
			object->x_speed = -0x300;
			return;
		}
		object->x_speed = 0x300;
		return;
	}
	object->flags = (object->flags & ~OBJECT_HITTABLE) | OBJECT_IN_AIR;
	if ((int16_t)object->x <= 0xE0)
	{
		object->attributes |= OBJECT_FACES_LEFT;
		object->x_speed = 0x300;
	}
	else
	{
		object->attributes &= ~OBJECT_FACES_LEFT;
		object->x_speed = -0x300;
	}
	object->z_speed = 0x900;
	stage_7_boss_set_animation(object, 9u);
	object->state = STAGE_7_BOSS_JUMP_AWAY;
	object->action = 0u;
}
