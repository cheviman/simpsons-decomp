/**
 *    Name:        game_sound.h
 *    Description: the game's sound between the program's orders and the sound program (runtime/src/game_sound.c)
 *    Version:     0.2.0
 *    Created:     29-12-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    It has no clock of its own: every call says the present, counted in GAME_SOUND_CLOCK a second from any start, never
 *    less than the last call's. The game's cabinet (runtime/src/cabinet.c) gives it its own time.
 */
#ifndef GAME_SOUND_H
#define GAME_SOUND_H

#include <stddef.h>
#include <stdint.h>

#define GAME_SOUND_CLOCK 3000000u

/* The sound at 'rate' stereo samples a second, silent, its first sample at 'time'; nothing asked */
void game_sound_reset(uint32_t rate, uint64_t time);

/* A command and its argument, given at 'time' (one that still waits to be taken gives way to it) */
void game_sound_command(uint8_t command, uint8_t argument, uint64_t time);

/* The sound brought up to 'time' */
void game_sound_catch_up(uint64_t time);

/* The sound up to 'time': the samples since the last call (left, right interleaved), good until the next one */
const int16_t *game_sound_end_frame(uint64_t time, size_t *count);

#endif
