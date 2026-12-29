/**
 *    Name:        sound_sequencer.c
 *    Description: the sound engine's sequencer: a song's 12 tracks, each on its voice
 *    Version:     0.1.0
 *    Created:     29-12-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    A track is a list of steps (sound_bank.c makes them from the song's MIDI file as the assets give it). A track moves
 *    once every 8 ticks, each on its own of the 8: its time goes down by the tempo, and what is due is read: the steps
 *    that take no time, up to a note or a rest that lasts past the present. A tempo of 64 is
 *    64 of a length's units every 8 ticks, about 16 ms; the shortest length is 32, the longest 3072.
 *    A track has its voice while nothing of a higher priority does: an effect takes the voice, the track goes on in
 *    silence, and its next note takes the voice back once the effect is over.
 */
#include "sound_engine.h"

#include <string.h>

music_track sequencer_tracks[SOUND_VOICES];

static const music_step *g_steps;
static uint8_t g_song;

/* A note's gate: the parts of its length, a half by the highest bit to a 256th by the lowest, the key is off for before
   the next; never none when the gate asks for some */
static uint16_t gate_time(uint16_t length, uint8_t gate)
{
	uint16_t time = 0;

	if (gate == 0)
		return 0;
	for (int part = 1; part <= 8; part++)
		if (gate & (0x100 >> part))
			time = (uint16_t)(time + (length >> part));
	return time ? time : 1;
}

static uint8_t faded_volume(const music_track *track, uint8_t faded)
{
	const uint8_t volume = (uint8_t)(track->volume + faded);

	return volume & 0x80u ? SOUND_SILENT : volume;
}

/* The track's instrument on its voice */
static void take_instrument(sound_voice *voice, const music_track *track)
{
	if (voice_samples(voice))
		voice_set_sample(voice, track->sample);
	else
		voice_set_synth(voice, track->synth);
}

/* A drum of the kit in place of a note */
static void strike(sound_voice *voice, music_track *track, uint8_t drum, uint8_t faded)
{
	const sound_event *event = voice_samples(voice) ? script_sample_drum(track->kit, drum)
		: script_synth_drum(track->kit, drum);

	track->gate_time = 1;
	voice_key_off(voice);
	voice_set_volume(voice, faded_volume(track, faded));
	voice->synth.vibrato = 0;
	voice->sound = track->song;
	voice->priority = track->priority;
	script_start_drum(voice, event);
}

/* The note a step gives, on the voice */
static void play(sound_voice *voice, music_track *track, uint8_t semitone, uint8_t faded)
{
	bool tied;
	int key;

	if (track->priority < voice->priority)
		return;
	if (track->kit)
	{
		strike(voice, track, semitone, faded);
		return;
	}
	if (!voice_has_music(voice))
	{
		take_instrument(voice, track);
		voice_set_volume(voice, faded_volume(track, faded));
		voice_set_pan(voice, track->pan);
	}
	/* a note whose key never went off is tied to this one: only its pitch changes */
	tied = track->gate_time == 0;
	track->gate_time = gate_time((uint16_t)track->left, track->gate);
	key = (semitone + track->octave) & 0x7F;
	voice_set_pitch(voice, (uint16_t)((voice_samples(voice) ? bank_sample_pitch(key + track->transposition)
		: bank_synth_pitch(key)) + track->detune));
	voice->sound = track->song;
	voice->priority = track->priority;
	voice->work = VOICE_NOTE;
	track->bend_stage = 0;
	if (tied)
		return;
	voice_key_off(voice);
	track->ramp_timer = track->ramp;
	track->ramp_step = 0;
	voice->synth.vibrato = 0;
	voice_key_on(voice);
	track->bend_timer = track->bend.period;
	track->bend_count = track->bend.counts[0];
}

/* A step that takes no time; false when the track is over */
static bool command(sound_voice *voice, music_track *track, const music_step *step, uint8_t faded)
{
	switch (step->kind)
	{
	case STEP_OCTAVE:
		track->octave = step->value;
		break;
	case STEP_KIT:
		track->kit = step->value;
		break;
	case STEP_TEMPO:
		track->tempo = step->value;
		break;
	case STEP_INSTRUMENT:
		if (voice_samples(voice))
			track->sample = bank_song_sample(step->value, &track->transposition);
		else
			track->synth = bank_song_synth(step->value);
		if (voice_has_music(voice))
		{
			take_instrument(voice, track);
			voice_set_pan(voice, track->pan);
		}
		break;
	case STEP_VOLUME:
		track->volume = step->value;
		if (voice_has_music(voice))
			voice_set_volume(voice, faded_volume(track, faded));
		break;
	case STEP_GATE:
		track->gate = step->value;
		break;
	case STEP_DETUNE:
		track->detune = step->value;
		break;
	case STEP_PAN:
		track->pan = step->value;
		if (voice_has_music(voice))
			voice_set_pan(voice, step->value);
		break;
	case STEP_RAMP:
		track->ramp = step->value;
		break;
	case STEP_PRIORITY:
		track->priority = step->value;
		if (voice_has_music(voice))
			voice->priority = step->value;
		break;
	case STEP_BEND:
		track->bend = *bank_bend(step->value);
		break;
	case STEP_VIBRATO:
		synth_set_vibrato(bank_vibrato(step->value));
		break;
	case STEP_JUMP:
		track->place = step->x;
		break;
	case STEP_JUMP_TURN:
		if (++track->jump_turn == step->value)
		{
			track->jump_turn = 0;
			track->place = step->x;
		}
		break;
	case STEP_LOOP:
		track->loop_left = step->value;
		track->loop_start = track->place;
		break;
	case STEP_NEXT:
		if (--track->loop_left)
			track->place = track->loop_start;
		break;
	case STEP_LOOP_2:
		track->loop_2_left = step->value;
		track->loop_2_start = track->place;
		break;
	case STEP_NEXT_2:
		if (--track->loop_2_left)
			track->place = track->loop_2_start;
		break;
	case STEP_PART:
		track->part_left = step->value;
		track->part_return = track->place;
		track->place = step->x;
		break;
	case STEP_PART_END:
		/* again from its start, which its call says, or on after the call */
		track->place = track->part_return;
		if (--track->part_left)
			track->place = g_steps[track->part_return - 1u].x;
		break;
	default:
		/* the end: the voice is free, its last note left to ring (its time is a note's again, so that no gate ends it) */
		track->song = 0;
		track->left += 0x10000;
		if (voice_has_music(voice))
		{
			voice->sound = 0;
			voice->priority = 0;
		}
		return false;
	}
	return true;
}

void sequencer_track_tick(sound_voice *voice, uint8_t tick, uint8_t faded)
{
	music_track *track = &sequencer_tracks[voice->number];

	if (!track->song || ((voice->number ^ tick) & 7u))
		return;
	track->left -= track->tempo;
	if (track->left > 0)
		return;
	for (;;)
	{
		const music_step *step = &g_steps[track->place++];

		if (step->kind == STEP_REST)
		{
			track->left += step->x;
			if (track->left <= 0)
				continue;
			track->gate_time = 1;
			if (voice_has_music(voice))
				voice_key_off(voice);
			return;
		}
		if (step->kind == STEP_NOTE)
		{
			/* (its time is 16 bits: 1 to 65536 are left, whatever is behind) */
			track->left = (int32_t)(uint16_t)(track->left + step->x - 1) + 1;
			play(voice, track, step->value, faded);
			return;
		}
		if (!command(voice, track, step, faded))
			return;
	}
}

void sequencer_note_tick(sound_voice *voice, uint8_t tick, bool fading, uint8_t faded)
{
	music_track *track = &sequencer_tracks[voice->number];

	/* the vibrato comes in by steps */
	if (track->ramp_timer && --track->ramp_timer == 0)
	{
		voice->synth.vibrato = ++track->ramp_step & 7u;
		if (track->ramp_step != 7)
			track->ramp_timer = track->ramp;
	}
	if ((tick & 15u) == voice->number)
	{
		if (fading)
			voice_set_volume(voice, faded_volume(track, faded));
		if (track->left <= track->gate_time)
			voice_key_off(voice);
	}
	/* the pitch's bend */
	if (track->bend_stage < 4 && track->bend_timer && --track->bend_timer == 0)
	{
		track->bend_timer = track->bend.period;
		voice_set_pitch(voice, (uint16_t)(voice->pitch + track->bend.steps[track->bend_stage]));
		if (--track->bend_count == 0 && ++track->bend_stage < 4)
			track->bend_count = track->bend.counts[track->bend_stage];
	}
}

uint32_t sequencer_start(uint8_t song)
{
	uint16_t starts[SOUND_VOICES];
	uint32_t tick_ns;

	g_steps = bank_open_song(song, starts, &tick_ns);
	g_song = song;
	for (int index = 0; index < SOUND_VOICES; index++)
	{
		music_track *track = &sequencer_tracks[index];

		memset(track, 0, sizeof(*track));
		track->song = song;
		track->tempo = 1;
		track->left = 1;
		track->gate_time = 1;
		track->place = starts[index];
	}
	return tick_ns;
}

void sequencer_stop(void)
{
	for (int index = 0; index < SOUND_VOICES; index++)
		sequencer_tracks[index].song = 0;
}

uint8_t sequencer_song(void)
{
	for (int index = 0; index < SOUND_VOICES; index++)
		if (sequencer_tracks[index].song)
			return g_song;
	return 0;
}
