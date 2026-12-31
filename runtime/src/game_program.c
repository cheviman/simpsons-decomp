/**
 *    Name:        game_program.c
 *    Description: the decompiled game (src/, tools/decompile.py) as the runtime runs it: its start and its frames
 *    Version:     0.2.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    Nothing the game does takes time: a frame comes where the game finds nothing to do until the next one, and says so
 *    (next_frame). The runtime makes the frame there (runtime/src/game.c) and runs the game's two routines of it: the
 *    one that follows the sprites' taking, and, once the game has asked for it (start_frames), the frame's. They
 *    interrupt nothing.
 *
 *    Its data is the assets', which the loader makes the tables and records of its C of (program_data.c).
 */
#include "game/support.h"

#include "game/game.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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

GAME_NORETURN void game_stop(const char *what, uint32_t value)
{
	show_trace();
	fprintf(stderr, "The game stopped: %s %06X (frame %llu)\n", what, (unsigned)value,
		(unsigned long long)game_frame_number());
	exit(3);
}

/* ---- what stops the program ---- */

void invalid_jump(uint32_t address)
{
	game_stop("a jump to an address no case of its switch has:", address & 0xFFFFu);
}

void lost_stack(uint32_t place)
{
	game_stop("a function the C cannot follow the stack of ran, at", place);
}

void illegal_opcode(uint32_t opcode)
{
	(void)opcode;
}

/* ---- the run ---- */

void next_frame(void)
{
	game_make_frame();
	game_sprites_taken();
	cabinet_spend(CABINET_LOOK_TIME);
	if (g_frames_started)
		game_frame_routine();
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
		const char *problem = game_data_load();

		if (problem)
			return problem;
		g_tables_loaded = true;
	}
	g_frames_started = false;
	return NULL;
}

void game_run(void)
{
	game_entry();
	game_stop("the program came to its end after", 0);
}
