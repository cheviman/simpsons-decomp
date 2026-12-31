/**
 *    Name:        sound_program.c
 *    Description: what the decompiled sound program (src/sound) stands on: its data, its requests, and the functions the
 *                 game has in place of its self test
 *    Version:     0.2.0
 *    Created:     30-12-2026
 *    Modified:    31-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 */
#include "sound_program.h"

#include "game/assets.h"
#include "sound.h"
#include "sound_schedule.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* The sums of good chips, which the arcade's test mode shows */
#define PROGRAM_SUM         0x072Eu
#define SAMPLES_1_SUM       0x93ABu
#define SAMPLES_2_SUM       0xA5A5u
#define SAMPLE_NUMBERS      256u        /* an instrument says its sample by a byte */
#define SAMPLES_CHECK       77332473u   /* how long it took to add the samples up */

static struct
{
	bool asked;
	uint8_t request, argument;
	uint16_t answer, answer_before;
	uint64_t answered;                  /* when it took the place of the one before */
} g_program;

/* ---- the data ---- */

uint8_t track_byte(const uint8_t *place)
{
	sound_takes(SOUND_COST_READ);
	return *place;
}

/* A table's bytes, with each value in the computer's order; with zeros after them up to all the entries it can be asked for.
   NULL: no memory */
static void *in_order(const uint8_t *bytes, uint32_t size, const sound_table *table)
{
	const size_t room = table->entries * table->entry;
	uint8_t *copy = calloc(size > room ? size : room, 1);
	const char *value = table->values;

	for (uint32_t at = 0; copy && at < size; value = value[1] ? value + 1 : table->values)
	{
		const uint32_t width = (uint32_t)(*value - '0');

		for (uint32_t byte = 0; byte < width && at + byte < size; byte++)
			copy[at + (GAME_BIG_ENDIAN ? width - 1u - byte : byte)] = bytes[at + byte];
		at += width;
	}
	return copy;
}

const char *sound_program_load(void)
{
	static struct song loaded[SONGS];
	static struct sample loaded_samples[SAMPLE_NUMBERS];
	static char problem[80];
	uint32_t count;
	const game_sample *given = game_assets_samples(&count);

	for (size_t index = 0; index < sound_table_count; index++)
	{
		const sound_table *table = &sound_tables[index];
		uint32_t size;
		const uint8_t *bytes = game_assets_sound_piece(table->name, &size);

		if (!bytes)
		{
			snprintf(problem, sizeof(problem), "the assets have no %s, of the sound program's data", table->name);
			return problem;
		}
		free((void *)(uintptr_t)*table->data);
		if (!(*table->data = in_order(bytes, size, table)))
			return "no memory for the sound program's data";
	}
	if (count > SAMPLE_NUMBERS)
		return "the assets have more samples than an instrument can say";
	/* (one there is not has no levels) */
	memset(loaded_samples, 0, sizeof(loaded_samples));
	for (uint32_t number = 0; number < count; number++)
	{
		loaded_samples[number].pitch = given[number].pitch;
		loaded_samples[number].kadpcm = given[number].packed;
		loaded_samples[number].levels = given[number].levels;
		loaded_samples[number].count = given[number].count;
	}
	samples_data = loaded_samples;
	for (uint32_t number = 0; number < SONGS; number++)
	{
		const game_song *song = game_assets_song(number);

		if (!song)
		{
			snprintf(problem, sizeof(problem), "the assets have no song %02X", (unsigned)(FIRST_SONG + number));
			return problem;
		}
		loaded[number].data = song->data;
		memcpy(loaded[number].tracks, song->tracks, sizeof(loaded[number].tracks));
	}
	songs_data = loaded;
	return NULL;
}

/* ---- the program at its start ---- */

void sound_program_reset(void)
{
	memset(&g_program, 0, sizeof(g_program));
	memset(&driver, 0, sizeof(driver));
	/* (the registers it keeps the self test's results in) */
	self_test_failures = 0u;
	program_rom_sum = sample_rom_1_sum = sample_rom_2_sum = 0u;
}

/* ---- between the game and the program ---- */

void sound_program_ask(uint8_t request, uint8_t argument)
{
	g_program.asked = true;
	g_program.request = request;
	g_program.argument = argument;
}

void take_request(void)
{
	if (!g_program.asked)
		return;
	g_program.asked = false;
	sound_command();
}

uint16_t sound_request(void)
{
	return (uint16_t)(g_program.argument << 8 | g_program.request);
}

uint8_t sound_request_argument(void)
{
	return g_program.argument;
}

void sound_answer(uint16_t answer)
{
	g_program.answer_before = g_program.answer;
	g_program.answer = answer;
	g_program.answered = sound_now();
}

uint16_t sound_program_answer(uint64_t time)
{
	return time < g_program.answered ? g_program.answer_before : g_program.answer;
}

/* ---- the game's own in place of the program's self test (runtime/sound_replaced.txt) ---- */

/* The reset, which the request FF asks for too: the program's tried its memory, which the game does not need to. It
   takes the time it took, and starts with check_rom */
void sound_reset(void)
{
	sound_answer(0u);
	sound_schedule_restart();
}

/* The program's added its own ROM up, which the game does not have: the sum is that of good chips */
void check_rom(void)
{
	self_test_failures = 0u;
	program_rom_sum = PROGRAM_SUM;
	sound_main();
}

/* The request FE. The program's added the samples' ROMs up, with every voice off: the game's samples are sound files, so
   their sums are those of good chips, once the time it took has gone by */
void check_samples(void)
{
	sampler_reset();
	sample_rom_1_sum = SAMPLES_1_SUM;
	sample_rom_2_sum = SAMPLES_2_SUM;
	sound_takes(SAMPLES_CHECK);
	sound_answer(sound_request());
}
