/**
 *    Name:        enemies/goons.c
 *    Description: the goons: their set-ups and their entrances by type
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* A goon of kind B6 that throws bombs (type 3B; stages 2, 3 and 4): set up, then the enemies' states. */
uint32_t bomb_goon(struct object *object, uint8_t state)
{
	uint8_t state_2 = 0;
	uint16_t ignored16 = 0;
	uint32_t ignored = 0, left_caller = 0;

	state_2 = (uint8_t)state;
	switch ((int8_t)(uint8_t)((uint32_t)state_2 << 1))
	{
	case 0:
		bomb_goon_start(object);
		break;
	case 4:
		vector_enemy_think(object);
		break;
	case 6:
		vector_enemy_act(object, &ignored16, &ignored);
		break;
	case 8:
		vector_enemy_react(object, &ignored16, &ignored);
		break;
	case 10:
		vector_enemy_climb(object);
		break;
	}
	vector_enemy_take_special_hit(object, &ignored16, &left_caller);
	vector_remove_past_right_edge(object, ignored16);
	return left_caller;
}

/* A goon that runs in, throws one bomb and then fights (type 2E; stage 3's forest). */
uint32_t goon_bomb_run_in(struct object *object, uint8_t state)
{
	uint8_t state_2 = 0;
	uint16_t ignored16 = 0;
	uint32_t ignored = 0, left_caller = 0;

	state_2 = (uint8_t)state;
	switch ((int8_t)(uint8_t)((uint32_t)state_2 << 1))
	{
	case 0:
		goon_bomb_run_in_set_up(object);
		break;
	case 2:
		goon_bomb_run_in_step(object);
		break;
	case 4:
		vector_enemy_think(object);
		break;
	case 6:
		vector_enemy_act(object, &ignored16, &ignored);
		break;
	case 8:
		vector_enemy_react(object, &ignored16, &ignored);
		break;
	case 10:
		vector_enemy_climb(object);
		break;
	}
	vector_enemy_take_special_hit(object, &ignored16, &left_caller);
	vector_remove_past_right_edge(object, ignored16);
	return left_caller;
}

/* A goon whose behaviour (029808) grabs at close range most of the time (type 03; stages 1-3 and 5). */
uint32_t goon_close_grabber(struct object *object, uint8_t state)
{
	uint8_t state_2 = 0;
	uint16_t ignored16 = 0;
	uint32_t ignored = 0, left_caller = 0;

	state_2 = (uint8_t)state;
	switch ((int8_t)(uint8_t)((uint32_t)state_2 << 1))
	{
	case 0:
		goon_close_grabber_start(object);
		break;
	case 4:
		vector_enemy_think(object);
		break;
	case 6:
		vector_enemy_act(object, &ignored16, &ignored);
		break;
	case 8:
		vector_enemy_react(object, &ignored16, &ignored);
		break;
	case 10:
		vector_enemy_climb(object);
		break;
	}
	vector_enemy_take_special_hit(object, &ignored16, &left_caller);
	vector_remove_past_right_edge(object, ignored16);
	return left_caller;
}

/* A goon whose behaviour (029860) never grabs: strikes close, jumps or walks up to strike from afar
   (type 0C; most stages, and bank 15's timed lists). */
uint32_t goon_striker(struct object *object, uint8_t state)
{
	uint8_t state_2 = 0;
	uint16_t ignored16 = 0;
	uint32_t ignored = 0, left_caller = 0;

	state_2 = (uint8_t)state;
	switch ((int8_t)(uint8_t)((uint32_t)state_2 << 1))
	{
	case 0:
		goon_striker_start(object);
		break;
	case 4:
		vector_enemy_think(object);
		break;
	case 6:
		vector_enemy_act(object, &ignored16, &ignored);
		break;
	case 8:
		vector_enemy_react(object, &ignored16, &ignored);
		break;
	case 10:
		vector_enemy_climb(object);
		break;
	}
	vector_enemy_take_special_hit(object, &ignored16, &left_caller);
	vector_remove_past_right_edge(object, ignored16);
	return left_caller;
}

/* A plain goon with its own hit reaction (type 1C), which only bank 15's timed spawn lists put in. */
uint32_t goon_from_timed_list(struct object *object, uint8_t state)
{
	uint8_t state_2 = 0;
	uint16_t ignored16 = 0;
	uint32_t ignored = 0, left_caller = 0;

	state_2 = (uint8_t)state;
	switch ((int8_t)(uint8_t)((uint32_t)state_2 << 1))
	{
	case 0:
		vector_goon_start(object);
		break;
	case 4:
		vector_enemy_think(object);
		break;
	case 6:
		vector_enemy_act(object, &ignored16, &ignored);
		break;
	case 8:
		enemy_react_with_walls(object);
		break;
	case 10:
		vector_enemy_climb(object);
		break;
	}
	left_caller = enemy_take_special_hit_or_fall(object);
	vector_remove_past_right_edge(object, ignored16);
	return left_caller;
}

/* A goon that comes down hanging from a balloon (type 2B; stage 2, and bank 15's timed lists): set up,
   comes down, then fights. */
uint32_t goon_descent(struct object *object, uint8_t state)
{
	uint8_t state_2 = 0;
	uint16_t ignored16 = 0;
	uint32_t ignored = 0, left_caller = 0;

	state_2 = (uint8_t)state;
	switch ((int8_t)(uint8_t)((uint32_t)state_2 << 1))
	{
	case 0:
		goon_descent_set_up(object);
		break;
	case 2:
		goon_descent_step(object);
		break;
	case 4:
		vector_enemy_think(object);
		break;
	case 6:
		vector_enemy_act(object, &ignored16, &ignored);
		break;
	case 8:
		vector_enemy_react(object, &ignored16, &ignored);
		break;
	case 10:
		vector_enemy_climb(object);
		break;
	}
	vector_enemy_take_special_hit(object, &ignored16, &left_caller);
	vector_remove_past_right_edge(object, ignored16);
	return left_caller;
}

/* A goon that runs in toward its target for the frames its spawn gives (type 25), then fights. */
uint32_t goon_rush_in(struct object *object, uint8_t state)
{
	uint8_t state_2 = 0;
	uint16_t ignored16 = 0;
	uint32_t ignored = 0, left_caller = 0;

	state_2 = (uint8_t)state;
	switch ((int8_t)(uint8_t)((uint32_t)state_2 << 1))
	{
	case 0:
		goon_rush_in_set_up(object);
		break;
	case 2:
		goon_rush_in_step(object);
		break;
	case 4:
		vector_enemy_think(object);
		break;
	case 6:
		vector_enemy_act(object, &ignored16, &ignored);
		break;
	case 8:
		vector_enemy_react(object, &ignored16, &ignored);
		break;
	case 10:
		vector_enemy_climb(object);
		break;
	}
	vector_enemy_take_special_hit(object, &ignored16, &left_caller);
	vector_remove_past_right_edge(object, ignored16);
	return left_caller;
}

/* A goon that comes from the back of the stage down to the floor (type 26). */
uint32_t goon_from_back(struct object *object, uint8_t state)
{
	uint8_t state_2 = 0;
	uint16_t ignored16 = 0;
	uint32_t ignored = 0, left_caller = 0;

	state_2 = (uint8_t)state;
	switch ((int8_t)(uint8_t)((uint32_t)state_2 << 1))
	{
	case 0:
		goon_from_back_set_up(object);
		break;
	case 2:
		goon_from_back_step(object);
		break;
	case 4:
		vector_enemy_think(object);
		break;
	case 6:
		vector_enemy_act(object, &ignored16, &ignored);
		break;
	case 8:
		vector_enemy_react(object, &ignored16, &ignored);
		break;
	case 10:
		vector_enemy_climb(object);
		break;
	}
	vector_enemy_take_special_hit(object, &ignored16, &left_caller);
	vector_remove_past_right_edge(object, ignored16);
	return left_caller;
}

/* A goon with a hat that strikes its entrance pose and walks up onto the floor (type 3C). */
uint32_t hat_goon_step_out(struct object *object, uint8_t state)
{
	uint8_t state_2 = 0;
	uint16_t ignored16 = 0;
	uint32_t ignored = 0, left_caller = 0;

	state_2 = (uint8_t)state;
	switch ((int8_t)(uint8_t)((uint32_t)state_2 << 1))
	{
	case 0:
		hat_goon_step_out_set_up(object);
		break;
	case 2:
		goon_step_out_step(object);
		break;
	case 4:
		vector_enemy_think(object);
		break;
	case 6:
		vector_enemy_act(object, &ignored16, &ignored);
		break;
	case 8:
		vector_enemy_react(object, &ignored16, &ignored);
		break;
	case 10:
		vector_enemy_climb(object);
		break;
	}
	vector_enemy_take_special_hit(object, &ignored16, &left_caller);
	vector_remove_past_right_edge(object, ignored16);
	return left_caller;
}

/* A goon that runs in from a side of the cemetery's moving ground and jumps up (type F3; stage 3's
   cemetery). */
uint32_t goon_jump_in(struct object *object, uint8_t state)
{
	uint8_t state_2 = 0;
	uint16_t ignored16 = 0;
	uint32_t ignored = 0, left_caller = 0;

	state_2 = (uint8_t)state;
	switch ((int8_t)(uint8_t)((uint32_t)state_2 << 1))
	{
	case 0:
		goon_jump_in_set_up(object);
		break;
	case 2:
		goon_jump_in_step(object);
		break;
	case 4:
		vector_enemy_think(object);
		break;
	case 6:
		vector_enemy_act(object, &ignored16, &ignored);
		break;
	case 8:
		enemy_react_with_pits(object);
		break;
	case 10:
		vector_enemy_climb(object);
		break;
	}
	vector_enemy_take_special_hit(object, &ignored16, &left_caller);
	vector_remove_past_right_edge(object, ignored16);
	return left_caller;
}

/* A goon that comes up from below the cemetery's floor and jumps out (type F1; stage 3's cemetery). */
uint32_t goon_from_below(struct object *object, uint8_t state)
{
	uint8_t state_2 = 0;
	uint16_t ignored16 = 0;
	uint32_t ignored = 0, left_caller = 0;

	state_2 = (uint8_t)state;
	switch ((int8_t)(uint8_t)((uint32_t)state_2 << 1))
	{
	case 0:
		goon_from_below_set_up(object);
		break;
	case 2:
		goon_from_below_step(object);
		break;
	case 4:
		vector_enemy_think(object);
		break;
	case 6:
		vector_enemy_act(object, &ignored16, &ignored);
		break;
	case 8:
		enemy_react_with_pits(object);
		break;
	case 10:
		vector_enemy_climb(object);
		break;
	}
	vector_enemy_take_special_hit(object, &ignored16, &left_caller);
	vector_remove_past_right_edge(object, ignored16);
	return left_caller;
}

/* A striker goon (no grabs) that runs in from a side of the cemetery's moving ground and jumps up (type
   EE). */
uint32_t goon_striker_jump_in(struct object *object, uint8_t state)
{
	uint8_t state_2 = 0;
	uint16_t ignored16 = 0;
	uint32_t ignored = 0, left_caller = 0;

	state_2 = (uint8_t)state;
	switch ((int8_t)(uint8_t)((uint32_t)state_2 << 1))
	{
	case 0:
		goon_striker_jump_in_set_up(object);
		break;
	case 2:
		goon_jump_in_step(object);
		break;
	case 4:
		vector_enemy_think(object);
		break;
	case 6:
		vector_enemy_act(object, &ignored16, &ignored);
		break;
	case 8:
		enemy_react_with_pits(object);
		break;
	case 10:
		vector_enemy_climb(object);
		break;
	}
	vector_enemy_take_special_hit(object, &ignored16, &left_caller);
	vector_remove_past_right_edge(object, ignored16);
	return left_caller;
}

/* A goon that walks up onto the floor (type 39). */
uint32_t goon_walk_up(struct object *object, uint8_t state)
{
	uint8_t state_2 = 0;
	uint16_t ignored16 = 0;
	uint32_t ignored = 0, left_caller = 0;

	state_2 = (uint8_t)state;
	switch ((int8_t)(uint8_t)((uint32_t)state_2 << 1))
	{
	case 0:
		goon_step_out_set_up(object);
		break;
	case 2:
		goon_walk_up_step(object);
		break;
	case 4:
		vector_enemy_think(object);
		break;
	case 6:
		vector_enemy_act(object, &ignored16, &ignored);
		break;
	case 8:
		vector_enemy_react(object, &ignored16, &ignored);
		break;
	case 10:
		vector_enemy_climb(object);
		break;
	}
	vector_enemy_take_special_hit(object, &ignored16, &left_caller);
	vector_remove_past_right_edge(object, ignored16);
	return left_caller;
}

/* A goon that shows when the scroll brings it in, then walks in at a slant onto the floor (type 15; no
   scenario puts it in). */
uint32_t goon_walk_in(struct object *object, uint8_t state)
{
	uint8_t state_2 = 0;
	uint16_t ignored16 = 0;
	uint32_t ignored = 0, left_caller = 0;

	state_2 = (uint8_t)state;
	switch ((int8_t)(uint8_t)((uint32_t)state_2 << 1))
	{
	case 0:
		goon_walk_in_set_up(object);
		break;
	case 2:
		goon_walk_in_step(object);
		break;
	case 4:
		vector_enemy_think(object);
		break;
	case 6:
		vector_enemy_act(object, &ignored16, &ignored);
		break;
	case 8:
		vector_enemy_react(object, &ignored16, &ignored);
		break;
	case 10:
		vector_enemy_climb(object);
		break;
	}
	vector_enemy_take_special_hit(object, &ignored16, &left_caller);
	vector_remove_past_right_edge(object, ignored16);
	return left_caller;
}

/* A goon that strikes its entrance pose (getting out of the police car when its spawn's bit 7 is set)
   and walks up onto the floor (type 16). */
uint32_t goon_step_out(struct object *object, uint8_t state)
{
	uint8_t state_2 = 0;
	uint16_t ignored16 = 0;
	uint32_t ignored = 0, left_caller = 0;

	state_2 = (uint8_t)state;
	switch ((int8_t)(uint8_t)((uint32_t)state_2 << 1))
	{
	case 0:
		goon_step_out_set_up(object);
		break;
	case 2:
		goon_step_out_step(object);
		break;
	case 4:
		vector_enemy_think(object);
		break;
	case 6:
		vector_enemy_act(object, &ignored16, &ignored);
		break;
	case 8:
		vector_enemy_react(object, &ignored16, &ignored);
		break;
	case 10:
		vector_enemy_climb(object);
		break;
	}
	vector_enemy_take_special_hit(object, &ignored16, &left_caller);
	vector_remove_past_right_edge(object, ignored16);
	return left_caller;
}

/* The balloon a descending goon hangs from (list 1 type 0D): runs its state (0 set up, 1 carried, 2 let
   go, 3 rising). */
uint16_t goon_balloon(struct object *object, uint8_t state)
{
	uint8_t state_2 = 0;
	uint16_t state_handlers = 0;

	state_2 = (uint8_t)state;
	state_handlers = goon_balloon_states_ADDRESS;
	switch ((int8_t)(uint8_t)((uint32_t)state_2 << 1))
	{
	case 0:
		return goon_balloon_set_up(object);
	case 2:
		return goon_balloon_carried(object);
	case 4:
		goon_balloon_let_go(object);
		return state_handlers;
	case 6:
		goon_balloon_rise(object);
		return state_handlers;
	}
	unreachable();
}

/* A goon hidden until the scroll brings it in, that then runs in onto the floor (type 17; stage 4). */
uint32_t goon_run_in(struct object *object, uint8_t state)
{
	uint8_t state_2 = 0;
	uint16_t ignored16 = 0;
	uint32_t ignored = 0, left_caller = 0;

	state_2 = (uint8_t)state;
	switch ((int8_t)(uint8_t)((uint32_t)state_2 << 1))
	{
	case 0:
		goon_run_in_set_up(object);
		break;
	case 2:
		goon_run_in_step(object);
		break;
	case 4:
		vector_enemy_think(object);
		break;
	case 6:
		vector_enemy_act(object, &ignored16, &ignored);
		break;
	case 8:
		vector_enemy_react(object, &ignored16, &ignored);
		break;
	case 10:
		vector_enemy_climb(object);
		break;
	}
	vector_enemy_take_special_hit(object, &ignored16, &left_caller);
	vector_remove_past_right_edge(object, ignored16);
	return left_caller;
}

/* A goon with a hat that waits for the scroll and jumps in (type 18; stage 4). */
uint32_t hat_goon_jump_in(struct object *object, uint8_t state)
{
	uint8_t state_2 = 0;
	uint16_t ignored16 = 0;
	uint32_t ignored = 0, left_caller = 0;

	state_2 = (uint8_t)state;
	switch ((int8_t)(uint8_t)((uint32_t)state_2 << 1))
	{
	case 0:
		hat_goon_jump_in_set_up(object);
		break;
	case 2:
		hat_goon_jump_in_step(object);
		break;
	case 4:
		vector_enemy_think(object);
		break;
	case 6:
		vector_enemy_act(object, &ignored16, &ignored);
		break;
	case 8:
		vector_enemy_react(object, &ignored16, &ignored);
		break;
	case 10:
		vector_enemy_climb(object);
		break;
	}
	vector_enemy_take_special_hit(object, &ignored16, &left_caller);
	vector_remove_past_right_edge(object, ignored16);
	return left_caller;
}

/* A goon with a hat waiting where the scroll brings it in, that then steps forward (type 06; stage 4). */
uint32_t hat_goon_waiting(struct object *object, uint8_t state)
{
	uint8_t state_2 = 0;
	uint16_t ignored16 = 0;
	uint32_t ignored = 0, left_caller = 0;

	state_2 = (uint8_t)state;
	switch ((int8_t)(uint8_t)((uint32_t)state_2 << 1))
	{
	case 0:
		hat_goon_waiting_set_up(object);
		break;
	case 2:
		hat_goon_waiting_step(object);
		break;
	case 4:
		vector_enemy_think(object);
		break;
	case 6:
		vector_enemy_act(object, &ignored16, &ignored);
		break;
	case 8:
		vector_enemy_react(object, &ignored16, &ignored);
		break;
	case 10:
		vector_enemy_climb(object);
		break;
	}
	vector_enemy_take_special_hit(object, &ignored16, &left_caller);
	vector_remove_past_right_edge(object, ignored16);
	return left_caller;
}

/* A goon hidden for a while that then comes in by a direction and a speed onto the floor (type 1D). */
uint32_t goon_delayed(struct object *object, uint8_t state)
{
	uint8_t state_2 = 0;
	uint16_t ignored16 = 0;
	uint32_t ignored = 0, left_caller = 0;

	state_2 = (uint8_t)state;
	switch ((int8_t)(uint8_t)((uint32_t)state_2 << 1))
	{
	case 0:
		goon_delayed_set_up(object);
		break;
	case 2:
		goon_delayed_step(object);
		break;
	case 4:
		vector_enemy_think(object);
		break;
	case 6:
		vector_enemy_act(object, &ignored16, &ignored);
		break;
	case 8:
		vector_enemy_react(object, &ignored16, &ignored);
		break;
	case 10:
		vector_enemy_climb(object);
		break;
	}
	vector_enemy_take_special_hit(object, &ignored16, &left_caller);
	vector_remove_past_right_edge(object, ignored16);
	return left_caller;
}

/* A goon that waits for the scroll and drops down (type 1E; no scenario puts it in). */
uint32_t goon_drop(struct object *object, uint8_t state)
{
	uint8_t state_2 = 0;
	uint16_t ignored16 = 0;
	uint32_t ignored = 0, left_caller = 0;

	state_2 = (uint8_t)state;
	switch ((int8_t)(uint8_t)((uint32_t)state_2 << 1))
	{
	case 0:
		goon_drop_set_up(object);
		break;
	case 2:
		goon_drop_step(object);
		break;
	case 4:
		vector_enemy_think(object);
		break;
	case 6:
		vector_enemy_act(object, &ignored16, &ignored);
		break;
	case 8:
		vector_enemy_react(object, &ignored16, &ignored);
		break;
	case 10:
		vector_enemy_climb(object);
		break;
	}
	vector_enemy_take_special_hit(object, &ignored16, &left_caller);
	vector_remove_past_right_edge(object, ignored16);
	return left_caller;
}

/* A goon with an umbrella floating down into the cemetery (type ED; stage 3's cemetery). */
uint32_t cemetery_umbrella_goon(struct object *object, uint8_t state)
{
	uint8_t state_2 = 0;
	uint16_t ignored16 = 0;
	uint32_t ignored = 0, left_caller = 0;

	state_2 = (uint8_t)state;
	switch ((int8_t)(uint8_t)((uint32_t)state_2 << 1))
	{
	case 0:
		cemetery_umbrella_goon_set_up(object);
		break;
	case 2:
		cemetery_umbrella_goon_float_down(object);
		break;
	case 4:
		vector_enemy_think(object);
		break;
	case 6:
		vector_enemy_act(object, &ignored16, &ignored);
		break;
	case 8:
		enemy_react_with_pits(object);
		break;
	case 10:
		vector_enemy_climb(object);
		break;
	}
	vector_enemy_take_special_hit(object, &ignored16, &left_caller);
	vector_remove_past_right_edge(object, ignored16);
	return left_caller;
}

/* A goon whose behaviour (0298B8) grabs close but mostly keeps its distance further off (type EB; most
   stages). */
uint32_t goon_keeps_away(struct object *object, uint8_t state)
{
	uint8_t state_2 = 0;
	uint16_t ignored16 = 0;
	uint32_t ignored = 0, left_caller = 0;

	state_2 = (uint8_t)state;
	switch ((int8_t)(uint8_t)((uint32_t)state_2 << 1))
	{
	case 0:
		goon_keeps_away_start(object);
		break;
	case 4:
		vector_enemy_think(object);
		break;
	case 6:
		vector_enemy_act(object, &ignored16, &ignored);
		break;
	case 8:
		vector_enemy_react(object, &ignored16, &ignored);
		break;
	case 10:
		vector_enemy_climb(object);
		break;
	}
	vector_enemy_take_special_hit(object, &ignored16, &left_caller);
	vector_remove_past_right_edge(object, ignored16);
	return left_caller;
}

/* A goon with an umbrella floating down from above (type 08). */
uint32_t umbrella_goon_float_down(struct object *object, uint8_t state)
{
	uint8_t state_2 = 0;
	uint16_t ignored16 = 0;
	uint32_t ignored = 0, left_caller = 0;

	state_2 = (uint8_t)state;
	switch ((int8_t)(uint8_t)((uint32_t)state_2 << 1))
	{
	case 0:
		umbrella_goon_float_down_set_up(object);
		break;
	case 2:
		umbrella_goon_float_down_step(object);
		break;
	case 4:
		vector_enemy_think(object);
		break;
	case 6:
		vector_enemy_act(object, &ignored16, &ignored);
		break;
	case 8:
		vector_enemy_react(object, &ignored16, &ignored);
		break;
	case 10:
		vector_enemy_climb(object);
		break;
	}
	vector_enemy_take_special_hit(object, &ignored16, &left_caller);
	vector_remove_past_right_edge(object, ignored16);
	return left_caller;
}

/* A goon with a hat that runs across the screen once the scroll brings it in (type 27; no scenario puts
   it in). */
uint32_t hat_goon_run_across(struct object *object, uint8_t state)
{
	uint8_t state_2 = 0;
	uint16_t ignored16 = 0;
	uint32_t ignored = 0, left_caller = 0;

	state_2 = (uint8_t)state;
	switch ((int8_t)(uint8_t)((uint32_t)state_2 << 1))
	{
	case 0:
		hat_goon_run_across_set_up(object);
		break;
	case 2:
		hat_goon_run_across_step(object);
		break;
	case 4:
		vector_enemy_think(object);
		break;
	case 6:
		vector_enemy_act(object, &ignored16, &ignored);
		break;
	case 8:
		vector_enemy_react(object, &ignored16, &ignored);
		break;
	case 10:
		vector_enemy_climb(object);
		break;
	}
	vector_enemy_take_special_hit(object, &ignored16, &left_caller);
	vector_remove_past_right_edge(object, ignored16);
	return left_caller;
}

/* A goon that strikes its entrance pose, steps onto the floor and takes up a shovel (type 1B). */
uint32_t shovel_goon_step_out(struct object *object, uint8_t state)
{
	uint8_t state_2 = 0;
	uint16_t ignored16 = 0;
	uint32_t ignored = 0, left_caller = 0;

	state_2 = (uint8_t)state;
	switch ((int8_t)(uint8_t)((uint32_t)state_2 << 1))
	{
	case 0:
		shovel_goon_step_out_set_up(object);
		break;
	case 2:
		shovel_goon_step_out_step(object);
		break;
	case 4:
		vector_enemy_think(object);
		break;
	case 6:
		vector_enemy_act(object, &ignored16, &ignored);
		break;
	case 8:
		vector_enemy_react(object, &ignored16, &ignored);
		break;
	case 10:
		vector_enemy_climb(object);
		break;
	}
	vector_enemy_take_special_hit(object, &ignored16, &left_caller);
	vector_remove_past_right_edge(object, ignored16);
	return left_caller;
}

/* A striker goon (no grabs) that runs in toward its target for the frames its spawn gives (type 34),
   then fights. */
uint32_t goon_striker_rush_in(struct object *object, uint8_t state)
{
	uint8_t state_2 = 0;
	uint16_t ignored16 = 0;
	uint32_t ignored = 0, left_caller = 0;

	state_2 = (uint8_t)state;
	switch ((int8_t)(uint8_t)((uint32_t)state_2 << 1))
	{
	case 0:
		goon_striker_rush_in_set_up(object);
		break;
	case 2:
		goon_rush_in_step(object);
		break;
	case 4:
		vector_enemy_think(object);
		break;
	case 6:
		vector_enemy_act(object, &ignored16, &ignored);
		break;
	case 8:
		vector_enemy_react(object, &ignored16, &ignored);
		break;
	case 10:
		vector_enemy_climb(object);
		break;
	}
	vector_enemy_take_special_hit(object, &ignored16, &left_caller);
	vector_remove_past_right_edge(object, ignored16);
	return left_caller;
}

/* A goon with a hat (type 01): set up, then the enemies' states. */
uint32_t hat_goon(struct object *object, uint8_t state)
{
	uint8_t state_2 = 0;
	uint16_t ignored16 = 0;
	uint32_t ignored = 0, left_caller = 0;

	state_2 = (uint8_t)state;
	switch ((int8_t)(uint8_t)((uint32_t)state_2 << 1))
	{
	case 0:
		hat_goon_start(object);
		break;
	case 4:
		vector_enemy_think(object);
		break;
	case 6:
		vector_enemy_act(object, &ignored16, &ignored);
		break;
	case 8:
		vector_enemy_react(object, &ignored16, &ignored);
		break;
	case 10:
		vector_enemy_climb(object);
		break;
	}
	vector_enemy_take_special_hit(object, &ignored16, &left_caller);
	vector_remove_past_right_edge(object, ignored16);
	return left_caller;
}

/* A goon with an umbrella (type 0A): set up, then the enemies' states. */
uint32_t umbrella_goon(struct object *object, uint8_t state)
{
	uint8_t state_2 = 0;
	uint16_t ignored16 = 0;
	uint32_t ignored = 0, left_caller = 0;

	state_2 = (uint8_t)state;
	switch ((int8_t)(uint8_t)((uint32_t)state_2 << 1))
	{
	case 0:
		umbrella_goon_start(object);
		break;
	case 4:
		vector_enemy_think(object);
		break;
	case 6:
		vector_enemy_act(object, &ignored16, &ignored);
		break;
	case 8:
		vector_enemy_react(object, &ignored16, &ignored);
		break;
	case 10:
		vector_enemy_climb(object);
		break;
	}
	vector_enemy_take_special_hit(object, &ignored16, &left_caller);
	vector_remove_past_right_edge(object, ignored16);
	return left_caller;
}

/* A goon with a shovel (type 0D): set up, then the enemies' states. */
uint32_t shovel_goon(struct object *object, uint8_t state)
{
	uint8_t state_2 = 0;
	uint16_t ignored16 = 0;
	uint32_t ignored = 0, left_caller = 0;

	state_2 = (uint8_t)state;
	switch ((int8_t)(uint8_t)((uint32_t)state_2 << 1))
	{
	case 0:
		shovel_goon_start(object);
		break;
	case 4:
		vector_enemy_think(object);
		break;
	case 6:
		vector_enemy_act(object, &ignored16, &ignored);
		break;
	case 8:
		vector_enemy_react(object, &ignored16, &ignored);
		break;
	case 10:
		vector_enemy_climb(object);
		break;
	}
	vector_enemy_take_special_hit(object, &ignored16, &left_caller);
	vector_remove_past_right_edge(object, ignored16);
	return left_caller;
}

/* A goon with a hat whose behaviour (029910) never throws the hat: backs off at mid range and walks up
   to strike from afar (type E7; stages 3 and 7). */
uint32_t hat_goon_brawler(struct object *object, uint8_t state)
{
	uint8_t state_2 = 0;
	uint16_t ignored16 = 0;
	uint32_t ignored = 0, left_caller = 0;

	state_2 = (uint8_t)state;
	switch ((int8_t)(uint8_t)((uint32_t)state_2 << 1))
	{
	case 0:
		hat_goon_brawler_start(object);
		break;
	case 4:
		vector_enemy_think(object);
		break;
	case 6:
		vector_enemy_act(object, &ignored16, &ignored);
		break;
	case 8:
		vector_enemy_react(object, &ignored16, &ignored);
		break;
	case 10:
		vector_enemy_climb(object);
		break;
	}
	vector_enemy_take_special_hit(object, &ignored16, &left_caller);
	vector_remove_past_right_edge(object, ignored16);
	return left_caller;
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

/* A goon that walks in from the left onto the floor and waits there (type 3F). */
uint32_t goon_from_side(struct object *object, uint8_t state)
{
	uint8_t state_2 = 0;
	uint16_t ignored16 = 0;
	uint32_t ignored = 0, left_caller = 0;

	state_2 = (uint8_t)state;
	switch ((int8_t)(uint8_t)((uint32_t)state_2 << 1))
	{
	case 0:
		goon_from_side_set_up(object);
		break;
	case 2:
		goon_from_side_step(object);
		break;
	case 4:
		vector_enemy_think(object);
		break;
	case 6:
		vector_enemy_act(object, &ignored16, &ignored);
		break;
	case 8:
		vector_enemy_react(object, &ignored16, &ignored);
		break;
	case 10:
		vector_enemy_climb(object);
		break;
	}
	vector_enemy_take_special_hit(object, &ignored16, &left_caller);
	vector_remove_past_right_edge(object, ignored16);
	return left_caller;
}

/* A goon with a shovel that charges in swinging it for the frames its spawn gives (type 29), then
   fights. */
uint32_t shovel_goon_rush_in(struct object *object, uint8_t state)
{
	uint8_t state_2 = 0;
	uint16_t ignored16 = 0;
	uint32_t ignored = 0, left_caller = 0;

	state_2 = (uint8_t)state;
	switch ((int8_t)(uint8_t)((uint32_t)state_2 << 1))
	{
	case 0:
		shovel_goon_rush_in_set_up(object);
		break;
	case 2:
		shovel_goon_rush_in_step(object);
		break;
	case 4:
		vector_enemy_think(object);
		break;
	case 6:
		vector_enemy_act(object, &ignored16, &ignored);
		break;
	case 8:
		vector_enemy_react(object, &ignored16, &ignored);
		break;
	case 10:
		vector_enemy_climb(object);
		break;
	}
	vector_enemy_take_special_hit(object, &ignored16, &left_caller);
	vector_remove_past_right_edge(object, ignored16);
	return left_caller;
}

/* A goon with an umbrella that runs in toward its target for the frames its spawn gives (type 2A), then
   fights. */
uint32_t umbrella_goon_rush_in(struct object *object, uint8_t state)
{
	uint8_t state_2 = 0;
	uint16_t ignored16 = 0;
	uint32_t ignored = 0, left_caller = 0;

	state_2 = (uint8_t)state;
	switch ((int8_t)(uint8_t)((uint32_t)state_2 << 1))
	{
	case 0:
		umbrella_goon_rush_in_set_up(object);
		break;
	case 2:
		goon_rush_in_step(object);
		break;
	case 4:
		vector_enemy_think(object);
		break;
	case 6:
		vector_enemy_act(object, &ignored16, &ignored);
		break;
	case 8:
		vector_enemy_react(object, &ignored16, &ignored);
		break;
	case 10:
		vector_enemy_climb(object);
		break;
	}
	vector_enemy_take_special_hit(object, &ignored16, &left_caller);
	vector_remove_past_right_edge(object, ignored16);
	return left_caller;
}

/* A striker goon (no grabs) that walks in from the left onto the floor (type F4; no scenario puts it
   in). */
uint32_t goon_striker_from_side(struct object *object, uint8_t state)
{
	uint8_t state_2 = 0;
	uint16_t ignored16 = 0;
	uint32_t ignored = 0, left_caller = 0;

	state_2 = (uint8_t)state;
	switch ((int8_t)(uint8_t)((uint32_t)state_2 << 1))
	{
	case 0:
		goon_striker_from_side_set_up(object);
		break;
	case 2:
		goon_from_side_step(object);
		break;
	case 4:
		vector_enemy_think(object);
		break;
	case 6:
		vector_enemy_act(object, &ignored16, &ignored);
		break;
	case 8:
		vector_enemy_react(object, &ignored16, &ignored);
		break;
	case 10:
		vector_enemy_climb(object);
		break;
	}
	vector_enemy_take_special_hit(object, &ignored16, &left_caller);
	vector_remove_past_right_edge(object, ignored16);
	return left_caller;
}

/* Sets up a goon in the hat goon's set (kind 84) with behaviour 029910. */
void hat_goon_brawler_set_up(struct object *object)
{
	goon_base_set_up(object);
	object->kind = 0x84u;
	object->behaviour = 0x7910u;
	object->attributes = (object->attributes & ~0xFu) | 0x86u;
}

/* Its state 0: set up, weakened when its spawn says so, straight to choosing (state 2). */
void hat_goon_brawler_start(struct object *object)
{
	hat_goon_brawler_set_up(object);
	goon_weaken_if_marked(object);
	object->parameter = 0u;
	object->state = 2u;
}

/* Sets up a goon (kind 80, setup 79B0): its retarget time, facing, counted among the stage's enemies
   (enemy_class), its nearest player and the distances to it. */
void goon_base_set_up(struct object *object)
{
	uint16_t setup = 0;
	struct object *nearest_player = NULL;

	setup = goon_base_object_setup_ADDRESS;
	vector_object_setup(object, setup);
	object->retarget_time = 0x10u;
	object->attributes |= 0x40u;
	object->enemy_class = 1;
	nearest_player = vector_choose_nearest_player(object);
	vector_measure_target(object, nearest_player);
}

/* Sets up a goon with behaviour 0298B8, standing (animation 86). */
void goon_keeps_away_set_up(struct object *object)
{
	goon_base_set_up(object);
	object->behaviour = 0x78B8u;
	object->animation = 0x86u;
}

/* Its state 0: set up, weakened when its spawn says so, straight to choosing. */
void goon_keeps_away_start(struct object *object)
{
	goon_keeps_away_set_up(object);
	goon_weaken_if_marked(object);
	object->parameter = 0u;
	object->state = 2u;
}

/* Sets up a goon with behaviour 029860 (no grabs). */
void goon_striker_set_up(struct object *object)
{
	goon_base_set_up(object);
	object->behaviour = 0x7860u;
	object->attributes = (object->attributes & ~0xFu) | 0x86u;
}

/* Its state 0: set up, weakened when its spawn says so, straight to choosing. */
void goon_striker_start(struct object *object)
{
	goon_striker_set_up(object);
	goon_weaken_if_marked(object);
	object->parameter = 0u;
	object->state = 2u;
}

/* A goon whose spawn gave it a parameter other than 0 has 1 health. */
void goon_weaken_if_marked(struct object *object)
{
	if (object->parameter != 0u)
		object->vitality = 1u;
}

/* Sets up a goon with behaviour 029808. */
void goon_close_grabber_set_up(struct object *object)
{
	goon_base_set_up(object);
	object->behaviour = 0x7808u;
}

/* Its state 0: set up, weakened when its spawn says so, straight to choosing. */
void goon_close_grabber_start(struct object *object)
{
	goon_close_grabber_set_up(object);
	goon_weaken_if_marked(object);
	object->parameter = 0u;
	object->state = 2u;
}

/* Its state 0: shown with the goon's set's animation 36, at its goon's place 3C higher, moving with it. */
uint16_t goon_balloon_set_up(struct object *object)
{
	uint16_t setup = 0;
	struct object *goon = NULL;
	uint16_t x_speed = 0, z_speed = 0, goon_x = 0, goon_y = 0, z = 0, balloon_z = 0;

	setup = goon_balloon_setup_ADDRESS;
	vector_object_setup(object, setup);
	object->flags = 0x80u;
	goon = OBJECT(object->parent);
	ram.priority_bits = goon->attributes & 0x30u;
	object->attributes = (object->attributes & 0xCFu) | ram.priority_bits;
	x_speed = goon->x_speed;
	object->x_speed = x_speed;
	z_speed = goon->z_speed;
	object->z_speed = z_speed;
	goon_x = goon->x;
	object->x = goon_x;
	goon_y = goon->y;
	object->y = goon_y;
	z = goon->z;
	balloon_z = z + 0x3Cu;
	object->z = balloon_z;
	object->state++;
	return ADDRESS(goon);
}

/* Carried (state 1): lets go when its goon is hurt (state 4); the goon also lets go of it on its own. */
uint16_t goon_balloon_carried(struct object *object)
{
	struct object *goon = NULL;

	goon = OBJECT(object->parent);
	if (goon->state == 4u)
		object->state++;
	return ADDRESS(goon);
}

/* Let go (state 2): starts rising. */
void goon_balloon_let_go(struct object *object)
{
	object->z_speed = 0x100;
	object->state++;
}

/* Rising (state 3), faster and faster, until gone at F0 high. */
void goon_balloon_rise(struct object *object)
{
	object->z_speed += 4u;
	if (object->z >= 0xF0u)
		object->flags = 0u;
}

/* Its state 0: a goon with its balloon (straight to choosing when there is no room for one), animation
   B0, at the x and x speed goon_descent_starts gives, coming down for 104 frames. */
void goon_descent_set_up(struct object *object)
{
	uint32_t slot_found = 0;
	uint16_t descent_start = 0, ignored16 = 0, ignored16_2 = 0;
	struct object *balloon = OBJECT(0u);
	uint16_t start_x = 0, x_speed = 0;

	vector_goon_setup(object);
	leftover_y = goon_descent_child_ADDRESS;
	vector_spawn_child(object, &ignored16, &balloon, &ignored16_2, &slot_found);
	if (slot_found == 0u)
	{
		object->timer = 0u;
		object->parameter = 0u;
		object->state = 2u;
		return;
	}
	object->goon_descent.balloon = ADDRESS(balloon);
	object->animation = 0xB0u;
	object->timer = 0x68u;
	descent_start = goon_descent_starts_ADDRESS + (int8_t)(((uint32_t)object->parameter << 1) << 1);
	start_x = DESCENT_START(descent_start)->x;
	object->x = start_x;
	x_speed = DESCENT_START(descent_start)->x_speed;
	object->x_speed = x_speed;
	object->parameter = 0u;
	object->flags = 0xC8u;
	object->z_speed = -0x200;
	object->floor_z = 0u;
	object->state++;
}

/* Its entrance (state 1): runs its step (action_step) and faces the way it moves. */
void goon_descent_step(struct object *object)
{
	switch ((int8_t)(uint8_t)((uint32_t)object->action_step << 1))
	{
	case 0:
		goon_descent_float(object);
		break;
	case 2:
		goon_descent_land(object);
		break;
	}
	vector_face_direction(object);
}

/* Comes down with the floor's height under it kept; after its time lets go of the balloon (animation
   A8). */
void goon_descent_float(struct object *object)
{
	uint32_t no_floor = 0;
	uint8_t floor_value = 0;
	uint16_t floor_cell = 0;
	uint8_t timer = 0;

	floor_cell = 0u;
	vector_floor_at_offset(object, &floor_cell, &no_floor);
	floor_value = (uint8_t)(floor_cell >> 8);
	object->floor_z = (object->floor_z & 0xFF00u) | ((((floor_value & 0xFu) << 1) << 1) << 1 & 0xFFu);
	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		OBJECT(object->goon_descent.balloon)->state = 2u;
		object->animation = 0xA8u;
		object->action_step++;
	}
	vector_check_landing(object);
}

/* Falls with gravity; landing, takes its nearest player and goes to choosing. */
void goon_descent_land(struct object *object)
{
	uint32_t landed = 0;
	uint8_t target_direction = 0;
	struct object *nearest_player = NULL;

	landed = vector_apply_gravity(object);
	if (landed == 0u)
		return;
	nearest_player = vector_choose_nearest_player(object);
	vector_measure_target(object, nearest_player);
	target_direction = object->target_direction;
	vector_set_walk_speed_by_direction(object, target_direction);
	vector_face_direction(object);
	object->state = 2u;
	object->timer = 0u;
}

/* Its state 0: a goon with a hat with hit box 79BE. */
void hat_goon_run_across_set_up(struct object *object)
{
	hat_goon_set_up(object);
	object->parameter = 0u;
	object->state++;
	leftover_y = hat_goon_entrance_box_ADDRESS;
	vector_set_hit_box(object);
}

/* Its entrance (state 1): runs its step and takes the floor's priority and height under it. */
void hat_goon_run_across_step(struct object *object)
{
	switch ((int8_t)(uint8_t)((uint32_t)object->action_step << 1))
	{
	case 0:
		hat_goon_run_across_pose(object);
		break;
	case 2:
		hat_goon_run_across_wait(object);
		break;
	case 4:
		hat_goon_run_across_run(object);
		break;
	case 6:
		hat_goon_run_across_running();
		break;
	}
	goon_follow_floor(object);
}

/* Step 0: animation A2. */
void hat_goon_run_across_pose(struct object *object)
{
	object->animation = 0xA2u;
	object->action_step++;
}

/* Step 1: keeps its animation going until it is left of x 0100. */
void hat_goon_run_across_wait(struct object *object)
{
	uint16_t goon_x = 0;

	object->animation |= 0x80u;
	goon_x = object->x;
	if (goon_x < 0x100u)
		object->action_step++;
}

/* Step 2: at the animation's end runs right (animation 90). */
void hat_goon_run_across_run(struct object *object)
{
	if ((object->animation_flags & 1u) == 0u)
	{
		hat_goon_run_across_running();
		return;
	}
	object->x_speed = 0x200;
	object->animation = 0x90u;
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

/* Its state 0: a goon with a shovel (animation A4) that will charge the frames its spawn gives. */
void shovel_goon_rush_in_set_up(struct object *object)
{
	shovel_goon_set_up(object);
	object->animation = 0xA4u;
	object->timer = object->parameter;
	object->parameter = 0u;
	object->state++;
}

/* Its entrance (state 1): runs its step and takes the floor's priority and height under it. */
void shovel_goon_rush_in_step(struct object *object)
{
	switch ((int8_t)(uint8_t)((uint32_t)object->action_step << 1))
	{
	case 0:
		shovel_goon_rush_in_start(object);
		break;
	case 2:
		shovel_goon_rush_in_swing(object);
		break;
	}
	goon_follow_floor(object);
}

/* Step 0: runs toward its target. */
void shovel_goon_rush_in_start(struct object *object)
{
	object->x_speed = 0x200;
	if ((int8_t)(object->target_direction - 0x40u) >= 0)
		object->x_speed = 0u - object->x_speed;
	object->action_step++;
	vector_face_direction(object);
}

/* Step 1: runs with its shovel's hit box (79C6) on one frame in four; after its time takes its body's
   hit box and goes to choosing. */
void shovel_goon_rush_in_swing(struct object *object)
{
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
	{
		if ((object->timer & 3u) != 0u)
		{
			leftover_y = goon_entrance_body_box_ADDRESS;
			vector_set_hit_box(object);
			return;
		}
		leftover_y = shovel_goon_rush_in_swing_box_ADDRESS;
		vector_set_hit_box(object);
		return;
	}
	leftover_y = goon_entrance_body_box_ADDRESS;
	vector_set_hit_box(object);
	object->state = 2u;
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
	switch ((int8_t)(uint8_t)((uint32_t)object->action_step << 1))
	{
	case 0:
		goon_rush_in_start(object);
		break;
	case 2:
		goon_rush_in_run(object);
		break;
	}
	goon_follow_floor(object);
}

/* Step 0: runs (animation 90) toward its target. */
void goon_rush_in_start(struct object *object)
{
	object->animation = 0x90u;
	object->x_speed = 0x200;
	if ((int8_t)(object->target_direction - 0x40u) >= 0)
		object->x_speed = 0u - object->x_speed;
	object->action_step++;
	vector_face_direction(object);
}

/* Step 1: after its time takes its nearest player and goes to choosing. */
void goon_rush_in_run(struct object *object)
{
	uint8_t target_direction = 0;
	struct object *nearest_player = NULL;
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
		return;
	nearest_player = vector_choose_nearest_player(object);
	vector_measure_target(object, nearest_player);
	target_direction = object->target_direction;
	vector_set_walk_speed_by_direction(object, target_direction);
	vector_face_direction(object);
	object->state = 2u;
	object->timer = 0u;
}

/* Its state 0: a goon (animation 83), shown but not to be hit, behind the layers' front (priority 10),
   facing its nearest player. */
void goon_from_back_set_up(struct object *object)
{
	struct object *nearest_player = NULL;

	vector_goon_setup(object);
	object->state++;
	object->animation = 0x83u;
	object->flags = 0x80u;
	object->attributes = (object->attributes & 0xCFu) | 0x10u;
	nearest_player = vector_choose_nearest_player(object);
	vector_measure_target(object, nearest_player);
	vector_face_direction(object);
}

/* Its entrance (state 1): runs its step. */
void goon_from_back_step(struct object *object)
{
	switch ((int8_t)(uint8_t)((uint32_t)object->action_step << 1))
	{
	case 0:
		goon_from_back_place(object);
		return;
	case 2:
		goon_from_back_reach_floor(object);
		return;
	case 4:
		goon_from_back_wait(object);
		return;
	}
}

/* Step 0: at the x goon_from_back_xs gives, at the back (y 50), coming forward. */
void goon_from_back_place(struct object *object)
{
	uint16_t start_x = 0;

	start_x = goon_from_back_xs[(int8_t)((uint8_t)((uint32_t)object->parameter << 1)) / 2];
	object->x = start_x;
	object->y = 0x50u;
	object->y_speed = 0x100;
	object->parameter = 0u;
	object->action_step++;
}

/* Step 1: once there is floor under it, takes its height and can be hit; waits 64 frames. */
void goon_from_back_reach_floor(struct object *object)
{
	uint32_t no_floor = 0;
	uint8_t floor_value = 0;
	uint16_t floor_cell = 0;
	struct object *target = NULL;

	floor_cell = 0u;
	vector_floor_at_offset(object, &floor_cell, &no_floor);
	floor_value = (uint8_t)(floor_cell >> 8);
	if ((int8_t)floor_value >= 0)
	{
		object->next_floor_cell = floor_value;
		object->floor_z = (object->floor_z & 0xFF00u) | ((((floor_value & 0xFu) << 1) << 1) << 1 & 0xFFu);
		object->flags = 0xC0u;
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
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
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

/* Its state 0: a goon with a hat (animation B7) with the x the scroll must bring it in at, its
   attributes and its flags from waiting_hat_goon_starts. */
void hat_goon_waiting_set_up(struct object *object)
{
	uint16_t waiting_hat_goon_start = 0;
	uint16_t trigger_x = 0;

	hat_goon_set_up(object);
	object->animation = 0xB7u;
	waiting_hat_goon_start = waiting_hat_goon_starts_ADDRESS + (int8_t)(((uint32_t)object->parameter << 1) << 1);
	trigger_x = WAITING_HAT_GOON_START(waiting_hat_goon_start)->trigger_x;
	object->hat_goon_waiting.trigger_x = trigger_x;
	object->attributes = WAITING_HAT_GOON_START(waiting_hat_goon_start)->attributes;
	object->hat_goon_waiting.start_flags = (object->parameter & 0x80u) | WAITING_HAT_GOON_START(waiting_hat_goon_start)->flags;
	object->parameter = 0u;
	object->state++;
}

/* Its entrance (state 1): runs its step. */
void hat_goon_waiting_step(struct object *object)
{
	switch ((int8_t)(uint8_t)((uint32_t)object->action_step << 1))
	{
	case 0:
		hat_goon_waiting_show(object);
		return;
	case 2:
		hat_goon_waiting_for_scroll(object);
		return;
	case 4:
		hat_goon_waiting_step_forward(object);
		return;
	case 6:
		goon_reach_floor_level(object);
		return;
	case 8:
		goon_entrance_end(object);
		return;
	}
}

/* Step 0: shown at once when its flags' bit 7 says so; without bit 0, hit box 79BE and animation A2. */
void hat_goon_waiting_show(struct object *object)
{
	uint8_t entrance_flags = 0;
	uint8_t start_flags = 0;

	start_flags = object->hat_goon_waiting.start_flags;
	entrance_flags = start_flags;
	if ((int8_t)start_flags < 0)
		object->flags = 0x80u;
	if (entrance_flags & 1u)
	{
		object->action_step++;
		return;
	}
	leftover_y = hat_goon_entrance_box_ADDRESS;
	vector_set_hit_box(object);
	object->animation = 0xA2u;
	object->action_step++;
}

/* Step 1: waits until the scroll brings it left of its x; hit meanwhile, takes animation A0 and steps
   forward. */
void hat_goon_waiting_for_scroll(struct object *object)
{
	uint16_t goon_x = 0;

	if ((object->hat_goon_waiting.start_flags & 1u) == 0u)
		object->animation |= 0x80u;
	goon_x = object->x;
	if (goon_x < object->hat_goon_waiting.trigger_x)
		object->action_step++;
	if ((object->flags & 0x20u) != 0u)
	{
		object->animation = 0xA0u;
		object->action_step = 2u;
	}
}

/* Step 2: at the animation's end takes its body's hit box and walks (animation 91) right and up toward
   the floor. */
void hat_goon_waiting_step_forward(struct object *object)
{
	if ((object->animation_flags & 1u) == 0u)
		return;
	leftover_y = goon_entrance_body_box_ADDRESS;
	vector_set_hit_box(object);
	object->animation = 0x91u;
	object->x_speed = 0x100;
	object->y_speed = -0x100;
	object->timer = 8u;
	object->action_step++;
}

/* Its state 0: a hidden goon (animation 02) with its priority, the way it will walk, the x the scroll
   must bring it in at and its two waits from goon_walk_in_starts. */
void goon_walk_in_set_up(struct object *object)
{
	uint8_t attributes = 0, trigger_x_high = 0, trigger_x_low = 0;
	uint16_t goon_walk_in_start = 0, setup = 0;
	uint16_t flags = 0, scaled_trigger_x = 0, wait = 0;

	setup = goon_walk_in_setup_ADDRESS;
	vector_object_setup(object, setup);
	object->flags = 8u;
	object->enemy_class = 1;
	goon_walk_in_start = goon_walk_in_starts_ADDRESS + (int8_t)(((uint32_t)object->parameter << 1) << 1);
	ram.priority_bits = GOON_WALK_IN_START(goon_walk_in_start)->flags & 0x30u;
	object->attributes = (object->attributes & 0xCFu) | ram.priority_bits;
	flags = (((uint32_t)GOON_WALK_IN_START(goon_walk_in_start)->flags << 8u) | GOON_WALK_IN_START(goon_walk_in_start)->trigger_x);
	object->retarget_time = (flags >> 8) & 0x80u;
	scaled_trigger_x = (flags & 0xFFu) << 4;
	trigger_x_low = (uint8_t)scaled_trigger_x;
	trigger_x_high = (uint8_t)(scaled_trigger_x >> 8);
	object->goon.trigger_x = ((uint32_t)trigger_x_high << 8) | (trigger_x_low & 0xFFu);
	if ((uint16_t)(((uint32_t)trigger_x_high << 8) | (trigger_x_low & 0xFFu)) >= 0x100u)
		attributes = object->attributes | 0x40u;
	else
		attributes = object->attributes & 0xBFu;
	object->attributes = attributes;
	wait = (((uint32_t)GOON_WALK_IN_START(goon_walk_in_start)->wait << 8u) | GOON_WALK_IN_START(goon_walk_in_start)->floor_wait);
	object->goon.entrance_wait = wait >> 8;
	object->timer = wait;
	object->parameter = 0u;
	object->state++;
}

/* Its entrance (state 1): runs its step. */
void goon_walk_in_step(struct object *object)
{
	switch ((int8_t)(uint8_t)((uint32_t)object->action_step << 1))
	{
	case 0:
		goon_walk_in_wait_for_scroll(object);
		return;
	case 2:
		goon_walk_in_go(object);
		return;
	case 4:
		goon_reach_floor_level(object);
		return;
	case 6:
		goon_entrance_end(object);
		return;
	}
}

/* Step 0: shown once the scroll brings it left of its x. */
void goon_walk_in_wait_for_scroll(struct object *object)
{
	uint16_t goon_x = 0;

	goon_x = object->x;
	if (goon_x < object->goon.trigger_x)
	{
		object->flags = 0x80u;
		object->action_step++;
	}
}

/* Step 1: after its wait takes its nearest player and walks at a slant (direction 20, or E0 when its
   start's bit 7 says so). */
void goon_walk_in_go(struct object *object)
{
	uint8_t angle = 0;
	uint16_t heading = 0;
	struct object *nearest_player = NULL;
	uint8_t entrance_wait = 0;

	entrance_wait = object->goon.entrance_wait;
	object->goon.entrance_wait = entrance_wait - 1u;
	if (entrance_wait != 1u)
		return;
	nearest_player = vector_choose_nearest_player(object);
	vector_measure_target(object, nearest_player);
	if ((int8_t)object->retarget_time >= 0)
		angle = 0x20u;
	else
		angle = 0xE0u;
	heading = ((uint32_t)angle << 8) | 0x40u;
	vector_set_speed_by_direction(object, heading);
	object->action_step++;
}

/* An entrance's step: once over floor at height 0, takes its floor cell, priority and height and goes
   on. */
void goon_reach_floor_level(struct object *object)
{
	uint32_t no_floor = 0;
	uint8_t floor_value = 0;
	uint16_t floor_cell = 0;

	floor_cell = 0u;
	vector_floor_at_offset(object, &floor_cell, &no_floor);
	floor_value = (uint8_t)(floor_cell >> 8);
	if ((int8_t)floor_value >= 0 && (floor_value & 0xFu) == 0u)
	{
		ram.cell_seen = floor_value;
		object->next_floor_cell = floor_value;
		ram.priority_bits = floor_value & 0x30u;
		object->attributes = (object->attributes & 0xCFu) | ram.priority_bits;
		object->floor_z = (object->floor_z & 0xFF00u) | ((((ram.cell_seen & 0xFu) << 1) << 1) << 1 & 0xFFu);
		object->action_step++;
	}
}

/* An entrance's last step: after its wait can be hit, stops and goes to choosing (state 2). */
void goon_entrance_end(struct object *object)
{
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->flags = 0xC0u;
		object->x_speed = 0;
		object->y_speed = 0;
		object->state++;
	}
}

/* Its state 0: a hidden goon (animation 82) with its wait, its wait on the floor, and the direction and
   speed it will come in by from delayed_goon_starts. */
void goon_delayed_set_up(struct object *object)
{
	uint16_t delayed_start = 0;
	uint16_t wait = 0, direction = 0;

	vector_goon_setup(object);
	object->state++;
	object->animation = 0x82u;
	object->attributes = (object->attributes & 0xCFu) | 0x20u;
	object->flags = 8u;
	delayed_start = delayed_goon_starts_ADDRESS + (int8_t)(((uint32_t)object->parameter << 1) << 1);
	wait = (((uint32_t)DELAYED_START(delayed_start)->wait << 8u) | DELAYED_START(delayed_start)->floor_wait);
	object->goon_delayed.entrance_wait = wait >> 8;
	object->timer = wait;
	direction = (((uint32_t)DELAYED_START(delayed_start)->direction << 8u) | DELAYED_START(delayed_start)->speed);
	object->goon_delayed.heading = direction;
	object->parameter = 0u;
}

/* Its entrance (state 1): runs its step. */
void goon_delayed_step(struct object *object)
{
	switch ((int8_t)(uint8_t)((uint32_t)object->action_step << 1))
	{
	case 0:
		goon_delayed_start(object);
		return;
	case 2:
		goon_reach_floor_level(object);
		return;
	case 4:
		goon_entrance_end(object);
		return;
	}
}

/* Step 0: after its wait shown, moving by its direction and speed. */
void goon_delayed_start(struct object *object)
{
	uint16_t heading = 0;
	uint8_t entrance_wait = 0;

	entrance_wait = object->goon_delayed.entrance_wait;
	object->goon_delayed.entrance_wait = entrance_wait - 1u;
	if (entrance_wait != 1u)
		return;
	object->flags = 0x80u;
	heading = object->goon_delayed.heading;
	vector_set_speed_by_direction(object, heading);
	object->action_step++;
}

/* Its state 0: set up as a goon with a shovel but shown in the plain goon's set (animation A2), hidden,
   with its entrance pose's wait and attributes from goon_entrances. */
void shovel_goon_step_out_set_up(struct object *object)
{
	uint16_t wait = 0;

	shovel_goon_set_up(object);
	object->kind = 0x80u;
	object->animation = 0xA2u;
	object->flags = 8u;
	object->enemy_class++;
	wait = (((uint32_t)goon_entrances[(int8_t)((uint32_t)object->parameter << 1) / 2].wait << 8u) | goon_entrances[(int8_t)((uint32_t)object->parameter << 1) / 2].attributes);
	object->shovel_goon.entrance_wait = wait >> 8;
	object->attributes = wait;
	object->timer = 8u;
	object->parameter = 0u;
	object->state++;
}

/* Its entrance (state 1): runs its step. */
void shovel_goon_step_out_step(struct object *object)
{
	switch ((int8_t)(uint8_t)((uint32_t)object->action_step << 1))
	{
	case 0:
		shovel_goon_step_out_show(object);
		return;
	case 2:
		shovel_goon_step_out_walk(object);
		return;
	case 4:
		goon_reach_floor_level(object);
		return;
	case 6:
		shovel_goon_step_out_pause(object);
		return;
	case 8:
		shovel_goon_step_out_arm(object);
		return;
	}
}

/* Step 0: takes its nearest player and is shown, its animation started again. */
void shovel_goon_step_out_show(struct object *object)
{
	vector_choose_nearest_player(object);
	object->flags = 0x80u;
	object->animation |= 0x80u;
	object->action_step++;
}

/* Step 1: after its wait walks right and up. */
void shovel_goon_step_out_walk(struct object *object)
{
	uint8_t entrance_wait = 0;

	entrance_wait = object->shovel_goon.entrance_wait;
	object->shovel_goon.entrance_wait = entrance_wait - 1u;
	if (entrance_wait == 1u)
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

/* Step 4: after its wait takes the shovel goon's set (kind 83), can be hit, stops and goes to choosing. */
void shovel_goon_step_out_arm(struct object *object)
{
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->kind = 0x83u;
		object->flags = 0xC0u;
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

/* Shown (animation 91) with the wait and sprite attributes goon_entrances gives by its parameter, then
   its entrance (state 1). */
void goon_take_entrance_pose(struct object *object)
{
	uint16_t wait = 0;

	object->flags = 0x80u;
	object->animation = 0x91u;
	wait = (((uint32_t)goon_entrances[(int8_t)((uint32_t)object->parameter << 1) / 2].wait << 8u) | goon_entrances[(int8_t)((uint32_t)object->parameter << 1) / 2].attributes);
	object->goon.entrance_wait = wait >> 8;
	object->attributes = wait;
	object->timer = 8u;
	object->state++;
}

/* Takes the priority and the height of the floor under it, where there is floor. */
void goon_follow_floor(struct object *object)
{
	uint32_t no_floor = 0;
	uint8_t floor_value = 0;
	uint16_t floor_cell = 0;

	floor_cell = 0u;
	vector_floor_at_offset(object, &floor_cell, &no_floor);
	floor_value = (uint8_t)(floor_cell >> 8);
	if ((int8_t)floor_value >= 0)
	{
		ram.cell_seen = floor_value;
		ram.priority_bits = floor_value & 0x30u;
		object->attributes = (object->attributes & 0xCFu) | ram.priority_bits;
		object->floor_z = (object->floor_z & 0xFF00u) | ((((ram.cell_seen & 0xFu) << 1) << 1) << 1 & 0xFFu);
	}
}

/* Its entrance (state 1): runs its step. */
void goon_step_out_step(struct object *object)
{
	switch ((int8_t)(uint8_t)((uint32_t)object->action_step << 1))
	{
	case 0:
		goon_step_out_check(object);
		return;
	case 2:
		goon_step_out_pose(object);
		return;
	case 4:
		goon_step_out_pose_end(object);
		return;
	case 6:
		goon_walk_up_start(object);
		return;
	case 8:
		goon_reach_floor_level(object);
		return;
	case 10:
		goon_entrance_end(object);
		return;
	}
}

/* Step 0: with its spawn's bit 7 (the police car's doors) it strikes the pose, else it walks up at once. */
void goon_step_out_check(struct object *object)
{
	if ((int8_t)object->parameter >= 0)
	{
		object->action_step = 3u;
		return;
	}
	object->action_step++;
}

/* Step 1: after its wait shows animation B1. */
void goon_step_out_pose(struct object *object)
{
	uint8_t entrance_wait = 0;

	entrance_wait = object->goon.entrance_wait;
	object->goon.entrance_wait = entrance_wait - 1u;
	if (entrance_wait == 1u)
	{
		object->animation = 0xB1u;
		object->action_step++;
	}
}

/* Step 2: at the animation's end back to animation 91. */
void goon_step_out_pose_end(struct object *object)
{
	if (object->animation_flags & 1u)
	{
		object->goon.entrance_wait = 1u;
		object->animation = 0x91u;
		object->action_step++;
	}
}

/* After its wait walks up the screen. */
void goon_walk_up_start(struct object *object)
{
	uint8_t entrance_wait = 0;

	entrance_wait = object->goon.entrance_wait;
	object->goon.entrance_wait = entrance_wait - 1u;
	if (entrance_wait == 1u)
	{
		object->parameter = 0u;
		object->y_speed = -0x100;
		object->action_step++;
	}
}

/* Its entrance (state 1): runs its step. */
void goon_walk_up_step(struct object *object)
{
	switch ((int8_t)(uint8_t)((uint32_t)object->action_step << 1))
	{
	case 0:
		goon_walk_up_show(object);
		return;
	case 2:
		goon_walk_up_start(object);
		return;
	case 4:
		goon_walk_up_reach_floor(object);
		return;
	case 6:
		goon_entrance_end(object);
		return;
	}
}

/* Step 0: shown, behind the layers' front (priority 10). */
void goon_walk_up_show(struct object *object)
{
	object->flags = 0x80u;
	object->attributes = 0x10u;
	object->action_step++;
}

/* Step 2: once over floor, takes its floor cell, priority and height and goes on. */
void goon_walk_up_reach_floor(struct object *object)
{
	uint32_t no_floor = 0;
	uint8_t floor_value = 0;
	uint16_t floor_cell = 0;

	floor_cell = 0u;
	vector_floor_at_offset(object, &floor_cell, &no_floor);
	floor_value = (uint8_t)(floor_cell >> 8);
	if ((int8_t)floor_value >= 0)
	{
		ram.cell_seen = floor_value;
		object->next_floor_cell = floor_value;
		ram.priority_bits = floor_value & 0x30u;
		object->attributes = (object->attributes & 0xCFu) | ram.priority_bits;
		object->floor_z = (object->floor_z & 0xFF00u) | ((((ram.cell_seen & 0xFu) << 1) << 1) << 1 & 0xFFu);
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
	uint16_t goon_side_entry = 0;

	object->flags = 0x80u;
	object->floor_z = 0u;
	goon_side_entry = goon_side_entries_ADDRESS + (int8_t)((uint32_t)object->parameter << 1);
	object->attributes = (object->attributes & 0x8Fu) | GOON_SIDE_ENTRY(goon_side_entry)->attributes;
	object->timer = GOON_SIDE_ENTRY(goon_side_entry)->floor_wait;
	if ((int8_t)object->parameter < 0)
		object->vitality = 1u;
	vector_choose_nearest_player(object);
	object->parameter = 0u;
	object->state++;
}

/* Its entrance (state 1): runs its step. */
void goon_from_side_step(struct object *object)
{
	switch ((int8_t)(uint8_t)((uint32_t)object->action_step << 1))
	{
	case 0:
		goon_from_side_walk(object);
		return;
	case 2:
		goon_reach_floor(object);
		return;
	case 4:
		goon_wait_on_floor(object);
		return;
	}
}

/* Step 0: walks right (animation 81). */
void goon_from_side_walk(struct object *object)
{
	vector_choose_nearest_player(object);
	object->x_speed = 0x100;
	object->animation = 0x81u;
	object->action_step++;
}

/* Its state 0: a hidden goon, not counted among the stage's enemies yet, with the x the scroll must
   bring it in at and its wait on the floor from goon_run_in_starts; 1 health when its parameter's bit 0
   is clear. */
void goon_run_in_set_up(struct object *object)
{
	uint16_t goon_run_in_start = 0;
	uint16_t scaled_trigger_x = 0;

	vector_goon_setup(object);
	object->flags = 4u;
	object->floor_z = 0u;
	if ((object->parameter & 1u) == 0u)
		object->vitality = 1u;
	goon_run_in_start = goon_run_in_starts_ADDRESS + (int8_t)((uint32_t)object->parameter << 1);
	scaled_trigger_x = (uint32_t)GOON_RUN_IN_START(goon_run_in_start)->trigger_x << 4;
	object->goon.trigger_x = scaled_trigger_x;
	object->timer = GOON_RUN_IN_START(goon_run_in_start)->floor_wait;
	object->attributes = (object->attributes & 0x8Fu) | 0x20u;
	object->enemy_class = -1;
	object->entrance_pending = 0xFFu;
	object->parameter = 0u;
	object->state++;
}

/* Its entrance (state 1): runs its step. */
void goon_run_in_step(struct object *object)
{
	switch ((int8_t)(uint8_t)((uint32_t)object->action_step << 1))
	{
	case 0:
		goon_run_in_go(object);
		return;
	case 2:
		goon_reach_floor(object);
		return;
	case 4:
		goon_wait_on_floor(object);
		return;
	}
}

/* Step 0: once the scroll brings it left of its x, counted among the enemies, shown and running right
   (animation 82). */
void goon_run_in_go(struct object *object)
{
	uint16_t goon_x = 0;

	goon_x = object->x;
	if (object->goon.trigger_x <= goon_x)
		return;
	object->enemy_class = 1;
	object->entrance_pending = 0u;
	object->flags = 0x80u;
	vector_choose_nearest_player(object);
	object->x_speed = 0x200;
	object->animation = 0x82u;
	object->action_step++;
}

/* An entrance's step: once over floor, can be hit, behind the layers' front (priority 10), and goes on. */
void goon_reach_floor(struct object *object)
{
	uint32_t no_floor = 0;
	uint8_t floor_value = 0;
	uint16_t floor_cell = 0;

	floor_cell = 0u;
	vector_floor_at_offset(object, &floor_cell, &no_floor);
	floor_value = (uint8_t)(floor_cell >> 8);
	if ((int8_t)floor_value >= 0)
	{
		object->flags = 0xC0u;
		object->attributes = (object->attributes & 0xCFu) | 0x10u;
		object->action_step++;
	}
}

/* An entrance's last step: stops after its wait on the floor and goes to choosing. */
void goon_wait_on_floor(struct object *object)
{
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->x_speed = 0;
		object->state++;
	}
}

/* Its state 0: a hidden goon with a hat (animation A2) with the x the scroll must bring it in at and its
   wait from hat_goon_jump_in_starts. */
void hat_goon_jump_in_set_up(struct object *object)
{
	uint16_t hat_goon_jump_in_start = 0;
	uint16_t trigger_x = 0;

	hat_goon_set_up(object);
	object->animation = 0xA2u;
	object->attributes = (object->attributes & 0xCFu) | 0x20u;
	object->flags = 8u;
	object->entrance_pending++;
	object->enemy_class++;
	hat_goon_jump_in_start = hat_goon_jump_in_starts_ADDRESS + (int8_t)(((uint32_t)object->parameter << 1) << 1);
	trigger_x = HAT_GOON_JUMP_IN_START(hat_goon_jump_in_start)->trigger_x;
	object->hat_goon.trigger_x = trigger_x;
	object->hat_goon.entrance_wait = (((uint32_t)HAT_GOON_JUMP_IN_START(hat_goon_jump_in_start)->wait << 8u) | HAT_GOON_JUMP_IN_START(hat_goon_jump_in_start)->unused) >> 8;
	object->parameter = 0u;
	object->state++;
}

/* Its entrance (state 1): runs its step. */
void hat_goon_jump_in_step(struct object *object)
{
	switch ((int8_t)(uint8_t)((uint32_t)object->action_step << 1))
	{
	case 0:
		goon_wait_for_scroll(object);
		return;
	case 2:
		hat_goon_jump_in_show(object);
		return;
	case 4:
		hat_goon_jump_in_leap(object);
		return;
	case 6:
		hat_goon_jump_in_fly(object);
		return;
	case 8:
		goon_stop_and_fall(object);
		return;
	case 10:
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

/* Step 1: after its wait shown with animation A2. */
void hat_goon_jump_in_show(struct object *object)
{
	uint8_t entrance_wait = 0;

	entrance_wait = object->hat_goon.entrance_wait;
	object->hat_goon.entrance_wait = entrance_wait - 1u;
	if (entrance_wait == 1u)
	{
		object->entrance_pending = 0u;
		object->animation = 0xA2u;
		object->flags = 0x88u;
		object->action_step++;
	}
}

/* Step 2: at the animation's end leaps high (animation 84) toward its nearest player. */
void hat_goon_jump_in_leap(struct object *object)
{
	struct object *nearest_player = NULL;

	if ((object->animation_flags & 1u) == 0u)
		return;
	object->z_speed = 0x900;
	object->animation = 0x84u;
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
	uint16_t floor_cell = 0;

	object->y_speed = -0x200;
	vector_floor_ahead(object, &floor_cell, &no_floor);
	floor_value = (uint8_t)(floor_cell >> 8);
	ram.priority_bits = floor_value;
	if ((int8_t)floor_value < 0)
	{
		goon_fall_to_floor(object);
		return;
	}
	z = (((ram.priority_bits & 0xFu) << 1) << 1) << 1;
	if (object->z <= z)
	{
		goon_stop_and_fall(object);
		return;
	}
	object->floor_z = (object->floor_z & 0xFF00u) | (z & 0xFFu);
	ram.priority_bits &= 0x30u;
	object->attributes = (object->attributes & 0xCFu) | ram.priority_bits;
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
	uint32_t landed = 0;

	landed = vector_apply_gravity(object);
	if (landed)
	{
		object->x_speed = 0;
		object->flags = 0xC0u;
		object->state++;
	}
}

/* Its state 0: a goon with the floor's height under it and the x the scroll must bring it in at from
   goon_drop_xs. */
void goon_drop_set_up(struct object *object)
{
	uint32_t no_floor = 0;
	uint8_t floor_value = 0;
	uint16_t floor_cell = 0;
	uint16_t floor_height = 0, drop_x = 0;

	vector_goon_setup(object);
	floor_cell = 0u;
	vector_floor_at_offset(object, &floor_cell, &no_floor);
	floor_value = (uint8_t)(floor_cell >> 8);
	floor_height = (floor_value & 0xFu) << 3;
	object->floor_z = floor_height;
	object->flags = 0x80u;
	object->enemy_class++;
	drop_x = goon_drop_xs[(int8_t)((uint8_t)((uint32_t)object->parameter << 1)) / 2];
	object->goon.trigger_x = drop_x;
	object->parameter = 0u;
	object->state++;
}

/* Its entrance (state 1): runs its step. */
void goon_drop_step(struct object *object)
{
	switch ((int8_t)(uint8_t)((uint32_t)object->action_step << 1))
	{
	case 0:
		goon_wait_for_scroll(object);
		return;
	case 2:
		goon_drop_show(object);
		return;
	case 4:
		goon_stop_and_fall(object);
		return;
	case 6:
		goon_fall_to_floor(object);
		return;
	}
}

/* Step 1: shown, facing its nearest player, then falls. */
void goon_drop_show(struct object *object)
{
	struct object *nearest_player = NULL;

	object->flags = 0xC8u;
	nearest_player = vector_choose_nearest_player(object);
	vector_measure_target(object, nearest_player);
	object->action_step++;
}

/* Its state 0: a goon with an umbrella (animation A1) at the x umbrella_goon_xs gives, with the floor's
   height and priority under it. */
void umbrella_goon_float_down_set_up(struct object *object)
{
	uint32_t no_floor = 0;
	uint8_t floor_value = 0;
	uint16_t floor_cell = 0;
	uint16_t start_x = 0, floor_height = 0;

	umbrella_goon_set_up(object);
	object->animation = 0xA1u;
	object->flags = 0xC8u;
	object->enemy_class = 1;
	start_x = umbrella_goon_xs[(int8_t)((uint8_t)((uint32_t)object->parameter << 1)) / 2];
	object->x = start_x;
	floor_cell = 0u;
	vector_floor_at_offset(object, &floor_cell, &no_floor);
	floor_value = (uint8_t)(floor_cell >> 8);
	ram.priority_bits = floor_value & 0x30u;
	floor_height = (floor_value & 0xFu) << 3;
	object->floor_z = floor_height;
	object->attributes = (object->attributes & 0xCFu) | ram.priority_bits;
	object->timer = 1u;
	object->parameter = 0u;
	object->state++;
}

/* Its entrance (state 1): runs its step. */
void umbrella_goon_float_down_step(struct object *object)
{
	switch ((int8_t)(uint8_t)((uint32_t)object->action_step << 1))
	{
	case 0:
		umbrella_goon_float_down_face(object);
		return;
	case 2:
		umbrella_goon_float_down_fall(object);
		return;
	case 4:
		umbrella_goon_float_down_land(object);
		return;
	}
}

/* Step 0: after a frame faces its nearest player. */
void umbrella_goon_float_down_face(struct object *object)
{
	struct object *nearest_player = NULL;
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
		return;
	object->action_step++;
	nearest_player = vector_choose_nearest_player(object);
	vector_measure_target(object, nearest_player);
	vector_face_direction(object);
}

/* Step 1: floats down (a sixth of the gravity); landing, animation A2. */
void umbrella_goon_float_down_fall(struct object *object)
{
	uint32_t landed = 0;

	object->z_speed -= 0x10u;
	landed = vector_check_landing(object);
	if (landed)
	{
		object->animation = 0xA2u;
		object->action_step++;
	}
}

/* Step 2: goes to choosing. */
void umbrella_goon_float_down_land(struct object *object)
{
	object->state++;
}

/* Sets up a goon of kind B6 with behaviour 029CDF, its nearest player and the distances to it. */
void bomb_goon_set_up(struct object *object)
{
	uint16_t setup = 0;
	struct object *nearest_player = NULL;

	setup = bomb_goon_setup_ADDRESS;
	vector_object_setup(object, setup);
	object->attributes |= 0x40u;
	object->enemy_class = 1;
	nearest_player = vector_choose_nearest_player(object);
	vector_measure_target(object, nearest_player);
	object->behaviour = 0x7CDFu;
	object->retarget_time = 0x10u;
}

/* Its state 0: set up, weakened when its spawn says so, straight to choosing. */
void bomb_goon_start(struct object *object)
{
	bomb_goon_set_up(object);
	if (object->parameter != 0u)
		object->vitality = 1u;
	object->parameter = 0u;
	object->state = 2u;
}

/* Sets up a goon with a hat (kind 84, behaviour 029D37: it throws its hat from afar). */
void hat_goon_set_up(struct object *object)
{
	uint16_t setup = 0;
	struct object *nearest_player = NULL;

	setup = hat_goon_setup_ADDRESS;
	vector_object_setup(object, setup);
	object->attributes |= 0x40u;
	object->enemy_class = 1;
	nearest_player = vector_choose_nearest_player(object);
	vector_measure_target(object, nearest_player);
	object->behaviour = 0x7D37u;
	object->retarget_time = 0x10u;
}

/* Its state 0: set up, weakened when its spawn says so, straight to choosing. */
void hat_goon_start(struct object *object)
{
	hat_goon_set_up(object);
	if (object->parameter != 0u)
		object->vitality = 1u;
	object->parameter = 0u;
	object->state = 2u;
}

/* Sets the sprite attributes of the goons with an umbrella or a shovel: bit 7 and 6 in the low nibble,
   its priority and facing kept. */
void goon_set_armed_attributes(struct object *object)
{
	object->attributes = (object->attributes & 0x70u) | 0x86u;
}

/* Sets up a goon with an umbrella (kind 82, behaviour 029D8F). */
void umbrella_goon_set_up(struct object *object)
{
	uint16_t setup = 0;
	struct object *nearest_player = NULL;

	setup = umbrella_goon_setup_ADDRESS;
	vector_object_setup(object, setup);
	goon_set_armed_attributes(object);
	object->attributes |= 0x40u;
	object->enemy_class = 1;
	nearest_player = vector_choose_nearest_player(object);
	vector_measure_target(object, nearest_player);
	object->behaviour = 0x7D8Fu;
	object->retarget_time = 0x10u;
}

/* Its state 0: set up, weakened when its spawn says so, straight to choosing. */
void umbrella_goon_start(struct object *object)
{
	umbrella_goon_set_up(object);
	if (object->parameter != 0u)
		object->vitality = 1u;
	object->parameter = 0u;
	object->state = 2u;
}

/* Sets up a goon with a shovel (kind 83, behaviour 029DE7). */
void shovel_goon_set_up(struct object *object)
{
	uint16_t setup = 0;
	struct object *nearest_player = NULL;

	setup = shovel_goon_setup_ADDRESS;
	vector_object_setup(object, setup);
	goon_set_armed_attributes(object);
	object->attributes |= 0x40u;
	object->enemy_class = 1;
	nearest_player = vector_choose_nearest_player(object);
	vector_measure_target(object, nearest_player);
	object->behaviour = 0x7DE7u;
	object->retarget_time = 0x10u;
}

/* Its state 0: set up, weakened when its spawn says so, straight to choosing. */
void shovel_goon_start(struct object *object)
{
	shovel_goon_set_up(object);
	if (object->parameter != 0u)
		object->vitality = 1u;
	object->parameter = 0u;
	object->state = 2u;
}

/* Its state 0: a goon with 1 health (animation B3) running in toward the middle for the frames its spawn
   gives. */
void goon_bomb_run_in_set_up(struct object *object)
{
	uint16_t goon_x = 0;

	vector_goon_setup(object);
	object->vitality = 1u;
	object->animation = 0xB3u;
	object->timer = object->parameter;
	object->retarget_time = 0x10u;
	object->parameter = 0u;
	object->state++;
	object->x_speed = 0x200;
	goon_x = object->x;
	if (goon_x >= 0xE0u)
		object->x_speed = 0u - object->x_speed;
	face_movement(object);
}

/* Its entrance (state 1): runs its step. */
void goon_bomb_run_in_step(struct object *object)
{
	switch ((int8_t)(uint8_t)((uint32_t)object->action_step << 1))
	{
	case 0:
		goon_bomb_run_in_stop(object);
		return;
	case 2:
		goon_bomb_run_in_throw(object);
		return;
	case 4:
		goon_bomb_run_in_end(object);
		return;
	}
}

/* Step 0: after its run stops (animation A9) facing its nearest player. */
void goon_bomb_run_in_stop(struct object *object)
{
	struct object *nearest_player = NULL;
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
		return;
	object->x_speed = 0;
	object->animation = 0xA9u;
	object->action_step++;
	nearest_player = vector_choose_nearest_player(object);
	vector_measure_target(object, nearest_player);
	face_target(object);
}

/* Step 1: at the animation's event throws a bomb. */
void goon_bomb_run_in_throw(struct object *object)
{
	uint32_t child_placed = 0;
	uint16_t child_object = 0;
	struct object *ignored16 = OBJECT(0u);

	if ((object->animation_flags & 2u) == 0u)
		return;
	leftover_y = goon_bomb_run_in_throw_child_ADDRESS;
	child_object = goon_bomb_run_in_throw_child_ADDRESS;
	spawn_list_2_child(object, child_object, &ignored16, &child_placed);
	object->action_step++;
}

/* Step 2: at the animation's end goes to choosing. */
void goon_bomb_run_in_end(struct object *object)
{
	if (object->animation_flags & 1u)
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
	uint16_t start_x = 0;

	start_x = goon_jump_in_xs[(int8_t)((uint8_t)((uint32_t)object->parameter << 1)) / 2];
	object->x = start_x;
	if ((int8_t)object->parameter < 0)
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

/* Shown running (animation 90) toward the middle, riding the cemetery's ground (z speed the scroll's
   speed); then its entrance. */
void goon_jump_in_run(struct object *object)
{
	uint16_t goon_x = 0, ground_speed = 0;

	object->flags = 0x80u;
	object->attributes = (object->attributes & 0xCFu) | 0x20u;
	object->animation = 0x90u;
	object->x_speed = 0x200;
	goon_x = object->x;
	if (goon_x >= 0xE0u)
		object->x_speed = 0u - object->x_speed;
	object->state++;
	face_movement(object);
	ground_speed = ram.cemetery_scroll_speed;
	object->z_speed = ground_speed;
}

/* Its entrance (state 1): runs its step. */
void goon_jump_in_step(struct object *object)
{
	switch ((int8_t)(uint8_t)((uint32_t)object->action_step << 1))
	{
	case 0:
		goon_jump_in_leap(object);
		return;
	case 2:
		goon_jump_in_land(object);
		return;
	}
}

/* Step 0: rides the ground until there is floor in front of it, then leaps up (animation 84) onto it. */
void goon_jump_in_leap(struct object *object)
{
	uint32_t no_floor = 0;
	uint8_t floor_value = 0;
	uint16_t floor_cell = 0;
	uint16_t ground_speed = 0;

	vector_floor_ahead_x(object, &floor_cell, &no_floor);
	floor_value = (uint8_t)(floor_cell >> 8);
	object->floor_cell = floor_value;
	if ((int8_t)floor_value < 0)
	{
		ground_speed = ram.cemetery_scroll_speed;
		object->z_speed = ground_speed;
		return;
	}
	object->floor_z = (object->floor_z & 0xFF00u) | ((((floor_value & 0xFu) << 1) << 1) << 1 & 0xFFu);
	object->attributes = (object->attributes & 0xCFu) | 0x10u;
	object->z_speed = 0x400;
	object->flags = 0x88u;
	object->animation = 0x84u;
	object->action_step++;
}

/* Step 1: falls with gravity; landing, can be hit, takes its nearest player and goes to choosing. */
void goon_jump_in_land(struct object *object)
{
	uint32_t landed = 0;

	landed = vector_apply_gravity(object);
	if (landed == 0u)
		return;
	object->flags = 0xC0u;
	vector_choose_nearest_player(object);
	object->state = 2u;
}

/* Its state 0: a goon (hit box 7F7B, animation 86) at the x goon_from_below_xs gives, 128 under the
   floor, riding the cemetery's ground. */
void goon_from_below_set_up(struct object *object)
{
	uint16_t start_x = 0, goon_x = 0, ground_speed = 0;

	start_x = goon_from_below_xs[(int8_t)((uint8_t)((uint32_t)object->parameter << 1)) / 2];
	object->x = start_x;
	object->parameter = 0u;
	object->z = 0xFF80u;
	vector_goon_setup(object);
	leftover_y = goon_from_below_entrance_box_ADDRESS;
	vector_set_hit_box(object);
	object->attributes = 0x20u;
	object->animation = 0x86u;
	object->floor_z = 0u;
	goon_x = object->x;
	if (goon_x >= 0xE0u)
		object->attributes |= 0x40u;
	ground_speed = ram.cemetery_scroll_speed;
	object->z_speed = ground_speed;
	object->state++;
}

/* Its entrance (state 1): runs its step. */
void goon_from_below_step(struct object *object)
{
	switch ((int8_t)(uint8_t)((uint32_t)object->action_step << 1))
	{
	case 0:
		goon_from_below_leap(object);
		return;
	case 2:
		goon_from_below_land(object);
		return;
	}
}

/* Step 0: rides the ground until it is up through the floor, then leaps out (animation 84) forward. */
void goon_from_below_leap(struct object *object)
{
	uint8_t z_high = 0, z_low = 0;
	uint16_t z = 0, ground_speed = 0;

	z = object->z;
	z_low = (uint8_t)z;
	z_high = (uint8_t)(z >> 8);
	if ((int16_t)z < 0 || (uint16_t)(((uint32_t)z_high << 8) | (z_low & 0xFFu)) < 0u)
	{
		ground_speed = ram.cemetery_scroll_speed;
		object->z_speed = ground_speed;
		return;
	}
	object->attributes = (object->attributes & 0xCFu) | 0x10u;
	object->z_speed = 0x400;
	object->x_speed = 0x200;
	if ((object->attributes & 0x40u) != 0u)
		object->x_speed = 0u - object->x_speed;
	object->flags = 0x88u;
	object->animation = 0x84u;
	object->action_step++;
}

/* Step 1: falls with gravity; landing, can be hit with its body's hit box, takes its nearest player and
   goes to choosing. */
void goon_from_below_land(struct object *object)
{
	uint32_t landed = 0;

	landed = vector_apply_gravity(object);
	if (landed == 0u)
		return;
	object->flags = 0xC0u;
	leftover_y = goon_from_below_body_box_ADDRESS;
	vector_set_hit_box(object);
	vector_choose_nearest_player(object);
	object->state = 2u;
}

/* Its state 0: a goon with an umbrella (animation A1) at the x cemetery_umbrella_goon_xs gives, 1 health
   with its spawn's bit 7, facing its target. */
void cemetery_umbrella_goon_set_up(struct object *object)
{
	struct object *target = NULL;
	uint16_t start_x = 0;

	start_x = cemetery_umbrella_goon_xs[(int8_t)((uint8_t)((uint32_t)object->parameter << 1)) / 2];
	object->x = start_x;
	umbrella_goon_set_up(object);
	object->flags = 0x88u;
	object->floor_z = 0u;
	object->animation = 0xA1u;
	object->timer = 1u;
	if ((int8_t)object->parameter < 0)
		object->vitality = 1u;
	object->parameter = 0u;
	object->state++;
	target = OBJECT(object->target);
	vector_measure_target(object, target);
	vector_face_direction(object);
}

/* Its entrance (state 1): floats down (a sixth of the gravity); landing, can be hit, animation A2, and
   goes to choosing. */
void cemetery_umbrella_goon_float_down(struct object *object)
{
	uint32_t landed = 0;
	uint16_t z_speed = 0, falling_z_speed = 0;

	z_speed = object->z_speed;
	falling_z_speed = z_speed - 0x10u;
	object->z_speed = falling_z_speed;
	landed = vector_check_landing(object);
	if (landed)
	{
		object->flags = 0xC0u;
		object->animation = 0xA2u;
		object->state++;
	}
}
