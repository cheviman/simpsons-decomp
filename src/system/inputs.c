/**
 *    Name:        system/inputs.c
 *    Description: the coin slots, the credits and the players' controls, read at each IRQ
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Whether a coin went through the coin slot whose bit is in A (released after being held): queues the
   coin's sound and counts it in coins_inserted; carry when it did. */
uint32_t coin_inserted(uint8_t coin_bit)
{
	uint32_t coin_dropped = 0;
	uint16_t command = 0;
	uint8_t saved_coin_bit = 0;

	saved_coin_bit = coin_bit;
	if ((~(ram.coin_inputs | ram.coin_inputs_last) & ram.coin_inputs_before & saved_coin_bit) == 0u)
	{
		coin_dropped = 0u;
		return coin_dropped;
	}
	command = 0x4002u;
	queue_sound_always(command);
	ram.coins_inserted++;
	coin_dropped = 1u;
	return coin_dropped;
}

/* Counts a coin in the coin slot's record at U and gives the credits it is worth when enough coins are
   in: into the shared credits, or into the slot's own when each slot has its credits (the first credit
   of a slot may take more coins). */
void add_coin(struct coin_slot *slot)
{
	uint8_t coins = 0, coins_needed = 0;
	uint8_t credit_cost = 0;
	uint16_t new_credits = 0, new_slot_credits = 0;

	slot->coins++;
	if (ram.separate_coin_slots == 0u)
	{
		slot->counter_pulses++;
		coins = slot->coins;
		if (slot->coins_per_credit <= coins)
		{
			slot->coins = coins - slot->coins_per_credit;
			new_credits = slot->credits_per_coins + ram.credits;
			ram.credits = new_credits;
		}
		return;
	}
	ram.slot_1_counter_pulses++;
	coins_needed = ram.slot_1_coins_per_credit;
	if (slot->credit_given == 0u)
		coins_needed += ram.first_credit_extra_coins;
	if (coins_needed <= slot->coins)
	{
		credit_cost = coins_needed;
		slot->coins -= credit_cost;
		new_slot_credits = ram.slot_1_credits_per_coins + slot->own_credits;
		slot->own_credits = new_slot_credits;
		slot->credit_given = 1u;
	}
}

/* Reads a player's controls from the port at U into its block at X, unless the attract runs. */
void read_controls(uint16_t controls, uint16_t port)
{
	if (ram.in_attract != 0u)
		return;
	update_controls(PLAYER_INPUT(controls), port);
}

/* Updates a player's controls block at X from the port at U: this frame's, last frame's, the ones newly
   pressed and the ones held. */
void update_controls(struct player_input *controls, uint16_t port)
{
	controls->last = controls->now;
	controls->now = ~read_inputs(port);
	controls->held = controls->last & controls->now;
	controls->pressed = ~controls->last & controls->now;
}
