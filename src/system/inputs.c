/**
 *    Name:        system/inputs.c
 *    Description: the coin slots, the credits and the players' controls, read at each frame
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Returns whether a coin went through the slot of coin_bit (released after being held); if so queues the
   coin's sound and counts it in coins_inserted. */
uint32_t coin_inserted(uint8_t coin_bit)
{
	if ((~(ram.coin_inputs | ram.coin_inputs_last) & ram.coin_inputs_before & coin_bit) == 0u)
		return 0u;
	queue_sound_always(SOUND_COIN);
	ram.coins_inserted++;
	return 1u;
}

/* Counts a coin in the slot and, once enough are in, gives its credits, shared or the slot's own when
   slots are separate (where a slot's first credit may take more coins). */
void add_coin(struct coin_slot *slot)
{
	uint8_t coins = 0, coins_needed = 0;

	slot->coins++;
	if (ram.separate_coin_slots == 0u)
	{
		slot->counter_pulses++;
		coins = slot->coins;
		if (slot->coins_per_credit <= coins)
		{
			slot->coins = coins - slot->coins_per_credit;
			ram.credits += slot->credits_per_coins;
		}
		return;
	}
	ram.slot_1_counter_pulses++;
	coins_needed = ram.slot_1_coins_per_credit;
	if (slot->credit_given == 0u)
		coins_needed += ram.first_credit_extra_coins;
	if (coins_needed <= slot->coins)
	{
		slot->coins -= coins_needed;
		slot->own_credits += ram.slot_1_credits_per_coins;
		slot->credit_given = 1u;
	}
}

/* Reads a player's controls (player 0 to 3) into their controls block, unless the attract runs. */
void read_controls(uint8_t player)
{
	if (ram.in_attract != 0u)
		return;
	update_controls(PLAYER_INPUT(ADDRESS(&ram.player_controls) + player * 4u), player_switches(player));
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
