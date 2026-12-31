/**
 *    Name:        board/eeprom.c
 *    Description: the EEPROM's test and reset: what only the arcade's board needs, not built
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    31-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "board/board.h"

/* Writes every EEPROM address with its own number and reads it back: the result's high byte is 0 when
   good, 1 when bad */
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
	eeprom_test_address = 0u;
	address = 0u;
	do
	{
		cell = eeprom_read(address);
		address = (uint8_t)(cell >> 8);
		data = (uint8_t)cell;
		if (data != eeprom_test_address)
		{
			bad = 0x100u | data;
			return bad;
		}
		address++;
		eeprom_test_address++;
	} while (address < 0x80u);
	bad = data;
	return bad;
}

/* Writes the factory settings into the EEPROM */
void eeprom_reset_settings(void)
{
	uint16_t ignored16 = 0, ignored16_2 = 0;

	eeprom_write_defaults(&ignored16, &ignored16_2);
}

/* Checks the settings' sum against the one stored: the low byte of its result is 0 when good, 3 when
   bad. */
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
	if (((stored_high << 8) | stored_low) == game.eeprom_total)
	{
		bad = stored_high << 8;
		return bad;
	}
	bad = (stored_high << 8) | 3u;
	return bad;
}

/* Writes a byte to the EEPROM, the address in the high byte of the word given and the byte in the low
   one: unlock, write, address, data, end, wait, lock. */
uint16_t eeprom_write(uint16_t cell)
{
	uint16_t signals = 0;

	game.eeprom_address = cell >> 8;
	game.eeprom_data = (uint8_t)cell;
	eeprom_send_unlock();
	eeprom_send_write();
	eeprom_send_address();
	eeprom_send_data();
	eeprom_deselect();
	eeprom_wait_ready();
	signals = eeprom_send_lock();
	io_write8(board_control_register, board_control);
	return signals;
}

/* Reads the EEPROM at the address given; returns the address in the high byte and the byte read in the
   low one. */
uint16_t eeprom_read(uint8_t cell)
{
	uint8_t data = 0;
	uint16_t cell_2 = 0;

	game.eeprom_address = cell;
	eeprom_send_read();
	eeprom_send_address();
	eeprom_receive_data();
	eeprom_deselect();
	data = game.eeprom_read_data;
	io_write8(board_control_register, board_control);
	cell_2 = (cell << 8) | data;
	return cell_2;
}

/* Sends the unlock command */
void eeprom_send_unlock(void)
{
	uint8_t signal = 0;
	uint16_t signals = 0;

	signals = eeprom_unlock_bits_ADDRESS;
	do
	{
		signal = EEPROM_SIGNAL(signals);
		signals++;
		io_write8(board_control_register, signal);
		eeprom_delay();
	} while (signal != 0xFFu);
}

/* Sends the start of a write command */
void eeprom_send_write(void)
{
	uint8_t signal = 0;
	uint16_t signals = 0;

	signals = eeprom_write_bits_ADDRESS;
	do
	{
		signal = EEPROM_SIGNAL(signals);
		signals++;
		io_write8(board_control_register, signal);
		eeprom_delay();
	} while (signal != 0xFFu);
}

/* Clocks out the 7 bits of the EEPROM address. */
void eeprom_send_address(void)
{
	uint8_t address_bits = 0, signal = 0;
	uint16_t signals = 0;

	signals = 0x7CA8u;
	signal = eeprom_address_signals[0];
	address_bits = game.eeprom_address;
	do
	{
		if ((address_bits & 0x40u) != 0u)
			signal |= 0x80u;
		io_write8(board_control_register, signal);
		eeprom_delay();
		io_write8(board_control_register, signal | EEPROM_SIGNAL(signals));
		signals++;
		eeprom_delay();
		address_bits <<= 1;
		signal = EEPROM_SIGNAL(signals);
		signals++;
	} while (signal != 0xFFu);
}

/* Clocks out the 8 bits of the EEPROM data byte. */
void eeprom_send_data(void)
{
	uint8_t data_bits = 0, signal = 0;
	uint16_t signals = 0;

	signals = 0x7CB7u;
	signal = eeprom_data_signals[0];
	data_bits = game.eeprom_data;
	do
	{
		if ((data_bits & 0x80u) != 0u)
			signal |= 0x80u;
		io_write8(board_control_register, signal);
		eeprom_delay();
		io_write8(board_control_register, signal | EEPROM_SIGNAL(signals));
		signals++;
		eeprom_delay();
		data_bits <<= 1;
		signal = EEPROM_SIGNAL(signals);
		signals++;
	} while (signal != 0xFFu);
}

/* Ends a command (chip select off) */
void eeprom_deselect(void)
{
	uint8_t signal = 0;
	uint16_t signals = 0;

	signals = eeprom_deselect_bits_ADDRESS;
	do
	{
		signal = EEPROM_SIGNAL(signals);
		signals++;
		io_write8(board_control_register, signal);
		eeprom_delay();
	} while (signal != 0xFFu);
}

/* Waits for the EEPROM to finish writing */
void eeprom_wait_ready(void)
{
	uint8_t status_port = 0;

	do
	{
		io_write8(board_control_register, eeprom_wait_signal[0]);
		status_port = io_read8(test_eeprom_port);
	} while ((status_port & 0x20u) == 0u);
}

/* Sends the lock command */
uint16_t eeprom_send_lock(void)
{
	uint8_t signal = 0;
	uint16_t signals = 0;

	signals = eeprom_lock_bits_ADDRESS;
	do
	{
		signal = EEPROM_SIGNAL(signals);
		signals++;
		io_write8(board_control_register, signal);
		eeprom_delay();
	} while (signal != 0xFFu);
	return signals;
}

/* Sends the start of a read command */
void eeprom_send_read(void)
{
	uint8_t signal = 0;
	uint16_t signals = 0;

	signals = eeprom_read_bits_ADDRESS;
	do
	{
		signal = EEPROM_SIGNAL(signals);
		signals++;
		io_write8(board_control_register, signal);
		eeprom_delay();
	} while (signal != 0xFFu);
}

/* Clocks in 8 bits from the EEPROM as the data byte read. */
void eeprom_receive_data(void)
{
	uint32_t rotated_out = 0;
	uint8_t bits_left = 0, data_bit = 0;
	uint16_t signals = 0;
	uint8_t status_port = 0, read_bits = 0;
	uint32_t read_bits_shifted = 0;

	signals = eeprom_receive_bits_ADDRESS;
	bits_left = 8u;
	rotated_out = 0u;
	game.eeprom_read_data = 0u;
	do
	{
		io_write8(board_control_register, EEPROM_SIGNAL(signals));
		signals++;
		eeprom_delay();
		io_write8(board_control_register, EEPROM_SIGNAL(signals));
		signals++;
		eeprom_delay();
		status_port = io_read8(test_eeprom_port);
		data_bit = status_port & 0x10u;
		if (data_bit != 0u)
			data_bit = 1u;
		read_bits = game.eeprom_read_data;
		read_bits_shifted = (read_bits << 1) | rotated_out;
		rotated_out = read_bits >> 7;
		game.eeprom_read_data = read_bits_shifted;
		game.eeprom_read_data |= data_bit;
		bits_left--;
	} while (bits_left != 0u);
}

/* Unused: clocks eight 1 bits into the EEPROM. */
void unused_eeprom_send_ones(void)
{
	uint8_t signal = 0;
	uint16_t signals = 0;

	signals = eeprom_ones_bits_ADDRESS;
	do
	{
		signal = EEPROM_SIGNAL(signals);
		signals++;
		io_write8(board_control_register, signal);
		eeprom_delay();
	} while (signal != 0xFFu);
}

/* Kicks the watchdog and waits between the EEPROM's signals */
void eeprom_delay(void)
{
	uint8_t watchdog_read = 0;

	watchdog_read = io_read8(watchdog_port);
}
