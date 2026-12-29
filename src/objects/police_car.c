/**
 *    Name:        objects/police_car.c
 *    Description: the police car that drives into stage 1 and stage 2
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Runs the police car's reaction to a hit, by its substep. */
struct object *police_car_hit_steps(struct object *object)
{
	struct object *step_handlers = NULL;
	uint8_t action_step = 0;

	for (;;)
	{
		step_handlers = OBJECT(police_car_hit_step_handlers_ADDRESS);
		action_step = object->action_step;
		switch ((int8_t)(uint8_t)((uint32_t)action_step << 1))
		{
		case 0:
			police_car_hit(object);
			return step_handlers;
		case 2:
			police_car_drive_off(object);
			return step_handlers;
		case 4:
			break;
		case -16:
		case -14:
			continue;
		case -12:
			return police_car_start(object);
		case -10:
			police_car_drive_in(object);
			return step_handlers;
		case -8:
			return police_car_stopped(object, step_handlers);
		case -6:
			return police_car_wait(object, step_handlers);
		case -4:
			return police_car_leave(object, step_handlers);
		case -2:
			return police_car_driving_off(object, step_handlers);
		}
		break;
	}
	police_car_hit_wait();
	return step_handlers;
}

/* Plays sound 6300 and the car's hit animation. */
void police_car_hit(struct object *object)
{
	uint16_t command = 0;
	uint8_t action_step = 0;

	command = 0x6300u;
	vector_queue_sound(command);
	object->animation = 0x85u;
	action_step = object->action_step;
	object->action_step = action_step + 1u;
	police_car_hit_wait();
}

/* Does nothing (the step after the hit). */
void police_car_hit_wait(void)
{
}

/* When the hit animation ends, drives away to the right. */
void police_car_drive_off(struct object *object)
{
	uint8_t animation_flags = 0, action_step = 0;

	animation_flags = object->animation_flags;
	if ((animation_flags & 1u) == 0u)
		return;
	object->animation = 0x81u;
	object->x_speed = 0x200;
	action_step = object->action_step;
	object->action_step = action_step + 1u;
	face_movement(object);
}

/* Sets the police car up by its spawn's state: its speed, the frames it drives and its kind. */
struct object *police_car_start(struct object *object)
{
	uint16_t police_car_arrival = 0, setup = 0;
	uint8_t parameter = 0, state = 0;
	uint16_t x_speed = 0, frames = 0;

	setup = police_car_setup_ADDRESS;
	vector_object_setup(object, setup);
	object->flags = 0x80u;
	parameter = object->parameter;
	police_car_arrival = police_car_arrivals_ADDRESS + (int8_t)(((uint32_t)parameter << 1) << 1);
	x_speed = POLICE_CAR_ARRIVAL(police_car_arrival)->x_speed;
	object->x_speed = x_speed;
	frames = (((uint32_t)POLICE_CAR_ARRIVAL(police_car_arrival)->frames << 8u) | POLICE_CAR_ARRIVAL(police_car_arrival)->kind);
	object->timer = frames >> 8;
	object->kind = frames;
	state = object->state;
	object->state = state + 1u;
	face_movement(object);
	return OBJECT(police_car_arrival);
}

/* Drives in (holding the scroll in stage 1), then stops and tells the doors and bystanders (1884). */
void police_car_drive_in(struct object *object)
{
	uint8_t timer = 0, state = 0;

	if (ram.scene == 0u)
		ram.camera_x_held--;
	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->flags = 0xC0u;
		io_write8(police_car_stop_signal, 0xC0u);
		object->x_speed = 0;
		object->animation = 0x89u;
		state = object->state;
		object->state = state + 1u;
	}
}

/* After stopping, waits for the animation's end, taking hits (and hurting enemies outside stage 1). */
struct object *police_car_stopped(struct object *object, struct object *hitter)
{
	uint8_t animation_flags = 0, state = 0;

	animation_flags = object->animation_flags;
	if (animation_flags & 1u)
	{
		object->animation = 0x80u;
		object->timer = 0x80u;
		state = object->state;
		object->state = state + 1u;
	}
	hitter = police_car_check_hit(object, hitter);
	if (ram.scene == 0u)
		return hitter;
	check_hits_with_enemies(object);
	return police_car_check_hit(object, hitter);
}

/* When a player's attack hits the car, counts it for that player and starts the car's hit reaction. */
struct object *police_car_check_hit(struct object *object, struct object *hitter)
{
	uint8_t hit = 0, state = 0, kind = 0, kind_2 = 0, behaviour = 0;
	struct object *hit_by = NULL;

	if ((object->flags & 0x20u) == 0u)
		return hitter;
	hit = object->hit;
	if (hit < 1 || hit > 0x15)
		return hitter;
	state = object->state;
	if ((int8_t)state < 0)
		return hitter;
	hit_by = OBJECT(object->hit_by);
	hitter = hit_by;
	kind = object->kind;
	if ((int8_t)kind < 0)
	{
		kind_2 = hitter->kind;
		if (kind_2 <= 3u)
		{
			behaviour = (uint8_t)(hitter->behaviour >> 8u);
			hitter->behaviour = (hitter->behaviour & 0xFFu) | ((behaviour + 1u & 0xFFu) << 8u);
			ACROSS16(hitter->hit_box, 1) = ADDRESS(object);
		}
	}
	object->flags = 0x80u;
	object->state = 0xFFu;
	object->action = 0u;
	object->action_step = 0u;
	return hitter;
}

/* Waits 128 frames, taking hits. */
struct object *police_car_wait(struct object *object, struct object *hitter)
{
	uint8_t timer = 0, state = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		state = object->state;
		object->state = state + 1u;
	}
	hitter = police_car_check_hit(object, hitter);
	if (ram.scene == 0u)
		return hitter;
	check_hits_with_enemies(object);
	return police_car_check_hit(object, hitter);
}

/* When its animation ends, drives away to the right. */
struct object *police_car_leave(struct object *object, struct object *u)
{
	uint8_t animation_flags = 0, state = 0;

	animation_flags = object->animation_flags;
	if ((animation_flags & 1u) == 0u)
		return police_car_driving_off(object, u);
	object->flags = 0x80u;
	object->animation = 0x81u;
	object->x_speed = 0x200;
	state = object->state;
	object->state = state + 1u;
	face_movement(object);
	return u;
}

/* Drives away, taking hits. */
struct object *police_car_driving_off(struct object *object, struct object *hitter)
{
	hitter = police_car_check_hit(object, hitter);
	if (ram.scene == 0u)
		return hitter;
	check_hits_with_enemies(object);
	return police_car_check_hit(object, hitter);
}

/* Sets up a door of the police car: its wait and release list, or nothing if too few players are
   present. */
uint16_t police_car_door_start(struct object *object)
{
	uint16_t police_car_door = 0, setup = 0;
	uint8_t attributes = 0, parameter = 0, players_now = 0, trigger_x = 0, state = 0;
	uint16_t trigger_at_x = 0, wait = 0;

	setup = police_car_door_setup_ADDRESS;
	vector_object_setup(object, setup);
	object->flags = 0x80u;
	attributes = object->attributes;
	object->attributes = (attributes & 0xCFu) | 0x10u;
	parameter = object->parameter;
	police_car_door = police_car_doors_ADDRESS + (int8_t)(((uint32_t)parameter << 1) << 1);
	players_now = io_read8(stage_player_count);
	if (players_now < POLICE_CAR_DOOR(police_car_door)->players)
	{
		object->state = 4u;
		return police_car_door;
	}
	trigger_x = POLICE_CAR_DOOR(police_car_door)->trigger_x;
	trigger_at_x = (uint32_t)trigger_x << 4;
	object->police_car_door.trigger_x = trigger_at_x;
	wait = (((uint32_t)POLICE_CAR_DOOR(police_car_door)->wait << 8u) | POLICE_CAR_DOOR(police_car_door)->releases);
	object->timer = wait >> 8;
	object->parameter = wait;
	state = object->state;
	object->state = state + 1u;
	police_car_door_idle();
	return police_car_door;
}

/* Does nothing (a door too few players are present for). */
void police_car_door_idle(void)
{
}

/* Waits until the police car has stopped. */
void police_car_door_wait_car(struct object *object)
{
	uint8_t car_stopped = 0, state = 0;

	car_stopped = io_read8(police_car_stop_signal);
	if (car_stopped != 0u)
	{
		state = object->state;
		object->state = state + 1u;
	}
}

/* After its wait, opens and lets out the goons its list holds for the players present. */
uint16_t police_car_door_open(struct object *object, uint16_t states)
{
	uint32_t carry = 0;
	uint8_t player_threshold = 0;
	uint16_t ignored16 = 0, release = 0;
	struct object *released = NULL;
	uint8_t timer = 0, state = 0, parameter = 0, players_now = 0;
	uint16_t release_record = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
		return states;
	object->animation = 0x95u;
	state = object->state;
	object->state = state + 1u;
	released = OBJECT(police_car_door_lists_ADDRESS);
	parameter = object->parameter;
	release = police_car_door_lists[(int8_t)((uint8_t)((uint32_t)parameter << 1)) / 2];
	for (;;)
	{
		release_record = release;
		release = release_record + 1u;
		player_threshold = mem_read8(release_record);
		if (player_threshold == 0x7Fu)
			break;
		players_now = io_read8(stage_player_count);
		if (player_threshold < players_now)
		{
			leftover_y = release;
			vector_spawn_child(object, &release, &released, &ignored16, &carry);
		}
		release += 8u;
	}
	leftover_y = release;
	return ADDRESS(released);
}

/* When the door's animation ends, takes it away with sound 2200. */
void police_car_door_vanish(struct object *object)
{
	uint16_t command = 0;
	uint8_t animation_flags = 0;

	animation_flags = object->animation_flags;
	if ((animation_flags & 1u) == 0u)
		return;
	object->flags = 0u;
	command = 0x2200u;
	vector_queue_sound(command);
}
