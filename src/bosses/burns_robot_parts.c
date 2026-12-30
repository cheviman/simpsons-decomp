/**
 *    Name:        bosses/burns_robot_parts.c
 *    Description: the robot's objects: the wall it breaks out of, the part it tosses, its debris, shots, bombs and held part, Mr. Burns and Maggie at the end
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* The robot's shape in stage 8's wall: runs its step. */
void burns_breakout_run(struct object *shape)
{
	switch (shape->state & 0x7Fu)
	{
	case BURNS_BREAKOUT_START:
		burns_breakout_start(shape);
		return;
	case BURNS_BREAKOUT_WAIT:
		burns_breakout_wait(shape);
		return;
	case BURNS_BREAKOUT_BREAK_WALL:
		burns_breakout_break_wall(shape);
		return;
	case BURNS_BREAKOUT_END:
		burns_breakout_end(shape);
		return;
	}
	unreachable();
}

/* The part the robot tosses away before its fight: runs its step (launch, flight). */
void burns_tossed_part_run(struct object *part)
{
	part->flags |= OBJECT_ZOOMED;
	switch (part->state & 0x7Fu)
	{
	case BURNS_TOSSED_PART_LAUNCH:
		burns_tossed_part_launch(part);
		return;
	case BURNS_TOSSED_PART_FLY:
		burns_tossed_part_fly(part);
		return;
	}
	unreachable();
}

/* A piece of the robot breaking off: runs its step (bouncing, then blinking out). */
void burns_debris_run(struct object *debris)
{
	switch (debris->state & 0x7Fu)
	{
	case BURNS_DEBRIS_BOUNCE:
	case BURNS_DEBRIS_BOUNCE_2:
	case BURNS_DEBRIS_BOUNCE_3:
		burns_debris_bounce(debris);
		return;
	case BURNS_DEBRIS_BLINK:
		burns_debris_blink(debris);
		return;
	}
	unreachable();
}

/* The same as burns_debris_run, for the other type of debris. */
void burns_debris_run_other(struct object *debris)
{
	switch (debris->state & 0x7Fu)
	{
	case BURNS_DEBRIS_BOUNCE:
	case BURNS_DEBRIS_BOUNCE_2:
	case BURNS_DEBRIS_BOUNCE_3:
		burns_debris_bounce(debris);
		return;
	case BURNS_DEBRIS_BLINK:
		burns_debris_blink(debris);
		return;
	}
	unreachable();
}

/* What falls from the beaten robot and turns into Maggie: runs its step. */
void rescued_maggie_run(struct object *maggie, uint8_t state)
{
	switch (maggie->state & 0x7Fu)
	{
	case RESCUED_MAGGIE_WAIT:
		rescued_maggie_wait();
		return;
	case RESCUED_MAGGIE_DROP:
		rescued_maggie_drop(maggie);
		return;
	case RESCUED_MAGGIE_FALL:
		rescued_maggie_fall(maggie);
		return;
	case RESCUED_MAGGIE_BOUNCE:
	case RESCUED_MAGGIE_BOUNCE_2:
	case RESCUED_MAGGIE_BOUNCE_3:
	case RESCUED_MAGGIE_BOUNCE_4:
		rescued_maggie_bounce(maggie);
		return;
	case RESCUED_MAGGIE_STOP:
		rescued_maggie_stop(maggie);
		return;
	case RESCUED_MAGGIE_POSE:
	case RESCUED_MAGGIE_POSE_2:
		rescued_maggie_pose(maggie);
		return;
	case RESCUED_MAGGIE_POSE_2_B:
	case RESCUED_MAGGIE_POSE_2_C:
		rescued_maggie_pose_2(maggie);
		return;
	case RESCUED_MAGGIE_CRAWL:
	case RESCUED_MAGGIE_CRAWL_2:
		rescued_maggie_crawl(maggie);
		return;
	case RESCUED_MAGGIE_SOUND_THEN_STOP:
		rescued_maggie_sound_then_stop(maggie);
		return;
	case RESCUED_MAGGIE_CRAWL_TO_BURNS:
		rescued_maggie_crawl_to_burns(maggie);
		return;
	case RESCUED_MAGGIE_FINISH:
		rescued_maggie_finish(maggie, state);
		return;
	}
	unreachable();
}

/* A bomb the robot throws: turned back by walls, runs its step. */
void burns_bomb_run(struct object *bomb)
{
	uint32_t no_floor = 0;
	uint8_t cell = 0;

	vector_floor_ahead_x(bomb, &cell, &no_floor);
	if ((cell & 0x80u) != 0u)
		bomb->x_speed = -bomb->x_speed;
	vector_floor_ahead_y(bomb, &cell, &no_floor);
	if ((cell & 0x80u) != 0u)
		bomb->y_speed = -bomb->y_speed;
	switch (bomb->state & 0x7Fu)
	{
	case BURNS_BOMB_FALL:
		burns_bomb_fall(bomb);
		return;
	case BURNS_BOMB_FUSE:
		burns_bomb_fuse(bomb);
		return;
	case BURNS_BOMB_BLAST:
		burns_bomb_blast(bomb);
		return;
	case BURNS_BOMB_PART_VANISH:
		burns_part_vanish(bomb);
		return;
	}
	unreachable();
}

/* A shot the robot fires: runs its step and bursts on a wall. */
void burns_shot_run(struct object *shot)
{
	uint32_t no_floor = 0;
	uint8_t cell = 0;

	switch (shot->state & 0x7Fu)
	{
	case BURNS_SHOT_ARM:
		burns_shot_arm(shot);
		break;
	case BURNS_SHOT_FLY:
		burns_shot_fly(shot);
		break;
	case BURNS_SHOT_PART_VANISH & 0x7Fu:
		burns_part_vanish(shot);
		break;
	}
	vector_floor_ahead(shot, &cell, &no_floor);
	if ((cell & 0x80u) != 0u)
	{
		burns_shot_burst(shot);
		return;
	}
}

/* The part the robot holds out in front of it: kept 48 pixels in front of the robot while it holds it,
   gone after. */
void burns_held_part_run(struct object *part)
{
	struct object *holder = NULL;

	holder = OBJECT(part->burns_held_part.robot);
	if (holder->burns_robot.holding_part == 0u)
	{
		part->flags = OBJECT_FREE;
		return;
	}
	ram.held_part_dx = 0x30;
	part->attributes = holder->attributes & OBJECT_FACES_LEFT;
	if (part->attributes != 0u)
		ram.held_part_dx = -ram.held_part_dx;
	part->x = holder->x + ram.held_part_dx;
	part->y = holder->y;
	part->x_speed = holder->x_speed;
	part->y_speed = holder->y_speed;
	part->animation_flags |= ANIMATION_DRAW_NOW;
}

/* Mr. Burns out of his beaten robot: runs his step. */
void mr_burns_run(struct object *burns, uint8_t state_number)
{
	switch (burns->state & 0x7Fu)
	{
	case MR_BURNS_APPEAR:
		mr_burns_appear(burns);
		return;
	case MR_BURNS_WAIT_FOR_BLOW:
		mr_burns_wait_for_blow(burns);
		return;
	case MR_BURNS_BEATEN:
		mr_burns_beaten(burns, state_number);
		return;
	case MR_BURNS_RELEASE_MAGGIE:
		mr_burns_release_maggie(burns);
		return;
	case MR_BURNS_SEE_MAGGIE:
		mr_burns_see_maggie(burns);
		return;
	case MR_BURNS_DONE:
		mr_burns_done();
		return;
	}
	unreachable();
}

/* Shows the robot's shape in the wall. */
void burns_breakout_start(struct object *shape)
{
	shape->flags = OBJECT_SHOWN;
	shape->kind = KIND_BURNS_ROBOT;
	shape->animation = ANIMATION_RESTART | 0x11u;
	shape->state++;
}

/* Flickers between two animations until the story after the first boss is over, then puts in the
   breaking piece. */
void burns_breakout_wait(struct object *shape)
{
	struct object *piece = NULL;
	uint32_t slot_found = 0;
	uint8_t frame_now = 0;

	if (ram.stage_cue != 0u)
	{
		vector_find_free_slot(2u, &piece, &slot_found);
		burns_robot_place_part(shape, piece, 6u);
		piece->flags = OBJECT_SHOWN;
		piece->flags = OBJECT_SHOWN;
		piece->kind = KIND_BOSS_DOORS_AND_RUBBLE;
		piece->animation = ANIMATION_RESTART | 9u;
		shape->burns_breakout.piece = ADDRESS(piece);
		shape->state++;
		return;
	}
	frame_now = ram.frame_count;
	if (frame_now == 0u)
	{
		shape->animation = ANIMATION_RESTART | 0x11u;
		return;
	}
	if (frame_now == 0x80u)
	{
		shape->animation = ANIMATION_RESTART | 0x13u;
		return;
	}
}

/* At the piece's frame knocks a hole in the wall's tiles (16 rows of 32), hides the shape and plays a
   sound. */
void burns_breakout_break_wall(struct object *shape)
{
	struct object *piece = NULL;
	uint16_t tile = 0, row_start_tile = 0;

	piece = OBJECT(shape->burns_breakout.piece);
	if ((piece->animation_flags & ANIMATION_MARK) == 0u)
		return;
	piece->y -= 0x10;
	tile = LAYER_B_AT(44, 2);
	for (ram.wall_rows_left = 0x10u; ram.wall_rows_left != 0u; ram.wall_rows_left--)
	{
		row_start_tile = tile;
		for (ram.wall_tiles_left = 0x20u; ram.wall_tiles_left != 0u; ram.wall_tiles_left--)
		{
			put_tile_colour(tile, 0u);
			put_tile(tile, 0x10u);
			tile++;
		}
		tile = row_start_tile + LAYER_COLUMNS;
	}
	shape->flags = OBJECT_HIDDEN;
	vector_queue_sound(SOUND_WALL_BREAKS);
	shape->state++;
}

/* When the piece's animation ends, both are gone. */
void burns_breakout_end(struct object *shape)
{
	struct object *piece = NULL;

	piece = OBJECT(shape->burns_breakout.piece);
	if ((piece->animation_flags & ANIMATION_ENDED) != 0u)
	{
		shape->flags = OBJECT_FREE;
		piece->flags = OBJECT_FREE;
		shape->state++;
	}
}

/* Sends the tossed part off left, up and back, for 128 frames. */
void burns_tossed_part_launch(struct object *part)
{
	part->x_speed = -0x100;
	part->z_speed = 0x100;
	part->y_speed = -0x40;
	part->burns_tossed_part.flight_frames = 0x80u;
	part->state++;
}

/* The tossed part flies off, shrinking every 4 frames, gone after 128. */
void burns_tossed_part_fly(struct object *part)
{
	if (--part->burns_tossed_part.flight_frames == 0u)
	{
		part->flags = OBJECT_FREE;
		return;
	}
	if ((ram.frame_count & 3u) == 0u)
	{
		part->zoom_x--;
		part->zoom_y--;
	}
}

/* A piece's last bounces, blinking, gone after 64 frames. */
void burns_debris_blink(struct object *debris)
{
	if (--debris->burns_debris.blink_frames == 0u)
	{
		debris->flags = OBJECT_FREE;
		return;
	}
	debris->flags |= OBJECT_SHOWN;
	if ((ram.frame_count & 1u) != 0u)
		debris->flags &= ~OBJECT_SHOWN;
	burns_debris_bounce(debris);
}

/* A piece bouncing: turned back by walls, half its height speed back up at each landing; after 3 it
   starts blinking. */
void burns_debris_bounce(struct object *debris)
{
	uint8_t ignored8 = 0;
	uint32_t no_floor = 0;

	vector_floor_ahead(debris, &ignored8, &no_floor);
	if (no_floor)
		debris->x_speed = (debris->x_speed & 0xFFu) | ((-(debris->x_speed >> 8) & 0xFFu) << 8);
	if (burns_part_fall(debris))
	{
		debris->z_speed = (debris->z_speed & 0xFFu) | (((int8_t)-(debris->z_speed >> 8) >> 1 & 0xFFu) << 8);
		if (debris->state != BURNS_DEBRIS_BLINK)
		{
			debris->state++;
			debris->burns_debris.blink_frames = 0x40u;
		}
	}
}

/* Moves the object by its height speed with gravity: carry when it is at the floor (height 0). */
uint32_t burns_part_fall(struct object *part)
{
	uint16_t new_z = 0;
	uint32_t moved_z = 0;

	part->z_speed -= 0x60u;
	moved_z = part->z_speed + (((uint16_t)part->z << 8) | part->z_fraction);
	part->z = moved_z >> 8;
	part->z_fraction = moved_z;
	new_z = moved_z >> 8;
	if (new_z == 0u || new_z >> 15)
	{
		part->z = 0;
		part->z_fraction = 0u;
		return 1u;
	}
	return 0u;
}

/* Waits until Mr. Burns is out. */
void rescued_maggie_wait(void)
{
}

/* Appears beside Mr. Burns, high up, looking like a piece of the robot. */
void rescued_maggie_drop(struct object *maggie)
{
	struct object *mr_burns = NULL;

	mr_burns = OBJECT(maggie->rescued_maggie.burns);
	maggie->flags = OBJECT_SHOWN;
	maggie->x = mr_burns->x + 0x20u;
	maggie->y = mr_burns->y;
	maggie->z = 0x100;
	maggie->kind = KIND_BURNS_ROBOT;
	maggie->animation = ANIMATION_RESTART | 2u;
	maggie->state++;
}

/* Falls; near the floor tells Mr. Burns and bounces off right and back. */
void rescued_maggie_fall(struct object *maggie)
{
	struct object *mr_burns = NULL;

	burns_part_fall(maggie);
	if (maggie->z <= 0x10)
	{
		mr_burns = OBJECT(maggie->rescued_maggie.burns);
		mr_burns->mr_burns.maggie_landed++;
		maggie->z_speed = (int16_t)-maggie->z_speed >> 1;
		maggie->x_speed = 0x300;
		maggie->y_speed = -0x80;
		maggie->state++;
	}
}

/* Bounces, half as high each time. */
void rescued_maggie_bounce(struct object *maggie)
{
	if (burns_part_fall(maggie))
	{
		maggie->z_speed = (int16_t)-maggie->z_speed >> 1;
		maggie->state++;
	}
}

/* Its sound, then stops. */
void rescued_maggie_sound_then_stop(struct object *maggie)
{
	rescued_maggie_sound(0u);
	rescued_maggie_stop(maggie);
}

/* After its wait, stops and shows as Maggie, with a sound, for 32 frames. */
void rescued_maggie_stop(struct object *maggie)
{
	if (maggie->rescued_maggie.wait_frames != 0u)
	{
		maggie->rescued_maggie.wait_frames--;
		return;
	}
	vector_queue_sound(SOUND_SHAKE);
	maggie->x_speed = 0;
	maggie->y_speed = 0;
	maggie->z_speed = 0;
	maggie->kind = KIND_MAGGIE;
	maggie->animation = ANIMATION_RESTART | 8u;
	maggie->rescued_maggie.wait_frames = 0x20u;
	maggie->state++;
}

/* After its wait, plays its next animation for 32 frames. */
void rescued_maggie_pose(struct object *maggie)
{
	if (--maggie->rescued_maggie.wait_frames == 0u)
	{
		maggie->animation = ANIMATION_RESTART | 9u;
		maggie->rescued_maggie.wait_frames = 0x20u;
		maggie->state++;
	}
}

/* After its wait, plays its next animation for 64 frames. */
void rescued_maggie_pose_2(struct object *maggie)
{
	if (--maggie->rescued_maggie.wait_frames == 0u)
	{
		maggie->animation = ANIMATION_RESTART | 7u;
		maggie->rescued_maggie.wait_frames = 0x40u;
		maggie->state++;
	}
}

/* With its sound every 16 frames; after its wait crawls left for 40 frames. */
void rescued_maggie_crawl(struct object *maggie)
{
	rescued_maggie_sound(0u);
	if (--maggie->rescued_maggie.wait_frames == 0u)
	{
		maggie->animation = ANIMATION_RESTART | 1u;
		maggie->x_speed = -0x80;
		maggie->attributes = OBJECT_FACES_LEFT;
		maggie->rescued_maggie.wait_frames = 0x28u;
		maggie->state++;
	}
}

/* Crawls on until within 96 pixels of Mr. Burns, then stops for 128 frames. */
void rescued_maggie_crawl_to_burns(struct object *maggie)
{
	struct object *mr_burns = NULL;

	rescued_maggie_sound(0u);
	mr_burns = OBJECT(maggie->rescued_maggie.burns);
	if ((int16_t)(maggie->x - mr_burns->x) <= 0x60)
	{
		maggie->animation = ANIMATION_RESTART | 6u;
		maggie->x_speed = 0;
		maggie->rescued_maggie.wait_frames = 0x80u;
		maggie->state++;
	}
}

/* After its 128 frames the step moves on (the game's end). */
void rescued_maggie_finish(struct object *maggie, uint16_t state)
{
	state = rescued_maggie_sound(state);
	if (--maggie->rescued_maggie.wait_frames == 0u)
	{
		ram.step_phase++;
		ram.step_subphase = state >> 8;
		ram.step_countdown = state;
	}
}

/* Sound 45 every 16 frames. */
uint16_t rescued_maggie_sound(uint16_t state)
{
	uint8_t phase_then_sound = 0;

	phase_then_sound = ram.frame_count & 0xFu;
	if (phase_then_sound == 0u)
	{
		state = 0x4500u;
		phase_then_sound = 0x45u;
		vector_queue_sound(state);
	}
	return (state & 0xFFu) | (phase_then_sound << 8);
}

/* A lobbed bomb falls; on landing, a sound and a fuse of 32 frames. */
void burns_bomb_fall(struct object *bomb)
{
	if (vector_apply_gravity(bomb) == 0u)
		return;
	vector_queue_sound(SOUND_BOMB_LANDS);
	bomb->animation = ANIMATION_RESTART | 7u;
	bomb->burns_bomb.fuse = 0x20u;
	bomb->state++;
}

/* Burns its fuse; touched or out of time it blows up: the screen shakes, a sound, a flash and its blast. */
void burns_bomb_fuse(struct object *bomb)
{
	if ((bomb->flags & OBJECT_WAS_HIT) != 0u)
	{
		ram.screen_shake_on = 1u;
		ram.screen_shake_kind = 0u;
		vector_queue_sound(SOUND_LIGHTNING);
		ram.palette_request_kind = PALETTE_REQUEST_WHITE_FLASH;
		vector_palette_request(0xE20u);
		bomb->animation = ANIMATION_RESTART | 9u;
		bomb->x_speed = 0;
		bomb->y_speed = 0;
		bomb->state++;
	}
	else
	{
		if (--bomb->burns_bomb.fuse == 0u)
		{
			ram.screen_shake_on = 1u;
			ram.screen_shake_kind = 0u;
			vector_queue_sound(SOUND_LIGHTNING);
			ram.palette_request_kind = PALETTE_REQUEST_WHITE_FLASH;
			vector_palette_request(0xE20u);
			bomb->animation = ANIMATION_RESTART | 9u;
			bomb->x_speed = 0;
			bomb->y_speed = 0;
			bomb->state++;
			return;
		}
	}
}

/* The blast hits with its box at its frames; gone when its animation ends. */
void burns_bomb_blast(struct object *bomb)
{
	uint8_t box = 0;

	box = 0u;
	if ((bomb->animation_flags & ANIMATION_MARK) != 0u)
		box = 0xEu;
	burns_robot_set_box(bomb, box);
	if ((bomb->animation_flags & ANIMATION_ENDED) != 0u)
		bomb->flags = OBJECT_FREE;
}

/* Gone when its animation ends (a shot's burst). */
void burns_part_vanish(struct object *part)
{
	if ((part->animation_flags & ANIMATION_ENDED) != 0u)
		part->flags = OBJECT_FREE;
}

/* A shot becomes harmful after its first 16 frames. */
void burns_shot_arm(struct object *shot)
{
	if (--shot->burns_shot.arm_frames == 0u)
	{
		shot->flags |= OBJECT_HITTABLE;
		shot->state++;
	}
}

/* A shot flies on until it touches something. */
void burns_shot_fly(struct object *shot)
{
	if ((shot->flags & OBJECT_WAS_HIT) != 0u)
	{
		burns_shot_burst(shot);
		return;
	}
}

/* The shot bursts, stopped and harmless. */
void burns_shot_burst(struct object *shot)
{
	burns_robot_stop(shot);
	shot->flags &= ~OBJECT_HITTABLE;
	shot->kind = KIND_FIREMAN_GOON;
	shot->animation = ANIMATION_RESTART | 0x13u;
	shot->state = BURNS_SHOT_PART_VANISH;
}

/* Mr. Burns is out of the robot and can be hit, for 192 frames. */
void mr_burns_appear(struct object *burns)
{
	burns->flags |= OBJECT_HITTABLE;
	burns_robot_set_box(burns, 0xDu);
	burns->mr_burns.wait_frames = 0xC0u;
	burns->state++;
}

/* Waits for a player's blow (noting who) or the end of his time; then the boss-beaten music, his voice,
   and he turns left. */
void mr_burns_wait_for_blow(struct object *burns)
{
	struct object *object = NULL;

	ram.maggie_rescuer = 0u;
	if (--burns->mr_burns.wait_frames == 0u)
	{
		vector_queue_sound(SONG_BOSS_DEFEATED);
		vector_queue_sound(VOICE_BURNS_HIT);
		burns->attributes = OBJECT_FACES_LEFT;
		burns->animation = ANIMATION_RESTART | 1u;
		burns->mr_burns.wait_frames = 0x20u;
		burns->state++;
		return;
	}
	if ((burns->flags & OBJECT_WAS_HIT) == 0u || burns->hit == HIT_NONE)
		return;
	object = OBJECT(burns->hit_by);
	ram.maggie_rescuer = object->shadow_player & ~SHADOW;
	vector_queue_sound(SOUND_HIT);
	vector_queue_sound(SONG_BOSS_DEFEATED);
	vector_queue_sound(VOICE_BURNS_HIT);
	burns->attributes = OBJECT_FACES_LEFT;
	burns->animation = ANIMATION_RESTART | 1u;
	burns->mr_burns.wait_frames = 0x20u;
	burns->state++;
}

/* After 32 frames: keeps him for the stage to find, marks the boss beaten, and the step moves on. */
void mr_burns_beaten(struct object *burns, uint8_t state_number)
{
	if (--burns->mr_burns.wait_frames == 0u)
	{
		ram.stage_kept_object = ADDRESS(burns);
		ram.boss_beaten = 1u;
		ram.step_phase++;
		ram.step_subphase = 1u;
		ram.step_countdown = state_number;
		burns->state++;
	}
}

/* When his animation ends, Maggie's object starts falling. */
void mr_burns_release_maggie(struct object *burns)
{
	struct object *rescued = NULL;

	if ((burns->animation_flags & ANIMATION_ENDED) != 0u)
	{
		rescued = OBJECT(burns->mr_burns.maggie);
		rescued->state++;
		burns->state++;
	}
}

/* When Maggie lands: his voice, his place and the camera's kept for the reunion, and his next animation. */
void mr_burns_see_maggie(struct object *burns)
{
	if (burns->mr_burns.maggie_landed == 0u)
		return;
	vector_queue_sound(VOICE_BURNS_SEES_MAGGIE);
	ram.reunion_spot_x = burns->x;
	ram.reunion_spot_y = burns->y;
	ram.reunion_camera_x = ram.camera_x;
	ram.reunion_camera_y = ram.camera_y;
	burns->animation = ANIMATION_RESTART | 2u;
	burns->mr_burns.wait_frames = 0x40u;
	burns->state++;
}

/* His last state: nothing. */
void mr_burns_done(void)
{
}
