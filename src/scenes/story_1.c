/**
 *    Name:        scenes/story_1.c
 *    Description: story 1: the opening
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Story 1, the opening: runs its part; carry set when a part has ended and the next one starts. */
void story_1(uint16_t controls_port)
{
	uint8_t scene_step = 0, part_done = 0, discarded_read = 0, old_scene_state = 0, discarded_read_2 = 0;

	scene_step = io_read8(scene_state);
	switch ((int8_t)(uint8_t)((uint32_t)scene_step << 1))
	{
	case 0:
		story_1_set_up_street(controls_port);
		break;
	case 2:
		story_1_street(controls_port);
		break;
	case 4:
		story_1_redraw();
		break;
	case 6:
		story_1_rise(controls_port);
		break;
	case 8:
		story_1_pan();
		break;
	case 10:
		story_1_end();
		break;
	}
	part_done = io_read8(scene_wait);
	if (part_done == 0u)
		return;
	discarded_read = io_read8(scene_wait);
	io_write8(scene_wait, 0u);
	old_scene_state = io_read8(scene_state);
	io_write8(scene_state, old_scene_state + 1u);
	discarded_read_2 = io_read8(scene_substate);
	io_write8(scene_substate, 0u);
}

/* Story 1's first part: the stage 1 street (scene 82) drawn, its palettes, sounds 9100 and 4600, and two
   objects (kind 04 animation 08, kind 0F animation 16); B0 frames. */
void story_1_set_up_street(uint16_t palette_job)
{
	uint16_t command = 0, ignored16 = 0, ignored16_2 = 0, layer_and_columns = 0, record = 0, request = 0, scroll_x = 0, scroll_y = 0;
	uint8_t old_part_done = 0;

	scroll_x = 0u;
	vector_set_scroll_x(scroll_x);
	scroll_y = 0x10u;
	vector_set_scroll_y(scroll_y);
	ram.palette_request_kind = 1u;
	request = 0xE81u;
	palette_job = vector_palette_request(palette_job, request);
	ram.palette_request_kind = 1u;
	request = 0x805u;
	vector_palette_request(palette_job, request);
	command = 0x9100u;
	vector_queue_sound(command);
	command = 0x4600u;
	vector_queue_sound(command);
	io_write8(colour_bases_back_sprites_fixed, 0x3Fu);
	io_write8(colour_bases_layers_a_b, 0x36u);
	ram.map_scene = 0x82u;
	ram.map_area = 0u;
	vector_set_layer_modes();
	layer_and_columns = 0x2Cu;
	vector_draw_layer_strips(layer_and_columns, &ignored16, &ignored16_2);
	layer_and_columns = 0x12Cu;
	vector_draw_layer_strips(layer_and_columns, &ignored16, &ignored16_2);
	io_write8(colour_bases_back_sprites_fixed, 0x13u);
	io_write8(colour_bases_layers_a_b, 0x2Cu);
	record = story_1_street_object_start_1_ADDRESS;
	story_put_object(record);
	record = story_1_street_object_start_2_ADDRESS;
	story_put_object(record);
	io_write8(scene_short_wait, 0xB0u);
	old_part_done = io_read8(scene_wait);
	io_write8(scene_wait, old_part_done + 1u);
}

/* Story 1's street: the family walks in from the right, Smithers runs in, stops, lets something fall and
   runs off to the right with his two goons, and a text shows; after B0 frames (or a button) the story's
   scene 81 is drawn with palette effect 3, sound 3F25, a text (kind 0E animation 25) and a screen shake,
   for 50 frames. */
void story_1_street(uint16_t palette_job)
{
	uint32_t skipped = 0;
	uint8_t b = 0;
	uint16_t command = 0, effect_job = 0, ignored16 = 0, ignored16_2 = 0, layer_and_columns = 0, record = 0, request = 0, wait = 0;
	struct object *object = NULL;
	uint8_t street_wait = 0, old_part_done = 0;

	wait = 0x4000u | b;
	skipped = vector_check_skip(wait);
	if (skipped == 0u)
	{
		street_wait = io_read8(scene_short_wait);
		io_write8(scene_short_wait, street_wait - 1u);
		if (street_wait != 1u)
		{
			story_1_family();
			story_1_runners();
			story_1_text();
			story_1_dropped_object();
			return;
		}
	}
	ram.palette_request_kind = 1u;
	request = 0xF05u;
	vector_palette_request(palette_job, request);
	io_write8(colour_bases_back_sprites_fixed, 0x3Fu);
	io_write8(colour_bases_layers_a_b, 0x36u);
	ram.layer_a_scroll_x = 0xFFF0u;
	ram.layer_a_scroll_y = 0u;
	ram.map_scene = 0x81u;
	ram.map_area = 0u;
	vector_set_layer_modes();
	layer_and_columns = 0x2Cu;
	vector_draw_layer_strips(layer_and_columns, &ignored16, &effect_job);
	vector_clear_layer_b();
	io_write8(colour_bases_back_sprites_fixed, 0x13u);
	io_write8(colour_bases_layers_a_b, 0x2Cu);
	ram.skip_wait = 0u;
	ram.palette_request_kind = 2u;
	request = 3u;
	effect_job = vector_palette_request(effect_job, request);
	io_write16(scene_second_wait, effect_job);
	command = 0x3F25u;
	vector_queue_sound(command);
	vector_clear_objects(&ignored16, &ignored16_2);
	record = story_1_street_text_start_ADDRESS;
	object = story_put_object(record);
	object->y_speed = 0x180;
	ram.screen_shake_on = 1u;
	ram.screen_shake_kind = 1u;
	io_write8(scene_short_wait, 0x50u);
	old_part_done = io_read8(scene_wait);
	io_write8(scene_wait, old_part_done + 1u);
}

/* Story 1, after 50 frames (or a button): stops the palette effect, draws both layers at their new
   places and shows the text again. */
void story_1_redraw(void)
{
	uint32_t skipped = 0;
	uint8_t b = 0;
	uint16_t ignored16 = 0, ignored16_2 = 0, layer_and_columns = 0, record = 0, wait = 0;
	uint8_t street_wait = 0, old_part_done = 0;
	uint16_t effect_job = 0;

	wait = 0x4000u | b;
	skipped = vector_check_skip(wait);
	if (skipped == 0u)
	{
		street_wait = io_read8(scene_short_wait);
		io_write8(scene_short_wait, street_wait - 1u);
		if (street_wait != 1u)
			return;
	}
	effect_job = io_read16(scene_second_wait);
	mem_write8(effect_job, 0u);
	ram.layer_b_scroll_x = 0xFFF0u;
	ram.layer_b_scroll_y = 0u;
	ram.map_area = 0u;
	io_write8(colour_bases_back_sprites_fixed, 0x3Fu);
	io_write8(colour_bases_layers_a_b, 0x36u);
	layer_and_columns = 0x124u;
	vector_draw_layer_strips(layer_and_columns, &ignored16, &ignored16_2);
	ram.layer_b_scroll_x = 0xF0u;
	ram.layer_a_scroll_x = 0x10u;
	ram.layer_a_scroll_y = 0x200u;
	ram.map_area = 1u;
	layer_and_columns = 0x2Cu;
	vector_draw_layer_strips(layer_and_columns, &ignored16, &ignored16_2);
	io_write8(colour_bases_back_sprites_fixed, 0x13u);
	io_write8(colour_bases_layers_a_b, 0x2Cu);
	vector_clear_objects(&ignored16, &ignored16_2);
	record = story_1_redraw_text_start_ADDRESS;
	story_put_object(record);
	old_part_done = io_read8(scene_wait);
	io_write8(scene_wait, old_part_done + 1u);
}

/* Story 1's rising part: runs its step (18E1); a button skips to the last part. */
void story_1_rise(uint16_t controls_port)
{
	uint32_t skipped = 0;
	uint16_t wait = 0;
	uint8_t old_scene_state = 0, scene_substep = 0;

	wait = 0x4000u;
	skipped = vector_check_skip(wait);
	if (skipped)
	{
		old_scene_state = io_read8(scene_state);
		io_write8(scene_state, old_scene_state + 1u);
		story_1_last_view();
		return;
	}
	scene_substep = io_read8(scene_substate);
	switch ((int8_t)(uint8_t)((uint32_t)scene_substep << 1))
	{
	case 0:
		story_1_rise_start();
		return;
	case 2:
		story_1_rise_slow_down(controls_port);
		return;
	case 4:
		story_1_rise_coast();
		return;
	}
}

/* Its step 0: layer A's y offset 0, a scroll speed of FA00, queues sound 0101. */
void story_1_rise_start(void)
{
	uint16_t command = 0;
	uint8_t old_scene_substate = 0;

	ram.layer_a_offset_y = 0u;
	io_write16(scene_layer_a_speed, 0xFA00u);
	ram.layer_a_edges_on = 1u;
	ram.layer_rows_on = 1u;
	ram.draw_all_layer_edges = 1u;
	command = 0x101u;
	vector_queue_sound(command);
	old_scene_substate = io_read8(scene_substate);
	io_write8(scene_substate, old_scene_substate + 1u);
}

/* Its step 1: layer A scrolls with the speed slowing down while the text rises; when the speed has run
   out, palette effect 4 and 98 frames more. */
void story_1_rise_slow_down(uint16_t palette_job)
{
	uint8_t speed_high = 0;
	uint16_t request = 0;
	uint8_t old_scene_substate = 0;
	uint16_t rise_speed = 0, new_rise_speed = 0;

	OBJECT_NUMBER(14)->z_speed = 0x70;
	rise_speed = io_read16(scene_layer_a_speed);
	new_rise_speed = rise_speed + 0xAu;
	speed_high = (uint8_t)(new_rise_speed >> 8);
	io_write16(scene_layer_a_speed, ((uint32_t)speed_high << 8) | (new_rise_speed & 0xFFu));
	if (speed_high != 0u)
	{
		story_1_scroll_layer_a();
		return;
	}
	ram.palette_request_kind = 2u;
	request = 4u;
	vector_palette_request(palette_job, request);
	io_write8(scene_short_wait, 0x98u);
	ram.layer_a_offset_y = 0xE0u;
	old_scene_substate = io_read8(scene_substate);
	io_write8(scene_substate, old_scene_substate + 1u);
}

/* Its step 2: for 98 frames layer A scrolls the other way, the text sinking; then the part ends. */
void story_1_rise_coast(void)
{
	uint8_t coast_wait = 0, old_part_done = 0;
	uint16_t rise_speed = 0;

	coast_wait = io_read8(scene_short_wait);
	io_write8(scene_short_wait, coast_wait - 1u);
	if (coast_wait != 1u)
	{
		rise_speed = io_read16(scene_layer_a_speed);
		io_write16(scene_layer_a_speed, rise_speed + 0xAu);
		OBJECT_NUMBER(14)->z_speed = -0x60;
		story_1_scroll_layer_a();
		return;
	}
	ram.layer_a_edges_on = 0u;
	ram.layer_rows_on = 0u;
	ram.draw_all_layer_edges = 0u;
	io_write8(scene_short_wait, 0x18u);
	old_part_done = io_read8(scene_wait);
	io_write8(scene_wait, old_part_done + 1u);
}

/* Moves layer A's y scroll by the story's scroll speed (18E5). */
void story_1_scroll_layer_a(void)
{
	uint32_t carry = 0;
	uint8_t rise_speed_high = 0;
	uint16_t layer_a_y_low = 0, rise_speed = 0, old_layer_a_y_low = 0, new_layer_a_y_low = 0;

	layer_a_y_low = ACROSS16(ram.layer_a_scroll_y, 1);
	rise_speed = io_read16(scene_layer_a_speed);
	old_layer_a_y_low = layer_a_y_low;
	new_layer_a_y_low = old_layer_a_y_low + rise_speed;
	carry = (uint16_t)(old_layer_a_y_low + rise_speed) < old_layer_a_y_low;
	ACROSS16(ram.layer_a_scroll_y, 1) = new_layer_a_y_low;
	rise_speed_high = io_read8(scene_layer_a_speed);
	ram.layer_a_scroll_y = (ram.layer_a_scroll_y & 0xFFu) | ((((uint16_t)(int8_t)rise_speed_high >> 8) + (uint8_t)(ram.layer_a_scroll_y >> 8u) + carry & 0xFFu) << 8u);
}

/* Story 1's panning part: runs its step (18E1). */
void story_1_pan(void)
{
	uint8_t scene_substep = 0;

	scene_substep = io_read8(scene_substate);
	switch ((int8_t)(uint8_t)((uint32_t)scene_substep << 1))
	{
	case 0:
		story_1_pan_right();
		return;
	case 2:
		story_1_pan_wait();
		return;
	}
}

/* Its step 0: layer B scrolls 10 pixels a frame; then a text (kind 0E animation 26) with sound 4400, for
   40 frames. */
void story_1_pan_right(void)
{
	uint32_t carry = 0;
	uint16_t command = 0, record = 0;
	struct object *object = NULL;
	uint8_t pan_wait = 0, old_scene_substate = 0;
	uint16_t layer_b_x_low = 0, old_layer_b_x_low = 0;

	pan_wait = io_read8(scene_short_wait);
	io_write8(scene_short_wait, pan_wait - 1u);
	if (pan_wait == 1u)
	{
		record = story_1_pan_text_start_ADDRESS;
		object = story_put_object(record);
		object->z_speed = 0;
		command = 0x4400u;
		vector_queue_sound(command);
		io_write8(scene_short_wait, 0x40u);
		old_scene_substate = io_read8(scene_substate);
		io_write8(scene_substate, old_scene_substate + 1u);
		return;
	}
	layer_b_x_low = ACROSS16(ram.layer_b_scroll_x, 1);
	old_layer_b_x_low = layer_b_x_low;
	carry = (uint16_t)(old_layer_b_x_low + 0xA00u) < old_layer_b_x_low;
	ACROSS16(ram.layer_b_scroll_x, 1) = old_layer_b_x_low + 0xA00u;
	ram.layer_b_scroll_x = (ram.layer_b_scroll_x & 0xFFu) | ((0u + (uint8_t)(ram.layer_b_scroll_x >> 8u) + carry & 0xFFu) << 8u);
}

/* Its step 1: waits, then redraws for the last part. */
void story_1_pan_wait(void)
{
	uint8_t pan_wait = 0;

	pan_wait = io_read8(scene_short_wait);
	io_write8(scene_short_wait, pan_wait - 1u);
	if (pan_wait == 1u)
	{
		story_1_last_view();
		return;
	}
}

/* Draws both layers at x 0110 and shows the last text (kind 0E animation 27); the part ends. */
void story_1_last_view(void)
{
	uint16_t ignored16 = 0, ignored16_2 = 0, layer_and_columns = 0, record = 0;
	uint8_t old_part_done = 0;

	ram.layer_a_scroll_x = 0x110u;
	ram.layer_a_scroll_y = 0u;
	ram.layer_b_scroll_x = 0x110u;
	ram.layer_b_scroll_y = 0u;
	io_write8(colour_bases_back_sprites_fixed, 0x3Fu);
	io_write8(colour_bases_layers_a_b, 0x36u);
	ram.map_area = 0u;
	layer_and_columns = 0x2Cu;
	vector_draw_layer_strips(layer_and_columns, &ignored16, &ignored16_2);
	layer_and_columns = 0x12Cu;
	vector_draw_layer_strips(layer_and_columns, &ignored16, &ignored16_2);
	io_write8(colour_bases_back_sprites_fixed, 0x13u);
	io_write8(colour_bases_layers_a_b, 0x2Cu);
	vector_clear_objects(&ignored16, &ignored16_2);
	record = story_1_last_view_text_start_ADDRESS;
	story_put_object(record);
	old_part_done = io_read8(scene_wait);
	io_write8(scene_wait, old_part_done + 1u);
}

/* Story 1's last part: runs its step (18E1); a button ends the story. */
void story_1_end(void)
{
	uint32_t skipped = 0;
	uint16_t ignored16 = 0, ignored16_2 = 0, wait = 0;
	uint8_t old_part_done = 0, scene_substep = 0;

	wait = 0x4000u;
	skipped = vector_check_skip(wait);
	if (skipped)
	{
		ram.scene_running = 0u;
		vector_clear_objects(&ignored16, &ignored16_2);
		old_part_done = io_read8(scene_wait);
		io_write8(scene_wait, old_part_done + 1u);
		return;
	}
	scene_substep = io_read8(scene_substate);
	switch ((int8_t)(uint8_t)((uint32_t)scene_substep << 1))
	{
	case 0:
		story_1_end_start();
		return;
	case 2:
		story_1_end_sounds();
		return;
	case 4:
	case 8:
	case 12:
	case 16:
		story_1_hide_text();
		return;
	case 6:
	case 10:
	case 14:
	case 18:
		story_1_show_text();
		return;
	case 20:
		story_1_finish();
		return;
	}
}

/* Its first step: a wait of 20 frames. */
void story_1_end_start(void)
{
	uint8_t old_scene_substate = 0;

	io_write8(scene_short_wait, 0x20u);
	old_scene_substate = io_read8(scene_substate);
	io_write8(scene_substate, old_scene_substate + 1u);
}

/* Its second step: queues sounds 3F09-3F0B and waits 38 frames. */
void story_1_end_sounds(void)
{
	uint16_t command = 0;
	uint8_t old_scene_substate = 0;

	io_write8(scene_short_wait, 0x38u);
	command = 0x3F09u;
	vector_queue_sound(command);
	command = 0x3F0Au;
	vector_queue_sound(command);
	command = 0x3F0Bu;
	vector_queue_sound(command);
	old_scene_substate = io_read8(scene_substate);
	io_write8(scene_substate, old_scene_substate + 1u);
}

/* Hides the text after its wait, for 8 frames. */
void story_1_hide_text(void)
{
	uint8_t caption_wait = 0, old_scene_substate = 0;

	caption_wait = io_read8(scene_short_wait);
	io_write8(scene_short_wait, caption_wait - 1u);
	if (caption_wait == 1u)
	{
		OBJECT_NUMBER(14)->flags = 4u;
		io_write8(scene_short_wait, 8u);
		old_scene_substate = io_read8(scene_substate);
		io_write8(scene_substate, old_scene_substate + 1u);
	}
}

/* Shows the text again with sound 4A00 after its wait, for 8 frames (80 the last time): the text blinks
   four times. */
void story_1_show_text(void)
{
	uint8_t next_wait = 0;
	uint16_t command = 0;
	uint8_t caption_wait = 0, substate_now = 0, old_scene_substate = 0;

	caption_wait = io_read8(scene_short_wait);
	io_write8(scene_short_wait, caption_wait - 1u);
	if (caption_wait != 1u)
		return;
	command = 0x4A00u;
	vector_queue_sound(command);
	OBJECT_NUMBER(14)->flags = 0x80u;
	next_wait = 8u;
	substate_now = io_read8(scene_substate);
	if (substate_now == 9u)
		next_wait = 0x80u;
	io_write8(scene_short_wait, next_wait);
	old_scene_substate = io_read8(scene_substate);
	io_write8(scene_substate, old_scene_substate + 1u);
}

/* After the last wait the story ends: the objects cleared, direct page 72 cleared. */
void story_1_finish(void)
{
	uint16_t ignored16 = 0, ignored16_2 = 0;
	uint8_t finish_wait = 0, old_part_done = 0;

	finish_wait = io_read8(scene_short_wait);
	io_write8(scene_short_wait, finish_wait - 1u);
	if (finish_wait != 1u)
		return;
	ram.scene_running = 0u;
	vector_clear_objects(&ignored16, &ignored16_2);
	old_part_done = io_read8(scene_wait);
	io_write8(scene_wait, old_part_done + 1u);
}

/* Runs the script of each of the four players' objects (their field 01 the step). */
void story_1_family(void)
{
	struct object *object = NULL;
	uint8_t family_member = 0;

	object = OBJECT_NUMBER(0);
	family_member = 0u;
	do
	{
		switch ((int8_t)(uint8_t)((uint32_t)family_member << 1))
		{
		case 0:
			object = story_1_marge(object);
			break;
		case 2:
			object = story_1_homer(object);
			break;
		case 4:
			object = story_1_bart(object);
			break;
		case 6:
			object = story_1_lisa(object);
			break;
		}
		object = AFTER(object, 2);
		family_member = family_member + 1u;
	} while (family_member != 4u);
}

/* Marge's slot (4A40), shown with kind 11 (the maggie set): runs its step. */
struct object *story_1_marge(struct object *object)
{
	uint8_t type = 0;

	type = object->type;
	switch ((int8_t)(uint8_t)((uint32_t)type << 1))
	{
	case 0:
		return story_1_marge_walks_in();
	case 2:
		story_1_character_done();
		return object;
	}
	unreachable();
}

/* Puts her in at the right, walking left. */
struct object *story_1_marge_walks_in(void)
{
	uint16_t record = 0;
	struct object *object = NULL;
	uint8_t type = 0;

	record = story_1_marge_start_ADDRESS;
	object = story_put_object(record);
	object->attributes = 0x40u;
	object->x_speed = -0x100;
	type = object->type;
	object->type = type + 1u;
	return object;
}

/* Homer (4B00): runs his step. */
struct object *story_1_homer(struct object *object)
{
	uint8_t type = 0;

	type = object->type;
	switch ((int8_t)(uint8_t)((uint32_t)type << 1))
	{
	case 0:
		return story_1_homer_walks_in();
	case 2:
		story_1_homer_stops(object);
		return object;
	case 4:
		story_1_character_done();
		return object;
	}
	unreachable();
}

/* Puts him in at the right, walking left for A8 frames. */
struct object *story_1_homer_walks_in(void)
{
	uint16_t record = 0;
	struct object *object = NULL;
	uint8_t type = 0;

	record = story_1_homer_start_ADDRESS;
	object = story_put_object(record);
	object->attributes = 0x40u;
	object->x_speed = -0x100;
	object->action = 0xA8u;
	type = object->type;
	object->type = type + 1u;
	return object;
}

/* After his walk stops with animation D1. */
void story_1_homer_stops(struct object *object)
{
	uint8_t action = 0, type = 0;

	action = object->action;
	object->action = action - 1u;
	if (action == 1u)
	{
		object->animation = 0xD1u;
		object->x_speed = 0;
		type = object->type;
		object->type = type + 1u;
	}
}

/* Bart (4BC0): runs his step. */
struct object *story_1_bart(struct object *object)
{
	uint8_t type = 0;

	type = object->type;
	switch ((int8_t)(uint8_t)((uint32_t)type << 1))
	{
	case 0:
		return story_1_bart_walks_in();
	case 2:
		story_1_character_done();
		return object;
	}
	unreachable();
}

/* Puts him in at the right, walking left. */
struct object *story_1_bart_walks_in(void)
{
	uint16_t record = 0;
	struct object *object = NULL;
	uint8_t type = 0;

	record = story_1_bart_start_ADDRESS;
	object = story_put_object(record);
	object->attributes = 0x40u;
	object->x_speed = -0x100;
	type = object->type;
	object->type = type + 1u;
	return object;
}

/* Lisa (4C80): runs her step. */
struct object *story_1_lisa(struct object *object)
{
	uint8_t type = 0;

	type = object->type;
	switch ((int8_t)(uint8_t)((uint32_t)type << 1))
	{
	case 0:
		return story_1_lisa_walks_in();
	case 2:
		story_1_character_done();
		return object;
	}
	unreachable();
}

/* Puts her in at the right, walking left. */
struct object *story_1_lisa_walks_in(void)
{
	uint16_t record = 0;
	struct object *object = NULL;
	uint8_t type = 0;

	record = story_1_lisa_start_ADDRESS;
	object = story_put_object(record);
	object->attributes = 0x40u;
	object->x_speed = -0x100;
	type = object->type;
	object->type = type + 1u;
	return object;
}

/* A story character's script has ended: nothing more. */
void story_1_character_done(void)
{
}

/* Runs Smithers' and his two goons' scripts (4FE0, 5040, 50A0), each facing the way it moves. */
void story_1_runners(void)
{
	uint8_t attributes = 0;
	struct object *object = NULL;
	uint8_t runner_number = 0;
	uint8_t attributes_2 = 0, x_speed = 0;

	object = OBJECT_NUMBER(15);
	runner_number = 0u;
	do
	{
		switch ((int8_t)(uint8_t)((uint32_t)runner_number << 1))
		{
		case 0:
			object = story_1_smithers(object);
			break;
		case 2:
			object = story_1_first_goon(object);
			break;
		case 4:
			object = story_1_second_goon(object);
			break;
		}
		attributes_2 = object->attributes;
		attributes = attributes_2 & 0xBFu;
		x_speed = (uint8_t)(object->x_speed >> 8u);
		if ((int8_t)x_speed < 0)
			attributes |= 0x40u;
		object->attributes = attributes;
		object = AFTER(object, 1);
		runner_number = runner_number + 1u;
	} while (runner_number != 3u);
}

/* Smithers (kind 9C): runs his step. */
struct object *story_1_smithers(struct object *object)
{
	uint8_t type = 0;

	type = object->type;
	switch ((int8_t)(uint8_t)((uint32_t)type << 1))
	{
	case 0:
		return story_1_smithers_runs_in();
	case 2:
		story_1_smithers_collide(object);
		return object;
	case 4:
		story_1_smithers_drop(object);
		return object;
	case 6:
		story_1_smithers_run_off(object);
		return object;
	case 8:
		story_1_smithers_gone();
		return object;
	}
	unreachable();
}

/* Puts him in running left fast. */
struct object *story_1_smithers_runs_in(void)
{
	uint16_t record = 0;
	struct object *object = NULL;
	uint8_t type = 0;

	record = story_1_smithers_start_ADDRESS;
	object = story_put_object(record);
	object->x_speed = -0x200;
	object->action_step = 0xA0u;
	object->attributes = 0x60u;
	type = object->type;
	object->type = type + 1u;
	return object;
}

/* At x A0 stops with animation 8D, a little further back. */
void story_1_smithers_collide(struct object *object)
{
	uint8_t type = 0;
	uint16_t smithers_x = 0, smithers_y = 0;

	smithers_x = object->x;
	if ((int16_t)smithers_x <= 0xA0)
	{
		object->animation = 0x8Du;
		object->attributes = 0x88u;
		object->x_speed = 0;
		smithers_y = object->y;
		object->y = smithers_y - 8u;
		type = object->type;
		object->type = type + 1u;
	}
}

/* At the animation's end lets go of an object (kind 9C animation 09) and shows animation 80. */
void story_1_smithers_drop(struct object *object)
{
	uint16_t record = 0;
	struct object *saved_object = NULL;
	uint8_t animation_flags = 0, type = 0;

	animation_flags = object->animation_flags;
	if ((animation_flags & 1u) == 0u)
		return;
	object->attributes = 0u;
	record = story_1_smithers_drop_start_ADDRESS;
	saved_object = object;
	story_put_object(record);
	object = saved_object;
	object->animation = 0x80u;
	type = object->type;
	object->type = type + 1u;
}

/* Runs off along a curve (his direction, field 29, turning by 2 a frame), then straight right. */
void story_1_smithers_run_off(struct object *object)
{
	uint8_t action_step = 0;
	uint16_t heading = 0;
	uint8_t action_step_2 = 0, old_heading = 0, type = 0;

	action_step_2 = object->action_step;
	old_heading = action_step_2;
	action_step = old_heading + 2u;
	object->action_step = action_step;
	if ((uint8_t)(old_heading + 2u) < old_heading)
	{
		object->x_speed = 0x200;
		object->y_speed = 0;
		type = object->type;
		object->type = type + 1u;
		return;
	}
	heading = ((uint32_t)action_step << 8) | 0x40u;
	vector_set_speed_by_direction(object, heading);
}

/* Smithers' script has ended: nothing more. */
void story_1_smithers_gone(void)
{
}

/* The first of Smithers' goons (5040): runs its step. */
struct object *story_1_first_goon(struct object *object)
{
	uint8_t type = 0;

	type = object->type;
	switch ((int8_t)(uint8_t)((uint32_t)type << 1))
	{
	case 0:
		return story_1_first_goon_appears();
	case 2:
		story_1_goon_start_running(object);
		return object;
	case 4:
		story_1_goon_run_off(object);
		return object;
	case 6:
		story_1_goon_gone();
		return object;
	}
	unreachable();
}

/* Puts it in standing, to wait 60 frames and set off to the direction A0. */
struct object *story_1_first_goon_appears(void)
{
	uint16_t record = 0;
	struct object *object = NULL;
	uint8_t type = 0;

	record = story_1_first_goon_start_ADDRESS;
	object = story_put_object(record);
	object->action = 0x60u;
	object->action_step = 0xA0u;
	type = object->type;
	object->type = type + 1u;
	return object;
}

/* The second of Smithers' goons (50A0): runs its step. */
struct object *story_1_second_goon(struct object *object)
{
	uint8_t type = 0;

	type = object->type;
	switch ((int8_t)(uint8_t)((uint32_t)type << 1))
	{
	case 0:
		return story_1_second_goon_appears();
	case 2:
		story_1_goon_start_running(object);
		return object;
	case 4:
		story_1_goon_run_off(object);
		return object;
	case 6:
		story_1_goon_gone();
		return object;
	}
	unreachable();
}

/* Puts it in standing, to wait 60 frames and set off to the direction 80. */
struct object *story_1_second_goon_appears(void)
{
	uint16_t record = 0;
	struct object *object = NULL;
	uint8_t type = 0;

	record = story_1_second_goon_start_ADDRESS;
	object = story_put_object(record);
	object->action = 0x60u;
	object->action_step = 0x80u;
	type = object->type;
	object->type = type + 1u;
	return object;
}

/* After its wait starts running (animation 90). */
void story_1_goon_start_running(struct object *object)
{
	uint8_t action = 0, type = 0;

	action = object->action;
	object->action = action - 1u;
	if (action == 1u)
	{
		object->animation = 0x90u;
		type = object->type;
		object->type = type + 1u;
	}
}

/* Runs off along a curve (its direction turning by 2 a frame), then straight right. */
void story_1_goon_run_off(struct object *object)
{
	uint8_t action_step = 0;
	uint16_t heading = 0;
	uint8_t action_step_2 = 0, old_heading = 0, type = 0;

	action_step_2 = object->action_step;
	old_heading = action_step_2;
	action_step = old_heading + 2u;
	object->action_step = action_step;
	if ((uint8_t)(old_heading + 2u) < old_heading)
	{
		object->x_speed = 0x200;
		object->y_speed = 0;
		type = object->type;
		object->type = type + 1u;
		return;
	}
	heading = ((uint32_t)action_step << 8) | 0x20u;
	vector_set_speed_by_direction(object, heading);
}

/* A goon's script has ended: nothing more. */
void story_1_goon_gone(void)
{
}

/* The story's text (4F80): runs its step. */
void story_1_text(void)
{
	struct object *text_object = NULL;

	text_object = OBJECT_NUMBER(14);
	switch ((int8_t)(uint8_t)((uint32_t)OBJECT_NUMBER(14)->type << 1))
	{
	case 0:
		story_1_text_appears();
		return;
	case 2:
		story_1_text_sound(text_object);
		return;
	case 4:
		story_1_text_goes(text_object);
		return;
	case 6:
		story_1_text_gone();
		return;
	}
}

/* Puts in a text (kind 0E animation 28) for 20 frames. */
void story_1_text_appears(void)
{
	uint16_t record = 0;
	struct object *object = NULL;
	uint8_t type = 0;

	record = story_1_text_start_ADDRESS;
	object = story_put_object(record);
	object->action = 0x20u;
	type = object->type;
	object->type = type + 1u;
}

/* Sets its field 06 bit 6; after 20 frames queues sound 5900. */
void story_1_text_sound(struct object *object)
{
	uint16_t command = 0;
	uint8_t animation_flags = 0, action = 0, type = 0;

	animation_flags = object->animation_flags;
	object->animation_flags = animation_flags | 0x40u;
	action = object->action;
	object->action = action - 1u;
	if (action != 1u)
		return;
	command = 0x5900u;
	vector_queue_sound(command);
	type = object->type;
	object->type = type + 1u;
}

/* The text is gone at its animation's end. */
void story_1_text_goes(struct object *object)
{
	uint8_t animation_flags = 0, type = 0;

	animation_flags = object->animation_flags;
	if ((animation_flags & 1u) != 0u)
	{
		object->flags = 0u;
		type = object->type;
		object->type = type + 1u;
	}
}

/* The text's script has ended: nothing more. */
void story_1_text_gone(void)
{
}

/* What Smithers lets go of (4D40), while it is there: runs its step. */
void story_1_dropped_object(void)
{
	struct object *object = NULL;
	uint8_t type = 0;

	object = OBJECT_NUMBER(8);
	if (OBJECT_NUMBER(8)->flags == 0u)
		return;
	type = object->type;
	switch ((int8_t)(uint8_t)((uint32_t)type << 1))
	{
	case 0:
		story_1_dropped_object_fall(object);
		return;
	case 2:
		story_1_dropped_object_gone(object);
		return;
	}
}

/* Falls with gravity; landing, crashes (animation 8A, sound 6F00). */
void story_1_dropped_object_fall(struct object *object)
{
	uint32_t landed = 0;
	uint16_t command = 0;
	uint8_t type = 0;

	landed = vector_apply_gravity(object);
	if (landed == 0u)
		return;
	command = 0x6F00u;
	vector_queue_sound(command);
	object->animation = 0x8Au;
	type = object->type;
	object->type = type + 1u;
}

/* Gone at its animation's end. */
void story_1_dropped_object_gone(struct object *object)
{
	uint8_t animation_flags = 0;

	animation_flags = object->animation_flags;
	if ((animation_flags & 1u) != 0u)
		object->flags = 0u;
}

/* Puts in an object from a story record at U: its address, kind, animation, x, y and z; leaves it in X. */
struct object *story_put_object(uint16_t record)
{
	struct object *object = NULL;
	uint16_t object_at = 0, kind_at = 0, animation_at = 0, x_at = 0, placed_x = 0, y_at = 0, placed_y = 0, placed_z = 0;

	object_at = record;
	object = OBJECT(STORY_OBJECT_START(object_at)->object);
	object->animation_flags = 0x80u;
	object->flags = 0x80u;
	kind_at = object_at + 2u;
	object->kind = STORY_OBJECT_START(kind_at - 0x2u)->kind;
	animation_at = kind_at + 1u;
	object->animation = STORY_OBJECT_START(animation_at - 0x3u)->animation | 0x80u;
	x_at = animation_at + 1u;
	placed_x = STORY_OBJECT_START(x_at - 0x4u)->x;
	object->x = placed_x;
	y_at = x_at + 2u;
	placed_y = STORY_OBJECT_START(y_at - 0x6u)->y;
	object->y = placed_y;
	placed_z = STORY_OBJECT_START(y_at - 0x6u)->z;
	object->z = placed_z;
	return object;
}
