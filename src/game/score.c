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
	uint32_t high_halfword = bcd_add16((score_additions[addition].high << 8) | score_additions[addition].low, (score->high << 8) | score->low);

	score->high = high_halfword >> 8;
	score->low = high_halfword;
}

/* Finds the place of a score in the high score table (high_score_place_found, 0 to 9). True when it gets
   in. */
bool high_score_rank(uint16_t score)
{
	ram.ranked_score = score;
	struct word_variable *high_score_address = WORD_VARIABLE(ADDRESS(&ram.high_scores) + 3);
	ram.high_score_place_found = 0;
	for (;;)
	{
		if (high_score_address->value <= ram.ranked_score)
			return true;
		high_score_address = AFTER(high_score_address, 4);
		if (++ram.high_score_place_found == 10)
			return false;
	}
}

/* Puts the new high score, initials and points, into the high score table at place, moving the lower
   ones down. */
void insert_high_score(int8_t place)
{
	ram.new_high_score_place = place;
	ram.high_score_moved_place = 9;
	struct word_variable *record_place = WORD_VARIABLE(ADDRESS(&ram.high_scores) + 0x48);
	while (ram.new_high_score_place != ram.high_score_moved_place)
	{
		if (--ram.high_score_moved_place < 0)
			return;
		for (ram.high_score_words_left = 4; ram.high_score_words_left != 0; ram.high_score_words_left--)
		{
			record_place->value = AFTER(record_place, -4)->value;
			record_place = AFTER(record_place, 1);
		}
		record_place = AFTER(record_place, -8);
	}
	struct word_variable *new_entry = WORD_VARIABLE(ADDRESS(&ram.new_high_score));
	for (ram.high_score_words_left = 3; ram.high_score_words_left != 0; ram.high_score_words_left--)
	{
		record_place->value = new_entry->value;
		new_entry = AFTER(new_entry, 1);
		record_place = AFTER(record_place, 1);
	}
}
