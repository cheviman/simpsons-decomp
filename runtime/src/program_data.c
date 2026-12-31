/**
 *    Name:        program_data.c
 *    Description: the game's data from its assets: every table by its name, as records of its type, with a pointer wherever one
 *                 leads to another (game/program_data.h)
 *    Version:     0.1.0
 *    Created:     30-12-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The assets come as stretches: pieces one after another, and where in them there is a link and what it leads to
 *    (game/assets.h). What the C reads as records of a kind is a view: an array of the C's records, of the assets' from one
 *    place of a stretch to another. The loader first finds what is asked for: a table asks for its piece as records of its
 *    kind, a link in one of them for the piece it leads to, from there to its end, and so on until nothing new is asked for.
 *    Then it makes the views, one for what is asked of the same kind and touches, and in each the pointers to the others.
 *    A view has some of what comes before and after what was asked, so that what the original reads past the end of a list
 *    is there too. Bytes need no view: they are the assets' own.
 */
#include "game/program_data.h"

#include "game/assets.h"
#include "game/game_stop.h"
#include "game/host.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* The bytes of the assets a view has before what was asked for and after its piece's end: an index of a byte with its sign
   goes 128 words back, one without it 256 on */
#define VIEW_BEFORE 0x100u
#define VIEW_AFTER  0x200u

typedef struct
{
	uint32_t stretch, first, end;           /* its first record's place in the stretch, and where its last one ends */
	uint32_t followed_first, followed_end;  /* those whose links have been asked for */
	uint8_t *records;
} view;

/* The views of a kind: in the order they were asked for, and once they are made in the order of the stretches */
typedef struct
{
	view *views;
	uint32_t count, places;
} views_of;

static const game_data_stretch *g_stretches;
static size_t g_stretch_count;
static views_of *g_views;                   /* by kind */
static uint16_t *g_same;                    /* a kind's views are those of this one: the first of its bytes, with no parts either */
static bool g_no_memory;

/* ---- what is asked for ---- */

/* The end of the piece of a stretch a place is in */
static uint32_t piece_end(const game_data_stretch *stretch, uint32_t at)
{
	uint32_t low = 0, high = stretch->piece_count;

	while (low < high)
	{
		const uint32_t middle = (low + high) / 2u;

		if (stretch->ends[middle] <= at)
			low = middle + 1u;
		else
			high = middle;
	}
	return low < stretch->piece_count ? stretch->ends[low] : stretch->size;
}

/* Asks for a piece from a place on as records of a kind: a view of its own, or one there is, made longer */
static void ask(uint32_t stretch, uint32_t at, uint16_t kind)
{
	const uint32_t bytes = game_records[kind].bytes, phase = at % bytes;
	views_of *all = &g_views[g_same[kind]];
	uint32_t first, end;

	if (bytes == 1u || at > g_stretches[stretch].size + GAME_DATA_SLACK)
		return;
	first = at < VIEW_BEFORE ? phase : at - VIEW_BEFORE / bytes * bytes;
	end = piece_end(&g_stretches[stretch], at) + VIEW_AFTER;
	if (end > g_stretches[stretch].size + GAME_DATA_SLACK)
		end = g_stretches[stretch].size + GAME_DATA_SLACK;
	end = first + (end - first + bytes - 1u) / bytes * bytes;
	for (uint32_t index = 0; index < all->count; index++)
	{
		view *asked = &all->views[index];

		if (asked->stretch == stretch && asked->first % bytes == phase && first <= asked->end && end >= asked->first)
		{
			if (first < asked->first)
				asked->first = first;
			if (end > asked->end)
				asked->end = end;
			return;
		}
	}
	if (all->count == all->places)
	{
		const uint32_t places = all->places ? all->places * 2u : 8u;
		view *grown = realloc(all->views, places * sizeof(view));

		if (!grown)
		{
			g_no_memory = true;
			return;
		}
		all->views = grown;
		all->places = places;
	}
	all->views[all->count].stretch = stretch;
	all->views[all->count].first = first;
	all->views[all->count].end = end;
	all->views[all->count].followed_first = first;
	all->views[all->count].followed_end = first;
	all->views[all->count].records = NULL;
	all->count++;
}

/* The first link of a stretch from a place on */
static uint32_t first_link(const game_data_stretch *stretch, uint32_t at)
{
	uint32_t low = 0, high = stretch->link_count;

	while (low < high)
	{
		const uint32_t middle = (low + high) / 2u;

		if (stretch->links[middle].at < at)
			low = middle + 1u;
		else
			high = middle;
	}
	return low;
}

/* The link two bytes of a record are, the links of the record going from 'link' on; NULL: they are none */
static const game_data_link *link_at(const game_data_stretch *stretch, uint32_t link, uint32_t at)
{
	for (; link < stretch->link_count && stretch->links[link].at <= at; link++)
		if (stretch->links[link].at == at)
			return &stretch->links[link];
	return NULL;
}

/* What the links of the records of a kind from a place of a stretch to another lead to */
static void ask_for_links(uint32_t of, uint32_t first, uint32_t end, uint16_t kind)
{
	const game_record *record = &game_records[kind];
	const game_data_stretch *stretch = &g_stretches[of];
	uint32_t link = first_link(stretch, first);

	for (uint32_t start = first; start < end; start += record->bytes)
	{
		while (link < stretch->link_count && stretch->links[link].at < start)
			link++;
		for (uint32_t number = 0; number < record->part_count; number++)
		{
			const game_record_part *part = &record->parts[number];
			const game_data_link *found;

			if (part->bytes == DATA_BESIDE_IT)
				ask(of, (uint32_t)((int32_t)start + part->past), part->leads_to);
			else if (part->bytes == DATA_LINK && (stretch->bytes[start] & part->mask) == part->value
				&& (found = link_at(stretch, link, start + part->at)) != NULL)
				ask(found->stretch, (uint32_t)((int32_t)found->to + part->past), part->leads_to);
		}
	}
}

/* ---- the views ---- */

static int by_stretch(const void *first, const void *second)
{
	const view *a = first, *b = second;

	if (a->stretch != b->stretch)
		return a->stretch < b->stretch ? -1 : 1;
	return a->first < b->first ? -1 : a->first > b->first;
}

/* The views of a kind that touch, with their records at the same places, are one */
static void join_views(uint16_t kind)
{
	const game_record *record = &game_records[kind];
	views_of *all = &g_views[kind];
	uint32_t kept = 0;

	qsort(all->views, all->count, sizeof(view), by_stretch);
	for (uint32_t index = 0; index < all->count; index++)
	{
		const view one = all->views[index];
		uint32_t before = kept;

		while (before > 0 && all->views[before - 1u].stretch == one.stretch
			&& (one.first - all->views[before - 1u].first) % record->bytes)
			before--;
		if (before > 0 && all->views[before - 1u].stretch == one.stretch && all->views[before - 1u].end >= one.first)
		{
			if (all->views[before - 1u].end < one.end)
				all->views[before - 1u].end = one.end;
		}
		else
			all->views[kept++] = one;
	}
	all->count = kept;
	for (uint32_t index = 0; index < kept && !g_no_memory; index++)
	{
		view *made = &all->views[index];

		made->records = calloc((made->end - made->first) / record->bytes, record->size);
		g_no_memory = !made->records;
	}
}

/* What is at a place of a stretch, as records of a kind */
static const void *data_as(uint32_t stretch, uint32_t at, uint16_t kind)
{
	const game_record *record = &game_records[kind];
	const views_of *all = &g_views[g_same[kind]];

	if (record->bytes == 1u)                /* (up to the bytes there are before the stretch and after it) */
		return (uint32_t)(at + GAME_DATA_SLACK) <= g_stretches[stretch].size + 2u * GAME_DATA_SLACK
			? g_stretches[stretch].bytes + (int32_t)at : NULL;
	for (uint32_t index = 0; index < all->count; index++)
	{
		const view *made = &all->views[index];

		if (made->stretch == stretch && at >= made->first && at < made->end && (at - made->first) % record->bytes == 0u)
			return made->records + (size_t)((at - made->first) / record->bytes) * record->size;
	}
	return NULL;                            /* (nothing of a view is one that nobody asked for) */
}

/* Bytes of the assets as the C has them, in the computer's order: a little-endian one has them from the last */
static void put_bytes(uint8_t *to, const uint8_t *bytes, uint32_t count, uint32_t there)
{
	for (uint32_t at = 0; at < count && at < there; at++)
#if GAME_BIG_ENDIAN
		to[at] = bytes[at];
#else
		to[count - 1u - at] = bytes[at];
#endif
}

static void make_records(const view *made, uint16_t kind)
{
	const game_record *record = &game_records[kind];
	const game_data_stretch *stretch = &g_stretches[made->stretch];
	uint32_t link = first_link(stretch, made->first);
	uint8_t *to = made->records;

	for (uint32_t start = made->first; start < made->end; start += record->bytes, to += record->size)
	{
		const uint8_t *bytes = stretch->bytes + start;
		const uint32_t there = stretch->size + GAME_DATA_SLACK - start;      /* the bytes there are from here on */

		if (!record->parts)
		{
			put_bytes(to, bytes, record->bytes, there);
			continue;
		}
		while (link < stretch->link_count && stretch->links[link].at < start)
			link++;
		for (uint32_t number = 0; number < record->part_count; number++)
		{
			const game_record_part *part = &record->parts[number];
			const void *data = NULL;

			if (part->bytes == DATA_BESIDE_IT)
				data = data_as(made->stretch, (uint32_t)((int32_t)start + part->past), part->leads_to);
			else if (part->bytes == DATA_LINK)
			{
				const game_data_link *found = (bytes[0] & part->mask) == part->value
					? link_at(stretch, link, start + part->at) : NULL;

				if (!found)
					continue;
				data = data_as(found->stretch, (uint32_t)((int32_t)found->to + part->past), part->leads_to);
			}
			else
			{
				if (part->at < there)
					put_bytes(to + part->in_c, bytes + part->at, part->bytes, there - part->at);
				continue;
			}
			memcpy(to + part->in_c, &data, sizeof(data));
		}
	}
}

uint16_t (*game_data_number)(const void *data);

/* ---- the tables ---- */

static void forget_views(void)
{
	for (size_t kind = 0; g_views && kind < game_record_count; kind++)
	{
		for (uint32_t index = 0; index < g_views[kind].count; index++)
			free(g_views[kind].views[index].records);
		free(g_views[kind].views);
	}
	free(g_views);
	free(g_same);
	g_views = NULL;
	g_same = NULL;
}

/* Which kinds' records are the same bytes: those of a size with no parts */
static void find_same(void)
{
	for (size_t kind = 0; kind < game_record_count; kind++)
	{
		size_t same = kind;

		if (!game_records[kind].parts)
			for (same = 0; game_records[same].parts || game_records[same].bytes != game_records[kind].bytes; same++)
				;
		g_same[kind] = (uint16_t)same;
	}
}

const char *game_data_load(void)
{
	static char problem[160];
	bool more = true;

	forget_views();
	g_stretches = game_assets_data(&g_stretch_count);
	g_views = calloc(game_record_count, sizeof(views_of));
	g_same = calloc(game_record_count, sizeof(uint16_t));
	g_no_memory = !g_views || !g_same;
	if (!g_no_memory)
		find_same();
	for (size_t index = 0; index < game_table_count && !g_no_memory; index++)
	{
		uint32_t stretch, at;

		if (!game_assets_piece(game_tables[index].name, &stretch, &at))
		{
			snprintf(problem, sizeof(problem), "the game's table %s is in no asset", game_tables[index].name);
			return problem;
		}
		ask(stretch, at, game_tables[index].kind);
	}
	while (more && !g_no_memory)
	{
		more = false;
		for (size_t kind = 0; kind < game_record_count; kind++)
			for (uint32_t index = 0; game_records[kind].parts && index < g_views[kind].count && !g_no_memory; index++)
			{
				/* (the views may move, and this one grow, while its links are asked for) */
				view *asked = &g_views[kind].views[index];
				const uint32_t stretch = asked->stretch, first = asked->first, end = asked->end;
				const uint32_t from = asked->followed_first, to = asked->followed_end;

				if (first == from && end == to)
					continue;
				asked->followed_first = first;
				asked->followed_end = end;
				ask_for_links(stretch, first, from, (uint16_t)kind);
				ask_for_links(stretch, to, end, (uint16_t)kind);
				more = true;
			}
	}
	for (size_t kind = 0; kind < game_record_count && !g_no_memory; kind++)
		join_views((uint16_t)kind);
	for (size_t kind = 0; kind < game_record_count && !g_no_memory; kind++)
		for (uint32_t index = 0; index < g_views[kind].count; index++)
			make_records(&g_views[kind].views[index], (uint16_t)kind);
	for (size_t index = 0; index < game_table_count && !g_no_memory; index++)
	{
		uint32_t stretch, at;

		if (game_assets_piece(game_tables[index].name, &stretch, &at))
			*game_tables[index].data = data_as(stretch, at, game_tables[index].kind);
	}
	return g_no_memory ? "no memory for the game's data" : NULL;
}

/* ---- a pointer's place in the assets ---- */

bool game_data_find(const void *data, uint32_t *stretch, uint32_t *at)
{
	const uintptr_t pointer = (uintptr_t)data;

	for (uint32_t index = 0; index < g_stretch_count; index++)
	{
		const uintptr_t bytes = (uintptr_t)g_stretches[index].bytes;

		if (pointer >= bytes && pointer <= bytes + g_stretches[index].size)
		{
			*stretch = index;
			*at = (uint32_t)(pointer - bytes);
			return true;
		}
	}
	for (size_t kind = 0; kind < game_record_count; kind++)
		for (uint32_t index = 0; index < g_views[kind].count; index++)
		{
			const game_record *record = &game_records[kind];
			const view *made = &g_views[kind].views[index];
			const uintptr_t records = (uintptr_t)made->records;

			if (pointer < records || pointer >= records + (uintptr_t)((made->end - made->first) / record->bytes) * record->size)
				continue;
			*stretch = made->stretch;
			*at = made->first + (uint32_t)((pointer - records) / record->size) * record->bytes
				+ (record->parts ? 0u : (uint32_t)((pointer - records) % record->size));
			return true;
		}
	return false;
}

bool game_data_goes_on(const void *data, int32_t records)
{
	const uintptr_t pointer = (uintptr_t)data;

	for (size_t kind = 0; kind < game_record_count; kind++)
		for (uint32_t index = 0; index < g_views[kind].count; index++)
		{
			const game_record *record = &game_records[kind];
			const view *made = &g_views[kind].views[index];
			const uintptr_t first = (uintptr_t)made->records;
			const int64_t count = (made->end - made->first) / record->bytes;

			if (pointer >= first && pointer < first + (uintptr_t)count * record->size)
			{
				const int64_t number = (int64_t)((pointer - first) / record->size) + records;

				return number >= 0 && number < count;
			}
		}
	return false;
}

const uint8_t *data_link(const uint8_t *bytes)
{
	for (size_t index = 0; index < g_stretch_count; index++)
	{
		const game_data_stretch *stretch = &g_stretches[index];

		if (bytes >= stretch->bytes && bytes < stretch->bytes + stretch->size)
		{
			const uint32_t at = (uint32_t)(bytes - stretch->bytes), link = first_link(stretch, at);

			if (link == stretch->link_count || stretch->links[link].at != at)
				return NULL;
			return g_stretches[stretch->links[link].stretch].bytes + stretch->links[link].to;
		}
	}
	game_stop("the game looked for a link in what is none of its data, of so many stretches:", (uint32_t)g_stretch_count);
}
