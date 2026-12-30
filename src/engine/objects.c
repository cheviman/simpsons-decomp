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

/* Clears the 6 objects of list 2, keeping their sprite slots, except those lending their sprites. */
void clear_child_objects(void)
{
	struct object *object_place = OBJECT_NUMBER(8);

	for (ram.cleared_objects_left = 6; ram.cleared_objects_left != 0; ram.cleared_objects_left--)
	{
		if (object_place->flags != OBJECT_LENDS_SPRITES)
		{
			struct sprite_entry *saved_sprites = sprites_of(object_place);

			clear_object(object_place);
			ram.cleared_object_words_left = 0;
			set_sprites(object_place, saved_sprites);
		}
		object_place = AFTER(object_place, 1);
	}
}

/* Clears all 33 objects, giving each its own place for its 8 sprites. */
void clear_objects(void)
{
	uint16_t sprite_place = MEMORY_SPRITES;

	for (struct object *object = OBJECT_NUMBER(0); object != OBJECT_NUMBER(33); object = AFTER(object, 1))
	{
		ram.cleared_words_left = 48;
		clear_object(object);
		ram.cleared_words_left = 0;
		object->sprites = sprite_place;
		sprite_place += OBJECT_SPRITES;
	}
}

/* Clears so many objects in a row, all but the ones lending their sprites, keeping their sprite slots. */
static void clear_so_many_objects(struct object *object, uint8_t count)
{
	for (ram.cleared_objects_left = count; ram.cleared_objects_left != 0; ram.cleared_objects_left--)
	{
		if (object->flags != OBJECT_LENDS_SPRITES)
		{
			ram.cleared_object_words_left = 48;
			struct sprite_entry *saved_sprites = sprites_of(object);
			clear_object(object);
			ram.cleared_object_words_left = 0;
			set_sprites(object, saved_sprites);
		}
		object = AFTER(object, 1);
	}
}

/* Clears the 8 enemy objects, all but the ones lending their sprites, keeping their sprite slots. */
void clear_enemy_objects(void)
{
	clear_so_many_objects(OBJECT_NUMBER(14), 8);
}

/* Clears the 10 scenery, thing and animal objects, all but the ones lending their sprites, keeping their
   sprite slots. */
void clear_list_1_objects(void)
{
	clear_so_many_objects(OBJECT_NUMBER(22), 10);
}
