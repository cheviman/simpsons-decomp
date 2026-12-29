/**
 *    Name:        scenes/stage_ends.c
 *    Description: the bank's jump table, then the scripted scenes at the ends of stages 1, 2, 5 and 6 and after bonus 2
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Runs stage 1's closing scene by its state: the police car comes in (Downtown). */
void stage_1_end(void)
{
	uint8_t scene_step = 0;

	scene_step = io_read8(scene_state);
	switch ((int8_t)(uint8_t)((uint32_t)scene_step << 1))
	{
	case 0:
		stage_1_end_start();
		return;
	case 2:
		stage_1_end_put_police_car();
		return;
	case 4:
		stage_1_end_move_police_car();
		return;
	case 6:
		stage_1_end_wait();
		return;
	case 8:
		stage_1_end_car_sound();
		return;
	}
}

/* Runs stage 2's closing scene by its state: the players jump off after the kind-9C character (who runs
   off at the stages' ends and is stage 8's first boss), then Krustyland's area 3. */
void stage_2_end(uint16_t controls_port)
{
	uint16_t scene_steps = 0;
	uint8_t scene_step = 0;

	ram.gauges_shown = 0u;
	scene_steps = stage_2_end_states_ADDRESS;
	scene_step = io_read8(scene_state);
	switch ((int8_t)(uint8_t)((uint32_t)scene_step << 1))
	{
	case 0:
		scene_clear(controls_port);
		return;
	case 2:
		stage_2_end_set_up();
		return;
	case 4:
		stage_end_jump_away();
		return;
	case 6:
		stage_2_end_show_area_3();
		return;
	case 8:
		stage_2_end_put_players(scene_steps);
		return;
	case 10:
	case 12:
		stage_2_end_players_look_around(controls_port);
		return;
	case 14:
		scene_end();
		return;
	}
}

/* Runs stage 5's closing scene by its state, in the gorge. */
void stage_5_end(uint16_t controls_port)
{
	uint8_t scene_step = 0;

	ram.gauges_shown = 0u;
	scene_step = io_read8(scene_state);
	switch ((int8_t)(uint8_t)((uint32_t)scene_step << 1))
	{
	case 0:
		scene_clear(controls_port);
		return;
	case 2:
		stage_5_end_set_up(controls_port);
		return;
	case 4:
		stage_end_jump_away();
		return;
	case 6:
		stage_5_end_show_players(controls_port);
		return;
	case 8:
		stage_5_end_fade(controls_port);
		return;
	case 10:
		stage_5_end_finish();
		return;
	}
}

/* Runs the scene after bonus 2 by its state: the view pans up and the step goes on. */
void post_bonus_2_scene(uint16_t controls_port)
{
	uint16_t scene_steps = 0;
	uint8_t scene_step = 0;

	ram.gauges_shown = 0u;
	scene_steps = post_bonus_2_scene_states_ADDRESS;
	scene_step = io_read8(scene_state);
	switch ((int8_t)(uint8_t)((uint32_t)scene_step << 1))
	{
	case 0:
		post_bonus_2_scene_set_up(controls_port);
		return;
	case 2:
		post_bonus_2_scene_show(scene_steps);
		return;
	case 4:
		post_bonus_2_scene_wait();
		return;
	case 6:
		post_bonus_2_scene_pan();
		return;
	case 8:
		post_bonus_2_scene_finish();
		return;
	}
}

/* Runs stage 7's scripted scene: two tracks at once, by the scene's state and sub-state. */
void stage_7_scene(void)
{
	uint8_t scene_step = 0, scene_substep = 0;

	scene_step = io_read8(scene_state);
	switch ((int8_t)(uint8_t)((uint32_t)scene_step << 1))
	{
	case 0:
		stage_7_scene_set_up();
		break;
	case 2:
		stage_7_scene_wait_scroll();
		break;
	case 4:
		stage_7_scene_wait_signal();
		break;
	case 6:
		stage_7_scene_lift();
		break;
	}
	scene_substep = io_read8(scene_substate);
	switch ((int8_t)(uint8_t)((uint32_t)scene_substep << 1))
	{
	case 0:
		stage_7_scene_wait_train();
		return;
	case 2:
		stage_7_scene_put_chain();
		return;
	case 4:
		stage_7_scene_move_chain();
		return;
	case 6:
		stage_7_scene_chain_done();
		return;
	}
}

/* Runs stage 7's closing scene by its state: the family leaves Channel 6 aboard the kind-A4 object;
   after 128 frames a player's button skips it. */
uint16_t stage_7_end(uint16_t controls_port)
{
	uint32_t skipped = 0;
	uint16_t ignored16 = 0, scene_steps = 0, u = 0, wait = 0;
	uint8_t scene_step = 0;

	wait = 0x8000u;
	skipped = vector_check_skip(wait);
	if (skipped)
	{
		vector_clear_objects(&ignored16, &u);
		ram.scene_running = 0u;
		return u;
	}
	ram.gauges_shown = 0u;
	scene_steps = stage_7_end_states_ADDRESS;
	scene_step = io_read8(scene_state);
	switch ((int8_t)(uint8_t)((uint32_t)scene_step << 1))
	{
	case 0:
		return stage_7_end_set_up(controls_port);
	case 2:
		return stage_7_end_show(controls_port);
	case 4:
		stage_7_end_board(scene_steps);
		return controls_port;
	case 6:
		stage_7_end_take_off();
		return controls_port;
	case 8:
		return stage_7_end_slow_down(controls_port);
	case 10:
		return stage_7_end_finish(controls_port);
	}
	unreachable();
}

/* Runs the scene after stage 8's last boss by its state: the family gets Maggie back. */
void stage_8_end(uint16_t controls_port)
{
	uint8_t scene_step = 0;

	ram.gauges_shown = 0u;
	scene_step = io_read8(scene_state);
	switch ((int8_t)(uint8_t)((uint32_t)scene_step << 1))
	{
	case 0:
		stage_8_end_set_up();
		return;
	case 2:
		stage_8_end_show();
		return;
	case 4:
		stage_8_end_hold();
		return;
	case 6:
		stage_8_end_switch_view();
		return;
	case 8:
		stage_8_end_show_kind_13();
		return;
	case 10:
		stage_8_end_reunion(controls_port);
		return;
	case 12:
		stage_8_end_run_family(controls_port);
		return;
	case 14:
		stage_8_end_finish();
		return;
	}
}

/* Draws the dream's wave once: each line of layer A's x scroll swung by a sine of 64. */
void dream_wave_draw(void)
{
	uint8_t wave_high = 0, wave_low = 0;
	uint16_t line_scroll = 0, wave_value = 0;
	uint8_t discarded_read = 0, row = 0, wave_phase = 0, rows_left = 0;
	uint16_t row_scroll = 0, exchanged = 0, row_scroll_at = 0;

	discarded_read = io_read8(dream_wave_line);
	io_write8(dream_wave_line, 0u);
	line_scroll = tile_chip_layer_a_x;
	do
	{
		row = io_read8(dream_wave_line);
		wave_phase = io_read8(scene_layer_b_speed);
		wave_value = ((uint32_t)(uint8_t)((uint32_t)(row + wave_phase) << 1) << 8) | 0x40u;
		wave_value = wave_sine(wave_value);
		wave_high = (uint8_t)(wave_value >> 8);
		wave_low = (uint8_t)wave_value;
		row_scroll = (((uint32_t)wave_high << 8) | wave_low) + 0x196u;
		wave_high = (row_scroll >> 8) & 1u;
		exchanged = wave_high | 0x1000u;
		row_scroll_at = line_scroll;
		line_scroll = row_scroll_at + 2u;
		mem_write16(row_scroll_at, ((uint32_t)(uint8_t)row_scroll << 8) | (uint8_t)exchanged);
		rows_left = io_read8(dream_wave_line);
		io_write8(dream_wave_line, rows_left - 1u);
	} while (rows_left != 1u);
}

/* Runs stage 8's opening scene by its state: the family comes down into the power plant; after 128
   frames a player's button skips it. */
void stage_8_start(uint16_t controls_port)
{
	uint32_t skipped = 0;
	uint16_t wait = 0;
	uint8_t scene_step = 0;

	wait = 0x8000u;
	skipped = vector_check_skip(wait);
	if (skipped)
	{
		stage_8_start_finish();
		return;
	}
	ram.gauges_shown = 0u;
	scene_step = io_read8(scene_state);
	switch ((int8_t)(uint8_t)((uint32_t)scene_step << 1))
	{
	case 0:
		stage_8_start_set_up(controls_port);
		return;
	case 2:
		stage_8_start_show();
		return;
	case 4:
		stage_8_start_descend();
		return;
	case 6:
		stage_8_start_stop();
		return;
	case 8:
		stage_8_start_landing();
		return;
	case 10:
		stage_8_start_run_off();
		return;
	case 12:
		stage_8_start_wait_end();
		return;
	}
}

/* Runs the first part of stage 6's closing scene by its state: a long palette effect. */
void stage_6_end(uint16_t controls_port)
{
	uint8_t scene_step = 0;

	scene_step = io_read8(scene_state);
	switch ((int8_t)(uint8_t)((uint32_t)scene_step << 1))
	{
	case 0:
		stage_6_end_start();
		return;
	case 2:
		stage_6_end_effect(controls_port);
		return;
	case 4:
		stage_6_end_finish();
		return;
	}
}

/* Runs the second part of stage 6's closing scene by its state: back in the gorge, the dream's wave
   fades away; after 96 frames a player's button skips it. */
void stage_6_wake(uint16_t controls_port)
{
	uint32_t skipped = 0;
	uint16_t delay = 0, wait = 0;
	uint8_t scene_step = 0;
	uint16_t delay_left = 0;

	wait = 0x6000u;
	skipped = vector_check_skip(wait);
	if (skipped)
	{
		ram.scene_running = 0u;
		delay = 0x2000u;
		do
		{
			delay_left = delay - 1u;
			delay = delay_left;
		} while (delay_left != 0u);
		return;
	}
	ram.gauges_shown = 0u;
	scene_step = io_read8(scene_state);
	switch ((int8_t)(uint8_t)((uint32_t)scene_step << 1))
	{
	case 0:
		stage_6_wake_set_up(controls_port);
		return;
	case 2:
		stage_6_wake_show_players(controls_port);
		return;
	case 4:
		stage_6_wake_start();
		return;
	case 6:
		stage_6_wake_wave();
		return;
	}
}

/* Stage 1's closing scene: sets a 128-frame wait. */
void stage_1_end_start(void)
{
	uint8_t old_scene_state = 0;

	io_write16(scene_second_wait, 0x80u);
	old_scene_state = io_read8(scene_state);
	io_write8(scene_state, old_scene_state + 1u);
}

/* Stage 1's closing scene: after the wait, the music (9600) and the police car with its two doors. */
void stage_1_end_put_police_car(void)
{
	uint32_t carry = 0;
	uint8_t list_number = 0;
	uint16_t command = 0;
	struct object *car = NULL, *car_part = NULL;
	uint8_t old_scene_state = 0;
	uint16_t police_wait = 0;

	police_wait = io_read16(scene_second_wait);
	io_write16(scene_second_wait, police_wait - 1u);
	if (police_wait != 1u)
		return;
	command = 0x9600u;
	vector_queue_sound_unless_attract(command);
	list_number = 2u;
	vector_find_free_slot(list_number, &car, &carry);
	io_write16(scene_substate, ADDRESS(car));
	car->flags = 0x80u;
	car->type = 0;
	car->kind = 0xFu;
	car->animation = 0x93u;
	car->attributes = 0x20u;
	car->x = 0xE0u;
	car->y = 0x100u;
	car->z = 0xFF10u;
	list_number = 2u;
	vector_find_free_slot(list_number, &car, &carry);
	io_write16(scene_short_wait, ADDRESS(car));
	car->flags = 0x80u;
	car->type = 0;
	car->kind = 0xFu;
	car->animation = 0x92u;
	car->attributes = 0x20u;
	car->x = 0xE0u;
	car->y = 0x100u;
	car->z = 0xFF70u;
	list_number = 2u;
	vector_find_free_slot(list_number, &car_part, &carry);
	io_write16(scene_layer_a_speed, ADDRESS(car_part));
	car_part->flags = 0x80u;
	car_part->type = 0;
	car_part->kind = 0xFu;
	car_part->animation = 0xA1u;
	car_part->attributes = 0x20u;
	car_part->x = 0xE0u;
	car_part->y = 0xFEu;
	car_part->z = 0xFF10u;
	io_write16(scene_second_wait, 0xE0u);
	old_scene_state = io_read8(scene_state);
	io_write8(scene_state, old_scene_state + 1u);
}

/* Stage 1's closing scene: a sound (9500), and the police car and its doors start moving up the screen. */
void stage_1_end_move_police_car(void)
{
	uint16_t command = 0;
	struct object *first_part = NULL, *second_part = NULL, *third_part = NULL;
	uint8_t old_scene_state = 0;
	uint16_t police_wait = 0, saved_first_part = 0, saved_second_part = 0, saved_third_part = 0;

	police_wait = io_read16(scene_second_wait);
	io_write16(scene_second_wait, police_wait - 1u);
	if (police_wait != 1u)
		return;
	command = 0x9500u;
	vector_queue_sound_unless_attract(command);
	saved_first_part = io_read16(scene_substate);
	first_part = OBJECT(saved_first_part);
	first_part->z_speed = 0x100;
	saved_second_part = io_read16(scene_short_wait);
	second_part = OBJECT(saved_second_part);
	second_part->z_speed = 0x100;
	saved_third_part = io_read16(scene_layer_a_speed);
	third_part = OBJECT(saved_third_part);
	third_part->z_speed = 0x100;
	io_write16(scene_second_wait, 0x100u);
	old_scene_state = io_read8(scene_state);
	io_write8(scene_state, old_scene_state + 1u);
}

/* Stage 1's closing scene: waits 192 frames. */
void stage_1_end_wait(void)
{
	uint8_t old_scene_state = 0;
	uint16_t police_wait = 0;

	police_wait = io_read16(scene_second_wait);
	io_write16(scene_second_wait, police_wait - 1u);
	if (police_wait == 1u)
	{
		io_write16(scene_second_wait, 0xC0u);
		old_scene_state = io_read8(scene_state);
		io_write8(scene_state, old_scene_state + 1u);
	}
}

/* Stage 1's closing scene: the car's sound (4A00) every 16 frames while it is low on the screen; when
   the time is up the scene is over. */
void stage_1_end_car_sound(void)
{
	uint16_t command = 0;
	struct object *first_part = NULL;
	uint16_t saved_first_part = 0, part_z = 0, police_wait = 0;

	if ((ram.frame_count & 0xFu) == 0u)
	{
		saved_first_part = io_read16(scene_substate);
		first_part = OBJECT(saved_first_part);
		part_z = first_part->z;
		if ((int16_t)part_z <= 0xB0)
		{
			command = 0x4A00u;
			vector_queue_sound(command);
		}
	}
	police_wait = io_read16(scene_second_wait);
	io_write16(scene_second_wait, police_wait - 1u);
	if (police_wait == 1u)
		ram.scene_running = 0u;
}

/* A scripted scene: loads its colours and clears the screen, the objects and the sprites. */
void scene_clear(uint16_t controls_port)
{
	uint16_t ignored16 = 0, ignored16_2 = 0, job = 0, request = 0, scroll_x = 0, scroll_y = 0;
	uint8_t old_scene_state = 0;

	ram.palette_request_kind = 1u;
	request = 0x880u;
	controls_port = vector_palette_request(controls_port, request);
	ram.palette_request_kind = 1u;
	request = 0xE89u;
	vector_palette_request(controls_port, request);
	job = 0u;
	vector_queue_job(job);
	scroll_x = 0xFFF0u;
	vector_set_scroll_x(scroll_x);
	scroll_y = 0u;
	vector_set_scroll_y(scroll_y);
	vector_clear_objects(&ignored16, &ignored16_2);
	vector_clear_sprites();
	old_scene_state = io_read8(scene_state);
	io_write8(scene_state, old_scene_state + 1u);
}

/* Stage 2's closing scene: the music (9E00), Krustyland's area 2 and the kind-9C character close up. */
void stage_2_end_set_up(void)
{
	uint16_t command = 0, default_object = 0, ignored16 = 0, layer_and_columns = 0, record_number = 0;
	struct object *jumper = NULL;
	uint8_t old_scene_state = 0;

	if (ram.layer_clear_pending != 0u)
		return;
	command = 0x9E00u;
	vector_queue_sound_unless_attract(command);
	io_write8(colour_bases_back_sprites_fixed, 0x3Fu);
	io_write8(colour_bases_layers_a_b, 0x36u);
	ram.map_scene = 0x84u;
	ram.map_area = 2u;
	layer_and_columns = 0x26u;
	vector_draw_layer_strips(layer_and_columns, &default_object, &ignored16);
	io_write8(colour_bases_back_sprites_fixed, 0x13u);
	io_write8(colour_bases_layers_a_b, 0x2Cu);
	record_number = 0xD26u;
	jumper = scene_put_placement(default_object, record_number);
	jumper->zoom_x = 0x30u;
	jumper->zoom_y = 0x30u;
	jumper->parameter = 4u;
	jumper->stage_end_jumper.jumper_player = 4u;
	jumper->stage_end_jumper.jump_wait = 1u;
	old_scene_state = io_read8(scene_state);
	io_write8(scene_state, old_scene_state + 1u);
}

/* A stage's closing scene: the players jump off after the kind-9C character, by the sub-state. */
void stage_end_jump_away(void)
{
	uint16_t jump_steps = 0;
	uint8_t scene_substep = 0;

	jump_steps = stage_end_jump_away_steps_ADDRESS;
	scene_substep = io_read8(scene_substate);
	switch ((int8_t)(uint8_t)((uint32_t)scene_substep << 1))
	{
	case 0:
		stage_end_put_jumpers(jump_steps);
		return;
	case 2:
		stage_end_run_jumpers();
		return;
	}
}

/* A stage's closing scene: puts each player who played the stage close up, each with a wait by its
   order. */
void stage_end_put_jumpers(uint16_t default_object)
{
	uint8_t jumper_number = 0;
	uint16_t record_number = 0;
	struct object *jumper = NULL;
	uint8_t old_scene_substate = 0;

	ram.scene_player_bit = 1u;
	ram.scene_player = 0u;
	ram.jumper_order = 0u;
	do
	{
		if ((ram.players_present & ram.scene_player_bit) != 0u)
		{
			record_number = (uint32_t)ram.scene_player << 8;
			jumper = scene_put_placement(default_object, record_number);
			jumper->stage_end_jumper.jumper_player = ram.scene_player;
			jumper->zoom_x = 0x30u;
			jumper->zoom_y = 0x30u;
			default_object = stage_end_exit_waits_ADDRESS;
			jumper_number = ram.jumper_order;
			jumper->parameter = jumper_number;
			jumper->stage_end_jumper.jump_wait = (uint8_t)(EXIT_SPEED(stage_end_exit_speeds_ADDRESS + (int8_t)jumper_number - 0x4u)->x_speed >> 8u);
			ram.jumper_order++;
		}
		ram.scene_player_bit = (uint32_t)ram.scene_player_bit << 1;
		ram.scene_player++;
	} while (ram.scene_player != 4u);
	io_write16(scene_wait, 0xB0u);
	if (ram.scene == 6u)
		io_write16(scene_wait, 0x140u);
	old_scene_substate = io_read8(scene_substate);
	io_write8(scene_substate, old_scene_substate + 1u);
}

/* A stage's closing scene: runs the jumping objects until the time is up, then clears them. */
void stage_end_run_jumpers(void)
{
	uint16_t ignored16 = 0, ignored16_2 = 0, steps = 0;
	struct object *object = NULL;
	uint8_t jumpers_to_run = 0;
	uint8_t old_scene_state = 0, discarded_read = 0, type = 0, jumpers_left = 0;
	uint16_t jumpers_wait = 0;

	jumpers_wait = io_read16(scene_wait);
	io_write16(scene_wait, jumpers_wait - 1u);
	if (jumpers_wait == 1u)
	{
		vector_clear_layer_b();
		vector_clear_objects(&ignored16, &ignored16_2);
		old_scene_state = io_read8(scene_state);
		io_write8(scene_state, old_scene_state + 1u);
		discarded_read = io_read8(scene_substate);
		io_write8(scene_substate, 0u);
		return;
	}
	object = OBJECT_NUMBER(8);
	jumpers_to_run = 5u;
	do
	{
		steps = stage_end_jumper_steps_ADDRESS;
		if (object->flags != 0u)
		{
			type = object->type;
			switch ((uint16_t)(steps + (int8_t)((uint32_t)type << 1)))
			{
			case stage_end_jumper_steps_ADDRESS:
				stage_end_jumper_wait(object);
				break;
			case 0x7720u:
				stage_end_jumper_fly(object);
				break;
			case 0x7722u:
				stage_end_jumper_last_leg(object);
				break;
			case 0x7724u:
				stage_end_jumper_vanish(object);
				break;
			}
		}
		object = AFTER(object, 1);
		jumpers_left = jumpers_to_run;
		jumpers_to_run = jumpers_left - 1u;
	} while (jumpers_left != 1u);
}

/* A stage's closing scene: a jumper waits its turn, then jumps with a shout. */
void stage_end_jumper_wait(struct object *object)
{
	uint8_t player = 0, wait_left = 0;
	uint16_t command = 0;
	uint8_t jump_wait = 0, jump_wait_2 = 0, jumper_player = 0, parameter = 0, type = 0;
	uint16_t jump_shout = 0, exit_speed_record = 0, x_speed = 0, y_speed = 0;

	jump_wait = object->stage_end_jumper.jump_wait;
	wait_left = jump_wait;
	if (jump_wait != 0u)
	{
		jump_wait_2 = object->stage_end_jumper.jump_wait;
		object->stage_end_jumper.jump_wait = jump_wait_2 - 1u;
		return;
	}
	jumper_player = object->stage_end_jumper.jumper_player;
	player = jumper_player;
	if (player != 4u)
	{
		jump_shout = (((uint32_t)wait_left << 8) | player) + 0x3F28u;
		command = jump_shout;
		vector_queue_sound(command);
	}
	parameter = object->parameter;
	exit_speed_record = stage_end_exit_speeds_ADDRESS + (int8_t)(((uint32_t)parameter << 1) << 1);
	x_speed = EXIT_SPEED(exit_speed_record)->x_speed;
	object->x_speed = x_speed;
	y_speed = EXIT_SPEED(exit_speed_record)->y_speed;
	object->z_speed = y_speed;
	type = object->type;
	object->type = type + 1u;
}

/* A stage's closing scene (stage 5's): on its second leg, once small enough, a jumper plays a sound
   (4E00) and its last animation. */
void stage_end_jumper_last_leg(struct object *object)
{
	uint16_t command = 0;
	uint8_t legs_flown = 0, zoom_x = 0, type = 0;

	legs_flown = object->stage_end_jumper.legs_flown;
	if (legs_flown == 0u)
	{
		stage_end_jumper_fly(object);
		return;
	}
	zoom_x = object->zoom_x;
	if (zoom_x < 0x80u)
	{
		stage_end_jumper_fly(object);
		return;
	}
	command = 0x4E00u;
	vector_queue_sound(command);
	object->animation = 0x9Cu;
	object->zoom_x = 0x40u;
	object->zoom_y = 0x40u;
	type = object->type;
	object->type = type + 1u;
}

/* A stage's closing scene: a jumper flies off into the distance, shrinking; at the smallest it shows
   again at normal size with its next animation. */
void stage_end_jumper_fly(struct object *object)
{
	uint8_t animation = 0, speed_high = 0, speed_low = 0, zoom = 0;
	uint8_t zoom_x = 0, old_zoom = 0, jumper_player = 0, jumper_player_2 = 0, legs_flown = 0, type = 0;
	uint16_t x_speed = 0, old_x_speed = 0, slower_x_speed = 0, z_speed = 0, new_z_speed = 0;

	zoom_x = object->zoom_x;
	old_zoom = zoom_x;
	zoom = old_zoom + 2u;
	object->zoom_x = zoom;
	object->zoom_y = zoom;
	if ((uint8_t)(old_zoom + 2u) < old_zoom)
	{
		jumper_player = object->stage_end_jumper.jumper_player;
		animation = 0x98u + jumper_player;
		jumper_player_2 = object->stage_end_jumper.jumper_player;
		if (jumper_player_2 == 4u)
			animation = 0x8Eu;
		object->animation = animation;
		object->zoom_x = 0x40u;
		object->zoom_y = 0x40u;
		legs_flown = object->stage_end_jumper.legs_flown;
		object->stage_end_jumper.legs_flown = legs_flown + 1u;
		if (ram.scene == 6u)
		{
			type = object->type;
			object->type = type + 1u;
		}
	}
	object->flags |= 0x10u;
	x_speed = object->x_speed;
	old_x_speed = x_speed;
	slower_x_speed = old_x_speed - 8u;
	speed_high = (uint8_t)(slower_x_speed >> 8);
	speed_low = (uint8_t)slower_x_speed;
	if (old_x_speed < 8u)
	{
		speed_high = 0u;
		speed_low = 0u;
	}
	object->x_speed = ((uint32_t)speed_high << 8) | speed_low;
	z_speed = object->z_speed;
	new_z_speed = z_speed + 0x16u;
	speed_high = (uint8_t)(new_z_speed >> 8);
	speed_low = (uint8_t)new_z_speed;
	if ((int16_t)(((uint32_t)speed_high << 8) | speed_low) >= -0x10)
	{
		speed_high = 0xFFu;
		speed_low = 0xF0u;
	}
	object->z_speed = ((uint32_t)speed_high << 8) | speed_low;
}

/* A stage's closing scene: a jumper is gone when its animation ends. */
void stage_end_jumper_vanish(struct object *object)
{
	uint8_t animation_flags = 0;

	animation_flags = object->animation_flags;
	if ((animation_flags & 1u) != 0u)
		object->flags = 0u;
}

/* Stage 2's closing scene: draws Krustyland's area 3. */
void stage_2_end_show_area_3(void)
{
	uint16_t ignored16 = 0, ignored16_2 = 0, layer_and_columns = 0;
	uint8_t old_scene_state = 0;

	ram.map_area = 3u;
	io_write8(colour_bases_back_sprites_fixed, 0x3Fu);
	io_write8(colour_bases_layers_a_b, 0x36u);
	layer_and_columns = 0x26u;
	vector_draw_layer_strips(layer_and_columns, &ignored16, &ignored16_2);
	io_write8(colour_bases_back_sprites_fixed, 0x13u);
	io_write8(colour_bases_layers_a_b, 0x2Cu);
	old_scene_state = io_read8(scene_state);
	io_write8(scene_state, old_scene_state + 1u);
}

/* Stage 2's closing scene: puts the players, each with its voice. */
void stage_2_end_put_players(uint16_t default_object)
{
	uint16_t record_number = 0, shout_command = 0;
	uint8_t old_scene_state = 0;
	uint16_t shout = 0;

	ram.scene_player_bit = 1u;
	ram.scene_player = 0u;
	do
	{
		if ((ram.players_present & ram.scene_player_bit) != 0u)
		{
			record_number = (shout_command & 0xFFu) | ((uint32_t)(uint8_t)(ram.scene_player + 4u) << 8);
			scene_put_placement(default_object, record_number);
			shout = ram.scene_player + 0x3F28u;
			shout_command = shout;
			vector_queue_sound(shout_command);
		}
		ram.scene_player_bit = (uint32_t)ram.scene_player_bit << 1;
		ram.scene_player++;
	} while (ram.scene_player != 4u);
	io_write16(scene_wait, 0x80u);
	old_scene_state = io_read8(scene_state);
	io_write8(scene_state, old_scene_state + 1u);
}

/* Stage 2's closing scene: the view rises while the players wander from side to side; then the colours
   fade (in stage 5's step the objects are cleared instead). */
void stage_2_end_players_look_around(uint16_t palette_job)
{
	uint16_t ignored16 = 0, ignored16_2 = 0, request = 0;
	struct object *object = NULL;
	uint16_t object_as_number = 0;
	uint8_t old_scene_state = 0;
	uint16_t look_wait = 0, layer_a_y = 0, new_layer_a_y = 0;

	look_wait = io_read16(scene_wait);
	io_write16(scene_wait, look_wait - 1u);
	if (look_wait == 1u)
	{
		old_scene_state = io_read8(scene_state);
		io_write8(scene_state, old_scene_state + 1u);
		if (ram.game_step == 9u)
		{
			vector_clear_objects(&ignored16, &ignored16_2);
			return;
		}
		ram.palette_request_kind = 4u;
		request = 0x1EE0u;
		vector_palette_request(palette_job, request);
		io_write16(scene_wait, 0x100u);
		return;
	}
	layer_a_y = ram.layer_a_scroll_y;
	new_layer_a_y = layer_a_y + 0x10u;
	ram.layer_a_scroll_y = new_layer_a_y;
	object = OBJECT_NUMBER(11);
	ram.scene_player_bit = 1u;
	ram.scene_player = 0u;
	do
	{
		if ((ram.players_present & ram.scene_player_bit) != 0u)
		{
			object_as_number = ADDRESS(object);
			if (((object_as_number + (uint8_t)ram.frame_count) & 0x40u) == 0u)
				object->x_speed = -0x80;
			else
				object->x_speed = 0x80;
		}
		object = AFTER(object, -1);
		ram.scene_player_bit = (uint32_t)ram.scene_player_bit << 1;
		ram.scene_player++;
	} while (ram.scene_player != 4u);
}

/* A scripted scene: is over, and the objects are cleared. */
void scene_end(void)
{
	uint16_t ignored16 = 0, ignored16_2 = 0;

	ram.scene_running = 0u;
	vector_clear_objects(&ignored16, &ignored16_2);
}

/* Stage 5's closing scene: its sounds (7E00, 9A00), two palette effects, the gorge's area 1 and a
   kind-10 object (object_12_placements 8). */
void stage_5_end_set_up(uint16_t controls_port)
{
	uint16_t command = 0, default_object = 0, ignored16 = 0, ignored16_2 = 0, layer_and_columns = 0, record_number = 0, request = 0;
	uint8_t old_scene_state = 0;

	if (ram.layer_clear_pending != 0u)
		return;
	command = 0x7E00u;
	vector_queue_sound(command);
	command = 0x9A00u;
	vector_queue_sound_unless_attract(command);
	ram.palette_request_kind = 2u;
	request = 0x10u;
	controls_port = vector_palette_request(controls_port, request);
	io_write16(scene_palette_effect, controls_port);
	ram.palette_request_kind = 2u;
	request = 0x11u;
	controls_port = vector_palette_request(controls_port, request);
	io_write16(staff_roll_line, controls_port);
	io_write8(colour_bases_back_sprites_fixed, 0x3Fu);
	io_write8(colour_bases_layers_a_b, 0x36u);
	ram.map_scene = 0x89u;
	ram.map_area = 1u;
	vector_set_layer_modes();
	layer_and_columns = 0x26u;
	vector_draw_layer_strips(layer_and_columns, &ignored16, &ignored16_2);
	layer_and_columns = 0x126u;
	vector_draw_layer_strips(layer_and_columns, &default_object, &ignored16_2);
	io_write8(colour_bases_back_sprites_fixed, 0x13u);
	io_write8(colour_bases_layers_a_b, 0x2Cu);
	record_number = 0x826u;
	scene_put_placement(default_object, record_number);
	old_scene_state = io_read8(scene_state);
	io_write8(scene_state, old_scene_state + 1u);
}

/* Stage 5's closing scene: stops its palette effects and shows the players (no scenario reaches it). */
void stage_5_end_show_players(uint16_t controls_port)
{
	uint16_t first_effect = 0, second_effect = 0;

	first_effect = io_read16(scene_palette_effect);
	mem_write8(first_effect, 0u);
	second_effect = io_read16(staff_roll_line);
	mem_write8(second_effect, 0u);
	stage_end_show_players(controls_port);
}

/* A stage's closing scene: two palette effects, the gorge's area 3 and the players who played, the
   absent players' places blanked. */
void stage_end_show_players(uint16_t controls_port)
{
	uint16_t default_object = 0, ignored16 = 0, ignored16_2 = 0, layer_and_columns = 0, layer_then_player = 0, request = 0, scroll_x = 0, scroll_y = 0;
	struct object *object = NULL;
	uint8_t old_scene_state = 0;

	ram.palette_request_kind = 2u;
	request = 0x12u;
	controls_port = vector_palette_request(controls_port, request);
	io_write16(scene_palette_effect, controls_port);
	ram.palette_request_kind = 2u;
	request = 0x13u;
	controls_port = vector_palette_request(controls_port, request);
	io_write16(staff_roll_line, controls_port);
	ram.map_area = 3u;
	scroll_x = 0xFFF0u;
	vector_set_scroll_x(scroll_x);
	scroll_y = 0u;
	vector_set_scroll_y(scroll_y);
	io_write8(colour_bases_back_sprites_fixed, 0x3Fu);
	io_write8(colour_bases_layers_a_b, 0x36u);
	layer_and_columns = 0x40u;
	vector_draw_layer_strips(layer_and_columns, &ignored16, &ignored16_2);
	layer_then_player = 0x126u;
	vector_draw_layer_strips(layer_then_player, &default_object, &ignored16_2);
	ram.shown_player = 0u;
	ram.shown_player_bit = 1u;
	do
	{
		if ((ram.players_present & ram.shown_player_bit) != 0u)
		{
			layer_then_player = (layer_then_player & 0xFFu) | ((uint32_t)(uint8_t)(ram.shown_player + 9u) << 8);
			object = scene_put_placement(default_object, layer_then_player);
			object->attributes = 0x20u;
		}
		else
		{
			layer_then_player = (uint32_t)ram.shown_player << 8;
			blank_absent_player(layer_then_player);
		}
		ram.shown_player_bit = (uint32_t)ram.shown_player_bit << 1;
		ram.shown_player++;
	} while (ram.shown_player != 4u);
	io_write8(colour_bases_back_sprites_fixed, 0x13u);
	io_write8(colour_bases_layers_a_b, 0x2Cu);
	io_write16(scene_wait, 0x40u);
	old_scene_state = io_read8(scene_state);
	io_write8(scene_state, old_scene_state + 1u);
}

/* Stage 5's closing scene: stops the palette effects and fades the colours. */
void stage_5_end_fade(uint16_t palette_job)
{
	uint16_t request = 0;
	uint8_t old_scene_state = 0;
	uint16_t fade_wait = 0, first_effect = 0, second_effect = 0;

	fade_wait = io_read16(scene_wait);
	io_write16(scene_wait, fade_wait - 1u);
	if (fade_wait != 1u)
		return;
	first_effect = io_read16(scene_palette_effect);
	mem_write8(first_effect, 0u);
	second_effect = io_read16(staff_roll_line);
	mem_write8(second_effect, 0u);
	ram.palette_request_kind = 4u;
	request = 0x1EE0u;
	vector_palette_request(palette_job, request);
	io_write16(scene_wait, 0xE0u);
	old_scene_state = io_read8(scene_state);
	io_write8(scene_state, old_scene_state + 1u);
}

/* Stage 5's closing scene: after the fade, it is over and the objects and sprites are cleared. */
void stage_5_end_finish(void)
{
	uint16_t ignored16 = 0, ignored16_2 = 0;
	uint8_t wave_step = 0;
	uint16_t finish_wait = 0;

	finish_wait = io_read16(scene_wait);
	io_write16(scene_wait, finish_wait - 1u);
	if (finish_wait == 1u)
	{
		ram.scene_running = 0u;
		vector_clear_objects(&ignored16, &ignored16_2);
		vector_clear_sprites();
		return;
	}
	wave_step = io_read8(dream_wave_step);
	switch ((int8_t)(uint8_t)((uint32_t)wave_step << 1))
	{
	case 0:
		dream_wave_start();
		return;
	case 2:
		dream_wave_grow();
		return;
	case 4:
		dream_wave_keep();
		return;
	}
}

/* Stage 6's closing scene: sets a 128-frame wait. */
void stage_6_end_start(void)
{
	uint8_t old_scene_state = 0;

	io_write8(scene_wait, 0x80u);
	old_scene_state = io_read8(scene_state);
	io_write8(scene_state, old_scene_state + 1u);
}

/* Stage 6's closing scene: after the wait, a palette effect and a sound (AB00) for 512 frames. */
void stage_6_end_effect(uint16_t controls_port)
{
	uint16_t command = 0, request = 0;
	uint8_t effect_wait = 0, old_scene_state = 0;

	effect_wait = io_read8(scene_wait);
	io_write8(scene_wait, effect_wait - 1u);
	if (effect_wait != 1u)
		return;
	ram.palette_request_kind = 5u;
	request = 0xEFFu;
	controls_port = vector_palette_request(controls_port, request);
	io_write16(scene_palette_effect, controls_port);
	command = 0xAB00u;
	vector_queue_sound(command);
	io_write16(scene_wait, 0x200u);
	old_scene_state = io_read8(scene_state);
	io_write8(scene_state, old_scene_state + 1u);
}

/* Stage 6's closing scene, first part: stops the effect and is over. */
void stage_6_end_finish(void)
{
	uint16_t clear_from = 0, clear_to = 0, count = 0;
	uint16_t finish_wait = 0, effect_job = 0;

	finish_wait = io_read16(scene_wait);
	io_write16(scene_wait, finish_wait - 1u);
	if (finish_wait != 1u)
		return;
	effect_job = io_read16(scene_palette_effect);
	mem_write8(effect_job, 0u);
	clear_from = scene_state;
	clear_to = scene_substate;
	io_write8(scene_state, 0u);
	count = 0x1Fu;
	while (count != 0u)
	{
		mem_write8(clear_to, mem_read8(clear_from));
		clear_from++;
		clear_to++;
		count--;
	}
	ram.scene_running = 0u;
}

/* Stage 6's closing scene, second part: back to the gorge's area 1, the screen cleared. */
void stage_6_wake_set_up(uint16_t controls_port)
{
	ram.map_scene = 0x89u;
	ram.map_area = 1u;
	vector_set_layer_modes();
	scene_clear(controls_port);
}

/* Stage 6's closing scene: once the screen is clear, shows the players in the gorge. */
void stage_6_wake_show_players(uint16_t controls_port)
{
	if (ram.layer_clear_pending == 0u)
	{
		stage_end_show_players(controls_port);
		return;
	}
}

/* Stage 6's closing scene: sets 192 frames for the wave. */
void stage_6_wake_start(void)
{
	uint8_t old_scene_state = 0;

	io_write16(scene_wait, 0xC0u);
	old_scene_state = io_read8(scene_state);
	io_write8(scene_state, old_scene_state + 1u);
}

/* Stage 6's closing scene: runs the dream's wave for 192 frames, then it is over. */
void stage_6_wake_wave(void)
{
	uint16_t delay = 0;
	uint16_t wave_wait = 0, delay_left = 0;

	dream_wave_fade_out();
	wave_wait = io_read16(scene_wait);
	io_write16(scene_wait, wave_wait - 1u);
	if (wave_wait == 1u)
		ram.scene_running = 0u;
	delay = 0x2000u;
	do
	{
		delay_left = delay - 1u;
		delay = delay_left;
	} while (delay_left != 0u);
}

/* The scene after bonus 2: its colours and the layers' places, the screen cleared. */
void post_bonus_2_scene_set_up(uint16_t controls_port)
{
	uint16_t ignored16 = 0, ignored16_2 = 0, job = 0, request = 0;
	uint8_t old_scene_state = 0;

	ram.palette_request_kind = 1u;
	request = 0xE8Cu;
	vector_palette_request(controls_port, request);
	job = 0u;
	vector_queue_job(job);
	ram.layer_a_scroll_x = 0x10u;
	ram.layer_b_scroll_x = 0xFFF0u;
	ram.layer_a_scroll_y = 0x120u;
	ram.layer_b_scroll_y = 0u;
	vector_clear_objects(&ignored16, &ignored16_2);
	vector_clear_sprites();
	old_scene_state = io_read8(scene_state);
	io_write8(scene_state, old_scene_state + 1u);
}

/* The scene after bonus 2: the music (A000), bonus 2's area 2 with the kind-A4 object, the absent
   players' places blanked. */
void post_bonus_2_scene_show(uint16_t scene_steps)
{
	uint16_t command = 0, ignored16 = 0, ignored16_3 = 0, layer_and_columns = 0, player_and_blank = 0, record_number = 0;
	uint8_t old_scene_state = 0;

	if (ram.layer_clear_pending != 0u)
		return;
	command = 0xA000u;
	vector_queue_sound_unless_attract(command);
	record_number = 0x1300u;
	scene_put_placement(scene_steps, record_number);
	io_write8(colour_bases_back_sprites_fixed, 0x3Fu);
	io_write8(colour_bases_layers_a_b, 0x36u);
	ram.map_scene = 0x8Bu;
	ram.map_area = 2u;
	vector_set_layer_modes();
	layer_and_columns = 0x26u;
	vector_draw_layer_strips(layer_and_columns, &ignored16, &ignored16_3);
	layer_and_columns = 0x126u;
	vector_draw_layer_strips(layer_and_columns, &ignored16, &ignored16_3);
	ram.shown_player = 0u;
	ram.shown_player_bit = 1u;
	do
	{
		if ((ram.players_present & ram.shown_player_bit) == 0u)
		{
			player_and_blank = ((uint32_t)ram.shown_player << 8) | 1u;
			blank_absent_player(player_and_blank);
		}
		ram.shown_player_bit = (uint32_t)ram.shown_player_bit << 1;
		ram.shown_player++;
	} while (ram.shown_player != 4u);
	io_write8(colour_bases_back_sprites_fixed, 0x13u);
	io_write8(colour_bases_layers_a_b, 0x2Cu);
	io_write16(scene_wait, 0x80u);
	old_scene_state = io_read8(scene_state);
	io_write8(scene_state, old_scene_state + 1u);
}

/* The scene after bonus 2: waits 128 frames and lets the layers move. */
void post_bonus_2_scene_wait(void)
{
	uint8_t old_scene_state = 0;
	uint16_t pan_wait = 0;

	pan_wait = io_read16(scene_wait);
	io_write16(scene_wait, pan_wait - 1u);
	if (pan_wait == 1u)
	{
		ram.layer_a_offset_y = 0u;
		ram.layer_rows_on = 1u;
		ram.layer_a_edges_on = 1u;
		ram.draw_all_layer_edges = 1u;
		old_scene_state = io_read8(scene_state);
		io_write8(scene_state, old_scene_state + 1u);
	}
}

/* The scene after bonus 2: the two layers part as the view moves, the kind-A4 object going with it. */
void post_bonus_2_scene_pan(void)
{
	uint32_t carry = 0;
	uint16_t layer_a_scroll_y_low = 0, layer_b_scroll_y_low = 0;
	uint8_t old_scene_state = 0;
	uint32_t layer_b_scroll_y_halfword = 0;

	layer_a_scroll_y_low = ACROSS16(ram.layer_a_scroll_y, 1);
	carry = (uint16_t)(layer_a_scroll_y_low - 0x80u) < layer_a_scroll_y_low;
	ACROSS16(ram.layer_a_scroll_y, 1) = layer_a_scroll_y_low - 0x80u;
	ram.layer_a_scroll_y = (ram.layer_a_scroll_y & 0xFFu) | (((uint16_t)((uint32_t)(uint8_t)(((uint16_t)(int8_t)0xFFu >> 8) + (uint8_t)(ram.layer_a_scroll_y >> 8u) + carry) << 8) >> 8 & 0xFFu) << 8u);
	layer_b_scroll_y_low = (((uint32_t)(ram.layer_b_scroll_y & 0xFFu) << 8u) | ram.layer_b_scroll_y_fraction);
	carry = (uint16_t)(layer_b_scroll_y_low + 0x40u) < layer_b_scroll_y_low;
	layer_b_scroll_y_halfword = layer_b_scroll_y_low + 0x40u;
	ram.layer_b_scroll_y = (ram.layer_b_scroll_y & 0xFF00u) | ((layer_b_scroll_y_halfword >> 8u) & 0xFFu);
	ram.layer_b_scroll_y_fraction = (uint8_t)layer_b_scroll_y_halfword;
	ram.layer_b_scroll_y = (ram.layer_b_scroll_y & 0xFFu) | (((uint16_t)((uint32_t)(uint8_t)(0u + (uint8_t)(ram.layer_b_scroll_y >> 8u) + carry) << 8) >> 8 & 0xFFu) << 8u);
	OBJECT_NUMBER(8)->y_speed = -0x80;
	if ((int16_t)ram.layer_b_scroll_y >= 0x20)
	{
		OBJECT_NUMBER(8)->y_speed = 0;
		io_write16(scene_wait, 0x60u);
		old_scene_state = io_read8(scene_state);
		io_write8(scene_state, old_scene_state + 1u);
	}
}

/* The scene after bonus 2: after 96 frames, it is over. */
void post_bonus_2_scene_finish(void)
{
	uint16_t finish_wait = 0;

	finish_wait = io_read16(scene_wait);
	io_write16(scene_wait, finish_wait - 1u);
	if (finish_wait == 1u)
		ram.scene_running = 0u;
}
