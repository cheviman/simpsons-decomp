/**
 *    Name:        game/name_entry.c
 *    Description: the name entry for a high score
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-11-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Runs the name entry of the high scores by its state (3840): set up, the players typing their initials,
   a last wait, then the scores saved (carry when done). */
uint32_t name_entry_4p(void)
{
	uint8_t control = 0;
	uint8_t entry_phase = 0;

	control = board_control & ~3u;
	board_control = control;
	io_write8(board_control_register, control);
	entry_phase = io_read8(name_entry_state);
	switch ((int8_t)(uint8_t)((uint32_t)entry_phase << 1))
	{
	case 0:
		return name_entry_set_up_4p_2p();
	case 2:
		return name_entry_type_initials_4p_2p();
	case 4:
		return name_entry_linger_4p();
	}
	unreachable();
}

/* Runs the name entry of the high scores by its state (3840): set up, the players typing their initials,
   a last wait, then the scores saved (carry when done). */
uint32_t name_entry_2pj(void)
{
	return name_entry_run_2pj();
}

/* The name entry: ranks the players by score, draws each one who made the table a column with its face,
   place and score, starts its initials at the letter A, and sets Maggies walking along the bottom. */
uint32_t name_entry_set_up_4p(void)
{
	uint32_t carry = 0, half_carry = 0;
	uint8_t digit = 0, place = 0, place_number = 0, player_offset = 0, tens = 0;
	uint16_t column_and_picture = 0, entry = 0, entry_2 = 0, high_score_place = 0, initials = 0, letter_and_colour = 0, name_entry_player = 0, object = 0, object_count = 0, place_suffix = 0, ranked = 0, sprite = 0;
	uint8_t place_tens = 0, score_digit = 0, leading_check = 0, score_digit_2 = 0, leading_check_2 = 0, score_digit_3 = 0, leading_check_3 = 0, players_left = 0, maggies_left = 0, old_entry_phase = 0;
	uint16_t ranking_at = 0, score = 0, player_score = 0, no_place_at = 0, no_place_entry = 0, sprites = 0, place_at = 0, place_entry = 0, sprites_2 = 0, score_2 = 0, entry_player_score = 0, place_x = 0, place_y = 0, tens_x = 0, x_after_tens = 0, units_x = 0, x_after_units = 0, suffix = 0, suffix_x = 0, x_after_suffix = 0, score_x = 0, score_y = 0, digit_1_x = 0, x_after_digit = 0, digit_2_x = 0, x_after_digit_2 = 0, digit_3_x = 0, x_after_digit_3 = 0, initial_at = 0, other_initials_at = 0, maggie_x = 0, maggie_offset = 0, next_maggie_offset = 0;

	object = OBJECT_ADDRESS(0);
	object_count = 0x800u;
	reserve_objects_for_sprites(object, object_count);
	name_entry_rank_players_4p();
	players_ranked = 0u;
	ranked = name_entry_ranking;
	do
	{
		ranking_at = ranked;
		ranked = ranking_at + 1u;
		player_offset = (uint32_t)mem_read8(ranking_at) << 1;
		name_entry_player = TABLE16(name_entry_player_records, (int8_t)player_offset);
		entry_2 = name_entry_records + (int8_t)((uint32_t)player_offset << 1);
		score = NAME_ENTRY_PLAYER_4p(name_entry_player)->score;
		player_score = WORD_VARIABLE(score)->value;
		high_score_place = player_score;
		high_score_place = vector_high_score_rank(high_score_place);
		place = (uint8_t)(high_score_place >> 8);
		place += players_ranked;
		if (place > 9u)
		{
			no_place_at = ranked;
			ranked = no_place_at + 1u;
			mem_write8(no_place_at, 0xFFu);
			no_place_entry = entry_2;
			NAME_ENTRY_SLOT(no_place_entry)->place = 0xFFu;
			sprites = NAME_ENTRY_PLAYER_4p(name_entry_player)->sprites;
			NAME_ENTRY_SLOT(no_place_entry)->sprites = sprites;
		}
		else
		{
			place_at = ranked;
			ranked = place_at + 1u;
			mem_write8(place_at, place);
			place_entry = entry_2;
			NAME_ENTRY_SLOT(place_entry)->place = place;
			sprites_2 = NAME_ENTRY_PLAYER_4p(name_entry_player)->sprites;
			NAME_ENTRY_SLOT(place_entry)->sprites = sprites_2;
		}
		players_ranked++;
	} while (players_ranked != 4u);
	entry = name_entry_records;
	entry_player = 0u;
	do
	{
		name_entry_player = name_entry_player_records[(int8_t)((uint8_t)((uint32_t)entry_player << 1)) / 2];
		entry_player_record = name_entry_player;
		sprite = NAME_ENTRY_PLAYER_4p(name_entry_player)->sprites;
		score_2 = NAME_ENTRY_PLAYER_4p(name_entry_player)->score;
		entry_player_score = WORD_VARIABLE(score_2)->value;
		entry_score = entry_player_score;
		if ((int8_t)NAME_ENTRY_SLOT(entry)->place >= 0)
		{
			column_and_picture = entry_player;
			name_entry_draw_picture_4p(column_and_picture);
			column_and_picture = ((uint32_t)entry_player << 8) | (uint8_t)(4u + entry_player);
			name_entry_draw_picture_4p(column_and_picture);
			place_x = NAME_ENTRY_PLAYER_4p(name_entry_player)->place_x;
			sprite_text_x = place_x;
			place_y = NAME_ENTRY_PLAYER_4p(name_entry_player)->place_y;
			sprite_text_y = place_y;
			place_number = NAME_ENTRY_SLOT(entry)->place;
			half_carry = ((uint8_t)(place_number ^ 1u ^ (place_number + 1u)) >> 4) & 1u;
			carry = (uint8_t)(place_number + 1u) < place_number;
			place_number = konami_daa((uint8_t)(place_number + 1u), half_carry, carry);
			entry_digit_state = place_number;
			place_tens = (((place_number >> 1) >> 1) >> 1) >> 1;
			tens = place_tens;
			if (place_tens != 0u)
			{
				letter_and_colour = ((uint32_t)(uint8_t)(tens + 0x30u) << 8) | (uint8_t)(0xAu + entry_player);
				sprite = print_sprite_letter(sprite, letter_and_colour);
			}
			tens_x = sprite_text_x;
			x_after_tens = tens_x + 0x10u;
			sprite_text_x = x_after_tens;
			letter_and_colour = ((uint32_t)(uint8_t)((entry_digit_state & 0xFu) + 0x30u) << 8) | (uint8_t)(0xAu + entry_player);
			sprite = print_sprite_letter(sprite, letter_and_colour);
			units_x = sprite_text_x;
			x_after_units = units_x + 0x10u;
			sprite_text_x = x_after_units;
			suffix = place_suffixes_ADDRESS_4p + (int8_t)((uint32_t)NAME_ENTRY_SLOT(entry)->place << 1);
			place_suffix = suffix + 1u;
			letter_and_colour = ((uint32_t)PLACE_SUFFIX(suffix)->first << 8) | (uint8_t)(0xAu + entry_player);
			sprite = print_sprite_letter(sprite, letter_and_colour);
			suffix_x = sprite_text_x;
			x_after_suffix = suffix_x + 0x10u;
			sprite_text_x = x_after_suffix;
			letter_and_colour = ((uint32_t)PLACE_SUFFIX(place_suffix - 0x1u)->second << 8) | (uint8_t)(0xAu + entry_player);
			sprite = print_sprite_letter(sprite, letter_and_colour);
			entry_digit_state = 0u;
			name_entry_player = entry_player_record;
			score_x = NAME_ENTRY_PLAYER_4p(name_entry_player)->score_x;
			sprite_text_x = score_x;
			score_y = NAME_ENTRY_PLAYER_4p(name_entry_player)->score_y;
			sprite_text_y = score_y;
			entry_digit_state++;
			score_digit = ((((uint8_t)(entry_score >> 8u) >> 1) >> 1) >> 1) >> 1;
			digit = score_digit;
			if (score_digit == 0u)
			{
				leading_check = entry_digit_state;
				entry_digit_state = leading_check - 1u;
				if (leading_check == 1u)
					digit = 0x10u;
			}
			letter_and_colour = ((uint32_t)(uint8_t)(digit + 0x30u) << 8) | (uint8_t)(0xAu + entry_player);
			sprite = name_entry_print_tall_letter_4p(sprite, letter_and_colour);
			digit_1_x = sprite_text_x;
			x_after_digit = digit_1_x + 0x10u;
			sprite_text_x = x_after_digit;
			entry_digit_state++;
			score_digit_2 = (uint8_t)(entry_score >> 8u) & 0xFu;
			digit = score_digit_2;
			if (score_digit_2 == 0u)
			{
				leading_check_2 = entry_digit_state;
				entry_digit_state = leading_check_2 - 1u;
				if (leading_check_2 == 1u)
					digit = 0x10u;
			}
			letter_and_colour = ((uint32_t)(uint8_t)(digit + 0x30u) << 8) | (uint8_t)(0xAu + entry_player);
			sprite = name_entry_print_tall_letter_4p(sprite, letter_and_colour);
			digit_2_x = sprite_text_x;
			x_after_digit_2 = digit_2_x + 0x10u;
			sprite_text_x = x_after_digit_2;
			entry_digit_state++;
			score_digit_3 = ((((uint8_t)entry_score >> 1) >> 1) >> 1) >> 1;
			digit = score_digit_3;
			if (score_digit_3 == 0u)
			{
				leading_check_3 = entry_digit_state;
				entry_digit_state = leading_check_3 - 1u;
				if (leading_check_3 == 1u)
					digit = 0x10u;
			}
			letter_and_colour = ((uint32_t)(uint8_t)(digit + 0x30u) << 8) | (uint8_t)(entry_player + 0xAu);
			sprite = name_entry_print_tall_letter_4p(sprite, letter_and_colour);
			digit_3_x = sprite_text_x;
			x_after_digit_3 = digit_3_x + 0x10u;
			sprite_text_x = x_after_digit_3;
			letter_and_colour = ((uint32_t)(uint8_t)(((uint8_t)entry_score & 0xFu) + 0x30u) << 8) | (uint8_t)(entry_player + 0xAu);
			name_entry_print_tall_letter_4p(sprite, letter_and_colour);
		}
		entry += 4u;
		entry_player++;
	} while (entry_player != 4u);
	initials = 0x3852u;
	entry_player = 4u;
	do
	{
		initial_at = initials;
		mem_write8(initial_at, 0x41u);
		other_initials_at = initial_at + 1u;
		initials = other_initials_at + 2u;
		mem_write16(other_initials_at, 0x4040u);
		players_left = entry_player;
		entry_player = players_left - 1u;
	} while (players_left != 1u);
	entry_player = 7u;
	maggie_x_offset = 0u;
	object = OBJECT_ADDRESS(8);
	do
	{
		OBJECT(object)->flags = 0x80u;
		OBJECT(object)->attributes = 0x20u;
		OBJECT(object)->kind = 0x11u;
		OBJECT(object)->animation = 1u;
		maggie_x = 0x30u + maggie_x_offset;
		OBJECT(object)->x = maggie_x;
		OBJECT(object)->y = 0xA0u;
		OBJECT(object)->x_speed = 0x100;
		maggie_offset = maggie_x_offset;
		next_maggie_offset = maggie_offset + 0x30u;
		maggie_x_offset = next_maggie_offset;
		object += 0x60u;
		maggies_left = entry_player;
		entry_player = maggies_left - 1u;
	} while (maggies_left != 1u);
	carry = 0u;
	io_write16(name_entry_time, 0u);
	old_entry_phase = io_read8(name_entry_state);
	io_write8(name_entry_state, old_entry_phase + 1u);
	return carry;
}

/* The name entry: ranks the players by score, draws each one who made the table a column with its face,
   place and score, starts its initials at the letter A, and sets Maggies walking along the bottom. */
uint32_t name_entry_set_up_2p(void)
{
	uint32_t carry = 0, half_carry = 0;
	uint8_t digit = 0, place = 0, place_number = 0, player_offset = 0, tens = 0;
	uint16_t column_and_picture = 0, entry = 0, entry_2 = 0, high_score_place = 0, initials = 0, letter_and_colour = 0, name_entry_player = 0, object = 0, object_count = 0, place_suffix = 0, ranked = 0, sprite = 0;
	uint8_t stack = 0;
	uint8_t place_tens = 0, score_digit = 0, leading_check = 0, score_digit_2 = 0, leading_check_2 = 0, score_digit_3 = 0, leading_check_3 = 0, players_left = 0, maggies_left = 0, old_entry_phase = 0;
	uint16_t ranking_at = 0, score = 0, player_score = 0, no_place_at = 0, no_place_entry = 0, sprites = 0, place_at = 0, place_entry = 0, sprites_2 = 0, score_2 = 0, entry_player_score = 0, character = 0, character_2 = 0, place_x = 0, place_y = 0, character_3 = 0, tens_x = 0, x_after_tens = 0, character_4 = 0, units_x = 0, x_after_units = 0, character_5 = 0, suffix = 0, suffix_x = 0, x_after_suffix = 0, score_x = 0, score_y = 0, character_6 = 0, digit_1_x = 0, x_after_digit = 0, character_7 = 0, digit_2_x = 0, x_after_digit_2 = 0, character_8 = 0, digit_3_x = 0, x_after_digit_3 = 0, character_9 = 0, initial_at = 0, other_initials_at = 0, maggie_x = 0, maggie_offset = 0, next_maggie_offset = 0;

	object = OBJECT_ADDRESS(0);
	object_count = 0x800u;
	reserve_objects_for_sprites(object, object_count);
	name_entry_rank_players_2p();
	players_ranked = 0u;
	ranked = name_entry_ranking;
	do
	{
		ranking_at = ranked;
		ranked = ranking_at + 1u;
		player_offset = (uint32_t)mem_read8(ranking_at) << 1;
		name_entry_player = TABLE16(name_entry_player_records, (int8_t)player_offset);
		entry_2 = name_entry_records + (int8_t)((uint32_t)player_offset << 1);
		score = NAME_ENTRY_PLAYER_2p(name_entry_player)->score;
		player_score = WORD_VARIABLE(score)->value;
		high_score_place = player_score;
		high_score_place = vector_high_score_rank(high_score_place);
		place = (uint8_t)(high_score_place >> 8);
		place += players_ranked;
		if (place > 9u)
		{
			no_place_at = ranked;
			ranked = no_place_at + 1u;
			mem_write8(no_place_at, 0xFFu);
			no_place_entry = entry_2;
			NAME_ENTRY_SLOT(no_place_entry)->place = 0xFFu;
			sprites = NAME_ENTRY_PLAYER_2p(name_entry_player)->sprites;
			NAME_ENTRY_SLOT(no_place_entry)->sprites = sprites;
		}
		else
		{
			place_at = ranked;
			ranked = place_at + 1u;
			mem_write8(place_at, place);
			place_entry = entry_2;
			NAME_ENTRY_SLOT(place_entry)->place = place;
			sprites_2 = NAME_ENTRY_PLAYER_2p(name_entry_player)->sprites;
			NAME_ENTRY_SLOT(place_entry)->sprites = sprites_2;
		}
		players_ranked++;
	} while (players_ranked != 2u);
	entry = name_entry_records;
	entry_player = 0u;
	do
	{
		name_entry_player = name_entry_player_records[(int8_t)((uint8_t)((uint32_t)entry_player << 1)) / 2];
		entry_player_record = name_entry_player;
		sprite = NAME_ENTRY_PLAYER_2p(name_entry_player)->sprites;
		score_2 = NAME_ENTRY_PLAYER_2p(name_entry_player)->score;
		entry_player_score = WORD_VARIABLE(score_2)->value;
		entry_score = entry_player_score;
		if ((int8_t)NAME_ENTRY_SLOT(entry)->place >= 0)
		{
			column_and_picture = 0u;
			name_entry_draw_picture_2p(name_entry_player, column_and_picture);
			character = NAME_ENTRY_PLAYER_2p(name_entry_player)->character;
			character_2 = NAME_ENTRY_PLAYER_2p(name_entry_player)->character;
			column_and_picture = ((uint32_t)mem_read8(character) << 8) | (uint8_t)(1u + mem_read8(character_2));
			name_entry_draw_picture_2p(name_entry_player, column_and_picture);
			place_x = NAME_ENTRY_PLAYER_2p(name_entry_player)->place_x;
			sprite_text_x = place_x;
			place_y = NAME_ENTRY_PLAYER_2p(name_entry_player)->place_y;
			sprite_text_y = place_y;
			place_number = NAME_ENTRY_SLOT(entry)->place;
			half_carry = ((uint8_t)(place_number ^ 1u ^ (place_number + 1u)) >> 4) & 1u;
			carry = (uint8_t)(place_number + 1u) < place_number;
			place_number = konami_daa((uint8_t)(place_number + 1u), half_carry, carry);
			entry_digit_state = place_number;
			place_tens = (((place_number >> 1) >> 1) >> 1) >> 1;
			tens = place_tens;
			if (place_tens != 0u)
			{
				character_3 = NAME_ENTRY_PLAYER_2p(name_entry_player)->character;
				letter_and_colour = ((uint32_t)(uint8_t)(tens + 0x30u) << 8) | (uint8_t)(0xAu + mem_read8(character_3));
				sprite = print_sprite_letter(sprite, letter_and_colour);
			}
			tens_x = sprite_text_x;
			x_after_tens = tens_x + 0x10u;
			sprite_text_x = x_after_tens;
			character_4 = NAME_ENTRY_PLAYER_2p(name_entry_player)->character;
			letter_and_colour = ((uint32_t)(uint8_t)((entry_digit_state & 0xFu) + 0x30u) << 8) | (uint8_t)(0xAu + mem_read8(character_4));
			sprite = print_sprite_letter(sprite, letter_and_colour);
			units_x = sprite_text_x;
			x_after_units = units_x + 0x10u;
			sprite_text_x = x_after_units;
			character_5 = NAME_ENTRY_PLAYER_2p(name_entry_player)->character;
			stack = mem_read8(character_5);
			suffix = place_suffixes_ADDRESS_2p + (int8_t)((uint32_t)NAME_ENTRY_SLOT(entry)->place << 1);
			place_suffix = suffix + 1u;
			letter_and_colour = ((uint32_t)PLACE_SUFFIX(suffix)->first << 8) | (uint8_t)(0xAu + stack);
			sprite = print_sprite_letter(sprite, letter_and_colour);
			suffix_x = sprite_text_x;
			x_after_suffix = suffix_x + 0x10u;
			sprite_text_x = x_after_suffix;
			letter_and_colour = ((uint32_t)PLACE_SUFFIX(place_suffix - 0x1u)->second << 8) | (uint8_t)(0xAu + stack);
			sprite = print_sprite_letter(sprite, letter_and_colour);
			entry_digit_state = 0u;
			name_entry_player = entry_player_record;
			score_x = NAME_ENTRY_PLAYER_2p(name_entry_player)->score_x;
			sprite_text_x = score_x;
			score_y = NAME_ENTRY_PLAYER_2p(name_entry_player)->score_y;
			sprite_text_y = score_y;
			entry_digit_state++;
			score_digit = ((((uint8_t)(entry_score >> 8u) >> 1) >> 1) >> 1) >> 1;
			digit = score_digit;
			if (score_digit == 0u)
			{
				leading_check = entry_digit_state;
				entry_digit_state = leading_check - 1u;
				if (leading_check == 1u)
					digit = 0x10u;
			}
			character_6 = NAME_ENTRY_PLAYER_2p(name_entry_player)->character;
			letter_and_colour = ((uint32_t)(uint8_t)(digit + 0x30u) << 8) | (uint8_t)(0xAu + mem_read8(character_6));
			sprite = name_entry_print_tall_letter_4p(sprite, letter_and_colour);
			digit_1_x = sprite_text_x;
			x_after_digit = digit_1_x + 0x10u;
			sprite_text_x = x_after_digit;
			entry_digit_state++;
			score_digit_2 = (uint8_t)(entry_score >> 8u) & 0xFu;
			digit = score_digit_2;
			if (score_digit_2 == 0u)
			{
				leading_check_2 = entry_digit_state;
				entry_digit_state = leading_check_2 - 1u;
				if (leading_check_2 == 1u)
					digit = 0x10u;
			}
			character_7 = NAME_ENTRY_PLAYER_2p(name_entry_player)->character;
			letter_and_colour = ((uint32_t)(uint8_t)(digit + 0x30u) << 8) | (uint8_t)(0xAu + mem_read8(character_7));
			sprite = name_entry_print_tall_letter_4p(sprite, letter_and_colour);
			digit_2_x = sprite_text_x;
			x_after_digit_2 = digit_2_x + 0x10u;
			sprite_text_x = x_after_digit_2;
			entry_digit_state++;
			score_digit_3 = ((((uint8_t)entry_score >> 1) >> 1) >> 1) >> 1;
			digit = score_digit_3;
			if (score_digit_3 == 0u)
			{
				leading_check_3 = entry_digit_state;
				entry_digit_state = leading_check_3 - 1u;
				if (leading_check_3 == 1u)
					digit = 0x10u;
			}
			character_8 = NAME_ENTRY_PLAYER_2p(name_entry_player)->character;
			letter_and_colour = ((uint32_t)(uint8_t)(digit + 0x30u) << 8) | (uint8_t)(mem_read8(character_8) + 0xAu);
			sprite = name_entry_print_tall_letter_4p(sprite, letter_and_colour);
			digit_3_x = sprite_text_x;
			x_after_digit_3 = digit_3_x + 0x10u;
			sprite_text_x = x_after_digit_3;
			character_9 = NAME_ENTRY_PLAYER_2p(name_entry_player)->character;
			letter_and_colour = ((uint32_t)(uint8_t)(((uint8_t)entry_score & 0xFu) + 0x30u) << 8) | (uint8_t)(mem_read8(character_9) + 0xAu);
			name_entry_print_tall_letter_4p(sprite, letter_and_colour);
		}
		entry += 4u;
		entry_player++;
	} while (entry_player != 2u);
	initials = 0x3852u;
	entry_player = 4u;
	do
	{
		initial_at = initials;
		mem_write8(initial_at, 0x41u);
		other_initials_at = initial_at + 1u;
		initials = other_initials_at + 2u;
		mem_write16(other_initials_at, 0x4040u);
		players_left = entry_player;
		entry_player = players_left - 1u;
	} while (players_left != 1u);
	entry_player = 7u;
	maggie_x_offset = 0u;
	object = OBJECT_ADDRESS(8);
	do
	{
		OBJECT(object)->flags = 0x80u;
		OBJECT(object)->attributes = 0x20u;
		OBJECT(object)->kind = 0x11u;
		OBJECT(object)->animation = 1u;
		maggie_x = 0x30u + maggie_x_offset;
		OBJECT(object)->x = maggie_x;
		OBJECT(object)->y = 0xA0u;
		OBJECT(object)->x_speed = 0x100;
		maggie_offset = maggie_x_offset;
		next_maggie_offset = maggie_offset + 0x30u;
		maggie_x_offset = next_maggie_offset;
		object += 0x60u;
		maggies_left = entry_player;
		entry_player = maggies_left - 1u;
	} while (maggies_left != 1u);
	carry = 0u;
	io_write16(name_entry_time, 0u);
	old_entry_phase = io_read8(name_entry_state);
	io_write8(name_entry_state, old_entry_phase + 1u);
	return carry;
}

/* The name entry: ranks the players by score, draws each one who made the table a column with its face,
   place and score, starts its initials at the letter A, and sets Maggies walking along the bottom. */
void name_entry_set_up_2pj(uint16_t *p_object, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint32_t half_carry = 0;
	uint8_t place_2 = 0, place_number = 0, player_offset = 0, tens = 0;
	uint16_t column_and_picture = 0, entry = 0, high_score_place = 0, initials = 0, letter_and_colour = 0, name_entry_player = 0, object = 0, object_count = 0, place = 0, place_suffix = 0, ranked = 0, sprite = 0, value = 0, x = 0;
	uint8_t stack = 0, stack_2 = 0;
	uint8_t place_tens = 0, players_left = 0, maggies_left = 0, old_entry_phase = 0;
	uint16_t ranking_at = 0, score = 0, player_score = 0, no_place_at = 0, no_place_entry = 0, sprites = 0, place_at = 0, place_entry = 0, sprites_2 = 0, score_2 = 0, entry_player_score = 0, character = 0, character_2 = 0, controls_last = 0, t1 = 0, controls_last_2 = 0, place_x = 0, place_y = 0, character_3 = 0, tens_x = 0, x_after_tens = 0, character_4 = 0, units_x = 0, x_after_units = 0, character_5 = 0, suffix = 0, suffix_x = 0, x_after_suffix = 0, initial_at = 0, other_initials_at = 0, maggie_x = 0, maggie_offset = 0, next_maggie_offset = 0;

	object = OBJECT_ADDRESS(0);
	object_count = 0x800u;
	reserve_objects_for_sprites(object, object_count);
	name_entry_rank_players_2p();
	players_ranked = 0u;
	ranked = name_entry_ranking;
	do
	{
		ranking_at = ranked;
		ranked = ranking_at + 1u;
		player_offset = (uint32_t)mem_read8(ranking_at) << 1;
		name_entry_player = TABLE16(name_entry_player_records, (int8_t)player_offset);
		entry = name_entry_records + (int8_t)((uint32_t)player_offset << 1);
		score = NAME_ENTRY_PLAYER_2pj(name_entry_player)->score;
		player_score = WORD_VARIABLE(score)->value;
		high_score_place = player_score;
		high_score_place = vector_high_score_rank(high_score_place);
		place_2 = (uint8_t)(high_score_place >> 8);
		place_2 += players_ranked;
		if (place_2 > 9u)
		{
			no_place_at = ranked;
			ranked = no_place_at + 1u;
			mem_write8(no_place_at, 0xFFu);
			no_place_entry = entry;
			NAME_ENTRY_SLOT(no_place_entry)->place = 0xFFu;
			sprites = NAME_ENTRY_PLAYER_2pj(name_entry_player)->sprites;
			NAME_ENTRY_SLOT(no_place_entry)->sprites = sprites;
		}
		else
		{
			place_at = ranked;
			ranked = place_at + 1u;
			mem_write8(place_at, place_2);
			place_entry = entry;
			NAME_ENTRY_SLOT(place_entry)->place = place_2;
			sprites_2 = NAME_ENTRY_PLAYER_2pj(name_entry_player)->sprites;
			NAME_ENTRY_SLOT(place_entry)->sprites = sprites_2;
		}
		players_ranked++;
	} while (players_ranked != 2u);
	x = name_entry_records;
	entry_player = 0u;
	do
	{
		name_entry_player = name_entry_player_records[(int8_t)((uint8_t)((uint32_t)entry_player << 1)) / 2];
		entry_player_record = name_entry_player;
		sprite = NAME_ENTRY_PLAYER_2pj(name_entry_player)->sprites;
		score_2 = NAME_ENTRY_PLAYER_2pj(name_entry_player)->score;
		entry_player_score = WORD_VARIABLE(score_2)->value;
		entry_score = entry_player_score;
		if ((int8_t)mem_read8(x) >= 0)
		{
			column_and_picture = 0u;
			name_entry_draw_picture_2p(name_entry_player, column_and_picture);
			character = NAME_ENTRY_PLAYER_2pj(name_entry_player)->character;
			character_2 = NAME_ENTRY_PLAYER_2pj(name_entry_player)->character;
			column_and_picture = ((uint32_t)mem_read8(character) << 8) | (uint8_t)(1u + mem_read8(character_2));
			name_entry_draw_picture_2p(name_entry_player, column_and_picture);
			stack_2 = x >> 8;
			stack = (uint8_t)x;
			controls_last = NAME_ENTRY_PLAYER_2pj(name_entry_player)->controls_last;
			place = controls_last;
			t1 = entry_score;
			value = t1;
			print_bcd_word_2p(place, value);
			controls_last_2 = NAME_ENTRY_PLAYER_2pj(name_entry_player)->controls_last;
			place = controls_last_2 + 4u;
			value = 0u;
			unused_vector_print_hex_byte(place, value);
			x = ((uint32_t)stack_2 << 8) | stack;
			place_x = NAME_ENTRY_PLAYER_2pj(name_entry_player)->place_x;
			sprite_text_x = place_x;
			place_y = NAME_ENTRY_PLAYER_2pj(name_entry_player)->place_y;
			sprite_text_y = place_y;
			place_number = mem_read8(x);
			half_carry = ((uint8_t)(place_number ^ 1u ^ (place_number + 1u)) >> 4) & 1u;
			carry = (uint8_t)(place_number + 1u) < place_number;
			place_number = konami_daa((uint8_t)(place_number + 1u), half_carry, carry);
			entry_digit_state = place_number;
			place_tens = (((place_number >> 1) >> 1) >> 1) >> 1;
			tens = place_tens;
			if (place_tens != 0u)
			{
				character_3 = NAME_ENTRY_PLAYER_2pj(name_entry_player)->character;
				letter_and_colour = ((uint32_t)(uint8_t)(tens + 0x30u) << 8) | (uint8_t)(0xAu + mem_read8(character_3));
				sprite = print_sprite_letter(sprite, letter_and_colour);
			}
			tens_x = sprite_text_x;
			x_after_tens = tens_x + 0x10u;
			sprite_text_x = x_after_tens;
			character_4 = NAME_ENTRY_PLAYER_2pj(name_entry_player)->character;
			letter_and_colour = ((uint32_t)(uint8_t)((entry_digit_state & 0xFu) + 0x30u) << 8) | (uint8_t)(0xAu + mem_read8(character_4));
			sprite = print_sprite_letter(sprite, letter_and_colour);
			units_x = sprite_text_x;
			x_after_units = units_x + 0x10u;
			sprite_text_x = x_after_units;
			character_5 = NAME_ENTRY_PLAYER_2pj(name_entry_player)->character;
			stack = mem_read8(character_5);
			suffix = place_suffixes_ADDRESS_2pj + (int8_t)((uint32_t)mem_read8(x) << 1);
			place_suffix = suffix + 1u;
			letter_and_colour = ((uint32_t)PLACE_SUFFIX(suffix)->first << 8) | (uint8_t)(0xAu + stack);
			sprite = print_sprite_letter(sprite, letter_and_colour);
			suffix_x = sprite_text_x;
			x_after_suffix = suffix_x + 0x10u;
			sprite_text_x = x_after_suffix;
			letter_and_colour = ((uint32_t)PLACE_SUFFIX(place_suffix - 0x1u)->second << 8) | (uint8_t)(0xAu + stack);
			print_sprite_letter(sprite, letter_and_colour);
		}
		x += 4u;
		entry_player++;
	} while (entry_player != 2u);
	initials = 0x3852u;
	entry_player = 4u;
	do
	{
		initial_at = initials;
		mem_write8(initial_at, 0x41u);
		other_initials_at = initial_at + 1u;
		initials = other_initials_at + 2u;
		mem_write16(other_initials_at, 0x4040u);
		players_left = entry_player;
		entry_player = players_left - 1u;
	} while (players_left != 1u);
	entry_player = 7u;
	maggie_x_offset = 0u;
	object = OBJECT_ADDRESS(8);
	do
	{
		OBJECT(object)->flags = 0x80u;
		OBJECT(object)->attributes = 0x20u;
		OBJECT(object)->kind = 0x11u;
		OBJECT(object)->animation = 1u;
		maggie_x = 0x30u + maggie_x_offset;
		OBJECT(object)->x = maggie_x;
		OBJECT(object)->y = 0xA0u;
		OBJECT(object)->x_speed = 0x100;
		maggie_offset = maggie_x_offset;
		next_maggie_offset = maggie_offset + 0x30u;
		maggie_x_offset = next_maggie_offset;
		object += 0x60u;
		maggies_left = entry_player;
		entry_player = maggies_left - 1u;
	} while (maggies_left != 1u);
	carry = 0u;
	io_write16(name_entry_time, 0u);
	old_entry_phase = io_read8(name_entry_state);
	io_write8(name_entry_state, old_entry_phase + 1u);
	*p_object = object;
	*p_carry = carry;
}

/* The name entry: the players type their initials until all are done or the time (1792 frames) runs out,
   the sound stopped near the end. */
uint32_t name_entry_type_initials_4p(void)
{
	uint32_t done = 0;
	uint8_t all_done = 0, count = 0, timer_high = 0, timer_low = 0;
	uint16_t command = 0, entry = 0, name_entry_player = 0, object = 0;
	uint8_t kept_word_high = 0, kept_word_low = 0;
	uint8_t maggies_left = 0, entries_left = 0, old_entry_phase = 0;
	uint16_t entry_time = 0, new_entry_time = 0, maggie_x = 0, player_text_x = 0, next_player_text_x = 0;

	entry_time = io_read16(name_entry_time);
	new_entry_time = entry_time + 1u;
	timer_high = (uint8_t)(new_entry_time >> 8);
	timer_low = (uint8_t)new_entry_time;
	io_write16(name_entry_time, ((uint32_t)timer_high << 8) | timer_low);
	if ((uint16_t)(((uint32_t)timer_high << 8) | timer_low) == 0x700u)
		return name_entry_save_4p();
	if ((uint16_t)(((uint32_t)timer_high << 8) | timer_low) == 0x6C0u)
	{
		kept_word_high = timer_high;
		kept_word_low = timer_low;
		command = 0xFD00u;
		vector_queue_sound_always_4p(command);
		timer_high = kept_word_high;
		timer_low = kept_word_low;
	}
	if ((int16_t)(((uint32_t)timer_high << 8) | timer_low) <= 0x580)
	{
		object = OBJECT_ADDRESS(8);
		entry_player = 7u;
		do
		{
			maggie_x = OBJECT(object)->x;
			if ((int16_t)maggie_x >= 0x180)
				OBJECT(object)->x = 0x30u;
			object += 0x60u;
			maggies_left = entry_player;
			entry_player = maggies_left - 1u;
		} while (maggies_left != 1u);
	}
	entry = name_entry_records;
	all_done = 0x80u;
	count = 4u;
	do
	{
		all_done &= NAME_ENTRY_SLOT(entry)->place;
		entry += 4u;
		entries_left = count;
		count = entries_left - 1u;
	} while (entries_left != 1u);
	if ((int8_t)all_done < 0)
	{
		io_write16(name_entry_time, 0u);
		old_entry_phase = io_read8(name_entry_state);
		io_write8(name_entry_state, old_entry_phase + 1u);
		done = 0u;
		return done;
	}
	entry = name_entry_records;
	entry_player = 0u;
	sprite_text_x = 0x60u;
	sprite_text_y = 0xD8u;
	do
	{
		name_entry_player = name_entry_player_records[(int8_t)((uint8_t)((uint32_t)entry_player << 1)) / 2];
		player_text_x = sprite_text_x;
		kept_word_high = player_text_x >> 8;
		kept_word_low = player_text_x;
		if ((int8_t)NAME_ENTRY_SLOT(entry)->place >= 0)
			entry = name_entry_edit_initials_4p(entry, name_entry_player);
		next_player_text_x = (((uint32_t)kept_word_high << 8) | kept_word_low) + 0x48u;
		sprite_text_x = next_player_text_x;
		entry += 4u;
		entry_player++;
	} while (entry_player != 4u);
	done = 0u;
	return done;
}

/* The name entry: the players type their initials until all are done or the time (1792 frames) runs out,
   the sound stopped near the end. */
uint32_t name_entry_type_initials_2p(void)
{
	uint32_t done = 0;
	uint8_t all_done = 0, count = 0, timer_high = 0, timer_low = 0;
	uint16_t command = 0, entry = 0, name_entry_player = 0, object = 0;
	uint8_t kept_word_high = 0, kept_word_low = 0;
	uint8_t maggies_left = 0, entries_left = 0, old_entry_phase = 0;
	uint16_t entry_time = 0, new_entry_time = 0, maggie_x = 0, player_text_x = 0, next_player_text_x = 0;

	entry_time = io_read16(name_entry_time);
	new_entry_time = entry_time + 1u;
	timer_high = (uint8_t)(new_entry_time >> 8);
	timer_low = (uint8_t)new_entry_time;
	io_write16(name_entry_time, ((uint32_t)timer_high << 8) | timer_low);
	if ((uint16_t)(((uint32_t)timer_high << 8) | timer_low) == 0x700u)
		return name_entry_save_2p();
	if ((uint16_t)(((uint32_t)timer_high << 8) | timer_low) == 0x6C0u)
	{
		kept_word_high = timer_high;
		kept_word_low = timer_low;
		command = 0xFD00u;
		vector_queue_sound_always_4p(command);
		timer_high = kept_word_high;
		timer_low = kept_word_low;
	}
	if ((int16_t)(((uint32_t)timer_high << 8) | timer_low) <= 0x580)
	{
		object = OBJECT_ADDRESS(8);
		entry_player = 7u;
		do
		{
			maggie_x = OBJECT(object)->x;
			if ((int16_t)maggie_x >= 0x180)
				OBJECT(object)->x = 0x30u;
			object += 0x60u;
			maggies_left = entry_player;
			entry_player = maggies_left - 1u;
		} while (maggies_left != 1u);
	}
	entry = name_entry_records;
	all_done = 0x80u;
	count = 2u;
	do
	{
		all_done &= NAME_ENTRY_SLOT(entry)->place;
		entry += 4u;
		entries_left = count;
		count = entries_left - 1u;
	} while (entries_left != 1u);
	if ((int8_t)all_done < 0)
	{
		io_write16(name_entry_time, 0u);
		old_entry_phase = io_read8(name_entry_state);
		io_write8(name_entry_state, old_entry_phase + 1u);
		done = 0u;
		return done;
	}
	entry = name_entry_records;
	entry_player = 0u;
	sprite_text_x = 0x98u;
	sprite_text_y = 0xD8u;
	do
	{
		name_entry_player = name_entry_player_records[(int8_t)((uint8_t)((uint32_t)entry_player << 1)) / 2];
		player_text_x = sprite_text_x;
		kept_word_high = player_text_x >> 8;
		kept_word_low = player_text_x;
		if ((int8_t)NAME_ENTRY_SLOT(entry)->place >= 0)
			entry = name_entry_edit_initials_2p(entry, name_entry_player);
		next_player_text_x = (((uint32_t)kept_word_high << 8) | kept_word_low) + 0x70u;
		sprite_text_x = next_player_text_x;
		entry += 4u;
		entry_player++;
	} while (entry_player != 2u);
	done = 0u;
	return done;
}

/* The name entry: the players type their initials until all are done or the time (1792 frames) runs out,
   the sound stopped near the end. */
void name_entry_type_initials_2pj(uint16_t *p_entry, uint32_t *p_done)
{
	uint32_t done = *p_done;
	uint8_t all_done = 0, count = 0, timer_high = 0, timer_low = 0;
	uint16_t command = 0, entry = 0, name_entry_player = 0;
	uint8_t kept_word_high = 0, kept_word_low = 0;
	uint8_t entries_left = 0, old_entry_phase = 0;
	uint16_t entry_time = 0, new_entry_time = 0, player_text_x = 0, next_player_text_x = 0;

	entry_time = io_read16(name_entry_time);
	new_entry_time = entry_time + 1u;
	timer_high = (uint8_t)(new_entry_time >> 8);
	timer_low = (uint8_t)new_entry_time;
	io_write16(name_entry_time, ((uint32_t)timer_high << 8) | timer_low);
	if ((uint16_t)(((uint32_t)timer_high << 8) | timer_low) == 0x700u)
		name_entry_save_2pj(&entry, &done);
	else
	{
		if ((uint16_t)(((uint32_t)timer_high << 8) | timer_low) == 0x6C0u)
		{
			command = 0xFD00u;
			vector_queue_sound_always_2pj(command);
		}
		entry = name_entry_records;
		all_done = 0x80u;
		count = 2u;
		do
		{
			all_done &= NAME_ENTRY_SLOT(entry)->place;
			entry += 4u;
			entries_left = count;
			count = entries_left - 1u;
		} while (entries_left != 1u);
		if ((int8_t)all_done < 0)
		{
			io_write16(name_entry_time, 0u);
			old_entry_phase = io_read8(name_entry_state);
			io_write8(name_entry_state, old_entry_phase + 1u);
			done = 0u;
		}
		else
		{
			entry = name_entry_records;
			entry_player = 0u;
			sprite_text_x = 0x98u;
			sprite_text_y = 0xD8u;
			do
			{
				name_entry_player = name_entry_player_records[(int8_t)((uint8_t)((uint32_t)entry_player << 1)) / 2];
				player_text_x = sprite_text_x;
				kept_word_high = player_text_x >> 8;
				kept_word_low = player_text_x;
				if ((int8_t)NAME_ENTRY_SLOT(entry)->place >= 0)
					entry = name_entry_edit_initials_2pj(entry, name_entry_player);
				next_player_text_x = (((uint32_t)kept_word_high << 8) | kept_word_low) + 0x70u;
				sprite_text_x = next_player_text_x;
				entry += 4u;
				entry_player++;
			} while (entry_player != 2u);
			done = 0u;
		}
	}
	*p_entry = entry;
	*p_done = done;
}

/* The name entry: everyone done, waits 256 frames before saving. */
uint32_t name_entry_linger_4p(void)
{
	uint32_t done = 0;
	uint16_t command = 0, timer = 0;
	uint16_t entry_time = 0;

	entry_time = io_read16(name_entry_time);
	timer = entry_time + 1u;
	io_write16(name_entry_time, timer);
	if (timer == 0x100u)
		return name_entry_save_4p_2p();
	if (timer == 0xC0u)
	{
		command = 0xFD00u;
		vector_queue_sound_always_4p(command);
	}
	done = 0u;
	return done;
}

/* The name entry: everyone done, waits 256 frames before saving. */
void name_entry_linger_2pj(uint16_t *p_x, uint32_t *p_done)
{
	uint16_t x = (uint16_t)*p_x;
	uint32_t done = *p_done;
	uint16_t command = 0, timer = 0;
	uint16_t entry_time = 0;

	entry_time = io_read16(name_entry_time);
	timer = entry_time + 1u;
	io_write16(name_entry_time, timer);
	if (timer == 0x100u)
		name_entry_save_2pj(&x, &done);
	else
	{
		if (timer == 0xC0u)
		{
			command = 0xFD00u;
			vector_queue_sound_always_2pj(command);
		}
		done = 0u;
	}
	*p_x = x;
	*p_done = done;
}

/* The name entry: puts each player who made the table into it with its initials and score (carry: done). */
uint32_t name_entry_save_4p(void)
{
	uint32_t done = 0;
	uint8_t player = 0, score_low = 0, third_initial = 0;
	uint16_t name_entry_player = 0, place = 0, ranked = 0;
	uint8_t entries_to_save = 0;
	uint8_t ranked_place = 0, insert_place = 0, players_left = 0;
	uint16_t initials = 0, initials_at = 0, first_initials = 0, score = 0, player_score = 0;

	ranked = name_entry_ranking;
	entries_to_save = 4u;
	do
	{
		ranked_place = NAME_ENTRY_RANK(ranked)->place;
		if ((int8_t)ranked_place >= 0)
		{
			player = NAME_ENTRY_RANK(ranked)->player;
			new_high_score_player = player;
			name_entry_player = name_entry_player_records[(int8_t)((uint8_t)((uint32_t)player << 1)) / 2];
			initials = NAME_ENTRY_PLAYER_4p(name_entry_player)->initials;
			initials_at = initials;
			first_initials = (((uint32_t)NAME_INITIALS(initials_at)->initial_1 << 8u) | NAME_INITIALS(initials_at)->initial_2);
			new_high_score = first_initials;
			third_initial = NAME_INITIALS(initials_at)->initial_3;
			new_high_score_initial_3 = third_initial;
			score = NAME_ENTRY_PLAYER_4p(name_entry_player)->score;
			player_score = WORD_VARIABLE(score)->value;
			score_low = (uint8_t)player_score;
			new_high_score_points = ((uint32_t)(player_score >> 8) << 8) | (score_low & 0xFFu);
			insert_place = NAME_ENTRY_RANK(ranked)->place;
			place = (score_low & 0xFFu) | ((uint32_t)insert_place << 8);
			vector_insert_high_score(place);
		}
		ranked += 2u;
		players_left = entries_to_save;
		entries_to_save = players_left - 1u;
	} while (players_left != 1u);
	done = 1u;
	return done;
}

/* The name entry: puts each player who made the table into it with its initials and score (carry: done). */
uint32_t name_entry_save_2p(void)
{
	uint32_t done = 0;
	uint8_t score_low = 0, third_initial = 0;
	uint16_t name_entry_player = 0, place = 0, ranked = 0;
	uint8_t stack = 0;
	uint8_t place_2 = 0, insert_place = 0;
	uint16_t character = 0, initials = 0, initials_at = 0, first_initials = 0, score = 0, player_score = 0;

	ranked = name_entry_ranking;
	stack = 0u;
	do
	{
		name_entry_player = name_entry_player_records[(int8_t)((uint8_t)((uint32_t)NAME_ENTRY_RANK(ranked)->player << 1)) / 2];
		place_2 = NAME_ENTRY_RANK(ranked)->place;
		if ((int8_t)place_2 >= 0)
		{
			character = NAME_ENTRY_PLAYER_2p(name_entry_player)->character;
			new_high_score_player = mem_read8(character);
			initials = NAME_ENTRY_PLAYER_2p(name_entry_player)->initials;
			initials_at = initials;
			first_initials = (((uint32_t)NAME_INITIALS(initials_at)->initial_1 << 8u) | NAME_INITIALS(initials_at)->initial_2);
			new_high_score = first_initials;
			third_initial = NAME_INITIALS(initials_at)->initial_3;
			new_high_score_initial_3 = third_initial;
			score = NAME_ENTRY_PLAYER_2p(name_entry_player)->score;
			player_score = WORD_VARIABLE(score)->value;
			score_low = (uint8_t)player_score;
			new_high_score_points = ((uint32_t)(player_score >> 8) << 8) | (score_low & 0xFFu);
			insert_place = NAME_ENTRY_RANK(ranked)->place;
			place = (score_low & 0xFFu) | ((uint32_t)insert_place << 8);
			vector_insert_high_score(place);
		}
		ranked += 2u;
		stack = stack + 1u;
	} while (stack != 2u);
	done = 1u;
	return done;
}

/* The name entry: puts each player who made the table into it with its initials and score (carry: done). */
void name_entry_save_2pj(uint16_t *p_ranked, uint32_t *p_done)
{
	uint32_t done = *p_done;
	uint8_t score_low = 0, third_initial = 0;
	uint16_t name_entry_player = 0, place = 0, ranked = 0;
	uint8_t stack = 0;
	uint8_t place_2 = 0, insert_place = 0;
	uint16_t character = 0, initials = 0, initials_at = 0, first_initials = 0, score = 0, player_score = 0;

	ranked = name_entry_ranking;
	stack = 0u;
	do
	{
		name_entry_player = name_entry_player_records[(int8_t)((uint8_t)((uint32_t)NAME_ENTRY_RANK(ranked)->player << 1)) / 2];
		place_2 = NAME_ENTRY_RANK(ranked)->place;
		if ((int8_t)place_2 >= 0)
		{
			character = NAME_ENTRY_PLAYER_2pj(name_entry_player)->character;
			new_high_score_player = mem_read8(character);
			initials = NAME_ENTRY_PLAYER_2pj(name_entry_player)->initials;
			initials_at = initials;
			first_initials = (((uint32_t)NAME_INITIALS(initials_at)->initial_1 << 8u) | NAME_INITIALS(initials_at)->initial_2);
			new_high_score = first_initials;
			third_initial = NAME_INITIALS(initials_at)->initial_3;
			new_high_score_initial_3 = third_initial;
			score = NAME_ENTRY_PLAYER_2pj(name_entry_player)->score;
			player_score = WORD_VARIABLE(score)->value;
			score_low = (uint8_t)player_score;
			new_high_score_points = ((uint32_t)(player_score >> 8) << 8) | (score_low & 0xFFu);
			insert_place = NAME_ENTRY_RANK(ranked)->place;
			place = (score_low & 0xFFu) | ((uint32_t)insert_place << 8);
			vector_insert_high_score(place);
		}
		ranked += 2u;
		stack = stack + 1u;
	} while (stack != 2u);
	done = 1u;
	*p_ranked = ranked;
	*p_done = done;
}

/* The name entry: orders the four players by their scores, best first. */
void name_entry_rank_players_4p(void)
{
	uint8_t next_place = 0, player = 0;
	uint16_t other = 0, ranked = 0, score_addresses = 0;
	uint16_t other_score = 0, ranked_player_score = 0;

	ranked = name_entry_ranking;
	io_write8(name_entry_ranking, 0u);
	io_write8(0x3862u, 1u);
	io_write8(0x3864u, 2u);
	io_write8(0x3866u, 3u);
	score_addresses = player_score_addresses_ADDRESS;
	rank_place = 0u;
	do
	{
		other = ranked + 2u;
		next_place = rank_place + 1u;
		if (next_place != 4u)
		{
			rank_other_place = next_place;
			do
			{
				other_score = WORD_VARIABLE(SCORE_ADDRESS(score_addresses + (int8_t)((uint32_t)NAME_ENTRY_RANK(other)->player << 1)))->value;
				rank_other_score = other_score;
				ranked_player_score = WORD_VARIABLE(SCORE_ADDRESS(score_addresses + (int8_t)((uint32_t)NAME_ENTRY_RANK(ranked)->player << 1)))->value;
				if (ranked_player_score <= rank_other_score)
				{
					player = NAME_ENTRY_RANK(ranked)->player;
					NAME_ENTRY_RANK(ranked)->player = NAME_ENTRY_RANK(other)->player;
					NAME_ENTRY_RANK(other)->player = player;
				}
				other += 2u;
				rank_other_place++;
			} while (rank_other_place != 4u);
		}
		ranked += 2u;
		rank_place++;
	} while (rank_place != 4u);
}

/* The name entry: orders the four players by their scores, best first. */
void name_entry_rank_players_2p(void)
{
	uint16_t u = 0;

	u = name_entry_ranking;
	io_write8(name_entry_ranking, 0u);
	io_write8(0x3862u, 1u);
	if (marge_score < homer_score)
	{
		io_write8(u, 1u);
		mem_write8(u + 2u, 0u);
	}
}

/* The name entry: one player's initials: right and left change the letter (held, they repeat), a button
   takes it and moves on; draws them with the current letter pulsing. */
uint16_t name_entry_edit_initials_4p(uint16_t entry, uint16_t name_entry_player)
{
	bool L_022382 = false, L_0223B2 = false;
	uint8_t control = 0, initial = 0, letter = 0;
	uint16_t command = 0, initials = 0, letter_and_colour = 0, sprite = 0;
	uint8_t kept_pointer_low = 0, kept_pointer_high = 0;
	uint8_t up_initial = 0, down_initial = 0, next_initial = 0, last_initial = 0, player_colour = 0, letters_left = 0;
	uint16_t repeat_wait = 0, repeat_wait_2 = 0, controls_pressed = 0, repeat_wait_3 = 0, controls_held = 0, repeat_wait_4 = 0, initials_2 = 0, letter_up_at = 0, controls_pressed_2 = 0, repeat_wait_5 = 0, controls_held_2 = 0, repeat_wait_6 = 0, initials_3 = 0, letter_down_at = 0, controls_pressed_3 = 0, initials_4 = 0, initials_5 = 0, letter_at = 0, letter_x = 0, next_letter_x = 0;

	repeat_wait = NAME_ENTRY_PLAYER_4p(name_entry_player)->repeat_wait;
	if (BYTE_VARIABLE(repeat_wait)->value != 0u)
	{
		repeat_wait_2 = NAME_ENTRY_PLAYER_4p(name_entry_player)->repeat_wait;
		BYTE_VARIABLE(repeat_wait_2)->value--;
	}
	controls_pressed = NAME_ENTRY_PLAYER_4p(name_entry_player)->controls_pressed;
	if ((BYTE_VARIABLE(controls_pressed)->value & 2u) != 0u)
		L_022382 = true;
	else
	{
		repeat_wait_3 = NAME_ENTRY_PLAYER_4p(name_entry_player)->repeat_wait;
		if (BYTE_VARIABLE(repeat_wait_3)->value == 0u)
		{
			controls_held = NAME_ENTRY_PLAYER_4p(name_entry_player)->controls_held;
			L_022382 = (BYTE_VARIABLE(controls_held)->value & 2u) != 0u;
		}
	}
	if (L_022382)
	{
		repeat_wait_4 = NAME_ENTRY_PLAYER_4p(name_entry_player)->repeat_wait;
		BYTE_VARIABLE(repeat_wait_4)->value = 0xFu;
		command = 0x4500u;
		vector_queue_sound_always_4p(command);
		up_initial = NAME_ENTRY_SLOT(entry)->initial;
		initial = up_initial;
		initials_2 = NAME_ENTRY_PLAYER_4p(name_entry_player)->initials;
		initials = initials_2;
		letter_up_at = initials + (int8_t)initial;
		mem_write8(letter_up_at, mem_read8(letter_up_at) + 1u);
		letter = mem_read8(initials + (int8_t)initial);
		if (letter > 0x62u)
			letter = 0x40u;
		mem_write8(initials + (int8_t)initial, letter);
	}
	controls_pressed_2 = NAME_ENTRY_PLAYER_4p(name_entry_player)->controls_pressed;
	if ((BYTE_VARIABLE(controls_pressed_2)->value & 1u) != 0u)
		L_0223B2 = true;
	else
	{
		repeat_wait_5 = NAME_ENTRY_PLAYER_4p(name_entry_player)->repeat_wait;
		if (BYTE_VARIABLE(repeat_wait_5)->value == 0u)
		{
			controls_held_2 = NAME_ENTRY_PLAYER_4p(name_entry_player)->controls_held;
			L_0223B2 = (BYTE_VARIABLE(controls_held_2)->value & 1u) != 0u;
		}
	}
	if (L_0223B2)
	{
		repeat_wait_6 = NAME_ENTRY_PLAYER_4p(name_entry_player)->repeat_wait;
		BYTE_VARIABLE(repeat_wait_6)->value = 0xFu;
		command = 0x4500u;
		vector_queue_sound_always_4p(command);
		down_initial = NAME_ENTRY_SLOT(entry)->initial;
		initial = down_initial;
		initials_3 = NAME_ENTRY_PLAYER_4p(name_entry_player)->initials;
		initials = initials_3;
		letter_down_at = initials + (int8_t)initial;
		mem_write8(letter_down_at, mem_read8(letter_down_at) - 1u);
		letter = mem_read8(initials + (int8_t)initial);
		if (letter < 0x40u)
			letter = 0x62u;
		mem_write8(initials + (int8_t)initial, letter);
	}
	controls_pressed_3 = NAME_ENTRY_PLAYER_4p(name_entry_player)->controls_pressed;
	if ((BYTE_VARIABLE(controls_pressed_3)->value & 0x30u) != 0u)
	{
		command = 0x4400u;
		vector_queue_sound_always_4p(command);
		next_initial = NAME_ENTRY_SLOT(entry)->initial;
		initial = next_initial;
		if (initial == 2u)
			NAME_ENTRY_SLOT(entry)->place = 0xFFu;
		else
		{
			initial++;
			initials_4 = NAME_ENTRY_PLAYER_4p(name_entry_player)->initials;
			mem_write8(initials_4 + (int8_t)initial, 0x41u);
			NAME_ENTRY_SLOT(entry)->initial = initial;
		}
	}
	entry_player_record = name_entry_player;
	initials_5 = NAME_ENTRY_PLAYER_4p(name_entry_player)->initials;
	initials = initials_5;
	sprite = NAME_ENTRY_PLAYER_4p(name_entry_player)->sprites + 0x80u;
	last_initial = NAME_ENTRY_SLOT(entry)->initial;
	initials_left = last_initial + 1u;
	do
	{
		kept_pointer_high = sprite >> 8;
		kept_pointer_low = (uint8_t)sprite;
		letter_at = initials;
		initials = letter_at + 1u;
		player_colour = io_read8(entry_player_record + 0x18u);
		sprite = ((uint32_t)kept_pointer_high << 8) | kept_pointer_low;
		letter_and_colour = ((uint32_t)mem_read8(letter_at) << 8) | (uint8_t)(player_colour + 0xAu);
		sprite = print_sprite_letter(sprite, letter_and_colour);
		if (mem_read8(entry) != 0xFFu && initials_left == 1u)
		{
			control = board_control | 2u;
			board_control = control;
			io_write8(board_control_register, control);
			kept_pointer_high = entry >> 8;
			kept_pointer_low = (uint8_t)entry;
			SPRITE_ENTRY(sprite - 0x10u)->zoom_y = name_entry_cursor_zooms[((uint8_t)frame_count & 0x1Fu) >> 1];
			entry = ((uint32_t)kept_pointer_high << 8) | kept_pointer_low;
			control = board_control & ~3u;
			board_control = control;
			io_write8(board_control_register, control);
		}
		letter_x = sprite_text_x;
		next_letter_x = letter_x + 0x10u;
		sprite_text_x = next_letter_x;
		letters_left = initials_left;
		initials_left = letters_left - 1u;
	} while (letters_left != 1u);
	return entry;
}

/* The name entry: one player's initials: right and left change the letter (held, they repeat), a button
   takes it and moves on; draws them with the current letter pulsing. */
uint16_t name_entry_edit_initials_2p(uint16_t entry, uint16_t name_entry_player)
{
	bool L_02234D = false, L_022380 = false;
	uint8_t control = 0, initial = 0, letter = 0;
	uint16_t command = 0, initials = 0, letter_and_colour = 0, sprite = 0;
	uint8_t kept_pointer_low = 0, kept_pointer_high = 0;
	uint8_t up_initial = 0, down_initial = 0, next_initial = 0, last_initial = 0, letters_left = 0;
	uint16_t repeat_wait = 0, repeat_wait_2 = 0, controls_pressed = 0, repeat_wait_3 = 0, controls_held = 0, controls_last = 0, repeat_wait_4 = 0, initials_2 = 0, letter_up_at = 0, controls_pressed_2 = 0, repeat_wait_5 = 0, controls_held_2 = 0, controls_last_2 = 0, repeat_wait_6 = 0, initials_3 = 0, letter_down_at = 0, controls_pressed_3 = 0, initials_4 = 0, initials_5 = 0, letter_at = 0, t1 = 0, letter_x = 0, next_letter_x = 0;

	repeat_wait = NAME_ENTRY_PLAYER_2p(name_entry_player)->repeat_wait;
	if (BYTE_VARIABLE(repeat_wait)->value != 0u)
	{
		repeat_wait_2 = NAME_ENTRY_PLAYER_2p(name_entry_player)->repeat_wait;
		BYTE_VARIABLE(repeat_wait_2)->value--;
	}
	controls_pressed = NAME_ENTRY_PLAYER_2p(name_entry_player)->controls_pressed;
	if ((BYTE_VARIABLE(controls_pressed)->value & 2u) != 0u)
		L_02234D = true;
	else
	{
		repeat_wait_3 = NAME_ENTRY_PLAYER_2p(name_entry_player)->repeat_wait;
		if (BYTE_VARIABLE(repeat_wait_3)->value == 0u)
		{
			controls_held = NAME_ENTRY_PLAYER_2p(name_entry_player)->controls_held;
			controls_last = NAME_ENTRY_PLAYER_2p(name_entry_player)->controls_last;
			L_02234D = (BYTE_VARIABLE(controls_held)->value & mem_read8(controls_last) & 2u) != 0u;
		}
	}
	if (L_02234D)
	{
		repeat_wait_4 = NAME_ENTRY_PLAYER_2p(name_entry_player)->repeat_wait;
		BYTE_VARIABLE(repeat_wait_4)->value = 0xFu;
		command = 0x4500u;
		vector_queue_sound_always_4p(command);
		up_initial = NAME_ENTRY_SLOT(entry)->initial;
		initial = up_initial;
		initials_2 = NAME_ENTRY_PLAYER_2p(name_entry_player)->initials;
		initials = initials_2;
		letter_up_at = initials + (int8_t)initial;
		mem_write8(letter_up_at, mem_read8(letter_up_at) + 1u);
		letter = mem_read8(initials + (int8_t)initial);
		if (letter > 0x62u)
			letter = 0x40u;
		mem_write8(initials + (int8_t)initial, letter);
	}
	controls_pressed_2 = NAME_ENTRY_PLAYER_2p(name_entry_player)->controls_pressed;
	if ((BYTE_VARIABLE(controls_pressed_2)->value & 1u) != 0u)
		L_022380 = true;
	else
	{
		repeat_wait_5 = NAME_ENTRY_PLAYER_2p(name_entry_player)->repeat_wait;
		if (BYTE_VARIABLE(repeat_wait_5)->value == 0u)
		{
			controls_held_2 = NAME_ENTRY_PLAYER_2p(name_entry_player)->controls_held;
			controls_last_2 = NAME_ENTRY_PLAYER_2p(name_entry_player)->controls_last;
			L_022380 = (BYTE_VARIABLE(controls_held_2)->value & mem_read8(controls_last_2) & 1u) != 0u;
		}
	}
	if (L_022380)
	{
		repeat_wait_6 = NAME_ENTRY_PLAYER_2p(name_entry_player)->repeat_wait;
		BYTE_VARIABLE(repeat_wait_6)->value = 0xFu;
		command = 0x4500u;
		vector_queue_sound_always_4p(command);
		down_initial = NAME_ENTRY_SLOT(entry)->initial;
		initial = down_initial;
		initials_3 = NAME_ENTRY_PLAYER_2p(name_entry_player)->initials;
		initials = initials_3;
		letter_down_at = initials + (int8_t)initial;
		mem_write8(letter_down_at, mem_read8(letter_down_at) - 1u);
		letter = mem_read8(initials + (int8_t)initial);
		if (letter < 0x40u)
			letter = 0x62u;
		mem_write8(initials + (int8_t)initial, letter);
	}
	controls_pressed_3 = NAME_ENTRY_PLAYER_2p(name_entry_player)->controls_pressed;
	if ((BYTE_VARIABLE(controls_pressed_3)->value & 0x30u) != 0u)
	{
		command = 0x4400u;
		vector_queue_sound_always_4p(command);
		next_initial = NAME_ENTRY_SLOT(entry)->initial;
		initial = next_initial;
		if (initial == 2u)
			NAME_ENTRY_SLOT(entry)->place = 0xFFu;
		else
		{
			initial++;
			initials_4 = NAME_ENTRY_PLAYER_2p(name_entry_player)->initials;
			mem_write8(initials_4 + (int8_t)initial, 0x41u);
			NAME_ENTRY_SLOT(entry)->initial = initial;
		}
	}
	entry_player_record = name_entry_player;
	initials_5 = NAME_ENTRY_PLAYER_2p(name_entry_player)->initials;
	initials = initials_5;
	sprite = NAME_ENTRY_PLAYER_2p(name_entry_player)->sprites + 0x80u;
	last_initial = NAME_ENTRY_SLOT(entry)->initial;
	initials_left = last_initial + 1u;
	do
	{
		kept_pointer_high = sprite >> 8;
		kept_pointer_low = (uint8_t)sprite;
		letter_at = initials;
		initials = letter_at + 1u;
		t1 = io_read16(entry_player_record + 0x19u);
		sprite = ((uint32_t)kept_pointer_high << 8) | kept_pointer_low;
		letter_and_colour = ((uint32_t)mem_read8(letter_at) << 8) | (uint8_t)(mem_read8(t1) + 0xAu);
		sprite = print_sprite_letter(sprite, letter_and_colour);
		if (mem_read8(entry) != 0xFFu && initials_left == 1u)
		{
			control = board_control | 2u;
			board_control = control;
			io_write8(board_control_register, control);
			kept_pointer_high = entry >> 8;
			kept_pointer_low = (uint8_t)entry;
			SPRITE_ENTRY(sprite - 0x10u)->zoom_y = name_entry_cursor_zooms[((uint8_t)frame_count & 0x1Fu) >> 1];
			entry = ((uint32_t)kept_pointer_high << 8) | kept_pointer_low;
			control = board_control & ~3u;
			board_control = control;
			io_write8(board_control_register, control);
		}
		letter_x = sprite_text_x;
		next_letter_x = letter_x + 0x10u;
		sprite_text_x = next_letter_x;
		letters_left = initials_left;
		initials_left = letters_left - 1u;
	} while (letters_left != 1u);
	return entry;
}

/* The name entry: one player's initials: right and left change the letter (held, they repeat), a button
   takes it and moves on; draws them with the current letter pulsing. */
uint16_t name_entry_edit_initials_2pj(uint16_t entry, uint16_t name_entry_player)
{
	bool L_022344 = false, L_022377 = false;
	uint8_t control = 0, initial = 0, letter = 0;
	uint16_t command = 0, initials = 0, letter_and_colour = 0, sprite = 0;
	uint8_t kept_pointer_low = 0, kept_pointer_high = 0;
	uint8_t up_initial = 0, down_initial = 0, t1 = 0, next_initial = 0, last_initial = 0, letters_left = 0;
	uint16_t repeat_wait = 0, repeat_wait_2 = 0, controls_pressed = 0, repeat_wait_3 = 0, controls_held = 0, sprites = 0, repeat_wait_4 = 0, initials_2 = 0, letter_up_at = 0, controls_pressed_2 = 0, repeat_wait_5 = 0, controls_held_2 = 0, sprites_2 = 0, repeat_wait_6 = 0, initials_3 = 0, letter_down_at = 0, controls_pressed_3 = 0, initials_4 = 0, initials_5 = 0, letter_at = 0, t2 = 0, letter_x = 0, next_letter_x = 0;

	repeat_wait = NAME_ENTRY_PLAYER_2pj(name_entry_player)->repeat_wait;
	if (BYTE_VARIABLE(repeat_wait)->value != 0u)
	{
		repeat_wait_2 = NAME_ENTRY_PLAYER_2pj(name_entry_player)->repeat_wait;
		BYTE_VARIABLE(repeat_wait_2)->value--;
	}
	controls_pressed = NAME_ENTRY_PLAYER_2pj(name_entry_player)->controls_pressed;
	if ((BYTE_VARIABLE(controls_pressed)->value & 2u) != 0u)
		L_022344 = true;
	else
	{
		repeat_wait_3 = NAME_ENTRY_PLAYER_2pj(name_entry_player)->repeat_wait;
		if (BYTE_VARIABLE(repeat_wait_3)->value == 0u)
		{
			controls_held = NAME_ENTRY_PLAYER_2pj(name_entry_player)->controls_held;
			sprites = NAME_ENTRY_PLAYER_2pj(name_entry_player + 0x1Du)->sprites;
			L_022344 = (BYTE_VARIABLE(controls_held)->value & mem_read8(sprites) & 2u) != 0u;
		}
	}
	if (L_022344)
	{
		repeat_wait_4 = NAME_ENTRY_PLAYER_2pj(name_entry_player)->repeat_wait;
		BYTE_VARIABLE(repeat_wait_4)->value = 0xFu;
		command = 0x4500u;
		vector_queue_sound_always_2pj(command);
		up_initial = NAME_ENTRY_SLOT(entry)->initial;
		initial = up_initial;
		initials_2 = NAME_ENTRY_PLAYER_2pj(name_entry_player)->initials;
		initials = initials_2;
		letter_up_at = initials + (int8_t)initial;
		mem_write8(letter_up_at, mem_read8(letter_up_at) + 1u);
		letter = mem_read8(initials + (int8_t)initial);
		if (letter > 0x62u)
			letter = 0x40u;
		mem_write8(initials + (int8_t)initial, letter);
	}
	controls_pressed_2 = NAME_ENTRY_PLAYER_2pj(name_entry_player)->controls_pressed;
	if ((BYTE_VARIABLE(controls_pressed_2)->value & 1u) != 0u)
		L_022377 = true;
	else
	{
		repeat_wait_5 = NAME_ENTRY_PLAYER_2pj(name_entry_player)->repeat_wait;
		if (BYTE_VARIABLE(repeat_wait_5)->value == 0u)
		{
			controls_held_2 = NAME_ENTRY_PLAYER_2pj(name_entry_player)->controls_held;
			sprites_2 = NAME_ENTRY_PLAYER_2pj(name_entry_player + 0x1Du)->sprites;
			L_022377 = (BYTE_VARIABLE(controls_held_2)->value & mem_read8(sprites_2) & 1u) != 0u;
		}
	}
	if (L_022377)
	{
		repeat_wait_6 = NAME_ENTRY_PLAYER_2pj(name_entry_player)->repeat_wait;
		BYTE_VARIABLE(repeat_wait_6)->value = 0xFu;
		command = 0x4500u;
		vector_queue_sound_always_2pj(command);
		down_initial = NAME_ENTRY_SLOT(entry)->initial;
		initial = down_initial;
		initials_3 = NAME_ENTRY_PLAYER_2pj(name_entry_player)->initials;
		initials = initials_3;
		letter_down_at = initials + (int8_t)initial;
		mem_write8(letter_down_at, mem_read8(letter_down_at) - 1u);
		letter = mem_read8(initials + (int8_t)initial);
		if (letter < 0x40u)
			letter = 0x62u;
		mem_write8(initials + (int8_t)initial, letter);
	}
	controls_pressed_3 = NAME_ENTRY_PLAYER_2pj(name_entry_player)->controls_pressed;
	if ((BYTE_VARIABLE(controls_pressed_3)->value & 0x30u) != 0u)
	{
		t1 = io_read8(0x386Cu);
		io_write8(0x386Cu, t1 + 1u);
		command = 0x4400u;
		vector_queue_sound_always_2pj(command);
		next_initial = NAME_ENTRY_SLOT(entry)->initial;
		initial = next_initial;
		if (initial == 2u)
			NAME_ENTRY_SLOT(entry)->place = 0xFFu;
		else
		{
			initial++;
			initials_4 = NAME_ENTRY_PLAYER_2pj(name_entry_player)->initials;
			mem_write8(initials_4 + (int8_t)initial, 0x41u);
			NAME_ENTRY_SLOT(entry)->initial = initial;
		}
	}
	entry_player_record = name_entry_player;
	initials_5 = NAME_ENTRY_PLAYER_2pj(name_entry_player)->initials;
	initials = initials_5;
	sprite = NAME_ENTRY_PLAYER_2pj(name_entry_player)->sprites + 0x80u;
	last_initial = NAME_ENTRY_SLOT(entry)->initial;
	initials_left = last_initial + 1u;
	do
	{
		kept_pointer_high = sprite >> 8;
		kept_pointer_low = (uint8_t)sprite;
		letter_at = initials;
		initials = letter_at + 1u;
		t2 = io_read16(entry_player_record + 0x19u);
		sprite = ((uint32_t)kept_pointer_high << 8) | kept_pointer_low;
		letter_and_colour = ((uint32_t)mem_read8(letter_at) << 8) | (uint8_t)(mem_read8(t2) + 0xAu);
		sprite = print_sprite_letter(sprite, letter_and_colour);
		if (mem_read8(entry) != 0xFFu && initials_left == 1u)
		{
			control = board_control | 2u;
			board_control = control;
			io_write8(board_control_register, control);
			kept_pointer_high = entry >> 8;
			kept_pointer_low = (uint8_t)entry;
			SPRITE_ENTRY(sprite - 0x10u)->zoom_y = name_entry_cursor_zooms[((uint8_t)frame_count & 0x1Fu) >> 1];
			entry = ((uint32_t)kept_pointer_high << 8) | kept_pointer_low;
			control = board_control & ~3u;
			board_control = control;
			io_write8(board_control_register, control);
		}
		letter_x = sprite_text_x;
		next_letter_x = letter_x + 0x10u;
		sprite_text_x = next_letter_x;
		letters_left = initials_left;
		initials_left = letters_left - 1u;
	} while (letters_left != 1u);
	return entry;
}

/* The name entry: prints a letter as a taller sprite (the scores' digits). */
uint16_t name_entry_print_tall_letter_4p(uint16_t sprite, uint16_t letter_and_colour)
{
	uint8_t control = 0;

	sprite = print_sprite_letter(sprite, letter_and_colour);
	control = board_control | 2u;
	board_control = control;
	io_write8(board_control_register, control);
	SPRITE_ENTRY(sprite - 0x10u)->zoom_y_word = 0x30u;
	control = board_control & ~3u;
	board_control = control;
	io_write8(board_control_register, control);
	return sprite;
}

/* The name entry: prints a letter as a taller sprite (the scores' digits). */
void name_entry_print_tall_letter_2pj(uint16_t sprite, uint16_t letter_and_colour)
{
	uint8_t control = 0;

	sprite = print_sprite_letter(sprite, letter_and_colour);
	control = board_control | 2u;
	board_control = control;
	io_write8(board_control_register, control);
	SPRITE_ENTRY(sprite - 0x10u)->zoom_y_word = 0x30u;
	control = board_control & ~3u;
	board_control = control;
	io_write8(board_control_register, control);
}

/* The name entry: draws one of the pictures of tiles (a box or a player's face) in a player's column, or
   blanks it. */
void name_entry_draw_picture_4p(uint16_t column_and_picture)
{
	uint8_t colour = 0, colour_2 = 0, column = 0;
	uint16_t picture = 0, tile = 0;
	uint8_t block_colour = 0, picture_number = 0, column_number = 0, column_tiles = 0, columns_to_draw = 0, column_palette = 0, rows_to_draw = 0, block_width = 0, column_and_blank = 0;
	uint8_t columns_left = 0, rows_left = 0;
	uint16_t column_2 = 0, block = 0, width_at = 0, height_at = 0, colour_at = 0, tile_code_at = 0, tile_place = 0, end_mark_at = 0;

	column = (uint8_t)(column_and_picture >> 8);
	column_and_blank = column;
	column_number = column & 0x7Fu;
	picture_number = (uint8_t)column_and_picture;
	column_2 = (((uint32_t)name_entry_columns[(int8_t)((uint32_t)column_number << 1) / 2].column << 8u) | name_entry_columns[(int8_t)((uint32_t)column_number << 1) / 2].palette);
	column_tiles = column_2 >> 8;
	column_palette = column_2;
	picture = name_entry_pictures[(int8_t)((uint8_t)((uint32_t)picture_number << 1)) / 2];
	do
	{
		block = picture;
		tile = mem_read16(block) + (int8_t)column_tiles;
		width_at = block + 2u;
		block_width = mem_read8(width_at);
		height_at = width_at + 1u;
		rows_to_draw = mem_read8(height_at);
		colour_at = height_at + 1u;
		picture = colour_at + 1u;
		colour = mem_read8(colour_at) | column_palette;
		if ((int8_t)column_and_blank < 0)
			colour = 0u;
		block_colour = colour;
		do
		{
			columns_to_draw = block_width;
			colour_2 = block_colour;
			do
			{
				mem_write8(tile - 0x2000u, colour_2);
				tile_code_at = picture;
				picture = tile_code_at + 1u;
				tile_place = tile;
				tile = tile_place + 1u;
				mem_write8(tile_place, mem_read8(tile_code_at));
				columns_left = columns_to_draw;
				columns_to_draw = columns_left - 1u;
			} while (columns_left != 1u);
			tile += (int8_t)(0x40u - block_width);
			rows_left = rows_to_draw;
			rows_to_draw = rows_left - 1u;
		} while (rows_left != 1u);
		end_mark_at = picture;
		picture = end_mark_at + 1u;
	} while (mem_read8(end_mark_at) == 0u);
}

/* The name entry: draws one of the pictures of tiles (a box or a player's face) in a player's column, or
   blanks it. */
void name_entry_draw_picture_2p(uint16_t name_entry_player, uint16_t column_and_picture)
{
	uint8_t colour = 0, colour_2 = 0, column = 0;
	uint16_t picture = 0, tile = 0;
	uint8_t block_colour = 0, picture_number = 0, column_number = 0, stack = 0, columns_to_draw = 0, stack_13 = 0, rows_to_draw = 0, block_width = 0, column_and_blank = 0;
	uint8_t colour_3 = 0, columns_left = 0, rows_left = 0;
	uint16_t block = 0, width_at = 0, height_at = 0, colour_at = 0, tile_code_at = 0, tile_place = 0, end_mark_at = 0;

	column = (uint8_t)(column_and_picture >> 8);
	column_and_blank = column;
	column_number = column & 0x7Fu;
	picture_number = (uint8_t)column_and_picture;
	colour_3 = NAME_ENTRY_PLAYER_2p(name_entry_player)->colour;
	stack = colour_3 * 0xEu;
	stack_13 = NAME_ENTRY_COLUMN(name_entry_columns_ADDRESS + column_number)->column;
	picture = name_entry_pictures[(int8_t)((uint8_t)((uint32_t)picture_number << 1)) / 2];
	do
	{
		block = picture;
		tile = mem_read16(block) + (int8_t)stack;
		width_at = block + 2u;
		block_width = mem_read8(width_at);
		height_at = width_at + 1u;
		rows_to_draw = mem_read8(height_at);
		colour_at = height_at + 1u;
		picture = colour_at + 1u;
		colour = mem_read8(colour_at) | stack_13;
		if ((int8_t)column_and_blank < 0)
			colour = 0u;
		block_colour = colour;
		do
		{
			columns_to_draw = block_width;
			colour_2 = block_colour;
			do
			{
				mem_write8(tile - 0x2000u, colour_2);
				tile_code_at = picture;
				picture = tile_code_at + 1u;
				tile_place = tile;
				tile = tile_place + 1u;
				mem_write8(tile_place, mem_read8(tile_code_at));
				columns_left = columns_to_draw;
				columns_to_draw = columns_left - 1u;
			} while (columns_left != 1u);
			tile += (int8_t)(0x40u - block_width);
			rows_left = rows_to_draw;
			rows_to_draw = rows_left - 1u;
		} while (rows_left != 1u);
		end_mark_at = picture;
		picture = end_mark_at + 1u;
	} while (mem_read8(end_mark_at) == 0u);
}

/* The name entry phase, by game_step, the gauges hidden */
uint32_t name_entry_phase_4p(uint16_t controls_port, uint32_t left_caller)
{
	gauges_shown = 0u;
	switch ((int8_t)(uint8_t)((uint32_t)game_step << 1))
	{
	case 0:
		name_entry_start_4p(controls_port);
		return left_caller;
	case 2:
		name_entry_run_4p();
		return left_caller;
	case 4:
		name_entry_end_4p();
		return left_caller;
	case -128:
		return stage_3_cemetery_exit_4p(left_caller);
	case -126:
		return stage_3_cemetery_end_phase_4p_2p(controls_port, left_caller);
	case -124:
		stage_4_setup();
		return left_caller;
	case -122:
		stage_4_title(controls_port);
		return left_caller;
	case -120:
		return stage_4_begin_4p_2p(controls_port, left_caller);
	case -118:
		stage_4_opening();
		return left_caller;
	case -116:
		return stage_4_play_4p(left_caller);
	case -114:
		stage_4_over();
		return left_caller;
	case -112:
		return stage_4_exit_4p(left_caller);
	case -110:
		return stage_4_end_phase_4p_2p(left_caller);
	case -108:
		stage_5_setup();
		return left_caller;
	case -106:
		stage_5_title(controls_port);
		return left_caller;
	case -104:
		return stage_5_begin_4p_2p(controls_port, left_caller);
	case -102:
		stage_5_opening();
		return left_caller;
	case -100:
		return stage_5_play_4p(left_caller);
	case -98:
		stage_5_over();
		return left_caller;
	case -96:
		return stage_5_exit_4p_2p(left_caller);
	case -94:
		stage_5_closing_scene(controls_port);
		return left_caller;
	case -92:
		stage_5_end_phase_4p(controls_port);
		return left_caller;
	case -90:
		stage_6_setup();
		return left_caller;
	case -88:
		stage_6_title(controls_port);
		return left_caller;
	case -86:
		return stage_6_begin_4p_2p(controls_port, left_caller);
	case -84:
		stage_6_opening();
		return left_caller;
	case -82:
		return stage_6_play_4p(left_caller);
	case -80:
		stage_6_over();
		return left_caller;
	case -78:
		return stage_6_exit_4p(left_caller);
	case -76:
		stage_6_closing_scene_4p_2p(controls_port);
		return left_caller;
	case -74:
		stage_6_end_phase_4p(controls_port);
		return left_caller;
	case -72:
		bonus_2_setup();
		return left_caller;
	case -70:
		bonus_2_draw();
		return left_caller;
	case -68:
		bonus_2_intro_phase_4p_2p();
		return left_caller;
	case -66:
		bonus_2_run();
		return left_caller;
	case -64:
		bonus_2_wait();
		return left_caller;
	case -62:
		bonus_2_end_phase(controls_port);
		return left_caller;
	case -60:
		stage_7_setup();
		return left_caller;
	case -58:
		stage_7_title(controls_port);
		return left_caller;
	case -56:
		return stage_7_begin_4p_2p(controls_port, left_caller);
	case -54:
		stage_7_opening();
		return left_caller;
	case -52:
		return stage_7_play_4p(left_caller);
	case -50:
		stage_7_over();
		return left_caller;
	case -48:
		return stage_7_exit_4p(left_caller);
	case -46:
		return stage_7_closing_scene_4p_2p(controls_port, left_caller);
	case -44:
		return stage_7_end_phase_4p(controls_port, left_caller);
	case -42:
		stage_8_setup();
		return left_caller;
	case -40:
		stage_8_title(controls_port);
		return left_caller;
	case -38:
		stage_8_entrance(controls_port);
		return left_caller;
	case -36:
		return stage_8_begin_4p_2p(controls_port, left_caller);
	case -34:
		stage_8_opening();
		return left_caller;
	case -32:
		return stage_8_play_4p(left_caller);
	case -30:
		return stage_8_first_part_exit_4p(left_caller);
	case -28:
		return stage_8_story_4p_2p(controls_port, left_caller);
	case -26:
		return stage_8_robot_entrance_4p_2p(left_caller);
	case -24:
		return stage_8_final_fight_4p(left_caller);
	case -22:
		stage_8_over();
		return left_caller;
	case -20:
		return stage_8_exit_4p(left_caller);
	case -18:
		return stage_8_closing_scene_4p_2p(left_caller);
	case -16:
		return stage_8_objects_wait_4p(left_caller);
	case -14:
		return stage_8_end_phase_4p(controls_port, left_caller);
	case -12:
		ending_setup_4p();
		return left_caller;
	case -10:
		ending_run_4p(controls_port);
		return left_caller;
	case -8:
		ending_end();
		return left_caller;
	case -6:
		game_over_start();
		return left_caller;
	case -4:
		game_over_show();
		return left_caller;
	case -2:
		game_over_wait();
		return left_caller;
	}
	unreachable();
}

/* The name entry phase, by game_step, the gauges hidden */
void name_entry_phase_2pj(uint16_t controls_port)
{
	gauges_shown = 0u;
	switch ((int8_t)(uint8_t)((uint32_t)game_step << 1))
	{
	case 0:
		name_entry_start_2pj(controls_port);
		return;
	case 2:
		sub_07B035();
		return;
	case 4:
		name_entry_end_2pj();
		return;
	case -128:
		stage_3_cemetery_exit_2pj();
		return;
	case -126:
		stage_3_cemetery_end_phase_2pj(controls_port);
		return;
	case -124:
		stage_4_setup_2p();
		return;
	case -122:
		stage_4_title(controls_port);
		return;
	case -120:
		stage_4_begin_2pj(controls_port);
		return;
	case -118:
		stage_4_opening();
		return;
	case -116:
		stage_4_play_2pj();
		return;
	case -114:
		stage_4_over();
		return;
	case -112:
		stage_4_exit_2pj();
		return;
	case -110:
		stage_4_end_phase_2pj();
		return;
	case -108:
		stage_5_setup_2p();
		return;
	case -106:
		stage_5_title(controls_port);
		return;
	case -104:
		stage_5_begin_2pj(controls_port);
		return;
	case -102:
		stage_5_opening();
		return;
	case -100:
		stage_5_play_2pj();
		return;
	case -98:
		stage_5_over();
		return;
	case -96:
		stage_5_exit_2pj();
		return;
	case -94:
		stage_5_closing_scene_2p(controls_port);
		return;
	case -92:
		stage_5_end_phase_2pj(controls_port);
		return;
	case -90:
		stage_6_setup_2p();
		return;
	case -88:
		stage_6_title(controls_port);
		return;
	case -86:
		stage_6_begin_2pj(controls_port);
		return;
	case -84:
		stage_6_opening();
		return;
	case -82:
		stage_6_play_2pj();
		return;
	case -80:
		stage_6_over();
		return;
	case -78:
		stage_6_exit_2pj();
		return;
	case -76:
		stage_6_closing_scene_2pj();
		return;
	case -74:
		sub_07A998(controls_port);
		return;
	case -72:
		stage_6_end_phase_2pj(controls_port);
		return;
	case -70:
		bonus_2_setup();
		return;
	case -68:
		bonus_2_draw();
		return;
	case -66:
		bonus_2_intro_phase_2pj();
		return;
	case -64:
		bonus_2_run_2p();
		return;
	case -62:
		bonus_2_wait();
		return;
	case -60:
		bonus_2_end_phase(controls_port);
		return;
	case -58:
		stage_7_setup_2p();
		return;
	case -56:
		stage_7_title(controls_port);
		return;
	case -54:
		stage_7_begin_2pj(controls_port);
		return;
	case -52:
		stage_7_opening();
		return;
	case -50:
		stage_7_play_2pj();
		return;
	case -48:
		stage_7_over();
		return;
	case -46:
		stage_7_exit_2pj();
		return;
	case -44:
		stage_7_closing_scene_2pj(controls_port);
		return;
	case -42:
		stage_7_end_phase_2pj(controls_port);
		return;
	case -40:
		stage_8_setup_2p();
		return;
	case -38:
		stage_8_title(controls_port);
		return;
	case -36:
		stage_8_entrance(controls_port);
		return;
	case -34:
		stage_8_begin_2pj(controls_port);
		return;
	case -32:
		stage_8_opening_2p();
		return;
	case -30:
		stage_8_play_2pj();
		return;
	case -28:
		stage_8_first_part_exit_2pj();
		return;
	case -26:
		stage_8_story_2pj(controls_port);
		return;
	case -24:
		stage_8_robot_entrance_2pj();
		return;
	case -22:
		stage_8_final_fight_2pj();
		return;
	case -20:
		stage_8_over();
		return;
	case -18:
		stage_8_exit_2pj();
		return;
	case -16:
		stage_8_closing_scene_2pj();
		return;
	case -14:
		stage_8_objects_wait_2pj();
		return;
	case -12:
		stage_8_end_phase_2pj(controls_port);
		return;
	case -10:
		ending_setup_2pj();
		return;
	case -8:
		ending_run_2pj(controls_port);
		return;
	case -6:
		game_over_start();
		return;
	case -4:
		game_over_show();
		return;
	case -2:
		game_over_wait();
		return;
	}
}

/* Starts the name entry: its music, the objects running again, its palettes and background, map scene 03
   drawn */
void name_entry_start_4p(uint16_t palette_job)
{
	uint16_t command = 0, ignored16 = 0, ignored16_2 = 0, layer_and_columns = 0, request = 0, scroll_x = 0, scroll_y = 0;

	command = 0x9000u;
	queue_sound_always_4p(command);
	objects_frozen = 0u;
	scroll_x = 0xFFF0u;
	set_scroll_x(scroll_x);
	scroll_y = 0u;
	set_scroll_y(scroll_y);
	palette_request_kind = 1u;
	request = 0x70Du;
	palette_job = palette_request_4p_2p(palette_job, request);
	palette_request_kind = 1u;
	request = 0x880u;
	palette_job = palette_request_4p_2p(palette_job, request);
	palette_request_kind = 1u;
	request = 0x886u;
	palette_job = palette_request_4p_2p(palette_job, request);
	palette_request_kind = 3u;
	request = 0x3E36u;
	palette_request_4p_2p(palette_job, request);
	map_scene = 3u;
	map_area = 0u;
	set_area_tile_banks();
	io_write8(colour_bases_back_sprites_fixed, 0x3Fu);
	io_write8(colour_bases_layers_a_b, 0x36u);
	layer_and_columns = 0x2Cu;
	draw_layer_columns(layer_and_columns, &ignored16, &ignored16_2);
	io_write8(colour_bases_back_sprites_fixed, 0x13u);
	io_write8(colour_bases_layers_a_b, 0x2Cu);
	game_step++;
}

/* Starts the name entry: its music, the objects running again, its palettes and background, map scene 03
   drawn */
void name_entry_start_2pj(uint16_t palette_job)
{
	uint32_t zero = 0, negative = 0, overflow = 0, carry = 0;
	uint16_t command = 0, ignored16 = 0, ignored16_2 = 0, layer_and_columns = 0, request = 0, scroll_x = 0, scroll_y = 0;

	command = 0x9000u;
	queue_sound_always_2pj(command, &zero, &negative, &overflow, &carry);
	objects_frozen = 0u;
	scroll_x = 0xFFF0u;
	set_scroll_x(scroll_x);
	scroll_y = 0u;
	set_scroll_y(scroll_y);
	palette_request_kind = 1u;
	request = 0x70Du;
	palette_job = palette_request_2pj(palette_job, request);
	palette_request_kind = 1u;
	request = 0x880u;
	palette_job = palette_request_2pj(palette_job, request);
	palette_request_kind = 1u;
	request = 0x886u;
	palette_job = palette_request_2pj(palette_job, request);
	palette_request_kind = 3u;
	request = 0x3E36u;
	palette_request_2pj(palette_job, request);
	map_scene = 3u;
	map_area = 0u;
	set_area_tile_banks();
	io_write8(colour_bases_back_sprites_fixed, 0x3Fu);
	io_write8(colour_bases_layers_a_b, 0x36u);
	layer_and_columns = 0x2Cu;
	draw_layer_columns(layer_and_columns, &ignored16, &ignored16_2);
	io_write8(colour_bases_back_sprites_fixed, 0x13u);
	io_write8(colour_bases_layers_a_b, 0x2Cu);
	game_step++;
}

/* Ends the name entry: the sprites and the sound stopped, the game's end, and the attract set to show
   the high scores */
void name_entry_end_4p(void)
{
	uint16_t command = 0, request = 0, u = 0;

	clear_sprites();
	command = 0u;
	queue_sound_always_4p(command);
	u = end_game_4p_2p();
	palette_request_kind = 3u;
	request = 0u;
	palette_request_4p_2p(u, request);
	mode_step = 3u;
}

/* Ends the name entry: the sprites and the sound stopped, the game's end, and the attract set to show
   the high scores */
void name_entry_end_2pj(void)
{
	uint32_t zero = 0, negative = 0, overflow = 0, carry = 0;
	uint16_t command = 0, request = 0, u = 0;

	clear_sprites();
	command = 0u;
	queue_sound_always_2pj(command, &zero, &negative, &overflow, &carry);
	u = end_game_2pj();
	palette_request_kind = 3u;
	request = 0u;
	palette_request_2pj(u, request);
	mode_step = 6u;
}

/* What every stage's setup starts with: 486A cleared, the gauges hidden, the sprites and the scene's
   variables cleared, the sound stopped and the tile layers cleared */
void stage_setup_start_2p(void)
{
	uint16_t command = 0;

	gauges_shown = 0u;
	clear_sprites();
	reset_for_stage();
	command = 0u;
	queue_sound_4p(command);
	clear_tile_layers_2p();
}

/* What every stage's setup starts with: 486A cleared, the gauges hidden, the sprites and the scene's
   variables cleared, the sound stopped and the tile layers cleared */
void stage_setup_start_2pj(void)
{
	uint32_t zero = 0, negative = 0, overflow = 0, carry = 0;
	uint16_t command = 0;

	gauges_shown = 0u;
	clear_sprites();
	reset_for_stage();
	command = 0u;
	queue_sound_2pj(command, &zero, &negative, &overflow, &carry);
	clear_tile_layers_2p();
}

void sub_022199(uint16_t *p_x, uint32_t *p_done)
{
	uint32_t done = *p_done;
	uint16_t x = 0;

	name_entry_run_maggies();
	*p_x = x;
	name_entry_type_initials_2pj(p_x, &done);
	*p_done = done;
}

/* The name entry: moves the seven Maggies along the bottom (wrapping at x 180 back to 30), runs each
   one's state, then clears the "a letter was chosen" flag 386C. */
uint16_t name_entry_run_maggies(void)
{
	uint16_t x = 0;
	uint8_t t2 = 0, t3 = 0;
	uint16_t t1 = 0;

	x = OBJECT_ADDRESS(8);
	unk_48F0 = 7u;
	do
	{
		t1 = mem_read16(x + 0xCu);
		if ((int16_t)t1 >= 0x180)
			mem_write16(x + 0xCu, 0x30u);
		x = name_entry_maggie_run(x);
		x += 0x60u;
		t2 = unk_48F0;
		unk_48F0 = t2 - 1u;
	} while (t2 != 1u);
	t3 = io_read8(0x386Cu);
	io_write8(0x386Cu, 0u);
	return x;
}

/* The name entry: runs a Maggie by its state: when a player confirms a letter all the Maggies stop, jump
   with a sound (4800), pose for a while and walk on. */
uint16_t name_entry_maggie_run(uint16_t maggie)
{
	uint32_t carry = 0;
	uint16_t x = 0;
	uint8_t type = 0;

	type = OBJECT(maggie)->type;
	switch ((int8_t)(uint8_t)((uint32_t)type << 1))
	{
	case 0:
		name_entry_maggie_wait_letter(maggie, carry);
		return maggie;
	case 2:
		name_entry_maggie_jump(maggie, carry);
		return maggie;
	case 4:
		name_entry_maggie_pose(maggie, carry);
		return maggie;
	case 6:
		name_entry_maggie_walk_on(maggie, carry);
		return maggie;
	case -6:
		name_entry_set_up_2pj(&x, &carry);
		return x;
	case -4:
		sub_022199(&x, &carry);
		return x;
	case -2:
		sub_0222A5(&x, &carry);
		return x;
	}
	unreachable();
}

/* A Maggie of the name entry walking: when a letter has been chosen (386C) it stops and starts its jump
   animation (kind 11, animation 88). */
uint32_t name_entry_maggie_wait_letter(uint16_t object, uint32_t carry)
{
	uint8_t t1 = 0, type = 0;

	t1 = io_read8(0x386Cu);
	if (t1 != 0u)
	{
		OBJECT(object)->kind = 0x11u;
		OBJECT(object)->animation = 0x88u;
		carry = 0u;
		OBJECT(object)->x_speed = 0;
		type = OBJECT(object)->type;
		OBJECT(object)->type = type + 1u;
	}
	return carry;
}

/* A Maggie of the name entry: at the frame end plays sound 4800 (once for all of them, by 386D) and goes
   on to its next animation (89). */
uint32_t name_entry_maggie_jump(uint16_t object, uint32_t carry)
{
	uint32_t zero = 0, negative = 0, overflow = 0;
	uint16_t command = 0;
	uint8_t animation_flags = 0, t1 = 0, t2 = 0, type = 0;

	animation_flags = OBJECT(object)->animation_flags;
	if ((animation_flags & 1u) == 0u)
		return carry;
	t1 = io_read8(0x386Du);
	if (t1 == 0u)
	{
		t2 = io_read8(0x386Du);
		io_write8(0x386Du, t2 + 1u);
		command = 0x4800u;
		vector_queue_sound_2pj(command, &zero, &negative, &overflow, &carry);
	}
	OBJECT(object)->animation = 0x89u;
	type = OBJECT(object)->type;
	OBJECT(object)->type = type + 1u;
	return carry;
}

/* A Maggie of the name entry: at the frame end clears the sound flag and holds its pose (animation 87)
   for 64 frames. */
uint32_t name_entry_maggie_pose(uint16_t object, uint32_t carry)
{
	uint8_t animation_flags = 0, t1 = 0, type = 0;

	animation_flags = OBJECT(object)->animation_flags;
	if ((animation_flags & 1u) != 0u)
	{
		t1 = io_read8(0x386Du);
		carry = 0u;
		io_write8(0x386Du, 0u);
		OBJECT(object)->animation = 0x87u;
		OBJECT(object)->action = 0x40u;
		type = OBJECT(object)->type;
		OBJECT(object)->type = type + 1u;
	}
	return carry;
}

/* A Maggie of the name entry: after the 64 frames goes back to walking right (animation 81, x speed
   0100) and to its first state. */
uint32_t name_entry_maggie_walk_on(uint16_t object, uint32_t carry)
{
	uint8_t action = 0;

	action = OBJECT(object)->action;
	OBJECT(object)->action = action - 1u;
	if (action == 1u)
	{
		OBJECT(object)->animation = 0x81u;
		OBJECT(object)->x_speed = 0x100;
		carry = 0u;
		OBJECT(object)->type = 0;
	}
	return carry;
}

void sub_0222A5(uint16_t *p_x, uint32_t *p_done)
{
	uint32_t done = *p_done;
	uint16_t x = 0;

	x = name_entry_run_maggies();
	*p_x = x;
	name_entry_linger_2pj(p_x, &done);
	*p_done = done;
}

void sub_07B035(void)
{
	uint32_t done = 0;

	window_bank = 0x11u;
	set_lines(window_bank);
	done = name_entry_2pj();
	if (done)
		game_step++;
}
