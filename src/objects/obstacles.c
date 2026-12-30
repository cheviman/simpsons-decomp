/**
 *    Name:        objects/obstacles.c
 *    Description: the obstacles: raising the floor, picked up, thrown and broken
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Runs the cemetery obstacle's breaking by its substep. */
void cemetery_obstacle_broken_steps(struct object *object)
{
	switch (object->action_step & 0x7Fu)
	{
	case CEMETERY_OBSTACLE_BREAK:
		cemetery_obstacle_break(object);
		return;
	case CEMETERY_OBSTACLE_VANISH:
		cemetery_obstacle_vanish(object);
		return;
	case CEMETERY_OBSTACLE_FOOD_FALL:
		cemetery_obstacle_food_fall(object);
		return;
	}
	unreachable();
}

/* Breaks the obstacle with its sound, gives the floor back, and either jumps out as food or vanishes. */
void cemetery_obstacle_break(struct object *object)
{
	uint32_t child_placed = 0;
	struct object *ignored16 = NULL;

	spawn_list_2_child(object, cemetery_obstacle_break_child, &ignored16, &child_placed);
	vector_queue_sound(SOUND_BURST);
	obstacle_restore_floor(object);
	if (object->cemetery_obstacle.holds_food == 0u)
	{
		object->timer = 0x10u;
		object->action_step++;
		return;
	}
	object->z_speed = 0x800;
	object->kind = KIND_FOOD;
	object->parameter = (object->parameter & 1u) << 1;
	object->animation = object->parameter | ANIMATION_RESTART;
	object->action_step = CEMETERY_OBSTACLE_FOOD_FALL;
}

/* Takes the broken obstacle away after 16 frames. */
void cemetery_obstacle_vanish(struct object *object)
{
	if (--object->timer == 0u)
		object->flags = OBJECT_FREE;
}

/* Lets the food fall and, on landing, turns the object into food lying on the floor. */
void cemetery_obstacle_food_fall(struct object *object)
{
	if (vector_apply_gravity(object))
	{
		object->type = OBJECT_TYPE_FOOD;
		object->state = 0u;
	}
}

/* Sets a cemetery obstacle up at the x its spawn's state picks, deciding by the players' scores whether
   it holds food. */
void cemetery_obstacle_start(struct object *object)
{
	vector_object_setup(object, cemetery_obstacle_setup);
	object->y -= 2;
	object->attributes = OBJECT_PRIORITY_1;
	object->cemetery_obstacle.holds_food = cemetery_obstacle_food[((ram.marge_score + ram.homer_score + ram.bart_score + ram.lisa_score) & 7u) * 8 + object->parameter];
	object->x = cemetery_obstacle_xs[object->parameter];
	object->state++;
}

/* Once on screen, raises the floor under it by 2 steps. */
void cemetery_obstacle_raise_floor(struct object *object)
{
	uint32_t left_caller = 0;

	if (X_BETWEEN(object->x, PAST_LEFT(0x40), PAST_RIGHT(-0x20)))
	{
		obstacle_raise_floor(object, 2u, &left_caller);
		if (left_caller == 0u)
			object->state++;
	}
}

/* Gives the floor back once the stage's boss is beaten. */
void cemetery_obstacle_wait_boss(struct object *object)
{
	if (ram.boss_beaten == 0u)
	{
		cemetery_obstacle_idle();
		return;
	}
	obstacle_restore_floor(object);
	object->state++;
	cemetery_obstacle_idle();
}

/* Does nothing. */
void cemetery_obstacle_idle(void)
{
}

/* Unused: sets up the obstacle (animation by its spawn's state) and raises the floor under it by 4
   steps. */
void heavy_obstacle_start(struct object *object)
{
	uint32_t left_caller = 0;

	vector_object_setup(object, heavy_obstacle_setup);
	object->attack = HIT_NONE;
	object->animation = object->parameter | ANIMATION_RESTART;
	object->parameter = object->animation + 1u;
	object->y -= 2;
	obstacle_raise_floor(object, 4u, &left_caller);
	if (left_caller == 0u)
	{
		object->state++;
		heavy_obstacle_idle();
		return;
	}
}

/* Unused: does nothing while the obstacle stands. */
void heavy_obstacle_idle(void)
{
}

/* Unused: runs the obstacle's smashing, then its end. */
void heavy_obstacle_hit_steps(struct object *object)
{
	switch (object->action & 0x7Fu)
	{
	case OBSTACLE_SMASH:
		obstacle_smash(object);
		return;
	case OBSTACLE_SMASH_END:
		obstacle_smash_end(object);
		return;
	}
	unreachable();
}

/* Turns the object into a smash with its sound, hurting the enemies it touches. */
void obstacle_smash(struct object *object)
{
	vector_queue_sound(SOUND_BURST);
	object->flags = OBJECT_SHOWN;
	object->x_speed = 0;
	vector_set_hit_box(object, obstacle_smash_box);
	object->kind = KIND_SMITHERS;
	object->animation = ANIMATION_RESTART | 0x22u;
	object->action++;
	check_hits_with_enemies(object);
}

/* When the smash's animation ends, takes the object away. */
void obstacle_smash_end(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
		object->flags = OBJECT_FREE;
}

/* Counts its timer down, then starts falling. */
void timed_throwable_wait(struct object *object)
{
	if (--object->timer != 0u)
	{
		timed_throwable_idle();
		return;
	}
	object->state = TIMED_THROWABLE_FALL;
	timed_throwable_idle();
}

/* Does nothing while it lies. */
void timed_throwable_idle(void)
{
}

/* Thrown: shows its flying animation and hurts the enemies it touches. */
void timed_throwable_throw(struct object *object)
{
	object->flags = OBJECT_SHOWN;
	object->carried = 0u;
	object->animation = (object->animation + 1u) | ANIMATION_RESTART;
	vector_set_hit_box(object, timed_throwable_throw_box);
	object->state++;
	check_hits_with_enemies(object);
}

/* Falls and, on landing, smashes with its sound. */
void timed_throwable_fall(struct object *object)
{
	if (vector_apply_gravity(object) == 0u)
		return;
	vector_queue_sound(SOUND_BURST);
	object->x_speed = 0;
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	vector_set_hit_box(object, obstacle_smash_box);
	object->kind = KIND_SMITHERS;
	object->animation = ANIMATION_RESTART | 0xAu;
	object->state++;
}

/* Takes the smash away when its animation ends. */
void timed_throwable_smash_end(struct object *object)
{
	object->flags = OBJECT_SHOWN;
	if (object->animation_flags & ANIMATION_ENDED)
		object->flags = OBJECT_FREE;
}

/* While carried, drops when the carrier is knocked down. */
void carried_obstacle_held(struct object *object)
{
	struct object *carrier = NULL;

	carrier = OBJECT(object->parent);
	if (carrier->state == ENEMY_REACT)
	{
		object->state = OBJECT_HURT;
		object->action = 0u;
	}
}

/* Starts the obstacle's flight when thrown. */
void carried_obstacle_thrown(struct object *object)
{
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_IN_AIR;
	object->state++;
}

/* Breaks the flying obstacle with its sound at a wall or a missing floor, else follows the floor's
   height and priority. */
void carried_obstacle_check_floor(struct object *object)
{
	uint32_t no_floor = 0;
	uint8_t floor_value = 0, value_ahead = 0;
	uint16_t height_ahead = 0;

	if (object->flags == OBJECT_FREE || (object->state & 0x80u) != 0u)
		return;
	vector_floor_at_offset(object, 0u, &floor_value, &no_floor);
	ram.thrown_cell_here = floor_value;
	if ((floor_value & 0x80u) != 0u)
	{
		object->x_speed = 0;
		object->y_speed = 0;
		object->state = OBJECT_BEATEN;
		object->flags = OBJECT_SHOWN;
		object->action = CARRIED_OBSTACLE_BREAK;
		vector_queue_sound(SOUND_CRASH);
		return;
	}
	object->floor_z = (object->floor_z & 0xFF00u) | ((floor_value & 0xFu) << 3);
	if (object->z != object->floor_z)
		object->flags |= OBJECT_IN_AIR;
	else
		object->flags &= ~OBJECT_IN_AIR;
	vector_floor_ahead(object, &value_ahead, &no_floor);
	ram.thrown_cell_ahead = value_ahead;
	if (value_ahead == ram.thrown_cell_here)
		return;
	if ((value_ahead & 0x80u) != 0u)
	{
		object->x_speed = 0;
		object->y_speed = 0;
		object->state = OBJECT_BEATEN;
		object->flags = OBJECT_SHOWN;
		object->action = CARRIED_OBSTACLE_BREAK;
		vector_queue_sound(SOUND_CRASH);
		return;
	}
	height_ahead = (ram.thrown_cell_ahead & 0xFu) << 3;
	if (height_ahead < (uint16_t)object->z)
	{
		ram.thrown_cell_priority = ram.thrown_cell_ahead & 0x30u;
		object->attributes = (object->attributes & ~OBJECT_PRIORITY) | ram.thrown_cell_priority;
		return;
	}
	object->x_speed = 0;
	object->y_speed = 0;
	object->state = OBJECT_BEATEN;
	object->flags = OBJECT_SHOWN;
	object->action = 0u;
	vector_queue_sound(SOUND_CRASH);
}

/* Sets up the obstacle with the animation its spawn's state gives, facing as its carrier. */
void carried_obstacle_start(struct object *object)
{
	struct object *carrier = NULL;

	vector_object_setup(object, carried_obstacle_setup);
	object->flags = OBJECT_SHOWN;
	object->animation = object->parameter | ANIMATION_RESTART;
	object->parameter = object->animation + 1u;
	carrier = OBJECT(object->parent);
	if ((carrier->attributes & OBJECT_FACES_LEFT) != 0u)
		object->attributes |= OBJECT_FACES_LEFT;
	object->timer = 8u;
	object->state++;
}

/* Runs the obstacle's breaking, then its end. */
void carried_obstacle_break_steps(struct object *object)
{
	switch (object->action & 0x7Fu)
	{
	case CARRIED_OBSTACLE_BREAK:
		obstacle_break(object);
		return;
	case CARRIED_OBSTACLE_BREAK_END:
		obstacle_break_end(object);
		return;
	}
	unreachable();
}

/* Stops the object and starts its breaking animation. */
void obstacle_break(struct object *object)
{
	object->x_speed = 0;
	object->z_speed = 0;
	object->animation = ANIMATION_RESTART;
	object->action++;
}

/* Takes the object away when its breaking animation ends. */
void obstacle_break_end(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
		object->flags = OBJECT_FREE;
}

/* Runs the dropped obstacle's fall and breaking, one step at a time. */
void carried_obstacle_drop_steps(struct object *object)
{
	switch (object->action & 0x7Fu)
	{
	case OBSTACLE_FALL_AND_BREAK:
		obstacle_fall_and_break(object);
		return;
	case CARRIED_OBSTACLE_DROP_OBSTACLE_BREAK:
		obstacle_break(object);
		return;
	case CARRIED_OBSTACLE_DROP_OBSTACLE_BREAK_END:
		obstacle_break_end(object);
		return;
	case THROWABLE_STOP_STEPS:
	case THROWABLE_STOP_STEPS_2:
		throwable_stop_steps(object);
		return;
	}
	unreachable();
}

/* Falls and, on landing, plays its sound and goes on to break. */
void obstacle_fall_and_break(struct object *object)
{
	if (vector_apply_gravity(object) == 0u)
		return;
	vector_queue_sound(SOUND_CRASH);
	object->action++;
}

/* While held, drops when the holder is hit. */
void tossed_obstacle_held(struct object *object)
{
	struct object *holder = NULL;

	holder = OBJECT(object->parent);
	if ((holder->state & 0x80u) != 0u)
	{
		object->state = OBJECT_HURT;
		object->action = 0u;
	}
}

/* After 8 frames, is tossed to the left. */
void tossed_obstacle_toss(struct object *object)
{
	if (--object->timer == 0u)
	{
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_IN_AIR;
		object->x_speed = -0x300;
		object->z_speed = 0x300;
		object->state++;
	}
}

/* Puts out the flying obstacle's hit box (stronger with 3 or more players) and its flying animation. */
void carried_obstacle_fly(struct object *object)
{
	vector_set_hit_box(object, carried_obstacle_fly_box);
	if (ram.player_count >= 3u)
		object->damage = 0x10u;
	object->animation = object->parameter | ANIMATION_RESTART;
	object->state++;
	face_movement(object);
}

/* Falls and, on landing, bounces up again with its sound. */
void carried_obstacle_bounce(struct object *object)
{
	if (vector_apply_gravity(object) == 0u)
		return;
	object->z_speed = 0x500;
	object->flags |= OBJECT_IN_AIR;
	vector_queue_sound(SOUND_CRASH);
	object->state++;
}

/* Falls and lands again with its sound. */
void carried_obstacle_land(struct object *object)
{
	if (vector_apply_gravity(object) == 0u)
		return;
	vector_queue_sound(SOUND_CRASH);
	object->state++;
}

/* Slides along the floor, falling again off an edge, and breaks once it stops. */
void carried_obstacle_slide(struct object *object)
{
	if (object->z != object->floor_z)
	{
		object->state--;
		object->flags |= OBJECT_IN_AIR;
	}
	if (object->x_speed == 0u)
	{
		object->state = OBJECT_BEATEN;
		object->action = 0u;
		object->flags = OBJECT_SHOWN;
	}
}

/* Stops a thrown object in flight when something hits it. */
void throwable_check_hit(struct object *object)
{
	if (object->state == THROWABLE_HURT_ENEMIES && (object->flags & OBJECT_WAS_HIT) != 0u)
	{
		object->state = OBJECT_HURT;
		object->action = 0u;
	}
}

/* Runs a throwable's end: the stop, then its last step. */
void throwable_stop_steps(struct object *object)
{
	switch (object->action & 0x7Fu)
	{
	case THROWABLE_STOP:
		throwable_stop(object);
		return;
	case THROWABLE_STOP_END:
		throwable_stop_end(object);
		return;
	}
	unreachable();
}

/* Stops the throwable with a little hop and starts its end animation. */
void throwable_stop(struct object *object)
{
	object->flags = OBJECT_SHOWN;
	object->x_speed = 0;
	object->z_speed = 0x80;
	object->animation = ANIMATION_RESTART;
	object->action++;
}

/* Takes the throwable away when its end animation ends. */
void throwable_stop_end(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
		object->flags = OBJECT_FREE;
}

/* Sets up a throwable with the animation its spawn's state gives. */
void throwable_start(struct object *object)
{
	vector_object_setup(object, throwable_setup);
	object->shadow_player = 2u;
	object->animation = object->parameter | ANIMATION_RESTART;
	object->blocked++;
	object->state++;
}

/* Does nothing while the throwable lies or is carried. */
void throwable_lie(void)
{
}

/* Picked up: marks it carried. */
void throwable_pick_up(struct object *object)
{
	object->blocked = 0u;
	object->carried = 1u;
	object->flags = OBJECT_SHOWN;
	object->state--;
}

/* Thrown: shows its flying animation with its hit box, facing its way. */
void throwable_throw(struct object *object)
{
	object->flags = OBJECT_SHOWN;
	object->carried = 0u;
	object->animation = (object->animation + 1u) | ANIMATION_RESTART;
	vector_set_hit_box(object, throwable_throw_box);
	object->state++;
	face_movement(object);
	throwable_hurt_enemies(object);
}

/* Hurts the enemies the flying throwable touches. */
void throwable_hurt_enemies(struct object *object)
{
	check_hits_with_enemies(object);
}

/* Bounces the throwable up and back after it hits something. */
void throwable_rebound(struct object *object)
{
	uint32_t no_floor = 0;
	uint8_t floor_value = 0;
	struct object *thrower = NULL;

	object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
	vector_set_hit_box(object, throwable_rebound_box);
	object->z_speed = 0x600;
	object->x_speed = 0x100;
	thrower = OBJECT(object->parent);
	if ((thrower->attributes & OBJECT_FACES_LEFT) == 0u)
		object->x_speed = -object->x_speed;
	vector_floor_at_offset(object, 0u, &floor_value, &no_floor);
	object->floor_z = (object->floor_z & 0xFF00u) | ((floor_value & 0xFu) << 3);
	object->animation = (object->animation + 1u) | ANIMATION_RESTART;
	object->state++;
}

/* Falls back to the floor, hurting enemies on the way up, then ends. */
void throwable_fall(struct object *object)
{
	if (vector_apply_gravity(object))
	{
		object->state = OBJECT_HURT;
		object->action = 0u;
		return;
	}
	if (object->z_speed < 0)
	{
		check_hits_with_enemies(object);
		return;
	}
}

/* Keeps a throwable on its floor (or its carrier's priority while carried), ending it when it goes off
   an edge. */
void throwable_follow_floor(struct object *object)
{
	uint32_t no_floor = 0;
	uint8_t floor_value = 0, value_ahead = 0;
	struct object *carrier = NULL;
	uint16_t height_ahead = 0;

	if (object->flags == OBJECT_FREE || object->blocked != 0u)
		return;
	if (object->carried != 0u)
	{
		carrier = OBJECT(object->parent);
		ram.thrown_cell_here = carrier->attributes & OBJECT_PRIORITY;
		object->attributes = (object->attributes & ~OBJECT_PRIORITY) | ram.thrown_cell_here;
		return;
	}
	vector_floor_at_offset(object, 0u, &floor_value, &no_floor);
	ram.thrown_cell_here = floor_value;
	if ((floor_value & 0x80u) != 0u)
	{
		object->x_speed = 0;
		object->state = 0xFEu;
		return;
	}
	object->floor_z = (object->floor_z & 0xFF00u) | ((floor_value & 0xFu) << 3);
	if (object->z != object->floor_z)
		object->flags |= OBJECT_IN_AIR;
	else
		object->flags &= ~OBJECT_IN_AIR;
	vector_floor_ahead(object, &value_ahead, &no_floor);
	ram.thrown_cell_ahead = value_ahead;
	if (value_ahead == ram.thrown_cell_here)
		return;
	if ((value_ahead & 0x80u) == 0u)
	{
		height_ahead = (ram.thrown_cell_ahead & 0xFu) << 3;
		if (height_ahead < (uint16_t)object->z)
		{
			ram.thrown_cell_priority = ram.thrown_cell_ahead & 0x30u;
			object->attributes = (object->attributes & ~OBJECT_PRIORITY) | ram.thrown_cell_priority;
			return;
		}
	}
	object->x_speed = 0;
	object->state = 0xFEu;
}

/* Sets an obstacle up by its spawn's state and, once on screen, raises the floor under it by its height. */
void obstacle_start(struct object *object)
{
	uint32_t left_caller = 0;

	if (object->action != 0u)
	{
		if (X_BETWEEN(object->x, PAST_LEFT(0x40), PAST_RIGHT(0)))
		{
			object->y -= 2;
			object->animation_flags = ANIMATION_DRAW_NOW;
			obstacle_raise_floor(object, object->obstacle.height, &left_caller);
			if (left_caller == 0u)
				object->state++;
		}
	}
	else
	{
		vector_object_setup(object, heavy_obstacle_setup);
		object->obstacle.height = obstacle_heights[object->parameter >> 1];
		object->animation = object->parameter | ANIMATION_RESTART;
		object->parameter = object->animation + 1u;
		if (object->carried != 0u)
		{
			object->state++;
			return;
		}
		object->action++;
		object->obstacle.floor_raised++;
	}
}

/* Runs the obstacle's smashing by its substep. */
void obstacle_smashed_steps(struct object *object)
{
	switch (object->action_step & 0x7Fu)
	{
	case OBSTACLE_SMASHED:
		obstacle_smashed(object);
		return;
	case OBSTACLE_SMASHED_END:
		obstacle_smashed_end(object);
		return;
	}
	unreachable();
}

/* Smashes the obstacle with its sound, giving the floor back, and starts its breaking animation. */
void obstacle_smashed(struct object *object)
{
	vector_queue_sound(SOUND_BURST);
	object->x_speed = 0;
	object->y_speed = 0;
	object->z_speed = 0;
	if (object->obstacle.floor_raised != 0u)
		obstacle_restore_floor(object);
	object->animation = ANIMATION_RESTART;
	object->action_step++;
}

/* Takes the smashed obstacle away when its animation ends. */
void obstacle_smashed_end(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
		object->flags = OBJECT_FREE;
}

/* Runs the knocked obstacle's knock and fall, hurting the enemies it touches. */
void obstacle_knocked_steps(struct object *object)
{
	switch (object->action & 0x7Fu)
	{
	case OBSTACLE_KNOCKED:
		obstacle_knocked(object);
		break;
	case OBSTACLE_KNOCKED_FALL:
		obstacle_knocked_fall(object);
		break;
	}
	check_hits_with_enemies(object);
}

/* Sends the obstacle sliding away from what hit it, with its hit box. */
void obstacle_knocked(struct object *object)
{
	struct object *hitter = NULL;

	if (object->obstacle.floor_raised != 0u)
		obstacle_restore_floor(object);
	object->flags = OBJECT_SHOWN;
	vector_set_hit_box(object, obstacle_knocked_box);
	object->animation = object->parameter | ANIMATION_RESTART;
	object->x_speed = 0x400;
	hitter = OBJECT(object->hit_by);
	if (object->x <= hitter->x)
		object->x_speed = -object->x_speed;
	object->action_step = 0u;
	object->action++;
}

/* Falls while sliding, hurting the enemies it touches. */
void obstacle_knocked_fall(struct object *object)
{
	vector_apply_gravity(object);
	check_hits_with_enemies(object);
}

/* Raises the 3 floor cells under the object by raise_steps; if they differ or would overflow, the object
   breaks instead. */
void obstacle_raise_floor(struct object *object, uint8_t raise_steps, uint32_t *p_left_caller)
{
	struct floor_cell *cell = NULL;
	uint8_t column = 0, old_cell = 0, raised_cell = 0;
	uint16_t floor_place = 0;
	uint32_t left_caller = 0;

	ram.floor_raise_height = raise_steps;
	floor_cell_under(object, &floor_place, &old_cell);
	object->obstacle.floor_cell = old_cell;
	object->obstacle.floor_column = floor_place;
	object->obstacle.floor_row = floor_place & 0xFFC0u;
	ram.floor_columns_left = 3u;
	column = object->obstacle.floor_column - 1u;
	ram.floor_raise_steps = column;
	for (;;)
	{
		column &= 0x3Fu;
		cell = FLOOR_CELL(object->obstacle.floor_row + column);
		if (cell->value != object->obstacle.floor_cell || AFTER(cell, 64)->value != object->obstacle.floor_cell)
		{
			object->state = OBJECT_BEATEN;
			left_caller = 1u;
			break;
		}
		column++;
		if (--ram.floor_columns_left != 0u)
			continue;
		ram.floor_columns_left = 3u;
		column = ram.floor_raise_steps;
		raised_cell = (object->obstacle.floor_cell & 0xFu) + ram.floor_raise_height;
		if (raised_cell >= 0x10u)
		{
			object->state = OBJECT_BEATEN;
			left_caller = 1u;
			break;
		}
		do
		{
			column &= 0x3Fu;
			cell = FLOOR_CELL(object->obstacle.floor_row + column);
			cell->value = raised_cell;
			column++;
		} while (--ram.floor_columns_left != 0u);
		object->obstacle.floor_raised++;
		left_caller = 0u;
		break;
	}
	*p_left_caller = left_caller;
}

/* Gives the 3 floor cells under the object their old value back. */
void obstacle_restore_floor(struct object *object)
{
	uint8_t column = 0, old_cell = 0;
	struct floor_cell *floor_place = NULL;

	column = object->obstacle.floor_column - 1u;
	old_cell = object->obstacle.floor_cell;
	for (ram.floor_columns_left = 3u; ram.floor_columns_left != 0u; ram.floor_columns_left--)
	{
		column &= 0x3Fu;
		floor_place = FLOOR_CELL(object->obstacle.floor_row + column);
		floor_place->value = old_cell;
		column++;
	}
	object->obstacle.floor_raised = 0u;
}

/* Gives the obstacle its standing hit box, raising the floor first if needed. */
void obstacle_settle(struct object *object)
{
	uint32_t left_caller = 0;

	if (object->carried != 0u || object->action != 0u)
	{
		vector_set_hit_box(object, obstacle_settle_box);
		object->state++;
		obstacle_lie();
		return;
	}
	obstacle_raise_floor(object, 4u, &left_caller);
	if (left_caller == 0u)
	{
		vector_set_hit_box(object, obstacle_settle_box);
		object->state++;
		obstacle_lie();
		return;
	}
}

/* Does nothing while the obstacle stands. */
void obstacle_lie(void)
{
}

/* Picked up: gives the floor under it back. */
void obstacle_pick_up(struct object *object)
{
	object->flags = OBJECT_SHOWN;
	obstacle_restore_floor(object);
	object->state--;
}

/* Thrown: puts out its hit box (or, already on the floor, smashes). */
void obstacle_throw(struct object *object)
{
	uint32_t no_floor = 0;
	uint8_t floor_value = 0;

	object->flags = OBJECT_SHOWN;
	vector_floor_at_offset(object, 0u, &floor_value, &no_floor);
	if ((uint8_t)object->z <= ((floor_value & 0xFu) << 3))
	{
		object->x_speed = 0;
		object->state = OBJECT_BEATEN;
		return;
	}
	vector_set_hit_box(object, obstacle_knocked_box);
	object->carried = 0u;
	object->state++;
	check_hits_with_enemies(object);
}

/* Flies until it lands, then bounces once more. */
void obstacle_fly(struct object *object)
{
	if (vector_apply_gravity(object))
	{
		object->z_speed = 0x400;
		object->animation = object->parameter | ANIMATION_RESTART;
		object->state = OBJECT_HURT;
		object->action = 1u;
	}
	check_hits_with_enemies(object);
}

/* Bounces the thrown obstacle up and back after it hits something. */
void obstacle_rebound(struct object *object)
{
	struct object *thrower = NULL;

	object->flags = OBJECT_SHOWN;
	object->carried = 0u;
	object->z_speed = 0x600;
	object->x_speed = 0x100;
	thrower = OBJECT(object->parent);
	if ((thrower->attributes & OBJECT_FACES_LEFT) == 0u)
		object->x_speed = -object->x_speed;
	object->state++;
}

/* Rises after the rebound; when it starts falling, puts its hit box back out. */
void obstacle_rebound_rise(struct object *object)
{
	vector_apply_gravity(object);
	if (object->z_speed >= 0)
		return;
	vector_set_hit_box(object, obstacle_knocked_box);
	object->state++;
	check_hits_with_enemies(object);
}

/* Falls and, on landing, bounces on the way it was going. */
void obstacle_rebound_fall(struct object *object)
{
	if (vector_apply_gravity(object) == 0u)
	{
		check_hits_with_enemies(object);
		return;
	}
	ram.rebound_x_speed_high = object->x_speed >> 8;
	object->x_speed = 0x400;
	if (ram.rebound_x_speed_high < 0)
		object->x_speed = -object->x_speed;
	object->z_speed = 0x400;
	object->animation = object->parameter | ANIMATION_RESTART;
	object->state = OBJECT_HURT;
	object->action = 1u;
	check_hits_with_enemies(object);
}

/* Unused: marks the obstacle not carried and falls; goes to the next state once it lands. */
void unused_obstacle_fall(struct object *object)
{
	object->carried = 0u;
	if (vector_apply_gravity(object))
		object->state++;
}

/* Unused: falls; the next state once it lands. */
void unused_obstacle_keep_falling(struct object *object)
{
	if (vector_apply_gravity(object))
		object->state++;
}

/* Unused: takes its first animation and goes to the next state. */
void unused_obstacle_show_animation_80(struct object *object)
{
	object->animation = ANIMATION_RESTART;
	object->state++;
}

/* Unused: removes the object when its animation ends. */
void unused_obstacle_vanish_at_animation_end(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
		object->flags = OBJECT_FREE;
}

/* Sets up the throwable that bounces once. */
void bouncing_throwable_start(struct object *object)
{
	vector_object_setup(object, bouncing_throwable_setup);
	object->bouncing_throwable.flight_count = 1u;
	object->blocked++;
	object->state++;
	bouncing_throwable_lie();
}

/* Does nothing while it lies or is carried. */
void bouncing_throwable_lie(void)
{
}

/* Picked up: marks it carried (hidden for one kind of carrier). */
void bouncing_throwable_pick_up(struct object *object)
{
	object->blocked = 0u;
	object->carried = 1u;
	object->flags = OBJECT_SHOWN;
	if (object->bouncing_throwable.carrier_kind == 2u)
		object->flags = OBJECT_HIDDEN;
	object->state--;
}

/* Thrown: shows its flying animation with its hit box. */
void bouncing_throwable_throw(struct object *object)
{
	object->flags = OBJECT_SHOWN;
	object->carried = 0u;
	object->animation = (object->animation + 1u) | ANIMATION_RESTART;
	vector_set_hit_box(object, bouncing_throwable_throw_box);
	object->state++;
	face_movement(object);
	check_hits_with_enemies(object);
}

/* Flies, bouncing once on landing, hurting the enemies it touches. */
void bouncing_throwable_fly(struct object *object)
{
	if (vector_apply_gravity(object) && object->bouncing_throwable.flight_count != 0u)
	{
		object->bouncing_throwable.flight_count--;
		object->z_speed = 0x200;
		object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
	}
	check_hits_with_enemies(object);
}

/* Sets up a hidden Dreamland obstacle: its animation, its wait and its x. */
void dreamland_obstacle_start(struct object *object)
{
	const struct obstacle_drop *obstacle_drop = NULL;

	vector_object_setup(object, dreamland_obstacle_setup);
	object->flags = OBJECT_HIDDEN;
	object->floor_z = 0;
	object->attributes = OBJECT_PRIORITY_1;
	obstacle_drop = &dreamland_obstacle_drops[object->parameter];
	object->dreamland_obstacle.drop_animation = obstacle_drop->animation;
	object->animation = object->dreamland_obstacle.drop_animation;
	object->parameter = object->dreamland_obstacle.drop_animation;
	object->timer = obstacle_drop->wait;
	object->x = obstacle_drop->x;
	object->blocked++;
	object->state++;
	dreamland_obstacle_idle();
}

/* Does nothing while it lies. */
void dreamland_obstacle_idle(void)
{
}

/* Runs the obstacle's throw-in by its substep. */
void dreamland_obstacle_drop_steps(struct object *object)
{
	switch (object->action_step & 0x7Fu)
	{
	case DREAMLAND_OBSTACLE_THROW_IN:
		dreamland_obstacle_throw_in(object);
		return;
	case DREAMLAND_OBSTACLE_LAND:
		dreamland_obstacle_land(object);
		return;
	case DREAMLAND_OBSTACLE_SETTLE:
		dreamland_obstacle_settle(object);
		return;
	}
	unreachable();
}

/* After its wait, is thrown in with its sound. */
void dreamland_obstacle_throw_in(struct object *object)
{
	if (--object->timer != 0u)
		return;
	vector_queue_sound(SOUND_FALL);
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_IN_AIR;
	object->x_speed = 0x300;
	object->z_speed = -0x100;
	object->action_step++;
}

/* Lands with its sound and stops. */
void dreamland_obstacle_land(struct object *object)
{
	if (vector_apply_gravity(object) == 0u)
		return;
	object->animation = object->dreamland_obstacle.drop_animation + 1u;
	vector_queue_sound(SOUND_THUD);
	object->x_speed = 0;
	object->action_step++;
}

/* When its landing animation ends, stands as an obstacle to pick up. */
void dreamland_obstacle_settle(struct object *object)
{
	object->flags = OBJECT_SHOWN;
	if ((object->animation_flags & ANIMATION_ENDED) == 0u)
		return;
	object->animation = object->dreamland_obstacle.drop_animation + 2u;
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	vector_set_hit_box(object, obstacle_settle_box);
	object->action = 0u;
	object->action_step = 0u;
	object->state = DREAMLAND_OBSTACLE_IDLE;
}

/* Picked up: shows its first animation again. */
void dreamland_obstacle_pick_up(struct object *object)
{
	object->flags = OBJECT_SHOWN;
	object->animation = object->dreamland_obstacle.drop_animation;
	object->state--;
}
