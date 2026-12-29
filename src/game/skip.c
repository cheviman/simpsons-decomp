/**
 *    Name:        game/skip.c
 *    Description: whether a player's button skips what is on (a story)
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* After waiting A frames, whether a player in the game newly presses attack or jump (carry), which skips
   a story. */
void check_skip(uint16_t wait, struct object **p_presses_addresses, uint32_t *p_skipped)
{
	uint16_t presses_addresses = ADDRESS(*p_presses_addresses);
	uint32_t skipped = *p_skipped;
	uint8_t player_bits = 0;

	if (ram.skip_wait <= wait >> 8)
	{
		ram.skip_wait++;
		skipped = 0u;
	}
	else
	{
		ram.skip_player = 0u;
		player_bits = ram.players_playing;
		for (;;)
		{
			if (ram.skip_player == 4u)
			{
				skipped = 0u;
				break;
			}
			if ((player_bits & 1u) != 0u)
			{
				presses_addresses = player_presses_ADDRESS;
				if ((mem_read8(player_presses[(int8_t)((uint8_t)((uint32_t)ram.skip_player << 1)) / 2]) & 0x30u) != 0u)
				{
					ram.skip_wait = 0u;
					skipped = 1u;
					break;
				}
			}
			player_bits = player_bits >> 1;
			ram.skip_player++;
		}
	}
	*p_presses_addresses = OBJECT(presses_addresses);
	*p_skipped = skipped;
}
