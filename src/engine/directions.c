/**
 *    Name:        engine/directions.c
 *    Description: speeds from a direction, the sine tables, the direction from one object to another
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Turns the object to face the way field target_direction points (left when it is 40 to BF). */
void face_target(struct object *object)
{
	object->attributes &= ~OBJECT_FACES_LEFT;
	if (object->target_direction >= TURN / 4 && object->target_direction < (TURN * 3) / 4)
		object->attributes |= OBJECT_FACES_LEFT;
}

/* Turns the object to face the way it moves across, when it moves. */
void face_movement(struct object *object)
{
	if (object->x_speed == 0)
		return;
	if (object->x_speed >= 0)
		object->attributes &= ~OBJECT_FACES_LEFT;
	else
		object->attributes |= OBJECT_FACES_LEFT;
}

/* Finds the nearest player in play to the object (nearest_player_found, nearest_player_distance). True
   when there is one. */
bool find_nearest_player(struct object *object, uint8_t *p_distance_low)
{
	uint8_t distance_low = *p_distance_low;
	bool player_found;

	if (ram.stage_player_count != 0)
	{
		struct object *player = OBJECT_NUMBER(0);
		uint16_t distance = 0x7FFF;

		ram.nearest_player_distance = 0x7FFF;
		for (uint8_t players_to_check = 0; players_to_check < 4; players_to_check++)
		{
			if (player->flags != OBJECT_FREE && !(player->state & 0x80))
			{
				int16_t x_distance = object->x - player->x;

				if (x_distance < 0)
					x_distance = -x_distance;
				distance = object->y - player->y;
				if (distance & 0x8000)
					distance = -distance;
				distance += x_distance;
				if (distance < ram.nearest_player_distance)
				{
					ram.nearest_player_distance = distance;
					set_nearest_player_found(player);
				}
			}
			player = AFTER(player, 2);
		}
		distance_low = distance;
		player_found = ram.nearest_player_distance_high < 0x7F;
	}
	else
		player_found = false;
	*p_distance_low = distance_low;
	return player_found;
}

/* Sets the object's y and x speeds from a direction (in 256ths of a turn, 40 a quarter: 0 is +x, 40 +y)
   and a speed: the speed times the sine and the cosine, over 16. */
void set_speeds_from_direction(struct object *object, uint8_t walk_direction, uint8_t walk_speed)
{
	object->y_speed = scaled_sine(walk_direction, walk_speed);
	object->x_speed = scaled_sine_from_table(sines, walk_direction + TURN / 4, walk_speed);
}

/* The sine of a direction (sines) times a factor, over 16, signed. */
int16_t scaled_sine(uint8_t walk_direction, uint8_t walk_speed)
{
	return scaled_sine_from_table(sines, walk_direction, walk_speed);
}

/* The sine of a direction times a factor, over 16, signed, from the quarter-wave table given. */
int16_t scaled_sine_from_table(const uint8_t *quarter_wave, uint8_t direction, uint8_t walk_speed)
{
	ram.sine_direction = direction;
	direction &= 0x7F;
	if (direction & 0x40)
		direction = TURN / 4 - (direction & 0x3F);
	uint8_t sine = quarter_wave[direction];
	if (walk_speed != 0)
	{
		uint8_t product_high = (sine * walk_speed) >> 8;

		walk_speed = sine * walk_speed;
		sine = product_high;
	}
	int16_t heading = ((sine << 8) | walk_speed) >> 4;
	if (ram.sine_direction < 0)
		heading = -heading;
	return heading;
}

/* Gives the signed sine of a direction at walking speed, from the walk_sines quarter wave (1.25 pixels a
   frame at a quarter turn). */
int16_t walk_sine(uint8_t sine)
{
	return walk_sine_from_table(walk_sines, sine);
}

/* The sine of a direction from the quarter-wave table given, times 16, signed. */
int16_t walk_sine_from_table(const uint8_t *quarter_wave, uint8_t heading)
{
	ram.sine_direction = heading;
	heading &= 0x7F;
	if (heading & 0x40)
		heading = TURN / 4 - (heading & 0x3F);
	int16_t speed = quarter_wave[heading] << 4;
	if (ram.sine_direction < 0)
		speed = -speed;
	return speed;
}

/* Sets the object's y and x speeds to walk in a direction (in 256ths of a turn) at the walking speed. */
void set_walk_speeds_from_direction(struct object *object, uint8_t heading)
{
	object->y_speed = walk_sine(heading);
	heading += TURN / 4;
	object->x_speed = walk_sine_from_table(walk_sines, heading);
}

/* The direction from the object to a point as deep as the other one and so many pixels away in x, in 256ths
   of a turn (0 is +x, 40 +y), from the arctangent of the shorter distance over the longer. */
static uint8_t direction_by_x_distance(struct object *object, struct object *other, int16_t x_distance)
{
	ram.direction_dx_sign = x_distance >> 8;
	ram.direction_dx = x_distance < 0 ? -x_distance : x_distance;
	int16_t y_distance = other->y - object->y;
	ram.direction_dy_sign = y_distance >> 8;
	ram.direction_dy = y_distance < 0 ? -y_distance : y_distance;
	int8_t shifts = 6;
	uint8_t angle;
	if (ram.direction_dx < ram.direction_dy)
	{
		while (ram.direction_dy_high != 0)
		{
			ram.direction_dy >>= 1;
			shifts--;
		}
		if (shifts != 0)
		{
			if (shifts >= 0)
			{
				do
				{
					ram.direction_dx = ram.direction_dx << 1;
					shifts--;
				} while (shifts != 0);
			}
			else
			{
				do
				{
					ram.direction_dx >>= 1;
					shifts++;
				} while (shifts != 0);
			}
		}
		angle = TURN / 4 - arctangents[konami_divx(ram.direction_dx, ram.direction_dy_low)];
	}
	else
	{
		while (ram.direction_dx_high != 0)
		{
			ram.direction_dx >>= 1;
			shifts--;
		}
		if (shifts != 0)
		{
			if (shifts >= 0)
			{
				do
				{
					ram.direction_dy = ram.direction_dy << 1;
					shifts--;
				} while (shifts != 0);
			}
			else
			{
				do
				{
					ram.direction_dy >>= 1;
					shifts++;
				} while (shifts != 0);
			}
		}
		angle = arctangents[konami_divx(ram.direction_dy, ram.direction_dx_low)];
	}
	if (ram.direction_dx_sign >= 0)
	{
		if (ram.direction_dy_sign < 0)
			angle = -angle;
		return angle;
	}
	angle += TURN / 2;
	if (ram.direction_dy_sign >= 0)
		angle = -angle;
	return angle;
}

/* The direction from the object to a point beside the other one, a signed number of pixels away from it
   in x. */
uint8_t direction_to_beside(struct object *object, struct object *other, int8_t x_offset)
{
	return direction_by_x_distance(object, other, x_offset + other->x - object->x);
}

/* The direction from the object to the other one, in 256ths of a turn (0 is +x, 40 +y), from the
   arctangent of the shorter distance over the longer. */
uint8_t direction_to(struct object *object, struct object *other)
{
	return direction_by_x_distance(object, other, other->x - object->x);
}
