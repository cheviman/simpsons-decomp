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

/* Clears the 33 objects, giving each the place of its 8 sprites (2000 + 80 each). */
void clear_objects(void)
{
	struct object *object = NULL;
	uint16_t sprite_place = 0;

	object = OBJECT_NUMBER(0);
	sprite_place = 0x2000u;
	do
	{
		ram.cleared_words_left = 0x30u;
		fill_words(ADDRESS(object), 0u, 0x30u);
		ram.cleared_words_left = 0u;
		object->sprites = sprite_place;
		object = AFTER(object, 1);
		sprite_place += 0x80u;
	} while (object != OBJECT_NUMBER(33));
}

/* Clears the 8 objects of list 0, the enemies (4F80), all but the ones lending their sprites, keeping
   their sprite slots. */
void clear_enemy_objects(void)
{
	struct object *object_place = NULL;
	struct sprite_entry *saved_sprites = NULL;
	uint8_t objects_left = 0;

	object_place = OBJECT_NUMBER(14);
	ram.cleared_objects_left = 8u;
	do
	{
		if (object_place->flags != 1u)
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
		objects_left = ram.cleared_objects_left;
		ram.cleared_objects_left = objects_left - 1u;
	} while (objects_left != 1u);
}

/* Clears the 10 objects of list 1 (5280), all but the ones lending their sprites, keeping their sprite
   slots. */
void clear_list_1_objects(void)
{
	struct object *object_place = NULL;
	struct sprite_entry *saved_sprites = NULL;
	uint8_t objects_left = 0;

	object_place = OBJECT_NUMBER(22);
	ram.cleared_objects_left = 0xAu;
	do
	{
		if (object_place->flags != 1u)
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
		objects_left = ram.cleared_objects_left;
		ram.cleared_objects_left = objects_left - 1u;
	} while (objects_left != 1u);
}
