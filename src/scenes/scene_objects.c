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
	const struct placement *placement_record = &scene_placements[record_number];
	struct object *object = placement_object_of(placement_record);

	if (placement_record->object == 0xFFFF)
		object = default_object;
	object->flags = OBJECT_SHOWN;
	return take_placement(object, placement_record, 128);
}

/* A scripted scene: covers a player's place with blank tiles (the given record of absent_player_blanks). */
void blank_absent_player(uint8_t player, uint8_t blank_2)
{
	ram.blank_player = player;
	const uint8_t *blank = absent_player_blanks[blank_2 & 0x7F];
	ram.blank_width = *blank;
	ram.blank_rows_left = blank[1];
	uint8_t colour = blank[3];
	uint8_t tile = blank[2];
	uint16_t place = data_word(blank + ram.blank_player * 2 + 4);
	do
	{
		ram.blank_columns_left = ram.blank_width;
		do
		{
			draw_tile(place, tile, colour);
			place++;
		} while (--ram.blank_columns_left != 0);
		place += LAYER_COLUMNS - ram.blank_width;
	} while (--ram.blank_rows_left != 0);
}
