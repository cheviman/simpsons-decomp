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
	struct object *object = OBJECT_NUMBER(30);

	if (!(OBJECT_NUMBER(30)->flags & OBJECT_SHOWN))
	{
		object->flags = OBJECT_SHOWN;
		object->x = 232;
		object->y = 284;
		object->type = 0;
		object->state = 0xA0;
		object->kind = KIND_SCREEN_PIECES;
		object->animation = ANIMATION_RESTART | 6;
		vector_queue_sound(VOICE_READY);
	}
}

/* The bonuses: turns the READY sign into GO with its voice, counts its time down and takes it away when
   it runs out. */
void bonus_show_go(void)
{
	struct object *object = OBJECT_NUMBER(30);
	uint16_t type = ((uint8_t)OBJECT_NUMBER(30)->type << 8) | OBJECT_NUMBER(30)->state;

	if (type == 0)
		return;
	if (type == 160)
		vector_queue_sound(VOICE_GO);
	uint16_t type_and_state = ((uint8_t)object->type << 8) | object->state;
	uint32_t type_halfword = type_and_state - 1;
	object->type = type_halfword >> 8;
	object->state = type_halfword;
	if (type_and_state != 1)
	{
		object->x = 232;
		object->y = 284;
		object->kind = KIND_SCREEN_PIECES;
		object->animation = ANIMATION_RESTART | 7;
		return;
	}
	object->flags = OBJECT_FREE;
	object->x = 0;
	object->y = 0;
}

/* The bonuses' results by their state: the places one after the other, then the points counted up; true
   when done. */
bool bonus_results(void)
{
	switch (ram.bonus_results_state & 0x7F)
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
bool bonus_results_start(void)
{
	ram.bonus_results_state = BONUS_RESULTS_FIRST;
	ram.results_last_result = 0xFF;
	struct object *object = OBJECT_NUMBER(14);
	uint16_t parent = TEXT_AT(16, 12);
	ram.results_print_place = TEXT_AT(16, 12);
	for (ram.results_boxes_left = 4; ram.results_boxes_left != 0; ram.results_boxes_left--)
	{
		object->parameter = 0;
		object->blocked = 0;
		object->parent = parent;
		parent += 9;
		object->enemy_class = -1;
		object = AFTER(object, 2);
	}
	ram.results_place = 1;
	ram.results_boxes_placed = 0;
	return bonus_results_first();
}

/* The bonuses' results: puts the winners (first place sign). */
bool bonus_results_first(void)
{
	bonus_results_place_next((KIND_SCREEN_PIECES << 8) | ANIMATION_RESTART | 11);
	return bonus_results_animate();
}

/* Runs the results; after a wait, puts the players in the next place, with its text. */
static bool bonus_results_place_after_wait(uint16_t text)
{
	if (--ram.bonus_results_timer != 0)
		return bonus_results_animate();
	ram.bonus_results_timer++;
	bonus_results_place_next(text);
	return bonus_results_animate();
}

/* The bonuses' results: after a wait, puts the players in second place. */
bool bonus_results_second(void)
{
	return bonus_results_place_after_wait((KIND_SCREEN_PIECES << 8) | ANIMATION_RESTART | 12);
}

/* The bonuses' results: after a wait, puts the players in third place. */
bool bonus_results_third(void)
{
	return bonus_results_place_after_wait((KIND_SCREEN_PIECES << 8) | ANIMATION_RESTART | 13);
}

/* The bonuses' results: after a wait, puts the players in fourth place. */
bool bonus_results_fourth(void)
{
	return bonus_results_place_after_wait((KIND_SCREEN_PIECES << 8) | ANIMATION_RESTART | 14);
}

/* The bonuses' results: waits before counting the points. */
bool bonus_results_wait(void)
{
	if (--ram.bonus_results_timer != 0)
		return bonus_results_animate();
	ram.bonus_results_state = BONUS_RESULTS_WAIT_COUNT;
	ram.bonus_results_timer = 60;
	return bonus_results_animate();
}

/* The bonuses' results: a last short wait before the points. */
bool bonus_results_wait_count(void)
{
	if (--ram.bonus_results_timer != 0)
		return bonus_results_animate();
	ram.bonus_results_state = BONUS_RESULTS_COUNT_POINTS;
	ram.bonus_results_timer = 4;
	return bonus_results_animate();
}

/* The bonuses' results: types each box's text, makes the newly placed ones hop and reads the places. */
bool bonus_results_animate(void)
{
	struct object *box = OBJECT_NUMBER(14);

	for (ram.results_typed_boxes_left = 4; ram.results_typed_boxes_left != 0; ram.results_typed_boxes_left--)
	{
		if (box->blocked != 0)
		{
			if (--box->blocked == 0)
				box->bonus_results.text_wait = 4;
		}
		ram.results_number = 0;
		bonus_results_type_text(box);
		uint8_t hop = box->bonus_results.hop;
		if (hop != 0)
		{
			box->bonus_results.hop--;
			uint8_t z_speed = bonus_results_hop_speeds[hop];
			HIGH_BYTE(box->z_speed) = z_speed;
			HIGH_BYTE(AFTER(box, 1)->z_speed) = z_speed;
		}
		box = AFTER(box, 2);
	}
	bonus_results_read_places();
	return false;
}

/* The bonuses' results: counts each player's points up on its box with a tick sound, a sound when it is
   done; true when all are. */
bool bonus_results_count_points(void)
{
	if (--ram.bonus_results_timer != 0)
		return false;
	ram.bonus_results_timer = 4;
	struct object *box = OBJECT_NUMBER(14);
	ram.results_print_place = TEXT_AT(17, 16);
	ram.results_counts_done = 0;
	for (ram.results_boxes_left = 4; ram.results_boxes_left != 0; ram.results_boxes_left--)
	{
		uint8_t points_and_kept_b = box->bonus_results.points_shown + 1;

		if (points_and_kept_b == (uint8_t)AFTER(box, -14)->type)
		{
			ram.results_counts_done++;
			if ((box->target_dy >> 8) == 0)
			{
				vector_queue_sound(SOUND_RESULTS_COUNTED);
				box->target_dy += 256;
			}
		}
		else
		{
			box->bonus_results.points_shown = points_and_kept_b;
			bonus_results_print_number(points_and_kept_b);
		}
		ram.results_print_place += 9;
		box = AFTER(box, 2);
	}
	vector_queue_sound(SOUND_RESULTS_COUNT);
	uint8_t players_done = ram.results_counts_done;
	bonus_results_read_places();
	if (players_done == 4)
	{
		ram.bonus_results_state = BONUS_RESULTS_START;
		ram.bonus_results_timer = 0;
		return true;
	}
	return false;
}

/* The bonuses' results: keeps the four players' places (for bonus 1's flight waits). */
void bonus_results_read_places(void)
{
	ram.results_marge_place = OBJECT_NUMBER(14)->bonus_results.place;
	ram.results_homer_place = OBJECT_NUMBER(16)->bonus_results.place;
	ram.results_bart_place = OBJECT_NUMBER(18)->bonus_results.place;
	ram.results_lisa_place = OBJECT_NUMBER(20)->bonus_results.place;
}

/* Shows a player's place: its sign hops in, and its box and text appear. */
static void bonus_results_show_place(struct object *box, uint16_t box_x, uint8_t look)
{
	box->flags = OBJECT_SHOWN;
	AFTER(box, 1)->flags = OBJECT_SHOWN;
	box->x = box_x;
	AFTER(box, 1)->x = box_x;
	box->y = 96;
	AFTER(box, 1)->y = 96;
	box->z = 208;
	AFTER(box, 1)->z = 208;
	uint16_t kind = ram.placed_sign;
	box->kind = kind >> 8;
	box->animation = kind;
	uint32_t kind_halfword = kind + 5;
	AFTER(box, 1)->kind = kind_halfword >> 8;
	AFTER(box, 1)->animation = kind_halfword;
	box->bonus_results.hop = 31;
	box->blocked = 0xA;
	uint8_t place = ram.results_place;
	const uint8_t *text;
	if (look == 3)
	{
		text = bonus_result_player_text;
		if (AFTER(box, -14)->type == 0)
		{
			text = bonus_result_absent_text;
			box->bonus_results.no_points = true;
			place = 4;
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

/* The bonuses' results: finds the best result not placed yet and puts every player who has it in that
   place: its sign hops in and its box and text appear. */
void bonus_results_place_next(uint16_t sign_kind)
{
	ram.placed_sign = sign_kind;
	ram.placed_count = 0;
	ram.placed_result = 0;
	struct object *object = OBJECT_NUMBER(0);
	for (uint8_t players_left = 4; players_left != 0; players_left--)
	{
		uint8_t result = object->type;

		if (result < ram.results_last_result && ram.placed_result <= result)
		{
			ram.placed_count++;
			ram.placed_result = result;
		}
		object = AFTER(object, 2);
	}
	if (ram.placed_count == 0)
		return;
	ram.results_last_result = ram.placed_result;
	ram.placed_count = 0;
	struct object *box = OBJECT_NUMBER(14);
	uint16_t box_x = 120;
	for (ram.placed_result = 4; ram.placed_result != 0; ram.placed_result--)
	{
		ram.placed_count++;
		if ((uint8_t)AFTER(box, -14)->type == ram.results_last_result)
			bonus_results_show_place(box, box_x, box->bonus_results.look);
		box = AFTER(box, 2);
		box_x += 72;
	}
	ram.bonus_results_state = ram.results_boxes_placed;
	if (ram.bonus_results_state == ram.placed_count)
		ram.bonus_results_state = BONUS_RESULTS_WAIT;
	else
		ram.bonus_results_state++;
	ram.bonus_results_timer = 14;
	ram.results_place++;
}

/* The bonuses: keeps the row of the players' portraits (an absent player's sign instead) at the given
   place. */
void bonus_show_player_portraits(void)
{
	struct object *portrait = OBJECT_NUMBER(14);
	uint8_t player_bits = ram.players_playing;

	for (ram.bonus_portrait_player = 0; ram.bonus_portrait_player < 4; ram.bonus_portrait_player++)
	{
		uint8_t current_look = portrait->bonus_results.look;

		if (current_look != 0)
		{
			uint8_t old_look = current_look - 1;

			if (current_look != 1)
			{
				if (old_look != 1)
				{
					if (portrait->kind != KIND_SCREEN_PIECES)
					{
						if (--portrait->state == 0)
							portrait->flags = OBJECT_FREE;
					}
				}
				else if (ram.bonus_results_state == 0 && (player_bits & 1))
				{
					portrait->bonus_results.look = 1;
					portrait->kind = KIND_SCREEN_PIECES;
					portrait->animation = ANIMATION_RESTART | 66;
					portrait->flags = OBJECT_SHOWN;
					portrait->x = ram.bonus_portrait_player * 72 + ram.bonus_draw_x;
					portrait->y = ram.bonus_draw_y;
					portrait->z = 0;
				}
			}
		}
		else
		{
			if (player_bits & 1)
			{
				portrait->state = 0xFF;
				portrait->kind = ram.bonus_portrait_player + 0xA;
				portrait->animation = ram.portrait_animation;
				portrait->bonus_results.look = 3;
			}
			else
			{
				portrait->bonus_results.look = 2;
				portrait->kind = KIND_SCREEN_PIECES;
				portrait->animation = ANIMATION_RESTART | 46;
			}
			portrait->flags = OBJECT_SHOWN;
			portrait->x = ram.bonus_portrait_player * 72 + ram.bonus_draw_x;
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
	if (box->bonus_results.text_wait >= 0)
	{
		if (--box->bonus_results.text_wait != 0)
			return;
		uint8_t text_byte;
		for (;;)
		{
			text_byte = *DATA_OF(BONUS_DATA, uint8_t, box->bonus_results.text);
			if (text_byte == 0)
			{
				box->bonus_results.text_wait = -1;
				return;
			}
			if (text_byte != 0x24)
				break;
			uint16_t cursor_move = *DATA_OF(BONUS_DATA, uint16_t, box->bonus_results.text + 1);
			box->bonus_results.text += 3;
			box->bonus_results.text_cursor += cursor_move;
		}
		box->bonus_results.text++;
		if (text_byte == 0x25)
		{
			ram.results_print_place = box->bonus_results.text_cursor;
			bonus_results_print_number(ram.results_number);
		}
		else
		{
			uint16_t tile_place = box->bonus_results.text_cursor;

			put_tile(tile_place, text_byte - 0x30);
			box->bonus_results.text_cursor = tile_place + 1;
		}
		box->bonus_results.text_wait = 4;
	}
}

/* The bonuses' results: writes the given number as up to three digits. */
void bonus_results_print_number(uint8_t number)
{
	uint16_t place = ram.results_print_place + 1;

	if (number < 10)
	{
		put_tile(place, number);
		return;
	}
	if (number >= 100)
	{
		number -= 100;
		uint8_t hundreds = 1;
		if (number >= 100)
		{
			number -= 100;
			hundreds++;
		}
		put_tile(place, hundreds);
		place++;
	}
	uint8_t tens = 0;
	while (number >= 10)
	{
		number -= 10;
		tens++;
	}
	put_tile(place, tens);
	place++;
	put_tile(place, number);
}

/* The bonuses: the number of the first player in the game. */
uint8_t bonus_first_player_in_game(void)
{
	uint8_t player_bits = ram.players_playing;

	for (ram.first_player_slots_left = 4; ram.first_player_slots_left != 0; ram.first_player_slots_left--)
	{
		uint8_t bits_before = player_bits;

		player_bits >>= 1;
		if (bits_before & 1)
			break;
	}
	return 4 - ram.first_player_slots_left;
}

/* The bonuses' results: draws a player's box of tiles under its sign (taller for a player in the game). */
void bonus_results_draw_box(uint16_t box_x, struct object *box, uint8_t look)
{
	uint8_t colour = 0xB2;

	if (look != 3)
		colour = 0xF2;
	uint16_t screen_x = box_x - two_tile_colours_at(TEXT_AT(32, 2));
	uint16_t tiles = TEXT_AT(screen_x >> 3, 11);
	uint8_t rows = 7;
	if (AFTER(box, -14)->type == 0)
		rows = 4;
	uint8_t rows_left = rows;
	const uint8_t *box_tiles = bonus_result_box_tiles;
	uint16_t box_start = tiles;
	do
	{
		for (uint8_t column = 0; column < 8; column++)
			put_tile(tiles + column, box_tiles[column]);
		box_tiles += 8;
		tiles += LAYER_COLUMNS;
		rows_left--;
	} while (rows_left != 0);
	tiles = box_start;
	rows_left = rows;
	do
	{
		colour_tiles(tiles, colour, 8);
		tiles += LAYER_COLUMNS;
		rows_left--;
	} while (rows_left != 0);
}
