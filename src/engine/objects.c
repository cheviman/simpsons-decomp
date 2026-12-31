/**
 *    Name:        engine/objects.c
 *    Description: clearing the objects' slots, all of them or a list's
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    31-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Clears the 6 objects of list 2, keeping their sprite slots, except those lending their sprites. */
void clear_child_objects(void)
{
	struct object *object_place = &game.objects[8];

	for (uint8_t cleared_objects_left = 6; cleared_objects_left != 0; cleared_objects_left--)
	{
		if (object_place->flags != OBJECT_LENDS_SPRITES)
		{
			struct sprite_entry *saved_sprites = object_place->sprites;

			clear_object(object_place);
			object_place->sprites = saved_sprites;
		}
		object_place = object_place + 1;
	}
}

/* Clears all 33 objects, giving each its own place for its 8 sprites. */
void clear_objects(void)
{
	struct sprite_entry *sprites = &game.sprites[0];

	for (struct object *object = &game.objects[0]; object != game.objects + 33; object = object + 1)
	{
		clear_object(object);
		object->sprites = sprites;
		sprites = sprites + 8;
	}
}

/* Clears so many objects in a row, all but the ones lending their sprites, keeping their sprite slots. */
static void clear_so_many_objects(struct object *object, uint8_t count)
{
	for (uint8_t cleared_objects_left = count; cleared_objects_left != 0; cleared_objects_left--)
	{
		if (object->flags != OBJECT_LENDS_SPRITES)
		{
			struct sprite_entry *saved_sprites = object->sprites;

			clear_object(object);
			object->sprites = saved_sprites;
		}
		object = object + 1;
	}
}

/* Clears the 8 enemy objects, all but the ones lending their sprites, keeping their sprite slots. */
void clear_enemy_objects(void)
{
	clear_so_many_objects(&game.objects[14], 8);
}

/* Clears the 10 scenery, thing and animal objects, all but the ones lending their sprites, keeping their
   sprite slots. */
void clear_list_1_objects(void)
{
	clear_so_many_objects(&game.objects[22], 10);
}
