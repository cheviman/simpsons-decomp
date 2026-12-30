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
	case POLICE_CAR_HIT:
		police_car_hit(object);
		return;
	case POLICE_CAR_DRIVE_OFF:
		police_car_drive_off(object);
		return;
	case POLICE_CAR_HIT_WAIT:
		police_car_hit_wait();
		return;
	}
	unreachable();
}

/* Plays the car's hit sound and animation. */
void police_car_hit(struct object *object)
{
	vector_queue_sound(SOUND_HIT);
	object->animation = ANIMATION_RESTART | 5u;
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
	if ((object->animation_flags & ANIMATION_ENDED) == 0u)
		return;
	object->animation = ANIMATION_RESTART | 1u;
	object->x_speed = 0x200;
	object->action_step++;
	face_movement(object);
}

/* Sets the police car up by its spawn's state: its speed, the frames it drives and its kind. */
void police_car_start(struct object *object)
{
	const struct police_car_arrival *police_car_arrival = NULL;

	vector_object_setup(object, police_car_setup);
	object->flags = OBJECT_SHOWN;
	police_car_arrival = &police_car_arrivals[object->parameter];
	object->x_speed = police_car_arrival->x_speed;
	object->timer = police_car_arrival->frames;
	object->kind = police_car_arrival->kind;
	object->state++;
	face_movement(object);
}

/* Drives in (holding the scroll in stage 1), then stops and tells the doors and bystanders
   (police_car_stop_signal). */
void police_car_drive_in(struct object *object)
{
	if (ram.scene == SCENE_STAGE_1)
		ram.camera_x_held--;
	if (--object->timer == 0u)
	{
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
		ram.police_car_stop_signal = 0xC0u;
		object->x_speed = 0;
		object->animation = ANIMATION_RESTART | 9u;
		object->state++;
	}
}

/* After stopping, waits for the animation's end, taking hits (and hurting enemies outside stage 1). */
void police_car_stopped(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
	{
		object->animation = ANIMATION_RESTART;
		object->timer = 0x80u;
		object->state++;
	}
	police_car_check_hit(object);
	if (ram.scene == SCENE_STAGE_1)
		return;
	check_hits_with_enemies(object);
	police_car_check_hit(object);
}

/* When a player's attack hits the car, counts it for that player and starts the car's hit reaction. */
void police_car_check_hit(struct object *object)
{
	struct object *hitter = NULL;

	if ((object->flags & OBJECT_WAS_HIT) == 0u)
		return;
	if (object->hit < HIT_BLOW || object->hit > 0x15)
		return;
	if ((object->state & 0x80u) != 0u)
		return;
	hitter = OBJECT(object->hit_by);
	if ((object->kind & 0x80u) != 0u && hitter->kind <= KIND_LISA)
	{
		hitter->player.blow_landed++;
		hitter->player.object_hit = ADDRESS(object);
	}
	object->flags = OBJECT_SHOWN;
	object->state = POLICE_CAR_HIT_STEPS_2;
	object->action = 0u;
	object->action_step = 0u;
}

/* Waits 128 frames, taking hits. */
void police_car_wait(struct object *object)
{
	if (--object->timer == 0u)
		object->state++;
	police_car_check_hit(object);
	if (ram.scene == SCENE_STAGE_1)
		return;
	check_hits_with_enemies(object);
	police_car_check_hit(object);
}

/* When its animation ends, drives away to the right. */
void police_car_leave(struct object *object)
{
	if ((object->animation_flags & ANIMATION_ENDED) == 0u)
	{
		police_car_driving_off(object);
		return;
	}
	object->flags = OBJECT_SHOWN;
	object->animation = ANIMATION_RESTART | 1u;
	object->x_speed = 0x200;
	object->state++;
	face_movement(object);
}

/* Drives away, taking hits. */
void police_car_driving_off(struct object *object)
{
	police_car_check_hit(object);
	if (ram.scene == SCENE_STAGE_1)
		return;
	check_hits_with_enemies(object);
	police_car_check_hit(object);
}

/* Sets up a door of the police car: its wait and release list, or nothing if too few players are
   present. */
void police_car_door_start(struct object *object)
{
	const struct police_car_door *police_car_door = NULL;

	vector_object_setup(object, police_car_door_setup);
	object->flags = OBJECT_SHOWN;
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_1;
	police_car_door = &police_car_doors[object->parameter];
	if (ram.stage_player_count < police_car_door->players)
	{
		object->state = POLICE_CAR_DOOR_IDLE;
		return;
	}
	object->police_car_door.trigger_x = police_car_door->trigger_x << 4;
	object->timer = police_car_door->wait;
	object->parameter = police_car_door->releases;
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
	const uint8_t *record = NULL;
	uint32_t slot_found = 0;
	uint8_t player_threshold = 0;
	struct object *released = NULL;

	if (--object->timer != 0u)
		return;
	object->animation = ANIMATION_RESTART | 0x15u;
	object->state++;
	record = police_car_door_lists[object->parameter];
	for (;;)
	{
		player_threshold = *record;
		record++;
		if (player_threshold == 0x7Fu)
			break;
		if (player_threshold < ram.stage_player_count)
			vector_spawn_child(object, &released, &slot_found, DATA_AT(struct child_object, record));
		record += 8;
	}
}

/* When the door's animation ends, takes it away with its sound. */
void police_car_door_vanish(struct object *object)
{
	if ((object->animation_flags & ANIMATION_ENDED) == 0u)
		return;
	object->flags = OBJECT_FREE;
	vector_queue_sound(SOUND_DOOR_VANISHES);
}
