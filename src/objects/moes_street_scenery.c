/**
 *    Name:        objects/moes_street_scenery.c
 *    Description: stage 4's kind 10 scenery: what rises at the end and what comes down
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Runs the scenery of stage 4 that comes down and rewrites the floor under it. */
void moes_street_scenery_dropper_update(struct object *object, uint8_t state)
{
	switch (state & 0x7F)
	{
	case MOES_STREET_SCENERY_DROPPER_START:
		moes_street_scenery_dropper_start(object);
		return;
	case MOES_STREET_SCENERY_DROPPER_WAIT:
		moes_street_scenery_dropper_wait(object);
		return;
	case MOES_STREET_SCENERY_DROPPER_COME_DOWN:
		moes_street_scenery_dropper_come_down(object);
		return;
	case MOES_STREET_SCENERY_DROPPER_LAND:
		moes_street_scenery_dropper_land(object);
		return;
	case MOES_STREET_SCENERY_DROPPER_IDLE:
		moes_street_scenery_dropper_idle();
		return;
	}
	unreachable();
}

/* Runs the scenery of stage 4 that rises away once the boss is beaten. */
void moes_street_scenery_riser_update(struct object *object, uint8_t state)
{
	switch (state & 0x7F)
	{
	case MOES_STREET_SCENERY_RISER_START:
		moes_street_scenery_riser_start(object);
		return;
	case MOES_STREET_SCENERY_RISER_WAIT_BOSS:
		moes_street_scenery_riser_wait_boss(object);
		return;
	case MOES_STREET_SCENERY_RISER_RISE_SLOWLY:
		moes_street_scenery_riser_rise_slowly(object);
		return;
	case MOES_STREET_SCENERY_RISER_RISE_FASTER:
		moes_street_scenery_riser_rise_faster(object);
		return;
	case MOES_STREET_SCENERY_RISER_STOP:
		moes_street_scenery_riser_stop(object);
		return;
	case MOES_STREET_SCENERY_RISER_IDLE:
		moes_street_scenery_riser_idle();
		return;
	}
	unreachable();
}

/* Sets up the scenery that will rise, behind the players. */
void moes_street_scenery_riser_start(struct object *object)
{
	start_object_from_setup(object, moes_street_scenery_riser_setup);
	object->x += 16;
	object->animation_flags |= ANIMATION_DRAW_NOW;
	if (object->parameter != 0)
		object->animation = (object->animation + 1) | ANIMATION_RESTART;
	object->flags = OBJECT_SHOWN;
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_2;
	object->state++;
}

/* Waits until the stage's boss is beaten, then starts rising (with a sound for the second one). */
void moes_street_scenery_riser_wait_boss(struct object *object)
{
	if (!ram.boss_beaten)
		return;
	if (object->parameter != 0)
		queue_sound(SOUND_SCENERY_RISES);
	object->z_speed = PIXELS(1) / 4;
	object->timer = 4;
	object->moes_street_scenery_riser.rise_steps = 8;
	object->state++;
}

/* Rises slowly for 32 frames. */
void moes_street_scenery_riser_rise_slowly(struct object *object)
{
	if (--object->timer == 0)
	{
		object->timer = 4;
		if (--object->moes_street_scenery_riser.rise_steps == 0)
		{
			object->timer = 64;
			object->z_speed = PIXELS(1) / 4;
			object->state++;
		}
	}
}

/* Rises faster and faster for 64 frames. */
void moes_street_scenery_riser_rise_faster(struct object *object)
{
	object->z_speed += PIXELS(1) / 64;
	if (--object->timer == 0)
		object->state++;
}

/* Stops rising once high enough. */
void moes_street_scenery_riser_stop(struct object *object)
{
	if (object->z >= 128u)
	{
		object->z_speed = 0;
		object->state++;
	}
	moes_street_scenery_riser_idle();
}

/* Does nothing once it has risen. */
void moes_street_scenery_riser_idle(void)
{
}

/* Sets up the scenery that comes down, taking the floor map's row and column under it. */
void moes_street_scenery_dropper_start(struct object *object)
{
	start_object_from_setup(object, moes_street_scenery_dropper_setup);
	object->flags = OBJECT_SHOWN;
	object->x += 16;
	object->animation_flags |= ANIMATION_DRAW_NOW;
	if (object->parameter == 0)
	{
		object->animation = (object->animation - 1) | ANIMATION_RESTART;
		uint16_t floor_start = floor_cell_under(object);
		uint8_t floor_cell = FLOOR_CELL(floor_start)->value;
		object->moes_street_scenery_dropper.floor_start = floor_start;
		object->moes_street_scenery_dropper.floor_cell = floor_cell;
		ram.scenery_floor_column = floor_start;
		object->moes_street_scenery_dropper.floor_row = floor_start & 0xFFC0;
	}
	object->floor_z = 0;
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_2;
	object->state++;
}

/* Waits until the stage no longer scrolls on, then 32 frames more. */
void moes_street_scenery_dropper_wait(struct object *object)
{
	if (!ram.stage_scrolls_on)
	{
		object->timer = 32;
		object->state++;
	}
}

/* After its wait, starts coming down for 64 frames, with a sound for the first. */
void moes_street_scenery_dropper_come_down(struct object *object)
{
	if (--object->timer != 0)
		return;
	if (object->parameter == 0)
		queue_sound(SOUND_MACHINE_MOVES);
	object->timer = 64;
	object->z_speed = -PIXELS(1) / 2;
	object->state++;
}

/* Stops when down; the first counts itself in object_group_count and rewrites the floor. */
void moes_street_scenery_dropper_land(struct object *object)
{
	if (--object->timer == 0)
	{
		object->z_speed = 0;
		if (object->parameter == 0)
		{
			object->animation_flags |= ANIMATION_DRAW_NOW;
			ram.object_group_count++;
			moes_street_scenery_dropper_write_floor(object);
		}
		object->state++;
	}
	moes_street_scenery_dropper_idle();
}

/* Does nothing once down. */
void moes_street_scenery_dropper_idle(void)
{
}

/* Rewrites 32 columns of the floor map from its place, six cells each, the last columns as edges. */
void moes_street_scenery_dropper_write_floor(struct object *object)
{
	uint8_t floor_column = object->moes_street_scenery_dropper.floor_start;

	object->moes_street_scenery_dropper.floor_column = floor_column;
	floor_column -= 5;
	for (ram.floor_columns_left = 32; ram.floor_columns_left != 0; ram.floor_columns_left--)
	{
		const struct floor_column *column;

		if (moes_street_scenery_floor_edge_flags[ram.floor_columns_left] != 0)
			column = moes_street_scenery_edge_floor_cells;
		else
			column = moes_street_scenery_floor_cells;
		floor_column &= 0x3F;
		struct floor_cell *floor_place = FLOOR_CELL(object->moes_street_scenery_dropper.floor_row + floor_column);
		floor_place->value = column->row_0;
		AFTER(floor_place, 64)->value = column->row_1;
		AFTER(floor_place, 128)->value = column->row_2;
		AFTER(floor_place, 192)->value = column->row_3;
		AFTER(floor_place, 256)->value = column->row_4;
		AFTER(floor_place, 320)->value = column->row_5;
		floor_column++;
	}
}
