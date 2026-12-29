/**
 *    Name:        objects/speech_balloon.c
 *    Description: a speech balloon that follows its speaker
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* A speech balloon: puts it above its speaker and goes along with it. */
struct object *speech_balloon_start(struct object *object)
{
	struct object *speaker = NULL;
	uint8_t state = 0;
	uint16_t speaker_x = 0, speaker_y = 0, z = 0, x_speed = 0, y_speed = 0;
	struct object *speaker_2 = NULL;

	object->flags = 0x80u;
	speaker_2 = OBJECT(object->speech_balloon.speaker);
	speaker = speaker_2;
	speaker_x = speaker->x;
	object->x = speaker_x - 0x20u;
	speaker_y = speaker->y;
	object->y = speaker_y - 2u;
	z = speaker->z;
	object->z = z + 0x6Cu;
	state = object->state;
	object->state = state + 1u;
	x_speed = speaker->x_speed;
	object->x_speed = x_speed;
	y_speed = speaker->y_speed;
	object->y_speed = y_speed;
	return speaker;
}

/* A speech balloon: moves with its speaker until its time (field 28) runs out. */
struct object *speech_balloon_follow(struct object *object)
{
	struct object *speaker = NULL;
	uint8_t time = 0;
	uint16_t x_speed = 0, y_speed = 0;
	struct object *speaker_2 = NULL;

	speaker_2 = OBJECT(object->speech_balloon.speaker);
	speaker = speaker_2;
	time = object->speech_balloon.time;
	object->speech_balloon.time = time - 1u;
	if (time != 1u)
	{
		x_speed = speaker->x_speed;
		object->x_speed = x_speed;
		y_speed = speaker->y_speed;
		object->y_speed = y_speed;
		return speaker;
	}
	object->flags = 0u;
	return speaker;
}
