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
	struct player_input *controls = NULL;
	uint8_t old_skip_wait = 0;

	ram.scene_running = 0u;
	game_start_join_players();
	switch (ram.step_subphase & 0x7Fu)
	{
	case GAME_START_DRAW_PORTRAITS:
		game_start_draw_portraits();
		break;
	case GAME_START_RUN_PORTRAITS:
		game_start_run_portraits();
		break;
	}
	old_skip_wait = ram.skip_wait;
	ram.skip_wait = old_skip_wait + 1u;
	if ((uint8_t)(old_skip_wait + 1u) < old_skip_wait)
		ram.skip_wait = 0xFFu;
	if (ram.skip_wait < 0x20u)
		return;
	controls = PLAYER_INPUT(ADDRESS(&ram.player_controls) + 0x2u);
	ram.portrait_player_bit = 1u;
	for (ram.portrait_players_left = 4u; ram.portrait_players_left != 0u; ram.portrait_players_left--)
	{
		if ((ram.players_joined & ram.portrait_player_bit) != 0u)
		{
			if (ram.separate_coin_slots != 0u)
			{
				if ((controls->now & 0xB0u) != 0u)
				{
					ram.skip_wait = 0u;
					ram.scene_running++;
				}
			}
			else if ((controls->now & 0xB0u) != 0u)
			{
				ram.skip_wait = 0u;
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
	uint8_t count = 0;
	struct coin_slot *slot_credit = NULL;
	struct player_input *controls = NULL;

	if (ram.separate_coin_slots != 0u)
	{
		slot_credit = COIN_SLOT(ADDRESS(&ram.slot_credits));
		ram.join_slot_bit = 1u;
		for (ram.join_bit_or_slots = 4u; ram.join_bit_or_slots != 0u; ram.join_bit_or_slots--)
		{
			if (slot_credit->own_credits != 0u)
				ram.players_joined |= ram.join_slot_bit;
			slot_credit = AFTER(slot_credit, 1);
			ram.join_slot_bit <<= 1;
		}
		return;
	}
	if (ram.credits == 0u)
		return;
	controls = PLAYER_INPUT(ADDRESS(&ram.player_controls) + 0x2u);
	ram.join_bit_or_slots = 1u;
	for (count = 0u; count < 4u; count++)
	{
		if ((controls->now & 0xB0u) != 0u)
			ram.players_joined |= ram.join_bit_or_slots;
		controls = AFTER(controls, 1);
		ram.join_bit_or_slots <<= 1;
	}
}

/* Draws the portraits' screen: palettes, scene 80 and each portrait's colours */
void game_start_draw_portraits(void)
{
	uint16_t tile = 0;
	const struct portrait_area *area_record = NULL;

	blank_screen();
	ram.palette_request_kind = PALETTE_REQUEST_SETS;
	vector_palette_request(0x408u);
	ram.palette_request_kind = PALETTE_REQUEST_EFFECT;
	vector_palette_request(0x1Bu);
	ram.map_scene = MAP_PORTRAITS;
	ram.map_area = 0u;
	vector_set_layer_modes();
	vector_draw_layer_strips(0u, 0x2Cu);
	vector_draw_layer_strips(1u, 0x2Cu);
	for (ram.portrait_number = 0u; ram.portrait_number != 4u; ram.portrait_number++)
	{
		area_record = &portrait_areas[ram.portrait_number];
		tile = area_record->tiles;
		for (ram.portrait_rows_left = 0x14u; ram.portrait_rows_left != 0u; ram.portrait_rows_left--)
		{
			for (ram.portrait_columns_left = 9u; ram.portrait_columns_left != 0u; ram.portrait_columns_left--)
			{
				put_tile_colour(tile, area_record->colour);
				tile++;
				tile = (tile & 0x7FFu) | 0x2800u;
			}
			tile += LAYER_COLUMNS - 9u;
			tile = (tile & 0x7FFu) | 0x2800u;
		}
	}
	show_screen();
	ram.step_subphase++;
}

/* Runs the four portrait objects */
void game_start_run_portraits(void)
{
	const struct test_player *test_player = NULL;
	struct object *object = NULL;
	uint8_t portrait_index = 0;

	object = OBJECT_NUMBER(14);
	ram.portrait_player_bit = 1u;
	for (portrait_index = 0u; portrait_index < 4u; portrait_index++)
	{
		test_player = test_player_records[portrait_index];
		portrait_run(object, test_player);
		object = AFTER(object, 2);
		ram.portrait_player_bit <<= 1;
	}
}

/* Runs a portrait by its step */
void portrait_run(struct object *object, const struct test_player *test_player)
{
	switch (object->portrait.step & 0x7Fu)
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
	object->y = 0x80;
	object->z = test_player->z;
	AFTER(object, 1)->kind = test_player->shadow_kind;
	AFTER(object, 1)->animation = test_player->shadow_animation;
	AFTER(object, 1)->x = test_player->shadow_x;
	AFTER(object, 1)->y = 0x80;
	AFTER(object, 1)->z = 0x58;
	object->portrait.step++;
}

/* Waits for its player to join */
void portrait_wait_join(struct object *object, const struct test_player *test_player)
{
	if ((test_player->button & ram.players_joined) != 0u)
	{
		object->portrait.wait = 0x20u;
		object->portrait.step++;
	}
}

/* Waits 20 frames after its player joins */
void portrait_wait(struct object *object)
{
	if (--object->portrait.wait != 0u)
	{
		object->portrait.portrait_frame = 0x11u;
		object->portrait.frame_wait = 3u;
		object->portrait.step++;
	}
}

/* Animates the portrait coming alive, then its colours and its voice */
void portrait_come_alive(struct object *object, const struct test_player *test_player)
{
	uint8_t frame = 0;

	if (--object->portrait.frame_wait != 0u)
		return;
	object->portrait.frame_wait = 3u;
	object->portrait.portrait_frame++;
	frame = object->portrait.portrait_frame;
	if (frame != 0x16u)
	{
		object->animation = frame | ANIMATION_RESTART;
		return;
	}
	AFTER(object, 1)->flags = OBJECT_SHOWN;
	ram.palette_request_kind = PALETTE_REQUEST_SETS;
	vector_palette_request(0x600u | test_player->palette_set);
	ram.palette_request_kind = PALETTE_REQUEST_EFFECT;
	vector_palette_request(test_player->palette_effect);
	vector_queue_sound_always(test_player->sound);
	object->portrait.step++;
	object->animation = frame | ANIMATION_RESTART;
}

/* Now and then (at random) plays its idle animation */
void portrait_blink_now_and_then(struct object *object)
{
	if (((ADDRESS(object) + ram.random_number) & 0xF7u) == 0u)
	{
		object->animation = ANIMATION_RESTART | 0xBu;
		object->portrait.step++;
	}
}

/* Waits for the idle animation's end, then waits for the next */
void portrait_wait_animation(struct object *object)
{
	if ((object->animation_flags & ANIMATION_ENDED) != 0u)
		object->portrait.step--;
}
