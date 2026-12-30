/**
 *    Name:        objects/police_car.c
 *    Description: the police car that drives into stage 1 and stage 2
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Runs the police car's reaction to a hit, by its substep. */
void police_car_hit_steps(struct object *object)
{
	switch (object->action_step & 0x7Fu)
	{
	case 0:
		police_car_hit(object);
		return;
	case 1:
		police_car_drive_off(object);
		return;
	case 2:
		police_car_hit_wait();
		return;
	}
	unreachable();
}

/* Plays sound 6300 and the car's hit animation. */
void police_car_hit(struct object *object)
{
	vector_queue_sound(0x6300u);
	object->animation = 0x85u;
	object->action_step++;
	police_car_hit_wait();
}

/* Does nothing (the step after the hit). */
void police_car_hit_wait(void)
{
}

/* When the hit animation ends, drives away to the right. */
void police_car_drive_off(struct object *object)
{
	if ((object->animation_flags & 1u) == 0u)
		return;
	object->animation = 0x81u;
	object->x_speed = 0x200;
	object->action_step++;
	face_movement(object);
}

/* Sets the police car up by its spawn's state: its speed, the frames it drives and its kind. */
void police_car_start(struct object *object)
{
	uint16_t police_car_arrival = 0;
	uint16_t x_speed = 0, frames = 0;

	vector_object_setup(object, police_car_setup_ADDRESS);
	object->flags = 0x80u;
	police_car_arrival = police_car_arrivals_ADDRESS + (int8_t)(object->parameter << 2);
	x_speed = POLICE_CAR_ARRIVAL(police_car_arrival)->x_speed;
	object->x_speed = x_speed;
	frames = ((POLICE_CAR_ARRIVAL(police_car_arrival)->frames << 8) | POLICE_CAR_ARRIVAL(police_car_arrival)->kind);
	object->timer = frames >> 8;
	object->kind = frames;
	object->state++;
	face_movement(object);
}

/* Drives in (holding the scroll in stage 1), then stops and tells the doors and bystanders (1884). */
void police_car_drive_in(struct object *object)
{
	uint8_t timer = 0;

	if (ram.scene == 0u)
		ram.camera_x_held--;
	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->flags = 0xC0u;
		ram.police_car_stop_signal = 0xC0u;
		object->x_speed = 0;
		object->animation = 0x89u;
		object->state++;
	}
}

/* After stopping, waits for the animation's end, taking hits (and hurting enemies outside stage 1). */
void police_car_stopped(struct object *object)
{
	if (object->animation_flags & 1u)
	{
		object->animation = 0x80u;
		object->timer = 0x80u;
		object->state++;
	}
	police_car_check_hit(object);
	if (ram.scene == 0u)
		return;
	check_hits_with_enemies(object);
	police_car_check_hit(object);
}

/* When a player's attack hits the car, counts it for that player and starts the car's hit reaction. */
void police_car_check_hit(struct object *object)
{
	struct object *hitter = NULL;

	if ((object->flags & 0x20u) == 0u)
		return;
	if (object->hit < 1 || object->hit > 0x15)
		return;
	if ((int8_t)object->state < 0)
		return;
	hitter = OBJECT(object->hit_by);
	if ((int8_t)object->kind < 0 && hitter->kind <= 3u)
	{
		hitter->player.blow_landed++;
		hitter->player.object_hit = ADDRESS(object);
	}
	object->flags = 0x80u;
	object->state = 0xFFu;
	object->action = 0u;
	object->action_step = 0u;
}

/* Waits 128 frames, taking hits. */
void police_car_wait(struct object *object)
{
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
		object->state++;
	police_car_check_hit(object);
	if (ram.scene == 0u)
		return;
	check_hits_with_enemies(object);
	police_car_check_hit(object);
}

/* When its animation ends, drives away to the right. */
void police_car_leave(struct object *object)
{
	if ((object->animation_flags & 1u) == 0u)
	{
		police_car_driving_off(object);
		return;
	}
	object->flags = 0x80u;
	object->animation = 0x81u;
	object->x_speed = 0x200;
	object->state++;
	face_movement(object);
}

/* Drives away, taking hits. */
void police_car_driving_off(struct object *object)
{
	police_car_check_hit(object);
	if (ram.scene == 0u)
		return;
	check_hits_with_enemies(object);
	police_car_check_hit(object);
}

/* Sets up a door of the police car: its wait and release list, or nothing if too few players are
   present. */
void police_car_door_start(struct object *object)
{
	uint16_t police_car_door = 0;
	uint16_t trigger_at_x = 0, wait = 0;

	vector_object_setup(object, police_car_door_setup_ADDRESS);
	object->flags = 0x80u;
	object->attributes = (object->attributes & 0xCFu) | 0x10u;
	police_car_door = police_car_doors_ADDRESS + (int8_t)(object->parameter << 2);
	if (ram.stage_player_count < POLICE_CAR_DOOR(police_car_door)->players)
	{
		object->state = 4u;
		return;
	}
	trigger_at_x = POLICE_CAR_DOOR(police_car_door)->trigger_x << 4;
	object->police_car_door.trigger_x = trigger_at_x;
	wait = ((POLICE_CAR_DOOR(police_car_door)->wait << 8) | POLICE_CAR_DOOR(police_car_door)->releases);
	object->timer = wait >> 8;
	object->parameter = wait;
	object->state++;
	police_car_door_idle();
}

/* Does nothing (a door too few players are present for). */
void police_car_door_idle(void)
{
}

/* Waits until the police car has stopped. */
void police_car_door_wait_car(struct object *object)
{
	if (ram.police_car_stop_signal != 0u)
		object->state++;
}

/* After its wait, opens and lets out the goons its list holds for the players present. */
void police_car_door_open(struct object *object)
{
	uint32_t slot_found = 0;
	uint8_t player_threshold = 0;
	uint16_t ignored16 = 0, release = 0;
	struct object *released = NULL;
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
		return;
	object->animation = 0x95u;
	object->state++;
	release = police_car_door_lists[(int8_t)(object->parameter << 1) / 2];
	for (;;)
	{
		player_threshold = CAR_DOOR_RELEASE(release)->players;
		release++;
		if (player_threshold == 0x7Fu)
			break;
		if (player_threshold < ram.stage_player_count)
			vector_spawn_child(object, &release, &released, &ignored16, &slot_found, release);
		release += 8u;
	}
}

/* When the door's animation ends, takes it away with sound 2200. */
void police_car_door_vanish(struct object *object)
{
	if ((object->animation_flags & 1u) == 0u)
		return;
	object->flags = 0u;
	vector_queue_sound(0x2200u);
}
