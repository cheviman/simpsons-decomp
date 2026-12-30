/**
 *    Name:        game/score.c
 *    Description: the players' scores and the high score table
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Adds score_additions' entry B (BCD) to the score at X. */
void add_score(struct bcd_word *score, uint8_t addition)
{
	uint32_t high_halfword = 0;

	high_halfword = bcd_add16(((score_additions[(int8_t)((uint32_t)addition << 1) / 2].high << 8) | score_additions[(int8_t)((uint32_t)addition << 1) / 2].low), ((score->high << 8) | score->low));
	score->high = (uint8_t)(high_halfword >> 8);
	score->low = (uint8_t)high_halfword;
}

/* Finds the place of the score D in the high score table (A, 0-9; carry when it gets in). */
void high_score_rank(uint16_t *p_score, uint32_t *p_in_high_scores)
{
	uint16_t score = (uint16_t)*p_score;
	uint32_t in_high_scores = *p_in_high_scores;
	uint8_t score_low_byte = 0;
	struct word_variable *high_score_address = NULL;
	uint16_t score_compared = 0;

	ram.ranked_score = score;
	high_score_address = WORD_VARIABLE(ADDRESS(&ram.high_scores) + 0x3u);
	ram.high_score_place_found = 0u;
	for (;;)
	{
		score_compared = ram.ranked_score;
		score_low_byte = (uint8_t)score_compared;
		if (high_score_address->value <= ((score_compared & ~0xFFu) | (score_low_byte & 0xFFu)))
		{
			in_high_scores = 1u;
			score = (score_low_byte & 0xFFu) | (ram.high_score_place_found << 8);
			break;
		}
		high_score_address = AFTER(high_score_address, 4);
		ram.high_score_place_found++;
		if (ram.high_score_place_found == 0xAu)
		{
			in_high_scores = 0u;
			score = (score_low_byte & 0xFFu) | (ram.high_score_place_found << 8);
			break;
		}
	}
	*p_score = score;
	*p_in_high_scores = in_high_scores;
}

/* Puts the initials and score at 48F0 into the high score table at place A, moving the lower ones down. */
void insert_high_score(uint8_t place)
{
	uint16_t new_entry = 0;
	struct word_variable *record_place = NULL;
	uint8_t moved_place = 0, words_left = 0, words_left_2 = 0;
	uint16_t moved_word = 0, entry_word = 0;
	struct word_variable *word_place = NULL, *entry_word_place = NULL, *word_place_2 = NULL;

	ram.new_high_score_place = place;
	ram.high_score_moved_place = 9u;
	record_place = WORD_VARIABLE(ADDRESS(&ram.high_scores) + 0x48u);
	while (ram.new_high_score_place != ram.high_score_moved_place)
	{
		moved_place = ram.high_score_moved_place - 1u;
		ram.high_score_moved_place = moved_place;
		if ((int8_t)moved_place < 0)
			return;
		ram.high_score_words_left = 4u;
		do
		{
			moved_word = AFTER(record_place, -4)->value;
			word_place = record_place;
			record_place = AFTER(word_place, 1);
			word_place->value = moved_word;
			words_left = ram.high_score_words_left;
			ram.high_score_words_left = words_left - 1u;
		} while (words_left != 1u);
		record_place = AFTER(record_place, -8);
	}
	ram.high_score_words_left = 3u;
	new_entry = ADDRESS(&ram.new_high_score);
	do
	{
		entry_word_place = WORD_VARIABLE(new_entry);
		new_entry = ADDRESS(entry_word_place) + 2u;
		entry_word = entry_word_place->value;
		word_place_2 = record_place;
		record_place = AFTER(word_place_2, 1);
		word_place_2->value = entry_word;
		words_left_2 = ram.high_score_words_left;
		ram.high_score_words_left = words_left_2 - 1u;
	} while (words_left_2 != 1u);
}
