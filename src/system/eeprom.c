/**
 *    Name:        system/eeprom.c
 *    Description: the EEPROM's test and reset
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Unused: a slot of the test mode's bank that jumps to eeprom_write_sum. */
void unused_vector_eeprom_write_sum(void)
{
	eeprom_write_sum();
}

/* Copies the settings kept in the EEPROM into the game's setting variables. */
void eeprom_load_settings(void)
{
	struct byte_variable *setting_place = BYTE_VARIABLE(ADDRESS(&ram.coin_setting) - 1);

	for (uint8_t address = 0x68; address < 0x7E; address++)
	{
		uint16_t cell = eeprom_read(address);

		address = cell >> 8;
		setting_place->value = cell;
		setting_place = AFTER(setting_place, 1);
	}
}

/* Reads EEPROM address A into B (for the fixed program) */
uint8_t eeprom_read_byte(uint8_t cell)
{
	return eeprom_read(cell);
}

/* Writes the factory settings from 68 on, then the sum */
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
	eeprom_write(0x7E00 | ram.eeprom_total_high);
	eeprom_write((0x7F << 8) | ram.eeprom_total_low);
}

/* Adds up the EEPROM's first 126 cells into eeprom_total. */
void eeprom_sum(void)
{
	ram.eeprom_total = 0;
	for (ram.eeprom_sum_address = 0; ram.eeprom_sum_address < 0x7E; ram.eeprom_sum_address++)
	{
		uint16_t cell = eeprom_read(ram.eeprom_sum_address);

		ram.eeprom_total += cell & 0xFF;
	}
}
