/**
 *    Name:        scenes/game_start_portraits.c
 *    Description: the game start's four portraits
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Runs the game start's portraits screen and counts the players' presses */
void game_start_portraits(void)
{
	ram.window_bank = TEST_MODE_DATA;
	ram.scene_running = 0;
	game_start_join_players();
	switch (ram.step_subphase & 0x7F)
	{
	case GAME_START_DRAW_PORTRAITS:
		game_start_draw_portraits();
		break;
	case GAME_START_RUN_PORTRAITS:
		game_start_run_portraits();
		break;
	}
	uint8_t old_skip_wait = ram.skip_wait;
	ram.skip_wait = old_skip_wait + 1;
	if ((uint8_t)(old_skip_wait + 1) < old_skip_wait)
		ram.skip_wait = 255;
	if (ram.skip_wait < 32)
		return;
	struct player_input *controls = PLAYER_INPUT(ADDRESS(&ram.player_controls) + 2);
	ram.portrait_player_bit = 1;
	for (ram.portrait_players_left = 4; ram.portrait_players_left != 0; ram.portrait_players_left--)
	{
		if (ram.players_joined & ram.portrait_player_bit)
		{
			if (controls->now & 0xB0)
			{
				ram.skip_wait = 0;
				ram.scene_running++;
			}
		}
		controls = AFTER(controls, 1);
		ram.portrait_player_bit <<= 1;
	}
}

/* Marks which players join: with separate coin slots those with credit in theirs, else, if there are
   credits, those pressing a button. */
void game_start_join_players(void)
{
	if (ram.separate_coin_slots)
	{
		struct coin_slot *slot_credit = COIN_SLOT_NUMBER(0);

		ram.join_slot_bit = 1;
		for (ram.join_bit_or_slots = 4; ram.join_bit_or_slots != 0; ram.join_bit_or_slots--)
		{
			if (slot_credit->own_credits != 0)
				ram.players_joined |= ram.join_slot_bit;
			slot_credit = AFTER(slot_credit, 1);
			ram.join_slot_bit <<= 1;
		}
		return;
	}
	if (ram.credits == 0)
		return;
	struct player_input *controls = PLAYER_INPUT(ADDRESS(&ram.player_controls) + 2);
	ram.join_bit_or_slots = 1;
	for (uint8_t count = 0; count < 4; count++)
	{
		if (controls->now & 0xB0)
			ram.players_joined |= ram.join_bit_or_slots;
		controls = AFTER(controls, 1);
		ram.join_bit_or_slots <<= 1;
	}
}

/* Draws the portraits' screen: palettes, scene 80 and each portrait's colours */
void game_start_draw_portraits(void)
{
	blank_screen();
	ram.palette_request_kind = PALETTE_REQUEST_SETS;
	vector_palette_request((4 << 8) | 8);
	ram.palette_request_kind = PALETTE_REQUEST_EFFECT;
	vector_palette_request(27);
	ram.map_scene = MAP_PORTRAITS;
	ram.map_area = 0;
	vector_set_layer_modes();
	vector_draw_layer_strips(0, 44);
	vector_draw_layer_strips(1, 44);
	for (ram.portrait_number = 0; ram.portrait_number != 4; ram.portrait_number++)
	{
		const struct portrait_area *area_record = &portrait_areas[ram.portrait_number];
		uint16_t tile = area_record->tiles;

		for (ram.portrait_rows_left = 20; ram.portrait_rows_left != 0; ram.portrait_rows_left--)
		{
			for (ram.portrait_columns_left = 9; ram.portrait_columns_left != 0; ram.portrait_columns_left--)
			{
				put_tile_colour(tile, area_record->colour);
				tile++;
				tile = LAYER_A_AT(0, 0) + tile % LAYER_TILES;
			}
			tile += LAYER_COLUMNS - 9;
			tile = LAYER_A_AT(0, 0) + tile % LAYER_TILES;
		}
	}
	show_screen();
	ram.step_subphase++;
}

/* Runs the four portrait objects */
void game_start_run_portraits(void)
{
	struct object *object = OBJECT_NUMBER(14);

	ram.portrait_player_bit = 1;
	for (uint8_t portrait_index = 0; portrait_index < 4; portrait_index++)
	{
		portrait_run(object, test_player_records[portrait_index]);
		object = AFTER(object, 2);
		ram.portrait_player_bit <<= 1;
	}
}

/* Runs a portrait by its step */
void portrait_run(struct object *object, const struct test_player *test_player)
{
	switch (object->portrait.step & 0x7F)
	{
	case PORTRAIT_START:
		portrait_start(object, test_player);
		return;
	case PORTRAIT_WAIT_JOIN:
		portrait_wait_join(object, test_player);
		return;
	case PORTRAIT_WAIT:
		portrait_wait(object);
		return;
	case PORTRAIT_COME_ALIVE:
		portrait_come_alive(object, test_player);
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
void portrait_start(struct object *object, const struct test_player *test_player)
{
	object->flags = OBJECT_SHOWN;
	object->kind = test_player->kind;
	object->animation = test_player->animation | ANIMATION_RESTART;
	object->x = test_player->x;
	object->y = 128;
	object->z = test_player->z;
	AFTER(object, 1)->kind = test_player->shadow_kind;
	AFTER(object, 1)->animation = test_player->shadow_animation;
	AFTER(object, 1)->x = test_player->shadow_x;
	AFTER(object, 1)->y = 128;
	AFTER(object, 1)->z = 88;
	object->portrait.step++;
}

/* Waits for its player to join */
void portrait_wait_join(struct object *object, const struct test_player *test_player)
{
	if (test_player->button & ram.players_joined)
	{
		object->portrait.wait = 32;
		object->portrait.step++;
	}
}

/* Waits 20 frames after its player joins */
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
void portrait_come_alive(struct object *object, const struct test_player *test_player)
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
	AFTER(object, 1)->flags = OBJECT_SHOWN;
	ram.palette_request_kind = PALETTE_REQUEST_SETS;
	vector_palette_request((6 << 8) | test_player->palette_set);
	ram.palette_request_kind = PALETTE_REQUEST_EFFECT;
	vector_palette_request(test_player->palette_effect);
	vector_queue_sound_always(test_player->sound);
	object->portrait.step++;
	object->animation = frame | ANIMATION_RESTART;
}

/* Now and then (at random) plays its idle animation */
void portrait_blink_now_and_then(struct object *object)
{
	if (!((ADDRESS(object) + ram.random_number) & 0xF7))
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
