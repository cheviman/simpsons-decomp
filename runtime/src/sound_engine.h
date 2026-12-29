/**
 *    Name:        sound_engine.h
 *    Description: the sound engine's parts, between themselves (game/native_sound.h is what the game sees)
 *    Version:     0.1.0
 *    Created:     29-12-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    sound_bank.c       the assets into the engine's instruments, songs and tables
 *    sound_sequencer.c  the songs' tracks and their notes
 *    sound_scripts.c    the effects and the drums: what each does, tick by tick
 *    sound_synth.c      the synthesizer: a voice of four operators
 *    sound_mixer.c      the samples' voices, and the mix
 *    native_sound.c     the requests, the voices' owners, the tick
 */
#ifndef SOUND_ENGINE_H
#define SOUND_ENGINE_H

#include "game/native_sound.h"

/* 8 voices of the synthesizer, then 4 of samples; a song has a track for each */
#define SOUND_SYNTH_VOICES   8
#define SOUND_SAMPLE_VOICES  4
#define SOUND_VOICES         (SOUND_SYNTH_VOICES + SOUND_SAMPLE_VOICES)

/* The mix is made in blocks of 16 samples: what changes over time (the envelopes, the vibrato, the ticks) changes
   from one block to the next */
#define SOUND_BLOCK_SHIFT    4
#define SOUND_BLOCK          (1 << SOUND_BLOCK_SHIFT)

/* A tick when no song says otherwise, in ns */
#define SOUND_TICK_NS        2002470u

/* A volume is what is taken off: 0 the loudest, 7F silent. A pitch is in 64ths of a semitone (for the synthesizer:
   300 an octave, from the C#0 at 17.3 Hz), but a sample's: its length's divisor (sound_mixer.c) */
#define SOUND_SILENT         0x7Fu

/* ---- instruments ---- */

typedef struct
{
	uint8_t multiple;           /* the pitch times this; 0: half */
	int8_t detune;              /* -3 to 3, a little off by the pitch (sound_synth.c's DETUNE_STEPS) */
	uint16_t above;             /* 768ths of an octave over the voice's pitch */
	uint16_t level;             /* taken off its output: 0 to 1016, in 3/32 dB */
	uint16_t sustain;           /* where the decay gives way to the fade, the same unit */
	uint8_t attack, decay, fade, release;   /* the envelope's rates, 0 to 62 */
	uint8_t key_shift;          /* the higher the note the faster: a step every three semitones >> this, on every rate */
} synth_operator;

typedef struct
{
	uint8_t routing;            /* which operator bends which, and which are heard (sound_synth.c's ROUTINGS) */
	uint8_t feedback;           /* 0 none; 1 to 7, how much operator 1 bends itself */
	bool heard;                 /* it reaches the speakers (a few instruments do not) */
	synth_operator operators[4];
} synth_instrument;

typedef struct
{
	const int8_t *levels;       /* the sample */
	uint32_t count;
	uint16_t pitch;             /* its own */
	uint8_t level;              /* a volume, added to the voice's */
	uint8_t decay;              /* taken off more every 16 ticks after the key is off */
} sample_instrument;

/* ---- voices ---- */

typedef struct
{
	uint32_t phase, step;
	uint32_t attenuation;       /* the envelope, 16.16, in 3/32 dB */
	int32_t gain;               /* at the end of the last block, 0 to 65536 */
	uint8_t stage;              /* sound_synth.c's */
	uint8_t rates[4];           /* by stage, the key's part in */
} synth_wave;

typedef struct
{
	const synth_instrument *instrument;     /* NULL: none yet */
	uint16_t pitch;
	uint8_t volume;
	uint8_t vibrato;            /* 0 none, 1 to 7: how much of the song's vibrato */
	bool on;                    /* its key */
	bool heard;
	uint8_t routing;            /* the instrument's, or the one its pan has left it with */
	bool cut;                   /* the fastest release, until the next instrument */
	bool struck;                /* the key went on, and no block has been made since */
	bool retune;                /* the pitch or the instrument changed: the steps and the rates again */
	int16_t swing;              /* where the vibrato has the pitch, in its units */
	int16_t last[2];            /* operator 1's last two outputs */
	synth_wave waves[4];
} synth_voice;

typedef struct
{
	const sample_instrument *instrument;
	uint16_t pitch;
	uint8_t volume, pan;        /* pan: 0 silent, 1 left to 7 right */
	uint8_t decayed;
	bool held;                  /* its key */
	bool playing;
	uint32_t position, fraction, step;      /* the sample's place; fraction and step in 65536ths */
	int32_t gain_left, gain_right;
} sample_voice;

/* A sound the scripts play: an effect or a drum */
typedef struct
{
	uint16_t instrument;        /* the number in its asset's name (fm_patch_010BE, pcm_patch_02EB5) */
	uint16_t pitch;             /* 0: the sample's own */
	uint8_t pan;
	uint8_t quieter;            /* its volume's start */
	uint8_t wait;               /* ticks before it starts */
	const int16_t *script;      /* NULL: the instrument once */
} sound_event;

typedef enum { VOICE_FREE, VOICE_SCRIPT, VOICE_NOTE } voice_work;

typedef struct
{
	uint8_t number;             /* 0-7 the synthesizer's, 8-11 the samples' */
	uint8_t sound;              /* what has it (a request's number; 3F's argument), 0 nothing */
	uint8_t priority;
	voice_work work;            /* what moves it each tick */
	uint16_t pitch;
	/* its script */
	const sound_event *event;   /* until its wait is over */
	const int16_t *script;
	bool begun;
	uint16_t wait;              /* ticks to go */
	uint16_t slide_left;        /* ticks to go of a slide, and its step */
	int16_t slide;
	uint8_t depth;              /* the loops open, each its start and its turns to go (0: for ever) */
	struct
	{
		const int16_t *start;
		uint16_t left;
	} loops[3];
	bool replays;               /* its sample again whenever it ends */
	uint8_t place;              /* 7F's argument */
	uint8_t volume;
	/* what sounds: a synthesizer's voice or a sample's */
	synth_voice synth;
	sample_voice sample;
} sound_voice;

/* ---- songs ---- */

typedef enum
{
	STEP_REST,          /* x ticks' worth of time */
	STEP_NOTE,          /* value: 1 to 15, the semitone over the octave (a drum's number when a kit is on); x its time */
	STEP_OCTAVE,        /* value: semitones */
	STEP_KIT,           /* value: the drums' kit, 0 the instrument */
	STEP_TEMPO,         /* value: the time that goes by every 8 ticks */
	STEP_INSTRUMENT,    /* value: the bank's songs' instrument */
	STEP_VOLUME, STEP_GATE, STEP_DETUNE, STEP_PAN, STEP_RAMP, STEP_PRIORITY,    /* value */
	STEP_BEND,          /* value: the bank's pitch envelope */
	STEP_VIBRATO,       /* value: the bank's vibrato */
	STEP_JUMP,          /* x: the step it goes on at */
	STEP_JUMP_TURN,     /* value: the turn that jumps, the others go on; x where to */
	STEP_LOOP, STEP_NEXT, STEP_LOOP_2, STEP_NEXT_2,     /* value: the turns (0: 256); two loops, one in the other */
	STEP_PART,          /* value: the turns of the part at x, then on */
	STEP_PART_END,
	STEP_END
} step_kind;

typedef struct
{
	uint8_t kind;
	uint8_t value;
	uint16_t x;
} music_step;

/* A note's pitch over its time: every 'period' ticks a step, 'counts' of each of the four in turn */
typedef struct
{
	uint8_t period;
	uint8_t counts[4];
	int8_t steps[4];
} pitch_bend;

typedef struct
{
	uint8_t rate, depth;        /* rate: its high half an octave, its low half in it (sound_synth.c) */
	bool square;                /* else a triangle */
} vibrato_shape;

typedef struct
{
	uint8_t song;               /* 0: no track */
	uint8_t priority, volume, pan, gate, detune, octave, kit, tempo, ramp;
	const synth_instrument *synth;
	const sample_instrument *sample;
	int16_t transposition;      /* semitones: a sample's own key */
	pitch_bend bend;
	uint16_t place;             /* its next step */
	int32_t left;               /* the time to its next step: the tempo goes off it every 8 ticks */
	uint16_t gate_time;         /* the key goes off with this much left; 0: it is held into the next note */
	/* the note */
	uint8_t bend_stage, bend_timer, bend_count;
	uint8_t ramp_timer, ramp_step;
	/* where it goes back to */
	uint8_t jump_turn, loop_left, loop_2_left, part_left;
	uint16_t loop_start, loop_2_start, part_return;
} music_track;

/* ---- the bank (sound_bank.c) ---- */

typedef struct
{
	uint8_t synth_priorities[NATIVE_SOUND_SYNTH_LAST];          /* 01-38 */
	uint8_t voiced_priorities[NATIVE_SOUND_VOICED_COUNT];       /* 3F's */
	uint8_t sampled_priorities[0x40];                           /* 40-7F */
	struct
	{
		uint8_t pan, volume;
	} places[7];                /* 7F's, 1 to 7 */
} sound_tables;

extern sound_tables sound_bank;

const char *bank_load(void);

/* An instrument by its asset's number: never NULL after bank_load, which looks for every one the scripts and the
   songs name */
const synth_instrument *bank_synth(uint16_t number);
const sample_instrument *bank_sample(uint16_t number);

/* The songs' instruments by the number their steps give */
const synth_instrument *bank_song_synth(uint8_t index);
const sample_instrument *bank_song_sample(uint8_t index, int16_t *transposition);

/* The pitch of a note: 'key' semitones from the table's first */
uint16_t bank_synth_pitch(int key);
uint16_t bank_sample_pitch(int key);

/* A song's steps (one song's at a time: the ones before are gone) and where each of its 12 tracks starts; its tick
   in ns */
const music_step *bank_open_song(uint8_t song, uint16_t starts[SOUND_VOICES], uint32_t *tick_ns);
const pitch_bend *bank_bend(uint8_t index);
const vibrato_shape *bank_vibrato(uint8_t index);

/* ---- the scripts (sound_scripts.c) ---- */

/* The effect a request asks for, a kit's drum 1 to 15; NULL: there is none */
const sound_event *script_synth_effect(uint8_t sound);
const sound_event *script_voiced_effect(uint8_t index);
const sound_event *script_sampled_effect(uint8_t sound);
const sound_event *script_synth_drum(uint8_t kit, uint8_t drum);
const sound_event *script_sample_drum(uint8_t kit, uint8_t drum);

/* Whether a kit is one of the engine's */
bool script_has_kit(bool samples, uint8_t kit);

/* Every instrument the effects and the drums name, one at a time until 'each' says false */
bool script_instruments(bool (*each)(bool sample, uint16_t number));

/* A voice on an event, from its next tick on; and a tick of its script */
void script_start(sound_voice *voice, const sound_event *event);
void script_start_drum(sound_voice *voice, const sound_event *event);
void script_tick(sound_voice *voice);

/* ---- the sequencer (sound_sequencer.c) ---- */

extern music_track sequencer_tracks[SOUND_VOICES];

/* The song's 12 tracks from their start: its tick's length */
uint32_t sequencer_start(uint8_t song);
/* No track (a song's voices stay as they are); the first song that has one, 0: none */
void sequencer_stop(void);
uint8_t sequencer_song(void);
/* A voice's track, one tick; and its note's, while it has the voice */
void sequencer_track_tick(sound_voice *voice, uint8_t tick, uint8_t faded);
void sequencer_note_tick(sound_voice *voice, uint8_t tick, bool fading, uint8_t faded);

/* ---- voices (native_sound.c): what the scripts and the sequencer do to one ---- */

extern sound_voice sound_voices[SOUND_VOICES];

static inline bool voice_samples(const sound_voice *voice)
{
	return voice->number >= SOUND_SYNTH_VOICES;
}

static inline bool voice_has_music(const sound_voice *voice)
{
	return voice->sound >= NATIVE_SOUND_SONG_FIRST;
}

void voice_set_synth(sound_voice *voice, const synth_instrument *instrument);
void voice_set_sample(sound_voice *voice, const sample_instrument *instrument);
void voice_set_pitch(sound_voice *voice, uint16_t pitch);
void voice_set_volume(sound_voice *voice, uint8_t volume);
void voice_set_pan(sound_voice *voice, uint8_t pan);
void voice_key_on(sound_voice *voice);
void voice_key_off(sound_voice *voice);
/* The voice is quiet at once, and nobody's */
void voice_stop(sound_voice *voice);

/* ---- the synthesizer (sound_synth.c) ---- */

void synth_reset(uint32_t rate);
void synth_voice_reset(synth_voice *voice);
void synth_set_instrument(synth_voice *voice, const synth_instrument *instrument);
void synth_set_pitch(synth_voice *voice, uint16_t pitch);
void synth_set_pan(synth_voice *voice, uint8_t pan);
void synth_key_on(synth_voice *voice);
void synth_key_off(synth_voice *voice);
/* The key off, and the fastest release until the next instrument */
void synth_cut(synth_voice *voice);
/* The song's vibrato (NULL: none), and a block of its time */
void synth_set_vibrato(const vibrato_shape *shape);
void synth_vibrato_block(void);
/* A block of the voice added to 'mix' */
void synth_block(synth_voice *voice, int32_t mix[SOUND_BLOCK]);

/* ---- samples and mix (sound_mixer.c) ---- */

void sample_reset(uint32_t rate);
void sample_voice_reset(sample_voice *voice);
void sample_set_instrument(sample_voice *voice, const sample_instrument *instrument);
void sample_set_pitch(sample_voice *voice, uint16_t pitch);
void sample_set_volume(sample_voice *voice, uint8_t volume);
void sample_set_pan(sample_voice *voice, uint8_t pan);
void sample_key_on(sample_voice *voice);
void sample_key_off(sample_voice *voice);
void sample_cut(sample_voice *voice);
/* Its decay with the key off, every 16 ticks */
void sample_decay(sample_voice *voice);
/* A block of a voice added to the two sides */
void sample_block(sample_voice *voice, int32_t left[SOUND_BLOCK], int32_t right[SOUND_BLOCK]);
/* A block of every voice, stereo */
void mixer_block(int16_t output[2 * SOUND_BLOCK]);

#endif
