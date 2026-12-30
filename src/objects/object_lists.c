/**
 *    Name:        objects/object_lists.c
 *    Description: the four object lists' dispatchers and the share of attackers per player
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Runs the enemies' list by type through enemy_banks and their handlers, after sharing out the attackers
   per player, counting the enemies again (last frame's count kept) and those of them in play (no
   entrance still to come), the count that holds off the HURRY UP. */
void run_enemies(void)
{
	uint8_t object_type = 0, state = 0;
	struct object *object = NULL;
	uint16_t type = 0;

	ram.window_bank = 0x1Au;
	select_data_bank(ram.window_bank);
	empty_object_handler_1a();
	share_out_attackers();
	ram.enemies_present_last_frame = ram.enemies_present;
	ram.enemies_present = 0u;
	ram.enemies_entered = 0u;
	ram.walk_delay_turn = 0u;
	object = OBJECT_NUMBER(14);
	do
	{
		if (object->flags > 1u)
		{
			type = (((uint8_t)object->type << 8) | object->state);
			object_type = (uint8_t)(type >> 8);
			state = type;
			ram.window_bank = enemy_banks[(int8_t)object_type];
			select_data_bank(ram.window_bank);
			object_type <<= 1;
			switch ((int8_t)object_type)
			{
			case 0:
				enemy_goon_run(object, state);
				break;
			case 2:
				hat_goon(object, state);
				break;
			case 4:
				fireman_goon_update(object, state);
				break;
			case 6:
				goon_close_grabber(object, state);
				break;
			case 8:
				object_does_nothing();
				break;
			case 10:
				krusty_balloon(object);
				break;
			case 12:
				hat_goon_waiting(object, state);
				break;
			case 14:
				one_eared_rabbit_update(object, state);
				break;
			case 16:
				umbrella_goon_float_down(object, state);
				break;
			case 18:
				clown_on_ball_update(object, state);
				break;
			case 20:
				umbrella_goon(object, state);
				break;
			case 22:
				bear_part(object);
				break;
			case 24:
				goon_striker(object, state);
				break;
			case 26:
				shovel_goon(object, state);
				break;
			case 28:
				fat_goon_update(object, state);
				break;
			case 30:
				kind_85_update(object, state);
				break;
			case 32:
				zombie_update(object, state);
				break;
			case 34:
				ghost_on_rope_update(object, state);
				break;
			case 36:
				fat_goon_thrower_update(object, state);
				break;
			case 38:
				fat_goon_drop_update(object, state);
				break;
			case 40:
				grabbing_zombie_update(object, state);
				break;
			case 42:
				goon_walk_in(object, state);
				break;
			case 44:
				goon_step_out(object, state);
				break;
			case 46:
				goon_run_in(object, state);
				break;
			case 48:
				hat_goon_jump_in(object, state);
				break;
			case 50:
				football_player(object);
				break;
			case 52:
				teacup_goon_update(object, state);
				break;
			case 54:
				shovel_goon_step_out(object, state);
				break;
			case 56:
				goon_from_timed_list(object, state);
				break;
			case 58:
				goon_delayed(object, state);
				break;
			case 60:
				goon_drop(object, state);
				break;
			case 62:
				wrestler_update(object, state);
				break;
			case 64:
				bear(object);
				break;
			case 66:
				woman_in_green_carrier_update(object, state);
				break;
			case 68:
				barney_bystander_update(object, state);
				break;
			case 70:
				wandering_zombie_update(object, state);
				break;
			case 72:
				belly_dancer_thrower_update(object, state);
				break;
			case 74:
				goon_rush_in(object, state);
				break;
			case 76:
				goon_from_back(object, state);
				break;
			case 78:
				hat_goon_run_across(object, state);
				break;
			case 80:
				fat_goon_walk_in_update(object, state);
				break;
			case 82:
				shovel_goon_rush_in(object, state);
				break;
			case 84:
				umbrella_goon_rush_in(object, state);
				break;
			case 86:
				goon_descent(object, state);
				break;
			case 88:
				fat_goon_delayed_update(object, state);
				break;
			case 90:
				fat_goon_from_back_update(object, state);
				break;
			case 92:
				goon_bomb_run_in(object, state);
				break;
			case 94:
				lumberjack_update(object, state);
				break;
			case 96:
				robot_update(object, state);
				break;
			case 98:
				gorilla_update(object, state);
				break;
			case 100:
				ninja_update(object, state);
				break;
			case 102:
				ninja_fighter_update(object, state);
				break;
			case 104:
				goon_striker_rush_in(object, state);
				break;
			case 106:
				fat_goon_descent_update(object, state);
				break;
			case 108:
				fat_goon_entrance_update(object, state);
				break;
			case 110:
				stage_7_boss_update(object);
				break;
			case 112:
				fat_goon_entrance_to_floor_update(object, state);
				break;
			case 114:
				goon_walk_up(object, state);
				break;
			case 116:
				fat_goon_waiting_update(object, state);
				break;
			case 118:
				bomb_goon(object, state);
				break;
			case 120:
				hat_goon_step_out(object, state);
				break;
			case 122:
				ninja_thrower_update(object, state);
				break;
			case 124:
				stage_3_boss(object);
				break;
			case 126:
				goon_from_side(object, state);
				break;
			case -54:
				unused_kind_b7_update(object, state);
				break;
			case -52:
				fat_goon_jumper_update(object, state);
				break;
			case -50:
				hat_goon_brawler(object, state);
				break;
			case -48:
				scripted_object(object);
				break;
			case -46:
				police_car_update(object, state);
				break;
			case -44:
				burns_held_part_run(object);
				break;
			case -42:
				goon_keeps_away(object, state);
				break;
			case -40:
				burns_robot_run(object);
				break;
			case -38:
				cemetery_umbrella_goon(object, state);
				break;
			case -36:
				goon_striker_jump_in(object, state);
				break;
			case -34:
				fat_goon_jump_in_update(object, state);
				break;
			case -32:
				fat_goon_from_below_update(object, state);
				break;
			case -30:
				goon_from_below(object, state);
				break;
			case -28:
				cloud_devil_update(object, state);
				break;
			case -26:
				goon_jump_in(object, state);
				break;
			case -24:
				goon_striker_from_side(object, state);
				break;
			case -22:
				knight_update(object, state);
				break;
			case -20:
				stage_8_boss_run(object);
				break;
			case -18:
				chain_holder_update(object, state);
				break;
			case -16:
				dreamland_boss_update(object, state);
				break;
			case -14:
				marge_cloud(object);
				break;
			case -12:
				fat_goon_puncher_update(object, state);
				break;
			case -10:
				fat_goon_grabber_update(object, state);
				break;
			case -8:
				flying_saxophone_update(object, state);
				break;
			case -6:
				donut_update(object, state);
				break;
			case -4:
				dreamland_boss_chain_head_update(object, state);
				break;
			case -2:
				dreamland_boss_chain_update(object, state);
				break;
			}
			if (object->enemy_class >= 0)
				ram.enemies_present++;
			if (object->entrance_pending == 0u)
				ram.enemies_entered++;
		}
		object = AFTER(object, 1);
	} while (ADDRESS(object) < ADDRESS(OBJECT_NUMBER(22)));
}

/* Runs list 1's objects by type through object_list_1_banks and their handlers, counting them. */
void run_list_1_objects(void)
{
	uint32_t type_high_bit = 0;
	uint8_t object_type = 0, state = 0;
	struct object *object = NULL;
	uint16_t type = 0;

	ram.list_1_objects_in_play = 0u;
	object = OBJECT_NUMBER(22);
	do
	{
		if (object->flags > 1u)
		{
			type = (((uint8_t)object->type << 8) | object->state);
			object_type = (uint8_t)(type >> 8);
			state = type;
			ram.window_bank = object_list_1_banks[(int8_t)object_type];
			select_data_bank(ram.window_bank);
			type_high_bit = (int8_t)object_type < 0;
			object_type <<= 1;
			switch ((int8_t)object_type)
			{
			case 0:
				obstacle_update(object, type_high_bit);
				break;
			case 2:
				throwable_update(object, type_high_bit);
				break;
			case 4:
				unused_homer_object_update(object, state);
				break;
			case 6:
				running_animal_update(object, state);
				break;
			case 8:
				fireman_goon_effect(object, state);
				break;
			case 10:
				platform_scenery_update(object, state);
				break;
			case 12:
				shaking_scenery_update(object, state);
				break;
			case 14:
				floor_blocker_update(object, state);
				break;
			case 16:
				woman_in_apron_update(object, state);
				break;
			case 18:
				rabbit_update(object, state);
				break;
			case 20:
				empty_object_type_0a_handler();
				break;
			case 22:
				door_kind_10_run(object, state);
				break;
			case 24:
				door_kind_0f_run(object, state);
				break;
			case 26:
				goon_balloon(object, state);
				break;
			case 28:
				bear_part(object);
				break;
			case 30:
				teacup_goon_ride_update(object, state);
				break;
			case 34:
				solid_scenery_update(object, state);
				break;
			case 36:
				car_doors_run(object, state);
				break;
			case 38:
				empty_object_type_13_handler();
				break;
			case 40:
				empty_object_type_14_handler();
				break;
			case 42:
				random_pose_figure_update(object, state);
				break;
			case 44:
				rising_scenery_update(object, state);
				break;
			case 46:
				tossed_obstacle_update(object, state);
				break;
			case 48:
				rising_zombie_update(object, state);
				break;
			case 50:
				empty_object_type_19();
				break;
			case 52:
				police_car_door_update(object, state);
				break;
			case 54:
				charging_scenery_update(object, state);
				break;
			case 56:
				bluebird_update(object, state);
				break;
			case 58:
				walking_kind_87_update(object, state);
				break;
			case 60:
				story_marker();
				break;
			case 62:
				moes_street_scenery_dropper_update(object, state);
				break;
			case 64:
				belly_dancer_watcher_update(object, state);
				break;
			case 66:
				moes_street_scenery_riser_update(object, state);
				break;
			case 68:
				moe_update(object, state);
				break;
			case 70:
				shaken_bit_update(object, state);
				break;
			case 72:
				empty_object_type_24_handler();
				break;
			case 74:
				looping_scenery_update(object, state);
				break;
			case 76:
				woman_in_apron_device_update(object, state);
				break;
			case 78:
				food_update(object, state);
				break;
			case 80:
				carried_obstacle_update(object, state);
				break;
			case 82:
				bystander_update(object, state);
				break;
			case 84:
				kid_in_sunglasses_run(object, state);
				break;
			case 86:
				gorge_rock_update(object, state);
				break;
			case 88:
				boulder_update(object, state);
				break;
			case 90:
				bouncing_throwable_update(object, state);
				break;
			case 92:
				bird_item_update(object, state);
				break;
			case 94:
				shaken_object_update(object, state);
				break;
			case 96:
				girl_with_food_update(object, state);
				break;
			case 98:
				krusty_balloon_shot(object);
				break;
			case 100:
				kent_brockman_update(object, state);
				break;
			case 102:
				robot_piece_update(object, state);
				break;
			case 104:
				descent_balloon_update(object, state);
				break;
			case 106:
				bear_boulder(object);
				break;
			case 108:
				bear_change_effect(object);
				break;
			case 110:
				stage_7_boss_helper_update(object);
				break;
			case 112:
				door_kind_12_run(object, state);
				break;
			case 114:
				goon_lift_update(object, state);
				break;
			case 116:
				goon_lift_part_update(object, state);
				break;
			case 118:
				unused_goon_update(object, state);
				break;
			case 120:
				caged_gorilla_update(object, state);
				break;
			case 122:
				prop_update(object, state);
				break;
			case 124:
				caged_gorilla_leaper_update(object, state);
				break;
			case 126:
				krustyland_bear_update(object, state);
				break;
			case -70:
				moe_spawner_update(object, state);
				break;
			case -68:
				donut_shot_update(object, state);
				break;
			case -66:
				cemetery_obstacle_update(object, state);
				break;
			case -64:
				heavy_obstacle_update(object, type_high_bit);
				break;
			case -62:
				timed_throwable_update(object, state);
				break;
			case -60:
				mr_burns_run(object, state);
				break;
			case -58:
				dreamland_boss_shadow_update(object, state);
				break;
			case -56:
				burns_tossed_part_run(object);
				break;
			case -54:
				burns_debris_run(object);
				break;
			case -52:
				burns_debris_run_e6(object);
				break;
			case -50:
				rescued_maggie_run(object, state);
				break;
			case -48:
				looping_scenery_leaving_update(object, state);
				break;
			case -46:
				scripted_object(object);
				break;
			case -44:
				boss_ball_trail_update(object, state);
				break;
			case -42:
				bleeding_gums_murphy_update(object, state);
				break;
			case -40:
				police_car_update(object, state);
				break;
			case -38:
				boss_door(object);
				break;
			case -36:
				poster_pair_update(object, state);
				break;
			case -34:
				poster_update(object, state);
				break;
			case -32:
				cemetery_piece_update(object, state);
				break;
			case -30:
				stage_8_boss_bomb_run(object);
				break;
			case -28:
				dreamland_obstacle_update(object, state);
				break;
			case -26:
				flying_saxophone_shot_update(object, state);
				break;
			case -24:
				object_does_nothing();
				break;
			case -22:
				robot_scrap_update(object, state);
				break;
			case -20:
				robot_spark_update(object, state);
				break;
			case -18:
				burger_eater_update(object, state);
				break;
			case -16:
				drink_vendor_update(object, state);
				break;
			case -14:
				item_carrier_update(object, state);
				break;
			case -12:
				sideshow_bob_update(object, state);
				break;
			case -10:
				bouncing_prop_update(object, state);
				break;
			case -8:
				item_update(object, state);
				break;
			case -6:
				krustyland_door_update(object, state);
				break;
			case -4:
				dreamland_boss_chain_head_update(object, state);
				break;
			case -2:
				dreamland_boss_chain_update(object, state);
				break;
			}
			ram.list_1_objects_in_play++;
		}
		object = AFTER(object, 1);
	} while (ADDRESS(object) < ADDRESS(OBJECT_NUMBER(32)));
}

/* Runs the child objects' list by type through child_object_banks and their handlers, counting them. */
void run_child_objects(void)
{
	uint8_t object_type = 0, state = 0;
	struct object *object = NULL;
	uint16_t type = 0;

	ram.child_objects_in_play = 0u;
	object = OBJECT_NUMBER(8);
	do
	{
		if (object->flags > 1u)
		{
			type = (((uint8_t)object->type << 8) | object->state);
			object_type = (uint8_t)(type >> 8);
			state = type;
			ram.window_bank = child_object_banks[(int8_t)object_type];
			select_data_bank(ram.window_bank);
			object_type <<= 1;
			switch ((int8_t)object_type)
			{
			case 0:
			case 68:
			case 70:
			case 72:
				object_does_nothing();
				break;
			case 2:
				bear_part(object);
				break;
			case 4:
				goon_hat_update(object, state);
				break;
			case 6:
				empty_child_type_03_handler();
				break;
			case 8:
				empty_child_type_04_handler();
				break;
			case 10:
				football_thrown(object);
				break;
			case 12:
				football_line_piece(object);
				break;
			case 14:
				story_extra_actor(object);
				break;
			case 16:
				hurry_up(object);
				break;
			case 18:
				clown_ball_update(object, state);
				break;
			case 20:
				fireman_goon_missile_update(object, state);
				break;
			case 22:
				teacup_goon_piece_update(object, state);
				break;
			case 24:
				story_noted_actor(object);
				break;
			case 26:
				scenery_debris_update(object, state);
				break;
			case 28:
				food_jump_out_update(object, state);
				break;
			case 30:
				story_follower(object);
				break;
			case 32:
				krusty_balloon_shot(object);
				break;
			case 34:
				spark_shot_update(object, state);
				break;
			case 36:
				dropped_food_update(object, state);
				break;
			case 38:
				fireman_goon_effect(object, state);
				break;
			case 40:
				story_extra_actor_2(object);
				break;
			case 42:
				story_extra_actor_3(object);
				break;
			case 44:
				goon_bomb(object, state);
				break;
			case 46:
				robot_part_update(object, state);
				break;
			case 48:
				buzzing_chaser_update(object, state);
				break;
			case 50:
				ninja_star_update(object, state);
				break;
			case 52:
				carried_item_update(object, state);
				break;
			case 56:
				boss_speech_balloon_run(object);
				break;
			case 58:
				stage_8_boss_bomb_run(object);
				break;
			case 60:
				teacup_goon_ride_arm_update(object, state);
				break;
			case 62:
				boss_door_stage_8(object);
				break;
			case 64:
				boss_ball_update(object, state);
				break;
			case 66:
				burns_breakout_run(object);
				break;
			case 74:
				burns_shot_run(object);
				break;
			case 76:
				burns_bomb_run(object);
				break;
			case 78:
				dream_ball_fling_update(object, state);
				break;
			case 80:
				lightning_bolt_update(object, state);
				break;
			case 82:
				speech_balloon_update(object);
				break;
			case 84:
				scripted_object(object);
				break;
			case -4:
				dreamland_boss_chain_head_update(object, state);
				break;
			case -2:
				dreamland_boss_chain_update(object, state);
				break;
			}
			ram.child_objects_in_play++;
		}
		object = AFTER(object, 1);
	} while (ADDRESS(object) < ADDRESS(OBJECT_NUMBER(14)));
}

/* Runs the stage's event object by type through stage_event_banks and its handlers. */
void run_stage_event(void)
{
	uint8_t object_type = 0, state = 0;
	struct object *object = NULL;
	uint16_t type = 0;

	object = OBJECT_NUMBER(32);
	do
	{
		if (object->flags > 1u)
		{
			type = (((uint8_t)object->type << 8) | object->state);
			object_type = (uint8_t)(type >> 8);
			state = type;
			ram.window_bank = stage_event_banks[(int8_t)object_type];
			select_data_bank(ram.window_bank);
			object_type <<= 1;
			switch ((int8_t)object_type)
			{
			case 0:
				scroll_lock_update(object, state);
				break;
			case 2:
				enemy_waves_update(object, state);
				break;
			case 4:
				empty_stage_event_02();
				break;
			case 6:
				stage_event_actor(object);
				break;
			case 8:
				cleared_wave_update(object, state);
				break;
			}
		}
		object = AFTER(object, 1);
	} while (ADDRESS(object) < 0x56A0u);
}

/* Unused: notes the number of players in a scene variable. */
void unused_note_player_count(void)
{
	ram.stage_player_count = ram.player_count;
}

/* Finds the player in play the fewest enemies go after (its attackers' count) and keeps it for
   enemy_think. */
void find_least_attacked_player(void)
{
	uint8_t attackers = 0, players_left = 0;
	struct object *player = NULL;
	uint8_t fewest_attackers = 0;

	players_left = 4u;
	fewest_attackers = 0x7Fu;
	player = OBJECT_NUMBER(0);
	do
	{
		if (player->flags != 0u)
		{
			attackers = player->player.attackers;
			if (attackers < fewest_attackers)
			{
				fewest_attackers = attackers;
				ram.least_attacked_player = ADDRESS(player);
			}
		}
		player = AFTER(player, 2);
		players_left--;
	} while (players_left != 0u);
}

/* Works out how many enemies may go after one player: by the enemies in play shared out between the
   players in the game (attackers_per_player), all of them with one player, 4 from 16 enemies. */
void share_out_attackers(void)
{
	uint8_t enemies = 0, other_players = 0;
	uint8_t players_now = 0;

	if (ram.enemies_present >= 0x10u)
	{
		ram.attackers_per_player_limit = 4u;
		return;
	}
	enemies = ram.enemies_present;
	players_now = ram.stage_player_count;
	if (players_now == 0u)
		return;
	other_players = players_now - 1u;
	if (players_now != 1u)
	{
		ram.attackers_per_player_limit = TABLE8(attackers_per_player, (uint16_t)((int8_t)((other_players - 1u) << 4) + (int8_t)enemies));
		return;
	}
	ram.attackers_per_player_limit = enemies;
}

/* The handler of an object type that does nothing. */
void object_does_nothing(void)
{
}
