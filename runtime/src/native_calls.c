/**
 *    Name:        native_calls.c
 *    Description: what the game's functions that looked after the arcade's own parts do here (runtime/replaced.txt)
 *    Version:     0.2.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The power-on test, the test mode and the settings: the arcade's memories tested with patterns, its chips added up,
 *    its settings sent bit by bit to the part that kept them. The game goes on asking for all that, and gets here what
 *    good parts gave, and finds its variables as the originals leave them (src/board/ has them, for reading). The
 *    memories are the computer's, so they are only cleared, which is how the tests leave them; the program's chips are not
 *    there (the data is the assets', the code is C), so their sums are the good ones the program keeps; the tiles and the
 *    sprites are the assets', and are added up as the original goes through them; the settings are game_settings
 *    (game/cabinet.h).
 */
#include "game.h"

#include "game/pictures.h"

/* ---- the memories ---- */

/* 'count' words from 'start' on, tested. Where the tiles and the sprites share their places the game tests one after the
   other: both are cleared each time. What it hands on is how many words were left to test, over 0 for good */
uint16_t test_ram_words(uint16_t count, uint16_t start)
{
	ram.ram_test_start = start;
	fill_words(start, 0u, count);
	fill_tiles(start, 0u, 2u * count);
	return 0u;
}

/* 'count' bytes of the palette, one out of two from 'start' on. What it hands on is the pattern after the last one, over
   0 for good */
uint16_t test_ram_bytes(uint16_t count, uint16_t start)
{
	ram.ram_test_start = start;
	for (uint32_t byte = 0; byte < count; byte++)
		set_palette_byte(start + 2u * byte, 0u);
	return 0xAB00u;
}

/* ---- the chips ---- */

#define BANK_BYTES 0x2000u

/* The boot's RAM ROM CHECK, chip by chip: each bank of a chip in turn, the fixed program first for the second chip, and
   the chip's sum compared with the one the program keeps for it */
static const struct
{
	uint8_t last_bank;          /* the chip's bank added up last */
	uint16_t good_sum;          /* where the program keeps its sum */
} k_chips[] = {
	{ 0x2F, 0xE423 },           /* banks 20-2F */
	{ 0x3B, 0xE425 },           /* the fixed program and banks 30-3B */
	{ 0x0F, 0xE427 },           /* banks 00-0F */
	{ 0x1F, 0xE429 },           /* banks 10-1F */
};

/* After the last bank of a chip the sum is the chip's good one; along the way it stays as it was: no one reads it before
   the chip's last bank */
void add_rom_bytes(uint16_t start, uint16_t count)
{
	if (start == BANK_WINDOW && count == BANK_BYTES)
		for (size_t chip = 0; chip < sizeof(k_chips) / sizeof(k_chips[0]); chip++)
			if (selected_data_bank() == k_chips[chip].last_bank)
				ram.rom_sum = (uint16_t)DATA16(k_chips[chip].good_sum);
}

#define TILE_BYTES          32u
#define CELL_BYTES          128u

/* A byte of the arcade's tiles: a row of one is four, each a bit of its eight colours, the leftmost in the top one */
static uint8_t tile_picture_byte(uint32_t place)
{
	const uint32_t row = picture_tile(place / TILE_BYTES)[place / 4u % TILE_SIDE] >> (place & 3u);
	uint8_t byte = 0;

	for (uint32_t column = 0; column < TILE_SIDE; column++)
		byte = (uint8_t)(byte << 1 | (row >> (4u * column) & 1u));
	return byte;
}

/* A byte of its sprites' cells: a row of one is eight, two colours each, the left one the high nibble, the bytes of each
   pair the other way round */
static uint8_t cell_picture_byte(uint32_t place)
{
	const uint64_t row = picture_cell(place / CELL_BYTES)[place / 8u % CELL_SIDE];
	const uint32_t two = (uint32_t)(row >> (8u * ((place & 7u) ^ 1u))) & 0xFFu;

	return (uint8_t)(two << 4 | two >> 4);
}

#define TILE_PAGES_AT_ONCE  0x40u
#define TILE_PAGE_BYTES     0x2000u

/* One byte out of four of 40 pages of the tiles, from the byte the chip's number says, through the tile pages the screen
   has (bits 2-3 of the page choose one of them) */
void test_sum_tile_rom(uint16_t *p_sum, uint16_t *p_output_and_rom_byte)
{
	const uint32_t first = (uint32_t)(int8_t)ram.rom_check_chip & (TILE_PAGE_BYTES - 1u);
	uint32_t sum = *p_sum;
	uint8_t byte = 0;

	for (uint32_t left = TILE_PAGES_AT_ONCE; left != 0u; left--)
	{
		const uint32_t page = ram.tile_rom_page;
		const uint32_t half = (uint32_t)game_screen.tile_page[page >> 2 & 3u] >> 2;
		const uint32_t start = half << 19 | (page & 0x3Fu) << 13;

		for (uint32_t offset = 0; offset < TILE_PAGE_BYTES; offset += 4u)
		{
			byte = tile_picture_byte(start | ((first + offset) & (TILE_PAGE_BYTES - 1u)));
			sum += byte;
		}
		ram.tile_rom_page++;
	}
	*p_sum = (uint16_t)sum;
	ram.tile_rom_pages_left = 0u;
	ram.cabinet_outputs &= (uint8_t)~8u;
	leftover_y = 0u;
	*p_output_and_rom_byte = (uint16_t)(ram.cabinet_outputs << 8 | byte);
}

#define SPRITE_READS 0x10000u

/* Two bytes out of eight of the sprites' cells, from the place in ram.sprite_rom_address_* on, which goes on as far as the
   original's does */
uint16_t test_sum_sprite_rom(uint16_t sum)
{
	uint32_t place = (uint32_t)ram.sprite_rom_address_high << 16 | ram.sprite_rom_address_low;

	for (uint32_t left = SPRITE_READS; left != 0u; left--)
	{
		const uint32_t pair = place << 1;

		sum = (uint16_t)(sum + cell_picture_byte(pair) + cell_picture_byte(pair + 1u));
		place = (place + 4u) & 0xFFFFFFu;
	}
	ram.sprite_rom_address_low = (uint16_t)place;
	ram.sprite_rom_address_high = (uint8_t)(place >> 16);
	ram.cabinet_outputs |= 0x20u;
	leftover_y = 0u;
	return sum;
}

/* ---- the settings ---- */

/* The time the original takes to send a cell and wait until it is kept, and to ask for one (game/cabinet.h) */
#define SETTING_WRITE_TIME  6944u
#define SETTING_READ_TIME   896u
/* The signals that ended a write, a byte each up to FF (eeprom_lock_bits, in the test mode's bank) */
#define LOCK_SIGNALS        0x7CCCu
#define SIGNALS_END         0xFFu

/* Keeps the low byte in the cell the high one says. What it hands on is the place after the last signal */
uint16_t eeprom_write(uint16_t cell)
{
	uint32_t signals = LOCK_SIGNALS;

	ram.eeprom_address = (uint8_t)(cell >> 8);
	ram.eeprom_data = (uint8_t)cell;
	game_settings[cell >> 8 & (CABINET_SETTINGS - 1u)] = (uint8_t)cell;
	cabinet_spend(SETTING_WRITE_TIME);
	while (DATA8(signals++) != SIGNALS_END)
		;
	return (uint16_t)signals;
}

/* What the cell holds, under its number */
uint16_t eeprom_read(uint8_t cell)
{
	ram.eeprom_address = cell;
	ram.eeprom_read_data = game_settings[cell & (CABINET_SETTINGS - 1u)];
	cabinet_spend(SETTING_READ_TIME);
	return (uint16_t)(cell << 8 | ram.eeprom_read_data);
}
