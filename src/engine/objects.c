/**
 *    Name:        engine/objects.c
 *    Description: clearing the objects' slots, all of them or a list's
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Clears the 33 objects, giving each its 8 sprites' place in the sprite RAM (2000 + 80 each). */
void clear_objects(uint16_t *p_object_place, uint16_t *p_sprite_place)
{
	uint8_t blank_high = 0, blank_low = 0;
	uint16_t sprite_place = 0;
	struct object *object_place = NULL;
	uint8_t words_left = 0;
	struct word_variable *cleared_word = NULL;

	object_place = OBJECT_NUMBER(0);
	sprite_place = 0x2000u;
	do
	{
		ram.cleared_words_left = 0x30u;
		blank_low = 0u;
		blank_high = 0u;
		do
		{
			cleared_word = WORD_VARIABLE(ADDRESS(object_place));
			object_place = OBJECT(ADDRESS(cleared_word) + 2u);
			cleared_word->value = blank_high << 8;
			words_left = ram.cleared_words_left;
			ram.cleared_words_left = words_left - 1u;
		} while (words_left != 1u);
		AFTER(object_place, -1)->sprites = sprite_place;
		sprite_place += 0x80u;
	} while (ADDRESS(object_place) != 0x56A0u);
	*p_object_place = ADDRESS(object_place);
	*p_sprite_place = sprite_place;
}

/* Clears the 8 objects of list 0, the enemies (4F80), all but the ones lending their sprites, keeping
   their sprite slots. */
void clear_enemy_objects(void)
{
	uint8_t blank_high = 0, blank_low = 0;
	struct object *object_place = NULL;
	struct sprite_entry *saved_sprites = NULL;
	uint8_t words_left = 0, objects_left = 0;
	struct word_variable *cleared_word = NULL;

	object_place = OBJECT_NUMBER(14);
	ram.cleared_objects_left = 8u;
	do
	{
		if (object_place->flags != 1u)
		{
			ram.cleared_object_words_left = 0x30u;
			saved_sprites = SPRITE_ENTRY(object_place->sprites);
			blank_low = 0u;
			blank_high = 0u;
			do
			{
				cleared_word = WORD_VARIABLE(ADDRESS(object_place));
				object_place = OBJECT(ADDRESS(cleared_word) + 2u);
				cleared_word->value = blank_high << 8;
				words_left = ram.cleared_object_words_left;
				ram.cleared_object_words_left = words_left - 1u;
			} while (words_left != 1u);
			AFTER(object_place, -1)->sprites = ADDRESS(saved_sprites);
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
	uint8_t blank_high = 0, blank_low = 0;
	struct object *object_place = NULL;
	struct sprite_entry *saved_sprites = NULL;
	uint8_t words_left = 0, objects_left = 0;
	struct word_variable *cleared_word = NULL;

	object_place = OBJECT_NUMBER(22);
	ram.cleared_objects_left = 0xAu;
	do
	{
		if (object_place->flags != 1u)
		{
			ram.cleared_object_words_left = 0x30u;
			saved_sprites = SPRITE_ENTRY(object_place->sprites);
			blank_low = 0u;
			blank_high = 0u;
			do
			{
				cleared_word = WORD_VARIABLE(ADDRESS(object_place));
				object_place = OBJECT(ADDRESS(cleared_word) + 2u);
				cleared_word->value = blank_high << 8;
				words_left = ram.cleared_object_words_left;
				ram.cleared_object_words_left = words_left - 1u;
			} while (words_left != 1u);
			AFTER(object_place, -1)->sprites = ADDRESS(saved_sprites);
		}
		else
			object_place = AFTER(object_place, 1);
		objects_left = ram.cleared_objects_left;
		ram.cleared_objects_left = objects_left - 1u;
	} while (objects_left != 1u);
}
