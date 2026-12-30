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
 *    window resolved: game_assets_program_at). The game reads them by name, the tables and records of src/table.c's
 *    registry, with each element in the computer's byte order (load_tables), or with a pointer to the record or the list
 *    each says the place of (load_pointers); and by the places the program keeps, data_record() and data_list(), of which
 *    those of the window say the bank their data is in (data_record_of): the one the original has chosen there. A byte the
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
#define RECORD_OF_LIST 0x80000000u     /* (kept_record) */
#define NO_DATA       0xFFFFFFFFu     /* the program's place of one that says no more than 6000-7FFF (program_place) */
/* The entries a table of places has as pointers, before its place and from it on, as far as there is data (a byte with its
   sign, doubled, reaches 64 before it) */
#define POINTERS_BEFORE 64u
#define POINTERS_FROM   128u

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
   bank 'of', and NO_DATA where that is DATA_ALWAYS_THERE's */
static uint32_t program_place(uint32_t of, uint32_t place)
{
	if (place >= 0x8000u)
		return FIXED_PLACE + (place - 0x8000u);
	return of == DATA_ALWAYS_THERE ? NO_DATA : of % BANKS * BANK_SIZE + (place - BANK_WINDOW);
}

static const uint8_t *program_byte(uint32_t of, uint32_t place)
{
	const uint32_t at = program_place(of, place);

	return at == NO_DATA ? NULL : game_assets_program_at(at);
}

const uint8_t *program_data(uint32_t place)
{
	return program_byte(DATA_ALWAYS_THERE, place);
}

/* The byte a read starts at: the program stops where there is none */
static const uint8_t *first_byte(uint32_t of, uint32_t place)
{
	const uint8_t *byte = program_byte(of, place);

	if (!byte && program_place(of, place) == NO_DATA)
		stop("the program read data of a bank without saying which, at", place);
	if (!byte)
		stop("the program read its code as data at", program_place(of, place));
	return byte;
}

const uint8_t *data_at(uint32_t place)
{
	place &= 0xFFFFu;
	/* (under MEMORY_DATA: a pointer the program set to its variables) */
	return place < MEMORY_DATA ? memory_byte(place) : first_byte(DATA_ALWAYS_THERE, place);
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
static const uint8_t *new_record(uint32_t of, uint32_t place, uint32_t size)
{
	uint8_t *copy;

#if GAME_BIG_ENDIAN
	{
		const uint8_t *first = first_byte(of, place);
		uint32_t at = 1;

		/* (a word at an odd place: some processors stop at one; a longer record is a packed structure's) */
		if (((uintptr_t)first & 3u) == 0u || size > sizeof(uint32_t))
		{
			while (at < size + RECORD_SLACK && place + at < 0x10000u && program_byte(of, place + at) == first + at)
				at++;
			if (at == size + RECORD_SLACK)
				return first;
		}
	}
#endif
	copy = calloc(1u, (size + RECORD_SLACK + 3u) & ~3u);
	if (!copy)
		stop("no memory for the program's record at", program_place(of, place));
	/* (the record's first byte must be the program's data; the ones after it, where the assets give them, else 0: a
	   pointer the code walks to the end of a table names a record that runs into code, whose fields it does not read;
	   stage 3 at frame 7117 copied one from the end of an enemy's behaviour, 029910-029967, into the code at 029968.
	   And the few bytes past its end: a word the program reads across the record's last byte) */
	copy[RECORD_BYTE(size, 0u)] = *first_byte(of, place);
	for (uint32_t at = 1; at < size + RECORD_SLACK && place + at < 0x10000u; at++)
	{
		const uint8_t *byte = program_byte(of, place + at);

		copy[RECORD_BYTE(size, at)] = byte ? *byte : 0u;
	}
	return copy + RECORD_START;
}

/* The bytes of the record of 'size' at a place of the data 'of', or of the list ('list' RECORD_OF_LIST), kept the first
   time */
static const void *kept_bytes(uint32_t of, uint32_t place, uint32_t size, uint32_t list)
{
	const uint32_t key = list | (program_place(of, place) & 0xFFFFFFu) << 7 | size;
	kept_record *record;

	if (g_record_count * 2u >= g_record_places)
		make_room_for_records();
	record = record_place(g_records, g_record_places, key);
	if (!record->key)
	{
		(void)first_byte(of, place);      /* (it stops where there is no data) */
		record->bytes = list ? data_around(program_place(of, place), size) : new_record(of, place, size);
		if (!record->bytes)
			stop("no memory for the program's list at", program_place(of, place));
		record->key = key;
		g_record_count++;
	}
	return record->bytes;
}

/* A record at a place the program keeps, in the computer's order: the memory's where the program set the pointer there,
   else the program's data, of the bank 'of'; that one's pointer lasts */
const void *data_record_of(uint32_t of, uint32_t place, uint32_t size)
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
			const uint8_t *byte = place + at < MEMORY_DATA ? memory_byte(place + at) : program_byte(of, place + at);

			copy[RECORD_BYTE(size, at)] = byte ? *byte : 0u;
		}
		return copy + RECORD_START;
	}
	return kept_bytes(of, place, size, 0u);
}

const void *data_list_of(uint32_t of, uint32_t place, uint32_t size)
{
	place &= 0xFFFFu;
	if (size > RECORD_MAX || place < MEMORY_DATA)
		stop("the program read a list where it has none, at", place);
	return kept_bytes(of, place, size, RECORD_OF_LIST);
}

const void *data_record(uint32_t place, uint32_t size)
{
	return data_record_of(DATA_ALWAYS_THERE, place, size);
}

const void *data_list(uint32_t place, uint32_t size)
{
	return data_list_of(DATA_ALWAYS_THERE, place, size);
}

/* The program's place of the byte a pointer into its data is at: where it is in its stretch's copy, as the lists' and most
   tables' are, or in its record's, or in its table's own */
static uint32_t pointed_place(const void *pointer)
{
	const uintptr_t at = (uintptr_t)pointer;

	for (uint32_t index = 0; index < g_stretch_count; index++)
	{
		const data_stretch *kept = &g_stretches[index];
		const uintptr_t bytes = (uintptr_t)kept->bytes;

		if (bytes && at >= bytes && at <= bytes + (kept->end - kept->first))
			return kept->first + (uint32_t)(at - bytes);
	}
	for (size_t index = 0; index < game_table_count; index++)
	{
		const game_table *table = &game_tables[index];
		const uintptr_t bytes = (uintptr_t)*table->data;

		if (table->length && at >= bytes && at < bytes + table->length)
			return table->place + (uint32_t)(at - bytes);
	}
	for (uint32_t index = 0; index < g_record_places; index++)
		if (g_records[index].key && g_records[index].bytes == pointer)
			return g_records[index].key >> 7 & 0xFFFFFFu;
	stop("the program kept a pointer that is none of its data's, after", g_stretch_count);
}

/* The place the program knows one of its places by, and the bank it is of */
static uint16_t place_seen(uint32_t place)
{
	return (uint16_t)(place >= FIXED_PLACE ? 0x8000u + (place - FIXED_PLACE) : BANK_WINDOW + place % BANK_SIZE);
}

static uint32_t bank_of(uint32_t place)
{
	return place >= FIXED_PLACE ? DATA_ALWAYS_THERE : place / BANK_SIZE;
}

uint16_t data_place(const void *pointer)
{
	return place_seen(pointed_place(pointer));
}

const void *data_record_at(const void *pointer, uint32_t size)
{
	const uint32_t place = pointed_place(pointer);

	return data_record_of(bank_of(place), place_seen(place), size);
}

const void *data_record_beside(const void *pointer, uint32_t place, uint32_t size)
{
	/* (one that is always there needs none) */
	return data_record_of((place & 0xFFFFu) >= 0x8000u ? DATA_ALWAYS_THERE : bank_of(pointed_place(pointer)), place, size);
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

/* Every table of places: a pointer to what each of its entries is the place of, for as many around its own place as an index
   reaches, NULL where that is no data. NULL, or what failed */
static const char *load_pointers(void)
{
	for (size_t index = 0; index < game_pointer_table_count; index++)
	{
		const game_pointer_table *table = &game_pointer_tables[index];
		const bool always = table->place >= FIXED_PLACE;
		const uint32_t start = always ? FIXED_PLACE : table->place / BANK_SIZE * BANK_SIZE;
		const uint32_t end = always ? GAME_PROGRAM_SIZE : start + BANK_SIZE;
		const void **pointers;

		if (!table->name)
			continue;
		pointers = calloc(POINTERS_BEFORE + POINTERS_FROM, sizeof(*pointers));
		if (!pointers)
			return "no memory for the program's tables of places";
		for (uint32_t entry = 0; entry < POINTERS_BEFORE + POINTERS_FROM; entry++)
		{
			const uint32_t at = table->place + 2u * entry - 2u * POINTERS_BEFORE;
			const uint8_t *high, *low;
			uint32_t place;

			if (at < start || at + 1u >= end || (high = game_assets_program_at(at)) == NULL
				|| (low = game_assets_program_at(at + 1u)) == NULL)
				continue;
			place = (uint32_t)*high << 8 | *low;
			if (place >= MEMORY_DATA && program_byte(table->of, place))
				pointers[entry] = kept_bytes(table->of, place, table->element, table->list ? RECORD_OF_LIST : 0u);
		}
		*table->data = pointers + POINTERS_BEFORE;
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

		if (!problem)
			problem = load_pointers();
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
