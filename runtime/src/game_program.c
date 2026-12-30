/**
 *    Name:        game_program.c
 *    Description: the decompiled game (src/, tools/decompile.py) as the runtime runs it: its start, its frames, and its
 *                 data, from the assets, by name and by the places it keeps
 *    Version:     0.2.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    Nothing the game does takes time: a frame comes where the game finds nothing to do until the next one, and says so
 *    (next_frame). The runtime makes the frame there (runtime/src/game.c) and runs the game's two routines of it: the
 *    one that follows the sprites' taking, and, once the game has asked for it (start_frames), the frame's. They
 *    interrupt nothing, but the game keeps a few values from one routine for another (game_context), which each of the
 *    two finds and leaves as they were.
 *
 *    The program's data is its assets' (game/assets.h), and the game builds no image of the ROM's regions: the assets
 *    keep the program's data as its pieces, by the place the program knows each by (its region's offset, a bank's
 *    window resolved: game_assets_program_at). The game reads them through the bank it chose, as the original does: by
 *    name, the tables of src/table.c's registry, each copied once from the pieces around its place with each element in
 *    the computer's byte order (load_tables); by the places the program keeps, data_at() and data_record(). A byte the
 *    assets give nothing at, which only the original's code holds, stops the program.
 */
#include "game/support.h"

#include "game/assets.h"
#include "game/data.h"
#include "game/game.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FIXED_PLACE   (GAME_PROGRAM_SIZE - 0x8000u)      /* the program that is always at 8000-FFFF */
#define BANK_SIZE     0x2000u                           /* a bank's, seen at 6000-7FFF */
#define BANKS         0x40u
#define RECORD_COPIES 32
#define RECORD_SLACK  4u        /* the bytes past a record a read through it may reach (data_record) */
#define RECORD_MAX    64u

static uint32_t g_bank;
static bool g_frames_started;
static bool g_tables_loaded;

/* ---- what the last code to run was (tools/decompile.py --trace): shown when the program stops ---- */
/* With SIMPSONS_TRACE=FILE and SIMPSONS_TRACE_FRAMES=FIRST-LAST in the environment, a traced build also writes every
   function and block those frames run, in order ("FRAME F|B PLACE"), to compare with kref --order (a development
   aid) */

#define TRACE_SIZE 48
static uint32_t traced[TRACE_SIZE];
static unsigned traced_count;
static FILE *trace_file;
static unsigned long long trace_first, trace_last;
static bool trace_opened;

static void trace_to_file(char kind, uint32_t place)
{
	if (!trace_opened)
	{
		const char *path = getenv("SIMPSONS_TRACE"), *frames = getenv("SIMPSONS_TRACE_FRAMES");

		trace_opened = true;
		if (path && frames && sscanf(frames, "%llu-%llu", &trace_first, &trace_last) == 2)
			trace_file = fopen(path, "w");
	}
	if (trace_file && game_frame_number() >= trace_first && game_frame_number() <= trace_last)
		fprintf(trace_file, "%llu %c %06X\n", (unsigned long long)game_frame_number(), kind, (unsigned)place);
}

void game_trace(uint32_t place)
{
	traced[traced_count++ % TRACE_SIZE] = place;
	trace_to_file('F', place);
}

void game_trace_block(uint32_t place)
{
	traced[traced_count++ % TRACE_SIZE] = place | 0x80000000u;
	trace_to_file('B', place);
}

static void show_trace(void)
{
	if (!traced_count)
		return;
	fprintf(stderr, "the last functions (F) and blocks (B) that ran:");
	for (unsigned index = traced_count > TRACE_SIZE ? traced_count - TRACE_SIZE : 0; index < traced_count; index++)
		fprintf(stderr, " %c%06X", traced[index % TRACE_SIZE] & 0x80000000u ? 'B' : 'F',
			(unsigned)traced[index % TRACE_SIZE] & 0xFFFFFFu);
	fprintf(stderr, "\n");
}

static GAME_NORETURN void stop(const char *what, uint32_t value)
{
	show_trace();
	fprintf(stderr, "The game stopped: %s %06X (frame %llu)\n", what, (unsigned)value,
		(unsigned long long)game_frame_number());
	exit(3);
}

/* ---- the program's data ---- */

void select_data_bank(uint32_t bank)
{
	g_bank = bank % BANKS;
}

uint32_t selected_data_bank(void)
{
	return g_bank;
}

/* The program's place (its region's offset) of a place of the game's from MEMORY_DATA on */
static uint32_t program_place(uint32_t place)
{
	return place >= 0x8000u ? FIXED_PLACE + (place - 0x8000u) : g_bank * BANK_SIZE + (place - BANK_WINDOW);
}

const uint8_t *program_data(uint32_t place)
{
	return game_assets_program_at(program_place(place));
}

const uint8_t *data_at(uint32_t place)
{
	const uint8_t *byte;

	place &= 0xFFFFu;
	if (place < MEMORY_DATA)
		return memory_byte(place);    /* (a pointer the program set to its variables) */
	if ((byte = program_data(place)) == NULL)
		stop("the program read its code as data at", program_place(place));
	return byte;
}

/* Where the byte 'at' of a record of 'size' bytes is in its copy: a big-endian computer has them in the program's
   order, a little-endian one the other way round, as the memory's structures; the bytes after the record's end follow
   its last */
#if GAME_BIG_ENDIAN
#define RECORD_BYTE(size, at)  (at)
#define RECORD_START           0u
#else
#define RECORD_BYTE(size, at)  ((size) + RECORD_SLACK - 1u - (at))
#define RECORD_START           RECORD_SLACK
#endif

/* A record of the program's data, in the computer's order: from the memory where the program set the pointer there, else
   into one of a few copies (a record is read where the C names it: no pointer to one outlives its expression) */
const void *data_record(uint32_t place, uint32_t size)
{
	/* (the C reads a copy as words too: each starts at a multiple of 4) */
	static GAME_ALIGN4 uint8_t copies[RECORD_COPIES][RECORD_MAX + RECORD_SLACK];
	static unsigned next;
	uint8_t *copy;

	place &= 0xFFFFu;
	copy = copies[next++ % RECORD_COPIES];
	if (place + size <= MEMORY_DATA)
	{
		const void *record = memory_at(place, size);

		/* (a word at an odd place of the memory: some processors stop at one; a longer record is a packed structure's) */
		return ((uintptr_t)record & 3u) == 0u || size > sizeof(uint32_t) ? record : memcpy(copy, record, size);
	}
	if (size > RECORD_MAX)
		stop("the program read a record too long at", place);
	/* (the record's first byte must be the program's data; the ones after it, where the assets give them, else 0: a
	   pointer the code walks to the end of a table names a record that runs into code, whose fields it does not read;
	   stage 3 at frame 7117 copied one from the end of an enemy's behaviour, 029910-029967, into the code at 029968.
	   And the few bytes past its end: a word the program reads across the record's last byte) */
	copy[RECORD_BYTE(size, 0u)] = *data_at(place);
	for (uint32_t at = 1; at < size + RECORD_SLACK; at++)
	{
		const uint32_t there = (place + at) & 0xFFFFu;
		const uint8_t *byte = there < MEMORY_DATA ? memory_byte(there) : program_data(there);

		copy[RECORD_BYTE(size, at)] = byte ? *byte : 0u;
	}
	return copy + RECORD_START;
}

/* How far before its place a table can be read: the program adds a byte with its sign, so a table the C reads by
   such an index (NAME[(int8_t)a]) reaches back up to 128 bytes */
#define TABLE_BEFORE 0x80u

/* Every table of the registry: a copy of the data around its place, as far as the assets give bytes there (in its
   bank, or the fixed program): from its place on, and up to TABLE_BEFORE bytes before it in whole elements, each
   element in the computer's byte order. The table's pointer is its place in the copy. NULL, or what failed */
static const char *load_tables(void)
{
	static char problem[160];

	for (size_t index = 0; index < game_table_count; index++)
	{
		const game_table *table = &game_tables[index];
		const uint32_t start = table->place >= FIXED_PLACE ? FIXED_PLACE : table->place / BANK_SIZE * BANK_SIZE;
		const uint32_t end = table->place >= FIXED_PLACE ? GAME_PROGRAM_SIZE : start + BANK_SIZE;
		uint32_t length = 0, before = 0;
		uint8_t *copy;

		if (!table->name)
			continue;
		while (table->place + length < end && game_assets_program_at(table->place + length))
			length++;
		if (!length)
		{
			snprintf(problem, sizeof(problem), "the program's table %s is in no asset", table->name);
			return problem;
		}
		while (before < TABLE_BEFORE && table->place - before > start && game_assets_program_at(table->place - before - 1u))
			before++;
		before -= before % table->element;
		copy = malloc(before + length + 4u);
		if (!copy)
		{
			snprintf(problem, sizeof(problem), "no memory for the program's table %s", table->name);
			return problem;
		}
		memset(copy, 0, before + length + 4u);
		for (uint32_t offset = 0; offset < before + length; offset++)
			copy[offset] = *game_assets_program_at(table->place - before + offset);
#if !GAME_BIG_ENDIAN
		/* (the program's order to the computer's: each element's bytes the other way round) */
		if (table->element > 1)
			for (uint32_t first = 0; first + table->element <= before + length; first += table->element)
				for (uint32_t low = first, high = first + table->element - 1u; low < high; low++, high--)
				{
					const uint8_t byte = copy[low];

					copy[low] = copy[high];
					copy[high] = byte;
				}
#endif
		*table->data = copy + before;
	}
	return NULL;
}

/* ---- what stops the program ---- */

void invalid_jump(uint32_t address)
{
	stop("a jump to an address no case of its switch has:", address & 0xFFFFu);
}

void lost_stack(uint32_t place)
{
	stop("a function the C cannot follow the stack of ran, at", place);
}

void illegal_opcode(uint32_t opcode)
{
	(void)opcode;
}

/* ---- the run ---- */

/* One of the frame's two routines, with what the game keeps from one routine for a later one put back after it */
#define MAX_CONTEXT 8

static void run_routine(void (*routine)(void))
{
	uint16_t kept[MAX_CONTEXT];

	if (game_context_count > MAX_CONTEXT)
		stop("the program keeps more values than the runtime does:", (uint32_t)game_context_count);
	for (size_t index = 0; index < game_context_count; index++)
		kept[index] = *game_context[index];
	routine();
	for (size_t index = 0; index < game_context_count; index++)
		*game_context[index] = kept[index];
}

void next_frame(void)
{
	game_make_frame();
	run_routine(game_sprites_taken);
	cabinet_spend(CABINET_LOOK_TIME);
	if (g_frames_started)
		run_routine(game_frame_routine);
}

void start_frames(void)
{
	g_frames_started = true;
}

void stop_frames(void)
{
	g_frames_started = false;
}

const char *game_program_reset(void)
{
	if (!g_tables_loaded)
	{
		const char *problem = load_tables();

		if (problem)
			return problem;
		g_tables_loaded = true;
	}
	g_bank = 0;
	g_frames_started = false;
	return NULL;
}

void game_run(void)
{
	game_entry();
	stop("the program came to its end after", 0);
}
