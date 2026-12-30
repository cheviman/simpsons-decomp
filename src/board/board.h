/**
 *    Name:        board/board.h
 *    Description: the board's devices, and the game's functions that only serve them
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#ifndef SIMPSONS_BOARD_H
#define SIMPSONS_BOARD_H

/* For reading: nothing of board/ is built. Where the game calls one of these functions, the runtime has its own
   (runtime/replaced.txt) */
#include "game.h"

/* the board's bus, and the processor's masks of its interrupts */
uint32_t io_read8(uint32_t place);
void io_write8(uint32_t place, uint32_t value);
uint32_t mem_read8(uint32_t place);
uint32_t mem_read16(uint32_t place);
void mem_write8(uint32_t place, uint32_t value);
void mem_write16(uint32_t place, uint32_t value);
void disable_irq(void);
void enable_irq(void);
void disable_firq(void);
void enable_firq(void);
void take_interrupts(void);

/* the board's devices */
#define tile_chip_layer_a_y 0x180Cu
#define tile_chip_layer_a_x 0x1A00u
#define tile_chip_scroll_control 0x1C80u
#define tile_chip_irq_control 0x1D00u
#define tile_chip_banks_0_1 0x1D80u
#define tile_chip_flip 0x1E80u
#define tile_chip_banks_2_3 0x1F00u
#define coin_switch_port 0x1F80u
#define test_eeprom_port 0x1F81u
#define player_1_input_port 0x1F90u
#define player_2_input_port 0x1F91u
#define player_3_input_port 0x1F92u
#define player_4_input_port 0x1F93u
#define sprite_chip_scroll_x 0x1FA0u
#define sprite_chip_scroll_y 0x1FA2u
#define sprite_chip_rom_bottom 0x1FA4u
#define sprite_chip_control_register 0x1FA5u
#define sprite_chip_rom_high 0x1FA6u
#define sprite_chip_rom_middle 0x1FA7u
#define background_priority 0x1FB0u
#define fixed_layer_priority 0x1FB2u
#define layer_a_priority 0x1FB3u
#define layer_b_priority 0x1FB4u
#define colour_bases_back_sprites_fixed 0x1FB9u
#define colour_bases_layers_a_b 0x1FBAu
#define board_output_register 0x1FC0u
#define board_control_register 0x1FC2u
#define sound_irq_port 0x1FC4u
#define sound_command_port 0x1FC6u
#define sound_echo_port 0x1FC7u
#define sprite_chip_rom_first_byte 0x1FC8u
#define sprite_chip_rom_second_byte 0x1FC9u
#define watchdog_port 0x1FCAu
#define tile_chip_layer_b_y 0x380Cu
#define tile_chip_layer_b_x 0x3A00u

/* the game's copies of what it wrote to two of them, which only these functions read */
#define board_control (*memory_byte(0x480Fu))
#define sprite_chip_control (*memory_byte(0x4855u))

uint16_t test_ram_words(uint16_t count, uint16_t start);
uint16_t test_ram_bytes(uint16_t count, uint16_t start);
void add_rom_bytes(uint16_t start, uint16_t count);
uint16_t eeprom_write(uint16_t cell);
uint16_t eeprom_read(uint8_t cell);
void eeprom_send_unlock(void);
void eeprom_send_write(void);
void eeprom_send_address(void);
void eeprom_send_data(void);
void eeprom_deselect(void);
void eeprom_wait_ready(void);
uint16_t eeprom_send_lock(void);
void eeprom_send_read(void);
void eeprom_receive_data(void);
void unused_eeprom_send_ones(void);
void eeprom_delay(void);
void test_sum_tile_rom(uint16_t *p_sum, uint16_t *p_output_and_rom_byte);
uint16_t test_sum_sprite_rom(uint16_t sum);

#endif
