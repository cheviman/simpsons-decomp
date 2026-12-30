/**
 *    Name:        enemies/goon.c
 *    Description: the plain goon (enemy type 0, kind 80) of the fixed program
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* The plain goon's handler: runs its state (entering, thinking, attacking, its hit reactions, climbing),
   then takes any hit and leaves when it walks off the screen. */
void enemy_goon_run(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case ENEMY_GOON_ENTER:
		enemy_goon_enter(object);
		break;
	case ENEMY_THINK:
		enemy_think(object);
		break;
	case ENEMY_ATTACK:
		enemy_attack(object);
		break;
	case ENEMY_REACT:
		enemy_hit_reaction(object);
		break;
	case ENEMY_CLIMB:
		enemy_climb(object);
		break;
	}
	enemy_check_hit(object);
	enemy_remove_off_screen(object);
}

/* Sets the object up as a goon: its setup, facing left, with walk animations by direction, the nearest
   player as its target, the goon's behaviour, and a new target looked for every 16 frames. */
void enemy_goon_set_up(struct object *object)
{
	struct object *nearest_player = NULL;

	start_object_from_setup(object, goon_setup);
	object->attributes |= OBJECT_FACES_LEFT;
	object->enemy_class = ENEMY_CLASS_GOON;
	nearest_player = enemy_target_nearest_player(object);
	enemy_look_at_target(object, nearest_player);
	object->behaviour = data_place(goon_behaviour);
	object->retarget_time = 0x10u;
}

/* A goon's first frame: sets it up (with 1 life when its spawn gave it a starting state) and starts it
   thinking. */
void enemy_goon_enter(struct object *object)
{
	enemy_goon_set_up(object);
	if (object->parameter != 0u)
		object->vitality = 1u;
	object->parameter = 0u;
	object->state = ENEMY_THINK;
}

/* Turns the object into a plain goon: the goon's setup and behaviour, its old target's side given back,
   run from now on as a goon, thinking. */
void enemy_become_goon(struct object *object)
{
	struct object *target = NULL;

	start_object_from_setup(object, goon_setup);
	if (object->enemy_class >= 0)
	{
		target = OBJECT(object->target);
		enemy_leave_side_if_holding(object, target);
	}
	object->enemy_class = ENEMY_CLASS_GOON;
	object->behaviour = data_place(goon_behaviour);
	object->retarget_time = 0x10u;
	object->parameter = 0u;
	object->timer = 0u;
	object->type = 0;
	object->state = 2u;
}
