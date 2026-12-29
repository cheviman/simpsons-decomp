/**
 *    Name:        sound_bank.c
 *    Description: the sound engine's bank: the assets' instruments, songs and tables as the engine plays them
 *    Version:     0.1.0
 *    Created:     29-12-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The one file that knows where the assets keep things (game/assets.h's places, the numbers in the assets' names) and
 *    how they are written: the instruments (sound_data/patches.txt), the notes' pitches, the lengths and the priorities
 *    (tables.txt), the samples (sounds/) and the songs (music/). It reads them a byte at a time and hands out the
 *    engine's structures (sound_engine.h). bank_load reads all that the effects and the songs name, so that what is
 *    missing or unknown is said then and not in the middle of a game; a song is read again when it starts, the one
 *    before it gone: about 5000 steps of 4 bytes at most.
 */
#include "sound_engine.h"

#include "game/assets.h"

#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* The assets' places (sound_data/layout.txt) */
#define SYNTH_PRIORITIES_PLACE      0x01086u
#define SAMPLES_PLACE               0x028E9u    /* 8 bytes a sample: its pitch, its length, where it starts, its kind */
#define VOICED_PRIORITIES_PLACE     0x02E79u
#define SAMPLED_PRIORITIES_PLACE    0x03670u
#define PLACES_PLACE                0x04168u    /* effect_levels */
#define SYNTH_PITCHES_PLACE         0x044A5u
#define SYNTH_PITCHES_FIRST         13          /* the key of its first pitch */
#define SYNTH_PITCHES_COUNT         115         /* (from its 72nd on they are the samples': a key may go that far, 127) */
#define SAMPLE_PITCHES_PLACE        0x04533u
#define SAMPLE_PITCHES_COUNT        97
#define LENGTHS_PLACE               0x048FAu
#define LENGTHS_COUNT               14
#define SONG_HEADERS_PLACE          0x05DB2u
#define SONG_BANKS_PLACE            0x05E12u
#define SONG_SYNTHS_PLACE           0x05E42u
#define SONG_SYNTHS_COUNT           54
#define SONG_SAMPLES_PLACE          0x063F4u
#define SONG_SAMPLES_COUNT          28
#define TRANSPOSITIONS_PLACE        0x0642Cu

/* An address the songs' data holds: under 8000 a place; over it, in the song's own 16 KB */
#define WINDOW                      0x8000u
#define BANKS_PLACE                 0x10000u
#define BANK_SIZE                   0x4000u

#define SYNTH_BYTES                 25u
#define SAMPLE_BYTES                3u

/* The songs' commands (docs/native_sound.md); a byte under them is a note or a rest */
enum
{
	CODE_KIT = 0xE0, CODE_TEMPO, CODE_INSTRUMENT, CODE_VOLUME, CODE_GATE, CODE_HELD, CODE_DETUNE, CODE_BEND,
	CODE_VIBRATO = 0xED, CODE_RAMP, CODE_PAN, CODE_JUMP, CODE_JUMP_TURN, CODE_LOOP, CODE_NEXT, CODE_LOOP_2,
	CODE_NEXT_2, CODE_PART, CODE_PART_END, CODE_PRIORITY = 0xFE, CODE_END
};

#define MAX_BENDS   32
#define MAX_RUNS    256
#define NO_STEP     0xFFFFFFFFu

sound_tables sound_bank;

static char g_problem[256];
static bool g_missing;              /* a byte the assets do not give was asked for */

typedef struct
{
	uint16_t number;
	synth_instrument instrument;
} numbered_synth;

typedef struct
{
	uint16_t number;
	sample_instrument instrument;
} numbered_sample;

static numbered_synth *g_synths;
static numbered_sample *g_samples;
static size_t g_synth_count, g_synth_capacity, g_sample_count, g_sample_capacity;

static uint16_t g_synth_pitches[SYNTH_PITCHES_COUNT], g_sample_pitches[SAMPLE_PITCHES_COUNT];
static uint16_t g_lengths[LENGTHS_COUNT];
static uint16_t g_song_synths[SONG_SYNTHS_COUNT], g_song_samples[SONG_SAMPLES_COUNT];
static int16_t g_transpositions[SONG_SAMPLES_COUNT];

static pitch_bend g_bends[MAX_BENDS];
static vibrato_shape g_vibratos[MAX_BENDS];
static uint8_t g_bend_count, g_vibrato_count;

/* The open song's steps, the address each came from, and the runs of addresses in a row they were read in */
static music_step *g_steps;
static uint16_t *g_addresses;
static size_t g_step_count, g_step_capacity;
static struct
{
	uint32_t first, end;            /* steps */
} g_runs[MAX_RUNS];
static size_t g_run_count;

static const char *fail(const char *format, ...)
{
	va_list arguments;

	va_start(arguments, format);
	vsnprintf(g_problem, sizeof(g_problem), format, arguments);
	va_end(arguments);
	return g_problem;
}

/* ---- the assets' bytes ---- */

static uint8_t byte_at(uint32_t place)
{
	const uint8_t *data = game_assets_sound_at(place);

	if (!data)
	{
		g_missing = true;
		return 0;
	}
	return *data;
}

static uint16_t word_at(uint32_t place)
{
	const uint8_t low = byte_at(place);

	return (uint16_t)(low | byte_at(place + 1) << 8);
}

/* ---- instruments ---- */

static bool grow(void **list, size_t *capacity, size_t needed, size_t unit)
{
	void *grown;

	if (needed <= *capacity)
		return true;
	grown = realloc(*list, (2 * needed + 16) * unit);
	if (!grown)
		return false;
	*list = grown;
	*capacity = 2 * needed + 16;
	return true;
}

/* An operator's 6 bytes */
static void read_operator(synth_operator *shape, uint32_t place)
{
	/* 0, 6, 7.8 and 9.5 semitones */
	static const uint16_t ABOVE[4] = { 0, 384, 500, 608 };
	const uint8_t pitch = byte_at(place), level = byte_at(place + 1), attack = byte_at(place + 2);
	const uint8_t decay = byte_at(place + 3), fade = byte_at(place + 4), release = byte_at(place + 5);
	const uint8_t sustain = release >> 4;

	shape->multiple = pitch & 0x0Fu;
	shape->detune = (int8_t)(pitch >> 4 & 3u);
	if (pitch & 0x40u)
		shape->detune = (int8_t)-shape->detune;
	shape->above = ABOVE[fade >> 6];
	shape->level = (uint16_t)((level & 0x7Fu) * 8u);
	shape->sustain = (uint16_t)((sustain == 15u ? 31u : sustain) * 32u);
	shape->attack = (uint8_t)((attack & 0x1Fu) * 2u);
	shape->decay = (uint8_t)((decay & 0x1Fu) * 2u);
	shape->fade = (uint8_t)((fade & 0x1Fu) * 2u);
	shape->release = (uint8_t)((release & 0x0Fu) * 4u + 2u);
	shape->key_shift = (uint8_t)(3u - (attack >> 6));
}

static const char *read_synth(uint16_t number)
{
	const uint8_t first = byte_at(number);
	synth_instrument *shape;

	for (size_t index = 0; index < g_synth_count; index++)
		if (g_synths[index].number == number)
			return NULL;
	if (!grow((void **)&g_synths, &g_synth_capacity, g_synth_count + 1, sizeof(*g_synths)))
		return "no memory for the instruments";
	g_synths[g_synth_count].number = number;
	shape = &g_synths[g_synth_count++].instrument;
	shape->routing = first & 7u;
	shape->feedback = first >> 3 & 7u;
	/* (one of its two outputs is wired to both speakers, the other to none) */
	shape->heard = (first & 0x40u) != 0;
	for (uint32_t index = 0; index < 4; index++)
		read_operator(&shape->operators[index], number + 1u + 6u * index);
	if (g_missing)
		return fail("the assets have no whole fm_patch_%05X", (unsigned)number);
	return NULL;
}

static const char *read_sample(uint16_t number)
{
	const uint32_t entry = SAMPLES_PLACE + 8u * byte_at(number);
	const uint32_t start = word_at(entry + 4) | (uint32_t)byte_at(entry + 6) << 16;
	sample_instrument *shape;

	for (size_t index = 0; index < g_sample_count; index++)
		if (g_samples[index].number == number)
			return NULL;
	if (!grow((void **)&g_samples, &g_sample_capacity, g_sample_count + 1, sizeof(*g_samples)))
		return "no memory for the instruments";
	g_samples[g_sample_count].number = number;
	shape = &g_samples[g_sample_count++].instrument;
	/* (the byte at a sample's start is never played: its WAV begins with the next) */
	shape->levels = game_assets_sample_at(start + 1u, &shape->count);
	shape->pitch = word_at(entry);
	shape->level = byte_at(number + 1u);
	shape->decay = byte_at(number + 2u);
	if (g_missing)
		return fail("the assets have no whole pcm_patch_%05X, or no sample %u of its", (unsigned)number,
			(unsigned)byte_at(number));
	if (!shape->levels || !shape->count)
		return fail("no WAV of the assets is the sample %u, which pcm_patch_%05X plays", (unsigned)byte_at(number),
			(unsigned)number);
	return NULL;
}

static const char *g_named_problem;

static bool read_named(bool sample, uint16_t number)
{
	g_named_problem = sample ? read_sample(number) : read_synth(number);
	return !g_named_problem;
}

static int by_synth_number(const void *first, const void *second)
{
	return (int)((const numbered_synth *)first)->number - (int)((const numbered_synth *)second)->number;
}

static int by_sample_number(const void *first, const void *second)
{
	return (int)((const numbered_sample *)first)->number - (int)((const numbered_sample *)second)->number;
}

const synth_instrument *bank_synth(uint16_t number)
{
	size_t low = 0, high = g_synth_count;

	while (low < high)
	{
		const size_t middle = (low + high) / 2;

		if (g_synths[middle].number < number)
			low = middle + 1;
		else
			high = middle;
	}
	return low < g_synth_count && g_synths[low].number == number ? &g_synths[low].instrument : NULL;
}

const sample_instrument *bank_sample(uint16_t number)
{
	size_t low = 0, high = g_sample_count;

	while (low < high)
	{
		const size_t middle = (low + high) / 2;

		if (g_samples[middle].number < number)
			low = middle + 1;
		else
			high = middle;
	}
	return low < g_sample_count && g_samples[low].number == number ? &g_samples[low].instrument : NULL;
}

const synth_instrument *bank_song_synth(uint8_t index)
{
	return bank_synth(g_song_synths[index]);
}

const sample_instrument *bank_song_sample(uint8_t index, int16_t *transposition)
{
	*transposition = g_transpositions[index];
	return bank_sample(g_song_samples[index]);
}

/* ---- pitches ---- */

uint16_t bank_synth_pitch(int key)
{
	key -= SYNTH_PITCHES_FIRST;
	return key >= 0 && key < SYNTH_PITCHES_COUNT ? g_synth_pitches[key] : 0;
}

uint16_t bank_sample_pitch(int key)
{
	return key >= 0 && key < SAMPLE_PITCHES_COUNT ? g_sample_pitches[key] : 0;
}

/* ---- songs ---- */

const pitch_bend *bank_bend(uint8_t index)
{
	return &g_bends[index];
}

const vibrato_shape *bank_vibrato(uint8_t index)
{
	return &g_vibratos[index];
}

static uint32_t place_of(uint32_t address, uint32_t bank)
{
	return address < WINDOW ? address : bank + (address - WINDOW);
}

/* The step read at an address; NO_STEP: none was */
static uint32_t step_at(uint32_t address)
{
	for (size_t run = 0; run < g_run_count; run++)
	{
		uint32_t low = g_runs[run].first, high = g_runs[run].end;

		if (low == high || address < g_addresses[low] || address > g_addresses[high - 1])
			continue;
		while (low < high)
		{
			const uint32_t middle = (low + high) / 2;

			if (g_addresses[middle] < address)
				low = middle + 1;
			else
				high = middle;
		}
		if (low < g_runs[run].end && g_addresses[low] == address)
			return low;
	}
	return NO_STEP;
}

static const char *add_step(uint32_t address, step_kind kind, uint8_t value, uint32_t x)
{
	if (g_step_count >= g_step_capacity)
	{
		size_t capacity = g_step_capacity;

		if (g_step_count >= 0xFFFFu)
			return "a song too long";
		if (!grow((void **)&g_addresses, &capacity, g_step_count + 1, sizeof(*g_addresses))
			|| !grow((void **)&g_steps, &g_step_capacity, g_step_count + 1, sizeof(*g_steps)))
			return "no memory for the songs";
	}
	g_addresses[g_step_count] = (uint16_t)address;
	g_steps[g_step_count].kind = (uint8_t)kind;
	g_steps[g_step_count].value = value;
	g_steps[g_step_count].x = (uint16_t)x;
	g_step_count++;
	return NULL;
}

/* The commands of one value and nothing else */
static bool plain_command(uint8_t code, step_kind *kind)
{
	static const struct
	{
		uint8_t code, kind;
	} PLAIN[] =
	{
		{ CODE_KIT, STEP_KIT }, { CODE_TEMPO, STEP_TEMPO }, { CODE_INSTRUMENT, STEP_INSTRUMENT },
		{ CODE_VOLUME, STEP_VOLUME }, { CODE_GATE, STEP_GATE }, { CODE_DETUNE, STEP_DETUNE }, { CODE_RAMP, STEP_RAMP },
		{ CODE_PAN, STEP_PAN }, { CODE_LOOP, STEP_LOOP }, { CODE_LOOP_2, STEP_LOOP_2 }, { CODE_PRIORITY, STEP_PRIORITY }
	};

	for (size_t index = 0; index < sizeof(PLAIN) / sizeof(PLAIN[0]); index++)
		if (PLAIN[index].code == code)
		{
			*kind = (step_kind)PLAIN[index].kind;
			return true;
		}
	return false;
}

/* The note E5 holds: the lengths of the bytes after it added up, two a byte after the first, up to a nibble F */
static const char *read_held(uint32_t bank, uint32_t *address, uint16_t *length)
{
	uint8_t code = byte_at(place_of((*address)++, bank));
	uint8_t lengths = code >> 4;

	*length = 0;
	for (;;)
	{
		if (lengths >= LENGTHS_COUNT || g_missing)
			return "a length no table gives";
		*length = (uint16_t)(*length + g_lengths[lengths]);
		code = byte_at(place_of((*address)++, bank));
		if (code >> 4 == 0x0Fu)
			return NULL;
		if (code >> 4 >= LENGTHS_COUNT)
			return "a length no table gives";
		*length = (uint16_t)(*length + g_lengths[code >> 4]);
		if ((code & 0x0Fu) == 0x0Fu)
			return NULL;
		lengths = code & 0x0Fu;
	}
}

static const char *read_bend(uint32_t place, uint8_t *index)
{
	pitch_bend bend;

	memset(&bend, 0, sizeof(bend));
	bend.period = byte_at(place);
	for (uint32_t part = 0; part < 4; part++)
	{
		bend.counts[part] = byte_at(place + 1 + 2 * part);
		bend.steps[part] = (int8_t)byte_at(place + 2 + 2 * part);
	}
	for (*index = 0; *index < g_bend_count; ++*index)
		if (!memcmp(&g_bends[*index], &bend, sizeof(bend)))
			return NULL;
	if (g_bend_count >= MAX_BENDS)
		return "too many pitch envelopes";
	g_bends[g_bend_count++] = bend;
	return NULL;
}

static const char *read_vibrato(uint32_t place, uint8_t *index)
{
	const uint8_t rate = byte_at(place), depth = byte_at(place + 1), tremolo = byte_at(place + 2);
	const uint8_t shape = byte_at(place + 3);

	/* (no song has a tremolo, nor the two other shapes, a saw and a noise) */
	if (tremolo || depth > 0x7Fu || (shape != 1 && shape != 2))
		return "a vibrato the engine does not have";
	for (*index = 0; *index < g_vibrato_count; ++*index)
		if (g_vibratos[*index].rate == rate && g_vibratos[*index].depth == depth
			&& g_vibratos[*index].square == (shape == 1))
			return NULL;
	if (g_vibrato_count >= MAX_BENDS)
		return "too many vibratos";
	g_vibratos[g_vibrato_count].rate = rate;
	g_vibratos[g_vibrato_count].depth = depth;
	g_vibratos[g_vibrato_count].square = shape == 1;
	g_vibrato_count++;
	return NULL;
}

/* The steps from an address up to where the track cannot go on in a row: its end, a jump, a part's end, or what was
   read already. 'samples': a sampled voice's track */
static const char *read_run(uint32_t address, uint32_t bank, bool samples)
{
	const char *problem = NULL;
	bool ended = false;

	if (g_run_count >= MAX_RUNS)
		return "a song of too many pieces";
	g_runs[g_run_count].first = g_runs[g_run_count].end = (uint32_t)g_step_count;
	g_run_count++;
	while (!ended && !problem)
	{
		const uint32_t from = address;
		const uint8_t code = byte_at(place_of(address, bank));
		const uint32_t values = place_of(address + 1, bank);
		const uint8_t value = code >= CODE_KIT && code < CODE_END && code != CODE_NEXT && code != CODE_NEXT_2
			&& code != CODE_PART_END ? byte_at(values) : 0;
		const uint32_t known = step_at(address);
		step_kind kind;

		if (known != NO_STEP)
		{
			/* on into what was read: not one of the run's own */
			return add_step(from, STEP_JUMP, 0, address);
		}
		address++;
		if (code < CODE_KIT)
		{
			if ((code & 0x0Fu) == 0)
				problem = add_step(from, STEP_REST, 0, g_lengths[code >> 4]);
			else if (code < 0x10u)
				problem = add_step(from, STEP_OCTAVE, (uint8_t)((24u * code & 0xFFu) / 2u), 0);
			else
				problem = add_step(from, STEP_NOTE, code & 0x0Fu, g_lengths[code >> 4]);
		}
		else if (plain_command(code, &kind))
		{
			address++;
			if (code == CODE_KIT && value && !script_has_kit(samples, value))
				problem = "a drums' kit the engine does not have";
			else if (code == CODE_INSTRUMENT && value >= (samples ? SONG_SAMPLES_COUNT : SONG_SYNTHS_COUNT))
				problem = "an instrument no table gives";
			else
				problem = add_step(from, kind, value, 0);
		}
		else
		{
			uint8_t index = 0;
			uint16_t length = 0;

			switch (code)
			{
			case CODE_HELD:
				problem = read_held(bank, &address, &length);
				if (!problem)
					problem = add_step(from, STEP_NOTE, value & 0x0Fu, length);
				break;
			case CODE_BEND:
				address += 9;
				problem = read_bend(values, &index);
				if (!problem)
					problem = add_step(from, STEP_BEND, index, 0);
				break;
			case CODE_VIBRATO:
				address += 4;
				problem = read_vibrato(values, &index);
				if (!problem)
					problem = add_step(from, STEP_VIBRATO, index, 0);
				break;
			case CODE_JUMP:
				problem = add_step(from, STEP_JUMP, 0, word_at(values));
				ended = true;
				break;
			case CODE_JUMP_TURN:
				address += 3;
				problem = add_step(from, STEP_JUMP_TURN, value, word_at(values + 1));
				break;
			case CODE_NEXT:
				problem = add_step(from, STEP_NEXT, 0, 0);
				break;
			case CODE_NEXT_2:
				problem = add_step(from, STEP_NEXT_2, 0, 0);
				break;
			case CODE_PART:
				address += 3;
				problem = add_step(from, STEP_PART, value, word_at(values + 1));
				break;
			case CODE_PART_END:
				problem = add_step(from, STEP_PART_END, 0, 0);
				ended = true;
				break;
			case CODE_END:
				problem = add_step(from, STEP_END, 0, 0);
				ended = true;
				break;
			default:
				problem = "a command the engine does not know";
				break;
			}
		}
		if (g_missing)
			problem = "bytes the assets do not give";
		g_runs[g_run_count - 1].end = (uint32_t)g_step_count;
	}
	return problem;
}

static bool goes_elsewhere(const music_step *step)
{
	return step->kind == STEP_JUMP || step->kind == STEP_JUMP_TURN || step->kind == STEP_PART;
}

static uint32_t header_place(uint8_t song, uint32_t *bank)
{
	const uint32_t index = song - NATIVE_SOUND_SONG_FIRST;
	const uint8_t entry = byte_at(SONG_BANKS_PLACE + index);

	/* (the banks 0 and 1 are the first one too) */
	*bank = BANKS_PLACE + (entry < 2u ? 0u : (entry - 2u) * BANK_SIZE);
	return place_of(word_at(SONG_HEADERS_PLACE + 2u * index), *bank);
}

static const char *read_song(uint8_t song, uint16_t starts[SOUND_VOICES])
{
	uint32_t bank;
	const uint32_t header = header_place(song, &bank);
	size_t done = 0;

	g_step_count = 0;
	g_run_count = 0;
	g_missing = false;
	for (uint32_t track = 0; track < SOUND_VOICES; track++)
	{
		const uint32_t address = word_at(header + 2 * track);
		const bool samples = track >= SOUND_SYNTH_VOICES;
		const char *problem;

		if (step_at(address) == NO_STEP && (problem = read_run(address, bank, samples)) != NULL)
			return problem;
		/* what its jumps and parts reach */
		for (; done < g_step_count; done++)
			if (goes_elsewhere(&g_steps[done]) && step_at(g_steps[done].x) == NO_STEP
				&& (problem = read_run(g_steps[done].x, bank, samples)) != NULL)
				return problem;
	}
	/* the addresses, now that every one has its step */
	for (size_t index = 0; index < g_step_count; index++)
		if (goes_elsewhere(&g_steps[index]))
			g_steps[index].x = (uint16_t)step_at(g_steps[index].x);
	for (uint32_t track = 0; track < SOUND_VOICES; track++)
		starts[track] = (uint16_t)step_at(word_at(header + 2 * track));
	return NULL;
}

const music_step *bank_open_song(uint8_t song, uint16_t starts[SOUND_VOICES], uint32_t *tick_ns)
{
	uint32_t bank;

	/* (bank_load has read them all: there is nothing left to fail) */
	(void)read_song(song, starts);
	*tick_ns = game_assets_song_tick(header_place(song, &bank));
	if (!*tick_ns)
		*tick_ns = SOUND_TICK_NS;
	return g_steps;
}

/* ---- all of it ---- */

const char *bank_load(void)
{
	const char *problem;

	g_synth_count = 0;
	g_sample_count = 0;
	g_bend_count = 0;
	g_vibrato_count = 0;
	g_missing = false;
	for (uint32_t index = 0; index < NATIVE_SOUND_SYNTH_LAST; index++)
		sound_bank.synth_priorities[index] = byte_at(SYNTH_PRIORITIES_PLACE + index);
	for (uint32_t index = 0; index < NATIVE_SOUND_VOICED_COUNT; index++)
		sound_bank.voiced_priorities[index] = byte_at(VOICED_PRIORITIES_PLACE + index);
	for (uint32_t index = 0; index < 0x40; index++)
		sound_bank.sampled_priorities[index] = byte_at(SAMPLED_PRIORITIES_PLACE + index);
	for (uint32_t index = 0; index < 7; index++)
	{
		sound_bank.places[index].pan = byte_at(PLACES_PLACE + 2 * index);
		sound_bank.places[index].volume = byte_at(PLACES_PLACE + 2 * index + 1);
	}
	for (uint32_t index = 0; index < SYNTH_PITCHES_COUNT; index++)
		g_synth_pitches[index] = word_at(SYNTH_PITCHES_PLACE + 2 * index);
	for (uint32_t index = 0; index < SAMPLE_PITCHES_COUNT; index++)
		g_sample_pitches[index] = word_at(SAMPLE_PITCHES_PLACE + 2 * index);
	/* (the lengths are what is taken from 10000, the transpositions bytes of the pitches' table: two a semitone) */
	for (uint32_t index = 0; index < LENGTHS_COUNT; index++)
		g_lengths[index] = (uint16_t)(0x10000u - word_at(LENGTHS_PLACE + 2 * index));
	for (uint32_t index = 0; index < SONG_SYNTHS_COUNT; index++)
		g_song_synths[index] = word_at(SONG_SYNTHS_PLACE + 2 * index);
	for (uint32_t index = 0; index < SONG_SAMPLES_COUNT; index++)
	{
		g_song_samples[index] = word_at(SONG_SAMPLES_PLACE + 2 * index);
		g_transpositions[index] = (int16_t)((int16_t)word_at(TRANSPOSITIONS_PLACE + 2 * index) / 2);
	}
	if (g_missing)
		return "sound_data: a table of the sound's is not whole";
	/* the instruments the effects, the drums and the songs name */
	if (!script_instruments(read_named))
		return g_named_problem;
	for (uint32_t index = 0; index < SONG_SYNTHS_COUNT; index++)
		if ((problem = read_synth(g_song_synths[index])) != NULL)
			return problem;
	for (uint32_t index = 0; index < SONG_SAMPLES_COUNT; index++)
		if ((problem = read_sample(g_song_samples[index])) != NULL)
			return problem;
	qsort(g_synths, g_synth_count, sizeof(*g_synths), by_synth_number);
	qsort(g_samples, g_sample_count, sizeof(*g_samples), by_sample_number);
	/* the songs, each once */
	for (uint32_t index = 0; index < NATIVE_SOUND_SONG_COUNT; index++)
	{
		uint16_t starts[SOUND_VOICES];

		if ((problem = read_song((uint8_t)(NATIVE_SOUND_SONG_FIRST + index), starts)) != NULL)
			return fail("the song %02X: %s", (unsigned)(NATIVE_SOUND_SONG_FIRST + index), problem);
	}
	return NULL;
}
