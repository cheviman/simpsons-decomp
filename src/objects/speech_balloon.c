/**
 *    Name:        objects/speech_balloon.c
 *    Description: a speech balloon that follows its speaker
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* A speech balloon: puts it above its speaker and goes along with it. */
void speech_balloon_start(struct object *object)
{
	struct object *speaker = NULL;

	object->flags = OBJECT_SHOWN;
	speaker = OBJECT(object->speech_balloon.speaker);
	object->x = speaker->x - 0x20u;
	object->y = speaker->y - 2u;
	object->z = speaker->z + 0x6Cu;
	object->state++;
	object->x_speed = speaker->x_speed;
	object->y_speed = speaker->y_speed;
}

/* A speech balloon: moves with its speaker until its time runs out, then disappears. */
void speech_balloon_follow(struct object *object)
{
	struct object *speaker = NULL;

	speaker = OBJECT(object->speech_balloon.speaker);
	if (--object->speech_balloon.time != 0u)
	{
		object->x_speed = speaker->x_speed;
		object->y_speed = speaker->y_speed;
		return;
	}
	object->flags = OBJECT_FREE;
}
