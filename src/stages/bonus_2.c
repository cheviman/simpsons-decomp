/**
 *    Name:        stages/bonus_2.c
 *    Description: bonus stage 2
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Step 12, bonus stage 2, by step_phase, the gauges hidden */
void step_bonus_2(uint16_t controls_port)
{
	ram.gauges_shown = 0u;
	switch ((int8_t)(uint8_t)((uint32_t)ram.step_phase << 1))
	{
	case 0:
		bonus_2_setup();
		return;
	case 2:
		bonus_2_draw();
		return;
	case 4:
		bonus_2_intro_phase();
		return;
	case 6:
		bonus_2_run();
		return;
	case 8:
		bonus_2_wait();
		return;
	case 10:
		bonus_2_end_phase(controls_port);
		return;
	}
}

/* Bonus stage 2's setup: the sprites, the scene's variables, the palettes, the scroll and the step's
   scene, the tile layers' clear queued */
void bonus_2_setup(void)
{
	uint16_t job = 0, request = 0, scroll_x = 0, scroll_y = 0, u = 0;
	uint8_t discarded_read = 0;

	discarded_read = io_read8(tile_chip_scroll_control);
	io_write8(tile_chip_scroll_control, 0u);
	clear_sprites();
	job = 0u;
	queue_job(job);
	u = reset_for_stage();
	ram.palette_request_kind = 1u;
	request = 0xF82u;
	palette_request(u, request);
	scroll_x = 0xFFF0u;
	set_scroll_x(scroll_x);
	scroll_y = 0u;
	set_scroll_y(scroll_y);
	set_step_scene();
	ram.step_phase++;
}

/* Once the layers are clear: map scene 8B on both layers and scene_timer set to 384 frames */
void bonus_2_draw(void)
{
	uint16_t ignored16 = 0, ignored16_2 = 0, layer_and_columns = 0;

	if (ram.layer_clear_pending != 0u)
		return;
	ram.map_scene = 0x8Bu;
	ram.map_area = 0u;
	set_area_tile_banks();
	io_write8(colour_bases_back_sprites_fixed, 0x3Fu);
	io_write8(colour_bases_layers_a_b, 0x36u);
	layer_and_columns = 0x26u;
	draw_layer_columns(layer_and_columns, &ignored16, &ignored16_2);
	layer_and_columns = 0x126u;
	draw_layer_columns(layer_and_columns, &ignored16, &ignored16_2);
	ram.layer_a_scroll_y = 0xFF30u;
	ram.scene_timer = 0x180u;
	ram.step_phase++;
}

/* A frame of bonus stage 2's instructions (bank 10); when scene_timer runs out or a button skips them,
   the objects are cleared and the bonus stage's area 1 is drawn */
void bonus_2_intro_phase(void)
{
	uint32_t skipped = 0;
	uint8_t b = 0;
	uint16_t command = 0, ignored16 = 0, ignored16_2 = 0, layer_and_columns = 0, scroll_x = 0, scroll_y = 0, wait = 0;
	uint16_t intro_wait = 0;

	wait = 0xD000u | b;
	skipped = check_skip(wait);
	if (skipped == 0u)
	{
		io_write8(colour_bases_back_sprites_fixed, 0x13u);
		io_write8(colour_bases_layers_a_b, 0x2Cu);
		intro_wait = ram.scene_timer;
		ram.scene_timer = intro_wait - 1u;
		if (intro_wait != 1u)
		{
			ram.window_bank = 0x10u;
			set_lines(ram.window_bank);
			bonus_2_intro();
			update_players();
			return;
		}
	}
	clear_objects(&ignored16, &ignored16_2);
	io_write8(colour_bases_back_sprites_fixed, 0x3Fu);
	io_write8(colour_bases_layers_a_b, 0x36u);
	clear_layer_b();
	scroll_x = 0xFFF0u;
	set_scroll_x(scroll_x);
	scroll_y = 0u;
	set_scroll_y(scroll_y);
	ram.map_area = 1u;
	set_area_tile_banks();
	layer_and_columns = 0x26u;
	draw_layer_columns(layer_and_columns, &ignored16, &ignored16_2);
	io_write8(colour_bases_back_sprites_fixed, 0x13u);
	io_write8(colour_bases_layers_a_b, 0x2Cu);
	command = 0u;
	queue_sound_always(command);
	ram.step_phase++;
}

/* A frame of bonus stage 2's game, run by bank 10 */
void bonus_2_run(void)
{
	ram.window_bank = 0x10u;
	set_lines(ram.window_bank);
	bonus_2_contest();
	update_players();
}

/* Waits 64 frames after bonus stage 2's game, then notes stage_players */
void bonus_2_wait(void)
{
	ram.step_timer = (ram.step_timer & 0xFFu) | (((uint8_t)(ram.step_timer >> 8u) + 1u & 0xFFu) << 8u);
	if ((uint8_t)(ram.step_timer >> 8u) == 0x40u)
	{
		ram.players_present = ram.players_playing;
		ram.step_timer &= 0xFFu;
		ram.step_phase++;
	}
}

/* Bonus stage 2's end (bank 12), which a button skips after C0 frames; then the next step */
void bonus_2_end_phase(uint16_t controls_port)
{
	uint32_t skipped = 0;
	uint8_t b = 0;
	uint16_t wait = 0;

	wait = 0xC000u | b;
	skipped = check_skip(wait);
	if (skipped)
	{
		ram.game_step++;
		ram.step_phase = 0u;
		ram.step_subphase = 0u;
		ram.step_countdown = 0u;
	}
	else
	{
		ram.scene_running = 1u;
		ram.window_bank = 0x12u;
		set_lines(ram.window_bank);
		post_bonus_2_scene(controls_port);
		if (ram.scene_running == 0u)
		{
			ram.game_step++;
			ram.step_phase = 0u;
			ram.step_subphase = 0u;
			ram.step_countdown = 0u;
			return;
		}
	}
}
