/**
 *    Name:        native_sound.h
 *    Description: the game's sound: the decompiled sound program, and the voices that play what it says
 *    Version:     0.2.0
 *    Created:     29-12-2026
 *    Modified:    31-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The songs and the effects are played by the program the arcade had for it, decompiled (src/sound), its data from the
 *    assets. What it did to the sound chips goes to a synthesizer and a sampler of the game's own (sound/layer.h). There is
 *    no processor and no chip behind it: docs/native_sound.md says how it is made. It works on integers alone, and makes its
 *    output at the rate it is asked for.
 *    It moves when its samples are taken (native_sound_render).
 */
#ifndef GAME_NATIVE_SOUND_H
#define GAME_NATIVE_SOUND_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The sound program's data from the assets the game has loaded (game/assets.h): NULL, or what is wrong with it */
const char *native_sound_load(void);

/* The sound as at power on, silent, its output at 'rate' stereo samples a second (8000 to 96000). The program takes
   its first request some two seconds later, as it did */
void native_sound_reset(uint32_t rate);
uint32_t native_sound_rate(void);

/* Asks the program for something, as the arcade's main processor did (src/sound/main.c: sound_command, start_sound): 00
   everything stops, 01-38 the synthesizer's effects, 3F the sampled effect its argument picks, 40-7E the sampled effects,
   7F one that goes on where its argument says, 80-AF the songs, C0-EF the same after the one that plays has faded, F0-F7
   and FE what only the power-on test and the test mode asked, FD the music fades out, FF the program starts again. It is
   taken within a pass, some 2 ms; one asked for before that takes its place */
void native_sound_ask(uint8_t request, uint8_t argument);

/* What the program has answered to F0-F7 and FE, and in the high byte the argument the request had */
uint16_t native_sound_answer(void);

/* The next 'count' stereo samples (left, right) */
void native_sound_render(int16_t *output, size_t count);

/* A hash of the program's memory and of which voices sound: two builds on two machines give the same one after the same
   requests and samples */
uint64_t native_sound_state_hash(void);

#ifdef __cplusplus
}
#endif

#endif
