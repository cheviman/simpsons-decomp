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
	uint8_t address = 0;
	uint16_t cell = 0;
	struct byte_variable *setting_place = NULL;

	setting_place = BYTE_VARIABLE(ADDRESS(&ram.coin_setting) - 1u);
	for (address = 0x68u; address < 0x7Eu; address++)
	{
		cell = eeprom_read(address);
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
	uint8_t address = 0, data = 0;
	uint16_t cell = 0;
	const uint8_t *defaults = NULL;

	defaults = eeprom_factory_settings;
	address = 0x68u;
	for (;;)
	{
		data = *defaults;
		defaults++;
		if (data == 0xFFu)
			break;
		cell = (address << 8) | data;
		eeprom_write(cell);
		address++;
	}
	eeprom_write_sum();
}

/* Adds up the EEPROM and writes the sum in its last two cells. */
void eeprom_write_sum(void)
{
	uint16_t cell = 0;

	eeprom_sum();
	eeprom_write(0x7E00u | ram.eeprom_total_high);
	cell = ((0x7Eu + 1u) << 8) | ram.eeprom_total_low;
	eeprom_write(cell);
}

/* Adds up the EEPROM's first 126 cells into eeprom_total. */
void eeprom_sum(void)
{
	uint16_t cell_2 = 0;

	ram.eeprom_total = 0u;
	for (ram.eeprom_sum_address = 0u; ram.eeprom_sum_address < 0x7Eu; ram.eeprom_sum_address++)
	{
		cell_2 = eeprom_read(ram.eeprom_sum_address);
		ram.eeprom_total += cell_2 & 0xFFu;
	}
}
