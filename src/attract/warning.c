/**
 *    Name:        attract/warning.c
 *    Description: the attract's export warning (skipped in this set)
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* The attract's export warning step, by mode_phase */
void attract_warning(void)
{
	switch (ram.mode_phase & 0x7F)
	{
	case WARNING_SKIP:
		warning_skip();
		return;
	case WARNING_FIRST_PAGE:
		warning_first_page();
		return;
	case WARNING_SECOND_PAGE:
		warning_second_page();
		return;
	case WARNING_END:
		warning_end();
		return;
	}
}

/* Skips the export warning: the step ends at once and the attract starts over */
void warning_skip(void)
{
	attract_restart();
}

/* Unused: would start the export warning, with its palettes and the tile layers' clear */
void warning_start(void)
{
	ram.palette_request_kind = PALETTE_REQUEST_SETS;
	palette_request((0xF << 8) | 7);
	queue_job(0, 0);
	ram.mode_phase++;
}

/* Never reached: prints WARNING and the first page of the export warning once the layers are clear */
void warning_first_page(void)
{
	if (ram.layer_clear_pending)
		return;
	print_game_text(0, 0);
	print_game_text(0x80, 13);
	print_game_text(0, 14);
	ram.palette_request_kind = PALETTE_REQUEST_BACKGROUND_COLOUR;
	palette_request(0x6D6B);
	ram.attract_timer = 0;
	ram.mode_phase++;
}

/* Never reached: after attract_timer's frames, the export warning's second page in place of the first */
void warning_second_page(void)
{
	if (--ram.attract_timer != 0)
		return;
	print_game_text(0, 0x8E);
	print_game_text(0, 15);
	ram.mode_phase++;
}

/* Never reached: after attract_timer's frames, the warning ends and the attract starts over */
void warning_end(void)
{
	if (--ram.attract_timer != 0)
		return;
	attract_restart();
}

/* Starts the attract over from its first step, the characters' profiles */
void attract_restart(void)
{
	ram.palette_request_kind = PALETTE_REQUEST_BACKGROUND_COLOUR;
	palette_request(0);
	ram.mode_step++;
	ram.mode_phase = ATTRACT_CLEAR_SCREEN;
	ram.game_step = ATTRACT_OPENING;
	ram.step_phase = 0;
	ram.step_subphase = 0;
	ram.step_countdown = 0;
	ram.mode_step = ATTRACT_OPENING_SCENE;
}
