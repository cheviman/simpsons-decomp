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
void attract_warning(uint16_t controls_source)
{
	switch (ram.mode_phase & 0x7Fu)
	{
	case 0:
		warning_skip(controls_source);
		return;
	case 1:
		warning_first_page();
		return;
	case 2:
		warning_second_page();
		return;
	case 3:
		warning_end(controls_source);
		return;
	}
}

/* Skips the export warning: the step ends at once and the attract starts over */
void warning_skip(uint16_t palette_job)
{
	attract_restart(palette_job);
}

/* Unused: would start the export warning, with its palettes and the tile layers' clear */
void warning_start(uint16_t palette_job)
{
	ram.palette_request_kind = 1u;
	palette_request(palette_job, 0xF07u);
	queue_job(0u);
	ram.mode_phase++;
}

/* Never reached: prints WARNING and the first page of the export warning once the layers are clear */
void warning_first_page(void)
{
	uint16_t text_end = 0;

	if (ram.layer_clear_pending != 0u)
		return;
	print_game_text(0u);
	print_game_text(0x800Du);
	text_end = print_game_text(0xEu);
	ram.palette_request_kind = 3u;
	palette_request(text_end, 0x6D6Bu);
	ram.attract_timer = 0u;
	ram.mode_phase++;
}

/* Never reached: after attract_timer's frames, the export warning's second page in place of the first */
void warning_second_page(void)
{
	uint8_t wait_left = 0;

	wait_left = ram.attract_timer;
	ram.attract_timer = wait_left - 1u;
	if (wait_left != 1u)
		return;
	print_game_text(0x8Eu);
	print_game_text(0xFu);
	ram.mode_phase++;
}

/* Never reached: after attract_timer's frames, the warning ends and the attract starts over */
void warning_end(uint16_t palette_job)
{
	uint8_t wait_left = 0;

	wait_left = ram.attract_timer;
	ram.attract_timer = wait_left - 1u;
	if (wait_left != 1u)
		return;
	attract_restart(palette_job);
}

/* Starts the attract over from its first step, the characters' profiles */
void attract_restart(uint16_t palette_job)
{
	ram.palette_request_kind = 3u;
	palette_request(palette_job, 0u);
	ram.mode_step++;
	ram.mode_phase = 0u;
	ram.game_step = 0u;
	ram.step_phase = 0u;
	ram.step_subphase = 0u;
	ram.step_countdown = 0u;
	ram.mode_step = 0u;
}
