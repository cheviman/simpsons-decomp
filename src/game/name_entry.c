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
uint32_t name_entry(void)
{
	switch (ram.name_entry_state & 0x7Fu)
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

/* The name entry: ranks the players by score, draws each one who made the table a column with its face,
   place and score, starts its initials at the letter A, and sets Maggies walking along the bottom. */
uint32_t name_entry_set_up(void)
{
	struct name_initials *player_initials = NULL;
	const struct name_entry_player *player_record = NULL;
	uint8_t digit = 0, place = 0, place_tens = 0;
	struct name_entry_rank *ranked = NULL;
	struct name_entry_slot *entry = NULL;
	struct object *object = NULL;
	struct sprite_entry *sprite = NULL;
	const struct place_suffix *suffix = NULL;
	struct name_entry_slot *no_place_entry = NULL;

	reserve_objects_for_sprites(OBJECT_NUMBER(0), 8u);
	name_entry_rank_players();
	ranked = NAME_ENTRY_RANK(ADDRESS(&ram.name_entry_ranking));
	for (ram.players_ranked = 0u; ram.players_ranked != 4u; ram.players_ranked++)
	{
		player_record = DATA_OF(ENDING_DATA, struct name_entry_player, name_entry_player_records[ranked->player]);
		no_place_entry = AFTER(NAME_ENTRY_SLOT(ADDRESS(&ram.name_entry_records)), ranked->player);
		place = vector_high_score_rank(WORD_VARIABLE(player_record->score)->value);
		place += ram.players_ranked;
		if (place > 9u)
		{
			ranked->place = -1;
			ranked = AFTER(ranked, 1);
			no_place_entry->place = 0xFFu;
			no_place_entry->sprites = player_record->sprites;
		}
		else
		{
			ranked->place = place;
			ranked = AFTER(ranked, 1);
			no_place_entry->place = place;
			no_place_entry->sprites = player_record->sprites;
		}
	}
	entry = NAME_ENTRY_SLOT(ADDRESS(&ram.name_entry_records));
	for (ram.entry_player = 0u; ram.entry_player != 4u; ram.entry_player++)
	{
		ram.entry_player_record = name_entry_player_records[ram.entry_player];
		player_record = DATA_OF(ENDING_DATA, struct name_entry_player, ram.entry_player_record);
		sprite = SPRITE_ENTRY(player_record->sprites);
		ram.entry_score = WORD_VARIABLE(player_record->score)->value;
		if ((entry->place & 0x80u) == 0u)
		{
			name_entry_draw_picture(0u, ram.entry_player);
			name_entry_draw_picture(ram.entry_player, 4u + ram.entry_player);
			ram.sprite_text_x = player_record->place_x;
			ram.sprite_text_y = player_record->place_y;
			ram.entry_digit_state = bcd_add8(entry->place, 1u);
			place_tens = ram.entry_digit_state >> 4;
			if (place_tens != 0u)
				sprite = print_sprite_letter(sprite, place_tens + 0x30u, 0xAu + ram.entry_player);
			ram.sprite_text_x += 0x10u;
			sprite = print_sprite_letter(sprite, (ram.entry_digit_state & 0xFu) + 0x30u, 0xAu + ram.entry_player);
			ram.sprite_text_x += 0x10u;
			suffix = &place_suffixes[entry->place];
			sprite = print_sprite_letter(sprite, suffix->first, 0xAu + ram.entry_player);
			ram.sprite_text_x += 0x10u;
			sprite = print_sprite_letter(sprite, suffix->second, 0xAu + ram.entry_player);
			ram.entry_digit_state = 0u;
			player_record = DATA_OF(ENDING_DATA, struct name_entry_player, ram.entry_player_record);
			ram.sprite_text_x = player_record->score_x;
			ram.sprite_text_y = player_record->score_y;
			ram.entry_digit_state++;
			digit = ram.entry_score >> 12;
			if (digit == 0u)
			{
				if (--ram.entry_digit_state == 0u)
					digit = 0x10u;
			}
			sprite = name_entry_print_tall_letter(sprite, digit + 0x30u, 0xAu + ram.entry_player);
			ram.sprite_text_x += 0x10u;
			ram.entry_digit_state++;
			digit = (ram.entry_score >> 8) & 0xFu;
			if (digit == 0u)
			{
				if (--ram.entry_digit_state == 0u)
					digit = 0x10u;
			}
			sprite = name_entry_print_tall_letter(sprite, digit + 0x30u, 0xAu + ram.entry_player);
			ram.sprite_text_x += 0x10u;
			ram.entry_digit_state++;
			digit = (uint8_t)ram.entry_score >> 4;
			if (digit == 0u)
			{
				if (--ram.entry_digit_state == 0u)
					digit = 0x10u;
			}
			sprite = name_entry_print_tall_letter(sprite, digit + 0x30u, ram.entry_player + 0xAu);
			ram.sprite_text_x += 0x10u;
			name_entry_print_tall_letter(sprite, (ram.entry_score & 0xFu) + 0x30u, ram.entry_player + 0xAu);
		}
		entry = AFTER(entry, 1);
	}
	player_initials = NAME_INITIALS(ADDRESS(&ram.name_entry_initials));
	for (ram.entry_player = 4u; ram.entry_player != 0u; ram.entry_player--)
	{
		player_initials->initial_1 = 0x41u;
		player_initials->initial_2 = 0x40u;
		player_initials->initial_3 = 0x40u;
		player_initials = AFTER(player_initials, 1);
	}
	ram.maggie_x_offset = 0u;
	object = OBJECT_NUMBER(8);
	for (ram.entry_player = 7u; ram.entry_player != 0u; ram.entry_player--)
	{
		object->flags = OBJECT_SHOWN;
		object->attributes = OBJECT_PRIORITY_2;
		object->kind = KIND_MAGGIE;
		object->animation = 1u;
		object->x = 0x30u + ram.maggie_x_offset;
		object->y = 0xA0;
		object->x_speed = 0x100;
		ram.maggie_x_offset += 0x30u;
		object = AFTER(object, 1);
	}
	ram.name_entry_time = 0;
	ram.name_entry_state++;
	return 0u;
}

/* The players type their initials until all are done or the time (1,792 frames) runs out, with the sound
   stopped near the end. */
uint32_t name_entry_type_initials(void)
{
	uint8_t all_done = 0, count = 0;
	uint16_t name_entry_player = 0, kept_word_2 = 0;
	int16_t timer = 0;
	struct name_entry_slot *entry = NULL;
	struct object *object = NULL;

	timer = ram.name_entry_time + 1u;
	ram.name_entry_time = timer;
	if (timer == 0x700u)
		return name_entry_save();
	if (timer == 0x6C0u)
		vector_queue_sound_always(0xFD00u);
	if (timer <= 0x580)
	{
		object = OBJECT_NUMBER(8);
		for (ram.entry_player = 7u; ram.entry_player != 0u; ram.entry_player--)
		{
			if ((int16_t)object->x >= 0x180)
				object->x = 0x30u;
			object = AFTER(object, 1);
		}
	}
	entry = NAME_ENTRY_SLOT(ADDRESS(&ram.name_entry_records));
	all_done = 0x80u;
	for (count = 0u; count < 4u; count++)
	{
		all_done &= entry->place;
		entry = AFTER(entry, 1);
	}
	if ((all_done & 0x80u) != 0u)
	{
		ram.name_entry_time = 0;
		ram.name_entry_state++;
		return 0u;
	}
	entry = NAME_ENTRY_SLOT(ADDRESS(&ram.name_entry_records));
	ram.sprite_text_x = 0x60u;
	ram.sprite_text_y = 0xD8u;
	for (ram.entry_player = 0u; ram.entry_player != 4u; ram.entry_player++)
	{
		name_entry_player = name_entry_player_records[ram.entry_player];
		kept_word_2 = ram.sprite_text_x;
		if ((entry->place & 0x80u) == 0u)
			name_entry_edit_initials(entry, name_entry_player);
		ram.sprite_text_x = kept_word_2 + 0x48u;
		entry = AFTER(entry, 1);
	}
	return 0u;
}

/* The name entry: everyone done, waits 256 frames before saving. */
uint32_t name_entry_linger(void)
{
	if (++ram.name_entry_time == 0x100u)
		return name_entry_save();
	if (ram.name_entry_time == 0xC0u)
		vector_queue_sound_always(0xFD00u);
	return 0u;
}

/* The name entry: puts each player who made the table into it with its initials and score (carry: done). */
uint32_t name_entry_save(void)
{
	const struct name_entry_player *name_entry_player = NULL;
	struct name_entry_rank *ranked = NULL;
	uint8_t entries_to_save = 0;
	struct name_initials *initials_at = NULL;

	ranked = NAME_ENTRY_RANK(ADDRESS(&ram.name_entry_ranking));
	for (entries_to_save = 0u; entries_to_save < 4u; entries_to_save++)
	{
		if (ranked->place >= 0)
		{
			ram.new_high_score_player = ranked->player;
			name_entry_player = DATA_OF(ENDING_DATA, struct name_entry_player, name_entry_player_records[ram.new_high_score_player]);
			initials_at = NAME_INITIALS(name_entry_player->initials);
			ram.new_high_score = ((initials_at->initial_1 << 8) | initials_at->initial_2);
			ram.new_high_score_initial_3 = initials_at->initial_3;
			ram.new_high_score_points = WORD_VARIABLE(name_entry_player->score)->value;
			vector_insert_high_score(ranked->place);
		}
		ranked = AFTER(ranked, 1);
	}
	return 1u;
}

/* The name entry: orders the four players by their scores, best first. */
void name_entry_rank_players(void)
{
	uint8_t next_place = 0, player = 0;
	const uint16_t *score_addresses = NULL;
	struct name_entry_rank *other = NULL, *ranked = NULL;

	ranked = NAME_ENTRY_RANK(ADDRESS(&ram.name_entry_ranking));
	ELEMENT(ram.name_entry_ranking, 0) = 0u;
	ELEMENT(ram.name_entry_ranking, 2) = 1u;
	ELEMENT(ram.name_entry_ranking, 4) = 2u;
	ELEMENT(ram.name_entry_ranking, 6) = 3u;
	score_addresses = player_score_addresses;
	for (ram.rank_place = 0u; ram.rank_place != 4u; ram.rank_place++)
	{
		other = AFTER(ranked, 1);
		next_place = ram.rank_place + 1u;
		if (next_place != 4u)
		{
			ram.rank_other_place = next_place;
			do
			{
				ram.rank_other_score = WORD_VARIABLE(score_addresses[other->player])->value;
				if (WORD_VARIABLE(score_addresses[ranked->player])->value <= ram.rank_other_score)
				{
					player = ranked->player;
					ranked->player = other->player;
					other->player = player;
				}
				other = AFTER(other, 1);
			} while (++ram.rank_other_place != 4u);
		}
		ranked = AFTER(ranked, 1);
	}
}

/* The name entry: one player's initials: right and left change the letter (held, they repeat), a button
   takes it and moves on; draws them with the current letter pulsing. */
void name_entry_edit_initials(struct name_entry_slot *entry, uint16_t name_entry_player)
{
	const struct name_entry_player *player_record = NULL;
	uint8_t letter_2 = 0;
	int8_t initial = 0;
	struct sprite_entry *sprite = NULL;
	struct byte_variable *repeat_wait = NULL, *letter_at = NULL;

	player_record = DATA_OF(ENDING_DATA, struct name_entry_player, name_entry_player);
	if (BYTE_VARIABLE(player_record->repeat_wait)->value != 0u)
	{
		repeat_wait = BYTE_VARIABLE(player_record->repeat_wait);
		repeat_wait->value--;
	}
	if ((BYTE_VARIABLE(player_record->controls_pressed)->value & 2u) != 0u || (BYTE_VARIABLE(player_record->repeat_wait)->value == 0u && (BYTE_VARIABLE(player_record->controls_held)->value & 2u) != 0u))
	{
		BYTE_VARIABLE(player_record->repeat_wait)->value = 0xFu;
		vector_queue_sound_always(0x4500u);
		letter_at = AFTER(BYTE_VARIABLE(player_record->initials), entry->initial);
		if (++letter_at->value > 0x62u)
			letter_at->value = 0x40u;
	}
	if ((BYTE_VARIABLE(player_record->controls_pressed)->value & 1u) != 0u || (BYTE_VARIABLE(player_record->repeat_wait)->value == 0u && (BYTE_VARIABLE(player_record->controls_held)->value & 1u) != 0u))
	{
		BYTE_VARIABLE(player_record->repeat_wait)->value = 0xFu;
		vector_queue_sound_always(0x4500u);
		letter_at = AFTER(BYTE_VARIABLE(player_record->initials), entry->initial);
		if (--letter_at->value < 0x40u)
			letter_at->value = 0x62u;
	}
	if ((BYTE_VARIABLE(player_record->controls_pressed)->value & BUTTONS_ATTACK_JUMP) != 0u)
	{
		vector_queue_sound_always(0x4400u);
		initial = entry->initial;
		if (initial == 2u)
			entry->place = 0xFFu;
		else
		{
			initial++;
			AFTER(BYTE_VARIABLE(player_record->initials), initial)->value = 0x41u;
			entry->initial = initial;
		}
	}
	ram.entry_player_record = name_entry_player;
	letter_at = BYTE_VARIABLE(player_record->initials);
	sprite = SPRITE_ENTRY(player_record->sprites + 0x80u);
	ram.initials_left = entry->initial + 1u;
	do
	{
		letter_2 = letter_at->value;
		letter_at = AFTER(letter_at, 1);
		sprite = print_sprite_letter(sprite, letter_2, DATA_OF(ENDING_DATA, struct name_entry_player, ram.entry_player_record)->colour + 0xAu);
		if (entry->place != 0xFFu && ram.initials_left == 1u)
			AFTER(sprite, -1)->zoom_y = name_entry_cursor_zooms[(ram.frame_count & 0x1Fu) >> 1];
		ram.sprite_text_x += 0x10u;
	} while (--ram.initials_left != 0u);
}

/* The name entry: prints a letter as a taller sprite (the scores' digits). */
struct sprite_entry *name_entry_print_tall_letter(struct sprite_entry *sprite, uint8_t letter, uint8_t colour)
{
	sprite = print_sprite_letter(sprite, letter, colour);
	AFTER(sprite, -1)->zoom_y_word = 0x30u;
	return sprite;
}

/* The name entry: draws one of the pictures of tiles (a box or a player's face) in a player's column, or
   blanks it. */
void name_entry_draw_picture(uint8_t column_2, uint8_t picture)
{
	uint8_t colour = 0, column_number = 0, columns_to_draw = 0, column_palette = 0, rows_to_draw = 0, block_width = 0;
	uint16_t tile = 0;
	const uint8_t *block_cursor = NULL, *tile_cursor = NULL;
	int8_t column_tiles = 0;

	column_number = column_2 & 0x7Fu;
	column_tiles = name_entry_columns[column_number].column;
	column_palette = name_entry_columns[column_number].palette;
	block_cursor = name_entry_pictures[picture];
	do
	{
		tile = data_word(block_cursor) + column_tiles;
		block_width = block_cursor[2];
		rows_to_draw = block_cursor[3];
		tile_cursor = block_cursor + 5;
		colour = block_cursor[4] | column_palette;
		if ((column_2 & 0x80u) != 0u)
			colour = 0u;
		do
		{
			columns_to_draw = block_width;
			do
			{
				put_tile_colour(tile, colour);
				put_tile(tile, *tile_cursor);
				tile++;
				tile_cursor++;
				columns_to_draw--;
			} while (columns_to_draw != 0u);
			tile += (int8_t)(0x40u - block_width);
			rows_to_draw--;
		} while (rows_to_draw != 0u);
		block_cursor = tile_cursor + 1;
	} while (*tile_cursor == 0u);
}

/* The name entry phase, by game_step, the gauges hidden */
void name_entry_phase(void)
{
	ram.gauges_shown = 0u;
	switch (ram.game_step & 0x7Fu)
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
	ram.objects_frozen = 0u;
	set_scroll_x(0xFFF0u);
	set_scroll_y(0u);
	ram.palette_request_kind = PALETTE_REQUEST_SETS;
	palette_request(0x70Du);
	ram.palette_request_kind = PALETTE_REQUEST_SETS;
	palette_request(0x880u);
	ram.palette_request_kind = PALETTE_REQUEST_SETS;
	palette_request(0x886u);
	ram.palette_request_kind = PALETTE_REQUEST_BACKGROUND_COLOUR;
	palette_request(0x3E36u);
	ram.map_scene = MAP_NAME_ENTRY;
	ram.map_area = 0u;
	set_area_tile_banks();
	blank_screen();
	draw_layer_columns(0u, 0x2Cu);
	show_screen();
	ram.game_step++;
}

/* A frame of the name entry; when it is done the game goes on to its next step. */
void name_entry_run(void)
{
	ram.window_bank = ENDING_DATA;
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
	palette_request(0u);
	ram.mode_step = ATTRACT_HIGH_SCORES;
}
