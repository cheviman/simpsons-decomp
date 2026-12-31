/**
 *    Name:        scaffold_sound.c
 *    Description: the sound program's answers to the original program
 *    Version:     0.2.0
 *    Created:     30-12-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The original's power-on test and test mode ask the sound program how the arcade's parts are, with the requests F0 to
 *    FE, and wait for an answer. The game has none of that (tools/game_profile.py, BOARD_TESTS); the translation scaffold
 *    runs the original program, and gets here what the sound program answers.
 */
#include "scaffold_sound.h"

#include "game/native_sound.h"
#include "game_sound.h"

void scaffold_sound_reset(uint32_t rate, uint64_t time)
{
	game_sound_reset(rate, time);
}

uint8_t scaffold_sound_answer(uint64_t time)
{
	game_sound_catch_up(time);
	return (uint8_t)native_sound_answer();
}

uint8_t scaffold_sound_echo(uint64_t time)
{
	game_sound_catch_up(time);
	return (uint8_t)(native_sound_answer() >> 8);
}
