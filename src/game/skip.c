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

/* After waiting A frames, whether a player in the game newly presses attack or jump, which skips
   a story. */
bool check_skip(uint8_t wait)
{
	if (ram.skip_wait <= wait)
	{
		ram.skip_wait++;
		return false;
	}
	ram.skip_player = 0;
	uint8_t player_bits = ram.players_playing;
	for (;;)
	{
		if (ram.skip_player == 4)
			return false;
		if ((player_bits & 1) && (BYTE_VARIABLE(player_presses[ram.skip_player])->value & 0x30))
			break;
		player_bits >>= 1;
		ram.skip_player++;
	}
	ram.skip_wait = 0;
	return true;
}
