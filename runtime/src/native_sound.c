/**
 *    Name:        native_sound.c
 *    Description: the game's sound engine: the requests, who has each voice, and the tick (game/native_sound.h)
 *    Version:     0.1.0
 *    Created:     29-12-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    A tick, about 500 a second: each voice's track and then what has the voice (a script, a note); the fade; and one
 *    request. A song has its own tick (sound_bank.c), a little longer, which is its tempo. The ticks fall on the
 *    boundaries of the mix's blocks, the nearest one after their time: none is lost, the next one makes up for it.
 */
#include "sound_engine.h"

#include <string.h>

#define WAITING             16u         /* requests */
#define SAMPLES_DECAY       15u         /* a sampled voice's volume decays on one tick in 16 */
#define PRIORITY_KEPT       0xC0u       /* 'stop all' leaves these */
#define FADE_NEXT_SONG      8u          /* ticks a step, before the next song */
#define FADE_NEXT_AT        0x30u       /* the step it starts at */
#define FADE_OUT            0x20u

sound_voice sound_voices[SOUND_VOICES];

static struct
{
	uint8_t sound, argument;
} g_waiting[WAITING];
static uint32_t g_waiting_first, g_waiting_count;

static uint32_t g_rate;
static uint8_t g_tick;
static uint32_t g_tick_samples;         /* a tick's length in samples, 16.16 */
static int32_t g_due;                   /* the samples to the next one, 16.16 */

static struct
{
	bool on;
	uint8_t faded, period, timer;
	uint8_t next_song;                  /* 0: none, the music stops */
} g_fade;

static int16_t g_block[2 * SOUND_BLOCK];
static size_t g_block_used;             /* stereo samples of it given out */

/* ---- voices ---- */

void voice_set_synth(sound_voice *voice, const synth_instrument *instrument)
{
	if (instrument)
		synth_set_instrument(&voice->synth, instrument);
}

void voice_set_sample(sound_voice *voice, const sample_instrument *instrument)
{
	if (instrument)
		sample_set_instrument(&voice->sample, instrument);
}

void voice_set_pitch(sound_voice *voice, uint16_t pitch)
{
	voice->pitch = pitch;
	if (voice_samples(voice))
		sample_set_pitch(&voice->sample, pitch);
	else
		synth_set_pitch(&voice->synth, pitch);
}

void voice_set_volume(sound_voice *voice, uint8_t volume)
{
	voice->volume = volume;
	if (voice_samples(voice))
		sample_set_volume(&voice->sample, volume);
	else
		voice->synth.volume = volume;
}

void voice_set_pan(sound_voice *voice, uint8_t pan)
{
	if (voice_samples(voice))
		sample_set_pan(&voice->sample, pan);
	else
		synth_set_pan(&voice->synth, pan);
}

void voice_key_on(sound_voice *voice)
{
	if (voice_samples(voice))
		sample_key_on(&voice->sample);
	else
		synth_key_on(&voice->synth);
}

void voice_key_off(sound_voice *voice)
{
	if (voice_samples(voice))
		sample_key_off(&voice->sample);
	else
		synth_key_off(&voice->synth);
}

static void voice_cut(sound_voice *voice)
{
	if (voice_samples(voice))
		sample_cut(&voice->sample);
	else
		synth_cut(&voice->synth);
}

void voice_stop(sound_voice *voice)
{
	voice_cut(voice);
	voice->sound = 0;
	voice->priority = 0;
	voice->work = VOICE_FREE;
}

/* ---- music ---- */

static void set_tick(uint32_t ns)
{
	/* (ns * rate / 10^9, in 65536ths) */
	g_tick_samples = (uint32_t)(((uint64_t)ns * g_rate << 16) / 1000000000u);
}

static void clear_fade(void)
{
	memset(&g_fade, 0, sizeof(g_fade));
}

/* The voices the music has, stopped */
static void stop_music_voices(void)
{
	for (int index = 0; index < SOUND_VOICES; index++)
		if (voice_has_music(&sound_voices[index]))
			voice_stop(&sound_voices[index]);
}

static void stop_music(void)
{
	stop_music_voices();
	sequencer_stop();
	set_tick(SOUND_TICK_NS);
	clear_fade();
}

static void start_song(uint8_t song)
{
	if (song < NATIVE_SOUND_SONG_FIRST || song > NATIVE_SOUND_SONG_LAST)
		return;
	stop_music_voices();
	set_tick(sequencer_start(song));
	clear_fade();
}

static void start_next_song(uint8_t song)
{
	if (!sequencer_song())
	{
		start_song(song);
		return;
	}
	g_fade.on = true;
	g_fade.period = FADE_NEXT_SONG;
	g_fade.timer = FADE_NEXT_SONG;
	g_fade.next_song = song;
}

static void fade_tick(void)
{
	if (!g_fade.on || --g_fade.timer)
		return;
	g_fade.timer = g_fade.period;
	g_fade.faded++;
	if (g_fade.faded == SOUND_SILENT)
		stop_music();
	else if (g_fade.faded == FADE_NEXT_AT && g_fade.next_song)
		start_song(g_fade.next_song);
}

/* ---- effects ---- */

/* The voice of the lowest priority, the last of them */
static sound_voice *cheapest_voice(int first, int count)
{
	sound_voice *found = &sound_voices[first];

	for (int index = first + 1; index < first + count; index++)
		if (sound_voices[index].priority <= found->priority)
			found = &sound_voices[index];
	return found;
}

static sound_voice *voice_with(int first, int count, uint8_t sound)
{
	for (int index = first; index < first + count; index++)
		if (sound_voices[index].sound == sound)
			return &sound_voices[index];
	return NULL;
}

/* An effect on the voice that has it already, or else on the cheapest one, if it is no dearer: the voice, or NULL. A
   voiced one asks for the priority even of its own voice */
static sound_voice *start_effect(int first, int count, uint8_t sound, uint8_t priority, const sound_event *event,
	bool always_asks)
{
	sound_voice *voice = voice_with(first, count, sound);

	if (!voice || always_asks)
	{
		if (!voice)
			voice = cheapest_voice(first, count);
		if (priority < voice->priority)
			return NULL;
		voice->sound = sound;
		voice->priority = priority;
	}
	script_start(voice, event);
	voice->synth.vibrato = 0;
	if (voice_samples(voice))
		voice_key_off(voice);
	else
		voice_cut(voice);
	voice_set_volume(voice, 0);
	return voice;
}

static void start_placed(uint8_t place)
{
	sound_voice *voice = voice_with(SOUND_SYNTH_VOICES, SOUND_SAMPLE_VOICES, NATIVE_SOUND_PLACED);

	if (!voice && place)
		voice = start_effect(SOUND_SYNTH_VOICES, SOUND_SAMPLE_VOICES, NATIVE_SOUND_PLACED,
			sound_bank.sampled_priorities[NATIVE_SOUND_PLACED - NATIVE_SOUND_SAMPLED_FIRST],
			script_sampled_effect(NATIVE_SOUND_PLACED), false);
	if (voice)
		voice->place = place & 7u;
}

static void stop_all(void)
{
	for (int index = 0; index < SOUND_VOICES; index++)
		if (sound_voices[index].priority < PRIORITY_KEPT)
			voice_stop(&sound_voices[index]);
	stop_music();
}

static void start_sound(uint8_t sound)
{
	if (sound >= NATIVE_SOUND_NEXT_SONG)
		start_next_song((uint8_t)(sound - (NATIVE_SOUND_NEXT_SONG - NATIVE_SOUND_SONG_FIRST)));
	else if (sound >= NATIVE_SOUND_SONG_FIRST)
		start_song(sound);
	else if (sound >= NATIVE_SOUND_SAMPLED_FIRST)
		start_effect(SOUND_SYNTH_VOICES, SOUND_SAMPLE_VOICES, sound,
			sound_bank.sampled_priorities[sound - NATIVE_SOUND_SAMPLED_FIRST], script_sampled_effect(sound), false);
	else if (sound == NATIVE_SOUND_STOP_ALL)
		stop_all();
	else if (sound <= NATIVE_SOUND_SYNTH_LAST)
		start_effect(0, SOUND_SYNTH_VOICES, sound, sound_bank.synth_priorities[sound - NATIVE_SOUND_SYNTH_FIRST],
			script_synth_effect(sound), false);
}

static void handle_request(void)
{
	uint8_t sound, argument;

	if (!g_waiting_count)
		return;
	sound = g_waiting[g_waiting_first].sound;
	argument = g_waiting[g_waiting_first].argument;
	g_waiting_first = (g_waiting_first + 1u) % WAITING;
	g_waiting_count--;
	if (sound == NATIVE_SOUND_VOICED)
	{
		if (argument < NATIVE_SOUND_VOICED_COUNT)
			start_effect(SOUND_SYNTH_VOICES, SOUND_SAMPLE_VOICES, argument, sound_bank.voiced_priorities[argument],
				script_voiced_effect(argument), true);
	}
	else if (sound == NATIVE_SOUND_PLACED)
		start_placed(argument);
	else
		do
			start_sound(sound++);
		while (argument--);
}

/* ---- the tick ---- */

static void tick(void)
{
	for (int index = 0; index < SOUND_VOICES; index++)
	{
		sound_voice *voice = &sound_voices[index];

		if (voice_samples(voice) && (g_tick & SAMPLES_DECAY) == voice->number)
			sample_decay(&voice->sample);
		sequencer_track_tick(voice, g_tick, g_fade.faded);
		if (voice->work == VOICE_SCRIPT)
			script_tick(voice);
		else if (voice->work == VOICE_NOTE)
			sequencer_note_tick(voice, g_tick, g_fade.on, g_fade.faded);
	}
	fade_tick();
	handle_request();
	g_tick++;
}

/* ---- what the game calls ---- */

const char *native_sound_load(void)
{
	return bank_load();
}

void native_sound_reset(uint32_t rate)
{
	g_rate = rate;
	g_waiting_first = 0;
	g_waiting_count = 0;
	g_tick = 0;
	g_due = 0;
	g_block_used = SOUND_BLOCK;
	set_tick(SOUND_TICK_NS);
	clear_fade();
	memset(sound_voices, 0, sizeof(sound_voices));
	memset(sequencer_tracks, 0, sizeof(sequencer_tracks));
	for (int index = 0; index < SOUND_VOICES; index++)
	{
		sound_voices[index].number = (uint8_t)index;
		synth_voice_reset(&sound_voices[index].synth);
		sample_voice_reset(&sound_voices[index].sample);
	}
	synth_reset(rate);
	sample_reset(rate);
}

uint32_t native_sound_rate(void)
{
	return g_rate;
}

void native_sound_request(uint8_t sound, uint8_t argument)
{
	uint32_t place;

	if (g_waiting_count >= WAITING)
		return;
	place = (g_waiting_first + g_waiting_count++) % WAITING;
	g_waiting[place].sound = sound;
	g_waiting[place].argument = argument;
}

void native_sound_stop_samples(void)
{
	for (int index = SOUND_SYNTH_VOICES; index < SOUND_VOICES; index++)
		sound_voices[index].sample.playing = false;
}

void native_sound_fade_out(void)
{
	g_fade.on = true;
	g_fade.period = FADE_OUT;
	g_fade.timer = FADE_OUT;
}

bool native_sound_playing(uint8_t sound, uint8_t argument)
{
	if (sound == NATIVE_SOUND_STOP_ALL)
		return false;
	if (sound >= NATIVE_SOUND_SONG_FIRST)
		return sequencer_song() == sound;
	if (sound == NATIVE_SOUND_VOICED)
	{
		/* (0 is a sound of theirs, and what a free voice says) */
		for (int index = SOUND_SYNTH_VOICES; index < SOUND_VOICES; index++)
			if (sound_voices[index].sound == argument && sound_voices[index].work == VOICE_SCRIPT)
				return true;
		return false;
	}
	if (sound >= NATIVE_SOUND_SAMPLED_FIRST)
		return voice_with(SOUND_SYNTH_VOICES, SOUND_SAMPLE_VOICES, sound) != NULL;
	return voice_with(0, SOUND_SYNTH_VOICES, sound) != NULL;
}

uint8_t native_sound_song(void)
{
	return sequencer_song();
}

void native_sound_render(int16_t *output, size_t count)
{
	while (count)
	{
		size_t taken = SOUND_BLOCK - g_block_used;

		if (!taken)
		{
			while (g_due <= 0)
			{
				tick();
				g_due += (int32_t)g_tick_samples;
			}
			g_due -= SOUND_BLOCK * 65536;
			mixer_block(g_block);
			g_block_used = 0;
			taken = SOUND_BLOCK;
		}
		if (taken > count)
			taken = count;
		memcpy(output, &g_block[2 * g_block_used], 2 * taken * sizeof(*output));
		output += 2 * taken;
		g_block_used += taken;
		count -= taken;
	}
}

static uint64_t hash_value(uint64_t hash, uint32_t value)
{
	/* FNV-1a, a byte at a time from the lowest */
	for (int shift = 0; shift < 32; shift += 8)
		hash = (hash ^ (value >> shift & 0xFFu)) * 0x100000001b3ull;
	return hash;
}

uint64_t native_sound_state_hash(void)
{
	uint64_t hash = 0xcbf29ce484222325ull;

	hash = hash_value(hash, g_tick);
	hash = hash_value(hash, (uint32_t)g_fade.faded << 8 | (g_fade.on ? g_fade.timer : 0u));
	hash = hash_value(hash, g_waiting_count);
	for (int index = 0; index < SOUND_VOICES; index++)
	{
		const sound_voice *voice = &sound_voices[index];
		const music_track *track = &sequencer_tracks[index];

		hash = hash_value(hash, (uint32_t)voice->sound << 24 | (uint32_t)voice->priority << 16
			| (uint32_t)voice->volume << 8 | (uint32_t)voice->work);
		hash = hash_value(hash, voice->pitch);
		hash = hash_value(hash, track->song ? (uint32_t)track->song << 24 | track->place : 0u);
		hash = hash_value(hash, track->song ? (uint32_t)track->left : 0u);
		if (voice_samples(voice))
			hash = hash_value(hash, voice->sample.playing ? voice->sample.position + 1u : 0u);
		else
			hash = hash_value(hash, (uint32_t)voice->synth.on << 8 | voice->synth.vibrato);
	}
	return hash;
}
