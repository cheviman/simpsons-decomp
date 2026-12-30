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

/* Puts an object of list 2 in a free slot, with the type and offset from the object that the record
   gives; NULL when there is no room. */
struct object *spawn_list_2_child(struct object *object, const struct child_object *child_object)
{
	struct object *child;

	if (!take_free_object(&child, 2))
		return NULL;
	child->type = child_object->list;
	place_child_object(object, child_object, child);
	return child;
}

/* At a stage's start: points the spawns at the scene's spawn list, puts in the spawns already due, and
   runs the four object lists once. */
void start_stage_objects(void)
{
	set_nearest_player_found(OBJECT_NUMBER(0));
	ram.enemies_present = 0;
	ram.spawn_next = *spawn_list_places[ram.scene];
	spawn_stage_objects();
	run_enemies();
	run_list_1_objects();
	run_child_objects();
	run_stage_event();
}

/* Sets a spawn's object up: its type, starting state, place (just off the right edge, or the left with bit
   7 of the spawn's flags), height and floor. */
static void spawn_set_up_object(struct object *spawned, const struct spawn *record)
{
	spawned->type = record->kind;
	spawned->state = 0;
	spawned->parameter = record->state;
	spawned->x = record->x - ram.camera_x + 64;
	if (record->flags & 0x80)
		spawned->x -= 352;
	spawned->x_fraction = 0;
	uint16_t height_on_screen = -(record->y << 3) + ram.camera_y;
	spawned->y = height_on_screen + 400;
	spawned->y_fraction = 0;
	uint8_t spawn_height = record->depth;
	spawned->z = spawn_height;
	spawned->z_fraction = 0;
	spawned->floor_z = spawn_height;
	spawned->carried = false;
	spawned->blocked = 0;
}

/* Puts in every spawn of the scene's list the camera has reached (its x within 336 pixels past the
   camera's, in the cemetery by the climb), unless the stage holds too many enemies: each in a free slot
   of its list, with its type, starting state, place (just off the right edge, or the left with bit 7 of
   its flags), height and floor; spawns above the stage's difficulty are skipped. */
void spawn_stage_objects(void)
{
	ram.enemy_walk_speed = enemy_speeds_by_rank[ram.rank] << 1;
	ram.stage_player_count = ram.player_count;
	if (!ram.in_cemetery)
	{
		if (check_enemy_limit())
			return;
	}
	for (;;)
	{
		const struct spawn *record = DATA_OF(SPAWNS_DATA, struct spawn, ram.spawn_next);

		if ((record->x >> 8) == 0xFF)
			break;
		if (!ram.in_cemetery)
		{
			uint16_t spawn_edge = ram.camera_x + 336;

			if (spawn_edge < record->x)
				break;
		}
		else
		{
			if (ram.cemetery_scroll < record->x)
				break;
			if (!(record->flags & 0xC))
			{
				if (check_enemy_limit())
				{
					ram.spawn_next += 8;
					continue;
				}
			}
		}
		if (ram.difficulty >= record->level)
		{
			struct object *spawned = take_free_object_for_spawn(record->flags);

			if (spawned != NULL)
				spawn_set_up_object(spawned, record);
		}
		ram.spawn_next += 8;
	}
}

/* Takes a free object in the list a spawn's flags name (bits 2-3). */
struct object *take_free_object_for_spawn(uint8_t spawn_flags)
{
	struct object *slot;

	if (!take_free_object(&slot, (spawn_flags & 0xC) >> 2))
		return NULL;
	return slot;
}

/* Takes the first free object of an object list (0 enemies, 1, 2 child objects, 3 the stage's event),
   cleared but for its sprites' place and hidden. False when the list is full. */
bool take_free_object(struct object **p_slot, uint8_t list_number)
{
	uint8_t slots_left = object_list_sizes[list_number];
	struct object *slot_object = OBJECT(object_lists[list_number]);
	bool slot_found;

	for (;;)
	{
		if (slot_object->flags != OBJECT_FREE)
		{
			slot_object = AFTER(slot_object, 1);
			slots_left--;
			if (slots_left != 0)
				continue;
			slot_found = false;
			break;
		}
		set_free_slot_sprites(sprites_of(slot_object));
		clear_object(slot_object);
		set_sprites(slot_object, free_slot_sprites());
		slot_object->flags = OBJECT_HIDDEN;
		slot_found = true;
		break;
	}
	*p_slot = slot_object;
	return slot_found;
}

/* Puts in a child object a record describes (child_object: its list, state and type) at an offset from
   the object. */
struct object *spawn_child_object(struct object *object, const struct child_object *record)
{
	struct object *child;

	if (!take_free_object(&child, record->list))
		return NULL;
	child->parameter = record->state;
	child->type = record->type;
	place_child_object(object, record, child);
	return child;
}

/* Places a new child object at the record's offset from its parent (the x offset mirrored, and the child
   turned, when the parent faces left), keeping the parent in it. */
void place_child_object(struct object *object, const struct child_object *record, struct object *child)
{
	set_parent(child, object);
	child->state = 0;
	ram.child_dx = record->dx;
	if (object->attributes & OBJECT_FACES_LEFT)
	{
		child->attributes |= OBJECT_FACES_LEFT;
		ram.child_dx = -ram.child_dx;
	}
	child->x = ram.child_dx + object->x;
	child->y = record->dy + object->y;
	child->z = record->dz + object->z;
	child->carried = false;
}

/* Works out how many enemies the stage holds at most (by the difficulty and the scene, in the cemetery
   by the players) and whether there are more; in most scenes holding the camera's x scroll
   while there are; with a hold flag set (one nothing writes), holds both scrolls instead. */
bool check_enemy_limit(void)
{
	if (ram.in_cemetery)
	{
		ram.enemies_allowed = cemetery_enemy_limits_by_players[ram.player_count];
		switch (ram.scene & 0x7F)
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
		case 10:
			return compare_enemy_limit(ram.enemies_allowed);
		}
	}
	if (ram.hold_both_scrolls)
	{
		ram.camera_x_held = 1;
		ram.camera_y_held = true;
		return false;
	}
	ram.enemies_allowed = enemy_limits_by_difficulty[ram.difficulty];
	ram.enemies_allowed += extra_enemies_by_scene[ram.scene];
	switch (ram.scene & 0x7F)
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
	case 10:
		return compare_enemy_limit(ram.enemies_allowed);
	}
	unreachable();
}

/* Holds the camera's x scroll while there are more enemies than the limit (true), lets it go
   otherwise. */
bool hold_scroll_over_enemy_limit(uint8_t enemy_limit)
{
	ram.camera_x_held = 0;
	uint8_t enemies = ram.enemies_present;
	if (enemy_limit < enemies)
		ram.camera_x_held--;
	return enemy_limit < enemies;
}

/* Whether there are more enemies than the limit, without touching the scroll. */
bool compare_enemy_limit(uint8_t enemy_limit)
{
	return enemy_limit < ram.enemies_present;
}
