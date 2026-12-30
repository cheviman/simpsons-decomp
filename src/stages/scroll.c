/**
 *    Name:        stages/scroll.c
 *    Description: the camera, the stages' scrolling and the screen shake
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Each frame of a step: clears the camera's move, runs the screen shake and the step's scrolling (the
   camera for stages 1-4 and 8, the special scrolls of the cemetery and stages 5-7, story 1's). */
void stage_scroll(void)
{
	ram.camera_x_speed = 0;
	ram.camera_y_speed = 0;
	screen_shake();
	switch (ram.game_step & 0x7F)
	{
	case STEP_PORTRAITS:
	case STEP_BONUS_1:
	case STEP_STORY_2:
	case STEP_STORY_3:
	case STEP_BONUS_2:
	case STEP_STORY_4:
	case STEP_ENDING:
		stage_scroll_none();
		return;
	case STEP_STORY_1:
		story_1_scroll();
		return;
	case STEP_STAGE_1:
	case STEP_STAGE_2:
	case STEP_STAGE_3_FOREST:
	case STEP_STAGE_4:
	case STEP_STAGE_8:
		stage_follow_camera();
		return;
	case STEP_STAGE_3_CEMETERY:
		cemetery_scroll_update();
		return;
	case STEP_STAGE_5:
		stage_5_scroll();
		return;
	case STEP_STAGE_6:
		dreamland_scroll();
		return;
	case STEP_STAGE_7:
		stage_7_scroll();
		return;
	}
	unreachable();
}

/* Stages 1, 2, 3's forest, 4 and 8: the camera follows the stage's record. */
void stage_follow_camera(void)
{
	camera_update();
}

/* Stage 3's cemetery (step 7): runs its scroll's step (stage_scroll_step). */
void cemetery_scroll_update(void)
{
	switch (ram.stage_scroll_step & 0x7F)
	{
	case CEMETERY_SCROLL_START:
		cemetery_scroll_start();
		return;
	case CEMETERY_SCROLL_SPEED_UP:
		cemetery_scroll_speed_up();
		return;
	case CEMETERY_SCROLL_CRUISE:
		cemetery_scroll_cruise();
		return;
	case CEMETERY_SCROLL_SLOW_DOWN:
		cemetery_scroll_slow_down();
		return;
	case CEMETERY_PUT_IN_BOSS:
		cemetery_put_in_boss();
		return;
	case CEMETERY_FOLLOW_CAMERA:
		cemetery_follow_camera();
		return;
	}
	unreachable();
}

/* The cemetery's first step: makes layer B the camera's main layer, plays a sound and the next part's
   music, and goes on. */
void cemetery_scroll_start(void)
{
	ram.layer_a_edges_on = 1;
	ram.layer_rows_on = 1;
	ram.camera_main_layer = 1;
	vector_queue_sound(SOUND_HEAVY_MOVEMENT);
	ram.stage_part++;
	vector_play_scene_music();
	ram.stage_scroll_step++;
}

/* The cemetery's second step: scrolls up, the speed growing every other frame up to 144 256ths of a
   pixel a frame. */
void cemetery_scroll_speed_up(void)
{
	if (!(ram.frame_count & 1))
	{
		int16_t speed = ram.cemetery_scroll_speed + 1;

		if (speed >= PIXELS(9) / 16)
		{
			ram.cemetery_scroll_speed = PIXELS(9) / 16;
			ram.stage_scroll_step++;
		}
		else
			ram.cemetery_scroll_speed = speed;
	}
	cemetery_scroll_up();
}

/* The cemetery's third step: scrolls up until near the top of the climb, where it starts slowing down. */
void cemetery_scroll_cruise(void)
{
	cemetery_scroll_up();
	if ((int16_t)ram.cemetery_scroll > 1248)
		ram.stage_scroll_step++;
}

/* The cemetery's fourth step: slows down; at the top stops, lays 6 rows of 9 cells of floor in the floor
   map and plays a sound. */
void cemetery_scroll_slow_down(void)
{
	ram.cemetery_scroll_speed--;
	cemetery_scroll_up();
	if ((int16_t)ram.cemetery_scroll < 1280)
		return;
	ram.cemetery_scroll_speed = 0;
	ram.layer_a_scroll_y = 1280;
	ram.cemetery_scroll = 1280;
	struct floor_map_cell *tile = FLOOR_MAP_CELL(FLOOR_AT(32, 17));
	for (ram.cemetery_floor_rows_left = 6; ram.cemetery_floor_rows_left != 0; ram.cemetery_floor_rows_left--)
	{
		struct floor_map_cell *row_start = tile;

		for (ram.cemetery_floor_cells_left = 9; ram.cemetery_floor_cells_left != 0; ram.cemetery_floor_cells_left--)
		{
			tile->value = 0x10;
			tile = AFTER(tile, 1);
		}
		tile = AFTER(row_start, 64);
	}
	vector_queue_sound(SOUND_SCROLL_SLOWS_DOWN);
	ram.stage_scroll_step++;
}

/* The cemetery's fifth step: once 2 enemies or fewer are left, puts in stage 3's boss and its door. */
void cemetery_put_in_boss(void)
{
	if (ram.enemies_present > 2)
		return;
	struct object *new_object;
	vector_find_free_slot(0, &new_object);
	new_object->type = 62;
	struct object *object;
	vector_find_free_slot(1, &object);
	object->type = -19;
	ram.stage_scroll_step++;
}

/* The cemetery's last step: the camera follows the stage's path, with both layers and layer A's second y
   at their fixed offsets. */
void cemetery_follow_camera(void)
{
	camera_update();
	ram.layer_a_offset_x = 304;
	ram.layer_b_offset_x = 304;
	ram.layer_a_offset_y2 = -256;
}

/* Moves the cemetery's scroll up by its speed into layer A's y scroll, with layer A's y offset by
   stage_3_part_2_layer_offsets; the players can not push the camera meanwhile. */
void cemetery_scroll_up(void)
{
	const struct layer_offset_step *offset_record = &stage_3_part_2_layer_offsets[ram.cemetery_layer_offset_step];
	int16_t offset_y = offset_record->offset_y;

	if (offset_record->until <= (int16_t)ram.layer_a_scroll_y)
	{
		ram.cemetery_layer_offset_step++;
		offset_y = offset_record[1].until;
	}
	ram.layer_a_offset_y = offset_y;
	uint32_t moved_cemetery_y = ((ram.cemetery_scroll << 8) | ram.cemetery_scroll_fraction) + (uint16_t)ram.cemetery_scroll_speed;
	ram.layer_a_scroll_y = moved_cemetery_y >> 8;
	ram.layer_a_scroll_y_fraction = moved_cemetery_y;
	ram.cemetery_scroll = moved_cemetery_y >> 8;
	ram.cemetery_scroll_fraction = moved_cemetery_y;
	ram.players_push_x = 0;
	ram.players_push_y = 0;
}

/* Stage 5 (step 9): the camera follows the stage's record and, by stage_scroll_step, the stage moves on
   to its next part at each of 8 places. */
void stage_5_scroll(void)
{
	camera_update();
	const uint16_t *part = &stage_5_scroll_parts[ram.stage_scroll_step * 2];
	switch (ram.stage_scroll_step)
	{
	case STAGE_5_NEXT_PART:
	case STAGE_5_NEXT_PART_2:
	case STAGE_5_NEXT_PART_3:
	case STAGE_5_NEXT_PART_4:
	case STAGE_5_NEXT_PART_5:
	case STAGE_5_NEXT_PART_6:
	case STAGE_5_NEXT_PART_7:
	case STAGE_5_NEXT_PART_8:
		stage_5_next_part(part);
		return;
	case STAGE_5_SCROLL_END:
		stage_5_scroll_end();
		return;
	}
	unreachable();
}

/* When the camera's x reaches the part's place, moves to the stage's next part and plays its sound. */
void stage_5_next_part(const uint16_t *part)
{
	if ((int16_t)*part <= (int16_t)ram.camera_x)
	{
		ram.stage_scroll_step++;
		ram.stage_part++;
		vector_queue_sound(part[1]);
	}
}

/* Stage 5 past its last part: nothing more. */
void stage_5_scroll_end(void)
{
}

/* Stage 7's first scroll step: when the camera's x reaches 1,552 pixels, moves to the stage's next part
   and its music. */
void stage_7_next_part(void)
{
	if ((int16_t)ram.camera_x >= 1552)
	{
		ram.stage_scroll_step++;
		ram.stage_part++;
		vector_play_scene_music();
	}
}

/* Stage 7 past its part: nothing more. */
void stage_7_scroll_end(void)
{
}

/* Steps without scrolling (the bonus stages, the stories but the first, the ending). */
void stage_scroll_none(void)
{
}

/* Story 1 (step 1): adds the camera's move to layer A's x and y scroll. */
void story_1_scroll(void)
{
	uint32_t moved_layer_a_x = ((ram.layer_a_scroll_x << 8) | ram.layer_a_scroll_x_fraction) + ram.camera_x_speed;

	ram.layer_a_scroll_x = moved_layer_a_x >> 8;
	ram.layer_a_scroll_x_fraction = moved_layer_a_x;
	uint32_t moved_layer_a_y = ((ram.layer_a_scroll_y << 8) | ram.layer_a_scroll_y_fraction) + ram.camera_y_speed;
	ram.layer_a_scroll_y = moved_layer_a_y >> 8;
	ram.layer_a_scroll_y_fraction = moved_layer_a_y;
}

/* Runs the screen shake while one is on (screen_shake_on). */
void screen_shake(void)
{
	switch (ram.screen_shake_on & 0x7F)
	{
	case SCREEN_SHAKE_NONE:
		screen_shake_none();
		return;
	case SCREEN_SHAKE_BY_KIND:
		screen_shake_by_kind();
		return;
	}
	unreachable();
}

/* No screen shake. */
void screen_shake_none(void)
{
}

/* Runs the screen shake of its kind (screen_shake_kind). */
void screen_shake_by_kind(void)
{
	switch (ram.screen_shake_kind & 0x7F)
	{
	case 0:
	case 1:
	case 2:
		break;
	}
	screen_shake_advance();
}

/* Every other frame moves both layers by the shake's next step (screen_shake_steps) and the sprites the
   other way, until the kind's length (screen_shake_lengths), then ends the shake. */
void screen_shake_advance(void)
{
	if (ram.screen_shake_frame != 1)
	{
		ram.screen_shake_frame++;
		return;
	}
	ram.screen_shake_frame = 0;
	const struct shake_step *shake = &screen_shake_steps[ram.screen_shake_step & 7];
	int16_t pixels = ((uint8_t)shake->pixels << 8) | shake->fraction;
	uint32_t moved_layer_a_x = ((ram.layer_a_scroll_x << 8) | ram.layer_a_scroll_x_fraction) + pixels;
	ram.layer_a_scroll_x = moved_layer_a_x >> 8;
	ram.layer_a_scroll_x_fraction = moved_layer_a_x;
	uint32_t moved_layer_b_x = ((ram.layer_b_scroll_x << 8) | ram.layer_b_scroll_x_fraction) + pixels;
	ram.layer_b_scroll_x = moved_layer_b_x >> 8;
	ram.layer_b_scroll_x_fraction = moved_layer_b_x;
	uint16_t back_pixels = (int8_t)-shake->pixels;
	ram.sprite_scroll_x += back_pixels;
	place_sprites_x(ram.sprite_scroll_x);
	if (++ram.screen_shake_step != screen_shake_lengths[ram.screen_shake_kind])
	{
		ram.screen_shake_frame++;
		return;
	}
	ram.screen_shake_step = 0;
	ram.screen_shake_on = SCREEN_SHAKE_NONE;
	ram.screen_shake_kind = 0;
}

/* Moves the camera and layers by the players' push (unless held) within the current camera entry's
   limits, takes the entry's layer and scroll flags, advances the entry when due and caps fast x speed at
   3 pixels a frame. */
void camera_update(void)
{
	if (ram.camera_x_held)
		ram.players_push_x = 0;
	if (ram.camera_y_held)
		ram.players_push_y = 0;
	if (ram.players_push_x > 0)
		ram.camera_wait_frames = 0;
	ram.camera_entry_advance = 0;
	const struct camera_check *checks = LIST_OF(STAGES_DATA, struct camera_check, DATA_OF(STAGES_DATA, struct camera_entry, ram.stage_record_entry)->data);
	ram.camera_x_speed += ram.players_push_x;
	ram.camera_y_speed -= ram.players_push_y;
	camera_check_x(checks);
	checks = LIST_OF(STAGES_DATA, struct camera_check, DATA_OF(STAGES_DATA, struct camera_entry, ram.stage_record_entry)->data);
	camera_check_y(checks + 2);
	uint32_t moved_camera_x = ((ram.camera_x << 8) | ram.camera_x_fraction) + ram.camera_x_speed;
	ram.camera_x = moved_camera_x >> 8;
	ram.camera_x_fraction = moved_camera_x;
	uint32_t moved_camera_y = ((ram.camera_y << 8) | ram.camera_y_fraction) + ram.camera_y_speed;
	ram.camera_y = moved_camera_y >> 8;
	ram.camera_y_fraction = moved_camera_y;
	const struct camera_scroll *scroll = DATA_OF(STAGES_DATA, struct camera_scroll, DATA_OF(STAGES_DATA, struct camera_entry, ram.stage_record_entry)->data + 12);
	camera_scroll_layers(scroll);
	ram.layer_a_edges_on = scroll->layer_a_edges;
	ram.layer_b_edges_on = scroll->layer_b_edges;
	ram.layer_columns_on = scroll->columns;
	ram.layer_rows_on = scroll->rows;
	ram.stage_scrolls_on = scroll->scrolls;
	if (ram.camera_entry_advance != 0)
		ram.stage_record_entry += 4;
	if (!ram.draw_all_layer_edges && ram.layer_columns_on)
	{
		if (ram.camera_x_speed >= PIXELS(3))
			ram.camera_x_speed = PIXELS(3);
	}
	ram.players_push_x = 0;
	ram.players_push_y = 0;
}

/* Runs the entry's x check for the way the camera moves (its first record for right, its second for
   left). */
void camera_check_x(const struct camera_check *entry_data)
{
	if (ram.camera_x_speed < 0)
	{
		entry_data++;
		switch (entry_data->kind & 0x7F)
		{
		case CAMERA_STOP_AT_X_LEFT:
			camera_stop_at_x_left(entry_data);
			break;
		case CAMERA_DROP_PUSH_X:
			camera_drop_push_x();
			break;
		case CAMERA_X_FREE_LEFT:
			camera_x_free_left();
			break;
		case CAMERA_X_FOLLOWS_Y_DOWN:
			camera_x_follows_y_down(entry_data);
			break;
		case CAMERA_X_FOLLOWS_Y_UP:
			camera_x_follows_y_up(entry_data);
			break;
		}
		return;
	}
	switch (entry_data->kind & 0x7F)
	{
	case CAMERA_STOP_AT_X:
		camera_stop_at_x(entry_data);
		break;
	case CAMERA_DROP_PUSH_X:
		camera_drop_push_x();
		break;
	case CAMERA_NEXT_ENTRY_AT_X:
		camera_next_entry_at_x();
		break;
	case CAMERA_X_FOLLOWS_Y_DOWN:
		camera_x_follows_y_down(entry_data);
		break;
	case CAMERA_X_FOLLOWS_Y_UP:
		camera_x_follows_y_up(entry_data);
		break;
	}
}

/* Moving right: the move is cut so that the camera stops at the check's x. */
void camera_stop_at_x(const struct camera_check *check)
{
	if (check->place <= (int16_t)((ram.camera_x_speed + ((ram.camera_x << 8) | ram.camera_x_fraction)) >> 8))
		ram.camera_x_speed = (check->place_low << 8) - (((ram.camera_x & 0xFF) << 8) | ram.camera_x_fraction);
}

/* Moving right: counts the frames the camera waits (unless held) and moves to the record's next entry
   once the camera passes the entry's x. */
void camera_next_entry_at_x(void)
{
	if (!ram.camera_x_held)
		ram.camera_wait_frames++;
	uint32_t moved_camera_x = ram.camera_x_speed + ((ram.camera_x << 8) | ram.camera_x_fraction);
	if (DATA_OF(STAGES_DATA, struct camera_entry, ram.stage_record_entry)->x <= (uint16_t)(moved_camera_x >> 8))
		camera_next_entry();
}

/* The x move follows the y move going down, scaled by the check's ratio (the players' x push dropped). */
void camera_x_follows_y_down(const struct camera_check *check)
{
	camera_drop_push_x();
	if (ram.camera_y_speed < 0)
	{
		camera_drop_push_y();
		return;
	}
	ram.camera_scaled_move = ram.camera_y_speed;
	ram.camera_x_speed = camera_scale_move(check->ratio);
}

/* The x move follows the y move going up, scaled by the check's ratio (the players' x push dropped). */
void camera_x_follows_y_up(const struct camera_check *check)
{
	camera_drop_push_x();
	if (ram.camera_y_speed >= 0)
	{
		camera_drop_push_y();
		return;
	}
	ram.camera_scaled_move = -ram.camera_y_speed;
	ram.camera_x_speed = camera_scale_move(check->ratio);
}

/* Moving left: no check. */
void camera_x_free_left(void)
{
}

/* Moving left: the move is cut so that the camera stops at the check's x. */
void camera_stop_at_x_left(const struct camera_check *check)
{
	if ((int16_t)((ram.camera_x_speed + ((ram.camera_x << 8) | ram.camera_x_fraction)) >> 8) <= check->place)
		ram.camera_x_speed = (check->place_low << 8) - (((ram.camera_x & 0xFF) << 8) | ram.camera_x_fraction);
}

/* Takes the players' x push back out of the x move: the camera does not move in x. */
void camera_drop_push_x(void)
{
	ram.camera_x_speed -= ram.players_push_x;
}

/* Runs the entry's y check for the way the camera moves (its first record for down, its second for up). */
void camera_check_y(const struct camera_check *entry_data)
{
	if (ram.camera_y_speed < 0)
	{
		entry_data++;
		switch (entry_data->kind & 0x7F)
		{
		case CAMERA_Y_FREE_UP:
			camera_y_free_up();
			break;
		case CAMERA_STOP_AT_Y_UP:
			camera_stop_at_y_up(entry_data);
			break;
		case CAMERA_DROP_PUSH_Y:
			camera_drop_push_y();
			break;
		case CAMERA_Y_FREE:
			camera_y_free();
			break;
		}
		return;
	}
	switch (entry_data->kind & 0x7F)
	{
	case CAMERA_Y_FREE_DOWN:
		camera_y_free_down();
		break;
	case CAMERA_STOP_AT_Y:
		camera_stop_at_y(entry_data);
		break;
	case CAMERA_DROP_PUSH_Y:
		camera_drop_push_y();
		break;
	case CAMERA_Y_FREE:
		camera_y_free();
		break;
	}
}

/* Moving down: no check. */
void camera_y_free_down(void)
{
}

/* Moving up: no check. */
void camera_y_free_up(void)
{
}

/* Moving down: the move is cut so that the camera stops at the check's y. */
void camera_stop_at_y(const struct camera_check *check)
{
	if (check->place <= (int16_t)((ram.camera_y_speed + ((ram.camera_y << 8) | ram.camera_y_fraction)) >> 8))
		ram.camera_y_speed = (check->place_low << 8) - (((ram.camera_y & 0xFF) << 8) | ram.camera_y_fraction);
}

/* No y check. */
void camera_y_free(void)
{
}

/* Moving up: the move is cut so that the camera stops at the check's y. */
void camera_stop_at_y_up(const struct camera_check *check)
{
	if ((int16_t)((ram.camera_y_speed + ((ram.camera_y << 8) | ram.camera_y_fraction)) >> 8) <= check->place)
		ram.camera_y_speed = (check->place_low << 8) - (((ram.camera_y & 0xFF) << 8) | ram.camera_y_fraction);
}

/* Takes the players' y push back out of the y move: the camera does not move in y. */
void camera_drop_push_y(void)
{
	ram.camera_y_speed += ram.players_push_y;
}

/* Moves the camera's main layer by the camera's move and the other layer by the entry's x and y ratios,
   and sets the layers' offsets to the side the new tiles come in from. */
void camera_scroll_layers(const struct camera_scroll *entry_data)
{
	ram.camera_main_layer = entry_data->main_layer;
	ram.layer_move_x = ram.camera_x_speed;
	ram.layer_move_y = ram.camera_y_speed;
	layer_scroll_move(layer_scroll_records[ram.camera_main_layer]);
	const struct layer_scroll *scroll = layer_scroll_records[(ram.camera_main_layer + 1) & 1];
	ram.camera_scaled_move = ram.camera_x_speed;
	uint8_t ratio = entry_data->ratio;
	ram.layer_move_x = camera_scale_move(ratio);
	ram.camera_scaled_move = ram.camera_y_speed;
	ram.layer_move_y = camera_scale_move(ratio);
	layer_scroll_move(scroll);
	ram.layer_a_offset_x = 0;
	ram.layer_b_offset_x = 0;
	if (ram.camera_x_speed >= 0)
	{
		ram.layer_a_offset_x = 352;
		ram.layer_b_offset_x = 352;
	}
	ram.layer_a_offset_y = 0;
	ram.layer_b_offset_y = 0;
	if (ram.camera_y_speed >= 0)
	{
		ram.layer_a_offset_y = 224;
		ram.layer_b_offset_y = 224;
	}
}

/* Adds the layer's x and y move to the two scroll positions its layer_scroll record points to. */
void layer_scroll_move(const struct layer_scroll *scroll)
{
	struct scroll_axis *x_variable = layer_scroll_x_of(scroll);
	uint32_t moved_x = ram.layer_move_x + ((x_variable->position << 8) | x_variable->fraction);

	x_variable->position = moved_x >> 8;
	x_variable->fraction = moved_x;
	struct scroll_axis *y_variable = layer_scroll_y_of(scroll);
	uint32_t moved_y = ram.layer_move_y + ((y_variable->position << 8) | y_variable->fraction);
	y_variable->position = moved_y >> 8;
	y_variable->fraction = moved_y;
}

/* Moves to the stage record's next entry and runs its start (by its first byte). */
void camera_next_entry(void)
{
	ram.stage_record_entry += 4;
	const struct camera_entry *entry = LIST_OF(STAGES_DATA, struct camera_entry, ram.stage_record_entry);
	switch (DATA_OF(STAGES_DATA, struct camera_check, entry->data)->kind & 0x7F)
	{
	case CAMERA_ENTRY_START_NONE:
	case CAMERA_ENTRY_START_NONE_2:
		camera_entry_start_none();
		return;
	case CAMERA_MOVE_TO_LAST_ENTRY_X:
		camera_move_to_last_entry_x(entry);
		return;
	case CAMERA_ENTRY_START_GOING_UP:
		camera_entry_start_going_up(entry);
		return;
	case CAMERA_ENTRY_START_GOING_DOWN:
		camera_entry_start_going_down(entry);
		return;
	}
	unreachable();
}

/* An entry with nothing to do at its start. */
void camera_entry_start_none(void)
{
}

/* Start of a camera entry going up: drops an upward push on y, keeps the camera's y and sets the x move
   onto the last entry's x. */
void camera_entry_start_going_up(const struct camera_entry *entry)
{
	if (ram.camera_y_speed < 0)
		camera_drop_push_y();
	ram.entry_start_camera_y = ((ram.camera_y & 0xFF) << 8) | ram.camera_y_fraction;
	camera_move_to_last_entry_x(entry);
}

/* Start of a camera entry going down: drops the other way's push on y, keeps the camera's y and sets the
   x move onto the last entry's x. */
void camera_entry_start_going_down(const struct camera_entry *entry)
{
	if (ram.camera_y_speed >= 0)
		camera_drop_push_y();
	ram.entry_start_camera_y = ((ram.camera_y & 0xFF) << 8) | ram.camera_y_fraction;
	camera_move_to_last_entry_x(entry);
}

/* Sets the x move so that the camera goes just past the last entry's x. */
void camera_move_to_last_entry_x(const struct camera_entry *entry)
{
	uint16_t to_last_x = ((entry - 1)->x << 8) - (((ram.camera_x & 0xFF) << 8) | ram.camera_x_fraction);

	ram.camera_x_speed = (((to_last_x >> 8) + 1) << 8) | (uint8_t)to_last_x;
}

/* Scales the camera's scaled move by ratio: -3 a quarter, -2 a half, -1 and 1 as it is, 0 none, 2
   double, 3 four times. */
int16_t camera_scale_move(uint8_t ratio)
{
	switch (ratio & 0x7F)
	{
	case CAMERA_SCALE_NONE:
		return camera_scale_none();
	case 1:
	case 0x7F:
		return camera_scale_same();
	case CAMERA_SCALE_DOUBLE:
		return camera_scale_double();
	case CAMERA_SCALE_QUADRUPLE:
		return camera_scale_quadruple();
	case CAMERA_SCALE_QUARTER & 0x7F:
		return camera_scale_quarter();
	case CAMERA_SCALE_HALF & 0x7F:
		return camera_scale_half();
	}
	unreachable();
}

/* Returns the camera's scaled move divided by 4. */
int16_t camera_scale_quarter(void)
{
	return ram.camera_scaled_move >> 2;
}

/* Returns the camera's scaled move divided by 2. */
int16_t camera_scale_half(void)
{
	return ram.camera_scaled_move >> 1;
}

/* Returns the camera's scaled move as it is. */
int16_t camera_scale_same(void)
{
	return ram.camera_scaled_move;
}

/* No move. */
int16_t camera_scale_none(void)
{
	return 0;
}

/* Returns the camera's scaled move times 2. */
int16_t camera_scale_double(void)
{
	return (uint32_t)ram.camera_scaled_move << 1;
}

/* Returns the camera's scaled move times 4. */
int16_t camera_scale_quadruple(void)
{
	return ram.camera_scaled_move << 2;
}

/* Stage 6, Dreamland (step 11): layer A scrolls down a line a frame without end, layer B and the sprites
   bob a pixel every 8 frames, turning every 32 frames, and the camera follows the stage's record. */
void dreamland_scroll(void)
{
	uint32_t moved_layer_a_y = ((ram.layer_a_scroll_y << 8) | ram.layer_a_scroll_y_fraction) + PIXELS(1);
	uint32_t layer_a_scroll_y_halfword = (uint16_t)moved_layer_a_y;

	LOW_BYTE(ram.layer_a_scroll_y) = layer_a_scroll_y_halfword >> 8;
	ram.layer_a_scroll_y_fraction = layer_a_scroll_y_halfword;
	HIGH_BYTE(ram.layer_a_scroll_y) = (moved_layer_a_y >> 16) & 1;
	uint8_t scroll_step = ram.stage_scroll_step;
	if (scroll_step & 0x20)
	{
		if (!(scroll_step & 7))
			ram.layer_b_scroll_y--;
	}
	else if (!(scroll_step & 7))
		ram.layer_b_scroll_y++;
	scroll_step = ram.stage_scroll_step;
	if (ram.flip_screen)
		scroll_step = ~scroll_step;
	if (scroll_step & 0x20)
	{
		if (!(ram.stage_scroll_step & 7))
			ram.sprite_scroll_y--;
	}
	else if (!(ram.stage_scroll_step & 7))
		ram.sprite_scroll_y++;
	ram.stage_scroll_step++;
	place_sprites_x(ram.sprite_scroll_x);
	place_sprites_y(ram.sprite_scroll_y);
	camera_update();
}

/* Stage 7's scroll: the camera follows the stage's record and, by stage_scroll_step, the stage moves on
   to its next part or ends its scroll. */
void stage_7_scroll(void)
{
	camera_update();
	switch (ram.stage_scroll_step & 0x7F)
	{
	case STAGE_7_NEXT_PART:
		stage_7_next_part();
		return;
	case STAGE_7_SCROLL_END:
		stage_7_scroll_end();
		return;
	}
	unreachable();
}
