/**
 *    Name:        bosses/dreamland_boss_objects.c
 *    Description: the Dreamland boss's balls, their trail, its shadow, its chain and the kind BB chain holder
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Stops the ball that has hit something and bursts it with a sound. */
void boss_ball_burst(struct object *object)
{
	uint16_t command = 0;
	uint8_t state = 0;

	object->flags = 0x80u;
	object->x_speed = 0;
	object->y_speed = 0;
	object->z_speed = 0;
	command = 0x6C00u;
	vector_queue_sound(command);
	object->kind = 4u;
	object->animation = 0x80u;
	state = object->state;
	object->state = state + 1u;
}

/* Sets the spat ball up with its speed and time from object_1a_launches, the way the boss faces, with a
   sound, aimed at the nearest player. */
struct object *boss_ball_setup(struct object *object)
{
	uint16_t command = 0, setup = 0, start = 0;
	struct object *nearest_player = NULL;
	uint8_t attributes = 0, time = 0, attributes_2 = 0, state = 0;
	uint16_t x_speed = 0;

	setup = boss_ball_object_setup_ADDRESS;
	vector_object_setup(object, setup);
	attributes = object->attributes;
	object->attributes = (attributes & 0xCFu) | 0x10u;
	object->flags = 0xC8u;
	object->zoom_x = 0x40u;
	object->zoom_y = 0x40u;
	start = object_1a_launches_ADDRESS + (uint8_t)((ram.random_number & 3u) << 1);
	object->x_speed = (uint32_t)LAUNCH(start)->speed << 8;
	time = LAUNCH(start)->time;
	object->timer = time;
	object->boss_ball.heading = 0u;
	attributes_2 = object->attributes;
	if ((attributes_2 & 0x40u) != 0u)
	{
		x_speed = object->x_speed;
		object->x_speed = 0u - x_speed;
		object->boss_ball.heading = 0x80u;
	}
	command = 0x1D00u;
	vector_queue_sound(command);
	nearest_player = vector_choose_nearest_player(object);
	state = object->state;
	object->state = state + 1u;
	return nearest_player;
}

/* Flies the ball out, leaving a trail and rising unless near its player; then takes the turn toward him. */
struct object *boss_ball_fly_out(struct object *object, struct object *target_player)
{
	struct object *ignored_object_2 = NULL;
	uint32_t carry = 0;
	uint8_t angle = 0, timer = 0;
	uint16_t direction = 0, ignored16 = 0, ignored16_2 = 0, ignored16_3 = 0;
	uint8_t timer_2 = 0, heading = 0, state = 0, timer_3 = 0;
	uint16_t player_x = 0, ball_x = 0, dx = 0, x_difference = 0, distance = 0, z_speed = 0, raised_z_speed = 0;
	struct object *target = NULL, *target_2 = NULL;

	timer_2 = object->timer;
	object->timer = timer_2 - 1u;
	if (timer_2 == 1u)
	{
		target = OBJECT(object->target);
		target_player = target;
		direction = vector_direction_to(object, target_player);
		angle = (uint8_t)(direction >> 8);
		object->target_direction = angle;
		heading = object->boss_ball.heading;
		angle = (int8_t)((int8_t)((int8_t)(angle - heading) >> 1) >> 1) >> 1;
		object->boss_ball.turn = angle;
		if (angle >= 2u)
			timer = 0xAu;
		else
			timer = 1u;
		object->timer = timer;
		state = object->state;
		object->state = state + 1u;
	}
	timer_3 = object->timer;
	if ((timer_3 & 1u) != 0u)
		return target_player;
	leftover_y = boss_ball_fly_out_child_ADDRESS;
	vector_spawn_child(object, &ignored16, &ignored_object_2, &ignored16_3, &carry);
	target_2 = OBJECT(object->target);
	target_player = target_2;
	player_x = target_player->x;
	ball_x = object->x;
	dx = player_x - ball_x;
	x_difference = dx;
	distance = x_difference >> 15 ? 0u - x_difference : x_difference;
	if (distance >= 0x20u)
	{
		z_speed = object->z_speed;
		raised_z_speed = z_speed + 0x40u;
		object->z_speed = raised_z_speed;
	}
	return target_player;
}

/* Turns the ball toward its player a little each frame and brings it down, leaving a trail, until it
   lands. */
struct object *boss_ball_home_in(struct object *object, struct object *child)
{
	uint32_t landed = 0;
	uint8_t heading_2 = 0;
	uint16_t heading = 0, ignored16 = 0, ignored16_2 = 0;
	struct object *target_player = NULL;
	uint8_t timer = 0, target_direction = 0, state = 0, timer_2 = 0, state_2 = 0, heading_3 = 0, turn = 0;
	uint16_t z_speed = 0, lowered_z_speed = 0;
	struct object *target = NULL;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->timer = 0x40u;
		target = OBJECT(object->target);
		target_player = target;
		target_direction = object->target_direction;
		heading = ((uint32_t)target_direction << 8) | 0x80u;
		vector_set_speed_by_direction(object, heading);
		state = object->state;
		object->state = state + 1u;
		return boss_ball_land(object, target_player);
	}
	timer_2 = object->timer;
	if ((timer_2 & 1u) == 0u)
	{
		leftover_y = boss_ball_fly_out_child_ADDRESS;
		vector_spawn_child(object, &ignored16, &child, &ignored16_2, &landed);
	}
	z_speed = object->z_speed;
	lowered_z_speed = z_speed - 0x80u;
	object->z_speed = lowered_z_speed;
	landed = vector_check_landing(object);
	if (landed)
	{
		object->timer = 0x20u;
		state_2 = object->state;
		object->state = state_2 + 1u;
	}
	heading_3 = object->boss_ball.heading;
	turn = object->boss_ball.turn;
	heading_2 = heading_3 + turn;
	object->boss_ball.heading = heading_2;
	heading = ((uint32_t)heading_2 << 8) | 0x40u;
	vector_set_speed_by_direction(object, heading);
	return child;
}

/* Pulls the ball down; where it lands, or when its time is up, it bursts with its hit box and a sound. */
struct object *boss_ball_land(struct object *object, struct object *states)
{
	uint32_t negative = 0, landed = 0;
	uint16_t command = 0, floor_cell = 0, ignored16 = 0, ignored16_2 = 0;
	uint8_t state = 0, timer = 0, timer_2 = 0;
	uint16_t z_speed = 0;

	z_speed = object->z_speed;
	object->z_speed = z_speed - 0x20u;
	landed = vector_check_landing(object);
	if (landed)
	{
		floor_cell = 0u;
		vector_floor_at_offset(object, &floor_cell, &negative);
		if ((int8_t)(floor_cell >> 8) < 0)
		{
			object->x_speed = 0;
			object->y_speed = 0;
			object->z_speed = 0;
			command = 0x6C00u;
			vector_queue_sound(command);
			object->kind = 4u;
			object->animation = 0x80u;
			state = object->state;
			object->state = state + 1u;
			return states;
		}
	}
	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
	{
		timer_2 = object->timer;
		if ((((uint16_t)((uint32_t)timer_2 << 8) >> 8) & 1u) == 0u)
		{
			leftover_y = boss_ball_fly_out_child_ADDRESS;
			vector_spawn_child(object, &ignored16, &states, &ignored16_2, &landed);
		}
		return states;
	}
	leftover_y = boss_ball_land_box_ADDRESS;
	vector_set_hit_box(object);
	object->x_speed = 0;
	object->y_speed = 0;
	object->z_speed = 0;
	command = 0x6C00u;
	vector_queue_sound(command);
	object->kind = 4u;
	object->animation = 0x80u;
	state = object->state;
	object->state = state + 1u;
	return states;
}

/* Makes the ball's burst harmless. */
void boss_ball_burst_out(struct object *object)
{
	uint8_t state = 0;

	object->flags = 0x80u;
	state = object->state;
	object->state = state + 1u;
	boss_ball_remove(object);
}

/* Frees the ball's slot when its burst ends. */
void boss_ball_remove(struct object *object)
{
	uint8_t animation_flags = 0;

	animation_flags = object->animation_flags;
	if (animation_flags & 1u)
		object->flags = 0u;
}

/* Sets the trail's puff up. */
uint16_t boss_ball_trail_setup(struct object *object)
{
	uint16_t setup = 0;
	uint8_t state = 0;

	setup = boss_ball_trail_object_setup_ADDRESS;
	vector_object_setup(object, setup);
	object->flags = 0x80u;
	object->attributes = 0x10u;
	state = object->state;
	object->state = state + 1u;
	return setup;
}

/* Frees the puff's slot when its animation ends. */
void boss_ball_trail_fade(struct object *object)
{
	uint8_t animation_flags = 0;

	animation_flags = object->animation_flags;
	if (animation_flags & 1u)
		object->flags = 0u;
}

/* Sets the boss's shadow up. */
uint16_t dreamland_boss_shadow_setup(struct object *object)
{
	uint16_t setup = 0;
	uint8_t state = 0;

	setup = dreamland_boss_shadow_object_setup_ADDRESS;
	vector_object_setup(object, setup);
	object->flags = 0x80u;
	object->attributes = 0x10u;
	state = object->state;
	object->state = state + 1u;
	return setup;
}

/* Keeps the shadow under the boss (field 40); it goes when the boss's second form ends (its step 0A). */
struct object *dreamland_boss_shadow_follow(struct object *object)
{
	struct object *boss = NULL;
	uint8_t state = 0;
	uint16_t boss_x = 0, shadow_x = 0, boss_y = 0, shadow_y = 0;
	struct object *chain = NULL;

	chain = OBJECT(object->dreamland_boss.chain);
	boss = chain;
	state = boss->state;
	if ((uint16_t)((uint32_t)state << 8) >> 8 == 0xAu)
	{
		object->flags = 0u;
		return boss;
	}
	boss_x = boss->x;
	shadow_x = object->x;
	object->x_speed = (uint32_t)(uint8_t)(boss_x - shadow_x) << 8;
	boss_y = boss->y;
	shadow_y = object->y;
	object->y_speed = (uint32_t)(uint8_t)(boss_y - shadow_y) << 8;
	return boss;
}

/* Sets the kind BB chain holder up with a 128 frames' wait. */
void chain_holder_setup(struct object *object)
{
	uint16_t setup = 0;
	uint8_t state = 0;

	setup = chain_holder_object_setup_ADDRESS;
	vector_object_setup(object, setup);
	object->timer = 0x80u;
	state = object->state;
	object->state = state + 1u;
}

/* Counts the wait down, then sets direct page 7C and puts out its chain of balls (4F80 type FF), held by
   it. */
void chain_holder_put_out_chain(struct object *object)
{
	uint32_t slot_found = 0;
	uint16_t ignored16 = 0, ignored16_2 = 0;
	struct object *chain = NULL;
	uint8_t timer = 0, state = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
		return;
	ram.boss_arrived = 1u;
	leftover_y = chain_holder_put_out_chain_child_ADDRESS;
	vector_spawn_child(object, &ignored16, &chain, &ignored16_2, &slot_found);
	if (slot_found)
		chain->target = ADDRESS(object);
	state = object->state;
	object->state = state + 1u;
}

/* Every 256 frames starts its animation again and faces the nearest player. */
void chain_holder_watch(struct object *object)
{
	uint8_t attributes = 0;
	struct object *nearest_player = NULL;
	uint8_t animation = 0;
	uint16_t holder_x = 0, player_x = 0;

	if ((uint8_t)ram.frame_count != 0u)
		return;
	animation = object->animation;
	object->animation = animation | 0x80u;
	nearest_player = vector_choose_nearest_player(object);
	holder_x = object->x;
	player_x = nearest_player->x;
	if (player_x <= holder_x)
		attributes = 0x40u;
	else
		attributes = 0u;
	object->attributes = attributes;
}

/* Turns the chain's piece over when its holder (field 38) turns. */
uint16_t dreamland_boss_chain_follow_facing(struct object *object)
{
	uint8_t attributes = 0, leap_distance = 0;
	struct object *holder = NULL;
	uint8_t attributes_2 = 0, leap_distance_2 = 0, attributes_3 = 0;
	struct object *target = NULL;

	target = OBJECT(object->target);
	holder = target;
	attributes_2 = holder->attributes;
	leap_distance = attributes_2;
	leap_distance_2 = object->dreamland_boss_chain.leap_distance;
	if (leap_distance == leap_distance_2)
		return ADDRESS(holder);
	object->dreamland_boss_chain.leap_distance = leap_distance;
	attributes_3 = object->attributes;
	attributes = attributes_3;
	if ((int8_t)leap_distance >= 0)
		attributes &= 0x7Fu;
	else
		attributes |= 0x83u;
	object->attributes = attributes;
	object->animation_flags = 0x80u;
	return ADDRESS(holder);
}

/* The chain's piece bursting, by field 29. */
void dreamland_boss_chain_pop(struct object *object)
{
	uint8_t action_step = 0;

	action_step = object->action_step;
	switch ((int8_t)(uint8_t)((uint32_t)action_step << 1))
	{
	case 0:
		dreamland_boss_chain_pop_start(object);
		break;
	case 2:
		dreamland_boss_chain_pop_next(object);
		break;
	case 4:
		dreamland_boss_chain_pop_end(object);
		break;
	}
	object->x_speed = 0;
	object->y_speed = 0;
	object->z_speed = 0;
}

/* Bursts the piece with a sound. */
void dreamland_boss_chain_pop_start(struct object *object)
{
	uint16_t command = 0;
	uint8_t action_step = 0;

	command = 0x6C00u;
	vector_queue_sound(command);
	object->flags = 0x80u;
	object->kind = 0xD1u;
	object->animation = 0x85u;
	object->timer = 4u;
	action_step = object->action_step;
	object->action_step = action_step + 1u;
}

/* Four frames later bursts the piece next to it (field 2E). */
void dreamland_boss_chain_pop_next(struct object *object)
{
	struct object *link = NULL;
	uint8_t timer = 0, action_step = 0;
	struct object *previous_link = NULL;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		previous_link = OBJECT(object->dreamland_boss_chain.previous_link);
		link = previous_link;
		leftover_y = ADDRESS(link);
		link->state = 0xFEu;
		object->timer = 4u;
		action_step = object->action_step;
		object->action_step = action_step + 1u;
	}
}

/* Frees the piece's slot four frames later. */
void dreamland_boss_chain_pop_end(struct object *object)
{
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
		object->flags = 0u;
}

/* Sets the chain's base up and builds the chain: its links (type FF, step 2) and its head (type FE),
   each tied to the next and the one before, held by the base's holder; with no room for the head the
   chain is not made. */
void dreamland_boss_chain_setup(struct object *object)
{
	uint32_t carry = 0;
	uint8_t list = 0, piece_state = 0, piece_type = 0;
	uint16_t setup = 0;
	struct object *holder = NULL, *piece = NULL, *previous_piece = NULL;
	uint8_t attributes = 0, state = 0, pieces_left = 0;
	uint16_t previous_x = 0, previous_y = 0, z = 0, head_link = 0, last_head_link = 0;
	struct object *target = NULL, *target_2 = NULL, *parameter_address = NULL, *next_link = NULL;
	uint32_t type_halfword = 0, type_halfword_2 = 0;

	setup = dreamland_boss_chain_object_setup_ADDRESS;
	vector_object_setup(object, setup);
	attributes = object->attributes;
	object->attributes = (attributes & 0xCFu) | 0x10u;
	object->flags = 4u;
	object->enemy_class = -1;
	state = object->state;
	object->state = state + 1u;
	ram.chain_pieces_left = 0x16u;
	object->dreamland_boss_chain.next_direction = 0u;
	object->dreamland_boss_chain.next_distance = 2u;
	object->dreamland_boss_chain.queued_direction = 0u;
	object->target_direction = 2u;
	object->dreamland_boss_chain.lead_attributes = 2u;
	object->dreamland_boss_chain.direction = 2u;
	object->dreamland_boss_chain.path_wait = 0x10u;
	target = OBJECT(object->target);
	holder = target;
	object->dreamland_boss_chain.previous_link = ADDRESS(holder);
	object->dreamland_boss_chain.chain_base = ADDRESS(object);
	list = 2u;
	vector_find_free_slot(list, &piece, &carry);
	if (carry == 0u)
	{
		object->flags = 0u;
		leftover_y = ADDRESS(holder);
		return;
	}
	ram.chain_head_link = ADDRESS(piece);
	previous_piece = object;
	do
	{
		if (ram.chain_pieces_left == 1u)
		{
			piece = OBJECT(ram.chain_head_link);
			piece_type = 0xFEu;
			piece_state = 0u;
			type_halfword = ((uint32_t)piece_type << 8) | piece_state;
			piece->type = (uint8_t)(type_halfword >> 8u);
			piece->state = (uint8_t)type_halfword;
			object->dreamland_boss_chain.lead_attributes = 0u;
			previous_x = previous_piece->x;
			piece->x = previous_x;
			previous_y = previous_piece->y;
			piece->y = previous_y;
			z = previous_piece->z;
			piece->z = z;
			piece->dreamland_boss_chain.next_direction = 0u;
			piece->dreamland_boss_chain.next_distance = 2u;
			piece->dreamland_boss_chain.queued_direction = 0u;
			piece->target_direction = 2u;
			piece->dreamland_boss_chain.direction = 0u;
			piece->dreamland_boss_chain.path_wait = 0x10u;
			target_2 = OBJECT(object->target);
			piece->target = ADDRESS(target_2);
			piece->dreamland_boss_chain.chain_base = ADDRESS(object);
			piece->dreamland_boss_chain.previous_link = ADDRESS(previous_piece);
			previous_piece->dreamland_boss_chain.next_link = ADDRESS(piece);
			piece->dreamland_boss_chain.next_dx = 0;
			piece->dreamland_boss_chain.next_dz = 0;
			piece->dreamland_boss_chain.link_index = ram.chain_pieces_left;
			previous_piece = piece;
		}
		else
		{
			find_free_object_from_4d40(&piece, &carry);
			if (carry)
			{
				piece_type = 0xFFu;
				piece_state = 2u;
				type_halfword_2 = ((uint32_t)piece_type << 8) | piece_state;
				piece->type = (uint8_t)(type_halfword_2 >> 8u);
				piece->state = (uint8_t)type_halfword_2;
				object->dreamland_boss_chain.lead_attributes = 0u;
				previous_x = previous_piece->x;
				piece->x = previous_x;
				previous_y = previous_piece->y;
				piece->y = previous_y;
				z = previous_piece->z;
				piece->z = z;
				piece->dreamland_boss_chain.next_direction = 0u;
				piece->dreamland_boss_chain.next_distance = 2u;
				piece->dreamland_boss_chain.queued_direction = 0u;
				piece->target_direction = 2u;
				piece->dreamland_boss_chain.direction = 0u;
				piece->dreamland_boss_chain.path_wait = 0x10u;
				target_2 = OBJECT(object->target);
				piece->target = ADDRESS(target_2);
				piece->dreamland_boss_chain.chain_base = ADDRESS(object);
				piece->dreamland_boss_chain.previous_link = ADDRESS(previous_piece);
				previous_piece->dreamland_boss_chain.next_link = ADDRESS(piece);
				piece->dreamland_boss_chain.next_dx = 0;
				piece->dreamland_boss_chain.next_dz = 0;
				piece->dreamland_boss_chain.link_index = ram.chain_pieces_left;
				previous_piece = piece;
			}
		}
		pieces_left = ram.chain_pieces_left;
		ram.chain_pieces_left = pieces_left - 1u;
	} while (pieces_left != 1u);
	piece = OBJECT(dreamland_boss_chain_link_parameters_ADDRESS);
	previous_piece = object;
	do
	{
		head_link = ram.chain_head_link;
		previous_piece->dreamland_boss_chain.chain_head = head_link;
		parameter_address = piece;
		piece = OBJECT(ADDRESS(parameter_address) + 1u);
		previous_piece->parameter = parameter_address->flags;
		next_link = OBJECT(previous_piece->dreamland_boss_chain.next_link);
		previous_piece = next_link;
	} while (ADDRESS(previous_piece) != ram.chain_head_link);
	last_head_link = ram.chain_head_link;
	previous_piece->dreamland_boss_chain.chain_head = last_head_link;
	previous_piece->parameter = piece->flags;
	leftover_y = ADDRESS(previous_piece);
}

/* Unused: does nothing. */
void unused_dreamland_boss_chain_no_op(void)
{
}

/* Keeps the chain's base at its holder and draws the next piece after it, at the offset its direction
   and distance give. */
void dreamland_boss_chain_lead(struct object *object)
{
	uint16_t direction_and_distance = 0;
	struct object *next_link = NULL;
	uint8_t attributes = 0, direction = 0, next_direction = 0, queued_direction = 0;
	uint16_t next_direction_and_distance = 0, base_x = 0, next_x = 0, base_y = 0, next_y = 0, z = 0, z_2 = 0;
	struct object *next_link_2 = NULL;

	attributes = object->attributes;
	object->dreamland_boss_chain.lead_attributes = (uint16_t)((uint32_t)attributes << 8) >> 8;
	next_link_2 = OBJECT(object->dreamland_boss_chain.next_link);
	next_link = next_link_2;
	next_direction_and_distance = (((uint32_t)object->dreamland_boss_chain.next_direction << 8u) | object->dreamland_boss_chain.next_distance);
	direction_and_distance = next_direction_and_distance;
	next_link->dreamland_boss_chain.queued_direction = direction_and_distance >> 8;
	direction = object->dreamland_boss_chain.direction;
	direction_and_distance = (direction_and_distance & 0xFFu) | ((uint32_t)direction << 8);
	chain_link_offset(direction_and_distance);
	object->dreamland_boss_chain.next_dx = ram.chain_link_dx;
	object->dreamland_boss_chain.next_dz = ram.chain_link_dz;
	base_x = object->x;
	next_x = next_link->x;
	next_link->x_speed = (uint32_t)(uint8_t)(base_x + ram.chain_link_dx - next_x) << 8;
	base_y = object->y;
	next_y = next_link->y;
	next_link->y_speed = (uint32_t)(uint8_t)(base_y - 2u - next_y) << 8;
	z = object->z;
	z_2 = next_link->z;
	next_link->z_speed = (uint32_t)(uint8_t)(z + ram.chain_link_dz - z_2) << 8;
	next_direction = object->dreamland_boss_chain.next_direction;
	object->dreamland_boss_chain.direction = (uint16_t)((uint32_t)next_direction << 8) >> 8;
	queued_direction = object->dreamland_boss_chain.queued_direction;
	object->dreamland_boss_chain.next_direction = (uint16_t)((uint32_t)queued_direction << 8) >> 8;
	dreamland_boss_chain_stay_at_holder(object);
	leftover_y = ADDRESS(next_link);
}

/* Moves the chain's x offset from its holder (work RAM 1888, from -16 to 15) a step toward the side the
   holder faces. */
void dreamland_boss_chain_shift_offset(struct object *object)
{
	uint16_t offset = 0;
	uint8_t attributes = 0;
	uint16_t chain_offset = 0, offset_left = 0;

	chain_offset = io_read16(dreamland_chain_x_offset);
	ram.chain_offset_biased = chain_offset + 0x10u;
	attributes = object->attributes;
	if ((((uint16_t)((uint32_t)attributes << 8) >> 8) & 0x40u) != 0u)
	{
		offset = ram.chain_offset_biased + 1u;
		if (offset >= 0x20u)
			return;
		io_write16(dreamland_chain_x_offset, offset - 0x10u);
		return;
	}
	offset_left = ram.chain_offset_biased - 1u;
	offset = offset_left;
	if ((int16_t)offset_left < 0)
		return;
	io_write16(dreamland_chain_x_offset, offset - 0x10u);
}

/* Sets the base's speeds to bring it to its holder's mouth: the holder's place plus the x offset, 48 up. */
void dreamland_boss_chain_stay_at_holder(struct object *object)
{
	struct object *holder = NULL;
	uint16_t holder_x = 0, chain_offset = 0, base_x = 0, holder_y = 0, base_y = 0, z = 0, z_2 = 0;
	struct object *target = NULL;

	target = OBJECT(object->target);
	holder = target;
	dreamland_boss_chain_shift_offset(holder);
	holder_x = holder->x;
	chain_offset = io_read16(dreamland_chain_x_offset);
	base_x = object->x;
	object->x_speed = (uint32_t)(uint8_t)(holder_x + chain_offset - base_x) << 8;
	holder_y = holder->y;
	base_y = object->y;
	object->y_speed = (uint32_t)(uint8_t)(holder_y - 2u - base_y) << 8;
	z = holder->z;
	z_2 = object->z;
	object->z_speed = (uint32_t)(uint8_t)(z + 0x30u - z_2) << 8;
}

/* Sets a link of the chain up with its animation and its hit box's height from object_1a_chain_links. */
void dreamland_boss_chain_link_setup(struct object *object)
{
	uint16_t setup = 0;
	uint8_t attributes = 0, parameter = 0, state = 0;
	uint16_t animation = 0;

	setup = dreamland_boss_chain_object_setup_ADDRESS;
	vector_object_setup(object, setup);
	object->flags = 0x80u;
	object->enemy_class = -1;
	attributes = object->attributes;
	object->attributes = (attributes & 0xCFu) | 0x10u;
	parameter = object->parameter;
	animation = (((uint32_t)object_1a_chain_links[(int8_t)((uint32_t)parameter << 1) / 2].animation << 8u) | (uint8_t)object_1a_chain_links[(int8_t)((uint32_t)parameter << 1) / 2].box_y_offset);
	object->animation = animation >> 8;
	object->box_dy = animation;
	state = object->state;
	object->state = state + 1u;
	dreamland_boss_chain_link_follow(object);
}

/* Sets the link's drawing order (field 08) from its place in the chain (field 32). */
void dreamland_boss_chain_link_order(struct object *object)
{
	uint8_t link_index = 0, state = 0;

	link_index = object->dreamland_boss_chain.link_index;
	object->frame_time = link_index;
	state = object->state;
	object->state = state + 1u;
	dreamland_boss_chain_link_follow(object);
}

/* Draws the next piece after this link at its offsets, passes the offsets and direction down the chain
   and takes the head's state. */
void dreamland_boss_chain_link_follow(struct object *object)
{
	uint8_t a = 0, direction = 0, flags = 0;
	struct object *chain_head = NULL, *next_link = NULL, *previous_link = NULL;
	uint8_t next_direction = 0, attributes = 0, attributes_2 = 0, lead_attributes = 0, queued_direction = 0, parameter = 0, flags_2 = 0;
	uint16_t link_x = 0, next_dx = 0, next_x = 0, next_dx_2 = 0, link_y = 0, next_y = 0, z = 0, next_dz = 0, z_2 = 0, next_dz_2 = 0;
	struct object *previous_link_2 = NULL, *next_link_2 = NULL, *previous_link_3 = NULL, *chain_head_2 = NULL;

	previous_link_2 = OBJECT(object->dreamland_boss_chain.previous_link);
	previous_link = previous_link_2;
	next_link_2 = OBJECT(object->dreamland_boss_chain.next_link);
	next_link = next_link_2;
	link_x = object->x;
	next_dx = object->dreamland_boss_chain.next_dx;
	next_x = next_link->x;
	next_link->x_speed = (uint32_t)(uint16_t)(((uint32_t)a << 8) | (uint8_t)((((uint32_t)a << 8) | (uint8_t)((((uint32_t)a << 8) | (uint8_t)link_x) + next_dx)) - next_x)) << 8;
	next_dx_2 = previous_link->dreamland_boss_chain.next_dx;
	a = (uint8_t)(next_dx_2 >> 8);
	object->dreamland_boss_chain.next_dx = ((uint32_t)a << 8) | (uint8_t)next_dx_2;
	link_y = object->y;
	next_y = next_link->y;
	a = (uint8_t)((((uint32_t)a << 8) | (uint8_t)((((uint32_t)a << 8) | (uint8_t)link_y) - 2u)) - next_y);
	next_link->y_speed = (uint32_t)a << 8;
	z = object->z;
	next_dz = object->dreamland_boss_chain.next_dz;
	z_2 = next_link->z;
	next_link->z_speed = (uint32_t)(uint8_t)((((uint32_t)a << 8) | (uint8_t)((((uint32_t)a << 8) | (uint8_t)z) + next_dz)) - z_2) << 8;
	next_dz_2 = previous_link->dreamland_boss_chain.next_dz;
	object->dreamland_boss_chain.next_dz = next_dz_2;
	previous_link_3 = OBJECT(object->dreamland_boss_chain.previous_link);
	previous_link = previous_link_3;
	next_direction = object->dreamland_boss_chain.next_direction;
	direction = next_direction;
	attributes = previous_link->attributes;
	attributes_2 = object->attributes;
	if ((attributes & attributes_2) == 0u)
		direction = 0u - direction;
	object->dreamland_boss_chain.direction = direction;
	lead_attributes = previous_link->dreamland_boss_chain.lead_attributes;
	object->attributes = lead_attributes;
	queued_direction = object->dreamland_boss_chain.queued_direction;
	object->dreamland_boss_chain.next_direction = queued_direction;
	parameter = object->parameter;
	if ((int8_t)parameter >= 0)
	{
		chain_head_2 = OBJECT(object->dreamland_boss_chain.chain_head);
		chain_head = chain_head_2;
		flags_2 = chain_head->flags;
		flags = flags_2;
		if ((int8_t)flags_2 < 0)
			object->flags = flags;
	}
	leftover_y = ADDRESS(next_link);
}

/* Sets the chain's head up on its idle path (object_1a_path), out of the enemy count. */
void dreamland_boss_chain_head_setup(struct object *object)
{
	uint16_t setup = 0;
	struct object *holder = NULL;
	uint8_t attributes = 0, parameter = 0, box_y_offset = 0, attributes_2 = 0, state = 0;
	struct object *target = NULL;

	setup = dreamland_boss_chain_head_object_setup_ADDRESS;
	vector_object_setup(object, setup);
	object->flags = 0x80u;
	attributes = object->attributes;
	object->attributes = (attributes & 0xCFu) | 0x10u;
	object->enemy_class = -1;
	object->dreamland_boss_chain_head.path_loops = 2u;
	object->dreamland_boss_chain_head.path = 0x79F3u;
	parameter = object->parameter;
	box_y_offset = object_1a_chain_links[(int8_t)((uint32_t)parameter << 1) / 2].box_y_offset;
	object->box_dy = box_y_offset;
	object->dreamland_boss_chain_head.path_wait = 4u;
	target = OBJECT(object->target);
	holder = target;
	attributes_2 = holder->attributes;
	object->dreamland_boss_chain_head.holder_attributes = attributes_2;
	state = object->state;
	object->state = state + 1u;
	leftover_y = 0x79F3u;
}

/* Moves the head along its path: each record a direction and a distance (mirrored as its holder faces)
   given to the chain's base; FFFF goes back to the path's loop as many times as it says. */
void dreamland_boss_chain_head_follow_path(struct object *object)
{
	uint8_t direction = 0, distance = 0;
	uint16_t loop_path = 0, path = 0;
	struct object *chain_base = NULL, *holder = NULL;
	uint8_t target_direction = 0, path_wait = 0, attributes = 0, path_loops = 0, next_loops = 0;
	uint16_t path_2 = 0, step_address = 0, step_word = 0, next_path = 0, loop_step_address = 0, loop_step_word = 0;
	struct object *target = NULL, *target_2 = NULL, *chain_base_2 = NULL;
	uint32_t next_direction_halfword = 0, next_direction_halfword_2 = 0;

	target = OBJECT(object->target);
	holder = target;
	target_direction = holder->target_direction;
	if (target_direction == 0u)
	{
		path_wait = object->dreamland_boss_chain_head.path_wait;
		object->dreamland_boss_chain_head.path_wait = path_wait - 1u;
		if (path_wait != 1u)
			return;
		object->dreamland_boss_chain_head.path_wait = 1u;
	}
	path_2 = object->dreamland_boss_chain_head.path;
	step_address = path_2;
	path = step_address + 2u;
	leftover_y = path;
	step_word = mem_read16(step_address);
	direction = (uint8_t)(step_word >> 8);
	distance = (uint8_t)step_word;
	if ((uint16_t)(((uint32_t)direction << 8) | distance) != 0xFFFFu)
	{
		ram.path_distance = distance;
		target_2 = OBJECT(object->target);
		holder = target_2;
		attributes = holder->attributes;
		if ((attributes & 0x40u) == 0u)
			direction = 0u - direction;
		direction += 0x40u;
		chain_base_2 = OBJECT(object->dreamland_boss_chain_head.chain_base);
		chain_base = chain_base_2;
		next_direction_halfword = ((uint32_t)direction << 8) | ram.path_distance;
		chain_base->dreamland_boss_chain.next_direction = (uint8_t)(next_direction_halfword >> 8u);
		chain_base->dreamland_boss_chain.next_distance = (uint8_t)next_direction_halfword;
		chain_base->dreamland_boss_chain.queued_direction = direction;
		object->dreamland_boss_chain_head.path = path;
		return;
	}
	path_loops = object->dreamland_boss_chain_head.path_loops;
	object->dreamland_boss_chain_head.path_loops = path_loops - 1u;
	if (path_loops != 1u)
		loop_path = mem_read16(path);
	else
	{
		next_loops = mem_read8(path + 4u);
		object->dreamland_boss_chain_head.path_loops = next_loops;
		next_path = mem_read16(path + 2u);
		loop_path = next_path;
	}
	loop_step_address = loop_path;
	path = loop_step_address + 2u;
	leftover_y = path;
	loop_step_word = mem_read16(loop_step_address);
	direction = (uint8_t)(loop_step_word >> 8);
	distance = (uint8_t)loop_step_word;
	ram.path_distance = distance;
	target_2 = OBJECT(object->target);
	holder = target_2;
	attributes = holder->attributes;
	if ((attributes & 0x40u) == 0u)
		direction = 0u - direction;
	direction += 0x40u;
	chain_base_2 = OBJECT(object->dreamland_boss_chain_head.chain_base);
	chain_base = chain_base_2;
	next_direction_halfword_2 = ((uint32_t)direction << 8) | ram.path_distance;
	chain_base->dreamland_boss_chain.next_direction = (uint8_t)(next_direction_halfword_2 >> 8u);
	chain_base->dreamland_boss_chain.next_distance = (uint8_t)next_direction_halfword_2;
	chain_base->dreamland_boss_chain.queued_direction = direction;
	object->dreamland_boss_chain_head.path = path;
}

/* Picks the head's next lash from object_1a_path_starts: its path, its wait, its time and when it
   sounds. */
void dreamland_boss_chain_head_choose_lash(struct object *object)
{
	uint8_t path_choice = 0;
	uint16_t start = 0;
	uint8_t lash_index = 0, lash_index_2 = 0, state = 0;
	uint16_t path = 0, count_3b = 0;

	object->dreamland_boss_chain_head.path_loops = 1u;
	lash_index = object->dreamland_boss_chain_head.lash_index;
	object->dreamland_boss_chain_head.lash_index = lash_index - 1u;
	lash_index_2 = object->dreamland_boss_chain_head.lash_index;
	path_choice = object_1a_path_choices[lash_index_2 & 7u];
	ram.lash_number = path_choice;
	start = object_1a_path_starts_ADDRESS + (int8_t)(((uint32_t)path_choice << 1) << 1);
	path = PATH_START(start)->path;
	object->dreamland_boss_chain_head.path = path;
	count_3b = (((uint32_t)PATH_START(start)->count_3b << 8u) | PATH_START(start)->count_3a);
	object->timer = count_3b >> 8;
	object->dreamland_boss_chain_head.lash_time = count_3b;
	object->dreamland_boss_chain_head.sound_time = object_1a_path_times[(int8_t)ram.lash_number];
	state = object->state;
	object->state = state + 1u;
	dreamland_boss_chain_head_follow_path(object);
}

/* Counts the wait down, then makes the head able to hit and hurt, with a sound. */
void dreamland_boss_chain_head_lash(struct object *object)
{
	uint16_t command = 0;
	uint8_t timer = 0, attributes = 0, state = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
	{
		dreamland_boss_chain_head_follow_path(object);
		return;
	}
	object->flags = 0xC0u;
	attributes = object->attributes;
	object->attributes = attributes | 0x83u;
	object->animation_flags = 0x80u;
	command = 0x6700u;
	vector_queue_sound(command);
	state = object->state;
	object->state = state + 1u;
	dreamland_boss_chain_head_follow_path(object);
}

/* Sounds at its moment and, when the lash's time is up, makes the head harmless and puts it back on its
   path. */
void dreamland_boss_chain_head_withdraw(struct object *object)
{
	uint16_t command = 0;
	uint8_t lash_time = 0, sound_time = 0, lash_time_2 = 0, attributes = 0;

	lash_time = object->dreamland_boss_chain_head.lash_time;
	sound_time = object->dreamland_boss_chain_head.sound_time;
	if (lash_time == sound_time)
	{
		command = 0x6A00u;
		vector_queue_sound(command);
	}
	lash_time_2 = object->dreamland_boss_chain_head.lash_time;
	object->dreamland_boss_chain_head.lash_time = lash_time_2 - 1u;
	if (lash_time_2 != 1u)
	{
		dreamland_boss_chain_head_follow_path(object);
		return;
	}
	object->flags = 0x80u;
	attributes = object->attributes;
	object->attributes = attributes & 0x7Fu;
	object->animation_flags = 0x80u;
	object->state = 1u;
	dreamland_boss_chain_head_follow_path(object);
}

/* Puts the head on the path that pulls it back in (object_1a_dive_path). */
void dreamland_boss_chain_head_retract(struct object *object)
{
	object->dreamland_boss_chain_head.path_loops = 0xFFu;
	object->dreamland_boss_chain_head.path = 0x7D72u;
	object->state = 1u;
	dreamland_boss_chain_head_follow_path(object);
}

/* Finds a free object among the 24 from 4D40 (the lists at 4D40, 4F80 and 5280), clears it but for field
   59 and marks it hidden; returns true with it in U. */
void find_free_object_from_4d40(struct object **p_object, uint32_t *p_found)
{
	uint32_t found = *p_found;
	uint8_t clear_high = 0, clear_low = 0, slots_left = 0;
	uint16_t cursor = 0, words_left = 0;
	struct object *object = NULL;
	struct object *saved_free_object = NULL;
	uint8_t slots_before = 0;
	uint16_t sprites = 0, kept_sprites = 0;

	object = OBJECT_NUMBER(8);
	slots_left = 0x18u;
	for (;;)
	{
		if (object->flags != 0u)
		{
			object = AFTER(object, 1);
			slots_before = slots_left;
			slots_left = slots_before - 1u;
			if (slots_before != 1u)
				continue;
			found = 0u;
			break;
		}
		sprites = object->sprites;
		ram.free_slot_sprites = sprites;
		saved_free_object = object;
		clear_high = 0u;
		clear_low = 0u;
		cursor = ADDRESS(object);
		words_left = 0x30u;
		while (words_left != 0u)
		{
			mem_write8(cursor, clear_high);
			mem_write8(cursor + 1u, clear_low);
			cursor += 2u;
			words_left--;
		}
		object = saved_free_object;
		kept_sprites = ram.free_slot_sprites;
		object->sprites = kept_sprites;
		object->flags = 4u;
		found = 1u;
		break;
	}
	*p_object = object;
	*p_found = found;
}

/* Gives the x and height offsets of a chain's link at a direction (A) and a distance (B), by
   object_1a_sines. */
void chain_link_offset(uint16_t direction_and_distance)
{
	uint8_t direction = 0, distance = 0;
	uint8_t quarter = 0;

	direction = (uint8_t)(direction_and_distance >> 8);
	distance = (uint8_t)direction_and_distance;
	ram.chain_direction_and_distance = ((uint32_t)direction << 8) | distance;
	direction &= 0x3Fu;
	ram.chain_quarter_direction = direction;
	ram.chain_link_dx_low = (uint16_t)((uint32_t)object_1a_sines[direction] * distance) >> 8;
	ram.chain_link_dz_low = (uint16_t)((uint32_t)object_1a_sines[(int8_t)((uint8_t)(0x3Fu - ram.chain_quarter_direction))] * ram.chain_distance) >> 8;
	ram.chain_link_dx_high = 0u;
	ram.chain_link_dz_high = 0u;
	if ((ram.chain_direction & 0x40u) != 0u)
	{
		distance = ram.chain_link_dz_low;
		ram.chain_link_dz_low = ram.chain_link_dx_low;
		ram.chain_link_dx_low = distance;
	}
	if ((int8_t)ram.chain_direction < 0)
		ram.chain_link_dz = 0u - ram.chain_link_dz;
	quarter = ram.chain_direction & 0xC0u;
	direction = quarter;
	if (quarter != 0u && direction != 0xC0u)
		ram.chain_link_dx = 0u - ram.chain_link_dx;
}
