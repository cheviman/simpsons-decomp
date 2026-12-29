/**
 *    Name:        native_sound.h
 *    Description: the game's sound engine: its songs and effects from the assets, played by the engine's own
 *                 sequencer, synthesizer, samples and mixer
 *    Version:     0.1.0
 *    Created:     29-12-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    There is no sound program, no chip and no register behind it: docs/native_sound.md says how it is made and where
 *    each number comes from. It works on integers alone, reads the assets a byte at a time (no byte order), and makes
 *    its output at the rate it is asked for.
 *    The engine moves when its samples are taken (native_sound_render): a request waits for the next of its ticks
 *    (about 2 ms), one request a tick.
 */
#ifndef GAME_NATIVE_SOUND_H
#define GAME_NATIVE_SOUND_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The sounds a request names, by their numbers */
#define NATIVE_SOUND_STOP_ALL       0x00u   /* everything stops, but the effects of the highest priorities */
#define NATIVE_SOUND_SYNTH_FIRST    0x01u   /* 01-38: the synthesizer's effects */
#define NATIVE_SOUND_SYNTH_LAST     0x38u
#define NATIVE_SOUND_VOICED         0x3Fu   /* 3F: the sampled effect 00-3B its argument picks */
#define NATIVE_SOUND_VOICED_COUNT   0x3Cu
#define NATIVE_SOUND_SAMPLED_FIRST  0x40u   /* 40-7E: the sampled effects */
#define NATIVE_SOUND_PLACED         0x7Fu   /* 7F: a sampled effect that goes on at the place (1 to 7, right to left) its
                                               argument says; asked again it moves there, and 0 stops it */
#define NATIVE_SOUND_SONG_FIRST     0x80u   /* 80-AF: the songs, at once */
#define NATIVE_SOUND_SONG_LAST      0xAFu
#define NATIVE_SOUND_SONG_COUNT     (NATIVE_SOUND_SONG_LAST - NATIVE_SOUND_SONG_FIRST + 1u)
#define NATIVE_SOUND_NEXT_SONG      0xC0u   /* C0-EF: the same songs, after the one that plays has faded */

/* The songs, the instruments and the effects from the assets the game has loaded (game/assets.h): NULL, or what is
   wrong with them */
const char *native_sound_load(void);

/* The engine from its start, silent, its output at 'rate' stereo samples a second (8000 to 96000) */
void native_sound_reset(uint32_t rate);
uint32_t native_sound_rate(void);

/* Asks for a sound. For 3F and 7F the argument is what they say; for any other sound, how many of the numbers after
   it start as well (a song is not one number: its 12 tracks start together). It is lost when 16 already wait */
void native_sound_request(uint8_t sound, uint8_t argument);

/* The sampled effects stop at once, before the next tick */
void native_sound_stop_samples(void);

/* The music fades out and stops */
void native_sound_fade_out(void);

/* Whether a sound is playing: a song while one of its tracks goes on; 3F by its argument */
bool native_sound_playing(uint8_t sound, uint8_t argument);

/* The song that plays (80-AF), 0 for none */
uint8_t native_sound_song(void);

/* The next 'count' stereo samples (left, right) */
void native_sound_render(int16_t *output, size_t count);

/* A hash of what the engine is doing (its tracks, its voices, the fade): two builds on two machines give the same one
   after the same requests and samples */
uint64_t native_sound_state_hash(void);

#ifdef __cplusplus
}
#endif

#endif
