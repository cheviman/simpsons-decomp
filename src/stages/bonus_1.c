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
	ram.gauges_shown = false;
	switch (ram.step_phase & 0x7F)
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

/* What a bonus stage's setup begins with: the sprites, the tile layers and the scene's variables cleared,
   its palettes and its scroll. */
void bonus_clear_for_setup(void)
{
	clear_sprites();
	queue_job(0, 0);
	reset_for_stage();
	ram.palette_request_kind = PALETTE_REQUEST_SETS;
	palette_request((0xF << 8) | 130);
	set_scroll_x(-16);
	set_scroll_y(0);
}

/* Bonus stage 1's setup: the sprites, the scene's variables, the palettes and the scroll, the tile
   layers' clear queued */
void bonus_1_setup(void)
{
	bonus_clear_for_setup();
	ram.step_phase++;
}

/* Once the layers are clear: the bonus start's music, map scene 83 on both layers and scene_timer set to
   384 frames */
void bonus_1_draw(void)
{
	if (ram.layer_clear_pending)
		return;
	queue_sound_unless_attract(SONG_BONUS_START);
	ram.map_scene = MAP_BONUS_1;
	draw_map_screen();
	ram.layer_a_scroll_y = -208;
	ram.scene_timer = 384;
	ram.step_phase++;
}

/* Clears the instructions and draws the area where the bonus stage is played. */
void bonus_draw_playing_area(void)
{
	clear_objects();
	blank_screen();
	clear_layer_b();
	set_scroll_x(-16);
	set_scroll_y(0);
	ram.map_area = 1;
	set_area_tile_banks();
	draw_layer_columns(0, 38);
	show_screen();
}

/* A frame of bonus stage 1's instructions; when scene_timer runs out or a button skips them, the objects
   are cleared and the bonus stage's playing area is drawn. */
void bonus_1_intro_phase(void)
{
	if (!check_skip(208))
	{
		show_screen();
		if (--ram.scene_timer != 0)
		{
			bonus_1_intro();
			update_players();
			return;
		}
	}
	bonus_draw_playing_area();
	ram.scene_state = BONUS_1_CONTEST_START;
	queue_sound_always(SOUND_STOP);
	ram.step_phase++;
}

/* A frame of bonus stage 1's game. */
void bonus_1_run(void)
{
	bonus_1_contest();
	update_players();
}

/* Ends bonus stage 1: the sprites cleared and the next step */
void bonus_1_end_phase(void)
{
	clear_sprites();
	ram.game_step++;
	ram.step_phase = STAGE_2_SETUP;
	ram.step_subphase = 0;
	ram.step_countdown = 0;
}
