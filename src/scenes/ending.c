/**
 *    Name:        scenes/ending.c
 *    Description: the ending
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Runs the ending by the scene's state: the family, the staff roll and the last fade; after 192 frames a
   player's button skips it. */
void ending(void)
{
	if (vector_check_skip(0xC0u))
	{
		vector_clear_objects();
		ram.scene_running = 0u;
		return;
	}
	ram.gauges_shown = 0u;
	switch (ram.scene_state & 0x7Fu)
	{
	case ENDING_SET_UP:
		ending_set_up();
		return;
	case ENDING_SHOW_FAMILY:
		ending_show_family();
		return;
	case ENDING_ROLL_CREDITS:
		ending_roll_credits();
		return;
	case ENDING_TOSS:
		ending_toss();
		return;
	case ENDING_CATCH:
		ending_catch();
		return;
	case ENDING_FADE_START:
		ending_fade_start();
		return;
	case ENDING_FADE:
		ending_fade();
		return;
	}
}

/* The ending: clears the screen and loads its colours. */
void ending_set_up(void)
{
	vector_queue_job(0u);
	ram.palette_request_kind = PALETTE_REQUEST_SETS;
	vector_palette_request(0xF90u);
	ram.palette_request_kind = PALETTE_REQUEST_EFFECT;
	vector_palette_request(0x3Au);
	vector_set_scroll_x(0xFFF0u);
	vector_set_scroll_y(0u);
	vector_clear_objects();
	vector_clear_sprites();
	reserve_objects_for_sprites(OBJECT_NUMBER(14), 8u);
	ram.staff_roll_line = 0u;
	ram.scene_state++;
}

/* The ending: draws its background and puts the family. */
void ending_show_family(void)
{
	struct object *object = NULL;

	if (ram.layer_clear_pending != 0u)
		return;
	blank_screen();
	ram.map_scene = MAP_ENDING;
	ram.map_area = 0u;
	vector_set_layer_modes();
	vector_draw_layer_strips(0u, 0x26u);
	vector_draw_layer_strips(1u, 0x26u);
	show_screen();
	ending_put_placement(0u);
	object = ending_put_placement(1u);
	object->zoom_x = 0x40u;
	object->zoom_y = 0x40u;
	ram.scene_state++;
}

/* The ending: rolls the staff and moves the family through its animations while the view rises; then the
   next pose. */
void ending_roll_credits(void)
{
	ending_staff_roll();
	ending_family_animations();
	if (ending_scroll_up() == 0u)
		return;
	ending_put_placement(4u);
	ram.scene_state++;
}

/* The ending: runs the staff roll and, on the family's cue, tosses something small up with a sound. */
void ending_toss(void)
{
	struct object *object = NULL;

	ending_staff_roll();
	OBJECT_NUMBER(9)->animation_flags = ANIMATION_HELD;
	if ((OBJECT_NUMBER(8)->animation_flags & ANIMATION_MARK) == 0u)
		return;
	vector_queue_sound(SOUND_RISE);
	object = ending_put_placement(5u);
	object->y -= 2;
	object->x_speed = -0x10;
	object->z_speed = 0x1E0;
	object->zoom_x = 0x40u;
	object->zoom_y = 0x40u;
	ram.scene_state++;
}

/* The ending: the tossed object rises while the family's pose plays out. */
void ending_catch(void)
{
	ending_staff_roll();
	ending_tossed_rise();
	OBJECT_NUMBER(9)->animation_flags = ANIMATION_HELD;
	if ((OBJECT_NUMBER(8)->animation_flags & ANIMATION_ENDED) == 0u)
		return;
	ram.scene_state++;
}

/* The ending: when the tossed object is gone, the family floats away and the colours start to fade. */
void ending_fade_start(void)
{
	OBJECT_NUMBER(9)->animation_flags = ANIMATION_HELD;
	ending_staff_roll();
	if (ending_tossed_rise())
	{
		ram.palette_request_kind = PALETTE_REQUEST_DARKEN;
		vector_palette_request(0x440u);
		ram.palette_request_kind = PALETTE_REQUEST_DARKEN;
		vector_palette_request(0x840u);
		ram.palette_request_kind = PALETTE_REQUEST_DARKEN;
		vector_palette_request(0x220u);
		ram.scene_wait = 0x180u;
		ram.scene_state++;
		return;
	}
	ending_family_float();
}

/* The ending: the family floats away while the colours fade; then the ending is over. */
void ending_fade(void)
{
	OBJECT_NUMBER(9)->animation_flags = ANIMATION_HELD;
	ending_family_float();
	if (--ram.scene_wait == 0u)
	{
		vector_clear_objects();
		ram.scene_running = 0u;
		return;
	}
	if (ram.scene_wait == 0x80u)
	{
		ram.palette_request_kind = PALETTE_REQUEST_EFFECT;
		vector_palette_request(0x48u);
	}
}

/* The ending: raises the view a pixel every 104 frames, up to 27 (carry: there). */
uint32_t ending_scroll_up(void)
{
	if (ram.ending_scroll_wait != 0x68u)
	{
		ram.ending_scroll_wait++;
		return 0u;
	}
	ram.ending_scroll_wait = 0u;
	if (ram.layer_a_scroll_y == 0x1Bu)
		return 1u;
	ram.layer_a_scroll_y++;
	ram.ending_scroll_wait++;
	return 0u;
}

/* The ending: every 160 frames, replaces the staff roll's title and name with the next ones. */
void ending_staff_roll(void)
{
	const uint8_t *text = NULL, *title = NULL;

	if (ram.staff_roll_wait != 0u)
	{
		ram.staff_roll_wait--;
		return;
	}
	text = staff_roll_names[ram.staff_roll_line];
	erase_big_text(text);
	text = staff_roll_titles[ram.staff_roll_line];
	vector_erase_text(text);
	ram.staff_roll_line++;
	text = staff_roll_names[ram.staff_roll_line];
	print_big_text(text, 0x40u);
	title = staff_roll_titles[ram.staff_roll_line];
	vector_print_text(title, 0u);
	ram.staff_roll_wait = 0xA0u;
}

/* The ending: after each wait of ending_family_waits, starts the family's next animation. */
void ending_family_animations(void)
{
	uint16_t wait = 0;

	wait = ending_family_waits[ram.ending_family_step];
	if (wait == 0xFFFFu)
		return;
	if (ram.ending_family_frames < wait)
	{
		ram.ending_family_frames++;
		return;
	}
	if ((OBJECT_NUMBER(8)->animation_flags & ANIMATION_ENDED) == 0u)
		return;
	ending_put_placement(2u);
	ram.ending_family_frames = 0u;
	ram.ending_family_step++;
}

/* The ending: the tossed object flies up and comes closer, growing, through its animations until gone
   (carry). */
uint32_t ending_tossed_rise(void)
{
	uint8_t zoom = 0;
	struct object *object = NULL;

	object = OBJECT_NUMBER(10);
	OBJECT_NUMBER(10)->flags |= OBJECT_ZOOMED;
	OBJECT_NUMBER(10)->z_speed -= 4u;
	if (++OBJECT_NUMBER(10)->action != 3u)
		return 0u;
	object->action = 0u;
	zoom = object->zoom_x - 1u;
	if (zoom != 0x30u)
	{
		object->zoom_x = zoom;
		object->zoom_y = zoom;
		return 0u;
	}
	if (object->animation == 7u)
	{
		object->flags = OBJECT_FREE;
		return 1u;
	}
	object->animation++;
	object->zoom_x = 0x60u;
	object->zoom_y = 0x60u;
	return 0u;
}

/* The ending: the family floats up, slowly getting smaller. */
void ending_family_float(void)
{
	struct object *object = NULL;

	object = OBJECT_NUMBER(8);
	OBJECT_NUMBER(8)->flags |= OBJECT_ZOOMED;
	OBJECT_NUMBER(8)->z_speed = 4;
	if ((ram.frame_count & 0xFu) == 0u)
	{
		object->zoom_x++;
		object->zoom_y++;
	}
}

/* The ending: puts the given record of ending_placements and hands back its object. */
struct object *ending_put_placement(uint8_t record_number)
{
	struct object *object = NULL;
	const struct placement *placement_record = NULL;

	placement_record = &ending_placements[record_number];
	object = OBJECT(placement_record->object);
	object->flags = OBJECT_SHOWN;
	object->kind = placement_record->kind;
	object->animation = placement_record->animation | ANIMATION_RESTART;
	object->x = placement_record->x;
	object->y = 0x80;
	object->z = placement_record->z;
	return object;
}

/* Step 16, the ending, by step_phase, the gauges hidden */
void step_ending(void)
{
	ram.gauges_shown = 0u;
	switch (ram.step_phase & 0x7Fu)
	{
	case ENDING_SETUP:
		ending_setup();
		return;
	case ENDING_RUN:
		ending_run();
		return;
	case ENDING_END:
		ending_end();
		return;
	}
}

/* Clears the sprites, the tile layers and the scene's variables for the ending */
void ending_setup(void)
{
	clear_sprites();
	clear_tile_layers();
	reset_for_stage();
	ram.step_phase++;
}

/* A frame of the ending (the family, the staff roll) until it clears scene_running; then queues the tile
   layers' clear and goes to the next step. */
void ending_run(void)
{
	ram.scene_running = 1u;
	ram.window_bank = ENDING_DATA;
	ending();
	if (ram.scene_running != 0u)
		return;
	ram.gauges_shown = 0u;
	queue_job(0u, 0u);
	ram.step_phase++;
}

/* Once the layers are clear, clears the objects and ends the game as after GAME OVER: the high scores
   checked */
void ending_end(void)
{
	ram.gauges_shown = 0u;
	if (ram.layer_clear_pending != 0u)
		return;
	clear_objects();
	game_finish();
}
