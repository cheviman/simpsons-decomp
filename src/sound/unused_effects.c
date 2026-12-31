/**
 *    Name:        unused_effects.c
 *    Description: a group of four FM effects that no command the game sends reaches
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    31-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the sound program decompiled into C by
 *    tools/decompile_sound.py, with the names of sound_symbols.txt.
 */
#include "sound.h"

/* Unused: command 3C's handler. Loads unused_effect_3c_patch on FM channel 7, the noise on at frequency
   0, and keys on pitch 0x800: 32 steps of 16 passes (unused_effect_3c_slide). */
void unused_effect_3c(struct channel *channel)
{
	load_patch(unused_effect_3c_patch, channel);
	channel->noise_frequency = 0;
	noise_on(channel, 0);
	channel->pitch = 0x800;
	set_pitch(0x800, channel);
	key_on(channel);
	channel->count = 0x10;
	set_channel_handler(unused_effect_3c_slide, channel);
}

/* The pitch a 16th of a semitone higher each pass, 2 semitones higher while the noise's frequency is
   odd; every 16 passes the noise's frequency one higher (noise_on), and stop_channel when it reaches 32. */
void unused_effect_3c_slide(struct channel *channel)
{
	channel->pitch += 4;
	uint16_t pitch = channel->pitch;
	if (channel->noise_frequency & 1)
		pitch += 0x80;
	set_pitch(pitch, channel);
	channel->count--;
	if (channel->count != 0)
		return;
	channel->count = 0x10;
	uint8_t noise_frequency = channel->noise_frequency + 1;
	if (noise_frequency >= 0x20)
	{
		stop_channel(channel);
		return;
	}
	channel->noise_frequency = noise_frequency;
	noise_on(channel, noise_frequency);
}

/* Unused: command 3D's handler. Loads unused_effect_3d_patch on FM channel 7, the noise on at frequency
   10, and keys on at the pitch the channel has: unused_effect_3d_lower_noise. */
void unused_effect_3d(struct channel *channel)
{
	load_patch(unused_effect_3d_patch, channel);
	channel->noise_frequency = 0xA;
	noise_on(channel, 0xA);
	key_on(channel);
	channel->count = 0x10;
	set_channel_handler(unused_effect_3d_lower_noise, channel);
}

/* Every 16 passes the noise's frequency one lower (noise_on); stop_channel when it reaches 0. */
void unused_effect_3d_lower_noise(struct channel *channel)
{
	channel->count--;
	if (channel->count != 0)
		return;
	channel->count = 0x10;
	channel->noise_frequency--;
	if (channel->noise_frequency == 0)
	{
		stop_channel(channel);
		return;
	}
	noise_on(channel, channel->noise_frequency);
}

/* Unused: command 3E's handler. Loads unused_effect_3e_patch on FM channel 7, the noise on at frequency
   18, and keys on at the pitch the channel has, for 1024 passes (unused_effect_3e_end). */
void unused_effect_3e(struct channel *channel)
{
	load_patch(unused_effect_3e_patch, channel);
	noise_on(channel, 0x12);
	key_on(channel);
	channel->passes = 0x400;
	set_channel_handler(unused_effect_3e_end, channel);
}

/* Counts down the 1024 passes, then stop_channel. */
void unused_effect_3e_end(struct channel *channel)
{
	channel->passes--;
	if (channel->passes != 0)
		return;
	stop_channel(channel);
}

/* Unused: the handler start_sound has for 3F; a command 3F is a sampled effect instead (sound_command),
   and only the argument of a lower command could get here. Loads unused_effect_3f_patch on FM channel 7,
   the noise on at frequency 31, and keys on at the pitch the channel has, for 5632 passes
   (unused_effect_3f_step). */
void unused_effect_3f(struct channel *channel)
{
	load_patch(unused_effect_3f_patch, channel);
	noise_on(channel, 0x1F);
	key_on(channel);
	channel->passes = 0x1600;
	set_channel_handler(unused_effect_3f_step, channel);
}

/* After the 5632 passes (unused_effect_3f_update), key off and 512 passes of unused_effect_3f_end. */
void unused_effect_3f_step(struct channel *channel)
{
	if (!unused_effect_3f_update(channel))
		return;
	key_off(channel);
	channel->passes = 0x200;
	set_channel_handler(unused_effect_3f_end, channel);
}

/* Counts down the 512 passes (unused_effect_3f_update), then stop_channel. */
void unused_effect_3f_end(struct channel *channel)
{
	if (!unused_effect_3f_update(channel))
		return;
	stop_channel(channel);
}

/* Counts the passes down and tells whether they ran out. */
bool unused_effect_3f_update(struct channel *channel)
{
	channel->passes--;
	return channel->passes == 0;
}
