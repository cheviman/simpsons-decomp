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

/* A scripted scene: puts the given record of scene_placements and hands back its object. */
struct object *scene_put_placement(struct object *default_object, uint8_t record_number)
{
	uint16_t placement_x = 0;
	int16_t z = 0;
	struct object *object = NULL;
	const struct placement *placement_record = NULL;

	placement_record = &scene_placements[record_number];
	object = OBJECT(placement_record->object);
	if (ADDRESS(object) == 0xFFFFu)
		object = default_object;
	object->flags = OBJECT_SHOWN;
	object->kind = placement_record->kind;
	object->animation = placement_record->animation | ANIMATION_RESTART;
	placement_x = placement_record->x;
	if (placement_x != 0xFFFFu)
		object->x = placement_x;
	object->y = 0x80;
	z = placement_record->z;
	if (z != -1)
		object->z = z;
	return object;
}

/* A scripted scene: covers a player's place with blank tiles (the given record of absent_player_blanks). */
void blank_absent_player(uint8_t player, uint8_t blank_2)
{
	uint8_t colour = 0, tile = 0;
	uint16_t place = 0;
	const uint8_t *blank = NULL;

	ram.blank_player = player;
	blank = absent_player_blanks[blank_2 & 0x7Fu];
	ram.blank_width = *blank;
	ram.blank_rows_left = blank[1];
	colour = blank[3];
	tile = blank[2];
	place = data_word(blank + ram.blank_player * 2 + 4);
	do
	{
		ram.blank_columns_left = ram.blank_width;
		do
		{
			put_tile_colour(place, colour);
			put_tile(place, tile);
			place++;
		} while (--ram.blank_columns_left != 0u);
		place += (int8_t)(0x40u - ram.blank_width);
	} while (--ram.blank_rows_left != 0u);
}
