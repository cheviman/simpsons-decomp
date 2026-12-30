/**
 *    Name:        board/jump_table.c
 *    Description: the fixed program's entry points for the banks (an LBRA each) and the routines the decompiler folded into them: what only the arcade's board needs, not built
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "board/board.h"

/* Jumps to print_game_text. */
void vector_print_game_text(uint16_t text_number)
{
	print_game_text(text_number);
}

/* Jumps to ask_sound_cpu_check. */
void vector_ask_sound_cpu_check(uint16_t *p_wait_left, uint16_t *p_answer)
{
	ask_sound_cpu_check(p_wait_left, p_answer);
}

/* Asks the sound program to check the sample ROMs (command FE88), without waiting. */
uint16_t start_sample_rom_check(void)
{
	uint8_t ignored_irq_read = 0;

	io_write16(sound_command_port, 0xFE88u);
	ignored_irq_read = io_read8(sound_irq_port);
	return 0xFE88u;
}

/* Asks the sound program for the check of the sample ROM 1F (commands F585 and F484), waiting for each
   answer. */
void check_sample_rom_1f(void)
{
	send_sound_command_and_wait(0xF585u);
	send_sound_command_and_wait(0xF484u);
}

/* Asks the sound program for the check of the sample ROM 1D (commands F787 and F686), waiting for each
   answer. */
void check_sample_rom_1d(void)
{
	send_sound_command_and_wait(0xF787u);
	send_sound_command_and_wait(0xF686u);
}

/* Sets Z when the sound program has answered start_sample_rom_check (its echo is 88). */
void sample_rom_check_answered(uint16_t *p_sample_check_command, uint32_t *p_answered)
{
	uint32_t answered = *p_answered;
	uint8_t echoed = 0;

	echoed = io_read8(sound_echo_port);
	answered = (uint8_t)(0x88u - echoed) == 0u;
	*p_sample_check_command = (*p_sample_check_command & 0xFF00u) | 0x88u;
	*p_answered = answered;
}

/* Jumps to print_hex_word. */
uint16_t vector_print_hex_word(uint16_t place, uint16_t value)
{
	return print_hex_word(place, value);
}
