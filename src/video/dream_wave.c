/**
 *    Name:        video/dream_wave.c
 *    Description: the dream's wave over layer A's line scroll (stage 6's start and end)
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* The dream's wave: sets every line's x scroll back to straight. */
void dream_wave_straighten(void)
{
	for (uint16_t line = 0; line < 256; line++)
		set_line_scroll(line, 0x196);
}

/* The dream's wave: straight lines, line scroll on, the wave's size 0. */
void dream_wave_start(void)
{
	dream_wave_straighten();
	ram.dream_wave_unread_word = 0;
	ram.bonus_title_frames = 0;
	ram.dream_wave_size = 0;
	ram.dream_wave_phase = 0;
	scroll_layer_a_by_lines(true);
	ram.dream_wave_step++;
}

/* Draws the dream's wave growing by 8 a frame up to 192, then moves to its next step. */
void dream_wave_grow(void)
{
	dream_wave_draw_lines(ram.dream_wave_size);
	ram.dream_wave_size += 8;
	if (ram.dream_wave_size >= 192)
		ram.dream_wave_step++;
}

/* The dream's wave: draws it at its size. */
void dream_wave_keep(void)
{
	dream_wave_draw_lines(ram.dream_wave_size);
}

/* The dream's wave going away, by its step: full, held, shrinking, done. */
void dream_wave_fade_out(void)
{
	switch (ram.dream_wave_step & 0x7F)
	{
	case DREAM_WAVE_START_FULL:
		dream_wave_start_full();
		return;
	case DREAM_WAVE_HOLD:
		dream_wave_hold();
		return;
	case DREAM_WAVE_SHRINK:
		dream_wave_shrink();
		return;
	case DREAM_WAVE_DONE:
		dream_wave_done();
		return;
	}
}

/* The dream's wave: starts it at full size, line scroll on. */
void dream_wave_start_full(void)
{
	ram.dream_wave_phase = 0;
	ram.dream_wave_size = 192;
	scroll_layer_a_by_lines(true);
	ram.dream_wave_hold_frames = 64;
	ram.dream_wave_step++;
}

/* The dream's wave: draws it at full size for 64 frames. */
void dream_wave_hold(void)
{
	dream_wave_draw_lines(ram.dream_wave_size);
	if (--ram.dream_wave_hold_frames == 0)
		ram.dream_wave_step++;
}

/* The dream's wave: draws it 2 smaller each frame; at nothing, line scroll off. */
void dream_wave_shrink(void)
{
	dream_wave_draw_lines(ram.dream_wave_size);
	ram.dream_wave_size -= 2;
	if (ram.dream_wave_size == 0)
	{
		scroll_layer_a_by_lines(false);
		ram.dream_wave_step++;
	}
	dream_wave_done();
}

/* The dream's wave: gone (nothing more to do). */
void dream_wave_done(void)
{
}

/* The dream's wave: sets each line's x scroll to straight plus the sine of its line and the phase, of
   the given size; the wave moves 2 a frame. */
void dream_wave_draw_lines(uint8_t size)
{
	ram.dream_wave_line_size = size;
	ram.dream_wave_line = 0;
	uint16_t line = 0;
	do
	{
		uint16_t line_wave_offset = wave_sine((ram.dream_wave_line + ram.dream_wave_phase) << 1, ram.dream_wave_line_size);

		set_line_scroll(line, line_wave_offset + 0x196);
		line++;
	} while (--ram.dream_wave_line != 0);
	ram.dream_wave_phase -= 2;
}

/* The sine of an angle (256 to a turn) times a size (wave_cosines). */
uint16_t wave_sine(uint8_t angle, uint8_t size)
{
	ram.wave_sine_angle = angle;
	ram.wave_sine_size = size;
	ram.wave_sine_quarter = angle & 0x3F;
	const uint8_t *cosines = wave_cosines;
	if (!(ram.wave_sine_angle & 0x40))
		ram.wave_sine_low = (cosines[63 - ram.wave_sine_quarter] * ram.wave_sine_size) >> 8;
	else
		ram.wave_sine_low = (cosines[ram.wave_sine_quarter] * size) >> 8;
	ram.wave_sine_high = 0;
	if (ram.wave_sine_angle & 0x80)
		ram.wave_sine_value = -ram.wave_sine_value;
	return ram.wave_sine_value;
}
