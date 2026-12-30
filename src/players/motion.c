/**
 *    Name:        players/motion.c
 *    Description: a player's motion against walls, floors, the screen's edges and the scroll, and helpers on its speeds and partner
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Stops the player's (and its partner's) x or y speed where the next place is past the back line, the
   screen's edge, a wall or a floor too high, takes the floor it stands on and its priority, and keeps
   its life in its record. */
void player_check_motion(struct object *player)
{
	int16_t next_x = 0, floor_cell = 0;
	uint32_t floor_at_height = 0, floor_below_height = 0, floor_compare_overflow = 0, moved_y = 0, moved_x = 0;
	uint8_t floor_value = 0;
	struct object *mover = NULL;
	struct player_values *player_vars = NULL;

	if (player->player.teamed >= 0)
		mover = player;
	else
		mover = OBJECT(player->player.partner);
	moved_y = (((uint16_t)player->y << 8) | player->y_fraction) + player->y_speed;
	if ((int16_t)(((moved_y >> 8) & 0xFF00u) | (uint8_t)(moved_y >> 8)) < 0x98)
	{
		player->y_speed = 0;
		mover->y_speed = 0;
	}
	moved_x = ((player->x << 8) | player->x_fraction) + player->x_speed;
	next_x = moved_x >> 8;
	if (player->vitality == 0u)
	{
		if (next_x >= 0x5A)
		{
			ram.player_x_limit = 0x140;
			if (player->vitality != 0u)
			{
				if (ram.scene == SCENE_CEMETERY)
					ram.player_x_limit = 0x150;
			}
			else
				ram.player_x_limit += 0x26;
			if (ram.player_x_limit < next_x)
				player->x_speed = 0;
		}
		else
			player->x_speed = 0;
	}
	else if (next_x >= 0x70)
	{
		ram.player_x_limit = 0x140;
		if (player->vitality != 0u)
		{
			if (ram.scene == SCENE_CEMETERY)
				ram.player_x_limit = 0x150;
		}
		else
			ram.player_x_limit += 0x26;
		if (ram.player_x_limit < next_x)
			player->x_speed = 0;
	}
	else
		player->x_speed = 0;
	vector_floor_ahead(player, &floor_value, &floor_below_height);
	if ((floor_value & 0x80u) == 0u)
	{
		player_floor_against_height(player, floor_value, &floor_cell, &floor_at_height, &floor_below_height, &floor_compare_overflow);
		if ((floor_below_height ^ floor_compare_overflow) | floor_at_height)
		{
			player->floor_z = floor_cell;
			player->attributes = (player->attributes & ~OBJECT_PRIORITY) | ram.player_floor_priority;
			mover->x_speed = player->x_speed;
			player_vars = PLAYER_VALUES(ram.running_player_values);
			player_vars->kept_life = player->vitality;
			return;
		}
	}
	vector_floor_ahead_x(player, &floor_value, &floor_below_height);
	if ((floor_value & 0x80u) == 0u)
	{
		player_floor_against_height(player, floor_value, &floor_cell, &floor_at_height, &floor_below_height, &floor_compare_overflow);
		if ((floor_below_height ^ floor_compare_overflow) | floor_at_height)
		{
			player->y_speed = 0;
			mover->y_speed = 0;
			player->floor_z = floor_cell;
			player->attributes = (player->attributes & ~OBJECT_PRIORITY) | ram.player_floor_priority;
			mover->x_speed = player->x_speed;
			player_vars = PLAYER_VALUES(ram.running_player_values);
			player_vars->kept_life = player->vitality;
			return;
		}
	}
	player->x_speed = 0;
	vector_floor_ahead_y(player, &floor_value, &floor_below_height);
	if ((floor_value & 0x80u) != 0u)
	{
		player->y_speed = 0;
		mover->y_speed = 0;
		mover->x_speed = player->x_speed;
		player_vars = PLAYER_VALUES(ram.running_player_values);
		player_vars->kept_life = player->vitality;
		return;
	}
	player_floor_against_height(player, floor_value, &floor_cell, &floor_at_height, &floor_below_height, &floor_compare_overflow);
	if ((floor_below_height ^ floor_compare_overflow) | floor_at_height)
	{
		player->floor_z = floor_cell;
		player->attributes = (player->attributes & ~OBJECT_PRIORITY) | ram.player_floor_priority;
		mover->x_speed = player->x_speed;
		player_vars = PLAYER_VALUES(ram.running_player_values);
		player_vars->kept_life = player->vitality;
		return;
	}
	player->y_speed = 0;
	mover->y_speed = 0;
	mover->x_speed = player->x_speed;
	player_vars = PLAYER_VALUES(ram.running_player_values);
	player_vars->kept_life = player->vitality;
}

/* Compares the floor height under the player, 8 pixels a step, with the player's height, and keeps the
   floor's priority. */
void player_floor_against_height(struct object *player, uint8_t floor_cell, int16_t *p_floor_cell, uint32_t *p_floor_at_height, uint32_t *p_floor_below_height, uint32_t *p_floor_compare_overflow)
{
	int16_t height = 0, z = 0;
	uint16_t height_difference = 0;

	ram.player_floor_priority = floor_cell & 0x30u;
	height = (floor_cell & 0xFu) << 3;
	z = player->z;
	height_difference = height - z;
	*p_floor_cell = height;
	*p_floor_at_height = height_difference == 0u;
	*p_floor_below_height = height_difference >> 15;
	*p_floor_compare_overflow = (uint32_t)height - z != (uint32_t)(int16_t)(height - z);
}

/* Saves the player's life in its record; the player states that do nothing else run just this. */
void player_keep_life(struct object *player)
{
	struct player_values *player_vars = NULL;

	player_vars = PLAYER_VALUES(ram.running_player_values);
	player_vars->kept_life = player->vitality;
}

/* The floor's height at the player's next place (carry when it is a wall). */
void player_floor_at_next_place(struct object *player, int8_t *p_floor_cell, uint32_t *p_wall)
{
	uint32_t wall = 0, no_floor = 0;
	uint8_t floor_value = 0;
	int8_t floor_cell = 0;

	vector_floor_ahead(player, &floor_value, &no_floor);
	if (floor_value == 0xFFu)
	{
		wall = 1u;
		floor_cell = 0;
	}
	else
	{
		wall = 0u;
		floor_cell = (floor_value & 0xFu) << 3;
	}
	*p_floor_cell = floor_cell;
	*p_wall = wall;
}

/* Stops the player: no x, y or height speed. */
void player_stop(struct object *player)
{
	player->x_speed = 0;
	player->y_speed = 0;
	player->z_speed = 0;
}

/* Steers the player by the joystick: its x speed and facing from player_walk_velocities, then its y
   speed and the screen's scroll. */
uint16_t player_steer(struct object *player, uint8_t joystick)
{
	const struct velocity *steered = NULL;
	uint8_t x_speed_high = 0;
	int16_t x_speed = 0;

	steered = &player_walk_velocities[joystick & JOYSTICK];
	x_speed = steered->x_speed;
	x_speed_high = x_speed >> 8;
	if (x_speed == 0u)
	{
		player_request_scroll(steered, player);
		return data_place(steered) + 2u;
	}
	player->x_speed = x_speed;
	player->attributes = (player->attributes & ~OBJECT_FACES_LEFT) | (x_speed_high & OBJECT_FACES_LEFT);
	player_request_scroll(steered, player);
	return data_place(steered) + 2u;
}

/* Sets the player's y speed and asks the screen to scroll with it: sideways or up and down when it walks
   past the scroll line with no player left too far behind. */
void player_request_scroll(const struct velocity *velocity, struct object *player)
{
	uint16_t scroll_line_x = 0;
	int16_t others_line_y = 0, place_x = 0, place_y = 0, y_speed = 0;

	place_x = player->x;
	if ((player->attributes & OBJECT_FACES_LEFT) != 0u)
	{
		if (place_x < 0xC0)
		{
			scroll_line_x = 0x118u;
			if ((OBJECT_NUMBER(0)->flags == OBJECT_FREE || (int16_t)OBJECT_NUMBER(0)->x < scroll_line_x) && (OBJECT_NUMBER(2)->flags == OBJECT_FREE || (int16_t)OBJECT_NUMBER(2)->x < scroll_line_x) && (OBJECT_NUMBER(4)->flags == OBJECT_FREE || (int16_t)OBJECT_NUMBER(4)->x < scroll_line_x) && (OBJECT_NUMBER(6)->flags == OBJECT_FREE || (int16_t)OBJECT_NUMBER(6)->x < scroll_line_x))
				ram.players_push_x = player->x_speed;
		}
	}
	else if (place_x > 0x100)
	{
		scroll_line_x = 0x98u;
		if ((OBJECT_NUMBER(0)->flags == OBJECT_FREE || scroll_line_x < (int16_t)OBJECT_NUMBER(0)->x) && (OBJECT_NUMBER(2)->flags == OBJECT_FREE || scroll_line_x < (int16_t)OBJECT_NUMBER(2)->x) && (OBJECT_NUMBER(4)->flags == OBJECT_FREE || scroll_line_x < (int16_t)OBJECT_NUMBER(4)->x) && (OBJECT_NUMBER(6)->flags == OBJECT_FREE || scroll_line_x < (int16_t)OBJECT_NUMBER(6)->x))
		{
			ram.players_push_x = player->x_speed;
			place_y = player->y;
			y_speed = velocity->y_speed;
			player->y_speed = y_speed;
			if (y_speed == 0u)
				return;
			if (y_speed < 0)
			{
				if (place_y < ram.upper_scroll_line_y)
				{
					others_line_y = ram.upper_others_line_y;
					if ((OBJECT_NUMBER(0)->flags == OBJECT_FREE || OBJECT_NUMBER(0)->y < others_line_y) && (OBJECT_NUMBER(2)->flags == OBJECT_FREE || OBJECT_NUMBER(2)->y < others_line_y) && (OBJECT_NUMBER(4)->flags == OBJECT_FREE || OBJECT_NUMBER(4)->y < others_line_y) && (OBJECT_NUMBER(6)->flags == OBJECT_FREE || OBJECT_NUMBER(6)->y < others_line_y))
						ram.players_push_y += player->y_speed;
				}
			}
			else if (ram.lower_scroll_line_y < place_y)
			{
				others_line_y = ram.lower_others_line_y;
				if ((OBJECT_NUMBER(0)->flags == OBJECT_FREE || others_line_y < OBJECT_NUMBER(0)->y) && (OBJECT_NUMBER(2)->flags == OBJECT_FREE || others_line_y < OBJECT_NUMBER(2)->y) && (OBJECT_NUMBER(4)->flags == OBJECT_FREE || others_line_y < OBJECT_NUMBER(4)->y) && (OBJECT_NUMBER(6)->flags == OBJECT_FREE || others_line_y < OBJECT_NUMBER(6)->y))
				{
					ram.players_push_y += player->y_speed;
					return;
				}
			}
			return;
		}
	}
	place_y = player->y;
	y_speed = velocity->y_speed;
	player->y_speed = y_speed;
	if (y_speed == 0u)
		return;
	if (y_speed < 0)
	{
		if (place_y < ram.upper_scroll_line_y)
		{
			others_line_y = ram.upper_others_line_y;
			if ((OBJECT_NUMBER(0)->flags == OBJECT_FREE || OBJECT_NUMBER(0)->y < others_line_y) && (OBJECT_NUMBER(2)->flags == OBJECT_FREE || OBJECT_NUMBER(2)->y < others_line_y) && (OBJECT_NUMBER(4)->flags == OBJECT_FREE || OBJECT_NUMBER(4)->y < others_line_y) && (OBJECT_NUMBER(6)->flags == OBJECT_FREE || OBJECT_NUMBER(6)->y < others_line_y))
				ram.players_push_y += player->y_speed;
		}
	}
	else if (ram.lower_scroll_line_y < place_y)
	{
		others_line_y = ram.lower_others_line_y;
		if ((OBJECT_NUMBER(0)->flags == OBJECT_FREE || others_line_y < OBJECT_NUMBER(0)->y) && (OBJECT_NUMBER(2)->flags == OBJECT_FREE || others_line_y < OBJECT_NUMBER(2)->y) && (OBJECT_NUMBER(4)->flags == OBJECT_FREE || others_line_y < OBJECT_NUMBER(4)->y) && (OBJECT_NUMBER(6)->flags == OBJECT_FREE || others_line_y < OBJECT_NUMBER(6)->y))
		{
			ram.players_push_y += player->y_speed;
			return;
		}
	}
}

/* Places a carried object at the offsets for the player's character, x turned by the way it faces, then
   its height. */
uint16_t player_place_carried(struct object *carried, const struct carried_offset *offsets, struct object *player)
{
	const struct carried_offset *offset = NULL;
	int8_t x_offset = 0;

	offset = &offsets[player->kind];
	x_offset = offset->x;
	if ((player->attributes & OBJECT_FACES_LEFT) != 0u)
		x_offset = -x_offset;
	carried->x = x_offset + player->x;
	player_place_carried_above(carried, player, offset->height);
	return data_place(offset) + 1u;
}

/* Puts the carried object B above the player's height, just in front of it, with the player's speeds. */
void player_place_carried_above(struct object *carried, struct object *player, int8_t height)
{
	carried->z = height + player->z;
	carried->y = player->y - 2u;
	carried->x_fraction = player->x_fraction;
	carried->y_fraction = player->y_fraction;
	carried->z_fraction = player->z_fraction;
	carried->y_speed = player->y_speed;
	carried->z_speed = player->z_speed;
	carried->animation_flags |= ANIMATION_DRAW_NOW;
}

/* Undoes a team-up: both players stand again. */
void player_team_split(struct object *partner, struct object *player)
{
	player->player.player_state = PLAYER_STAND;
	partner->player.player_state = 0u;
	player->animation = ANIMATION_RESTART;
	partner->animation = ANIMATION_RESTART;
	player_team_release(partner, player);
}

/* Lets the two players of a team-up go: shown, no longer teamed, the partner on the same floor, each
   with its own shadow. */
void player_team_release(struct object *partner, struct object *player)
{
	player->flags |= OBJECT_SHOWN;
	partner->flags |= OBJECT_SHOWN;
	player->timer = 0u;
	player->player.attack_started = 0u;
	partner->timer = 0u;
	partner->player.attack_started = 0u;
	player->player.state_frames = 1u;
	player->player.teamed = 0;
	partner->player.state_frames = 1u;
	partner->player.teamed = 0;
	player->player.hold_presses = 0u;
	partner->player.hold_presses = 0u;
	player->player.team_spare = 0u;
	partner->player.team_spare = 0u;
	partner->floor_z = player->floor_z;
	player->shadow_player = player->kind << 4;
	partner->shadow_player = partner->kind << 4;
}

/* The partner takes the player's speeds and place. */
void player_team_follow(struct object *partner, struct object *player)
{
	partner->x_speed = player->x_speed;
	partner->y_speed = player->y_speed;
	partner->z_speed = player->z_speed;
	partner->x = player->x;
	partner->y = player->y;
	partner->z = player->z;
}

/* Checks the player's next x against the screen's edges and the floor ahead: stops it with carry where
   it can not go, else takes that floor. */
void player_check_screen_edges(struct object *player, uint32_t *p_no_crash, uint32_t *p_blocked_ahead)
{
	uint32_t no_crash = 0, blocked_ahead = 0, no_floor = 0;
	uint8_t floor_value = 0, stopped_flag = 0;
	int16_t height = 0, next_x = 0;

	ram.screen_left_edge = 0x70;
	ram.screen_right_edge = 0x140;
	if (player->vitality == 0u && player->z != 0u)
	{
		ram.screen_left_edge -= 0x16;
		ram.screen_right_edge += 0x26;
	}
	vector_floor_ahead_x(player, &floor_value, &no_floor);
	if ((floor_value & 0x80u) != 0u)
	{
		player->x_speed = 0;
		player->y_speed = 0;
		if (player->vitality != 0u)
			stopped_flag = 0xFFu;
		else
			stopped_flag = 0u;
		blocked_ahead = 1u;
		no_crash = (uint8_t)~stopped_flag == 0u;
	}
	else
	{
		ram.edge_floor_priority = floor_value & 0x30u;
		player->attributes = (player->attributes & ~OBJECT_PRIORITY) | ram.edge_floor_priority;
		height = (floor_value & 0xFu) << 3;
		if (player->z < height)
		{
			player->x_speed = 0;
			player->y_speed = 0;
			if (player->vitality != 0u)
				stopped_flag = 0xFFu;
			else
				stopped_flag = 0u;
			blocked_ahead = 1u;
			no_crash = (uint8_t)~stopped_flag == 0u;
		}
		else
		{
			next_x = (player->x_speed + ((player->x << 8) | player->x_fraction)) >> 8;
			if (ram.screen_left_edge <= next_x && next_x <= ram.screen_right_edge)
			{
				player->floor_z = height;
				no_crash = 1u;
				blocked_ahead = 0u;
			}
			else
			{
				player->x_speed = 0;
				player->y_speed = 0;
				if (player->vitality != 0u)
					stopped_flag = 0xFFu;
				else
					stopped_flag = 0u;
				blocked_ahead = 1u;
				no_crash = (uint8_t)~stopped_flag == 0u;
			}
		}
	}
	*p_no_crash = no_crash;
	*p_blocked_ahead = blocked_ahead;
}
