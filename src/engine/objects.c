/**
 *    Name:        engine/objects.c
 *    Description: clearing the objects' slots, all of them or a list's
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Clears all 33 objects, giving each its own place for its 8 sprites. */
void clear_objects(void)
{
	struct object *object = NULL;
	uint16_t sprite_place = 0;

	sprite_place = MEMORY_SPRITES;
	for (object = OBJECT_NUMBER(0); object != OBJECT_NUMBER(33); object = AFTER(object, 1))
	{
		ram.cleared_words_left = 0x30u;
		fill_words(ADDRESS(object), 0u, 0x30u);
		ram.cleared_words_left = 0u;
		object->sprites = sprite_place;
		sprite_place += OBJECT_SPRITES;
	}
}

/* Clears the 8 enemy objects, all but the ones lending their sprites, keeping their sprite slots. */
void clear_enemy_objects(void)
{
	struct object *object_place = NULL;
	struct sprite_entry *saved_sprites = NULL;

	object_place = OBJECT_NUMBER(14);
	for (ram.cleared_objects_left = 8u; ram.cleared_objects_left != 0u; ram.cleared_objects_left--)
	{
		if (object_place->flags != OBJECT_LENDS_SPRITES)
		{
			ram.cleared_object_words_left = 0x30u;
			saved_sprites = SPRITE_ENTRY(object_place->sprites);
			fill_words(ADDRESS(object_place), 0u, 0x30u);
			ram.cleared_object_words_left = 0u;
			object_place->sprites = ADDRESS(saved_sprites);
			object_place = AFTER(object_place, 1);
		}
		else
			object_place = AFTER(object_place, 1);
	}
}

/* Clears the 10 scenery, thing and animal objects, all but the ones lending their sprites, keeping their
   sprite slots. */
void clear_list_1_objects(void)
{
	struct object *object_place = NULL;
	struct sprite_entry *saved_sprites = NULL;

	object_place = OBJECT_NUMBER(22);
	for (ram.cleared_objects_left = 0xAu; ram.cleared_objects_left != 0u; ram.cleared_objects_left--)
	{
		if (object_place->flags != OBJECT_LENDS_SPRITES)
		{
			ram.cleared_object_words_left = 0x30u;
			saved_sprites = SPRITE_ENTRY(object_place->sprites);
			fill_words(ADDRESS(object_place), 0u, 0x30u);
			ram.cleared_object_words_left = 0u;
			object_place->sprites = ADDRESS(saved_sprites);
			object_place = AFTER(object_place, 1);
		}
		else
			object_place = AFTER(object_place, 1);
	}
}
