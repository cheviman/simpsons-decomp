/**
 *    Name:        sound_mixer.c
 *    Description: the sound engine's sampled voices, and the mix of all the voices
 *    Version:     0.1.0
 *    Created:     29-12-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    A sampled voice plays its instrument's levels once, each held until the next one's turn (as they were recorded to
 *    be heard: nothing smooths them). Its pitch is a divisor: 3579545 / (1000 - pitch) levels a second, in hex. With
 *    the key off the sample goes on and its volume falls a step every 16 ticks, by the instrument's decay.
 *    The mix is half the synthesizer, the same on both sides, and half the samples, each where its pan has it.
 */
#include "sound_engine.h"

#include <string.h>

#define LEVELS_CLOCK        3579545u    /* the levels a second of a divisor of 1 */
#define PITCH_RANGE         0x1000u
#define QUIETEST            4           /* under this a voice is off */

/* A pan's part of the left and of the right, in 65536ths: 0 none, 1 the left to 7 the right */
static const int32_t PANS[8][2] =
{
	{ 0, 0 }, { 65536, 0 }, { 59870, 26656 }, { 53684, 37950 }, { 46341, 46341 }, { 37950, 53684 }, { 26656, 59870 },
	{ 0, 65536 }
};

static uint32_t g_rate;

void sample_reset(uint32_t rate)
{
	g_rate = rate;
}

void sample_voice_reset(sample_voice *voice)
{
	memset(voice, 0, sizeof(*voice));
}

/* The gains of the volume, the instrument's level and what has decayed */
static void set_gains(sample_voice *voice)
{
	int32_t taken = voice->volume + (voice->instrument ? voice->instrument->level : 0);
	int32_t loudness;

	if (taken > (int32_t)SOUND_SILENT)
		taken = (int32_t)SOUND_SILENT;
	taken += voice->decayed;
	loudness = taken < (int32_t)SOUND_SILENT ? (int32_t)SOUND_SILENT - taken : 0;
	if (loudness < QUIETEST)
		loudness = 0;
	voice->gain_left = loudness * PANS[voice->pan & 7u][0];
	voice->gain_right = loudness * PANS[voice->pan & 7u][1];
}

void sample_set_instrument(sample_voice *voice, const sample_instrument *instrument)
{
	voice->playing = false;
	voice->instrument = instrument;
	sample_set_pitch(voice, instrument->pitch);
	set_gains(voice);
}

void sample_set_pitch(sample_voice *voice, uint16_t pitch)
{
	const uint32_t divisor = PITCH_RANGE - (pitch & (PITCH_RANGE - 1u));

	voice->pitch = pitch;
	voice->step = (uint32_t)(((uint64_t)LEVELS_CLOCK << 16) / (divisor * g_rate));
}

void sample_set_volume(sample_voice *voice, uint8_t volume)
{
	voice->volume = volume;
	set_gains(voice);
}

void sample_set_pan(sample_voice *voice, uint8_t pan)
{
	voice->pan = pan;
	set_gains(voice);
}

void sample_key_on(sample_voice *voice)
{
	if (voice->held)
		return;
	voice->held = true;
	voice->decayed = 0;
	voice->position = 0;
	voice->fraction = 0;
	voice->playing = voice->instrument != NULL;
	set_gains(voice);
}

void sample_key_off(sample_voice *voice)
{
	voice->held = false;
}

void sample_cut(sample_voice *voice)
{
	voice->held = false;
	/* (heard at its next decay) */
	voice->decayed = SOUND_SILENT;
}

void sample_decay(sample_voice *voice)
{
	uint32_t decayed;

	if (voice->held || !voice->instrument)
		return;
	decayed = (uint32_t)voice->decayed + voice->instrument->decay;
	voice->decayed = (uint8_t)(decayed < SOUND_SILENT ? decayed : SOUND_SILENT);
	set_gains(voice);
}

void sample_block(sample_voice *voice, int32_t left[SOUND_BLOCK], int32_t right[SOUND_BLOCK])
{
	const sample_instrument *shape = voice->instrument;

	for (int sample = 0; sample < SOUND_BLOCK && voice->playing; sample++)
	{
		const int32_t level = shape->levels[voice->position];

		left[sample] += (level * voice->gain_left) >> 15;
		right[sample] += (level * voice->gain_right) >> 15;
		voice->fraction += voice->step;
		voice->position += voice->fraction >> 16;
		voice->fraction &= 0xFFFFu;
		if (voice->position >= shape->count)
			voice->playing = false;
	}
}

static int16_t to_output(int32_t sum)
{
	sum >>= 1;
	return (int16_t)(sum < -32768 ? -32768 : sum > 32767 ? 32767 : sum);
}

void mixer_block(int16_t output[2 * SOUND_BLOCK])
{
	int32_t middle[SOUND_BLOCK], left[SOUND_BLOCK], right[SOUND_BLOCK];

	memset(middle, 0, sizeof(middle));
	memset(left, 0, sizeof(left));
	memset(right, 0, sizeof(right));
	synth_vibrato_block();
	for (int index = 0; index < SOUND_SYNTH_VOICES; index++)
		synth_block(&sound_voices[index].synth, middle);
	for (int index = SOUND_SYNTH_VOICES; index < SOUND_VOICES; index++)
		sample_block(&sound_voices[index].sample, left, right);
	for (int sample = 0; sample < SOUND_BLOCK; sample++)
	{
		output[2 * sample] = to_output(middle[sample] + left[sample]);
		output[2 * sample + 1] = to_output(middle[sample] + right[sample]);
	}
}
