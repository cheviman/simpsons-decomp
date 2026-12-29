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
void coin_inserted(uint16_t *p_coin_bit, uint32_t *p_coin_dropped)
{
	uint16_t coin_bit = (uint16_t)*p_coin_bit;
	uint32_t coin_dropped = *p_coin_dropped;
	uint8_t b = 0, inserted = 0;
	uint16_t command = 0;
	uint8_t saved_coin_bit = 0;
	uint8_t released_coin_bits = 0;

	saved_coin_bit = coin_bit >> 8;
	released_coin_bits = ~(ram.coin_inputs | ram.coin_inputs_last) & ram.coin_inputs_before & saved_coin_bit;
	inserted = released_coin_bits;
	if (released_coin_bits == 0u)
	{
		coin_dropped = 0u;
		coin_bit = ((uint32_t)saved_coin_bit << 8) | inserted;
	}
	else
	{
		b = 2u;
		command = 0x4002u;
		queue_sound_always(command);
		ram.coins_inserted++;
		coin_dropped = 1u;
		coin_bit = ((uint32_t)saved_coin_bit << 8) | b;
	}
	*p_coin_bit = coin_bit;
	*p_coin_dropped = coin_dropped;
}

/* Counts a coin in the coin slot's record at U and gives the credits it is worth when enough coins are
   in: into the shared credits, or into the slot's own when each slot has its credits (the first credit
   of a slot may take more coins). */
uint16_t add_coin(struct coin_slot *slot, uint8_t coin_bit)
{
	uint8_t b = 0, coins = 0, coins_needed = 0, first_credit_given = 0;
	uint16_t d = 0, d_2 = 0;
	uint8_t credit_cost = 0;
	uint8_t coins_before = 0, pulses_before = 0, slot_coins = 0, credit_price = 0, credit_price_2 = 0, credit_gain = 0, given_already = 0, slot_coins_2 = 0, slot_coins_3 = 0;
	uint16_t new_credits = 0, new_slot_credits = 0;

	b = (uint8_t)coin_bit;
	coins_before = slot->coins;
	slot->coins = coins_before + 1u;
	if (ram.separate_coin_slots == 0u)
	{
		pulses_before = slot->counter_pulses;
		slot->counter_pulses = pulses_before + 1u;
		slot_coins = slot->coins;
		coins = slot_coins;
		credit_price = slot->coins_per_credit;
		if (credit_price <= coins)
		{
			credit_price_2 = slot->coins_per_credit;
			slot->coins = coins - credit_price_2;
			credit_gain = slot->credits_per_coins;
			new_credits = credit_gain + ram.credits;
			coins = (uint8_t)(new_credits >> 8);
			b = (uint8_t)new_credits;
			ram.credits = ((uint32_t)coins << 8) | b;
		}
		d = ((uint32_t)coins << 8) | b;
		return d;
	}
	ram.slot_1_counter_pulses++;
	coins_needed = ram.slot_1_coins_per_credit;
	given_already = slot->credit_given;
	first_credit_given = given_already;
	if (given_already == 0u)
		coins_needed += ram.first_credit_extra_coins;
	slot_coins_2 = slot->coins;
	if (coins_needed <= slot_coins_2)
	{
		credit_cost = coins_needed;
		slot_coins_3 = slot->coins;
		slot->coins = slot_coins_3 - credit_cost;
		new_slot_credits = ram.slot_1_credits_per_coins + slot->own_credits;
		first_credit_given = (uint8_t)new_slot_credits;
		slot->own_credits = ((uint32_t)(new_slot_credits >> 8) << 8) | first_credit_given;
		coins_needed = 1u;
		slot->credit_given = 1u;
	}
	d_2 = ((uint32_t)coins_needed << 8) | first_credit_given;
	return d_2;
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
	uint8_t last_controls = 0, last_controls_2 = 0;

	controls->last = controls->now;
	controls->now = ~mem_read8(port);
	last_controls = controls->last;
	controls->held = last_controls & controls->now;
	last_controls_2 = controls->last;
	controls->pressed = ~last_controls_2 & controls->now;
}
