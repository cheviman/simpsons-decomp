/**
 *    Name:        game.h
 *    Description: the game as the ports run it: its assets, its reset, its frames, its picture, its sound, its state
 *    Version:     0.2.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    A port (ports/sdl2, the game's headless) loads the assets, resets the game, sets game_frame_done and runs it
 *    (game_run, which does not come back). Each time the game waits for its next frame the runtime draws the screen and
 *    takes the sprites, and calls game_frame_done: there the port closes the frame's sound (game_end_frame), sets the
 *    controls (game_controls, game/cabinet.h), shows the picture and takes the hashes; then the game goes on with the
 *    frame. The program's data is the assets' (game/assets.h): the game opens no ROM, and a read of the program's code
 *    as data stops it.
 */
#ifndef GAME_GAME_H
#define GAME_GAME_H

#include "game/cabinet.h"
#include "game/screen.h"
#include "game/state.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The sound's stereo samples a second */
#define GAME_AUDIO_RATE 48000u

/* Loads the assets in 'folder', the game's data and the sound program's: NULL, or what failed */
const char *game_load(const char *folder);

/* The game at its start: its memory and its screen empty, the factory's settings (game_settings may be changed after
   it), its sound silent, its controls let go but for the test switch, which is on if 'service'. With 'draw', every
   frame is drawn (game_picture). NULL, or what failed */
const char *game_reset(bool service, bool draw);

/* Runs the game from there; it never comes back: game_frame_done ends the run */
void game_run(void);

/* What the port does when a frame is done: its controls, game_end_frame, its output. The frame's number is
   game_frame_number()'s, from 1 on */
extern void (*game_frame_done)(void);

/* Closes the frame's sound (the engine catches up with the frame's end): its samples (game_audio) and hashes */
void game_end_frame(void);

/* The last frame drawn */
const struct picture *game_picture(void);

/* What the game holds now (game/state.h), and its hash, which the reference's is compared with */
void game_state_now(struct game_state *state);
uint64_t game_state_hash_now(void);

/* Writes a byte of the game's memory, by its place (the controls' scripts' poke) */
void game_poke(uint16_t place, uint8_t value);

/* The last frame's sound, stereo (left, right interleaved): 'count' stereo samples, at game_audio_rate() a second */
const int16_t *game_audio(size_t *count);
uint32_t game_audio_rate(void);

/* The last frame's sound hashes (the samples, the engine's state): the same on every computer, and nothing to do with
   the reference's (kref --sound-hashes), whose samples and state are the arcade's chips' */
uint64_t game_sound_samples_hash(void);
uint64_t game_sound_state_hash(void);

#ifdef __cplusplus
}
#endif

#endif
