/**
 *    Name:        system/eeprom.c
 *    Description: the EEPROM's test and reset
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    31-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Copies the settings kept in the EEPROM into the game's setting variables. */
void eeprom_load_settings(void)
{
	for (uint8_t setting = 0; setting < 22; setting++)
		game.settings[setting] = eeprom_read(0x68 + setting);
	/* (the three bytes the EEPROM's routines work with are in the original the settings 16 to 18, which nobody goes by) */
	game.eeprom_data = game.settings[17];
	game.settings[16] = 0;
	game.settings[17] = 0;
	game.settings[18] = 0;
}

/* Reads the EEPROM at the address given and returns the byte read. */
uint8_t eeprom_read_byte(uint8_t cell)
{
	return eeprom_read(cell);
}

/* Writes the factory settings from EEPROM cell 104 on, then the sum */
void eeprom_write_defaults(void)
{
	const uint8_t *defaults = eeprom_factory_settings;
	uint8_t address = 0x68;

	for (;;)
	{
		uint8_t data = *defaults;

		defaults++;
		if (data == 0xFF)
			break;
		eeprom_write((address << 8) | data);
		address++;
	}
	eeprom_write_sum();
}

/* Adds up the EEPROM and writes the sum in its last two cells. */
void eeprom_write_sum(void)
{
	eeprom_sum();
	eeprom_write(0x7E00 | (game.eeprom_total >> 8));
	eeprom_write((0x7F << 8) | (game.eeprom_total & 0xFF));
}

/* Adds up the EEPROM's first 126 cells into eeprom_total. */
void eeprom_sum(void)
{
	game.eeprom_total = 0;
	for (uint8_t eeprom_sum_address = 0; eeprom_sum_address < 0x7E; eeprom_sum_address++)
	{
		uint16_t cell = eeprom_read(eeprom_sum_address);

		game.eeprom_total += cell & 0xFF;
	}
}
