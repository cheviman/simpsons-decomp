/**
 *    Name:        objects/bank_entries.c
 *    Description: each object bank's jump table: the handlers the object lists' dispatchers and the enemies' actions reach
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Runs a fat goon that grabs: its start, then the enemies' shared fight by its step. */
uint32_t fat_goon_grabber_update(struct object *object, uint8_t state)
{
	uint16_t ignored16 = 0;
	uint32_t ignored = 0, left_caller = 0;

	switch (state & 0x7Fu)
	{
	case 0:
		fat_goon_grabber_start(object);
		break;
	case 2:
		vector_enemy_think(object);
		break;
	case 3:
		vector_enemy_act(object, &ignored16, &ignored);
		break;
	case 4:
		vector_enemy_react(object, &ignored16, &ignored);
		break;
	case 5:
		vector_enemy_climb(object);
		break;
	}
	vector_enemy_take_special_hit(object, &ignored16, &left_caller);
	vector_remove_past_right_edge(object, ignored16);
	return left_caller;
}

/* Runs the kind 85 fighter (set up like a fat goon): its start, then the enemies' shared fight by its
   step. */
uint32_t kind_85_update(struct object *object, uint8_t state)
{
	uint16_t ignored16 = 0;
	uint32_t ignored = 0, left_caller = 0;

	switch (state & 0x7Fu)
	{
	case 0:
		kind_85_start(object);
		break;
	case 2:
		vector_enemy_think(object);
		break;
	case 3:
		vector_enemy_act(object, &ignored16, &ignored);
		break;
	case 4:
		vector_enemy_react(object, &ignored16, &ignored);
		break;
	case 5:
		vector_enemy_climb(object);
		break;
	}
	vector_enemy_take_special_hit(object, &ignored16, &left_caller);
	vector_remove_past_right_edge(object, ignored16);
	return left_caller;
}

/* Runs the police car by its step: drives in, stops, then reacts to the players' hits. */
uint16_t police_car_update(struct object *object, uint8_t state)
{
	uint32_t on_screen = 0;
	struct object *states = NULL;

	states = OBJECT(police_car_states_ADDRESS);
	switch (state & 0x7Fu)
	{
	case 0:
		states = OBJECT(police_car_start(object));
		break;
	case 1:
		police_car_drive_in(object);
		break;
	case 2:
		states = police_car_stopped(object, states);
		break;
	case 3:
		states = police_car_wait(object, states);
		break;
	case 4:
		states = police_car_leave(object, states);
		break;
	case 5:
		states = police_car_driving_off(object, states);
		break;
	case 0xFEu & 0x7Fu:
	case 0xFFu & 0x7Fu:
		states = OBJECT(police_car_hit_steps(object));
		break;
	}
	remove_off_screen(object, on_screen);
	return ADDRESS(states);
}

/* Runs enemy action 09: the fat goon walks up to its target and strikes. */
uint16_t fat_goon_walk_up_strike_update(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case 0:
		fat_goon_walk_up(object);
		return fat_goon_walk_up_strike_steps_ADDRESS;
	case 1:
		return fat_goon_walk_up_to_target(object, fat_goon_walk_up_strike_steps_ADDRESS);
	case 2:
		fat_goon_walk_up_swing(object);
		return fat_goon_walk_up_strike_steps_ADDRESS;
	case 3:
		fat_goon_walk_up_hit(object);
		return fat_goon_walk_up_strike_steps_ADDRESS;
	case 4:
		fat_goon_strike_recover(object);
		return fat_goon_walk_up_strike_steps_ADDRESS;
	case 5:
		fat_goon_strike_end(object);
		return fat_goon_walk_up_strike_steps_ADDRESS;
	}
	unreachable();
}

/* Runs enemy action 0A: the fat goon jumps and lands on its target. */
uint16_t fat_goon_body_slam_update(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case 0:
		fat_goon_body_slam_wind_up(object);
		return fat_goon_body_slam_steps_ADDRESS;
	case 1:
		fat_goon_body_slam_jump(object);
		return fat_goon_body_slam_steps_ADDRESS;
	case 2:
		fat_goon_body_slam_fall(object);
		return fat_goon_body_slam_steps_ADDRESS;
	case 3:
		fat_goon_body_slam_bounce(object);
		return fat_goon_body_slam_steps_ADDRESS;
	case 4:
		fat_goon_body_slam_end(object);
		return fat_goon_body_slam_steps_ADDRESS;
	}
	unreachable();
}

/* Runs enemy action 0B: the fat goon winds up and strikes (animation AB). */
uint16_t fat_goon_strike_update(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case 0:
		return fat_goon_strike_wind_up(object);
	case 1:
		fat_goon_strike_swing(object);
		return fat_goon_strike_steps_ADDRESS;
	case 2:
		fat_goon_strike_hit(object);
		return fat_goon_strike_steps_ADDRESS;
	case 3:
		fat_goon_strike_recover(object);
		return fat_goon_strike_steps_ADDRESS;
	case 4:
		fat_goon_strike_end(object);
		return fat_goon_strike_steps_ADDRESS;
	}
	unreachable();
}

/* Runs enemy action 0C: the fat goon winds up and strikes further out (animation A3). */
uint16_t fat_goon_reach_strike_update(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case 0:
		return fat_goon_strike_wind_up(object);
	case 1:
		fat_goon_reach_strike_swing(object);
		return fat_goon_reach_strike_steps_ADDRESS;
	case 2:
		fat_goon_reach_strike_hit(object);
		return fat_goon_reach_strike_steps_ADDRESS;
	case 3:
		fat_goon_strike_recover(object);
		return fat_goon_reach_strike_steps_ADDRESS;
	case 4:
		fat_goon_strike_end(object);
		return fat_goon_reach_strike_steps_ADDRESS;
	}
	unreachable();
}

/* Runs the fat goon that carries an obstacle in and throws it, then fights. */
uint32_t fat_goon_thrower_update(struct object *object, uint8_t state)
{
	uint16_t ignored16 = 0;
	uint32_t ignored = 0, left_caller = 0;

	switch (state & 0x7Fu)
	{
	case 0:
		fat_goon_thrower_start(object);
		break;
	case 1:
		fat_goon_thrower_steps(object);
		break;
	case 2:
		vector_enemy_think(object);
		break;
	case 3:
		vector_enemy_act(object, &ignored16, &ignored);
		break;
	case 4:
		vector_enemy_react(object, &ignored16, &ignored);
		break;
	case 5:
		vector_enemy_climb(object);
		break;
	}
	vector_enemy_take_special_hit(object, &ignored16, &left_caller);
	vector_remove_past_right_edge(object, ignored16);
	return left_caller;
}

/* Runs the fat goon that comes down from far away under a balloon, then fights. */
uint32_t fat_goon_descent_update(struct object *object, uint8_t state)
{
	uint16_t ignored16 = 0;
	uint32_t ignored = 0, left_caller = 0;

	switch (state & 0x7Fu)
	{
	case 0:
		fat_goon_descent_start(object);
		break;
	case 1:
		fat_goon_descent_steps(object);
		break;
	case 2:
		vector_enemy_think(object);
		break;
	case 3:
		vector_enemy_act(object, &ignored16, &ignored);
		break;
	case 4:
		vector_enemy_react(object, &ignored16, &ignored);
		break;
	case 5:
		vector_enemy_climb(object);
		break;
	}
	vector_enemy_take_special_hit(object, &ignored16, &left_caller);
	vector_remove_past_right_edge(object, ignored16);
	return left_caller;
}

/* Runs the balloon a descending fat goon lets go of, by its step. */
uint16_t descent_balloon_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case 0:
		return descent_balloon_start(object);
	case 1:
		descent_balloon_wait();
		return descent_balloon_states_ADDRESS;
	case 2:
		return descent_balloon_release(object);
	case 3:
		descent_balloon_fly_away(object);
		return descent_balloon_states_ADDRESS;
	}
	unreachable();
}

/* Runs the fat goon that walks in for a time and then fights. */
uint32_t fat_goon_walk_in_update(struct object *object, uint8_t state)
{
	uint16_t ignored16 = 0;
	uint32_t ignored = 0, left_caller = 0;

	switch (state & 0x7Fu)
	{
	case 0:
		fat_goon_walk_in_start(object);
		break;
	case 1:
		fat_goon_walk_in_steps(object);
		break;
	case 2:
		vector_enemy_think(object);
		break;
	case 3:
		vector_enemy_act(object, &ignored16, &ignored);
		break;
	case 4:
		vector_enemy_react(object, &ignored16, &ignored);
		break;
	case 5:
		vector_enemy_climb(object);
		break;
	}
	vector_enemy_take_special_hit(object, &ignored16, &left_caller);
	vector_remove_past_right_edge(object, ignored16);
	return left_caller;
}

/* Runs the fat goon that shows after a wait and moves onto the floor, then fights. */
uint32_t fat_goon_delayed_update(struct object *object, uint8_t state)
{
	uint16_t ignored16 = 0;
	uint32_t ignored = 0, left_caller = 0;

	switch (state & 0x7Fu)
	{
	case 0:
		fat_goon_delayed_start(object);
		break;
	case 1:
		fat_goon_delayed_steps(object);
		break;
	case 2:
		vector_enemy_think(object);
		break;
	case 3:
		vector_enemy_act(object, &ignored16, &ignored);
		break;
	case 4:
		vector_enemy_react(object, &ignored16, &ignored);
		break;
	case 5:
		vector_enemy_climb(object);
		break;
	}
	vector_enemy_take_special_hit(object, &ignored16, &left_caller);
	vector_remove_past_right_edge(object, ignored16);
	return left_caller;
}

/* Runs the fat goon that comes from the back of the stage, then fights. */
uint32_t fat_goon_from_back_update(struct object *object, uint8_t state)
{
	uint16_t ignored16 = 0;
	uint32_t ignored = 0, left_caller = 0;

	switch (state & 0x7Fu)
	{
	case 0:
		fat_goon_from_back_start(object);
		break;
	case 1:
		fat_goon_from_back_steps(object);
		break;
	case 2:
		vector_enemy_think(object);
		break;
	case 3:
		vector_enemy_act(object, &ignored16, &ignored);
		break;
	case 4:
		vector_enemy_react(object, &ignored16, &ignored);
		break;
	case 5:
		vector_enemy_climb(object);
		break;
	}
	vector_enemy_take_special_hit(object, &ignored16, &left_caller);
	vector_remove_past_right_edge(object, ignored16);
	return left_caller;
}

/* Runs enemy action 29: the fat goon backs into its target. */
uint16_t fat_goon_bump_update(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case 0:
		fat_goon_bump_wind_up(object);
		return fat_goon_bump_steps_ADDRESS;
	case 1:
		fat_goon_bump_move(object);
		return fat_goon_bump_steps_ADDRESS;
	case 2:
		fat_goon_bump_stop(object);
		return fat_goon_bump_steps_ADDRESS;
	case 3:
		fat_goon_bump_end(object);
		return fat_goon_bump_steps_ADDRESS;
	}
	unreachable();
}

/* Runs enemy action 0E: the strongest strike (hit box 7934), with sound 2000. */
uint16_t fat_goon_heavy_strike_update(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case 0:
		fat_goon_heavy_strike_swing(object);
		return fat_goon_heavy_strike_steps_ADDRESS;
	case 1:
		fat_goon_heavy_strike_hit(object);
		return fat_goon_heavy_strike_steps_ADDRESS;
	case 2:
		fat_goon_strike_recover(object);
		return fat_goon_heavy_strike_steps_ADDRESS;
	case 3:
		fat_goon_strike_end(object);
		return fat_goon_heavy_strike_steps_ADDRESS;
	}
	unreachable();
}

/* Runs enemy action 0D, whose first step does nothing, so the action never ends. */
uint16_t fat_goon_idle_action_update(uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case 0:
		break;
	}
	fat_goon_action_wait();
	return fat_goon_idle_action_steps_ADDRESS;
}

/* Runs the fat goon that walks up the screen into the stage, onto the ground, then fights. */
uint32_t fat_goon_entrance_update(struct object *object, uint8_t state)
{
	uint16_t ignored16 = 0;
	uint32_t ignored = 0, left_caller = 0;

	switch (state & 0x7Fu)
	{
	case 0:
		fat_goon_entrance_start(object);
		break;
	case 1:
		fat_goon_entrance_steps(object);
		break;
	case 2:
		vector_enemy_think(object);
		break;
	case 3:
		vector_enemy_act(object, &ignored16, &ignored);
		break;
	case 4:
		vector_enemy_react(object, &ignored16, &ignored);
		break;
	case 5:
		vector_enemy_climb(object);
		break;
	}
	vector_enemy_take_special_hit(object, &ignored16, &left_caller);
	vector_remove_past_right_edge(object, ignored16);
	return left_caller;
}

/* Runs the fat goon that drops in and walks a route to its floor, then fights. */
uint32_t fat_goon_drop_update(struct object *object, uint8_t state)
{
	uint16_t ignored16 = 0;
	uint32_t ignored = 0, left_caller = 0;

	switch (state & 0x7Fu)
	{
	case 0:
		fat_goon_drop_start(object);
		break;
	case 1:
		fat_goon_drop_route_update(object);
		break;
	case 2:
		vector_enemy_think(object);
		break;
	case 3:
		vector_enemy_act(object, &ignored16, &ignored);
		break;
	case 4:
		vector_enemy_react(object, &ignored16, &ignored);
		break;
	case 5:
		vector_enemy_climb(object);
		break;
	}
	vector_enemy_take_special_hit(object, &ignored16, &left_caller);
	vector_remove_past_right_edge(object, ignored16);
	return left_caller;
}

/* Runs a prop standing in the stage until the scroll takes it away. */
uint16_t prop_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case 0:
		return prop_start(object);
	case 1:
		prop_leave(object);
		return prop_states_ADDRESS;
	}
	unreachable();
}

/* Runs the kind B2 object that leaps off when its bear starts, by its step. */
uint16_t caged_gorilla_leaper_update(struct object *object, uint8_t state)
{
	uint32_t on_screen = 0;
	uint16_t states = 0;

	states = caged_gorilla_leaper_states_ADDRESS;
	switch (state & 0x7Fu)
	{
	case 0:
		states = ADDRESS(caged_gorilla_leaper_start(object));
		break;
	case 1:
		states = ADDRESS(caged_gorilla_leaper_jump(object));
		break;
	case 2:
		caged_gorilla_leaper_fall(object);
		break;
	case 3:
		caged_gorilla_leaper_crash(object);
		break;
	case 4:
		caged_gorilla_leaper_wait(object);
		break;
	case 5:
		caged_gorilla_leaper_vanish(object);
		break;
	case 6:
		caged_gorilla_leaper_idle();
		break;
	}
	remove_off_screen(object, on_screen);
	return states;
}

/* Runs a Krustyland door that opens to let out objects, by its step. */
uint16_t krustyland_door_update(struct object *object, uint8_t state)
{
	uint32_t on_screen = 0;
	uint16_t states = 0;

	states = krustyland_door_states_ADDRESS;
	switch (state & 0x7Fu)
	{
	case 0:
		states = krustyland_door_start(object);
		break;
	case 1:
		krustyland_door_wait_camera(object);
		break;
	case 2:
		states = ADDRESS(krustyland_door_open(object, OBJECT(states)));
		break;
	case 3:
		krustyland_door_opened(object);
		break;
	case 4:
		krustyland_door_close(object);
		break;
	case 5:
		krustyland_door_closed(object);
		break;
	}
	remove_off_screen(object, on_screen);
	return states;
}

/* Runs the fat goon that walks up the screen into the stage, onto any floor, then fights. */
uint32_t fat_goon_entrance_to_floor_update(struct object *object, uint8_t state)
{
	uint16_t ignored16 = 0;
	uint32_t ignored = 0, left_caller = 0;

	switch (state & 0x7Fu)
	{
	case 0:
		fat_goon_entrance_start(object);
		break;
	case 1:
		fat_goon_entrance_to_floor_steps(object);
		break;
	case 2:
		vector_enemy_think(object);
		break;
	case 3:
		vector_enemy_act(object, &ignored16, &ignored);
		break;
	case 4:
		vector_enemy_react(object, &ignored16, &ignored);
		break;
	case 5:
		vector_enemy_climb(object);
		break;
	}
	vector_enemy_take_special_hit(object, &ignored16, &left_caller);
	vector_remove_past_right_edge(object, ignored16);
	return left_caller;
}

/* Runs the kind AB object that lets out an object each time it is hit, three times. */
uint16_t drink_vendor_update(struct object *object, uint8_t state)
{
	uint32_t on_screen = 0;
	uint16_t states = 0;

	states = drink_vendor_states_ADDRESS;
	switch (state & 0x7Fu)
	{
	case 0:
		states = drink_vendor_start(object);
		break;
	case 1:
		drink_vendor_wait_hit(object);
		break;
	case 2:
		states = ADDRESS(drink_vendor_let_out(object, OBJECT(states)));
		break;
	case 3:
		states = drink_vendor_wait_child(object, states);
		break;
	case 4:
		drink_vendor_rest(object);
		break;
	case 5:
		drink_vendor_done();
		break;
	}
	remove_off_screen(object, on_screen);
	return states;
}

/* Runs the kind AC object that drops food, by its step. */
uint16_t burger_eater_update(struct object *object, uint8_t state)
{
	uint32_t on_screen = 0;
	uint16_t states = 0;

	states = burger_eater_states_ADDRESS;
	switch (state & 0x7Fu)
	{
	case 0:
		states = burger_eater_start(object);
		break;
	case 1:
		burger_eater_wait();
		break;
	case 2:
		states = ADDRESS(burger_eater_drop_food(object));
		break;
	case 3:
		burger_eater_done();
		break;
	}
	remove_off_screen(object, on_screen);
	return states;
}

/* Runs the fat goon that stands out of play until it comes on screen or is hit, then fights. */
uint32_t fat_goon_waiting_update(struct object *object, uint8_t state)
{
	uint16_t ignored16 = 0;
	uint32_t ignored = 0, left_caller = 0;

	switch (state & 0x7Fu)
	{
	case 0:
		fat_goon_waiting_start(object);
		break;
	case 1:
		fat_goon_waiting(object);
		break;
	case 2:
		vector_enemy_think(object);
		break;
	case 3:
		vector_enemy_act(object, &ignored16, &ignored);
		break;
	case 4:
		vector_enemy_react(object, &ignored16, &ignored);
		break;
	case 5:
		vector_enemy_climb(object);
		break;
	}
	vector_enemy_take_special_hit(object, &ignored16, &left_caller);
	vector_remove_past_right_edge(object, ignored16);
	return left_caller;
}

/* Runs enemy action 38: the fat goon goes for its target, grabs it and squeezes. */
struct object *fat_goon_grab_update(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case 0:
		return fat_goon_grab_approach(object);
	case 1:
		return fat_goon_grab(object);
	case 2:
		return fat_goon_squeeze(object);
	case 3:
		return fat_goon_squeeze_again(object);
	}
	unreachable();
}

/* Runs a fat goon that strikes: its start, then the enemies' shared fight. */
uint32_t fat_goon_puncher_update(struct object *object, uint8_t state)
{
	uint16_t ignored16 = 0;
	uint32_t ignored = 0, left_caller = 0;

	switch (state & 0x7Fu)
	{
	case 0:
		fat_goon_puncher_start(object);
		break;
	case 2:
		vector_enemy_think(object);
		break;
	case 3:
		vector_enemy_act(object, &ignored16, &ignored);
		break;
	case 4:
		vector_enemy_react(object, &ignored16, &ignored);
		break;
	case 5:
		vector_enemy_climb(object);
		break;
	}
	vector_enemy_take_special_hit(object, &ignored16, &left_caller);
	vector_remove_past_right_edge(object, ignored16);
	return left_caller;
}

/* Runs the plain fat goon: its start, then the enemies' shared fight. */
uint32_t fat_goon_update(struct object *object, uint8_t state)
{
	uint16_t ignored16 = 0;
	uint32_t ignored = 0, left_caller = 0;

	switch (state & 0x7Fu)
	{
	case 0:
		fat_goon_start(object);
		break;
	case 2:
		vector_enemy_think(object);
		break;
	case 3:
		vector_enemy_act(object, &ignored16, &ignored);
		break;
	case 4:
		vector_enemy_react(object, &ignored16, &ignored);
		break;
	case 5:
		vector_enemy_climb(object);
		break;
	}
	vector_enemy_take_special_hit(object, &ignored16, &left_caller);
	vector_remove_past_right_edge(object, ignored16);
	return left_caller;
}

/* Runs the fat goon that jumps in from a side of the cemetery, then fights. */
uint32_t fat_goon_jump_in_update(struct object *object, uint8_t state)
{
	uint16_t ignored16 = 0;
	uint32_t ignored = 0, left_caller = 0;

	switch (state & 0x7Fu)
	{
	case 0:
		fat_goon_jump_in_start(object);
		break;
	case 1:
		fat_goon_jump_in_steps(object);
		break;
	case 2:
		vector_enemy_think(object);
		break;
	case 3:
		vector_enemy_act(object, &ignored16, &ignored);
		break;
	case 4:
		enemy_react_with_pits(object);
		break;
	case 5:
		vector_enemy_climb(object);
		break;
	}
	vector_enemy_take_special_hit(object, &ignored16, &left_caller);
	vector_remove_past_right_edge(object, ignored16);
	return left_caller;
}

/* Runs the fat goon that comes up from below the cemetery's floor, then fights. */
uint32_t fat_goon_from_below_update(struct object *object, uint8_t state)
{
	uint16_t ignored16 = 0;
	uint32_t ignored = 0, left_caller = 0;

	switch (state & 0x7Fu)
	{
	case 0:
		fat_goon_from_below_start(object);
		break;
	case 1:
		fat_goon_from_below_steps(object);
		break;
	case 2:
		vector_enemy_think(object);
		break;
	case 3:
		vector_enemy_act(object, &ignored16, &ignored);
		break;
	case 4:
		enemy_react_with_pits(object);
		break;
	case 5:
		vector_enemy_climb(object);
		break;
	}
	vector_enemy_take_special_hit(object, &ignored16, &left_caller);
	vector_remove_past_right_edge(object, ignored16);
	return left_caller;
}

/* Runs the stage event that holds the scroll while there are more enemies than its count. */
void scroll_lock_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case 0:
		scroll_lock_start(object);
		return;
	case 1:
		scroll_lock(object);
		return;
	}
}

/* Runs the stage event that holds the scroll and puts in waves of enemies, by its step. */
void enemy_waves_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case 0:
		enemy_waves_start(object);
		break;
	case 1:
		enemy_waves_spawn(object);
		break;
	case 2:
		enemy_waves_next(object);
		break;
	case 3:
		enemy_waves_end(object);
		break;
	}
	ram.camera_x_held--;
}

/* Runs the stage event that puts in objects and, once no enemy is left, two more goons. */
void cleared_wave_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case 0:
		cleared_wave_start(object);
		return;
	case 1:
		cleared_wave_wait(object);
		return;
	}
}

/* Runs a cemetery piece bobbing with the stage, gone out of its height range. */
uint16_t cemetery_piece_update(struct object *object, uint8_t state)
{
	uint16_t states = 0;

	states = cemetery_piece_states_ADDRESS;
	switch (state & 0x7Fu)
	{
	case 0:
		states = cemetery_piece_start(object);
		break;
	case 1:
		cemetery_piece_bob(object);
		break;
	}
	if ((uint16_t)(object->z + 0x80u) >= 0x120u)
		object->flags = 0u;
	return states;
}

/* Runs the kind AA object that stands still in stage 8. */
uint16_t poster_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case 0:
		return poster_start(object);
	case 1:
		poster_idle();
		return poster_states_ADDRESS;
	}
	unreachable();
}

/* Runs the kind AA objects of stage 7 that come in pairs, gone near the left edge. */
uint16_t poster_pair_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case 0:
		return ADDRESS(poster_pair_start(object));
	case 1:
		poster_pair_leave(object);
		return poster_pair_states_ADDRESS;
	}
	unreachable();
}

/* Runs the kind CB object that reacts to three hits, by its step. */
uint16_t bleeding_gums_murphy_update(struct object *object, uint8_t state)
{
	uint32_t on_screen = 0;
	uint16_t states = 0;

	states = bleeding_gums_murphy_states_ADDRESS;
	switch (state & 0x7Fu)
	{
	case 0:
		states = bleeding_gums_murphy_start(object);
		break;
	case 1:
		bleeding_gums_murphy_wait_hit(object);
		break;
	case 2:
		bleeding_gums_murphy_hit_end(object);
		break;
	case 3:
		bleeding_gums_murphy_rest(object);
		break;
	case 4:
		bleeding_gums_murphy_done();
		break;
	}
	remove_off_screen(object, on_screen);
	return states;
}

/* Runs the kind D1 piece flung off, shrinking until it vanishes. */
uint16_t dream_ball_fling_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case 0:
		return dream_ball_fling_start(object);
	case 1:
		dream_ball_fling_shrink(object);
		return dream_ball_fling_states_ADDRESS;
	}
	unreachable();
}

/* Runs the kind 0F scenery that writes its shape into the floor map as the scroll brings it in; nothing
   puts one in. */
uint16_t floor_blocker_update(struct object *object, uint8_t state)
{
	uint32_t on_screen = 0;
	uint16_t states = 0;

	states = floor_blocker_states_ADDRESS;
	switch (state & 0x7Fu)
	{
	case 0:
		states = floor_blocker_start(object);
		break;
	case 1:
		states = floor_blocker_steps(object);
		break;
	case 2:
		floor_blocker_wait();
		break;
	}
	remove_off_screen(object, on_screen);
	return states;
}

/* Runs the hat a goon with a hat throws: it flies out and back, hurting what it touches. */
uint16_t goon_hat_update(struct object *object, uint8_t state)
{
	uint16_t states = 0;
	uint16_t hat_x = 0;

	states = goon_hat_states_ADDRESS;
	switch (state & 0x7Fu)
	{
	case 0:
		states = goon_hat_throw_start(object);
		break;
	case 1:
		goon_hat_turn_back(object);
		break;
	case 2:
		states = ADDRESS(goon_hat_return(object, OBJECT(states)));
		break;
	case 3:
		goon_hat_done();
		break;
	case 0xFEu & 0x7Fu:
	case 0xFFu & 0x7Fu:
		states = goon_hat_burst_steps(object);
		break;
	}
	states = goon_hat_check_thrower(object, OBJECT(states));
	goon_hat_floor_priority(object);
	states = object_take_special_hit(object, states);
	hat_x = object->x;
	if (!X_BETWEEN(hat_x, PAST_LEFT(0x40), PAST_RIGHT(0x40)))
		object->flags = 0u;
	if ((int8_t)object->state < 0)
		return states;
	if ((object->timer & 3u) != 0u)
	{
		object->damage = 0u;
		object->attack = 0u;
		return states;
	}
	object->damage = 2u;
	object->attack = 1u;
	return states;
}

/* Unused: the handler of list 2's type 03, which does nothing; no object of that type is put in. */
void empty_child_type_03_handler(void)
{
}

/* Unused: the handler of list 2's type 04, which does nothing; no object of that type is put in. */
void empty_child_type_04_handler(void)
{
}

/* Runs a fat goon that grabs and body-slams: its start, then the enemies' shared fight. */
uint32_t fat_goon_jumper_update(struct object *object, uint8_t state)
{
	uint16_t ignored16 = 0;
	uint32_t ignored = 0, left_caller = 0;

	switch (state & 0x7Fu)
	{
	case 0:
		fat_goon_jumper_start(object);
		break;
	case 2:
		vector_enemy_think(object);
		break;
	case 3:
		vector_enemy_act(object, &ignored16, &ignored);
		break;
	case 4:
		vector_enemy_react(object, &ignored16, &ignored);
		break;
	case 5:
		vector_enemy_climb(object);
		break;
	}
	vector_enemy_take_special_hit(object, &ignored16, &left_caller);
	vector_remove_past_right_edge(object, ignored16);
	return left_caller;
}

/* Runs enemy action 3E: the fat goon walks away from its target for a while. */
uint16_t fat_goon_back_off_update(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case 0:
		fat_goon_back_off(object);
		return fat_goon_back_off_steps_ADDRESS;
	case 1:
		fat_goon_back_off_end(object);
		return fat_goon_back_off_steps_ADDRESS;
	}
	unreachable();
}

/* Runs the kind 9E object that puts in another object once the camera gets there. */
uint16_t moe_spawner_update(struct object *object, uint8_t state)
{
	uint32_t on_screen = 0;
	uint16_t states = 0;

	states = moe_spawner_states_ADDRESS;
	switch (state & 0x7Fu)
	{
	case 0:
		states = moe_spawner_start(object);
		break;
	case 1:
		states = ADDRESS(moe_spawner_put_in_object(object, OBJECT(states)));
		break;
	case 2:
		moe_spawner_wait();
		break;
	}
	remove_off_screen(object, on_screen);
	return states;
}

/* Runs a piece of stage 1's scenery that no one can walk into, gone once off screen. */
uint16_t solid_scenery_update(struct object *object, uint8_t state)
{
	uint16_t states = 0;

	states = solid_scenery_states_ADDRESS;
	switch (state & 0x7Fu)
	{
	case 0:
		states = solid_scenery_start(object);
		break;
	case 1:
		solid_scenery_idle();
		break;
	}
	if (!X_BETWEEN(object->x, PAST_LEFT(0x40), PAST_RIGHT(0x70)))
		object->flags = 0u;
	return states;
}

/* Runs a door of the police car, which lets goons out once the car has stopped. */
uint16_t police_car_door_update(struct object *object, uint8_t state)
{
	uint32_t on_screen = 0;
	uint16_t states = 0;

	states = police_car_door_states_ADDRESS;
	switch (state & 0x7Fu)
	{
	case 0:
		states = police_car_door_start(object);
		break;
	case 1:
		police_car_door_wait_car(object);
		break;
	case 2:
		states = police_car_door_open(object, states);
		break;
	case 3:
		police_car_door_vanish(object);
		break;
	case 4:
		police_car_door_idle();
		break;
	}
	remove_off_screen(object, on_screen);
	return states;
}

/* Runs the obstacle a fat goon carries and throws: carried, thrown, bouncing and breaking. */
uint16_t carried_obstacle_update(struct object *object, uint8_t state)
{
	uint16_t states = 0;
	uint16_t obstacle_x = 0, screen_offset = 0;

	states = carried_obstacle_states_ADDRESS;
	switch (state & 0x7Fu)
	{
	case 0:
		states = carried_obstacle_start(object);
		break;
	case 1:
		states = carried_obstacle_held(object);
		break;
	case 2:
		carried_obstacle_thrown(object);
		break;
	case 3:
		carried_obstacle_fly(object);
		break;
	case 4:
		carried_obstacle_bounce(object);
		break;
	case 5:
		carried_obstacle_land(object);
		break;
	case 6:
		carried_obstacle_slide(object);
		break;
	case 7:
	case 0xFEu & 0x7Fu:
		states = carried_obstacle_break_steps(object);
		break;
	case 8:
	case 0xFFu & 0x7Fu:
		states = carried_obstacle_drop_steps(object);
		break;
	}
	states = object_take_special_hit(object, states);
	carried_obstacle_check_floor(object);
	if (object->flags != 0u)
	{
		obstacle_x = object->x;
		screen_offset = obstacle_x - PAST_LEFT(0x30);
		if (screen_offset >= SCREEN_SPAN(0x30, 0x30))
			object->flags = 0u;
	}
	return states;
}

/* Runs the kind 0F scenery of stage 2 that sets its shape in the floor, then charges with two goons. */
uint16_t charging_scenery_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case 0:
		charging_scenery_start(object);
		break;
	case 1:
		charging_scenery_wait_shape(object);
		break;
	case 2:
		charging_scenery_wait_target(object);
		break;
	case 3:
		charging_scenery_charge(object);
		break;
	}
	switch (object->charging_scenery.part & 0x7Fu)
	{
	case 0:
		return charging_scenery_first_part(object);
	case 1:
		return charging_scenery_second_part(object, charging_scenery_parts_ADDRESS);
	case 2:
		return charging_scenery_last_part(object, charging_scenery_parts_ADDRESS);
	case 3:
		charging_scenery_part_wait();
		return charging_scenery_parts_ADDRESS;
	}
	unreachable();
}

/* Runs a piece flying off the platform scenery when it crashes. */
uint16_t scenery_debris_update(struct object *object, uint8_t state)
{
	uint32_t on_screen = 0;
	uint16_t states = 0;

	states = scenery_debris_states_ADDRESS;
	switch (state & 0x7Fu)
	{
	case 0:
		states = scenery_debris_start(object);
		break;
	case 1:
		scenery_debris_bounce(object);
		break;
	case 2:
		scenery_debris_land(object);
		break;
	case 3:
		scenery_debris_idle();
		break;
	}
	remove_off_screen(object, on_screen);
	return states;
}

/* Runs an obstacle that raises the floor under it and can be picked up, thrown and broken. */
void obstacle_update(struct object *object, uint32_t on_screen, uint16_t *p_states, uint32_t *p_left_caller)
{
	uint16_t states = (uint16_t)*p_states;
	uint8_t state = 0;

	on_screen = remove_off_screen(object, on_screen);
	if (on_screen)
	{
		states = obstacle_states_ADDRESS;
		switch (object->state & 0x7Fu)
		{
		case 0:
			obstacle_start(object, &states, p_left_caller);
			break;
		case 1:
			obstacle_settle(object, &states, p_left_caller);
			break;
		case 2:
			obstacle_lie();
			break;
		case 3:
			states = obstacle_pick_up(object);
			break;
		case 4:
			obstacle_throw(object);
			break;
		case 5:
			obstacle_fly(object);
			break;
		case 6:
			states = obstacle_rebound(object);
			break;
		case 7:
			obstacle_rebound_rise(object);
			break;
		case 8:
			obstacle_rebound_fall(object);
			break;
		case 0xFEu & 0x7Fu:
			states = obstacle_smashed_steps(object);
			break;
		case 0xFFu & 0x7Fu:
			states = obstacle_knocked_steps(object);
			break;
		}
		state = object->state;
		if ((int8_t)state >= 0 && state < 4u)
		{
			states = object_take_special_hit(object, states);
			if ((int8_t)object->state < 0)
			{
				ram.points_player_bits = object->points & 0x30u;
				object->shadow_player = (object->shadow_player & 0xCFu) | ram.points_player_bits;
			}
		}
		states = throwable_follow_floor(object, states);
	}
	*p_states = states;
}

/* Runs a small object lying in the stage that a player can pick up and throw at the enemies. */
uint16_t throwable_update(struct object *object, uint16_t list_1_handlers, uint32_t on_screen)
{
	uint16_t states = 0;

	on_screen = remove_off_screen(object, on_screen);
	if (on_screen == 0u)
		return list_1_handlers;
	states = throwable_states_ADDRESS;
	switch (object->state & 0x7Fu)
	{
	case 0:
		states = throwable_start(object);
		break;
	case 1:
	case 2:
		throwable_lie();
		break;
	case 3:
		throwable_pick_up(object);
		break;
	case 4:
		throwable_throw(object);
		break;
	case 5:
		throwable_hurt_enemies(object);
		break;
	case 6:
		states = throwable_rebound(object);
		break;
	case 7:
		throwable_fall(object);
		break;
	case 0xFEu & 0x7Fu:
	case 0xFFu & 0x7Fu:
		states = throwable_stop_steps(object);
		break;
	}
	if ((int8_t)object->state < 0 || object->state <= 2u)
		return throwable_follow_floor(object, states);
	states = object_take_special_hit(object, states);
	throwable_check_hit(object);
	return throwable_follow_floor(object, states);
}

/* Runs the kind 0F scenery of stage 1 that sets its shape in the floor as it scrolls in. */
uint16_t platform_scenery_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case 0:
		platform_scenery_start(object);
		break;
	case 1:
		platform_scenery_idle();
		break;
	case 2:
		platform_scenery_react(object);
		break;
	case 3:
		platform_scenery_clear_floor(object);
		break;
	case 4:
		platform_scenery_launch(object);
		break;
	case 5:
		platform_scenery_crash(object);
		break;
	case 6:
		platform_scenery_crash_wait(object);
		break;
	case 7:
		platform_scenery_vanish(object);
		break;
	}
	switch (object->platform_scenery.part & 0x7Fu)
	{
	case 0:
		return platform_scenery_second_part(object, platform_scenery_parts_ADDRESS);
	case 1:
		return platform_scenery_third_part(object, platform_scenery_parts_ADDRESS);
	case 2:
		return platform_scenery_fourth_part(object, platform_scenery_parts_ADDRESS);
	case 3:
		return platform_scenery_last_part(object, platform_scenery_parts_ADDRESS);
	case 4:
		platform_scenery_part_wait();
		return platform_scenery_parts_ADDRESS;
	case 0xFFu & 0x7Fu:
		return platform_scenery_first_part(object);
	}
	unreachable();
}

/* Runs a small piece that falls off the shaking scenery when it is hit from above. */
uint16_t shaken_bit_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case 0:
		return shaken_bit_start(object);
	case 1:
		shaken_bit_fall(object);
		return shaken_bit_states_ADDRESS;
	}
	unreachable();
}

/* Runs the scenery that shakes when a player hits it, dropping food five times. */
uint16_t shaking_scenery_update(struct object *object, uint8_t state)
{
	uint32_t on_screen = 0;
	uint16_t states = 0;

	states = shaking_scenery_states_ADDRESS;
	switch (state & 0x7Fu)
	{
	case 0:
		states = shaking_scenery_start(object);
		break;
	case 1:
		shaking_scenery_idle();
		break;
	case 0xFDu & 0x7Fu:
		states = shaking_scenery_hit_from_above_steps(object);
		break;
	case 0xFEu & 0x7Fu:
		states = shaking_scenery_shake_steps(object);
		break;
	case 0xFFu & 0x7Fu:
		states = shaking_scenery_hit_steps(object);
		break;
	}
	states = object_take_special_hit(object, states);
	states = ADDRESS(shaking_scenery_check_hit_from_above(object, OBJECT(states)));
	remove_off_screen(object, on_screen);
	return states;
}

/* Runs an obstacle that raises the floor by 4 steps; nothing puts one in. */
void heavy_obstacle_update(struct object *object, uint32_t on_screen, uint16_t *p_states, uint32_t *p_left_caller)
{
	uint16_t states = (uint16_t)*p_states;
	uint8_t state = 0;

	on_screen = remove_off_screen(object, on_screen);
	if (on_screen)
	{
		states = heavy_obstacle_states_ADDRESS;
		switch (object->state & 0x7Fu)
		{
		case 0:
			heavy_obstacle_start(object, &states, p_left_caller);
			break;
		case 1:
			heavy_obstacle_idle();
			break;
		case 2:
		case 3:
			states = heavy_obstacle_hit_steps(object);
			break;
		case 0xFEu & 0x7Fu:
			states = obstacle_smashed_steps(object);
			break;
		case 0xFFu & 0x7Fu:
			states = obstacle_knocked_steps(object);
			break;
		}
		states = object_take_special_hit(object, states);
		state = object->state;
		if ((int8_t)state < 0)
		{
			if (state == 0xFFu && (ram.frame_count & 0x1Fu) == 0u)
				vector_queue_sound(0x6500u);
			ram.points_player_bits = object->points & 0x30u;
			object->shadow_player = (object->shadow_player & 0xCFu) | ram.points_player_bits;
		}
		states = throwable_follow_floor(object, states);
	}
	*p_states = states;
}

/* Runs the kind 87 character that wanders near its device and runs to it when the device is hit. */
uint16_t woman_in_apron_update(struct object *object, uint8_t state)
{
	uint16_t home_distance = 0, states = 0;

	states = woman_in_apron_states_ADDRESS;
	switch (state & 0x7Fu)
	{
	case 0:
		states = woman_in_apron_start(object);
		break;
	case 1:
		woman_in_apron_stop(object);
		break;
	case 2:
		woman_in_apron_wander(object);
		break;
	case 3:
		states = woman_in_apron_run_to_device(object);
		break;
	case 4:
		states = woman_in_apron_reach_device(object);
		break;
	case 5:
		woman_in_apron_behind_device(object);
		break;
	case 6:
		woman_in_apron_come_back(object);
		break;
	case 7:
		woman_in_apron_back(object);
		break;
	}
	if (!X_BETWEEN(object->x, PAST_LEFT(0x40), PAST_RIGHT(0x40)))
	{
		object->flags = 0u;
		return states;
	}
	home_distance = object->x + ram.camera_x - object->woman_in_apron.home_x;
	if ((uint16_t)(home_distance >> 15 ? 0u - home_distance : home_distance) < 0x34u)
	{
		object->blocked = 0u;
		return states;
	}
	if (object->blocked != 0u)
		return states;
	object->blocked++;
	object->x_speed = -object->x_speed;
	face_movement(object);
	return states;
}

/* Runs the kind 95 character of stage 2 that flinches when hit and runs off when beaten. */
uint16_t rabbit_update(struct object *object, uint8_t state)
{
	uint32_t on_screen = 0;
	uint16_t states = 0;

	states = rabbit_states_ADDRESS;
	switch (state & 0x7Fu)
	{
	case 0:
		states = rabbit_start(object);
		break;
	case 1:
		rabbit_stand();
		break;
	case 0xFDu & 0x7Fu:
		rabbit_wait();
		break;
	case 0xFEu & 0x7Fu:
		rabbit_beaten(object);
		break;
	case 0xFFu & 0x7Fu:
		states = rabbit_hit_steps(object);
		break;
	}
	states = object_take_special_hit(object, states);
	remove_off_screen(object, on_screen);
	return states;
}

/* Runs the kind 87 character's device, which strikes when its keeper works it. */
uint16_t woman_in_apron_device_update(struct object *object, uint8_t state)
{
	uint32_t on_screen = 0;
	uint16_t states = 0;

	states = woman_in_apron_device_states_ADDRESS;
	switch (state & 0x7Fu)
	{
	case 0:
		states = woman_in_apron_device_start(object);
		break;
	case 1:
		states = woman_in_apron_device_wait_hit(object, states);
		break;
	case 2:
		woman_in_apron_device_idle();
		break;
	case 3:
		woman_in_apron_device_strike(object);
		break;
	case 4:
		woman_in_apron_device_strike_end(object);
		break;
	case 5:
		woman_in_apron_device_reset(object);
		break;
	case 6:
		woman_in_apron_device_reset_end(object);
		break;
	case 7:
		woman_in_apron_device_rest(object);
		break;
	}
	remove_off_screen(object, on_screen);
	return states;
}

/* Runs a throwable that smashes when it lands. */
uint16_t timed_throwable_update(struct object *object, uint8_t state)
{
	uint16_t states = 0;

	states = timed_throwable_states_ADDRESS;
	switch (state & 0x7Fu)
	{
	case 0:
		states = throwable_start(object);
		break;
	case 1:
		timed_throwable_wait(object);
		break;
	case 2:
		timed_throwable_idle();
		break;
	case 3:
		throwable_pick_up(object);
		break;
	case 4:
		timed_throwable_throw(object);
		break;
	case 5:
		throwable_hurt_enemies(object);
		break;
	case 6:
		states = throwable_rebound(object);
		break;
	case 7:
		timed_throwable_fall(object);
		break;
	case 8:
		timed_throwable_smash_end(object);
		break;
	case 0xFEu & 0x7Fu:
	case 0xFFu & 0x7Fu:
		states = heavy_obstacle_hit_steps(object);
		break;
	}
	if ((int8_t)object->state < 0 || object->state <= 2u)
		return throwable_follow_floor(object, states);
	states = object_take_special_hit(object, states);
	throwable_check_hit(object);
	return throwable_follow_floor(object, states);
}

/* Runs a cemetery obstacle that raises the floor and breaks when hit, some into food. */
void cemetery_obstacle_update(struct object *object, uint8_t state, uint16_t *p_states, uint32_t *p_left_caller)
{
	uint16_t states = 0;

	states = cemetery_obstacle_states_ADDRESS;
	switch (state & 0x7Fu)
	{
	case 0:
		states = cemetery_obstacle_start(object);
		break;
	case 1:
		cemetery_obstacle_raise_floor(object, &states, p_left_caller);
		break;
	case 2:
		states = cemetery_obstacle_wait_boss(object, states);
		break;
	case 3:
		cemetery_obstacle_idle();
		break;
	case 0xFEu & 0x7Fu:
	case 0xFFu & 0x7Fu:
		states = cemetery_obstacle_broken_steps(object);
		break;
	}
	states = object_take_special_hit(object, states);
	check_hits_with_enemies(object);
	states = object_take_special_hit(object, states);
	*p_states = states;
}

/* Unused: the handler of list 1's type 13, which does nothing; no object of that type is put in. */
void empty_object_type_13_handler(void)
{
}

/* Unused: the handler of list 1's type 14, which does nothing; no object of that type is put in. */
void empty_object_type_14_handler(void)
{
}

/* Runs the bird that rises, flutters and comes down as an object to pick up. */
uint16_t bird_item_update(struct object *object, uint8_t state)
{
	uint32_t on_screen = 0;
	uint16_t states = 0;

	states = bird_item_states_ADDRESS;
	switch (state & 0x7Fu)
	{
	case 0:
		states = bird_item_start(object);
		break;
	case 1:
		bird_item_rise(object);
		break;
	case 2:
		bird_item_flutter(object);
		break;
	case 3:
		bird_item_land(object);
		break;
	}
	remove_off_screen(object, on_screen);
	return states;
}

/* Runs the scenery that rises out of the stage once the camera reaches it. */
uint16_t rising_scenery_update(struct object *object, uint8_t state)
{
	uint32_t on_screen = 0;
	uint16_t states = 0;

	states = rising_scenery_steps_ADDRESS;
	switch (state & 0x7Fu)
	{
	case 0:
		states = rising_scenery_start(object);
		break;
	case 1:
		rising_scenery_wait_camera(object);
		break;
	case 2:
		rising_scenery_rise(object);
		break;
	}
	remove_off_screen(object, on_screen);
	return states;
}

/* Runs an obstacle held by another object, dropped when the holder is hit or tossed after a moment. */
uint16_t tossed_obstacle_update(struct object *object, uint8_t state)
{
	uint32_t on_screen = 0;
	uint16_t states = 0;

	states = tossed_obstacle_states_ADDRESS;
	switch (state & 0x7Fu)
	{
	case 0:
		states = carried_obstacle_start(object);
		break;
	case 1:
		states = tossed_obstacle_held(object);
		break;
	case 2:
		tossed_obstacle_toss(object);
		break;
	case 3:
		carried_obstacle_fly(object);
		break;
	case 4:
		carried_obstacle_bounce(object);
		break;
	case 5:
		carried_obstacle_land(object);
		break;
	case 6:
		carried_obstacle_slide(object);
		break;
	case 0xFEu & 0x7Fu:
		states = carried_obstacle_break_steps(object);
		break;
	case 0xFFu & 0x7Fu:
		states = carried_obstacle_drop_steps(object);
		break;
	}
	states = object_take_special_hit(object, states);
	carried_obstacle_check_floor(object);
	remove_off_screen(object, on_screen);
	return states;
}

/* Runs the kind 10 scenery of stage 4 that comes down and rewrites the floor under it. */
uint16_t moes_street_scenery_dropper_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case 0:
		return moes_street_scenery_dropper_start(object);
	case 1:
		moes_street_scenery_dropper_wait(object);
		return moes_street_scenery_dropper_states_ADDRESS;
	case 2:
		moes_street_scenery_dropper_come_down(object);
		return moes_street_scenery_dropper_states_ADDRESS;
	case 3:
		return moes_street_scenery_dropper_land(object, moes_street_scenery_dropper_states_ADDRESS);
	case 4:
		moes_street_scenery_dropper_idle();
		return moes_street_scenery_dropper_states_ADDRESS;
	}
	unreachable();
}

/* Runs the kind 10 scenery of stage 4 that rises away once the boss is beaten. */
uint16_t moes_street_scenery_riser_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case 0:
		return moes_street_scenery_riser_start(object);
	case 1:
		moes_street_scenery_riser_wait_boss(object);
		return moes_street_scenery_riser_states_ADDRESS;
	case 2:
		moes_street_scenery_riser_rise_slowly(object);
		return moes_street_scenery_riser_states_ADDRESS;
	case 3:
		moes_street_scenery_riser_rise_faster(object);
		return moes_street_scenery_riser_states_ADDRESS;
	case 4:
		moes_street_scenery_riser_stop(object);
		return moes_street_scenery_riser_states_ADDRESS;
	case 5:
		moes_street_scenery_riser_idle();
		return moes_street_scenery_riser_states_ADDRESS;
	}
	unreachable();
}

/* Runs an animal that runs across the stage, which a player can pick up and throw. */
uint16_t running_animal_update(struct object *object, uint8_t state)
{
	uint32_t on_screen = 0;
	uint16_t states = 0;

	states = running_animal_states_ADDRESS;
	switch (state & 0x7Fu)
	{
	case 0:
		states = running_animal_start(object);
		break;
	case 1:
		running_animal_run(object);
		break;
	case 2:
		running_animal_stop(object);
		break;
	case 3:
		running_animal_picked_up(object);
		break;
	case 4:
		running_animal_thrown(object);
		break;
	case 5:
		running_animal_hurt_enemies(object);
		break;
	case 6:
		running_animal_land(object);
		break;
	case 7:
		running_animal_idle();
		break;
	case 0xFEu & 0x7Fu:
	case 0xFFu & 0x7Fu:
		states = running_animal_hit_steps(object);
		break;
	}
	if ((int8_t)object->state < 0)
	{
		remove_off_screen(object, on_screen);
		return states;
	}
	face_movement(object);
	states = throwable_follow_floor(object, states);
	remove_off_screen(object, on_screen);
	return states;
}

/* Runs a rock of stage 5's gorge that breaks when hit. */
uint16_t gorge_rock_update(struct object *object, uint8_t state)
{
	uint32_t on_screen = 0;
	uint16_t states = 0;

	states = gorge_rock_states_ADDRESS;
	switch (state & 0x7Fu)
	{
	case 0:
		states = gorge_rock_start(object);
		break;
	case 1:
		gorge_rock_wait_hit(object);
		break;
	case 2:
		gorge_rock_break_end(object);
		break;
	}
	remove_off_screen(object, on_screen);
	return states;
}

/* Runs a boulder of stage 5's gorge that falls and bounces through the stage. */
uint16_t boulder_update(struct object *object, uint8_t state)
{
	uint32_t on_screen = 0;
	uint16_t states = 0;

	states = boulder_states_ADDRESS;
	switch (state & 0x7Fu)
	{
	case 0:
		states = boulder_start(object);
		break;
	case 1:
		boulder_wait(object);
		break;
	case 2:
		boulder_fall(object);
		break;
	case 3:
		boulder_bounce(object);
		break;
	case 4:
		boulder_fall_in_front(object);
		break;
	}
	remove_off_screen(object, on_screen);
	return states;
}

/* Runs a throwable that bounces once when it lands. */
uint16_t bouncing_throwable_update(struct object *object, uint8_t state)
{
	uint32_t on_screen = 0;
	uint16_t states = 0;

	states = bouncing_throwable_states_ADDRESS;
	switch (state & 0x7Fu)
	{
	case 0:
		states = bouncing_throwable_start(object);
		break;
	case 1:
	case 2:
		bouncing_throwable_lie();
		break;
	case 3:
		bouncing_throwable_pick_up(object);
		break;
	case 4:
		bouncing_throwable_throw(object);
		break;
	case 5:
		bouncing_throwable_fly(object);
		break;
	case 6:
		states = throwable_rebound(object);
		break;
	case 7:
		throwable_fall(object);
		break;
	case 0xFEu & 0x7Fu:
	case 0xFFu & 0x7Fu:
		states = throwable_stop_steps(object);
		break;
	}
	states = throwable_follow_floor(object, states);
	remove_off_screen(object, on_screen);
	return states;
}

/* Runs the object on the shaking scenery that falls off it when shaken and lets out a chaser. */
uint16_t shaken_object_update(struct object *object, uint8_t state)
{
	uint32_t on_screen = 0;
	uint16_t states = 0;

	states = shaken_object_states_ADDRESS;
	switch (state & 0x7Fu)
	{
	case 0:
		states = shaken_object_start(object);
		break;
	case 1:
		states = shaken_object_wait(object);
		break;
	case 2:
		shaken_object_fall(object);
		break;
	case 3:
		states = shaken_object_land(object, states);
		break;
	}
	remove_off_screen(object, on_screen);
	return states;
}

/* Runs an obstacle thrown into Dreamland that then lies as an obstacle to pick up. */
uint16_t dreamland_obstacle_update(struct object *object, uint8_t state)
{
	uint16_t states = 0;
	uint16_t obstacle_x = 0, screen_offset = 0;

	states = dreamland_obstacle_states_ADDRESS;
	switch (state & 0x7Fu)
	{
	case 0:
		states = dreamland_obstacle_start(object);
		break;
	case 1:
		states = dreamland_obstacle_drop_steps(object);
		break;
	case 2:
		dreamland_obstacle_idle();
		break;
	case 3:
		dreamland_obstacle_pick_up(object);
		break;
	case 4:
		obstacle_throw(object);
		break;
	case 5:
		obstacle_fly(object);
		break;
	case 6:
		states = obstacle_rebound(object);
		break;
	case 7:
		obstacle_rebound_rise(object);
		break;
	case 8:
		obstacle_rebound_fall(object);
		break;
	case 0xFEu & 0x7Fu:
		states = obstacle_smashed_steps(object);
		break;
	case 0xFFu & 0x7Fu:
		states = obstacle_knocked_steps(object);
		break;
	}
	states = throwable_follow_floor(object, states);
	if (object->flags != 0u)
	{
		obstacle_x = object->x;
		screen_offset = obstacle_x - PAST_LEFT(0);
		if (screen_offset >= SCREEN_SPAN(0, 0x80))
			object->flags = 0u;
	}
	return states;
}

/* Runs stage 1's scenery that moves across the screen and comes round again. */
uint16_t looping_scenery_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case 0:
		return looping_scenery_start(object);
	case 1:
		looping_scenery_wrap(object);
		return looping_scenery_states_ADDRESS;
	}
	unreachable();
}

/* Runs a piece of food lying in the stage until a player eats it. */
uint16_t food_update(struct object *object, uint8_t state)
{
	uint32_t on_screen = 0;
	uint16_t states = 0;

	states = food_states_ADDRESS;
	switch (state & 0x7Fu)
	{
	case 0:
		states = food_start(object);
		break;
	case 1:
		food_lie();
		break;
	case 2:
		food_eaten(object);
		break;
	case 3:
		food_eaten_shrink(object);
		break;
	case 4:
		food_eaten_vanish(object);
		break;
	}
	remove_off_screen(object, on_screen);
	return states;
}

/* Runs food jumping out of the shaking scenery, then lying until eaten or gone. */
uint16_t food_jump_out_update(struct object *object, uint8_t state)
{
	uint32_t on_screen = 0;
	uint16_t states = 0;

	states = food_jump_out_states_ADDRESS;
	switch (state & 0x7Fu)
	{
	case 0:
		states = food_jump_out_start(object);
		break;
	case 1:
		food_jump_out_bounce(object);
		break;
	case 2:
		food_eaten(object);
		break;
	case 3:
		food_eaten_shrink(object);
		break;
	case 4:
		food_eaten_vanish(object);
		break;
	case 5:
		food_jump_out_expire(object);
		break;
	case 6:
		food_jump_out_vanish(object);
		break;
	}
	remove_off_screen(object, on_screen);
	return states;
}

/* Runs the kind 90 enemy of stage 1 that throws things: its entrance, then the enemies' shared fight. */
uint32_t fireman_goon_update(struct object *object, uint8_t state)
{
	uint16_t ignored16 = 0;
	uint32_t ignored = 0, left_caller = 0;

	switch (state & 0x7Fu)
	{
	case 0:
		fireman_goon_setup(object);
		break;
	case 1:
		fireman_goon_entrance_steps(object);
		break;
	case 2:
		vector_enemy_think(object);
		break;
	case 3:
		vector_enemy_act(object, &ignored16, &ignored);
		break;
	case 4:
		enemy_hurt(object);
		break;
	case 5:
		vector_enemy_climb(object);
		break;
	}
	vector_enemy_take_special_hit(object, &ignored16, &left_caller);
	vector_remove_past_right_edge(object, ignored16);
	return left_caller;
}

/* Runs enemy action 08: the kind 90 enemy throws at its target. */
uint16_t fireman_goon_throw_update(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case 0:
		fireman_goon_throw_wind_up(object);
		return fireman_goon_throw_steps_ADDRESS;
	case 1:
		return ADDRESS(fireman_goon_throw(object, OBJECT(fireman_goon_throw_steps_ADDRESS)));
	case 2:
		fireman_goon_throw_end(object);
		return fireman_goon_throw_steps_ADDRESS;
	}
	unreachable();
}

/* Runs what the kind 90 enemy throws, gone when its animation ends. */
uint16_t fireman_goon_missile_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case 0:
		return fireman_goon_missile_start(object);
	case 1:
		fireman_goon_missile_fly(object);
		return fireman_goon_missile_states_ADDRESS;
	case 2:
		fireman_goon_missile_spent(object);
		return fireman_goon_missile_states_ADDRESS;
	case 3:
		fireman_goon_missile_end(object);
		return fireman_goon_missile_states_ADDRESS;
	}
	unreachable();
}

/* Unused: the handler of list 1's type 24, which does nothing; no object of that type is put in. */
void empty_object_type_24_handler(void)
{
}

/* Runs the kind 98 enemy of Krustyland: its walk out of a door, then the enemies' shared fight. */
uint32_t one_eared_rabbit_update(struct object *object, uint8_t state)
{
	uint16_t ignored16 = 0;
	uint32_t ignored = 0, left_caller = 0;

	switch (state & 0x7Fu)
	{
	case 0:
		one_eared_rabbit_start(object);
		break;
	case 1:
		one_eared_rabbit_entrance_steps(object);
		break;
	case 2:
		vector_enemy_think(object);
		break;
	case 3:
		vector_enemy_act(object, &ignored16, &ignored);
		break;
	case 4:
		enemy_hurt(object);
		break;
	case 5:
		vector_enemy_climb(object);
		break;
	}
	vector_enemy_take_special_hit(object, &ignored16, &left_caller);
	vector_remove_past_right_edge(object, ignored16);
	return left_caller;
}

/* Runs a bystander of stage 1 who flees when the police car stops. */
uint16_t bystander_update(struct object *object, uint8_t state)
{
	uint32_t on_screen = 0;
	uint16_t states = 0;

	states = bystander_states_ADDRESS;
	switch (state & 0x7Fu)
	{
	case 0:
		states = bystander_start(object);
		break;
	case 1:
		states = bystander_wait_car(object, states);
		break;
	case 2:
		states = bystander_flee(object, states);
		break;
	case 3:
		bystander_gone();
		break;
	}
	remove_off_screen(object, on_screen);
	return states;
}

/* Unused: would run a goon (the fixed program's setup) with the kind 98 enemy's steps; no list 1 type 3B
   is put in. */
void unused_goon_update(struct object *object, uint8_t state, uint16_t *p_list_1_handlers, uint32_t *p_left_caller)
{
	uint16_t list_1_handlers = 0;
	uint32_t ignored = 0;

	switch (state & 0x7Fu)
	{
	case 0:
		list_1_handlers = vector_goon_start(object);
		break;
	case 2:
		list_1_handlers = vector_enemy_think(object);
		break;
	case 3:
		vector_enemy_act(object, &list_1_handlers, &ignored);
		break;
	case 4:
		list_1_handlers = enemy_hurt(object);
		break;
	case 5:
		list_1_handlers = vector_enemy_climb(object);
		break;
	}
	vector_enemy_take_special_hit(object, &list_1_handlers, p_left_caller);
	list_1_handlers = vector_remove_past_right_edge(object, list_1_handlers);
	*p_list_1_handlers = list_1_handlers;
}

/* Runs enemy action 10: the kind 98 enemy strikes. */
uint16_t one_eared_rabbit_strike_update(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case 0:
		one_eared_rabbit_strike_swing(object);
		return one_eared_rabbit_strike_steps_ADDRESS;
	case 1:
		one_eared_rabbit_strike_hit(object);
		return one_eared_rabbit_strike_steps_ADDRESS;
	case 2:
		one_eared_rabbit_strike_recover(object);
		return one_eared_rabbit_strike_steps_ADDRESS;
	case 3:
		one_eared_rabbit_strike_end(object);
		return one_eared_rabbit_strike_steps_ADDRESS;
	}
	unreachable();
}

/* Runs the clown on a ball: its pose until it comes on screen, then the enemies' shared fight. */
uint32_t clown_on_ball_update(struct object *object, uint8_t state)
{
	uint16_t ignored16 = 0;
	uint32_t ignored = 0, left_caller = 0;

	switch (state & 0x7Fu)
	{
	case 0:
		clown_on_ball_start(object);
		break;
	case 1:
		clown_on_ball_pose(object);
		break;
	case 2:
		vector_enemy_think(object);
		break;
	case 3:
		vector_enemy_act(object, &ignored16, &ignored);
		break;
	case 4:
		enemy_hurt(object);
		break;
	case 5:
		vector_enemy_climb(object);
		break;
	}
	vector_enemy_take_special_hit(object, &ignored16, &left_caller);
	if (object->state != 4u)
	{
		vector_remove_past_right_edge(object, ignored16);
		return left_caller;
	}
	object->enemy_class = 0;
	object->entrance_pending = 0u;
	vector_remove_past_right_edge(object, ignored16);
	return left_caller;
}

/* Runs enemy action 1C: the clown on a ball strikes. */
uint16_t clown_on_ball_strike_update(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case 0:
		clown_on_ball_strike_swing(object);
		return clown_on_ball_strike_steps_ADDRESS;
	case 1:
		clown_on_ball_strike(object);
		return clown_on_ball_strike_steps_ADDRESS;
	}
	unreachable();
}

/* Runs a ball thrown off by a clown, which bursts on landing. */
uint16_t clown_ball_update(struct object *object, uint8_t state)
{
	uint32_t on_screen = 0;
	uint16_t states = 0;

	states = clown_ball_states_ADDRESS;
	switch (state & 0x7Fu)
	{
	case 0:
		states = clown_ball_start(object);
		break;
	case 1:
	case 2:
		clown_ball_fall(object);
		break;
	case 3:
		clown_ball_vanish(object);
		break;
	case 0xFEu & 0x7Fu:
	case 0xFFu & 0x7Fu:
		states = clown_ball_burst_steps(object);
		break;
	}
	states = object_take_special_hit(object, states);
	remove_off_screen(object, on_screen);
	return states;
}

/* Unused: runs an object with Homer's sprites that holds the player who hits it; nothing puts one in. */
uint16_t unused_homer_object_update(struct object *object, uint8_t state)
{
	uint32_t on_screen = 0;
	uint16_t states = 0;

	states = unused_homer_object_states_ADDRESS;
	switch (state & 0x7Fu)
	{
	case 0:
		states = unused_homer_object_start(object);
		break;
	case 1:
		states = unused_homer_object_wait_near(object);
		break;
	case 2:
		states = ADDRESS(unused_homer_object_wait_hit(object, OBJECT(states)));
		break;
	case 3:
		unused_homer_object_release(object);
		break;
	case 4:
		unused_homer_object_rest(object);
		break;
	case 5:
		states = unused_homer_object_hold(object);
		break;
	case 0xFEu & 0x7Fu:
		unused_homer_object_idle();
		break;
	case 0xFFu & 0x7Fu:
		unused_homer_object_let_go(object);
		break;
	}
	states = object_take_special_hit(object, states);
	remove_off_screen(object, on_screen);
	return states;
}

/* Runs enemy action 1E: the clown on a ball jumps at its target. */
uint16_t clown_on_ball_jump_update(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case 0:
		clown_on_ball_jump(object);
		return clown_on_ball_jump_steps_ADDRESS;
	case 1:
		clown_on_ball_jump_fall(object);
		return clown_on_ball_jump_steps_ADDRESS;
	}
	unreachable();
}

/* Runs a figure of stage 1 that strikes a pose picked at random. */
uint16_t random_pose_figure_update(struct object *object, uint8_t state)
{
	uint32_t on_screen = 0;
	uint16_t states = 0;

	states = random_pose_figure_states_ADDRESS;
	switch (state & 0x7Fu)
	{
	case 0:
		states = random_pose_figure_start(object);
		break;
	case 1:
		states = random_pose_figure_pose(object, states);
		break;
	}
	remove_off_screen(object, on_screen);
	return states;
}

/* Unused: the handler of list 1's type 0A, which does nothing; no object of that type is put in. */
void empty_object_type_0a_handler(void)
{
}

/* Runs the kind 88 enemy of Krustyland: riding round, leaping off, then fighting. */
void teacup_goon_update(struct object *object, uint8_t state)
{
	struct object *arm = NULL;

	switch (state & 0x7Fu)
	{
	case 0:
		teacup_goon_start(object);
		break;
	case 1:
		teacup_goon_wait_ride(object);
		break;
	case 2:
		teacup_goon_shown_on_ride(object);
		break;
	case 3:
		teacup_goon_riding(object);
		break;
	case 4:
		teacup_goon_leap_off(object);
		break;
	case 5:
		teacup_goon_leap_land(object);
		break;
	case 6:
		teacup_goon_ready(object);
		break;
	case 7:
		teacup_goon_ready_wait(object);
		break;
	case 8:
		teacup_goon_fight_steps(object);
		break;
	case 9:
		teacup_goon_hop_land(object);
		break;
	case 0xA:
		teacup_goon_hop_wait(object);
		break;
	case 0xFEu & 0x7Fu:
		teacup_goon_beaten(object);
		break;
	case 0xFFu & 0x7Fu:
		teacup_goon_hit_steps(object);
		break;
	}
	object_take_special_hit(object, 0u);
	if (object->state < 3u)
	{
		arm = OBJECT(object->parent);
		if (arm->flags == 0u)
		{
			object->x_speed = 0;
			object->y_speed = 0;
			object->state = 0xFFu;
		}
	}
}

/* Runs the unseen hub of the Krustyland ride whose arms carry kind 88 enemies. */
uint16_t teacup_goon_ride_update(struct object *object, uint8_t state)
{
	uint16_t states = 0;
	uint16_t hub_x = 0, hub_x_now = 0;

	states = teacup_goon_ride_states_ADDRESS;
	switch (state & 0x7Fu)
	{
	case 0:
		states = teacup_goon_ride_start(object);
		break;
	case 1:
		states = teacup_goon_ride_put_in_arms(object, states);
		break;
	case 2:
		teacup_goon_ride_wait_signal(object);
		break;
	case 3:
		teacup_goon_ride_wait(object);
		break;
	case 4:
		teacup_goon_ride_wait_enemies(object);
		break;
	case 5:
		states = teacup_goon_ride_end(object, states);
		break;
	}
	if (object->flags == 0u)
		return states;
	hub_x = object->x;
	if (hub_x < 0xE0u)
		ram.camera_x_held--;
	object->teacup_goon_ride.too_many_out = 0u;
	if (krustyland_child_limits_by_players[(int8_t)ram.stage_player_count] < object->teacup_goon_ride.riders_out)
		object->teacup_goon_ride.too_many_out++;
	hub_x_now = object->x;
	if (!X_BETWEEN(hub_x_now, PAST_LEFT(0x40), PAST_RIGHT(0x60)))
		object->flags = 0u;
	return krustyland_child_limits_by_players_ADDRESS;
}

/* Runs an arm of the ride, turning round the hub with two kind 88 enemies. */
struct object *teacup_goon_ride_arm_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case 0:
		return teacup_goon_ride_arm_start(object);
	case 1:
		return teacup_goon_ride_arm_wait_start(object);
	case 2:
		return teacup_goon_ride_arm_turn(object);
	case 3:
		return OBJECT(teacup_goon_ride_arm_turn_for_time(object, teacup_goon_ride_arm_states_ADDRESS));
	case 4:
		return teacup_goon_ride_arm_turn_until_empty(object, OBJECT(teacup_goon_ride_arm_states_ADDRESS));
	}
	unreachable();
}

/* Runs enemy action 1F: the clown on a ball rolls at its target and back, within the screen. */
uint16_t clown_on_ball_charge_update(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case 0:
		clown_on_ball_charge_wind_up(object);
		break;
	case 1:
		clown_on_ball_charge(object);
		break;
	case 2:
		clown_on_ball_charge_turn(object);
		break;
	case 3:
		clown_on_ball_charge_end(object);
		break;
	}
	if (object->x < 0x60 || object->x > 0x15F)
		object->x_speed = 0;
	return clown_on_ball_charge_steps_ADDRESS;
}

/* Runs enemy action 20: the clown on a ball pauses for a time by the game's rank. */
uint16_t clown_on_ball_pause_update(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case 0:
		return clown_on_ball_pause(object);
	case 1:
		clown_on_ball_pause_end(object);
		return clown_on_ball_pause_steps_ADDRESS;
	}
	unreachable();
}

/* Runs the piece a beaten kind 88 enemy sheds, which bounces and blinks away. */
uint16_t teacup_goon_piece_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case 0:
		return teacup_goon_piece_start(object);
	case 1:
		teacup_goon_piece_fall(object);
		return teacup_goon_piece_states_ADDRESS;
	case 2:
		teacup_goon_piece_blink(object);
		return teacup_goon_piece_states_ADDRESS;
	}
	unreachable();
}

/* Runs the small kind A0 creature that comes in or is launched from the shaking scenery and runs off. */
uint16_t bluebird_update(struct object *object, uint8_t state)
{
	uint16_t states = 0;
	uint16_t creature_x = 0;

	states = bluebird_states_ADDRESS;
	switch (state & 0x7Fu)
	{
	case 0:
		states = bluebird_start(object);
		break;
	case 1:
		bluebird_enter(object);
		break;
	case 2:
		bluebird_land(object);
		break;
	case 3:
		bluebird_sit(object);
		break;
	case 4:
		bluebird_sit_for_time(object);
		break;
	case 5:
		bluebird_jump(object);
		break;
	case 6:
		bluebird_run_off(object);
		break;
	case 7:
		bluebird_speed_up(object);
		break;
	case 8:
		states = bluebird_wait_launch(object);
		break;
	case 9:
		states = bluebird_launch_fly(object, states);
		break;
	case 0xA:
		states = ADDRESS(bluebird_sit_on_scenery(object));
		break;
	}
	if (object->state == 7u && object->flags != 0u)
	{
		creature_x = object->x;
		if (!X_BETWEEN(creature_x, PAST_LEFT(0x40), PAST_RIGHT(0x40)))
			object->flags = 0u;
	}
	return states;
}

/* Runs the buzzing thing that spirals out and chases a player for a while. */
uint16_t buzzing_chaser_update(struct object *object, uint8_t state)
{
	uint32_t on_screen = 0;
	uint16_t states = 0;

	states = buzzing_chaser_states_ADDRESS;
	switch (state & 0x7Fu)
	{
	case 0:
		states = buzzing_chaser_start(object);
		break;
	case 1:
		buzzing_chaser_rise(object);
		break;
	case 2:
		buzzing_chaser_spiral_end(object);
		break;
	case 3:
		states = ADDRESS(buzzing_chaser_chase(object));
		break;
	case 4:
		buzzing_chaser_fly_off(object);
		break;
	case 5:
		buzzing_chaser_idle();
		break;
	}
	remove_off_screen(object, on_screen);
	return states;
}

/* Runs food dropped by a character, lying until eaten. */
uint16_t dropped_food_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case 0:
		return dropped_food_start(object);
	case 1:
		food_eaten(object);
		return dropped_food_states_ADDRESS;
	case 2:
		food_eaten_shrink(object);
		return dropped_food_states_ADDRESS;
	case 3:
		food_eaten_vanish(object);
		return dropped_food_states_ADDRESS;
	}
	unreachable();
}

/* Runs the kind A5 character that walks in, maybe with a partner, and drops food. */
uint16_t girl_with_food_update(struct object *object, uint8_t state)
{
	uint16_t states = 0;

	states = girl_with_food_states_ADDRESS;
	switch (state & 0x7Fu)
	{
	case 0:
		states = girl_with_food_start(object);
		break;
	case 1:
		girl_with_food_walk_in(object);
		break;
	case 2:
		states = girl_with_food_drop_food(object, states);
		break;
	case 3:
		girl_with_food_after_drop(object);
		break;
	case 4:
		girl_with_food_walking();
		break;
	case 5:
		girl_with_food_turn(object);
		break;
	case 6:
		girl_with_food_wait(object);
		break;
	}
	if (!X_BETWEEN(object->x, PAST_LEFT(0), PAST_RIGHT(0x50)))
		object->flags = 0u;
	return states;
}

/* Runs the kind B2 object of Krustyland that idles, makes a sound when near and reacts to hits. */
uint16_t caged_gorilla_update(struct object *object, uint8_t state)
{
	uint32_t on_screen = 0;
	uint16_t states = 0;

	states = caged_gorilla_states_ADDRESS;
	switch (state & 0x7Fu)
	{
	case 0:
		states = caged_gorilla_start(object);
		break;
	case 1:
		states = caged_gorilla_idle(object, states);
		break;
	case 2:
		caged_gorilla_hit(object);
		break;
	case 3:
		caged_gorilla_hit_wait(object);
		break;
	case 4:
		caged_gorilla_recover(object);
		break;
	case 5:
		caged_gorilla_recover_end(object);
		break;
	}
	remove_off_screen(object, on_screen);
	return states;
}

/* Runs the bear that wakes when the camera comes and rides across the stage. */
uint16_t krustyland_bear_update(struct object *object, uint8_t state)
{
	uint32_t on_screen = 0;
	uint16_t states = 0;

	states = krustyland_bear_states_ADDRESS;
	switch (state & 0x7Fu)
	{
	case 0:
		states = krustyland_bear_start(object);
		break;
	case 1:
		krustyland_bear_wait_camera(object);
		break;
	case 2:
		krustyland_bear_wake(object);
		break;
	case 3:
		krustyland_bear_start_off(object);
		break;
	case 4:
		krustyland_bear_ride(object);
		break;
	case 5:
		krustyland_bear_idle();
		break;
	}
	remove_off_screen(object, on_screen);
	return states;
}

/* Runs an item lying in the stage until a player takes it. */
uint16_t item_update(struct object *object, uint8_t state)
{
	uint32_t on_screen = 0;
	uint16_t states = 0;

	states = item_states_ADDRESS;
	switch (state & 0x7Fu)
	{
	case 0:
		states = item_start(object);
		break;
	case 1:
	case 2:
		item_lie();
		break;
	case 3:
		item_taken(object);
		break;
	}
	remove_off_screen(object, on_screen);
	return states;
}

/* Runs the kind A9 character of stage 5 that walks in, drops food and walks off. */
uint16_t sideshow_bob_update(struct object *object, uint8_t state)
{
	uint16_t states = 0;
	uint16_t walker_x = 0, screen_offset = 0;

	states = sideshow_bob_states_ADDRESS;
	switch (state & 0x7Fu)
	{
	case 0:
		states = sideshow_bob_start(object);
		break;
	case 1:
		sideshow_bob_walk_in(object);
		break;
	case 2:
		states = ADDRESS(sideshow_bob_drop_food(object, OBJECT(states)));
		break;
	case 3:
		sideshow_bob_leave(object);
		break;
	case 4:
		sideshow_bob_walking();
		break;
	case 5:
		sideshow_bob_pause(object);
		break;
	case 6:
		sideshow_bob_pause_end(object);
		break;
	}
	if (object->flags != 0u)
	{
		walker_x = object->x;
		screen_offset = walker_x - PAST_LEFT(0x30);
		if (screen_offset >= SCREEN_SPAN(0x30, 0x40))
			object->flags = 0u;
	}
	return states;
}

/* Runs a character that walks in, puts down an item and walks off. */
uint16_t item_carrier_update(struct object *object, uint8_t state)
{
	uint32_t on_screen = 0;
	uint16_t states = 0;

	states = item_carrier_states_ADDRESS;
	switch (state & 0x7Fu)
	{
	case 0:
		states = item_carrier_start(object);
		break;
	case 1:
		item_carrier_walk_in(object);
		break;
	case 2:
		states = ADDRESS(item_carrier_put_down(object));
		break;
	case 3:
		item_carrier_leave(object);
		break;
	case 4:
		item_carrier_walking();
		break;
	case 5:
		item_carrier_pause(object);
		break;
	case 6:
		item_carrier_pause_end(object);
		break;
	}
	remove_off_screen(object, on_screen);
	return states;
}

/* Runs the item a carrier puts down, which pops up and vanishes. */
uint16_t carried_item_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case 0:
		return carried_item_start(object);
	case 1:
		carried_item_pop(object);
		return carried_item_states_ADDRESS;
	case 2:
		food_eaten_shrink(object);
		return carried_item_states_ADDRESS;
	case 3:
		food_eaten_vanish(object);
		return carried_item_states_ADDRESS;
	}
	unreachable();
}

/* Runs enemy action 34: the clown on a ball hops away four times. */
uint16_t clown_on_ball_hop_update(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case 0:
		clown_on_ball_hop_away(object);
		return clown_on_ball_hop_steps_ADDRESS;
	case 1:
		clown_on_ball_hop(object);
		return clown_on_ball_hop_steps_ADDRESS;
	}
	unreachable();
}

/* Runs enemy action 36: the kind 98 enemy steps back from its target. */
uint16_t one_eared_rabbit_step_back_update(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case 0:
		one_eared_rabbit_step_back(object);
		return one_eared_rabbit_step_back_steps_ADDRESS;
	case 1:
		one_eared_rabbit_step_back_end(object);
		return one_eared_rabbit_step_back_steps_ADDRESS;
	}
	unreachable();
}

/* Runs the forest's looping scenery, which leaves once the camera passes 06B0. */
uint16_t looping_scenery_leaving_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case 0:
		return looping_scenery_start(object);
	case 1:
		looping_scenery_wrap_until_camera(object);
		return looping_scenery_leaving_states_ADDRESS;
	case 2:
		looping_scenery_leave(object);
		return looping_scenery_leaving_states_ADDRESS;
	}
	unreachable();
}

/* Unused: runs a kind B7 object that bounces in from the right; no list 0 type E5 is put in. */
void unused_kind_b7_update(struct object *object, uint8_t state)
{
	uint32_t on_screen = 0;

	switch (state & 0x7Fu)
	{
	case 0:
		unused_kind_b7_start(object);
		break;
	case 1:
		unused_kind_b7_bounce(object);
		break;
	case 2:
		unused_kind_b7_land(object);
		break;
	case 3:
		unused_kind_b7_speed_up(object);
		break;
	}
	remove_off_screen(object, on_screen);
}

/* Runs the kind B3 object of stage 7 that takes six hits. */
uint16_t kent_brockman_update(struct object *object, uint8_t state)
{
	uint32_t on_screen = 0;
	uint16_t states = 0;

	states = kent_brockman_states_ADDRESS;
	switch (state & 0x7Fu)
	{
	case 0:
		states = kent_brockman_start(object);
		break;
	case 1:
		states = kent_brockman_wait_hit(object, states);
		break;
	case 2:
		kent_brockman_hit_end(object);
		break;
	case 3:
		kent_brockman_rest(object);
		break;
	case 4:
		kent_brockman_broken();
		break;
	}
	remove_off_screen(object, on_screen);
	return states;
}

/* Runs stage 4's kind 8C bystander by its step: it stands changing poses, walks off when the scroll gets
   far enough or when hit; it can be hit and is removed off screen. */
void barney_bystander_update(struct object *object, uint8_t state)
{
	uint32_t on_screen = 0;

	switch (state & 0x7Fu)
	{
	case 0:
		barney_bystander_setup(object);
		break;
	case 1:
		barney_bystander_pose(object);
		break;
	case 0xFDu & 0x7Fu:
		barney_bystander_leave(object);
		break;
	case 0xFEu & 0x7Fu:
	case 0xFFu & 0x7Fu:
		barney_bystander_hurt(object);
		break;
	}
	object_take_special_hit(object, 0u);
	remove_off_screen(object, on_screen);
}

/* Action 19 of the enemies: does nothing. */
void empty_action_19(void)
{
}

/* Runs stage 4's kind 8A object by its step: it brings in a goon on its back, sets it down and runs off;
   it can be hit and is removed off screen. */
void woman_in_green_carrier_update(struct object *object, uint8_t state)
{
	uint16_t ignored16 = 0;

	switch (state & 0x7Fu)
	{
	case 0:
		woman_in_green_carrier_setup(object);
		break;
	case 1:
		woman_in_green_carrier_pick_up(object);
		break;
	case 2:
		woman_in_green_carrier_carry(object);
		break;
	case 3:
		woman_in_green_carrier_set_down(object);
		break;
	case 4:
		woman_in_green_carrier_straighten(object);
		break;
	case 5:
		woman_in_green_carrier_done(object);
		break;
	case 0xFEu & 0x7Fu:
	case 0xFFu & 0x7Fu:
		woman_in_green_carrier_hurt(object);
		break;
	}
	object_take_special_hit(object, 0u);
	vector_remove_past_right_edge(object, ignored16);
}

/* Runs a zombie (stage 3) by its step: its setup, its way out of the ground, then the shared enemy steps
   (choosing and running an action, the hit reaction); checks its hits and removes it off screen. */
uint32_t zombie_update(struct object *object, uint8_t state)
{
	uint16_t ignored16 = 0;
	uint32_t ignored = 0, left_caller = 0;

	switch (state & 0x7Fu)
	{
	case 0:
		zombie_setup(object);
		break;
	case 1:
		zombie_come_out(object);
		break;
	case 2:
		vector_enemy_think(object);
		break;
	case 3:
		vector_enemy_act(object, &ignored16, &ignored);
		break;
	case 4:
		enemy_hurt(object);
		break;
	case 5:
		vector_enemy_climb(object);
		break;
	}
	vector_enemy_take_special_hit(object, &ignored16, &left_caller);
	vector_remove_past_right_edge(object, ignored16);
	return left_caller;
}

/* Runs stage 3's kind 9A object by its step: it hangs out of sight, drops on a player who comes near and
   climbs back up; when hit it falls; removed off screen. */
void ghost_on_rope_update(struct object *object, uint8_t state)
{
	uint16_t ignored16 = 0;

	switch (state & 0x7Fu)
	{
	case 0:
		ghost_on_rope_setup(object);
		break;
	case 1:
		ghost_on_rope_wait_mode(object);
		break;
	case 2:
		ghost_on_rope_watch(object);
		break;
	case 3:
		ghost_on_rope_drop(object);
		break;
	case 4:
		ghost_on_rope_hang(object);
		break;
	case 5:
		ghost_on_rope_climb(object);
		break;
	case 0xFEu & 0x7Fu:
		ghost_on_rope_fall(object, 0u);
		break;
	case 0xFFu & 0x7Fu:
		ghost_on_rope_hurt(object);
		break;
	}
	object_take_special_hit(object, ignored16);
	vector_remove_past_right_edge(object, ignored16);
}

/* Runs a zombie of the list at 5280 by its step: it waits, rises out of the ground and drifts in the
   direction of the object kept at work RAM 1854. */
uint16_t rising_zombie_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case 0:
		return rising_zombie_setup(object);
	case 1:
	case 0xA:
		rising_zombie_wait(object);
		return rising_zombie_states_ADDRESS;
	case 2:
	case 0xB:
		rising_zombie_climb_out(object);
		return rising_zombie_states_ADDRESS;
	case 3:
		return rising_zombie_aim(object, rising_zombie_states_ADDRESS);
	case 4:
		rising_zombie_stand(object);
		return rising_zombie_states_ADDRESS;
	case 5:
		rising_zombie_rise_up(object);
		return rising_zombie_states_ADDRESS;
	case 6:
		rising_zombie_set_off(object);
		return rising_zombie_states_ADDRESS;
	case 7:
		rising_zombie_drift(object);
		return rising_zombie_states_ADDRESS;
	case 8:
		rising_zombie_count_down(object);
		return rising_zombie_states_ADDRESS;
	case 9:
		rising_zombie_slow_down(object);
		return rising_zombie_states_ADDRESS;
	case 0xC:
		rising_zombie_climb_out_again(object);
		return rising_zombie_states_ADDRESS;
	case 0xD:
		rising_zombie_stand_again(object);
		return rising_zombie_states_ADDRESS;
	case 0xE:
		rising_zombie_walk_off(object);
		return rising_zombie_states_ADDRESS;
	}
	unreachable();
}

/* The handler of type 19 in the list at 5280: does nothing. */
void empty_object_type_19(void)
{
}

/* The zombies' close attack (action 1A) by its step: a swipe at the player, then a step back. */
uint16_t zombie_swipe_action(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case 0:
		zombie_swipe_start(object);
		return zombie_swipe_steps_ADDRESS;
	case 1:
		zombie_swipe_hit(object);
		return zombie_swipe_steps_ADDRESS;
	case 2:
		zombie_swipe_recover(object);
		return zombie_swipe_steps_ADDRESS;
	case 3:
		zombie_swipe_step_back(object);
		return zombie_swipe_steps_ADDRESS;
	case 4:
		zombie_swipe_end(object);
		return zombie_swipe_steps_ADDRESS;
	case 5:
		return ghost_on_rope_fall(object, zombie_swipe_steps_ADDRESS);
	case 6:
		return ghost_on_rope_hurt(object);
	}
	unreachable();
}

/* Runs stage 4's kind 87 figure by its step: it waits for the scroll, walks up into the street, turns
   and walks off; removed off screen. */
uint16_t walking_kind_87_update(struct object *object, uint8_t state)
{
	uint32_t on_screen = 0;
	uint16_t states = 0;

	states = walking_kind_87_states_ADDRESS;
	switch (state & 0x7Fu)
	{
	case 0:
		states = walking_kind_87_setup(object);
		break;
	case 1:
		walking_kind_87_wait(object);
		break;
	case 2:
		walking_kind_87_step_out(object);
		break;
	case 3:
		walking_kind_87_stop(object);
		break;
	case 4:
		walking_kind_87_walk_off(object);
		break;
	case 5:
		walking_kind_87_run_off(object);
		break;
	case 6:
		walking_kind_87_running();
		break;
	}
	remove_off_screen(object, on_screen);
	return states;
}

/* Runs the kind 8E figure of stages 4 and 5 that stands in a pose by its step; the one of state 0 can be
   hit once work RAM 187F is set; removed off screen. */
uint16_t belly_dancer_watcher_update(struct object *object, uint8_t state)
{
	uint32_t on_screen = 0;
	uint16_t states = 0;

	states = belly_dancer_watcher_states_ADDRESS;
	switch (state & 0x7Fu)
	{
	case 0:
		states = belly_dancer_watcher_setup(object);
		break;
	case 1:
		belly_dancer_watcher_stand();
		break;
	case 2:
		belly_dancer_watcher_wait_signal(object);
		break;
	case 3:
		belly_dancer_watcher_wait_hit(object);
		break;
	}
	remove_off_screen(object, on_screen);
	return states;
}

/* Runs the kind 9E figure bank 15's object lets out (stage 4) by its step: it walks in, hides the object
   that let it out while it stands, shows it again, walks to and fro until the scroll moves on and
   leaves; removed off screen. */
uint16_t moe_update(struct object *object, uint8_t state)
{
	uint32_t on_screen = 0;
	uint16_t states = 0;

	states = moe_states_ADDRESS;
	switch (state & 0x7Fu)
	{
	case 0:
		states = moe_setup(object);
		break;
	case 1:
		states = moe_stop(object, OBJECT(states));
		break;
	case 2:
		moe_wait_pose(object);
		break;
	case 3:
		moe_wait_for_scroll(object);
		break;
	case 4:
		states = moe_show_parent(object, states);
		break;
	case 5:
		moe_walk_right(object);
		break;
	case 6:
		moe_wander(object);
		break;
	case 7:
		moe_pace(object);
		break;
	case 8:
		moe_leave(object);
		break;
	case 9:
		moe_remove_at_edge(object);
		break;
	}
	remove_off_screen(object, on_screen);
	return states;
}

/* Runs a kind 97 zombie that rises after a wait, walks one way for a while and sinks back, by its step;
   when hit it sinks at once. */
void wandering_zombie_update(struct object *object, uint8_t state)
{
	uint16_t ignored16 = 0;

	switch (state & 0x7Fu)
	{
	case 0:
		wandering_zombie_setup(object);
		break;
	case 1:
		wandering_zombie_wait(object);
		break;
	case 2:
		wandering_zombie_set_off(object);
		break;
	case 3:
		wandering_zombie_walk(object);
		break;
	case 4:
		wandering_zombie_remove_when_gone(object);
		break;
	case 0xFEu & 0x7Fu:
	case 0xFFu & 0x7Fu:
		wandering_zombie_hit(object);
		break;
	}
	object_take_special_hit(object, 0u);
	vector_remove_past_right_edge(object, ignored16);
}

/* The zombies' action 1D by its step: it sinks into the ground, moves under it and comes up again
   elsewhere. */
uint16_t zombie_burrow_action(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case 0:
		zombie_burrow_start(object);
		return zombie_burrow_steps_ADDRESS;
	case 1:
		zombie_burrow_move(object);
		return zombie_burrow_steps_ADDRESS;
	case 2:
		zombie_burrow_surface(object);
		return zombie_burrow_steps_ADDRESS;
	case 3:
		zombie_burrow_end(object);
		return zombie_burrow_steps_ADDRESS;
	}
	unreachable();
}

/* Runs a kind 8E figure that waits for the screen, throws a shot again and again and runs off when hit,
   by its step; removed off screen. */
void belly_dancer_thrower_update(struct object *object, uint8_t state)
{
	uint32_t on_screen = 0;

	switch (state & 0x7Fu)
	{
	case 0:
		belly_dancer_thrower_setup(object);
		break;
	case 1:
		belly_dancer_thrower_wait(object);
		break;
	case 2:
		belly_dancer_thrower_wind_up(object);
		break;
	case 3:
		belly_dancer_thrower_throw(object);
		break;
	case 4:
		belly_dancer_thrower_follow_through(object);
		break;
	case 5:
		belly_dancer_thrower_repeat(object);
		break;
	case 0xFFu & 0x7Fu:
		belly_dancer_thrower_hurt(object);
		break;
	}
	belly_dancer_thrower_check_hit(object);
	remove_off_screen(object, on_screen);
}

/* Runs the shot a kind 8E figure throws by its step: it flies left; when it hits something it bursts and
   goes; removed off screen. */
uint16_t spark_shot_update(struct object *object, uint8_t state)
{
	uint32_t on_screen = 0;
	uint16_t states = 0;

	states = spark_shot_states_ADDRESS;
	switch (state & 0x7Fu)
	{
	case 0:
		states = spark_shot_setup(object);
		break;
	case 1:
		spark_shot_fly();
		break;
	case 0xFEu & 0x7Fu:
	case 0xFFu & 0x7Fu:
		states = spark_shot_burst(object);
		break;
	}
	if ((object->flags & 0x20u) != 0u)
	{
		object->flags = 0x80u;
		object->state = 0xFFu;
	}
	remove_off_screen(object, on_screen);
	return states;
}

/* The zombies' far attack (action 21) by its step: a leap at the player. */
uint16_t zombie_leap_action(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case 0:
		zombie_leap_start(object);
		return zombie_leap_steps_ADDRESS;
	case 1:
		zombie_leap_take_off(object);
		return zombie_leap_steps_ADDRESS;
	case 2:
		zombie_leap_rise(object);
		return zombie_leap_steps_ADDRESS;
	case 3:
		zombie_leap_fall(object);
		return zombie_leap_steps_ADDRESS;
	case 4:
		zombie_leap_turn(object);
		return zombie_leap_steps_ADDRESS;
	case 5:
		zombie_leap_end(object);
		return zombie_leap_steps_ADDRESS;
	}
	unreachable();
}

/* Runs a lumberjack (stage 5) by its step: its setup, its jump in, then the shared enemy steps; checks
   its hits and removes it off screen. */
uint32_t lumberjack_update(struct object *object, uint8_t state)
{
	uint16_t ignored16 = 0;
	uint32_t ignored = 0, left_caller = 0;

	switch (state & 0x7Fu)
	{
	case 0:
		lumberjack_setup(object);
		break;
	case 1:
		lumberjack_jump_in(object);
		break;
	case 2:
		vector_enemy_think(object);
		break;
	case 3:
		vector_enemy_act(object, &ignored16, &ignored);
		break;
	case 4:
		enemy_hurt(object);
		break;
	case 5:
		vector_enemy_climb(object);
		break;
	}
	vector_enemy_take_special_hit(object, &ignored16, &left_caller);
	vector_remove_past_right_edge(object, ignored16);
	return left_caller;
}

/* The lumberjack's attack (action 22) by its step: swings of the axe, then a pause. */
uint16_t lumberjack_axe_action(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case 0:
		lumberjack_axe_start(object);
		return lumberjack_axe_steps_ADDRESS;
	case 1:
		lumberjack_axe_swing(object);
		return lumberjack_axe_steps_ADDRESS;
	case 2:
		lumberjack_axe_recover(object);
		return lumberjack_axe_steps_ADDRESS;
	case 3:
		enemy_end_action_with_animation(object);
		return lumberjack_axe_steps_ADDRESS;
	case 4:
		return lumberjack_axe_rest(object, lumberjack_axe_steps_ADDRESS);
	case 5:
		return lumberjack_axe_pause(object, lumberjack_axe_steps_ADDRESS);
	case 6:
		lumberjack_axe_wait(object);
		return lumberjack_axe_steps_ADDRESS;
	}
	unreachable();
}

/* Runs a gorilla (stage 5) by its step: its setup, its way in, then the shared enemy steps; checks its
   hits and removes it off screen. */
uint32_t gorilla_update(struct object *object, uint8_t state)
{
	uint16_t ignored16 = 0;
	uint32_t ignored = 0, left_caller = 0;

	switch (state & 0x7Fu)
	{
	case 0:
		gorilla_setup(object);
		break;
	case 1:
		gorilla_come_in(object);
		break;
	case 2:
		vector_enemy_think(object);
		break;
	case 3:
		vector_enemy_act(object, &ignored16, &ignored);
		break;
	case 4:
		enemy_hurt(object);
		break;
	case 5:
		vector_enemy_climb(object);
		break;
	}
	vector_enemy_take_special_hit(object, &ignored16, &left_caller);
	vector_remove_past_right_edge(object, ignored16);
	return left_caller;
}

/* The gorilla's close attack (action 26) by its step: a blow on the animation's marked frame. */
uint16_t gorilla_punch_action(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case 0:
		gorilla_punch_start(object);
		return gorilla_punch_steps_ADDRESS;
	case 1:
		gorilla_punch_hit(object);
		return gorilla_punch_steps_ADDRESS;
	case 2:
		gorilla_punch_end(object);
		return gorilla_punch_steps_ADDRESS;
	case 3:
		enemy_end_action_with_animation(object);
		return gorilla_punch_steps_ADDRESS;
	}
	unreachable();
}

/* Runs a zombie that comes out of the ground and takes hold of the players (stage 3) by its step; checks
   its hits and removes it off screen. */
uint32_t grabbing_zombie_update(struct object *object, uint8_t state)
{
	uint16_t ignored16 = 0;
	uint32_t ignored = 0, left_caller = 0;

	switch (state & 0x7Fu)
	{
	case 0:
		grabbing_zombie_setup(object);
		break;
	case 1:
		grabbing_zombie_come_out(object);
		break;
	case 2:
		vector_enemy_think(object);
		break;
	case 3:
		vector_enemy_act(object, &ignored16, &ignored);
		break;
	case 4:
		enemy_hurt(object);
		break;
	case 5:
		vector_enemy_climb(object);
		break;
	}
	vector_enemy_take_special_hit(object, &ignored16, &left_caller);
	vector_remove_past_right_edge(object, ignored16);
	return left_caller;
}

/* The grabbing zombie's action 31 by its step: it walks at its player, takes hold of him and holds on
   until he shakes it off. */
struct object *zombie_grab_action(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case 0:
		return zombie_grab_start(object);
	case 1:
		return zombie_grab_reach(object);
	case 2:
		return zombie_grab_hold(object);
	case 3:
		return zombie_grab_hold_loop(object);
	}
	unreachable();
}

/* The gorilla's action 2C by its step: a leap at the player (gorilla_leap_speeds by the stage's
   difficulty). */
uint16_t gorilla_leap_action(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case 0:
		return gorilla_leap_take_off(object);
	case 1:
		gorilla_leap_rise(object);
		return gorilla_leap_steps_ADDRESS;
	case 2:
		gorilla_leap_fall(object);
		return gorilla_leap_steps_ADDRESS;
	}
	unreachable();
}

/* The gorilla's action 35 by its step: it backs away from the player for 32 frames. */
uint16_t gorilla_back_off_action(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case 0:
		gorilla_back_off_start(object);
		return gorilla_back_off_steps_ADDRESS;
	case 1:
		gorilla_back_off_end(object);
		return gorilla_back_off_steps_ADDRESS;
	}
	unreachable();
}

/* Runs a knight (stage 6) by its step: its setup, its way in, the shared enemy steps, its fall from the
   first form; beaten in its first form (field 44 set) it falls instead of dying. */
uint32_t knight_update(struct object *object, uint8_t state, uint32_t left_caller)
{
	uint16_t ignored16 = 0;
	uint32_t left_caller_2 = 0;

	switch (state & 0x7Fu)
	{
	case 0:
		knight_setup(object);
		break;
	case 1:
		knight_come_in(object);
		break;
	case 2:
		vector_enemy_think(object);
		break;
	case 3:
		vector_enemy_act(object, &ignored16, &left_caller);
		break;
	case 4:
		enemy_hurt(object);
		break;
	case 5:
		vector_enemy_climb(object);
		break;
	case 0xFFu & 0x7Fu:
		knight_lose_first_form(object);
		break;
	}
	if (object->knight.first_form == 0u || object->vitality != 0u || (int8_t)object->state < 0)
	{
		vector_enemy_take_special_hit(object, &ignored16, &left_caller_2);
		vector_remove_past_right_edge(object, ignored16);
		return left_caller_2;
	}
	leftover_y = knight_body_box_ADDRESS;
	vector_set_hit_box(object);
	vector_queue_sound(0x6300u);
	object->flags = 0x80u;
	object->state = 0xFFu;
	object->action_step = 0u;
	vector_remove_past_right_edge(object, ignored16);
	return left_caller;
}

/* The knight's attack (action 3C) by its step: a blow on the animation's marked frame. */
uint16_t knight_strike_action(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case 0:
		knight_strike_start(object);
		return knight_strike_steps_ADDRESS;
	case 1:
		knight_strike_hit(object);
		return knight_strike_steps_ADDRESS;
	case 2:
		knight_strike_end(object);
		return knight_strike_steps_ADDRESS;
	}
	unreachable();
}

/* Runs the devil on a cloud (stage 6) by its step: it comes down, circles a player, stops to drop
   lightning and flies off when its time is up; checks its hits. */
void cloud_devil_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case 0:
		cloud_devil_setup(object);
		break;
	case 1:
		cloud_devil_come_in(object);
		break;
	case 2:
		cloud_devil_fly(object);
		break;
	case 3:
		cloud_devil_stop_to_shoot(object);
		break;
	case 4:
		cloud_devil_drop_bolt(object);
		break;
	case 5:
		cloud_devil_resume(object);
		break;
	case 0xFEu & 0x7Fu:
		cloud_devil_die(object);
		break;
	case 0xFFu & 0x7Fu:
		cloud_devil_hurt(object);
		break;
	}
	object_take_special_hit(object, 0u);
}

/* Runs the devil's lightning bolt by its step: it strikes below the cloud with a sound and goes when its
   animation ends. */
uint16_t lightning_bolt_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case 0:
		return lightning_bolt_setup(object);
	case 1:
		lightning_bolt_end(object);
		return lightning_bolt_states_ADDRESS;
	}
	unreachable();
}

/* Runs the robot (stage 7) by its step: its setup, the shared enemy steps and its own hit reaction;
   checks its hits, removes it off screen and plays its footsteps while it walks. */
uint32_t robot_update(struct object *object, uint8_t state)
{
	uint8_t animation_now = 0;
	uint16_t ignored16 = 0;
	uint32_t ignored = 0, left_caller = 0;

	switch (state & 0x7Fu)
	{
	case 0:
		robot_setup(object);
		break;
	case 2:
		vector_enemy_think(object);
		break;
	case 3:
		vector_enemy_act(object, &ignored16, &ignored);
		break;
	case 4:
		robot_hit_reaction(object);
		break;
	case 5:
		vector_enemy_climb(object);
		break;
	}
	vector_enemy_take_special_hit(object, &ignored16, &left_caller);
	vector_remove_past_right_edge(object, ignored16);
	if (object->state != 2u || object->parameter != 3u)
		return left_caller;
	animation_now = object->animation;
	if (animation_now == 0x87u)
	{
		vector_queue_sound(0x2700u);
		return left_caller;
	}
	if (animation_now != 0x80u)
		return left_caller;
	vector_queue_sound(0x2700u);
	return left_caller;
}

/* The robot's action 23 by its step: turned to its player, a shock (animation 92) that puts in sparks by
   robot_sparks_by_frame_92. */
uint16_t robot_shock_92_action(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case 0:
		robot_shock_92_start(object);
		return robot_shock_92_steps_ADDRESS;
	case 1:
		return ADDRESS(robot_shock_92_sparks(object, OBJECT(robot_shock_92_steps_ADDRESS)));
	case 2:
		robot_attack_end(object);
		return robot_shock_92_steps_ADDRESS;
	}
	unreachable();
}

/* The robot's action 24 by its step: turned to its player, a shock (animation 91) that puts in sparks by
   robot_sparks_by_frame_91. */
uint16_t robot_shock_91_action(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case 0:
		robot_shock_91_start(object);
		return robot_shock_91_steps_ADDRESS;
	case 1:
		return robot_shock_91_sparks(object, OBJECT(robot_shock_91_steps_ADDRESS));
	case 2:
		robot_attack_end(object);
		return robot_shock_91_steps_ADDRESS;
	}
	unreachable();
}

/* The robot's action 25 by its step: two blows on the animation's marked frames, flashing while it
   cannot be hurt. */
uint16_t robot_punch_action(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case 0:
		robot_punch_start(object);
		break;
	case 1:
		robot_punch_first_hit(object);
		break;
	case 2:
		robot_punch_recover(object);
		break;
	case 3:
		robot_punch_second_hit(object);
		break;
	case 4:
		robot_punch_recover_again(object);
		break;
	case 5:
		robot_attack_end_with_animation(object);
		break;
	}
	if (object->robot.flashing != 0u)
	{
		robot_flash(object);
		return robot_punch_steps_ADDRESS;
	}
	return robot_punch_steps_ADDRESS;
}

/* The robot's action 28 by its step: a pause, two shocks, another pause, a turn and two more shocks. */
uint16_t robot_combo_action(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case 0:
		robot_combo_wind_up(object);
		return robot_combo_steps_ADDRESS;
	case 1:
	case 7:
		robot_combo_ready(object);
		return robot_combo_steps_ADDRESS;
	case 2:
	case 9:
		robot_shock_92_begin(object);
		return robot_combo_steps_ADDRESS;
	case 3:
	case 0xA:
		return ADDRESS(robot_shock_92_sparks(object, OBJECT(robot_combo_steps_ADDRESS)));
	case 4:
	case 0xB:
		robot_shock_91_begin(object);
		return robot_combo_steps_ADDRESS;
	case 5:
	case 0xC:
		return robot_shock_91_sparks(object, OBJECT(robot_combo_steps_ADDRESS));
	case 6:
		robot_combo_pause(object);
		return robot_combo_steps_ADDRESS;
	case 8:
		robot_combo_turn(object);
		return robot_combo_steps_ADDRESS;
	case 0xD:
		robot_attack_end_with_animation(object);
		return robot_combo_steps_ADDRESS;
	}
	unreachable();
}

/* The robot's action 2A by its step: it sends off one of its parts into the back of the screen. */
uint16_t robot_launch_part_action(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case 0:
		robot_launch_part_start(object);
		return robot_launch_part_steps_ADDRESS;
	case 1:
		return robot_launch_part_release(object, robot_launch_part_steps_ADDRESS);
	case 2:
		robot_launch_part_wait(object);
		return robot_launch_part_steps_ADDRESS;
	case 3:
		robot_attack_end_with_animation(object);
		return robot_launch_part_steps_ADDRESS;
	}
	unreachable();
}

/* Runs a ninja (stage 7) by its step: its setup, its way in, the shared enemy steps; when work RAM 187E
   is set it vanishes in smoke; checks its hits and removes it off screen. */
uint32_t ninja_update(struct object *object, uint8_t state)
{
	uint16_t ignored16 = 0;
	uint32_t ignored = 0, left_caller = 0;

	switch (state & 0x7Fu)
	{
	case 0:
		ninja_setup(object);
		break;
	case 1:
		ninja_come_in(object);
		break;
	case 2:
		vector_enemy_think(object);
		break;
	case 3:
		vector_enemy_act(object, &ignored16, &ignored);
		break;
	case 4:
		enemy_hurt(object);
		break;
	case 5:
		vector_enemy_climb(object);
		break;
	case 6:
		ninja_leave(object);
		break;
	}
	vector_enemy_take_special_hit(object, &ignored16, &left_caller);
	vector_remove_past_right_edge(object, ignored16);
	if (ram.ninjas_dismissed != 0u && object->flags != 0u && object->state != 6u)
	{
		object->state = 6u;
		object->action = 0u;
		object->action_step = 0u;
		object->x_speed = 0;
		object->y_speed = 0;
		object->z_speed = 0;
		object->flags = 0x80u;
	}
	return left_caller;
}

/* The ninjas' action 37 by its step: it crouches for a wait (ninja_attack_delays_by_players), then
   strikes. */
uint16_t ninja_crouch_strike_action(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case 0:
		return ninja_crouch(object);
	case 1:
		ninja_crouch_strike_start(object);
		return ninja_crouch_strike_steps_ADDRESS;
	case 2:
		ninja_crouch_strike_hit(object);
		return ninja_crouch_strike_steps_ADDRESS;
	case 3:
		ninja_attack_recover(object);
		return ninja_crouch_strike_steps_ADDRESS;
	case 4:
		ninja_attack_end(object);
		return ninja_crouch_strike_steps_ADDRESS;
	}
	unreachable();
}

/* Runs the part the robot sends off by its step: it flies into the back of the screen, shrinking, and
   goes. */
uint16_t robot_part_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case 0:
		return robot_part_setup(object);
	case 1:
		robot_part_launch(object);
		return robot_part_states_ADDRESS;
	case 2:
		return robot_part_fly_away(object, robot_part_states_ADDRESS);
	}
	unreachable();
}

/* The ninjas' action 2B by its step: a slash on the animation's marked frame. */
uint16_t ninja_slash_action(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case 0:
		ninja_slash_start(object);
		return ninja_slash_steps_ADDRESS;
	case 1:
		ninja_slash_hit(object);
		return ninja_slash_steps_ADDRESS;
	case 2:
		ninja_attack_recover(object);
		return ninja_slash_steps_ADDRESS;
	case 3:
		ninja_attack_end(object);
		return ninja_slash_steps_ADDRESS;
	}
	unreachable();
}

/* The ninjas' action 2D by its step: it throws a star (4D40 type 19) on the animation's marked frame. */
uint16_t ninja_throw_action(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case 0:
		ninja_throw_start(object);
		return ninja_throw_steps_ADDRESS;
	case 1:
		return ninja_throw_release(object, ninja_throw_steps_ADDRESS);
	case 2:
		ninja_attack_end(object);
		return ninja_throw_steps_ADDRESS;
	}
	unreachable();
}

/* Runs a ninja's thrown star by its step; it goes when it hits something, leaves its floor or the
   screen. */
uint16_t ninja_star_update(struct object *object, uint8_t state)
{
	uint32_t no_floor = 0, on_screen = 0;
	uint8_t cell = 0;
	uint16_t floor_cell = 0, states = 0;
	uint8_t flags = 0;

	states = ninja_star_states_ADDRESS;
	switch (state & 0x7Fu)
	{
	case 0:
		states = ninja_star_setup(object);
		break;
	case 1:
		ninja_star_fly();
		break;
	}
	remove_off_screen(object, on_screen);
	flags = object->flags;
	if (flags == 0u)
		return states;
	if ((flags & 0x20u) != 0u)
		object->flags = 0u;
	else
	{
		floor_cell = 0u;
		vector_floor_at_offset(object, &floor_cell, &no_floor);
		cell = (uint8_t)(floor_cell >> 8);
		if ((int8_t)cell < 0 || (uint8_t)object->floor_z < (uint8_t)((cell & 0xFu) << 3))
		{
			object->flags = 0u;
			return states;
		}
	}
	return states;
}

/* Runs a piece of the beaten robot by its step: it flies up, falls, bounces once and bursts into sparks. */
uint16_t robot_piece_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case 0:
		return robot_piece_setup(object);
	case 1:
		robot_piece_wait(object);
		return robot_piece_states_ADDRESS;
	case 2:
		robot_piece_fall(object);
		return robot_piece_states_ADDRESS;
	case 3:
		robot_piece_bounce(object);
		return robot_piece_states_ADDRESS;
	case 4:
		robot_piece_burst(object);
		return robot_piece_states_ADDRESS;
	}
	unreachable();
}

/* The ninjas' action 2E by its step: a high jump at the player that strikes on the way down. */
uint16_t ninja_jump_attack_action(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case 0:
		return ninja_jump_attack_start(object);
	case 1:
		ninja_jump_attack_take_off(object);
		return ninja_jump_attack_steps_ADDRESS;
	case 2:
		ninja_jump_attack_spin(object);
		return ninja_jump_attack_steps_ADDRESS;
	case 3:
		ninja_jump_attack_dive(object);
		return ninja_jump_attack_steps_ADDRESS;
	case 4:
		ninja_jump_attack_fall(object);
		return ninja_jump_attack_steps_ADDRESS;
	}
	unreachable();
}

/* The ninjas' action 2F by its step: it runs at the player and leaps into a slash, bouncing off the
   screen's edge. */
uint16_t ninja_rush_action(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case 0:
		ninja_rush_start(object);
		return ninja_rush_steps_ADDRESS;
	case 1:
		ninja_rush_run(object);
		return ninja_rush_steps_ADDRESS;
	case 2:
		ninja_rush_leap(object);
		return ninja_rush_steps_ADDRESS;
	case 3:
		ninja_rush_end(object);
		return ninja_rush_steps_ADDRESS;
	}
	unreachable();
}

/* The ninjas' action 30 by its step: a strike while it hops back. */
uint16_t ninja_hop_strike_action(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case 0:
		ninja_hop_strike_start(object);
		return ninja_hop_strike_steps_ADDRESS;
	case 1:
		ninja_hop_strike_hit(object);
		return ninja_hop_strike_steps_ADDRESS;
	case 2:
		ninja_attack_recover(object);
		return ninja_hop_strike_steps_ADDRESS;
	case 3:
		ninja_attack_end(object);
		return ninja_hop_strike_steps_ADDRESS;
	}
	unreachable();
}

/* Runs a ninja that only fights hand to hand (stage 7) by its step; checks its hits and removes it off
   screen. */
uint32_t ninja_fighter_update(struct object *object, uint8_t state)
{
	uint16_t ignored16 = 0;
	uint32_t ignored = 0, left_caller = 0;

	switch (state & 0x7Fu)
	{
	case 0:
		ninja_fighter_setup(object);
		break;
	case 1:
		ninja_come_in(object);
		break;
	case 2:
		vector_enemy_think(object);
		break;
	case 3:
		vector_enemy_act(object, &ignored16, &ignored);
		break;
	case 4:
		enemy_hurt(object);
		break;
	case 5:
		vector_enemy_climb(object);
		break;
	}
	vector_enemy_take_special_hit(object, &ignored16, &left_caller);
	vector_remove_past_right_edge(object, ignored16);
	return left_caller;
}

/* Runs stage 7's lift that brings two goons down by its step; removed off screen. */
uint16_t goon_lift_update(struct object *object, uint8_t state)
{
	uint32_t on_screen = 0;
	uint16_t states = 0;

	states = goon_lift_states_ADDRESS;
	switch (state & 0x7Fu)
	{
	case 0:
		states = goon_lift_setup(object);
		break;
	case 1:
		states = goon_lift_arrive(object, states);
		break;
	case 2:
		goon_lift_stop(object);
		break;
	case 3:
		goon_lift_descend(object);
		break;
	case 4:
		goon_lift_settle(object);
		break;
	case 5:
		goon_lift_open(object);
		break;
	case 6:
		goon_lift_rise(object);
		break;
	case 7:
		goon_lift_remove(object);
		break;
	}
	remove_off_screen(object, on_screen);
	return states;
}

/* Runs a part of stage 7's lift by its step: it changes its look at the lift's steps; removed off
   screen. */
uint16_t goon_lift_part_update(struct object *object, uint8_t state)
{
	uint32_t on_screen = 0;
	uint16_t states = 0;

	states = goon_lift_part_states_ADDRESS;
	switch (state & 0x7Fu)
	{
	case 0:
		states = goon_lift_part_setup(object);
		break;
	case 1:
		states = goon_lift_part_wait_for_lift(object);
		break;
	case 2:
		goon_lift_part_change(object);
		break;
	case 3:
		goon_lift_part_idle();
		break;
	}
	remove_off_screen(object, on_screen);
	return states;
}

/* The ninjas' action 32 by its step: it vanishes in a puff of smoke, moves hidden toward the player and
   appears again. */
uint16_t ninja_vanish_action(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case 0:
		ninja_vanish_start(object);
		return ninja_vanish_steps_ADDRESS;
	case 1:
		ninja_vanish_puff(object);
		return ninja_vanish_steps_ADDRESS;
	case 2:
		ninja_vanish_move(object);
		return ninja_vanish_steps_ADDRESS;
	case 3:
		ninja_vanish_reappear(object);
		return ninja_vanish_steps_ADDRESS;
	case 4:
		ninja_vanish_solid(object);
		return ninja_vanish_steps_ADDRESS;
	case 5:
		ninja_vanish_end(object);
		return ninja_vanish_steps_ADDRESS;
	}
	unreachable();
}

/* Runs a kind 05 prop a stage event drops in by its step: it moves at the players, bounces away when hit
   and goes after its third landing; removed off screen. */
uint16_t bouncing_prop_update(struct object *object, uint8_t state)
{
	uint32_t on_screen = 0;
	uint16_t states = 0;

	states = bouncing_prop_states_ADDRESS;
	switch (state & 0x7Fu)
	{
	case 0:
		states = bouncing_prop_setup(object);
		break;
	case 1:
	case 2:
		states = ADDRESS(bouncing_prop_follow(object, OBJECT(states)));
		break;
	case 3:
		bouncing_prop_stop(object);
		break;
	case 4:
		bouncing_prop_bounce_start(object);
		break;
	case 5:
		states = bouncing_prop_bounce(object);
		break;
	case 6:
		bouncing_prop_knocked(object);
		break;
	case 0xFEu & 0x7Fu:
		states = bouncing_prop_leave(object);
		break;
	case 0xFFu & 0x7Fu:
		bouncing_prop_fall_in(object);
		break;
	}
	states = bouncing_prop_check_owner(object, OBJECT(states));
	remove_off_screen(object, on_screen);
	return states;
}

/* Runs a spark of the robot's shock by its step: it lasts the frames hit_spark_times gives by its state. */
uint16_t robot_spark_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case 0:
		return robot_spark_setup(object);
	case 1:
		robot_spark_fade(object);
		return robot_spark_states_ADDRESS;
	}
	unreachable();
}

/* Runs the scrap the beaten robot leaves on the floor by its step: it lies there, can be carried, thrown
   or dropped, and bursts when it hits something or lands; removed off screen. */
uint16_t robot_scrap_update(struct object *object, uint8_t state)
{
	uint32_t on_screen = 0;
	uint16_t states = 0;

	states = robot_scrap_states_ADDRESS;
	switch (state & 0x7Fu)
	{
	case 0:
		states = robot_scrap_setup(object);
		break;
	case 1:
	case 2:
		robot_scrap_lie();
		break;
	case 3:
		robot_scrap_pick_up(object);
		break;
	case 4:
		robot_scrap_throw(object);
		break;
	case 5:
		robot_scrap_fly(object);
		break;
	case 6:
		robot_scrap_drop(object);
		break;
	case 7:
		robot_scrap_drop_land(object);
		break;
	case 0xFEu & 0x7Fu:
	case 0xFFu & 0x7Fu:
		states = robot_scrap_burst(object);
		break;
	}
	if ((int8_t)object->state >= 0 && object->state > 2u)
	{
		states = object_take_special_hit(object, states);
		robot_scrap_check_hit(object);
	}
	states = robot_scrap_keep_on_floor(object, states);
	remove_off_screen(object, on_screen);
	return states;
}

/* Runs a ninja that throws stars (stage 7) by its step; checks its hits and removes it off screen. */
uint32_t ninja_thrower_update(struct object *object, uint8_t state)
{
	uint16_t ignored16 = 0;
	uint32_t ignored = 0, left_caller = 0;

	switch (state & 0x7Fu)
	{
	case 0:
		ninja_thrower_setup(object);
		break;
	case 1:
		ninja_come_in(object);
		break;
	case 2:
		vector_enemy_think(object);
		break;
	case 3:
		vector_enemy_act(object, &ignored16, &ignored);
		break;
	case 4:
		enemy_hurt(object);
		break;
	case 5:
		vector_enemy_climb(object);
		break;
	}
	vector_enemy_take_special_hit(object, &ignored16, &left_caller);
	vector_remove_past_right_edge(object, ignored16);
	return left_caller;
}

/* Runs a walking donut (stage 6) by its step: its setup, its way in, the shared enemy steps; checks its
   hits and removes it off screen. */
uint32_t donut_update(struct object *object, uint8_t state)
{
	uint16_t ignored16 = 0;
	uint32_t ignored = 0, left_caller = 0;

	switch (state & 0x7Fu)
	{
	case 0:
		donut_setup(object);
		break;
	case 1:
		donut_come_in(object);
		break;
	case 2:
		vector_enemy_think(object);
		break;
	case 3:
		vector_enemy_act(object, &ignored16, &ignored);
		break;
	case 4:
		enemy_hurt(object);
		break;
	case 5:
		vector_enemy_climb(object);
		break;
	}
	vector_enemy_take_special_hit(object, &ignored16, &left_caller);
	vector_remove_past_right_edge(object, ignored16);
	return left_caller;
}

/* Runs the flying kind B8 thrower (stage 6) by its step; checks its hits. */
void flying_saxophone_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case 0:
		flying_saxophone_setup(object);
		break;
	case 1:
		flying_saxophone_come_in(object);
		break;
	case 2:
		flying_saxophone_fly(object);
		break;
	case 3:
		flying_saxophone_volley(object);
		break;
	case 4:
		flying_saxophone_single_throw(object);
		break;
	case 0xFEu & 0x7Fu:
		flying_saxophone_die(object);
		break;
	case 0xFFu & 0x7Fu:
		flying_saxophone_hurt(object);
		break;
	}
	object_take_special_hit(object, 0u);
}

/* The robot's action 39 by its step: it steps forward with a shock (animation 9D) that puts in sparks by
   robot_sparks_by_frame_9d. */
uint16_t robot_advance_shock_action(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case 0:
		robot_advance_shock_start(object);
		return robot_advance_shock_steps_ADDRESS;
	case 1:
		return ADDRESS(robot_advance_shock_sparks(object, OBJECT(robot_advance_shock_steps_ADDRESS)));
	case 2:
		robot_attack_end(object);
		return robot_advance_shock_steps_ADDRESS;
	}
	unreachable();
}

/* The donut's action 3A by its step: it rolls at the player fast for 32 frames. */
uint16_t donut_roll_action(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case 0:
		donut_roll_start(object);
		return donut_roll_steps_ADDRESS;
	case 1:
		donut_roll_go(object);
		return donut_roll_steps_ADDRESS;
	case 2:
		donut_roll_end(object);
		return donut_roll_steps_ADDRESS;
	}
	unreachable();
}

/* The donut's action 3B by its step: it throws a small donut (5280 type DE) on the animation's marked
   frame. */
uint16_t donut_throw_action(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case 0:
		donut_throw_start(object);
		return donut_throw_steps_ADDRESS;
	case 1:
		return donut_throw_release(object, donut_throw_steps_ADDRESS);
	case 2:
		donut_throw_end(object);
		return donut_throw_steps_ADDRESS;
	}
	unreachable();
}

/* Runs what the donut throws by its step: it flies straight, fast; removed off screen. */
uint16_t donut_shot_update(struct object *object, uint8_t state)
{
	uint32_t on_screen = 0;
	uint16_t states = 0;

	states = donut_shot_states_ADDRESS;
	switch (state & 0x7Fu)
	{
	case 0:
		states = donut_shot_setup(object);
		break;
	case 1:
		donut_shot_fly();
		break;
	}
	remove_off_screen(object, on_screen);
	return states;
}

/* Runs what the kind B8 flyer throws by its step: thrown up, it falls and bursts where it lands. */
uint16_t flying_saxophone_shot_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case 0:
		return flying_saxophone_shot_setup(object);
	case 1:
		flying_saxophone_shot_fall(object);
		return flying_saxophone_shot_states_ADDRESS;
	case 2:
		flying_saxophone_shot_burst(object);
		return flying_saxophone_shot_states_ADDRESS;
	case 3:
		flying_saxophone_shot_remove(object);
		return flying_saxophone_shot_states_ADDRESS;
	}
	unreachable();
}

/* The handler of the stage events' type 02: does nothing. */
void empty_stage_event_02(void)
{
}

/* An object handler of bank 1A that does nothing. */
void empty_object_handler_1a(void)
{
}

/* Runs the Dreamland boss's shadow by its step. */
uint16_t dreamland_boss_shadow_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case 0:
		return dreamland_boss_shadow_setup(object);
	case 1:
		return ADDRESS(dreamland_boss_shadow_follow(object));
	}
	unreachable();
}

/* Runs the Dreamland boss (stage 6) by its step. */
void dreamland_boss_update(struct object *object, uint8_t step)
{
	dreamland_boss_run_step(object, step);
}

/* Runs a piece of the boss's chain of balls by its step (the base, a link), then keeps it facing as its
   holder does. */
struct object *dreamland_boss_chain_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case 0:
		dreamland_boss_chain_setup(object);
		break;
	case 1:
		dreamland_boss_chain_lead(object);
		break;
	case 2:
		dreamland_boss_chain_link_setup(object);
		break;
	case 3:
		dreamland_boss_chain_link_order(object);
		break;
	case 4:
		dreamland_boss_chain_link_follow(object);
		break;
	case 0xFEu & 0x7Fu:
	case 0xFFu & 0x7Fu:
		dreamland_boss_chain_pop(object);
		break;
	}
	return dreamland_boss_chain_follow_facing(object);
}

/* Runs the head of the boss's chain by its step: it follows its paths and lashes out. */
struct object *dreamland_boss_chain_head_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case 0:
		dreamland_boss_chain_head_setup(object);
		break;
	case 1:
		dreamland_boss_chain_head_follow_path(object);
		break;
	case 2:
		dreamland_boss_chain_head_choose_lash(object);
		break;
	case 3:
		dreamland_boss_chain_head_lash(object);
		break;
	case 4:
		dreamland_boss_chain_head_withdraw(object);
		break;
	case 5:
		dreamland_boss_chain_head_retract(object);
		break;
	case 0xFEu & 0x7Fu:
	case 0xFFu & 0x7Fu:
		dreamland_boss_chain_pop(object);
		break;
	}
	return dreamland_boss_chain_follow_facing(object);
}

/* Runs a kind BB object that puts out a chain of balls and keeps facing the nearest player, by its step. */
void chain_holder_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case 0:
		chain_holder_setup(object);
		return;
	case 1:
		chain_holder_put_out_chain(object);
		return;
	case 2:
		chain_holder_watch(object);
		return;
	}
}

/* Runs a ball the Dreamland boss spits by its step; it bursts when it hits something, and stretches with
   its speed in depth. */
struct object *boss_ball_update(struct object *object, uint8_t state)
{
	struct object *states = NULL;
	uint16_t y_speed = 0, y_speed_size = 0;

	states = OBJECT(boss_ball_states_ADDRESS);
	switch (state & 0x7Fu)
	{
	case 0:
		states = boss_ball_setup(object);
		break;
	case 1:
		states = boss_ball_fly_out(object, states);
		break;
	case 2:
		states = boss_ball_home_in(object, states);
		break;
	case 3:
		states = boss_ball_land(object, states);
		break;
	case 4:
	case 7:
		boss_ball_burst_out(object);
		break;
	case 5:
	case 8:
		boss_ball_remove(object);
		break;
	case 6:
		boss_ball_burst(object);
		break;
	}
	if ((object->flags & 0x20u) != 0u)
		object->state = 6u;
	y_speed = object->y_speed;
	y_speed_size = y_speed >> 15 ? 0u - y_speed : y_speed;
	object->zoom_x = (y_speed_size >> 3) + 0x40u;
	object->flags |= 0x10u;
	face_movement(object);
	return states;
}

/* Runs a puff of the trail the boss's balls leave, by its step. */
uint16_t boss_ball_trail_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case 0:
		return boss_ball_trail_setup(object);
	case 1:
		boss_ball_trail_fade(object);
		return boss_ball_trail_states_ADDRESS;
	}
	unreachable();
}

/* Unused: prints in hex the first enemy's vitality, a scene variable, the camera's x and the cemetery's
   scroll (a debug display). */
void unused_show_debug_values(void)
{
	uint16_t place = 0, value = 0;
	uint16_t camera_x_now = 0, shown_scroll_x = 0, shown_cemetery_scroll = 0;

	place = unused_debug_tile_places[0];
	value = OBJECT_NUMBER(14)->vitality << 8;
	unused_vector_print_hex_byte(place, value);
	place = unused_debug_tile_places[1];
	value = ram.dreamland_boss_phase_vitality << 8;
	unused_vector_print_hex_byte(place, value);
	camera_x_now = ram.camera_x;
	shown_scroll_x = camera_x_now + 0x150u;
	ram.debug_value = shown_scroll_x;
	place = unused_debug_tile_places[6];
	value = ram.debug_value_high << 8;
	unused_vector_print_hex_byte(place, value);
	place = unused_debug_tile_places[7];
	value = ram.debug_value_low << 8;
	unused_vector_print_hex_byte(place, value);
	shown_cemetery_scroll = ram.cemetery_scroll;
	ram.debug_value = shown_cemetery_scroll;
	place = unused_debug_tile_places[8];
	value = ram.debug_value_high << 8;
	unused_vector_print_hex_byte(place, value);
	place = unused_debug_tile_places[9];
	value = ram.debug_value_low << 8;
	unused_vector_print_hex_byte(place, value);
}
