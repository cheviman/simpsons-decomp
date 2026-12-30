/**
 *    Name:        objects/stage_4_figures.c
 *    Description: the figures of stages 4 and 5: kinds 87, 9E, 8E (5280 types 1D, 22, 20), 8C, 8A (4F80 22, 21)
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Sets the woman in an apron up, shown. */
void walking_woman_in_apron_setup(struct object *object)
{
	vector_object_setup(object, walking_woman_in_apron_object_setup);
	object->flags = OBJECT_SHOWN;
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_OWN_COLOUR | OBJECT_PRIORITY_2 | 9u;
	object->state++;
}

/* Waits for the scroll to bring the figure on, then waits 32 frames more. */
void walking_woman_in_apron_wait(struct object *object)
{
	if (object->x < 0x120u)
	{
		object->timer = 0x20u;
		object->state++;
	}
}

/* Counts down, then moves the figure toward the front for 16 frames. */
void walking_woman_in_apron_step_out(struct object *object)
{
	if (--object->timer == 0u)
	{
		object->y_speed = -0x100;
		object->timer = 0x10u;
		object->state++;
	}
}

/* Counts down, then stops the woman in an apron and plays her next animation. */
void walking_woman_in_apron_stop(struct object *object)
{
	if (--object->timer == 0u)
	{
		object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_1;
		object->y_speed = 0;
		object->animation = ANIMATION_RESTART | 1u;
		object->state++;
	}
}

/* When that animation ends, walks the figure right and toward the front for 64 frames. */
void walking_woman_in_apron_walk_off(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
	{
		object->x_speed = 0x100;
		object->y_speed = -0x100;
		object->timer = 0x40u;
		object->animation = ANIMATION_RESTART;
		object->state++;
	}
}

/* Counts down, then sends the figure right at a run. */
void walking_woman_in_apron_run_off(struct object *object)
{
	if (--object->timer != 0u)
	{
		walking_woman_in_apron_running();
		return;
	}
	object->x_speed = 0x200;
	object->y_speed = 0;
	object->state++;
	walking_woman_in_apron_running();
}

/* The figure running off: nothing to do until it leaves the screen. */
void walking_woman_in_apron_running(void)
{
}

/* Sets Moe up a little above the ground, walking left for 72 frames. */
void moe_setup(struct object *object)
{
	vector_object_setup(object, moe_object_setup);
	object->flags = OBJECT_SHOWN;
	object->z = 0x10;
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_1;
	object->x_speed = -0x100;
	object->timer = 0x48u;
	object->state++;
	face_movement(object);
}

/* Counts Moe's walk down, then stops him, hides his parent object and plays his next animation. */
void moe_stop(struct object *object)
{
	struct object *parent = NULL;

	if (--object->timer == 0u)
	{
		object->x_speed = 0;
		object->moe.stopped = 1u;
		parent = OBJECT(object->parent);
		parent->flags = OBJECT_HIDDEN;
		parent->animation_flags = ANIMATION_DRAW_NOW;
		object->animation = ANIMATION_RESTART | 2u;
		object->state++;
	}
}

/* When that animation ends, plays Moe's next one. */
void moe_wait_pose(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
	{
		object->animation = ANIMATION_RESTART | 3u;
		object->state++;
	}
}

/* Waits for the scroll to reach 568 pixels, then plays Moe's next animation. */
void moe_wait_for_scroll(struct object *object)
{
	if (ram.camera_x >= 0x238u)
	{
		object->animation = ANIMATION_RESTART | 4u;
		object->state++;
	}
}

/* When that animation ends, shows its parent again and walks the figure right. */
void moe_show_parent(struct object *object)
{
	struct object *parent = NULL;

	if ((object->animation_flags & ANIMATION_ENDED) == 0u)
		return;
	parent = OBJECT(object->parent);
	parent->flags = OBJECT_SHOWN;
	parent->animation_flags = ANIMATION_DRAW_NOW;
	object->animation = ANIMATION_RESTART | 1u;
	object->x_speed = 0x100;
	object->state++;
	face_movement(object);
}

/* Walks Moe right up to x 256 and stops him; once the scroll reaches 832 pixels, he stands and waits to
   leave. */
void moe_walk_right(struct object *object)
{
	if (object->x >= 0x100u)
	{
		object->x_speed = 0;
		object->animation = ANIMATION_RESTART;
		object->state++;
	}
	if (ram.camera_x >= 0x340u)
	{
		object->x_speed = 0;
		object->animation = ANIMATION_RESTART;
		object->timer = 0x80u;
		object->state = MOE_LEAVE;
	}
}

/* When its animation ends, walks the figure one way at random for 32 frames. */
void moe_wander(struct object *object)
{
	if ((object->animation_flags & ANIMATION_ENDED) == 0u)
		return;
	object->animation = ANIMATION_RESTART | 1u;
	object->timer = 0x20u;
	object->x_speed = 0x100;
	if ((ram.random_number & 0x80u) != 0u)
		object->x_speed = -object->x_speed;
	object->state++;
	face_movement(object);
}

/* Keeps Moe pacing between x 224 and 256 until the scroll reaches 832 pixels, then makes him stand and
   wait. */
void moe_pace(struct object *object)
{
	uint16_t moe_x = 0;

	if (ram.camera_x >= 0x340u)
	{
		object->x_speed = 0;
		object->animation = ANIMATION_RESTART;
		object->timer = 0x80u;
		object->state++;
		return;
	}
	if (--object->timer == 0u)
	{
		object->x_speed = 0;
		object->animation = ANIMATION_RESTART;
		object->state--;
		return;
	}
	moe_x = object->x;
	if (moe_x < 0xE0u)
	{
		object->x_speed = 0x100;
		return;
	}
	if (moe_x >= 0x100u)
		object->x_speed = -0x100;
}

/* Counts the wait down, then walks the figure off to the left. */
void moe_leave(struct object *object)
{
	if (--object->timer != 0u)
		return;
	object->animation = ANIMATION_RESTART | 1u;
	object->x_speed = -0x100;
	object->state++;
	face_movement(object);
}

/* Frees the figure's slot when it reaches the screen's left edge. */
void moe_remove_at_edge(struct object *object)
{
	if (X_BETWEEN(object->x, PAST_LEFT(0x40), PAST_LEFT(0x10)))
		object->flags = OBJECT_FREE;
}

/* Sets the belly dancer watching up in its pose from belly_dancer_poses; the one with parameter 0 waits
   for the cue, the others just stand. */
void belly_dancer_watcher_setup(struct object *object)
{
	const struct pose *look = NULL;

	vector_object_setup(object, belly_dancer_watcher_object_setup);
	object->flags = OBJECT_SHOWN;
	look = &belly_dancer_poses[object->parameter];
	object->attributes = look->flags;
	object->animation = look->animation;
	if (object->parameter != 0u)
	{
		object->state++;
		belly_dancer_watcher_stand();
		return;
	}
	object->state = BELLY_DANCER_WATCHER_WAIT_SIGNAL;
}

/* The figure standing: nothing to do. */
void belly_dancer_watcher_stand(void)
{
}

/* When the rising scenery cue is set, sets the pose animation of the four players and makes the belly
   dancer hittable. */
void belly_dancer_watcher_wait_signal(struct object *object)
{
	if (ram.rising_scenery_cue != 0u)
	{
		OBJECT_NUMBER(0)->player.pose_animation = 0x9Fu;
		OBJECT_NUMBER(2)->player.pose_animation = 0x9Fu;
		OBJECT_NUMBER(4)->player.pose_animation = 0x9Fu;
		OBJECT_NUMBER(6)->player.pose_animation = 0x9Fu;
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
		object->state++;
	}
}

/* When the figure is hit, makes it unhittable and leaves it standing. */
void belly_dancer_watcher_wait_hit(struct object *object)
{
	if ((object->flags & OBJECT_WAS_HIT) != 0u)
	{
		object->flags = OBJECT_SHOWN;
		object->state = BELLY_DANCER_WATCHER_STAND;
	}
}

/* Unused: does nothing. */
void unused_belly_dancer_watcher_no_op(void)
{
}

/* Runs the step of Barney leaving as a bystander: turning away, walking off, then walking. */
void barney_bystander_leave(struct object *object)
{
	switch (object->action & 0x7Fu)
	{
	case BARNEY_BYSTANDER_TURN_AWAY:
		barney_bystander_turn_away(object);
		return;
	case BARNEY_BYSTANDER_WALK_OFF:
		barney_bystander_walk_off(object);
		return;
	case BARNEY_BYSTANDER_WALKING:
		barney_bystander_walking();
		return;
	}
}

/* Stops the bystander and plays its turning animation. */
void barney_bystander_turn_away(struct object *object)
{
	object->x_speed = 0;
	object->y_speed = 0;
	object->animation = ANIMATION_RESTART | 0x10u;
	object->action++;
}

/* Runs the step of bystander Barney when hit: he reels and walks off. */
void barney_bystander_hurt(struct object *object)
{
	switch (object->action & 0x7Fu)
	{
	case BARNEY_BYSTANDER_REEL:
		barney_bystander_reel(object);
		return;
	case BARNEY_BYSTANDER_WALK_OFF:
		barney_bystander_walk_off(object);
		return;
	case BARNEY_BYSTANDER_WALKING:
		barney_bystander_walking();
		return;
	}
}

/* Stops the hit bystander with the hit sound and its hurt animation. */
void barney_bystander_reel(struct object *object)
{
	vector_queue_sound(SOUND_HIT);
	object->x_speed = 0;
	object->y_speed = 0;
	object->animation = ANIMATION_RESTART | 9u;
	object->action++;
}

/* When its animation ends, walks the bystander off to the left. */
void barney_bystander_walk_off(struct object *object)
{
	if ((object->animation_flags & ANIMATION_ENDED) == 0u)
		return;
	object->x_speed = -0x180;
	object->animation = ANIMATION_RESTART | 1u;
	object->action++;
	face_movement(object);
}

/* The bystander walking off: nothing to do until it leaves the screen. */
void barney_bystander_walking(void)
{
}

/* Sets the bystander up facing left, out of the enemy count. */
void barney_bystander_setup(struct object *object)
{
	vector_object_setup(object, barney_bystander_object_setup);
	object->attributes = OBJECT_FACES_LEFT;
	object->enemy_class = -1;
	object->entrance_pending = 0xFFu;
	object->state++;
}

/* Every 128 frames shows Barney's next pose from barney_animations; when the scroll reaches 624 pixels
   he leaves. */
void barney_bystander_pose(struct object *object)
{
	if ((ram.frame_count & 0x7Fu) == 0u)
	{
		object->barney_bystander.pose++;
		object->animation = barney_animations[object->barney_bystander.pose & 3u];
	}
	if (ram.camera_x >= 0x270u)
	{
		object->flags = OBJECT_SHOWN;
		object->state = BARNEY_BYSTANDER_LEAVE;
		object->action = 0u;
	}
}

/* Runs the step of the woman in green carrier when hit or once her goon is set down: she runs off. */
void woman_in_green_carrier_hurt(struct object *object)
{
	switch (object->action & 0x7Fu)
	{
	case WOMAN_IN_GREEN_CARRIER_RUN_OFF:
		woman_in_green_carrier_run_off(object);
		return;
	case WOMAN_IN_GREEN_CARRIER_RUNNING:
		woman_in_green_carrier_running();
		return;
	}
}

/* Sends the carrier running off to the right. */
void woman_in_green_carrier_run_off(struct object *object)
{
	object->animation = ANIMATION_RESTART | 2u;
	object->x_speed = 0x200;
	object->action++;
	face_movement(object);
}

/* The carrier running off: nothing to do until it leaves the screen. */
void woman_in_green_carrier_running(void)
{
}

/* Sets the carrier up out of the enemy count, coming in from the right. */
void woman_in_green_carrier_setup(struct object *object)
{
	vector_object_setup(object, woman_in_green_carrier_object_setup);
	object->enemy_class--;
	object->x_speed = -0x200;
	object->state++;
}

/* Puts in the goon she carries and walks in with it; with no free slot she runs off. */
void woman_in_green_carrier_pick_up(struct object *object)
{
	uint32_t slot_found = 0;
	struct object *child = NULL;

	vector_spawn_child(object, &child, &slot_found, woman_in_green_carrier_pick_up_child);
	if (slot_found == 0u)
	{
		object->state = OBJECT_BEATEN;
		object->action = 0u;
		return;
	}
	object->woman_in_green_carrier.carried_goon = ADDRESS(child);
	object->timer = 0x40u;
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	object->x_speed = -0x100;
	object->animation = ANIMATION_RESTART | 1u;
	object->state++;
	face_movement(object);
}

/* Keeps the goon on the carrier's back while it walks in; when its walk is over it stops; if the goon is
   hit the carrier lets it go. */
void woman_in_green_carrier_carry(struct object *object)
{
	struct object *carried_goon = NULL;

	carried_goon = OBJECT(object->woman_in_green_carrier.carried_goon);
	if ((carried_goon->state & 0x80u) != 0u)
	{
		object->state = WOMAN_IN_GREEN_CARRIER_DONE;
		return;
	}
	carried_goon = OBJECT(object->woman_in_green_carrier.carried_goon);
	carried_goon->animation_flags |= ANIMATION_DRAW_NOW;
	carried_goon->x = object->x;
	carried_goon->y = object->y - 4u;
	carried_goon->z = object->z + 0x40u;
	if (--object->timer == 0u)
	{
		object->timer = 0x10u;
		object->x_speed = 0;
		object->y_speed = 0;
		object->state++;
	}
}

/* Plays the carrier setting the goon down and lets the goon fight (its step 2). */
void woman_in_green_carrier_set_down(struct object *object)
{
	struct object *carried_goon = NULL;

	object->animation = ANIMATION_RESTART | 4u;
	carried_goon = OBJECT(object->woman_in_green_carrier.carried_goon);
	carried_goon->state = 2u;
	object->state++;
}

/* When that animation ends, plays the carrier's next one. */
void woman_in_green_carrier_straighten(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
	{
		object->animation = ANIMATION_RESTART | 3u;
		object->state++;
	}
}

/* When that animation ends, sends the carrier off (step FE). */
void woman_in_green_carrier_done(struct object *object)
{
	if ((object->animation_flags & ANIMATION_ENDED) == 0u)
		return;
	object->flags = OBJECT_SHOWN;
	object->state = OBJECT_BEATEN;
	object->action = 0u;
}
