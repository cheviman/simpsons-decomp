/**
 *    Name:        objects/stage_4_figures.c
 *    Description: the figures of stages 4 and 5: kinds 87, 9E, 8E (5280 types 1D, 22, 20), 8C, 8A (4F80 22, 21)
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Sets the kind 87 figure up, shown. */
uint16_t walking_kind_87_setup(struct object *object)
{
	uint16_t setup = 0;
	uint8_t attributes = 0, state = 0;

	setup = walking_kind_87_object_setup_ADDRESS;
	vector_object_setup(object, setup);
	object->flags = 0x80u;
	attributes = object->attributes;
	object->attributes = (attributes & 0xCFu) | 0xA9u;
	state = object->state;
	object->state = state + 1u;
	return setup;
}

/* Waits for the scroll to bring the figure on, then waits 32 frames more. */
void walking_kind_87_wait(struct object *object)
{
	uint8_t state = 0;
	uint16_t screen_x = 0;

	screen_x = object->x;
	if (screen_x < 0x120u)
	{
		object->timer = 0x20u;
		state = object->state;
		object->state = state + 1u;
	}
}

/* Counts down, then moves the figure toward the front for 16 frames. */
void walking_kind_87_step_out(struct object *object)
{
	uint8_t timer = 0, state = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->y_speed = -0x100;
		object->timer = 0x10u;
		state = object->state;
		object->state = state + 1u;
	}
}

/* Counts down, then stops the figure and plays animation 81. */
void walking_kind_87_stop(struct object *object)
{
	uint8_t timer = 0, attributes = 0, state = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		attributes = object->attributes;
		object->attributes = (attributes & 0xCFu) | 0x10u;
		object->y_speed = 0;
		object->animation = 0x81u;
		state = object->state;
		object->state = state + 1u;
	}
}

/* When that animation ends, walks the figure right and toward the front for 64 frames. */
void walking_kind_87_walk_off(struct object *object)
{
	uint8_t animation_flags = 0, state = 0;

	animation_flags = object->animation_flags;
	if (animation_flags & 1u)
	{
		object->x_speed = 0x100;
		object->y_speed = -0x100;
		object->timer = 0x40u;
		object->animation = 0x80u;
		state = object->state;
		object->state = state + 1u;
	}
}

/* Counts down, then sends the figure right at a run. */
void walking_kind_87_run_off(struct object *object)
{
	uint8_t timer = 0, state = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
	{
		walking_kind_87_running();
		return;
	}
	object->x_speed = 0x200;
	object->y_speed = 0;
	state = object->state;
	object->state = state + 1u;
	walking_kind_87_running();
}

/* The figure running off: nothing to do until it leaves the screen. */
void walking_kind_87_running(void)
{
}

/* Sets the kind 9E figure up a little above the ground, walking left for 72 frames. */
uint16_t moe_setup(struct object *object)
{
	uint16_t setup = 0;
	uint8_t attributes = 0, state = 0;

	setup = moe_object_setup_ADDRESS;
	vector_object_setup(object, setup);
	object->flags = 0x80u;
	object->z = 0x10u;
	attributes = object->attributes;
	object->attributes = (attributes & 0xCFu) | 0x10u;
	object->x_speed = -0x100;
	object->timer = 0x48u;
	state = object->state;
	object->state = state + 1u;
	face_movement(object);
	return setup;
}

/* Counts the walk down, then stops the figure, hides its parent (field 40) and plays animation 82. */
uint16_t moe_stop(struct object *object, struct object *parent)
{
	uint8_t timer = 0, state = 0;
	struct object *parent_2 = NULL;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->x_speed = 0;
		object->moe.stopped = 1u;
		parent_2 = OBJECT(object->parent);
		parent = parent_2;
		parent->flags = 4u;
		parent->animation_flags = 0x80u;
		object->animation = 0x82u;
		state = object->state;
		object->state = state + 1u;
	}
	return ADDRESS(parent);
}

/* When that animation ends, plays animation 83. */
void moe_wait_pose(struct object *object)
{
	uint8_t animation_flags = 0, state = 0;

	animation_flags = object->animation_flags;
	if (animation_flags & 1u)
	{
		object->animation = 0x83u;
		state = object->state;
		object->state = state + 1u;
	}
}

/* Waits for the scroll to reach 0238, then plays animation 84. */
void moe_wait_for_scroll(struct object *object)
{
	uint8_t state = 0;
	uint16_t camera_position = 0;

	camera_position = ram.camera_x;
	if (camera_position >= 0x238u)
	{
		object->animation = 0x84u;
		state = object->state;
		object->state = state + 1u;
	}
}

/* When that animation ends, shows its parent again and walks the figure right. */
uint16_t moe_show_parent(struct object *object, uint16_t states)
{
	struct object *parent = NULL;
	uint8_t animation_flags = 0, state = 0;
	struct object *parent_2 = NULL;

	animation_flags = object->animation_flags;
	if ((animation_flags & 1u) == 0u)
		return states;
	parent_2 = OBJECT(object->parent);
	parent = parent_2;
	parent->flags = 0x80u;
	parent->animation_flags = 0x80u;
	object->animation = 0x81u;
	object->x_speed = 0x100;
	state = object->state;
	object->state = state + 1u;
	face_movement(object);
	return ADDRESS(parent);
}

/* Walks the figure right up to x 0100 and stops it; once the scroll reaches 0340, it stands and waits to
   leave. */
void moe_walk_right(struct object *object)
{
	uint8_t state = 0;
	uint16_t screen_x = 0, camera_position = 0;

	screen_x = object->x;
	if (screen_x >= 0x100u)
	{
		object->x_speed = 0;
		object->animation = 0x80u;
		state = object->state;
		object->state = state + 1u;
	}
	camera_position = ram.camera_x;
	if (camera_position >= 0x340u)
	{
		object->x_speed = 0;
		object->animation = 0x80u;
		object->timer = 0x80u;
		object->state = 8u;
	}
}

/* When its animation ends, walks the figure one way at random for 32 frames. */
void moe_wander(struct object *object)
{
	uint8_t animation_flags = 0, state = 0;
	uint16_t x_speed = 0;

	animation_flags = object->animation_flags;
	if ((animation_flags & 1u) == 0u)
		return;
	object->animation = 0x81u;
	object->timer = 0x20u;
	object->x_speed = 0x100;
	if ((int8_t)ram.random_number < 0)
	{
		x_speed = object->x_speed;
		object->x_speed = 0u - x_speed;
	}
	state = object->state;
	object->state = state + 1u;
	face_movement(object);
}

/* Keeps the figure pacing between x 00E0 and 0100 until the scroll reaches 0340, then makes it stand and
   wait. */
void moe_pace(struct object *object)
{
	uint8_t x_high = 0, x_low = 0;
	uint8_t timer = 0, state = 0, state_2 = 0;
	uint16_t camera_position = 0, screen_x = 0;

	camera_position = ram.camera_x;
	if (camera_position < 0x340u)
	{
		timer = object->timer;
		object->timer = timer - 1u;
		if (timer == 1u)
		{
			object->x_speed = 0;
			object->animation = 0x80u;
			state = object->state;
			object->state = state - 1u;
			return;
		}
		screen_x = object->x;
		x_low = (uint8_t)screen_x;
		x_high = (uint8_t)(screen_x >> 8);
		if ((uint16_t)(((uint32_t)x_high << 8) | (x_low & 0xFFu)) < 0xE0u)
		{
			object->x_speed = 0x100;
			return;
		}
		if ((uint16_t)(((uint32_t)x_high << 8) | (x_low & 0xFFu)) >= 0x100u)
			object->x_speed = -0x100;
		return;
	}
	object->x_speed = 0;
	object->animation = 0x80u;
	object->timer = 0x80u;
	state_2 = object->state;
	object->state = state_2 + 1u;
}

/* Counts the wait down, then walks the figure off to the left. */
void moe_leave(struct object *object)
{
	uint8_t timer = 0, state = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
		return;
	object->animation = 0x81u;
	object->x_speed = -0x100;
	state = object->state;
	object->state = state + 1u;
	face_movement(object);
}

/* Frees the figure's slot when it reaches the screen's left edge. */
void moe_remove_at_edge(struct object *object)
{
	uint16_t screen_x = 0;

	screen_x = object->x;
	if (X_BETWEEN(screen_x, PAST_LEFT(0x40), PAST_LEFT(0x10)))
		object->flags = 0u;
}

/* Sets the kind 8E figure up in its pose from belly_dancer_poses; state 0 waits for work RAM 187F, the
   others just stand. */
uint16_t belly_dancer_watcher_setup(struct object *object)
{
	uint16_t look = 0, setup = 0;
	uint8_t parameter = 0, parameter_2 = 0, state = 0;
	uint16_t flags = 0;

	setup = belly_dancer_watcher_object_setup_ADDRESS;
	vector_object_setup(object, setup);
	object->flags = 0x80u;
	parameter = object->parameter;
	look = belly_dancer_poses_ADDRESS + (int8_t)((uint32_t)parameter << 1);
	flags = (((uint32_t)POSE(look)->flags << 8u) | POSE(look)->animation);
	object->attributes = flags >> 8;
	object->animation = flags;
	parameter_2 = object->parameter;
	if (parameter_2 != 0u)
	{
		state = object->state;
		object->state = state + 1u;
		belly_dancer_watcher_stand();
		return look;
	}
	object->state = 2u;
	return look;
}

/* The figure standing: nothing to do. */
void belly_dancer_watcher_stand(void)
{
}

/* When work RAM 187F is set, sets field 44 of the four players' objects to 9F and makes the figure
   hittable. */
void belly_dancer_watcher_wait_signal(struct object *object)
{
	uint8_t watch_signal = 0, state = 0;

	watch_signal = io_read8(rising_scenery_cue);
	if (watch_signal != 0u)
	{
		OBJECT_NUMBER(0)->player.pose_animation = 0x9Fu;
		OBJECT_NUMBER(2)->player.pose_animation = 0x9Fu;
		OBJECT_NUMBER(4)->player.pose_animation = 0x9Fu;
		OBJECT_NUMBER(6)->player.pose_animation = 0x9Fu;
		object->flags = 0xC0u;
		state = object->state;
		object->state = state + 1u;
	}
}

/* When the figure is hit, makes it unhittable and leaves it standing. */
void belly_dancer_watcher_wait_hit(struct object *object)
{
	if ((object->flags & 0x20u) != 0u)
	{
		object->flags = 0x80u;
		object->state = 1u;
	}
}

/* Unused: does nothing. */
void unused_kind_8e_watcher_no_op(void)
{
}

/* The bystander leaving (step FD), by field 28. */
void barney_bystander_leave(struct object *object)
{
	uint8_t action = 0;

	for (;;)
	{
		action = object->action;
		switch ((int8_t)(uint8_t)((uint32_t)action << 1))
		{
		case 0:
			barney_bystander_turn_away(object);
			return;
		case 2:
		case 8:
			barney_bystander_walk_off(object);
			return;
		case 4:
		case 10:
			barney_bystander_walking();
			return;
		case 6:
			break;
		case -10:
			continue;
		case -8:
		case -6:
			barney_bystander_hurt(object);
			return;
		case -4:
			barney_bystander_setup(object);
			return;
		case -2:
			barney_bystander_pose(object);
			return;
		}
		break;
	}
	barney_bystander_reel(object);
}

/* Stops the bystander and plays its turning animation. */
void barney_bystander_turn_away(struct object *object)
{
	uint8_t action = 0;

	object->x_speed = 0;
	object->y_speed = 0;
	object->animation = 0x90u;
	action = object->action;
	object->action = action + 1u;
}

/* The bystander when hit (steps FE, FF), by field 28: it reels and walks off. */
void barney_bystander_hurt(struct object *object)
{
	uint8_t action = 0;

	for (;;)
	{
		action = object->action;
		switch ((int8_t)(uint8_t)((uint32_t)action << 1))
		{
		case 0:
			break;
		case -4:
		case 2:
			barney_bystander_walk_off(object);
			return;
		case -2:
		case 4:
			barney_bystander_walking();
			return;
		case -16:
			barney_bystander_leave(object);
			return;
		case -14:
		case -12:
			continue;
		case -10:
			barney_bystander_setup(object);
			return;
		case -8:
			barney_bystander_pose(object);
			return;
		case -6:
			barney_bystander_turn_away(object);
			return;
		}
		break;
	}
	barney_bystander_reel(object);
}

/* Stops the hit bystander with the hit sound and its hurt animation. */
void barney_bystander_reel(struct object *object)
{
	uint16_t command = 0;
	uint8_t action = 0;

	command = 0x6300u;
	vector_queue_sound(command);
	object->x_speed = 0;
	object->y_speed = 0;
	object->animation = 0x89u;
	action = object->action;
	object->action = action + 1u;
}

/* When its animation ends, walks the bystander off to the left. */
void barney_bystander_walk_off(struct object *object)
{
	uint8_t animation_flags = 0, action = 0;

	animation_flags = object->animation_flags;
	if ((animation_flags & 1u) == 0u)
		return;
	object->x_speed = -0x180;
	object->animation = 0x81u;
	action = object->action;
	object->action = action + 1u;
	face_movement(object);
}

/* The bystander walking off: nothing to do until it leaves the screen. */
void barney_bystander_walking(void)
{
}

/* Sets the bystander up facing left, out of the enemy count. */
void barney_bystander_setup(struct object *object)
{
	uint16_t setup = 0;
	uint8_t state = 0;

	setup = barney_bystander_object_setup_ADDRESS;
	vector_object_setup(object, setup);
	object->attributes = 0x40u;
	object->enemy_class = -1;
	object->entrance_pending = 0xFFu;
	state = object->state;
	object->state = state + 1u;
}

/* Every 128 frames shows the bystander's next pose from barney_animations; when the scroll reaches 0270
   it leaves (step FD). */
void barney_bystander_pose(struct object *object)
{
	uint8_t pose = 0, pose_2 = 0;
	uint16_t camera_position = 0;

	if ((ram.frame_count & 0x7Fu) == 0u)
	{
		pose = object->barney_bystander.pose;
		object->barney_bystander.pose = pose + 1u;
		pose_2 = object->barney_bystander.pose;
		object->animation = barney_animations[pose_2 & 3u];
	}
	camera_position = ram.camera_x;
	if (camera_position >= 0x270u)
	{
		object->flags = 0x80u;
		object->state = 0xFDu;
		object->action = 0u;
	}
}

/* The carrier when hit or when it has set its goon down (steps FE, FF), by field 28: it runs off. */
void woman_in_green_carrier_hurt(struct object *object)
{
	uint8_t action = 0;

	for (;;)
	{
		action = object->action;
		switch ((int8_t)(uint8_t)((uint32_t)action << 1))
		{
		case 0:
			woman_in_green_carrier_run_off(object);
			return;
		case 2:
			break;
		case -16:
		case -14:
			continue;
		case -12:
			woman_in_green_carrier_setup(object);
			return;
		case -10:
			woman_in_green_carrier_pick_up(object);
			return;
		case -8:
			woman_in_green_carrier_carry(object);
			return;
		case -6:
			woman_in_green_carrier_set_down(object);
			return;
		case -4:
			woman_in_green_carrier_straighten(object);
			return;
		case -2:
			woman_in_green_carrier_done(object);
			return;
		}
		break;
	}
	woman_in_green_carrier_running();
}

/* Sends the carrier running off to the right. */
void woman_in_green_carrier_run_off(struct object *object)
{
	uint8_t action = 0;

	object->animation = 0x82u;
	object->x_speed = 0x200;
	action = object->action;
	object->action = action + 1u;
	face_movement(object);
}

/* The carrier running off: nothing to do until it leaves the screen. */
void woman_in_green_carrier_running(void)
{
}

/* Sets the carrier up out of the enemy count, coming in from the right. */
void woman_in_green_carrier_setup(struct object *object)
{
	uint16_t setup = 0;
	uint8_t enemy_class = 0, state = 0;

	setup = woman_in_green_carrier_object_setup_ADDRESS;
	vector_object_setup(object, setup);
	enemy_class = object->enemy_class;
	object->enemy_class = enemy_class - 1u;
	object->x_speed = -0x200;
	state = object->state;
	object->state = state + 1u;
}

/* Puts in the goon it carries (5280 type 17) and walks in with it; with no free slot it runs off. */
void woman_in_green_carrier_pick_up(struct object *object)
{
	uint32_t slot_found = 0;
	uint16_t ignored16 = 0, ignored16_2 = 0;
	struct object *carried_goon = NULL;
	uint8_t state = 0;

	leftover_y = woman_in_green_carrier_pick_up_child_ADDRESS;
	vector_spawn_child(object, &ignored16, &carried_goon, &ignored16_2, &slot_found);
	if (slot_found == 0u)
	{
		object->state = 0xFEu;
		object->action = 0u;
		return;
	}
	object->woman_in_green_carrier.carried_goon = ADDRESS(carried_goon);
	object->timer = 0x40u;
	object->flags = 0xC0u;
	object->x_speed = -0x100;
	object->animation = 0x81u;
	state = object->state;
	object->state = state + 1u;
	face_movement(object);
}

/* Keeps the goon on the carrier's back while it walks in; when its walk is over it stops; if the goon is
   hit the carrier lets it go. */
void woman_in_green_carrier_carry(struct object *object)
{
	struct object *carried_goon = NULL;
	uint8_t state = 0, animation_flags = 0, timer = 0, state_2 = 0;
	uint16_t carrier_x = 0, carrier_y = 0, goon_y = 0, z = 0, goon_z = 0;
	struct object *carried_goon_2 = NULL, *carried_goon_3 = NULL;

	carried_goon_2 = OBJECT(object->woman_in_green_carrier.carried_goon);
	carried_goon = carried_goon_2;
	state = carried_goon->state;
	if ((int8_t)state < 0)
	{
		object->state = 5u;
		return;
	}
	carried_goon_3 = OBJECT(object->woman_in_green_carrier.carried_goon);
	carried_goon = carried_goon_3;
	animation_flags = carried_goon->animation_flags;
	carried_goon->animation_flags = animation_flags | 0x80u;
	carrier_x = object->x;
	carried_goon->x = carrier_x;
	carrier_y = object->y;
	goon_y = carrier_y - 4u;
	carried_goon->y = goon_y;
	z = object->z;
	goon_z = z + 0x40u;
	carried_goon->z = goon_z;
	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->timer = 0x10u;
		object->x_speed = 0;
		object->y_speed = 0;
		state_2 = object->state;
		object->state = state_2 + 1u;
	}
}

/* Plays the carrier setting the goon down and lets the goon fight (its step 2). */
void woman_in_green_carrier_set_down(struct object *object)
{
	struct object *carried_goon = NULL;
	uint8_t state = 0;
	struct object *carried_goon_2 = NULL;

	object->animation = 0x84u;
	carried_goon_2 = OBJECT(object->woman_in_green_carrier.carried_goon);
	carried_goon = carried_goon_2;
	carried_goon->state = 2u;
	state = object->state;
	object->state = state + 1u;
}

/* When that animation ends, plays animation 83. */
void woman_in_green_carrier_straighten(struct object *object)
{
	uint8_t animation_flags = 0, state = 0;

	animation_flags = object->animation_flags;
	if (animation_flags & 1u)
	{
		object->animation = 0x83u;
		state = object->state;
		object->state = state + 1u;
	}
}

/* When that animation ends, sends the carrier off (step FE). */
void woman_in_green_carrier_done(struct object *object)
{
	uint8_t animation_flags = 0;

	animation_flags = object->animation_flags;
	if ((animation_flags & 1u) == 0u)
		return;
	object->flags = 0x80u;
	object->state = 0xFEu;
	object->action = 0u;
}
