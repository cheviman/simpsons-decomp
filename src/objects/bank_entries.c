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
void fat_goon_grabber_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case FAT_GOON_GRABBER_START:
		fat_goon_grabber_start(object);
		break;
	case ENEMY_THINK:
		vector_enemy_think(object);
		break;
	case ENEMY_ACT:
		vector_enemy_act(object);
		break;
	case ENEMY_REACT:
		vector_enemy_react(object);
		break;
	case ENEMY_CLIMB:
		vector_enemy_climb(object);
		break;
	}
	vector_enemy_take_special_hit(object);
	vector_remove_past_right_edge(object);
}

/* Runs the fat goon with a mallet: its start, then the enemies' shared fight by its step. */
void mallet_goon_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case MALLET_GOON_START:
		mallet_goon_start(object);
		break;
	case ENEMY_THINK:
		vector_enemy_think(object);
		break;
	case ENEMY_ACT:
		vector_enemy_act(object);
		break;
	case ENEMY_REACT:
		vector_enemy_react(object);
		break;
	case ENEMY_CLIMB:
		vector_enemy_climb(object);
		break;
	}
	vector_enemy_take_special_hit(object);
	vector_remove_past_right_edge(object);
}

/* Runs the police car by its step: drives in, stops, then reacts to the players' hits. */
void police_car_update(struct object *object, uint8_t state)
{
	uint32_t on_screen = 0;

	switch (state & 0x7Fu)
	{
	case POLICE_CAR_START:
		police_car_start(object);
		break;
	case POLICE_CAR_DRIVE_IN:
		police_car_drive_in(object);
		break;
	case POLICE_CAR_STOPPED:
		police_car_stopped(object);
		break;
	case POLICE_CAR_WAIT:
		police_car_wait(object);
		break;
	case POLICE_CAR_LEAVE:
		police_car_leave(object);
		break;
	case POLICE_CAR_DRIVING_OFF:
		police_car_driving_off(object);
		break;
	case POLICE_CAR_HIT_STEPS & 0x7Fu:
	case POLICE_CAR_HIT_STEPS_2 & 0x7Fu:
		police_car_hit_steps(object);
		break;
	}
	remove_off_screen(object, on_screen);
}

/* The fat goon walks up to its target and strikes, by the step of this action. */
void fat_goon_walk_up_strike_update(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case FAT_GOON_WALK_UP:
		fat_goon_walk_up(object);
		return;
	case FAT_GOON_WALK_UP_TO_TARGET:
		fat_goon_walk_up_to_target(object);
		return;
	case FAT_GOON_WALK_UP_SWING:
		fat_goon_walk_up_swing(object);
		return;
	case FAT_GOON_WALK_UP_HIT:
		fat_goon_walk_up_hit(object);
		return;
	case FAT_GOON_WALK_UP_STRIKE_RECOVER:
		fat_goon_strike_recover(object);
		return;
	case FAT_GOON_WALK_UP_STRIKE_END:
		fat_goon_strike_end(object);
		return;
	}
	unreachable();
}

/* The fat goon jumps and lands on its target, by the step of this action. */
void fat_goon_body_slam_update(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case FAT_GOON_BODY_SLAM_WIND_UP:
		fat_goon_body_slam_wind_up(object);
		return;
	case FAT_GOON_BODY_SLAM_JUMP:
		fat_goon_body_slam_jump(object);
		return;
	case FAT_GOON_BODY_SLAM_FALL:
		fat_goon_body_slam_fall(object);
		return;
	case FAT_GOON_BODY_SLAM_BOUNCE:
		fat_goon_body_slam_bounce(object);
		return;
	case FAT_GOON_BODY_SLAM_END:
		fat_goon_body_slam_end(object);
		return;
	}
	unreachable();
}

/* The fat goon winds up and strikes, by the step of this action. */
void fat_goon_strike_update(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case FAT_GOON_STRIKE_WIND_UP:
		fat_goon_strike_wind_up(object);
		return;
	case FAT_GOON_STRIKE_SWING:
		fat_goon_strike_swing(object);
		return;
	case FAT_GOON_STRIKE_HIT:
		fat_goon_strike_hit(object);
		return;
	case FAT_GOON_STRIKE_RECOVER:
		fat_goon_strike_recover(object);
		return;
	case FAT_GOON_STRIKE_END:
		fat_goon_strike_end(object);
		return;
	}
	unreachable();
}

/* The fat goon winds up and strikes further out, by the step of this action. */
void fat_goon_reach_strike_update(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case FAT_GOON_STRIKE_WIND_UP:
		fat_goon_strike_wind_up(object);
		return;
	case FAT_GOON_REACH_STRIKE_SWING:
		fat_goon_reach_strike_swing(object);
		return;
	case FAT_GOON_REACH_STRIKE_HIT:
		fat_goon_reach_strike_hit(object);
		return;
	case FAT_GOON_STRIKE_RECOVER:
		fat_goon_strike_recover(object);
		return;
	case FAT_GOON_STRIKE_END:
		fat_goon_strike_end(object);
		return;
	}
	unreachable();
}

/* Runs the fat goon that carries an obstacle in and throws it, then fights. */
void fat_goon_thrower_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case FAT_GOON_THROWER_START:
		fat_goon_thrower_start(object);
		break;
	case FAT_GOON_THROWER_STEPS:
		fat_goon_thrower_steps(object);
		break;
	case ENEMY_THINK:
		vector_enemy_think(object);
		break;
	case ENEMY_ACT:
		vector_enemy_act(object);
		break;
	case ENEMY_REACT:
		vector_enemy_react(object);
		break;
	case ENEMY_CLIMB:
		vector_enemy_climb(object);
		break;
	}
	vector_enemy_take_special_hit(object);
	vector_remove_past_right_edge(object);
}

/* Runs the fat goon that comes down from far away under a balloon, then fights. */
void fat_goon_descent_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case FAT_GOON_DESCENT_START:
		fat_goon_descent_start(object);
		break;
	case FAT_GOON_DESCENT_STEPS:
		fat_goon_descent_steps(object);
		break;
	case ENEMY_THINK:
		vector_enemy_think(object);
		break;
	case ENEMY_ACT:
		vector_enemy_act(object);
		break;
	case ENEMY_REACT:
		vector_enemy_react(object);
		break;
	case ENEMY_CLIMB:
		vector_enemy_climb(object);
		break;
	}
	vector_enemy_take_special_hit(object);
	vector_remove_past_right_edge(object);
}

/* Runs the balloon a descending fat goon lets go of, by its step. */
void descent_balloon_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case DESCENT_BALLOON_START:
		descent_balloon_start(object);
		return;
	case DESCENT_BALLOON_WAIT:
		descent_balloon_wait();
		return;
	case DESCENT_BALLOON_RELEASE:
		descent_balloon_release(object);
		return;
	case DESCENT_BALLOON_FLY_AWAY:
		descent_balloon_fly_away(object);
		return;
	}
	unreachable();
}

/* Runs the fat goon that walks in for a time and then fights. */
void fat_goon_walk_in_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case FAT_GOON_WALK_IN_START:
		fat_goon_walk_in_start(object);
		break;
	case FAT_GOON_WALK_IN_STEPS:
		fat_goon_walk_in_steps(object);
		break;
	case ENEMY_THINK:
		vector_enemy_think(object);
		break;
	case ENEMY_ACT:
		vector_enemy_act(object);
		break;
	case ENEMY_REACT:
		vector_enemy_react(object);
		break;
	case ENEMY_CLIMB:
		vector_enemy_climb(object);
		break;
	}
	vector_enemy_take_special_hit(object);
	vector_remove_past_right_edge(object);
}

/* Runs the fat goon that shows after a wait and moves onto the floor, then fights. */
void fat_goon_delayed_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case FAT_GOON_DELAYED_START:
		fat_goon_delayed_start(object);
		break;
	case FAT_GOON_DELAYED_STEPS:
		fat_goon_delayed_steps(object);
		break;
	case ENEMY_THINK:
		vector_enemy_think(object);
		break;
	case ENEMY_ACT:
		vector_enemy_act(object);
		break;
	case ENEMY_REACT:
		vector_enemy_react(object);
		break;
	case ENEMY_CLIMB:
		vector_enemy_climb(object);
		break;
	}
	vector_enemy_take_special_hit(object);
	vector_remove_past_right_edge(object);
}

/* Runs the fat goon that comes from the back of the stage, then fights. */
void fat_goon_from_back_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case FAT_GOON_FROM_BACK_START:
		fat_goon_from_back_start(object);
		break;
	case FAT_GOON_FROM_BACK_STEPS:
		fat_goon_from_back_steps(object);
		break;
	case ENEMY_THINK:
		vector_enemy_think(object);
		break;
	case ENEMY_ACT:
		vector_enemy_act(object);
		break;
	case ENEMY_REACT:
		vector_enemy_react(object);
		break;
	case ENEMY_CLIMB:
		vector_enemy_climb(object);
		break;
	}
	vector_enemy_take_special_hit(object);
	vector_remove_past_right_edge(object);
}

/* Runs enemy action 29: the fat goon backs into its target. */
void fat_goon_bump_update(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case FAT_GOON_BUMP_WIND_UP:
		fat_goon_bump_wind_up(object);
		return;
	case FAT_GOON_BUMP_MOVE:
		fat_goon_bump_move(object);
		return;
	case FAT_GOON_BUMP_STOP:
		fat_goon_bump_stop(object);
		return;
	case FAT_GOON_BUMP_END:
		fat_goon_bump_end(object);
		return;
	}
	unreachable();
}

/* The fat goon's strongest strike, by the step of this action. */
void fat_goon_heavy_strike_update(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case FAT_GOON_HEAVY_STRIKE_SWING:
		fat_goon_heavy_strike_swing(object);
		return;
	case FAT_GOON_HEAVY_STRIKE_HIT:
		fat_goon_heavy_strike_hit(object);
		return;
	case FAT_GOON_HEAVY_STRIKE_RECOVER:
		fat_goon_strike_recover(object);
		return;
	case FAT_GOON_HEAVY_STRIKE_END:
		fat_goon_strike_end(object);
		return;
	}
	unreachable();
}

/* An action of the fat goon whose first step does nothing, so the action never ends. */
void fat_goon_idle_action_update(uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case 0:
		break;
	}
	fat_goon_action_wait();
}

/* Runs the fat goon that walks up the screen into the stage, onto the ground, then fights. */
void fat_goon_entrance_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case FAT_GOON_ENTRANCE_START:
		fat_goon_entrance_start(object);
		break;
	case FAT_GOON_ENTRANCE_STEPS:
		fat_goon_entrance_steps(object);
		break;
	case ENEMY_THINK:
		vector_enemy_think(object);
		break;
	case ENEMY_ACT:
		vector_enemy_act(object);
		break;
	case ENEMY_REACT:
		vector_enemy_react(object);
		break;
	case ENEMY_CLIMB:
		vector_enemy_climb(object);
		break;
	}
	vector_enemy_take_special_hit(object);
	vector_remove_past_right_edge(object);
}

/* Runs the fat goon that drops in and walks a route to its floor, then fights. */
void fat_goon_drop_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case FAT_GOON_DROP_START:
		fat_goon_drop_start(object);
		break;
	case FAT_GOON_DROP_ROUTE_UPDATE:
		fat_goon_drop_route_update(object);
		break;
	case ENEMY_THINK:
		vector_enemy_think(object);
		break;
	case ENEMY_ACT:
		vector_enemy_act(object);
		break;
	case ENEMY_REACT:
		vector_enemy_react(object);
		break;
	case ENEMY_CLIMB:
		vector_enemy_climb(object);
		break;
	}
	vector_enemy_take_special_hit(object);
	vector_remove_past_right_edge(object);
}

/* Runs a prop standing in the stage until the scroll takes it away. */
void prop_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case PROP_START:
		prop_start(object);
		return;
	case PROP_LEAVE:
		prop_leave(object);
		return;
	}
	unreachable();
}

/* Runs the caged gorilla object that leaps off when its bear starts, by its step. */
void caged_gorilla_leaper_update(struct object *object, uint8_t state)
{
	uint32_t on_screen = 0;

	switch (state & 0x7Fu)
	{
	case CAGED_GORILLA_LEAPER_START:
		caged_gorilla_leaper_start(object);
		break;
	case CAGED_GORILLA_LEAPER_JUMP:
		caged_gorilla_leaper_jump(object);
		break;
	case CAGED_GORILLA_LEAPER_FALL:
		caged_gorilla_leaper_fall(object);
		break;
	case CAGED_GORILLA_LEAPER_CRASH:
		caged_gorilla_leaper_crash(object);
		break;
	case CAGED_GORILLA_LEAPER_WAIT:
		caged_gorilla_leaper_wait(object);
		break;
	case CAGED_GORILLA_LEAPER_VANISH:
		caged_gorilla_leaper_vanish(object);
		break;
	case CAGED_GORILLA_LEAPER_IDLE:
		caged_gorilla_leaper_idle();
		break;
	}
	remove_off_screen(object, on_screen);
}

/* Runs a Krustyland door that opens to let out objects, by its step. */
void krustyland_door_update(struct object *object, uint8_t state)
{
	uint32_t on_screen = 0;

	switch (state & 0x7Fu)
	{
	case KRUSTYLAND_DOOR_START:
		krustyland_door_start(object);
		break;
	case KRUSTYLAND_DOOR_WAIT_CAMERA:
		krustyland_door_wait_camera(object);
		break;
	case KRUSTYLAND_DOOR_OPEN:
		krustyland_door_open(object);
		break;
	case KRUSTYLAND_DOOR_OPENED:
		krustyland_door_opened(object);
		break;
	case KRUSTYLAND_DOOR_CLOSE:
		krustyland_door_close(object);
		break;
	case KRUSTYLAND_DOOR_CLOSED:
		krustyland_door_closed(object);
		break;
	}
	remove_off_screen(object, on_screen);
}

/* Runs the fat goon that walks up the screen into the stage, onto any floor, then fights. */
void fat_goon_entrance_to_floor_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case FAT_GOON_ENTRANCE_START:
		fat_goon_entrance_start(object);
		break;
	case FAT_GOON_ENTRANCE_TO_FLOOR_STEPS:
		fat_goon_entrance_to_floor_steps(object);
		break;
	case ENEMY_THINK:
		vector_enemy_think(object);
		break;
	case ENEMY_ACT:
		vector_enemy_act(object);
		break;
	case ENEMY_REACT:
		vector_enemy_react(object);
		break;
	case ENEMY_CLIMB:
		vector_enemy_climb(object);
		break;
	}
	vector_enemy_take_special_hit(object);
	vector_remove_past_right_edge(object);
}

/* Runs the drink vendor, which lets out an object each time it is hit, three times. */
void drink_vendor_update(struct object *object, uint8_t state)
{
	uint32_t on_screen = 0;

	switch (state & 0x7Fu)
	{
	case DRINK_VENDOR_START:
		drink_vendor_start(object);
		break;
	case DRINK_VENDOR_WAIT_HIT:
		drink_vendor_wait_hit(object);
		break;
	case DRINK_VENDOR_LET_OUT:
		drink_vendor_let_out(object);
		break;
	case DRINK_VENDOR_WAIT_CHILD:
		drink_vendor_wait_child(object);
		break;
	case DRINK_VENDOR_REST:
		drink_vendor_rest(object);
		break;
	case DRINK_VENDOR_DONE:
		drink_vendor_done();
		break;
	}
	remove_off_screen(object, on_screen);
}

/* Runs the burger eater, which drops food, by its step. */
void burger_eater_update(struct object *object, uint8_t state)
{
	uint32_t on_screen = 0;

	switch (state & 0x7Fu)
	{
	case BURGER_EATER_START:
		burger_eater_start(object);
		break;
	case BURGER_EATER_WAIT:
		burger_eater_wait();
		break;
	case BURGER_EATER_DROP_FOOD:
		burger_eater_drop_food(object);
		break;
	case BURGER_EATER_DONE:
		burger_eater_done();
		break;
	}
	remove_off_screen(object, on_screen);
}

/* Runs the fat goon that stands out of play until it comes on screen or is hit, then fights. */
void fat_goon_waiting_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case FAT_GOON_WAITING_START:
		fat_goon_waiting_start(object);
		break;
	case FAT_GOON_WAITING:
		fat_goon_waiting(object);
		break;
	case ENEMY_THINK:
		vector_enemy_think(object);
		break;
	case ENEMY_ACT:
		vector_enemy_act(object);
		break;
	case ENEMY_REACT:
		vector_enemy_react(object);
		break;
	case ENEMY_CLIMB:
		vector_enemy_climb(object);
		break;
	}
	vector_enemy_take_special_hit(object);
	vector_remove_past_right_edge(object);
}

/* Runs enemy action 38: the fat goon goes for its target, grabs it and squeezes. */
void fat_goon_grab_update(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case FAT_GOON_GRAB_APPROACH:
		fat_goon_grab_approach(object);
		return;
	case FAT_GOON_GRAB:
		fat_goon_grab(object);
		return;
	case FAT_GOON_SQUEEZE:
		fat_goon_squeeze(object);
		return;
	case FAT_GOON_SQUEEZE_AGAIN:
		fat_goon_squeeze_again(object);
		return;
	}
	unreachable();
}

/* Runs a fat goon that strikes: its start, then the enemies' shared fight. */
void fat_goon_puncher_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case FAT_GOON_PUNCHER_START:
		fat_goon_puncher_start(object);
		break;
	case ENEMY_THINK:
		vector_enemy_think(object);
		break;
	case ENEMY_ACT:
		vector_enemy_act(object);
		break;
	case ENEMY_REACT:
		vector_enemy_react(object);
		break;
	case ENEMY_CLIMB:
		vector_enemy_climb(object);
		break;
	}
	vector_enemy_take_special_hit(object);
	vector_remove_past_right_edge(object);
}

/* Runs the plain fat goon: its start, then the enemies' shared fight. */
void fat_goon_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case FAT_GOON_START:
		fat_goon_start(object);
		break;
	case ENEMY_THINK:
		vector_enemy_think(object);
		break;
	case ENEMY_ACT:
		vector_enemy_act(object);
		break;
	case ENEMY_REACT:
		vector_enemy_react(object);
		break;
	case ENEMY_CLIMB:
		vector_enemy_climb(object);
		break;
	}
	vector_enemy_take_special_hit(object);
	vector_remove_past_right_edge(object);
}

/* Runs the fat goon that jumps in from a side of the cemetery, then fights. */
void fat_goon_jump_in_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case FAT_GOON_JUMP_IN_START:
		fat_goon_jump_in_start(object);
		break;
	case FAT_GOON_JUMP_IN_STEPS:
		fat_goon_jump_in_steps(object);
		break;
	case ENEMY_THINK:
		vector_enemy_think(object);
		break;
	case ENEMY_ACT:
		vector_enemy_act(object);
		break;
	case ENEMY_REACT:
		enemy_react_with_pits(object);
		break;
	case ENEMY_CLIMB:
		vector_enemy_climb(object);
		break;
	}
	vector_enemy_take_special_hit(object);
	vector_remove_past_right_edge(object);
}

/* Runs the fat goon that comes up from below the cemetery's floor, then fights. */
void fat_goon_from_below_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case FAT_GOON_FROM_BELOW_START:
		fat_goon_from_below_start(object);
		break;
	case FAT_GOON_FROM_BELOW_STEPS:
		fat_goon_from_below_steps(object);
		break;
	case ENEMY_THINK:
		vector_enemy_think(object);
		break;
	case ENEMY_ACT:
		vector_enemy_act(object);
		break;
	case ENEMY_REACT:
		enemy_react_with_pits(object);
		break;
	case ENEMY_CLIMB:
		vector_enemy_climb(object);
		break;
	}
	vector_enemy_take_special_hit(object);
	vector_remove_past_right_edge(object);
}

/* Runs the stage event that holds the scroll while there are more enemies than its count. */
void scroll_lock_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case SCROLL_LOCK_START:
		scroll_lock_start(object);
		return;
	case SCROLL_LOCK:
		scroll_lock(object);
		return;
	}
}

/* Runs the stage event that holds the scroll and puts in waves of enemies, by its step. */
void enemy_waves_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case ENEMY_WAVES_START:
		enemy_waves_start(object);
		break;
	case ENEMY_WAVES_SPAWN:
		enemy_waves_spawn(object);
		break;
	case ENEMY_WAVES_NEXT:
		enemy_waves_next(object);
		break;
	case ENEMY_WAVES_END:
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
	case CLEARED_WAVE_START:
		cleared_wave_start(object);
		return;
	case CLEARED_WAVE_WAIT:
		cleared_wave_wait(object);
		return;
	}
}

/* Runs a cemetery piece bobbing with the stage, gone out of its height range. */
void cemetery_piece_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case CEMETERY_PIECE_START:
		cemetery_piece_start(object);
		break;
	case CEMETERY_PIECE_BOB:
		cemetery_piece_bob(object);
		break;
	}
	if (object->z < -0x80 || object->z >= 0xA0)
		object->flags = OBJECT_FREE;
}

/* Runs the poster that stands still in stage 8. */
void poster_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case POSTER_START:
		poster_start(object);
		return;
	case POSTER_IDLE:
		poster_idle();
		return;
	}
	unreachable();
}

/* Runs the posters of stage 7 that come in pairs, gone near the left edge. */
void poster_pair_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case POSTER_PAIR_START:
		poster_pair_start(object);
		return;
	case POSTER_PAIR_LEAVE:
		poster_pair_leave(object);
		return;
	}
	unreachable();
}

/* Runs Bleeding Gums Murphy, who reacts to three hits, by his step. */
void bleeding_gums_murphy_update(struct object *object, uint8_t state)
{
	uint32_t on_screen = 0;

	switch (state & 0x7Fu)
	{
	case BLEEDING_GUMS_MURPHY_START:
		bleeding_gums_murphy_start(object);
		break;
	case BLEEDING_GUMS_MURPHY_WAIT_HIT:
		bleeding_gums_murphy_wait_hit(object);
		break;
	case BLEEDING_GUMS_MURPHY_HIT_END:
		bleeding_gums_murphy_hit_end(object);
		break;
	case BLEEDING_GUMS_MURPHY_REST:
		bleeding_gums_murphy_rest(object);
		break;
	case BLEEDING_GUMS_MURPHY_DONE:
		bleeding_gums_murphy_done();
		break;
	}
	remove_off_screen(object, on_screen);
}

/* Runs the ball of the dreamland boss that is flung off, shrinking until it vanishes. */
void dream_ball_fling_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case DREAM_BALL_FLING_START:
		dream_ball_fling_start(object);
		return;
	case DREAM_BALL_FLING_SHRINK:
		dream_ball_fling_shrink(object);
		return;
	}
	unreachable();
}

/* Runs a scenery object that writes its shape into the floor map as the scroll brings it in; nothing
   puts one in. */
void floor_blocker_update(struct object *object, uint8_t state)
{
	uint32_t on_screen = 0;

	switch (state & 0x7Fu)
	{
	case FLOOR_BLOCKER_START:
		floor_blocker_start(object);
		break;
	case FLOOR_BLOCKER_STEPS:
		floor_blocker_steps(object);
		break;
	case FLOOR_BLOCKER_WAIT:
		floor_blocker_wait();
		break;
	}
	remove_off_screen(object, on_screen);
}

/* Runs the hat a goon with a hat throws: it flies out and back, hurting what it touches. */
void goon_hat_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case GOON_HAT_THROW_START:
		goon_hat_throw_start(object);
		break;
	case GOON_HAT_TURN_BACK:
		goon_hat_turn_back(object);
		break;
	case GOON_HAT_RETURN:
		goon_hat_return(object);
		break;
	case GOON_HAT_DONE:
		goon_hat_done();
		break;
	case OBJECT_BEATEN & 0x7Fu:
	case OBJECT_HURT & 0x7Fu:
		goon_hat_burst_steps(object);
		break;
	}
	goon_hat_check_thrower(object);
	goon_hat_floor_priority(object);
	object_take_special_hit(object);
	if (!X_BETWEEN(object->x, PAST_LEFT(0x40), PAST_RIGHT(0x40)))
		object->flags = OBJECT_FREE;
	if ((object->state & 0x80u) != 0u)
		return;
	if ((object->timer & 3u) != 0u)
	{
		object->damage = 0u;
		object->attack = HIT_NONE;
		return;
	}
	object->damage = 2u;
	object->attack = HIT_BLOW;
}

/* Unused: a handler that does nothing, for one of the objects the others put in; no such object is ever
   put in. */
void empty_child_type_03_handler(void)
{
}

/* Unused: another handler that does nothing, for one of the objects the others put in; no such object is
   ever put in. */
void empty_child_type_04_handler(void)
{
}

/* Runs a fat goon that grabs and body-slams: its start, then the enemies' shared fight. */
void fat_goon_jumper_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case FAT_GOON_JUMPER_START:
		fat_goon_jumper_start(object);
		break;
	case ENEMY_THINK:
		vector_enemy_think(object);
		break;
	case ENEMY_ACT:
		vector_enemy_act(object);
		break;
	case ENEMY_REACT:
		vector_enemy_react(object);
		break;
	case ENEMY_CLIMB:
		vector_enemy_climb(object);
		break;
	}
	vector_enemy_take_special_hit(object);
	vector_remove_past_right_edge(object);
}

/* The fat goon walks away from its target for a while, by the step of this action. */
void fat_goon_back_off_update(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case FAT_GOON_BACK_OFF:
		fat_goon_back_off(object);
		return;
	case FAT_GOON_BACK_OFF_END:
		fat_goon_back_off_end(object);
		return;
	}
	unreachable();
}

/* Runs the unseen object that puts in another object, Moe, once the camera gets there. */
void moe_spawner_update(struct object *object, uint8_t state)
{
	uint32_t on_screen = 0;

	switch (state & 0x7Fu)
	{
	case MOE_SPAWNER_START:
		moe_spawner_start(object);
		break;
	case MOE_SPAWNER_PUT_IN_OBJECT:
		moe_spawner_put_in_object(object);
		break;
	case MOE_SPAWNER_WAIT:
		moe_spawner_wait();
		break;
	}
	remove_off_screen(object, on_screen);
}

/* Runs a piece of stage 1's scenery that no one can walk into, gone once off screen. */
void solid_scenery_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case SOLID_SCENERY_START:
		solid_scenery_start(object);
		break;
	case SOLID_SCENERY_IDLE:
		solid_scenery_idle();
		break;
	}
	if (!X_BETWEEN(object->x, PAST_LEFT(0x40), PAST_RIGHT(0x70)))
		object->flags = OBJECT_FREE;
}

/* Runs a door of the police car, which lets goons out once the car has stopped. */
void police_car_door_update(struct object *object, uint8_t state)
{
	uint32_t on_screen = 0;

	switch (state & 0x7Fu)
	{
	case POLICE_CAR_DOOR_START:
		police_car_door_start(object);
		break;
	case POLICE_CAR_DOOR_WAIT_CAR:
		police_car_door_wait_car(object);
		break;
	case POLICE_CAR_DOOR_OPEN:
		police_car_door_open(object);
		break;
	case POLICE_CAR_DOOR_VANISH:
		police_car_door_vanish(object);
		break;
	case POLICE_CAR_DOOR_IDLE:
		police_car_door_idle();
		break;
	}
	remove_off_screen(object, on_screen);
}

/* Runs the obstacle a fat goon carries and throws: carried, thrown, bouncing and breaking. */
void carried_obstacle_update(struct object *object, uint8_t state)
{
	uint16_t screen_offset = 0;

	switch (state & 0x7Fu)
	{
	case CARRIED_OBSTACLE_START:
		carried_obstacle_start(object);
		break;
	case CARRIED_OBSTACLE_HELD:
		carried_obstacle_held(object);
		break;
	case CARRIED_OBSTACLE_THROWN:
		carried_obstacle_thrown(object);
		break;
	case CARRIED_OBSTACLE_FLY:
		carried_obstacle_fly(object);
		break;
	case CARRIED_OBSTACLE_BOUNCE:
		carried_obstacle_bounce(object);
		break;
	case CARRIED_OBSTACLE_LAND:
		carried_obstacle_land(object);
		break;
	case CARRIED_OBSTACLE_SLIDE:
		carried_obstacle_slide(object);
		break;
	case CARRIED_OBSTACLE_BREAK_STEPS:
	case OBJECT_BEATEN & 0x7Fu:
		carried_obstacle_break_steps(object);
		break;
	case CARRIED_OBSTACLE_DROP_STEPS:
	case OBJECT_HURT & 0x7Fu:
		carried_obstacle_drop_steps(object);
		break;
	}
	object_take_special_hit(object);
	carried_obstacle_check_floor(object);
	if (object->flags != OBJECT_FREE)
	{
		screen_offset = object->x - PAST_LEFT(0x30);
		if (screen_offset >= SCREEN_SPAN(0x30, 0x30))
			object->flags = OBJECT_FREE;
	}
}

/* Runs the scenery of stage 2 that sets its shape in the floor, then charges with two goons; each of its
   parts has its own steps. */
void charging_scenery_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case CHARGING_SCENERY_START:
		charging_scenery_start(object);
		break;
	case CHARGING_SCENERY_WAIT_SHAPE:
		charging_scenery_wait_shape(object);
		break;
	case CHARGING_SCENERY_WAIT_TARGET:
		charging_scenery_wait_target(object);
		break;
	case CHARGING_SCENERY_CHARGE:
		charging_scenery_charge(object);
		break;
	}
	switch (object->charging_scenery.part & 0x7Fu)
	{
	case CHARGING_SCENERY_FIRST_PART:
		charging_scenery_first_part(object);
		return;
	case CHARGING_SCENERY_SECOND_PART:
		charging_scenery_second_part(object);
		return;
	case CHARGING_SCENERY_LAST_PART:
		charging_scenery_last_part(object);
		return;
	case CHARGING_SCENERY_PART_WAIT:
		charging_scenery_part_wait();
		return;
	}
	unreachable();
}

/* Runs a piece flying off the platform scenery when it crashes. */
void scenery_debris_update(struct object *object, uint8_t state)
{
	uint32_t on_screen = 0;

	switch (state & 0x7Fu)
	{
	case SCENERY_DEBRIS_START:
		scenery_debris_start(object);
		break;
	case SCENERY_DEBRIS_BOUNCE:
		scenery_debris_bounce(object);
		break;
	case SCENERY_DEBRIS_LAND:
		scenery_debris_land(object);
		break;
	case SCENERY_DEBRIS_IDLE:
		scenery_debris_idle();
		break;
	}
	remove_off_screen(object, on_screen);
}

/* Runs an obstacle that raises the floor under it and can be picked up, thrown and broken. */
void obstacle_update(struct object *object, uint32_t on_screen)
{
	uint8_t state = 0;

	if (remove_off_screen(object, on_screen))
	{
		switch (object->state & 0x7Fu)
		{
		case OBSTACLE_START:
			obstacle_start(object);
			break;
		case OBSTACLE_SETTLE:
			obstacle_settle(object);
			break;
		case OBSTACLE_LIE:
			obstacle_lie();
			break;
		case OBSTACLE_PICK_UP:
			obstacle_pick_up(object);
			break;
		case OBSTACLE_THROW:
			obstacle_throw(object);
			break;
		case OBSTACLE_FLY:
			obstacle_fly(object);
			break;
		case OBSTACLE_REBOUND:
			obstacle_rebound(object);
			break;
		case OBSTACLE_REBOUND_RISE:
			obstacle_rebound_rise(object);
			break;
		case OBSTACLE_REBOUND_FALL:
			obstacle_rebound_fall(object);
			break;
		case OBJECT_BEATEN & 0x7Fu:
			obstacle_smashed_steps(object);
			break;
		case OBJECT_HURT & 0x7Fu:
			obstacle_knocked_steps(object);
			break;
		}
		state = object->state;
		if ((state & 0x80u) == 0u && state < OBSTACLE_THROW)
		{
			object_take_special_hit(object);
			if ((object->state & 0x80u) != 0u)
			{
				ram.points_player_bits = object->points & POINTS_PLAYER;
				object->shadow_player = (object->shadow_player & ~OF_PLAYER) | ram.points_player_bits;
			}
		}
		throwable_follow_floor(object);
	}
}

/* Runs a small object lying in the stage that a player can pick up and throw at the enemies. */
void throwable_update(struct object *object, uint32_t on_screen)
{
	if (remove_off_screen(object, on_screen) == 0u)
		return;
	switch (object->state & 0x7Fu)
	{
	case THROWABLE_START:
		throwable_start(object);
		break;
	case THROWABLE_LIE:
	case THROWABLE_LIE_2:
		throwable_lie();
		break;
	case THROWABLE_PICK_UP:
		throwable_pick_up(object);
		break;
	case THROWABLE_THROW:
		throwable_throw(object);
		break;
	case THROWABLE_HURT_ENEMIES:
		throwable_hurt_enemies(object);
		break;
	case THROWABLE_REBOUND:
		throwable_rebound(object);
		break;
	case THROWABLE_FALL:
		throwable_fall(object);
		break;
	case OBJECT_BEATEN & 0x7Fu:
	case OBJECT_HURT & 0x7Fu:
		throwable_stop_steps(object);
		break;
	}
	if ((object->state & 0x80u) != 0u || object->state <= THROWABLE_LIE_2)
	{
		throwable_follow_floor(object);
		return;
	}
	object_take_special_hit(object);
	throwable_check_hit(object);
	throwable_follow_floor(object);
}

/* Runs the scenery of stage 1 that sets its shape in the floor as it scrolls in; each of its parts has
   its own steps. */
void platform_scenery_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case PLATFORM_SCENERY_START:
		platform_scenery_start(object);
		break;
	case PLATFORM_SCENERY_IDLE:
		platform_scenery_idle();
		break;
	case PLATFORM_SCENERY_REACT:
		platform_scenery_react(object);
		break;
	case PLATFORM_SCENERY_CLEAR_FLOOR:
		platform_scenery_clear_floor(object);
		break;
	case PLATFORM_SCENERY_LAUNCH:
		platform_scenery_launch(object);
		break;
	case PLATFORM_SCENERY_CRASH:
		platform_scenery_crash(object);
		break;
	case PLATFORM_SCENERY_CRASH_WAIT:
		platform_scenery_crash_wait(object);
		break;
	case PLATFORM_SCENERY_VANISH:
		platform_scenery_vanish(object);
		break;
	}
	switch (object->platform_scenery.part & 0x7Fu)
	{
	case PLATFORM_SCENERY_SECOND_PART:
		platform_scenery_second_part(object);
		return;
	case PLATFORM_SCENERY_THIRD_PART:
		platform_scenery_third_part(object);
		return;
	case PLATFORM_SCENERY_FOURTH_PART:
		platform_scenery_fourth_part(object);
		return;
	case PLATFORM_SCENERY_LAST_PART:
		platform_scenery_last_part(object);
		return;
	case PLATFORM_SCENERY_PART_WAIT:
		platform_scenery_part_wait();
		return;
	case PLATFORM_SCENERY_FIRST_PART & 0x7Fu:
		platform_scenery_first_part(object);
		return;
	}
	unreachable();
}

/* Runs a small piece that falls off the shaking scenery when it is hit from above. */
void shaken_bit_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case SHAKEN_BIT_START:
		shaken_bit_start(object);
		return;
	case SHAKEN_BIT_FALL:
		shaken_bit_fall(object);
		return;
	}
	unreachable();
}

/* Runs the scenery that shakes when a player hits it, dropping food five times. */
void shaking_scenery_update(struct object *object, uint8_t state)
{
	uint32_t on_screen = 0;

	switch (state & 0x7Fu)
	{
	case SHAKING_SCENERY_START:
		shaking_scenery_start(object);
		break;
	case SHAKING_SCENERY_IDLE:
		shaking_scenery_idle();
		break;
	case SHAKING_SCENERY_HIT_FROM_ABOVE_STEPS & 0x7Fu:
		shaking_scenery_hit_from_above_steps(object);
		break;
	case OBJECT_BEATEN & 0x7Fu:
		shaking_scenery_shake_steps(object);
		break;
	case OBJECT_HURT & 0x7Fu:
		shaking_scenery_hit_steps(object);
		break;
	}
	object_take_special_hit(object);
	shaking_scenery_check_hit_from_above(object);
	remove_off_screen(object, on_screen);
}

/* Runs an obstacle that raises the floor by 4 steps; nothing puts one in. */
void heavy_obstacle_update(struct object *object, uint32_t on_screen)
{
	uint8_t state = 0;

	if (remove_off_screen(object, on_screen))
	{
		switch (object->state & 0x7Fu)
		{
		case HEAVY_OBSTACLE_START:
			heavy_obstacle_start(object);
			break;
		case HEAVY_OBSTACLE_IDLE:
			heavy_obstacle_idle();
			break;
		case HEAVY_OBSTACLE_HIT_STEPS:
		case HEAVY_OBSTACLE_HIT_STEPS_2:
			heavy_obstacle_hit_steps(object);
			break;
		case OBJECT_BEATEN & 0x7Fu:
			obstacle_smashed_steps(object);
			break;
		case OBJECT_HURT & 0x7Fu:
			obstacle_knocked_steps(object);
			break;
		}
		object_take_special_hit(object);
		state = object->state;
		if ((state & 0x80u) != 0u)
		{
			if (state == OBJECT_HURT && (ram.frame_count & 0x1Fu) == 0u)
				vector_queue_sound(SOUND_CRASH);
			ram.points_player_bits = object->points & POINTS_PLAYER;
			object->shadow_player = (object->shadow_player & ~OF_PLAYER) | ram.points_player_bits;
		}
		throwable_follow_floor(object);
	}
}

/* Runs the woman in an apron, who wanders near her device and runs to it when it is hit; she turns back
   when she strays too far from home. */
void woman_in_apron_update(struct object *object, uint8_t state)
{
	int16_t home_distance = 0;

	switch (state & 0x7Fu)
	{
	case WOMAN_IN_APRON_START:
		woman_in_apron_start(object);
		break;
	case WOMAN_IN_APRON_STOP:
		woman_in_apron_stop(object);
		break;
	case WOMAN_IN_APRON_WANDER:
		woman_in_apron_wander(object);
		break;
	case WOMAN_IN_APRON_RUN_TO_DEVICE:
		woman_in_apron_run_to_device(object);
		break;
	case WOMAN_IN_APRON_REACH_DEVICE:
		woman_in_apron_reach_device(object);
		break;
	case WOMAN_IN_APRON_BEHIND_DEVICE:
		woman_in_apron_behind_device(object);
		break;
	case WOMAN_IN_APRON_COME_BACK:
		woman_in_apron_come_back(object);
		break;
	case WOMAN_IN_APRON_BACK:
		woman_in_apron_back(object);
		break;
	}
	if (!X_BETWEEN(object->x, PAST_LEFT(0x40), PAST_RIGHT(0x40)))
	{
		object->flags = OBJECT_FREE;
		return;
	}
	home_distance = object->x + ram.camera_x - object->woman_in_apron.home_x;
	if ((uint16_t)(home_distance < 0 ? -home_distance : home_distance) < 0x34u)
	{
		object->blocked = 0u;
		return;
	}
	if (object->blocked != 0u)
		return;
	object->blocked++;
	object->x_speed = -object->x_speed;
	face_movement(object);
}

/* Runs the rabbit of stage 2, which flinches when hit and runs off when beaten. */
void rabbit_update(struct object *object, uint8_t state)
{
	uint32_t on_screen = 0;

	switch (state & 0x7Fu)
	{
	case RABBIT_START:
		rabbit_start(object);
		break;
	case RABBIT_STAND:
		rabbit_stand();
		break;
	case RABBIT_WAIT & 0x7Fu:
		rabbit_wait();
		break;
	case OBJECT_BEATEN & 0x7Fu:
		rabbit_beaten(object);
		break;
	case OBJECT_HURT & 0x7Fu:
		rabbit_hit_steps(object);
		break;
	}
	object_take_special_hit(object);
	remove_off_screen(object, on_screen);
}

/* Runs the device of the woman in an apron, which strikes when she works it. */
void woman_in_apron_device_update(struct object *object, uint8_t state)
{
	uint32_t on_screen = 0;

	switch (state & 0x7Fu)
	{
	case WOMAN_IN_APRON_DEVICE_START:
		woman_in_apron_device_start(object);
		break;
	case WOMAN_IN_APRON_DEVICE_WAIT_HIT:
		woman_in_apron_device_wait_hit(object);
		break;
	case WOMAN_IN_APRON_DEVICE_IDLE:
		woman_in_apron_device_idle();
		break;
	case WOMAN_IN_APRON_DEVICE_STRIKE:
		woman_in_apron_device_strike(object);
		break;
	case WOMAN_IN_APRON_DEVICE_STRIKE_END:
		woman_in_apron_device_strike_end(object);
		break;
	case WOMAN_IN_APRON_DEVICE_RESET:
		woman_in_apron_device_reset(object);
		break;
	case WOMAN_IN_APRON_DEVICE_RESET_END:
		woman_in_apron_device_reset_end(object);
		break;
	case WOMAN_IN_APRON_DEVICE_REST:
		woman_in_apron_device_rest(object);
		break;
	}
	remove_off_screen(object, on_screen);
}

/* Runs a throwable that smashes when it lands. */
void timed_throwable_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case THROWABLE_START:
		throwable_start(object);
		break;
	case TIMED_THROWABLE_WAIT:
		timed_throwable_wait(object);
		break;
	case TIMED_THROWABLE_IDLE:
		timed_throwable_idle();
		break;
	case THROWABLE_PICK_UP:
		throwable_pick_up(object);
		break;
	case TIMED_THROWABLE_THROW:
		timed_throwable_throw(object);
		break;
	case THROWABLE_HURT_ENEMIES:
		throwable_hurt_enemies(object);
		break;
	case THROWABLE_REBOUND:
		throwable_rebound(object);
		break;
	case TIMED_THROWABLE_FALL:
		timed_throwable_fall(object);
		break;
	case TIMED_THROWABLE_SMASH_END:
		timed_throwable_smash_end(object);
		break;
	case OBJECT_BEATEN & 0x7Fu:
	case OBJECT_HURT & 0x7Fu:
		heavy_obstacle_hit_steps(object);
		break;
	}
	if ((object->state & 0x80u) != 0u || object->state <= TIMED_THROWABLE_IDLE)
	{
		throwable_follow_floor(object);
		return;
	}
	object_take_special_hit(object);
	throwable_check_hit(object);
	throwable_follow_floor(object);
}

/* Runs a cemetery obstacle that raises the floor and breaks when hit, some into food. */
void cemetery_obstacle_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case CEMETERY_OBSTACLE_START:
		cemetery_obstacle_start(object);
		break;
	case CEMETERY_OBSTACLE_RAISE_FLOOR:
		cemetery_obstacle_raise_floor(object);
		break;
	case CEMETERY_OBSTACLE_WAIT_BOSS:
		cemetery_obstacle_wait_boss(object);
		break;
	case CEMETERY_OBSTACLE_IDLE:
		cemetery_obstacle_idle();
		break;
	case OBJECT_BEATEN & 0x7Fu:
	case OBJECT_HURT & 0x7Fu:
		cemetery_obstacle_broken_steps(object);
		break;
	}
	object_take_special_hit(object);
	check_hits_with_enemies(object);
	object_take_special_hit(object);
}

/* Unused: a handler of the scenery and things that does nothing; no object that would use it is put in. */
void empty_object_type_13_handler(void)
{
}

/* Unused: another handler of the scenery and things that does nothing; no object that would use it is
   put in. */
void empty_object_type_14_handler(void)
{
}

/* Runs the bird that rises, flutters and comes down as an object to pick up. */
void bird_item_update(struct object *object, uint8_t state)
{
	uint32_t on_screen = 0;

	switch (state & 0x7Fu)
	{
	case BIRD_ITEM_START:
		bird_item_start(object);
		break;
	case BIRD_ITEM_RISE:
		bird_item_rise(object);
		break;
	case BIRD_ITEM_FLUTTER:
		bird_item_flutter(object);
		break;
	case BIRD_ITEM_LAND:
		bird_item_land(object);
		break;
	}
	remove_off_screen(object, on_screen);
}

/* Runs the scenery that rises out of the stage once the camera reaches it. */
void rising_scenery_update(struct object *object, uint8_t state)
{
	uint32_t on_screen = 0;

	switch (state & 0x7Fu)
	{
	case RISING_SCENERY_START:
		rising_scenery_start(object);
		break;
	case RISING_SCENERY_WAIT_CAMERA:
		rising_scenery_wait_camera(object);
		break;
	case RISING_SCENERY_RISE:
		rising_scenery_rise(object);
		break;
	}
	remove_off_screen(object, on_screen);
}

/* Runs an obstacle held by another object, dropped when the holder is hit or tossed after a moment. */
void tossed_obstacle_update(struct object *object, uint8_t state)
{
	uint32_t on_screen = 0;

	switch (state & 0x7Fu)
	{
	case CARRIED_OBSTACLE_START:
		carried_obstacle_start(object);
		break;
	case TOSSED_OBSTACLE_HELD:
		tossed_obstacle_held(object);
		break;
	case TOSSED_OBSTACLE_TOSS:
		tossed_obstacle_toss(object);
		break;
	case CARRIED_OBSTACLE_FLY:
		carried_obstacle_fly(object);
		break;
	case CARRIED_OBSTACLE_BOUNCE:
		carried_obstacle_bounce(object);
		break;
	case CARRIED_OBSTACLE_LAND:
		carried_obstacle_land(object);
		break;
	case CARRIED_OBSTACLE_SLIDE:
		carried_obstacle_slide(object);
		break;
	case OBJECT_BEATEN & 0x7Fu:
		carried_obstacle_break_steps(object);
		break;
	case OBJECT_HURT & 0x7Fu:
		carried_obstacle_drop_steps(object);
		break;
	}
	object_take_special_hit(object);
	carried_obstacle_check_floor(object);
	remove_off_screen(object, on_screen);
}

/* Runs the scenery of stage 4 that comes down and rewrites the floor under it. */
void moes_street_scenery_dropper_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case MOES_STREET_SCENERY_DROPPER_START:
		moes_street_scenery_dropper_start(object);
		return;
	case MOES_STREET_SCENERY_DROPPER_WAIT:
		moes_street_scenery_dropper_wait(object);
		return;
	case MOES_STREET_SCENERY_DROPPER_COME_DOWN:
		moes_street_scenery_dropper_come_down(object);
		return;
	case MOES_STREET_SCENERY_DROPPER_LAND:
		moes_street_scenery_dropper_land(object);
		return;
	case MOES_STREET_SCENERY_DROPPER_IDLE:
		moes_street_scenery_dropper_idle();
		return;
	}
	unreachable();
}

/* Runs the scenery of stage 4 that rises away once the boss is beaten. */
void moes_street_scenery_riser_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case MOES_STREET_SCENERY_RISER_START:
		moes_street_scenery_riser_start(object);
		return;
	case MOES_STREET_SCENERY_RISER_WAIT_BOSS:
		moes_street_scenery_riser_wait_boss(object);
		return;
	case MOES_STREET_SCENERY_RISER_RISE_SLOWLY:
		moes_street_scenery_riser_rise_slowly(object);
		return;
	case MOES_STREET_SCENERY_RISER_RISE_FASTER:
		moes_street_scenery_riser_rise_faster(object);
		return;
	case MOES_STREET_SCENERY_RISER_STOP:
		moes_street_scenery_riser_stop(object);
		return;
	case MOES_STREET_SCENERY_RISER_IDLE:
		moes_street_scenery_riser_idle();
		return;
	}
	unreachable();
}

/* Runs an animal that runs across the stage, which a player can pick up and throw. */
void running_animal_update(struct object *object, uint8_t state)
{
	uint32_t on_screen = 0;

	switch (state & 0x7Fu)
	{
	case RUNNING_ANIMAL_START:
		running_animal_start(object);
		break;
	case RUNNING_ANIMAL_RUN:
		running_animal_run(object);
		break;
	case RUNNING_ANIMAL_STOP:
		running_animal_stop(object);
		break;
	case RUNNING_ANIMAL_PICKED_UP:
		running_animal_picked_up(object);
		break;
	case RUNNING_ANIMAL_THROWN:
		running_animal_thrown(object);
		break;
	case RUNNING_ANIMAL_HURT_ENEMIES:
		running_animal_hurt_enemies(object);
		break;
	case RUNNING_ANIMAL_LAND:
		running_animal_land(object);
		break;
	case RUNNING_ANIMAL_IDLE:
		running_animal_idle();
		break;
	case RUNNING_ANIMAL_HIT_STEPS & 0x7Fu:
	case RUNNING_ANIMAL_HIT_STEPS_2 & 0x7Fu:
		running_animal_hit_steps(object);
		break;
	}
	if ((object->state & 0x80u) != 0u)
	{
		remove_off_screen(object, on_screen);
		return;
	}
	face_movement(object);
	throwable_follow_floor(object);
	remove_off_screen(object, on_screen);
}

/* Runs a rock of stage 5's gorge that breaks when hit. */
void gorge_rock_update(struct object *object, uint8_t state)
{
	uint32_t on_screen = 0;

	switch (state & 0x7Fu)
	{
	case GORGE_ROCK_START:
		gorge_rock_start(object);
		break;
	case GORGE_ROCK_WAIT_HIT:
		gorge_rock_wait_hit(object);
		break;
	case GORGE_ROCK_BREAK_END:
		gorge_rock_break_end(object);
		break;
	}
	remove_off_screen(object, on_screen);
}

/* Runs a boulder of stage 5's gorge that falls and bounces through the stage. */
void boulder_update(struct object *object, uint8_t state)
{
	uint32_t on_screen = 0;

	switch (state & 0x7Fu)
	{
	case BOULDER_START:
		boulder_start(object);
		break;
	case BOULDER_WAIT:
		boulder_wait(object);
		break;
	case BOULDER_FALL:
		boulder_fall(object);
		break;
	case BOULDER_BOUNCE:
		boulder_bounce(object);
		break;
	case BOULDER_FALL_IN_FRONT:
		boulder_fall_in_front(object);
		break;
	}
	remove_off_screen(object, on_screen);
}

/* Runs a throwable that bounces once when it lands. */
void bouncing_throwable_update(struct object *object, uint8_t state)
{
	uint32_t on_screen = 0;

	switch (state & 0x7Fu)
	{
	case BOUNCING_THROWABLE_START:
		bouncing_throwable_start(object);
		break;
	case BOUNCING_THROWABLE_LIE:
	case BOUNCING_THROWABLE_LIE_2:
		bouncing_throwable_lie();
		break;
	case BOUNCING_THROWABLE_PICK_UP:
		bouncing_throwable_pick_up(object);
		break;
	case BOUNCING_THROWABLE_THROW:
		bouncing_throwable_throw(object);
		break;
	case BOUNCING_THROWABLE_FLY:
		bouncing_throwable_fly(object);
		break;
	case THROWABLE_REBOUND:
		throwable_rebound(object);
		break;
	case THROWABLE_FALL:
		throwable_fall(object);
		break;
	case OBJECT_BEATEN & 0x7Fu:
	case OBJECT_HURT & 0x7Fu:
		throwable_stop_steps(object);
		break;
	}
	throwable_follow_floor(object);
	remove_off_screen(object, on_screen);
}

/* Runs the object on the shaking scenery that falls off it when shaken and lets out a chaser. */
void shaken_object_update(struct object *object, uint8_t state)
{
	uint32_t on_screen = 0;

	switch (state & 0x7Fu)
	{
	case SHAKEN_OBJECT_START:
		shaken_object_start(object);
		break;
	case SHAKEN_OBJECT_WAIT:
		shaken_object_wait(object);
		break;
	case SHAKEN_OBJECT_FALL:
		shaken_object_fall(object);
		break;
	case SHAKEN_OBJECT_LAND:
		shaken_object_land(object);
		break;
	}
	remove_off_screen(object, on_screen);
}

/* Runs an obstacle thrown into Dreamland that then lies as an obstacle to pick up. */
void dreamland_obstacle_update(struct object *object, uint8_t state)
{
	uint16_t screen_offset = 0;

	switch (state & 0x7Fu)
	{
	case DREAMLAND_OBSTACLE_START:
		dreamland_obstacle_start(object);
		break;
	case DREAMLAND_OBSTACLE_DROP_STEPS:
		dreamland_obstacle_drop_steps(object);
		break;
	case DREAMLAND_OBSTACLE_IDLE:
		dreamland_obstacle_idle();
		break;
	case DREAMLAND_OBSTACLE_PICK_UP:
		dreamland_obstacle_pick_up(object);
		break;
	case OBSTACLE_THROW:
		obstacle_throw(object);
		break;
	case OBSTACLE_FLY:
		obstacle_fly(object);
		break;
	case OBSTACLE_REBOUND:
		obstacle_rebound(object);
		break;
	case OBSTACLE_REBOUND_RISE:
		obstacle_rebound_rise(object);
		break;
	case OBSTACLE_REBOUND_FALL:
		obstacle_rebound_fall(object);
		break;
	case OBJECT_BEATEN & 0x7Fu:
		obstacle_smashed_steps(object);
		break;
	case OBJECT_HURT & 0x7Fu:
		obstacle_knocked_steps(object);
		break;
	}
	throwable_follow_floor(object);
	if (object->flags != OBJECT_FREE)
	{
		screen_offset = object->x - PAST_LEFT(0);
		if (screen_offset >= SCREEN_SPAN(0, 0x80))
			object->flags = OBJECT_FREE;
	}
}

/* Runs stage 1's scenery that moves across the screen and comes round again. */
void looping_scenery_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case LOOPING_SCENERY_START:
		looping_scenery_start(object);
		return;
	case LOOPING_SCENERY_WRAP:
		looping_scenery_wrap(object);
		return;
	}
	unreachable();
}

/* Runs a piece of food lying in the stage until a player eats it. */
void food_update(struct object *object, uint8_t state)
{
	uint32_t on_screen = 0;

	switch (state & 0x7Fu)
	{
	case FOOD_START:
		food_start(object);
		break;
	case FOOD_LIE:
		food_lie();
		break;
	case FOOD_EATEN:
		food_eaten(object);
		break;
	case FOOD_EATEN_SHRINK:
		food_eaten_shrink(object);
		break;
	case FOOD_EATEN_VANISH:
		food_eaten_vanish(object);
		break;
	}
	remove_off_screen(object, on_screen);
}

/* Runs food jumping out of the shaking scenery, then lying until eaten or gone. */
void food_jump_out_update(struct object *object, uint8_t state)
{
	uint32_t on_screen = 0;

	switch (state & 0x7Fu)
	{
	case FOOD_JUMP_OUT_START:
		food_jump_out_start(object);
		break;
	case FOOD_JUMP_OUT_BOUNCE:
		food_jump_out_bounce(object);
		break;
	case FOOD_EATEN:
		food_eaten(object);
		break;
	case FOOD_JUMP_OUT_EATEN_SHRINK:
		food_eaten_shrink(object);
		break;
	case FOOD_JUMP_OUT_EATEN_VANISH:
		food_eaten_vanish(object);
		break;
	case FOOD_JUMP_OUT_EXPIRE:
		food_jump_out_expire(object);
		break;
	case FOOD_JUMP_OUT_VANISH:
		food_jump_out_vanish(object);
		break;
	}
	remove_off_screen(object, on_screen);
}

/* Runs the fireman goon of stage 1, who throws things: his entrance, then the enemies' shared fight. */
void fireman_goon_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case FIREMAN_GOON_SETUP:
		fireman_goon_setup(object);
		break;
	case FIREMAN_GOON_ENTRANCE_STEPS:
		fireman_goon_entrance_steps(object);
		break;
	case ENEMY_THINK:
		vector_enemy_think(object);
		break;
	case ENEMY_ACT:
		vector_enemy_act(object);
		break;
	case ENEMY_HURT:
		enemy_hurt(object);
		break;
	case ENEMY_CLIMB:
		vector_enemy_climb(object);
		break;
	}
	vector_enemy_take_special_hit(object);
	vector_remove_past_right_edge(object);
}

/* The fireman goon throws at his target, by the step of this action. */
void fireman_goon_throw_update(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case FIREMAN_GOON_THROW_WIND_UP:
		fireman_goon_throw_wind_up(object);
		return;
	case FIREMAN_GOON_THROW:
		fireman_goon_throw(object);
		return;
	case FIREMAN_GOON_THROW_END:
		fireman_goon_throw_end(object);
		return;
	}
	unreachable();
}

/* Runs what the fireman goon throws, gone when its animation ends. */
void fireman_goon_missile_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case FIREMAN_GOON_MISSILE_START:
		fireman_goon_missile_start(object);
		return;
	case FIREMAN_GOON_MISSILE_FLY:
		fireman_goon_missile_fly(object);
		return;
	case FIREMAN_GOON_MISSILE_SPENT:
		fireman_goon_missile_spent(object);
		return;
	case FIREMAN_GOON_MISSILE_END:
		fireman_goon_missile_end(object);
		return;
	}
	unreachable();
}

/* Unused: one more handler of the scenery and things that does nothing; no object that would use it is
   put in. */
void empty_object_type_24_handler(void)
{
}

/* Runs the one-eared rabbit enemy of Krustyland: its walk out of a door, then the enemies' shared fight. */
void one_eared_rabbit_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case ONE_EARED_RABBIT_START:
		one_eared_rabbit_start(object);
		break;
	case ONE_EARED_RABBIT_ENTRANCE_STEPS:
		one_eared_rabbit_entrance_steps(object);
		break;
	case ENEMY_THINK:
		vector_enemy_think(object);
		break;
	case ENEMY_ACT:
		vector_enemy_act(object);
		break;
	case ENEMY_HURT:
		enemy_hurt(object);
		break;
	case ENEMY_CLIMB:
		vector_enemy_climb(object);
		break;
	}
	vector_enemy_take_special_hit(object);
	vector_remove_past_right_edge(object);
}

/* Runs a bystander of stage 1 who flees when the police car stops. */
void bystander_update(struct object *object, uint8_t state)
{
	uint32_t on_screen = 0;

	switch (state & 0x7Fu)
	{
	case BYSTANDER_START:
		bystander_start(object);
		break;
	case BYSTANDER_WAIT_CAR:
		bystander_wait_car(object);
		break;
	case BYSTANDER_FLEE:
		bystander_flee(object);
		break;
	case BYSTANDER_GONE:
		bystander_gone();
		break;
	}
	remove_off_screen(object, on_screen);
}

/* Unused: would run a goon, set up as usual, through the steps of the one-eared rabbit; nothing puts one
   in. */
void unused_goon_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case GOON_START:
		vector_goon_start(object);
		break;
	case ENEMY_THINK:
		vector_enemy_think(object);
		break;
	case ENEMY_ACT:
		vector_enemy_act(object);
		break;
	case ENEMY_HURT:
		enemy_hurt(object);
		break;
	case ENEMY_CLIMB:
		vector_enemy_climb(object);
		break;
	}
	vector_enemy_take_special_hit(object);
	vector_remove_past_right_edge(object);
}

/* The one-eared rabbit strikes, by the step of this action. */
void one_eared_rabbit_strike_update(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case ONE_EARED_RABBIT_STRIKE_SWING:
		one_eared_rabbit_strike_swing(object);
		return;
	case ONE_EARED_RABBIT_STRIKE_HIT:
		one_eared_rabbit_strike_hit(object);
		return;
	case ONE_EARED_RABBIT_STRIKE_RECOVER:
		one_eared_rabbit_strike_recover(object);
		return;
	case ONE_EARED_RABBIT_STRIKE_END:
		one_eared_rabbit_strike_end(object);
		return;
	}
	unreachable();
}

/* Runs the clown on a ball: its pose until it comes on screen, then the enemies' shared fight. */
void clown_on_ball_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case CLOWN_ON_BALL_START:
		clown_on_ball_start(object);
		break;
	case CLOWN_ON_BALL_POSE:
		clown_on_ball_pose(object);
		break;
	case ENEMY_THINK:
		vector_enemy_think(object);
		break;
	case ENEMY_ACT:
		vector_enemy_act(object);
		break;
	case ENEMY_HURT:
		enemy_hurt(object);
		break;
	case ENEMY_CLIMB:
		vector_enemy_climb(object);
		break;
	}
	vector_enemy_take_special_hit(object);
	if (object->state != ENEMY_HURT)
	{
		vector_remove_past_right_edge(object);
		return;
	}
	object->enemy_class = ENEMY_CLASS_NONE;
	object->entrance_pending = 0u;
	vector_remove_past_right_edge(object);
}

/* The clown on a ball strikes, by the step of this action. */
void clown_on_ball_strike_update(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case CLOWN_ON_BALL_STRIKE_SWING:
		clown_on_ball_strike_swing(object);
		return;
	case CLOWN_ON_BALL_STRIKE:
		clown_on_ball_strike(object);
		return;
	}
	unreachable();
}

/* Runs a ball thrown off by a clown, which bursts on landing. */
void clown_ball_update(struct object *object, uint8_t state)
{
	uint32_t on_screen = 0;

	switch (state & 0x7Fu)
	{
	case CLOWN_BALL_START:
		clown_ball_start(object);
		break;
	case CLOWN_BALL_FALL:
	case CLOWN_BALL_FALL_2:
		clown_ball_fall(object);
		break;
	case CLOWN_BALL_VANISH:
		clown_ball_vanish(object);
		break;
	case OBJECT_BEATEN & 0x7Fu:
	case OBJECT_HURT & 0x7Fu:
		clown_ball_burst_steps(object);
		break;
	}
	object_take_special_hit(object);
	remove_off_screen(object, on_screen);
}

/* Unused: runs an object with Homer's sprites that holds the player who hits it; nothing puts one in. */
void unused_homer_object_update(struct object *object, uint8_t state)
{
	uint32_t on_screen = 0;

	switch (state & 0x7Fu)
	{
	case UNUSED_HOMER_OBJECT_START:
		unused_homer_object_start(object);
		break;
	case UNUSED_HOMER_OBJECT_WAIT_NEAR:
		unused_homer_object_wait_near(object);
		break;
	case UNUSED_HOMER_OBJECT_WAIT_HIT:
		unused_homer_object_wait_hit(object);
		break;
	case UNUSED_HOMER_OBJECT_RELEASE:
		unused_homer_object_release(object);
		break;
	case UNUSED_HOMER_OBJECT_REST:
		unused_homer_object_rest(object);
		break;
	case UNUSED_HOMER_OBJECT_HOLD:
		unused_homer_object_hold(object);
		break;
	case OBJECT_BEATEN & 0x7Fu:
		unused_homer_object_idle();
		break;
	case OBJECT_HURT & 0x7Fu:
		unused_homer_object_let_go(object);
		break;
	}
	object_take_special_hit(object);
	remove_off_screen(object, on_screen);
}

/* The clown on a ball jumps at its target, by the step of this action. */
void clown_on_ball_jump_update(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case CLOWN_ON_BALL_JUMP:
		clown_on_ball_jump(object);
		return;
	case CLOWN_ON_BALL_JUMP_FALL:
		clown_on_ball_jump_fall(object);
		return;
	}
	unreachable();
}

/* Runs a figure of stage 1 that strikes a pose picked at random. */
void random_pose_figure_update(struct object *object, uint8_t state)
{
	uint32_t on_screen = 0;

	switch (state & 0x7Fu)
	{
	case RANDOM_POSE_FIGURE_START:
		random_pose_figure_start(object);
		break;
	case RANDOM_POSE_FIGURE_POSE:
		random_pose_figure_pose(object);
		break;
	}
	remove_off_screen(object, on_screen);
}

/* Unused: a further handler of the scenery and things that does nothing; no object that would use it is
   put in. */
void empty_object_type_0a_handler(void)
{
}

/* Runs the fat goon in a teacup of Krustyland: riding round, leaping off, then fighting; if its arm of
   the ride goes while it is still riding, it is hit. */
void teacup_goon_update(struct object *object, uint8_t state)
{
	struct object *arm = NULL;

	switch (state & 0x7Fu)
	{
	case TEACUP_GOON_START:
		teacup_goon_start(object);
		break;
	case TEACUP_GOON_WAIT_RIDE:
		teacup_goon_wait_ride(object);
		break;
	case TEACUP_GOON_SHOWN_ON_RIDE:
		teacup_goon_shown_on_ride(object);
		break;
	case TEACUP_GOON_RIDING:
		teacup_goon_riding(object);
		break;
	case TEACUP_GOON_LEAP_OFF:
		teacup_goon_leap_off(object);
		break;
	case TEACUP_GOON_LEAP_LAND:
		teacup_goon_leap_land(object);
		break;
	case TEACUP_GOON_READY:
		teacup_goon_ready(object);
		break;
	case TEACUP_GOON_READY_WAIT:
		teacup_goon_ready_wait(object);
		break;
	case TEACUP_GOON_FIGHT_STEPS:
		teacup_goon_fight_steps(object);
		break;
	case TEACUP_GOON_HOP_LAND:
		teacup_goon_hop_land(object);
		break;
	case TEACUP_GOON_HOP_WAIT:
		teacup_goon_hop_wait(object);
		break;
	case OBJECT_BEATEN & 0x7Fu:
		teacup_goon_beaten(object);
		break;
	case OBJECT_HURT & 0x7Fu:
		teacup_goon_hit_steps(object);
		break;
	}
	object_take_special_hit(object);
	if (object->state < TEACUP_GOON_RIDING)
	{
		arm = OBJECT(object->parent);
		if (arm->flags == OBJECT_FREE)
		{
			object->x_speed = 0;
			object->y_speed = 0;
			object->state = OBJECT_HURT;
		}
	}
}

/* Runs the unseen hub of the Krustyland ride whose arms carry goons in teacups, holding the camera back
   and limiting the riders let out by the players in the stage. */
void teacup_goon_ride_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case TEACUP_GOON_RIDE_START:
		teacup_goon_ride_start(object);
		break;
	case TEACUP_GOON_RIDE_PUT_IN_ARMS:
		teacup_goon_ride_put_in_arms(object);
		break;
	case TEACUP_GOON_RIDE_WAIT_SIGNAL:
		teacup_goon_ride_wait_signal(object);
		break;
	case TEACUP_GOON_RIDE_WAIT:
		teacup_goon_ride_wait(object);
		break;
	case TEACUP_GOON_RIDE_WAIT_ENEMIES:
		teacup_goon_ride_wait_enemies(object);
		break;
	case TEACUP_GOON_RIDE_END:
		teacup_goon_ride_end(object);
		break;
	}
	if (object->flags == OBJECT_FREE)
		return;
	if (object->x < 0xE0u)
		ram.camera_x_held--;
	object->teacup_goon_ride.too_many_out = 0u;
	if (krustyland_child_limits_by_players[ram.stage_player_count] < object->teacup_goon_ride.riders_out)
		object->teacup_goon_ride.too_many_out++;
	if (!X_BETWEEN(object->x, PAST_LEFT(0x40), PAST_RIGHT(0x60)))
		object->flags = OBJECT_FREE;
}

/* Runs an arm of the ride, turning round the hub with two goons in teacups. */
void teacup_goon_ride_arm_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case TEACUP_GOON_RIDE_ARM_START:
		teacup_goon_ride_arm_start(object);
		return;
	case TEACUP_GOON_RIDE_ARM_WAIT_START:
		teacup_goon_ride_arm_wait_start(object);
		return;
	case TEACUP_GOON_RIDE_ARM_TURN:
		teacup_goon_ride_arm_turn(object);
		return;
	case TEACUP_GOON_RIDE_ARM_TURN_FOR_TIME:
		teacup_goon_ride_arm_turn_for_time(object);
		return;
	case TEACUP_GOON_RIDE_ARM_TURN_UNTIL_EMPTY:
		teacup_goon_ride_arm_turn_until_empty(object);
		return;
	}
	unreachable();
}

/* The clown on a ball rolls at its target and back, stopped at the sides of the screen. */
void clown_on_ball_charge_update(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case CLOWN_ON_BALL_CHARGE_WIND_UP:
		clown_on_ball_charge_wind_up(object);
		break;
	case CLOWN_ON_BALL_CHARGE:
		clown_on_ball_charge(object);
		break;
	case CLOWN_ON_BALL_CHARGE_TURN:
		clown_on_ball_charge_turn(object);
		break;
	case CLOWN_ON_BALL_CHARGE_END:
		clown_on_ball_charge_end(object);
		break;
	}
	if (object->x < 0x60 || object->x > 0x15F)
		object->x_speed = 0;
}

/* Runs enemy action 20: the clown on a ball pauses for a time by the game's rank. */
void clown_on_ball_pause_update(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case CLOWN_ON_BALL_PAUSE:
		clown_on_ball_pause(object);
		return;
	case CLOWN_ON_BALL_PAUSE_END:
		clown_on_ball_pause_end(object);
		return;
	}
	unreachable();
}

/* Runs the piece a beaten goon in a teacup sheds, which bounces and blinks away. */
void teacup_goon_piece_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case TEACUP_GOON_PIECE_START:
		teacup_goon_piece_start(object);
		return;
	case TEACUP_GOON_PIECE_FALL:
		teacup_goon_piece_fall(object);
		return;
	case TEACUP_GOON_PIECE_BLINK:
		teacup_goon_piece_blink(object);
		return;
	}
	unreachable();
}

/* Runs the bluebird, a small creature that comes in or is launched from the shaking scenery and runs
   off. */
void bluebird_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case BLUEBIRD_START:
		bluebird_start(object);
		break;
	case BLUEBIRD_ENTER:
		bluebird_enter(object);
		break;
	case BLUEBIRD_LAND:
		bluebird_land(object);
		break;
	case BLUEBIRD_SIT:
		bluebird_sit(object);
		break;
	case BLUEBIRD_SIT_FOR_TIME:
		bluebird_sit_for_time(object);
		break;
	case BLUEBIRD_JUMP:
		bluebird_jump(object);
		break;
	case BLUEBIRD_RUN_OFF:
		bluebird_run_off(object);
		break;
	case BLUEBIRD_SPEED_UP:
		bluebird_speed_up(object);
		break;
	case BLUEBIRD_WAIT_LAUNCH:
		bluebird_wait_launch(object);
		break;
	case BLUEBIRD_LAUNCH_FLY:
		bluebird_launch_fly(object);
		break;
	case BLUEBIRD_SIT_ON_SCENERY:
		bluebird_sit_on_scenery(object);
		break;
	}
	if (object->state == BLUEBIRD_SPEED_UP && object->flags != OBJECT_FREE)
	{
		if (!X_BETWEEN(object->x, PAST_LEFT(0x40), PAST_RIGHT(0x40)))
			object->flags = OBJECT_FREE;
	}
}

/* Runs the buzzing thing that spirals out and chases a player for a while. */
void buzzing_chaser_update(struct object *object, uint8_t state)
{
	uint32_t on_screen = 0;

	switch (state & 0x7Fu)
	{
	case BUZZING_CHASER_START:
		buzzing_chaser_start(object);
		break;
	case BUZZING_CHASER_RISE:
		buzzing_chaser_rise(object);
		break;
	case BUZZING_CHASER_SPIRAL_END:
		buzzing_chaser_spiral_end(object);
		break;
	case BUZZING_CHASER_CHASE:
		buzzing_chaser_chase(object);
		break;
	case BUZZING_CHASER_FLY_OFF:
		buzzing_chaser_fly_off(object);
		break;
	case BUZZING_CHASER_IDLE:
		buzzing_chaser_idle();
		break;
	}
	remove_off_screen(object, on_screen);
}

/* Runs food dropped by a character, lying until eaten. */
void dropped_food_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case DROPPED_FOOD_START:
		dropped_food_start(object);
		return;
	case DROPPED_FOOD_EATEN:
		food_eaten(object);
		return;
	case DROPPED_FOOD_EATEN_SHRINK:
		food_eaten_shrink(object);
		return;
	case DROPPED_FOOD_EATEN_VANISH:
		food_eaten_vanish(object);
		return;
	}
	unreachable();
}

/* Runs the girl who walks in, maybe with a partner, and drops food. */
void girl_with_food_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case GIRL_WITH_FOOD_START:
		girl_with_food_start(object);
		break;
	case GIRL_WITH_FOOD_WALK_IN:
		girl_with_food_walk_in(object);
		break;
	case GIRL_WITH_FOOD_DROP_FOOD:
		girl_with_food_drop_food(object);
		break;
	case GIRL_WITH_FOOD_AFTER_DROP:
		girl_with_food_after_drop(object);
		break;
	case GIRL_WITH_FOOD_WALKING:
		girl_with_food_walking();
		break;
	case GIRL_WITH_FOOD_TURN:
		girl_with_food_turn(object);
		break;
	case GIRL_WITH_FOOD_WAIT:
		girl_with_food_wait(object);
		break;
	}
	if (!X_BETWEEN(object->x, PAST_LEFT(0), PAST_RIGHT(0x50)))
		object->flags = OBJECT_FREE;
}

/* Runs the caged gorilla of Krustyland, which idles, makes a sound when someone is near and reacts to
   hits. */
void caged_gorilla_update(struct object *object, uint8_t state)
{
	uint32_t on_screen = 0;

	switch (state & 0x7Fu)
	{
	case CAGED_GORILLA_START:
		caged_gorilla_start(object);
		break;
	case CAGED_GORILLA_IDLE:
		caged_gorilla_idle(object);
		break;
	case CAGED_GORILLA_HIT:
		caged_gorilla_hit(object);
		break;
	case CAGED_GORILLA_HIT_WAIT:
		caged_gorilla_hit_wait(object);
		break;
	case CAGED_GORILLA_RECOVER:
		caged_gorilla_recover(object);
		break;
	case CAGED_GORILLA_RECOVER_END:
		caged_gorilla_recover_end(object);
		break;
	}
	remove_off_screen(object, on_screen);
}

/* Runs the bear that wakes when the camera comes and rides across the stage. */
void krustyland_bear_update(struct object *object, uint8_t state)
{
	uint32_t on_screen = 0;

	switch (state & 0x7Fu)
	{
	case KRUSTYLAND_BEAR_START:
		krustyland_bear_start(object);
		break;
	case KRUSTYLAND_BEAR_WAIT_CAMERA:
		krustyland_bear_wait_camera(object);
		break;
	case KRUSTYLAND_BEAR_WAKE:
		krustyland_bear_wake(object);
		break;
	case KRUSTYLAND_BEAR_START_OFF:
		krustyland_bear_start_off(object);
		break;
	case KRUSTYLAND_BEAR_RIDE:
		krustyland_bear_ride(object);
		break;
	case KRUSTYLAND_BEAR_IDLE:
		krustyland_bear_idle();
		break;
	}
	remove_off_screen(object, on_screen);
}

/* Runs an item lying in the stage until a player takes it. */
void item_update(struct object *object, uint8_t state)
{
	uint32_t on_screen = 0;

	switch (state & 0x7Fu)
	{
	case ITEM_START:
		item_start(object);
		break;
	case ITEM_LIE:
	case ITEM_LIE_2:
		item_lie();
		break;
	case ITEM_TAKEN:
		item_taken(object);
		break;
	}
	remove_off_screen(object, on_screen);
}

/* Runs Sideshow Bob in stage 5: he walks in, drops food and walks off. */
void sideshow_bob_update(struct object *object, uint8_t state)
{
	uint16_t screen_offset = 0;

	switch (state & 0x7Fu)
	{
	case SIDESHOW_BOB_START:
		sideshow_bob_start(object);
		break;
	case SIDESHOW_BOB_WALK_IN:
		sideshow_bob_walk_in(object);
		break;
	case SIDESHOW_BOB_DROP_FOOD:
		sideshow_bob_drop_food(object);
		break;
	case SIDESHOW_BOB_LEAVE:
		sideshow_bob_leave(object);
		break;
	case SIDESHOW_BOB_WALKING:
		sideshow_bob_walking();
		break;
	case SIDESHOW_BOB_PAUSE:
		sideshow_bob_pause(object);
		break;
	case SIDESHOW_BOB_PAUSE_END:
		sideshow_bob_pause_end(object);
		break;
	}
	if (object->flags != OBJECT_FREE)
	{
		screen_offset = object->x - PAST_LEFT(0x30);
		if (screen_offset >= SCREEN_SPAN(0x30, 0x40))
			object->flags = OBJECT_FREE;
	}
}

/* Runs a character that walks in, puts down an item and walks off. */
void item_carrier_update(struct object *object, uint8_t state)
{
	uint32_t on_screen = 0;

	switch (state & 0x7Fu)
	{
	case ITEM_CARRIER_START:
		item_carrier_start(object);
		break;
	case ITEM_CARRIER_WALK_IN:
		item_carrier_walk_in(object);
		break;
	case ITEM_CARRIER_PUT_DOWN:
		item_carrier_put_down(object);
		break;
	case ITEM_CARRIER_LEAVE:
		item_carrier_leave(object);
		break;
	case ITEM_CARRIER_WALKING:
		item_carrier_walking();
		break;
	case ITEM_CARRIER_PAUSE:
		item_carrier_pause(object);
		break;
	case ITEM_CARRIER_PAUSE_END:
		item_carrier_pause_end(object);
		break;
	}
	remove_off_screen(object, on_screen);
}

/* Runs the item a carrier puts down, which pops up and vanishes. */
void carried_item_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case CARRIED_ITEM_START:
		carried_item_start(object);
		return;
	case CARRIED_ITEM_POP:
		carried_item_pop(object);
		return;
	case CARRIED_ITEM_FOOD_EATEN_SHRINK:
		food_eaten_shrink(object);
		return;
	case CARRIED_ITEM_FOOD_EATEN_VANISH:
		food_eaten_vanish(object);
		return;
	}
	unreachable();
}

/* Runs enemy action 34: the clown on a ball hops away four times. */
void clown_on_ball_hop_update(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case CLOWN_ON_BALL_HOP_AWAY:
		clown_on_ball_hop_away(object);
		return;
	case CLOWN_ON_BALL_HOP:
		clown_on_ball_hop(object);
		return;
	}
	unreachable();
}

/* The one-eared rabbit steps back from its target, by the step of this action. */
void one_eared_rabbit_step_back_update(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case ONE_EARED_RABBIT_STEP_BACK:
		one_eared_rabbit_step_back(object);
		return;
	case ONE_EARED_RABBIT_STEP_BACK_END:
		one_eared_rabbit_step_back_end(object);
		return;
	}
	unreachable();
}

/* Runs the forest's looping scenery, which wraps round until the camera passes 1,712 pixels and then
   leaves. */
void looping_scenery_leaving_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case LOOPING_SCENERY_START:
		looping_scenery_start(object);
		return;
	case LOOPING_SCENERY_WRAP_UNTIL_CAMERA:
		looping_scenery_wrap_until_camera(object);
		return;
	case LOOPING_SCENERY_LEAVE:
		looping_scenery_leave(object);
		return;
	}
	unreachable();
}

/* Unused: runs a walking donut that bounces in from the right; nothing puts one in. */
void unused_walking_donut_update(struct object *object, uint8_t state)
{
	uint32_t on_screen = 0;

	switch (state & 0x7Fu)
	{
	case UNUSED_WALKING_DONUT_START:
		unused_walking_donut_start(object);
		break;
	case UNUSED_WALKING_DONUT_BOUNCE:
		unused_walking_donut_bounce(object);
		break;
	case UNUSED_WALKING_DONUT_LAND:
		unused_walking_donut_land(object);
		break;
	case UNUSED_WALKING_DONUT_SPEED_UP:
		unused_walking_donut_speed_up(object);
		break;
	}
	remove_off_screen(object, on_screen);
}

/* Runs the Kent Brockman object of stage 7, which takes six hits. */
void kent_brockman_update(struct object *object, uint8_t state)
{
	uint32_t on_screen = 0;

	switch (state & 0x7Fu)
	{
	case KENT_BROCKMAN_START:
		kent_brockman_start(object);
		break;
	case KENT_BROCKMAN_WAIT_HIT:
		kent_brockman_wait_hit(object);
		break;
	case KENT_BROCKMAN_HIT_END:
		kent_brockman_hit_end(object);
		break;
	case KENT_BROCKMAN_REST:
		kent_brockman_rest(object);
		break;
	case KENT_BROCKMAN_BROKEN:
		kent_brockman_broken();
		break;
	}
	remove_off_screen(object, on_screen);
}

/* Runs Barney standing by in stage 4: he changes poses and walks off when the scroll gets far enough or
   he is hit; he can be hit and is removed off screen. */
void barney_bystander_update(struct object *object, uint8_t state)
{
	uint32_t on_screen = 0;

	switch (state & 0x7Fu)
	{
	case BARNEY_BYSTANDER_SETUP:
		barney_bystander_setup(object);
		break;
	case BARNEY_BYSTANDER_POSE:
		barney_bystander_pose(object);
		break;
	case BARNEY_BYSTANDER_LEAVE & 0x7Fu:
		barney_bystander_leave(object);
		break;
	case OBJECT_BEATEN & 0x7Fu:
	case OBJECT_HURT & 0x7Fu:
		barney_bystander_hurt(object);
		break;
	}
	object_take_special_hit(object);
	remove_off_screen(object, on_screen);
}

/* Action 19 of the enemies: does nothing. */
void empty_action_19(void)
{
}

/* Runs the woman in green of stage 4: she brings in a goon on her back, sets it down and runs off; she
   can be hit and is removed off screen. */
void woman_in_green_carrier_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case WOMAN_IN_GREEN_CARRIER_SETUP:
		woman_in_green_carrier_setup(object);
		break;
	case WOMAN_IN_GREEN_CARRIER_PICK_UP:
		woman_in_green_carrier_pick_up(object);
		break;
	case WOMAN_IN_GREEN_CARRIER_CARRY:
		woman_in_green_carrier_carry(object);
		break;
	case WOMAN_IN_GREEN_CARRIER_SET_DOWN:
		woman_in_green_carrier_set_down(object);
		break;
	case WOMAN_IN_GREEN_CARRIER_STRAIGHTEN:
		woman_in_green_carrier_straighten(object);
		break;
	case WOMAN_IN_GREEN_CARRIER_DONE:
		woman_in_green_carrier_done(object);
		break;
	case OBJECT_BEATEN & 0x7Fu:
	case OBJECT_HURT & 0x7Fu:
		woman_in_green_carrier_hurt(object);
		break;
	}
	object_take_special_hit(object);
	vector_remove_past_right_edge(object);
}

/* Runs a zombie (stage 3) by its step: its setup, its way out of the ground, then the shared enemy steps
   (choosing and running an action, the hit reaction); checks its hits and removes it off screen. */
void zombie_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case ZOMBIE_SETUP:
		zombie_setup(object);
		break;
	case ZOMBIE_COME_OUT:
		zombie_come_out(object);
		break;
	case ENEMY_THINK:
		vector_enemy_think(object);
		break;
	case ENEMY_ACT:
		vector_enemy_act(object);
		break;
	case ENEMY_HURT:
		enemy_hurt(object);
		break;
	case ENEMY_CLIMB:
		vector_enemy_climb(object);
		break;
	}
	vector_enemy_take_special_hit(object);
	vector_remove_past_right_edge(object);
}

/* Runs the ghost on a rope of stage 3: it hangs out of sight, drops on a player who comes near and
   climbs back up; when hit it falls. */
void ghost_on_rope_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case GHOST_ON_ROPE_SETUP:
		ghost_on_rope_setup(object);
		break;
	case GHOST_ON_ROPE_WAIT_MODE:
		ghost_on_rope_wait_mode(object);
		break;
	case GHOST_ON_ROPE_WATCH:
		ghost_on_rope_watch(object);
		break;
	case GHOST_ON_ROPE_DROP:
		ghost_on_rope_drop(object);
		break;
	case GHOST_ON_ROPE_HANG:
		ghost_on_rope_hang(object);
		break;
	case GHOST_ON_ROPE_CLIMB:
		ghost_on_rope_climb(object);
		break;
	case OBJECT_BEATEN & 0x7Fu:
		ghost_on_rope_fall(object);
		break;
	case OBJECT_HURT & 0x7Fu:
		ghost_on_rope_hurt(object);
		break;
	}
	object_take_special_hit(object);
	vector_remove_past_right_edge(object);
}

/* Runs a rising zombie by its step: it waits, rises out of the ground and drifts toward its drift
   target. */
void rising_zombie_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case RISING_ZOMBIE_SETUP:
		rising_zombie_setup(object);
		return;
	case RISING_ZOMBIE_WAIT:
	case RISING_ZOMBIE_WAIT_2:
		rising_zombie_wait(object);
		return;
	case RISING_ZOMBIE_CLIMB_OUT:
	case RISING_ZOMBIE_CLIMB_OUT_2:
		rising_zombie_climb_out(object);
		return;
	case RISING_ZOMBIE_AIM:
		rising_zombie_aim(object);
		return;
	case RISING_ZOMBIE_STAND:
		rising_zombie_stand(object);
		return;
	case RISING_ZOMBIE_RISE_UP:
		rising_zombie_rise_up(object);
		return;
	case RISING_ZOMBIE_SET_OFF:
		rising_zombie_set_off(object);
		return;
	case RISING_ZOMBIE_DRIFT:
		rising_zombie_drift(object);
		return;
	case RISING_ZOMBIE_COUNT_DOWN:
		rising_zombie_count_down(object);
		return;
	case RISING_ZOMBIE_SLOW_DOWN:
		rising_zombie_slow_down(object);
		return;
	case RISING_ZOMBIE_CLIMB_OUT_AGAIN:
		rising_zombie_climb_out_again(object);
		return;
	case RISING_ZOMBIE_STAND_AGAIN:
		rising_zombie_stand_again(object);
		return;
	case RISING_ZOMBIE_WALK_OFF:
		rising_zombie_walk_off(object);
		return;
	}
	unreachable();
}

/* A handler of the scenery and things that does nothing. */
void empty_object_type_19(void)
{
}

/* The zombies' close attack by its step: a swipe at the player, then a step back. */
void zombie_swipe_action(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case ZOMBIE_SWIPE_START:
		zombie_swipe_start(object);
		return;
	case ZOMBIE_SWIPE_HIT:
		zombie_swipe_hit(object);
		return;
	case ZOMBIE_SWIPE_RECOVER:
		zombie_swipe_recover(object);
		return;
	case ZOMBIE_SWIPE_STEP_BACK:
		zombie_swipe_step_back(object);
		return;
	case ZOMBIE_SWIPE_END:
		zombie_swipe_end(object);
		return;
	case GHOST_ON_ROPE_FALL:
		ghost_on_rope_fall(object);
		return;
	case GHOST_ON_ROPE_HURT:
		ghost_on_rope_hurt(object);
		return;
	}
	unreachable();
}

/* Runs a woman in an apron of stage 4: she waits for the scroll, walks up into the street, turns and
   walks off; removed off screen. */
void walking_woman_in_apron_update(struct object *object, uint8_t state)
{
	uint32_t on_screen = 0;

	switch (state & 0x7Fu)
	{
	case WALKING_WOMAN_IN_APRON_SETUP:
		walking_woman_in_apron_setup(object);
		break;
	case WALKING_WOMAN_IN_APRON_WAIT:
		walking_woman_in_apron_wait(object);
		break;
	case WALKING_WOMAN_IN_APRON_STEP_OUT:
		walking_woman_in_apron_step_out(object);
		break;
	case WALKING_WOMAN_IN_APRON_STOP:
		walking_woman_in_apron_stop(object);
		break;
	case WALKING_WOMAN_IN_APRON_WALK_OFF:
		walking_woman_in_apron_walk_off(object);
		break;
	case WALKING_WOMAN_IN_APRON_RUN_OFF:
		walking_woman_in_apron_run_off(object);
		break;
	case WALKING_WOMAN_IN_APRON_RUNNING:
		walking_woman_in_apron_running();
		break;
	}
	remove_off_screen(object, on_screen);
}

/* Runs a belly dancer of stages 4 and 5 standing in a pose; the one with parameter 0 waits for the
   rising scenery's cue and can then be hit; removed off screen. */
void belly_dancer_watcher_update(struct object *object, uint8_t state)
{
	uint32_t on_screen = 0;

	switch (state & 0x7Fu)
	{
	case BELLY_DANCER_WATCHER_SETUP:
		belly_dancer_watcher_setup(object);
		break;
	case BELLY_DANCER_WATCHER_STAND:
		belly_dancer_watcher_stand();
		break;
	case BELLY_DANCER_WATCHER_WAIT_SIGNAL:
		belly_dancer_watcher_wait_signal(object);
		break;
	case BELLY_DANCER_WATCHER_WAIT_HIT:
		belly_dancer_watcher_wait_hit(object);
		break;
	}
	remove_off_screen(object, on_screen);
}

/* Runs Moe in stage 4: he walks in, hides the object that let him out while he stands, shows it again,
   paces until the scroll moves on and leaves. */
void moe_update(struct object *object, uint8_t state)
{
	uint32_t on_screen = 0;

	switch (state & 0x7Fu)
	{
	case MOE_SETUP:
		moe_setup(object);
		break;
	case MOE_STOP:
		moe_stop(object);
		break;
	case MOE_WAIT_POSE:
		moe_wait_pose(object);
		break;
	case MOE_WAIT_FOR_SCROLL:
		moe_wait_for_scroll(object);
		break;
	case MOE_SHOW_PARENT:
		moe_show_parent(object);
		break;
	case MOE_WALK_RIGHT:
		moe_walk_right(object);
		break;
	case MOE_WANDER:
		moe_wander(object);
		break;
	case MOE_PACE:
		moe_pace(object);
		break;
	case MOE_LEAVE:
		moe_leave(object);
		break;
	case MOE_REMOVE_AT_EDGE:
		moe_remove_at_edge(object);
		break;
	}
	remove_off_screen(object, on_screen);
}

/* Runs a grabbing zombie that rises after a wait, walks one way for a while and sinks back; when hit it
   sinks at once. */
void wandering_zombie_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case WANDERING_ZOMBIE_SETUP:
		wandering_zombie_setup(object);
		break;
	case WANDERING_ZOMBIE_WAIT:
		wandering_zombie_wait(object);
		break;
	case WANDERING_ZOMBIE_SET_OFF:
		wandering_zombie_set_off(object);
		break;
	case WANDERING_ZOMBIE_WALK:
		wandering_zombie_walk(object);
		break;
	case WANDERING_ZOMBIE_REMOVE_WHEN_GONE:
		wandering_zombie_remove_when_gone(object);
		break;
	case OBJECT_BEATEN & 0x7Fu:
	case OBJECT_HURT & 0x7Fu:
		wandering_zombie_hit(object);
		break;
	}
	object_take_special_hit(object);
	vector_remove_past_right_edge(object);
}

/* The zombies' burrowing attack by its step: it sinks into the ground, moves under it and comes up again
   elsewhere. */
void zombie_burrow_action(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case ZOMBIE_BURROW_START:
		zombie_burrow_start(object);
		return;
	case ZOMBIE_BURROW_MOVE:
		zombie_burrow_move(object);
		return;
	case ZOMBIE_BURROW_SURFACE:
		zombie_burrow_surface(object);
		return;
	case ZOMBIE_BURROW_END:
		zombie_burrow_end(object);
		return;
	}
	unreachable();
}

/* Runs a belly dancer that waits for the screen, throws a shot again and again and runs off when hit;
   removed off screen. */
void belly_dancer_thrower_update(struct object *object, uint8_t state)
{
	uint32_t on_screen = 0;

	switch (state & 0x7Fu)
	{
	case BELLY_DANCER_THROWER_SETUP:
		belly_dancer_thrower_setup(object);
		break;
	case BELLY_DANCER_THROWER_WAIT:
		belly_dancer_thrower_wait(object);
		break;
	case BELLY_DANCER_THROWER_WIND_UP:
		belly_dancer_thrower_wind_up(object);
		break;
	case BELLY_DANCER_THROWER_THROW:
		belly_dancer_thrower_throw(object);
		break;
	case BELLY_DANCER_THROWER_FOLLOW_THROUGH:
		belly_dancer_thrower_follow_through(object);
		break;
	case BELLY_DANCER_THROWER_REPEAT:
		belly_dancer_thrower_repeat(object);
		break;
	case BELLY_DANCER_THROWER_HURT & 0x7Fu:
		belly_dancer_thrower_hurt(object);
		break;
	}
	belly_dancer_thrower_check_hit(object);
	remove_off_screen(object, on_screen);
}

/* Runs the shot a belly dancer throws: it flies left, bursts when it hits something and goes; removed
   off screen. */
void spark_shot_update(struct object *object, uint8_t state)
{
	uint32_t on_screen = 0;

	switch (state & 0x7Fu)
	{
	case SPARK_SHOT_SETUP:
		spark_shot_setup(object);
		break;
	case SPARK_SHOT_FLY:
		spark_shot_fly();
		break;
	case SPARK_SHOT_BURST & 0x7Fu:
	case SPARK_SHOT_BURST_2 & 0x7Fu:
		spark_shot_burst(object);
		break;
	}
	if ((object->flags & OBJECT_WAS_HIT) != 0u)
	{
		object->flags = OBJECT_SHOWN;
		object->state = SPARK_SHOT_BURST_2;
	}
	remove_off_screen(object, on_screen);
}

/* The zombies' far attack (action 21) by its step: a leap at the player. */
void zombie_leap_action(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case ZOMBIE_LEAP_START:
		zombie_leap_start(object);
		return;
	case ZOMBIE_LEAP_TAKE_OFF:
		zombie_leap_take_off(object);
		return;
	case ZOMBIE_LEAP_RISE:
		zombie_leap_rise(object);
		return;
	case ZOMBIE_LEAP_FALL:
		zombie_leap_fall(object);
		return;
	case ZOMBIE_LEAP_TURN:
		zombie_leap_turn(object);
		return;
	case ZOMBIE_LEAP_END:
		zombie_leap_end(object);
		return;
	}
	unreachable();
}

/* Runs a lumberjack (stage 5) by its step: its setup, its jump in, then the shared enemy steps; checks
   its hits and removes it off screen. */
void lumberjack_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case LUMBERJACK_SETUP:
		lumberjack_setup(object);
		break;
	case LUMBERJACK_JUMP_IN:
		lumberjack_jump_in(object);
		break;
	case ENEMY_THINK:
		vector_enemy_think(object);
		break;
	case ENEMY_ACT:
		vector_enemy_act(object);
		break;
	case ENEMY_HURT:
		enemy_hurt(object);
		break;
	case ENEMY_CLIMB:
		vector_enemy_climb(object);
		break;
	}
	vector_enemy_take_special_hit(object);
	vector_remove_past_right_edge(object);
}

/* The lumberjack's attack (action 22) by its step: swings of the axe, then a pause. */
void lumberjack_axe_action(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case LUMBERJACK_AXE_START:
		lumberjack_axe_start(object);
		return;
	case LUMBERJACK_AXE_SWING:
		lumberjack_axe_swing(object);
		return;
	case LUMBERJACK_AXE_RECOVER:
		lumberjack_axe_recover(object);
		return;
	case ENEMY_END_ACTION_WITH_ANIMATION:
		enemy_end_action_with_animation(object);
		return;
	case LUMBERJACK_AXE_REST:
		lumberjack_axe_rest(object);
		return;
	case LUMBERJACK_AXE_PAUSE:
		lumberjack_axe_pause(object);
		return;
	case LUMBERJACK_AXE_WAIT:
		lumberjack_axe_wait(object);
		return;
	}
	unreachable();
}

/* Runs a gorilla (stage 5) by its step: its setup, its way in, then the shared enemy steps; checks its
   hits and removes it off screen. */
void gorilla_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case GORILLA_SETUP:
		gorilla_setup(object);
		break;
	case GORILLA_COME_IN:
		gorilla_come_in(object);
		break;
	case ENEMY_THINK:
		vector_enemy_think(object);
		break;
	case ENEMY_ACT:
		vector_enemy_act(object);
		break;
	case ENEMY_HURT:
		enemy_hurt(object);
		break;
	case ENEMY_CLIMB:
		vector_enemy_climb(object);
		break;
	}
	vector_enemy_take_special_hit(object);
	vector_remove_past_right_edge(object);
}

/* The gorilla's close attack (action 26) by its step: a blow on the animation's marked frame. */
void gorilla_punch_action(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case GORILLA_PUNCH_START:
		gorilla_punch_start(object);
		return;
	case GORILLA_PUNCH_HIT:
		gorilla_punch_hit(object);
		return;
	case GORILLA_PUNCH_END:
		gorilla_punch_end(object);
		return;
	case ENEMY_END_ACTION_WITH_ANIMATION:
		enemy_end_action_with_animation(object);
		return;
	}
	unreachable();
}

/* Runs a zombie that comes out of the ground and takes hold of the players (stage 3) by its step; checks
   its hits and removes it off screen. */
void grabbing_zombie_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case GRABBING_ZOMBIE_SETUP:
		grabbing_zombie_setup(object);
		break;
	case GRABBING_ZOMBIE_COME_OUT:
		grabbing_zombie_come_out(object);
		break;
	case ENEMY_THINK:
		vector_enemy_think(object);
		break;
	case ENEMY_ACT:
		vector_enemy_act(object);
		break;
	case ENEMY_HURT:
		enemy_hurt(object);
		break;
	case ENEMY_CLIMB:
		vector_enemy_climb(object);
		break;
	}
	vector_enemy_take_special_hit(object);
	vector_remove_past_right_edge(object);
}

/* The grabbing zombie's action 31 by its step: it walks at its player, takes hold of him and holds on
   until he shakes it off. */
void zombie_grab_action(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case ZOMBIE_GRAB_START:
		zombie_grab_start(object);
		return;
	case ZOMBIE_GRAB_REACH:
		zombie_grab_reach(object);
		return;
	case ZOMBIE_GRAB_HOLD:
		zombie_grab_hold(object);
		return;
	case ZOMBIE_GRAB_HOLD_LOOP:
		zombie_grab_hold_loop(object);
		return;
	}
	unreachable();
}

/* The gorilla leaps at the player, step by step, at a speed from gorilla_leap_speeds by the stage's
   difficulty. */
void gorilla_leap_action(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case GORILLA_LEAP_TAKE_OFF:
		gorilla_leap_take_off(object);
		return;
	case GORILLA_LEAP_RISE:
		gorilla_leap_rise(object);
		return;
	case GORILLA_LEAP_FALL:
		gorilla_leap_fall(object);
		return;
	}
	unreachable();
}

/* The gorilla's action 35 by its step: it backs away from the player for 32 frames. */
void gorilla_back_off_action(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case GORILLA_BACK_OFF_START:
		gorilla_back_off_start(object);
		return;
	case GORILLA_BACK_OFF_END:
		gorilla_back_off_end(object);
		return;
	}
	unreachable();
}

/* Runs a knight of stage 6: its setup, its way in and the shared enemy steps; beaten while in its first
   form, it falls instead of dying. */
void knight_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case KNIGHT_SETUP:
		knight_setup(object);
		break;
	case KNIGHT_COME_IN:
		knight_come_in(object);
		break;
	case ENEMY_THINK:
		vector_enemy_think(object);
		break;
	case ENEMY_ACT:
		vector_enemy_act(object);
		break;
	case ENEMY_HURT:
		enemy_hurt(object);
		break;
	case ENEMY_CLIMB:
		vector_enemy_climb(object);
		break;
	case KNIGHT_LOSE_FIRST_FORM & 0x7Fu:
		knight_lose_first_form(object);
		break;
	}
	if (object->knight.first_form == 0u || object->vitality != 0u || (object->state & 0x80u) != 0u)
	{
		vector_enemy_take_special_hit(object);
		vector_remove_past_right_edge(object);
		return;
	}
	vector_set_hit_box(object, knight_body_box);
	vector_queue_sound(SOUND_HIT);
	object->flags = OBJECT_SHOWN;
	object->state = KNIGHT_LOSE_FIRST_FORM;
	object->action_step = 0u;
	vector_remove_past_right_edge(object);
}

/* The knight's attack by its step: a blow on the animation's marked frame. */
void knight_strike_action(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case KNIGHT_STRIKE_START:
		knight_strike_start(object);
		return;
	case KNIGHT_STRIKE_HIT:
		knight_strike_hit(object);
		return;
	case KNIGHT_STRIKE_END:
		knight_strike_end(object);
		return;
	}
	unreachable();
}

/* Runs the devil on a cloud (stage 6) by its step: it comes down, circles a player, stops to drop
   lightning and flies off when its time is up; checks its hits. */
void cloud_devil_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case CLOUD_DEVIL_SETUP:
		cloud_devil_setup(object);
		break;
	case CLOUD_DEVIL_COME_IN:
		cloud_devil_come_in(object);
		break;
	case CLOUD_DEVIL_FLY:
		cloud_devil_fly(object);
		break;
	case CLOUD_DEVIL_STOP_TO_SHOOT:
		cloud_devil_stop_to_shoot(object);
		break;
	case CLOUD_DEVIL_DROP_BOLT:
		cloud_devil_drop_bolt(object);
		break;
	case CLOUD_DEVIL_RESUME:
		cloud_devil_resume(object);
		break;
	case OBJECT_BEATEN & 0x7Fu:
		cloud_devil_die(object);
		break;
	case OBJECT_HURT & 0x7Fu:
		cloud_devil_hurt(object);
		break;
	}
	object_take_special_hit(object);
}

/* Runs the devil's lightning bolt by its step: it strikes below the cloud with a sound and goes when its
   animation ends. */
void lightning_bolt_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case LIGHTNING_BOLT_SETUP:
		lightning_bolt_setup(object);
		return;
	case LIGHTNING_BOLT_END:
		lightning_bolt_end(object);
		return;
	}
	unreachable();
}

/* Runs the robot (stage 7) by its step: its setup, the shared enemy steps and its own hit reaction;
   checks its hits, removes it off screen and plays its footsteps while it walks. */
void robot_update(struct object *object, uint8_t state)
{
	uint8_t animation_now = 0;

	switch (state & 0x7Fu)
	{
	case ROBOT_SETUP:
		robot_setup(object);
		break;
	case ENEMY_THINK:
		vector_enemy_think(object);
		break;
	case ENEMY_ACT:
		vector_enemy_act(object);
		break;
	case ROBOT_HIT_REACTION:
		robot_hit_reaction(object);
		break;
	case ENEMY_CLIMB:
		vector_enemy_climb(object);
		break;
	}
	vector_enemy_take_special_hit(object);
	vector_remove_past_right_edge(object);
	if (object->state != ENEMY_THINK || object->parameter != 3u)
		return;
	animation_now = object->animation;
	if (animation_now == (ANIMATION_RESTART | 7u))
	{
		vector_queue_sound(SOUND_ROBOT_MOVES);
		return;
	}
	if (animation_now != ANIMATION_RESTART)
		return;
	vector_queue_sound(SOUND_ROBOT_MOVES);
}

/* The robot turns to its player and gives its close shock, putting in sparks by
   robot_near_shock_sparks_by_frame. */
void robot_near_shock_action(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case ROBOT_NEAR_SHOCK_START:
		robot_near_shock_start(object);
		return;
	case ROBOT_NEAR_SHOCK_SPARKS:
		robot_near_shock_sparks(object);
		return;
	case ROBOT_ATTACK_END:
		robot_attack_end(object);
		return;
	}
	unreachable();
}

/* The robot turns to its player and gives its long-range shock, putting in sparks by
   robot_far_shock_sparks_by_frame. */
void robot_far_shock_action(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case ROBOT_FAR_SHOCK_START:
		robot_far_shock_start(object);
		return;
	case ROBOT_FAR_SHOCK_SPARKS:
		robot_far_shock_sparks(object);
		return;
	case ROBOT_ATTACK_END:
		robot_attack_end(object);
		return;
	}
	unreachable();
}

/* The robot's action 25 by its step: two blows on the animation's marked frames, flashing while it
   cannot be hurt. */
void robot_punch_action(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case ROBOT_PUNCH_START:
		robot_punch_start(object);
		break;
	case ROBOT_PUNCH_FIRST_HIT:
		robot_punch_first_hit(object);
		break;
	case ROBOT_PUNCH_RECOVER:
		robot_punch_recover(object);
		break;
	case ROBOT_PUNCH_SECOND_HIT:
		robot_punch_second_hit(object);
		break;
	case ROBOT_PUNCH_RECOVER_AGAIN:
		robot_punch_recover_again(object);
		break;
	case ROBOT_PUNCH_ATTACK_END_WITH_ANIMATION:
		robot_attack_end_with_animation(object);
		break;
	}
	if (object->robot.flashing != 0u)
	{
		robot_flash(object);
		return;
	}
}

/* The robot's action 28 by its step: a pause, two shocks, another pause, a turn and two more shocks. */
void robot_combo_action(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case ROBOT_COMBO_WIND_UP:
		robot_combo_wind_up(object);
		return;
	case ROBOT_COMBO_READY:
	case ROBOT_COMBO_READY_2:
		robot_combo_ready(object);
		return;
	case ROBOT_NEAR_SHOCK_BEGIN:
	case ROBOT_NEAR_SHOCK_BEGIN_2:
		robot_near_shock_begin(object);
		return;
	case ROBOT_COMBO_NEAR_SHOCK_SPARKS:
	case ROBOT_COMBO_NEAR_SHOCK_SPARKS_2:
		robot_near_shock_sparks(object);
		return;
	case ROBOT_FAR_SHOCK_BEGIN:
	case ROBOT_FAR_SHOCK_BEGIN_2:
		robot_far_shock_begin(object);
		return;
	case ROBOT_COMBO_FAR_SHOCK_SPARKS:
	case ROBOT_COMBO_FAR_SHOCK_SPARKS_2:
		robot_far_shock_sparks(object);
		return;
	case ROBOT_COMBO_PAUSE:
		robot_combo_pause(object);
		return;
	case ROBOT_COMBO_TURN:
		robot_combo_turn(object);
		return;
	case ROBOT_COMBO_ATTACK_END_WITH_ANIMATION:
		robot_attack_end_with_animation(object);
		return;
	}
	unreachable();
}

/* The robot sends off one of its parts into the back of the screen, by the step of this action. */
void robot_launch_part_action(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case ROBOT_LAUNCH_PART_START:
		robot_launch_part_start(object);
		return;
	case ROBOT_LAUNCH_PART_RELEASE:
		robot_launch_part_release(object);
		return;
	case ROBOT_LAUNCH_PART_WAIT:
		robot_launch_part_wait(object);
		return;
	case ROBOT_LAUNCH_PART_ATTACK_END_WITH_ANIMATION:
		robot_attack_end_with_animation(object);
		return;
	}
	unreachable();
}

/* Runs a ninja of stage 7: setup, way in and shared enemy steps, checking its hits and the right edge;
   once the ninjas are dismissed it leaves in smoke. */
void ninja_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case NINJA_SETUP:
		ninja_setup(object);
		break;
	case NINJA_COME_IN:
		ninja_come_in(object);
		break;
	case ENEMY_THINK:
		vector_enemy_think(object);
		break;
	case ENEMY_ACT:
		vector_enemy_act(object);
		break;
	case ENEMY_HURT:
		enemy_hurt(object);
		break;
	case ENEMY_CLIMB:
		vector_enemy_climb(object);
		break;
	case NINJA_LEAVE:
		ninja_leave(object);
		break;
	}
	vector_enemy_take_special_hit(object);
	vector_remove_past_right_edge(object);
	if (ram.ninjas_dismissed != 0u && object->flags != OBJECT_FREE && object->state != NINJA_LEAVE)
	{
		object->state = NINJA_LEAVE;
		object->action = 0u;
		object->action_step = 0u;
		object->x_speed = 0;
		object->y_speed = 0;
		object->z_speed = 0;
		object->flags = OBJECT_SHOWN;
	}
}

/* The ninjas' action 37 by its step: it crouches for a wait (ninja_attack_delays_by_players), then
   strikes. */
void ninja_crouch_strike_action(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case NINJA_CROUCH:
		ninja_crouch(object);
		return;
	case NINJA_CROUCH_STRIKE_START:
		ninja_crouch_strike_start(object);
		return;
	case NINJA_CROUCH_STRIKE_HIT:
		ninja_crouch_strike_hit(object);
		return;
	case NINJA_CROUCH_STRIKE_ATTACK_RECOVER:
		ninja_attack_recover(object);
		return;
	case NINJA_CROUCH_STRIKE_ATTACK_END:
		ninja_attack_end(object);
		return;
	}
	unreachable();
}

/* Runs the part the robot sends off by its step: it flies into the back of the screen, shrinking, and
   goes. */
void robot_part_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case ROBOT_PART_SETUP:
		robot_part_setup(object);
		return;
	case ROBOT_PART_LAUNCH:
		robot_part_launch(object);
		return;
	case ROBOT_PART_FLY_AWAY:
		robot_part_fly_away(object);
		return;
	}
	unreachable();
}

/* The ninjas' slash by its step, striking on the animation's marked frame. */
void ninja_slash_action(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case NINJA_SLASH_START:
		ninja_slash_start(object);
		return;
	case NINJA_SLASH_HIT:
		ninja_slash_hit(object);
		return;
	case NINJA_ATTACK_RECOVER:
		ninja_attack_recover(object);
		return;
	case NINJA_ATTACK_END:
		ninja_attack_end(object);
		return;
	}
	unreachable();
}

/* The ninjas throw a star on the animation's marked frame, by the step of this action. */
void ninja_throw_action(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case NINJA_THROW_START:
		ninja_throw_start(object);
		return;
	case NINJA_THROW_RELEASE:
		ninja_throw_release(object);
		return;
	case NINJA_THROW_ATTACK_END:
		ninja_attack_end(object);
		return;
	}
	unreachable();
}

/* Runs a ninja's thrown star by its step; it goes when it hits something, leaves its floor or the
   screen. */
void ninja_star_update(struct object *object, uint8_t state)
{
	uint32_t no_floor = 0, on_screen = 0;
	uint8_t cell = 0, flags = 0;

	switch (state & 0x7Fu)
	{
	case NINJA_STAR_SETUP:
		ninja_star_setup(object);
		break;
	case NINJA_STAR_FLY:
		ninja_star_fly();
		break;
	}
	remove_off_screen(object, on_screen);
	flags = object->flags;
	if (flags == OBJECT_FREE)
		return;
	if ((flags & OBJECT_WAS_HIT) != 0u)
		object->flags = OBJECT_FREE;
	else
	{
		vector_floor_at_offset(object, 0u, &cell, &no_floor);
		if ((cell & 0x80u) != 0u || (uint8_t)object->floor_z < ((cell & 0xFu) << 3))
		{
			object->flags = OBJECT_FREE;
			return;
		}
	}
}

/* Runs a piece of the beaten robot by its step: it flies up, falls, bounces once and bursts into sparks. */
void robot_piece_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case ROBOT_PIECE_SETUP:
		robot_piece_setup(object);
		return;
	case ROBOT_PIECE_WAIT:
		robot_piece_wait(object);
		return;
	case ROBOT_PIECE_FALL:
		robot_piece_fall(object);
		return;
	case ROBOT_PIECE_BOUNCE:
		robot_piece_bounce(object);
		return;
	case ROBOT_PIECE_BURST:
		robot_piece_burst(object);
		return;
	}
	unreachable();
}

/* The ninjas' high jump at the player, striking on the way down, by its step. */
void ninja_jump_attack_action(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case NINJA_JUMP_ATTACK_START:
		ninja_jump_attack_start(object);
		return;
	case NINJA_JUMP_ATTACK_TAKE_OFF:
		ninja_jump_attack_take_off(object);
		return;
	case NINJA_JUMP_ATTACK_SPIN:
		ninja_jump_attack_spin(object);
		return;
	case NINJA_JUMP_ATTACK_DIVE:
		ninja_jump_attack_dive(object);
		return;
	case NINJA_JUMP_ATTACK_FALL:
		ninja_jump_attack_fall(object);
		return;
	}
	unreachable();
}

/* The ninja runs at the player and leaps into a slash, bouncing off the screen's edge, by its step. */
void ninja_rush_action(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case NINJA_RUSH_START:
		ninja_rush_start(object);
		return;
	case NINJA_RUSH_RUN:
		ninja_rush_run(object);
		return;
	case NINJA_RUSH_LEAP:
		ninja_rush_leap(object);
		return;
	case NINJA_RUSH_END:
		ninja_rush_end(object);
		return;
	}
	unreachable();
}

/* The ninjas' action 30 by its step: a strike while it hops back. */
void ninja_hop_strike_action(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case NINJA_HOP_STRIKE_START:
		ninja_hop_strike_start(object);
		return;
	case NINJA_HOP_STRIKE_HIT:
		ninja_hop_strike_hit(object);
		return;
	case NINJA_ATTACK_RECOVER:
		ninja_attack_recover(object);
		return;
	case NINJA_ATTACK_END:
		ninja_attack_end(object);
		return;
	}
	unreachable();
}

/* Runs a ninja that only fights hand to hand (stage 7) by its step; checks its hits and removes it off
   screen. */
void ninja_fighter_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case NINJA_FIGHTER_SETUP:
		ninja_fighter_setup(object);
		break;
	case NINJA_COME_IN:
		ninja_come_in(object);
		break;
	case ENEMY_THINK:
		vector_enemy_think(object);
		break;
	case ENEMY_ACT:
		vector_enemy_act(object);
		break;
	case ENEMY_HURT:
		enemy_hurt(object);
		break;
	case ENEMY_CLIMB:
		vector_enemy_climb(object);
		break;
	}
	vector_enemy_take_special_hit(object);
	vector_remove_past_right_edge(object);
}

/* Runs stage 7's lift that brings two goons down by its step; removed off screen. */
void goon_lift_update(struct object *object, uint8_t state)
{
	uint32_t on_screen = 0;

	switch (state & 0x7Fu)
	{
	case GOON_LIFT_SETUP:
		goon_lift_setup(object);
		break;
	case GOON_LIFT_ARRIVE:
		goon_lift_arrive(object);
		break;
	case GOON_LIFT_STOP:
		goon_lift_stop(object);
		break;
	case GOON_LIFT_DESCEND:
		goon_lift_descend(object);
		break;
	case GOON_LIFT_SETTLE:
		goon_lift_settle(object);
		break;
	case GOON_LIFT_OPEN:
		goon_lift_open(object);
		break;
	case GOON_LIFT_RISE:
		goon_lift_rise(object);
		break;
	case GOON_LIFT_REMOVE:
		goon_lift_remove(object);
		break;
	}
	remove_off_screen(object, on_screen);
}

/* Runs a part of stage 7's lift by its step: it changes its look at the lift's steps; removed off
   screen. */
void goon_lift_part_update(struct object *object, uint8_t state)
{
	uint32_t on_screen = 0;

	switch (state & 0x7Fu)
	{
	case GOON_LIFT_PART_SETUP:
		goon_lift_part_setup(object);
		break;
	case GOON_LIFT_PART_WAIT_FOR_LIFT:
		goon_lift_part_wait_for_lift(object);
		break;
	case GOON_LIFT_PART_CHANGE:
		goon_lift_part_change(object);
		break;
	case GOON_LIFT_PART_IDLE:
		goon_lift_part_idle();
		break;
	}
	remove_off_screen(object, on_screen);
}

/* The ninjas' action 32 by its step: it vanishes in a puff of smoke, moves hidden toward the player and
   appears again. */
void ninja_vanish_action(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case NINJA_VANISH_START:
		ninja_vanish_start(object);
		return;
	case NINJA_VANISH_PUFF:
		ninja_vanish_puff(object);
		return;
	case NINJA_VANISH_MOVE:
		ninja_vanish_move(object);
		return;
	case NINJA_VANISH_REAPPEAR:
		ninja_vanish_reappear(object);
		return;
	case NINJA_VANISH_SOLID:
		ninja_vanish_solid(object);
		return;
	case NINJA_VANISH_END:
		ninja_vanish_end(object);
		return;
	}
	unreachable();
}

/* Runs an obstacle a stage event drops in: it moves at the players, bounces away when hit and goes after
   its third landing; removed off screen. */
void bouncing_prop_update(struct object *object, uint8_t state)
{
	uint32_t on_screen = 0;

	switch (state & 0x7Fu)
	{
	case BOUNCING_PROP_SETUP:
		bouncing_prop_setup(object);
		break;
	case BOUNCING_PROP_FOLLOW:
	case BOUNCING_PROP_FOLLOW_2:
		bouncing_prop_follow(object);
		break;
	case BOUNCING_PROP_STOP:
		bouncing_prop_stop(object);
		break;
	case BOUNCING_PROP_BOUNCE_START:
		bouncing_prop_bounce_start(object);
		break;
	case BOUNCING_PROP_BOUNCE:
		bouncing_prop_bounce(object);
		break;
	case BOUNCING_PROP_KNOCKED:
		bouncing_prop_knocked(object);
		break;
	case BOUNCING_PROP_LEAVE & 0x7Fu:
		bouncing_prop_leave(object);
		break;
	case BOUNCING_PROP_FALL_IN & 0x7Fu:
		bouncing_prop_fall_in(object);
		break;
	}
	bouncing_prop_check_owner(object);
	remove_off_screen(object, on_screen);
}

/* Runs a spark of the robot's shock by its step: it lasts the frames hit_spark_times gives by its state. */
void robot_spark_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case ROBOT_SPARK_SETUP:
		robot_spark_setup(object);
		return;
	case ROBOT_SPARK_FADE:
		robot_spark_fade(object);
		return;
	}
	unreachable();
}

/* Runs the scrap the beaten robot leaves on the floor by its step: it lies there, can be carried, thrown
   or dropped, and bursts when it hits something or lands; removed off screen. */
void robot_scrap_update(struct object *object, uint8_t state)
{
	uint32_t on_screen = 0;

	switch (state & 0x7Fu)
	{
	case ROBOT_SCRAP_SETUP:
		robot_scrap_setup(object);
		break;
	case ROBOT_SCRAP_LIE:
	case ROBOT_SCRAP_LIE_2:
		robot_scrap_lie();
		break;
	case ROBOT_SCRAP_PICK_UP:
		robot_scrap_pick_up(object);
		break;
	case ROBOT_SCRAP_THROW:
		robot_scrap_throw(object);
		break;
	case ROBOT_SCRAP_FLY:
		robot_scrap_fly(object);
		break;
	case ROBOT_SCRAP_DROP:
		robot_scrap_drop(object);
		break;
	case ROBOT_SCRAP_DROP_LAND:
		robot_scrap_drop_land(object);
		break;
	case OBJECT_BEATEN & 0x7Fu:
	case OBJECT_HURT & 0x7Fu:
		robot_scrap_burst(object);
		break;
	}
	if ((object->state & 0x80u) == 0u && object->state > ROBOT_SCRAP_LIE_2)
	{
		object_take_special_hit(object);
		robot_scrap_check_hit(object);
	}
	robot_scrap_keep_on_floor(object);
	remove_off_screen(object, on_screen);
}

/* Runs a ninja that throws stars (stage 7) by its step; checks its hits and removes it off screen. */
void ninja_thrower_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case NINJA_THROWER_SETUP:
		ninja_thrower_setup(object);
		break;
	case NINJA_COME_IN:
		ninja_come_in(object);
		break;
	case ENEMY_THINK:
		vector_enemy_think(object);
		break;
	case ENEMY_ACT:
		vector_enemy_act(object);
		break;
	case ENEMY_HURT:
		enemy_hurt(object);
		break;
	case ENEMY_CLIMB:
		vector_enemy_climb(object);
		break;
	}
	vector_enemy_take_special_hit(object);
	vector_remove_past_right_edge(object);
}

/* Runs a walking donut (stage 6) by its step: its setup, its way in, the shared enemy steps; checks its
   hits and removes it off screen. */
void donut_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case DONUT_SETUP:
		donut_setup(object);
		break;
	case DONUT_COME_IN:
		donut_come_in(object);
		break;
	case ENEMY_THINK:
		vector_enemy_think(object);
		break;
	case ENEMY_ACT:
		vector_enemy_act(object);
		break;
	case ENEMY_HURT:
		enemy_hurt(object);
		break;
	case ENEMY_CLIMB:
		vector_enemy_climb(object);
		break;
	}
	vector_enemy_take_special_hit(object);
	vector_remove_past_right_edge(object);
}

/* Runs the flying saxophone of stage 6, which throws things, by its step, and checks its hits. */
void flying_saxophone_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case FLYING_SAXOPHONE_SETUP:
		flying_saxophone_setup(object);
		break;
	case FLYING_SAXOPHONE_COME_IN:
		flying_saxophone_come_in(object);
		break;
	case FLYING_SAXOPHONE_FLY:
		flying_saxophone_fly(object);
		break;
	case FLYING_SAXOPHONE_VOLLEY:
		flying_saxophone_volley(object);
		break;
	case FLYING_SAXOPHONE_SINGLE_THROW:
		flying_saxophone_single_throw(object);
		break;
	case OBJECT_BEATEN & 0x7Fu:
		flying_saxophone_die(object);
		break;
	case OBJECT_HURT & 0x7Fu:
		flying_saxophone_hurt(object);
		break;
	}
	object_take_special_hit(object);
}

/* The robot steps forward with a shock that puts in sparks by robot_advance_shock_sparks_by_frame. */
void robot_advance_shock_action(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case ROBOT_ADVANCE_SHOCK_START:
		robot_advance_shock_start(object);
		return;
	case ROBOT_ADVANCE_SHOCK_SPARKS:
		robot_advance_shock_sparks(object);
		return;
	case ROBOT_ATTACK_END:
		robot_attack_end(object);
		return;
	}
	unreachable();
}

/* The walking donut rolls fast at the player for 32 frames, by the step of this action. */
void donut_roll_action(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case DONUT_ROLL_START:
		donut_roll_start(object);
		return;
	case DONUT_ROLL_GO:
		donut_roll_go(object);
		return;
	case DONUT_ROLL_END:
		donut_roll_end(object);
		return;
	}
	unreachable();
}

/* The walking donut throws a small donut on the animation's marked frame, by the step of this action. */
void donut_throw_action(struct object *object, uint8_t step)
{
	switch (step & 0x7Fu)
	{
	case DONUT_THROW_START:
		donut_throw_start(object);
		return;
	case DONUT_THROW_RELEASE:
		donut_throw_release(object);
		return;
	case DONUT_THROW_END:
		donut_throw_end(object);
		return;
	}
	unreachable();
}

/* Runs what the donut throws by its step: it flies straight, fast; removed off screen. */
void donut_shot_update(struct object *object, uint8_t state)
{
	uint32_t on_screen = 0;

	switch (state & 0x7Fu)
	{
	case DONUT_SHOT_SETUP:
		donut_shot_setup(object);
		break;
	case DONUT_SHOT_FLY:
		donut_shot_fly();
		break;
	}
	remove_off_screen(object, on_screen);
}

/* Runs what the flying saxophone throws: thrown up, it falls and bursts where it lands. */
void flying_saxophone_shot_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case FLYING_SAXOPHONE_SHOT_SETUP:
		flying_saxophone_shot_setup(object);
		return;
	case FLYING_SAXOPHONE_SHOT_FALL:
		flying_saxophone_shot_fall(object);
		return;
	case FLYING_SAXOPHONE_SHOT_BURST:
		flying_saxophone_shot_burst(object);
		return;
	case FLYING_SAXOPHONE_SHOT_REMOVE:
		flying_saxophone_shot_remove(object);
		return;
	}
	unreachable();
}

/* A stage event's handler that does nothing. */
void empty_stage_event_02(void)
{
}

/* An object handler that does nothing. */
void empty_object_handler_1a(void)
{
}

/* Runs the Dreamland boss's shadow by its step. */
void dreamland_boss_shadow_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case DREAMLAND_BOSS_SHADOW_SETUP:
		dreamland_boss_shadow_setup(object);
		return;
	case DREAMLAND_BOSS_SHADOW_FOLLOW:
		dreamland_boss_shadow_follow(object);
		return;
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
void dreamland_boss_chain_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case DREAMLAND_BOSS_CHAIN_SETUP:
		dreamland_boss_chain_setup(object);
		break;
	case DREAMLAND_BOSS_CHAIN_LEAD:
		dreamland_boss_chain_lead(object);
		break;
	case DREAMLAND_BOSS_CHAIN_LINK_SETUP:
		dreamland_boss_chain_link_setup(object);
		break;
	case DREAMLAND_BOSS_CHAIN_LINK_ORDER:
		dreamland_boss_chain_link_order(object);
		break;
	case DREAMLAND_BOSS_CHAIN_LINK_FOLLOW:
		dreamland_boss_chain_link_follow(object);
		break;
	case DREAMLAND_BOSS_CHAIN_POP & 0x7Fu:
	case DREAMLAND_BOSS_CHAIN_POP_2 & 0x7Fu:
		dreamland_boss_chain_pop(object);
		break;
	}
	dreamland_boss_chain_follow_facing(object);
}

/* Runs the head of the boss's chain by its step: it follows its paths and lashes out. */
void dreamland_boss_chain_head_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case DREAMLAND_BOSS_CHAIN_HEAD_SETUP:
		dreamland_boss_chain_head_setup(object);
		break;
	case DREAMLAND_BOSS_CHAIN_HEAD_FOLLOW_PATH:
		dreamland_boss_chain_head_follow_path(object);
		break;
	case DREAMLAND_BOSS_CHAIN_HEAD_CHOOSE_LASH:
		dreamland_boss_chain_head_choose_lash(object);
		break;
	case DREAMLAND_BOSS_CHAIN_HEAD_LASH:
		dreamland_boss_chain_head_lash(object);
		break;
	case DREAMLAND_BOSS_CHAIN_HEAD_WITHDRAW:
		dreamland_boss_chain_head_withdraw(object);
		break;
	case DREAMLAND_BOSS_CHAIN_HEAD_RETRACT:
		dreamland_boss_chain_head_retract(object);
		break;
	case DREAMLAND_BOSS_CHAIN_POP & 0x7Fu:
	case DREAMLAND_BOSS_CHAIN_POP_2 & 0x7Fu:
		dreamland_boss_chain_pop(object);
		break;
	}
	dreamland_boss_chain_follow_facing(object);
}

/* Runs an object that puts out a chain of balls and keeps facing the nearest player, by its step. */
void chain_holder_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case CHAIN_HOLDER_SETUP:
		chain_holder_setup(object);
		return;
	case CHAIN_HOLDER_PUT_OUT_CHAIN:
		chain_holder_put_out_chain(object);
		return;
	case CHAIN_HOLDER_WATCH:
		chain_holder_watch(object);
		return;
	}
}

/* Runs a ball the Dreamland boss spits by its step; it bursts when it hits something, and stretches with
   its speed in depth. */
void boss_ball_update(struct object *object, uint8_t state)
{
	uint16_t y_speed_size = 0;
	int16_t y_speed = 0;

	switch (state & 0x7Fu)
	{
	case BOSS_BALL_SETUP:
		boss_ball_setup(object);
		break;
	case BOSS_BALL_FLY_OUT:
		boss_ball_fly_out(object);
		break;
	case BOSS_BALL_HOME_IN:
		boss_ball_home_in(object);
		break;
	case BOSS_BALL_LAND:
		boss_ball_land(object);
		break;
	case BOSS_BALL_BURST_OUT:
	case BOSS_BALL_BURST_OUT_2:
		boss_ball_burst_out(object);
		break;
	case BOSS_BALL_REMOVE:
	case BOSS_BALL_REMOVE_2:
		boss_ball_remove(object);
		break;
	case BOSS_BALL_BURST:
		boss_ball_burst(object);
		break;
	}
	if ((object->flags & OBJECT_WAS_HIT) != 0u)
		object->state = BOSS_BALL_BURST;
	y_speed = object->y_speed;
	y_speed_size = y_speed < 0 ? -y_speed : y_speed;
	object->zoom_x = (y_speed_size >> 3) + 0x40u;
	object->flags |= OBJECT_ZOOMED;
	face_movement(object);
}

/* Runs a puff of the trail the boss's balls leave, by its step. */
void boss_ball_trail_update(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case BOSS_BALL_TRAIL_SETUP:
		boss_ball_trail_setup(object);
		return;
	case BOSS_BALL_TRAIL_FADE:
		boss_ball_trail_fade(object);
		return;
	}
	unreachable();
}

/* Unused: prints in hex the first enemy's vitality, a scene variable, the camera's x and the cemetery's
   scroll (a debug display). */
void unused_show_debug_values(void)
{
	uint8_t colour = 0;

	colour = 0u;
	unused_vector_print_hex_byte(unused_debug_tile_places[0], OBJECT_NUMBER(14)->vitality, colour);
	unused_vector_print_hex_byte(unused_debug_tile_places[1], ram.dreamland_boss_phase_vitality, colour);
	ram.debug_value = ram.camera_x + 0x150u;
	unused_vector_print_hex_byte(unused_debug_tile_places[6], ram.debug_value_high, colour);
	unused_vector_print_hex_byte(unused_debug_tile_places[7], ram.debug_value_low, colour);
	ram.debug_value = ram.cemetery_scroll;
	unused_vector_print_hex_byte(unused_debug_tile_places[8], ram.debug_value_high, colour);
	unused_vector_print_hex_byte(unused_debug_tile_places[9], ram.debug_value_low, colour);
}
