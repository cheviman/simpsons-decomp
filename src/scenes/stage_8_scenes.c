/**
 *    Name:        scenes/stage_8_scenes.c
 *    Description: stage 8's opening and the scene after its last boss
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Stage 8's opening: stops the sound, loads its colours and clears the screen. */
void stage_8_start_set_up(void)
{
	vector_queue_job(0u);
	vector_queue_sound_always(0u);
	ram.palette_request_kind = PALETTE_REQUEST_SETS;
	vector_palette_request(0xE91u);
	vector_set_scroll_x(0xFFF0u);
	ram.layer_b_scroll_x = 0u;
	vector_set_scroll_y(0u);
	ram.layer_b_scroll_y = 0x100u;
	ram.layer_b_edges_on = 1u;
	ram.layer_rows_on = 1u;
	vector_clear_objects();
	vector_clear_sprites();
	ram.scene_state++;
}

/* Stage 8's opening: draws the power plant's first area, puts the helicopter objects, a doors and rubble
   object and the players who played, then starts the area clear tune. */
void stage_8_start_show(void)
{
	struct object *object = NULL;

	if (ram.layer_clear_pending != 0u)
		return;
	blank_screen();
	ram.map_scene = MAP_STAGE_8;
	ram.map_area = 0u;
	vector_set_layer_modes();
	vector_draw_layer_strips(0u, 0x26u);
	vector_draw_layer_strips(1u, 0x26u);
	show_screen();
	scene_put_placement(NULL, 0x2Eu);
	scene_put_placement(NULL, 0x2Fu);
	object = scene_put_placement(NULL, 0x30u);
	object->flags |= OBJECT_IN_AIR;
	object->shadow_player = 1u;
	scene_put_placement(NULL, 0x31u);
	object = scene_put_placement(NULL, 0x32u);
	object->attributes = OBJECT_PRIORITY_1;
	ram.rider_bits = ram.players_present;
	ram.rider_kind = 0x2Au;
	for (ram.scene_riders_left = 4u; ram.scene_riders_left != 0u; ram.scene_riders_left--)
	{
		if ((ram.rider_bits & 1u) != 0u)
		{
			object = scene_put_placement(NULL, ram.rider_kind);
			object->flags |= OBJECT_IN_AIR;
			object->action = ram.scene_riders_left * 0x10u + 0x10u;
		}
		ram.rider_bits >>= 1;
		ram.rider_kind++;
	}
	vector_queue_sound(SONG_AREA_CLEAR);
	ram.scene_layer_b_speed = 0x400;
	ram.scene_state++;
}

/* Stage 8's opening: the view goes down, slowing, the players with it; at the bottom one of the objects
   aboard turns into Smithers and jumps out. */
void stage_8_start_descend(void)
{
	int16_t descent_speed = 0;
	struct object *object = NULL;
	uint32_t moved_layer_b_y = 0;

	stage_8_start_run_players();
	descent_speed = ram.scene_layer_b_speed - 9u;
	if (descent_speed <= 9)
		descent_speed = 9;
	ram.scene_layer_b_speed = descent_speed;
	moved_layer_b_y = ((ram.layer_b_scroll_y << 8) | ram.layer_b_scroll_y_fraction) - (uint16_t)descent_speed;
	ram.layer_b_scroll_y = moved_layer_b_y >> 8;
	ram.layer_b_scroll_y_fraction = moved_layer_b_y;
	if ((int16_t)(moved_layer_b_y >> 8) <= 0x20)
	{
		OBJECT_NUMBER(26)->kind = KIND_SMITHERS;
		OBJECT_NUMBER(26)->animation = ANIMATION_RESTART | 3u;
		OBJECT_NUMBER(26)->x_speed = 0x300;
		OBJECT_NUMBER(26)->z_speed = 0x200;
		ram.scene_wait = 0x80u;
		ram.layer_b_scroll_y = 0x20u;
		ram.layer_b_scroll_y_fraction = 0u;
		ram.scene_state++;
	}
	object = OBJECT_NUMBER(26);
	for (ram.scene_objects_left = 4u; ram.scene_objects_left != 0u; ram.scene_objects_left--)
	{
		object->z_speed = -ram.scene_layer_b_speed;
		object = AFTER(object, 1);
	}
}

/* Stage 8's opening: the descent is over. */
void stage_8_start_stop(void)
{
	struct object *object = NULL;

	object = OBJECT_NUMBER(27);
	for (ram.scene_objects_left = 3u; ram.scene_objects_left != 0u; ram.scene_objects_left--)
	{
		object->z_speed = 0u;
		object = AFTER(object, 1);
	}
	stage_8_start_run_players();
	ram.scene_state++;
}

/* Stage 8's opening: Smithers lands with a sound and starts to run. */
void stage_8_start_landing(void)
{
	struct object *object = NULL;

	object = OBJECT_NUMBER(26);
	vector_apply_gravity(object);
	if (object->z > 0x38)
		return;
	object->animation = ANIMATION_RESTART | 1u;
	object->z_speed = 0;
	vector_queue_sound(SOUND_DOOR_OPENS);
	OBJECT_NUMBER(30)->flags = OBJECT_FREE;
	object->animation = ANIMATION_RESTART | 1u;
	ram.scene_state++;
}

/* Stage 8's opening: Smithers runs off the screen. */
void stage_8_start_run_off(void)
{
	struct object *object = NULL;

	stage_8_start_run_players();
	object = OBJECT_NUMBER(26);
	if ((int16_t)OBJECT_NUMBER(26)->x >= 0x150)
	{
		ram.scene_wait = 0x80u;
		object->flags = OBJECT_FREE;
		ram.scene_state++;
	}
}

/* Stage 8's opening: runs the players for the last 128 frames, then ends the scene. */
void stage_8_start_wait_end(void)
{
	if (--ram.scene_wait != 0u)
	{
		stage_8_start_run_players();
		return;
	}
	stage_8_start_finish();
}

/* Stage 8's opening is over: the scene's variables, the sound and the objects cleared. */
void stage_8_start_finish(void)
{
	fill_bytes(ADDRESS(&ram.scene_state), 0u, 0x20u);
	vector_queue_sound(SOUND_STOP);
	vector_clear_objects();
	ram.scene_running = 0u;
}

/* Stage 8's opening: runs the players' objects by their state. */
void stage_8_start_run_players(void)
{
	struct object *object = NULL;
	uint8_t players_to_run = 0;

	object = OBJECT_NUMBER(22);
	for (players_to_run = 0u; players_to_run < 4u; players_to_run++)
	{
		if ((object->flags & 0x80u) != 0u)
		{
			switch (object->state & 0x7Fu)
			{
			case STAGE_8_START_PLAYER_RIDE:
				stage_8_start_player_ride(object);
				break;
			case STAGE_8_START_PLAYER_DROP:
				stage_8_start_player_drop(object);
				break;
			case STAGE_8_START_PLAYER_LOOK:
				stage_8_start_player_look(object);
				break;
			case STAGE_8_START_PLAYER_TURN:
				stage_8_start_player_turn(object);
				break;
			case STAGE_8_START_PLAYER_RUN:
				stage_8_start_player_run(object);
				break;
			case STAGE_8_START_PLAYER_GONE:
				stage_8_start_player_gone(object);
				break;
			}
		}
		object = AFTER(object, 1);
	}
}

/* Stage 8's opening: a player comes down with the view. */
void stage_8_start_player_ride(struct object *object)
{
	if (object->z > 0xBF)
	{
		object->z_speed = -ram.scene_layer_b_speed;
		return;
	}
	object->animation = ANIMATION_RESTART | 0x17u;
	object->z_speed = 0;
	object->state++;
}

/* Stage 8's opening: a player drops to the floor and says something. */
void stage_8_start_player_drop(struct object *object)
{
	vector_apply_gravity(object);
	if (object->z > 0x38)
		return;
	object->animation = ANIMATION_RESTART | 0x54u;
	object->z_speed = 0;
	vector_queue_sound(object->kind + 0x3F24u);
	object->state++;
}

/* Stage 8's opening: a player looks around. */
void stage_8_start_player_look(struct object *object)
{
	if (object->frame == 3u)
	{
		object->animation = ANIMATION_RESTART | 0x5Fu;
		object->action_step = 0x60u;
		object->state++;
	}
}

/* Stage 8's opening: a player turns after 96 frames. */
void stage_8_start_player_turn(struct object *object)
{
	if (--object->action_step == 0u)
	{
		object->animation = ANIMATION_RESTART | 0x5Cu;
		object->state++;
	}
}

/* Stage 8's opening: a player runs off to the right. */
void stage_8_start_player_run(struct object *object)
{
	if ((object->animation_flags & ANIMATION_ENDED) != 0u)
	{
		object->animation = ANIMATION_RESTART | 1u;
		object->x_speed = 0x300;
		object->attributes = 0u;
		object->state++;
	}
}

/* Stage 8's opening: a player past the right edge is gone. */
void stage_8_start_player_gone(struct object *object)
{
	if ((int16_t)object->x >= 0x150)
		object->flags = OBJECT_FREE;
}

/* The scene after stage 8's last boss: stops the sound, clears the tiles, loads its colours and clears
   the screen. */
void stage_8_end_set_up(void)
{
	vector_queue_job(0u);
	vector_queue_sound_always(0u);
	fill_bytes(palette_jobs, 0u, 0x200u);
	ram.palette_request_kind = PALETTE_REQUEST_SETS;
	vector_palette_request(0xE8Fu);
	vector_set_scroll_x(0xFFF0u);
	vector_set_scroll_y(0u);
	vector_clear_objects();
	vector_clear_sprites();
	ram.scene_state++;
}

/* The scene after stage 8's last boss: draws the power plant's third area with a doors and rubble object
   and starts the area clear tune. */
void stage_8_end_show(void)
{
	struct object *object = NULL;

	if (ram.layer_clear_pending != 0u)
		return;
	blank_screen();
	ram.map_scene = MAP_STAGE_8;
	ram.map_area = 2u;
	vector_set_layer_modes();
	vector_draw_layer_strips(0u, 0x26u);
	vector_draw_layer_strips(1u, 0x26u);
	object = scene_put_placement(NULL, 0x23u);
	object->attributes = OBJECT_PRIORITY_1;
	show_screen();
	vector_queue_sound(SONG_AREA_CLEAR);
	ram.scene_wait = 0x30u;
	ram.scene_state++;
}

/* The scene after stage 8's last boss: holds the picture of the doors and rubble object for a while. */
void stage_8_end_hold(void)
{
	OBJECT_NUMBER(8)->animation_flags |= ANIMATION_HELD;
	if (--ram.scene_wait == 0u)
	{
		ram.scene_wait = 0x60u;
		ram.scene_state++;
	}
}

/* The scene after stage 8's last boss: moves layer B and clears the objects. */
void stage_8_end_switch_view(void)
{
	blank_screen();
	ram.layer_b_scroll_x = 0x120u;
	ram.layer_b_last_scroll_x = 0x120u;
	ram.layer_b_offset_x = 0u;
	vector_draw_layer_strips(1u, 0x26u);
	vector_clear_objects();
	ram.scene_wait = 0x60u;
	clear_child_objects();
	ram.scene_state++;
}

/* The scene after stage 8's last boss: after a wait, redraws the view with the doors and rubble objects
   in it. */
void stage_8_end_show_rubble(void)
{
	show_screen();
	if (--ram.scene_wait != 0u)
		return;
	blank_screen();
	ram.layer_b_scroll_x = 0xFFF0u;
	ram.layer_b_last_scroll_x = 0xFFF0u;
	ram.layer_b_offset_x = 0u;
	vector_draw_layer_strips(1u, 0x26u);
	vector_clear_objects();
	scene_put_placement(NULL, 0x24u);
	scene_put_placement(NULL, 0x25u);
	scene_put_placement(NULL, 0x26u);
	ram.scene_wait = 0x100u;
	ram.scene_state++;
}

/* The scene after stage 8's last boss: back where the fight ended, Maggie, Mr. Burns and the family: one
   player who played picked at random to get Maggie, the others walking in. */
void stage_8_end_reunion(void)
{
	uint8_t count = 0, present = 0, shifts = 0;
	struct object *object = NULL;

	show_screen();
	if (--ram.scene_wait != 0u)
	{
		OBJECT_NUMBER(9)->flags = OBJECT_FREE;
		if ((ram.frame_count & 0x20u) != 0u)
			OBJECT_NUMBER(9)->flags = OBJECT_SHOWN;
		OBJECT_NUMBER(9)->animation_flags = OBJECT_NUMBER(9)->flags;
		if ((ram.frame_count & 0x1Fu) == 0u)
			vector_queue_sound(SOUND_MAGGIE);
		return;
	}
	clear_child_objects();
	ram.layer_a_scroll_x = ram.reunion_camera_x;
	ram.layer_b_scroll_x = ram.layer_a_scroll_x;
	ram.layer_a_scroll_y = ram.reunion_camera_y;
	ram.layer_b_scroll_y = ram.layer_a_scroll_y;
	ram.palette_request_kind = PALETTE_REQUEST_SETS;
	vector_palette_request(0x880u);
	ram.palette_request_kind = PALETTE_REQUEST_SETS;
	vector_palette_request(0xF8Eu);
	blank_screen();
	ram.map_scene = MAP_STAGE_8;
	ram.map_area = 1u;
	vector_set_layer_modes();
	vector_draw_layer_strips(0u, 0x2Cu);
	vector_clear_layer_b();
	show_screen();
	shifts = ram.maggie_rescuer >> 4;
	if (shifts != 0u)
	{
		ram.maggie_rescuer = 1u;
		while (shifts != 0u)
		{
			ram.maggie_rescuer <<= 1;
			shifts--;
		}
	}
	else
	{
		present = ram.players_present;
		ram.reunion_player = 1u;
		for (count = 0u; count < 4u; count++)
		{
			if ((present & ram.reunion_player) != 0u)
				break;
			ram.reunion_player <<= 1;
		}
		ram.maggie_rescuer = present & ram.reunion_player;
	}
	ram.reunion_player_bits = ram.players_present;
	ram.reunion_standing_x = 0x60u;
	ram.reunion_walker_x = 0xFE80u;
	ram.reunion_walker_stop_offset = 0xFFE0u;
	object = OBJECT_NUMBER(22);
	for (ram.reunion_player = 0u; ram.reunion_player < 4u; ram.reunion_player++)
	{
		if ((ram.reunion_player_bits & 1u) == 0u)
		{
			object->flags = OBJECT_SHOWN;
			object->kind = ram.reunion_player;
			object->animation = ANIMATION_RESTART;
			object->x = ram.reunion_spot_x + ram.reunion_walker_x;
			object->y = ram.reunion_spot_y - 0x10u;
			ram.reunion_walker_x -= 0x20u;
			ram.reunion_walker_stop_offset += 0x20u;
			object->stage_8_end.stop_offset = ram.reunion_walker_stop_offset;
			object->type = -0xC;
			object->state = 1u;
		}
		else if ((ram.maggie_rescuer & 1u) != 0u)
		{
			ram.maggie_rescuer = 0u;
			object->flags = OBJECT_SHOWN;
			object->kind = ram.reunion_player;
			object->animation = ANIMATION_RESTART;
			object->x = ram.reunion_spot_x + 0x70u;
			object->y = ram.reunion_spot_y - 0xEu;
			object->attributes = OBJECT_FACES_LEFT;
			object->type = -0xC;
			object->state = 2u;
		}
		else
		{
			object->flags = OBJECT_SHOWN;
			object->kind = ram.reunion_player;
			object->animation = ANIMATION_RESTART | 0x1Eu;
			object->x = ram.reunion_spot_x + ram.reunion_standing_x;
			object->y = ram.reunion_spot_y + 0x10u;
			ram.reunion_standing_x -= 0x20u;
			object->attributes = OBJECT_FACES_LEFT;
			object->type = -0xC;
			object->state = 0u;
		}
		object->stage_8_end.actor_player = ram.reunion_player;
		object = AFTER(object, 1);
		ram.maggie_rescuer >>= 1;
		ram.reunion_player_bits >>= 1;
	}
	if ((ram.players_present & 0xFu) == 0xFu)
	{
		ram.reunion_player = 0x81u;
		ram.reunion_walker_stop_offset = 0u;
		ram.reunion_walker_x = 0xFE80u;
		for (ram.reunion_player_bits = 2u; ram.reunion_player_bits != 0u; ram.reunion_player_bits--)
		{
			object->flags = OBJECT_SHOWN;
			object->kind = KIND_PATTY_AND_SELMA;
			object->animation = ram.reunion_player;
			ram.reunion_player++;
			ram.reunion_player++;
			object->x = ram.reunion_spot_x + ram.reunion_walker_x;
			object->y = ram.reunion_spot_y + 0x10u;
			ram.reunion_walker_x -= 0x20u;
			ram.reunion_walker_stop_offset += 0x20u;
			object->stage_8_end.stop_offset = ram.reunion_walker_stop_offset;
			object->type = -0xC;
			object->state = 3u;
			object = AFTER(object, 1);
		}
		object->flags = OBJECT_SHOWN;
		object->kind = KIND_GRANDPA;
		object->animation = ANIMATION_RESTART | 1u;
		object->x = ram.reunion_spot_x - 0x180u;
		object->y = ram.reunion_spot_y + 0x10u;
		object->stage_8_end.stop_offset = ram.reunion_walker_stop_offset + 0x20u;
		object->type = -0xC;
		object->state = 4u;
	}
	OBJECT_NUMBER(29)->flags = OBJECT_SHOWN;
	OBJECT_NUMBER(29)->kind = KIND_MAGGIE;
	OBJECT_NUMBER(29)->animation = ANIMATION_RESTART | 6u;
	OBJECT_NUMBER(29)->attributes = OBJECT_FACES_LEFT;
	OBJECT_NUMBER(29)->x = ram.reunion_spot_x + 0x60u;
	OBJECT_NUMBER(29)->y = ram.reunion_spot_y - 0x10u;
	OBJECT_NUMBER(29)->type = -0xC;
	OBJECT_NUMBER(30)->flags = OBJECT_SHOWN;
	OBJECT_NUMBER(30)->kind = KIND_MR_BURNS;
	OBJECT_NUMBER(30)->animation = ANIMATION_RESTART | 3u;
	OBJECT_NUMBER(30)->attributes = OBJECT_FACES_LEFT;
	OBJECT_NUMBER(30)->x = ram.reunion_spot_x;
	OBJECT_NUMBER(30)->y = ram.reunion_spot_y;
	OBJECT_NUMBER(30)->type = -0xC;
	ram.scene_wait = 0x1C0u;
	ram.scene_state++;
}

/* The scene after stage 8's last boss: runs each actor by its state; when the time is up, moves to the
   power plant's fourth area with the ending music. */
void stage_8_end_run_family(void)
{
	struct object *object = NULL;
	uint8_t actors_to_run = 0;

	if (--ram.scene_wait != 0u)
	{
		object = OBJECT_NUMBER(22);
		for (actors_to_run = 0u; actors_to_run < 7u; actors_to_run++)
		{
			switch (object->state & 0x7Fu)
			{
			case STAGE_8_END_ACTOR_REST:
				stage_8_end_actor_rest();
				break;
			case STAGE_8_END_WALKER:
				stage_8_end_walker(object);
				break;
			case STAGE_8_END_MAGGIE_TAKER:
				stage_8_end_maggie_taker(object);
				break;
			case STAGE_8_END_EXTRA:
				stage_8_end_extra(object);
				break;
			case STAGE_8_END_SLOW_EXTRA:
				stage_8_end_slow_extra(object);
				break;
			}
			object = AFTER(object, 1);
		}
		return;
	}
	ram.scene_wait = 0xC0u;
	vector_clear_list_1_objects();
	vector_set_scroll_x(0xFFF0u);
	vector_set_scroll_y(0u);
	ram.palette_request_kind = PALETTE_REQUEST_SETS;
	vector_palette_request(0xE8Fu);
	ram.map_scene = MAP_STAGE_8;
	ram.map_area = 3u;
	vector_set_layer_modes();
	blank_screen();
	vector_draw_layer_strips(0u, 0x26u);
	vector_draw_layer_strips(1u, 0x26u);
	vector_clear_objects();
	scene_put_placement(NULL, 0x27u);
	ram.scene_wait = 0x140u;
	ram.palette_request_kind = PALETTE_REQUEST_EFFECT;
	vector_palette_request(0x39u);
	vector_queue_sound(SONG_ENDING);
	ram.scene_wait = 0x140u;
	ram.scene_state++;
}

/* The scene after stage 8's last boss: an actor that does nothing. */
void stage_8_end_actor_rest(void)
{
}

/* The scene after stage 8's last boss: a player walking in, by its step. */
void stage_8_end_walker(struct object *object)
{
	switch (object->action & 0x7Fu)
	{
	case STAGE_8_END_ACTOR_START:
		stage_8_end_actor_start(object);
		return;
	case STAGE_8_END_WALKER_GO:
		stage_8_end_walker_go(object);
		return;
	case STAGE_8_END_WALKER_ARRIVE:
		stage_8_end_walker_arrive(object);
		return;
	case STAGE_8_END_ACTOR_DONE:
		stage_8_end_actor_done();
		return;
	}
}

/* The scene after stage 8's last boss: an actor's 32-frame wait. */
void stage_8_end_actor_start(struct object *object)
{
	object->stage_8_end.actor_wait = 0x20u;
	object->action++;
}

/* The scene after stage 8's last boss: after the wait, the player runs in. */
void stage_8_end_walker_go(struct object *object)
{
	if (--object->stage_8_end.actor_wait == 0u)
	{
		object->x_speed = 0x300;
		object->animation = ANIMATION_RESTART | 1u;
		object->action++;
	}
}

/* The scene after stage 8's last boss: the player stops by Maggie with a shout. */
void stage_8_end_walker_arrive(struct object *object)
{
	int16_t past_spot = 0;

	past_spot = object->x + object->stage_8_end.stop_offset - ram.reunion_spot_x;
	if (past_spot < 0 || past_spot < 0x20)
		return;
	vector_queue_sound(object->stage_8_end.actor_player + 0x3F08u);
	object->x_speed = 0;
	object->animation = ANIMATION_RESTART | 0x1Eu;
	object->action++;
}

/* The scene after stage 8's last boss: an actor that has finished. */
void stage_8_end_actor_done(void)
{
}

/* The scene after stage 8's last boss: an extra character walking in, by its step. */
void stage_8_end_extra(struct object *object)
{
	switch (object->action & 0x7Fu)
	{
	case STAGE_8_END_ACTOR_START:
		stage_8_end_actor_start(object);
		return;
	case STAGE_8_END_EXTRA_GO:
		stage_8_end_extra_go(object);
		return;
	case STAGE_8_END_EXTRA_ARRIVE:
		stage_8_end_extra_arrive(object);
		return;
	case STAGE_8_END_ACTOR_DONE:
		stage_8_end_actor_done();
		return;
	}
}

/* The scene after stage 8's last boss: after the wait, the extra walks in. */
void stage_8_end_extra_go(struct object *object)
{
	if (--object->stage_8_end.actor_wait == 0u)
	{
		object->x_speed = 0x200;
		object->action++;
	}
}

/* The scene after stage 8's last boss: the extra stops by Maggie. */
void stage_8_end_extra_arrive(struct object *object)
{
	int16_t past_spot = 0;

	past_spot = object->x + object->stage_8_end.stop_offset - ram.reunion_spot_x;
	if (past_spot >= 0 && past_spot >= 0x20)
	{
		object->x_speed = 0;
		object->animation = (object->animation - 1u) | ANIMATION_RESTART;
		object->action++;
	}
}

/* The scene after stage 8's last boss: the slow extra walking in, by its step. */
void stage_8_end_slow_extra(struct object *object)
{
	switch (object->action & 0x7Fu)
	{
	case STAGE_8_END_ACTOR_START:
		stage_8_end_actor_start(object);
		return;
	case STAGE_8_END_SLOW_EXTRA_GO:
		stage_8_end_slow_extra_go(object);
		return;
	case STAGE_8_END_EXTRA_ARRIVE:
		stage_8_end_extra_arrive(object);
		return;
	case STAGE_8_END_ACTOR_DONE:
		stage_8_end_actor_done();
		return;
	}
}

/* The scene after stage 8's last boss: after the wait, the slow extra walks in. */
void stage_8_end_slow_extra_go(struct object *object)
{
	if (--object->stage_8_end.actor_wait == 0u)
	{
		object->x_speed = 0x100;
		object->action++;
	}
}

/* The scene after stage 8's last boss: the player picked to get Maggie, by its step. */
void stage_8_end_maggie_taker(struct object *object)
{
	switch (object->action & 0x7Fu)
	{
	case STAGE_8_END_TAKER_WAIT:
		stage_8_end_taker_wait(object);
		return;
	case STAGE_8_END_TAKE_MAGGIE:
		stage_8_end_take_maggie(object);
		return;
	case STAGE_8_END_HOLDING_MAGGIE:
		stage_8_end_holding_maggie(object);
		return;
	case STAGE_8_END_TAKER_DONE:
		stage_8_end_taker_done();
		return;
	}
}

/* The scene after stage 8's last boss: the picked player waits 128 frames. */
void stage_8_end_taker_wait(struct object *object)
{
	object->stage_8_end.actor_wait = 0x80u;
	object->action++;
}

/* The scene after stage 8's last boss: the picked player takes Maggie. */
void stage_8_end_take_maggie(struct object *object)
{
	if (--object->stage_8_end.actor_wait == 0u)
	{
		object->animation = ANIMATION_RESTART | 0x2Eu;
		object->action++;
	}
	if ((ram.frame_count & 0x1Fu) == 0u)
		vector_queue_sound(SOUND_MAGGIE);
}

/* The scene after stage 8's last boss: Maggie is in the player's arms (with two voices when all four
   played). */
void stage_8_end_holding_maggie(struct object *object)
{
	if ((object->animation_flags & ANIMATION_ENDED) == 0u)
		return;
	if (ram.players_present == 0xFu)
	{
		vector_queue_sound(VOICE_MAGGIE_HOMER);
		vector_queue_sound(VOICE_MAGGIE_BART);
	}
	OBJECT_NUMBER(29)->flags = OBJECT_FREE;
	object->action++;
}

/* The scene after stage 8's last boss: the picked player has finished. */
void stage_8_end_taker_done(void)
{
}

/* The scene after stage 8's last boss: waits in area 3, then it is over. */
void stage_8_end_finish(void)
{
	show_screen();
	if (--ram.scene_wait == 0u)
	{
		vector_clear_objects();
		ram.scene_running = 0u;
		return;
	}
	if ((ram.frame_count & 0x1Fu) == 0u)
		vector_queue_sound(SOUND_MAGGIE);
}

/* Unused: would blink an object by the frame count and play a sound every 32 frames. */
void unused_stage_8_end_blink(void)
{
	OBJECT_NUMBER(9)->flags = (ram.frame_count & 0x10u) << 3;
	OBJECT_NUMBER(9)->animation_flags = ANIMATION_DRAW_NOW;
	if ((ram.frame_count & 0x1Fu) == 0u)
		vector_queue_sound(SOUND_MAGGIE);
}
