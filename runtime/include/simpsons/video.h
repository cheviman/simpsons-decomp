/**
 *    Name:        video.h
 *    Description: the reference board's video, for the tools that run the original program: its memories and registers
 *                 drawn by the game's own screen (game/screen.h)
 *    Version:     0.2.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 */
#ifndef SIMPSONS_VIDEO_H
#define SIMPSONS_VIDEO_H

#include "game/screen.h"

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define SIMPSONS_VIDEO_WIDTH    SCREEN_WIDTH
#define SIMPSONS_VIDEO_HEIGHT   SCREEN_HEIGHT

typedef struct picture simpsons_frame;

/* the board's reset: nothing shown */
void simpsons_video_reset(void);

/* VBLANK ends (line 16): the frame is drawn into 'frame' (none when NULL): The Simpsons shows a frame from the end of
   its VBLANK, with the sprites its sprite chip took when it began */
void simpsons_video_vblank_end(simpsons_frame *frame);

/* VBLANK begins (line 240) */
void simpsons_video_vblank_start(void);

/* The screen as the board has it now: its layers, its colours, and the sprites the sprite chip took at the last VBLANK
   (simpsons_state_hash says the board's state with it). Good until the next call of these */
const struct screen *simpsons_video_screen(void);

/* FNV-1a over the frame's pixels, red, green and blue (kref's video hashes) */
uint64_t simpsons_video_hash(const simpsons_frame *frame);

#ifdef __cplusplus
}
#endif

#endif
