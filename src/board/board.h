/**
 *    Name:        board/board.h
 *    Description: the board's devices, and the game's functions that only serve them
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    31-12-2026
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
#define palette_jobs 0x3C00u

/* the arcade's memory, by its places: where 'size' bytes of it are. The game has none: its variables are struct game's */
void *board_memory(uint32_t place, uint32_t size);
void fill_bytes(uint32_t place, uint32_t value, uint32_t count);

struct byte_variable
{
	uint8_t value;
};

struct word_variable
{
	uint16_t value;
};

#define BYTE_VARIABLE(place) ((struct byte_variable *)board_memory((place), 1u))
#define WORD_VARIABLE(place) ((struct word_variable *)board_memory((place), 2u))

/* variables of the work RAM only these functions have */
#define bonus_2_state_and_timer (*(uint16_t *)board_memory(0x1840u, 2u))
#define window_bank (*(uint8_t *)board_memory(0x480Eu, 1u))
#define board_control (*(uint8_t *)board_memory(0x480Fu, 1u))
#define sprite_chip_control (*(uint8_t *)board_memory(0x4855u, 1u))
#define tile_rom_pages_left (*(uint8_t *)board_memory(0x48E8u, 1u))
#define colour_blocks_left (*(uint8_t *)board_memory(0x48F0u, 1u))
#define eeprom_test_address (*(uint8_t *)board_memory(0x48F0u, 1u))
#define hex_colour (*(uint8_t *)board_memory(0x48F0u, 1u))
#define ramp_colours_left (*(uint8_t *)board_memory(0x48F0u, 1u))
#define result_letters_left (*(uint8_t *)board_memory(0x48F0u, 1u))
#define sprite_rom_passes_left (*(uint8_t *)board_memory(0x48F0u, 1u))
#define test_coin_bits (*(uint8_t *)board_memory(0x48F0u, 1u))
#define colour_block_rows_left (*(uint8_t *)board_memory(0x48F1u, 1u))
#define ramp_rows_left (*(uint8_t *)board_memory(0x48F1u, 1u))
#define test_io_unread_byte (*(uint8_t *)board_memory(0x48F1u, 1u))
#define check_wait_loops (*(uint8_t *)board_memory(0x48F2u, 1u))
#define colour_block_tiles_left (*(uint8_t *)board_memory(0x48F2u, 1u))
#define sprite_rom_address (*(uint16_t *)board_memory(0x48F4u, 2u))
#define sprite_rom_address_high (*(uint8_t *)board_memory(0x48F4u, 1u))
#define sprite_rom_address_low (*(uint16_t *)board_memory(0x48F5u, 2u))
#define sprite_rom_address_middle (*(uint8_t *)board_memory(0x48F5u, 1u))
#define sprite_rom_address_bottom (*(uint8_t *)board_memory(0x48F6u, 1u))
#define tile_rom_address (*(uint16_t *)board_memory(0x48F8u, 2u))
#define tile_rom_page (*(uint8_t *)board_memory(0x48F8u, 1u))
#define rom_sum (*(uint16_t *)board_memory(0x48FAu, 2u))
#define test_music_number (*(uint8_t *)board_memory(0x5915u, 1u))
#define test_sound_number (*(uint8_t *)board_memory(0x5916u, 1u))
#define test_sound_timer (*(uint8_t *)board_memory(0x5917u, 1u))
#define rom_check_step (*(uint8_t *)board_memory(0x5A10u, 1u))
#define rom_check_chip (*(uint8_t *)board_memory(0x5A11u, 1u))
#define rom_check_tile_sums ((uint16_t *)board_memory(0x5A12u, 8u))
#define rom_check_line (*(uint8_t *)board_memory(0x5A1Au, 1u))
#define rom_check_no_sound_cpu (*(uint8_t *)board_memory(0x5A1Bu, 1u))
#define ram_test_start (*(uint16_t *)board_memory(0x5D00u, 2u))
#define check_failed (*(uint8_t *)board_memory(0x5D02u, 1u))
#define check_11f (*(uint8_t *)board_memory(0x5D03u, 1u))
#define check_1j (*(uint8_t *)board_memory(0x5D04u, 1u))
#define check_16g (*(uint8_t *)board_memory(0x5D05u, 1u))
#define check_16f (*(uint8_t *)board_memory(0x5D06u, 1u))
#define check_9g (*(uint8_t *)board_memory(0x5D07u, 1u))
#define check_8g (*(uint8_t *)board_memory(0x5D08u, 1u))
#define check_12c (*(uint8_t *)board_memory(0x5D09u, 1u))

/* what the code leaves in its registers for later code to read, kept as the game's state (the parts of
   them no routine sets before it reads: decompiler/carried.py) */
/* What a routine left in Y that a later one reads before it sets it: the game's state the code carries
   in the register. */
extern uint16_t leftover_y;

uint32_t check_work_ram(void);
void ram_rom_check(void);
void set_check_colours(void);
void print_rom_sum(uint16_t place, uint8_t bad);
uint16_t test_ram_words(uint16_t count, uint16_t start);
uint16_t test_ram_bytes(uint16_t count, uint16_t start);
void add_bank_bytes(void);
void add_fixed_bytes(uint16_t start, uint16_t count);
void add_rom_bytes(uint16_t start, uint16_t count);
uint16_t print_check_result(uint16_t place, uint8_t bad);
void ask_sound_cpu_check(uint16_t *p_wait_left, uint16_t *p_answer);
uint16_t read_sound_rom_sum(void);
uint16_t send_sound_command_and_wait(uint16_t command);
uint16_t eeprom_test(void);
void eeprom_reset_settings(void);
uint16_t eeprom_verify(void);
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
void test_rom_check_page(uint16_t scroll_fraction_left);
uint32_t test_rom_check_open(uint16_t tiles);
void unused_test_rom_check_next_step(void);
void test_rom_check_run(uint16_t *p_menu_line, uint32_t *p_line_chosen);
void test_screen_check_page(uint16_t scroll_fraction_left);
void test_screen_check_draw(uint16_t *p_text_number, uint32_t *p_line_chosen);
void test_color_check_page(uint16_t scroll_fraction_left);
void test_color_check_draw(uint16_t *p_text_number, uint32_t *p_line_chosen);
void test_color_check_draw_ramp(uint16_t *p_tiles, uint16_t *p_tile_and_colour);
void test_io_check_page(uint16_t scroll_fraction_left);
void test_io_check_open(uint16_t tiles, uint16_t *p_text_number, uint32_t *p_line_chosen);
void test_io_check_run(uint16_t *p_menu_line, uint32_t *p_line_chosen);
uint16_t test_io_check_draw_bit(uint16_t tiles, uint8_t bit);
void test_menu_page(uint16_t scroll_fraction_left);
void unused_test_print_hex_word(uint16_t tiles, uint16_t printed_word);
void test_start_buttons_page(void);
void test_back_to_menu(void);
uint16_t test_rom_check_step(uint16_t menu_line);
uint16_t test_rom_check_start(void);
uint16_t test_rom_check_sum_tiles(void);
uint16_t test_rom_check_tiles_result(void);
uint16_t test_rom_check_sum_sprites(void);
uint16_t test_rom_check_1f(uint16_t menu_line);
uint16_t test_rom_check_1d(uint16_t menu_line);
void test_rom_check_done(void);
void test_sum_tile_rom(uint16_t *p_sum, uint16_t *p_output_and_rom_byte);
uint16_t test_sum_sprite_rom(uint16_t sum);
uint16_t test_check_rom_sum(uint16_t sum);
uint16_t test_print_rom_ok(uint16_t sum, uint16_t place);
uint16_t test_print_rom_bad(uint16_t sum, uint16_t place);
uint16_t start_sample_rom_check(void);
void check_sample_rom_1f(void);
void check_sample_rom_1d(void);
void sample_rom_check_answered(uint16_t *p_sample_check_command, uint32_t *p_answered);
void test_music_page(uint16_t scroll_fraction_left);
void test_music_first_choice(uint16_t *p_sound_test_command, uint32_t *p_line_chosen);
void test_music_choice(uint16_t *p_menu_line, uint32_t *p_line_chosen);
uint32_t test_music_open(uint16_t tiles);
void test_music_replay(uint16_t *p_sound_test_command, uint32_t *p_sound_given);
void test_music_play(uint16_t *p_sound_test_command, uint32_t *p_sound_given);
uint16_t test_sound_test_next(uint16_t number_variable, uint16_t last_and_line);
void test_sound_test_first_press(uint16_t *p_menu_line, uint32_t *p_line_chosen);
void test_sound_page(uint16_t scroll_fraction_left);
void test_sound_first_choice(uint16_t *p_sound_test_command, uint32_t *p_line_chosen);
void test_sound_choice(uint16_t *p_menu_line, uint32_t *p_line_chosen);
uint32_t test_sound_open(uint16_t tiles);
void test_sound_replay(uint16_t *p_sound_test_command, uint32_t *p_sound_given);
void test_sound_play(uint16_t *p_sound_test_command, uint32_t *p_sound_given);
uint16_t print_hex_word(uint16_t place, uint16_t value);

/* the program's data as the board's functions read it: by its place */
extern const void *eeprom_address_signals_data;
#define eeprom_address_signals ((const uint8_t *)eeprom_address_signals_data)
extern const void *eeprom_data_signals_data;
#define eeprom_data_signals ((const uint8_t *)eeprom_data_signals_data)
extern const void *eeprom_wait_signal_data;
#define eeprom_wait_signal ((const uint8_t *)eeprom_wait_signal_data)
extern const void *graphics_rom_sums_data;
#define graphics_rom_sums ((const uint16_t *)graphics_rom_sums_data)
extern const void *graphics_rom_result_places_data;
#define graphics_rom_result_places ((const uint16_t *)graphics_rom_result_places_data)
extern const void *sprite_rom_read_banks_data;
#define sprite_rom_read_banks ((const uint8_t *)sprite_rom_read_banks_data)
extern const void *rom_13c_sum_data;
#define rom_13c_sum ((const uint16_t *)rom_13c_sum_data)
extern const void *rom_15c_sum_data;
#define rom_15c_sum ((const uint16_t *)rom_15c_sum_data)
extern const void *rom_16c_sum_data;
#define rom_16c_sum ((const uint16_t *)rom_16c_sum_data)
extern const void *rom_17c_sum_data;
#define rom_17c_sum ((const uint16_t *)rom_17c_sum_data)
#define test_menu_page_steps_ADDRESS 0x6047u    /* 05E047 */
#define test_rom_check_page_steps_ADDRESS 0x60A1u    /* 05E0A1 */
#define test_screen_check_page_steps_ADDRESS 0x60C9u    /* 05E0C9 */
#define test_color_check_page_steps_ADDRESS 0x60F2u    /* 05E0F2 */
#define test_io_check_page_steps_ADDRESS 0x617Du    /* 05E17D */
#define test_music_page_steps_ADDRESS 0x621Bu    /* 05E21B */
#define test_sound_page_steps_ADDRESS 0x6277u    /* 05E277 */
#define test_options_page_steps_ADDRESS 0x62C9u    /* 05E2C9 */
#define test_choose_setting_steps_ADDRESS 0x642Bu    /* 05E42B */
#define test_factory_setting_page_steps_ADDRESS 0x646Du    /* 05E46D */
#define eeprom_unlock_bits_ADDRESS 0x7C7Cu    /* 05FC7C */
#define eeprom_write_bits_ADDRESS 0x7C9Au    /* 05FC9A */
#define eeprom_deselect_bits_ADDRESS 0x7CC7u    /* 05FCC7 */
#define eeprom_lock_bits_ADDRESS 0x7CCCu    /* 05FCCC */
#define eeprom_ones_bits_ADDRESS 0x7CF7u    /* 05FCF7 */
#define eeprom_read_bits_ADDRESS 0x7D08u    /* 05FD08 */
#define eeprom_receive_bits_ADDRESS 0x7D23u    /* 05FD23 */
#define fixed_program_start_ADDRESS 0x8000u    /* 078000 */
#define check_result_texts_ADDRESS 0xE41Bu    /* 07E41B */
#define SOUND_TEST_COMMAND(address) (*(const uint16_t *)data_record((address), 2))
#define EEPROM_SIGNAL(address) (*(const uint8_t *)data_record((address), 1))
#define SCREEN_TEXT_BYTE(address) (*(const uint8_t *)data_record((address), 1))

#endif
