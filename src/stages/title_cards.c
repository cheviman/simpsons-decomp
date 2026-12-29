/**
 *    Name:        stages/title_cards.c
 *    Description: the stages' title cards
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* A stage step's first substep: the title card of the scene's stage, or none for the stories' scenes,
   the cemetery and the attract's demo. */
void stage_title_card(uint16_t controls_port)
{
	ram.gauges_shown = 0u;
	if (ram.in_attract != 0u)
	{
		start_player_colour_cycles(controls_port);
		ram.step_subphase = 0u;
		ram.step_phase++;
		return;
	}
	switch ((int8_t)(uint8_t)((uint32_t)ram.scene << 1))
	{
	case 0:
		stage_1_title_card(controls_port);
		return;
	case 2:
		stage_2_title_card(controls_port);
		return;
	case 4:
	case 8:
	case 14:
	case 20:
		title_card_none(controls_port);
		return;
	case 6:
		stage_3_title_card(controls_port);
		return;
	case 10:
		stage_4_title_card(controls_port);
		return;
	case 12:
		stage_5_title_card(controls_port);
		return;
	case 16:
		stage_6_title_card(controls_port);
		return;
	case 18:
		stage_7_title_card(controls_port);
		return;
	case 22:
		stage_8_title_card(controls_port);
		return;
	}
}

/* The bank's entry for the steps without a title card: starts the players' colour cycles. */
void stage_start_colour_cycles(uint16_t palette_job)
{
	start_player_colour_cycles(palette_job);
}

/* No title card: starts the players' colour cycles and ends the substep. */
void title_card_none(uint16_t palette_job)
{
	start_player_colour_cycles(palette_job);
	ram.step_subphase = 0u;
	ram.step_phase++;
}

/* Stage 1's title card for C0 frames, or until a player presses a button after 40: runs its step
   (title_card_step). */
void stage_1_title_card(uint16_t controls_port)
{
	uint32_t skipped = 0;
	uint16_t wait = 0;

	ram.step_subphase++;
	if (ram.step_subphase == 0xC0u)
	{
		title_card_end(controls_port);
		return;
	}
	wait = 0x4000u;
	skipped = vector_check_skip(wait);
	if (skipped)
	{
		title_card_end(controls_port);
		return;
	}
	switch ((int8_t)(uint8_t)((uint32_t)ram.title_card_step << 1))
	{
	case 0:
		stage_1_title_sound();
		return;
	case 2:
		stage_1_title_show(controls_port);
		return;
	case 4:
		title_card_count_frames();
		return;
	}
}

/* Stage 1's card, step 0: queues sound 5400 and readies the screen. */
void stage_1_title_sound(void)
{
	uint16_t command = 0;

	command = 0x5400u;
	vector_queue_sound(command);
	title_card_ready_screen();
}

/* Stage 8's card, step 0: queues sound 5800 and readies the screen. */
void stage_8_title_sound(void)
{
	uint16_t command = 0;

	command = 0x5800u;
	vector_queue_sound(command);
	title_card_ready_screen();
}

/* Stage 7's card, step 0: queues sound 5700 and readies the screen. */
void stage_7_title_sound(void)
{
	uint16_t command = 0;

	command = 0x5700u;
	vector_queue_sound(command);
	title_card_ready_screen();
}

/* Queues sound 5600 (stage 5's card) and readies the screen. */
void stage_5_title_sound(void)
{
	uint16_t command = 0;

	command = 0x5600u;
	vector_queue_sound(command);
	title_card_ready_screen();
}

/* Stage 6's card, step 0: queues sound 3003 and readies the screen. */
void stage_6_title_sound(void)
{
	uint16_t command = 0;

	command = 0x3003u;
	vector_queue_sound(command);
	title_card_ready_screen();
}

/* Puts the layers and the camera at x FFF0, y 0, queues job 1 (counted in direct page 5D, which the next
   step waits for) and goes on. */
void title_card_ready_screen(void)
{
	uint16_t job = 0, scroll_x = 0, scroll_y = 0;

	scroll_x = 0xFFF0u;
	vector_set_scroll_x(scroll_x);
	scroll_y = 0u;
	vector_set_scroll_y(scroll_y);
	job = 1u;
	vector_queue_job(job);
	ram.title_card_step++;
}

/* Stage 1's card, step 1: once the screen job is done, sets up the card's screen, prints "STAGE 1 /
   DOWNTOWN SPRINGFIELD" and puts in its picture (sliding left) and the card's object of kind 0F (4DA0). */
void stage_1_title_show(uint16_t palette_job)
{
	uint16_t colour = 0, record_number = 0, text = 0;
	struct object *object = NULL;

	if (ram.layer_clear_pending != 0u)
		return;
	title_card_load_palettes(palette_job);
	title_card_set_up_screen();
	text = stage_1_title_text_ADDRESS;
	colour = 0u;
	vector_print_text(text, colour);
	record_number = 0u;
	object = title_card_put_picture(record_number);
	object->x_speed = -0x200;
	record_number = 0x900u;
	object = title_card_put_picture(record_number);
	object->attributes = 0u;
	ram.title_card_step++;
}

/* Stage 3's card, step 2: queues sound 5500 at its picture's animation event, then counts the card's
   frames (title_card_count_frames). */
void stage_3_title_picture_sound(void)
{
	uint16_t command = 0;

	if ((OBJECT_NUMBER(8)->animation_flags & 2u) == 0u)
	{
		title_card_count_frames();
		return;
	}
	command = 0x5500u;
	vector_queue_sound(command);
	title_card_count_frames();
}

/* Stage 4's card, step 2: queues sound 2C02 at its picture's animation event, then counts the card's
   frames (title_card_count_frames). */
void stage_4_title_picture_sound(void)
{
	uint16_t command = 0;

	if ((OBJECT_NUMBER(8)->animation_flags & 2u) == 0u)
	{
		title_card_count_frames();
		return;
	}
	command = 0x2C02u;
	vector_queue_sound(command);
	title_card_count_frames();
}

/* Stage 2's card, step 2: queues sound 0F00 at its picture's animation event, then counts the card's
   frames (title_card_count_frames). */
void stage_2_title_picture_sound(void)
{
	uint16_t command = 0;

	if ((OBJECT_NUMBER(8)->animation_flags & 2u) == 0u)
	{
		title_card_count_frames();
		return;
	}
	command = 0xF00u;
	vector_queue_sound(command);
	title_card_count_frames();
}

/* The cards' last step: sets the layers' priorities and counts the frames in the 4DA0 object's field 28
   in its field 28: past 40 sets its field 06 bit 6, at A0 queues sound 0700. */
void title_card_count_frames(void)
{
	uint8_t action = 0;
	uint16_t command = 0;
	struct object *object = NULL;
	uint8_t action_2 = 0, action_3 = 0, action_4 = 0, animation_flags = 0;

	io_write8(colour_bases_back_sprites_fixed, 0x13u);
	io_write8(colour_bases_layers_a_b, 0x2Cu);
	object = OBJECT_NUMBER(9);
	action = OBJECT_NUMBER(9)->action;
	if (action <= 0x40u)
	{
		action_2 = object->action;
		object->action = action_2 + 1u;
		return;
	}
	if (action == 0xA0u)
	{
		action_3 = object->action;
		object->action = action_3 + 1u;
		command = 0x700u;
		vector_queue_sound(command);
		return;
	}
	if (action >= 0xA0u)
		return;
	action_4 = object->action;
	object->action = action_4 + 1u;
	animation_flags = object->animation_flags;
	object->animation_flags = animation_flags | 0x40u;
}

/* Stage 2's title card for C0 frames, or until a player presses a button after 40: runs its step. */
void stage_2_title_card(uint16_t controls_port)
{
	uint32_t skipped = 0;
	uint16_t wait = 0;

	ram.step_subphase++;
	if (ram.step_subphase == 0xC0u)
	{
		title_card_end(controls_port);
		return;
	}
	wait = 0x4000u;
	skipped = vector_check_skip(wait);
	if (skipped)
	{
		title_card_end(controls_port);
		return;
	}
	switch ((int8_t)(uint8_t)((uint32_t)ram.title_card_step << 1))
	{
	case 0:
		title_card_ready_screen();
		return;
	case 2:
		stage_2_title_show(controls_port);
		return;
	case 4:
		stage_2_title_picture_sound();
		return;
	}
}

/* Stage 2's card, step 1: sets up the card's screen, prints "STAGE 2 / KRUSTYLAND" and puts in its
   picture and the card's object of kind 0F (4DA0). */
void stage_2_title_show(uint16_t palette_job)
{
	uint16_t colour = 0, record_number = 0, text = 0;
	struct object *object = NULL;

	if (ram.layer_clear_pending != 0u)
		return;
	title_card_load_palettes(palette_job);
	title_card_set_up_screen();
	text = stage_2_title_text_ADDRESS;
	colour = 0u;
	vector_print_text(text, colour);
	record_number = 0x100u;
	title_card_put_picture(record_number);
	record_number = 0x900u;
	object = title_card_put_picture(record_number);
	object->attributes = 0u;
	ram.title_card_step++;
}

/* Stage 3's title card for C0 frames, or until a player presses a button after 40: runs its step. */
void stage_3_title_card(uint16_t controls_port)
{
	uint32_t skipped = 0;
	uint16_t wait = 0;

	ram.step_subphase++;
	if (ram.step_subphase == 0xC0u)
	{
		title_card_end(controls_port);
		return;
	}
	wait = 0x4000u;
	skipped = vector_check_skip(wait);
	if (skipped)
	{
		title_card_end(controls_port);
		return;
	}
	switch ((int8_t)(uint8_t)((uint32_t)ram.title_card_step << 1))
	{
	case 0:
		stage_3_title_ready_screen();
		return;
	case 2:
		stage_3_title_show(controls_port);
		return;
	case 4:
		stage_3_title_picture_sound();
		return;
	}
}

/* Stage 3's card, step 0: readies the screen with layer A's y scroll at 20. */
void stage_3_title_ready_screen(void)
{
	title_card_ready_screen();
	ram.layer_a_scroll_y = 0x20u;
}

/* Stage 3's card, step 1: sets up the card's screen over the forest's area 1 (scene 86) drawn on layer
   A, prints "STAGE 3 / SPRINGFIELD / DISCOUNT CEMETERY" and puts in its picture and the card's object of
   kind 0F (4DA0). */
void stage_3_title_show(uint16_t palette_job)
{
	uint16_t ignored16 = 0, ignored16_2 = 0, layer_then_picture = 0, record_number = 0, text = 0;
	struct object *object = NULL;

	if (ram.layer_clear_pending != 0u)
		return;
	title_card_load_palettes(palette_job);
	title_card_set_up_screen();
	ram.map_scene = 0x86u;
	ram.map_area = 1u;
	vector_set_layer_modes();
	layer_then_picture = 0x2Cu;
	vector_draw_layer_strips(layer_then_picture, &ignored16, &ignored16_2);
	text = stage_3_title_text_ADDRESS;
	vector_print_text(text, layer_then_picture);
	layer_then_picture |= 0x200u;
	title_card_put_picture(layer_then_picture);
	record_number = (layer_then_picture & 0xFFu) | 0x900u;
	object = title_card_put_picture(record_number);
	object->attributes = 0u;
	ram.title_card_step++;
}

/* Stage 4's title card for C0 frames, or until a player presses a button after 40: runs its step. */
void stage_4_title_card(uint16_t controls_port)
{
	uint32_t skipped = 0;
	uint16_t wait = 0;

	ram.step_subphase++;
	if (ram.step_subphase == 0xC0u)
	{
		title_card_end(controls_port);
		return;
	}
	wait = 0x4000u;
	skipped = vector_check_skip(wait);
	if (skipped)
	{
		title_card_end(controls_port);
		return;
	}
	switch ((int8_t)(uint8_t)((uint32_t)ram.title_card_step << 1))
	{
	case 0:
		title_card_ready_screen();
		return;
	case 2:
		stage_4_title_show(controls_port);
		return;
	case 4:
		stage_4_title_picture_sound();
		return;
	}
}

/* Stage 4's card, step 1: sets up the card's screen, prints "STAGE 4 / MOE'S TAVERN" and puts in its
   picture and the card's object of kind 0F (4DA0). */
void stage_4_title_show(uint16_t palette_job)
{
	uint16_t colour = 0, record_number = 0, text = 0;
	struct object *object = NULL;

	if (ram.layer_clear_pending != 0u)
		return;
	title_card_load_palettes(palette_job);
	title_card_set_up_screen();
	text = stage_4_title_text_ADDRESS;
	colour = 0u;
	vector_print_text(text, colour);
	record_number = 0x300u;
	title_card_put_picture(record_number);
	record_number = 0x900u;
	object = title_card_put_picture(record_number);
	object->attributes = 0u;
	ram.title_card_step++;
}

/* Stage 5's title card for C0 frames, or until a player presses a button after 40: runs its step. */
void stage_5_title_card(uint16_t controls_port)
{
	uint32_t skipped = 0;
	uint16_t wait = 0;

	ram.step_subphase++;
	if (ram.step_subphase == 0xC0u)
	{
		title_card_end(controls_port);
		return;
	}
	wait = 0x4000u;
	skipped = vector_check_skip(wait);
	if (skipped)
	{
		title_card_end(controls_port);
		return;
	}
	switch ((int8_t)(uint8_t)((uint32_t)ram.title_card_step << 1))
	{
	case 0:
		stage_5_title_ready_screen();
		return;
	case 2:
		stage_5_title_show(controls_port);
		return;
	case 4:
		title_card_count_frames();
		return;
	}
}

/* Stage 5's card, step 0: queues its sound and readies the screen with layer A's y scroll at 28. */
void stage_5_title_ready_screen(void)
{
	stage_5_title_sound();
	ram.layer_a_scroll_y = 0x28u;
}

/* Stage 5's card, step 1: sets up the card's screen over the gorge (scene 89, area 2's tiles, area 4
   drawn on layer A), prints "STAGE 5 / SPRINGFIELD BUTTE" and puts in its picture and the card's object
   of kind 0F (4DA0). */
void stage_5_title_show(uint16_t palette_job)
{
	uint16_t ignored16 = 0, ignored16_2 = 0, layer_then_picture = 0, record_number = 0, text = 0;
	struct object *object = NULL;

	if (ram.layer_clear_pending != 0u)
		return;
	title_card_load_palettes(palette_job);
	title_card_set_up_screen();
	ram.map_scene = 0x89u;
	ram.map_area = 2u;
	vector_set_layer_modes();
	ram.map_area = 4u;
	layer_then_picture = 0x2Cu;
	vector_draw_layer_strips(layer_then_picture, &ignored16, &ignored16_2);
	text = stage_5_title_text_ADDRESS;
	vector_print_text(text, layer_then_picture);
	layer_then_picture |= 0x400u;
	title_card_put_picture(layer_then_picture);
	record_number = (layer_then_picture & 0xFFu) | 0x900u;
	object = title_card_put_picture(record_number);
	object->attributes = 0u;
	ram.title_card_step++;
}

/* Stage 6's title card for C0 frames, or until a player presses a button after 40: runs its step. */
void stage_6_title_card(uint16_t controls_port)
{
	uint32_t skipped = 0;
	uint16_t wait = 0;

	ram.step_subphase++;
	if (ram.step_subphase == 0xC0u)
	{
		title_card_end(controls_port);
		return;
	}
	wait = 0x4000u;
	skipped = vector_check_skip(wait);
	if (skipped)
	{
		title_card_end(controls_port);
		return;
	}
	switch ((int8_t)(uint8_t)((uint32_t)ram.title_card_step << 1))
	{
	case 0:
		stage_6_title_sound();
		return;
	case 2:
		stage_6_title_show(controls_port);
		return;
	case 4:
		title_card_count_frames();
		return;
	}
}

/* Stage 6's card, step 1: sets up the card's screen, prints "STAGE 6 / DREAMLAND" and puts in its
   picture and the card's object of kind 0F (4DA0). */
void stage_6_title_show(uint16_t palette_job)
{
	uint16_t colour = 0, record_number = 0, text = 0;
	struct object *object = NULL;

	if (ram.layer_clear_pending != 0u)
		return;
	title_card_load_palettes(palette_job);
	title_card_set_up_screen();
	text = stage_6_title_text_ADDRESS;
	colour = 0u;
	vector_print_text(text, colour);
	record_number = 0x500u;
	title_card_put_picture(record_number);
	record_number = 0x900u;
	object = title_card_put_picture(record_number);
	object->attributes = 0u;
	ram.title_card_step++;
}

/* Stage 7's title card for C0 frames, or until a player presses a button after 40: runs its step. */
void stage_7_title_card(uint16_t controls_port)
{
	uint32_t skipped = 0;
	uint16_t wait = 0;

	ram.step_subphase++;
	if (ram.step_subphase == 0xC0u)
	{
		title_card_end(controls_port);
		return;
	}
	wait = 0x4000u;
	skipped = vector_check_skip(wait);
	if (skipped)
	{
		title_card_end(controls_port);
		return;
	}
	switch ((int8_t)(uint8_t)((uint32_t)ram.title_card_step << 1))
	{
	case 0:
		stage_7_title_sound();
		return;
	case 2:
		stage_7_title_show(controls_port);
		return;
	case 4:
		stage_7_title_second_picture();
		return;
	case 6:
		title_card_count_frames();
		return;
	}
}

/* Stage 7's card, step 1: sets up the card's screen, prints "STAGE 7 / CHANNEL 6" and puts in its first
   picture (sliding left and up) and the card's object of kind 0F (4DA0). */
void stage_7_title_show(uint16_t palette_job)
{
	uint16_t colour = 0, record_number = 0, text = 0;
	struct object *object = NULL;

	title_card_load_palettes(palette_job);
	title_card_set_up_screen();
	text = stage_7_title_text_ADDRESS;
	colour = 0u;
	vector_print_text(text, colour);
	record_number = 0x600u;
	object = title_card_put_picture(record_number);
	object->y = 0x82u;
	object->x_speed = -0x100;
	object->z_speed = 0x100;
	record_number = 0x900u;
	object = title_card_put_picture(record_number);
	object->attributes = 0u;
	ram.step_countdown = 0x80u;
	ram.title_card_step++;
}

/* Stage 7's card, step 2: stops its first picture at x E0 and 46 high; after 80 frames puts in the
   second picture. */
void stage_7_title_second_picture(void)
{
	uint8_t z_low = 0;
	uint16_t record_number = 0;
	struct object *object = NULL, *object_2 = NULL;
	uint8_t picture_wait = 0;
	uint16_t picture_x = 0, z = 0;

	OBJECT_NUMBER(9)->animation_flags |= 0x40u;
	io_write8(colour_bases_back_sprites_fixed, 0x13u);
	io_write8(colour_bases_layers_a_b, 0x2Cu);
	object = OBJECT_NUMBER(8);
	picture_x = OBJECT_NUMBER(8)->x;
	if (picture_x == 0xE0u)
		object->x_speed = 0;
	z = object->z;
	z_low = (uint8_t)z;
	if ((uint16_t)(((uint32_t)(z >> 8) << 8) | (z_low & 0xFFu)) == 0x46u)
	{
		z_low = 0u;
		object->z_speed = 0;
	}
	picture_wait = ram.step_countdown;
	ram.step_countdown = picture_wait - 1u;
	if (picture_wait != 1u)
	{
		title_card_count_frames();
		return;
	}
	record_number = (z_low & 0xFFu) | 0x700u;
	object_2 = title_card_put_picture(record_number);
	object_2->y = 0x82u;
	ram.title_card_step++;
	title_card_count_frames();
}

/* Stage 8's title card for C0 frames, or until a player presses a button after 40: runs its step. */
void stage_8_title_card(uint16_t controls_port)
{
	uint32_t skipped = 0;
	uint16_t wait = 0;

	ram.step_subphase++;
	if (ram.step_subphase == 0xC0u)
	{
		title_card_end(controls_port);
		return;
	}
	wait = 0x4000u;
	skipped = vector_check_skip(wait);
	if (skipped)
	{
		title_card_end(controls_port);
		return;
	}
	switch ((int8_t)(uint8_t)((uint32_t)ram.title_card_step << 1))
	{
	case 0:
		stage_8_title_sound();
		return;
	case 2:
		stage_8_title_show(controls_port);
		return;
	case 4:
		title_card_count_frames();
		return;
	}
}

/* Stage 8's card, step 1: sets up the card's screen, prints "STAGE 8 / SPRINGFIELD / NUCLEAR POWER
   PLANT" and puts in its picture and the card's object of kind 0F (4DA0). */
void stage_8_title_show(uint16_t palette_job)
{
	uint16_t colour = 0, record_number = 0, text = 0;
	struct object *object = NULL;

	title_card_load_palettes(palette_job);
	title_card_set_up_screen();
	text = stage_8_title_text_ADDRESS;
	colour = 0u;
	vector_print_text(text, colour);
	record_number = 0x800u;
	title_card_put_picture(record_number);
	record_number = 0x900u;
	object = title_card_put_picture(record_number);
	object->attributes = 0u;
	ram.title_card_step++;
}

/* The card's end: stops the sound, loads palette sets 0880, clears the screen's layers and all the
   objects, and ends the substep. */
void title_card_end(uint16_t controls_port)
{
	uint16_t command = 0, ignored16 = 0, ignored16_2 = 0, ignored16_3 = 0, request = 0;

	command = 0u;
	vector_queue_sound(command);
	ram.palette_request_kind = 1u;
	request = 0x880u;
	vector_palette_request(controls_port, request);
	vector_clear_text_layer(&ignored16, &ignored16_2);
	vector_clear_layer_a();
	vector_clear_objects(&ignored16, &ignored16_3);
	ram.step_subphase = 0u;
	ram.step_phase++;
}

/* Puts in record A of stage_title_placements (0-8 a stage's picture at 4D40, kind C2 with the stage's
   animation; 9 an object of kind 0F, animation 1F, at 4DA0) and leaves its object in Y. */
struct object *title_card_put_picture(uint16_t record_number)
{
	uint32_t shifted_bit = 0;
	uint8_t offset_high = 0, offset_low = 0;
	struct object *object = NULL;
	uint16_t exchanged = 0, placement_record = 0, kind_at = 0, kind = 0, x_at = 0, placement_x = 0, z = 0;
	uint32_t kind_halfword = 0;

	offset_high = (uint8_t)(record_number >> 8);
	exchanged = offset_high | 0x1000u;
	offset_low = (uint8_t)exchanged;
	shifted_bit = (int8_t)offset_low < 0;
	offset_low = (uint32_t)offset_low << 1;
	offset_high = (uint8_t)(((uint32_t)(uint8_t)((uint32_t)offset_high << 8) << 1) | shifted_bit);
	shifted_bit = (int8_t)offset_low < 0;
	offset_low = (uint32_t)offset_low << 1;
	offset_high = (uint8_t)(((uint32_t)offset_high << 1) | shifted_bit);
	shifted_bit = (int8_t)offset_low < 0;
	placement_record = stage_title_placements_ADDRESS + (((((uint32_t)offset_high << 1) | shifted_bit) << 8) | (uint8_t)((uint32_t)offset_low << 1));
	object = OBJECT(PLACEMENT(placement_record)->object);
	object->flags = 0x80u;
	kind_at = placement_record + 2u;
	kind = PLACEMENT(kind_at - 0x2u)->kind;
	kind_halfword = ((uint32_t)(kind >> 8) << 8) | (uint8_t)(kind | 0x80u);
	object->kind = (uint8_t)(kind_halfword >> 8u);
	object->animation = (uint8_t)kind_halfword;
	x_at = kind_at + 2u;
	placement_x = PLACEMENT(x_at - 0x4u)->x;
	object->x = placement_x;
	object->y = 0x80u;
	z = PLACEMENT(x_at - 0x4u)->z;
	object->z = z;
	object->attributes = 0x20u;
	return object;
}

/* Clears the text layer, takes scene 2's area 0 (its tile banks) and draws it on layer B, with the
   card's layer priorities. */
void title_card_set_up_screen(void)
{
	uint16_t ignored16 = 0, ignored16_2 = 0, ignored16_3 = 0, layer_and_columns = 0;

	vector_clear_text_layer(&ignored16, &ignored16_2);
	ram.map_scene = 2u;
	ram.map_area = 0u;
	vector_set_layer_modes();
	io_write8(colour_bases_back_sprites_fixed, 0x3Fu);
	io_write8(colour_bases_layers_a_b, 0x36u);
	layer_and_columns = 0x12Cu;
	vector_draw_layer_strips(layer_and_columns, &ignored16, &ignored16_3);
}

/* Loads palette sets 0F0C and starts the players' colour cycles. */
void title_card_load_palettes(uint16_t palette_job)
{
	uint16_t request = 0;

	ram.palette_request_kind = 1u;
	request = 0xF0Cu;
	palette_job = vector_palette_request(palette_job, request);
	start_player_colour_cycles(palette_job);
}

/* Starts palette effects 7-10, which cycle colour 5 of each player's sprite palette (32-35) through
   white and pinks. */
void start_player_colour_cycles(uint16_t palette_job)
{
	uint16_t request = 0;

	ram.palette_request_kind = 2u;
	request = 7u;
	palette_job = vector_palette_request(palette_job, request);
	ram.palette_request_kind = 2u;
	request = 8u;
	palette_job = vector_palette_request(palette_job, request);
	ram.palette_request_kind = 2u;
	request = 9u;
	palette_job = vector_palette_request(palette_job, request);
	ram.palette_request_kind = 2u;
	request = 0xAu;
	vector_palette_request(palette_job, request);
}
