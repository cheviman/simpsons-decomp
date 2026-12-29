/**
 *    Name:        scenes/stage_7_scenes.c
 *    Description: stage 7's two scripted scenes
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Stage 7's scene: puts the four kind-A4 objects at their places in the stage. */
void stage_7_scene_set_up(void)
{
	uint8_t record_number = 0;
	uint16_t default_object = 0, record_and_count = 0;
	struct object *object = NULL;
	uint16_t saved_record_and_count = 0;
	uint8_t placements_left = 0;

	default_object = clear_child_objects();
	ram.scene_x_offset = 0x8CFu - ram.camera_x;
	record_and_count = 0x1404u;
	do
	{
		saved_record_and_count = record_and_count;
		record_number = (uint8_t)(record_and_count >> 8);
		object = scene_put_placement(default_object, record_number);
		object->x += ram.scene_x_offset;
		object->z += ram.camera_y;
		object->y = 0xD8u;
		record_and_count = (saved_record_and_count & 0xFFu) | ((uint32_t)(uint8_t)((saved_record_and_count >> 8) + 1u) << 8);
		placements_left = (uint8_t)record_and_count;
		record_and_count = (record_and_count & ~0xFFu) | (uint8_t)(placements_left - 1u);
	} while (placements_left != 1u);
	ram.scene_state++;
}

/* Stage 7's scene: waits for the scroll to reach them, then a sound (7A00). */
void stage_7_scene_wait_scroll(void)
{
	uint16_t command = 0;

	if ((int16_t)ram.camera_x < 0x9B0)
		return;
	command = 0x7A00u;
	vector_queue_sound(command);
	ram.scene_state++;
}

/* Unused: would wait for the scroll to reach 0A4F. */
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
	uint8_t tile_code = 0, tile_colour = 0;
	uint16_t clear_from = 0, clear_to = 0, count = 0, ignored16 = 0, ignored16_2 = 0, tile = 0;
	struct object *object = NULL;
	uint8_t items_left = 0, columns_left = 0;
	uint16_t lift_frames_left = 0, lift_speed = 0, new_lift_speed = 0, item_speed = 0, z = 0, row_offset = 0, tile_place = 0;
	uint32_t moved_layer_b_y = 0;

	lift_frames_left = ram.scene_wait;
	ram.scene_wait = lift_frames_left - 1u;
	if (lift_frames_left == 1u)
	{
		clear_from = ADDRESS(&ram.scene_state);
		clear_to = ADDRESS(&ram.scene_substate);
		ram.scene_state = 0u;
		count = 0x1Fu;
		while (count != 0u)
		{
			mem_write8(clear_to, mem_read8(clear_from));
			clear_from++;
			clear_to++;
			count--;
		}
		vector_clear_objects(&ignored16, &ignored16_2);
		ram.scene_running = 0u;
		return;
	}
	lift_speed = ram.scene_layer_b_speed;
	new_lift_speed = lift_speed + 2u;
	ram.scene_layer_b_speed = new_lift_speed;
	moved_layer_b_y = (((uint32_t)ram.layer_b_scroll_y << 8) | ram.layer_b_scroll_y_fraction) + (int16_t)new_lift_speed;
	ram.layer_b_scroll_y = moved_layer_b_y >> 8;
	ram.layer_b_scroll_y_fraction = moved_layer_b_y;
	object = OBJECT_NUMBER(8);
	ram.lift_items_left = 4u;
	do
	{
		item_speed = ram.scene_layer_b_speed;
		object->z_speed = item_speed;
		object = AFTER(object, 1);
		items_left = ram.lift_items_left;
		ram.lift_items_left = items_left - 1u;
	} while (items_left != 1u);
	z = OBJECT_NUMBER(10)->z;
	if ((int16_t)z >= 0x8F)
		OBJECT_NUMBER(10)->shadow_player = 1u;
	row_offset = ((((((uint8_t)ram.layer_b_scroll_y >> 1) >> 1) >> 1) + 0x1Cu) & 0x1Fu) * 0x40u;
	tile = 0x3000u + row_offset;
	ram.lift_items_left = 0x40u;
	tile_code = 0x10u;
	tile_colour = 0u;
	do
	{
		mem_write8(tile - 0x2000u, tile_colour);
		tile_place = tile;
		tile = tile_place + 1u;
		mem_write8(tile_place, tile_code);
		columns_left = ram.lift_items_left;
		ram.lift_items_left = columns_left - 1u;
	} while (columns_left != 1u);
}

/* Stage 7's scene, second track: waits for its signal from the stage. */
void stage_7_scene_wait_train(void)
{
	if (ram.stage_cue_timer != 0u)
		ram.scene_substate++;
}

/* Stage 7's scene, second track: puts a chain of six linked pairs of objects and plays a sound (8300). */
void stage_7_scene_put_chain(void)
{
	uint8_t record_number = 0;
	uint16_t command = 0, new_object = 0;
	struct object *last_link = NULL, *link = NULL, *link_before = NULL, *upper_link = NULL;
	struct object *saved_link = NULL;
	uint8_t links_left = 0;
	struct object *first_link = NULL;

	ram.chain_spacing = 0x808u;
	new_object = stage_7_scene_new_object();
	ram.chain_lead_link = new_object;
	ram.chain_end_link = new_object;
	ram.chain_last_link = new_object;
	ram.chain_links_left = 6u;
	do
	{
		record_number = 0x28u;
		link = stage_7_scene_put_link(new_object, record_number);
		saved_link = link;
		link_before = OBJECT(ram.chain_last_link);
		link_before->stage_7_link.next_link = ADDRESS(link);
		ram.chain_last_link = ADDRESS(link);
		new_object = stage_7_scene_new_object();
		record_number = 0x29u;
		link = stage_7_scene_put_link(new_object, record_number);
		upper_link = saved_link;
		upper_link->stage_7_link.pair = ADDRESS(link);
		new_object = stage_7_scene_new_object();
		last_link = saved_link;
		links_left = ram.chain_links_left;
		ram.chain_links_left = links_left - 1u;
	} while (links_left != 1u);
	first_link = OBJECT(ram.chain_lead_link);
	last_link->stage_7_link.next_link = ADDRESS(first_link);
	command = 0x8300u;
	vector_queue_sound(command);
	ram.scene_substate++;
}

/* Stage 7's scene, second track: moves the chain along until it is in place, then stops it. */
void stage_7_scene_move_chain(void)
{
	uint16_t x_speed = 0;
	struct object *end_link = NULL, *link = NULL, *pair = NULL;
	uint8_t links_left = 0;

	end_link = OBJECT(ram.chain_end_link);
	if ((uint16_t)(end_link->x - 0x40u + ram.camera_x) == 0x9E8u)
	{
		link = OBJECT(ram.chain_lead_link);
		ram.chain_links_left = 6u;
		x_speed = 0u;
		do
		{
			link->x_speed = x_speed;
			pair = OBJECT(link->stage_7_link.pair);
			pair->x_speed = x_speed;
			link = OBJECT(link->stage_7_link.next_link);
			links_left = ram.chain_links_left;
			ram.chain_links_left = links_left - 1u;
		} while (links_left != 1u);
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
	ram.chain_links_moved++;
	if (ram.chain_links_moved == 6u)
	{
		link = OBJECT(ram.chain_lead_link);
		ram.chain_links_left = 6u;
		x_speed = 0u;
		do
		{
			link->x_speed = x_speed;
			pair = OBJECT(link->stage_7_link.pair);
			pair->x_speed = x_speed;
			link = OBJECT(link->stage_7_link.next_link);
			links_left = ram.chain_links_left;
			ram.chain_links_left = links_left - 1u;
		} while (links_left != 1u);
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

/* Stage 7's scene: puts the given record of object_12_placements as a link of the chain at the chain's
   start. */
struct object *stage_7_scene_put_link(uint16_t new_object, uint8_t record_number)
{
	uint16_t default_object = 0;
	struct object *link = NULL;

	default_object = new_object;
	link = scene_put_placement(default_object, record_number);
	link->type = -0xC;
	link->x = 0x808u - ram.camera_x + 0x40u;
	link->y = 0x90u + ram.camera_y;
	return link;
}

/* Stage 7's scene: takes a free object from the first list, or else the second. */
uint16_t stage_7_scene_new_object(void)
{
	uint32_t slot_found = 0;
	uint8_t list_number = 0;
	struct object *free_slot = OBJECT(0u);

	list_number = 0u;
	vector_find_free_slot(list_number, &free_slot, &slot_found);
	if (slot_found == 0u)
	{
		list_number = 1u;
		vector_find_free_slot(list_number, &free_slot, &slot_found);
	}
	return ADDRESS(free_slot);
}

/* Stage 7's closing scene: stops the sound, loads its colours and clears the screen. */
uint16_t stage_7_end_set_up(uint16_t controls_port)
{
	uint16_t command = 0, ignored16 = 0, job = 0, request = 0, scroll_x = 0, scroll_y = 0, sprite_place = 0;

	job = 0u;
	vector_queue_job(job);
	command = 0u;
	vector_queue_sound_always(command);
	command = 0x7A00u;
	vector_queue_sound_always(command);
	ram.palette_request_kind = 1u;
	request = 0xC8Cu;
	vector_palette_request(controls_port, request);
	scroll_x = 0xFFF0u;
	vector_set_scroll_x(scroll_x);
	scroll_y = 0u;
	vector_set_scroll_y(scroll_y);
	vector_clear_objects(&ignored16, &sprite_place);
	vector_clear_sprites();
	ram.scene_state++;
	return sprite_place;
}

/* Stage 7's closing scene: Channel 6's area 1 with its colours. */
uint16_t stage_7_end_show(uint16_t controls_port)
{
	uint16_t ignored16 = 0, layer_and_columns = 0, request = 0;

	if (ram.layer_clear_pending != 0u)
		return controls_port;
	io_write8(colour_bases_back_sprites_fixed, 0x3Fu);
	io_write8(colour_bases_layers_a_b, 0x36u);
	ram.map_scene = 0x8Cu;
	ram.map_area = 1u;
	vector_set_layer_modes();
	layer_and_columns = 0x126u;
	vector_draw_layer_strips(layer_and_columns, &ignored16, &controls_port);
	io_write8(colour_bases_back_sprites_fixed, 0x13u);
	io_write8(colour_bases_layers_a_b, 0x2Cu);
	ram.palette_request_kind = 3u;
	request = 0x7A53u;
	controls_port = vector_palette_request(controls_port, request);
	ram.scene_state++;
	return controls_port;
}

/* Stage 7's closing scene: puts the kind-A4 object moving off and the players who played aboard it. */
void stage_7_end_board(uint16_t default_object)
{
	uint8_t record = 0, record_number = 0;
	struct object *object = NULL;
	uint8_t saved_record = 0;
	uint8_t riders_left = 0;

	record_number = 0x18u;
	object = scene_put_placement(default_object, record_number);
	object->x_speed = 0x200;
	object->zoom_x = 0x40u;
	object->zoom_y = 0x40u;
	object->attributes = 0x40u;
	ram.scene_riders_left = 4u;
	ram.rider_bits = ram.players_present;
	record = 0x19u;
	do
	{
		if ((ram.rider_bits & 1u) != 0u)
		{
			saved_record = record;
			object = scene_put_placement(default_object, record);
			object->zoom_x = 0x40u;
			object->zoom_y = 0x40u;
			object->attributes = 0x40u;
			record = saved_record;
		}
		record++;
		ram.rider_bits = ram.rider_bits >> 1;
		riders_left = ram.scene_riders_left;
		ram.scene_riders_left = riders_left - 1u;
	} while (riders_left != 1u);
	ram.scene_wait = 0xF0u;
	ram.scene_state++;
}

/* Stage 7's closing scene: the kind-A4 object flies up into the distance with the players aboard, then
   crosses back far off, small. */
void stage_7_end_take_off(void)
{
	uint8_t record = 0, record_number = 0;
	uint16_t default_object = 0;
	struct object *object = NULL, *object_2 = NULL;
	uint8_t saved_record = 0;
	uint8_t riders_left = 0;
	uint16_t board_x = 0, z_speed = 0, new_z_speed = 0, take_off_wait = 0;

	object = OBJECT_NUMBER(8);
	board_x = OBJECT_NUMBER(8)->x;
	if ((int16_t)board_x >= 0xE0)
	{
		z_speed = object->z_speed;
		new_z_speed = z_speed + 4u;
		object->z_speed = new_z_speed;
		if ((ram.frame_count & 3u) == 0u)
		{
			object->zoom_x++;
			object->zoom_y++;
		}
	}
	default_object = stage_7_end_zoom_riders();
	take_off_wait = ram.scene_wait;
	ram.scene_wait = take_off_wait - 1u;
	if (take_off_wait != 1u)
	{
		stage_7_end_move_riders();
		return;
	}
	record_number = 0x1Du;
	object_2 = scene_put_placement(default_object, record_number);
	object_2->x_speed = -0x80;
	object_2->x_speed = -0x80;
	object_2->z_speed = 0x80;
	object_2->flags |= 0x10u;
	object_2->attributes = 0u;
	object_2->zoom_x = 0xC0u;
	object_2->zoom_y = 0xC0u;
	ram.scene_riders_left = 4u;
	ram.rider_bits = ram.players_present;
	record = 0x1Eu;
	do
	{
		if ((ram.rider_bits & 1u) != 0u)
		{
			saved_record = record;
			object_2 = scene_put_placement(default_object, record);
			object_2->flags |= 0x10u;
			object_2->attributes = 0u;
			object_2->zoom_x = 0xC0u;
			object_2->zoom_y = 0xC0u;
			record = saved_record;
		}
		record++;
		ram.rider_bits = ram.rider_bits >> 1;
		riders_left = ram.scene_riders_left;
		ram.scene_riders_left = riders_left - 1u;
	} while (riders_left != 1u);
	OBJECT_NUMBER(8)->attributes = 0x20u;
	OBJECT_NUMBER(9)->attributes = 0x20u;
	OBJECT_NUMBER(10)->attributes = 0x20u;
	OBJECT_NUMBER(11)->attributes = 0x20u;
	OBJECT_NUMBER(12)->attributes = 0x20u;
	ram.scene_state++;
	stage_7_end_zoom_riders();
}

/* Stage 7's closing scene: the kind-A4 object slows down until it is in place (no scenario reaches it). */
uint16_t stage_7_end_slow_down(uint16_t controls_port)
{
	uint16_t z_speed = 0;
	uint16_t z_speed_2 = 0;

	z_speed_2 = OBJECT_NUMBER(8)->z_speed;
	z_speed = z_speed_2 - 1u;
	if (z_speed_2 == 0u)
		z_speed = 0u;
	OBJECT_NUMBER(8)->z_speed = z_speed;
	if ((int16_t)OBJECT_NUMBER(8)->x > 0x130)
	{
		stage_7_end_zoom_riders();
		return controls_port;
	}
	ram.scene_wait = 0x100u;
	ram.scene_state++;
	return stage_7_end_finish(controls_port);
}

/* Stage 7's closing scene: after its time, it is over and the objects are cleared. */
uint16_t stage_7_end_finish(uint16_t controls_port)
{
	uint16_t ignored16 = 0, sprite_place = 0;
	uint16_t finish_wait = 0;

	OBJECT_NUMBER(8)->z_speed--;
	finish_wait = ram.scene_wait;
	ram.scene_wait = finish_wait - 1u;
	if (finish_wait != 1u)
	{
		stage_7_end_zoom_riders();
		return controls_port;
	}
	vector_clear_objects(&ignored16, &sprite_place);
	ram.scene_running = 0u;
	return sprite_place;
}

/* Stage 7's closing scene: the kind-A4 object and its riders drawn zoomed, the riders moving with it. */
uint16_t stage_7_end_zoom_riders(void)
{
	struct object *object = NULL;
	uint8_t objects_left = 0;

	object = OBJECT_NUMBER(8);
	ram.scene_objects_left = 5u;
	do
	{
		object->flags |= 0x10u;
		object = AFTER(object, 1);
		objects_left = ram.scene_objects_left;
		ram.scene_objects_left = objects_left - 1u;
	} while (objects_left != 1u);
	return stage_7_end_move_riders();
}

/* Stage 7's closing scene: the riders take the kind-A4 object's speeds and size. */
uint16_t stage_7_end_move_riders(void)
{
	uint8_t zoom_x = 0;
	struct object *object = NULL;
	uint8_t riders_left = 0;
	uint16_t x_speed = 0, z_speed = 0;

	object = OBJECT_NUMBER(9);
	ram.scene_objects_left = 4u;
	do
	{
		x_speed = OBJECT_NUMBER(8)->x_speed;
		object->x_speed = x_speed;
		z_speed = OBJECT_NUMBER(8)->z_speed;
		object->z_speed = z_speed;
		zoom_x = OBJECT_NUMBER(8)->zoom_x;
		object->zoom_x = zoom_x;
		object->zoom_y = zoom_x;
		object = AFTER(object, 1);
		riders_left = ram.scene_objects_left;
		ram.scene_objects_left = riders_left - 1u;
	} while (riders_left != 1u);
	return ADDRESS(object);
}
