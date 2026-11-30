/**
 *    Name:        bonus/results.c
 *    Description: the bonuses' READY and GO signs, the ranking of the results and the portraits row
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-11-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* The bonuses: shows the READY sign for 160 frames, with its voice (3F32). */
void bonus_show_ready_4p(void)
{
	uint16_t command = 0, object = 0;

	object = OBJECT_ADDRESS(30);
	if ((OBJECT(OBJECT_ADDRESS(30))->flags & 0x80u) == 0u)
	{
		OBJECT(object)->flags = 0x80u;
		OBJECT(object)->x = 0xE8u;
		OBJECT(object)->y = 0x11Cu;
		OBJECT(object)->type = 0;
		OBJECT(object)->state = 0xA0u;
		OBJECT(object)->kind = 0xEu;
		OBJECT(object)->animation = 0x86u;
		command = 0x3F32u;
		vector_queue_sound_4p(command);
	}
}

/* The bonuses: shows the READY sign for 160 frames, with its voice (3F32). */
void bonus_show_ready_2p(void)
{
	uint16_t command = 0, object = 0;

	object = OBJECT_ADDRESS(30);
	if ((OBJECT(OBJECT_ADDRESS(30))->flags & 0x80u) == 0u)
	{
		OBJECT(object)->flags = 0x80u;
		OBJECT(object)->x = 0xE8u;
		OBJECT(object)->y = 0x9Cu;
		OBJECT(object)->z = 0x80u;
		OBJECT(object)->type = 0;
		OBJECT(object)->state = 0xA0u;
		OBJECT(object)->kind = 0xEu;
		OBJECT(object)->animation = 0x86u;
		command = 0x3F32u;
		vector_queue_sound_4p(command);
	}
}

/* The bonuses: shows the READY sign for 160 frames, with its voice (3F32). */
void bonus_show_ready_2pj(void)
{
	uint32_t zero = 0, negative = 0, overflow = 0, carry = 0;
	uint16_t command = 0, object = 0;

	object = OBJECT_ADDRESS(30);
	if ((OBJECT(OBJECT_ADDRESS(30))->flags & 0x80u) == 0u)
	{
		OBJECT(object)->flags = 0x80u;
		OBJECT(object)->x = 0xE8u;
		OBJECT(object)->y = 0x9Cu;
		OBJECT(object)->z = 0x80u;
		OBJECT(object)->type = 0;
		OBJECT(object)->state = 0xA0u;
		OBJECT(object)->kind = 0xEu;
		OBJECT(object)->animation = 0x86u;
		command = 0x3F32u;
		vector_queue_sound_2pj(command, &zero, &negative, &overflow, &carry);
	}
}

/* The bonuses: when READY's time runs out, shows GO with its voice (3F33); carry once it is gone. */
void bonus_show_go_4p(void)
{
	uint16_t command = 0, go_frames = 0, object = 0;
	uint16_t type = 0, type_2 = 0;
	uint32_t type_halfword = 0;

	object = OBJECT_ADDRESS(30);
	type = (((uint32_t)(uint8_t)OBJECT(OBJECT_ADDRESS(30))->type << 8u) | OBJECT(OBJECT_ADDRESS(30))->state);
	go_frames = type;
	if (type == 0u)
		return;
	if (go_frames == 0xA0u)
	{
		command = 0x3F33u;
		vector_queue_sound_4p(command);
	}
	type_2 = (((uint32_t)(uint8_t)OBJECT(object)->type << 8u) | OBJECT(object)->state);
	type_halfword = type_2 - 1u;
	OBJECT(object)->type = (uint8_t)(type_halfword >> 8u);
	OBJECT(object)->state = (uint8_t)type_halfword;
	if (type_2 != 1u)
	{
		OBJECT(object)->x = 0xE8u;
		OBJECT(object)->y = 0x11Cu;
		OBJECT(object)->kind = 0xEu;
		OBJECT(object)->animation = 0x87u;
		return;
	}
	OBJECT(object)->flags = 0u;
	OBJECT(object)->x = 0u;
	OBJECT(object)->y = 0u;
}

/* The bonuses: when READY's time runs out, shows GO with its voice (3F33); carry once it is gone. */
void bonus_show_go_2p(void)
{
	uint16_t command = 0, go_frames = 0, object = 0;
	uint16_t type = 0, type_2 = 0;
	uint32_t type_halfword = 0;

	object = OBJECT_ADDRESS(30);
	type = (((uint32_t)(uint8_t)OBJECT(OBJECT_ADDRESS(30))->type << 8u) | OBJECT(OBJECT_ADDRESS(30))->state);
	go_frames = type;
	if (type == 0u)
		return;
	if (go_frames == 0xA0u)
	{
		command = 0x3F33u;
		vector_queue_sound_4p(command);
	}
	type_2 = (((uint32_t)(uint8_t)OBJECT(object)->type << 8u) | OBJECT(object)->state);
	type_halfword = type_2 - 1u;
	OBJECT(object)->type = (uint8_t)(type_halfword >> 8u);
	OBJECT(object)->state = (uint8_t)type_halfword;
	if (type_2 != 1u)
	{
		OBJECT(object)->x = 0xE8u;
		OBJECT(object)->y = 0x9Cu;
		OBJECT(object)->z = 0x80u;
		OBJECT(object)->kind = 0xEu;
		OBJECT(object)->animation = 0x87u;
		return;
	}
	OBJECT(object)->flags = 0u;
	OBJECT(object)->x = 0u;
	OBJECT(object)->y = 0u;
}

/* The bonuses: when READY's time runs out, shows GO with its voice (3F33); carry once it is gone. */
void bonus_show_go_2pj(void)
{
	uint32_t zero = 0, negative = 0, overflow = 0, carry = 0;
	uint16_t command = 0, go_frames = 0, object = 0;
	uint16_t type = 0, type_2 = 0;
	uint32_t type_halfword = 0;

	object = OBJECT_ADDRESS(30);
	type = (((uint32_t)(uint8_t)OBJECT(OBJECT_ADDRESS(30))->type << 8u) | OBJECT(OBJECT_ADDRESS(30))->state);
	go_frames = type;
	if (type == 0u)
		return;
	if (go_frames == 0xA0u)
	{
		command = 0x3F33u;
		vector_queue_sound_2pj(command, &zero, &negative, &overflow, &carry);
	}
	type_2 = (((uint32_t)(uint8_t)OBJECT(object)->type << 8u) | OBJECT(object)->state);
	type_halfword = type_2 - 1u;
	OBJECT(object)->type = (uint8_t)(type_halfword >> 8u);
	OBJECT(object)->state = (uint8_t)type_halfword;
	if (type_2 != 1u)
	{
		OBJECT(object)->x = 0xE8u;
		OBJECT(object)->y = 0x9Cu;
		OBJECT(object)->z = 0x80u;
		OBJECT(object)->kind = 0xEu;
		OBJECT(object)->animation = 0x87u;
		return;
	}
	OBJECT(object)->flags = 0u;
	OBJECT(object)->x = 0u;
	OBJECT(object)->y = 0u;
}

/* The bonuses' results by their state: the places one after the other, then the points counted up; carry
   when done. */
void bonus_results(uint16_t *p_state_table, uint16_t *p_state_and_frames, uint32_t *p_results_done)
{
	uint16_t state_and_frames = (uint16_t)*p_state_and_frames;
	uint32_t results_done = *p_results_done;
	uint16_t state_table = 0;
	uint8_t state_number = 0;

	state_number = io_read8(bonus_results_state);
	state_table = bonus_results_states_ADDRESS;
	switch ((int8_t)(uint8_t)((uint32_t)state_number << 1))
	{
	case 0:
		bonus_results_start(&state_table, &state_and_frames, &results_done);
		break;
	case 2:
		bonus_results_first(&state_table, &state_and_frames, &results_done);
		break;
	case 4:
		bonus_results_second(&state_table, &state_and_frames, &results_done);
		break;
	case 6:
		bonus_results_third(&state_table, &state_and_frames, &results_done);
		break;
	case 8:
		bonus_results_fourth(&state_table, &state_and_frames, &results_done);
		break;
	case 10:
		bonus_results_wait(&state_table, &state_and_frames, &results_done);
		break;
	case 12:
		bonus_results_wait_count(&state_table, &state_and_frames, &results_done);
		break;
	case 14:
		bonus_results_count_points(&state_table, &state_and_frames, &results_done);
		break;
	}
	*p_state_table = state_table;
	*p_state_and_frames = state_and_frames;
	*p_results_done = results_done;
}

/* The bonuses' results: prepares the four result boxes, then ranks the winners. */
void bonus_results_start_4p(uint16_t *p_state_table, uint16_t *p_state_and_frames, uint32_t *p_results_done)
{
	uint32_t results_done = *p_results_done;
	uint16_t d = 0, object = 0, parent = 0, x = 0;
	uint8_t boxes_left_before = 0, old_boxes_placed = 0;

	io_write8(bonus_results_state, 1u);
	io_write8(results_last_result, 0xFFu);
	results_boxes_left = 4u;
	object = OBJECT_ADDRESS(14);
	parent = 0x2310u;
	results_print_place = 0x2310u;
	do
	{
		OBJECT(object)->parameter = 0u;
		OBJECT(object)->blocked = 0u;
		OBJECT(object)->parent = parent;
		parent += 9u;
		OBJECT(object)->enemy_class = -1;
		object += 0xC0u;
		boxes_left_before = results_boxes_left;
		results_boxes_left = boxes_left_before - 1u;
	} while (boxes_left_before != 1u);
	io_write8(results_place, 1u);
	old_boxes_placed = io_read8(results_boxes_placed);
	io_write8(results_boxes_placed, 0u);
	*p_state_table = x;
	*p_state_and_frames = d;
	bonus_results_first(p_state_table, p_state_and_frames, &results_done);
	*p_results_done = results_done;
}

/* The bonuses' results: prepares the four result boxes, then ranks the winners. */
void bonus_results_start_2p(uint16_t *p_state_table, uint16_t *p_state_and_frames, uint32_t *p_results_done)
{
	uint32_t results_done = *p_results_done;
	uint8_t a = 0, b = 0;
	uint16_t d = 0, object = 0, x = 0;
	uint8_t stack = 0;
	uint8_t old_boxes_placed = 0;
	uint16_t t1 = 0;

	io_write8(bonus_results_state, 1u);
	io_write8(results_last_result, 0xFFu);
	object = OBJECT_ADDRESS(14);
	a = 0u;
	do
	{
		stack = a;
		d = ((uint32_t)a << 8) | 9u;
		d = bonus_character_seat_times(d);
		a = (uint8_t)(d >> 8);
		b = (uint8_t)d;
		t1 = (((uint32_t)a << 8) | b) + 0x2310u;
		OBJECT(object)->parent = t1;
		OBJECT(object)->enemy_class = -1;
		OBJECT(object)->parameter = 0u;
		OBJECT(object)->blocked = 0u;
		object += 0xC0u;
		a = stack + 1u;
	} while (a != 4u);
	io_write8(results_place, 1u);
	old_boxes_placed = io_read8(results_boxes_placed);
	io_write8(results_boxes_placed, 0u);
	*p_state_table = x;
	*p_state_and_frames = d;
	bonus_results_first(p_state_table, p_state_and_frames, &results_done);
	*p_results_done = results_done;
}

/* The bonuses' results: puts the winners (first place sign). */
void bonus_results_first(uint16_t *p_sign_kind, uint16_t *p_state_and_frames, uint32_t *p_results_done)
{
	uint32_t results_done = *p_results_done;
	uint16_t sign_kind = 0, state_and_frames = 0;

	sign_kind = 0xE8Bu;
	bonus_results_place_next(&sign_kind, &state_and_frames);
	*p_sign_kind = sign_kind;
	*p_state_and_frames = state_and_frames;
	bonus_results_animate(p_sign_kind, p_state_and_frames, &results_done);
	*p_results_done = results_done;
}

/* The bonuses' results: after a wait, puts the players in second place. */
void bonus_results_second(uint16_t *p_sign_kind, uint16_t *p_state_and_frames, uint32_t *p_results_done)
{
	uint16_t sign_kind = (uint16_t)*p_sign_kind;
	uint16_t state_and_frames = (uint16_t)*p_state_and_frames;
	uint32_t results_done = *p_results_done;
	uint8_t results_frames_left = 0, expired_frames = 0;

	results_frames_left = io_read8(bonus_results_timer);
	io_write8(bonus_results_timer, results_frames_left - 1u);
	if (results_frames_left != 1u)
		bonus_results_animate(&sign_kind, &state_and_frames, &results_done);
	else
	{
		expired_frames = io_read8(bonus_results_timer);
		io_write8(bonus_results_timer, expired_frames + 1u);
		sign_kind = 0xE8Cu;
		bonus_results_place_next(&sign_kind, &state_and_frames);
		bonus_results_animate(&sign_kind, &state_and_frames, &results_done);
	}
	*p_sign_kind = sign_kind;
	*p_state_and_frames = state_and_frames;
	*p_results_done = results_done;
}

/* The bonuses' results: after a wait, puts the players in third place. */
void bonus_results_third(uint16_t *p_sign_kind, uint16_t *p_state_and_frames, uint32_t *p_results_done)
{
	uint16_t sign_kind = (uint16_t)*p_sign_kind;
	uint16_t state_and_frames = (uint16_t)*p_state_and_frames;
	uint32_t results_done = *p_results_done;
	uint8_t results_frames_left = 0, expired_frames = 0;

	results_frames_left = io_read8(bonus_results_timer);
	io_write8(bonus_results_timer, results_frames_left - 1u);
	if (results_frames_left != 1u)
		bonus_results_animate(&sign_kind, &state_and_frames, &results_done);
	else
	{
		expired_frames = io_read8(bonus_results_timer);
		io_write8(bonus_results_timer, expired_frames + 1u);
		sign_kind = 0xE8Du;
		bonus_results_place_next(&sign_kind, &state_and_frames);
		bonus_results_animate(&sign_kind, &state_and_frames, &results_done);
	}
	*p_sign_kind = sign_kind;
	*p_state_and_frames = state_and_frames;
	*p_results_done = results_done;
}

/* The bonuses' results: after a wait, puts the players in fourth place. */
void bonus_results_fourth(uint16_t *p_sign_kind, uint16_t *p_state_and_frames, uint32_t *p_results_done)
{
	uint16_t sign_kind = (uint16_t)*p_sign_kind;
	uint16_t state_and_frames = (uint16_t)*p_state_and_frames;
	uint32_t results_done = *p_results_done;
	uint8_t results_frames_left = 0, expired_frames = 0;

	results_frames_left = io_read8(bonus_results_timer);
	io_write8(bonus_results_timer, results_frames_left - 1u);
	if (results_frames_left != 1u)
		bonus_results_animate(&sign_kind, &state_and_frames, &results_done);
	else
	{
		expired_frames = io_read8(bonus_results_timer);
		io_write8(bonus_results_timer, expired_frames + 1u);
		sign_kind = 0xE8Eu;
		bonus_results_place_next(&sign_kind, &state_and_frames);
		bonus_results_animate(&sign_kind, &state_and_frames, &results_done);
	}
	*p_sign_kind = sign_kind;
	*p_state_and_frames = state_and_frames;
	*p_results_done = results_done;
}

/* The bonuses' results: waits before counting the points. */
void bonus_results_wait(uint16_t *p_hop_speed_table, uint16_t *p_state_and_frames, uint32_t *p_results_done)
{
	uint16_t hop_speed_table = (uint16_t)*p_hop_speed_table;
	uint16_t state_and_frames = (uint16_t)*p_state_and_frames;
	uint32_t results_done = *p_results_done;
	uint8_t results_frames_left = 0;

	results_frames_left = io_read8(bonus_results_timer);
	io_write8(bonus_results_timer, results_frames_left - 1u);
	if (results_frames_left != 1u)
		bonus_results_animate(&hop_speed_table, &state_and_frames, &results_done);
	else
	{
		state_and_frames = 0x63Cu;
		io_write16(bonus_results_state, 0x63Cu);
		bonus_results_animate(&hop_speed_table, &state_and_frames, &results_done);
	}
	*p_hop_speed_table = hop_speed_table;
	*p_state_and_frames = state_and_frames;
	*p_results_done = results_done;
}

/* The bonuses' results: a last short wait before the points. */
void bonus_results_wait_count(uint16_t *p_hop_speed_table, uint16_t *p_state_and_frames, uint32_t *p_results_done)
{
	uint16_t hop_speed_table = (uint16_t)*p_hop_speed_table;
	uint16_t state_and_frames = (uint16_t)*p_state_and_frames;
	uint32_t results_done = *p_results_done;
	uint8_t results_frames_left = 0;

	results_frames_left = io_read8(bonus_results_timer);
	io_write8(bonus_results_timer, results_frames_left - 1u);
	if (results_frames_left != 1u)
		bonus_results_animate(&hop_speed_table, &state_and_frames, &results_done);
	else
	{
		state_and_frames = 0x704u;
		io_write16(bonus_results_state, 0x704u);
		bonus_results_animate(&hop_speed_table, &state_and_frames, &results_done);
	}
	*p_hop_speed_table = hop_speed_table;
	*p_state_and_frames = state_and_frames;
	*p_results_done = results_done;
}

/* The bonuses' results: types each box's text, makes the newly placed ones hop and reads the places. */
void bonus_results_animate(uint16_t *p_hop_speed_table, uint16_t *p_state_and_frames, uint32_t *p_results_done)
{
	uint16_t hop_speed_table = (uint16_t)*p_hop_speed_table;
	uint16_t state_and_frames = (uint16_t)*p_state_and_frames;
	uint32_t results_done = *p_results_done;
	uint8_t hop = 0, z_speed = 0;
	uint16_t box = 0;
	uint8_t blocked = 0, blocked_2 = 0, hop_2 = 0, hop_3 = 0, boxes_left_before = 0;

	results_typed_boxes_left = 4u;
	box = OBJECT_ADDRESS(14);
	do
	{
		blocked = OBJECT(box)->blocked;
		if (blocked != 0u)
		{
			blocked_2 = OBJECT(box)->blocked;
			OBJECT(box)->blocked = blocked_2 - 1u;
			if (blocked_2 == 1u)
				OBJECT(box)->bonus_results.text_wait = 4u;
		}
		results_number = 0u;
		state_and_frames = bonus_results_type_text(box, state_and_frames);
		hop_2 = OBJECT(box)->bonus_results.hop;
		hop = hop_2;
		if (hop_2 != 0u)
		{
			hop_3 = OBJECT(box)->bonus_results.hop;
			OBJECT(box)->bonus_results.hop = hop_3 - 1u;
			hop_speed_table = bonus_results_hop_speeds_ADDRESS;
			z_speed = bonus_results_hop_speeds[(int8_t)hop];
			OBJECT(box)->z_speed = (OBJECT(box)->z_speed & 0xFFu) | ((z_speed & 0xFFu) << 8u);
			OBJECT(box + 0x60u)->z_speed = (OBJECT(box + 0x60u)->z_speed & 0xFFu) | ((z_speed & 0xFFu) << 8u);
		}
		box += 0xC0u;
		boxes_left_before = results_typed_boxes_left;
		results_typed_boxes_left = boxes_left_before - 1u;
	} while (boxes_left_before != 1u);
	bonus_results_read_places();
	results_done = 0u;
	state_and_frames &= 0xFFu;
	*p_hop_speed_table = hop_speed_table;
	*p_state_and_frames = state_and_frames;
	*p_results_done = results_done;
}

/* The bonuses' results: counts each player's points up on its box with a tick sound, a sound when it is
   done; carry when all are. */
void bonus_results_count_points_4p(uint16_t *p_next_print_place, uint16_t *p_state_and_frames, uint32_t *p_results_done)
{
	uint16_t next_print_place = (uint16_t)*p_next_print_place;
	uint8_t state_and_frames = (uint8_t)*p_state_and_frames;
	uint32_t results_done = *p_results_done;
	uint8_t players_done = 0, points_shown = 0;
	uint16_t box = 0, command = 0, d = 0, d_2 = 0;
	uint8_t results_frames_left = 0, points_shown_2 = 0, target_dy = 0, target_dy_2 = 0, look = 0, boxes_left_before = 0;

	players_done = (uint8_t)state_and_frames;
	results_frames_left = io_read8(bonus_results_timer);
	io_write8(bonus_results_timer, results_frames_left - 1u);
	if (results_frames_left != 1u)
	{
		results_done = 0u;
		d_2 = players_done;
	}
	else
	{
		io_write8(bonus_results_timer, 4u);
		results_boxes_left = 4u;
		box = OBJECT_ADDRESS(14);
		results_print_place = 0x2411u;
		results_counts_done = 0u;
		do
		{
			points_shown_2 = OBJECT(box)->bonus_results.points_shown;
			points_shown = points_shown_2 + 1u;
			if (points_shown == (uint8_t)OBJECT(box - 0x540u)->type)
			{
				results_counts_done++;
				target_dy = (uint8_t)(OBJECT(box)->target_dy >> 8u);
				if (target_dy == 0u)
				{
					players_done = 1u;
					command = 0xA01u;
					vector_queue_sound_4p(command);
					target_dy_2 = (uint8_t)(OBJECT(box)->target_dy >> 8u);
					OBJECT(box)->target_dy = (OBJECT(box)->target_dy & 0xFFu) | ((target_dy_2 + 1u & 0xFFu) << 8u);
				}
			}
			else
			{
				OBJECT(box)->bonus_results.points_shown = points_shown;
				d = ((uint32_t)points_shown << 8) | players_done;
				d = bonus_results_print_number_4p(d);
				players_done = (uint8_t)d;
				look = OBJECT(box)->bonus_results.look;
			}
			next_print_place = results_print_place + 9u;
			results_print_place = next_print_place;
			box += 0xC0u;
			boxes_left_before = results_boxes_left;
			results_boxes_left = boxes_left_before - 1u;
		} while (boxes_left_before != 1u);
		command = 0x801u;
		vector_queue_sound_4p(command);
		players_done = results_counts_done;
		bonus_results_read_places();
		if (players_done == 4u)
		{
			io_write16(bonus_results_state, 0u);
			results_done = 1u;
			d_2 = 0xFF00u;
		}
		else
		{
			results_done = 0u;
			d_2 = players_done;
		}
	}
	*p_next_print_place = next_print_place;
	*p_state_and_frames = d_2;
	*p_results_done = results_done;
}

/* The bonuses' results: counts each player's points up on its box with a tick sound, a sound when it is
   done; carry when all are. */
void bonus_results_count_points_2p(uint16_t *p_x, uint16_t *p_state_and_frames, uint32_t *p_results_done)
{
	uint16_t x = (uint16_t)*p_x;
	uint8_t state_and_frames = (uint8_t)*p_state_and_frames;
	uint32_t results_done = *p_results_done;
	uint8_t a = 0, b = 0, players_done = 0, points_shown = 0;
	uint16_t box = 0, command = 0, d = 0, d_2 = 0, number = 0;
	uint8_t stack = 0;
	uint8_t results_frames_left = 0, points_shown_2 = 0, target_dy = 0, target_dy_2 = 0;

	players_done = (uint8_t)state_and_frames;
	results_frames_left = io_read8(bonus_results_timer);
	io_write8(bonus_results_timer, results_frames_left - 1u);
	if (results_frames_left != 1u)
	{
		results_done = 0u;
		d_2 = players_done;
	}
	else
	{
		io_write8(bonus_results_timer, 4u);
		box = OBJECT_ADDRESS(14);
		results_counts_done = 0u;
		a = 0u;
		do
		{
			stack = a;
			d = ((uint32_t)a << 8) | 9u;
			d = bonus_character_seat_times(d);
			a = (uint8_t)(d >> 8);
			b = (uint8_t)d;
			x = 0x2411u + (((uint32_t)a << 8) | b);
			points_shown_2 = OBJECT(box)->bonus_results.points_shown;
			points_shown = points_shown_2 + 1u;
			if (points_shown == (uint8_t)OBJECT(box - 0x540u)->type)
			{
				results_counts_done++;
				target_dy = (uint8_t)(OBJECT(box)->target_dy >> 8u);
				if (target_dy == 0u)
				{
					command = 0xA01u;
					vector_queue_sound_4p(command);
					target_dy_2 = (uint8_t)(OBJECT(box)->target_dy >> 8u);
					OBJECT(box)->target_dy = (OBJECT(box)->target_dy & 0xFFu) | ((target_dy_2 + 1u & 0xFFu) << 8u);
				}
			}
			else
			{
				OBJECT(box)->bonus_results.points_shown = points_shown;
				results_print_place = x;
				number = ((uint32_t)points_shown << 8) | b;
				bonus_results_print_number_2p(number);
			}
			box += 0xC0u;
			a = stack + 1u;
		} while (a != 4u);
		command = 0x801u;
		vector_queue_sound_4p(command);
		players_done = results_counts_done;
		bonus_results_read_places();
		if (players_done == 4u)
		{
			io_write16(bonus_results_state, 0u);
			results_done = 1u;
			d_2 = 0xFF00u;
		}
		else
		{
			results_done = 0u;
			d_2 = players_done;
		}
	}
	*p_x = x;
	*p_state_and_frames = d_2;
	*p_results_done = results_done;
}

/* The bonuses' results: counts each player's points up on its box with a tick sound, a sound when it is
   done; carry when all are. */
void bonus_results_count_points_2pj(uint16_t *p_x, uint16_t *p_state_and_frames, uint32_t *p_results_done)
{
	uint16_t x = (uint16_t)*p_x;
	uint8_t state_and_frames = (uint8_t)*p_state_and_frames;
	uint32_t results_done = *p_results_done;
	uint32_t zero = 0, negative = 0, overflow = 0;
	uint8_t a = 0, b = 0, players_done = 0, points_shown = 0;
	uint16_t box = 0, box_text = 0, box_x = 0, command = 0, d = 0, d_2 = 0, number = 0, object = 0, points = 0, x_2 = 0;
	uint8_t stack = 0, stack_2 = 0;
	uint8_t results_frames_left = 0, points_shown_2 = 0, target_dy = 0, target_dy_2 = 0, look = 0, per_kind = 0, t1 = 0;
	uint16_t t2 = 0;

	players_done = (uint8_t)state_and_frames;
	results_frames_left = io_read8(bonus_results_timer);
	io_write8(bonus_results_timer, results_frames_left - 1u);
	if (results_frames_left != 1u)
	{
		results_done = 0u;
		d_2 = players_done;
	}
	else
	{
		io_write8(bonus_results_timer, 4u);
		box = OBJECT_ADDRESS(14);
		results_counts_done = 0u;
		a = 0u;
		do
		{
			stack = a;
			d = ((uint32_t)a << 8) | 9u;
			d = bonus_character_seat_times(d);
			a = (uint8_t)(d >> 8);
			b = (uint8_t)d;
			x = 0x2410u + (((uint32_t)a << 8) | b);
			points_shown_2 = OBJECT(box)->bonus_results.points_shown;
			points_shown = points_shown_2 + 1u;
			if (points_shown == (uint8_t)OBJECT(box - 0x540u)->type)
			{
				results_counts_done++;
				target_dy = (uint8_t)(OBJECT(box)->target_dy >> 8u);
				if (target_dy == 0u)
				{
					command = 0xA01u;
					vector_queue_sound_2pj(command, &zero, &negative, &overflow, &results_done);
					target_dy_2 = (uint8_t)(OBJECT(box)->target_dy >> 8u);
					OBJECT(box)->target_dy = (OBJECT(box)->target_dy & 0xFFu) | ((target_dy_2 + 1u & 0xFFu) << 8u);
				}
			}
			else
			{
				OBJECT(box)->bonus_results.points_shown = points_shown;
				results_print_place = x;
				number = ((uint32_t)points_shown << 8) | b;
				bonus_results_print_number_2pj(number);
				mem_write8(x + 3u, 0u);
				look = OBJECT(box)->bonus_results.look;
				if (look == 3u)
				{
					points = 1u;
					x = bonus_results_add_to_score(x, box, points);
				}
			}
			box += 0xC0u;
			a = stack + 1u;
		} while (a != 4u);
		d = 0x801u;
		vector_queue_sound_2pj(d, &zero, &negative, &overflow, &results_done);
		players_done = results_counts_done;
		bonus_results_read_places();
		if (players_done == 4u)
		{
			a = 0u;
			object = OBJECT_ADDRESS(14);
			do
			{
				per_kind = OBJECT(object)->per_kind_45;
				if (per_kind == 1u && bonus_seconds != 0u)
				{
					t1 = (uint8_t)OBJECT(object)->target_dy;
					if (t1 == 3u)
					{
						stack = a;
						d = (d & 0xFFu) | ((uint32_t)a << 8);
						d = bonus_character_seat_offset(d);
						a = (uint8_t)(d >> 8);
						b = (uint8_t)d;
						box_x = 0x78u + (((uint32_t)a << 8) | b);
						unk_48FA = 0x2640u;
						box_text = bonus_results_read_places_table_ADDRESS;
						bonus_results_draw_box_2pj(box_x, box_text, object);
						d = ((uint32_t)stack << 8) | 9u;
						d = bonus_character_seat_times(d);
						a = (uint8_t)(d >> 8);
						b = (uint8_t)d;
						x_2 = 0x2711u + (((uint32_t)a << 8) | b);
						b = bonus_seconds;
						t2 = x_2;
						x = t2 + 1u;
						io_write8(t2, b);
						stack_2 = ((((uint32_t)b << 1) << 1) << 1) << 1;
						b = (((bonus_frames >> 1) >> 1) >> 1) >> 1;
						mem_write8(x, b);
						d = b | stack_2;
						x = bonus_results_add_to_score(x, object, d);
						a = stack;
					}
				}
				object += 0xC0u;
				a++;
			} while (a != 4u);
			io_write16(bonus_results_state, 0u);
			results_done = 1u;
			d_2 = 0xFF00u;
		}
		else
		{
			results_done = 0u;
			d_2 = players_done;
		}
	}
	*p_x = x;
	*p_state_and_frames = d_2;
	*p_results_done = results_done;
}

/* The bonuses' results: keeps the four players' places (for bonus 1's flight waits). */
void bonus_results_read_places(void)
{
	results_marge_place = OBJECT(OBJECT_ADDRESS(14))->bonus_results.place;
	results_homer_place = OBJECT(OBJECT_ADDRESS(16))->bonus_results.place;
	results_bart_place = OBJECT(OBJECT_ADDRESS(18))->bonus_results.place;
	results_lisa_place = OBJECT(OBJECT_ADDRESS(20))->bonus_results.place;
}

/* The bonuses' results: finds the best result not placed yet and puts every player who has it in that
   place: its sign hops in and its box and text appear. */
void bonus_results_place_next_4p(uint16_t *p_sign_kind, uint16_t *p_state_and_frames)
{
	uint16_t sign_kind = (uint16_t)*p_sign_kind;
	uint8_t look = 0, look_2 = 0, place = 0, placed = 0, players_left = 0, result = 0;
	uint16_t box = 0, box_text = 0, kind = 0, object = 0, state_and_frames = 0;
	uint8_t type = 0, placed_before = 0, players_left_before = 0, look_3 = 0, result_to_place = 0, current_place = 0, old_boxes_placed = 0, boxes_left_before = 0, boxes_placed = 0, old_place = 0;
	uint32_t kind_halfword = 0;

	placed_sign = sign_kind;
	placed_count = 0u;
	placed_result = 0u;
	players_left = 4u;
	object = OBJECT_ADDRESS(0);
	do
	{
		type = OBJECT(object)->type;
		result = type;
		placed_before = io_read8(results_last_result);
		if (result < placed_before && placed_result <= result)
		{
			placed_count++;
			placed_result = result;
		}
		object += 0xC0u;
		players_left_before = players_left;
		players_left = players_left_before - 1u;
	} while (players_left_before != 1u);
	if (placed_count != 0u)
	{
		io_write8(results_last_result, placed_result);
		placed_count = 0u;
		placed_result = 4u;
		box = OBJECT_ADDRESS(14);
		sign_kind = 0x78u;
		do
		{
			look_3 = OBJECT(box)->bonus_results.look;
			look = look_3;
			placed_count++;
			result_to_place = io_read8(results_last_result);
			if ((uint8_t)OBJECT(box - 0x540u)->type == result_to_place)
			{
				OBJECT(box)->flags = 0x80u;
				OBJECT(box + 0x60u)->flags = 0x80u;
				OBJECT(box)->x = sign_kind;
				OBJECT(box + 0x60u)->x = sign_kind;
				OBJECT(box)->y = 0x60u;
				OBJECT(box + 0x60u)->y = 0x60u;
				OBJECT(box)->z = 0xD0u;
				OBJECT(box + 0x60u)->z = 0xD0u;
				kind = placed_sign;
				OBJECT(box)->kind = (uint8_t)(kind >> 8u);
				OBJECT(box)->animation = (uint8_t)kind;
				kind_halfword = kind + 5u;
				OBJECT(box + 0x60u)->kind = (uint8_t)(kind_halfword >> 8u);
				OBJECT(box + 0x60u)->animation = (uint8_t)kind_halfword;
				OBJECT(box)->bonus_results.hop = 0x1Fu;
				OBJECT(box)->blocked = 0xAu;
				current_place = io_read8(results_place);
				place = current_place;
				if (look == 3u)
				{
					box_text = bonus_result_player_text_ADDRESS_4p;
					if ((uint8_t)OBJECT(box - 0x540u)->type == 0u)
					{
						box_text = bonus_result_absent_text_ADDRESS_4p;
						OBJECT(box)->bonus_results.no_points = 1u;
						place = 4u;
					}
				}
				else
					box_text = bonus_result_text_ADDRESS_4p;
				OBJECT(box)->bonus_results.text = box_text;
				OBJECT(box)->bonus_results.place = place;
				look_2 = look;
				sign_kind = bonus_results_draw_box_4p(sign_kind, box_text, box, look_2);
				OBJECT(box - 0x540u)->type++;
				old_boxes_placed = io_read8(results_boxes_placed);
				io_write8(results_boxes_placed, old_boxes_placed + 1u);
			}
			box += 0xC0u;
			sign_kind += 0x48u;
			boxes_left_before = placed_result;
			placed_result = boxes_left_before - 1u;
		} while (boxes_left_before != 1u);
		boxes_placed = io_read8(results_boxes_placed);
		placed = boxes_placed;
		if (placed == placed_count)
			placed = 5u;
		else
			placed++;
		io_write16(bonus_results_state, ((uint32_t)placed << 8) | 0xEu);
		old_place = io_read8(results_place);
		io_write8(results_place, old_place + 1u);
		state_and_frames = ((uint32_t)placed << 8) | 0xEu;
	}
	else
		state_and_frames = ((uint32_t)players_left << 8) | result;
	*p_sign_kind = sign_kind;
	*p_state_and_frames = state_and_frames;
}

/* The bonuses' results: finds the best result not placed yet and puts every player who has it in that
   place: its sign hops in and its box and text appear. */
void bonus_results_place_next_2p(uint16_t *p_sign_kind, uint16_t *p_state_and_frames)
{
	uint16_t sign_kind = (uint16_t)*p_sign_kind;
	uint8_t state_and_frames = (uint8_t)*p_state_and_frames;
	uint8_t a = 0, b = 0, look = 0, place = 0, placed = 0, players_left = 0, result = 0;
	uint16_t box = 0, box_text = 0, d = 0, d_2 = 0, kind = 0, object = 0;
	uint8_t stack = 0, stack_2 = 0, stack_10003 = 0, stack_10004 = 0;
	uint8_t type = 0, placed_before = 0, players_left_before = 0, look_2 = 0, result_to_place = 0, current_place = 0, old_boxes_placed = 0, boxes_placed = 0, old_place = 0;
	uint16_t t1 = 0;
	uint32_t kind_halfword = 0;

	placed_sign = sign_kind;
	placed_count = 0u;
	placed_result = 0u;
	players_left = 4u;
	object = OBJECT_ADDRESS(0);
	do
	{
		type = OBJECT(object)->type;
		result = type;
		placed_before = io_read8(results_last_result);
		if (result < placed_before && placed_result <= result)
		{
			placed_count++;
			placed_result = result;
		}
		object += 0xC0u;
		players_left_before = players_left;
		players_left = players_left_before - 1u;
	} while (players_left_before != 1u);
	if (placed_count != 0u)
	{
		io_write8(results_last_result, placed_result);
		placed_count = 0u;
		b = 0u;
		box = OBJECT_ADDRESS(14);
		do
		{
			stack = b;
			look_2 = OBJECT(box)->bonus_results.look;
			look = look_2;
			placed_count++;
			result_to_place = io_read8(results_last_result);
			if ((uint8_t)OBJECT(box - 0x540u)->type == result_to_place)
			{
				stack_2 = look;
				d_2 = (state_and_frames & 0xFFu) | ((uint32_t)stack << 8);
				d_2 = bonus_character_seat_offset(d_2);
				a = (uint8_t)(d_2 >> 8);
				b = (uint8_t)d_2;
				t1 = (((uint32_t)a << 8) | b) + 0x78u;
				a = (uint8_t)(t1 >> 8);
				b = (uint8_t)t1;
				OBJECT(box)->x = ((uint32_t)a << 8) | b;
				OBJECT(box + 0x60u)->x = ((uint32_t)a << 8) | b;
				stack_10003 = a;
				stack_10004 = b;
				sign_kind = ((uint32_t)stack_10003 << 8) | stack_10004;
				b = stack_2;
				OBJECT(box)->flags = 0x80u;
				OBJECT(box + 0x60u)->flags = 0x80u;
				OBJECT(box)->y = 0x60u;
				OBJECT(box + 0x60u)->y = 0x60u;
				OBJECT(box)->z = 0xD0u;
				OBJECT(box + 0x60u)->z = 0xD0u;
				kind = placed_sign;
				OBJECT(box)->kind = (uint8_t)(kind >> 8u);
				OBJECT(box)->animation = (uint8_t)kind;
				kind_halfword = kind + 5u;
				OBJECT(box + 0x60u)->kind = (uint8_t)(kind_halfword >> 8u);
				OBJECT(box + 0x60u)->animation = (uint8_t)kind_halfword;
				OBJECT(box)->bonus_results.hop = 0x1Fu;
				OBJECT(box)->blocked = 0xAu;
				current_place = io_read8(results_place);
				place = current_place;
				if (b == 3u)
				{
					box_text = bonus_result_player_text_ADDRESS_2p;
					if ((uint8_t)OBJECT(box - 0x540u)->type == 0u)
					{
						box_text = bonus_result_absent_text_ADDRESS_2p;
						OBJECT(box)->bonus_results.no_points = 1u;
						place = 4u;
					}
				}
				else
					box_text = bonus_result_text_ADDRESS_2p;
				OBJECT(box)->bonus_results.text = box_text;
				OBJECT(box)->bonus_results.place = place;
				unk_48FA = 0x22C0u;
				state_and_frames = b;
				sign_kind = bonus_results_draw_box_2p(sign_kind, box, state_and_frames);
				OBJECT(box - 0x540u)->type++;
				old_boxes_placed = io_read8(results_boxes_placed);
				io_write8(results_boxes_placed, old_boxes_placed + 1u);
			}
			box += 0xC0u;
			b = stack + 1u;
		} while (b != 4u);
		boxes_placed = io_read8(results_boxes_placed);
		placed = boxes_placed;
		if (placed == placed_count)
			placed = 5u;
		else
			placed++;
		io_write16(bonus_results_state, ((uint32_t)placed << 8) | 0xEu);
		old_place = io_read8(results_place);
		io_write8(results_place, old_place + 1u);
		d = ((uint32_t)placed << 8) | 0xEu;
	}
	else
		d = ((uint32_t)players_left << 8) | result;
	*p_sign_kind = sign_kind;
	*p_state_and_frames = d;
}

/* The bonuses' results: finds the best result not placed yet and puts every player who has it in that
   place: its sign hops in and its box and text appear. */
void bonus_results_place_next_2pj(uint16_t *p_sign_kind, uint16_t *p_state_and_frames)
{
	uint16_t sign_kind = (uint16_t)*p_sign_kind;
	uint16_t state_and_frames = (uint16_t)*p_state_and_frames;
	uint8_t a = 0, b = 0, look = 0, place = 0, placed = 0, players_left = 0, result = 0;
	uint16_t box = 0, box_text = 0, kind = 0, object = 0;
	uint8_t stack = 0, stack_2 = 0, stack_10003 = 0, stack_10004 = 0;
	uint8_t type = 0, placed_before = 0, players_left_before = 0, look_2 = 0, result_to_place = 0, current_place = 0, old_boxes_placed = 0, boxes_placed = 0, old_place = 0;
	uint16_t t1 = 0;
	uint32_t kind_halfword = 0;

	placed_sign = sign_kind;
	placed_count = 0u;
	placed_result = 0u;
	players_left = 4u;
	object = OBJECT_ADDRESS(0);
	do
	{
		type = OBJECT(object)->type;
		result = type;
		placed_before = io_read8(results_last_result);
		if (result < placed_before && placed_result <= result)
		{
			placed_count++;
			placed_result = result;
		}
		object += 0xC0u;
		players_left_before = players_left;
		players_left = players_left_before - 1u;
	} while (players_left_before != 1u);
	if (placed_count != 0u)
	{
		io_write8(results_last_result, placed_result);
		placed_count = 0u;
		b = 0u;
		box = OBJECT_ADDRESS(14);
		do
		{
			stack = b;
			look_2 = OBJECT(box)->bonus_results.look;
			look = look_2;
			placed_count++;
			result_to_place = io_read8(results_last_result);
			if ((uint8_t)OBJECT(box - 0x540u)->type == result_to_place)
			{
				stack_2 = look;
				state_and_frames = (state_and_frames & 0xFFu) | ((uint32_t)stack << 8);
				state_and_frames = bonus_character_seat_offset(state_and_frames);
				a = (uint8_t)(state_and_frames >> 8);
				b = (uint8_t)state_and_frames;
				t1 = (((uint32_t)a << 8) | b) + 0x78u;
				a = (uint8_t)(t1 >> 8);
				b = (uint8_t)t1;
				OBJECT(box)->x = ((uint32_t)a << 8) | b;
				OBJECT(box + 0x60u)->x = ((uint32_t)a << 8) | b;
				stack_10003 = a;
				stack_10004 = b;
				sign_kind = ((uint32_t)stack_10003 << 8) | stack_10004;
				OBJECT(box)->flags = 0x80u;
				OBJECT(box + 0x60u)->flags = 0x80u;
				OBJECT(box)->y = 0x60u;
				OBJECT(box + 0x60u)->y = 0x60u;
				OBJECT(box)->z = 0xD0u;
				OBJECT(box + 0x60u)->z = 0xD0u;
				kind = placed_sign;
				OBJECT(box)->kind = (uint8_t)(kind >> 8u);
				OBJECT(box)->animation = (uint8_t)kind;
				kind_halfword = kind + 5u;
				OBJECT(box + 0x60u)->kind = (uint8_t)(kind_halfword >> 8u);
				OBJECT(box + 0x60u)->animation = (uint8_t)kind_halfword;
				OBJECT(box)->bonus_results.hop = 0x1Fu;
				OBJECT(box)->blocked = 0xAu;
				current_place = io_read8(results_place);
				place = current_place;
				if (stack_2 == 3u)
				{
					box_text = bonus_result_player_text_ADDRESS_2pj;
					if ((uint8_t)OBJECT(box - 0x540u)->type == 0u)
					{
						box_text = bonus_result_absent_text_ADDRESS_2pj;
						OBJECT(box)->bonus_results.no_points = 1u;
						place = 4u;
					}
				}
				else
					box_text = bonus_result_text_ADDRESS_2pj;
				OBJECT(box)->bonus_results.text = box_text;
				OBJECT(box)->bonus_results.place = place;
				unk_48FA = 0x22C0u;
				box_text = bonus_result_box_tiles_ADDRESS_2pj;
				sign_kind = bonus_results_draw_box_2pj(sign_kind, box_text, box);
				OBJECT(box - 0x540u)->type++;
				old_boxes_placed = io_read8(results_boxes_placed);
				io_write8(results_boxes_placed, old_boxes_placed + 1u);
			}
			box += 0xC0u;
			b = stack + 1u;
		} while (b != 4u);
		boxes_placed = io_read8(results_boxes_placed);
		placed = boxes_placed;
		if (placed == placed_count)
			placed = 5u;
		else
			placed++;
		io_write16(bonus_results_state, ((uint32_t)placed << 8) | 0xEu);
		old_place = io_read8(results_place);
		io_write8(results_place, old_place + 1u);
		state_and_frames = ((uint32_t)placed << 8) | 0xEu;
	}
	else
		state_and_frames = ((uint32_t)players_left << 8) | result;
	*p_sign_kind = sign_kind;
	*p_state_and_frames = state_and_frames;
}

/* The bonuses: keeps the row of the players' portraits (an absent player's sign instead) at the given
   place. */
void bonus_show_player_portraits_4p(void)
{
	uint8_t look = 0, old_look = 0, player_bits = 0;
	uint16_t kind = 0, portrait = 0;
	uint8_t player_bits_left = 0, portrait_kind = 0, saved_portrait_animation = 0;
	uint8_t current_look = 0, look_before = 0, kind_2 = 0, state = 0, results_state = 0;
	uint16_t portrait_offset = 0, portrait_x = 0, portrait_y = 0;

	bonus_portrait_player = 0u;
	portrait = OBJECT_ADDRESS(14);
	player_bits = players_playing;
	do
	{
		player_bits_left = player_bits;
		current_look = OBJECT(portrait)->bonus_results.look;
		old_look = current_look;
		if (current_look != 0u)
		{
			look_before = old_look;
			old_look = look_before - 1u;
			if (look_before != 1u)
			{
				if (old_look != 1u)
				{
					kind_2 = OBJECT(portrait)->kind;
					if (kind_2 != 0xEu)
					{
						state = OBJECT(portrait)->state;
						OBJECT(portrait)->state = state - 1u;
						if (state == 1u)
							OBJECT(portrait)->flags = 0u;
					}
				}
				else
				{
					results_state = io_read8(bonus_results_state);
					if (results_state == 0u && (player_bits & 1u) != 0u)
					{
						kind = 0xEC2u;
						leftover_y = 0xEC2u;
						look = 1u;
						OBJECT(portrait)->bonus_results.look = look;
						OBJECT(portrait)->kind = (uint8_t)(kind >> 8u);
						OBJECT(portrait)->animation = (uint8_t)kind;
						OBJECT(portrait)->flags = 0x80u;
						portrait_offset = bonus_portrait_player * 0x48u;
						portrait_x = portrait_offset + bonus_draw_x;
						OBJECT(portrait)->x = portrait_x;
						portrait_y = bonus_draw_y;
						OBJECT(portrait)->y = portrait_y;
						OBJECT(portrait)->z = 0u;
					}
				}
			}
		}
		else if ((player_bits & 1u) != 0u)
		{
			OBJECT(portrait)->state = 0xFFu;
			portrait_kind = bonus_portrait_player + 0xAu;
			saved_portrait_animation = portrait_animation;
			kind = ((uint32_t)portrait_kind << 8) | saved_portrait_animation;
			leftover_y = kind;
			look = 3u;
			OBJECT(portrait)->bonus_results.look = look;
			OBJECT(portrait)->kind = (uint8_t)(kind >> 8u);
			OBJECT(portrait)->animation = (uint8_t)kind;
			OBJECT(portrait)->flags = 0x80u;
			portrait_offset = bonus_portrait_player * 0x48u;
			portrait_x = portrait_offset + bonus_draw_x;
			OBJECT(portrait)->x = portrait_x;
			portrait_y = bonus_draw_y;
			OBJECT(portrait)->y = portrait_y;
			OBJECT(portrait)->z = 0u;
		}
		else
		{
			kind = 0xEAEu;
			leftover_y = 0xEAEu;
			look = 2u;
			OBJECT(portrait)->bonus_results.look = look;
			OBJECT(portrait)->kind = (uint8_t)(kind >> 8u);
			OBJECT(portrait)->animation = (uint8_t)kind;
			OBJECT(portrait)->flags = 0x80u;
			portrait_offset = bonus_portrait_player * 0x48u;
			portrait_x = portrait_offset + bonus_draw_x;
			OBJECT(portrait)->x = portrait_x;
			portrait_y = bonus_draw_y;
			OBJECT(portrait)->y = portrait_y;
			OBJECT(portrait)->z = 0u;
		}
		player_bits = player_bits_left >> 1;
		portrait += 0xC0u;
		bonus_portrait_player++;
	} while (bonus_portrait_player != 4u);
}

/* The bonuses: keeps the row of the players' portraits (an absent player's sign instead) at the given
   place. */
void bonus_show_player_portraits_2p(uint16_t kind, uint16_t object, uint16_t d)
{
	uint16_t portrait_offset = 0, portrait_x = 0, portrait_y = 0;

	OBJECT(object)->bonus_results.look = d >> 8;
	OBJECT(object)->kind = (uint8_t)(kind >> 8u);
	OBJECT(object)->animation = (uint8_t)kind;
	OBJECT(object)->flags = 0x80u;
	portrait_offset = 0x48u * (uint8_t)d;
	portrait_x = portrait_offset + bonus_draw_x;
	OBJECT(object)->x = portrait_x;
	portrait_y = bonus_draw_y;
	OBJECT(object)->y = portrait_y;
	OBJECT(object)->z = 0u;
}

/* The bonuses' results: types a box's text one letter every 4 frames into the tile RAM ('$' moves, '%'
   prints the points). */
uint16_t bonus_results_type_text_4p(uint16_t box, uint16_t move)
{
	uint8_t character = 0, points = 0, text_wait = 0;
	uint16_t text = 0, text_cursor = 0;
	uint8_t text_wait_2 = 0, text_wait_3 = 0, text_byte = 0;
	uint16_t text_2 = 0, character_place = 0, move_place = 0, cursor_move = 0, text_cursor_2 = 0, text_cursor_3 = 0, text_cursor_4 = 0, tile_place = 0;

	text_wait = (uint8_t)(move >> 8);
	text_wait_2 = OBJECT(box)->bonus_results.text_wait;
	if ((int8_t)text_wait_2 >= 0)
	{
		text_wait_3 = OBJECT(box)->bonus_results.text_wait;
		OBJECT(box)->bonus_results.text_wait = text_wait_3 - 1u;
		if (text_wait_3 != 1u)
		{
			move = (move & 0xFFu) | ((uint32_t)text_wait << 8);
			return move;
		}
		for (;;)
		{
			text_2 = OBJECT(box)->bonus_results.text;
			character_place = text_2;
			text = character_place + 1u;
			leftover_y = text;
			text_byte = mem_read8(character_place);
			character = text_byte;
			if (text_byte == 0u)
			{
				text_wait = 0xFFu;
				OBJECT(box)->bonus_results.text_wait = text_wait;
				move = (move & 0xFFu) | ((uint32_t)text_wait << 8);
				return move;
			}
			if (character != 0x24u)
				break;
			move_place = text;
			cursor_move = mem_read16(move_place);
			move = cursor_move;
			OBJECT(box)->bonus_results.text = move_place + 2u;
			text_cursor_2 = OBJECT(box)->bonus_results.text_cursor;
			OBJECT(box)->bonus_results.text_cursor = text_cursor_2 + (((uint32_t)(cursor_move >> 8) << 8) | (move & 0xFFu));
		}
		OBJECT(box)->bonus_results.text = text;
		if (character == 0x25u)
		{
			points = results_number;
			text_cursor_3 = OBJECT(box)->bonus_results.text_cursor;
			results_print_place = text_cursor_3;
			move = (move & 0xFFu) | ((uint32_t)points << 8);
			move = bonus_results_print_number_4p(move);
		}
		else
		{
			text_cursor_4 = OBJECT(box)->bonus_results.text_cursor;
			tile_place = text_cursor_4;
			text_cursor = tile_place + 1u;
			leftover_y = text_cursor;
			OBJECT(tile_place)->flags = character - 0x30u;
			OBJECT(box)->bonus_results.text_cursor = text_cursor;
		}
		text_wait = 4u;
		OBJECT(box)->bonus_results.text_wait = text_wait;
	}
	move = (move & 0xFFu) | ((uint32_t)text_wait << 8);
	return move;
}

/* The bonuses' results: types a box's text one letter every 4 frames into the tile RAM ('$' moves, '%'
   prints the points). */
uint16_t bonus_results_type_text_2p(uint16_t box, uint16_t move)
{
	uint8_t character = 0, points = 0, text_wait = 0;
	uint16_t text = 0;
	uint8_t text_wait_2 = 0, text_wait_3 = 0, text_byte = 0;
	uint16_t text_2 = 0, character_place = 0, move_place = 0, cursor_move = 0, text_cursor = 0, text_cursor_2 = 0, text_cursor_3 = 0, tile_place = 0;

	text_wait = (uint8_t)(move >> 8);
	text_wait_2 = OBJECT(box)->bonus_results.text_wait;
	if ((int8_t)text_wait_2 >= 0)
	{
		text_wait_3 = OBJECT(box)->bonus_results.text_wait;
		OBJECT(box)->bonus_results.text_wait = text_wait_3 - 1u;
		if (text_wait_3 != 1u)
		{
			move = (move & 0xFFu) | ((uint32_t)text_wait << 8);
			return move;
		}
		for (;;)
		{
			text_2 = OBJECT(box)->bonus_results.text;
			character_place = text_2;
			text = character_place + 1u;
			text_byte = mem_read8(character_place);
			character = text_byte;
			if (text_byte == 0u)
			{
				text_wait = 0xFFu;
				OBJECT(box)->bonus_results.text_wait = text_wait;
				move = (move & 0xFFu) | ((uint32_t)text_wait << 8);
				return move;
			}
			if (character != 0x24u)
				break;
			move_place = text;
			cursor_move = mem_read16(move_place);
			move = cursor_move;
			OBJECT(box)->bonus_results.text = move_place + 2u;
			text_cursor = OBJECT(box)->bonus_results.text_cursor;
			OBJECT(box)->bonus_results.text_cursor = text_cursor + (((uint32_t)(cursor_move >> 8) << 8) | (move & 0xFFu));
		}
		OBJECT(box)->bonus_results.text = text;
		if (character == 0x25u)
		{
			points = results_number;
			text_cursor_2 = OBJECT(box)->bonus_results.text_cursor;
			results_print_place = text_cursor_2;
			move = (move & 0xFFu) | ((uint32_t)points << 8);
			move = bonus_results_print_number_2p(move);
		}
		else
		{
			text_cursor_3 = OBJECT(box)->bonus_results.text_cursor;
			tile_place = text_cursor_3;
			OBJECT(tile_place)->flags = character - 0x30u;
			OBJECT(box)->bonus_results.text_cursor = tile_place + 1u;
		}
		text_wait = 4u;
		OBJECT(box)->bonus_results.text_wait = text_wait;
	}
	move = (move & 0xFFu) | ((uint32_t)text_wait << 8);
	return move;
}

/* The bonuses' results: types a box's text one letter every 4 frames into the tile RAM ('$' moves, '%'
   prints the points). */
uint16_t bonus_results_type_text_2pj(uint16_t box, uint16_t move)
{
	uint8_t character = 0, text_wait = 0;
	uint16_t text = 0;
	uint8_t text_wait_2 = 0, text_wait_3 = 0, text_byte = 0;
	uint16_t text_2 = 0, character_place = 0, move_place = 0, cursor_move = 0, text_cursor = 0, text_cursor_2 = 0, tile_place = 0;

	text_wait = (uint8_t)(move >> 8);
	text_wait_2 = OBJECT(box)->bonus_results.text_wait;
	if ((int8_t)text_wait_2 >= 0)
	{
		text_wait_3 = OBJECT(box)->bonus_results.text_wait;
		OBJECT(box)->bonus_results.text_wait = text_wait_3 - 1u;
		if (text_wait_3 != 1u)
		{
			move = (move & 0xFFu) | ((uint32_t)text_wait << 8);
			return move;
		}
		for (;;)
		{
			text_2 = OBJECT(box)->bonus_results.text;
			character_place = text_2;
			text = character_place + 1u;
			text_byte = mem_read8(character_place);
			character = text_byte;
			if (text_byte == 0u)
			{
				text_wait = 0xFFu;
				OBJECT(box)->bonus_results.text_wait = text_wait;
				move = (move & 0xFFu) | ((uint32_t)text_wait << 8);
				return move;
			}
			if (character != 0x24u)
				break;
			move_place = text;
			cursor_move = mem_read16(move_place);
			move = cursor_move;
			OBJECT(box)->bonus_results.text = move_place + 2u;
			text_cursor = OBJECT(box)->bonus_results.text_cursor;
			OBJECT(box)->bonus_results.text_cursor = text_cursor + (((uint32_t)(cursor_move >> 8) << 8) | (move & 0xFFu));
		}
		OBJECT(box)->bonus_results.text = text;
		if (character != 0x25u)
		{
			text_cursor_2 = OBJECT(box)->bonus_results.text_cursor;
			tile_place = text_cursor_2;
			OBJECT(tile_place)->flags = character - 0x30u;
			OBJECT(box)->bonus_results.text_cursor = tile_place + 1u;
		}
		text_wait = 4u;
		OBJECT(box)->bonus_results.text_wait = text_wait;
	}
	move = (move & 0xFFu) | ((uint32_t)text_wait << 8);
	return move;
}

/* The bonuses' results: writes the given number as up to three digits. */
uint16_t bonus_results_print_number_4p(uint16_t number)
{
	uint8_t b = 0, hundreds = 0, number_left = 0, tens = 0;
	uint16_t place = 0;
	uint16_t tens_place = 0, hundreds_place = 0;

	number_left = (uint8_t)(number >> 8);
	b = (uint8_t)number;
	place = results_print_place + 1u;
	if (number_left < 0xAu)
	{
		io_write8(place, number_left);
		leftover_y = place;
		number = ((uint32_t)number_left << 8) | b;
		return number;
	}
	if (number_left < 0x64u)
	{
		tens = 0u;
		while (number_left >= 0xAu)
		{
			number_left -= 0xAu;
			tens++;
		}
		tens_place = place;
		place = tens_place + 1u;
		mem_write8(tens_place, tens);
		mem_write8(place, number_left);
		leftover_y = place;
		number = ((uint32_t)number_left << 8) | tens;
		return number;
	}
	number_left -= 0x64u;
	hundreds = 1u;
	if (number_left >= 0x64u)
	{
		number_left -= 0x64u;
		hundreds++;
	}
	hundreds_place = place;
	place = hundreds_place + 1u;
	io_write8(hundreds_place, hundreds);
	tens = 0u;
	while (number_left >= 0xAu)
	{
		number_left -= 0xAu;
		tens++;
	}
	tens_place = place;
	place = tens_place + 1u;
	mem_write8(tens_place, tens);
	mem_write8(place, number_left);
	leftover_y = place;
	number = ((uint32_t)number_left << 8) | tens;
	return number;
}

/* The bonuses' results: writes the given number as up to three digits. */
uint16_t bonus_results_print_number_2p(uint16_t number)
{
	uint8_t b = 0, hundreds = 0, number_left = 0, tens = 0;
	uint16_t place = 0;
	uint16_t tens_place = 0, hundreds_place = 0;

	number_left = (uint8_t)(number >> 8);
	b = (uint8_t)number;
	place = results_print_place + 1u;
	if (number_left < 0xAu)
	{
		io_write8(place, number_left);
		number = ((uint32_t)number_left << 8) | b;
		return number;
	}
	if (number_left < 0x64u)
	{
		tens = 0u;
		while (number_left >= 0xAu)
		{
			number_left -= 0xAu;
			tens++;
		}
		tens_place = place;
		mem_write8(tens_place, tens);
		mem_write8(tens_place + 1u, number_left);
		number = ((uint32_t)number_left << 8) | tens;
		return number;
	}
	number_left -= 0x64u;
	hundreds = 1u;
	if (number_left >= 0x64u)
	{
		number_left -= 0x64u;
		hundreds++;
	}
	hundreds_place = place;
	place = hundreds_place + 1u;
	io_write8(hundreds_place, hundreds);
	tens = 0u;
	while (number_left >= 0xAu)
	{
		number_left -= 0xAu;
		tens++;
	}
	tens_place = place;
	mem_write8(tens_place, tens);
	mem_write8(tens_place + 1u, number_left);
	number = ((uint32_t)number_left << 8) | tens;
	return number;
}

/* The bonuses' results: writes the given number as up to three digits. */
void bonus_results_print_number_2pj(uint16_t number)
{
	uint8_t hundreds = 0, number_left = 0, tens = 0;
	uint16_t y = 0;
	uint16_t tens_place = 0;

	number_left = (uint8_t)(number >> 8);
	y = results_print_place;
	if (number_left < 0xAu)
	{
		io_write8(y + 2u, number_left);
		return;
	}
	if (number_left < 0x64u)
	{
		y++;
		tens = 0u;
		while (number_left >= 0xAu)
		{
			number_left -= 0xAu;
			tens++;
		}
		tens_place = y;
		io_write8(tens_place, tens);
		mem_write8(tens_place + 1u, number_left);
		return;
	}
	number_left -= 0x64u;
	hundreds = 1u;
	if (number_left >= 0x64u)
	{
		number_left -= 0x64u;
		hundreds++;
	}
	mem_write8(y, hundreds);
	y++;
	tens = 0u;
	while (number_left >= 0xAu)
	{
		number_left -= 0xAu;
		tens++;
	}
	tens_place = y;
	io_write8(tens_place, tens);
	mem_write8(tens_place + 1u, number_left);
}

/* The bonuses: the number of the first player in the game. */
void bonus_first_player_in_game(uint16_t *p_first_player, uint32_t *p_no_player)
{
	uint32_t no_player = *p_no_player;
	uint8_t player_bits = 0;
	uint16_t first_player = 0;
	uint8_t bits_before = 0, slots_left_before = 0, first_player_number = 0;

	player_bits = players_playing;
	first_player_slots_left = 4u;
	do
	{
		bits_before = player_bits;
		player_bits = bits_before >> 1;
		if (bits_before & 1u)
			break;
		slots_left_before = first_player_slots_left;
		first_player_slots_left = slots_left_before - 1u;
	} while (slots_left_before != 1u);
	first_player_number = 4u - first_player_slots_left;
	no_player = first_player_number >> 7;
	first_player = ((uint32_t)first_player_number << 8) | player_bits;
	*p_first_player = first_player;
	*p_no_player = no_player;
}

/* The bonuses' results: draws a player's box of tiles under its sign (taller for a player in the game). */
uint16_t bonus_results_draw_box_4p(uint16_t box_x, uint16_t box_text, uint16_t box, uint8_t look)
{
	uint8_t colour = 0, rows = 0, rows_left = 0;
	uint16_t box_tiles = 0, count = 0, tiles = 0;
	uint8_t colour_or_rows = 0, first_tile_high = 0, first_tile_low = 0;
	uint16_t saved_box_text = 0, saved_box_x = 0, box_start = 0;
	uint8_t tile_rows_before = 0, colour_rows_before = 0;
	uint16_t subtracted_scroll = 0, screen_x = 0, tile_column = 0, first_tile = 0;

	saved_box_text = box_text;
	saved_box_x = box_x;
	colour = 0xB2u;
	if (look != 3u)
		colour = 0xF2u;
	colour_or_rows = colour;
	box_start = box_x;
	subtracted_scroll = io_read16(0xA0u);
	screen_x = box_start - subtracted_scroll;
	tile_column = screen_x >> 3;
	first_tile = tile_column + 0x22C0u;
	first_tile_high = first_tile >> 8;
	first_tile_low = first_tile;
	tiles = ((uint32_t)first_tile_high << 8) | first_tile_low;
	colour = colour_or_rows;
	rows = 7u;
	if ((uint8_t)OBJECT(box - 0x540u)->type == 0u)
		rows = 4u;
	colour_or_rows = rows;
	rows_left = colour_or_rows;
	box_tiles = bonus_result_box_tiles_ADDRESS_4p;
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
	leftover_y = saved_box_text;
	return box_x;
}

/* The bonuses' results: draws a player's box of tiles under its sign (taller for a player in the game). */
uint16_t bonus_results_draw_box_2p(uint16_t box_x, uint16_t box, uint8_t look)
{
	uint8_t colour = 0, rows = 0, rows_left = 0;
	uint16_t box_tiles = 0, count = 0, tiles = 0;
	uint8_t colour_or_rows = 0, first_tile_high = 0, first_tile_low = 0;
	uint16_t saved_box_x = 0, box_start = 0;
	uint8_t tile_rows_before = 0, colour_rows_before = 0;
	uint16_t subtracted_scroll = 0, screen_x = 0, tile_column = 0, first_tile = 0;

	saved_box_x = box_x;
	colour = 0xB2u;
	if (look != 3u)
		colour = 0xF2u;
	colour_or_rows = colour;
	box_start = box_x;
	subtracted_scroll = io_read16(0xA0u);
	screen_x = box_start - subtracted_scroll;
	tile_column = screen_x >> 3;
	first_tile = tile_column + 0x22C0u;
	first_tile_high = first_tile >> 8;
	first_tile_low = first_tile;
	tiles = ((uint32_t)first_tile_high << 8) | first_tile_low;
	colour = colour_or_rows;
	rows = 7u;
	if ((uint8_t)OBJECT(box - 0x540u)->type == 0u)
		rows = 4u;
	colour_or_rows = rows;
	rows_left = colour_or_rows;
	box_tiles = bonus_result_box_tiles_ADDRESS_2p;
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

/* The bonuses' results: draws a player's box of tiles under its sign (taller for a player in the game). */
uint16_t bonus_results_draw_box_2pj(uint16_t box_x, uint16_t box_text, uint16_t box)
{
	uint8_t b = 0, colour = 0, rows_left = 0;
	uint16_t count = 0, tiles = 0, y = 0;
	uint8_t colour_or_rows = 0, first_tile_high = 0, first_tile_low = 0;
	uint16_t saved_box_x = 0, box_start = 0;
	uint8_t look = 0, tile_rows_before = 0, colour_rows_before = 0;
	uint16_t subtracted_scroll = 0, screen_x = 0, tile_column = 0, t1 = 0, t2 = 0;

	saved_box_x = box_x;
	colour = 0xB2u;
	look = OBJECT(box)->bonus_results.look;
	if (look != 3u)
		colour = 0xF2u;
	colour_or_rows = colour;
	box_start = box_x;
	subtracted_scroll = io_read16(0xA0u);
	screen_x = box_start - subtracted_scroll;
	tile_column = screen_x >> 3;
	t1 = tile_column + unk_48FA;
	first_tile_high = t1 >> 8;
	first_tile_low = t1;
	tiles = ((uint32_t)first_tile_high << 8) | first_tile_low;
	colour = colour_or_rows;
	t2 = box_text;
	y = t2 + 1u;
	b = mem_read8(t2);
	if ((uint8_t)OBJECT(box - 0x540u)->type == 0u)
		b = 4u;
	colour_or_rows = b;
	rows_left = colour_or_rows;
	box_start = tiles;
	do
	{
		count = 8u;
		while (count != 0u)
		{
			mem_write8(tiles, mem_read8(y));
			y++;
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

/* Puts the bonus screens' four portrait objects (from 4F80, those whose byte 2F is clear) through
   bonus_show_player_portraits, each with its picture: its seat's (1847, plus 9) for a character in play
   (players_playing, 4850), 0EAE for the others */
void bonus_put_player_portraits(void)
{
	uint8_t a = 0, b = 0, old_look = 0;
	uint16_t d = 0, kind = 0, object = 0, portrait = 0, x = 0;
	uint8_t stack = 0, stack_8 = 0, stack_9 = 0, stack_A = 0, stack_B = 0, stack_C = 0;
	uint8_t current_look = 0, look_before = 0, kind_2 = 0, state = 0, results_state = 0, t1 = 0, t4 = 0, t5 = 0;
	uint16_t t2 = 0, t3 = 0;

	x = 0x1847u;
	portrait = OBJECT_ADDRESS(14);
	a = 4u;
	b = players_playing;
	do
	{
		stack = b;
		stack_8 = a;
		current_look = OBJECT(portrait)->bonus_results.look;
		old_look = current_look;
		if (current_look != 0u)
		{
			look_before = old_look;
			old_look = look_before - 1u;
			if (look_before != 1u)
			{
				if (old_look != 1u)
				{
					kind_2 = OBJECT(portrait)->kind;
					if (kind_2 != 0xEu)
					{
						state = OBJECT(portrait)->state;
						OBJECT(portrait)->state = state - 1u;
						if (state == 1u)
							OBJECT(portrait)->flags = 0u;
					}
				}
				else
				{
					results_state = io_read8(bonus_results_state);
					if (results_state == 0u)
					{
						t1 = mem_read8(x + 0x31F3u);
						a = t1;
						if ((int8_t)t1 >= 0)
						{
							stack_A = portrait >> 8;
							stack_9 = (uint8_t)portrait;
							a = io_read8(players_stop_request + (int8_t)(a + 1u));
							t2 = a * 0xC0u;
							t3 = t2 + OBJECT_ADDRESS(14);
							stack_B = t3;
							stack_C = t3 >> 8;
							object = ((uint32_t)stack_C << 8) | stack_B;
							kind = 0xEC2u;
							t4 = mem_read8(x + 0x31F3u);
							d = 0x100u | (uint8_t)(t4 + 1u);
							bonus_show_player_portraits_2p(kind, object, d);
							portrait = ((uint32_t)stack_A << 8) | stack_9;
						}
					}
				}
			}
		}
		else
		{
			if ((stack & 1u) != 0u)
			{
				OBJECT(portrait)->state = 0xFFu;
				stack_9 = unk_48F0;
				stack_A = mem_read8(x) + 9u;
				kind = ((uint32_t)stack_A << 8) | stack_9;
				a = 3u;
			}
			else
			{
				kind = 0xEAEu;
				a = 2u;
			}
			d = ((uint32_t)a << 8) | mem_read8(x);
			bonus_show_player_portraits_2p(kind, portrait, d);
		}
		portrait += 0xC0u;
		x++;
		b = stack >> 1;
		t5 = stack_8;
		a = t5 - 1u;
	} while (t5 != 1u);
}

/* Numbers the four characters for the bonus games at 1847-184A: the first seat's character 1 and the
   second's 2 (the seats in play from 4853, their characters from seat_characters), the others the
   numbers left over, with each number's character at 184B + number */
void bonus_number_characters(void)
{
	uint8_t a = 0, b = 0;
	uint16_t x = 0;
	uint8_t stack = 0;
	uint8_t t1 = 0, t2 = 0, t3 = 0;

	x = 0x1847u;
	io_write16(0x1847u, 0xFFFFu);
	io_write16(0x1849u, 0xFFFFu);
	t1 = unk_4853;
	stack = t1 >> 1;
	if (t1 & 1u)
	{
		a = seat_characters(0);
		io_write8(x + (int8_t)a, 1u);
		mem_write8(x + 5u, a);
	}
	if (stack & 1u)
	{
		a = seat_characters(1);
		io_write8(x + (int8_t)a, 2u);
		mem_write8(x + 6u, a);
	}
	b = 0u;
	do
	{
		a = 3u;
		while (b != io_read8(x + (int8_t)a))
		{
			t2 = a - 1u;
			a = t2;
			if ((int8_t)t2 >= 0)
				continue;
			stack = 3u;
			a = 0u;
			for (;;)
			{
				if ((int8_t)io_read8(x + (int8_t)a) >= 0)
				{
					a++;
					t3 = stack - 1u;
					stack = t3;
					if ((int8_t)t3 < 0)
						break;
					continue;
				}
				io_write8(x + (int8_t)a, b);
				break;
			}
			b += 4u;
			io_write8(x + (int8_t)b, a);
			b -= 4u;
			break;
		}
		b++;
	} while (b != 4u);
}

/* Character A's number (1847 + A) times 48, through bonus_character_seat_times */
uint16_t bonus_character_seat_offset(uint16_t d)
{
	uint16_t d_2 = 0;

	d_2 = (d & ~0xFFu) | 0x48u;
	return bonus_character_seat_times(d_2);
}

/* Character A's number (1847 + A) times B, in D */
uint16_t bonus_character_seat_times(uint16_t d)
{
	uint8_t a = 0;

	a = io_read8(0x1847u + (int8_t)(d >> 8));
	d = (uint32_t)a * (uint8_t)d;
	return d;
}

/* Unused: stores A after the digit at Y (an ending of the bonus results' number printer no branch
   takes). */
void unused_bonus_results_store_second(uint16_t y, uint16_t d)
{
	mem_write8(y + 1u, d >> 8);
}

/* The bonuses' results: adds the BCD number in D to the score of the player whose box is being counted. */
uint16_t bonus_results_add_to_score(uint16_t box_text, uint16_t object, uint16_t points)
{
	uint32_t carry = 0, half_carry = 0;
	uint8_t a = 0, b = 0;
	uint16_t x = 0;
	uint8_t stack = 0, stack_2 = 0, stack_3 = 0, stack_4 = 0, stack_5 = 0, stack_6 = 0;
	uint8_t t5 = 0, t6 = 0, t8 = 0;
	uint16_t t1 = 0, t2 = 0, t3 = 0, t4 = 0, t7 = 0;

	stack_2 = box_text >> 8;
	stack = (uint8_t)box_text;
	stack_3 = (uint8_t)points;
	stack_4 = points >> 8;
	if (game_step != 3u)
		a = OBJECT(object - 0x540u)->kind - 0xAu;
	else
	{
		stack_6 = object >> 8;
		stack_5 = (uint8_t)object;
		t1 = (((uint32_t)stack_6 << 8) | stack_5) - OBJECT_ADDRESS(14);
		a = bonus_results_add_to_score_table[(int8_t)((uint8_t)(t1 >> 6))];
	}
	t2 = mem_read8(character_seats_ADDRESS + (int8_t)a) * 8u;
	x = marge_score_ADDRESS + t2;
	t3 = mem_read16(x);
	a = (uint8_t)(t3 >> 8);
	t4 = ((uint32_t)a << 8) | (uint8_t)t3;
	b = a;
	a = (uint8_t)t4;
	t5 = a + stack_3;
	half_carry = ((a ^ stack_3 ^ t5) >> 4) & 1u;
	carry = (uint8_t)(a + stack_3) < a;
	a = t5;
	t6 = konami_daa(a, half_carry, carry);
	carry = konami_daa_carry(a, half_carry, carry);
	a = t6;
	t7 = a | 0x1000u;
	a = b;
	t8 = a + stack_4 + carry;
	half_carry = ((a ^ stack_4 ^ t8) >> 4) & 1u;
	carry = konami_carry_add8(a, stack_4, carry);
	mem_write16(x, (konami_daa(t8, half_carry, carry) << 8) | (uint8_t)t7);
	box_text = ((uint32_t)stack_2 << 8) | stack;
	return box_text;
}
