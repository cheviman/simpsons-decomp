/**
 *    Name:        enemies/ninja.c
 *    Description: stage 7's ninjas (types 32, 33, 3D), their way in, their actions and their star
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Sets a star-throwing ninja up with its behaviour ninja_thrower_behaviour. */
void ninja_thrower_setup(struct object *object)
{
	vector_object_setup(object, ninja_object_setup);
	object->behaviour = data_place(ninja_thrower_behaviour);
	object->attributes = (object->attributes & OBJECT_PRIORITY) | OBJECT_OWN_COLOUR | 6u;
	ninja_setup_common(object);
}

/* Sets a hand-to-hand ninja up with its behaviour ninja_fighter_behaviour. */
void ninja_fighter_setup(struct object *object)
{
	vector_object_setup(object, ninja_object_setup);
	object->behaviour = data_place(ninja_fighter_behaviour);
	object->attributes = (object->attributes & OBJECT_PRIORITY) | OBJECT_OWN_COLOUR | 6u;
	ninja_setup_common(object);
}

/* The ninja called away (step 6), by its action_step: it vanishes in smoke. */
void ninja_leave(struct object *object)
{
	switch (object->action_step & 0x7Fu)
	{
	case NINJA_LEAVE_START:
		ninja_leave_start(object);
		return;
	case NINJA_LEAVE_END:
		ninja_leave_end(object);
		return;
	}
}

/* Plays the ninja vanishing in a puff of smoke. */
void ninja_leave_start(struct object *object)
{
	object->animation = ANIMATION_RESTART | 0x15u;
	object->action_step++;
}

/* Frees the ninja's slot when the smoke ends. */
void ninja_leave_end(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
		object->flags = OBJECT_FREE;
}

/* Sets a ninja up with its behaviour and what all the ninjas share. */
void ninja_setup(struct object *object)
{
	vector_object_setup(object, ninja_object_setup);
	object->behaviour = data_place(ninja_behaviour);
	ninja_setup_common(object);
}

/* The ninjas' common setup: turned to the nearest player; state 0 fights at once, the others stay hidden
   for their way in. */
void ninja_setup_common(struct object *object)
{
	struct object *nearest_player = NULL;

	object->enemy_class = ENEMY_CLASS_GOON;
	nearest_player = vector_choose_nearest_player(object);
	vector_measure_target(object, nearest_player);
	object->ninja.vanishes = 1u;
	object->retarget_time = 0x10u;
	if (object->parameter == 0u)
	{
		object->parameter = 0u;
		object->state = ENEMY_THINK;
		return;
	}
	object->flags = OBJECT_HIDDEN;
	object->state++;
}

/* The ninja's way in, by its action_step (ninja_entrance_steps gives the step it starts at). */
void ninja_come_in(struct object *object)
{
	switch (object->action_step & 0x7Fu)
	{
	case NINJA_CHOOSE_ENTRANCE:
		ninja_choose_entrance(object);
		return;
	case NINJA_RUN_IN:
		ninja_run_in(object);
		return;
	case NINJA_RUN_IN_END:
		ninja_run_in_end(object);
		return;
	case NINJA_APPEAR:
	case NINJA_APPEAR_2:
		ninja_appear(object);
		return;
	case NINJA_APPEAR_END:
		ninja_appear_end(object);
		return;
	case NINJA_DROP_IN:
		ninja_drop_in(object);
		return;
	case NINJA_DROP_FORWARD:
		ninja_drop_forward(object);
		return;
	case NINJA_DROP_LAND:
		ninja_drop_land(object);
		return;
	case NINJA_LEAP_IN:
		ninja_leap_in(object);
		return;
	case NINJA_LEAP_FORWARD:
		ninja_leap_forward(object);
		return;
	case NINJA_LEAP_STOP_FORWARD:
	case NINJA_LEAP_STOP_FORWARD_2:
		ninja_leap_stop_forward(object);
		return;
	case NINJA_LEAP_LAND:
	case NINJA_LEAP_LAND_2:
		ninja_leap_land(object);
		return;
	case NINJA_RUN_AND_JUMP_IN:
		ninja_run_and_jump_in(object);
		return;
	case NINJA_JUMP_ONTO_LEDGE:
		ninja_jump_onto_ledge(object);
		return;
	case NINJA_JUMP_BACK:
		ninja_jump_back(object);
		return;
	case NINJA_SPLIT:
		ninja_split(object);
		return;
	case NINJA_SPLIT_MOVE:
		ninja_split_move(object);
		return;
	case NINJA_SPLIT_FLICKER:
		ninja_split_flicker(object);
		return;
	case NINJA_SPLIT_COPY:
		ninja_split_copy(object);
		return;
	case NINJA_WAIT_TO_STEP_OUT:
		ninja_wait_to_step_out(object);
		return;
	case NINJA_STEP_OUT:
		ninja_step_out(object);
		return;
	case NINJA_STEP_OUT_END:
		ninja_step_out_end(object);
		return;
	case NINJA_DASH_IN:
		ninja_dash_in(object);
		return;
	case NINJA_DASH_IN_END:
		ninja_dash_in_end(object);
		return;
	case NINJA_FALL_IN:
		ninja_fall_in(object);
		return;
	case NINJA_FALL_IN_LAND:
		ninja_fall_in_land(object);
		return;
	}
}

/* Takes the step the ninja's way in starts at from ninja_entrance_steps by its parameter. */
void ninja_choose_entrance(struct object *object)
{
	object->action_step = ninja_entrance_steps[object->parameter];
	object->parameter = 0u;
}

/* Shows the ninja running in at its player for 48 frames. */
void ninja_run_in(struct object *object)
{
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	object->timer = 0x30u;
	object->animation = ANIMATION_RESTART | 0x10u;
	object->x_speed = 0x200;
	if (object->target_direction >= 0x40u && object->target_direction < 0xC0u)
		object->x_speed = -object->x_speed;
	object->action_step++;
	face_movement(object);
}

/* Counts the run down, then lets the ninja fight. */
void ninja_run_in_end(struct object *object)
{
	if (--object->timer == 0u)
		object->state++;
}

/* Shows the ninja appearing in a puff of smoke, with its sound. */
void ninja_appear(struct object *object)
{
	object->flags = OBJECT_SHOWN;
	object->animation = ANIMATION_RESTART | 0x16u;
	object->action_step++;
	vector_queue_sound(SOUND_BURST);
}

/* When the smoke ends, makes the ninja hittable and lets it fight. */
void ninja_appear_end(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
	{
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
		object->state++;
	}
}

/* Shows the ninja coming down from the top, slowly, for 128 frames. */
void ninja_drop_in(struct object *object)
{
	object->flags = OBJECT_SHOWN;
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_2;
	object->animation = ANIMATION_RESTART | 0x26u;
	object->z_speed = 0x100;
	object->timer = 0x80u;
	object->action_step++;
}

/* Counts down, then moves the dropping ninja toward the front. */
void ninja_drop_forward(struct object *object)
{
	if (--object->timer == 0u)
	{
		object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_1;
		object->y_speed = -0x200;
		object->z_speed = 0x100;
		object->animation = ANIMATION_RESTART | 4u;
		object->action_step++;
	}
}

/* Pulls the ninja down onto the floor under it; when it lands it can be hit and fights. */
void ninja_drop_land(struct object *object)
{
	uint32_t no_floor = 0;
	uint8_t floor_value = 0;

	object->z_speed -= 0x20u;
	if (vector_check_landing(object))
	{
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
		object->y_speed = 0;
		object->state++;
		return;
	}
	if (object->y_speed == 0u)
		return;
	vector_floor_at_offset(object, 0u, &floor_value, &no_floor);
	if ((floor_value & 0x80u) == 0u)
	{
		object->floor_z = (object->floor_z & 0xFF00u) | ((floor_value & 0xFu) << 3);
		object->y_speed = 0;
	}
}

/* Shows the ninja leaping in high from behind. */
void ninja_leap_in(struct object *object)
{
	object->flags = OBJECT_SHOWN;
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_2;
	object->animation = ANIMATION_RESTART | 4u;
	object->z_speed = 0x600;
	object->action_step++;
}

/* Moves the leaping ninja toward the front. */
void ninja_leap_forward(struct object *object)
{
	object->y_speed = -0x200;
	ninja_leap_find_floor(object);
}

/* Takes the floor under the leaping ninja once it is below its height. */
void ninja_leap_find_floor(struct object *object)
{
	uint32_t no_floor = 0;
	uint8_t floor_value = 0;

	vector_floor_at_offset(object, 0u, &floor_value, &no_floor);
	if ((floor_value & 0x80u) != 0u)
	{
		ninja_leap_land(object);
		return;
	}
	floor_value = (floor_value & 0xFu) << 3;
	if ((uint8_t)object->z <= floor_value)
	{
		ninja_leap_stop_forward(object);
		return;
	}
	object->floor_z = (object->floor_z & 0xFF00u) | floor_value;
	object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_1;
	object->action_step++;
}

/* Stops the ninja's move toward the front and lets it fall. */
void ninja_leap_stop_forward(struct object *object)
{
	object->y_speed = 0;
	ninja_leap_land(object);
}

/* Pulls the ninja down until it lands crouching, then lets it fight. */
void ninja_leap_land(struct object *object)
{
	object->z_speed -= 0x20u;
	if (vector_check_landing(object))
	{
		object->animation = ANIMATION_RESTART | 0x1Eu;
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
		object->state++;
	}
}

/* Shows the ninja running in from the side for 32 frames. */
void ninja_run_and_jump_in(struct object *object)
{
	object->flags = OBJECT_SHOWN;
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_1;
	object->timer = 0x20u;
	object->animation = ANIMATION_RESTART | 0x10u;
	object->x_speed = 0x200;
	if (object->x >= 0xE0u)
		object->x_speed = -object->x_speed;
	object->action_step++;
	face_movement(object);
}

/* Counts the run down, then jumps the ninja up toward a floor 32 high. */
void ninja_jump_onto_ledge(struct object *object)
{
	if (--object->timer == 0u)
	{
		object->x_speed = 0;
		object->z_speed = 0x400;
		object->animation = ANIMATION_RESTART | 0x18u;
		object->floor_z = 0x20;
		object->action_step++;
	}
}

/* Moves the jumping ninja toward the back once it is high enough. */
void ninja_jump_back(struct object *object)
{
	if (object->z < 0x28u)
	{
		ninja_leap_find_floor(object);
		return;
	}
	object->y_speed = 0x400;
	ninja_leap_find_floor(object);
}

/* When its animation ends, puts in another ninja at its place; with no free slot it fights at once. */
void ninja_split(struct object *object)
{
	struct object *ignored_object_2 = NULL;
	uint32_t slot_found = 0;

	if ((object->animation_flags & ANIMATION_ENDED) == 0u)
		return;
	vector_spawn_child(object, &ignored_object_2, &slot_found, ninja_split_child);
	if (slot_found == 0u)
	{
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
		object->state++;
		return;
	}
	object->action_step++;
}

/* Moves the ninja right for 64 frames with a sound. */
void ninja_split_move(struct object *object)
{
	vector_queue_sound(SOUND_NINJA_SPLITS);
	object->timer = 0x40u;
	object->x_speed = 0x100;
	object->action_step++;
}

/* Flickers the ninja in and out of sight, then makes it hittable and lets it fight. */
void ninja_split_flicker(struct object *object)
{
	object->flags ^= OBJECT_SHOWN | OBJECT_INVULNERABLE;
	if (--object->timer == 0u)
	{
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
		object->state++;
	}
}

/* The ninja put in by another: shows it leaving the first one, moving left, flickering. */
void ninja_split_copy(struct object *object)
{
	object->flags = OBJECT_SHOWN;
	object->animation = ANIMATION_RESTART | 0x17u;
	object->timer = 0x40u;
	object->x_speed = -0x100;
	object->action_step--;
}

/* Waits 8 frames. */
void ninja_wait_to_step_out(struct object *object)
{
	object->timer = 8u;
	object->action_step++;
}

/* Counts down, then shows the ninja walking toward the front. */
void ninja_step_out(struct object *object)
{
	if (--object->timer == 0u)
	{
		object->flags = OBJECT_SHOWN;
		object->animation = ANIMATION_RESTART | 1u;
		object->y_speed = -0x100;
		object->action_step++;
	}
}

/* Once the ninja is on a floor, makes it hittable and lets it fight. */
void ninja_step_out_end(struct object *object)
{
	uint32_t no_floor = 0;
	uint8_t floor_value = 0;

	vector_floor_at_offset(object, 0u, &floor_value, &no_floor);
	if ((floor_value & 0x80u) == 0u)
	{
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
		object->state++;
	}
}

/* Shows the ninja dashing in at its player for three runs of its animation. */
void ninja_dash_in(struct object *object)
{
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	object->ninja.loops = 3u;
	object->animation = ANIMATION_RESTART | 0x22u;
	object->x_speed = 0x200;
	if (object->target_direction >= 0x40u && object->target_direction < 0xC0u)
		object->x_speed = -object->x_speed;
	object->action_step++;
	face_movement(object);
}

/* Counts the dash's runs down, then stops the ninja and lets it fight. */
void ninja_dash_in_end(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
	{
		if (--object->ninja.loops == 0u)
		{
			object->x_speed = 0;
			object->state++;
		}
	}
}

/* Shows the ninja falling in, facing the nearest player, onto the floor under it. */
void ninja_fall_in(struct object *object)
{
	uint32_t no_floor = 0;
	uint8_t floor_value = 0;
	struct object *nearest_player = NULL;

	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_IN_AIR;
	object->animation = ANIMATION_RESTART | 4u;
	nearest_player = vector_choose_nearest_player(object);
	vector_measure_target(object, nearest_player);
	vector_floor_at_offset(object, 0u, &floor_value, &no_floor);
	object->floor_z = (object->floor_z & 0xFF00u) | ((floor_value & 0xFu) << 3);
	object->action_step++;
	vector_face_direction(object);
}

/* Pulls the ninja down until it lands, then lets it fight. */
void ninja_fall_in_land(struct object *object)
{
	object->z_speed -= 0x20u;
	if (vector_check_landing(object))
		object->state++;
}

/* Starts the ninja's strike, turned to its player. */
void ninja_hop_strike_start(struct object *object)
{
	object->animation = ANIMATION_RESTART | 0x19u;
	object->action_step++;
	face_target(object);
}

/* On the marked frame, hops the ninja back with its attacking hit box. */
void ninja_hop_strike_hit(struct object *object)
{
	if ((object->animation_flags & ANIMATION_MARK) == 0u)
		return;
	object->action_step++;
	object->x_speed = 0x200;
	if ((object->attributes & OBJECT_FACES_LEFT) == 0u)
		object->x_speed = -object->x_speed;
	vector_set_hit_box(object, ninja_hop_strike_hit_box);
}

/* Starts the ninja's throw, turned to its player. */
void ninja_throw_start(struct object *object)
{
	object->animation = ANIMATION_RESTART | 0x12u;
	object->action_step++;
	face_target(object);
}

/* On the animation's marked frame, the ninja puts in its throwing star. */
void ninja_throw_release(struct object *object)
{
	uint32_t child_placed = 0;
	struct object *star = NULL;

	if ((object->animation_flags & ANIMATION_MARK) == 0u)
		return;
	object->action_step++;
	spawn_list_2_child(object, ninja_throw_release_child, &star, &child_placed);
}

/* Sets the star up on its thrower's floor, flying fast the way it faces. */
void ninja_star_setup(struct object *object)
{
	uint8_t next_floor_cell = 0;

	vector_object_setup(object, ninja_star_object_setup);
	next_floor_cell = object->next_floor_cell;
	if ((next_floor_cell & 0x80u) == 0u)
		object->floor_z = (object->floor_z & 0xFF00u) | ((next_floor_cell & 0xFu) << 3);
	object->x_speed = 0x400;
	if ((object->attributes & OBJECT_FACES_LEFT) != 0u)
		object->x_speed = -object->x_speed;
	object->state++;
	ninja_star_fly();
}

/* The star's flight: nothing to do, it moves by its speed. */
void ninja_star_fly(void)
{
}

/* Starts the ninja's slash, turned to its player. */
void ninja_slash_start(struct object *object)
{
	object->animation = ANIMATION_RESTART | 0x11u;
	object->action_step++;
	face_target(object);
}

/* On the marked frame, gives the ninja its attacking hit box. */
void ninja_slash_hit(struct object *object)
{
	if ((object->animation_flags & ANIMATION_MARK) == 0u)
		return;
	object->action_step++;
	vector_set_hit_box(object, ninja_hop_strike_hit_box);
}

/* Shows the ninja crouching for the wait ninja_attack_delays_by_players gives. */
void ninja_crouch(struct object *object)
{
	object->animation = ANIMATION_RESTART | 0x27u;
	object->timer = ninja_attack_delays_by_players[ram.player_count];
	object->action_step++;
}

/* Counts the crouch down, then starts the strike, turned to its player. */
void ninja_crouch_strike_start(struct object *object)
{
	if (--object->timer != 0u)
		return;
	object->animation = ANIMATION_RESTART | 0x24u;
	object->action_step++;
	face_target(object);
}

/* On the marked frame, gives the ninja its low attacking hit box. */
void ninja_crouch_strike_hit(struct object *object)
{
	if ((object->animation_flags & ANIMATION_MARK) == 0u)
		return;
	object->action_step++;
	vector_set_hit_box(object, ninja_crouch_strike_hit_box);
}

/* Gives the ninja back its plain hit box and ends the action when the attack ends. */
void ninja_attack_recover(struct object *object)
{
	vector_set_hit_box(object, ninja_body_box);
	object->action_step++;
	ninja_attack_end(object);
}

/* Ends the ninja's action when its animation ends. */
void ninja_attack_end(struct object *object)
{
	if ((object->animation_flags & ANIMATION_ENDED) == 0u)
		return;
	object->state = ENEMY_THINK;
	object->timer = 0u;
}

/* Crouches the ninja, turned to its player, keeping the direction to jump in. */
void ninja_jump_attack_start(struct object *object)
{
	struct object *target_player = NULL;

	object->animation = ANIMATION_RESTART | 0x1Au;
	face_target(object);
	target_player = OBJECT(object->target);
	vector_measure_target(object, target_player);
	object->ninja.jump_direction = object->target_direction;
	object->ninja.loops = 2u;
	object->action_step++;
}

/* When the crouch ends, jumps the ninja high toward its player. */
void ninja_jump_attack_take_off(struct object *object)
{
	if ((object->animation_flags & ANIMATION_ENDED) == 0u)
		return;
	object->animation = ANIMATION_RESTART | 0x18u;
	object->x_speed = 0x100;
	if (object->ninja.jump_direction >= 0x40u && object->ninja.jump_direction < 0xC0u)
		object->x_speed = -object->x_speed;
	object->z_speed = 0x600;
	object->action_step++;
}

/* Plays the jump's somersault twice, then the dive. */
void ninja_jump_attack_spin(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
	{
		if (--object->ninja.loops == 0u)
		{
			object->animation = ANIMATION_RESTART | 0x1Cu;
			object->action_step++;
			ninja_jump_attack_dive(object);
			return;
		}
	}
	ninja_jump_attack_dive(object);
}

/* Pulls the diving ninja down, with its attacking hit box on the marked frame; near the floor it lands. */
void ninja_jump_attack_dive(struct object *object)
{
	if ((uint16_t)(object->z - object->floor_z) >= 4u)
	{
		if ((object->animation_flags & ANIMATION_MARK) != 0u)
			vector_set_hit_box(object, ninja_jump_attack_dive_box);
	}
	else
	{
		object->animation = ANIMATION_RESTART | 0x1Du;
		vector_set_hit_box(object, ninja_body_box);
		object->action_step++;
	}
	ninja_jump_attack_land(object, object->z_speed - 0x20u);
}

/* Pulls the ninja down slowly. */
void ninja_jump_attack_fall(struct object *object)
{
	ninja_jump_attack_land(object, object->z_speed - 0x10u);
}

/* When the ninja lands, gives it back its plain hit box and ends the action. */
void ninja_jump_attack_land(struct object *object, int16_t z_speed)
{
	object->z_speed = z_speed;
	if (vector_check_landing(object) == 0u)
		return;
	vector_set_hit_box(object, ninja_body_box);
	object->animation = ANIMATION_RESTART | 0x1Du;
	object->state = ENEMY_THINK;
	object->timer = 0u;
}

/* Near its player leaps at him at once; otherwise starts running at him. */
void ninja_rush_start(struct object *object)
{
	uint16_t screen_offset = 0;

	object->ninja.bounced = 0u;
	screen_offset = object->x - PAST_LEFT(0);
	if (screen_offset >= SCREEN_SPAN(0, 0))
		object->ninja.bounced++;
	if (object->target_dx >= 0x80u)
	{
		object->animation = ANIMATION_RESTART | 0x22u;
		object->action_step++;
	}
	else
	{
		object->animation = ANIMATION_RESTART | 0x18u;
		object->z_speed = 0x500;
		object->action_step = NINJA_RUSH_LEAP;
	}
	face_target(object);
	object->x_speed = 0x200;
	if ((object->attributes & OBJECT_FACES_LEFT) != 0u)
		object->x_speed = -object->x_speed;
	object->timer = 3u;
}

/* Runs the ninja at its player; once near, leaps at him; after three runs of the animation gives up. */
void ninja_rush_run(struct object *object)
{
	if ((object->animation_flags & ANIMATION_ENDED) == 0u)
		return;
	if (object->target_dx >= 0x80u)
	{
		if (--object->timer == 0u)
			object->action_step = NINJA_RUSH_END;
		return;
	}
	object->z_speed = 0x500;
	object->animation = ANIMATION_RESTART | 0x18u;
	object->action_step++;
}

/* Pulls the leaping ninja down; it bounces once off the screen's edge, and when it lands it goes on with
   a slash. */
void ninja_rush_leap(struct object *object)
{
	object->z_speed -= 0x20u;
	if (vector_check_landing(object))
	{
		object->x_speed = 0;
		object->action = ATTACK_NINJA_SLASH;
		object->action_step = 0u;
		vector_set_hit_box(object, ninja_body_box);
		return;
	}
	if (object->ninja.bounced != 0u || X_BETWEEN(object->x, PAST_LEFT(-8), PAST_RIGHT(-8)))
		return;
	object->x_speed = -object->x_speed;
	object->z_speed = 0x200;
	object->animation = ANIMATION_RESTART | 4u;
	vector_set_hit_box(object, ninja_jump_attack_dive_box);
	object->ninja.bounced++;
	face_movement(object);
}

/* Ends the ninja's action when its animation ends. */
void ninja_rush_end(struct object *object)
{
	if ((object->animation_flags & ANIMATION_ENDED) == 0u)
		return;
	object->state = ENEMY_THINK;
	object->timer = 0u;
}

/* Starts the ninja vanishing in smoke. */
void ninja_vanish_start(struct object *object)
{
	object->animation = ANIMATION_RESTART | 0x15u;
	object->action_step++;
}

/* On the marked frame, makes the ninja unhittable with the smoke's sound. */
void ninja_vanish_puff(struct object *object)
{
	if ((object->animation_flags & ANIMATION_MARK) == 0u)
		return;
	object->flags = OBJECT_SHOWN;
	object->action_step++;
	vector_queue_sound(SOUND_BURST);
}

/* When the smoke ends, hides the ninja and moves it toward its player for 64 frames. */
void ninja_vanish_move(struct object *object)
{
	if ((object->animation_flags & ANIMATION_ENDED) == 0u)
		return;
	object->flags = OBJECT_HIDDEN;
	object->x_speed = 0x200;
	if (object->target_direction >= 0x40u && object->target_direction < 0xC0u)
		object->x_speed = -object->x_speed;
	object->timer = 0x40u;
	object->action_step++;
}

/* Counts the move down, then shows the ninja appearing in smoke, with its sound. */
void ninja_vanish_reappear(struct object *object)
{
	if (--object->timer != 0u)
		return;
	object->x_speed = 0;
	object->flags = OBJECT_SHOWN;
	object->animation = ANIMATION_RESTART | 0x16u;
	object->action_step++;
	vector_queue_sound(SOUND_BURST);
}

/* On the marked frame, makes the ninja hittable again. */
void ninja_vanish_solid(struct object *object)
{
	if ((object->animation_flags & ANIMATION_MARK) != 0u)
	{
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
		object->action_step++;
	}
}

/* Ends the action when the appearing animation ends. */
void ninja_vanish_end(struct object *object)
{
	if ((object->animation_flags & ANIMATION_ENDED) == 0u)
		return;
	object->state = ENEMY_THINK;
	object->timer = 0u;
}
