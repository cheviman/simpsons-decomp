/**
 *    Name:        chips.c
 *    Description: the channels' handlers and what is told to the synthesizer and the sampler: instruments, volumes, pitches, keys, the low frequency oscillator and the pan
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    31-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the sound program decompiled into C by
 *    tools/decompile_sound.py, with the names of sound_symbols.txt.
 */
#include "sound.h"

/* Stops what the channel plays: key off, the fastest release, its sound and priority 0, channel_idle its
   handler. */
void stop_channel(struct channel *channel)
{
	key_off(channel);
	fast_release(channel);
	channel->sound = 0;
	channel->priority = 0;
	set_channel_handler(channel_idle, channel);
}

/* What runs the channel from its next pass on. */
void set_channel_handler(channel_handler handler, struct channel *channel)
{
	channel->handler = handler;
}

/* A free channel's handler: nothing. */
void channel_idle(struct channel *channel)
{
	(void)channel;
}

/* An instrument for a synthesizer's channel: keyed off and released at the fastest first; its
   connection, levels and release rates are kept in the channel, then update_volume. */
void load_patch(const struct fm_patch *patch, struct channel *channel)
{
	key_off(channel);
	fast_release(channel);
	synth_instrument(channel->chip_channel, patch);
	channel->connection = patch->connection;
	channel->m1_total_level = patch->m1_total_level;
	channel->m1_release = patch->m1_release;
	channel->c1_total_level = patch->c1_total_level;
	channel->c1_release = patch->c1_release;
	channel->m2_total_level = patch->m2_total_level;
	channel->m2_release = patch->m2_release;
	channel->c2_total_level = patch->c2_total_level;
	channel->c2_release = patch->c2_release;
	update_volume(channel);
}

/* An instrument for a sampler's channel: the voice stopped, its sample chosen, the instrument's level
   and decay_step into the channel, then update_volume. */
void pcm_load_patch(const struct pcm_patch *patch, struct channel *channel)
{
	const struct sample *sample = &samples[patch->sample];

	driver.pcm_keys &= channel->key_mask;
	sample_stop(channel->chip_channel);
	sample_choose(channel->chip_channel, sample);
	driver.pcm_modes &= channel->kadpcm_mask;
	if (sample->kadpcm)
		driver.pcm_modes |= channel->kadpcm_bit;
	channel->level = patch->level;
	channel->decay_step = patch->decay_step;
	update_volume(channel);
}

/* How much is taken off the channel: 0 the loudest, 127 silent; then update_volume. */
void set_attenuation(struct channel *channel, uint8_t attenuation)
{
	channel->attenuation = attenuation;
	update_volume(channel);
}

/* The channel's attenuation to its voice: the synthesizer's four operators' levels, the attenuation
   added to the carriers' (carrier_masks, by the algorithm in connection), or pcm_update_volume. */
void update_volume(struct channel *channel)
{
	if (channel->chip_channel >= PCM_0)
	{
		pcm_update_volume(channel);
		return;
	}
	uint8_t carriers = write_operator_level(0, carrier_masks[channel->connection & 7], channel, channel->m1_total_level);
	carriers = write_operator_level(1, carriers, channel, channel->m2_total_level);
	carriers = write_operator_level(2, carriers, channel, channel->c1_total_level);
	write_operator_level(3, carriers, channel, channel->c2_total_level);
}

/* One operator's total level: the attenuation added (at most 127) when the carriers' mask says it is a
   carrier; hands the mask back shifted for the next operator. */
uint8_t write_operator_level(uint8_t operator_number, uint8_t carriers, struct channel *channel, uint8_t level)
{
	if (carriers & 0x80)
	{
		level += channel->attenuation;
		if (level > 0x7F)
			level = 0x7F;
	}
	synth_level(channel->chip_channel, operator_number, level);
	return carriers << 1;
}

/* A sampler's voice's volume: 127 less the attenuation, the instrument's level and the decay (each sum
   at most 127), and 0 below 4. */
void pcm_update_volume(struct channel *channel)
{
	uint8_t attenuation = channel->attenuation + channel->level;

	if (attenuation > 0x7F)
		attenuation = 0x7F;
	attenuation += channel->decay;
	if (attenuation > 0x7F)
		attenuation = 0x7F;
	sample_volume(channel->chip_channel, attenuation > 0x7B ? 0 : 0x7F - attenuation);
}

/* The channel's pitch to its voice: the synthesizer's as a note (note_codes; the high byte's octaves
   wrap past 8) and its fraction, or pcm_set_pitch. */
void set_pitch(uint16_t pitch, struct channel *channel)
{
	if (channel->chip_channel >= PCM_0)
	{
		pcm_set_pitch(pitch, channel);
		return;
	}
	pitch = ((pitch & 0x1FFF) % 0x1800) * 4;
	synth_pitch(channel->chip_channel, note_codes[pitch >> 8], pitch);
}

/* A sampler's voice's pitch. */
void pcm_set_pitch(uint16_t pitch, struct channel *channel)
{
	sample_pitch(channel->chip_channel, pitch);
}

/* Keys the channel's voice on: the synthesizer's, or pcm_key_on. */
void key_on(struct channel *channel)
{
	if (channel->chip_channel >= PCM_0)
	{
		pcm_key_on(channel);
		return;
	}
	synth_key_on(channel->chip_channel);
}

/* Starts a sampler's voice from its sample's first level, unless pcm_keyed says it is on; the decay goes
   back to 0, then update_volume. */
void pcm_key_on(struct channel *channel)
{
	if (driver.pcm_keyed & channel->key_bit)
		return;
	driver.pcm_keys &= channel->key_mask;
	sample_start(channel->chip_channel);
	driver.pcm_keyed |= channel->key_bit;
	driver.pcm_keys |= channel->key_bit;
	channel->decay = 0;
	update_volume(channel);
}

/* Keys the channel's voice off: the synthesizer's, or pcm_key_off. */
void key_off(struct channel *channel)
{
	if (channel->chip_channel >= PCM_0)
	{
		pcm_key_off(channel);
		return;
	}
	synth_key_off(channel->chip_channel);
}

/* A sampler's voice is no longer keyed (pcm_keyed): its sample plays on to its end, decaying. */
void pcm_key_off(struct channel *channel)
{
	if (!(driver.pcm_keyed & channel->key_bit))
		return;
	driver.pcm_keyed &= channel->key_mask;
}

/* The synthesizer's voice releases at the fastest, or pcm_fast_release. */
void fast_release(struct channel *channel)
{
	if (channel->chip_channel >= PCM_0)
	{
		pcm_fast_release(channel);
		return;
	}
	synth_fast_release(channel->chip_channel);
}

/* A sampler's voice's decay at 7F: silent at the next volume. */
void pcm_fast_release(struct channel *channel)
{
	channel->decay = 0x7F;
}

/* Unused: puts a synthesizer's channel's release rates back as its instrument had them (after
   fast_release). */
void restore_release(struct channel *channel)
{
	if (channel->chip_channel >= PCM_0)
		return;
	synth_release_rates(channel->chip_channel, channel->m1_release, channel->c1_release, channel->m2_release, channel->c2_release);
}

/* How deep the synthesizer's vibrato is. */
void set_lfo_pm_depth(uint8_t depth)
{
	synth_vibrato_depth(depth);
}

/* How deep the synthesizer's tremolo is. */
void set_lfo_am_depth(uint8_t depth)
{
	synth_tremolo_depth(depth);
}

/* How much the vibrato moves a synthesizer's channel, 0 to 7, kept in lfo_sensitivity (bits 4-6);
   nothing on the sampler's. */
void set_channel_pm_sensitivity(struct channel *channel, uint8_t sensitivity)
{
	if (channel->chip_channel >= PCM_0)
		return;
	channel->lfo_sensitivity = (channel->lfo_sensitivity & 3) | ((sensitivity & 7) << 4);
	synth_lfo_sensitivity(channel->chip_channel, channel->lfo_sensitivity);
}

/* How much the tremolo moves a synthesizer's channel, 0 to 3, kept in lfo_sensitivity (bits 0-1);
   nothing on the sampler's. */
void set_channel_am_sensitivity(struct channel *channel, uint8_t sensitivity)
{
	if (channel->chip_channel >= PCM_0)
		return;
	channel->lfo_sensitivity = (channel->lfo_sensitivity & 0x70) | (sensitivity & 3);
	synth_lfo_sensitivity(channel->chip_channel, channel->lfo_sensitivity);
}

/* How fast the vibrato and the tremolo go. */
void set_lfo_frequency(uint8_t frequency)
{
	synth_lfo_frequency(frequency);
}

/* The shape of the vibrato's and the tremolo's wave. */
void set_lfo_waveform(uint8_t waveform)
{
	synth_lfo_waveform(waveform);
}

/* The channel's pan: a synthesizer's voice's outputs (1 left, 2 right, 3 both, kept in connection), or a
   sampler's voice's place (1 left to 7 right), kept in pcm_pans_1 or pcm_pans_2. */
void set_pan(struct channel *channel, uint8_t pan)
{
	switch (channel->chip_channel)
	{
	case PCM_0:
		driver.pcm_pans_1 = (driver.pcm_pans_1 & 0x38) | pan;
		break;
	case PCM_1:
		driver.pcm_pans_1 = (driver.pcm_pans_1 & 7) | (pan << 3);
		break;
	case PCM_2:
		driver.pcm_pans_2 = (driver.pcm_pans_2 & 0x38) | pan;
		break;
	case PCM_3:
		driver.pcm_pans_2 = (driver.pcm_pans_2 & 7) | (pan << 3);
		break;
	default:
		channel->connection = (channel->connection & 0x3F) | (pan << 6) | (pan >> 2);
		synth_connection(channel->chip_channel, channel->connection);
		return;
	}
	sample_pan(channel->chip_channel, pan);
}

/* On FM_7, the synthesizer's noise off. */
void noise_off(struct channel *channel)
{
	if (channel->chip_channel != FM_7)
		return;
	synth_noise_off();
}

/* Unused: on FM_7, the synthesizer's noise on at the frequency given. */
void noise_on(struct channel *channel, uint8_t noise_frequency)
{
	if (channel->chip_channel != FM_7)
		return;
	synth_noise_on(noise_frequency | 0x80);
}

/* Whether the channel's sampler voice has ended; a synthesizer's channel says it has not. */
bool pcm_voice_ended(struct channel *channel)
{
	return channel->chip_channel >= PCM_0 && !(samples_playing() & channel->key_bit);
}

/* Unused: the next of program_bytes, over and over. */
uint8_t next_pointer_byte(void)
{
	uint8_t value = program_bytes[driver.byte_pointer];

	driver.byte_pointer++;
	return value;
}
