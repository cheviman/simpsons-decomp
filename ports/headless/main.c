/**
 *    Name:        main.c
 *    Description: the game with no screen or sound: the controls a script drives, and a recording of the play
 *    Version:     0.2.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    Usage: simpsons_game_headless [--script FILE] [--frames N] [--record FILE] [--sound-wav FILE] [--service]
 *                                  [--assets FOLDER] [--version SET] [--rules LIST]
 *    The game (game/game.h) from its assets (--assets, assets/ by default). The script (simpsons/script.h) is applied when each frame
 *    is done. --record writes what the play shows, sounds and how it stands (game/play_record.h): tools/check_plays.py compares it
 *    with the one kept of the same script. --sound-wav writes the sound the ports play (stereo, 16 bits). --service holds the
 *    test switch from the start.
 *    --rules: what of the other versions the game has, by the names game/rules.h gives ("choose_character,later_fixes");
 *    a version's name stands for all of its own. --version takes the assets of another version whole, its rules with them.
 */
#include "game/game.h"
#include "game/play_record.h"
#include "game/rules.h"
#include "simpsons/script.h"

#include <inttypes.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define USAGE "Usage: simpsons_game_headless [--script FILE] [--frames N] [--record FILE] [--sound-wav FILE] [--service]" \
	" [--assets FOLDER] [--version SET] [--rules LIST]\n"

static uint64_t g_frames = 600;
static FILE *g_record;
static simpsons_script *g_script;
static FILE *g_wav;
static uint32_t g_wav_bytes;

static FILE *open_output(const char *path)
{
	FILE *file = fopen(path, "w");

	if (!file)
	{
		fprintf(stderr, "%s: cannot be written\n", path);
		exit(1);
	}
	return file;
}

static void put_le(FILE *file, uint32_t value, int bytes)
{
	for (int index = 0; index < bytes; index++)
		fputc((int)(value >> (8 * index)) & 0xFF, file);
}

/* The WAV's header, 16-bit stereo at the sound's rate: written first with no length, then again with it */
static void wav_header(void)
{
	const uint32_t rate = game_audio_rate();

	fseek(g_wav, 0, SEEK_SET);
	fwrite("RIFF", 1, 4, g_wav);
	put_le(g_wav, 36u + g_wav_bytes, 4);
	fwrite("WAVEfmt ", 1, 8, g_wav);
	put_le(g_wav, 16, 4);
	put_le(g_wav, 1, 2);
	put_le(g_wav, 2, 2);
	put_le(g_wav, rate, 4);
	put_le(g_wav, rate * 4u, 4);
	put_le(g_wav, 4, 2);
	put_le(g_wav, 16, 2);
	fwrite("data", 1, 4, g_wav);
	put_le(g_wav, g_wav_bytes, 4);
}

static void finish(void)
{
	if (g_wav)
	{
		wav_header();
		fclose(g_wav);
	}
	if (g_record)
		fclose(g_record);
	printf("frames:            %" PRIu64 "\n", game_frame_number());
	printf("coins counted:     %u and %u\n", (unsigned)game_coins_counted(0), (unsigned)game_coins_counted(1));
	fflush(stdout);
	exit(0);
}

/* A frame is done: the controls change, the frame's sound closes and the recording takes it */
static void frame_done(void)
{
	const uint64_t number = game_frame_number();

	simpsons_script_apply(g_script, number, &game_controls, game_set);
	game_end_frame();
	if (g_wav)
	{
		size_t count;
		const int16_t *samples = game_audio(&count);

		for (size_t index = 0; index < 2u * count; index++)
			put_le(g_wav, (uint16_t)samples[index], 2);
		g_wav_bytes += (uint32_t)(4u * count);
	}
	if (g_record)
		play_record_frame(g_record, number, picture_hash(game_picture()), game_sound_samples_hash());
	if (number >= g_frames)
		finish();
}

int main(int argc, char **argv)
{
	const char *assets = "assets", *script_path = NULL, *problem, *version = NULL;
	char version_path[1100];
	bool frames_given = false, service = false;

	for (int index = 1; index < argc; index++)
	{
		const bool has_value = index + 1 < argc;

		if (!strcmp(argv[index], "--frames") && has_value)
		{
			g_frames = strtoull(argv[++index], NULL, 10);
			frames_given = true;
		}
		else if (!strcmp(argv[index], "--record") && has_value)
			g_record = open_output(argv[++index]);
		else if (!strcmp(argv[index], "--sound-wav") && has_value)
		{
			if (!(g_wav = fopen(argv[++index], "wb")))
			{
				fprintf(stderr, "%s: cannot be written\n", argv[index]);
				return 1;
			}
		}
		else if (!strcmp(argv[index], "--script") && has_value)
			script_path = argv[++index];
		else if (!strcmp(argv[index], "--assets") && has_value)
			assets = argv[++index];
		else if (!strcmp(argv[index], "--version") && has_value)
			version = argv[++index];
		else if (!strcmp(argv[index], "--rules") && has_value)
			game_choose_rules(argv[++index]);
		else if (!strcmp(argv[index], "--service"))
			service = true;
		else
		{
			fprintf(stderr, "%s", USAGE);
			return 1;
		}
	}
	/* (another version than the one the assets are of: its own assets in their versions/SET, the rest theirs) */
	if (version)
	{
		snprintf(version_path, sizeof(version_path), "%s/versions/%s", assets, version);
		assets = version_path;
	}
	if ((problem = game_load(assets)) != NULL)
	{
		fprintf(stderr, "The game's assets in %s cannot be read: %s\n", assets, problem);
		return 1;
	}
	if ((problem = game_reset(service, g_record != NULL)) != NULL)
	{
		fprintf(stderr, "The game does not start: %s\n", problem);
		return 1;
	}
	if (script_path)
	{
		char error[256];

		g_script = simpsons_script_load(script_path, error, sizeof(error));
		if (!g_script)
		{
			fprintf(stderr, "%s\n", error);
			return 1;
		}
		if (!frames_given && simpsons_script_frames(g_script))
			g_frames = simpsons_script_frames(g_script);
		simpsons_script_apply(g_script, 0, &game_controls, game_set);
	}
	if (g_wav)
		wav_header();
	game_frame_done = frame_done;
	game_run();
	return 3;
}
