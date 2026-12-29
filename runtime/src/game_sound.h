/**
 *    Name:        game_sound.h
 *    Description: the game's sound between the program's two ports and the sound engine (runtime/src/game_sound.c)
 *    Version:     0.1.0
 *    Created:     29-12-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 */
#ifndef GAME_SOUND_H
#define GAME_SOUND_H

#include <stddef.h>
#include <stdint.h>

/* The engine at 'rate' stereo samples a second, silent, from the board's present; the board's sound ports are its */
void game_sound_reset(uint32_t rate);

/* The sound up to the board's present: the frame's samples (left, right interleaved), until the next call */
const int16_t *game_sound_end_frame(size_t *count);

#endif
