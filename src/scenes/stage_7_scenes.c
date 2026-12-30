/**
 *    Name:        scenes/stage_7_scenes.c
 *    Description: stage 7's two scripted scenes
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Stage 7's scene: puts four Krusty Toys helicopter objects at their places in the stage. */
void stage_7_scene_set_up(void)
{
	uint8_t record_number = 0, placements_left = 0;
	uint16_t record_and_count = 0;
	struct object *object = NULL;

	clear_child_objects();
	ram.scene_x_offset = 0x8CFu - ram.camera_x;
	record_and_count = 0x1404u;
	do
	{
		record_number = record_and_count >> 8;
		object = scene_put_placement(NULL, record_number);
		object->x += ram.scene_x_offset;
		object->z += ram.camera_y;
		object->y = 0xD8;
		record_and_count += 0x100u;
		placements_left = record_and_count;
		record_and_count = (record_and_count & ~0xFFu) | (uint8_t)(placements_left - 1u);
	} while (placements_left != 1u);
	ram.scene_state++;
}

/* Stage 7's scene: waits for the scroll to reach them, then plays a sound. */
void stage_7_scene_wait_scroll(void)
{
	if ((int16_t)ram.camera_x < 0x9B0)
		return;
	vector_queue_sound(SOUND_LIFT);
	ram.scene_state++;
}

/* Unused: would wait for the camera to scroll to a further point before the scene goes on. */
void unused_stage_7_scene_wait_far(void)
{
	if ((int16_t)ram.camera_x >= 0xA4F)
		ram.scene_state++;
}

/* Stage 7's scene: waits for the stage's signal to go on. */
void stage_7_scene_wait_signal(void)
{
	if (ram.stage_cue != 0u)
	{
		ram.scene_wait = 0xFFFFu;
		ram.scene_state++;
	}
}

/* Stage 7's scene: the view and the objects rise faster and faster, a row of tiles blanked as it goes;
   when the time is up, the scene's variables are cleared and it is over. */
void stage_7_scene_lift(void)
{
	uint16_t tile = 0, row_offset = 0;
	struct object *object = NULL;
	int16_t new_lift_speed = 0;
	uint32_t moved_layer_b_y = 0;

	if (--ram.scene_wait == 0u)
	{
		fill_bytes(ADDRESS(&ram.scene_state), 0u, 0x20u);
		vector_clear_objects();
		ram.scene_running = 0u;
		return;
	}
	new_lift_speed = ram.scene_layer_b_speed + 2u;
	ram.scene_layer_b_speed = new_lift_speed;
	moved_layer_b_y = ((ram.layer_b_scroll_y << 8) | ram.layer_b_scroll_y_fraction) + new_lift_speed;
	ram.layer_b_scroll_y = moved_layer_b_y >> 8;
	ram.layer_b_scroll_y_fraction = moved_layer_b_y;
	object = OBJECT_NUMBER(8);
	for (ram.lift_items_left = 4u; ram.lift_items_left != 0u; ram.lift_items_left--)
	{
		object->z_speed = ram.scene_layer_b_speed;
		object = AFTER(object, 1);
	}
	if (OBJECT_NUMBER(10)->z >= 0x8F)
		OBJECT_NUMBER(10)->shadow_player = 1u;
	row_offset = (((ram.layer_b_scroll_y >> 3) + 0x1Cu) & 0x1Fu) * LAYER_COLUMNS;
	tile = LAYER_B_AT(0, 0) + row_offset;
	for (ram.lift_items_left = 0x40u; ram.lift_items_left != 0u; ram.lift_items_left--)
	{
		put_tile_colour(tile, 0u);
		put_tile(tile, 0x10u);
		tile++;
	}
}

/* Stage 7's scene, second track: waits for its signal from the stage. */
void stage_7_scene_wait_train(void)
{
	if (ram.stage_cue_timer != 0u)
		ram.scene_substate++;
}

/* Stage 7's scene, second track: puts a ring of six linked pairs of objects and plays the tune that
   follows stage 7. */
void stage_7_scene_put_chain(void)
{
	struct object *link = NULL, *link_before = NULL, *upper_link = NULL, *slot = NULL;
	struct object *first_link = NULL;

	ram.chain_spacing = 0x808u;
	slot = stage_7_scene_new_object();
	ram.chain_lead_link = ADDRESS(slot);
	ram.chain_end_link = ADDRESS(slot);
	ram.chain_last_link = ADDRESS(slot);
	for (ram.chain_links_left = 6u; ram.chain_links_left != 0u; ram.chain_links_left--)
	{
		link = stage_7_scene_put_link(slot, 0x28u);
		upper_link = link;
		link_before = OBJECT(ram.chain_last_link);
		link_before->stage_7_link.next_link = ADDRESS(link);
		ram.chain_last_link = ADDRESS(link);
		slot = stage_7_scene_new_object();
		link = stage_7_scene_put_link(slot, 0x29u);
		upper_link->stage_7_link.pair = ADDRESS(link);
		slot = stage_7_scene_new_object();
	}
	first_link = OBJECT(ram.chain_lead_link);
	upper_link->stage_7_link.next_link = ADDRESS(first_link);
	vector_queue_sound(SONG_AFTER_STAGE_7);
	ram.scene_substate++;
}

/* Stage 7's scene, second track: moves the chain along until it is in place, then stops it. */
void stage_7_scene_move_chain(void)
{
	struct object *end_link = NULL, *link = NULL, *pair = NULL;

	end_link = OBJECT(ram.chain_end_link);
	if ((uint16_t)(end_link->x - 0x40u + ram.camera_x) == 0x9E8u)
	{
		link = OBJECT(ram.chain_lead_link);
		for (ram.chain_links_left = 6u; ram.chain_links_left != 0u; ram.chain_links_left--)
		{
			link->x_speed = 0u;
			pair = OBJECT(link->stage_7_link.pair);
			pair->x_speed = 0u;
			link = OBJECT(link->stage_7_link.next_link);
		}
		ram.scene_substate++;
		return;
	}
	link = OBJECT(ram.chain_lead_link);
	if ((uint16_t)(link->x - 0x40u + ram.camera_x - ram.chain_spacing) != 0x60u)
	{
		link->x_speed = 0x200;
		pair = OBJECT(link->stage_7_link.pair);
		pair->x_speed = 0x200;
		return;
	}
	if (++ram.chain_links_moved == 6u)
	{
		link = OBJECT(ram.chain_lead_link);
		for (ram.chain_links_left = 6u; ram.chain_links_left != 0u; ram.chain_links_left--)
		{
			link->x_speed = 0u;
			pair = OBJECT(link->stage_7_link.pair);
			pair->x_speed = 0u;
			link = OBJECT(link->stage_7_link.next_link);
		}
		ram.scene_substate++;
		return;
	}
	link = OBJECT(link->stage_7_link.next_link);
	ram.chain_lead_link = ADDRESS(link);
	link->x_speed = 0x200;
	pair = OBJECT(link->stage_7_link.pair);
	pair->x_speed = 0x200;
}

/* Stage 7's scene, second track: clears its signal. */
void stage_7_scene_chain_done(void)
{
	ram.stage_cue_timer = 0u;
}

/* Stage 7's scene: puts the given record of scene_placements as a link of the chain at the chain's
   start. */
struct object *stage_7_scene_put_link(struct object *new_object, uint8_t record_number)
{
	struct object *link = NULL;

	link = scene_put_placement(new_object, record_number);
	link->type = -0xC;
	link->x = 0x808u - ram.camera_x + 0x40u;
	link->y = 0x90u + ram.camera_y;
	return link;
}

/* Stage 7's scene: takes a free object from the first list, or else the second. */
struct object *stage_7_scene_new_object(void)
{
	uint32_t slot_found = 0;
	struct object *free_slot = NULL;

	vector_find_free_slot(0u, &free_slot, &slot_found);
	if (slot_found == 0u)
		vector_find_free_slot(1u, &free_slot, &slot_found);
	return free_slot;
}

/* Stage 7's closing scene: stops the sound, loads its colours and clears the screen. */
void stage_7_end_set_up(void)
{
	vector_queue_job(0u);
	vector_queue_sound_always(0u);
	vector_queue_sound_always(0x7A00u);
	ram.palette_request_kind = PALETTE_REQUEST_SETS;
	vector_palette_request(0xC8Cu);
	vector_set_scroll_x(0xFFF0u);
	vector_set_scroll_y(0u);
	vector_clear_objects();
	vector_clear_sprites();
	ram.scene_state++;
}

/* Stage 7's closing scene: Channel 6's area 1 with its colours. */
void stage_7_end_show(void)
{
	if (ram.layer_clear_pending != 0u)
		return;
	blank_screen();
	ram.map_scene = MAP_STAGE_7;
	ram.map_area = 1u;
	vector_set_layer_modes();
	vector_draw_layer_strips(1u, 0x26u);
	show_screen();
	ram.palette_request_kind = PALETTE_REQUEST_BACKGROUND_COLOUR;
	vector_palette_request(0x7A53u);
	ram.scene_state++;
}

/* Stage 7's closing scene: puts the Krusty Toys helicopter moving off and the players who played aboard
   it. */
void stage_7_end_board(void)
{
	uint8_t record = 0;
	struct object *object = NULL;

	object = scene_put_placement(NULL, 0x18u);
	object->x_speed = 0x200;
	object->zoom_x = 0x40u;
	object->zoom_y = 0x40u;
	object->attributes = OBJECT_FACES_LEFT;
	ram.rider_bits = ram.players_present;
	record = 0x19u;
	for (ram.scene_riders_left = 4u; ram.scene_riders_left != 0u; ram.scene_riders_left--)
	{
		if ((ram.rider_bits & 1u) != 0u)
		{
			object = scene_put_placement(NULL, record);
			object->zoom_x = 0x40u;
			object->zoom_y = 0x40u;
			object->attributes = OBJECT_FACES_LEFT;
		}
		record++;
		ram.rider_bits >>= 1;
	}
	ram.scene_wait = 0xF0u;
	ram.scene_state++;
}

/* Stage 7's closing scene: the helicopter flies up into the distance with the players aboard, then
   crosses back far off, small. */
void stage_7_end_take_off(void)
{
	uint8_t record = 0;
	struct object *object = NULL, *object_2 = NULL;

	object = OBJECT_NUMBER(8);
	if ((int16_t)OBJECT_NUMBER(8)->x >= 0xE0)
	{
		object->z_speed += 4u;
		if ((ram.frame_count & 3u) == 0u)
		{
			object->zoom_x++;
			object->zoom_y++;
		}
	}
	stage_7_end_zoom_riders();
	if (--ram.scene_wait != 0u)
	{
		stage_7_end_move_riders();
		return;
	}
	object_2 = scene_put_placement(NULL, 0x1Du);
	object_2->x_speed = -0x80;
	object_2->x_speed = -0x80;
	object_2->z_speed = 0x80;
	object_2->flags |= OBJECT_ZOOMED;
	object_2->attributes = 0u;
	object_2->zoom_x = 0xC0u;
	object_2->zoom_y = 0xC0u;
	ram.rider_bits = ram.players_present;
	record = 0x1Eu;
	for (ram.scene_riders_left = 4u; ram.scene_riders_left != 0u; ram.scene_riders_left--)
	{
		if ((ram.rider_bits & 1u) != 0u)
		{
			object_2 = scene_put_placement(NULL, record);
			object_2->flags |= OBJECT_ZOOMED;
			object_2->attributes = 0u;
			object_2->zoom_x = 0xC0u;
			object_2->zoom_y = 0xC0u;
		}
		record++;
		ram.rider_bits >>= 1;
	}
	OBJECT_NUMBER(8)->attributes = OBJECT_PRIORITY_2;
	OBJECT_NUMBER(9)->attributes = OBJECT_PRIORITY_2;
	OBJECT_NUMBER(10)->attributes = OBJECT_PRIORITY_2;
	OBJECT_NUMBER(11)->attributes = OBJECT_PRIORITY_2;
	OBJECT_NUMBER(12)->attributes = OBJECT_PRIORITY_2;
	ram.scene_state++;
	stage_7_end_zoom_riders();
}

/* Stage 7's closing scene: the helicopter slows down until it is in place. */
void stage_7_end_slow_down(void)
{
	int16_t z_speed = 0, z_speed_2 = 0;

	z_speed_2 = OBJECT_NUMBER(8)->z_speed;
	z_speed = z_speed_2 - 1u;
	if (z_speed_2 == 0u)
		z_speed = 0;
	OBJECT_NUMBER(8)->z_speed = z_speed;
	if ((int16_t)OBJECT_NUMBER(8)->x > 0x130)
	{
		stage_7_end_zoom_riders();
		return;
	}
	ram.scene_wait = 0x100u;
	ram.scene_state++;
	stage_7_end_finish();
}

/* Stage 7's closing scene: after its time, it is over and the objects are cleared. */
void stage_7_end_finish(void)
{
	OBJECT_NUMBER(8)->z_speed--;
	if (--ram.scene_wait != 0u)
	{
		stage_7_end_zoom_riders();
		return;
	}
	vector_clear_objects();
	ram.scene_running = 0u;
}

/* Stage 7's closing scene: the helicopter and its riders are drawn zoomed, the riders moving with it. */
void stage_7_end_zoom_riders(void)
{
	struct object *object = NULL;

	object = OBJECT_NUMBER(8);
	for (ram.scene_objects_left = 5u; ram.scene_objects_left != 0u; ram.scene_objects_left--)
	{
		object->flags |= OBJECT_ZOOMED;
		object = AFTER(object, 1);
	}
	stage_7_end_move_riders();
}

/* Stage 7's closing scene: the riders take the helicopter's speeds and size. */
void stage_7_end_move_riders(void)
{
	struct object *object = NULL;

	object = OBJECT_NUMBER(9);
	for (ram.scene_objects_left = 4u; ram.scene_objects_left != 0u; ram.scene_objects_left--)
	{
		object->x_speed = OBJECT_NUMBER(8)->x_speed;
		object->z_speed = OBJECT_NUMBER(8)->z_speed;
		object->zoom_x = OBJECT_NUMBER(8)->zoom_x;
		object->zoom_y = object->zoom_x;
		object = AFTER(object, 1);
	}
}
