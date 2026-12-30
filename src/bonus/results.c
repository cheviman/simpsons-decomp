/**
 *    Name:        bonus/results.c
 *    Description: the bonuses' READY and GO signs, the ranking of the results and the portraits row
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* The bonuses: puts up the READY sign with its voice, if it is not up yet, and sets the 160 frames the
   GO sign will last. */
void bonus_show_ready(void)
{
	struct object *object = NULL;

	object = OBJECT_NUMBER(30);
	if ((OBJECT_NUMBER(30)->flags & OBJECT_SHOWN) == 0u)
	{
		object->flags = OBJECT_SHOWN;
		object->x = 0xE8u;
		object->y = 0x11C;
		object->type = 0;
		object->state = 0xA0u;
		object->kind = KIND_SCREEN_PIECES;
		object->animation = ANIMATION_RESTART | 6u;
		vector_queue_sound(VOICE_READY);
	}
}

/* The bonuses: turns the READY sign into GO with its voice, counts its time down and takes it away when
   it runs out. */
void bonus_show_go(void)
{
	struct object *object = NULL;
	uint16_t type = 0, type_2 = 0;
	uint32_t type_halfword = 0;

	object = OBJECT_NUMBER(30);
	type = (((uint8_t)OBJECT_NUMBER(30)->type << 8) | OBJECT_NUMBER(30)->state);
	if (type == 0u)
		return;
	if (type == 0xA0u)
		vector_queue_sound(VOICE_GO);
	type_2 = (((uint8_t)object->type << 8) | object->state);
	type_halfword = type_2 - 1u;
	object->type = type_halfword >> 8;
	object->state = type_halfword;
	if (type_2 != 1u)
	{
		object->x = 0xE8u;
		object->y = 0x11C;
		object->kind = KIND_SCREEN_PIECES;
		object->animation = ANIMATION_RESTART | 7u;
		return;
	}
	object->flags = OBJECT_FREE;
	object->x = 0u;
	object->y = 0;
}

/* The bonuses' results by their state: the places one after the other, then the points counted up; carry
   when done. */
uint32_t bonus_results(void)
{
	switch (ram.bonus_results_state & 0x7Fu)
	{
	case BONUS_RESULTS_START:
		return bonus_results_start();
	case BONUS_RESULTS_FIRST:
		return bonus_results_first();
	case BONUS_RESULTS_SECOND:
		return bonus_results_second();
	case BONUS_RESULTS_THIRD:
		return bonus_results_third();
	case BONUS_RESULTS_FOURTH:
		return bonus_results_fourth();
	case BONUS_RESULTS_WAIT:
		return bonus_results_wait();
	case BONUS_RESULTS_WAIT_COUNT:
		return bonus_results_wait_count();
	case BONUS_RESULTS_COUNT_POINTS:
		return bonus_results_count_points();
	}
	unreachable();
}

/* The bonuses' results: prepares the four result boxes, then ranks the winners. */
uint32_t bonus_results_start(void)
{
	uint16_t parent = 0;
	struct object *object = NULL;

	ram.bonus_results_state = BONUS_RESULTS_FIRST;
	ram.results_last_result = 0xFFu;
	object = OBJECT_NUMBER(14);
	parent = TEXT_AT(16, 12);
	ram.results_print_place = TEXT_AT(16, 12);
	for (ram.results_boxes_left = 4u; ram.results_boxes_left != 0u; ram.results_boxes_left--)
	{
		object->parameter = 0u;
		object->blocked = 0u;
		object->parent = parent;
		parent += 9u;
		object->enemy_class = -1;
		object = AFTER(object, 2);
	}
	ram.results_place = 1u;
	ram.results_boxes_placed = 0u;
	return bonus_results_first();
}

/* The bonuses' results: puts the winners (first place sign). */
uint32_t bonus_results_first(void)
{
	bonus_results_place_next(0xE8Bu);
	return bonus_results_animate();
}

/* The bonuses' results: after a wait, puts the players in second place. */
uint32_t bonus_results_second(void)
{
	if (--ram.bonus_results_timer != 0u)
		return bonus_results_animate();
	ram.bonus_results_timer++;
	bonus_results_place_next(0xE8Cu);
	return bonus_results_animate();
}

/* The bonuses' results: after a wait, puts the players in third place. */
uint32_t bonus_results_third(void)
{
	if (--ram.bonus_results_timer != 0u)
		return bonus_results_animate();
	ram.bonus_results_timer++;
	bonus_results_place_next(0xE8Du);
	return bonus_results_animate();
}

/* The bonuses' results: after a wait, puts the players in fourth place. */
uint32_t bonus_results_fourth(void)
{
	if (--ram.bonus_results_timer != 0u)
		return bonus_results_animate();
	ram.bonus_results_timer++;
	bonus_results_place_next(0xE8Eu);
	return bonus_results_animate();
}

/* The bonuses' results: waits before counting the points. */
uint32_t bonus_results_wait(void)
{
	if (--ram.bonus_results_timer != 0u)
		return bonus_results_animate();
	ram.bonus_results_state = BONUS_RESULTS_WAIT_COUNT;
	ram.bonus_results_timer = 0x3Cu;
	return bonus_results_animate();
}

/* The bonuses' results: a last short wait before the points. */
uint32_t bonus_results_wait_count(void)
{
	if (--ram.bonus_results_timer != 0u)
		return bonus_results_animate();
	ram.bonus_results_state = BONUS_RESULTS_COUNT_POINTS;
	ram.bonus_results_timer = 4u;
	return bonus_results_animate();
}

/* The bonuses' results: types each box's text, makes the newly placed ones hop and reads the places. */
uint32_t bonus_results_animate(void)
{
	uint8_t hop = 0, z_speed = 0;
	struct object *box = NULL;

	box = OBJECT_NUMBER(14);
	for (ram.results_typed_boxes_left = 4u; ram.results_typed_boxes_left != 0u; ram.results_typed_boxes_left--)
	{
		if (box->blocked != 0u)
		{
			if (--box->blocked == 0u)
				box->bonus_results.text_wait = 4;
		}
		ram.results_number = 0u;
		bonus_results_type_text(box);
		hop = box->bonus_results.hop;
		if (hop != 0u)
		{
			box->bonus_results.hop--;
			z_speed = bonus_results_hop_speeds[hop];
			box->z_speed = (box->z_speed & 0xFFu) | (z_speed << 8);
			AFTER(box, 1)->z_speed = (AFTER(box, 1)->z_speed & 0xFFu) | (z_speed << 8);
		}
		box = AFTER(box, 2);
	}
	bonus_results_read_places();
	return 0u;
}

/* The bonuses' results: counts each player's points up on its box with a tick sound, a sound when it is
   done; carry when all are. */
uint32_t bonus_results_count_points(void)
{
	uint8_t players_done = 0, points_and_kept_b = 0;
	struct object *box = NULL;

	if (--ram.bonus_results_timer != 0u)
		return 0u;
	ram.bonus_results_timer = 4u;
	box = OBJECT_NUMBER(14);
	ram.results_print_place = TEXT_AT(17, 16);
	ram.results_counts_done = 0u;
	for (ram.results_boxes_left = 4u; ram.results_boxes_left != 0u; ram.results_boxes_left--)
	{
		points_and_kept_b = box->bonus_results.points_shown + 1u;
		if (points_and_kept_b == (uint8_t)AFTER(box, -14)->type)
		{
			ram.results_counts_done++;
			if ((box->target_dy >> 8) == 0u)
			{
				vector_queue_sound(SOUND_RESULTS_COUNTED);
				box->target_dy += 0x100u;
			}
		}
		else
		{
			box->bonus_results.points_shown = points_and_kept_b;
			bonus_results_print_number(points_and_kept_b);
		}
		ram.results_print_place += 9u;
		box = AFTER(box, 2);
	}
	vector_queue_sound(SOUND_RESULTS_COUNT);
	players_done = ram.results_counts_done;
	bonus_results_read_places();
	if (players_done == 4u)
	{
		ram.bonus_results_state = BONUS_RESULTS_START;
		ram.bonus_results_timer = 0u;
		return 1u;
	}
	return 0u;
}

/* The bonuses' results: keeps the four players' places (for bonus 1's flight waits). */
void bonus_results_read_places(void)
{
	ram.results_marge_place = OBJECT_NUMBER(14)->bonus_results.place;
	ram.results_homer_place = OBJECT_NUMBER(16)->bonus_results.place;
	ram.results_bart_place = OBJECT_NUMBER(18)->bonus_results.place;
	ram.results_lisa_place = OBJECT_NUMBER(20)->bonus_results.place;
}

/* The bonuses' results: finds the best result not placed yet and puts every player who has it in that
   place: its sign hops in and its box and text appear. */
void bonus_results_place_next(uint16_t sign_kind)
{
	const uint8_t *text = NULL;
	uint8_t look = 0, place = 0, players_left = 0, result = 0;
	uint16_t box_x = 0, kind = 0;
	struct object *box = NULL, *object = NULL;
	uint32_t kind_halfword = 0;

	ram.placed_sign = sign_kind;
	ram.placed_count = 0u;
	ram.placed_result = 0u;
	object = OBJECT_NUMBER(0);
	for (players_left = 4u; players_left != 0u; players_left--)
	{
		result = object->type;
		if (result < ram.results_last_result && ram.placed_result <= result)
		{
			ram.placed_count++;
			ram.placed_result = result;
		}
		object = AFTER(object, 2);
	}
	if (ram.placed_count == 0u)
		return;
	ram.results_last_result = ram.placed_result;
	ram.placed_count = 0u;
	box = OBJECT_NUMBER(14);
	box_x = 0x78u;
	for (ram.placed_result = 4u; ram.placed_result != 0u; ram.placed_result--)
	{
		look = box->bonus_results.look;
		ram.placed_count++;
		if ((uint8_t)AFTER(box, -14)->type == ram.results_last_result)
		{
			box->flags = OBJECT_SHOWN;
			AFTER(box, 1)->flags = OBJECT_SHOWN;
			box->x = box_x;
			AFTER(box, 1)->x = box_x;
			box->y = 0x60;
			AFTER(box, 1)->y = 0x60;
			box->z = 0xD0;
			AFTER(box, 1)->z = 0xD0;
			kind = ram.placed_sign;
			box->kind = kind >> 8;
			box->animation = kind;
			kind_halfword = kind + 5u;
			AFTER(box, 1)->kind = kind_halfword >> 8;
			AFTER(box, 1)->animation = kind_halfword;
			box->bonus_results.hop = 0x1Fu;
			box->blocked = 0xAu;
			place = ram.results_place;
			if (look == 3u)
			{
				text = bonus_result_player_text;
				if (AFTER(box, -14)->type == 0u)
				{
					text = bonus_result_absent_text;
					box->bonus_results.no_points = 1u;
					place = 4u;
				}
			}
			else
				text = bonus_result_text;
			box->bonus_results.text = data_place(text);
			box->bonus_results.place = place;
			bonus_results_draw_box(box_x, box, look);
			AFTER(box, -14)->type++;
			ram.results_boxes_placed++;
		}
		box = AFTER(box, 2);
		box_x += 0x48u;
	}
	ram.bonus_results_state = ram.results_boxes_placed;
	if (ram.bonus_results_state == ram.placed_count)
		ram.bonus_results_state = BONUS_RESULTS_WAIT;
	else
		ram.bonus_results_state++;
	ram.bonus_results_timer = 0xEu;
	ram.results_place++;
}

/* The bonuses: keeps the row of the players' portraits (an absent player's sign instead) at the given
   place. */
void bonus_show_player_portraits(void)
{
	uint8_t old_look = 0, player_bits = 0, current_look = 0;
	struct object *portrait = NULL;

	portrait = OBJECT_NUMBER(14);
	player_bits = ram.players_playing;
	for (ram.bonus_portrait_player = 0u; ram.bonus_portrait_player < 4u; ram.bonus_portrait_player++)
	{
		current_look = portrait->bonus_results.look;
		if (current_look != 0u)
		{
			old_look = current_look - 1u;
			if (current_look != 1u)
			{
				if (old_look != 1u)
				{
					if (portrait->kind != KIND_SCREEN_PIECES)
					{
						if (--portrait->state == 0u)
							portrait->flags = OBJECT_FREE;
					}
				}
				else if (ram.bonus_results_state == 0u && (player_bits & 1u) != 0u)
				{
					portrait->bonus_results.look = 1u;
					portrait->kind = KIND_SCREEN_PIECES;
					portrait->animation = ANIMATION_RESTART | 0x42u;
					portrait->flags = OBJECT_SHOWN;
					portrait->x = ram.bonus_portrait_player * 0x48u + ram.bonus_draw_x;
					portrait->y = ram.bonus_draw_y;
					portrait->z = 0;
				}
			}
		}
		else if ((player_bits & 1u) != 0u)
		{
			portrait->state = 0xFFu;
			portrait->kind = ram.bonus_portrait_player + 0xAu;
			portrait->animation = ram.portrait_animation;
			portrait->bonus_results.look = 3u;
			portrait->flags = OBJECT_SHOWN;
			portrait->x = ram.bonus_portrait_player * 0x48u + ram.bonus_draw_x;
			portrait->y = ram.bonus_draw_y;
			portrait->z = 0;
		}
		else
		{
			portrait->bonus_results.look = 2u;
			portrait->kind = KIND_SCREEN_PIECES;
			portrait->animation = ANIMATION_RESTART | 0x2Eu;
			portrait->flags = OBJECT_SHOWN;
			portrait->x = ram.bonus_portrait_player * 0x48u + ram.bonus_draw_x;
			portrait->y = ram.bonus_draw_y;
			portrait->z = 0;
		}
		player_bits >>= 1;
		portrait = AFTER(portrait, 2);
	}
}

/* The bonuses' results: types a box's text one letter every 4 frames into the tiles ('$' moves, '%'
   prints the points). */
void bonus_results_type_text(struct object *box)
{
	uint8_t text_byte = 0;
	uint16_t cursor_move = 0, tile_place = 0;

	if (box->bonus_results.text_wait >= 0)
	{
		if (--box->bonus_results.text_wait != 0u)
			return;
		for (;;)
		{
			text_byte = *DATA_OF(BONUS_DATA, uint8_t, box->bonus_results.text);
			if (text_byte == 0u)
			{
				box->bonus_results.text_wait = -1;
				return;
			}
			if (text_byte != 0x24u)
				break;
			cursor_move = *DATA_OF(BONUS_DATA, uint16_t, box->bonus_results.text + 1u);
			box->bonus_results.text += 3u;
			box->bonus_results.text_cursor += cursor_move;
		}
		box->bonus_results.text++;
		if (text_byte == 0x25u)
		{
			ram.results_print_place = box->bonus_results.text_cursor;
			bonus_results_print_number(ram.results_number);
		}
		else
		{
			tile_place = box->bonus_results.text_cursor;
			put_tile(tile_place, text_byte - 0x30u);
			box->bonus_results.text_cursor = tile_place + 1u;
		}
		box->bonus_results.text_wait = 4;
	}
}

/* The bonuses' results: writes the given number as up to three digits. */
void bonus_results_print_number(uint8_t number)
{
	uint8_t hundreds = 0, tens = 0;
	uint16_t place = 0;

	place = ram.results_print_place + 1u;
	if (number < 0xAu)
	{
		put_tile(place, number);
		return;
	}
	if (number < 0x64u)
	{
		tens = 0u;
		while (number >= 0xAu)
		{
			number -= 0xAu;
			tens++;
		}
		put_tile(place, tens);
		place++;
		put_tile(place, number);
		return;
	}
	number -= 0x64u;
	hundreds = 1u;
	if (number >= 0x64u)
	{
		number -= 0x64u;
		hundreds++;
	}
	put_tile(place, hundreds);
	place++;
	tens = 0u;
	while (number >= 0xAu)
	{
		number -= 0xAu;
		tens++;
	}
	put_tile(place, tens);
	place++;
	put_tile(place, number);
}

/* The bonuses: the number of the first player in the game. */
void bonus_first_player_in_game(uint8_t *p_first_player, uint32_t *p_no_player)
{
	uint8_t player_bits = 0;
	uint8_t bits_before = 0, first_player_number = 0;

	player_bits = ram.players_playing;
	for (ram.first_player_slots_left = 4u; ram.first_player_slots_left != 0u; ram.first_player_slots_left--)
	{
		bits_before = player_bits;
		player_bits = bits_before >> 1;
		if (bits_before & 1u)
			break;
	}
	first_player_number = 4u - ram.first_player_slots_left;
	*p_first_player = first_player_number;
	*p_no_player = first_player_number >> 7;
}

/* The bonuses' results: draws a player's box of tiles under its sign (taller for a player in the game). */
void bonus_results_draw_box(uint16_t box_x, struct object *box, uint8_t look)
{
	uint8_t colour = 0, rows = 0, rows_left = 0, column = 0;
	uint16_t tiles = 0, box_start = 0, screen_x = 0;
	const uint8_t *box_tiles = NULL;

	colour = 0xB2u;
	if (look != 3u)
		colour = 0xF2u;
	screen_x = box_x - two_tile_colours_at(TEXT_AT(32, 2));
	tiles = (screen_x >> 3) + TEXT_AT(0, 11);
	rows = 7u;
	if (AFTER(box, -14)->type == 0u)
		rows = 4u;
	rows_left = rows;
	box_tiles = bonus_result_box_tiles;
	box_start = tiles;
	do
	{
		for (column = 0u; column < 8u; column++)
			put_tile(tiles + column, box_tiles[column]);
		box_tiles += 8;
		tiles += LAYER_COLUMNS;
		rows_left--;
	} while (rows_left != 0u);
	tiles = box_start;
	rows_left = rows;
	do
	{
		for (column = 0u; column < 8u; column++)
			put_tile_colour(tiles + column, colour);
		tiles += LAYER_COLUMNS;
		rows_left--;
	} while (rows_left != 0u);
}
