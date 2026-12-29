/**
 *    Name:        stages/bonus_1.c
 *    Description: bonus stage 1
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Step 3, bonus stage 1, by step_phase, the gauges hidden */
void step_bonus_1(void)
{
	ram.gauges_shown = 0u;
	switch ((int8_t)(uint8_t)((uint32_t)ram.step_phase << 1))
	{
	case 0:
		bonus_1_setup();
		return;
	case 2:
		bonus_1_draw();
		return;
	case 4:
		bonus_1_intro_phase();
		return;
	case 6:
		bonus_1_run();
		return;
	case 8:
		bonus_1_end_phase();
		return;
	}
}

/* Bonus stage 1's setup: the sprites, the scene's variables, the palettes and the scroll, the tile
   layers' clear queued */
void bonus_1_setup(void)
{
	uint16_t job = 0, request = 0, scroll_x = 0, scroll_y = 0, u = 0;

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
	ram.step_phase++;
}

/* Once the layers are clear: the bonus start's music, map scene 83 on both layers and scene_timer set to
   384 frames */
void bonus_1_draw(void)
{
	uint16_t command = 0, ignored16 = 0, ignored16_2 = 0, layer_and_columns = 0;

	if (ram.layer_clear_pending != 0u)
		return;
	command = 0x8700u;
	queue_sound_unless_attract(command);
	ram.map_scene = 0x83u;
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

/* A frame of bonus stage 1's instructions (bank 10); when scene_timer runs out or a button skips them,
   the objects are cleared and the bonus stage's area 1 is drawn */
void bonus_1_intro_phase(void)
{
	uint32_t skipped = 0;
	uint8_t b = 0;
	uint16_t command = 0, ignored16 = 0, ignored16_2 = 0, layer_and_columns = 0, scroll_x = 0, scroll_y = 0, wait = 0;
	uint8_t discarded_read = 0;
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
			bonus_1_intro();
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
	discarded_read = io_read8(scene_state);
	io_write8(scene_state, 0u);
	command = 0u;
	queue_sound_always(command);
	ram.step_phase++;
}

/* A frame of bonus stage 1's game, run by bank 10 */
void bonus_1_run(void)
{
	ram.window_bank = 0x10u;
	set_lines(ram.window_bank);
	bonus_1_contest();
	update_players();
}

/* Ends bonus stage 1: the sprites cleared and the next step */
void bonus_1_end_phase(void)
{
	clear_sprites();
	ram.game_step++;
	ram.step_phase = 0u;
	ram.step_subphase = 0u;
	ram.step_countdown = 0u;
}
