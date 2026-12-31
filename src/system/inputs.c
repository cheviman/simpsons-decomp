/**
 *    Name:        system/inputs.c
 *    Description: the coin slots, the credits and the players' controls, read at each frame
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    31-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Returns whether a coin went through the slot of coin_bit (released after being held); if so queues the
   coin's sound and counts it in coins_inserted. */
bool coin_inserted(uint8_t coin_bit)
{
	if (!(~(game.coin_inputs | game.coin_inputs_last) & game.coin_inputs_before & coin_bit))
		return false;
	queue_sound_always(SOUND_COIN);
	game.coins_inserted++;
	return true;
}

/* Counts a coin in the slot and, once enough are in, gives its credits, shared or the slot's own when
   slots are separate (where a slot's first credit may take more coins). */
void add_coin(struct coin_slot *slot)
{
	slot->coins++;
	if (!game.separate_coin_slots)
	{
		slot->counter_pulses++;
		uint8_t coins = slot->coins;
		if (slot->coins_per_credit <= coins)
		{
			slot->coins = coins - slot->coins_per_credit;
			game.credits += slot->credits_per_coins;
		}
		return;
	}
	game.coin_slots[0].counter_pulses++;
	uint8_t coins_needed = game.coin_slots[0].coins_per_credit;
	if (!slot->credit_given)
		coins_needed += game.first_credit_extra_coins;
	if (coins_needed <= slot->coins)
	{
		slot->coins -= coins_needed;
		slot->own_credits += game.coin_slots[0].credits_per_coins;
		slot->credit_given = true;
	}
}

/* Reads a player's controls (player 0 to 3) into their controls block, unless the attract runs. */
void read_controls(uint8_t player)
{
	if (game.in_attract)
		return;
	update_controls(&game.player_controls[player], player_switches(player));
}

/* Updates a player's controls from their switches: this frame's, last frame's, the ones newly pressed
   and the ones held. */
void update_controls(struct player_input *controls, uint8_t switches)
{
	controls->last = controls->now;
	controls->now = ~switches;
	controls->held = controls->last & controls->now;
	controls->pressed = ~controls->last & controls->now;
}
