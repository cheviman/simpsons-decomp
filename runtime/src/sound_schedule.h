/**
 *    Name:        sound_schedule.h
 *    Description: when the sound program runs: its passes, and how long each one takes
 *    Version:     0.1.0
 *    Created:     30-12-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 */
#ifndef SOUND_SCHEDULE_H
#define SOUND_SCHEDULE_H

#include <stdint.h>

#define SOUND_CLOCK             3579545u    /* the sound's time: this many a second */

/* How long the arcade took in each thing the program does, in that time (docs/native_sound.md says how they were
   measured): a pass that plays many notes lasts more than the others, and the songs are as slow as that makes them */
#define SOUND_COST_READ         220u        /* a byte of a track */
#define SOUND_COST_WRITE        280u        /* one value to a voice */
#define SOUND_COST_VOLUME       100u        /* a sample's: most passes do nothing else for it */
#define SOUND_COST_LEVEL        150u
#define SOUND_COST_PITCH        1690u       /* a note's pitch: looking it up is most of it */
#define SOUND_COST_RELEASES     600u
#define SOUND_COST_INSTRUMENT   4330u
#define SOUND_COST_SAMPLE_START 856u        /* until it is heard */
#define SOUND_COST_SAMPLE_REST  1074u       /* and the rest of what a song's note with a sample takes, wherever in the pass it was */

/* What the program is doing now takes this long */
void sound_takes(uint32_t clocks);

/* The pass takes this much longer too, but not here: what it does from now on is not later for it */
void sound_takes_besides(uint32_t clocks);

/* When the program is, with what it has done in this pass */
uint64_t sound_now(void);

/* How long that is since the time the passes were last run to (sound_schedule_run). A sample started now is heard that far into
   the samples made next: late by one stretch between two runs, the same for all of them */
uint64_t sound_ahead(void);

/* The program off, its reset at 'time' */
void sound_schedule_reset(uint64_t time);

/* The program's reset, asked for by itself: it starts over after this pass */
void sound_schedule_restart(void);

/* Every pass due before 'until' */
void sound_schedule_run(uint64_t until);

#endif
