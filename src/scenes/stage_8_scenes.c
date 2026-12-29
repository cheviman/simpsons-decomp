/**
 *    Name:        scenes/stage_8_scenes.c
 *    Description: stage 8's opening and the scene after its last boss
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Stage 8's opening: stops the sound, loads its colours and clears the screen. */
void stage_8_start_set_up(uint16_t controls_port)
{
	uint16_t command = 0, ignored16 = 0, ignored16_2 = 0, job = 0, request = 0, scroll_x = 0, scroll_y = 0;
	uint8_t old_scene_state = 0;

	job = 0u;
	vector_queue_job(job);
	command = 0u;
	vector_queue_sound_always(command);
	ram.palette_request_kind = 1u;
	request = 0xE91u;
	vector_palette_request(controls_port, request);
	scroll_x = 0xFFF0u;
	vector_set_scroll_x(scroll_x);
	scroll_y = 0u;
	ram.layer_b_scroll_x = 0u;
	vector_set_scroll_y(scroll_y);
	ram.layer_b_scroll_y = 0x100u;
	ram.layer_b_edges_on = 1u;
	ram.layer_rows_on = 1u;
	vector_clear_objects(&ignored16, &ignored16_2);
	vector_clear_sprites();
	old_scene_state = io_read8(scene_state);
	io_write8(scene_state, old_scene_state + 1u);
}

/* Stage 8's opening: the power plant's area 0, the kind-A4 objects, the kind-13 object and the players
   who played, then the music (9600). */
void stage_8_start_show(void)
{
	uint16_t command = 0, default_object = 0, ignored16 = 0, ignored16_2 = 0, layer_and_columns = 0, record_number = 0, rider_record = 0;
	struct object *object = NULL;
	uint8_t riders_left = 0, old_scene_state = 0;

	if (ram.layer_clear_pending != 0u)
		return;
	io_write8(colour_bases_back_sprites_fixed, 0x3Fu);
	io_write8(colour_bases_layers_a_b, 0x36u);
	ram.map_scene = 0x8Du;
	ram.map_area = 0u;
	vector_set_layer_modes();
	layer_and_columns = 0x26u;
	vector_draw_layer_strips(layer_and_columns, &ignored16, &ignored16_2);
	layer_and_columns = 0x126u;
	vector_draw_layer_strips(layer_and_columns, &default_object, &ignored16_2);
	io_write8(colour_bases_back_sprites_fixed, 0x13u);
	io_write8(colour_bases_layers_a_b, 0x2Cu);
	record_number = 0x2E26u;
	scene_put_placement(default_object, record_number);
	record_number = 0x2F26u;
	scene_put_placement(default_object, record_number);
	record_number = 0x3026u;
	object = scene_put_placement(default_object, record_number);
	object->flags |= 8u;
	object->shadow_player = 1u;
	record_number = 0x3126u;
	scene_put_placement(default_object, record_number);
	rider_record = 0x3226u;
	object = scene_put_placement(default_object, rider_record);
	object->attributes = 0x10u;
	ram.scene_riders_left = 4u;
	ram.rider_bits = ram.players_present;
	ram.rider_kind = 0x2Au;
	do
	{
		if ((ram.rider_bits & 1u) != 0u)
		{
			rider_record = (rider_record & 0xFFu) | ((uint32_t)ram.rider_kind << 8);
			object = scene_put_placement(default_object, rider_record);
			object->flags |= 8u;
			object->action = ram.scene_riders_left * 0x10u + 0x10u;
		}
		ram.rider_bits = ram.rider_bits >> 1;
		ram.rider_kind++;
		riders_left = ram.scene_riders_left;
		ram.scene_riders_left = riders_left - 1u;
	} while (riders_left != 1u);
	command = 0x9600u;
	vector_queue_sound(command);
	io_write16(scene_layer_b_speed, 0x400u);
	old_scene_state = io_read8(scene_state);
	io_write8(scene_state, old_scene_state + 1u);
}

/* Stage 8's opening: the view goes down, slowing, the players with it; at the bottom one of the kind-A4
   objects turns into the kind-9C character and jumps out. */
void stage_8_start_descend(void)
{
	uint32_t carry = 0;
	uint16_t descent_speed = 0, scroll_y_low = 0;
	struct object *object = NULL;
	uint8_t old_scene_state = 0, objects_left = 0;
	uint16_t old_descent_speed = 0, descent_step = 0, object_speed = 0;
	uint32_t layer_b_scroll_y_halfword = 0;

	stage_8_start_run_players();
	old_descent_speed = io_read16(scene_layer_b_speed);
	descent_speed = old_descent_speed - 9u;
	if ((int16_t)descent_speed <= 9)
		descent_speed = 9u;
	io_write16(scene_layer_b_speed, descent_speed);
	scroll_y_low = (((uint32_t)(ram.layer_b_scroll_y & 0xFFu) << 8u) | ram.layer_b_scroll_y_fraction);
	descent_step = io_read16(scene_layer_b_speed);
	carry = scroll_y_low < descent_step;
	layer_b_scroll_y_halfword = scroll_y_low - descent_step;
	ram.layer_b_scroll_y = (ram.layer_b_scroll_y & 0xFF00u) | ((layer_b_scroll_y_halfword >> 8u) & 0xFFu);
	ram.layer_b_scroll_y_fraction = (uint8_t)layer_b_scroll_y_halfword;
	ram.layer_b_scroll_y = (ram.layer_b_scroll_y & 0xFFu) | (((uint16_t)((uint32_t)(uint8_t)(((uint16_t)((uint32_t)(uint8_t)(ram.layer_b_scroll_y >> 8u) << 8) >> 8) - carry) << 8) >> 8 & 0xFFu) << 8u);
	if ((int16_t)ram.layer_b_scroll_y <= 0x20)
	{
		OBJECT_NUMBER(26)->kind = 0x9Cu;
		OBJECT_NUMBER(26)->animation = 0x83u;
		OBJECT_NUMBER(26)->x_speed = 0x300;
		OBJECT_NUMBER(26)->z_speed = 0x200;
		io_write16(scene_wait, 0x80u);
		ram.layer_b_scroll_y = 0x20u;
		ram.layer_b_scroll_y_fraction = 0u;
		old_scene_state = io_read8(scene_state);
		io_write8(scene_state, old_scene_state + 1u);
	}
	object = OBJECT_NUMBER(26);
	ram.scene_objects_left = 4u;
	do
	{
		object_speed = io_read16(scene_layer_b_speed);
		object->z_speed = 0u - object_speed;
		object = AFTER(object, 1);
		objects_left = ram.scene_objects_left;
		ram.scene_objects_left = objects_left - 1u;
	} while (objects_left != 1u);
}

/* Stage 8's opening: the descent is over. */
void stage_8_start_stop(void)
{
	uint8_t stop_speed = 0, stop_speed_high = 0;
	struct object *object = NULL;
	uint8_t objects_left = 0, old_scene_state = 0;

	object = OBJECT_NUMBER(27);
	ram.scene_objects_left = 3u;
	stop_speed = 0u;
	stop_speed_high = 0u;
	do
	{
		object->z_speed = (uint32_t)stop_speed_high << 8;
		object = AFTER(object, 1);
		objects_left = ram.scene_objects_left;
		ram.scene_objects_left = objects_left - 1u;
	} while (objects_left != 1u);
	stage_8_start_run_players();
	old_scene_state = io_read8(scene_state);
	io_write8(scene_state, old_scene_state + 1u);
}

/* Stage 8's opening: the kind-9C character lands (sound 6000) and runs. */
void stage_8_start_landing(void)
{
	uint16_t command = 0;
	struct object *object = NULL;
	uint8_t old_scene_state = 0;
	uint16_t z = 0;

	object = OBJECT_NUMBER(26);
	vector_apply_gravity(object);
	z = object->z;
	if ((int16_t)z > 0x38)
		return;
	object->animation = 0x81u;
	object->z_speed = 0;
	command = 0x6000u;
	vector_queue_sound(command);
	OBJECT_NUMBER(30)->flags = 0u;
	object->animation = 0x81u;
	old_scene_state = io_read8(scene_state);
	io_write8(scene_state, old_scene_state + 1u);
}

/* Stage 8's opening: the kind-9C character runs off the screen. */
void stage_8_start_run_off(void)
{
	struct object *object = NULL;
	uint8_t old_scene_state = 0;

	stage_8_start_run_players();
	object = OBJECT_NUMBER(26);
	if ((int16_t)OBJECT_NUMBER(26)->x >= 0x150)
	{
		io_write16(scene_wait, 0x80u);
		object->flags = 0u;
		old_scene_state = io_read8(scene_state);
		io_write8(scene_state, old_scene_state + 1u);
	}
}

/* Stage 8's opening: runs the players for the last 128 frames, then ends the scene (no scenario reaches
   its end here). */
void stage_8_start_wait_end(void)
{
	uint16_t end_wait = 0;

	end_wait = io_read16(scene_wait);
	io_write16(scene_wait, end_wait - 1u);
	if (end_wait != 1u)
	{
		stage_8_start_run_players();
		return;
	}
	stage_8_start_finish();
}

/* Stage 8's opening is over: the scene's variables, the sound and the objects cleared. */
void stage_8_start_finish(void)
{
	uint16_t clear_from = 0, clear_to = 0, command = 0, count = 0, ignored16 = 0, ignored16_2 = 0;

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
	command = 0u;
	vector_queue_sound(command);
	vector_clear_objects(&ignored16, &ignored16_2);
	ram.scene_running = 0u;
}

/* Stage 8's opening: runs the players' objects by their state. */
void stage_8_start_run_players(void)
{
	struct object *object = NULL;
	uint8_t players_to_run = 0;
	uint8_t state = 0, players_left = 0;

	players_to_run = 4u;
	object = OBJECT_NUMBER(22);
	do
	{
		if ((int8_t)object->flags < 0)
		{
			state = object->state;
			switch ((int8_t)(uint8_t)((uint32_t)state << 1))
			{
			case 0:
				stage_8_start_player_ride(object);
				break;
			case 2:
				stage_8_start_player_drop(object);
				break;
			case 4:
				stage_8_start_player_look(object);
				break;
			case 6:
				stage_8_start_player_turn(object);
				break;
			case 8:
				stage_8_start_player_run(object);
				break;
			case 10:
				stage_8_start_player_gone(object);
				break;
			}
		}
		object = AFTER(object, 1);
		players_left = players_to_run;
		players_to_run = players_left - 1u;
	} while (players_left != 1u);
}

/* Stage 8's opening: a player comes down with the view. */
void stage_8_start_player_ride(struct object *object)
{
	uint8_t state = 0;
	uint16_t z = 0, descent_speed = 0;

	z = object->z;
	if ((int16_t)z > 0xBF)
	{
		descent_speed = io_read16(scene_layer_b_speed);
		object->z_speed = 0u - descent_speed;
		return;
	}
	object->animation = 0x97u;
	object->z_speed = 0;
	state = object->state;
	object->state = state + 1u;
}

/* Stage 8's opening: a player drops to the floor and says something. */
void stage_8_start_player_drop(struct object *object)
{
	uint16_t command = 0;
	uint8_t kind = 0, state = 0;
	uint16_t z = 0, landing_shout = 0;

	vector_apply_gravity(object);
	z = object->z;
	if ((int16_t)z > 0x38)
		return;
	object->animation = 0xD4u;
	object->z_speed = 0;
	kind = object->kind;
	landing_shout = kind + 0x3F24u;
	command = landing_shout;
	vector_queue_sound(command);
	state = object->state;
	object->state = state + 1u;
}

/* Stage 8's opening: a player looks around. */
void stage_8_start_player_look(struct object *object)
{
	uint8_t frame = 0, state = 0;

	frame = object->frame;
	if (frame == 3u)
	{
		object->animation = 0xDFu;
		object->action_step = 0x60u;
		state = object->state;
		object->state = state + 1u;
	}
}

/* Stage 8's opening: a player turns after 96 frames. */
void stage_8_start_player_turn(struct object *object)
{
	uint8_t action_step = 0, state = 0;

	action_step = object->action_step;
	object->action_step = action_step - 1u;
	if (action_step == 1u)
	{
		object->animation = 0xDCu;
		state = object->state;
		object->state = state + 1u;
	}
}

/* Stage 8's opening: a player runs off to the right (no scenario reaches it). */
void stage_8_start_player_run(struct object *object)
{
	uint8_t animation_flags = 0, state = 0;

	animation_flags = object->animation_flags;
	if ((animation_flags & 1u) != 0u)
	{
		object->animation = 0x81u;
		object->x_speed = 0x300;
		object->attributes = 0u;
		state = object->state;
		object->state = state + 1u;
	}
}

/* Stage 8's opening: a player past the right edge is gone (no scenario reaches it). */
void stage_8_start_player_gone(struct object *object)
{
	uint16_t player_x = 0;

	player_x = object->x;
	if ((int16_t)player_x >= 0x150)
		object->flags = 0u;
}

/* The scene after stage 8's last boss: stops the sound, clears the tiles, loads its colours and clears
   the screen. */
void stage_8_end_set_up(void)
{
	uint16_t clear_from = 0, clear_to = 0, command = 0, count = 0, ignored16 = 0, ignored16_2 = 0, job = 0, request = 0, scroll_x = 0, scroll_y = 0;
	uint8_t old_scene_state = 0;

	job = 0u;
	vector_queue_job(job);
	command = 0u;
	vector_queue_sound_always(command);
	clear_from = palette_jobs;
	clear_to = 0x3C01u;
	io_write8(palette_jobs, 0u);
	count = 0x1FFu;
	while (count != 0u)
	{
		mem_write8(clear_to, mem_read8(clear_from));
		clear_from++;
		clear_to++;
		count--;
	}
	ram.palette_request_kind = 1u;
	request = 0xE8Fu;
	vector_palette_request(count, request);
	scroll_x = 0xFFF0u;
	vector_set_scroll_x(scroll_x);
	scroll_y = 0u;
	vector_set_scroll_y(scroll_y);
	vector_clear_objects(&ignored16, &ignored16_2);
	vector_clear_sprites();
	old_scene_state = io_read8(scene_state);
	io_write8(scene_state, old_scene_state + 1u);
}

/* The scene after stage 8's last boss: the power plant's area 2 with the kind-13 object and the music
   (9600). */
void stage_8_end_show(void)
{
	uint16_t command = 0, default_object = 0, ignored16 = 0, ignored16_2 = 0, layer_and_columns = 0, record_number = 0;
	struct object *object = NULL;
	uint8_t old_scene_state = 0;

	if (ram.layer_clear_pending != 0u)
		return;
	io_write8(colour_bases_back_sprites_fixed, 0x3Fu);
	io_write8(colour_bases_layers_a_b, 0x36u);
	ram.map_scene = 0x8Du;
	ram.map_area = 2u;
	vector_set_layer_modes();
	layer_and_columns = 0x26u;
	vector_draw_layer_strips(layer_and_columns, &ignored16, &ignored16_2);
	layer_and_columns = 0x126u;
	vector_draw_layer_strips(layer_and_columns, &default_object, &ignored16_2);
	record_number = 0x2326u;
	object = scene_put_placement(default_object, record_number);
	object->attributes = 0x10u;
	io_write8(colour_bases_back_sprites_fixed, 0x13u);
	io_write8(colour_bases_layers_a_b, 0x2Cu);
	command = 0x9600u;
	vector_queue_sound(command);
	io_write16(scene_wait, 0x30u);
	old_scene_state = io_read8(scene_state);
	io_write8(scene_state, old_scene_state + 1u);
}

/* The scene after stage 8's last boss: holds the kind-13 object's picture. */
void stage_8_end_hold(void)
{
	uint8_t old_scene_state = 0;
	uint16_t hold_wait = 0;

	OBJECT_NUMBER(8)->animation_flags |= 0x40u;
	hold_wait = io_read16(scene_wait);
	io_write16(scene_wait, hold_wait - 1u);
	if (hold_wait == 1u)
	{
		io_write16(scene_wait, 0x60u);
		old_scene_state = io_read8(scene_state);
		io_write8(scene_state, old_scene_state + 1u);
	}
}

/* The scene after stage 8's last boss: moves layer B and clears the objects. */
void stage_8_end_switch_view(void)
{
	uint16_t ignored16 = 0, ignored16_2 = 0, layer_and_columns = 0;
	uint8_t old_scene_state = 0;

	io_write8(colour_bases_back_sprites_fixed, 0x3Fu);
	io_write8(colour_bases_layers_a_b, 0x36u);
	ram.layer_b_scroll_x = 0x120u;
	ram.layer_b_last_scroll_x = 0x120u;
	ram.layer_b_offset_x = 0u;
	layer_and_columns = 0x126u;
	vector_draw_layer_strips(layer_and_columns, &ignored16, &ignored16_2);
	vector_clear_objects(&ignored16, &ignored16_2);
	io_write16(scene_wait, 0x60u);
	clear_child_objects();
	old_scene_state = io_read8(scene_state);
	io_write8(scene_state, old_scene_state + 1u);
}

/* The scene after stage 8's last boss: back to the scene, the kind-13 objects in it. */
void stage_8_end_show_kind_13(void)
{
	uint16_t default_object = 0, ignored16 = 0, ignored16_2 = 0, layer_and_columns = 0, record_number = 0;
	uint8_t old_scene_state = 0;
	uint16_t view_wait = 0;

	io_write8(colour_bases_back_sprites_fixed, 0x13u);
	io_write8(colour_bases_layers_a_b, 0x2Cu);
	view_wait = io_read16(scene_wait);
	io_write16(scene_wait, view_wait - 1u);
	if (view_wait != 1u)
		return;
	io_write8(colour_bases_back_sprites_fixed, 0x3Fu);
	io_write8(colour_bases_layers_a_b, 0x36u);
	ram.layer_b_scroll_x = 0xFFF0u;
	ram.layer_b_last_scroll_x = 0xFFF0u;
	ram.layer_b_offset_x = 0u;
	layer_and_columns = 0x126u;
	vector_draw_layer_strips(layer_and_columns, &ignored16, &ignored16_2);
	vector_clear_objects(&default_object, &ignored16_2);
	record_number = 0x2426u;
	scene_put_placement(default_object, record_number);
	record_number = 0x2526u;
	scene_put_placement(default_object, record_number);
	record_number = 0x2626u;
	scene_put_placement(default_object, record_number);
	io_write16(scene_wait, 0x100u);
	old_scene_state = io_read8(scene_state);
	io_write8(scene_state, old_scene_state + 1u);
}

/* The scene after stage 8's last boss: back where the fight ended, Maggie, Mr. Burns and the family: one
   player who played picked at random to get Maggie, the others walking in. */
void stage_8_end_reunion(uint16_t controls_port)
{
	uint8_t bit = 0, blink_flags = 0, count = 0, present = 0, scroll_x_high = 0, scroll_x_low = 0, scroll_y_high = 0, scroll_y_low = 0, shifts = 0, stop_offset_high = 0, stop_offset_low = 0;
	uint16_t command = 0, ignored16 = 0, ignored16_2 = 0, layer_and_columns = 0, request = 0;
	struct object *object = NULL;
	uint8_t picked = 0, picked_number = 0, players_left = 0, picked_bit = 0, discarded_read = 0, old_picked_bits = 0, extras_left = 0, old_scene_state = 0;
	uint16_t reunion_wait = 0, saved_scroll_x = 0, saved_scroll_y = 0, walker_spot_x = 0, walker_x = 0, walker_spot_y = 0, walker_y = 0, old_walker_x = 0, next_walker_x = 0, old_stop_offset = 0, walker_stop_offset = 0, taker_spot_x = 0, taker_x = 0, taker_spot_y = 0, taker_y = 0, stander_spot_x = 0, stander_x = 0, stander_spot_y = 0, stander_y = 0, old_stander_x = 0, next_stander_x = 0, extra_spot_x = 0, extra_x = 0, extra_spot_y = 0, extra_y = 0, old_extra_x = 0, next_extra_x = 0, old_extra_offset = 0, extra_stop_offset = 0, slow_spot_x = 0, slow_extra_x = 0, slow_spot_y = 0, slow_extra_y = 0, old_slow_offset = 0, slow_stop_offset = 0, maggie_spot_x = 0, maggie_x = 0, maggie_spot_y = 0, maggie_y = 0, spot_x = 0, spot_y = 0;
	uint32_t kind_halfword = 0, kind_halfword_2 = 0, kind_halfword_3 = 0, kind_halfword_4 = 0;

	io_write8(colour_bases_back_sprites_fixed, 0x13u);
	io_write8(colour_bases_layers_a_b, 0x2Cu);
	reunion_wait = io_read16(scene_wait);
	io_write16(scene_wait, reunion_wait - 1u);
	if (reunion_wait != 1u)
	{
		blink_flags = 0u;
		if ((ram.frame_count & 0x20u) != 0u)
			blink_flags = 0x80u;
		OBJECT_NUMBER(9)->flags = blink_flags;
		OBJECT_NUMBER(9)->animation_flags = blink_flags;
		if ((ram.frame_count & 0x1Fu) == 0u)
		{
			command = 0x4500u;
			vector_queue_sound(command);
		}
		return;
	}
	clear_child_objects();
	saved_scroll_x = io_read16(reunion_camera_x);
	scroll_x_high = (uint8_t)(saved_scroll_x >> 8);
	scroll_x_low = (uint8_t)saved_scroll_x;
	ram.layer_a_scroll_x = ((uint32_t)scroll_x_high << 8) | scroll_x_low;
	ram.layer_b_scroll_x = ((uint32_t)scroll_x_high << 8) | scroll_x_low;
	saved_scroll_y = io_read16(reunion_camera_y);
	scroll_y_high = (uint8_t)(saved_scroll_y >> 8);
	scroll_y_low = (uint8_t)saved_scroll_y;
	ram.layer_a_scroll_y = ((uint32_t)scroll_y_high << 8) | scroll_y_low;
	ram.layer_b_scroll_y = ((uint32_t)scroll_y_high << 8) | scroll_y_low;
	ram.palette_request_kind = 1u;
	request = 0x880u;
	controls_port = vector_palette_request(controls_port, request);
	ram.palette_request_kind = 1u;
	request = 0xF8Eu;
	vector_palette_request(controls_port, request);
	io_write8(colour_bases_back_sprites_fixed, 0x3Fu);
	io_write8(colour_bases_layers_a_b, 0x36u);
	ram.map_scene = 0x8Du;
	ram.map_area = 1u;
	vector_set_layer_modes();
	layer_and_columns = 0x2Cu;
	vector_draw_layer_strips(layer_and_columns, &ignored16, &ignored16_2);
	vector_clear_layer_b();
	io_write8(colour_bases_back_sprites_fixed, 0x13u);
	io_write8(colour_bases_layers_a_b, 0x2Cu);
	picked = io_read8(maggie_rescuer);
	picked_number = (((picked >> 1) >> 1) >> 1) >> 1;
	shifts = picked_number;
	if (picked_number != 0u)
	{
		bit = 1u;
		while (shifts != 0u)
		{
			bit = (uint32_t)bit << 1;
			shifts--;
		}
		io_write8(maggie_rescuer, bit);
	}
	else
	{
		present = ram.players_present;
		ram.reunion_player = 1u;
		count = 4u;
		do
		{
			if ((present & ram.reunion_player) != 0u)
				break;
			ram.reunion_player = (uint32_t)ram.reunion_player << 1;
			players_left = count;
			count = players_left - 1u;
		} while (players_left != 1u);
		io_write8(maggie_rescuer, present & ram.reunion_player);
	}
	ram.reunion_player = 0u;
	ram.reunion_player_bits = ram.players_present;
	ram.reunion_standing_x = 0x60u;
	ram.reunion_walker_x = 0xFE80u;
	ram.reunion_walker_stop_offset = 0xFFE0u;
	object = OBJECT_NUMBER(22);
	do
	{
		if ((ram.reunion_player_bits & 1u) == 0u)
		{
			object->flags = 0x80u;
			kind_halfword = ((uint32_t)ram.reunion_player << 8) | 0x80u;
			object->kind = (uint8_t)(kind_halfword >> 8u);
			object->animation = (uint8_t)kind_halfword;
			walker_spot_x = io_read16(reunion_spot_x);
			walker_x = walker_spot_x + ram.reunion_walker_x;
			object->x = walker_x;
			walker_spot_y = io_read16(reunion_spot_y);
			walker_y = walker_spot_y - 0x10u;
			object->y = walker_y;
			old_walker_x = ram.reunion_walker_x;
			next_walker_x = old_walker_x - 0x20u;
			ram.reunion_walker_x = next_walker_x;
			old_stop_offset = ram.reunion_walker_stop_offset;
			walker_stop_offset = old_stop_offset + 0x20u;
			stop_offset_high = (uint8_t)(walker_stop_offset >> 8);
			stop_offset_low = (uint8_t)walker_stop_offset;
			ram.reunion_walker_stop_offset = ((uint32_t)stop_offset_high << 8) | stop_offset_low;
			object->stage_8_end.stop_offset = ((uint32_t)stop_offset_high << 8) | stop_offset_low;
			object->type = -0xC;
			object->state = 1u;
		}
		else
		{
			picked_bit = io_read8(maggie_rescuer);
			if ((picked_bit & 1u) != 0u)
			{
				discarded_read = io_read8(maggie_rescuer);
				io_write8(maggie_rescuer, 0u);
				object->flags = 0x80u;
				kind_halfword_2 = ((uint32_t)ram.reunion_player << 8) | 0x80u;
				object->kind = (uint8_t)(kind_halfword_2 >> 8u);
				object->animation = (uint8_t)kind_halfword_2;
				taker_spot_x = io_read16(reunion_spot_x);
				taker_x = taker_spot_x + 0x70u;
				object->x = taker_x;
				taker_spot_y = io_read16(reunion_spot_y);
				taker_y = taker_spot_y - 0xEu;
				object->y = taker_y;
				object->attributes = 0x40u;
				object->type = -0xC;
				object->state = 2u;
			}
			else
			{
				object->flags = 0x80u;
				kind_halfword_3 = ((uint32_t)ram.reunion_player << 8) | 0x9Eu;
				object->kind = (uint8_t)(kind_halfword_3 >> 8u);
				object->animation = (uint8_t)kind_halfword_3;
				stander_spot_x = io_read16(reunion_spot_x);
				stander_x = stander_spot_x + ram.reunion_standing_x;
				object->x = stander_x;
				stander_spot_y = io_read16(reunion_spot_y);
				stander_y = stander_spot_y + 0x10u;
				object->y = stander_y;
				old_stander_x = ram.reunion_standing_x;
				next_stander_x = old_stander_x - 0x20u;
				ram.reunion_standing_x = next_stander_x;
				object->attributes = 0x40u;
				object->type = -0xC;
				object->state = 0u;
			}
		}
		object->stage_8_end.actor_player = ram.reunion_player;
		object = AFTER(object, 1);
		old_picked_bits = io_read8(maggie_rescuer);
		io_write8(maggie_rescuer, old_picked_bits >> 1);
		ram.reunion_player_bits = ram.reunion_player_bits >> 1;
		ram.reunion_player++;
	} while (ram.reunion_player != 4u);
	if ((ram.players_present & 0xFu) == 0xFu)
	{
		ram.reunion_player = 0x81u;
		ram.reunion_player_bits = 2u;
		ram.reunion_walker_stop_offset = 0u;
		ram.reunion_walker_x = 0xFE80u;
		do
		{
			object->flags = 0x80u;
			kind_halfword_4 = 0xC900u | ram.reunion_player;
			object->kind = (uint8_t)(kind_halfword_4 >> 8u);
			object->animation = (uint8_t)kind_halfword_4;
			ram.reunion_player++;
			ram.reunion_player++;
			extra_spot_x = io_read16(reunion_spot_x);
			extra_x = extra_spot_x + ram.reunion_walker_x;
			object->x = extra_x;
			extra_spot_y = io_read16(reunion_spot_y);
			extra_y = extra_spot_y + 0x10u;
			object->y = extra_y;
			old_extra_x = ram.reunion_walker_x;
			next_extra_x = old_extra_x - 0x20u;
			ram.reunion_walker_x = next_extra_x;
			old_extra_offset = ram.reunion_walker_stop_offset;
			extra_stop_offset = old_extra_offset + 0x20u;
			stop_offset_high = (uint8_t)(extra_stop_offset >> 8);
			stop_offset_low = (uint8_t)extra_stop_offset;
			ram.reunion_walker_stop_offset = ((uint32_t)stop_offset_high << 8) | stop_offset_low;
			object->stage_8_end.stop_offset = ((uint32_t)stop_offset_high << 8) | stop_offset_low;
			object->type = -0xC;
			object->state = 3u;
			object = AFTER(object, 1);
			extras_left = ram.reunion_player_bits;
			ram.reunion_player_bits = extras_left - 1u;
		} while (extras_left != 1u);
		object->flags = 0x80u;
		object->kind = 0xCAu;
		object->animation = 0x81u;
		slow_spot_x = io_read16(reunion_spot_x);
		slow_extra_x = slow_spot_x - 0x180u;
		object->x = slow_extra_x;
		slow_spot_y = io_read16(reunion_spot_y);
		slow_extra_y = slow_spot_y + 0x10u;
		object->y = slow_extra_y;
		old_slow_offset = ram.reunion_walker_stop_offset;
		slow_stop_offset = old_slow_offset + 0x20u;
		object->stage_8_end.stop_offset = slow_stop_offset;
		object->type = -0xC;
		object->state = 4u;
	}
	OBJECT_NUMBER(29)->flags = 0x80u;
	OBJECT_NUMBER(29)->kind = 0x11u;
	OBJECT_NUMBER(29)->animation = 0x86u;
	OBJECT_NUMBER(29)->attributes = 0x40u;
	maggie_spot_x = io_read16(reunion_spot_x);
	maggie_x = maggie_spot_x + 0x60u;
	OBJECT_NUMBER(29)->x = maggie_x;
	maggie_spot_y = io_read16(reunion_spot_y);
	maggie_y = maggie_spot_y - 0x10u;
	OBJECT_NUMBER(29)->y = maggie_y;
	OBJECT_NUMBER(29)->type = -0xC;
	OBJECT_NUMBER(30)->flags = 0x80u;
	OBJECT_NUMBER(30)->kind = 0xD3u;
	OBJECT_NUMBER(30)->animation = 0x83u;
	OBJECT_NUMBER(30)->attributes = 0x40u;
	spot_x = io_read16(reunion_spot_x);
	OBJECT_NUMBER(30)->x = spot_x;
	spot_y = io_read16(reunion_spot_y);
	OBJECT_NUMBER(30)->y = spot_y;
	OBJECT_NUMBER(30)->type = -0xC;
	io_write16(scene_wait, 0x1C0u);
	old_scene_state = io_read8(scene_state);
	io_write8(scene_state, old_scene_state + 1u);
}

/* The scene after stage 8's last boss: runs each actor by its state; when the time is up, moves to the
   power plant's area 3 with its music (8B00). */
void stage_8_end_run_family(uint16_t palette_job)
{
	uint16_t command = 0, ignored16 = 0, ignored16_2 = 0, layer_and_columns = 0, record_number = 0, request = 0, scroll_x = 0, scroll_y = 0, u = 0, x = 0;
	struct object *object = NULL;
	uint8_t actors_to_run = 0;
	uint8_t state = 0, actors_left = 0, old_scene_state = 0;
	uint16_t family_wait = 0;

	family_wait = io_read16(scene_wait);
	io_write16(scene_wait, family_wait - 1u);
	if (family_wait != 1u)
	{
		object = OBJECT_NUMBER(22);
		actors_to_run = 7u;
		do
		{
			state = object->state;
			switch ((int8_t)(uint8_t)((uint32_t)state << 1))
			{
			case 0:
				stage_8_end_actor_rest();
				break;
			case 2:
				stage_8_end_walker(object);
				break;
			case 4:
				stage_8_end_maggie_taker(object);
				break;
			case 6:
				stage_8_end_extra(object);
				break;
			case 8:
				stage_8_end_slow_extra(object);
				break;
			}
			object = AFTER(object, 1);
			actors_left = actors_to_run;
			actors_to_run = actors_left - 1u;
		} while (actors_left != 1u);
		return;
	}
	io_write16(scene_wait, 0xC0u);
	vector_clear_list_1_objects();
	scroll_x = 0xFFF0u;
	vector_set_scroll_x(scroll_x);
	scroll_y = 0u;
	vector_set_scroll_y(scroll_y);
	ram.palette_request_kind = 1u;
	request = 0xE8Fu;
	vector_palette_request(palette_job, request);
	ram.map_scene = 0x8Du;
	ram.map_area = 3u;
	vector_set_layer_modes();
	io_write8(colour_bases_back_sprites_fixed, 0x3Fu);
	io_write8(colour_bases_layers_a_b, 0x36u);
	layer_and_columns = 0x26u;
	vector_draw_layer_strips(layer_and_columns, &ignored16, &ignored16_2);
	layer_and_columns = 0x126u;
	vector_draw_layer_strips(layer_and_columns, &ignored16, &ignored16_2);
	vector_clear_objects(&x, &u);
	record_number = 0x2726u;
	scene_put_placement(x, record_number);
	io_write16(scene_wait, 0x140u);
	ram.palette_request_kind = 2u;
	request = 0x39u;
	vector_palette_request(u, request);
	command = 0x8B00u;
	vector_queue_sound(command);
	io_write16(scene_wait, 0x140u);
	old_scene_state = io_read8(scene_state);
	io_write8(scene_state, old_scene_state + 1u);
}

/* The scene after stage 8's last boss: an actor that does nothing. */
void stage_8_end_actor_rest(void)
{
}

/* The scene after stage 8's last boss: a player walking in, by its step. */
void stage_8_end_walker(struct object *object)
{
	uint8_t action = 0;

	action = object->action;
	switch ((int8_t)(uint8_t)((uint32_t)action << 1))
	{
	case 0:
		stage_8_end_actor_start(object);
		return;
	case 2:
		stage_8_end_walker_go(object);
		return;
	case 4:
		stage_8_end_walker_arrive(object);
		return;
	case 6:
		stage_8_end_actor_done();
		return;
	}
}

/* The scene after stage 8's last boss: an actor's 32-frame wait. */
void stage_8_end_actor_start(struct object *object)
{
	uint8_t action = 0;

	object->stage_8_end.actor_wait = 0x20u;
	action = object->action;
	object->action = action + 1u;
}

/* The scene after stage 8's last boss: after the wait, the player runs in. */
void stage_8_end_walker_go(struct object *object)
{
	uint8_t actor_wait = 0, action = 0;

	actor_wait = object->stage_8_end.actor_wait;
	object->stage_8_end.actor_wait = actor_wait - 1u;
	if (actor_wait == 1u)
	{
		object->x_speed = 0x300;
		object->animation = 0x81u;
		action = object->action;
		object->action = action + 1u;
	}
}

/* The scene after stage 8's last boss: the player stops by Maggie with a shout. */
void stage_8_end_walker_arrive(struct object *object)
{
	uint16_t command = 0, distance = 0;
	uint8_t walker_player = 0, action = 0;
	uint16_t walker_x = 0, walker_offset = 0, spot_x = 0, past_spot = 0;

	walker_x = object->x;
	walker_offset = object->stage_8_end.stop_offset;
	spot_x = io_read16(reunion_spot_x);
	past_spot = walker_x + walker_offset - spot_x;
	distance = past_spot;
	if ((int16_t)past_spot < 0 || (int16_t)distance < 0x20)
		return;
	walker_player = object->stage_8_end.actor_player;
	command = walker_player + 0x3F08u;
	vector_queue_sound(command);
	object->x_speed = 0;
	object->animation = 0x9Eu;
	action = object->action;
	object->action = action + 1u;
}

/* The scene after stage 8's last boss: an actor that has finished. */
void stage_8_end_actor_done(void)
{
}

/* The scene after stage 8's last boss: an extra character walking in, by its step. */
void stage_8_end_extra(struct object *object)
{
	uint8_t action = 0;

	action = object->action;
	switch ((int8_t)(uint8_t)((uint32_t)action << 1))
	{
	case 0:
		stage_8_end_actor_start(object);
		return;
	case 2:
		stage_8_end_extra_go(object);
		return;
	case 4:
		stage_8_end_extra_arrive(object);
		return;
	case 6:
		stage_8_end_actor_done();
		return;
	}
}

/* The scene after stage 8's last boss: after the wait, the extra walks in. */
void stage_8_end_extra_go(struct object *object)
{
	uint8_t actor_wait = 0, action = 0;

	actor_wait = object->stage_8_end.actor_wait;
	object->stage_8_end.actor_wait = actor_wait - 1u;
	if (actor_wait == 1u)
	{
		object->x_speed = 0x200;
		action = object->action;
		object->action = action + 1u;
	}
}

/* The scene after stage 8's last boss: the extra stops by Maggie. */
void stage_8_end_extra_arrive(struct object *object)
{
	uint16_t distance = 0;
	uint8_t animation = 0, action = 0;
	uint16_t extra_x = 0, extra_offset = 0, spot_x = 0, past_spot = 0;

	extra_x = object->x;
	extra_offset = object->stage_8_end.stop_offset;
	spot_x = io_read16(reunion_spot_x);
	past_spot = extra_x + extra_offset - spot_x;
	distance = past_spot;
	if ((int16_t)past_spot >= 0 && (int16_t)distance >= 0x20)
	{
		object->x_speed = 0;
		animation = object->animation;
		object->animation = (uint16_t)((((uint16_t)((uint32_t)(uint8_t)(((uint16_t)((uint32_t)animation << 8) >> 8) - 1u) << 8) >> 8) | 0x80u) << 8) >> 8;
		action = object->action;
		object->action = action + 1u;
	}
}

/* The scene after stage 8's last boss: the slow extra walking in, by its step. */
void stage_8_end_slow_extra(struct object *object)
{
	uint8_t action = 0;

	action = object->action;
	switch ((int8_t)(uint8_t)((uint32_t)action << 1))
	{
	case 0:
		stage_8_end_actor_start(object);
		return;
	case 2:
		stage_8_end_slow_extra_go(object);
		return;
	case 4:
		stage_8_end_extra_arrive(object);
		return;
	case 6:
		stage_8_end_actor_done();
		return;
	}
}

/* The scene after stage 8's last boss: after the wait, the slow extra walks in. */
void stage_8_end_slow_extra_go(struct object *object)
{
	uint8_t actor_wait = 0, action = 0;

	actor_wait = object->stage_8_end.actor_wait;
	object->stage_8_end.actor_wait = actor_wait - 1u;
	if (actor_wait == 1u)
	{
		object->x_speed = 0x100;
		action = object->action;
		object->action = action + 1u;
	}
}

/* The scene after stage 8's last boss: the player picked to get Maggie, by its step. */
void stage_8_end_maggie_taker(struct object *object)
{
	uint8_t action = 0;

	action = object->action;
	switch ((int8_t)(uint8_t)((uint32_t)action << 1))
	{
	case 0:
		stage_8_end_taker_wait(object);
		return;
	case 2:
		stage_8_end_take_maggie(object);
		return;
	case 4:
		stage_8_end_holding_maggie(object);
		return;
	case 6:
		stage_8_end_taker_done();
		return;
	}
}

/* The scene after stage 8's last boss: the picked player waits 128 frames. */
void stage_8_end_taker_wait(struct object *object)
{
	uint8_t action = 0;

	object->stage_8_end.actor_wait = 0x80u;
	action = object->action;
	object->action = action + 1u;
}

/* The scene after stage 8's last boss: the picked player takes Maggie. */
void stage_8_end_take_maggie(struct object *object)
{
	uint16_t command = 0;
	uint8_t actor_wait = 0, action = 0;

	actor_wait = object->stage_8_end.actor_wait;
	object->stage_8_end.actor_wait = actor_wait - 1u;
	if (actor_wait == 1u)
	{
		object->animation = 0xAEu;
		action = object->action;
		object->action = action + 1u;
	}
	if ((ram.frame_count & 0x1Fu) == 0u)
	{
		command = 0x4500u;
		vector_queue_sound(command);
	}
}

/* The scene after stage 8's last boss: Maggie is in the player's arms (with two voices when all four
   played). */
void stage_8_end_holding_maggie(struct object *object)
{
	uint16_t command = 0;
	uint8_t animation_flags = 0, action = 0;

	animation_flags = object->animation_flags;
	if ((animation_flags & 1u) == 0u)
		return;
	if (ram.players_present == 0xFu)
	{
		command = 0x3F09u;
		vector_queue_sound(command);
		command = 0x3F0Au;
		vector_queue_sound(command);
	}
	OBJECT_NUMBER(29)->flags = 0u;
	action = object->action;
	object->action = action + 1u;
}

/* The scene after stage 8's last boss: the picked player has finished. */
void stage_8_end_taker_done(void)
{
}

/* The scene after stage 8's last boss: waits in area 3, then it is over. */
void stage_8_end_finish(void)
{
	uint16_t command = 0, ignored16 = 0, ignored16_2 = 0;
	uint16_t finish_wait = 0;

	io_write8(colour_bases_back_sprites_fixed, 0x13u);
	io_write8(colour_bases_layers_a_b, 0x2Cu);
	finish_wait = io_read16(scene_wait);
	io_write16(scene_wait, finish_wait - 1u);
	if (finish_wait == 1u)
	{
		vector_clear_objects(&ignored16, &ignored16_2);
		ram.scene_running = 0u;
		return;
	}
	if ((ram.frame_count & 0x1Fu) == 0u)
	{
		command = 0x4500u;
		vector_queue_sound(command);
	}
}

/* Unused: would blink an object by the frame and play a sound (4500) every 32 frames. */
void unused_stage_8_end_blink(void)
{
	uint16_t command = 0;

	OBJECT_NUMBER(9)->flags = ((((uint8_t)ram.frame_count & 0x10u) << 1) << 1) << 1;
	OBJECT_NUMBER(9)->animation_flags = 0x80u;
	if ((ram.frame_count & 0x1Fu) == 0u)
	{
		command = 0x4500u;
		vector_queue_sound(command);
	}
}
