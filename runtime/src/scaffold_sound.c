/**
 *    Name:        scaffold_sound.c
 *    Description: the sound computer's answers to the original program
 *    Version:     0.1.0
 *    Created:     30-12-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The original's power-on test and test mode ask the sound computer the arcade had how its parts are, with the orders
 *    F0 to FE, and wait for an answer. The game has none of that (tools/game_profile.py, BOARD_TESTS); the translation
 *    scaffold runs the original program, and gets here what good chips answer, when they did.
 */
#include "scaffold_sound.h"

#include "game/native_sound.h"
#include "game_sound.h"

#include <stdbool.h>

enum
{
	ORDER_HELLO = 0xF0,         /* 30 */
	ORDER_FAILURES,             /* the self test's: 0, none */
	ORDER_PROGRAM_SUM_LOW, ORDER_PROGRAM_SUM_HIGH,
	ORDER_SAMPLES_1F_LOW, ORDER_SAMPLES_1F_HIGH,
	ORDER_SAMPLES_1D_LOW, ORDER_SAMPLES_1D_HIGH,
	ORDER_CHECK_SAMPLES = 0xFE, /* it adds the samples up, and answers with itself when it is done */
	ORDER_RESET
};

/* The sums of good chips */
#define PROGRAM_SUM     0x072Eu
#define SAMPLES_1F_SUM  0x93ABu
#define SAMPLES_1D_SUM  0xA5A5u

#define CHECK_TIME      64811986u       /* the samples' check */

static uint8_t g_answer, g_echo;        /* the last answer, and the argument of the order it answers */
static bool g_checking;                 /* the samples' check goes on, up to g_checked_at */
static uint64_t g_checked_at;
static uint8_t g_check_argument;
static bool g_samples_checked;

static void answer(uint32_t value, uint8_t argument)
{
	g_answer = (uint8_t)value;
	g_echo = argument;
}

static void end_check(uint64_t now)
{
	if (g_checking && now >= g_checked_at)
	{
		g_checking = false;
		g_samples_checked = true;
		answer(ORDER_CHECK_SAMPLES, g_check_argument);
	}
}

static uint64_t order_taken(uint8_t command, uint8_t argument, uint64_t time)
{
	uint32_t sum_1f, sum_1d;

	end_check(time);
	/* (0 until they have been added up) */
	sum_1f = g_samples_checked ? SAMPLES_1F_SUM : 0u;
	sum_1d = g_samples_checked ? SAMPLES_1D_SUM : 0u;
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
	case ORDER_SAMPLES_1F_LOW:
		answer(sum_1f & 0xFFu, argument);
		break;
	case ORDER_SAMPLES_1F_HIGH:
		answer(sum_1f >> 8, argument);
		break;
	case ORDER_SAMPLES_1D_LOW:
		answer(sum_1d & 0xFFu, argument);
		break;
	case ORDER_SAMPLES_1D_HIGH:
		answer(sum_1d >> 8, argument);
		break;
	case ORDER_CHECK_SAMPLES:
		native_sound_stop_samples();
		g_checking = true;
		g_check_argument = argument;
		g_checked_at = time + CHECK_TIME;
		return g_checked_at;
	case ORDER_RESET:
		answer(0u, 0u);
		g_samples_checked = false;
		break;
	default:
		break;
	}
	return 0u;
}

void scaffold_sound_reset(uint32_t rate, uint64_t time)
{
	g_answer = g_echo = 0u;
	g_checking = g_samples_checked = false;
	game_sound_order_taken = order_taken;
	game_sound_reset(rate, time);
}

uint8_t scaffold_sound_answer(uint64_t time)
{
	end_check(time);
	game_sound_catch_up(time);
	return g_answer;
}

uint8_t scaffold_sound_echo(uint64_t time)
{
	end_check(time);
	game_sound_catch_up(time);
	return g_echo;
}
