/**
 *    Name:        objects/fat_goon.c
 *    Description: the fat goons (kind 81): their setups, entrances and starts
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Sets a fat goon up: its sprite, hit box and life, facing the nearest player, the plain fat goon's
   behaviour. */
void fat_goon_setup(struct object *object)
{
	struct object *player = NULL;

	vector_object_setup(object, fat_goon_object_setup);
	object->attributes |= OBJECT_FACES_LEFT;
	object->enemy_class = ENEMY_CLASS_FAT_GOON;
	player = vector_choose_nearest_player(object);
	vector_measure_target(object, player);
	object->behaviour = data_place(fat_goon_behaviour);
	object->retarget_time = 0x10u;
}

/* Sets up the plain fat goon (with less life when its spawn's state is set) and lets it fight at once. */
void fat_goon_start(struct object *object)
{
	fat_goon_setup(object);
	if (object->parameter != 0u)
		object->vitality = 8u;
	object->parameter = 0u;
	object->state = ENEMY_THINK;
}

/* Unused: turns the object into a fat goon: its setup and behaviour, its old target's side given back,
   thinking as a fat goon. */
void unused_become_fat_goon(struct object *enemy)
{
	struct object *target = NULL;

	vector_object_setup(enemy, fat_goon_object_setup);
	if (enemy->enemy_class >= 0)
	{
		target = OBJECT(enemy->target);
		vector_enemy_leave_side(enemy, target);
	}
	enemy->enemy_class = ENEMY_CLASS_FAT_GOON;
	enemy->behaviour = data_place(fat_goon_behaviour);
	enemy->retarget_time = 0x10u;
	enemy->parameter = 0u;
	enemy->timer = 0u;
	enemy->type = 0xE;
	enemy->state = 2u;
}

/* Sets a fat goon up with the grabbing behaviour. */
void fat_goon_grabber_setup(struct object *object)
{
	fat_goon_base_setup(object);
	object->behaviour = data_place(fat_goon_grabber_setup_enemy_behaviour);
}

/* Sets up the grabbing fat goon and lets it fight at once. */
void fat_goon_grabber_start(struct object *object)
{
	fat_goon_grabber_setup(object);
	fat_goon_weaken(object);
	if (object->parameter != 0u)
		object->vitality = 8u;
	object->parameter = 0u;
	object->state = ENEMY_THINK;
}

/* Sets a fat goon up with the striking behaviour. */
void fat_goon_puncher_setup(struct object *object)
{
	fat_goon_base_setup(object);
	object->behaviour = data_place(fat_goon_puncher_setup_enemy_behaviour);
}

/* Sets up the striking fat goon and lets it fight at once. */
void fat_goon_puncher_start(struct object *object)
{
	fat_goon_puncher_setup(object);
	fat_goon_weaken(object);
	object->parameter = 0u;
	object->state = ENEMY_THINK;
}

/* Sets a fat goon up without a behaviour: its sprite, hit box and life, facing the nearest player. */
void fat_goon_base_setup(struct object *object)
{
	struct object *player = NULL;

	vector_object_setup(object, fat_goon_base_object_setup);
	object->retarget_time = 0x10u;
	object->attributes |= OBJECT_FACES_LEFT;
	object->enemy_class = ENEMY_CLASS_FAT_GOON;
	player = vector_choose_nearest_player(object);
	vector_measure_target(object, player);
}

/* Gives the fat goon less life when its spawn's state is set. */
void fat_goon_weaken(struct object *object)
{
	if (object->parameter != 0u)
		object->vitality = 8u;
}

/* Sets a fat goon up with the grabbing and body-slamming behaviour. */
void fat_goon_jumper_setup(struct object *object)
{
	fat_goon_base_setup(object);
	object->behaviour = data_place(fat_goon_jumper_setup_enemy_behaviour);
}

/* Sets up the grabbing and body-slamming fat goon and lets it fight at once. */
void fat_goon_jumper_start(struct object *object)
{
	fat_goon_jumper_setup(object);
	fat_goon_weaken(object);
	object->parameter = 0u;
	object->state = ENEMY_THINK;
}

/* Sets the fat goon with a mallet up on a fat goon's setup: its own sprites and a behaviour of heavy
   strikes only. */
void mallet_goon_setup(struct object *object)
{
	fat_goon_base_setup(object);
	fat_goon_weaken(object);
	object->kind = KIND_FAT_GOON_WITH_MALLET;
	object->behaviour = data_place(mallet_goon_setup_enemy_behaviour);
}

/* Sets up the fat goon with a mallet and lets it fight at once. */
void mallet_goon_start(struct object *object)
{
	mallet_goon_setup(object);
	fat_goon_weaken(object);
	object->parameter = 0u;
	object->state = ENEMY_THINK;
}

/* Sets up the fat goon that stands still, out of play. */
void fat_goon_waiting_start(struct object *object)
{
	fat_goon_setup(object);
	object->animation = ANIMATION_RESTART | 0x33u;
	object->entrance_pending = 1u;
	object->parameter = 0u;
	object->retarget_time = 0x10u;
	object->state++;
}

/* Keeps the standing fat goon out of play until it is hit or comes left of x 256, then lets it fight. */
void fat_goon_waiting(struct object *object)
{
	if ((object->flags & OBJECT_WAS_HIT) == 0u)
	{
		if (object->x < 0x100u)
		{
			object->entrance_pending = 0u;
			object->state++;
		}
		return;
	}
	object->entrance_pending = 0u;
	object->state++;
}

/* Sets up the dropping fat goon, shown at once. */
void fat_goon_drop_start(struct object *object)
{
	fat_goon_setup(object);
	object->flags = OBJECT_SHOWN;
	object->attributes = OBJECT_PRIORITY_2;
	object->animation = ANIMATION_RESTART | 0x33u;
	object->state++;
}

/* Runs the dropping fat goon's route by its substep. */
void fat_goon_drop_route_update(struct object *object)
{
	switch (object->action_step & 0x7Fu)
	{
	case FAT_GOON_DROP_FALL:
		fat_goon_drop_fall(object);
		return;
	case FAT_GOON_DROP_TAKE_ROUTE:
		fat_goon_drop_take_route(object);
		return;
	case FAT_GOON_DROP_WALK_UP_LEFT:
		fat_goon_drop_walk_up_left(object);
		return;
	case FAT_GOON_DROP_WALK_TO_FLOOR:
	case FAT_GOON_DROP_WALK_TO_FLOOR_2:
		fat_goon_drop_walk_to_floor(object);
		return;
	case FAT_GOON_DROP_WALK_RIGHT:
		fat_goon_drop_walk_right(object);
		return;
	case FAT_GOON_DROP_STOP:
		fat_goon_drop_stop(object);
		return;
	case FAT_GOON_DROP_FALL_AGAIN:
		fat_goon_drop_fall_again(object);
		return;
	case FAT_GOON_DROP_WALK_UP:
		fat_goon_drop_walk_up(object);
		return;
	}
}

/* Starts the fat goon falling for 96 frames. */
void fat_goon_drop_fall(struct object *object)
{
	object->z_speed = -0x100;
	object->timer = 0x60u;
	object->action_step++;
}

/* When the fall ends, takes its route by its spawn's state: the substep to go on with, the floor to walk
   to, the wait. */
void fat_goon_drop_take_route(struct object *object)
{
	const struct fat_goon_drop_route *fat_goon_drop_route = NULL;

	if (--object->timer == 0u)
	{
		object->z_speed = 0;
		fat_goon_drop_route = &fat_goon_drop_routes[object->parameter];
		object->fat_goon_drop.route_floor = fat_goon_drop_route->floor;
		object->action_step = fat_goon_drop_route->next_step;
		object->floor_z = (object->floor_z & 0xFF00u) | object->fat_goon_drop.route_floor;
		object->fat_goon_drop.route_wait = fat_goon_drop_route->wait;
	}
}

/* Starts the fat goon walking up and to the left. */
void fat_goon_drop_walk_up_left(struct object *object)
{
	object->x_speed = -0x80;
	object->y_speed = -0x80;
	object->animation = ANIMATION_RESTART | 0x11u;
	object->action_step++;
}

/* Walks until the floor under it is the route's floor, then lets the fat goon fight. */
void fat_goon_drop_walk_to_floor(struct object *object)
{
	uint32_t no_floor = 0;
	uint8_t cell = 0;

	vector_floor_at_offset(object, 0u, &cell, &no_floor);
	if (((cell & 0xFu) << 3) != object->fat_goon_drop.route_floor)
	{
		if (--object->fat_goon_drop.route_wait == 0u)
			object->attributes = OBJECT_PRIORITY_1;
		return;
	}
	object->parameter = 0u;
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	object->state = ENEMY_THINK;
	object->timer = 0u;
}

/* Starts the fat goon walking right for 32 frames. */
void fat_goon_drop_walk_right(struct object *object)
{
	object->x_speed = 0x80;
	object->timer = 0x20u;
	object->action_step++;
}

/* Stops the fat goon after its walk and waits 96 frames. */
void fat_goon_drop_stop(struct object *object)
{
	if (--object->timer == 0u)
	{
		object->x_speed = 0;
		object->timer = 0x60u;
		object->action_step++;
	}
}

/* After the wait, starts the fat goon falling again. */
void fat_goon_drop_fall_again(struct object *object)
{
	if (--object->timer == 0u)
	{
		object->z_speed = -0x100;
		object->timer = 0x60u;
		object->action_step++;
	}
}

/* After the second fall, starts the fat goon walking up. */
void fat_goon_drop_walk_up(struct object *object)
{
	if (--object->timer == 0u)
	{
		object->y_speed = -0x80;
		object->z_speed = 0;
		object->animation = ANIMATION_RESTART | 0x11u;
		object->action_step++;
	}
}

/* Runs the steps of the fat goon that walks up onto any floor, by its substep. */
void fat_goon_entrance_to_floor_steps(struct object *object)
{
	switch (object->action_step & 0x7Fu)
	{
	case FAT_GOON_ENTRANCE_SHOW:
		fat_goon_entrance_show(object);
		return;
	case FAT_GOON_ENTRANCE_TO_FLOOR_WALK_OUT:
		fat_goon_entrance_walk_out(object);
		return;
	case FAT_GOON_REACH_ANY_FLOOR:
		fat_goon_reach_any_floor(object);
		return;
	case FAT_GOON_ENTRANCE_TO_FLOOR_END:
		fat_goon_entrance_end(object);
		return;
	}
}

/* Shows the fat goon with the first sprite priority. */
void fat_goon_entrance_show(struct object *object)
{
	object->flags = OBJECT_SHOWN;
	object->attributes = OBJECT_PRIORITY_1;
	object->action_step++;
}

/* Waits until there is floor under the fat goon, then takes that floor's height and priority. */
void fat_goon_reach_any_floor(struct object *object)
{
	uint32_t no_floor = 0;
	uint8_t cell = 0;

	vector_floor_at_offset(object, 0u, &cell, &no_floor);
	if ((cell & 0x80u) == 0u)
	{
		ram.cell_seen = cell;
		object->next_floor_cell = cell;
		ram.priority_bits = cell & OBJECT_PRIORITY;
		object->attributes = (object->attributes & ~OBJECT_PRIORITY) | ram.priority_bits;
		object->floor_z = (object->floor_z & 0xFF00u) | ((ram.cell_seen & 0xFu) << 3);
		object->action_step++;
	}
}

/* Sets up the entering fat goon: its wait and attributes by its spawn's state. */
void fat_goon_entrance_start(struct object *object)
{
	fat_goon_setup(object);
	object->flags = OBJECT_SHOWN;
	object->animation = ANIMATION_RESTART | 0x11u;
	object->fat_goon_entrance.entrance_wait = fat_goon_entrances[object->parameter].wait;
	object->attributes = fat_goon_entrances[object->parameter].attributes;
	object->timer = 8u;
	object->state++;
}

/* Runs the steps of the fat goon stepping out onto the ground, by its substep. */
void fat_goon_entrance_steps(struct object *object)
{
	switch (object->action_step & 0x7Fu)
	{
	case FAT_GOON_ENTRANCE_APPEAR:
		fat_goon_entrance_appear(object);
		return;
	case FAT_GOON_ENTRANCE_POSE:
		fat_goon_entrance_pose(object);
		return;
	case FAT_GOON_ENTRANCE_POSE_END:
		fat_goon_entrance_pose_end(object);
		return;
	case FAT_GOON_ENTRANCE_WALK_OUT:
		fat_goon_entrance_walk_out(object);
		return;
	case FAT_GOON_ENTRANCE_REACH_GROUND:
		fat_goon_reach_ground(object);
		return;
	case FAT_GOON_ENTRANCE_END:
		fat_goon_entrance_end(object);
		return;
	}
}

/* Shows the fat goon; without a pose in its spawn's state it goes straight to walking out. */
void fat_goon_entrance_appear(struct object *object)
{
	object->flags = OBJECT_SHOWN;
	if ((object->parameter & 0x80u) == 0u)
	{
		object->action_step = FAT_GOON_ENTRANCE_WALK_OUT;
		return;
	}
	object->action_step++;
}

/* After its wait, starts the fat goon's pose. */
void fat_goon_entrance_pose(struct object *object)
{
	if (--object->fat_goon_entrance.entrance_wait == 0u)
	{
		object->animation = ANIMATION_RESTART | 0x31u;
		object->action_step++;
	}
}

/* When the pose ends, starts the walking animation. */
void fat_goon_entrance_pose_end(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
	{
		object->fat_goon_entrance.entrance_wait = 1u;
		object->animation = ANIMATION_RESTART | 0x11u;
		object->action_step++;
	}
}

/* After its wait, starts the fat goon walking up the screen. */
void fat_goon_entrance_walk_out(struct object *object)
{
	if (--object->fat_goon_entrance.entrance_wait == 0u)
	{
		object->y_speed = -0x100;
		object->action_step++;
	}
}

/* Sets up the fat goon that walks in for as many frames as its spawn's state says. */
void fat_goon_walk_in_start(struct object *object)
{
	fat_goon_setup(object);
	object->timer = object->parameter;
	object->parameter = 0u;
	object->state++;
}

/* Runs the steps of the walking-in fat goon by its substep, keeping its priority by the floor. */
void fat_goon_walk_in_steps(struct object *object)
{
	uint32_t no_floor = 0;
	uint8_t cell = 0;

	switch (object->action_step & 0x7Fu)
	{
	case FAT_GOON_WALK_IN_GO:
		fat_goon_walk_in_go(object);
		break;
	case FAT_GOON_WALK_IN_END:
		fat_goon_walk_in_end(object);
		break;
	}
	vector_floor_at_offset(object, 0u, &cell, &no_floor);
	if ((cell & 0x80u) == 0u)
	{
		ram.cell_seen = cell;
		ram.priority_bits = cell & OBJECT_PRIORITY;
		object->attributes = (object->attributes & ~OBJECT_PRIORITY) | ram.priority_bits;
		object->floor_z = (object->floor_z & 0xFF00u) | ((ram.cell_seen & 0xFu) << 3);
	}
}

/* Starts the fat goon walking towards its target. */
void fat_goon_walk_in_go(struct object *object)
{
	object->animation = ANIMATION_RESTART | 0x10u;
	object->x_speed = 0x200;
	if (object->target_direction >= 0x40u && object->target_direction < 0xC0u)
		object->x_speed = -object->x_speed;
	object->action_step++;
	vector_face_direction(object);
}

/* When the walk's frames run out, faces the nearest player and lets the fat goon fight. */
void fat_goon_walk_in_end(struct object *object)
{
	struct object *player = NULL;

	if (--object->timer != 0u)
		return;
	player = vector_choose_nearest_player(object);
	vector_measure_target(object, player);
	vector_set_walk_speed_by_direction(object, object->target_direction);
	vector_face_direction(object);
	object->state = ENEMY_THINK;
	object->timer = 0u;
}

/* Sets up the fat goon coming from the back of the stage, facing the nearest player. */
void fat_goon_from_back_start(struct object *object)
{
	struct object *player = NULL;

	fat_goon_setup(object);
	object->state++;
	object->animation = ANIMATION_RESTART | 3u;
	object->flags = OBJECT_SHOWN;
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_1;
	player = vector_choose_nearest_player(object);
	vector_measure_target(object, player);
	vector_face_direction(object);
}

/* Runs the steps of the fat goon coming from the back, by its substep. */
void fat_goon_from_back_steps(struct object *object)
{
	switch (object->action_step & 0x7Fu)
	{
	case FAT_GOON_FROM_BACK_PLACE:
		fat_goon_from_back_place(object);
		return;
	case FAT_GOON_FROM_BACK_WALK:
		fat_goon_from_back_walk(object);
		return;
	case FAT_GOON_FROM_BACK_WAIT:
		fat_goon_from_back_wait(object);
		return;
	}
}

/* Puts the fat goon at the back of the stage, at the x its spawn's state picks, walking down. */
void fat_goon_from_back_place(struct object *object)
{
	object->flags = OBJECT_SHOWN;
	object->x = fat_goon_from_back_xs[object->parameter];
	object->y = 0x40;
	object->y_speed = 0x100;
	object->action_step++;
}

/* Walks down until there is floor under it, facing its target every 8 frames. */
void fat_goon_from_back_walk(struct object *object)
{
	uint32_t no_floor = 0;
	uint8_t cell = 0;
	struct object *target = NULL;

	vector_floor_at_offset(object, 0u, &cell, &no_floor);
	if ((cell & 0x80u) == 0u)
	{
		object->next_floor_cell = cell;
		object->floor_z = (object->floor_z & 0xFF00u) | ((cell & 0xFu) << 3);
		object->parameter = 0u;
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
		object->timer = 0x20u;
		object->action_step++;
	}
	if ((ram.frame_count & 7u) != 0u)
		return;
	target = OBJECT(object->target);
	vector_measure_target(object, target);
	vector_face_direction(object);
}

/* Waits 32 frames on the floor facing its target, then lets the fat goon fight. */
void fat_goon_from_back_wait(struct object *object)
{
	struct object *target = NULL;

	if (--object->timer != 0u)
	{
		if ((ram.frame_count & 7u) != 0u)
			return;
		target = OBJECT(object->target);
		vector_measure_target(object, target);
		vector_face_direction(object);
		return;
	}
	object->state++;
}

/* Sets up the fat goon that carries an obstacle, walking for as many steps as its spawn's state says. */
void fat_goon_thrower_start(struct object *object)
{
	uint32_t no_floor = 0;
	uint8_t cell = 0;

	object->fat_goon_thrower.carry_time = object->parameter;
	fat_goon_setup(object);
	object->animation = ANIMATION_RESTART | 0x26u;
	vector_floor_at_offset(object, 0u, &cell, &no_floor);
	object->fat_goon_thrower.start_cell = cell;
	object->parameter = 0u;
	object->state++;
}

/* Runs the thrower's steps by its substep, stopping where the floor ahead changes. */
void fat_goon_thrower_steps(struct object *object)
{
	uint32_t no_floor = 0;
	uint8_t cell = 0;

	switch (object->action_step & 0x7Fu)
	{
	case FAT_GOON_THROWER_PICK_UP:
		fat_goon_thrower_pick_up(object);
		break;
	case FAT_GOON_THROWER_CARRY:
		fat_goon_thrower_carry(object);
		break;
	case FAT_GOON_THROWER_THROW:
		fat_goon_thrower_throw(object);
		break;
	case FAT_GOON_THROWER_END:
		fat_goon_thrower_end(object);
		break;
	}
	vector_floor_ahead(object, &cell, &no_floor);
	if (cell != object->fat_goon_thrower.start_cell)
	{
		object->x_speed = 0;
		object->y_speed = 0;
	}
}

/* Puts in the obstacle the fat goon carries on its head and starts it walking; without a free slot it
   fights at once. */
void fat_goon_thrower_pick_up(struct object *object)
{
	uint32_t slot_found = 0;
	uint8_t x_speed_high = 0;
	struct object *carried = NULL;

	object->timer = 0x40u;
	if (object->target_direction < 0x40u || object->target_direction >= 0xC0u)
		x_speed_high = 2u;
	else
		x_speed_high = 0xFFu;
	object->x_speed = x_speed_high << 8;
	vector_spawn_child(object, &carried, &slot_found, fat_goon_thrower_pick_up_child);
	if (slot_found == 0u)
	{
		object->state = ENEMY_THINK;
		object->timer = 0u;
		return;
	}
	object->fat_goon_thrower.carried_object = ADDRESS(carried);
	carried->parameter = object->fat_goon_thrower.carry_time;
	carried->carried = 1u;
	object->fat_goon_thrower.carry_time = 8u;
	object->action_step++;
}

/* Walks with the obstacle on its head, and starts the throw when its steps run out or the target is
   near. */
void fat_goon_thrower_carry(struct object *object)
{
	struct object *carried = NULL, *target = NULL;
	uint16_t screen_offset = 0;

	carried = OBJECT(object->fat_goon_thrower.carried_object);
	carried->carried = 1u;
	if ((carried->state & 0x80u) != 0u)
	{
		object->state = ENEMY_REACT;
		object->action = 0u;
		object->action_step = 0u;
		return;
	}
	target = vector_choose_nearest_player(object);
	vector_measure_target(object, target);
	if (--object->timer == 0u)
	{
		object->timer = 0x10u;
		if (--object->fat_goon_thrower.carry_time == 0u)
		{
			object->animation = ANIMATION_RESTART | 0x27u;
			object->timer = 0x10u;
			object->x_speed = 0;
			object->y_speed = 0;
			object->action_step++;
			vector_face_direction(object);
			return;
		}
		object->x_speed = 4;
		object->y_speed = 0x40;
		if ((object->target_direction & 0x80u) != 0u)
			object->y_speed = -object->y_speed;
	}
	carried = OBJECT(object->fat_goon_thrower.carried_object);
	carried->animation_flags |= ANIMATION_DRAW_NOW;
	carried->x = object->x;
	carried->y = object->y;
	carried->z = object->z + 0x44u;
	if (object->target_dy >= 0x10u)
	{
		vector_face_direction(object);
		return;
	}
	if (object->target_dx >= 0x60u)
	{
		vector_face_direction(object);
		return;
	}
	screen_offset = object->x - 0x60u;
	if (screen_offset >= 0x100u)
	{
		vector_face_direction(object);
		return;
	}
	object->animation = ANIMATION_RESTART | 0x27u;
	object->timer = 0x10u;
	object->x_speed = 0;
	object->y_speed = 0;
	object->action_step++;
	vector_face_direction(object);
}

/* At the throw's frame, sends the carried obstacle flying the way the fat goon faces. */
void fat_goon_thrower_throw(struct object *object)
{
	struct object *carried = NULL;

	if ((object->animation_flags & ANIMATION_MARK) == 0u)
		return;
	carried = OBJECT(object->fat_goon_thrower.carried_object);
	carried->state = 2u;
	carried->x_speed = 0x380;
	carried->z_speed = 0x100;
	if ((object->attributes & OBJECT_FACES_LEFT) != 0u)
		carried->x_speed = -carried->x_speed;
	object->timer = 0x20u;
	object->action_step++;
}

/* After the throw, waits 32 frames and lets the fat goon fight. */
void fat_goon_thrower_end(struct object *object)
{
	if (--object->timer != 0u)
		return;
	object->state = ENEMY_THINK;
	object->timer = 0u;
}

/* Waits until the fat goon is over the ground floor, then takes its priority and height. */
void fat_goon_reach_ground(struct object *object)
{
	uint32_t no_floor = 0;
	uint8_t cell = 0;

	vector_floor_at_offset(object, 0u, &cell, &no_floor);
	if ((cell & 0x80u) == 0u && (cell & 0xFu) == 0u)
	{
		ram.cell_seen = cell;
		object->next_floor_cell = cell;
		ram.priority_bits = cell & OBJECT_PRIORITY;
		object->attributes = (object->attributes & ~OBJECT_PRIORITY) | ram.priority_bits;
		object->floor_z = (object->floor_z & 0xFF00u) | ((ram.cell_seen & 0xFu) << 3);
		object->action_step++;
	}
}

/* After its last wait, stops the fat goon and lets it fight. */
void fat_goon_entrance_end(struct object *object)
{
	if (--object->timer == 0u)
	{
		object->parameter = 0u;
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
		object->x_speed = 0;
		object->y_speed = 0;
		object->state++;
	}
}

/* Sets up the hidden fat goon: its wait, its floor wait and the direction and speed it comes in by. */
void fat_goon_delayed_start(struct object *object)
{
	const struct delayed_start *delayed_start = NULL;

	fat_goon_puncher_setup(object);
	object->state++;
	object->animation = ANIMATION_RESTART | 2u;
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_2;
	object->flags = OBJECT_IN_AIR;
	delayed_start = &delayed_fat_goon_starts[object->parameter];
	object->fat_goon_delayed.appear_wait = delayed_start->wait;
	object->timer = delayed_start->floor_wait;
	object->fat_goon_delayed.direction = delayed_start->direction;
	object->fat_goon_delayed.speed = delayed_start->speed;
	object->parameter = 0u;
}

/* Runs the delayed fat goon's steps by its substep. */
void fat_goon_delayed_steps(struct object *object)
{
	switch (object->action_step & 0x7Fu)
	{
	case FAT_GOON_DELAYED_APPEAR:
		fat_goon_delayed_appear(object);
		return;
	case FAT_GOON_DELAYED_REACH_GROUND:
		fat_goon_reach_ground(object);
		return;
	case FAT_GOON_DELAYED_ENTRANCE_END:
		fat_goon_entrance_end(object);
		return;
	}
}

/* When its wait runs out, shows the fat goon and starts it moving by its direction and speed. */
void fat_goon_delayed_appear(struct object *object)
{
	if (--object->fat_goon_delayed.appear_wait != 0u)
		return;
	object->flags = OBJECT_SHOWN;
	vector_set_speed_by_direction(object, object->fat_goon_delayed.direction, object->fat_goon_delayed.speed);
	object->action_step++;
}

/* Sets up the fat goon coming down from far away, small and high, with the balloon it will let go of. */
void fat_goon_descent_start(struct object *object)
{
	uint32_t slot_found = 0;
	const struct descent_start *descent_start = NULL;
	struct object *child = NULL;

	fat_goon_setup(object);
	vector_spawn_child(object, &child, &slot_found, fat_goon_descent_child);
	if (slot_found == 0u)
	{
		object->timer = 0u;
		object->parameter = 0u;
		object->state = ENEMY_THINK;
		return;
	}
	object->fat_goon.carried_object = ADDRESS(child);
	object->animation = ANIMATION_RESTART | 0x2Fu;
	object->timer = 0x68u;
	descent_start = &fat_goon_descent_starts[object->parameter];
	object->x = descent_start->x;
	object->y = 0x60;
	object->z = 0xE0;
	object->x_speed = descent_start->x_speed;
	object->y_speed = 0x100;
	object->z_speed = -0x200;
	object->floor_z = 0;
	object->zoom_x = 0x10u;
	object->zoom_y = 0x10u;
	object->parameter = 0u;
	object->state++;
}

/* Runs the descending fat goon's steps by its substep, facing its target. */
void fat_goon_descent_steps(struct object *object)
{
	switch (object->action_step & 0x7Fu)
	{
	case FAT_GOON_DESCENT_FALL:
		fat_goon_descent_fall(object);
		break;
	case FAT_GOON_DESCENT_LAND:
		fat_goon_descent_land(object);
		break;
	}
	vector_face_direction(object);
}

/* Grows the fat goon as it comes nearer, and after its time lets the balloon go. */
void fat_goon_descent_fall(struct object *object)
{
	uint32_t no_floor = 0;
	uint8_t cell = 0, bigger_zoom = 0;
	struct object *balloon = NULL;

	vector_floor_at_offset(object, 0u, &cell, &no_floor);
	if ((cell & 0x80u) == 0u)
		object->floor_z = (object->floor_z & 0xFF00u) | ((cell & 0xFu) << 3);
	bigger_zoom = object->zoom_x + 1u;
	if (bigger_zoom <= 0x40u)
	{
		object->zoom_x = bigger_zoom;
		object->zoom_y = bigger_zoom;
		object->flags = OBJECT_SHOWN | OBJECT_ZOOMED | OBJECT_IN_AIR;
	}
	if (--object->timer == 0u)
	{
		object->y_speed = 0;
		balloon = OBJECT(object->fat_goon.carried_object);
		balloon->state = DESCENT_BALLOON_RELEASE;
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_IN_AIR;
		object->animation = ANIMATION_RESTART | 0x28u;
		object->action_step++;
	}
	vector_check_landing(object);
}

/* Falls to the floor, then faces the nearest player and lets the fat goon fight. */
void fat_goon_descent_land(struct object *object)
{
	struct object *player = NULL;

	if (vector_apply_gravity(object) == 0u)
		return;
	player = vector_choose_nearest_player(object);
	vector_measure_target(object, player);
	vector_set_walk_speed_by_direction(object, object->target_direction);
	vector_face_direction(object);
	object->state = ENEMY_THINK;
	object->timer = 0u;
}

/* Sets up the fat goon coming in from a side of the cemetery, walking in. */
void fat_goon_jump_in_start(struct object *object)
{
	object->x = fat_goon_jump_in_xs[object->parameter & 0x7Fu];
	if ((object->parameter & 0x80u) != 0u)
		object->vitality = 1u;
	object->parameter = 0u;
	fat_goon_puncher_setup(object);
	object->flags = OBJECT_SHOWN;
	object->attributes = OBJECT_PRIORITY_2;
	object->animation = ANIMATION_RESTART | 0x10u;
	object->x_speed = 0x200;
	if (object->x >= 0xE0u)
		object->x_speed = -object->x_speed;
	object->state++;
	face_movement(object);
	object->z_speed = ram.cemetery_scroll_speed;
}

/* Runs the steps of the fat goon jumping in, by its substep. */
void fat_goon_jump_in_steps(struct object *object)
{
	switch (object->action_step & 0x7Fu)
	{
	case FAT_GOON_JUMP_IN_JUMP:
		fat_goon_jump_in_jump(object);
		return;
	case FAT_GOON_JUMP_IN_LAND:
		fat_goon_jump_in_land(object);
		return;
	}
}

/* Walks in until there is floor ahead, then jumps onto it. */
void fat_goon_jump_in_jump(struct object *object)
{
	uint32_t no_floor = 0;
	uint8_t cell = 0;

	vector_floor_ahead_x(object, &cell, &no_floor);
	ram.priority_bits = cell;
	object->floor_cell = cell;
	if ((cell & 0x80u) != 0u)
	{
		object->z_speed = ram.cemetery_scroll_speed;
		return;
	}
	object->floor_z = (object->floor_z & 0xFF00u) | ((cell & 0xFu) << 3);
	ram.priority_bits &= OBJECT_PRIORITY;
	object->attributes &= OBJECT_OWN_COLOUR | OBJECT_FACES_LEFT;
	object->z_speed = 0x400;
	object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
	object->animation = ANIMATION_RESTART | 4u;
	object->action_step++;
}

/* Lands, then finds the nearest player and fights. */
void fat_goon_jump_in_land(struct object *object)
{
	if (vector_apply_gravity(object) == 0u)
		return;
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	vector_choose_nearest_player(object);
	object->state = ENEMY_THINK;
}

/* Sets up the fat goon under the cemetery's floor, at the x its spawn's state picks. */
void fat_goon_from_below_start(struct object *object)
{
	object->x = fat_goon_from_below_xs[object->parameter];
	object->parameter = 0u;
	object->z = -0x80;
	fat_goon_grabber_setup(object);
	object->flags = OBJECT_SHOWN;
	object->attributes = OBJECT_PRIORITY_2;
	object->animation = ANIMATION_RESTART | 6u;
	object->floor_z = 0;
	if (object->x >= 0xE0u)
		object->attributes |= OBJECT_FACES_LEFT;
	object->z_speed = ram.cemetery_scroll_speed;
	object->state++;
}

/* Runs the steps of the fat goon coming up from below, by its substep. */
void fat_goon_from_below_steps(struct object *object)
{
	switch (object->action_step & 0x7Fu)
	{
	case FAT_GOON_FROM_BELOW_RISE:
		fat_goon_from_below_rise(object);
		return;
	case FAT_GOON_FROM_BELOW_LAND:
		fat_goon_from_below_land(object);
		return;
	}
}

/* Rises until out of the floor, then jumps out forward. */
void fat_goon_from_below_rise(struct object *object)
{
	int16_t z = 0;

	z = object->z;
	if (z < 0 || z < 0u)
	{
		object->z_speed = ram.cemetery_scroll_speed;
		return;
	}
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_1;
	object->z_speed = 0x400;
	object->x_speed = 0x200;
	if ((object->attributes & OBJECT_FACES_LEFT) != 0u)
		object->x_speed = -object->x_speed;
	object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
	object->animation = ANIMATION_RESTART | 4u;
	object->action_step++;
}

/* Lands, then finds the nearest player and fights. */
void fat_goon_from_below_land(struct object *object)
{
	if (vector_apply_gravity(object) == 0u)
		return;
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	vector_choose_nearest_player(object);
	object->state = ENEMY_THINK;
}
