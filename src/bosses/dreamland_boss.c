/**
 *    Name:        bosses/dreamland_boss.c
 *    Description: the stage 6 (Dreamland) boss (type F8): its forms, routines, hits and death
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Runs the step routine given, then checks the boss's hits and turns it back at the stage's edges. */
void dreamland_boss_run_step(struct object *object, uint8_t step)
{
	switch ((int8_t)(uint8_t)((uint32_t)step << 1))
	{
	case 0:
		dreamland_boss_setup(object);
		break;
	case 2:
		dreamland_boss_entrance(object);
		break;
	case 4:
	case 36:
		dreamland_boss_flinch(object);
		break;
	case 6:
		dreamland_boss_chase(object);
		break;
	case 8:
		dreamland_boss_charge(object);
		break;
	case 10:
		dreamland_boss_first_form_hit(object);
		break;
	case 12:
		dreamland_boss_change_to_second_form(object);
		break;
	case 14:
		dreamland_boss_pose_round(object);
		break;
	case 16:
		dreamland_boss_leap(object);
		break;
	case 18:
		dreamland_boss_second_form_hit(object);
		break;
	case 20:
		dreamland_boss_change_to_third_form(object);
		break;
	case 22:
		dreamland_boss_third_form_walk(object);
		break;
	case 24:
		dreamland_boss_spit(object);
		break;
	case 26:
		dreamland_boss_third_form_hit(object);
		break;
	case 28:
		dreamland_boss_change_to_last_form(object);
		break;
	case 30:
		dreamland_boss_wobble(object);
		break;
	case 32:
		dreamland_boss_creep(object);
		break;
	case 34:
		dreamland_boss_lash(object);
		break;
	case 38:
		dreamland_boss_defeat(object);
		break;
	case -4:
		dreamland_boss_beaten(object);
		break;
	case -2:
		dreamland_boss_hit(object);
		break;
	}
	object_take_special_hit(object, 0u);
	dreamland_boss_bounce_off_edges(object);
}

/* Its vitality gone, the boss takes its plain hit box and goes to its form's end (the step 77BC gives by
   its phase). */
void dreamland_boss_beaten(struct object *object)
{
	leftover_y = object->hit_box;
	vector_set_hit_box(object);
	object->state = object_1a_next_states[(int8_t)(object->dreamland_boss.phase)];
}

/* When the boss is hit: below its form's level for the players in the game it goes to its form's end,
   otherwise to its form's hit reaction. */
void dreamland_boss_hit(struct object *object)
{
	uint8_t object_1a_level = 0;

	leftover_y = object->hit_box;
	vector_set_hit_box(object);
	object_1a_level = OBJECT_1A_LEVEL(object_1a_level_rows[(int8_t)((uint8_t)((uint32_t)object->dreamland_boss.phase << 1)) / 2] + (int8_t)ram.player_count);
	ram.dreamland_boss_phase_vitality = object_1a_level;
	if (object->vitality <= object_1a_level)
	{
		object->state = object_1a_next_states[(int8_t)(object->dreamland_boss.phase)];
		return;
	}
	object->state = object_1a_states_after[(int8_t)(object->dreamland_boss.phase)];
}

/* Sets the boss up hidden, unbeatable (vitality FF) and out of the enemy count, with its sound, for its
   entrance. */
void dreamland_boss_setup(struct object *object)
{
	uint16_t command = 0, setup = 0;

	setup = dreamland_boss_object_setup_ADDRESS;
	vector_object_setup(object, setup);
	object->flags = 4u;
	object->dreamland_boss.bounced_across = 4u;
	object->dreamland_boss.bounced_in_depth = 4u;
	object->shadow_player = 1u;
	object->floor_z = 0u;
	object->attributes = 0x10u;
	object->vitality = 0xFFu;
	command = 0x6700u;
	vector_queue_sound(command);
	object->dreamland_boss.phase = 0u;
	object->enemy_class = -1;
	object->entrance_pending = 0xFFu;
	object->state = 1u;
	object->dreamland_boss.resume_step = 1u;
	object->dreamland_boss.routine_step = 0u;
	object->dreamland_boss.change_step = 0u;
}

/* The boss's entrance, by field 52. */
void dreamland_boss_entrance(struct object *object)
{
	switch ((int8_t)(uint8_t)((uint32_t)object->dreamland_boss.routine_step << 1))
	{
	case 0:
		dreamland_boss_appear(object);
		return;
	case 2:
		dreamland_boss_drop_in(object);
		return;
	case 4:
		dreamland_boss_bounce_in(object);
		return;
	case 6:
		dreamland_boss_settle(object);
		return;
	case 8:
		dreamland_boss_grow(object);
		return;
	case 10:
		dreamland_boss_entrance_pose(object);
		return;
	case 12:
		dreamland_boss_entrance_pose_end(object);
		return;
	case 14:
		dreamland_boss_start_fight(object);
		return;
	}
}

/* When direct page 92 is clear, shows the boss tiny, high over the stage, with a sound. */
void dreamland_boss_appear(struct object *object)
{
	uint16_t command = 0;

	if (ram.stage_scrolls_on != 0u)
		return;
	object->flags = 0x98u;
	object->enemy_class = 0;
	object->entrance_pending = 0u;
	object->zoom_x = 0x10u;
	object->zoom_y = 0x10u;
	object->animation = 0x80u;
	command = 0xFD00u;
	vector_queue_sound(command);
	object->attributes |= 0x40u;
	object->x = 0x120u;
	object->z = 0x160u;
	ram.camera_x_held--;
	object->dreamland_boss.routine_step++;
}

/* Drops the boss; when it lands it bounces with a thud and its attacking hit box. */
void dreamland_boss_drop_in(struct object *object)
{
	uint32_t on_floor = 0;
	uint16_t command = 0;

	object->flags = 0x98u;
	on_floor = dreamland_boss_fall(object);
	if (on_floor == 0u)
	{
		ram.camera_x_held--;
		return;
	}
	object->flags = 0xDCu;
	leftover_y = dreamland_boss_attack_box_ADDRESS;
	vector_set_hit_box(object);
	object->z_speed = 0x200;
	command = 0x6400u;
	vector_queue_sound(command);
	object->dreamland_boss.routine_step++;
	ram.camera_x_held--;
}

/* Pulls the bouncing boss down; when it lands it takes its plain hit box and waits 64 frames. */
void dreamland_boss_bounce_in(struct object *object)
{
	uint32_t landed = 0;

	landed = vector_apply_gravity(object);
	if (landed == 0u)
	{
		object->flags = 0x98u;
		ram.camera_x_held--;
		return;
	}
	leftover_y = dreamland_boss_body_box_ADDRESS;
	vector_set_hit_box(object);
	object->timer = 0x40u;
	object->dreamland_boss.routine_step++;
	object->flags = 0x98u;
	ram.camera_x_held--;
}

/* Counts the wait down, then waits 128 frames more. */
void dreamland_boss_settle(struct object *object)
{
	uint8_t timer = 0;

	object->flags = 0x98u;
	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->timer = 0x80u;
		object->dreamland_boss.routine_step++;
	}
	ram.camera_x_held--;
}

/* Grows the boss to its full size; after the wait makes it hittable and sets direct page 7C. */
void dreamland_boss_grow(struct object *object)
{
	uint8_t grown_zoom_x = 0, grown_zoom_y = 0;
	uint8_t timer = 0;
	uint16_t zoom_x = 0, grown_zoom = 0;
	uint32_t zoom_x_halfword = 0;

	zoom_x = (((uint32_t)object->zoom_x << 8u) | object->zoom_y);
	grown_zoom = zoom_x + 0x101u;
	grown_zoom_y = (uint8_t)grown_zoom;
	grown_zoom_x = (uint8_t)(grown_zoom >> 8);
	if ((uint16_t)(((uint32_t)grown_zoom_x << 8) | (grown_zoom_y & 0xFFu)) < 0x4040u)
	{
		zoom_x_halfword = ((uint32_t)grown_zoom_x << 8) | (grown_zoom_y & 0xFFu);
		object->zoom_x = (uint8_t)(zoom_x_halfword >> 8u);
		object->zoom_y = (uint8_t)zoom_x_halfword;
		object->flags = 0x98u;
	}
	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->flags = 0xC8u;
		object->animation = 0x81u;
		ram.boss_arrived = 1u;
		object->dreamland_boss.routine_step++;
	}
	ram.camera_x_held--;
}

/* When that animation ends, plays animation 82 for 64 frames. */
void dreamland_boss_entrance_pose(struct object *object)
{
	if (object->animation_flags & 1u)
	{
		object->animation = 0x82u;
		object->timer = 0x40u;
		object->dreamland_boss.routine_step++;
	}
	ram.camera_x_held--;
}

/* Counts down, then plays animation 83 for 128 frames. */
void dreamland_boss_entrance_pose_end(struct object *object)
{
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->animation = 0x83u;
		object->timer = 0x80u;
		object->dreamland_boss.routine_step++;
	}
	ram.camera_x_held--;
}

/* Counts down, then starts the boss's first form: it chases the players (step 3). */
void dreamland_boss_start_fight(struct object *object)
{
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->dreamland_boss.phase = 1u;
		object->vitality = 0xFFu;
		object->dreamland_boss.routine_step = 0u;
		object->state = 3u;
		object->dreamland_boss.resume_step = 3u;
	}
}

/* Turns the boss's flash on. */
void dreamland_boss_flash_on(struct object *object)
{
	object->attributes |= 0x80u;
	object->animation_flags = 0x80u;
}

/* Turns the boss's flash off. */
void dreamland_boss_flash_off(struct object *object)
{
	object->attributes &= 0x7Fu;
	object->animation_flags = 0x80u;
}

/* Turns the boss's flash over. */
void dreamland_boss_flash_toggle(struct object *object)
{
	object->attributes ^= 0x80u;
	object->animation_flags = 0x80u;
}

/* The boss's flinch when hit while it cannot be beaten, by field 29; it goes on with its routine (field
   45) meanwhile. */
void dreamland_boss_flinch(struct object *object)
{
	uint8_t step = 0;

	switch ((int8_t)(uint8_t)((uint32_t)object->action_step << 1))
	{
	case 0:
		dreamland_boss_flinch_start(object);
		break;
	case 2:
		dreamland_boss_flinch_end(object);
		break;
	}
	step = object->dreamland_boss.resume_step;
	dreamland_boss_run_step(object, step);
}

/* Flashes the boss for 8 frames with the hit sound. */
void dreamland_boss_flinch_start(struct object *object)
{
	uint16_t command = 0;

	object->flags = 0x88u;
	dreamland_boss_flash_on(object);
	command = 0x6600u;
	vector_queue_sound(command);
	object->dreamland_boss.flash_time = 8u;
	object->action_step++;
}

/* Counts the flash down, then the boss goes back to its routine (field 45). */
void dreamland_boss_flinch_end(struct object *object)
{
	uint8_t flash_time = 0;

	flash_time = object->dreamland_boss.flash_time;
	object->dreamland_boss.flash_time = flash_time - 1u;
	if (flash_time != 1u)
		return;
	object->flags = 0xC8u;
	leftover_y = dreamland_boss_body_box_ADDRESS;
	vector_set_hit_box(object);
	dreamland_boss_flash_off(object);
	object->state = object->dreamland_boss.resume_step;
}

/* The first form's chase, by field 52: legs at the nearest player, a rest, until it is in line with its
   player. */
void dreamland_boss_chase(struct object *object)
{
	switch ((int8_t)(uint8_t)((uint32_t)object->dreamland_boss.routine_step << 1))
	{
	case 0:
		dreamland_boss_chase_start(object);
		return;
	case 2:
		dreamland_boss_chase_leg(object);
		return;
	case 4:
		dreamland_boss_chase_run(object);
		return;
	case 6:
		dreamland_boss_chase_next_leg(object);
		return;
	case 8:
		dreamland_boss_chase_rest(object);
		return;
	case 10:
		dreamland_boss_chase_rest_end(object);
		return;
	}
}

/* Starts the chase with 8 legs. */
void dreamland_boss_chase_start(struct object *object)
{
	object->flags = 0xC8u;
	dreamland_boss_flash_off(object);
	object->animation = 0x86u;
	object->dreamland_boss.legs_left = 8u;
	object->dreamland_boss.routine_step++;
	dreamland_boss_chase_leg(object);
}

/* Turns the boss toward the nearest player and runs it at him for the leg's time
   (object_1a_chase_leg_times); after 8 legs it charges. */
void dreamland_boss_chase_leg(struct object *object)
{
	uint8_t angle = 0;
	uint16_t direction = 0, heading = 0;
	struct object *nearest_player = NULL;
	uint8_t legs_left = 0;
	uint16_t player_y = 0, dy = 0, depth_difference = 0, depth_distance = 0;

	nearest_player = vector_choose_nearest_player(object);
	player_y = nearest_player->y;
	dy = player_y - object->y;
	depth_difference = dy;
	depth_distance = depth_difference >> 15 ? 0u - depth_difference : depth_difference;
	if (depth_distance < 4u)
	{
		object->x_speed = 0;
		object->y_speed = 0;
		legs_left = object->dreamland_boss.legs_left;
		object->dreamland_boss.legs_left = legs_left - 1u;
		if (legs_left == 1u)
		{
			object->dreamland_boss.routine_step = 4u;
			return;
		}
		object->timer = object_1a_chase_leg_times[(int8_t)(object->dreamland_boss.legs_left)];
		object->dreamland_boss.routine_step++;
		return;
	}
	direction = vector_direction_to(object, nearest_player);
	angle = (uint8_t)(direction >> 8);
	heading = ((uint32_t)angle << 8) | 0x30u;
	vector_set_speed_by_direction(object, heading);
	legs_left = object->dreamland_boss.legs_left;
	object->dreamland_boss.legs_left = legs_left - 1u;
	if (legs_left == 1u)
	{
		object->dreamland_boss.routine_step = 4u;
		return;
	}
	object->timer = object_1a_chase_leg_times[(int8_t)(object->dreamland_boss.legs_left)];
	object->dreamland_boss.routine_step++;
}

/* Counts the leg's time down. */
void dreamland_boss_chase_run(struct object *object)
{
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
		object->dreamland_boss.routine_step++;
}

/* Goes on to the next leg, unless in line with its player. */
void dreamland_boss_chase_next_leg(struct object *object)
{
	object->dreamland_boss.routine_step = 1u;
	dreamland_boss_check_in_line(object);
}

/* When its animation ends, stops the boss for 64 frames. */
void dreamland_boss_chase_rest(struct object *object)
{
	if (object->animation_flags & 1u)
	{
		object->animation = 0x82u;
		object->x_speed = 0;
		object->y_speed = 0;
		object->timer = 0x40u;
		object->dreamland_boss.routine_step++;
	}
	dreamland_boss_check_in_line(object);
}

/* Counts the rest down and starts the chase again. */
void dreamland_boss_chase_rest_end(struct object *object)
{
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
	{
		dreamland_boss_check_in_line(object);
		return;
	}
	object->dreamland_boss.routine_step = 0u;
	dreamland_boss_check_in_line(object);
}

/* When the boss is in line with its player (less than 4 apart in depth), sends it charging (step 4). */
void dreamland_boss_check_in_line(struct object *object)
{
	uint16_t dy = 0;
	struct object *target_player = NULL;

	target_player = OBJECT(object->target);
	dy = target_player->y - object->y;
	if ((uint16_t)(dy >> 15 ? 0u - dy : dy) < 4u)
	{
		object->dreamland_boss.routine_step = 0u;
		object->state = 4u;
		object->dreamland_boss.resume_step = 4u;
	}
}

/* The first form's charge across the screen, by field 52. */
void dreamland_boss_charge(struct object *object)
{
	switch ((int8_t)(uint8_t)((uint32_t)object->dreamland_boss.routine_step << 1))
	{
	case 0:
		dreamland_boss_charge_wind_up(object);
		return;
	case 2:
		dreamland_boss_charge_dash(object);
		return;
	case 4:
		dreamland_boss_charge_end(object);
		return;
	}
}

/* Stops the boss for 64 frames before its charge. */
void dreamland_boss_charge_wind_up(struct object *object)
{
	object->flags = 0xC8u;
	object->animation = 0x86u;
	object->x_speed = 0;
	object->y_speed = 0;
	object->timer = 0x40u;
	object->dreamland_boss.routine_step++;
}

/* Counts down, then dashes the boss across at its player with its attacking hit box for 48 frames. */
void dreamland_boss_charge_dash(struct object *object)
{
	struct object *target_player = NULL;
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
		return;
	object->x_speed = 0x800;
	target_player = OBJECT(object->target);
	if (target_player->x < object->x)
		object->x_speed = 0u - object->x_speed;
	leftover_y = dreamland_boss_attack_box_ADDRESS;
	vector_set_hit_box(object);
	object->timer = 0x30u;
	object->dreamland_boss.routine_step++;
}

/* Counts the dash down, gives back the plain hit box and goes back to the chase. */
void dreamland_boss_charge_end(struct object *object)
{
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
		return;
	leftover_y = dreamland_boss_body_box_ADDRESS;
	vector_set_hit_box(object);
	object->state = 3u;
	object->dreamland_boss.resume_step = 3u;
	object->dreamland_boss.routine_step = 0u;
}

/* Turns the boss's speeds back once where it meets the stage's edges, across or in depth (fields 50 and
   51 keep that it did, cleared again while it is away from the edges). */
void dreamland_boss_bounce_off_edges(struct object *object)
{
	uint32_t no_floor = 0;
	uint8_t floor_value = 0;
	uint16_t floor_cell = 0;

	vector_floor_ahead(object, &floor_cell, &no_floor);
	floor_value = (uint8_t)(floor_cell >> 8);
	if ((int8_t)floor_value >= 0)
	{
		object->dreamland_boss.bounced_across = 0u;
		object->dreamland_boss.bounced_in_depth = 0u;
		return;
	}
	if (object->dreamland_boss.bounced_in_depth == 0u)
	{
		vector_floor_ahead_y(object, &floor_cell, &no_floor);
		floor_value = (uint8_t)(floor_cell >> 8);
		if ((int8_t)floor_value < 0)
		{
			object->dreamland_boss.side_flip ^= 0x80u;
			object->dreamland_boss.bounced_in_depth++;
			object->y_speed = 0u - object->y_speed;
		}
	}
	if (object->dreamland_boss.bounced_across != 0u)
		return;
	vector_floor_ahead_x(object, &floor_cell, &no_floor);
	floor_value = (uint8_t)(floor_cell >> 8);
	if ((int8_t)floor_value < 0)
	{
		object->dreamland_boss.side_flip ^= 0x80u;
		object->dreamland_boss.bounced_across++;
		object->x_speed = 0u - object->x_speed;
		return;
	}
	if (object->dreamland_boss.bounced_in_depth == 0u)
	{
		object->x_speed = 0u - object->x_speed;
		object->y_speed = 0u - object->y_speed;
	}
}

/* Pulls the boss down hard; returns true when it has landed on its floor. */
uint32_t dreamland_boss_fall(struct object *object)
{
	uint32_t on_floor = 0;
	uint16_t z_speed = 0;

	z_speed = object->z_speed - 0xC0u;
	object->z_speed = z_speed;
	if ((int16_t)z_speed >= 0)
	{
		on_floor = 0u;
		return on_floor;
	}
	if (z_speed >> 8 < 0xF0u)
		object->z_speed = (object->z_speed & 0xFFu) | 0xF000u;
	ram.land_at_height = object->floor_z + 0x10u;
	if (ram.land_at_height < object->z)
	{
		on_floor = 0u;
		return on_floor;
	}
	object->z_speed = 0;
	object->z = object->floor_z;
	object->animation_flags = 0x80u;
	on_floor = 1u;
	return on_floor;
}

/* The end of the first form (step 6), by field 4E: it changes into its second form. */
void dreamland_boss_change_to_second_form(struct object *object)
{
	switch ((int8_t)(uint8_t)((uint32_t)object->dreamland_boss.change_step << 1))
	{
	case 0:
		dreamland_boss_second_change_start(object);
		return;
	case 2:
		dreamland_boss_second_change_flash(object);
		return;
	case 4:
		dreamland_boss_second_form_start(object);
		return;
	}
}

/* Stops the boss, unbeatable, for 128 frames. */
void dreamland_boss_second_change_start(struct object *object)
{
	object->flags = 0xC8u;
	object->dreamland_boss.resume_step = 6u;
	object->dreamland_boss.phase = 0u;
	object->animation = 0x81u;
	object->x_speed = 0;
	object->y_speed = 0;
	object->z_speed = 0;
	object->timer = 0x80u;
	object->dreamland_boss.change_step++;
}

/* Flashes the boss; after the wait it turns into kind BB with a sound and puts in its shadow (5280 type
   E3). */
void dreamland_boss_second_change_flash(struct object *object)
{
	struct object *ignored_object_2 = NULL;
	uint32_t slot_found = 0;
	uint16_t command = 0, ignored16 = 0, ignored16_2 = 0, ignored16_3 = 0;
	uint8_t timer = 0;

	dreamland_boss_flash_toggle(object);
	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
		return;
	command = 0x2000u;
	vector_queue_sound(command);
	object->kind = 0xBBu;
	object->animation = 0x84u;
	leftover_y = dreamland_boss_second_change_flash_child_ADDRESS;
	vector_spawn_child(object, &ignored16, &ignored_object_2, &ignored16_3, &slot_found);
	object->flags = 0x80u;
	object->timer = 0x40u;
	object->dreamland_boss.change_step++;
}

/* Flashes the boss; after the wait starts its second form (phase 2, step 7). */
void dreamland_boss_second_form_start(struct object *object)
{
	uint8_t timer = 0;

	dreamland_boss_flash_toggle(object);
	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
		return;
	dreamland_boss_flash_off(object);
	object->dreamland_boss.phase = 2u;
	object->vitality = 0xFFu;
	object->flags = 0xC0u;
	leftover_y = dreamland_boss_body_box_ADDRESS;
	vector_set_hit_box(object);
	object->state = 7u;
	object->dreamland_boss.resume_step = 7u;
	object->dreamland_boss.routine_step = 0u;
	object->dreamland_boss.change_step = 0u;
	object->dreamland_boss.keeps_acting = 0u;
}

/* The first form's hit reaction, by field 29; while it only flashes it goes on with its routine (field
   45). */
void dreamland_boss_first_form_hit(struct object *object)
{
	uint8_t step = 0;

	switch ((int8_t)(uint8_t)((uint32_t)object->action_step << 1))
	{
	case 0:
		dreamland_boss_first_form_hit_start(object);
		break;
	case 2:
		dreamland_boss_knocked_up(object);
		break;
	case 4:
		dreamland_boss_knocked_rise(object);
		break;
	case 6:
		dreamland_boss_knocked_fall(object);
		break;
	case 8:
		dreamland_boss_knocked_land(object);
		break;
	case 10:
		dreamland_boss_knocked_get_up(object);
		break;
	case -4:
		dreamland_boss_first_form_flash_end(object);
		break;
	case -2:
		dreamland_boss_first_form_flash_end_charge(object);
		break;
	}
	if (object->dreamland_boss.keeps_acting == 0u)
		return;
	step = object->dreamland_boss.resume_step;
	dreamland_boss_run_step(object, step);
}

/* Counts the flash down and goes on with the charge. */
void dreamland_boss_first_form_flash_end(struct object *object)
{
	uint8_t flash_time = 0;

	flash_time = object->dreamland_boss.flash_time;
	object->dreamland_boss.flash_time = flash_time - 1u;
	if (flash_time != 1u)
		return;
	dreamland_boss_flash_off(object);
	object->flags = 0xC8u;
	object->state = 4u;
	object->dreamland_boss.resume_step = 4u;
	object->action_step = 0u;
}

/* Counts the flash down and starts the charge again. */
void dreamland_boss_first_form_flash_end_charge(struct object *object)
{
	uint8_t flash_time = 0;

	flash_time = object->dreamland_boss.flash_time;
	object->dreamland_boss.flash_time = flash_time - 1u;
	if (flash_time != 1u)
		return;
	dreamland_boss_flash_off(object);
	object->flags = 0xC8u;
	object->state = 4u;
	object->dreamland_boss.resume_step = 4u;
	object->dreamland_boss.routine_step = 0u;
	object->action_step = 0u;
}

/* Flashes the hit boss with the hit sound; every eighth hit knocks it high into the air away from its
   player. */
void dreamland_boss_first_form_hit_start(struct object *object)
{
	uint16_t command = 0;
	struct object *target_player = NULL;
	uint16_t player_x = 0;

	object->flags = 0x88u;
	dreamland_boss_flash_on(object);
	command = 0x6600u;
	vector_queue_sound(command);
	object->dreamland_boss.hit_count--;
	if ((object->dreamland_boss.hit_count & 7u) == 0u)
	{
		object->dreamland_boss.keeps_acting = 0u;
		object->animation = 0x85u;
		object->x_speed = 0x100;
		object->z_speed = 0xD00;
		target_player = OBJECT(object->target);
		player_x = target_player->x;
		if (player_x < object->x)
			object->x_speed = 0u - object->x_speed;
		object->timer = 0x20u;
		object->action_step++;
		return;
	}
	object->dreamland_boss.keeps_acting = 1u;
	object->dreamland_boss.flash_time = 8u;
	if (object->dreamland_boss.resume_step != 4u)
	{
		object->action_step = 0xFFu;
		return;
	}
	object->action_step = 0xFEu;
}

/* Turns the flash off for the knocked boss. */
void dreamland_boss_knocked_up(struct object *object)
{
	dreamland_boss_flash_off(object);
	object->action_step++;
	dreamland_boss_knocked_rise(object);
}

/* Pulls the knocked boss down; once it falls it takes its attacking hit box. */
void dreamland_boss_knocked_rise(struct object *object)
{
	uint32_t landed = 0;

	if (object->z_speed < 0)
	{
		object->action_step++;
		object->flags = 0xCCu;
		leftover_y = dreamland_boss_attack_box_ADDRESS;
		vector_set_hit_box(object);
		return;
	}
	landed = vector_apply_gravity(object);
	if (landed)
	{
		dreamland_boss_knocked_bounce(object);
		return;
	}
}

/* Pulls the knocked boss down hard; when it lands it bounces with a thud. */
void dreamland_boss_knocked_fall(struct object *object)
{
	uint32_t on_floor = 0;

	on_floor = dreamland_boss_fall(object);
	if (on_floor == 0u)
		return;
	dreamland_boss_knocked_bounce(object);
}

/* Bounces the landed boss up again with the next of object_1a_bounce_animations and a thud. */
void dreamland_boss_knocked_bounce(struct object *object)
{
	uint16_t command = 0;

	object->retarget_time--;
	object->animation = object_1a_bounce_animations[object->retarget_time & 3u];
	object->flags = 0x88u;
	object->x_speed = 0;
	object->y_speed = 0;
	object->z_speed = 0x400;
	command = 0x6400u;
	vector_queue_sound(command);
	object->action_step = 4u;
	leftover_y = dreamland_boss_body_box_ADDRESS;
	vector_set_hit_box(object);
}

/* Pulls the boss down hard; when it lands, a thud and a 32 frames' wait. */
void dreamland_boss_knocked_land(struct object *object)
{
	uint32_t on_floor = 0;
	uint16_t command = 0;

	on_floor = dreamland_boss_fall(object);
	if (on_floor == 0u)
		return;
	object->flags = 0x88u;
	object->timer = 0x20u;
	command = 0x6400u;
	vector_queue_sound(command);
	object->action_step++;
}

/* Counts the wait down and sends the boss back to its chase. */
void dreamland_boss_knocked_get_up(struct object *object)
{
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->flags = 0xC8u;
		object->state = 3u;
		object->dreamland_boss.resume_step = 3u;
		object->action_step = 0u;
		object->dreamland_boss.routine_step = 0u;
	}
}

/* The second form's round of poses, by field 52, measuring its player and turning back at the edges. */
void dreamland_boss_pose_round(struct object *object)
{
	struct object *target = NULL;

	switch ((int8_t)(uint8_t)((uint32_t)object->dreamland_boss.routine_step << 1))
	{
	case 0:
		dreamland_boss_next_pose(object);
		break;
	case 2:
		dreamland_boss_hold_pose(object);
		break;
	}
	target = OBJECT(object->target);
	vector_measure_target(object, target);
	dreamland_boss_bounce_off_edges(object);
}

/* Takes the next pose of the round (object_1a_pose_times, object_1a_pose_animations); FF ends the round. */
void dreamland_boss_next_pose(struct object *object)
{
	uint8_t timer = 0;
	uint8_t pose_time = 0;

	object->flags = 0xC0u;
	leftover_y = dreamland_boss_body_box_ADDRESS;
	vector_set_hit_box(object);
	dreamland_boss_flash_off(object);
	object->dreamland_boss.keeps_acting = 0u;
	object->dreamland_boss.hit_count--;
	if ((object->dreamland_boss.hit_count & 3u) != 0u)
		object->dreamland_boss.keeps_acting++;
	object->retarget_time--;
	pose_time = object_1a_pose_times[object->retarget_time & 7u];
	timer = pose_time;
	if ((int8_t)pose_time < 0)
	{
		dreamland_boss_end_poses(object);
		return;
	}
	object->timer = timer;
	object->animation = object_1a_pose_animations[object->retarget_time & 7u];
	object->dreamland_boss.routine_step++;
}

/* Holds the pose for its time. */
void dreamland_boss_hold_pose(struct object *object)
{
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
	{
		vector_face_direction(object);
		return;
	}
	dreamland_boss_end_poses(object);
}

/* Ends the round of poses and sends the boss leaping (step 8), facing its player. */
void dreamland_boss_end_poses(struct object *object)
{
	object->dreamland_boss.routine_step = 0u;
	object->state = 8u;
	object->dreamland_boss.resume_step = 8u;
	dreamland_boss_flash_off(object);
	object->flags = 0xC0u;
	leftover_y = dreamland_boss_body_box_ADDRESS;
	vector_set_hit_box(object);
	vector_face_direction(object);
}

/* The second form's leap at its player, by field 52. */
void dreamland_boss_leap(struct object *object)
{
	switch ((int8_t)(uint8_t)((uint32_t)object->dreamland_boss.routine_step << 1))
	{
	case 0:
		dreamland_boss_leap_crouch(object);
		break;
	case 2:
		dreamland_boss_leap_take_off(object);
		break;
	case 4:
		dreamland_boss_leap_rise(object);
		break;
	case 6:
		dreamland_boss_leap_fall(object);
		break;
	case 8:
		dreamland_boss_leap_rebound(object);
		break;
	case 10:
		dreamland_boss_leap_land(object);
		break;
	}
	dreamland_boss_bounce_off_edges(object);
}

/* Crouches the boss, turned to the nearest player. */
void dreamland_boss_leap_crouch(struct object *object)
{
	struct object *nearest_player = NULL;

	object->flags = 0xC0u;
	dreamland_boss_flash_off(object);
	leftover_y = dreamland_boss_body_box_ADDRESS;
	vector_set_hit_box(object);
	object->dreamland_boss.keeps_acting = 1u;
	object->x_speed = 0;
	object->y_speed = 0;
	nearest_player = vector_choose_nearest_player(object);
	vector_measure_target(object, nearest_player);
	object->animation = 0x8Bu;
	object->dreamland_boss.routine_step++;
	vector_face_direction(object);
}

/* When the crouch ends, leaps the boss at its player, as far and high as its distance asks, with a
   sound. */
void dreamland_boss_leap_take_off(struct object *object)
{
	uint8_t angle = 0;
	uint16_t command = 0, direction = 0, heading = 0;
	struct object *target_player = NULL;
	uint16_t target_dx = 0;

	if ((object->animation_flags & 1u) == 0u)
		return;
	command = 0x3800u;
	vector_queue_sound(command);
	target_dx = object->target_dx;
	object->dreamland_boss.leap_distance = (target_dx >> 4) & 0xFu;
	target_player = OBJECT(object->target);
	direction = vector_direction_to(object, target_player);
	angle = (uint8_t)(direction >> 8);
	heading = ((uint32_t)angle << 8) | object_1a_leap_speeds[(int8_t)(object->dreamland_boss.leap_distance)];
	vector_set_speed_by_direction(object, heading);
	object->z_speed = (uint32_t)object_1a_leap_heights[(int8_t)(object->dreamland_boss.leap_distance)] << 8;
	object->flags = 0x80u;
	object->dreamland_boss.routine_step++;
	vector_face_direction(object);
}

/* Pulls the leaping boss down; lands it if it comes down. */
void dreamland_boss_leap_rise(struct object *object)
{
	uint32_t landed = 0;

	object->flags = 0x80u;
	if (object->z_speed < 0)
		object->dreamland_boss.routine_step++;
	landed = vector_apply_gravity(object);
	if (landed)
	{
		dreamland_boss_leap_bounce(object);
		return;
	}
}

/* Pulls the falling boss down hard until it lands. */
void dreamland_boss_leap_fall(struct object *object)
{
	uint32_t on_floor = 0;

	on_floor = dreamland_boss_fall(object);
	if (on_floor == 0u)
		return;
	dreamland_boss_leap_bounce(object);
}

/* The landed boss bounces up again with its attacking hit box and a thud. */
void dreamland_boss_leap_bounce(struct object *object)
{
	uint16_t command = 0;

	object->flags = 0xC4u;
	leftover_y = dreamland_boss_attack_box_ADDRESS;
	vector_set_hit_box(object);
	command = 0x6400u;
	vector_queue_sound(command);
	object->animation = 0x84u;
	object->z_speed = 0x400;
	object->dreamland_boss.routine_step = 4u;
}

/* Makes the bouncing boss unhittable while it comes down. */
void dreamland_boss_leap_rebound(struct object *object)
{
	object->flags = 0x80u;
	object->dreamland_boss.routine_step++;
	dreamland_boss_leap_land(object);
}

/* When the boss lands, stops it with its plain hit box and starts another round of poses. */
void dreamland_boss_leap_land(struct object *object)
{
	uint32_t landed = 0;

	landed = vector_apply_gravity(object);
	if (landed == 0u)
		return;
	object->x_speed = 0;
	object->y_speed = 0;
	object->state = 7u;
	object->dreamland_boss.resume_step = 7u;
	object->dreamland_boss.routine_step = 0u;
	dreamland_boss_flash_off(object);
	object->flags = 0xC0u;
	leftover_y = dreamland_boss_body_box_ADDRESS;
	vector_set_hit_box(object);
}

/* The second form's hit reaction, by field 29; while it only flashes it goes on with its routine (field
   45). */
void dreamland_boss_second_form_hit(struct object *object)
{
	uint8_t step = 0;

	switch ((int8_t)(uint8_t)((uint32_t)object->action_step << 1))
	{
	case 0:
		dreamland_boss_second_form_hit_start(object);
		break;
	case 2:
		dreamland_boss_second_form_reel(object);
		break;
	case 4:
		dreamland_boss_second_form_recover(object);
		break;
	case -2:
		dreamland_boss_second_form_flash_end(object);
		break;
	}
	if (object->dreamland_boss.keeps_acting == 0u)
		return;
	step = object->dreamland_boss.resume_step;
	dreamland_boss_run_step(object, step);
}

/* Counts the flash down and sends the boss back to its routine. */
void dreamland_boss_second_form_flash_end(struct object *object)
{
	uint8_t flash_time = 0;

	flash_time = object->dreamland_boss.flash_time;
	object->dreamland_boss.flash_time = flash_time - 1u;
	if (flash_time != 1u)
		return;
	object->flags = 0xC0u;
	leftover_y = dreamland_boss_body_box_ADDRESS;
	vector_set_hit_box(object);
	dreamland_boss_flash_off(object);
	object->state = object->dreamland_boss.resume_step;
}

/* Flashes the hit boss with the hit sound: while it acts (field 43) it only flashes, otherwise it reels. */
void dreamland_boss_second_form_hit_start(struct object *object)
{
	uint16_t command = 0;

	object->flags = 0x80u;
	dreamland_boss_flash_on(object);
	object->x_speed = 0;
	object->y_speed = 0;
	command = 0x6600u;
	vector_queue_sound(command);
	if (object->dreamland_boss.keeps_acting == 0u)
	{
		object->animation = 0x89u;
		object->action_step++;
		return;
	}
	object->dreamland_boss.flash_time = 8u;
	object->action_step = 0xFFu;
}

/* Turns the reeling boss's flash off. */
void dreamland_boss_second_form_reel(struct object *object)
{
	dreamland_boss_flash_off(object);
	object->action_step++;
	dreamland_boss_second_form_recover(object);
}

/* When the reel ends, gives back the plain hit box and starts another round of poses. */
void dreamland_boss_second_form_recover(struct object *object)
{
	if ((object->animation_flags & 1u) == 0u)
		return;
	object->flags = 0xC0u;
	leftover_y = dreamland_boss_body_box_ADDRESS;
	vector_set_hit_box(object);
	object->state = 7u;
	object->dreamland_boss.resume_step = 7u;
	object->action_step = 0u;
	object->dreamland_boss.routine_step = 0u;
}

/* The end of the second form (step 0A), by field 4E: it falls and changes into its third form. */
void dreamland_boss_change_to_third_form(struct object *object)
{
	switch ((int8_t)(uint8_t)((uint32_t)object->dreamland_boss.change_step << 1))
	{
	case 0:
		dreamland_boss_third_change_start(object);
		return;
	case 2:
		dreamland_boss_third_change_land(object);
		return;
	case 4:
		dreamland_boss_third_change_flash(object);
		return;
	case 6:
		dreamland_boss_third_change_kind(object);
		return;
	case 8:
		dreamland_boss_third_form_start(object);
		return;
	}
}

/* Makes the boss unbeatable with the hit sound. */
void dreamland_boss_third_change_start(struct object *object)
{
	uint16_t command = 0;

	object->flags = 0xC8u;
	object->dreamland_boss.resume_step = 0xAu;
	object->dreamland_boss.phase = 0u;
	command = 0x6600u;
	vector_queue_sound(command);
	object->dreamland_boss.change_step++;
	dreamland_boss_third_change_land(object);
}

/* Pulls the boss down; when it lands, plays animation 85 for 128 frames. */
void dreamland_boss_third_change_land(struct object *object)
{
	uint32_t landed = 0;

	landed = vector_apply_gravity(object);
	if (landed)
	{
		object->flags = 0xC8u;
		object->animation = 0x85u;
		object->x_speed = 0;
		object->y_speed = 0;
		object->z_speed = 0;
		object->timer = 0x80u;
		object->dreamland_boss.change_step++;
	}
}

/* Flashes the boss; after the wait it turns back into kind BA. */
void dreamland_boss_third_change_flash(struct object *object)
{
	uint8_t timer = 0;

	dreamland_boss_flash_toggle(object);
	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->kind = 0xBAu;
		object->animation = 0x81u;
		object->timer = 0x40u;
		object->dreamland_boss.change_step++;
	}
}

/* Flashes the boss; after the wait it turns into kind D0. */
void dreamland_boss_third_change_kind(struct object *object)
{
	uint8_t timer = 0;

	dreamland_boss_flash_toggle(object);
	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->kind = 0xD0u;
		object->animation = 0x85u;
		object->timer = 0x40u;
		object->dreamland_boss.change_step++;
	}
}

/* Flashes the boss; after the wait starts its third form (phase 3, step 0B). */
void dreamland_boss_third_form_start(struct object *object)
{
	uint8_t timer = 0;

	dreamland_boss_flash_toggle(object);
	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
		return;
	dreamland_boss_flash_off(object);
	object->dreamland_boss.phase = 3u;
	object->vitality = 0xFFu;
	object->flags = 0xC8u;
	leftover_y = dreamland_boss_body_box_ADDRESS;
	vector_set_hit_box(object);
	object->state = 0xBu;
	object->dreamland_boss.resume_step = 0xBu;
	object->dreamland_boss.routine_step = 0u;
	object->dreamland_boss.change_step = 0u;
	object->dreamland_boss.keeps_acting = 0u;
}

/* When the boss's animation ends, sends it spitting (step 0C). */
void dreamland_boss_check_spit(struct object *object)
{
	if (object->animation_flags & 1u)
	{
		object->state = 0xCu;
		object->dreamland_boss.resume_step = 0xCu;
		object->dreamland_boss.routine_step = 0u;
	}
}

/* The third form's walk at its player, by field 52, until it spits. */
void dreamland_boss_third_form_walk(struct object *object)
{
	struct object *target = NULL;

	switch ((int8_t)(uint8_t)((uint32_t)object->dreamland_boss.routine_step << 1))
	{
	case 0:
		dreamland_boss_third_form_walk_start(object);
		break;
	case 2:
		dreamland_boss_third_form_approach(object);
		break;
	case 4:
		dreamland_boss_third_form_close_in(object);
		break;
	}
	dreamland_boss_check_spit(object);
	target = OBJECT(object->target);
	vector_measure_target(object, target);
	dreamland_boss_bounce_off_edges(object);
}

/* Starts the walk at the nearest player. */
void dreamland_boss_third_form_walk_start(struct object *object)
{
	object->flags = 0xC8u;
	dreamland_boss_flash_off(object);
	object->dreamland_boss.keeps_acting = 1u;
	object->animation = 0x86u;
	vector_choose_nearest_player(object);
	object->dreamland_boss.side_flip ^= 0x80u;
	object->timer = 0xFFu;
	object->dreamland_boss.routine_step++;
}

/* Walks the boss toward its player across or in depth until it is in line with him, picking the nearest
   player every 32 frames. */
void dreamland_boss_third_form_approach(struct object *object)
{
	uint16_t target_dx = 0, target_dy = 0;

	target_dx = object->target_dx;
	if (target_dx < 0x100u || (int8_t)(object->target_direction - 0x40u - object->dreamland_boss.side_flip) < 0)
	{
		object->y_speed = 0;
		object->x_speed = 0x100;
		if ((int8_t)object->dreamland_boss.side_flip < 0)
			object->x_speed = 0u - object->x_speed;
	}
	else
	{
		object->x_speed = 0;
		object->y_speed = 0x100;
		if ((int8_t)object->target_direction < 0)
			object->y_speed = 0u - object->y_speed;
	}
	target_dy = object->target_dy;
	if (target_dy < 3u)
		object->dreamland_boss.routine_step++;
	object->timer--;
	if (object->timer == 0u)
		object->dreamland_boss.side_flip ^= 0x80u;
	if ((object->timer & 0x1Fu) == 0u)
		vector_choose_nearest_player(object);
	vector_face_direction(object);
}

/* Walks the boss across toward its player while it stays in line with him; out of line it goes back to
   approaching. */
void dreamland_boss_third_form_close_in(struct object *object)
{
	uint16_t target_dx = 0, target_dy = 0;

	target_dx = object->target_dx;
	if (target_dx >= 0xE0u)
	{
		object->y_speed = 0;
		object->x_speed = 0x100;
		if ((int8_t)(object->target_direction - 0x40u) >= 0)
			object->x_speed = 0u - object->x_speed;
	}
	else
		object->x_speed = 0;
	target_dy = object->target_dy;
	if (target_dy >= 3u)
		object->dreamland_boss.routine_step--;
	object->timer--;
	if ((object->timer & 0x1Fu) == 0u)
		vector_choose_nearest_player(object);
	vector_face_direction(object);
}

/* The third form's spit, by field 52. */
void dreamland_boss_spit(struct object *object)
{
	switch ((int8_t)(uint8_t)((uint32_t)object->dreamland_boss.routine_step << 1))
	{
	case 0:
		dreamland_boss_spit_start(object);
		break;
	case 2:
		dreamland_boss_spit_ball(object);
		break;
	case 4:
		dreamland_boss_spit_end(object);
		break;
	}
	dreamland_boss_bounce_off_edges(object);
}

/* Stops the boss and starts its spit, turned to the nearest player. */
void dreamland_boss_spit_start(struct object *object)
{
	struct object *nearest_player = NULL;

	object->flags = 0xC8u;
	dreamland_boss_flash_off(object);
	object->x_speed = 0;
	object->y_speed = 0;
	object->dreamland_boss.keeps_acting = 1u;
	object->animation = 0x87u;
	object->dreamland_boss.routine_step++;
	nearest_player = vector_choose_nearest_player(object);
	vector_measure_target(object, nearest_player);
	vector_face_direction(object);
}

/* On the marked frame, spits a ball (4D40 type 20). */
void dreamland_boss_spit_ball(struct object *object)
{
	uint32_t child_placed = 0;
	uint16_t child_object = 0;
	struct object *ignored16 = OBJECT(0u);

	if ((object->animation_flags & 2u) == 0u)
	{
		dreamland_boss_spit_end(object);
		return;
	}
	object->dreamland_boss.routine_step++;
	leftover_y = dreamland_boss_spit_ball_child_ADDRESS;
	child_object = dreamland_boss_spit_ball_child_ADDRESS;
	spawn_list_2_child(object, child_object, &ignored16, &child_placed);
}

/* When the spit ends, sends the boss walking again. */
void dreamland_boss_spit_end(struct object *object)
{
	if (object->animation_flags & 1u)
	{
		object->state = 0xBu;
		object->dreamland_boss.resume_step = 0xBu;
		object->dreamland_boss.routine_step = 0u;
		object->flags = 0xC8u;
		object->attributes &= 0x7Fu;
		object->animation_flags = 0x80u;
	}
}

/* The third form's hit reaction, by field 29; while it only flashes it goes on with its routine (field
   45). */
void dreamland_boss_third_form_hit(struct object *object)
{
	uint8_t step = 0;

	switch ((int8_t)(uint8_t)((uint32_t)object->action_step << 1))
	{
	case 0:
		dreamland_boss_third_form_hit_start(object);
		break;
	case 2:
		dreamland_boss_third_form_reel(object);
		break;
	case 4:
		dreamland_boss_third_form_reel_on(object);
		break;
	case 6:
		dreamland_boss_third_form_reel_more(object);
		break;
	case 8:
		dreamland_boss_third_form_recover(object);
		break;
	case -4:
		dreamland_boss_third_form_flash_end(object);
		break;
	case -2:
		dreamland_boss_third_form_flash_end_spit(object);
		break;
	}
	if (object->dreamland_boss.keeps_acting == 0u)
		return;
	step = object->dreamland_boss.resume_step;
	dreamland_boss_run_step(object, step);
}

/* Counts the flash down and goes on with the spit. */
void dreamland_boss_third_form_flash_end(struct object *object)
{
	uint8_t flash_time = 0;

	flash_time = object->dreamland_boss.flash_time;
	object->dreamland_boss.flash_time = flash_time - 1u;
	if (flash_time != 1u)
		return;
	dreamland_boss_flash_off(object);
	object->flags = 0xC8u;
	object->state = 0xCu;
	object->dreamland_boss.resume_step = 0xCu;
	object->action_step = 0u;
}

/* Counts the flash down and starts the spit again. */
void dreamland_boss_third_form_flash_end_spit(struct object *object)
{
	uint8_t flash_time = 0;

	flash_time = object->dreamland_boss.flash_time;
	object->dreamland_boss.flash_time = flash_time - 1u;
	if (flash_time != 1u)
		return;
	dreamland_boss_flash_off(object);
	object->flags = 0xC8u;
	object->state = 0xCu;
	object->dreamland_boss.resume_step = 0xCu;
	object->dreamland_boss.routine_step = 0u;
	object->action_step = 0u;
}

/* Flashes the hit boss with the hit sound; every eighth hit makes it reel. */
void dreamland_boss_third_form_hit_start(struct object *object)
{
	uint16_t command = 0;

	object->flags = 0x88u;
	dreamland_boss_flash_on(object);
	object->x_speed = 0;
	object->y_speed = 0;
	command = 0x6600u;
	vector_queue_sound(command);
	object->dreamland_boss.hit_count--;
	if ((object->dreamland_boss.hit_count & 7u) == 0u)
	{
		object->dreamland_boss.keeps_acting = 0u;
		object->animation = 0x83u;
		object->action_step++;
		return;
	}
	object->dreamland_boss.keeps_acting = 1u;
	object->dreamland_boss.flash_time = 8u;
	if (object->dreamland_boss.resume_step != 0xCu)
	{
		object->action_step = 0xFFu;
		return;
	}
	object->action_step = 0xFEu;
}

/* Turns the reeling boss's flash off. */
void dreamland_boss_third_form_reel(struct object *object)
{
	dreamland_boss_flash_off(object);
	object->action_step++;
	dreamland_boss_third_form_reel_on(object);
}

/* When that animation ends, plays animation 84. */
void dreamland_boss_third_form_reel_on(struct object *object)
{
	if (object->animation_flags & 1u)
	{
		object->animation = 0x84u;
		object->action_step++;
	}
}

/* When that animation ends, plays the next of object_1a_repeat_animations. */
void dreamland_boss_third_form_reel_more(struct object *object)
{
	if (object->animation_flags & 1u)
	{
		object->retarget_time--;
		object->animation = object_1a_repeat_animations[object->retarget_time & 3u];
		object->action_step++;
	}
}

/* When that animation ends, sends the boss walking again. */
void dreamland_boss_third_form_recover(struct object *object)
{
	if (object->animation_flags & 1u)
	{
		object->animation = 0x86u;
		object->flags = 0xC8u;
		object->state = 0xBu;
		object->dreamland_boss.resume_step = 0xBu;
		object->action_step = 0u;
	}
}

/* The end of the third form (step 0E), by field 4E: it changes into its last form. */
void dreamland_boss_change_to_last_form(struct object *object)
{
	switch ((int8_t)(uint8_t)((uint32_t)object->dreamland_boss.change_step << 1))
	{
	case 0:
		dreamland_boss_last_change_start(object);
		return;
	case 2:
		dreamland_boss_last_change_pose(object);
		return;
	case 4:
		dreamland_boss_last_change_kind(object);
		return;
	case 6:
		dreamland_boss_last_form_start(object);
		return;
	}
}

/* Stops the boss, unbeatable, for 128 frames. */
void dreamland_boss_last_change_start(struct object *object)
{
	object->flags = 0xC8u;
	object->dreamland_boss.resume_step = 0xEu;
	object->dreamland_boss.phase = 0u;
	object->animation = 0x83u;
	object->x_speed = 0;
	object->y_speed = 0;
	object->z_speed = 0;
	object->timer = 0x80u;
	object->dreamland_boss.change_step++;
}

/* Flashes the boss; after the wait plays animation 8A. */
void dreamland_boss_last_change_pose(struct object *object)
{
	uint8_t timer = 0;

	dreamland_boss_flash_toggle(object);
	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->animation = 0x8Au;
		object->timer = 0x40u;
		object->dreamland_boss.change_step++;
	}
}

/* Flashes the boss; after the wait it turns back into kind BA. */
void dreamland_boss_last_change_kind(struct object *object)
{
	uint8_t timer = 0;

	dreamland_boss_flash_toggle(object);
	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->kind = 0xBAu;
		object->animation = 0x81u;
		object->timer = 0x40u;
		object->dreamland_boss.change_step++;
	}
}

/* Flashes the boss; after the wait it starts its wobble (step 0F), unbeatable. */
void dreamland_boss_last_form_start(struct object *object)
{
	uint8_t timer = 0;

	dreamland_boss_flash_toggle(object);
	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
		return;
	dreamland_boss_flash_off(object);
	object->animation = 0x82u;
	object->dreamland_boss.phase = 0u;
	object->vitality = 0xFFu;
	object->flags = 0xC8u;
	object->state = 0xFu;
	object->dreamland_boss.resume_step = 0xFu;
	object->dreamland_boss.routine_step = 0u;
	object->dreamland_boss.change_step = 0u;
}

/* The boss's wobble before it puts out its chain, by field 52. */
void dreamland_boss_wobble(struct object *object)
{
	switch ((int8_t)(uint8_t)((uint32_t)object->dreamland_boss.routine_step << 1))
	{
	case 0:
		dreamland_boss_wobble_start(object);
		return;
	case 2:
		dreamland_boss_stretch_tall(object);
		return;
	case 4:
		dreamland_boss_squash_short(object);
		return;
	case 6:
		dreamland_boss_stretch_wide(object);
		return;
	case 8:
		dreamland_boss_squash_narrow(object);
		return;
	case 10:
		dreamland_boss_wobble_wait(object);
		return;
	case 12:
		dreamland_boss_put_out_chain(object);
		return;
	case 14:
		dreamland_boss_last_form_fight(object);
		return;
	}
}

/* Starts the wobble at its plain size: 4 rounds of 4 squeezes. */
void dreamland_boss_wobble_start(struct object *object)
{
	object->flags = 0xC8u;
	object->zoom_x = 0x40u;
	object->zoom_y = 0x40u;
	object->timer = 2u;
	object->dreamland_boss.legs_left = 4u;
	object->retarget_time = 4u;
	object->dreamland_boss.routine_step++;
}

/* Stretches the boss taller for 2 frames. */
void dreamland_boss_stretch_tall(struct object *object)
{
	uint8_t timer = 0;

	object->flags |= 0xD8u;
	object->zoom_y += object->dreamland_boss.legs_left;
	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->timer = 2u;
		object->dreamland_boss.routine_step++;
	}
}

/* Squashes the boss back down for 2 frames. */
void dreamland_boss_squash_short(struct object *object)
{
	uint8_t timer = 0;

	object->flags |= 0xD8u;
	object->zoom_y -= object->dreamland_boss.legs_left;
	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->timer = 2u;
		object->dreamland_boss.routine_step++;
	}
}

/* Stretches the boss wider for 2 frames. */
void dreamland_boss_stretch_wide(struct object *object)
{
	uint8_t timer = 0;

	object->flags |= 0xD8u;
	object->zoom_x += object->dreamland_boss.legs_left;
	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->timer = 2u;
		object->dreamland_boss.routine_step++;
	}
}

/* Squashes the boss back narrower; after the squeezes and rounds, waits 128 frames. */
void dreamland_boss_squash_narrow(struct object *object)
{
	uint8_t timer = 0, legs_left = 0, retarget_time = 0;

	object->flags |= 0xD8u;
	object->zoom_x -= object->dreamland_boss.legs_left;
	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
		return;
	object->timer = 2u;
	legs_left = object->dreamland_boss.legs_left;
	object->dreamland_boss.legs_left = legs_left - 1u;
	if (legs_left != 1u)
	{
		object->dreamland_boss.routine_step = 1u;
		return;
	}
	retarget_time = object->retarget_time;
	object->retarget_time = retarget_time - 1u;
	if (retarget_time == 1u)
	{
		object->timer = 0x80u;
		object->dreamland_boss.routine_step++;
		return;
	}
	object->dreamland_boss.legs_left = 4u;
	object->dreamland_boss.routine_step = 1u;
}

/* Counts the wait down. */
void dreamland_boss_wobble_wait(struct object *object)
{
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
		object->dreamland_boss.routine_step++;
}

/* Puts out the boss's chain of balls (4F80 type FF), held by the boss, and sets work RAM 185A. */
void dreamland_boss_put_out_chain(struct object *object)
{
	uint32_t slot_found = 0;
	uint16_t ignored16 = 0, ignored16_2 = 0;
	struct object *object_2 = OBJECT(0u);

	leftover_y = dreamland_boss_put_out_chain_child_ADDRESS;
	vector_spawn_child(object, &ignored16, &object_2, &ignored16_2, &slot_found);
	if (slot_found)
	{
		object_2->target = ADDRESS(object);
		object->dreamland_boss.chain = ADDRESS(object_2);
		ram.player_balloons_off = 1u;
		object->timer = 0x80u;
		object->dreamland_boss.routine_step++;
	}
}

/* Counts down, then starts the last form (phase 4): it creeps at the players and lashes its chain. */
void dreamland_boss_last_form_fight(struct object *object)
{
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->vitality = 0xFFu;
		object->dreamland_boss.phase = 4u;
		object->state = 0x10u;
		object->dreamland_boss.resume_step = 0x10u;
		object->dreamland_boss.routine_step = 0u;
	}
}

/* The last form's creep at the players, by field 52. */
void dreamland_boss_creep(struct object *object)
{
	switch ((int8_t)(uint8_t)((uint32_t)object->dreamland_boss.routine_step << 1))
	{
	case 0:
		dreamland_boss_creep_start(object);
		break;
	case 2:
		dreamland_boss_creep_end(object);
		break;
	}
}

/* Sends the boss slowly at the nearest player for the time object_1a_approach_times gives. */
void dreamland_boss_creep_start(struct object *object)
{
	uint8_t angle = 0;
	uint16_t direction = 0, heading = 0;
	struct object *nearest_player = NULL;

	object->flags = 0xC8u;
	dreamland_boss_flash_off(object);
	nearest_player = vector_choose_nearest_player(object);
	direction = vector_direction_to(object, nearest_player);
	angle = (uint8_t)(direction >> 8);
	heading = ((uint32_t)angle << 8) | 0x20u;
	vector_set_speed_by_direction(object, heading);
	object->dreamland_boss.hit_count--;
	object->timer = object_1a_approach_times[object->dreamland_boss.hit_count & 0xFu];
	object->dreamland_boss.routine_step++;
}

/* Counts down, then stops the boss with a sound and sends it lashing (step 11). */
void dreamland_boss_creep_end(struct object *object)
{
	uint16_t command = 0;
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
		return;
	command = 0x6700u;
	vector_queue_sound(command);
	object->x_speed = 0;
	object->y_speed = 0;
	object->state = 0x11u;
	object->dreamland_boss.resume_step = 0x11u;
	object->dreamland_boss.routine_step = 0u;
}

/* The last form's lash, by field 52. */
void dreamland_boss_lash(struct object *object)
{
	switch ((int8_t)(uint8_t)((uint32_t)object->dreamland_boss.routine_step << 1))
	{
	case 0:
		dreamland_boss_lash_start(object);
		return;
	case 2:
		dreamland_boss_lash_end(object);
		return;
	}
}

/* Sends the chain's head out (its step 2) and turns the boss to the nearest player for 128 frames. */
void dreamland_boss_lash_start(struct object *object)
{
	struct object *chain = NULL, *chain_head = NULL, *nearest_player = NULL;

	object->flags = 0xC8u;
	chain = OBJECT(object->dreamland_boss.chain);
	chain_head = OBJECT(chain->parent);
	chain_head->state = 2u;
	nearest_player = vector_choose_nearest_player(object);
	vector_measure_target(object, nearest_player);
	vector_face_direction(object);
	object->timer = 0x80u;
	object->dreamland_boss.routine_step++;
}

/* Counts down and sends the boss creeping again. */
void dreamland_boss_lash_end(struct object *object)
{
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->state = 0x10u;
		object->dreamland_boss.resume_step = 0x10u;
		object->dreamland_boss.routine_step = 0u;
	}
}

/* The beaten boss (step 13), by field 29: it pulls its chain back, bursts, lets out what it held and
   goes, which ends the stage. */
void dreamland_boss_defeat(struct object *object)
{
	uint8_t step_offset = 0, step_offset_2 = 0;

	step_offset = (uint32_t)object->action_step << 1;
	step_offset_2 = step_offset;
	switch ((int8_t)step_offset)
	{
	case 0:
		dreamland_boss_defeat_start(object);
		break;
	case 2:
		dreamland_boss_defeat_reach_middle(object);
		break;
	case 4:
		dreamland_boss_defeat_pop_chain(object);
		break;
	case 6:
		dreamland_boss_defeat_burst(object);
		break;
	case 8:
		dreamland_boss_defeat_release(object);
		break;
	case 10:
		dreamland_boss_defeat_bounce(object);
		break;
	case 12:
		dreamland_boss_defeat_land(object);
		break;
	case 14:
		dreamland_boss_defeat_vanish(object, step_offset_2);
		break;
	}
	ram.camera_x_held--;
}

/* Pulls the chain's head back (its step 5), with a sound, and walks the boss to the middle of the
   screen. */
void dreamland_boss_defeat_start(struct object *object)
{
	uint16_t command = 0;
	struct object *chain = NULL, *chain_head = NULL;
	uint16_t boss_x = 0;

	object->flags = 0x88u;
	chain = OBJECT(object->dreamland_boss.chain);
	chain_head = OBJECT(chain->parent);
	chain_head->state = 5u;
	dreamland_boss_flash_off(object);
	command = 0xFD00u;
	vector_queue_sound(command);
	object->x_speed = 0x100;
	boss_x = object->x;
	if (boss_x >= 0xE0u)
		object->x_speed = 0u - object->x_speed;
	object->action_step++;
}

/* When the boss reaches the middle, stops it with animation 81 for 64 frames. */
void dreamland_boss_defeat_reach_middle(struct object *object)
{
	uint16_t boss_x = 0, middle_offset = 0;

	boss_x = object->x;
	middle_offset = boss_x - 0xC0u;
	if (middle_offset < 0x40u)
	{
		object->animation = 0x81u;
		object->x_speed = 0;
		object->y_speed = 0;
		object->timer = 0x40u;
		object->action_step++;
	}
}

/* Counts down, then bursts the chain from its head (its step FE) and waits 128 frames. */
void dreamland_boss_defeat_pop_chain(struct object *object)
{
	struct object *chain = NULL, *chain_head = NULL;
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		chain = OBJECT(object->dreamland_boss.chain);
		chain_head = OBJECT(chain->parent);
		chain_head->state = 0xFEu;
		object->timer = 0x80u;
		object->action_step++;
	}
}

/* Counts down, then bursts the boss (kind D1) with its sounds, for 128 frames. */
void dreamland_boss_defeat_burst(struct object *object)
{
	uint16_t command = 0;
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
		return;
	object->x_speed = 0;
	object->y_speed = 0;
	command = 0x9800u;
	vector_queue_sound(command);
	command = 0x7100u;
	vector_queue_sound(command);
	object->z = 0x40u;
	object->kind = 0xD1u;
	object->animation = 0x88u;
	leftover_y = dreamland_boss_defeat_burst_box_ADDRESS;
	vector_set_hit_box(object);
	object->flags = 0xC4u;
	object->timer = 0x80u;
	object->action_step++;
}

/* Lets out one of object_1a_released_objects (4D40 type 27) every 32 frames, then makes what is left of
   the boss jump. */
void dreamland_boss_defeat_release(struct object *object)
{
	struct object *ignored_object_2 = NULL;
	uint32_t slot_found = 0;
	uint8_t time_left = 0;
	uint16_t ignored16 = 0, ignored16_2 = 0, ignored16_3 = 0;
	uint8_t timer = 0;

	object->flags = 0x80u;
	time_left = object->timer;
	if (time_left >= 0x40u && (time_left & 0x1Fu) == 0u)
	{
		object->dreamland_boss.legs_left--;
		leftover_y = object_1a_released_objects[object->dreamland_boss.legs_left & 3u];
		vector_spawn_child(object, &ignored16, &ignored_object_2, &ignored16_3, &slot_found);
	}
	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->animation = 0x81u;
		object->z_speed = 0x400;
		object->flags = 0x88u;
		object->shadow_player &= ~0xFu;
		object->attributes |= 0x40u;
		object->points |= 0x80u;
		object->timer = 0x40u;
		object->action_step++;
	}
}

/* When it lands, bounces it again with a thud. */
void dreamland_boss_defeat_bounce(struct object *object)
{
	uint32_t landed = 0;
	uint16_t command = 0;

	landed = vector_apply_gravity(object);
	if (landed == 0u)
		return;
	command = 0x2000u;
	vector_queue_sound(command);
	object->z_speed = 0x400;
	object->flags = 0x88u;
	object->action_step++;
}

/* When it lands again, a thud and a 128 frames' wait. */
void dreamland_boss_defeat_land(struct object *object)
{
	uint32_t landed = 0;
	uint16_t command = 0;

	landed = vector_apply_gravity(object);
	if (landed == 0u)
		return;
	object->flags = 0x88u;
	command = 0x2000u;
	vector_queue_sound(command);
	object->timer = 0x80u;
	object->action_step++;
}

/* Flickers what is left of the boss away and frees its slot: the stage is cleared (direct page 7D) and
   the step goes on (4804). */
void dreamland_boss_defeat_vanish(struct object *object, uint8_t step_offset)
{
	uint16_t command = 0;
	uint8_t timer = 0;
	uint32_t step_subphase_halfword = 0;

	if (object->timer < 0x40u)
		object->flags ^= 0x84u;
	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->flags = 0u;
		ram.boss_beaten = 1u;
		ram.step_phase++;
		step_subphase_halfword = 0x100u | step_offset;
		ram.step_subphase = (uint8_t)(step_subphase_halfword >> 8u);
		ram.step_countdown = (uint8_t)step_subphase_halfword;
		return;
	}
	if (object->timer == 0x40u)
	{
		command = 0x9600u;
		vector_queue_sound(command);
	}
}
