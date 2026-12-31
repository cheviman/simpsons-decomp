/**
 *    Name:        layer.h
 *    Description: the sound layer: what the sound program plays, with no chip in it
 *    Version:     0.1.0
 *    Created:     30-12-2026
 *    Modified:    31-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The decompiled sound program (src/sound) calls these, one for each thing it did to the arcade's sound chips. The
 *    game plays them on voices of its own: a synthesizer's (runtime/src/sound_synth.c) and a sampler's
 *    (runtime/src/sound_sampler.c); a port can give them to its hardware instead. Which runs of the original's code each one
 *    stands for: sound_symbols.txt's event lines.
 *    A voice is a number: 0 to 7 the synthesizer's, 8 to 11 the sampler's.
 */
#ifndef SOUND_LAYER_H
#define SOUND_LAYER_H

#include <stdint.h>

struct fm_patch;    /* (sound.h: an instrument's connection, and six bytes for each of its operators M1, C1, M2, C2) */
struct sample;      /* (... a sample's pitch and its levels) */

/* ---- the synthesizer: eight voices of four operators ---- */

/* The voice's instrument, all of it but its operators' levels */
void synth_instrument(uint8_t voice, const struct fm_patch *patch);

/* How much is taken off an operator (0 M1, 1 M2, 2 C1, 3 C2), 0 to 7F, 3/4 dB each */
void synth_level(uint8_t voice, uint8_t operator_number, uint8_t attenuation);

/* The note: 'key_code' the octave in bits 4-6 and the semitone from C# in bits 0-3, which skip 3, 7, B and F; 'fraction'
   the 64ths of a semitone over it in its six high bits */
void synth_pitch(uint8_t voice, uint8_t key_code, uint8_t fraction);

void synth_key_on(uint8_t voice);
void synth_key_off(uint8_t voice);

/* The fastest release there is on the four operators, until the next instrument; and each operator's own back (a patch's
   byte: the sustain's level in bits 4-7, the release in bits 0-3) */
void synth_fast_release(uint8_t voice);
void synth_release_rates(uint8_t voice, uint8_t m1, uint8_t c1, uint8_t m2, uint8_t c2);

/* How the operators bend each other (bits 0-2), how much M1 bends itself (bits 3-5) and whether the voice is heard: bit 6
   its left output, which the board has wired to both speakers, bit 7 the right one, wired to none */
void synth_connection(uint8_t voice, uint8_t connection);

/* The one wave all the voices share: its rate (a floating number: four bits and their exponent), its shape (0 a ramp,
   1 square, 2 triangle), how deep it moves the pitch and the level, and how much of it a voice takes (the pitch in bits
   4-6, the level in bits 0-1) */
void synth_lfo_frequency(uint8_t frequency);
void synth_lfo_waveform(uint8_t waveform);
void synth_vibrato_depth(uint8_t depth);
void synth_tremolo_depth(uint8_t depth);
void synth_lfo_sensitivity(uint8_t voice, uint8_t sensitivity);

/* Voice 7's noise in place of its last operator: every effect turns it off, and nothing turns it on */
void synth_noise_on(uint8_t frequency);
void synth_noise_off(void);

/* ---- the sampler: four voices ---- */

/* The four voices off, as the program starts */
void sampler_reset(void);

/* A voice's sample, at its own pitch */
void sample_choose(uint8_t voice, const struct sample *sample);

/* How loud, 0 to 7F; how fast: 3579545 / (1000 - pitch) levels a second, in hex; where, 0 nowhere, 1 the left to 7 the
   right */
void sample_volume(uint8_t voice, uint8_t volume);
void sample_pitch(uint8_t voice, uint16_t pitch);
void sample_pan(uint8_t voice, uint8_t pan);

/* From the sample's start, once; and off */
void sample_start(uint8_t voice);
void sample_stop(uint8_t voice);

#endif
