/**
 *    Name:        game.c
 *    Description: the game as the ports run it: the board with the assets in place of the ROM, the program on
 *                 it, its frames drawn and its sound made
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The frame as kref's reference makes it with frame timing (simpsons/frame.h): when the program waits for its
 *    next frame, the board's VBLANK ends (the video takes the scroll and draws the frame) and begins (the board's
 *    events: the IRQ, the sprite DMA and its FIRQ), then the port's game_frame_done (the controls, the frame's
 *    sound closed, its output). The sound is the game's own engine (game/native_sound.h), which game_sound.c joins to
 *    the program's ports: no sound chip and no sound computer; the video is its own too (simpsons/video.h).
 */
#include "game/game.h"

#include "game/assets.h"
#include "game/data.h"
#include "game/native_sound.h"
#include "game_sound.h"
#include "simpsons/frame.h"
#include "simpsons/machine.h"
#include "simpsons/program.h"
#include "simpsons/video.h"

static simpsons_frame g_frame;
static bool g_draw;
static const int16_t *g_audio;
static size_t g_audio_count;

void (*game_frame_done)(void);

/* The program waits for its next frame: the board's VBLANK, then the port's part */
static void frame(void)
{
	simpsons_video_vblank_end(g_draw ? &g_frame : NULL);
	simpsons_video_vblank_start();
	simpsons_frame_vblank(program_irq_masked());
	if (game_frame_done)
		game_frame_done();
}

const char *game_load(const char *folder)
{
	/* (the programs' data and the samples as their pieces only, by the places they are known by: no image of the ROM) */
	const game_assets_memory into[GAME_ASSETS_REGIONS] = {
		{ NULL, NULL }, { NULL, NULL }, { game_tiles, NULL }, { game_sprites, NULL }, { NULL, NULL },
		{ game_eeprom, NULL } };
	const char *problem = game_assets_load_into(folder, into);

	return problem ? problem : native_sound_load();
}

const char *game_reset(bool service, bool draw)
{
	simpsons_reset();
	simpsons_board.frame_timing = true;
	simpsons_board.program_at = game_assets_program_at;
	if (service)
		simpsons_board.test &= (uint8_t)~SIMPSONS_TEST_SERVICE;
	game_sound_reset(GAME_AUDIO_RATE);
	g_audio_count = 0;
	g_draw = draw;
	simpsons_video_reset();
	program_frame = frame;
	program_reset();
	return NULL;
}

void game_end_frame(void)
{
	g_audio = game_sound_end_frame(&g_audio_count);
}

const simpsons_frame *game_frame(void)
{
	return &g_frame;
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
