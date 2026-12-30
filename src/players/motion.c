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

/* Stops the player at the screen's right edge, which is farther off in the cemetery and for one with no
   life left. */
static void player_stop_at_right_edge(struct object *player, int16_t next_x)
{
	ram.player_x_limit = 320;
	if (player->vitality != 0)
	{
		if (ram.scene == SCENE_CEMETERY)
			ram.player_x_limit = 336;
	}
	else
		ram.player_x_limit += 38;
	if (ram.player_x_limit < next_x)
		player->x_speed = 0;
}

/* The player takes the height and the priority of its floor, its partner goes as fast, and its life is
   kept. */
static void player_stand_on_floor(struct object *player, struct object *mover, int16_t floor_cell)
{
	player->floor_z = floor_cell;
	player->attributes = (player->attributes & ~OBJECT_PRIORITY) | ram.player_floor_priority;
	mover->x_speed = player->x_speed;
	running_player_values()->kept_life = player->vitality;
}

/* Stops the player before the back line and at the screen's edges. */
static void player_stop_at_edges(struct object *player, struct object *mover)
{
	uint32_t moved_y = (((uint16_t)player->y << 8) | player->y_fraction) + player->y_speed;

	if ((int16_t)(moved_y >> 8) < 152)
	{
		player->y_speed = 0;
		mover->y_speed = 0;
	}
	uint32_t moved_x = ((player->x << 8) | player->x_fraction) + player->x_speed;
	int16_t next_x = moved_x >> 8;
	if (player->vitality == 0)
	{
		if (next_x >= 90)
			player_stop_at_right_edge(player, next_x);
		else
			player->x_speed = 0;
	}
	else if (next_x >= 112)
		player_stop_at_right_edge(player, next_x);
	else
		player->x_speed = 0;
}

/* Stops the player's (and its partner's) x or y speed where the next place is past the back line, the
   screen's edge, a wall or a floor too high, takes the floor it stands on and its priority, and keeps
   its life in its record. */
void player_check_motion(struct object *player)
{
	struct object *mover;

	if (player->player.teamed >= 0)
		mover = player;
	else
		mover = player_partner_of(player);
	player_stop_at_edges(player, mover);
	uint8_t floor_value = vector_floor_ahead(player);
	if (!(floor_value & 0x80))
	{
		int16_t floor_cell = player_floor_against_height(floor_value);

		if (floor_cell <= player->z)
		{
			player_stand_on_floor(player, mover, floor_cell);
			return;
		}
	}
	floor_value = vector_floor_ahead_x(player);
	if (!(floor_value & 0x80))
	{
		int16_t floor_cell = player_floor_against_height(floor_value);

		if (floor_cell <= player->z)
		{
			player->y_speed = 0;
			mover->y_speed = 0;
			player_stand_on_floor(player, mover, floor_cell);
			return;
		}
	}
	player->x_speed = 0;
	floor_value = vector_floor_ahead_y(player);
	if (floor_value & 0x80)
	{
		player->y_speed = 0;
		mover->y_speed = 0;
	}
	else
	{
		int16_t floor_cell = player_floor_against_height(floor_value);

		if (floor_cell <= player->z)
		{
			player->floor_z = floor_cell;
			player->attributes = (player->attributes & ~OBJECT_PRIORITY) | ram.player_floor_priority;
		}
		else
		{
			player->y_speed = 0;
			mover->y_speed = 0;
		}
	}
	mover->x_speed = player->x_speed;
	running_player_values()->kept_life = player->vitality;
}

/* The height of a floor cell, 8 pixels a step; keeps the floor's priority. */
int16_t player_floor_against_height(uint8_t floor_cell)
{
	ram.player_floor_priority = floor_cell & 0x30;
	return (floor_cell & 0xF) << 3;
}

/* Saves the player's life in its record; the player states that do nothing else run just this. */
void player_keep_life(struct object *player)
{
	running_player_values()->kept_life = player->vitality;
}

/* The floor's height at the player's next place. True when it is a wall. */
bool player_floor_at_next_place(struct object *player, int8_t *p_floor_cell)
{
	uint8_t floor_value = vector_floor_ahead(player);
	bool wall;
	int8_t floor_cell;

	if (floor_value == 0xFF)
	{
		wall = true;
		floor_cell = 0;
	}
	else
	{
		wall = false;
		floor_cell = (floor_value & 0xF) << 3;
	}
	*p_floor_cell = floor_cell;
	return wall;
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
	const struct velocity *steered = &player_walk_velocities[joystick & JOYSTICK];
	int16_t x_speed = steered->x_speed;
	uint8_t x_speed_high = x_speed >> 8;

	if (x_speed)
	{
		player->x_speed = x_speed;
		player->attributes = (player->attributes & ~OBJECT_FACES_LEFT) | (x_speed_high & OBJECT_FACES_LEFT);
	}
	player_request_scroll(steered, player);
	return data_place(steered) + 2;
}

/* Sets the player's y speed and asks the screen to scroll with it: sideways or up and down when it walks
   past the scroll line with no player left too far behind. */
void player_request_scroll(const struct velocity *velocity, struct object *player)
{
	int16_t place_x = player->x;

	if (player->attributes & OBJECT_FACES_LEFT)
	{
		if (place_x < 192)
		{
			uint16_t scroll_line_x = 280;

			if ((OBJECT_NUMBER(0)->flags == OBJECT_FREE || (int16_t)OBJECT_NUMBER(0)->x < scroll_line_x) && (OBJECT_NUMBER(2)->flags == OBJECT_FREE || (int16_t)OBJECT_NUMBER(2)->x < scroll_line_x) && (OBJECT_NUMBER(4)->flags == OBJECT_FREE || (int16_t)OBJECT_NUMBER(4)->x < scroll_line_x) && (OBJECT_NUMBER(6)->flags == OBJECT_FREE || (int16_t)OBJECT_NUMBER(6)->x < scroll_line_x))
				ram.players_push_x = player->x_speed;
		}
	}
	else if (place_x > 256)
	{
		uint16_t scroll_line_x = 152;

		if ((OBJECT_NUMBER(0)->flags == OBJECT_FREE || scroll_line_x < (int16_t)OBJECT_NUMBER(0)->x) && (OBJECT_NUMBER(2)->flags == OBJECT_FREE || scroll_line_x < (int16_t)OBJECT_NUMBER(2)->x) && (OBJECT_NUMBER(4)->flags == OBJECT_FREE || scroll_line_x < (int16_t)OBJECT_NUMBER(4)->x) && (OBJECT_NUMBER(6)->flags == OBJECT_FREE || scroll_line_x < (int16_t)OBJECT_NUMBER(6)->x))
			ram.players_push_x = player->x_speed;
	}
	int16_t place_y = player->y;
	int16_t y_speed = velocity->y_speed;
	player->y_speed = y_speed;
	if (y_speed == 0)
		return;
	if (y_speed < 0)
	{
		if (place_y < ram.upper_scroll_line_y)
		{
			int16_t others_line_y = ram.upper_others_line_y;

			if ((OBJECT_NUMBER(0)->flags == OBJECT_FREE || OBJECT_NUMBER(0)->y < others_line_y) && (OBJECT_NUMBER(2)->flags == OBJECT_FREE || OBJECT_NUMBER(2)->y < others_line_y) && (OBJECT_NUMBER(4)->flags == OBJECT_FREE || OBJECT_NUMBER(4)->y < others_line_y) && (OBJECT_NUMBER(6)->flags == OBJECT_FREE || OBJECT_NUMBER(6)->y < others_line_y))
				ram.players_push_y += player->y_speed;
		}
	}
	else if (ram.lower_scroll_line_y < place_y)
	{
		int16_t others_line_y = ram.lower_others_line_y;

		if ((OBJECT_NUMBER(0)->flags == OBJECT_FREE || others_line_y < OBJECT_NUMBER(0)->y) && (OBJECT_NUMBER(2)->flags == OBJECT_FREE || others_line_y < OBJECT_NUMBER(2)->y) && (OBJECT_NUMBER(4)->flags == OBJECT_FREE || others_line_y < OBJECT_NUMBER(4)->y) && (OBJECT_NUMBER(6)->flags == OBJECT_FREE || others_line_y < OBJECT_NUMBER(6)->y))
			ram.players_push_y += player->y_speed;
	}
}

/* Places a carried object at the offsets for the player's character, x turned by the way it faces, then
   its height. */
uint16_t player_place_carried(struct object *carried, const struct carried_offset *offsets, struct object *player)
{
	const struct carried_offset *offset = &offsets[player->kind];
	int8_t x_offset = offset->x;

	if (player->attributes & OBJECT_FACES_LEFT)
		x_offset = -x_offset;
	carried->x = x_offset + player->x;
	player_place_carried_above(carried, player, offset->height);
	return data_place(offset) + 1;
}

/* Puts the carried object B above the player's height, just in front of it, with the player's speeds. */
void player_place_carried_above(struct object *carried, struct object *player, int8_t height)
{
	carried->z = height + player->z;
	carried->y = player->y - 2;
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
	partner->player.player_state = PLAYER_STAND;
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
	player->timer = 0;
	player->player.attack_started = 0;
	partner->timer = 0;
	partner->player.attack_started = 0;
	player->player.state_frames = 1;
	player->player.teamed = 0;
	partner->player.state_frames = 1;
	partner->player.teamed = 0;
	player->player.hold_presses = 0;
	partner->player.hold_presses = 0;
	player->player.team_spare = 0;
	partner->player.team_spare = 0;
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

/* Checks the player's next x against the screen's edges and the floor ahead: stops it where it can not
   go (true), else takes that floor. */
bool player_check_screen_edges(struct object *player)
{
	ram.screen_left_edge = 112;
	ram.screen_right_edge = 320;
	if (player->vitality == 0 && player->z != 0)
	{
		ram.screen_left_edge -= 22;
		ram.screen_right_edge += 38;
	}
	uint8_t floor_value = vector_floor_ahead_x(player);
	if (!(floor_value & 0x80))
	{
		ram.edge_floor_priority = floor_value & 0x30;
		player->attributes = (player->attributes & ~OBJECT_PRIORITY) | ram.edge_floor_priority;
		int16_t height = (floor_value & 0xF) << 3;
		if (player->z >= height)
		{
			int16_t next_x = (player->x_speed + ((player->x << 8) | player->x_fraction)) >> 8;

			if (ram.screen_left_edge <= next_x && next_x <= ram.screen_right_edge)
			{
				player->floor_z = height;
				return false;
			}
		}
	}
	player->x_speed = 0;
	player->y_speed = 0;
	return true;
}
