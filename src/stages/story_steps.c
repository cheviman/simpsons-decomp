/**
 *    Name:        stages/story_steps.c
 *    Description: the story steps
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Step 1, the first story (Smithers takes the diamond and Maggie), by step_phase, the gauges hidden */
void step_story_1(void)
{
	ram.gauges_shown = 0u;
	switch (ram.step_phase & 0x7Fu)
	{
	case STORY_1_START:
		story_1_start();
		return;
	case STORY_1_WAIT_LAYERS:
		story_1_wait_layers();
		return;
	case STORY_1_RUN:
		story_1_run();
		return;
	}
}

/* Clears the sprites and the scene's variables and queues the tile layers' clear for the first story */
void story_1_start(void)
{
	clear_sprites();
	reset_for_stage();
	queue_job(0u, 0u);
	ram.step_phase++;
}

/* Waits for the tile layers' clear */
void story_1_wait_layers(void)
{
	if (ram.layer_clear_pending == 0u)
		ram.step_phase++;
}

/* Runs a frame of the first story until it clears scene_running, then moves to the game's next step,
   stage 1. */
void story_1_run(void)
{
	ram.scene_running = 1u;
	ram.window_bank = STAGES_DATA;
	stage_scroll();
	ram.window_bank = STAGES_DATA;
	story_1();
	if (ram.scene_running == 0u)
	{
		ram.game_step++;
		ram.step_phase = STAGE_1_SETUP;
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
	scroll_layer_a_by_lines(0u);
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
