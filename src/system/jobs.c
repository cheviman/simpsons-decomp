/**
 *    Name:        system/jobs.c
 *    Description: the queues: the main loop's jobs and the sound commands, and the jobs themselves
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Puts the job A with its argument B in the main loop's queue (job 0, a screen clear, is counted until
   done). */
void queue_job(uint8_t job, uint8_t argument)
{
	uint16_t queue_place = 0;
	struct queued_job *job_slot_place = NULL;

	if (job == 0u)
		ram.layer_clear_pending++;
	job_slot_place = QUEUED_JOB(ram.job_queue_write);
	queue_place = ADDRESS(job_slot_place) + 2u;
	job_slot_place->job = (job << 8) | argument;
	if (queue_place >= ADDRESS(&ram.high_scores))
		queue_place = ADDRESS(&ram.job_queue);
	ram.job_queue_write = queue_place;
}

/* Queues the sound command D, unless it is FFFF or the attract runs with its sound off. */
void queue_sound(uint16_t command)
{
	if (command == SOUND_NONE || (ram.in_attract != 0u && ram.attract_sound == 0u))
		return;
	queue_sound_always(command);
}

/* Queues the sound command D, unless it is FFFF or the attract runs. */
void queue_sound_unless_attract(uint16_t command)
{
	if (command == SOUND_NONE || ram.in_attract != 0u)
		return;
	queue_sound_always(command);
}

/* Queues the sound command D unless it is FFFF. */
void queue_sound_always(uint16_t command)
{
	uint16_t queue_place = 0;
	struct queued_sound *sound_slot_place = NULL;

	if (command == SOUND_NONE)
		return;
	sound_slot_place = QUEUED_SOUND(ram.sound_queue_write);
	queue_place = ADDRESS(sound_slot_place) + 2u;
	sound_slot_place->command = command;
	if (queue_place > ADDRESS(&ram.sound_queue) + 0x3Bu)
		queue_place = ADDRESS(&ram.sound_queue);
	ram.sound_queue_write = queue_place;
}

/* Job 0: clears the tile layers B names (0 all, 1 the text layer, 2 layer A, 3 layer B) and marks the
   clears done. */
void job_clear_screen(uint8_t layers_to_clear)
{
	switch (layers_to_clear & 0x7Fu)
	{
	case JOB_CLEAR_ALL_LAYERS:
		job_clear_all_layers();
		break;
	case JOB_CLEAR_TEXT_LAYER:
		job_clear_text_layer();
		break;
	case JOB_CLEAR_LAYER_A:
		job_clear_layer_a();
		break;
	case JOB_CLEAR_LAYER_B:
		job_clear_layer_b();
		break;
	}
	ram.layer_clear_pending = 0u;
}

/* Clears the three tile layers (job 0 with B 0). */
void job_clear_all_layers(void)
{
	clear_tile_layers();
}

/* Clears the text layer (job 0 with B 1). */
void job_clear_text_layer(void)
{
	clear_text_layer();
}

/* Clears layer A (job 0 with B 2). */
void job_clear_layer_a(void)
{
	clear_layer_a();
}

/* Clears layer B (job 0 with B 3). */
void job_clear_layer_b(void)
{
	clear_layer_b();
}

/* Job 1: prints the game's text B in the colour job 2 set. */
void job_print_game_text(uint8_t game_text)
{
	print_game_text(ram.text_colour, game_text);
}

/* Job 2: sets the colour job 1 prints in. */
void job_set_text_colour(uint8_t colour)
{
	ram.text_colour = colour;
}

/* Job 3: adds score_additions' entry B to Marge's score (player 1). */
void job_add_marge_score(uint8_t addition)
{
	add_score(BCD_WORD(ADDRESS(&ram.marge_score)), addition);
}

/* Job 4: adds score_additions' entry B to Homer's score (player 2). */
void job_add_homer_score(uint8_t addition)
{
	add_score(BCD_WORD(ADDRESS(&ram.homer_score)), addition);
}

/* Job 5: adds score_additions' entry B to Bart's score (player 3). */
void job_add_bart_score(uint8_t addition)
{
	add_score(BCD_WORD(ADDRESS(&ram.bart_score)), addition);
}

/* Job 6: adds score_additions' entry B to Lisa's score (player 4). */
void job_add_lisa_score(uint8_t addition)
{
	add_score(BCD_WORD(ADDRESS(&ram.lisa_score)), addition);
}

/* Jobs 7 to 15: nothing. */
void job_none(void)
{
}
