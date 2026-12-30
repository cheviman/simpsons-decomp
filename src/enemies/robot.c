/**
 *    Name:        enemies/robot.c
 *    Description: stage 7's robot (type 30), its actions, its pieces, sparks and launched part
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Sets a robot piece up, hidden, with its rise, wait, animation and direction from robot_pieces. */
void robot_piece_setup(struct object *object)
{
	const struct robot_piece *piece = NULL;

	vector_object_setup(object, robot_piece_object_setup);
	object->flags = OBJECT_HIDDEN;
	object->kind = KIND_ROBOT;
	piece = &robot_pieces[object->parameter];
	object->z_speed = (object->z_speed & 0xFFu) | (piece->rise << 8);
	object->timer = piece->wait;
	object->animation = piece->animation | ANIMATION_RESTART;
	vector_set_speed_by_direction(object, piece->direction, 0x20u);
	object->state++;
}

/* Counts the piece's wait down, then shows it. */
void robot_piece_wait(struct object *object)
{
	if (--object->timer == 0u)
	{
		object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
		object->state++;
	}
}

/* Pulls the piece down; when it lands it bounces once. */
void robot_piece_fall(struct object *object)
{
	object->z_speed -= 0x40u;
	if (vector_check_landing(object))
	{
		object->z_speed = 0x200;
		object->state++;
	}
	robot_piece_bounce_off_walls(object);
}

/* Pulls the bouncing piece down; when it lands it stops and turns into sparks. */
void robot_piece_bounce(struct object *object)
{
	object->z_speed -= 0x30u;
	if (vector_check_landing(object) == 0u)
	{
		robot_piece_bounce_off_walls(object);
		return;
	}
	object->x_speed = 0;
	object->y_speed = 0;
	object->kind = KIND_HIT_SPARKS;
	object->animation = ANIMATION_RESTART;
	object->state++;
	robot_piece_bounce_off_walls(object);
}

/* Turns the piece's speeds back where it meets the stage's edges. */
void robot_piece_bounce_off_walls(struct object *object)
{
	uint8_t floor_cell = 0;
	uint32_t no_floor = 0;

	vector_floor_ahead_x(object, &floor_cell, &no_floor);
	if ((floor_cell & 0x80u) != 0u)
		object->x_speed = -object->x_speed;
	vector_floor_ahead_y(object, &floor_cell, &no_floor);
	if ((floor_cell & 0x80u) != 0u)
		object->y_speed = -object->y_speed;
}

/* When the sparks end, frees the robot piece's slot; the first piece becomes instead the scrap the robot
   leaves. */
void robot_piece_burst(struct object *object)
{
	if ((object->animation_flags & ANIMATION_ENDED) == 0u)
		return;
	if (object->parameter == 0u)
	{
		object->type = -0xB;
		object->state = 0u;
		object->kind = KIND_HIT_SPARKS;
		object->animation = 0x20u;
		object->parameter = 0x20u;
		return;
	}
	object->flags = OBJECT_FREE;
}

/* Sets the spark up with the time it lasts from hit_spark_times. */
void robot_spark_setup(struct object *object)
{
	vector_object_setup(object, robot_spark_object_setup);
	object->flags = OBJECT_HITTABLE;
	object->timer = hit_spark_times[object->parameter];
	object->state++;
}

/* Counts the spark's time down and frees its slot. */
void robot_spark_fade(struct object *object)
{
	if (--object->timer == 0u)
		object->flags = OBJECT_FREE;
}

/* Sets the robot up with its behaviour robot_behaviour (less vitality with 1 or 3 players), turned to
   its player, fighting at once; sets the stage's part to 1 and starts its music. */
void robot_setup(struct object *object)
{
	struct object *nearest_player = NULL;

	vector_object_setup(object, robot_object_setup);
	if (ram.player_count & 1u)
		object->vitality = 0x30u;
	nearest_player = vector_choose_nearest_player(object);
	vector_measure_target(object, nearest_player);
	object->robot.spare_count = 4u;
	object->robot.flashing = 1u;
	object->behaviour = data_place(robot_behaviour);
	object->retarget_time = 0x10u;
	object->attributes = (object->attributes & ~0xFu) | 7u;
	object->parameter = 0u;
	object->state = ENEMY_THINK;
	ram.stage_part = 1u;
	vector_queue_sound_unless_attract(SONG_STAGE_7_ALIENS);
}

/* Plays the robot's wind-up for 64 frames, with a sound. */
void robot_combo_wind_up(struct object *object)
{
	object->animation = ANIMATION_RESTART | 0xBu;
	object->timer = 0x40u;
	object->action_step++;
	vector_queue_sound(SOUND_ROBOT_MOVES);
}

/* Counts the wind-up down, then makes the robot hittable. */
void robot_combo_ready(struct object *object)
{
	if (--object->timer == 0u)
	{
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
		object->action_step++;
	}
}

/* Plays the robot's wind-up again for 32 frames, with a sound. */
void robot_combo_pause(struct object *object)
{
	object->animation = ANIMATION_RESTART | 0xBu;
	object->timer = 0x20u;
	object->action_step++;
	vector_queue_sound(SOUND_ROBOT_MOVES);
}

/* Turns the robot round. */
void robot_combo_turn(struct object *object)
{
	object->attributes = (object->attributes & ~OBJECT_OWN_COLOUR) ^ OBJECT_FACES_LEFT;
	object->animation_flags |= ANIMATION_DRAW_NOW;
	object->action_step++;
}

/* Unused: when its animation ends the robot shows again and starts thinking (state 2). */
void unused_robot_fight_at_animation_end(struct object *object)
{
	if ((object->animation_flags & ANIMATION_ENDED) == 0u)
		return;
	object->attributes &= ~OBJECT_OWN_COLOUR;
	object->animation_flags |= ANIMATION_DRAW_NOW;
	object->state = 2u;
	object->timer = 0u;
}

/* Starts the robot's blows, turned to its player. */
void robot_punch_start(struct object *object)
{
	face_target(object);
	object->animation = ANIMATION_RESTART | 0x10u;
	object->action_step++;
}

/* On the first marked frame, gives the robot its first attacking hit box. */
void robot_punch_first_hit(struct object *object)
{
	if ((object->animation_flags & ANIMATION_MARK) == 0u)
		return;
	object->action_step++;
	vector_set_hit_box(object, robot_punch_first_hit_box);
}

/* Gives the robot back its plain hit box. */
void robot_punch_recover(struct object *object)
{
	vector_set_hit_box(object, robot_body_box);
	object->action_step++;
	robot_punch_second_hit(object);
}

/* On the next marked frame, gives the robot its second attacking hit box. */
void robot_punch_second_hit(struct object *object)
{
	if ((object->animation_flags & ANIMATION_MARK) == 0u)
		return;
	object->action_step++;
	vector_set_hit_box(object, robot_punch_second_hit_box);
}

/* Gives the robot back its plain hit box again. */
void robot_punch_recover_again(struct object *object)
{
	vector_set_hit_box(object, robot_body_box);
	object->action_step++;
	robot_attack_end_with_animation(object);
}

/* Ends the robot's action when its animation ends. */
void robot_attack_end_with_animation(struct object *object)
{
	if ((object->animation_flags & ANIMATION_ENDED) == 0u)
		return;
	robot_attack_end(object);
}

/* Ends the robot's action: hittable again, no longer flashing. */
void robot_attack_end(struct object *object)
{
	object->robot.flashing = 0u;
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	object->attributes &= ~OBJECT_OWN_COLOUR;
	object->animation_flags |= ANIMATION_DRAW_NOW;
	object->state = ENEMY_THINK;
	object->timer = 0u;
}

/* Flashes the robot a frame, out of the hits' reach. */
void robot_flash(struct object *object)
{
	object->attributes ^= OBJECT_OWN_COLOUR;
	object->animation_flags |= ANIMATION_DRAW_NOW;
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_INVULNERABLE;
}

/* Starts the robot's shock, turned to its player, stepping forward. */
void robot_advance_shock_start(struct object *object)
{
	face_target(object);
	object->animation = ANIMATION_RESTART | 0x1Du;
	object->x_speed = 0x80;
	if ((object->attributes & OBJECT_FACES_LEFT) != 0u)
		object->x_speed = -object->x_speed;
	object->action_step++;
}

/* On the advancing shock's marked frames puts in its sparks by robot_advance_shock_sparks_by_frame, with
   a sound on two of them; goes on when the animation ends. */
void robot_advance_shock_sparks(struct object *object)
{
	struct object *child = NULL;
	uint32_t slot_found = 0;
	uint8_t animation_frame = 0;
	uint16_t spark_record = 0;

	if ((object->animation_flags & ANIMATION_MARK) == 0u)
	{
		if (object->animation_flags & ANIMATION_ENDED)
			object->action_step++;
		return;
	}
	animation_frame = object->frame;
	if (animation_frame == 6u || animation_frame == 0xEu)
		vector_queue_sound(SOUND_ROBOT_SPARKS);
	spark_record = robot_advance_shock_sparks_by_frame[object->frame];
	if ((spark_record & 0x8000u) != 0u)
	{
		if (object->animation_flags & ANIMATION_ENDED)
			object->action_step++;
		return;
	}
	vector_spawn_child(object, &child, &slot_found, LIST_OF(ROBOTS_DATA, struct child_object, spark_record));
	if (object->animation_flags & ANIMATION_ENDED)
		object->action_step++;
}

/* Turns the robot to its player and starts the shock. */
void robot_near_shock_start(struct object *object)
{
	face_target(object);
	robot_near_shock_begin(object);
}

/* Starts the robot's shock at close range. */
void robot_near_shock_begin(struct object *object)
{
	object->animation = ANIMATION_RESTART | 0x12u;
	object->action_step++;
}

/* On the shock's marked frames puts in its sparks by robot_near_shock_sparks_by_frame. */
void robot_near_shock_sparks(struct object *object)
{
	struct object *child = NULL;
	uint32_t slot_found = 0;
	uint16_t spark_record = 0;

	if ((object->animation_flags & ANIMATION_MARK) == 0u)
	{
		if (object->animation_flags & ANIMATION_ENDED)
			object->action_step++;
		return;
	}
	if (object->frame == 6u)
		vector_queue_sound(SOUND_ROBOT_SPARKS);
	spark_record = robot_near_shock_sparks_by_frame[object->frame];
	if ((spark_record & 0x8000u) != 0u)
	{
		if (object->animation_flags & ANIMATION_ENDED)
			object->action_step++;
		return;
	}
	vector_spawn_child(object, &child, &slot_found, LIST_OF(ROBOTS_DATA, struct child_object, spark_record));
	if (object->animation_flags & ANIMATION_ENDED)
		object->action_step++;
}

/* Turns the robot to its player and starts the shock. */
void robot_far_shock_start(struct object *object)
{
	face_target(object);
	robot_far_shock_begin(object);
}

/* Starts the robot's shock at long range. */
void robot_far_shock_begin(struct object *object)
{
	object->animation = ANIMATION_RESTART | 0x11u;
	object->action_step++;
}

/* On the shock's marked frames puts in its sparks by robot_far_shock_sparks_by_frame. */
void robot_far_shock_sparks(struct object *object)
{
	struct object *child = NULL;
	uint32_t slot_found = 0;
	uint16_t spark_record = 0;

	if ((object->animation_flags & ANIMATION_MARK) == 0u)
	{
		if (object->animation_flags & ANIMATION_ENDED)
			object->action_step++;
		return;
	}
	if (object->frame == 6u)
		vector_queue_sound(SOUND_ROBOT_SPARKS);
	spark_record = robot_far_shock_sparks_by_frame[object->frame];
	if ((spark_record & 0x8000u) == 0u)
		vector_spawn_child(object, &child, &slot_found, LIST_OF(ROBOTS_DATA, struct child_object, spark_record));
	if (object->animation_flags & ANIMATION_ENDED)
		object->action_step++;
}

/* The robot's own hit reaction (step 4), by its action_step. */
void robot_hit_reaction(struct object *object)
{
	switch (object->action_step & 0x7Fu)
	{
	case ROBOT_HIT_LAND:
		robot_hit_land(object);
		break;
	case ROBOT_HIT_STRIKE_BACK:
		robot_hit_strike_back(object);
		break;
	case ROBOT_HIT_STRIKE_BACK_RECOVER:
		robot_hit_strike_back_recover(object);
		break;
	case ROBOT_HIT_STRIKE_BACK_SECOND:
		robot_hit_strike_back_second(object);
		break;
	case ROBOT_HIT_CHOOSE_ACTION:
		robot_hit_choose_action(object);
		break;
	case ROBOT_BREAK_DOWN:
		robot_break_down(object);
		break;
	case ROBOT_EXPLODE:
		robot_explode(object);
		break;
	}
	vector_stop_at_screen_edges(object);
	check_floor(object);
}

/* Flashes the hit robot with the hit sound until it lands; beaten, it plays its breaking down, otherwise
   it strikes back. */
void robot_hit_land(struct object *object)
{
	robot_flash(object);
	vector_set_hit_box(object, DATA_OF(ROBOTS_DATA, struct hit_box, object->hit_box));
	vector_queue_sound(SOUND_HIT);
	if (vector_apply_gravity(object) == 0u)
		return;
	object->x_speed = 0;
	object->y_speed = 0;
	if (object->vitality != 0u)
	{
		object->animation = ANIMATION_RESTART | 0x10u;
		object->action_step++;
		return;
	}
	object->animation = ANIMATION_RESTART | 8u;
	object->action_step = ROBOT_BREAK_DOWN;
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

	vector_set_hit_box(object, DATA_OF(ROBOTS_DATA, struct hit_box, object->hit_box));
	if (object->animation_flags & ANIMATION_ENDED)
	{
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_INVULNERABLE;
		object->robot.flashing = 0xC4u;
		object->attributes &= ~OBJECT_OWN_COLOUR;
		object->animation_flags |= ANIMATION_DRAW_NOW;
		object->robot.hit_round--;
		hit_index = object->robot.hit_round & 7u;
		object->action = robot_actions_after_hit[hit_index];
		object->action_step = 0u;
		object->flags = robot_status_after_hit[hit_index];
		object->state = ENEMY_ACT;
	}
}

/* Flashes the beaten robot until its breaking down ends, then waits 64 frames. */
void robot_break_down(struct object *object)
{
	robot_flash(object);
	if (object->animation_flags & ANIMATION_ENDED)
	{
		object->timer = 0x40u;
		object->attributes &= ~OBJECT_OWN_COLOUR;
		object->animation_flags |= ANIMATION_DRAW_NOW;
		object->action_step++;
	}
}

/* Flashes the beaten robot for its wait, then bursts it into pieces and counts it beaten. */
void robot_explode(struct object *object)
{
	robot_flash(object);
	if (--object->timer != 0u)
		return;
	robot_put_in_pieces(object);
	object->flags = OBJECT_FREE;
	vector_enemy_score_and_release(object);
}

/* Puts in the 8 pieces of the robot with the explosion's sound and keeps count of them in
   robot_pieces_left. */
void robot_put_in_pieces(struct object *object)
{
	struct object *ignored_object = NULL;
	uint32_t slot_found = 0;
	const struct child_object *child_record = NULL;

	vector_queue_sound(SOUND_BREAKS_IN_PIECES);
	child_record = robot_piece_children;
	for (ram.robot_pieces_left = 8u; ram.robot_pieces_left != 0u; ram.robot_pieces_left--)
	{
		vector_spawn_child(object, &ignored_object, &slot_found, child_record);
		if (slot_found == 0u)
			break;
		child_record++;
	}
}

/* Starts the robot's launch with a sound. */
void robot_launch_part_start(struct object *object)
{
	object->animation = ANIMATION_RESTART | 0x17u;
	object->action_step++;
	vector_queue_sound(SOUND_ROBOT_MOVES);
}

/* When the animation ends, makes the robot hittable, sends off one of its parts and waits 128 frames. */
void robot_launch_part_release(struct object *object)
{
	uint32_t child_placed = 0;
	struct object *part = NULL;

	if ((object->animation_flags & ANIMATION_ENDED) == 0u)
		return;
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	object->action_step++;
	object->timer = 0x80u;
	spawn_list_2_child(object, robot_launch_part_release_child, &part, &child_placed);
}

/* Counts the wait down and goes on with a sound. */
void robot_launch_part_wait(struct object *object)
{
	if (--object->timer != 0u)
		return;
	object->action_step++;
	vector_queue_sound(SOUND_ROBOT_MOVES);
}

/* Sets the launched part up, big, for 32 frames. */
void robot_part_setup(struct object *object)
{
	vector_object_setup(object, robot_part_object_setup);
	object->flags = OBJECT_SHOWN;
	object->zoom_x = 0xC0u;
	object->zoom_y = 0xC0u;
	object->timer = 0x20u;
	object->state++;
}

/* Counts down, then sends the part off into the back with a sound. */
void robot_part_launch(struct object *object)
{
	if (--object->timer != 0u)
		return;
	object->animation = ANIMATION_RESTART | 0x19u;
	object->flags = OBJECT_SHOWN | OBJECT_ZOOMED;
	object->y_speed = -0x80;
	object->timer = 0x30u;
	object->state++;
	vector_queue_sound(SOUND_ROBOT_SPARKS);
}

/* Shrinks the part by robot_part_zooms as it goes, stops it, and frees its slot at the end. */
void robot_part_fly_away(struct object *object)
{
	if (--object->timer == 0u)
	{
		object->flags = OBJECT_FREE;
		return;
	}
	if (object->timer == 0x1Au)
		object->y_speed = 0;
	object->flags = OBJECT_SHOWN | OBJECT_ZOOMED;
	object->zoom_x = robot_part_zooms[object->timer];
	object->zoom_y = object->zoom_x;
}
