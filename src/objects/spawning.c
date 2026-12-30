/**
 *    Name:        objects/spawning.c
 *    Description: the stage's spawns by the scroll, the free-slot search, child objects, the enemy limit
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* At a stage's start: points the spawns at the scene's spawn list, puts in the spawns already due, and
   runs the four object lists once. */
void start_stage_objects(void)
{
	ram.nearest_player_found = ADDRESS(OBJECT_NUMBER(0));
	ram.enemies_present = 0u;
	ram.window_bank = SPAWNS_DATA;
	ram.spawn_next = *spawn_list_places[ram.scene];
	spawn_stage_objects();
	run_enemies();
	run_list_1_objects();
	run_child_objects();
	run_stage_event();
}

/* Puts in every spawn of the scene's list the camera has reached (its x within 336 pixels past the
   camera's, in the cemetery by the climb), unless the stage holds too many enemies: each in a free slot
   of its list, with its type, starting state, place (just off the right edge, or the left with bit 7 of
   its flags), height and floor; spawns above the stage's difficulty are skipped. */
void spawn_stage_objects(void)
{
	const struct spawn *record = NULL;
	uint32_t slot_found = 0;
	uint8_t spawn_height = 0;
	struct object *spawned = NULL;
	uint16_t spawn_edge = 0, signed_steps = 0, height_pixels = 0, height_on_screen = 0;

	ram.enemy_walk_speed = enemy_speeds_by_rank[ram.rank] << 1;
	ram.stage_player_count = ram.player_count;
	if (ram.in_cemetery != 0u)
		ram.window_bank = SPAWNS_DATA;
	else
	{
		if (check_enemy_limit(0u))
			return;
		ram.window_bank = SPAWNS_DATA;
	}
	for (;;)
	{
		record = DATA_OF(SPAWNS_DATA, struct spawn, ram.spawn_next);
		if ((record->x >> 8) == 0xFFu)
			break;
		if (ram.in_cemetery == 0u)
		{
			spawn_edge = ram.camera_x + 0x150u;
			if (spawn_edge < record->x)
				break;
		}
		else
		{
			if (ram.cemetery_scroll < record->x)
				break;
			if ((record->flags & 0xCu) == 0u)
			{
				if (check_enemy_limit(0u))
				{
					ram.spawn_next += 8u;
					continue;
				}
			}
		}
		if (ram.difficulty < record->level)
		{
			ram.spawn_next += 8u;
			continue;
		}
		take_free_object_for_spawn(record->flags, &spawned, &slot_found);
		if (slot_found == 0u)
		{
			ram.spawn_next += 8u;
			continue;
		}
		spawned->type = record->kind;
		ACROSS16(spawned->state, 0) = 0u;
		spawned->parameter = record->state;
		spawned->x = record->x - ram.camera_x + 0x40u;
		if ((record->flags & 0x80u) != 0u)
			spawned->x -= 0x160u;
		spawned->x_fraction = 0u;
		signed_steps = record->y;
		height_pixels = signed_steps << 3;
		height_on_screen = -height_pixels + ram.camera_y;
		spawned->y = height_on_screen + 0x190u;
		spawned->y_fraction = 0u;
		spawn_height = record->depth;
		spawned->z = spawn_height;
		spawned->z_fraction = 0u;
		spawned->floor_z = spawn_height;
		spawned->carried = 0u;
		spawned->blocked = 0u;
		ram.spawn_next += 8u;
	}
}

/* Takes a free object in the list a spawn's flags name (bits 2-3). */
void take_free_object_for_spawn(uint8_t spawn_flags, struct object **p_slot, uint32_t *p_slot_found)
{
	uint32_t slot_found = 0;

	take_free_object(p_slot, (spawn_flags & 0xCu) >> 2, &slot_found);
	*p_slot_found = slot_found;
}

/* Finds the first free object of an object list (0 enemies, 1, 2 child objects, 3 the stage's event),
   clears it but for its sprites' place and marks it taken (carry set); carry clear when the list is
   full. */
void take_free_object(struct object **p_slot, uint8_t list_number, uint32_t *p_slot_found)
{
	uint32_t slot_found = 0;
	uint8_t slots_left = 0;
	struct object *slot_object = NULL;

	slots_left = object_list_sizes[list_number];
	slot_object = OBJECT(object_lists[list_number]);
	for (;;)
	{
		if (slot_object->flags != OBJECT_FREE)
		{
			slot_object = AFTER(slot_object, 1);
			slots_left--;
			if (slots_left != 0u)
				continue;
			slot_found = 0u;
			break;
		}
		ram.free_slot_sprites = slot_object->sprites;
		fill_words(ADDRESS(slot_object), 0u, 0x30u);
		slot_object->sprites = ram.free_slot_sprites;
		slot_object->flags = OBJECT_HIDDEN;
		slot_found = 1u;
		break;
	}
	*p_slot = slot_object;
	*p_slot_found = slot_found;
}

/* Puts in a child object a record describes (child_object: its list, state and type) at an offset from
   the object. */
void spawn_child_object(struct object *object, const struct child_object *record, struct object **p_child, uint32_t *p_slot_found)
{
	uint32_t slot_found = 0;
	struct object *child = NULL;

	take_free_object(&child, record->list, &slot_found);
	if (slot_found)
	{
		child->parameter = record->state;
		child->type = record->type;
		place_child_object(object, record, child, &slot_found);
	}
	*p_child = child;
	*p_slot_found = slot_found;
}

/* Places a new child object at the record's offset from its parent (the x offset mirrored, and the child
   turned, when the parent faces left), keeping the parent in it. */
void place_child_object(struct object *object, const struct child_object *record, struct object *child, uint32_t *p_slot_found)
{
	child->parent = ADDRESS(object);
	ACROSS16(child->state, 0) = 0u;
	ram.child_dx = record->dx;
	if ((object->attributes & OBJECT_FACES_LEFT) != 0u)
	{
		child->attributes |= OBJECT_FACES_LEFT;
		ram.child_dx = -ram.child_dx;
	}
	child->x = ram.child_dx + object->x;
	child->y = record->dy + object->y;
	child->z = record->dz + object->z;
	child->carried = 0u;
	*p_slot_found = 1u;
}

/* Works out how many enemies the stage holds at most (by the difficulty and the scene, in the cemetery
   by the players) and whether there are more (carry set); in most scenes holding the camera's x scroll
   while there are; with a hold flag set (one nothing writes), holds both scrolls instead. */
uint32_t check_enemy_limit(uint32_t too_many_enemies)
{
	if (ram.in_cemetery != 0u)
	{
		ram.enemies_allowed = cemetery_enemy_limits_by_players[ram.player_count];
		switch (ram.scene & 0x7Fu)
		{
		case SCENE_STAGE_1:
		case SCENE_STAGE_2:
		case SCENE_FOREST:
		case SCENE_STAGE_4:
		case SCENE_STAGE_5:
		case SCENE_STAGE_6:
		case SCENE_STAGE_7:
		case SCENE_STAGE_8:
			return hold_scroll_over_enemy_limit(ram.enemies_allowed);
		case 2:
		case SCENE_CEMETERY:
		case 7:
		case 0xA:
			return compare_enemy_limit(ram.enemies_allowed);
		}
	}
	if (ram.hold_both_scrolls != 0u)
	{
		ram.camera_x_held = 1u;
		ram.camera_y_held = 1u;
		return too_many_enemies;
	}
	ram.enemies_allowed = enemy_limits_by_difficulty[ram.difficulty];
	ram.enemies_allowed += extra_enemies_by_scene[ram.scene];
	switch (ram.scene & 0x7Fu)
	{
	case SCENE_STAGE_1:
	case SCENE_STAGE_2:
	case SCENE_FOREST:
	case SCENE_STAGE_4:
	case SCENE_STAGE_5:
	case SCENE_STAGE_6:
	case SCENE_STAGE_7:
	case SCENE_STAGE_8:
		return hold_scroll_over_enemy_limit(ram.enemies_allowed);
	case 2:
	case SCENE_CEMETERY:
	case 7:
	case 0xA:
		return compare_enemy_limit(ram.enemies_allowed);
	}
	unreachable();
}

/* Holds the camera's x scroll while there are more enemies than the limit (carry set), lets it go
   otherwise. */
uint32_t hold_scroll_over_enemy_limit(uint8_t enemy_limit)
{
	uint8_t enemies = 0;

	ram.camera_x_held = 0u;
	enemies = ram.enemies_present;
	if (enemy_limit < enemies)
		ram.camera_x_held--;
	return enemy_limit < enemies;
}

/* Whether there are more enemies than the limit (carry set), without touching the scroll. */
uint32_t compare_enemy_limit(uint8_t enemy_limit)
{
	return enemy_limit < ram.enemies_present;
}
