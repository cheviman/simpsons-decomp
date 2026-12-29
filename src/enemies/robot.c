/**
 *    Name:        enemies/robot.c
 *    Description: stage 7's robot (type 30), its actions, its pieces, sparks and launched part
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Sets a robot piece up, hidden, with its rise, wait, animation and direction from robot_pieces. */
uint16_t robot_piece_setup(struct object *object)
{
	uint16_t heading = 0, piece = 0, setup = 0;
	uint16_t rise = 0;

	setup = robot_piece_object_setup_ADDRESS;
	vector_object_setup(object, setup);
	object->flags = 4u;
	object->kind = 0x8Fu;
	piece = robot_pieces_ADDRESS + (int8_t)(((uint32_t)object->parameter << 1) << 1);
	rise = (((uint32_t)ROBOT_PIECE(piece)->rise << 8u) | ROBOT_PIECE(piece)->wait);
	object->z_speed = (object->z_speed & 0xFFu) | ((rise >> 8 & 0xFFu) << 8u);
	object->timer = rise;
	object->animation = ROBOT_PIECE(piece)->animation | 0x80u;
	heading = ((uint32_t)ROBOT_PIECE(piece)->direction << 8) | 0x20u;
	vector_set_speed_by_direction(object, heading);
	object->state++;
	return piece;
}

/* Counts the piece's wait down, then shows it. */
void robot_piece_wait(struct object *object)
{
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->flags = 0x88u;
		object->state++;
	}
}

/* Pulls the piece down; when it lands it bounces once. */
void robot_piece_fall(struct object *object)
{
	uint32_t landed = 0;

	object->z_speed -= 0x40u;
	landed = vector_check_landing(object);
	if (landed)
	{
		object->z_speed = 0x200;
		object->state++;
	}
	robot_piece_bounce_off_walls(object);
}

/* Pulls the bouncing piece down; when it lands it stops and turns into sparks. */
void robot_piece_bounce(struct object *object)
{
	uint32_t landed = 0;
	uint16_t z_speed = 0, falling_z_speed = 0;

	z_speed = object->z_speed;
	falling_z_speed = z_speed - 0x30u;
	object->z_speed = falling_z_speed;
	landed = vector_check_landing(object);
	if (landed == 0u)
	{
		robot_piece_bounce_off_walls(object);
		return;
	}
	object->x_speed = 0;
	object->y_speed = 0;
	object->kind = 4u;
	object->animation = 0x80u;
	object->state++;
	robot_piece_bounce_off_walls(object);
}

/* Turns the piece's speeds back where it meets the stage's edges. */
void robot_piece_bounce_off_walls(struct object *object)
{
	uint32_t no_floor = 0;
	uint16_t floor_cell = 0;

	vector_floor_ahead_x(object, &floor_cell, &no_floor);
	if ((int8_t)(floor_cell >> 8) < 0)
		object->x_speed = 0u - object->x_speed;
	vector_floor_ahead_y(object, &floor_cell, &no_floor);
	if ((int8_t)(floor_cell >> 8) < 0)
		object->y_speed = 0u - object->y_speed;
}

/* When the sparks end, frees the piece's slot; piece 0 becomes the scrap the robot leaves (type F5). */
void robot_piece_burst(struct object *object)
{
	if ((object->animation_flags & 1u) == 0u)
		return;
	if (object->parameter == 0u)
	{
		object->type = -0xB;
		object->state = 0u;
		object->kind = 4u;
		object->animation = 0x20u;
		object->parameter = 0x20u;
		return;
	}
	object->flags = 0u;
}

/* Sets the spark up with the time it lasts from hit_spark_times. */
uint16_t robot_spark_setup(struct object *object)
{
	uint16_t setup = 0, spark_times = 0;

	setup = robot_spark_object_setup_ADDRESS;
	vector_object_setup(object, setup);
	object->flags = 0x40u;
	spark_times = hit_spark_times_ADDRESS;
	object->timer = hit_spark_times[(int8_t)(object->parameter)];
	object->state++;
	return spark_times;
}

/* Counts the spark's time down and frees its slot. */
void robot_spark_fade(struct object *object)
{
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
		object->flags = 0u;
}

/* Sets the robot up with its behaviour robot_behaviour (less vitality with 1 or 3 players), turned to
   its player, fighting at once; sets the stage's part to 1 and starts its music. */
void robot_setup(struct object *object)
{
	uint16_t command = 0, setup = 0;
	struct object *nearest_player = NULL;

	setup = robot_object_setup_ADDRESS;
	vector_object_setup(object, setup);
	if (ram.player_count & 1u)
		object->vitality = 0x30u;
	nearest_player = vector_choose_nearest_player(object);
	vector_measure_target(object, nearest_player);
	object->robot.spare_count = 4u;
	object->robot.flashing = 1u;
	object->behaviour = 0x7B70u;
	object->retarget_time = 0x10u;
	object->attributes = (object->attributes & ~0xFu) | 7u;
	object->parameter = 0u;
	object->state = 2u;
	ram.stage_part = 1u;
	command = 0x9B00u;
	vector_queue_sound_unless_attract(command);
}

/* Plays the robot's wind-up for 64 frames, with a sound. */
void robot_combo_wind_up(struct object *object)
{
	uint16_t command = 0;

	object->animation = 0x8Bu;
	object->timer = 0x40u;
	object->action_step++;
	command = 0x2700u;
	vector_queue_sound(command);
}

/* Counts the wind-up down, then makes the robot hittable. */
void robot_combo_ready(struct object *object)
{
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->flags = 0xC0u;
		object->action_step++;
	}
}

/* Plays the robot's wind-up again for 32 frames, with a sound. */
void robot_combo_pause(struct object *object)
{
	uint16_t command = 0;

	object->animation = 0x8Bu;
	object->timer = 0x20u;
	object->action_step++;
	command = 0x2700u;
	vector_queue_sound(command);
}

/* Turns the robot round. */
void robot_combo_turn(struct object *object)
{
	object->attributes = (object->attributes & 0x7Fu) ^ 0x40u;
	object->animation_flags |= 0x80u;
	object->action_step++;
}

/* Unused: when its animation ends the robot shows again and starts thinking (state 2). */
void unused_robot_fight_at_animation_end(struct object *object)
{
	if ((object->animation_flags & 1u) == 0u)
		return;
	object->attributes &= 0x7Fu;
	object->animation_flags |= 0x80u;
	object->state = 2u;
	object->timer = 0u;
}

/* Starts the robot's blows, turned to its player. */
void robot_punch_start(struct object *object)
{
	face_target(object);
	object->animation = 0x90u;
	object->action_step++;
}

/* On the first marked frame, gives the robot its first attacking hit box. */
void robot_punch_first_hit(struct object *object)
{
	if ((object->animation_flags & 2u) == 0u)
		return;
	object->action_step++;
	leftover_y = robot_punch_first_hit_box_ADDRESS;
	vector_set_hit_box(object);
}

/* Gives the robot back its plain hit box. */
void robot_punch_recover(struct object *object)
{
	leftover_y = robot_body_box_ADDRESS;
	vector_set_hit_box(object);
	object->action_step++;
	robot_punch_second_hit(object);
}

/* On the next marked frame, gives the robot its second attacking hit box. */
void robot_punch_second_hit(struct object *object)
{
	if ((object->animation_flags & 2u) == 0u)
		return;
	object->action_step++;
	leftover_y = robot_punch_second_hit_box_ADDRESS;
	vector_set_hit_box(object);
}

/* Gives the robot back its plain hit box again. */
void robot_punch_recover_again(struct object *object)
{
	leftover_y = robot_body_box_ADDRESS;
	vector_set_hit_box(object);
	object->action_step++;
	robot_attack_end_with_animation(object);
}

/* Ends the robot's action when its animation ends. */
void robot_attack_end_with_animation(struct object *object)
{
	if ((object->animation_flags & 1u) == 0u)
		return;
	robot_attack_end(object);
}

/* Ends the robot's action: hittable again, no longer flashing. */
void robot_attack_end(struct object *object)
{
	object->robot.flashing = 0u;
	object->flags = 0xC0u;
	object->attributes &= 0x7Fu;
	object->animation_flags |= 0x80u;
	object->state = 2u;
	object->timer = 0u;
}

/* Flashes the robot a frame, out of the hits' reach. */
void robot_flash(struct object *object)
{
	object->attributes ^= 0x80u;
	object->animation_flags |= 0x80u;
	object->flags = 0xC4u;
}

/* Starts the robot's shock, turned to its player, stepping forward. */
void robot_advance_shock_start(struct object *object)
{
	face_target(object);
	object->animation = 0x9Du;
	object->x_speed = 0x80;
	if ((object->attributes & 0x40u) != 0u)
		object->x_speed = 0u - object->x_speed;
	object->action_step++;
}

/* On the shock's marked frames puts in its sparks by robot_sparks_by_frame_9d, with the sound at frames
   6 and 0E. */
struct object *robot_advance_shock_sparks(struct object *object, struct object *child)
{
	uint32_t slot_found = 0;
	uint8_t animation_frame = 0;
	uint16_t command = 0, ignored16 = 0, ignored16_2 = 0;
	uint16_t spark_record = 0;

	if ((object->animation_flags & 2u) == 0u)
	{
		if (object->animation_flags & 1u)
			object->action_step++;
		return child;
	}
	animation_frame = object->frame;
	if (animation_frame == 6u || animation_frame == 0xEu)
	{
		command = 0x2300u;
		vector_queue_sound(command);
	}
	spark_record = robot_sparks_by_frame_9d[(int8_t)((uint8_t)((uint32_t)object->frame << 1)) / 2];
	leftover_y = spark_record;
	if ((int16_t)spark_record < 0)
	{
		if (object->animation_flags & 1u)
			object->action_step++;
		return child;
	}
	vector_spawn_child(object, &ignored16, &child, &ignored16_2, &slot_found);
	if (object->animation_flags & 1u)
		object->action_step++;
	return child;
}

/* Turns the robot to its player and starts the shock. */
void robot_shock_92_start(struct object *object)
{
	face_target(object);
	robot_shock_92_begin(object);
}

/* Starts the robot's shock (animation 92). */
void robot_shock_92_begin(struct object *object)
{
	object->animation = 0x92u;
	object->action_step++;
}

/* On the shock's marked frames puts in its sparks by robot_sparks_by_frame_92. */
struct object *robot_shock_92_sparks(struct object *object, struct object *child)
{
	uint32_t slot_found = 0;
	uint16_t command = 0, ignored16 = 0, ignored16_2 = 0;
	uint16_t spark_record = 0;

	if ((object->animation_flags & 2u) == 0u)
	{
		if (object->animation_flags & 1u)
			object->action_step++;
		return child;
	}
	if (object->frame == 6u)
	{
		command = 0x2300u;
		vector_queue_sound(command);
	}
	spark_record = robot_sparks_by_frame_92[(int8_t)((uint8_t)((uint32_t)object->frame << 1)) / 2];
	leftover_y = spark_record;
	if ((int16_t)spark_record < 0)
	{
		if (object->animation_flags & 1u)
			object->action_step++;
		return child;
	}
	vector_spawn_child(object, &ignored16, &child, &ignored16_2, &slot_found);
	if (object->animation_flags & 1u)
		object->action_step++;
	return child;
}

/* Turns the robot to its player and starts the shock. */
void robot_shock_91_start(struct object *object)
{
	face_target(object);
	robot_shock_91_begin(object);
}

/* Starts the robot's shock (animation 91). */
void robot_shock_91_begin(struct object *object)
{
	object->animation = 0x91u;
	object->action_step++;
}

/* On the shock's marked frames puts in its sparks by robot_sparks_by_frame_91. */
uint16_t robot_shock_91_sparks(struct object *object, struct object *child)
{
	uint32_t slot_found = 0;
	uint16_t command = 0, ignored16 = 0, ignored16_2 = 0;
	uint16_t spark_record = 0;

	if ((object->animation_flags & 2u) == 0u)
	{
		if (object->animation_flags & 1u)
			object->action_step++;
		return ADDRESS(child);
	}
	if (object->frame == 6u)
	{
		command = 0x2300u;
		vector_queue_sound(command);
	}
	spark_record = robot_sparks_by_frame_91[(int8_t)((uint8_t)((uint32_t)object->frame << 1)) / 2];
	leftover_y = spark_record;
	if ((int16_t)spark_record >= 0)
		vector_spawn_child(object, &ignored16, &child, &ignored16_2, &slot_found);
	if (object->animation_flags & 1u)
		object->action_step++;
	return ADDRESS(child);
}

/* The robot's own hit reaction (step 4), by its action_step. */
void robot_hit_reaction(struct object *object)
{
	switch ((int8_t)(uint8_t)((uint32_t)object->action_step << 1))
	{
	case 0:
		robot_hit_land(object);
		break;
	case 2:
		robot_hit_strike_back(object);
		break;
	case 4:
		robot_hit_strike_back_recover(object);
		break;
	case 6:
		robot_hit_strike_back_second(object);
		break;
	case 8:
		robot_hit_choose_action(object);
		break;
	case 10:
		robot_break_down(object);
		break;
	case 12:
		robot_explode(object);
		break;
	}
	vector_stop_at_screen_edges(object);
	check_floor(object, 0u);
}

/* Flashes the hit robot with the hit sound until it lands; beaten, it plays its breaking down, otherwise
   it strikes back. */
void robot_hit_land(struct object *object)
{
	uint32_t landed = 0;
	uint16_t command = 0;

	robot_flash(object);
	leftover_y = object->hit_box;
	vector_set_hit_box(object);
	command = 0x6300u;
	vector_queue_sound(command);
	landed = vector_apply_gravity(object);
	if (landed == 0u)
		return;
	object->x_speed = 0;
	object->y_speed = 0;
	if (object->vitality != 0u)
	{
		object->animation = 0x90u;
		object->action_step++;
		return;
	}
	object->animation = 0x88u;
	object->action_step = 5u;
}

/* Flashes the robot while its strike back reaches the first blow. */
void robot_hit_strike_back(struct object *object)
{
	robot_flash(object);
	robot_punch_first_hit(object);
}

/* The robot's strike back: back to its plain hit box. */
void robot_hit_strike_back_recover(struct object *object)
{
	robot_punch_recover(object);
}

/* The robot's strike back: the second blow. */
void robot_hit_strike_back_second(struct object *object)
{
	robot_punch_second_hit(object);
}

/* When the strike back ends, takes the robot's next action and status from robot_actions_after_hit and
   robot_status_after_hit, flashing until it acts. */
void robot_hit_choose_action(struct object *object)
{
	uint8_t hit_index = 0;

	leftover_y = object->hit_box;
	vector_set_hit_box(object);
	if (object->animation_flags & 1u)
	{
		object->flags = 0xC4u;
		object->robot.flashing = 0xC4u;
		object->attributes &= 0x7Fu;
		object->animation_flags |= 0x80u;
		object->robot.hit_round--;
		hit_index = object->robot.hit_round & 7u;
		object->action = robot_actions_after_hit[hit_index];
		object->action_step = 0u;
		object->flags = (uint8_t)(CHILD_OBJECT(robot_piece_children_ADDRESS + hit_index - 0x8u)->dx >> 8u);
		object->state = 3u;
	}
}

/* Flashes the beaten robot until its breaking down ends, then waits 64 frames. */
void robot_break_down(struct object *object)
{
	robot_flash(object);
	if (object->animation_flags & 1u)
	{
		object->timer = 0x40u;
		object->attributes &= 0x7Fu;
		object->animation_flags |= 0x80u;
		object->action_step++;
	}
}

/* Flashes the beaten robot for its wait, then bursts it into pieces and counts it beaten. */
void robot_explode(struct object *object)
{
	uint8_t timer = 0;

	robot_flash(object);
	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
		return;
	robot_put_in_pieces(object);
	object->flags = 0u;
	vector_enemy_score_and_release(object, 0u);
}

/* Puts in the robot's 8 pieces (5280 type 33, states 0-7) with the explosion's sound. */
void robot_put_in_pieces(struct object *object)
{
	struct object *ignored_object = NULL;
	uint32_t slot_found = 0;
	uint16_t child_record = 0, command = 0, ignored16 = 0, ignored16_2 = 0;
	uint8_t pieces_before = 0;

	command = 0x6E00u;
	vector_queue_sound(command);
	ram.robot_pieces_left = 8u;
	child_record = robot_piece_children_ADDRESS;
	do
	{
		leftover_y = child_record;
		vector_spawn_child(object, &child_record, &ignored_object, &ignored16_2, &slot_found);
		if (slot_found == 0u)
			break;
		child_record += 8u;
		pieces_before = ram.robot_pieces_left;
		ram.robot_pieces_left = pieces_before - 1u;
	} while (pieces_before != 1u);
	leftover_y = child_record;
}

/* Starts the robot's launch with a sound. */
void robot_launch_part_start(struct object *object)
{
	uint16_t command = 0;

	object->animation = 0x97u;
	object->action_step++;
	command = 0x2700u;
	vector_queue_sound(command);
}

/* When that animation ends, makes the robot hittable and sends off its part (4D40 type 17), then waits
   128 frames. */
uint16_t robot_launch_part_release(struct object *object, uint16_t steps)
{
	uint32_t child_placed = 0;
	uint16_t child_object = 0;
	struct object *part = OBJECT(0u);

	if ((object->animation_flags & 1u) == 0u)
		return steps;
	object->flags = 0xC0u;
	object->action_step++;
	object->timer = 0x80u;
	leftover_y = robot_launch_part_release_child_ADDRESS;
	child_object = robot_launch_part_release_child_ADDRESS;
	spawn_list_2_child(object, child_object, &part, &child_placed);
	return ADDRESS(part);
}

/* Counts the wait down and goes on with a sound. */
void robot_launch_part_wait(struct object *object)
{
	uint16_t command = 0;
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
		return;
	object->action_step++;
	command = 0x2700u;
	vector_queue_sound(command);
}

/* Sets the launched part up, big, for 32 frames. */
uint16_t robot_part_setup(struct object *object)
{
	uint16_t setup = 0;

	setup = robot_part_object_setup_ADDRESS;
	vector_object_setup(object, setup);
	object->flags = 0x80u;
	object->zoom_x = 0xC0u;
	object->zoom_y = 0xC0u;
	object->timer = 0x20u;
	object->state++;
	return setup;
}

/* Counts down, then sends the part off into the back with a sound. */
void robot_part_launch(struct object *object)
{
	uint16_t command = 0;
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
		return;
	object->animation = 0x99u;
	object->flags = 0x90u;
	object->y_speed = -0x80;
	object->timer = 0x30u;
	object->state++;
	command = 0x2300u;
	vector_queue_sound(command);
}

/* Shrinks the part by robot_part_zooms as it goes, stops it, and frees its slot at the end. */
uint16_t robot_part_fly_away(struct object *object, uint16_t states)
{
	uint8_t zoom = 0;
	uint16_t zooms = 0;
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->flags = 0u;
		return states;
	}
	if (object->timer == 0x1Au)
		object->y_speed = 0;
	object->flags = 0x90u;
	zooms = robot_part_zooms_ADDRESS;
	zoom = robot_part_zooms[(int8_t)(object->timer)];
	object->zoom_x = zoom;
	object->zoom_y = zoom;
	return zooms;
}
