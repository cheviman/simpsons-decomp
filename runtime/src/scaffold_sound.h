/**
 *    Name:        scaffold_sound.h
 *    Description: the sound computer's answers to the original program (runtime/src/scaffold_sound.c)
 *    Version:     0.1.0
 *    Created:     30-12-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 */
#ifndef SCAFFOLD_SOUND_H
#define SCAFFOLD_SOUND_H

#include <stdint.h>

/* The game's sound from its start (game_sound.h: game_sound_reset), with the answers */
void scaffold_sound_reset(uint32_t rate, uint64_t time);

/* What there is at 'time' of the last order that is answered: its answer, and the argument it came with */
uint8_t scaffold_sound_answer(uint64_t time);
uint8_t scaffold_sound_echo(uint64_t time);

#endif
