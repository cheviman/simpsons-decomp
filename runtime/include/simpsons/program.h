/**
 *    Name:        program.h
 *    Description: the translated 053248 program as the translation scaffold runs it: its reset, its run, the frames it
 *                 makes
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The scaffold's only (runtime/src/konami_cpu.c, scaffold_game.c): the game does not have it. The program runs with
 *    frame timing (simpsons/frame.h): it takes no time, and where it waits for its next frame with nothing to do,
 *    program_frame runs: scaffold_game.c moves the board on to its next VBLANK (simpsons_frame_vblank), draws the frame
 *    and hands it to the port, which ends the run itself when it has had enough (the program never returns).
 */
#ifndef SIMPSONS_PROGRAM_H
#define SIMPSONS_PROGRAM_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The CPU as its reset leaves it: the PC from the reset vector */
void program_reset(void);

/* Runs the program; it never comes back (program_frame ends the run) */
void program_run(void);

/* scaffold_game.c's: the board's next frame, where the program waits for it */
extern void (*program_frame)(void);

/* The interrupts the program took */
uint32_t program_interrupts(void);

/* Whether the CPU's CC masks the IRQ (its I), where the program waits for its next frame: the board then holds the
   sprite DMA's FIRQ for the IRQ handler's FIRQ point (simpsons_frame_vblank) */
bool program_irq_masked(void);

#ifdef __cplusplus
}
#endif

#endif
