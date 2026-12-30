/**
 *    Name:        board/sound_test.c
 *    Description: the music and sound checks: what only the arcade's board needs, not built
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "board/board.h"

/* The 5 MUSIC CHECK page, by its step */
void test_music_page(uint16_t scroll_fraction_left)
{
	uint32_t line_chosen = 0;
	uint16_t ignored16 = 0, setting = 0;

	switch ((uint16_t)(test_music_page_steps_ADDRESS + (int8_t)(ram.test_page_step << 1)))
	{
	case test_menu_page_steps_ADDRESS:
		test_menu_open(&ignored16, &line_chosen);
		return;
	case 0x6049u:
	case 0x60CBu:
	case 0x60F4u:
	case 0x62CBu:
		test_menu_update(&ignored16, &line_chosen);
		return;
	case test_rom_check_page_steps_ADDRESS:
		test_rom_check_open(test_music_page_steps_ADDRESS);
		return;
	case 0x60A3u:
		test_rom_check_run(&ignored16, &line_chosen);
		return;
	case test_screen_check_page_steps_ADDRESS:
		test_screen_check_draw(&ignored16, &line_chosen);
		return;
	case test_color_check_page_steps_ADDRESS:
		test_color_check_draw(&ignored16, &line_chosen);
		return;
	case test_io_check_page_steps_ADDRESS:
		test_io_check_open(test_music_page_steps_ADDRESS, &ignored16, &line_chosen);
		return;
	case 0x617Fu:
		test_io_check_run(&ignored16, &line_chosen);
		return;
	case test_music_page_steps_ADDRESS:
		test_music_open(test_music_page_steps_ADDRESS);
		return;
	case 0x621Du:
		test_music_first_choice(&ignored16, &line_chosen);
		return;
	case 0x621Fu:
		test_music_choice(&scroll_fraction_left, &line_chosen);
		return;
	case 0x6221u:
		test_music_replay(&ignored16, &line_chosen);
		return;
	case test_sound_page_steps_ADDRESS:
		test_sound_open(test_music_page_steps_ADDRESS);
		return;
	case 0x6279u:
		test_sound_first_choice(&ignored16, &line_chosen);
		return;
	case 0x627Bu:
		test_sound_choice(&scroll_fraction_left, &line_chosen);
		return;
	case 0x627Du:
		test_sound_replay(&ignored16, &line_chosen);
		return;
	case test_options_page_steps_ADDRESS:
		test_options_open(&ignored16, &line_chosen);
		return;
	case test_choose_setting_steps_ADDRESS:
		setting = (uint16_t)leftover_y;
		test_choose_setting_open(test_music_page_steps_ADDRESS, setting, &scroll_fraction_left, &line_chosen);
		return;
	case 0x642Du:
		setting = (uint16_t)leftover_y;
		test_choose_setting_run(setting, &scroll_fraction_left, &line_chosen);
		return;
	case test_factory_setting_page_steps_ADDRESS:
		test_factory_setting_apply(test_music_page_steps_ADDRESS, &ignored16, &line_chosen);
		return;
	case 0x646Fu:
		test_factory_setting_wait(&ignored16, &line_chosen);
		return;
	}
}

/* Waits for the first choice, then plays the music number */
void test_music_first_choice(uint16_t *p_sound_test_command, uint32_t *p_line_chosen)
{
	uint32_t line_chosen = *p_line_chosen;

	test_sound_test_first_press(p_sound_test_command, &line_chosen);
	if (line_chosen)
		test_music_play(p_sound_test_command, &line_chosen);
	*p_line_chosen = line_chosen;
}

/* NEXT MUSIC steps the number (wrapping past 30), REPLAY MUSIC replays it */
void test_music_choice(uint16_t *p_menu_line, uint32_t *p_line_chosen)
{
	uint16_t menu_line = (uint16_t)*p_menu_line;
	uint32_t line_chosen = *p_line_chosen;

	test_menu_update(&menu_line, &line_chosen);
	if (line_chosen)
	{
		menu_line = (menu_line & 0xFFu) | 0x3000u;
		menu_line = test_sound_test_next(ADDRESS(&test_music_number), menu_line);
		line_chosen = test_music_open(ADDRESS(&test_music_number));
	}
	*p_menu_line = menu_line;
	*p_line_chosen = line_chosen;
}

/* Prints the music page */
uint32_t test_music_open(uint16_t tiles)
{
	return test_open_page(tiles, 5u);
}

/* Plays the music number again after the page is printed */
void test_music_replay(uint16_t *p_sound_test_command, uint32_t *p_sound_given)
{
	uint32_t sound_given = *p_sound_given;

	ram.test_page_step--;
	test_music_play(p_sound_test_command, &sound_given);
	*p_sound_given = sound_given;
}

/* Plays the music picked in the sound test, taken from the music list. */
void test_music_play(uint16_t *p_sound_test_command, uint32_t *p_sound_given)
{
	uint32_t sound_given = *p_sound_given;
	uint8_t number = 0;
	uint16_t commands = 0;

	number = test_music_number;
	commands = 0x68EFu;
	number -= 0x30u;
	*p_sound_test_command = SOUND_TEST_COMMAND(commands + (int8_t)number * 0x2u);
	sound_given = vector_queue_sound(*p_sound_test_command);
	*p_sound_given = sound_given;
}

/* On the first line steps the number in number_variable (back to 0 past the last one); stops the sound
   and restarts the timer. */
uint16_t test_sound_test_next(uint16_t number_variable, uint16_t last_and_line)
{
	uint8_t last_number = 0, number = 0;

	last_number = (uint8_t)(last_and_line >> 8);
	if ((uint8_t)last_and_line != 0u)
	{
		test_sound_timer = 0xFAu;
		return test_silence();
	}
	number = BYTE_VARIABLE(number_variable)->value + 1u;
	if (last_number < number)
		number = 0u;
	BYTE_VARIABLE(number_variable)->value = number;
	test_sound_timer = 0xFAu;
	return test_silence();
}

/* On a choice in the menu, restarts the timer and goes to the page's next step */
void test_sound_test_first_press(uint16_t *p_menu_line, uint32_t *p_line_chosen)
{
	uint16_t menu_line = (uint16_t)*p_menu_line;
	uint32_t line_chosen = *p_line_chosen;
	uint8_t menu_line_high = 0;

	test_menu_update(&menu_line, &line_chosen);
	menu_line_high = (uint8_t)(menu_line >> 8);
	if (line_chosen)
	{
		menu_line_high = 0xFAu;
		test_sound_timer = 0xFAu;
		ram.test_page_step++;
	}
	menu_line = (menu_line & 0xFFu) | (menu_line_high << 8);
	*p_menu_line = menu_line;
	*p_line_chosen = line_chosen;
}

/* The 6 SOUND CHECK page, by its step */
void test_sound_page(uint16_t scroll_fraction_left)
{
	uint32_t line_chosen = 0;
	uint16_t ignored16 = 0, setting = 0;

	switch ((uint16_t)(test_sound_page_steps_ADDRESS + (int8_t)(ram.test_page_step << 1)))
	{
	case test_menu_page_steps_ADDRESS:
		test_menu_open(&ignored16, &line_chosen);
		return;
	case 0x6049u:
	case 0x60CBu:
	case 0x60F4u:
	case 0x62CBu:
		test_menu_update(&ignored16, &line_chosen);
		return;
	case test_rom_check_page_steps_ADDRESS:
		test_rom_check_open(test_sound_page_steps_ADDRESS);
		return;
	case 0x60A3u:
		test_rom_check_run(&ignored16, &line_chosen);
		return;
	case test_screen_check_page_steps_ADDRESS:
		test_screen_check_draw(&ignored16, &line_chosen);
		return;
	case test_color_check_page_steps_ADDRESS:
		test_color_check_draw(&ignored16, &line_chosen);
		return;
	case test_io_check_page_steps_ADDRESS:
		test_io_check_open(test_sound_page_steps_ADDRESS, &ignored16, &line_chosen);
		return;
	case 0x617Fu:
		test_io_check_run(&ignored16, &line_chosen);
		return;
	case test_music_page_steps_ADDRESS:
		test_music_open(test_sound_page_steps_ADDRESS);
		return;
	case 0x621Du:
		test_music_first_choice(&ignored16, &line_chosen);
		return;
	case 0x621Fu:
		test_music_choice(&scroll_fraction_left, &line_chosen);
		return;
	case 0x6221u:
		test_music_replay(&ignored16, &line_chosen);
		return;
	case test_sound_page_steps_ADDRESS:
		test_sound_open(test_sound_page_steps_ADDRESS);
		return;
	case 0x6279u:
		test_sound_first_choice(&ignored16, &line_chosen);
		return;
	case 0x627Bu:
		test_sound_choice(&scroll_fraction_left, &line_chosen);
		return;
	case 0x627Du:
		test_sound_replay(&ignored16, &line_chosen);
		return;
	case test_options_page_steps_ADDRESS:
		test_options_open(&ignored16, &line_chosen);
		return;
	case test_choose_setting_steps_ADDRESS:
		setting = (uint16_t)leftover_y;
		test_choose_setting_open(test_sound_page_steps_ADDRESS, setting, &scroll_fraction_left, &line_chosen);
		return;
	case 0x642Du:
		setting = (uint16_t)leftover_y;
		test_choose_setting_run(setting, &scroll_fraction_left, &line_chosen);
		return;
	case test_factory_setting_page_steps_ADDRESS:
		test_factory_setting_apply(test_sound_page_steps_ADDRESS, &ignored16, &line_chosen);
		return;
	case 0x646Fu:
		test_factory_setting_wait(&ignored16, &line_chosen);
		return;
	}
}

/* Waits for the first choice, then plays the sound number */
void test_sound_first_choice(uint16_t *p_sound_test_command, uint32_t *p_line_chosen)
{
	uint32_t line_chosen = *p_line_chosen;

	test_sound_test_first_press(p_sound_test_command, &line_chosen);
	if (line_chosen)
		test_sound_play(p_sound_test_command, &line_chosen);
	*p_line_chosen = line_chosen;
}

/* NEXT SOUND or REPLAY SOUND; the timer running out steps to the next sound by itself */
void test_sound_choice(uint16_t *p_menu_line, uint32_t *p_line_chosen)
{
	uint16_t menu_line = (uint16_t)*p_menu_line;
	uint32_t line_chosen = *p_line_chosen;
	uint8_t timer_before = 0;

	timer_before = test_sound_timer;
	test_sound_timer = timer_before - 1u;
	if (timer_before == 1u)
	{
		menu_line = (menu_line & 0xFFu) | 0xAA00u;
		menu_line = test_sound_test_next(ADDRESS(&test_sound_number), menu_line);
		line_chosen = test_sound_open(ADDRESS(&test_sound_number));
	}
	else
	{
		test_menu_update(&menu_line, &line_chosen);
		if (line_chosen)
		{
			menu_line = (menu_line & 0xFFu) | 0xAA00u;
			menu_line = test_sound_test_next(ADDRESS(&test_sound_number), menu_line);
			line_chosen = test_sound_open(ADDRESS(&test_sound_number));
		}
	}
	*p_menu_line = menu_line;
	*p_line_chosen = line_chosen;
}

/* Prints the sound page */
uint32_t test_sound_open(uint16_t tiles)
{
	return test_open_page(tiles, 6u);
}

/* Plays the sound number again after the page is printed */
void test_sound_replay(uint16_t *p_sound_test_command, uint32_t *p_sound_given)
{
	uint32_t sound_given = *p_sound_given;

	ram.test_page_step--;
	test_sound_play(p_sound_test_command, &sound_given);
	*p_sound_given = sound_given;
}

/* Plays the sound picked in the sound test, taken from the effects' list. */
void test_sound_play(uint16_t *p_sound_test_command, uint32_t *p_sound_given)
{
	uint32_t sound_given = *p_sound_given;
	uint8_t number = 0;
	uint16_t commands = 0;

	number = test_sound_number;
	commands = 0x6799u;
	number -= 0x30u;
	*p_sound_test_command = SOUND_TEST_COMMAND(commands + (int8_t)number * 0x2u);
	sound_given = vector_queue_sound(*p_sound_test_command);
	*p_sound_given = sound_given;
}
