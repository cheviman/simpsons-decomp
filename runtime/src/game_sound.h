/**
 *    Name:        game_sound.h
 *    Description: the game's sound between the program's orders and the sound engine (runtime/src/game_sound.c)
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

/* The engine at 'rate' stereo samples a second, silent, its first sample at 'time'; no order given */
void game_sound_reset(uint32_t rate, uint64_t time);

/* An order and its argument, given at 'time' (one that still waits to be taken gives way to it) */
void game_sound_command(uint8_t command, uint8_t argument, uint64_t time);

/* The engine at 'time', the command that waits taken on the way */
void game_sound_catch_up(uint64_t time);

/* Who wants to know of the orders (F0 up) as they are taken, NULL for no one. What it gives is the time from which the
   next command is taken, 0 for the usual. The translation scaffold's (runtime/src/scaffold_sound.h) */
typedef uint64_t (*game_sound_listener)(uint8_t command, uint8_t argument, uint64_t time);
extern game_sound_listener game_sound_order_taken;

/* The sound up to 'time': the samples since the last call (left, right interleaved), good until the next one */
const int16_t *game_sound_end_frame(uint64_t time, size_t *count);

#endif
