/**
 *    Name:        attract/high_scores.c
 *    Description: the attract's high score table
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* The attract's high score table: puts its heading, then clears the objects' sprites and sets the page's
   time (192 frames). */
void high_scores_set_up(void)
{
	OBJECT_NUMBER(14)->flags = OBJECT_SHOWN;
	OBJECT_NUMBER(14)->animation_flags = ANIMATION_HELD;
	OBJECT_NUMBER(14)->kind = KIND_POLICE_CAR_AND_DOORS;
	OBJECT_NUMBER(14)->animation = ANIMATION_RESTART | 0x1Fu;
	OBJECT_NUMBER(14)->x = 0x138u;
	OBJECT_NUMBER(14)->y = 0x98;
	high_scores_clear_sprites();
}

/* The attract's high score table: clears the objects' sprites and sets the page's time (192 frames). */
void high_scores_clear_sprites(void)
{
	reserve_objects_for_sprites(OBJECT_NUMBER(0), 8u);
	ram.scene_timer = (ram.scene_timer & 0xFFu) | 0xC000u;
	ram.game_step++;
}

/* The attract's high score table: shows places 1 to 5; when its time is up, starts the wavy exit with
   its sound. */
void high_scores_show_first(void)
{
	uint8_t wait_left = 0;

	OBJECT_NUMBER(14)->animation_flags = ANIMATION_HELD;
	high_scores_print_entries(1u);
	wait_left = ram.scene_timer >> 8;
	ram.scene_timer -= 0x100u;
	if (wait_left != 1u)
		return;
	scroll_layer_a_by_lines(1u);
	ram.scene_timer = (ram.scene_timer & 0xFFu) | 0x8000u;
	vector_queue_sound(SOUND_WAVE_OUT);
	ram.game_step++;
}

/* The attract's high score table: waves the page line by line and wobbles its sprites' height, then
   clears them. */
void high_scores_wave_out(void)
{
	struct sprite_entry *sprite = NULL;
	uint8_t wait_left = 0;
	uint16_t row_scroll = 0, row = 0;

	wait_left = ram.scene_timer >> 8;
	ram.scene_timer -= 0x100u;
	if (wait_left == 1u)
	{
		vector_queue_sound(SOUND_STOP);
		scroll_layer_a_by_lines(0u);
		vector_clear_sprites();
		ram.game_step++;
		return;
	}
	row = 0u;
	ram.wave_lines_left = 0u;
	ram.table_wave_offset = 0xDu * ram.frame_count;
	do
	{
		row_scroll = 0xDu * ram.table_wave_offset - 0x7001u;
		set_line_scroll(row, ((row_scroll & 1u) << 8) | (row_scroll >> 8));
		row++;
		ram.table_wave_offset = row_scroll;
	} while (--ram.wave_lines_left != 0u);
	ram.table_wave_offset = 0xDu * ram.frame_count;
	sprite = SPRITE_ENTRY(MEMORY_SPRITES);
	while (sprite->flags != 0u)
	{
		sprite->zoom_x = 0xDu * ram.table_wave_offset;
		if (sprite->zoom_x < 0x30u)
			sprite->zoom_x = 0x30u;
		sprite = AFTER(sprite, 1);
	}
}

/* The attract's high score table: shows places 6 to 10; when its time is up, starts the wavy exit. */
void high_scores_show_second(void)
{
	uint8_t wait_left = 0;

	OBJECT_NUMBER(14)->animation_flags = ANIMATION_HELD;
	high_scores_print_entries(6u);
	wait_left = ram.scene_timer >> 8;
	ram.scene_timer -= 0x100u;
	if (wait_left != 1u)
		return;
	scroll_layer_a_by_lines(1u);
	ram.scene_timer = (ram.scene_timer & 0xFFu) | 0x8000u;
	vector_queue_sound(SOUND_WAVE_OUT);
	ram.game_step++;
}

/* The attract's high score table: fades the colours out. */
void high_scores_fade_out(void)
{
	ram.palette_request_kind = PALETTE_REQUEST_BACKGROUND_COLOUR;
	vector_palette_request(0u);
	vector_clear_layer_a();
	ram.scene_timer = (ram.scene_timer & 0xFFu) | 0x4000u;
	ram.game_step++;
}

/* The attract's high score table: after the fade, clears the objects and goes on to the attract's next
   part. */
void high_scores_end(void)
{
	uint8_t wait_left = 0;

	OBJECT_NUMBER(14)->animation_flags = ANIMATION_HELD;
	wait_left = ram.scene_timer >> 8;
	ram.scene_timer -= 0x100u;
	if (wait_left != 1u)
		return;
	vector_clear_objects();
	ram.mode_phase++;
	ram.game_step = 0u;
	ram.step_phase = 0u;
	ram.step_subphase = 0u;
	ram.step_countdown = 0u;
}

/* The high score table: prints five entries, numbered from the given place: place, initials, score and
   the player's little animated face. */
void high_scores_print_entries(uint8_t first_place)
{
	struct high_score_record *score_record = NULL;
	uint8_t icon_frame = 0, letter = 0, colour = 0, place_tens = 0;
	const uint8_t *icons = NULL;
	struct byte_variable *initial_at = NULL;
	struct sprite_entry *sprite = NULL;
	uint16_t digits_shifted = 0;

	sprite = SPRITE_ENTRY(MEMORY_SPRITES);
	score_record = AFTER(HIGH_SCORE_RECORD(ADDRESS(&ram.high_scores)), (uint8_t)(first_place - 1u));
	ram.table_place = first_place;
	ram.sprite_text_x = 0x88u;
	ram.sprite_text_y = 0x130u;
	for (ram.table_entries_left = 5u; ram.table_entries_left != 0u; ram.table_entries_left--)
	{
		place_tens = ram.table_place >> 4;
		if (place_tens != 0u)
			sprite = print_sprite_letter(sprite, place_tens + 0x30u, 0u);
		ram.sprite_text_x += 0x10u;
		sprite = print_sprite_letter(sprite, (ram.table_place & 0xFu) + 0x30u, 0u);
		ram.sprite_text_x = 0xB8u;
		initial_at = BYTE_VARIABLE(ADDRESS(&score_record->initial_1));
		for (ram.table_characters_left = 3u; ram.table_characters_left != 0u; ram.table_characters_left--)
		{
			letter = initial_at->value;
			colour = 0u;
			initial_at = AFTER(initial_at, 1);
			sprite = print_sprite_letter(sprite, letter, colour);
			ram.sprite_text_x += 0x10u;
		}
		ram.sprite_text_x = 0xE0u;
		ram.table_characters_left = 4u;
		digits_shifted = score_record->score;
		ram.table_digit_shown = 0u;
		do
		{
			if (ram.table_digit_shown != 0u || ram.table_characters_left == 1u || (((digits_shifted & ~0xFFu) >> 8) & ~0xFu) != 0u)
			{
				sprite = print_sprite_letter(sprite, (digits_shifted >> 12) + 0x30u, 0u);
				ram.table_digit_shown++;
			}
			digits_shifted = digits_shifted << 4;
			ram.sprite_text_x += 0x10u;
		} while (--ram.table_characters_left != 0u);
		ram.sprite_text_x = 0x128u;
		icons = high_score_icons;
		icon_frame = (uint8_t)((ADDRESS(sprite) >> 3) + ram.frame_count) >> 4;
		if ((icon_frame & 4u) == 0u)
			icon_frame = 0u;
		sprite = print_sprite_letter(sprite, (icon_frame & 3u) + icons[score_record->icon], 0u);
		ram.sprite_text_x = 0x88u;
		ram.sprite_text_y -= 0x18u;
		ram.table_place = bcd_add8(ram.table_place, 1u);
		score_record = AFTER(score_record, 1);
	}
}

/* Puts a letter as a sprite of the given colour at the current place, into the next free sprite. */
struct sprite_entry *print_sprite_letter(struct sprite_entry *sprite, uint8_t letter, uint8_t colour_2)
{
	ram.sprite_text_code = (sprite_font_code_high[0] << 8) | sprite_font_codes[letter - 0x30];
	sprite = put_sprite(sprite, colour_2);
	return sprite;
}

/* Unused: would put a sprite code taken from a table, colour 15, into the next sprite. */
void unused_print_sprite_code(const uint16_t *sprite_codes, struct sprite_entry *sprite)
{
	ram.sprite_text_code = sprite_codes[ram.sprite_code_index];
	put_sprite(sprite, 0xFu);
}

/* Writes a sprite straight into the sprites: the code, the current place, the given colour, at normal
   size; then moves on to the next sprite. */
struct sprite_entry *put_sprite(struct sprite_entry *sprite, uint16_t colour)
{
	sprite->flags = (colour >> 8) | 0x80u;
	sprite->priority_and_colour = colour | 0x20u;
	sprite->code = ram.sprite_text_code;
	sprite->x = ram.sprite_text_x;
	sprite->y = ram.sprite_text_y;
	sprite->zoom_y_word = 0x40u;
	sprite->zoom_x_word = 0x40u;
	sprite = AFTER(sprite, 1);
	return sprite;
}

/* The attract's high score step, by mode_phase */
void attract_high_scores(void)
{
	switch (ram.mode_phase & 0x7Fu)
	{
	case HIGH_SCORES_START:
		high_scores_start();
		return;
	case HIGH_SCORES_DRAW_BACKGROUND:
		high_scores_draw_background();
		return;
	case HIGH_SCORES_SHOW:
		high_scores_show();
		return;
	case HIGH_SCORES_CLOSE:
		high_scores_close();
		return;
	}
}

/* Starts the high score screen: queues the tile layers' clear, sets the background colour, the scroll
   and the palettes */
void high_scores_start(void)
{
	queue_job(0u, 0u);
	ram.palette_request_kind = PALETTE_REQUEST_BACKGROUND_COLOUR;
	palette_request(0u);
	ram.layer_a_scroll_x = 0xFFF0u;
	ram.layer_b_scroll_x = 0xFFF0u;
	ram.palette_request_kind = PALETTE_REQUEST_SETS;
	palette_request(0xF01u);
	ram.attract_timer = 0x40u;
	ram.mode_phase++;
}

/* Once the layers are clear, draws the high score screen's background map on both tile layers. */
void high_scores_draw_background(void)
{
	if (ram.layer_clear_pending != 0u)
		return;
	ram.map_scene = MAP_HIGH_SCORES;
	ram.map_area = 0u;
	set_area_tile_banks();
	blank_screen();
	draw_layer_columns(0u, 0x26u);
	draw_layer_columns(1u, 0x26u);
	show_screen();
	ram.palette_request_kind = PALETTE_REQUEST_BACKGROUND_COLOUR;
	palette_request(0x7A53u);
	ram.mode_phase++;
}

/* Runs the high score table for the frame, by its current game step. */
void high_scores_show(void)
{
	ram.window_bank = ENDING_DATA;
	switch (ram.game_step & 0x7Fu)
	{
	case HIGH_SCORES_SET_UP:
		high_scores_set_up();
		return;
	case HIGH_SCORES_SHOW_FIRST:
		high_scores_show_first();
		return;
	case HIGH_SCORES_WAVE_OUT:
	case HIGH_SCORES_WAVE_OUT_2:
		high_scores_wave_out();
		return;
	case HIGH_SCORES_CLEAR_SPRITES:
		high_scores_clear_sprites();
		return;
	case HIGH_SCORES_SHOW_SECOND:
		high_scores_show_second();
		return;
	case HIGH_SCORES_FADE_OUT:
		high_scores_fade_out();
		return;
	case HIGH_SCORES_END:
		high_scores_end();
		return;
	}
}

/* Ends the high score screen: the background colour, the sprites, the palettes and the scroll reset, and
   the attract's next step */
void high_scores_close(void)
{
	ram.palette_request_kind = PALETTE_REQUEST_BACKGROUND_COLOUR;
	palette_request(0u);
	clear_sprites();
	ram.palette_request_kind = PALETTE_REQUEST_SETS;
	palette_request(0xF00u);
	ram.layer_a_scroll_x = 0u;
	ram.layer_b_scroll_x = 0u;
	ram.mode_step++;
	ram.mode_phase = WARNING_SKIP;
	ram.game_step = 0u;
	ram.step_phase = 0u;
	ram.step_subphase = 0u;
	ram.step_countdown = 0u;
}
