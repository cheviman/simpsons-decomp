/**
 *    Name:        cabinet.h
 *    Description: what the game has around it: its controls, its settings, its coin counters, its frames and its time
 *    Version:     0.1.0
 *    Created:     30-12-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    A port sets the controls when a frame is done (game/game.h: game_frame_done) and may keep the settings between two
 *    runs. The game's C reaches all this through game/support.h.
 *
 *    The game's time is counted in cycles of 3 MHz, those of the arcade's processor. Nothing the game does takes any:
 *    a frame's time comes when the game waits for it. But the game counts the looks it takes at the sound's answer
 *    while it waits for one, and gives up after so many: so a look takes time (CABINET_SOUND_LOOK_TIME), and the sound's
 *    answers come as the arcade's did. What little the rest took is counted where the runtime is who does it, so
 *    that a sound is asked for at the very cycle the reference asks for it.
 */
#ifndef GAME_CABINET_H
#define GAME_CABINET_H

#include "game/controls.h"

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ---- for the ports ---- */

extern struct controls game_controls;

/* The settings, the records and their sums, as the game keeps them when it is off; a reset gives the factory's
   (the assets') */
#define CABINET_SETTINGS 0x80u
extern uint8_t game_settings[CABINET_SETTINGS];

/* The frames since the reset: the first the game waits for is 1 */
uint64_t game_frame_number(void);

/* How many coins each of the two counters has counted since the reset */
uint32_t game_coins_counted(int counter);

/* ---- for the runtime ---- */

#define CABINET_CLOCK           3000000u    /* the time's units, a second */
#define CABINET_FRAME_TIME      50688u      /* 264 lines of 64 us: 59.19 frames a second */
#define CABINET_FIRST_FRAME     46080u      /* the first one comes when the picture's 240 lines are over */
#define CABINET_LOOK_TIME       16u         /* a look at the test switch, and a frame's sprites taken */
#define CABINET_SOUND_LOOK_TIME 1024u       /* a look at one of the two bytes the sound answers with */

/* The controls let go (the test switch on if 'service'), the settings from the assets, no frame and no time yet */
void cabinet_reset(bool service);

/* The next frame's number, and its time if it has not passed yet */
void cabinet_next_frame(void);

uint64_t cabinet_time(void);
void cabinet_spend(uint32_t time);

/* The frame the game waits for, up to the port's part of it (runtime/src/game.c), which next_frame begins with */
void game_make_frame(void);

/* The game's tables loaded (once), its first bank, its frame routine not started (runtime/src/game_program.c): NULL, or
   what failed */
const char *game_program_reset(void);

#ifdef __cplusplus
}
#endif

#endif
