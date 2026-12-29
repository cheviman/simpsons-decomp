/**
 *    Name:        stages/scroll.c
 *    Description: the camera, the stages' scrolling and the screen shake
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Each frame of a step: clears the camera's move, runs the screen shake and the step's scrolling (the
   camera for stages 1-4 and 8, the special scrolls of the cemetery and stages 5-7, story 1's). */
uint16_t stage_scroll(uint16_t controls_port)
{
	ram.camera_x_speed = 0;
	ram.camera_y_speed = 0;
	controls_port = screen_shake(controls_port);
	switch ((int8_t)(uint8_t)((uint32_t)ram.game_step << 1))
	{
	case 0:
	case 6:
	case 10:
	case 20:
	case 24:
	case 28:
	case 32:
		stage_scroll_none();
		return controls_port;
	case 2:
		story_1_scroll();
		return controls_port;
	case 4:
	case 8:
	case 12:
	case 16:
	case 30:
		return stage_follow_camera();
	case 14:
		return cemetery_scroll_update(controls_port);
	case 18:
		return stage_5_scroll();
	case 22:
		return dreamland_scroll();
	case 26:
		return stage_7_scroll();
	}
	unreachable();
}

/* Stages 1, 2, 3's forest, 4 and 8: the camera follows the stage's record. */
uint16_t stage_follow_camera(void)
{
	uint16_t entry_data = 0;

	entry_data = camera_update();
	return entry_data;
}

/* Stage 3's cemetery (step 7): runs its scroll's step (stage_scroll_step). */
uint16_t cemetery_scroll_update(uint16_t controls_port)
{
	switch ((int8_t)(uint8_t)((uint32_t)ram.stage_scroll_step << 1))
	{
	case 0:
		cemetery_scroll_start();
		return controls_port;
	case 2:
		cemetery_scroll_speed_up();
		return controls_port;
	case 4:
		cemetery_scroll_cruise();
		return controls_port;
	case 6:
		cemetery_scroll_slow_down();
		return controls_port;
	case 8:
		return ADDRESS(cemetery_put_in_boss(OBJECT(controls_port)));
	case 10:
		return cemetery_follow_camera();
	}
	unreachable();
}

/* The cemetery's step 0: makes layer B the camera's main layer, queues sound 5A00 and the next part's
   music, and goes on. */
void cemetery_scroll_start(void)
{
	uint16_t command = 0;

	ram.layer_a_edges_on = 1u;
	ram.layer_rows_on = 1u;
	ram.camera_main_layer = 1u;
	command = 0x5A00u;
	vector_queue_sound(command);
	ram.stage_part++;
	vector_play_scene_music();
	ram.stage_scroll_step++;
}

/* The cemetery's step 1: scrolls up, the speed growing every other frame up to 0090. */
void cemetery_scroll_speed_up(void)
{
	uint16_t speed = 0;

	if ((ram.frame_count & 1u) != 0u)
	{
		cemetery_scroll_up();
		return;
	}
	speed = ram.cemetery_scroll_speed + 1u;
	if ((int16_t)speed >= 0x90)
	{
		ram.cemetery_scroll_speed = 0x90u;
		ram.stage_scroll_step++;
		cemetery_scroll_up();
		return;
	}
	ram.cemetery_scroll_speed = speed;
	cemetery_scroll_up();
}

/* The cemetery's step 2: scrolls up until past 04E0. */
void cemetery_scroll_cruise(void)
{
	cemetery_scroll_up();
	if ((int16_t)ram.cemetery_scroll > 0x4E0)
		ram.stage_scroll_step++;
}

/* The cemetery's step 3: slows down; at 0500 stops there, lays 6 rows of 9 cells of floor in the floor
   map and queues sound 5B00. */
void cemetery_scroll_slow_down(void)
{
	uint8_t tile_code = 0;
	uint16_t command = 0, tile = 0;
	uint16_t row_start = 0;
	uint8_t cells_left = 0, rows_left = 0;
	struct floor_map_cell *floor_place = NULL;

	ram.cemetery_scroll_speed--;
	cemetery_scroll_up();
	if ((int16_t)ram.cemetery_scroll < 0x500)
		return;
	ram.cemetery_scroll_speed = 0u;
	ram.layer_a_scroll_y = 0x500u;
	ram.cemetery_scroll = 0x500u;
	tile = 0x4460u;
	ram.cemetery_floor_rows_left = 6u;
	do
	{
		ram.cemetery_floor_cells_left = 9u;
		tile_code = 0x10u;
		row_start = tile;
		do
		{
			floor_place = FLOOR_MAP_CELL(tile);
			tile = ADDRESS(floor_place) + 1u;
			floor_place->value = tile_code;
			cells_left = ram.cemetery_floor_cells_left;
			ram.cemetery_floor_cells_left = cells_left - 1u;
		} while (cells_left != 1u);
		tile = row_start + 0x40u;
		rows_left = ram.cemetery_floor_rows_left;
		ram.cemetery_floor_rows_left = rows_left - 1u;
	} while (rows_left != 1u);
	command = 0x5B00u;
	vector_queue_sound(command);
	ram.stage_scroll_step++;
}

/* The cemetery's step 4: once 2 enemies or fewer are left, puts in stage 3's boss (list 0 type 3E) and
   its door (list 1 type ED). */
struct object *cemetery_put_in_boss(struct object *object)
{
	uint32_t slot_found = 0;
	uint8_t list_number = 0;
	struct object *new_object = OBJECT(0u);

	if (ram.enemies_present > 2u)
		return object;
	list_number = 0u;
	vector_find_free_slot(list_number, &new_object, &slot_found);
	new_object->type = 0x3E;
	list_number = 1u;
	vector_find_free_slot(list_number, &object, &slot_found);
	object->type = -0x13;
	ram.stage_scroll_step++;
	return object;
}

/* The cemetery's step 5: the camera follows the stage's record, with both layers' x offset at 0130 and
   layer A's second y offset at FF00. */
uint16_t cemetery_follow_camera(void)
{
	uint16_t entry_data = 0;

	entry_data = camera_update();
	ram.layer_a_offset_x = 0x130u;
	ram.layer_b_offset_x = 0x130u;
	ram.layer_a_offset_y2 = 0xFF00u;
	return entry_data;
}

/* Moves the cemetery's scroll up by its speed into layer A's y scroll, with layer A's y offset by
   stage_3_part_2_layer_offsets; the players can not push the camera meanwhile. */
void cemetery_scroll_up(void)
{
	uint16_t step_word = 0;
	uint16_t offset_record = 0;
	uint32_t moved_cemetery_y = 0;

	offset_record = stage_3_part_2_layer_offsets_ADDRESS + (int8_t)(((uint32_t)ram.cemetery_layer_offset_step << 1) << 1);
	step_word = offset_record + 2u;
	if ((int16_t)LAYER_OFFSET_STEP(offset_record)->until <= (int16_t)ram.layer_a_scroll_y)
	{
		ram.cemetery_layer_offset_step++;
		step_word += 2u;
	}
	ram.layer_a_offset_y = LAYER_STEP_WORD(step_word);
	moved_cemetery_y = (((uint32_t)ram.cemetery_scroll << 8) | ram.cemetery_scroll_fraction) + ram.cemetery_scroll_speed;
	ram.layer_a_scroll_y = moved_cemetery_y >> 8;
	ram.layer_a_scroll_y_fraction = moved_cemetery_y;
	ram.cemetery_scroll = moved_cemetery_y >> 8;
	ram.cemetery_scroll_fraction = moved_cemetery_y;
	ram.players_push_x = 0;
	ram.players_push_y = 0;
}

/* Stage 5 (step 9): the camera follows the stage's record and, by stage_scroll_step, the stage moves on
   to its next part at each of 8 places. */
uint16_t stage_5_scroll(void)
{
	uint8_t step_offset = 0;
	uint16_t part = 0;

	camera_update();
	step_offset = (uint32_t)ram.stage_scroll_step << 1;
	part = stage_5_scroll_parts_ADDRESS + (int8_t)((uint32_t)step_offset << 1);
	switch ((int8_t)step_offset)
	{
	case 0:
	case 2:
	case 4:
	case 6:
	case 8:
	case 10:
	case 12:
	case 14:
		return stage_5_next_part(part);
	case 16:
		stage_5_scroll_end();
		return part;
	}
	unreachable();
}

/* When the camera's x reaches the part's place (0370, 03C5, 041A, 0470, 04B0, 0500, 0550, 05A0), moves
   to the stage's next part and queues its sound command (7F01-7F07, then 7F00). */
uint16_t stage_5_next_part(uint16_t part)
{
	uint16_t start_camera_x = 0;
	uint16_t part_x_at = 0;

	part_x_at = part;
	part = part_x_at + 2u;
	if (SCROLL_PART(part_x_at)->start_camera_x <= (int16_t)ram.camera_x)
	{
		ram.stage_scroll_step++;
		ram.stage_part++;
		start_camera_x = SCROLL_PART(part)->start_camera_x;
		vector_queue_sound(start_camera_x);
	}
	return part;
}

/* Stage 5 past its last part: nothing more. */
void stage_5_scroll_end(void)
{
}

/* Stage 7, step 0: when the camera's x reaches 0610, moves to the stage's next part and its music. */
void stage_7_next_part(void)
{
	if ((int16_t)ram.camera_x >= 0x610)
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
	uint32_t moved_layer_a_x = 0, moved_layer_a_y = 0;

	moved_layer_a_x = (((uint32_t)ram.layer_a_scroll_x << 8) | ram.layer_a_scroll_x_fraction) + ram.camera_x_speed;
	ram.layer_a_scroll_x = moved_layer_a_x >> 8;
	ram.layer_a_scroll_x_fraction = moved_layer_a_x;
	moved_layer_a_y = (((uint32_t)ram.layer_a_scroll_y << 8) | ram.layer_a_scroll_y_fraction) + ram.camera_y_speed;
	ram.layer_a_scroll_y = moved_layer_a_y >> 8;
	ram.layer_a_scroll_y_fraction = moved_layer_a_y;
}

/* Runs the screen shake while one is on (screen_shake_on). */
uint16_t screen_shake(uint16_t controls_port)
{
	switch ((int8_t)(uint8_t)((uint32_t)ram.screen_shake_on << 1))
	{
	case 0:
		screen_shake_none();
		return controls_port;
	case 2:
		return screen_shake_by_kind(controls_port);
	}
	unreachable();
}

/* No screen shake. */
void screen_shake_none(void)
{
}

/* Runs the screen shake of its kind (screen_shake_kind). */
uint16_t screen_shake_by_kind(uint16_t controls_port)
{
	switch ((int8_t)(uint8_t)((uint32_t)ram.screen_shake_kind << 1))
	{
	case 0:
	case 2:
	case 4:
		break;
	}
	return screen_shake_advance(controls_port);
}

/* Every other frame moves both layers by the shake's next step (screen_shake_steps) and the sprites the
   other way, until the kind's length (screen_shake_lengths), then ends the shake. */
uint16_t screen_shake_advance(uint16_t controls_port)
{
	uint8_t sprite_scroll_x_high = 0, sprite_scroll_x_low = 0;
	uint16_t shake = 0;
	uint16_t pixels = 0, back_pixels = 0, new_sprite_scroll_x = 0;
	uint32_t moved_layer_a_x = 0, moved_layer_b_x = 0;

	if (ram.screen_shake_frame != 1u)
	{
		ram.screen_shake_frame++;
		return controls_port;
	}
	ram.screen_shake_frame = 0u;
	shake = screen_shake_steps_ADDRESS + (uint8_t)((ram.screen_shake_step & 7u) << 1);
	pixels = (((uint32_t)(uint8_t)SHAKE_STEP(shake)->pixels << 8u) | SHAKE_STEP(shake)->fraction);
	moved_layer_a_x = (((uint32_t)ram.layer_a_scroll_x << 8) | ram.layer_a_scroll_x_fraction) + (int16_t)pixels;
	ram.layer_a_scroll_x = moved_layer_a_x >> 8;
	ram.layer_a_scroll_x_fraction = moved_layer_a_x;
	moved_layer_b_x = (((uint32_t)ram.layer_b_scroll_x << 8) | ram.layer_b_scroll_x_fraction) + (int16_t)pixels;
	ram.layer_b_scroll_x = moved_layer_b_x >> 8;
	ram.layer_b_scroll_x_fraction = moved_layer_b_x;
	back_pixels = (int8_t)(0u - SHAKE_STEP(shake)->pixels);
	new_sprite_scroll_x = back_pixels + ram.sprite_scroll_x;
	sprite_scroll_x_high = (uint8_t)(new_sprite_scroll_x >> 8);
	sprite_scroll_x_low = (uint8_t)new_sprite_scroll_x;
	ram.sprite_scroll_x = ((uint32_t)sprite_scroll_x_high << 8) | sprite_scroll_x_low;
	io_write16(sprite_chip_scroll_x, ((uint32_t)sprite_scroll_x_high << 8) | sprite_scroll_x_low);
	ram.screen_shake_step++;
	controls_port = screen_shake_lengths_ADDRESS;
	if (ram.screen_shake_step != screen_shake_lengths[(int8_t)ram.screen_shake_kind])
	{
		ram.screen_shake_frame++;
		return controls_port;
	}
	ram.screen_shake_step = 0u;
	ram.screen_shake_on = 0u;
	ram.screen_shake_kind = 0u;
	return controls_port;
}

/* Moves the camera: takes the players' push into the move (unless held), applies the stage record
   entry's x and y limits, moves the camera and the layers, takes the entry's flags (direct page A9, AA,
   9C, 9D, 92), moves to the next entry when a check says so, and caps the x move at 0300. */
uint16_t camera_update(void)
{
	uint16_t entry = 0, entry_data = 0;
	uint16_t old_x_speed = 0, pushed_x_speed = 0, old_y_speed = 0, pushed_y_speed = 0, layer_a_edges_at = 0, layer_b_edges_at = 0, columns_at = 0, rows_at = 0, fast_x_speed = 0;
	uint32_t moved_camera_x = 0, moved_camera_y = 0;

	if (ram.camera_x_held != 0u)
		ram.players_push_x = 0;
	if (ram.camera_y_held != 0u)
		ram.players_push_y = 0;
	if ((uint16_t)ram.players_push_x != 0u && ram.players_push_x >= 0)
		ram.camera_wait_frames = 0u;
	ram.camera_entry_advance = 0u;
	entry = ram.stage_record_entry;
	entry_data = CAMERA_ENTRY(entry)->data;
	old_x_speed = ram.camera_x_speed;
	pushed_x_speed = old_x_speed + ram.players_push_x;
	ram.camera_x_speed = pushed_x_speed;
	old_y_speed = ram.camera_y_speed;
	pushed_y_speed = old_y_speed - ram.players_push_y;
	ram.camera_y_speed = pushed_y_speed;
	entry_data = camera_check_x(entry, entry_data);
	entry_data = camera_check_y(entry_data);
	moved_camera_x = (((uint32_t)ram.camera_x << 8) | ram.camera_x_fraction) + ram.camera_x_speed;
	ram.camera_x = moved_camera_x >> 8;
	ram.camera_x_fraction = moved_camera_x;
	moved_camera_y = (((uint32_t)ram.camera_y << 8) | ram.camera_y_fraction) + ram.camera_y_speed;
	ram.camera_y = moved_camera_y >> 8;
	ram.camera_y_fraction = moved_camera_y;
	entry_data = camera_scroll_layers(entry_data);
	layer_a_edges_at = entry_data;
	ram.layer_a_edges_on = CAMERA_SCROLL(layer_a_edges_at)->main_layer;
	layer_b_edges_at = layer_a_edges_at + 1u;
	ram.layer_b_edges_on = CAMERA_SCROLL(layer_b_edges_at)->main_layer;
	columns_at = layer_b_edges_at + 1u;
	ram.layer_columns_on = CAMERA_SCROLL(columns_at)->main_layer;
	rows_at = columns_at + 1u;
	entry_data = rows_at + 1u;
	ram.layer_rows_on = CAMERA_SCROLL(rows_at)->main_layer;
	ram.stage_scrolls_on = CAMERA_SCROLL(entry_data - 0x1u)->ratio;
	if (ram.camera_entry_advance != 0u)
		ram.stage_record_entry += 4u;
	if (ram.draw_all_layer_edges == 0u && ram.layer_columns_on != 0u)
	{
		fast_x_speed = ram.camera_x_speed;
		if ((int16_t)fast_x_speed >= 0x300)
			ram.camera_x_speed = 0x300;
	}
	ram.players_push_x = 0;
	ram.players_push_y = 0;
	return entry_data;
}

/* Runs the entry's x check for the way the camera moves (its first record for right, its second for
   left). */
uint16_t camera_check_x(uint16_t entry, uint16_t entry_data)
{
	if (ram.camera_x_speed < 0)
	{
		entry_data += 3u;
		switch ((int8_t)(uint8_t)((uint32_t)CAMERA_CHECK(entry_data)->kind << 1))
		{
		case 0:
			camera_stop_at_x_left(entry_data);
			break;
		case 2:
			camera_drop_push_x();
			break;
		case 4:
			camera_x_free_left();
			break;
		case 6:
			camera_x_follows_y_down(entry_data);
			break;
		case 8:
			camera_x_follows_y_up(entry_data);
			break;
		}
		entry_data += 3u;
		return entry_data;
	}
	switch ((int8_t)(uint8_t)((uint32_t)CAMERA_CHECK(entry_data)->kind << 1))
	{
	case 0:
		camera_stop_at_x(entry_data);
		break;
	case 2:
		camera_drop_push_x();
		break;
	case 4:
		entry_data = camera_next_entry_at_x(entry, entry_data);
		break;
	case 6:
		camera_x_follows_y_down(entry_data);
		break;
	case 8:
		camera_x_follows_y_up(entry_data);
		break;
	}
	entry_data += 6u;
	return entry_data;
}

/* Moving right: the move is cut so that the camera stops at the check's x. */
void camera_stop_at_x(uint16_t check)
{
	if ((int16_t)CAMERA_CHECK(check)->place <= (int16_t)((ram.camera_x_speed + (((uint32_t)ram.camera_x << 8) | ram.camera_x_fraction)) >> 8))
		ram.camera_x_speed = ((uint32_t)CAMERA_CHECK(check)->place_low << 8) - (((uint32_t)(ram.camera_x & 0xFFu) << 8u) | ram.camera_x_fraction);
}

/* Moving right: counts the frames the camera waits (unless held) and moves to the record's next entry
   once the camera passes the entry's x. */
uint16_t camera_next_entry_at_x(uint16_t entry, uint16_t check)
{
	uint32_t moved_camera_x = 0;

	if (ram.camera_x_held == 0u)
		ram.camera_wait_frames++;
	moved_camera_x = ram.camera_x_speed + (((uint32_t)ram.camera_x << 8) | ram.camera_x_fraction);
	if (CAMERA_ENTRY(entry)->x <= (uint16_t)(((uint32_t)((uint16_t)(moved_camera_x >> 8) >> 8) << 8) | (uint8_t)(moved_camera_x >> 8)))
		check = camera_next_entry(entry);
	return check;
}

/* The x move follows the y move going down, scaled by the check's ratio (the players' x push dropped). */
void camera_x_follows_y_down(uint16_t check)
{
	uint8_t ratio = 0;
	uint16_t x_move = 0;

	camera_drop_push_x();
	if (ram.camera_y_speed < 0)
	{
		camera_drop_push_y();
		return;
	}
	ram.camera_scaled_move = ram.camera_y_speed;
	ratio = CAMERA_CHECK(check)->ratio;
	x_move = camera_scale_move(ratio);
	ram.camera_x_speed = x_move;
}

/* The x move follows the y move going up, scaled by the check's ratio (the players' x push dropped). */
void camera_x_follows_y_up(uint16_t check)
{
	uint8_t ratio = 0;
	uint16_t x_move = 0;

	camera_drop_push_x();
	if (ram.camera_y_speed >= 0)
	{
		camera_drop_push_y();
		return;
	}
	ram.camera_scaled_move = 0u - ram.camera_y_speed;
	ratio = CAMERA_CHECK(check)->ratio;
	x_move = camera_scale_move(ratio);
	ram.camera_x_speed = x_move;
}

/* Moving left: no check. */
void camera_x_free_left(void)
{
}

/* Moving left: the move is cut so that the camera stops at the check's x. */
void camera_stop_at_x_left(uint16_t check)
{
	if ((int16_t)((ram.camera_x_speed + (((uint32_t)ram.camera_x << 8) | ram.camera_x_fraction)) >> 8) <= (int16_t)CAMERA_CHECK(check)->place)
		ram.camera_x_speed = ((uint32_t)CAMERA_CHECK(check)->place_low << 8) - (((uint32_t)(ram.camera_x & 0xFFu) << 8u) | ram.camera_x_fraction);
}

/* Takes the players' x push back out of the x move: the camera does not move in x. */
void camera_drop_push_x(void)
{
	ram.camera_x_speed -= ram.players_push_x;
}

/* Runs the entry's y check for the way the camera moves (its first record for down, its second for up). */
uint16_t camera_check_y(uint16_t entry_data)
{
	if (ram.camera_y_speed < 0)
	{
		entry_data += 3u;
		switch ((int8_t)(uint8_t)((uint32_t)CAMERA_CHECK(entry_data)->kind << 1))
		{
		case 0:
			camera_y_free_up();
			break;
		case 2:
			camera_stop_at_y_up(entry_data);
			break;
		case 4:
			camera_drop_push_y();
			break;
		case 6:
			camera_y_free();
			break;
		}
		entry_data += 3u;
		return entry_data;
	}
	switch ((int8_t)(uint8_t)((uint32_t)CAMERA_CHECK(entry_data)->kind << 1))
	{
	case 0:
		camera_y_free_down();
		break;
	case 2:
		camera_stop_at_y(entry_data);
		break;
	case 4:
		camera_drop_push_y();
		break;
	case 6:
		camera_y_free();
		break;
	}
	entry_data += 6u;
	return entry_data;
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
void camera_stop_at_y(uint16_t check)
{
	if ((int16_t)CAMERA_CHECK(check)->place <= (int16_t)((ram.camera_y_speed + (((uint32_t)ram.camera_y << 8) | ram.camera_y_fraction)) >> 8))
		ram.camera_y_speed = ((uint32_t)CAMERA_CHECK(check)->place_low << 8) - (((uint32_t)(ram.camera_y & 0xFFu) << 8u) | ram.camera_y_fraction);
}

/* No y check. */
void camera_y_free(void)
{
}

/* Moving up: the move is cut so that the camera stops at the check's y. */
void camera_stop_at_y_up(uint16_t check)
{
	if ((int16_t)((ram.camera_y_speed + (((uint32_t)ram.camera_y << 8) | ram.camera_y_fraction)) >> 8) <= (int16_t)CAMERA_CHECK(check)->place)
		ram.camera_y_speed = ((uint32_t)CAMERA_CHECK(check)->place_low << 8) - (((uint32_t)(ram.camera_y & 0xFFu) << 8u) | ram.camera_y_fraction);
}

/* Takes the players' y push back out of the y move: the camera does not move in y. */
void camera_drop_push_y(void)
{
	ram.camera_y_speed += ram.players_push_y;
}

/* Moves the camera's main layer by the camera's move and the other layer by the entry's x and y ratios,
   and sets the layers' offsets to the side the new tiles come in from. */
uint16_t camera_scroll_layers(uint16_t entry_data)
{
	uint8_t main_layer = 0, move_high = 0, ratio = 0, y_move_high = 0;
	uint16_t layer_x_move = 0, layer_y_move = 0, scroll = 0;
	uint8_t saved_ratio = 0;
	uint16_t main_layer_at = 0, main_layer_move_x = 0, main_layer_move_y = 0, x_move_to_scale = 0, ratio_at = 0, y_move_to_scale = 0;

	main_layer_at = entry_data;
	entry_data = main_layer_at + 1u;
	main_layer = CAMERA_SCROLL(main_layer_at)->main_layer;
	ram.camera_main_layer = main_layer;
	scroll = LAYER_SCROLL(layer_scrolls_ADDRESS + (int8_t)((uint32_t)main_layer << 1) - 0x4u)->x;
	main_layer_move_x = ram.camera_x_speed;
	ram.layer_move_x = main_layer_move_x;
	main_layer_move_y = ram.camera_y_speed;
	ram.layer_move_y = main_layer_move_y;
	layer_scroll_move(scroll);
	scroll = LAYER_SCROLL(layer_scrolls_ADDRESS + (uint8_t)(((ram.camera_main_layer + 1u) & 1u) << 1) - 0x4u)->x;
	x_move_to_scale = ram.camera_x_speed;
	ram.camera_scaled_move = x_move_to_scale;
	ratio_at = entry_data;
	entry_data = ratio_at + 1u;
	ratio = CAMERA_SCROLL(ratio_at)->main_layer;
	saved_ratio = ratio;
	layer_x_move = camera_scale_move(ratio);
	move_high = (uint8_t)(layer_x_move >> 8);
	ram.layer_move_x = ((uint32_t)move_high << 8) | (layer_x_move & 0xFFu);
	y_move_to_scale = ram.camera_y_speed;
	ram.camera_scaled_move = y_move_to_scale;
	ratio = saved_ratio;
	layer_y_move = camera_scale_move(ratio);
	y_move_high = (uint8_t)(layer_y_move >> 8);
	ram.layer_move_y = ((uint32_t)y_move_high << 8) | (layer_y_move & 0xFFu);
	layer_scroll_move(scroll);
	ram.layer_a_offset_x = 0u;
	ram.layer_b_offset_x = 0u;
	if (ram.camera_x_speed >= 0)
	{
		ram.layer_a_offset_x = 0x160u;
		ram.layer_b_offset_x = 0x160u;
	}
	ram.layer_a_offset_y = 0u;
	ram.layer_b_offset_y = 0u;
	if (ram.camera_y_speed >= 0)
	{
		ram.layer_a_offset_y = 0xE0u;
		ram.layer_b_offset_y = 0xE0u;
	}
	return entry_data;
}

/* Adds F2 to the layer's x scroll and F4 to its y scroll, through the addresses of its layer_scroll
   record. */
void layer_scroll_move(uint16_t scroll)
{
	uint32_t carry = 0;
	struct scroll_axis *scroll_variable = NULL;
	uint16_t move_x = 0, scroll_x_low = 0, added_move_x = 0, new_scroll_x_low = 0, move_y = 0, scroll_y_low = 0, added_move_y = 0, new_scroll_y_low = 0;

	scroll_variable = SCROLL_AXIS(LAYER_SCROLL(scroll)->x);
	move_x = ram.layer_move_x;
	scroll_x_low = (((uint32_t)(scroll_variable->position & 0xFFu) << 8u) | scroll_variable->fraction);
	added_move_x = move_x;
	new_scroll_x_low = added_move_x + scroll_x_low;
	carry = (uint16_t)(added_move_x + scroll_x_low) < added_move_x;
	scroll_variable->position = (scroll_variable->position & 0xFF00u) | ((new_scroll_x_low >> 8u) & 0xFFu);
	scroll_variable->fraction = (uint8_t)new_scroll_x_low;
	scroll_variable->position = (scroll_variable->position & 0xFFu) | ((((uint16_t)ram.layer_move_x_high >> 8) + (uint8_t)(scroll_variable->position >> 8u) + carry & 0xFFu) << 8u);
	scroll_variable = SCROLL_AXIS(LAYER_SCROLL(scroll)->y);
	move_y = ram.layer_move_y;
	scroll_y_low = (((uint32_t)(scroll_variable->position & 0xFFu) << 8u) | scroll_variable->fraction);
	added_move_y = move_y;
	new_scroll_y_low = added_move_y + scroll_y_low;
	carry = (uint16_t)(added_move_y + scroll_y_low) < added_move_y;
	scroll_variable->position = (scroll_variable->position & 0xFF00u) | ((new_scroll_y_low >> 8u) & 0xFFu);
	scroll_variable->fraction = (uint8_t)new_scroll_y_low;
	scroll_variable->position = (scroll_variable->position & 0xFFu) | ((((uint16_t)ram.layer_move_y_high >> 8) + (uint8_t)(scroll_variable->position >> 8u) + carry & 0xFFu) << 8u);
}

/* Moves to the stage record's next entry and runs its start (by its first byte). */
uint16_t camera_next_entry(uint16_t entry)
{
	uint16_t entry_data = 0;

	entry += 4u;
	ram.stage_record_entry = entry;
	entry_data = CAMERA_ENTRY(entry)->data;
	switch ((int8_t)(uint8_t)((uint32_t)CAMERA_CHECK(entry_data)->kind << 1))
	{
	case 0:
	case 4:
		camera_entry_start_none();
		return entry_data;
	case 2:
		camera_move_to_last_entry_x(entry);
		return entry_data;
	case 6:
		camera_entry_start_going_up(entry);
		return entry_data;
	case 8:
		camera_entry_start_going_down(entry);
		return entry_data;
	}
	unreachable();
}

/* An entry with nothing to do at its start. */
void camera_entry_start_none(void)
{
}

/* An entry's start: going up, the y move dropped; keeps the camera's y in direct page 9F and sets the x
   move onto the last entry's x. */
void camera_entry_start_going_up(uint16_t entry)
{
	if (ram.camera_y_speed < 0)
		camera_drop_push_y();
	ram.entry_start_camera_y = (((uint32_t)(ram.camera_y & 0xFFu) << 8u) | ram.camera_y_fraction);
	camera_move_to_last_entry_x(entry);
}

/* An entry's start: going down, the y move dropped; keeps the camera's y in direct page 9F and sets the
   x move onto the last entry's x. */
void camera_entry_start_going_down(uint16_t entry)
{
	if (ram.camera_y_speed >= 0)
		camera_drop_push_y();
	ram.entry_start_camera_y = (((uint32_t)(ram.camera_y & 0xFFu) << 8u) | ram.camera_y_fraction);
	camera_move_to_last_entry_x(entry);
}

/* Sets the x move so that the camera goes just past the last entry's x. */
void camera_move_to_last_entry_x(uint16_t entry)
{
	uint16_t to_last_x = 0;

	to_last_x = ((uint32_t)(uint8_t)CAMERA_ENTRY(entry - 0x4u)->x << 8) - (((uint32_t)(ram.camera_x & 0xFFu) << 8u) | ram.camera_x_fraction);
	ram.camera_x_speed = ((uint32_t)(uint8_t)((to_last_x >> 8) + 1u) << 8) | (uint8_t)to_last_x;
}

/* Scales the move in F0 by the ratio A: -3 a quarter, -2 a half, -1 and 1 as it is, 0 none, 2 double, 3
   four times. */
uint16_t camera_scale_move(uint8_t ratio)
{
	switch ((int8_t)(uint8_t)((uint32_t)ratio << 1))
	{
	case 0:
		return camera_scale_none();
	case -2:
	case 2:
		return camera_scale_same();
	case 4:
		return camera_scale_double();
	case 6:
		return camera_scale_quadruple();
	case -6:
		return camera_scale_quarter();
	case -4:
		return camera_scale_half();
	}
	unreachable();
}

/* The move in F0 divided by 4. */
uint16_t camera_scale_quarter(void)
{
	uint32_t shifted_bit = 0;
	uint8_t move_high = 0, move_low = 0;
	uint16_t scaled_move = 0;
	uint16_t unscaled_move = 0;

	unscaled_move = ram.camera_scaled_move;
	move_high = (uint8_t)(unscaled_move >> 8);
	shifted_bit = move_high & 1u;
	move_high = (int8_t)move_high >> 1;
	move_low = ((uint8_t)unscaled_move >> 1) | (shifted_bit << 7);
	shifted_bit = move_high & 1u;
	scaled_move = ((uint32_t)(uint8_t)((int8_t)move_high >> 1) << 8) | (uint8_t)((move_low >> 1) | (shifted_bit << 7));
	return scaled_move;
}

/* The move in F0 divided by 2. */
uint16_t camera_scale_half(void)
{
	uint32_t shifted_bit = 0;
	uint8_t move_high = 0;
	uint16_t scaled_move = 0;
	uint16_t unscaled_move = 0;

	unscaled_move = ram.camera_scaled_move;
	move_high = (uint8_t)(unscaled_move >> 8);
	shifted_bit = move_high & 1u;
	scaled_move = ((uint32_t)(uint8_t)((int8_t)move_high >> 1) << 8) | (uint8_t)(((uint8_t)unscaled_move >> 1) | (shifted_bit << 7));
	return scaled_move;
}

/* The move in F0 as it is. */
uint16_t camera_scale_same(void)
{
	uint16_t scaled_move = 0;

	scaled_move = ram.camera_scaled_move;
	return scaled_move;
}

/* No move. */
uint16_t camera_scale_none(void)
{
	uint16_t scaled_move = 0;

	scaled_move = 0u;
	return scaled_move;
}

/* The move in F0 times 2. */
uint16_t camera_scale_double(void)
{
	uint32_t shifted_bit = 0;
	uint8_t move_low = 0;
	uint16_t scaled_move = 0;
	uint16_t unscaled_move = 0;

	unscaled_move = ram.camera_scaled_move;
	move_low = (uint8_t)unscaled_move;
	shifted_bit = (int8_t)move_low < 0;
	scaled_move = ((uint32_t)(uint8_t)(((uint32_t)(unscaled_move >> 8) << 1) | shifted_bit) << 8) | (uint8_t)((uint32_t)move_low << 1);
	return scaled_move;
}

/* The move in F0 times 4. */
uint16_t camera_scale_quadruple(void)
{
	uint32_t shifted_bit = 0;
	uint8_t move_high = 0, move_low = 0;
	uint16_t scaled_move = 0;
	uint16_t unscaled_move = 0;

	unscaled_move = ram.camera_scaled_move;
	move_low = (uint8_t)unscaled_move;
	shifted_bit = (int8_t)move_low < 0;
	move_low = (uint32_t)move_low << 1;
	move_high = (uint8_t)(((uint32_t)(unscaled_move >> 8) << 1) | shifted_bit);
	shifted_bit = (int8_t)move_low < 0;
	scaled_move = ((uint32_t)(uint8_t)(((uint32_t)move_high << 1) | shifted_bit) << 8) | (uint8_t)((uint32_t)move_low << 1);
	return scaled_move;
}

/* Stage 6, Dreamland (step 11): layer A scrolls down a line a frame without end, layer B and the sprites
   bob a pixel every 8 frames, turning every 32 frames, and the camera follows the stage's record. */
uint16_t dreamland_scroll(void)
{
	uint8_t scroll_step = 0;
	uint16_t entry_data = 0;
	uint16_t layer_b_y_again = 0, layer_b_y_minus = 0, layer_b_y = 0, layer_b_y_plus = 0, sprite_y_again = 0, sprite_y_minus = 0, sprite_y = 0, sprite_y_plus = 0, sprite_x_now = 0, sprite_y_now = 0;
	uint32_t moved_layer_a_y = 0, layer_a_scroll_y_halfword = 0;

	moved_layer_a_y = (((uint32_t)ram.layer_a_scroll_y << 8) | ram.layer_a_scroll_y_fraction) + 0x100u;
	layer_a_scroll_y_halfword = ((uint32_t)((uint16_t)moved_layer_a_y >> 8) << 8) | (uint8_t)moved_layer_a_y;
	ram.layer_a_scroll_y = (ram.layer_a_scroll_y & 0xFF00u) | ((layer_a_scroll_y_halfword >> 8u) & 0xFFu);
	ram.layer_a_scroll_y_fraction = (uint8_t)layer_a_scroll_y_halfword;
	ram.layer_a_scroll_y = (ram.layer_a_scroll_y & 0xFFu) | (((moved_layer_a_y >> 16) & 1u & 0xFFu) << 8u);
	scroll_step = ram.stage_scroll_step;
	if ((scroll_step & 0x20u) != 0u)
	{
		if ((scroll_step & 7u) == 0u)
		{
			layer_b_y_again = ram.layer_b_scroll_y;
			layer_b_y_minus = layer_b_y_again - 1u;
			ram.layer_b_scroll_y = layer_b_y_minus;
		}
	}
	else if ((scroll_step & 7u) == 0u)
	{
		layer_b_y = ram.layer_b_scroll_y;
		layer_b_y_plus = layer_b_y + 1u;
		ram.layer_b_scroll_y = layer_b_y_plus;
	}
	scroll_step = ram.stage_scroll_step;
	if (ram.flip_screen != 0u)
		scroll_step = ~scroll_step;
	if ((scroll_step & 0x20u) != 0u)
	{
		if ((ram.stage_scroll_step & 7u) == 0u)
		{
			sprite_y_again = ram.sprite_scroll_y;
			sprite_y_minus = sprite_y_again - 1u;
			ram.sprite_scroll_y = sprite_y_minus;
		}
	}
	else if ((ram.stage_scroll_step & 7u) == 0u)
	{
		sprite_y = ram.sprite_scroll_y;
		sprite_y_plus = sprite_y + 1u;
		ram.sprite_scroll_y = sprite_y_plus;
	}
	ram.stage_scroll_step++;
	sprite_x_now = ram.sprite_scroll_x;
	io_write16(sprite_chip_scroll_x, sprite_x_now);
	sprite_y_now = ram.sprite_scroll_y;
	io_write16(sprite_chip_scroll_y, sprite_y_now);
	entry_data = camera_update();
	return entry_data;
}

/* Stage 7 (step 13): the camera follows the stage's record and, by stage_scroll_step, the stage moves on
   to its next part at 0610. */
uint16_t stage_7_scroll(void)
{
	uint16_t entry_data = 0;

	entry_data = camera_update();
	switch ((int8_t)(uint8_t)((uint32_t)ram.stage_scroll_step << 1))
	{
	case 0:
		stage_7_next_part();
		return entry_data;
	case 2:
		stage_7_scroll_end();
		return entry_data;
	}
	unreachable();
}
