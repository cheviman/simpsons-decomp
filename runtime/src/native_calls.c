/**
 *    Name:        native_calls.c
 *    Description: what the game's functions that looked after the arcade's own parts do here (runtime/replaced.txt)
 *    Version:     0.2.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The settings: the arcade sent them bit by bit to the part that kept them, and waited for it. The game asks for them
 *    as it did, and finds its variables as the originals leave them (src/board/ has them, for reading); they are
 *    game_settings (game/cabinet.h). What tried the arcade's board out (the power-on test, the test mode's pages) is not in
 *    the game: tools/game_profile.py, BOARD_TESTS.
 */
#include "game.h"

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
