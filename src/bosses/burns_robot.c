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
	robot->burns_robot.lob_frames++;
	robot->burns_robot.volley_frames++;
	robot->burns_robot.part_frames++;
	if (robot->state != 0xF9)
		burns_robot_check_hit(robot);
	switch (robot->state & 0x7F)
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
	case BURNS_ROBOT_FINAL_DEFEAT & 0x7F:
		burns_robot_final_defeat(robot);
		break;
	case BURNS_ROBOT_FORM_3_BROKEN & 0x7F:
		burns_robot_form_3_broken(robot);
		break;
	case BURNS_ROBOT_FORM_2_BROKEN & 0x7F:
		burns_robot_form_2_broken(robot);
		break;
	case BURNS_ROBOT_FORM_1_BROKEN & 0x7F:
		burns_robot_form_1_broken(robot);
		break;
	case BURNS_ROBOT_FORM_0_BROKEN & 0x7F:
		burns_robot_form_0_broken(robot);
		break;
	case BURNS_ROBOT_HURT & 0x7F:
		burns_robot_hurt(robot);
		break;
	}
	if (robot->state == BURNS_ROBOT_ENTRANCE)
		return;
	int16_t look_ahead = robot->x_speed;
	if (look_ahead < 0)
		look_ahead -= PIXELS(1) / 8;
	else
		look_ahead += PIXELS(1) / 8;
	ram.floor_probe_dx = look_ahead;
	ram.wall_probe_dx = look_ahead;
	ram.floor_probe_dy = 0;
	if (floor_at_scratch_offset(robot) & 0x80)
	{
		robot->burns_robot.walk_direction = TURN / 2 - robot->burns_robot.walk_direction;
		burns_robot_stop(robot);
		return;
	}
	if (vector_floor_ahead_y(robot) & 0x80)
	{
		robot->burns_robot.walk_direction = -robot->burns_robot.walk_direction;
		burns_robot_stop(robot);
		return;
	}
	ram.floor_probe_dx = ram.wall_probe_dx;
	ram.floor_probe_dy = robot->y_speed;
	if (floor_at_scratch_offset(robot) >= 0)
		return;
	robot->burns_robot.walk_direction -= TURN / 2;
	burns_robot_stop(robot);
}

/* Its last form broken: drops Maggie's object, walks to it, stops and lets Mr. Burns out, then is gone. */
void burns_robot_final_defeat(struct object *robot)
{
	switch (robot->burns_robot.step & 0x7F)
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
	robot->animation = ANIMATION_RESTART | 4;
	struct object *maggie_object;
	vector_find_free_slot(1, &maggie_object);
	maggie_object->type = -25;
	maggie_object->x = 1056 - ram.camera_x;
	maggie_object->y = 168 + ram.camera_y;
	set_burns_robot_maggie(robot, maggie_object);
	robot->burns_robot.wait_frames = 192;
	robot->burns_robot.walk_frames = 256;
	robot->burns_robot.step++;
}

/* Walks to Maggie's object, staggering; once there (or out of time) it sounds off and moves to the next
   step. */
void burns_robot_walk_to_maggie(struct object *robot)
{
	struct object *object = burns_robot_maggie_of(robot);

	if (robot->burns_robot.wait_frames != 0)
		robot->burns_robot.wait_frames--;
	else
	{
		if (--robot->burns_robot.walk_frames == 0)
		{
			vector_queue_sound(SOUND_BREAKS_IN_PIECES);
			robot->burns_robot.step++;
			return;
		}
		int16_t distance = robot->x - object->x;
		if ((int16_t)(distance < 0 ? -distance : distance) <= 32)
		{
			distance = robot->y - object->y;
			if ((int16_t)(distance < 0 ? -distance : distance) <= 32)
			{
				vector_queue_sound(SOUND_BREAKS_IN_PIECES);
				robot->burns_robot.step++;
				return;
			}
		}
	}
	robot->burns_robot.aim = vector_direction_to(robot, object);
	burns_robot_steer(robot);
	ram.stagger_speed = PIXELS(3);
	if (ram.frame_count & 1)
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
	if (!(robot->animation_flags & ANIMATION_ENDED))
		return;
	struct object *burns_object;
	vector_find_free_slot(1, &burns_object);
	burns_robot_place_part(robot, burns_object, 7);
	burns_object->flags = OBJECT_SHOWN;
	struct object *maggie_object = burns_robot_maggie_of(robot);
	set_burns(maggie_object, burns_object);
	set_mr_burns_maggie(burns_object, maggie_object);
	robot->kind = KIND_BURNS_ROBOT_5;
	robot->animation = ANIMATION_RESTART | 9;
	robot->burns_robot.step++;
}

/* When its animation ends, gives its score and is gone. */
void burns_robot_leave(struct object *robot)
{
	if (robot->animation_flags & ANIMATION_ENDED)
	{
		robot->points |= POINTS_DUE | 1;
		robot->flags = OBJECT_FREE;
	}
}

/* Form 3 broken: slows, sheds its pieces and goes on as form 4. */
void burns_robot_form_3_broken(struct object *robot)
{
	switch (robot->burns_robot.step & 0x7F)
	{
	case BURNS_ROBOT_START_BREAKING:
		burns_robot_start_breaking(robot);
		return;
	case BURNS_ROBOT_SHED_FORM_3:
		burns_robot_shed_form_3(robot);
		return;
	}
}

/* Begins the robot's form: that form's health, its timers back to 0, walking at a target. */
static void burns_robot_begin_form(struct object *robot)
{
	robot->vitality = burns_robot_healths[robot->burns_robot.form_base + robot->burns_robot.form_extra];
	robot->burns_robot.health_mark = robot->vitality;
	burns_robot_reset_timers(robot);
	burns_robot_start_walking(robot);
	burns_robot_choose_target(robot);
}

/* At its frame: the next music, pieces 3 and 4 fly off both ways, and it goes on as the next form with
   that form's health, walking at a target. */
void burns_robot_shed_form_3(struct object *robot)
{
	if (!(robot->animation_flags & ANIMATION_MARK))
		return;
	ram.boss_arrived++;
	struct object *piece = burns_robot_throw_piece(robot, 3);
	piece->x_speed = PIXELS(1);
	piece = burns_robot_throw_piece(robot, 0x83);
	piece->x_speed = -PIXELS(1);
	piece = burns_robot_throw_piece(robot, 4);
	piece->x = 0;
	piece->x_speed = PIXELS(1);
	piece = burns_robot_throw_piece(robot, 0x84);
	piece->x_speed = -PIXELS(1);
	robot->burns_robot.form_extra++;
	burns_robot_begin_form(robot);
}

/* Throws off the robot's part piece_number as a scenery piece, up at 5 pixels a frame. */
struct object *burns_robot_throw_piece(struct object *robot, uint8_t piece_number)
{
	struct object *piece;

	vector_find_free_slot(1, &piece);
	burns_robot_place_part(robot, piece, piece_number);
	piece->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
	piece->z_speed = PIXELS(5);
	return piece;
}

/* Form 2 broken: slows, sheds its pieces and goes on as form 3. */
void burns_robot_form_2_broken(struct object *robot)
{
	switch (robot->burns_robot.step & 0x7F)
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
	burns_robot_set_look(robot, 10 + robot->burns_robot.form_base + robot->burns_robot.form_extra);
	vector_queue_sound(SOUND_BREAKS_IN_PIECES);
	burns_robot_slow_down(robot);
	robot->burns_robot.step++;
}

/* At its frame: pieces 2 fly off, and it goes on as the next form with that form's health, walking at a
   target. */
void burns_robot_shed_form_2(struct object *robot)
{
	uint8_t shed_frame = robot->animation_flags & ANIMATION_MARK;

	if (shed_frame == 0)
		return;
	struct object *piece = burns_robot_throw_piece_2(robot, shed_frame);
	piece->x = robot->x + 32;
	piece->x_speed = PIXELS(1) / 2;
	piece = burns_robot_throw_piece_2(robot, 0x82);
	piece->x_speed = -PIXELS(1);
	piece = burns_robot_throw_piece_2(robot, 2);
	piece->x_speed = PIXELS(1);
	robot->burns_robot.form_extra++;
	burns_robot_begin_form(robot);
}

/* Throws off the robot's part piece_number, up at 5 pixels a frame (as burns_robot_throw_piece). */
struct object *burns_robot_throw_piece_2(struct object *robot, uint8_t piece_number)
{
	return burns_robot_throw_piece(robot, piece_number);
}

/* Form 1 broken: shakes, sheds its pieces, falls, lies, and gets up as form 2. */
void burns_robot_form_1_broken(struct object *robot)
{
	switch (robot->burns_robot.step & 0x7F)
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

/* Shakes the robot from side to side until its animation's mark, then stops it 32 higher. True while it
   shakes. */
static bool burns_robot_shake(struct object *robot)
{
	if (!(robot->animation_flags & ANIMATION_MARK))
	{
		robot->x_speed = PIXELS(3);
		if (ram.frame_count & 1)
			robot->x_speed = -robot->x_speed;
		return true;
	}
	robot->x_speed = 0;
	robot->z += 32;
	return false;
}

/* At its frame: stops, rises 32, throws off pieces 1 both ways, and takes its falling look. */
void burns_robot_shed_form_1(struct object *robot)
{
	if (burns_robot_shake(robot))
		return;
	struct object *piece = burns_robot_throw_piece_3(robot, 0x81);
	piece->x_speed = PIXELS(1);
	piece->y_speed = -PIXELS(1) / 4;
	piece->z_speed = PIXELS(5);
	piece = burns_robot_throw_piece_3(robot, 1);
	piece->x_speed = -PIXELS(1);
	piece->y_speed = -PIXELS(1) / 8;
	piece->z_speed = PIXELS(3);
	burns_robot_set_look(robot, 20);
	robot->burns_robot.step++;
}

/* Puts in piece A, shown. */
struct object *burns_robot_throw_piece_3(struct object *robot, uint8_t piece_number)
{
	struct object *piece;

	vector_find_free_slot(1, &piece);
	burns_robot_place_part(robot, piece, piece_number);
	piece->flags = OBJECT_SHOWN;
	return piece;
}

/* Form 0 broken: shakes, sheds its pieces, falls, lies, and gets up as form 1. */
void burns_robot_form_0_broken(struct object *robot)
{
	switch (robot->burns_robot.step & 0x7F)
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
	robot->burns_robot.wait_frames = 64;
	robot->burns_robot.step++;
	robot->x_speed = PIXELS(3);
	if (ram.frame_count & 1)
		robot->x_speed = -robot->x_speed;
}

/* After the shaking: the music moves on (except in form 1), with a sound and its breaking look. */
void burns_robot_broken_cry(struct object *robot)
{
	if (--robot->burns_robot.wait_frames != 0)
	{
		robot->x_speed = PIXELS(3);
		if (ram.frame_count & 1)
			robot->x_speed = -robot->x_speed;
		return;
	}
	if (robot->burns_robot.form_base != 1)
		ram.boss_arrived++;
	vector_queue_sound(SOUND_BREAKS_IN_PIECES);
	burns_robot_set_look(robot, 10 + robot->burns_robot.form_base + robot->burns_robot.form_extra);
	robot->burns_robot.step++;
}

/* At its frame: stops, rises 32, throws off pieces 0 both ways, and takes its falling look. */
void burns_robot_shed_form_0(struct object *robot)
{
	if (burns_robot_shake(robot))
		return;
	struct object *piece = burns_robot_throw_piece_4(robot, 0);
	piece->x_speed = PIXELS(1);
	piece = burns_robot_throw_piece_4(robot, 0x80);
	piece->x_speed = -PIXELS(1);
	burns_robot_set_look(robot, 20);
	robot->burns_robot.step++;
}

/* Falls to the floor, then lies 128 frames. */
void burns_robot_fall_down(struct object *robot)
{
	if (vector_apply_gravity(robot))
	{
		robot->burns_robot.wait_frames = 128;
		robot->burns_robot.step++;
	}
}

/* Lying broken: the next music (but in form 1), then its lying look. */
void burns_robot_lie_broken(struct object *robot)
{
	if (--robot->burns_robot.wait_frames != 0)
		return;
	if (robot->burns_robot.form_base != 1)
		ram.boss_arrived++;
	burns_robot_set_look(robot, 21 + robot->burns_robot.form_base + robot->burns_robot.form_extra);
	robot->burns_robot.step++;
}

/* When its animation ends, rises as its next form, with Mr. Burns' voice. */
void burns_robot_rise_as_next_form(struct object *robot)
{
	if (!(robot->animation_flags & ANIMATION_ENDED))
		return;
	robot->burns_robot.form_base++;
	burns_robot_set_look(robot, robot->burns_robot.form_base);
	vector_queue_sound(VOICE_BOSS_ARRIVES);
	robot->burns_robot.wait_frames = 64;
	robot->burns_robot.step++;
}

/* After 64 frames: its new form's health, its timers back to 0, walking at a target. */
void burns_robot_start_form(struct object *robot)
{
	if (--robot->burns_robot.wait_frames != 0)
		return;
	burns_robot_begin_form(robot);
}

/* Throws off the robot's part piece_number, up at 5 pixels a frame (as burns_robot_throw_piece). */
struct object *burns_robot_throw_piece_4(struct object *robot, uint8_t piece_number)
{
	return burns_robot_throw_piece(robot, piece_number);
}

/* Hurt by a blow: flashes and reels for 16 frames. */
void burns_robot_hurt(struct object *robot)
{
	switch (robot->burns_robot.step & 0x7F)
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
	ram.palette_request_kind = PALETTE_REQUEST_EFFECT;
	vector_palette_request(63);
	burns_robot_set_look(robot, 23 + robot->burns_robot.form_base + robot->burns_robot.form_extra);
	robot->burns_robot.wait_frames = 16;
	robot->burns_robot.step++;
}

/* When the 16 frames are up, walks at a target again. */
void burns_robot_hurt_end(struct object *robot)
{
	if (--robot->burns_robot.wait_frames != 0)
		return;
	burns_robot_start_walking(robot);
	burns_robot_choose_target(robot);
}

/* Its entrance, step by step until it can be fought. */
void burns_robot_entrance(struct object *robot)
{
	switch (robot->burns_robot.step & 0x7F)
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
	set_stage_kept_object_2(robot);
	robot->shadow_player = 1;
	robot->x = 1056 - ram.camera_x;
	robot->y = 232 + ram.camera_y;
	robot->vitality = 160;
	robot->burns_robot.health_mark = 160;
	robot->burns_robot.step++;
}

/* Waits for the stage's cue, given when the story after stage 8's first boss is over. */
void burns_robot_wait_for_story(struct object *robot)
{
	if (ram.stage_cue)
	{
		robot->burns_robot.wait_frames = 32;
		robot->burns_robot.step++;
	}
}

/* After 32 frames shows itself (look 32), harmless. */
void burns_robot_appear(struct object *robot)
{
	if (--robot->burns_robot.wait_frames != 0)
		return;
	robot->flags = OBJECT_SHOWN;
	burns_robot_set_look(robot, 50);
	burns_robot_set_box(robot, 0);
	robot->burns_robot.step++;
}

/* Steps 16 up the screen and waits 64 frames. */
void burns_robot_step_up(struct object *robot)
{
	if (!(robot->animation_flags & ANIMATION_ENDED))
	{
		robot->y -= 16;
		robot->burns_robot.wait_frames = 64;
		robot->burns_robot.step++;
	}
}

/* After its wait, Mr. Burns speaks: a speech balloon on the robot and his voice. */
void burns_robot_speak(struct object *robot)
{
	if (--robot->burns_robot.wait_frames != 0)
		return;
	struct object *balloon;
	if (vector_find_free_slot(2, &balloon))
	{
		balloon->type = 41;
		balloon->kind = KIND_SPEECH_BALLOONS;
		balloon->animation = ANIMATION_RESTART | 3;
		balloon->speech_balloon.time = 128;
		set_speaker(balloon, robot);
	}
	vector_queue_sound(VOICE_BURNS_SPEAKS);
	burns_robot_set_look(robot, 51);
	robot->burns_robot.step++;
}

/* At its frame tosses away one of its parts at full size, with a sound. */
void burns_robot_toss_part(struct object *robot)
{
	if (!(robot->animation_flags & ANIMATION_MARK))
		return;
	struct object *part;
	if (vector_find_free_slot(1, &part))
	{
		burns_robot_place_part(robot, part, 8);
		part->flags = OBJECT_SHOWN;
		part->zoom_x = NORMAL_SIZE;
		part->zoom_y = NORMAL_SIZE;
		robot->burns_robot.wait_frames = 64;
		vector_queue_sound(SOUND_FALL);
	}
	robot->burns_robot.step++;
}

/* After its wait: a sound, the boss's arrival for the music, its fighting look, and the scene's step
   moves on. */
void burns_robot_start_fight(struct object *robot)
{
	if (--robot->burns_robot.wait_frames != 0)
		return;
	vector_queue_sound(SOUND_BIG_DOOR);
	ram.boss_arrived = 1;
	uint16_t look_word = burns_robot_set_look(robot, 52);
	robot->burns_robot.step++;
	ram.step_phase++;
	ram.step_subphase = look_word >> 8;
	ram.step_countdown = look_word;
}

/* When its animation ends it can be hit and starts walking. */
void burns_robot_ready(struct object *robot)
{
	if (!(robot->animation_flags & ANIMATION_ENDED))
		return;
	burns_robot_reset_timers(robot);
	robot->flags |= OBJECT_HITTABLE;
	robot->burns_robot.step = 0;
	robot->state = BURNS_ROBOT_WALK_FORM_0;
}

/* Form 0 walking straight at its target with heavy, sounding steps, attacking when it can. */
void burns_robot_walk_form_0(struct object *robot)
{
	if (burns_robot_decide_form_0(robot))
		return;
	if (burns_robot_choose_target(robot))
		return;
	if (robot->animation != 4)
		burns_robot_set_look(robot, 5 + robot->burns_robot.form_base);
	burns_robot_aim_at_target(robot);
	robot->burns_robot.walk_direction = robot->burns_robot.aim;
	burns_robot_walk(robot);
	if (robot->animation_flags & ANIMATION_MARK)
		vector_queue_sound(SOUND_HEAVY_MOVEMENT);
}

/* Turns the robot's walking direction toward its aim by so much, and walks that way. */
static void burns_robot_turn_and_walk(struct object *robot, uint8_t turn)
{
	uint8_t aim = robot->burns_robot.aim;
	uint8_t walk_direction = robot->burns_robot.walk_direction;
	bool aim_below = ((aim - walk_direction) & 0x80) != 0;

	if (aim != walk_direction)
	{
		if (aim_below)
			turn = -turn;
		robot->burns_robot.walk_direction += turn;
	}
	burns_robot_walk(robot);
}

/* Form 1 walking at its target, turning a step at a time, with a sound every 64 frames, attacking when
   it can. */
void burns_robot_walk_form_1(struct object *robot)
{
	if (burns_robot_decide_form_1(robot))
		return;
	if (burns_robot_choose_target(robot))
		return;
	if (!(ram.frame_count & 0x3F))
		vector_queue_sound(SOUND_MACHINE_MOVES);
	if (robot->animation != 0)
		burns_robot_set_look(robot, 5 + robot->burns_robot.form_base);
	burns_robot_aim_at_target(robot);
	burns_robot_turn_and_walk(robot, 1);
}

/* Forms 2-4 walking at their target, turning 3 steps at a time, attacking when they can. */
void burns_robot_walk_late_forms(struct object *robot)
{
	if (burns_robot_decide_late_forms(robot))
		return;
	if (burns_robot_choose_target(robot))
		return;
	if (robot->animation != 1)
		burns_robot_set_look(robot, 5 + robot->burns_robot.form_base + robot->burns_robot.form_extra);
	burns_robot_aim_at_target(robot);
	burns_robot_steer(robot);
}

/* Turns its walking direction up to 3 steps toward its aim and walks that way. */
void burns_robot_steer(struct object *robot)
{
	burns_robot_turn_and_walk(robot, 3);
}

/* A swing (forms 0 and 1, and form 2's other attack): stops, winds up, hits at its frames, walks on. */
void burns_robot_swing(struct object *robot)
{
	switch (robot->burns_robot.step & 0x7F)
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
	if (robot->burns_robot.wait_frames != 0)
	{
		robot->burns_robot.wait_frames--;
		return;
	}
	vector_queue_sound(SOUND_BURNS_ROBOT_WINDS_UP);
	robot->flags |= OBJECT_INVULNERABLE;
	uint8_t look = ((robot->burns_robot.form_base + robot->burns_robot.form_extra) << 1) + 38 + robot->burns_robot.attack_choice;
	burns_robot_set_look(robot, look);
	robot->burns_robot.step++;
}

/* Hits with its attack's box at the animation's hit frames, none between; the next step when the
   animation ends. */
void burns_robot_swing_hit(struct object *robot)
{
	if (robot->animation_flags & ANIMATION_ENDED)
	{
		robot->burns_robot.step++;
		return;
	}
	uint8_t box = 0;
	if (robot->animation_flags & ANIMATION_MARK)
		box = ((robot->burns_robot.form_base + robot->burns_robot.form_extra) << 1) + robot->burns_robot.attack_choice + 3;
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
	switch (robot->burns_robot.step & 0x7F)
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
	if (!(robot->animation_flags & ANIMATION_MARK))
		return;
	struct object *shot;
	if (!vector_find_free_slot(2, &shot))
	{
		burns_robot_start_walking(robot);
		return;
	}
	shot->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
	shot->action_step = 16;
	ram.shot_speed = PIXELS(5);
	uint8_t turned_part = 5;
	shot->attributes = robot->attributes & OBJECT_FACES_LEFT;
	if (shot->attributes != 0)
	{
		turned_part -= 0x80;
		ram.shot_speed = -ram.shot_speed;
	}
	turned_part |= 5;
	burns_robot_place_part(robot, shot, turned_part);
	vector_queue_sound(SOUND_SHOT);
	shot->x_speed = ram.shot_speed;
	burns_robot_set_box(shot, 15);
	robot->burns_robot.step++;
}

/* When the animation ends: another shot until burns_robot_volleys_by_players are fired, then the
   volley's end. */
void burns_robot_volley_next(struct object *robot)
{
	if (!(robot->animation_flags & ANIMATION_ENDED))
		return;
	uint8_t players_index = ram.player_count - 1;
	if (++robot->burns_robot.shots_fired < burns_robot_volleys_by_players[players_index])
	{
		robot->animation = ANIMATION_RESTART | 14;
		robot->burns_robot.step--;
		return;
	}
	robot->animation = ANIMATION_RESTART | 12;
	robot->burns_robot.step++;
}

/* When the animation ends, walks at a target again. */
void burns_robot_volley_end(struct object *robot)
{
	if (!(robot->animation_flags & ANIMATION_ENDED))
		return;
	burns_robot_start_walking(robot);
	burns_robot_choose_target(robot);
}

/* A lunge (form 2's first attack): slows, winds up, hits, walks on. */
void burns_robot_lunge(struct object *robot)
{
	switch (robot->burns_robot.step & 0x7F)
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
	switch (robot->burns_robot.step & 0x7F)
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
	burns_robot_set_look(robot, ((robot->burns_robot.form_base + robot->burns_robot.form_extra) << 1) + 39);
	robot->burns_robot.wait_frames = 32;
	robot->burns_robot.step++;
}

/* When its animation ends, a sound and its holding look. */
void burns_robot_part_attack_raise(struct object *robot)
{
	if (!(robot->animation_flags & ANIMATION_ENDED))
		return;
	vector_queue_sound(SOUND_BURNS_ROBOT_RAISES_PART);
	burns_robot_set_look(robot, 48 + robot->burns_robot.form_extra);
	robot->burns_robot.step++;
}

/* At its frame holds out its part in front of it, harmful, for 64 frames. */
void burns_robot_part_attack_hold(struct object *robot)
{
	if (!(robot->animation_flags & ANIMATION_MARK))
		return;
	robot->flags &= ~OBJECT_INVULNERABLE;
	struct object *held_object;
	if (vector_find_free_slot(0, &held_object))
	{
		uint8_t turned_part = 14;

		if (robot->attributes & OBJECT_FACES_LEFT)
			turned_part -= 0x80;
		burns_robot_place_part(robot, held_object, turned_part);
	}
	held_object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	set_robot(held_object, robot);
	set_held_part(robot, held_object);
	burns_robot_set_box(held_object, 16);
	robot->burns_robot.wait_frames = 64;
	robot->burns_robot.holding_part = true;
	robot->burns_robot.step++;
}

/* Carries the held part along with its speeds; when the 64 frames are up lets go of it and walks at a
   target. */
void burns_robot_part_attack_carry(struct object *robot)
{
	struct object *part = held_part_of(robot);

	part->x_speed = robot->x_speed;
	part->y_speed = robot->y_speed;
	if (--robot->burns_robot.wait_frames != 0)
		return;
	robot->burns_robot.holding_part = false;
	burns_robot_start_walking(robot);
	burns_robot_choose_target(robot);
}

/* Lobs bombs: aims, throws, recovers; form 4 throws three. */
void burns_robot_lob_bombs(struct object *robot)
{
	switch (robot->burns_robot.step & 0x7F)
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
	burns_robot_set_look(robot, ((robot->burns_robot.form_base + robot->burns_robot.form_extra) << 1) + 28);
	robot->burns_robot.step++;
	if (robot->burns_robot.form_base == 2)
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
	if (!(robot->animation_flags & ANIMATION_MARK))
		return;
	struct object *bomb;
	if (!vector_find_free_slot(2, &bomb))
	{
		robot->burns_robot.step++;
		return;
	}
	bomb->flags = OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_IN_AIR;
	ram.lob_speed = PIXELS(2);
	uint8_t turned_part = 9;
	bomb->attributes = robot->attributes & OBJECT_FACES_LEFT;
	if (bomb->attributes != 0)
	{
		turned_part -= 0x80;
		ram.lob_speed = -ram.lob_speed;
	}
	burns_robot_place_part(robot, bomb, turned_part + robot->burns_robot.form_base + robot->burns_robot.form_extra);
	bomb->x_speed = ram.lob_speed;
	bomb->y_speed = burns_robot_shot_y_speeds[robot->burns_robot.bombs_lobbed];
	robot->burns_robot.step++;
}

/* When its animation ends, its look after the throw. */
void burns_robot_lob_recover(struct object *robot)
{
	if (!(robot->animation_flags & ANIMATION_ENDED))
		return;
	burns_robot_set_look(robot, ((robot->burns_robot.form_base + robot->burns_robot.form_extra) << 1) + 29);
	robot->burns_robot.step++;
}

/* When its animation ends, form 4 throws again up to three bombs; then walks at a target. */
void burns_robot_lob_end(struct object *robot)
{
	if (!(robot->animation_flags & ANIMATION_ENDED))
		return;
	if ((uint8_t)(robot->burns_robot.form_base + robot->burns_robot.form_extra) == 4)
	{
		if ((int8_t)++robot->burns_robot.bombs_lobbed < 3)
		{
			robot->burns_robot.step = 0;
			return;
		}
	}
	burns_robot_start_walking(robot);
	burns_robot_choose_target(robot);
}

/* Gloating with no target (a player down or none to go for): waits for a player, then walks on. */
void burns_robot_gloat(struct object *robot)
{
	switch (robot->burns_robot.step & 0x7F)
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
	if (robot->burns_robot.form_base != 2)
		burns_robot_stop(robot);
	uint8_t ignored_distance_low = 0;
	if (find_nearest_player(robot, &ignored_distance_low))
	{
		robot->flags |= OBJECT_HITTABLE;
		robot->burns_robot.wait_frames = 32;
		robot->burns_robot.step++;
	}
}

/* After 32 frames walks at a target. */
void burns_robot_gloat_end(struct object *robot)
{
	if (--robot->burns_robot.wait_frames != 0)
		return;
	burns_robot_start_walking(robot);
	burns_robot_choose_target(robot);
}

/* When a player's blow hits it, lets go of its held part and takes the blow. */
void burns_robot_check_hit(struct object *robot)
{
	if ((robot->flags & OBJECT_WAS_HIT) && robot->hit != HIT_NONE && !(robot->hit & 0x80))
	{
		robot->burns_robot.holding_part = false;
		burns_robot_take_hit(robot);
	}
}

/* Attacks a target in reach, by chance with its second attack. Not zero if it does. */
static bool burns_robot_attack_in_reach(struct object *robot)
{
	ram.reach_x = 88;
	ram.reach_y = 18;
	bool action_started = burns_robot_target_in_reach(robot);
	if (action_started)
	{
		ram.chosen_attack = ram.random_number < burns_robot_second_attack_chances_by_players[ram.player_count - 1];
		action_started = burns_robot_start_attack(robot);
	}
	return action_started;
}

/* Form 0: facing its target, lobs bombs when they are due and it is in the middle, else attacks a target
   in reach (its second attack by chance). True when it does. */
bool burns_robot_decide_form_0(struct object *robot)
{
	bool action_started = burns_robot_facing_target(robot);

	if (action_started)
	{
		if (!burns_robot_lob_due(robot))
			action_started = burns_robot_attack_in_reach(robot);
		else if (burns_robot_in_middle(robot))
			action_started = burns_robot_start_lob(robot);
		else
			action_started = burns_robot_attack_in_reach(robot);
	}
	return action_started;
}

/* Form 1: as form 0, and fires a volley at a target in line across but further back once 128 frames have
   passed since the last. */
bool burns_robot_decide_form_1(struct object *robot)
{
	bool action_started = burns_robot_facing_target(robot);

	if (action_started)
	{
		struct object *target = target_player_of(robot);

		if (burns_robot_lob_due(robot))
		{
			if (burns_robot_in_middle(robot))
				return burns_robot_start_lob(robot);
		}
		ram.reach_x = 88;
		action_started = burns_robot_target_across(robot, target);
		if (!action_started)
		{
			if (robot->burns_robot.volley_frames >= 128)
			{
				ram.reach_y = 34;
				action_started = burns_robot_target_in_depth(robot, target);
				if (action_started)
				{
					action_started = burns_robot_in_middle(robot);
					if (action_started)
					{
						burns_robot_face_target(robot);
						robot->flags |= OBJECT_INVULNERABLE;
						robot->burns_robot.attack_choice = 1;
						robot->burns_robot.volley_frames = 0;
						robot->burns_robot.wait_frames = 0;
						robot->burns_robot.shots_fired = 0;
						burns_robot_set_look(robot, 41);
						robot->state = BURNS_ROBOT_VOLLEY;
						robot->burns_robot.step = 0;
						action_started = true;
					}
				}
			}
		}
		else
		{
			ram.reach_y = 18;
			action_started = burns_robot_target_in_reach(robot);
			if (action_started)
			{
				ram.chosen_attack = 0;
				return burns_robot_start_attack(robot);
			}
		}
	}
	return action_started;
}

/* Attacks a target in reach; with none, holds out the form's part once its time has passed. Not zero if it
   attacks. */
static bool burns_robot_attack_or_hold_out_part(struct object *robot)
{
	ram.reach_x = 88;
	ram.reach_y = 18;
	bool action_started = burns_robot_target_in_reach(robot);
	if (!action_started)
	{
		if (robot->burns_robot.form_extra != 2)
		{
			int16_t held_part_time = burns_robot_held_part_times[(((robot->burns_robot.form_extra << 2) + ram.rank) & 0x1E) / 2];

			if (held_part_time <= robot->burns_robot.part_frames)
			{
				robot->burns_robot.part_frames = 0;
				if (ram.player_count >= 3)
					robot->flags |= OBJECT_INVULNERABLE;
				robot->burns_robot.wait_frames = 0;
				robot->state = BURNS_ROBOT_PART_ATTACK;
				robot->burns_robot.step = 0;
			}
		}
	}
	else
	{
		ram.chosen_attack = 0;
		action_started = burns_robot_start_attack(robot);
	}
	return action_started;
}

/* Forms 2-4: as form 0, and holds out its part when burns_robot_held_part_times have passed (not form
   4). */
bool burns_robot_decide_late_forms(struct object *robot)
{
	bool action_started = burns_robot_facing_target(robot);

	if (action_started)
	{
		if (!burns_robot_lob_due(robot))
			action_started = burns_robot_attack_or_hold_out_part(robot);
		else if (burns_robot_in_middle(robot))
			action_started = burns_robot_start_lob(robot);
		else
			action_started = burns_robot_attack_or_hold_out_part(robot);
	}
	return action_started;
}

/* True when it faces its target. */
bool burns_robot_facing_target(struct object *robot)
{
	if ((int16_t)robot->x < (int16_t)target_player_of(robot)->x)
		return (robot->attributes & OBJECT_FACES_LEFT) == 0;
	return (robot->attributes & OBJECT_FACES_LEFT) != 0;
}

/* Walks in its walking direction at its form's speed for the rank, facing it. */
void burns_robot_walk(struct object *robot)
{
	const uint8_t *speeds = burns_robot_walk_speeds[robot->burns_robot.form_base + robot->burns_robot.form_extra];

	vector_set_speed_by_direction(robot, robot->burns_robot.walk_direction, speeds[ram.rank >> 1]);
	burns_robot_face_target(robot);
}

/* Keeps its target for 64 frames, taking the nearest player when the target is gone or down; with none
   it starts gloating. */
bool burns_robot_choose_target(struct object *robot)
{
	uint8_t ignored_distance_low = 0;

	if (!find_nearest_player(robot, &ignored_distance_low))
		return burns_robot_start_gloating(robot);
	struct object *target_player = nearest_player_found();
	struct object *current_target = target_player_of(robot);
	if (current_target->flags == OBJECT_FREE || (current_target->state & 0x80) || robot->burns_robot.target_frames == 0)
	{
		robot->burns_robot.target_frames = 64;
		set_target_player(robot, target_player);
		return false;
	}
	robot->burns_robot.target_frames--;
	return false;
}

/* Aims at the place beside its target on its own side (the other side when that is a wall), and notes
   the direction to the target. */
void burns_robot_aim_at_target(struct object *robot)
{
	struct object *target = target_player_of(robot);
	uint8_t side;

	if ((int16_t)target->x < (int16_t)robot->x)
		side = 64;
	else
		side = -64;
	uint8_t aim_offset = side;
	if (vector_floor_at_offset(target, side) & 0x80)
		aim_offset = -aim_offset;
	robot->burns_robot.aim = vector_direction_to_offset(robot, target, aim_offset);
	robot->burns_robot.target_heading = vector_direction_to(robot, target);
}

/* Faces left or right by the direction to its target. */
void burns_robot_face_target(struct object *robot)
{
	if (robot->burns_robot.target_heading >= TURN / 4 && robot->burns_robot.target_heading < (TURN * 3) / 4)
	{
		robot->attributes |= OBJECT_FACES_LEFT;
		return;
	}
	robot->attributes &= ~OBJECT_FACES_LEFT;
}

/* Takes look A of burns_robot_animations: its kind and animation. */
uint16_t burns_robot_set_look(struct object *robot, uint8_t look)
{
	uint8_t look_kind = burns_robot_animations[look].kind;

	robot->animation = burns_robot_animations[look].animation | ANIMATION_RESTART;
	robot->kind = look_kind;
	return (look_kind << 8) | robot->animation;
}

/* Takes box A of burns_robot_hit_boxes: its hit, sizes and offsets. */
void burns_robot_set_box(struct object *self, uint8_t box_number)
{
	take_hit_box(self, burns_robot_hit_boxes[box_number]);
}

/* Sets p_in_reach when its target is within 248 pixels across and up to 250 further down the screen. */
bool burns_robot_target_in_reach(struct object *robot)
{
	struct object *target = target_player_of(robot);

	if (burns_robot_target_across(robot, target))
		return burns_robot_target_in_depth(robot, target);
	return false;
}

/* True when the target is up to reach_y further down the screen than the robot. */
bool burns_robot_target_in_depth(struct object *robot, struct object *target)
{
	int16_t difference_y = target->y - robot->y;

	return difference_y >= 0 && ram.reach_y >= difference_y;
}

/* True when the target is no farther across from the robot than reach_x. */
bool burns_robot_target_across(struct object *robot, struct object *target)
{
	int16_t across = robot->x - target->x;

	return ram.reach_x >= (int16_t)(across < 0 ? -across : across);
}

/* Back to walking: can be hit and hurt, its body's box, its form's walking handler. */
void burns_robot_start_walking(struct object *robot)
{
	robot->flags = (robot->flags | OBJECT_HITTABLE) & ~OBJECT_INVULNERABLE;
	burns_robot_set_box(robot, robot->burns_robot.form_base);
	robot->state = 1 + robot->burns_robot.form_base;
	robot->burns_robot.step = 0;
	robot->burns_robot.wait_frames = 0;
}

/* Mr. Burns gloats, with his voice and gloating look; the robot can not be hit meanwhile. */
bool burns_robot_start_gloating(struct object *robot)
{
	vector_queue_sound(VOICE_BURNS_GLOATS);
	robot->state = BURNS_ROBOT_GLOAT;
	robot->burns_robot.step = 0;
	burns_robot_set_look(robot, 15 + robot->burns_robot.form_base + robot->burns_robot.form_extra);
	robot->flags &= ~OBJECT_HITTABLE;
	return true;
}

/* Takes a blow: a spark on the player, a sound, no hit box; at or below its form's beaten health for the
   players in the game its form breaks, else it is hurt. */
void burns_robot_take_hit(struct object *robot)
{
	struct object *striker = hitter_of(robot);

	striker->player.blow_landed = 1;
	set_object_hit(striker, robot);
	robot->flags &= ~(OBJECT_HITTABLE | OBJECT_INVULNERABLE);
	if (robot->burns_robot.form_base != 2)
		burns_robot_stop(robot);
	vector_queue_sound(SOUND_BOSS_HIT);
	burns_robot_set_box(robot, 0);
	if (robot->vitality <= *DATA_OF(STAGE_8_BOSSES_DATA, uint8_t, burns_robot_beaten_healths[robot->burns_robot.form_base + robot->burns_robot.form_extra] + ram.player_count - 1))
	{
		robot->points = hitter_of(robot)->shadow_player & ~SHADOW;
		robot->flags &= ~OBJECT_HITTABLE;
		robot->state = 0xFE - robot->burns_robot.form_base - robot->burns_robot.form_extra;
		robot->burns_robot.step = BURNS_ROBOT_HURT_FLASH;
		return;
	}
	robot->state = BURNS_ROBOT_HURT;
	robot->burns_robot.step = 0;
}

/* Starts its form's chosen attack, at once by chance or after being hurt, else after a 32-frame wait;
   gloats when its target is down. */
bool burns_robot_start_attack(struct object *robot)
{
	robot->burns_robot.attack_choice = ram.chosen_attack;
	if (target_player_of(robot)->state & 0x80)
		return burns_robot_start_gloating(robot);
	robot->state = (robot->burns_robot.form_base << 1) + robot->burns_robot.attack_choice + 6;
	burns_robot_set_look(robot, robot->burns_robot.form_base + robot->burns_robot.form_extra);
	robot->burns_robot.step = 0;
	robot->burns_robot.wait_frames = 0;
	uint16_t chances = burns_robot_quick_attack_chances[robot->burns_robot.form_extra + robot->burns_robot.form_base];
	if (ram.random_number < QUICK_ATTACK_CHANCE(chances + ram.player_count - 1) || (uint8_t)(robot->burns_robot.health_mark - robot->vitality) > 12)
		robot->burns_robot.health_mark = robot->vitality;
	else
		robot->burns_robot.wait_frames = 32;
	return true;
}

/* Starts lobbing bombs, facing its target, safe meanwhile. */
bool burns_robot_start_lob(struct object *robot)
{
	robot->burns_robot.lob_frames = 0;
	robot->burns_robot.bombs_lobbed = 0;
	robot->burns_robot.wait_frames = 0;
	burns_robot_face_target(robot);
	robot->flags |= OBJECT_INVULNERABLE;
	robot->state = BURNS_ROBOT_LOB_BOMBS;
	robot->burns_robot.step = 0;
	return true;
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
	ram.part_dx &= 0xFF;
	ram.placed_part_number = part_code;
	if (part_code & 0x80)
	{
		part->attributes = OBJECT_FACES_LEFT;
		part_code &= 0x7F;
	}
	const struct part *part_record = &burns_robot_part_records[part_code];
	ram.part_dx_low = part_record->dx;
	part->y = part_record->dy + self->y;
	part->z = part_record->dz + self->z;
	part->type = part_record->type;
	part->kind = part_record->kind;
	part->animation = part_record->animation;
	int16_t shift_x = ram.part_dx;
	if (ram.placed_part_number < 0)
		shift_x = -shift_x;
	part->x = shift_x + self->x;
}

/* True when its x is within 40-180. */
bool burns_robot_in_middle(struct object *robot)
{
	int16_t robot_x = robot->x;

	return robot_x >= 64 && robot_x <= 384;
}

/* True when the frames since its last bombs pass burns_robot_shot_times for the rank and form. */
bool burns_robot_lob_due(struct object *robot)
{
	int16_t lob_time = burns_robot_shot_times[((ram.rank + robot->burns_robot.form_base + robot->burns_robot.form_extra) & 0x1E) / 2];

	return lob_time < robot->burns_robot.lob_frames;
}

/* Its three attack timers back to 0. */
void burns_robot_reset_timers(struct object *robot)
{
	robot->burns_robot.lob_frames = 0;
	robot->burns_robot.volley_frames = 0;
	robot->burns_robot.part_frames = 0;
}
