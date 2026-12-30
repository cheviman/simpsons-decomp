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

/* Writes every EEPROM address with its own number and reads it back: 0 good, 1 bad */
uint16_t eeprom_test(void)
{
	uint8_t address = 0, data = 0;
	uint16_t bad = 0, cell = 0;
	uint16_t next_cell = 0;

	address = 0u;
	data = 0u;
	do
	{
		cell = (address << 8) | data;
		eeprom_write(cell);
		next_cell = ((address << 8) | data) + 0x101u;
		address = (uint8_t)(next_cell >> 8);
		data = (uint8_t)next_cell;
	} while (address < 0x80u);
	ram.eeprom_test_address = 0u;
	address = 0u;
	do
	{
		cell = eeprom_read(address);
		address = (uint8_t)(cell >> 8);
		data = (uint8_t)cell;
		if (data != ram.eeprom_test_address)
		{
			bad = 0x100u | data;
			return bad;
		}
		address++;
		ram.eeprom_test_address++;
	} while (address < 0x80u);
	bad = data;
	return bad;
}

/* Unused: a slot of the test mode's bank that jumps to eeprom_write_sum. */
void unused_vector_eeprom_write_sum(void)
{
	uint16_t ignored16 = 0, ignored16_2 = 0;

	eeprom_write_sum(&ignored16, &ignored16_2);
}

/* Writes the factory settings into the EEPROM */
void eeprom_reset_settings(void)
{
	uint16_t ignored16 = 0, ignored16_2 = 0;

	eeprom_write_defaults(&ignored16, &ignored16_2);
}

/* Checks the settings' sum against the one stored: B 0 good, 3 bad */
uint16_t eeprom_verify(void)
{
	uint8_t address = 0, stored_high = 0, stored_low = 0;
	uint16_t bad = 0, cell_2 = 0;

	eeprom_sum();
	cell_2 = eeprom_read(0x7Eu);
	address = (uint8_t)(cell_2 >> 8);
	stored_high = (uint8_t)cell_2;
	address++;
	cell_2 = eeprom_read(address);
	stored_low = (uint8_t)cell_2;
	if (((stored_high << 8) | stored_low) == ram.eeprom_total)
	{
		bad = stored_high << 8;
		return bad;
	}
	bad = (stored_high << 8) | 3u;
	return bad;
}

/* Copies the EEPROM's settings (68-7D) into the work RAM at 59F0 */
void eeprom_load_settings(void)
{
	uint8_t address = 0;
	uint16_t cell = 0;
	struct byte_variable *setting_place = NULL;

	setting_place = BYTE_VARIABLE(0x59F0u);
	address = 0x68u;
	do
	{
		cell = eeprom_read(address);
		address = (uint8_t)(cell >> 8);
		setting_place->value = (uint8_t)cell;
		setting_place = BYTE_VARIABLE(ADDRESS(setting_place) + 1u);
		address++;
	} while (address < 0x7Eu);
}

/* Reads EEPROM address A into B (for the fixed program) */
uint16_t eeprom_read_byte(uint8_t cell)
{
	return eeprom_read(cell);
}

/* Writes the factory settings from 68 on, then the sum */
void eeprom_write_defaults(uint16_t *p_signals, uint16_t *p_cell)
{
	uint8_t address = 0, data = 0;
	uint16_t cell = 0, defaults = 0;

	defaults = eeprom_factory_settings_ADDRESS;
	address = 0x68u;
	for (;;)
	{
		data = FACTORY_SETTING_BYTE(defaults);
		defaults++;
		if (data == 0xFFu)
			break;
		cell = (address << 8) | data;
		eeprom_write(cell);
		address++;
	}
	eeprom_write_sum(p_signals, p_cell);
}

/* Writes the sum of EEPROM 00-7D at 7E-7F */
void eeprom_write_sum(uint16_t *p_signals, uint16_t *p_cell)
{
	uint16_t cell = 0;

	eeprom_sum();
	cell = 0x7E00u | ram.eeprom_total_high;
	eeprom_write(cell);
	cell = ((uint8_t)(0x7Eu + 1u) << 8) | ram.eeprom_total_low;
	*p_signals = eeprom_write(cell);
	*p_cell = cell;
}

/* Adds up EEPROM 00-7D into the scratch word */
void eeprom_sum(void)
{
	uint8_t cell = 0;
	uint16_t cell_2 = 0;
	uint16_t new_total = 0;

	ram.eeprom_total = 0u;
	ram.eeprom_sum_address = 0u;
	do
	{
		cell = ram.eeprom_sum_address;
		cell_2 = eeprom_read(cell);
		new_total = (cell_2 & 0xFFu) + ram.eeprom_total;
		ram.eeprom_total = new_total;
		ram.eeprom_sum_address++;
	} while (ram.eeprom_sum_address < 0x7Eu);
}
