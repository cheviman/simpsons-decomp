/**
 *    Name:        scenes/scene_objects.c
 *    Description: the scripted scenes' placements and the blanked places of absent players
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* A scripted scene: puts the given record of object_12_placements and hands back its object. */
struct object *scene_put_placement(uint16_t default_object, uint8_t record_number)
{
	uint16_t place = 0, placement = 0, placement_x = 0, z = 0;
	struct object *object = NULL;
	uint16_t placement_offset = 0, placement_record = 0, kind = 0, x_at = 0;
	uint32_t kind_halfword = 0;

	placement_offset = record_number << 3;
	placement_record = object_12_placements_ADDRESS + placement_offset;
	place = placement_record + 2u;
	object = OBJECT(PLACEMENT(placement_record)->object);
	if (ADDRESS(object) == 0xFFFFu)
		object = OBJECT(default_object);
	object->flags = 0x80u;
	kind = PLACEMENT(place - 0x2u)->kind;
	kind_halfword = kind | 0x80u;
	object->kind = (uint8_t)(kind_halfword >> 8);
	object->animation = (uint8_t)kind_halfword;
	x_at = place + 2u;
	placement = x_at + 2u;
	placement_x = PLACEMENT(x_at - 0x4u)->x;
	if (placement_x != 0xFFFFu)
		object->x = placement_x;
	object->y = 0x80u;
	z = PLACEMENT(placement - 0x6u)->z;
	if (z != 0xFFFFu)
		object->z = z;
	return object;
}

/* A scripted scene: covers a player's place with blank tiles (the given record of absent_player_blanks). */
void blank_absent_player(uint16_t player_and_blank)
{
	uint8_t colour = 0, tile = 0;
	uint16_t place = 0;
	uint8_t columns_left = 0, rows_left = 0;
	uint16_t blank = 0, height_at = 0, tile_at = 0, colour_at = 0;

	ram.blank_player = player_and_blank >> 8;
	blank = absent_player_blanks[player_and_blank & 0x7Fu];
	ram.blank_width = PLAYER_BLANK(blank)->width;
	height_at = blank + 1u;
	ram.blank_rows_left = PLAYER_BLANK(height_at - 0x1u)->height;
	tile_at = height_at + 1u;
	colour_at = tile_at + 1u;
	colour = PLAYER_BLANK(colour_at - 0x3u)->colour;
	tile = PLAYER_BLANK(tile_at - 0x2u)->tile;
	place = PLAYER_BLANK(colour_at + (int8_t)(ram.blank_player << 1) - 0x3u)->marge_place;
	do
	{
		ram.blank_columns_left = ram.blank_width;
		do
		{
			put_tile_colour(place, colour);
			put_tile(place, tile);
			place++;
			columns_left = ram.blank_columns_left;
			ram.blank_columns_left = columns_left - 1u;
		} while (columns_left != 1u);
		place += (int8_t)(0x40u - ram.blank_width);
		rows_left = ram.blank_rows_left;
		ram.blank_rows_left = rows_left - 1u;
	} while (rows_left != 1u);
}
