/**
 *    Name:        game_sound.c
 *    Description: the game's sound between the program's orders and the sound engine
 *    Version:     0.2.0
 *    Created:     29-12-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The program asks for a sound as it always has: a command and its argument. It is a request to the engine
 *    (game/native_sound.h) or one of the two orders the game gives, from F0 up: to fade the song out, and to start again.
 *    The others from there up tried the sound computer the arcade had, and are not the game's (runtime/src/
 *    scaffold_sound.c answers them to the original program).
 *    The engine is brought up to the present each time the program gives an order, so a request sounds from where it was
 *    made, and is taken when the arcade took it (the times below, GAME_SOUND_CLOCK a second).
 */
#include "game_sound.h"

#include "game/native_sound.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FIRST_ORDER     0xF0u
#define ORDER_FADE_OUT  0xFDu
#define ORDER_RESET     0xFFu

#define START_TIME      6409554u        /* from the power on, or the order to reset, to the first command taken */
#define ANSWER_PERIOD   6007u           /* a command is taken at the next of these from then on */

static struct
{
	uint64_t start;             /* the time the first sample is at */
	uint64_t made;              /* samples since */
	uint64_t ready;             /* the time from which commands are taken */
	uint64_t due;               /* the time the waiting one is */
	bool waiting;
	uint8_t command, argument;  /* the last one given */
	uint32_t rate;
} g_sound;

/* The frame's samples, and the ones already handed out before them */
static int16_t *g_samples;
static size_t g_count, g_capacity;
static bool g_handed_out;

game_sound_listener game_sound_order_taken;

static void render_up_to(uint64_t time)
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

/* The command that waits, taken at a time */
static void take_command(uint64_t time)
{
	const uint8_t command = g_sound.command, argument = g_sound.argument;

	if (command < FIRST_ORDER)
		native_sound_request(command, argument);
	else if (command == ORDER_FADE_OUT)
		native_sound_fade_out();
	else if (command == ORDER_RESET)
	{
		native_sound_reset(g_sound.rate);
		g_sound.ready = time + START_TIME;
	}
	if (command >= FIRST_ORDER && game_sound_order_taken)
	{
		const uint64_t ready = game_sound_order_taken(command, argument, time);

		if (ready)
			g_sound.ready = ready;
	}
}

void game_sound_catch_up(uint64_t now)
{
	if (g_sound.waiting && now >= g_sound.due)
	{
		render_up_to(g_sound.due);
		g_sound.waiting = false;
		take_command(g_sound.due);
	}
	render_up_to(now);
}

void game_sound_command(uint8_t command, uint8_t argument, uint64_t time)
{
	game_sound_catch_up(time);
	if (!g_sound.waiting)
		g_sound.due = time <= g_sound.ready ? g_sound.ready
			: g_sound.ready + (time - g_sound.ready + ANSWER_PERIOD - 1u) / ANSWER_PERIOD * ANSWER_PERIOD;
	g_sound.waiting = true;
	g_sound.command = command;
	g_sound.argument = argument;
}

void game_sound_reset(uint32_t rate, uint64_t time)
{
	memset(&g_sound, 0, sizeof(g_sound));
	g_sound.rate = rate;
	g_sound.start = time;
	g_sound.ready = time + START_TIME;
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
