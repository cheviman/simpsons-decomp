/**
 *    Name:        board_bus.h
 *    Description: the board as the sound program's Z80 saw it: its bus and the timing model
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    For the reference tools' C of the program (sound/board_support.h). The game's (src/sound) has none of this, but for the
 *    self test it does not build (src/sound/self_test.c).
 *
 *    The timing model (runtime/src/sound_cpu.c): every basic block of the original starts with
 *    z80_block(cycles). There the board runs what is due by the Z80's time (the YM2151's timers, the K053260's
 *    timer) and the Z80 takes the 053248's interrupt if it is pending and the Z80 lets interrupts in; then the
 *    block's accesses happen at that time and its cycles pass. z80_cycles() adds the extra cycles of a condition
 *    that takes the longer way. EI that ends a block lets interrupts in from the block after the next start, as
 *    the Z80 waits one instruction. z80_halt() is HALT: the Z80 waits for the K053260's NMI, runs its handler
 *    (nmi_return) and goes on. move_block() is LDIR / LDDR, whose time depends on the count.
 */
#ifndef SOUND_BOARD_BUS_H
#define SOUND_BOARD_BUS_H

#include <stdint.h>

#define Z80_RAM 0xF000u     /* where its 2 KB of RAM are */

uint8_t z80_read8(uint16_t address);
uint16_t z80_read16(uint16_t address);
void z80_write8(uint16_t address, uint8_t value);
void z80_write16(uint16_t address, uint16_t value);

/* The bank the Z80 sees at 8000 to BFFF */
void select_song_bank(uint8_t bank);

/* LDIR (upward) and LDDR: 'count' bytes (0: 65536) from 'source' to 'destination' over the bus, at the block's
   time; each byte but the last adds the 21 cycles of the instruction's repeat */
void move_block(uint16_t source, uint16_t destination, uint16_t count, uint32_t upward);

void z80_block(int cycles);
void z80_cycles(int cycles);
void z80_halt(void);

void interrupts_on(void);
void interrupts_on_after_block(void);
void interrupts_off(void);

#endif
