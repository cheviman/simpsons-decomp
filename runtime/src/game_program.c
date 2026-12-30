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
 *    interrupt nothing.
 *
 *    The program's data is its assets' (game/assets.h), and the game builds no image of the ROM's regions: the assets
 *    keep the program's data as its pieces, by the place the program knows each by (its region's offset, a bank's
 *    window resolved: game_assets_program_at). The game reads them through the bank it chose, as the original does: by
 *    name, the tables and records of src/table.c's registry, with each element in the computer's byte order
 *    (load_tables); by the places the program keeps, data_at() and data_record(). A byte the assets give nothing at,
 *    which only the original's code holds, stops the program.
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
#define RECORD_OF_LIST 0x80000000u     /* (kept_record) */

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

/* The program's place (its region's offset) of a place of the game's from MEMORY_DATA on: at 6000-7FFF, of the data of the
   bank the game says */
static uint32_t program_place(uint32_t place)
{
	return place >= 0x8000u ? FIXED_PLACE + (place - 0x8000u) : game_data_bank() % BANKS * BANK_SIZE + (place - BANK_WINDOW);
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

/* 'length' bytes of the program's data from 'first' on, each element's in the computer's order, and the bytes to the end of
   the element after them, 0; NULL: no memory */
static const uint8_t *in_elements(uint32_t first, uint32_t length, uint32_t element)
{
	const uint32_t whole = (length + element - 1u) / element * element + element;
	uint8_t *copy = calloc(1u, whole + RECORD_SLACK);

	if (!copy)
		return NULL;
	for (uint32_t offset = 0; offset < length; offset++)
		copy[offset] = *game_assets_program_at(first + offset);
#if !GAME_BIG_ENDIAN
	/* (the program's order to the computer's: each element's bytes the other way round) */
	if (element > 1)
		for (uint32_t start = 0; start < whole; start += element)
			for (uint32_t low = start, high = start + element - 1u; low < high; low++, high--)
			{
				const uint8_t byte = copy[low];

				copy[low] = copy[high];
				copy[high] = byte;
			}
#endif
	return copy;
}

/* A stretch of the program's data: from 'first' to 'end' (places) the assets give every byte, in the same bank or in the
   program that is always there. 'element' 0: the stretch alone; else its bytes in elements of so many from 'first' on, for
   all the tables and lists of it whose elements fall alike */
typedef struct
{
	uint32_t first, end, element;
	const uint8_t *bytes;
} data_stretch;

static data_stretch *g_stretches;
static uint32_t g_stretch_places, g_stretch_count;

static const data_stretch *keep_stretch(uint32_t first, uint32_t end, uint32_t element, const uint8_t *bytes)
{
	if (g_stretch_count == g_stretch_places)
	{
		const uint32_t places = g_stretch_places ? g_stretch_places * 2u : 128u;
		data_stretch *stretches = realloc(g_stretches, places * sizeof(data_stretch));

		if (!stretches)
			return NULL;
		g_stretches = stretches;
		g_stretch_places = places;
	}
	g_stretches[g_stretch_count].first = first;
	g_stretches[g_stretch_count].end = end;
	g_stretches[g_stretch_count].element = element;
	g_stretches[g_stretch_count].bytes = bytes;
	return &g_stretches[g_stretch_count++];
}

/* The program's data at a place the assets have, in elements of 'element' bytes that go on, both ways, as far as the
   assets give bytes; NULL: no memory */
static const uint8_t *data_around(uint32_t place, uint32_t element)
{
	const uint32_t start = place >= FIXED_PLACE ? FIXED_PLACE : place / BANK_SIZE * BANK_SIZE;
	const uint32_t stop_at = place >= FIXED_PLACE ? GAME_PROGRAM_SIZE : start + BANK_SIZE;
	uint32_t first = place, end = place;
	const uint8_t *bytes;
	bool known = false;

	for (uint32_t index = 0; index < g_stretch_count; index++)
	{
		const data_stretch *kept = &g_stretches[index];

		if (place < kept->first || place >= kept->end)
			continue;
		if (kept->element == element && (place - kept->first) % element == 0u)
			return kept->bytes + (place - kept->first);
		if (!kept->element)
		{
			first = kept->first;
			end = kept->end;
			known = true;
		}
	}
	if (!known)
	{
		while (end < stop_at && game_assets_program_at(end))
			end++;
		while (first > start && game_assets_program_at(first - 1u))
			first--;
		if (!keep_stretch(first, end, 0u, NULL))
			return NULL;
	}
	first += (place - first) % element;
	bytes = in_elements(first, end - first, element);
	if (!bytes || !keep_stretch(first, end, element, bytes))
		return NULL;
	return bytes + (place - first);
}

/* The record of the program's data at a place the assets have it: its key (the place and the size, and RECORD_OF_LIST where
   others follow it), and its bytes in the computer's order, which stay where they are: the C keeps pointers to them */
typedef struct
{
	uint32_t key;
	const uint8_t *bytes;
} kept_record;

static kept_record *g_records;        /* by their key, open addressing; 0: none */
static uint32_t g_record_places, g_record_count;

static kept_record *record_place(kept_record *records, uint32_t places, uint32_t key)
{
	uint32_t index = (key * 0x9E3779B1u) & (places - 1u);

	while (records[index].key && records[index].key != key)
		index = (index + 1u) & (places - 1u);
	return &records[index];
}

static void make_room_for_records(void)
{
	const uint32_t places = g_record_places ? g_record_places * 2u : 1024u;
	kept_record *records = calloc(places, sizeof(kept_record));

	if (!records)
		stop("no memory for the program's records:", places);
	for (uint32_t index = 0; index < g_record_places; index++)
		if (g_records[index].key)
			*record_place(records, places, g_records[index].key) = g_records[index];
	free(g_records);
	g_records = records;
	g_record_places = places;
}

/* The bytes of a record from MEMORY_DATA on, for the first time: the assets' own where they are as the computer reads
   them, else a copy */
static const uint8_t *new_record(uint32_t place, uint32_t size)
{
	uint8_t *copy;

#if GAME_BIG_ENDIAN
	{
		const uint8_t *first = data_at(place);
		uint32_t at = 1;

		/* (a word at an odd place: some processors stop at one; a longer record is a packed structure's) */
		if (((uintptr_t)first & 3u) == 0u || size > sizeof(uint32_t))
		{
			while (at < size + RECORD_SLACK && place + at < 0x10000u && program_data(place + at) == first + at)
				at++;
			if (at == size + RECORD_SLACK)
				return first;
		}
	}
#endif
	copy = calloc(1u, (size + RECORD_SLACK + 3u) & ~3u);
	if (!copy)
		stop("no memory for the program's record at", program_place(place));
	/* (the record's first byte must be the program's data; the ones after it, where the assets give them, else 0: a
	   pointer the code walks to the end of a table names a record that runs into code, whose fields it does not read;
	   stage 3 at frame 7117 copied one from the end of an enemy's behaviour, 029910-029967, into the code at 029968.
	   And the few bytes past its end: a word the program reads across the record's last byte) */
	copy[RECORD_BYTE(size, 0u)] = *data_at(place);
	for (uint32_t at = 1; at < size + RECORD_SLACK && place + at < 0x10000u; at++)
	{
		const uint8_t *byte = program_data(place + at);

		copy[RECORD_BYTE(size, at)] = byte ? *byte : 0u;
	}
	return copy + RECORD_START;
}

/* The record of a key, made the first time */
static const kept_record *kept_record_at(uint32_t place, uint32_t key)
{
	const uint32_t size = key & 0x7Fu;
	kept_record *record;

	if (g_record_count * 2u >= g_record_places)
		make_room_for_records();
	record = record_place(g_records, g_record_places, key);
	if (!record->key)
	{
		if (key & RECORD_OF_LIST)
		{
			(void)data_at(place);      /* (it stops where there is no data) */
			record->bytes = data_around(program_place(place), size);
			if (!record->bytes)
				stop("no memory for the program's list at", program_place(place));
		}
		else
			record->bytes = new_record(place, size);
		record->key = key;
		g_record_count++;
	}
	return record;
}

/* A record at a place the program keeps, in the computer's order: the memory's where the program set the pointer there,
   else the program's data, through the bank the game chose; that one's pointer lasts */
const void *data_record(uint32_t place, uint32_t size)
{
	place &= 0xFFFFu;
	if (size > RECORD_MAX)
		stop("the program read a record too long at", place);
	if (place < MEMORY_DATA)
	{
		/* (the C reads a copy as words too: each starts at a multiple of 4) */
		static GAME_ALIGN4 uint8_t copies[RECORD_COPIES][RECORD_MAX + RECORD_SLACK];
		static unsigned next;
		uint8_t *copy = copies[next++ % RECORD_COPIES];

		if (place + size <= MEMORY_DATA)
		{
			const void *bytes = memory_at(place, size);

			/* (a word at an odd place of the memory: some processors stop at one; a longer record is a packed
			   structure's) */
			return ((uintptr_t)bytes & 3u) == 0u || size > sizeof(uint32_t) ? bytes : memcpy(copy, bytes, size);
		}
		/* (one that goes from the memory into the program's data) */
		memset(copy, 0, sizeof(copies[0]));
		for (uint32_t at = 0; at < size + RECORD_SLACK; at++)
		{
			const uint8_t *byte = place + at < MEMORY_DATA ? memory_byte(place + at) : program_data(place + at);

			copy[RECORD_BYTE(size, at)] = byte ? *byte : 0u;
		}
		return copy + RECORD_START;
	}
	return kept_record_at(place, program_place(place) << 7 | size)->bytes;
}

const void *data_list(uint32_t place, uint32_t size)
{
	place &= 0xFFFFu;
	if (size > RECORD_MAX || place < MEMORY_DATA)
		stop("the program read a list where it has none, at", place);
	return kept_record_at(place, RECORD_OF_LIST | program_place(place) << 7 | size)->bytes;
}

/* The pointers of the lists are all into a stretch's copy: where one is in its stretch is its place */
uint16_t data_place(const void *pointer)
{
	const uintptr_t at = (uintptr_t)pointer;

	for (uint32_t index = 0; index < g_stretch_count; index++)
	{
		const data_stretch *kept = &g_stretches[index];
		const uintptr_t bytes = (uintptr_t)kept->bytes;

		if (bytes && at >= bytes && at <= bytes + (kept->end - kept->first))
		{
			const uint32_t place = kept->first + (uint32_t)(at - bytes);

			return (uint16_t)(place >= FIXED_PLACE ? 0x8000u + (place - FIXED_PLACE) : BANK_WINDOW + place % BANK_SIZE);
		}
	}
	stop("the program kept a pointer that is none of its data's, after", g_stretch_count);
}

/* Every table of the registry: its pointer, to its place in the data around it (data_around: the program adds a byte with
   its sign, so a table the C reads by such an index, NAME[(int8_t)a], reaches back before its place too), or to its own
   'length' bytes. NULL, or what failed */
static const char *load_tables(void)
{
	static char problem[160];

	for (size_t index = 0; index < game_table_count; index++)
	{
		const game_table *table = &game_tables[index];
		uint32_t length = 0;

		if (!table->name)
			continue;
		while (length < (table->length ? table->length : table->element) && game_assets_program_at(table->place + length))
			length++;
		if (length < (table->length ? table->length : table->element))
		{
			snprintf(problem, sizeof(problem), "the program's table %s is in no asset", table->name);
			return problem;
		}
		*table->data = table->length ? in_elements(table->place, length, table->element)
			: data_around(table->place, table->element);
		if (!*table->data)
		{
			snprintf(problem, sizeof(problem), "no memory for the program's table %s", table->name);
			return problem;
		}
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
		const char *problem = load_tables();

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
	stop("the program came to its end after", 0);
}
