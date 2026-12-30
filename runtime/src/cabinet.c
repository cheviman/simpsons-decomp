/**
 *    Name:        cabinet.c
 *    Description: the game's controls, settings, coin counters, frames and time, and its orders to the sound
 *    Version:     0.1.0
 *    Created:     30-12-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 */
#include "game/cabinet.h"

#include "game/assets.h"
#include "game/support.h"
#include "game_sound.h"

#include <string.h>

#if CABINET_CLOCK != GAME_SOUND_CLOCK
#error "the cabinet gives the sound its own time"
#endif

#define COIN_COUNTERS 2

struct controls game_controls = CONTROLS_IDLE;
uint8_t game_settings[CABINET_SETTINGS];

static uint64_t g_frame;
static uint64_t g_time;
static uint32_t g_outputs;
static uint32_t g_coins[COIN_COUNTERS];

/* ---- the ports' and the runtime's ---- */

uint64_t game_frame_number(void)
{
	return g_frame;
}

uint32_t game_coins_counted(int counter)
{
	return g_coins[counter];
}

void cabinet_reset(bool service)
{
	static const struct controls k_idle = CONTROLS_IDLE;

	memcpy(&game_controls, &k_idle, sizeof(game_controls));
	if (service)
		game_controls.test &= (uint8_t)~CONTROL_TEST;
	memcpy(game_settings, game_assets_factory_settings(), sizeof(game_settings));
	g_frame = 0;
	g_time = 0;
	g_outputs = 0;
	memset(g_coins, 0, sizeof(g_coins));
}

void cabinet_next_frame(void)
{
	const uint64_t due = g_frame * CABINET_FRAME_TIME + CABINET_FIRST_FRAME;

	if (g_time < due)
		g_time = due;
	g_frame++;
}

uint64_t cabinet_time(void)
{
	return g_time;
}

void cabinet_spend(uint32_t time)
{
	g_time += time;
}

/* ---- the game's (game/support.h) ---- */

uint32_t coin_switches(void)
{
	return game_controls.coins;
}

uint32_t player_switches(uint32_t player)
{
	return game_controls.players[player & 3u];
}

uint32_t test_switch_held(void)
{
	cabinet_spend(CABINET_LOOK_TIME);
	return (game_controls.test & CONTROL_TEST) == 0u;
}

/* (a counter counts when its output goes up) */
void set_cabinet_outputs(uint32_t outputs)
{
	for (int counter = 0; counter < COIN_COUNTERS; counter++)
		if ((outputs & ~g_outputs) >> counter & 1u)
			g_coins[counter]++;
	g_outputs = outputs;
}

void send_sound_command(uint32_t command)
{
	game_sound_command((uint8_t)(command >> 8), (uint8_t)command, g_time);
}

uint32_t sound_echo(void)
{
	cabinet_spend(CABINET_SOUND_LOOK_TIME);
	return game_sound_echo(g_time);
}

uint32_t sound_answer(void)
{
	uint32_t answer;

	cabinet_spend(CABINET_SOUND_LOOK_TIME);
	answer = game_sound_answer(g_time);
	return answer << 8 | sound_echo();
}
