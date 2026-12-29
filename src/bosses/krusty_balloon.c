/**
 *    Name:        bosses/krusty_balloon.c
 *    Description: the krusty balloon (stage 2's boss) and what it throws
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* The krusty balloon, stage 2's boss: checks its hits (krusty_balloon_check_hit), runs its state (field
   02: -3 beaten, -2 knocked up, -1 flinching, 0 coming in, 1 chasing, 2 attacking, 3 throwing, 4
   stomping, 5 waiting for a target), keeps itself inside the arena and draws its 5-piece health gauge. */
void krusty_balloon(struct object *object)
{
	uint16_t shade_step_and_row = 0;
	uint8_t state = 0;

	object->flags |= 0x10u;
	krusty_balloon_check_hit(object);
	state = object->state;
	switch ((int8_t)(uint8_t)((uint32_t)state << 1))
	{
	case 0:
		krusty_balloon_come_in(object);
		break;
	case 2:
		krusty_balloon_chase(object);
		break;
	case 4:
		krusty_balloon_attack(object);
		break;
	case 6:
		krusty_balloon_volley(object);
		break;
	case 8:
		krusty_balloon_stomping(object);
		break;
	case 10:
		krusty_balloon_wait_for_target(object);
		break;
	case -6:
		krusty_balloon_beaten(object);
		break;
	case -4:
		krusty_balloon_knocked_up(object);
		break;
	case -2:
		krusty_balloon_flinch(object);
		break;
	}
	krusty_balloon_keep_in_arena_x(object);
	krusty_balloon_keep_in_arena_y(object);
	shade_step_and_row = ((uint32_t)krusty_balloon_gauge_piece_health_by_players[(int8_t)((uint8_t)(ram.player_count - 1u))] << 8) | 1u;
	boss_shade_by_vitality(object, shade_step_and_row);
}

/* What the krusty balloon throws: when hit stops and bursts; runs its state (field 02: -1 burst, 0
   flying, 1 drifting, 2 opening, 3 falling). */
uint16_t krusty_balloon_shot(struct object *object)
{
	uint16_t state_handlers = 0;
	uint8_t state = 0;

	if ((object->flags & 0x20u) != 0u)
	{
		object->x_speed = 0;
		object->y_speed = 0;
		object->z_speed = 0;
		krusty_balloon_shot_burst(object);
	}
	state_handlers = krusty_balloon_shot_states_ADDRESS;
	state = object->state;
	switch ((int8_t)(uint8_t)((uint32_t)state << 1))
	{
	case 0:
		krusty_balloon_shot_fly(object);
		return state_handlers;
	case 2:
		krusty_balloon_shot_drift(object);
		return state_handlers;
	case 4:
		krusty_balloon_shot_open(object);
		return state_handlers;
	case 6:
		krusty_balloon_shot_fall(object);
		return state_handlers;
	case -2:
		krusty_balloon_shot_vanish(object);
		return state_handlers;
	}
	unreachable();
}

/* Beaten (state -3): runs its step (field 28) while it drifts toward the middle of the screen at 4
   pixels a frame. */
void krusty_balloon_beaten(struct object *object)
{
	uint8_t step = 0;
	uint16_t screen_x = 0, x_speed = 0;

	step = object->krusty_balloon.step;
	switch ((int8_t)(uint8_t)((uint32_t)step << 1))
	{
	case 0:
		krusty_balloon_deflate(object);
		break;
	case 2:
		krusty_balloon_beaten_wait(object);
		break;
	case 4:
		krusty_balloon_wait_for_players(object);
		break;
	case 6:
		krusty_balloon_fall_and_land(object);
		break;
	}
	object->x_speed = 0x400;
	screen_x = object->x;
	if ((int16_t)screen_x > 0xD0)
	{
		x_speed = object->x_speed;
		object->x_speed = 0u - x_speed;
	}
}

/* Beaten, step 0: shrinks a step a frame (its zoom, fields 0A-0B) down to 20, then waits 20 frames. */
void krusty_balloon_deflate(struct object *object)
{
	uint8_t zoom_x = 0, step = 0, zoom_x_2 = 0, zoom_y = 0;

	zoom_x = object->zoom_x;
	if (zoom_x < 0x20u)
	{
		object->krusty_balloon.balloon_timer = 0x20u;
		step = object->krusty_balloon.step;
		object->krusty_balloon.step = step + 1u;
		return;
	}
	zoom_x_2 = object->zoom_x;
	object->zoom_x = zoom_x_2 - 1u;
	zoom_y = object->zoom_y;
	object->zoom_y = zoom_y - 1u;
}

/* Beaten, step 1: after its wait sets 184B and goes on. */
void krusty_balloon_beaten_wait(struct object *object)
{
	uint8_t balloon_timer = 0, step = 0;

	balloon_timer = object->krusty_balloon.balloon_timer;
	object->krusty_balloon.balloon_timer = balloon_timer - 1u;
	if (balloon_timer == 1u)
	{
		io_write8(players_stop_request, 1u);
		step = object->krusty_balloon.step;
		object->krusty_balloon.step = step + 1u;
	}
}

/* Beaten, step 2: waits until every player stands idle, then keeps the players present (direct page 50)
   in direct page 85 and goes on. */
void krusty_balloon_wait_for_players(struct object *object)
{
	uint8_t players_idle = 0, step = 0;

	players_idle = io_read8(players_all_idle);
	if (players_idle != 0u)
	{
		ram.players_present = ram.players_playing;
		step = object->krusty_balloon.step;
		object->krusty_balloon.step = step + 1u;
	}
}

/* Beaten, step 3: falls with gravity; landing, stops the music, plays sound 6C00, shakes the screen,
   keeps itself in 1852 and ends the stage step's substep (the stage is cleared). */
void krusty_balloon_fall_and_land(struct object *object)
{
	uint32_t landed = 0;
	uint16_t command = 0;
	uint8_t points = 0;

	landed = vector_apply_gravity(object);
	if (landed == 0u)
		return;
	points = object->points;
	object->points = points | 0x81u;
	command = 0u;
	vector_queue_sound(command);
	command = 0x6C00u;
	vector_queue_sound(command);
	ram.screen_shake_on = 1u;
	ram.screen_shake_kind = 0u;
	io_write16(stage_kept_object, ADDRESS(object));
	ram.boss_beaten = 1u;
	ram.step_phase++;
	ram.step_subphase = 1u;
	ram.step_countdown = 0u;
}

/* Knocked up (state -2): runs its step (field 28). */
void krusty_balloon_knocked_up(struct object *object)
{
	uint16_t step_handlers = 0;
	uint8_t step = 0;

	step_handlers = krusty_balloon_knocked_up_actions_ADDRESS;
	step = object->krusty_balloon.step;
	switch ((int8_t)(uint8_t)((uint32_t)step << 1))
	{
	case 0:
		krusty_balloon_fly_up(object);
		return;
	case 2:
		krusty_balloon_knocked_up_stomp(object, step_handlers);
		return;
	}
}

/* Knocked up, step 0: bounces off the screen's sides until it is 80 high; there it stops and is beaten
   when its health is at krusty_balloon_beaten_health_by_players or below, else goes on. */
void krusty_balloon_fly_up(struct object *object)
{
	uint8_t x_high = 0, x_low = 0;
	uint8_t vitality = 0, step = 0, shadow_player = 0;
	uint16_t z = 0, screen_x = 0, x_speed = 0, reversed_x_speed = 0;
	struct object *hit_by = NULL;

	z = object->z;
	if ((int16_t)z < 0x80)
	{
		screen_x = object->x;
		x_high = (uint8_t)(screen_x >> 8);
		x_low = (uint8_t)screen_x;
		if ((int16_t)(((uint32_t)x_high << 8) | x_low) < 0x40 || (int16_t)(((uint32_t)x_high << 8) | x_low) > 0x17F)
		{
			x_speed = object->x_speed;
			reversed_x_speed = 0u - x_speed;
			object->x_speed = reversed_x_speed;
			return;
		}
		return;
	}
	object->x_speed = 0;
	object->z_speed = 0;
	vitality = object->vitality;
	if (krusty_balloon_beaten_health_by_players[(int8_t)((uint8_t)(ram.player_count - 1u))] < vitality)
	{
		step = object->krusty_balloon.step;
		object->krusty_balloon.step = step + 1u;
		screen_x = object->x;
		x_high = (uint8_t)(screen_x >> 8);
		x_low = (uint8_t)screen_x;
		if ((int16_t)(((uint32_t)x_high << 8) | x_low) < 0x40 || (int16_t)(((uint32_t)x_high << 8) | x_low) > 0x17F)
		{
			x_speed = object->x_speed;
			reversed_x_speed = 0u - x_speed;
			object->x_speed = reversed_x_speed;
			return;
		}
		return;
	}
	object->x_speed = 0;
	object->y_speed = 0;
	object->z_speed = 0;
	hit_by = OBJECT(object->hit_by);
	shadow_player = hit_by->shadow_player;
	object->points = shadow_player & ~0xFu;
	object->vitality = 0u;
	object->state = 0xFDu;
	object->krusty_balloon.step = 0u;
	object->krusty_balloon.squash_step = 0u;
}

/* Knocked up, step 1: drops onto its target (krusty_balloon_stomp). */
void krusty_balloon_knocked_up_stomp(struct object *object, uint16_t u)
{
	krusty_balloon_stomp(object, OBJECT(u));
}

/* Flinching (state -1): wobbles through its four squash steps, then goes back to chasing. */
void krusty_balloon_flinch(struct object *balloon)
{
	uint32_t wobble_done = 0;

	wobble_done = krusty_balloon_wobble(balloon);
	if (wobble_done)
	{
		krusty_balloon_start_chase(balloon);
		return;
	}
}

/* Coming in (state 0): runs its step (field 28). */
void krusty_balloon_come_in(struct object *object)
{
	uint16_t step_handlers = 0;
	uint8_t step = 0;

	step_handlers = krusty_balloon_come_in_actions_ADDRESS;
	step = object->krusty_balloon.step;
	switch ((int8_t)(uint8_t)((uint32_t)step << 1))
	{
	case 0:
		krusty_balloon_appear(object, step_handlers);
		return;
	case 2:
		krusty_balloon_rise(object);
		return;
	case 4:
		krusty_balloon_drift_away(object);
		return;
	case 6:
		krusty_balloon_drift_back(object);
		return;
	case 8:
		krusty_balloon_land(object);
		return;
	case 10:
		krusty_balloon_bounce_up(object);
		return;
	}
}

/* Coming in, step 0: once direct page 92 is clear, appears below the floor at x C0 rising, zoomed to 60,
   with health A0, starts palette effects 18-1A and sets direct page 7C. */
void krusty_balloon_appear(struct object *object, uint16_t palette_job)
{
	uint16_t animation_number = 0, box_number = 0, palette_effect_number = 0;
	uint8_t step = 0;
	uint16_t appear_y = 0;

	object->entrance_pending = 1u;
	if (ram.stage_scrolls_on != 0u)
		return;
	object->flags = 0x98u;
	object->shadow_player = 1u;
	animation_number = 0u;
	krusty_balloon_set_animation(object, animation_number);
	box_number = 0u;
	krusty_balloon_set_hit_box(object, box_number);
	object->x = 0xC0u;
	appear_y = 0x100u + ram.camera_y;
	object->y = appear_y;
	object->z = 0xFFC0u;
	object->z_speed = 0x100;
	object->zoom_x = 0x60u;
	object->zoom_y = 0x60u;
	object->attributes = 0x20u;
	object->krusty_balloon.balloon_timer = 0x80u;
	object->shadow_player = 1u;
	object->vitality = 0xA0u;
	object->krusty_balloon.last_attack_health = 0xA0u;
	object->entrance_pending = 0u;
	ram.palette_request_kind = 2u;
	palette_effect_number = 0x18u;
	palette_job = vector_palette_request(palette_job, palette_effect_number);
	ram.palette_request_kind = 2u;
	palette_effect_number = 0x19u;
	palette_job = vector_palette_request(palette_job, palette_effect_number);
	ram.palette_request_kind = 2u;
	palette_effect_number = 0x1Au;
	vector_palette_request(palette_job, palette_effect_number);
	ram.boss_arrived++;
	step = object->krusty_balloon.step;
	object->krusty_balloon.step = step + 1u;
}

/* Coming in, step 1: rises for 80 frames, then plays sound 7900 and starts drifting back (y speed FF80)
   for C0 frames. */
void krusty_balloon_rise(struct object *object)
{
	uint16_t command = 0;
	uint8_t balloon_timer = 0, step = 0;

	balloon_timer = object->krusty_balloon.balloon_timer;
	object->krusty_balloon.balloon_timer = balloon_timer - 1u;
	if (balloon_timer != 1u)
		return;
	command = 0x7900u;
	vector_queue_sound_unless_attract(command);
	object->y_speed = -0x80;
	object->krusty_balloon.balloon_timer = 0xC0u;
	object->attributes = 0u;
	object->z_speed = 0;
	step = object->krusty_balloon.step;
	object->krusty_balloon.step = step + 1u;
}

/* Coming in, step 2: shrinks a step every 4 frames as it goes back; then comes forward (y speed 0080)
   for 50 frames. */
void krusty_balloon_drift_away(struct object *object)
{
	uint8_t zoom = 0;
	uint8_t balloon_timer = 0, step = 0, zoom_x = 0;

	balloon_timer = object->krusty_balloon.balloon_timer;
	object->krusty_balloon.balloon_timer = balloon_timer - 1u;
	if (balloon_timer == 1u)
	{
		object->y_speed = 0x80;
		object->krusty_balloon.balloon_timer = 0x50u;
		step = object->krusty_balloon.step;
		object->krusty_balloon.step = step + 1u;
		return;
	}
	if ((ram.frame_count & 3u) == 0u)
	{
		zoom_x = object->zoom_x;
		zoom = zoom_x - 1u;
		object->zoom_x = zoom;
		object->zoom_y = zoom;
	}
}

/* Coming in, step 3: grows a step every 4 frames as it comes forward; then stops at zoom 40. */
void krusty_balloon_drift_back(struct object *object)
{
	uint8_t zoom = 0;
	uint8_t balloon_timer = 0, zoom_x = 0, step = 0;

	balloon_timer = object->krusty_balloon.balloon_timer;
	object->krusty_balloon.balloon_timer = balloon_timer - 1u;
	if (balloon_timer != 1u)
	{
		if ((ram.frame_count & 3u) == 0u)
		{
			zoom_x = object->zoom_x;
			zoom = zoom_x + 1u;
			object->zoom_x = zoom;
			object->zoom_y = zoom;
		}
		return;
	}
	object->zoom_x = 0x40u;
	object->zoom_y = 0x40u;
	object->y_speed = 0;
	step = object->krusty_balloon.step;
	object->krusty_balloon.step = step + 1u;
}

/* Coming in, step 4: falls with gravity; landing, plays sound 6500, shakes the screen and takes its
   body's hit box. */
void krusty_balloon_land(struct object *object)
{
	uint32_t landed = 0;
	uint16_t box_number = 0, command = 0;
	uint8_t step = 0;

	landed = vector_apply_gravity(object);
	if (landed == 0u)
		return;
	command = 0x6500u;
	vector_queue_sound(command);
	ram.screen_shake_on = 1u;
	object->flags |= 0x48u;
	box_number = 0x100u;
	krusty_balloon_set_hit_box(object, box_number);
	step = object->krusty_balloon.step;
	object->krusty_balloon.step = step + 1u;
}

/* Coming in, step 5: bounces up off the floor (krusty_balloon_rebound), and from there chases. */
void krusty_balloon_bounce_up(struct object *object)
{
	uint16_t squash_handlers = 0;
	uint8_t squash_step = 0;

	object->flags &= 0xBFu;
	squash_handlers = krusty_balloon_rebound_steps_ADDRESS;
	squash_step = object->krusty_balloon.squash_step;
	switch ((int8_t)(uint8_t)((uint32_t)squash_step << 1))
	{
	case 0:
		krusty_balloon_rebound(object);
		return;
	case 2:
		krusty_balloon_rebound_end(object, squash_handlers);
		return;
	}
}

/* Chasing (state 1): attacks when over its target, else keeps its target, faces it and flies toward it
   at the speed the game's rank gives. */
void krusty_balloon_chase(struct object *object)
{
	uint32_t chase_ended = 0;
	uint16_t animation_number = 0, heading = 0;
	struct object *target = NULL;
	uint8_t animation = 0, direction = 0;

	krusty_balloon_check_over_target(object, &target, &chase_ended);
	if (chase_ended)
		return;
	krusty_balloon_keep_target(object, target);
	animation = object->animation;
	if (animation != 1u)
	{
		animation_number = 0x100u;
		krusty_balloon_set_animation(object, animation_number);
	}
	krusty_balloon_aim(object);
	direction = object->krusty_balloon.direction;
	leftover_y = krusty_balloon_speeds_by_rank_ADDRESS;
	heading = ((uint32_t)direction << 8) | krusty_balloon_speeds_by_rank[ram.rank >> 1];
	vector_set_speed_by_direction(object, heading);
}

/* Attacking (state 2): runs its step (field 28). */
void krusty_balloon_attack(struct object *object)
{
	uint16_t step_handlers = 0;
	uint8_t step = 0;

	step_handlers = krusty_balloon_attack_actions_ADDRESS;
	step = object->krusty_balloon.step;
	switch ((int8_t)(uint8_t)((uint32_t)step << 1))
	{
	case 0:
		krusty_balloon_attack_start(object);
		return;
	case 2:
		krusty_balloon_attack_hit(object);
		return;
	case 4:
		krusty_balloon_attack_end(object, step_handlers);
		return;
	}
}

/* Attacking, step 0: after its wait shows animation 2 and can not be hurt (flags bit 2). */
void krusty_balloon_attack_start(struct object *object)
{
	uint16_t animation_number = 0;
	uint8_t balloon_timer = 0, balloon_timer_2 = 0, step = 0;

	balloon_timer = object->krusty_balloon.balloon_timer;
	if (balloon_timer != 0u)
	{
		balloon_timer_2 = object->krusty_balloon.balloon_timer;
		object->krusty_balloon.balloon_timer = balloon_timer_2 - 1u;
		return;
	}
	animation_number = 0x200u;
	krusty_balloon_set_animation(object, animation_number);
	object->flags |= 4u;
	step = object->krusty_balloon.step;
	object->krusty_balloon.step = step + 1u;
}

/* Attacking, step 1: at the animation's event gives its attack object (field 38, list 0 type 04, which
   has no handler) hit box 4; at its end takes back its body's hit box and waits 20 frames. */
void krusty_balloon_attack_hit(struct object *object)
{
	uint8_t own_box = 0;
	uint16_t box_number = 0;
	struct object *attack = NULL;
	struct object *saved_balloon = NULL;
	uint8_t animation_flags = 0, animation_flags_2 = 0, action = 0;
	struct object *attack_object = NULL;

	attack_object = OBJECT(object->krusty_balloon.attack_object);
	attack = attack_object;
	attack->flags &= 0xBFu;
	own_box = 0u;
	animation_flags = object->animation_flags;
	if ((animation_flags & 2u) != 0u)
	{
		attack->flags |= 0x40u;
		saved_balloon = object;
		object = attack;
		box_number = 0x400u;
		krusty_balloon_set_hit_box(object, box_number);
		object = saved_balloon;
		own_box = 1u;
	}
	box_number = (uint32_t)own_box << 8;
	krusty_balloon_set_hit_box(object, box_number);
	animation_flags_2 = object->animation_flags;
	if ((animation_flags_2 & 1u) == 0u)
		return;
	box_number = 0u;
	krusty_balloon_set_hit_box(object, box_number);
	object->action_step = 0x20u;
	action = object->action;
	object->action = action + 1u;
}

/* Attacking, step 2: after its wait removes the attack object and goes back to chasing. */
void krusty_balloon_attack_end(struct object *object, uint16_t target)
{
	uint8_t balloon_timer = 0;
	struct object *attack_object = NULL;

	balloon_timer = object->krusty_balloon.balloon_timer;
	object->krusty_balloon.balloon_timer = balloon_timer - 1u;
	if (balloon_timer != 1u)
		return;
	attack_object = OBJECT(object->krusty_balloon.attack_object);
	attack_object->flags = 0u;
	object->krusty_balloon.attack_object = 0u;
	krusty_balloon_start_chase(object);
	krusty_balloon_keep_target(object, OBJECT(target));
}

/* Throwing (state 3): runs its step (field 28). */
void krusty_balloon_volley(struct object *object)
{
	uint16_t step_handlers = 0;
	uint8_t step = 0;

	step_handlers = krusty_balloon_volley_actions_ADDRESS;
	step = object->krusty_balloon.step;
	switch ((int8_t)(uint8_t)((uint32_t)step << 1))
	{
	case 0:
		krusty_balloon_volley_take_position(object);
		return;
	case 2:
		krusty_balloon_volley_throw(object);
		return;
	case 4:
		krusty_balloon_volley_pause(object);
		return;
	case 6:
		krusty_balloon_volley_wait(object);
		return;
	case 8:
		krusty_balloon_volley_shrink(object, step_handlers);
		return;
	}
}

/* Throwing, step 0: flies to x E0, y 100 below the camera, 38 high, growing to zoom 60; there plays
   sound 7900 and readies its throws. */
void krusty_balloon_volley_take_position(struct object *object)
{
	uint8_t zoom = 0;
	uint16_t command = 0;
	uint8_t zoom_x = 0, zoom_x_2 = 0, step = 0;
	uint16_t screen_x = 0, x_difference = 0, signed_x_difference = 0, x_distance = 0, volley_y = 0, own_y = 0, z = 0, x_speed = 0, y_speed = 0, z_speed = 0;

	object->krusty_balloon.volleys = 0u;
	screen_x = object->x;
	x_difference = screen_x - 0xE0u;
	signed_x_difference = x_difference;
	x_distance = signed_x_difference >> 15 ? 0u - signed_x_difference : signed_x_difference;
	if ((int16_t)x_distance > 0x10)
		object->x_speed = 0;
	volley_y = 0x100u + ram.camera_y;
	own_y = object->y;
	if ((int16_t)volley_y <= (int16_t)own_y)
		object->y_speed = 0;
	z = object->z;
	if ((int16_t)z >= 0x38)
		object->z_speed = 0;
	zoom_x = object->zoom_x;
	zoom = zoom_x;
	if (zoom <= 0x60u)
	{
		zoom++;
		object->zoom_x = zoom;
		object->zoom_y = zoom;
	}
	x_speed = object->x_speed;
	if (x_speed == 0u)
	{
		y_speed = object->y_speed;
		if (y_speed == 0u)
		{
			z_speed = object->z_speed;
			if (z_speed == 0u)
			{
				zoom_x_2 = object->zoom_x;
				if (zoom_x_2 > 0x60u)
				{
					command = 0x7900u;
					vector_queue_sound(command);
					object->flags &= ~8u;
					object->krusty_balloon.throws = 0u;
					object->krusty_balloon.balloon_timer = 4u;
					object->krusty_balloon.throw_side = 0u;
					step = object->krusty_balloon.step;
					object->krusty_balloon.step = step + 1u;
				}
			}
		}
	}
}

/* Throwing, step 1: every 4 to 11 frames throws a shot, right, at random and left in turn (field 32),
   with that throw's animation; after 12 throws, or when there is no room for a shot, goes on. */
void krusty_balloon_volley_throw(struct object *object)
{
	uint32_t no_room = 0;
	uint8_t next_throw_side = 0;
	uint16_t animation_number = 0, side = 0;
	uint8_t balloon_timer = 0, throws = 0, throws_2 = 0, step = 0, throw_side = 0, throw_side_2 = 0, throw_side_3 = 0;

	balloon_timer = object->krusty_balloon.balloon_timer;
	object->krusty_balloon.balloon_timer = balloon_timer - 1u;
	if (balloon_timer != 1u)
		return;
	throws = object->krusty_balloon.throws;
	object->krusty_balloon.throws = throws + 1u;
	throws_2 = object->krusty_balloon.throws;
	if (throws_2 == 0xCu)
	{
		animation_number = 0u;
		krusty_balloon_set_animation(object, animation_number);
		object->krusty_balloon.balloon_timer = 1u;
		step = object->krusty_balloon.step;
		object->krusty_balloon.step = step + 1u;
		return;
	}
	throw_side = object->krusty_balloon.throw_side;
	side = (uint32_t)throw_side << 8;
	no_room = krusty_balloon_throw(object, side);
	if (no_room)
	{
		animation_number = 0u;
		krusty_balloon_set_animation(object, animation_number);
		object->krusty_balloon.balloon_timer = 1u;
		step = object->krusty_balloon.step;
		object->krusty_balloon.step = step + 1u;
		return;
	}
	throw_side_2 = object->krusty_balloon.throw_side;
	animation_number = (uint32_t)(uint8_t)(4u + throw_side_2) << 8;
	krusty_balloon_set_animation(object, animation_number);
	throw_side_3 = object->krusty_balloon.throw_side;
	next_throw_side = throw_side_3 + 1u;
	if (next_throw_side == 3u)
		next_throw_side = 0u;
	object->krusty_balloon.throw_side = next_throw_side;
	object->krusty_balloon.balloon_timer = (ram.random_number & 7u) + 4u;
}

/* Throwing, step 2: after a frame waits 40 more and counts the volley in field 36. */
void krusty_balloon_volley_pause(struct object *object)
{
	uint8_t balloon_timer = 0, volleys = 0, step = 0;

	balloon_timer = object->krusty_balloon.balloon_timer;
	object->krusty_balloon.balloon_timer = balloon_timer - 1u;
	if (balloon_timer == 1u)
	{
		object->krusty_balloon.balloon_timer = 0x40u;
		volleys = object->krusty_balloon.volleys;
		object->krusty_balloon.volleys = volleys + 1u;
		step = object->krusty_balloon.step;
		object->krusty_balloon.step = step + 1u;
	}
}

/* Throwing, step 3: waits. */
void krusty_balloon_volley_wait(struct object *object)
{
	uint8_t balloon_timer = 0, step = 0;

	balloon_timer = object->krusty_balloon.balloon_timer;
	object->krusty_balloon.balloon_timer = balloon_timer - 1u;
	if (balloon_timer == 1u)
	{
		step = object->krusty_balloon.step;
		object->krusty_balloon.step = step + 1u;
	}
}

/* Throwing, step 4: shrinks a step a frame back to zoom 40, then drops onto its target. */
void krusty_balloon_volley_shrink(struct object *object, uint16_t u)
{
	uint8_t zoom = 0;
	uint8_t zoom_x = 0;
	uint16_t stomp_y = 0;

	zoom_x = object->zoom_x;
	zoom = zoom_x - 1u;
	if (zoom > 0x40u)
	{
		object->zoom_x = zoom;
		object->zoom_y = zoom;
		return;
	}
	stomp_y = 0xFFu - ram.camera_y;
	object->y = stomp_y;
	object->zoom_x = 0x40u;
	object->zoom_y = 0x40u;
	krusty_balloon_stomp(object, OBJECT(u));
}

/* Stomping (state 4): runs its step (field 28). */
void krusty_balloon_stomping(struct object *object)
{
	uint8_t step = 0;

	step = object->krusty_balloon.step;
	switch ((int8_t)(uint8_t)((uint32_t)step << 1))
	{
	case 0:
		krusty_balloon_stomp_land(object);
		return;
	case 2:
		krusty_balloon_stomp_bounce(object);
		return;
	}
}

/* Stomping, step 0: falls with gravity, not above y 90; landing, plays sound 6500, shakes the screen and
   takes its body's hit box. */
void krusty_balloon_stomp_land(struct object *object)
{
	uint32_t landed = 0;
	uint16_t box_number = 0, command = 0;
	uint8_t step = 0;
	uint16_t own_y = 0;

	landed = vector_apply_gravity(object);
	if (landed == 0u)
	{
		own_y = object->y;
		if ((int16_t)own_y < 0x90)
			object->y = 0x90u;
		return;
	}
	command = 0x6500u;
	vector_queue_sound(command);
	object->x_speed = 0;
	object->y_speed = 0;
	ram.screen_shake_on = 1u;
	object->flags |= 0x48u;
	box_number = 0x100u;
	krusty_balloon_set_hit_box(object, box_number);
	step = object->krusty_balloon.step;
	object->krusty_balloon.step = step + 1u;
	own_y = object->y;
	if ((int16_t)own_y < 0x90)
		object->y = 0x90u;
}

/* Stomping, step 1: bounces up off the floor (krusty_balloon_rebound), and from there chases. */
void krusty_balloon_stomp_bounce(struct object *object)
{
	uint16_t squash_handlers = 0;
	uint8_t squash_step = 0;

	squash_handlers = krusty_balloon_rebound_steps_ADDRESS;
	squash_step = object->krusty_balloon.squash_step;
	switch ((int8_t)(uint8_t)((uint32_t)squash_step << 1))
	{
	case 0:
		krusty_balloon_rebound(object);
		return;
	case 2:
		krusty_balloon_rebound_end(object, squash_handlers);
		return;
	}
}

/* Without a target (state 5): while its target is in play and not down, waits; else goes back to the
   stomp it was in (fields 33-34) or to chasing. */
void krusty_balloon_wait_for_target(struct object *object)
{
	uint8_t state = 0;
	struct object *target_player = NULL;
	uint8_t state_2 = 0, saved_state = 0, saved_step = 0;
	struct object *target = NULL;

	target = OBJECT(object->krusty_balloon.target);
	target_player = target;
	if (target_player->flags != 0u)
	{
		state_2 = target_player->state;
		if ((int8_t)state_2 < 0)
			return;
	}
	saved_state = object->krusty_balloon.saved_state;
	state = saved_state;
	if (state != 4u)
	{
		krusty_balloon_start_chase(object);
		krusty_balloon_keep_target(object, target_player);
		return;
	}
	object->state = state;
	saved_step = object->krusty_balloon.saved_step;
	object->krusty_balloon.step = saved_step;
}

/* Hit by a player's strike (flags bit 5 and a hit kind in field 1E): removes its attack object and
   reacts (krusty_balloon_hit). */
void krusty_balloon_check_hit(struct object *object)
{
	uint32_t negative_hit = 0;
	uint8_t hit = 0;
	uint16_t attack_object = 0;
	struct object *attack_object_2 = NULL;

	if ((object->flags & 0x20u) != 0u)
	{
		hit = object->hit;
		negative_hit = hit >> 7;
		if (hit != 0u && negative_hit == 0u)
		{
			attack_object = object->krusty_balloon.attack_object;
			if (attack_object != 0u)
			{
				attack_object_2 = OBJECT(object->krusty_balloon.attack_object);
				attack_object_2->flags = 0u;
				object->krusty_balloon.attack_object = 0u;
			}
			krusty_balloon_hit(object);
		}
	}
}

/* Starts an attack when its target is just in front of it (up to 10 in y) and 10 to 40 away in x;
   without a target in play waits for one. */
void krusty_balloon_check_over_target(struct object *object, struct object **p_other_object, uint32_t *p_chase_ended)
{
	uint32_t chase_ended = *p_chase_ended;
	uint8_t distance_high = 0, distance_low = 0, slot_list = 0;
	uint16_t animation_number = 0;
	struct object *other_object = NULL;
	uint8_t target_state = 0, vitality = 0, last_attack_health = 0, vitality_2 = 0;
	uint16_t own_y = 0, target_y = 0, y_difference = 0, own_x = 0, target_x = 0, x_difference = 0, signed_x_difference = 0, x_distance = 0, attack_x = 0, attack_y = 0, z = 0;
	struct object *target = NULL;

	target = OBJECT(object->krusty_balloon.target);
	other_object = target;
	if (other_object->flags == 0u)
		chase_ended = krusty_balloon_lose_target(object);
	else
	{
		target_state = other_object->state;
		if ((int8_t)target_state < 0)
			chase_ended = krusty_balloon_lose_target(object);
		else
		{
			own_y = object->y;
			target_y = other_object->y;
			y_difference = own_y - target_y;
			distance_high = (uint8_t)(y_difference >> 8);
			distance_low = (uint8_t)y_difference;
			if ((int16_t)y_difference < 0 || (int16_t)(((uint32_t)distance_high << 8) | distance_low) > 0x10)
				chase_ended = 0u;
			else
			{
				own_x = object->x;
				target_x = other_object->x;
				x_difference = own_x - target_x;
				signed_x_difference = x_difference;
				x_distance = signed_x_difference >> 15 ? 0u - signed_x_difference : signed_x_difference;
				distance_high = (uint8_t)(x_distance >> 8);
				distance_low = (uint8_t)x_distance;
				if ((int16_t)(((uint32_t)distance_high << 8) | distance_low) > 0x40 || (int16_t)(((uint32_t)distance_high << 8) | distance_low) < 0x10)
					chase_ended = 0u;
				else
				{
					object->x_speed = 0;
					object->y_speed = 0;
					slot_list = 0u;
					vector_find_free_slot(slot_list, &other_object, &chase_ended);
					if (chase_ended)
					{
						other_object->type = 4;
						attack_x = object->x;
						other_object->x = attack_x;
						attack_y = object->y;
						other_object->y = attack_y;
						z = object->z;
						other_object->z = z;
						object->krusty_balloon.attack_object = ADDRESS(other_object);
						object->krusty_balloon.balloon_timer = 0u;
						object->state = 2u;
						object->krusty_balloon.step = 0u;
						object->krusty_balloon.squash_step = 0u;
						animation_number = 0u;
						krusty_balloon_set_animation(object, animation_number);
						other_object = OBJECT(krusty_balloon_quick_attack_chances_by_players_ADDRESS);
						if (ram.random_number < krusty_balloon_quick_attack_chances_by_players[(int8_t)((uint8_t)(ram.player_count - 1u))])
						{
							vitality = object->vitality;
							object->krusty_balloon.last_attack_health = vitality;
							chase_ended = 1u;
						}
						else
						{
							last_attack_health = object->krusty_balloon.last_attack_health;
							vitality_2 = object->vitality;
							if ((uint8_t)(last_attack_health - vitality_2) >= 0xCu)
							{
								vitality = object->vitality;
								object->krusty_balloon.last_attack_health = vitality;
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
		}
	}
	*p_other_object = other_object;
	*p_chase_ended = chase_ended;
}

/* Starts animation A of krusty_balloon_animations (its kind and animation) on X's object. */
void krusty_balloon_set_animation(struct object *object, uint16_t animation_number)
{
	uint16_t kind_with_animation = 0;
	uint32_t kind_halfword = 0;

	kind_with_animation = krusty_balloon_animations[(int8_t)((uint8_t)((uint32_t)(animation_number >> 8) << 1)) / 2];
	kind_halfword = ((uint32_t)(kind_with_animation >> 8) << 8) | (uint8_t)(kind_with_animation | 0x80u);
	object->kind = (uint8_t)(kind_halfword >> 8u);
	object->animation = (uint8_t)kind_halfword;
}

/* Gives X's object hit box A of krusty_balloon_hit_boxes. */
void krusty_balloon_set_hit_box(struct object *object, uint16_t box_number)
{
	uint16_t box_record = 0, damage_attack = 0, box_cursor = 0, width_depth = 0, box_cursor_2 = 0, height_dx = 0, dy_dz = 0;

	box_record = krusty_balloon_hit_boxes_ADDRESS + (uint8_t)((((uint32_t)(box_number >> 8) << 1) << 1) << 1);
	damage_attack = HIT_BOX(box_record)->damage_attack;
	object->damage = (uint8_t)(damage_attack >> 8u);
	object->attack = (uint8_t)damage_attack;
	box_cursor = box_record + 2u;
	width_depth = HIT_BOX(box_cursor - 0x2u)->width_depth;
	object->box_width = (uint8_t)(width_depth >> 8u);
	object->box_depth = (uint8_t)width_depth;
	box_cursor_2 = box_cursor + 2u;
	height_dx = HIT_BOX(box_cursor_2 - 0x4u)->height_dx;
	object->box_height = (uint8_t)(height_dx >> 8u);
	object->box_dx = (uint8_t)height_dx;
	dy_dz = HIT_BOX(box_cursor_2 - 0x4u)->dy_dz;
	object->box_dy = (uint8_t)(dy_dz >> 8u);
	object->box_dz = (uint8_t)dy_dz;
}

/* Takes the direction toward its target into fields 2D and 2E. */
void krusty_balloon_aim(struct object *object)
{
	uint8_t side_offset = 0;
	uint16_t aim_direction = 0, direction = 0;
	struct object *target_player = NULL;
	uint16_t own_x = 0, target_x = 0;
	struct object *target = NULL;

	target = OBJECT(object->krusty_balloon.target);
	target_player = target;
	own_x = object->x;
	target_x = target_player->x;
	if ((int16_t)target_x < (int16_t)own_x)
		side_offset = 0x40u;
	else
		side_offset = 0xC0u;
	aim_direction = side_offset;
	aim_direction = vector_direction_to_offset(object, target_player, aim_direction);
	object->krusty_balloon.direction = ((aim_direction & ~0xFFu) | side_offset) >> 8;
	direction = vector_direction_to(object, target_player);
	object->target_dy = (object->target_dy & 0xFFu) | (((direction | side_offset) >> 8 & 0xFFu) << 8u);
}

/* Keeps its target (field 2B) for 40 frames, then takes the one the search gives; without one in play
   waits for one. */
void krusty_balloon_keep_target(struct object *object, struct object *target)
{
	uint32_t carry = 0;
	uint16_t ignored16 = 0;
	struct object *target_player = NULL;
	uint8_t state = 0, target_time = 0, target_time_2 = 0;
	struct object *target_2 = NULL;

	find_nearest_player(object, &target, &ignored16, &carry);
	if (carry == 0u)
	{
		krusty_balloon_lose_target(object);
		return;
	}
	target_2 = OBJECT(object->krusty_balloon.target);
	target_player = target_2;
	if (target_player->flags != 0u)
	{
		state = target_player->state;
		if ((int8_t)state >= 0)
		{
			target_time = object->krusty_balloon.target_time;
			if (target_time != 0u)
			{
				target_time_2 = object->krusty_balloon.target_time;
				object->krusty_balloon.target_time = target_time_2 - 1u;
				leftover_y = ADDRESS(target_player);
				return;
			}
		}
	}
	object->krusty_balloon.target_time = 0x40u;
	object->krusty_balloon.target = ADDRESS(target);
	leftover_y = ADDRESS(target_player);
}

/* Throws a shot (list 1 type 31, or list 2 type 10 when list 1 is full) from its place, rising, with
   animation 8 and hit box 2, sideways by A (0 right, 1 at random, 2 left), and plays sound 2600; carry
   set when there was no room. */
uint32_t krusty_balloon_throw(struct object *object, uint16_t side)
{
	uint32_t carry = 0;
	uint8_t side_index = 0, type = 0;
	uint16_t box_number = 0, command = 0, slot_list = 0;
	struct object *object_2 = NULL, *shot = NULL;
	uint8_t saved_side = 0;
	struct object *saved_shot = NULL;
	uint16_t balloon_x = 0, balloon_y = 0, z = 0;

	saved_side = side >> 8;
	slot_list = 1u;
	vector_find_free_slot(slot_list, &shot, &carry);
	if (carry)
		type = 0x31u;
	else
	{
		slot_list = 2u;
		vector_find_free_slot(slot_list, &shot, &carry);
		if (carry == 0u)
		{
			carry = 1u;
			return carry;
		}
		type = 0x10u;
	}
	shot->type = type;
	shot->flags = 0xC8u;
	balloon_x = object->x;
	shot->x = balloon_x;
	balloon_y = object->y;
	shot->y = balloon_y;
	z = object->z;
	shot->z = z;
	shot->action_step = (uint8_t)(ADDRESS(object) >> 8u);
	shot->behaviour = (shot->behaviour & 0xFFu) | ((ADDRESS(object) & 0xFFu) << 8u);
	shot->shadow_player = 2u;
	saved_shot = shot;
	object = shot;
	slot_list |= 0x800u;
	krusty_balloon_set_animation(object, slot_list);
	box_number = (slot_list & 0xFFu) | 0x200u;
	krusty_balloon_set_hit_box(object, box_number);
	object_2 = saved_shot;
	object_2->x_speed = 0;
	object_2->z_speed = 0x280;
	side_index = saved_side;
	carry = (int8_t)side_index < 0;
	switch ((int8_t)(uint8_t)((uint32_t)side_index << 1))
	{
	case 0:
		krusty_balloon_throw_right(object_2, carry);
		break;
	case 2:
		krusty_balloon_throw_spread(object_2, carry);
		break;
	case 4:
		krusty_balloon_throw_left(object_2, carry);
		break;
	}
	command = 0x2600u;
	vector_queue_sound_unless_attract(command);
	carry = 0u;
	return carry;
}

/* The shot's x speed 0280 plus a random part and its y speed (krusty_balloon_throw_spread). */
void krusty_balloon_throw_right(struct object *object, uint32_t carry)
{
	object->x_speed = 0x280;
	krusty_balloon_throw_spread(object, carry);
}

/* The shot's x speed -0280 plus a random part and its y speed (krusty_balloon_throw_spread). */
void krusty_balloon_throw_left(struct object *object, uint32_t carry)
{
	object->x_speed = -0x280;
	krusty_balloon_throw_spread(object, carry);
}

/* Adds a random part to the shot's x speed and gives it a random y speed toward the back (field 14, from
   krusty_balloon_throw_z_speeds). */
void krusty_balloon_throw_spread(struct object *object, uint32_t carry)
{
	uint16_t signed_random = 0, x_speed = 0, spread_x_speed = 0, spread_y_speed = 0;

	signed_random = (int8_t)ram.random_number;
	x_speed = object->x_speed;
	spread_x_speed = (((uint32_t)(uint8_t)((uint32_t)(signed_random >> 8) << 1) << 8) | (uint8_t)(((uint32_t)(uint8_t)signed_random << 1) | carry)) + x_speed;
	object->x_speed = spread_x_speed;
	spread_y_speed = 0u - (((uint32_t)(krusty_balloon_throw_z_speeds[ram.random_number & 7u] >> 8) << 8) | ram.random_number);
	object->y_speed = spread_y_speed;
	leftover_y = krusty_balloon_throw_z_speeds_ADDRESS;
}

/* Runs its squash step (field 35); carry set once the four steps are done. */
uint32_t krusty_balloon_wobble(struct object *balloon)
{
	uint32_t carry = 0;
	uint8_t squash_step = 0, wobble_step = 0;

	squash_step = balloon->krusty_balloon.squash_step;
	switch ((int8_t)(uint8_t)((uint32_t)squash_step << 1))
	{
	case 0:
		krusty_balloon_wobble_widen(balloon);
		break;
	case 2:
		krusty_balloon_wobble_narrow(balloon);
		break;
	case 4:
		krusty_balloon_wobble_stretch(balloon);
		break;
	case 6:
		krusty_balloon_wobble_restore(balloon);
		break;
	}
	wobble_step = balloon->krusty_balloon.squash_step;
	if (wobble_step != 4u)
		carry = 0u;
	else
	{
		balloon->krusty_balloon.squash_step = 0u;
		carry = 1u;
	}
	return carry;
}

/* Squash step 0: widens (field 0A) by 4 a frame up to 60. */
void krusty_balloon_wobble_widen(struct object *object)
{
	uint8_t zoom_x = 0, squash_step = 0, zoom_x_2 = 0;

	zoom_x = object->zoom_x;
	if (zoom_x >= 0x60u)
	{
		squash_step = object->krusty_balloon.squash_step;
		object->krusty_balloon.squash_step = squash_step + 1u;
		return;
	}
	zoom_x_2 = object->zoom_x;
	object->zoom_x = zoom_x_2 + 4u;
}

/* Squash step 1: narrows back by 4 a frame to 40. */
void krusty_balloon_wobble_narrow(struct object *object)
{
	uint8_t zoom_x = 0, squash_step = 0, zoom_x_2 = 0;

	zoom_x = object->zoom_x;
	if (zoom_x <= 0x40u)
	{
		squash_step = object->krusty_balloon.squash_step;
		object->krusty_balloon.squash_step = squash_step + 1u;
		return;
	}
	zoom_x_2 = object->zoom_x;
	object->zoom_x = zoom_x_2 - 4u;
}

/* Squash step 2: narrows to 20 while it grows taller (field 0B). */
void krusty_balloon_wobble_stretch(struct object *object)
{
	uint8_t zoom_x = 0, squash_step = 0, zoom_x_2 = 0, zoom_y = 0;

	zoom_x = object->zoom_x;
	if (zoom_x <= 0x20u)
	{
		squash_step = object->krusty_balloon.squash_step;
		object->krusty_balloon.squash_step = squash_step + 1u;
		return;
	}
	zoom_x_2 = object->zoom_x;
	object->zoom_x = zoom_x_2 - 4u;
	zoom_y = object->zoom_y;
	object->zoom_y = zoom_y + 4u;
}

/* Squash step 3: back to zoom 40 both ways. */
void krusty_balloon_wobble_restore(struct object *object)
{
	uint8_t zoom_x = 0, squash_step = 0, zoom_x_2 = 0, zoom_y = 0;

	zoom_x = object->zoom_x;
	if (zoom_x >= 0x40u)
	{
		object->zoom_x = 0x40u;
		object->zoom_y = 0x40u;
		squash_step = object->krusty_balloon.squash_step;
		object->krusty_balloon.squash_step = squash_step + 1u;
		return;
	}
	zoom_x_2 = object->zoom_x;
	object->zoom_x = zoom_x_2 + 4u;
	zoom_y = object->zoom_y;
	object->zoom_y = zoom_y - 4u;
}

/* Rebound step 0: can be hurt again, takes its body's hit box and rises. */
void krusty_balloon_rebound(struct object *object)
{
	uint16_t box_number = 0;
	uint8_t squash_step = 0;

	object->flags &= 0xBBu;
	box_number = 0u;
	krusty_balloon_set_hit_box(object, box_number);
	object->z_speed = 0x80;
	squash_step = object->krusty_balloon.squash_step;
	object->krusty_balloon.squash_step = squash_step + 1u;
}

/* Rebound step 1: at 20 high stops, keeps its target and goes back to chasing. */
void krusty_balloon_rebound_end(struct object *object, uint16_t target)
{
	uint16_t z = 0;

	z = object->z;
	if ((int16_t)z < 0x20)
		return;
	object->z_speed = 0;
	object->z = 0x20u;
	object->flags |= 0x40u;
	krusty_balloon_keep_target(object, OBJECT(target));
	krusty_balloon_start_chase(object);
}

/* Back to chasing (state 1) with animation 1 and its body's hit box. */
void krusty_balloon_start_chase(struct object *object)
{
	uint16_t animation_number = 0, box_number = 0;

	animation_number = 0x100u;
	krusty_balloon_set_animation(object, animation_number);
	box_number = 0u;
	krusty_balloon_set_hit_box(object, box_number);
	object->flags = (object->flags | 0x40u) & ~4u;
	object->state = 1u;
	object->krusty_balloon.step = 0u;
	object->krusty_balloon.squash_step = 0u;
	object->krusty_balloon.balloon_timer = 0u;
}

/* Its reaction to a strike: tells the striker (fields 2A, 49), plays sound 6501 and animation 7; at low
   health it is knocked up, else it flashes (palette effect 0D) and flinches until it has taken
   krusty_balloon_hit_limits_by_players hits (or one of kind 13), then flies off to throw (by
   krusty_balloon_fly_off_chances_by_rank) or is knocked up. */
void krusty_balloon_hit(struct object *object)
{
	uint16_t command = 0, look_numbers = 0, palette_effect_number = 0, palette_job = 0;
	struct object *object_2 = NULL;
	uint8_t vitality = 0, hit = 0, hits = 0, hits_2 = 0;
	uint16_t own_x = 0, hitter_x = 0, screen_x = 0, x_speed = 0;
	struct object *hit_by = NULL, *hit_by_2 = NULL;

	hit_by = OBJECT(object->hit_by);
	object_2 = hit_by;
	object_2->behaviour = (object_2->behaviour & 0xFFu) | 0x100u;
	ACROSS16(object_2->hit_box, 1) = ADDRESS(object);
	command = 0x6501u;
	vector_queue_sound(command);
	object->flags &= 0xBBu;
	look_numbers = 0x701u;
	krusty_balloon_set_animation(object, look_numbers);
	look_numbers &= 0xFFu;
	krusty_balloon_set_hit_box(object, look_numbers);
	palette_job = krusty_balloon_beaten_health_by_players_ADDRESS;
	vitality = object->vitality;
	if (vitality <= krusty_balloon_beaten_health_by_players[(int8_t)((uint8_t)(ram.player_count - 1u))])
	{
		object->z_speed = 0x300;
		hit_by_2 = OBJECT(object->hit_by);
		own_x = object->x;
		hitter_x = hit_by_2->x;
		if ((int16_t)hitter_x < (int16_t)own_x)
			object->x_speed = 0x600;
		else
			object->x_speed = -0x600;
		object->state = 0xFEu;
		object->krusty_balloon.step = 0u;
		object->krusty_balloon.squash_step = 0u;
		return;
	}
	ram.palette_request_kind = 2u;
	palette_effect_number = 0xDu;
	vector_palette_request(palette_job, palette_effect_number);
	hit = object->hit;
	if (hit != 0x13u)
	{
		hits = object->krusty_balloon.hits;
		object->krusty_balloon.hits = hits + 1u;
		hits_2 = object->krusty_balloon.hits;
		if (hits_2 < krusty_balloon_hit_limits_by_players[(int8_t)((uint8_t)(ram.player_count - 1u))])
		{
			object->x_speed = 0;
			object->y_speed = 0;
			object->state = 0xFFu;
			object->krusty_balloon.step = 0u;
			object->krusty_balloon.squash_step = 0u;
			return;
		}
	}
	object->krusty_balloon.hits = 0u;
	leftover_y = krusty_balloon_fly_off_chances_by_rank_ADDRESS;
	if (ram.random_number <= krusty_balloon_fly_off_chances_by_rank[ram.rank >> 1])
	{
		krusty_balloon_set_animation(object, palette_effect_number);
		object->x_speed = 0x600;
		screen_x = object->x;
		if ((int16_t)screen_x > 0xE0)
		{
			x_speed = object->x_speed;
			object->x_speed = 0u - x_speed;
		}
		object->y_speed = 0x600;
		object->z_speed = 0x600;
		object->state = 3u;
		object->krusty_balloon.step = 0u;
		object->krusty_balloon.squash_step = 0u;
		return;
	}
	object->z_speed = 0x300;
	hit_by_2 = OBJECT(object->hit_by);
	own_x = object->x;
	hitter_x = hit_by_2->x;
	if ((int16_t)hitter_x < (int16_t)own_x)
		object->x_speed = 0x600;
	else
		object->x_speed = -0x600;
	object->state = 0xFEu;
	object->krusty_balloon.step = 0u;
	object->krusty_balloon.squash_step = 0u;
}

/* Drops onto its target (state 4): can not be hurt, hit box 5, flies toward the target falling fast with
   animation 1. */
void krusty_balloon_stomp(struct object *object, struct object *u)
{
	uint32_t carry = 0;
	uint8_t angle = 0;
	uint16_t animation_number = 0, box_number = 0, direction = 0, direction_and_speed = 0, ignored16 = 0;

	object->flags |= 0x4Cu;
	box_number = 0x500u;
	krusty_balloon_set_hit_box(object, box_number);
	find_nearest_player(object, &u, &ignored16, &carry);
	direction = vector_direction_to(object, u);
	angle = (uint8_t)(direction >> 8);
	direction_and_speed = ((uint32_t)angle << 8) | 0xC0u;
	vector_set_speed_by_direction(object, direction_and_speed);
	object->z_speed = -0x400;
	object->state = 4u;
	object->krusty_balloon.step = 0u;
	object->krusty_balloon.squash_step = 0u;
	animation_number = (direction_and_speed & 0xFFu) | 0x100u;
	krusty_balloon_set_animation(object, animation_number);
}

/* Keeps its state and step (fields 33-34), stops and waits for a target (state 5). */
uint32_t krusty_balloon_lose_target(struct object *object)
{
	uint32_t chase_ended = 0;
	uint8_t zero_speed = 0;
	uint16_t animation_number = 0;
	uint8_t state = 0, step = 0, animation = 0;

	state = object->state;
	object->krusty_balloon.saved_state = state;
	step = object->krusty_balloon.step;
	object->krusty_balloon.saved_step = step;
	zero_speed = 0u;
	object->x_speed = 0;
	object->y_speed = 0;
	object->state = 5u;
	object->krusty_balloon.step = 0u;
	object->krusty_balloon.squash_step = 0u;
	animation = object->animation;
	if (animation != 0u)
	{
		animation_number = 0u;
		krusty_balloon_set_animation(object, animation_number);
	}
	chase_ended = 1u;
	return chase_ended;
}

/* Stops its x speed when its next place in the stage would leave 076F-08E0. */
void krusty_balloon_keep_in_arena_x(struct object *object)
{
	uint32_t carry = 0;
	uint16_t next_stage_x = 0, next_x_and_fraction = 0, x_and_fraction = 0;
	uint8_t x_speed_2 = 0, x_high = 0;
	uint16_t x_low_and_fraction = 0, x_speed = 0, camera_x_low_and_fraction = 0;

	x_low_and_fraction = (((uint32_t)(object->x & 0xFFu) << 8u) | object->x_fraction);
	x_and_fraction = x_low_and_fraction;
	x_speed = object->x_speed;
	carry = (uint16_t)(x_and_fraction + x_speed) < x_and_fraction;
	ram.area_next_x = x_and_fraction + x_speed;
	x_speed_2 = (uint8_t)(object->x_speed >> 8u);
	x_high = (uint8_t)(object->x >> 8u);
	ram.area_next_x_high = (uint16_t)((uint32_t)(uint8_t)(((uint16_t)(int8_t)x_speed_2 >> 8) + x_high + carry) << 8) >> 8;
	next_x_and_fraction = ram.area_next_x;
	camera_x_low_and_fraction = (((uint32_t)(ram.camera_x & 0xFFu) << 8u) | ram.camera_x_fraction);
	carry = (uint16_t)(next_x_and_fraction + camera_x_low_and_fraction) < next_x_and_fraction;
	ram.area_next_x = next_x_and_fraction + camera_x_low_and_fraction;
	next_stage_x = ((uint32_t)(uint8_t)(((uint16_t)((uint32_t)(uint8_t)(ram.camera_x >> 8u) << 8) >> 8) + ram.area_next_x_high + carry) << 8) | ram.area_next_x_pixels;
	if ((int16_t)next_stage_x <= 0x76F || (int16_t)next_stage_x >= 0x8E0)
		object->x_speed = 0;
}

/* Out of states 0 and 3, stops its y speed when its next place from the camera's would leave 0060-0100. */
void krusty_balloon_keep_in_arena_y(struct object *object)
{
	uint32_t carry = 0;
	uint8_t current_state = 0, next_y_high = 0, next_y_low = 0;
	uint8_t state = 0, y_speed_2 = 0, y_high = 0;
	uint16_t y_low_and_fraction = 0, y_speed = 0, old_y_low_and_fraction = 0, next_y_low_and_fraction = 0, stage_y_low_and_fraction = 0, camera_y_low_and_fraction = 0, next_stage_y_low = 0, screen_y_low_and_fraction = 0;

	state = object->state;
	current_state = state;
	if (state != 0u && current_state != 3u)
	{
		y_low_and_fraction = (((uint32_t)(object->y & 0xFFu) << 8u) | object->y_fraction);
		y_speed = object->y_speed;
		old_y_low_and_fraction = y_low_and_fraction;
		next_y_low_and_fraction = old_y_low_and_fraction + y_speed;
		carry = (uint16_t)(old_y_low_and_fraction + y_speed) < old_y_low_and_fraction;
		ram.area_next_y = next_y_low_and_fraction;
		y_speed_2 = (uint8_t)(object->y_speed >> 8u);
		y_high = (uint8_t)(object->y >> 8u);
		ram.area_next_y_high = ((uint16_t)(int8_t)y_speed_2 >> 8) + y_high + carry;
		stage_y_low_and_fraction = ram.area_next_y;
		camera_y_low_and_fraction = (((uint32_t)(ram.camera_y & 0xFFu) << 8u) | ram.camera_y_fraction);
		next_stage_y_low = stage_y_low_and_fraction;
		screen_y_low_and_fraction = next_stage_y_low - camera_y_low_and_fraction;
		carry = next_stage_y_low < camera_y_low_and_fraction;
		ram.area_next_y = screen_y_low_and_fraction;
		next_y_high = ram.area_next_y_high - (uint8_t)(ram.camera_y >> 8u) - carry;
		next_y_low = ram.area_next_y_pixels;
		if ((int16_t)(((uint32_t)next_y_high << 8) | next_y_low) <= 0x60 || (int16_t)(((uint32_t)next_y_high << 8) | next_y_low) >= 0x100)
			object->y_speed = 0;
	}
}

/* Bursts: plays sound 6F00 and the burst's animation (hit sparks, or krusty_balloon_animations' entry 12
   once it has fallen), state -1. */
void krusty_balloon_shot_burst(struct object *object)
{
	uint8_t burst_animation = 0;
	uint16_t animation_number = 0, command = 0;
	uint8_t state = 0;

	command = 0x6F00u;
	vector_queue_sound(command);
	burst_animation = 0xBu;
	state = object->state;
	if (state >= 3u)
		burst_animation++;
	animation_number = (uint32_t)burst_animation << 8;
	krusty_balloon_set_animation(object, animation_number);
	object->state = 0xFFu;
}

/* Burst (state -1): gone at its animation's end. */
void krusty_balloon_shot_vanish(struct object *object)
{
	uint8_t animation_flags = 0;

	object->flags &= 0xBFu;
	animation_flags = object->animation_flags;
	if ((animation_flags & 1u) != 0u)
		object->flags = 0u;
}

/* Flying (state 0): at its animation's end stops, shows animation 9 and drifts for 20 frames. */
void krusty_balloon_shot_fly(struct object *object)
{
	uint16_t animation_number = 0;
	uint8_t animation_flags = 0, state = 0;

	animation_flags = object->animation_flags;
	if ((animation_flags & 1u) == 0u)
		return;
	animation_number = 0x900u;
	krusty_balloon_set_animation(object, animation_number);
	object->x_speed = 0;
	object->y_speed = 0;
	object->krusty_balloon_shot.shot_timer = 0x20u;
	state = object->state;
	object->state = state + 1u;
	krusty_balloon_shot_drift(object);
}

/* Drifting (state 1): sways sideways every 32 frames as it sinks; after its time bursts open (state 2). */
void krusty_balloon_shot_drift(struct object *object)
{
	uint16_t shot_address = 0;
	uint8_t shot_timer = 0;
	uint16_t x_speed = 0;

	object->x_speed = 0x80;
	shot_address = ADDRESS(object);
	if (((shot_address + (uint8_t)ram.frame_count) & 0x20u) == 0u)
	{
		x_speed = object->x_speed;
		object->x_speed = 0u - x_speed;
	}
	object->z_speed = -0x40;
	shot_timer = object->krusty_balloon_shot.shot_timer;
	object->krusty_balloon_shot.shot_timer = shot_timer - 1u;
	if (shot_timer != 1u)
		return;
	krusty_balloon_shot_burst(object);
	object->state = 2u;
}

/* Opening (state 2): at the burst's end stops, takes hit box 3 and animation 0A, and falls. */
void krusty_balloon_shot_open(struct object *object)
{
	uint16_t animation_number = 0, box_number = 0;
	uint8_t animation_flags = 0, state = 0;

	animation_flags = object->animation_flags;
	if ((animation_flags & 1u) == 0u)
		return;
	object->x_speed = 0;
	object->z_speed = 0;
	box_number = 0x300u;
	krusty_balloon_set_hit_box(object, box_number);
	animation_number = 0xA00u;
	krusty_balloon_set_animation(object, animation_number);
	state = object->state;
	object->state = state + 1u;
}

/* Falling (state 3): falls with gravity and bursts on landing. */
void krusty_balloon_shot_fall(struct object *object)
{
	uint32_t landed = 0;

	landed = vector_apply_gravity(object);
	if (landed)
	{
		krusty_balloon_shot_burst(object);
		return;
	}
}
