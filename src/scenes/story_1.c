/**
 *    Name:        scenes/story_1.c
 *    Description: story 1: the opening
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Story 1, the opening: runs its part; carry set when a part has ended and the next one starts. */
void story_1(void)
{
	switch (ram.scene_state & 0x7Fu)
	{
	case STORY_1_SET_UP_STREET:
		story_1_set_up_street();
		break;
	case STORY_1_STREET:
		story_1_street();
		break;
	case STORY_1_REDRAW:
		story_1_redraw();
		break;
	case STORY_1_RISE:
		story_1_rise();
		break;
	case STORY_1_PAN:
		story_1_pan();
		break;
	case STORY_1_END:
		story_1_end();
		break;
	}
	if (ram.scene_countdown == 0u)
		return;
	ram.scene_countdown = 0u;
	ram.scene_state++;
	ram.scene_substate = 0u;
}

/* Story 1's first part: draws the stage 1 street, sets its palettes, plays the game start tune and a
   sound, and puts two objects; lasts 176 frames. */
void story_1_set_up_street(void)
{
	vector_set_scroll_x(0u);
	vector_set_scroll_y(0x10u);
	ram.palette_request_kind = PALETTE_REQUEST_SETS;
	vector_palette_request(0xE81u);
	ram.palette_request_kind = PALETTE_REQUEST_SETS;
	vector_palette_request(0x805u);
	vector_queue_sound(SONG_GAME_START);
	vector_queue_sound(SOUND_STREET_SCENERY);
	blank_screen();
	ram.map_scene = MAP_STAGE_1;
	ram.map_area = 0u;
	vector_set_layer_modes();
	vector_draw_layer_strips(0u, 0x2Cu);
	vector_draw_layer_strips(1u, 0x2Cu);
	show_screen();
	story_put_object(story_1_street_object_start_1);
	story_put_object(story_1_street_object_start_2);
	ram.scene_short_wait = 0xB0u;
	ram.scene_countdown++;
}

/* Story 1's street: the family walks in; Smithers runs in, drops something and runs off with two goons;
   a text shows. After 176 frames or a button: a new view with a palette effect, a text and a screen
   shake for 80 frames. */
void story_1_street(void)
{
	struct object *object = NULL;

	if (vector_check_skip(0x40u) == 0u)
	{
		if (--ram.scene_short_wait != 0u)
		{
			story_1_family();
			story_1_runners();
			story_1_text();
			story_1_dropped_object();
			return;
		}
	}
	ram.palette_request_kind = PALETTE_REQUEST_SETS;
	vector_palette_request(0xF05u);
	blank_screen();
	ram.layer_a_scroll_x = 0xFFF0u;
	ram.layer_a_scroll_y = 0u;
	ram.map_scene = MAP_STORY_1;
	ram.map_area = 0u;
	vector_set_layer_modes();
	vector_draw_layer_strips(0u, 0x2Cu);
	vector_clear_layer_b();
	show_screen();
	ram.skip_wait = 0u;
	ram.palette_request_kind = PALETTE_REQUEST_EFFECT;
	ram.story_1_palette_effect = vector_palette_request(3u);
	vector_queue_sound(VOICE_HURT_HOMER);
	vector_clear_objects();
	object = story_put_object(story_1_street_text_start);
	object->y_speed = 0x180;
	ram.screen_shake_on = 1u;
	ram.screen_shake_kind = 1u;
	ram.scene_short_wait = 0x50u;
	ram.scene_countdown++;
}

/* Story 1, after 50 frames (or a button): stops the palette effect, draws both layers at their new
   places and shows the text again. */
void story_1_redraw(void)
{
	if (vector_check_skip(0x40u) == 0u)
	{
		if (--ram.scene_short_wait != 0u)
			return;
	}
	PALETTE_JOB(ram.story_1_palette_effect)->kind = 0u;
	ram.layer_b_scroll_x = 0xFFF0u;
	ram.layer_b_scroll_y = 0u;
	ram.map_area = 0u;
	blank_screen();
	vector_draw_layer_strips(1u, 0x24u);
	ram.layer_b_scroll_x = 0xF0u;
	ram.layer_a_scroll_x = 0x10u;
	ram.layer_a_scroll_y = 0x200u;
	ram.map_area = 1u;
	vector_draw_layer_strips(0u, 0x2Cu);
	show_screen();
	vector_clear_objects();
	story_put_object(story_1_redraw_text_start);
	ram.scene_countdown++;
}

/* Story 1's rising part: runs its current step; a button skips to the last part. */
void story_1_rise(void)
{
	if (vector_check_skip(0x40u))
	{
		ram.scene_state++;
		story_1_last_view();
		return;
	}
	switch (ram.scene_substate & 0x7Fu)
	{
	case STORY_1_RISE_START:
		story_1_rise_start();
		return;
	case STORY_1_RISE_SLOW_DOWN:
		story_1_rise_slow_down();
		return;
	case STORY_1_RISE_COAST:
		story_1_rise_coast();
		return;
	}
}

/* The first step of the rise: zeroes layer A's y offset, sets a scroll speed of minus 6 pixels a frame
   and plays a sound. */
void story_1_rise_start(void)
{
	ram.layer_a_offset_y = 0;
	ram.scene_layer_a_speed = -0x600;
	ram.layer_a_edges_on = 1u;
	ram.layer_rows_on = 1u;
	ram.draw_all_layer_edges = 1u;
	vector_queue_sound(SOUND_RISE);
	ram.scene_substate++;
}

/* Its step 1: layer A scrolls with the speed slowing down while the text rises; when the speed has run
   out, palette effect 4 and 98 frames more. */
void story_1_rise_slow_down(void)
{
	uint8_t speed_high = 0;

	OBJECT_NUMBER(14)->z_speed = 0x70;
	ram.scene_layer_a_speed += 0xA;
	speed_high = ram.scene_layer_a_speed >> 8;
	if (speed_high != 0u)
	{
		story_1_scroll_layer_a();
		return;
	}
	ram.palette_request_kind = PALETTE_REQUEST_EFFECT;
	vector_palette_request(4u);
	ram.scene_short_wait = 0x98u;
	ram.layer_a_offset_y = 0xE0;
	ram.scene_substate++;
}

/* Its step 2: for 98 frames layer A scrolls the other way, the text sinking; then the part ends. */
void story_1_rise_coast(void)
{
	if (--ram.scene_short_wait != 0u)
	{
		ram.scene_layer_a_speed += 0xA;
		OBJECT_NUMBER(14)->z_speed = -0x60;
		story_1_scroll_layer_a();
		return;
	}
	ram.layer_a_edges_on = 0u;
	ram.layer_rows_on = 0u;
	ram.draw_all_layer_edges = 0u;
	ram.scene_short_wait = 0x18u;
	ram.scene_countdown++;
}

/* Moves layer A's y scroll by the story's scroll speed. */
void story_1_scroll_layer_a(void)
{
	uint32_t moved_layer_a_y = 0;

	moved_layer_a_y = ((ram.layer_a_scroll_y << 8) | ram.layer_a_scroll_y_fraction) + ram.scene_layer_a_speed;
	ram.layer_a_scroll_y = moved_layer_a_y >> 8;
	ram.layer_a_scroll_y_fraction = moved_layer_a_y;
}

/* Story 1's panning part: runs its current step. */
void story_1_pan(void)
{
	switch (ram.scene_substate & 0x7Fu)
	{
	case STORY_1_PAN_RIGHT:
		story_1_pan_right();
		return;
	case STORY_1_PAN_WAIT:
		story_1_pan_wait();
		return;
	}
}

/* The first step of the pan: layer B scrolls 10 pixels a frame; when the wait ends, a text shows with a
   sound, for 64 frames. */
void story_1_pan_right(void)
{
	struct object *object = NULL;
	uint32_t moved_layer_b_x = 0;

	if (--ram.scene_short_wait != 0u)
	{
		moved_layer_b_x = ((ram.layer_b_scroll_x << 8) | ram.layer_b_scroll_x_fraction) + 0xA00u;
		ram.layer_b_scroll_x = moved_layer_b_x >> 8;
		ram.layer_b_scroll_x_fraction = moved_layer_b_x;
		return;
	}
	object = story_put_object(story_1_pan_text_start);
	object->z_speed = 0;
	vector_queue_sound(SOUND_LETTER_TAKEN);
	ram.scene_short_wait = 0x40u;
	ram.scene_substate++;
}

/* Its step 1: waits, then redraws for the last part. */
void story_1_pan_wait(void)
{
	if (--ram.scene_short_wait == 0u)
	{
		story_1_last_view();
		return;
	}
}

/* Draws both layers at the same new x position and shows the last text; the part ends. */
void story_1_last_view(void)
{
	ram.layer_a_scroll_x = 0x110u;
	ram.layer_a_scroll_y = 0u;
	ram.layer_b_scroll_x = 0x110u;
	ram.layer_b_scroll_y = 0u;
	blank_screen();
	ram.map_area = 0u;
	vector_draw_layer_strips(0u, 0x2Cu);
	vector_draw_layer_strips(1u, 0x2Cu);
	show_screen();
	vector_clear_objects();
	story_put_object(story_1_last_view_text_start);
	ram.scene_countdown++;
}

/* Story 1's last part: runs its current step; a button ends the story. */
void story_1_end(void)
{
	if (vector_check_skip(0x40u))
	{
		ram.scene_running = 0u;
		vector_clear_objects();
		ram.scene_countdown++;
		return;
	}
	switch (ram.scene_substate & 0x7Fu)
	{
	case STORY_1_END_START:
		story_1_end_start();
		return;
	case STORY_1_END_SOUNDS:
		story_1_end_sounds();
		return;
	case STORY_1_HIDE_TEXT:
	case STORY_1_HIDE_TEXT_2:
	case STORY_1_HIDE_TEXT_3:
	case STORY_1_HIDE_TEXT_4:
		story_1_hide_text();
		return;
	case STORY_1_SHOW_TEXT:
	case STORY_1_SHOW_TEXT_2:
	case STORY_1_SHOW_TEXT_3:
	case STORY_1_SHOW_TEXT_4:
		story_1_show_text();
		return;
	case STORY_1_FINISH:
		story_1_finish();
		return;
	}
}

/* Its first step: a wait of 20 frames. */
void story_1_end_start(void)
{
	ram.scene_short_wait = 0x20u;
	ram.scene_substate++;
}

/* The second step of the last part: plays three sounds and waits 56 frames. */
void story_1_end_sounds(void)
{
	ram.scene_short_wait = 0x38u;
	vector_queue_sound(VOICE_MAGGIE_HOMER);
	vector_queue_sound(VOICE_MAGGIE_BART);
	vector_queue_sound(VOICE_MAGGIE_LISA);
	ram.scene_substate++;
}

/* Hides the text after its wait, for 8 frames. */
void story_1_hide_text(void)
{
	if (--ram.scene_short_wait == 0u)
	{
		OBJECT_NUMBER(14)->flags = OBJECT_HIDDEN;
		ram.scene_short_wait = 8u;
		ram.scene_substate++;
	}
}

/* After its wait, shows the text again with a sound, for 8 frames (128 the last time): the text blinks
   four times. */
void story_1_show_text(void)
{
	if (--ram.scene_short_wait != 0u)
		return;
	vector_queue_sound(SOUND_CAR);
	OBJECT_NUMBER(14)->flags = OBJECT_SHOWN;
	ram.scene_short_wait = 8u;
	if (ram.scene_substate == STORY_1_SHOW_TEXT_4)
		ram.scene_short_wait = 0x80u;
	ram.scene_substate++;
}

/* After the last wait the story ends and its objects are cleared. */
void story_1_finish(void)
{
	if (--ram.scene_short_wait != 0u)
		return;
	ram.scene_running = 0u;
	vector_clear_objects();
	ram.scene_countdown++;
}

/* Runs the script of each of the four family members' objects, each by its own step. */
void story_1_family(void)
{
	struct object *object = NULL;
	uint8_t family_member = 0;

	object = OBJECT_NUMBER(0);
	for (family_member = 0u; family_member < 4u; family_member++)
	{
		switch (family_member & 0x7Fu)
		{
		case STORY_1_MARGE:
			object = story_1_marge(object);
			break;
		case STORY_1_HOMER:
			object = story_1_homer(object);
			break;
		case STORY_1_BART:
			object = story_1_bart(object);
			break;
		case STORY_1_LISA:
			object = story_1_lisa(object);
			break;
		}
		object = AFTER(object, 2);
	}
}

/* Marge's player object, shown with the Maggie set's kind: runs her current step. */
struct object *story_1_marge(struct object *object)
{
	switch (object->type & 0x7Fu)
	{
	case STORY_1_MARGE_WALKS_IN:
		return story_1_marge_walks_in();
	case 1:
		story_1_character_done();
		return object;
	}
	unreachable();
}

/* Puts her in at the right, walking left. */
struct object *story_1_marge_walks_in(void)
{
	struct object *object = NULL;

	object = story_put_object(story_1_marge_start);
	object->attributes = OBJECT_FACES_LEFT;
	object->x_speed = -0x100;
	object->type++;
	return object;
}

/* Homer's player object: runs his current step. */
struct object *story_1_homer(struct object *object)
{
	switch (object->type & 0x7Fu)
	{
	case STORY_1_HOMER_WALKS_IN:
		return story_1_homer_walks_in();
	case 1:
		story_1_homer_stops(object);
		return object;
	case 2:
		story_1_character_done();
		return object;
	}
	unreachable();
}

/* Puts Homer in at the right, walking left for 168 frames. */
struct object *story_1_homer_walks_in(void)
{
	struct object *object = NULL;

	object = story_put_object(story_1_homer_start);
	object->attributes = OBJECT_FACES_LEFT;
	object->x_speed = -0x100;
	object->action = 0xA8u;
	object->type++;
	return object;
}

/* After his walk Homer stops and changes animation. */
void story_1_homer_stops(struct object *object)
{
	if (--object->action == 0u)
	{
		object->animation = ANIMATION_RESTART | 0x51u;
		object->x_speed = 0;
		object->type++;
	}
}

/* Bart's player object: runs his current step. */
struct object *story_1_bart(struct object *object)
{
	switch (object->type & 0x7Fu)
	{
	case STORY_1_BART_WALKS_IN:
		return story_1_bart_walks_in();
	case 1:
		story_1_character_done();
		return object;
	}
	unreachable();
}

/* Puts him in at the right, walking left. */
struct object *story_1_bart_walks_in(void)
{
	struct object *object = NULL;

	object = story_put_object(story_1_bart_start);
	object->attributes = OBJECT_FACES_LEFT;
	object->x_speed = -0x100;
	object->type++;
	return object;
}

/* Lisa's player object: runs her current step. */
struct object *story_1_lisa(struct object *object)
{
	switch (object->type & 0x7Fu)
	{
	case STORY_1_LISA_WALKS_IN:
		return story_1_lisa_walks_in();
	case 1:
		story_1_character_done();
		return object;
	}
	unreachable();
}

/* Puts her in at the right, walking left. */
struct object *story_1_lisa_walks_in(void)
{
	struct object *object = NULL;

	object = story_put_object(story_1_lisa_start);
	object->attributes = OBJECT_FACES_LEFT;
	object->x_speed = -0x100;
	object->type++;
	return object;
}

/* A story character's script has ended: nothing more. */
void story_1_character_done(void)
{
}

/* Runs the scripts of Smithers and his two goons, each facing the way it moves. */
void story_1_runners(void)
{
	struct object *object = NULL;
	uint8_t runner_number = 0;

	object = OBJECT_NUMBER(15);
	for (runner_number = 0u; runner_number < 3u; runner_number++)
	{
		switch (runner_number & 0x7Fu)
		{
		case STORY_1_SMITHERS:
			object = story_1_smithers(object);
			break;
		case STORY_1_FIRST_GOON:
			object = story_1_first_goon(object);
			break;
		case STORY_1_SECOND_GOON:
			object = story_1_second_goon(object);
			break;
		}
		object->attributes &= ~OBJECT_FACES_LEFT;
		if (object->x_speed < 0)
			object->attributes |= OBJECT_FACES_LEFT;
		object = AFTER(object, 1);
	}
}

/* Smithers in the story: runs his current step. */
struct object *story_1_smithers(struct object *object)
{
	switch (object->type & 0x7Fu)
	{
	case STORY_1_SMITHERS_RUNS_IN:
		return story_1_smithers_runs_in();
	case 1:
		story_1_smithers_collide(object);
		return object;
	case 2:
		story_1_smithers_drop(object);
		return object;
	case 3:
		story_1_smithers_run_off(object);
		return object;
	case 4:
		story_1_smithers_gone();
		return object;
	}
	unreachable();
}

/* Puts him in running left fast. */
struct object *story_1_smithers_runs_in(void)
{
	struct object *object = NULL;

	object = story_put_object(story_1_smithers_start);
	object->x_speed = -0x200;
	object->action_step = 0xA0u;
	object->attributes = OBJECT_FACES_LEFT | OBJECT_PRIORITY_2;
	object->type++;
	return object;
}

/* When Smithers reaches x 160, he stops a little further back and changes animation. */
void story_1_smithers_collide(struct object *object)
{
	if ((int16_t)object->x <= 0xA0)
	{
		object->animation = ANIMATION_RESTART | 0xDu;
		object->attributes = OBJECT_OWN_COLOUR | 8u;
		object->x_speed = 0;
		object->y -= 8;
		object->type++;
	}
}

/* When his animation ends, Smithers lets go of an object and changes animation. */
void story_1_smithers_drop(struct object *object)
{
	if ((object->animation_flags & ANIMATION_ENDED) == 0u)
		return;
	object->attributes = 0u;
	story_put_object(story_1_smithers_drop_start);
	object->animation = ANIMATION_RESTART;
	object->type++;
}

/* Smithers runs off along a curve, his heading turning a little each frame, then straight right. */
void story_1_smithers_run_off(struct object *object)
{
	uint8_t old_heading = 0;

	old_heading = object->action_step;
	object->action_step = old_heading + 2u;
	if ((uint8_t)(old_heading + 2u) < old_heading)
	{
		object->x_speed = 0x200;
		object->y_speed = 0;
		object->type++;
		return;
	}
	vector_set_speed_by_direction(object, object->action_step, 0x40u);
}

/* Smithers' script has ended: nothing more. */
void story_1_smithers_gone(void)
{
}

/* The first of Smithers' goons: runs its current step. */
struct object *story_1_first_goon(struct object *object)
{
	switch (object->type & 0x7Fu)
	{
	case STORY_1_FIRST_GOON_APPEARS:
		return story_1_first_goon_appears();
	case 1:
		story_1_goon_start_running(object);
		return object;
	case 2:
		story_1_goon_run_off(object);
		return object;
	case 3:
		story_1_goon_gone();
		return object;
	}
	unreachable();
}

/* Puts the first goon in standing, to wait 96 frames and then set off in its direction. */
struct object *story_1_first_goon_appears(void)
{
	struct object *object = NULL;

	object = story_put_object(story_1_first_goon_start);
	object->action = 0x60u;
	object->action_step = 0xA0u;
	object->type++;
	return object;
}

/* The second of Smithers' goons: runs its current step. */
struct object *story_1_second_goon(struct object *object)
{
	switch (object->type & 0x7Fu)
	{
	case STORY_1_SECOND_GOON_APPEARS:
		return story_1_second_goon_appears();
	case 1:
		story_1_goon_start_running(object);
		return object;
	case 2:
		story_1_goon_run_off(object);
		return object;
	case 3:
		story_1_goon_gone();
		return object;
	}
	unreachable();
}

/* Puts it in standing, to wait 60 frames and set off to the direction 80. */
struct object *story_1_second_goon_appears(void)
{
	struct object *object = NULL;

	object = story_put_object(story_1_second_goon_start);
	object->action = 0x60u;
	object->action_step = 0x80u;
	object->type++;
	return object;
}

/* After its wait the goon starts running. */
void story_1_goon_start_running(struct object *object)
{
	if (--object->action == 0u)
	{
		object->animation = ANIMATION_RESTART | 0x10u;
		object->type++;
	}
}

/* Runs off along a curve (its direction turning by 2 a frame), then straight right. */
void story_1_goon_run_off(struct object *object)
{
	uint8_t old_heading = 0;

	old_heading = object->action_step;
	object->action_step = old_heading + 2u;
	if ((uint8_t)(old_heading + 2u) < old_heading)
	{
		object->x_speed = 0x200;
		object->y_speed = 0;
		object->type++;
		return;
	}
	vector_set_speed_by_direction(object, object->action_step, 0x20u);
}

/* A goon's script has ended: nothing more. */
void story_1_goon_gone(void)
{
}

/* The story's text: runs its current step. */
void story_1_text(void)
{
	switch (OBJECT_NUMBER(14)->type & 0x7Fu)
	{
	case STORY_1_TEXT_APPEARS:
		story_1_text_appears();
		return;
	case STORY_1_TEXT_SOUND:
		story_1_text_sound(OBJECT_NUMBER(14));
		return;
	case STORY_1_TEXT_GOES:
		story_1_text_goes(OBJECT_NUMBER(14));
		return;
	case STORY_1_TEXT_GONE:
		story_1_text_gone();
		return;
	}
}

/* Puts in a text for 32 frames. */
void story_1_text_appears(void)
{
	struct object *object = NULL;

	object = story_put_object(story_1_text_start);
	object->action = 0x20u;
	object->type++;
}

/* Holds the text's animation and, after its 32 frames, plays a sound. */
void story_1_text_sound(struct object *object)
{
	object->animation_flags |= ANIMATION_HELD;
	if (--object->action != 0u)
		return;
	vector_queue_sound(SOUND_STORY_TEXT);
	object->type++;
}

/* The text is gone at its animation's end. */
void story_1_text_goes(struct object *object)
{
	if ((object->animation_flags & ANIMATION_ENDED) != 0u)
	{
		object->flags = OBJECT_FREE;
		object->type++;
	}
}

/* The text's script has ended: nothing more. */
void story_1_text_gone(void)
{
}

/* What Smithers lets go of, while it is there: runs its current step. */
void story_1_dropped_object(void)
{
	struct object *object = NULL;

	object = OBJECT_NUMBER(8);
	if (OBJECT_NUMBER(8)->flags == OBJECT_FREE)
		return;
	switch (object->type & 0x7Fu)
	{
	case STORY_1_DROPPED_OBJECT_FALL:
		story_1_dropped_object_fall(object);
		return;
	case STORY_1_DROPPED_OBJECT_GONE:
		story_1_dropped_object_gone(object);
		return;
	}
}

/* The dropped object falls with gravity; on landing it crashes, with a sound. */
void story_1_dropped_object_fall(struct object *object)
{
	if (vector_apply_gravity(object) == 0u)
		return;
	vector_queue_sound(SOUND_EXPLOSION);
	object->animation = ANIMATION_RESTART | 0xAu;
	object->type++;
}

/* Gone at its animation's end. */
void story_1_dropped_object_gone(struct object *object)
{
	if ((object->animation_flags & ANIMATION_ENDED) != 0u)
		object->flags = OBJECT_FREE;
}

/* Puts in an object from a story record (which object, its kind, animation and x, y and z) and returns
   it. */
struct object *story_put_object(const struct story_object_start *record)
{
	struct object *object = NULL;

	object = OBJECT(record->object);
	object->animation_flags = ANIMATION_DRAW_NOW;
	object->flags = OBJECT_SHOWN;
	object->kind = record->kind;
	object->animation = record->animation | ANIMATION_RESTART;
	object->x = record->x;
	object->y = record->y;
	object->z = record->z;
	return object;
}
