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

/* Mr. Burns' robot: counts its timers up, takes the players' blows, runs the handler of its state, and
   while it walks turns round at walls. */
void burns_robot_run(struct object *robot)
{
	uint32_t no_floor = 0;
	uint8_t cell = 0;
	int16_t look_ahead = 0;

	robot->burns_robot.lob_frames++;
	robot->burns_robot.volley_frames++;
	robot->burns_robot.part_frames++;
	if (robot->state != 0xF9u)
		burns_robot_check_hit(robot);
	switch (robot->state & 0x7Fu)
	{
	case BURNS_ROBOT_ENTRANCE:
		burns_robot_entrance(robot);
		break;
	case BURNS_ROBOT_WALK_FORM_0:
		burns_robot_walk_form_0(robot);
		break;
	case BURNS_ROBOT_WALK_FORM_1:
		burns_robot_walk_form_1(robot);
		break;
	case BURNS_ROBOT_WALK_LATE_FORMS:
	case BURNS_ROBOT_WALK_LATE_FORMS_2:
	case BURNS_ROBOT_WALK_LATE_FORMS_3:
		burns_robot_walk_late_forms(robot);
		break;
	case BURNS_ROBOT_SWING:
	case BURNS_ROBOT_SWING_2:
	case BURNS_ROBOT_SWING_3:
		burns_robot_swing(robot);
		break;
	case BURNS_ROBOT_VOLLEY:
		burns_robot_volley(robot);
		break;
	case BURNS_ROBOT_LUNGE:
		burns_robot_lunge(robot);
		break;
	case BURNS_ROBOT_PART_ATTACK:
		burns_robot_part_attack(robot);
		break;
	case BURNS_ROBOT_LOB_BOMBS:
		burns_robot_lob_bombs(robot);
		break;
	case BURNS_ROBOT_GLOAT:
		burns_robot_gloat(robot);
		break;
	case BURNS_ROBOT_FINAL_DEFEAT & 0x7Fu:
		burns_robot_final_defeat(robot);
		break;
	case BURNS_ROBOT_FORM_3_BROKEN & 0x7Fu:
		burns_robot_form_3_broken(robot);
		break;
	case BURNS_ROBOT_FORM_2_BROKEN & 0x7Fu:
		burns_robot_form_2_broken(robot);
		break;
	case BURNS_ROBOT_FORM_1_BROKEN & 0x7Fu:
		burns_robot_form_1_broken(robot);
		break;
	case BURNS_ROBOT_FORM_0_BROKEN & 0x7Fu:
		burns_robot_form_0_broken(robot);
		break;
	case BURNS_ROBOT_HURT & 0x7Fu:
		burns_robot_hurt(robot);
		break;
	}
	if (robot->state == BURNS_ROBOT_ENTRANCE)
		return;
	look_ahead = robot->x_speed;
	if (look_ahead < 0)
		look_ahead -= 0x20;
	else
		look_ahead += 0x20;
	ram.floor_probe_dx = look_ahead;
	ram.wall_probe_dx = look_ahead;
	ram.floor_probe_dy = 0;
	cell = floor_at_scratch_offset(robot);
	if ((cell & 0x80u) != 0u)
	{
		robot->burns_robot.walk_direction = 0x80u - robot->burns_robot.walk_direction;
		burns_robot_stop(robot);
		return;
	}
	vector_floor_ahead_y(robot, &cell, &no_floor);
	if ((cell & 0x80u) != 0u)
	{
		robot->burns_robot.walk_direction = -robot->burns_robot.walk_direction;
		burns_robot_stop(robot);
		return;
	}
	ram.floor_probe_dx = ram.wall_probe_dx;
	ram.floor_probe_dy = robot->y_speed;
	if (floor_at_scratch_offset(robot) >= 0)
		return;
	robot->burns_robot.walk_direction -= 0x80u;
	burns_robot_stop(robot);
}

/* Its last form broken: drops Maggie's object, walks to it, stops and lets Mr. Burns out, then is gone. */
void burns_robot_final_defeat(struct object *robot)
{
	switch (robot->burns_robot.step & 0x7Fu)
	{
	case BURNS_ROBOT_DROP_MAGGIE:
		burns_robot_drop_maggie(robot);
		return;
	case BURNS_ROBOT_WALK_TO_MAGGIE:
		burns_robot_walk_to_maggie(robot);
		return;
	case BURNS_ROBOT_STOP_AT_MAGGIE:
		burns_robot_stop_at_maggie(robot);
		return;
	case BURNS_ROBOT_LET_BURNS_OUT:
		burns_robot_let_burns_out(robot);
		return;
	case BURNS_ROBOT_LEAVE:
		burns_robot_leave(robot);
		return;
	}
}

/* Puts in Maggie's object at x 1,056 of the stage and keeps it; sets the robot to walk 192 frames, then
   up to 256 more until it gets there. */
void burns_robot_drop_maggie(struct object *robot)
{
	uint32_t slot_found = 0;
	struct object *maggie_object = NULL;

	robot->animation = ANIMATION_RESTART | 4u;
	vector_find_free_slot(1u, &maggie_object, &slot_found);
	maggie_object->type = -0x19;
	maggie_object->x = 0x420u - ram.camera_x;
	maggie_object->y = 0xA8u + ram.camera_y;
	robot->burns_robot.maggie = ADDRESS(maggie_object);
	robot->burns_robot.wait_frames = 0xC0u;
	robot->burns_robot.walk_frames = 0x100u;
	robot->burns_robot.step++;
}

/* Walks to Maggie's object, staggering; once there (or out of time) it sounds off and moves to the next
   step. */
void burns_robot_walk_to_maggie(struct object *robot)
{
	int16_t distance = 0;
	struct object *object = NULL;

	object = OBJECT(robot->burns_robot.maggie);
	if (robot->burns_robot.wait_frames != 0u)
		robot->burns_robot.wait_frames--;
	else
	{
		if (--robot->burns_robot.walk_frames == 0u)
		{
			vector_queue_sound(SOUND_BREAKS_IN_PIECES);
			robot->burns_robot.step++;
			return;
		}
		distance = robot->x - object->x;
		if ((int16_t)(distance < 0 ? -distance : distance) <= 0x20)
		{
			distance = robot->y - object->y;
			if ((int16_t)(distance < 0 ? -distance : distance) <= 0x20)
			{
				vector_queue_sound(SOUND_BREAKS_IN_PIECES);
				robot->burns_robot.step++;
				return;
			}
		}
	}
	robot->burns_robot.aim = vector_direction_to(robot, object);
	burns_robot_steer(robot);
	ram.stagger_speed = 0x300;
	if ((ram.frame_count & 1u) != 0u)
		ram.stagger_speed = -ram.stagger_speed;
	robot->x_speed += ram.stagger_speed;
}

/* Starts breaking down, with its sound and look, and stops. */
void burns_robot_stop_at_maggie(struct object *robot)
{
	burns_robot_start_breaking(robot);
	burns_robot_stop(robot);
}

/* When its animation ends, Mr. Burns comes out of it, he and Maggie's object linked, and the robot
   changes its look. */
void burns_robot_let_burns_out(struct object *robot)
{
	uint32_t slot_found = 0;
	struct object *burns_object = NULL, *maggie_object = NULL;

	if ((robot->animation_flags & ANIMATION_ENDED) == 0u)
		return;
	vector_find_free_slot(1u, &burns_object, &slot_found);
	burns_robot_place_part(robot, burns_object, 7u);
	burns_object->flags = OBJECT_SHOWN;
	maggie_object = OBJECT(robot->burns_robot.maggie);
	maggie_object->rescued_maggie.burns = ADDRESS(burns_object);
	burns_object->mr_burns.maggie = ADDRESS(maggie_object);
	robot->kind = KIND_BURNS_ROBOT_5;
	robot->animation = ANIMATION_RESTART | 9u;
	robot->burns_robot.step++;
}

/* When its animation ends, gives its score and is gone. */
void burns_robot_leave(struct object *robot)
{
	if ((robot->animation_flags & ANIMATION_ENDED) != 0u)
	{
		robot->points |= POINTS_DUE | 1u;
		robot->flags = OBJECT_FREE;
	}
}

/* Form 3 broken: slows, sheds its pieces and goes on as form 4. */
void burns_robot_form_3_broken(struct object *robot)
{
	switch (robot->burns_robot.step & 0x7Fu)
	{
	case BURNS_ROBOT_START_BREAKING:
		burns_robot_start_breaking(robot);
		return;
	case BURNS_ROBOT_SHED_FORM_3:
		burns_robot_shed_form_3(robot);
		return;
	}
}

/* At its frame: the next music, pieces 3 and 4 fly off both ways, and it goes on as the next form with
   that form's health, walking at a target. */
void burns_robot_shed_form_3(struct object *robot)
{
	struct object *piece = NULL;

	if ((robot->animation_flags & ANIMATION_MARK) == 0u)
		return;
	ram.boss_arrived++;
	burns_robot_throw_piece(robot, 3u, &piece);
	piece->x_speed = 0x100;
	burns_robot_throw_piece(robot, 0x83u, &piece);
	piece->x_speed = -0x100;
	burns_robot_throw_piece(robot, 4u, &piece);
	piece->x = 0u;
	piece->x_speed = 0x100;
	burns_robot_throw_piece(robot, 0x84u, &piece);
	piece->x_speed = -0x100;
	robot->burns_robot.form_extra++;
	robot->vitality = burns_robot_healths[robot->burns_robot.form_base + robot->burns_robot.form_extra];
	robot->burns_robot.health_mark = robot->vitality;
	burns_robot_reset_timers(robot);
	burns_robot_start_walking(robot);
	burns_robot_choose_target(robot);
}

/* Throws off the robot's part piece_number as a scenery piece, up at 5 pixels a frame. */
void burns_robot_throw_piece(struct object *robot, uint8_t piece_number, struct object **p_piece)
{
	uint32_t slot_found = 0;
	struct object *piece = NULL;

	vector_find_free_slot(1u, &piece, &slot_found);
	burns_robot_place_part(robot, piece, piece_number);
	piece->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
	piece->z_speed = 0x500;
	*p_piece = piece;
}

/* Form 2 broken: slows, sheds its pieces and goes on as form 3. */
void burns_robot_form_2_broken(struct object *robot)
{
	switch (robot->burns_robot.step & 0x7Fu)
	{
	case BURNS_ROBOT_START_BREAKING:
		burns_robot_start_breaking(robot);
		return;
	case BURNS_ROBOT_SHED_FORM_2:
		burns_robot_shed_form_2(robot);
		return;
	}
}

/* Starts breaking: its breaking look for its form and its sound, slowed to a quarter. */
void burns_robot_start_breaking(struct object *robot)
{
	uint8_t look = 0;

	look = 0xAu + robot->burns_robot.form_base + robot->burns_robot.form_extra;
	burns_robot_set_look(robot, look);
	vector_queue_sound(SOUND_BREAKS_IN_PIECES);
	burns_robot_slow_down(robot);
	robot->burns_robot.step++;
}

/* At its frame: pieces 2 fly off, and it goes on as the next form with that form's health, walking at a
   target. */
void burns_robot_shed_form_2(struct object *robot)
{
	struct object *piece = NULL;
	uint8_t shed_frame = 0;

	shed_frame = robot->animation_flags & ANIMATION_MARK;
	if (shed_frame == 0u)
		return;
	piece = burns_robot_throw_piece_2(robot, shed_frame);
	piece->x = robot->x + 0x20u;
	piece->x_speed = 0x80;
	piece = burns_robot_throw_piece_2(robot, 0x82u);
	piece->x_speed = -0x100;
	piece = burns_robot_throw_piece_2(robot, 2u);
	piece->x_speed = 0x100;
	robot->burns_robot.form_extra++;
	robot->vitality = burns_robot_healths[robot->burns_robot.form_base + robot->burns_robot.form_extra];
	robot->burns_robot.health_mark = robot->vitality;
	burns_robot_reset_timers(robot);
	burns_robot_start_walking(robot);
	burns_robot_choose_target(robot);
}

/* Throws off the robot's part piece_number, up at 5 pixels a frame (as burns_robot_throw_piece). */
struct object *burns_robot_throw_piece_2(struct object *robot, uint8_t piece_number)
{
	uint32_t slot_found = 0;
	struct object *piece = NULL;

	vector_find_free_slot(1u, &piece, &slot_found);
	burns_robot_place_part(robot, piece, piece_number);
	piece->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
	piece->z_speed = 0x500;
	return piece;
}

/* Form 1 broken: shakes, sheds its pieces, falls, lies, and gets up as form 2. */
void burns_robot_form_1_broken(struct object *robot)
{
	switch (robot->burns_robot.step & 0x7Fu)
	{
	case BURNS_ROBOT_BROKEN_SHAKE:
		burns_robot_broken_shake(robot);
		return;
	case BURNS_ROBOT_BROKEN_CRY:
		burns_robot_broken_cry(robot);
		return;
	case BURNS_ROBOT_SHED_FORM_1:
		burns_robot_shed_form_1(robot);
		return;
	case BURNS_ROBOT_FALL_DOWN:
		burns_robot_fall_down(robot);
		return;
	case BURNS_ROBOT_LIE_BROKEN:
		burns_robot_lie_broken(robot);
		return;
	case BURNS_ROBOT_RISE_AS_NEXT_FORM:
		burns_robot_rise_as_next_form(robot);
		return;
	case BURNS_ROBOT_START_FORM:
		burns_robot_start_form(robot);
		return;
	}
}

/* At its frame: stops, rises 32, throws off pieces 1 both ways, and takes its falling look. */
void burns_robot_shed_form_1(struct object *robot)
{
	struct object *piece = NULL;

	if ((robot->animation_flags & ANIMATION_MARK) == 0u)
	{
		robot->x_speed = 0x300;
		if ((ram.frame_count & 1u) != 0u)
			robot->x_speed = -robot->x_speed;
		return;
	}
	robot->x_speed = 0;
	robot->z += 0x20;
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
	struct object *piece = NULL;

	vector_find_free_slot(1u, &piece, &slot_found);
	burns_robot_place_part(robot, piece, piece_number);
	piece->flags = OBJECT_SHOWN;
	return piece;
}

/* Form 0 broken: shakes, sheds its pieces, falls, lies, and gets up as form 1. */
void burns_robot_form_0_broken(struct object *robot)
{
	switch (robot->burns_robot.step & 0x7Fu)
	{
	case BURNS_ROBOT_BROKEN_SHAKE:
		burns_robot_broken_shake(robot);
		return;
	case BURNS_ROBOT_BROKEN_CRY:
		burns_robot_broken_cry(robot);
		return;
	case BURNS_ROBOT_SHED_FORM_0:
		burns_robot_shed_form_0(robot);
		return;
	case BURNS_ROBOT_FALL_DOWN:
		burns_robot_fall_down(robot);
		return;
	case BURNS_ROBOT_LIE_BROKEN:
		burns_robot_lie_broken(robot);
		return;
	case BURNS_ROBOT_RISE_AS_NEXT_FORM:
		burns_robot_rise_as_next_form(robot);
		return;
	case BURNS_ROBOT_START_FORM:
		burns_robot_start_form(robot);
		return;
	}
}

/* Shakes in its form's look for 64 frames. */
void burns_robot_broken_shake(struct object *robot)
{
	burns_robot_set_look(robot, robot->burns_robot.form_base + robot->burns_robot.form_extra);
	robot->burns_robot.wait_frames = 0x40u;
	robot->burns_robot.step++;
	robot->x_speed = 0x300;
	if ((ram.frame_count & 1u) != 0u)
		robot->x_speed = -robot->x_speed;
}

/* After the shaking: the music moves on (except in form 1), with a sound and its breaking look. */
void burns_robot_broken_cry(struct object *robot)
{
	uint8_t look = 0;

	if (--robot->burns_robot.wait_frames != 0u)
	{
		robot->x_speed = 0x300;
		if ((ram.frame_count & 1u) != 0u)
			robot->x_speed = -robot->x_speed;
		return;
	}
	if (robot->burns_robot.form_base != 1u)
		ram.boss_arrived++;
	vector_queue_sound(SOUND_BREAKS_IN_PIECES);
	look = 0xAu + robot->burns_robot.form_base + robot->burns_robot.form_extra;
	burns_robot_set_look(robot, look);
	robot->burns_robot.step++;
}

/* At its frame: stops, rises 32, throws off pieces 0 both ways, and takes its falling look. */
void burns_robot_shed_form_0(struct object *robot)
{
	struct object *piece = NULL;

	if ((robot->animation_flags & ANIMATION_MARK) == 0u)
	{
		robot->x_speed = 0x300;
		if ((ram.frame_count & 1u) != 0u)
			robot->x_speed = -robot->x_speed;
		return;
	}
	robot->x_speed = 0;
	robot->z += 0x20;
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
	if (vector_apply_gravity(robot))
	{
		robot->burns_robot.wait_frames = 0x80u;
		robot->burns_robot.step++;
	}
}

/* Lying broken: the next music (but in form 1), then its lying look. */
void burns_robot_lie_broken(struct object *robot)
{
	uint8_t look = 0;

	if (--robot->burns_robot.wait_frames != 0u)
		return;
	if (robot->burns_robot.form_base != 1u)
		ram.boss_arrived++;
	look = 0x15u + robot->burns_robot.form_base + robot->burns_robot.form_extra;
	burns_robot_set_look(robot, look);
	robot->burns_robot.step++;
}

/* When its animation ends, rises as its next form, with Mr. Burns' voice. */
void burns_robot_rise_as_next_form(struct object *robot)
{
	if ((robot->animation_flags & ANIMATION_ENDED) == 0u)
		return;
	robot->burns_robot.form_base++;
	burns_robot_set_look(robot, robot->burns_robot.form_base);
	vector_queue_sound(VOICE_BOSS_ARRIVES);
	robot->burns_robot.wait_frames = 0x40u;
	robot->burns_robot.step++;
}

/* After 64 frames: its new form's health, its timers back to 0, walking at a target. */
void burns_robot_start_form(struct object *robot)
{
	if (--robot->burns_robot.wait_frames != 0u)
		return;
	robot->vitality = burns_robot_healths[robot->burns_robot.form_base + robot->burns_robot.form_extra];
	robot->burns_robot.health_mark = robot->vitality;
	burns_robot_reset_timers(robot);
	burns_robot_start_walking(robot);
	burns_robot_choose_target(robot);
}

/* Throws off the robot's part piece_number, up at 5 pixels a frame (as burns_robot_throw_piece). */
struct object *burns_robot_throw_piece_4(struct object *robot, uint8_t piece_number)
{
	uint32_t slot_found = 0;
	struct object *piece = NULL;

	vector_find_free_slot(1u, &piece, &slot_found);
	burns_robot_place_part(robot, piece, piece_number);
	piece->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
	piece->z_speed = 0x500;
	return piece;
}

/* Hurt by a blow: flashes and reels for 16 frames. */
void burns_robot_hurt(struct object *robot)
{
	switch (robot->burns_robot.step & 0x7Fu)
	{
	case BURNS_ROBOT_HURT_FLASH:
		burns_robot_hurt_flash(robot);
		return;
	case BURNS_ROBOT_HURT_END:
		burns_robot_hurt_end(robot);
		return;
	}
}

/* Flashes its palette and takes its hurt look for 16 frames. */
void burns_robot_hurt_flash(struct object *robot)
{
	uint8_t look = 0;

	ram.palette_request_kind = PALETTE_REQUEST_EFFECT;
	vector_palette_request(0x3Fu);
	look = 0x17u + robot->burns_robot.form_base + robot->burns_robot.form_extra;
	burns_robot_set_look(robot, look);
	robot->burns_robot.wait_frames = 0x10u;
	robot->burns_robot.step++;
}

/* When the 16 frames are up, walks at a target again. */
void burns_robot_hurt_end(struct object *robot)
{
	if (--robot->burns_robot.wait_frames != 0u)
		return;
	burns_robot_start_walking(robot);
	burns_robot_choose_target(robot);
}

/* Its entrance, step by step until it can be fought. */
void burns_robot_entrance(struct object *robot)
{
	switch (robot->burns_robot.step & 0x7Fu)
	{
	case BURNS_ROBOT_PLACE:
		burns_robot_place(robot);
		return;
	case BURNS_ROBOT_WAIT_FOR_STORY:
		burns_robot_wait_for_story(robot);
		return;
	case BURNS_ROBOT_APPEAR:
		burns_robot_appear(robot);
		return;
	case BURNS_ROBOT_STEP_UP:
		burns_robot_step_up(robot);
		return;
	case BURNS_ROBOT_SPEAK:
		burns_robot_speak(robot);
		return;
	case BURNS_ROBOT_TOSS_PART:
		burns_robot_toss_part(robot);
		return;
	case BURNS_ROBOT_START_FIGHT:
		burns_robot_start_fight(robot);
		return;
	case BURNS_ROBOT_READY:
		burns_robot_ready(robot);
		return;
	}
}

/* Puts the robot at x 1,056 of the stage with 160 health, and keeps it for the stage to find. */
void burns_robot_place(struct object *robot)
{
	ram.stage_kept_object_2 = ADDRESS(robot);
	robot->shadow_player = 1u;
	robot->x = 0x420u - ram.camera_x;
	robot->y = 0xE8u + ram.camera_y;
	robot->vitality = 0xA0u;
	robot->burns_robot.health_mark = 0xA0u;
	robot->burns_robot.step++;
}

/* Waits for the stage's cue, given when the story after stage 8's first boss is over. */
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
	if (--robot->burns_robot.wait_frames != 0u)
		return;
	robot->flags = OBJECT_SHOWN;
	burns_robot_set_look(robot, 0x32u);
	burns_robot_set_box(robot, 0u);
	robot->burns_robot.step++;
}

/* Steps 16 up the screen and waits 64 frames. */
void burns_robot_step_up(struct object *robot)
{
	if ((robot->animation_flags & ANIMATION_ENDED) == 0u)
	{
		robot->y -= 0x10;
		robot->burns_robot.wait_frames = 0x40u;
		robot->burns_robot.step++;
	}
}

/* After its wait, Mr. Burns speaks: a speech balloon on the robot and his voice. */
void burns_robot_speak(struct object *robot)
{
	uint32_t slot_found = 0;
	struct object *balloon = NULL;

	if (--robot->burns_robot.wait_frames != 0u)
		return;
	vector_find_free_slot(2u, &balloon, &slot_found);
	if (slot_found)
	{
		balloon->type = 0x29;
		balloon->kind = KIND_SPEECH_BALLOONS;
		balloon->animation = ANIMATION_RESTART | 3u;
		balloon->action = 0x80u;
		balloon->action_step = ADDRESS(robot) >> 8;
		balloon->behaviour = (balloon->behaviour & 0xFFu) | ((ADDRESS(robot) & 0xFFu) << 8);
	}
	vector_queue_sound(VOICE_BURNS_SPEAKS);
	burns_robot_set_look(robot, 0x33u);
	robot->burns_robot.step++;
}

/* At its frame tosses away one of its parts at full size, with a sound. */
void burns_robot_toss_part(struct object *robot)
{
	uint32_t slot_found = 0;
	struct object *part = NULL;

	if ((robot->animation_flags & ANIMATION_MARK) == 0u)
		return;
	vector_find_free_slot(1u, &part, &slot_found);
	if (slot_found)
	{
		burns_robot_place_part(robot, part, 8u);
		part->flags = OBJECT_SHOWN;
		part->zoom_x = 0x40u;
		part->zoom_y = 0x40u;
		robot->burns_robot.wait_frames = 0x40u;
		vector_queue_sound(SOUND_FALL);
	}
	robot->burns_robot.step++;
}

/* After its wait: a sound, the boss's arrival for the music, its fighting look, and the scene's step
   moves on. */
void burns_robot_start_fight(struct object *robot)
{
	uint16_t look_word = 0;

	if (--robot->burns_robot.wait_frames != 0u)
		return;
	vector_queue_sound(SOUND_BIG_DOOR);
	ram.boss_arrived = 1u;
	look_word = burns_robot_set_look(robot, 0x34u);
	robot->burns_robot.step++;
	ram.step_phase++;
	ram.step_subphase = look_word >> 8;
	ram.step_countdown = look_word;
}

/* When its animation ends it can be hit and starts walking. */
void burns_robot_ready(struct object *robot)
{
	if ((robot->animation_flags & ANIMATION_ENDED) == 0u)
		return;
	burns_robot_reset_timers(robot);
	robot->flags |= OBJECT_HITTABLE;
	robot->burns_robot.step = 0u;
	robot->state = BURNS_ROBOT_WALK_FORM_0;
}

/* Form 0 walking straight at its target with heavy, sounding steps, attacking when it can. */
void burns_robot_walk_form_0(struct object *robot)
{
	uint32_t action_started = 0;

	burns_robot_decide_form_0(robot, &action_started);
	if (action_started)
		return;
	if (burns_robot_choose_target(robot))
		return;
	if (robot->animation != 4u)
		burns_robot_set_look(robot, 5u + robot->burns_robot.form_base);
	burns_robot_aim_at_target(robot);
	robot->burns_robot.walk_direction = robot->burns_robot.aim;
	burns_robot_walk(robot);
	if ((robot->animation_flags & ANIMATION_MARK) != 0u)
		vector_queue_sound(SOUND_HEAVY_MOVEMENT);
}

/* Form 1 walking at its target, turning a step at a time, with a sound every 64 frames, attacking when
   it can. */
void burns_robot_walk_form_1(struct object *robot)
{
	uint32_t aim_below = 0;
	uint8_t aim = 0, turn = 0;
	uint8_t walk_direction = 0;

	if (burns_robot_decide_form_1(robot))
		return;
	if (burns_robot_choose_target(robot))
		return;
	if ((ram.frame_count & 0x3Fu) == 0u)
		vector_queue_sound(SOUND_MACHINE_MOVES);
	if (robot->animation != 0u)
		burns_robot_set_look(robot, 5u + robot->burns_robot.form_base);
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

	burns_robot_decide_late_forms(robot, &action_started);
	if (action_started)
		return;
	if (burns_robot_choose_target(robot))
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
	case BURNS_ROBOT_STOP_AND_WIND_UP:
		burns_robot_stop_and_wind_up(robot);
		return;
	case BURNS_ROBOT_SWING_HIT:
		burns_robot_swing_hit(robot);
		return;
	case BURNS_ROBOT_SWING_WALK_ON:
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

/* Waits out its wait (32 frames after a quick decision), then sounds off and takes the look of its
   form's attack; it can not be hurt. */
void burns_robot_wind_up(struct object *robot)
{
	uint8_t look = 0;

	if (robot->burns_robot.wait_frames != 0u)
	{
		robot->burns_robot.wait_frames--;
		return;
	}
	vector_queue_sound(SOUND_BURNS_ROBOT_WINDS_UP);
	robot->flags |= OBJECT_INVULNERABLE;
	look = ((robot->burns_robot.form_base + robot->burns_robot.form_extra) << 1) + 0x26u + robot->burns_robot.attack_choice;
	burns_robot_set_look(robot, look);
	robot->burns_robot.step++;
}

/* Hits with its attack's box at the animation's hit frames, none between; the next step when the
   animation ends. */
void burns_robot_swing_hit(struct object *robot)
{
	uint8_t box = 0;

	if ((robot->animation_flags & ANIMATION_ENDED) != 0u)
	{
		robot->burns_robot.step++;
		return;
	}
	box = 0u;
	if ((robot->animation_flags & ANIMATION_MARK) != 0u)
		box = ((robot->burns_robot.form_base + robot->burns_robot.form_extra) << 1) + robot->burns_robot.attack_choice + 3u;
	burns_robot_set_box(robot, box);
}

/* Walks at a target again. */
void burns_robot_walk_on(struct object *robot)
{
	burns_robot_start_walking(robot);
	burns_robot_choose_target(robot);
}

/* A volley of shots (form 1's second attack): winds up, fires shot after shot, walks on. */
void burns_robot_volley(struct object *robot)
{
	switch (robot->burns_robot.step & 0x7Fu)
	{
	case BURNS_ROBOT_STOP_AND_WIND_UP:
		burns_robot_stop_and_wind_up(robot);
		return;
	case BURNS_ROBOT_FIRE_SHOT:
		burns_robot_fire_shot(robot);
		return;
	case BURNS_ROBOT_VOLLEY_NEXT:
		burns_robot_volley_next(robot);
		return;
	case BURNS_ROBOT_VOLLEY_END:
		burns_robot_volley_end(robot);
		return;
	}
}

/* At its frame fires a shot at 5 pixels a frame the way it faces, with its sound. */
void burns_robot_fire_shot(struct object *robot)
{
	uint32_t slot_found = 0;
	uint8_t turned_part = 0;
	struct object *shot = NULL;

	if ((robot->animation_flags & ANIMATION_MARK) == 0u)
		return;
	vector_find_free_slot(2u, &shot, &slot_found);
	if (slot_found == 0u)
	{
		burns_robot_start_walking(robot);
		return;
	}
	shot->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
	shot->action_step = 0x10u;
	ram.shot_speed = 0x500;
	turned_part = 5u;
	shot->attributes = robot->attributes & OBJECT_FACES_LEFT;
	if (shot->attributes != 0u)
	{
		turned_part -= 0x80u;
		ram.shot_speed = -ram.shot_speed;
	}
	turned_part |= 5u;
	burns_robot_place_part(robot, shot, turned_part);
	vector_queue_sound(SOUND_SHOT);
	shot->x_speed = ram.shot_speed;
	burns_robot_set_box(shot, 0xFu);
	robot->action++;
}

/* When the animation ends: another shot until burns_robot_volleys_by_players are fired, then the
   volley's end. */
void burns_robot_volley_next(struct object *robot)
{
	uint8_t players_index = 0;

	if ((robot->animation_flags & ANIMATION_ENDED) == 0u)
		return;
	players_index = ram.player_count - 1u;
	if (++robot->burns_robot.shots_fired < burns_robot_volleys_by_players[players_index])
	{
		robot->animation = ANIMATION_RESTART | 0xEu;
		robot->burns_robot.step--;
		return;
	}
	robot->animation = ANIMATION_RESTART | 0xCu;
	robot->burns_robot.step++;
}

/* When the animation ends, walks at a target again. */
void burns_robot_volley_end(struct object *robot)
{
	if ((robot->animation_flags & ANIMATION_ENDED) == 0u)
		return;
	burns_robot_start_walking(robot);
	burns_robot_choose_target(robot);
}

/* A lunge (form 2's first attack): slows, winds up, hits, walks on. */
void burns_robot_lunge(struct object *robot)
{
	switch (robot->burns_robot.step & 0x7Fu)
	{
	case BURNS_ROBOT_SLOW_DOWN_STEP:
		burns_robot_slow_down_step(robot);
		return;
	case BURNS_ROBOT_WIND_UP:
		burns_robot_wind_up(robot);
		return;
	case BURNS_ROBOT_LUNGE_SWING_HIT:
		burns_robot_swing_hit(robot);
		return;
	case BURNS_ROBOT_LUNGE_WALK_ON:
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
	case BURNS_ROBOT_PART_ATTACK_START:
		burns_robot_part_attack_start(robot);
		break;
	case BURNS_ROBOT_PART_ATTACK_RAISE:
		burns_robot_part_attack_raise(robot);
		break;
	case BURNS_ROBOT_PART_ATTACK_HOLD:
		burns_robot_part_attack_hold(robot);
		break;
	case BURNS_ROBOT_PART_ATTACK_CARRY:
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

	look = ((robot->burns_robot.form_base + robot->burns_robot.form_extra) << 1) + 0x27u;
	burns_robot_set_look(robot, look);
	robot->burns_robot.wait_frames = 0x20u;
	robot->burns_robot.step++;
}

/* When its animation ends, a sound and its holding look. */
void burns_robot_part_attack_raise(struct object *robot)
{
	if ((robot->animation_flags & ANIMATION_ENDED) == 0u)
		return;
	vector_queue_sound(SOUND_BURNS_ROBOT_RAISES_PART);
	burns_robot_set_look(robot, 0x30u + robot->burns_robot.form_extra);
	robot->burns_robot.step++;
}

/* At its frame holds out its part in front of it, harmful, for 64 frames. */
void burns_robot_part_attack_hold(struct object *robot)
{
	uint32_t slot_found = 0;
	uint8_t turned_part = 0;
	struct object *held_object = NULL;

	if ((robot->animation_flags & ANIMATION_MARK) == 0u)
		return;
	robot->flags &= ~OBJECT_INVULNERABLE;
	vector_find_free_slot(0u, &held_object, &slot_found);
	if (slot_found == 0u)
	{
		held_object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
		held_object->burns_held_part.robot = ADDRESS(robot);
		robot->burns_robot.held_part = ADDRESS(held_object);
		burns_robot_set_box(held_object, 0x10u);
		robot->burns_robot.wait_frames = 0x40u;
		robot->burns_robot.holding_part = 1u;
		robot->burns_robot.step++;
		return;
	}
	turned_part = 0xEu;
	if ((robot->attributes & OBJECT_FACES_LEFT) != 0u)
		turned_part -= 0x80u;
	burns_robot_place_part(robot, held_object, turned_part);
	held_object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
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
	struct object *part = NULL;

	part = OBJECT(robot->burns_robot.held_part);
	part->x_speed = robot->x_speed;
	part->y_speed = robot->y_speed;
	if (--robot->burns_robot.wait_frames != 0u)
		return;
	robot->burns_robot.holding_part = 0u;
	burns_robot_start_walking(robot);
	burns_robot_choose_target(robot);
}

/* Lobs bombs: aims, throws, recovers; form 4 throws three. */
void burns_robot_lob_bombs(struct object *robot)
{
	switch (robot->burns_robot.step & 0x7Fu)
	{
	case BURNS_ROBOT_LOB_AIM:
		burns_robot_lob_aim(robot);
		return;
	case BURNS_ROBOT_LOB_THROW:
		burns_robot_lob_throw(robot);
		return;
	case BURNS_ROBOT_LOB_RECOVER:
		burns_robot_lob_recover(robot);
		return;
	case BURNS_ROBOT_LOB_END:
		burns_robot_lob_end(robot);
		return;
	}
}

/* Takes its throwing look by form, slowing (forms 2-4) or stopping. */
void burns_robot_lob_aim(struct object *robot)
{
	uint8_t look = 0;

	look = ((robot->burns_robot.form_base + robot->burns_robot.form_extra) << 1) + 0x1Cu;
	burns_robot_set_look(robot, look);
	robot->burns_robot.step++;
	if (robot->burns_robot.form_base == 2u)
	{
		burns_robot_slow_down(robot);
		return;
	}
	burns_robot_stop(robot);
}

/* At its frame throws a bomb at 2 pixels a frame the way it faces, its y speed by the count of bombs
   thrown. */
void burns_robot_lob_throw(struct object *robot)
{
	uint32_t slot_found = 0;
	uint8_t turned_part = 0;
	struct object *bomb = NULL;

	if ((robot->animation_flags & ANIMATION_MARK) == 0u)
		return;
	vector_find_free_slot(2u, &bomb, &slot_found);
	if (slot_found == 0u)
	{
		robot->burns_robot.step++;
		return;
	}
	bomb->flags = OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_IN_AIR;
	ram.lob_speed = 0x200;
	turned_part = 9u;
	bomb->attributes = robot->attributes & OBJECT_FACES_LEFT;
	if (bomb->attributes != 0u)
	{
		turned_part -= 0x80u;
		ram.lob_speed = -ram.lob_speed;
	}
	turned_part = turned_part + robot->burns_robot.form_base + robot->burns_robot.form_extra;
	burns_robot_place_part(robot, bomb, turned_part);
	bomb->x_speed = ram.lob_speed;
	bomb->y_speed = burns_robot_shot_y_speeds[robot->burns_robot.bombs_lobbed];
	robot->burns_robot.step++;
}

/* When its animation ends, its look after the throw. */
void burns_robot_lob_recover(struct object *robot)
{
	uint8_t look = 0;

	if ((robot->animation_flags & ANIMATION_ENDED) == 0u)
		return;
	look = ((robot->burns_robot.form_base + robot->burns_robot.form_extra) << 1) + 0x1Du;
	burns_robot_set_look(robot, look);
	robot->burns_robot.step++;
}

/* When its animation ends, form 4 throws again up to three bombs; then walks at a target. */
void burns_robot_lob_end(struct object *robot)
{
	if ((robot->animation_flags & ANIMATION_ENDED) == 0u)
		return;
	if ((uint8_t)(robot->burns_robot.form_base + robot->burns_robot.form_extra) == 4u)
	{
		if ((int8_t)++robot->burns_robot.bombs_lobbed < 3)
		{
			robot->burns_robot.step = 0u;
			return;
		}
	}
	burns_robot_start_walking(robot);
	burns_robot_choose_target(robot);
}

/* Gloating with no target (a player down or none to go for): waits for a player, then walks on. */
void burns_robot_gloat(struct object *robot)
{
	switch (robot->burns_robot.step & 0x7Fu)
	{
	case BURNS_ROBOT_GLOAT_UNTIL_PLAYER:
		burns_robot_gloat_until_player(robot);
		return;
	case BURNS_ROBOT_GLOAT_END:
		burns_robot_gloat_end(robot);
		return;
	}
}

/* Stands (but in forms 2-4) until there is a player to go for, then can be hit again and waits 32
   frames. */
void burns_robot_gloat_until_player(struct object *robot)
{
	uint8_t ignored8 = 0;
	struct object *ignored_object = NULL;
	uint32_t player_found = 0;

	if (robot->burns_robot.form_base != 2u)
		burns_robot_stop(robot);
	find_nearest_player(robot, &ignored_object, ignored8, &ignored8, &player_found);
	if (player_found)
	{
		robot->flags |= OBJECT_HITTABLE;
		robot->burns_robot.wait_frames = 0x20u;
		robot->burns_robot.step++;
	}
}

/* After 32 frames walks at a target. */
void burns_robot_gloat_end(struct object *robot)
{
	if (--robot->burns_robot.wait_frames != 0u)
		return;
	burns_robot_start_walking(robot);
	burns_robot_choose_target(robot);
}

/* When a player's blow hits it, lets go of its held part and takes the blow. */
void burns_robot_check_hit(struct object *robot)
{
	if ((robot->flags & OBJECT_WAS_HIT) != 0u && robot->hit != HIT_NONE && (robot->hit & 0x80u) == 0u)
	{
		robot->burns_robot.holding_part = 0u;
		burns_robot_take_hit(robot);
	}
}

/* Form 0: facing its target, lobs bombs when they are due and it is in the middle, else attacks a target
   in reach (its second attack by chance); carry when it does. */
void burns_robot_decide_form_0(struct object *robot, uint32_t *p_action_started)
{
	uint32_t action_started = 0;

	burns_robot_facing_target(robot, &action_started);
	if (action_started)
	{
		action_started = burns_robot_lob_due(robot);
		if (action_started == 0u)
		{
			ram.reach_x = 0x58;
			ram.reach_y = 0x12;
			burns_robot_target_in_reach(robot, &action_started);
			if (action_started)
			{
				if (ram.random_number < burns_robot_second_attack_chances_by_players[ram.player_count - 1])
				{
					ram.chosen_attack = 1u;
					burns_robot_start_attack(robot, &action_started);
				}
				else
				{
					ram.chosen_attack = 0u;
					burns_robot_start_attack(robot, &action_started);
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
				burns_robot_target_in_reach(robot, &action_started);
				if (action_started)
				{
					if (ram.random_number < burns_robot_second_attack_chances_by_players[ram.player_count - 1])
					{
						ram.chosen_attack = 1u;
						burns_robot_start_attack(robot, &action_started);
					}
					else
					{
						ram.chosen_attack = 0u;
						burns_robot_start_attack(robot, &action_started);
					}
				}
			}
		}
	}
	*p_action_started = action_started;
}

/* Form 1: as form 0, and fires a volley at a target in line across but further back once 128 frames have
   passed since the last. */
uint32_t burns_robot_decide_form_1(struct object *robot)
{
	struct object *target = NULL;
	uint32_t action_started = 0;

	burns_robot_facing_target(robot, &action_started);
	if (action_started)
	{
		target = OBJECT(robot->burns_robot.target_player);
		if (burns_robot_lob_due(robot))
		{
			if (burns_robot_in_middle(robot))
				return burns_robot_start_lob(robot);
		}
		ram.reach_x = 0x58;
		action_started = burns_robot_target_across(robot, target);
		if (action_started == 0u)
		{
			if (robot->burns_robot.volley_frames >= 0x80)
			{
				ram.reach_y = 0x22;
				action_started = burns_robot_target_in_depth(robot, target);
				if (action_started)
				{
					action_started = burns_robot_in_middle(robot);
					if (action_started)
					{
						burns_robot_face_target(robot);
						robot->flags |= OBJECT_INVULNERABLE;
						robot->burns_robot.attack_choice = 1u;
						robot->burns_robot.volley_frames = 0;
						robot->burns_robot.wait_frames = 0u;
						robot->burns_robot.shots_fired = 0u;
						burns_robot_set_look(robot, 0x29u);
						robot->state = BURNS_ROBOT_VOLLEY;
						robot->burns_robot.step = 0u;
						action_started = 1u;
					}
				}
			}
		}
		else
		{
			ram.reach_y = 0x12;
			burns_robot_target_in_reach(robot, &action_started);
			if (action_started)
			{
				ram.chosen_attack = 0u;
				burns_robot_start_attack(robot, &action_started);
				return action_started;
			}
		}
	}
	return action_started;
}

/* Forms 2-4: as form 0, and holds out its part when burns_robot_held_part_times have passed (not form
   4). */
void burns_robot_decide_late_forms(struct object *robot, uint32_t *p_action_started)
{
	uint32_t action_started = 0;
	int16_t held_part_time = 0;

	burns_robot_facing_target(robot, &action_started);
	if (action_started)
	{
		action_started = burns_robot_lob_due(robot);
		if (action_started == 0u)
		{
			ram.reach_x = 0x58;
			ram.reach_y = 0x12;
			burns_robot_target_in_reach(robot, &action_started);
			if (action_started == 0u)
			{
				if (robot->burns_robot.form_extra != 2u)
				{
					held_part_time = burns_robot_held_part_times[(((robot->burns_robot.form_extra << 2) + ram.rank) & 0x1Eu) / 2u];
					if (held_part_time <= robot->burns_robot.part_frames)
					{
						robot->burns_robot.part_frames = 0;
						if (ram.player_count >= 3u)
							robot->flags |= OBJECT_INVULNERABLE;
						robot->burns_robot.wait_frames = 0u;
						robot->state = BURNS_ROBOT_PART_ATTACK;
						robot->burns_robot.step = 0u;
					}
				}
			}
			else
			{
				ram.chosen_attack = 0u;
				burns_robot_start_attack(robot, &action_started);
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
				burns_robot_target_in_reach(robot, &action_started);
				if (action_started == 0u)
				{
					if (robot->burns_robot.form_extra != 2u)
					{
						held_part_time = burns_robot_held_part_times[(((robot->burns_robot.form_extra << 2) + ram.rank) & 0x1Eu) / 2u];
						if (held_part_time <= robot->burns_robot.part_frames)
						{
							robot->burns_robot.part_frames = 0;
							if (ram.player_count >= 3u)
								robot->flags |= OBJECT_INVULNERABLE;
							robot->burns_robot.wait_frames = 0u;
							robot->state = BURNS_ROBOT_PART_ATTACK;
							robot->burns_robot.step = 0u;
						}
					}
				}
				else
				{
					ram.chosen_attack = 0u;
					burns_robot_start_attack(robot, &action_started);
				}
			}
		}
	}
	*p_action_started = action_started;
}

/* Carry when it faces its target. */
void burns_robot_facing_target(struct object *robot, uint32_t *p_facing)
{
	struct object *target = NULL;
	uint32_t facing = 0;

	target = OBJECT(robot->burns_robot.target_player);
	if ((int16_t)robot->x < (int16_t)target->x)
	{
		facing = (robot->attributes & OBJECT_FACES_LEFT) == 0u;
	}
	else
		facing = (robot->attributes & OBJECT_FACES_LEFT) != 0u;
	*p_facing = facing;
}

/* Walks in its walking direction at its form's speed for the rank, facing it. */
void burns_robot_walk(struct object *robot)
{
	const uint8_t *speeds = NULL;

	speeds = burns_robot_walk_speeds[robot->burns_robot.form_base + robot->burns_robot.form_extra];
	vector_set_speed_by_direction(robot, robot->burns_robot.walk_direction, speeds[ram.rank >> 1]);
	burns_robot_face_target(robot);
}

/* Keeps its target for 64 frames, taking the nearest player when the target is gone or down; with none
   it starts gloating. */
uint32_t burns_robot_choose_target(struct object *robot)
{
	uint8_t ignored8 = 0;
	uint32_t player_found = 0;
	struct object *current_target = NULL, *target_player = NULL;

	find_nearest_player(robot, &target_player, ignored8, &ignored8, &player_found);
	if (player_found == 0u)
		return burns_robot_start_gloating(robot);
	current_target = OBJECT(robot->burns_robot.target_player);
	if (current_target->flags == OBJECT_FREE || (current_target->state & 0x80u) != 0u || robot->burns_robot.target_frames == 0u)
	{
		robot->burns_robot.target_frames = 0x40u;
		robot->burns_robot.target_player = ADDRESS(target_player);
		return 0u;
	}
	robot->burns_robot.target_frames--;
	return 0u;
}

/* Aims at the place beside its target on its own side (the other side when that is a wall), and notes
   the direction to the target. */
void burns_robot_aim_at_target(struct object *robot)
{
	uint32_t no_floor = 0;
	uint8_t cell = 0, side = 0, aim_offset = 0;
	struct object *target = NULL;

	target = OBJECT(robot->burns_robot.target_player);
	if ((int16_t)target->x < (int16_t)robot->x)
		side = 0x40u;
	else
		side = 0xC0u;
	aim_offset = side;
	vector_floor_at_offset(target, side, &cell, &no_floor);
	if ((cell & 0x80u) != 0u)
		aim_offset = -aim_offset;
	robot->burns_robot.aim = vector_direction_to_offset(robot, target, aim_offset);
	robot->burns_robot.target_heading = vector_direction_to(robot, target);
}

/* Faces left or right by the direction to its target. */
void burns_robot_face_target(struct object *robot)
{
	if (robot->burns_robot.target_heading >= 0x40u && robot->burns_robot.target_heading < 0xC0u)
	{
		robot->attributes |= OBJECT_FACES_LEFT;
		return;
	}
	robot->attributes &= ~OBJECT_FACES_LEFT;
}

/* Takes look A of burns_robot_animations: its kind and animation. */
uint16_t burns_robot_set_look(struct object *robot, uint8_t look)
{
	uint8_t look_kind = 0;

	look_kind = burns_robot_animations[look].kind;
	robot->animation = burns_robot_animations[look].animation | ANIMATION_RESTART;
	robot->kind = look_kind;
	return (look_kind << 8) | robot->animation;
}

/* Takes box A of burns_robot_hit_boxes: its hit, sizes and offsets. */
void burns_robot_set_box(struct object *self, uint8_t box_number)
{
	const struct hit_box *box_record = NULL;

	box_record = burns_robot_hit_boxes[box_number];
	self->damage = box_record->damage;
	self->attack = box_record->attack;
	self->box_width = box_record->box_width;
	self->box_depth = box_record->box_depth;
	self->box_height = box_record->box_height;
	self->box_dx = box_record->box_dx;
	self->box_dy = box_record->box_dy;
	self->box_dz = box_record->box_dz;
}

/* Sets p_in_reach when its target is within 248 pixels across and up to 250 further down the screen. */
void burns_robot_target_in_reach(struct object *robot, uint32_t *p_in_reach)
{
	uint32_t in_reach = 0;
	struct object *target = NULL;

	target = OBJECT(robot->burns_robot.target_player);
	in_reach = burns_robot_target_across(robot, target);
	if (in_reach)
		in_reach = burns_robot_target_in_depth(robot, target);
	*p_in_reach = in_reach;
}

/* Carry when U is up to FA further down the screen than it. */
uint32_t burns_robot_target_in_depth(struct object *robot, struct object *target)
{
	int16_t difference_y = 0;

	difference_y = target->y - robot->y;
	if (difference_y < 0 || ram.reach_y < difference_y)
		return 0u;
	return 1u;
}

/* True when the target is no farther across from the robot than reach_x. */
uint32_t burns_robot_target_across(struct object *robot, struct object *target)
{
	int16_t across = 0;

	across = robot->x - target->x;
	if (ram.reach_x < (int16_t)(across < 0 ? -across : across))
		return 0u;
	return 1u;
}

/* Back to walking: can be hit and hurt, its body's box, its form's walking handler. */
void burns_robot_start_walking(struct object *robot)
{
	robot->flags = (robot->flags | OBJECT_HITTABLE) & ~OBJECT_INVULNERABLE;
	burns_robot_set_box(robot, robot->burns_robot.form_base);
	robot->state = 1u + robot->burns_robot.form_base;
	robot->burns_robot.step = 0u;
	robot->burns_robot.wait_frames = 0u;
}

/* Mr. Burns gloats, with his voice and gloating look; the robot can not be hit meanwhile. */
uint32_t burns_robot_start_gloating(struct object *robot)
{
	uint8_t look = 0;

	vector_queue_sound(VOICE_BURNS_GLOATS);
	robot->state = BURNS_ROBOT_GLOAT;
	robot->burns_robot.step = 0u;
	look = 0xFu + robot->burns_robot.form_base + robot->burns_robot.form_extra;
	burns_robot_set_look(robot, look);
	robot->flags &= ~OBJECT_HITTABLE;
	return 1u;
}

/* Takes a blow: a spark on the player, a sound, no hit box; at or below its form's beaten health for the
   players in the game its form breaks, else it is hurt. */
void burns_robot_take_hit(struct object *robot)
{
	struct object *striker = NULL;

	striker = OBJECT(robot->hit_by);
	striker->player.blow_landed = 1;
	striker->player.object_hit = ADDRESS(robot);
	robot->flags &= ~(OBJECT_HITTABLE | OBJECT_INVULNERABLE);
	if (robot->burns_robot.form_base != 2u)
		burns_robot_stop(robot);
	vector_queue_sound(SOUND_BOSS_HIT);
	burns_robot_set_box(robot, 0u);
	if (robot->vitality <= *DATA_OF(STAGE_8_BOSSES_DATA, uint8_t, burns_robot_beaten_healths[robot->burns_robot.form_base + robot->burns_robot.form_extra] + ram.player_count - 1))
	{
		robot->points = OBJECT(robot->hit_by)->shadow_player & ~SHADOW;
		robot->flags &= ~OBJECT_HITTABLE;
		robot->state = 0xFEu - robot->burns_robot.form_base - robot->burns_robot.form_extra;
		robot->burns_robot.step = BURNS_ROBOT_HURT_FLASH;
		return;
	}
	robot->state = BURNS_ROBOT_HURT;
	robot->burns_robot.step = 0u;
}

/* Starts its form's chosen attack, at once by chance or after being hurt, else after a 32-frame wait;
   gloats when its target is down. */
void burns_robot_start_attack(struct object *robot, uint32_t *p_action_started)
{
	uint32_t action_started = 0;
	struct object *target = NULL;

	robot->burns_robot.attack_choice = ram.chosen_attack;
	target = OBJECT(robot->burns_robot.target_player);
	if ((target->state & 0x80u) != 0u)
		action_started = burns_robot_start_gloating(robot);
	else
	{
		robot->state = (robot->burns_robot.form_base << 1) + robot->burns_robot.attack_choice + 6u;
		burns_robot_set_look(robot, robot->burns_robot.form_base + robot->burns_robot.form_extra);
		robot->burns_robot.step = 0u;
		robot->burns_robot.wait_frames = 0u;
		target = OBJECT(burns_robot_quick_attack_chances[robot->burns_robot.form_extra + robot->burns_robot.form_base]);
		if (ram.random_number < QUICK_ATTACK_CHANCE(ADDRESS(target) + ram.player_count - 1) || (uint8_t)(robot->burns_robot.health_mark - robot->vitality) > 0xCu)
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
	*p_action_started = action_started;
}

/* Starts lobbing bombs, facing its target, safe meanwhile. */
uint32_t burns_robot_start_lob(struct object *robot)
{
	robot->burns_robot.lob_frames = 0;
	robot->burns_robot.bombs_lobbed = 0u;
	robot->burns_robot.wait_frames = 0u;
	burns_robot_face_target(robot);
	robot->flags |= OBJECT_INVULNERABLE;
	robot->state = BURNS_ROBOT_LOB_BOMBS;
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
	robot->x_speed = robot->x_speed >> 2;
	robot->y_speed = robot->y_speed >> 2;
}

/* Sets up the new object U as part A of burns_robot_part_records at the robot's place (turned round when
   A has bit 7): its offsets, type, kind and animation. */
void burns_robot_place_part(struct object *self, struct object *part, uint8_t part_code)
{
	int16_t shift_x = 0;
	const struct part *part_record = NULL;

	ram.part_dx &= 0xFFu;
	ram.placed_part_number = part_code;
	if ((part_code & 0x80u) != 0u)
	{
		part->attributes = OBJECT_FACES_LEFT;
		part_code &= 0x7Fu;
	}
	part_record = &burns_robot_part_records[part_code];
	ram.part_dx_low = part_record->dx;
	part->y = part_record->dy + self->y;
	part->z = part_record->dz + self->z;
	part->type = part_record->type;
	part->kind = part_record->kind;
	part->animation = part_record->animation;
	shift_x = ram.part_dx;
	if (ram.placed_part_number < 0)
		shift_x = -shift_x;
	part->x = shift_x + self->x;
}

/* Carry when its x is within 40-180. */
uint32_t burns_robot_in_middle(struct object *robot)
{
	int16_t robot_x = 0;

	robot_x = robot->x;
	if (robot_x < 0x40 || robot_x > 0x180)
		return 0u;
	return 1u;
}

/* Carry when the frames since its last bombs pass burns_robot_shot_times for the rank and form. */
uint32_t burns_robot_lob_due(struct object *robot)
{
	int16_t lob_time = 0;

	lob_time = burns_robot_shot_times[((ram.rank + robot->burns_robot.form_base + robot->burns_robot.form_extra) & 0x1Eu) / 2u];
	if (lob_time < robot->burns_robot.lob_frames)
		return 1u;
	return 0u;
}

/* Its three attack timers back to 0. */
void burns_robot_reset_timers(struct object *robot)
{
	robot->burns_robot.lob_frames = 0;
	robot->burns_robot.volley_frames = 0;
	robot->burns_robot.part_frames = 0;
}
