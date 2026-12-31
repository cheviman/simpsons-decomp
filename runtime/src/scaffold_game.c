/**
 *    Name:        scaffold_game.c
 *    Description: the translation scaffold as the ports run it (game/game.h): the original program, translated an
 *                 instruction at a time, on the board's model
 *    Version:     0.2.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    A development tool: the game has runtime/src/game.c, and no board. The ports are the same for both.
 *    The frame as kref makes it with frame timing (simpsons/frame.h): when the program waits for its next frame, the
 *    board's VBLANK ends (the frame is drawn) and begins (the board's events: the IRQ, the sprite DMA and its FIRQ), then
 *    the port's game_frame_done. The assets are in place of the ROM, the picture is the game's own screen's
 *    (simpsons/video.h), and the sound the game's own, which game_sound.c and scaffold_sound.c join here to the board's
 *    sound ports.
 */
#include "game/game.h"

#include "game/assets.h"
#include "game/data.h"
#include "game/data_numbers.h"
#include "game/native_sound.h"
#include "game_sound.h"
#include "scaffold_sound.h"
#include "simpsons/data_places.h"
#include "simpsons/frame.h"
#include "simpsons/machine.h"
#include "simpsons/program.h"
#include "simpsons/video.h"

#include <string.h>

#if GAME_SOUND_CLOCK != SIMPSONS_CPU_CLOCK
#error "the board gives the sound its own time"
#endif

struct controls game_controls = CONTROLS_IDLE;
uint8_t game_settings[CABINET_SETTINGS];

static simpsons_frame g_frame;
static bool g_draw;
static const int16_t *g_audio;
static size_t g_audio_count;

void (*game_frame_done)(void);

/* The two ports the sound answers in, brought up to the board's present */
static void sound_sync(void)
{
	simpsons_board.sound_ports[2] = scaffold_sound_answer(simpsons_board.cycles);
	simpsons_board.sound_ports[3] = scaffold_sound_echo(simpsons_board.cycles);
}

/* The program says a command is in the other two */
static void sound_irq(void)
{
	game_sound_command(simpsons_board.sound_ports[0], simpsons_board.sound_ports[1], simpsons_board.cycles);
}

/* The program waits for its next frame: the board's VBLANK, then the port's part, whose controls and settings (the
   port's to change) go to the board */
static void frame(void)
{
	simpsons_video_vblank_end(g_draw ? &g_frame : NULL);
	simpsons_video_vblank_start();
	simpsons_frame_vblank(program_irq_masked());
	memcpy(game_settings, simpsons_board.eeprom.data, sizeof(game_settings));
	if (game_frame_done)
		game_frame_done();
	memcpy(&simpsons_board.controls, &game_controls, sizeof(game_controls));
	memcpy(simpsons_board.eeprom.data, game_settings, sizeof(game_settings));
}

const char *game_load(const char *folder)
{
	/* (the programs' data and the samples as their pieces only, by the places they are known by: no image of the ROM) */
	const game_assets_memory into[GAME_ASSETS_REGIONS] = {
		{ NULL, NULL }, { game_tiles, NULL }, { game_sprites, NULL }, { NULL, NULL },
		{ game_eeprom, NULL } };
	const char *problem = game_assets_load_into(folder, into);

	if (problem)
		return problem;
	if (!data_places_load(DATA_PLACES_FILE))
		return "the program's data by their places are not in " DATA_PLACES_FILE " (tools/extract_assets.py)";
	return native_sound_load();
}

/* (the original's own program: its state has the original's numbers) */
const char *data_numbers_load(const char *path)
{
	(void)path;
	return NULL;
}

const char *game_reset(bool service, bool draw)
{
	simpsons_reset();
	simpsons_board.frame_timing = true;
	simpsons_board.program_at = data_places_at;
	if (service)
		simpsons_board.controls.test &= (uint8_t)~CONTROL_TEST;
	memcpy(&game_controls, &simpsons_board.controls, sizeof(game_controls));
	memcpy(game_settings, simpsons_board.eeprom.data, sizeof(game_settings));
	scaffold_sound_reset(GAME_AUDIO_RATE, simpsons_board.cycles);
	simpsons_board.sound_sync = sound_sync;
	simpsons_board.sound_irq = sound_irq;
	g_audio_count = 0;
	g_draw = draw;
	memset(&g_frame, 0, sizeof(g_frame));
	simpsons_video_reset();
	program_frame = frame;
	program_reset();
	return NULL;
}

void game_run(void)
{
	/* (what the port changed since the reset) */
	memcpy(&simpsons_board.controls, &game_controls, sizeof(game_controls));
	memcpy(simpsons_board.eeprom.data, game_settings, sizeof(game_settings));
	program_run();
}

uint64_t game_frame_number(void)
{
	return simpsons_board.frame;
}

uint32_t game_coins_counted(int counter)
{
	return simpsons_board.coin_counters[counter];
}

void game_poke(uint16_t place, uint8_t value)
{
	simpsons_write(place, value);
}

void game_end_frame(void)
{
	g_audio = game_sound_end_frame(simpsons_board.cycles, &g_audio_count);
}

const struct picture *game_picture(void)
{
	return &g_frame;
}

void game_state_now(struct game_state *state)
{
	simpsons_state(state);
}

uint64_t game_state_hash_now(void)
{
	return simpsons_state_hash();
}

const int16_t *game_audio(size_t *count)
{
	*count = g_audio_count;
	return g_audio;
}

uint32_t game_audio_rate(void)
{
	return native_sound_rate();
}

uint64_t game_sound_samples_hash(void)
{
	uint64_t hash = 0xcbf29ce484222325ull;

	/* (each sample's low byte first, whatever the computer's order) */
	for (size_t index = 0; index < 2u * g_audio_count; index++)
	{
		const uint16_t sample = (uint16_t)g_audio[index];

		hash = (hash ^ (sample & 0xFFu)) * 0x100000001b3ull;
		hash = (hash ^ (sample >> 8)) * 0x100000001b3ull;
	}
	return hash;
}

uint64_t game_sound_state_hash(void)
{
	return native_sound_state_hash();
}
