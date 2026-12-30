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

/* Sets the object's y and x speeds from a direction (in 256ths of a turn, 40 a quarter: 0 is +x, 40 +y)
   and a speed: the speed times the sine and the cosine, over 16. */
void set_speeds_from_direction(struct object *object, uint8_t walk_direction, uint8_t walk_speed)
{
	int16_t heading = 0;
	const uint8_t *quarter_wave = NULL;

	scaled_sine(&quarter_wave, walk_direction, walk_speed, &heading);
	object->y_speed = heading;
	object->x_speed = scaled_sine_from_table(quarter_wave, walk_direction + 0x40u, walk_speed);
}

/* The sine of a direction (sines) times a factor, over 16, signed. */
void scaled_sine(const uint8_t **p_quarter_wave, uint8_t walk_direction, uint8_t walk_speed, int16_t *p_heading)
{
	*p_quarter_wave = sines;
	*p_heading = scaled_sine_from_table(*p_quarter_wave, walk_direction, walk_speed);
}

/* The sine of a direction times a factor, over 16, signed, from the quarter-wave table given. */
int16_t scaled_sine_from_table(const uint8_t *quarter_wave, uint8_t direction, uint8_t walk_speed)
{
	int16_t heading = 0;
	uint8_t sine = 0, sine_2 = 0;

	ram.sine_direction = direction;
	direction &= 0x7Fu;
	if ((direction & 0x40u) != 0u)
		direction = 0x40u - (direction & 0x3Fu);
	sine = quarter_wave[direction];
	if (walk_speed != 0u)
	{
		sine_2 = (sine * walk_speed) >> 8;
		walk_speed = sine * walk_speed;
		sine = sine_2;
	}
	heading = ((sine << 8) | walk_speed) >> 4;
	if (ram.sine_direction < 0)
		heading = -heading;
	return heading;
}

/* Gives the signed sine of a direction at walking speed, from the walk_sines quarter wave (1.25 pixels a
   frame at a quarter turn). */
void walk_sine(uint8_t sine, const uint8_t **p_quarter_wave, int16_t *p_sine)
{
	*p_quarter_wave = walk_sines;
	*p_sine = walk_sine_from_table(*p_quarter_wave, sine);
}

/* The sine of a direction from the quarter-wave table given, times 16, signed. */
int16_t walk_sine_from_table(const uint8_t *quarter_wave, uint8_t heading)
{
	int16_t speed = 0;

	ram.sine_direction = heading;
	heading &= 0x7Fu;
	if ((heading & 0x40u) != 0u)
		heading = 0x40u - (heading & 0x3Fu);
	speed = quarter_wave[heading] << 4;
	if (ram.sine_direction < 0)
		speed = -speed;
	return speed;
}

/* Sets the object's y and x speeds to walk in a direction (in 256ths of a turn) at the walking speed. */
void set_walk_speeds_from_direction(struct object *object, uint8_t heading)
{
	int16_t speed = 0;
	const uint8_t *quarter_wave = NULL;

	walk_sine(heading, &quarter_wave, &speed);
	object->y_speed = speed;
	heading += 0x40u;
	object->x_speed = walk_sine_from_table(quarter_wave, heading);
}

/* The direction from the object to a point beside the other one, a signed number of pixels away from it
   in x. */
uint8_t direction_to_beside(struct object *object, struct object *other, int8_t x_offset)
{
	uint8_t angle = 0;
	int8_t shifts = 0;
	int16_t difference = 0, y_difference = 0;
	uint16_t beside_x = 0;

	beside_x = x_offset + other->x;
	difference = beside_x - object->x;
	ram.direction_dx_sign = difference >> 8;
	ram.direction_dx = difference < 0 ? -difference : difference;
	y_difference = other->y - object->y;
	ram.direction_dy_sign = y_difference >> 8;
	ram.direction_dy = y_difference < 0 ? -y_difference : y_difference;
	if (ram.direction_dx < ram.direction_dy)
	{
		shifts = 6;
		while (ram.direction_dy_high != 0u)
		{
			ram.direction_dy >>= 1;
			shifts--;
		}
		if (shifts != 0u)
		{
			if (shifts >= 0)
			{
				do
				{
					ram.direction_dx = ram.direction_dx << 1;
					shifts--;
				} while (shifts != 0u);
			}
			else
			{
				do
				{
					ram.direction_dx >>= 1;
					shifts++;
				} while (shifts != 0u);
			}
		}
		angle = 0x40u - arctangents[konami_divx(ram.direction_dx, ram.direction_dy_low)];
	}
	else
	{
		shifts = 6;
		while (ram.direction_dx_high != 0u)
		{
			ram.direction_dx >>= 1;
			shifts--;
		}
		if (shifts != 0u)
		{
			if (shifts >= 0)
			{
				do
				{
					ram.direction_dy = ram.direction_dy << 1;
					shifts--;
				} while (shifts != 0u);
			}
			else
			{
				do
				{
					ram.direction_dy >>= 1;
					shifts++;
				} while (shifts != 0u);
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
	angle += 0x80u;
	if (ram.direction_dy_sign >= 0)
		angle = -angle;
	return angle;
}

/* The direction from the object to the other one, in 256ths of a turn (0 is +x, 40 +y), from the
   arctangent of the shorter distance over the longer. */
uint8_t direction_to(struct object *object, struct object *other)
{
	uint8_t angle = 0;
	int8_t shifts = 0;
	int16_t x_difference = 0, y_difference = 0;

	x_difference = other->x - object->x;
	ram.direction_dx_sign = x_difference >> 8;
	ram.direction_dx = x_difference < 0 ? -x_difference : x_difference;
	y_difference = other->y - object->y;
	ram.direction_dy_sign = y_difference >> 8;
	ram.direction_dy = y_difference < 0 ? -y_difference : y_difference;
	if (ram.direction_dx < ram.direction_dy)
	{
		shifts = 6;
		while (ram.direction_dy_high != 0u)
		{
			ram.direction_dy >>= 1;
			shifts--;
		}
		if (shifts != 0u)
		{
			if (shifts >= 0)
			{
				do
				{
					ram.direction_dx = ram.direction_dx << 1;
					shifts--;
				} while (shifts != 0u);
			}
			else
			{
				do
				{
					ram.direction_dx >>= 1;
					shifts++;
				} while (shifts != 0u);
			}
		}
		angle = 0x40u - arctangents[konami_divx(ram.direction_dx, ram.direction_dy_low)];
	}
	else
	{
		shifts = 6;
		while (ram.direction_dx_high != 0u)
		{
			ram.direction_dx >>= 1;
			shifts--;
		}
		if (shifts != 0u)
		{
			if (shifts >= 0)
			{
				do
				{
					ram.direction_dy = ram.direction_dy << 1;
					shifts--;
				} while (shifts != 0u);
			}
			else
			{
				do
				{
					ram.direction_dy >>= 1;
					shifts++;
				} while (shifts != 0u);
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
	angle += 0x80u;
	if (ram.direction_dy_sign >= 0)
		angle = -angle;
	return angle;
}
