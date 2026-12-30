/**
 *    Name:        bosses/dreamland_boss_objects.c
 *    Description: the Dreamland boss's balls, their trail, its shadow, its chain and the kind BB chain holder
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Stops the ball that has hit something and bursts it with a sound. */
void boss_ball_burst(struct object *object)
{
	object->flags = OBJECT_SHOWN;
	object->x_speed = 0;
	object->y_speed = 0;
	object->z_speed = 0;
	vector_queue_sound(SOUND_BURST);
	object->kind = KIND_HIT_SPARKS;
	object->animation = ANIMATION_RESTART;
	object->state++;
}

/* Sets the spat ball up with its speed and time from dreamland_boss_launches, the way the boss faces,
   with a sound, aimed at the nearest player. */
void boss_ball_setup(struct object *object)
{
	const struct launch *start = NULL;

	vector_object_setup(object, boss_ball_object_setup);
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_1;
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_IN_AIR;
	object->zoom_x = 0x40u;
	object->zoom_y = 0x40u;
	start = &dreamland_boss_launches[ram.random_number & 3u];
	object->x_speed = start->speed << 8;
	object->timer = start->time;
	object->boss_ball.heading = 0u;
	if ((object->attributes & OBJECT_FACES_LEFT) != 0u)
	{
		object->x_speed = -object->x_speed;
		object->boss_ball.heading = 0x80u;
	}
	vector_queue_sound(SOUND_SHOT);
	vector_choose_nearest_player(object);
	object->state++;
}

/* Flies the ball out, leaving a trail and rising unless near its player; then takes the turn toward him. */
void boss_ball_fly_out(struct object *object)
{
	struct object *ignored_object_2 = NULL, *target_player = NULL;
	uint32_t slot_found = 0;
	uint16_t distance = 0;
	int16_t dx = 0;

	if (--object->timer == 0u)
	{
		target_player = OBJECT(object->target);
		object->target_direction = vector_direction_to(object, target_player);
		object->boss_ball.turn = (int8_t)(object->target_direction - object->boss_ball.heading) >> 3;
		if (object->boss_ball.turn >= 2u)
			object->timer = 0xAu;
		else
			object->timer = 1u;
		object->state++;
	}
	if ((object->timer & 1u) != 0u)
		return;
	vector_spawn_child(object, &ignored_object_2, &slot_found, boss_ball_fly_out_child);
	target_player = OBJECT(object->target);
	dx = target_player->x - object->x;
	distance = dx < 0 ? -dx : dx;
	if (distance >= 0x20u)
		object->z_speed += 0x40u;
}

/* Turns the ball toward its player a little each frame and brings it down, leaving a trail, until it
   lands. */
void boss_ball_home_in(struct object *object)
{
	uint32_t landed = 0;
	struct object *child = NULL;

	if (--object->timer == 0u)
	{
		object->timer = 0x40u;
		vector_set_speed_by_direction(object, object->target_direction, 0x80u);
		object->state++;
		boss_ball_land(object);
		return;
	}
	if ((object->timer & 1u) == 0u)
		vector_spawn_child(object, &child, &landed, boss_ball_fly_out_child);
	object->z_speed -= 0x80u;
	if (vector_check_landing(object))
	{
		object->timer = 0x20u;
		object->state++;
	}
	object->boss_ball.heading += object->boss_ball.turn;
	vector_set_speed_by_direction(object, object->boss_ball.heading, 0x40u);
}

/* Pulls the ball down; where it lands, or when its time is up, it bursts with its hit box and a sound. */
void boss_ball_land(struct object *object)
{
	struct object *states = NULL;
	uint32_t no_floor = 0, landed = 0;
	uint8_t floor_cell = 0;

	object->z_speed -= 0x20u;
	landed = vector_check_landing(object);
	if (landed)
	{
		vector_floor_at_offset(object, 0u, &floor_cell, &no_floor);
		if ((floor_cell & 0x80u) != 0u)
		{
			object->x_speed = 0;
			object->y_speed = 0;
			object->z_speed = 0;
			vector_queue_sound(SOUND_BURST);
			object->kind = KIND_HIT_SPARKS;
			object->animation = ANIMATION_RESTART;
			object->state++;
			return;
		}
	}
	if (--object->timer != 0u)
	{
		if ((object->timer & 1u) == 0u)
			vector_spawn_child(object, &states, &landed, boss_ball_fly_out_child);
		return;
	}
	vector_set_hit_box(object, boss_ball_land_box);
	object->x_speed = 0;
	object->y_speed = 0;
	object->z_speed = 0;
	vector_queue_sound(SOUND_BURST);
	object->kind = KIND_HIT_SPARKS;
	object->animation = ANIMATION_RESTART;
	object->state++;
}

/* Makes the ball's burst harmless. */
void boss_ball_burst_out(struct object *object)
{
	object->flags = OBJECT_SHOWN;
	object->state++;
	boss_ball_remove(object);
}

/* Frees the ball's slot when its burst ends. */
void boss_ball_remove(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
		object->flags = OBJECT_FREE;
}

/* Sets the trail's puff up. */
void boss_ball_trail_setup(struct object *object)
{
	vector_object_setup(object, boss_ball_trail_object_setup);
	object->flags = OBJECT_SHOWN;
	object->attributes = OBJECT_PRIORITY_1;
	object->state++;
}

/* Frees the puff's slot when its animation ends. */
void boss_ball_trail_fade(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
		object->flags = OBJECT_FREE;
}

/* Sets the boss's shadow up. */
void dreamland_boss_shadow_setup(struct object *object)
{
	vector_object_setup(object, dreamland_boss_shadow_object_setup);
	object->flags = OBJECT_SHOWN;
	object->attributes = OBJECT_PRIORITY_1;
	object->state++;
}

/* Keeps the shadow under the boss; it goes when the boss's second form ends. */
void dreamland_boss_shadow_follow(struct object *object)
{
	struct object *boss = NULL;

	boss = OBJECT(object->dreamland_boss.chain);
	if (boss->state != 0xAu)
	{
		object->x_speed = (uint8_t)(boss->x - object->x) << 8;
		object->y_speed = (uint8_t)(boss->y - object->y) << 8;
		return;
	}
	object->flags = OBJECT_FREE;
}

/* Sets the chain holder up with a wait of 128 frames. */
void chain_holder_setup(struct object *object)
{
	vector_object_setup(object, chain_holder_object_setup);
	object->timer = 0x80u;
	object->state++;
}

/* Counts the wait down, then marks the boss as arrived and puts out its chain of balls, held by it. */
void chain_holder_put_out_chain(struct object *object)
{
	uint32_t slot_found = 0;
	struct object *chain = NULL;

	if (--object->timer != 0u)
		return;
	ram.boss_arrived = 1u;
	vector_spawn_child(object, &chain, &slot_found, chain_holder_put_out_chain_child);
	if (slot_found)
		chain->target = ADDRESS(object);
	object->state++;
}

/* Every 256 frames starts its animation again and faces the nearest player. */
void chain_holder_watch(struct object *object)
{
	struct object *nearest_player = NULL;

	if ((uint8_t)ram.frame_count != 0u)
		return;
	object->animation |= ANIMATION_RESTART;
	nearest_player = vector_choose_nearest_player(object);
	if (nearest_player->x <= object->x)
		object->attributes = OBJECT_FACES_LEFT;
	else
		object->attributes = 0u;
}

/* Turns the chain's piece over when its holder turns. */
void dreamland_boss_chain_follow_facing(struct object *object)
{
	int8_t attributes = 0;
	struct object *holder = NULL;

	holder = OBJECT(object->target);
	attributes = holder->attributes;
	if (attributes == object->dreamland_boss_chain.leap_distance)
		return;
	object->dreamland_boss_chain.leap_distance = attributes;
	if (attributes >= 0)
		object->attributes &= ~OBJECT_OWN_COLOUR;
	else
		object->attributes |= OBJECT_OWN_COLOUR | 3u;
	object->animation_flags = ANIMATION_DRAW_NOW;
}

/* Runs the step of the chain's piece bursting, holding it still. */
void dreamland_boss_chain_pop(struct object *object)
{
	switch (object->action_step & 0x7Fu)
	{
	case DREAMLAND_BOSS_CHAIN_POP_START:
		dreamland_boss_chain_pop_start(object);
		break;
	case DREAMLAND_BOSS_CHAIN_POP_NEXT:
		dreamland_boss_chain_pop_next(object);
		break;
	case DREAMLAND_BOSS_CHAIN_POP_END:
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
	vector_queue_sound(SOUND_BURST);
	object->flags = OBJECT_SHOWN;
	object->kind = KIND_DREAMLAND_BOSS_BALLS;
	object->animation = ANIMATION_RESTART | 5u;
	object->timer = 4u;
	object->action_step++;
}

/* Four frames later bursts the piece before it in the chain. */
void dreamland_boss_chain_pop_next(struct object *object)
{
	struct object *link = NULL;

	if (--object->timer == 0u)
	{
		link = OBJECT(object->dreamland_boss_chain.previous_link);
		link->state = DREAMLAND_BOSS_CHAIN_POP;
		object->timer = 4u;
		object->action_step++;
	}
}

/* Frees the piece's slot four frames later. */
void dreamland_boss_chain_pop_end(struct object *object)
{
	if (--object->timer == 0u)
		object->flags = OBJECT_FREE;
}

/* Sets the chain's base up and builds the chain: its links and its head, each tied to the next and the
   one before, held by the base's holder; with no room for the head the chain is not made. */
void dreamland_boss_chain_setup(struct object *object)
{
	uint32_t slot_found = 0;
	struct object *holder = NULL, *piece = NULL, *previous_piece = NULL;
	const uint8_t *link_parameters = NULL;
	struct object *target = NULL;

	vector_object_setup(object, dreamland_boss_chain_object_setup);
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_1;
	object->flags = OBJECT_HIDDEN;
	object->enemy_class = -1;
	object->state++;
	ram.chain_pieces_left = 0x16u;
	object->dreamland_boss_chain.next_direction = 0;
	object->dreamland_boss_chain.next_distance = 2u;
	object->dreamland_boss_chain.queued_direction = 0;
	object->target_direction = 2u;
	object->dreamland_boss_chain.lead_attributes = 2u;
	object->dreamland_boss_chain.direction = 2;
	object->dreamland_boss_chain.path_wait = 0x10u;
	holder = OBJECT(object->target);
	object->dreamland_boss_chain.previous_link = ADDRESS(holder);
	object->dreamland_boss_chain.chain_base = ADDRESS(object);
	vector_find_free_slot(2u, &piece, &slot_found);
	if (slot_found == 0u)
	{
		object->flags = OBJECT_FREE;
		return;
	}
	ram.chain_head_link = ADDRESS(piece);
	previous_piece = object;
	do
	{
		if (ram.chain_pieces_left == 1u)
		{
			piece = OBJECT(ram.chain_head_link);
			piece->type = -2;
			piece->state = 0u;
			object->dreamland_boss_chain.lead_attributes = 0u;
			piece->x = previous_piece->x;
			piece->y = previous_piece->y;
			piece->z = previous_piece->z;
			piece->dreamland_boss_chain.next_direction = 0;
			piece->dreamland_boss_chain.next_distance = 2u;
			piece->dreamland_boss_chain.queued_direction = 0;
			piece->target_direction = 2u;
			piece->dreamland_boss_chain.direction = 0;
			piece->dreamland_boss_chain.path_wait = 0x10u;
			target = OBJECT(object->target);
			piece->target = ADDRESS(target);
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
			find_free_object_from_4d40(&piece, &slot_found);
			if (slot_found)
			{
				piece->type = -1;
				piece->state = 2u;
				object->dreamland_boss_chain.lead_attributes = 0u;
				piece->x = previous_piece->x;
				piece->y = previous_piece->y;
				piece->z = previous_piece->z;
				piece->dreamland_boss_chain.next_direction = 0;
				piece->dreamland_boss_chain.next_distance = 2u;
				piece->dreamland_boss_chain.queued_direction = 0;
				piece->target_direction = 2u;
				piece->dreamland_boss_chain.direction = 0;
				piece->dreamland_boss_chain.path_wait = 0x10u;
				target = OBJECT(object->target);
				piece->target = ADDRESS(target);
				piece->dreamland_boss_chain.chain_base = ADDRESS(object);
				piece->dreamland_boss_chain.previous_link = ADDRESS(previous_piece);
				previous_piece->dreamland_boss_chain.next_link = ADDRESS(piece);
				piece->dreamland_boss_chain.next_dx = 0;
				piece->dreamland_boss_chain.next_dz = 0;
				piece->dreamland_boss_chain.link_index = ram.chain_pieces_left;
				previous_piece = piece;
			}
		}
	} while (--ram.chain_pieces_left != 0u);
	link_parameters = dreamland_boss_chain_link_parameters;
	previous_piece = object;
	do
	{
		previous_piece->dreamland_boss_chain.chain_head = ram.chain_head_link;
		previous_piece->parameter = *link_parameters;
		link_parameters++;
		previous_piece = OBJECT(previous_piece->dreamland_boss_chain.next_link);
	} while (ADDRESS(previous_piece) != ram.chain_head_link);
	previous_piece->dreamland_boss_chain.chain_head = ram.chain_head_link;
	previous_piece->parameter = *link_parameters;
}

/* Unused: does nothing. */
void unused_dreamland_boss_chain_no_op(void)
{
}

/* Keeps the chain's base at its holder and draws the next piece after it, at the offset its direction
   and distance give. */
void dreamland_boss_chain_lead(struct object *object)
{
	struct object *next_link = NULL;

	object->dreamland_boss_chain.lead_attributes = object->attributes;
	next_link = OBJECT(object->dreamland_boss_chain.next_link);
	next_link->dreamland_boss_chain.queued_direction = object->dreamland_boss_chain.next_direction;
	chain_link_offset(object->dreamland_boss_chain.direction, object->dreamland_boss_chain.next_distance);
	object->dreamland_boss_chain.next_dx = ram.chain_link_dx;
	object->dreamland_boss_chain.next_dz = ram.chain_link_dz;
	next_link->x_speed = (uint8_t)(object->x + ram.chain_link_dx - next_link->x) << 8;
	next_link->y_speed = (object->y - 2u - next_link->y) << 8;
	next_link->z_speed = (uint8_t)(object->z + ram.chain_link_dz - next_link->z) << 8;
	object->dreamland_boss_chain.direction = object->dreamland_boss_chain.next_direction;
	object->dreamland_boss_chain.next_direction = object->dreamland_boss_chain.queued_direction;
	dreamland_boss_chain_stay_at_holder(object);
}

/* Moves the chain's x offset from its holder, from -16 to 15, one pixel toward the side the holder
   faces. */
void dreamland_boss_chain_shift_offset(struct object *object)
{
	uint16_t offset = 0;
	int16_t offset_left = 0;

	ram.chain_offset_biased = ram.dreamland_chain_x_offset + 0x10u;
	if ((object->attributes & OBJECT_FACES_LEFT) != 0u)
	{
		offset = ram.chain_offset_biased + 1u;
		if (offset >= 0x20u)
			return;
		ram.dreamland_chain_x_offset = offset - 0x10u;
		return;
	}
	offset_left = ram.chain_offset_biased - 1u;
	if (offset_left < 0)
		return;
	ram.dreamland_chain_x_offset = offset_left - 0x10u;
}

/* Sets the base's speeds to bring it to its holder's mouth: the holder's place plus the x offset, 48 up. */
void dreamland_boss_chain_stay_at_holder(struct object *object)
{
	struct object *holder = NULL;

	holder = OBJECT(object->target);
	dreamland_boss_chain_shift_offset(holder);
	object->x_speed = (uint8_t)(holder->x + ram.dreamland_chain_x_offset - object->x) << 8;
	object->y_speed = (holder->y - 2u - object->y) << 8;
	object->z_speed = (holder->z + 0x30u - object->z) << 8;
}

/* Sets a link of the chain up with its animation and its hit box's height from
   dreamland_boss_chain_links. */
void dreamland_boss_chain_link_setup(struct object *object)
{
	vector_object_setup(object, dreamland_boss_chain_object_setup);
	object->flags = OBJECT_SHOWN;
	object->enemy_class = -1;
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_1;
	object->animation = dreamland_boss_chain_links[object->parameter & 0x7Fu].animation;
	object->box_dy = dreamland_boss_chain_links[object->parameter & 0x7Fu].box_y_offset;
	object->state++;
	dreamland_boss_chain_link_follow(object);
}

/* Sets the link's drawing order from its place in the chain, then makes it follow. */
void dreamland_boss_chain_link_order(struct object *object)
{
	object->frame_time = object->dreamland_boss_chain.link_index;
	object->state++;
	dreamland_boss_chain_link_follow(object);
}

/* Draws the next piece after this link at its offsets, passes the offsets and direction down the chain
   and takes the head's state. */
void dreamland_boss_chain_link_follow(struct object *object)
{
	uint8_t flags = 0;
	struct object *chain_head = NULL, *next_link = NULL, *previous_link = NULL;

	previous_link = OBJECT(object->dreamland_boss_chain.previous_link);
	next_link = OBJECT(object->dreamland_boss_chain.next_link);
	next_link->x_speed = (uint8_t)(object->x + object->dreamland_boss_chain.next_dx - next_link->x) << 8;
	object->dreamland_boss_chain.next_dx = previous_link->dreamland_boss_chain.next_dx;
	next_link->y_speed = (object->y - 2u - next_link->y) << 8;
	next_link->z_speed = (uint8_t)(object->z + object->dreamland_boss_chain.next_dz - next_link->z) << 8;
	object->dreamland_boss_chain.next_dz = previous_link->dreamland_boss_chain.next_dz;
	previous_link = OBJECT(object->dreamland_boss_chain.previous_link);
	object->dreamland_boss_chain.direction = object->dreamland_boss_chain.next_direction;
	if ((previous_link->attributes & object->attributes) == 0u)
		object->dreamland_boss_chain.direction = -object->dreamland_boss_chain.direction;
	object->attributes = previous_link->dreamland_boss_chain.lead_attributes;
	object->dreamland_boss_chain.next_direction = object->dreamland_boss_chain.queued_direction;
	if ((object->parameter & 0x80u) == 0u)
	{
		chain_head = OBJECT(object->dreamland_boss_chain.chain_head);
		flags = chain_head->flags;
		if ((flags & 0x80u) != 0u)
			object->flags = flags;
	}
}

/* Sets the chain's head up on its idle path (dreamland_boss_first_lash_path), out of the enemy count. */
void dreamland_boss_chain_head_setup(struct object *object)
{
	struct object *holder = NULL;

	vector_object_setup(object, dreamland_boss_chain_head_object_setup);
	object->flags = OBJECT_SHOWN;
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_1;
	object->enemy_class = -1;
	object->dreamland_boss_chain_head.path_loops = 2;
	object->dreamland_boss_chain_head.path = data_place(dreamland_boss_first_lash_path);
	object->box_dy = dreamland_boss_chain_links[object->parameter & 0x7Fu].box_y_offset;
	object->dreamland_boss_chain_head.path_wait = 4u;
	holder = OBJECT(object->target);
	object->dreamland_boss_chain_head.holder_attributes = holder->attributes;
	object->state++;
}

/* Moves the head along its path: each record a direction and a distance (mirrored as its holder faces)
   given to the chain's base; FFFF goes back to the path's loop as many times as it says. */
void dreamland_boss_chain_head_follow_path(struct object *object)
{
	const struct path_step *step = NULL;
	uint8_t direction_2 = 0, speed = 0, distance_2 = 0;
	int8_t direction = 0, direction_3 = 0;
	struct object *chain_base = NULL, *holder = NULL;

	holder = OBJECT(object->target);
	if (holder->target_direction == 0u)
	{
		if (--object->dreamland_boss_chain_head.path_wait != 0u)
			return;
		object->dreamland_boss_chain_head.path_wait = 1u;
	}
	step = LIST_OF(DREAMLAND_BOSS_DATA, struct path_step, object->dreamland_boss_chain_head.path);
	direction_3 = step->direction;
	distance_2 = step->speed;
	direction = direction_3;
	if (direction_3 != -1 || distance_2 != 0xFFu)
	{
		ram.path_distance = distance_2;
		holder = OBJECT(object->target);
		if ((holder->attributes & OBJECT_FACES_LEFT) == 0u)
			direction = -direction;
		direction += 0x40;
		chain_base = OBJECT(object->dreamland_boss_chain_head.chain_base);
		chain_base->dreamland_boss_chain.next_direction = direction;
		chain_base->dreamland_boss_chain.next_distance = ram.path_distance;
		chain_base->dreamland_boss_chain.queued_direction = direction;
		object->dreamland_boss_chain_head.path += 2u;
		return;
	}
	if (--object->dreamland_boss_chain_head.path_loops != 0u)
	{
		direction_2 = step[1].direction;
		speed = step[1].speed;
	}
	else
	{
		object->dreamland_boss_chain_head.path_loops = step[3].direction;
		direction_2 = step[2].direction;
		speed = step[2].speed;
	}
	object->dreamland_boss_chain_head.path = (direction_2 << 8) | speed;
	step = DATA_OF(DREAMLAND_BOSS_DATA, struct path_step, object->dreamland_boss_chain_head.path);
	direction = step->direction;
	ram.path_distance = step->speed;
	holder = OBJECT(object->target);
	if ((holder->attributes & OBJECT_FACES_LEFT) == 0u)
		direction = -direction;
	direction += 0x40;
	chain_base = OBJECT(object->dreamland_boss_chain_head.chain_base);
	chain_base->dreamland_boss_chain.next_direction = direction;
	chain_base->dreamland_boss_chain.next_distance = ram.path_distance;
	chain_base->dreamland_boss_chain.queued_direction = direction;
	object->dreamland_boss_chain_head.path += 2u;
}

/* Picks the head's next lash from dreamland_boss_lash_paths: its path, its wait, its time and when it
   sounds. */
void dreamland_boss_chain_head_choose_lash(struct object *object)
{
	const struct path_start *start = NULL;

	object->dreamland_boss_chain_head.path_loops = 1;
	object->dreamland_boss_chain_head.lash_index--;
	ram.lash_number = dreamland_boss_lash_choices[object->dreamland_boss_chain_head.lash_index & 7u];
	start = &dreamland_boss_lash_paths[ram.lash_number];
	object->dreamland_boss_chain_head.path = start->path;
	object->timer = start->wait;
	object->dreamland_boss_chain_head.lash_time = start->lash_time;
	object->dreamland_boss_chain_head.sound_time = dreamland_boss_lash_sound_times[ram.lash_number];
	object->state++;
	dreamland_boss_chain_head_follow_path(object);
}

/* Counts the wait down, then makes the head able to hit and hurt, with a sound. */
void dreamland_boss_chain_head_lash(struct object *object)
{
	if (--object->timer != 0u)
	{
		dreamland_boss_chain_head_follow_path(object);
		return;
	}
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	object->attributes |= OBJECT_OWN_COLOUR | 3u;
	object->animation_flags = ANIMATION_DRAW_NOW;
	vector_queue_sound(SOUND_BOSS_CRIES);
	object->state++;
	dreamland_boss_chain_head_follow_path(object);
}

/* Sounds at its moment and, when the lash's time is up, makes the head harmless and puts it back on its
   path. */
void dreamland_boss_chain_head_withdraw(struct object *object)
{
	if (object->dreamland_boss_chain_head.lash_time == object->dreamland_boss_chain_head.sound_time)
		vector_queue_sound(SOUND_SWING);
	if (--object->dreamland_boss_chain_head.lash_time != 0u)
	{
		dreamland_boss_chain_head_follow_path(object);
		return;
	}
	object->flags = OBJECT_SHOWN;
	object->attributes &= ~OBJECT_OWN_COLOUR;
	object->animation_flags = ANIMATION_DRAW_NOW;
	object->state = DREAMLAND_BOSS_CHAIN_HEAD_FOLLOW_PATH;
	dreamland_boss_chain_head_follow_path(object);
}

/* Puts the head on the path that pulls it back in (dreamland_boss_dive_path). */
void dreamland_boss_chain_head_retract(struct object *object)
{
	object->dreamland_boss_chain_head.path_loops = -1;
	object->dreamland_boss_chain_head.path = data_place(dreamland_boss_dive_path);
	object->state = DREAMLAND_BOSS_CHAIN_HEAD_FOLLOW_PATH;
	dreamland_boss_chain_head_follow_path(object);
}

/* Finds a free object among 24 starting at the ninth, clears it but for its sprites and marks it hidden;
   p_found tells whether there was one and p_object gives it. */
void find_free_object_from_4d40(struct object **p_object, uint32_t *p_found)
{
	uint32_t found = 0;
	uint8_t slots_left = 0;
	struct object *object = NULL;

	object = OBJECT_NUMBER(8);
	slots_left = 0x18u;
	for (;;)
	{
		if (object->flags != OBJECT_FREE)
		{
			object = AFTER(object, 1);
			slots_left--;
			if (slots_left != 0u)
				continue;
			found = 0u;
			break;
		}
		ram.free_slot_sprites = object->sprites;
		fill_words(ADDRESS(object), 0u, 0x30u);
		object->sprites = ram.free_slot_sprites;
		object->flags = OBJECT_HIDDEN;
		found = 1u;
		break;
	}
	*p_object = object;
	*p_found = found;
}

/* Works out the x and height offsets of a chain's link from its direction and distance, by
   dreamland_boss_sines. */
void chain_link_offset(uint8_t direction_2, uint8_t distance_2)
{
	uint8_t distance = 0, quarter = 0;

	ram.chain_quarter_direction = direction_2;
	ram.chain_direction_and_distance = (direction_2 << 8) | distance_2;
	ram.chain_quarter_direction &= 0x3Fu;
	ram.chain_link_dx_low = (dreamland_boss_sines[ram.chain_quarter_direction] * distance_2) >> 8;
	ram.chain_link_dz_low = (dreamland_boss_sines[0x3F - ram.chain_quarter_direction] * ram.chain_distance) >> 8;
	ram.chain_link_dx_high = 0u;
	ram.chain_link_dz_high = 0u;
	if ((ram.chain_direction & 0x40u) != 0u)
	{
		distance = ram.chain_link_dz_low;
		ram.chain_link_dz_low = ram.chain_link_dx_low;
		ram.chain_link_dx_low = distance;
	}
	if ((ram.chain_direction & 0x80u) != 0u)
		ram.chain_link_dz = -ram.chain_link_dz;
	quarter = ram.chain_direction & 0xC0u;
	if (quarter != 0u && quarter != 0xC0u)
		ram.chain_link_dx = -ram.chain_link_dx;
}
