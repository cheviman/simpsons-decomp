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
	clear_child_objects();
	ram.scene_x_offset = 2255 - ram.camera_x;
	for (uint8_t record_number = 20; record_number < 24; record_number++)
	{
		struct object *object = scene_put_placement(NULL, record_number);

		object->x += ram.scene_x_offset;
		object->z += ram.camera_y;
		object->y = 216;
	}
	ram.scene_state++;
}

/* Stage 7's scene: waits for the scroll to reach them, then plays a sound. */
void stage_7_scene_wait_scroll(void)
{
	if ((int16_t)ram.camera_x < 2480)
		return;
	vector_queue_sound(SOUND_LIFT);
	ram.scene_state++;
}

/* Unused: would wait for the camera to scroll to a further point before the scene goes on. */
void unused_stage_7_scene_wait_far(void)
{
	if ((int16_t)ram.camera_x >= 2639)
		ram.scene_state++;
}

/* Stage 7's scene: waits for the stage's signal to go on. */
void stage_7_scene_wait_signal(void)
{
	if (ram.stage_cue)
	{
		ram.scene_wait = 0xFFFF;
		ram.scene_state++;
	}
}

/* Stage 7's scene: the view and the objects rise faster and faster, a row of tiles blanked as it goes;
   when the time is up, the scene's variables are cleared and it is over. */
void stage_7_scene_lift(void)
{
	if (--ram.scene_wait == 0)
	{
		memset(ram.scene_variables, 0, sizeof(ram.scene_variables));
		vector_clear_objects();
		ram.scene_running = 0;
		return;
	}
	int16_t new_lift_speed = ram.scene_layer_b_speed + PIXELS(1) / 128;
	ram.scene_layer_b_speed = new_lift_speed;
	uint32_t moved_layer_b_y = ((ram.layer_b_scroll_y << 8) | ram.layer_b_scroll_y_fraction) + new_lift_speed;
	ram.layer_b_scroll_y = moved_layer_b_y >> 8;
	ram.layer_b_scroll_y_fraction = moved_layer_b_y;
	struct object *object = OBJECT_NUMBER(8);
	for (ram.lift_items_left = 4; ram.lift_items_left != 0; ram.lift_items_left--)
	{
		object->z_speed = ram.scene_layer_b_speed;
		object = AFTER(object, 1);
	}
	if (OBJECT_NUMBER(10)->z >= 143)
		OBJECT_NUMBER(10)->shadow_player = 1;
	uint16_t tile = LAYER_B_AT(0, ((ram.layer_b_scroll_y >> 3) + 28) & 0x1F);
	for (ram.lift_items_left = 64; ram.lift_items_left != 0; ram.lift_items_left--)
	{
		erase_tile(tile);
		tile++;
	}
}

/* Stage 7's scene, second track: waits for its signal from the stage. */
void stage_7_scene_wait_train(void)
{
	if (ram.stage_cue_timer != 0)
		ram.scene_substate++;
}

/* Stage 7's scene, second track: puts a ring of six linked pairs of objects and plays the tune that
   follows stage 7. */
void stage_7_scene_put_chain(void)
{
	ram.chain_spacing = 0x808;
	struct object *slot = stage_7_scene_new_object();
	set_chain_lead_link(slot);
	set_chain_end_link(slot);
	set_chain_last_link(slot);
	struct object *upper_link = NULL;
	for (ram.chain_links_left = 6; ram.chain_links_left != 0; ram.chain_links_left--)
	{
		upper_link = stage_7_scene_put_link(slot, 40);
		set_stage_7_link_next_link(chain_last_link(), upper_link);
		set_chain_last_link(upper_link);
		set_pair(upper_link, stage_7_scene_put_link(stage_7_scene_new_object(), 41));
		slot = stage_7_scene_new_object();
	}
	set_stage_7_link_next_link(upper_link, chain_lead_link());
	vector_queue_sound(SONG_AFTER_STAGE_7);
	ram.scene_substate++;
}

/* Stops the chain's six links and the pair of each, and goes on with the scene. */
static void stage_7_scene_stop_chain(void)
{
	struct object *link = chain_lead_link();

	for (ram.chain_links_left = 6; ram.chain_links_left != 0; ram.chain_links_left--)
	{
		link->x_speed = 0;
		pair_of(link)->x_speed = 0;
		link = stage_7_link_next_link_of(link);
	}
	ram.scene_substate++;
}

/* Stage 7's scene, second track: moves the chain along until it is in place, then stops it. */
void stage_7_scene_move_chain(void)
{
	if ((uint16_t)(chain_end_link()->x - 64 + ram.camera_x) == 2536)
	{
		stage_7_scene_stop_chain();
		return;
	}
	struct object *link = chain_lead_link();
	if ((uint16_t)(link->x - 64 + ram.camera_x - ram.chain_spacing) == 96)
	{
		if (++ram.chain_links_moved == 6)
		{
			stage_7_scene_stop_chain();
			return;
		}
		link = stage_7_link_next_link_of(link);
		set_chain_lead_link(link);
	}
	link->x_speed = PIXELS(2);
	pair_of(link)->x_speed = PIXELS(2);
}

/* Stage 7's scene, second track: clears its signal. */
void stage_7_scene_chain_done(void)
{
	ram.stage_cue_timer = 0;
}

/* Stage 7's scene: puts the given record of scene_placements as a link of the chain at the chain's
   start. */
struct object *stage_7_scene_put_link(struct object *new_object, uint8_t record_number)
{
	struct object *link = scene_put_placement(new_object, record_number);

	link->type = -12;
	link->x = 2056 - ram.camera_x + 64;
	link->y = 144 + ram.camera_y;
	return link;
}

/* Stage 7's scene: takes a free object from the first list, or else the second. */
struct object *stage_7_scene_new_object(void)
{
	struct object *free_slot;

	if (!vector_find_free_slot(0, &free_slot))
		vector_find_free_slot(1, &free_slot);
	return free_slot;
}

/* Stage 7's closing scene: stops the sound, loads its colours and clears the screen. */
void stage_7_end_set_up(void)
{
	vector_queue_job(0);
	vector_queue_sound_always(0);
	vector_queue_sound_always(0x7A00);
	ram.palette_request_kind = PALETTE_REQUEST_SETS;
	vector_palette_request(0xC8C);
	scene_empty_screen();
}

/* Stage 7's closing scene: Channel 6's area 1 with its colours. */
void stage_7_end_show(void)
{
	if (ram.layer_clear_pending)
		return;
	blank_screen();
	ram.map_scene = MAP_STAGE_7;
	ram.map_area = 1;
	vector_set_layer_modes();
	vector_draw_layer_strips(1, 38);
	show_screen();
	ram.palette_request_kind = PALETTE_REQUEST_BACKGROUND_COLOUR;
	vector_palette_request(0x7A53);
	ram.scene_state++;
}

/* Stage 7's closing scene: puts the Krusty Toys helicopter moving off and the players who played aboard
   it. */
void stage_7_end_board(void)
{
	struct object *object = scene_put_placement(NULL, 24);

	object->x_speed = PIXELS(2);
	object->zoom_x = NORMAL_SIZE;
	object->zoom_y = NORMAL_SIZE;
	object->attributes = OBJECT_FACES_LEFT;
	ram.rider_bits = ram.players_present;
	uint8_t record = 25;
	for (ram.scene_riders_left = 4; ram.scene_riders_left != 0; ram.scene_riders_left--)
	{
		if (ram.rider_bits & 1)
		{
			object = scene_put_placement(NULL, record);
			object->zoom_x = NORMAL_SIZE;
			object->zoom_y = NORMAL_SIZE;
			object->attributes = OBJECT_FACES_LEFT;
		}
		record++;
		ram.rider_bits >>= 1;
	}
	ram.scene_wait = 240;
	ram.scene_state++;
}

/* Stage 7's closing scene: the helicopter flies up into the distance with the players aboard, then
   crosses back far off, small. */
void stage_7_end_take_off(void)
{
	struct object *object = OBJECT_NUMBER(8);

	if ((int16_t)OBJECT_NUMBER(8)->x >= 224)
	{
		object->z_speed += PIXELS(1) / 64;
		if (!(ram.frame_count & 3))
		{
			object->zoom_x++;
			object->zoom_y++;
		}
	}
	stage_7_end_zoom_riders();
	if (--ram.scene_wait != 0)
	{
		stage_7_end_move_riders();
		return;
	}
	struct object *placed_object = scene_put_placement(NULL, 29);
	placed_object->x_speed = -PIXELS(1) / 2;
	placed_object->x_speed = -PIXELS(1) / 2;
	placed_object->z_speed = PIXELS(1) / 2;
	placed_object->flags |= OBJECT_ZOOMED;
	placed_object->attributes = 0;
	placed_object->zoom_x = NORMAL_SIZE * 3;
	placed_object->zoom_y = NORMAL_SIZE * 3;
	ram.rider_bits = ram.players_present;
	uint8_t record = 30;
	for (ram.scene_riders_left = 4; ram.scene_riders_left != 0; ram.scene_riders_left--)
	{
		if (ram.rider_bits & 1)
		{
			placed_object = scene_put_placement(NULL, record);
			placed_object->flags |= OBJECT_ZOOMED;
			placed_object->attributes = 0;
			placed_object->zoom_x = NORMAL_SIZE * 3;
			placed_object->zoom_y = NORMAL_SIZE * 3;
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
	int16_t old_z_speed = OBJECT_NUMBER(8)->z_speed;
	int16_t z_speed = old_z_speed - 1;

	if (old_z_speed == 0)
		z_speed = 0;
	OBJECT_NUMBER(8)->z_speed = z_speed;
	if ((int16_t)OBJECT_NUMBER(8)->x > 304)
	{
		stage_7_end_zoom_riders();
		return;
	}
	ram.scene_wait = 256;
	ram.scene_state++;
	stage_7_end_finish();
}

/* Stage 7's closing scene: after its time, it is over and the objects are cleared. */
void stage_7_end_finish(void)
{
	OBJECT_NUMBER(8)->z_speed--;
	if (--ram.scene_wait != 0)
	{
		stage_7_end_zoom_riders();
		return;
	}
	vector_clear_objects();
	ram.scene_running = 0;
}

/* Stage 7's closing scene: the helicopter and its riders are drawn zoomed, the riders moving with it. */
void stage_7_end_zoom_riders(void)
{
	struct object *object = OBJECT_NUMBER(8);

	for (ram.scene_objects_left = 5; ram.scene_objects_left != 0; ram.scene_objects_left--)
	{
		object->flags |= OBJECT_ZOOMED;
		object = AFTER(object, 1);
	}
	stage_7_end_move_riders();
}

/* Stage 7's closing scene: the riders take the helicopter's speeds and size. */
void stage_7_end_move_riders(void)
{
	struct object *object = OBJECT_NUMBER(9);

	for (ram.scene_objects_left = 4; ram.scene_objects_left != 0; ram.scene_objects_left--)
	{
		object->x_speed = OBJECT_NUMBER(8)->x_speed;
		object->z_speed = OBJECT_NUMBER(8)->z_speed;
		object->zoom_x = OBJECT_NUMBER(8)->zoom_x;
		object->zoom_y = object->zoom_x;
		object = AFTER(object, 1);
	}
}
