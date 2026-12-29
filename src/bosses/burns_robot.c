/**
 *    Name:        bosses/burns_robot.c
 *    Description: Mr. Burns' robot (4F80 type EC, kinds CC-D4): its entrance, its forms and attacks, how each form breaks
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Mr. Burns' robot (type EC): counts its timers up, takes the players' blows, runs its handler by its
   handler number (field 02), and while it walks turns round at walls. */
void burns_robot_run(struct object *robot)
{
	uint32_t negative = 0;
	uint8_t cell = 0, look_ahead_high = 0, look_ahead_low = 0;
	uint16_t floor_cell = 0, handlers = 0;
	uint8_t state = 0, state_2 = 0, state_3 = 0, walk_direction = 0, walk_direction_2 = 0, walk_direction_3 = 0;
	uint16_t lob_frames = 0, new_lob_frames = 0, volley_frames = 0, new_volley_frames = 0, part_frames = 0, new_part_frames = 0, x_speed = 0, look_ahead_left = 0, look_ahead_right = 0, saved_look_ahead = 0, y_speed = 0;

	lob_frames = robot->burns_robot.lob_frames;
	new_lob_frames = lob_frames + 1u;
	robot->burns_robot.lob_frames = new_lob_frames;
	volley_frames = robot->burns_robot.volley_frames;
	new_volley_frames = volley_frames + 1u;
	robot->burns_robot.volley_frames = new_volley_frames;
	part_frames = robot->burns_robot.part_frames;
	new_part_frames = part_frames + 1u;
	robot->burns_robot.part_frames = new_part_frames;
	state = robot->state;
	if (state != 0xF9u)
		burns_robot_check_hit(robot);
	handlers = burns_robot_states_ADDRESS;
	state_2 = robot->state;
	switch ((int8_t)(uint8_t)((uint32_t)state_2 << 1))
	{
	case 0:
		burns_robot_entrance(robot);
		break;
	case 2:
		burns_robot_walk_form_0(robot);
		break;
	case 4:
		burns_robot_walk_form_1(robot);
		break;
	case 6:
	case 8:
	case 10:
		burns_robot_walk_late_forms(robot);
		break;
	case 12:
	case 14:
	case 16:
		burns_robot_swing(robot);
		break;
	case 18:
		burns_robot_volley(robot);
		break;
	case 20:
		burns_robot_lunge(robot);
		break;
	case 22:
		burns_robot_part_attack(robot);
		break;
	case 24:
		burns_robot_lob_bombs(robot);
		break;
	case 26:
		burns_robot_gloat(robot);
		break;
	case 28:
		burns_robot_drop_maggie(robot);
		break;
	case 30:
		burns_robot_walk_to_maggie(robot);
		break;
	case 32:
		burns_robot_stop_at_maggie(robot);
		break;
	case 34:
		burns_robot_let_burns_out(robot);
		break;
	case 36:
		burns_robot_leave(robot);
		break;
	case 38:
	case 42:
		burns_robot_start_breaking(robot);
		break;
	case 40:
		burns_robot_shed_form_3(robot);
		break;
	case 44:
		burns_robot_shed_form_2(robot);
		break;
	case 46:
	case 60:
		burns_robot_broken_shake(robot);
		break;
	case 48:
	case 62:
		burns_robot_broken_cry(robot);
		break;
	case 50:
		burns_robot_shed_form_1(robot);
		break;
	case 52:
	case 66:
		burns_robot_fall_down(robot);
		break;
	case 54:
	case 68:
		burns_robot_lie_broken(robot);
		break;
	case 56:
	case 70:
		burns_robot_rise_as_next_form(robot);
		break;
	case 58:
	case 72:
		burns_robot_start_form(robot);
		break;
	case 64:
		burns_robot_shed_form_0(robot);
		break;
	case 74:
		burns_robot_hurt_flash(robot, handlers);
		break;
	case 76:
		burns_robot_hurt_end(robot);
		break;
	case 78:
		burns_robot_place(robot);
		break;
	case 80:
		burns_robot_wait_for_story(robot);
		break;
	case 82:
		burns_robot_appear(robot);
		break;
	case 84:
		burns_robot_step_up(robot);
		break;
	case 86:
		burns_robot_speak(robot);
		break;
	case 88:
		burns_robot_toss_part(robot);
		break;
	case 90:
		burns_robot_start_fight(robot);
		break;
	case 92:
		burns_robot_ready(robot);
		break;
	case 94:
	case 100:
		burns_robot_stop_and_wind_up(robot);
		break;
	case 96:
	case 116:
		burns_robot_swing_hit(robot);
		break;
	case 98:
	case 118:
		burns_robot_walk_on(robot);
		break;
	case 102:
		burns_robot_fire_shot(robot);
		break;
	case 104:
		burns_robot_volley_next(robot);
		break;
	case 106:
		burns_robot_volley_end(robot);
		break;
	case -12:
		burns_robot_final_defeat(robot);
		break;
	case -10:
		burns_robot_form_3_broken(robot);
		break;
	case -8:
		burns_robot_form_2_broken(robot);
		break;
	case -6:
		burns_robot_form_1_broken(robot);
		break;
	case -4:
		burns_robot_form_0_broken(robot);
		break;
	case -2:
		burns_robot_hurt(robot);
		break;
	}
	state_3 = robot->state;
	if (state_3 == 0u)
		return;
	x_speed = robot->x_speed;
	look_ahead_low = (uint8_t)x_speed;
	look_ahead_high = (uint8_t)(x_speed >> 8);
	if ((int16_t)x_speed < 0)
	{
		look_ahead_left = (((uint32_t)look_ahead_high << 8) | (look_ahead_low & 0xFFu)) - 0x20u;
		look_ahead_low = (uint8_t)look_ahead_left;
		look_ahead_high = (uint8_t)(look_ahead_left >> 8);
	}
	else
	{
		look_ahead_right = (((uint32_t)look_ahead_high << 8) | (look_ahead_low & 0xFFu)) + 0x20u;
		look_ahead_low = (uint8_t)look_ahead_right;
		look_ahead_high = (uint8_t)(look_ahead_right >> 8);
	}
	ram.floor_probe_dx = ((uint32_t)look_ahead_high << 8) | (look_ahead_low & 0xFFu);
	ram.wall_probe_dx = ((uint32_t)look_ahead_high << 8) | (look_ahead_low & 0xFFu);
	ram.floor_probe_dy = 0;
	floor_cell = floor_at_scratch_offset(robot);
	cell = (uint8_t)(floor_cell >> 8);
	if ((int8_t)cell < 0)
	{
		walk_direction = robot->burns_robot.walk_direction;
		robot->burns_robot.walk_direction = 0x80u - walk_direction;
		burns_robot_stop(robot);
		return;
	}
	vector_floor_ahead_y(robot, &floor_cell, &negative);
	cell = (uint8_t)(floor_cell >> 8);
	if ((int8_t)cell < 0)
	{
		walk_direction_2 = robot->burns_robot.walk_direction;
		robot->burns_robot.walk_direction = 0u - walk_direction_2;
		burns_robot_stop(robot);
		return;
	}
	saved_look_ahead = ram.wall_probe_dx;
	ram.floor_probe_dx = saved_look_ahead;
	y_speed = robot->y_speed;
	ram.floor_probe_dy = y_speed;
	floor_cell = floor_at_scratch_offset(robot);
	cell = (uint8_t)(floor_cell >> 8);
	if ((int8_t)cell >= 0)
		return;
	walk_direction_3 = robot->burns_robot.walk_direction;
	robot->burns_robot.walk_direction = walk_direction_3 - 0x80u;
	burns_robot_stop(robot);
}

/* Its last form broken: drops Maggie's object, walks to it, stops and lets Mr. Burns out, then is gone. */
void burns_robot_final_defeat(struct object *robot)
{
	uint16_t steps = 0;
	uint8_t step = 0;

	for (;;)
	{
		steps = burns_robot_final_defeat_actions_ADDRESS;
		step = robot->burns_robot.step;
		switch ((int8_t)(uint8_t)((uint32_t)step << 1))
		{
		case 0:
			burns_robot_drop_maggie(robot);
			return;
		case 2:
			burns_robot_walk_to_maggie(robot);
			return;
		case 4:
			burns_robot_stop_at_maggie(robot);
			return;
		case 6:
			burns_robot_let_burns_out(robot);
			return;
		case 8:
			burns_robot_leave(robot);
			return;
		case 10:
		case 14:
			burns_robot_start_breaking(robot);
			return;
		case 12:
			burns_robot_shed_form_3(robot);
			return;
		case 16:
			burns_robot_shed_form_2(robot);
			return;
		case 18:
		case 32:
			burns_robot_broken_shake(robot);
			return;
		case 20:
		case 34:
			burns_robot_broken_cry(robot);
			return;
		case 22:
			burns_robot_shed_form_1(robot);
			return;
		case 24:
		case 38:
			burns_robot_fall_down(robot);
			return;
		case 26:
		case 40:
			burns_robot_lie_broken(robot);
			return;
		case 28:
		case 42:
			burns_robot_rise_as_next_form(robot);
			return;
		case 30:
		case 44:
			burns_robot_start_form(robot);
			return;
		case 36:
			burns_robot_shed_form_0(robot);
			return;
		case 46:
			burns_robot_hurt_flash(robot, steps);
			return;
		case 48:
			burns_robot_hurt_end(robot);
			return;
		case 50:
			burns_robot_place(robot);
			return;
		case 52:
			burns_robot_wait_for_story(robot);
			return;
		case 54:
			burns_robot_appear(robot);
			return;
		case 56:
			burns_robot_step_up(robot);
			return;
		case 58:
			burns_robot_speak(robot);
			return;
		case 60:
			burns_robot_toss_part(robot);
			return;
		case 62:
			burns_robot_start_fight(robot);
			return;
		case 64:
			burns_robot_ready(robot);
			return;
		case 66:
		case 72:
			burns_robot_stop_and_wind_up(robot);
			return;
		case 68:
		case 88:
			burns_robot_swing_hit(robot);
			return;
		case 70:
		case 90:
			burns_robot_walk_on(robot);
			return;
		case 74:
			burns_robot_fire_shot(robot);
			return;
		case 76:
			burns_robot_volley_next(robot);
			return;
		case 78:
			break;
		case -40:
			continue;
		case -38:
			burns_robot_form_3_broken(robot);
			return;
		case -36:
			burns_robot_form_2_broken(robot);
			return;
		case -34:
			burns_robot_form_1_broken(robot);
			return;
		case -32:
			burns_robot_form_0_broken(robot);
			return;
		case -30:
			burns_robot_hurt(robot);
			return;
		case -28:
			burns_robot_entrance(robot);
			return;
		case -26:
			burns_robot_walk_form_0(robot);
			return;
		case -24:
			burns_robot_walk_form_1(robot);
			return;
		case -22:
		case -20:
		case -18:
			burns_robot_walk_late_forms(robot);
			return;
		case -16:
		case -14:
		case -12:
			burns_robot_swing(robot);
			return;
		case -10:
			burns_robot_volley(robot);
			return;
		case -8:
			burns_robot_lunge(robot);
			return;
		case -6:
			burns_robot_part_attack(robot);
			return;
		case -4:
			burns_robot_lob_bombs(robot);
			return;
		case -2:
			burns_robot_gloat(robot);
			return;
		}
		break;
	}
	burns_robot_volley_end(robot);
}

/* Puts in Maggie's object (5280 type E7) at the stage's x 420 and keeps it; walks 192 frames, then up to
   256 more until there. */
void burns_robot_drop_maggie(struct object *robot)
{
	uint32_t carry = 0;
	uint8_t list = 0;
	struct object *maggie_object = NULL;
	uint8_t step = 0;
	uint16_t maggie_x = 0, maggie_y = 0;

	robot->animation = 0x84u;
	list = 1u;
	vector_find_free_slot(list, &maggie_object, &carry);
	maggie_object->type = -0x19;
	maggie_x = 0x420u - ram.camera_x;
	maggie_object->x = maggie_x;
	maggie_y = 0xA8u + ram.camera_y;
	maggie_object->y = maggie_y;
	robot->burns_robot.maggie = ADDRESS(maggie_object);
	robot->burns_robot.wait_frames = 0xC0u;
	robot->burns_robot.walk_frames = 0x100u;
	step = robot->burns_robot.step;
	robot->burns_robot.step = step + 1u;
}

/* Walks to Maggie's object, staggering; once there (or out of time) sound 6E and the next step. */
void burns_robot_walk_to_maggie(struct object *robot)
{
	uint16_t command = 0, direction = 0, distance = 0;
	struct object *object = NULL;
	uint8_t wait_frames = 0, wait_frames_2 = 0, step = 0;
	uint16_t walk_frames = 0, robot_x = 0, maggie_x = 0, robot_y = 0, maggie_y = 0, x_speed = 0;
	struct object *maggie = NULL;

	maggie = OBJECT(robot->burns_robot.maggie);
	object = maggie;
	wait_frames = robot->burns_robot.wait_frames;
	if (wait_frames != 0u)
	{
		wait_frames_2 = robot->burns_robot.wait_frames;
		robot->burns_robot.wait_frames = wait_frames_2 - 1u;
	}
	else
	{
		walk_frames = robot->burns_robot.walk_frames;
		robot->burns_robot.walk_frames = walk_frames - 1u;
		if (walk_frames == 1u)
		{
			command = 0x6E00u;
			vector_queue_sound(command);
			step = robot->burns_robot.step;
			robot->burns_robot.step = step + 1u;
			return;
		}
		robot_x = robot->x;
		maggie_x = object->x;
		distance = robot_x - maggie_x;
		if ((int16_t)(distance >> 15 ? 0u - distance : distance) <= 0x20)
		{
			robot_y = robot->y;
			maggie_y = object->y;
			distance = robot_y - maggie_y;
			if ((int16_t)(distance >> 15 ? 0u - distance : distance) <= 0x20)
			{
				command = 0x6E00u;
				vector_queue_sound(command);
				step = robot->burns_robot.step;
				robot->burns_robot.step = step + 1u;
				return;
			}
		}
	}
	direction = vector_direction_to(robot, object);
	robot->burns_robot.aim = direction >> 8;
	burns_robot_steer(robot);
	ram.stagger_speed = 0x300;
	if ((((uint16_t)((uint32_t)(uint8_t)ram.frame_count << 8) >> 8) & 1u) != 0u)
		ram.stagger_speed = 0u - ram.stagger_speed;
	x_speed = robot->x_speed;
	robot->x_speed = x_speed + ram.stagger_speed;
}

/* Starts breaking down (sound 6E, its look) and stops. */
void burns_robot_stop_at_maggie(struct object *robot)
{
	burns_robot_start_breaking(robot);
	burns_robot_stop(robot);
}

/* When its animation ends, Mr. Burns comes out of it (5280 type E2), he and Maggie's object linked; the
   robot shows kind D4. */
void burns_robot_let_burns_out(struct object *robot)
{
	uint32_t carry = 0;
	uint8_t list = 0;
	uint16_t part_code = 0;
	struct object *burns_object = NULL, *maggie_object = NULL;
	uint8_t animation_flags = 0, step = 0;
	struct object *maggie = NULL;

	animation_flags = robot->animation_flags;
	if ((animation_flags & 1u) == 0u)
		return;
	list = 1u;
	vector_find_free_slot(list, &burns_object, &carry);
	part_code = 0x701u;
	burns_robot_place_part(robot, burns_object, part_code);
	burns_object->flags = 0x80u;
	maggie = OBJECT(robot->burns_robot.maggie);
	maggie_object = maggie;
	leftover_y = ADDRESS(maggie_object);
	maggie_object->rescued_maggie.burns = ADDRESS(burns_object);
	burns_object->mr_burns.maggie = ADDRESS(maggie_object);
	robot->kind = 0xD4u;
	robot->animation = 0x89u;
	step = robot->burns_robot.step;
	robot->burns_robot.step = step + 1u;
}

/* When its animation ends, gives its score and is gone. */
void burns_robot_leave(struct object *robot)
{
	uint8_t animation_flags = 0, points = 0;

	animation_flags = robot->animation_flags;
	if ((animation_flags & 1u) != 0u)
	{
		points = robot->points;
		robot->points = points | 0x81u;
		robot->flags = 0u;
	}
}

/* Form 3 broken: slows, sheds its pieces and goes on as form 4. */
void burns_robot_form_3_broken(struct object *robot)
{
	uint16_t steps = 0;
	uint8_t step = 0;

	for (;;)
	{
		steps = burns_robot_form_3_broken_actions_ADDRESS;
		step = robot->burns_robot.step;
		switch ((int8_t)(uint8_t)((uint32_t)step << 1))
		{
		case 0:
		case 4:
			burns_robot_start_breaking(robot);
			return;
		case 2:
			burns_robot_shed_form_3(robot);
			return;
		case 6:
			burns_robot_shed_form_2(robot);
			return;
		case 8:
		case 22:
			burns_robot_broken_shake(robot);
			return;
		case 10:
		case 24:
			burns_robot_broken_cry(robot);
			return;
		case 12:
			burns_robot_shed_form_1(robot);
			return;
		case 14:
		case 28:
			burns_robot_fall_down(robot);
			return;
		case 16:
		case 30:
			burns_robot_lie_broken(robot);
			return;
		case 18:
		case 32:
			burns_robot_rise_as_next_form(robot);
			return;
		case 20:
		case 34:
			burns_robot_start_form(robot);
			return;
		case 26:
			burns_robot_shed_form_0(robot);
			return;
		case 36:
			burns_robot_hurt_flash(robot, steps);
			return;
		case 38:
			burns_robot_hurt_end(robot);
			return;
		case 40:
			burns_robot_place(robot);
			return;
		case 42:
			burns_robot_wait_for_story(robot);
			return;
		case 44:
			burns_robot_appear(robot);
			return;
		case 46:
			burns_robot_step_up(robot);
			return;
		case 48:
			burns_robot_speak(robot);
			return;
		case 50:
			burns_robot_toss_part(robot);
			return;
		case 52:
			burns_robot_start_fight(robot);
			return;
		case 54:
			burns_robot_ready(robot);
			return;
		case 56:
		case 62:
			burns_robot_stop_and_wind_up(robot);
			return;
		case 58:
		case 78:
			burns_robot_swing_hit(robot);
			return;
		case 60:
		case 80:
			burns_robot_walk_on(robot);
			return;
		case 64:
			burns_robot_fire_shot(robot);
			return;
		case 66:
			burns_robot_volley_next(robot);
			return;
		case 68:
			break;
		case -50:
			burns_robot_final_defeat(robot);
			return;
		case -48:
			continue;
		case -46:
			burns_robot_form_2_broken(robot);
			return;
		case -44:
			burns_robot_form_1_broken(robot);
			return;
		case -42:
			burns_robot_form_0_broken(robot);
			return;
		case -40:
			burns_robot_hurt(robot);
			return;
		case -38:
			burns_robot_entrance(robot);
			return;
		case -36:
			burns_robot_walk_form_0(robot);
			return;
		case -34:
			burns_robot_walk_form_1(robot);
			return;
		case -32:
		case -30:
		case -28:
			burns_robot_walk_late_forms(robot);
			return;
		case -26:
		case -24:
		case -22:
			burns_robot_swing(robot);
			return;
		case -20:
			burns_robot_volley(robot);
			return;
		case -18:
			burns_robot_lunge(robot);
			return;
		case -16:
			burns_robot_part_attack(robot);
			return;
		case -14:
			burns_robot_lob_bombs(robot);
			return;
		case -12:
			burns_robot_gloat(robot);
			return;
		case -10:
			burns_robot_drop_maggie(robot);
			return;
		case -8:
			burns_robot_walk_to_maggie(robot);
			return;
		case -6:
			burns_robot_stop_at_maggie(robot);
			return;
		case -4:
			burns_robot_let_burns_out(robot);
			return;
		case -2:
			burns_robot_leave(robot);
			return;
		}
		break;
	}
	burns_robot_volley_end(robot);
}

/* At its frame: the next music, pieces 3 and 4 fly off both ways, and it goes on as the next form with
   that form's health, walking at a target. */
void burns_robot_shed_form_3(struct object *robot)
{
	uint8_t health = 0, piece_word_high = 0;
	uint16_t piece_number = 0, piece_word = 0, u = 0;
	struct object *piece = NULL;
	uint8_t animation_flags = 0, form_extra = 0, form_base = 0, form_extra_2 = 0;

	animation_flags = robot->animation_flags;
	if ((animation_flags & 2u) == 0u)
		return;
	ram.boss_arrived++;
	piece_number = 0x300u;
	burns_robot_throw_piece(robot, &piece, &piece_number);
	piece->x_speed = 0x100;
	piece_number = 0x8300u;
	burns_robot_throw_piece(robot, &piece, &piece_number);
	piece->x_speed = -0x100;
	piece_word = 0x400u;
	burns_robot_throw_piece(robot, &piece, &piece_word);
	piece_word_high = (uint8_t)(piece_word >> 8);
	piece->x = (uint32_t)piece_word_high << 8;
	piece->x_speed = 0x100;
	piece_number = 0x8400u;
	burns_robot_throw_piece(robot, &piece, &piece_number);
	piece->x_speed = -0x100;
	form_extra = robot->burns_robot.form_extra;
	robot->burns_robot.form_extra = form_extra + 1u;
	form_base = robot->burns_robot.form_base;
	form_extra_2 = robot->burns_robot.form_extra;
	health = burns_robot_healths[(int8_t)((uint8_t)(form_base + form_extra_2))];
	robot->vitality = health;
	robot->burns_robot.health_mark = health;
	burns_robot_reset_timers(robot);
	u = burns_robot_start_walking(robot);
	burns_robot_choose_target(robot, u);
}

/* Throws off piece A of object_1d_parts (in the 5280 list), up at 0500. */
void burns_robot_throw_piece(struct object *robot, struct object **p_piece, uint16_t *p_piece_number)
{
	uint16_t piece_number = (uint16_t)*p_piece_number;
	uint32_t carry = 0;
	uint8_t list = 0;
	uint16_t part_code = 0;
	struct object *piece = NULL;
	uint8_t saved_piece_number = 0;

	saved_piece_number = piece_number >> 8;
	list = 1u;
	vector_find_free_slot(list, &piece, &carry);
	part_code = 1u | ((uint32_t)saved_piece_number << 8);
	burns_robot_place_part(robot, piece, part_code);
	piece->flags = 0x88u;
	piece->z_speed = 0x500;
	piece_number = 0x500u;
	*p_piece = piece;
	*p_piece_number = piece_number;
}

/* Form 2 broken: slows, sheds its pieces and goes on as form 3. */
void burns_robot_form_2_broken(struct object *robot)
{
	uint16_t steps = 0;
	uint8_t step = 0;

	for (;;)
	{
		steps = burns_robot_form_2_broken_actions_ADDRESS;
		step = robot->burns_robot.step;
		switch ((int8_t)(uint8_t)((uint32_t)step << 1))
		{
		case -4:
		case 0:
			burns_robot_start_breaking(robot);
			return;
		case 2:
			burns_robot_shed_form_2(robot);
			return;
		case 4:
		case 18:
			burns_robot_broken_shake(robot);
			return;
		case 6:
		case 20:
			burns_robot_broken_cry(robot);
			return;
		case 8:
			burns_robot_shed_form_1(robot);
			return;
		case 10:
		case 24:
			burns_robot_fall_down(robot);
			return;
		case 12:
		case 26:
			burns_robot_lie_broken(robot);
			return;
		case 14:
		case 28:
			burns_robot_rise_as_next_form(robot);
			return;
		case 16:
		case 30:
			burns_robot_start_form(robot);
			return;
		case 22:
			burns_robot_shed_form_0(robot);
			return;
		case 32:
			burns_robot_hurt_flash(robot, steps);
			return;
		case 34:
			burns_robot_hurt_end(robot);
			return;
		case 36:
			burns_robot_place(robot);
			return;
		case 38:
			burns_robot_wait_for_story(robot);
			return;
		case 40:
			burns_robot_appear(robot);
			return;
		case 42:
			burns_robot_step_up(robot);
			return;
		case 44:
			burns_robot_speak(robot);
			return;
		case 46:
			burns_robot_toss_part(robot);
			return;
		case 48:
			burns_robot_start_fight(robot);
			return;
		case 50:
			burns_robot_ready(robot);
			return;
		case 52:
		case 58:
			burns_robot_stop_and_wind_up(robot);
			return;
		case 54:
		case 74:
			burns_robot_swing_hit(robot);
			return;
		case 56:
		case 76:
			burns_robot_walk_on(robot);
			return;
		case 60:
			burns_robot_fire_shot(robot);
			return;
		case 62:
			burns_robot_volley_next(robot);
			return;
		case 64:
			break;
		case -54:
			burns_robot_final_defeat(robot);
			return;
		case -52:
			burns_robot_form_3_broken(robot);
			return;
		case -50:
			continue;
		case -48:
			burns_robot_form_1_broken(robot);
			return;
		case -46:
			burns_robot_form_0_broken(robot);
			return;
		case -44:
			burns_robot_hurt(robot);
			return;
		case -42:
			burns_robot_entrance(robot);
			return;
		case -40:
			burns_robot_walk_form_0(robot);
			return;
		case -38:
			burns_robot_walk_form_1(robot);
			return;
		case -36:
		case -34:
		case -32:
			burns_robot_walk_late_forms(robot);
			return;
		case -30:
		case -28:
		case -26:
			burns_robot_swing(robot);
			return;
		case -24:
			burns_robot_volley(robot);
			return;
		case -22:
			burns_robot_lunge(robot);
			return;
		case -20:
			burns_robot_part_attack(robot);
			return;
		case -18:
			burns_robot_lob_bombs(robot);
			return;
		case -16:
			burns_robot_gloat(robot);
			return;
		case -14:
			burns_robot_drop_maggie(robot);
			return;
		case -12:
			burns_robot_walk_to_maggie(robot);
			return;
		case -10:
			burns_robot_stop_at_maggie(robot);
			return;
		case -8:
			burns_robot_let_burns_out(robot);
			return;
		case -6:
			burns_robot_leave(robot);
			return;
		case -2:
			burns_robot_shed_form_3(robot);
			return;
		}
		break;
	}
	burns_robot_volley_end(robot);
}

/* Starts breaking: its breaking look for its form, sound 6E, slowed to a quarter. */
void burns_robot_start_breaking(struct object *robot)
{
	uint16_t command = 0, look = 0;
	uint8_t form_base = 0, form_extra = 0, step = 0;

	form_base = robot->burns_robot.form_base;
	form_extra = robot->burns_robot.form_extra;
	look = (uint32_t)(uint8_t)(0xAu + form_base + form_extra) << 8;
	burns_robot_set_look(robot, look);
	command = 0x6E00u;
	vector_queue_sound(command);
	burns_robot_slow_down(robot);
	step = robot->burns_robot.step;
	robot->burns_robot.step = step + 1u;
}

/* At its frame: pieces 2 fly off, and it goes on as the next form with that form's health, walking at a
   target. */
void burns_robot_shed_form_2(struct object *robot)
{
	uint8_t first_piece = 0, health = 0;
	uint16_t piece_number = 0, u = 0;
	struct object *piece = NULL;
	uint8_t animation_flags = 0, shed_frame = 0, form_extra = 0, form_base = 0, form_extra_2 = 0;
	uint16_t robot_x = 0, piece_x = 0;

	animation_flags = robot->animation_flags;
	shed_frame = animation_flags & 2u;
	first_piece = shed_frame;
	if (shed_frame == 0u)
		return;
	piece_number = (uint32_t)first_piece << 8;
	piece = burns_robot_throw_piece_2(robot, piece_number);
	robot_x = robot->x;
	piece_x = robot_x + 0x20u;
	piece->x = piece_x;
	piece->x_speed = 0x80;
	piece_number = 0x8280u;
	piece = burns_robot_throw_piece_2(robot, piece_number);
	piece->x_speed = -0x100;
	piece_number = 0x200u;
	piece = burns_robot_throw_piece_2(robot, piece_number);
	piece->x_speed = 0x100;
	form_extra = robot->burns_robot.form_extra;
	robot->burns_robot.form_extra = form_extra + 1u;
	form_base = robot->burns_robot.form_base;
	form_extra_2 = robot->burns_robot.form_extra;
	health = burns_robot_healths[(int8_t)((uint8_t)(form_base + form_extra_2))];
	robot->vitality = health;
	robot->burns_robot.health_mark = health;
	burns_robot_reset_timers(robot);
	u = burns_robot_start_walking(robot);
	burns_robot_choose_target(robot, u);
}

/* Throws off piece A, up at 0500 (as burns_robot_throw_piece). */
struct object *burns_robot_throw_piece_2(struct object *robot, uint16_t piece_number)
{
	uint32_t carry = 0;
	uint8_t list = 0;
	uint16_t part_code = 0;
	struct object *piece = NULL;
	uint8_t saved_piece_number = 0;

	saved_piece_number = piece_number >> 8;
	list = 1u;
	vector_find_free_slot(list, &piece, &carry);
	part_code = 1u | ((uint32_t)saved_piece_number << 8);
	burns_robot_place_part(robot, piece, part_code);
	piece->flags = 0x88u;
	piece->z_speed = 0x500;
	return piece;
}

/* Form 1 broken: shakes, sheds its pieces, falls, lies, and gets up as form 2. */
void burns_robot_form_1_broken(struct object *robot)
{
	uint16_t steps = 0;
	uint8_t step = 0;

	for (;;)
	{
		steps = burns_robot_form_1_broken_actions_ADDRESS;
		step = robot->burns_robot.step;
		switch ((int8_t)(uint8_t)((uint32_t)step << 1))
		{
		case 0:
		case 14:
			burns_robot_broken_shake(robot);
			return;
		case 2:
		case 16:
			burns_robot_broken_cry(robot);
			return;
		case 4:
			burns_robot_shed_form_1(robot);
			return;
		case 6:
		case 20:
			burns_robot_fall_down(robot);
			return;
		case 8:
		case 22:
			burns_robot_lie_broken(robot);
			return;
		case 10:
		case 24:
			burns_robot_rise_as_next_form(robot);
			return;
		case 12:
		case 26:
			burns_robot_start_form(robot);
			return;
		case 18:
			burns_robot_shed_form_0(robot);
			return;
		case 28:
			burns_robot_hurt_flash(robot, steps);
			return;
		case 30:
			burns_robot_hurt_end(robot);
			return;
		case 32:
			burns_robot_place(robot);
			return;
		case 34:
			burns_robot_wait_for_story(robot);
			return;
		case 36:
			burns_robot_appear(robot);
			return;
		case 38:
			burns_robot_step_up(robot);
			return;
		case 40:
			burns_robot_speak(robot);
			return;
		case 42:
			burns_robot_toss_part(robot);
			return;
		case 44:
			burns_robot_start_fight(robot);
			return;
		case 46:
			burns_robot_ready(robot);
			return;
		case 48:
		case 54:
			burns_robot_stop_and_wind_up(robot);
			return;
		case 50:
		case 70:
			burns_robot_swing_hit(robot);
			return;
		case 52:
		case 72:
			burns_robot_walk_on(robot);
			return;
		case 56:
			burns_robot_fire_shot(robot);
			return;
		case 58:
			burns_robot_volley_next(robot);
			return;
		case 60:
			break;
		case -58:
			burns_robot_final_defeat(robot);
			return;
		case -56:
			burns_robot_form_3_broken(robot);
			return;
		case -54:
			burns_robot_form_2_broken(robot);
			return;
		case -52:
			continue;
		case -50:
			burns_robot_form_0_broken(robot);
			return;
		case -48:
			burns_robot_hurt(robot);
			return;
		case -46:
			burns_robot_entrance(robot);
			return;
		case -44:
			burns_robot_walk_form_0(robot);
			return;
		case -42:
			burns_robot_walk_form_1(robot);
			return;
		case -40:
		case -38:
		case -36:
			burns_robot_walk_late_forms(robot);
			return;
		case -34:
		case -32:
		case -30:
			burns_robot_swing(robot);
			return;
		case -28:
			burns_robot_volley(robot);
			return;
		case -26:
			burns_robot_lunge(robot);
			return;
		case -24:
			burns_robot_part_attack(robot);
			return;
		case -22:
			burns_robot_lob_bombs(robot);
			return;
		case -20:
			burns_robot_gloat(robot);
			return;
		case -18:
			burns_robot_drop_maggie(robot);
			return;
		case -16:
			burns_robot_walk_to_maggie(robot);
			return;
		case -14:
			burns_robot_stop_at_maggie(robot);
			return;
		case -12:
			burns_robot_let_burns_out(robot);
			return;
		case -10:
			burns_robot_leave(robot);
			return;
		case -8:
		case -4:
			burns_robot_start_breaking(robot);
			return;
		case -6:
			burns_robot_shed_form_3(robot);
			return;
		case -2:
			burns_robot_shed_form_2(robot);
			return;
		}
		break;
	}
	burns_robot_volley_end(robot);
}

/* At its frame: stops, rises 32, throws off pieces 1 both ways, and takes its falling look. */
void burns_robot_shed_form_1(struct object *robot)
{
	uint8_t raised_z_low = 0;
	uint16_t look = 0, piece_number = 0;
	struct object *piece = NULL;
	uint8_t animation_flags = 0, step = 0;
	uint16_t x_speed = 0, z = 0, raised_z = 0;

	animation_flags = robot->animation_flags;
	if ((animation_flags & 2u) == 0u)
	{
		robot->x_speed = 0x300;
		if ((ram.frame_count & 1u) != 0u)
		{
			x_speed = robot->x_speed;
			robot->x_speed = 0u - x_speed;
		}
		return;
	}
	robot->x_speed = 0;
	z = robot->z;
	raised_z = z + 0x20u;
	raised_z_low = (uint8_t)raised_z;
	robot->z = ((uint32_t)(raised_z >> 8) << 8) | (raised_z_low & 0xFFu);
	piece_number = (raised_z_low & 0xFFu) | 0x8100u;
	piece = burns_robot_throw_piece_3(robot, piece_number);
	piece->x_speed = 0x100;
	piece->y_speed = -0x40;
	piece->z_speed = 0x500;
	piece_number = 0x100u;
	piece = burns_robot_throw_piece_3(robot, piece_number);
	piece->x_speed = -0x100;
	piece->y_speed = -0x20;
	piece->z_speed = 0x300;
	look = 0x1400u;
	burns_robot_set_look(robot, look);
	step = robot->burns_robot.step;
	robot->burns_robot.step = step + 1u;
}

/* Puts in piece A, shown. */
struct object *burns_robot_throw_piece_3(struct object *robot, uint16_t piece_number)
{
	uint32_t carry = 0;
	uint8_t list = 0;
	uint16_t part_code = 0;
	struct object *piece = NULL;
	uint8_t saved_piece_number = 0;

	saved_piece_number = piece_number >> 8;
	list = 1u;
	vector_find_free_slot(list, &piece, &carry);
	part_code = 1u | ((uint32_t)saved_piece_number << 8);
	burns_robot_place_part(robot, piece, part_code);
	piece->flags = 0x80u;
	return piece;
}

/* Form 0 broken: shakes, sheds its pieces, falls, lies, and gets up as form 1. */
void burns_robot_form_0_broken(struct object *robot)
{
	uint16_t steps = 0;
	uint8_t step = 0;

	for (;;)
	{
		steps = burns_robot_form_0_broken_actions_ADDRESS;
		step = robot->burns_robot.step;
		switch ((int8_t)(uint8_t)((uint32_t)step << 1))
		{
		case -14:
		case 0:
			burns_robot_broken_shake(robot);
			return;
		case -12:
		case 2:
			burns_robot_broken_cry(robot);
			return;
		case 4:
			burns_robot_shed_form_0(robot);
			return;
		case -8:
		case 6:
			burns_robot_fall_down(robot);
			return;
		case -6:
		case 8:
			burns_robot_lie_broken(robot);
			return;
		case -4:
		case 10:
			burns_robot_rise_as_next_form(robot);
			return;
		case -2:
		case 12:
			burns_robot_start_form(robot);
			return;
		case 14:
			burns_robot_hurt_flash(robot, steps);
			return;
		case 16:
			burns_robot_hurt_end(robot);
			return;
		case 18:
			burns_robot_place(robot);
			return;
		case 20:
			burns_robot_wait_for_story(robot);
			return;
		case 22:
			burns_robot_appear(robot);
			return;
		case 24:
			burns_robot_step_up(robot);
			return;
		case 26:
			burns_robot_speak(robot);
			return;
		case 28:
			burns_robot_toss_part(robot);
			return;
		case 30:
			burns_robot_start_fight(robot);
			return;
		case 32:
			burns_robot_ready(robot);
			return;
		case 34:
		case 40:
			burns_robot_stop_and_wind_up(robot);
			return;
		case 36:
		case 56:
			burns_robot_swing_hit(robot);
			return;
		case 38:
		case 58:
			burns_robot_walk_on(robot);
			return;
		case 42:
			burns_robot_fire_shot(robot);
			return;
		case 44:
			burns_robot_volley_next(robot);
			return;
		case 46:
			break;
		case -72:
			burns_robot_final_defeat(robot);
			return;
		case -70:
			burns_robot_form_3_broken(robot);
			return;
		case -68:
			burns_robot_form_2_broken(robot);
			return;
		case -66:
			burns_robot_form_1_broken(robot);
			return;
		case -64:
			continue;
		case -62:
			burns_robot_hurt(robot);
			return;
		case -60:
			burns_robot_entrance(robot);
			return;
		case -58:
			burns_robot_walk_form_0(robot);
			return;
		case -56:
			burns_robot_walk_form_1(robot);
			return;
		case -54:
		case -52:
		case -50:
			burns_robot_walk_late_forms(robot);
			return;
		case -48:
		case -46:
		case -44:
			burns_robot_swing(robot);
			return;
		case -42:
			burns_robot_volley(robot);
			return;
		case -40:
			burns_robot_lunge(robot);
			return;
		case -38:
			burns_robot_part_attack(robot);
			return;
		case -36:
			burns_robot_lob_bombs(robot);
			return;
		case -34:
			burns_robot_gloat(robot);
			return;
		case -32:
			burns_robot_drop_maggie(robot);
			return;
		case -30:
			burns_robot_walk_to_maggie(robot);
			return;
		case -28:
			burns_robot_stop_at_maggie(robot);
			return;
		case -26:
			burns_robot_let_burns_out(robot);
			return;
		case -24:
			burns_robot_leave(robot);
			return;
		case -22:
		case -18:
			burns_robot_start_breaking(robot);
			return;
		case -20:
			burns_robot_shed_form_3(robot);
			return;
		case -16:
			burns_robot_shed_form_2(robot);
			return;
		case -10:
			burns_robot_shed_form_1(robot);
			return;
		}
		break;
	}
	burns_robot_volley_end(robot);
}

/* Shakes in its form's look for 64 frames. */
void burns_robot_broken_shake(struct object *robot)
{
	uint16_t look = 0;
	uint8_t form_base = 0, form_extra = 0, step = 0;
	uint16_t x_speed = 0;

	form_base = robot->burns_robot.form_base;
	form_extra = robot->burns_robot.form_extra;
	look = (uint32_t)(uint8_t)(form_base + form_extra) << 8;
	burns_robot_set_look(robot, look);
	robot->burns_robot.wait_frames = 0x40u;
	step = robot->burns_robot.step;
	robot->burns_robot.step = step + 1u;
	robot->x_speed = 0x300;
	if ((ram.frame_count & 1u) != 0u)
	{
		x_speed = robot->x_speed;
		robot->x_speed = 0u - x_speed;
	}
}

/* After the shaking: the next music (but in form 1), sound 6E, its breaking look. */
void burns_robot_broken_cry(struct object *robot)
{
	uint16_t command = 0, look = 0;
	uint8_t wait_frames = 0, form_base = 0, form_base_2 = 0, form_extra = 0, step = 0;
	uint16_t x_speed = 0;

	wait_frames = robot->burns_robot.wait_frames;
	robot->burns_robot.wait_frames = wait_frames - 1u;
	if (wait_frames != 1u)
	{
		robot->x_speed = 0x300;
		if ((ram.frame_count & 1u) != 0u)
		{
			x_speed = robot->x_speed;
			robot->x_speed = 0u - x_speed;
		}
		return;
	}
	form_base = robot->burns_robot.form_base;
	if (form_base != 1u)
		ram.boss_arrived++;
	command = 0x6E00u;
	vector_queue_sound(command);
	form_base_2 = robot->burns_robot.form_base;
	form_extra = robot->burns_robot.form_extra;
	look = (uint32_t)(uint8_t)(0xAu + form_base_2 + form_extra) << 8;
	burns_robot_set_look(robot, look);
	step = robot->burns_robot.step;
	robot->burns_robot.step = step + 1u;
}

/* At its frame: stops, rises 32, throws off pieces 0 both ways, and takes its falling look. */
void burns_robot_shed_form_0(struct object *robot)
{
	uint16_t first_piece_word = 0, look = 0, piece_number = 0;
	struct object *piece = NULL;
	uint8_t animation_flags = 0, step = 0;
	uint16_t x_speed = 0, z = 0, raised_z = 0;

	animation_flags = robot->animation_flags;
	if ((animation_flags & 2u) == 0u)
	{
		robot->x_speed = 0x300;
		if ((ram.frame_count & 1u) != 0u)
		{
			x_speed = robot->x_speed;
			robot->x_speed = 0u - x_speed;
		}
		return;
	}
	robot->x_speed = 0;
	z = robot->z;
	raised_z = z + 0x20u;
	first_piece_word = raised_z;
	robot->z = ((uint32_t)(raised_z >> 8) << 8) | (first_piece_word & 0xFFu);
	first_piece_word &= 0xFFu;
	piece = burns_robot_throw_piece_4(robot, first_piece_word);
	piece->x_speed = 0x100;
	piece_number = 0x8000u;
	piece = burns_robot_throw_piece_4(robot, piece_number);
	piece->x_speed = -0x100;
	look = 0x1400u;
	burns_robot_set_look(robot, look);
	step = robot->burns_robot.step;
	robot->burns_robot.step = step + 1u;
}

/* Falls to the floor, then lies 128 frames. */
void burns_robot_fall_down(struct object *robot)
{
	uint32_t landed = 0;
	uint16_t ignored16 = 0;
	uint8_t step = 0;

	vector_apply_gravity(robot, &ignored16, &landed);
	if (landed)
	{
		robot->burns_robot.wait_frames = 0x80u;
		step = robot->burns_robot.step;
		robot->burns_robot.step = step + 1u;
	}
}

/* Lying broken: the next music (but in form 1), then its lying look. */
void burns_robot_lie_broken(struct object *robot)
{
	uint16_t look = 0;
	uint8_t wait_frames = 0, form_base = 0, form_base_2 = 0, form_extra = 0, step = 0;

	wait_frames = robot->burns_robot.wait_frames;
	robot->burns_robot.wait_frames = wait_frames - 1u;
	if (wait_frames != 1u)
		return;
	form_base = robot->burns_robot.form_base;
	if (form_base != 1u)
		ram.boss_arrived++;
	form_base_2 = robot->burns_robot.form_base;
	form_extra = robot->burns_robot.form_extra;
	look = (uint32_t)(uint8_t)(0x15u + form_base_2 + form_extra) << 8;
	burns_robot_set_look(robot, look);
	step = robot->burns_robot.step;
	robot->burns_robot.step = step + 1u;
}

/* When its animation ends, rises as its next form (field 30 one more), with Mr. Burns' voice (3F35). */
void burns_robot_rise_as_next_form(struct object *robot)
{
	uint16_t command = 0, look = 0;
	uint8_t animation_flags = 0, form_base = 0, form_base_2 = 0, step = 0;

	animation_flags = robot->animation_flags;
	if ((animation_flags & 1u) == 0u)
		return;
	form_base = robot->burns_robot.form_base;
	robot->burns_robot.form_base = form_base + 1u;
	form_base_2 = robot->burns_robot.form_base;
	look = (uint32_t)form_base_2 << 8;
	burns_robot_set_look(robot, look);
	command = 0x3F35u;
	vector_queue_sound(command);
	robot->burns_robot.wait_frames = 0x40u;
	step = robot->burns_robot.step;
	robot->burns_robot.step = step + 1u;
}

/* After 64 frames: its new form's health, its timers back to 0, walking at a target. */
void burns_robot_start_form(struct object *robot)
{
	uint8_t health = 0;
	uint16_t u = 0;
	uint8_t wait_frames = 0, form_base = 0, form_extra = 0;

	wait_frames = robot->burns_robot.wait_frames;
	robot->burns_robot.wait_frames = wait_frames - 1u;
	if (wait_frames != 1u)
		return;
	form_base = robot->burns_robot.form_base;
	form_extra = robot->burns_robot.form_extra;
	health = burns_robot_healths[(int8_t)((uint8_t)(form_base + form_extra))];
	robot->vitality = health;
	robot->burns_robot.health_mark = health;
	burns_robot_reset_timers(robot);
	u = burns_robot_start_walking(robot);
	burns_robot_choose_target(robot, u);
}

/* Throws off piece A, up at 0500 (as burns_robot_throw_piece). */
struct object *burns_robot_throw_piece_4(struct object *robot, uint16_t piece_number)
{
	uint32_t carry = 0;
	uint8_t list = 0;
	uint16_t part_code = 0;
	struct object *piece = NULL;
	uint8_t saved_piece_number = 0;

	saved_piece_number = piece_number >> 8;
	list = 1u;
	vector_find_free_slot(list, &piece, &carry);
	part_code = 1u | ((uint32_t)saved_piece_number << 8);
	burns_robot_place_part(robot, piece, part_code);
	piece->flags = 0x88u;
	piece->z_speed = 0x500;
	return piece;
}

/* Hurt by a blow: flashes and reels for 16 frames. */
void burns_robot_hurt(struct object *robot)
{
	uint16_t steps = 0;
	uint8_t step = 0;

	for (;;)
	{
		steps = burns_robot_hurt_actions_ADDRESS;
		step = robot->burns_robot.step;
		switch ((int8_t)(uint8_t)((uint32_t)step << 1))
		{
		case 0:
			burns_robot_hurt_flash(robot, steps);
			return;
		case 2:
			burns_robot_hurt_end(robot);
			return;
		case 4:
			burns_robot_place(robot);
			return;
		case 6:
			burns_robot_wait_for_story(robot);
			return;
		case 8:
			burns_robot_appear(robot);
			return;
		case 10:
			burns_robot_step_up(robot);
			return;
		case 12:
			burns_robot_speak(robot);
			return;
		case 14:
			burns_robot_toss_part(robot);
			return;
		case 16:
			burns_robot_start_fight(robot);
			return;
		case 18:
			burns_robot_ready(robot);
			return;
		case 20:
		case 26:
			burns_robot_stop_and_wind_up(robot);
			return;
		case 22:
		case 42:
			burns_robot_swing_hit(robot);
			return;
		case 24:
		case 44:
			burns_robot_walk_on(robot);
			return;
		case 28:
			burns_robot_fire_shot(robot);
			return;
		case 30:
			burns_robot_volley_next(robot);
			return;
		case 32:
			break;
		case -86:
			burns_robot_final_defeat(robot);
			return;
		case -84:
			burns_robot_form_3_broken(robot);
			return;
		case -82:
			burns_robot_form_2_broken(robot);
			return;
		case -80:
			burns_robot_form_1_broken(robot);
			return;
		case -78:
			burns_robot_form_0_broken(robot);
			return;
		case -76:
			continue;
		case -74:
			burns_robot_entrance(robot);
			return;
		case -72:
			burns_robot_walk_form_0(robot);
			return;
		case -70:
			burns_robot_walk_form_1(robot);
			return;
		case -68:
		case -66:
		case -64:
			burns_robot_walk_late_forms(robot);
			return;
		case -62:
		case -60:
		case -58:
			burns_robot_swing(robot);
			return;
		case -56:
			burns_robot_volley(robot);
			return;
		case -54:
			burns_robot_lunge(robot);
			return;
		case -52:
			burns_robot_part_attack(robot);
			return;
		case -50:
			burns_robot_lob_bombs(robot);
			return;
		case -48:
			burns_robot_gloat(robot);
			return;
		case -46:
			burns_robot_drop_maggie(robot);
			return;
		case -44:
			burns_robot_walk_to_maggie(robot);
			return;
		case -42:
			burns_robot_stop_at_maggie(robot);
			return;
		case -40:
			burns_robot_let_burns_out(robot);
			return;
		case -38:
			burns_robot_leave(robot);
			return;
		case -36:
		case -32:
			burns_robot_start_breaking(robot);
			return;
		case -34:
			burns_robot_shed_form_3(robot);
			return;
		case -30:
			burns_robot_shed_form_2(robot);
			return;
		case -28:
		case -14:
			burns_robot_broken_shake(robot);
			return;
		case -26:
		case -12:
			burns_robot_broken_cry(robot);
			return;
		case -24:
			burns_robot_shed_form_1(robot);
			return;
		case -22:
		case -8:
			burns_robot_fall_down(robot);
			return;
		case -20:
		case -6:
			burns_robot_lie_broken(robot);
			return;
		case -18:
		case -4:
			burns_robot_rise_as_next_form(robot);
			return;
		case -16:
		case -2:
			burns_robot_start_form(robot);
			return;
		case -10:
			burns_robot_shed_form_0(robot);
			return;
		}
		break;
	}
	burns_robot_volley_end(robot);
}

/* Flashes its palette and takes its hurt look for 16 frames. */
void burns_robot_hurt_flash(struct object *robot, uint16_t palette_job)
{
	uint16_t look = 0, request = 0;
	uint8_t form_base = 0, form_extra = 0, step = 0;

	ram.palette_request_kind = 2u;
	request = 0x3Fu;
	vector_palette_request(palette_job, request);
	form_base = robot->burns_robot.form_base;
	form_extra = robot->burns_robot.form_extra;
	look = 0x3Fu | ((uint32_t)(uint8_t)(0x17u + form_base + form_extra) << 8);
	burns_robot_set_look(robot, look);
	robot->burns_robot.wait_frames = 0x10u;
	step = robot->burns_robot.step;
	robot->burns_robot.step = step + 1u;
}

/* When the 16 frames are up, walks at a target again. */
void burns_robot_hurt_end(struct object *robot)
{
	uint16_t u = 0;
	uint8_t wait_frames = 0;

	wait_frames = robot->burns_robot.wait_frames;
	robot->burns_robot.wait_frames = wait_frames - 1u;
	if (wait_frames != 1u)
		return;
	u = burns_robot_start_walking(robot);
	burns_robot_choose_target(robot, u);
}

/* Its entrance, step by step until it can be fought. */
void burns_robot_entrance(struct object *robot)
{
	uint16_t steps = 0;
	uint8_t step = 0;

	for (;;)
	{
		steps = burns_robot_entrance_actions_ADDRESS;
		step = robot->burns_robot.step;
		switch ((int8_t)(uint8_t)((uint32_t)step << 1))
		{
		case 0:
			burns_robot_place(robot);
			return;
		case 2:
			burns_robot_wait_for_story(robot);
			return;
		case 4:
			burns_robot_appear(robot);
			return;
		case 6:
			burns_robot_step_up(robot);
			return;
		case 8:
			burns_robot_speak(robot);
			return;
		case 10:
			burns_robot_toss_part(robot);
			return;
		case 12:
			burns_robot_start_fight(robot);
			return;
		case 14:
			burns_robot_ready(robot);
			return;
		case 16:
		case 22:
			burns_robot_stop_and_wind_up(robot);
			return;
		case 18:
		case 38:
			burns_robot_swing_hit(robot);
			return;
		case 20:
		case 40:
			burns_robot_walk_on(robot);
			return;
		case 24:
			burns_robot_fire_shot(robot);
			return;
		case 26:
			burns_robot_volley_next(robot);
			return;
		case 28:
			break;
		case -90:
			burns_robot_final_defeat(robot);
			return;
		case -88:
			burns_robot_form_3_broken(robot);
			return;
		case -86:
			burns_robot_form_2_broken(robot);
			return;
		case -84:
			burns_robot_form_1_broken(robot);
			return;
		case -82:
			burns_robot_form_0_broken(robot);
			return;
		case -80:
			burns_robot_hurt(robot);
			return;
		case -78:
			continue;
		case -76:
			burns_robot_walk_form_0(robot);
			return;
		case -74:
			burns_robot_walk_form_1(robot);
			return;
		case -72:
		case -70:
		case -68:
			burns_robot_walk_late_forms(robot);
			return;
		case -66:
		case -64:
		case -62:
			burns_robot_swing(robot);
			return;
		case -60:
			burns_robot_volley(robot);
			return;
		case -58:
			burns_robot_lunge(robot);
			return;
		case -56:
			burns_robot_part_attack(robot);
			return;
		case -54:
			burns_robot_lob_bombs(robot);
			return;
		case -52:
			burns_robot_gloat(robot);
			return;
		case -50:
			burns_robot_drop_maggie(robot);
			return;
		case -48:
			burns_robot_walk_to_maggie(robot);
			return;
		case -46:
			burns_robot_stop_at_maggie(robot);
			return;
		case -44:
			burns_robot_let_burns_out(robot);
			return;
		case -42:
			burns_robot_leave(robot);
			return;
		case -40:
		case -36:
			burns_robot_start_breaking(robot);
			return;
		case -38:
			burns_robot_shed_form_3(robot);
			return;
		case -34:
			burns_robot_shed_form_2(robot);
			return;
		case -32:
		case -18:
			burns_robot_broken_shake(robot);
			return;
		case -30:
		case -16:
			burns_robot_broken_cry(robot);
			return;
		case -28:
			burns_robot_shed_form_1(robot);
			return;
		case -26:
		case -12:
			burns_robot_fall_down(robot);
			return;
		case -24:
		case -10:
			burns_robot_lie_broken(robot);
			return;
		case -22:
		case -8:
			burns_robot_rise_as_next_form(robot);
			return;
		case -20:
		case -6:
			burns_robot_start_form(robot);
			return;
		case -14:
			burns_robot_shed_form_0(robot);
			return;
		case -4:
			burns_robot_hurt_flash(robot, steps);
			return;
		case -2:
			burns_robot_hurt_end(robot);
			return;
		}
		break;
	}
	burns_robot_volley_end(robot);
}

/* Puts the robot at the stage's x 420 with health A0, and keeps it in 1854. */
void burns_robot_place(struct object *robot)
{
	uint8_t step = 0;
	uint16_t robot_x = 0, robot_y = 0;

	io_write16(stage_kept_object_2, ADDRESS(robot));
	robot->shadow_player = 1u;
	robot_x = 0x420u - ram.camera_x;
	robot->x = robot_x;
	robot_y = 0xE8u + ram.camera_y;
	robot->y = robot_y;
	robot->vitality = 0xA0u;
	robot->burns_robot.health_mark = 0xA0u;
	step = robot->burns_robot.step;
	robot->burns_robot.step = step + 1u;
}

/* Waits until the story after stage 8's first boss is over (direct page 81). */
void burns_robot_wait_for_story(struct object *robot)
{
	uint8_t step = 0;

	if (ram.stage_cue != 0u)
	{
		robot->burns_robot.wait_frames = 0x20u;
		step = robot->burns_robot.step;
		robot->burns_robot.step = step + 1u;
	}
}

/* After 32 frames shows itself (look 32), harmless. */
void burns_robot_appear(struct object *robot)
{
	uint16_t look_word = 0;
	uint8_t wait_frames = 0, step = 0;

	wait_frames = robot->burns_robot.wait_frames;
	robot->burns_robot.wait_frames = wait_frames - 1u;
	if (wait_frames != 1u)
		return;
	robot->flags = 0x80u;
	look_word = 0x3200u;
	look_word = burns_robot_set_look(robot, look_word);
	look_word &= 0xFFu;
	burns_robot_set_box(robot, look_word);
	step = robot->burns_robot.step;
	robot->burns_robot.step = step + 1u;
}

/* Steps 16 up the screen and waits 64 frames. */
void burns_robot_step_up(struct object *robot)
{
	uint8_t animation_flags = 0, step = 0;
	uint16_t robot_y = 0, raised_y = 0;

	animation_flags = robot->animation_flags;
	if ((animation_flags & 1u) == 0u)
	{
		robot_y = robot->y;
		raised_y = robot_y - 0x10u;
		robot->y = raised_y;
		robot->burns_robot.wait_frames = 0x40u;
		step = robot->burns_robot.step;
		robot->burns_robot.step = step + 1u;
	}
}

/* Mr. Burns speaks: a speech balloon (4D40 type 29, kind B0 animation 83) on the robot and his voice
   (3F36). */
void burns_robot_speak(struct object *robot)
{
	uint32_t slot_found = 0;
	uint8_t list = 0;
	uint16_t command = 0, look = 0;
	struct object *balloon = NULL;
	uint8_t wait_frames = 0, step = 0;

	wait_frames = robot->burns_robot.wait_frames;
	robot->burns_robot.wait_frames = wait_frames - 1u;
	if (wait_frames != 1u)
		return;
	list = 2u;
	vector_find_free_slot(list, &balloon, &slot_found);
	if (slot_found)
	{
		balloon->type = 0x29;
		balloon->kind = 0xB0u;
		balloon->animation = 0x83u;
		balloon->action = 0x80u;
		balloon->action_step = (uint8_t)(ADDRESS(robot) >> 8u);
		balloon->behaviour = (balloon->behaviour & 0xFFu) | ((ADDRESS(robot) & 0xFFu) << 8u);
	}
	command = 0x3F36u;
	vector_queue_sound(command);
	look = 0x3336u;
	burns_robot_set_look(robot, look);
	step = robot->burns_robot.step;
	robot->burns_robot.step = step + 1u;
}

/* At its frame tosses away a part (object_1d_parts 8, 5280 type E4) at full size, with sound 0301. */
void burns_robot_toss_part(struct object *robot)
{
	uint32_t slot_found = 0;
	uint8_t list = 0;
	uint16_t command = 0, part_code = 0;
	struct object *part = NULL;
	uint8_t animation_flags = 0, step = 0;

	animation_flags = robot->animation_flags;
	if ((animation_flags & 2u) == 0u)
		return;
	list = 1u;
	vector_find_free_slot(list, &part, &slot_found);
	if (slot_found)
	{
		part_code = 0x801u;
		burns_robot_place_part(robot, part, part_code);
		part->flags = 0x80u;
		part->zoom_x = 0x40u;
		part->zoom_y = 0x40u;
		robot->burns_robot.wait_frames = 0x40u;
		command = 0x301u;
		vector_queue_sound(command);
	}
	step = robot->burns_robot.step;
	robot->burns_robot.step = step + 1u;
}

/* After 64 frames: sound 14, the scene's next music, its fighting look, and the step moves on. */
void burns_robot_start_fight(struct object *robot)
{
	uint8_t look_kind = 0;
	uint16_t command = 0, look_word = 0;
	uint8_t wait_frames = 0, step = 0;
	uint32_t step_subphase_halfword = 0;

	wait_frames = robot->burns_robot.wait_frames;
	robot->burns_robot.wait_frames = wait_frames - 1u;
	if (wait_frames != 1u)
		return;
	command = 0x1400u;
	vector_queue_sound(command);
	ram.boss_arrived = 1u;
	look_word = 0x3400u;
	look_word = burns_robot_set_look(robot, look_word);
	look_kind = (uint8_t)(look_word >> 8);
	step = robot->burns_robot.step;
	robot->burns_robot.step = step + 1u;
	ram.step_phase++;
	step_subphase_halfword = ((uint32_t)look_kind << 8) | (look_word & 0xFFu);
	ram.step_subphase = (uint8_t)(step_subphase_halfword >> 8u);
	ram.step_countdown = (uint8_t)step_subphase_halfword;
}

/* When its animation ends it can be hit and starts walking (handler 01). */
void burns_robot_ready(struct object *robot)
{
	uint8_t animation_flags = 0;

	animation_flags = robot->animation_flags;
	if ((animation_flags & 1u) == 0u)
		return;
	burns_robot_reset_timers(robot);
	robot->flags |= 0x40u;
	robot->burns_robot.step = 0u;
	robot->state = 1u;
}

/* Form 0 walking straight at its target with heavy steps (sound 5A), attacking when it can. */
void burns_robot_walk_form_0(struct object *robot)
{
	uint32_t action_started = 0;
	uint16_t command = 0, look = 0, u = 0;
	uint8_t animation = 0, form_base = 0, aim = 0, animation_flags = 0;

	burns_robot_decide_form_0(robot, &u, &action_started);
	if (action_started)
		return;
	action_started = burns_robot_choose_target(robot, u);
	if (action_started)
		return;
	animation = robot->animation;
	if (animation != 4u)
	{
		form_base = robot->burns_robot.form_base;
		look = (uint32_t)(uint8_t)(5u + form_base) << 8;
		burns_robot_set_look(robot, look);
	}
	burns_robot_aim_at_target(robot);
	aim = robot->burns_robot.aim;
	robot->burns_robot.walk_direction = aim;
	burns_robot_walk(robot);
	animation_flags = robot->animation_flags;
	if ((animation_flags & 2u) != 0u)
	{
		command = 0x5A00u;
		vector_queue_sound(command);
	}
}

/* Form 1 walking at its target, turning a step at a time, sound 13 every 64 frames, attacking when it
   can. */
void burns_robot_walk_form_1(struct object *robot)
{
	uint32_t aim_below = 0, action_started = 0;
	uint8_t turn = 0, walk_direction = 0;
	uint16_t command = 0, look = 0;
	struct object *u = OBJECT(0u);
	uint8_t animation = 0, form_base = 0, aim = 0, walk_direction_2 = 0, walk_direction_3 = 0;

	burns_robot_decide_form_1(robot, &u, &action_started);
	if (action_started)
		return;
	action_started = burns_robot_choose_target(robot, ADDRESS(u));
	if (action_started)
		return;
	if ((ram.frame_count & 0x3Fu) == 0u)
	{
		command = 0x1300u;
		vector_queue_sound(command);
	}
	animation = robot->animation;
	if (animation != 0u)
	{
		form_base = robot->burns_robot.form_base;
		look = (uint32_t)(uint8_t)(5u + form_base) << 8;
		burns_robot_set_look(robot, look);
	}
	burns_robot_aim_at_target(robot);
	turn = 1u;
	aim = robot->burns_robot.aim;
	walk_direction = aim;
	walk_direction_2 = robot->burns_robot.walk_direction;
	aim_below = (uint8_t)(walk_direction - walk_direction_2) >> 7;
	if (walk_direction == walk_direction_2)
	{
		burns_robot_walk(robot);
		return;
	}
	if (aim_below)
		turn = 0u - turn;
	walk_direction_3 = robot->burns_robot.walk_direction;
	robot->burns_robot.walk_direction = turn + walk_direction_3;
	burns_robot_walk(robot);
}

/* Forms 2-4 walking at their target, turning 3 steps at a time, attacking when they can. */
void burns_robot_walk_late_forms(struct object *robot)
{
	uint32_t action_started = 0;
	uint16_t look = 0, u = 0;
	uint8_t animation = 0, form_base = 0, form_extra = 0;

	burns_robot_decide_late_forms(robot, &u, &action_started);
	if (action_started)
		return;
	action_started = burns_robot_choose_target(robot, u);
	if (action_started)
		return;
	animation = robot->animation;
	if (animation != 1u)
	{
		form_base = robot->burns_robot.form_base;
		form_extra = robot->burns_robot.form_extra;
		look = (uint32_t)(uint8_t)(5u + form_base + form_extra) << 8;
		burns_robot_set_look(robot, look);
	}
	burns_robot_aim_at_target(robot);
	burns_robot_steer(robot);
}

/* Turns its walking direction up to 3 steps toward its aim and walks that way. */
void burns_robot_steer(struct object *robot)
{
	uint32_t aim_below = 0;
	uint8_t turn = 0, walk_direction = 0;
	uint8_t aim = 0, walk_direction_2 = 0, walk_direction_3 = 0;

	turn = 3u;
	aim = robot->burns_robot.aim;
	walk_direction = aim;
	walk_direction_2 = robot->burns_robot.walk_direction;
	aim_below = (uint8_t)(walk_direction - walk_direction_2) >> 7;
	if (walk_direction == walk_direction_2)
	{
		burns_robot_walk(robot);
		return;
	}
	if (aim_below)
		turn = 0u - turn;
	walk_direction_3 = robot->burns_robot.walk_direction;
	robot->burns_robot.walk_direction = turn + walk_direction_3;
	burns_robot_walk(robot);
}

/* A swing (forms 0 and 1, and form 2's other attack): stops, winds up, hits at its frames, walks on. */
void burns_robot_swing(struct object *robot)
{
	uint16_t steps = 0;
	uint8_t step = 0;

	for (;;)
	{
		steps = burns_robot_swing_actions_ADDRESS;
		step = robot->burns_robot.step;
		switch ((int8_t)(uint8_t)((uint32_t)step << 1))
		{
		case 0:
		case 6:
			burns_robot_stop_and_wind_up(robot);
			return;
		case 2:
		case 22:
			burns_robot_swing_hit(robot);
			return;
		case 4:
		case 24:
			burns_robot_walk_on(robot);
			return;
		case 8:
			burns_robot_fire_shot(robot);
			return;
		case 10:
			burns_robot_volley_next(robot);
			return;
		case 12:
			break;
		case -106:
			burns_robot_final_defeat(robot);
			return;
		case -104:
			burns_robot_form_3_broken(robot);
			return;
		case -102:
			burns_robot_form_2_broken(robot);
			return;
		case -100:
			burns_robot_form_1_broken(robot);
			return;
		case -98:
			burns_robot_form_0_broken(robot);
			return;
		case -96:
			burns_robot_hurt(robot);
			return;
		case -94:
			burns_robot_entrance(robot);
			return;
		case -92:
			burns_robot_walk_form_0(robot);
			return;
		case -90:
			burns_robot_walk_form_1(robot);
			return;
		case -88:
		case -86:
		case -84:
			burns_robot_walk_late_forms(robot);
			return;
		case -82:
		case -80:
		case -78:
			continue;
		case -76:
			burns_robot_volley(robot);
			return;
		case -74:
			burns_robot_lunge(robot);
			return;
		case -72:
			burns_robot_part_attack(robot);
			return;
		case -70:
			burns_robot_lob_bombs(robot);
			return;
		case -68:
			burns_robot_gloat(robot);
			return;
		case -66:
			burns_robot_drop_maggie(robot);
			return;
		case -64:
			burns_robot_walk_to_maggie(robot);
			return;
		case -62:
			burns_robot_stop_at_maggie(robot);
			return;
		case -60:
			burns_robot_let_burns_out(robot);
			return;
		case -58:
			burns_robot_leave(robot);
			return;
		case -56:
		case -52:
			burns_robot_start_breaking(robot);
			return;
		case -54:
			burns_robot_shed_form_3(robot);
			return;
		case -50:
			burns_robot_shed_form_2(robot);
			return;
		case -48:
		case -34:
			burns_robot_broken_shake(robot);
			return;
		case -46:
		case -32:
			burns_robot_broken_cry(robot);
			return;
		case -44:
			burns_robot_shed_form_1(robot);
			return;
		case -42:
		case -28:
			burns_robot_fall_down(robot);
			return;
		case -40:
		case -26:
			burns_robot_lie_broken(robot);
			return;
		case -38:
		case -24:
			burns_robot_rise_as_next_form(robot);
			return;
		case -36:
		case -22:
			burns_robot_start_form(robot);
			return;
		case -30:
			burns_robot_shed_form_0(robot);
			return;
		case -20:
			burns_robot_hurt_flash(robot, steps);
			return;
		case -18:
			burns_robot_hurt_end(robot);
			return;
		case -16:
			burns_robot_place(robot);
			return;
		case -14:
			burns_robot_wait_for_story(robot);
			return;
		case -12:
			burns_robot_appear(robot);
			return;
		case -10:
			burns_robot_step_up(robot);
			return;
		case -8:
			burns_robot_speak(robot);
			return;
		case -6:
			burns_robot_toss_part(robot);
			return;
		case -4:
			burns_robot_start_fight(robot);
			return;
		case -2:
			burns_robot_ready(robot);
			return;
		}
		break;
	}
	burns_robot_volley_end(robot);
}

/* Stops and winds up. */
void burns_robot_stop_and_wind_up(struct object *robot)
{
	burns_robot_stop(robot);
	burns_robot_wind_up(robot);
}

/* Waits out its wait (32 frames after a quick decision), then sound 7D and its attack's look for its
   form and attack; it can not be hurt. */
void burns_robot_wind_up(struct object *robot)
{
	uint16_t command = 0, look = 0;
	uint8_t wait_frames = 0, wait_frames_2 = 0, form_base = 0, form_extra = 0, attack_choice = 0, step = 0;

	wait_frames = robot->burns_robot.wait_frames;
	if (wait_frames != 0u)
	{
		wait_frames_2 = robot->burns_robot.wait_frames;
		robot->burns_robot.wait_frames = wait_frames_2 - 1u;
		return;
	}
	command = 0x7D00u;
	vector_queue_sound(command);
	robot->flags |= 4u;
	form_base = robot->burns_robot.form_base;
	form_extra = robot->burns_robot.form_extra;
	attack_choice = robot->burns_robot.attack_choice;
	look = (uint32_t)(uint8_t)(((uint32_t)(form_base + form_extra) << 1) + 0x26u + attack_choice) << 8;
	burns_robot_set_look(robot, look);
	step = robot->burns_robot.step;
	robot->burns_robot.step = step + 1u;
}

/* Hits with its attack's box at the animation's hit frames, none between; the next step when the
   animation ends. */
void burns_robot_swing_hit(struct object *robot)
{
	uint8_t box = 0;
	uint16_t box_number = 0;
	uint8_t animation_flags = 0, step = 0, animation_flags_2 = 0, form_base = 0, form_extra = 0, attack_choice = 0;

	animation_flags = robot->animation_flags;
	if ((animation_flags & 1u) != 0u)
	{
		step = robot->burns_robot.step;
		robot->burns_robot.step = step + 1u;
		return;
	}
	box = 0u;
	animation_flags_2 = robot->animation_flags;
	if ((animation_flags_2 & 2u) != 0u)
	{
		form_base = robot->burns_robot.form_base;
		form_extra = robot->burns_robot.form_extra;
		attack_choice = robot->burns_robot.attack_choice;
		box = ((uint32_t)(form_base + form_extra) << 1) + attack_choice + 3u;
	}
	box_number = (uint32_t)box << 8;
	burns_robot_set_box(robot, box_number);
}

/* Walks at a target again. */
void burns_robot_walk_on(struct object *robot)
{
	uint16_t u = 0;

	u = burns_robot_start_walking(robot);
	burns_robot_choose_target(robot, u);
}

/* A volley of shots (form 1's second attack): winds up, fires shot after shot, walks on. */
void burns_robot_volley(struct object *robot)
{
	uint16_t steps = 0;
	uint8_t step = 0;

	for (;;)
	{
		steps = burns_robot_volley_actions_ADDRESS;
		step = robot->burns_robot.step;
		switch ((int8_t)(uint8_t)((uint32_t)step << 1))
		{
		case -6:
		case 0:
			burns_robot_stop_and_wind_up(robot);
			return;
		case 2:
			burns_robot_fire_shot(robot);
			return;
		case 4:
			burns_robot_volley_next(robot);
			return;
		case 6:
			break;
		case -4:
		case 16:
			burns_robot_swing_hit(robot);
			return;
		case -2:
		case 18:
			burns_robot_walk_on(robot);
			return;
		case -112:
			burns_robot_final_defeat(robot);
			return;
		case -110:
			burns_robot_form_3_broken(robot);
			return;
		case -108:
			burns_robot_form_2_broken(robot);
			return;
		case -106:
			burns_robot_form_1_broken(robot);
			return;
		case -104:
			burns_robot_form_0_broken(robot);
			return;
		case -102:
			burns_robot_hurt(robot);
			return;
		case -100:
			burns_robot_entrance(robot);
			return;
		case -98:
			burns_robot_walk_form_0(robot);
			return;
		case -96:
			burns_robot_walk_form_1(robot);
			return;
		case -94:
		case -92:
		case -90:
			burns_robot_walk_late_forms(robot);
			return;
		case -88:
		case -86:
		case -84:
			burns_robot_swing(robot);
			return;
		case -82:
			continue;
		case -80:
			burns_robot_lunge(robot);
			return;
		case -78:
			burns_robot_part_attack(robot);
			return;
		case -76:
			burns_robot_lob_bombs(robot);
			return;
		case -74:
			burns_robot_gloat(robot);
			return;
		case -72:
			burns_robot_drop_maggie(robot);
			return;
		case -70:
			burns_robot_walk_to_maggie(robot);
			return;
		case -68:
			burns_robot_stop_at_maggie(robot);
			return;
		case -66:
			burns_robot_let_burns_out(robot);
			return;
		case -64:
			burns_robot_leave(robot);
			return;
		case -62:
		case -58:
			burns_robot_start_breaking(robot);
			return;
		case -60:
			burns_robot_shed_form_3(robot);
			return;
		case -56:
			burns_robot_shed_form_2(robot);
			return;
		case -54:
		case -40:
			burns_robot_broken_shake(robot);
			return;
		case -52:
		case -38:
			burns_robot_broken_cry(robot);
			return;
		case -50:
			burns_robot_shed_form_1(robot);
			return;
		case -48:
		case -34:
			burns_robot_fall_down(robot);
			return;
		case -46:
		case -32:
			burns_robot_lie_broken(robot);
			return;
		case -44:
		case -30:
			burns_robot_rise_as_next_form(robot);
			return;
		case -42:
		case -28:
			burns_robot_start_form(robot);
			return;
		case -36:
			burns_robot_shed_form_0(robot);
			return;
		case -26:
			burns_robot_hurt_flash(robot, steps);
			return;
		case -24:
			burns_robot_hurt_end(robot);
			return;
		case -22:
			burns_robot_place(robot);
			return;
		case -20:
			burns_robot_wait_for_story(robot);
			return;
		case -18:
			burns_robot_appear(robot);
			return;
		case -16:
			burns_robot_step_up(robot);
			return;
		case -14:
			burns_robot_speak(robot);
			return;
		case -12:
			burns_robot_toss_part(robot);
			return;
		case -10:
			burns_robot_start_fight(robot);
			return;
		case -8:
			burns_robot_ready(robot);
			return;
		}
		break;
	}
	burns_robot_volley_end(robot);
}

/* At its frame fires a shot (4D40 type 25) at x speed 0500 the way it faces, sound 1D. */
void burns_robot_fire_shot(struct object *robot)
{
	uint32_t slot_found = 0;
	uint8_t facing = 0, list = 0, turned_part = 0;
	uint16_t box_number = 0, command = 0, part_code = 0;
	struct object *object = NULL, *self = NULL, *shot = NULL;
	struct object *saved_robot = NULL;
	uint8_t animation_flags = 0, attributes = 0, action = 0;
	uint16_t shot_x_speed = 0;

	animation_flags = robot->animation_flags;
	if ((animation_flags & 2u) == 0u)
		return;
	list = 2u;
	vector_find_free_slot(list, &shot, &slot_found);
	if (slot_found == 0u)
	{
		burns_robot_start_walking(robot);
		return;
	}
	shot->flags = 0x88u;
	shot->action_step = 0x10u;
	ram.shot_speed = 0x500;
	turned_part = 5u;
	attributes = robot->attributes;
	facing = attributes & 0x40u;
	shot->attributes = facing;
	if (facing != 0u)
	{
		turned_part -= 0x80u;
		ram.shot_speed = 0u - ram.shot_speed;
	}
	part_code = 2u | ((turned_part | 5u) << 8);
	burns_robot_place_part(robot, shot, part_code);
	command = 0x1D00u;
	vector_queue_sound(command);
	shot_x_speed = ram.shot_speed;
	shot->x_speed = shot_x_speed;
	saved_robot = robot;
	self = shot;
	box_number = 0xF00u;
	burns_robot_set_box(self, box_number);
	object = saved_robot;
	action = object->action;
	object->action = action + 1u;
}

/* When the animation ends: another shot until burns_robot_volleys_by_players are fired, then the
   volley's end. */
void burns_robot_volley_next(struct object *robot)
{
	uint8_t players_index = 0;
	uint8_t animation_flags = 0, shots_fired = 0, shots_fired_2 = 0, step = 0, step_2 = 0;

	animation_flags = robot->animation_flags;
	if ((animation_flags & 1u) == 0u)
		return;
	players_index = ram.player_count - 1u;
	shots_fired = robot->burns_robot.shots_fired;
	robot->burns_robot.shots_fired = shots_fired + 1u;
	shots_fired_2 = robot->burns_robot.shots_fired;
	if (shots_fired_2 < burns_robot_volleys_by_players[(int8_t)players_index])
	{
		robot->animation = 0x8Eu;
		step = robot->burns_robot.step;
		robot->burns_robot.step = step - 1u;
		return;
	}
	robot->animation = 0x8Cu;
	step_2 = robot->burns_robot.step;
	robot->burns_robot.step = step_2 + 1u;
}

/* When the animation ends, walks at a target again. */
void burns_robot_volley_end(struct object *robot)
{
	uint16_t u = 0;
	uint8_t animation_flags = 0;

	animation_flags = robot->animation_flags;
	if ((animation_flags & 1u) == 0u)
		return;
	u = burns_robot_start_walking(robot);
	burns_robot_choose_target(robot, u);
}

/* A lunge (form 2's first attack): slows, winds up, hits, walks on. */
void burns_robot_lunge(struct object *robot)
{
	uint8_t step = 0;

	step = robot->burns_robot.step;
	switch ((int8_t)(uint8_t)((uint32_t)step << 1))
	{
	case 0:
		burns_robot_slow_down_step(robot);
		return;
	case 2:
		burns_robot_wind_up(robot);
		return;
	case -16:
	case 4:
		burns_robot_swing_hit(robot);
		return;
	case -14:
	case 6:
		burns_robot_walk_on(robot);
		return;
	case 8:
		burns_robot_part_attack_start(robot);
		return;
	case 10:
		burns_robot_part_attack_raise(robot);
		return;
	case 12:
		burns_robot_part_attack_hold(robot);
		return;
	case 14:
		burns_robot_part_attack_carry(robot);
		return;
	case 16:
		burns_robot_lob_aim(robot);
		return;
	case 18:
		burns_robot_lob_throw(robot);
		return;
	case 20:
		burns_robot_lob_recover(robot);
		return;
	case 22:
		burns_robot_lob_end(robot);
		return;
	}
}

/* Slows to a quarter of its speed, then the next step. */
void burns_robot_slow_down_step(struct object *robot)
{
	uint8_t step = 0;

	burns_robot_slow_down(robot);
	step = robot->burns_robot.step;
	robot->burns_robot.step = step + 1u;
}

/* Its held part (forms 2 and 3): raises it, holds it out in front for 64 frames while it walks, then
   walks on. */
void burns_robot_part_attack(struct object *robot)
{
	uint8_t step = 0;

	step = robot->burns_robot.step;
	switch ((int8_t)(uint8_t)((uint32_t)step << 1))
	{
	case 0:
		burns_robot_part_attack_start(robot);
		break;
	case 2:
		burns_robot_part_attack_raise(robot);
		break;
	case 4:
		burns_robot_part_attack_hold(robot);
		break;
	case 6:
		burns_robot_part_attack_carry(robot);
		break;
	case 8:
		burns_robot_lob_aim(robot);
		break;
	case 10:
		burns_robot_lob_throw(robot);
		break;
	case 12:
		burns_robot_lob_recover(robot);
		break;
	case 14:
		burns_robot_lob_end(robot);
		break;
	case -24:
	case -4:
		burns_robot_swing_hit(robot);
		break;
	case -22:
	case -2:
		burns_robot_walk_on(robot);
		break;
	case -8:
		burns_robot_slow_down_step(robot);
		break;
	case -6:
		burns_robot_wind_up(robot);
		break;
	}
	burns_robot_aim_at_target(robot);
	burns_robot_steer(robot);
}

/* Takes its look for the held part's attack by form. */
void burns_robot_part_attack_start(struct object *robot)
{
	uint16_t look = 0;
	uint8_t form_base = 0, form_extra = 0, step = 0;

	form_base = robot->burns_robot.form_base;
	form_extra = robot->burns_robot.form_extra;
	look = (uint32_t)(uint8_t)(((uint32_t)(form_base + form_extra) << 1) + 0x27u) << 8;
	burns_robot_set_look(robot, look);
	robot->burns_robot.wait_frames = 0x20u;
	step = robot->burns_robot.step;
	robot->burns_robot.step = step + 1u;
}

/* When its animation ends, sound 11 and its holding look. */
void burns_robot_part_attack_raise(struct object *robot)
{
	uint16_t command = 0, look = 0;
	uint8_t animation_flags = 0, form_extra = 0, step = 0;

	animation_flags = robot->animation_flags;
	if ((animation_flags & 1u) == 0u)
		return;
	command = 0x1100u;
	vector_queue_sound(command);
	form_extra = robot->burns_robot.form_extra;
	look = (uint32_t)(uint8_t)(0x30u + form_extra) << 8;
	burns_robot_set_look(robot, look);
	step = robot->burns_robot.step;
	robot->burns_robot.step = step + 1u;
}

/* At its frame holds out its part (4F80 type EA) in front of it, harmful, for 64 frames. */
void burns_robot_part_attack_hold(struct object *robot)
{
	uint32_t slot_found = 0;
	uint8_t list = 0, turned_part = 0;
	uint16_t box_number = 0, part_code = 0;
	struct object *held_object = NULL, *robot_back = NULL, *self = NULL;
	struct object *saved_robot = NULL;
	uint8_t animation_flags = 0, step = 0, attributes = 0;

	animation_flags = robot->animation_flags;
	if ((animation_flags & 2u) == 0u)
		return;
	robot->flags &= ~4u;
	list = 0u;
	vector_find_free_slot(list, &held_object, &slot_found);
	if (slot_found == 0u)
	{
		held_object->flags = 0xC0u;
		held_object->burns_held_part.robot = ADDRESS(robot);
		robot->burns_robot.held_part = ADDRESS(held_object);
		saved_robot = robot;
		self = held_object;
		box_number = 0x1000u;
		burns_robot_set_box(self, box_number);
		robot_back = saved_robot;
		robot_back->burns_robot.wait_frames = 0x40u;
		robot_back->burns_robot.holding_part = 1u;
		step = robot_back->burns_robot.step;
		robot_back->burns_robot.step = step + 1u;
		return;
	}
	turned_part = 0xEu;
	attributes = robot->attributes;
	if ((attributes & 0x40u) != 0u)
		turned_part -= 0x80u;
	part_code = (uint32_t)turned_part << 8;
	burns_robot_place_part(robot, held_object, part_code);
	held_object->flags = 0xC0u;
	held_object->burns_held_part.robot = ADDRESS(robot);
	robot->burns_robot.held_part = ADDRESS(held_object);
	saved_robot = robot;
	self = held_object;
	box_number = 0x1000u;
	burns_robot_set_box(self, box_number);
	robot_back = saved_robot;
	robot_back->burns_robot.wait_frames = 0x40u;
	robot_back->burns_robot.holding_part = 1u;
	step = robot_back->burns_robot.step;
	robot_back->burns_robot.step = step + 1u;
}

/* Carries the held part along with its speeds; when the 64 frames are up lets go of it and walks at a
   target. */
void burns_robot_part_attack_carry(struct object *robot)
{
	uint16_t u = 0;
	struct object *part = NULL;
	uint8_t wait_frames = 0;
	uint16_t x_speed = 0, y_speed = 0;
	struct object *held_part = NULL;

	held_part = OBJECT(robot->burns_robot.held_part);
	part = held_part;
	x_speed = robot->x_speed;
	part->x_speed = x_speed;
	y_speed = robot->y_speed;
	part->y_speed = y_speed;
	wait_frames = robot->burns_robot.wait_frames;
	robot->burns_robot.wait_frames = wait_frames - 1u;
	if (wait_frames != 1u)
		return;
	robot->burns_robot.holding_part = 0u;
	u = burns_robot_start_walking(robot);
	burns_robot_choose_target(robot, u);
}

/* Lobs bombs (the tables' shots: 4D40 type 26): aims, throws, recovers; form 4 throws three. */
void burns_robot_lob_bombs(struct object *robot)
{
	uint8_t step = 0;

	step = robot->burns_robot.step;
	switch ((int8_t)(uint8_t)((uint32_t)step << 1))
	{
	case 0:
		burns_robot_lob_aim(robot);
		return;
	case 2:
		burns_robot_lob_throw(robot);
		return;
	case 4:
		burns_robot_lob_recover(robot);
		return;
	case 6:
		burns_robot_lob_end(robot);
		return;
	case -32:
	case -12:
		burns_robot_swing_hit(robot);
		return;
	case -30:
	case -10:
		burns_robot_walk_on(robot);
		return;
	case -16:
		burns_robot_slow_down_step(robot);
		return;
	case -14:
		burns_robot_wind_up(robot);
		return;
	case -8:
		burns_robot_part_attack_start(robot);
		return;
	case -6:
		burns_robot_part_attack_raise(robot);
		return;
	case -4:
		burns_robot_part_attack_hold(robot);
		return;
	case -2:
		burns_robot_part_attack_carry(robot);
		return;
	}
}

/* Takes its throwing look by form, slowing (forms 2-4) or stopping. */
void burns_robot_lob_aim(struct object *robot)
{
	uint16_t look = 0;
	uint8_t form_base = 0, form_extra = 0, step = 0, form_base_2 = 0;

	form_base = robot->burns_robot.form_base;
	form_extra = robot->burns_robot.form_extra;
	look = (uint32_t)(uint8_t)(((uint32_t)(form_base + form_extra) << 1) + 0x1Cu) << 8;
	burns_robot_set_look(robot, look);
	step = robot->burns_robot.step;
	robot->burns_robot.step = step + 1u;
	form_base_2 = robot->burns_robot.form_base;
	if (form_base_2 == 2u)
	{
		burns_robot_slow_down(robot);
		return;
	}
	burns_robot_stop(robot);
}

/* At its frame throws a bomb (4D40 type 26) at x speed 0200 the way it faces, its y speed by the count
   of bombs thrown. */
void burns_robot_lob_throw(struct object *robot)
{
	uint32_t slot_found = 0;
	uint8_t facing = 0, list = 0, turned_part = 0;
	uint16_t part_code = 0;
	struct object *bomb = NULL;
	uint8_t animation_flags = 0, step = 0, attributes = 0, form_base = 0, form_extra = 0, bombs_lobbed = 0;
	uint16_t lob_x_speed = 0, lob_y_speed = 0;

	animation_flags = robot->animation_flags;
	if ((animation_flags & 2u) == 0u)
		return;
	list = 2u;
	vector_find_free_slot(list, &bomb, &slot_found);
	if (slot_found == 0u)
	{
		step = robot->burns_robot.step;
		robot->burns_robot.step = step + 1u;
		return;
	}
	bomb->flags = 0xC8u;
	ram.lob_speed = 0x200;
	turned_part = 9u;
	attributes = robot->attributes;
	facing = attributes & 0x40u;
	bomb->attributes = facing;
	if (facing != 0u)
	{
		turned_part -= 0x80u;
		ram.lob_speed = 0u - ram.lob_speed;
	}
	form_base = robot->burns_robot.form_base;
	form_extra = robot->burns_robot.form_extra;
	part_code = 2u | ((uint32_t)(uint8_t)(turned_part + form_base + form_extra) << 8);
	burns_robot_place_part(robot, bomb, part_code);
	lob_x_speed = ram.lob_speed;
	bomb->x_speed = lob_x_speed;
	leftover_y = burns_robot_shot_y_speeds_ADDRESS;
	bombs_lobbed = robot->burns_robot.bombs_lobbed;
	lob_y_speed = burns_robot_shot_y_speeds[(int8_t)((uint8_t)((uint32_t)bombs_lobbed << 1)) / 2];
	bomb->y_speed = lob_y_speed;
	step = robot->burns_robot.step;
	robot->burns_robot.step = step + 1u;
}

/* When its animation ends, its look after the throw. */
void burns_robot_lob_recover(struct object *robot)
{
	uint16_t look = 0;
	uint8_t animation_flags = 0, form_base = 0, form_extra = 0, step = 0;

	animation_flags = robot->animation_flags;
	if ((animation_flags & 1u) == 0u)
		return;
	form_base = robot->burns_robot.form_base;
	form_extra = robot->burns_robot.form_extra;
	look = (uint32_t)(uint8_t)(((uint32_t)(form_base + form_extra) << 1) + 0x1Du) << 8;
	burns_robot_set_look(robot, look);
	step = robot->burns_robot.step;
	robot->burns_robot.step = step + 1u;
}

/* When its animation ends, form 4 throws again up to three bombs; then walks at a target. */
void burns_robot_lob_end(struct object *robot)
{
	uint16_t u = 0;
	uint8_t animation_flags = 0, form_base = 0, form_extra = 0, bombs_lobbed = 0, bombs_lobbed_2 = 0;

	animation_flags = robot->animation_flags;
	if ((animation_flags & 1u) == 0u)
		return;
	form_base = robot->burns_robot.form_base;
	form_extra = robot->burns_robot.form_extra;
	if ((uint8_t)(form_base + form_extra) == 4u)
	{
		bombs_lobbed = robot->burns_robot.bombs_lobbed;
		robot->burns_robot.bombs_lobbed = bombs_lobbed + 1u;
		bombs_lobbed_2 = robot->burns_robot.bombs_lobbed;
		if ((int8_t)bombs_lobbed_2 < 3)
		{
			robot->burns_robot.step = 0u;
			return;
		}
	}
	u = burns_robot_start_walking(robot);
	burns_robot_choose_target(robot, u);
}

/* Gloating with no target (a player down or none to go for): waits for a player, then walks on. */
void burns_robot_gloat(struct object *robot)
{
	uint8_t step = 0;

	step = robot->burns_robot.step;
	switch ((int8_t)(uint8_t)((uint32_t)step << 1))
	{
	case 0:
		burns_robot_gloat_until_player(robot);
		return;
	case 2:
		burns_robot_gloat_end(robot);
		return;
	}
}

/* Stands (but in forms 2-4) until there is a player to go for, then can be hit again and waits 32
   frames. */
void burns_robot_gloat_until_player(struct object *robot)
{
	uint32_t player_found = 0;
	uint16_t ignored16 = 0, ignored16_2 = 0;
	uint8_t form_base = 0, step = 0;

	form_base = robot->burns_robot.form_base;
	if (form_base != 2u)
		burns_robot_stop(robot);
	find_nearest_player(robot, &ignored16, &ignored16_2, &player_found);
	if (player_found)
	{
		robot->flags |= 0x40u;
		robot->burns_robot.wait_frames = 0x20u;
		step = robot->burns_robot.step;
		robot->burns_robot.step = step + 1u;
	}
}

/* After 32 frames walks at a target. */
void burns_robot_gloat_end(struct object *robot)
{
	uint16_t u = 0;
	uint8_t wait_frames = 0;

	wait_frames = robot->burns_robot.wait_frames;
	robot->burns_robot.wait_frames = wait_frames - 1u;
	if (wait_frames != 1u)
		return;
	u = burns_robot_start_walking(robot);
	burns_robot_choose_target(robot, u);
}

/* When a player's blow hits it, lets go of its held part and takes the blow. */
void burns_robot_check_hit(struct object *robot)
{
	uint32_t negative_hit = 0;
	uint8_t hit = 0;

	if ((robot->flags & 0x20u) != 0u)
	{
		hit = robot->hit;
		negative_hit = hit >> 7;
		if (hit != 0u && negative_hit == 0u)
		{
			robot->burns_robot.holding_part = 0u;
			burns_robot_take_hit(robot);
		}
	}
}

/* Form 0: facing its target, lobs bombs when they are due and it is in the middle, else attacks a target
   in reach (its second attack by chance); carry when it does. */
void burns_robot_decide_form_0(struct object *robot, uint16_t *p_target, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	struct object *target = NULL;

	burns_robot_facing_target(robot, &target, &carry);
	if (carry == 0u)
		carry = 0u;
	else
	{
		carry = burns_robot_lob_due(robot);
		if (carry == 0u)
		{
			ram.reach_x = 0x58;
			ram.reach_y = 0x12;
			burns_robot_target_in_reach(robot, &target, &carry);
			if (carry == 0u)
				carry = 0u;
			else if (ram.random_number < burns_robot_second_attack_chances_by_players[(int8_t)((uint8_t)(ram.player_count - 1u))])
			{
				ram.chosen_attack = 1u;
				burns_robot_start_attack(robot, &target, &carry);
			}
			else
			{
				ram.chosen_attack = 0u;
				burns_robot_start_attack(robot, &target, &carry);
			}
		}
		else
		{
			carry = burns_robot_in_middle(robot);
			if (carry)
				carry = burns_robot_start_lob(robot);
			else
			{
				ram.reach_x = 0x58;
				ram.reach_y = 0x12;
				burns_robot_target_in_reach(robot, &target, &carry);
				if (carry == 0u)
					carry = 0u;
				else if (ram.random_number < burns_robot_second_attack_chances_by_players[(int8_t)((uint8_t)(ram.player_count - 1u))])
				{
					ram.chosen_attack = 1u;
					burns_robot_start_attack(robot, &target, &carry);
				}
				else
				{
					ram.chosen_attack = 0u;
					burns_robot_start_attack(robot, &target, &carry);
				}
			}
		}
	}
	*p_target = ADDRESS(target);
	*p_carry = carry;
}

/* Form 1: as form 0, and fires a volley at a target in line across but further back once 128 frames have
   passed since the last. */
void burns_robot_decide_form_1(struct object *robot, struct object **p_target, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint16_t look = 0;
	struct object *target = NULL;
	uint16_t volley_frames = 0;
	struct object *target_player = NULL;

	burns_robot_facing_target(robot, &target, &carry);
	if (carry == 0u)
		carry = 0u;
	else
	{
		target_player = OBJECT(robot->burns_robot.target_player);
		target = target_player;
		carry = burns_robot_lob_due(robot);
		if (carry)
		{
			carry = burns_robot_in_middle(robot);
			if (carry)
			{
				carry = burns_robot_start_lob(robot);
				*p_target = target;
				*p_carry = carry;
				return;
			}
		}
		ram.reach_x = 0x58;
		carry = burns_robot_target_across(robot, target);
		if (carry == 0u)
		{
			volley_frames = robot->burns_robot.volley_frames;
			if ((int16_t)volley_frames < 0x80)
				carry = 0u;
			else
			{
				ram.reach_y = 0x22;
				carry = burns_robot_target_in_depth(robot, target);
				if (carry == 0u)
					carry = 0u;
				else
				{
					carry = burns_robot_in_middle(robot);
					if (carry)
					{
						burns_robot_face_target(robot);
						robot->flags |= 4u;
						robot->burns_robot.attack_choice = 1u;
						robot->burns_robot.volley_frames = 0u;
						robot->burns_robot.wait_frames = 0u;
						robot->burns_robot.shots_fired = 0u;
						look = 0x2900u;
						burns_robot_set_look(robot, look);
						robot->state = 9u;
						robot->burns_robot.step = 0u;
						carry = 1u;
					}
					else
						carry = 0u;
				}
			}
		}
		else
		{
			ram.reach_y = 0x12;
			burns_robot_target_in_reach(robot, &target, &carry);
			if (carry)
			{
				ram.chosen_attack = 0u;
				*p_target = target;
				burns_robot_start_attack(robot, p_target, &carry);
				*p_carry = carry;
				return;
			}
			carry = 0u;
		}
	}
	*p_target = target;
	*p_carry = carry;
}

/* Forms 2-4: as form 0, and holds out its part when burns_robot_held_part_times have passed (not form
   4). */
void burns_robot_decide_late_forms(struct object *robot, uint16_t *p_target, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	struct object *target = NULL;
	uint8_t form_extra = 0, form_extra_2 = 0;
	uint16_t held_part_time = 0, part_frames = 0;

	burns_robot_facing_target(robot, &target, &carry);
	if (carry == 0u)
		carry = 0u;
	else
	{
		carry = burns_robot_lob_due(robot);
		if (carry == 0u)
		{
			ram.reach_x = 0x58;
			ram.reach_y = 0x12;
			burns_robot_target_in_reach(robot, &target, &carry);
			if (carry == 0u)
			{
				form_extra = robot->burns_robot.form_extra;
				if (form_extra == 2u)
					carry = 0u;
				else
				{
					leftover_y = burns_robot_held_part_times_ADDRESS;
					form_extra_2 = robot->burns_robot.form_extra;
					held_part_time = burns_robot_held_part_times[(((((uint32_t)form_extra_2 << 1) << 1) + ram.rank) & 0x1Eu) / 2u];
					part_frames = robot->burns_robot.part_frames;
					if ((int16_t)held_part_time <= (int16_t)part_frames)
					{
						robot->burns_robot.part_frames = 0u;
						if (ram.player_count >= 3u)
							robot->flags |= 4u;
						robot->burns_robot.wait_frames = 0u;
						robot->state = 0xBu;
						carry = 0u;
						robot->burns_robot.step = 0u;
					}
					else
						carry = 0u;
				}
			}
			else
			{
				ram.chosen_attack = 0u;
				burns_robot_start_attack(robot, &target, &carry);
			}
		}
		else
		{
			carry = burns_robot_in_middle(robot);
			if (carry)
				carry = burns_robot_start_lob(robot);
			else
			{
				ram.reach_x = 0x58;
				ram.reach_y = 0x12;
				burns_robot_target_in_reach(robot, &target, &carry);
				if (carry == 0u)
				{
					form_extra = robot->burns_robot.form_extra;
					if (form_extra == 2u)
						carry = 0u;
					else
					{
						leftover_y = burns_robot_held_part_times_ADDRESS;
						form_extra_2 = robot->burns_robot.form_extra;
						held_part_time = burns_robot_held_part_times[(((((uint32_t)form_extra_2 << 1) << 1) + ram.rank) & 0x1Eu) / 2u];
						part_frames = robot->burns_robot.part_frames;
						if ((int16_t)held_part_time <= (int16_t)part_frames)
						{
							robot->burns_robot.part_frames = 0u;
							if (ram.player_count >= 3u)
								robot->flags |= 4u;
							robot->burns_robot.wait_frames = 0u;
							robot->state = 0xBu;
							carry = 0u;
							robot->burns_robot.step = 0u;
						}
						else
							carry = 0u;
					}
				}
				else
				{
					ram.chosen_attack = 0u;
					burns_robot_start_attack(robot, &target, &carry);
				}
			}
		}
	}
	*p_target = ADDRESS(target);
	*p_carry = carry;
}

/* Carry when it faces its target. */
void burns_robot_facing_target(struct object *robot, struct object **p_target, uint32_t *p_facing)
{
	uint32_t facing = *p_facing;
	struct object *target = NULL;
	uint8_t attributes = 0, attributes_2 = 0;
	uint16_t robot_x = 0, target_x = 0;
	struct object *target_player = NULL;

	target_player = OBJECT(robot->burns_robot.target_player);
	target = target_player;
	robot_x = robot->x;
	target_x = target->x;
	if ((int16_t)robot_x < (int16_t)target_x)
	{
		attributes = robot->attributes;
		if ((attributes & 0x40u) != 0u)
			facing = 0u;
		else
			facing = 1u;
	}
	else
	{
		attributes_2 = robot->attributes;
		if ((attributes_2 & 0x40u) == 0u)
			facing = 0u;
		else
			facing = 1u;
	}
	*p_target = target;
	*p_facing = facing;
}

/* Walks in its walking direction at its form's speed for the rank, facing it. */
void burns_robot_walk(struct object *robot)
{
	uint16_t heading = 0, speeds = 0;
	uint8_t walk_direction = 0, form_base = 0, form_extra = 0;

	walk_direction = robot->burns_robot.walk_direction;
	form_base = robot->burns_robot.form_base;
	form_extra = robot->burns_robot.form_extra;
	speeds = burns_robot_walk_speeds[(int8_t)((uint8_t)((uint32_t)(form_base + form_extra) << 1)) / 2];
	heading = ((uint32_t)walk_direction << 8) | WALK_SPEED(speeds + (ram.rank >> 1));
	vector_set_speed_by_direction(robot, heading);
	burns_robot_face_target(robot);
	leftover_y = speeds;
}

/* Keeps its target for 64 frames, taking the player 07D2AB finds when the target is gone or down; with
   none it gloats (carry). */
uint32_t burns_robot_choose_target(struct object *robot, uint16_t target_player)
{
	uint32_t carry = 0;
	uint16_t ignored16 = 0;
	struct object *current_target = NULL;
	uint8_t target_state = 0, target_frames = 0, target_frames_2 = 0;
	struct object *target_player_2 = NULL;

	find_nearest_player(robot, &target_player, &ignored16, &carry);
	if (carry == 0u)
		return burns_robot_start_gloating(robot);
	target_player_2 = OBJECT(robot->burns_robot.target_player);
	current_target = target_player_2;
	if (current_target->flags != 0u)
	{
		target_state = current_target->state;
		if ((int8_t)target_state >= 0)
		{
			target_frames = robot->burns_robot.target_frames;
			if (target_frames != 0u)
			{
				target_frames_2 = robot->burns_robot.target_frames;
				robot->burns_robot.target_frames = target_frames_2 - 1u;
				carry = 0u;
				leftover_y = ADDRESS(current_target);
				return carry;
			}
		}
	}
	robot->burns_robot.target_frames = 0x40u;
	robot->burns_robot.target_player = target_player;
	carry = 0u;
	leftover_y = ADDRESS(current_target);
	return carry;
}

/* Aims at the place beside its target on its own side (the other side when that is a wall), and notes
   the direction to the target. */
void burns_robot_aim_at_target(struct object *robot)
{
	uint32_t negative = 0;
	uint8_t a = 0, cell = 0, direction = 0, side = 0, target_heading = 0;
	uint16_t direction_to_target = 0, side_probe = 0;
	struct object *object = NULL, *target = NULL;
	uint8_t aim_offset = 0;
	struct object *saved_robot = NULL;
	uint16_t robot_x = 0, target_x = 0;
	struct object *target_player = NULL;

	target_player = OBJECT(robot->burns_robot.target_player);
	target = target_player;
	robot_x = robot->x;
	target_x = target->x;
	if ((int16_t)target_x < (int16_t)robot_x)
		side = 0x40u;
	else
		side = 0xC0u;
	saved_robot = robot;
	aim_offset = side;
	object = target;
	side_probe = (uint32_t)(uint16_t)(((uint32_t)a << 8) | side) << 8;
	vector_floor_at_offset(object, &side_probe, &negative);
	cell = (uint8_t)(side_probe >> 8);
	if ((int8_t)cell < 0)
		aim_offset = 0u - aim_offset;
	object = saved_robot;
	side_probe = aim_offset;
	side_probe = vector_direction_to_offset(object, target, side_probe);
	direction = (uint8_t)(side_probe >> 8);
	object->burns_robot.aim = direction;
	direction_to_target = vector_direction_to(object, target);
	target_heading = (uint8_t)(direction_to_target >> 8);
	object->burns_robot.target_heading = target_heading;
}

/* Faces left or right by the direction to its target. */
void burns_robot_face_target(struct object *robot)
{
	uint8_t target_heading = 0, attributes = 0, attributes_2 = 0;

	target_heading = robot->burns_robot.target_heading;
	if ((uint8_t)(target_heading + 0x40u) >= 0x80u)
	{
		attributes = robot->attributes;
		robot->attributes = attributes | 0x40u;
		return;
	}
	attributes_2 = robot->attributes;
	robot->attributes = attributes_2 & 0xBFu;
}

/* Takes look A of burns_robot_animations: its kind and animation. */
uint16_t burns_robot_set_look(struct object *robot, uint16_t look)
{
	uint8_t look_animation = 0, look_kind = 0;
	uint16_t look_entry = 0;
	uint32_t kind_halfword = 0;

	look_entry = burns_robot_animations[(int8_t)((uint8_t)((uint32_t)(look >> 8) << 1)) / 2];
	look_kind = (uint8_t)(look_entry >> 8);
	look_animation = look_entry | 0x80u;
	kind_halfword = ((uint32_t)look_kind << 8) | look_animation;
	robot->kind = (uint8_t)(kind_halfword >> 8u);
	robot->animation = (uint8_t)kind_halfword;
	look = ((uint32_t)look_kind << 8) | look_animation;
	return look;
}

/* Takes box A of burns_robot_hit_boxes: its hit, sizes and offsets. */
uint16_t burns_robot_set_box(struct object *self, uint16_t box_number)
{
	uint16_t box_end = 0, damage_attack = 0;
	uint16_t box_record = 0, box_sizes = 0, box_heights = 0, box_offsets = 0;
	uint32_t box_width_halfword = 0, box_height_halfword = 0, box_dy_halfword = 0;

	box_record = TABLE16(burns_robot_hit_boxes, (int8_t)((uint16_t)((uint32_t)(uint8_t)((uint32_t)(box_number >> 8) << 1) << 8) >> 8));
	damage_attack = HIT_BOX(box_record)->damage_attack;
	self->damage = (uint8_t)(damage_attack >> 8u);
	self->attack = (uint8_t)damage_attack;
	box_sizes = box_record + 2u;
	box_width_halfword = HIT_BOX(box_sizes - 0x2u)->width_depth;
	self->box_width = (uint8_t)(box_width_halfword >> 8u);
	self->box_depth = (uint8_t)box_width_halfword;
	box_heights = box_sizes + 2u;
	box_height_halfword = HIT_BOX(box_heights - 0x4u)->height_dx;
	self->box_height = (uint8_t)(box_height_halfword >> 8u);
	self->box_dx = (uint8_t)box_height_halfword;
	box_offsets = box_heights + 2u;
	box_end = box_offsets + 2u;
	box_dy_halfword = HIT_BOX(box_offsets - 0x6u)->dy_dz;
	self->box_dy = (uint8_t)(box_dy_halfword >> 8u);
	self->box_dz = (uint8_t)box_dy_halfword;
	return box_end;
}

/* Carry when its target is within F8 across and up to FA further down the screen. */
void burns_robot_target_in_reach(struct object *robot, struct object **p_target, uint32_t *p_in_reach)
{
	uint32_t in_reach = *p_in_reach;
	struct object *target = NULL;
	struct object *target_player = NULL;

	target_player = OBJECT(robot->burns_robot.target_player);
	target = target_player;
	in_reach = burns_robot_target_across(robot, target);
	if (in_reach == 0u)
		in_reach = 0u;
	else
		in_reach = burns_robot_target_in_depth(robot, target);
	*p_target = target;
	*p_in_reach = in_reach;
}

/* Carry when U is up to FA further down the screen than it. */
uint32_t burns_robot_target_in_depth(struct object *robot, struct object *target)
{
	uint32_t within_depth = 0;
	uint16_t depth = 0;
	uint16_t target_y = 0, robot_y = 0, difference_y = 0;

	target_y = target->y;
	robot_y = robot->y;
	difference_y = target_y - robot_y;
	depth = difference_y;
	if ((int16_t)difference_y < 0 || ram.reach_y < (int16_t)depth)
	{
		within_depth = 0u;
		return within_depth;
	}
	within_depth = 1u;
	return within_depth;
}

/* Carry when U is within F8 across. */
uint32_t burns_robot_target_across(struct object *robot, struct object *target)
{
	uint32_t within_across = 0;
	uint16_t across = 0;
	uint16_t robot_x = 0, target_x = 0;

	robot_x = robot->x;
	target_x = target->x;
	across = robot_x - target_x;
	if (ram.reach_x < (int16_t)(across >> 15 ? 0u - across : across))
	{
		within_across = 0u;
		return within_across;
	}
	within_across = 1u;
	return within_across;
}

/* Back to walking: can be hit and hurt, its body's box, its form's walking handler. */
uint16_t burns_robot_start_walking(struct object *robot)
{
	uint16_t box_end = 0, box_number = 0;
	uint8_t form_base = 0, form_base_2 = 0;

	robot->flags = (robot->flags | 0x40u) & ~4u;
	form_base = robot->burns_robot.form_base;
	box_number = (uint32_t)form_base << 8;
	box_end = burns_robot_set_box(robot, box_number);
	form_base_2 = robot->burns_robot.form_base;
	robot->state = 1u + form_base_2;
	robot->burns_robot.step = 0u;
	robot->burns_robot.wait_frames = 0u;
	return box_end;
}

/* Mr. Burns gloats (voice 3F38): handler 0D with its gloating look; it can not be hit meanwhile. */
uint32_t burns_robot_start_gloating(struct object *robot)
{
	uint32_t action_started = 0;
	uint16_t command = 0, look = 0;
	uint8_t form_base = 0, form_extra = 0;

	command = 0x3F38u;
	vector_queue_sound(command);
	robot->state = 0xDu;
	robot->burns_robot.step = 0u;
	form_base = robot->burns_robot.form_base;
	form_extra = robot->burns_robot.form_extra;
	look = 0x38u | ((uint32_t)(uint8_t)(0xFu + form_base + form_extra) << 8);
	burns_robot_set_look(robot, look);
	robot->flags &= 0xBFu;
	action_started = 1u;
	return action_started;
}

/* Takes a blow: a spark on the player, sound 66, no box; at or below its form's beaten health for the
   players in the game its form breaks, else it is hurt. */
void burns_robot_take_hit(struct object *robot)
{
	uint16_t box_number = 0, command = 0;
	struct object *object = NULL;
	uint8_t form_base = 0, form_base_2 = 0, form_extra = 0, vitality = 0, shadow_player = 0, form_base_3 = 0, form_extra_2 = 0;
	struct object *hit_by = NULL, *hit_by_2 = NULL;

	hit_by = OBJECT(robot->hit_by);
	object = hit_by;
	object->behaviour = (object->behaviour & 0xFFu) | 0x100u;
	ACROSS16(object->hit_box, 1) = ADDRESS(robot);
	robot->flags &= 0xBBu;
	form_base = robot->burns_robot.form_base;
	if (form_base != 2u)
		burns_robot_stop(robot);
	command = 0x6600u;
	vector_queue_sound(command);
	box_number = 0u;
	burns_robot_set_box(robot, box_number);
	form_base_2 = robot->burns_robot.form_base;
	form_extra = robot->burns_robot.form_extra;
	vitality = robot->vitality;
	if (BEATEN_HEALTH(burns_robot_beaten_healths[(int8_t)((uint8_t)((uint32_t)(form_base_2 + form_extra) << 1)) / 2] + ((int8_t)(ram.player_count - 1u))) < vitality)
	{
		robot->state = 0xFFu;
		robot->burns_robot.step = 0u;
		return;
	}
	hit_by_2 = OBJECT(robot->hit_by);
	shadow_player = hit_by_2->shadow_player;
	robot->points = shadow_player & ~0xFu;
	robot->flags &= 0xBFu;
	form_base_3 = robot->burns_robot.form_base;
	form_extra_2 = robot->burns_robot.form_extra;
	robot->state = 0xFEu - form_base_3 - form_extra_2;
	robot->burns_robot.step = 0u;
}

/* Starts attack F0 of its form (handler 6 + 2 x form base + it), at once by chance or after hurt, else
   after a 32-frame wait; gloats when its target is down. */
void burns_robot_start_attack(struct object *robot, struct object **p_object, uint32_t *p_action_started)
{
	uint32_t action_started = *p_action_started;
	uint16_t look = 0;
	struct object *target = NULL;
	uint8_t state = 0, form_base = 0, attack_choice = 0, form_base_2 = 0, form_extra = 0, form_extra_2 = 0, form_base_3 = 0, vitality = 0, health_mark = 0, vitality_2 = 0;
	struct object *target_player = NULL;

	robot->burns_robot.attack_choice = ram.chosen_attack;
	target_player = OBJECT(robot->burns_robot.target_player);
	target = target_player;
	state = target->state;
	if ((int8_t)state < 0)
		action_started = burns_robot_start_gloating(robot);
	else
	{
		form_base = robot->burns_robot.form_base;
		attack_choice = robot->burns_robot.attack_choice;
		robot->state = ((uint32_t)form_base << 1) + attack_choice + 6u;
		form_base_2 = robot->burns_robot.form_base;
		form_extra = robot->burns_robot.form_extra;
		look = (uint32_t)(uint8_t)(form_base_2 + form_extra) << 8;
		burns_robot_set_look(robot, look);
		robot->burns_robot.step = 0u;
		robot->burns_robot.wait_frames = 0u;
		form_extra_2 = robot->burns_robot.form_extra;
		form_base_3 = robot->burns_robot.form_base;
		target = OBJECT(burns_robot_quick_attack_chances[(int8_t)((uint8_t)((uint32_t)(form_extra_2 + form_base_3) << 1)) / 2]);
		if (ram.random_number < QUICK_ATTACK_CHANCE(ADDRESS(target) + ((int8_t)(ram.player_count - 1u))))
		{
			vitality = robot->vitality;
			robot->burns_robot.health_mark = vitality;
			action_started = 1u;
		}
		else
		{
			health_mark = robot->burns_robot.health_mark;
			vitality_2 = robot->vitality;
			if ((uint8_t)(health_mark - vitality_2) > 0xCu)
			{
				vitality = robot->vitality;
				robot->burns_robot.health_mark = vitality;
				action_started = 1u;
			}
			else
			{
				robot->burns_robot.wait_frames = 0x20u;
				action_started = 1u;
			}
		}
	}
	*p_object = target;
	*p_action_started = action_started;
}

/* Starts lobbing bombs (handler 0C), facing its target, safe meanwhile. */
uint32_t burns_robot_start_lob(struct object *robot)
{
	uint32_t action_started = 0;

	robot->burns_robot.lob_frames = 0u;
	robot->burns_robot.bombs_lobbed = 0u;
	robot->burns_robot.wait_frames = 0u;
	burns_robot_face_target(robot);
	robot->flags |= 4u;
	robot->state = 0xCu;
	robot->burns_robot.step = 0u;
	action_started = 1u;
	return action_started;
}

/* Stops: no x, y or height speed. */
void burns_robot_stop(struct object *self)
{
	self->x_speed = 0;
	self->y_speed = 0;
	self->z_speed = 0;
}

/* Slows to a quarter of its x and y speeds. */
void burns_robot_slow_down(struct object *robot)
{
	uint32_t carry = 0;
	uint8_t speed_high = 0, speed_low = 0;
	uint16_t x_speed = 0, y_speed = 0;

	x_speed = robot->x_speed;
	speed_high = (uint8_t)(x_speed >> 8);
	carry = speed_high & 1u;
	speed_high = (int8_t)speed_high >> 1;
	speed_low = ((uint8_t)x_speed >> 1) | (carry << 7);
	carry = speed_high & 1u;
	robot->x_speed = ((uint32_t)(uint8_t)((int8_t)speed_high >> 1) << 8) | (uint8_t)((speed_low >> 1) | (carry << 7));
	y_speed = robot->y_speed;
	speed_high = (uint8_t)(y_speed >> 8);
	carry = speed_high & 1u;
	speed_high = (int8_t)speed_high >> 1;
	speed_low = ((uint8_t)y_speed >> 1) | (carry << 7);
	carry = speed_high & 1u;
	robot->y_speed = ((uint32_t)(uint8_t)((int8_t)speed_high >> 1) << 8) | (uint8_t)((speed_low >> 1) | (carry << 7));
}

/* Sets up the new object U as part A of object_1d_parts at the robot's place (turned round when A has
   bit 7): its offsets, type, kind and animation. */
void burns_robot_place_part(struct object *self, struct object *part, uint16_t part_code)
{
	uint8_t part_number = 0, shift_x_high = 0, shift_x_low = 0;
	uint16_t part_2 = 0;
	uint16_t part_record = 0, record_dy = 0, dy = 0, self_y = 0, part_y = 0, record_dz = 0, dz = 0, z = 0, part_z = 0, record_type = 0, kind = 0, shift_x = 0, turned_shift_x = 0, self_x = 0, part_x = 0;

	part_number = (uint8_t)(part_code >> 8);
	ram.part_dx &= 0xFFu;
	ram.placed_part_number = part_number;
	if ((int8_t)part_number < 0)
	{
		part->attributes = 0x40u;
		part_number &= 0x7Fu;
	}
	part_record = object_1d_parts_ADDRESS + (int8_t)((((uint32_t)part_number << 1) << 1) << 1);
	ram.part_dx_low = PART(part_record)->dx;
	record_dy = part_record + 1u;
	dy = PART(record_dy - 0x1u)->dy;
	self_y = self->y;
	part_y = dy + self_y;
	part->y = part_y;
	record_dz = record_dy + 1u;
	dz = PART(record_dz - 0x2u)->dz;
	z = self->z;
	part_z = dz + z;
	part->z = part_z;
	record_type = record_dz + 1u;
	part_2 = record_type + 1u;
	part->type = PART(record_type - 0x3u)->type;
	kind = (((uint32_t)PART(part_2 - 0x4u)->kind << 8u) | PART(part_2 - 0x4u)->animation);
	part->kind = (uint8_t)(kind >> 8u);
	part->animation = (uint8_t)kind;
	shift_x = ram.part_dx;
	shift_x_high = (uint8_t)(shift_x >> 8);
	shift_x_low = (uint8_t)shift_x;
	if ((int8_t)ram.placed_part_number < 0)
	{
		turned_shift_x = 0u - (((uint32_t)shift_x_high << 8) | shift_x_low);
		shift_x_high = (uint8_t)(turned_shift_x >> 8);
		shift_x_low = (uint8_t)turned_shift_x;
	}
	self_x = self->x;
	part_x = (((uint32_t)shift_x_high << 8) | shift_x_low) + self_x;
	part->x = part_x;
	leftover_y = part_2;
}

/* Carry when its x is within 40-180. */
uint32_t burns_robot_in_middle(struct object *robot)
{
	uint32_t in_middle = 0;
	uint8_t robot_x_high = 0, robot_x_low = 0;
	uint16_t robot_x = 0;

	robot_x = robot->x;
	robot_x_low = (uint8_t)robot_x;
	robot_x_high = (uint8_t)(robot_x >> 8);
	if ((int16_t)(((uint32_t)robot_x_high << 8) | (robot_x_low & 0xFFu)) < 0x40 || (int16_t)(((uint32_t)robot_x_high << 8) | (robot_x_low & 0xFFu)) > 0x180)
	{
		in_middle = 0u;
		return in_middle;
	}
	in_middle = 1u;
	return in_middle;
}

/* Carry when the frames since its last bombs pass burns_robot_shot_times for the rank and form. */
uint32_t burns_robot_lob_due(struct object *robot)
{
	uint32_t lob_due = 0;
	uint16_t shot_times = 0;
	uint8_t form_base = 0, form_extra = 0;
	uint16_t lob_time = 0, lob_frames = 0;

	shot_times = burns_robot_shot_times_ADDRESS;
	form_base = robot->burns_robot.form_base;
	form_extra = robot->burns_robot.form_extra;
	lob_time = burns_robot_shot_times[((ram.rank + form_base + form_extra) & 0x1Eu) / 2u];
	lob_frames = robot->burns_robot.lob_frames;
	if ((int16_t)lob_time < (int16_t)lob_frames)
	{
		lob_due = 1u;
		leftover_y = shot_times;
		return lob_due;
	}
	lob_due = 0u;
	leftover_y = shot_times;
	return lob_due;
}

/* Its three attack timers back to 0. */
void burns_robot_reset_timers(struct object *robot)
{
	robot->burns_robot.lob_frames = 0u;
	robot->burns_robot.volley_frames = 0u;
	robot->burns_robot.part_frames = 0u;
}
