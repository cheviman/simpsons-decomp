/**
 *    Name:        bosses/burns_robot.c
 *    Description: Mr. Burns' robot (4F80 type EC, kinds CC-D4): its entrance, its forms and attacks, how each form breaks
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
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
	uint32_t no_floor = 0;
	uint8_t cell = 0;
	uint16_t floor_cell = 0, look_ahead = 0;
	uint16_t lob_frames = 0, new_lob_frames = 0, volley_frames = 0, new_volley_frames = 0, part_frames = 0, new_part_frames = 0, saved_look_ahead = 0, y_speed = 0;

	lob_frames = robot->burns_robot.lob_frames;
	new_lob_frames = lob_frames + 1u;
	robot->burns_robot.lob_frames = new_lob_frames;
	volley_frames = robot->burns_robot.volley_frames;
	new_volley_frames = volley_frames + 1u;
	robot->burns_robot.volley_frames = new_volley_frames;
	part_frames = robot->burns_robot.part_frames;
	new_part_frames = part_frames + 1u;
	robot->burns_robot.part_frames = new_part_frames;
	if (robot->state != 0xF9u)
		burns_robot_check_hit(robot);
	switch (robot->state & 0x7Fu)
	{
	case 0:
		burns_robot_entrance(robot);
		break;
	case 1:
		burns_robot_walk_form_0(robot);
		break;
	case 2:
		burns_robot_walk_form_1(robot);
		break;
	case 3:
	case 4:
	case 5:
		burns_robot_walk_late_forms(robot);
		break;
	case 6:
	case 7:
	case 8:
		burns_robot_swing(robot);
		break;
	case 9:
		burns_robot_volley(robot);
		break;
	case 0xA:
		burns_robot_lunge(robot);
		break;
	case 0xB:
		burns_robot_part_attack(robot);
		break;
	case 0xC:
		burns_robot_lob_bombs(robot);
		break;
	case 0xD:
		burns_robot_gloat(robot);
		break;
	case 0xFAu & 0x7Fu:
		burns_robot_final_defeat(robot);
		break;
	case 0xFBu & 0x7Fu:
		burns_robot_form_3_broken(robot);
		break;
	case 0xFCu & 0x7Fu:
		burns_robot_form_2_broken(robot);
		break;
	case 0xFDu & 0x7Fu:
		burns_robot_form_1_broken(robot);
		break;
	case 0xFEu & 0x7Fu:
		burns_robot_form_0_broken(robot);
		break;
	case 0xFFu & 0x7Fu:
		burns_robot_hurt(robot);
		break;
	}
	if (robot->state == 0u)
		return;
	look_ahead = robot->x_speed;
	if ((int16_t)look_ahead < 0)
		look_ahead -= 0x20u;
	else
		look_ahead += 0x20u;
	ram.floor_probe_dx = look_ahead;
	ram.wall_probe_dx = look_ahead;
	ram.floor_probe_dy = 0;
	floor_cell = floor_at_scratch_offset(robot);
	cell = (uint8_t)(floor_cell >> 8);
	if ((int8_t)cell < 0)
	{
		robot->burns_robot.walk_direction = 0x80u - robot->burns_robot.walk_direction;
		burns_robot_stop(robot);
		return;
	}
	vector_floor_ahead_y(robot, &floor_cell, &no_floor);
	cell = (uint8_t)(floor_cell >> 8);
	if ((int8_t)cell < 0)
	{
		robot->burns_robot.walk_direction = -robot->burns_robot.walk_direction;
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
	robot->burns_robot.walk_direction -= 0x80u;
	burns_robot_stop(robot);
}

/* Its last form broken: drops Maggie's object, walks to it, stops and lets Mr. Burns out, then is gone. */
void burns_robot_final_defeat(struct object *robot)
{
	switch (robot->burns_robot.step & 0x7Fu)
	{
	case 0:
		burns_robot_drop_maggie(robot);
		return;
	case 1:
		burns_robot_walk_to_maggie(robot);
		return;
	case 2:
		burns_robot_stop_at_maggie(robot);
		return;
	case 3:
		burns_robot_let_burns_out(robot);
		return;
	case 4:
		burns_robot_leave(robot);
		return;
	}
}

/* Puts in Maggie's object (5280 type E7) at the stage's x 420 and keeps it; walks 192 frames, then up to
   256 more until there. */
void burns_robot_drop_maggie(struct object *robot)
{
	uint32_t slot_found = 0;
	struct object *maggie_object = OBJECT(0u);
	uint16_t maggie_x = 0, maggie_y = 0;

	robot->animation = 0x84u;
	vector_find_free_slot(1u, &maggie_object, &slot_found);
	maggie_object->type = -0x19;
	maggie_x = 0x420u - ram.camera_x;
	maggie_object->x = maggie_x;
	maggie_y = 0xA8u + ram.camera_y;
	maggie_object->y = maggie_y;
	robot->burns_robot.maggie = ADDRESS(maggie_object);
	robot->burns_robot.wait_frames = 0xC0u;
	robot->burns_robot.walk_frames = 0x100u;
	robot->burns_robot.step++;
}

/* Walks to Maggie's object, staggering; once there (or out of time) sound 6E and the next step. */
void burns_robot_walk_to_maggie(struct object *robot)
{
	uint16_t direction = 0, distance = 0;
	struct object *object = NULL;
	uint16_t walk_frames = 0;

	object = OBJECT(robot->burns_robot.maggie);
	if (robot->burns_robot.wait_frames != 0u)
		robot->burns_robot.wait_frames--;
	else
	{
		walk_frames = robot->burns_robot.walk_frames;
		robot->burns_robot.walk_frames = walk_frames - 1u;
		if (walk_frames == 1u)
		{
			vector_queue_sound(0x6E00u);
			robot->burns_robot.step++;
			return;
		}
		distance = robot->x - object->x;
		if ((int16_t)(distance >> 15 ? 0u - distance : distance) <= 0x20)
		{
			distance = robot->y - object->y;
			if ((int16_t)(distance >> 15 ? 0u - distance : distance) <= 0x20)
			{
				vector_queue_sound(0x6E00u);
				robot->burns_robot.step++;
				return;
			}
		}
	}
	direction = vector_direction_to(robot, object);
	robot->burns_robot.aim = direction >> 8;
	burns_robot_steer(robot);
	ram.stagger_speed = 0x300;
	if ((ram.frame_count & 1u) != 0u)
		ram.stagger_speed = -ram.stagger_speed;
	robot->x_speed += ram.stagger_speed;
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
	uint32_t slot_found = 0;
	struct object *burns_object = OBJECT(0u), *maggie_object = NULL;

	if ((robot->animation_flags & 1u) == 0u)
		return;
	vector_find_free_slot(1u, &burns_object, &slot_found);
	burns_robot_place_part(robot, burns_object, 7u);
	burns_object->flags = 0x80u;
	maggie_object = OBJECT(robot->burns_robot.maggie);
	leftover_y = ADDRESS(maggie_object);
	maggie_object->rescued_maggie.burns = ADDRESS(burns_object);
	burns_object->mr_burns.maggie = ADDRESS(maggie_object);
	robot->kind = 0xD4u;
	robot->animation = 0x89u;
	robot->burns_robot.step++;
}

/* When its animation ends, gives its score and is gone. */
void burns_robot_leave(struct object *robot)
{
	if ((robot->animation_flags & 1u) != 0u)
	{
		robot->points |= 0x81u;
		robot->flags = 0u;
	}
}

/* Form 3 broken: slows, sheds its pieces and goes on as form 4. */
void burns_robot_form_3_broken(struct object *robot)
{
	switch (robot->burns_robot.step & 0x7Fu)
	{
	case 0:
		burns_robot_start_breaking(robot);
		return;
	case 1:
		burns_robot_shed_form_3(robot);
		return;
	}
}

/* At its frame: the next music, pieces 3 and 4 fly off both ways, and it goes on as the next form with
   that form's health, walking at a target. */
void burns_robot_shed_form_3(struct object *robot)
{
	uint8_t health = 0, piece_word_high = 0;
	uint16_t ignored16 = 0, piece_word = 0;
	struct object *box_end = NULL, *piece = NULL;

	if ((robot->animation_flags & 2u) == 0u)
		return;
	ram.boss_arrived++;
	burns_robot_throw_piece(robot, 3u, &piece, &ignored16);
	piece->x_speed = 0x100;
	burns_robot_throw_piece(robot, 0x83u, &piece, &ignored16);
	piece->x_speed = -0x100;
	burns_robot_throw_piece(robot, 4u, &piece, &piece_word);
	piece_word_high = (uint8_t)(piece_word >> 8);
	piece->x = piece_word_high << 8;
	piece->x_speed = 0x100;
	burns_robot_throw_piece(robot, 0x84u, &piece, &ignored16);
	piece->x_speed = -0x100;
	robot->burns_robot.form_extra++;
	health = burns_robot_healths[(int8_t)(robot->burns_robot.form_base + robot->burns_robot.form_extra)];
	robot->vitality = health;
	robot->burns_robot.health_mark = health;
	burns_robot_reset_timers(robot);
	box_end = burns_robot_start_walking(robot);
	burns_robot_choose_target(robot, box_end);
}

/* Throws off piece A of object_1d_parts (in the 5280 list), up at 0500. */
void burns_robot_throw_piece(struct object *robot, uint8_t piece_number, struct object **p_piece, uint16_t *p_piece_number)
{
	uint32_t slot_found = 0;
	struct object *piece = OBJECT(0u);

	vector_find_free_slot(1u, &piece, &slot_found);
	burns_robot_place_part(robot, piece, piece_number);
	piece->flags = 0x88u;
	piece->z_speed = 0x500;
	*p_piece = piece;
	*p_piece_number = 0u;
}

/* Form 2 broken: slows, sheds its pieces and goes on as form 3. */
void burns_robot_form_2_broken(struct object *robot)
{
	switch (robot->burns_robot.step & 0x7Fu)
	{
	case 0:
		burns_robot_start_breaking(robot);
		return;
	case 1:
		burns_robot_shed_form_2(robot);
		return;
	}
}

/* Starts breaking: its breaking look for its form, sound 6E, slowed to a quarter. */
void burns_robot_start_breaking(struct object *robot)
{
	uint8_t look = 0;

	look = 0xAu + robot->burns_robot.form_base + robot->burns_robot.form_extra;
	burns_robot_set_look(robot, look);
	vector_queue_sound(0x6E00u);
	burns_robot_slow_down(robot);
	robot->burns_robot.step++;
}

/* At its frame: pieces 2 fly off, and it goes on as the next form with that form's health, walking at a
   target. */
void burns_robot_shed_form_2(struct object *robot)
{
	uint8_t health = 0;
	struct object *box_end = NULL, *piece = NULL;
	uint8_t shed_frame = 0;
	uint16_t robot_x = 0, piece_x = 0;

	shed_frame = robot->animation_flags & 2u;
	if (shed_frame == 0u)
		return;
	piece = burns_robot_throw_piece_2(robot, shed_frame);
	robot_x = robot->x;
	piece_x = robot_x + 0x20u;
	piece->x = piece_x;
	piece->x_speed = 0x80;
	piece = burns_robot_throw_piece_2(robot, 0x82u);
	piece->x_speed = -0x100;
	piece = burns_robot_throw_piece_2(robot, 2u);
	piece->x_speed = 0x100;
	robot->burns_robot.form_extra++;
	health = burns_robot_healths[(int8_t)(robot->burns_robot.form_base + robot->burns_robot.form_extra)];
	robot->vitality = health;
	robot->burns_robot.health_mark = health;
	burns_robot_reset_timers(robot);
	box_end = burns_robot_start_walking(robot);
	burns_robot_choose_target(robot, box_end);
}

/* Throws off piece A, up at 0500 (as burns_robot_throw_piece). */
struct object *burns_robot_throw_piece_2(struct object *robot, uint8_t piece_number)
{
	uint32_t slot_found = 0;
	struct object *piece = OBJECT(0u);

	vector_find_free_slot(1u, &piece, &slot_found);
	burns_robot_place_part(robot, piece, piece_number);
	piece->flags = 0x88u;
	piece->z_speed = 0x500;
	return piece;
}

/* Form 1 broken: shakes, sheds its pieces, falls, lies, and gets up as form 2. */
void burns_robot_form_1_broken(struct object *robot)
{
	switch (robot->burns_robot.step & 0x7Fu)
	{
	case 0:
		burns_robot_broken_shake(robot);
		return;
	case 1:
		burns_robot_broken_cry(robot);
		return;
	case 2:
		burns_robot_shed_form_1(robot);
		return;
	case 3:
		burns_robot_fall_down(robot);
		return;
	case 4:
		burns_robot_lie_broken(robot);
		return;
	case 5:
		burns_robot_rise_as_next_form(robot);
		return;
	case 6:
		burns_robot_start_form(robot);
		return;
	}
}

/* At its frame: stops, rises 32, throws off pieces 1 both ways, and takes its falling look. */
void burns_robot_shed_form_1(struct object *robot)
{
	struct object *piece = NULL;
	uint16_t z = 0, raised_z = 0;

	if ((robot->animation_flags & 2u) == 0u)
	{
		robot->x_speed = 0x300;
		if ((ram.frame_count & 1u) != 0u)
			robot->x_speed = -robot->x_speed;
		return;
	}
	robot->x_speed = 0;
	z = robot->z;
	raised_z = z + 0x20u;
	robot->z = raised_z;
	piece = burns_robot_throw_piece_3(robot, 0x81u);
	piece->x_speed = 0x100;
	piece->y_speed = -0x40;
	piece->z_speed = 0x500;
	piece = burns_robot_throw_piece_3(robot, 1u);
	piece->x_speed = -0x100;
	piece->y_speed = -0x20;
	piece->z_speed = 0x300;
	burns_robot_set_look(robot, 0x14u);
	robot->burns_robot.step++;
}

/* Puts in piece A, shown. */
struct object *burns_robot_throw_piece_3(struct object *robot, uint8_t piece_number)
{
	uint32_t slot_found = 0;
	struct object *piece = OBJECT(0u);

	vector_find_free_slot(1u, &piece, &slot_found);
	burns_robot_place_part(robot, piece, piece_number);
	piece->flags = 0x80u;
	return piece;
}

/* Form 0 broken: shakes, sheds its pieces, falls, lies, and gets up as form 1. */
void burns_robot_form_0_broken(struct object *robot)
{
	switch (robot->burns_robot.step & 0x7Fu)
	{
	case 0:
		burns_robot_broken_shake(robot);
		return;
	case 1:
		burns_robot_broken_cry(robot);
		return;
	case 2:
		burns_robot_shed_form_0(robot);
		return;
	case 3:
		burns_robot_fall_down(robot);
		return;
	case 4:
		burns_robot_lie_broken(robot);
		return;
	case 5:
		burns_robot_rise_as_next_form(robot);
		return;
	case 6:
		burns_robot_start_form(robot);
		return;
	}
}

/* Shakes in its form's look for 64 frames. */
void burns_robot_broken_shake(struct object *robot)
{
	uint8_t look = 0;

	look = robot->burns_robot.form_base + robot->burns_robot.form_extra;
	burns_robot_set_look(robot, look);
	robot->burns_robot.wait_frames = 0x40u;
	robot->burns_robot.step++;
	robot->x_speed = 0x300;
	if ((ram.frame_count & 1u) != 0u)
		robot->x_speed = -robot->x_speed;
}

/* After the shaking: the next music (but in form 1), sound 6E, its breaking look. */
void burns_robot_broken_cry(struct object *robot)
{
	uint8_t look = 0;
	uint8_t wait_frames = 0;

	wait_frames = robot->burns_robot.wait_frames;
	robot->burns_robot.wait_frames = wait_frames - 1u;
	if (wait_frames != 1u)
	{
		robot->x_speed = 0x300;
		if ((ram.frame_count & 1u) != 0u)
			robot->x_speed = -robot->x_speed;
		return;
	}
	if (robot->burns_robot.form_base != 1u)
		ram.boss_arrived++;
	vector_queue_sound(0x6E00u);
	look = 0xAu + robot->burns_robot.form_base + robot->burns_robot.form_extra;
	burns_robot_set_look(robot, look);
	robot->burns_robot.step++;
}

/* At its frame: stops, rises 32, throws off pieces 0 both ways, and takes its falling look. */
void burns_robot_shed_form_0(struct object *robot)
{
	struct object *piece = NULL;
	uint16_t z = 0, raised_z = 0;

	if ((robot->animation_flags & 2u) == 0u)
	{
		robot->x_speed = 0x300;
		if ((ram.frame_count & 1u) != 0u)
			robot->x_speed = -robot->x_speed;
		return;
	}
	robot->x_speed = 0;
	z = robot->z;
	raised_z = z + 0x20u;
	robot->z = raised_z;
	piece = burns_robot_throw_piece_4(robot, 0u);
	piece->x_speed = 0x100;
	piece = burns_robot_throw_piece_4(robot, 0x80u);
	piece->x_speed = -0x100;
	burns_robot_set_look(robot, 0x14u);
	robot->burns_robot.step++;
}

/* Falls to the floor, then lies 128 frames. */
void burns_robot_fall_down(struct object *robot)
{
	uint32_t landed = 0;

	landed = vector_apply_gravity(robot);
	if (landed)
	{
		robot->burns_robot.wait_frames = 0x80u;
		robot->burns_robot.step++;
	}
}

/* Lying broken: the next music (but in form 1), then its lying look. */
void burns_robot_lie_broken(struct object *robot)
{
	uint8_t look = 0;
	uint8_t wait_frames = 0;

	wait_frames = robot->burns_robot.wait_frames;
	robot->burns_robot.wait_frames = wait_frames - 1u;
	if (wait_frames != 1u)
		return;
	if (robot->burns_robot.form_base != 1u)
		ram.boss_arrived++;
	look = 0x15u + robot->burns_robot.form_base + robot->burns_robot.form_extra;
	burns_robot_set_look(robot, look);
	robot->burns_robot.step++;
}

/* When its animation ends, rises as its next form (field 30 one more), with Mr. Burns' voice (3F35). */
void burns_robot_rise_as_next_form(struct object *robot)
{
	uint8_t form_base = 0;

	if ((robot->animation_flags & 1u) == 0u)
		return;
	robot->burns_robot.form_base++;
	form_base = robot->burns_robot.form_base;
	burns_robot_set_look(robot, form_base);
	vector_queue_sound(0x3F35u);
	robot->burns_robot.wait_frames = 0x40u;
	robot->burns_robot.step++;
}

/* After 64 frames: its new form's health, its timers back to 0, walking at a target. */
void burns_robot_start_form(struct object *robot)
{
	uint8_t health = 0;
	struct object *box_end = NULL;
	uint8_t wait_frames = 0;

	wait_frames = robot->burns_robot.wait_frames;
	robot->burns_robot.wait_frames = wait_frames - 1u;
	if (wait_frames != 1u)
		return;
	health = burns_robot_healths[(int8_t)(robot->burns_robot.form_base + robot->burns_robot.form_extra)];
	robot->vitality = health;
	robot->burns_robot.health_mark = health;
	burns_robot_reset_timers(robot);
	box_end = burns_robot_start_walking(robot);
	burns_robot_choose_target(robot, box_end);
}

/* Throws off piece A, up at 0500 (as burns_robot_throw_piece). */
struct object *burns_robot_throw_piece_4(struct object *robot, uint8_t piece_number)
{
	uint32_t slot_found = 0;
	struct object *piece = OBJECT(0u);

	vector_find_free_slot(1u, &piece, &slot_found);
	burns_robot_place_part(robot, piece, piece_number);
	piece->flags = 0x88u;
	piece->z_speed = 0x500;
	return piece;
}

/* Hurt by a blow: flashes and reels for 16 frames. */
void burns_robot_hurt(struct object *robot)
{
	switch (robot->burns_robot.step & 0x7Fu)
	{
	case 0:
		burns_robot_hurt_flash(robot, burns_robot_hurt_actions_ADDRESS);
		return;
	case 1:
		burns_robot_hurt_end(robot);
		return;
	}
}

/* Flashes its palette and takes its hurt look for 16 frames. */
void burns_robot_hurt_flash(struct object *robot, uint16_t palette_job)
{
	uint8_t look = 0;

	ram.palette_request_kind = 2u;
	vector_palette_request(palette_job, 0x3Fu);
	look = 0x17u + robot->burns_robot.form_base + robot->burns_robot.form_extra;
	burns_robot_set_look(robot, look);
	robot->burns_robot.wait_frames = 0x10u;
	robot->burns_robot.step++;
}

/* When the 16 frames are up, walks at a target again. */
void burns_robot_hurt_end(struct object *robot)
{
	struct object *box_end = NULL;
	uint8_t wait_frames = 0;

	wait_frames = robot->burns_robot.wait_frames;
	robot->burns_robot.wait_frames = wait_frames - 1u;
	if (wait_frames != 1u)
		return;
	box_end = burns_robot_start_walking(robot);
	burns_robot_choose_target(robot, box_end);
}

/* Its entrance, step by step until it can be fought. */
void burns_robot_entrance(struct object *robot)
{
	switch (robot->burns_robot.step & 0x7Fu)
	{
	case 0:
		burns_robot_place(robot);
		return;
	case 1:
		burns_robot_wait_for_story(robot);
		return;
	case 2:
		burns_robot_appear(robot);
		return;
	case 3:
		burns_robot_step_up(robot);
		return;
	case 4:
		burns_robot_speak(robot);
		return;
	case 5:
		burns_robot_toss_part(robot);
		return;
	case 6:
		burns_robot_start_fight(robot);
		return;
	case 7:
		burns_robot_ready(robot);
		return;
	}
}

/* Puts the robot at the stage's x 420 with health A0, and keeps it in 1854. */
void burns_robot_place(struct object *robot)
{
	uint16_t robot_x = 0, robot_y = 0;

	ram.stage_kept_object_2 = ADDRESS(robot);
	robot->shadow_player = 1u;
	robot_x = 0x420u - ram.camera_x;
	robot->x = robot_x;
	robot_y = 0xE8u + ram.camera_y;
	robot->y = robot_y;
	robot->vitality = 0xA0u;
	robot->burns_robot.health_mark = 0xA0u;
	robot->burns_robot.step++;
}

/* Waits until the story after stage 8's first boss is over (direct page 81). */
void burns_robot_wait_for_story(struct object *robot)
{
	if (ram.stage_cue != 0u)
	{
		robot->burns_robot.wait_frames = 0x20u;
		robot->burns_robot.step++;
	}
}

/* After 32 frames shows itself (look 32), harmless. */
void burns_robot_appear(struct object *robot)
{
	uint8_t wait_frames = 0;

	wait_frames = robot->burns_robot.wait_frames;
	robot->burns_robot.wait_frames = wait_frames - 1u;
	if (wait_frames != 1u)
		return;
	robot->flags = 0x80u;
	burns_robot_set_look(robot, 0x32u);
	burns_robot_set_box(robot, 0u);
	robot->burns_robot.step++;
}

/* Steps 16 up the screen and waits 64 frames. */
void burns_robot_step_up(struct object *robot)
{
	uint16_t robot_y = 0, raised_y = 0;

	if ((robot->animation_flags & 1u) == 0u)
	{
		robot_y = robot->y;
		raised_y = robot_y - 0x10u;
		robot->y = raised_y;
		robot->burns_robot.wait_frames = 0x40u;
		robot->burns_robot.step++;
	}
}

/* Mr. Burns speaks: a speech balloon (4D40 type 29, kind B0 animation 83) on the robot and his voice
   (3F36). */
void burns_robot_speak(struct object *robot)
{
	uint32_t slot_found = 0;
	struct object *balloon = OBJECT(0u);
	uint8_t wait_frames = 0;

	wait_frames = robot->burns_robot.wait_frames;
	robot->burns_robot.wait_frames = wait_frames - 1u;
	if (wait_frames != 1u)
		return;
	vector_find_free_slot(2u, &balloon, &slot_found);
	if (slot_found)
	{
		balloon->type = 0x29;
		balloon->kind = 0xB0u;
		balloon->animation = 0x83u;
		balloon->action = 0x80u;
		balloon->action_step = (uint8_t)(ADDRESS(robot) >> 8);
		balloon->behaviour = (balloon->behaviour & 0xFFu) | ((ADDRESS(robot) & 0xFFu) << 8);
	}
	vector_queue_sound(0x3F36u);
	burns_robot_set_look(robot, 0x33u);
	robot->burns_robot.step++;
}

/* At its frame tosses away a part (object_1d_parts 8, 5280 type E4) at full size, with sound 0301. */
void burns_robot_toss_part(struct object *robot)
{
	uint32_t slot_found = 0;
	struct object *part = OBJECT(0u);

	if ((robot->animation_flags & 2u) == 0u)
		return;
	vector_find_free_slot(1u, &part, &slot_found);
	if (slot_found)
	{
		burns_robot_place_part(robot, part, 8u);
		part->flags = 0x80u;
		part->zoom_x = 0x40u;
		part->zoom_y = 0x40u;
		robot->burns_robot.wait_frames = 0x40u;
		vector_queue_sound(0x301u);
	}
	robot->burns_robot.step++;
}

/* After 64 frames: sound 14, the scene's next music, its fighting look, and the step moves on. */
void burns_robot_start_fight(struct object *robot)
{
	uint8_t look_kind = 0;
	uint16_t look_word = 0;
	uint8_t wait_frames = 0;
	uint32_t step_subphase_halfword = 0;

	wait_frames = robot->burns_robot.wait_frames;
	robot->burns_robot.wait_frames = wait_frames - 1u;
	if (wait_frames != 1u)
		return;
	vector_queue_sound(0x1400u);
	ram.boss_arrived = 1u;
	look_word = burns_robot_set_look(robot, 0x34u);
	look_kind = (uint8_t)(look_word >> 8);
	robot->burns_robot.step++;
	ram.step_phase++;
	step_subphase_halfword = (look_kind << 8) | (look_word & 0xFFu);
	ram.step_subphase = (uint8_t)(step_subphase_halfword >> 8);
	ram.step_countdown = (uint8_t)step_subphase_halfword;
}

/* When its animation ends it can be hit and starts walking (handler 01). */
void burns_robot_ready(struct object *robot)
{
	if ((robot->animation_flags & 1u) == 0u)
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
	uint8_t look = 0;
	struct object *target = OBJECT(0u);

	burns_robot_decide_form_0(robot, &target, &action_started);
	if (action_started)
		return;
	action_started = burns_robot_choose_target(robot, target);
	if (action_started)
		return;
	if (robot->animation != 4u)
	{
		look = 5u + robot->burns_robot.form_base;
		burns_robot_set_look(robot, look);
	}
	burns_robot_aim_at_target(robot);
	robot->burns_robot.walk_direction = robot->burns_robot.aim;
	burns_robot_walk(robot);
	if ((robot->animation_flags & 2u) != 0u)
		vector_queue_sound(0x5A00u);
}

/* Form 1 walking at its target, turning a step at a time, sound 13 every 64 frames, attacking when it
   can. */
void burns_robot_walk_form_1(struct object *robot)
{
	uint32_t aim_below = 0, action_started = 0;
	uint8_t aim = 0, look = 0, turn = 0;
	struct object *target = OBJECT(0u);
	uint8_t walk_direction = 0;

	burns_robot_decide_form_1(robot, &target, &action_started);
	if (action_started)
		return;
	action_started = burns_robot_choose_target(robot, target);
	if (action_started)
		return;
	if ((ram.frame_count & 0x3Fu) == 0u)
		vector_queue_sound(0x1300u);
	if (robot->animation != 0u)
	{
		look = 5u + robot->burns_robot.form_base;
		burns_robot_set_look(robot, look);
	}
	burns_robot_aim_at_target(robot);
	turn = 1u;
	aim = robot->burns_robot.aim;
	walk_direction = robot->burns_robot.walk_direction;
	aim_below = (uint8_t)(aim - walk_direction) >> 7;
	if (aim == walk_direction)
	{
		burns_robot_walk(robot);
		return;
	}
	if (aim_below)
		turn = -turn;
	robot->burns_robot.walk_direction += turn;
	burns_robot_walk(robot);
}

/* Forms 2-4 walking at their target, turning 3 steps at a time, attacking when they can. */
void burns_robot_walk_late_forms(struct object *robot)
{
	uint32_t action_started = 0;
	uint8_t look = 0;
	struct object *target = OBJECT(0u);

	burns_robot_decide_late_forms(robot, &target, &action_started);
	if (action_started)
		return;
	action_started = burns_robot_choose_target(robot, target);
	if (action_started)
		return;
	if (robot->animation != 1u)
	{
		look = 5u + robot->burns_robot.form_base + robot->burns_robot.form_extra;
		burns_robot_set_look(robot, look);
	}
	burns_robot_aim_at_target(robot);
	burns_robot_steer(robot);
}

/* Turns its walking direction up to 3 steps toward its aim and walks that way. */
void burns_robot_steer(struct object *robot)
{
	uint32_t aim_below = 0;
	uint8_t aim = 0, turn = 0;
	uint8_t walk_direction = 0;

	turn = 3u;
	aim = robot->burns_robot.aim;
	walk_direction = robot->burns_robot.walk_direction;
	aim_below = (uint8_t)(aim - walk_direction) >> 7;
	if (aim == walk_direction)
	{
		burns_robot_walk(robot);
		return;
	}
	if (aim_below)
		turn = -turn;
	robot->burns_robot.walk_direction += turn;
	burns_robot_walk(robot);
}

/* A swing (forms 0 and 1, and form 2's other attack): stops, winds up, hits at its frames, walks on. */
void burns_robot_swing(struct object *robot)
{
	switch (robot->burns_robot.step & 0x7Fu)
	{
	case 0:
		burns_robot_stop_and_wind_up(robot);
		return;
	case 1:
		burns_robot_swing_hit(robot);
		return;
	case 2:
		burns_robot_walk_on(robot);
		return;
	}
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
	uint8_t look = 0;

	if (robot->burns_robot.wait_frames != 0u)
	{
		robot->burns_robot.wait_frames--;
		return;
	}
	vector_queue_sound(0x7D00u);
	robot->flags |= 4u;
	look = ((uint32_t)(robot->burns_robot.form_base + robot->burns_robot.form_extra) << 1) + 0x26u + robot->burns_robot.attack_choice;
	burns_robot_set_look(robot, look);
	robot->burns_robot.step++;
}

/* Hits with its attack's box at the animation's hit frames, none between; the next step when the
   animation ends. */
void burns_robot_swing_hit(struct object *robot)
{
	uint8_t box = 0;

	if ((robot->animation_flags & 1u) != 0u)
	{
		robot->burns_robot.step++;
		return;
	}
	box = 0u;
	if ((robot->animation_flags & 2u) != 0u)
		box = ((uint32_t)(robot->burns_robot.form_base + robot->burns_robot.form_extra) << 1) + robot->burns_robot.attack_choice + 3u;
	burns_robot_set_box(robot, box);
}

/* Walks at a target again. */
void burns_robot_walk_on(struct object *robot)
{
	struct object *box_end = NULL;

	box_end = burns_robot_start_walking(robot);
	burns_robot_choose_target(robot, box_end);
}

/* A volley of shots (form 1's second attack): winds up, fires shot after shot, walks on. */
void burns_robot_volley(struct object *robot)
{
	switch (robot->burns_robot.step & 0x7Fu)
	{
	case 0:
		burns_robot_stop_and_wind_up(robot);
		return;
	case 1:
		burns_robot_fire_shot(robot);
		return;
	case 2:
		burns_robot_volley_next(robot);
		return;
	case 3:
		burns_robot_volley_end(robot);
		return;
	}
}

/* At its frame fires a shot (4D40 type 25) at x speed 0500 the way it faces, sound 1D. */
void burns_robot_fire_shot(struct object *robot)
{
	uint32_t slot_found = 0;
	uint8_t facing = 0, turned_part = 0;
	struct object *shot = OBJECT(0u);
	uint16_t shot_x_speed = 0;

	if ((robot->animation_flags & 2u) == 0u)
		return;
	vector_find_free_slot(2u, &shot, &slot_found);
	if (slot_found == 0u)
	{
		burns_robot_start_walking(robot);
		return;
	}
	shot->flags = 0x88u;
	shot->action_step = 0x10u;
	ram.shot_speed = 0x500;
	turned_part = 5u;
	facing = robot->attributes & 0x40u;
	shot->attributes = facing;
	if (facing != 0u)
	{
		turned_part -= 0x80u;
		ram.shot_speed = -ram.shot_speed;
	}
	turned_part |= 5u;
	burns_robot_place_part(robot, shot, turned_part);
	vector_queue_sound(0x1D00u);
	shot_x_speed = ram.shot_speed;
	shot->x_speed = shot_x_speed;
	burns_robot_set_box(shot, 0xFu);
	robot->action++;
}

/* When the animation ends: another shot until burns_robot_volleys_by_players are fired, then the
   volley's end. */
void burns_robot_volley_next(struct object *robot)
{
	uint8_t players_index = 0;

	if ((robot->animation_flags & 1u) == 0u)
		return;
	players_index = ram.player_count - 1u;
	robot->burns_robot.shots_fired++;
	if (robot->burns_robot.shots_fired < burns_robot_volleys_by_players[(int8_t)players_index])
	{
		robot->animation = 0x8Eu;
		robot->burns_robot.step--;
		return;
	}
	robot->animation = 0x8Cu;
	robot->burns_robot.step++;
}

/* When the animation ends, walks at a target again. */
void burns_robot_volley_end(struct object *robot)
{
	struct object *box_end = NULL;

	if ((robot->animation_flags & 1u) == 0u)
		return;
	box_end = burns_robot_start_walking(robot);
	burns_robot_choose_target(robot, box_end);
}

/* A lunge (form 2's first attack): slows, winds up, hits, walks on. */
void burns_robot_lunge(struct object *robot)
{
	switch (robot->burns_robot.step & 0x7Fu)
	{
	case 0:
		burns_robot_slow_down_step(robot);
		return;
	case 1:
		burns_robot_wind_up(robot);
		return;
	case 2:
		burns_robot_swing_hit(robot);
		return;
	case 3:
		burns_robot_walk_on(robot);
		return;
	}
}

/* Slows to a quarter of its speed, then the next step. */
void burns_robot_slow_down_step(struct object *robot)
{
	burns_robot_slow_down(robot);
	robot->burns_robot.step++;
}

/* Its held part (forms 2 and 3): raises it, holds it out in front for 64 frames while it walks, then
   walks on. */
void burns_robot_part_attack(struct object *robot)
{
	switch (robot->burns_robot.step & 0x7Fu)
	{
	case 0:
		burns_robot_part_attack_start(robot);
		break;
	case 1:
		burns_robot_part_attack_raise(robot);
		break;
	case 2:
		burns_robot_part_attack_hold(robot);
		break;
	case 3:
		burns_robot_part_attack_carry(robot);
		break;
	}
	burns_robot_aim_at_target(robot);
	burns_robot_steer(robot);
}

/* Takes its look for the held part's attack by form. */
void burns_robot_part_attack_start(struct object *robot)
{
	uint8_t look = 0;

	look = ((uint32_t)(robot->burns_robot.form_base + robot->burns_robot.form_extra) << 1) + 0x27u;
	burns_robot_set_look(robot, look);
	robot->burns_robot.wait_frames = 0x20u;
	robot->burns_robot.step++;
}

/* When its animation ends, sound 11 and its holding look. */
void burns_robot_part_attack_raise(struct object *robot)
{
	uint8_t look = 0;

	if ((robot->animation_flags & 1u) == 0u)
		return;
	vector_queue_sound(0x1100u);
	look = 0x30u + robot->burns_robot.form_extra;
	burns_robot_set_look(robot, look);
	robot->burns_robot.step++;
}

/* At its frame holds out its part (4F80 type EA) in front of it, harmful, for 64 frames. */
void burns_robot_part_attack_hold(struct object *robot)
{
	uint32_t slot_found = 0;
	uint8_t turned_part = 0;
	struct object *held_object = OBJECT(0u);

	if ((robot->animation_flags & 2u) == 0u)
		return;
	robot->flags &= ~4u;
	vector_find_free_slot(0u, &held_object, &slot_found);
	if (slot_found == 0u)
	{
		held_object->flags = 0xC0u;
		held_object->burns_held_part.robot = ADDRESS(robot);
		robot->burns_robot.held_part = ADDRESS(held_object);
		burns_robot_set_box(held_object, 0x10u);
		robot->burns_robot.wait_frames = 0x40u;
		robot->burns_robot.holding_part = 1u;
		robot->burns_robot.step++;
		return;
	}
	turned_part = 0xEu;
	if ((robot->attributes & 0x40u) != 0u)
		turned_part -= 0x80u;
	burns_robot_place_part(robot, held_object, turned_part);
	held_object->flags = 0xC0u;
	held_object->burns_held_part.robot = ADDRESS(robot);
	robot->burns_robot.held_part = ADDRESS(held_object);
	burns_robot_set_box(held_object, 0x10u);
	robot->burns_robot.wait_frames = 0x40u;
	robot->burns_robot.holding_part = 1u;
	robot->burns_robot.step++;
}

/* Carries the held part along with its speeds; when the 64 frames are up lets go of it and walks at a
   target. */
void burns_robot_part_attack_carry(struct object *robot)
{
	struct object *box_end = NULL, *part = NULL;
	uint8_t wait_frames = 0;

	part = OBJECT(robot->burns_robot.held_part);
	part->x_speed = robot->x_speed;
	part->y_speed = robot->y_speed;
	wait_frames = robot->burns_robot.wait_frames;
	robot->burns_robot.wait_frames = wait_frames - 1u;
	if (wait_frames != 1u)
		return;
	robot->burns_robot.holding_part = 0u;
	box_end = burns_robot_start_walking(robot);
	burns_robot_choose_target(robot, box_end);
}

/* Lobs bombs (the tables' shots: 4D40 type 26): aims, throws, recovers; form 4 throws three. */
void burns_robot_lob_bombs(struct object *robot)
{
	switch (robot->burns_robot.step & 0x7Fu)
	{
	case 0:
		burns_robot_lob_aim(robot);
		return;
	case 1:
		burns_robot_lob_throw(robot);
		return;
	case 2:
		burns_robot_lob_recover(robot);
		return;
	case 3:
		burns_robot_lob_end(robot);
		return;
	}
}

/* Takes its throwing look by form, slowing (forms 2-4) or stopping. */
void burns_robot_lob_aim(struct object *robot)
{
	uint8_t look = 0;

	look = ((uint32_t)(robot->burns_robot.form_base + robot->burns_robot.form_extra) << 1) + 0x1Cu;
	burns_robot_set_look(robot, look);
	robot->burns_robot.step++;
	if (robot->burns_robot.form_base == 2u)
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
	uint8_t facing = 0, turned_part = 0;
	struct object *bomb = OBJECT(0u);
	uint16_t lob_x_speed = 0, lob_y_speed = 0;

	if ((robot->animation_flags & 2u) == 0u)
		return;
	vector_find_free_slot(2u, &bomb, &slot_found);
	if (slot_found == 0u)
	{
		robot->burns_robot.step++;
		return;
	}
	bomb->flags = 0xC8u;
	ram.lob_speed = 0x200;
	turned_part = 9u;
	facing = robot->attributes & 0x40u;
	bomb->attributes = facing;
	if (facing != 0u)
	{
		turned_part -= 0x80u;
		ram.lob_speed = -ram.lob_speed;
	}
	turned_part = turned_part + robot->burns_robot.form_base + robot->burns_robot.form_extra;
	burns_robot_place_part(robot, bomb, turned_part);
	lob_x_speed = ram.lob_speed;
	bomb->x_speed = lob_x_speed;
	leftover_y = burns_robot_shot_y_speeds_ADDRESS;
	lob_y_speed = burns_robot_shot_y_speeds[(int8_t)(robot->burns_robot.bombs_lobbed << 1) / 2];
	bomb->y_speed = lob_y_speed;
	robot->burns_robot.step++;
}

/* When its animation ends, its look after the throw. */
void burns_robot_lob_recover(struct object *robot)
{
	uint8_t look = 0;

	if ((robot->animation_flags & 1u) == 0u)
		return;
	look = ((uint32_t)(robot->burns_robot.form_base + robot->burns_robot.form_extra) << 1) + 0x1Du;
	burns_robot_set_look(robot, look);
	robot->burns_robot.step++;
}

/* When its animation ends, form 4 throws again up to three bombs; then walks at a target. */
void burns_robot_lob_end(struct object *robot)
{
	struct object *box_end = NULL;

	if ((robot->animation_flags & 1u) == 0u)
		return;
	if ((uint8_t)(robot->burns_robot.form_base + robot->burns_robot.form_extra) == 4u)
	{
		robot->burns_robot.bombs_lobbed++;
		if ((int8_t)robot->burns_robot.bombs_lobbed < 3)
		{
			robot->burns_robot.step = 0u;
			return;
		}
	}
	box_end = burns_robot_start_walking(robot);
	burns_robot_choose_target(robot, box_end);
}

/* Gloating with no target (a player down or none to go for): waits for a player, then walks on. */
void burns_robot_gloat(struct object *robot)
{
	switch (robot->burns_robot.step & 0x7Fu)
	{
	case 0:
		burns_robot_gloat_until_player(robot);
		return;
	case 1:
		burns_robot_gloat_end(robot);
		return;
	}
}

/* Stands (but in forms 2-4) until there is a player to go for, then can be hit again and waits 32
   frames. */
void burns_robot_gloat_until_player(struct object *robot)
{
	struct object *ignored_object = NULL;
	uint32_t player_found = 0;
	uint16_t ignored16 = 0, ignored16_2 = 0;

	if (robot->burns_robot.form_base != 2u)
		burns_robot_stop(robot);
	find_nearest_player(robot, &ignored_object, &ignored16_2, &player_found);
	if (player_found)
	{
		robot->flags |= 0x40u;
		robot->burns_robot.wait_frames = 0x20u;
		robot->burns_robot.step++;
	}
}

/* After 32 frames walks at a target. */
void burns_robot_gloat_end(struct object *robot)
{
	struct object *box_end = NULL;
	uint8_t wait_frames = 0;

	wait_frames = robot->burns_robot.wait_frames;
	robot->burns_robot.wait_frames = wait_frames - 1u;
	if (wait_frames != 1u)
		return;
	box_end = burns_robot_start_walking(robot);
	burns_robot_choose_target(robot, box_end);
}

/* When a player's blow hits it, lets go of its held part and takes the blow. */
void burns_robot_check_hit(struct object *robot)
{
	if ((robot->flags & 0x20u) != 0u && robot->hit != 0u && (int8_t)robot->hit >= 0)
	{
		robot->burns_robot.holding_part = 0u;
		burns_robot_take_hit(robot);
	}
}

/* Form 0: facing its target, lobs bombs when they are due and it is in the middle, else attacks a target
   in reach (its second attack by chance); carry when it does. */
void burns_robot_decide_form_0(struct object *robot, struct object **p_target, uint32_t *p_action_started)
{
	uint32_t action_started = *p_action_started;

	burns_robot_facing_target(robot, p_target, &action_started);
	if (action_started)
	{
		action_started = burns_robot_lob_due(robot);
		if (action_started == 0u)
		{
			ram.reach_x = 0x58;
			ram.reach_y = 0x12;
			burns_robot_target_in_reach(robot, p_target, &action_started);
			if (action_started)
			{
				if (ram.random_number < burns_robot_second_attack_chances_by_players[(int8_t)(ram.player_count - 1u)])
				{
					ram.chosen_attack = 1u;
					burns_robot_start_attack(robot, p_target, &action_started);
				}
				else
				{
					ram.chosen_attack = 0u;
					burns_robot_start_attack(robot, p_target, &action_started);
				}
			}
		}
		else
		{
			action_started = burns_robot_in_middle(robot);
			if (action_started)
				action_started = burns_robot_start_lob(robot);
			else
			{
				ram.reach_x = 0x58;
				ram.reach_y = 0x12;
				burns_robot_target_in_reach(robot, p_target, &action_started);
				if (action_started)
				{
					if (ram.random_number < burns_robot_second_attack_chances_by_players[(int8_t)(ram.player_count - 1u)])
					{
						ram.chosen_attack = 1u;
						burns_robot_start_attack(robot, p_target, &action_started);
					}
					else
					{
						ram.chosen_attack = 0u;
						burns_robot_start_attack(robot, p_target, &action_started);
					}
				}
			}
		}
	}
	*p_action_started = action_started;
}

/* Form 1: as form 0, and fires a volley at a target in line across but further back once 128 frames have
   passed since the last. */
void burns_robot_decide_form_1(struct object *robot, struct object **p_target, uint32_t *p_action_started)
{
	uint32_t action_started = *p_action_started;
	uint16_t volley_frames = 0;

	burns_robot_facing_target(robot, p_target, &action_started);
	if (action_started)
	{
		*p_target = OBJECT(robot->burns_robot.target_player);
		action_started = burns_robot_lob_due(robot);
		if (action_started)
		{
			action_started = burns_robot_in_middle(robot);
			if (action_started)
			{
				action_started = burns_robot_start_lob(robot);
				*p_action_started = action_started;
				return;
			}
		}
		ram.reach_x = 0x58;
		action_started = burns_robot_target_across(robot, *p_target);
		if (action_started == 0u)
		{
			volley_frames = robot->burns_robot.volley_frames;
			if ((int16_t)volley_frames >= 0x80)
			{
				ram.reach_y = 0x22;
				action_started = burns_robot_target_in_depth(robot, *p_target);
				if (action_started)
				{
					action_started = burns_robot_in_middle(robot);
					if (action_started)
					{
						burns_robot_face_target(robot);
						robot->flags |= 4u;
						robot->burns_robot.attack_choice = 1u;
						robot->burns_robot.volley_frames = 0u;
						robot->burns_robot.wait_frames = 0u;
						robot->burns_robot.shots_fired = 0u;
						burns_robot_set_look(robot, 0x29u);
						robot->state = 9u;
						robot->burns_robot.step = 0u;
						action_started = 1u;
					}
				}
			}
		}
		else
		{
			ram.reach_y = 0x12;
			burns_robot_target_in_reach(robot, p_target, &action_started);
			if (action_started)
			{
				ram.chosen_attack = 0u;
				burns_robot_start_attack(robot, p_target, &action_started);
				*p_action_started = action_started;
				return;
			}
		}
	}
	*p_action_started = action_started;
}

/* Forms 2-4: as form 0, and holds out its part when burns_robot_held_part_times have passed (not form
   4). */
void burns_robot_decide_late_forms(struct object *robot, struct object **p_target, uint32_t *p_action_started)
{
	uint32_t action_started = *p_action_started;
	uint16_t held_part_time = 0;

	burns_robot_facing_target(robot, p_target, &action_started);
	if (action_started)
	{
		action_started = burns_robot_lob_due(robot);
		if (action_started == 0u)
		{
			ram.reach_x = 0x58;
			ram.reach_y = 0x12;
			burns_robot_target_in_reach(robot, p_target, &action_started);
			if (action_started == 0u)
			{
				if (robot->burns_robot.form_extra != 2u)
				{
					leftover_y = burns_robot_held_part_times_ADDRESS;
					held_part_time = burns_robot_held_part_times[(((robot->burns_robot.form_extra << 2) + ram.rank) & 0x1Eu) / 2u];
					if ((int16_t)held_part_time <= (int16_t)robot->burns_robot.part_frames)
					{
						robot->burns_robot.part_frames = 0u;
						if (ram.player_count >= 3u)
							robot->flags |= 4u;
						robot->burns_robot.wait_frames = 0u;
						robot->state = 0xBu;
						robot->burns_robot.step = 0u;
					}
				}
			}
			else
			{
				ram.chosen_attack = 0u;
				burns_robot_start_attack(robot, p_target, &action_started);
			}
		}
		else
		{
			action_started = burns_robot_in_middle(robot);
			if (action_started)
				action_started = burns_robot_start_lob(robot);
			else
			{
				ram.reach_x = 0x58;
				ram.reach_y = 0x12;
				burns_robot_target_in_reach(robot, p_target, &action_started);
				if (action_started == 0u)
				{
					if (robot->burns_robot.form_extra != 2u)
					{
						leftover_y = burns_robot_held_part_times_ADDRESS;
						held_part_time = burns_robot_held_part_times[(((robot->burns_robot.form_extra << 2) + ram.rank) & 0x1Eu) / 2u];
						if ((int16_t)held_part_time <= (int16_t)robot->burns_robot.part_frames)
						{
							robot->burns_robot.part_frames = 0u;
							if (ram.player_count >= 3u)
								robot->flags |= 4u;
							robot->burns_robot.wait_frames = 0u;
							robot->state = 0xBu;
							robot->burns_robot.step = 0u;
						}
					}
				}
				else
				{
					ram.chosen_attack = 0u;
					burns_robot_start_attack(robot, p_target, &action_started);
				}
			}
		}
	}
	*p_action_started = action_started;
}

/* Carry when it faces its target. */
void burns_robot_facing_target(struct object *robot, struct object **p_target, uint32_t *p_facing)
{
	uint32_t facing = *p_facing;
	uint16_t robot_x = 0;

	*p_target = OBJECT(robot->burns_robot.target_player);
	robot_x = robot->x;
	if ((int16_t)robot_x < (int16_t)(*p_target)->x)
	{
		if ((robot->attributes & 0x40u) != 0u)
			facing = 0u;
		else
			facing = 1u;
	}
	else if ((robot->attributes & 0x40u) == 0u)
		facing = 0u;
	else
		facing = 1u;
	*p_facing = facing;
}

/* Walks in its walking direction at its form's speed for the rank, facing it. */
void burns_robot_walk(struct object *robot)
{
	uint16_t heading = 0, speeds = 0;

	speeds = burns_robot_walk_speeds[(int8_t)((uint32_t)(robot->burns_robot.form_base + robot->burns_robot.form_extra) << 1) / 2];
	heading = (robot->burns_robot.walk_direction << 8) | WALK_SPEED(speeds + (ram.rank >> 1));
	vector_set_speed_by_direction(robot, heading);
	burns_robot_face_target(robot);
	leftover_y = speeds;
}

/* Keeps its target for 64 frames, taking the player 07D2AB finds when the target is gone or down; with
   none it gloats (carry). */
uint32_t burns_robot_choose_target(struct object *robot, struct object *target_player)
{
	uint32_t player_found = 0;
	uint16_t ignored16 = 0;
	struct object *current_target = NULL;

	find_nearest_player(robot, &target_player, &ignored16, &player_found);
	if (player_found == 0u)
		return burns_robot_start_gloating(robot);
	current_target = OBJECT(robot->burns_robot.target_player);
	if (current_target->flags == 0u || (int8_t)current_target->state < 0 || robot->burns_robot.target_frames == 0u)
	{
		robot->burns_robot.target_frames = 0x40u;
		robot->burns_robot.target_player = ADDRESS(target_player);
		leftover_y = ADDRESS(current_target);
		return 0u;
	}
	robot->burns_robot.target_frames--;
	leftover_y = ADDRESS(current_target);
	return 0u;
}

/* Aims at the place beside its target on its own side (the other side when that is a wall), and notes
   the direction to the target. */
void burns_robot_aim_at_target(struct object *robot)
{
	uint32_t no_floor = 0;
	uint8_t cell = 0, direction = 0, side = 0, target_heading = 0;
	uint16_t direction_to_target = 0, side_probe = 0;
	struct object *target = NULL;
	uint8_t aim_offset = 0;
	uint16_t robot_x = 0;

	target = OBJECT(robot->burns_robot.target_player);
	robot_x = robot->x;
	if ((int16_t)target->x < (int16_t)robot_x)
		side = 0x40u;
	else
		side = 0xC0u;
	aim_offset = side;
	side_probe = side << 8;
	vector_floor_at_offset(target, &side_probe, &no_floor);
	cell = (uint8_t)(side_probe >> 8);
	if ((int8_t)cell < 0)
		aim_offset = -aim_offset;
	side_probe = aim_offset;
	side_probe = vector_direction_to_offset(robot, target, side_probe);
	direction = (uint8_t)(side_probe >> 8);
	robot->burns_robot.aim = direction;
	direction_to_target = vector_direction_to(robot, target);
	target_heading = (uint8_t)(direction_to_target >> 8);
	robot->burns_robot.target_heading = target_heading;
}

/* Faces left or right by the direction to its target. */
void burns_robot_face_target(struct object *robot)
{
	if ((uint8_t)(robot->burns_robot.target_heading + 0x40u) >= 0x80u)
	{
		robot->attributes |= 0x40u;
		return;
	}
	robot->attributes &= 0xBFu;
}

/* Takes look A of burns_robot_animations: its kind and animation. */
uint16_t burns_robot_set_look(struct object *robot, uint8_t look)
{
	uint8_t look_animation = 0, look_kind = 0;
	uint16_t look_2 = 0;
	uint16_t look_entry = 0;
	uint32_t kind_halfword = 0;

	look_entry = burns_robot_animations[(int8_t)(look << 1) / 2];
	look_kind = (uint8_t)(look_entry >> 8);
	look_animation = look_entry | 0x80u;
	kind_halfword = (look_kind << 8) | look_animation;
	robot->kind = (uint8_t)(kind_halfword >> 8);
	robot->animation = (uint8_t)kind_halfword;
	look_2 = (look_kind << 8) | look_animation;
	return look_2;
}

/* Takes box A of burns_robot_hit_boxes: its hit, sizes and offsets. */
uint16_t burns_robot_set_box(struct object *self, uint8_t box_number)
{
	uint16_t box_end = 0, damage_attack = 0;
	uint16_t box_record = 0, box_sizes = 0, box_heights = 0, box_offsets = 0;
	uint32_t box_width_halfword = 0, box_height_halfword = 0, box_dy_halfword = 0;

	box_record = burns_robot_hit_boxes[(int8_t)(box_number << 1) / 2];
	damage_attack = HIT_BOX(box_record)->damage_attack;
	self->damage = (uint8_t)(damage_attack >> 8);
	self->attack = (uint8_t)damage_attack;
	box_sizes = box_record + 2u;
	box_width_halfword = HIT_BOX(box_sizes - 0x2u)->width_depth;
	self->box_width = (uint8_t)(box_width_halfword >> 8);
	self->box_depth = (uint8_t)box_width_halfword;
	box_heights = box_sizes + 2u;
	box_height_halfword = HIT_BOX(box_heights - 0x4u)->height_dx;
	self->box_height = (uint8_t)(box_height_halfword >> 8);
	self->box_dx = (uint8_t)box_height_halfword;
	box_offsets = box_heights + 2u;
	box_end = box_offsets + 2u;
	box_dy_halfword = HIT_BOX(box_offsets - 0x6u)->dy_dz;
	self->box_dy = (uint8_t)(box_dy_halfword >> 8);
	self->box_dz = (uint8_t)box_dy_halfword;
	return box_end;
}

/* Carry when its target is within F8 across and up to FA further down the screen. */
void burns_robot_target_in_reach(struct object *robot, struct object **p_target, uint32_t *p_in_reach)
{
	uint32_t in_reach = *p_in_reach;
	struct object *target = NULL;

	target = OBJECT(robot->burns_robot.target_player);
	in_reach = burns_robot_target_across(robot, target);
	if (in_reach)
		in_reach = burns_robot_target_in_depth(robot, target);
	*p_target = target;
	*p_in_reach = in_reach;
}

/* Carry when U is up to FA further down the screen than it. */
uint32_t burns_robot_target_in_depth(struct object *robot, struct object *target)
{
	uint16_t difference_y = 0;

	difference_y = target->y - robot->y;
	if ((int16_t)difference_y < 0 || ram.reach_y < (int16_t)difference_y)
		return 0u;
	return 1u;
}

/* Carry when U is within F8 across. */
uint32_t burns_robot_target_across(struct object *robot, struct object *target)
{
	uint16_t across = 0;

	across = robot->x - target->x;
	if (ram.reach_x < (int16_t)(across >> 15 ? 0u - across : across))
		return 0u;
	return 1u;
}

/* Back to walking: can be hit and hurt, its body's box, its form's walking handler. */
struct object *burns_robot_start_walking(struct object *robot)
{
	uint8_t form_base = 0;
	uint16_t box_end = 0;

	robot->flags = (robot->flags | 0x40u) & ~4u;
	form_base = robot->burns_robot.form_base;
	box_end = burns_robot_set_box(robot, form_base);
	robot->state = 1u + robot->burns_robot.form_base;
	robot->burns_robot.step = 0u;
	robot->burns_robot.wait_frames = 0u;
	return OBJECT(box_end);
}

/* Mr. Burns gloats (voice 3F38): handler 0D with its gloating look; it can not be hit meanwhile. */
uint32_t burns_robot_start_gloating(struct object *robot)
{
	uint8_t look = 0;

	vector_queue_sound(0x3F38u);
	robot->state = 0xDu;
	robot->burns_robot.step = 0u;
	look = 0xFu + robot->burns_robot.form_base + robot->burns_robot.form_extra;
	burns_robot_set_look(robot, look);
	robot->flags &= 0xBFu;
	return 1u;
}

/* Takes a blow: a spark on the player, sound 66, no box; at or below its form's beaten health for the
   players in the game its form breaks, else it is hurt. */
void burns_robot_take_hit(struct object *robot)
{
	struct object *striker = NULL;

	striker = OBJECT(robot->hit_by);
	striker->player.blow_landed = 1u;
	striker->player.object_hit = ADDRESS(robot);
	robot->flags &= 0xBBu;
	if (robot->burns_robot.form_base != 2u)
		burns_robot_stop(robot);
	vector_queue_sound(0x6600u);
	burns_robot_set_box(robot, 0u);
	if (robot->vitality <= BEATEN_HEALTH(burns_robot_beaten_healths[(int8_t)((uint32_t)(robot->burns_robot.form_base + robot->burns_robot.form_extra) << 1) / 2] + ((int8_t)(ram.player_count - 1u))))
	{
		robot->points = OBJECT(robot->hit_by)->shadow_player & ~0xFu;
		robot->flags &= 0xBFu;
		robot->state = 0xFEu - robot->burns_robot.form_base - robot->burns_robot.form_extra;
		robot->burns_robot.step = 0u;
		return;
	}
	robot->state = 0xFFu;
	robot->burns_robot.step = 0u;
}

/* Starts attack F0 of its form (handler 6 + 2 x form base + it), at once by chance or after hurt, else
   after a 32-frame wait; gloats when its target is down. */
void burns_robot_start_attack(struct object *robot, struct object **p_object, uint32_t *p_action_started)
{
	uint32_t action_started = *p_action_started;
	uint8_t look = 0;
	struct object *target = NULL;

	robot->burns_robot.attack_choice = ram.chosen_attack;
	target = OBJECT(robot->burns_robot.target_player);
	if ((int8_t)target->state < 0)
		action_started = burns_robot_start_gloating(robot);
	else
	{
		robot->state = (robot->burns_robot.form_base << 1) + robot->burns_robot.attack_choice + 6u;
		look = robot->burns_robot.form_base + robot->burns_robot.form_extra;
		burns_robot_set_look(robot, look);
		robot->burns_robot.step = 0u;
		robot->burns_robot.wait_frames = 0u;
		target = OBJECT(burns_robot_quick_attack_chances[(int8_t)((uint32_t)(robot->burns_robot.form_extra + robot->burns_robot.form_base) << 1) / 2]);
		if (ram.random_number < QUICK_ATTACK_CHANCE(ADDRESS(target) + ((int8_t)(ram.player_count - 1u))) || (uint8_t)(robot->burns_robot.health_mark - robot->vitality) > 0xCu)
		{
			robot->burns_robot.health_mark = robot->vitality;
			action_started = 1u;
		}
		else
		{
			robot->burns_robot.wait_frames = 0x20u;
			action_started = 1u;
		}
	}
	*p_object = target;
	*p_action_started = action_started;
}

/* Starts lobbing bombs (handler 0C), facing its target, safe meanwhile. */
uint32_t burns_robot_start_lob(struct object *robot)
{
	robot->burns_robot.lob_frames = 0u;
	robot->burns_robot.bombs_lobbed = 0u;
	robot->burns_robot.wait_frames = 0u;
	burns_robot_face_target(robot);
	robot->flags |= 4u;
	robot->state = 0xCu;
	robot->burns_robot.step = 0u;
	return 1u;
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
	robot->x_speed = (int16_t)robot->x_speed >> 2;
	robot->y_speed = (int16_t)robot->y_speed >> 2;
}

/* Sets up the new object U as part A of object_1d_parts at the robot's place (turned round when A has
   bit 7): its offsets, type, kind and animation. */
void burns_robot_place_part(struct object *self, struct object *part, uint8_t part_code)
{
	uint16_t part_2 = 0, shift_x = 0;
	uint16_t part_record = 0, dy = 0, part_y = 0, record_dz = 0, dz = 0, part_z = 0, kind = 0, part_x = 0;

	ram.part_dx &= 0xFFu;
	ram.placed_part_number = part_code;
	if ((int8_t)part_code < 0)
	{
		part->attributes = 0x40u;
		part_code &= 0x7Fu;
	}
	part_record = object_1d_parts_ADDRESS + (int8_t)(part_code << 3);
	ram.part_dx_low = PART(part_record)->dx;
	dy = PART(part_record)->dy;
	part_y = dy + self->y;
	part->y = part_y;
	record_dz = part_record + 2u;
	dz = PART(record_dz - 0x2u)->dz;
	part_z = dz + self->z;
	part->z = part_z;
	part_2 = record_dz + 2u;
	part->type = PART(record_dz - 0x2u)->type;
	kind = ((PART(part_2 - 0x4u)->kind << 8) | PART(part_2 - 0x4u)->animation);
	part->kind = (uint8_t)(kind >> 8);
	part->animation = (uint8_t)kind;
	shift_x = ram.part_dx;
	if ((int8_t)ram.placed_part_number < 0)
		shift_x = -shift_x;
	part_x = shift_x + self->x;
	part->x = part_x;
	leftover_y = part_2;
}

/* Carry when its x is within 40-180. */
uint32_t burns_robot_in_middle(struct object *robot)
{
	uint16_t robot_x = 0;

	robot_x = robot->x;
	if ((int16_t)robot_x < 0x40 || (int16_t)robot_x > 0x180)
		return 0u;
	return 1u;
}

/* Carry when the frames since its last bombs pass burns_robot_shot_times for the rank and form. */
uint32_t burns_robot_lob_due(struct object *robot)
{
	uint16_t lob_time = 0;

	lob_time = burns_robot_shot_times[((ram.rank + robot->burns_robot.form_base + robot->burns_robot.form_extra) & 0x1Eu) / 2u];
	if ((int16_t)lob_time < (int16_t)robot->burns_robot.lob_frames)
	{
		leftover_y = burns_robot_shot_times_ADDRESS;
		return 1u;
	}
	leftover_y = burns_robot_shot_times_ADDRESS;
	return 0u;
}

/* Its three attack timers back to 0. */
void burns_robot_reset_timers(struct object *robot)
{
	robot->burns_robot.lob_frames = 0u;
	robot->burns_robot.volley_frames = 0u;
	robot->burns_robot.part_frames = 0u;
}
