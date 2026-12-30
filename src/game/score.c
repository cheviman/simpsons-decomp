/**
 *    Name:        game/score.c
 *    Description: the players' scores and the high score table
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Adds an entry of score_additions, picked by addition, to a player's score in decimal digits. */
void add_score(struct bcd_word *score, uint8_t addition)
{
	uint32_t high_halfword = 0;

	high_halfword = bcd_add16(((score_additions[addition].high << 8) | score_additions[addition].low), ((score->high << 8) | score->low));
	score->high = high_halfword >> 8;
	score->low = high_halfword;
}

/* Finds the place of the score D in the high score table (A, 0-9; carry when it gets in). */
void high_score_rank(uint16_t *p_score, uint32_t *p_in_high_scores)
{
	uint16_t score = *p_score;
	uint32_t in_high_scores = 0;
	uint8_t score_low_byte = 0, high_score_place_found = 0, score_low_byte_2 = 0;
	struct word_variable *high_score_address = NULL;
	uint16_t score_compared = 0;

	ram.ranked_score = score;
	high_score_address = WORD_VARIABLE(ADDRESS(&ram.high_scores) + 0x3u);
	ram.high_score_place_found = 0u;
	for (;;)
	{
		score_compared = ram.ranked_score;
		score_low_byte = score_compared;
		if (high_score_address->value <= score_compared)
		{
			in_high_scores = 1u;
			high_score_place_found = ram.high_score_place_found;
			score_low_byte_2 = score_low_byte;
			break;
		}
		high_score_address = AFTER(high_score_address, 4);
		if (++ram.high_score_place_found == 0xAu)
		{
			in_high_scores = 0u;
			high_score_place_found = ram.high_score_place_found;
			score_low_byte_2 = score_low_byte;
			break;
		}
	}
	*p_score = (high_score_place_found << 8) | score_low_byte_2;
	*p_in_high_scores = in_high_scores;
}

/* Puts the new high score, initials and points, into the high score table at place, moving the lower
   ones down. */
void insert_high_score(int8_t place)
{
	struct word_variable *new_entry = NULL, *record_place = NULL;

	ram.new_high_score_place = place;
	ram.high_score_moved_place = 9;
	record_place = WORD_VARIABLE(ADDRESS(&ram.high_scores) + 0x48u);
	while (ram.new_high_score_place != ram.high_score_moved_place)
	{
		if (--ram.high_score_moved_place < 0)
			return;
		for (ram.high_score_words_left = 4u; ram.high_score_words_left != 0u; ram.high_score_words_left--)
		{
			record_place->value = AFTER(record_place, -4)->value;
			record_place = AFTER(record_place, 1);
		}
		record_place = AFTER(record_place, -8);
	}
	new_entry = WORD_VARIABLE(ADDRESS(&ram.new_high_score));
	for (ram.high_score_words_left = 3u; ram.high_score_words_left != 0u; ram.high_score_words_left--)
	{
		record_place->value = new_entry->value;
		new_entry = AFTER(new_entry, 1);
		record_place = AFTER(record_place, 1);
	}
}
