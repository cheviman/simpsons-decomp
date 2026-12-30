/**
 *    Name:        objects/doors.c
 *    Description: the doors that open when the stage reaches them and let out enemies (kinds 0F, 10, 12), the car whose doors let enemies out, the kind-93 passer-by
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* The street door of stages 1 and 4: runs its step and leaves the screen with it. */
void door_street_run(struct object *object, uint8_t state)
{
	uint32_t on_screen = 0;

	switch (state & 0x7Fu)
	{
	case STREET_DOOR_START:
		door_street_start(object);
		break;
	case DOOR_WAIT_FOR_PLACE:
		door_wait_for_place(object);
		break;
	case STREET_DOOR_OPEN:
		door_street_open(object);
		break;
	case STREET_DOOR_LET_OUT_ENEMIES:
		door_street_let_out_enemies(object);
		break;
	case DOOR_WAIT_FOR_ANIMATION:
		door_wait_for_animation(object);
		break;
	case STREET_DOOR_CLOSE:
		door_street_close(object);
		break;
	case DOOR_IDLE:
		door_idle();
		break;
	}
	remove_off_screen(object, on_screen);
}

/* The door of stage 4's shop fronts: runs its step and leaves the screen with it. */
void door_shop_run(struct object *object, uint8_t state)
{
	uint32_t on_screen = 0;

	switch (state & 0x7Fu)
	{
	case SHOP_DOOR_START:
		door_shop_start(object);
		break;
	case DOOR_WAIT_FOR_PLACE:
		door_wait_for_place(object);
		break;
	case SHOP_DOOR_OPEN:
		door_shop_open(object);
		break;
	case SHOP_DOOR_LET_OUT_ENEMIES:
		door_shop_let_out_enemies(object);
		break;
	case SHOP_DOOR_FINISH:
		door_shop_finish(object);
		break;
	case SHOP_DOOR_IDLE:
		door_idle();
		break;
	}
	remove_off_screen(object, on_screen);
}

/* A glass door of stage 7: runs its step and is gone once it leaves the screen. */
void door_glass_run(struct object *object, uint8_t state)
{
	uint16_t screen_offset = 0;

	switch (state & 0x7Fu)
	{
	case GLASS_DOOR_START:
		door_glass_start(object);
		break;
	case DOOR_WAIT_FOR_PLACE:
		door_wait_for_place(object);
		break;
	case GLASS_DOOR_OPEN:
		door_glass_open(object);
		break;
	case GLASS_DOOR_LET_OUT_ENEMIES:
		door_glass_let_out_enemies(object);
		break;
	case DOOR_WAIT_FOR_ANIMATION:
		door_wait_for_animation(object);
		break;
	case GLASS_DOOR_CLOSE:
		door_glass_close(object);
		break;
	case DOOR_IDLE:
		door_idle();
		break;
	}
	if (object->flags != OBJECT_FREE)
	{
		screen_offset = object->x - PAST_LEFT(0x10);
		if (screen_offset >= SCREEN_SPAN(0x10, 0x40))
			object->flags = OBJECT_FREE;
	}
}

/* The kid in sunglasses who passes by in stage 1: runs its step and leaves the screen with it. */
void kid_in_sunglasses_run(struct object *object, uint8_t state)
{
	uint32_t on_screen = 0;

	switch (state & 0x7Fu)
	{
	case KID_IN_SUNGLASSES_START:
		kid_in_sunglasses_start(object);
		break;
	case KID_IN_SUNGLASSES_WAIT_FOR_SCROLL:
		kid_in_sunglasses_wait_for_scroll(object);
		break;
	case KID_IN_SUNGLASSES_RUN_IN:
		kid_in_sunglasses_run_in(object);
		break;
	case KID_IN_SUNGLASSES_TURN_AWAY:
		kid_in_sunglasses_turn_away(object);
		break;
	case KID_IN_SUNGLASSES_WAIT_FOR_FLOOR:
		kid_in_sunglasses_wait_for_floor(object);
		break;
	case KID_IN_SUNGLASSES_WALK_DOWN:
		kid_in_sunglasses_walk_down(object);
		break;
	case KID_IN_SUNGLASSES_STOP:
		kid_in_sunglasses_stop(object);
		break;
	case KID_IN_SUNGLASSES_WALK_LEFT:
	case KID_IN_SUNGLASSES_WALK_LEFT_2:
		kid_in_sunglasses_walk_left(object);
		break;
	case KID_IN_SUNGLASSES_DASH_LEFT:
		kid_in_sunglasses_dash_left(object);
		break;
	case KID_IN_SUNGLASSES_STAND:
		kid_in_sunglasses_stand(object);
		break;
	case KID_IN_SUNGLASSES_IDLE:
		kid_in_sunglasses_idle();
		break;
	}
	remove_off_screen(object, on_screen);
}

/* The car of stage 1 whose doors open and let enemies out: runs its step and is gone once it is off the
   left of the screen. */
void car_doors_run(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case CAR_DOORS_START:
		car_doors_start(object);
		break;
	case CAR_DOORS_WAIT_FOR_SCROLL:
		car_doors_wait_for_scroll(object);
		break;
	case CAR_DOORS_WAIT:
		car_doors_wait(object);
		break;
	case CAR_DOORS_OPEN:
		car_doors_open(object);
		break;
	case CAR_DOORS_HOLD_OPEN:
		car_doors_hold_open(object);
		break;
	case CAR_DOORS_WAIT_FOR_ANIMATION:
	case CAR_DOORS_WAIT_FOR_ANIMATION_2:
		car_doors_wait_for_animation(object);
		break;
	case CAR_DOORS_SHAKE_AND_UNLOAD:
		car_doors_shake_and_unload(object);
		break;
	case CAR_DOORS_CLOSE:
		car_doors_close(object);
		break;
	case CAR_DOORS_CLOSED:
		car_doors_closed(object);
		break;
	case CAR_DOORS_SHAKE:
		car_doors_shake(object);
		break;
	case CAR_DOORS_IDLE:
		car_doors_idle();
		break;
	}
	if (X_BETWEEN(object->x, PAST_LEFT(0x40), PAST_LEFT(0x10)))
		object->flags = OBJECT_FREE;
}

/* Sets the kid in sunglasses up, shown, at its first priority, and goes on to wait for the scroll. */
void kid_in_sunglasses_start(struct object *object)
{
	vector_object_setup(object, kid_in_sunglasses_setup);
	object->flags = OBJECT_SHOWN;
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_2;
	object->state++;
}

/* Waits until the stage has scrolled to 120. */
void kid_in_sunglasses_wait_for_scroll(struct object *object)
{
	if (ram.camera_x >= 0x120u)
		object->state++;
}

/* Runs right at 2 pixels a frame, with its running animation, for 44 frames. */
void kid_in_sunglasses_run_in(struct object *object)
{
	object->x_speed = 0x200;
	object->animation = ANIMATION_RESTART | 2u;
	object->timer = 0x2Cu;
	object->state++;
	face_movement(object);
}

/* When its frames run out, heads off in a new direction with its next animation. */
void kid_in_sunglasses_turn_away(struct object *object)
{
	if (--object->timer != 0u)
		return;
	vector_set_speed_by_direction(object, 0xE8u, 0x30u);
	object->animation = ANIMATION_RESTART | 1u;
	object->state++;
}

/* Waits until it stands on a floor of height 0, then takes the second priority. */
void kid_in_sunglasses_wait_for_floor(struct object *object)
{
	uint32_t no_floor = 0;
	uint8_t cell = 0;

	vector_floor_at_offset(object, 0u, &cell, &no_floor);
	if ((cell & 0x80u) != 0u || (cell & 0xFu) != 0u)
		return;
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_1;
	object->state++;
}

/* Walks right and down (1.25 pixels across and half a pixel down a frame) for 12 frames. */
void kid_in_sunglasses_walk_down(struct object *object)
{
	object->y_speed = 0x80;
	object->x_speed = 0x140;
	object->animation = ANIMATION_RESTART | 2u;
	object->timer = 0xCu;
	object->state++;
	face_movement(object);
}

/* When its frames run out, stops facing left for 64 frames. */
void kid_in_sunglasses_stop(struct object *object)
{
	if (--object->timer == 0u)
	{
		object->x_speed = 0;
		object->y_speed = 0;
		object->animation = ANIMATION_RESTART | 3u;
		object->attributes |= OBJECT_FACES_LEFT;
		object->timer = 0x40u;
		object->state++;
	}
}

/* When its frames run out, stops for 64 frames, after its dash. */
void kid_in_sunglasses_stand(struct object *object)
{
	if (--object->timer == 0u)
	{
		object->animation = ANIMATION_RESTART | 3u;
		object->x_speed = 0;
		object->timer = 0x40u;
		object->state++;
	}
}

/* When its frames run out, walks left at 2 pixels a frame for 16 frames (after each stop). */
void kid_in_sunglasses_walk_left(struct object *object)
{
	if (--object->timer != 0u)
	{
		kid_in_sunglasses_idle();
		return;
	}
	object->animation = ANIMATION_RESTART | 2u;
	object->x_speed = -0x200;
	object->timer = 0x10u;
	object->state++;
	face_movement(object);
}

/* Its last step: nothing (it walks on at its speed until it leaves the screen). */
void kid_in_sunglasses_idle(void)
{
}

/* When its frames run out, dashes left at 5 pixels a frame for 24 frames. */
void kid_in_sunglasses_dash_left(struct object *object)
{
	if (--object->timer == 0u)
	{
		object->animation = ANIMATION_RESTART | 4u;
		object->timer = 0x18u;
		object->x_speed = -0x500;
		object->state++;
	}
}

/* Sets the car up from its setup record and shows it. */
void car_doors_start(struct object *object)
{
	vector_object_setup(object, car_doors_setup);
	object->flags = OBJECT_SHOWN;
	object->state++;
}

/* Waits until the stage has scrolled to 120, then 44 frames more. */
void car_doors_wait_for_scroll(struct object *object)
{
	if (ram.camera_x >= 0x120u)
	{
		object->timer = 0x2Cu;
		object->state++;
	}
}

/* Counts its frames down. */
void car_doors_wait(struct object *object)
{
	if (--object->timer == 0u)
		object->state++;
}

/* Opens its doors with their sound and can be hit while they open, for 16 frames. */
void car_doors_open(struct object *object)
{
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	vector_queue_sound(SOUND_DOOR_OPENS);
	object->animation = ANIMATION_RESTART | 0xAu;
	object->timer = 0x10u;
	object->state++;
}

/* When its frames run out, holds its doors open. */
void car_doors_hold_open(struct object *object)
{
	if (--object->timer == 0u)
	{
		object->flags = OBJECT_SHOWN;
		object->animation = ANIMATION_RESTART | 0xBu;
		object->state++;
	}
}

/* When its animation ends, waits 32 frames more. */
void car_doors_wait_for_animation(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
	{
		object->timer = 0x20u;
		object->state++;
	}
}

/* Shakes up and down for 8 frames, then lets its enemies out and waits 54 frames. */
void car_doors_shake_and_unload(struct object *object)
{
	uint8_t timer_now = 0;

	timer_now = object->timer;
	if (timer_now >= 0x18u)
		object->z = (object->z & 0xFF00u) | ((timer_now & 1u) ^ (uint8_t)object->z);
	if (--object->timer != 0u)
		return;
	car_doors_let_out_enemies(object);
	object->timer = 0x36u;
	object->z &= 0xFF00u;
	object->state++;
}

/* Puts in the enemies of its door_spawns list (by spawn_list) that the players in the game call for,
   counting them in spawned (then 16 frames each). */
void car_doors_let_out_enemies(struct object *object)
{
	const uint8_t *record = NULL;
	uint32_t slot_found = 0;
	uint8_t fewest_players = 0;
	struct object *child = NULL;

	object->car_doors.spawned = 0u;
	record = door_spawn_lists[object->car_doors.spawn_list];
	for (;;)
	{
		fewest_players = *record;
		record++;
		if (fewest_players == 0x7Fu)
			break;
		if (fewest_players < ram.stage_player_count)
		{
			object->car_doors.spawned++;
			vector_spawn_child(object, &child, &slot_found, DATA_AT(struct child_object, record));
		}
		record += 8;
	}
	object->car_doors.spawned <<= 4;
}

/* When its frames run out, closes its doors with their sound, waiting 16 frames for each enemy it let
   out. */
void car_doors_close(struct object *object)
{
	if (--object->timer != 0u)
		return;
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	object->timer = object->car_doors.spawned;
	vector_queue_sound(SOUND_DOOR_OPENS);
	object->animation = ANIMATION_RESTART | 0xCu;
	object->state++;
}

/* When its frames run out, shows its doors closed; it can not be hit. */
void car_doors_closed(struct object *object)
{
	if (--object->timer == 0u)
	{
		object->animation = ANIMATION_RESTART | 0xDu;
		object->state++;
	}
	object->flags = OBJECT_SHOWN;
}

/* Shakes up and down for 8 frames. */
void car_doors_shake(struct object *object)
{
	uint8_t timer_now = 0;

	timer_now = object->timer;
	if (timer_now >= 0x18u)
		object->z = (object->z & 0xFF00u) | ((timer_now & 1u) ^ (uint8_t)object->z);
	if (--object->timer != 0u)
	{
		car_doors_idle();
		return;
	}
	object->z &= 0xFF00u;
	object->state++;
	car_doors_idle();
}

/* Its last step: nothing. */
void car_doors_idle(void)
{
}

/* Sets a glass door up with its entry in door_glass_openings (by its spawn list): where it opens and
   which list it lets out. */
void door_glass_start(struct object *object)
{
	const struct door_opening *opening = NULL;

	vector_object_setup(object, door_glass_setup);
	object->flags = OBJECT_SHOWN;
	opening = &door_glass_openings[object->door.spawn_list];
	object->door.open_x = opening->x;
	object->door.spawn_list = opening->list;
	object->attributes = 0u;
	object->state++;
}

/* Opens with its sound, hitting what it touches hard enough to knock a player down. */
void door_glass_open(struct object *object)
{
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	object->attack = HIT_FLING;
	vector_queue_sound(SOUND_DOOR_OPENS);
	object->animation = ANIMATION_RESTART | 0xAu;
	object->state++;
}

/* Lets out the glass door's list of enemies. */
void door_glass_let_out_enemies(struct object *object)
{
	object->door.spawned = 0u;
	door_let_out_list(object, door_glass_enemy_lists);
}

/* When its frames run out, closes. */
void door_glass_close(struct object *object)
{
	if (--object->timer == 0u)
	{
		object->animation = ANIMATION_RESTART | 0xBu;
		object->state++;
	}
}

/* Sets a shop door up with its entry in door_shop_openings: where it opens, how long it waits and which
   list it lets out. */
void door_shop_start(struct object *object)
{
	const struct door_opening *opening = NULL;

	vector_object_setup(object, door_shop_setup);
	object->flags = OBJECT_SHOWN;
	opening = &door_shop_openings[object->door.spawn_list];
	object->door.open_x = opening->x;
	object->timer = opening->wait;
	object->door.spawn_list = opening->list;
	object->attributes = 0u;
	object->state++;
}

/* When its wait runs out, opens with its sound, hitting what it touches. */
void door_shop_open(struct object *object)
{
	if (--object->timer != 0u)
		return;
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	object->attack = HIT_FLING;
	vector_queue_sound(SOUND_DOOR_OPENS);
	object->kind = KIND_POLICE_CAR_AND_DOORS;
	object->animation = ANIMATION_RESTART | 0x15u;
	object->attributes = (object->attributes & OBJECT_PRIORITY) | OBJECT_OWN_COLOUR | 3u;
	object->state++;
}

/* When its animation ends, it is gone. */
void door_shop_finish(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
		object->flags = OBJECT_FREE;
}

/* Lets out the shop door's list of enemies. */
void door_shop_let_out_enemies(struct object *object)
{
	object->door.spawned = 0u;
	door_let_out_list(object, door_shop_enemy_lists);
}

/* Sets a street door up with its entry in door_street_openings: where it opens and which list it lets
   out. */
void door_street_start(struct object *object)
{
	const struct door_opening *opening = NULL;

	vector_object_setup(object, door_street_setup);
	object->flags = OBJECT_SHOWN;
	opening = &door_street_openings[object->door.spawn_list];
	object->door.open_x = opening->x;
	object->door.spawn_list = opening->list;
	object->attributes = 0u;
	object->state++;
}

/* Waits until the door's x on the screen comes below the place it opens at. */
void door_wait_for_place(struct object *object)
{
	if (object->x < object->door.open_x)
		object->state++;
}

/* Opens with its sound, hitting what it touches. */
void door_street_open(struct object *object)
{
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	object->attack = HIT_FLING;
	vector_queue_sound(SOUND_DOOR_OPENS);
	object->animation = ANIMATION_RESTART | 0xFu;
	object->state++;
}

/* Goes on when its animation ends; it can not be hit any more. */
void door_wait_for_animation(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
		object->state++;
	object->flags = OBJECT_SHOWN;
}

/* Lets out the street door's list of enemies. */
void door_street_let_out_enemies(struct object *object)
{
	object->door.spawned = 0u;
	door_let_out_list(object, door_street_enemy_lists);
}

/* Puts in the enemies of the door's list (U, by spawn_list) that the players in the game call for, and
   waits 16 frames for each (24 if none). */
void door_let_out_list(struct object *object, const uint8_t **lists)
{
	const uint8_t *record = NULL;
	struct object *child = NULL;
	uint32_t slot_found = 0;
	uint8_t fewest_players = 0;

	record = lists[object->door.spawn_list];
	fewest_players = *record;
	record++;
	if (fewest_players == 0x7Fu)
	{
		object->timer = 0x18u;
		object->state++;
		return;
	}
	do
	{
		if (fewest_players < ram.stage_player_count)
		{
			object->door.spawned++;
			vector_spawn_child(object, &child, &slot_found, DATA_AT(struct child_object, record));
		}
		record += 8;
		fewest_players = *record;
		record++;
	} while (fewest_players != 0x7Fu);
	object->timer = object->door.spawned << 4;
	object->state++;
}

/* When its frames run out, closes. */
void door_street_close(struct object *object)
{
	if (--object->timer != 0u)
	{
		door_idle();
		return;
	}
	object->animation = ANIMATION_RESTART | 0x10u;
	object->state++;
	door_idle();
}

/* A door's last step: nothing. */
void door_idle(void)
{
}
