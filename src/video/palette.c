/**
 *    Name:        video/palette.c
 *    Description: the palette requests and the palette jobs that run them a frame at a time
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Unused: does nothing. */
void unused_palette_no_op(void)
{
}

/* Starts a palette request of the kind palette_request_kind says, with its argument */
uint16_t palette_request(uint16_t request)
{
	uint8_t request_high = 0;

	request_high = request >> 8;
	switch (ram.palette_request_kind)
	{
	case PALETTE_REQUEST_NONE:
	case PALETTE_REQUEST_SETS:
		return request_palette_sets(request);
	case PALETTE_REQUEST_EFFECT:
		return request_palette_effect(request);
	case PALETTE_REQUEST_BACKGROUND_COLOUR:
		return request_background_colour(request);
	case PALETTE_REQUEST_DARKEN:
	case PALETTE_REQUEST_BRIGHTEN:
		return ADDRESS(request_palette_fade(request));
	case PALETTE_REQUEST_WHITE_FLASH:
		return ADDRESS(request_white_flash(request));
	case PALETTE_REQUEST_CLEAR:
		return request_palette_clear(request_high);
	}
	unreachable();
}

/* Takes a free palette job for a load of palette sets: which of the set's loads and the set */
uint16_t request_palette_sets(uint16_t request)
{
	uint32_t no_free_job = 0;
	struct palette_job *palette_job = NULL;
	uint16_t loads_and_set = 0;

	ram.palette_request_word = request;
	find_free_palette_job(&palette_job, &no_free_job);
	if (no_free_job == 0u)
	{
		ram.palette_request_saved_bank = ram.window_bank;
		palette_job->kind = 1u;
		loads_and_set = ram.palette_request_word;
		palette_job->sets.loads = loads_and_set >> 8;
		palette_job->sets.set = loads_and_set;
		ram.window_bank = ram.palette_request_saved_bank;
	}
	return ADDRESS(palette_job);
}

/* Starts a palette effect again in the caller's job when that job runs one, else in a new job */
void request_palette_effect_in_slot(struct palette_job *palette_job, uint16_t request)
{
	const struct palette_effect *effect = NULL;
	uint8_t effect_low = 0, job_kind = 0;
	uint16_t effect_at = 0;

	effect_low = request;
	ram.palette_request_word = request;
	job_kind = palette_job->kind;
	if (job_kind != 2u)
	{
		request = (job_kind << 8) | effect_low;
		request_palette_effect(request);
		return;
	}
	ram.palette_request_saved_bank = ram.window_bank;
	palette_job->kind = 2u;
	ram.window_bank = PALETTE_EFFECTS_DATA;
	palette_job->effect.direction = 0u;
	palette_job->effect.repeats = 0u;
	effect_at = palette_effects[ram.palette_request_word];
	effect = DATA_OF(PALETTE_EFFECTS_DATA, struct palette_effect, effect_at);
	palette_job->effect.extra_colours = effect->extra_colours;
	palette_job->effect.frames_waited = effect->delay;
	palette_job->effect.delay = palette_job->effect.frames_waited;
	palette_job->effect.step = effect_at + 4u;
	ram.window_bank = ram.palette_request_saved_bank;
}

/* Takes a free palette job for a palette effect, setting its colours a step, its delay and its first
   step. */
uint16_t request_palette_effect(uint16_t request)
{
	const struct palette_effect *effect = NULL;
	uint32_t no_free_job = 0;
	struct palette_job *palette_job = NULL;
	uint16_t effect_at = 0;

	ram.palette_request_word = request;
	find_free_palette_job(&palette_job, &no_free_job);
	if (no_free_job == 0u)
	{
		ram.palette_request_saved_bank = ram.window_bank;
		palette_job->kind = 2u;
		ram.window_bank = PALETTE_EFFECTS_DATA;
		palette_job->effect.direction = 0u;
		palette_job->effect.repeats = 0u;
		effect_at = palette_effects[ram.palette_request_word];
		effect = DATA_OF(PALETTE_EFFECTS_DATA, struct palette_effect, effect_at);
		palette_job->effect.extra_colours = effect->extra_colours;
		palette_job->effect.frames_waited = effect->delay;
		palette_job->effect.delay = palette_job->effect.frames_waited;
		palette_job->effect.step = effect_at + 4u;
		ram.window_bank = ram.palette_request_saved_bank;
	}
	return ADDRESS(palette_job);
}

/* Takes a free palette job to set the background colour */
uint16_t request_background_colour(uint16_t request)
{
	uint32_t no_free_job = 0;
	struct palette_job *palette_job = NULL;

	ram.palette_request_word = request;
	find_free_palette_job(&palette_job, &no_free_job);
	if (no_free_job == 0u)
	{
		palette_job->kind = 3u;
		palette_job->background.colour = ram.palette_request_word;
	}
	return ADDRESS(palette_job);
}

/* Takes a free palette job to darken or brighten the palette ranges that the request's bits name. */
struct palette_job *request_palette_fade(uint16_t request)
{
	uint32_t no_free_job = 0;
	struct palette_job *palette_job = NULL;

	ram.palette_request_word = request;
	find_free_palette_job(&palette_job, &no_free_job);
	if (no_free_job)
		return palette_job;
	palette_job->fade.frames_left &= 0xFFu;
	palette_job->fade.frames_left = (palette_job->fade.frames_left & 0xFF00u) | ram.palette_request_argument;
	palette_job->kind = ram.palette_request_kind;
	ram.palette_fade_ranges = 0u;
	if ((ram.palette_request_bits & 0x10u) != 0u)
		ram.palette_fade_ranges_high = 0x40u;
	if ((ram.palette_request_bits & 8u) != 0u)
	{
		ram.palette_fade_ranges_high |= 0x3Fu;
		ram.palette_fade_ranges_low = 0xC0u;
	}
	if ((ram.palette_request_bits & 4u) != 0u)
		ram.palette_fade_ranges_low |= 0x30u;
	if ((ram.palette_request_bits & 2u) != 0u)
		ram.palette_fade_ranges_low |= 0xCu;
	if ((ram.palette_request_bits & 1u) != 0u)
		ram.palette_fade_ranges_low |= 3u;
	palette_job->fade.ranges = ram.palette_fade_ranges;
	palette_job->fade.ranges_left = palette_job->fade.ranges;
	return palette_job;
}

/* Takes a free palette job for a white flash: a palette bank turned white and the choice of palettes
   that shows it on the layers the request's bits name */
struct palette_job *request_white_flash(uint16_t request)
{
	uint32_t no_free_job = 0;
	uint8_t layer_bits = 0, priority = 0;
	uint16_t colour_place = 0, words_left = 0, flash_request = 0, flash_priorities = 0;
	struct palette_job *palette_job = NULL;

	ram.palette_request_word = request;
	find_free_palette_job(&palette_job, &no_free_job);
	if (no_free_job)
		return palette_job;
	colour_place = PALETTE_AT(96);
	for (words_left = 0x100u; words_left != 0u; words_left--)
	{
		set_palette_colour(colour_place, 0xFFFFu);
		colour_place += 2u;
	}
	ram.white_flash_priorities = 0u;
	ram.white_flash_priorities_high = 0x10u;
	layer_bits = ram.palette_request_bits;
	if ((layer_bits & 1u) != 0u)
		ram.white_flash_priorities_high = 0x30u;
	priority = 0u;
	if ((layer_bits & 8u) != 0u)
		priority = 0xCu;
	ram.white_flash_priorities_high |= priority;
	ram.white_flash_priorities_low = 0x28u;
	if ((layer_bits & 4u) != 0u)
		ram.white_flash_priorities_low = 0x30u;
	priority = 4u;
	if ((layer_bits & 2u) != 0u)
		priority = 6u;
	ram.white_flash_priorities_low |= priority;
	palette_job->kind = 6u;
	flash_request = ram.palette_request_word;
	palette_job->flash.flash_layers = flash_request >> 8;
	palette_job->flash.frames_left = flash_request;
	flash_priorities = ram.white_flash_priorities;
	palette_job->flash.background_sprites_text = flash_priorities >> 8;
	palette_job->flash.layers_a_b = flash_priorities;
	return palette_job;
}

/* Takes a free palette job to clear the palette ranges the request's bits name */
uint16_t request_palette_clear(uint8_t request)
{
	uint32_t no_free_job = 0;
	struct palette_job *palette_job = NULL;

	ram.palette_request_bits = request;
	find_free_palette_job(&palette_job, &no_free_job);
	if (no_free_job == 0u)
	{
		palette_job->clearing.ranges = ram.palette_request_bits;
		palette_job->kind = 7u;
	}
	return ADDRESS(palette_job);
}

/* Runs each of the 64 palette jobs that is in use, by its kind */
void run_palette_jobs(void)
{
	struct palette_job *palette_job = NULL;
	uint8_t slot_kind = 0;

	palette_job = PALETTE_JOB(palette_jobs);
	for (ram.palette_jobs_left = 0x40u; ram.palette_jobs_left != 0u; ram.palette_jobs_left--)
	{
		slot_kind = palette_job->kind;
		if (slot_kind != PALETTE_JOB_NONE)
		{
			switch (slot_kind & 0x7Fu)
			{
			case PALETTE_JOB_NONE:
			case PALETTE_JOB_LOAD_SETS:
				palette_job_load_sets(palette_job);
				break;
			case PALETTE_JOB_EFFECT:
				palette_job_effect(palette_job);
				break;
			case PALETTE_JOB_BACKGROUND_COLOUR:
				palette_job_background_colour(palette_job);
				break;
			case PALETTE_JOB_DARKEN:
				palette_job_darken(palette_job);
				break;
			case PALETTE_JOB_BRIGHTEN:
				palette_job_brighten(palette_job);
				break;
			case PALETTE_JOB_WHITE_FLASH:
				palette_job_white_flash(palette_job);
				break;
			case PALETTE_JOB_CLEAR:
				palette_job_clear(palette_job);
				break;
			}
		}
		palette_job = AFTER(palette_job, 1);
	}
}

/* Palette job 1: loads the set's palettes whose bits the job holds, and frees the job */
void palette_job_load_sets(struct palette_job *palette_job)
{
	uint8_t palettes = 0, set_number = 0;
	const struct palette_load *palette_load = NULL, **set_table = NULL;

	ram.window_bank = PALETTES_DATA;
	palette_job->kind = PALETTE_JOB_NONE;
	ram.palette_loads_wanted = palette_job->sets.loads;
	set_table = palette_sets;
	set_number = palette_job->sets.set;
	if ((set_number & 0x80u) != 0u)
	{
		set_table = palette_sets_high;
		set_number &= 0x7Fu;
	}
	palette_load = set_table[set_number];
	for (ram.palette_loads_left = 4u; ram.palette_loads_left != 0u; ram.palette_loads_left--)
	{
		if ((ram.palette_loads_wanted & 1u) != 0u)
		{
			palettes = palette_load->palettes;
			load_palettes(palette_load->destination, LIST_OF(PALETTES_DATA, uint16_t, palette_load->source), palettes);
		}
		palette_load++;
		ram.palette_loads_wanted >>= 1;
	}
}

/* Palette job 2: after the effect's delay runs its next step, forward or backward, or the command the
   step holds */
void palette_job_effect(struct palette_job *palette_job)
{
	uint32_t effect_ended = 0;
	int8_t step_mark = 0;
	uint16_t step = 0;

	ram.window_bank = PALETTE_EFFECTS_DATA;
	if (palette_job->effect.frames_waited != palette_job->effect.delay)
	{
		palette_job->effect.frames_waited++;
		return;
	}
	palette_job->effect.frames_waited = 0u;
	step = palette_job->effect.step;
	step_mark = (uint8_t)(DATA_OF(PALETTE_EFFECTS_DATA, struct palette_effect_step, palette_job->effect.step)->address >> 8);
	if (step_mark >= 0)
	{
		switch (palette_job->effect.direction & 0x7Fu)
		{
		case PALETTE_EFFECT_FORWARD:
			palette_effect_forward(step, palette_job);
			break;
		case PALETTE_EFFECT_BACKWARD:
			palette_effect_backward(step, palette_job);
			break;
		}
	}
	else
	{
		palette_effect_command(palette_job, step_mark, &step, &effect_ended);
		if (effect_ended == 0u)
		{
			switch (palette_job->effect.direction & 0x7Fu)
			{
			case PALETTE_EFFECT_FORWARD:
				palette_effect_forward(step, palette_job);
				break;
			case PALETTE_EFFECT_BACKWARD:
				palette_effect_backward(step, palette_job);
				break;
			}
			return;
		}
	}
}

/* Sets the colours of the effect's step and moves to the next step */
void palette_effect_forward(uint16_t step, struct palette_job *palette_job)
{
	uint16_t colour_place = 0;
	uint16_t colour = 0;

	ram.palette_effect_colours_left = palette_job->effect.extra_colours;
	palette_job->effect.step = step;
	for (;;)
	{
		colour_place = DATA_OF(PALETTE_EFFECTS_DATA, struct palette_effect_step, palette_job->effect.step)->address;
		colour = DATA_OF(PALETTE_EFFECTS_DATA, struct palette_effect_step, palette_job->effect.step)->colour;
		palette_job->effect.step += 4u;
		set_palette_colour(colour_place, colour);
		if (ram.palette_effect_colours_left == 0u)
			break;
		ram.palette_effect_colours_left--;
	}
}

/* Sets the colours of the effect's step and moves to the one before; at its first step the effect runs
   forward again */
void palette_effect_backward(uint16_t step, struct palette_job *palette_job)
{
	uint16_t colour_place = 0;
	uint16_t colour = 0;

	ram.palette_effect_colours_left = palette_job->effect.extra_colours;
	palette_job->effect.step = step;
	for (;;)
	{
		colour_place = DATA_OF(PALETTE_EFFECTS_DATA, struct palette_effect_step, palette_job->effect.step)->address;
		colour = DATA_OF(PALETTE_EFFECTS_DATA, struct palette_effect_step, palette_job->effect.step)->colour;
		palette_job->effect.step += 4u;
		set_palette_colour(colour_place, colour);
		if (ram.palette_effect_colours_left == 0u)
			break;
		palette_job->effect.step -= 8u;
		ram.palette_effect_colours_left--;
	}
	palette_job->effect.step -= 8u;
	if ((int16_t)DATA_OF(PALETTE_EFFECTS_DATA, struct palette_effect_step, palette_job->effect.step)->address < 0)
	{
		palette_job->effect.direction = PALETTE_EFFECT_FORWARD;
		palette_job->effect.step += 4u;
	}
}

/* Runs the command of an effect's step: stop, reverse or repeat */
void palette_effect_command(struct palette_job *palette_job, uint8_t step_mark, uint16_t *p_step, uint32_t *p_effect_ended)
{
	uint32_t effect_ended = *p_effect_ended;

	switch (step_mark & 0x7Fu)
	{
	case PALETTE_EFFECT_STOP:
		effect_ended = palette_effect_stop(palette_job);
		break;
	case PALETTE_EFFECT_REVERSE:
		palette_effect_reverse(palette_job, p_step, &effect_ended);
		break;
	case PALETTE_EFFECT_REPEAT:
		palette_effect_repeat(palette_job, p_step, &effect_ended);
		break;
	}
	*p_effect_ended = effect_ended;
}

/* An effect's command 80: the effect ends and its job is freed */
uint32_t palette_effect_stop(struct palette_job *palette_job)
{
	palette_job->kind = PALETTE_JOB_NONE;
	return 1u;
}

/* An effect's command 81: the effect runs backward from its last step */
void palette_effect_reverse(struct palette_job *palette_job, uint16_t *p_step, uint32_t *p_effect_ended)
{
	palette_job->effect.direction = PALETTE_EFFECT_BACKWARD;
	*p_step -= 4u;
	palette_job->effect.step = *p_step;
	*p_effect_ended = 0u;
}

/* An effect's command 82: goes back to the step it names, the number of times it says (FF for ever),
   then on */
void palette_effect_repeat(struct palette_job *palette_job, uint16_t *p_step, uint32_t *p_effect_ended)
{
	const struct palette_effect_repeat_step *repeat_step = NULL;
	uint16_t step = *p_step;
	uint32_t effect_ended = 0;
	uint8_t repeat_count = 0;

	repeat_step = DATA_OF(PALETTE_EFFECTS_DATA, struct palette_effect_repeat_step, *p_step);
	repeat_count = repeat_step->repeats;
	if (repeat_count == 0xFFu)
	{
		step = repeat_step->target + 4u;
		palette_job->effect.step = step;
		effect_ended = 0u;
	}
	else if (repeat_count == palette_job->effect.repeats)
	{
		palette_job->effect.repeats = 0u;
		step += 4u;
		palette_job->effect.step = step;
		effect_ended = 0u;
	}
	else
	{
		palette_job->effect.repeats++;
		step = repeat_step->target + 4u;
		palette_job->effect.step = step;
		effect_ended = 0u;
	}
	*p_step = step;
	*p_effect_ended = effect_ended;
}

/* Palette job 3: sets the background colour and frees the job */
void palette_job_background_colour(struct palette_job *palette_job)
{
	set_palette_colour(PALETTE_AT(96), palette_job->background.colour);
	palette_job->kind = PALETTE_JOB_NONE;
}

/* Palette job 4: a step of a fade to dark */
void palette_job_darken(struct palette_job *palette_job)
{
	ram.palette_fade_brightens = DARKEN_COLOUR;
	if (palette_job->fade.frames_left == 0u)
	{
		palette_job->kind = PALETTE_JOB_NONE;
		return;
	}
	palette_job_fade(palette_job);
}

/* Palette job 5: a step of a fade to bright */
void palette_job_brighten(struct palette_job *palette_job)
{
	ram.palette_fade_brightens = BRIGHTEN_COLOUR;
	palette_job_fade(palette_job);
}

/* A step of a fade: each colour of the step's palette range darkened or brightened by one when the job's
   mask names it; the job ends when its frames run out */
void palette_job_fade(struct palette_job *palette_job)
{
	uint16_t colour_place = 0;
	const struct fade_range *range_record = NULL;

	palette_job->fade.frames_left--;
	if (palette_job->fade.range == 0x10u)
	{
		palette_job->fade.ranges_left = palette_job->fade.ranges;
		palette_job->fade.range = 0u;
	}
	if ((palette_job->fade.ranges_left & 1u) != 0u)
	{
		range_record = &fade_ranges[palette_job->fade.range];
		ram.palette_fade_colours_left = range_record->colours;
		colour_place = range_record->address;
		do
		{
			switch (ram.palette_fade_brightens & 0x7Fu)
			{
			case DARKEN_COLOUR:
				darken_colour(colour_place);
				break;
			case BRIGHTEN_COLOUR:
				brighten_colour(colour_place);
				break;
			}
			colour_place += 2u;
		} while (--ram.palette_fade_colours_left != 0u);
	}
	palette_job->fade.ranges_left >>= 1;
	palette_job->fade.range++;
}

/* Palette job 6: the white flash every other frame for its frames, then the white palette bank cleared
   and the job freed */
void palette_job_white_flash(struct palette_job *palette_job)
{
	uint16_t colour_place = 0, words_left = 0;

	if (--palette_job->flash.frames_left != 0u)
	{
		if ((ram.frame_count & 1u) == 0u)
			set_screen_colours(palette_job->flash.background_sprites_text, palette_job->flash.layers_a_b);
		else
			show_screen();
		return;
	}
	colour_place = PALETTE_AT(96);
	for (words_left = 0x100u; words_left != 0u; words_left--)
	{
		set_palette_colour(colour_place, 0u);
		colour_place += 2u;
	}
	palette_job->kind = PALETTE_JOB_NONE;
	show_screen();
}

/* Palette job 7: clears the palette ranges whose bits the job holds, and frees the job */
void palette_job_clear(struct palette_job *palette_job)
{
	const struct palette_clear *clear_record = NULL;

	palette_job->kind = PALETTE_JOB_NONE;
	ram.palette_clear_range = 0u;
	ram.palette_clear_bits = palette_job->clearing.ranges;
	do
	{
		if ((ram.palette_clear_bits & 1u) != 0u)
		{
			clear_record = &palette_clears[ram.palette_clear_range];
			clear_palette(clear_record->address, clear_record->extra_bytes + 1u);
		}
		ram.palette_clear_bits >>= 1;
	} while (++ram.palette_clear_range != 4u);
}

/* Finds a free palette job among the 64; carry when there is none */
void find_free_palette_job(struct palette_job **p_palette_job, uint32_t *p_no_free_job)
{
	uint32_t no_free_job = 0;
	struct palette_job *palette_job = NULL;

	palette_job = PALETTE_JOB(palette_jobs);
	ram.palette_jobs_left = 0x40u;
	for (;;)
	{
		if (palette_job->kind == 0u)
		{
			no_free_job = 0u;
			break;
		}
		palette_job = AFTER(palette_job, 1);
		if (--ram.palette_jobs_left == 0u)
		{
			no_free_job = 1u;
			break;
		}
	}
	*p_palette_job = palette_job;
	*p_no_free_job = no_free_job;
}

/* Copies palette_count palettes of 16 colours from the palette data into the screen's palettes. */
void load_palettes(uint16_t destination, const uint16_t *source, uint8_t palette_count)
{
	uint16_t colour = 0;

	ram.window_bank = PALETTES_DATA;
	ram.palettes_to_load = palette_count;
	do
	{
		for (ram.palette_colours_left = 0x10u; ram.palette_colours_left != 0u; ram.palette_colours_left--)
		{
			colour = *source;
			source++;
			set_palette_colour(destination, colour);
			destination += 2u;
		}
	} while (--ram.palettes_to_load != 0u);
}

/* Takes one step off each component of a colour that is not at 0 */
void darken_colour(uint16_t colour_place)
{
	uint8_t colour_high = 0;
	uint16_t darker_colour = 0;

	ram.fade_steps = 0u;
	ram.fade_colour = palette_colour_at(colour_place);
	colour_high = ram.fade_colour >> 8;
	if ((colour_high & ~7u) != 0u)
		ram.fade_steps_high = 8u;
	if ((ram.fade_colour_high & 3u) != 0u || (ram.fade_colour_low & 0xC0u) != 0u)
		ram.fade_steps_low = 0x40u;
	if ((ram.fade_colour_low & 0x1Eu) != 0u)
		ram.fade_steps_low |= 2u;
	darker_colour = ram.fade_colour - ram.fade_steps;
	set_palette_colour(colour_place, darker_colour);
}

/* Adds one step to each component of a colour that is not at its top */
void brighten_colour(uint16_t colour_place)
{
	uint8_t colour_high = 0;
	uint16_t brighter_colour = 0;

	ram.fade_steps = 0u;
	ram.fade_colour = palette_colour_at(colour_place);
	colour_high = ram.fade_colour >> 8;
	if ((colour_high & 0x78u) != 0x78u)
		ram.fade_steps_high = 4u;
	if ((ram.fade_colour_high & 3u) != 3u || (ram.fade_colour_low & 0xC0u) != 0xC0u)
		ram.fade_steps_low = 0x20u;
	if ((ram.fade_colour_low & 0x1Eu) != 0x1Eu)
		ram.fade_steps_low |= 1u;
	brighter_colour = ram.fade_colour + ram.fade_steps;
	set_palette_colour(colour_place, brighter_colour);
}
