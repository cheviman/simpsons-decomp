/**
 *    Name:        board_code.c
 *    Description: the code the board puts in place of the game's (tools/game_profile.py's REPLACED_CODE)
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    26-11-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The game's code that adds up the board's program ROM chips, which the game does not have: what it finds is
 *    what a board with good chips gives, and it leaves the registers, the flags and the memory as the game's code
 *    does where anything reads them.
 */
#include "konami/cpu.h"
#include "simpsons/machine.h"
#include "simpsons/rom_test.h"

#define SUM             0xFAu       /* the direct page word the sum goes to (<$FA) */
#define WINDOW          0x6000u
#define BANK_BYTES      0x2000u

static uint32_t read16(uint32_t address)
{
	return mem_read8(address) << 8 | mem_read8((address + 1u) & 0xFFFFu);
}

/* 078E68-078E79 (the 2 players versions' 078955-078966): adds the U bytes from X to the word <$FA ("LDD <$FA; ADDB
   ,X+; ADCA #$00; STD <$FA; LEAU -1,U; CMPU #$0000; BNE"), and leaves X past them, U 0, D the sum, the flags of CMPU
   with U 0 (Z), and H the last ADCA's. After the last bank of a chip the sum is the chip's good one
   (simpsons/rom_test.h: the version's), and the last byte added (its last byte, which the game's data holds) gives H;
   along the way the sum stays as it was: no one reads it before the chip's last bank (the stack bytes the loop's
   PUSHS leaves of it, the next calls overwrite). */
void sum_rom_bytes(void)
{
	const uint32_t at = (cpu.dp << 8 | SUM) & 0xFFFFu;
	uint32_t sum = read16(at);

	if (cpu.x == WINDOW && cpu.u == BANK_BYTES)
		for (size_t chip = 0; chip < SIMPSONS_ROM_CHIPS; chip++)
			if (simpsons_board.bank == simpsons_rom_last_banks[chip])
			{
				const uint16_t good_sum = simpsons_rom_good_sums[simpsons_version][chip];
				const uint32_t last = mem_read8(WINDOW + BANK_BYTES - 1u);
				const uint32_t before = (read16(good_sum) - last) & 0xFFFFu;
				const uint32_t carry = (before & 0xFFu) + last > 0xFFu;

				sum = read16(good_sum);
				cpu.h = (uint8_t)(((before >> 8) & 0x0Fu) + carry > 0x0Fu);
			}
	mem_write8(at, (uint8_t)(sum >> 8));
	mem_write8((at + 1u) & 0xFFFFu, (uint8_t)sum);
	cpu.a = sum >> 8;
	cpu.b = sum & 0xFFu;
	cpu.x = (cpu.x + cpu.u) & 0xFFFFu;
	cpu.u = 0;
	cpu.n = 0;
	cpu.z = 1;
	cpu.v = 0;
	cpu.c = 0;
}
