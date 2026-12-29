/**
 *    Name:        video/dream_wave.c
 *    Description: the dream's wave over layer A's line scroll (stage 6's start and end)
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* The dream's wave: sets every line's x scroll back to straight. */
void dream_wave_straighten(void)
{
	uint16_t count = 0, line_scroll = 0, straight = 0;

	straight = 0x9601u;
	count = 0x100u;
	line_scroll = tile_chip_layer_a_x;
	while (count != 0u)
	{
		mem_write16(line_scroll, straight);
		line_scroll += 2u;
		count--;
	}
}

/* The dream's wave: straight lines, line scroll on, the wave's size 0 (no scenario reaches it). */
void dream_wave_start(void)
{
	dream_wave_straighten();
	ram.dream_wave_unread_word = 0u;
	ram.bonus_title_frames = 0u;
	ram.dream_wave_size = 0u;
	ram.dream_wave_phase = 0u;
	io_write8(tile_chip_scroll_control, 3u);
	ram.dream_wave_step++;
}

/* The dream's wave: draws it growing 8 a frame up to C0 (no scenario reaches it). */
void dream_wave_grow(void)
{
	uint8_t size = 0;

	size = ram.dream_wave_size;
	dream_wave_draw_lines(size);
	ram.dream_wave_size += 8u;
	if (ram.dream_wave_size >= 0xC0u)
		ram.dream_wave_step++;
}

/* The dream's wave: draws it at its size (no scenario reaches it). */
void dream_wave_keep(void)
{
	uint8_t size = 0;

	size = ram.dream_wave_size;
	dream_wave_draw_lines(size);
}

/* The dream's wave going away, by its step: full, held, shrinking, done. */
void dream_wave_fade_out(void)
{
	switch ((int8_t)(uint8_t)((uint32_t)ram.dream_wave_step << 1))
	{
	case 0:
		dream_wave_start_full();
		return;
	case 2:
		dream_wave_hold();
		return;
	case 4:
		dream_wave_shrink();
		return;
	case 6:
		dream_wave_done();
		return;
	}
}

/* The dream's wave: starts it at full size, line scroll on. */
void dream_wave_start_full(void)
{
	ram.dream_wave_phase = 0u;
	ram.dream_wave_size = 0xC0u;
	io_write8(tile_chip_scroll_control, 3u);
	ram.dream_wave_hold_frames = 0x40u;
	ram.dream_wave_step++;
}

/* The dream's wave: draws it at full size for 64 frames. */
void dream_wave_hold(void)
{
	uint8_t size = 0;
	uint8_t hold_frames_left = 0;

	size = ram.dream_wave_size;
	dream_wave_draw_lines(size);
	hold_frames_left = ram.dream_wave_hold_frames;
	ram.dream_wave_hold_frames = hold_frames_left - 1u;
	if (hold_frames_left == 1u)
		ram.dream_wave_step++;
}

/* The dream's wave: draws it 2 smaller each frame; at nothing, line scroll off. */
void dream_wave_shrink(void)
{
	uint8_t size = 0, size_2 = 0;
	uint8_t previous_line_scroll_mode = 0;

	size = ram.dream_wave_size;
	dream_wave_draw_lines(size);
	size_2 = ram.dream_wave_size - 2u;
	ram.dream_wave_size = size_2;
	if (size_2 != 0u)
	{
		dream_wave_done();
		return;
	}
	previous_line_scroll_mode = io_read8(tile_chip_scroll_control);
	io_write8(tile_chip_scroll_control, 0u);
	ram.dream_wave_step++;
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
	uint8_t line_offset_high = 0, line_offset_low = 0;
	uint16_t line_scroll = 0, line_wave_offset = 0;
	uint8_t lines_left_before = 0;
	uint16_t line_x_scroll = 0, swapped_scroll = 0, written_place = 0;

	ram.dream_wave_line_size = size;
	ram.dream_wave_line = 0u;
	line_scroll = tile_chip_layer_a_x;
	do
	{
		line_wave_offset = ((uint32_t)(uint8_t)((uint32_t)(ram.dream_wave_line + ram.dream_wave_phase) << 1) << 8) | ram.dream_wave_line_size;
		line_wave_offset = wave_sine(line_wave_offset);
		line_offset_high = (uint8_t)(line_wave_offset >> 8);
		line_offset_low = (uint8_t)line_wave_offset;
		line_x_scroll = (((uint32_t)line_offset_high << 8) | line_offset_low) + 0x196u;
		swapped_scroll = ((line_x_scroll >> 8) & 1u) | 0x1000u;
		written_place = line_scroll;
		line_scroll = written_place + 2u;
		mem_write16(written_place, ((uint32_t)(uint8_t)line_x_scroll << 8) | (uint8_t)swapped_scroll);
		lines_left_before = ram.dream_wave_line;
		ram.dream_wave_line = lines_left_before - 1u;
	} while (lines_left_before != 1u);
	ram.dream_wave_phase -= 2u;
}

/* The sine of an angle (256 to a turn) times a size (wave_cosines). */
uint16_t wave_sine(uint16_t angle_and_size)
{
	uint8_t angle = 0, offset = 0, wave_size = 0;
	uint16_t cosines = 0, wave_offset = 0;
	uint16_t signed_offset = 0;

	angle = (uint8_t)(angle_and_size >> 8);
	wave_size = (uint8_t)angle_and_size;
	ram.wave_sine_angle = angle;
	ram.wave_sine_size = wave_size;
	ram.wave_sine_quarter = angle & 0x3Fu;
	cosines = wave_cosines_ADDRESS;
	if ((ram.wave_sine_angle & 0x40u) == 0u)
		offset = (uint8_t)((uint16_t)((uint32_t)WAVE_COSINE(cosines + ((int8_t)(0x3Fu - ram.wave_sine_quarter))) * ram.wave_sine_size) >> 8);
	else
		offset = (uint8_t)((uint16_t)((uint32_t)WAVE_COSINE(cosines + (int8_t)ram.wave_sine_quarter) * wave_size) >> 8);
	ram.wave_sine_low = offset;
	ram.wave_sine_high = 0u;
	if ((ram.wave_sine_angle & 0x80u) != 0u)
		ram.wave_sine_value = 0u - ram.wave_sine_value;
	signed_offset = ram.wave_sine_value;
	wave_offset = signed_offset;
	return wave_offset;
}
