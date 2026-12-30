/**
 *    Name:        objects/floor_scenery.c
 *    Description: the scenery that writes its shape into the floor map
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Sets up the floor blocker scenery at x 384 and takes the floor map's row and column under it. */
void floor_blocker_start(struct object *object)
{
	uint8_t cell_value = 0;
	uint16_t cell_address = 0;

	vector_object_setup(object, floor_blocker_setup);
	object->flags = OBJECT_SHOWN;
	object->x = 0x180u;
	object->y -= 2;
	object->blocked++;
	floor_cell_under(object, &cell_address, &cell_value);
	object->floor_blocker.floor_cell = cell_value;
	object->floor_blocker.floor_start = cell_address;
	object->floor_blocker.floor_row = cell_address & ~0x3Fu;
	object->floor_blocker.part = 0u;
	object->blocked = 0u;
	object->state++;
	floor_blocker_wait();
}

/* Does nothing once all its floor cells are written. */
void floor_blocker_wait(void)
{
}

/* Writes the next part of its floor shape as the scroll brings it in. */
void floor_blocker_steps(struct object *object)
{
	switch (object->floor_blocker.part & 0x7Fu)
	{
	case FLOOR_BLOCKER_FIRST_PART:
		floor_blocker_first_part(object);
		return;
	case FLOOR_BLOCKER_SECOND_PART:
		floor_blocker_second_part(object);
		return;
	case FLOOR_BLOCKER_LAST_PART:
		floor_blocker_last_part(object);
		return;
	case FLOOR_BLOCKER_PART_WAIT:
		floor_blocker_part_wait();
		return;
	}
	unreachable();
}

/* Writes the first part of its shape into the floor map once the scroll brings it left of x 384. */
void floor_blocker_first_part(struct object *object)
{
	if (object->x >= 0x180u)
		return;
	floor_blocker_write_cells(object, floor_blocker_shape_1);
	object->floor_blocker.part++;
}

/* Writes the second part once left of x 352. */
void floor_blocker_second_part(struct object *object)
{
	if (object->x >= 0x160u)
		return;
	floor_blocker_write_cells(object, floor_blocker_shape_2);
	object->floor_blocker.part++;
}

/* Writes the last part once left of x 320. */
void floor_blocker_last_part(struct object *object)
{
	if (object->x >= 0x140u)
	{
		floor_blocker_part_wait();
		return;
	}
	floor_blocker_write_cells(object, floor_blocker_shape_3);
	object->state++;
	floor_blocker_part_wait();
}

/* Does nothing until the scroll brings the next part in. */
void floor_blocker_part_wait(void)
{
}

/* Writes 4 columns of 3 floor cells from the given shape into the floor map at the object's column. */
void floor_blocker_write_cells(struct object *object, const uint8_t *cells)
{
	uint8_t floor_column = 0;
	struct floor_cell *place = NULL;

	floor_column = object->floor_blocker.floor_start + object->floor_blocker.part * 4;
	object->floor_blocker.floor_column = floor_column;
	floor_column -= 3u;
	for (ram.floor_columns_left = 4u; ram.floor_columns_left != 0u; ram.floor_columns_left--)
	{
		floor_column &= 0x3Fu;
		place = FLOOR_CELL(object->floor_blocker.floor_row + floor_column);
		AFTER(place, -64)->value = *cells;
		place->value = cells[4];
		AFTER(place, 64)->value = cells[8];
		floor_column++;
		cells++;
	}
}

/* Writes the first part of its shape into the floor map. */
void platform_scenery_first_part(struct object *object)
{
	platform_scenery_write_cells(object, platform_scenery_shape_1);
	object->platform_scenery.part++;
}

/* Writes the second part once the scroll brings it left of x 432. */
void platform_scenery_second_part(struct object *object)
{
	if (object->x >= 0x1B0u)
		return;
	platform_scenery_write_cells(object, platform_scenery_shape_2);
	object->platform_scenery.part++;
}

/* Writes the third part once left of x 400. */
void platform_scenery_third_part(struct object *object)
{
	if (object->x >= 0x190u)
		return;
	platform_scenery_write_cells(object, platform_scenery_shape_3);
	object->platform_scenery.part++;
}

/* Writes the fourth part once left of x 368. */
void platform_scenery_fourth_part(struct object *object)
{
	if (object->x >= 0x170u)
		return;
	platform_scenery_write_cells(object, platform_scenery_shape_4);
	object->platform_scenery.part++;
}

/* Writes the last part once left of x 336, and settles. */
void platform_scenery_last_part(struct object *object)
{
	if (object->x >= 0x150u)
	{
		platform_scenery_part_wait();
		return;
	}
	platform_scenery_write_cells(object, platform_scenery_shape_5);
	object->platform_scenery.part++;
	object->state = PLATFORM_SCENERY_REACT;
	platform_scenery_part_wait();
}

/* Does nothing until the scroll brings the next part in. */
void platform_scenery_part_wait(void)
{
}

/* Writes 4 columns of 3 floor cells from the given shape into the floor map at the object's column. */
void platform_scenery_write_cells(struct object *object, const uint8_t *cells)
{
	uint8_t floor_column = 0;
	struct floor_cell *place = NULL;

	floor_column = object->platform_scenery.floor_start + (object->platform_scenery.part << 2);
	object->platform_scenery.floor_column = floor_column;
	floor_column -= 3u;
	for (ram.floor_columns_left = 4u; ram.floor_columns_left != 0u; ram.floor_columns_left--)
	{
		floor_column &= 0x3Fu;
		place = FLOOR_CELL(object->platform_scenery.floor_row + floor_column);
		AFTER(place, -64)->value = *cells;
		place->value = cells[4];
		AFTER(place, 64)->value = cells[8];
		floor_column++;
		cells++;
	}
}

/* Sets up the platform scenery at the screen's right edge, taking the floor map's row and column there. */
void platform_scenery_start(struct object *object)
{
	uint8_t floor_cell = 0;
	uint16_t cell_place = 0;

	vector_object_setup(object, platform_scenery_setup);
	object->shadow_player = OF_NO_PLAYER;
	object->platform_scenery.held_up = 0x40u;
	object->x = 0x1BFu;
	object->y -= 2;
	floor_cell_under(object, &cell_place, &floor_cell);
	object->platform_scenery.floor_cell = floor_cell;
	ram.scenery_floor_column = cell_place;
	object->platform_scenery.floor_row = cell_place & 0xFFC0u;
	ram.scenery_floor_column = (ram.scenery_floor_column - 2u) & 0x3Fu;
	object->platform_scenery.floor_start = object->platform_scenery.floor_row | ram.scenery_floor_column;
	object->platform_scenery.part = PLATFORM_SCENERY_FIRST_PART;
	object->state++;
}

/* Gives its 20 columns of floor back to the cell it stood on (or, not held, crashes down). */
void platform_scenery_clear_floor(struct object *object)
{
	uint8_t floor_column = 0, stood_cell = 0;
	struct floor_cell *place = NULL;

	if (object->platform_scenery.held_up == 0u)
	{
		object->state = PLATFORM_SCENERY_CRASH;
		platform_scenery_crash(object);
		return;
	}
	object->state--;
	object->action = 0u;
	object->attack = HIT_NONE;
	floor_column = object->platform_scenery.floor_start;
	object->platform_scenery.floor_column = floor_column;
	floor_column -= 7u;
	stood_cell = object->platform_scenery.floor_cell;
	for (ram.floor_columns_left = 0x14u; ram.floor_columns_left != 0u; ram.floor_columns_left--)
	{
		floor_column &= 0x3Fu;
		place = FLOOR_CELL(object->platform_scenery.floor_row + floor_column);
		AFTER(place, -64)->value = stood_cell;
		place->value = stood_cell;
		AFTER(place, 64)->value = stood_cell;
		floor_column++;
	}
	platform_scenery_react(object);
}

/* Runs the platform's reaction. */
void platform_scenery_react(struct object *object)
{
	platform_scenery_react_steps(object);
}

/* Leaves the platform idle, settles it or presses it down, by its action. */
void platform_scenery_react_steps(struct object *object)
{
	switch (object->action & 0x7Fu)
	{
	case PLATFORM_SCENERY_REACT_IDLE:
		platform_scenery_idle();
		return;
	case PLATFORM_SCENERY_SETTLE:
		platform_scenery_settle(object);
		return;
	case PLATFORM_SCENERY_PRESS:
		platform_scenery_press(object);
		return;
	}
}

/* Puts the platform back on its floor and starts its animation again. */
void platform_scenery_settle(struct object *object)
{
	object->z = object->floor_z;
	object->animation_flags = ANIMATION_DRAW_NOW;
	object->action--;
	platform_scenery_idle();
}

/* Does nothing. */
void platform_scenery_idle(void)
{
}

/* Moves the platform by twice the players present and starts its animation again. */
void platform_scenery_press(struct object *object)
{
	object->z += (uint8_t)(ram.stage_player_count << 1);
	object->animation_flags = ANIMATION_DRAW_NOW;
	object->action--;
}

/* Sends the platform flying with its hit box. */
void platform_scenery_launch(struct object *object)
{
	object->platform_scenery.held_up = 0u;
	object->x_speed = 0x400;
	object->z_speed = 0x400;
	object->flags = OBJECT_SHOWN;
	vector_set_hit_box(object, platform_scenery_launch_box);
	object->state++;
}

/* Falls, hurting the enemies it touches, and lands with a crash that throws off two pieces. */
void platform_scenery_crash(struct object *object)
{
	uint32_t landed = 0;
	struct object *ignored16 = NULL, *piece = NULL;

	landed = vector_apply_gravity(object);
	if (landed == 0u)
	{
		check_hits_with_enemies(object);
		return;
	}
	vector_queue_sound(SOUND_BREAKS_IN_PIECES);
	object->animation = ANIMATION_RESTART | 1u;
	object->timer = 4u;
	spawn_list_2_child(object, platform_scenery_crash_debris_1, &ignored16, &landed);
	spawn_list_2_child(object, platform_scenery_crash_debris_2, &piece, &landed);
	object->state++;
	check_hits_with_enemies(object);
}

/* Waits 4 frames after the crash, then stops. */
void platform_scenery_crash_wait(struct object *object)
{
	if (--object->timer == 0u)
	{
		object->flags = OBJECT_SHOWN | OBJECT_INVULNERABLE;
		object->x_speed = 0;
		object->timer = 0x10u;
		object->state++;
	}
	check_hits_with_enemies(object);
}

/* Blinks for 16 frames and goes away. */
void platform_scenery_vanish(struct object *object)
{
	object->flags ^= OBJECT_SHOWN | OBJECT_INVULNERABLE;
	if (--object->timer == 0u)
		object->flags = OBJECT_FREE;
}

/* Sends a piece of the crashed platform flying. */
void scenery_debris_start(struct object *object)
{
	vector_object_setup(object, scenery_debris_setup);
	object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
	object->x_speed = -0x200;
	object->z_speed = 0x400;
	object->state++;
}

/* Bounces the piece once on landing. */
void scenery_debris_bounce(struct object *object)
{
	if (vector_apply_gravity(object))
	{
		object->z_speed = 0x200;
		object->state++;
	}
}

/* Lands the piece for good. */
void scenery_debris_land(struct object *object)
{
	if (vector_apply_gravity(object) == 0u)
	{
		scenery_debris_idle();
		return;
	}
	object->state++;
	scenery_debris_idle();
}

/* Does nothing once the piece lies. */
void scenery_debris_idle(void)
{
}

/* Writes its three floor parts back to plain floor as it leaves. */
void charging_scenery_clear_floor(struct object *object)
{
	object->charging_scenery.part = CHARGING_SCENERY_FIRST_PART;
	platform_scenery_write_cells(object, plain_floor_shape);
	object->charging_scenery.part++;
	platform_scenery_write_cells(object, plain_floor_shape);
	object->charging_scenery.part++;
	platform_scenery_write_cells(object, plain_floor_shape);
	object->charging_scenery.part++;
}

/* Writes the first part of its shape into the floor map. */
void charging_scenery_first_part(struct object *object)
{
	platform_scenery_write_cells(object, charging_scenery_shape_1);
	object->charging_scenery.part++;
}

/* Writes the second part once the scroll brings it left of x 384. */
void charging_scenery_second_part(struct object *object)
{
	if (object->x >= 0x180u)
		return;
	platform_scenery_write_cells(object, charging_scenery_shape_2);
	object->charging_scenery.part++;
}

/* Writes the last part once left of x 416. */
void charging_scenery_last_part(struct object *object)
{
	if (object->x >= 0x1A0u)
	{
		charging_scenery_part_wait();
		return;
	}
	platform_scenery_write_cells(object, charging_scenery_shape_3);
	object->charging_scenery.part++;
	charging_scenery_part_wait();
}

/* Does nothing until the scroll brings the next part in. */
void charging_scenery_part_wait(void)
{
}

/* Sets up the charging scenery behind the players, taking the floor map's row and column under it. */
void charging_scenery_start(struct object *object)
{
	uint8_t floor_cell = 0;
	uint16_t cell_place = 0;

	vector_object_setup(object, charging_scenery_setup);
	object->flags = OBJECT_SHOWN;
	object->shadow_player = OF_NO_PLAYER;
	object->y -= 2;
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_1;
	floor_cell_under(object, &cell_place, &floor_cell);
	object->charging_scenery.floor_cell = floor_cell;
	ram.scenery_floor_column = cell_place;
	object->charging_scenery.floor_row = cell_place & 0xFFC0u;
	ram.scenery_floor_column = (ram.scenery_floor_column - 2u) & 0x3Fu;
	object->charging_scenery.floor_start = object->charging_scenery.floor_row | ram.scenery_floor_column;
	object->charging_scenery.part = CHARGING_SCENERY_FIRST_PART;
	object->state++;
}

/* Waits until its three floor parts are written. */
void charging_scenery_wait_shape(struct object *object)
{
	if (object->charging_scenery.part == CHARGING_SCENERY_PART_WAIT)
		object->state++;
}

/* Picks a player object in play, starting from a random one (the frame count's low byte). */
struct object *pick_random_player(void)
{
	uint8_t slot = 0, tries = 0;
	struct object *player = NULL;

	slot = ram.frame_count;
	for (tries = 0u; tries < 4u; tries++)
	{
		player = OBJECT(player_objects[slot & 3u]);
		slot = player->flags;
		if (slot != 0u)
			break;
		slot++;
	}
	return player;
}

/* Once on screen with a player at the right angle, charges up and left, letting out one or two goons
   with hats. */
void charging_scenery_wait_target(struct object *object)
{
	struct object *ignored_object_2 = NULL;
	uint32_t slot_found = 0;
	struct object *target = NULL;

	if (object->x >= 0x128u)
		return;
	target = pick_random_player();
	vector_measure_target(object, target);
	if (object->target_direction != 0xA0u)
		return;
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	object->x_speed = -0x200;
	object->y_speed = -0x400;
	object->state++;
	charging_scenery_clear_floor(object);
	vector_spawn_child(object, &ignored_object_2, &slot_found, charging_scenery_goon_left);
	if (ram.player_count <= 2u)
		return;
	vector_spawn_child(object, &ignored_object_2, &slot_found, charging_scenery_goon_right);
}

/* Charges, hurting the players and the enemies in turn, until it leaves at the top. */
void charging_scenery_charge(struct object *object)
{
	if (object->y < 0x40u)
	{
		object->flags = OBJECT_FREE;
		return;
	}
	object->flags ^= OBJECT_HITTABLE;
	if ((object->flags & OBJECT_HITTABLE) != 0u)
	{
		object->attack = HIT_HEAVY_BLOW;
		return;
	}
	object->attack = HIT_KNOCK_BACK;
	check_hits_with_enemies(object);
}

/* Sets up the solid scenery raised off the floor and blocks the floor cells under it. */
void solid_scenery_start(struct object *object)
{
	vector_object_setup(object, solid_scenery_setup);
	object->flags = OBJECT_SHOWN;
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_1;
	object->z += 0x4C;
	scenery_block_floor(object);
	object->state++;
	solid_scenery_idle();
}

/* Does nothing. */
void solid_scenery_idle(void)
{
}

/* Sets the rising scenery up, with a different look and place for the second one, and the camera x it
   waits for. */
void rising_scenery_start(struct object *object)
{
	vector_object_setup(object, rising_scenery_setup);
	object->flags = OBJECT_SHOWN;
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_2;
	if (object->parameter != 0u)
	{
		ram.rising_scenery_cue = 0u;
		object->kind = KIND_MOES_AND_GORGE_SCENERY;
		object->animation = 7u;
		object->x += 8u;
		object->y -= 2;
	}
	object->rising_scenery.trigger_x = rising_scenery_camera_xs[object->parameter];
	object->state++;
}

/* Waits for the camera, then starts rising, with a sound for the first. */
void rising_scenery_wait_camera(struct object *object)
{
	if (ram.camera_x < object->rising_scenery.trigger_x)
		return;
	if (object->parameter == 0u)
		vector_queue_sound(SOUND_STREET_SCENERY);
	object->z_speed = 0x200;
	object->timer = 0x40u;
	object->state++;
}

/* Rises out of the stage for 64 frames holding the scroll, then goes away. */
void rising_scenery_rise(struct object *object)
{
	uint8_t timer_left = 0;

	ram.camera_x_held--;
	if (--object->timer == 0u)
		object->flags = OBJECT_FREE;
	timer_left = object->timer;
	if (timer_left == 0x20u)
		ram.rising_scenery_cue = timer_left;
}

/* Sets the scenery up at x 416 with the speed, animation and attributes its parameter picks. */
void looping_scenery_start(struct object *object)
{
	const struct looping_scenery_move *looping_scenery_move = NULL;

	vector_object_setup(object, looping_scenery_setup);
	object->flags = OBJECT_SHOWN;
	object->x = 0x1A0u;
	looping_scenery_move = &looping_scenery_moves[object->parameter];
	object->x_speed = looping_scenery_move->x_speed;
	object->animation = looping_scenery_move->animation | ANIMATION_RESTART;
	object->attributes = looping_scenery_move->attributes;
	object->state++;
}

/* Keeps the scenery's x within 0 to 511 so it comes round again. */
void looping_scenery_wrap(struct object *object)
{
	object->x &= 0x1FFu;
}

/* Keeps the scenery coming round until the camera passes 1,712. */
void looping_scenery_wrap_until_camera(struct object *object)
{
	object->x &= 0x1FFu;
	if (ram.camera_x >= 0x6B0u)
		object->state++;
}

/* Lets the scenery move off, gone past x 448. */
void looping_scenery_leave(struct object *object)
{
	object->x &= 0x1FFu;
	if (!X_BETWEEN(object->x, PAST_LEFT(0x40), PAST_RIGHT(0x40)))
		object->flags = OBJECT_FREE;
}
