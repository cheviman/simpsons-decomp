/**
 *    Name:        scenes/story_scenes.c
 *    Description: the stages' story scenes and events, the story actors' types
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Runs stage 1's closing story on the actor at 5640 */
void story_stage_1_end(void)
{
	struct object *ignored16 = OBJECT(0u), *object = NULL;

	object = OBJECT_NUMBER(32);
	ram.stage_kept_object = ADDRESS(OBJECT_NUMBER(32));
	OBJECT_NUMBER(32)->story_actor.script_number = 0x10u;
	story_actor_run(&object, &ignored16);
}

/* Stage 2's events while it plays: the actor at 5640 on its script */
void stage_2_events(void)
{
	uint8_t animation_flags = 0;
	struct object *actor = NULL, *child = NULL, *ignored16 = OBJECT(0u);

	actor = OBJECT_NUMBER(32);
	OBJECT_NUMBER(32)->story_actor.script_number = 0x14u;
	story_actor_run(&actor, &ignored16);
	child = OBJECT(actor->story_actor.child_actor_3);
	child->shadow_player = 1u;
	if ((int16_t)child->z < 0)
	{
		child->z = 0u;
		animation_flags = child->animation_flags | 0x80u;
		child->animation_flags = animation_flags;
		child = OBJECT(actor->story_actor.child_actor_1);
		child->z = 0u;
		child->animation_flags = animation_flags;
		child = OBJECT(actor->story_actor.child_actor_2);
		child->z = 0u;
		child->animation_flags = animation_flags;
	}
}

/* A story actor that takes its parent's kind and starts 40 higher than its own place */
void story_follower(struct object **p_object, struct object **p_operations)
{
	struct object *object = *p_object;
	uint16_t z = 0, new_z = 0;

	if (object->flags != 4u)
		story_actor_run(&object, p_operations);
	else
	{
		object->kind = OBJECT(object->parent)->kind;
		z = object->z;
		new_z = z + 0x40u;
		object->z = new_z;
		story_actor_run(&object, p_operations);
	}
	*p_object = object;
}

/* Runs stage 2's closing story on the actor at 5640 */
void story_stage_2_end(void)
{
	struct object *ignored16 = OBJECT(0u), *object = NULL;

	object = OBJECT_NUMBER(32);
	OBJECT_NUMBER(32)->story_actor.script_number = 0x2Cu;
	story_actor_run(&object, &ignored16);
}

/* Unused: a slot of the stories' bank that does nothing. */
void unused_story_vector_no_op_1(void)
{
}

/* Unused: a slot of the stories' bank that does nothing. */
void unused_story_vector_no_op_2(void)
{
}

/* Stage 3's forest events: the actor at 5640 on its script */
void stage_3_forest_events(void)
{
	struct object *ignored16 = OBJECT(0u), *object = NULL;

	object = OBJECT_NUMBER(32);
	OBJECT_NUMBER(32)->parameter = 0x1Cu;
	story_actor_run(&object, &ignored16);
}

/* The stage's event object at 5640 as a story actor on its script */
struct object *stage_event_actor(struct object *object)
{
	struct object *ignored16 = OBJECT(0u);

	ram.stage_kept_object = ADDRESS(object);
	object->parameter = 0x20u;
	story_actor_run(&object, &ignored16);
	return object;
}

/* A story actor noted in 1854 for the stories */
void story_noted_actor(struct object **p_actor, struct object **p_operations)
{
	ram.stage_kept_object_2 = ADDRESS(*p_actor);
	story_actor_run(p_actor, p_operations);
}

/* Stage 4's events: the actor at 5640 on its script */
void stage_4_events(void)
{
	struct object *ignored16 = OBJECT(0u), *object = NULL;

	object = OBJECT_NUMBER(32);
	OBJECT_NUMBER(32)->parameter = 0x30u;
	story_actor_run(&object, &ignored16);
}

/* Runs stage 4's closing story on the actor at 5640 */
void story_stage_4_end(void)
{
	struct object *ignored16 = OBJECT(0u), *object = NULL;

	object = OBJECT_NUMBER(32);
	ram.stage_kept_object_2 = ADDRESS(OBJECT_NUMBER(32));
	OBJECT_NUMBER(32)->story_actor.script_number = 0xCu;
	OBJECT_NUMBER(32)->story_actor.child_actor_2 = ram.stage_kept_object;
	story_actor_run(&object, &ignored16);
}

/* Does nothing: an object the stories keep in 1852 to refer to */
void story_marker(void)
{
}

/* A story actor of list 2 (type 07) */
void story_extra_actor(struct object **p_object, struct object **p_operations)
{
	story_actor_run(p_object, p_operations);
}

/* Stage 5's events: the actor at 5640, with Marge's partner object noted in 1852 */
void stage_5_events(void)
{
	struct object *ignored16 = OBJECT(0u), *object = NULL;

	ram.stage_kept_object = ADDRESS(OBJECT_NUMBER(1));
	object = OBJECT_NUMBER(32);
	story_actor_run(&object, &ignored16);
}

/* Stage 1's events: the actor at 5640 on its script */
void stage_1_events(void)
{
	struct object *ignored16 = OBJECT(0u), *object = NULL;

	object = OBJECT_NUMBER(32);
	OBJECT_NUMBER(32)->parameter = 0x38u;
	story_actor_run(&object, &ignored16);
}

/* Unused: runs the stage's events object (list 3's) as a story actor on script 24, noting it in 1854. */
void unused_events_actor_24(void)
{
	struct object *ignored16 = OBJECT(0u), *object = NULL;

	object = OBJECT_NUMBER(32);
	ram.stage_kept_object_2 = ADDRESS(OBJECT_NUMBER(32));
	OBJECT_NUMBER(32)->parameter = 0x24u;
	story_actor_run(&object, &ignored16);
}

/* A story actor of list 2 (type 14) */
void story_extra_actor_2(struct object **p_object, struct object **p_operations)
{
	story_actor_run(p_object, p_operations);
}

/* A story actor of list 2 (type 15) */
void story_extra_actor_3(struct object **p_object, struct object **p_operations)
{
	story_actor_run(p_object, p_operations);
}

/* Runs stage 5's closing story on the actor at 5640 */
void story_stage_5_end(void)
{
	struct object *ignored16 = OBJECT(0u), *object = NULL;

	object = OBJECT_NUMBER(32);
	ram.stage_kept_object_2 = ADDRESS(OBJECT_NUMBER(32));
	OBJECT_NUMBER(32)->story_actor.script_number = 0x24u;
	story_actor_run(&object, &ignored16);
}

/* Stage 7's events: the actor at 5640 on stage 4's script */
void stage_7_events(void)
{
	struct object *ignored16 = OBJECT(0u), *object = NULL;

	object = OBJECT_NUMBER(32);
	OBJECT_NUMBER(32)->parameter = 0x30u;
	story_actor_run(&object, &ignored16);
}

/* Runs stage 7's closing story on the actor at 5640 */
void story_stage_7_end(void)
{
	struct object *ignored16 = OBJECT(0u), *object = NULL;

	object = OBJECT_NUMBER(32);
	ram.stage_kept_object = ADDRESS(OBJECT_NUMBER(32));
	OBJECT_NUMBER(32)->story_actor.script_number = 0x34u;
	story_actor_run(&object, &ignored16);
}

/* Stage 6's events: the actor at 5640 on its script */
void stage_6_events(void)
{
	struct object *ignored16 = OBJECT(0u), *object = NULL;

	object = OBJECT_NUMBER(32);
	OBJECT_NUMBER(32)->parameter = 0x4Cu;
	story_actor_run(&object, &ignored16);
}

/* Unused: runs the stage's events object (list 3's) as a story actor on script 50. */
void unused_events_actor_50(void)
{
	struct object *ignored16 = OBJECT(0u), *object = NULL;

	object = OBJECT_NUMBER(32);
	OBJECT_NUMBER(32)->parameter = 0x50u;
	story_actor_run(&object, &ignored16);
}

/* Stage 3's cemetery events: the actor at 5640 on its script */
void stage_3_cemetery_events(void)
{
	struct object *ignored16 = OBJECT(0u), *object = NULL;

	object = OBJECT_NUMBER(32);
	OBJECT_NUMBER(32)->parameter = 0x54u;
	story_actor_run(&object, &ignored16);
}

/* Runs stage 3's closing story on the actor at 5640 */
void story_stage_3_end(void)
{
	struct object *ignored16 = OBJECT(0u), *object = NULL;

	object = OBJECT_NUMBER(32);
	OBJECT_NUMBER(32)->story_actor.script_number = 0x58u;
	story_actor_run(&object, &ignored16);
}

/* Stage 8's events: the actor at 5640 on its script */
void stage_8_events(void)
{
	uint8_t wait = 0;
	struct object *ignored16 = OBJECT(0u), *object = NULL;
	uint8_t noted_wait = 0;

	object = OBJECT_NUMBER(32);
	OBJECT_NUMBER(32)->story_actor.script_number = 0x5Cu;
	noted_wait = ram.stage_8_events_wait;
	wait = noted_wait;
	if (noted_wait == 0u)
	{
		story_actor_run(&object, &ignored16);
		return;
	}
	OBJECT(ram.stage_kept_object)->behaviour = (OBJECT(ram.stage_kept_object)->behaviour & 0xFFu) | ((wait - 1u & 0xFFu) << 8u);
	ram.stage_8_events_wait = 0u;
	story_actor_run(&object, &ignored16);
}

/* Runs the story after Mr. Burns' robot, the players' second sprites lined up by the object in 1852 */
void story_stage_8_end(void)
{
	uint32_t none_left = 0;
	uint8_t flags = 0, noted_x_high = 0, noted_x_low = 0, speed_high = 0, speed_low = 0;
	struct object *actor = NULL, *ignored16 = OBJECT(0u), *noted_actor = NULL, *player = NULL;
	struct object *saved_actor = NULL;
	uint8_t flags_2 = 0;
	uint16_t noted_x = 0, kind_offset = 0, partner_x = 0, noted_y = 0, partner_y = 0;

	actor = OBJECT_NUMBER(32);
	OBJECT_NUMBER(32)->story_actor.acceleration_x = 0;
	noted_actor = OBJECT(ram.stage_kept_object);
	noted_x = noted_actor->x;
	noted_x_high = (uint8_t)(noted_x >> 8);
	noted_x_low = (uint8_t)noted_x;
	if ((int16_t)(((uint32_t)noted_x_high << 8) | noted_x_low) < 0xAF)
	{
		speed_high = 0xFEu;
		speed_low = 0u;
		actor->story_actor.acceleration_x = ((uint32_t)speed_high << 8) | speed_low;
		actor->story_actor.acceleration_y = -0x100;
	}
	else if ((int16_t)(((uint32_t)noted_x_high << 8) | noted_x_low) > 0xB1)
	{
		speed_high = 2u;
		speed_low = 0u;
		actor->story_actor.acceleration_x = ((uint32_t)speed_high << 8) | speed_low;
		actor->story_actor.acceleration_y = -0x100;
	}
	saved_actor = actor;
	player = story_first_player();
	do
	{
		flags_2 = player->flags;
		flags = flags_2;
		if (flags_2 != 0u)
		{
			player->flags = flags | 0x40u;
			kind_offset = (int8_t)((((((uint32_t)player->kind << 1) << 1) << 1) << 1) << 1);
			noted_actor = OBJECT(ram.stage_kept_object);
			partner_x = kind_offset + noted_actor->x;
			AFTER(player, 1)->x = partner_x;
			noted_y = noted_actor->y;
			partner_y = noted_y + 0x10u;
			AFTER(player, 1)->y = partner_y;
		}
		story_next_player(&player, &none_left);
	} while (none_left == 0u);
	actor = saved_actor;
	actor->story_actor.script_number = 0x60u;
	story_actor_run(&actor, &ignored16);
}

/* Runs the story before Mr. Burns' robot, each player's second sprite put at its character's place on
   the screen */
void story_burns_robot_entrance(void)
{
	uint32_t none_left = 0;
	uint8_t camera_x_high = 0, camera_x_low = 0, flags = 0, speed_high = 0, speed_low = 0;
	struct object *actor = NULL, *ignored16 = OBJECT(0u), *player = NULL;
	struct object *saved_actor = NULL;
	uint8_t flags_2 = 0;
	uint16_t camera_x_now = 0, kind_offset = 0, offset_place_x = 0, partner_x = 0, partner_y = 0;

	actor = OBJECT_NUMBER(32);
	OBJECT_NUMBER(32)->story_actor.script_number = 0x64u;
	OBJECT_NUMBER(32)->story_actor.acceleration_x = 0;
	camera_x_now = ram.camera_x;
	camera_x_high = (uint8_t)(camera_x_now >> 8);
	camera_x_low = (uint8_t)camera_x_now;
	if ((int16_t)(((uint32_t)camera_x_high << 8) | camera_x_low) < 0x33C)
	{
		speed_high = 2u;
		speed_low = 0u;
		actor->story_actor.acceleration_x = ((uint32_t)speed_high << 8) | speed_low;
	}
	else if ((int16_t)(((uint32_t)camera_x_high << 8) | camera_x_low) > 0x33E)
	{
		speed_high = 0xFEu;
		speed_low = 0u;
		actor->story_actor.acceleration_x = ((uint32_t)speed_high << 8) | speed_low;
	}
	saved_actor = actor;
	player = story_first_player();
	do
	{
		flags_2 = player->flags;
		flags = flags_2;
		if (flags_2 != 0u)
		{
			player->flags = flags | 0x40u;
			kind_offset = (int8_t)((((((uint32_t)player->kind << 1) << 1) << 1) << 1) << 1);
			offset_place_x = kind_offset + 0x3EDu;
			partner_x = offset_place_x - ram.camera_x;
			AFTER(player, 1)->x = partner_x;
			partner_y = 0xB0u + ram.camera_y;
			AFTER(player, 1)->y = partner_y;
		}
		story_next_player(&player, &none_left);
	} while (none_left == 0u);
	actor = saved_actor;
	actor->story_actor.acceleration_y = 0x100;
	story_actor_run(&actor, &ignored16);
}

/* Copies the scene's 8 bytes of settings to 1840-1847 and clears the stories' flags */
void scene_load_story_settings(void)
{
	uint16_t copy_to = 0, count = 0, settings = 0;

	settings = story_scene_settings_ADDRESS + (int8_t)((((uint32_t)ram.scene << 1) << 1) << 1);
	copy_to = ADDRESS(&ram.bonus_2_state_and_timer);
	count = 8u;
	while (count != 0u)
	{
		mem_write8(copy_to, mem_read8(settings));
		settings++;
		copy_to++;
		count--;
	}
	ram.players_stop_request = 0u;
	ram.players_all_idle = 0u;
	ram.unused_stage_flag = 0u;
	ram.player_balloons_off = 0u;
}
