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

/* Runs the Dreamland boss's shadow by its step. */
void dreamland_boss_shadow_update(struct object *object, uint8_t state)
{
	switch (state & 0x7F)
	{
	case DREAMLAND_BOSS_SHADOW_SETUP:
		dreamland_boss_shadow_setup(object);
		return;
	case DREAMLAND_BOSS_SHADOW_FOLLOW:
		dreamland_boss_shadow_follow(object);
		return;
	}
	unreachable();
}

/* Runs a piece of the boss's chain of balls by its step (the base, a link), then keeps it facing as its
   holder does. */
void dreamland_boss_chain_update(struct object *object, uint8_t state)
{
	switch (state & 0x7F)
	{
	case DREAMLAND_BOSS_CHAIN_SETUP:
		dreamland_boss_chain_setup(object);
		break;
	case DREAMLAND_BOSS_CHAIN_LEAD:
		dreamland_boss_chain_lead(object);
		break;
	case DREAMLAND_BOSS_CHAIN_LINK_SETUP:
		dreamland_boss_chain_link_setup(object);
		break;
	case DREAMLAND_BOSS_CHAIN_LINK_ORDER:
		dreamland_boss_chain_link_order(object);
		break;
	case DREAMLAND_BOSS_CHAIN_LINK_FOLLOW:
		dreamland_boss_chain_link_follow(object);
		break;
	case DREAMLAND_BOSS_CHAIN_POP & 0x7F:
	case DREAMLAND_BOSS_CHAIN_POP_2 & 0x7F:
		dreamland_boss_chain_pop(object);
		break;
	}
	dreamland_boss_chain_follow_facing(object);
}

/* Runs the head of the boss's chain by its step: it follows its paths and lashes out. */
void dreamland_boss_chain_head_update(struct object *object, uint8_t state)
{
	switch (state & 0x7F)
	{
	case DREAMLAND_BOSS_CHAIN_HEAD_SETUP:
		dreamland_boss_chain_head_setup(object);
		break;
	case DREAMLAND_BOSS_CHAIN_HEAD_FOLLOW_PATH:
		dreamland_boss_chain_head_follow_path(object);
		break;
	case DREAMLAND_BOSS_CHAIN_HEAD_CHOOSE_LASH:
		dreamland_boss_chain_head_choose_lash(object);
		break;
	case DREAMLAND_BOSS_CHAIN_HEAD_LASH:
		dreamland_boss_chain_head_lash(object);
		break;
	case DREAMLAND_BOSS_CHAIN_HEAD_WITHDRAW:
		dreamland_boss_chain_head_withdraw(object);
		break;
	case DREAMLAND_BOSS_CHAIN_HEAD_RETRACT:
		dreamland_boss_chain_head_retract(object);
		break;
	case DREAMLAND_BOSS_CHAIN_POP & 0x7F:
	case DREAMLAND_BOSS_CHAIN_POP_2 & 0x7F:
		dreamland_boss_chain_pop(object);
		break;
	}
	dreamland_boss_chain_follow_facing(object);
}

/* Runs an object that puts out a chain of balls and keeps facing the nearest player, by its step. */
void chain_holder_update(struct object *object, uint8_t state)
{
	switch (state & 0x7F)
	{
	case CHAIN_HOLDER_SETUP:
		chain_holder_setup(object);
		return;
	case CHAIN_HOLDER_PUT_OUT_CHAIN:
		chain_holder_put_out_chain(object);
		return;
	case CHAIN_HOLDER_WATCH:
		chain_holder_watch(object);
		return;
	}
}

/* Runs a ball the Dreamland boss spits by its step; it bursts when it hits something, and stretches with
   its speed in depth. */
void boss_ball_update(struct object *object, uint8_t state)
{
	switch (state & 0x7F)
	{
	case BOSS_BALL_SETUP:
		boss_ball_setup(object);
		break;
	case BOSS_BALL_FLY_OUT:
		boss_ball_fly_out(object);
		break;
	case BOSS_BALL_HOME_IN:
		boss_ball_home_in(object);
		break;
	case BOSS_BALL_LAND:
		boss_ball_land(object);
		break;
	case BOSS_BALL_BURST_OUT:
	case BOSS_BALL_BURST_OUT_2:
		boss_ball_burst_out(object);
		break;
	case BOSS_BALL_REMOVE:
	case BOSS_BALL_REMOVE_2:
		boss_ball_remove(object);
		break;
	case BOSS_BALL_BURST:
		boss_ball_burst(object);
		break;
	}
	if (object->flags & OBJECT_WAS_HIT)
		object->state = BOSS_BALL_BURST;
	int16_t y_speed = object->y_speed;
	uint16_t y_speed_size = y_speed < 0 ? -y_speed : y_speed;
	object->zoom_x = (y_speed_size >> 3) + PIXELS(1) / 4;
	object->flags |= OBJECT_ZOOMED;
	face_movement(object);
}

/* Runs a puff of the trail the boss's balls leave, by its step. */
void boss_ball_trail_update(struct object *object, uint8_t state)
{
	switch (state & 0x7F)
	{
	case BOSS_BALL_TRAIL_SETUP:
		boss_ball_trail_setup(object);
		return;
	case BOSS_BALL_TRAIL_FADE:
		boss_ball_trail_fade(object);
		return;
	}
	unreachable();
}

/* Stops the ball and turns it into sparks with a sound. */
static void boss_ball_blow_up(struct object *object)
{
	object->x_speed = 0;
	object->y_speed = 0;
	object->z_speed = 0;
	queue_sound(SOUND_BURST);
	object->kind = KIND_HIT_SPARKS;
	object->animation = ANIMATION_RESTART;
	object->state++;
}

/* Stops the ball that has hit something and bursts it with a sound. */
void boss_ball_burst(struct object *object)
{
	object->flags = OBJECT_SHOWN;
	boss_ball_blow_up(object);
}

/* Sets the spat ball up with its speed and time from dreamland_boss_launches, the way the boss faces,
   with a sound, aimed at the nearest player. */
void boss_ball_setup(struct object *object)
{
	start_object_from_setup(object, boss_ball_object_setup);
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_1;
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_IN_AIR;
	object->zoom_x = NORMAL_SIZE;
	object->zoom_y = NORMAL_SIZE;
	const struct launch *start = &dreamland_boss_launches[ram.random_number & 3];
	object->x_speed = start->speed << 8;
	object->timer = start->time;
	object->boss_ball.heading = 0;
	if (object->attributes & OBJECT_FACES_LEFT)
	{
		object->x_speed = -object->x_speed;
		object->boss_ball.heading = TURN / 2;
	}
	queue_sound(SOUND_SHOT);
	enemy_target_nearest_player(object);
	object->state++;
}

/* Flies the ball out, leaving a trail and rising unless near its player; then takes the turn toward him. */
void boss_ball_fly_out(struct object *object)
{
	if (--object->timer == 0)
	{
		object->target_direction = direction_to(object, target_of(object));
		object->boss_ball.turn = (int8_t)(object->target_direction - object->boss_ball.heading) >> 3;
		if (object->boss_ball.turn >= 2)
			object->timer = 10;
		else
			object->timer = 1;
		object->state++;
	}
	if (object->timer & 1)
		return;
	spawn_child_object(object, boss_ball_fly_out_child);
	int16_t dx = target_of(object)->x - object->x;
	uint16_t distance = dx < 0 ? -dx : dx;
	if (distance >= 32)
		object->z_speed += PIXELS(1) / 4;
}

/* Turns the ball toward its player a little each frame and brings it down, leaving a trail, until it
   lands. */
void boss_ball_home_in(struct object *object)
{
	if (--object->timer == 0)
	{
		object->timer = 64;
		set_speeds_from_direction(object, object->target_direction, WALK_PIXELS(8));
		object->state++;
		boss_ball_land(object);
		return;
	}
	if (!(object->timer & 1))
		spawn_child_object(object, boss_ball_fly_out_child);
	object->z_speed -= PIXELS(1) / 2;
	if (land_if_falling(object))
	{
		object->timer = 32;
		object->state++;
	}
	object->boss_ball.heading += object->boss_ball.turn;
	set_speeds_from_direction(object, object->boss_ball.heading, WALK_PIXELS(4));
}

/* Pulls the ball down; where it lands, or when its time is up, it bursts with its hit box and a sound. */
void boss_ball_land(struct object *object)
{
	object->z_speed -= PIXELS(1) / 8;
	if (land_if_falling(object))
	{
		if (floor_at_offset(object, 0) & 0x80)
		{
			boss_ball_blow_up(object);
			return;
		}
	}
	if (--object->timer != 0)
	{
		if (!(object->timer & 1))
			spawn_child_object(object, boss_ball_fly_out_child);
		return;
	}
	set_hit_box(object, boss_ball_land_box);
	boss_ball_blow_up(object);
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
	start_object_from_setup(object, boss_ball_trail_object_setup);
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
	start_object_from_setup(object, dreamland_boss_shadow_object_setup);
	object->flags = OBJECT_SHOWN;
	object->attributes = OBJECT_PRIORITY_1;
	object->state++;
}

/* Keeps the shadow under the boss; it goes when the boss's second form ends. */
void dreamland_boss_shadow_follow(struct object *object)
{
	struct object *boss = chain_of(object);

	if (boss->state != 0xA)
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
	start_object_from_setup(object, chain_holder_object_setup);
	object->timer = 128;
	object->state++;
}

/* Counts the wait down, then marks the boss as arrived and puts out its chain of balls, held by it. */
void chain_holder_put_out_chain(struct object *object)
{
	if (--object->timer != 0)
		return;
	ram.boss_arrived = 1;
	struct object *chain = spawn_child_object(object, chain_holder_put_out_chain_child);
	if (chain != NULL)
		set_target(chain, object);
	object->state++;
}

/* Every 256 frames starts its animation again and faces the nearest player. */
void chain_holder_watch(struct object *object)
{
	if ((uint8_t)ram.frame_count != 0)
		return;
	object->animation |= ANIMATION_RESTART;
	struct object *nearest_player = enemy_target_nearest_player(object);
	if (nearest_player->x <= object->x)
		object->attributes = OBJECT_FACES_LEFT;
	else
		object->attributes = 0;
}

/* Turns the chain's piece over when its holder turns. */
void dreamland_boss_chain_follow_facing(struct object *object)
{
	int8_t attributes = target_of(object)->attributes;

	if (attributes == object->dreamland_boss_chain.leap_distance)
		return;
	object->dreamland_boss_chain.leap_distance = attributes;
	if (attributes >= 0)
		object->attributes &= ~OBJECT_OWN_COLOUR;
	else
		object->attributes |= OBJECT_OWN_COLOUR | 3;
	object->animation_flags = ANIMATION_DRAW_NOW;
}

/* Runs the step of the chain's piece bursting, holding it still. */
void dreamland_boss_chain_pop(struct object *object)
{
	switch (object->action_step & 0x7F)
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
	queue_sound(SOUND_BURST);
	object->flags = OBJECT_SHOWN;
	object->kind = KIND_DREAMLAND_BOSS_BALLS;
	object->animation = ANIMATION_RESTART | 5;
	object->timer = 4;
	object->action_step++;
}

/* Four frames later bursts the piece before it in the chain. */
void dreamland_boss_chain_pop_next(struct object *object)
{
	if (--object->timer == 0)
	{
		previous_link_of(object)->state = DREAMLAND_BOSS_CHAIN_POP;
		object->timer = 4;
		object->action_step++;
	}
}

/* Frees the piece's slot four frames later. */
void dreamland_boss_chain_pop_end(struct object *object)
{
	if (--object->timer == 0)
		object->flags = OBJECT_FREE;
}

/* Puts a new link of the chain where the one before it is and ties one to the other. */
static void dreamland_boss_chain_tie_link(struct object *base, struct object *link, struct object *previous)
{
	base->dreamland_boss_chain.lead_attributes = 0;
	link->x = previous->x;
	link->y = previous->y;
	link->z = previous->z;
	link->dreamland_boss_chain.next_direction = 0;
	link->dreamland_boss_chain.next_distance = 2;
	link->dreamland_boss_chain.queued_direction = 0;
	link->target_direction = 2;
	link->dreamland_boss_chain.direction = 0;
	link->dreamland_boss_chain.path_wait = 16;
	set_target(link, target_of(base));
	set_chain_base(link, base);
	set_previous_link(link, previous);
	set_dreamland_boss_chain_next_link(previous, link);
	link->dreamland_boss_chain.next_dx = 0;
	link->dreamland_boss_chain.next_dz = 0;
	link->dreamland_boss_chain.link_index = ram.chain_pieces_left;
}

/* Builds the chain from its base on: its links and at the end its head, each tied to the one before. */
static void dreamland_boss_chain_build(struct object *object)
{
	struct object *previous_piece = object;

	do
	{
		if (ram.chain_pieces_left == 1)
		{
			struct object *piece = chain_head_link();

			piece->type = -2;
			piece->state = 0;
			dreamland_boss_chain_tie_link(object, piece, previous_piece);
			previous_piece = piece;
		}
		else
		{
			struct object *piece = find_free_object_from_4d40();

			if (piece != NULL)
			{
				piece->type = -1;
				piece->state = 2;
				dreamland_boss_chain_tie_link(object, piece, previous_piece);
				previous_piece = piece;
			}
		}
	} while (--ram.chain_pieces_left != 0);
}

/* Gives each piece of the chain its head and its parameter from the table. */
static void dreamland_boss_chain_set_links(struct object *object)
{
	const uint8_t *link_parameters = dreamland_boss_chain_link_parameters;
	struct object *previous_piece = object;

	do
	{
		set_chain_head(previous_piece, chain_head_link());
		previous_piece->parameter = *link_parameters;
		link_parameters++;
		previous_piece = dreamland_boss_chain_next_link_of(previous_piece);
	} while (previous_piece != chain_head_link());
	set_chain_head(previous_piece, chain_head_link());
	previous_piece->parameter = *link_parameters;
}

/* Sets the chain's base up and builds the chain: its links and its head, each tied to the next and the
   one before, held by the base's holder; with no room for the head the chain is not made. */
void dreamland_boss_chain_setup(struct object *object)
{
	start_object_from_setup(object, dreamland_boss_chain_object_setup);
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_1;
	object->flags = OBJECT_HIDDEN;
	object->enemy_class = -1;
	object->state++;
	ram.chain_pieces_left = 22;
	object->dreamland_boss_chain.next_direction = 0;
	object->dreamland_boss_chain.next_distance = 2;
	object->dreamland_boss_chain.queued_direction = 0;
	object->target_direction = 2;
	object->dreamland_boss_chain.lead_attributes = 2;
	object->dreamland_boss_chain.direction = 2;
	object->dreamland_boss_chain.path_wait = 16;
	set_previous_link(object, target_of(object));
	set_chain_base(object, object);
	struct object *piece;
	if (!take_free_object(&piece, 2))
	{
		object->flags = OBJECT_FREE;
		return;
	}
	set_chain_head_link(piece);
	dreamland_boss_chain_build(object);
	dreamland_boss_chain_set_links(object);
}

/* Unused: does nothing. */
void unused_dreamland_boss_chain_no_op(void)
{
}

/* Keeps the chain's base at its holder and draws the next piece after it, at the offset its direction
   and distance give. */
void dreamland_boss_chain_lead(struct object *object)
{
	object->dreamland_boss_chain.lead_attributes = object->attributes;
	struct object *next_link = dreamland_boss_chain_next_link_of(object);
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
	ram.chain_offset_biased = ram.dreamland_chain_x_offset + 16;
	if (object->attributes & OBJECT_FACES_LEFT)
	{
		uint16_t offset = ram.chain_offset_biased + 1;

		if (offset >= 32)
			return;
		ram.dreamland_chain_x_offset = offset - 16;
		return;
	}
	int16_t offset_left = ram.chain_offset_biased - 1;
	if (offset_left < 0)
		return;
	ram.dreamland_chain_x_offset = offset_left - 16;
}

/* Sets the base's speeds to bring it to its holder's mouth: the holder's place plus the x offset, 48 up. */
void dreamland_boss_chain_stay_at_holder(struct object *object)
{
	struct object *holder = target_of(object);

	dreamland_boss_chain_shift_offset(holder);
	object->x_speed = (uint8_t)(holder->x + ram.dreamland_chain_x_offset - object->x) << 8;
	object->y_speed = (holder->y - 2u - object->y) << 8;
	object->z_speed = (holder->z + 48u - object->z) << 8;
}

/* Sets a link of the chain up with its animation and its hit box's height from
   dreamland_boss_chain_links. */
void dreamland_boss_chain_link_setup(struct object *object)
{
	start_object_from_setup(object, dreamland_boss_chain_object_setup);
	object->flags = OBJECT_SHOWN;
	object->enemy_class = -1;
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_1;
	object->animation = dreamland_boss_chain_links[object->parameter & 0x7F].animation;
	object->box_dy = dreamland_boss_chain_links[object->parameter & 0x7F].box_y_offset;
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
	struct object *previous_link = previous_link_of(object);
	struct object *next_link = dreamland_boss_chain_next_link_of(object);

	next_link->x_speed = (uint8_t)(object->x + object->dreamland_boss_chain.next_dx - next_link->x) << 8;
	object->dreamland_boss_chain.next_dx = previous_link->dreamland_boss_chain.next_dx;
	next_link->y_speed = (object->y - 2u - next_link->y) << 8;
	next_link->z_speed = (uint8_t)(object->z + object->dreamland_boss_chain.next_dz - next_link->z) << 8;
	object->dreamland_boss_chain.next_dz = previous_link->dreamland_boss_chain.next_dz;
	previous_link = previous_link_of(object);
	object->dreamland_boss_chain.direction = object->dreamland_boss_chain.next_direction;
	if (!(previous_link->attributes & object->attributes))
		object->dreamland_boss_chain.direction = -object->dreamland_boss_chain.direction;
	object->attributes = previous_link->dreamland_boss_chain.lead_attributes;
	object->dreamland_boss_chain.next_direction = object->dreamland_boss_chain.queued_direction;
	if (!(object->parameter & 0x80))
	{
		uint8_t flags = chain_head_of(object)->flags;

		if (flags & 0x80)
			object->flags = flags;
	}
}

/* Sets the chain's head up on its idle path (dreamland_boss_first_lash_path), out of the enemy count. */
void dreamland_boss_chain_head_setup(struct object *object)
{
	start_object_from_setup(object, dreamland_boss_chain_head_object_setup);
	object->flags = OBJECT_SHOWN;
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_1;
	object->enemy_class = -1;
	object->dreamland_boss_chain_head.path_loops = 2;
	object->dreamland_boss_chain_head.path = data_place(dreamland_boss_first_lash_path);
	object->box_dy = dreamland_boss_chain_links[object->parameter & 0x7F].box_y_offset;
	object->dreamland_boss_chain_head.path_wait = 4;
	object->dreamland_boss_chain_head.holder_attributes = target_of(object)->attributes;
	object->state++;
}

/* Moves the head along its path: each record a direction and a distance (mirrored as its holder faces)
   given to the chain's base; FFFF goes back to the path's loop as many times as it says. */
void dreamland_boss_chain_head_follow_path(struct object *object)
{
	if (target_of(object)->target_direction == 0)
	{
		if (--object->dreamland_boss_chain_head.path_wait != 0)
			return;
		object->dreamland_boss_chain_head.path_wait = 1;
	}
	const struct path_step *step = LIST_OF(DREAMLAND_BOSS_DATA, struct path_step, object->dreamland_boss_chain_head.path);
	int8_t direction = step->direction;
	uint8_t distance = step->speed;
	if (direction != -1 || distance != 0xFF)
		ram.path_distance = distance;
	else
	{
		uint8_t path_high, path_low;

		if (--object->dreamland_boss_chain_head.path_loops != 0)
		{
			path_high = step[1].direction;
			path_low = step[1].speed;
		}
		else
		{
			object->dreamland_boss_chain_head.path_loops = step[3].direction;
			path_high = step[2].direction;
			path_low = step[2].speed;
		}
		object->dreamland_boss_chain_head.path = (path_high << 8) | path_low;
		step = DATA_OF(DREAMLAND_BOSS_DATA, struct path_step, object->dreamland_boss_chain_head.path);
		direction = step->direction;
		ram.path_distance = step->speed;
	}
	if (!(target_of(object)->attributes & OBJECT_FACES_LEFT))
		direction = -direction;
	direction += TURN / 4;
	struct object *chain_base = chain_head_base_of(object);
	chain_base->dreamland_boss_chain.next_direction = direction;
	chain_base->dreamland_boss_chain.next_distance = ram.path_distance;
	chain_base->dreamland_boss_chain.queued_direction = direction;
	object->dreamland_boss_chain_head.path += 2;
}

/* Picks the head's next lash from dreamland_boss_lash_paths: its path, its wait, its time and when it
   sounds. */
void dreamland_boss_chain_head_choose_lash(struct object *object)
{
	object->dreamland_boss_chain_head.path_loops = 1;
	object->dreamland_boss_chain_head.lash_index--;
	ram.lash_number = dreamland_boss_lash_choices[object->dreamland_boss_chain_head.lash_index & 7];
	const struct path_start *start = &dreamland_boss_lash_paths[ram.lash_number];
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
	if (--object->timer == 0)
	{
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
		object->attributes |= OBJECT_OWN_COLOUR | 3;
		object->animation_flags = ANIMATION_DRAW_NOW;
		queue_sound(SOUND_BOSS_CRIES);
		object->state++;
	}
	dreamland_boss_chain_head_follow_path(object);
}

/* Sounds at its moment and, when the lash's time is up, makes the head harmless and puts it back on its
   path. */
void dreamland_boss_chain_head_withdraw(struct object *object)
{
	if (object->dreamland_boss_chain_head.lash_time == object->dreamland_boss_chain_head.sound_time)
		queue_sound(SOUND_SWING);
	if (--object->dreamland_boss_chain_head.lash_time == 0)
	{
		object->flags = OBJECT_SHOWN;
		object->attributes &= ~OBJECT_OWN_COLOUR;
		object->animation_flags = ANIMATION_DRAW_NOW;
		object->state = DREAMLAND_BOSS_CHAIN_HEAD_FOLLOW_PATH;
	}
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

/* Takes the first free object of 24 from the ninth on, cleared but for its sprites and hidden; NULL when
   there is none. */
struct object *find_free_object_from_4d40(void)
{
	struct object *object = OBJECT_NUMBER(8);
	uint8_t slots_left = 24;

	for (;;)
	{
		if (object->flags != OBJECT_FREE)
		{
			object = AFTER(object, 1);
			slots_left--;
			if (slots_left != 0)
				continue;
			return NULL;
		}
		set_free_slot_sprites(sprites_of(object));
		clear_object(object);
		set_sprites(object, free_slot_sprites());
		object->flags = OBJECT_HIDDEN;
		return object;
	}
}

/* Works out the x and height offsets of a chain's link from its direction and distance, by
   dreamland_boss_sines. */
void chain_link_offset(uint8_t direction_2, uint8_t distance_2)
{
	ram.chain_quarter_direction = direction_2;
	ram.chain_direction_and_distance = (direction_2 << 8) | distance_2;
	ram.chain_quarter_direction &= 0x3F;
	ram.chain_link_dx_low = (dreamland_boss_sines[ram.chain_quarter_direction] * distance_2) >> 8;
	ram.chain_link_dz_low = (dreamland_boss_sines[63 - ram.chain_quarter_direction] * ram.chain_distance) >> 8;
	ram.chain_link_dx_high = 0;
	ram.chain_link_dz_high = 0;
	if (ram.chain_direction & 0x40)
	{
		uint8_t distance = ram.chain_link_dz_low;

		ram.chain_link_dz_low = ram.chain_link_dx_low;
		ram.chain_link_dx_low = distance;
	}
	if (ram.chain_direction & 0x80)
		ram.chain_link_dz = -ram.chain_link_dz;
	uint8_t quarter = ram.chain_direction & 0xC0;
	if (quarter != 0 && quarter != (TURN * 3) / 4)
		ram.chain_link_dx = -ram.chain_link_dx;
}
