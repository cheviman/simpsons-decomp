/**
 *    Name:        sound_program.h
 *    Description: the decompiled sound program from outside: its data, the requests it takes and what it answers
 *    Version:     0.1.0
 *    Created:     30-12-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 */
#ifndef SOUND_PROGRAM_H
#define SOUND_PROGRAM_H

#include <stdint.h>

/* The tables the program reads by name, from the assets the game has loaded: NULL, or what is wrong with them */
const char *sound_program_load(void);

/* As at power on: no memory of anything, nothing asked */
void sound_program_reset(void);

/* What the game asks for: the program takes it in its next pass; until then another takes its place */
void sound_program_ask(uint8_t request, uint8_t argument);

/* What it has answered up to a time (sound_schedule.h), and in the high byte the argument that came with the question */
uint16_t sound_program_answer(uint64_t time);

#endif
