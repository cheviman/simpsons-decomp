/**
 *    Name:        stages/stage_events.c
 *    Description: the stage events: holding the scroll, the waves of enemies
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Puts in one helper object, or two from difficulty 3, then waits for the wave of enemies to be cleared. */
void cleared_wave_start(struct object *object)
{
	uint32_t slot_found = 0;
	struct object *child = NULL;

	object->x = 0xE0u;
	vector_spawn_child(object, &child, &slot_found, cleared_wave_child_1);
	if (slot_found)
		child->behaviour = ADDRESS(object);
	if (ram.difficulty < 3u)
	{
		object->state++;
		cleared_wave_wait(object);
		return;
	}
	vector_spawn_child(object, &child, &slot_found, cleared_wave_child_2);
	if (slot_found)
		child->behaviour = ADDRESS(object);
	object->state++;
	cleared_wave_wait(object);
}

/* Holds the scroll until no enemy is left, then moves to the stage's next part, plays the stage 7 music
   and puts in two goons. */
void cleared_wave_wait(struct object *object)
{
	struct object *ignored_object_2 = NULL;
	uint32_t slot_found = 0;

	if (ram.enemies_present != 0u)
	{
		ram.camera_x_held--;
		return;
	}
	ram.stage_part = 2u;
	vector_queue_sound(SONG_STAGE_7);
	object->flags = OBJECT_FREE;
	vector_spawn_child(object, &ignored_object_2, &slot_found, cleared_wave_child_3);
	vector_spawn_child(object, &ignored_object_2, &slot_found, cleared_wave_child_4);
}

/* Starts holding the scroll. */
void scroll_lock_start(struct object *object)
{
	object->state++;
	scroll_lock(object);
}

/* Holds the scroll while there are more enemies than its count, then goes away. */
void scroll_lock(struct object *object)
{
	if (object->scroll_lock.enemies_left < ram.enemies_present)
	{
		ram.camera_x_held--;
		return;
	}
	object->flags = OBJECT_FREE;
}

/* Takes its spawn list and its counts by its spawn's state: the enemies left for the next wave (by the
   players) and for its end. */
void enemy_waves_start(struct object *object)
{
	uint8_t wave = 0;

	wave = object->enemy_waves.next_wave_enemies;
	object->enemy_waves.end_enemies = enemy_waves_end_enemies[wave];
	object->enemy_waves.spawns = enemy_wave_spawn_lists[wave];
	object->enemy_waves.next_wave_enemies = enemy_waves_next_wave_enemies[wave * 4 + ((ram.player_count - 1u) & 3u)];
	object->state++;
}

/* Puts in the spawns of the current wave for which enough players are present. */
void enemy_waves_spawn(struct object *object)
{
	uint32_t slot_found = 0;
	uint8_t enemy_z = 0;
	const struct timed_spawn *spawn = NULL;
	struct object *enemy = NULL;

	spawn = LIST_OF(FAT_GOONS_DATA, struct timed_spawn, object->enemy_waves.spawns);
	if (spawn->time == 0xFFu)
	{
		object->state = ENEMY_WAVES_END;
		return;
	}
	while (spawn->time == object->enemy_waves.wave)
	{
		if (spawn->players < ram.stage_player_count)
		{
			vector_find_free_slot_by_flags(spawn->flags, &enemy, &slot_found);
			if (slot_found)
			{
				enemy->parameter = spawn->state;
				enemy->type = spawn->type;
				enemy->x = spawn->x << 3;
				enemy->y = (spawn->y << 3) + ram.camera_y;
				enemy_z = spawn->z;
				enemy->z = enemy_z;
				enemy->floor_z = enemy_z;
			}
		}
		spawn++;
		object->enemy_waves.spawns += 8u;
	}
	object->state++;
}

/* Waits until the enemies are down to the wave's count, then goes on to the next wave. */
void enemy_waves_next(struct object *object)
{
	if (ram.enemies_present <= object->enemy_waves.next_wave_enemies)
	{
		object->enemy_waves.wave++;
		object->state--;
	}
}

/* Once the list has ended, waits until the enemies are down to its last count and goes away. */
void enemy_waves_end(struct object *object)
{
	if (ram.enemies_present <= object->enemy_waves.end_enemies)
		object->flags = OBJECT_FREE;
}
