/**
 *    Name:        stages/title_cards.c
 *    Description: the stages' title cards
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* A stage step's first substep: the title card of the scene's stage, or none for the stories' scenes,
   the cemetery and the attract's demo. */
void stage_title_card(void)
{
	ram.gauges_shown = 0u;
	if (ram.in_attract != 0u)
	{
		start_player_colour_cycles();
		ram.step_subphase = 0u;
		ram.step_phase++;
		return;
	}
	switch (ram.scene & 0x7Fu)
	{
	case SCENE_STAGE_1:
		stage_1_title_card();
		return;
	case SCENE_STAGE_2:
		stage_2_title_card();
		return;
	case 2:
	case SCENE_CEMETERY:
	case 7:
	case 0xA:
		title_card_none();
		return;
	case SCENE_FOREST:
		stage_3_title_card();
		return;
	case SCENE_STAGE_4:
		stage_4_title_card();
		return;
	case SCENE_STAGE_5:
		stage_5_title_card();
		return;
	case SCENE_STAGE_6:
		stage_6_title_card();
		return;
	case SCENE_STAGE_7:
		stage_7_title_card();
		return;
	case SCENE_STAGE_8:
		stage_8_title_card();
		return;
	}
}

/* The bank's entry for the steps without a title card: starts the players' colour cycles. */
void stage_start_colour_cycles(void)
{
	start_player_colour_cycles();
}

/* No title card: starts the players' colour cycles and ends the substep. */
void title_card_none(void)
{
	start_player_colour_cycles();
	ram.step_subphase = 0u;
	ram.step_phase++;
}

/* Shows stage 1's title card for 192 frames, or until a player presses a button after 64, running the
   step given by title_card_step. */
void stage_1_title_card(void)
{
	if (++ram.step_subphase == 0xC0u)
	{
		title_card_end();
		return;
	}
	if (vector_check_skip(0x40u))
	{
		title_card_end();
		return;
	}
	switch (ram.title_card_step & 0x7Fu)
	{
	case STAGE_1_TITLE_SOUND:
		stage_1_title_sound();
		return;
	case STAGE_1_TITLE_SHOW:
		stage_1_title_show();
		return;
	case TITLE_CARD_COUNT_FRAMES:
		title_card_count_frames();
		return;
	}
}

/* First step of stage 1's title card: queues its sound and readies the screen. */
void stage_1_title_sound(void)
{
	vector_queue_sound(SOUND_STAGE_1_CARD);
	title_card_ready_screen();
}

/* First step of stage 8's title card: queues its sound and readies the screen. */
void stage_8_title_sound(void)
{
	vector_queue_sound(SOUND_STAGE_8_CARD);
	title_card_ready_screen();
}

/* First step of stage 7's title card: queues its sound and readies the screen. */
void stage_7_title_sound(void)
{
	vector_queue_sound(SOUND_STAGE_7_CARD);
	title_card_ready_screen();
}

/* Queues stage 5's title card sound and readies the screen. */
void stage_5_title_sound(void)
{
	vector_queue_sound(SOUND_STAGE_5_CARD);
	title_card_ready_screen();
}

/* First step of stage 6's title card: queues its sound and readies the screen. */
void stage_6_title_sound(void)
{
	vector_queue_sound(SOUND_STAGE_6_CARD);
	title_card_ready_screen();
}

/* Puts the layers and camera at x -16, y 0, queues the screen job that the next step waits for, and
   moves to the next title card step. */
void title_card_ready_screen(void)
{
	vector_set_scroll_x(0xFFF0u);
	vector_set_scroll_y(0u);
	vector_queue_job(1u);
	ram.title_card_step++;
}

/* Once the screen is cleared, sets up stage 1's card, prints "STAGE 1 / DOWNTOWN SPRINGFIELD" and puts
   in its picture, sliding left, and the card's own object. */
void stage_1_title_show(void)
{
	struct object *object = NULL;

	if (ram.layer_clear_pending != 0u)
		return;
	title_card_load_palettes();
	title_card_set_up_screen();
	vector_print_text(stage_1_title_text, 0u);
	object = title_card_put_picture(0u);
	object->x_speed = -0x200;
	object = title_card_put_picture(9u);
	object->attributes = 0u;
	ram.title_card_step++;
}

/* Queues stage 3's card sound at its picture's animation event, and counts the card's frames
   (title_card_count_frames). */
void stage_3_title_picture_sound(void)
{
	if ((OBJECT_NUMBER(8)->animation_flags & ANIMATION_MARK) == 0u)
	{
		title_card_count_frames();
		return;
	}
	vector_queue_sound(SOUND_STAGE_3_CARD);
	title_card_count_frames();
}

/* Queues stage 4's card sound at its picture's animation event, and counts the card's frames
   (title_card_count_frames). */
void stage_4_title_picture_sound(void)
{
	if ((OBJECT_NUMBER(8)->animation_flags & ANIMATION_MARK) == 0u)
	{
		title_card_count_frames();
		return;
	}
	vector_queue_sound(SOUND_STAGE_4_CARD);
	title_card_count_frames();
}

/* Queues stage 2's card sound at its picture's animation event, and counts the card's frames
   (title_card_count_frames). */
void stage_2_title_picture_sound(void)
{
	if ((OBJECT_NUMBER(8)->animation_flags & ANIMATION_MARK) == 0u)
	{
		title_card_count_frames();
		return;
	}
	vector_queue_sound(SOUND_SAXOPHONE_VOLLEY);
	title_card_count_frames();
}

/* The cards' last step: shows the screen and counts frames in the card object's action; after 64 flags
   its animation, and at 160 queues a sound. */
void title_card_count_frames(void)
{
	uint8_t action = 0;
	struct object *object = NULL;

	show_screen();
	object = OBJECT_NUMBER(9);
	action = OBJECT_NUMBER(9)->action;
	if (action <= 0x40u)
	{
		object->action++;
		return;
	}
	if (action == 0xA0u)
	{
		object->action++;
		vector_queue_sound(SOUND_WAVE_OUT);
		return;
	}
	if (action >= 0xA0u)
		return;
	object->action++;
	object->animation_flags |= ANIMATION_HELD;
}

/* Shows stage 2's title card for 192 frames, or until a player presses a button after 64, running its
   current step. */
void stage_2_title_card(void)
{
	if (++ram.step_subphase == 0xC0u)
	{
		title_card_end();
		return;
	}
	if (vector_check_skip(0x40u))
	{
		title_card_end();
		return;
	}
	switch (ram.title_card_step & 0x7Fu)
	{
	case TITLE_CARD_READY_SCREEN:
		title_card_ready_screen();
		return;
	case STAGE_2_TITLE_SHOW:
		stage_2_title_show();
		return;
	case STAGE_2_TITLE_PICTURE_SOUND:
		stage_2_title_picture_sound();
		return;
	}
}

/* Sets up stage 2's card once the screen is cleared, prints "STAGE 2 / KRUSTYLAND" and puts in its
   picture and the card's own object. */
void stage_2_title_show(void)
{
	struct object *object = NULL;

	if (ram.layer_clear_pending != 0u)
		return;
	title_card_load_palettes();
	title_card_set_up_screen();
	vector_print_text(stage_2_title_text, 0u);
	title_card_put_picture(1u);
	object = title_card_put_picture(9u);
	object->attributes = 0u;
	ram.title_card_step++;
}

/* Shows stage 3's title card for 192 frames, or until a player presses a button after 64, running its
   current step. */
void stage_3_title_card(void)
{
	if (++ram.step_subphase == 0xC0u)
	{
		title_card_end();
		return;
	}
	if (vector_check_skip(0x40u))
	{
		title_card_end();
		return;
	}
	switch (ram.title_card_step & 0x7Fu)
	{
	case STAGE_3_TITLE_READY_SCREEN:
		stage_3_title_ready_screen();
		return;
	case STAGE_3_TITLE_SHOW:
		stage_3_title_show();
		return;
	case STAGE_3_TITLE_PICTURE_SOUND:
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

/* Sets up stage 3's card over the forest drawn on layer A, prints "STAGE 3 / SPRINGFIELD / DISCOUNT
   CEMETERY" and puts in its picture and the card's own object. */
void stage_3_title_show(void)
{
	struct object *object = NULL;

	if (ram.layer_clear_pending != 0u)
		return;
	title_card_load_palettes();
	title_card_set_up_screen();
	ram.map_scene = MAP_FOREST;
	ram.map_area = 1u;
	vector_set_layer_modes();
	vector_draw_layer_strips(0u, 0x2Cu);
	vector_print_text(stage_3_title_text, 0u);
	title_card_put_picture(2u);
	object = title_card_put_picture(9u);
	object->attributes = 0u;
	ram.title_card_step++;
}

/* Shows stage 4's title card for 192 frames, or until a player presses a button after 64, running its
   current step. */
void stage_4_title_card(void)
{
	if (++ram.step_subphase == 0xC0u)
	{
		title_card_end();
		return;
	}
	if (vector_check_skip(0x40u))
	{
		title_card_end();
		return;
	}
	switch (ram.title_card_step & 0x7Fu)
	{
	case TITLE_CARD_READY_SCREEN:
		title_card_ready_screen();
		return;
	case STAGE_4_TITLE_SHOW:
		stage_4_title_show();
		return;
	case STAGE_4_TITLE_PICTURE_SOUND:
		stage_4_title_picture_sound();
		return;
	}
}

/* Sets up stage 4's card once the screen is cleared, prints "STAGE 4 / MOE'S TAVERN" and puts in its
   picture and the card's own object. */
void stage_4_title_show(void)
{
	struct object *object = NULL;

	if (ram.layer_clear_pending != 0u)
		return;
	title_card_load_palettes();
	title_card_set_up_screen();
	vector_print_text(stage_4_title_text, 0u);
	title_card_put_picture(3u);
	object = title_card_put_picture(9u);
	object->attributes = 0u;
	ram.title_card_step++;
}

/* Shows stage 5's title card for 192 frames, or until a player presses a button after 64, running its
   current step. */
void stage_5_title_card(void)
{
	if (++ram.step_subphase == 0xC0u)
	{
		title_card_end();
		return;
	}
	if (vector_check_skip(0x40u))
	{
		title_card_end();
		return;
	}
	switch (ram.title_card_step & 0x7Fu)
	{
	case STAGE_5_TITLE_READY_SCREEN:
		stage_5_title_ready_screen();
		return;
	case STAGE_5_TITLE_SHOW:
		stage_5_title_show();
		return;
	case TITLE_CARD_COUNT_FRAMES:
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

/* Sets up stage 5's card over the gorge drawn on layer A, prints "STAGE 5 / SPRINGFIELD BUTTE" and puts
   in its picture and the card's own object. */
void stage_5_title_show(void)
{
	struct object *object = NULL;

	if (ram.layer_clear_pending != 0u)
		return;
	title_card_load_palettes();
	title_card_set_up_screen();
	ram.map_scene = MAP_STAGE_5;
	ram.map_area = 2u;
	vector_set_layer_modes();
	ram.map_area = 4u;
	vector_draw_layer_strips(0u, 0x2Cu);
	vector_print_text(stage_5_title_text, 0u);
	title_card_put_picture(4u);
	object = title_card_put_picture(9u);
	object->attributes = 0u;
	ram.title_card_step++;
}

/* Shows stage 6's title card for 192 frames, or until a player presses a button after 64, running its
   current step. */
void stage_6_title_card(void)
{
	if (++ram.step_subphase == 0xC0u)
	{
		title_card_end();
		return;
	}
	if (vector_check_skip(0x40u))
	{
		title_card_end();
		return;
	}
	switch (ram.title_card_step & 0x7Fu)
	{
	case STAGE_6_TITLE_SOUND:
		stage_6_title_sound();
		return;
	case STAGE_6_TITLE_SHOW:
		stage_6_title_show();
		return;
	case TITLE_CARD_COUNT_FRAMES:
		title_card_count_frames();
		return;
	}
}

/* Sets up stage 6's card once the screen is cleared, prints "STAGE 6 / DREAMLAND" and puts in its
   picture and the card's own object. */
void stage_6_title_show(void)
{
	struct object *object = NULL;

	if (ram.layer_clear_pending != 0u)
		return;
	title_card_load_palettes();
	title_card_set_up_screen();
	vector_print_text(stage_6_title_text, 0u);
	title_card_put_picture(5u);
	object = title_card_put_picture(9u);
	object->attributes = 0u;
	ram.title_card_step++;
}

/* Shows stage 7's title card for 192 frames, or until a player presses a button after 64, running its
   current step. */
void stage_7_title_card(void)
{
	if (++ram.step_subphase == 0xC0u)
	{
		title_card_end();
		return;
	}
	if (vector_check_skip(0x40u))
	{
		title_card_end();
		return;
	}
	switch (ram.title_card_step & 0x7Fu)
	{
	case STAGE_7_TITLE_SOUND:
		stage_7_title_sound();
		return;
	case STAGE_7_TITLE_SHOW:
		stage_7_title_show();
		return;
	case STAGE_7_TITLE_SECOND_PICTURE:
		stage_7_title_second_picture();
		return;
	case STAGE_7_TITLE_CARD_COUNT_FRAMES:
		title_card_count_frames();
		return;
	}
}

/* Sets up stage 7's card, prints "STAGE 7 / CHANNEL 6", puts in its first picture, sliding left and up,
   and the card's own object, and starts a 128-frame wait. */
void stage_7_title_show(void)
{
	struct object *object = NULL;

	title_card_load_palettes();
	title_card_set_up_screen();
	vector_print_text(stage_7_title_text, 0u);
	object = title_card_put_picture(6u);
	object->y = 0x82;
	object->x_speed = -0x100;
	object->z_speed = 0x100;
	object = title_card_put_picture(9u);
	object->attributes = 0u;
	ram.step_countdown = 0x80u;
	ram.title_card_step++;
}

/* Stops stage 7's first card picture at x 224 and height 70 and, when the 128-frame wait ends, puts in
   the second picture. */
void stage_7_title_second_picture(void)
{
	struct object *object = NULL, *object_2 = NULL;

	OBJECT_NUMBER(9)->animation_flags |= ANIMATION_HELD;
	show_screen();
	object = OBJECT_NUMBER(8);
	if (OBJECT_NUMBER(8)->x == 0xE0u)
		object->x_speed = 0;
	if (object->z == 0x46u)
		object->z_speed = 0;
	if (--ram.step_countdown != 0u)
	{
		title_card_count_frames();
		return;
	}
	object_2 = title_card_put_picture(7u);
	object_2->y = 0x82;
	ram.title_card_step++;
	title_card_count_frames();
}

/* Shows stage 8's title card for 192 frames, or until a player presses a button after 64, running its
   current step. */
void stage_8_title_card(void)
{
	if (++ram.step_subphase == 0xC0u)
	{
		title_card_end();
		return;
	}
	if (vector_check_skip(0x40u))
	{
		title_card_end();
		return;
	}
	switch (ram.title_card_step & 0x7Fu)
	{
	case STAGE_8_TITLE_SOUND:
		stage_8_title_sound();
		return;
	case STAGE_8_TITLE_SHOW:
		stage_8_title_show();
		return;
	case TITLE_CARD_COUNT_FRAMES:
		title_card_count_frames();
		return;
	}
}

/* Sets up stage 8's card, prints "STAGE 8 / SPRINGFIELD / NUCLEAR POWER PLANT" and puts in its picture
   and the card's own object. */
void stage_8_title_show(void)
{
	struct object *object = NULL;

	title_card_load_palettes();
	title_card_set_up_screen();
	vector_print_text(stage_8_title_text, 0u);
	title_card_put_picture(8u);
	object = title_card_put_picture(9u);
	object->attributes = 0u;
	ram.title_card_step++;
}

/* Ends a title card: stops the sound, loads the plain palettes, clears the text layer, layer A and all
   the objects, and moves to the next phase. */
void title_card_end(void)
{
	vector_queue_sound(SOUND_STOP);
	ram.palette_request_kind = PALETTE_REQUEST_SETS;
	vector_palette_request(0x880u);
	vector_clear_text_layer();
	vector_clear_layer_a();
	vector_clear_objects();
	ram.step_subphase = 0u;
	ram.step_phase++;
}

/* Puts in entry record_number of stage_title_placements (0 to 8 a stage's picture, 9 the card's own
   object) and returns the object. */
struct object *title_card_put_picture(uint8_t record_number)
{
	struct object *object = NULL;
	const struct placement *placement_record = NULL;

	placement_record = &stage_title_placements[record_number];
	object = OBJECT(placement_record->object);
	object->flags = OBJECT_SHOWN;
	object->kind = placement_record->kind;
	object->animation = placement_record->animation | ANIMATION_RESTART;
	object->x = placement_record->x;
	object->y = 0x80;
	object->z = placement_record->z;
	object->attributes = OBJECT_PRIORITY_2;
	return object;
}

/* Clears the text layer, takes scene 2's area 0 (its tile banks) and draws it on layer B, with the
   card's layer priorities. */
void title_card_set_up_screen(void)
{
	vector_clear_text_layer();
	ram.map_scene = MAP_HIGH_SCORES;
	ram.map_area = 0u;
	vector_set_layer_modes();
	blank_screen();
	vector_draw_layer_strips(1u, 0x2Cu);
}

/* Loads the title card's palettes and starts the players' colour cycles. */
void title_card_load_palettes(void)
{
	ram.palette_request_kind = PALETTE_REQUEST_SETS;
	vector_palette_request(0xF0Cu);
	start_player_colour_cycles();
}

/* Starts palette effects 7-10, which cycle colour 5 of each player's sprite palette (32-35) through
   white and pinks. */
void start_player_colour_cycles(void)
{
	ram.palette_request_kind = PALETTE_REQUEST_EFFECT;
	vector_palette_request(7u);
	ram.palette_request_kind = PALETTE_REQUEST_EFFECT;
	vector_palette_request(8u);
	ram.palette_request_kind = PALETTE_REQUEST_EFFECT;
	vector_palette_request(9u);
	ram.palette_request_kind = PALETTE_REQUEST_EFFECT;
	vector_palette_request(0xAu);
}
