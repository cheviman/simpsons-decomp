/**
 *    Name:        main.c
 *    Description: what the game asks for, the start of a song and of an effect, and the passes
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    31-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the sound program decompiled into C by
 *    tools/decompile_sound.py, with the names of sound_symbols.txt.
 */
#include "sound.h"

/* The channel, from one to another, that already plays a sound: NULL if none does */
static struct channel *channel_playing(uint8_t sound, int first, int last)
{
	for (int number = first; number <= last; number++)
	{
		if (driver.channels[number].sound == sound)
			return &driver.channels[number];
	}
	return NULL;
}

/* The channel, from one to another, that a new sound may take: the last of those of the lowest priority */
static struct channel *channel_to_take(int first, int last)
{
	struct channel *channel = &driver.channels[first];

	for (int number = first + 1; number <= last; number++)
	{
		if (driver.channels[number].priority <= channel->priority)
			channel = &driver.channels[number];
	}
	return channel;
}

/* What the game asks for: a command and its argument (unless held_command holds one, which nothing
   sets). F0 answers 0x30, F1 to F7 hand back self_test_failures and the bytes of the three sums, FE adds
   the samples up again, FF resets; while the self test of the memory has failed nothing else runs
   (self_test_failed); F8 counts in command_f8_count, FD fades the music out. 3F starts the effect of
   effect_handlers_2 the argument picks on a sampler's channel, 7F hands the argument to the channel
   playing effect 7F, or starts the effect with it when none plays it and it is not 0; any other command
   goes to start_sound, and so do as many commands after it as the argument says. */
void sound_command(void)
{
	uint16_t request = driver.held_command;

	if (request == 0)
		request = sound_request();
	uint8_t argument = request >> 8;
	uint8_t command = request;
	switch (command)
	{
	case 0xF0:
		sound_answer((argument << 8) | 0x30);
		break;
	case 0xF1:
		sound_answer((argument << 8) | self_test_failures);
		break;
	case 0xF2:
		sound_answer((argument << 8) | (program_rom_sum & 0xFF));
		break;
	case 0xF3:
		sound_answer((argument << 8) | (program_rom_sum >> 8));
		break;
	case 0xF4:
		sound_answer((argument << 8) | (sample_rom_1_sum & 0xFF));
		break;
	case 0xF5:
		sound_answer((argument << 8) | (sample_rom_1_sum >> 8));
		break;
	case 0xF6:
		sound_answer((argument << 8) | (sample_rom_2_sum & 0xFF));
		break;
	case 0xF7:
		sound_answer((argument << 8) | (sample_rom_2_sum >> 8));
		break;
	case 0xFE:
		check_samples();
		return;
	case 0xFF:
		sound_reset();
		return;
	}
	if (self_test_failures & 1)
	{
		self_test_failed();
		return;
	}
	if (command >= 0xF0)
	{
		if (command == 0xF8)
			driver.command_f8_count++;
		if (command == 0xFD)
		{
			driver.fade = 1;
			driver.fade_period = 0x20;
			driver.fade_timer = 0x20;
		}
		return;
	}
	if (command == 0x3F)
	{
		if (argument >= 0x3C)
			return;
		struct channel *channel = channel_playing(argument, PCM_0, PCM_3);
		if (channel == NULL)
			channel = channel_to_take(PCM_0, PCM_3);
		uint8_t priority = effect_priorities_2[argument];
		if (priority < channel->priority)
			return;
		channel->sound = argument;
		channel->priority = priority;
		channel->handler = effect_handlers_2[argument];
		key_off(channel);
		set_attenuation(channel, 0);
		return;
	}
	if (command != 0x7F)
	{
		for (int number = 0; number <= argument; number++)
			start_sound(command + number);
		return;
	}
	struct channel *channel = channel_playing(command, PCM_0, PCM_3);
	if (channel != NULL)
	{
		channel->position = sound_request_argument();
		return;
	}
	if (sound_request_argument() == 0)
		return;
	channel = channel_to_take(PCM_0, PCM_3);
	uint8_t priority = effect_priorities_40[command - 0x40];
	if (priority < channel->priority)
		return;
	channel->sound = command;
	channel->priority = priority;
	channel->handler = effect_handlers_40[command - 0x40];
	key_off(channel);
	set_attenuation(channel, 0);
	channel->position = sound_request_argument();
}

/* A command 00 to EF. 00: stop_all_channels. 01-38: an effect of the synthesizer's, on the channel
   already playing it, else on the one of the lowest priority if the effect's (effect_priorities) is not
   below it: its sound and priority, its handler from effect_handlers, the loudest volume, no vibrato,
   keyed off, released at the fastest, no noise. 3C-3F: the unused group on FM_7 (no such command is
   sent). 40-7E: an effect of the sampler's, the same way on its channels (effect_priorities_40,
   effect_handlers_40). 80-AF: start_song. C0-EF: the song 40 below, at once when no channel plays music,
   else once the music has faded out (fade, fade_next_song). */
void start_sound(uint8_t sound)
{
	if (sound >= 0xC0)
	{
		for (int number = 0; number < CHANNELS; number++)
		{
			if (music_channel_song(&driver.channels[number]))
			{
				driver.fade_next_song = sound - 0x40;
				driver.fade = 1;
				driver.fade_period = 8;
				driver.fade_timer = 8;
				return;
			}
		}
		start_song(sound - 0x40);
		return;
	}
	if (sound >= 0x80)
	{
		start_song(sound);
		return;
	}
	if (sound >= 0x40)
	{
		struct channel *channel = channel_playing(sound, PCM_0, PCM_3);

		if (channel == NULL)
		{
			channel = channel_to_take(PCM_0, PCM_3);
			uint8_t priority = effect_priorities_40[sound - 0x40];
			if (priority < channel->priority)
				return;
			channel->sound = sound;
			channel->priority = priority;
		}
		channel->handler = effect_handlers_40[sound - 0x40];
		key_off(channel);
		set_attenuation(channel, 0);
		return;
	}
	if (sound >= 0x3C)
	{
		struct channel *channel = &driver.channels[FM_7];
		uint8_t priority = unused_effect_priorities[sound - 0x3C] << 1;

		if (priority < channel->priority)
			return;
		channel->sound = sound;
		channel->priority = priority;
		channel->handler = unused_effect_handlers[sound - 0x3C];
		channel->attenuation = 0;
		set_channel_am_sensitivity(channel, 0);
		set_channel_pm_sensitivity(channel, 0);
		key_off(channel);
		fast_release(channel);
		set_attenuation(channel, 0);
		return;
	}
	if (sound == 0)
	{
		stop_all_channels();
		return;
	}
	if (sound >= 0x39)
		return;
	struct channel *channel = channel_playing(sound, FM_0, FM_7);
	if (channel == NULL)
	{
		channel = channel_to_take(FM_0, FM_7);
		uint8_t priority = effect_priorities[sound - 1];
		if (priority < channel->priority)
			return;
		channel->sound = sound;
		channel->priority = priority;
	}
	channel->handler = effect_handlers[sound - 1];
	channel->attenuation = 0;
	set_channel_am_sensitivity(channel, 0);
	set_channel_pm_sensitivity(channel, 0);
	key_off(channel);
	fast_release(channel);
	noise_off(channel);
	set_attenuation(channel, 0);
}

/* Command 00: stops every channel but those of priority C0 or more (stop_channel_unless_kept), then the
   music (stop_music). */
void stop_all_channels(void)
{
	for (int number = 0; number < CHANNELS; number++)
		stop_channel_unless_kept(&driver.channels[number]);
	stop_music();
}

/* The music off on the 12 channels (stop_music_channel) and the fade cleared: at the fade's end, and
   after command 00. */
void stop_music(void)
{
	for (int number = 0; number < CHANNELS; number++)
		stop_music_channel(&driver.channels[number]);
	driver.fade = 0;
	driver.fade_attenuation = 0;
	driver.fade_timer = 0;
	driver.fade_next_song = 0;
	driver.fade_hold = 0;
}

/* stop_channel, unless the channel's priority is C0 or more (effects 40 to 42). */
void stop_channel_unless_kept(struct channel *channel)
{
	if (channel->priority >= 0xC0)
		return;
	stop_channel(channel);
}

/* A song, commands 80-AF: each channel starts its track (start_music_track), and the fade is cleared. */
void start_song(uint8_t song)
{
	if (song >= FIRST_SONG + SONGS)
		return;
	const struct song *tracks = &songs[song - FIRST_SONG];
	for (int number = 0; number < CHANNELS; number++)
		start_music_track(tracks->data + tracks->tracks[number], &driver.channels[number], song);
	driver.fade = 0;
	driver.fade_attenuation = 0;
	driver.fade_timer = 0;
	driver.fade_next_song = 0;
	driver.fade_hold = 0;
}

/* Everything at its start: the state cleared, each channel with its number and the sampler's with the
   bits of their voices; then, unless the self test of the memory failed, every channel stops: the passes
   follow (sound_main_loop). */
void sound_main(void)
{
	memset(&driver, 0, sizeof(driver));
	sampler_reset();
	for (int number = 0; number < CHANNELS; number++)
		driver.channels[number].chip_channel = number;
	for (int number = 0; number <= PCM_3 - PCM_0; number++)
	{
		struct channel *channel = &driver.channels[PCM_0 + number];

		channel->key_bit = 1 << number;
		channel->key_mask = ~channel->key_bit;
		channel->kadpcm_bit = 0x10 << number;
		channel->kadpcm_mask = ~channel->kadpcm_bit;
	}
	if (self_test_failures & 1)
	{
		self_test_failed();
		return;
	}
	stop_all_channels();
}

/* The self test of the memory failed: nothing but the game's commands from here on, which end here
   again. */
void self_test_failed(void)
{
	for (;;)
	{
		take_request();
	}
}

/* A pass, about 500 a second: runs the synthesizer's 8 channels (run_channel) and the sampler's 4
   (run_pcm_channel); the fade between songs (every fade_period passes fade_attenuation one more: at 48
   fade_next_song starts, at 127 the music stops; a fade other than 1 only counts fade_hold down); then
   the game's command, if one waits, sound_command again if command_held says so (nothing sets it), and
   pass_count. */
void sound_main_loop(void)
{
	for (int number = FM_0; number <= FM_7; number++)
		run_channel(&driver.channels[number]);
	for (int number = PCM_0; number <= PCM_3; number++)
		run_pcm_channel(&driver.channels[number]);
	if (driver.fade == 1)
	{
		driver.fade_timer--;
		if (driver.fade_timer == 0)
		{
			driver.fade_timer = driver.fade_period;
			driver.fade_attenuation++;
			if (driver.fade_attenuation == 0x7F)
				stop_music();
			else if (driver.fade_attenuation == 0x30 && driver.fade_next_song != 0)
				start_song(driver.fade_next_song);
		}
	}
	else if (driver.fade != 0)
	{
		driver.fade_hold--;
		if (driver.fade_hold == 0)
			driver.fade = 0;
	}
	take_request();
	if (driver.command_held)
	{
		driver.command_held = false;
		sound_command();
	}
	driver.pass_count++;
}

/* A pass of a sampler's channel: on one in 16 (its own, by its number), while its voice is not keyed,
   the decay one decay_step quieter (up to 7F) and update_volume; then run_channel. */
void run_pcm_channel(struct channel *channel)
{
	if ((driver.pass_count & 0xF) == channel->chip_channel && !(driver.pcm_keyed & channel->key_bit))
	{
		channel->decay += channel->decay_step;
		if (channel->decay > 0x7F)
			channel->decay = 0x7F;
		update_volume(channel);
	}
	run_channel(channel);
}

/* A channel's pass: its music (music_tick), then its handler. */
void run_channel(struct channel *channel)
{
	music_tick(channel);
	channel->handler(channel);
}
