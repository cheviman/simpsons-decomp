/**
 *    Name:        scenes/stage_ends.c
 *    Description: the bank's jump table, then the scripted scenes at the ends of stages 1, 2, 5 and 6 and after bonus 2
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Runs stage 1's closing scene by its state: the police car comes in (Downtown). */
void stage_1_end(void)
{
	switch (ram.scene_state & 0x7Fu)
	{
	case STAGE_1_END_START:
		stage_1_end_start();
		return;
	case STAGE_1_END_PUT_POLICE_CAR:
		stage_1_end_put_police_car();
		return;
	case STAGE_1_END_MOVE_POLICE_CAR:
		stage_1_end_move_police_car();
		return;
	case STAGE_1_END_WAIT:
		stage_1_end_wait();
		return;
	case STAGE_1_END_CAR_SOUND:
		stage_1_end_car_sound();
		return;
	}
}

/* Runs stage 2's closing scene by its state: the players jump off after Smithers (who runs off at the
   stages' ends and is stage 8's first boss), then Krustyland's fourth area. */
void stage_2_end(void)
{
	ram.gauges_shown = 0u;
	switch (ram.scene_state & 0x7Fu)
	{
	case SCENE_CLEAR:
		scene_clear();
		return;
	case STAGE_2_END_SET_UP:
		stage_2_end_set_up();
		return;
	case STAGE_END_JUMP_AWAY:
		stage_end_jump_away();
		return;
	case STAGE_2_END_SHOW_AREA_3:
		stage_2_end_show_area_3();
		return;
	case STAGE_2_END_PUT_PLAYERS:
		stage_2_end_put_players();
		return;
	case STAGE_2_END_PLAYERS_LOOK_AROUND:
	case STAGE_2_END_PLAYERS_LOOK_AROUND_2:
		stage_2_end_players_look_around();
		return;
	case SCENE_END:
		scene_end();
		return;
	}
}

/* Runs stage 5's closing scene by its state, in the gorge. */
void stage_5_end(void)
{
	ram.gauges_shown = 0u;
	switch (ram.scene_state & 0x7Fu)
	{
	case SCENE_CLEAR:
		scene_clear();
		return;
	case STAGE_5_END_SET_UP:
		stage_5_end_set_up();
		return;
	case STAGE_END_JUMP_AWAY:
		stage_end_jump_away();
		return;
	case STAGE_5_END_SHOW_PLAYERS:
		stage_5_end_show_players();
		return;
	case STAGE_5_END_FADE:
		stage_5_end_fade();
		return;
	case STAGE_5_END_FINISH:
		stage_5_end_finish();
		return;
	}
}

/* Runs the scene after bonus 2 by its state: the view pans up and the step goes on. */
void post_bonus_2_scene(void)
{
	ram.gauges_shown = 0u;
	switch (ram.scene_state & 0x7Fu)
	{
	case POST_BONUS_2_SCENE_SET_UP:
		post_bonus_2_scene_set_up();
		return;
	case POST_BONUS_2_SCENE_SHOW:
		post_bonus_2_scene_show();
		return;
	case POST_BONUS_2_SCENE_WAIT:
		post_bonus_2_scene_wait();
		return;
	case POST_BONUS_2_SCENE_PAN:
		post_bonus_2_scene_pan();
		return;
	case POST_BONUS_2_SCENE_FINISH:
		post_bonus_2_scene_finish();
		return;
	}
}

/* Runs stage 7's scripted scene: two tracks at once, by the scene's state and sub-state. */
void stage_7_scene(void)
{
	switch (ram.scene_state & 0x7Fu)
	{
	case STAGE_7_SCENE_SET_UP:
		stage_7_scene_set_up();
		break;
	case STAGE_7_SCENE_WAIT_SCROLL:
		stage_7_scene_wait_scroll();
		break;
	case STAGE_7_SCENE_WAIT_SIGNAL:
		stage_7_scene_wait_signal();
		break;
	case STAGE_7_SCENE_LIFT:
		stage_7_scene_lift();
		break;
	}
	switch (ram.scene_substate & 0x7Fu)
	{
	case STAGE_7_SCENE_WAIT_TRAIN:
		stage_7_scene_wait_train();
		return;
	case STAGE_7_SCENE_PUT_CHAIN:
		stage_7_scene_put_chain();
		return;
	case STAGE_7_SCENE_MOVE_CHAIN:
		stage_7_scene_move_chain();
		return;
	case STAGE_7_SCENE_CHAIN_DONE:
		stage_7_scene_chain_done();
		return;
	}
}

/* Runs stage 7's closing scene by its state: the family leaves Channel 6 aboard the Krusty Toys
   helicopter; after 128 frames a player's button skips it. */
void stage_7_end(void)
{
	if (vector_check_skip(0x80u))
	{
		vector_clear_objects();
		ram.scene_running = 0u;
		return;
	}
	ram.gauges_shown = 0u;
	switch (ram.scene_state & 0x7Fu)
	{
	case STAGE_7_END_SET_UP:
		stage_7_end_set_up();
		return;
	case STAGE_7_END_SHOW:
		stage_7_end_show();
		return;
	case STAGE_7_END_BOARD:
		stage_7_end_board();
		return;
	case STAGE_7_END_TAKE_OFF:
		stage_7_end_take_off();
		return;
	case STAGE_7_END_SLOW_DOWN:
		stage_7_end_slow_down();
		return;
	case STAGE_7_END_FINISH:
		stage_7_end_finish();
		return;
	}
	unreachable();
}

/* Runs the scene after stage 8's last boss by its state: the family gets Maggie back. */
void stage_8_end(void)
{
	ram.gauges_shown = 0u;
	switch (ram.scene_state & 0x7Fu)
	{
	case STAGE_8_END_SET_UP:
		stage_8_end_set_up();
		return;
	case STAGE_8_END_SHOW:
		stage_8_end_show();
		return;
	case STAGE_8_END_HOLD:
		stage_8_end_hold();
		return;
	case STAGE_8_END_SWITCH_VIEW:
		stage_8_end_switch_view();
		return;
	case STAGE_8_END_SHOW_RUBBLE:
		stage_8_end_show_rubble();
		return;
	case STAGE_8_END_REUNION:
		stage_8_end_reunion();
		return;
	case STAGE_8_END_RUN_FAMILY:
		stage_8_end_run_family();
		return;
	case STAGE_8_END_FINISH:
		stage_8_end_finish();
		return;
	}
}

/* Draws the dream's wave once: each line of layer A's x scroll swung by a sine of 64. */
void dream_wave_draw(void)
{
	uint16_t line = 0, wave_value = 0;

	ram.dream_wave_line = 0u;
	line = 0u;
	do
	{
		wave_value = wave_sine((ram.dream_wave_line + ram.dream_wave_phase) << 1, 0x40u);
		set_line_scroll(line, (wave_value + 0x196u) & 0x1FFu);
		line++;
	} while (--ram.dream_wave_line != 0u);
}

/* Runs stage 8's opening scene by its state: the family comes down into the power plant; after 128
   frames a player's button skips it. */
void stage_8_start(void)
{
	if (vector_check_skip(0x80u))
	{
		stage_8_start_finish();
		return;
	}
	ram.gauges_shown = 0u;
	switch (ram.scene_state & 0x7Fu)
	{
	case STAGE_8_START_SET_UP:
		stage_8_start_set_up();
		return;
	case STAGE_8_START_SHOW:
		stage_8_start_show();
		return;
	case STAGE_8_START_DESCEND:
		stage_8_start_descend();
		return;
	case STAGE_8_START_STOP:
		stage_8_start_stop();
		return;
	case STAGE_8_START_LANDING:
		stage_8_start_landing();
		return;
	case STAGE_8_START_RUN_OFF:
		stage_8_start_run_off();
		return;
	case STAGE_8_START_WAIT_END:
		stage_8_start_wait_end();
		return;
	}
}

/* Runs the first part of stage 6's closing scene by its state: a long palette effect. */
void stage_6_end(void)
{
	switch (ram.scene_state & 0x7Fu)
	{
	case STAGE_6_END_START:
		stage_6_end_start();
		return;
	case STAGE_6_END_EFFECT:
		stage_6_end_effect();
		return;
	case STAGE_6_END_FINISH:
		stage_6_end_finish();
		return;
	}
}

/* Runs the second part of stage 6's closing scene by its state: back in the gorge, the dream's wave
   fades away; after 96 frames a player's button skips it. */
void stage_6_wake(void)
{
	if (vector_check_skip(0x60u))
	{
		ram.scene_running = 0u;
		return;
	}
	ram.gauges_shown = 0u;
	switch (ram.scene_state & 0x7Fu)
	{
	case STAGE_6_WAKE_SET_UP:
		stage_6_wake_set_up();
		return;
	case STAGE_6_WAKE_SHOW_PLAYERS:
		stage_6_wake_show_players();
		return;
	case STAGE_6_WAKE_START:
		stage_6_wake_start();
		return;
	case STAGE_6_WAKE_WAVE:
		stage_6_wake_wave();
		return;
	}
}

/* Stage 1's closing scene: sets a 128-frame wait. */
void stage_1_end_start(void)
{
	ram.scene_second_wait = 0x80u;
	ram.scene_state++;
}

/* Stage 1's closing scene: after the wait, the area clear tune and the police car with its two doors. */
void stage_1_end_put_police_car(void)
{
	uint32_t slot_found = 0;
	uint8_t list_number = 0;
	struct object *car = NULL, *car_part = NULL;

	if (--ram.scene_second_wait != 0u)
		return;
	vector_queue_sound_unless_attract(SONG_AREA_CLEAR);
	list_number = 2u;
	vector_find_free_slot(list_number, &car, &slot_found);
	ram.police_car_part_1 = ADDRESS(car);
	car->flags = OBJECT_SHOWN;
	car->type = 0;
	car->kind = KIND_POLICE_CAR_AND_DOORS;
	car->animation = ANIMATION_RESTART | 0x13u;
	car->attributes = OBJECT_PRIORITY_2;
	car->x = 0xE0u;
	car->y = 0x100;
	car->z = -0xF0;
	vector_find_free_slot(list_number, &car, &slot_found);
	ram.police_car_part_2 = ADDRESS(car);
	car->flags = OBJECT_SHOWN;
	car->type = 0;
	car->kind = KIND_POLICE_CAR_AND_DOORS;
	car->animation = ANIMATION_RESTART | 0x12u;
	car->attributes = OBJECT_PRIORITY_2;
	car->x = 0xE0u;
	car->y = 0x100;
	car->z = -0x90;
	vector_find_free_slot(list_number, &car_part, &slot_found);
	ram.police_car_part_3 = ADDRESS(car_part);
	car_part->flags = OBJECT_SHOWN;
	car_part->type = 0;
	car_part->kind = KIND_POLICE_CAR_AND_DOORS;
	car_part->animation = ANIMATION_RESTART | 0x21u;
	car_part->attributes = OBJECT_PRIORITY_2;
	car_part->x = 0xE0u;
	car_part->y = 0xFE;
	car_part->z = -0xF0;
	ram.scene_second_wait = 0xE0u;
	ram.scene_state++;
}

/* Stage 1's closing scene: after the wait, a tune, and the police car and its doors start moving up the
   screen. */
void stage_1_end_move_police_car(void)
{
	struct object *first_part = NULL, *second_part = NULL, *third_part = NULL;

	if (--ram.scene_second_wait != 0u)
		return;
	vector_queue_sound_unless_attract(SONG_AFTER_STAGES_1_AND_5);
	first_part = OBJECT(ram.police_car_part_1);
	first_part->z_speed = 0x100;
	second_part = OBJECT(ram.police_car_part_2);
	second_part->z_speed = 0x100;
	third_part = OBJECT(ram.police_car_part_3);
	third_part->z_speed = 0x100;
	ram.scene_second_wait = 0x100u;
	ram.scene_state++;
}

/* Stage 1's closing scene: waits 192 frames. */
void stage_1_end_wait(void)
{
	if (--ram.scene_second_wait == 0u)
	{
		ram.scene_second_wait = 0xC0u;
		ram.scene_state++;
	}
}

/* Stage 1's closing scene: the car's sound every 16 frames while it is low on the screen; when the time
   is up the scene is over. */
void stage_1_end_car_sound(void)
{
	struct object *first_part = NULL;

	if ((ram.frame_count & 0xFu) == 0u)
	{
		first_part = OBJECT(ram.police_car_part_1);
		if (first_part->z <= 0xB0)
			vector_queue_sound(SOUND_CAR);
	}
	if (--ram.scene_second_wait == 0u)
		ram.scene_running = 0u;
}

/* A scripted scene: loads its colours and clears the screen, the objects and the sprites. */
void scene_clear(void)
{
	ram.palette_request_kind = PALETTE_REQUEST_SETS;
	vector_palette_request(0x880u);
	ram.palette_request_kind = PALETTE_REQUEST_SETS;
	vector_palette_request(0xE89u);
	vector_queue_job(0u);
	vector_set_scroll_x(0xFFF0u);
	vector_set_scroll_y(0u);
	vector_clear_objects();
	vector_clear_sprites();
	ram.scene_state++;
}

/* Stage 2's closing scene: its music, Krustyland's third area and Smithers close up. */
void stage_2_end_set_up(void)
{
	struct object *jumper = NULL;

	if (ram.layer_clear_pending != 0u)
		return;
	vector_queue_sound_unless_attract(SONG_AFTER_STAGE_2);
	blank_screen();
	ram.map_scene = MAP_STAGE_2;
	ram.map_area = 2u;
	vector_draw_layer_strips(0u, 0x26u);
	show_screen();
	jumper = scene_put_placement(NULL, 0xDu);
	jumper->zoom_x = 0x30u;
	jumper->zoom_y = 0x30u;
	jumper->parameter = 4u;
	jumper->stage_end_jumper.jumper_player = 4u;
	jumper->stage_end_jumper.jump_wait = 1u;
	ram.scene_state++;
}

/* A stage's closing scene: the players jump off after Smithers, by the sub-state. */
void stage_end_jump_away(void)
{
	switch (ram.scene_substate & 0x7Fu)
	{
	case STAGE_END_PUT_JUMPERS:
		stage_end_put_jumpers();
		return;
	case STAGE_END_RUN_JUMPERS:
		stage_end_run_jumpers();
		return;
	}
}

/* A stage's closing scene: puts each player who played the stage close up, each with a wait by its
   order. */
void stage_end_put_jumpers(void)
{
	struct object *jumper = NULL;

	ram.scene_player_bit = 1u;
	ram.jumper_order = 0u;
	for (ram.scene_player = 0u; ram.scene_player < 4u; ram.scene_player++)
	{
		if ((ram.players_present & ram.scene_player_bit) != 0u)
		{
			jumper = scene_put_placement(NULL, ram.scene_player);
			jumper->stage_end_jumper.jumper_player = ram.scene_player;
			jumper->zoom_x = 0x30u;
			jumper->zoom_y = 0x30u;
			jumper->parameter = ram.jumper_order;
			jumper->stage_end_jumper.jump_wait = stage_end_exit_waits[jumper->parameter];
			ram.jumper_order++;
		}
		ram.scene_player_bit <<= 1;
	}
	ram.scene_wait = 0xB0u;
	if (ram.scene == SCENE_STAGE_5)
		ram.scene_wait = 0x140u;
	ram.scene_substate++;
}

/* A stage's closing scene: runs the jumping objects until the time is up, then clears them. */
void stage_end_run_jumpers(void)
{
	struct object *object = NULL;
	uint8_t jumpers_to_run = 0;

	if (--ram.scene_wait == 0u)
	{
		vector_clear_layer_b();
		vector_clear_objects();
		ram.scene_state++;
		ram.scene_substate = 0u;
		return;
	}
	object = OBJECT_NUMBER(8);
	for (jumpers_to_run = 0u; jumpers_to_run < 5u; jumpers_to_run++)
	{
		if (object->flags != OBJECT_FREE)
		{
			switch (object->type)
			{
			case STAGE_END_JUMPER_WAIT:
				stage_end_jumper_wait(object);
				break;
			case STAGE_END_JUMPER_FLY:
				stage_end_jumper_fly(object);
				break;
			case STAGE_END_JUMPER_LAST_LEG:
				stage_end_jumper_last_leg(object);
				break;
			case STAGE_END_JUMPER_VANISH:
				stage_end_jumper_vanish(object);
				break;
			}
		}
		object = AFTER(object, 1);
	}
}

/* A stage's closing scene: a jumper waits its turn, then jumps with a shout. */
void stage_end_jumper_wait(struct object *object)
{
	uint8_t player = 0, jump_wait = 0;
	uint16_t jump_shout = 0;
	const struct exit_speed *exit_speed_record = NULL;

	jump_wait = object->stage_end_jumper.jump_wait;
	if (jump_wait != 0u)
	{
		object->stage_end_jumper.jump_wait--;
		return;
	}
	player = object->stage_end_jumper.jumper_player;
	if (player != 4u)
	{
		jump_shout = ((jump_wait << 8) | player) + 0x3F28u;
		vector_queue_sound(jump_shout);
	}
	exit_speed_record = &stage_end_exit_speeds[object->parameter];
	object->x_speed = exit_speed_record->x_speed;
	object->z_speed = exit_speed_record->y_speed;
	object->type++;
}

/* A stage's closing scene (stage 5's): on its second leg, once small enough, a jumper plays a sound and
   its last animation. */
void stage_end_jumper_last_leg(struct object *object)
{
	if (object->stage_end_jumper.legs_flown == 0u || object->zoom_x < 0x80u)
	{
		stage_end_jumper_fly(object);
		return;
	}
	vector_queue_sound(SOUND_PLAYERS_LEAP_AWAY);
	object->animation = ANIMATION_RESTART | 0x1Cu;
	object->zoom_x = 0x40u;
	object->zoom_y = 0x40u;
	object->type++;
}

/* A stage's closing scene: a jumper flies off into the distance, shrinking; at the smallest it shows
   again at normal size with its next animation. */
void stage_end_jumper_fly(struct object *object)
{
	int16_t speed = 0;
	uint8_t old_zoom = 0;
	uint16_t x_speed = 0;

	old_zoom = object->zoom_x;
	object->zoom_x = old_zoom + 2u;
	object->zoom_y = object->zoom_x;
	if ((uint8_t)(old_zoom + 2u) < old_zoom)
	{
		object->animation = 0x98u + object->stage_end_jumper.jumper_player;
		if (object->stage_end_jumper.jumper_player == 4u)
			object->animation = ANIMATION_RESTART | 0xEu;
		object->zoom_x = 0x40u;
		object->zoom_y = 0x40u;
		object->stage_end_jumper.legs_flown++;
		if (ram.scene == SCENE_STAGE_5)
			object->type++;
	}
	object->flags |= OBJECT_ZOOMED;
	x_speed = object->x_speed;
	speed = x_speed - 8u;
	if (x_speed < 8u)
		speed = 0;
	object->x_speed = speed;
	speed = object->z_speed + 0x16u;
	if (speed >= -0x10)
		speed = -0x10;
	object->z_speed = speed;
}

/* A stage's closing scene: a jumper is gone when its animation ends. */
void stage_end_jumper_vanish(struct object *object)
{
	if ((object->animation_flags & ANIMATION_ENDED) != 0u)
		object->flags = OBJECT_FREE;
}

/* Stage 2's closing scene: draws Krustyland's area 3. */
void stage_2_end_show_area_3(void)
{
	ram.map_area = 3u;
	blank_screen();
	vector_draw_layer_strips(0u, 0x26u);
	show_screen();
	ram.scene_state++;
}

/* Stage 2's closing scene: puts the players, each with its voice. */
void stage_2_end_put_players(void)
{
	ram.scene_player_bit = 1u;
	for (ram.scene_player = 0u; ram.scene_player != 4u; ram.scene_player++)
	{
		if ((ram.players_present & ram.scene_player_bit) != 0u)
		{
			scene_put_placement(NULL, ram.scene_player + 4u);
			vector_queue_sound(ram.scene_player + 0x3F28u);
		}
		ram.scene_player_bit <<= 1;
	}
	ram.scene_wait = 0x80u;
	ram.scene_state++;
}

/* Stage 2's closing scene: the view rises while the players wander from side to side; then the colours
   fade (in stage 5's step the objects are cleared instead). */
void stage_2_end_players_look_around(void)
{
	struct object *object = NULL;

	if (--ram.scene_wait == 0u)
	{
		ram.scene_state++;
		if (ram.game_step == STEP_STAGE_5)
		{
			vector_clear_objects();
			return;
		}
		ram.palette_request_kind = PALETTE_REQUEST_DARKEN;
		vector_palette_request(0x1EE0u);
		ram.scene_wait = 0x100u;
		return;
	}
	ram.layer_a_scroll_y += 0x10u;
	object = OBJECT_NUMBER(11);
	ram.scene_player_bit = 1u;
	for (ram.scene_player = 0u; ram.scene_player < 4u; ram.scene_player++)
	{
		if ((ram.players_present & ram.scene_player_bit) != 0u)
		{
			if (((ADDRESS(object) + ram.frame_count) & 0x40u) == 0u)
				object->x_speed = -0x80;
			else
				object->x_speed = 0x80;
		}
		object = AFTER(object, -1);
		ram.scene_player_bit <<= 1;
	}
}

/* A scripted scene: is over, and the objects are cleared. */
void scene_end(void)
{
	ram.scene_running = 0u;
	vector_clear_objects();
}

/* Stage 5's closing scene: a sound and its music, two palette effects, the gorge's second area and an
   object of the Moe's and gorge scenery. */
void stage_5_end_set_up(void)
{
	if (ram.layer_clear_pending != 0u)
		return;
	vector_queue_sound(SOUND_STAGE_5_END);
	vector_queue_sound_unless_attract(SONG_AFTER_STAGE_5);
	ram.palette_request_kind = PALETTE_REQUEST_EFFECT;
	ram.scene_palette_effect = vector_palette_request(0x10u);
	ram.palette_request_kind = PALETTE_REQUEST_EFFECT;
	ram.scene_second_palette_effect = vector_palette_request(0x11u);
	blank_screen();
	ram.map_scene = MAP_STAGE_5;
	ram.map_area = 1u;
	vector_set_layer_modes();
	vector_draw_layer_strips(0u, 0x26u);
	vector_draw_layer_strips(1u, 0x26u);
	show_screen();
	scene_put_placement(NULL, 8u);
	ram.scene_state++;
}

/* Stage 5's closing scene: stops its palette effects and shows the players. */
void stage_5_end_show_players(void)
{
	PALETTE_JOB(ram.scene_palette_effect)->kind = 0u;
	PALETTE_JOB(ram.scene_second_palette_effect)->kind = 0u;
	stage_end_show_players();
}

/* A stage's closing scene: two palette effects, the gorge's area 3 and the players who played, the
   absent players' places blanked. */
void stage_end_show_players(void)
{
	struct object *object = NULL;

	ram.palette_request_kind = PALETTE_REQUEST_EFFECT;
	ram.scene_palette_effect = vector_palette_request(0x12u);
	ram.palette_request_kind = PALETTE_REQUEST_EFFECT;
	ram.scene_second_palette_effect = vector_palette_request(0x13u);
	ram.map_area = 3u;
	vector_set_scroll_x(0xFFF0u);
	vector_set_scroll_y(0u);
	blank_screen();
	vector_draw_layer_strips(0u, 0x40u);
	vector_draw_layer_strips(1u, 0x26u);
	ram.shown_player_bit = 1u;
	for (ram.shown_player = 0u; ram.shown_player != 4u; ram.shown_player++)
	{
		if ((ram.players_present & ram.shown_player_bit) != 0u)
		{
			object = scene_put_placement(NULL, ram.shown_player + 9u);
			object->attributes = OBJECT_PRIORITY_2;
		}
		else
			blank_absent_player(ram.shown_player, 0u);
		ram.shown_player_bit <<= 1;
	}
	show_screen();
	ram.scene_wait = 0x40u;
	ram.scene_state++;
}

/* Stage 5's closing scene: stops the palette effects and fades the colours. */
void stage_5_end_fade(void)
{
	if (--ram.scene_wait != 0u)
		return;
	PALETTE_JOB(ram.scene_palette_effect)->kind = 0u;
	PALETTE_JOB(ram.scene_second_palette_effect)->kind = 0u;
	ram.palette_request_kind = PALETTE_REQUEST_DARKEN;
	vector_palette_request(0x1EE0u);
	ram.scene_wait = 0xE0u;
	ram.scene_state++;
}

/* Stage 5's closing scene: after the fade, it is over and the objects and sprites are cleared. */
void stage_5_end_finish(void)
{
	if (--ram.scene_wait == 0u)
	{
		ram.scene_running = 0u;
		vector_clear_objects();
		vector_clear_sprites();
		return;
	}
	switch (ram.dream_wave_step & 0x7Fu)
	{
	case DREAM_WAVE_START:
		dream_wave_start();
		return;
	case DREAM_WAVE_GROW:
		dream_wave_grow();
		return;
	case DREAM_WAVE_KEEP:
		dream_wave_keep();
		return;
	}
}

/* Stage 6's closing scene: sets a 128-frame wait. */
void stage_6_end_start(void)
{
	ram.scene_countdown = 0x80u;
	ram.scene_state++;
}

/* Stage 6's closing scene: after the wait, a palette effect and the music that follows the stage, for
   512 frames. */
void stage_6_end_effect(void)
{
	if (--ram.scene_countdown != 0u)
		return;
	ram.palette_request_kind = PALETTE_REQUEST_BRIGHTEN;
	ram.scene_palette_effect = vector_palette_request(0xEFFu);
	vector_queue_sound(SONG_AFTER_STAGE_6);
	ram.scene_wait = 0x200u;
	ram.scene_state++;
}

/* Stage 6's closing scene, first part: stops the effect and is over. */
void stage_6_end_finish(void)
{
	if (--ram.scene_wait == 0u)
	{
		PALETTE_JOB(ram.scene_palette_effect)->kind = 0u;
		fill_bytes(ADDRESS(&ram.scene_state), 0u, 0x20u);
		ram.scene_running = 0u;
	}
}

/* Stage 6's closing scene, second part: back to the gorge's area 1, the screen cleared. */
void stage_6_wake_set_up(void)
{
	ram.map_scene = MAP_STAGE_5;
	ram.map_area = 1u;
	vector_set_layer_modes();
	scene_clear();
}

/* Stage 6's closing scene: once the screen is clear, shows the players in the gorge. */
void stage_6_wake_show_players(void)
{
	if (ram.layer_clear_pending == 0u)
	{
		stage_end_show_players();
		return;
	}
}

/* Stage 6's closing scene: sets 192 frames for the wave. */
void stage_6_wake_start(void)
{
	ram.scene_wait = 0xC0u;
	ram.scene_state++;
}

/* Stage 6's closing scene: runs the dream's wave for 192 frames, then it is over. */
void stage_6_wake_wave(void)
{
	dream_wave_fade_out();
	if (--ram.scene_wait == 0u)
		ram.scene_running = 0u;
}

/* The scene after bonus 2: its colours and the layers' places, the screen cleared. */
void post_bonus_2_scene_set_up(void)
{
	ram.palette_request_kind = PALETTE_REQUEST_SETS;
	vector_palette_request(0xE8Cu);
	vector_queue_job(0u);
	ram.layer_a_scroll_x = 0x10u;
	ram.layer_b_scroll_x = 0xFFF0u;
	ram.layer_a_scroll_y = 0x120u;
	ram.layer_b_scroll_y = 0u;
	vector_clear_objects();
	vector_clear_sprites();
	ram.scene_state++;
}

/* The scene after bonus 2: its music and bonus 2's third area with the Krusty Toys helicopter, the
   absent players' places blanked. */
void post_bonus_2_scene_show(void)
{
	if (ram.layer_clear_pending != 0u)
		return;
	vector_queue_sound_unless_attract(SONG_AFTER_BONUS_2);
	scene_put_placement(NULL, 0x13u);
	blank_screen();
	ram.map_scene = MAP_BONUS_2;
	ram.map_area = 2u;
	vector_set_layer_modes();
	vector_draw_layer_strips(0u, 0x26u);
	vector_draw_layer_strips(1u, 0x26u);
	ram.shown_player_bit = 1u;
	for (ram.shown_player = 0u; ram.shown_player != 4u; ram.shown_player++)
	{
		if ((ram.players_present & ram.shown_player_bit) == 0u)
			blank_absent_player(ram.shown_player, 1u);
		ram.shown_player_bit <<= 1;
	}
	show_screen();
	ram.scene_wait = 0x80u;
	ram.scene_state++;
}

/* The scene after bonus 2: waits 128 frames and lets the layers move. */
void post_bonus_2_scene_wait(void)
{
	if (--ram.scene_wait == 0u)
	{
		ram.layer_a_offset_y = 0;
		ram.layer_rows_on = 1u;
		ram.layer_a_edges_on = 1u;
		ram.draw_all_layer_edges = 1u;
		ram.scene_state++;
	}
}

/* The scene after bonus 2: the two layers part as the view moves, the helicopter going with it. */
void post_bonus_2_scene_pan(void)
{
	uint32_t moved_layer_a_y = 0, moved_layer_b_y = 0;

	moved_layer_a_y = ((ram.layer_a_scroll_y << 8) | ram.layer_a_scroll_y_fraction) - 0x80u;
	ram.layer_a_scroll_y = moved_layer_a_y >> 8;
	ram.layer_a_scroll_y_fraction = moved_layer_a_y;
	moved_layer_b_y = ((ram.layer_b_scroll_y << 8) | ram.layer_b_scroll_y_fraction) + 0x40u;
	ram.layer_b_scroll_y = moved_layer_b_y >> 8;
	ram.layer_b_scroll_y_fraction = moved_layer_b_y;
	OBJECT_NUMBER(8)->y_speed = -0x80;
	if ((int16_t)(moved_layer_b_y >> 8) >= 0x20)
	{
		OBJECT_NUMBER(8)->y_speed = 0;
		ram.scene_wait = 0x60u;
		ram.scene_state++;
	}
}

/* The scene after bonus 2: after 96 frames, it is over. */
void post_bonus_2_scene_finish(void)
{
	if (--ram.scene_wait == 0u)
		ram.scene_running = 0u;
}
