/**
 *    Name:        sound_schedule.c
 *    Description: when the sound program runs: its passes, and how long each one takes
 *    Version:     0.1.0
 *    Created:     30-12-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The program is a loop: a pass (sound_main_loop) moves every voice on and takes the request that waits, some 500 times a
 *    second. On the arcade a pass waited for a timer it started again as it began: 7168 clocks, on steps of 1024, 2.0024 ms
 *    when it had time to spare. One with much to play ended after the timer had, and the next began late: the songs' tempo
 *    is made of both, up to 6% slower than the timer alone. Here nothing waits: each pass says how long it would have
 *    taken (sound_takes), and that is when the next one is. A pass is run at one go, and a voice it starts on the way is
 *    heard where the pass would have been by then (sound_ahead).
 */
#include "sound_schedule.h"

#include "sound.h"

#include <stdbool.h>

#define SOUND_VOICES        12u         /* the synthesizer's 8 and the sampler's 4 */

#define TIMER_STEP          1024u
#define TIMER_STEPS         6u          /* the whole ones it counts, after the one it is started in */
#define TIMER_START         430u        /* into the pass, when it is started again */
#define PASS_WORK           3320u       /* a pass that plays nothing */
#define VOICE_WORK          135u        /* and each voice with a sound to move on */
#define SELF_TEST           7644442u    /* from the reset to the first pass: the arcade tried its memories first */

static struct
{
	uint64_t begins;        /* the next pass: when it begins */
	uint32_t work;          /* how long the one that runs has taken */
	uint32_t besides;       /* and what it takes over that */
	uint64_t run;           /* the time the passes have been run up to */
	bool resets;            /* it is not a pass: the program starts */
} g_schedule;

void sound_takes(uint32_t clocks)
{
	g_schedule.work += clocks;
}

void sound_takes_besides(uint32_t clocks)
{
	g_schedule.besides += clocks;
}

uint64_t sound_now(void)
{
	return g_schedule.begins + g_schedule.work;
}

uint64_t sound_ahead(void)
{
	return sound_now() - g_schedule.run;
}

void sound_schedule_reset(uint64_t time)
{
	g_schedule.run = time;
	g_schedule.begins = time + SELF_TEST;
	g_schedule.work = 0;
	g_schedule.resets = true;
}

void sound_schedule_restart(void)
{
	g_schedule.resets = true;
}

/* What moving the voices on takes, whatever they play */
static uint32_t voices_work(void)
{
	uint32_t work = 0;

	for (uint32_t voice = 0; voice < SOUND_VOICES; voice++)
		if (driver.channels[voice].sound != 0)
			work += VOICE_WORK;
	return work;
}

/* The pass that has just run took what it took: when the next one begins */
static void next_pass(void)
{
	const uint64_t started = g_schedule.begins + TIMER_START;
	const uint64_t timer = ((started + TIMER_STEP - 1u) / TIMER_STEP + TIMER_STEPS) * TIMER_STEP;
	const uint64_t ends = sound_now() + g_schedule.besides;

	g_schedule.begins = timer > ends ? timer : ends;
}

static void one_pass(void)
{
	if (g_schedule.resets)
	{
		g_schedule.resets = false;
		check_rom();
	}
	g_schedule.work = PASS_WORK + voices_work();
	g_schedule.besides = 0;
	sound_main_loop();
	if (g_schedule.resets)
		sound_schedule_reset(sound_now());
	else
		next_pass();
}

void sound_schedule_run(uint64_t until)
{
	/* (a pass is run whole when it would be about to end: what it does is spread over it, and the request comes in last) */
	while (g_schedule.begins + PASS_WORK < until)
		one_pass();
	g_schedule.run = until;
}
