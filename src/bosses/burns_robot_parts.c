/**
 *    Name:        bosses/burns_robot_parts.c
 *    Description: the robot's objects: the wall it breaks out of, the part it tosses, its debris, shots, bombs and held part, Mr. Burns and Maggie at the end
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* The robot's shape in stage 8's wall (4D40 type 21, kind CC): runs its step. */
struct object *burns_breakout_run(struct object *shape)
{
	uint16_t states = 0;
	uint8_t state = 0;

	states = burns_breakout_states_ADDRESS;
	state = shape->state;
	switch ((int8_t)(uint8_t)((uint32_t)state << 1))
	{
	case 0:
		burns_breakout_start(shape);
		return OBJECT(states);
	case 2:
		return burns_breakout_wait(shape, OBJECT(states));
	case 4:
		return burns_breakout_break_wall(shape);
	case 6:
		return burns_breakout_end(shape);
	}
	unreachable();
}

/* The part the robot tosses away before its fight (5280 type E4, kind CC animation 82): runs its step. */
uint16_t burns_tossed_part_run(struct object *part)
{
	uint16_t states = 0;
	uint8_t state = 0;

	part->flags |= 0x10u;
	states = burns_tossed_part_states_ADDRESS;
	state = part->state;
	switch ((int8_t)(uint8_t)((uint32_t)state << 1))
	{
	case 0:
		burns_tossed_part_launch(part);
		return states;
	case 2:
		burns_tossed_part_fly(part);
		return states;
	}
	unreachable();
}

/* A piece of the robot breaking off (5280 type E5): runs its step (bouncing, then blinking out). */
uint16_t burns_debris_run(struct object *debris)
{
	uint16_t states = 0;
	uint8_t state = 0;

	states = burns_debris_steps_ADDRESS;
	state = debris->state;
	switch ((int8_t)(uint8_t)((uint32_t)state << 1))
	{
	case 0:
	case 2:
	case 4:
		burns_debris_bounce(debris);
		return states;
	case 6:
		burns_debris_blink(debris);
		return states;
	}
	unreachable();
}

/* The same for 5280 type E6. */
uint16_t burns_debris_run_e6(struct object *debris)
{
	uint16_t states = 0;
	uint8_t state = 0;

	states = burns_debris_steps_ADDRESS;
	state = debris->state;
	switch ((int8_t)(uint8_t)((uint32_t)state << 1))
	{
	case 0:
	case 2:
	case 4:
		burns_debris_bounce(debris);
		return states;
	case 6:
		burns_debris_blink(debris);
		return states;
	}
	unreachable();
}

/* What falls from the beaten robot and turns into Maggie (5280 type E7): runs its step. */
uint16_t rescued_maggie_run(struct object *maggie, uint8_t state)
{
	uint16_t states = 0;
	uint8_t state_2 = 0;

	states = rescued_maggie_states_ADDRESS;
	state_2 = maggie->state;
	switch ((int8_t)(uint8_t)((uint32_t)state_2 << 1))
	{
	case 0:
		rescued_maggie_wait();
		return states;
	case 2:
		return rescued_maggie_drop(maggie);
	case 4:
		return rescued_maggie_fall(maggie, OBJECT(states));
	case 6:
	case 8:
	case 10:
	case 12:
		rescued_maggie_bounce(maggie);
		return states;
	case 14:
		rescued_maggie_stop(maggie);
		return states;
	case 16:
	case 24:
		rescued_maggie_pose(maggie);
		return states;
	case 18:
	case 26:
		rescued_maggie_pose_2(maggie);
		return states;
	case 20:
	case 28:
		rescued_maggie_crawl(maggie);
		return states;
	case 22:
		rescued_maggie_sound_then_stop(maggie);
		return states;
	case 30:
		return rescued_maggie_crawl_to_burns(maggie);
	case 32:
		rescued_maggie_finish(maggie, state);
		return states;
	}
	unreachable();
}

/* A bomb the robot throws (4D40 type 26): turned back by walls, runs its step. */
uint16_t burns_bomb_run(struct object *bomb)
{
	uint32_t negative = 0;
	uint8_t cell = 0;
	uint16_t floor_cell = 0, states = 0;
	uint8_t state = 0;
	uint16_t x_speed = 0, y_speed = 0;

	vector_floor_ahead_x(bomb, &floor_cell, &negative);
	cell = (uint8_t)(floor_cell >> 8);
	if ((int8_t)cell < 0)
	{
		x_speed = bomb->x_speed;
		bomb->x_speed = 0u - x_speed;
	}
	vector_floor_ahead_y(bomb, &floor_cell, &negative);
	cell = (uint8_t)(floor_cell >> 8);
	if ((int8_t)cell < 0)
	{
		y_speed = bomb->y_speed;
		bomb->y_speed = 0u - y_speed;
	}
	states = burns_bomb_states_ADDRESS;
	state = bomb->state;
	switch ((int8_t)(uint8_t)((uint32_t)state << 1))
	{
	case 0:
		burns_bomb_fall(bomb);
		return states;
	case 2:
		return burns_bomb_fuse(bomb, states);
	case 4:
		return burns_bomb_blast(bomb);
	case 6:
		burns_part_vanish(bomb);
		return states;
	}
	unreachable();
}

/* A shot the robot fires (4D40 type 25): runs its step and bursts on a wall. */
uint16_t burns_shot_run(struct object *shot)
{
	uint32_t negative = 0;
	uint8_t cell = 0;
	uint16_t floor_cell = 0, states = 0;
	uint8_t state = 0;

	states = burns_shot_states_ADDRESS;
	state = shot->state;
	switch ((int8_t)(uint8_t)((uint32_t)state << 1))
	{
	case 0:
		burns_shot_arm(shot);
		break;
	case 2:
		burns_shot_fly(shot);
		break;
	case -2:
		burns_part_vanish(shot);
		break;
	}
	vector_floor_ahead(shot, &floor_cell, &negative);
	cell = (uint8_t)(floor_cell >> 8);
	if ((int8_t)cell < 0)
	{
		burns_shot_burst(shot);
		return states;
	}
	return states;
}

/* The part the robot holds out in front of it (4F80 type EA): kept 48 in front of the robot while it
   holds it, gone after. */
void burns_held_part_run(struct object *part)
{
	uint8_t attributes = 0;
	struct object *holder = NULL;
	uint8_t holding_part = 0, attributes_2 = 0, animation_flags = 0;
	uint16_t holder_x = 0, part_x = 0, holder_y = 0, x_speed = 0, y_speed = 0;
	struct object *robot = NULL;

	robot = OBJECT(part->burns_held_part.robot);
	holder = robot;
	holding_part = holder->burns_robot.holding_part;
	if (holding_part == 0u)
	{
		part->flags = 0u;
		return;
	}
	ram.held_part_dx = 0x30;
	attributes_2 = holder->attributes;
	attributes = attributes_2 & 0x40u;
	part->attributes = attributes;
	if (attributes != 0u)
		ram.held_part_dx = 0u - ram.held_part_dx;
	holder_x = holder->x;
	part_x = holder_x + ram.held_part_dx;
	part->x = part_x;
	holder_y = holder->y;
	part->y = holder_y;
	x_speed = holder->x_speed;
	part->x_speed = x_speed;
	y_speed = holder->y_speed;
	part->y_speed = y_speed;
	animation_flags = part->animation_flags;
	part->animation_flags = animation_flags | 0x80u;
}

/* Mr. Burns out of his beaten robot (5280 type E2, kind D3): runs his step. */
uint16_t mr_burns_run(struct object *burns, uint8_t state_number)
{
	uint16_t states = 0;
	uint8_t state = 0;

	states = mr_burns_states_ADDRESS;
	state = burns->state;
	switch ((int8_t)(uint8_t)((uint32_t)state << 1))
	{
	case 0:
		return mr_burns_appear(burns);
	case 2:
		return ADDRESS(mr_burns_wait_for_blow(burns, OBJECT(states)));
	case 4:
		mr_burns_beaten(burns, state_number);
		return states;
	case 6:
		return mr_burns_release_maggie(burns, OBJECT(states));
	case 8:
		mr_burns_see_maggie(burns);
		return states;
	case 10:
		mr_burns_done();
		return states;
	}
	unreachable();
}

/* Shows the robot's shape in the wall (kind CC, animation 91). */
void burns_breakout_start(struct object *shape)
{
	uint8_t state = 0;

	shape->flags = 0x80u;
	shape->kind = 0xCCu;
	shape->animation = 0x91u;
	state = shape->state;
	shape->state = state + 1u;
}

/* Flickers between two animations until the story after the first boss is over, then puts in the
   breaking piece (kind 13). */
struct object *burns_breakout_wait(struct object *shape, struct object *piece)
{
	uint32_t carry = 0;
	uint8_t frame = 0, list = 0;
	uint16_t part_code = 0;
	uint8_t state = 0, frame_now = 0;

	if (ram.stage_cue != 0u)
	{
		list = 2u;
		vector_find_free_slot(list, &piece, &carry);
		part_code = 0x602u;
		burns_robot_place_part(shape, piece, part_code);
		piece->flags = 0x80u;
		piece->flags = 0x80u;
		piece->kind = 0x13u;
		piece->animation = 0x89u;
		shape->burns_breakout.piece = ADDRESS(piece);
		state = shape->state;
		shape->state = state + 1u;
		return piece;
	}
	frame_now = (uint8_t)ram.frame_count;
	frame = frame_now;
	if (frame_now == 0u)
	{
		shape->animation = 0x91u;
		return piece;
	}
	if (frame == 0x80u)
	{
		shape->animation = 0x93u;
		return piece;
	}
	return piece;
}

/* At the piece's frame knocks a hole in the wall's tiles (16 rows of 32), hides the shape, sound 4F. */
struct object *burns_breakout_break_wall(struct object *shape)
{
	uint8_t fill = 0;
	uint16_t command = 0;
	struct object *piece = NULL;
	struct object *row_start = NULL;
	uint8_t animation_flags = 0, tiles_left = 0, rows_left = 0, state = 0;
	uint16_t piece_y = 0, raised_y = 0, tile_at = 0;
	struct object *piece_2 = NULL;

	piece_2 = OBJECT(shape->burns_breakout.piece);
	piece = piece_2;
	animation_flags = piece->animation_flags;
	if ((animation_flags & 2u) == 0u)
		return piece;
	piece_y = piece->y;
	raised_y = piece_y - 0x10u;
	piece->y = raised_y;
	piece = OBJECT(0x30ACu);
	ram.wall_rows_left = 0x10u;
	do
	{
		ram.wall_tiles_left = 0x20u;
		fill = 0x10u;
		row_start = piece;
		do
		{
			mem_write8(ADDRESS(piece) - 0x2000u, 0u);
			tile_at = ADDRESS(piece);
			piece = OBJECT(tile_at + 1u);
			mem_write8(tile_at, fill);
			tiles_left = ram.wall_tiles_left;
			ram.wall_tiles_left = tiles_left - 1u;
		} while (tiles_left != 1u);
		piece = OBJECT(ADDRESS(row_start) + 0x40u);
		rows_left = ram.wall_rows_left;
		ram.wall_rows_left = rows_left - 1u;
	} while (rows_left != 1u);
	shape->flags = 4u;
	command = 0x4F00u;
	vector_queue_sound(command);
	state = shape->state;
	shape->state = state + 1u;
	return piece;
}

/* When the piece's animation ends, both are gone. */
struct object *burns_breakout_end(struct object *shape)
{
	struct object *piece = NULL;
	uint8_t animation_flags = 0, state = 0;
	struct object *piece_2 = NULL;

	piece_2 = OBJECT(shape->burns_breakout.piece);
	piece = piece_2;
	animation_flags = piece->animation_flags;
	if ((animation_flags & 1u) != 0u)
	{
		shape->flags = 0u;
		piece->flags = 0u;
		state = shape->state;
		shape->state = state + 1u;
	}
	return piece;
}

/* Sends the tossed part off left, up and back, for 128 frames. */
void burns_tossed_part_launch(struct object *part)
{
	uint8_t state = 0;

	part->x_speed = -0x100;
	part->z_speed = 0x100;
	part->y_speed = -0x40;
	part->burns_tossed_part.flight_frames = 0x80u;
	state = part->state;
	part->state = state + 1u;
}

/* The tossed part flies off, shrinking every 4 frames, gone after 128. */
void burns_tossed_part_fly(struct object *part)
{
	uint8_t flight_frames = 0, zoom_x = 0, zoom_y = 0;

	flight_frames = part->burns_tossed_part.flight_frames;
	part->burns_tossed_part.flight_frames = flight_frames - 1u;
	if (flight_frames == 1u)
	{
		part->flags = 0u;
		return;
	}
	if ((ram.frame_count & 3u) == 0u)
	{
		zoom_x = part->zoom_x;
		part->zoom_x = zoom_x - 1u;
		zoom_y = part->zoom_y;
		part->zoom_y = zoom_y - 1u;
	}
}

/* A piece's last bounces, blinking, gone after 64 frames. */
void burns_debris_blink(struct object *debris)
{
	uint8_t flags = 0;
	uint8_t blink_frames = 0;

	blink_frames = debris->burns_debris.blink_frames;
	debris->burns_debris.blink_frames = blink_frames - 1u;
	if (blink_frames == 1u)
	{
		debris->flags = 0u;
		return;
	}
	flags = debris->flags | 0x80u;
	if ((ram.frame_count & 1u) != 0u)
		flags &= 0x7Fu;
	debris->flags = flags;
	burns_debris_bounce(debris);
}

/* A piece bouncing: turned back by walls, half its height speed back up at each landing; after 3 it
   starts blinking. */
void burns_debris_bounce(struct object *debris)
{
	uint32_t no_floor = 0, landed = 0;
	uint16_t ignored16 = 0;
	uint8_t x_speed = 0, z_speed = 0, state = 0, state_2 = 0;

	vector_floor_ahead(debris, &ignored16, &no_floor);
	if (no_floor)
	{
		x_speed = (uint8_t)(debris->x_speed >> 8u);
		debris->x_speed = (debris->x_speed & 0xFFu) | ((0u - x_speed & 0xFFu) << 8u);
	}
	landed = burns_part_fall(debris);
	if (landed)
	{
		z_speed = (uint8_t)(debris->z_speed >> 8u);
		debris->z_speed = (debris->z_speed & 0xFFu) | (((int8_t)(0u - z_speed) >> 1 & 0xFFu) << 8u);
		state = debris->state;
		if (state != 3u)
		{
			state_2 = debris->state;
			debris->state = state_2 + 1u;
			debris->burns_debris.blink_frames = 0x40u;
		}
	}
}

/* Moves the object by its height speed with gravity: carry when it is at the floor (height 0). */
uint32_t burns_part_fall(struct object *part)
{
	uint32_t below_floor = 0, carry = 0;
	uint8_t z_speed_high = 0, z_speed_low = 0;
	uint8_t z_speed_2 = 0, z = 0;
	uint16_t z_speed = 0, next_z_speed = 0, z_low_and_fraction = 0, z_speed_now = 0, new_z_low_and_fraction = 0, z_2 = 0;

	z_speed = part->z_speed;
	next_z_speed = z_speed - 0x60u;
	z_speed_high = (uint8_t)(next_z_speed >> 8);
	z_speed_low = (uint8_t)next_z_speed;
	part->z_speed = ((uint32_t)z_speed_high << 8) | z_speed_low;
	z_low_and_fraction = (((uint32_t)(part->z & 0xFFu) << 8u) | part->z_fraction);
	z_speed_now = ((uint32_t)z_speed_high << 8) | z_speed_low;
	new_z_low_and_fraction = z_speed_now + z_low_and_fraction;
	carry = (uint16_t)(z_speed_now + z_low_and_fraction) < z_speed_now;
	part->z = (part->z & 0xFF00u) | ((new_z_low_and_fraction >> 8u) & 0xFFu);
	part->z_fraction = (uint8_t)new_z_low_and_fraction;
	z_speed_2 = (uint8_t)(part->z_speed >> 8u);
	z = (uint8_t)(part->z >> 8u);
	part->z = (part->z & 0xFFu) | ((((uint16_t)(int8_t)z_speed_2 >> 8) + z + carry & 0xFFu) << 8u);
	z_2 = part->z;
	below_floor = z_2 >> 15;
	if (z_2 == 0u || below_floor)
	{
		part->z = 0u;
		part->z_fraction = 0u;
		carry = 1u;
		return carry;
	}
	carry = 0u;
	return carry;
}

/* Waits until Mr. Burns is out. */
void rescued_maggie_wait(void)
{
}

/* Appears beside Mr. Burns, high up (a piece of the robot, kind CC animation 82). */
uint16_t rescued_maggie_drop(struct object *maggie)
{
	struct object *mr_burns = NULL;
	uint8_t state = 0;
	uint16_t burns_x = 0, burns_y = 0;
	struct object *burns = NULL;

	burns = OBJECT(maggie->rescued_maggie.burns);
	mr_burns = burns;
	maggie->flags = 0x80u;
	burns_x = mr_burns->x;
	maggie->x = burns_x + 0x20u;
	burns_y = mr_burns->y;
	maggie->y = burns_y;
	maggie->z = 0x100u;
	maggie->kind = 0xCCu;
	maggie->animation = 0x82u;
	state = maggie->state;
	maggie->state = state + 1u;
	return ADDRESS(mr_burns);
}

/* Falls; near the floor tells Mr. Burns and bounces off right and back. */
uint16_t rescued_maggie_fall(struct object *maggie, struct object *mr_burns)
{
	uint32_t carry = 0;
	uint16_t bounce_speed = 0;
	uint8_t landed_count = 0, bounce_high = 0, state = 0;
	uint16_t z = 0, z_speed = 0;
	struct object *burns = NULL;

	burns_part_fall(maggie);
	z = maggie->z;
	if ((int16_t)z <= 0x10)
	{
		burns = OBJECT(maggie->rescued_maggie.burns);
		mr_burns = burns;
		landed_count = mr_burns->mr_burns.maggie_landed;
		mr_burns->mr_burns.maggie_landed = landed_count + 1u;
		z_speed = maggie->z_speed;
		bounce_speed = 0u - z_speed;
		bounce_high = bounce_speed >> 8;
		carry = bounce_high & 1u;
		bounce_speed = (bounce_speed & 0xFFu) | ((uint32_t)(uint8_t)((int8_t)bounce_high >> 1) << 8);
		maggie->z_speed = (bounce_speed & ~0xFFu) | (uint8_t)(((uint8_t)bounce_speed >> 1) | (carry << 7));
		maggie->x_speed = 0x300;
		maggie->y_speed = -0x80;
		state = maggie->state;
		maggie->state = state + 1u;
	}
	return ADDRESS(mr_burns);
}

/* Bounces, half as high each time. */
void rescued_maggie_bounce(struct object *maggie)
{
	uint32_t carry = 0;
	uint16_t bounce_speed = 0;
	uint8_t bounce_high = 0, state = 0;
	uint16_t z_speed = 0;

	carry = burns_part_fall(maggie);
	if (carry)
	{
		z_speed = maggie->z_speed;
		bounce_speed = 0u - z_speed;
		bounce_high = bounce_speed >> 8;
		carry = bounce_high & 1u;
		bounce_speed = (bounce_speed & 0xFFu) | ((uint32_t)(uint8_t)((int8_t)bounce_high >> 1) << 8);
		maggie->z_speed = (bounce_speed & ~0xFFu) | (uint8_t)(((uint8_t)bounce_speed >> 1) | (carry << 7));
		state = maggie->state;
		maggie->state = state + 1u;
	}
}

/* Its sound, then stops (03B764). */
void rescued_maggie_sound_then_stop(struct object *maggie)
{
	rescued_maggie_sound(0u);
	rescued_maggie_stop(maggie);
}

/* Stops as Maggie (kind 11, animation 88) with sound 48, for 32 frames. */
void rescued_maggie_stop(struct object *maggie)
{
	uint16_t command = 0;
	uint8_t wait_frames = 0, wait_frames_2 = 0, state = 0;

	wait_frames = maggie->rescued_maggie.wait_frames;
	if (wait_frames != 0u)
	{
		wait_frames_2 = maggie->rescued_maggie.wait_frames;
		maggie->rescued_maggie.wait_frames = wait_frames_2 - 1u;
		return;
	}
	command = 0x4800u;
	vector_queue_sound(command);
	maggie->x_speed = 0;
	maggie->y_speed = 0;
	maggie->z_speed = 0;
	maggie->kind = 0x11u;
	maggie->animation = 0x88u;
	maggie->rescued_maggie.wait_frames = 0x20u;
	state = maggie->state;
	maggie->state = state + 1u;
}

/* After 32 frames, animation 89 for 32 frames. */
void rescued_maggie_pose(struct object *maggie)
{
	uint8_t wait_frames = 0, state = 0;

	wait_frames = maggie->rescued_maggie.wait_frames;
	maggie->rescued_maggie.wait_frames = wait_frames - 1u;
	if (wait_frames == 1u)
	{
		maggie->animation = 0x89u;
		maggie->rescued_maggie.wait_frames = 0x20u;
		state = maggie->state;
		maggie->state = state + 1u;
	}
}

/* After 32 frames, animation 87 for 64 frames. */
void rescued_maggie_pose_2(struct object *maggie)
{
	uint8_t wait_frames = 0, state = 0;

	wait_frames = maggie->rescued_maggie.wait_frames;
	maggie->rescued_maggie.wait_frames = wait_frames - 1u;
	if (wait_frames == 1u)
	{
		maggie->animation = 0x87u;
		maggie->rescued_maggie.wait_frames = 0x40u;
		state = maggie->state;
		maggie->state = state + 1u;
	}
}

/* With its sound every 16 frames; after its wait crawls left (animation 81) for 40 frames. */
void rescued_maggie_crawl(struct object *maggie)
{
	uint8_t wait_frames = 0, state = 0;

	rescued_maggie_sound(0u);
	wait_frames = maggie->rescued_maggie.wait_frames;
	maggie->rescued_maggie.wait_frames = wait_frames - 1u;
	if (wait_frames == 1u)
	{
		maggie->animation = 0x81u;
		maggie->x_speed = -0x80;
		maggie->attributes = 0x40u;
		maggie->rescued_maggie.wait_frames = 0x28u;
		state = maggie->state;
		maggie->state = state + 1u;
	}
}

/* Crawls on until within 96 of Mr. Burns, then stops (animation 86) for 128 frames. */
uint16_t rescued_maggie_crawl_to_burns(struct object *maggie)
{
	struct object *mr_burns = NULL;
	uint8_t state = 0;
	uint16_t maggie_x = 0, burns_x = 0, difference_x = 0;
	struct object *burns = NULL;

	rescued_maggie_sound(0u);
	burns = OBJECT(maggie->rescued_maggie.burns);
	mr_burns = burns;
	maggie_x = maggie->x;
	burns_x = mr_burns->x;
	difference_x = maggie_x - burns_x;
	if ((int16_t)difference_x <= 0x60)
	{
		maggie->animation = 0x86u;
		maggie->x_speed = 0;
		maggie->rescued_maggie.wait_frames = 0x80u;
		state = maggie->state;
		maggie->state = state + 1u;
	}
	return ADDRESS(mr_burns);
}

/* After its 128 frames the step moves on (the game's end). */
void rescued_maggie_finish(struct object *maggie, uint16_t state)
{
	uint8_t wait_frames = 0;

	state = rescued_maggie_sound(state);
	wait_frames = maggie->rescued_maggie.wait_frames;
	maggie->rescued_maggie.wait_frames = wait_frames - 1u;
	if (wait_frames == 1u)
	{
		ram.step_phase++;
		ram.step_subphase = (uint8_t)(state >> 8u);
		ram.step_countdown = (uint8_t)state;
	}
}

/* Sound 45 every 16 frames. */
uint16_t rescued_maggie_sound(uint16_t state)
{
	uint8_t phase_then_sound = 0;
	uint8_t frame_phase = 0;

	frame_phase = (uint8_t)ram.frame_count & 0xFu;
	phase_then_sound = frame_phase;
	if (frame_phase == 0u)
	{
		state = 0x4500u;
		phase_then_sound = 0x45u;
		vector_queue_sound(state);
	}
	state = (state & 0xFFu) | ((uint32_t)phase_then_sound << 8);
	return state;
}

/* A lobbed bomb falls; landing, sound 52 and its fuse (animation 87, 32 frames). */
void burns_bomb_fall(struct object *bomb)
{
	uint32_t landed = 0;
	uint16_t command = 0;
	uint8_t state = 0;

	landed = vector_apply_gravity(bomb);
	if (landed == 0u)
		return;
	command = 0x5200u;
	vector_queue_sound(command);
	bomb->animation = 0x87u;
	bomb->burns_bomb.fuse = 0x20u;
	state = bomb->state;
	bomb->state = state + 1u;
}

/* Burns its fuse; touched or out of time it blows up: the screen shakes, sound 4C, a flash, its blast
   (animation 89). */
uint16_t burns_bomb_fuse(struct object *bomb, uint16_t palette_job)
{
	uint16_t command = 0, request = 0;
	uint8_t state = 0, fuse = 0;

	if ((bomb->flags & 0x20u) != 0u)
	{
		ram.screen_shake_on = 1u;
		ram.screen_shake_kind = 0u;
		command = 0x4C00u;
		vector_queue_sound(command);
		ram.palette_request_kind = 6u;
		request = 0xE20u;
		palette_job = vector_palette_request(palette_job, request);
		bomb->animation = 0x89u;
		bomb->x_speed = 0;
		bomb->y_speed = 0;
		state = bomb->state;
		bomb->state = state + 1u;
	}
	else
	{
		fuse = bomb->burns_bomb.fuse;
		bomb->burns_bomb.fuse = fuse - 1u;
		if (fuse == 1u)
		{
			ram.screen_shake_on = 1u;
			ram.screen_shake_kind = 0u;
			command = 0x4C00u;
			vector_queue_sound(command);
			ram.palette_request_kind = 6u;
			request = 0xE20u;
			palette_job = vector_palette_request(palette_job, request);
			bomb->animation = 0x89u;
			bomb->x_speed = 0;
			bomb->y_speed = 0;
			state = bomb->state;
			bomb->state = state + 1u;
			return palette_job;
		}
	}
	return palette_job;
}

/* The blast hits with box 0E at its frames; gone when it ends. */
uint16_t burns_bomb_blast(struct object *bomb)
{
	uint8_t box = 0;
	uint16_t box_number = 0, u = 0;
	uint8_t animation_flags = 0, animation_flags_2 = 0;

	box = 0u;
	animation_flags = bomb->animation_flags;
	if ((animation_flags & 2u) != 0u)
		box = 0xEu;
	box_number = (uint32_t)box << 8;
	u = burns_robot_set_box(bomb, box_number);
	animation_flags_2 = bomb->animation_flags;
	if ((animation_flags_2 & 1u) != 0u)
		bomb->flags = 0u;
	return u;
}

/* Gone when its animation ends (a shot's burst). */
void burns_part_vanish(struct object *part)
{
	uint8_t animation_flags = 0;

	animation_flags = part->animation_flags;
	if ((animation_flags & 1u) != 0u)
		part->flags = 0u;
}

/* A shot becomes harmful after its first 16 frames. */
void burns_shot_arm(struct object *shot)
{
	uint8_t arm_frames = 0, state = 0;

	arm_frames = shot->burns_shot.arm_frames;
	shot->burns_shot.arm_frames = arm_frames - 1u;
	if (arm_frames == 1u)
	{
		shot->flags |= 0x40u;
		state = shot->state;
		shot->state = state + 1u;
	}
}

/* A shot flies on until it touches something. */
void burns_shot_fly(struct object *shot)
{
	if ((shot->flags & 0x20u) != 0u)
	{
		burns_shot_burst(shot);
		return;
	}
}

/* The shot bursts (kind 90, animation 93), stopped and harmless. */
void burns_shot_burst(struct object *shot)
{
	burns_robot_stop(shot);
	shot->flags &= 0xBFu;
	shot->kind = 0x90u;
	shot->animation = 0x93u;
	shot->state = 0xFFu;
}

/* Mr. Burns out of the robot: can be hit (box 0D), for 192 frames. */
uint16_t mr_burns_appear(struct object *burns)
{
	uint16_t box_number = 0, u = 0;
	uint8_t state = 0;

	burns->flags |= 0x40u;
	box_number = 0xD00u;
	u = burns_robot_set_box(burns, box_number);
	burns->mr_burns.wait_frames = 0xC0u;
	state = burns->state;
	burns->state = state + 1u;
	return u;
}

/* Waits for a player's blow (noting who in 18FC, sound 63) or the end of its 192 frames; then sound 98,
   his voice (3F39), turned left (animation 81). */
struct object *mr_burns_wait_for_blow(struct object *burns, struct object *object)
{
	uint16_t command = 0;
	uint8_t old_blow_player = 0, wait_frames = 0, state = 0, hit = 0, shadow_player = 0;
	struct object *hit_by = NULL;

	old_blow_player = io_read8(maggie_rescuer);
	io_write8(maggie_rescuer, 0u);
	wait_frames = burns->mr_burns.wait_frames;
	burns->mr_burns.wait_frames = wait_frames - 1u;
	if (wait_frames == 1u)
	{
		command = 0x9800u;
		vector_queue_sound(command);
		command = 0x3F39u;
		vector_queue_sound(command);
		burns->attributes = 0x40u;
		burns->animation = 0x81u;
		burns->mr_burns.wait_frames = 0x20u;
		state = burns->state;
		burns->state = state + 1u;
		return object;
	}
	if ((burns->flags & 0x20u) == 0u)
		return object;
	hit = burns->hit;
	if (hit == 0u)
		return object;
	hit_by = OBJECT(burns->hit_by);
	object = hit_by;
	shadow_player = object->shadow_player;
	io_write8(maggie_rescuer, shadow_player & ~0xFu);
	command = 0x6300u;
	vector_queue_sound(command);
	command = 0x9800u;
	vector_queue_sound(command);
	command = 0x3F39u;
	vector_queue_sound(command);
	burns->attributes = 0x40u;
	burns->animation = 0x81u;
	burns->mr_burns.wait_frames = 0x20u;
	state = burns->state;
	burns->state = state + 1u;
	return object;
}

/* After 32 frames: keeps him in 1852, a boss beaten (direct page 7D), and the step moves on. */
void mr_burns_beaten(struct object *burns, uint8_t state_number)
{
	uint8_t wait_frames = 0, state = 0;
	uint32_t step_subphase_halfword = 0;

	wait_frames = burns->mr_burns.wait_frames;
	burns->mr_burns.wait_frames = wait_frames - 1u;
	if (wait_frames == 1u)
	{
		io_write16(stage_kept_object, ADDRESS(burns));
		ram.boss_beaten = 1u;
		ram.step_phase++;
		step_subphase_halfword = 0x100u | (state_number & 0xFFu);
		ram.step_subphase = (uint8_t)(step_subphase_halfword >> 8u);
		ram.step_countdown = (uint8_t)step_subphase_halfword;
		state = burns->state;
		burns->state = state + 1u;
	}
}

/* When his animation ends, Maggie's object starts falling. */
uint16_t mr_burns_release_maggie(struct object *burns, struct object *rescued)
{
	uint8_t animation_flags = 0, maggie_state = 0, state = 0;
	struct object *maggie = NULL;

	animation_flags = burns->animation_flags;
	if ((animation_flags & 1u) != 0u)
	{
		maggie = OBJECT(burns->mr_burns.maggie);
		rescued = maggie;
		maggie_state = rescued->state;
		rescued->state = maggie_state + 1u;
		state = burns->state;
		burns->state = state + 1u;
	}
	return ADDRESS(rescued);
}

/* When Maggie lands: his voice (3F2C), his place and the scroll kept in 18F4-18FA, animation 82. */
void mr_burns_see_maggie(struct object *burns)
{
	uint16_t command = 0;
	uint8_t maggie_landed = 0, state = 0;
	uint16_t burns_x = 0, burns_y = 0;

	maggie_landed = burns->mr_burns.maggie_landed;
	if (maggie_landed == 0u)
		return;
	command = 0x3F2Cu;
	vector_queue_sound(command);
	burns_x = burns->x;
	io_write16(reunion_spot_x, burns_x);
	burns_y = burns->y;
	io_write16(reunion_spot_y, burns_y);
	io_write16(reunion_camera_x, ram.camera_x);
	io_write16(reunion_camera_y, ram.camera_y);
	burns->animation = 0x82u;
	burns->mr_burns.wait_frames = 0x40u;
	state = burns->state;
	burns->state = state + 1u;
}

/* His last state: nothing. */
void mr_burns_done(void)
{
}
