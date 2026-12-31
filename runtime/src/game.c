/**
 *    Name:        game.c
 *    Description: the game as the ports run it: its assets, its reset, its screen drawn each frame, its sound, its state
 *    Version:     0.2.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    A frame, when the game waits for it (runtime/src/game_program.c: next_frame): the screen is drawn, with the
 *    sprites it took the last time; it takes the ones the game has written since; the frame counts; and the port does
 *    its part (game_frame_done). So the picture shows a frame's sprites over the layers of the one after it, as the
 *    arcade does.
 */
#include "game/game.h"

#include "game/assets.h"
#include "game/native_sound.h"
#include "game/projection.h"
#include "game/support.h"
#include "game_sound.h"
#include "ram.h"

#include <string.h>

#define SPRITE_WORDS 8u

struct screen game_screen;

static struct picture g_picture;
static bool g_draw;
static const int16_t *g_audio;
static size_t g_audio_count;

void (*game_frame_done)(void);

/* The tiles' colours are in the game's memory: the screen's are made the same */
static void take_colours(void)
{
	for (uint32_t layer = 0; layer < LAYERS; layer++)
		for (uint32_t tile = 0; tile < LAYER_TILES; tile++)
			game_screen.layer[layer].colour[tile] = *memory_byte(MEMORY_COLOURS + layer * MEMORY_LAYER_TILES + tile);
}

static void take_sprites(void)
{
	game_screen.sprites = 0;
	for (size_t number = 0; number < sizeof(game.sprites) / sizeof(game.sprites[0]); number++)
	{
		const struct sprite_entry *sprite = &game.sprites[number];
		const uint16_t words[SPRITE_WORDS] =
		{
			(uint16_t)(sprite->flags << 8 | sprite->depth), sprite->code, sprite->y, sprite->x,
			sprite->zoom_y, sprite->zoom_x, sprite->priority_and_colour, 0
		};

		screen_take_sprite(&game_screen, words);
	}
}

void game_make_frame(void)
{
	if (g_draw)
	{
		take_colours();
		screen_draw(&game_screen, &g_picture);
	}
	take_sprites();
	cabinet_next_frame();
	if (game_frame_done)
		game_frame_done();
}

const char *game_load(const char *folder)
{
	const char *problem = game_assets_load(folder);

	return problem ? problem : native_sound_load();
}

const char *game_reset(bool service, bool draw)
{
	const char *problem = game_program_reset();

	if (problem)
		return problem;
	memset(game_memory, 0, sizeof(game_memory));
	state_clear();
	memset(&game_screen, 0, sizeof(game_screen));
	memset(&g_picture, 0, sizeof(g_picture));
	cabinet_reset(service);
	game_sound_reset(GAME_AUDIO_RATE, cabinet_time());
	g_audio_count = 0;
	g_draw = draw;
	return NULL;
}

void game_end_frame(void)
{
	g_audio = game_sound_end_frame(cabinet_time(), &g_audio_count);
}

const struct picture *game_picture(void)
{
	return &g_picture;
}

void game_state_now(struct game_state *state)
{
	memset(state->memory, 0, sizeof(state->memory));
	memcpy(state->memory, game_memory, sizeof(game_memory));
	state_project(state->memory, sizeof(state->memory));
	memcpy(state->settings, game_settings, sizeof(state->settings));
	take_colours();
	memcpy(&state->screen, &game_screen, sizeof(state->screen));
}

uint64_t game_state_hash_now(void)
{
	static struct game_state state;

	game_state_now(&state);
	return game_state_hash(&state);
}

void game_poke(uint16_t place, uint8_t value)
{
	static uint8_t memory[STATE_MEMORY_SIZE];

	if (place >= sizeof(memory) || !state_poke(memory, sizeof(memory), place, value))
		put_byte(place, value);
}

const int16_t *game_audio(size_t *count)
{
	*count = g_audio_count;
	return g_audio;
}

uint32_t game_audio_rate(void)
{
	return native_sound_rate();
}

uint64_t game_sound_samples_hash(void)
{
	uint64_t hash = 0xcbf29ce484222325ull;

	/* (each sample's low byte first, whatever the computer's order) */
	for (size_t index = 0; index < 2u * g_audio_count; index++)
	{
		const uint16_t sample = (uint16_t)g_audio[index];

		hash = (hash ^ (sample & 0xFFu)) * 0x100000001b3ull;
		hash = (hash ^ (sample >> 8)) * 0x100000001b3ull;
	}
	return hash;
}

uint64_t game_sound_state_hash(void)
{
	return native_sound_state_hash();
}
