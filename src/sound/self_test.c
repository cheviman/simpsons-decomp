/**
 *    Name:        self_test.c
 *    Description: the program's self test as it was, over the board's bus: the game has its own in its place (runtime/src/sound_program.c) and does not build this file
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    31-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the sound program decompiled into C by
 *    tools/decompile_sound.py, with the names of sound_symbols.txt.
 */
#include "sound.h"
#include "sound/board_bus.h"

/* the board's registers on the Z80's bus: the YM2151, FA00 (the NMI's arming), the K053260 with
   the ports between the two CPUs, and the bank of 8000-BFFF (read and written through the bus) */
#define PCM_FC08 0xFC08u
#define PCM_FC0A 0xFC0Au
#define PCM_FC0C 0xFC0Cu
#define PCM_FC0E 0xFC0Eu
#define PCM_FC10 0xFC10u
#define PCM_FC12 0xFC12u
#define PCM_FC14 0xFC14u
#define PCM_FC16 0xFC16u
#define PCM_FC18 0xFC18u
#define PCM_FC1A 0xFC1Au
#define PCM_FC1C 0xFC1Cu
#define PCM_FC1E 0xFC1Eu
#define PCM_FC20 0xFC20u
#define PCM_FC22 0xFC22u
#define PCM_FC24 0xFC24u
#define PCM_FC26 0xFC26u
#define PCM_FC28 0xFC28u
#define PCM_FC2E 0xFC2Eu
#define PCM_FC2F 0xFC2Fu

/* Whether every byte of the sound program's RAM hands back a value written in it */
static bool ram_holds(uint8_t value)
{
	for (uint16_t byte = 0; byte < 0x800; byte++)
	{
		z80_write8(Z80_RAM + byte, value);
		if (z80_read8(Z80_RAM + byte) != value)
			return false;
	}
	return true;
}

/* The reset: no answer to the game yet; the RAM test (0x55, then 0xAA, written and read back in every
   byte: bit 0 of self_test_failures when one fails), then check_rom. */
void BOARD_ORIGINAL(sound_reset)(void)
{
	sound_answer(0);
	self_test_failures = 0;
	if (!ram_holds(0x55) || !ram_holds(0xAA))
		self_test_failures |= 1;
	check_rom();
}

/* The bytes of 64 KB of the sample ROMs added up, which the K053260 hands over one after another */
static uint16_t sample_bank_sum(uint8_t bank)
{
	z80_write16(PCM_FC0A, 0);
	z80_write16(PCM_FC0C, 0);
	z80_write8(PCM_FC0E, bank);
	uint16_t sum = 0;
	for (uint32_t byte = 0; byte < 0x10000; byte++)
		sum += z80_read8(PCM_FC2E);
	return sum;
}

/* Command FE: adds the two sample ROMs up again through the K053260 (its data port, every voice off),
   the 1 MB of the first into sample_rom_1_sum, the 256 KB of the second into sample_rom_2_sum; a sum
   other than theirs sets bits 2 and 3 of self_test_failures; then the K053260 set up again, and the
   command handed back as the answer. The game's own takes its place (it has samples and no ROMs: it
   takes the time good chips take). */
void BOARD_ORIGINAL(check_samples)(void)
{
	uint16_t sum = 0;

	z80_write8(PCM_FC28, 0);
	z80_write8(PCM_FC2F, 1);
	for (uint8_t bank = 0; bank < 0x10; bank++)
		sum += sample_bank_sum(bank);
	sample_rom_1_sum = sum;
	if (sum != 0x93AB)
		self_test_failures |= 4;
	z80_write8(PCM_FC28, 0);
	z80_write8(PCM_FC2F, 1);
	sum = 0;
	for (uint8_t bank = 0x10; bank < 0x14; bank++)
		sum += sample_bank_sum(bank);
	sample_rom_2_sum = sum;
	if (sum != 0xA5A5)
		self_test_failures |= 8;
	z80_write8(PCM_FC2F, 0);
	z80_write16(PCM_FC08, 0xFFF);
	z80_write16(PCM_FC10, 0xFFF);
	z80_write16(PCM_FC18, 0xFFF);
	z80_write16(PCM_FC20, 0xFFF);
	z80_write16(PCM_FC0A, 0);
	z80_write16(PCM_FC0C, 0);
	z80_write16(PCM_FC0E, 0);
	z80_write16(PCM_FC12, 0);
	z80_write16(PCM_FC14, 0);
	z80_write16(PCM_FC16, 0);
	z80_write16(PCM_FC1A, 0);
	z80_write16(PCM_FC1C, 0);
	z80_write16(PCM_FC1E, 0);
	z80_write16(PCM_FC22, 0);
	z80_write16(PCM_FC24, 0);
	z80_write16(PCM_FC26, 0);
	z80_write8(PCM_FC28, 0xF);
	z80_write8(PCM_FC2F, 6);
	sound_answer(sound_request());
	if (self_test_failures & 1)
		self_test_failed();
}

/* The bytes the Z80 sees from a place up to another added up */
static uint16_t bytes_sum(uint16_t from, uint16_t to)
{
	uint16_t sum = 0;

	for (uint16_t place = from; place < to; place++)
		sum += z80_read8(place);
	return sum;
}

/* The ROM test: adds up the program's 32 KB and the banks 2 to 7 into program_rom_sum; a sum other than
   072E sets bit 1 of self_test_failures; then sound_main. The game's sound board puts its own in its
   place (the game has no ROM to add up: it takes the time good chips take). */
void BOARD_ORIGINAL(check_rom)(void)
{
	uint16_t sum = bytes_sum(0, 0x8000);

	for (uint8_t bank = 2; bank < 8; bank++)
	{
		select_song_bank(bank);
		sum += bytes_sum(0x8000, 0xC000);
	}
	program_rom_sum = sum;
	if (sum != 0x72E)
		self_test_failures |= 2;
	sound_main();
}
