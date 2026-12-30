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
	OBJECT_NUMBER(14)->animation = ANIMATION_RESTART | 31;
	OBJECT_NUMBER(14)->x = 312;
	OBJECT_NUMBER(14)->y = 152;
	high_scores_clear_sprites();
}

/* The attract's high score table: clears the objects' sprites and sets the page's time (192 frames). */
void high_scores_clear_sprites(void)
{
	reserve_objects_for_sprites(OBJECT_NUMBER(0), 8);
	ram.page_wait = 192;
	ram.game_step++;
}

/* When the table's time is up, starts its wavy exit with its sound. */
static void high_scores_start_wave(void)
{
	if (--ram.page_wait != 0)
		return;
	scroll_layer_a_by_lines(true);
	ram.page_wait = 128;
	vector_queue_sound(SOUND_WAVE_OUT);
	ram.game_step++;
}

/* The attract's high score table: shows places 1 to 5; when its time is up, starts the wavy exit with
   its sound. */
void high_scores_show_first(void)
{
	OBJECT_NUMBER(14)->animation_flags = ANIMATION_HELD;
	high_scores_print_entries(1);
	high_scores_start_wave();
}

/* The attract's high score table: waves the page line by line and wobbles its sprites' height, then
   clears them. */
void high_scores_wave_out(void)
{
	if (--ram.page_wait == 0)
	{
		vector_queue_sound(SOUND_STOP);
		scroll_layer_a_by_lines(false);
		vector_clear_sprites();
		ram.game_step++;
		return;
	}
	uint16_t row = 0;
	ram.wave_lines_left = 0;
	ram.table_wave_offset = 13 * ram.frame_count;
	do
	{
		uint16_t row_scroll = 13 * ram.table_wave_offset - 0x7001;

		set_line_scroll(row, ((row_scroll & 1) << 8) | (row_scroll >> 8));
		row++;
		ram.table_wave_offset = row_scroll;
	} while (--ram.wave_lines_left != 0);
	ram.table_wave_offset = 13 * ram.frame_count;
	struct sprite_entry *sprite = SPRITE_ENTRY_NUMBER(0);
	while (sprite->flags != 0)
	{
		sprite->zoom_x = 13 * ram.table_wave_offset;
		if (sprite->zoom_x < (NORMAL_SIZE * 3) / 4)
			sprite->zoom_x = (NORMAL_SIZE * 3) / 4;
		sprite = AFTER(sprite, 1);
	}
}

/* The attract's high score table: shows places 6 to 10; when its time is up, starts the wavy exit. */
void high_scores_show_second(void)
{
	OBJECT_NUMBER(14)->animation_flags = ANIMATION_HELD;
	high_scores_print_entries(6);
	high_scores_start_wave();
}

/* The attract's high score table: fades the colours out. */
void high_scores_fade_out(void)
{
	ram.palette_request_kind = PALETTE_REQUEST_BACKGROUND_COLOUR;
	vector_palette_request(0);
	vector_clear_layer_a();
	ram.page_wait = 64;
	ram.game_step++;
}

/* The attract's high score table: after the fade, clears the objects and goes on to the attract's next
   part. */
void high_scores_end(void)
{
	OBJECT_NUMBER(14)->animation_flags = ANIMATION_HELD;
	if (--ram.page_wait != 0)
		return;
	vector_clear_objects();
	ram.mode_phase++;
	ram.game_step = 0;
	ram.step_phase = 0;
	ram.step_subphase = 0;
	ram.step_countdown = 0;
}

/* The high score table: prints five entries, numbered from the given place: place, initials, score and
   the player's little animated face. */
void high_scores_print_entries(uint8_t first_place)
{
	struct sprite_entry *sprite = SPRITE_ENTRY_NUMBER(0);
	struct high_score_record *score_record = HIGH_SCORE_RECORD_NUMBER((uint8_t)(first_place - 1));

	ram.table_place = first_place;
	ram.sprite_text_x = 136;
	ram.sprite_text_y = 304;
	for (ram.table_entries_left = 5; ram.table_entries_left != 0; ram.table_entries_left--)
	{
		uint8_t place_tens = ram.table_place >> 4;

		if (place_tens != 0)
			sprite = print_sprite_letter(sprite, place_tens + '0', 0);
		ram.sprite_text_x += 16;
		sprite = print_sprite_letter(sprite, (ram.table_place & 0xFu) + '0', 0);
		ram.sprite_text_x = 184;
		struct byte_variable *initial_at = BYTE_VARIABLE(ADDRESS(&score_record->initial_1));
		for (ram.table_characters_left = 3; ram.table_characters_left != 0; ram.table_characters_left--)
		{
			uint8_t letter = initial_at->value;

			initial_at = AFTER(initial_at, 1);
			sprite = print_sprite_letter(sprite, letter, 0);
			ram.sprite_text_x += 16;
		}
		ram.sprite_text_x = 224;
		ram.table_characters_left = 4;
		uint16_t digits_shifted = score_record->score;
		ram.table_digit_shown = 0;
		do
		{
			if (ram.table_digit_shown || ram.table_characters_left == 1 || (((digits_shifted & ~0xFF) >> 8) & ~0xF))
			{
				sprite = print_sprite_letter(sprite, (digits_shifted >> 12) + '0', 0);
				ram.table_digit_shown++;
			}
			digits_shifted <<= 4;
			ram.sprite_text_x += 16;
		} while (--ram.table_characters_left != 0);
		ram.sprite_text_x = 296;
		uint8_t icon_frame = (uint8_t)((ADDRESS(sprite) >> 3) + ram.frame_count) >> 4;
		if (!(icon_frame & 4))
			icon_frame = 0;
		sprite = print_sprite_letter(sprite, (icon_frame & 3) + high_score_icons[score_record->icon], 0);
		ram.sprite_text_x = 136;
		ram.sprite_text_y -= 24;
		ram.table_place = bcd_add8(ram.table_place, 1);
		score_record = AFTER(score_record, 1);
	}
}

/* Puts a letter as a sprite of the given colour at the current place, into the next free sprite. */
struct sprite_entry *print_sprite_letter(struct sprite_entry *sprite, uint8_t letter, uint8_t colour_2)
{
	ram.sprite_text_code = (sprite_font_code_high[0] << 8) | sprite_font_codes[letter - '0'];
	return put_sprite(sprite, colour_2);
}

/* Unused: would put a sprite code taken from a table, colour 15, into the next sprite. */
void unused_print_sprite_code(const uint16_t *sprite_codes, struct sprite_entry *sprite)
{
	ram.sprite_text_code = sprite_codes[ram.sprite_code_index];
	put_sprite(sprite, 0xF);
}

/* Writes a sprite straight into the sprites: the code, the current place, the given colour, at normal
   size; then moves on to the next sprite. */
struct sprite_entry *put_sprite(struct sprite_entry *sprite, uint16_t colour)
{
	sprite->flags = (colour >> 8) | 0x80;
	sprite->priority_and_colour = colour | 0x20;
	sprite->code = ram.sprite_text_code;
	sprite->x = ram.sprite_text_x;
	sprite->y = ram.sprite_text_y;
	sprite->zoom_y_word = NORMAL_SIZE;
	sprite->zoom_x_word = NORMAL_SIZE;
	return AFTER(sprite, 1);
}

/* The attract's high score step, by mode_phase */
void attract_high_scores(void)
{
	switch (ram.mode_phase & 0x7F)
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
	queue_job(0, 0);
	ram.palette_request_kind = PALETTE_REQUEST_BACKGROUND_COLOUR;
	palette_request(0);
	ram.layer_a_scroll_x = -16;
	ram.layer_b_scroll_x = -16;
	ram.palette_request_kind = PALETTE_REQUEST_SETS;
	palette_request((0xF << 8) | 1);
	ram.attract_timer = 64;
	ram.mode_phase++;
}

/* Once the layers are clear, draws the high score screen's background map on both tile layers. */
void high_scores_draw_background(void)
{
	if (ram.layer_clear_pending)
		return;
	ram.map_scene = MAP_HIGH_SCORES;
	draw_map_screen();
	show_screen();
	ram.palette_request_kind = PALETTE_REQUEST_BACKGROUND_COLOUR;
	palette_request(0x7A53);
	ram.mode_phase++;
}

/* Runs the high score table for the frame, by its current game step. */
void high_scores_show(void)
{
	switch (ram.game_step & 0x7F)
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
	palette_request(0);
	clear_sprites();
	ram.palette_request_kind = PALETTE_REQUEST_SETS;
	palette_request(0xF << 8);
	ram.layer_a_scroll_x = 0;
	ram.layer_b_scroll_x = 0;
	ram.mode_step++;
	ram.mode_phase = WARNING_SKIP;
	ram.game_step = 0;
	ram.step_phase = 0;
	ram.step_subphase = 0;
	ram.step_countdown = 0;
}
