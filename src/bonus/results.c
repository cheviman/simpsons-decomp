/**
 *    Name:        bonus/results.c
 *    Description: the bonuses' READY and GO signs, the ranking of the results and the portraits row
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* The bonuses: shows the READY sign for 160 frames, with its voice (3F32). */
void bonus_show_ready(void)
{
	uint16_t command = 0;
	struct object *object = NULL;

	object = OBJECT_NUMBER(30);
	if ((OBJECT_NUMBER(30)->flags & 0x80u) == 0u)
	{
		object->flags = 0x80u;
		object->x = 0xE8u;
		object->y = 0x11Cu;
		object->type = 0;
		object->state = 0xA0u;
		object->kind = 0xEu;
		object->animation = 0x86u;
		command = 0x3F32u;
		vector_queue_sound(command);
	}
}

/* The bonuses: when READY's time runs out, shows GO with its voice (3F33); carry once it is gone. */
void bonus_show_go(void)
{
	uint16_t command = 0, go_frames = 0;
	struct object *object = NULL;
	uint16_t type = 0, type_2 = 0;
	uint32_t type_halfword = 0;

	object = OBJECT_NUMBER(30);
	type = (((uint32_t)(uint8_t)OBJECT_NUMBER(30)->type << 8u) | OBJECT_NUMBER(30)->state);
	go_frames = type;
	if (type == 0u)
		return;
	if (go_frames == 0xA0u)
	{
		command = 0x3F33u;
		vector_queue_sound(command);
	}
	type_2 = (((uint32_t)(uint8_t)object->type << 8u) | object->state);
	type_halfword = type_2 - 1u;
	object->type = (uint8_t)(type_halfword >> 8u);
	object->state = (uint8_t)type_halfword;
	if (type_2 != 1u)
	{
		object->x = 0xE8u;
		object->y = 0x11Cu;
		object->kind = 0xEu;
		object->animation = 0x87u;
		return;
	}
	object->flags = 0u;
	object->x = 0u;
	object->y = 0u;
}

/* The bonuses' results by their state: the places one after the other, then the points counted up; carry
   when done. */
uint32_t bonus_results(void)
{
	switch ((int8_t)(uint8_t)((uint32_t)ram.bonus_results_state << 1))
	{
	case 0:
		return bonus_results_start();
	case 2:
		return bonus_results_first();
	case 4:
		return bonus_results_second();
	case 6:
		return bonus_results_third();
	case 8:
		return bonus_results_fourth();
	case 10:
		return bonus_results_wait();
	case 12:
		return bonus_results_wait_count();
	case 14:
		return bonus_results_count_points();
	}
	unreachable();
}

/* The bonuses' results: prepares the four result boxes, then ranks the winners. */
uint32_t bonus_results_start(void)
{
	uint16_t parent = 0;
	struct object *object = NULL;
	uint8_t boxes_left_before = 0;

	ram.bonus_results_state = 1u;
	ram.results_last_result = 0xFFu;
	ram.results_boxes_left = 4u;
	object = OBJECT_NUMBER(14);
	parent = 0x2310u;
	ram.results_print_place = 0x2310u;
	do
	{
		object->parameter = 0u;
		object->blocked = 0u;
		object->parent = parent;
		parent += 9u;
		object->enemy_class = -1;
		object = AFTER(object, 2);
		boxes_left_before = ram.results_boxes_left;
		ram.results_boxes_left = boxes_left_before - 1u;
	} while (boxes_left_before != 1u);
	ram.results_place = 1u;
	ram.results_boxes_placed = 0u;
	return bonus_results_first();
}

/* The bonuses' results: puts the winners (first place sign). */
uint32_t bonus_results_first(void)
{
	uint16_t sign_kind = 0;

	sign_kind = 0xE8Bu;
	bonus_results_place_next(sign_kind);
	return bonus_results_animate();
}

/* The bonuses' results: after a wait, puts the players in second place. */
uint32_t bonus_results_second(void)
{
	uint16_t sign_kind = 0;
	uint8_t results_frames_left = 0;

	results_frames_left = ram.bonus_results_timer;
	ram.bonus_results_timer = results_frames_left - 1u;
	if (results_frames_left != 1u)
		return bonus_results_animate();
	ram.bonus_results_timer++;
	sign_kind = 0xE8Cu;
	bonus_results_place_next(sign_kind);
	return bonus_results_animate();
}

/* The bonuses' results: after a wait, puts the players in third place. */
uint32_t bonus_results_third(void)
{
	uint16_t sign_kind = 0;
	uint8_t results_frames_left = 0;

	results_frames_left = ram.bonus_results_timer;
	ram.bonus_results_timer = results_frames_left - 1u;
	if (results_frames_left != 1u)
		return bonus_results_animate();
	ram.bonus_results_timer++;
	sign_kind = 0xE8Du;
	bonus_results_place_next(sign_kind);
	return bonus_results_animate();
}

/* The bonuses' results: after a wait, puts the players in fourth place. */
uint32_t bonus_results_fourth(void)
{
	uint16_t sign_kind = 0;
	uint8_t results_frames_left = 0;

	results_frames_left = ram.bonus_results_timer;
	ram.bonus_results_timer = results_frames_left - 1u;
	if (results_frames_left != 1u)
		return bonus_results_animate();
	ram.bonus_results_timer++;
	sign_kind = 0xE8Eu;
	bonus_results_place_next(sign_kind);
	return bonus_results_animate();
}

/* The bonuses' results: waits before counting the points. */
uint32_t bonus_results_wait(void)
{
	uint8_t results_frames_left = 0;

	results_frames_left = ram.bonus_results_timer;
	ram.bonus_results_timer = results_frames_left - 1u;
	if (results_frames_left != 1u)
		return bonus_results_animate();
	ram.bonus_results_state_and_timer = 0x63Cu;
	return bonus_results_animate();
}

/* The bonuses' results: a last short wait before the points. */
uint32_t bonus_results_wait_count(void)
{
	uint8_t results_frames_left = 0;

	results_frames_left = ram.bonus_results_timer;
	ram.bonus_results_timer = results_frames_left - 1u;
	if (results_frames_left != 1u)
		return bonus_results_animate();
	ram.bonus_results_state_and_timer = 0x704u;
	return bonus_results_animate();
}

/* The bonuses' results: types each box's text, makes the newly placed ones hop and reads the places. */
uint32_t bonus_results_animate(void)
{
	uint32_t results_done = 0;
	uint8_t hop = 0, z_speed = 0;
	struct object *box = NULL;
	uint8_t blocked = 0, hop_2 = 0, boxes_left_before = 0;

	ram.results_typed_boxes_left = 4u;
	box = OBJECT_NUMBER(14);
	do
	{
		if (box->blocked != 0u)
		{
			blocked = box->blocked;
			box->blocked = blocked - 1u;
			if (blocked == 1u)
				box->bonus_results.text_wait = 4u;
		}
		ram.results_number = 0u;
		bonus_results_type_text(box);
		hop_2 = box->bonus_results.hop;
		hop = hop_2;
		if (hop_2 != 0u)
		{
			box->bonus_results.hop--;
			z_speed = bonus_results_hop_speeds[(int8_t)hop];
			box->z_speed = (box->z_speed & 0xFFu) | ((z_speed & 0xFFu) << 8u);
			AFTER(box, 1)->z_speed = (AFTER(box, 1)->z_speed & 0xFFu) | ((z_speed & 0xFFu) << 8u);
		}
		box = AFTER(box, 2);
		boxes_left_before = ram.results_typed_boxes_left;
		ram.results_typed_boxes_left = boxes_left_before - 1u;
	} while (boxes_left_before != 1u);
	bonus_results_read_places();
	results_done = 0u;
	return results_done;
}

/* The bonuses' results: counts each player's points up on its box with a tick sound, a sound when it is
   done; carry when all are. */
uint32_t bonus_results_count_points(void)
{
	uint32_t results_done = 0;
	uint8_t players_done = 0, points_and_kept_b = 0;
	uint16_t command = 0;
	struct object *box = NULL;
	uint8_t results_frames_left = 0, boxes_left_before = 0;

	results_frames_left = ram.bonus_results_timer;
	ram.bonus_results_timer = results_frames_left - 1u;
	if (results_frames_left != 1u)
	{
		results_done = 0u;
		return results_done;
	}
	ram.bonus_results_timer = 4u;
	ram.results_boxes_left = 4u;
	box = OBJECT_NUMBER(14);
	ram.results_print_place = 0x2411u;
	ram.results_counts_done = 0u;
	do
	{
		points_and_kept_b = box->bonus_results.points_shown + 1u;
		if (points_and_kept_b == (uint8_t)AFTER(box, -14)->type)
		{
			ram.results_counts_done++;
			if ((uint8_t)(box->target_dy >> 8u) == 0u)
			{
				command = 0xA01u;
				vector_queue_sound(command);
				box->target_dy = (box->target_dy & 0xFFu) | (((uint8_t)(box->target_dy >> 8u) + 1u & 0xFFu) << 8u);
			}
		}
		else
		{
			box->bonus_results.points_shown = points_and_kept_b;
			bonus_results_print_number(points_and_kept_b);
		}
		ram.results_print_place += 9u;
		box = AFTER(box, 2);
		boxes_left_before = ram.results_boxes_left;
		ram.results_boxes_left = boxes_left_before - 1u;
	} while (boxes_left_before != 1u);
	command = 0x801u;
	vector_queue_sound(command);
	players_done = ram.results_counts_done;
	bonus_results_read_places();
	if (players_done == 4u)
	{
		ram.bonus_results_state_and_timer = 0u;
		results_done = 1u;
		return results_done;
	}
	results_done = 0u;
	return results_done;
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
	uint8_t look = 0, look_2 = 0, place = 0, placed = 0, players_left = 0, result = 0;
	uint16_t box_text = 0, box_x = 0, kind = 0;
	struct object *box = NULL, *object = NULL;
	uint8_t players_left_before = 0, boxes_left_before = 0;
	uint32_t kind_halfword = 0;

	ram.placed_sign = sign_kind;
	ram.placed_count = 0u;
	ram.placed_result = 0u;
	players_left = 4u;
	object = OBJECT_NUMBER(0);
	do
	{
		result = object->type;
		if (result < ram.results_last_result && ram.placed_result <= result)
		{
			ram.placed_count++;
			ram.placed_result = result;
		}
		object = AFTER(object, 2);
		players_left_before = players_left;
		players_left = players_left_before - 1u;
	} while (players_left_before != 1u);
	if (ram.placed_count == 0u)
		return;
	ram.results_last_result = ram.placed_result;
	ram.placed_count = 0u;
	ram.placed_result = 4u;
	box = OBJECT_NUMBER(14);
	box_x = 0x78u;
	do
	{
		look = box->bonus_results.look;
		ram.placed_count++;
		if ((uint8_t)AFTER(box, -14)->type == ram.results_last_result)
		{
			box->flags = 0x80u;
			AFTER(box, 1)->flags = 0x80u;
			box->x = box_x;
			AFTER(box, 1)->x = box_x;
			box->y = 0x60u;
			AFTER(box, 1)->y = 0x60u;
			box->z = 0xD0u;
			AFTER(box, 1)->z = 0xD0u;
			kind = ram.placed_sign;
			box->kind = (uint8_t)(kind >> 8u);
			box->animation = (uint8_t)kind;
			kind_halfword = kind + 5u;
			AFTER(box, 1)->kind = (uint8_t)(kind_halfword >> 8u);
			AFTER(box, 1)->animation = (uint8_t)kind_halfword;
			box->bonus_results.hop = 0x1Fu;
			box->blocked = 0xAu;
			place = ram.results_place;
			if (look == 3u)
			{
				box_text = bonus_result_player_text_ADDRESS;
				if ((uint8_t)AFTER(box, -14)->type == 0u)
				{
					box_text = bonus_result_absent_text_ADDRESS;
					box->bonus_results.no_points = 1u;
					place = 4u;
				}
			}
			else
				box_text = bonus_result_text_ADDRESS;
			box->bonus_results.text = box_text;
			box->bonus_results.place = place;
			look_2 = look;
			box_x = bonus_results_draw_box(box_x, box, look_2);
			AFTER(box, -14)->type++;
			ram.results_boxes_placed++;
		}
		box = AFTER(box, 2);
		box_x += 0x48u;
		boxes_left_before = ram.placed_result;
		ram.placed_result = boxes_left_before - 1u;
	} while (boxes_left_before != 1u);
	placed = ram.results_boxes_placed;
	if (placed == ram.placed_count)
		placed = 5u;
	else
		placed++;
	ram.bonus_results_state_and_timer = ((uint32_t)placed << 8) | 0xEu;
	ram.results_place++;
}

/* The bonuses: keeps the row of the players' portraits (an absent player's sign instead) at the given
   place. */
void bonus_show_player_portraits(void)
{
	uint8_t look = 0, old_look = 0, player_bits = 0;
	uint16_t kind = 0;
	struct object *portrait = NULL;
	uint8_t player_bits_left = 0, portrait_kind = 0, saved_portrait_animation = 0;
	uint8_t current_look = 0, look_before = 0, state = 0;
	uint16_t portrait_offset = 0, portrait_x = 0, portrait_y = 0;

	ram.bonus_portrait_player = 0u;
	portrait = OBJECT_NUMBER(14);
	player_bits = ram.players_playing;
	do
	{
		player_bits_left = player_bits;
		current_look = portrait->bonus_results.look;
		old_look = current_look;
		if (current_look != 0u)
		{
			look_before = old_look;
			old_look = look_before - 1u;
			if (look_before != 1u)
			{
				if (old_look != 1u)
				{
					if (portrait->kind != 0xEu)
					{
						state = portrait->state;
						portrait->state = state - 1u;
						if (state == 1u)
							portrait->flags = 0u;
					}
				}
				else if (ram.bonus_results_state == 0u && (player_bits & 1u) != 0u)
				{
					kind = 0xEC2u;
					look = 1u;
					portrait->bonus_results.look = look;
					portrait->kind = (uint8_t)(kind >> 8u);
					portrait->animation = (uint8_t)kind;
					portrait->flags = 0x80u;
					portrait_offset = ram.bonus_portrait_player * 0x48u;
					portrait_x = portrait_offset + ram.bonus_draw_x;
					portrait->x = portrait_x;
					portrait_y = ram.bonus_draw_y;
					portrait->y = portrait_y;
					portrait->z = 0u;
				}
			}
		}
		else if ((player_bits & 1u) != 0u)
		{
			portrait->state = 0xFFu;
			portrait_kind = ram.bonus_portrait_player + 0xAu;
			saved_portrait_animation = ram.portrait_animation;
			kind = ((uint32_t)portrait_kind << 8) | saved_portrait_animation;
			look = 3u;
			portrait->bonus_results.look = look;
			portrait->kind = (uint8_t)(kind >> 8u);
			portrait->animation = (uint8_t)kind;
			portrait->flags = 0x80u;
			portrait_offset = ram.bonus_portrait_player * 0x48u;
			portrait_x = portrait_offset + ram.bonus_draw_x;
			portrait->x = portrait_x;
			portrait_y = ram.bonus_draw_y;
			portrait->y = portrait_y;
			portrait->z = 0u;
		}
		else
		{
			kind = 0xEAEu;
			look = 2u;
			portrait->bonus_results.look = look;
			portrait->kind = (uint8_t)(kind >> 8u);
			portrait->animation = (uint8_t)kind;
			portrait->flags = 0x80u;
			portrait_offset = ram.bonus_portrait_player * 0x48u;
			portrait_x = portrait_offset + ram.bonus_draw_x;
			portrait->x = portrait_x;
			portrait_y = ram.bonus_draw_y;
			portrait->y = portrait_y;
			portrait->z = 0u;
		}
		player_bits = player_bits_left >> 1;
		portrait = AFTER(portrait, 2);
		ram.bonus_portrait_player++;
	} while (ram.bonus_portrait_player != 4u);
}

/* The bonuses' results: types a box's text one letter every 4 frames into the tile RAM ('$' moves, '%'
   prints the points). */
void bonus_results_type_text(struct object *box)
{
	uint8_t character = 0, points = 0, text_wait = 0;
	uint16_t text = 0;
	uint8_t text_wait_2 = 0, text_byte = 0;
	uint16_t character_place = 0, move_place = 0, cursor_move = 0;
	struct object *tile_place = NULL;

	if ((int8_t)box->bonus_results.text_wait >= 0)
	{
		text_wait_2 = box->bonus_results.text_wait;
		box->bonus_results.text_wait = text_wait_2 - 1u;
		if (text_wait_2 != 1u)
			return;
		for (;;)
		{
			character_place = box->bonus_results.text;
			text = character_place + 1u;
			text_byte = SCRIPT_OPERAND(character_place);
			character = text_byte;
			if (text_byte == 0u)
			{
				text_wait = 0xFFu;
				box->bonus_results.text_wait = text_wait;
				return;
			}
			if (character != 0x24u)
				break;
			move_place = text;
			cursor_move = SCRIPT_OPERAND_16(move_place);
			box->bonus_results.text = move_place + 2u;
			box->bonus_results.text_cursor += cursor_move;
		}
		box->bonus_results.text = text;
		if (character == 0x25u)
		{
			points = ram.results_number;
			ram.results_print_place = box->bonus_results.text_cursor;
			bonus_results_print_number(points);
		}
		else
		{
			tile_place = OBJECT(box->bonus_results.text_cursor);
			tile_place->flags = character - 0x30u;
			box->bonus_results.text_cursor = ADDRESS(tile_place) + 1u;
		}
		text_wait = 4u;
		box->bonus_results.text_wait = text_wait;
	}
}

/* The bonuses' results: writes the given number as up to three digits. */
void bonus_results_print_number(uint8_t number)
{
	uint8_t hundreds = 0, tens = 0;
	uint16_t place = 0;
	uint16_t tens_place = 0, hundreds_place = 0;

	place = ram.results_print_place + 1u;
	if (number < 0xAu)
	{
		io_write8(place, number);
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
		tens_place = place;
		mem_write8(tens_place, tens);
		mem_write8(tens_place + 1u, number);
		return;
	}
	number -= 0x64u;
	hundreds = 1u;
	if (number >= 0x64u)
	{
		number -= 0x64u;
		hundreds++;
	}
	hundreds_place = place;
	place = hundreds_place + 1u;
	io_write8(hundreds_place, hundreds);
	tens = 0u;
	while (number >= 0xAu)
	{
		number -= 0xAu;
		tens++;
	}
	tens_place = place;
	mem_write8(tens_place, tens);
	mem_write8(tens_place + 1u, number);
}

/* The bonuses: the number of the first player in the game. */
void bonus_first_player_in_game(uint16_t *p_first_player, uint32_t *p_no_player)
{
	uint32_t no_player = *p_no_player;
	uint8_t player_bits = 0;
	uint8_t bits_before = 0, slots_left_before = 0, first_player_number = 0;

	player_bits = ram.players_playing;
	ram.first_player_slots_left = 4u;
	do
	{
		bits_before = player_bits;
		player_bits = bits_before >> 1;
		if (bits_before & 1u)
			break;
		slots_left_before = ram.first_player_slots_left;
		ram.first_player_slots_left = slots_left_before - 1u;
	} while (slots_left_before != 1u);
	first_player_number = 4u - ram.first_player_slots_left;
	no_player = first_player_number >> 7;
	*p_first_player = ((uint32_t)first_player_number << 8) | player_bits;
	*p_no_player = no_player;
}

/* The bonuses' results: draws a player's box of tiles under its sign (taller for a player in the game). */
uint16_t bonus_results_draw_box(uint16_t box_x, struct object *box, uint8_t look)
{
	uint8_t colour = 0, rows = 0, rows_left = 0;
	uint16_t box_tiles = 0, count = 0, tiles = 0;
	uint8_t colour_or_rows = 0, first_tile_high = 0, first_tile_low = 0;
	uint16_t saved_box_x = 0, box_start = 0;
	uint8_t tile_rows_before = 0, colour_rows_before = 0;
	uint16_t screen_x = 0, tile_column = 0, first_tile = 0;

	saved_box_x = box_x;
	colour = 0xB2u;
	if (look != 3u)
		colour = 0xF2u;
	colour_or_rows = colour;
	box_start = box_x;
	screen_x = box_start - io_read16(0xA0u);
	tile_column = screen_x >> 3;
	first_tile = tile_column + 0x22C0u;
	first_tile_high = first_tile >> 8;
	first_tile_low = first_tile;
	tiles = ((uint32_t)first_tile_high << 8) | first_tile_low;
	colour = colour_or_rows;
	rows = 7u;
	if ((uint8_t)AFTER(box, -14)->type == 0u)
		rows = 4u;
	colour_or_rows = rows;
	rows_left = colour_or_rows;
	box_tiles = bonus_result_box_tiles_ADDRESS;
	box_start = tiles;
	do
	{
		count = 8u;
		while (count != 0u)
		{
			mem_write8(tiles, mem_read8(box_tiles));
			box_tiles++;
			tiles++;
			count--;
		}
		tiles += 0x38u;
		tile_rows_before = rows_left;
		rows_left = tile_rows_before - 1u;
	} while (tile_rows_before != 1u);
	tiles = box_start - 0x2000u;
	rows_left = colour_or_rows;
	do
	{
		count = 8u;
		while (count != 0u)
		{
			mem_write8(tiles, colour);
			tiles++;
			count--;
		}
		tiles += 0x38u;
		colour_rows_before = rows_left;
		rows_left = colour_rows_before - 1u;
	} while (colour_rows_before != 1u);
	box_x = saved_box_x;
	return box_x;
}
