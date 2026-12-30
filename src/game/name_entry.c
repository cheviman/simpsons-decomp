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

/* Runs the name entry of the high scores by its state (3840): set up, the players typing their initials,
   a last wait, then the scores saved (carry when done). */
uint32_t name_entry(void)
{
	uint8_t control = 0;
	uint8_t entry_phase = 0;

	control = ram.board_control & ~3u;
	ram.board_control = control;
	io_write8(board_control_register, control);
	entry_phase = io_read8(name_entry_state);
	switch (entry_phase & 0x7Fu)
	{
	case 0:
		return name_entry_set_up();
	case 1:
		return name_entry_type_initials();
	case 2:
		return name_entry_linger();
	}
	unreachable();
}

/* The name entry: ranks the players by score, draws each one who made the table a column with its face,
   place and score, starts its initials at the letter A, and sets Maggies walking along the bottom. */
uint32_t name_entry_set_up(void)
{
	uint8_t digit = 0, place = 0, place_number = 0, player_offset = 0;
	uint16_t column_and_picture = 0, high_score_place = 0, initials = 0, letter_and_colour = 0, name_entry_player = 0, place_suffix = 0;
	struct name_entry_rank *ranked = NULL;
	struct name_entry_slot *entry = NULL;
	struct object *object = NULL;
	struct sprite_entry *sprite = NULL;
	uint8_t place_tens = 0, leading_check = 0, leading_check_2 = 0, leading_check_3 = 0, players_left = 0, maggies_left = 0, old_entry_phase = 0;
	uint16_t player_score = 0, sprites = 0, sprites_2 = 0, entry_player_score = 0, place_x = 0, place_y = 0, tens_x = 0, x_after_tens = 0, units_x = 0, x_after_units = 0, suffix = 0, suffix_x = 0, x_after_suffix = 0, score_x = 0, score_y = 0, digit_1_x = 0, x_after_digit = 0, digit_2_x = 0, x_after_digit_2 = 0, digit_3_x = 0, x_after_digit_3 = 0, maggie_x = 0, maggie_offset = 0, next_maggie_offset = 0;
	struct name_entry_slot *no_place_entry = NULL;
	struct word_variable *other_initials_at = NULL;

	reserve_objects_for_sprites(OBJECT_NUMBER(0), 8u);
	name_entry_rank_players();
	ram.players_ranked = 0u;
	ranked = NAME_ENTRY_RANK(name_entry_ranking);
	do
	{
		player_offset = ranked->player << 1;
		ranked = NAME_ENTRY_RANK(ADDRESS(ranked) + 1u);
		name_entry_player = TABLE16(name_entry_player_records, (int8_t)player_offset);
		no_place_entry = NAME_ENTRY_SLOT(name_entry_records + (int8_t)(player_offset << 1));
		player_score = WORD_VARIABLE(NAME_ENTRY_PLAYER(name_entry_player)->score)->value;
		high_score_place = vector_high_score_rank(player_score);
		place = (uint8_t)(high_score_place >> 8);
		place += ram.players_ranked;
		if (place > 9u)
		{
			ranked->player = 0xFFu;
			ranked = NAME_ENTRY_RANK(ADDRESS(ranked) + 1u);
			no_place_entry->place = 0xFFu;
			sprites = NAME_ENTRY_PLAYER(name_entry_player)->sprites;
			no_place_entry->sprites = sprites;
		}
		else
		{
			ranked->player = place;
			ranked = NAME_ENTRY_RANK(ADDRESS(ranked) + 1u);
			no_place_entry->place = place;
			sprites_2 = NAME_ENTRY_PLAYER(name_entry_player)->sprites;
			no_place_entry->sprites = sprites_2;
		}
		ram.players_ranked++;
	} while (ram.players_ranked != 4u);
	entry = NAME_ENTRY_SLOT(name_entry_records);
	ram.entry_player = 0u;
	do
	{
		name_entry_player = name_entry_player_records[(int8_t)(ram.entry_player << 1) / 2];
		ram.entry_player_record = name_entry_player;
		sprite = SPRITE_ENTRY(NAME_ENTRY_PLAYER(name_entry_player)->sprites);
		entry_player_score = WORD_VARIABLE(NAME_ENTRY_PLAYER(name_entry_player)->score)->value;
		ram.entry_score = entry_player_score;
		if ((int8_t)entry->place >= 0)
		{
			column_and_picture = ram.entry_player;
			name_entry_draw_picture(column_and_picture);
			column_and_picture = (ram.entry_player << 8) | (uint8_t)(4u + ram.entry_player);
			name_entry_draw_picture(column_and_picture);
			place_x = NAME_ENTRY_PLAYER(name_entry_player)->place_x;
			ram.sprite_text_x = place_x;
			place_y = NAME_ENTRY_PLAYER(name_entry_player)->place_y;
			ram.sprite_text_y = place_y;
			place_number = bcd_add8(entry->place, 1u);
			ram.entry_digit_state = place_number;
			place_tens = place_number >> 4;
			if (place_tens != 0u)
			{
				letter_and_colour = ((uint8_t)(place_tens + 0x30u) << 8) | (uint8_t)(0xAu + ram.entry_player);
				sprite = print_sprite_letter(sprite, letter_and_colour);
			}
			tens_x = ram.sprite_text_x;
			x_after_tens = tens_x + 0x10u;
			ram.sprite_text_x = x_after_tens;
			letter_and_colour = ((uint8_t)((ram.entry_digit_state & 0xFu) + 0x30u) << 8) | (uint8_t)(0xAu + ram.entry_player);
			sprite = print_sprite_letter(sprite, letter_and_colour);
			units_x = ram.sprite_text_x;
			x_after_units = units_x + 0x10u;
			ram.sprite_text_x = x_after_units;
			suffix = place_suffixes_ADDRESS + (int8_t)(entry->place << 1);
			place_suffix = suffix + 1u;
			letter_and_colour = (PLACE_SUFFIX(suffix)->first << 8) | (uint8_t)(0xAu + ram.entry_player);
			sprite = print_sprite_letter(sprite, letter_and_colour);
			suffix_x = ram.sprite_text_x;
			x_after_suffix = suffix_x + 0x10u;
			ram.sprite_text_x = x_after_suffix;
			letter_and_colour = (PLACE_SUFFIX(place_suffix - 0x1u)->second << 8) | (uint8_t)(0xAu + ram.entry_player);
			sprite = print_sprite_letter(sprite, letter_and_colour);
			ram.entry_digit_state = 0u;
			name_entry_player = ram.entry_player_record;
			score_x = NAME_ENTRY_PLAYER(name_entry_player)->score_x;
			ram.sprite_text_x = score_x;
			score_y = NAME_ENTRY_PLAYER(name_entry_player)->score_y;
			ram.sprite_text_y = score_y;
			ram.entry_digit_state++;
			digit = (uint8_t)(ram.entry_score >> 8) >> 4;
			if (digit == 0u)
			{
				leading_check = ram.entry_digit_state;
				ram.entry_digit_state = leading_check - 1u;
				if (leading_check == 1u)
					digit = 0x10u;
			}
			letter_and_colour = ((uint8_t)(digit + 0x30u) << 8) | (uint8_t)(0xAu + ram.entry_player);
			sprite = name_entry_print_tall_letter(sprite, letter_and_colour);
			digit_1_x = ram.sprite_text_x;
			x_after_digit = digit_1_x + 0x10u;
			ram.sprite_text_x = x_after_digit;
			ram.entry_digit_state++;
			digit = (uint8_t)(ram.entry_score >> 8) & 0xFu;
			if (digit == 0u)
			{
				leading_check_2 = ram.entry_digit_state;
				ram.entry_digit_state = leading_check_2 - 1u;
				if (leading_check_2 == 1u)
					digit = 0x10u;
			}
			letter_and_colour = ((uint8_t)(digit + 0x30u) << 8) | (uint8_t)(0xAu + ram.entry_player);
			sprite = name_entry_print_tall_letter(sprite, letter_and_colour);
			digit_2_x = ram.sprite_text_x;
			x_after_digit_2 = digit_2_x + 0x10u;
			ram.sprite_text_x = x_after_digit_2;
			ram.entry_digit_state++;
			digit = (uint8_t)ram.entry_score >> 4;
			if (digit == 0u)
			{
				leading_check_3 = ram.entry_digit_state;
				ram.entry_digit_state = leading_check_3 - 1u;
				if (leading_check_3 == 1u)
					digit = 0x10u;
			}
			letter_and_colour = ((uint8_t)(digit + 0x30u) << 8) | (uint8_t)(ram.entry_player + 0xAu);
			sprite = name_entry_print_tall_letter(sprite, letter_and_colour);
			digit_3_x = ram.sprite_text_x;
			x_after_digit_3 = digit_3_x + 0x10u;
			ram.sprite_text_x = x_after_digit_3;
			letter_and_colour = ((uint8_t)(((uint8_t)ram.entry_score & 0xFu) + 0x30u) << 8) | (uint8_t)(ram.entry_player + 0xAu);
			name_entry_print_tall_letter(sprite, letter_and_colour);
		}
		entry = AFTER(entry, 1);
		ram.entry_player++;
	} while (ram.entry_player != 4u);
	initials = 0x3852u;
	ram.entry_player = 4u;
	do
	{
		BYTE_VARIABLE(initials)->value = 0x41u;
		other_initials_at = WORD_VARIABLE(initials + 1u);
		initials = ADDRESS(other_initials_at) + 2u;
		other_initials_at->value = 0x4040u;
		players_left = ram.entry_player;
		ram.entry_player = players_left - 1u;
	} while (players_left != 1u);
	ram.entry_player = 7u;
	ram.maggie_x_offset = 0u;
	object = OBJECT_NUMBER(8);
	do
	{
		object->flags = 0x80u;
		object->attributes = 0x20u;
		object->kind = 0x11u;
		object->animation = 1u;
		maggie_x = 0x30u + ram.maggie_x_offset;
		object->x = maggie_x;
		object->y = 0xA0u;
		object->x_speed = 0x100;
		maggie_offset = ram.maggie_x_offset;
		next_maggie_offset = maggie_offset + 0x30u;
		ram.maggie_x_offset = next_maggie_offset;
		object = AFTER(object, 1);
		maggies_left = ram.entry_player;
		ram.entry_player = maggies_left - 1u;
	} while (maggies_left != 1u);
	io_write16(name_entry_time, 0u);
	old_entry_phase = io_read8(name_entry_state);
	io_write8(name_entry_state, old_entry_phase + 1u);
	return 0u;
}

/* The name entry: the players type their initials until all are done or the time (1792 frames) runs out,
   the sound stopped near the end. */
uint32_t name_entry_type_initials(void)
{
	uint8_t all_done = 0, count = 0;
	uint16_t name_entry_player = 0, timer = 0;
	struct name_entry_slot *entry = NULL;
	struct object *object = NULL;
	uint16_t kept_word_2 = 0;
	uint8_t maggies_left = 0, old_entry_phase = 0;
	uint16_t entry_time = 0, maggie_x = 0;

	entry_time = io_read16(name_entry_time);
	timer = entry_time + 1u;
	io_write16(name_entry_time, timer);
	if (timer == 0x700u)
		return name_entry_save();
	if (timer == 0x6C0u)
		vector_queue_sound_always(0xFD00u);
	if ((int16_t)timer <= 0x580)
	{
		object = OBJECT_NUMBER(8);
		ram.entry_player = 7u;
		do
		{
			maggie_x = object->x;
			if ((int16_t)maggie_x >= 0x180)
				object->x = 0x30u;
			object = AFTER(object, 1);
			maggies_left = ram.entry_player;
			ram.entry_player = maggies_left - 1u;
		} while (maggies_left != 1u);
	}
	entry = NAME_ENTRY_SLOT(name_entry_records);
	all_done = 0x80u;
	count = 4u;
	do
	{
		all_done &= entry->place;
		entry = AFTER(entry, 1);
		count--;
	} while (count != 0u);
	if ((int8_t)all_done < 0)
	{
		io_write16(name_entry_time, 0u);
		old_entry_phase = io_read8(name_entry_state);
		io_write8(name_entry_state, old_entry_phase + 1u);
		return 0u;
	}
	entry = NAME_ENTRY_SLOT(name_entry_records);
	ram.entry_player = 0u;
	ram.sprite_text_x = 0x60u;
	ram.sprite_text_y = 0xD8u;
	do
	{
		name_entry_player = name_entry_player_records[(int8_t)(ram.entry_player << 1) / 2];
		kept_word_2 = ram.sprite_text_x;
		if ((int8_t)entry->place >= 0)
			entry = name_entry_edit_initials(entry, name_entry_player);
		ram.sprite_text_x = kept_word_2 + 0x48u;
		entry = AFTER(entry, 1);
		ram.entry_player++;
	} while (ram.entry_player != 4u);
	return 0u;
}

/* The name entry: everyone done, waits 256 frames before saving. */
uint32_t name_entry_linger(void)
{
	uint16_t timer = 0;
	uint16_t entry_time = 0;

	entry_time = io_read16(name_entry_time);
	timer = entry_time + 1u;
	io_write16(name_entry_time, timer);
	if (timer == 0x100u)
		return name_entry_save();
	if (timer == 0xC0u)
		vector_queue_sound_always(0xFD00u);
	return 0u;
}

/* The name entry: puts each player who made the table into it with its initials and score (carry: done). */
uint32_t name_entry_save(void)
{
	uint8_t place = 0, player = 0;
	uint16_t name_entry_player = 0;
	struct name_entry_rank *ranked = NULL;
	uint8_t entries_to_save = 0;
	uint16_t first_initials = 0, player_score = 0;
	struct name_initials *initials_at = NULL;

	ranked = NAME_ENTRY_RANK(name_entry_ranking);
	entries_to_save = 4u;
	do
	{
		if ((int8_t)ranked->place >= 0)
		{
			player = ranked->player;
			ram.new_high_score_player = player;
			name_entry_player = name_entry_player_records[(int8_t)(player << 1) / 2];
			initials_at = NAME_INITIALS(NAME_ENTRY_PLAYER(name_entry_player)->initials);
			first_initials = ((initials_at->initial_1 << 8) | initials_at->initial_2);
			ram.new_high_score = first_initials;
			ram.new_high_score_initial_3 = initials_at->initial_3;
			player_score = WORD_VARIABLE(NAME_ENTRY_PLAYER(name_entry_player)->score)->value;
			ram.new_high_score_points = player_score;
			place = ranked->place;
			vector_insert_high_score(place);
		}
		ranked = AFTER(ranked, 1);
		entries_to_save--;
	} while (entries_to_save != 0u);
	return 1u;
}

/* The name entry: orders the four players by their scores, best first. */
void name_entry_rank_players(void)
{
	uint8_t next_place = 0, player = 0;
	uint16_t score_addresses = 0;
	struct name_entry_rank *other = NULL, *ranked = NULL;
	uint16_t other_score = 0, ranked_player_score = 0;

	ranked = NAME_ENTRY_RANK(name_entry_ranking);
	io_write8(name_entry_ranking, 0u);
	io_write8(0x3862u, 1u);
	io_write8(0x3864u, 2u);
	io_write8(0x3866u, 3u);
	score_addresses = player_score_addresses_ADDRESS;
	ram.rank_place = 0u;
	do
	{
		other = AFTER(ranked, 1);
		next_place = ram.rank_place + 1u;
		if (next_place != 4u)
		{
			ram.rank_other_place = next_place;
			do
			{
				other_score = WORD_VARIABLE(SCORE_ADDRESS(score_addresses + (int8_t)(other->player << 1)))->value;
				ram.rank_other_score = other_score;
				ranked_player_score = WORD_VARIABLE(SCORE_ADDRESS(score_addresses + (int8_t)(ranked->player << 1)))->value;
				if (ranked_player_score <= ram.rank_other_score)
				{
					player = ranked->player;
					ranked->player = other->player;
					other->player = player;
				}
				other = AFTER(other, 1);
				ram.rank_other_place++;
			} while (ram.rank_other_place != 4u);
		}
		ranked = AFTER(ranked, 1);
		ram.rank_place++;
	} while (ram.rank_place != 4u);
}

/* The name entry: one player's initials: right and left change the letter (held, they repeat), a button
   takes it and moves on; draws them with the current letter pulsing. */
struct name_entry_slot *name_entry_edit_initials(struct name_entry_slot *entry, uint16_t name_entry_player)
{
	uint8_t control = 0, initial = 0, letter = 0, letter_colour = 0;
	uint16_t entry_record = 0, initials = 0, letter_and_colour = 0;
	struct sprite_entry *sprite = NULL;
	uint8_t letters_left = 0;
	uint16_t letter_x = 0, next_letter_x = 0;
	struct byte_variable *repeat_wait = NULL, *letter_up_at = NULL, *letter_down_at = NULL;

	if (BYTE_VARIABLE(NAME_ENTRY_PLAYER(name_entry_player)->repeat_wait)->value != 0u)
	{
		repeat_wait = BYTE_VARIABLE(NAME_ENTRY_PLAYER(name_entry_player)->repeat_wait);
		repeat_wait->value--;
	}
	if ((BYTE_VARIABLE(NAME_ENTRY_PLAYER(name_entry_player)->controls_pressed)->value & 2u) != 0u || (BYTE_VARIABLE(NAME_ENTRY_PLAYER(name_entry_player)->repeat_wait)->value == 0u && (BYTE_VARIABLE(NAME_ENTRY_PLAYER(name_entry_player)->controls_held)->value & 2u) != 0u))
	{
		BYTE_VARIABLE(NAME_ENTRY_PLAYER(name_entry_player)->repeat_wait)->value = 0xFu;
		vector_queue_sound_always(0x4500u);
		initial = entry->initial;
		initials = NAME_ENTRY_PLAYER(name_entry_player)->initials;
		letter_up_at = BYTE_VARIABLE(initials + (int8_t)initial);
		letter_up_at->value++;
		letter = BYTE_VARIABLE(initials + (int8_t)initial)->value;
		if (letter > 0x62u)
			letter = 0x40u;
		BYTE_VARIABLE(initials + (int8_t)initial)->value = letter;
	}
	if ((BYTE_VARIABLE(NAME_ENTRY_PLAYER(name_entry_player)->controls_pressed)->value & 1u) != 0u || (BYTE_VARIABLE(NAME_ENTRY_PLAYER(name_entry_player)->repeat_wait)->value == 0u && (BYTE_VARIABLE(NAME_ENTRY_PLAYER(name_entry_player)->controls_held)->value & 1u) != 0u))
	{
		BYTE_VARIABLE(NAME_ENTRY_PLAYER(name_entry_player)->repeat_wait)->value = 0xFu;
		vector_queue_sound_always(0x4500u);
		initial = entry->initial;
		initials = NAME_ENTRY_PLAYER(name_entry_player)->initials;
		letter_down_at = BYTE_VARIABLE(initials + (int8_t)initial);
		letter_down_at->value--;
		letter = BYTE_VARIABLE(initials + (int8_t)initial)->value;
		if (letter < 0x40u)
			letter = 0x62u;
		BYTE_VARIABLE(initials + (int8_t)initial)->value = letter;
	}
	if ((BYTE_VARIABLE(NAME_ENTRY_PLAYER(name_entry_player)->controls_pressed)->value & BUTTONS_ATTACK_JUMP) != 0u)
	{
		vector_queue_sound_always(0x4400u);
		initial = entry->initial;
		if (initial == 2u)
			entry->place = 0xFFu;
		else
		{
			initial++;
			initials = NAME_ENTRY_PLAYER(name_entry_player)->initials;
			BYTE_VARIABLE(initials + (int8_t)initial)->value = 0x41u;
			entry->initial = initial;
		}
	}
	ram.entry_player_record = name_entry_player;
	initials = NAME_ENTRY_PLAYER(name_entry_player)->initials;
	sprite = SPRITE_ENTRY(NAME_ENTRY_PLAYER(name_entry_player)->sprites + 0x80u);
	ram.initials_left = entry->initial + 1u;
	do
	{
		entry_record = ram.entry_player_record;
		letter_colour = NAME_ENTRY_PLAYER(entry_record)->colour + 0xAu;
		letter_and_colour = (BYTE_VARIABLE(initials)->value << 8) | letter_colour;
		initials++;
		sprite = print_sprite_letter(sprite, letter_and_colour);
		if (entry->place != 0xFFu && ram.initials_left == 1u)
		{
			control = ram.board_control | 2u;
			ram.board_control = control;
			io_write8(board_control_register, control);
			AFTER(sprite, -1)->zoom_y = name_entry_cursor_zooms[((uint8_t)ram.frame_count & 0x1Fu) >> 1];
			control = ram.board_control & ~3u;
			ram.board_control = control;
			io_write8(board_control_register, control);
		}
		letter_x = ram.sprite_text_x;
		next_letter_x = letter_x + 0x10u;
		ram.sprite_text_x = next_letter_x;
		letters_left = ram.initials_left;
		ram.initials_left = letters_left - 1u;
	} while (letters_left != 1u);
	return entry;
}

/* The name entry: prints a letter as a taller sprite (the scores' digits). */
struct sprite_entry *name_entry_print_tall_letter(struct sprite_entry *sprite, uint16_t letter_and_colour)
{
	uint8_t control = 0;

	sprite = print_sprite_letter(sprite, letter_and_colour);
	control = ram.board_control | 2u;
	ram.board_control = control;
	io_write8(board_control_register, control);
	AFTER(sprite, -1)->zoom_y_word = 0x30u;
	control = ram.board_control & ~3u;
	ram.board_control = control;
	io_write8(board_control_register, control);
	return sprite;
}

/* The name entry: draws one of the pictures of tiles (a box or a player's face) in a player's column, or
   blanks it. */
void name_entry_draw_picture(uint16_t column_and_picture)
{
	uint8_t colour = 0, column = 0;
	uint16_t block_cursor = 0, tile = 0, tile_cursor = 0;
	uint8_t picture_number = 0, column_number = 0, column_tiles = 0, columns_to_draw = 0, column_palette = 0, rows_to_draw = 0, block_width = 0;
	uint16_t column_2 = 0, width_at = 0, height_at = 0, colour_at = 0;

	column = (uint8_t)(column_and_picture >> 8);
	column_number = column & 0x7Fu;
	picture_number = (uint8_t)column_and_picture;
	column_2 = ((name_entry_columns[(int8_t)(column_number << 1) / 2].column << 8) | name_entry_columns[(int8_t)(column_number << 1) / 2].palette);
	column_tiles = column_2 >> 8;
	column_palette = column_2;
	block_cursor = name_entry_pictures[(int8_t)(picture_number << 1) / 2];
	do
	{
		tile = NAME_ENTRY_BLOCK(block_cursor)->tiles + (int8_t)column_tiles;
		width_at = block_cursor + 2u;
		block_width = NAME_ENTRY_BLOCK(width_at - 0x2u)->width;
		height_at = width_at + 1u;
		rows_to_draw = NAME_ENTRY_BLOCK(height_at - 0x3u)->height;
		colour_at = height_at + 1u;
		tile_cursor = colour_at + 1u;
		colour = NAME_ENTRY_BLOCK(colour_at - 0x4u)->colour | column_palette;
		if ((int8_t)column < 0)
			colour = 0u;
		do
		{
			columns_to_draw = block_width;
			do
			{
				put_tile_colour(tile, colour);
				put_tile(tile, PICTURE_TILE(tile_cursor));
				tile++;
				tile_cursor++;
				columns_to_draw--;
			} while (columns_to_draw != 0u);
			tile += (int8_t)(0x40u - block_width);
			rows_to_draw--;
		} while (rows_to_draw != 0u);
		block_cursor = tile_cursor + 1u;
	} while (PICTURE_TILE(tile_cursor) == 0u);
}

/* The name entry phase, by game_step, the gauges hidden */
void name_entry_phase(uint16_t controls_port)
{
	ram.gauges_shown = 0u;
	switch (ram.game_step & 0x7Fu)
	{
	case 0:
		name_entry_start(controls_port);
		return;
	case 1:
		name_entry_run();
		return;
	case 2:
		name_entry_end();
		return;
	}
}

/* Starts the name entry: its music, the objects running again, its palettes and background, map scene 03
   drawn */
void name_entry_start(uint16_t palette_job)
{
	uint16_t ignored16 = 0, ignored16_2 = 0;

	queue_sound_always(0x9000u);
	ram.objects_frozen = 0u;
	set_scroll_x(0xFFF0u);
	set_scroll_y(0u);
	ram.palette_request_kind = 1u;
	palette_job = palette_request(palette_job, 0x70Du);
	ram.palette_request_kind = 1u;
	palette_job = palette_request(palette_job, 0x880u);
	ram.palette_request_kind = 1u;
	palette_job = palette_request(palette_job, 0x886u);
	ram.palette_request_kind = 3u;
	palette_request(palette_job, 0x3E36u);
	ram.map_scene = 3u;
	ram.map_area = 0u;
	set_area_tile_banks();
	io_write8(colour_bases_back_sprites_fixed, 0x3Fu);
	io_write8(colour_bases_layers_a_b, 0x36u);
	draw_layer_columns(0x2Cu, &ignored16, &ignored16_2);
	io_write8(colour_bases_back_sprites_fixed, 0x13u);
	io_write8(colour_bases_layers_a_b, 0x2Cu);
	ram.game_step++;
}

/* A frame of the name entry, run by bank 11 until it is done */
void name_entry_run(void)
{
	uint32_t done = 0;

	ram.window_bank = 0x11u;
	set_lines(ram.window_bank);
	done = name_entry();
	if (done)
		ram.game_step++;
}

/* Ends the name entry: the sprites and the sound stopped, the game's end, and the attract set to show
   the high scores */
void name_entry_end(void)
{
	uint16_t palette_job = 0;

	clear_sprites();
	queue_sound_always(0u);
	palette_job = end_game();
	ram.palette_request_kind = 3u;
	palette_request(palette_job, 0u);
	ram.mode_step = 3u;
}
