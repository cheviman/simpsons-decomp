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
	if (vector_check_skip(192))
	{
		vector_clear_objects();
		ram.scene_running = 0;
		return;
	}
	ram.gauges_shown = false;
	switch (ram.scene_state & 0x7F)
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
	vector_queue_job(0);
	ram.palette_request_kind = PALETTE_REQUEST_SETS;
	vector_palette_request((0xF << 8) | 144);
	ram.palette_request_kind = PALETTE_REQUEST_EFFECT;
	vector_palette_request(58);
	vector_set_scroll_x(-16);
	vector_set_scroll_y(0);
	vector_clear_objects();
	vector_clear_sprites();
	reserve_objects_for_sprites(OBJECT_NUMBER(14), 8);
	ram.staff_roll_line = 0;
	ram.scene_state++;
}

/* Draws an area of a scene's map on both layers, so many columns wide, and shows the screen. */
void show_map_screen(uint8_t map_scene, uint8_t area, uint8_t columns)
{
	blank_screen();
	ram.map_scene = map_scene;
	ram.map_area = area;
	vector_set_layer_modes();
	vector_draw_layer_strips(0, columns);
	vector_draw_layer_strips(1, columns);
	show_screen();
}

/* The ending: draws its background and puts the family. */
void ending_show_family(void)
{
	if (ram.layer_clear_pending)
		return;
	show_map_screen(MAP_ENDING, 0, 38);
	ending_put_placement(0);
	struct object *object = ending_put_placement(1);
	object->zoom_x = NORMAL_SIZE;
	object->zoom_y = NORMAL_SIZE;
	ram.scene_state++;
}

/* The ending: rolls the staff and moves the family through its animations while the view rises; then the
   next pose. */
void ending_roll_credits(void)
{
	ending_staff_roll();
	ending_family_animations();
	if (!ending_scroll_up())
		return;
	ending_put_placement(4);
	ram.scene_state++;
}

/* The ending: runs the staff roll and, on the family's cue, tosses something small up with a sound. */
void ending_toss(void)
{
	ending_staff_roll();
	OBJECT_NUMBER(9)->animation_flags = ANIMATION_HELD;
	if (!(OBJECT_NUMBER(8)->animation_flags & ANIMATION_MARK))
		return;
	vector_queue_sound(SOUND_RISE);
	struct object *object = ending_put_placement(5);
	object->y -= 2;
	object->x_speed = -PIXELS(1) / 16;
	object->z_speed = PIXELS(15) / 8;
	object->zoom_x = NORMAL_SIZE;
	object->zoom_y = NORMAL_SIZE;
	ram.scene_state++;
}

/* The ending: the tossed object rises while the family's pose plays out. */
void ending_catch(void)
{
	ending_staff_roll();
	ending_tossed_rise();
	OBJECT_NUMBER(9)->animation_flags = ANIMATION_HELD;
	if (!(OBJECT_NUMBER(8)->animation_flags & ANIMATION_ENDED))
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
		vector_palette_request((4 << 8) | 64);
		ram.palette_request_kind = PALETTE_REQUEST_DARKEN;
		vector_palette_request((8 << 8) | 64);
		ram.palette_request_kind = PALETTE_REQUEST_DARKEN;
		vector_palette_request((2 << 8) | 32);
		ram.scene_wait = 384;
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
	if (--ram.scene_wait == 0)
	{
		vector_clear_objects();
		ram.scene_running = 0;
		return;
	}
	if (ram.scene_wait == 128)
	{
		ram.palette_request_kind = PALETTE_REQUEST_EFFECT;
		vector_palette_request(72);
	}
}

/* The ending: raises the view a pixel every 104 frames, up to 27 (true: there). */
bool ending_scroll_up(void)
{
	if (ram.ending_scroll_wait == 104)
	{
		ram.ending_scroll_wait = 0;
		if (ram.layer_a_scroll_y == 27)
			return true;
		ram.layer_a_scroll_y++;
	}
	ram.ending_scroll_wait++;
	return false;
}

/* The ending: every 160 frames, replaces the staff roll's title and name with the next ones. */
void ending_staff_roll(void)
{
	if (ram.staff_roll_wait != 0)
	{
		ram.staff_roll_wait--;
		return;
	}
	erase_big_text(staff_roll_names[ram.staff_roll_line]);
	vector_erase_text(staff_roll_titles[ram.staff_roll_line]);
	ram.staff_roll_line++;
	print_big_text(staff_roll_names[ram.staff_roll_line], 0x40);
	vector_print_text(staff_roll_titles[ram.staff_roll_line], 0);
	ram.staff_roll_wait = 160;
}

/* The ending: after each wait of ending_family_waits, starts the family's next animation. */
void ending_family_animations(void)
{
	uint16_t wait = ending_family_waits[ram.ending_family_step];

	if (wait == 0xFFFF)
		return;
	if (ram.ending_family_frames < wait)
	{
		ram.ending_family_frames++;
		return;
	}
	if (!(OBJECT_NUMBER(8)->animation_flags & ANIMATION_ENDED))
		return;
	ending_put_placement(2);
	ram.ending_family_frames = 0;
	ram.ending_family_step++;
}

/* The ending: the tossed object flies up and comes closer, growing, through its animations until gone
   (true). */
bool ending_tossed_rise(void)
{
	struct object *object = OBJECT_NUMBER(10);

	OBJECT_NUMBER(10)->flags |= OBJECT_ZOOMED;
	OBJECT_NUMBER(10)->z_speed -= PIXELS(1) / 64;
	if (++OBJECT_NUMBER(10)->action != 3)
		return false;
	object->action = 0;
	uint8_t zoom = object->zoom_x - 1;
	if (zoom != (NORMAL_SIZE * 3) / 4)
	{
		object->zoom_x = zoom;
		object->zoom_y = zoom;
		return false;
	}
	if (object->animation == 7)
	{
		object->flags = OBJECT_FREE;
		return true;
	}
	object->animation++;
	object->zoom_x = (NORMAL_SIZE * 3) / 2;
	object->zoom_y = (NORMAL_SIZE * 3) / 2;
	return false;
}

/* The ending: the family floats up, slowly getting smaller. */
void ending_family_float(void)
{
	struct object *object = OBJECT_NUMBER(8);

	OBJECT_NUMBER(8)->flags |= OBJECT_ZOOMED;
	OBJECT_NUMBER(8)->z_speed = PIXELS(1) / 64;
	if (!(ram.frame_count & 0xF))
	{
		object->zoom_x++;
		object->zoom_y++;
	}
}

/* Shows an object as its placement says: what it is, its animation and its place on the screen. Gives the
   object. */
struct object *show_placement(const struct placement *placement_record)
{
	struct object *object = placement_object_of(placement_record);

	object->flags = OBJECT_SHOWN;
	object->kind = placement_record->kind;
	object->animation = placement_record->animation | ANIMATION_RESTART;
	object->x = placement_record->x;
	object->y = 128;
	object->z = placement_record->z;
	return object;
}

/* The ending: puts the given record of ending_placements and hands back its object. */
struct object *ending_put_placement(uint8_t record_number)
{
	return show_placement(&ending_placements[record_number]);
}

/* Step 16, the ending, by step_phase, the gauges hidden */
void step_ending(void)
{
	ram.gauges_shown = false;
	switch (ram.step_phase & 0x7F)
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
	ram.scene_running = 1;
	ram.window_bank = ENDING_DATA;
	ending();
	if (ram.scene_running)
		return;
	ram.gauges_shown = false;
	queue_job(0, 0);
	ram.step_phase++;
}

/* Once the layers are clear, clears the objects and ends the game as after GAME OVER: the high scores
   checked */
void ending_end(void)
{
	ram.gauges_shown = false;
	if (ram.layer_clear_pending)
		return;
	clear_objects();
	game_finish();
}
