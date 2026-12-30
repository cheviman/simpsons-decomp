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
 *    (game/native_sound.h) or one of the few orders of the power-on test and the test mode, F0 to FF, which wait for an
 *    answer: the checks of the sound computer the arcade had, answered as good chips do.
 *    The engine is brought up to the present each time the program gives an order or looks at an answer, so a request
 *    sounds from where it was made; the program counts the time it waits for an answer, so the answers take what they
 *    took on the arcade (the times below, GAME_SOUND_CLOCK a second): its frames then go on being the reference's
 *    (tools/check_scenarios.py).
 */
#include "game_sound.h"

#include "game/native_sound.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* The program's orders */
enum
{
	ORDER_HELLO = 0xF0,         /* 30 */
	ORDER_FAILURES,             /* the self test's: 0, none */
	ORDER_PROGRAM_SUM_LOW, ORDER_PROGRAM_SUM_HIGH,
	ORDER_SAMPLES_1F_LOW, ORDER_SAMPLES_1F_HIGH,
	ORDER_SAMPLES_1D_LOW, ORDER_SAMPLES_1D_HIGH,
	ORDER_FADE_OUT = 0xFD,
	ORDER_CHECK_SAMPLES,        /* it adds the samples up, and answers with itself when it is done */
	ORDER_RESET
};

/* The sums of good chips */
#define PROGRAM_SUM     0x072Eu
#define SAMPLES_1F_SUM  0x93ABu
#define SAMPLES_1D_SUM  0xA5A5u

#define START_TIME      6409554u        /* from the power on, or the order to reset, to the first command taken */
#define CHECK_TIME      64811986u       /* the samples' check */
#define ANSWER_PERIOD   6007u           /* a command is taken at the next of these from then on */

static struct
{
	uint64_t start;             /* the time the first sample is at */
	uint64_t made;              /* samples since */
	uint64_t ready;             /* the time from which commands are taken */
	uint64_t due;               /* the time the waiting one is */
	bool waiting;
	uint8_t command, argument;  /* the last one given */
	uint8_t answer, echo;       /* the last answer, and the argument of the one it answers */
	bool checking;              /* the samples' check goes on, up to 'ready' */
	uint8_t check_argument;
	bool samples_checked;
	uint32_t rate;
} g_sound;

/* The frame's samples, and the ones already handed out before them */
static int16_t *g_samples;
static size_t g_count, g_capacity;
static bool g_handed_out;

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

static void answer(uint32_t value, uint8_t argument)
{
	g_sound.answer = (uint8_t)value;
	g_sound.echo = argument;
}

/* The command that waits, taken at a time */
static void take_command(uint64_t time)
{
	const uint8_t command = g_sound.command, argument = g_sound.argument;

	switch (command)
	{
	case ORDER_HELLO:
		answer(0x30u, argument);
		break;
	case ORDER_FAILURES:
		answer(0u, argument);
		break;
	case ORDER_PROGRAM_SUM_LOW:
		answer(PROGRAM_SUM & 0xFFu, argument);
		break;
	case ORDER_PROGRAM_SUM_HIGH:
		answer(PROGRAM_SUM >> 8, argument);
		break;
	/* (0 until they have been added up) */
	case ORDER_SAMPLES_1F_LOW:
		answer(g_sound.samples_checked ? SAMPLES_1F_SUM & 0xFFu : 0u, argument);
		break;
	case ORDER_SAMPLES_1F_HIGH:
		answer(g_sound.samples_checked ? SAMPLES_1F_SUM >> 8 : 0u, argument);
		break;
	case ORDER_SAMPLES_1D_LOW:
		answer(g_sound.samples_checked ? SAMPLES_1D_SUM & 0xFFu : 0u, argument);
		break;
	case ORDER_SAMPLES_1D_HIGH:
		answer(g_sound.samples_checked ? SAMPLES_1D_SUM >> 8 : 0u, argument);
		break;
	case ORDER_FADE_OUT:
		native_sound_fade_out();
		break;
	case ORDER_CHECK_SAMPLES:
		native_sound_stop_samples();
		g_sound.checking = true;
		g_sound.check_argument = argument;
		g_sound.ready = time + CHECK_TIME;
		break;
	case ORDER_RESET:
		native_sound_reset(g_sound.rate);
		answer(0u, 0u);
		g_sound.samples_checked = false;
		g_sound.ready = time + START_TIME;
		break;
	default:
		if (command < ORDER_HELLO)
			native_sound_request(command, argument);
		break;
	}
}

/* The engine at the present, the command that waits taken on the way */
static void catch_up(uint64_t now)
{
	if (g_sound.checking && now >= g_sound.ready)
	{
		g_sound.checking = false;
		g_sound.samples_checked = true;
		answer(ORDER_CHECK_SAMPLES, g_sound.check_argument);
	}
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
	catch_up(time);
	if (!g_sound.waiting)
		g_sound.due = time <= g_sound.ready ? g_sound.ready
			: g_sound.ready + (time - g_sound.ready + ANSWER_PERIOD - 1u) / ANSWER_PERIOD * ANSWER_PERIOD;
	g_sound.waiting = true;
	g_sound.command = command;
	g_sound.argument = argument;
}

uint8_t game_sound_answer(uint64_t time)
{
	catch_up(time);
	return g_sound.answer;
}

uint8_t game_sound_echo(uint64_t time)
{
	catch_up(time);
	return g_sound.echo;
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
	catch_up(time);
	*count = g_count;
	g_handed_out = true;
	return g_samples;
}
