/**
 *    Name:        game/name_entry.c
 *    Description: the name entry for a high score
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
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
	switch ((int8_t)(uint8_t)((uint32_t)entry_phase << 1))
	{
	case 0:
		return name_entry_set_up();
	case 2:
		return name_entry_type_initials();
	case 4:
		return name_entry_linger();
	}
	unreachable();
}

/* The name entry: ranks the players by score, draws each one who made the table a column with its face,
   place and score, starts its initials at the letter A, and sets Maggies walking along the bottom. */
uint32_t name_entry_set_up(void)
{
	uint32_t carry = 0, half_carry = 0;
	uint8_t digit = 0, place = 0, place_number = 0, player_offset = 0, tens = 0;
	uint16_t column_and_picture = 0, high_score_place = 0, initials = 0, letter_and_colour = 0, name_entry_player = 0, object_count = 0, place_suffix = 0, ranked = 0;
	struct name_entry_slot *entry = NULL, *entry_2 = NULL;
	struct object *object = NULL;
	struct sprite_entry *sprite = NULL;
	uint8_t place_tens = 0, score_digit = 0, leading_check = 0, score_digit_2 = 0, leading_check_2 = 0, score_digit_3 = 0, leading_check_3 = 0, players_left = 0, maggies_left = 0, old_entry_phase = 0;
	uint16_t ranking_at = 0, player_score = 0, no_place_at = 0, sprites = 0, place_at = 0, sprites_2 = 0, entry_player_score = 0, place_x = 0, place_y = 0, tens_x = 0, x_after_tens = 0, units_x = 0, x_after_units = 0, suffix = 0, suffix_x = 0, x_after_suffix = 0, score_x = 0, score_y = 0, digit_1_x = 0, x_after_digit = 0, digit_2_x = 0, x_after_digit_2 = 0, digit_3_x = 0, x_after_digit_3 = 0, initial_at = 0, other_initials_at = 0, maggie_x = 0, maggie_offset = 0, next_maggie_offset = 0;
	struct name_entry_slot *no_place_entry = NULL, *place_entry = NULL;
	struct word_variable *score = NULL, *score_2 = NULL;

	object = OBJECT_NUMBER(0);
	object_count = 0x800u;
	reserve_objects_for_sprites(object, object_count);
	name_entry_rank_players();
	ram.players_ranked = 0u;
	ranked = name_entry_ranking;
	do
	{
		ranking_at = ranked;
		ranked = ranking_at + 1u;
		player_offset = (uint32_t)mem_read8(ranking_at) << 1;
		name_entry_player = TABLE16(name_entry_player_records, (int8_t)player_offset);
		entry_2 = NAME_ENTRY_SLOT(name_entry_records + (int8_t)((uint32_t)player_offset << 1));
		score = WORD_VARIABLE(NAME_ENTRY_PLAYER(name_entry_player)->score);
		player_score = score->value;
		high_score_place = player_score;
		high_score_place = vector_high_score_rank(high_score_place);
		place = (uint8_t)(high_score_place >> 8);
		place += ram.players_ranked;
		if (place > 9u)
		{
			no_place_at = ranked;
			ranked = no_place_at + 1u;
			mem_write8(no_place_at, 0xFFu);
			no_place_entry = entry_2;
			no_place_entry->place = 0xFFu;
			sprites = NAME_ENTRY_PLAYER(name_entry_player)->sprites;
			no_place_entry->sprites = sprites;
		}
		else
		{
			place_at = ranked;
			ranked = place_at + 1u;
			mem_write8(place_at, place);
			place_entry = entry_2;
			place_entry->place = place;
			sprites_2 = NAME_ENTRY_PLAYER(name_entry_player)->sprites;
			place_entry->sprites = sprites_2;
		}
		ram.players_ranked++;
	} while (ram.players_ranked != 4u);
	entry = NAME_ENTRY_SLOT(name_entry_records);
	ram.entry_player = 0u;
	do
	{
		name_entry_player = name_entry_player_records[(int8_t)((uint8_t)((uint32_t)ram.entry_player << 1)) / 2];
		ram.entry_player_record = name_entry_player;
		sprite = SPRITE_ENTRY(NAME_ENTRY_PLAYER(name_entry_player)->sprites);
		score_2 = WORD_VARIABLE(NAME_ENTRY_PLAYER(name_entry_player)->score);
		entry_player_score = score_2->value;
		ram.entry_score = entry_player_score;
		if ((int8_t)entry->place >= 0)
		{
			column_and_picture = ram.entry_player;
			name_entry_draw_picture(column_and_picture);
			column_and_picture = ((uint32_t)ram.entry_player << 8) | (uint8_t)(4u + ram.entry_player);
			name_entry_draw_picture(column_and_picture);
			place_x = NAME_ENTRY_PLAYER(name_entry_player)->place_x;
			ram.sprite_text_x = place_x;
			place_y = NAME_ENTRY_PLAYER(name_entry_player)->place_y;
			ram.sprite_text_y = place_y;
			place_number = entry->place;
			half_carry = ((uint8_t)(place_number ^ 1u ^ (place_number + 1u)) >> 4) & 1u;
			carry = (uint8_t)(place_number + 1u) < place_number;
			place_number = konami_daa((uint8_t)(place_number + 1u), half_carry, carry);
			ram.entry_digit_state = place_number;
			place_tens = (((place_number >> 1) >> 1) >> 1) >> 1;
			tens = place_tens;
			if (place_tens != 0u)
			{
				letter_and_colour = ((uint32_t)(uint8_t)(tens + 0x30u) << 8) | (uint8_t)(0xAu + ram.entry_player);
				sprite = print_sprite_letter(sprite, letter_and_colour);
			}
			tens_x = ram.sprite_text_x;
			x_after_tens = tens_x + 0x10u;
			ram.sprite_text_x = x_after_tens;
			letter_and_colour = ((uint32_t)(uint8_t)((ram.entry_digit_state & 0xFu) + 0x30u) << 8) | (uint8_t)(0xAu + ram.entry_player);
			sprite = print_sprite_letter(sprite, letter_and_colour);
			units_x = ram.sprite_text_x;
			x_after_units = units_x + 0x10u;
			ram.sprite_text_x = x_after_units;
			suffix = place_suffixes_ADDRESS + (int8_t)((uint32_t)entry->place << 1);
			place_suffix = suffix + 1u;
			letter_and_colour = ((uint32_t)PLACE_SUFFIX(suffix)->first << 8) | (uint8_t)(0xAu + ram.entry_player);
			sprite = print_sprite_letter(sprite, letter_and_colour);
			suffix_x = ram.sprite_text_x;
			x_after_suffix = suffix_x + 0x10u;
			ram.sprite_text_x = x_after_suffix;
			letter_and_colour = ((uint32_t)PLACE_SUFFIX(place_suffix - 0x1u)->second << 8) | (uint8_t)(0xAu + ram.entry_player);
			sprite = print_sprite_letter(sprite, letter_and_colour);
			ram.entry_digit_state = 0u;
			name_entry_player = ram.entry_player_record;
			score_x = NAME_ENTRY_PLAYER(name_entry_player)->score_x;
			ram.sprite_text_x = score_x;
			score_y = NAME_ENTRY_PLAYER(name_entry_player)->score_y;
			ram.sprite_text_y = score_y;
			ram.entry_digit_state++;
			score_digit = ((((uint8_t)(ram.entry_score >> 8u) >> 1) >> 1) >> 1) >> 1;
			digit = score_digit;
			if (score_digit == 0u)
			{
				leading_check = ram.entry_digit_state;
				ram.entry_digit_state = leading_check - 1u;
				if (leading_check == 1u)
					digit = 0x10u;
			}
			letter_and_colour = ((uint32_t)(uint8_t)(digit + 0x30u) << 8) | (uint8_t)(0xAu + ram.entry_player);
			sprite = name_entry_print_tall_letter(sprite, letter_and_colour);
			digit_1_x = ram.sprite_text_x;
			x_after_digit = digit_1_x + 0x10u;
			ram.sprite_text_x = x_after_digit;
			ram.entry_digit_state++;
			score_digit_2 = (uint8_t)(ram.entry_score >> 8u) & 0xFu;
			digit = score_digit_2;
			if (score_digit_2 == 0u)
			{
				leading_check_2 = ram.entry_digit_state;
				ram.entry_digit_state = leading_check_2 - 1u;
				if (leading_check_2 == 1u)
					digit = 0x10u;
			}
			letter_and_colour = ((uint32_t)(uint8_t)(digit + 0x30u) << 8) | (uint8_t)(0xAu + ram.entry_player);
			sprite = name_entry_print_tall_letter(sprite, letter_and_colour);
			digit_2_x = ram.sprite_text_x;
			x_after_digit_2 = digit_2_x + 0x10u;
			ram.sprite_text_x = x_after_digit_2;
			ram.entry_digit_state++;
			score_digit_3 = ((((uint8_t)ram.entry_score >> 1) >> 1) >> 1) >> 1;
			digit = score_digit_3;
			if (score_digit_3 == 0u)
			{
				leading_check_3 = ram.entry_digit_state;
				ram.entry_digit_state = leading_check_3 - 1u;
				if (leading_check_3 == 1u)
					digit = 0x10u;
			}
			letter_and_colour = ((uint32_t)(uint8_t)(digit + 0x30u) << 8) | (uint8_t)(ram.entry_player + 0xAu);
			sprite = name_entry_print_tall_letter(sprite, letter_and_colour);
			digit_3_x = ram.sprite_text_x;
			x_after_digit_3 = digit_3_x + 0x10u;
			ram.sprite_text_x = x_after_digit_3;
			letter_and_colour = ((uint32_t)(uint8_t)(((uint8_t)ram.entry_score & 0xFu) + 0x30u) << 8) | (uint8_t)(ram.entry_player + 0xAu);
			name_entry_print_tall_letter(sprite, letter_and_colour);
		}
		entry = AFTER(entry, 1);
		ram.entry_player++;
	} while (ram.entry_player != 4u);
	initials = 0x3852u;
	ram.entry_player = 4u;
	do
	{
		initial_at = initials;
		mem_write8(initial_at, 0x41u);
		other_initials_at = initial_at + 1u;
		initials = other_initials_at + 2u;
		mem_write16(other_initials_at, 0x4040u);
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
	carry = 0u;
	io_write16(name_entry_time, 0u);
	old_entry_phase = io_read8(name_entry_state);
	io_write8(name_entry_state, old_entry_phase + 1u);
	return carry;
}

/* The name entry: the players type their initials until all are done or the time (1792 frames) runs out,
   the sound stopped near the end. */
uint32_t name_entry_type_initials(void)
{
	uint32_t done = 0;
	uint8_t all_done = 0, count = 0, timer_high = 0, timer_low = 0;
	uint16_t command = 0, name_entry_player = 0;
	struct name_entry_slot *entry = NULL;
	struct object *object = NULL;
	uint8_t kept_word_high = 0, kept_word_low = 0;
	uint8_t maggies_left = 0, entries_left = 0, old_entry_phase = 0;
	uint16_t entry_time = 0, new_entry_time = 0, maggie_x = 0, player_text_x = 0, next_player_text_x = 0;

	entry_time = io_read16(name_entry_time);
	new_entry_time = entry_time + 1u;
	timer_high = (uint8_t)(new_entry_time >> 8);
	timer_low = (uint8_t)new_entry_time;
	io_write16(name_entry_time, ((uint32_t)timer_high << 8) | timer_low);
	if ((uint16_t)(((uint32_t)timer_high << 8) | timer_low) == 0x700u)
		return name_entry_save();
	if ((uint16_t)(((uint32_t)timer_high << 8) | timer_low) == 0x6C0u)
	{
		kept_word_high = timer_high;
		kept_word_low = timer_low;
		command = 0xFD00u;
		vector_queue_sound_always(command);
		timer_high = kept_word_high;
		timer_low = kept_word_low;
	}
	if ((int16_t)(((uint32_t)timer_high << 8) | timer_low) <= 0x580)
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
	entry = NAME_ENTRY_SLOT(name_entry_records);
	ram.entry_player = 0u;
	ram.sprite_text_x = 0x60u;
	ram.sprite_text_y = 0xD8u;
	do
	{
		name_entry_player = name_entry_player_records[(int8_t)((uint8_t)((uint32_t)ram.entry_player << 1)) / 2];
		player_text_x = ram.sprite_text_x;
		kept_word_high = player_text_x >> 8;
		kept_word_low = player_text_x;
		if ((int8_t)entry->place >= 0)
			entry = name_entry_edit_initials(entry, name_entry_player);
		next_player_text_x = (((uint32_t)kept_word_high << 8) | kept_word_low) + 0x48u;
		ram.sprite_text_x = next_player_text_x;
		entry = AFTER(entry, 1);
		ram.entry_player++;
	} while (ram.entry_player != 4u);
	done = 0u;
	return done;
}

/* The name entry: everyone done, waits 256 frames before saving. */
uint32_t name_entry_linger(void)
{
	uint32_t done = 0;
	uint16_t command = 0, timer = 0;
	uint16_t entry_time = 0;

	entry_time = io_read16(name_entry_time);
	timer = entry_time + 1u;
	io_write16(name_entry_time, timer);
	if (timer == 0x100u)
		return name_entry_save();
	if (timer == 0xC0u)
	{
		command = 0xFD00u;
		vector_queue_sound_always(command);
	}
	done = 0u;
	return done;
}

/* The name entry: puts each player who made the table into it with its initials and score (carry: done). */
uint32_t name_entry_save(void)
{
	uint32_t done = 0;
	uint8_t player = 0, score_low = 0, third_initial = 0;
	uint16_t name_entry_player = 0, place = 0;
	struct name_entry_rank *ranked = NULL;
	uint8_t entries_to_save = 0;
	uint8_t ranked_place = 0, insert_place = 0, players_left = 0;
	uint16_t first_initials = 0, player_score = 0;
	struct name_initials *initials = NULL, *initials_at = NULL;
	struct word_variable *score = NULL;

	ranked = NAME_ENTRY_RANK(name_entry_ranking);
	entries_to_save = 4u;
	do
	{
		ranked_place = ranked->place;
		if ((int8_t)ranked_place >= 0)
		{
			player = ranked->player;
			ram.new_high_score_player = player;
			name_entry_player = name_entry_player_records[(int8_t)((uint8_t)((uint32_t)player << 1)) / 2];
			initials = NAME_INITIALS(NAME_ENTRY_PLAYER(name_entry_player)->initials);
			initials_at = initials;
			first_initials = (((uint32_t)initials_at->initial_1 << 8u) | initials_at->initial_2);
			ram.new_high_score = first_initials;
			third_initial = initials_at->initial_3;
			ram.new_high_score_initial_3 = third_initial;
			score = WORD_VARIABLE(NAME_ENTRY_PLAYER(name_entry_player)->score);
			player_score = score->value;
			score_low = (uint8_t)player_score;
			ram.new_high_score_points = ((uint32_t)(player_score >> 8) << 8) | (score_low & 0xFFu);
			insert_place = ranked->place;
			place = (score_low & 0xFFu) | ((uint32_t)insert_place << 8);
			vector_insert_high_score(place);
		}
		ranked = AFTER(ranked, 1);
		players_left = entries_to_save;
		entries_to_save = players_left - 1u;
	} while (players_left != 1u);
	done = 1u;
	return done;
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
				other_score = WORD_VARIABLE(SCORE_ADDRESS(score_addresses + (int8_t)((uint32_t)other->player << 1)))->value;
				ram.rank_other_score = other_score;
				ranked_player_score = WORD_VARIABLE(SCORE_ADDRESS(score_addresses + (int8_t)((uint32_t)ranked->player << 1)))->value;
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
	bool L_022382 = false, L_0223B2 = false;
	uint8_t control = 0, initial = 0, letter = 0;
	uint16_t command = 0, initials = 0, letter_and_colour = 0;
	struct sprite_entry *sprite = NULL;
	uint8_t kept_pointer_low = 0, kept_pointer_high = 0;
	uint8_t up_initial = 0, down_initial = 0, next_initial = 0, last_initial = 0, player_colour = 0, letters_left = 0;
	uint16_t initials_2 = 0, letter_up_at = 0, initials_3 = 0, letter_down_at = 0, initials_4 = 0, initials_5 = 0, letter_at = 0, letter_x = 0, next_letter_x = 0;
	struct byte_variable *repeat_wait = NULL, *repeat_wait_2 = NULL, *controls_pressed = NULL, *repeat_wait_3 = NULL, *controls_held = NULL, *repeat_wait_4 = NULL, *controls_pressed_2 = NULL, *repeat_wait_5 = NULL, *controls_held_2 = NULL, *repeat_wait_6 = NULL, *controls_pressed_3 = NULL;

	repeat_wait = BYTE_VARIABLE(NAME_ENTRY_PLAYER(name_entry_player)->repeat_wait);
	if (repeat_wait->value != 0u)
	{
		repeat_wait_2 = BYTE_VARIABLE(NAME_ENTRY_PLAYER(name_entry_player)->repeat_wait);
		repeat_wait_2->value--;
	}
	controls_pressed = BYTE_VARIABLE(NAME_ENTRY_PLAYER(name_entry_player)->controls_pressed);
	if ((controls_pressed->value & 2u) != 0u)
		L_022382 = true;
	else
	{
		repeat_wait_3 = BYTE_VARIABLE(NAME_ENTRY_PLAYER(name_entry_player)->repeat_wait);
		if (repeat_wait_3->value == 0u)
		{
			controls_held = BYTE_VARIABLE(NAME_ENTRY_PLAYER(name_entry_player)->controls_held);
			L_022382 = (controls_held->value & 2u) != 0u;
		}
	}
	if (L_022382)
	{
		repeat_wait_4 = BYTE_VARIABLE(NAME_ENTRY_PLAYER(name_entry_player)->repeat_wait);
		repeat_wait_4->value = 0xFu;
		command = 0x4500u;
		vector_queue_sound_always(command);
		up_initial = entry->initial;
		initial = up_initial;
		initials_2 = NAME_ENTRY_PLAYER(name_entry_player)->initials;
		initials = initials_2;
		letter_up_at = initials + (int8_t)initial;
		mem_write8(letter_up_at, mem_read8(letter_up_at) + 1u);
		letter = mem_read8(initials + (int8_t)initial);
		if (letter > 0x62u)
			letter = 0x40u;
		mem_write8(initials + (int8_t)initial, letter);
	}
	controls_pressed_2 = BYTE_VARIABLE(NAME_ENTRY_PLAYER(name_entry_player)->controls_pressed);
	if ((controls_pressed_2->value & 1u) != 0u)
		L_0223B2 = true;
	else
	{
		repeat_wait_5 = BYTE_VARIABLE(NAME_ENTRY_PLAYER(name_entry_player)->repeat_wait);
		if (repeat_wait_5->value == 0u)
		{
			controls_held_2 = BYTE_VARIABLE(NAME_ENTRY_PLAYER(name_entry_player)->controls_held);
			L_0223B2 = (controls_held_2->value & 1u) != 0u;
		}
	}
	if (L_0223B2)
	{
		repeat_wait_6 = BYTE_VARIABLE(NAME_ENTRY_PLAYER(name_entry_player)->repeat_wait);
		repeat_wait_6->value = 0xFu;
		command = 0x4500u;
		vector_queue_sound_always(command);
		down_initial = entry->initial;
		initial = down_initial;
		initials_3 = NAME_ENTRY_PLAYER(name_entry_player)->initials;
		initials = initials_3;
		letter_down_at = initials + (int8_t)initial;
		mem_write8(letter_down_at, mem_read8(letter_down_at) - 1u);
		letter = mem_read8(initials + (int8_t)initial);
		if (letter < 0x40u)
			letter = 0x62u;
		mem_write8(initials + (int8_t)initial, letter);
	}
	controls_pressed_3 = BYTE_VARIABLE(NAME_ENTRY_PLAYER(name_entry_player)->controls_pressed);
	if ((controls_pressed_3->value & 0x30u) != 0u)
	{
		command = 0x4400u;
		vector_queue_sound_always(command);
		next_initial = entry->initial;
		initial = next_initial;
		if (initial == 2u)
			entry->place = 0xFFu;
		else
		{
			initial++;
			initials_4 = NAME_ENTRY_PLAYER(name_entry_player)->initials;
			mem_write8(initials_4 + (int8_t)initial, 0x41u);
			entry->initial = initial;
		}
	}
	ram.entry_player_record = name_entry_player;
	initials_5 = NAME_ENTRY_PLAYER(name_entry_player)->initials;
	initials = initials_5;
	sprite = SPRITE_ENTRY(NAME_ENTRY_PLAYER(name_entry_player)->sprites + 0x80u);
	last_initial = entry->initial;
	ram.initials_left = last_initial + 1u;
	do
	{
		kept_pointer_high = ADDRESS(sprite) >> 8;
		kept_pointer_low = (uint8_t)ADDRESS(sprite);
		letter_at = initials;
		initials = letter_at + 1u;
		player_colour = io_read8(ram.entry_player_record + 0x18u);
		sprite = SPRITE_ENTRY(((uint32_t)kept_pointer_high << 8) | kept_pointer_low);
		letter_and_colour = ((uint32_t)mem_read8(letter_at) << 8) | (uint8_t)(player_colour + 0xAu);
		sprite = print_sprite_letter(sprite, letter_and_colour);
		if (mem_read8(ADDRESS(entry)) != 0xFFu && ram.initials_left == 1u)
		{
			control = ram.board_control | 2u;
			ram.board_control = control;
			io_write8(board_control_register, control);
			kept_pointer_high = ADDRESS(entry) >> 8;
			kept_pointer_low = (uint8_t)ADDRESS(entry);
			AFTER(sprite, -1)->zoom_y = name_entry_cursor_zooms[((uint8_t)ram.frame_count & 0x1Fu) >> 1];
			entry = NAME_ENTRY_SLOT(((uint32_t)kept_pointer_high << 8) | kept_pointer_low);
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

/* The name entry phase, by game_step, the gauges hidden */
void name_entry_phase(uint16_t controls_port)
{
	ram.gauges_shown = 0u;
	switch ((int8_t)(uint8_t)((uint32_t)ram.game_step << 1))
	{
	case 0:
		name_entry_start(controls_port);
		return;
	case 2:
		name_entry_run();
		return;
	case 4:
		name_entry_end();
		return;
	}
}

/* Starts the name entry: its music, the objects running again, its palettes and background, map scene 03
   drawn */
void name_entry_start(uint16_t palette_job)
{
	uint16_t command = 0, ignored16 = 0, ignored16_2 = 0, layer_and_columns = 0, request = 0, scroll_x = 0, scroll_y = 0;

	command = 0x9000u;
	queue_sound_always(command);
	ram.objects_frozen = 0u;
	scroll_x = 0xFFF0u;
	set_scroll_x(scroll_x);
	scroll_y = 0u;
	set_scroll_y(scroll_y);
	ram.palette_request_kind = 1u;
	request = 0x70Du;
	palette_job = palette_request(palette_job, request);
	ram.palette_request_kind = 1u;
	request = 0x880u;
	palette_job = palette_request(palette_job, request);
	ram.palette_request_kind = 1u;
	request = 0x886u;
	palette_job = palette_request(palette_job, request);
	ram.palette_request_kind = 3u;
	request = 0x3E36u;
	palette_request(palette_job, request);
	ram.map_scene = 3u;
	ram.map_area = 0u;
	set_area_tile_banks();
	io_write8(colour_bases_back_sprites_fixed, 0x3Fu);
	io_write8(colour_bases_layers_a_b, 0x36u);
	layer_and_columns = 0x2Cu;
	draw_layer_columns(layer_and_columns, &ignored16, &ignored16_2);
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
	uint16_t command = 0, request = 0, u = 0;

	clear_sprites();
	command = 0u;
	queue_sound_always(command);
	u = end_game();
	ram.palette_request_kind = 3u;
	request = 0u;
	palette_request(u, request);
	ram.mode_step = 3u;
}
