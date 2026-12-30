/**
 *    Name:        attract/intro.c
 *    Description: the attract's opening and the family's profiles
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* The attract's opening, by its substep */
void attract_opening(void)
{
	switch (ram.step_phase & 0x7F)
	{
	case ATTRACT_OPENING_START:
		attract_opening_start();
		return;
	case ATTRACT_OPENING_ZOOM:
		attract_opening_zoom();
		return;
	}
}

/* Sets the opening up: palettes, the layers, the attract song and the big picture at full zoom */
void attract_opening_start(void)
{
	ram.palette_request_kind = PALETTE_REQUEST_BACKGROUND_COLOUR;
	vector_palette_request(0x7A53);
	ram.palette_request_kind = PALETTE_REQUEST_SETS;
	vector_palette_request((0xF << 8) | 2);
	attract_reset_layers();
	ram.layer_a_scroll_x = 16;
	ram.layer_b_scroll_x = 16;
	blank_screen();
	erase_tiles(LAYER_A_AT(0, 0), LAYER_TILES);
	erase_tiles(LAYER_B_AT(0, 0), LAYER_TILES);
	attract_draw_layers();
	vector_queue_sound(SONG_ATTRACT);
	struct object *object = OBJECT_NUMBER(14);
	OBJECT_NUMBER(14)->action = 255;
	OBJECT_NUMBER(14)->action_step = 0;
	OBJECT_NUMBER(14)->zoom_x = 255;
	OBJECT_NUMBER(14)->zoom_y = 255;
	OBJECT_NUMBER(14)->attributes = OBJECT_PRIORITY_3;
	object = attract_put_picture(object, attract_opening_picture);
	AFTER(object, -1)->flags = OBJECT_SHOWN | OBJECT_ZOOMED;
	ram.step_wait = 160;
	ram.step_phase++;
}

/* Shrinks the picture while the two layers slide apart, then the next step */
void attract_opening_zoom(void)
{
	struct object *object = OBJECT_NUMBER(14);

	OBJECT_NUMBER(14)->flags = OBJECT_SHOWN | OBJECT_ZOOMED;
	uint16_t action = (OBJECT_NUMBER(14)->action << 8) | OBJECT_NUMBER(14)->action_step;
	OBJECT_NUMBER(14)->zoom_y = (action - 192u) >> 8;
	OBJECT_NUMBER(14)->action_step = action - 192;
	OBJECT_NUMBER(14)->action = OBJECT_NUMBER(14)->zoom_y;
	OBJECT_NUMBER(14)->zoom_x = OBJECT_NUMBER(14)->zoom_y;
	if (OBJECT_NUMBER(14)->zoom_y <= NORMAL_SIZE)
		object->attributes = OBJECT_PRIORITY_1;
	scroll_layers_apart(PIXELS(1) / 2);
	if (!(ram.frame_count & 1))
	{
		if (--ram.step_wait == 0)
		{
			ram.game_step++;
			ram.step_phase = ATTRACT_OPENING_END_START;
		}
	}
}

/* The opening's second part, by its substep */
void attract_opening_end(void)
{
	switch (ram.step_phase & 0x7F)
	{
	case ATTRACT_OPENING_END_START:
		attract_opening_end_start();
		return;
	case ATTRACT_OPENING_END_SCROLL:
		attract_opening_end_scroll();
		return;
	case ATTRACT_OPENING_END_WAIT:
		attract_opening_end_wait();
		return;
	}
}

/* Draws the next layers while the picture keeps shrinking */
void attract_opening_end_start(void)
{
	OBJECT_NUMBER(14)->flags = OBJECT_SHOWN | OBJECT_ZOOMED;
	uint16_t action = (OBJECT_NUMBER(14)->action << 8) | OBJECT_NUMBER(14)->action_step;
	OBJECT_NUMBER(14)->zoom_x = (action - 192u) >> 8;
	OBJECT_NUMBER(14)->action_step = action - 192;
	OBJECT_NUMBER(14)->action = OBJECT_NUMBER(14)->zoom_x;
	OBJECT_NUMBER(14)->zoom_y = OBJECT_NUMBER(14)->zoom_x;
	attract_reset_layers();
	ram.layer_a_scroll_x = 368;
	ram.layer_b_scroll_x = 336;
	attract_draw_layers();
	ram.layer_b_scroll_y = 32;
	ram.palette_request_kind = PALETTE_REQUEST_BACKGROUND_COLOUR;
	vector_palette_request(0);
	ram.step_wait = 144;
	ram.step_phase++;
}

/* The layers scroll up and down apart, the picture shrinks away */
void attract_opening_end_scroll(void)
{
	struct object *object = OBJECT_NUMBER(14);

	if (OBJECT_NUMBER(14)->flags != OBJECT_FREE)
	{
		object->flags = OBJECT_SHOWN | OBJECT_ZOOMED;
		uint16_t action = (object->action << 8) | object->action_step;
		object->zoom_y = (action - 192u) >> 8;
		object->action_step = action - 192;
		object->action = object->zoom_y;
		object->zoom_x = object->zoom_y;
		if (object->zoom_y <= NORMAL_SIZE / 4)
			vector_clear_objects();
	}
	if (--ram.step_wait == 0)
	{
		ram.step_wait = 1;
		ram.step_phase++;
		return;
	}
	uint32_t moved_layer_a_y = ((ram.layer_a_scroll_y << 8) | ram.layer_a_scroll_y_fraction) + PIXELS(3) / 32;
	ram.layer_a_scroll_y = moved_layer_a_y >> 8;
	ram.layer_a_scroll_y_fraction = moved_layer_a_y;
	uint32_t moved_layer_b_y = ((ram.layer_b_scroll_y << 8) | ram.layer_b_scroll_y_fraction) - PIXELS(3) / 16;
	ram.layer_b_scroll_y = moved_layer_b_y >> 8;
	ram.layer_b_scroll_y_fraction = moved_layer_b_y;
}

/* Clears the layers and goes on to Bart's part */
void attract_opening_end_wait(void)
{
	if (--ram.step_wait != 0)
		return;
	vector_clear_layer_b();
	ram.game_step++;
	ram.step_phase = ATTRACT_BART_SCENE_START;
}

/* Bart's part of the attract, by its substep */
void attract_bart(void)
{
	switch (ram.step_phase & 0x7F)
	{
	case ATTRACT_BART_SCENE_START:
		attract_bart_scene_start();
		return;
	case ATTRACT_BART_SCENE_MOVE:
		attract_bart_scene_move();
		return;
	case ATTRACT_BART_SCENE_WAIT:
		attract_bart_scene_wait();
		return;
	case ATTRACT_BART_PROFILE_START:
		attract_bart_profile_start();
		return;
	case ATTRACT_BART_PROFILE_TYPE:
		attract_bart_profile_type();
		return;
	case ATTRACT_BART_PROFILE_END:
		attract_bart_profile_end();
		return;
	}
}

/* Starts Bart's scene: its layer and its object moving */
void attract_bart_scene_start(void)
{
	attract_reset_layers();
	ram.layer_a_scroll_x = 1232;
	ram.layer_a_offset_x = -16;
	ram.layer_columns_on = 1;
	ram.layer_a_edges_on = 1;
	ram.draw_all_layer_edges = true;
	blank_screen();
	vector_draw_layer_strips(0, 42);
	show_screen();
	OBJECT_NUMBER(14)->x_speed = -PIXELS(1);
	OBJECT_NUMBER(14)->z_speed = PIXELS(2);
	attract_put_picture(OBJECT_NUMBER(14), attract_bart_scene_picture);
	ram.step_wait = 96;
	ram.step_phase++;
}

/* Its object rises and falls while the layer races by, then speeds off */
void attract_bart_scene_move(void)
{
	struct object *object = OBJECT_NUMBER(14);

	if (--ram.step_wait == 0)
	{
		object->x_speed = -PIXELS(7);
		ram.step_wait = 1;
		ram.step_phase++;
		return;
	}
	object->z_speed -= PIXELS(3) / 64;
	uint32_t moved_layer_a_x = ((ram.layer_a_scroll_x << 8) | ram.layer_a_scroll_x_fraction) - PIXELS(6);
	ram.layer_a_scroll_x = moved_layer_a_x >> 8;
	ram.layer_a_scroll_x_fraction = moved_layer_a_x;
}

/* Waits a frame, then Bart's profile */
void attract_bart_scene_wait(void)
{
	if (--ram.step_wait == 0)
		ram.step_phase++;
}

/* Starts Bart's profile: its layer and his two pictures */
void attract_bart_profile_start(void)
{
	attract_reset_layers();
	ram.layer_a_scroll_x = 1520;
	attract_draw_layer_a();
	attract_profile_place(OBJECT_NUMBER(14), attract_bart_profile_pictures);
	ram.step_wait = 224;
	ram.profile_typed = 0;
	ram.profile_alias_typed = 0;
	ram.step_phase++;
}

/* Types the two texts of a profile while its picture moves, until the step's time is up. */
static void attract_type_profile(uint8_t first_text, uint8_t second_text, uint8_t picture)
{
	attract_type_profile_text(first_text);
	attract_type_profile_text(second_text);
	attract_profile_move(OBJECT_NUMBER(14), picture);
	if (--ram.step_wait == 0)
		ram.step_phase++;
}

/* Types Bart's profile texts while his picture moves */
void attract_bart_profile_type(void)
{
	attract_type_profile(0, 1, 0);
}

/* Ends a profile: the palettes of what comes next, objects and texts cleared. */
static void attract_clear_profile(uint16_t palettes, uint8_t next_phase)
{
	ram.palette_request_kind = PALETTE_REQUEST_SETS;
	vector_palette_request(palettes);
	vector_clear_objects();
	vector_clear_text_layer();
	ram.game_step++;
	ram.step_phase = next_phase;
}

/* Ends Bart's profile: palette, objects and texts cleared */
void attract_bart_profile_end(void)
{
	attract_clear_profile(0x203, ATTRACT_HOMER_SCENE_START);
}

/* Homer's part of the attract, by its substep */
void attract_homer(void)
{
	switch (ram.step_phase & 0x7F)
	{
	case ATTRACT_HOMER_SCENE_START:
		attract_homer_scene_start();
		return;
	case ATTRACT_HOMER_SCENE_WAIT:
		attract_homer_scene_wait();
		return;
	case ATTRACT_HOMER_SCENE_END:
		attract_homer_scene_end();
		return;
	case ATTRACT_HOMER_PROFILE_START:
		attract_homer_profile_start();
		return;
	case ATTRACT_HOMER_PROFILE_TYPE:
		attract_homer_profile_type();
		return;
	case ATTRACT_HOMER_PROFILE_END:
		attract_homer_profile_end();
		return;
	}
}

/* Draws a scene's first area on layer A and its second on layer B. */
static void attract_draw_scene_layers(void)
{
	attract_draw_layer_a();
	ram.map_area = 0;
	attract_draw_layer_b();
	ram.map_area = 1;
}

/* Starts Homer's scene: its layers and its object */
void attract_homer_scene_start(void)
{
	attract_reset_layers();
	ram.layer_a_scroll_x = -16;
	ram.layer_b_scroll_x = 640;
	ram.map_area = 1;
	attract_draw_scene_layers();
	OBJECT_NUMBER(14)->attributes = OBJECT_PRIORITY_2;
	OBJECT_NUMBER(14)->animation_flags = ANIMATION_HELD;
	attract_put_picture(OBJECT_NUMBER(14), attract_homer_scene_picture);
	ram.step_wait = 64;
	ram.step_phase++;
}

/* Holds the scene for its frames */
void attract_homer_scene_wait(void)
{
	OBJECT_NUMBER(14)->animation_flags = ANIMATION_HELD;
	if (--ram.step_wait == 0)
	{
		ram.step_wait = 128;
		ram.step_phase++;
	}
}

/* Clears the scene's objects and layer */
void attract_homer_scene_end(void)
{
	if (--ram.step_wait != 0)
		return;
	vector_clear_objects();
	vector_clear_layer_b();
	ram.step_phase++;
}

/* Starts Homer's profile: its layer and his two pictures */
void attract_homer_profile_start(void)
{
	ram.layer_a_scroll_x = 272;
	attract_draw_layer_a();
	attract_profile_place(OBJECT_NUMBER(14), attract_homer_profile_pictures);
	ram.step_wait = 224;
	ram.profile_typed = 0;
	ram.profile_alias_typed = 0;
	ram.step_phase++;
}

/* Types Homer's profile texts while his picture moves */
void attract_homer_profile_type(void)
{
	attract_type_profile(2, 3, 1);
}

/* Ends Homer's profile: objects and texts cleared */
void attract_homer_profile_end(void)
{
	vector_clear_objects();
	vector_clear_text_layer();
	ram.game_step++;
	ram.step_phase = ATTRACT_LISA_SCENE_START;
}

/* Lisa's part of the attract, by its substep */
void attract_lisa(void)
{
	switch (ram.step_phase & 0x7F)
	{
	case ATTRACT_LISA_SCENE_START:
		attract_lisa_scene_start();
		return;
	case ATTRACT_LISA_SCENE_WALK:
		attract_lisa_scene_walk();
		return;
	case ATTRACT_LISA_SCENE_PLAY:
		attract_lisa_scene_play();
		return;
	case ATTRACT_LISA_PROFILE_START:
		attract_lisa_profile_start();
		return;
	case ATTRACT_LISA_PROFILE_TYPE:
		attract_lisa_profile_type();
		return;
	case ATTRACT_LISA_PROFILE_END:
		attract_lisa_profile_end();
		return;
	}
}

/* Starts Lisa's scene: its layers and two objects */
void attract_lisa_scene_start(void)
{
	attract_reset_layers();
	ram.layer_a_scroll_x = 576;
	ram.layer_b_scroll_x = 576;
	blank_screen();
	vector_draw_layer_strips(0, 64);
	ram.layer_a_scroll_x = 688;
	show_screen();
	struct object *object = attract_put_picture(OBJECT_NUMBER(14), attract_lisa_scene_picture_1);
	attract_put_picture(object, attract_lisa_scene_picture_2);
	ram.step_wait = 240;
	ram.step_phase++;
}

/* Its two objects walk in while the layer scrolls */
void attract_lisa_scene_walk(void)
{
	struct object *object = OBJECT_NUMBER(14);

	if (--ram.step_wait == 0)
	{
		object->x_speed = 0;
		AFTER(object, 1)->x_speed = 0;
		ram.step_wait = 224;
		ram.step_phase++;
		return;
	}
	object->x_speed = PIXELS(1) / 2;
	AFTER(object, 1)->x_speed = PIXELS(1) / 2;
	uint32_t moved_layer_a_x = ((ram.layer_a_scroll_x << 8) | ram.layer_a_scroll_x_fraction) - PIXELS(1) / 2;
	ram.layer_a_scroll_x = moved_layer_a_x >> 8;
	ram.layer_a_scroll_x_fraction = moved_layer_a_x;
}

/* Its objects change pictures at random for the scene's frames */
void attract_lisa_scene_play(void)
{
	attract_lisa_scene_animate();
	if (--ram.step_wait != 0)
		return;
	vector_clear_objects();
	ram.step_phase++;
}

/* Starts Lisa's profile: its layer and her two pictures */
void attract_lisa_profile_start(void)
{
	ram.layer_a_scroll_x = 1008;
	attract_draw_layer_a();
	attract_profile_place(OBJECT_NUMBER(14), attract_lisa_profile_pictures);
	ram.step_wait = 192;
	ram.profile_typed = 0;
	ram.profile_alias_typed = 0;
	ram.step_phase++;
}

/* Types Lisa's profile texts while her picture moves */
void attract_lisa_profile_type(void)
{
	attract_type_profile(4, 5, 2);
}

/* Ends Lisa's profile: palette, objects and texts cleared */
void attract_lisa_profile_end(void)
{
	attract_clear_profile(0x204, ATTRACT_MARGE_SCENE_START);
}

/* Every 16 frames picks the two objects' next pictures at random */
void attract_lisa_scene_animate(void)
{
	struct object *object = OBJECT_NUMBER(14);

	if (!(ram.frame_count & 0xF))
	{
		uint16_t random_product = object->action * 13;

		object->action = random_product + 7;
		uint8_t pose = (random_product >> 8) & 1;
		object->animation = (pose + 26) | ANIMATION_RESTART;
		AFTER(object, 1)->animation = (pose + 28) | ANIMATION_RESTART;
	}
}

/* Marge and Maggie's part of the attract, by its substep */
void attract_marge(void)
{
	switch (ram.step_phase & 0x7F)
	{
	case ATTRACT_MARGE_SCENE_START:
		attract_marge_scene_start();
		return;
	case ATTRACT_MARGE_SCENE_WAIT:
		attract_marge_scene_wait();
		return;
	case ATTRACT_MARGE_SCENE_POSE:
		attract_marge_scene_pose();
		return;
	case ATTRACT_MARGE_SCENE_END:
		attract_marge_scene_end();
		return;
	case ATTRACT_MARGE_PROFILE_START:
		attract_marge_profile_start();
		return;
	case ATTRACT_MARGE_PROFILE_TYPE:
		attract_marge_profile_type();
		return;
	case ATTRACT_MARGE_PROFILE_END:
		attract_marge_profile_end();
		return;
	}
}

/* Starts Marge's scene: its layers and objects */
void attract_marge_scene_start(void)
{
	attract_reset_layers();
	ram.layer_a_scroll_x = 1296;
	ram.layer_b_scroll_x = 912;
	attract_draw_scene_layers();
	OBJECT_NUMBER(14)->attributes = OBJECT_PRIORITY_1;
	struct object *object = attract_put_picture(OBJECT_NUMBER(14), attract_marge_scene_picture_1);
	object->animation_flags = ANIMATION_HELD;
	object->attributes = OBJECT_PRIORITY_1;
	object = attract_put_picture(object, attract_marge_scene_picture_2);
	object->z = 128;
	object = attract_put_picture(object, attract_marge_scene_picture_3);
	object->z = 128;
	attract_put_picture(object, attract_marge_scene_picture_4);
	OBJECT_NUMBER(18)->attributes = OBJECT_PRIORITY_3;
	OBJECT_NUMBER(18)->x_speed = -PIXELS(6);
	OBJECT_NUMBER(18)->y_speed = PIXELS(7) / 4;
	object = attract_put_picture(OBJECT_NUMBER(18), attract_marge_scene_moving_picture);
	AFTER(object, -1)->kind = KIND_POLICE_CAR_AND_DOORS;
	ram.palette_request_kind = PALETTE_REQUEST_BACKGROUND_COLOUR;
	vector_palette_request(0x7A53);
	ram.step_wait = 80;
	ram.step_phase++;
}

/* Runs the scene for its frames */
void attract_marge_scene_wait(void)
{
	OBJECT_NUMBER(15)->animation_flags = ANIMATION_HELD;
	attract_marge_scene_wrap();
	if (--ram.step_wait == 0)
	{
		ram.step_wait = 24;
		ram.step_phase++;
	}
}

/* Puts its first object in its pose, then runs the scene */
void attract_marge_scene_pose(void)
{
	attract_marge_scene_wrap();
	if (--ram.step_wait != 0)
	{
		attract_marge_scene_animate();
		return;
	}
	OBJECT_NUMBER(14)->animation = ANIMATION_RESTART | 36;
	OBJECT_NUMBER(14)->x = 271;
	OBJECT_NUMBER(14)->y = 152;
	OBJECT_NUMBER(14)->action = 0;
	OBJECT_NUMBER(15)->animation |= ANIMATION_RESTART;
	ram.step_wait = 80;
	ram.step_phase++;
}

/* Ends Marge's scene: layer and objects cleared */
void attract_marge_scene_end(void)
{
	struct object *object = attract_marge_scene_wrap();

	if (--ram.step_wait != 0)
	{
		attract_marge_scene_animate();
		return;
	}
	object->action = 0;
	vector_clear_layer_b();
	vector_clear_objects();
	ram.palette_request_kind = PALETTE_REQUEST_BACKGROUND_COLOUR;
	vector_palette_request(0);
	ram.step_phase++;
}

/* Its first object's two pictures in turn, with a sound */
void attract_marge_scene_animate(void)
{
	struct object *object = OBJECT_NUMBER(14);

	OBJECT_NUMBER(14)->action++;
	uint8_t action = OBJECT_NUMBER(14)->action;
	if (action == 15)
	{
		object->animation = ANIMATION_RESTART | 25;
		object->x = 304;
		object->y = 150;
		vector_queue_sound(SOUND_MARGE_SCENE);
		return;
	}
	if (action == 30)
	{
		object->animation = ANIMATION_RESTART | 36;
		object->x = 271;
		object->y = 152;
	}
}

/* Starts Marge and Maggie's profiles: the layer and their pictures */
void attract_marge_profile_start(void)
{
	ram.palette_request_kind = PALETTE_REQUEST_EFFECT;
	set_palette_effect_job(OBJECT_NUMBER(14), vector_palette_request(1));
	attract_reset_layers();
	ram.layer_a_scroll_x = -16;
	ram.layer_b_scroll_x = -16;
	ram.map_area = 2;
	attract_draw_layer_a();
	struct object *object = attract_profile_place(OBJECT_NUMBER(14), attract_marge_profile_pictures);
	attract_profile_place(object, attract_maggie_profile_pictures);
	ram.step_wait = 224;
	ram.profile_typed = 0;
	ram.profile_alias_typed = 0;
	ram.step_phase++;
}

/* Types Marge's and Maggie's profiles while their pictures move, with a sound */
void attract_marge_profile_type(void)
{
	attract_type_profile_text(6);
	attract_type_profile_text(7);
	if (!(ram.frame_count & 0xF))
		vector_queue_sound(SOUND_MAGGIE);
	attract_profile_move(OBJECT_NUMBER(14), 3);
	attract_profile_move(OBJECT_NUMBER(16), 4);
	if (--ram.step_wait == 0)
	{
		palette_effect_job_of(OBJECT_NUMBER(14))->kind = 0;
		ram.step_phase++;
	}
}

/* Ends their profiles: objects and texts cleared */
void attract_marge_profile_end(void)
{
	vector_clear_objects();
	vector_clear_text_layer();
	ram.game_step++;
	ram.step_phase = ATTRACT_LEAP_START;
}

/* Brings the moving object back in at the right when it leaves at the left */
struct object *attract_marge_scene_wrap(void)
{
	struct object *object = OBJECT_NUMBER(18);

	if ((int16_t)OBJECT_NUMBER(18)->x <= 0)
	{
		object->x = 416;
		object->y = 192;
	}
	return object;
}

/* The attract's leap scene, by its substep */
void attract_leap(void)
{
	switch (ram.step_phase & 0x7F)
	{
	case ATTRACT_LEAP_START:
		attract_leap_start();
		return;
	case ATTRACT_LEAP_RISE:
		attract_leap_rise();
		return;
	case ATTRACT_LEAP_FALL:
		attract_leap_fall();
		return;
	case ATTRACT_LEAP_LAND:
		attract_leap_land();
		return;
	case ATTRACT_LEAP_END:
		attract_leap_end();
		return;
	}
}

/* Starts the scene: its layer, a sound and three objects, one leaping up */
void attract_leap_start(void)
{
	attract_reset_layers();
	ram.layer_a_scroll_x = 272;
	ram.layer_b_scroll_x = 272;
	attract_draw_layer_a();
	vector_queue_sound(SOUND_LETTER_TAKEN);
	OBJECT_NUMBER(14)->z_speed = PIXELS(12);
	struct object *object = attract_put_picture(OBJECT_NUMBER(14), attract_leap_picture_1);
	object->animation_flags = ANIMATION_HELD;
	object = attract_put_picture(attract_put_picture(object, attract_leap_picture_2), attract_leap_picture_3);
	AFTER(object, -1)->flags = OBJECT_FREE;
	ram.step_wait = 16;
	ram.step_phase++;
}

/* The leap rises, then stops */
void attract_leap_rise(void)
{
	OBJECT_NUMBER(15)->animation_flags = ANIMATION_HELD;
	if (--ram.step_wait == 0)
	{
		ram.step_wait = 48;
		OBJECT_NUMBER(14)->z_speed = 0;
		ram.step_phase++;
	}
}

/* After a pause the leaping object comes down at x 216. */
void attract_leap_fall(void)
{
	struct object *object = OBJECT_NUMBER(14);

	OBJECT_NUMBER(15)->animation_flags = ANIMATION_HELD;
	if (--ram.step_wait == 0)
	{
		object->x = 216;
		object->y = 256;
		object->z_speed = -PIXELS(12);
		ram.step_wait = 12;
		ram.step_phase++;
	}
}

/* The object lands and is removed */
void attract_leap_land(void)
{
	struct object *object = OBJECT_NUMBER(14);

	OBJECT_NUMBER(15)->animation_flags = ANIMATION_HELD;
	if (--ram.step_wait == 0)
	{
		object->flags = OBJECT_FREE;
		AFTER(object, 1)->y += 4;
		ram.step_wait = 80;
		ram.step_phase++;
	}
}

/* Waits, then clears the objects and goes on */
void attract_leap_end(void)
{
	OBJECT_NUMBER(16)->flags = OBJECT_SHOWN;
	if (--ram.step_wait != 0)
		return;
	vector_clear_objects();
	ram.step_phase = ATTRACT_LAST_SCREEN_START;
	ram.game_step++;
}

/* The attract's last screen of this part, by its substep */
void attract_last_screen(void)
{
	switch (ram.step_phase & 0x7F)
	{
	case ATTRACT_LAST_SCREEN_START:
		attract_last_screen_start();
		return;
	case ATTRACT_LAST_SCREEN_WAIT:
		attract_last_screen_wait();
		return;
	}
}

/* Draws the two layers of the last screen and its palettes */
void attract_last_screen_start(void)
{
	attract_reset_layers();
	ram.layer_a_scroll_x = -16;
	ram.layer_b_scroll_x = -16;
	ram.palette_request_kind = PALETTE_REQUEST_SETS;
	vector_palette_request((0xD << 8) | 1);
	ram.palette_request_kind = PALETTE_REQUEST_SETS;
	vector_palette_request((2 << 8) | 12);
	ram.map_scene = MAP_ATTRACT;
	ram.map_area = 3;
	attract_draw_layer_a();
	ram.map_scene = MAP_HIGH_SCORES;
	ram.map_area = 0;
	attract_draw_layer_b();
	ram.palette_request_kind = PALETTE_REQUEST_BACKGROUND_COLOUR;
	vector_palette_request(0x7FFF);
	ram.step_wait = 128;
	ram.profile_typed = 0;
	ram.step_phase++;
}

/* Waits, fades, and hands over to the attract's next part */
void attract_last_screen_wait(void)
{
	if (--ram.step_wait != 0)
		return;
	ram.palette_request_kind = PALETTE_REQUEST_BACKGROUND_COLOUR;
	vector_palette_request(0);
	ram.mode_phase++;
}

/* Puts a profile's two pictures in, still */
struct object *attract_profile_place(struct object *object, const struct attract_picture *picture)
{
	object->x_speed = 0;
	object->y_speed = 0;
	object->z_speed = 0;
	object->attract_profile.move_frames = 96;
	object = attract_put_picture(object, picture);
	picture++;
	object->x_speed = 0;
	object->y_speed = 0;
	object->z_speed = 0;
	return attract_put_picture(object, picture);
}

/* Runs the current step of the profile picture's move number move_number. */
void attract_profile_move(struct object *object, uint8_t move_number)
{
	const struct profile_move *move = profile_moves[move_number & 0x7F];

	switch (object->attract_profile.move_step & 0x7F)
	{
	case ATTRACT_PROFILE_MOVE_OUT:
		attract_profile_move_out(object, move, move_number);
		return;
	case ATTRACT_PROFILE_MOVE_STOP:
	case ATTRACT_PROFILE_MOVE_STOP_2:
		attract_profile_move_stop(object);
		return;
	case ATTRACT_PROFILE_MOVE_PAUSE:
		attract_profile_move_pause(object, move_number);
		return;
	case ATTRACT_PROFILE_MOVE_BACK:
		attract_profile_move_back(object, move);
		return;
	case ATTRACT_PROFILE_MOVE_DONE:
		attract_profile_move_done();
		return;
	}
}

/* After its wait, moves the picture and its partner by the move's speeds */
void attract_profile_move_out(struct object *object, const struct profile_move *move, uint8_t move_number)
{
	if (--object->attract_profile.move_frames != 0)
		return;
	object->x_speed = move->speed_x;
	AFTER(object, 1)->x_speed = object->x_speed;
	object->y_speed = move->speed_y;
	AFTER(object, 1)->y_speed = object->y_speed;
	if (move_number == 4)
		AFTER(object, 1)->x_speed = -PIXELS(1);
	object->attract_profile.move_frames = move->frames;
	object->attract_profile.move_step++;
}

/* Stops the picture after the move's frames */
void attract_profile_move_stop(struct object *object)
{
	if (--object->attract_profile.move_frames == 0)
	{
		object->x_speed = 0;
		object->y_speed = 0;
		AFTER(object, 1)->x_speed = 0;
		AFTER(object, 1)->y_speed = 0;
		object->attract_profile.move_step++;
	}
}

/* Move 0 pauses 40 frames and goes on to move back; the others stop here */
void attract_profile_move_pause(struct object *object, uint8_t move_number)
{
	if (move_number == 0)
	{
		object->attract_profile.move_frames = 64;
		object->attract_profile.move_step++;
	}
}

/* Moves the picture back the way it came */
void attract_profile_move_back(struct object *object, const struct profile_move *move)
{
	if (--object->attract_profile.move_frames == 0)
	{
		object->x_speed = -move->speed_x;
		AFTER(object, 1)->x_speed = object->x_speed;
		object->y_speed = -move->speed_y;
		AFTER(object, 1)->y_speed = object->y_speed;
		object->attract_profile.move_frames = move->frames;
		object->attract_profile.move_step++;
	}
}

/* The move's last step: nothing more */
void attract_profile_move_done(void)
{
}

/* Puts in a screen piece object from a record (animation, x, y) and moves on to the next slot. */
struct object *attract_put_picture(struct object *object, const struct attract_picture *picture)
{
	object->flags = OBJECT_SHOWN;
	object->kind = KIND_SCREEN_PIECES;
	object->animation = picture->animation | ANIMATION_RESTART;
	object->x = picture->x;
	object->y = picture->y;
	return AFTER(object, 1);
}

/* Types the next letter of profile text A, its count kept where the text says */
void attract_type_profile_text(uint8_t text_number)
{
	const uint8_t *profile_text = profile_texts[text_number & 0x7F];
	const uint8_t *text = profile_text + 2;

	ram.profile_count_address = data_word(profile_text);
	uint8_t letter_index = 0;
	uint8_t letter;
	for (;;)
	{
		ram.profile_letter_place++;
		letter = *text;
		text++;
		if (letter == 0xFF)
			return;
		if (letter == 0xFE)
		{
			ram.profile_letter_place = data_word(text);
			ram.profile_letter_colour = 0;
			letter = text[2];
			text += 3;
		}
		if (letter_index == profile_count_address()->value)
			break;
		letter_index++;
	}
	draw_tile(ram.profile_letter_place, letter - 0x30, ram.profile_letter_colour);
	profile_count_address()->value++;
}

/* Draws both layers of the scene */
void attract_draw_layers(void)
{
	attract_draw_layer_a();
	attract_draw_layer_b();
}

/* Draws layer A of the scene */
void attract_draw_layer_a(void)
{
	blank_screen();
	vector_draw_layer_strips(0, 38);
	show_screen();
}

/* Draws layer B of the scene */
void attract_draw_layer_b(void)
{
	blank_screen();
	vector_draw_layer_strips(1, 38);
	show_screen();
}

/* Zeroes both layers' scrolls and offsets */
void attract_reset_layers(void)
{
	ram.layer_a_scroll_x = 0;
	ram.layer_b_scroll_x = 0;
	ram.layer_a_scroll_y = 0;
	ram.layer_b_scroll_y = 0;
	ram.layer_a_offset_x = 0;
	ram.layer_b_offset_x = 0;
	ram.layer_a_offset_y = 0;
	ram.layer_b_offset_y = 0;
	ram.layer_columns_on = 0;
	ram.layer_a_edges_on = 0;
	ram.draw_all_layer_edges = false;
}
