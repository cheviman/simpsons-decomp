/**
 *    Name:        rom_test.h
 *    Description: the boot's RAM ROM CHECK of The Simpsons' 053248 program: the chips it adds up, and where each
 *                 version of the program keeps what good chips add up to
 *    Version:     0.1.0
 *    Created:     26-11-2026
 *    Modified:    26-11-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The boot adds up the program's chips one at a time (the base's 078C1E-078D1D): each bank of a chip in turn in
 *    the window, a bank's 2000 bytes from 6000 at a call of the routine the board puts its own in place of
 *    (runtime/src/board_game.c, board_code.c), the fixed program first for the second chip (8000-FFFF, from a sum of
 *    0), and the chip's sum compared with the word the program keeps for it (the base's CMPD $E423 at 078C46, $E425
 *    at 078C8E, $E427 at 078CCD, $E429 at 078D0C). The 2 players versions (machine.h: simpsons_version) do the same
 *    from 0786FF, their fixed program moved, and keep their sums elsewhere (CMPD at 078727, 07876F, 0787AE, 0787ED:
 *    the World one's E453-E459, the Japanese one's E3A3-E3A9).
 */
#ifndef SIMPSONS_ROM_TEST_H
#define SIMPSONS_ROM_TEST_H

#include "simpsons/machine.h"

#include <stdint.h>

#define SIMPSONS_ROM_CHIPS 4

/* The bank each chip is added up to last: banks 20-2F; 8000-FFFF and banks 30-3B; banks 00-0F; banks 10-1F */
static const uint8_t simpsons_rom_last_banks[SIMPSONS_ROM_CHIPS] = { 0x2Fu, 0x3Bu, 0x0Fu, 0x1Fu };

/* Where each version keeps each chip's good sum: CPU addresses in its fixed program */
static const uint16_t simpsons_rom_good_sums[SIMPSONS_VERSIONS][SIMPSONS_ROM_CHIPS] = {
	{ 0xE423u, 0xE425u, 0xE427u, 0xE429u },    /* simpsons */
	{ 0xE453u, 0xE455u, 0xE457u, 0xE459u },    /* simpsons2p */
	{ 0xE3A3u, 0xE3A5u, 0xE3A7u, 0xE3A9u },    /* simpsons2pj */
};

#endif
