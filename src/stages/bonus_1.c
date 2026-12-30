/**
 *    Name:        stages/bonus_1.c
 *    Description: bonus stage 1
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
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
	switch (ram.step_phase & 0x7Fu)
	{
	case BONUS_1_SETUP:
		bonus_1_setup();
		return;
	case BONUS_1_DRAW:
		bonus_1_draw();
		return;
	case BONUS_1_INTRO_PHASE:
		bonus_1_intro_phase();
		return;
	case BONUS_1_RUN:
		bonus_1_run();
		return;
	case BONUS_1_END_PHASE:
		bonus_1_end_phase();
		return;
	}
}

/* Bonus stage 1's setup: the sprites, the scene's variables, the palettes and the scroll, the tile
   layers' clear queued */
void bonus_1_setup(void)
{
	clear_sprites();
	queue_job(0u, 0u);
	reset_for_stage();
	ram.palette_request_kind = PALETTE_REQUEST_SETS;
	palette_request(0xF82u);
	set_scroll_x(0xFFF0u);
	set_scroll_y(0u);
	ram.step_phase++;
}

/* Once the layers are clear: the bonus start's music, map scene 83 on both layers and scene_timer set to
   384 frames */
void bonus_1_draw(void)
{
	if (ram.layer_clear_pending != 0u)
		return;
	queue_sound_unless_attract(SONG_BONUS_START);
	ram.map_scene = MAP_BONUS_1;
	ram.map_area = 0u;
	set_area_tile_banks();
	blank_screen();
	draw_layer_columns(0u, 0x26u);
	draw_layer_columns(1u, 0x26u);
	ram.layer_a_scroll_y = 0xFF30u;
	ram.scene_timer = 0x180u;
	ram.step_phase++;
}

/* A frame of bonus stage 1's instructions; when scene_timer runs out or a button skips them, the objects
   are cleared and the bonus stage's playing area is drawn. */
void bonus_1_intro_phase(void)
{
	if (check_skip(0xD0u) == 0u)
	{
		show_screen();
		if (--ram.scene_timer != 0u)
		{
			ram.window_bank = BONUS_DATA;
			bonus_1_intro();
			update_players();
			return;
		}
	}
	clear_objects();
	blank_screen();
	clear_layer_b();
	set_scroll_x(0xFFF0u);
	set_scroll_y(0u);
	ram.map_area = 1u;
	set_area_tile_banks();
	draw_layer_columns(0u, 0x26u);
	show_screen();
	ram.scene_state = BONUS_1_CONTEST_START;
	queue_sound_always(SOUND_STOP);
	ram.step_phase++;
}

/* A frame of bonus stage 1's game. */
void bonus_1_run(void)
{
	ram.window_bank = BONUS_DATA;
	bonus_1_contest();
	update_players();
}

/* Ends bonus stage 1: the sprites cleared and the next step */
void bonus_1_end_phase(void)
{
	clear_sprites();
	ram.game_step++;
	ram.step_phase = STAGE_2_SETUP;
	ram.step_subphase = 0u;
	ram.step_countdown = 0u;
}
