/**
 *    Name:        table.c
 *    Description: what the game starts with, what it does at each frame, and the tables it loads by name
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    31-12-2026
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
const void *bonus_result_no_points_text_data;
const void *bonus_result_box_tiles_data;
const void *wrestler_beaten_health_by_players_data;
const void *wrestler_shade_step_by_players_data;
const void *wrestler_animations_data;
const void *wrestler_hit_boxes_data;
const void *wrestler_jump_chances_by_rank_data;
const void *wrestler_quick_attack_chances_by_players_data;
const void *wrestler_guard_chances_by_players_data;
const void *wrestler_speeds_by_rank_data;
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
const void *stage_7_boss_door_open_times_by_rank_data;
const void *stage_7_boss_door_starts_data;
const void *stage_7_boss_door_ninja_child_data;
const void *stage_7_boss_door_speeds_data;
const void *stage_7_boss_door_distances_data;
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
const void *stage_3_part_2_layer_offsets_data;
const void *krusty_balloon_beaten_health_by_players_data;
const void *krusty_balloon_gauge_piece_health_by_players_data;
const void *krusty_balloon_animations_data;
const void *krusty_balloon_hit_boxes_data;
const void *krusty_balloon_hit_limits_by_players_data;
const void *krusty_balloon_quick_attack_chances_by_players_data;
const void *krusty_balloon_fly_off_chances_by_rank_data;
const void *krusty_balloon_speeds_by_rank_data;
const void *krusty_balloon_throw_y_speeds_data;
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
const void *goon_from_front_xs_data;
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
const void *goon_other_quick_strike_hit_box_data;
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
const void *shovel_goon_near_strike_waits_by_players_data;
const void *shovel_goon_far_strike_waits_by_players_data;
const void *hat_goon_throw_release_child_data;
const void *goon_bomb_burst_box_data;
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
const void *fat_goon_from_front_xs_data;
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
const void *charging_scenery_goon_left_data;
const void *charging_scenery_goon_right_data;
const void *obstacle_heights_data;
const void *obstacle_setup_data;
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
const void *woman_in_apron_device_body_box_data;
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
const void *zombie_leap_fall_box_data;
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
const void *gorilla_leap_box_data;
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
const void *ninja_hop_strike_and_slash_hit_box_data;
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
const void *goon_lift_part_starts_data;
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
const void *dreamland_boss_first_swing_path_data;
const void *dreamland_boss_beaten_path_data;
const void *dreamland_boss_sines_data;
const void *kid_in_sunglasses_setup_data;
const void *car_doors_setup_data;
const void *door_spawn_lists_data;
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
const void *team_attack_move_velocities_data;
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
const void *marge_cloud_attack_box_data;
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
const void *eeprom_factory_settings_data;
const void *portrait_records_data;
const void *portrait_areas_data;
const void *default_high_scores_data;
const void *coinages_data;
const void *hex_digit_tiles_data;
const void *score_additions_data;
const void *hurt_effect_rows_data;
const void *step_sprite_priorities_data;
const void *shadow_sprites_data;
const void *animation_sets_data;
const void *animation_sets_high_data;
const void *demos_data;
const void *player_records_data;
const void *step_scenes_data;
const void *stage_music_lists_data;
const void *resumed_stage_music_lists_data;
const void *fade_ranges_data;
const void *palette_clears_data;
const void *palette_sets_data;
const void *palette_sets_high_data;
const void *layer_maps_data;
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
const void *beaten_enemy_effect_setup_data;
const void *beaten_enemy_effect_child_data;
const void *hit_animations_data;
const void *block_tile_flags_data;

/* the kinds of record the game's data are made of, and the parts of those that lead to others: where each is in the C's
   record and in the assets', its bytes there, and what it leads to (game/program_data.h) */
enum
{
	DATA_BYTES,
	DATA_WORDS,
	LIST_BONUS_PLAYER,
	DATA_BONUS_PLAYER,
	LIST_PLACEMENT,
	DATA_PLACEMENT,
	DATA_XZ_OFFSET,
	DATA_STORY_KIND_OPERANDS,
	DATA_HIT_BOX,
	DATA_PLACE_SUFFIX,
	LIST_NAME_ENTRY_PLAYER,
	DATA_NAME_ENTRY_PLAYER,
	LIST_BYTES,
	DATA_NAME_ENTRY_COLUMN,
	DATA_DOOR_START,
	DATA_CHILD_OBJECT,
	DATA_EXIT_SPEED,
	DATA_STAGE_SLOT,
	DATA_CAMERA_ENTRY,
	DATA_CAMERA_CHECK,
	DATA_CAMERA_SCROLL,
	DATA_SHAKE_STEP,
	DATA_LAYER_OFFSET_STEP,
	DATA_STORY_OBJECT_START,
	DATA_OBJECT_SETUP,
	DATA_DESCENT_START,
	DATA_WAITING_HAT_GOON_START,
	DATA_GOON_WALK_IN_START,
	DATA_DELAYED_START,
	DATA_GOON_ENTRANCE,
	DATA_GOON_SIDE_ENTRY,
	DATA_GOON_RUN_IN_START,
	DATA_HAT_GOON_JUMP_IN_START,
	DATA_FAT_GOON_DROP_ROUTE,
	LIST_TIMED_SPAWN,
	DATA_TIMED_SPAWN,
	DATA_KRUSTYLAND_DOOR,
	DATA_DOOR_RELEASE,
	LIST_CHILD_OBJECT,
	DATA_PROP,
	DATA_DREAM_BALL_FLING,
	DATA_CEMETERY_PIECE,
	DATA_POLICE_CAR_ARRIVAL,
	DATA_FLOOR_COLUMN,
	DATA_POLICE_CAR_DOOR,
	LIST_LET_OUT,
	DATA_LET_OUT,
	DATA_BOULDER_DROP,
	DATA_PATTERN_START,
	DATA_SHAKING_SCENERY_ANIMATION_RUN,
	DATA_RUNNING_ANIMAL,
	DATA_RUNNING_ANIMAL_TIMING,
	DATA_OBSTACLE_DROP,
	DATA_LOOPING_SCENERY_MOVE,
	LIST_OBJECT_SETUP,
	LIST_FOOD_MOVE,
	DATA_FOOD_MOVE,
	DATA_BYSTANDER,
	DATA_BYSTANDER_ANIMATION_SET,
	DATA_FIREMAN_GOON_START,
	DATA_CLOWN_POSE,
	DATA_BLUEBIRD_ENTRY,
	DATA_BLUEBIRD_LAUNCH,
	DATA_RANDOM_POSE_FIGURE,
	DATA_TIMED_MOVE,
	DATA_BEHAVIOUR_CHOICE,
	DATA_DROP_START,
	DATA_APPEARANCE,
	DATA_TIMED_SPOT,
	DATA_GORILLA_ENTRANCE,
	DATA_KNIGHT_ENTRANCE,
	DATA_KNIGHT_ENTRANCE_STYLE,
	DATA_VELOCITY,
	DATA_POSE,
	DATA_ROBOT_PIECE,
	DATA_GOON_LIFT_PART_START,
	DATA_TIMED_STEP,
	DATA_LAUNCH,
	DATA_CHAIN_LINK,
	DATA_PATH_START,
	DATA_PATH_STEP,
	DATA_DOOR_OPENING,
	DATA_CARRIED_OFFSET,
	DATA_PLAYER_MOVE,
	DATA_TEAM_MOVE,
	DATA_ATTACK_BOX,
	DATA_STATE_START,
	DATA_BOSS_BOX,
	LIST_HIT_BOX,
	DATA_PART,
	DATA_LINE_PIECE,
	DATA_CAGE_PART_OFFSET,
	DATA_PART_FLIGHT,
	DATA_STORY_PLAYER_OFFSET,
	DATA_ATTRACT_PICTURE,
	LIST_PROFILE_MOVE,
	DATA_PROFILE_MOVE,
	LIST_GAUGE_PLAYER,
	DATA_GAUGE_PLAYER,
	DATA_GAUGE_STEP,
	DATA_GAUGE_COLUMN,
	DATA_BIG_DIGIT,
	LIST_PALETTE_EFFECT,
	DATA_PALETTE_EFFECT,
	DATA_PALETTE_EFFECT_STEP,
	DATA_TEST_PALETTE,
	LIST_PORTRAIT_RECORD,
	DATA_PORTRAIT_RECORD,
	DATA_PORTRAIT_AREA,
	DATA_SCORE_ADDITION,
	LIST_WORDS,
	DATA_SHADOW_SPRITE,
	DATA_ANIMATION_SET,
	LIST_LIST_ANIMATION_FRAME,
	LIST_ANIMATION_FRAME,
	DATA_ANIMATION_FRAME,
	DATA_LISTED_SPRITE,
	LIST_DEMO,
	DATA_DEMO,
	DATA_DEMO_INPUT,
	LIST_PLAYER,
	DATA_PLAYER,
	DATA_FADE_RANGE,
	DATA_PALETTE_CLEAR,
	LIST_PALETTE_LOAD,
	DATA_PALETTE_LOAD,
	LIST_LAYER_MAP,
	DATA_LAYER_MAP,
	LIST_MAP_AREA,
	DATA_MAP_AREA,
	DATA_MAP_STRIP,
	LIST_BLOCK_AREA,
	DATA_BLOCK_AREA,
	LIST_LAYER_MODE,
	DATA_LAYER_MODE,
	LIST_TILE_PICTURE_PLACE,
	DATA_TILE_PICTURE_PLACE,
	LIST_LIST_SPAWN,
	LIST_SPAWN,
	DATA_SPAWN,
};

static const game_record_part list_bonus_player_parts[] = { { 0, 0, DATA_LINK, DATA_BONUS_PLAYER, 0, 0, 0 } };
static const game_record_part list_placement_parts[] = { { 0, 0, DATA_LINK, DATA_PLACEMENT, 0, 0, 0 } };
static const game_record_part list_name_entry_player_parts[] = { { 0, 0, DATA_LINK, DATA_NAME_ENTRY_PLAYER, 0, 0, 0 } };
static const game_record_part list_bytes_parts[] = { { 0, 0, DATA_LINK, DATA_BYTES, 0, 0, 0 } };
static const game_record_part stage_slot_parts[] =
{
	{ offsetof(struct stage_slot, entries), 0, DATA_LINK, DATA_CAMERA_ENTRY, 0, 0x00, 0x00 },
};
static const game_record_part camera_entry_parts[] =
{
	{ offsetof(struct camera_entry, x), 0, 2, DATA_BYTES, 0, 0, 0 },
	{ offsetof(struct camera_entry, checks), 2, DATA_LINK, DATA_CAMERA_CHECK, 0, 0x00, 0x00 },
	{ offsetof(struct camera_entry, scroll), 2, DATA_LINK, DATA_CAMERA_SCROLL, 12, 0x00, 0x00 },
};
static const game_record_part object_setup_parts[] =
{
	{ offsetof(struct object_setup, kind), 0, 1, DATA_BYTES, 0, 0, 0 },
	{ offsetof(struct object_setup, animation), 1, 1, DATA_BYTES, 0, 0, 0 },
	{ offsetof(struct object_setup, box), 2, DATA_LINK, DATA_HIT_BOX, 0, 0x00, 0x00 },
	{ offsetof(struct object_setup, life), 4, 1, DATA_BYTES, 0, 0, 0 },
	{ offsetof(struct object_setup, points), 5, 1, DATA_BYTES, 0, 0, 0 },
};
static const game_record_part list_timed_spawn_parts[] = { { 0, 0, DATA_LINK, DATA_TIMED_SPAWN, 0, 0, 0 } };
static const game_record_part krustyland_door_parts[] =
{
	{ offsetof(struct krustyland_door, wait), 0, 1, DATA_BYTES, 0, 0, 0 },
	{ offsetof(struct krustyland_door, unused_x), 1, 1, DATA_BYTES, 0, 0, 0 },
	{ offsetof(struct krustyland_door, releases), 2, DATA_LINK, DATA_DOOR_RELEASE, 0, 0x00, 0x00 },
	{ offsetof(struct krustyland_door, released_object), 2, DATA_LINK, LIST_CHILD_OBJECT, -2, 0x00, 0x00 },
};
static const game_record_part list_child_object_parts[] = { { 0, 0, DATA_LINK, DATA_CHILD_OBJECT, 0, 0, 0 } };
static const game_record_part list_let_out_parts[] = { { 0, 0, DATA_LINK, DATA_LET_OUT, 0, 0, 0 } };
static const game_record_part let_out_parts[] =
{
	{ offsetof(struct let_out, players), 0, 1, DATA_BYTES, 0, 0, 0 },
	{ offsetof(struct let_out, child), 1, 8, DATA_BYTES, 0, 0, 0 },
};
static const game_record_part pattern_start_parts[] =
{
	{ offsetof(struct pattern_start, pattern), 0, DATA_LINK, DATA_BYTES, 0, 0x00, 0x00 },
	{ offsetof(struct pattern_start, kind), 2, 1, DATA_BYTES, 0, 0, 0 },
	{ offsetof(struct pattern_start, animation), 3, 1, DATA_BYTES, 0, 0, 0 },
};
static const game_record_part list_object_setup_parts[] = { { 0, 0, DATA_LINK, DATA_OBJECT_SETUP, 0, 0, 0 } };
static const game_record_part list_food_move_parts[] = { { 0, 0, DATA_LINK, DATA_FOOD_MOVE, 0, 0, 0 } };
static const game_record_part bystander_parts[] =
{
	{ offsetof(struct bystander, kind), 0, 1, DATA_BYTES, 0, 0, 0 },
	{ offsetof(struct bystander, place), 1, 1, DATA_BYTES, 0, 0, 0 },
	{ offsetof(struct bystander, animations), 2, DATA_LINK, DATA_BYSTANDER_ANIMATION_SET, 0, 0x00, 0x00 },
};
static const game_record_part random_pose_figure_parts[] =
{
	{ offsetof(struct random_pose_figure, kind), 0, 1, DATA_BYTES, 0, 0, 0 },
	{ offsetof(struct random_pose_figure, attributes), 1, 1, DATA_BYTES, 0, 0, 0 },
	{ offsetof(struct random_pose_figure, poses), 2, DATA_LINK, DATA_BYTES, 0, 0x00, 0x00 },
};
static const game_record_part behaviour_choice_parts[] =
{
	{ offsetof(struct behaviour_choice, state), 0, 1, DATA_BYTES, 0, 0, 0 },
	{ offsetof(struct behaviour_choice, flags), 1, 1, DATA_BYTES, 0, 0, 0 },
	{ offsetof(struct behaviour_choice, behaviour), 2, DATA_LINK, DATA_BYTES, 0, 0x00, 0x00 },
};
static const game_record_part path_start_parts[] =
{
	{ offsetof(struct path_start, path), 0, DATA_LINK, DATA_PATH_STEP, 0, 0x00, 0x00 },
	{ offsetof(struct path_start, wait), 2, 1, DATA_BYTES, 0, 0, 0 },
	{ offsetof(struct path_start, lash_time), 3, 1, DATA_BYTES, 0, 0, 0 },
};
static const game_record_part path_step_parts[] =
{
	{ offsetof(struct path_step, direction), 0, 1, DATA_BYTES, 0, 0, 0 },
	{ offsetof(struct path_step, speed), 1, 1, DATA_BYTES, 0, 0, 0 },
	{ offsetof(struct path_step, path), 0, DATA_LINK, DATA_PATH_STEP, 0, 0x00, 0x00 },
};
static const game_record_part list_hit_box_parts[] = { { 0, 0, DATA_LINK, DATA_HIT_BOX, 0, 0, 0 } };
static const game_record_part list_profile_move_parts[] = { { 0, 0, DATA_LINK, DATA_PROFILE_MOVE, 0, 0, 0 } };
static const game_record_part list_gauge_player_parts[] = { { 0, 0, DATA_LINK, DATA_GAUGE_PLAYER, 0, 0, 0 } };
static const game_record_part list_palette_effect_parts[] = { { 0, 0, DATA_LINK, DATA_PALETTE_EFFECT, 0, 0, 0 } };
static const game_record_part palette_effect_parts[] =
{
	{ offsetof(struct palette_effect, extra_colours), 2, 1, DATA_BYTES, 0, 0, 0 },
	{ offsetof(struct palette_effect, delay), 3, 1, DATA_BYTES, 0, 0, 0 },
	{ offsetof(struct palette_effect, steps), 0, DATA_BESIDE_IT, DATA_PALETTE_EFFECT_STEP, 4, 0, 0 },
};
static const game_record_part palette_effect_step_parts[] =
{
	{ offsetof(struct palette_effect_step, address), 0, 2, DATA_BYTES, 0, 0, 0 },
	{ offsetof(struct palette_effect_step, repeats), 1, 1, DATA_BYTES, 0, 0, 0 },
	{ offsetof(struct palette_effect_step, colour), 2, 2, DATA_BYTES, 0, 0, 0 },
	{ offsetof(struct palette_effect_step, again), 2, DATA_LINK, DATA_PALETTE_EFFECT_STEP, 0, 0xFF, 0x82 },
};
static const game_record_part test_palette_parts[] =
{
	{ offsetof(struct test_palette, destination), 0, 2, DATA_BYTES, 0, 0, 0 },
	{ offsetof(struct test_palette, colours[0]), 2, 2, DATA_BYTES, 0, 0, 0 },
	{ offsetof(struct test_palette, colours[1]), 4, 2, DATA_BYTES, 0, 0, 0 },
	{ offsetof(struct test_palette, colours[2]), 6, 2, DATA_BYTES, 0, 0, 0 },
	{ offsetof(struct test_palette, colours[3]), 8, 2, DATA_BYTES, 0, 0, 0 },
	{ offsetof(struct test_palette, colours[4]), 10, 2, DATA_BYTES, 0, 0, 0 },
	{ offsetof(struct test_palette, colours[5]), 12, 2, DATA_BYTES, 0, 0, 0 },
	{ offsetof(struct test_palette, colours[6]), 14, 2, DATA_BYTES, 0, 0, 0 },
	{ offsetof(struct test_palette, colours[7]), 16, 2, DATA_BYTES, 0, 0, 0 },
	{ offsetof(struct test_palette, colours[8]), 18, 2, DATA_BYTES, 0, 0, 0 },
	{ offsetof(struct test_palette, colours[9]), 20, 2, DATA_BYTES, 0, 0, 0 },
	{ offsetof(struct test_palette, colours[10]), 22, 2, DATA_BYTES, 0, 0, 0 },
	{ offsetof(struct test_palette, colours[11]), 24, 2, DATA_BYTES, 0, 0, 0 },
	{ offsetof(struct test_palette, colours[12]), 26, 2, DATA_BYTES, 0, 0, 0 },
	{ offsetof(struct test_palette, colours[13]), 28, 2, DATA_BYTES, 0, 0, 0 },
	{ offsetof(struct test_palette, colours[14]), 30, 2, DATA_BYTES, 0, 0, 0 },
	{ offsetof(struct test_palette, colours[15]), 32, 2, DATA_BYTES, 0, 0, 0 },
};
static const game_record_part list_portrait_record_parts[] = { { 0, 0, DATA_LINK, DATA_PORTRAIT_RECORD, 0, 0, 0 } };
static const game_record_part list_words_parts[] = { { 0, 0, DATA_LINK, DATA_WORDS, 0, 0, 0 } };
static const game_record_part animation_set_parts[] =
{
	{ offsetof(struct animation_set, animations), 0, DATA_LINK, LIST_LIST_ANIMATION_FRAME, 0, 0, 0 },
};
static const game_record_part list_list_animation_frame_parts[] = { { 0, 0, DATA_LINK, LIST_ANIMATION_FRAME, 0, 0, 0 } };
static const game_record_part list_animation_frame_parts[] = { { 0, 0, DATA_LINK, DATA_ANIMATION_FRAME, 0, 0, 0 } };
static const game_record_part animation_frame_parts[] =
{
	{ offsetof(struct animation_frame, sprites), 0, 1, DATA_BYTES, 0, 0, 0 },
	{ offsetof(struct animation_frame, time), 1, 1, DATA_BYTES, 0, 0, 0 },
	{ offsetof(struct animation_frame, list), 2, DATA_LINK, DATA_LISTED_SPRITE, 0, 0x80, 0x00 },
	{ offsetof(struct animation_frame, next), 2, DATA_LINK, DATA_ANIMATION_FRAME, 0, 0x80, 0x80 },
};
static const game_record_part list_demo_parts[] = { { 0, 0, DATA_LINK, DATA_DEMO, 0, 0, 0 } };
static const game_record_part demo_parts[] =
{
	{ offsetof(struct demo, players), 0, 1, DATA_BYTES, 0, 0, 0 },
	{ offsetof(struct demo, frames), 1, 2, DATA_BYTES, 0, 0, 0 },
	{ offsetof(struct demo, step), 3, 1, DATA_BYTES, 0, 0, 0 },
	{ offsetof(struct demo, inputs[0]), 4, DATA_LINK, DATA_DEMO_INPUT, 0, 0x00, 0x00 },
	{ offsetof(struct demo, inputs[1]), 6, DATA_LINK, DATA_DEMO_INPUT, 0, 0x00, 0x00 },
	{ offsetof(struct demo, inputs[2]), 8, DATA_LINK, DATA_DEMO_INPUT, 0, 0x00, 0x00 },
	{ offsetof(struct demo, inputs[3]), 10, DATA_LINK, DATA_DEMO_INPUT, 0, 0x00, 0x00 },
};
static const game_record_part list_player_parts[] = { { 0, 0, DATA_LINK, DATA_PLAYER, 0, 0, 0 } };
static const game_record_part list_palette_load_parts[] = { { 0, 0, DATA_LINK, DATA_PALETTE_LOAD, 0, 0, 0 } };
static const game_record_part palette_load_parts[] =
{
	{ offsetof(struct palette_load, colours), 0, DATA_LINK, DATA_WORDS, 0, 0x00, 0x00 },
	{ offsetof(struct palette_load, destination), 2, 2, DATA_BYTES, 0, 0, 0 },
	{ offsetof(struct palette_load, palettes), 4, 1, DATA_BYTES, 0, 0, 0 },
};
static const game_record_part list_layer_map_parts[] = { { 0, 0, DATA_LINK, DATA_LAYER_MAP, 0, 0, 0 } };
static const game_record_part layer_map_parts[] =
{
	{ offsetof(struct layer_map, maps), 6, DATA_LINK, LIST_MAP_AREA, 0, 0x00, 0x00 },
	{ offsetof(struct layer_map, maps_high), 16, DATA_LINK, LIST_MAP_AREA, 0, 0x00, 0x00 },
};
static const game_record_part list_map_area_parts[] = { { 0, 0, DATA_LINK, DATA_MAP_AREA, 0, 0, 0 } };
static const game_record_part map_area_parts[] =
{
	{ offsetof(struct map_area, strips), 0, DATA_LINK, DATA_MAP_STRIP, 0, 0x00, 0x00 },
};
static const game_record_part map_strip_parts[] =
{
	{ offsetof(struct map_strip, cells), 0, DATA_LINK, DATA_WORDS, 0, 0x00, 0x00 },
	{ offsetof(struct map_strip, text_cell), 0, 2, DATA_BYTES, 0, 0, 0 },
};
static const game_record_part list_block_area_parts[] = { { 0, 0, DATA_LINK, DATA_BLOCK_AREA, 0, 0, 0 } };
static const game_record_part block_area_parts[] =
{
	{ offsetof(struct block_area, blocks), 0, DATA_LINK, DATA_BYTES, 0, 0x00, 0x00 },
};
static const game_record_part list_layer_mode_parts[] = { { 0, 0, DATA_LINK, DATA_LAYER_MODE, 0, 0, 0 } };
static const game_record_part list_tile_picture_place_parts[] = { { 0, 0, DATA_LINK, DATA_TILE_PICTURE_PLACE, 0, 0, 0 } };
static const game_record_part tile_picture_place_parts[] =
{
	{ offsetof(struct tile_picture_place, tiles), 1, 2, DATA_BYTES, 0, 0, 0 },
	{ offsetof(struct tile_picture_place, picture), 3, DATA_LINK, DATA_BYTES, 0, 0x00, 0x00 },
	{ offsetof(struct tile_picture_place, cells), 3, DATA_LINK, DATA_BYTES, 3, 0x00, 0x00 },
};
static const game_record_part list_list_spawn_parts[] = { { 0, 0, DATA_LINK, LIST_SPAWN, 0, 0, 0 } };
static const game_record_part list_spawn_parts[] = { { 0, 0, DATA_LINK, DATA_SPAWN, 0, 0, 0 } };

const game_record game_records[] =
{
	{ "u8", 1, 1, NULL, 0 },
	{ "u16", 2, 2, NULL, 0 },
	{ "list_bonus_player", 2, sizeof(const void *), list_bonus_player_parts, 1 },
	{ "bonus_player", 7, 7, NULL, 0 },
	{ "list_placement", 2, sizeof(const void *), list_placement_parts, 1 },
	{ "placement", 8, 8, NULL, 0 },
	{ "xz_offset", 2, 2, NULL, 0 },
	{ "story_kind_operands", 2, 2, NULL, 0 },
	{ "hit_box", 8, 8, NULL, 0 },
	{ "place_suffix", 2, 2, NULL, 0 },
	{ "list_name_entry_player", 2, sizeof(const void *), list_name_entry_player_parts, 1 },
	{ "name_entry_player", 25, 25, NULL, 0 },
	{ "list_bytes", 2, sizeof(const void *), list_bytes_parts, 1 },
	{ "name_entry_column", 2, 2, NULL, 0 },
	{ "door_start", 4, 4, NULL, 0 },
	{ "child_object", 8, 8, NULL, 0 },
	{ "exit_speed", 4, 4, NULL, 0 },
	{ "stage_slot", 3, sizeof(struct stage_slot), stage_slot_parts, 1 },
	{ "camera_entry", 4, sizeof(struct camera_entry), camera_entry_parts, 3 },
	{ "camera_check", 3, 3, NULL, 0 },
	{ "camera_scroll", 7, 7, NULL, 0 },
	{ "shake_step", 2, 2, NULL, 0 },
	{ "layer_offset_step", 4, 4, NULL, 0 },
	{ "story_object_start", 10, 10, NULL, 0 },
	{ "object_setup", 6, sizeof(struct object_setup), object_setup_parts, 5 },
	{ "descent_start", 4, 4, NULL, 0 },
	{ "waiting_hat_goon_start", 4, 4, NULL, 0 },
	{ "goon_walk_in_start", 4, 4, NULL, 0 },
	{ "delayed_start", 4, 4, NULL, 0 },
	{ "goon_entrance", 2, 2, NULL, 0 },
	{ "goon_side_entry", 2, 2, NULL, 0 },
	{ "goon_run_in_start", 2, 2, NULL, 0 },
	{ "hat_goon_jump_in_start", 4, 4, NULL, 0 },
	{ "fat_goon_drop_route", 4, 4, NULL, 0 },
	{ "list_timed_spawn", 2, sizeof(const void *), list_timed_spawn_parts, 1 },
	{ "timed_spawn", 8, 8, NULL, 0 },
	{ "krustyland_door", 4, sizeof(struct krustyland_door), krustyland_door_parts, 4 },
	{ "door_release", 2, 2, NULL, 0 },
	{ "list_child_object", 2, sizeof(const void *), list_child_object_parts, 1 },
	{ "prop", 4, 4, NULL, 0 },
	{ "dream_ball_fling", 4, 4, NULL, 0 },
	{ "cemetery_piece", 4, 4, NULL, 0 },
	{ "police_car_arrival", 4, 4, NULL, 0 },
	{ "floor_column", 6, 6, NULL, 0 },
	{ "police_car_door", 4, 4, NULL, 0 },
	{ "list_let_out", 2, sizeof(const void *), list_let_out_parts, 1 },
	{ "let_out", 9, sizeof(struct let_out), let_out_parts, 2 },
	{ "boulder_drop", 4, 4, NULL, 0 },
	{ "pattern_start", 4, sizeof(struct pattern_start), pattern_start_parts, 3 },
	{ "shaking_scenery_animation_run", 4, 4, NULL, 0 },
	{ "running_animal", 4, 4, NULL, 0 },
	{ "running_animal_timing", 2, 2, NULL, 0 },
	{ "obstacle_drop", 4, 4, NULL, 0 },
	{ "looping_scenery_move", 4, 4, NULL, 0 },
	{ "list_object_setup", 2, sizeof(const void *), list_object_setup_parts, 1 },
	{ "list_food_move", 2, sizeof(const void *), list_food_move_parts, 1 },
	{ "food_move", 8, 8, NULL, 0 },
	{ "bystander", 4, sizeof(struct bystander), bystander_parts, 3 },
	{ "bystander_animation_set", 3, 3, NULL, 0 },
	{ "fireman_goon_start", 4, 4, NULL, 0 },
	{ "clown_pose", 2, 2, NULL, 0 },
	{ "bluebird_entry", 8, 8, NULL, 0 },
	{ "bluebird_launch", 8, 8, NULL, 0 },
	{ "random_pose_figure", 4, sizeof(struct random_pose_figure), random_pose_figure_parts, 3 },
	{ "timed_move", 4, 4, NULL, 0 },
	{ "behaviour_choice", 4, sizeof(struct behaviour_choice), behaviour_choice_parts, 3 },
	{ "drop_start", 4, 4, NULL, 0 },
	{ "appearance", 4, 4, NULL, 0 },
	{ "timed_spot", 2, 2, NULL, 0 },
	{ "gorilla_entrance", 4, 4, NULL, 0 },
	{ "knight_entrance", 4, 4, NULL, 0 },
	{ "knight_entrance_style", 2, 2, NULL, 0 },
	{ "velocity", 4, 4, NULL, 0 },
	{ "pose", 2, 2, NULL, 0 },
	{ "robot_piece", 4, 4, NULL, 0 },
	{ "goon_lift_part_start", 4, 4, NULL, 0 },
	{ "timed_step", 2, 2, NULL, 0 },
	{ "launch", 2, 2, NULL, 0 },
	{ "chain_link", 2, 2, NULL, 0 },
	{ "path_start", 4, sizeof(struct path_start), path_start_parts, 3 },
	{ "path_step", 2, sizeof(struct path_step), path_step_parts, 3 },
	{ "door_opening", 4, 4, NULL, 0 },
	{ "carried_offset", 2, 2, NULL, 0 },
	{ "player_move", 4, 4, NULL, 0 },
	{ "team_move", 8, 8, NULL, 0 },
	{ "attack_box", 2, 2, NULL, 0 },
	{ "state_start", 2, 2, NULL, 0 },
	{ "boss_box", 4, 4, NULL, 0 },
	{ "list_hit_box", 2, sizeof(const void *), list_hit_box_parts, 1 },
	{ "part", 8, 8, NULL, 0 },
	{ "line_piece", 2, 2, NULL, 0 },
	{ "cage_part_offset", 3, 3, NULL, 0 },
	{ "part_flight", 4, 4, NULL, 0 },
	{ "story_player_offset", 4, 4, NULL, 0 },
	{ "attract_picture", 5, 5, NULL, 0 },
	{ "list_profile_move", 2, sizeof(const void *), list_profile_move_parts, 1 },
	{ "profile_move", 5, 5, NULL, 0 },
	{ "list_gauge_player", 2, sizeof(const void *), list_gauge_player_parts, 1 },
	{ "gauge_player", 24, 24, NULL, 0 },
	{ "gauge_step", 2, 2, NULL, 0 },
	{ "gauge_column", 2, 2, NULL, 0 },
	{ "big_digit", 4, 4, NULL, 0 },
	{ "list_palette_effect", 2, sizeof(const void *), list_palette_effect_parts, 1 },
	{ "palette_effect", 4, sizeof(struct palette_effect), palette_effect_parts, 3 },
	{ "palette_effect_step", 4, sizeof(struct palette_effect_step), palette_effect_step_parts, 4 },
	{ "test_palette", 34, sizeof(struct test_palette), test_palette_parts, 17 },
	{ "list_portrait_record", 2, sizeof(const void *), list_portrait_record_parts, 1 },
	{ "portrait_record", 18, 18, NULL, 0 },
	{ "portrait_area", 4, 4, NULL, 0 },
	{ "score_addition", 2, 2, NULL, 0 },
	{ "list_words", 2, sizeof(const void *), list_words_parts, 1 },
	{ "shadow_sprite", 4, 4, NULL, 0 },
	{ "animation_set", 2, sizeof(struct animation_set), animation_set_parts, 1 },
	{ "list_list_animation_frame", 2, sizeof(const void *), list_list_animation_frame_parts, 1 },
	{ "list_animation_frame", 2, sizeof(const void *), list_animation_frame_parts, 1 },
	{ "animation_frame", 4, sizeof(struct animation_frame), animation_frame_parts, 4 },
	{ "listed_sprite", 6, 6, NULL, 0 },
	{ "list_demo", 2, sizeof(const void *), list_demo_parts, 1 },
	{ "demo", 12, sizeof(struct demo), demo_parts, 7 },
	{ "demo_input", 2, 2, NULL, 0 },
	{ "list_player", 2, sizeof(const void *), list_player_parts, 1 },
	{ "player", 27, 27, NULL, 0 },
	{ "fade_range", 4, 4, NULL, 0 },
	{ "palette_clear", 4, 4, NULL, 0 },
	{ "list_palette_load", 2, sizeof(const void *), list_palette_load_parts, 1 },
	{ "palette_load", 5, sizeof(struct palette_load), palette_load_parts, 3 },
	{ "list_layer_map", 2, sizeof(const void *), list_layer_map_parts, 1 },
	{ "layer_map", 18, sizeof(struct layer_map), layer_map_parts, 2 },
	{ "list_map_area", 2, sizeof(const void *), list_map_area_parts, 1 },
	{ "map_area", 4, sizeof(struct map_area), map_area_parts, 1 },
	{ "map_strip", 2, sizeof(struct map_strip), map_strip_parts, 2 },
	{ "list_block_area", 2, sizeof(const void *), list_block_area_parts, 1 },
	{ "block_area", 4, sizeof(struct block_area), block_area_parts, 1 },
	{ "list_layer_mode", 2, sizeof(const void *), list_layer_mode_parts, 1 },
	{ "layer_mode", 2, 2, NULL, 0 },
	{ "list_tile_picture_place", 2, sizeof(const void *), list_tile_picture_place_parts, 1 },
	{ "tile_picture_place", 5, sizeof(struct tile_picture_place), tile_picture_place_parts, 3 },
	{ "list_list_spawn", 2, sizeof(const void *), list_list_spawn_parts, 1 },
	{ "list_spawn", 2, sizeof(const void *), list_spawn_parts, 1 },
	{ "spawn", 8, 8, NULL, 0 },
};

const size_t game_record_count = 140;

/* the tables the C reads, by name: the loader points each to its data */
const game_table game_tables[] =
{
	{ "bonus_intro_sounds", &bonus_intro_sounds_data, DATA_WORDS },
	{ "bonus_1_player_records", &bonus_1_player_records_data, LIST_BONUS_PLAYER },
	{ "bonus_placements", &bonus_placements_data, LIST_PLACEMENT },
	{ "bonus_2_side_object_x_offsets", &bonus_2_side_object_x_offsets_data, DATA_BYTES },
	{ "bonus_2_shake_x_offsets", &bonus_2_shake_x_offsets_data, DATA_BYTES },
	{ "bonus_2_squash_zooms_x", &bonus_2_squash_zooms_x_data, DATA_BYTES },
	{ "bonus_2_squash_zooms_y", &bonus_2_squash_zooms_y_data, DATA_BYTES },
	{ "bonus_2_level_object_x_moves", &bonus_2_level_object_x_moves_data, DATA_BYTES },
	{ "bonus_2_level_object_offsets", &bonus_2_level_object_offsets_data, DATA_XZ_OFFSET },
	{ "bonus_2_player_x", &bonus_2_player_x_data, DATA_WORDS },
	{ "bonus_results_hop_speeds", &bonus_results_hop_speeds_data, DATA_BYTES },
	{ "bonus_result_text", &bonus_result_text_data, DATA_BYTES },
	{ "bonus_result_player_text", &bonus_result_player_text_data, DATA_BYTES },
	{ "bonus_result_no_points_text", &bonus_result_no_points_text_data, DATA_BYTES },
	{ "bonus_result_box_tiles", &bonus_result_box_tiles_data, DATA_BYTES },
	{ "wrestler_beaten_health_by_players", &wrestler_beaten_health_by_players_data, DATA_BYTES },
	{ "wrestler_shade_step_by_players", &wrestler_shade_step_by_players_data, DATA_BYTES },
	{ "wrestler_animations", &wrestler_animations_data, DATA_STORY_KIND_OPERANDS },
	{ "wrestler_hit_boxes", &wrestler_hit_boxes_data, DATA_HIT_BOX },
	{ "wrestler_jump_chances_by_rank", &wrestler_jump_chances_by_rank_data, DATA_BYTES },
	{ "wrestler_quick_attack_chances_by_players", &wrestler_quick_attack_chances_by_players_data, DATA_BYTES },
	{ "wrestler_guard_chances_by_players", &wrestler_guard_chances_by_players_data, DATA_BYTES },
	{ "wrestler_speeds_by_rank", &wrestler_speeds_by_rank_data, DATA_BYTES },
	{ "place_suffixes", &place_suffixes_data, DATA_PLACE_SUFFIX },
	{ "name_entry_player_records", &name_entry_player_records_data, LIST_NAME_ENTRY_PLAYER },
	{ "name_entry_cursor_zooms", &name_entry_cursor_zooms_data, DATA_BYTES },
	{ "name_entry_pictures", &name_entry_pictures_data, LIST_BYTES },
	{ "name_entry_columns", &name_entry_columns_data, DATA_NAME_ENTRY_COLUMN },
	{ "sprite_font_code_high", &sprite_font_code_high_data, DATA_BYTES },
	{ "sprite_font_codes", &sprite_font_codes_data, DATA_BYTES },
	{ "high_score_icons", &high_score_icons_data, DATA_BYTES },
	{ "ending_family_waits", &ending_family_waits_data, DATA_WORDS },
	{ "ending_placements", &ending_placements_data, DATA_PLACEMENT },
	{ "staff_roll_titles", &staff_roll_titles_data, LIST_BYTES },
	{ "staff_roll_names", &staff_roll_names_data, LIST_BYTES },
	{ "stage_7_boss_beaten_health_by_players", &stage_7_boss_beaten_health_by_players_data, DATA_BYTES },
	{ "stage_7_boss_gauge_piece_health_by_players", &stage_7_boss_gauge_piece_health_by_players_data, DATA_BYTES },
	{ "stage_7_boss_animations", &stage_7_boss_animations_data, DATA_STORY_KIND_OPERANDS },
	{ "stage_7_boss_hit_boxes", &stage_7_boss_hit_boxes_data, DATA_HIT_BOX },
	{ "stage_7_boss_charge_waits_by_players", &stage_7_boss_charge_waits_by_players_data, DATA_WORDS },
	{ "stage_7_boss_quick_attack_chances_by_players", &stage_7_boss_quick_attack_chances_by_players_data, DATA_BYTES },
	{ "stage_7_boss_jump_away_chances_by_players", &stage_7_boss_jump_away_chances_by_players_data, DATA_BYTES },
	{ "stage_7_boss_speeds_by_rank", &stage_7_boss_speeds_by_rank_data, DATA_BYTES },
	{ "stage_7_boss_door_open_times_by_rank", &stage_7_boss_door_open_times_by_rank_data, DATA_WORDS },
	{ "stage_7_boss_door_starts", &stage_7_boss_door_starts_data, DATA_DOOR_START },
	{ "stage_7_boss_door_ninja_child", &stage_7_boss_door_ninja_child_data, DATA_CHILD_OBJECT },
	{ "stage_7_boss_door_speeds", &stage_7_boss_door_speeds_data, DATA_WORDS },
	{ "stage_7_boss_door_distances", &stage_7_boss_door_distances_data, DATA_WORDS },
	{ "scene_placements", &scene_placements_data, DATA_PLACEMENT },
	{ "stage_end_exit_waits", &stage_end_exit_waits_data, DATA_BYTES },
	{ "stage_end_exit_speeds", &stage_end_exit_speeds_data, DATA_EXIT_SPEED },
	{ "absent_player_blanks", &absent_player_blanks_data, LIST_BYTES },
	{ "wave_cosines", &wave_cosines_data, DATA_BYTES },
	{ "game_texts", &game_texts_data, LIST_BYTES },
	{ "stage_slots", &stage_slots_data, DATA_STAGE_SLOT },
	{ "stage_5_scroll_parts", &stage_5_scroll_parts_data, DATA_WORDS },
	{ "screen_shake_steps", &screen_shake_steps_data, DATA_SHAKE_STEP },
	{ "screen_shake_lengths", &screen_shake_lengths_data, DATA_BYTES },
	{ "stage_3_part_2_layer_offsets", &stage_3_part_2_layer_offsets_data, DATA_LAYER_OFFSET_STEP },
	{ "krusty_balloon_beaten_health_by_players", &krusty_balloon_beaten_health_by_players_data, DATA_BYTES },
	{ "krusty_balloon_gauge_piece_health_by_players", &krusty_balloon_gauge_piece_health_by_players_data, DATA_BYTES },
	{ "krusty_balloon_animations", &krusty_balloon_animations_data, DATA_STORY_KIND_OPERANDS },
	{ "krusty_balloon_hit_boxes", &krusty_balloon_hit_boxes_data, DATA_HIT_BOX },
	{ "krusty_balloon_hit_limits_by_players", &krusty_balloon_hit_limits_by_players_data, DATA_BYTES },
	{ "krusty_balloon_quick_attack_chances_by_players", &krusty_balloon_quick_attack_chances_by_players_data, DATA_BYTES },
	{ "krusty_balloon_fly_off_chances_by_rank", &krusty_balloon_fly_off_chances_by_rank_data, DATA_BYTES },
	{ "krusty_balloon_speeds_by_rank", &krusty_balloon_speeds_by_rank_data, DATA_BYTES },
	{ "krusty_balloon_throw_y_speeds", &krusty_balloon_throw_y_speeds_data, DATA_WORDS },
	{ "stage_1_title_text", &stage_1_title_text_data, DATA_BYTES },
	{ "stage_2_title_text", &stage_2_title_text_data, DATA_BYTES },
	{ "stage_3_title_text", &stage_3_title_text_data, DATA_BYTES },
	{ "stage_4_title_text", &stage_4_title_text_data, DATA_BYTES },
	{ "stage_5_title_text", &stage_5_title_text_data, DATA_BYTES },
	{ "stage_6_title_text", &stage_6_title_text_data, DATA_BYTES },
	{ "stage_7_title_text", &stage_7_title_text_data, DATA_BYTES },
	{ "stage_8_title_text", &stage_8_title_text_data, DATA_BYTES },
	{ "stage_title_placements", &stage_title_placements_data, DATA_PLACEMENT },
	{ "story_1_marge_start", &story_1_marge_start_data, DATA_STORY_OBJECT_START },
	{ "story_1_homer_start", &story_1_homer_start_data, DATA_STORY_OBJECT_START },
	{ "story_1_bart_start", &story_1_bart_start_data, DATA_STORY_OBJECT_START },
	{ "story_1_lisa_start", &story_1_lisa_start_data, DATA_STORY_OBJECT_START },
	{ "story_1_text_start", &story_1_text_start_data, DATA_STORY_OBJECT_START },
	{ "story_1_smithers_start", &story_1_smithers_start_data, DATA_STORY_OBJECT_START },
	{ "story_1_first_goon_start", &story_1_first_goon_start_data, DATA_STORY_OBJECT_START },
	{ "story_1_second_goon_start", &story_1_second_goon_start_data, DATA_STORY_OBJECT_START },
	{ "story_1_street_object_start_1", &story_1_street_object_start_1_data, DATA_STORY_OBJECT_START },
	{ "story_1_street_object_start_2", &story_1_street_object_start_2_data, DATA_STORY_OBJECT_START },
	{ "story_1_street_text_start", &story_1_street_text_start_data, DATA_STORY_OBJECT_START },
	{ "story_1_redraw_text_start", &story_1_redraw_text_start_data, DATA_STORY_OBJECT_START },
	{ "story_1_pan_text_start", &story_1_pan_text_start_data, DATA_STORY_OBJECT_START },
	{ "story_1_last_view_text_start", &story_1_last_view_text_start_data, DATA_STORY_OBJECT_START },
	{ "story_1_smithers_drop_start", &story_1_smithers_drop_start_data, DATA_STORY_OBJECT_START },
	{ "goon_close_grabber_set_up_enemy_behaviour", &goon_close_grabber_set_up_enemy_behaviour_data, DATA_BYTES },
	{ "goon_striker_set_up_enemy_behaviour", &goon_striker_set_up_enemy_behaviour_data, DATA_BYTES },
	{ "goon_keeps_away_set_up_enemy_behaviour", &goon_keeps_away_set_up_enemy_behaviour_data, DATA_BYTES },
	{ "hat_goon_brawler_set_up_enemy_behaviour", &hat_goon_brawler_set_up_enemy_behaviour_data, DATA_BYTES },
	{ "goon_base_object_setup", &goon_base_object_setup_data, DATA_OBJECT_SETUP },
	{ "goon_entrance_body_box", &goon_entrance_body_box_data, DATA_HIT_BOX },
	{ "hat_goon_entrance_box", &hat_goon_entrance_box_data, DATA_HIT_BOX },
	{ "shovel_goon_rush_in_swing_box", &shovel_goon_rush_in_swing_box_data, DATA_HIT_BOX },
	{ "goon_balloon_setup", &goon_balloon_setup_data, DATA_OBJECT_SETUP },
	{ "goon_descent_child", &goon_descent_child_data, DATA_CHILD_OBJECT },
	{ "goon_descent_starts", &goon_descent_starts_data, DATA_DESCENT_START },
	{ "goon_from_front_xs", &goon_from_front_xs_data, DATA_WORDS },
	{ "waiting_hat_goon_starts", &waiting_hat_goon_starts_data, DATA_WAITING_HAT_GOON_START },
	{ "goon_walk_in_setup", &goon_walk_in_setup_data, DATA_OBJECT_SETUP },
	{ "goon_walk_in_starts", &goon_walk_in_starts_data, DATA_GOON_WALK_IN_START },
	{ "delayed_goon_starts", &delayed_goon_starts_data, DATA_DELAYED_START },
	{ "goon_entrances", &goon_entrances_data, DATA_GOON_ENTRANCE },
	{ "goon_side_entries", &goon_side_entries_data, DATA_GOON_SIDE_ENTRY },
	{ "goon_run_in_starts", &goon_run_in_starts_data, DATA_GOON_RUN_IN_START },
	{ "hat_goon_jump_in_starts", &hat_goon_jump_in_starts_data, DATA_HAT_GOON_JUMP_IN_START },
	{ "goon_drop_xs", &goon_drop_xs_data, DATA_WORDS },
	{ "umbrella_goon_xs", &umbrella_goon_xs_data, DATA_WORDS },
	{ "goon_strike_hit_box", &goon_strike_hit_box_data, DATA_HIT_BOX },
	{ "goon_action_body_box", &goon_action_body_box_data, DATA_HIT_BOX },
	{ "goon_quick_strike_hit_box", &goon_quick_strike_hit_box_data, DATA_HIT_BOX },
	{ "goon_other_quick_strike_hit_box", &goon_other_quick_strike_hit_box_data, DATA_HIT_BOX },
	{ "goon_jump_attack_fall_box", &goon_jump_attack_fall_box_data, DATA_HIT_BOX },
	{ "goon_dash_strike_hit_box", &goon_dash_strike_hit_box_data, DATA_HIT_BOX },
	{ "goon_approach_strike_hit_box", &goon_approach_strike_hit_box_data, DATA_HIT_BOX },
	{ "unused_goon_waits_by_rank", &unused_goon_waits_by_rank_data, DATA_BYTES },
	{ "goon_strike_waits_by_players", &goon_strike_waits_by_players_data, DATA_BYTES },
	{ "goon_jump_attack_chances_by_rank", &goon_jump_attack_chances_by_rank_data, DATA_BYTES },
	{ "goon_hold_animations", &goon_hold_animations_data, DATA_BYTES },
	{ "bomb_goon_set_up_enemy_behaviour", &bomb_goon_set_up_enemy_behaviour_data, DATA_BYTES },
	{ "hat_goon_set_up_enemy_behaviour", &hat_goon_set_up_enemy_behaviour_data, DATA_BYTES },
	{ "umbrella_goon_set_up_enemy_behaviour", &umbrella_goon_set_up_enemy_behaviour_data, DATA_BYTES },
	{ "shovel_goon_set_up_enemy_behaviour", &shovel_goon_set_up_enemy_behaviour_data, DATA_BYTES },
	{ "bomb_goon_setup", &bomb_goon_setup_data, DATA_OBJECT_SETUP },
	{ "hat_goon_setup", &hat_goon_setup_data, DATA_OBJECT_SETUP },
	{ "umbrella_goon_setup", &umbrella_goon_setup_data, DATA_OBJECT_SETUP },
	{ "shovel_goon_setup", &shovel_goon_setup_data, DATA_OBJECT_SETUP },
	{ "armed_goon_body_box", &armed_goon_body_box_data, DATA_HIT_BOX },
	{ "shovel_goon_close_hit_box", &shovel_goon_close_hit_box_data, DATA_HIT_BOX },
	{ "shovel_goon_hit_box", &shovel_goon_hit_box_data, DATA_HIT_BOX },
	{ "shovel_goon_far_hit_box", &shovel_goon_far_hit_box_data, DATA_HIT_BOX },
	{ "goon_strike_and_run_hit_box", &goon_strike_and_run_hit_box_data, DATA_HIT_BOX },
	{ "umbrella_goon_hit_box", &umbrella_goon_hit_box_data, DATA_HIT_BOX },
	{ "umbrella_goon_charge_hit_box", &umbrella_goon_charge_hit_box_data, DATA_HIT_BOX },
	{ "umbrella_goon_quick_hit_box", &umbrella_goon_quick_hit_box_data, DATA_HIT_BOX },
	{ "umbrella_goon_long_hit_box", &umbrella_goon_long_hit_box_data, DATA_HIT_BOX },
	{ "bomb_goon_throw_release_child", &bomb_goon_throw_release_child_data, DATA_CHILD_OBJECT },
	{ "shovel_goon_near_strike_waits_by_players", &shovel_goon_near_strike_waits_by_players_data, DATA_BYTES },
	{ "shovel_goon_far_strike_waits_by_players", &shovel_goon_far_strike_waits_by_players_data, DATA_BYTES },
	{ "hat_goon_throw_release_child", &hat_goon_throw_release_child_data, DATA_CHILD_OBJECT },
	{ "goon_bomb_burst_box", &goon_bomb_burst_box_data, DATA_HIT_BOX },
	{ "goon_bomb_setup", &goon_bomb_setup_data, DATA_OBJECT_SETUP },
	{ "goon_bomb_run_in_throw_child", &goon_bomb_run_in_throw_child_data, DATA_CHILD_OBJECT },
	{ "goon_from_below_body_box", &goon_from_below_body_box_data, DATA_HIT_BOX },
	{ "goon_from_below_entrance_box", &goon_from_below_entrance_box_data, DATA_HIT_BOX },
	{ "goon_jump_in_xs", &goon_jump_in_xs_data, DATA_WORDS },
	{ "goon_from_below_xs", &goon_from_below_xs_data, DATA_WORDS },
	{ "cemetery_umbrella_goon_xs", &cemetery_umbrella_goon_xs_data, DATA_WORDS },
	{ "fat_goon_behaviour", &fat_goon_behaviour_data, DATA_BYTES },
	{ "fat_goon_object_setup", &fat_goon_object_setup_data, DATA_OBJECT_SETUP },
	{ "fat_goon_grabber_setup_enemy_behaviour", &fat_goon_grabber_setup_enemy_behaviour_data, DATA_BYTES },
	{ "fat_goon_puncher_setup_enemy_behaviour", &fat_goon_puncher_setup_enemy_behaviour_data, DATA_BYTES },
	{ "fat_goon_jumper_setup_enemy_behaviour", &fat_goon_jumper_setup_enemy_behaviour_data, DATA_BYTES },
	{ "mallet_goon_setup_enemy_behaviour", &mallet_goon_setup_enemy_behaviour_data, DATA_BYTES },
	{ "fat_goon_base_object_setup", &fat_goon_base_object_setup_data, DATA_OBJECT_SETUP },
	{ "fat_goon_drop_routes", &fat_goon_drop_routes_data, DATA_FAT_GOON_DROP_ROUTE },
	{ "fat_goon_entrances", &fat_goon_entrances_data, DATA_GOON_ENTRANCE },
	{ "fat_goon_from_front_xs", &fat_goon_from_front_xs_data, DATA_WORDS },
	{ "fat_goon_thrower_pick_up_child", &fat_goon_thrower_pick_up_child_data, DATA_CHILD_OBJECT },
	{ "delayed_fat_goon_starts", &delayed_fat_goon_starts_data, DATA_DELAYED_START },
	{ "fat_goon_descent_child", &fat_goon_descent_child_data, DATA_CHILD_OBJECT },
	{ "fat_goon_descent_starts", &fat_goon_descent_starts_data, DATA_DESCENT_START },
	{ "descent_balloon_setup", &descent_balloon_setup_data, DATA_OBJECT_SETUP },
	{ "fat_goon_body_box", &fat_goon_body_box_data, DATA_HIT_BOX },
	{ "fat_goon_bump_move_box", &fat_goon_bump_move_box_data, DATA_HIT_BOX },
	{ "fat_goon_walk_up_hit_box", &fat_goon_walk_up_hit_box_data, DATA_HIT_BOX },
	{ "fat_goon_body_slam_fall_box", &fat_goon_body_slam_fall_box_data, DATA_HIT_BOX },
	{ "fat_goon_strike_hit_box", &fat_goon_strike_hit_box_data, DATA_HIT_BOX },
	{ "fat_goon_reach_strike_hit_box", &fat_goon_reach_strike_hit_box_data, DATA_HIT_BOX },
	{ "fat_goon_heavy_strike_hit_box", &fat_goon_heavy_strike_hit_box_data, DATA_HIT_BOX },
	{ "fat_goon_strike_waits_by_players", &fat_goon_strike_waits_by_players_data, DATA_BYTES },
	{ "fat_goon_hold_animations", &fat_goon_hold_animations_data, DATA_BYTES },
	{ "fat_goon_jump_in_xs", &fat_goon_jump_in_xs_data, DATA_WORDS },
	{ "fat_goon_from_below_xs", &fat_goon_from_below_xs_data, DATA_WORDS },
	{ "cleared_wave_child_1", &cleared_wave_child_1_data, DATA_CHILD_OBJECT },
	{ "cleared_wave_child_2", &cleared_wave_child_2_data, DATA_CHILD_OBJECT },
	{ "cleared_wave_child_3", &cleared_wave_child_3_data, DATA_CHILD_OBJECT },
	{ "cleared_wave_child_4", &cleared_wave_child_4_data, DATA_CHILD_OBJECT },
	{ "enemy_waves_end_enemies", &enemy_waves_end_enemies_data, DATA_BYTES },
	{ "enemy_wave_spawn_lists", &enemy_wave_spawn_lists_data, LIST_TIMED_SPAWN },
	{ "enemy_waves_next_wave_enemies", &enemy_waves_next_wave_enemies_data, DATA_BYTES },
	{ "moe_spawner_setup", &moe_spawner_setup_data, DATA_OBJECT_SETUP },
	{ "moe_spawner_object_child", &moe_spawner_object_child_data, DATA_CHILD_OBJECT },
	{ "burger_eater_setup", &burger_eater_setup_data, DATA_OBJECT_SETUP },
	{ "burger_eater_drop_food_child", &burger_eater_drop_food_child_data, DATA_CHILD_OBJECT },
	{ "drink_vendor_setup", &drink_vendor_setup_data, DATA_OBJECT_SETUP },
	{ "drink_vendor_let_out_child", &drink_vendor_let_out_child_data, DATA_CHILD_OBJECT },
	{ "krustyland_door_setup", &krustyland_door_setup_data, DATA_OBJECT_SETUP },
	{ "krustyland_doors", &krustyland_doors_data, DATA_KRUSTYLAND_DOOR },
	{ "caged_gorilla_leaper_child", &caged_gorilla_leaper_child_data, DATA_CHILD_OBJECT },
	{ "caged_gorilla_leaper_setup", &caged_gorilla_leaper_setup_data, DATA_OBJECT_SETUP },
	{ "prop_setup", &prop_setup_data, DATA_OBJECT_SETUP },
	{ "props", &props_data, DATA_PROP },
	{ "poster_setup", &poster_setup_data, DATA_OBJECT_SETUP },
	{ "poster_pair_setup", &poster_pair_setup_data, DATA_OBJECT_SETUP },
	{ "poster_pair_child", &poster_pair_child_data, DATA_CHILD_OBJECT },
	{ "bleeding_gums_murphy_setup", &bleeding_gums_murphy_setup_data, DATA_OBJECT_SETUP },
	{ "dream_ball_fling_setup", &dream_ball_fling_setup_data, DATA_OBJECT_SETUP },
	{ "dream_ball_flings", &dream_ball_flings_data, DATA_DREAM_BALL_FLING },
	{ "cemetery_pieces", &cemetery_pieces_data, DATA_CEMETERY_PIECE },
	{ "cemetery_piece_setup", &cemetery_piece_setup_data, DATA_OBJECT_SETUP },
	{ "floor_blocker_setup", &floor_blocker_setup_data, DATA_OBJECT_SETUP },
	{ "floor_blocker_shape_1", &floor_blocker_shape_1_data, DATA_BYTES },
	{ "floor_blocker_shape_2", &floor_blocker_shape_2_data, DATA_BYTES },
	{ "floor_blocker_shape_3", &floor_blocker_shape_3_data, DATA_BYTES },
	{ "goon_hat_throw_setup", &goon_hat_throw_setup_data, DATA_OBJECT_SETUP },
	{ "police_car_setup", &police_car_setup_data, DATA_OBJECT_SETUP },
	{ "police_car_arrivals", &police_car_arrivals_data, DATA_POLICE_CAR_ARRIVAL },
	{ "obstacle_settle_box", &obstacle_settle_box_data, DATA_HIT_BOX },
	{ "obstacle_knocked_box", &obstacle_knocked_box_data, DATA_HIT_BOX },
	{ "carried_obstacle_fly_box", &carried_obstacle_fly_box_data, DATA_HIT_BOX },
	{ "throwable_throw_box", &throwable_throw_box_data, DATA_HIT_BOX },
	{ "throwable_rebound_box", &throwable_rebound_box_data, DATA_HIT_BOX },
	{ "timed_throwable_throw_box", &timed_throwable_throw_box_data, DATA_HIT_BOX },
	{ "obstacle_smash_box", &obstacle_smash_box_data, DATA_HIT_BOX },
	{ "platform_scenery_launch_box", &platform_scenery_launch_box_data, DATA_HIT_BOX },
	{ "running_animal_thrown_box", &running_animal_thrown_box_data, DATA_HIT_BOX },
	{ "bouncing_throwable_throw_box", &bouncing_throwable_throw_box_data, DATA_HIT_BOX },
	{ "cemetery_obstacle_break_child", &cemetery_obstacle_break_child_data, DATA_CHILD_OBJECT },
	{ "cemetery_obstacle_xs", &cemetery_obstacle_xs_data, DATA_WORDS },
	{ "cemetery_obstacle_food", &cemetery_obstacle_food_data, DATA_BYTES },
	{ "cemetery_obstacle_setup", &cemetery_obstacle_setup_data, DATA_OBJECT_SETUP },
	{ "moes_street_scenery_riser_setup", &moes_street_scenery_riser_setup_data, DATA_OBJECT_SETUP },
	{ "moes_street_scenery_dropper_setup", &moes_street_scenery_dropper_setup_data, DATA_OBJECT_SETUP },
	{ "moes_street_scenery_floor_edge_flags", &moes_street_scenery_floor_edge_flags_data, DATA_BYTES },
	{ "moes_street_scenery_edge_floor_cells", &moes_street_scenery_edge_floor_cells_data, DATA_FLOOR_COLUMN },
	{ "moes_street_scenery_floor_cells", &moes_street_scenery_floor_cells_data, DATA_FLOOR_COLUMN },
	{ "police_car_door_setup", &police_car_door_setup_data, DATA_OBJECT_SETUP },
	{ "police_car_doors", &police_car_doors_data, DATA_POLICE_CAR_DOOR },
	{ "police_car_door_lists", &police_car_door_lists_data, LIST_LET_OUT },
	{ "carried_obstacle_setup", &carried_obstacle_setup_data, DATA_OBJECT_SETUP },
	{ "throwable_setup", &throwable_setup_data, DATA_OBJECT_SETUP },
	{ "platform_scenery_setup", &platform_scenery_setup_data, DATA_OBJECT_SETUP },
	{ "platform_scenery_shape_1", &platform_scenery_shape_1_data, DATA_BYTES },
	{ "platform_scenery_shape_2", &platform_scenery_shape_2_data, DATA_BYTES },
	{ "platform_scenery_shape_3", &platform_scenery_shape_3_data, DATA_BYTES },
	{ "platform_scenery_shape_4", &platform_scenery_shape_4_data, DATA_BYTES },
	{ "platform_scenery_shape_5", &platform_scenery_shape_5_data, DATA_BYTES },
	{ "platform_scenery_crash_debris_1", &platform_scenery_crash_debris_1_data, DATA_CHILD_OBJECT },
	{ "platform_scenery_crash_debris_2", &platform_scenery_crash_debris_2_data, DATA_CHILD_OBJECT },
	{ "scenery_debris_setup", &scenery_debris_setup_data, DATA_OBJECT_SETUP },
	{ "charging_scenery_shape_1", &charging_scenery_shape_1_data, DATA_BYTES },
	{ "charging_scenery_shape_2", &charging_scenery_shape_2_data, DATA_BYTES },
	{ "charging_scenery_shape_3", &charging_scenery_shape_3_data, DATA_BYTES },
	{ "plain_floor_shape", &plain_floor_shape_data, DATA_BYTES },
	{ "charging_scenery_setup", &charging_scenery_setup_data, DATA_OBJECT_SETUP },
	{ "charging_scenery_goon_left", &charging_scenery_goon_left_data, DATA_CHILD_OBJECT },
	{ "charging_scenery_goon_right", &charging_scenery_goon_right_data, DATA_CHILD_OBJECT },
	{ "obstacle_heights", &obstacle_heights_data, DATA_BYTES },
	{ "obstacle_setup", &obstacle_setup_data, DATA_OBJECT_SETUP },
	{ "solid_scenery_setup", &solid_scenery_setup_data, DATA_OBJECT_SETUP },
	{ "boulder_setup", &boulder_setup_data, DATA_OBJECT_SETUP },
	{ "boulder_drops", &boulder_drops_data, DATA_BOULDER_DROP },
	{ "gorge_rock_setup", &gorge_rock_setup_data, DATA_OBJECT_SETUP },
	{ "shaken_bit_setup", &shaken_bit_setup_data, DATA_OBJECT_SETUP },
	{ "shaken_object_setup", &shaken_object_setup_data, DATA_OBJECT_SETUP },
	{ "shaken_object_land_child", &shaken_object_land_child_data, DATA_CHILD_OBJECT },
	{ "shaking_scenery_flags", &shaking_scenery_flags_data, DATA_BYTES },
	{ "shaking_scenery_kinds", &shaking_scenery_kinds_data, DATA_PATTERN_START },
	{ "shaking_scenery_child_1", &shaking_scenery_child_1_data, DATA_CHILD_OBJECT },
	{ "shaking_scenery_child_2", &shaking_scenery_child_2_data, DATA_CHILD_OBJECT },
	{ "shaking_scenery_child_3", &shaking_scenery_child_3_data, DATA_CHILD_OBJECT },
	{ "shaking_scenery_child_4", &shaking_scenery_child_4_data, DATA_CHILD_OBJECT },
	{ "shaking_scenery_animation_runs", &shaking_scenery_animation_runs_data, DATA_SHAKING_SCENERY_ANIMATION_RUN },
	{ "shaking_scenery_setup", &shaking_scenery_setup_data, DATA_OBJECT_SETUP },
	{ "shaking_scenery_bit_1", &shaking_scenery_bit_1_data, DATA_CHILD_OBJECT },
	{ "shaking_scenery_bit_2", &shaking_scenery_bit_2_data, DATA_CHILD_OBJECT },
	{ "shaking_scenery_drop_food_child", &shaking_scenery_drop_food_child_data, DATA_CHILD_OBJECT },
	{ "running_animals", &running_animals_data, DATA_RUNNING_ANIMAL },
	{ "running_animal_timings", &running_animal_timings_data, DATA_RUNNING_ANIMAL_TIMING },
	{ "running_animal_setup", &running_animal_setup_data, DATA_OBJECT_SETUP },
	{ "bouncing_throwable_setup", &bouncing_throwable_setup_data, DATA_OBJECT_SETUP },
	{ "dreamland_obstacle_setup", &dreamland_obstacle_setup_data, DATA_OBJECT_SETUP },
	{ "dreamland_obstacle_drops", &dreamland_obstacle_drops_data, DATA_OBSTACLE_DROP },
	{ "bird_item_setup", &bird_item_setup_data, DATA_OBJECT_SETUP },
	{ "woman_in_apron_device_body_box", &woman_in_apron_device_body_box_data, DATA_HIT_BOX },
	{ "woman_in_apron_device_strike_box", &woman_in_apron_device_strike_box_data, DATA_HIT_BOX },
	{ "rising_scenery_camera_xs", &rising_scenery_camera_xs_data, DATA_WORDS },
	{ "rising_scenery_setup", &rising_scenery_setup_data, DATA_OBJECT_SETUP },
	{ "woman_in_apron_device_setup", &woman_in_apron_device_setup_data, DATA_OBJECT_SETUP },
	{ "woman_in_apron_child", &woman_in_apron_child_data, DATA_CHILD_OBJECT },
	{ "woman_in_apron_setup", &woman_in_apron_setup_data, DATA_OBJECT_SETUP },
	{ "rabbit_setup", &rabbit_setup_data, DATA_OBJECT_SETUP },
	{ "looping_scenery_setup", &looping_scenery_setup_data, DATA_OBJECT_SETUP },
	{ "looping_scenery_moves", &looping_scenery_moves_data, DATA_LOOPING_SCENERY_MOVE },
	{ "unused_walking_donut_setup", &unused_walking_donut_setup_data, DATA_OBJECT_SETUP },
	{ "unused_obstacle_setup", &unused_obstacle_setup_data, DATA_OBJECT_SETUP },
	{ "item_setups", &item_setups_data, LIST_OBJECT_SETUP },
	{ "food_jump_out_setup", &food_jump_out_setup_data, DATA_OBJECT_SETUP },
	{ "food_move_choices", &food_move_choices_data, LIST_FOOD_MOVE },
	{ "food_hit_kinds", &food_hit_kinds_data, DATA_BYTES },
	{ "food_setup", &food_setup_data, DATA_OBJECT_SETUP },
	{ "girl_with_food_setup", &girl_with_food_setup_data, DATA_OBJECT_SETUP },
	{ "girl_with_food_partners", &girl_with_food_partners_data, LIST_CHILD_OBJECT },
	{ "girl_with_food_food_drops", &girl_with_food_food_drops_data, LIST_CHILD_OBJECT },
	{ "sideshow_bob_setup", &sideshow_bob_setup_data, DATA_OBJECT_SETUP },
	{ "sideshow_bob_drop_food_child", &sideshow_bob_drop_food_child_data, DATA_CHILD_OBJECT },
	{ "item_carrier_setups", &item_carrier_setups_data, LIST_OBJECT_SETUP },
	{ "carried_item_setup", &carried_item_setup_data, DATA_OBJECT_SETUP },
	{ "item_carrier_items", &item_carrier_items_data, LIST_CHILD_OBJECT },
	{ "carried_item_kinds", &carried_item_kinds_data, DATA_BYTES },
	{ "bystanders", &bystanders_data, DATA_BYSTANDER },
	{ "bystander_setup", &bystander_setup_data, DATA_OBJECT_SETUP },
	{ "fireman_goon_setup_enemy_behaviour", &fireman_goon_setup_enemy_behaviour_data, DATA_BYTES },
	{ "fireman_goon_object_setup", &fireman_goon_object_setup_data, DATA_OBJECT_SETUP },
	{ "fireman_goon_starts", &fireman_goon_starts_data, DATA_FIREMAN_GOON_START },
	{ "fireman_goon_put_in_missile_child", &fireman_goon_put_in_missile_child_data, DATA_CHILD_OBJECT },
	{ "fireman_goon_missile_setup", &fireman_goon_missile_setup_data, DATA_OBJECT_SETUP },
	{ "kent_brockman_setup", &kent_brockman_setup_data, DATA_OBJECT_SETUP },
	{ "kent_brockman_damage_animations", &kent_brockman_damage_animations_data, DATA_BYTES },
	{ "one_eared_rabbit_body_box", &one_eared_rabbit_body_box_data, DATA_HIT_BOX },
	{ "one_eared_rabbit_strike_hit_box", &one_eared_rabbit_strike_hit_box_data, DATA_HIT_BOX },
	{ "clown_on_ball_body_box", &clown_on_ball_body_box_data, DATA_HIT_BOX },
	{ "clown_on_ball_strike_box", &clown_on_ball_strike_box_data, DATA_HIT_BOX },
	{ "teacup_goon_body_box", &teacup_goon_body_box_data, DATA_HIT_BOX },
	{ "teacup_goon_leap_off_box", &teacup_goon_leap_off_box_data, DATA_HIT_BOX },
	{ "one_eared_rabbit_behaviour", &one_eared_rabbit_behaviour_data, DATA_BYTES },
	{ "clown_on_ball_start_enemy_behaviour", &clown_on_ball_start_enemy_behaviour_data, DATA_BYTES },
	{ "krustyland_child_limits_by_players", &krustyland_child_limits_by_players_data, DATA_BYTES },
	{ "teacup_goon_ride_put_in_arms_child", &teacup_goon_ride_put_in_arms_child_data, DATA_CHILD_OBJECT },
	{ "teacup_goon_ride_end_child", &teacup_goon_ride_end_child_data, DATA_CHILD_OBJECT },
	{ "teacup_goon_ride_setup", &teacup_goon_ride_setup_data, DATA_OBJECT_SETUP },
	{ "teacup_goon_ride_arm_put_in_riders_child", &teacup_goon_ride_arm_put_in_riders_child_data, DATA_CHILD_OBJECT },
	{ "teacup_goon_piece_setup", &teacup_goon_piece_setup_data, DATA_OBJECT_SETUP },
	{ "teacup_goon_beaten_child", &teacup_goon_beaten_child_data, DATA_CHILD_OBJECT },
	{ "teacup_goon_attributes_by_health", &teacup_goon_attributes_by_health_data, DATA_BYTES },
	{ "teacup_goon_setup", &teacup_goon_setup_data, DATA_OBJECT_SETUP },
	{ "one_eared_rabbit_setup", &one_eared_rabbit_setup_data, DATA_OBJECT_SETUP },
	{ "clown_ball_setup", &clown_ball_setup_data, DATA_OBJECT_SETUP },
	{ "clown_on_ball_setup", &clown_on_ball_setup_data, DATA_OBJECT_SETUP },
	{ "clown_on_ball_poses", &clown_on_ball_poses_data, DATA_CLOWN_POSE },
	{ "clown_on_ball_pause_waits_by_rank", &clown_on_ball_pause_waits_by_rank_data, DATA_BYTES },
	{ "orbit_cosines", &orbit_cosines_data, DATA_BYTES },
	{ "caged_gorilla_body_box", &caged_gorilla_body_box_data, DATA_HIT_BOX },
	{ "caged_gorilla_hit_box", &caged_gorilla_hit_box_data, DATA_HIT_BOX },
	{ "krustyland_bear_setup", &krustyland_bear_setup_data, DATA_OBJECT_SETUP },
	{ "caged_gorilla_setup", &caged_gorilla_setup_data, DATA_OBJECT_SETUP },
	{ "caged_gorilla_idle_animations", &caged_gorilla_idle_animations_data, DATA_BYTES },
	{ "buzzing_chaser_setup", &buzzing_chaser_setup_data, DATA_OBJECT_SETUP },
	{ "bluebird_setup", &bluebird_setup_data, DATA_OBJECT_SETUP },
	{ "bluebird_entries", &bluebird_entries_data, DATA_BLUEBIRD_ENTRY },
	{ "bluebird_launches", &bluebird_launches_data, DATA_BLUEBIRD_LAUNCH },
	{ "random_pose_figure_setup", &random_pose_figure_setup_data, DATA_OBJECT_SETUP },
	{ "random_pose_figures", &random_pose_figures_data, DATA_RANDOM_POSE_FIGURE },
	{ "unused_homer_object_setup", &unused_homer_object_setup_data, DATA_OBJECT_SETUP },
	{ "cloud_devil_drop_bolt_child", &cloud_devil_drop_bolt_child_data, DATA_CHILD_OBJECT },
	{ "zombie_body_box", &zombie_body_box_data, DATA_HIT_BOX },
	{ "zombie_swipe_hit_box", &zombie_swipe_hit_box_data, DATA_HIT_BOX },
	{ "zombie_leap_fall_box", &zombie_leap_fall_box_data, DATA_HIT_BOX },
	{ "ghost_on_rope_body_box", &ghost_on_rope_body_box_data, DATA_HIT_BOX },
	{ "ghost_on_rope_drop_box", &ghost_on_rope_drop_box_data, DATA_HIT_BOX },
	{ "zombie_behaviour", &zombie_behaviour_data, DATA_BYTES },
	{ "wandering_zombie_object_setup", &wandering_zombie_object_setup_data, DATA_OBJECT_SETUP },
	{ "wandering_zombie_moves", &wandering_zombie_moves_data, DATA_TIMED_MOVE },
	{ "zombie_object_setup", &zombie_object_setup_data, DATA_OBJECT_SETUP },
	{ "zombie_behaviours", &zombie_behaviours_data, DATA_BEHAVIOUR_CHOICE },
	{ "ghost_on_rope_object_setup", &ghost_on_rope_object_setup_data, DATA_OBJECT_SETUP },
	{ "ghost_on_rope_drop_starts", &ghost_on_rope_drop_starts_data, DATA_DROP_START },
	{ "rising_zombie_appearances", &rising_zombie_appearances_data, DATA_APPEARANCE },
	{ "rising_zombie_object_setup", &rising_zombie_object_setup_data, DATA_OBJECT_SETUP },
	{ "grabbing_zombie_behaviour", &grabbing_zombie_behaviour_data, DATA_BYTES },
	{ "grabbing_zombie_object_setup", &grabbing_zombie_object_setup_data, DATA_OBJECT_SETUP },
	{ "grabbing_zombie_entrances", &grabbing_zombie_entrances_data, DATA_TIMED_SPOT },
	{ "grabbing_zombie_hold_animations", &grabbing_zombie_hold_animations_data, DATA_BYTES },
	{ "lumberjack_body_box", &lumberjack_body_box_data, DATA_HIT_BOX },
	{ "lumberjack_axe_swing_box", &lumberjack_axe_swing_box_data, DATA_HIT_BOX },
	{ "gorilla_body_box", &gorilla_body_box_data, DATA_HIT_BOX },
	{ "gorilla_punch_hit_box", &gorilla_punch_hit_box_data, DATA_HIT_BOX },
	{ "gorilla_leap_box", &gorilla_leap_box_data, DATA_HIT_BOX },
	{ "lumberjack_behaviour", &lumberjack_behaviour_data, DATA_BYTES },
	{ "gorilla_behaviour", &gorilla_behaviour_data, DATA_BYTES },
	{ "lumberjack_object_setup", &lumberjack_object_setup_data, DATA_OBJECT_SETUP },
	{ "lumberjack_pause_loops_by_players", &lumberjack_pause_loops_by_players_data, DATA_BYTES },
	{ "gorilla_object_setup", &gorilla_object_setup_data, DATA_OBJECT_SETUP },
	{ "gorilla_entrances", &gorilla_entrances_data, DATA_GORILLA_ENTRANCE },
	{ "gorilla_leap_speeds", &gorilla_leap_speeds_data, DATA_WORDS },
	{ "knight_body_box", &knight_body_box_data, DATA_HIT_BOX },
	{ "knight_strike_hit_box", &knight_strike_hit_box_data, DATA_HIT_BOX },
	{ "knight_behaviour", &knight_behaviour_data, DATA_BYTES },
	{ "knight_fall_child", &knight_fall_child_data, DATA_CHILD_OBJECT },
	{ "knight_object_setup", &knight_object_setup_data, DATA_OBJECT_SETUP },
	{ "knight_entrances", &knight_entrances_data, DATA_KNIGHT_ENTRANCE },
	{ "knight_entrance_styles", &knight_entrance_styles_data, DATA_KNIGHT_ENTRANCE_STYLE },
	{ "lightning_bolt_object_setup", &lightning_bolt_object_setup_data, DATA_OBJECT_SETUP },
	{ "cloud_devil_sweep_ways", &cloud_devil_sweep_ways_data, DATA_BYTES },
	{ "cloud_devil_headings", &cloud_devil_headings_data, DATA_BYTES },
	{ "cloud_devil_sweep_rates", &cloud_devil_sweep_rates_data, DATA_BYTES },
	{ "cloud_devil_start_x", &cloud_devil_start_x_data, DATA_WORDS },
	{ "cloud_devil_object_setup", &cloud_devil_object_setup_data, DATA_OBJECT_SETUP },
	{ "cloud_devil_hurt_shakes", &cloud_devil_hurt_shakes_data, DATA_BYTES },
	{ "cloud_devil_bob_up", &cloud_devil_bob_up_data, DATA_BYTES },
	{ "cloud_devil_bob_down", &cloud_devil_bob_down_data, DATA_BYTES },
	{ "cloud_devil_shot_waits", &cloud_devil_shot_waits_data, DATA_BYTES },
	{ "cloud_devil_slow_velocities", &cloud_devil_slow_velocities_data, DATA_VELOCITY },
	{ "cloud_devil_fast_velocities", &cloud_devil_fast_velocities_data, DATA_VELOCITY },
	{ "spark_shot_object_setup", &spark_shot_object_setup_data, DATA_OBJECT_SETUP },
	{ "belly_dancer_thrower_object_setup", &belly_dancer_thrower_object_setup_data, DATA_OBJECT_SETUP },
	{ "belly_dancer_thrower_throw_child", &belly_dancer_thrower_throw_child_data, DATA_CHILD_OBJECT },
	{ "walking_woman_in_apron_object_setup", &walking_woman_in_apron_object_setup_data, DATA_OBJECT_SETUP },
	{ "moe_object_setup", &moe_object_setup_data, DATA_OBJECT_SETUP },
	{ "belly_dancer_poses", &belly_dancer_poses_data, DATA_POSE },
	{ "belly_dancer_watcher_object_setup", &belly_dancer_watcher_object_setup_data, DATA_OBJECT_SETUP },
	{ "barney_bystander_object_setup", &barney_bystander_object_setup_data, DATA_OBJECT_SETUP },
	{ "barney_animations", &barney_animations_data, DATA_BYTES },
	{ "woman_in_green_carrier_object_setup", &woman_in_green_carrier_object_setup_data, DATA_OBJECT_SETUP },
	{ "woman_in_green_carrier_pick_up_child", &woman_in_green_carrier_pick_up_child_data, DATA_CHILD_OBJECT },
	{ "bouncing_prop_bounce_off_edge_box", &bouncing_prop_bounce_off_edge_box_data, DATA_HIT_BOX },
	{ "bouncing_prop_bounce_start_box", &bouncing_prop_bounce_start_box_data, DATA_HIT_BOX },
	{ "bouncing_prop_object_setup", &bouncing_prop_object_setup_data, DATA_OBJECT_SETUP },
	{ "ninja_body_box", &ninja_body_box_data, DATA_HIT_BOX },
	{ "ninja_hop_strike_and_slash_hit_box", &ninja_hop_strike_and_slash_hit_box_data, DATA_HIT_BOX },
	{ "ninja_jump_attack_dive_box", &ninja_jump_attack_dive_box_data, DATA_HIT_BOX },
	{ "ninja_crouch_strike_hit_box", &ninja_crouch_strike_hit_box_data, DATA_HIT_BOX },
	{ "ninja_fighter_behaviour", &ninja_fighter_behaviour_data, DATA_BYTES },
	{ "ninja_behaviour", &ninja_behaviour_data, DATA_BYTES },
	{ "ninja_thrower_behaviour", &ninja_thrower_behaviour_data, DATA_BYTES },
	{ "ninja_object_setup", &ninja_object_setup_data, DATA_OBJECT_SETUP },
	{ "ninja_entrance_steps", &ninja_entrance_steps_data, DATA_BYTES },
	{ "ninja_split_child", &ninja_split_child_data, DATA_CHILD_OBJECT },
	{ "ninja_throw_release_child", &ninja_throw_release_child_data, DATA_CHILD_OBJECT },
	{ "ninja_star_object_setup", &ninja_star_object_setup_data, DATA_OBJECT_SETUP },
	{ "ninja_attack_delays_by_players", &ninja_attack_delays_by_players_data, DATA_BYTES },
	{ "robot_scrap_throw_box", &robot_scrap_throw_box_data, DATA_HIT_BOX },
	{ "robot_piece_object_setup", &robot_piece_object_setup_data, DATA_OBJECT_SETUP },
	{ "robot_pieces", &robot_pieces_data, DATA_ROBOT_PIECE },
	{ "robot_body_box", &robot_body_box_data, DATA_HIT_BOX },
	{ "robot_punch_first_hit_box", &robot_punch_first_hit_box_data, DATA_HIT_BOX },
	{ "robot_punch_second_hit_box", &robot_punch_second_hit_box_data, DATA_HIT_BOX },
	{ "robot_behaviour", &robot_behaviour_data, DATA_BYTES },
	{ "hit_spark_times", &hit_spark_times_data, DATA_BYTES },
	{ "robot_spark_object_setup", &robot_spark_object_setup_data, DATA_OBJECT_SETUP },
	{ "robot_object_setup", &robot_object_setup_data, DATA_OBJECT_SETUP },
	{ "robot_advance_shock_sparks_by_frame", &robot_advance_shock_sparks_by_frame_data, LIST_CHILD_OBJECT },
	{ "robot_near_shock_sparks_by_frame", &robot_near_shock_sparks_by_frame_data, LIST_CHILD_OBJECT },
	{ "robot_far_shock_sparks_by_frame", &robot_far_shock_sparks_by_frame_data, LIST_CHILD_OBJECT },
	{ "robot_actions_after_hit", &robot_actions_after_hit_data, DATA_BYTES },
	{ "robot_status_after_hit", &robot_status_after_hit_data, DATA_BYTES },
	{ "robot_piece_children", &robot_piece_children_data, DATA_CHILD_OBJECT },
	{ "robot_launch_part_release_child", &robot_launch_part_release_child_data, DATA_CHILD_OBJECT },
	{ "robot_part_object_setup", &robot_part_object_setup_data, DATA_OBJECT_SETUP },
	{ "robot_part_zooms", &robot_part_zooms_data, DATA_BYTES },
	{ "goon_lift_object_setup", &goon_lift_object_setup_data, DATA_OBJECT_SETUP },
	{ "goon_lift_part_child_1", &goon_lift_part_child_1_data, DATA_CHILD_OBJECT },
	{ "goon_lift_part_child_2", &goon_lift_part_child_2_data, DATA_CHILD_OBJECT },
	{ "goon_lift_goon_1", &goon_lift_goon_1_data, DATA_CHILD_OBJECT },
	{ "goon_lift_goon_2", &goon_lift_goon_2_data, DATA_CHILD_OBJECT },
	{ "goon_lift_part_object_setup", &goon_lift_part_object_setup_data, DATA_OBJECT_SETUP },
	{ "goon_lift_part_starts", &goon_lift_part_starts_data, DATA_GOON_LIFT_PART_START },
	{ "donut_body_box", &donut_body_box_data, DATA_HIT_BOX },
	{ "donut_roll_go_box", &donut_roll_go_box_data, DATA_HIT_BOX },
	{ "donut_behaviour", &donut_behaviour_data, DATA_BYTES },
	{ "donut_object_setup", &donut_object_setup_data, DATA_OBJECT_SETUP },
	{ "walking_donut_entrances", &walking_donut_entrances_data, DATA_TIMED_STEP },
	{ "donut_throw_release_child", &donut_throw_release_child_data, DATA_CHILD_OBJECT },
	{ "donut_shot_object_setup", &donut_shot_object_setup_data, DATA_OBJECT_SETUP },
	{ "flying_saxophone_sweep_ways", &flying_saxophone_sweep_ways_data, DATA_BYTES },
	{ "flying_saxophone_headings", &flying_saxophone_headings_data, DATA_BYTES },
	{ "flying_saxophone_sweep_rates", &flying_saxophone_sweep_rates_data, DATA_BYTES },
	{ "flying_saxophone_descent_slowdowns", &flying_saxophone_descent_slowdowns_data, DATA_WORDS },
	{ "flying_saxophone_descent_y_speeds", &flying_saxophone_descent_y_speeds_data, DATA_WORDS },
	{ "flying_saxophone_object_setup", &flying_saxophone_object_setup_data, DATA_OBJECT_SETUP },
	{ "flying_saxophone_volley_shots", &flying_saxophone_volley_shots_data, LIST_CHILD_OBJECT },
	{ "flying_saxophone_single_shots", &flying_saxophone_single_shots_data, LIST_CHILD_OBJECT },
	{ "flying_saxophone_hurt_shakes", &flying_saxophone_hurt_shakes_data, DATA_BYTES },
	{ "flying_saxophone_bob_up", &flying_saxophone_bob_up_data, DATA_BYTES },
	{ "flying_saxophone_bob_down", &flying_saxophone_bob_down_data, DATA_BYTES },
	{ "flying_saxophone_shot_waits", &flying_saxophone_shot_waits_data, DATA_BYTES },
	{ "flying_saxophone_velocities", &flying_saxophone_velocities_data, DATA_VELOCITY },
	{ "flying_saxophone_shot_object_setup", &flying_saxophone_shot_object_setup_data, DATA_OBJECT_SETUP },
	{ "flying_saxophone_shot_animations", &flying_saxophone_shot_animations_data, DATA_BYTES },
	{ "flying_saxophone_shot_speeds", &flying_saxophone_shot_speeds_data, DATA_WORDS },
	{ "unused_debug_tile_places", &unused_debug_tile_places_data, DATA_WORDS },
	{ "dreamland_boss_body_box", &dreamland_boss_body_box_data, DATA_HIT_BOX },
	{ "dreamland_boss_attack_box", &dreamland_boss_attack_box_data, DATA_HIT_BOX },
	{ "dreamland_boss_defeat_burst_box", &dreamland_boss_defeat_burst_box_data, DATA_HIT_BOX },
	{ "boss_ball_land_box", &boss_ball_land_box_data, DATA_HIT_BOX },
	{ "dreamland_boss_next_states", &dreamland_boss_next_states_data, DATA_BYTES },
	{ "dreamland_boss_states_after", &dreamland_boss_states_after_data, DATA_BYTES },
	{ "dreamland_boss_vitality_level_rows", &dreamland_boss_vitality_level_rows_data, LIST_BYTES },
	{ "dreamland_boss_object_setup", &dreamland_boss_object_setup_data, DATA_OBJECT_SETUP },
	{ "dreamland_boss_chase_leg_times", &dreamland_boss_chase_leg_times_data, DATA_BYTES },
	{ "dreamland_boss_second_change_flash_child", &dreamland_boss_second_change_flash_child_data, DATA_CHILD_OBJECT },
	{ "dreamland_boss_bounce_animations", &dreamland_boss_bounce_animations_data, DATA_BYTES },
	{ "dreamland_boss_pose_times", &dreamland_boss_pose_times_data, DATA_BYTES },
	{ "dreamland_boss_pose_animations", &dreamland_boss_pose_animations_data, DATA_BYTES },
	{ "dreamland_boss_leap_speeds", &dreamland_boss_leap_speeds_data, DATA_BYTES },
	{ "dreamland_boss_leap_heights", &dreamland_boss_leap_heights_data, DATA_BYTES },
	{ "dreamland_boss_spit_ball_child", &dreamland_boss_spit_ball_child_data, DATA_CHILD_OBJECT },
	{ "dreamland_boss_repeat_animations", &dreamland_boss_repeat_animations_data, DATA_BYTES },
	{ "dreamland_boss_put_out_chain_child", &dreamland_boss_put_out_chain_child_data, DATA_CHILD_OBJECT },
	{ "dreamland_boss_approach_times", &dreamland_boss_approach_times_data, DATA_BYTES },
	{ "dreamland_boss_released_objects", &dreamland_boss_released_objects_data, LIST_CHILD_OBJECT },
	{ "dreamland_boss_launches", &dreamland_boss_launches_data, DATA_LAUNCH },
	{ "boss_ball_object_setup", &boss_ball_object_setup_data, DATA_OBJECT_SETUP },
	{ "boss_ball_fly_out_child", &boss_ball_fly_out_child_data, DATA_CHILD_OBJECT },
	{ "boss_ball_trail_object_setup", &boss_ball_trail_object_setup_data, DATA_OBJECT_SETUP },
	{ "dreamland_boss_shadow_object_setup", &dreamland_boss_shadow_object_setup_data, DATA_OBJECT_SETUP },
	{ "chain_holder_put_out_chain_child", &chain_holder_put_out_chain_child_data, DATA_CHILD_OBJECT },
	{ "chain_holder_object_setup", &chain_holder_object_setup_data, DATA_OBJECT_SETUP },
	{ "dreamland_boss_chain_object_setup", &dreamland_boss_chain_object_setup_data, DATA_OBJECT_SETUP },
	{ "dreamland_boss_chain_link_parameters", &dreamland_boss_chain_link_parameters_data, DATA_BYTES },
	{ "dreamland_boss_chain_links", &dreamland_boss_chain_links_data, DATA_CHAIN_LINK },
	{ "dreamland_boss_chain_head_object_setup", &dreamland_boss_chain_head_object_setup_data, DATA_OBJECT_SETUP },
	{ "dreamland_boss_lash_choices", &dreamland_boss_lash_choices_data, DATA_BYTES },
	{ "dreamland_boss_lash_paths", &dreamland_boss_lash_paths_data, DATA_PATH_START },
	{ "dreamland_boss_lash_sound_times", &dreamland_boss_lash_sound_times_data, DATA_BYTES },
	{ "dreamland_boss_first_swing_path", &dreamland_boss_first_swing_path_data, DATA_PATH_STEP },
	{ "dreamland_boss_beaten_path", &dreamland_boss_beaten_path_data, DATA_PATH_STEP },
	{ "dreamland_boss_sines", &dreamland_boss_sines_data, DATA_BYTES },
	{ "kid_in_sunglasses_setup", &kid_in_sunglasses_setup_data, DATA_OBJECT_SETUP },
	{ "car_doors_setup", &car_doors_setup_data, DATA_OBJECT_SETUP },
	{ "door_spawn_lists", &door_spawn_lists_data, LIST_LET_OUT },
	{ "door_glass_setup", &door_glass_setup_data, DATA_OBJECT_SETUP },
	{ "door_glass_openings", &door_glass_openings_data, DATA_DOOR_OPENING },
	{ "door_glass_enemy_lists", &door_glass_enemy_lists_data, LIST_LET_OUT },
	{ "door_shop_setup", &door_shop_setup_data, DATA_OBJECT_SETUP },
	{ "door_shop_openings", &door_shop_openings_data, DATA_DOOR_OPENING },
	{ "door_shop_enemy_lists", &door_shop_enemy_lists_data, LIST_LET_OUT },
	{ "door_street_setup", &door_street_setup_data, DATA_OBJECT_SETUP },
	{ "door_street_openings", &door_street_openings_data, DATA_DOOR_OPENING },
	{ "door_street_enemy_lists", &door_street_enemy_lists_data, LIST_LET_OUT },
	{ "team_move_attack_states", &team_move_attack_states_data, DATA_BYTES },
	{ "carry_offsets_picking_up", &carry_offsets_picking_up_data, DATA_CARRIED_OFFSET },
	{ "player_combo_next_moves", &player_combo_next_moves_data, DATA_BYTES },
	{ "player_combo_moves", &player_combo_moves_data, DATA_PLAYER_MOVE },
	{ "player_jump_attack_settings", &player_jump_attack_settings_data, DATA_WORDS },
	{ "carry_offsets_throwing", &carry_offsets_throwing_data, DATA_CARRIED_OFFSET },
	{ "throw_release_offsets", &throw_release_offsets_data, DATA_CARRIED_OFFSET },
	{ "hit_spark_height", &hit_spark_height_data, DATA_BYTES },
	{ "hit_spark_height_in_air", &hit_spark_height_in_air_data, DATA_BYTES },
	{ "team_move_animation_offsets", &team_move_animation_offsets_data, DATA_BYTES },
	{ "carry_offsets_still", &carry_offsets_still_data, DATA_XZ_OFFSET },
	{ "carry_offsets_walking", &carry_offsets_walking_data, DATA_XZ_OFFSET },
	{ "pickup_vitality", &pickup_vitality_data, DATA_BYTES },
	{ "team_moves", &team_moves_data, DATA_TEAM_MOVE },
	{ "player_walk_velocities", &player_walk_velocities_data, DATA_VELOCITY },
	{ "team_attack_move_velocities", &team_attack_move_velocities_data, DATA_VELOCITY },
	{ "player_attack_boxes", &player_attack_boxes_data, DATA_ATTACK_BOX },
	{ "team_move_box_widths", &team_move_box_widths_data, DATA_BYTES },
	{ "stage_8_boss_state_starts", &stage_8_boss_state_starts_data, DATA_STATE_START },
	{ "stage_8_boss_speak_child", &stage_8_boss_speak_child_data, DATA_CHILD_OBJECT },
	{ "stage_8_boss_throw_child_1", &stage_8_boss_throw_child_1_data, DATA_CHILD_OBJECT },
	{ "stage_8_boss_throw_child_2", &stage_8_boss_throw_child_2_data, DATA_CHILD_OBJECT },
	{ "stage_8_boss_throw_child_3", &stage_8_boss_throw_child_3_data, DATA_CHILD_OBJECT },
	{ "stage_8_boss_box", &stage_8_boss_box_data, DATA_BOSS_BOX },
	{ "stage_8_boss_wind_up_box", &stage_8_boss_wind_up_box_data, DATA_BOSS_BOX },
	{ "stage_8_boss_stop_throwing_chances_by_players", &stage_8_boss_stop_throwing_chances_by_players_data, DATA_BYTES },
	{ "stage_8_boss_bombs_by_players", &stage_8_boss_bombs_by_players_data, DATA_BYTES },
	{ "stage_8_boss_run_speeds_by_players", &stage_8_boss_run_speeds_by_players_data, DATA_BYTES },
	{ "stage_8_boss_hit_limits_address", &stage_8_boss_hit_limits_address_data, DATA_WORDS },
	{ "stage_8_boss_invulnerable_times_by_players", &stage_8_boss_invulnerable_times_by_players_data, DATA_BYTES },
	{ "stage_8_boss_run_skip_attack_chances_by_players", &stage_8_boss_run_skip_attack_chances_by_players_data, DATA_BYTES },
	{ "stage_8_boss_beaten_healths_by_players", &stage_8_boss_beaten_healths_by_players_data, DATA_BYTES },
	{ "stage_8_boss_retreat_speeds_by_players", &stage_8_boss_retreat_speeds_by_players_data, DATA_BYTES },
	{ "stage_8_boss_walk_speeds_by_players", &stage_8_boss_walk_speeds_by_players_data, DATA_BYTES },
	{ "stage_8_boss_jump_speeds_by_players", &stage_8_boss_jump_speeds_by_players_data, DATA_BYTES },
	{ "stage_8_boss_dash_speeds_by_players", &stage_8_boss_dash_speeds_by_players_data, DATA_BYTES },
	{ "stage_8_boss_jump_bomb_player_limits", &stage_8_boss_jump_bomb_player_limits_data, DATA_BYTES },
	{ "stage_8_boss_bomb_blast_box", &stage_8_boss_bomb_blast_box_data, DATA_BOSS_BOX },
	{ "burns_robot_volleys_by_players", &burns_robot_volleys_by_players_data, DATA_BYTES },
	{ "burns_robot_shot_y_speeds", &burns_robot_shot_y_speeds_data, DATA_WORDS },
	{ "burns_robot_healths", &burns_robot_healths_data, DATA_BYTES },
	{ "burns_robot_beaten_healths", &burns_robot_beaten_healths_data, LIST_BYTES },
	{ "burns_robot_second_attack_chances_by_players", &burns_robot_second_attack_chances_by_players_data, DATA_BYTES },
	{ "burns_robot_shot_times", &burns_robot_shot_times_data, DATA_WORDS },
	{ "burns_robot_held_part_times", &burns_robot_held_part_times_data, DATA_WORDS },
	{ "burns_robot_quick_attack_chances", &burns_robot_quick_attack_chances_data, LIST_BYTES },
	{ "burns_robot_animations", &burns_robot_animations_data, DATA_STORY_KIND_OPERANDS },
	{ "burns_robot_hit_boxes", &burns_robot_hit_boxes_data, LIST_HIT_BOX },
	{ "burns_robot_walk_speeds", &burns_robot_walk_speeds_data, LIST_BYTES },
	{ "burns_robot_part_records", &burns_robot_part_records_data, DATA_PART },
	{ "zoom_steps", &zoom_steps_data, DATA_WORDS },
	{ "scripted_object_scripts", &scripted_object_scripts_data, LIST_BYTES },
	{ "football_player_child", &football_player_child_data, DATA_CHILD_OBJECT },
	{ "football_player_box", &football_player_box_data, DATA_BOSS_BOX },
	{ "football_player_attack_delays_by_players", &football_player_attack_delays_by_players_data, DATA_BYTES },
	{ "football_player_speed_ranges_by_rank", &football_player_speed_ranges_by_rank_data, DATA_BYTES },
	{ "football_player_beaten_vitality", &football_player_beaten_vitality_data, DATA_BYTES },
	{ "football_player_gauge_healths", &football_player_gauge_healths_data, DATA_BYTES },
	{ "football_player_throw_child", &football_player_throw_child_data, DATA_CHILD_OBJECT },
	{ "football_player_charge_child", &football_player_charge_child_data, DATA_CHILD_OBJECT },
	{ "football_box", &football_box_data, DATA_BOSS_BOX },
	{ "football_line_piece_box", &football_line_piece_box_data, DATA_BOSS_BOX },
	{ "football_player_line_pieces", &football_player_line_pieces_data, DATA_LINE_PIECE },
	{ "football_line_piece_child", &football_line_piece_child_data, DATA_CHILD_OBJECT },
	{ "bear_start_child_1", &bear_start_child_1_data, DATA_CHILD_OBJECT },
	{ "bear_start_child_2", &bear_start_child_2_data, DATA_CHILD_OBJECT },
	{ "bear_start_child_3", &bear_start_child_3_data, DATA_CHILD_OBJECT },
	{ "bear_part_offsets", &bear_part_offsets_data, DATA_CAGE_PART_OFFSET },
	{ "bear_box", &bear_box_data, DATA_BOSS_BOX },
	{ "bear_boulder_child_1", &bear_boulder_child_1_data, DATA_CHILD_OBJECT },
	{ "bear_boulder_child_2", &bear_boulder_child_2_data, DATA_CHILD_OBJECT },
	{ "bear_attack_delays_by_players", &bear_attack_delays_by_players_data, DATA_BYTES },
	{ "bear_beaten_vitality", &bear_beaten_vitality_data, DATA_BYTES },
	{ "bear_gauge_healths", &bear_gauge_healths_data, DATA_BYTES },
	{ "bear_walk_speeds", &bear_walk_speeds_data, DATA_BYTES },
	{ "bear_charge_speeds_by_rank", &bear_charge_speeds_by_rank_data, DATA_WORDS },
	{ "bear_charge_box", &bear_charge_box_data, DATA_BOSS_BOX },
	{ "bear_change_child", &bear_change_child_data, DATA_CHILD_OBJECT },
	{ "bear_part_flights", &bear_part_flights_data, DATA_PART_FLIGHT },
	{ "stage_3_boss_child", &stage_3_boss_child_data, DATA_CHILD_OBJECT },
	{ "stage_3_boss_arrive_child", &stage_3_boss_arrive_child_data, DATA_CHILD_OBJECT },
	{ "stage_3_boss_box", &stage_3_boss_box_data, DATA_BOSS_BOX },
	{ "stage_3_boss_attack_box", &stage_3_boss_attack_box_data, DATA_BOSS_BOX },
	{ "stage_3_bosses_joined_box", &stage_3_bosses_joined_box_data, DATA_BOSS_BOX },
	{ "stage_3_boss_strike_box", &stage_3_boss_strike_box_data, DATA_BOSS_BOX },
	{ "stage_3_boss_slow_attack_chances_by_players", &stage_3_boss_slow_attack_chances_by_players_data, DATA_BYTES },
	{ "stage_3_boss_follow_up_chances_by_players", &stage_3_boss_follow_up_chances_by_players_data, DATA_BYTES },
	{ "stage_3_boss_beaten_vitality", &stage_3_boss_beaten_vitality_data, DATA_BYTES },
	{ "stage_3_boss_walk_speeds_1", &stage_3_boss_walk_speeds_1_data, DATA_BYTES },
	{ "stage_3_boss_walk_speeds_2", &stage_3_boss_walk_speeds_2_data, DATA_BYTES },
	{ "marge_cloud_state_starts", &marge_cloud_state_starts_data, DATA_STATE_START },
	{ "marge_cloud_box", &marge_cloud_box_data, DATA_BOSS_BOX },
	{ "marge_cloud_attack_box", &marge_cloud_attack_box_data, DATA_BOSS_BOX },
	{ "marge_cloud_beaten_vitality", &marge_cloud_beaten_vitality_data, DATA_BYTES },
	{ "player_line_up_orders", &player_line_up_orders_data, DATA_BYTES },
	{ "story_player_place_offsets", &story_player_place_offsets_data, DATA_STORY_PLAYER_OFFSET },
	{ "story_scripts", &story_scripts_data, LIST_BYTES },
	{ "player_overhead_heights", &player_overhead_heights_data, DATA_BYTES },
	{ "player_throw_heights", &player_throw_heights_data, DATA_BYTES },
	{ "player_balloon_animations", &player_balloon_animations_data, DATA_BYTES },
	{ "pair_balloon_players", &pair_balloon_players_data, DATA_BYTES },
	{ "player_state_classes", &player_state_classes_data, DATA_BYTES },
	{ "story_scene_settings", &story_scene_settings_data, DATA_BYTES },
	{ "attract_opening_picture", &attract_opening_picture_data, DATA_ATTRACT_PICTURE },
	{ "attract_bart_scene_picture", &attract_bart_scene_picture_data, DATA_ATTRACT_PICTURE },
	{ "attract_homer_scene_picture", &attract_homer_scene_picture_data, DATA_ATTRACT_PICTURE },
	{ "attract_lisa_scene_picture_1", &attract_lisa_scene_picture_1_data, DATA_ATTRACT_PICTURE },
	{ "attract_lisa_scene_picture_2", &attract_lisa_scene_picture_2_data, DATA_ATTRACT_PICTURE },
	{ "attract_marge_scene_picture_2", &attract_marge_scene_picture_2_data, DATA_ATTRACT_PICTURE },
	{ "attract_marge_scene_picture_1", &attract_marge_scene_picture_1_data, DATA_ATTRACT_PICTURE },
	{ "attract_marge_scene_moving_picture", &attract_marge_scene_moving_picture_data, DATA_ATTRACT_PICTURE },
	{ "attract_leap_picture_2", &attract_leap_picture_2_data, DATA_ATTRACT_PICTURE },
	{ "attract_marge_scene_picture_3", &attract_marge_scene_picture_3_data, DATA_ATTRACT_PICTURE },
	{ "attract_marge_scene_picture_4", &attract_marge_scene_picture_4_data, DATA_ATTRACT_PICTURE },
	{ "attract_leap_picture_1", &attract_leap_picture_1_data, DATA_ATTRACT_PICTURE },
	{ "attract_leap_picture_3", &attract_leap_picture_3_data, DATA_ATTRACT_PICTURE },
	{ "attract_bart_profile_pictures", &attract_bart_profile_pictures_data, DATA_ATTRACT_PICTURE },
	{ "attract_homer_profile_pictures", &attract_homer_profile_pictures_data, DATA_ATTRACT_PICTURE },
	{ "attract_lisa_profile_pictures", &attract_lisa_profile_pictures_data, DATA_ATTRACT_PICTURE },
	{ "attract_marge_profile_pictures", &attract_marge_profile_pictures_data, DATA_ATTRACT_PICTURE },
	{ "attract_maggie_profile_pictures", &attract_maggie_profile_pictures_data, DATA_ATTRACT_PICTURE },
	{ "profile_moves", &profile_moves_data, LIST_PROFILE_MOVE },
	{ "profile_texts", &profile_texts_data, LIST_BYTES },
	{ "gauge_player_records", &gauge_player_records_data, LIST_GAUGE_PLAYER },
	{ "gauge_step_tiles", &gauge_step_tiles_data, DATA_GAUGE_STEP },
	{ "gauge_player_columns", &gauge_player_columns_data, DATA_GAUGE_COLUMN },
	{ "gauge_pictures", &gauge_pictures_data, LIST_BYTES },
	{ "continue_digit_pictures", &continue_digit_pictures_data, LIST_BYTES },
	{ "continue_count_blank_picture", &continue_count_blank_picture_data, DATA_BYTES },
	{ "continue_picture", &continue_picture_data, DATA_BYTES },
	{ "game_over_picture", &game_over_picture_data, DATA_BYTES },
	{ "credit_picture", &credit_picture_data, DATA_BYTES },
	{ "big_digits", &big_digits_data, DATA_BIG_DIGIT },
	{ "rank_base", &rank_base_data, DATA_BYTES },
	{ "rank_by_players", &rank_by_players_data, DATA_BYTES },
	{ "rank_by_scene", &rank_by_scene_data, DATA_BYTES },
	{ "rank_step_times", &rank_step_times_data, DATA_WORDS },
	{ "palette_sets_0_1", &palette_sets_0_1_data, DATA_WORDS },
	{ "palette_sets_0_2", &palette_sets_0_2_data, DATA_WORDS },
	{ "palette_sets_0_0", &palette_sets_0_0_data, DATA_WORDS },
	{ "palette_sets_0_3", &palette_sets_0_3_data, DATA_WORDS },
	{ "palette_effects", &palette_effects_data, LIST_PALETTE_EFFECT },
	{ "test_menu_cursor_steps", &test_menu_cursor_steps_data, DATA_BYTES },
	{ "test_mode_hex_digit_tiles", &test_mode_hex_digit_tiles_data, DATA_BYTES },
	{ "test_mode_texts", &test_mode_texts_data, LIST_BYTES },
	{ "test_mode_words", &test_mode_words_data, LIST_BYTES },
	{ "test_text_player", &test_text_player_data, DATA_BYTES },
	{ "coin_setting_coin_digits", &coin_setting_coin_digits_data, DATA_BYTES },
	{ "coin_setting_credit_digits", &coin_setting_credit_digits_data, DATA_BYTES },
	{ "test_text_coin", &test_text_coin_data, DATA_BYTES },
	{ "test_text_credit", &test_text_credit_data, DATA_BYTES },
	{ "test_text_normal", &test_text_normal_data, DATA_BYTES },
	{ "test_text_monaural", &test_text_monaural_data, DATA_BYTES },
	{ "test_text_stereo", &test_text_stereo_data, DATA_BYTES },
	{ "test_text_factory_setting", &test_text_factory_setting_data, DATA_BYTES },
	{ "test_text_upside_down", &test_text_upside_down_data, DATA_BYTES },
	{ "test_text_on", &test_text_on_data, DATA_BYTES },
	{ "test_text_off", &test_text_off_data, DATA_BYTES },
	{ "test_mode_palettes", &test_mode_palettes_data, DATA_TEST_PALETTE },
	{ "eeprom_factory_settings", &eeprom_factory_settings_data, DATA_BYTES },
	{ "portrait_records", &portrait_records_data, LIST_PORTRAIT_RECORD },
	{ "portrait_areas", &portrait_areas_data, DATA_PORTRAIT_AREA },
	{ "default_high_scores", &default_high_scores_data, DATA_BYTES },
	{ "coinages", &coinages_data, DATA_BYTES },
	{ "hex_digit_tiles", &hex_digit_tiles_data, DATA_BYTES },
	{ "score_additions", &score_additions_data, DATA_SCORE_ADDITION },
	{ "hurt_effect_rows", &hurt_effect_rows_data, LIST_WORDS },
	{ "step_sprite_priorities", &step_sprite_priorities_data, DATA_BYTES },
	{ "shadow_sprites", &shadow_sprites_data, DATA_SHADOW_SPRITE },
	{ "animation_sets", &animation_sets_data, DATA_ANIMATION_SET },
	{ "animation_sets_high", &animation_sets_high_data, DATA_ANIMATION_SET },
	{ "demos", &demos_data, LIST_DEMO },
	{ "player_records", &player_records_data, LIST_PLAYER },
	{ "step_scenes", &step_scenes_data, DATA_BYTES },
	{ "stage_music_lists", &stage_music_lists_data, LIST_WORDS },
	{ "resumed_stage_music_lists", &resumed_stage_music_lists_data, LIST_WORDS },
	{ "fade_ranges", &fade_ranges_data, DATA_FADE_RANGE },
	{ "palette_clears", &palette_clears_data, DATA_PALETTE_CLEAR },
	{ "palette_sets", &palette_sets_data, LIST_PALETTE_LOAD },
	{ "palette_sets_high", &palette_sets_high_data, LIST_PALETTE_LOAD },
	{ "layer_maps", &layer_maps_data, LIST_LAYER_MAP },
	{ "block_scenes_a", &block_scenes_a_data, LIST_BLOCK_AREA },
	{ "block_scenes_b", &block_scenes_b_data, LIST_BLOCK_AREA },
	{ "block_scenes_a_high", &block_scenes_a_high_data, LIST_BLOCK_AREA },
	{ "block_scenes_b_high", &block_scenes_b_high_data, LIST_BLOCK_AREA },
	{ "layer_modes", &layer_modes_data, LIST_LAYER_MODE },
	{ "layer_modes_high", &layer_modes_high_data, LIST_LAYER_MODE },
	{ "tile_pictures", &tile_pictures_data, LIST_TILE_PICTURE_PLACE },
	{ "spawn_list_places", &spawn_list_places_data, LIST_LIST_SPAWN },
	{ "enemy_speeds_by_rank", &enemy_speeds_by_rank_data, DATA_BYTES },
	{ "object_list_sizes", &object_list_sizes_data, DATA_BYTES },
	{ "object_lists", &object_lists_data, DATA_WORDS },
	{ "enemy_limits_by_difficulty", &enemy_limits_by_difficulty_data, DATA_BYTES },
	{ "extra_enemies_by_scene", &extra_enemies_by_scene_data, DATA_BYTES },
	{ "cemetery_enemy_limits_by_players", &cemetery_enemy_limits_by_players_data, DATA_BYTES },
	{ "attackers_per_player", &attackers_per_player_data, DATA_BYTES },
	{ "sines", &sines_data, DATA_BYTES },
	{ "walk_sines", &walk_sines_data, DATA_BYTES },
	{ "arctangents", &arctangents_data, DATA_BYTES },
	{ "climb_speeds", &climb_speeds_data, DATA_BYTES },
	{ "goon_behaviour", &goon_behaviour_data, DATA_BYTES },
	{ "goon_setup", &goon_setup_data, DATA_OBJECT_SETUP },
	{ "beaten_enemy_effect_setup", &beaten_enemy_effect_setup_data, DATA_OBJECT_SETUP },
	{ "beaten_enemy_effect_child", &beaten_enemy_effect_child_data, DATA_CHILD_OBJECT },
	{ "hit_animations", &hit_animations_data, DATA_BYTES },
	{ "block_tile_flags", &block_tile_flags_data, DATA_BYTES },
};

const size_t game_table_count = 733;
