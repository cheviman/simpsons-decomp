/**
 *    Name:        objects/obstacles.c
 *    Description: the obstacles: raising the floor, picked up, thrown and broken
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Runs the cemetery obstacle's breaking by its substep. */
void cemetery_obstacle_broken_steps(struct object *object, uint16_t *p_step_handlers, uint32_t *p_left_caller)
{
	uint16_t step_handlers = 0;
	uint8_t action_step = 0;

	for (;;)
	{
		step_handlers = cemetery_obstacle_broken_step_handlers_ADDRESS;
		action_step = object->action_step;
		switch ((int8_t)(uint8_t)((uint32_t)action_step << 1))
		{
		case 0:
			step_handlers = cemetery_obstacle_break(object);
			break;
		case 2:
			cemetery_obstacle_vanish(object);
			break;
		case 4:
			cemetery_obstacle_food_fall(object);
			break;
		case -12:
		case -10:
			continue;
		case -8:
			step_handlers = cemetery_obstacle_start(object);
			break;
		case -6:
			cemetery_obstacle_raise_floor(object, &step_handlers, p_left_caller);
			break;
		case -4:
			step_handlers = cemetery_obstacle_wait_boss(object, step_handlers);
			break;
		case -2:
			cemetery_obstacle_idle();
			break;
		}
		break;
	}
	*p_step_handlers = step_handlers;
}

/* Breaks the obstacle (sound 6C00), gives the floor back, and either jumps out as food or vanishes. */
uint16_t cemetery_obstacle_break(struct object *object)
{
	struct object *ignored_object = NULL;
	uint32_t carry = 0;
	uint8_t parameter = 0;
	uint16_t child_object = 0, command = 0, floor_place = 0, ignored16 = 0;
	uint8_t holds_food = 0, action_step = 0, parameter_2 = 0;

	leftover_y = cemetery_obstacle_break_child_ADDRESS;
	child_object = cemetery_obstacle_break_child_ADDRESS;
	spawn_list_2_child(object, child_object, &ignored_object, &carry);
	command = 0x6C00u;
	vector_queue_sound(command);
	floor_place = obstacle_restore_floor(object);
	holds_food = object->cemetery_obstacle.holds_food;
	if (holds_food == 0u)
	{
		object->timer = 0x10u;
		action_step = object->action_step;
		object->action_step = action_step + 1u;
		return floor_place;
	}
	object->z_speed = 0x800;
	object->kind = 9u;
	parameter_2 = object->parameter;
	parameter = (parameter_2 & 1u) << 1;
	object->parameter = parameter;
	object->animation = parameter | 0x80u;
	object->action_step = 2u;
	return floor_place;
}

/* Takes the broken obstacle away after 16 frames. */
void cemetery_obstacle_vanish(struct object *object)
{
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
		object->flags = 0u;
}

/* Lets the food fall and, on landing, turns the object into food lying on the floor. */
void cemetery_obstacle_food_fall(struct object *object)
{
	uint32_t landed = 0;
	uint16_t ignored16 = 0;

	vector_apply_gravity(object, &ignored16, &landed);
	if (landed)
	{
		object->type = 0x27;
		object->state = 0u;
	}
}

/* Sets a cemetery obstacle up at the x its spawn's state picks, deciding by the players' scores whether
   it holds food. */
uint16_t cemetery_obstacle_start(struct object *object)
{
	uint16_t setup = 0, x_table = 0;
	uint8_t parameter = 0, parameter_2 = 0, state = 0;
	uint16_t old_y = 0, new_y = 0, entry_x = 0;

	setup = cemetery_obstacle_setup_ADDRESS;
	vector_object_setup(object, setup);
	old_y = object->y;
	new_y = old_y - 2u;
	object->y = new_y;
	object->attributes = 0x10u;
	parameter = object->parameter;
	object->cemetery_obstacle.holds_food = TABLE8(cemetery_obstacle_food, (uint16_t)((uint8_t)((((((uint8_t)ram.marge_score + (uint8_t)ram.homer_score + (uint8_t)ram.bart_score + (uint8_t)ram.lisa_score) & 7u) << 1) << 1) << 1) + (int8_t)parameter));
	x_table = cemetery_obstacle_xs_ADDRESS;
	parameter_2 = object->parameter;
	entry_x = cemetery_obstacle_xs[(int8_t)((uint8_t)((uint32_t)parameter_2 << 1)) / 2];
	object->x = entry_x;
	state = object->state;
	object->state = state + 1u;
	return x_table;
}

/* Once on screen, raises the floor under it by 2 steps. */
void cemetery_obstacle_raise_floor(struct object *object, uint16_t *p_floor_place, uint32_t *p_left_caller)
{
	uint16_t floor_place = (uint16_t)*p_floor_place;
	uint16_t raise_steps = 0, screen_x = 0;
	uint8_t state = 0;
	uint16_t current_x = 0;

	current_x = object->x;
	screen_x = current_x;
	if (X_BETWEEN(screen_x, PAST_LEFT(0x40), PAST_RIGHT(-0x20)))
	{
		raise_steps = (screen_x & 0xFFu) | 0x200u;
		obstacle_raise_floor(object, raise_steps, &floor_place, p_left_caller);
		if (*p_left_caller != 0u)
			*p_left_caller = 0u;
		else
		{
			state = object->state;
			object->state = state + 1u;
		}
	}
	*p_floor_place = floor_place;
}

/* Gives the floor back once the stage's boss is beaten. */
uint16_t cemetery_obstacle_wait_boss(struct object *object, uint16_t u)
{
	uint16_t floor_place = 0;
	uint8_t state = 0;

	if (ram.boss_beaten == 0u)
	{
		cemetery_obstacle_idle();
		return u;
	}
	floor_place = obstacle_restore_floor(object);
	state = object->state;
	object->state = state + 1u;
	cemetery_obstacle_idle();
	return floor_place;
}

/* Does nothing. */
void cemetery_obstacle_idle(void)
{
}

/* Unused: sets up the obstacle (animation by its spawn's state) and raises the floor under it by 4
   steps. */
void heavy_obstacle_start(struct object *object, uint16_t *p_floor_place, uint32_t *p_left_caller)
{
	uint8_t animation = 0, new_y = 0;
	uint16_t floor_place = 0, raise_steps = 0, setup = 0;
	uint8_t parameter = 0, state = 0;
	uint16_t old_y = 0, moved_y = 0;

	setup = heavy_obstacle_setup_ADDRESS;
	vector_object_setup(object, setup);
	object->attack = 0u;
	parameter = object->parameter;
	animation = parameter | 0x80u;
	object->animation = animation;
	object->parameter = animation + 1u;
	old_y = object->y;
	moved_y = old_y - 2u;
	new_y = (uint8_t)moved_y;
	object->y = ((uint32_t)(moved_y >> 8) << 8) | (new_y & 0xFFu);
	raise_steps = (new_y & 0xFFu) | 0x400u;
	obstacle_raise_floor(object, raise_steps, &floor_place, p_left_caller);
	if (*p_left_caller != 0u)
		*p_left_caller = 0u;
	else
	{
		state = object->state;
		object->state = state + 1u;
		heavy_obstacle_idle();
	}
	*p_floor_place = floor_place;
}

/* Unused: does nothing while the obstacle stands. */
void heavy_obstacle_idle(void)
{
}

/* Unused: runs the obstacle's smashing by field 28. */
void heavy_obstacle_hit_steps(struct object *object, uint16_t *p_action_handlers, uint32_t *p_left_caller)
{
	uint16_t action_handlers = 0;
	uint8_t action = 0;

	for (;;)
	{
		action_handlers = heavy_obstacle_hit_actions_ADDRESS;
		action = object->action;
		switch ((int8_t)(uint8_t)((uint32_t)action << 1))
		{
		case 0:
			obstacle_smash(object);
			break;
		case 2:
			obstacle_smash_end(object);
			break;
		case 4:
			action_handlers = moes_street_scenery_riser_start(object);
			break;
		case 6:
			moes_street_scenery_riser_wait_boss(object);
			break;
		case 8:
			moes_street_scenery_riser_rise_slowly(object);
			break;
		case 10:
			moes_street_scenery_riser_rise_faster(object);
			break;
		case 12:
			moes_street_scenery_riser_stop(object);
			break;
		case 14:
			moes_street_scenery_riser_idle();
			break;
		case -30:
			action_handlers = obstacle_smashed_steps(object);
			break;
		case -28:
			action_handlers = obstacle_knocked_steps(object);
			break;
		case -26:
			heavy_obstacle_start(object, &action_handlers, p_left_caller);
			break;
		case -24:
			heavy_obstacle_idle();
			break;
		case -22:
		case -20:
			continue;
		case -18:
			action_handlers = throwable_start(object);
			break;
		case -16:
			timed_throwable_wait(object);
			break;
		case -14:
			timed_throwable_idle();
			break;
		case -12:
			throwable_pick_up(object);
			break;
		case -10:
			timed_throwable_throw(object);
			break;
		case -8:
			throwable_hurt_enemies(object);
			break;
		case -6:
			action_handlers = throwable_rebound(object);
			break;
		case -4:
			timed_throwable_fall(object);
			break;
		case -2:
			timed_throwable_smash_end(object);
			break;
		}
		break;
	}
	*p_action_handlers = action_handlers;
}

/* Turns the object into a smash (kind 9C, animation A2) with sound 6C00, hurting the enemies it touches. */
void obstacle_smash(struct object *object)
{
	uint16_t command = 0;
	uint8_t action = 0;

	command = 0x6C00u;
	vector_queue_sound(command);
	object->flags = 0x80u;
	object->x_speed = 0;
	leftover_y = obstacle_smash_box_ADDRESS;
	vector_set_hit_box(object);
	object->kind = 0x9Cu;
	object->animation = 0xA2u;
	action = object->action;
	object->action = action + 1u;
	check_hits_with_enemies(object);
}

/* When the smash's animation ends, takes the object away. */
void obstacle_smash_end(struct object *object)
{
	uint8_t animation_flags = 0;

	animation_flags = object->animation_flags;
	if (animation_flags & 1u)
		object->flags = 0u;
}

/* Waits out field 3B, then starts falling. */
void timed_throwable_wait(struct object *object)
{
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
	{
		timed_throwable_idle();
		return;
	}
	object->state = 7u;
	timed_throwable_idle();
}

/* Does nothing while it lies. */
void timed_throwable_idle(void)
{
}

/* Thrown: shows its flying animation and hurts the enemies it touches. */
void timed_throwable_throw(struct object *object)
{
	uint8_t animation = 0, state = 0;

	object->flags = 0x80u;
	object->carried = 0u;
	animation = object->animation;
	object->animation = (animation + 1u) | 0x80u;
	leftover_y = timed_throwable_throw_box_ADDRESS;
	vector_set_hit_box(object);
	state = object->state;
	object->state = state + 1u;
	check_hits_with_enemies(object);
}

/* Falls and, on landing, smashes (kind 9C, animation 8A) with sound 6C00. */
void timed_throwable_fall(struct object *object)
{
	uint32_t landed = 0;
	uint16_t command = 0, ignored16 = 0;
	uint8_t state = 0;

	vector_apply_gravity(object, &ignored16, &landed);
	if (landed == 0u)
		return;
	command = 0x6C00u;
	vector_queue_sound(command);
	object->x_speed = 0;
	object->flags = 0xC0u;
	leftover_y = obstacle_smash_box_ADDRESS;
	vector_set_hit_box(object);
	object->kind = 0x9Cu;
	object->animation = 0x8Au;
	state = object->state;
	object->state = state + 1u;
}

/* Takes the smash away when its animation ends. */
void timed_throwable_smash_end(struct object *object)
{
	uint8_t animation_flags = 0;

	object->flags = 0x80u;
	animation_flags = object->animation_flags;
	if (animation_flags & 1u)
		object->flags = 0u;
}

/* While carried, drops when the carrier is knocked down. */
uint16_t carried_obstacle_held(struct object *object)
{
	struct object *carrier = NULL;
	uint8_t state = 0;
	struct object *parent = NULL;

	parent = OBJECT(object->parent);
	carrier = parent;
	state = carrier->state;
	if (state == 4u)
	{
		object->state = 0xFFu;
		object->action = 0u;
	}
	return ADDRESS(carrier);
}

/* Starts the obstacle's flight when thrown. */
void carried_obstacle_thrown(struct object *object)
{
	uint8_t state = 0;

	object->flags = 0xC8u;
	state = object->state;
	object->state = state + 1u;
}

/* Breaks the flying obstacle (sound 6500) at a wall or a missing floor, else gives it the floor's
   priority. */
void carried_obstacle_check_floor(struct object *object)
{
	uint32_t negative = 0;
	uint8_t flags = 0, floor_value = 0, value_ahead = 0;
	uint16_t command = 0, floor_cell = 0;
	uint8_t state = 0, attributes = 0;
	uint16_t z = 0, floor_z = 0, height_ahead = 0, z_2 = 0;

	if (object->flags == 0u)
		return;
	state = object->state;
	if ((int8_t)state < 0)
		return;
	floor_cell = 0u;
	vector_floor_at_offset(object, &floor_cell, &negative);
	floor_value = (uint8_t)(floor_cell >> 8);
	ram.thrown_cell_here = floor_value;
	if ((int8_t)floor_value < 0)
	{
		object->x_speed = 0;
		object->y_speed = 0;
		object->state = 0xFEu;
		object->flags = 0x80u;
		object->action = 0u;
		command = 0x6500u;
		vector_queue_sound(command);
		return;
	}
	object->floor_z = (object->floor_z & 0xFF00u) | ((((floor_value & 0xFu) << 1) << 1) << 1 & 0xFFu);
	z = object->z;
	floor_z = object->floor_z;
	if (z != floor_z)
		flags = object->flags | 8u;
	else
		flags = object->flags & ~8u;
	object->flags = flags;
	vector_floor_ahead(object, &floor_cell, &negative);
	value_ahead = (uint8_t)(floor_cell >> 8);
	ram.thrown_cell_ahead = value_ahead;
	if (value_ahead == ram.thrown_cell_here)
		return;
	if ((int8_t)value_ahead < 0)
	{
		object->x_speed = 0;
		object->y_speed = 0;
		object->state = 0xFEu;
		object->flags = 0x80u;
		object->action = 0u;
		command = 0x6500u;
		vector_queue_sound(command);
		return;
	}
	height_ahead = (ram.thrown_cell_ahead & 0xFu) << 3;
	z_2 = object->z;
	if (height_ahead < z_2)
	{
		ram.thrown_cell_priority = ram.thrown_cell_ahead & 0x30u;
		attributes = object->attributes;
		object->attributes = (attributes & 0xCFu) | ram.thrown_cell_priority;
		return;
	}
	object->x_speed = 0;
	object->y_speed = 0;
	object->state = 0xFEu;
	object->flags = 0x80u;
	object->action = 0u;
	command = 0x6500u;
	vector_queue_sound(command);
}

/* Sets up the obstacle with the animation its spawn's state gives, facing as its carrier. */
uint16_t carried_obstacle_start(struct object *object)
{
	uint8_t animation = 0;
	uint16_t setup = 0;
	struct object *carrier = NULL;
	uint8_t parameter = 0, attributes = 0, attributes_2 = 0, state = 0;
	struct object *parent = NULL;

	setup = carried_obstacle_setup_ADDRESS;
	vector_object_setup(object, setup);
	object->flags = 0x80u;
	parameter = object->parameter;
	animation = parameter | 0x80u;
	object->animation = animation;
	object->parameter = animation + 1u;
	parent = OBJECT(object->parent);
	carrier = parent;
	attributes = carrier->attributes;
	if ((attributes & 0x40u) != 0u)
	{
		attributes_2 = object->attributes;
		object->attributes = attributes_2 | 0x40u;
	}
	object->timer = 8u;
	state = object->state;
	object->state = state + 1u;
	return ADDRESS(carrier);
}

/* Runs the obstacle's breaking by field 28. */
uint16_t carried_obstacle_break_steps(struct object *object)
{
	uint16_t action_handlers = 0;
	uint8_t action = 0;

	action_handlers = carried_obstacle_break_actions_ADDRESS;
	action = object->action;
	switch ((int8_t)(uint8_t)((uint32_t)action << 1))
	{
	case 0:
	case 6:
		obstacle_break(object);
		return action_handlers;
	case 2:
	case 8:
		obstacle_break_end(object);
		return action_handlers;
	case 4:
		obstacle_fall_and_break(object);
		return action_handlers;
	case 10:
	case 12:
		return throwable_stop_steps(object);
	case 14:
		return throwable_start(object);
	case 16:
	case 18:
		throwable_lie();
		return action_handlers;
	case 20:
		throwable_pick_up(object);
		return action_handlers;
	case 22:
		throwable_throw(object);
		return action_handlers;
	case 24:
		throwable_hurt_enemies(object);
		return action_handlers;
	case 26:
		return throwable_rebound(object);
	case 28:
		throwable_fall(object);
		return action_handlers;
	case 30:
		throwable_stop(object);
		return action_handlers;
	case 32:
		throwable_stop_end(object);
		return action_handlers;
	}
	unreachable();
}

/* Stops the object and starts its breaking animation. */
void obstacle_break(struct object *object)
{
	uint8_t action = 0;

	object->x_speed = 0;
	object->z_speed = 0;
	object->animation = 0x80u;
	action = object->action;
	object->action = action + 1u;
}

/* Takes the object away when its breaking animation ends. */
void obstacle_break_end(struct object *object)
{
	uint8_t animation_flags = 0;

	animation_flags = object->animation_flags;
	if (animation_flags & 1u)
		object->flags = 0u;
}

/* Runs the dropped obstacle's fall and breaking by field 28. */
uint16_t carried_obstacle_drop_steps(struct object *object)
{
	uint16_t action_handlers = 0;
	uint8_t action = 0;

	action_handlers = carried_obstacle_drop_actions_ADDRESS;
	action = object->action;
	switch ((int8_t)(uint8_t)((uint32_t)action << 1))
	{
	case 0:
		obstacle_fall_and_break(object);
		return action_handlers;
	case -4:
	case 2:
		obstacle_break(object);
		return action_handlers;
	case -2:
	case 4:
		obstacle_break_end(object);
		return action_handlers;
	case 6:
	case 8:
		return throwable_stop_steps(object);
	case 10:
		return throwable_start(object);
	case 12:
	case 14:
		throwable_lie();
		return action_handlers;
	case 16:
		throwable_pick_up(object);
		return action_handlers;
	case 18:
		throwable_throw(object);
		return action_handlers;
	case 20:
		throwable_hurt_enemies(object);
		return action_handlers;
	case 22:
		return throwable_rebound(object);
	case 24:
		throwable_fall(object);
		return action_handlers;
	case 26:
		throwable_stop(object);
		return action_handlers;
	case 28:
		throwable_stop_end(object);
		return action_handlers;
	}
	unreachable();
}

/* Falls and, on landing, plays sound 6500 and goes on to break. */
void obstacle_fall_and_break(struct object *object)
{
	uint32_t landed = 0;
	uint16_t command = 0, ignored16 = 0;
	uint8_t action = 0;

	vector_apply_gravity(object, &ignored16, &landed);
	if (landed == 0u)
		return;
	command = 0x6500u;
	vector_queue_sound(command);
	action = object->action;
	object->action = action + 1u;
}

/* While held, drops when the holder is hit. */
uint16_t tossed_obstacle_held(struct object *object)
{
	struct object *holder = NULL;
	uint8_t state = 0;
	struct object *parent = NULL;

	parent = OBJECT(object->parent);
	holder = parent;
	state = holder->state;
	if ((int8_t)state < 0)
	{
		object->state = 0xFFu;
		object->action = 0u;
	}
	return ADDRESS(holder);
}

/* After 8 frames, is tossed to the left. */
void tossed_obstacle_toss(struct object *object)
{
	uint8_t timer = 0, state = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->flags = 0xC8u;
		object->x_speed = -0x300;
		object->z_speed = 0x300;
		state = object->state;
		object->state = state + 1u;
	}
}

/* Puts out the flying obstacle's hit box (stronger with 3 or more players) and its flying animation. */
void carried_obstacle_fly(struct object *object)
{
	uint8_t parameter = 0, state = 0;

	leftover_y = carried_obstacle_fly_box_ADDRESS;
	vector_set_hit_box(object);
	if (ram.player_count >= 3u)
		object->damage = 0x10u;
	parameter = object->parameter;
	object->animation = parameter | 0x80u;
	state = object->state;
	object->state = state + 1u;
	face_movement(object);
}

/* Falls and, on landing, bounces up again with sound 6500. */
void carried_obstacle_bounce(struct object *object)
{
	uint32_t landed = 0;
	uint16_t command = 0, ignored16 = 0;
	uint8_t state = 0;

	vector_apply_gravity(object, &ignored16, &landed);
	if (landed == 0u)
		return;
	object->z_speed = 0x500;
	object->flags |= 8u;
	command = 0x6500u;
	vector_queue_sound(command);
	state = object->state;
	object->state = state + 1u;
}

/* Falls and lands again with sound 6500. */
void carried_obstacle_land(struct object *object)
{
	uint32_t landed = 0;
	uint16_t command = 0, ignored16 = 0;
	uint8_t state = 0;

	vector_apply_gravity(object, &ignored16, &landed);
	if (landed == 0u)
		return;
	command = 0x6500u;
	vector_queue_sound(command);
	state = object->state;
	object->state = state + 1u;
}

/* Slides along the floor, falling again off an edge, and breaks once it stops. */
void carried_obstacle_slide(struct object *object)
{
	uint8_t state = 0;
	uint16_t z = 0, floor_z = 0, x_speed = 0;

	z = object->z;
	floor_z = object->floor_z;
	if (z != floor_z)
	{
		state = object->state;
		object->state = state - 1u;
		object->flags |= 8u;
	}
	x_speed = object->x_speed;
	if (x_speed == 0u)
	{
		object->state = 0xFEu;
		object->action = 0u;
		object->flags = 0x80u;
	}
}

/* Stops a thrown object in flight when something hits it. */
void throwable_check_hit(struct object *object)
{
	uint8_t state = 0;

	state = object->state;
	if (state == 5u && (object->flags & 0x20u) != 0u)
	{
		object->state = 0xFFu;
		object->action = 0u;
	}
}

/* Runs a throwable's end by field 28. */
uint16_t throwable_stop_steps(struct object *object)
{
	uint16_t action_handlers = 0;
	uint8_t action = 0;

	for (;;)
	{
		action_handlers = throwable_stop_actions_ADDRESS;
		action = object->action;
		switch ((int8_t)(uint8_t)((uint32_t)action << 1))
		{
		case 0:
			throwable_stop(object);
			return action_handlers;
		case 2:
			break;
		case -30:
		case -24:
			obstacle_break(object);
			return action_handlers;
		case -28:
		case -22:
			obstacle_break_end(object);
			return action_handlers;
		case -26:
			obstacle_fall_and_break(object);
			return action_handlers;
		case -20:
		case -18:
			continue;
		case -16:
			return throwable_start(object);
		case -14:
		case -12:
			throwable_lie();
			return action_handlers;
		case -10:
			throwable_pick_up(object);
			return action_handlers;
		case -8:
			throwable_throw(object);
			return action_handlers;
		case -6:
			throwable_hurt_enemies(object);
			return action_handlers;
		case -4:
			return throwable_rebound(object);
		case -2:
			throwable_fall(object);
			return action_handlers;
		}
		break;
	}
	throwable_stop_end(object);
	return action_handlers;
}

/* Stops the throwable with a little hop and starts its end animation. */
void throwable_stop(struct object *object)
{
	uint8_t action = 0;

	object->flags = 0x80u;
	object->x_speed = 0;
	object->z_speed = 0x80;
	object->animation = 0x80u;
	action = object->action;
	object->action = action + 1u;
}

/* Takes the throwable away when its end animation ends. */
void throwable_stop_end(struct object *object)
{
	uint8_t animation_flags = 0;

	animation_flags = object->animation_flags;
	if (animation_flags & 1u)
		object->flags = 0u;
}

/* Sets up a throwable with the animation its spawn's state gives. */
uint16_t throwable_start(struct object *object)
{
	uint16_t setup = 0;
	uint8_t parameter = 0, blocked = 0, state = 0;

	setup = throwable_setup_ADDRESS;
	vector_object_setup(object, setup);
	object->shadow_player = 2u;
	parameter = object->parameter;
	object->animation = parameter | 0x80u;
	blocked = object->blocked;
	object->blocked = blocked + 1u;
	state = object->state;
	object->state = state + 1u;
	return setup;
}

/* Does nothing while the throwable lies or is carried. */
void throwable_lie(void)
{
}

/* Picked up: marks it carried. */
void throwable_pick_up(struct object *object)
{
	uint8_t state = 0;

	object->blocked = 0u;
	object->carried = 1u;
	object->flags = 0x80u;
	state = object->state;
	object->state = state - 1u;
}

/* Thrown: shows its flying animation with its hit box, facing its way. */
void throwable_throw(struct object *object)
{
	uint8_t animation = 0, state = 0;

	object->flags = 0x80u;
	object->carried = 0u;
	animation = object->animation;
	object->animation = (animation + 1u) | 0x80u;
	leftover_y = throwable_throw_box_ADDRESS;
	vector_set_hit_box(object);
	state = object->state;
	object->state = state + 1u;
	face_movement(object);
	throwable_hurt_enemies(object);
}

/* Hurts the enemies the flying throwable touches. */
void throwable_hurt_enemies(struct object *object)
{
	check_hits_with_enemies(object);
}

/* Bounces the throwable up and back after it hits something. */
uint16_t throwable_rebound(struct object *object)
{
	uint32_t negative = 0;
	uint8_t floor_value = 0;
	uint16_t floor_cell = 0;
	struct object *thrower = NULL;
	uint8_t attributes = 0, animation = 0, state = 0;
	uint16_t x_speed = 0;
	struct object *parent = NULL;

	object->flags = 0x88u;
	leftover_y = throwable_rebound_box_ADDRESS;
	vector_set_hit_box(object);
	object->z_speed = 0x600;
	object->x_speed = 0x100;
	parent = OBJECT(object->parent);
	thrower = parent;
	attributes = thrower->attributes;
	if ((attributes & 0x40u) == 0u)
	{
		x_speed = object->x_speed;
		object->x_speed = 0u - x_speed;
	}
	floor_cell = 0u;
	vector_floor_at_offset(object, &floor_cell, &negative);
	floor_value = (uint8_t)(floor_cell >> 8);
	object->floor_z = (object->floor_z & 0xFF00u) | ((((floor_value & 0xFu) << 1) << 1) << 1 & 0xFFu);
	animation = object->animation;
	object->animation = (animation + 1u) | 0x80u;
	state = object->state;
	object->state = state + 1u;
	return ADDRESS(thrower);
}

/* Falls back to the floor, hurting enemies on the way up, then ends. */
void throwable_fall(struct object *object)
{
	uint32_t landed = 0;
	uint16_t ignored16 = 0;
	uint16_t z_speed = 0;

	vector_apply_gravity(object, &ignored16, &landed);
	if (landed)
	{
		object->state = 0xFFu;
		object->action = 0u;
		return;
	}
	z_speed = object->z_speed;
	if ((int16_t)z_speed < 0)
	{
		check_hits_with_enemies(object);
		return;
	}
}

/* Keeps a throwable on its floor (or its carrier's priority while carried), ending it when it goes off
   an edge. */
uint16_t throwable_follow_floor(struct object *object, uint16_t states)
{
	uint32_t negative = 0;
	uint8_t flags = 0, floor_value = 0, value_ahead = 0;
	uint16_t floor_cell = 0;
	struct object *carrier = NULL;
	uint8_t blocked = 0, carried = 0, attributes = 0, attributes_2 = 0, attributes_3 = 0;
	uint16_t z = 0, floor_z = 0, height_ahead = 0, z_2 = 0;
	struct object *parent = NULL;

	if (object->flags == 0u)
		return states;
	blocked = object->blocked;
	if (blocked != 0u)
		return states;
	carried = object->carried;
	if (carried != 0u)
	{
		parent = OBJECT(object->parent);
		carrier = parent;
		attributes = carrier->attributes;
		ram.thrown_cell_here = attributes & 0x30u;
		attributes_2 = object->attributes;
		object->attributes = (attributes_2 & 0xCFu) | ram.thrown_cell_here;
		return ADDRESS(carrier);
	}
	floor_cell = 0u;
	vector_floor_at_offset(object, &floor_cell, &negative);
	floor_value = (uint8_t)(floor_cell >> 8);
	ram.thrown_cell_here = floor_value;
	if ((int8_t)floor_value < 0)
	{
		object->x_speed = 0;
		object->state = 0xFEu;
		return states;
	}
	object->floor_z = (object->floor_z & 0xFF00u) | ((((floor_value & 0xFu) << 1) << 1) << 1 & 0xFFu);
	z = object->z;
	floor_z = object->floor_z;
	if (z != floor_z)
		flags = object->flags | 8u;
	else
		flags = object->flags & ~8u;
	object->flags = flags;
	vector_floor_ahead(object, &floor_cell, &negative);
	value_ahead = (uint8_t)(floor_cell >> 8);
	ram.thrown_cell_ahead = value_ahead;
	if (value_ahead == ram.thrown_cell_here)
		return states;
	if ((int8_t)value_ahead >= 0)
	{
		height_ahead = (ram.thrown_cell_ahead & 0xFu) << 3;
		z_2 = object->z;
		if (height_ahead < z_2)
		{
			ram.thrown_cell_priority = ram.thrown_cell_ahead & 0x30u;
			attributes_3 = object->attributes;
			object->attributes = (attributes_3 & 0xCFu) | ram.thrown_cell_priority;
			return states;
		}
	}
	object->x_speed = 0;
	object->state = 0xFEu;
	return states;
}

/* Sets an obstacle up by its spawn's state and, once on screen, raises the floor under it by its height. */
void obstacle_start(struct object *object, uint16_t *p_u, uint32_t *p_left_caller)
{
	uint16_t u = (uint16_t)*p_u;
	uint8_t animation = 0, new_y = 0;
	uint16_t raise_steps = 0, setup = 0;
	uint8_t action = 0, height = 0, state = 0, parameter = 0, parameter_2 = 0, carried = 0, action_2 = 0, floor_raised = 0;
	uint16_t screen_x = 0, old_y = 0, moved_y = 0;

	action = object->action;
	if (action != 0u)
	{
		screen_x = object->x;
		if (X_BETWEEN(screen_x, PAST_LEFT(0x40), PAST_RIGHT(0)))
		{
			old_y = object->y;
			moved_y = old_y - 2u;
			new_y = (uint8_t)moved_y;
			object->y = ((uint32_t)(moved_y >> 8) << 8) | (new_y & 0xFFu);
			object->animation_flags = 0x80u;
			height = object->obstacle.height;
			raise_steps = (new_y & 0xFFu) | ((uint32_t)height << 8);
			obstacle_raise_floor(object, raise_steps, &u, p_left_caller);
			if (*p_left_caller != 0u)
				*p_left_caller = 0u;
			else
			{
				state = object->state;
				object->state = state + 1u;
			}
		}
	}
	else
	{
		setup = heavy_obstacle_setup_ADDRESS;
		vector_object_setup(object, setup);
		u = obstacle_heights_ADDRESS;
		parameter = object->parameter;
		object->obstacle.height = obstacle_heights[parameter >> 1];
		parameter_2 = object->parameter;
		animation = parameter_2 | 0x80u;
		object->animation = animation;
		object->parameter = animation + 1u;
		carried = object->carried;
		if (carried != 0u)
		{
			state = object->state;
			object->state = state + 1u;
		}
		else
		{
			action_2 = object->action;
			object->action = action_2 + 1u;
			floor_raised = object->obstacle.floor_raised;
			object->obstacle.floor_raised = floor_raised + 1u;
		}
	}
	*p_u = u;
}

/* Runs the obstacle's smashing by its substep. */
uint16_t obstacle_smashed_steps(struct object *object)
{
	uint16_t step_handlers = 0;
	uint8_t action_step = 0;

	step_handlers = obstacle_smashed_step_handlers_ADDRESS;
	action_step = object->action_step;
	switch ((int8_t)(uint8_t)((uint32_t)action_step << 1))
	{
	case 0:
		return obstacle_smashed(object, step_handlers);
	case 2:
		obstacle_smashed_end(object);
		return step_handlers;
	case 4:
		return obstacle_knocked(object);
	case 6:
		obstacle_knocked_fall(object);
		return step_handlers;
	case 8:
		return solid_scenery_start(object);
	case 10:
		solid_scenery_idle();
		return step_handlers;
	}
	unreachable();
}

/* Smashes the obstacle (sound 6C00), giving the floor back, and starts its breaking animation. */
uint16_t obstacle_smashed(struct object *object, uint16_t u)
{
	uint16_t command = 0;
	uint8_t floor_raised = 0, action_step = 0;

	command = 0x6C00u;
	vector_queue_sound(command);
	object->x_speed = 0;
	object->y_speed = 0;
	object->z_speed = 0;
	floor_raised = object->obstacle.floor_raised;
	if (floor_raised != 0u)
		u = obstacle_restore_floor(object);
	object->animation = 0x80u;
	action_step = object->action_step;
	object->action_step = action_step + 1u;
	return u;
}

/* Takes the smashed obstacle away when its animation ends. */
void obstacle_smashed_end(struct object *object)
{
	uint8_t animation_flags = 0;

	animation_flags = object->animation_flags;
	if (animation_flags & 1u)
		object->flags = 0u;
}

/* Runs the knocked obstacle by field 28, hurting the enemies it touches. */
uint16_t obstacle_knocked_steps(struct object *object)
{
	uint16_t action_handlers = 0;
	uint8_t action = 0;

	action_handlers = obstacle_knocked_actions_ADDRESS;
	action = object->action;
	switch ((int8_t)(uint8_t)((uint32_t)action << 1))
	{
	case 0:
		action_handlers = obstacle_knocked(object);
		break;
	case 2:
		obstacle_knocked_fall(object);
		break;
	case 4:
		action_handlers = solid_scenery_start(object);
		break;
	case 6:
		solid_scenery_idle();
		break;
	case -4:
		action_handlers = obstacle_smashed(object, action_handlers);
		break;
	case -2:
		obstacle_smashed_end(object);
		break;
	}
	check_hits_with_enemies(object);
	return action_handlers;
}

/* Sends the obstacle sliding away from what hit it, with its hit box. */
uint16_t obstacle_knocked(struct object *object)
{
	struct object *hitter = NULL;
	uint8_t floor_raised = 0, parameter = 0, action = 0;
	uint16_t hitter_x = 0, own_x = 0, x_speed = 0;
	struct object *hit_by = NULL;

	floor_raised = object->obstacle.floor_raised;
	if (floor_raised != 0u)
		obstacle_restore_floor(object);
	object->flags = 0x80u;
	leftover_y = obstacle_knocked_box_ADDRESS;
	vector_set_hit_box(object);
	parameter = object->parameter;
	object->animation = parameter | 0x80u;
	object->x_speed = 0x400;
	hit_by = OBJECT(object->hit_by);
	hitter = hit_by;
	hitter_x = hitter->x;
	own_x = object->x;
	if (own_x <= hitter_x)
	{
		x_speed = object->x_speed;
		object->x_speed = 0u - x_speed;
	}
	object->action_step = 0u;
	action = object->action;
	object->action = action + 1u;
	return ADDRESS(hitter);
}

/* Falls while sliding, hurting the enemies it touches. */
void obstacle_knocked_fall(struct object *object)
{
	uint32_t landed = 0;
	uint16_t ignored16 = 0;

	vector_apply_gravity(object, &ignored16, &landed);
	check_hits_with_enemies(object);
}

/* Raises the 3 floor cells under the object by A steps; if they differ or would overflow, the object
   breaks instead. */
void obstacle_raise_floor(struct object *object, uint16_t raise_steps, uint16_t *p_floor_place, uint32_t *p_left_caller)
{
	uint8_t column = 0, control = 0, floor_column = 0, old_cell = 0, raised_cell = 0;
	uint16_t floor_cell = 0, floor_place = 0;
	uint32_t left_caller = 0;
	uint8_t cell_or_column = 0, floor_row_high = 0;
	uint8_t floor_column_2 = 0, floor_cell_2 = 0, cell_below = 0, floor_cell_3 = 0, columns_to_check = 0, floor_cell_4 = 0, raise_height = 0, columns_to_raise = 0, floor_raised = 0;
	uint16_t floor_row = 0, floor_row_2 = 0;

	io_write8(floor_raise_height, raise_steps >> 8);
	floor_cell_under(object, &floor_place, &floor_cell);
	old_cell = (uint8_t)(floor_cell >> 8);
	cell_or_column = old_cell;
	control = ram.board_control | 2u;
	ram.board_control = control;
	io_write8(board_control_register, control);
	object->obstacle.floor_cell = cell_or_column;
	floor_row_high = floor_place >> 8;
	cell_or_column = (uint8_t)floor_place;
	floor_column = cell_or_column;
	object->obstacle.floor_column = floor_column;
	object->obstacle.floor_row = ((uint32_t)floor_row_high << 8) | (floor_column & 0xC0u);
	ram.floor_columns_left = 3u;
	floor_column_2 = object->obstacle.floor_column;
	column = floor_column_2 - 1u;
	ram.floor_raise_steps = column;
	for (;;)
	{
		floor_row = object->obstacle.floor_row;
		column &= 0x3Fu;
		floor_place = floor_row + column;
		floor_cell_2 = object->obstacle.floor_cell;
		if (mem_read8(floor_place) != floor_cell_2)
		{
			object->state = 0xFEu;
			control = ram.board_control & ~3u;
			ram.board_control = control;
			io_write8(board_control_register, control);
			left_caller = 1u;
			break;
		}
		cell_below = mem_read8(floor_place + 0x40u);
		floor_cell_3 = object->obstacle.floor_cell;
		if (cell_below != floor_cell_3)
		{
			object->state = 0xFEu;
			control = ram.board_control & ~3u;
			ram.board_control = control;
			io_write8(board_control_register, control);
			left_caller = 1u;
			break;
		}
		column++;
		columns_to_check = ram.floor_columns_left;
		ram.floor_columns_left = columns_to_check - 1u;
		if (columns_to_check != 1u)
			continue;
		ram.floor_columns_left = 3u;
		column = ram.floor_raise_steps;
		floor_cell_4 = object->obstacle.floor_cell;
		raise_height = io_read8(floor_raise_height);
		raised_cell = (floor_cell_4 & 0xFu) + raise_height;
		if (raised_cell >= 0x10u)
		{
			object->state = 0xFEu;
			control = ram.board_control & ~3u;
			ram.board_control = control;
			io_write8(board_control_register, control);
			left_caller = 1u;
			break;
		}
		do
		{
			floor_row_2 = object->obstacle.floor_row;
			column &= 0x3Fu;
			floor_place = floor_row_2 + column;
			mem_write8(floor_place, raised_cell);
			column++;
			columns_to_raise = ram.floor_columns_left;
			ram.floor_columns_left = columns_to_raise - 1u;
		} while (columns_to_raise != 1u);
		control = ram.board_control & ~3u;
		ram.board_control = control;
		io_write8(board_control_register, control);
		floor_raised = object->obstacle.floor_raised;
		object->obstacle.floor_raised = floor_raised + 1u;
		left_caller = 0u;
		break;
	}
	*p_floor_place = floor_place;
	*p_left_caller = left_caller;
}

/* Gives the 3 floor cells under the object their old value back. */
uint16_t obstacle_restore_floor(struct object *object)
{
	uint8_t column = 0, control = 0, old_cell = 0;
	uint16_t floor_place = 0;
	uint8_t floor_column = 0, floor_cell = 0, columns_to_restore = 0;
	uint16_t floor_row = 0;

	control = ram.board_control | 2u;
	ram.board_control = control;
	io_write8(board_control_register, control);
	floor_column = object->obstacle.floor_column;
	column = floor_column - 1u;
	ram.floor_columns_left = 3u;
	floor_cell = object->obstacle.floor_cell;
	old_cell = floor_cell;
	do
	{
		floor_row = object->obstacle.floor_row;
		column &= 0x3Fu;
		floor_place = floor_row + column;
		mem_write8(floor_place, old_cell);
		column++;
		columns_to_restore = ram.floor_columns_left;
		ram.floor_columns_left = columns_to_restore - 1u;
	} while (columns_to_restore != 1u);
	object->obstacle.floor_raised = 0u;
	control = ram.board_control & ~3u;
	ram.board_control = control;
	io_write8(board_control_register, control);
	return floor_place;
}

/* Gives the obstacle its standing hit box, raising the floor first if needed. */
void obstacle_settle(struct object *object, uint16_t *p_u, uint32_t *p_left_caller)
{
	uint16_t u = (uint16_t)*p_u;
	uint16_t raise_steps = 0;
	uint8_t carried = 0, state = 0, action = 0;

	carried = object->carried;
	if (carried != 0u)
	{
		leftover_y = obstacle_settle_box_ADDRESS;
		vector_set_hit_box(object);
		state = object->state;
		object->state = state + 1u;
		obstacle_lie();
	}
	else
	{
		action = object->action;
		if (action != 0u)
		{
			leftover_y = obstacle_settle_box_ADDRESS;
			vector_set_hit_box(object);
			state = object->state;
			object->state = state + 1u;
			obstacle_lie();
		}
		else
		{
			raise_steps = 0x400u;
			obstacle_raise_floor(object, raise_steps, &u, p_left_caller);
			if (*p_left_caller != 0u)
				*p_left_caller = 0u;
			else
			{
				leftover_y = obstacle_settle_box_ADDRESS;
				vector_set_hit_box(object);
				state = object->state;
				object->state = state + 1u;
				obstacle_lie();
			}
		}
	}
	*p_u = u;
}

/* Does nothing while the obstacle stands. */
void obstacle_lie(void)
{
}

/* Picked up: gives the floor under it back. */
uint16_t obstacle_pick_up(struct object *object)
{
	uint16_t floor_place = 0;
	uint8_t state = 0;

	object->flags = 0x80u;
	floor_place = obstacle_restore_floor(object);
	state = object->state;
	object->state = state - 1u;
	return floor_place;
}

/* Thrown: puts out its hit box (or, already on the floor, smashes). */
void obstacle_throw(struct object *object)
{
	uint32_t negative = 0;
	uint8_t floor_value = 0;
	uint16_t floor_cell = 0;
	uint8_t z_low = 0, state = 0;

	object->flags = 0x80u;
	floor_cell = 0u;
	vector_floor_at_offset(object, &floor_cell, &negative);
	floor_value = (uint8_t)(floor_cell >> 8);
	z_low = (uint8_t)object->z;
	if (z_low <= (uint8_t)((((floor_value & 0xFu) << 1) << 1) << 1))
	{
		object->x_speed = 0;
		object->state = 0xFEu;
		return;
	}
	leftover_y = obstacle_knocked_box_ADDRESS;
	vector_set_hit_box(object);
	object->carried = 0u;
	state = object->state;
	object->state = state + 1u;
	check_hits_with_enemies(object);
}

/* Flies until it lands, then bounces once more. */
void obstacle_fly(struct object *object)
{
	uint32_t landed = 0;
	uint16_t ignored16 = 0;
	uint8_t parameter = 0;

	vector_apply_gravity(object, &ignored16, &landed);
	if (landed)
	{
		object->z_speed = 0x400;
		parameter = object->parameter;
		object->animation = parameter | 0x80u;
		object->state = 0xFFu;
		object->action = 1u;
	}
	check_hits_with_enemies(object);
}

/* Bounces the thrown obstacle up and back after it hits something. */
uint16_t obstacle_rebound(struct object *object)
{
	struct object *thrower = NULL;
	uint8_t attributes = 0, state = 0;
	uint16_t x_speed = 0;
	struct object *parent = NULL;

	object->flags = 0x80u;
	object->carried = 0u;
	object->z_speed = 0x600;
	object->x_speed = 0x100;
	parent = OBJECT(object->parent);
	thrower = parent;
	attributes = thrower->attributes;
	if ((attributes & 0x40u) == 0u)
	{
		x_speed = object->x_speed;
		object->x_speed = 0u - x_speed;
	}
	state = object->state;
	object->state = state + 1u;
	return ADDRESS(thrower);
}

/* Rises after the rebound; when it starts falling, puts its hit box back out. */
void obstacle_rebound_rise(struct object *object)
{
	uint32_t carry = 0;
	uint16_t ignored16 = 0;
	uint8_t state = 0;
	uint16_t z_speed = 0;

	vector_apply_gravity(object, &ignored16, &carry);
	z_speed = object->z_speed;
	if ((int16_t)z_speed >= 0)
		return;
	leftover_y = obstacle_knocked_box_ADDRESS;
	vector_set_hit_box(object);
	state = object->state;
	object->state = state + 1u;
	check_hits_with_enemies(object);
}

/* Falls and, on landing, bounces on the way it was going. */
void obstacle_rebound_fall(struct object *object)
{
	uint32_t landed = 0;
	uint16_t ignored16 = 0;
	uint8_t x_speed = 0, parameter = 0;
	uint16_t x_speed_2 = 0;

	vector_apply_gravity(object, &ignored16, &landed);
	if (landed == 0u)
	{
		check_hits_with_enemies(object);
		return;
	}
	x_speed = (uint8_t)(object->x_speed >> 8u);
	ram.rebound_x_speed_high = x_speed;
	object->x_speed = 0x400;
	if (ram.rebound_x_speed_high < 0)
	{
		x_speed_2 = object->x_speed;
		object->x_speed = 0u - x_speed_2;
	}
	object->z_speed = 0x400;
	parameter = object->parameter;
	object->animation = parameter | 0x80u;
	object->state = 0xFFu;
	object->action = 1u;
	check_hits_with_enemies(object);
}

/* Unused: clears field 3D and falls; the next state once it lands. */
void unused_obstacle_fall(struct object *object)
{
	uint32_t landed = 0;
	uint16_t ignored16 = 0;
	uint8_t state = 0;

	object->carried = 0u;
	vector_apply_gravity(object, &ignored16, &landed);
	if (landed)
	{
		state = object->state;
		object->state = state + 1u;
	}
}

/* Unused: falls; the next state once it lands. */
void unused_obstacle_keep_falling(struct object *object)
{
	uint32_t landed = 0;
	uint16_t ignored16 = 0;
	uint8_t state = 0;

	vector_apply_gravity(object, &ignored16, &landed);
	if (landed)
	{
		state = object->state;
		object->state = state + 1u;
	}
}

/* Unused: takes animation 80 and the next state. */
void unused_obstacle_show_animation_80(struct object *object)
{
	uint8_t state = 0;

	object->animation = 0x80u;
	state = object->state;
	object->state = state + 1u;
}

/* Unused: removes the object when its animation ends. */
void unused_obstacle_vanish_at_animation_end(struct object *object)
{
	uint8_t animation_flags = 0;

	animation_flags = object->animation_flags;
	if (animation_flags & 1u)
		object->flags = 0u;
}

/* Sets up the throwable that bounces once. */
uint16_t bouncing_throwable_start(struct object *object)
{
	uint16_t setup = 0;
	uint8_t blocked = 0, state = 0;

	setup = bouncing_throwable_setup_ADDRESS;
	vector_object_setup(object, setup);
	object->bouncing_throwable.flight_count = 1u;
	blocked = object->blocked;
	object->blocked = blocked + 1u;
	state = object->state;
	object->state = state + 1u;
	bouncing_throwable_lie();
	return setup;
}

/* Does nothing while it lies or is carried. */
void bouncing_throwable_lie(void)
{
}

/* Picked up: marks it carried (hidden for field 58's 2). */
void bouncing_throwable_pick_up(struct object *object)
{
	uint8_t carrier_kind = 0, state = 0;

	object->blocked = 0u;
	object->carried = 1u;
	object->flags = 0x80u;
	carrier_kind = object->bouncing_throwable.carrier_kind;
	if (carrier_kind == 2u)
		object->flags = 4u;
	state = object->state;
	object->state = state - 1u;
}

/* Thrown: shows its flying animation with its hit box. */
void bouncing_throwable_throw(struct object *object)
{
	uint8_t animation = 0, state = 0;

	object->flags = 0x80u;
	object->carried = 0u;
	animation = object->animation;
	object->animation = (animation + 1u) | 0x80u;
	leftover_y = bouncing_throwable_throw_box_ADDRESS;
	vector_set_hit_box(object);
	state = object->state;
	object->state = state + 1u;
	face_movement(object);
	check_hits_with_enemies(object);
}

/* Flies, bouncing once on landing, hurting the enemies it touches. */
void bouncing_throwable_fly(struct object *object)
{
	uint32_t landed = 0;
	uint16_t ignored16 = 0;
	uint8_t flight_count = 0, flight_count_2 = 0;

	vector_apply_gravity(object, &ignored16, &landed);
	if (landed)
	{
		flight_count = object->bouncing_throwable.flight_count;
		if (flight_count != 0u)
		{
			flight_count_2 = object->bouncing_throwable.flight_count;
			object->bouncing_throwable.flight_count = flight_count_2 - 1u;
			object->z_speed = 0x200;
			object->flags = 0x88u;
		}
	}
	check_hits_with_enemies(object);
}

/* Sets up a hidden Dreamland obstacle: its animation, its wait and its x. */
uint16_t dreamland_obstacle_start(struct object *object)
{
	uint8_t drop_animation = 0;
	uint16_t obstacle_drop = 0, setup = 0;
	uint8_t parameter = 0, blocked = 0, state = 0;
	uint16_t animation = 0, entry_x = 0;

	setup = dreamland_obstacle_setup_ADDRESS;
	vector_object_setup(object, setup);
	object->flags = 4u;
	object->floor_z = 0u;
	object->attributes = 0x10u;
	parameter = object->parameter;
	obstacle_drop = dreamland_obstacle_drops_ADDRESS + (int8_t)(((uint32_t)parameter << 1) << 1);
	animation = (((uint32_t)OBSTACLE_DROP(obstacle_drop)->animation << 8u) | OBSTACLE_DROP(obstacle_drop)->wait);
	drop_animation = (uint8_t)(animation >> 8);
	object->animation = drop_animation;
	object->dreamland_obstacle.drop_animation = drop_animation;
	object->parameter = drop_animation;
	object->timer = animation;
	entry_x = OBSTACLE_DROP(obstacle_drop)->x;
	object->x = entry_x;
	blocked = object->blocked;
	object->blocked = blocked + 1u;
	state = object->state;
	object->state = state + 1u;
	dreamland_obstacle_idle();
	return obstacle_drop;
}

/* Does nothing while it lies. */
void dreamland_obstacle_idle(void)
{
}

/* Runs the obstacle's throw-in by its substep. */
uint16_t dreamland_obstacle_drop_steps(struct object *object)
{
	uint16_t step_handlers = 0;
	uint8_t action_step = 0;

	step_handlers = dreamland_obstacle_drop_step_handlers_ADDRESS;
	action_step = object->action_step;
	switch ((int8_t)(uint8_t)((uint32_t)action_step << 1))
	{
	case 0:
		dreamland_obstacle_throw_in(object);
		return step_handlers;
	case 2:
		dreamland_obstacle_land(object);
		return step_handlers;
	case 4:
		dreamland_obstacle_settle(object);
		return step_handlers;
	}
	unreachable();
}

/* After its wait, is thrown in with sound 0301. */
void dreamland_obstacle_throw_in(struct object *object)
{
	uint16_t command = 0;
	uint8_t timer = 0, action_step = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
		return;
	command = 0x301u;
	vector_queue_sound(command);
	object->flags = 0xC8u;
	object->x_speed = 0x300;
	object->z_speed = -0x100;
	action_step = object->action_step;
	object->action_step = action_step + 1u;
}

/* Lands with sound 2000 and stops. */
void dreamland_obstacle_land(struct object *object)
{
	uint32_t landed = 0;
	uint16_t command = 0, ignored16 = 0;
	uint8_t drop_animation = 0, action_step = 0;

	vector_apply_gravity(object, &ignored16, &landed);
	if (landed == 0u)
		return;
	drop_animation = object->dreamland_obstacle.drop_animation;
	object->animation = drop_animation + 1u;
	command = 0x2000u;
	vector_queue_sound(command);
	object->x_speed = 0;
	action_step = object->action_step;
	object->action_step = action_step + 1u;
}

/* When its landing animation ends, stands as an obstacle to pick up. */
void dreamland_obstacle_settle(struct object *object)
{
	uint8_t animation_flags = 0, drop_animation = 0;

	object->flags = 0x80u;
	animation_flags = object->animation_flags;
	if ((animation_flags & 1u) == 0u)
		return;
	drop_animation = object->dreamland_obstacle.drop_animation;
	object->animation = drop_animation + 2u;
	object->flags = 0xC0u;
	leftover_y = obstacle_settle_box_ADDRESS;
	vector_set_hit_box(object);
	object->action = 0u;
	object->action_step = 0u;
	object->state = 2u;
}

/* Picked up: shows its first animation again. */
void dreamland_obstacle_pick_up(struct object *object)
{
	uint8_t drop_animation = 0, state = 0;

	object->flags = 0x80u;
	drop_animation = object->dreamland_obstacle.drop_animation;
	object->animation = drop_animation;
	state = object->state;
	object->state = state - 1u;
}
