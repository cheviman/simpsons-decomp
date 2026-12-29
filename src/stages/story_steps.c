/**
 *    Name:        stages/story_steps.c
 *    Description: the story steps
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Step 1, the first story (Smithers takes the diamond and Maggie), by step_phase, the gauges hidden */
void step_story_1(uint16_t controls_port)
{
	ram.gauges_shown = 0u;
	switch ((int8_t)(uint8_t)((uint32_t)ram.step_phase << 1))
	{
	case 0:
		story_1_start();
		return;
	case 2:
		story_1_wait_layers();
		return;
	case 4:
		story_1_run(controls_port);
		return;
	}
}

/* Clears the sprites and the scene's variables and queues the tile layers' clear for the first story */
void story_1_start(void)
{
	uint16_t job = 0;

	clear_sprites();
	reset_for_stage();
	job = 0u;
	queue_job(job);
	ram.step_phase++;
}

/* Waits for the tile layers' clear */
void story_1_wait_layers(void)
{
	if (ram.layer_clear_pending == 0u)
		ram.step_phase++;
}

/* A frame of the first story, run by bank 13 until it clears scene_running; then the game's next step
   (stage 1) */
void story_1_run(uint16_t controls_port)
{
	ram.scene_running = 1u;
	ram.window_bank = 0x13u;
	set_lines(ram.window_bank);
	controls_port = stage_scroll(controls_port);
	ram.window_bank = 0x13u;
	set_lines(ram.window_bank);
	story_1(controls_port);
	if (ram.scene_running == 0u)
	{
		ram.game_step++;
		ram.step_phase = 0u;
		ram.step_subphase = 0u;
		ram.step_countdown = 0u;
	}
	update_players();
}

/* Step 5, the second story: only sets the step's scene and moves on; the story plays in the next stage's
   opening */
void step_story_2(void)
{
	ram.gauges_shown = 0u;
	set_step_scene();
	ram.game_step++;
}

/* Step 10, the third story: only sets the step's scene and moves on */
void step_story_3(void)
{
	uint8_t discarded_read = 0;

	discarded_read = io_read8(tile_chip_scroll_control);
	io_write8(tile_chip_scroll_control, 0u);
	ram.gauges_shown = 0u;
	set_step_scene();
	ram.game_step++;
}

/* Step 14, the fourth story: only sets the step's scene and moves on */
void step_story_4(void)
{
	ram.gauges_shown = 0u;
	set_step_scene();
	ram.game_step++;
}
