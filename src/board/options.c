/**
 *    Name:        board/options.c
 *    Description: start buttons and the coin/game options: what only the arcade's board needs, not built
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    31-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "board/board.h"

/* The 7 START BUTTON page: with or without start buttons; choosing them turns the premium start off */
void test_start_buttons_page(void)
{
	uint32_t setting_chosen = 0;
	uint8_t choice = 0;
	uint16_t text_and_choice = 0;

	text_and_choice = 7u;
	test_choose_setting(0x5A60u, &text_and_choice, &setting_chosen);
	choice = (uint8_t)text_and_choice;
	if (setting_chosen == 0u || choice == 0u)
		return;
	test_write_setting(0x5A62u, 0u);
	game.test_premium_start = 0u;
}

/* Goes back to the main menu */
void test_back_to_menu(void)
{
	game.test_page_step = 0u;
	game.test_page = 0u;
}
