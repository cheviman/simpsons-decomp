/**
 *    Name:        game/skip.c
 *    Description: whether a player's button skips what is on (a story)
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* After waiting A frames, whether a player in the game newly presses attack or jump (carry), which skips
   a story. */
uint32_t check_skip(uint8_t wait)
{
	uint8_t player_bits = 0;

	if (ram.skip_wait <= wait)
	{
		ram.skip_wait++;
		return 0u;
	}
	ram.skip_player = 0u;
	player_bits = ram.players_playing;
	for (;;)
	{
		if (ram.skip_player == 4u)
			return 0u;
		if ((player_bits & 1u) != 0u && (BYTE_VARIABLE(player_presses[(int8_t)(ram.skip_player << 1) / 2])->value & 0x30u) != 0u)
			break;
		player_bits >>= 1;
		ram.skip_player++;
	}
	ram.skip_wait = 0u;
	return 1u;
}
