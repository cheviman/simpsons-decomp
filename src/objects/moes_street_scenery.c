/**
 *    Name:        objects/moes_street_scenery.c
 *    Description: stage 4's kind 10 scenery: what rises at the end and what comes down
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Sets up the kind 10 scenery that will rise, behind the players. */
uint16_t moes_street_scenery_riser_start(struct object *object)
{
	uint16_t setup = 0;
	uint16_t old_x = 0, new_x = 0;

	setup = moes_street_scenery_riser_setup_ADDRESS;
	vector_object_setup(object, setup);
	old_x = object->x;
	new_x = old_x + 0x10u;
	object->x = new_x;
	object->animation_flags |= 0x80u;
	if (object->parameter != 0u)
		object->animation = (object->animation + 1u) | 0x80u;
	object->flags = 0x80u;
	object->attributes = (object->attributes & 0xCFu) | 0x20u;
	object->state++;
	return setup;
}

/* Waits until the stage's boss is beaten, then starts rising (sound 1500 for the second one). */
void moes_street_scenery_riser_wait_boss(struct object *object)
{
	uint16_t command = 0;

	if (ram.boss_beaten == 0u)
		return;
	if (object->parameter != 0u)
	{
		command = 0x1500u;
		vector_queue_sound(command);
	}
	object->z_speed = 0x40;
	object->timer = 4u;
	object->moes_street_scenery_riser.rise_steps = 8u;
	object->state++;
}

/* Rises slowly for 32 frames. */
void moes_street_scenery_riser_rise_slowly(struct object *object)
{
	uint8_t timer = 0, rise_steps = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->timer = 4u;
		rise_steps = object->moes_street_scenery_riser.rise_steps;
		object->moes_street_scenery_riser.rise_steps = rise_steps - 1u;
		if (rise_steps == 1u)
		{
			object->timer = 0x40u;
			object->z_speed = 0x40;
			object->state++;
		}
	}
}

/* Rises faster and faster for 64 frames. */
void moes_street_scenery_riser_rise_faster(struct object *object)
{
	uint8_t timer = 0;

	object->z_speed += 4u;
	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
		object->state++;
}

/* Stops rising once high enough. */
void moes_street_scenery_riser_stop(struct object *object)
{
	if (object->z < 0x80u)
	{
		moes_street_scenery_riser_idle();
		return;
	}
	object->z_speed = 0;
	object->state++;
	moes_street_scenery_riser_idle();
}

/* Does nothing once it has risen. */
void moes_street_scenery_riser_idle(void)
{
}

/* Sets up the kind 10 scenery that comes down, taking the floor map's row and column under it. */
uint16_t moes_street_scenery_dropper_start(struct object *object)
{
	uint8_t floor_cell_2 = 0, floor_place_low = 0;
	uint16_t floor_cell = 0, floor_start = 0;
	uint16_t floor_place = 0;
	uint16_t old_x = 0, new_x = 0;

	floor_start = moes_street_scenery_dropper_setup_ADDRESS;
	vector_object_setup(object, floor_start);
	object->flags = 0x80u;
	old_x = object->x;
	new_x = old_x + 0x10u;
	object->x = new_x;
	object->animation_flags |= 0x80u;
	if (object->parameter != 0u)
	{
		object->floor_z = 0u;
		object->attributes = (object->attributes & 0xCFu) | 0x20u;
		object->state++;
		return floor_start;
	}
	object->animation = (object->animation - 1u) | 0x80u;
	floor_cell_under(object, &floor_start, &floor_cell);
	floor_cell_2 = (uint8_t)(floor_cell >> 8);
	object->moes_street_scenery_dropper.floor_start = floor_start;
	object->moes_street_scenery_dropper.floor_cell = floor_cell_2;
	floor_place = floor_start;
	floor_place_low = (uint8_t)floor_place;
	ram.scenery_floor_column = floor_place_low;
	object->moes_street_scenery_dropper.floor_row = ((uint32_t)(floor_place >> 8) << 8) | (floor_place_low & 0xC0u);
	object->floor_z = 0u;
	object->attributes = (object->attributes & 0xCFu) | 0x20u;
	object->state++;
	return floor_start;
}

/* Waits until direct page 92 is clear, then 32 frames more. */
void moes_street_scenery_dropper_wait(struct object *object)
{
	if (ram.stage_scrolls_on == 0u)
	{
		object->timer = 0x20u;
		object->state++;
	}
}

/* Starts coming down for 64 frames (sound 1300 for the first). */
void moes_street_scenery_dropper_come_down(struct object *object)
{
	uint16_t command = 0;
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
		return;
	if (object->parameter == 0u)
	{
		command = 0x1300u;
		vector_queue_sound(command);
	}
	object->timer = 0x40u;
	object->z_speed = -0x80;
	object->state++;
}

/* Stops when down; the first counts itself in 184A and rewrites the floor. */
uint16_t moes_street_scenery_dropper_land(struct object *object, uint16_t states)
{
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
	{
		moes_street_scenery_dropper_idle();
		return states;
	}
	object->z_speed = 0;
	if (object->parameter == 0u)
	{
		object->animation_flags |= 0x80u;
		ram.object_group_count++;
		states = moes_street_scenery_dropper_write_floor(object);
	}
	object->state++;
	moes_street_scenery_dropper_idle();
	return states;
}

/* Does nothing once down. */
void moes_street_scenery_dropper_idle(void)
{
}

/* Rewrites 32 columns of the floor map from its place, six cells each, the last columns as edges. */
uint16_t moes_street_scenery_dropper_write_floor(struct object *object)
{
	uint8_t control = 0, floor_column = 0;
	uint16_t column = 0;
	struct floor_cell *floor_place = NULL;
	uint8_t start_place_low = 0;
	uint8_t columns_to_write = 0;

	control = ram.board_control | 2u;
	ram.board_control = control;
	io_write8(board_control_register, control);
	ram.floor_columns_left = 0x20u;
	start_place_low = (uint8_t)object->moes_street_scenery_dropper.floor_start;
	floor_column = start_place_low;
	object->moes_street_scenery_dropper.floor_column = floor_column;
	floor_column -= 5u;
	do
	{
		if (moes_street_scenery_floor_edge_flags[(int8_t)ram.floor_columns_left] != 0u)
			column = moes_street_scenery_edge_floor_cells_ADDRESS;
		else
			column = moes_street_scenery_floor_cells_ADDRESS;
		floor_column &= 0x3Fu;
		floor_place = FLOOR_CELL(object->moes_street_scenery_dropper.floor_row + floor_column);
		floor_place->value = FLOOR_COLUMN(column)->row_0;
		AFTER(floor_place, 64)->value = FLOOR_COLUMN(column)->row_1;
		AFTER(floor_place, 128)->value = FLOOR_COLUMN(column)->row_2;
		AFTER(floor_place, 192)->value = FLOOR_COLUMN(column)->row_3;
		AFTER(floor_place, 256)->value = FLOOR_COLUMN(column)->row_4;
		AFTER(floor_place, 320)->value = FLOOR_COLUMN(column)->row_5;
		floor_column++;
		columns_to_write = ram.floor_columns_left;
		ram.floor_columns_left = columns_to_write - 1u;
	} while (columns_to_write != 1u);
	control = ram.board_control & ~3u;
	ram.board_control = control;
	io_write8(board_control_register, control);
	leftover_y = column;
	return ADDRESS(floor_place);
}
