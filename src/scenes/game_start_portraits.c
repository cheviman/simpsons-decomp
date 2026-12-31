/**
 *    Name:        scenes/game_start_portraits.c
 *    Description: the game start's four portraits
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    31-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Runs the game start's portraits screen and counts the players' presses */
void game_start_portraits(void)
{
	game.scene_running = 0;
	game_start_join_players();
	switch (game.step_subphase)
	{
	case GAME_START_DRAW_PORTRAITS:
		game_start_draw_portraits();
		break;
	case GAME_START_RUN_PORTRAITS:
		game_start_run_portraits();
		break;
	}
	uint8_t old_skip_wait = game.skip_wait;
	game.skip_wait = old_skip_wait + 1;
	if (old_skip_wait == 0xFF)
		game.skip_wait = 255;
	if (game.skip_wait < 32)
		return;
	struct player_input *controls = &game.player_controls[0];
	uint8_t portrait_player_bit = 1;
	for (uint8_t portrait_players_left = 4; portrait_players_left != 0; portrait_players_left--)
	{
		if (game.players_joined & portrait_player_bit)
		{
			if (controls->pressed & 0xB0)
			{
				game.skip_wait = 0;
				game.scene_running++;
			}
		}
		controls = controls + 1;
		portrait_player_bit <<= 1;
	}
}

/* Marks which players join: with separate coin slots those with credit in theirs, else, if there are
   credits, those pressing a button. */
void game_start_join_players(void)
{
	if (game.separate_coin_slots)
	{
		struct coin_slot *slot_credit = &game.coin_slots[0];
		uint8_t join_slot_bit = 1;

		for (uint8_t join_bit_or_slots = 4; join_bit_or_slots != 0; join_bit_or_slots--)
		{
			if (slot_credit->own_credits != 0)
				game.players_joined |= join_slot_bit;
			slot_credit = slot_credit + 1;
			join_slot_bit <<= 1;
		}
		return;
	}
	if (game.credits == 0)
		return;
	struct player_input *controls = &game.player_controls[0];
	uint8_t join_bit_or_slots = 1;
	for (uint8_t count = 0; count < 4; count++)
	{
		if (controls->pressed & 0xB0)
			game.players_joined |= join_bit_or_slots;
		controls = controls + 1;
		join_bit_or_slots <<= 1;
	}
}

/* Draws the portraits' screen: its palettes, the MAP_PORTRAITS screen and each portrait's colours. */
void game_start_draw_portraits(void)
{
	blank_screen();
	request_palette_sets(4, 8);
	request_palette_effect(27);
	game.map_scene = MAP_PORTRAITS;
	game.map_area = 0;
	set_area_tile_banks();
	draw_layer_columns(0, 44);
	draw_layer_columns(1, 44);
	for (uint8_t portrait_number = 0; portrait_number != 4; portrait_number++)
	{
		const struct portrait_area *area_record = &portrait_areas[portrait_number];
		uint8_t column = cell_column(area_record->tiles);
		uint8_t row = cell_row(area_record->tiles);

		for (uint8_t portrait_rows_left = 20; portrait_rows_left != 0; portrait_rows_left--)
		{
			for (uint8_t portrait_columns_left = 9; portrait_columns_left != 0; portrait_columns_left--)
			{
				set_cell_colours(LAYER_A, column, row, area_record->colour);
				column++;
			}
			column -= 9;
			row++;
		}
	}
	show_screen();
	game.step_subphase++;
}

/* Runs the four portrait objects */
void game_start_run_portraits(void)
{
	struct object *object = &game.objects[14];

	for (uint8_t portrait_index = 0; portrait_index < 4; portrait_index++)
	{
		portrait_run(object, portrait_records[portrait_index]);
		object = object + 2;
	}
}

/* Runs a portrait by its step */
void portrait_run(struct object *object, const struct portrait_record *portrait_record)
{
	switch (object->portrait.step)
	{
	case PORTRAIT_START:
		portrait_start(object, portrait_record);
		return;
	case PORTRAIT_WAIT_JOIN:
		portrait_wait_join(object, portrait_record);
		return;
	case PORTRAIT_WAIT:
		portrait_wait(object);
		return;
	case PORTRAIT_COME_ALIVE:
		portrait_come_alive(object, portrait_record);
		return;
	case PORTRAIT_BLINK_NOW_AND_THEN:
		portrait_blink_now_and_then(object);
		return;
	case PORTRAIT_WAIT_ANIMATION:
		portrait_wait_animation(object);
		return;
	}
}

/* Sets the portrait and its shadow up from its record */
void portrait_start(struct object *object, const struct portrait_record *portrait_record)
{
	object->flags = OBJECT_SHOWN;
	object->kind = portrait_record->kind;
	object->animation = portrait_record->animation | ANIMATION_RESTART;
	object->x = portrait_record->x;
	object->y = 128;
	object->z = portrait_record->z;
	object[1].kind = portrait_record->shadow_kind;
	object[1].animation = portrait_record->shadow_animation;
	object[1].x = portrait_record->shadow_x;
	object[1].y = 128;
	object[1].z = 88;
	object->portrait.step++;
}

/* Waits for its player to join */
void portrait_wait_join(struct object *object, const struct portrait_record *portrait_record)
{
	if (portrait_record->player_bit & game.players_joined)
	{
		object->portrait.wait = 32;
		object->portrait.step++;
	}
}

/* Goes on at once after its player joins (its 32-frame count is tested the wrong way round), readying
   the coming-alive animation. */
void portrait_wait(struct object *object)
{
	if (--object->portrait.wait != 0)
	{
		object->portrait.portrait_frame = 17;
		object->portrait.frame_wait = 3;
		object->portrait.step++;
	}
}

/* Animates the portrait coming alive, then its colours and its voice */
void portrait_come_alive(struct object *object, const struct portrait_record *portrait_record)
{
	if (--object->portrait.frame_wait != 0)
		return;
	object->portrait.frame_wait = 3;
	object->portrait.portrait_frame++;
	uint8_t frame = object->portrait.portrait_frame;
	if (frame != 22)
	{
		object->animation = frame | ANIMATION_RESTART;
		return;
	}
	object[1].flags = OBJECT_SHOWN;
	request_palette_sets(6, portrait_record->palette_set);
	request_palette_effect(portrait_record->palette_effect);
	queue_sound_always(portrait_record->sound);
	object->portrait.step++;
	object->animation = frame | ANIMATION_RESTART;
}

/* Now and then (at random) plays its idle animation */
void portrait_blink_now_and_then(struct object *object)
{
	if (!((96 * object_number(object) + 64 + random_byte()) & 0xF7))
	{
		object->animation = ANIMATION_RESTART | 11;
		object->portrait.step++;
	}
}

/* Waits for the idle animation's end, then waits for the next */
void portrait_wait_animation(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
		object->portrait.step--;
}
