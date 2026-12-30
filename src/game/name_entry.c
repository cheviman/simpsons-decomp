/**
 *    Name:        game/name_entry.c
 *    Description: the name entry for a high score
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Runs the high scores' name entry by its state: set up, the players typing their initials, a last wait,
   then the scores saved; returns nonzero when done. */
bool name_entry(void)
{
	switch (ram.name_entry_state & 0x7F)
	{
	case NAME_ENTRY_SET_UP:
		return name_entry_set_up();
	case NAME_ENTRY_TYPE_INITIALS:
		return name_entry_type_initials();
	case NAME_ENTRY_LINGER:
		return name_entry_linger();
	}
	unreachable();
}

/* Prints a digit of a score, a 0 before the first other digit as a blank. Gives where the next sprite goes. */
static struct sprite_entry *name_entry_print_score_digit(struct sprite_entry *sprite, uint8_t digit)
{
	if (digit == 0)
	{
		if (--ram.entry_digit_state == 0)
			digit = 0x10;
	}
	sprite = name_entry_print_tall_letter(sprite, digit + '0', 0xA + ram.entry_player);
	ram.sprite_text_x += 16;
	return sprite;
}

/* Finds each player's place in the high score table, in the order of their scores; past the tenth there is
   none. */
static void name_entry_find_places(void)
{
	struct name_entry_rank *ranked = NAME_ENTRY_RANK_NUMBER(0);

	for (ram.players_ranked = 0; ram.players_ranked != 4; ram.players_ranked++)
	{
		const struct name_entry_player *player_record = DATA_OF(ENDING_DATA, struct name_entry_player, name_entry_player_records[ranked->player]);
		struct name_entry_slot *no_place_entry = NAME_ENTRY_SLOT_NUMBER(ranked->player);
		uint8_t place = vector_high_score_rank(name_entry_player_score_of(player_record)->value);

		place += ram.players_ranked;
		if (place > 9)
		{
			ranked->place = -1;
			ranked = AFTER(ranked, 1);
			no_place_entry->place = 0xFF;
		}
		else
		{
			ranked->place = place;
			ranked = AFTER(ranked, 1);
			no_place_entry->place = place;
		}
		set_name_entry_slot_sprites(no_place_entry, name_entry_player_sprites_of(player_record));
	}
}

/* Draws the column of a player who made the table: its face, its place and its score. */
static void name_entry_draw_column(const struct name_entry_player *player_record, struct name_entry_slot *entry, struct sprite_entry *sprite)
{
	name_entry_draw_picture(0, ram.entry_player);
	name_entry_draw_picture(ram.entry_player, 4 + ram.entry_player);
	ram.sprite_text_x = player_record->place_x;
	ram.sprite_text_y = player_record->place_y;
	ram.entry_digit_state = bcd_add8(entry->place, 1);
	uint8_t place_tens = ram.entry_digit_state >> 4;
	if (place_tens != 0)
		sprite = print_sprite_letter(sprite, place_tens + '0', 0xA + ram.entry_player);
	ram.sprite_text_x += 16;
	sprite = print_sprite_letter(sprite, (ram.entry_digit_state & 0xFu) + '0', 0xA + ram.entry_player);
	ram.sprite_text_x += 16;
	const struct place_suffix *suffix = &place_suffixes[entry->place];
	sprite = print_sprite_letter(sprite, suffix->first, 0xA + ram.entry_player);
	ram.sprite_text_x += 16;
	sprite = print_sprite_letter(sprite, suffix->second, 0xA + ram.entry_player);
	ram.entry_digit_state = 0;
	player_record = DATA_OF(ENDING_DATA, struct name_entry_player, ram.entry_player_record);
	ram.sprite_text_x = player_record->score_x;
	ram.sprite_text_y = player_record->score_y;
	ram.entry_digit_state++;
	sprite = name_entry_print_score_digit(sprite, ram.entry_score >> 12);
	ram.entry_digit_state++;
	sprite = name_entry_print_score_digit(sprite, (ram.entry_score >> 8) & 0xF);
	ram.entry_digit_state++;
	sprite = name_entry_print_score_digit(sprite, (uint8_t)ram.entry_score >> 4);
	name_entry_print_tall_letter(sprite, (ram.entry_score & 0xFu) + '0', ram.entry_player + 0xA);
}

/* Starts every player's initials at the letter A. */
static void name_entry_start_initials(void)
{
	struct name_initials *player_initials = NAME_INITIALS_NUMBER(0);

	for (ram.entry_player = 4; ram.entry_player != 0; ram.entry_player--)
	{
		player_initials->initial_1 = 'A';
		player_initials->initial_2 = '@';
		player_initials->initial_3 = '@';
		player_initials = AFTER(player_initials, 1);
	}
}

/* Puts in the seven Maggies that walk along the bottom. */
static void name_entry_put_maggies(void)
{
	ram.maggie_x_offset = 0;
	struct object *object = OBJECT_NUMBER(8);
	for (ram.entry_player = 7; ram.entry_player != 0; ram.entry_player--)
	{
		object->flags = OBJECT_SHOWN;
		object->attributes = OBJECT_PRIORITY_2;
		object->kind = KIND_MAGGIE;
		object->animation = 1;
		object->x = 48 + ram.maggie_x_offset;
		object->y = 160;
		object->x_speed = PIXELS(1);
		ram.maggie_x_offset += 48;
		object = AFTER(object, 1);
	}
}

/* The name entry: ranks the players by score, draws each one who made the table a column with its face,
   place and score, starts its initials at the letter A, and sets Maggies walking along the bottom. */
bool name_entry_set_up(void)
{
	reserve_objects_for_sprites(OBJECT_NUMBER(0), 8);
	name_entry_rank_players();
	name_entry_find_places();
	struct name_entry_slot *entry = NAME_ENTRY_SLOT_NUMBER(0);
	for (ram.entry_player = 0; ram.entry_player != 4; ram.entry_player++)
	{
		ram.entry_player_record = name_entry_player_records[ram.entry_player];
		const struct name_entry_player *player_record = DATA_OF(ENDING_DATA, struct name_entry_player, ram.entry_player_record);
		struct sprite_entry *sprite = name_entry_player_sprites_of(player_record);
		ram.entry_score = name_entry_player_score_of(player_record)->value;
		if (!(entry->place & 0x80))
			name_entry_draw_column(player_record, entry, sprite);
		entry = AFTER(entry, 1);
	}
	name_entry_start_initials();
	name_entry_put_maggies();
	ram.name_entry_time = 0;
	ram.name_entry_state++;
	return false;
}

/* The players type their initials until all are done or the time (1,792 frames) runs out, with the sound
   stopped near the end. */
bool name_entry_type_initials(void)
{
	int16_t timer = ram.name_entry_time + 1;

	ram.name_entry_time = timer;
	if (timer == 1792)
		return name_entry_save();
	if (timer == 1728)
		vector_queue_sound_always(0xFD00);
	if (timer <= 1408)
	{
		struct object *object = OBJECT_NUMBER(8);

		for (ram.entry_player = 7; ram.entry_player != 0; ram.entry_player--)
		{
			if ((int16_t)object->x >= 384)
				object->x = 48;
			object = AFTER(object, 1);
		}
	}
	struct name_entry_slot *entry = NAME_ENTRY_SLOT_NUMBER(0);
	uint8_t all_done = 0x80;
	for (uint8_t count = 0; count < 4; count++)
	{
		all_done &= entry->place;
		entry = AFTER(entry, 1);
	}
	if (all_done & 0x80)
	{
		ram.name_entry_time = 0;
		ram.name_entry_state++;
		return false;
	}
	entry = NAME_ENTRY_SLOT_NUMBER(0);
	ram.sprite_text_x = 96;
	ram.sprite_text_y = 216;
	for (ram.entry_player = 0; ram.entry_player != 4; ram.entry_player++)
	{
		uint16_t sprite_text_x = ram.sprite_text_x;

		if (!(entry->place & 0x80))
			name_entry_edit_initials(entry, name_entry_player_records[ram.entry_player]);
		ram.sprite_text_x = sprite_text_x + 72;
		entry = AFTER(entry, 1);
	}
	return false;
}

/* The name entry: everyone done, waits 256 frames before saving. */
bool name_entry_linger(void)
{
	if (++ram.name_entry_time == 256)
		return name_entry_save();
	if (ram.name_entry_time == 192)
		vector_queue_sound_always(0xFD00);
	return false;
}

/* The name entry: puts each player who made the table into it with its initials and score (true: done). */
bool name_entry_save(void)
{
	struct name_entry_rank *ranked = NAME_ENTRY_RANK_NUMBER(0);

	for (uint8_t entries_to_save = 0; entries_to_save < 4; entries_to_save++)
	{
		if (ranked->place >= 0)
		{
			ram.new_high_score_player = ranked->player;
			const struct name_entry_player *name_entry_player = DATA_OF(ENDING_DATA, struct name_entry_player, name_entry_player_records[ram.new_high_score_player]);
			struct name_initials *initials_at = name_entry_player_initials_of(name_entry_player);
			ram.new_high_score = (initials_at->initial_1 << 8) | initials_at->initial_2;
			ram.new_high_score_initial_3 = initials_at->initial_3;
			ram.new_high_score_points = name_entry_player_score_of(name_entry_player)->value;
			vector_insert_high_score(ranked->place);
		}
		ranked = AFTER(ranked, 1);
	}
	return true;
}

/* The name entry: orders the four players by their scores, best first. */
void name_entry_rank_players(void)
{
	struct name_entry_rank *ranked = NAME_ENTRY_RANK_NUMBER(0);

	ELEMENT(ram.name_entry_ranking, 0) = 0;
	ELEMENT(ram.name_entry_ranking, 2) = 1;
	ELEMENT(ram.name_entry_ranking, 4) = 2;
	ELEMENT(ram.name_entry_ranking, 6) = 3;
	const uint16_t *score_addresses = player_score_addresses;
	for (ram.rank_place = 0; ram.rank_place != 4; ram.rank_place++)
	{
		struct name_entry_rank *other = AFTER(ranked, 1);
		uint8_t next_place = ram.rank_place + 1;

		if (next_place != 4)
		{
			ram.rank_other_place = next_place;
			do
			{
				ram.rank_other_score = WORD_VARIABLE(score_addresses[other->player])->value;
				if (WORD_VARIABLE(score_addresses[ranked->player])->value <= ram.rank_other_score)
				{
					uint8_t player = ranked->player;

					ranked->player = other->player;
					other->player = player;
				}
				other = AFTER(other, 1);
			} while (++ram.rank_other_place != 4);
		}
		ranked = AFTER(ranked, 1);
	}
}

/* The name entry: one player's initials: right and left change the letter (held, they repeat), a button
   takes it and moves on; draws them with the current letter pulsing. */
void name_entry_edit_initials(struct name_entry_slot *entry, uint16_t name_entry_player)
{
	const struct name_entry_player *player_record = DATA_OF(ENDING_DATA, struct name_entry_player, name_entry_player);

	if (name_entry_player_repeat_wait_of(player_record)->value != 0)
		name_entry_player_repeat_wait_of(player_record)->value--;
	if ((name_entry_player_controls_pressed_of(player_record)->value & 2) || (name_entry_player_repeat_wait_of(player_record)->value == 0 && (name_entry_player_controls_held_of(player_record)->value & 2)))
	{
		name_entry_player_repeat_wait_of(player_record)->value = 15;
		vector_queue_sound_always(0x4500);
		struct byte_variable *letter_at = AFTER(BYTE_VARIABLE(player_record->initials), entry->initial);
		if (++letter_at->value > 0x62)
			letter_at->value = 0x40;
	}
	if ((name_entry_player_controls_pressed_of(player_record)->value & 1) || (name_entry_player_repeat_wait_of(player_record)->value == 0 && (name_entry_player_controls_held_of(player_record)->value & 1)))
	{
		name_entry_player_repeat_wait_of(player_record)->value = 15;
		vector_queue_sound_always(0x4500);
		struct byte_variable *letter_at = AFTER(BYTE_VARIABLE(player_record->initials), entry->initial);
		if (--letter_at->value < 0x40)
			letter_at->value = 0x62;
	}
	if (name_entry_player_controls_pressed_of(player_record)->value & BUTTONS_ATTACK_JUMP)
	{
		vector_queue_sound_always(0x4400);
		int8_t initial = entry->initial;
		if (initial == 2)
			entry->place = 0xFF;
		else
		{
			initial++;
			AFTER(BYTE_VARIABLE(player_record->initials), initial)->value = 0x41;
			entry->initial = initial;
		}
	}
	ram.entry_player_record = name_entry_player;
	struct byte_variable *letter_at = BYTE_VARIABLE(player_record->initials);
	struct sprite_entry *sprite = AFTER(name_entry_player_sprites_of(player_record), 8);
	ram.initials_left = entry->initial + 1;
	do
	{
		uint8_t letter = letter_at->value;

		letter_at = AFTER(letter_at, 1);
		sprite = print_sprite_letter(sprite, letter, DATA_OF(ENDING_DATA, struct name_entry_player, ram.entry_player_record)->colour + 0xA);
		if (entry->place != 0xFF && ram.initials_left == 1)
			AFTER(sprite, -1)->zoom_y = name_entry_cursor_zooms[(ram.frame_count & 0x1F) >> 1];
		ram.sprite_text_x += 16;
	} while (--ram.initials_left != 0);
}

/* The name entry: prints a letter as a taller sprite (the scores' digits). */
struct sprite_entry *name_entry_print_tall_letter(struct sprite_entry *sprite, uint8_t letter, uint8_t colour)
{
	sprite = print_sprite_letter(sprite, letter, colour);
	AFTER(sprite, -1)->zoom_y_word = (NORMAL_SIZE * 3) / 4;
	return sprite;
}

/* The name entry: draws one of the pictures of tiles (a box or a player's face) in a player's column, or
   blanks it. */
void name_entry_draw_picture(uint8_t column_2, uint8_t picture)
{
	uint8_t column_number = column_2 & 0x7F;
	int8_t column_tiles = name_entry_columns[column_number].column;
	uint8_t column_palette = name_entry_columns[column_number].palette;

	draw_player_picture(column_2, name_entry_pictures[picture], column_tiles, column_palette);
}

/* The name entry phase, by game_step, the gauges hidden */
void name_entry_phase(void)
{
	ram.gauges_shown = false;
	switch (ram.game_step & 0x7F)
	{
	case NAME_ENTRY_START:
		name_entry_start();
		return;
	case NAME_ENTRY_RUN:
		name_entry_run();
		return;
	case NAME_ENTRY_END:
		name_entry_end();
		return;
	}
}

/* Starts the name entry: its music, the objects running again, its palettes and background and its scene
   drawn. */
void name_entry_start(void)
{
	queue_sound_always(SONG_NAME_ENTRY);
	ram.objects_frozen = false;
	set_scroll_x(-16);
	set_scroll_y(0);
	ram.palette_request_kind = PALETTE_REQUEST_SETS;
	palette_request((7 << 8) | 13);
	ram.palette_request_kind = PALETTE_REQUEST_SETS;
	palette_request((8 << 8) | 128);
	ram.palette_request_kind = PALETTE_REQUEST_SETS;
	palette_request((8 << 8) | 134);
	ram.palette_request_kind = PALETTE_REQUEST_BACKGROUND_COLOUR;
	palette_request(0x3E36);
	ram.map_scene = MAP_NAME_ENTRY;
	ram.map_area = 0;
	set_area_tile_banks();
	blank_screen();
	draw_layer_columns(0, 44);
	show_screen();
	ram.game_step++;
}

/* A frame of the name entry; when it is done the game goes on to its next step. */
void name_entry_run(void)
{
	if (name_entry())
		ram.game_step++;
}

/* Ends the name entry: the sprites and the sound stopped, the game's end, and the attract set to show
   the high scores */
void name_entry_end(void)
{
	clear_sprites();
	queue_sound_always(SOUND_STOP);
	end_game();
	ram.palette_request_kind = PALETTE_REQUEST_BACKGROUND_COLOUR;
	palette_request(0);
	ram.mode_step = ATTRACT_HIGH_SCORES;
}
