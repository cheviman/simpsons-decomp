/**
 *    Name:        sound_program.h
 *    Description: the sound's data (src/sound) out of the assets
 *    Version:     0.1.0
 *    Created:     30-12-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 */
#ifndef SOUND_PROGRAM_H
#define SOUND_PROGRAM_H

#include <stdbool.h>

/* What the sound's C reads by name, its songs and its samples (game/native_sound.h: native_sound_load says what each is) */
const char *sound_program_load(const char *folder, const char *later, bool later_chosen);

#endif
