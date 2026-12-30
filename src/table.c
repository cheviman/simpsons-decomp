/**
 *    Name:        table.c
 *    Description: what the game starts with, what it does at each frame, and the tables it loads by name
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* the start: it does not come back */
void game_entry(void)
{
	boot();
}

/* the game's own code of each frame */
void game_frame_routine(void)
{
	run_frame();
}

/* what follows the screen's taking the frame's sprites */
void game_sprites_taken(void)
{
	sprites_taken();
}

const void *bonus_intro_sounds_data;
const void *bonus_1_player_records_data;
const void *bonus_placements_data;
const void *bonus_2_side_object_x_offsets_data;
const void *bonus_2_shake_x_offsets_data;
const void *bonus_2_squash_zooms_x_data;
const void *bonus_2_squash_zooms_y_data;
const void *bonus_2_level_object_x_moves_data;
const void *bonus_2_level_object_offsets_data;
const void *bonus_2_player_x_data;
const void *bonus_results_hop_speeds_data;
const void *bonus_result_text_data;
const void *bonus_result_player_text_data;
const void *bonus_result_absent_text_data;
const void *bonus_result_box_tiles_data;
const void *wrestler_beaten_health_by_players_data;
const void *wrestler_gauge_piece_health_by_players_data;
const void *wrestler_animations_data;
const void *wrestler_hit_boxes_data;
const void *wrestler_jump_chances_by_rank_data;
const void *wrestler_quick_attack_chances_by_players_data;
const void *wrestler_guard_chances_by_players_data;
const void *wrestler_speeds_by_rank_data;
const void *player_score_addresses_data;
const void *place_suffixes_data;
const void *name_entry_player_records_data;
const void *name_entry_cursor_zooms_data;
const void *name_entry_pictures_data;
const void *name_entry_columns_data;
const void *sprite_font_code_high_data;
const void *sprite_font_codes_data;
const void *high_score_icons_data;
const void *ending_family_waits_data;
const void *ending_placements_data;
const void *staff_roll_titles_data;
const void *staff_roll_names_data;
const void *stage_7_boss_beaten_health_by_players_data;
const void *stage_7_boss_gauge_piece_health_by_players_data;
const void *stage_7_boss_animations_data;
const void *stage_7_boss_hit_boxes_data;
const void *stage_7_boss_charge_waits_by_players_data;
const void *stage_7_boss_quick_attack_chances_by_players_data;
const void *stage_7_boss_jump_away_chances_by_players_data;
const void *stage_7_boss_speeds_by_rank_data;
const void *stage_7_boss_helper_attack_times_by_rank_data;
const void *stage_7_boss_helper_starts_data;
const void *stage_7_boss_order_throw_child_data;
const void *stage_7_boss_helper_speeds_data;
const void *stage_7_boss_helper_distances_data;
const void *scene_placements_data;
const void *stage_end_exit_waits_data;
const void *stage_end_exit_speeds_data;
const void *absent_player_blanks_data;
const void *wave_cosines_data;
const void *game_texts_data;
const void *stage_slots_data;
const void *stage_5_scroll_parts_data;
const void *screen_shake_steps_data;
const void *screen_shake_lengths_data;
const void *layer_scroll_records_data;
const void *stage_3_part_2_layer_offsets_data;
const void *krusty_balloon_knocked_up_actions_data;
const void *krusty_balloon_volley_actions_data;
const void *krusty_balloon_beaten_health_by_players_data;
const void *krusty_balloon_gauge_piece_health_by_players_data;
const void *krusty_balloon_animations_data;
const void *krusty_balloon_hit_boxes_data;
const void *krusty_balloon_hit_limits_by_players_data;
const void *krusty_balloon_quick_attack_chances_by_players_data;
const void *krusty_balloon_fly_off_chances_by_rank_data;
const void *krusty_balloon_speeds_by_rank_data;
const void *krusty_balloon_throw_z_speeds_data;
const void *stage_1_title_text_data;
const void *stage_2_title_text_data;
const void *stage_3_title_text_data;
const void *stage_4_title_text_data;
const void *stage_5_title_text_data;
const void *stage_6_title_text_data;
const void *stage_7_title_text_data;
const void *stage_8_title_text_data;
const void *stage_title_placements_data;
const void *story_1_marge_start_data;
const void *story_1_homer_start_data;
const void *story_1_bart_start_data;
const void *story_1_lisa_start_data;
const void *story_1_text_start_data;
const void *story_1_smithers_start_data;
const void *story_1_first_goon_start_data;
const void *story_1_second_goon_start_data;
const void *story_1_street_object_start_1_data;
const void *story_1_street_object_start_2_data;
const void *story_1_street_text_start_data;
const void *story_1_redraw_text_start_data;
const void *story_1_pan_text_start_data;
const void *story_1_last_view_text_start_data;
const void *story_1_smithers_drop_start_data;
const void *goon_close_grabber_set_up_enemy_behaviour_data;
const void *goon_striker_set_up_enemy_behaviour_data;
const void *goon_keeps_away_set_up_enemy_behaviour_data;
const void *hat_goon_brawler_set_up_enemy_behaviour_data;
const void *goon_base_object_setup_data;
const void *goon_entrance_body_box_data;
const void *hat_goon_entrance_box_data;
const void *shovel_goon_rush_in_swing_box_data;
const void *goon_balloon_setup_data;
const void *goon_descent_child_data;
const void *goon_descent_starts_data;
const void *goon_from_back_xs_data;
const void *waiting_hat_goon_starts_data;
const void *goon_walk_in_setup_data;
const void *goon_walk_in_starts_data;
const void *delayed_goon_starts_data;
const void *goon_entrances_data;
const void *goon_side_entries_data;
const void *goon_run_in_starts_data;
const void *hat_goon_jump_in_starts_data;
const void *goon_drop_xs_data;
const void *umbrella_goon_xs_data;
const void *goon_strike_hit_box_data;
const void *goon_action_body_box_data;
const void *goon_quick_strike_hit_box_data;
const void *goon_quick_strike_2_hit_box_data;
const void *goon_jump_attack_fall_box_data;
const void *goon_dash_strike_hit_box_data;
const void *goon_approach_strike_hit_box_data;
const void *unused_goon_waits_by_rank_data;
const void *goon_strike_waits_by_players_data;
const void *goon_jump_attack_chances_by_rank_data;
const void *goon_hold_animations_data;
const void *bomb_goon_set_up_enemy_behaviour_data;
const void *hat_goon_set_up_enemy_behaviour_data;
const void *umbrella_goon_set_up_enemy_behaviour_data;
const void *shovel_goon_set_up_enemy_behaviour_data;
const void *bomb_goon_setup_data;
const void *hat_goon_setup_data;
const void *umbrella_goon_setup_data;
const void *shovel_goon_setup_data;
const void *armed_goon_body_box_data;
const void *shovel_goon_close_hit_box_data;
const void *shovel_goon_hit_box_data;
const void *shovel_goon_far_hit_box_data;
const void *goon_strike_and_run_hit_box_data;
const void *umbrella_goon_hit_box_data;
const void *umbrella_goon_charge_hit_box_data;
const void *umbrella_goon_quick_hit_box_data;
const void *umbrella_goon_long_hit_box_data;
const void *bomb_goon_throw_release_child_data;
const void *shovel_goon_close_strike_waits_by_players_data;
const void *shovel_goon_far_strike_waits_by_players_data;
const void *hat_goon_throw_release_child_data;
const void *goon_bomb_fly_box_data;
const void *goon_bomb_setup_data;
const void *goon_bomb_run_in_throw_child_data;
const void *goon_from_below_body_box_data;
const void *goon_from_below_entrance_box_data;
const void *goon_jump_in_xs_data;
const void *goon_from_below_xs_data;
const void *cemetery_umbrella_goon_xs_data;
const void *fat_goon_behaviour_data;
const void *fat_goon_object_setup_data;
const void *fat_goon_grabber_setup_enemy_behaviour_data;
const void *fat_goon_puncher_setup_enemy_behaviour_data;
const void *fat_goon_jumper_setup_enemy_behaviour_data;
const void *mallet_goon_setup_enemy_behaviour_data;
const void *fat_goon_base_object_setup_data;
const void *fat_goon_drop_routes_data;
const void *fat_goon_entrances_data;
const void *fat_goon_from_back_xs_data;
const void *fat_goon_thrower_pick_up_child_data;
const void *delayed_fat_goon_starts_data;
const void *fat_goon_descent_child_data;
const void *fat_goon_descent_starts_data;
const void *descent_balloon_setup_data;
const void *fat_goon_body_box_data;
const void *fat_goon_bump_move_box_data;
const void *fat_goon_walk_up_hit_box_data;
const void *fat_goon_body_slam_fall_box_data;
const void *fat_goon_strike_hit_box_data;
const void *fat_goon_reach_strike_hit_box_data;
const void *fat_goon_heavy_strike_hit_box_data;
const void *fat_goon_strike_waits_by_players_data;
const void *fat_goon_hold_animations_data;
const void *fat_goon_jump_in_xs_data;
const void *fat_goon_from_below_xs_data;
const void *cleared_wave_child_1_data;
const void *cleared_wave_child_2_data;
const void *cleared_wave_child_3_data;
const void *cleared_wave_child_4_data;
const void *enemy_waves_end_enemies_data;
const void *enemy_wave_spawn_lists_data;
const void *enemy_waves_next_wave_enemies_data;
const void *moe_spawner_setup_data;
const void *moe_spawner_object_child_data;
const void *burger_eater_setup_data;
const void *burger_eater_drop_food_child_data;
const void *drink_vendor_setup_data;
const void *drink_vendor_let_out_child_data;
const void *krustyland_door_setup_data;
const void *krustyland_doors_data;
const void *caged_gorilla_leaper_child_data;
const void *caged_gorilla_leaper_setup_data;
const void *prop_setup_data;
const void *props_data;
const void *poster_setup_data;
const void *poster_pair_setup_data;
const void *poster_pair_child_data;
const void *bleeding_gums_murphy_setup_data;
const void *dream_ball_fling_setup_data;
const void *dream_ball_flings_data;
const void *cemetery_pieces_data;
const void *cemetery_piece_setup_data;
const void *floor_blocker_setup_data;
const void *floor_blocker_shape_1_data;
const void *floor_blocker_shape_2_data;
const void *floor_blocker_shape_3_data;
const void *goon_hat_throw_setup_data;
const void *police_car_setup_data;
const void *police_car_arrivals_data;
const void *obstacle_settle_box_data;
const void *obstacle_knocked_box_data;
const void *carried_obstacle_fly_box_data;
const void *throwable_throw_box_data;
const void *throwable_rebound_box_data;
const void *timed_throwable_throw_box_data;
const void *obstacle_smash_box_data;
const void *platform_scenery_launch_box_data;
const void *running_animal_thrown_box_data;
const void *bouncing_throwable_throw_box_data;
const void *cemetery_obstacle_break_child_data;
const void *cemetery_obstacle_xs_data;
const void *cemetery_obstacle_food_data;
const void *cemetery_obstacle_setup_data;
const void *moes_street_scenery_riser_setup_data;
const void *moes_street_scenery_dropper_setup_data;
const void *moes_street_scenery_floor_edge_flags_data;
const void *moes_street_scenery_edge_floor_cells_data;
const void *moes_street_scenery_floor_cells_data;
const void *police_car_door_setup_data;
const void *police_car_doors_data;
const void *police_car_door_lists_data;
const void *carried_obstacle_setup_data;
const void *throwable_setup_data;
const void *platform_scenery_setup_data;
const void *platform_scenery_shape_1_data;
const void *platform_scenery_shape_2_data;
const void *platform_scenery_shape_3_data;
const void *platform_scenery_shape_4_data;
const void *platform_scenery_shape_5_data;
const void *platform_scenery_crash_debris_1_data;
const void *platform_scenery_crash_debris_2_data;
const void *scenery_debris_setup_data;
const void *charging_scenery_shape_1_data;
const void *charging_scenery_shape_2_data;
const void *charging_scenery_shape_3_data;
const void *plain_floor_shape_data;
const void *charging_scenery_setup_data;
const void *player_objects_data;
const void *charging_scenery_goon_left_data;
const void *charging_scenery_goon_right_data;
const void *obstacle_heights_data;
const void *heavy_obstacle_setup_data;
const void *solid_scenery_setup_data;
const void *boulder_setup_data;
const void *boulder_drops_data;
const void *gorge_rock_setup_data;
const void *shaken_bit_setup_data;
const void *shaken_object_setup_data;
const void *shaken_object_land_child_data;
const void *shaking_scenery_flags_data;
const void *shaking_scenery_kinds_data;
const void *shaking_scenery_child_1_data;
const void *shaking_scenery_child_2_data;
const void *shaking_scenery_child_3_data;
const void *shaking_scenery_child_4_data;
const void *shaking_scenery_animation_runs_data;
const void *shaking_scenery_setup_data;
const void *shaking_scenery_bit_1_data;
const void *shaking_scenery_bit_2_data;
const void *shaking_scenery_drop_food_child_data;
const void *running_animals_data;
const void *running_animal_timings_data;
const void *running_animal_setup_data;
const void *bouncing_throwable_setup_data;
const void *dreamland_obstacle_setup_data;
const void *dreamland_obstacle_drops_data;
const void *bird_item_setup_data;
const void *woman_in_apron_body_box_data;
const void *woman_in_apron_device_strike_box_data;
const void *rising_scenery_camera_xs_data;
const void *rising_scenery_setup_data;
const void *woman_in_apron_device_setup_data;
const void *woman_in_apron_child_data;
const void *woman_in_apron_setup_data;
const void *rabbit_setup_data;
const void *looping_scenery_setup_data;
const void *looping_scenery_moves_data;
const void *unused_walking_donut_setup_data;
const void *unused_obstacle_setup_data;
const void *item_setups_data;
const void *food_jump_out_setup_data;
const void *food_move_choices_data;
const void *food_hit_kinds_data;
const void *food_setup_data;
const void *girl_with_food_setup_data;
const void *girl_with_food_partners_data;
const void *girl_with_food_food_drops_data;
const void *sideshow_bob_setup_data;
const void *sideshow_bob_drop_food_child_data;
const void *item_carrier_setups_data;
const void *carried_item_setup_data;
const void *item_carrier_items_data;
const void *carried_item_kinds_data;
const void *bystanders_data;
const void *bystander_setup_data;
const void *fireman_goon_setup_enemy_behaviour_data;
const void *fireman_goon_object_setup_data;
const void *fireman_goon_starts_data;
const void *fireman_goon_put_in_missile_child_data;
const void *fireman_goon_missile_setup_data;
const void *kent_brockman_setup_data;
const void *kent_brockman_damage_animations_data;
const void *one_eared_rabbit_body_box_data;
const void *one_eared_rabbit_strike_hit_box_data;
const void *clown_on_ball_body_box_data;
const void *clown_on_ball_strike_box_data;
const void *teacup_goon_body_box_data;
const void *teacup_goon_leap_off_box_data;
const void *one_eared_rabbit_behaviour_data;
const void *clown_on_ball_start_enemy_behaviour_data;
const void *krustyland_child_limits_by_players_data;
const void *teacup_goon_ride_put_in_arms_child_data;
const void *teacup_goon_ride_end_child_data;
const void *teacup_goon_ride_setup_data;
const void *teacup_goon_ride_arm_put_in_riders_child_data;
const void *teacup_goon_piece_setup_data;
const void *teacup_goon_beaten_child_data;
const void *teacup_goon_attributes_by_health_data;
const void *teacup_goon_setup_data;
const void *one_eared_rabbit_setup_data;
const void *clown_ball_setup_data;
const void *clown_on_ball_setup_data;
const void *clown_on_ball_poses_data;
const void *clown_on_ball_pause_waits_by_rank_data;
const void *orbit_cosines_data;
const void *caged_gorilla_body_box_data;
const void *caged_gorilla_hit_box_data;
const void *krustyland_bear_setup_data;
const void *caged_gorilla_setup_data;
const void *caged_gorilla_idle_animations_data;
const void *buzzing_chaser_setup_data;
const void *bluebird_setup_data;
const void *bluebird_entries_data;
const void *bluebird_launches_data;
const void *random_pose_figure_setup_data;
const void *random_pose_figures_data;
const void *unused_homer_object_setup_data;
const void *cloud_devil_drop_bolt_child_data;
const void *zombie_body_box_data;
const void *zombie_swipe_hit_box_data;
const void *zombie_leap_rise_box_data;
const void *ghost_on_rope_body_box_data;
const void *ghost_on_rope_drop_box_data;
const void *zombie_behaviour_data;
const void *wandering_zombie_object_setup_data;
const void *wandering_zombie_moves_data;
const void *zombie_object_setup_data;
const void *zombie_behaviours_data;
const void *ghost_on_rope_object_setup_data;
const void *ghost_on_rope_drop_starts_data;
const void *rising_zombie_appearances_data;
const void *rising_zombie_object_setup_data;
const void *grabbing_zombie_behaviour_data;
const void *grabbing_zombie_object_setup_data;
const void *grabbing_zombie_entrances_data;
const void *grabbing_zombie_hold_animations_data;
const void *lumberjack_body_box_data;
const void *lumberjack_axe_swing_box_data;
const void *gorilla_body_box_data;
const void *gorilla_punch_hit_box_data;
const void *gorilla_leap_rise_box_data;
const void *lumberjack_behaviour_data;
const void *gorilla_behaviour_data;
const void *lumberjack_object_setup_data;
const void *lumberjack_pause_loops_by_players_data;
const void *gorilla_object_setup_data;
const void *gorilla_entrances_data;
const void *gorilla_leap_speeds_data;
const void *knight_body_box_data;
const void *knight_strike_hit_box_data;
const void *knight_behaviour_data;
const void *knight_fall_child_data;
const void *knight_object_setup_data;
const void *knight_entrances_data;
const void *knight_entrance_styles_data;
const void *lightning_bolt_object_setup_data;
const void *cloud_devil_sweep_ways_data;
const void *cloud_devil_headings_data;
const void *cloud_devil_sweep_rates_data;
const void *cloud_devil_start_x_data;
const void *cloud_devil_object_setup_data;
const void *cloud_devil_hurt_shakes_data;
const void *cloud_devil_bob_up_data;
const void *cloud_devil_bob_down_data;
const void *cloud_devil_shot_waits_data;
const void *cloud_devil_slow_velocities_data;
const void *cloud_devil_fast_velocities_data;
const void *spark_shot_object_setup_data;
const void *belly_dancer_thrower_object_setup_data;
const void *belly_dancer_thrower_throw_child_data;
const void *walking_woman_in_apron_object_setup_data;
const void *moe_object_setup_data;
const void *belly_dancer_poses_data;
const void *belly_dancer_watcher_object_setup_data;
const void *barney_bystander_object_setup_data;
const void *barney_animations_data;
const void *woman_in_green_carrier_object_setup_data;
const void *woman_in_green_carrier_pick_up_child_data;
const void *bouncing_prop_bounce_off_edge_box_data;
const void *bouncing_prop_bounce_start_box_data;
const void *bouncing_prop_object_setup_data;
const void *ninja_body_box_data;
const void *ninja_hop_strike_hit_box_data;
const void *ninja_jump_attack_dive_box_data;
const void *ninja_crouch_strike_hit_box_data;
const void *ninja_fighter_behaviour_data;
const void *ninja_behaviour_data;
const void *ninja_thrower_behaviour_data;
const void *ninja_object_setup_data;
const void *ninja_entrance_steps_data;
const void *ninja_split_child_data;
const void *ninja_throw_release_child_data;
const void *ninja_star_object_setup_data;
const void *ninja_attack_delays_by_players_data;
const void *robot_scrap_throw_box_data;
const void *robot_piece_object_setup_data;
const void *robot_pieces_data;
const void *robot_body_box_data;
const void *robot_punch_first_hit_box_data;
const void *robot_punch_second_hit_box_data;
const void *robot_behaviour_data;
const void *hit_spark_times_data;
const void *robot_spark_object_setup_data;
const void *robot_object_setup_data;
const void *robot_advance_shock_sparks_by_frame_data;
const void *robot_near_shock_sparks_by_frame_data;
const void *robot_far_shock_sparks_by_frame_data;
const void *robot_actions_after_hit_data;
const void *robot_status_after_hit_data;
const void *robot_piece_children_data;
const void *robot_launch_part_release_child_data;
const void *robot_part_object_setup_data;
const void *robot_part_zooms_data;
const void *goon_lift_object_setup_data;
const void *goon_lift_part_child_1_data;
const void *goon_lift_part_child_2_data;
const void *goon_lift_goon_1_data;
const void *goon_lift_goon_2_data;
const void *goon_lift_part_object_setup_data;
const void *channel_6_scenery_parts_data;
const void *donut_body_box_data;
const void *donut_roll_go_box_data;
const void *donut_behaviour_data;
const void *donut_object_setup_data;
const void *walking_donut_entrances_data;
const void *donut_throw_release_child_data;
const void *donut_shot_object_setup_data;
const void *flying_saxophone_sweep_ways_data;
const void *flying_saxophone_headings_data;
const void *flying_saxophone_sweep_rates_data;
const void *flying_saxophone_descent_slowdowns_data;
const void *flying_saxophone_descent_y_speeds_data;
const void *flying_saxophone_object_setup_data;
const void *flying_saxophone_volley_shots_data;
const void *flying_saxophone_single_shots_data;
const void *flying_saxophone_hurt_shakes_data;
const void *flying_saxophone_bob_up_data;
const void *flying_saxophone_bob_down_data;
const void *flying_saxophone_shot_waits_data;
const void *flying_saxophone_velocities_data;
const void *flying_saxophone_shot_object_setup_data;
const void *flying_saxophone_shot_animations_data;
const void *flying_saxophone_shot_speeds_data;
const void *unused_debug_tile_places_data;
const void *dreamland_boss_body_box_data;
const void *dreamland_boss_attack_box_data;
const void *dreamland_boss_defeat_burst_box_data;
const void *boss_ball_land_box_data;
const void *dreamland_boss_next_states_data;
const void *dreamland_boss_states_after_data;
const void *dreamland_boss_vitality_level_rows_data;
const void *dreamland_boss_object_setup_data;
const void *dreamland_boss_chase_leg_times_data;
const void *dreamland_boss_second_change_flash_child_data;
const void *dreamland_boss_bounce_animations_data;
const void *dreamland_boss_pose_times_data;
const void *dreamland_boss_pose_animations_data;
const void *dreamland_boss_leap_speeds_data;
const void *dreamland_boss_leap_heights_data;
const void *dreamland_boss_spit_ball_child_data;
const void *dreamland_boss_repeat_animations_data;
const void *dreamland_boss_put_out_chain_child_data;
const void *dreamland_boss_approach_times_data;
const void *dreamland_boss_released_objects_data;
const void *dreamland_boss_launches_data;
const void *boss_ball_object_setup_data;
const void *boss_ball_fly_out_child_data;
const void *boss_ball_trail_object_setup_data;
const void *dreamland_boss_shadow_object_setup_data;
const void *chain_holder_put_out_chain_child_data;
const void *chain_holder_object_setup_data;
const void *dreamland_boss_chain_object_setup_data;
const void *dreamland_boss_chain_link_parameters_data;
const void *dreamland_boss_chain_links_data;
const void *dreamland_boss_chain_head_object_setup_data;
const void *dreamland_boss_lash_choices_data;
const void *dreamland_boss_lash_paths_data;
const void *dreamland_boss_lash_sound_times_data;
const void *dreamland_boss_first_lash_path_data;
const void *dreamland_boss_dive_path_data;
const void *dreamland_boss_sines_data;
const void *kid_in_sunglasses_setup_data;
const void *car_doors_setup_data;
const void *door_spawn_lists_data;
const void *door_spawns_data;
const void *door_glass_setup_data;
const void *door_glass_openings_data;
const void *door_glass_enemy_lists_data;
const void *door_shop_setup_data;
const void *door_shop_openings_data;
const void *door_shop_enemy_lists_data;
const void *door_street_setup_data;
const void *door_street_openings_data;
const void *door_street_enemy_lists_data;
const void *team_move_attack_states_data;
const void *carry_offsets_picking_up_data;
const void *player_combo_next_moves_data;
const void *player_combo_moves_data;
const void *player_jump_attack_settings_data;
const void *carry_offsets_throwing_data;
const void *throw_release_offsets_data;
const void *hit_spark_height_data;
const void *hit_spark_height_in_air_data;
const void *team_move_animation_offsets_data;
const void *carry_offsets_still_data;
const void *carry_offsets_walking_data;
const void *pickup_vitality_data;
const void *team_moves_data;
const void *player_walk_velocities_data;
const void *team_walk_velocities_data;
const void *player_attack_boxes_data;
const void *team_move_box_widths_data;
const void *stage_8_boss_state_starts_data;
const void *stage_8_boss_speak_child_data;
const void *stage_8_boss_throw_child_1_data;
const void *stage_8_boss_throw_child_2_data;
const void *stage_8_boss_throw_child_3_data;
const void *stage_8_boss_box_data;
const void *stage_8_boss_wind_up_box_data;
const void *stage_8_boss_stop_throwing_chances_by_players_data;
const void *stage_8_boss_bombs_by_players_data;
const void *stage_8_boss_run_speeds_by_players_data;
const void *stage_8_boss_hit_limits_address_data;
const void *stage_8_boss_invulnerable_times_by_players_data;
const void *stage_8_boss_run_skip_attack_chances_by_players_data;
const void *stage_8_boss_beaten_healths_by_players_data;
const void *stage_8_boss_retreat_speeds_by_players_data;
const void *stage_8_boss_walk_speeds_by_players_data;
const void *stage_8_boss_jump_speeds_by_players_data;
const void *stage_8_boss_dash_speeds_by_players_data;
const void *stage_8_boss_jump_bomb_player_limits_data;
const void *stage_8_boss_bomb_blast_box_data;
const void *burns_robot_volleys_by_players_data;
const void *burns_robot_shot_y_speeds_data;
const void *burns_robot_healths_data;
const void *burns_robot_beaten_healths_data;
const void *burns_robot_second_attack_chances_by_players_data;
const void *burns_robot_shot_times_data;
const void *burns_robot_held_part_times_data;
const void *burns_robot_quick_attack_chances_data;
const void *burns_robot_animations_data;
const void *burns_robot_hit_boxes_data;
const void *burns_robot_walk_speeds_data;
const void *burns_robot_part_records_data;
const void *zoom_steps_data;
const void *scripted_object_scripts_data;
const void *football_player_child_data;
const void *football_player_box_data;
const void *football_player_attack_delays_by_players_data;
const void *football_player_speed_ranges_by_rank_data;
const void *football_player_beaten_vitality_data;
const void *football_player_gauge_healths_data;
const void *football_player_throw_child_data;
const void *football_player_charge_child_data;
const void *football_box_data;
const void *football_line_piece_box_data;
const void *football_player_line_pieces_data;
const void *football_line_piece_child_data;
const void *bear_start_child_1_data;
const void *bear_start_child_2_data;
const void *bear_start_child_3_data;
const void *bear_part_offsets_data;
const void *bear_box_data;
const void *bear_boulder_child_1_data;
const void *bear_boulder_child_2_data;
const void *bear_attack_delays_by_players_data;
const void *bear_beaten_vitality_data;
const void *bear_gauge_healths_data;
const void *bear_walk_speeds_data;
const void *bear_charge_speeds_by_rank_data;
const void *bear_charge_box_data;
const void *bear_change_child_data;
const void *bear_part_flights_data;
const void *stage_3_boss_child_data;
const void *stage_3_boss_arrive_child_data;
const void *stage_3_boss_box_data;
const void *stage_3_boss_attack_box_data;
const void *stage_3_bosses_joined_box_data;
const void *stage_3_boss_strike_box_data;
const void *stage_3_boss_slow_attack_chances_by_players_data;
const void *stage_3_boss_follow_up_chances_by_players_data;
const void *stage_3_boss_beaten_vitality_data;
const void *stage_3_boss_walk_speeds_1_data;
const void *stage_3_boss_walk_speeds_2_data;
const void *marge_cloud_state_starts_data;
const void *marge_cloud_box_data;
const void *marge_cloud_windup_box_data;
const void *marge_cloud_beaten_vitality_data;
const void *player_line_up_orders_data;
const void *story_player_place_offsets_data;
const void *story_scripts_data;
const void *player_overhead_heights_data;
const void *player_throw_heights_data;
const void *player_balloon_animations_data;
const void *pair_balloon_players_data;
const void *player_state_classes_data;
const void *story_scene_settings_data;
const void *attract_opening_picture_data;
const void *attract_bart_scene_picture_data;
const void *attract_homer_scene_picture_data;
const void *attract_lisa_scene_picture_1_data;
const void *attract_lisa_scene_picture_2_data;
const void *attract_marge_scene_picture_2_data;
const void *attract_marge_scene_picture_1_data;
const void *attract_marge_scene_moving_picture_data;
const void *attract_leap_picture_2_data;
const void *attract_marge_scene_picture_3_data;
const void *attract_marge_scene_picture_4_data;
const void *attract_leap_picture_1_data;
const void *attract_leap_picture_3_data;
const void *attract_bart_profile_pictures_data;
const void *attract_homer_profile_pictures_data;
const void *attract_lisa_profile_pictures_data;
const void *attract_marge_profile_pictures_data;
const void *attract_maggie_profile_pictures_data;
const void *profile_moves_data;
const void *profile_texts_data;
const void *gauge_player_records_data;
const void *gauge_step_tiles_data;
const void *gauge_player_columns_data;
const void *gauge_pictures_data;
const void *continue_digit_pictures_data;
const void *continue_count_blank_picture_data;
const void *continue_picture_data;
const void *game_over_picture_data;
const void *credit_picture_data;
const void *big_digits_data;
const void *bcd_bit_values_data;
const void *rank_base_data;
const void *rank_by_players_data;
const void *rank_by_scene_data;
const void *rank_step_times_data;
const void *palette_sets_0_1_data;
const void *palette_sets_0_2_data;
const void *palette_sets_0_0_data;
const void *palette_sets_0_3_data;
const void *palette_effects_data;
const void *test_menu_cursor_steps_data;
const void *test_mode_hex_digit_tiles_data;
const void *test_mode_texts_data;
const void *test_mode_words_data;
const void *test_text_player_data;
const void *coin_setting_coin_digits_data;
const void *coin_setting_credit_digits_data;
const void *test_text_coin_data;
const void *test_text_credit_data;
const void *test_text_normal_data;
const void *test_text_monaural_data;
const void *test_text_stereo_data;
const void *test_text_factory_setting_data;
const void *test_text_upside_down_data;
const void *test_text_on_data;
const void *test_text_off_data;
const void *test_mode_palettes_data;
const void *eeprom_address_signals_data;
const void *eeprom_data_signals_data;
const void *eeprom_wait_signal_data;
const void *eeprom_factory_settings_data;
const void *test_player_records_data;
const void *portrait_areas_data;
const void *default_high_scores_data;
const void *coinages_data;
const void *hex_digit_tiles_data;
const void *score_additions_data;
const void *player_presses_data;
const void *hurt_effect_rows_data;
const void *step_sprite_priorities_data;
const void *shadow_sprites_data;
const void *animation_sets_data;
const void *animation_sets_high_data;
const void *demos_data;
const void *scene_routines_data;
const void *player_records_data;
const void *step_scenes_data;
const void *stage_music_lists_data;
const void *resumed_stage_music_lists_data;
const void *fade_ranges_data;
const void *palette_clears_data;
const void *palette_sets_data;
const void *palette_sets_high_data;
const void *layer_maps_data;
const void *layers_data;
const void *block_scenes_a_data;
const void *block_scenes_b_data;
const void *block_scenes_a_high_data;
const void *block_scenes_b_high_data;
const void *layer_modes_data;
const void *layer_modes_high_data;
const void *tile_pictures_data;
const void *spawn_list_places_data;
const void *enemy_speeds_by_rank_data;
const void *object_list_sizes_data;
const void *object_lists_data;
const void *enemy_limits_by_difficulty_data;
const void *extra_enemies_by_scene_data;
const void *cemetery_enemy_limits_by_players_data;
const void *attackers_per_player_data;
const void *sines_data;
const void *walk_sines_data;
const void *arctangents_data;
const void *climb_speeds_data;
const void *goon_behaviour_data;
const void *goon_setup_data;
const void *fireman_goon_effect_setup_data;
const void *fireman_goon_effect_child_data;
const void *hit_animations_data;
const void *enemy_banks_data;
const void *object_list_1_banks_data;
const void *child_object_banks_data;
const void *stage_event_banks_data;
const void *action_banks_data;
const void *unused_object_banks_data;
const void *block_tile_flags_data;

/* the tables the game loads from its assets: their names, places, pointers and the bytes of their
   elements (the loader puts each element in the host's byte order), and how many the game reads (0: up to where
   the data ends) */
const game_table game_tables[] =
{
	{ "bonus_intro_sounds", 0x021BC4u, &bonus_intro_sounds_data, 2, 0 },
	{ "bonus_2_side_object_x_offsets", 0x021D28u, &bonus_2_side_object_x_offsets_data, 1, 0 },
	{ "bonus_2_shake_x_offsets", 0x021D44u, &bonus_2_shake_x_offsets_data, 1, 0 },
	{ "bonus_2_squash_zooms_x", 0x021D4Du, &bonus_2_squash_zooms_x_data, 1, 0 },
	{ "bonus_2_squash_zooms_y", 0x021D55u, &bonus_2_squash_zooms_y_data, 1, 0 },
	{ "bonus_2_level_object_x_moves", 0x021D5Du, &bonus_2_level_object_x_moves_data, 1, 0 },
	{ "bonus_2_level_object_offsets", 0x021D71u, &bonus_2_level_object_offsets_data, 2, 0 },
	{ "bonus_2_player_x", 0x021D7Du, &bonus_2_player_x_data, 2, 0 },
	{ "bonus_results_hop_speeds", 0x021D9Cu, &bonus_results_hop_speeds_data, 1, 0 },
	{ "bonus_result_text", 0x021DBCu, &bonus_result_text_data, 1, 0 },
	{ "bonus_result_player_text", 0x021DCFu, &bonus_result_player_text_data, 1, 0 },
	{ "bonus_result_absent_text", 0x021DE3u, &bonus_result_absent_text_data, 1, 0 },
	{ "bonus_result_box_tiles", 0x021DF1u, &bonus_result_box_tiles_data, 1, 0 },
	{ "wrestler_beaten_health_by_players", 0x021E71u, &wrestler_beaten_health_by_players_data, 1, 0 },
	{ "wrestler_gauge_piece_health_by_players", 0x021E75u, &wrestler_gauge_piece_health_by_players_data, 1, 0 },
	{ "wrestler_animations", 0x021E79u, &wrestler_animations_data, 2, 0 },
	{ "wrestler_hit_boxes", 0x021E99u, &wrestler_hit_boxes_data, 8, 0 },
	{ "wrestler_jump_chances_by_rank", 0x021EB9u, &wrestler_jump_chances_by_rank_data, 1, 0 },
	{ "wrestler_quick_attack_chances_by_players", 0x021EC9u, &wrestler_quick_attack_chances_by_players_data, 1, 0 },
	{ "wrestler_guard_chances_by_players", 0x021ECDu, &wrestler_guard_chances_by_players_data, 1, 0 },
	{ "wrestler_speeds_by_rank", 0x021ED1u, &wrestler_speeds_by_rank_data, 1, 0 },
	{ "player_score_addresses", 0x023516u, &player_score_addresses_data, 2, 0 },
	{ "place_suffixes", 0x02351Eu, &place_suffixes_data, 2, 0 },
	{ "name_entry_player_records", 0x023532u, &name_entry_player_records_data, 2, 0 },
	{ "name_entry_cursor_zooms", 0x02359Eu, &name_entry_cursor_zooms_data, 1, 0 },
	{ "name_entry_columns", 0x02367Bu, &name_entry_columns_data, 2, 0 },
	{ "sprite_font_code_high", 0x023694u, &sprite_font_code_high_data, 1, 0 },
	{ "sprite_font_codes", 0x023695u, &sprite_font_codes_data, 1, 0 },
	{ "high_score_icons", 0x0236E6u, &high_score_icons_data, 1, 0 },
	{ "ending_family_waits", 0x0236F8u, &ending_family_waits_data, 2, 0 },
	{ "ending_placements", 0x023706u, &ending_placements_data, 8, 0 },
	{ "stage_7_boss_beaten_health_by_players", 0x023A4Du, &stage_7_boss_beaten_health_by_players_data, 1, 0 },
	{ "stage_7_boss_gauge_piece_health_by_players", 0x023A51u, &stage_7_boss_gauge_piece_health_by_players_data, 1, 0 },
	{ "stage_7_boss_animations", 0x023A55u, &stage_7_boss_animations_data, 2, 0 },
	{ "stage_7_boss_hit_boxes", 0x023A71u, &stage_7_boss_hit_boxes_data, 8, 0 },
	{ "stage_7_boss_charge_waits_by_players", 0x023A99u, &stage_7_boss_charge_waits_by_players_data, 2, 0 },
	{ "stage_7_boss_quick_attack_chances_by_players", 0x023AA1u, &stage_7_boss_quick_attack_chances_by_players_data, 1, 0 },
	{ "stage_7_boss_jump_away_chances_by_players", 0x023AA5u, &stage_7_boss_jump_away_chances_by_players_data, 1, 0 },
	{ "stage_7_boss_speeds_by_rank", 0x023AA9u, &stage_7_boss_speeds_by_rank_data, 1, 0 },
	{ "stage_7_boss_helper_attack_times_by_rank", 0x023AB9u, &stage_7_boss_helper_attack_times_by_rank_data, 2, 0 },
	{ "stage_7_boss_helper_starts", 0x023AD9u, &stage_7_boss_helper_starts_data, 4, 0 },
	{ "stage_7_boss_order_throw_child", 0x023AE9u, &stage_7_boss_order_throw_child_data, 8, 8 },
	{ "stage_7_boss_helper_speeds", 0x023B09u, &stage_7_boss_helper_speeds_data, 2, 0 },
	{ "stage_7_boss_helper_distances", 0x023B15u, &stage_7_boss_helper_distances_data, 2, 0 },
	{ "scene_placements", 0x0257BAu, &scene_placements_data, 8, 0 },
	{ "stage_end_exit_waits", 0x025962u, &stage_end_exit_waits_data, 1, 0 },
	{ "stage_end_exit_speeds", 0x025966u, &stage_end_exit_speeds_data, 4, 0 },
	{ "wave_cosines", 0x0259A4u, &wave_cosines_data, 1, 0 },
	{ "stage_slots", 0x02600Cu, &stage_slots_data, 3, 0 },
	{ "stage_5_scroll_parts", 0x027948u, &stage_5_scroll_parts_data, 2, 0 },
	{ "screen_shake_steps", 0x027A00u, &screen_shake_steps_data, 2, 0 },
	{ "screen_shake_lengths", 0x027A10u, &screen_shake_lengths_data, 1, 0 },
	{ "stage_3_part_2_layer_offsets", 0x027A5Bu, &stage_3_part_2_layer_offsets_data, 4, 0 },
	{ "krusty_balloon_knocked_up_actions", 0x027C78u, &krusty_balloon_knocked_up_actions_data, 1, 0 },
	{ "krusty_balloon_volley_actions", 0x027C8Eu, &krusty_balloon_volley_actions_data, 1, 0 },
	{ "krusty_balloon_beaten_health_by_players", 0x027CAEu, &krusty_balloon_beaten_health_by_players_data, 1, 0 },
	{ "krusty_balloon_gauge_piece_health_by_players", 0x027CB2u, &krusty_balloon_gauge_piece_health_by_players_data, 1, 0 },
	{ "krusty_balloon_animations", 0x027CB6u, &krusty_balloon_animations_data, 2, 0 },
	{ "krusty_balloon_hit_boxes", 0x027CD0u, &krusty_balloon_hit_boxes_data, 8, 0 },
	{ "krusty_balloon_hit_limits_by_players", 0x027D00u, &krusty_balloon_hit_limits_by_players_data, 1, 0 },
	{ "krusty_balloon_quick_attack_chances_by_players", 0x027D04u, &krusty_balloon_quick_attack_chances_by_players_data, 1, 0 },
	{ "krusty_balloon_fly_off_chances_by_rank", 0x027D08u, &krusty_balloon_fly_off_chances_by_rank_data, 1, 0 },
	{ "krusty_balloon_speeds_by_rank", 0x027D18u, &krusty_balloon_speeds_by_rank_data, 1, 0 },
	{ "krusty_balloon_throw_z_speeds", 0x027D28u, &krusty_balloon_throw_z_speeds_data, 2, 0 },
	{ "stage_1_title_text", 0x027D8Cu, &stage_1_title_text_data, 1, 0 },
	{ "stage_2_title_text", 0x027DADu, &stage_2_title_text_data, 1, 0 },
	{ "stage_3_title_text", 0x027DC4u, &stage_3_title_text_data, 1, 0 },
	{ "stage_4_title_text", 0x027DF0u, &stage_4_title_text_data, 1, 0 },
	{ "stage_5_title_text", 0x027E09u, &stage_5_title_text_data, 1, 0 },
	{ "stage_6_title_text", 0x027E27u, &stage_6_title_text_data, 1, 0 },
	{ "stage_7_title_text", 0x027E3Du, &stage_7_title_text_data, 1, 0 },
	{ "stage_8_title_text", 0x027E53u, &stage_8_title_text_data, 1, 0 },
	{ "stage_title_placements", 0x027E81u, &stage_title_placements_data, 8, 0 },
	{ "story_1_marge_start", 0x027F43u, &story_1_marge_start_data, 10, 10 },
	{ "story_1_homer_start", 0x027F4Du, &story_1_homer_start_data, 10, 10 },
	{ "story_1_bart_start", 0x027F57u, &story_1_bart_start_data, 10, 10 },
	{ "story_1_lisa_start", 0x027F61u, &story_1_lisa_start_data, 10, 10 },
	{ "story_1_text_start", 0x027F6Bu, &story_1_text_start_data, 10, 10 },
	{ "story_1_smithers_start", 0x027F75u, &story_1_smithers_start_data, 10, 10 },
	{ "story_1_first_goon_start", 0x027F7Fu, &story_1_first_goon_start_data, 10, 10 },
	{ "story_1_second_goon_start", 0x027F89u, &story_1_second_goon_start_data, 10, 10 },
	{ "story_1_street_object_start_1", 0x027F9Du, &story_1_street_object_start_1_data, 10, 10 },
	{ "story_1_street_object_start_2", 0x027FB1u, &story_1_street_object_start_2_data, 10, 10 },
	{ "story_1_street_text_start", 0x027FBBu, &story_1_street_text_start_data, 10, 10 },
	{ "story_1_redraw_text_start", 0x027FC5u, &story_1_redraw_text_start_data, 10, 10 },
	{ "story_1_pan_text_start", 0x027FCFu, &story_1_pan_text_start_data, 10, 10 },
	{ "story_1_last_view_text_start", 0x027FD9u, &story_1_last_view_text_start_data, 10, 10 },
	{ "story_1_smithers_drop_start", 0x027FE3u, &story_1_smithers_drop_start_data, 10, 10 },
	{ "goon_close_grabber_set_up_enemy_behaviour", 0x029808u, &goon_close_grabber_set_up_enemy_behaviour_data, 1, 0 },
	{ "goon_striker_set_up_enemy_behaviour", 0x029860u, &goon_striker_set_up_enemy_behaviour_data, 1, 0 },
	{ "goon_keeps_away_set_up_enemy_behaviour", 0x0298B8u, &goon_keeps_away_set_up_enemy_behaviour_data, 1, 0 },
	{ "hat_goon_brawler_set_up_enemy_behaviour", 0x029910u, &hat_goon_brawler_set_up_enemy_behaviour_data, 1, 0 },
	{ "goon_base_object_setup", 0x0299B0u, &goon_base_object_setup_data, 6, 6 },
	{ "goon_entrance_body_box", 0x0299B6u, &goon_entrance_body_box_data, 8, 8 },
	{ "hat_goon_entrance_box", 0x0299BEu, &hat_goon_entrance_box_data, 8, 8 },
	{ "shovel_goon_rush_in_swing_box", 0x0299C6u, &shovel_goon_rush_in_swing_box_data, 8, 8 },
	{ "goon_balloon_setup", 0x0299D6u, &goon_balloon_setup_data, 6, 6 },
	{ "goon_descent_child", 0x0299ECu, &goon_descent_child_data, 8, 8 },
	{ "goon_descent_starts", 0x0299F4u, &goon_descent_starts_data, 4, 0 },
	{ "goon_from_back_xs", 0x029A72u, &goon_from_back_xs_data, 2, 0 },
	{ "waiting_hat_goon_starts", 0x029A86u, &waiting_hat_goon_starts_data, 4, 0 },
	{ "goon_walk_in_setup", 0x029AA8u, &goon_walk_in_setup_data, 6, 6 },
	{ "goon_walk_in_starts", 0x029AAEu, &goon_walk_in_starts_data, 4, 0 },
	{ "delayed_goon_starts", 0x029AD2u, &delayed_goon_starts_data, 4, 0 },
	{ "goon_entrances", 0x029B16u, &goon_entrances_data, 2, 0 },
	{ "goon_side_entries", 0x029B68u, &goon_side_entries_data, 2, 0 },
	{ "goon_run_in_starts", 0x029B7Eu, &goon_run_in_starts_data, 2, 0 },
	{ "hat_goon_jump_in_starts", 0x029B98u, &hat_goon_jump_in_starts_data, 4, 0 },
	{ "goon_drop_xs", 0x029BC8u, &goon_drop_xs_data, 2, 0 },
	{ "umbrella_goon_xs", 0x029BE0u, &umbrella_goon_xs_data, 2, 0 },
	{ "goon_strike_hit_box", 0x029BEEu, &goon_strike_hit_box_data, 8, 8 },
	{ "goon_action_body_box", 0x029BF6u, &goon_action_body_box_data, 8, 8 },
	{ "goon_quick_strike_hit_box", 0x029BFEu, &goon_quick_strike_hit_box_data, 8, 8 },
	{ "goon_quick_strike_2_hit_box", 0x029C06u, &goon_quick_strike_2_hit_box_data, 8, 8 },
	{ "goon_jump_attack_fall_box", 0x029C0Eu, &goon_jump_attack_fall_box_data, 8, 8 },
	{ "goon_dash_strike_hit_box", 0x029C16u, &goon_dash_strike_hit_box_data, 8, 8 },
	{ "goon_approach_strike_hit_box", 0x029C1Eu, &goon_approach_strike_hit_box_data, 8, 8 },
	{ "unused_goon_waits_by_rank", 0x029C2Eu, &unused_goon_waits_by_rank_data, 1, 0 },
	{ "goon_strike_waits_by_players", 0x029C7Au, &goon_strike_waits_by_players_data, 1, 0 },
	{ "goon_jump_attack_chances_by_rank", 0x029CA3u, &goon_jump_attack_chances_by_rank_data, 1, 0 },
	{ "goon_hold_animations", 0x029CD3u, &goon_hold_animations_data, 1, 0 },
	{ "bomb_goon_set_up_enemy_behaviour", 0x029CDFu, &bomb_goon_set_up_enemy_behaviour_data, 1, 0 },
	{ "hat_goon_set_up_enemy_behaviour", 0x029D37u, &hat_goon_set_up_enemy_behaviour_data, 1, 0 },
	{ "umbrella_goon_set_up_enemy_behaviour", 0x029D8Fu, &umbrella_goon_set_up_enemy_behaviour_data, 1, 0 },
	{ "shovel_goon_set_up_enemy_behaviour", 0x029DE7u, &shovel_goon_set_up_enemy_behaviour_data, 1, 0 },
	{ "bomb_goon_setup", 0x029E4Bu, &bomb_goon_setup_data, 6, 6 },
	{ "hat_goon_setup", 0x029E5Du, &hat_goon_setup_data, 6, 6 },
	{ "umbrella_goon_setup", 0x029E6Fu, &umbrella_goon_setup_data, 6, 6 },
	{ "shovel_goon_setup", 0x029E81u, &shovel_goon_setup_data, 6, 6 },
	{ "armed_goon_body_box", 0x029E87u, &armed_goon_body_box_data, 8, 8 },
	{ "shovel_goon_close_hit_box", 0x029E8Fu, &shovel_goon_close_hit_box_data, 8, 8 },
	{ "shovel_goon_hit_box", 0x029E97u, &shovel_goon_hit_box_data, 8, 8 },
	{ "shovel_goon_far_hit_box", 0x029E9Fu, &shovel_goon_far_hit_box_data, 8, 8 },
	{ "goon_strike_and_run_hit_box", 0x029EA7u, &goon_strike_and_run_hit_box_data, 8, 8 },
	{ "umbrella_goon_hit_box", 0x029EAFu, &umbrella_goon_hit_box_data, 8, 8 },
	{ "umbrella_goon_charge_hit_box", 0x029EB7u, &umbrella_goon_charge_hit_box_data, 8, 8 },
	{ "umbrella_goon_quick_hit_box", 0x029EBFu, &umbrella_goon_quick_hit_box_data, 8, 8 },
	{ "umbrella_goon_long_hit_box", 0x029EC7u, &umbrella_goon_long_hit_box_data, 8, 8 },
	{ "bomb_goon_throw_release_child", 0x029ED5u, &bomb_goon_throw_release_child_data, 8, 8 },
	{ "shovel_goon_close_strike_waits_by_players", 0x029EE5u, &shovel_goon_close_strike_waits_by_players_data, 1, 0 },
	{ "shovel_goon_far_strike_waits_by_players", 0x029EF4u, &shovel_goon_far_strike_waits_by_players_data, 1, 0 },
	{ "hat_goon_throw_release_child", 0x029F2Fu, &hat_goon_throw_release_child_data, 8, 8 },
	{ "goon_bomb_fly_box", 0x029F3Du, &goon_bomb_fly_box_data, 8, 8 },
	{ "goon_bomb_setup", 0x029F55u, &goon_bomb_setup_data, 6, 6 },
	{ "goon_bomb_run_in_throw_child", 0x029F6Du, &goon_bomb_run_in_throw_child_data, 8, 8 },
	{ "goon_from_below_body_box", 0x029F73u, &goon_from_below_body_box_data, 8, 8 },
	{ "goon_from_below_entrance_box", 0x029F7Bu, &goon_from_below_entrance_box_data, 8, 8 },
	{ "goon_jump_in_xs", 0x029F9Bu, &goon_jump_in_xs_data, 2, 0 },
	{ "goon_from_below_xs", 0x029FAFu, &goon_from_below_xs_data, 2, 0 },
	{ "cemetery_umbrella_goon_xs", 0x029FC3u, &cemetery_umbrella_goon_xs_data, 2, 0 },
	{ "fat_goon_behaviour", 0x02B5E8u, &fat_goon_behaviour_data, 1, 0 },
	{ "fat_goon_object_setup", 0x02B64Cu, &fat_goon_object_setup_data, 6, 6 },
	{ "fat_goon_grabber_setup_enemy_behaviour", 0x02B65Au, &fat_goon_grabber_setup_enemy_behaviour_data, 1, 0 },
	{ "fat_goon_puncher_setup_enemy_behaviour", 0x02B6B2u, &fat_goon_puncher_setup_enemy_behaviour_data, 1, 0 },
	{ "fat_goon_jumper_setup_enemy_behaviour", 0x02B70Au, &fat_goon_jumper_setup_enemy_behaviour_data, 1, 0 },
	{ "mallet_goon_setup_enemy_behaviour", 0x02B762u, &mallet_goon_setup_enemy_behaviour_data, 1, 0 },
	{ "fat_goon_base_object_setup", 0x02B7C6u, &fat_goon_base_object_setup_data, 6, 6 },
	{ "fat_goon_drop_routes", 0x02B822u, &fat_goon_drop_routes_data, 4, 0 },
	{ "fat_goon_entrances", 0x02B84Au, &fat_goon_entrances_data, 2, 0 },
	{ "fat_goon_from_back_xs", 0x02B890u, &fat_goon_from_back_xs_data, 2, 0 },
	{ "fat_goon_thrower_pick_up_child", 0x02B8ACu, &fat_goon_thrower_pick_up_child_data, 8, 8 },
	{ "delayed_fat_goon_starts", 0x02B8C0u, &delayed_fat_goon_starts_data, 4, 0 },
	{ "fat_goon_descent_child", 0x02B8E6u, &fat_goon_descent_child_data, 8, 8 },
	{ "fat_goon_descent_starts", 0x02B8EEu, &fat_goon_descent_starts_data, 4, 0 },
	{ "descent_balloon_setup", 0x02B8FEu, &descent_balloon_setup_data, 6, 6 },
	{ "fat_goon_body_box", 0x02B904u, &fat_goon_body_box_data, 8, 8 },
	{ "fat_goon_bump_move_box", 0x02B90Cu, &fat_goon_bump_move_box_data, 8, 8 },
	{ "fat_goon_walk_up_hit_box", 0x02B914u, &fat_goon_walk_up_hit_box_data, 8, 8 },
	{ "fat_goon_body_slam_fall_box", 0x02B91Cu, &fat_goon_body_slam_fall_box_data, 8, 8 },
	{ "fat_goon_strike_hit_box", 0x02B924u, &fat_goon_strike_hit_box_data, 8, 8 },
	{ "fat_goon_reach_strike_hit_box", 0x02B92Cu, &fat_goon_reach_strike_hit_box_data, 8, 8 },
	{ "fat_goon_heavy_strike_hit_box", 0x02B934u, &fat_goon_heavy_strike_hit_box_data, 8, 8 },
	{ "fat_goon_strike_waits_by_players", 0x02B974u, &fat_goon_strike_waits_by_players_data, 1, 0 },
	{ "fat_goon_hold_animations", 0x02B995u, &fat_goon_hold_animations_data, 1, 0 },
	{ "fat_goon_jump_in_xs", 0x02B9A5u, &fat_goon_jump_in_xs_data, 2, 0 },
	{ "fat_goon_from_below_xs", 0x02B9B9u, &fat_goon_from_below_xs_data, 2, 0 },
	{ "cleared_wave_child_1", 0x02B9C5u, &cleared_wave_child_1_data, 8, 8 },
	{ "cleared_wave_child_2", 0x02B9CDu, &cleared_wave_child_2_data, 8, 8 },
	{ "cleared_wave_child_3", 0x02B9D5u, &cleared_wave_child_3_data, 8, 8 },
	{ "cleared_wave_child_4", 0x02B9DDu, &cleared_wave_child_4_data, 8, 8 },
	{ "enemy_waves_end_enemies", 0x02B9F1u, &enemy_waves_end_enemies_data, 1, 0 },
	{ "enemy_wave_spawn_lists", 0x02B9FEu, &enemy_wave_spawn_lists_data, 2, 0 },
	{ "enemy_waves_next_wave_enemies", 0x02BA18u, &enemy_waves_next_wave_enemies_data, 1, 0 },
	{ "moe_spawner_setup", 0x02BD72u, &moe_spawner_setup_data, 6, 6 },
	{ "moe_spawner_object_child", 0x02BD78u, &moe_spawner_object_child_data, 8, 8 },
	{ "burger_eater_setup", 0x02BD88u, &burger_eater_setup_data, 6, 6 },
	{ "burger_eater_drop_food_child", 0x02BD8Eu, &burger_eater_drop_food_child_data, 8, 8 },
	{ "drink_vendor_setup", 0x02BDA2u, &drink_vendor_setup_data, 6, 6 },
	{ "drink_vendor_let_out_child", 0x02BDA8u, &drink_vendor_let_out_child_data, 8, 8 },
	{ "krustyland_door_setup", 0x02BDBCu, &krustyland_door_setup_data, 6, 6 },
	{ "krustyland_doors", 0x02BDC2u, &krustyland_doors_data, 4, 0 },
	{ "caged_gorilla_leaper_child", 0x02BE0Bu, &caged_gorilla_leaper_child_data, 8, 8 },
	{ "caged_gorilla_leaper_setup", 0x02BE13u, &caged_gorilla_leaper_setup_data, 6, 6 },
	{ "prop_setup", 0x02BE1Du, &prop_setup_data, 6, 6 },
	{ "props", 0x02BE23u, &props_data, 4, 0 },
	{ "poster_setup", 0x02BE57u, &poster_setup_data, 6, 6 },
	{ "poster_pair_setup", 0x02BE61u, &poster_pair_setup_data, 6, 6 },
	{ "poster_pair_child", 0x02BE67u, &poster_pair_child_data, 8, 8 },
	{ "bleeding_gums_murphy_setup", 0x02BE79u, &bleeding_gums_murphy_setup_data, 6, 6 },
	{ "dream_ball_fling_setup", 0x02BE83u, &dream_ball_fling_setup_data, 6, 6 },
	{ "dream_ball_flings", 0x02BE89u, &dream_ball_flings_data, 4, 0 },
	{ "cemetery_pieces", 0x02BEA5u, &cemetery_pieces_data, 4, 0 },
	{ "cemetery_piece_setup", 0x02BED1u, &cemetery_piece_setup_data, 6, 6 },
	{ "floor_blocker_setup", 0x02BEE5u, &floor_blocker_setup_data, 6, 6 },
	{ "floor_blocker_shape_1", 0x02BEF3u, &floor_blocker_shape_1_data, 1, 0 },
	{ "floor_blocker_shape_2", 0x02BEFFu, &floor_blocker_shape_2_data, 1, 0 },
	{ "floor_blocker_shape_3", 0x02BF0Bu, &floor_blocker_shape_3_data, 1, 0 },
	{ "goon_hat_throw_setup", 0x02BF3Fu, &goon_hat_throw_setup_data, 6, 6 },
	{ "police_car_setup", 0x02BF63u, &police_car_setup_data, 6, 6 },
	{ "police_car_arrivals", 0x02BF69u, &police_car_arrivals_data, 4, 0 },
	{ "obstacle_settle_box", 0x02DA98u, &obstacle_settle_box_data, 8, 8 },
	{ "obstacle_knocked_box", 0x02DAA0u, &obstacle_knocked_box_data, 8, 8 },
	{ "carried_obstacle_fly_box", 0x02DAA8u, &carried_obstacle_fly_box_data, 8, 8 },
	{ "throwable_throw_box", 0x02DAB8u, &throwable_throw_box_data, 8, 8 },
	{ "throwable_rebound_box", 0x02DAC0u, &throwable_rebound_box_data, 8, 8 },
	{ "timed_throwable_throw_box", 0x02DAD0u, &timed_throwable_throw_box_data, 8, 8 },
	{ "obstacle_smash_box", 0x02DAD8u, &obstacle_smash_box_data, 8, 8 },
	{ "platform_scenery_launch_box", 0x02DB10u, &platform_scenery_launch_box_data, 8, 8 },
	{ "running_animal_thrown_box", 0x02DB20u, &running_animal_thrown_box_data, 8, 8 },
	{ "bouncing_throwable_throw_box", 0x02DB30u, &bouncing_throwable_throw_box_data, 8, 8 },
	{ "cemetery_obstacle_break_child", 0x02DB52u, &cemetery_obstacle_break_child_data, 8, 8 },
	{ "cemetery_obstacle_xs", 0x02DB58u, &cemetery_obstacle_xs_data, 2, 0 },
	{ "cemetery_obstacle_food", 0x02DB68u, &cemetery_obstacle_food_data, 1, 0 },
	{ "cemetery_obstacle_setup", 0x02DBA8u, &cemetery_obstacle_setup_data, 6, 6 },
	{ "moes_street_scenery_riser_setup", 0x02DBDCu, &moes_street_scenery_riser_setup_data, 6, 6 },
	{ "moes_street_scenery_dropper_setup", 0x02DBECu, &moes_street_scenery_dropper_setup_data, 6, 6 },
	{ "moes_street_scenery_floor_edge_flags", 0x02DBF2u, &moes_street_scenery_floor_edge_flags_data, 1, 0 },
	{ "moes_street_scenery_edge_floor_cells", 0x02DC12u, &moes_street_scenery_edge_floor_cells_data, 6, 0 },
	{ "moes_street_scenery_floor_cells", 0x02DC18u, &moes_street_scenery_floor_cells_data, 6, 0 },
	{ "police_car_door_setup", 0x02DC28u, &police_car_door_setup_data, 6, 6 },
	{ "police_car_doors", 0x02DC2Eu, &police_car_doors_data, 4, 0 },
	{ "carried_obstacle_setup", 0x02DC91u, &carried_obstacle_setup_data, 6, 6 },
	{ "throwable_setup", 0x02DCB9u, &throwable_setup_data, 6, 6 },
	{ "platform_scenery_setup", 0x02DCDBu, &platform_scenery_setup_data, 6, 6 },
	{ "platform_scenery_shape_1", 0x02DCE1u, &platform_scenery_shape_1_data, 1, 0 },
	{ "platform_scenery_shape_2", 0x02DCEDu, &platform_scenery_shape_2_data, 1, 0 },
	{ "platform_scenery_shape_3", 0x02DCF9u, &platform_scenery_shape_3_data, 1, 0 },
	{ "platform_scenery_shape_4", 0x02DD05u, &platform_scenery_shape_4_data, 1, 0 },
	{ "platform_scenery_shape_5", 0x02DD11u, &platform_scenery_shape_5_data, 1, 0 },
	{ "platform_scenery_crash_debris_1", 0x02DD23u, &platform_scenery_crash_debris_1_data, 8, 8 },
	{ "platform_scenery_crash_debris_2", 0x02DD29u, &platform_scenery_crash_debris_2_data, 8, 8 },
	{ "scenery_debris_setup", 0x02DD37u, &scenery_debris_setup_data, 6, 6 },
	{ "charging_scenery_shape_1", 0x02DD4Du, &charging_scenery_shape_1_data, 1, 0 },
	{ "charging_scenery_shape_2", 0x02DD59u, &charging_scenery_shape_2_data, 1, 0 },
	{ "charging_scenery_shape_3", 0x02DD65u, &charging_scenery_shape_3_data, 1, 0 },
	{ "plain_floor_shape", 0x02DD71u, &plain_floor_shape_data, 1, 0 },
	{ "charging_scenery_setup", 0x02DD7Du, &charging_scenery_setup_data, 6, 6 },
	{ "player_objects", 0x02DD83u, &player_objects_data, 2, 0 },
	{ "charging_scenery_goon_left", 0x02DD8Bu, &charging_scenery_goon_left_data, 8, 8 },
	{ "charging_scenery_goon_right", 0x02DD93u, &charging_scenery_goon_right_data, 8, 8 },
	{ "obstacle_heights", 0x02DDB1u, &obstacle_heights_data, 1, 0 },
	{ "heavy_obstacle_setup", 0x02DDCDu, &heavy_obstacle_setup_data, 6, 6 },
	{ "solid_scenery_setup", 0x02DDDFu, &solid_scenery_setup_data, 6, 6 },
	{ "boulder_setup", 0x02DDEFu, &boulder_setup_data, 6, 6 },
	{ "boulder_drops", 0x02DDF5u, &boulder_drops_data, 4, 0 },
	{ "gorge_rock_setup", 0x02DE0Bu, &gorge_rock_setup_data, 6, 6 },
	{ "shaken_bit_setup", 0x02DE15u, &shaken_bit_setup_data, 6, 6 },
	{ "shaken_object_setup", 0x02DE23u, &shaken_object_setup_data, 6, 6 },
	{ "shaken_object_land_child", 0x02DE29u, &shaken_object_land_child_data, 8, 8 },
	{ "shaking_scenery_flags", 0x02DE39u, &shaking_scenery_flags_data, 1, 0 },
	{ "shaking_scenery_kinds", 0x02DE3Fu, &shaking_scenery_kinds_data, 4, 0 },
	{ "shaking_scenery_child_1", 0x02DE75u, &shaking_scenery_child_1_data, 8, 8 },
	{ "shaking_scenery_child_2", 0x02DE7Du, &shaking_scenery_child_2_data, 8, 8 },
	{ "shaking_scenery_child_3", 0x02DE85u, &shaking_scenery_child_3_data, 8, 8 },
	{ "shaking_scenery_child_4", 0x02DE8Du, &shaking_scenery_child_4_data, 8, 8 },
	{ "shaking_scenery_animation_runs", 0x02DE95u, &shaking_scenery_animation_runs_data, 4, 0 },
	{ "shaking_scenery_setup", 0x02DEADu, &shaking_scenery_setup_data, 6, 6 },
	{ "shaking_scenery_bit_1", 0x02DEC1u, &shaking_scenery_bit_1_data, 8, 8 },
	{ "shaking_scenery_bit_2", 0x02DEC9u, &shaking_scenery_bit_2_data, 8, 8 },
	{ "shaking_scenery_drop_food_child", 0x02DED5u, &shaking_scenery_drop_food_child_data, 8, 8 },
	{ "running_animals", 0x02DEF9u, &running_animals_data, 4, 0 },
	{ "running_animal_timings", 0x02DF05u, &running_animal_timings_data, 2, 0 },
	{ "running_animal_setup", 0x02DF0Bu, &running_animal_setup_data, 6, 6 },
	{ "bouncing_throwable_setup", 0x02DF25u, &bouncing_throwable_setup_data, 6, 6 },
	{ "dreamland_obstacle_setup", 0x02DF41u, &dreamland_obstacle_setup_data, 6, 6 },
	{ "dreamland_obstacle_drops", 0x02DF47u, &dreamland_obstacle_drops_data, 4, 0 },
	{ "bird_item_setup", 0x02DF7Du, &bird_item_setup_data, 6, 6 },
	{ "woman_in_apron_body_box", 0x02DF83u, &woman_in_apron_body_box_data, 8, 8 },
	{ "woman_in_apron_device_strike_box", 0x02DF8Bu, &woman_in_apron_device_strike_box_data, 8, 8 },
	{ "rising_scenery_camera_xs", 0x02DFA1u, &rising_scenery_camera_xs_data, 2, 0 },
	{ "rising_scenery_setup", 0x02DFA5u, &rising_scenery_setup_data, 6, 6 },
	{ "woman_in_apron_device_setup", 0x02DFBBu, &woman_in_apron_device_setup_data, 6, 6 },
	{ "woman_in_apron_child", 0x02DFD1u, &woman_in_apron_child_data, 8, 8 },
	{ "woman_in_apron_setup", 0x02DFD9u, &woman_in_apron_setup_data, 6, 6 },
	{ "rabbit_setup", 0x02DFEDu, &rabbit_setup_data, 6, 6 },
	{ "looping_scenery_setup", 0x02FA0Cu, &looping_scenery_setup_data, 6, 6 },
	{ "looping_scenery_moves", 0x02FA12u, &looping_scenery_moves_data, 4, 0 },
	{ "unused_walking_donut_setup", 0x02FA50u, &unused_walking_donut_setup_data, 6, 6 },
	{ "unused_obstacle_setup", 0x02FA62u, &unused_obstacle_setup_data, 6, 6 },
	{ "food_jump_out_setup", 0x02FA96u, &food_jump_out_setup_data, 6, 6 },
	{ "food_hit_kinds", 0x02FACEu, &food_hit_kinds_data, 1, 0 },
	{ "food_setup", 0x02FADEu, &food_setup_data, 6, 6 },
	{ "girl_with_food_setup", 0x02FAFAu, &girl_with_food_setup_data, 6, 6 },
	{ "sideshow_bob_setup", 0x02FB5Eu, &sideshow_bob_setup_data, 6, 6 },
	{ "sideshow_bob_drop_food_child", 0x02FB64u, &sideshow_bob_drop_food_child_data, 8, 8 },
	{ "carried_item_setup", 0x02FB80u, &carried_item_setup_data, 6, 6 },
	{ "carried_item_kinds", 0x02FBB8u, &carried_item_kinds_data, 1, 0 },
	{ "bystanders", 0x02FBCBu, &bystanders_data, 4, 0 },
	{ "bystander_setup", 0x02FBD9u, &bystander_setup_data, 6, 6 },
	{ "fireman_goon_setup_enemy_behaviour", 0x02FBEFu, &fireman_goon_setup_enemy_behaviour_data, 1, 0 },
	{ "fireman_goon_object_setup", 0x02FC53u, &fireman_goon_object_setup_data, 6, 6 },
	{ "fireman_goon_starts", 0x02FC59u, &fireman_goon_starts_data, 4, 0 },
	{ "fireman_goon_put_in_missile_child", 0x02FC73u, &fireman_goon_put_in_missile_child_data, 8, 8 },
	{ "fireman_goon_missile_setup", 0x02FC81u, &fireman_goon_missile_setup_data, 6, 6 },
	{ "kent_brockman_setup", 0x02FC99u, &kent_brockman_setup_data, 6, 6 },
	{ "kent_brockman_damage_animations", 0x02FC9Fu, &kent_brockman_damage_animations_data, 1, 0 },
	{ "one_eared_rabbit_body_box", 0x02FCA6u, &one_eared_rabbit_body_box_data, 8, 8 },
	{ "one_eared_rabbit_strike_hit_box", 0x02FCB6u, &one_eared_rabbit_strike_hit_box_data, 8, 8 },
	{ "clown_on_ball_body_box", 0x02FCBEu, &clown_on_ball_body_box_data, 8, 8 },
	{ "clown_on_ball_strike_box", 0x02FCC6u, &clown_on_ball_strike_box_data, 8, 8 },
	{ "teacup_goon_body_box", 0x02FCCEu, &teacup_goon_body_box_data, 8, 8 },
	{ "teacup_goon_leap_off_box", 0x02FCD6u, &teacup_goon_leap_off_box_data, 8, 8 },
	{ "one_eared_rabbit_behaviour", 0x02FCE6u, &one_eared_rabbit_behaviour_data, 1, 0 },
	{ "clown_on_ball_start_enemy_behaviour", 0x02FD3Eu, &clown_on_ball_start_enemy_behaviour_data, 1, 0 },
	{ "krustyland_child_limits_by_players", 0x02FDA2u, &krustyland_child_limits_by_players_data, 1, 0 },
	{ "teacup_goon_ride_put_in_arms_child", 0x02FDA7u, &teacup_goon_ride_put_in_arms_child_data, 8, 8 },
	{ "teacup_goon_ride_end_child", 0x02FDADu, &teacup_goon_ride_end_child_data, 8, 8 },
	{ "teacup_goon_ride_setup", 0x02FDBFu, &teacup_goon_ride_setup_data, 6, 6 },
	{ "teacup_goon_ride_arm_put_in_riders_child", 0x02FDC5u, &teacup_goon_ride_arm_put_in_riders_child_data, 8, 8 },
	{ "teacup_goon_piece_setup", 0x02FDD3u, &teacup_goon_piece_setup_data, 6, 6 },
	{ "teacup_goon_beaten_child", 0x02FDF3u, &teacup_goon_beaten_child_data, 8, 8 },
	{ "teacup_goon_attributes_by_health", 0x02FDFFu, &teacup_goon_attributes_by_health_data, 1, 0 },
	{ "teacup_goon_setup", 0x02FE01u, &teacup_goon_setup_data, 6, 6 },
	{ "one_eared_rabbit_setup", 0x02FE27u, &one_eared_rabbit_setup_data, 6, 6 },
	{ "clown_ball_setup", 0x02FE53u, &clown_ball_setup_data, 6, 6 },
	{ "clown_on_ball_setup", 0x02FE65u, &clown_on_ball_setup_data, 6, 6 },
	{ "clown_on_ball_poses", 0x02FE6Bu, &clown_on_ball_poses_data, 2, 0 },
	{ "clown_on_ball_pause_waits_by_rank", 0x02FE87u, &clown_on_ball_pause_waits_by_rank_data, 1, 0 },
	{ "orbit_cosines", 0x02FE8Fu, &orbit_cosines_data, 1, 0 },
	{ "caged_gorilla_body_box", 0x02FED7u, &caged_gorilla_body_box_data, 8, 8 },
	{ "caged_gorilla_hit_box", 0x02FEDFu, &caged_gorilla_hit_box_data, 8, 8 },
	{ "krustyland_bear_setup", 0x02FF23u, &krustyland_bear_setup_data, 6, 6 },
	{ "caged_gorilla_setup", 0x02FF35u, &caged_gorilla_setup_data, 6, 6 },
	{ "caged_gorilla_idle_animations", 0x02FF3Bu, &caged_gorilla_idle_animations_data, 1, 0 },
	{ "buzzing_chaser_setup", 0x02FF49u, &buzzing_chaser_setup_data, 6, 6 },
	{ "bluebird_setup", 0x02FF65u, &bluebird_setup_data, 6, 6 },
	{ "bluebird_entries", 0x02FF6Bu, &bluebird_entries_data, 8, 0 },
	{ "bluebird_launches", 0x02FF8Bu, &bluebird_launches_data, 8, 0 },
	{ "random_pose_figure_setup", 0x02FFA7u, &random_pose_figure_setup_data, 6, 6 },
	{ "random_pose_figures", 0x02FFADu, &random_pose_figures_data, 4, 0 },
	{ "unused_homer_object_setup", 0x02FFD5u, &unused_homer_object_setup_data, 6, 6 },
	{ "cloud_devil_drop_bolt_child", 0x030FAEu, &cloud_devil_drop_bolt_child_data, 8, 8 },
	{ "zombie_body_box", 0x031890u, &zombie_body_box_data, 8, 8 },
	{ "zombie_swipe_hit_box", 0x031898u, &zombie_swipe_hit_box_data, 8, 8 },
	{ "zombie_leap_rise_box", 0x0318A0u, &zombie_leap_rise_box_data, 8, 8 },
	{ "ghost_on_rope_body_box", 0x0318A8u, &ghost_on_rope_body_box_data, 8, 8 },
	{ "ghost_on_rope_drop_box", 0x0318B0u, &ghost_on_rope_drop_box_data, 8, 8 },
	{ "zombie_behaviour", 0x0318C0u, &zombie_behaviour_data, 1, 0 },
	{ "wandering_zombie_object_setup", 0x031982u, &wandering_zombie_object_setup_data, 6, 6 },
	{ "wandering_zombie_moves", 0x031988u, &wandering_zombie_moves_data, 4, 0 },
	{ "zombie_object_setup", 0x0319D4u, &zombie_object_setup_data, 6, 6 },
	{ "zombie_behaviours", 0x0319DAu, &zombie_behaviours_data, 4, 0 },
	{ "ghost_on_rope_object_setup", 0x031A2Au, &ghost_on_rope_object_setup_data, 6, 6 },
	{ "ghost_on_rope_drop_starts", 0x031A30u, &ghost_on_rope_drop_starts_data, 4, 0 },
	{ "rising_zombie_appearances", 0x031A56u, &rising_zombie_appearances_data, 4, 0 },
	{ "rising_zombie_object_setup", 0x031A72u, &rising_zombie_object_setup_data, 6, 6 },
	{ "grabbing_zombie_behaviour", 0x031A88u, &grabbing_zombie_behaviour_data, 1, 0 },
	{ "grabbing_zombie_object_setup", 0x031AECu, &grabbing_zombie_object_setup_data, 6, 6 },
	{ "grabbing_zombie_entrances", 0x031AF8u, &grabbing_zombie_entrances_data, 2, 0 },
	{ "grabbing_zombie_hold_animations", 0x031B0Au, &grabbing_zombie_hold_animations_data, 1, 0 },
	{ "lumberjack_body_box", 0x031B0Eu, &lumberjack_body_box_data, 8, 8 },
	{ "lumberjack_axe_swing_box", 0x031B16u, &lumberjack_axe_swing_box_data, 8, 8 },
	{ "gorilla_body_box", 0x031B1Eu, &gorilla_body_box_data, 8, 8 },
	{ "gorilla_punch_hit_box", 0x031B26u, &gorilla_punch_hit_box_data, 8, 8 },
	{ "gorilla_leap_rise_box", 0x031B2Eu, &gorilla_leap_rise_box_data, 8, 8 },
	{ "lumberjack_behaviour", 0x031B36u, &lumberjack_behaviour_data, 1, 0 },
	{ "gorilla_behaviour", 0x031B8Eu, &gorilla_behaviour_data, 1, 0 },
	{ "lumberjack_object_setup", 0x031BF2u, &lumberjack_object_setup_data, 6, 6 },
	{ "lumberjack_pause_loops_by_players", 0x031C0Cu, &lumberjack_pause_loops_by_players_data, 1, 0 },
	{ "gorilla_object_setup", 0x031C1Du, &gorilla_object_setup_data, 6, 6 },
	{ "gorilla_entrances", 0x031C3Bu, &gorilla_entrances_data, 4, 0 },
	{ "gorilla_leap_speeds", 0x031C5Du, &gorilla_leap_speeds_data, 2, 0 },
	{ "knight_body_box", 0x031C6Fu, &knight_body_box_data, 8, 8 },
	{ "knight_strike_hit_box", 0x031C77u, &knight_strike_hit_box_data, 8, 8 },
	{ "knight_behaviour", 0x031C7Fu, &knight_behaviour_data, 1, 0 },
	{ "knight_fall_child", 0x031CE9u, &knight_fall_child_data, 8, 8 },
	{ "knight_object_setup", 0x031CF1u, &knight_object_setup_data, 6, 6 },
	{ "knight_entrances", 0x031CF7u, &knight_entrances_data, 4, 0 },
	{ "knight_entrance_styles", 0x031D51u, &knight_entrance_styles_data, 2, 0 },
	{ "lightning_bolt_object_setup", 0x031D8Bu, &lightning_bolt_object_setup_data, 6, 6 },
	{ "cloud_devil_sweep_ways", 0x031DA1u, &cloud_devil_sweep_ways_data, 1, 0 },
	{ "cloud_devil_headings", 0x031DA8u, &cloud_devil_headings_data, 1, 0 },
	{ "cloud_devil_sweep_rates", 0x031DAFu, &cloud_devil_sweep_rates_data, 1, 0 },
	{ "cloud_devil_start_x", 0x031DB6u, &cloud_devil_start_x_data, 2, 0 },
	{ "cloud_devil_object_setup", 0x031DC2u, &cloud_devil_object_setup_data, 6, 6 },
	{ "cloud_devil_hurt_shakes", 0x031DD8u, &cloud_devil_hurt_shakes_data, 1, 0 },
	{ "cloud_devil_bob_up", 0x031DDCu, &cloud_devil_bob_up_data, 1, 0 },
	{ "cloud_devil_bob_down", 0x031DFCu, &cloud_devil_bob_down_data, 1, 0 },
	{ "cloud_devil_shot_waits", 0x031E1Cu, &cloud_devil_shot_waits_data, 1, 0 },
	{ "cloud_devil_slow_velocities", 0x031E20u, &cloud_devil_slow_velocities_data, 4, 0 },
	{ "cloud_devil_fast_velocities", 0x031E60u, &cloud_devil_fast_velocities_data, 4, 0 },
	{ "spark_shot_object_setup", 0x031EF4u, &spark_shot_object_setup_data, 6, 6 },
	{ "belly_dancer_thrower_object_setup", 0x031F10u, &belly_dancer_thrower_object_setup_data, 6, 6 },
	{ "belly_dancer_thrower_throw_child", 0x031F16u, &belly_dancer_thrower_throw_child_data, 8, 8 },
	{ "walking_woman_in_apron_object_setup", 0x031F2Au, &walking_woman_in_apron_object_setup_data, 6, 6 },
	{ "moe_object_setup", 0x031F44u, &moe_object_setup_data, 6, 6 },
	{ "belly_dancer_poses", 0x031F52u, &belly_dancer_poses_data, 2, 0 },
	{ "belly_dancer_watcher_object_setup", 0x031F58u, &belly_dancer_watcher_object_setup_data, 6, 6 },
	{ "barney_bystander_object_setup", 0x031F74u, &barney_bystander_object_setup_data, 6, 6 },
	{ "barney_animations", 0x031F7Au, &barney_animations_data, 1, 0 },
	{ "woman_in_green_carrier_object_setup", 0x031F92u, &woman_in_green_carrier_object_setup_data, 6, 6 },
	{ "woman_in_green_carrier_pick_up_child", 0x031F98u, &woman_in_green_carrier_pick_up_child_data, 8, 8 },
	{ "bouncing_prop_bounce_off_edge_box", 0x0338A4u, &bouncing_prop_bounce_off_edge_box_data, 8, 8 },
	{ "bouncing_prop_bounce_start_box", 0x0338ACu, &bouncing_prop_bounce_start_box_data, 8, 8 },
	{ "bouncing_prop_object_setup", 0x0338CEu, &bouncing_prop_object_setup_data, 6, 6 },
	{ "ninja_body_box", 0x0338D8u, &ninja_body_box_data, 8, 8 },
	{ "ninja_hop_strike_hit_box", 0x0338E8u, &ninja_hop_strike_hit_box_data, 8, 8 },
	{ "ninja_jump_attack_dive_box", 0x0338F0u, &ninja_jump_attack_dive_box_data, 8, 8 },
	{ "ninja_crouch_strike_hit_box", 0x0338F8u, &ninja_crouch_strike_hit_box_data, 8, 8 },
	{ "ninja_fighter_behaviour", 0x033900u, &ninja_fighter_behaviour_data, 1, 0 },
	{ "ninja_behaviour", 0x033958u, &ninja_behaviour_data, 1, 0 },
	{ "ninja_thrower_behaviour", 0x0339B0u, &ninja_thrower_behaviour_data, 1, 0 },
	{ "ninja_object_setup", 0x033A32u, &ninja_object_setup_data, 6, 6 },
	{ "ninja_entrance_steps", 0x033A72u, &ninja_entrance_steps_data, 1, 0 },
	{ "ninja_split_child", 0x033A7Du, &ninja_split_child_data, 8, 8 },
	{ "ninja_throw_release_child", 0x033A93u, &ninja_throw_release_child_data, 8, 8 },
	{ "ninja_star_object_setup", 0x033A9Du, &ninja_star_object_setup_data, 6, 6 },
	{ "ninja_attack_delays_by_players", 0x033AB5u, &ninja_attack_delays_by_players_data, 1, 0 },
	{ "robot_scrap_throw_box", 0x033AE0u, &robot_scrap_throw_box_data, 8, 8 },
	{ "robot_piece_object_setup", 0x033B00u, &robot_piece_object_setup_data, 6, 6 },
	{ "robot_pieces", 0x033B10u, &robot_pieces_data, 4, 0 },
	{ "robot_body_box", 0x033B38u, &robot_body_box_data, 8, 8 },
	{ "robot_punch_first_hit_box", 0x033B40u, &robot_punch_first_hit_box_data, 8, 8 },
	{ "robot_punch_second_hit_box", 0x033B48u, &robot_punch_second_hit_box_data, 8, 8 },
	{ "robot_behaviour", 0x033B70u, &robot_behaviour_data, 1, 0 },
	{ "hit_spark_times", 0x033BCCu, &hit_spark_times_data, 1, 0 },
	{ "robot_spark_object_setup", 0x033BD0u, &robot_spark_object_setup_data, 6, 6 },
	{ "robot_object_setup", 0x033BE2u, &robot_object_setup_data, 6, 6 },
	{ "robot_advance_shock_sparks_by_frame", 0x033C16u, &robot_advance_shock_sparks_by_frame_data, 2, 0 },
	{ "robot_near_shock_sparks_by_frame", 0x033C3Cu, &robot_near_shock_sparks_by_frame_data, 2, 0 },
	{ "robot_far_shock_sparks_by_frame", 0x033C76u, &robot_far_shock_sparks_by_frame_data, 2, 0 },
	{ "robot_actions_after_hit", 0x033CB8u, &robot_actions_after_hit_data, 1, 0 },
	{ "robot_status_after_hit", 0x033CC0u, &robot_status_after_hit_data, 1, 0 },
	{ "robot_piece_children", 0x033CC8u, &robot_piece_children_data, 8, 0 },
	{ "robot_launch_part_release_child", 0x033D10u, &robot_launch_part_release_child_data, 8, 8 },
	{ "robot_part_object_setup", 0x033D1Cu, &robot_part_object_setup_data, 6, 6 },
	{ "robot_part_zooms", 0x033D22u, &robot_part_zooms_data, 1, 0 },
	{ "goon_lift_object_setup", 0x033D62u, &goon_lift_object_setup_data, 6, 6 },
	{ "goon_lift_part_child_1", 0x033D68u, &goon_lift_part_child_1_data, 8, 8 },
	{ "goon_lift_part_child_2", 0x033D70u, &goon_lift_part_child_2_data, 8, 8 },
	{ "goon_lift_goon_1", 0x033D78u, &goon_lift_goon_1_data, 8, 8 },
	{ "goon_lift_goon_2", 0x033D80u, &goon_lift_goon_2_data, 8, 8 },
	{ "goon_lift_part_object_setup", 0x033D90u, &goon_lift_part_object_setup_data, 6, 6 },
	{ "channel_6_scenery_parts", 0x033D96u, &channel_6_scenery_parts_data, 4, 0 },
	{ "donut_body_box", 0x033D9Eu, &donut_body_box_data, 8, 8 },
	{ "donut_roll_go_box", 0x033DA6u, &donut_roll_go_box_data, 8, 8 },
	{ "donut_behaviour", 0x033DB6u, &donut_behaviour_data, 1, 0 },
	{ "donut_object_setup", 0x033E1Au, &donut_object_setup_data, 6, 6 },
	{ "walking_donut_entrances", 0x033E32u, &walking_donut_entrances_data, 2, 0 },
	{ "donut_throw_release_child", 0x033E56u, &donut_throw_release_child_data, 8, 8 },
	{ "donut_shot_object_setup", 0x033E62u, &donut_shot_object_setup_data, 6, 6 },
	{ "flying_saxophone_sweep_ways", 0x033E86u, &flying_saxophone_sweep_ways_data, 1, 0 },
	{ "flying_saxophone_headings", 0x033E8Du, &flying_saxophone_headings_data, 1, 0 },
	{ "flying_saxophone_sweep_rates", 0x033E94u, &flying_saxophone_sweep_rates_data, 1, 0 },
	{ "flying_saxophone_descent_slowdowns", 0x033E9Bu, &flying_saxophone_descent_slowdowns_data, 2, 0 },
	{ "flying_saxophone_descent_y_speeds", 0x033EA9u, &flying_saxophone_descent_y_speeds_data, 2, 0 },
	{ "flying_saxophone_object_setup", 0x033EB7u, &flying_saxophone_object_setup_data, 6, 6 },
	{ "flying_saxophone_hurt_shakes", 0x033F0Du, &flying_saxophone_hurt_shakes_data, 1, 0 },
	{ "flying_saxophone_bob_up", 0x033F11u, &flying_saxophone_bob_up_data, 1, 0 },
	{ "flying_saxophone_bob_down", 0x033F31u, &flying_saxophone_bob_down_data, 1, 0 },
	{ "flying_saxophone_shot_waits", 0x033F51u, &flying_saxophone_shot_waits_data, 1, 0 },
	{ "flying_saxophone_velocities", 0x033F55u, &flying_saxophone_velocities_data, 4, 0 },
	{ "flying_saxophone_shot_object_setup", 0x033FDDu, &flying_saxophone_shot_object_setup_data, 6, 6 },
	{ "flying_saxophone_shot_animations", 0x033FE3u, &flying_saxophone_shot_animations_data, 1, 0 },
	{ "flying_saxophone_shot_speeds", 0x033FE9u, &flying_saxophone_shot_speeds_data, 2, 0 },
	{ "unused_debug_tile_places", 0x0356E0u, &unused_debug_tile_places_data, 2, 0 },
	{ "dreamland_boss_body_box", 0x035768u, &dreamland_boss_body_box_data, 8, 8 },
	{ "dreamland_boss_attack_box", 0x035770u, &dreamland_boss_attack_box_data, 8, 8 },
	{ "dreamland_boss_defeat_burst_box", 0x035778u, &dreamland_boss_defeat_burst_box_data, 8, 8 },
	{ "boss_ball_land_box", 0x035788u, &boss_ball_land_box_data, 8, 8 },
	{ "dreamland_boss_next_states", 0x0357BCu, &dreamland_boss_next_states_data, 1, 0 },
	{ "dreamland_boss_states_after", 0x0357C1u, &dreamland_boss_states_after_data, 1, 0 },
	{ "dreamland_boss_object_setup", 0x0357D0u, &dreamland_boss_object_setup_data, 6, 6 },
	{ "dreamland_boss_chase_leg_times", 0x0357FEu, &dreamland_boss_chase_leg_times_data, 1, 0 },
	{ "dreamland_boss_second_change_flash_child", 0x035812u, &dreamland_boss_second_change_flash_child_data, 8, 8 },
	{ "dreamland_boss_bounce_animations", 0x03582Au, &dreamland_boss_bounce_animations_data, 1, 0 },
	{ "dreamland_boss_pose_times", 0x035832u, &dreamland_boss_pose_times_data, 1, 0 },
	{ "dreamland_boss_pose_animations", 0x03583Au, &dreamland_boss_pose_animations_data, 1, 0 },
	{ "dreamland_boss_leap_speeds", 0x03584Eu, &dreamland_boss_leap_speeds_data, 1, 0 },
	{ "dreamland_boss_leap_heights", 0x03585Eu, &dreamland_boss_leap_heights_data, 1, 0 },
	{ "dreamland_boss_spit_ball_child", 0x03588Cu, &dreamland_boss_spit_ball_child_data, 8, 8 },
	{ "dreamland_boss_repeat_animations", 0x0358A0u, &dreamland_boss_repeat_animations_data, 1, 0 },
	{ "dreamland_boss_put_out_chain_child", 0x0358BCu, &dreamland_boss_put_out_chain_child_data, 8, 8 },
	{ "dreamland_boss_approach_times", 0x0358C8u, &dreamland_boss_approach_times_data, 1, 0 },
	{ "dreamland_boss_launches", 0x035926u, &dreamland_boss_launches_data, 2, 0 },
	{ "boss_ball_object_setup", 0x03592Eu, &boss_ball_object_setup_data, 6, 6 },
	{ "boss_ball_fly_out_child", 0x03593Cu, &boss_ball_fly_out_child_data, 8, 8 },
	{ "boss_ball_trail_object_setup", 0x035948u, &boss_ball_trail_object_setup_data, 6, 6 },
	{ "dreamland_boss_shadow_object_setup", 0x035952u, &dreamland_boss_shadow_object_setup_data, 6, 6 },
	{ "chain_holder_put_out_chain_child", 0x035966u, &chain_holder_put_out_chain_child_data, 8, 8 },
	{ "chain_holder_object_setup", 0x03596Eu, &chain_holder_object_setup_data, 6, 6 },
	{ "dreamland_boss_chain_object_setup", 0x035988u, &dreamland_boss_chain_object_setup_data, 6, 6 },
	{ "dreamland_boss_chain_link_parameters", 0x03598Eu, &dreamland_boss_chain_link_parameters_data, 1, 0 },
	{ "dreamland_boss_chain_links", 0x0359A6u, &dreamland_boss_chain_links_data, 2, 0 },
	{ "dreamland_boss_chain_head_object_setup", 0x0359D6u, &dreamland_boss_chain_head_object_setup_data, 6, 6 },
	{ "dreamland_boss_lash_choices", 0x0359DCu, &dreamland_boss_lash_choices_data, 1, 0 },
	{ "dreamland_boss_lash_paths", 0x0359E4u, &dreamland_boss_lash_paths_data, 4, 0 },
	{ "dreamland_boss_lash_sound_times", 0x0359F0u, &dreamland_boss_lash_sound_times_data, 1, 0 },
	{ "dreamland_boss_first_lash_path", 0x0359F3u, &dreamland_boss_first_lash_path_data, 2, 0 },
	{ "dreamland_boss_dive_path", 0x035D72u, &dreamland_boss_dive_path_data, 2, 0 },
	{ "dreamland_boss_sines", 0x035FA3u, &dreamland_boss_sines_data, 1, 0 },
	{ "kid_in_sunglasses_setup", 0x036430u, &kid_in_sunglasses_setup_data, 6, 6 },
	{ "car_doors_setup", 0x03644Eu, &car_doors_setup_data, 6, 6 },
	{ "door_spawns", 0x036458u, &door_spawns_data, 9, 0 },
	{ "door_glass_setup", 0x036482u, &door_glass_setup_data, 6, 6 },
	{ "door_glass_openings", 0x036488u, &door_glass_openings_data, 4, 0 },
	{ "door_shop_setup", 0x0364F8u, &door_shop_setup_data, 6, 6 },
	{ "door_shop_openings", 0x0364FEu, &door_shop_openings_data, 4, 0 },
	{ "door_street_setup", 0x036547u, &door_street_setup_data, 6, 6 },
	{ "door_street_openings", 0x03654Du, &door_street_openings_data, 4, 0 },
	{ "team_move_attack_states", 0x039DD5u, &team_move_attack_states_data, 1, 0 },
	{ "carry_offsets_picking_up", 0x039DD9u, &carry_offsets_picking_up_data, 2, 0 },
	{ "player_combo_next_moves", 0x039DEBu, &player_combo_next_moves_data, 1, 0 },
	{ "player_combo_moves", 0x039DF7u, &player_combo_moves_data, 4, 0 },
	{ "player_jump_attack_settings", 0x039E07u, &player_jump_attack_settings_data, 2, 0 },
	{ "carry_offsets_throwing", 0x039E1Bu, &carry_offsets_throwing_data, 2, 0 },
	{ "throw_release_offsets", 0x039E23u, &throw_release_offsets_data, 2, 0 },
	{ "hit_spark_height", 0x039E3Bu, &hit_spark_height_data, 1, 0 },
	{ "hit_spark_height_in_air", 0x039E3Cu, &hit_spark_height_in_air_data, 1, 0 },
	{ "team_move_animation_offsets", 0x039E3Du, &team_move_animation_offsets_data, 1, 0 },
	{ "carry_offsets_still", 0x039E45u, &carry_offsets_still_data, 2, 0 },
	{ "carry_offsets_walking", 0x039E55u, &carry_offsets_walking_data, 2, 0 },
	{ "pickup_vitality", 0x039EADu, &pickup_vitality_data, 1, 0 },
	{ "team_moves", 0x039EB1u, &team_moves_data, 8, 0 },
	{ "player_walk_velocities", 0x039F21u, &player_walk_velocities_data, 4, 0 },
	{ "team_walk_velocities", 0x039F5Du, &team_walk_velocities_data, 4, 0 },
	{ "player_attack_boxes", 0x039F99u, &player_attack_boxes_data, 2, 0 },
	{ "team_move_box_widths", 0x039FD1u, &team_move_box_widths_data, 1, 0 },
	{ "stage_8_boss_state_starts", 0x03BA3Au, &stage_8_boss_state_starts_data, 2, 0 },
	{ "stage_8_boss_speak_child", 0x03BA78u, &stage_8_boss_speak_child_data, 8, 8 },
	{ "stage_8_boss_throw_child_1", 0x03BA7Eu, &stage_8_boss_throw_child_1_data, 8, 8 },
	{ "stage_8_boss_throw_child_2", 0x03BA84u, &stage_8_boss_throw_child_2_data, 8, 8 },
	{ "stage_8_boss_throw_child_3", 0x03BA8Cu, &stage_8_boss_throw_child_3_data, 8, 8 },
	{ "stage_8_boss_box", 0x03BA94u, &stage_8_boss_box_data, 4, 4 },
	{ "stage_8_boss_wind_up_box", 0x03BA98u, &stage_8_boss_wind_up_box_data, 4, 4 },
	{ "stage_8_boss_stop_throwing_chances_by_players", 0x03BAA5u, &stage_8_boss_stop_throwing_chances_by_players_data, 1, 0 },
	{ "stage_8_boss_bombs_by_players", 0x03BAA9u, &stage_8_boss_bombs_by_players_data, 1, 0 },
	{ "stage_8_boss_run_speeds_by_players", 0x03BAADu, &stage_8_boss_run_speeds_by_players_data, 1, 0 },
	{ "stage_8_boss_hit_limits_address", 0x03BAB1u, &stage_8_boss_hit_limits_address_data, 2, 0 },
	{ "stage_8_boss_invulnerable_times_by_players", 0x03BAB5u, &stage_8_boss_invulnerable_times_by_players_data, 1, 0 },
	{ "stage_8_boss_run_skip_attack_chances_by_players", 0x03BAB9u, &stage_8_boss_run_skip_attack_chances_by_players_data, 1, 0 },
	{ "stage_8_boss_beaten_healths_by_players", 0x03BABDu, &stage_8_boss_beaten_healths_by_players_data, 1, 0 },
	{ "stage_8_boss_retreat_speeds_by_players", 0x03BAC1u, &stage_8_boss_retreat_speeds_by_players_data, 1, 0 },
	{ "stage_8_boss_walk_speeds_by_players", 0x03BAC5u, &stage_8_boss_walk_speeds_by_players_data, 1, 0 },
	{ "stage_8_boss_jump_speeds_by_players", 0x03BAC9u, &stage_8_boss_jump_speeds_by_players_data, 1, 0 },
	{ "stage_8_boss_dash_speeds_by_players", 0x03BACDu, &stage_8_boss_dash_speeds_by_players_data, 1, 0 },
	{ "stage_8_boss_jump_bomb_player_limits", 0x03BAD1u, &stage_8_boss_jump_bomb_player_limits_data, 1, 0 },
	{ "stage_8_boss_bomb_blast_box", 0x03BADEu, &stage_8_boss_bomb_blast_box_data, 4, 4 },
	{ "burns_robot_volleys_by_players", 0x03BB5Au, &burns_robot_volleys_by_players_data, 1, 0 },
	{ "burns_robot_shot_y_speeds", 0x03BB76u, &burns_robot_shot_y_speeds_data, 2, 0 },
	{ "burns_robot_healths", 0x03BB80u, &burns_robot_healths_data, 1, 0 },
	{ "burns_robot_beaten_healths", 0x03BB85u, &burns_robot_beaten_healths_data, 2, 0 },
	{ "burns_robot_second_attack_chances_by_players", 0x03BBA3u, &burns_robot_second_attack_chances_by_players_data, 1, 0 },
	{ "burns_robot_shot_times", 0x03BBA7u, &burns_robot_shot_times_data, 2, 0 },
	{ "burns_robot_held_part_times", 0x03BBC7u, &burns_robot_held_part_times_data, 2, 0 },
	{ "burns_robot_quick_attack_chances", 0x03BBE7u, &burns_robot_quick_attack_chances_data, 2, 0 },
	{ "burns_robot_animations", 0x03BBF9u, &burns_robot_animations_data, 2, 0 },
	{ "burns_robot_part_records", 0x03BD21u, &burns_robot_part_records_data, 8, 0 },
	{ "zoom_steps", 0x03BDE7u, &zoom_steps_data, 2, 0 },
	{ "scripted_object_scripts", 0x03D8B5u, &scripted_object_scripts_data, 2, 0 },
	{ "football_player_child", 0x03DD9Au, &football_player_child_data, 8, 8 },
	{ "football_player_box", 0x03DDA2u, &football_player_box_data, 4, 4 },
	{ "football_player_attack_delays_by_players", 0x03DDA6u, &football_player_attack_delays_by_players_data, 1, 0 },
	{ "football_player_speed_ranges_by_rank", 0x03DDAAu, &football_player_speed_ranges_by_rank_data, 1, 0 },
	{ "football_player_beaten_vitality", 0x03DDB9u, &football_player_beaten_vitality_data, 1, 0 },
	{ "football_player_gauge_healths", 0x03DDBDu, &football_player_gauge_healths_data, 1, 0 },
	{ "football_player_throw_child", 0x03DDC2u, &football_player_throw_child_data, 8, 8 },
	{ "football_player_charge_child", 0x03DDC8u, &football_player_charge_child_data, 8, 8 },
	{ "football_box", 0x03DDCEu, &football_box_data, 4, 4 },
	{ "football_line_piece_box", 0x03DDD2u, &football_line_piece_box_data, 4, 4 },
	{ "football_player_line_pieces", 0x03DDD6u, &football_player_line_pieces_data, 2, 0 },
	{ "football_line_piece_child", 0x03DDE6u, &football_line_piece_child_data, 8, 8 },
	{ "bear_start_child_1", 0x03DE14u, &bear_start_child_1_data, 8, 8 },
	{ "bear_start_child_2", 0x03DE1Cu, &bear_start_child_2_data, 8, 8 },
	{ "bear_start_child_3", 0x03DE24u, &bear_start_child_3_data, 8, 8 },
	{ "bear_part_offsets", 0x03DE2Cu, &bear_part_offsets_data, 3, 0 },
	{ "bear_box", 0x03DE50u, &bear_box_data, 4, 4 },
	{ "bear_boulder_child_1", 0x03DE54u, &bear_boulder_child_1_data, 8, 8 },
	{ "bear_boulder_child_2", 0x03DE5Cu, &bear_boulder_child_2_data, 8, 8 },
	{ "bear_attack_delays_by_players", 0x03DE64u, &bear_attack_delays_by_players_data, 1, 0 },
	{ "bear_beaten_vitality", 0x03DE67u, &bear_beaten_vitality_data, 1, 0 },
	{ "bear_gauge_healths", 0x03DE6Bu, &bear_gauge_healths_data, 1, 0 },
	{ "bear_walk_speeds", 0x03DE70u, &bear_walk_speeds_data, 1, 0 },
	{ "bear_charge_speeds_by_rank", 0x03DE80u, &bear_charge_speeds_by_rank_data, 2, 0 },
	{ "bear_charge_box", 0x03DE90u, &bear_charge_box_data, 4, 4 },
	{ "bear_change_child", 0x03DE94u, &bear_change_child_data, 8, 8 },
	{ "bear_part_flights", 0x03DE9Cu, &bear_part_flights_data, 4, 0 },
	{ "stage_3_boss_child", 0x03DF08u, &stage_3_boss_child_data, 8, 8 },
	{ "stage_3_boss_arrive_child", 0x03DF10u, &stage_3_boss_arrive_child_data, 8, 8 },
	{ "stage_3_boss_box", 0x03DF16u, &stage_3_boss_box_data, 4, 0 },
	{ "stage_3_boss_attack_box", 0x03DF22u, &stage_3_boss_attack_box_data, 4, 0 },
	{ "stage_3_bosses_joined_box", 0x03DF2Eu, &stage_3_bosses_joined_box_data, 4, 4 },
	{ "stage_3_boss_strike_box", 0x03DF32u, &stage_3_boss_strike_box_data, 4, 4 },
	{ "stage_3_boss_slow_attack_chances_by_players", 0x03DF36u, &stage_3_boss_slow_attack_chances_by_players_data, 1, 0 },
	{ "stage_3_boss_follow_up_chances_by_players", 0x03DF39u, &stage_3_boss_follow_up_chances_by_players_data, 1, 0 },
	{ "stage_3_boss_beaten_vitality", 0x03DF3Du, &stage_3_boss_beaten_vitality_data, 1, 0 },
	{ "stage_3_boss_walk_speeds_1", 0x03DF42u, &stage_3_boss_walk_speeds_1_data, 1, 0 },
	{ "stage_3_boss_walk_speeds_2", 0x03DF52u, &stage_3_boss_walk_speeds_2_data, 1, 0 },
	{ "marge_cloud_state_starts", 0x03DF7Cu, &marge_cloud_state_starts_data, 2, 0 },
	{ "marge_cloud_box", 0x03DF9Au, &marge_cloud_box_data, 4, 4 },
	{ "marge_cloud_windup_box", 0x03DF9Eu, &marge_cloud_windup_box_data, 4, 4 },
	{ "marge_cloud_beaten_vitality", 0x03DFA1u, &marge_cloud_beaten_vitality_data, 1, 0 },
	{ "player_line_up_orders", 0x03F04Cu, &player_line_up_orders_data, 1, 0 },
	{ "story_player_place_offsets", 0x03F05Cu, &story_player_place_offsets_data, 4, 0 },
	{ "story_scripts", 0x03F078u, &story_scripts_data, 2, 0 },
	{ "player_overhead_heights", 0x03FE77u, &player_overhead_heights_data, 1, 0 },
	{ "player_throw_heights", 0x03FE7Bu, &player_throw_heights_data, 1, 0 },
	{ "player_balloon_animations", 0x03FE7Fu, &player_balloon_animations_data, 1, 0 },
	{ "pair_balloon_players", 0x03FE84u, &pair_balloon_players_data, 1, 0 },
	{ "player_state_classes", 0x03FE94u, &player_state_classes_data, 1, 0 },
	{ "story_scene_settings", 0x03FEDCu, &story_scene_settings_data, 1, 0 },
	{ "attract_opening_picture", 0x041066u, &attract_opening_picture_data, 5, 0 },
	{ "attract_bart_scene_picture", 0x04106Bu, &attract_bart_scene_picture_data, 5, 0 },
	{ "attract_homer_scene_picture", 0x041070u, &attract_homer_scene_picture_data, 5, 0 },
	{ "attract_lisa_scene_picture_1", 0x041075u, &attract_lisa_scene_picture_1_data, 5, 0 },
	{ "attract_lisa_scene_picture_2", 0x04107Au, &attract_lisa_scene_picture_2_data, 5, 0 },
	{ "attract_marge_scene_picture_2", 0x041089u, &attract_marge_scene_picture_2_data, 5, 0 },
	{ "attract_marge_scene_picture_1", 0x04108Eu, &attract_marge_scene_picture_1_data, 5, 0 },
	{ "attract_marge_scene_moving_picture", 0x041093u, &attract_marge_scene_moving_picture_data, 5, 0 },
	{ "attract_leap_picture_2", 0x041098u, &attract_leap_picture_2_data, 5, 0 },
	{ "attract_marge_scene_picture_3", 0x04109Du, &attract_marge_scene_picture_3_data, 5, 0 },
	{ "attract_marge_scene_picture_4", 0x0410A2u, &attract_marge_scene_picture_4_data, 5, 0 },
	{ "attract_leap_picture_1", 0x0410A7u, &attract_leap_picture_1_data, 5, 0 },
	{ "attract_leap_picture_3", 0x0410ACu, &attract_leap_picture_3_data, 5, 0 },
	{ "attract_bart_profile_pictures", 0x0410B1u, &attract_bart_profile_pictures_data, 5, 0 },
	{ "attract_homer_profile_pictures", 0x0410BBu, &attract_homer_profile_pictures_data, 5, 0 },
	{ "attract_lisa_profile_pictures", 0x0410C5u, &attract_lisa_profile_pictures_data, 5, 0 },
	{ "attract_marge_profile_pictures", 0x0410CFu, &attract_marge_profile_pictures_data, 5, 0 },
	{ "attract_maggie_profile_pictures", 0x0410D9u, &attract_maggie_profile_pictures_data, 5, 0 },
	{ "gauge_step_tiles", 0x0412FCu, &gauge_step_tiles_data, 2, 0 },
	{ "gauge_player_columns", 0x04130Eu, &gauge_player_columns_data, 2, 0 },
	{ "continue_count_blank_picture", 0x041405u, &continue_count_blank_picture_data, 1, 0 },
	{ "continue_picture", 0x0416A3u, &continue_picture_data, 1, 0 },
	{ "game_over_picture", 0x0416F4u, &game_over_picture_data, 1, 0 },
	{ "credit_picture", 0x041745u, &credit_picture_data, 1, 0 },
	{ "big_digits", 0x04174Eu, &big_digits_data, 4, 0 },
	{ "bcd_bit_values", 0x04177Au, &bcd_bit_values_data, 1, 0 },
	{ "rank_base", 0x041782u, &rank_base_data, 1, 0 },
	{ "rank_by_players", 0x041786u, &rank_by_players_data, 1, 0 },
	{ "rank_by_scene", 0x04178Au, &rank_by_scene_data, 1, 0 },
	{ "rank_step_times", 0x041796u, &rank_step_times_data, 2, 0 },
	{ "palette_sets_0_1", 0x05A000u, &palette_sets_0_1_data, 2, 0 },
	{ "palette_sets_0_2", 0x05A860u, &palette_sets_0_2_data, 2, 0 },
	{ "palette_sets_0_0", 0x05AF00u, &palette_sets_0_0_data, 2, 0 },
	{ "palette_sets_0_3", 0x05B1E0u, &palette_sets_0_3_data, 2, 0 },
	{ "palette_effects", 0x05C000u, &palette_effects_data, 2, 0 },
	{ "test_menu_cursor_steps", 0x05E502u, &test_menu_cursor_steps_data, 1, 0 },
	{ "test_mode_hex_digit_tiles", 0x05F5AEu, &test_mode_hex_digit_tiles_data, 1, 0 },
	{ "test_mode_texts", 0x05F5BEu, &test_mode_texts_data, 2, 0 },
	{ "test_text_player", 0x05F984u, &test_text_player_data, 1, 0 },
	{ "coin_setting_coin_digits", 0x05FA5Cu, &coin_setting_coin_digits_data, 1, 0 },
	{ "coin_setting_credit_digits", 0x05FA6Eu, &coin_setting_credit_digits_data, 1, 0 },
	{ "test_text_coin", 0x05FA9Bu, &test_text_coin_data, 1, 0 },
	{ "test_text_credit", 0x05FAA0u, &test_text_credit_data, 1, 0 },
	{ "test_text_normal", 0x05FABAu, &test_text_normal_data, 1, 0 },
	{ "test_text_monaural", 0x05FADEu, &test_text_monaural_data, 1, 0 },
	{ "test_text_stereo", 0x05FAE7u, &test_text_stereo_data, 1, 0 },
	{ "test_text_factory_setting", 0x05FAEEu, &test_text_factory_setting_data, 1, 0 },
	{ "test_text_upside_down", 0x05FB3Du, &test_text_upside_down_data, 1, 0 },
	{ "test_text_on", 0x05FB65u, &test_text_on_data, 1, 0 },
	{ "test_text_off", 0x05FB68u, &test_text_off_data, 1, 0 },
	{ "test_mode_palettes", 0x05FB6Cu, &test_mode_palettes_data, 34, 0 },
	{ "eeprom_address_signals", 0x05FCA7u, &eeprom_address_signals_data, 1, 0 },
	{ "eeprom_data_signals", 0x05FCB6u, &eeprom_data_signals_data, 1, 0 },
	{ "eeprom_wait_signal", 0x05FCCBu, &eeprom_wait_signal_data, 1, 0 },
	{ "eeprom_factory_settings", 0x05FD36u, &eeprom_factory_settings_data, 1, 0 },
	{ "portrait_areas", 0x05FDD8u, &portrait_areas_data, 4, 0 },
	{ "default_high_scores", 0x07E380u, &default_high_scores_data, 1, 0 },
	{ "coinages", 0x07E3EBu, &coinages_data, 1, 0 },
	{ "hex_digit_tiles", 0x07E435u, &hex_digit_tiles_data, 1, 0 },
	{ "score_additions", 0x07E445u, &score_additions_data, 2, 0 },
	{ "player_presses", 0x07E449u, &player_presses_data, 2, 0 },
	{ "step_sprite_priorities", 0x07E574u, &step_sprite_priorities_data, 1, 0 },
	{ "shadow_sprites", 0x07E585u, &shadow_sprites_data, 4, 0 },
	{ "animation_sets", 0x07E591u, &animation_sets_data, 2, 0 },
	{ "animation_sets_high", 0x07E5BBu, &animation_sets_high_data, 2, 0 },
	{ "demos", 0x07E6A1u, &demos_data, 2, 0 },
	{ "scene_routines", 0x07E7D3u, &scene_routines_data, 4, 0 },
	{ "step_scenes", 0x07E88Du, &step_scenes_data, 1, 0 },
	{ "fade_ranges", 0x07E97Fu, &fade_ranges_data, 4, 0 },
	{ "palette_clears", 0x07E9BBu, &palette_clears_data, 4, 0 },
	{ "layers", 0x07ECA1u, &layers_data, 18, 0 },
	{ "enemy_speeds_by_rank", 0x07EFD4u, &enemy_speeds_by_rank_data, 1, 0 },
	{ "object_list_sizes", 0x07EFF4u, &object_list_sizes_data, 1, 0 },
	{ "object_lists", 0x07EFF8u, &object_lists_data, 2, 0 },
	{ "enemy_limits_by_difficulty", 0x07F000u, &enemy_limits_by_difficulty_data, 1, 0 },
	{ "extra_enemies_by_scene", 0x07F008u, &extra_enemies_by_scene_data, 1, 0 },
	{ "cemetery_enemy_limits_by_players", 0x07F014u, &cemetery_enemy_limits_by_players_data, 1, 0 },
	{ "attackers_per_player", 0x07F031u, &attackers_per_player_data, 1, 0 },
	{ "sines", 0x07F061u, &sines_data, 1, 0 },
	{ "walk_sines", 0x07F0A2u, &walk_sines_data, 1, 0 },
	{ "arctangents", 0x07F0E3u, &arctangents_data, 1, 0 },
	{ "climb_speeds", 0x07F124u, &climb_speeds_data, 1, 0 },
	{ "goon_behaviour", 0x07F144u, &goon_behaviour_data, 88, 0 },
	{ "goon_setup", 0x07F1A8u, &goon_setup_data, 6, 0 },
	{ "fireman_goon_effect_setup", 0x07F290u, &fireman_goon_effect_setup_data, 6, 6 },
	{ "fireman_goon_effect_child", 0x07F296u, &fireman_goon_effect_child_data, 8, 8 },
	{ "hit_animations", 0x07F2ACu, &hit_animations_data, 1, 0 },
	{ "enemy_banks", 0x07F387u, &enemy_banks_data, 1, 0 },
	{ "object_list_1_banks", 0x07F4B0u, &object_list_1_banks_data, 1, 0 },
	{ "child_object_banks", 0x07F54Cu, &child_object_banks_data, 1, 0 },
	{ "stage_event_banks", 0x07F581u, &stage_event_banks_data, 1, 0 },
	{ "action_banks", 0x07F620u, &action_banks_data, 1, 0 },
	{ "unused_object_banks", 0x07F661u, &unused_object_banks_data, 1, 0 },
	{ "block_tile_flags", 0x07F67Cu, &block_tile_flags_data, 1, 0 },
};

const size_t game_table_count = 705;

/* the tables whose entries are places of the data, which the loader makes pointers of: their names, places and
   pointers, which data what is at 6000-7FFF is of, the bytes of each thing they lead to and whether others follow it */
const game_pointer_table game_pointer_tables[] =
{
	{ "bonus_1_player_records", 0x021BC8u, &bonus_1_player_records_data, BONUS_DATA, 7, false },
	{ "bonus_placements", 0x021C00u, &bonus_placements_data, BONUS_DATA, 8, false },
	{ "name_entry_pictures", 0x0235AEu, &name_entry_pictures_data, ENDING_DATA, 1, true },
	{ "staff_roll_titles", 0x023736u, &staff_roll_titles_data, ENDING_DATA, 1, true },
	{ "staff_roll_names", 0x0238B2u, &staff_roll_names_data, ENDING_DATA, 1, true },
	{ "absent_player_blanks", 0x02597Au, &absent_player_blanks_data, SCENES_DATA, 1, true },
	{ "game_texts", 0x0259E4u, &game_texts_data, SCENES_DATA, 1, true },
	{ "layer_scroll_records", 0x027A37u, &layer_scroll_records_data, STAGES_DATA, 4, false },
	{ "police_car_door_lists", 0x02DC3Eu, &police_car_door_lists_data, OBSTACLES_DATA, 1, true },
	{ "item_setups", 0x02FA70u, &item_setups_data, ITEMS_DATA, 6, false },
	{ "food_move_choices", 0x02FA9Cu, &food_move_choices_data, ITEMS_DATA, 8, false },
	{ "girl_with_food_partners", 0x02FB00u, &girl_with_food_partners_data, ITEMS_DATA, 8, false },
	{ "girl_with_food_food_drops", 0x02FB28u, &girl_with_food_food_drops_data, ITEMS_DATA, 8, false },
	{ "item_carrier_setups", 0x02FB7Au, &item_carrier_setups_data, ITEMS_DATA, 6, false },
	{ "item_carrier_items", 0x02FB92u, &item_carrier_items_data, ITEMS_DATA, 8, false },
	{ "flying_saxophone_volley_shots", 0x033EC7u, &flying_saxophone_volley_shots_data, ROBOTS_DATA, 8, false },
	{ "flying_saxophone_single_shots", 0x033EEFu, &flying_saxophone_single_shots_data, ROBOTS_DATA, 8, false },
	{ "dreamland_boss_vitality_level_rows", 0x0357C6u, &dreamland_boss_vitality_level_rows_data, DREAMLAND_BOSS_DATA, 1, true },
	{ "dreamland_boss_released_objects", 0x0358ECu, &dreamland_boss_released_objects_data, DREAMLAND_BOSS_DATA, 8, false },
	{ "door_spawn_lists", 0x036454u, &door_spawn_lists_data, SPAWNS_DATA, 1, true },
	{ "door_glass_enemy_lists", 0x036498u, &door_glass_enemy_lists_data, SPAWNS_DATA, 1, true },
	{ "door_shop_enemy_lists", 0x03650Au, &door_shop_enemy_lists_data, SPAWNS_DATA, 1, true },
	{ "door_street_enemy_lists", 0x03655Du, &door_street_enemy_lists_data, SPAWNS_DATA, 1, true },
	{ "burns_robot_hit_boxes", 0x03BC65u, &burns_robot_hit_boxes_data, STAGE_8_BOSSES_DATA, 8, false },
	{ "burns_robot_walk_speeds", 0x03BCD7u, &burns_robot_walk_speeds_data, STAGE_8_BOSSES_DATA, 1, true },
	{ "profile_moves", 0x0410E3u, &profile_moves_data, GAUGES_DATA, 5, false },
	{ "profile_texts", 0x041106u, &profile_texts_data, GAUGES_DATA, 1, true },
	{ "gauge_player_records", 0x041294u, &gauge_player_records_data, GAUGES_DATA, 24, false },
	{ "gauge_pictures", 0x041316u, &gauge_pictures_data, GAUGES_DATA, 1, true },
	{ "continue_digit_pictures", 0x0413F1u, &continue_digit_pictures_data, GAUGES_DATA, 1, true },
	{ "test_mode_words", 0x05F8F7u, &test_mode_words_data, TEST_MODE_DATA, 1, true },
	{ "test_player_records", 0x05FD88u, &test_player_records_data, TEST_MODE_DATA, 18, false },
	{ "hurt_effect_rows", 0x07E526u, &hurt_effect_rows_data, DATA_ALWAYS_THERE, 2, true },
	{ "player_records", 0x07E819u, &player_records_data, DATA_ALWAYS_THERE, 27, false },
	{ "stage_music_lists", 0x07E89Du, &stage_music_lists_data, DATA_ALWAYS_THERE, 2, true },
	{ "resumed_stage_music_lists", 0x07E8B5u, &resumed_stage_music_lists_data, DATA_ALWAYS_THERE, 2, true },
	{ "palette_sets", 0x07E9CBu, &palette_sets_data, PALETTES_DATA, 5, true },
	{ "palette_sets_high", 0x07EAEBu, &palette_sets_high_data, PALETTES_DATA, 5, true },
	{ "layer_maps", 0x07EC9Du, &layer_maps_data, DATA_ALWAYS_THERE, 18, false },
	{ "block_scenes_a", 0x07ECC9u, &block_scenes_a_data, DATA_ALWAYS_THERE, 4, true },
	{ "block_scenes_b", 0x07ECE9u, &block_scenes_b_data, DATA_ALWAYS_THERE, 4, true },
	{ "block_scenes_a_high", 0x07ED29u, &block_scenes_a_high_data, DATA_ALWAYS_THERE, 4, true },
	{ "block_scenes_b_high", 0x07EDBBu, &block_scenes_b_high_data, DATA_ALWAYS_THERE, 4, true },
	{ "layer_modes", 0x07EF55u, &layer_modes_data, DATA_ALWAYS_THERE, 2, true },
	{ "layer_modes_high", 0x07EF63u, &layer_modes_high_data, DATA_ALWAYS_THERE, 2, true },
	{ "tile_pictures", 0x07EFB5u, &tile_pictures_data, DATA_ALWAYS_THERE, 5, false },
	{ "spawn_list_places", 0x07EFBCu, &spawn_list_places_data, SPAWNS_DATA, 2, false },
};

const size_t game_pointer_table_count = 47;
