/**
 *    Name:        game_sound.c
 *    Description: the game's sound between the program's orders and the sound program
 *    Version:     0.3.0
 *    Created:     29-12-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The program asks for a sound as it always has: a command and its argument, which go to the sound program as they are
 *    (game/native_sound.h). The sound is brought up to the present each time, so a request sounds from where it was made.
 */
#include "game_sound.h"

#include "game/native_sound.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static struct
{
	uint64_t start;             /* the time the first sample is at */
	uint64_t made;              /* samples since */
	uint32_t rate;
} g_sound;

/* The frame's samples, and the ones already handed out before them */
static int16_t *g_samples;
static size_t g_count, g_capacity;
static bool g_handed_out;

void game_sound_catch_up(uint64_t time)
{
	const uint64_t due = (time - g_sound.start) * g_sound.rate / GAME_SOUND_CLOCK;
	size_t count;

	if (g_handed_out)
	{
		g_handed_out = false;
		g_count = 0;
	}
	if (due <= g_sound.made)
		return;
	count = (size_t)(due - g_sound.made);
	if (g_count + count > g_capacity)
	{
		const size_t capacity = 2u * (g_count + count);
		int16_t *grown = realloc(g_samples, capacity * 2u * sizeof(*g_samples));

		if (!grown)
		{
			fprintf(stderr, "No memory for the sound\n");
			exit(1);
		}
		g_samples = grown;
		g_capacity = capacity;
	}
	native_sound_render(&g_samples[2u * g_count], count);
	g_count += count;
	g_sound.made = due;
}

void game_sound_command(uint8_t command, uint8_t argument, uint64_t time)
{
	game_sound_catch_up(time);
	native_sound_ask(command, argument);
}

void game_sound_reset(uint32_t rate, uint64_t time)
{
	memset(&g_sound, 0, sizeof(g_sound));
	g_sound.rate = rate;
	g_sound.start = time;
	g_count = 0;
	g_handed_out = false;
	native_sound_reset(rate);
}

const int16_t *game_sound_end_frame(uint64_t time, size_t *count)
{
	game_sound_catch_up(time);
	*count = g_count;
	g_handed_out = true;
	return g_samples;
}
