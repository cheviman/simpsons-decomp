/**
 *    Name:        system/inputs.c
 *    Description: the coin slots, the credits and the players' controls, read at each IRQ
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    27-11-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Whether a coin went through the coin slot whose bit is in A (released after being held): queues the
   coin's sound and counts it in coins_inserted; carry when it did. */
uint32_t coin_inserted_4p(uint16_t coin_bit)
{
	uint32_t coin_dropped = 0;
	uint16_t command = 0;
	uint8_t saved_coin_bit = 0;

	saved_coin_bit = coin_bit >> 8;
	if ((~(coin_inputs | coin_inputs_last) & coin_inputs_before & saved_coin_bit) == 0u)
	{
		coin_dropped = 0u;
		return coin_dropped;
	}
	command = 0x4002u;
	queue_sound_always_4p(command);
	coins_inserted++;
	coin_dropped = 1u;
	return coin_dropped;
}

/* Whether a coin went through the coin slot whose bit is in A (released after being held): queues the
   coin's sound and counts it in coins_inserted; carry when it did. */
uint32_t coin_inserted_2pj(uint16_t coin_bit)
{
	uint32_t zero = 0, negative = 0, overflow = 0, coin_dropped = 0;
	uint16_t command = 0;
	uint8_t saved_coin_bit = 0;

	saved_coin_bit = coin_bit >> 8;
	if ((~(coin_inputs | coin_inputs_last) & coin_inputs_before & saved_coin_bit) == 0u)
	{
		coin_dropped = 0u;
		return coin_dropped;
	}
	command = 0x4002u;
	queue_sound_always_2pj(command, &zero, &negative, &overflow, &coin_dropped);
	coins_inserted++;
	coin_dropped = 1u;
	return coin_dropped;
}

/* Counts a coin in the coin slot's record at U and gives the credits it is worth when enough coins are
   in: into the shared credits, or into the slot's own when each slot has its credits (the first credit
   of a slot may take more coins). */
void add_coin_4p(uint16_t slot)
{
	uint8_t coins = 0, coins_needed = 0;
	uint8_t credit_cost = 0;
	uint8_t coins_before = 0, pulses_before = 0, slot_coins = 0, credit_price = 0, credit_price_2 = 0, credit_gain = 0, given_already = 0, slot_coins_2 = 0, slot_coins_3 = 0;
	uint16_t new_credits = 0, new_slot_credits = 0;

	coins_before = COIN_SLOT(slot)->coins;
	COIN_SLOT(slot)->coins = coins_before + 1u;
	if (separate_coin_slots == 0u)
	{
		pulses_before = COIN_SLOT(slot)->counter_pulses;
		COIN_SLOT(slot)->counter_pulses = pulses_before + 1u;
		slot_coins = COIN_SLOT(slot)->coins;
		coins = slot_coins;
		credit_price = COIN_SLOT(slot)->coins_per_credit;
		if (credit_price <= coins)
		{
			credit_price_2 = COIN_SLOT(slot)->coins_per_credit;
			COIN_SLOT(slot)->coins = coins - credit_price_2;
			credit_gain = COIN_SLOT(slot)->credits_per_coins;
			new_credits = credit_gain + credits;
			credits = new_credits;
		}
		return;
	}
	slot_1_counter_pulses++;
	coins_needed = slot_1_coins_per_credit;
	given_already = COIN_SLOT(slot)->credit_given;
	if (given_already == 0u)
		coins_needed += first_credit_extra_coins;
	slot_coins_2 = COIN_SLOT(slot)->coins;
	if (coins_needed <= slot_coins_2)
	{
		credit_cost = coins_needed;
		slot_coins_3 = COIN_SLOT(slot)->coins;
		COIN_SLOT(slot)->coins = slot_coins_3 - credit_cost;
		new_slot_credits = slot_1_credits_per_coins + COIN_SLOT(slot)->own_credits;
		COIN_SLOT(slot)->own_credits = new_slot_credits;
		COIN_SLOT(slot)->credit_given = 1u;
	}
}

/* Counts a coin in the coin slot's record at U and gives the credits it is worth when enough coins are
   in: into the shared credits, or into the slot's own when each slot has its credits (the first credit
   of a slot may take more coins). */
void add_coin_2p(uint16_t slot)
{
	uint8_t coins = 0, coins_needed = 0;
	uint8_t credit_cost = 0;
	uint8_t coins_before = 0, counter_pulses = 0, slot_coins = 0, credit_price = 0, credit_price_2 = 0, credit_gain = 0, given_already = 0, slot_coins_2 = 0, slot_coins_3 = 0;
	uint16_t new_credits = 0, new_slot_credits = 0;

	coins_before = COIN_SLOT(slot)->coins;
	COIN_SLOT(slot)->coins = coins_before + 1u;
	counter_pulses = COIN_SLOT(slot)->counter_pulses;
	COIN_SLOT(slot)->counter_pulses = counter_pulses + 1u;
	if (separate_coin_slots == 0u)
	{
		slot_coins = COIN_SLOT(slot)->coins;
		coins = slot_coins;
		credit_price = COIN_SLOT(slot)->coins_per_credit;
		if (credit_price <= coins)
		{
			credit_price_2 = COIN_SLOT(slot)->coins_per_credit;
			COIN_SLOT(slot)->coins = coins - credit_price_2;
			credit_gain = COIN_SLOT(slot)->credits_per_coins;
			new_credits = credit_gain + credits;
			credits = new_credits;
		}
		return;
	}
	coins_needed = slot_1_coins_per_credit;
	given_already = COIN_SLOT(slot)->credit_given;
	if (given_already == 0u)
		coins_needed += first_credit_extra_coins;
	slot_coins_2 = COIN_SLOT(slot)->coins;
	if (coins_needed <= slot_coins_2)
	{
		credit_cost = coins_needed;
		slot_coins_3 = COIN_SLOT(slot)->coins;
		COIN_SLOT(slot)->coins = slot_coins_3 - credit_cost;
		new_slot_credits = slot_1_credits_per_coins + COIN_SLOT(slot)->own_credits;
		COIN_SLOT(slot)->own_credits = new_slot_credits;
		COIN_SLOT(slot)->credit_given = 1u;
	}
}

/* Reads a player's controls from the port at U into its block at X, unless the attract runs. */
void read_controls_4p(uint16_t controls, uint16_t port)
{
	if (in_attract != 0u)
		return;
	update_controls_4p(controls, port);
}

/* Reads a player's controls from the port at U into its block at X, unless the attract runs. */
void read_controls_2p(uint16_t controls, uint16_t *p_port, uint16_t *p_d)
{
	uint16_t port = (uint16_t)*p_port;
	uint16_t d = (uint16_t)*p_d;
	uint8_t b = 0;
	uint8_t t1 = 0;

	t1 = in_attract;
	b = t1;
	if (t1 != 0u)
		d |= b;
	else
		update_controls_2p(controls, &port, &d);
	*p_port = port;
	*p_d = d;
}

/* Updates a player's controls block at X from the port at U: this frame's, last frame's, the ones newly
   pressed and the ones held. */
void update_controls_4p(uint16_t controls, uint16_t port)
{
	uint8_t last_controls = 0, last_controls_2 = 0;

	PLAYER_INPUT(controls)->last = PLAYER_INPUT(controls)->now;
	PLAYER_INPUT(controls)->now = ~mem_read8(port);
	last_controls = PLAYER_INPUT(controls)->last;
	PLAYER_INPUT(controls)->held = last_controls & PLAYER_INPUT(controls)->now;
	last_controls_2 = PLAYER_INPUT(controls)->last;
	PLAYER_INPUT(controls)->pressed = ~last_controls_2 & PLAYER_INPUT(controls)->now;
}

/* Updates a player's controls block at X from the port at U: this frame's, last frame's, the ones newly
   pressed and the ones held. */
void update_controls_2p(uint16_t controls, uint16_t *p_port, uint16_t *p_d)
{
	uint16_t port = (uint16_t)*p_port;
	uint16_t d = (uint16_t)*p_d;
	uint8_t a = 0, pressed = 0;
	uint16_t d_2 = 0;
	uint8_t last = 0, t1 = 0, t2 = 0, t3 = 0;

	PLAYER_INPUT(controls)->last = PLAYER_INPUT(controls)->now;
	PLAYER_INPUT(controls)->now = ~mem_read8(port);
	last = PLAYER_INPUT(controls)->last;
	pressed = ~last & PLAYER_INPUT(controls)->now;
	PLAYER_INPUT(controls)->pressed = pressed;
	port = seat_characters_ADDRESS;
	t1 = seat_characters(d >> 8);
	a = t1;
	if ((int8_t)t1 >= 0)
	{
		port = update_controls_table[(int8_t)((uint8_t)((uint32_t)a << 1)) / 2];
		io_write8(port + 1u, mem_read8(port));
		mem_write8(port, PLAYER_INPUT(controls)->now);
		t2 = io_read8(port + 1u);
		io_write8(port + 3u, t2 & mem_read8(port));
		t3 = io_read8(port + 1u);
		a = ~t3 & mem_read8(port);
		io_write8(port + 2u, a);
	}
	d_2 = ((uint32_t)a << 8) | pressed;
	*p_port = port;
	*p_d = d_2;
}
