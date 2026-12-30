/**
 *    Name:        state.c
 *    Description: the hash of the state a frame leaves (game/state.h)
 *    Version:     0.1.0
 *    Created:     30-12-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 */
#include "game/state.h"

#include <stddef.h>

static uint64_t with_byte(uint64_t hash, unsigned byte)
{
	return (hash ^ (byte & 0xFFu)) * 0x100000001b3ull;
}

static uint64_t with_word(uint64_t hash, unsigned word)
{
	return with_byte(with_byte(hash, word >> 8), word);
}

static uint64_t with_bytes(uint64_t hash, const uint8_t *bytes, size_t count)
{
	for (size_t index = 0; index < count; index++)
		hash = with_byte(hash, bytes[index]);
	return hash;
}

static uint64_t with_memory(uint64_t hash, const uint8_t *memory)
{
	static const struct { uint16_t first, end; } k_used[] = {
		{ 0x0000, 0x1800 }, { 0x1840, 0x1900 }, { 0x2000, 0x3180 }, { 0x3840, 0x3870 }, { 0x3C00, 0x3E00 },
		{ 0x4000, STATE_STACK }, { STATE_STACK_END, STATE_MEMORY_SIZE }
	};
	static const uint16_t k_left_out[] = STATE_LEFT_OUT;

	for (size_t index = 0; index < sizeof(k_used) / sizeof(k_used[0]); index++)
		for (unsigned place = k_used[index].first; place < k_used[index].end; place++)
			hash = with_byte(hash, place == k_left_out[0] || place == k_left_out[1] ? 0u : memory[place]);
	return hash;
}

static uint64_t with_sprite(uint64_t hash, const struct screen_sprite *sprite)
{
	hash = with_word(hash, sprite->picture);
	hash = with_word(hash, (unsigned)sprite->x);
	hash = with_word(hash, (unsigned)sprite->y);
	hash = with_word(hash, sprite->zoom_x);
	hash = with_word(hash, sprite->zoom_y);
	hash = with_byte(hash, (unsigned)(sprite->columns << 4 | sprite->rows));
	hash = with_byte(hash, sprite->order);
	hash = with_byte(hash, sprite->depth);
	hash = with_byte(hash, sprite->colours);
	return with_byte(hash, (unsigned)(sprite->flip_x | sprite->flip_y << 1 | sprite->mirror_x << 2 | sprite->mirror_y << 3
		| sprite->shadow << 4));
}

static uint64_t with_screen(uint64_t hash, const struct screen *screen)
{
	for (int layer = 0; layer < LAYERS; layer++)
	{
		hash = with_bytes(hash, screen->layer[layer].tile, LAYER_TILES);
		hash = with_byte(hash, screen->layer[layer].depth);
		hash = with_byte(hash, screen->layer[layer].colours);
		hash = with_byte(hash, screen->layer[layer].scroll_y);
	}
	hash = with_word(hash, screen->layer[LAYER_B].scroll_x & 0x1FFu);
	for (int line = 0; line < LAYER_LINES; line++)
		hash = with_word(hash, screen->line_scroll[line] & 0x1FFu);
	hash = with_bytes(hash, screen->tile_page, sizeof(screen->tile_page));
	hash = with_byte(hash, (unsigned)(screen->scroll_by_lines | screen->flipped << 1 | screen->sprites_flipped << 2));
	hash = with_word(hash, (unsigned)screen->sprites_x);
	hash = with_word(hash, (unsigned)screen->sprites_y);
	hash = with_byte(hash, screen->background_colours);
	hash = with_byte(hash, screen->sprite_colours);
	for (int colour = 0; colour < SCREEN_COLOURS; colour++)
		hash = with_word(hash, screen->colour[colour]);
	for (int sprite = 0; sprite < screen->sprites; sprite++)
		hash = with_sprite(hash, &screen->sprite[sprite]);
	return hash;
}

uint64_t game_state_hash(const struct game_state *state)
{
	uint64_t hash = with_memory(0xcbf29ce484222325ull, state->memory);

	hash = with_bytes(hash, state->settings, STATE_SETTINGS);
	return with_screen(hash, &state->screen);
}
