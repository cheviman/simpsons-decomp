/**
 *    Name:        bosses/krusty_balloon.c
 *    Description: the krusty balloon (stage 2's boss) and what it throws
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Stage 2's boss: checks its hits, runs its state (coming in, chasing, attacking, throwing, stomping,
   waiting, flinching, knocked up, beaten), stays in the arena and changes colour as its health drops. */
void krusty_balloon(struct object *object)
{
	object->flags |= OBJECT_ZOOMED;
	krusty_balloon_check_hit(object);
	switch (object->state & 0x7Fu)
	{
	case KRUSTY_BALLOON_COME_IN:
		krusty_balloon_come_in(object);
		break;
	case KRUSTY_BALLOON_CHASE:
		krusty_balloon_chase(object);
		break;
	case KRUSTY_BALLOON_ATTACK:
		krusty_balloon_attack(object);
		break;
	case KRUSTY_BALLOON_VOLLEY:
		krusty_balloon_volley(object);
		break;
	case KRUSTY_BALLOON_STOMPING:
		krusty_balloon_stomping(object);
		break;
	case KRUSTY_BALLOON_WAIT_FOR_TARGET:
		krusty_balloon_wait_for_target(object);
		break;
	case KRUSTY_BALLOON_BEATEN & 0x7Fu:
		krusty_balloon_beaten(object);
		break;
	case KRUSTY_BALLOON_KNOCKED_UP & 0x7Fu:
		krusty_balloon_knocked_up(object);
		break;
	case KRUSTY_BALLOON_FLINCH & 0x7Fu:
		krusty_balloon_flinch(object);
		break;
	}
	krusty_balloon_keep_in_arena_x(object);
	krusty_balloon_keep_in_arena_y(object);
	boss_shade_by_vitality(object, krusty_balloon_gauge_piece_health_by_players[ram.player_count - 1], 1u);
}

/* What the krusty balloon throws: when hit it stops and bursts; runs its state (flying, drifting,
   opening, falling, vanishing). */
void krusty_balloon_shot(struct object *object)
{
	if ((object->flags & OBJECT_WAS_HIT) != 0u)
	{
		object->x_speed = 0;
		object->y_speed = 0;
		object->z_speed = 0;
		krusty_balloon_shot_burst(object);
	}
	switch (object->state & 0x7Fu)
	{
	case KRUSTY_BALLOON_SHOT_FLY:
		krusty_balloon_shot_fly(object);
		return;
	case KRUSTY_BALLOON_SHOT_DRIFT:
		krusty_balloon_shot_drift(object);
		return;
	case KRUSTY_BALLOON_SHOT_OPEN:
		krusty_balloon_shot_open(object);
		return;
	case KRUSTY_BALLOON_SHOT_FALL:
		krusty_balloon_shot_fall(object);
		return;
	case KRUSTY_BALLOON_SHOT_VANISH & 0x7Fu:
		krusty_balloon_shot_vanish(object);
		return;
	}
	unreachable();
}

/* Beaten: runs its step while it drifts toward the middle of the screen at 4 pixels a frame. */
void krusty_balloon_beaten(struct object *object)
{
	switch (object->krusty_balloon.step & 0x7Fu)
	{
	case KRUSTY_BALLOON_DEFLATE:
		krusty_balloon_deflate(object);
		break;
	case KRUSTY_BALLOON_BEATEN_WAIT:
		krusty_balloon_beaten_wait(object);
		break;
	case KRUSTY_BALLOON_WAIT_FOR_PLAYERS:
		krusty_balloon_wait_for_players(object);
		break;
	case KRUSTY_BALLOON_FALL_AND_LAND:
		krusty_balloon_fall_and_land(object);
		break;
	}
	object->x_speed = 0x400;
	if ((int16_t)object->x > 0xD0)
		object->x_speed = -object->x_speed;
}

/* Beaten, first step: shrinks a step a frame down to a zoom of 32, then waits 32 frames. */
void krusty_balloon_deflate(struct object *object)
{
	if (object->zoom_x < 0x20u)
	{
		object->krusty_balloon.balloon_timer = 0x20u;
		object->krusty_balloon.step++;
		return;
	}
	object->zoom_x--;
	object->zoom_y--;
}

/* Beaten, second step: after its wait asks the players to stop and goes on. */
void krusty_balloon_beaten_wait(struct object *object)
{
	if (--object->krusty_balloon.balloon_timer == 0u)
	{
		ram.players_stop_request = 1u;
		object->krusty_balloon.step++;
	}
}

/* Beaten: waits until every player stands idle, then notes the players in the game and goes on. */
void krusty_balloon_wait_for_players(struct object *object)
{
	if (ram.players_all_idle != 0u)
	{
		ram.players_present = ram.players_playing;
		object->krusty_balloon.step++;
	}
}

/* Beaten, last step: falls with gravity; landing, stops the music, sounds, shakes the screen, is kept
   for the stage and marks the boss beaten, so the stage step goes on. */
void krusty_balloon_fall_and_land(struct object *object)
{
	if (vector_apply_gravity(object) == 0u)
		return;
	object->points |= POINTS_DUE | 1u;
	vector_queue_sound(SOUND_STOP);
	vector_queue_sound(SOUND_BURST);
	ram.screen_shake_on = 1u;
	ram.screen_shake_kind = 0u;
	ram.stage_kept_object = ADDRESS(object);
	ram.boss_beaten = 1u;
	ram.step_phase++;
	ram.step_subphase = 1u;
	ram.step_countdown = 0u;
}

/* Knocked up: runs its step, flying up and then stomping. */
void krusty_balloon_knocked_up(struct object *object)
{
	switch (object->krusty_balloon.step & 0x7Fu)
	{
	case KRUSTY_BALLOON_FLY_UP:
		krusty_balloon_fly_up(object);
		return;
	case KRUSTY_BALLOON_KNOCKED_UP_STOMP:
		krusty_balloon_knocked_up_stomp(object);
		return;
	}
}

/* Knocked up, step 0: bounces off the screen's sides until it is 80 high; there it stops and is beaten
   when its health is at krusty_balloon_beaten_health_by_players or below, else goes on. */
void krusty_balloon_fly_up(struct object *object)
{
	int16_t balloon_x = 0;

	if (object->z < 0x80)
	{
		balloon_x = object->x;
		if (balloon_x < 0x40 || balloon_x > 0x17F)
		{
			object->x_speed = -object->x_speed;
			return;
		}
		return;
	}
	object->x_speed = 0;
	object->z_speed = 0;
	if (krusty_balloon_beaten_health_by_players[ram.player_count - 1] < object->vitality)
	{
		object->krusty_balloon.step++;
		balloon_x = object->x;
		if (balloon_x < 0x40 || balloon_x > 0x17F)
		{
			object->x_speed = -object->x_speed;
			return;
		}
		return;
	}
	object->x_speed = 0;
	object->y_speed = 0;
	object->z_speed = 0;
	object->points = OBJECT(object->hit_by)->shadow_player & ~SHADOW;
	object->vitality = 0u;
	object->state = KRUSTY_BALLOON_BEATEN;
	object->krusty_balloon.step = 0u;
	object->krusty_balloon.squash_step = 0u;
}

/* Knocked up, step 1: drops onto its target (krusty_balloon_stomp). */
void krusty_balloon_knocked_up_stomp(struct object *object)
{
	krusty_balloon_stomp(object, OBJECT(data_place(krusty_balloon_knocked_up_actions)));
}

/* Flinching (state -1): wobbles through its four squash steps, then goes back to chasing. */
void krusty_balloon_flinch(struct object *balloon)
{
	if (krusty_balloon_wobble(balloon))
	{
		krusty_balloon_start_chase(balloon);
		return;
	}
}

/* Coming in: runs its step. */
void krusty_balloon_come_in(struct object *object)
{
	switch (object->krusty_balloon.step & 0x7Fu)
	{
	case KRUSTY_BALLOON_APPEAR:
		krusty_balloon_appear(object);
		return;
	case KRUSTY_BALLOON_RISE:
		krusty_balloon_rise(object);
		return;
	case KRUSTY_BALLOON_DRIFT_AWAY:
		krusty_balloon_drift_away(object);
		return;
	case KRUSTY_BALLOON_DRIFT_BACK:
		krusty_balloon_drift_back(object);
		return;
	case KRUSTY_BALLOON_LAND:
		krusty_balloon_land(object);
		return;
	case KRUSTY_BALLOON_BOUNCE_UP:
		krusty_balloon_bounce_up(object);
		return;
	}
}

/* Coming in, first step: once the stage stops scrolling, appears below the floor at x 192 rising,
   zoomed, with 160 health, starts its palette effects and marks the boss as arrived. */
void krusty_balloon_appear(struct object *object)
{
	object->entrance_pending = 1u;
	if (ram.stage_scrolls_on != 0u)
		return;
	object->flags = OBJECT_SHOWN | OBJECT_ZOOMED | OBJECT_IN_AIR;
	object->shadow_player = 1u;
	krusty_balloon_set_animation(object, 0u);
	krusty_balloon_set_hit_box(object, 0u);
	object->x = 0xC0u;
	object->y = 0x100u + ram.camera_y;
	object->z = -0x40;
	object->z_speed = 0x100;
	object->zoom_x = 0x60u;
	object->zoom_y = 0x60u;
	object->attributes = OBJECT_PRIORITY_2;
	object->krusty_balloon.balloon_timer = 0x80u;
	object->shadow_player = 1u;
	object->vitality = 0xA0u;
	object->krusty_balloon.last_attack_health = 0xA0u;
	object->entrance_pending = 0u;
	ram.palette_request_kind = PALETTE_REQUEST_EFFECT;
	vector_palette_request(0x18u);
	ram.palette_request_kind = PALETTE_REQUEST_EFFECT;
	vector_palette_request(0x19u);
	ram.palette_request_kind = PALETTE_REQUEST_EFFECT;
	vector_palette_request(0x1Au);
	ram.boss_arrived++;
	object->krusty_balloon.step++;
}

/* Coming in, second step: after the 128 frames it rises, plays a sound and starts drifting back for 192
   frames. */
void krusty_balloon_rise(struct object *object)
{
	if (--object->krusty_balloon.balloon_timer != 0u)
		return;
	vector_queue_sound_unless_attract(SOUND_BOSS_LAUGHS);
	object->y_speed = -0x80;
	object->krusty_balloon.balloon_timer = 0xC0u;
	object->attributes = 0u;
	object->z_speed = 0;
	object->krusty_balloon.step++;
}

/* Coming in, third step: shrinks a step every 4 frames as it goes back; then comes forward at half a
   pixel a frame for 80 frames. */
void krusty_balloon_drift_away(struct object *object)
{
	if (--object->krusty_balloon.balloon_timer == 0u)
	{
		object->y_speed = 0x80;
		object->krusty_balloon.balloon_timer = 0x50u;
		object->krusty_balloon.step++;
		return;
	}
	if ((ram.frame_count & 3u) == 0u)
	{
		object->zoom_x--;
		object->zoom_y = object->zoom_x;
	}
}

/* Coming in, step 3: grows a step every 4 frames as it comes forward; then stops at zoom 40. */
void krusty_balloon_drift_back(struct object *object)
{
	if (--object->krusty_balloon.balloon_timer == 0u)
	{
		object->zoom_x = 0x40u;
		object->zoom_y = 0x40u;
		object->y_speed = 0;
		object->krusty_balloon.step++;
		return;
	}
	if ((ram.frame_count & 3u) == 0u)
	{
		object->zoom_x++;
		object->zoom_y = object->zoom_x;
	}
}

/* Coming in, fifth step: falls with gravity; landing, plays a sound, shakes the screen and takes its
   body's hit box. */
void krusty_balloon_land(struct object *object)
{
	if (vector_apply_gravity(object) == 0u)
		return;
	vector_queue_sound(SOUND_CRASH);
	ram.screen_shake_on = 1u;
	object->flags |= OBJECT_HITTABLE | OBJECT_IN_AIR;
	krusty_balloon_set_hit_box(object, 1u);
	object->krusty_balloon.step++;
}

/* Coming in, step 5: bounces up off the floor (krusty_balloon_rebound), and from there chases. */
void krusty_balloon_bounce_up(struct object *object)
{
	object->flags &= ~OBJECT_HITTABLE;
	switch (object->krusty_balloon.squash_step & 0x7Fu)
	{
	case KRUSTY_BALLOON_REBOUND:
		krusty_balloon_rebound(object);
		return;
	case KRUSTY_BALLOON_REBOUND_END:
		krusty_balloon_rebound_end(object);
		return;
	}
}

/* Chasing (state 1): attacks when over its target, else keeps its target, faces it and flies toward it
   at the speed the game's rank gives. */
void krusty_balloon_chase(struct object *object)
{
	uint32_t chase_ended = 0;

	krusty_balloon_check_over_target(object, &chase_ended);
	if (chase_ended)
		return;
	krusty_balloon_keep_target(object);
	if (object->animation != 1u)
		krusty_balloon_set_animation(object, 1u);
	krusty_balloon_aim(object);
	vector_set_speed_by_direction(object, object->krusty_balloon.direction, krusty_balloon_speeds_by_rank[ram.rank >> 1]);
}

/* Attacking: runs its step. */
void krusty_balloon_attack(struct object *object)
{
	switch (object->krusty_balloon.step & 0x7Fu)
	{
	case KRUSTY_BALLOON_ATTACK_START:
		krusty_balloon_attack_start(object);
		return;
	case KRUSTY_BALLOON_ATTACK_HIT:
		krusty_balloon_attack_hit(object);
		return;
	case KRUSTY_BALLOON_ATTACK_END:
		krusty_balloon_attack_end(object);
		return;
	}
}

/* Attacking, first step: after its wait shows its attack animation and can not be hurt. */
void krusty_balloon_attack_start(struct object *object)
{
	if (object->krusty_balloon.balloon_timer != 0u)
	{
		object->krusty_balloon.balloon_timer--;
		return;
	}
	krusty_balloon_set_animation(object, 2u);
	object->flags |= OBJECT_INVULNERABLE;
	object->krusty_balloon.step++;
}

/* Attacking, second step: at the animation's event gives its attack object a hit box; at its end takes
   back its body's hit box and waits 32 frames. */
void krusty_balloon_attack_hit(struct object *object)
{
	uint8_t own_box = 0;
	struct object *attack = NULL;

	attack = OBJECT(object->krusty_balloon.attack_object);
	attack->flags &= ~OBJECT_HITTABLE;
	own_box = 0u;
	if ((object->animation_flags & ANIMATION_MARK) != 0u)
	{
		attack->flags |= OBJECT_HITTABLE;
		krusty_balloon_set_hit_box(attack, 4u);
		own_box = 1u;
	}
	krusty_balloon_set_hit_box(object, own_box);
	if ((object->animation_flags & ANIMATION_ENDED) == 0u)
		return;
	krusty_balloon_set_hit_box(object, 0u);
	object->action_step = 0x20u;
	object->action++;
}

/* Attacking, step 2: after its wait removes the attack object and goes back to chasing. */
void krusty_balloon_attack_end(struct object *object)
{
	if (--object->krusty_balloon.balloon_timer != 0u)
		return;
	OBJECT(object->krusty_balloon.attack_object)->flags = OBJECT_FREE;
	object->krusty_balloon.attack_object = 0u;
	krusty_balloon_start_chase(object);
	krusty_balloon_keep_target(object);
}

/* Throwing: runs its step. */
void krusty_balloon_volley(struct object *object)
{
	switch (object->krusty_balloon.step & 0x7Fu)
	{
	case KRUSTY_BALLOON_VOLLEY_TAKE_POSITION:
		krusty_balloon_volley_take_position(object);
		return;
	case KRUSTY_BALLOON_VOLLEY_THROW:
		krusty_balloon_volley_throw(object);
		return;
	case KRUSTY_BALLOON_VOLLEY_PAUSE:
		krusty_balloon_volley_pause(object);
		return;
	case KRUSTY_BALLOON_VOLLEY_WAIT:
		krusty_balloon_volley_wait(object);
		return;
	case KRUSTY_BALLOON_VOLLEY_SHRINK:
		krusty_balloon_volley_shrink(object);
		return;
	}
}

/* Throwing, first step: flies to x 224, 256 pixels below the camera and 56 high, growing as it goes;
   there it plays a sound and readies its throws. */
void krusty_balloon_volley_take_position(struct object *object)
{
	uint8_t zoom = 0;
	int16_t x_difference = 0, x_distance = 0;

	object->krusty_balloon.volleys = 0u;
	x_difference = object->x - 0xE0u;
	x_distance = x_difference < 0 ? -x_difference : x_difference;
	if (x_distance > 0x10)
		object->x_speed = 0;
	if ((int16_t)(0x100u + ram.camera_y) <= object->y)
		object->y_speed = 0;
	if (object->z >= 0x38)
		object->z_speed = 0;
	zoom = object->zoom_x;
	if (zoom <= 0x60u)
	{
		zoom++;
		object->zoom_x = zoom;
		object->zoom_y = zoom;
	}
	if (object->x_speed != 0u || object->y_speed != 0u || object->z_speed != 0u || object->zoom_x <= 0x60u)
		return;
	vector_queue_sound(SOUND_BOSS_LAUGHS);
	object->flags &= ~OBJECT_IN_AIR;
	object->krusty_balloon.throws = 0u;
	object->krusty_balloon.balloon_timer = 4u;
	object->krusty_balloon.throw_side = 0u;
	object->krusty_balloon.step++;
}

/* Throwing, second step: every 4 to 11 frames throws a shot, right, at random and left in turn; on the
   twelfth count, or when there is no room for a shot, goes on. */
void krusty_balloon_volley_throw(struct object *object)
{
	if (--object->krusty_balloon.balloon_timer != 0u)
		return;
	if (++object->krusty_balloon.throws == 0xCu)
	{
		krusty_balloon_set_animation(object, 0u);
		object->krusty_balloon.balloon_timer = 1u;
		object->krusty_balloon.step++;
		return;
	}
	if (krusty_balloon_throw(object, object->krusty_balloon.throw_side))
	{
		krusty_balloon_set_animation(object, 0u);
		object->krusty_balloon.balloon_timer = 1u;
		object->krusty_balloon.step++;
		return;
	}
	krusty_balloon_set_animation(object, 4u + object->krusty_balloon.throw_side);
	if (++object->krusty_balloon.throw_side == 3u)
		object->krusty_balloon.throw_side = KRUSTY_BALLOON_THROW_RIGHT;
	object->krusty_balloon.balloon_timer = (ram.random_number & 7u) + 4u;
}

/* Throwing, third step: after a frame waits 64 more and counts the volley. */
void krusty_balloon_volley_pause(struct object *object)
{
	if (--object->krusty_balloon.balloon_timer == 0u)
	{
		object->krusty_balloon.balloon_timer = 0x40u;
		object->krusty_balloon.volleys++;
		object->krusty_balloon.step++;
	}
}

/* Throwing, step 3: waits. */
void krusty_balloon_volley_wait(struct object *object)
{
	if (--object->krusty_balloon.balloon_timer == 0u)
		object->krusty_balloon.step++;
}

/* Throwing, step 4: shrinks a step a frame back to zoom 40, then drops onto its target. */
void krusty_balloon_volley_shrink(struct object *object)
{
	uint8_t zoom = 0;

	zoom = object->zoom_x - 1u;
	if (zoom > 0x40u)
	{
		object->zoom_x = zoom;
		object->zoom_y = zoom;
		return;
	}
	object->y = 0xFFu - ram.camera_y;
	object->zoom_x = 0x40u;
	object->zoom_y = 0x40u;
	krusty_balloon_stomp(object, OBJECT(data_place(krusty_balloon_volley_actions)));
}

/* Stomping: runs its step. */
void krusty_balloon_stomping(struct object *object)
{
	switch (object->krusty_balloon.step & 0x7Fu)
	{
	case KRUSTY_BALLOON_STOMP_LAND:
		krusty_balloon_stomp_land(object);
		return;
	case KRUSTY_BALLOON_STOMP_BOUNCE:
		krusty_balloon_stomp_bounce(object);
		return;
	}
}

/* Stomping, first step: falls with gravity, not above y 144; landing, plays a sound, shakes the screen
   and takes its body's hit box. */
void krusty_balloon_stomp_land(struct object *object)
{
	if (vector_apply_gravity(object) == 0u)
	{
		if (object->y < 0x90)
			object->y = 0x90;
		return;
	}
	vector_queue_sound(SOUND_CRASH);
	object->x_speed = 0;
	object->y_speed = 0;
	ram.screen_shake_on = 1u;
	object->flags |= OBJECT_HITTABLE | OBJECT_IN_AIR;
	krusty_balloon_set_hit_box(object, 1u);
	object->krusty_balloon.step++;
	if (object->y < 0x90)
		object->y = 0x90;
}

/* Stomping, step 1: bounces up off the floor (krusty_balloon_rebound), and from there chases. */
void krusty_balloon_stomp_bounce(struct object *object)
{
	switch (object->krusty_balloon.squash_step & 0x7Fu)
	{
	case KRUSTY_BALLOON_REBOUND:
		krusty_balloon_rebound(object);
		return;
	case KRUSTY_BALLOON_REBOUND_END:
		krusty_balloon_rebound_end(object);
		return;
	}
}

/* Without a target: waits while the target it had is in play and down; else goes back to the stomp it
   was in or to chasing. */
void krusty_balloon_wait_for_target(struct object *object)
{
	uint8_t saved_state = 0;
	struct object *target_player = NULL;

	target_player = OBJECT(object->krusty_balloon.target);
	if (target_player->flags != OBJECT_FREE && (target_player->state & 0x80u) != 0u)
		return;
	saved_state = object->krusty_balloon.saved_state;
	if (saved_state != 4u)
	{
		krusty_balloon_start_chase(object);
		krusty_balloon_keep_target(object);
		return;
	}
	object->state = saved_state;
	object->krusty_balloon.step = object->krusty_balloon.saved_step;
}

/* When a player's strike hits it, removes its attack object and reacts to the hit. */
void krusty_balloon_check_hit(struct object *object)
{
	if ((object->flags & OBJECT_WAS_HIT) == 0u || object->hit == HIT_NONE || (object->hit & 0x80u) != 0u)
		return;
	if (object->krusty_balloon.attack_object != 0u)
	{
		OBJECT(object->krusty_balloon.attack_object)->flags = OBJECT_FREE;
		object->krusty_balloon.attack_object = 0u;
	}
	krusty_balloon_hit(object);
}

/* Starts an attack when its target is just in front of it (up to 10 in y) and 10 to 40 away in x;
   without a target in play waits for one. */
void krusty_balloon_check_over_target(struct object *object, uint32_t *p_chase_ended)
{
	uint32_t chase_ended = 0;
	int16_t distance = 0, y_difference = 0, x_difference = 0;
	struct object *other_object = NULL;

	other_object = OBJECT(object->krusty_balloon.target);
	if (other_object->flags == OBJECT_FREE || (other_object->state & 0x80u) != 0u)
		chase_ended = krusty_balloon_lose_target(object);
	else
	{
		y_difference = object->y - other_object->y;
		if (y_difference < 0 || y_difference > 0x10)
			chase_ended = 0u;
		else
		{
			x_difference = object->x - other_object->x;
			distance = x_difference < 0 ? -x_difference : x_difference;
			if (distance > 0x40 || distance < 0x10)
				chase_ended = 0u;
			else
			{
				object->x_speed = 0;
				object->y_speed = 0;
				vector_find_free_slot(0u, &other_object, &chase_ended);
				if (chase_ended)
				{
					other_object->type = 4;
					other_object->x = object->x;
					other_object->y = object->y;
					other_object->z = object->z;
					object->krusty_balloon.attack_object = ADDRESS(other_object);
					object->krusty_balloon.balloon_timer = 0u;
					object->state = KRUSTY_BALLOON_ATTACK;
					object->krusty_balloon.step = 0u;
					object->krusty_balloon.squash_step = 0u;
					krusty_balloon_set_animation(object, 0u);
					if (ram.random_number < krusty_balloon_quick_attack_chances_by_players[ram.player_count - 1] || (uint8_t)(object->krusty_balloon.last_attack_health - object->vitality) >= 0xCu)
					{
						object->krusty_balloon.last_attack_health = object->vitality;
						chase_ended = 1u;
					}
					else
					{
						object->krusty_balloon.balloon_timer = 0x20u;
						chase_ended = 1u;
					}
				}
			}
		}
	}
	*p_chase_ended = chase_ended;
}

/* Starts one of krusty_balloon_animations, kind and animation, on the object. */
void krusty_balloon_set_animation(struct object *object, uint8_t animation_number)
{
	object->kind = krusty_balloon_animations[animation_number].kind;
	object->animation = krusty_balloon_animations[animation_number].animation | ANIMATION_RESTART;
}

/* Gives the object one of krusty_balloon_hit_boxes. */
void krusty_balloon_set_hit_box(struct object *object, uint8_t box_number)
{
	const struct hit_box *box_record = NULL;

	box_record = &krusty_balloon_hit_boxes[box_number];
	object->damage = box_record->damage;
	object->attack = box_record->attack;
	object->box_width = box_record->box_width;
	object->box_depth = box_record->box_depth;
	object->box_height = box_record->box_height;
	object->box_dx = box_record->box_dx;
	object->box_dy = box_record->box_dy;
	object->box_dz = box_record->box_dz;
}

/* Takes the direction toward the side of its target and the direction to the target itself. */
void krusty_balloon_aim(struct object *object)
{
	uint8_t side_offset = 0;
	struct object *target_player = NULL;

	target_player = OBJECT(object->krusty_balloon.target);
	if ((int16_t)target_player->x < (int16_t)object->x)
		side_offset = 0x40u;
	else
		side_offset = 0xC0u;
	object->krusty_balloon.direction = vector_direction_to_offset(object, target_player, side_offset);
	object->target_dy = (object->target_dy & 0xFFu) | (vector_direction_to(object, target_player) << 8);
}

/* Keeps its target for 64 frames, or until it is gone or down, then takes the nearest player; with no
   player found, waits for one. */
void krusty_balloon_keep_target(struct object *object)
{
	uint8_t ignored8 = 0;
	uint32_t player_found = 0;
	struct object *target_player = NULL, *target = NULL;

	find_nearest_player(object, &target, ignored8, &ignored8, &player_found);
	if (player_found == 0u)
	{
		krusty_balloon_lose_target(object);
		return;
	}
	target_player = OBJECT(object->krusty_balloon.target);
	if (target_player->flags == OBJECT_FREE || (target_player->state & 0x80u) != 0u || object->krusty_balloon.target_time == 0u)
	{
		object->krusty_balloon.target_time = 0x40u;
		object->krusty_balloon.target = ADDRESS(target);
		return;
	}
	object->krusty_balloon.target_time--;
}

/* Throws a rising shot from its place, sideways right, at random or left by the side parameter, with a
   sound; returns 1 when there was no room for it. */
uint32_t krusty_balloon_throw(struct object *object, uint8_t side)
{
	uint32_t side_high_bit = 0, slot_found = 0;
	int8_t type = 0;
	struct object *shot = NULL;

	vector_find_free_slot(1u, &shot, &slot_found);
	if (slot_found)
		type = 0x31;
	else
	{
		vector_find_free_slot(2u, &shot, &slot_found);
		if (slot_found == 0u)
			return 1u;
		type = 0x10;
	}
	shot->type = type;
	shot->flags = OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_IN_AIR;
	shot->x = object->x;
	shot->y = object->y;
	shot->z = object->z;
	shot->action_step = ADDRESS(object) >> 8;
	shot->behaviour = (shot->behaviour & 0xFFu) | ((ADDRESS(object) & 0xFFu) << 8);
	shot->shadow_player = 2u;
	krusty_balloon_set_animation(shot, 8u);
	krusty_balloon_set_hit_box(shot, 2u);
	shot->x_speed = 0;
	shot->z_speed = 0x280;
	side_high_bit = (side & 0x80u) != 0u;
	switch (side & 0x7Fu)
	{
	case KRUSTY_BALLOON_THROW_RIGHT:
		krusty_balloon_throw_right(shot, side_high_bit);
		break;
	case KRUSTY_BALLOON_THROW_SPREAD:
		krusty_balloon_throw_spread(shot, side_high_bit);
		break;
	case KRUSTY_BALLOON_THROW_LEFT:
		krusty_balloon_throw_left(shot, side_high_bit);
		break;
	}
	vector_queue_sound_unless_attract(SOUND_DONUT_THROWN);
	return 0u;
}

/* Gives the shot an x speed of 2.5 pixels a frame to the right, plus a random part and its y speed. */
void krusty_balloon_throw_right(struct object *object, uint32_t side_high_bit)
{
	object->x_speed = 0x280;
	krusty_balloon_throw_spread(object, side_high_bit);
}

/* Gives the shot an x speed of 2.5 pixels a frame to the left, plus a random part and its y speed. */
void krusty_balloon_throw_left(struct object *object, uint32_t side_high_bit)
{
	object->x_speed = -0x280;
	krusty_balloon_throw_spread(object, side_high_bit);
}

/* Adds a random part to the shot's x speed and gives it a random y speed toward the back, from
   krusty_balloon_throw_z_speeds. */
void krusty_balloon_throw_spread(struct object *object, uint32_t side_high_bit)
{
	uint16_t signed_random = 0;
	int16_t spread_x_speed = 0;

	signed_random = (int8_t)ram.random_number;
	spread_x_speed = ((((signed_random >> 8) << 1) << 8) | (uint8_t)((signed_random << 1) | side_high_bit)) + object->x_speed;
	object->x_speed = spread_x_speed;
	object->y_speed = 0u - (krusty_balloon_throw_z_speeds[ram.random_number & 7u] + ram.random_number);
}

/* Runs the step of the balloon's squash; returns 1 once the four steps are done. */
uint32_t krusty_balloon_wobble(struct object *balloon)
{
	uint32_t squash_done = 0;

	switch (balloon->krusty_balloon.squash_step & 0x7Fu)
	{
	case KRUSTY_BALLOON_WOBBLE_WIDEN:
		krusty_balloon_wobble_widen(balloon);
		break;
	case KRUSTY_BALLOON_WOBBLE_NARROW:
		krusty_balloon_wobble_narrow(balloon);
		break;
	case KRUSTY_BALLOON_WOBBLE_STRETCH:
		krusty_balloon_wobble_stretch(balloon);
		break;
	case KRUSTY_BALLOON_WOBBLE_RESTORE:
		krusty_balloon_wobble_restore(balloon);
		break;
	}
	if (balloon->krusty_balloon.squash_step != 4u)
		squash_done = 0u;
	else
	{
		balloon->krusty_balloon.squash_step = KRUSTY_BALLOON_WOBBLE_WIDEN;
		squash_done = 1u;
	}
	return squash_done;
}

/* First squash step: widens the balloon by 4 a frame up to a zoom of 96. */
void krusty_balloon_wobble_widen(struct object *object)
{
	if (object->zoom_x >= 0x60u)
	{
		object->krusty_balloon.squash_step++;
		return;
	}
	object->zoom_x += 4u;
}

/* Squash step 1: narrows back by 4 a frame to 40. */
void krusty_balloon_wobble_narrow(struct object *object)
{
	if (object->zoom_x <= 0x40u)
	{
		object->krusty_balloon.squash_step++;
		return;
	}
	object->zoom_x -= 4u;
}

/* Third squash step: narrows the balloon to a zoom of 32 while it grows taller. */
void krusty_balloon_wobble_stretch(struct object *object)
{
	if (object->zoom_x <= 0x20u)
	{
		object->krusty_balloon.squash_step++;
		return;
	}
	object->zoom_x -= 4u;
	object->zoom_y += 4u;
}

/* Squash step 3: back to zoom 40 both ways. */
void krusty_balloon_wobble_restore(struct object *object)
{
	if (object->zoom_x >= 0x40u)
	{
		object->zoom_x = 0x40u;
		object->zoom_y = 0x40u;
		object->krusty_balloon.squash_step++;
		return;
	}
	object->zoom_x += 4u;
	object->zoom_y -= 4u;
}

/* Rebound step 0: can be hurt again, takes its body's hit box and rises. */
void krusty_balloon_rebound(struct object *object)
{
	object->flags &= ~(OBJECT_HITTABLE | OBJECT_INVULNERABLE);
	krusty_balloon_set_hit_box(object, 0u);
	object->z_speed = 0x80;
	object->krusty_balloon.squash_step++;
}

/* Rebound step 1: at 20 high stops, keeps its target and goes back to chasing. */
void krusty_balloon_rebound_end(struct object *object)
{
	if (object->z < 0x20)
		return;
	object->z_speed = 0;
	object->z = 0x20;
	object->flags |= OBJECT_HITTABLE;
	krusty_balloon_keep_target(object);
	krusty_balloon_start_chase(object);
}

/* Goes back to chasing, with its chasing animation and its body's hit box. */
void krusty_balloon_start_chase(struct object *object)
{
	krusty_balloon_set_animation(object, 1u);
	krusty_balloon_set_hit_box(object, 0u);
	object->flags = (object->flags | OBJECT_HITTABLE) & ~OBJECT_INVULNERABLE;
	object->state = KRUSTY_BALLOON_CHASE;
	object->krusty_balloon.step = 0u;
	object->krusty_balloon.squash_step = 0u;
	object->krusty_balloon.balloon_timer = 0u;
}

/* Reacts to a strike: tells the striker, sounds; at low health it is knocked up, else it flashes and
   flinches until it has taken enough hits (or one strong kind of hit), then flies off to throw or is
   knocked up, by chance. */
void krusty_balloon_hit(struct object *object)
{
	struct object *striker = NULL;

	striker = OBJECT(object->hit_by);
	striker->player.blow_landed = 1;
	striker->player.object_hit = ADDRESS(object);
	vector_queue_sound(SOUND_KRUSTY_BALLOON_HIT);
	object->flags &= ~(OBJECT_HITTABLE | OBJECT_INVULNERABLE);
	krusty_balloon_set_animation(object, 7u);
	krusty_balloon_set_hit_box(object, 0u);
	if (object->vitality <= krusty_balloon_beaten_health_by_players[ram.player_count - 1])
	{
		object->z_speed = 0x300;
		if ((int16_t)OBJECT(object->hit_by)->x < (int16_t)object->x)
			object->x_speed = 0x600;
		else
			object->x_speed = -0x600;
		object->state = KRUSTY_BALLOON_KNOCKED_UP;
		object->krusty_balloon.step = KRUSTY_BALLOON_FLY_UP;
		object->krusty_balloon.squash_step = 0u;
		return;
	}
	ram.palette_request_kind = PALETTE_REQUEST_EFFECT;
	vector_palette_request(0xDu);
	if (object->hit != HIT_SEND_FLYING)
	{
		if (++object->krusty_balloon.hits < krusty_balloon_hit_limits_by_players[ram.player_count - 1])
		{
			object->x_speed = 0;
			object->y_speed = 0;
			object->state = KRUSTY_BALLOON_FLINCH;
			object->krusty_balloon.step = KRUSTY_BALLOON_FLY_UP;
			object->krusty_balloon.squash_step = 0u;
			return;
		}
	}
	object->krusty_balloon.hits = 0u;
	if (ram.random_number <= krusty_balloon_fly_off_chances_by_rank[ram.rank >> 1])
	{
		krusty_balloon_set_animation(object, 0u);
		object->x_speed = 0x600;
		if ((int16_t)object->x > 0xE0)
			object->x_speed = -object->x_speed;
		object->y_speed = 0x600;
		object->z_speed = 0x600;
		object->state = KRUSTY_BALLOON_VOLLEY;
		object->krusty_balloon.step = KRUSTY_BALLOON_FLY_UP;
		object->krusty_balloon.squash_step = 0u;
		return;
	}
	object->z_speed = 0x300;
	if ((int16_t)OBJECT(object->hit_by)->x < (int16_t)object->x)
		object->x_speed = 0x600;
	else
		object->x_speed = -0x600;
	object->state = KRUSTY_BALLOON_KNOCKED_UP;
	object->krusty_balloon.step = 0u;
	object->krusty_balloon.squash_step = 0u;
}

/* Drops onto its target: can not be hurt, takes its stomping hit box and flies toward the nearest
   player, falling fast. */
void krusty_balloon_stomp(struct object *object, struct object *target)
{
	uint32_t player_found = 0;
	uint8_t ignored8 = 0;

	object->flags |= OBJECT_HITTABLE | OBJECT_IN_AIR | OBJECT_INVULNERABLE;
	krusty_balloon_set_hit_box(object, 5u);
	find_nearest_player(object, &target, ignored8, &ignored8, &player_found);
	vector_set_speed_by_direction(object, vector_direction_to(object, target), 0xC0u);
	object->z_speed = -0x400;
	object->state = KRUSTY_BALLOON_STOMPING;
	object->krusty_balloon.step = 0u;
	object->krusty_balloon.squash_step = 0u;
	krusty_balloon_set_animation(object, 1u);
}

/* Saves its state and step, stops and waits for a target; returns 1. */
uint32_t krusty_balloon_lose_target(struct object *object)
{
	object->krusty_balloon.saved_state = object->state;
	object->krusty_balloon.saved_step = object->krusty_balloon.step;
	object->x_speed = 0;
	object->y_speed = 0;
	object->state = KRUSTY_BALLOON_WAIT_FOR_TARGET;
	object->krusty_balloon.step = 0u;
	object->krusty_balloon.squash_step = 0u;
	if (object->animation != 0u)
		krusty_balloon_set_animation(object, 0u);
	return 1u;
}

/* Stops its x speed when its next place in the stage would leave the boss's arena at either end. */
void krusty_balloon_keep_in_arena_x(struct object *object)
{
	int16_t next_stage_x = 0;
	uint32_t moved_x = 0, moved_stage_x = 0;

	moved_x = ((object->x << 8) | object->x_fraction) + object->x_speed;
	ram.area_next_x = moved_x >> 8;
	ram.area_next_x_fraction = moved_x;
	moved_stage_x = moved_x + ((ram.camera_x << 8) | ram.camera_x_fraction);
	ram.area_next_stage_x_low = moved_stage_x;
	next_stage_x = moved_stage_x >> 8;
	if (next_stage_x <= 0x76F || next_stage_x >= 0x8E0)
		object->x_speed = 0;
}

/* Except while coming in or throwing, stops its y speed when its next place on the screen would leave
   the band from y 96 to 256. */
void krusty_balloon_keep_in_arena_y(struct object *object)
{
	int16_t next_screen_y = 0;
	uint8_t state = 0;
	uint32_t moved_y = 0, moved_screen_y = 0;

	state = object->state;
	if (state != KRUSTY_BALLOON_COME_IN && state != KRUSTY_BALLOON_VOLLEY)
	{
		moved_y = (((uint16_t)object->y << 8) | object->y_fraction) + object->y_speed;
		ram.area_next_y = moved_y >> 8;
		ram.area_next_y_fraction = moved_y;
		moved_screen_y = moved_y - ((ram.camera_y << 8) | ram.camera_y_fraction);
		ram.area_next_screen_y_low = moved_screen_y;
		next_screen_y = moved_screen_y >> 8;
		if (next_screen_y <= 0x60 || next_screen_y >= 0x100)
			object->y_speed = 0;
	}
}

/* Bursts: plays a sound and the burst's animation, a different one once it has fallen, and turns to
   vanishing. */
void krusty_balloon_shot_burst(struct object *object)
{
	uint8_t burst_animation = 0;

	vector_queue_sound(SOUND_EXPLOSION);
	burst_animation = 0xBu;
	if (object->state >= KRUSTY_BALLOON_SHOT_FALL)
		burst_animation++;
	krusty_balloon_set_animation(object, burst_animation);
	object->state = KRUSTY_BALLOON_SHOT_VANISH;
}

/* Burst (state -1): gone at its animation's end. */
void krusty_balloon_shot_vanish(struct object *object)
{
	object->flags &= ~OBJECT_HITTABLE;
	if ((object->animation_flags & ANIMATION_ENDED) != 0u)
		object->flags = OBJECT_FREE;
}

/* The shot flying: at its animation's end stops, takes its drifting animation and drifts for 32 frames. */
void krusty_balloon_shot_fly(struct object *object)
{
	if ((object->animation_flags & ANIMATION_ENDED) == 0u)
		return;
	krusty_balloon_set_animation(object, 9u);
	object->x_speed = 0;
	object->y_speed = 0;
	object->krusty_balloon_shot.shot_timer = 0x20u;
	object->state++;
	krusty_balloon_shot_drift(object);
}

/* Drifting (state 1): sways sideways every 32 frames as it sinks; after its time bursts open (state 2). */
void krusty_balloon_shot_drift(struct object *object)
{
	object->x_speed = 0x80;
	if (((ADDRESS(object) + ram.frame_count) & 0x20u) == 0u)
		object->x_speed = -object->x_speed;
	object->z_speed = -0x40;
	if (--object->krusty_balloon_shot.shot_timer != 0u)
		return;
	krusty_balloon_shot_burst(object);
	object->state = KRUSTY_BALLOON_SHOT_OPEN;
}

/* The shot opening: at its animation's end stops, takes its falling hit box and animation, and falls. */
void krusty_balloon_shot_open(struct object *object)
{
	if ((object->animation_flags & ANIMATION_ENDED) == 0u)
		return;
	object->x_speed = 0;
	object->z_speed = 0;
	krusty_balloon_set_hit_box(object, 3u);
	krusty_balloon_set_animation(object, 0xAu);
	object->state++;
}

/* Falling (state 3): falls with gravity and bursts on landing. */
void krusty_balloon_shot_fall(struct object *object)
{
	if (vector_apply_gravity(object))
	{
		krusty_balloon_shot_burst(object);
		return;
	}
}
