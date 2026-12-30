/**
 *    Name:        enemies/goons.c
 *    Description: the goons: their set-ups and their entrances by type
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* A goon that throws bombs (stages 2, 3 and 4): set up, then the enemies' states. */
void bomb_goon(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case BOMB_GOON_START:
		bomb_goon_start(object);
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

/* A goon that runs in, throws one bomb and then fights (the forest of stage 3). */
void goon_bomb_run_in(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case GOON_BOMB_RUN_IN_SET_UP:
		goon_bomb_run_in_set_up(object);
		break;
	case GOON_BOMB_RUN_IN_STEP:
		goon_bomb_run_in_step(object);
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

/* A goon that grabs at close range most of the time (stages 1 to 3 and 5). */
void goon_close_grabber(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case GOON_CLOSE_GRABBER_START:
		goon_close_grabber_start(object);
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

/* A goon that never grabs: strikes close, jumps or walks up to strike from afar (most stages, and the
   timed spawn lists). */
void goon_striker(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case GOON_STRIKER_START:
		goon_striker_start(object);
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

/* A plain goon with its own hit reaction, which only the timed spawn lists put in. */
void goon_from_timed_list(struct object *object, uint8_t state)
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
	case ENEMY_REACT:
		enemy_react_with_walls(object);
		break;
	case ENEMY_CLIMB:
		vector_enemy_climb(object);
		break;
	}
	enemy_take_special_hit_or_fall(object);
	vector_remove_past_right_edge(object);
}

/* A goon that comes down hanging from a balloon (stage 2, and the timed spawn lists): set up, comes
   down, then fights. */
void goon_descent(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case GOON_DESCENT_SET_UP:
		goon_descent_set_up(object);
		break;
	case GOON_DESCENT_STEP:
		goon_descent_step(object);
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

/* A goon that runs in toward its target for the frames its spawn gives, then fights. */
void goon_rush_in(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case GOON_RUSH_IN_SET_UP:
		goon_rush_in_set_up(object);
		break;
	case GOON_RUSH_IN_STEP:
		goon_rush_in_step(object);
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

/* A goon that comes from the back of the stage down to the floor. */
void goon_from_back(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case GOON_FROM_BACK_SET_UP:
		goon_from_back_set_up(object);
		break;
	case GOON_FROM_BACK_STEP:
		goon_from_back_step(object);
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

/* A goon with a hat that strikes its entrance pose and walks up onto the floor. */
void hat_goon_step_out(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case HAT_GOON_STEP_OUT_SET_UP:
		hat_goon_step_out_set_up(object);
		break;
	case GOON_STEP_OUT_STEP:
		goon_step_out_step(object);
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

/* A goon that runs in from a side of the cemetery's moving ground and jumps up (the cemetery of stage
   3). */
void goon_jump_in(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case GOON_JUMP_IN_SET_UP:
		goon_jump_in_set_up(object);
		break;
	case GOON_JUMP_IN_STEP:
		goon_jump_in_step(object);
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

/* A goon that comes up from below the cemetery's floor and jumps out (the cemetery of stage 3). */
void goon_from_below(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case GOON_FROM_BELOW_SET_UP:
		goon_from_below_set_up(object);
		break;
	case GOON_FROM_BELOW_STEP:
		goon_from_below_step(object);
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

/* A goon that never grabs, which runs in from a side of the cemetery's moving ground and jumps up. */
void goon_striker_jump_in(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case GOON_STRIKER_JUMP_IN_SET_UP:
		goon_striker_jump_in_set_up(object);
		break;
	case GOON_JUMP_IN_STEP:
		goon_jump_in_step(object);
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

/* A goon that walks up onto the floor. */
void goon_walk_up(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case GOON_STEP_OUT_SET_UP:
		goon_step_out_set_up(object);
		break;
	case GOON_WALK_UP_STEP:
		goon_walk_up_step(object);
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

/* A goon that shows when the scroll brings it in, then walks in at a slant onto the floor. */
void goon_walk_in(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case GOON_WALK_IN_SET_UP:
		goon_walk_in_set_up(object);
		break;
	case GOON_WALK_IN_STEP:
		goon_walk_in_step(object);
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

/* A goon that strikes its entrance pose (getting out of the police car when its spawn says so) and walks
   up onto the floor. */
void goon_step_out(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case GOON_STEP_OUT_SET_UP:
		goon_step_out_set_up(object);
		break;
	case GOON_STEP_OUT_STEP:
		goon_step_out_step(object);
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

/* The balloon a descending goon hangs from: runs its state (setting up, carried, let go, rising). */
void goon_balloon(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case GOON_BALLOON_SET_UP:
		goon_balloon_set_up(object);
		return;
	case GOON_BALLOON_CARRIED:
		goon_balloon_carried(object);
		return;
	case GOON_BALLOON_LET_GO:
		goon_balloon_let_go(object);
		return;
	case GOON_BALLOON_RISE:
		goon_balloon_rise(object);
		return;
	}
	unreachable();
}

/* A goon hidden until the scroll brings it in, that then runs in onto the floor (stage 4). */
void goon_run_in(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case GOON_RUN_IN_SET_UP:
		goon_run_in_set_up(object);
		break;
	case GOON_RUN_IN_STEP:
		goon_run_in_step(object);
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

/* A goon with a hat that waits for the scroll and jumps in (stage 4). */
void hat_goon_jump_in(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case HAT_GOON_JUMP_IN_SET_UP:
		hat_goon_jump_in_set_up(object);
		break;
	case HAT_GOON_JUMP_IN_STEP:
		hat_goon_jump_in_step(object);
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

/* A goon with a hat waiting where the scroll brings it in, that then steps forward (stage 4). */
void hat_goon_waiting(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case HAT_GOON_WAITING_SET_UP:
		hat_goon_waiting_set_up(object);
		break;
	case HAT_GOON_WAITING_STEP:
		hat_goon_waiting_step(object);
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

/* A goon hidden for a while that then comes in by a direction and a speed onto the floor. */
void goon_delayed(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case GOON_DELAYED_SET_UP:
		goon_delayed_set_up(object);
		break;
	case GOON_DELAYED_STEP:
		goon_delayed_step(object);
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

/* A goon that waits for the scroll and drops down. */
void goon_drop(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case GOON_DROP_SET_UP:
		goon_drop_set_up(object);
		break;
	case GOON_DROP_STEP:
		goon_drop_step(object);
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

/* A goon with an umbrella floating down into the cemetery (the cemetery of stage 3). */
void cemetery_umbrella_goon(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case CEMETERY_UMBRELLA_GOON_SET_UP:
		cemetery_umbrella_goon_set_up(object);
		break;
	case CEMETERY_UMBRELLA_GOON_FLOAT_DOWN:
		cemetery_umbrella_goon_float_down(object);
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

/* A goon that grabs close but mostly keeps its distance further off (most stages). */
void goon_keeps_away(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case GOON_KEEPS_AWAY_START:
		goon_keeps_away_start(object);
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

/* A goon with an umbrella floating down from above. */
void umbrella_goon_float_down(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case UMBRELLA_GOON_FLOAT_DOWN_SET_UP:
		umbrella_goon_float_down_set_up(object);
		break;
	case UMBRELLA_GOON_FLOAT_DOWN_STEP:
		umbrella_goon_float_down_step(object);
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

/* A goon with a hat that runs across the screen once the scroll brings it in. */
void hat_goon_run_across(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case HAT_GOON_RUN_ACROSS_SET_UP:
		hat_goon_run_across_set_up(object);
		break;
	case HAT_GOON_RUN_ACROSS_STEP:
		hat_goon_run_across_step(object);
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

/* A goon that strikes its entrance pose, steps onto the floor and takes up a shovel. */
void shovel_goon_step_out(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case SHOVEL_GOON_STEP_OUT_SET_UP:
		shovel_goon_step_out_set_up(object);
		break;
	case SHOVEL_GOON_STEP_OUT_STEP:
		shovel_goon_step_out_step(object);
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

/* A goon that never grabs, which runs in toward its target for the frames its spawn gives, then fights. */
void goon_striker_rush_in(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case GOON_STRIKER_RUSH_IN_SET_UP:
		goon_striker_rush_in_set_up(object);
		break;
	case GOON_RUSH_IN_STEP:
		goon_rush_in_step(object);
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

/* A goon with a hat: set up, then the enemies' states. */
void hat_goon(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case HAT_GOON_START:
		hat_goon_start(object);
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

/* A goon with an umbrella: set up, then the enemies' states. */
void umbrella_goon(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case UMBRELLA_GOON_START:
		umbrella_goon_start(object);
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

/* A goon with a shovel: set up, then the enemies' states. */
void shovel_goon(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case SHOVEL_GOON_START:
		shovel_goon_start(object);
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

/* A goon with a hat that never throws it: backs off at mid range and walks up to strike from afar
   (stages 3 and 7). */
void hat_goon_brawler(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case HAT_GOON_BRAWLER_START:
		hat_goon_brawler_start(object);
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

/* Unused: a slot of the goons' bank that jumps to hat_goon_set_up. */
void unused_vector_hat_goon_set_up(struct object *object)
{
	hat_goon_set_up(object);
}

/* Unused: a slot of the goons' bank that jumps to umbrella_goon_set_up. */
void unused_vector_umbrella_goon_set_up(struct object *object)
{
	umbrella_goon_set_up(object);
}

/* Unused: a slot of the goons' bank that jumps to shovel_goon_set_up. */
void unused_vector_shovel_goon_set_up(struct object *object)
{
	shovel_goon_set_up(object);
}

/* A goon that walks in from the left onto the floor and waits there. */
void goon_from_side(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case GOON_FROM_SIDE_SET_UP:
		goon_from_side_set_up(object);
		break;
	case GOON_FROM_SIDE_STEP:
		goon_from_side_step(object);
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

/* A goon with a shovel that charges in swinging it for the frames its spawn gives, then fights. */
void shovel_goon_rush_in(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case SHOVEL_GOON_RUSH_IN_SET_UP:
		shovel_goon_rush_in_set_up(object);
		break;
	case SHOVEL_GOON_RUSH_IN_STEP:
		shovel_goon_rush_in_step(object);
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

/* A goon with an umbrella that runs in toward its target for the frames its spawn gives, then fights. */
void umbrella_goon_rush_in(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case UMBRELLA_GOON_RUSH_IN_SET_UP:
		umbrella_goon_rush_in_set_up(object);
		break;
	case GOON_RUSH_IN_STEP:
		goon_rush_in_step(object);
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

/* A goon that never grabs, which walks in from the left onto the floor. */
void goon_striker_from_side(struct object *object, uint8_t state)
{
	switch (state & 0x7Fu)
	{
	case GOON_STRIKER_FROM_SIDE_SET_UP:
		goon_striker_from_side_set_up(object);
		break;
	case GOON_FROM_SIDE_STEP:
		goon_from_side_step(object);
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

/* Sets up a goon that looks like the hat goon, with the behaviour of the brawler. */
void hat_goon_brawler_set_up(struct object *object)
{
	goon_base_set_up(object);
	object->kind = KIND_GOON_WITH_HAT;
	object->behaviour = data_place(hat_goon_brawler_set_up_enemy_behaviour);
	object->attributes = (object->attributes & ~0xFu) | OBJECT_OWN_COLOUR | 6u;
}

/* Its state 0: set up, weakened when its spawn says so, straight to choosing (state 2). */
void hat_goon_brawler_start(struct object *object)
{
	hat_goon_brawler_set_up(object);
	goon_weaken_if_marked(object);
	object->parameter = 0u;
	object->state = ENEMY_THINK;
}

/* Sets up a plain goon: its retarget time and facing, counted among the stage's enemies (enemy_class),
   its nearest player and the distances to it. */
void goon_base_set_up(struct object *object)
{
	struct object *nearest_player = NULL;

	vector_object_setup(object, goon_base_object_setup);
	object->retarget_time = 0x10u;
	object->attributes |= OBJECT_FACES_LEFT;
	object->enemy_class = ENEMY_CLASS_GOON;
	nearest_player = vector_choose_nearest_player(object);
	vector_measure_target(object, nearest_player);
}

/* Sets up a goon that keeps its distance, standing. */
void goon_keeps_away_set_up(struct object *object)
{
	goon_base_set_up(object);
	object->behaviour = data_place(goon_keeps_away_set_up_enemy_behaviour);
	object->animation = ANIMATION_RESTART | 6u;
}

/* Its state 0: set up, weakened when its spawn says so, straight to choosing. */
void goon_keeps_away_start(struct object *object)
{
	goon_keeps_away_set_up(object);
	goon_weaken_if_marked(object);
	object->parameter = 0u;
	object->state = ENEMY_THINK;
}

/* Sets up a goon that never grabs. */
void goon_striker_set_up(struct object *object)
{
	goon_base_set_up(object);
	object->behaviour = data_place(goon_striker_set_up_enemy_behaviour);
	object->attributes = (object->attributes & ~0xFu) | OBJECT_OWN_COLOUR | 6u;
}

/* Its state 0: set up, weakened when its spawn says so, straight to choosing. */
void goon_striker_start(struct object *object)
{
	goon_striker_set_up(object);
	goon_weaken_if_marked(object);
	object->parameter = 0u;
	object->state = ENEMY_THINK;
}

/* A goon whose spawn gave it a parameter other than 0 has 1 health. */
void goon_weaken_if_marked(struct object *object)
{
	if (object->parameter != 0u)
		object->vitality = 1u;
}

/* Sets up a goon that grabs at close range. */
void goon_close_grabber_set_up(struct object *object)
{
	goon_base_set_up(object);
	object->behaviour = data_place(goon_close_grabber_set_up_enemy_behaviour);
}

/* Its state 0: set up, weakened when its spawn says so, straight to choosing. */
void goon_close_grabber_start(struct object *object)
{
	goon_close_grabber_set_up(object);
	goon_weaken_if_marked(object);
	object->parameter = 0u;
	object->state = ENEMY_THINK;
}

/* Shows the balloon 60 pixels above its goon, moving with it. */
void goon_balloon_set_up(struct object *object)
{
	struct object *goon = NULL;

	vector_object_setup(object, goon_balloon_setup);
	object->flags = OBJECT_SHOWN;
	goon = OBJECT(object->parent);
	ram.priority_bits = goon->attributes & OBJECT_PRIORITY;
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | ram.priority_bits;
	object->x_speed = goon->x_speed;
	object->z_speed = goon->z_speed;
	object->x = goon->x;
	object->y = goon->y;
	object->z = goon->z + 0x3Cu;
	object->state++;
}

/* Carried (state 1): lets go when its goon is hurt (state 4); the goon also lets go of it on its own. */
void goon_balloon_carried(struct object *object)
{
	struct object *goon = NULL;

	goon = OBJECT(object->parent);
	if (goon->state == ENEMY_REACT)
		object->state++;
}

/* Let go (state 2): starts rising. */
void goon_balloon_let_go(struct object *object)
{
	object->z_speed = 0x100;
	object->state++;
}

/* The balloon rises faster and faster, until it is gone at 240 pixels high. */
void goon_balloon_rise(struct object *object)
{
	object->z_speed += 4u;
	if (object->z >= 0xF0u)
		object->flags = OBJECT_FREE;
}

/* Sets a goon coming down with its balloon for 104 frames, at the x and x speed goon_descent_starts
   gives; with no room for a balloon it goes straight to thinking. */
void goon_descent_set_up(struct object *object)
{
	uint32_t slot_found = 0;
	const struct descent_start *descent_start = NULL;
	struct object *balloon = NULL;

	vector_goon_setup(object);
	vector_spawn_child(object, &balloon, &slot_found, goon_descent_child);
	if (slot_found == 0u)
	{
		object->timer = 0u;
		object->parameter = 0u;
		object->state = ENEMY_THINK;
		return;
	}
	object->goon_descent.balloon = ADDRESS(balloon);
	object->animation = ANIMATION_RESTART | 0x30u;
	object->timer = 0x68u;
	descent_start = &goon_descent_starts[object->parameter];
	object->x = descent_start->x;
	object->x_speed = descent_start->x_speed;
	object->parameter = 0u;
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_IN_AIR;
	object->z_speed = -0x200;
	object->floor_z = 0;
	object->state++;
}

/* Its entrance (state 1): runs its step (action_step) and faces the way it moves. */
void goon_descent_step(struct object *object)
{
	switch (object->action_step & 0x7Fu)
	{
	case GOON_DESCENT_FLOAT:
		goon_descent_float(object);
		break;
	case GOON_DESCENT_LAND:
		goon_descent_land(object);
		break;
	}
	vector_face_direction(object);
}

/* Comes down keeping the height of the floor under it; when its time is up it lets go of the balloon. */
void goon_descent_float(struct object *object)
{
	uint32_t no_floor = 0;
	uint8_t floor_value = 0;

	vector_floor_at_offset(object, 0u, &floor_value, &no_floor);
	object->floor_z = (object->floor_z & 0xFF00u) | ((floor_value & 0xFu) << 3);
	if (--object->timer == 0u)
	{
		OBJECT(object->goon_descent.balloon)->state = DESCENT_BALLOON_RELEASE;
		object->animation = ANIMATION_RESTART | 0x28u;
		object->action_step++;
	}
	vector_check_landing(object);
}

/* Falls with gravity; landing, takes its nearest player and goes to choosing. */
void goon_descent_land(struct object *object)
{
	struct object *nearest_player = NULL;

	if (vector_apply_gravity(object) == 0u)
		return;
	nearest_player = vector_choose_nearest_player(object);
	vector_measure_target(object, nearest_player);
	vector_set_walk_speed_by_direction(object, object->target_direction);
	vector_face_direction(object);
	object->state = ENEMY_THINK;
	object->timer = 0u;
}

/* Sets up the goon with a hat that will run across, with its entrance hit box. */
void hat_goon_run_across_set_up(struct object *object)
{
	hat_goon_set_up(object);
	object->parameter = 0u;
	object->state++;
	vector_set_hit_box(object, hat_goon_entrance_box);
}

/* Its entrance (state 1): runs its step and takes the floor's priority and height under it. */
void hat_goon_run_across_step(struct object *object)
{
	switch (object->action_step & 0x7Fu)
	{
	case HAT_GOON_RUN_ACROSS_POSE:
		hat_goon_run_across_pose(object);
		break;
	case HAT_GOON_RUN_ACROSS_WAIT:
		hat_goon_run_across_wait(object);
		break;
	case HAT_GOON_RUN_ACROSS_RUN:
		hat_goon_run_across_run(object);
		break;
	case HAT_GOON_RUN_ACROSS_RUNNING:
		hat_goon_run_across_running();
		break;
	}
	goon_follow_floor(object);
}

/* Takes its entrance pose. */
void hat_goon_run_across_pose(struct object *object)
{
	object->animation = ANIMATION_RESTART | 0x22u;
	object->action_step++;
}

/* Keeps its pose going until it is left of x 256. */
void hat_goon_run_across_wait(struct object *object)
{
	object->animation |= ANIMATION_RESTART;
	if (object->x < 0x100u)
		object->action_step++;
}

/* At the end of the pose's animation, starts running right. */
void hat_goon_run_across_run(struct object *object)
{
	if ((object->animation_flags & ANIMATION_ENDED) == 0u)
	{
		hat_goon_run_across_running();
		return;
	}
	object->x_speed = 0x200;
	object->animation = ANIMATION_RESTART | 0x10u;
	object->action_step++;
	face_movement(object);
}

/* Step 3: keeps running until it leaves the screen. */
void hat_goon_run_across_running(void)
{
}

/* Its state 0: a goon with an umbrella that will run the frames its spawn gives. */
void umbrella_goon_rush_in_set_up(struct object *object)
{
	umbrella_goon_set_up(object);
	object->timer = object->parameter;
	object->parameter = 0u;
	object->state++;
}

/* Sets up a goon with a shovel that will charge for the frames its spawn gives. */
void shovel_goon_rush_in_set_up(struct object *object)
{
	shovel_goon_set_up(object);
	object->animation = ANIMATION_RESTART | 0x24u;
	object->timer = object->parameter;
	object->parameter = 0u;
	object->state++;
}

/* Its entrance (state 1): runs its step and takes the floor's priority and height under it. */
void shovel_goon_rush_in_step(struct object *object)
{
	switch (object->action_step & 0x7Fu)
	{
	case SHOVEL_GOON_RUSH_IN_START:
		shovel_goon_rush_in_start(object);
		break;
	case SHOVEL_GOON_RUSH_IN_SWING:
		shovel_goon_rush_in_swing(object);
		break;
	}
	goon_follow_floor(object);
}

/* Step 0: runs toward its target. */
void shovel_goon_rush_in_start(struct object *object)
{
	object->x_speed = 0x200;
	if (object->target_direction >= 0x40u && object->target_direction < 0xC0u)
		object->x_speed = -object->x_speed;
	object->action_step++;
	vector_face_direction(object);
}

/* Runs with its shovel's hit box on one frame in four; when its time is up takes the hit box of its body
   and goes to thinking. */
void shovel_goon_rush_in_swing(struct object *object)
{
	if (--object->timer != 0u)
	{
		if ((object->timer & 3u) != 0u)
		{
			vector_set_hit_box(object, goon_entrance_body_box);
			return;
		}
		vector_set_hit_box(object, shovel_goon_rush_in_swing_box);
		return;
	}
	vector_set_hit_box(object, goon_entrance_body_box);
	object->state = ENEMY_THINK;
	object->timer = 0u;
}

/* Its state 0: a striker goon that will run the frames its spawn gives. */
void goon_striker_rush_in_set_up(struct object *object)
{
	goon_striker_set_up(object);
	object->timer = object->parameter;
	object->parameter = 0u;
	object->state++;
}

/* Its state 0: a goon that will run the frames its spawn gives. */
void goon_rush_in_set_up(struct object *object)
{
	vector_goon_setup(object);
	object->timer = object->parameter;
	object->parameter = 0u;
	object->state++;
}

/* The rush in (state 1): runs its step and takes the floor's priority and height under it. */
void goon_rush_in_step(struct object *object)
{
	switch (object->action_step & 0x7Fu)
	{
	case GOON_RUSH_IN_START:
		goon_rush_in_start(object);
		break;
	case GOON_RUSH_IN_RUN:
		goon_rush_in_run(object);
		break;
	}
	goon_follow_floor(object);
}

/* Starts running toward its target. */
void goon_rush_in_start(struct object *object)
{
	object->animation = ANIMATION_RESTART | 0x10u;
	object->x_speed = 0x200;
	if (object->target_direction >= 0x40u && object->target_direction < 0xC0u)
		object->x_speed = -object->x_speed;
	object->action_step++;
	vector_face_direction(object);
}

/* Step 1: after its time takes its nearest player and goes to choosing. */
void goon_rush_in_run(struct object *object)
{
	struct object *nearest_player = NULL;

	if (--object->timer != 0u)
		return;
	nearest_player = vector_choose_nearest_player(object);
	vector_measure_target(object, nearest_player);
	vector_set_walk_speed_by_direction(object, object->target_direction);
	vector_face_direction(object);
	object->state = ENEMY_THINK;
	object->timer = 0u;
}

/* A new goon at the back: shown but not to be hit, with the sprite priority of the back, facing its
   nearest player. */
void goon_from_back_set_up(struct object *object)
{
	struct object *nearest_player = NULL;

	vector_goon_setup(object);
	object->state++;
	object->animation = ANIMATION_RESTART | 3u;
	object->flags = OBJECT_SHOWN;
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_1;
	nearest_player = vector_choose_nearest_player(object);
	vector_measure_target(object, nearest_player);
	vector_face_direction(object);
}

/* Its entrance (state 1): runs its step. */
void goon_from_back_step(struct object *object)
{
	switch (object->action_step & 0x7Fu)
	{
	case GOON_FROM_BACK_PLACE:
		goon_from_back_place(object);
		return;
	case GOON_FROM_BACK_REACH_FLOOR:
		goon_from_back_reach_floor(object);
		return;
	case GOON_FROM_BACK_WAIT:
		goon_from_back_wait(object);
		return;
	}
}

/* Step 0: at the x goon_from_back_xs gives, at the back (y 50), coming forward. */
void goon_from_back_place(struct object *object)
{
	object->x = goon_from_back_xs[object->parameter];
	object->y = 0x50;
	object->y_speed = 0x100;
	object->parameter = 0u;
	object->action_step++;
}

/* Step 1: once there is floor under it, takes its height and can be hit; waits 64 frames. */
void goon_from_back_reach_floor(struct object *object)
{
	uint32_t no_floor = 0;
	uint8_t floor_value = 0;
	struct object *target = NULL;

	vector_floor_at_offset(object, 0u, &floor_value, &no_floor);
	if ((floor_value & 0x80u) == 0u)
	{
		object->next_floor_cell = floor_value;
		object->floor_z = (object->floor_z & 0xFF00u) | ((floor_value & 0xFu) << 3);
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
		object->timer = 0x40u;
		object->action_step++;
	}
	if ((ram.frame_count & 7u) != 0u)
		return;
	target = OBJECT(object->target);
	vector_measure_target(object, target);
	vector_face_direction(object);
}

/* Step 2: waits facing its target (checked every 8 frames), then goes to choosing. */
void goon_from_back_wait(struct object *object)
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

/* A goon with a hat that waits, with the x the scroll must bring it in at, its attributes and its flags
   from waiting_hat_goon_starts. */
void hat_goon_waiting_set_up(struct object *object)
{
	const struct waiting_hat_goon_start *waiting_hat_goon_start = NULL;

	hat_goon_set_up(object);
	object->animation = ANIMATION_RESTART | 0x37u;
	waiting_hat_goon_start = &waiting_hat_goon_starts[object->parameter];
	object->hat_goon_waiting.trigger_x = waiting_hat_goon_start->trigger_x;
	object->attributes = waiting_hat_goon_start->attributes;
	object->hat_goon_waiting.start_flags = (object->parameter & 0x80u) | waiting_hat_goon_start->flags;
	object->parameter = 0u;
	object->state++;
}

/* Its entrance (state 1): runs its step. */
void hat_goon_waiting_step(struct object *object)
{
	switch (object->action_step & 0x7Fu)
	{
	case HAT_GOON_WAITING_SHOW:
		hat_goon_waiting_show(object);
		return;
	case HAT_GOON_WAITING_FOR_SCROLL:
		hat_goon_waiting_for_scroll(object);
		return;
	case HAT_GOON_WAITING_STEP_FORWARD:
		hat_goon_waiting_step_forward(object);
		return;
	case HAT_GOON_WAITING_GOON_REACH_FLOOR_LEVEL:
		goon_reach_floor_level(object);
		return;
	case HAT_GOON_WAITING_GOON_ENTRANCE_END:
		goon_entrance_end(object);
		return;
	}
}

/* Shown at once when its start flags say so; unless they say otherwise, takes its entrance pose and hit
   box. */
void hat_goon_waiting_show(struct object *object)
{
	uint8_t start_flags = 0;

	start_flags = object->hat_goon_waiting.start_flags;
	if ((start_flags & 0x80u) != 0u)
		object->flags = OBJECT_SHOWN;
	if (start_flags & 1u)
	{
		object->action_step++;
		return;
	}
	vector_set_hit_box(object, hat_goon_entrance_box);
	object->animation = ANIMATION_RESTART | 0x22u;
	object->action_step++;
}

/* Waits until the scroll brings it left of its x; if hit meanwhile, steps forward at once. */
void hat_goon_waiting_for_scroll(struct object *object)
{
	if ((object->hat_goon_waiting.start_flags & 1u) == 0u)
		object->animation |= ANIMATION_RESTART;
	if (object->x < object->hat_goon_waiting.trigger_x)
		object->action_step++;
	if ((object->flags & OBJECT_WAS_HIT) != 0u)
	{
		object->animation = ANIMATION_RESTART | 0x20u;
		object->action_step = HAT_GOON_WAITING_STEP_FORWARD;
	}
}

/* At the animation's end takes the hit box of its body and walks right and up toward the floor. */
void hat_goon_waiting_step_forward(struct object *object)
{
	if ((object->animation_flags & ANIMATION_ENDED) == 0u)
		return;
	vector_set_hit_box(object, goon_entrance_body_box);
	object->animation = ANIMATION_RESTART | 0x11u;
	object->x_speed = 0x100;
	object->y_speed = -0x100;
	object->timer = 8u;
	object->action_step++;
}

/* A hidden goon with its priority, the way it will walk, the x the scroll must bring it in at and its
   two waits from goon_walk_in_starts. */
void goon_walk_in_set_up(struct object *object)
{
	const struct goon_walk_in_start *goon_walk_in_start = NULL;

	vector_object_setup(object, goon_walk_in_setup);
	object->flags = OBJECT_IN_AIR;
	object->enemy_class = ENEMY_CLASS_GOON;
	goon_walk_in_start = &goon_walk_in_starts[object->parameter];
	ram.priority_bits = goon_walk_in_start->flags & OBJECT_PRIORITY;
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | ram.priority_bits;
	object->retarget_time = goon_walk_in_start->flags & 0x80u;
	object->goon.trigger_x = goon_walk_in_start->trigger_x << 4;
	if (object->goon.trigger_x >= 0x100u)
		object->attributes |= OBJECT_FACES_LEFT;
	else
		object->attributes &= ~OBJECT_FACES_LEFT;
	object->goon.entrance_wait = goon_walk_in_start->wait;
	object->timer = goon_walk_in_start->floor_wait;
	object->parameter = 0u;
	object->state++;
}

/* Its entrance (state 1): runs its step. */
void goon_walk_in_step(struct object *object)
{
	switch (object->action_step & 0x7Fu)
	{
	case GOON_WALK_IN_WAIT_FOR_SCROLL:
		goon_walk_in_wait_for_scroll(object);
		return;
	case GOON_WALK_IN_GO:
		goon_walk_in_go(object);
		return;
	case GOON_REACH_FLOOR_LEVEL:
		goon_reach_floor_level(object);
		return;
	case GOON_ENTRANCE_END:
		goon_entrance_end(object);
		return;
	}
}

/* Step 0: shown once the scroll brings it left of its x. */
void goon_walk_in_wait_for_scroll(struct object *object)
{
	if (object->x < object->goon.trigger_x)
	{
		object->flags = OBJECT_SHOWN;
		object->action_step++;
	}
}

/* After its wait takes its nearest player and walks in at a slant, the way its start says. */
void goon_walk_in_go(struct object *object)
{
	uint8_t angle = 0;
	struct object *nearest_player = NULL;

	if (--object->goon.entrance_wait != 0u)
		return;
	nearest_player = vector_choose_nearest_player(object);
	vector_measure_target(object, nearest_player);
	if ((object->retarget_time & 0x80u) == 0u)
		angle = 0x20u;
	else
		angle = 0xE0u;
	vector_set_speed_by_direction(object, angle, 0x40u);
	object->action_step++;
}

/* An entrance's step: once over floor at height 0, takes its floor cell, priority and height and goes
   on. */
void goon_reach_floor_level(struct object *object)
{
	uint32_t no_floor = 0;
	uint8_t floor_value = 0;

	vector_floor_at_offset(object, 0u, &floor_value, &no_floor);
	if ((floor_value & 0x80u) == 0u && (floor_value & 0xFu) == 0u)
	{
		ram.cell_seen = floor_value;
		object->next_floor_cell = floor_value;
		ram.priority_bits = floor_value & OBJECT_PRIORITY;
		object->attributes = (object->attributes & ~OBJECT_PRIORITY) | ram.priority_bits;
		object->floor_z = (object->floor_z & 0xFF00u) | ((ram.cell_seen & 0xFu) << 3);
		object->action_step++;
	}
}

/* An entrance's last step: after its wait can be hit, stops and goes to choosing (state 2). */
void goon_entrance_end(struct object *object)
{
	if (--object->timer == 0u)
	{
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
		object->x_speed = 0;
		object->y_speed = 0;
		object->state++;
	}
}

/* A hidden goon with its wait, its wait on the floor, and the direction and speed it will come in by
   from delayed_goon_starts. */
void goon_delayed_set_up(struct object *object)
{
	const struct delayed_start *delayed_start = NULL;

	vector_goon_setup(object);
	object->state++;
	object->animation = ANIMATION_RESTART | 2u;
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_2;
	object->flags = OBJECT_IN_AIR;
	delayed_start = &delayed_goon_starts[object->parameter];
	object->goon_delayed.entrance_wait = delayed_start->wait;
	object->timer = delayed_start->floor_wait;
	object->goon_delayed.heading = ((delayed_start->direction << 8) | delayed_start->speed);
	object->parameter = 0u;
}

/* Its entrance (state 1): runs its step. */
void goon_delayed_step(struct object *object)
{
	switch (object->action_step & 0x7Fu)
	{
	case GOON_DELAYED_START:
		goon_delayed_start(object);
		return;
	case GOON_DELAYED_REACH_FLOOR_LEVEL:
		goon_reach_floor_level(object);
		return;
	case GOON_DELAYED_ENTRANCE_END:
		goon_entrance_end(object);
		return;
	}
}

/* Step 0: after its wait shown, moving by its direction and speed. */
void goon_delayed_start(struct object *object)
{
	uint16_t heading = 0;

	if (--object->goon_delayed.entrance_wait != 0u)
		return;
	object->flags = OBJECT_SHOWN;
	heading = object->goon_delayed.heading;
	vector_set_speed_by_direction(object, heading >> 8, heading);
	object->action_step++;
}

/* Sets up a shovel goon that still looks like the plain goon, hidden, with its entrance pose's wait and
   attributes from goon_entrances. */
void shovel_goon_step_out_set_up(struct object *object)
{
	shovel_goon_set_up(object);
	object->kind = KIND_GOON;
	object->animation = ANIMATION_RESTART | 0x22u;
	object->flags = OBJECT_IN_AIR;
	object->enemy_class++;
	object->shovel_goon.entrance_wait = goon_entrances[object->parameter].wait;
	object->attributes = goon_entrances[object->parameter].attributes;
	object->timer = 8u;
	object->parameter = 0u;
	object->state++;
}

/* Its entrance (state 1): runs its step. */
void shovel_goon_step_out_step(struct object *object)
{
	switch (object->action_step & 0x7Fu)
	{
	case SHOVEL_GOON_STEP_OUT_SHOW:
		shovel_goon_step_out_show(object);
		return;
	case SHOVEL_GOON_STEP_OUT_WALK:
		shovel_goon_step_out_walk(object);
		return;
	case GOON_REACH_FLOOR_LEVEL:
		goon_reach_floor_level(object);
		return;
	case SHOVEL_GOON_STEP_OUT_PAUSE:
		shovel_goon_step_out_pause(object);
		return;
	case SHOVEL_GOON_STEP_OUT_ARM:
		shovel_goon_step_out_arm(object);
		return;
	}
}

/* Step 0: takes its nearest player and is shown, its animation started again. */
void shovel_goon_step_out_show(struct object *object)
{
	vector_choose_nearest_player(object);
	object->flags = OBJECT_SHOWN;
	object->animation |= ANIMATION_RESTART;
	object->action_step++;
}

/* Step 1: after its wait walks right and up. */
void shovel_goon_step_out_walk(struct object *object)
{
	if (--object->shovel_goon.entrance_wait == 0u)
	{
		object->x_speed = 0x80;
		object->y_speed = -0x80;
		object->action_step++;
	}
}

/* Step 3: a wait of 4 frames once on the floor. */
void shovel_goon_step_out_pause(struct object *object)
{
	object->timer = 4u;
	object->action_step++;
}

/* After its wait takes up the shovel, can be hit, stops and goes on to its next state. */
void shovel_goon_step_out_arm(struct object *object)
{
	if (--object->timer == 0u)
	{
		object->kind = KIND_GOON_WITH_SHOVEL;
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
		object->x_speed = 0;
		object->y_speed = 0;
		object->state++;
	}
}

/* Its state 0: a goon with a hat in its entrance pose. */
void hat_goon_step_out_set_up(struct object *object)
{
	hat_goon_set_up(object);
	goon_take_entrance_pose(object);
}

/* Its state 0: a goon in its entrance pose. */
void goon_step_out_set_up(struct object *object)
{
	vector_goon_setup(object);
	goon_take_entrance_pose(object);
}

/* Shown with the wait and sprite attributes goon_entrances gives by its parameter, then goes on to its
   entrance. */
void goon_take_entrance_pose(struct object *object)
{
	object->flags = OBJECT_SHOWN;
	object->animation = ANIMATION_RESTART | 0x11u;
	object->goon.entrance_wait = goon_entrances[object->parameter].wait;
	object->attributes = goon_entrances[object->parameter].attributes;
	object->timer = 8u;
	object->state++;
}

/* Takes the priority and the height of the floor under it, where there is floor. */
void goon_follow_floor(struct object *object)
{
	uint32_t no_floor = 0;
	uint8_t floor_value = 0;

	vector_floor_at_offset(object, 0u, &floor_value, &no_floor);
	if ((floor_value & 0x80u) == 0u)
	{
		ram.cell_seen = floor_value;
		ram.priority_bits = floor_value & OBJECT_PRIORITY;
		object->attributes = (object->attributes & ~OBJECT_PRIORITY) | ram.priority_bits;
		object->floor_z = (object->floor_z & 0xFF00u) | ((ram.cell_seen & 0xFu) << 3);
	}
}

/* Its entrance (state 1): runs its step. */
void goon_step_out_step(struct object *object)
{
	switch (object->action_step & 0x7Fu)
	{
	case GOON_STEP_OUT_CHECK:
		goon_step_out_check(object);
		return;
	case GOON_STEP_OUT_POSE:
		goon_step_out_pose(object);
		return;
	case GOON_STEP_OUT_POSE_END:
		goon_step_out_pose_end(object);
		return;
	case GOON_STEP_OUT_WALK_UP_START:
		goon_walk_up_start(object);
		return;
	case GOON_STEP_OUT_REACH_FLOOR_LEVEL:
		goon_reach_floor_level(object);
		return;
	case GOON_STEP_OUT_ENTRANCE_END:
		goon_entrance_end(object);
		return;
	}
}

/* Step 0: with its spawn's bit 7 (the police car's doors) it strikes the pose, else it walks up at once. */
void goon_step_out_check(struct object *object)
{
	if ((object->parameter & 0x80u) == 0u)
	{
		object->action_step = GOON_STEP_OUT_WALK_UP_START;
		return;
	}
	object->action_step++;
}

/* After its wait, strikes its entrance pose. */
void goon_step_out_pose(struct object *object)
{
	if (--object->goon.entrance_wait == 0u)
	{
		object->animation = ANIMATION_RESTART | 0x31u;
		object->action_step++;
	}
}

/* At the end of the pose's animation, goes back to how it stood before. */
void goon_step_out_pose_end(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
	{
		object->goon.entrance_wait = 1u;
		object->animation = ANIMATION_RESTART | 0x11u;
		object->action_step++;
	}
}

/* After its wait walks up the screen. */
void goon_walk_up_start(struct object *object)
{
	if (--object->goon.entrance_wait == 0u)
	{
		object->parameter = 0u;
		object->y_speed = -0x100;
		object->action_step++;
	}
}

/* Its entrance (state 1): runs its step. */
void goon_walk_up_step(struct object *object)
{
	switch (object->action_step & 0x7Fu)
	{
	case GOON_WALK_UP_SHOW:
		goon_walk_up_show(object);
		return;
	case GOON_WALK_UP_START:
		goon_walk_up_start(object);
		return;
	case GOON_WALK_UP_REACH_FLOOR:
		goon_walk_up_reach_floor(object);
		return;
	case GOON_ENTRANCE_END:
		goon_entrance_end(object);
		return;
	}
}

/* Step 0: shown, behind the layers' front (priority 10). */
void goon_walk_up_show(struct object *object)
{
	object->flags = OBJECT_SHOWN;
	object->attributes = OBJECT_PRIORITY_1;
	object->action_step++;
}

/* Step 2: once over floor, takes its floor cell, priority and height and goes on. */
void goon_walk_up_reach_floor(struct object *object)
{
	uint32_t no_floor = 0;
	uint8_t floor_value = 0;

	vector_floor_at_offset(object, 0u, &floor_value, &no_floor);
	if ((floor_value & 0x80u) == 0u)
	{
		ram.cell_seen = floor_value;
		object->next_floor_cell = floor_value;
		ram.priority_bits = floor_value & OBJECT_PRIORITY;
		object->attributes = (object->attributes & ~OBJECT_PRIORITY) | ram.priority_bits;
		object->floor_z = (object->floor_z & 0xFF00u) | ((ram.cell_seen & 0xFu) << 3);
		object->action_step++;
	}
}

/* Its state 0: a striker goon entering from the side. */
void goon_striker_from_side_set_up(struct object *object)
{
	goon_striker_set_up(object);
	goon_from_side_place(object);
}

/* Its state 0: a goon entering from the side. */
void goon_from_side_set_up(struct object *object)
{
	vector_goon_setup(object);
	goon_from_side_place(object);
}

/* Shown with the attributes and the wait on the floor goon_side_entries gives, 1 health with its spawn's
   bit 7, facing its nearest player; then its entrance. */
void goon_from_side_place(struct object *object)
{
	const struct goon_side_entry *goon_side_entry = NULL;

	object->flags = OBJECT_SHOWN;
	object->floor_z = 0;
	goon_side_entry = &goon_side_entries[object->parameter];
	object->attributes = (object->attributes & ~(OBJECT_FACES_LEFT | OBJECT_PRIORITY)) | goon_side_entry->attributes;
	object->timer = goon_side_entry->floor_wait;
	if ((object->parameter & 0x80u) != 0u)
		object->vitality = 1u;
	vector_choose_nearest_player(object);
	object->parameter = 0u;
	object->state++;
}

/* Its entrance (state 1): runs its step. */
void goon_from_side_step(struct object *object)
{
	switch (object->action_step & 0x7Fu)
	{
	case GOON_FROM_SIDE_WALK:
		goon_from_side_walk(object);
		return;
	case GOON_REACH_FLOOR:
		goon_reach_floor(object);
		return;
	case GOON_WAIT_ON_FLOOR:
		goon_wait_on_floor(object);
		return;
	}
}

/* Starts walking right. */
void goon_from_side_walk(struct object *object)
{
	vector_choose_nearest_player(object);
	object->x_speed = 0x100;
	object->animation = ANIMATION_RESTART | 1u;
	object->action_step++;
}

/* Its state 0: a hidden goon, not counted among the stage's enemies yet, with the x the scroll must
   bring it in at and its wait on the floor from goon_run_in_starts; 1 health when its parameter's bit 0
   is clear. */
void goon_run_in_set_up(struct object *object)
{
	const struct goon_run_in_start *goon_run_in_start = NULL;

	vector_goon_setup(object);
	object->flags = OBJECT_HIDDEN;
	object->floor_z = 0;
	if ((object->parameter & 1u) == 0u)
		object->vitality = 1u;
	goon_run_in_start = &goon_run_in_starts[object->parameter];
	object->goon.trigger_x = goon_run_in_start->trigger_x << 4;
	object->timer = goon_run_in_start->floor_wait;
	object->attributes = (object->attributes & ~(OBJECT_FACES_LEFT | OBJECT_PRIORITY)) | OBJECT_PRIORITY_2;
	object->enemy_class = -1;
	object->entrance_pending = 0xFFu;
	object->parameter = 0u;
	object->state++;
}

/* Its entrance (state 1): runs its step. */
void goon_run_in_step(struct object *object)
{
	switch (object->action_step & 0x7Fu)
	{
	case GOON_RUN_IN_GO:
		goon_run_in_go(object);
		return;
	case GOON_REACH_FLOOR:
		goon_reach_floor(object);
		return;
	case GOON_WAIT_ON_FLOOR:
		goon_wait_on_floor(object);
		return;
	}
}

/* Once the scroll brings it left of its x, it is counted among the enemies, shown and starts running
   right. */
void goon_run_in_go(struct object *object)
{
	if (object->goon.trigger_x <= object->x)
		return;
	object->enemy_class = ENEMY_CLASS_GOON;
	object->entrance_pending = 0u;
	object->flags = OBJECT_SHOWN;
	vector_choose_nearest_player(object);
	object->x_speed = 0x200;
	object->animation = ANIMATION_RESTART | 2u;
	object->action_step++;
}

/* An entrance's step: once over floor, can be hit, behind the layers' front (priority 10), and goes on. */
void goon_reach_floor(struct object *object)
{
	uint32_t no_floor = 0;
	uint8_t floor_value = 0;

	vector_floor_at_offset(object, 0u, &floor_value, &no_floor);
	if ((floor_value & 0x80u) == 0u)
	{
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
		object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_1;
		object->action_step++;
	}
}

/* An entrance's last step: stops after its wait on the floor and goes to choosing. */
void goon_wait_on_floor(struct object *object)
{
	if (--object->timer == 0u)
	{
		object->x_speed = 0;
		object->state++;
	}
}

/* A hidden goon with a hat, with the x the scroll must bring it in at and its wait from
   hat_goon_jump_in_starts. */
void hat_goon_jump_in_set_up(struct object *object)
{
	const struct hat_goon_jump_in_start *hat_goon_jump_in_start = NULL;

	hat_goon_set_up(object);
	object->animation = ANIMATION_RESTART | 0x22u;
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_2;
	object->flags = OBJECT_IN_AIR;
	object->entrance_pending++;
	object->enemy_class++;
	hat_goon_jump_in_start = &hat_goon_jump_in_starts[object->parameter];
	object->hat_goon.trigger_x = hat_goon_jump_in_start->trigger_x;
	object->hat_goon.entrance_wait = hat_goon_jump_in_start->wait;
	object->parameter = 0u;
	object->state++;
}

/* Its entrance (state 1): runs its step. */
void hat_goon_jump_in_step(struct object *object)
{
	switch (object->action_step & 0x7Fu)
	{
	case GOON_WAIT_FOR_SCROLL:
		goon_wait_for_scroll(object);
		return;
	case HAT_GOON_JUMP_IN_SHOW:
		hat_goon_jump_in_show(object);
		return;
	case HAT_GOON_JUMP_IN_LEAP:
		hat_goon_jump_in_leap(object);
		return;
	case HAT_GOON_JUMP_IN_FLY:
		hat_goon_jump_in_fly(object);
		return;
	case HAT_GOON_JUMP_IN_GOON_STOP_AND_FALL:
		goon_stop_and_fall(object);
		return;
	case HAT_GOON_JUMP_IN_GOON_FALL_TO_FLOOR:
		goon_fall_to_floor(object);
		return;
	}
}

/* An entrance's step: waits until the scroll brings it left of its x. */
void goon_wait_for_scroll(struct object *object)
{
	if (object->x < object->goon.trigger_x)
		object->action_step++;
}

/* After its wait it is shown. */
void hat_goon_jump_in_show(struct object *object)
{
	if (--object->hat_goon.entrance_wait == 0u)
	{
		object->entrance_pending = 0u;
		object->animation = ANIMATION_RESTART | 0x22u;
		object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
		object->action_step++;
	}
}

/* At the animation's end leaps high toward its nearest player. */
void hat_goon_jump_in_leap(struct object *object)
{
	struct object *nearest_player = NULL;

	if ((object->animation_flags & ANIMATION_ENDED) == 0u)
		return;
	object->z_speed = 0x900;
	object->animation = ANIMATION_RESTART | 4u;
	nearest_player = vector_choose_nearest_player(object);
	vector_measure_target(object, nearest_player);
	object->action_step++;
}

/* Step 3: flies up the screen until it is over floor lower than itself, then takes that floor's height
   and priority. */
void hat_goon_jump_in_fly(struct object *object)
{
	uint32_t no_floor = 0;
	uint8_t floor_value = 0, z = 0;

	object->y_speed = -0x200;
	vector_floor_ahead(object, &floor_value, &no_floor);
	ram.priority_bits = floor_value;
	if ((floor_value & 0x80u) != 0u)
	{
		goon_fall_to_floor(object);
		return;
	}
	z = (ram.priority_bits & 0xFu) << 3;
	if ((uint16_t)object->z <= z)
	{
		goon_stop_and_fall(object);
		return;
	}
	object->floor_z = (object->floor_z & 0xFF00u) | z;
	ram.priority_bits &= OBJECT_PRIORITY;
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | ram.priority_bits;
	object->action_step++;
}

/* Stops moving up or down the screen and falls (goon_fall_to_floor). */
void goon_stop_and_fall(struct object *object)
{
	object->y_speed = 0;
	goon_fall_to_floor(object);
}

/* Falls with gravity; landing, stops, can be hit and goes to choosing. */
void goon_fall_to_floor(struct object *object)
{
	if (vector_apply_gravity(object))
	{
		object->x_speed = 0;
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
		object->state++;
	}
}

/* Its state 0: a goon with the floor's height under it and the x the scroll must bring it in at from
   goon_drop_xs. */
void goon_drop_set_up(struct object *object)
{
	uint32_t no_floor = 0;
	uint8_t floor_value = 0;

	vector_goon_setup(object);
	vector_floor_at_offset(object, 0u, &floor_value, &no_floor);
	object->floor_z = (floor_value & 0xFu) << 3;
	object->flags = OBJECT_SHOWN;
	object->enemy_class++;
	object->goon.trigger_x = goon_drop_xs[object->parameter];
	object->parameter = 0u;
	object->state++;
}

/* Its entrance (state 1): runs its step. */
void goon_drop_step(struct object *object)
{
	switch (object->action_step & 0x7Fu)
	{
	case GOON_WAIT_FOR_SCROLL:
		goon_wait_for_scroll(object);
		return;
	case GOON_DROP_SHOW:
		goon_drop_show(object);
		return;
	case GOON_DROP_STOP_AND_FALL:
		goon_stop_and_fall(object);
		return;
	case GOON_DROP_FALL_TO_FLOOR:
		goon_fall_to_floor(object);
		return;
	}
}

/* Step 1: shown, facing its nearest player, then falls. */
void goon_drop_show(struct object *object)
{
	struct object *nearest_player = NULL;

	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_IN_AIR;
	nearest_player = vector_choose_nearest_player(object);
	vector_measure_target(object, nearest_player);
	object->action_step++;
}

/* A goon with an umbrella at the x umbrella_goon_xs gives, with the floor's height and priority under
   it. */
void umbrella_goon_float_down_set_up(struct object *object)
{
	uint32_t no_floor = 0;
	uint8_t floor_value = 0;

	umbrella_goon_set_up(object);
	object->animation = ANIMATION_RESTART | 0x21u;
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_IN_AIR;
	object->enemy_class = ENEMY_CLASS_GOON;
	object->x = umbrella_goon_xs[object->parameter];
	vector_floor_at_offset(object, 0u, &floor_value, &no_floor);
	ram.priority_bits = floor_value & OBJECT_PRIORITY;
	object->floor_z = (floor_value & 0xFu) << 3;
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | ram.priority_bits;
	object->timer = 1u;
	object->parameter = 0u;
	object->state++;
}

/* Its entrance (state 1): runs its step. */
void umbrella_goon_float_down_step(struct object *object)
{
	switch (object->action_step & 0x7Fu)
	{
	case UMBRELLA_GOON_FLOAT_DOWN_FACE:
		umbrella_goon_float_down_face(object);
		return;
	case UMBRELLA_GOON_FLOAT_DOWN_FALL:
		umbrella_goon_float_down_fall(object);
		return;
	case UMBRELLA_GOON_FLOAT_DOWN_LAND:
		umbrella_goon_float_down_land(object);
		return;
	}
}

/* Step 0: after a frame faces its nearest player. */
void umbrella_goon_float_down_face(struct object *object)
{
	struct object *nearest_player = NULL;

	if (--object->timer != 0u)
		return;
	object->action_step++;
	nearest_player = vector_choose_nearest_player(object);
	vector_measure_target(object, nearest_player);
	vector_face_direction(object);
}

/* Floats down under a sixth of the gravity; on landing plays its next animation. */
void umbrella_goon_float_down_fall(struct object *object)
{
	object->z_speed -= 0x10u;
	if (vector_check_landing(object))
	{
		object->animation = ANIMATION_RESTART | 0x22u;
		object->action_step++;
	}
}

/* Step 2: goes to choosing. */
void umbrella_goon_float_down_land(struct object *object)
{
	object->state++;
}

/* Sets up a goon that throws bombs, with its behaviour, its nearest player and the distances to it. */
void bomb_goon_set_up(struct object *object)
{
	struct object *nearest_player = NULL;

	vector_object_setup(object, bomb_goon_setup);
	object->attributes |= OBJECT_FACES_LEFT;
	object->enemy_class = ENEMY_CLASS_GOON;
	nearest_player = vector_choose_nearest_player(object);
	vector_measure_target(object, nearest_player);
	object->behaviour = data_place(bomb_goon_set_up_enemy_behaviour);
	object->retarget_time = 0x10u;
}

/* Its state 0: set up, weakened when its spawn says so, straight to choosing. */
void bomb_goon_start(struct object *object)
{
	bomb_goon_set_up(object);
	if (object->parameter != 0u)
		object->vitality = 1u;
	object->parameter = 0u;
	object->state = ENEMY_THINK;
}

/* Sets up a goon with a hat, which throws it from afar. */
void hat_goon_set_up(struct object *object)
{
	struct object *nearest_player = NULL;

	vector_object_setup(object, hat_goon_setup);
	object->attributes |= OBJECT_FACES_LEFT;
	object->enemy_class = ENEMY_CLASS_GOON;
	nearest_player = vector_choose_nearest_player(object);
	vector_measure_target(object, nearest_player);
	object->behaviour = data_place(hat_goon_set_up_enemy_behaviour);
	object->retarget_time = 0x10u;
}

/* Its state 0: set up, weakened when its spawn says so, straight to choosing. */
void hat_goon_start(struct object *object)
{
	hat_goon_set_up(object);
	if (object->parameter != 0u)
		object->vitality = 1u;
	object->parameter = 0u;
	object->state = ENEMY_THINK;
}

/* Sets the sprite attributes of the goons with an umbrella or a shovel: bit 7 and 6 in the low nibble,
   its priority and facing kept. */
void goon_set_armed_attributes(struct object *object)
{
	object->attributes = (object->attributes & (OBJECT_FACES_LEFT | OBJECT_PRIORITY)) | OBJECT_OWN_COLOUR | 6u;
}

/* Sets up a goon with an umbrella, with its behaviour and its nearest player. */
void umbrella_goon_set_up(struct object *object)
{
	struct object *nearest_player = NULL;

	vector_object_setup(object, umbrella_goon_setup);
	goon_set_armed_attributes(object);
	object->attributes |= OBJECT_FACES_LEFT;
	object->enemy_class = ENEMY_CLASS_GOON;
	nearest_player = vector_choose_nearest_player(object);
	vector_measure_target(object, nearest_player);
	object->behaviour = data_place(umbrella_goon_set_up_enemy_behaviour);
	object->retarget_time = 0x10u;
}

/* Its state 0: set up, weakened when its spawn says so, straight to choosing. */
void umbrella_goon_start(struct object *object)
{
	umbrella_goon_set_up(object);
	if (object->parameter != 0u)
		object->vitality = 1u;
	object->parameter = 0u;
	object->state = ENEMY_THINK;
}

/* Sets up a goon with a shovel, with its behaviour and its nearest player. */
void shovel_goon_set_up(struct object *object)
{
	struct object *nearest_player = NULL;

	vector_object_setup(object, shovel_goon_setup);
	goon_set_armed_attributes(object);
	object->attributes |= OBJECT_FACES_LEFT;
	object->enemy_class = ENEMY_CLASS_GOON;
	nearest_player = vector_choose_nearest_player(object);
	vector_measure_target(object, nearest_player);
	object->behaviour = data_place(shovel_goon_set_up_enemy_behaviour);
	object->retarget_time = 0x10u;
}

/* Its state 0: set up, weakened when its spawn says so, straight to choosing. */
void shovel_goon_start(struct object *object)
{
	shovel_goon_set_up(object);
	if (object->parameter != 0u)
		object->vitality = 1u;
	object->parameter = 0u;
	object->state = ENEMY_THINK;
}

/* A goon with 1 health that runs in toward the middle for the frames its spawn gives. */
void goon_bomb_run_in_set_up(struct object *object)
{
	vector_goon_setup(object);
	object->vitality = 1u;
	object->animation = ANIMATION_RESTART | 0x33u;
	object->timer = object->parameter;
	object->retarget_time = 0x10u;
	object->parameter = 0u;
	object->state++;
	object->x_speed = 0x200;
	if (object->x >= 0xE0u)
		object->x_speed = -object->x_speed;
	face_movement(object);
}

/* Its entrance (state 1): runs its step. */
void goon_bomb_run_in_step(struct object *object)
{
	switch (object->action_step & 0x7Fu)
	{
	case GOON_BOMB_RUN_IN_STOP:
		goon_bomb_run_in_stop(object);
		return;
	case GOON_BOMB_RUN_IN_THROW:
		goon_bomb_run_in_throw(object);
		return;
	case GOON_BOMB_RUN_IN_END:
		goon_bomb_run_in_end(object);
		return;
	}
}

/* Once the goon's run time is up, it stops, turns to face its nearest player and goes to its next step. */
void goon_bomb_run_in_stop(struct object *object)
{
	struct object *nearest_player = NULL;

	if (--object->timer != 0u)
		return;
	object->x_speed = 0;
	object->animation = ANIMATION_RESTART | 0x29u;
	object->action_step++;
	nearest_player = vector_choose_nearest_player(object);
	vector_measure_target(object, nearest_player);
	face_target(object);
}

/* Step 1: at the animation's event throws a bomb. */
void goon_bomb_run_in_throw(struct object *object)
{
	uint32_t child_placed = 0;
	struct object *ignored16 = NULL;

	if ((object->animation_flags & ANIMATION_MARK) == 0u)
		return;
	spawn_list_2_child(object, goon_bomb_run_in_throw_child, &ignored16, &child_placed);
	object->action_step++;
}

/* Step 2: at the animation's end goes to choosing. */
void goon_bomb_run_in_end(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
		object->state++;
}

/* Its state 0: a striker goon at its place, running in. */
void goon_striker_jump_in_set_up(struct object *object)
{
	goon_jump_in_place(object);
	goon_striker_set_up(object);
	goon_jump_in_run(object);
}

/* Puts it at the x goon_jump_in_xs gives (by its parameter), with 1 health when its bit 7 is set. */
void goon_jump_in_place(struct object *object)
{
	object->x = goon_jump_in_xs[object->parameter & 0x7Fu];
	if ((object->parameter & 0x80u) != 0u)
		object->vitality = 1u;
	object->parameter = 0u;
}

/* Its state 0: a goon at its place, running in. */
void goon_jump_in_set_up(struct object *object)
{
	goon_jump_in_place(object);
	vector_goon_setup(object);
	goon_jump_in_run(object);
}

/* The goon is shown running toward the middle at 2 pixels a frame, riding the cemetery's scrolling
   ground, and goes on to its entrance. */
void goon_jump_in_run(struct object *object)
{
	object->flags = OBJECT_SHOWN;
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_2;
	object->animation = ANIMATION_RESTART | 0x10u;
	object->x_speed = 0x200;
	if (object->x >= 0xE0u)
		object->x_speed = -object->x_speed;
	object->state++;
	face_movement(object);
	object->z_speed = ram.cemetery_scroll_speed;
}

/* Its entrance (state 1): runs its step. */
void goon_jump_in_step(struct object *object)
{
	switch (object->action_step & 0x7Fu)
	{
	case GOON_JUMP_IN_LEAP:
		goon_jump_in_leap(object);
		return;
	case GOON_JUMP_IN_LAND:
		goon_jump_in_land(object);
		return;
	}
}

/* First step of the goon's entrance: it rides the ground until there is floor in front of it, then leaps
   up onto it. */
void goon_jump_in_leap(struct object *object)
{
	uint32_t no_floor = 0;
	uint8_t floor_value = 0;

	vector_floor_ahead_x(object, &floor_value, &no_floor);
	object->floor_cell = floor_value;
	if ((floor_value & 0x80u) != 0u)
	{
		object->z_speed = ram.cemetery_scroll_speed;
		return;
	}
	object->floor_z = (object->floor_z & 0xFF00u) | ((floor_value & 0xFu) << 3);
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_1;
	object->z_speed = 0x400;
	object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
	object->animation = ANIMATION_RESTART | 4u;
	object->action_step++;
}

/* Step 1: falls with gravity; landing, can be hit, takes its nearest player and goes to choosing. */
void goon_jump_in_land(struct object *object)
{
	if (vector_apply_gravity(object) == 0u)
		return;
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	vector_choose_nearest_player(object);
	object->state = ENEMY_THINK;
}

/* Sets up a goon that comes from below: at its x from goon_from_below_xs, 128 pixels under the floor,
   with its entrance hit box, riding the cemetery's ground. */
void goon_from_below_set_up(struct object *object)
{
	object->x = goon_from_below_xs[object->parameter];
	object->parameter = 0u;
	object->z = -0x80;
	vector_goon_setup(object);
	vector_set_hit_box(object, goon_from_below_entrance_box);
	object->attributes = OBJECT_PRIORITY_2;
	object->animation = ANIMATION_RESTART | 6u;
	object->floor_z = 0;
	if (object->x >= 0xE0u)
		object->attributes |= OBJECT_FACES_LEFT;
	object->z_speed = ram.cemetery_scroll_speed;
	object->state++;
}

/* Its entrance (state 1): runs its step. */
void goon_from_below_step(struct object *object)
{
	switch (object->action_step & 0x7Fu)
	{
	case GOON_FROM_BELOW_LEAP:
		goon_from_below_leap(object);
		return;
	case GOON_FROM_BELOW_LAND:
		goon_from_below_land(object);
		return;
	}
}

/* Rides the ground until the goon is up through the floor, then it leaps out forwards. */
void goon_from_below_leap(struct object *object)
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

/* Step 1: falls with gravity; landing, can be hit with its body's hit box, takes its nearest player and
   goes to choosing. */
void goon_from_below_land(struct object *object)
{
	if (vector_apply_gravity(object) == 0u)
		return;
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	vector_set_hit_box(object, goon_from_below_body_box);
	vector_choose_nearest_player(object);
	object->state = ENEMY_THINK;
}

/* Sets up an umbrella goon at its x from cemetery_umbrella_goon_xs, facing its target; a parameter with
   the top bit set gives it only 1 point of vitality. */
void cemetery_umbrella_goon_set_up(struct object *object)
{
	struct object *target = NULL;

	object->x = cemetery_umbrella_goon_xs[object->parameter & 0x7Fu];
	umbrella_goon_set_up(object);
	object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
	object->floor_z = 0;
	object->animation = ANIMATION_RESTART | 0x21u;
	object->timer = 1u;
	if ((object->parameter & 0x80u) != 0u)
		object->vitality = 1u;
	object->parameter = 0u;
	object->state++;
	target = OBJECT(object->target);
	vector_measure_target(object, target);
	vector_face_direction(object);
}

/* The umbrella goon's entrance: it floats down under a gentle fall; on landing it can be hit and goes on
   to choosing what to do. */
void cemetery_umbrella_goon_float_down(struct object *object)
{
	object->z_speed -= 0x10u;
	if (vector_check_landing(object))
	{
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
		object->animation = ANIMATION_RESTART | 0x22u;
		object->state++;
	}
}
