/**
 *    Name:        board_game.c
 *    Description: the code the board puts in place of the decompiled game's (runtime/replaced.txt)
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    26-11-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The boot's RAM ROM CHECK adds up the program's chips, which the game does not have (its data is the assets', its
 *    code is C): the board gives what good chips add up to. The decompiled original stays in the game's C as
 *    original_add_rom_bytes (BOARD_ORIGINAL), which nothing calls. The translation scaffold has its own
 *    (runtime/src/board_code.c), which leaves the 053248's registers as the original does.
 */
#include "game.h"

#include "simpsons/rom_test.h"

#define SUM             0x48FAu     /* the word the sum goes to (<$FA) */
#define WINDOW          0x6000u
#define BANK_BYTES      0x2000u
#define WATCHDOG        0x1FCAu

/* Adds the 'u' bytes from 'x' on to the word at <$FA>, then kicks the watchdog. After the last bank of a chip the
   sum is the chip's good one (simpsons/rom_test.h: the version's); along the way it stays as it was: no one reads it
   before the chip's last bank */
void add_rom_bytes(uint16_t x, uint16_t u)
{
	if (x == WINDOW && u == BANK_BYTES)
		for (size_t chip = 0; chip < SIMPSONS_ROM_CHIPS; chip++)
			if (simpsons_board.bank == simpsons_rom_last_banks[chip])
				RAM16(SUM) = (uint16_t)DATA16(simpsons_rom_good_sums[simpsons_version][chip]);
	(void)io_read8(WATCHDOG);
}
