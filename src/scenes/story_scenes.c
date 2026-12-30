/**
 *    Name:        scenes/story_scenes.c
 *    Description: the stages' story scenes and events, the story actors' types
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Runs stage 1's closing story on the story's main actor. */
void story_stage_1_end(void)
{
	set_stage_kept_object(OBJECT_NUMBER(32));
	OBJECT_NUMBER(32)->story_actor.script_number = 16;
	story_actor_run(OBJECT_NUMBER(32));
}

/* Stage 2's events while it plays: runs the story actor on its script and keeps three of its child
   actors from sinking below the ground. */
void stage_2_events(void)
{
	struct object *actor = OBJECT_NUMBER(32);

	OBJECT_NUMBER(32)->story_actor.script_number = 20;
	story_actor_run(actor);
	struct object *child = child_actor_3_of(actor);
	child->shadow_player = 1;
	if (child->z < 0)
	{
		child->z = 0;
		uint8_t animation_flags = child->animation_flags | ANIMATION_DRAW_NOW;
		child->animation_flags = animation_flags;
		child = child_actor_1_of(actor);
		child->z = 0;
		child->animation_flags = animation_flags;
		child = child_actor_2_of(actor);
		child->z = 0;
		child->animation_flags = animation_flags;
	}
}

/* A story actor that takes its parent's kind and starts 40 higher than its own place */
void story_follower(struct object *object)
{
	if (object->flags == OBJECT_HIDDEN)
	{
		object->kind = parent_of(object)->kind;
		object->z += 64;
	}
	story_actor_run(object);
}

/* Runs stage 2's closing story on the story's main actor. */
void story_stage_2_end(void)
{
	OBJECT_NUMBER(32)->story_actor.script_number = 44;
	story_actor_run(OBJECT_NUMBER(32));
}

/* Unused: a slot of the stories' bank that does nothing. */
void unused_story_vector_no_op_1(void)
{
}

/* Unused: a slot of the stories' bank that does nothing. */
void unused_story_vector_no_op_2(void)
{
}

/* Stage 3's forest events: runs the story actor on its script. */
void stage_3_forest_events(void)
{
	OBJECT_NUMBER(32)->parameter = 28;
	story_actor_run(OBJECT_NUMBER(32));
}

/* Runs the stage's event object as a story actor on its script. */
void stage_event_actor(struct object *object)
{
	set_stage_kept_object(object);
	object->parameter = 32;
	story_actor_run(object);
}

/* Notes down an object for the stories and runs it as a story actor. */
void story_noted_actor(struct object *actor)
{
	set_stage_kept_object_2(actor);
	story_actor_run(actor);
}

/* Stage 4's events: runs the story actor on its script. */
void stage_4_events(void)
{
	OBJECT_NUMBER(32)->parameter = 48;
	story_actor_run(OBJECT_NUMBER(32));
}

/* Runs stage 4's closing story on the story's main actor. */
void story_stage_4_end(void)
{
	set_stage_kept_object_2(OBJECT_NUMBER(32));
	OBJECT_NUMBER(32)->story_actor.script_number = 12;
	set_child_actor_2(OBJECT_NUMBER(32), stage_kept_object());
	story_actor_run(OBJECT_NUMBER(32));
}

/* Does nothing: an object the stories keep noted to refer to. */
void story_marker(void)
{
}

/* An extra story actor: runs its script. */
void story_extra_actor(struct object *object)
{
	story_actor_run(object);
}

/* Stage 5's events: runs the story actor, with Marge's partner object noted for the stories. */
void stage_5_events(void)
{
	set_stage_kept_object(OBJECT_NUMBER(1));
	story_actor_run(OBJECT_NUMBER(32));
}

/* Stage 1's events: runs the story actor on its script. */
void stage_1_events(void)
{
	OBJECT_NUMBER(32)->parameter = 56;
	story_actor_run(OBJECT_NUMBER(32));
}

/* Unused: would run the stage's events object as a story actor on a story script, noting it for the
   stories. */
void unused_events_actor_24(void)
{
	set_stage_kept_object_2(OBJECT_NUMBER(32));
	OBJECT_NUMBER(32)->parameter = 36;
	story_actor_run(OBJECT_NUMBER(32));
}

/* A second kind of extra story actor: runs its script. */
void story_extra_actor_2(struct object *object)
{
	story_actor_run(object);
}

/* A third kind of extra story actor: runs its script. */
void story_extra_actor_3(struct object *object)
{
	story_actor_run(object);
}

/* Runs stage 5's closing story on the story's main actor. */
void story_stage_5_end(void)
{
	set_stage_kept_object_2(OBJECT_NUMBER(32));
	OBJECT_NUMBER(32)->story_actor.script_number = 36;
	story_actor_run(OBJECT_NUMBER(32));
}

/* Stage 7's events: runs the story actor on stage 4's script. */
void stage_7_events(void)
{
	OBJECT_NUMBER(32)->parameter = 48;
	story_actor_run(OBJECT_NUMBER(32));
}

/* Runs stage 7's closing story on the story's main actor. */
void story_stage_7_end(void)
{
	set_stage_kept_object(OBJECT_NUMBER(32));
	OBJECT_NUMBER(32)->story_actor.script_number = 52;
	story_actor_run(OBJECT_NUMBER(32));
}

/* Stage 6's events: runs the story actor on its script. */
void stage_6_events(void)
{
	OBJECT_NUMBER(32)->parameter = 76;
	story_actor_run(OBJECT_NUMBER(32));
}

/* Unused: runs the stage's events object (list 3's) as a story actor on script 50. */
void unused_events_actor_50(void)
{
	OBJECT_NUMBER(32)->parameter = 80;
	story_actor_run(OBJECT_NUMBER(32));
}

/* Stage 3's cemetery events: runs the story actor on its script. */
void stage_3_cemetery_events(void)
{
	OBJECT_NUMBER(32)->parameter = 84;
	story_actor_run(OBJECT_NUMBER(32));
}

/* Runs stage 3's closing story on the story's main actor. */
void story_stage_3_end(void)
{
	OBJECT_NUMBER(32)->story_actor.script_number = 88;
	story_actor_run(OBJECT_NUMBER(32));
}

/* Stage 8's events: runs the story actor on its script, first passing a pending wait on to the noted
   object. */
void stage_8_events(void)
{
	OBJECT_NUMBER(32)->story_actor.script_number = 92;
	uint8_t noted_wait = ram.stage_8_events_wait;
	if (noted_wait)
	{
		stage_kept_object()->boss_door.open = noted_wait - 1;
		ram.stage_8_events_wait = 0;
	}
	story_actor_run(OBJECT_NUMBER(32));
}

/* Runs the story after Mr. Burns' robot, with the players' second sprites lined up by the noted object. */
void story_stage_8_end(void)
{
	struct object *actor = OBJECT_NUMBER(32);

	OBJECT_NUMBER(32)->story_actor.acceleration_x = 0;
	int16_t noted_x = stage_kept_object()->x;
	if (noted_x < 175)
	{
		actor->story_actor.acceleration_x = -PIXELS(2);
		actor->story_actor.acceleration_y = -PIXELS(1);
	}
	else if (noted_x > 177)
	{
		actor->story_actor.acceleration_x = PIXELS(2);
		actor->story_actor.acceleration_y = -PIXELS(1);
	}
	struct object *player = story_first_player();
	do
	{
		uint8_t flags = player->flags;

		if (flags != OBJECT_FREE)
		{
			player->flags = flags | OBJECT_HITTABLE;
			uint16_t kind_offset = (int8_t)(player->kind << 5);
			struct object *noted_actor = stage_kept_object();
			AFTER(player, 1)->x = kind_offset + noted_actor->x;
			AFTER(player, 1)->y = noted_actor->y + 16;
		}
		player = story_next_player(player);
	} while (ram.story_players_left != 0);
	actor->story_actor.script_number = 96;
	story_actor_run(actor);
}

/* Runs the story before Mr. Burns' robot, each player's second sprite put at its character's place on
   the screen */
void story_burns_robot_entrance(void)
{
	struct object *actor = OBJECT_NUMBER(32);

	OBJECT_NUMBER(32)->story_actor.script_number = 100;
	OBJECT_NUMBER(32)->story_actor.acceleration_x = 0;
	int16_t camera_place = ram.camera_x;
	if (camera_place < 828)
		actor->story_actor.acceleration_x = PIXELS(2);
	else if (camera_place > 830)
		actor->story_actor.acceleration_x = -PIXELS(2);
	struct object *player = story_first_player();
	do
	{
		uint8_t flags = player->flags;

		if (flags != OBJECT_FREE)
		{
			player->flags = flags | OBJECT_HITTABLE;
			uint16_t kind_offset = (int8_t)(player->kind << 5);
			AFTER(player, 1)->x = kind_offset + 1005 - ram.camera_x;
			AFTER(player, 1)->y = 176 + ram.camera_y;
		}
		player = story_next_player(player);
	} while (ram.story_players_left != 0);
	actor->story_actor.acceleration_y = PIXELS(1);
	story_actor_run(actor);
}

/* Copies the scene's 8 bytes of story settings and clears the stories' flags. */
void scene_load_story_settings(void)
{
	put_bytes(ADDRESS(&ram.bonus_2_state_and_timer), &story_scene_settings[ram.scene * 8], 8);
	ram.players_stop_request = 0;
	ram.players_all_idle = 0;
	ram.unused_stage_flag = 0;
	ram.player_balloons_off = false;
}
