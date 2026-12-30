/**
 *    Name:        board/rom_check.c
 *    Description: the ROM check page: what only the arcade's board needs, not built
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "board/board.h"

/* Adds up the tile ROM's bytes through the K052109, interrupts off */
void test_sum_tile_rom(uint16_t *p_sum, uint16_t *p_output_and_rom_byte)
{
	uint8_t control = 0, output = 0, rom_byte = 0;
	uint16_t bytes_left = 0, rom_place = 0;
	uint8_t watchdog_read = 0, pages_to_go = 0;

	disable_irq();
	io_write8(tile_chip_irq_control, 0xFBu);
	disable_firq();
	control = board_control & ~4u;
	board_control = control;
	io_write8(board_control_register, control);
	ram.tile_rom_pages_left = 0x40u;
	do
	{
		io_write8(0x1E00u, ram.tile_rom_page);
		rom_place = 0x2000u + (int8_t)ram.rom_check_chip;
		bytes_left = 0x800u;
		output = ram.cabinet_outputs | 8u;
		ram.cabinet_outputs = output;
		io_write8(board_output_register, output);
		do
		{
			watchdog_read = io_read8(watchdog_port);
			rom_byte = mem_read8(rom_place);
			*p_sum += rom_byte;
			rom_place += 4u;
			bytes_left--;
		} while (bytes_left != 0u);
		output = ram.cabinet_outputs & ~8u;
		ram.cabinet_outputs = output;
		io_write8(board_output_register, output);
		ram.tile_rom_page++;
		pages_to_go = ram.tile_rom_pages_left;
		ram.tile_rom_pages_left = pages_to_go - 1u;
	} while (pages_to_go != 1u);
	enable_irq();
	leftover_y = bytes_left;
	take_interrupts();
	io_write8(tile_chip_irq_control, 0xFFu);
	enable_firq();
	leftover_y = bytes_left;
	take_interrupts();
	control = board_control | 4u;
	board_control = control;
	io_write8(board_control_register, control);
	*p_output_and_rom_byte = (output << 8) | rom_byte;
}

/* Adds up 10000 words of a sprite ROM through the K053246, interrupts off */
uint16_t test_sum_sprite_rom(uint16_t sum)
{
	uint8_t control = 0, output = 0;
	uint16_t reads_left = 0;
	uint8_t address_high = 0, first_byte = 0, second_byte = 0, watchdog_read = 0;
	uint32_t next_address = 0;

	reads_left = 0u;
	disable_irq();
	io_write8(tile_chip_irq_control, 0xFBu);
	disable_firq();
	control = board_control & ~4u;
	board_control = control;
	io_write8(board_control_register, control);
	output = ram.cabinet_outputs & 0xDFu;
	ram.cabinet_outputs = output;
	io_write8(board_output_register, output);
	do
	{
		address_high = ram.sprite_rom_address_high;
		io_write8(sprite_chip_rom_high, address_high);
		io_write8(sprite_chip_rom_middle, ram.sprite_rom_address_middle);
		io_write8(sprite_chip_rom_bottom, ram.sprite_rom_address_bottom);
		first_byte = io_read8(sprite_chip_rom_first_byte);
		second_byte = io_read8(sprite_chip_rom_second_byte);
		sum = sum + first_byte + second_byte;
		next_address = (((uint32_t)address_high << 16) | ram.sprite_rom_address_low) + 4u;
		ram.sprite_rom_address_low = (next_address & 0xFF00u) | (uint8_t)next_address;
		ram.sprite_rom_address_high = next_address >> 16;
		watchdog_read = io_read8(watchdog_port);
		reads_left--;
	} while (reads_left != 0u);
	output = ram.cabinet_outputs | 0x20u;
	ram.cabinet_outputs = output;
	io_write8(board_output_register, output);
	enable_irq();
	leftover_y = reads_left;
	take_interrupts();
	io_write8(tile_chip_irq_control, 0xFFu);
	enable_firq();
	leftover_y = reads_left;
	take_interrupts();
	control = board_control | 4u;
	board_control = control;
	io_write8(board_control_register, control);
	return sum;
}
