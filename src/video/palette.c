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
struct palette_job *palette_request(uint16_t request)
{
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
		return request_palette_fade(request);
	case PALETTE_REQUEST_WHITE_FLASH:
		return request_white_flash(request);
	case PALETTE_REQUEST_CLEAR:
		return request_palette_clear(request >> 8);
	}
	unreachable();
}

/* Takes a free palette job for a load of palette sets: which of the set's loads and the set */
struct palette_job *request_palette_sets(uint16_t request)
{
	ram.palette_request_word = request;
	struct palette_job *palette_job = find_free_palette_job();
	if (ram.palette_jobs_left != 0)
	{
		ram.palette_request_saved_bank = ram.window_bank;
		palette_job->kind = 1;
		uint16_t loads_and_set = ram.palette_request_word;
		palette_job->sets.loads = loads_and_set >> 8;
		palette_job->sets.set = loads_and_set;
	}
	return palette_job;
}

/* Starts in a palette job the effect that was asked for: its colours a step, its delay and its first step. */
static void start_palette_effect(struct palette_job *palette_job)
{
	ram.palette_request_saved_bank = ram.window_bank;
	palette_job->kind = 2;
	palette_job->effect.direction = 0;
	palette_job->effect.repeats = 0;
	uint16_t effect_at = palette_effects[ram.palette_request_word];
	const struct palette_effect *effect = DATA_OF(PALETTE_EFFECTS_DATA, struct palette_effect, effect_at);
	palette_job->effect.extra_colours = effect->extra_colours;
	palette_job->effect.frames_waited = effect->delay;
	palette_job->effect.delay = palette_job->effect.frames_waited;
	palette_job->effect.step = effect_at + 4;
}

/* Starts a palette effect again in the caller's job when that job runs one, else in a new job */
void request_palette_effect_in_slot(struct palette_job *palette_job, uint16_t request)
{
	uint8_t effect_low = request;

	ram.palette_request_word = request;
	uint8_t job_kind = palette_job->kind;
	if (job_kind != 2)
	{
		request_palette_effect((job_kind << 8) | effect_low);
		return;
	}
	start_palette_effect(palette_job);
}

/* Takes a free palette job for a palette effect, setting its colours a step, its delay and its first
   step. */
struct palette_job *request_palette_effect(uint16_t request)
{
	ram.palette_request_word = request;
	struct palette_job *palette_job = find_free_palette_job();
	if (ram.palette_jobs_left != 0)
		start_palette_effect(palette_job);
	return palette_job;
}

/* Takes a free palette job to set the background colour */
struct palette_job *request_background_colour(uint16_t request)
{
	ram.palette_request_word = request;
	struct palette_job *palette_job = find_free_palette_job();
	if (ram.palette_jobs_left != 0)
	{
		palette_job->kind = 3;
		palette_job->background.colour = ram.palette_request_word;
	}
	return palette_job;
}

/* Takes a free palette job to darken or brighten the palette ranges that the request's bits name. */
struct palette_job *request_palette_fade(uint16_t request)
{
	ram.palette_request_word = request;
	struct palette_job *palette_job = find_free_palette_job();
	if (ram.palette_jobs_left == 0)
		return palette_job;
	palette_job->fade.frames_left = ram.palette_request_argument;
	palette_job->kind = ram.palette_request_kind;
	ram.palette_fade_ranges = 0;
	if (ram.palette_request_bits & 0x10)
		ram.palette_fade_ranges_high = 0x40;
	if (ram.palette_request_bits & 8)
	{
		ram.palette_fade_ranges_high |= 0x3F;
		ram.palette_fade_ranges_low = 0xC0;
	}
	if (ram.palette_request_bits & 4)
		ram.palette_fade_ranges_low |= 0x30;
	if (ram.palette_request_bits & 2)
		ram.palette_fade_ranges_low |= 0xC;
	if (ram.palette_request_bits & 1)
		ram.palette_fade_ranges_low |= 3;
	palette_job->fade.ranges = ram.palette_fade_ranges;
	palette_job->fade.ranges_left = palette_job->fade.ranges;
	return palette_job;
}

/* Takes a free palette job for a white flash: a palette bank turned white and the choice of palettes
   that shows it on the layers the request's bits name */
struct palette_job *request_white_flash(uint16_t request)
{
	ram.palette_request_word = request;
	struct palette_job *palette_job = find_free_palette_job();
	if (ram.palette_jobs_left == 0)
		return palette_job;
	fill_palette(PALETTE_AT(96), 0xFFFF, 256);
	ram.white_flash_priorities = 0;
	ram.white_flash_priorities_high = 0x10;
	uint8_t layer_bits = ram.palette_request_bits;
	if (layer_bits & 1)
		ram.white_flash_priorities_high = 0x30;
	uint8_t priority = 0;
	if (layer_bits & 8)
		priority = 0xC;
	ram.white_flash_priorities_high |= priority;
	ram.white_flash_priorities_low = 0x28;
	if (layer_bits & 4)
		ram.white_flash_priorities_low = 0x30;
	priority = 4;
	if (layer_bits & 2)
		priority = 6;
	ram.white_flash_priorities_low |= priority;
	palette_job->kind = 6;
	uint16_t flash_request = ram.palette_request_word;
	palette_job->flash.flash_layers = flash_request >> 8;
	palette_job->flash.frames_left = flash_request;
	uint16_t flash_priorities = ram.white_flash_priorities;
	palette_job->flash.background_sprites_text = flash_priorities >> 8;
	palette_job->flash.layers_a_b = flash_priorities;
	return palette_job;
}

/* Takes a free palette job to clear the palette ranges the request's bits name */
struct palette_job *request_palette_clear(uint8_t request)
{
	ram.palette_request_bits = request;
	struct palette_job *palette_job = find_free_palette_job();
	if (ram.palette_jobs_left != 0)
	{
		palette_job->clearing.ranges = ram.palette_request_bits;
		palette_job->kind = 7;
	}
	return palette_job;
}

/* Runs each of the 64 palette jobs that is in use, by its kind */
void run_palette_jobs(void)
{
	struct palette_job *palette_job = PALETTE_JOB_NUMBER(0);

	for (ram.palette_jobs_left = 64; ram.palette_jobs_left != 0; ram.palette_jobs_left--)
	{
		uint8_t slot_kind = palette_job->kind;

		if (slot_kind != PALETTE_JOB_NONE)
		{
			switch (slot_kind & 0x7F)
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
	ram.window_bank = PALETTES_DATA;
	palette_job->kind = PALETTE_JOB_NONE;
	ram.palette_loads_wanted = palette_job->sets.loads;
	const struct palette_load **set_table = palette_sets;
	uint8_t set_number = palette_job->sets.set;
	if (set_number & 0x80)
	{
		set_table = palette_sets_high;
		set_number &= 0x7F;
	}
	const struct palette_load *palette_load = set_table[set_number];
	for (ram.palette_loads_left = 4; ram.palette_loads_left != 0; ram.palette_loads_left--)
	{
		if (ram.palette_loads_wanted & 1)
		{
			uint8_t palettes = palette_load->palettes;

			load_palettes(palette_load->destination, LIST_OF(PALETTES_DATA, uint16_t, palette_load->source), palettes);
		}
		palette_load++;
		ram.palette_loads_wanted >>= 1;
	}
}

/* Runs a step of a palette effect, forward or backward. */
static void palette_effect_step(struct palette_job *palette_job, uint16_t step)
{
	switch (palette_job->effect.direction & 0x7F)
	{
	case PALETTE_EFFECT_FORWARD:
		palette_effect_forward(step, palette_job);
		break;
	case PALETTE_EFFECT_BACKWARD:
		palette_effect_backward(step, palette_job);
		break;
	}
}

/* Palette job 2: after the effect's delay runs its next step, forward or backward, or the command the
   step holds */
void palette_job_effect(struct palette_job *palette_job)
{
	ram.window_bank = PALETTE_EFFECTS_DATA;
	if (palette_job->effect.frames_waited != palette_job->effect.delay)
	{
		palette_job->effect.frames_waited++;
		return;
	}
	palette_job->effect.frames_waited = 0;
	uint16_t step = palette_job->effect.step;
	int8_t step_mark = DATA_OF(PALETTE_EFFECTS_DATA, struct palette_effect_step, palette_job->effect.step)->address >> 8;
	if (step_mark >= 0)
		palette_effect_step(palette_job, step);
	else if (!palette_effect_command(palette_job, step_mark, step))
		palette_effect_step(palette_job, palette_job->effect.step);
}

/* Sets the colours of the effect's step and moves to the next step */
void palette_effect_forward(uint16_t step, struct palette_job *palette_job)
{
	ram.palette_effect_colours_left = palette_job->effect.extra_colours;
	palette_job->effect.step = step;
	for (;;)
	{
		uint16_t colour_place = DATA_OF(PALETTE_EFFECTS_DATA, struct palette_effect_step, palette_job->effect.step)->address;
		uint16_t colour = DATA_OF(PALETTE_EFFECTS_DATA, struct palette_effect_step, palette_job->effect.step)->colour;

		palette_job->effect.step += 4;
		set_palette_colour(colour_place, colour);
		if (ram.palette_effect_colours_left == 0)
			break;
		ram.palette_effect_colours_left--;
	}
}

/* Sets the colours of the effect's step and moves to the one before; at its first step the effect runs
   forward again */
void palette_effect_backward(uint16_t step, struct palette_job *palette_job)
{
	ram.palette_effect_colours_left = palette_job->effect.extra_colours;
	palette_job->effect.step = step;
	for (;;)
	{
		uint16_t colour_place = DATA_OF(PALETTE_EFFECTS_DATA, struct palette_effect_step, palette_job->effect.step)->address;
		uint16_t colour = DATA_OF(PALETTE_EFFECTS_DATA, struct palette_effect_step, palette_job->effect.step)->colour;

		palette_job->effect.step += 4;
		set_palette_colour(colour_place, colour);
		if (ram.palette_effect_colours_left == 0)
			break;
		palette_job->effect.step -= 8;
		ram.palette_effect_colours_left--;
	}
	palette_job->effect.step -= 8;
	if ((int16_t)DATA_OF(PALETTE_EFFECTS_DATA, struct palette_effect_step, palette_job->effect.step)->address < 0)
	{
		palette_job->effect.direction = PALETTE_EFFECT_FORWARD;
		palette_job->effect.step += 4;
	}
}

/* Runs the command of an effect's step: stop, reverse or repeat */
bool palette_effect_command(struct palette_job *palette_job, uint8_t step_mark, uint16_t step)
{
	bool effect_ended = false;

	switch (step_mark & 0x7F)
	{
	case PALETTE_EFFECT_STOP:
		effect_ended = palette_effect_stop(palette_job);
		break;
	case PALETTE_EFFECT_REVERSE:
		palette_effect_reverse(palette_job, step);
		effect_ended = false;
		break;
	case PALETTE_EFFECT_REPEAT:
		palette_effect_repeat(palette_job, step);
		effect_ended = false;
		break;
	}
	return effect_ended;
}

/* An effect's command 80: the effect ends and its job is freed */
bool palette_effect_stop(struct palette_job *palette_job)
{
	palette_job->kind = PALETTE_JOB_NONE;
	return true;
}

/* An effect's command 81: the effect runs backward from its last step */
void palette_effect_reverse(struct palette_job *palette_job, uint16_t step)
{
	palette_job->effect.direction = PALETTE_EFFECT_BACKWARD;
	palette_job->effect.step = step - 4;
}

/* An effect's command 82: goes back to the step it names, the number of times it says (FF for ever),
   then on */
void palette_effect_repeat(struct palette_job *palette_job, uint16_t step)
{
	const struct palette_effect_repeat_step *repeat_step = DATA_OF(PALETTE_EFFECTS_DATA, struct palette_effect_repeat_step, step);
	uint8_t repeat_count = repeat_step->repeats;

	if (repeat_count == 0xFF)
		palette_job->effect.step = repeat_step->target + 4;
	else if (repeat_count == palette_job->effect.repeats)
	{
		palette_job->effect.repeats = 0;
		palette_job->effect.step = step + 4;
	}
	else
	{
		palette_job->effect.repeats++;
		palette_job->effect.step = repeat_step->target + 4;
	}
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
	if (palette_job->fade.frames_left == 0)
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
	palette_job->fade.frames_left--;
	if (palette_job->fade.range == 0x10)
	{
		palette_job->fade.ranges_left = palette_job->fade.ranges;
		palette_job->fade.range = 0;
	}
	if (palette_job->fade.ranges_left & 1)
	{
		const struct fade_range *range_record = &fade_ranges[palette_job->fade.range];

		ram.palette_fade_colours_left = range_record->colours;
		uint16_t colour_place = range_record->address;
		do
		{
			switch (ram.palette_fade_brightens & 0x7F)
			{
			case DARKEN_COLOUR:
				darken_colour(colour_place);
				break;
			case BRIGHTEN_COLOUR:
				brighten_colour(colour_place);
				break;
			}
			colour_place += 2;
		} while (--ram.palette_fade_colours_left != 0);
	}
	palette_job->fade.ranges_left >>= 1;
	palette_job->fade.range++;
}

/* Palette job 6: the white flash every other frame for its frames, then the white palette bank cleared
   and the job freed */
void palette_job_white_flash(struct palette_job *palette_job)
{
	if (--palette_job->flash.frames_left != 0)
	{
		if (!(ram.frame_count & 1))
			set_screen_colours(palette_job->flash.background_sprites_text, palette_job->flash.layers_a_b);
		else
			show_screen();
		return;
	}
	fill_palette(PALETTE_AT(96), 0, 256);
	palette_job->kind = PALETTE_JOB_NONE;
	show_screen();
}

/* Palette job 7: clears the palette ranges whose bits the job holds, and frees the job */
void palette_job_clear(struct palette_job *palette_job)
{
	palette_job->kind = PALETTE_JOB_NONE;
	ram.palette_clear_range = 0;
	ram.palette_clear_bits = palette_job->clearing.ranges;
	do
	{
		if (ram.palette_clear_bits & 1)
		{
			const struct palette_clear *clear_record = &palette_clears[ram.palette_clear_range];

			clear_palette(clear_record->address, clear_record->extra_bytes + 1);
		}
		ram.palette_clear_bits >>= 1;
	} while (++ram.palette_clear_range != 4);
}

/* Gives the first free palette job of the 64, or what is after the last when there is none. */
struct palette_job *find_free_palette_job(void)
{
	struct palette_job *palette_job = PALETTE_JOB_NUMBER(0);

	ram.palette_jobs_left = 64;
	for (;;)
	{
		if (palette_job->kind == 0)
			break;
		palette_job = AFTER(palette_job, 1);
		if (--ram.palette_jobs_left == 0)
			break;
	}
	return palette_job;
}

/* Copies palette_count palettes of 16 colours from the palette data into the screen's palettes. */
void load_palettes(uint16_t destination, const uint16_t *source, uint8_t palette_count)
{
	ram.palettes_to_load = palette_count;
	do
	{
		for (ram.palette_colours_left = 16; ram.palette_colours_left != 0; ram.palette_colours_left--)
		{
			uint16_t colour = *source;

			source++;
			set_palette_colour(destination, colour);
			destination += 2;
		}
	} while (--ram.palettes_to_load != 0);
}

/* Takes one step off each component of a colour that is not at 0 */
void darken_colour(uint16_t colour_place)
{
	ram.fade_steps = 0;
	ram.fade_colour = palette_colour_at(colour_place);
	if ((ram.fade_colour >> 8) & ~7)
		ram.fade_steps_high = 8;
	if ((ram.fade_colour_high & 3) || (ram.fade_colour_low & 0xC0))
		ram.fade_steps_low = 0x40;
	if (ram.fade_colour_low & 0x1E)
		ram.fade_steps_low |= 2;
	uint16_t darker_colour = ram.fade_colour - ram.fade_steps;
	set_palette_colour(colour_place, darker_colour);
}

/* Adds one step to each component of a colour that is not at its top */
void brighten_colour(uint16_t colour_place)
{
	ram.fade_steps = 0;
	ram.fade_colour = palette_colour_at(colour_place);
	if (((ram.fade_colour >> 8) & 0x78) != 0x78)
		ram.fade_steps_high = 4;
	if ((ram.fade_colour_high & 3) != 3 || (ram.fade_colour_low & 0xC0) != 0xC0)
		ram.fade_steps_low = 0x20;
	if ((ram.fade_colour_low & 0x1E) != 0x1E)
		ram.fade_steps_low |= 1;
	uint16_t brighter_colour = ram.fade_colour + ram.fade_steps;
	set_palette_colour(colour_place, brighter_colour);
}
