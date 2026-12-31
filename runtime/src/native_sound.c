/**
 *    Name:        native_sound.c
 *    Description: the game's sound: the sound program run as its samples are taken, and the mix of its voices
 *    Version:     0.4.0
 *    Created:     29-12-2026
 *    Modified:    31-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The passes the program is due before a block of the mix are run as the block starts, so that what they change is
 *    heard from there on; but a sample is heard from the instant the pass would have started it. The mix is half the
 *    synthesizer, the same on both sides, and half the samples, each where its pan has it.
 */
#include "game/native_sound.h"

#include "sound.h"
#include "sound/support.h"
#include "sound_program.h"
#include "sound_schedule.h"
#include "sound_voices.h"

#include <string.h>

static uint32_t g_rate;
static uint64_t g_made;                 /* stereo samples, whole blocks */
static int16_t g_block[2 * SOUND_BLOCK];
static size_t g_left;                   /* the ones of the last block not given out yet */

const char *native_sound_load(void)
{
	return sound_program_load();
}

/* The sound's time (sound_schedule.h) when the next block starts */
static uint64_t present(void)
{
	return g_made * SOUND_CLOCK / g_rate;
}

void native_sound_reset(uint32_t rate)
{
	g_rate = rate;
	g_made = 0;
	g_left = 0;
	synth_reset(rate);
	sampler_open(rate);
	sound_program_reset();
	sound_schedule_reset(present());
}

uint32_t native_sound_rate(void)
{
	return g_rate;
}

void native_sound_ask(uint8_t request, uint8_t argument)
{
	sound_program_ask(request, argument);
}

uint16_t native_sound_answer(void)
{
	return sound_program_answer(present());
}

static int16_t to_output(int32_t sum)
{
	sum >>= 1;
	return (int16_t)(sum < -32768 ? -32768 : sum > 32767 ? 32767 : sum);
}

static void make_block(void)
{
	int32_t middle[SOUND_BLOCK], left[SOUND_BLOCK], right[SOUND_BLOCK];

	memset(middle, 0, sizeof(middle));
	memset(left, 0, sizeof(left));
	memset(right, 0, sizeof(right));
	synth_lfo_block();
	for (int voice = 0; voice < SYNTH_VOICES; voice++)
		synth_block(&synth_voices[voice], middle);
	for (int voice = 0; voice < SAMPLE_VOICES; voice++)
		sample_block(&sample_voices[voice], left, right);
	for (int sample = 0; sample < SOUND_BLOCK; sample++)
	{
		g_block[2 * sample] = to_output(middle[sample] + left[sample]);
		g_block[2 * sample + 1] = to_output(middle[sample] + right[sample]);
	}
}

void native_sound_render(int16_t *output, size_t count)
{
	while (count)
	{
		size_t taken;

		if (g_left == 0)
		{
			sound_schedule_run(present());
			make_block();
			g_made += SOUND_BLOCK;
			g_left = SOUND_BLOCK;
		}
		taken = count < g_left ? count : g_left;
		memcpy(output, &g_block[2u * (SOUND_BLOCK - g_left)], taken * 2u * sizeof(*output));
		output += 2u * taken;
		count -= taken;
		g_left -= taken;
	}
}

static uint64_t hash_byte(uint64_t hash, uint32_t byte)
{
	return (hash ^ byte) * 0x100000001b3ull;
}

static uint64_t hash_values(uint64_t hash, const uint32_t *values, size_t count)
{
	for (size_t index = 0; index < count; index++)
		hash = hash_byte(hash_byte(hash, values[index] & 0xFFu), values[index] >> 8 & 0xFFu);
	return hash;
}

/* What the program knows, a value at a time: the same on every computer. Of its pointers, where the track is in its song */
static uint64_t hash_channel(uint64_t hash, const struct channel *channel)
{
	const uint32_t track = channel->song ? (uint32_t)(channel->track - songs[channel->song - FIRST_SONG].data) : 0u;
	const uint32_t values[] =
	{
		channel->count, channel->timer, channel->passes, channel->rounds, channel->pitch, channel->pitch_fraction,
		(uint16_t)channel->pitch_step, channel->random_index, channel->effect_attenuation, channel->noise_frequency, channel->pan,
		channel->position, channel->song, channel->music_priority, channel->drum_kit,
		channel->tempo, channel->gate, channel->octave, channel->detune, channel->music_attenuation, channel->music_pan,
		channel->lfo_ramp, channel->envelope_count_1, (uint8_t)channel->envelope_step_1,
		channel->envelope_count_2, (uint8_t)channel->envelope_step_2, channel->envelope_count_3,
		(uint8_t)channel->envelope_step_3, channel->envelope_count_4, (uint8_t)channel->envelope_step_4,
		channel->envelope_period, (uint16_t)channel->transposition, channel->envelope_timer,
		channel->envelope_count, channel->note_pitch, channel->lfo_ramp_timer, channel->lfo_ramp_step, channel->jump_count,
		channel->loop_count, channel->loop_2_count, channel->part_count,
		channel->time, channel->gate_time, track, channel->chip_channel, channel->sound,
		channel->priority, channel->attenuation, channel->connection, channel->m1_total_level,
		channel->c1_total_level, channel->m2_total_level, channel->c2_total_level, channel->m1_release, channel->c1_release,
		channel->m2_release, channel->c2_release, channel->lfo_sensitivity, channel->level, channel->decay_step,
		channel->decay,
	};

	return hash_values(hash, values, sizeof(values) / sizeof(values[0]));
}

static uint64_t hash_program(uint64_t hash)
{
	const uint32_t values[] =
	{
		driver.held_command, driver.command_held, driver.pcm_keys, driver.pcm_modes, driver.pcm_pans_1, driver.pcm_pans_2,
		driver.pcm_keyed, driver.byte_pointer, driver.fade, driver.fade_attenuation, driver.fade_period, driver.fade_timer,
		driver.fade_next_song, driver.fade_hold, driver.pass_count, driver.command_f8_count,
	};

	for (int number = 0; number < CHANNELS; number++)
		hash = hash_channel(hash, &driver.channels[number]);
	return hash_values(hash, values, sizeof(values) / sizeof(values[0]));
}

uint64_t native_sound_state_hash(void)
{
	uint64_t hash = hash_program(0xcbf29ce484222325ull);

	for (int voice = 0; voice < SYNTH_VOICES; voice++)
		hash = hash_byte(hash, synth_voices[voice].on);
	for (int voice = 0; voice < SAMPLE_VOICES; voice++)
		for (uint32_t shift = 0; shift < 32; shift += 8)
			hash = hash_byte(hash, sample_voices[voice].now.playing ? (sample_voices[voice].now.position + 1u) >> shift & 0xFFu : 0u);
	return hash;
}
