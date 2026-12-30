/**
 *    Name:        ram.h
 *    Description: the game's variables, tables and structures
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#ifndef SIMPSONS_RAM_H
#define SIMPSONS_RAM_H


/* the program's data the code reads by name, which the game loads from its assets (src/table.c) */
extern const void *bonus_intro_sounds_data;
#define bonus_intro_sounds ((const uint16_t *)bonus_intro_sounds_data)
extern const void *bonus_1_player_records_data;
#define bonus_1_player_records ((const struct bonus_player **)bonus_1_player_records_data)
extern const void *unused_effect_78_commands_data;
#define unused_effect_78_commands ((const uint16_t *)unused_effect_78_commands_data)
extern const void *bonus_placements_data;
#define bonus_placements ((const struct placement **)bonus_placements_data)
extern const void *bonus_2_side_object_x_offsets_data;
#define bonus_2_side_object_x_offsets ((const int8_t *)bonus_2_side_object_x_offsets_data)
extern const void *bonus_2_shake_x_offsets_data;
#define bonus_2_shake_x_offsets ((const int8_t *)bonus_2_shake_x_offsets_data)
extern const void *bonus_2_squash_zooms_x_data;
#define bonus_2_squash_zooms_x ((const uint8_t *)bonus_2_squash_zooms_x_data)
extern const void *bonus_2_squash_zooms_y_data;
#define bonus_2_squash_zooms_y ((const uint8_t *)bonus_2_squash_zooms_y_data)
extern const void *bonus_2_level_object_x_moves_data;
#define bonus_2_level_object_x_moves ((const int8_t *)bonus_2_level_object_x_moves_data)
extern const void *bonus_2_player_x_data;
#define bonus_2_player_x ((const uint16_t *)bonus_2_player_x_data)
extern const void *bonus_results_hop_speeds_data;
#define bonus_results_hop_speeds ((const int8_t *)bonus_results_hop_speeds_data)
extern const void *wrestler_beaten_health_by_players_data;
#define wrestler_beaten_health_by_players ((const uint8_t *)wrestler_beaten_health_by_players_data)
extern const void *wrestler_gauge_piece_health_by_players_data;
#define wrestler_gauge_piece_health_by_players ((const uint8_t *)wrestler_gauge_piece_health_by_players_data)
extern const void *wrestler_jump_chances_by_rank_data;
#define wrestler_jump_chances_by_rank ((const uint8_t *)wrestler_jump_chances_by_rank_data)
extern const void *wrestler_quick_attack_chances_by_players_data;
#define wrestler_quick_attack_chances_by_players ((const uint8_t *)wrestler_quick_attack_chances_by_players_data)
extern const void *wrestler_guard_chances_by_players_data;
#define wrestler_guard_chances_by_players ((const uint8_t *)wrestler_guard_chances_by_players_data)
extern const void *wrestler_speeds_by_rank_data;
#define wrestler_speeds_by_rank ((const uint8_t *)wrestler_speeds_by_rank_data)
extern const void *player_score_addresses_data;
#define player_score_addresses ((const uint16_t *)player_score_addresses_data)
extern const void *name_entry_player_records_data;
#define name_entry_player_records ((const uint16_t *)name_entry_player_records_data)
extern const void *name_entry_cursor_zooms_data;
#define name_entry_cursor_zooms ((const uint8_t *)name_entry_cursor_zooms_data)
extern const void *name_entry_pictures_data;
#define name_entry_pictures ((const uint8_t **)name_entry_pictures_data)
extern const void *name_entry_picture_blocks_data;
#define name_entry_picture_blocks ((const uint8_t *)name_entry_picture_blocks_data)
extern const void *sprite_font_code_high_data;
#define sprite_font_code_high ((const uint8_t *)sprite_font_code_high_data)
extern const void *sprite_font_codes_data;
#define sprite_font_codes ((const uint8_t *)sprite_font_codes_data)
extern const void *high_score_icons_data;
#define high_score_icons ((const uint8_t *)high_score_icons_data)
extern const void *ending_family_waits_data;
#define ending_family_waits ((const uint16_t *)ending_family_waits_data)
extern const void *staff_roll_titles_data;
#define staff_roll_titles ((const uint8_t **)staff_roll_titles_data)
extern const void *staff_roll_names_data;
#define staff_roll_names ((const uint8_t **)staff_roll_names_data)
extern const void *stage_7_boss_beaten_health_by_players_data;
#define stage_7_boss_beaten_health_by_players ((const uint8_t *)stage_7_boss_beaten_health_by_players_data)
extern const void *stage_7_boss_gauge_piece_health_by_players_data;
#define stage_7_boss_gauge_piece_health_by_players ((const uint8_t *)stage_7_boss_gauge_piece_health_by_players_data)
extern const void *stage_7_boss_charge_waits_by_players_data;
#define stage_7_boss_charge_waits_by_players ((const int16_t *)stage_7_boss_charge_waits_by_players_data)
extern const void *stage_7_boss_quick_attack_chances_by_players_data;
#define stage_7_boss_quick_attack_chances_by_players ((const uint8_t *)stage_7_boss_quick_attack_chances_by_players_data)
extern const void *stage_7_boss_jump_away_chances_by_players_data;
#define stage_7_boss_jump_away_chances_by_players ((const uint8_t *)stage_7_boss_jump_away_chances_by_players_data)
extern const void *stage_7_boss_speeds_by_rank_data;
#define stage_7_boss_speeds_by_rank ((const uint8_t *)stage_7_boss_speeds_by_rank_data)
extern const void *stage_7_boss_helper_attack_times_by_rank_data;
#define stage_7_boss_helper_attack_times_by_rank ((const int16_t *)stage_7_boss_helper_attack_times_by_rank_data)
extern const void *stage_7_boss_helper_speeds_data;
#define stage_7_boss_helper_speeds ((const int16_t *)stage_7_boss_helper_speeds_data)
extern const void *stage_7_boss_helper_distances_data;
#define stage_7_boss_helper_distances ((const uint16_t *)stage_7_boss_helper_distances_data)
extern const void *game_texts_address_data;
#define game_texts_address ((const uint16_t *)game_texts_address_data)
extern const void *stage_end_exit_waits_data;
#define stage_end_exit_waits ((const uint8_t *)stage_end_exit_waits_data)
extern const void *absent_player_blanks_data;
#define absent_player_blanks ((const uint8_t **)absent_player_blanks_data)
extern const void *wave_cosines_data;
#define wave_cosines ((const uint8_t *)wave_cosines_data)
extern const void *game_texts_data;
#define game_texts ((const uint8_t **)game_texts_data)
extern const void *screen_shake_lengths_data;
#define screen_shake_lengths ((const uint8_t *)screen_shake_lengths_data)
extern const void *layer_scroll_records_data;
#define layer_scroll_records ((const struct layer_scroll **)layer_scroll_records_data)
extern const void *stage_records_data;
#define stage_records ((const uint8_t *)stage_records_data)
extern const void *krusty_balloon_beaten_health_by_players_data;
#define krusty_balloon_beaten_health_by_players ((const uint8_t *)krusty_balloon_beaten_health_by_players_data)
extern const void *krusty_balloon_gauge_piece_health_by_players_data;
#define krusty_balloon_gauge_piece_health_by_players ((const uint8_t *)krusty_balloon_gauge_piece_health_by_players_data)
extern const void *krusty_balloon_hit_limits_by_players_data;
#define krusty_balloon_hit_limits_by_players ((const uint8_t *)krusty_balloon_hit_limits_by_players_data)
extern const void *krusty_balloon_quick_attack_chances_by_players_data;
#define krusty_balloon_quick_attack_chances_by_players ((const uint8_t *)krusty_balloon_quick_attack_chances_by_players_data)
extern const void *krusty_balloon_fly_off_chances_by_rank_data;
#define krusty_balloon_fly_off_chances_by_rank ((const uint8_t *)krusty_balloon_fly_off_chances_by_rank_data)
extern const void *krusty_balloon_speeds_by_rank_data;
#define krusty_balloon_speeds_by_rank ((const uint8_t *)krusty_balloon_speeds_by_rank_data)
extern const void *krusty_balloon_throw_z_speeds_data;
#define krusty_balloon_throw_z_speeds ((const uint16_t *)krusty_balloon_throw_z_speeds_data)
extern const void *goon_from_back_xs_data;
#define goon_from_back_xs ((const uint16_t *)goon_from_back_xs_data)
extern const void *goon_drop_xs_data;
#define goon_drop_xs ((const uint16_t *)goon_drop_xs_data)
extern const void *umbrella_goon_xs_data;
#define umbrella_goon_xs ((const uint16_t *)umbrella_goon_xs_data)
extern const void *unused_goon_waits_by_rank_data;
#define unused_goon_waits_by_rank ((const uint8_t *)unused_goon_waits_by_rank_data)
extern const void *goon_strike_waits_by_players_data;
#define goon_strike_waits_by_players ((const uint8_t *)goon_strike_waits_by_players_data)
extern const void *goon_jump_attack_chances_by_rank_data;
#define goon_jump_attack_chances_by_rank ((const uint8_t *)goon_jump_attack_chances_by_rank_data)
extern const void *goon_hold_animations_data;
#define goon_hold_animations ((const uint8_t *)goon_hold_animations_data)
extern const void *shovel_goon_close_strike_waits_by_players_data;
#define shovel_goon_close_strike_waits_by_players ((const uint8_t *)shovel_goon_close_strike_waits_by_players_data)
extern const void *shovel_goon_far_strike_waits_by_players_data;
#define shovel_goon_far_strike_waits_by_players ((const uint8_t *)shovel_goon_far_strike_waits_by_players_data)
extern const void *goon_jump_in_xs_data;
#define goon_jump_in_xs ((const uint16_t *)goon_jump_in_xs_data)
extern const void *goon_from_below_xs_data;
#define goon_from_below_xs ((const uint16_t *)goon_from_below_xs_data)
extern const void *cemetery_umbrella_goon_xs_data;
#define cemetery_umbrella_goon_xs ((const uint16_t *)cemetery_umbrella_goon_xs_data)
extern const void *fat_goon_from_back_xs_data;
#define fat_goon_from_back_xs ((const uint16_t *)fat_goon_from_back_xs_data)
extern const void *fat_goon_strike_waits_by_players_data;
#define fat_goon_strike_waits_by_players ((const uint8_t *)fat_goon_strike_waits_by_players_data)
extern const void *fat_goon_hold_animations_data;
#define fat_goon_hold_animations ((const uint8_t *)fat_goon_hold_animations_data)
extern const void *fat_goon_jump_in_xs_data;
#define fat_goon_jump_in_xs ((const uint16_t *)fat_goon_jump_in_xs_data)
extern const void *fat_goon_from_below_xs_data;
#define fat_goon_from_below_xs ((const uint16_t *)fat_goon_from_below_xs_data)
extern const void *enemy_waves_end_enemies_data;
#define enemy_waves_end_enemies ((const uint8_t *)enemy_waves_end_enemies_data)
extern const void *enemy_wave_spawn_lists_data;
#define enemy_wave_spawn_lists ((const uint16_t *)enemy_wave_spawn_lists_data)
extern const void *enemy_waves_next_wave_enemies_data;
#define enemy_waves_next_wave_enemies ((const uint8_t *)enemy_waves_next_wave_enemies_data)
extern const void *krustyland_door_releases_data;
#define krustyland_door_releases ((const uint8_t *)krustyland_door_releases_data)
extern const void *cemetery_obstacle_xs_data;
#define cemetery_obstacle_xs ((const uint16_t *)cemetery_obstacle_xs_data)
extern const void *cemetery_obstacle_food_data;
#define cemetery_obstacle_food ((const uint8_t *)cemetery_obstacle_food_data)
extern const void *moes_street_scenery_floor_edge_flags_data;
#define moes_street_scenery_floor_edge_flags ((const uint8_t *)moes_street_scenery_floor_edge_flags_data)
extern const void *police_car_door_lists_data;
#define police_car_door_lists ((const uint8_t **)police_car_door_lists_data)
extern const void *police_car_door_releases_data;
#define police_car_door_releases ((const uint8_t *)police_car_door_releases_data)
extern const void *player_objects_data;
#define player_objects ((const uint16_t *)player_objects_data)
extern const void *obstacle_heights_data;
#define obstacle_heights ((const uint8_t *)obstacle_heights_data)
extern const void *shaking_scenery_flags_data;
#define shaking_scenery_flags ((const uint8_t *)shaking_scenery_flags_data)
extern const void *shaking_scenery_patterns_data;
#define shaking_scenery_patterns ((const uint8_t *)shaking_scenery_patterns_data)
extern const void *rising_scenery_camera_xs_data;
#define rising_scenery_camera_xs ((const uint16_t *)rising_scenery_camera_xs_data)
extern const void *item_setups_data;
#define item_setups ((const struct object_setup **)item_setups_data)
extern const void *food_move_choices_data;
#define food_move_choices ((const struct food_move **)food_move_choices_data)
extern const void *food_hit_kinds_data;
#define food_hit_kinds ((const uint8_t *)food_hit_kinds_data)
extern const void *girl_with_food_partners_data;
#define girl_with_food_partners ((const struct child_object **)girl_with_food_partners_data)
extern const void *girl_with_food_food_drops_data;
#define girl_with_food_food_drops ((const struct child_object **)girl_with_food_food_drops_data)
extern const void *item_carrier_setups_data;
#define item_carrier_setups ((const struct object_setup **)item_carrier_setups_data)
extern const void *item_carrier_items_data;
#define item_carrier_items ((const struct child_object **)item_carrier_items_data)
extern const void *carried_item_kinds_data;
#define carried_item_kinds ((const uint8_t *)carried_item_kinds_data)
extern const void *kent_brockman_damage_animations_data;
#define kent_brockman_damage_animations ((const uint8_t *)kent_brockman_damage_animations_data)
extern const void *krustyland_child_limits_by_players_data;
#define krustyland_child_limits_by_players ((const uint8_t *)krustyland_child_limits_by_players_data)
extern const void *teacup_goon_attributes_by_health_data;
#define teacup_goon_attributes_by_health ((const uint8_t *)teacup_goon_attributes_by_health_data)
extern const void *clown_on_ball_pause_waits_by_rank_data;
#define clown_on_ball_pause_waits_by_rank ((const uint8_t *)clown_on_ball_pause_waits_by_rank_data)
extern const void *orbit_cosines_data;
#define orbit_cosines ((const uint8_t *)orbit_cosines_data)
extern const void *caged_gorilla_idle_animations_data;
#define caged_gorilla_idle_animations ((const uint8_t *)caged_gorilla_idle_animations_data)
extern const void *random_figure_poses_data;
#define random_figure_poses ((const uint8_t *)random_figure_poses_data)
extern const void *grabbing_zombie_hold_animations_data;
#define grabbing_zombie_hold_animations ((const uint8_t *)grabbing_zombie_hold_animations_data)
extern const void *lumberjack_pause_loops_by_players_data;
#define lumberjack_pause_loops_by_players ((const uint8_t *)lumberjack_pause_loops_by_players_data)
extern const void *gorilla_leap_speeds_data;
#define gorilla_leap_speeds ((const int16_t *)gorilla_leap_speeds_data)
extern const void *cloud_devil_sweep_ways_data;
#define cloud_devil_sweep_ways ((const uint8_t *)cloud_devil_sweep_ways_data)
extern const void *cloud_devil_headings_data;
#define cloud_devil_headings ((const uint8_t *)cloud_devil_headings_data)
extern const void *cloud_devil_sweep_rates_data;
#define cloud_devil_sweep_rates ((const uint8_t *)cloud_devil_sweep_rates_data)
extern const void *cloud_devil_start_x_data;
#define cloud_devil_start_x ((const uint16_t *)cloud_devil_start_x_data)
extern const void *cloud_devil_hurt_shakes_data;
#define cloud_devil_hurt_shakes ((const uint8_t *)cloud_devil_hurt_shakes_data)
extern const void *cloud_devil_bob_up_data;
#define cloud_devil_bob_up ((const int8_t *)cloud_devil_bob_up_data)
extern const void *cloud_devil_bob_down_data;
#define cloud_devil_bob_down ((const int8_t *)cloud_devil_bob_down_data)
extern const void *cloud_devil_shot_waits_data;
#define cloud_devil_shot_waits ((const uint8_t *)cloud_devil_shot_waits_data)
extern const void *barney_animations_data;
#define barney_animations ((const uint8_t *)barney_animations_data)
extern const void *ninja_entrance_steps_data;
#define ninja_entrance_steps ((const uint8_t *)ninja_entrance_steps_data)
extern const void *ninja_attack_delays_by_players_data;
#define ninja_attack_delays_by_players ((const uint8_t *)ninja_attack_delays_by_players_data)
extern const void *hit_spark_times_data;
#define hit_spark_times ((const uint8_t *)hit_spark_times_data)
extern const void *robot_advance_shock_sparks_by_frame_data;
#define robot_advance_shock_sparks_by_frame ((const uint16_t *)robot_advance_shock_sparks_by_frame_data)
extern const void *robot_near_shock_sparks_by_frame_data;
#define robot_near_shock_sparks_by_frame ((const uint16_t *)robot_near_shock_sparks_by_frame_data)
extern const void *robot_far_shock_sparks_by_frame_data;
#define robot_far_shock_sparks_by_frame ((const uint16_t *)robot_far_shock_sparks_by_frame_data)
extern const void *robot_actions_after_hit_data;
#define robot_actions_after_hit ((const uint8_t *)robot_actions_after_hit_data)
extern const void *robot_status_after_hit_data;
#define robot_status_after_hit ((const uint8_t *)robot_status_after_hit_data)
extern const void *robot_part_zooms_data;
#define robot_part_zooms ((const uint8_t *)robot_part_zooms_data)
extern const void *flying_saxophone_sweep_ways_data;
#define flying_saxophone_sweep_ways ((const uint8_t *)flying_saxophone_sweep_ways_data)
extern const void *flying_saxophone_headings_data;
#define flying_saxophone_headings ((const uint8_t *)flying_saxophone_headings_data)
extern const void *flying_saxophone_sweep_rates_data;
#define flying_saxophone_sweep_rates ((const uint8_t *)flying_saxophone_sweep_rates_data)
extern const void *flying_saxophone_descent_slowdowns_data;
#define flying_saxophone_descent_slowdowns ((const uint16_t *)flying_saxophone_descent_slowdowns_data)
extern const void *flying_saxophone_descent_y_speeds_data;
#define flying_saxophone_descent_y_speeds ((const int16_t *)flying_saxophone_descent_y_speeds_data)
extern const void *flying_saxophone_volley_shots_data;
#define flying_saxophone_volley_shots ((const struct child_object **)flying_saxophone_volley_shots_data)
extern const void *flying_saxophone_single_shots_data;
#define flying_saxophone_single_shots ((const struct child_object **)flying_saxophone_single_shots_data)
extern const void *flying_saxophone_hurt_shakes_data;
#define flying_saxophone_hurt_shakes ((const uint8_t *)flying_saxophone_hurt_shakes_data)
extern const void *flying_saxophone_bob_up_data;
#define flying_saxophone_bob_up ((const int8_t *)flying_saxophone_bob_up_data)
extern const void *flying_saxophone_bob_down_data;
#define flying_saxophone_bob_down ((const int8_t *)flying_saxophone_bob_down_data)
extern const void *flying_saxophone_shot_waits_data;
#define flying_saxophone_shot_waits ((const uint8_t *)flying_saxophone_shot_waits_data)
extern const void *flying_saxophone_shot_animations_data;
#define flying_saxophone_shot_animations ((const uint8_t *)flying_saxophone_shot_animations_data)
extern const void *flying_saxophone_shot_speeds_data;
#define flying_saxophone_shot_speeds ((const int16_t *)flying_saxophone_shot_speeds_data)
extern const void *unused_spawn_tail_data;
#define unused_spawn_tail ((const uint8_t *)unused_spawn_tail_data)
extern const void *unused_debug_tile_places_data;
#define unused_debug_tile_places ((const uint16_t *)unused_debug_tile_places_data)
extern const void *unused_blank_lines_text_data;
#define unused_blank_lines_text ((const uint8_t *)unused_blank_lines_text_data)
extern const void *unused_tfvo_text_data;
#define unused_tfvo_text ((const uint8_t *)unused_tfvo_text_data)
extern const void *dreamland_boss_vitality_levels_data;
#define dreamland_boss_vitality_levels ((const uint8_t *)dreamland_boss_vitality_levels_data)
extern const void *dreamland_boss_next_states_data;
#define dreamland_boss_next_states ((const uint8_t *)dreamland_boss_next_states_data)
extern const void *dreamland_boss_states_after_data;
#define dreamland_boss_states_after ((const uint8_t *)dreamland_boss_states_after_data)
extern const void *dreamland_boss_vitality_level_rows_data;
#define dreamland_boss_vitality_level_rows ((const uint8_t **)dreamland_boss_vitality_level_rows_data)
extern const void *dreamland_boss_chase_leg_times_data;
#define dreamland_boss_chase_leg_times ((const uint8_t *)dreamland_boss_chase_leg_times_data)
extern const void *dreamland_boss_bounce_animations_data;
#define dreamland_boss_bounce_animations ((const uint8_t *)dreamland_boss_bounce_animations_data)
extern const void *dreamland_boss_pose_times_data;
#define dreamland_boss_pose_times ((const int8_t *)dreamland_boss_pose_times_data)
extern const void *dreamland_boss_pose_animations_data;
#define dreamland_boss_pose_animations ((const uint8_t *)dreamland_boss_pose_animations_data)
extern const void *dreamland_boss_leap_speeds_data;
#define dreamland_boss_leap_speeds ((const uint8_t *)dreamland_boss_leap_speeds_data)
extern const void *dreamland_boss_leap_heights_data;
#define dreamland_boss_leap_heights ((const uint8_t *)dreamland_boss_leap_heights_data)
extern const void *dreamland_boss_repeat_animations_data;
#define dreamland_boss_repeat_animations ((const uint8_t *)dreamland_boss_repeat_animations_data)
extern const void *dreamland_boss_approach_times_data;
#define dreamland_boss_approach_times ((const uint8_t *)dreamland_boss_approach_times_data)
extern const void *dreamland_boss_released_objects_data;
#define dreamland_boss_released_objects ((const struct child_object **)dreamland_boss_released_objects_data)
extern const void *unused_speed_words_data;
#define unused_speed_words ((const uint16_t *)unused_speed_words_data)
extern const void *dreamland_boss_lash_choices_data;
#define dreamland_boss_lash_choices ((const uint8_t *)dreamland_boss_lash_choices_data)
extern const void *dreamland_boss_lash_sound_times_data;
#define dreamland_boss_lash_sound_times ((const uint8_t *)dreamland_boss_lash_sound_times_data)
extern const void *dreamland_boss_sines_data;
#define dreamland_boss_sines ((const uint8_t *)dreamland_boss_sines_data)
extern const void *spawn_lists_data;
#define spawn_lists ((const uint16_t *)spawn_lists_data)
extern const void *door_spawn_lists_data;
#define door_spawn_lists ((const uint8_t **)door_spawn_lists_data)
extern const void *door_spawns_end_data;
#define door_spawns_end ((const uint8_t *)door_spawns_end_data)
extern const void *team_move_attack_states_data;
#define team_move_attack_states ((const uint8_t *)team_move_attack_states_data)
extern const void *player_combo_next_moves_data;
#define player_combo_next_moves ((const uint8_t *)player_combo_next_moves_data)
extern const void *team_move_animation_offsets_data;
#define team_move_animation_offsets ((const int8_t *)team_move_animation_offsets_data)
extern const void *pickup_vitality_data;
#define pickup_vitality ((const uint8_t *)pickup_vitality_data)
extern const void *team_move_box_widths_data;
#define team_move_box_widths ((const uint8_t *)team_move_box_widths_data)
extern const void *zoom_steps_address_data;
#define zoom_steps_address ((const uint16_t *)zoom_steps_address_data)
extern const void *stage_8_boss_stop_throwing_chances_by_players_data;
#define stage_8_boss_stop_throwing_chances_by_players ((const int8_t *)stage_8_boss_stop_throwing_chances_by_players_data)
extern const void *stage_8_boss_bombs_by_players_data;
#define stage_8_boss_bombs_by_players ((const uint8_t *)stage_8_boss_bombs_by_players_data)
extern const void *stage_8_boss_run_speeds_by_players_data;
#define stage_8_boss_run_speeds_by_players ((const uint8_t *)stage_8_boss_run_speeds_by_players_data)
extern const void *stage_8_boss_hit_limits_address_data;
#define stage_8_boss_hit_limits_address ((const uint16_t *)stage_8_boss_hit_limits_address_data)
extern const void *stage_8_boss_invulnerable_times_by_players_data;
#define stage_8_boss_invulnerable_times_by_players ((const uint8_t *)stage_8_boss_invulnerable_times_by_players_data)
extern const void *stage_8_boss_run_skip_attack_chances_by_players_data;
#define stage_8_boss_run_skip_attack_chances_by_players ((const uint8_t *)stage_8_boss_run_skip_attack_chances_by_players_data)
extern const void *stage_8_boss_beaten_healths_by_players_data;
#define stage_8_boss_beaten_healths_by_players ((const uint8_t *)stage_8_boss_beaten_healths_by_players_data)
extern const void *stage_8_boss_retreat_speeds_by_players_data;
#define stage_8_boss_retreat_speeds_by_players ((const uint8_t *)stage_8_boss_retreat_speeds_by_players_data)
extern const void *stage_8_boss_walk_speeds_by_players_data;
#define stage_8_boss_walk_speeds_by_players ((const uint8_t *)stage_8_boss_walk_speeds_by_players_data)
extern const void *stage_8_boss_jump_speeds_by_players_data;
#define stage_8_boss_jump_speeds_by_players ((const uint8_t *)stage_8_boss_jump_speeds_by_players_data)
extern const void *stage_8_boss_dash_speeds_by_players_data;
#define stage_8_boss_dash_speeds_by_players ((const uint8_t *)stage_8_boss_dash_speeds_by_players_data)
extern const void *stage_8_boss_jump_bomb_player_limits_data;
#define stage_8_boss_jump_bomb_player_limits ((const int8_t *)stage_8_boss_jump_bomb_player_limits_data)
extern const void *burns_robot_volleys_by_players_data;
#define burns_robot_volleys_by_players ((const uint8_t *)burns_robot_volleys_by_players_data)
extern const void *burns_robot_shot_y_speeds_data;
#define burns_robot_shot_y_speeds ((const int16_t *)burns_robot_shot_y_speeds_data)
extern const void *burns_robot_healths_data;
#define burns_robot_healths ((const uint8_t *)burns_robot_healths_data)
extern const void *burns_robot_beaten_healths_data;
#define burns_robot_beaten_healths ((const uint16_t *)burns_robot_beaten_healths_data)
extern const void *burns_robot_form_0_beaten_healths_data;
#define burns_robot_form_0_beaten_healths ((const uint8_t *)burns_robot_form_0_beaten_healths_data)
extern const void *burns_robot_form_1_beaten_healths_data;
#define burns_robot_form_1_beaten_healths ((const uint8_t *)burns_robot_form_1_beaten_healths_data)
extern const void *burns_robot_form_2_beaten_healths_data;
#define burns_robot_form_2_beaten_healths ((const uint8_t *)burns_robot_form_2_beaten_healths_data)
extern const void *burns_robot_form_3_beaten_healths_data;
#define burns_robot_form_3_beaten_healths ((const uint8_t *)burns_robot_form_3_beaten_healths_data)
extern const void *burns_robot_form_4_beaten_healths_data;
#define burns_robot_form_4_beaten_healths ((const uint8_t *)burns_robot_form_4_beaten_healths_data)
extern const void *burns_robot_second_attack_chances_by_players_data;
#define burns_robot_second_attack_chances_by_players ((const uint8_t *)burns_robot_second_attack_chances_by_players_data)
extern const void *burns_robot_shot_times_data;
#define burns_robot_shot_times ((const int16_t *)burns_robot_shot_times_data)
extern const void *burns_robot_held_part_times_data;
#define burns_robot_held_part_times ((const int16_t *)burns_robot_held_part_times_data)
extern const void *burns_robot_quick_attack_chances_data;
#define burns_robot_quick_attack_chances ((const uint16_t *)burns_robot_quick_attack_chances_data)
extern const void *burns_robot_quick_attack_chances_forms_0_to_3_data;
#define burns_robot_quick_attack_chances_forms_0_to_3 ((const uint8_t *)burns_robot_quick_attack_chances_forms_0_to_3_data)
extern const void *burns_robot_quick_attack_chances_form_4_data;
#define burns_robot_quick_attack_chances_form_4 ((const uint8_t *)burns_robot_quick_attack_chances_form_4_data)
extern const void *burns_robot_hit_boxes_data;
#define burns_robot_hit_boxes ((const struct hit_box **)burns_robot_hit_boxes_data)
extern const void *burns_robot_walk_speeds_data;
#define burns_robot_walk_speeds ((const uint8_t **)burns_robot_walk_speeds_data)
extern const void *burns_robot_walk_speeds_form_0_data;
#define burns_robot_walk_speeds_form_0 ((const uint8_t *)burns_robot_walk_speeds_form_0_data)
extern const void *burns_robot_walk_speeds_form_1_data;
#define burns_robot_walk_speeds_form_1 ((const uint8_t *)burns_robot_walk_speeds_form_1_data)
extern const void *burns_robot_walk_speeds_forms_2_3_data;
#define burns_robot_walk_speeds_forms_2_3 ((const uint8_t *)burns_robot_walk_speeds_forms_2_3_data)
extern const void *burns_robot_walk_speeds_form_4_data;
#define burns_robot_walk_speeds_form_4 ((const uint8_t *)burns_robot_walk_speeds_form_4_data)
extern const void *zoom_steps_data;
#define zoom_steps ((const uint16_t *)zoom_steps_data)
extern const void *scripted_object_scripts_data;
#define scripted_object_scripts ((const uint16_t *)scripted_object_scripts_data)
extern const void *scripted_object_script_bytes_data;
#define scripted_object_script_bytes ((const uint8_t *)scripted_object_script_bytes_data)
extern const void *football_player_attack_delays_by_players_data;
#define football_player_attack_delays_by_players ((const uint8_t *)football_player_attack_delays_by_players_data)
extern const void *football_player_speed_ranges_by_rank_data;
#define football_player_speed_ranges_by_rank ((const int8_t *)football_player_speed_ranges_by_rank_data)
extern const void *bear_attack_delays_by_players_data;
#define bear_attack_delays_by_players ((const uint8_t *)bear_attack_delays_by_players_data)
extern const void *bear_charge_speeds_by_rank_data;
#define bear_charge_speeds_by_rank ((const uint16_t *)bear_charge_speeds_by_rank_data)
extern const void *stage_3_boss_slow_attack_chances_by_players_data;
#define stage_3_boss_slow_attack_chances_by_players ((const uint8_t *)stage_3_boss_slow_attack_chances_by_players_data)
extern const void *stage_3_boss_follow_up_chances_by_players_data;
#define stage_3_boss_follow_up_chances_by_players ((const uint8_t *)stage_3_boss_follow_up_chances_by_players_data)
extern const void *story_scripts_data;
#define story_scripts ((const uint16_t *)story_scripts_data)
extern const void *player_overhead_heights_data;
#define player_overhead_heights ((const int8_t *)player_overhead_heights_data)
extern const void *player_throw_heights_data;
#define player_throw_heights ((const int8_t *)player_throw_heights_data)
extern const void *player_balloon_animations_data;
#define player_balloon_animations ((const uint8_t *)player_balloon_animations_data)
extern const void *pair_balloon_players_data;
#define pair_balloon_players ((const uint8_t *)pair_balloon_players_data)
extern const void *player_state_classes_data;
#define player_state_classes ((const int8_t *)player_state_classes_data)
extern const void *profile_moves_data;
#define profile_moves ((const struct profile_move **)profile_moves_data)
extern const void *profile_texts_data;
#define profile_texts ((const uint8_t **)profile_texts_data)
extern const void *gauge_player_records_data;
#define gauge_player_records ((const struct gauge_player **)gauge_player_records_data)
extern const void *gauge_pictures_data;
#define gauge_pictures ((const uint8_t **)gauge_pictures_data)
extern const void *continue_digit_pictures_data;
#define continue_digit_pictures ((const uint8_t **)continue_digit_pictures_data)
extern const void *rank_base_data;
#define rank_base ((const uint8_t *)rank_base_data)
extern const void *rank_by_players_data;
#define rank_by_players ((const uint8_t *)rank_by_players_data)
extern const void *rank_by_scene_data;
#define rank_by_scene ((const uint8_t *)rank_by_scene_data)
extern const void *rank_step_times_data;
#define rank_step_times ((const uint16_t *)rank_step_times_data)
extern const void *rank_frame_limits_data;
#define rank_frame_limits ((const uint16_t *)rank_frame_limits_data)
extern const void *palette_effects_data;
#define palette_effects ((const uint16_t *)palette_effects_data)
extern const void *test_menu_cursor_steps_data;
#define test_menu_cursor_steps ((const int8_t *)test_menu_cursor_steps_data)
extern const void *sound_test_effects_data;
#define sound_test_effects ((const uint16_t *)sound_test_effects_data)
extern const void *sound_test_music_data;
#define sound_test_music ((const uint16_t *)sound_test_music_data)
extern const void *test_mode_hex_digit_tiles_data;
#define test_mode_hex_digit_tiles ((const uint8_t *)test_mode_hex_digit_tiles_data)
extern const void *test_mode_texts_data;
#define test_mode_texts ((const uint16_t *)test_mode_texts_data)
extern const void *test_mode_words_data;
#define test_mode_words ((const uint8_t **)test_mode_words_data)
extern const void *coin_setting_coin_digits_data;
#define coin_setting_coin_digits ((const uint8_t *)coin_setting_coin_digits_data)
extern const void *coin_setting_credit_digits_data;
#define coin_setting_credit_digits ((const uint8_t *)coin_setting_credit_digits_data)
extern const void *eeprom_address_signals_data;
#define eeprom_address_signals ((const uint8_t *)eeprom_address_signals_data)
extern const void *eeprom_data_signals_data;
#define eeprom_data_signals ((const uint8_t *)eeprom_data_signals_data)
extern const void *eeprom_wait_signal_data;
#define eeprom_wait_signal ((const uint8_t *)eeprom_wait_signal_data)
#define graphics_rom_sums_ADDRESS 0x7D5Cu    /* 05FD5C: bank 2F */
extern const void *graphics_rom_sums_data;
#define graphics_rom_sums ((const uint16_t *)graphics_rom_sums_data)
#define graphics_rom_result_places_ADDRESS 0x7D68u    /* 05FD68: bank 2F */
extern const void *graphics_rom_result_places_data;
#define graphics_rom_result_places ((const uint16_t *)graphics_rom_result_places_data)
extern const void *sprite_rom_read_banks_data;
#define sprite_rom_read_banks ((const uint8_t *)sprite_rom_read_banks_data)
extern const void *test_player_records_data;
#define test_player_records ((const struct test_player **)test_player_records_data)
extern const void *palette_request_handlers_data;
#define palette_request_handlers ((const uint16_t *)palette_request_handlers_data)
extern const void *rom_07E000_data;
#define rom_07E000 ((const uint8_t *)rom_07E000_data)
extern const void *rom_07E001_data;
#define rom_07E001 ((const uint8_t *)rom_07E001_data)
extern const void *rom_07E026_data;
#define rom_07E026 ((const uint16_t *)rom_07E026_data)
extern const void *rom_07E040_data;
#define rom_07E040 ((const uint8_t *)rom_07E040_data)
extern const void *rom_07E041_data;
#define rom_07E041 ((const uint8_t *)rom_07E041_data)
extern const void *coinages_data;
#define coinages ((const uint8_t *)coinages_data)
extern const void *rom_13c_sum_data;
#define rom_13c_sum ((const uint16_t *)rom_13c_sum_data)
extern const void *rom_15c_sum_data;
#define rom_15c_sum ((const uint16_t *)rom_15c_sum_data)
extern const void *rom_16c_sum_data;
#define rom_16c_sum ((const uint16_t *)rom_16c_sum_data)
extern const void *rom_17c_sum_data;
#define rom_17c_sum ((const uint16_t *)rom_17c_sum_data)
extern const void *hex_digit_tiles_data;
#define hex_digit_tiles ((const uint8_t *)hex_digit_tiles_data)
extern const void *player_presses_data;
#define player_presses ((const uint16_t *)player_presses_data)
extern const void *hurt_effect_rows_data;
#define hurt_effect_rows ((const uint16_t **)hurt_effect_rows_data)
extern const void *step_sprite_priorities_data;
#define step_sprite_priorities ((const uint8_t *)step_sprite_priorities_data)
extern const void *demos_data;
#define demos ((const uint16_t *)demos_data)
extern const void *player_records_data;
#define player_records ((const struct player **)player_records_data)
extern const void *step_scenes_data;
#define step_scenes ((const uint8_t *)step_scenes_data)
extern const void *palette_sets_data;
#define palette_sets ((const struct palette_load **)palette_sets_data)
extern const void *palette_sets_high_data;
#define palette_sets_high ((const struct palette_load **)palette_sets_high_data)
extern const void *layer_maps_data;
#define layer_maps ((const struct layer_map **)layer_maps_data)
extern const void *block_scenes_a_data;
#define block_scenes_a ((const struct scene_area **)block_scenes_a_data)
extern const void *block_scenes_b_data;
#define block_scenes_b ((const struct scene_area **)block_scenes_b_data)
extern const void *map_scenes_a_data;
#define map_scenes_a ((const uint16_t *)map_scenes_a_data)
extern const void *map_scenes_b_data;
#define map_scenes_b ((const uint16_t *)map_scenes_b_data)
extern const void *block_scenes_a_high_data;
#define block_scenes_a_high ((const struct scene_area **)block_scenes_a_high_data)
extern const void *block_scenes_b_high_data;
#define block_scenes_b_high ((const struct scene_area **)block_scenes_b_high_data)
extern const void *map_scenes_a_high_data;
#define map_scenes_a_high ((const uint16_t *)map_scenes_a_high_data)
extern const void *map_scenes_b_high_data;
#define map_scenes_b_high ((const uint16_t *)map_scenes_b_high_data)
extern const void *layer_modes_data;
#define layer_modes ((const struct layer_mode **)layer_modes_data)
extern const void *layer_modes_high_data;
#define layer_modes_high ((const struct layer_mode **)layer_modes_high_data)
extern const void *tile_pictures_data;
#define tile_pictures ((const struct tile_picture_place **)tile_pictures_data)
extern const void *spawn_list_places_data;
#define spawn_list_places ((const uint16_t **)spawn_list_places_data)
extern const void *enemy_speeds_by_rank_data;
#define enemy_speeds_by_rank ((const uint8_t *)enemy_speeds_by_rank_data)
extern const void *object_list_sizes_data;
#define object_list_sizes ((const uint8_t *)object_list_sizes_data)
extern const void *object_lists_data;
#define object_lists ((const uint16_t *)object_lists_data)
extern const void *enemy_limits_by_difficulty_data;
#define enemy_limits_by_difficulty ((const uint8_t *)enemy_limits_by_difficulty_data)
extern const void *extra_enemies_by_scene_data;
#define extra_enemies_by_scene ((const uint8_t *)extra_enemies_by_scene_data)
extern const void *cemetery_enemy_limits_by_players_data;
#define cemetery_enemy_limits_by_players ((const uint8_t *)cemetery_enemy_limits_by_players_data)
extern const void *attackers_per_player_data;
#define attackers_per_player ((const uint8_t *)attackers_per_player_data)
extern const void *sines_data;
#define sines ((const uint8_t *)sines_data)
extern const void *walk_sines_data;
#define walk_sines ((const uint8_t *)walk_sines_data)
extern const void *arctangents_data;
#define arctangents ((const uint8_t *)arctangents_data)
extern const void *climb_speeds_data;
#define climb_speeds ((const uint8_t *)climb_speeds_data)
extern const void *hit_animations_data;
#define hit_animations ((const uint8_t *)hit_animations_data)
extern const void *enemy_banks_data;
#define enemy_banks ((const uint8_t *)enemy_banks_data)
extern const void *object_list_1_banks_data;
#define object_list_1_banks ((const uint8_t *)object_list_1_banks_data)
extern const void *child_object_banks_data;
#define child_object_banks ((const uint8_t *)child_object_banks_data)
extern const void *stage_event_banks_data;
#define stage_event_banks ((const uint8_t *)stage_event_banks_data)
extern const void *action_banks_data;
#define action_banks ((const uint8_t *)action_banks_data)
extern const void *unused_object_banks_data;
#define unused_object_banks ((const uint8_t *)unused_object_banks_data)
extern const void *block_tile_flags_data;
#define block_tile_flags ((const uint8_t *)block_tile_flags_data)
extern const void *rom_07FAC1_data;
#define rom_07FAC1 ((const uint8_t *)rom_07FAC1_data)
extern const void *rom_07FFA0_data;
#define rom_07FFA0 ((const uint8_t *)rom_07FFA0_data)
extern const void *rom_07FFA4_data;
#define rom_07FFA4 ((const uint8_t *)rom_07FFA4_data)
extern const void *rom_07FFC0_data;
#define rom_07FFC0 ((const uint8_t *)rom_07FFC0_data)
extern const void *rom_07FFF8_data;
#define rom_07FFF8 ((const uint16_t *)rom_07FFF8_data)
extern const void *rom_07FFFD_data;
#define rom_07FFFD ((const uint8_t *)rom_07FFFD_data)
extern const void *reset_vector_data;
#define reset_vector ((const uint16_t *)reset_vector_data)

/* a place of the game's memory that is no variable of its own */
#define palette_jobs 0x3C00u

/* data of the program symbols.txt and the assets label (their CPU addresses) */
#define test_menu_page_steps_ADDRESS 0x6047u    /* 05E047 */
#define test_rom_check_page_steps_ADDRESS 0x60A1u    /* 05E0A1 */
#define test_screen_check_page_steps_ADDRESS 0x60C9u    /* 05E0C9 */
#define test_color_check_page_steps_ADDRESS 0x60F2u    /* 05E0F2 */
#define test_io_check_page_steps_ADDRESS 0x617Du    /* 05E17D */
#define test_music_page_steps_ADDRESS 0x621Bu    /* 05E21B */
#define test_sound_page_steps_ADDRESS 0x6277u    /* 05E277 */
#define test_options_page_steps_ADDRESS 0x62C9u    /* 05E2C9 */
#define test_choose_setting_steps_ADDRESS 0x642Bu    /* 05E42B */
#define test_factory_setting_page_steps_ADDRESS 0x646Du    /* 05E46D */
#define eeprom_unlock_bits_ADDRESS 0x7C7Cu    /* 05FC7C */
#define eeprom_write_bits_ADDRESS 0x7C9Au    /* 05FC9A */
#define eeprom_deselect_bits_ADDRESS 0x7CC7u    /* 05FCC7 */
#define eeprom_lock_bits_ADDRESS 0x7CCCu    /* 05FCCC */
#define eeprom_ones_bits_ADDRESS 0x7CF7u    /* 05FCF7 */
#define eeprom_read_bits_ADDRESS 0x7D08u    /* 05FD08 */
#define eeprom_receive_bits_ADDRESS 0x7D23u    /* 05FD23 */
#define fixed_program_start_ADDRESS 0x8000u    /* 078000 */
#define check_result_texts_ADDRESS 0xE41Bu    /* 07E41B */

/* numbers the code uses, by name (symbols.txt constant lines) */
#define JOYSTICK_LEFT 0x1
#define JOYSTICK_UP 0x4
#define JOYSTICK 0xF
#define BUTTON_ATTACK 0x10
#define JOYSTICK_AND_ATTACK 0x1F
#define BUTTON_JUMP 0x20
#define JOYSTICK_AND_JUMP 0x2F
#define BUTTONS_ATTACK_JUMP 0x30
#define BUTTONS_START_JUMP 0xA0
#define BUTTONS_START_ATTACK_JUMP 0xB0
#define ALL_BUT_ATTACK 0xEF
/* A tile's place, by its column and its row, in each of the three layers */
#define TEXT_AT(column, row)    (TILE_PLACES + (row) * LAYER_COLUMNS + (column))
#define LAYER_A_AT(column, row) (TEXT_AT(column, row) + LAYER_TILES)
#define LAYER_B_AT(column, row) (TEXT_AT(column, row) + 2 * LAYER_TILES)
#define FLOOR_AT(column, row)   (ADDRESS(&ram.floor_map) + (row) * LAYER_COLUMNS + (column))    /* a cell of the floor's map */
/* The place of a palette's first colour: two places a colour, 16 colours a palette */
#define PALETTE_AT(palette) ((palette) * 2 * 16)
/* The places an object's 8 sprites take */
#define OBJECT_SPRITES 0x80
/* The test mode knows a setting the EEPROM keeps by its cell, counted from here (another is a variable, by its place) */
#define SETTING_CELLS 0x59F0
#define FIRST_SETTING_CELL (SETTING_CELLS + 0x68)
#define LAST_SETTING_CELL (SETTING_CELLS + 0x77)
/* What a player's second sprite (its effects') is left with as its kind and its animation, a byte each, when it goes off:
   the original left there the place of its program it was at, by the way the player came. Where that is a record just
   read, data_place() says it; these are the others (LOOK_LEFT_BY_HELD is the hit of a throw in the air too) */
#define LOOK_LEFT_BY_STATE 0x7D51
#define LOOK_LEFT_BY_STATE 0x7D51
#define LOOK_LEFT_BY_HELD 0x7DE1
#define LOOK_LEFT_BY_HIT 0x7E3B
#define LOOK_LEFT_BY_TEAM 0x7E3D
#define COIN_SETTING_CELL (SETTING_CELLS + 0x69)
#define DIFFICULTY_SETTING_CELL (SETTING_CELLS + 0x6C)
#define LIVES_SETTING_CELL (SETTING_CELLS + 0x6D)
#define ATTRACT_SOUND_SETTING_CELL (SETTING_CELLS + 0x6E)
#define SCREEN_FLIP_SETTING_CELL (SETTING_CELLS + 0x6F)
#define COIN_SLOTS_SETTING_CELL (SETTING_CELLS + 0x70)
#define SOUND_OUTPUT_SETTING_CELL (SETTING_CELLS + 0x71)
#define FIRST_CREDIT_COINS_SETTING_CELL (SETTING_CELLS + 0x72)
/* the program's data by the bank they are in (DATA_OF, LIST_OF) */
#define BONUS_DATA 0x10    /* the two bonus stages, the wrestler */
#define ENDING_DATA 0x11    /* the ending, the name entry and the high scores, stage 7's boss */
#define SCENES_DATA 0x12    /* the scenes that end the stages, the game's texts */
#define STAGES_DATA 0x13    /* the stages' camera and title cards, the first story, Krusty's balloon */
#define FAT_GOONS_DATA 0x15    /* the fat goons, the stages' props */
#define OBSTACLES_DATA 0x16    /* the obstacles and the scenery that moves */
#define ITEMS_DATA 0x17    /* the items, the people around */
#define ROBOTS_DATA 0x19    /* the robots and the ninjas */
#define DREAMLAND_BOSS_DATA 0x1A    /* Dreamland's boss */
#define SPAWNS_DATA 0x1B    /* the lists of what each stage puts in, the doors */
#define PLAYERS_DATA 0x1C    /* the players */
#define STAGE_8_BOSSES_DATA 0x1D    /* stage 8's bosses, the steps of a zoomed sprite */
#define STAGE_BOSSES_DATA 0x1E    /* the other stages' bosses */
#define STORIES_DATA 0x1F    /* the stories, the players' second sprites */
#define GAUGES_DATA 0x20    /* the players' gauges, the opening */
#define DEMO_DATA 0x2C    /* the demos' controls */
#define PALETTES_DATA 0x2D    /* the palettes */
#define PALETTE_EFFECTS_DATA 0x2E    /* the palettes' effects */
#define TEST_MODE_DATA 0x2F    /* the test mode */
/* the data of an enemy's kind: its behaviour, its hit boxes */
#define ENEMY_DATA(enemy) enemy_banks[(int8_t)(enemy)->type]

/* the sounds: a song, a sound or a sampled voice, as queue_sound takes them */
enum
{
	SOUND_STOP = 0,
	SOUND_RISE = 0x101,
	SOUND_FALL = 0x301,
	SOUND_CONTINUE_COUNT = 0x501,
	SOUND_WAVE_OUT = 0x700,
	SOUND_RESULTS_COUNT = 0x801,
	SOUND_RESULTS_COUNTED = 0xA01,
	SOUND_SCENERY_SHAKES = 0xC01,
	SOUND_MARGE_CLOUD_WANDERS = 0xE00,
	SOUND_SAXOPHONE_VOLLEY = 0xF00,
	SOUND_MARGE_CLOUD_HIT = 0x1000,
	SOUND_BURNS_ROBOT_RAISES_PART = 0x1100,
	SOUND_MACHINE_MOVES = 0x1300,
	SOUND_BIG_DOOR = 0x1400,
	SOUND_SCENERY_RISES = 0x1500,
	SOUND_PLAYER_COMES_IN = 0x1601,
	SOUND_PLAYER_JUMPS = 0x1800,
	SOUND_THROW = 0x1900,
	SOUND_PLAYER_DIES = 0x1A00,
	SOUND_PLAYER_CRASHES = 0x1B00,
	SOUND_DROP = 0x1C00,
	SOUND_SHOT = 0x1D00,
	SOUND_PLAYER_SWINGS = 0x1E00,
	SOUND_HURRY_UP = 0x1F00,
	SOUND_THUD = 0x2000,
	SOUND_DOOR_VANISHES = 0x2200,
	SOUND_ROBOT_SPARKS = 0x2300,
	SOUND_FOOD_EATEN = 0x2401,
	SOUND_DONUT_THROWN = 0x2600,
	SOUND_ROBOT_MOVES = 0x2700,
	SOUND_NINJA_SPLITS = 0x2800,
	SOUND_BONUS_1_BLOW = 0x2900,
	SOUND_MARGE_CLOUD_IDLE = 0x2A01,
	SOUND_STAGE_4_CARD = 0x2C02,
	SOUND_STAGE_6_CARD = 0x3003,
	SOUND_DREAMLAND_BOSS_LEAPS = 0x3800,
	VOICE_FLUNG = 0x3F00,
	VOICE_STUNNED_HARD = 0x3F04,
	VOICE_MAGGIE_MARGE = 0x3F08,
	VOICE_MAGGIE_HOMER = 0x3F09,
	VOICE_MAGGIE_BART = 0x3F0A,
	VOICE_MAGGIE_LISA = 0x3F0B,
	VOICE_EATS = 0x3F0C,
	VOICE_BORED = 0x3F10,
	VOICE_STORY_MARGE = 0x3F14,
	VOICE_STORY_LISA = 0x3F17,
	VOICE_ATTACK = 0x3F20,
	VOICE_HURT = 0x3F24,
	VOICE_HURT_HOMER = 0x3F25,
	VOICE_STUNNED = 0x3F28,
	VOICE_TEAM_MOVE = 0x3F2A,
	VOICE_TEAM_MOVE_2 = 0x3F2B,
	VOICE_BURNS_SEES_MAGGIE = 0x3F2C,
	VOICE_WRESTLER_SHOUTS = 0x3F2D,
	VOICE_READY = 0x3F32,
	VOICE_GO = 0x3F33,
	VOICE_STAGE_8_BOSS_SPEAKS = 0x3F34,
	VOICE_BOSS_ARRIVES = 0x3F35,
	VOICE_BURNS_SPEAKS = 0x3F36,
	VOICE_BEAR_STEPS_OUT = 0x3F37,
	VOICE_BURNS_GLOATS = 0x3F38,
	VOICE_BURNS_HIT = 0x3F39,
	VOICE_FOOTBALL_PLAYER_OUT = 0x3F3A,
	VOICE_STAGE_7_BOSS_BEATEN = 0x3F3B,
	SOUND_COIN = 0x4002,
	SOUND_MARGE_SCENE = 0x4300,
	SOUND_LETTER_TAKEN = 0x4400,
	SOUND_MAGGIE = 0x4500,
	SOUND_STREET_SCENERY = 0x4600,
	SOUND_STAGE_8_BOSS_MOVES = 0x4700,
	SOUND_SHAKE = 0x4800,
	SOUND_BONUS_2_SHAKE = 0x4900,
	SOUND_CAR = 0x4A00,
	SOUND_CLOUD_DEVIL_FLIES = 0x4B00,
	SOUND_LIGHTNING = 0x4C00,
	SOUND_PLAYERS_LEAP_AWAY = 0x4E00,
	SOUND_WALL_BREAKS = 0x4F00,
	SOUND_GHOST_DROPS = 0x5000,
	SOUND_BOMB_LANDS = 0x5200,
	SOUND_SAXOPHONE_HURT = 0x5300,
	SOUND_STAGE_1_CARD = 0x5400,
	SOUND_STAGE_3_CARD = 0x5500,
	SOUND_STAGE_5_CARD = 0x5600,
	SOUND_STAGE_7_CARD = 0x5700,
	SOUND_STAGE_8_CARD = 0x5800,
	SOUND_STORY_TEXT = 0x5900,
	SOUND_HEAVY_MOVEMENT = 0x5A00,
	SOUND_SCROLL_SLOWS_DOWN = 0x5B00,
	SOUND_GORILLA_LEAPS = 0x5C00,
	SOUND_GORILLA_LANDS = 0x5D00,
	SOUND_PLAYER_STUNNED = 0x5E00,
	SOUND_ANIMAL_THROWN = 0x5F00,
	SOUND_DOOR_OPENS = 0x6000,
	SOUND_FIRE_THROWN = 0x6100,
	SOUND_FOOTBALL_PLAYER_CHARGES = 0x6200,
	SOUND_HIT = 0x6300,
	SOUND_HEAVY_THUD = 0x6400,
	SOUND_CRASH = 0x6500,
	SOUND_KRUSTY_BALLOON_HIT = 0x6501,
	SOUND_BOSS_HIT = 0x6600,
	SOUND_BOSS_CRIES = 0x6700,
	SOUND_BOSS_IDLE = 0x6800,
	SOUND_WRESTLER_HURT = 0x6900,
	SOUND_SWING = 0x6A00,
	SOUND_TEACUP_LANDS = 0x6B00,
	SOUND_BURST = 0x6C00,
	SOUND_FOOTBALL_THROWN = 0x6D00,
	SOUND_BREAKS_IN_PIECES = 0x6E00,
	SOUND_EXPLOSION = 0x6F00,
	SOUND_BEAR_BREAKS_OUT = 0x7000,
	SOUND_DREAMLAND_BOSS_BURSTS = 0x7100,
	SOUND_BUZZING = 0x7200,
	SOUND_BEAR_STARTS_OFF = 0x7300,
	SOUND_BEAR_ROARS = 0x7400,
	SOUND_BEAR_WALKS = 0x7500,
	SOUND_CHARGE = 0x7600,
	SOUND_SAXOPHONE_FALLS = 0x7700,
	SOUND_BOSS_LAUGHS = 0x7900,
	SOUND_LIFT = 0x7A00,
	SOUND_ZOMBIE_RISES = 0x7B00,
	SOUND_BURNS_ROBOT_WINDS_UP = 0x7D00,
	SOUND_STAGE_5_END = 0x7E00,
	SOUND_CONTINUE_OVER = 0x7F00,
	SONG_ATTRACT = 0x8000,
	SONG_STAGE_1 = 0x8100,
	SONG_STAGE_2 = 0x8200,
	SONG_AFTER_STAGE_7 = 0x8300,
	SONG_STAGE_3 = 0x8400,
	SONG_STAGE_4 = 0x8500,
	SONG_STAGE_5 = 0x8600,
	SONG_BONUS_START = 0x8700,
	SONG_BONUS_END = 0x8800,
	SONG_BONUS_1 = 0x8900,
	SONG_BONUS_2 = 0x8A00,
	SONG_ENDING = 0x8B00,
	SONG_STAGE_4_BOSS = 0x8C00,
	SONG_STAGE_2_BOSS = 0x8D00,
	SONG_STAGE_5_BOSS = 0x8E00,
	SONG_STAGE_1_BOSS = 0x8F00,
	SONG_NAME_ENTRY = 0x9000,
	SONG_GAME_START = 0x9100,
	SONG_GAME_OVER = 0x9200,
	SONG_STAGE_7 = 0x9300,
	SONG_STAGE_3_PART_1_END = 0x9400,
	SONG_AFTER_STAGES_1_AND_5 = 0x9500,
	SONG_AREA_CLEAR = 0x9600,
	SONG_AFTER_STAGE_4 = 0x9700,
	SONG_BOSS_DEFEATED = 0x9800,
	SONG_STAGE_8_PART_2 = 0x9900,
	SONG_AFTER_STAGE_5 = 0x9A00,
	SONG_STAGE_7_ALIENS = 0x9B00,
	SONG_STAGE_7_BOSS = 0x9C00,
	SONG_STAGE_7_JAPAN = 0x9D00,
	SONG_AFTER_STAGE_2 = 0x9E00,
	SONG_AFTER_BONUS_2 = 0xA000,
	SONG_CONTINUE = 0xA100,
	SONG_STAGE_6 = 0xA400,
	SONG_STAGE_6_BOSS = 0xA500,
	SONG_STAGE_3_PART_2 = 0xA700,
	SONG_STAGE_3_BOSS_AND_STAGE_8 = 0xA800,
	SONG_STAGE_8_BOSS = 0xAA00,
	SONG_AFTER_STAGE_6 = 0xAB00,
	SONG_FINAL_BOSS = 0xAC00,
	SONG_AFTER_BONUS_1 = 0xAD00,
	SOUND_FADE_OUT = 0xFD00,
	SOUND_NONE = 0xFFFF,
};

/* an object's flags */
#define OBJECT_ATTACKING 0x2
#define OBJECT_INVULNERABLE 0x4
#define OBJECT_IN_AIR 0x8
#define OBJECT_ZOOMED 0x10
#define OBJECT_WAS_HIT 0x20
#define OBJECT_HITTABLE 0x40
#define OBJECT_SHOWN 0x80
enum
{
	OBJECT_FREE = 0,
	OBJECT_LENDS_SPRITES = 1,
	OBJECT_HIDDEN = 4,
};

/* how an object's animation goes */
#define ANIMATION_ENDED 0x1
#define ANIMATION_MARK 0x2
#define ANIMATION_HELD 0x40
#define ANIMATION_DRAW_NOW 0x80

/* an object's animation: its number, and whether it starts again */
#define ANIMATION_RESTART 0x80

/* an object's sprite attributes */
#define OBJECT_PRIORITY_1 0x10
#define OBJECT_PRIORITY_2 0x20
#define OBJECT_PRIORITY 0x30
#define OBJECT_PRIORITY_3 0x30
#define OBJECT_FACES_LEFT 0x40
#define OBJECT_OWN_COLOUR 0x80

/* an object's priority, alone */
#define OBJECT_PRIORITY 0x30

/* an enemy's points, and the player who gets them */
#define POINTS_PLAYER 0x30
#define POINTS_FOR_NO_ONE 0x40
#define POINTS_DUE 0x80

/* the shadow of an object, and the player it is of */
#define SHADOW 0xF
#define OF_PLAYER 0x30
#define OF_NO_PLAYER 0x40

/* what is in the way of an enemy */
#define BLOCKED_EVERYWHERE 0x8
#define BLOCKED_BEFORE 0x10
#define BLOCKED_BY_FLOOR 0x20
#define BLOCKED_IN_AIR 0x40
#define BLOCKED_BY_WALL 0x80

/* whose fight an enemy has */
enum
{
	ENEMY_CLASS_NONE = 0,
	ENEMY_CLASS_GOON = 1,
	ENEMY_CLASS_FAT_GOON = 2,
};

/* what an attack does to whom it hits; the touches of what is picked up are negative */
enum
{
	TOUCH_ITEM = -12,
	TOUCH_ITEM_2 = -11,
	TOUCH_WEAPON = -10,
	TOUCH_WEAPON_2 = -9,
	TOUCH_WEAPON_3 = -8,
	TOUCH_FOOD = -7,
	TOUCH_FOOD_2 = -6,
	TOUCH_FOOD_3 = -5,
	TOUCH_FOOD_4 = -4,
	HIT_NONE = 0,
	HIT_BLOW = 1,
	HIT_HEAVY_BLOW = 2,
	HIT_GRAB = 3,
	HIT_STUN = 4,
	HIT_STUN_2 = 5,
	HIT_KNOCK_AWAY = 6,
	HIT_SQUASH = 7,
	HIT_FLING = 8,
	HIT_KNOCK_DOWN = 9,
	HIT_KNOCK_UP = 0xA,
	HIT_POSE = 0xD,
	HIT_BOUNCE_AWAY = 0xE,
	HIT_FLINCH = 0x11,
	HIT_FLINCH_HARD = 0x12,
	HIT_SEND_FLYING = 0x13,
	HIT_KNOCK_BACK = 0x14,
};

/* the kinds of objects: the set of animations each is drawn with */
enum
{
	KIND_MARGE = 0,
	KIND_HOMER = 1,
	KIND_BART = 2,
	KIND_LISA = 3,
	KIND_HIT_SPARKS = 4,
	KIND_OBSTACLES = 5,
	KIND_BROOM = 6,
	KIND_HAMMER = 7,
	KIND_SLINGSHOT = 8,
	KIND_FOOD = 9,
	KIND_MARGE_PORTRAIT = 0xA,
	KIND_HOMER_PORTRAIT = 0xB,
	KIND_BART_PORTRAIT = 0xC,
	KIND_LISA_PORTRAIT = 0xD,
	KIND_SCREEN_PIECES = 0xE,
	KIND_POLICE_CAR_AND_DOORS = 0xF,
	KIND_MOES_AND_GORGE_SCENERY = 0x10,
	KIND_MAGGIE = 0x11,
	KIND_CHANNEL_6_SCENERY = 0x12,
	KIND_BOSS_DOORS_AND_RUBBLE = 0x13,
	KIND_FAMILY = 0x14,
	KIND_GOON = 0x80,
	KIND_FAT_GOON = 0x81,
	KIND_GOON_WITH_UMBRELLA = 0x82,
	KIND_GOON_WITH_SHOVEL = 0x83,
	KIND_GOON_WITH_HAT = 0x84,
	KIND_FAT_GOON_WITH_MALLET = 0x85,
	KIND_DOG = 0x86,
	KIND_WOMAN_IN_APRON = 0x87,
	KIND_FAT_GOON_IN_TEACUP = 0x88,
	KIND_SQUIRREL = 0x89,
	KIND_WOMAN_IN_GREEN = 0x8A,
	KIND_BIRD = 0x8B,
	KIND_BARNEY = 0x8C,
	KIND_LUMBERJACK = 0x8D,
	KIND_BELLY_DANCER = 0x8E,
	KIND_ROBOT = 0x8F,
	KIND_FIREMAN_GOON = 0x90,
	KIND_ZOMBIE = 0x91,
	KIND_FOOTBALL_PLAYER = 0x92,
	KIND_KID_IN_SUNGLASSES = 0x93,
	KIND_WRESTLER = 0x94,
	KIND_RABBIT = 0x95,
	KIND_CLOWN_ON_BALL = 0x96,
	KIND_GRABBING_ZOMBIE = 0x97,
	KIND_ONE_EARED_RABBIT = 0x98,
	KIND_CLOWN_ON_BALL_2 = 0x99,
	KIND_GHOST_ON_ROPE = 0x9A,
	KIND_GHOST = 0x9B,
	KIND_SMITHERS = 0x9C,
	KIND_KRUSTY_BALLOON = 0x9D,
	KIND_MOE = 0x9E,
	KIND_GORILLA = 0x9F,
	KIND_BLUEBIRD = 0xA0,
	KIND_NINJA = 0xA1,
	KIND_BEAR = 0xA2,
	KIND_KABUKI_WARRIOR = 0xA3,
	KIND_KRUSTY_TOYS_HELICOPTER = 0xA4,
	KIND_GIRL_WITH_FOOD = 0xA5,
	KIND_NELSON = 0xA6,
	KIND_MILHOUSE = 0xA7,
	KIND_SKINNER = 0xA8,
	KIND_SIDESHOW_BOB = 0xA9,
	KIND_POSTERS = 0xAA,
	KIND_DRINK_VENDOR = 0xAB,
	KIND_BURGER_EATER = 0xAC,
	KIND_HURRY_UP = 0xAE,
	KIND_BOULDER = 0xAF,
	KIND_SPEECH_BALLOONS = 0xB0,
	KIND_SPEECH_BALLOONS_2 = 0xB1,
	KIND_CAGED_GORILLA = 0xB2,
	KIND_KENT_BROCKMAN = 0xB3,
	KIND_OCTOPUS = 0xB4,
	KIND_SCHOOLBOY_WITH_BOOKS = 0xB5,
	KIND_WALKING_DONUT = 0xB7,
	KIND_FLYING_SAXOPHONE = 0xB8,
	KIND_MARGE_CLOUD = 0xB9,
	KIND_BUBBLES = 0xBA,
	KIND_BUBBLES_2 = 0xBB,
	KIND_KNIGHT = 0xBC,
	KIND_KNIGHT_2 = 0xBD,
	KIND_KNIGHT_3 = 0xBE,
	KIND_KNIGHT_4 = 0xBF,
	KIND_KNIGHT_5 = 0xC0,
	KIND_KNIGHT_6 = 0xC1,
	KIND_GRIM_REAPER = 0xC2,
	KIND_GANGSTER = 0xC3,
	KIND_GANGSTER_2 = 0xC4,
	KIND_DOG_2 = 0xC5,
	KIND_CRYPT_SLAB = 0xC6,
	KIND_CLOUD_DEVIL = 0xC7,
	KIND_POINTING_HAND = 0xC8,
	KIND_PATTY_AND_SELMA = 0xC9,
	KIND_GRANDPA = 0xCA,
	KIND_BLEEDING_GUMS_MURPHY = 0xCB,
	KIND_BURNS_ROBOT = 0xCC,
	KIND_BURNS_ROBOT_2 = 0xCD,
	KIND_BURNS_ROBOT_3 = 0xCE,
	KIND_FROG = 0xCF,
	KIND_BUBBLES_3 = 0xD0,
	KIND_DREAMLAND_BOSS_BALLS = 0xD1,
	KIND_BURNS_ROBOT_4 = 0xD2,
	KIND_MR_BURNS = 0xD3,
	KIND_BURNS_ROBOT_5 = 0xD4,
	KIND_NUMBERS = 0xD5,
	KIND_CRAWLING_MAN = 0xD6,
	KIND_ITCHY_AND_SCRATCHY_HEADS = 0xD7,
};

/* the controls */
#define JOYSTICK_RIGHT 0x2

/* the modes of the program */
enum
{
	MODE_TEST = 0,
	MODE_ATTRACT = 1,
	MODE_GAME = 2,
};

/* whether a player is in the game */
enum
{
	PLAY_STATUS_OUT = 0,
	PLAY_STATUS_CONTINUING = 1,
	PLAY_STATUS_PLAYING = 2,
};

/* the stages' scenes */
enum
{
	SCENE_STAGE_1 = 0,
	SCENE_STAGE_2 = 1,
	SCENE_FOREST = 3,
	SCENE_CEMETERY = 4,
	SCENE_STAGE_4 = 5,
	SCENE_STAGE_5 = 6,
	SCENE_STAGE_6 = 8,
	SCENE_STAGE_7 = 9,
	SCENE_STAGE_8 = 0xB,
};

/* the maps the tile layers are drawn from */
enum
{
	MAP_ATTRACT = 0,
	MAP_HIGH_SCORES = 2,
	MAP_NAME_ENTRY = 3,
	MAP_PORTRAITS = 0x80,
	MAP_STORY_1 = 0x81,
	MAP_STAGE_1 = 0x82,
	MAP_BONUS_1 = 0x83,
	MAP_STAGE_2 = 0x84,
	MAP_FOREST = 0x86,
	MAP_CEMETERY = 0x87,
	MAP_STAGE_4 = 0x88,
	MAP_STAGE_5 = 0x89,
	MAP_STAGE_6 = 0x8A,
	MAP_BONUS_2 = 0x8B,
	MAP_STAGE_7 = 0x8C,
	MAP_STAGE_8 = 0x8D,
	MAP_ENDING = 0x8E,
};

/* what is asked of the palettes */
enum
{
	PALETTE_REQUEST_NONE = 0,
	PALETTE_REQUEST_SETS = 1,
	PALETTE_REQUEST_EFFECT = 2,
	PALETTE_REQUEST_BACKGROUND_COLOUR = 3,
	PALETTE_REQUEST_DARKEN = 4,
	PALETTE_REQUEST_BRIGHTEN = 5,
	PALETTE_REQUEST_WHITE_FLASH = 6,
	PALETTE_REQUEST_CLEAR = 7,
	PALETTE_REQUEST_SHADE = 8,
};

/* the states a hit puts any object in */
enum
{
	OBJECT_BEATEN = 0xFE,
	OBJECT_HURT = 0xFF,
};

/* bonus_1_contest: ram.scene_state */
enum
{
	BONUS_1_CONTEST_START = 0,
	BONUS_1_CONTEST_PLAY = 1,
	BONUS_1_FINISH = 2,
};

/* bonus_2_contest: ram.bonus_2_state */
enum
{
	BONUS_2_START_MUSIC = 0,
	BONUS_2_INTRO_SET_UP = 1,
	BONUS_2_INTRO_TRY = 2,
	BONUS_2_SET_UP = 3,
	BONUS_2_COUNTDOWN = 4,
	BONUS_2_YELL = 5,
	BONUS_2_RESULTS = 6,
	BONUS_2_END = 7,
};

/* wrestler_update: object.state */
enum
{
	WRESTLER_ENTRANCE = 0,
	WRESTLER_WALK = 1,
	WRESTLER_PUNCH = 2,
	WRESTLER_GUARD = 3,
	WRESTLER_JUMP = 4,
	WRESTLER_JUMP_2 = 5,
	WRESTLER_IDLE = 6,
	WRESTLER_WAIT_TARGET_UP = 7,
	WRESTLER_BEATEN = 253,
	WRESTLER_KNOCKED_DOWN = 254,
	WRESTLER_FLINCH = 255,
};

/* bonus_1_intro: ram.scene_state */
enum
{
	BONUS_1_INTRO_PAN = 0,
	BONUS_1_INTRO_SET_UP = 1,
	BONUS_1_INTRO_SHOW_HOW = 2,
};

/* speech_balloon_update: object.state */
enum
{
	SPEECH_BALLOON_START = 0,
	SPEECH_BALLOON_FOLLOW = 1,
};

/* bonus_1_contest_start: ram.scene_substate */
enum
{
	BONUS_1_CONTEST_SET_UP = 0,
	BONUS_1_CONTEST_READY = 1,
};

/* bonus_1_contest_play: ram.scene_substate */
enum
{
	BONUS_1_START_MUSIC = 0,
	BONUS_1_BLOW_UNTIL_DONE = 1,
};

/* bonus_1_finish: ram.scene_substate */
enum
{
	BONUS_1_FINISH_MUSIC = 0,
	BONUS_1_RESULTS = 1,
	BONUS_1_TOP_UP_BALLOONS = 2,
	BONUS_1_FLY_AWAY = 3,
	BONUS_1_END = 4,
};

/* bonus_1_flight: object.bonus_1.flight */
enum
{
	BONUS_1_FLY = 0,
	BONUS_1_POPPED = 1,
};

/* bonus_1_fly: object.bonus_1.flight_step */
enum
{
	BONUS_1_TAKE_OFF = 0,
	BONUS_1_LIFT_OFF = 1,
	BONUS_1_SPEED_UP = 2,
	BONUS_1_RISE = 3,
};

/* bonus_1_popped: object.bonus_1.flight_step */
enum
{
	BONUS_1_POP = 0,
	BONUS_1_FALL = 1,
	BONUS_1_LIE = 2,
	BONUS_1_FALL_DONE = 3,
};

/* bonus_pan: ram.step_subphase */
enum
{
	BONUS_PAN_START = 0,
	BONUS_PAN_UP = 1,
};

/* bonus_blink_hints: what it is asked for */
enum
{
	BONUS_HIDE_HINTS = 0,
	BONUS_SHOW_HINTS_1 = 1,
	BONUS_HIDE_HINTS_2 = 2,
	BONUS_SHOW_HINTS_2 = 3,
};

/* bonus_title: ram.bonus_title_step */
enum
{
	BONUS_TITLE_WAIT = 0,
	BONUS_TITLE_SHOW = 1,
	BONUS_TITLE_DONE = 2,
};

/* bonus_2_player: object.bonus_2.reaction */
enum
{
	BONUS_2_WAIT_START = 0,
	BONUS_2_LEVEL = 1,
	BONUS_2_NOT_FULL = 2,
	BONUS_2_NOT_FULL_2 = 3,
	BONUS_2_NOT_FULL_3 = 4,
	BONUS_2_NOT_FULL_4 = 5,
	BONUS_2_END_POSE = 6,
	BONUS_2_FULL = 7,
	BONUS_2_SHAKE = 8,
	BONUS_2_SQUASH = 9,
	BONUS_2_METER_JUMPS = 10,
	BONUS_2_BOUNCE = 11,
};

/* bonus_results: ram.bonus_results_state */
enum
{
	BONUS_RESULTS_START = 0,
	BONUS_RESULTS_FIRST = 1,
	BONUS_RESULTS_SECOND = 2,
	BONUS_RESULTS_THIRD = 3,
	BONUS_RESULTS_FOURTH = 4,
	BONUS_RESULTS_WAIT = 5,
	BONUS_RESULTS_WAIT_COUNT = 6,
	BONUS_RESULTS_COUNT_POINTS = 7,
};

/* wrestler_beaten: object.action */
enum
{
	WRESTLER_BEATEN_WAIT = 0,
	WRESTLER_BLINK_OUT = 1,
};

/* wrestler_knocked_down: object.action */
enum
{
	WRESTLER_FALL = 0,
	WRESTLER_LIE = 1,
	WRESTLER_GET_UP = 2,
};

/* wrestler_flinch: object.action */
enum
{
	WRESTLER_FLINCH_WAIT = 0,
	WRESTLER_FLINCH_LAND = 1,
};

/* wrestler_entrance: object.action */
enum
{
	WRESTLER_PUT_IN = 0,
	WRESTLER_ENTRANCE_DROP = 1,
	WRESTLER_ENTRANCE_POSE = 2,
	WRESTLER_ENTRANCE_STEP_OUT = 3,
	WRESTLER_ENTRANCE_LAND = 4,
	WRESTLER_ENTRANCE_STAND = 5,
	WRESTLER_ENTRANCE_SHOUT = 6,
	WRESTLER_ENTRANCE_END = 7,
};

/* wrestler_punch: object.action */
enum
{
	WRESTLER_PUNCH_WIND_UP = 0,
	WRESTLER_PUNCH_STRIKE = 1,
	WRESTLER_PUNCH_RECOVER = 2,
};

/* wrestler_jump: object.action */
enum
{
	WRESTLER_JUMP_RISE = 0,
	WRESTLER_JUMP_LAND = 1,
	WRESTLER_JUMP_RECOVER = 2,
	WRESTLER_JUMP_END = 3,
};

/* wrestler_idle: object.action */
enum
{
	WRESTLER_IDLE_LOOK = 0,
	WRESTLER_IDLE_END = 1,
};

/* name_entry: ram.name_entry_state */
enum
{
	NAME_ENTRY_SET_UP = 0,
	NAME_ENTRY_TYPE_INITIALS = 1,
	NAME_ENTRY_LINGER = 2,
};

/* ending: ram.scene_state */
enum
{
	ENDING_SET_UP = 0,
	ENDING_SHOW_FAMILY = 1,
	ENDING_ROLL_CREDITS = 2,
	ENDING_TOSS = 3,
	ENDING_CATCH = 4,
	ENDING_FADE_START = 5,
	ENDING_FADE = 6,
};

/* stage_7_boss_update: object.state */
enum
{
	STAGE_7_BOSS_ENTRANCE = 0,
	STAGE_7_BOSS_WALK = 1,
	STAGE_7_BOSS_ATTACK = 2,
	STAGE_7_BOSS_CHARGE = 3,
	STAGE_7_BOSS_JUMP_AWAY = 4,
	STAGE_7_BOSS_IDLE = 5,
	STAGE_7_BOSS_WAIT_TARGET_UP = 6,
	STAGE_7_BOSS_BEATEN = 253,
	STAGE_7_BOSS_KNOCKED_DOWN = 254,
	STAGE_7_BOSS_FLINCH = 255,
};

/* stage_7_boss_helper_update: object.state */
enum
{
	STAGE_7_BOSS_HELPER_IDLE = 0,
	STAGE_7_BOSS_HELPER_MOVE = 1,
	STAGE_7_BOSS_HELPER_MOVE_2 = 2,
	STAGE_7_BOSS_HELPER_MOVE_3 = 3,
	STAGE_7_BOSS_HELPER_MOVE_4 = 4,
	STAGE_7_BOSS_HELPER_MOVE_5 = 5,
	STAGE_7_BOSS_HELPER_MOVE_6 = 6,
	STAGE_7_BOSS_HELPER_ATTACK = 7,
};

/* stage_7_boss_beaten: object.action */
enum
{
	STAGE_7_BOSS_BEATEN_WAIT = 0,
	STAGE_7_BOSS_BLINK_OUT = 1,
};

/* stage_7_boss_knocked_down: object.action */
enum
{
	STAGE_7_BOSS_FALL = 0,
	STAGE_7_BOSS_LIE = 1,
	STAGE_7_BOSS_GET_UP = 2,
};

/* stage_7_boss_flinch: object.action */
enum
{
	STAGE_7_BOSS_FLINCH_WAIT = 0,
	STAGE_7_BOSS_FLINCH_LAND = 1,
};

/* stage_7_boss_entrance: object.action */
enum
{
	STAGE_7_BOSS_PUT_IN = 0,
	STAGE_7_BOSS_START_ENTRANCE = 1,
	STAGE_7_BOSS_MOVE_HELPERS = 2,
	STAGE_7_BOSS_STEP_FORWARD = 3,
	STAGE_7_BOSS_ARRIVE = 4,
	STAGE_7_BOSS_ENTRANCE_POSE = 5,
	STAGE_7_BOSS_ENTRANCE_END = 6,
};

/* stage_7_boss_attack: object.action */
enum
{
	STAGE_7_BOSS_WIND_UP = 0,
	STAGE_7_BOSS_STRIKE = 1,
	STAGE_7_BOSS_RECOVER = 2,
};

/* stage_7_boss_charge: object.action */
enum
{
	STAGE_7_BOSS_CHARGING = 0,
	STAGE_7_BOSS_CHARGE_END = 1,
};

/* stage_7_boss_jump_away: object.action */
enum
{
	STAGE_7_BOSS_JUMP_RISE = 0,
	STAGE_7_BOSS_JUMP_LAND = 1,
	STAGE_7_BOSS_JUMP_END = 2,
};

/* stage_7_boss_helper_move: object.action */
enum
{
	STAGE_7_BOSS_HELPER_START_MOVE = 0,
	STAGE_7_BOSS_HELPER_MOVING = 1,
};

/* stage_7_boss_helper_attack: object.action */
enum
{
	STAGE_7_BOSS_HELPER_THROW_START = 0,
	STAGE_7_BOSS_HELPER_THROW_END = 1,
};

/* stage_1_end: ram.scene_state */
enum
{
	STAGE_1_END_START = 0,
	STAGE_1_END_PUT_POLICE_CAR = 1,
	STAGE_1_END_MOVE_POLICE_CAR = 2,
	STAGE_1_END_WAIT = 3,
	STAGE_1_END_CAR_SOUND = 4,
};

/* stage_2_end: ram.scene_state */
enum
{
	SCENE_CLEAR = 0,
	STAGE_2_END_SET_UP = 1,
	STAGE_END_JUMP_AWAY = 2,
	STAGE_2_END_SHOW_AREA_3 = 3,
	STAGE_2_END_PUT_PLAYERS = 4,
	STAGE_2_END_PLAYERS_LOOK_AROUND = 5,
	STAGE_2_END_PLAYERS_LOOK_AROUND_2 = 6,
	SCENE_END = 7,
};

/* stage_5_end: ram.scene_state */
enum
{
	STAGE_5_END_SET_UP = 1,
	STAGE_5_END_SHOW_PLAYERS = 3,
	STAGE_5_END_FADE = 4,
	STAGE_5_END_FINISH = 5,
};

/* post_bonus_2_scene: ram.scene_state */
enum
{
	POST_BONUS_2_SCENE_SET_UP = 0,
	POST_BONUS_2_SCENE_SHOW = 1,
	POST_BONUS_2_SCENE_WAIT = 2,
	POST_BONUS_2_SCENE_PAN = 3,
	POST_BONUS_2_SCENE_FINISH = 4,
};

/* stage_7_scene: ram.scene_state */
enum
{
	STAGE_7_SCENE_SET_UP = 0,
	STAGE_7_SCENE_WAIT_SCROLL = 1,
	STAGE_7_SCENE_WAIT_SIGNAL = 2,
	STAGE_7_SCENE_LIFT = 3,
};

/* stage_7_scene: ram.scene_substate */
enum
{
	STAGE_7_SCENE_WAIT_TRAIN = 0,
	STAGE_7_SCENE_PUT_CHAIN = 1,
	STAGE_7_SCENE_MOVE_CHAIN = 2,
	STAGE_7_SCENE_CHAIN_DONE = 3,
};

/* stage_7_end: ram.scene_state */
enum
{
	STAGE_7_END_SET_UP = 0,
	STAGE_7_END_SHOW = 1,
	STAGE_7_END_BOARD = 2,
	STAGE_7_END_TAKE_OFF = 3,
	STAGE_7_END_SLOW_DOWN = 4,
	STAGE_7_END_FINISH = 5,
};

/* stage_8_end: ram.scene_state */
enum
{
	STAGE_8_END_SET_UP = 0,
	STAGE_8_END_SHOW = 1,
	STAGE_8_END_HOLD = 2,
	STAGE_8_END_SWITCH_VIEW = 3,
	STAGE_8_END_SHOW_RUBBLE = 4,
	STAGE_8_END_REUNION = 5,
	STAGE_8_END_RUN_FAMILY = 6,
	STAGE_8_END_FINISH = 7,
};

/* stage_8_start: ram.scene_state */
enum
{
	STAGE_8_START_SET_UP = 0,
	STAGE_8_START_SHOW = 1,
	STAGE_8_START_DESCEND = 2,
	STAGE_8_START_STOP = 3,
	STAGE_8_START_LANDING = 4,
	STAGE_8_START_RUN_OFF = 5,
	STAGE_8_START_WAIT_END = 6,
};

/* stage_6_end: ram.scene_state */
enum
{
	STAGE_6_END_START = 0,
	STAGE_6_END_EFFECT = 1,
	STAGE_6_END_FINISH = 2,
};

/* stage_6_wake: ram.scene_state */
enum
{
	STAGE_6_WAKE_SET_UP = 0,
	STAGE_6_WAKE_SHOW_PLAYERS = 1,
	STAGE_6_WAKE_START = 2,
	STAGE_6_WAKE_WAVE = 3,
};

/* stage_end_jump_away: ram.scene_substate */
enum
{
	STAGE_END_PUT_JUMPERS = 0,
	STAGE_END_RUN_JUMPERS = 1,
};

/* stage_end_run_jumpers: object.type */
enum
{
	STAGE_END_JUMPER_WAIT = 0,
	STAGE_END_JUMPER_FLY = 1,
	STAGE_END_JUMPER_LAST_LEG = 2,
	STAGE_END_JUMPER_VANISH = 3,
};

/* stage_5_end_finish: ram.dream_wave_step */
enum
{
	DREAM_WAVE_START = 0,
	DREAM_WAVE_GROW = 1,
	DREAM_WAVE_KEEP = 2,
};

/* stage_8_start_run_players: object.state */
enum
{
	STAGE_8_START_PLAYER_RIDE = 0,
	STAGE_8_START_PLAYER_DROP = 1,
	STAGE_8_START_PLAYER_LOOK = 2,
	STAGE_8_START_PLAYER_TURN = 3,
	STAGE_8_START_PLAYER_RUN = 4,
	STAGE_8_START_PLAYER_GONE = 5,
};

/* stage_8_end_run_family: object.state */
enum
{
	STAGE_8_END_ACTOR_REST = 0,
	STAGE_8_END_WALKER = 1,
	STAGE_8_END_MAGGIE_TAKER = 2,
	STAGE_8_END_EXTRA = 3,
	STAGE_8_END_SLOW_EXTRA = 4,
};

/* stage_8_end_walker: object.action */
enum
{
	STAGE_8_END_ACTOR_START = 0,
	STAGE_8_END_WALKER_GO = 1,
	STAGE_8_END_WALKER_ARRIVE = 2,
	STAGE_8_END_ACTOR_DONE = 3,
};

/* stage_8_end_extra: object.action */
enum
{
	STAGE_8_END_EXTRA_GO = 1,
	STAGE_8_END_EXTRA_ARRIVE = 2,
};

/* stage_8_end_slow_extra: object.action */
enum
{
	STAGE_8_END_SLOW_EXTRA_GO = 1,
};

/* stage_8_end_maggie_taker: object.action */
enum
{
	STAGE_8_END_TAKER_WAIT = 0,
	STAGE_8_END_TAKE_MAGGIE = 1,
	STAGE_8_END_HOLDING_MAGGIE = 2,
	STAGE_8_END_TAKER_DONE = 3,
};

/* dream_wave_fade_out: ram.dream_wave_step */
enum
{
	DREAM_WAVE_START_FULL = 0,
	DREAM_WAVE_HOLD = 1,
	DREAM_WAVE_SHRINK = 2,
	DREAM_WAVE_DONE = 3,
};

/* krusty_balloon: object.state */
enum
{
	KRUSTY_BALLOON_COME_IN = 0,
	KRUSTY_BALLOON_CHASE = 1,
	KRUSTY_BALLOON_ATTACK = 2,
	KRUSTY_BALLOON_VOLLEY = 3,
	KRUSTY_BALLOON_STOMPING = 4,
	KRUSTY_BALLOON_WAIT_FOR_TARGET = 5,
	KRUSTY_BALLOON_BEATEN = 253,
	KRUSTY_BALLOON_KNOCKED_UP = 254,
	KRUSTY_BALLOON_FLINCH = 255,
};

/* krusty_balloon_shot: object.state */
enum
{
	KRUSTY_BALLOON_SHOT_FLY = 0,
	KRUSTY_BALLOON_SHOT_DRIFT = 1,
	KRUSTY_BALLOON_SHOT_OPEN = 2,
	KRUSTY_BALLOON_SHOT_FALL = 3,
	KRUSTY_BALLOON_SHOT_VANISH = 255,
};

/* story_1: ram.scene_state */
enum
{
	STORY_1_SET_UP_STREET = 0,
	STORY_1_STREET = 1,
	STORY_1_REDRAW = 2,
	STORY_1_RISE = 3,
	STORY_1_PAN = 4,
	STORY_1_END = 5,
};

/* boss_door: object.state */
enum
{
	BOSS_DOOR_SET_UP = 0,
	BOSS_DOOR_CLOSED = 1,
	BOSS_DOOR_OPEN = 2,
};

/* boss_door_stage_8: object.state */
enum
{
	BOSS_DOOR_STAGE_8_SET_UP = 0,
};

/* cemetery_scroll_update: ram.stage_scroll_step */
enum
{
	CEMETERY_SCROLL_START = 0,
	CEMETERY_SCROLL_SPEED_UP = 1,
	CEMETERY_SCROLL_CRUISE = 2,
	CEMETERY_SCROLL_SLOW_DOWN = 3,
	CEMETERY_PUT_IN_BOSS = 4,
	CEMETERY_FOLLOW_CAMERA = 5,
};

/* stage_5_scroll: ram.stage_scroll_step */
enum
{
	STAGE_5_NEXT_PART = 0,
	STAGE_5_NEXT_PART_2 = 1,
	STAGE_5_NEXT_PART_3 = 2,
	STAGE_5_NEXT_PART_4 = 3,
	STAGE_5_NEXT_PART_5 = 4,
	STAGE_5_NEXT_PART_6 = 5,
	STAGE_5_NEXT_PART_7 = 6,
	STAGE_5_NEXT_PART_8 = 7,
	STAGE_5_SCROLL_END = 8,
};

/* screen_shake: ram.screen_shake_on */
enum
{
	SCREEN_SHAKE_NONE = 0,
	SCREEN_SHAKE_BY_KIND = 1,
};

/* camera_check_x: camera_check.kind */
enum
{
	CAMERA_STOP_AT_X_LEFT = 0,
	CAMERA_DROP_PUSH_X = 1,
	CAMERA_X_FREE_LEFT = 2,
	CAMERA_X_FOLLOWS_Y_DOWN = 3,
	CAMERA_X_FOLLOWS_Y_UP = 4,
};

/* camera_check_x: camera_check.kind */
enum
{
	CAMERA_STOP_AT_X = 0,
	CAMERA_NEXT_ENTRY_AT_X = 2,
};

/* camera_check_y: camera_check.kind */
enum
{
	CAMERA_Y_FREE_UP = 0,
	CAMERA_STOP_AT_Y_UP = 1,
	CAMERA_DROP_PUSH_Y = 2,
	CAMERA_Y_FREE = 3,
};

/* camera_check_y: camera_check.kind */
enum
{
	CAMERA_Y_FREE_DOWN = 0,
	CAMERA_STOP_AT_Y = 1,
};

/* camera_next_entry: camera_check.kind */
enum
{
	CAMERA_ENTRY_START_NONE = 0,
	CAMERA_MOVE_TO_LAST_ENTRY_X = 1,
	CAMERA_ENTRY_START_NONE_2 = 2,
	CAMERA_ENTRY_START_GOING_UP = 3,
	CAMERA_ENTRY_START_GOING_DOWN = 4,
};

/* camera_scale_move: what it is asked for */
enum
{
	CAMERA_SCALE_NONE = 0,
	CAMERA_SCALE_DOUBLE = 2,
	CAMERA_SCALE_QUADRUPLE = 3,
	CAMERA_SCALE_QUARTER = 253,
	CAMERA_SCALE_HALF = 254,
};

/* krusty_balloon_beaten: object.krusty_balloon.step */
enum
{
	KRUSTY_BALLOON_DEFLATE = 0,
	KRUSTY_BALLOON_BEATEN_WAIT = 1,
	KRUSTY_BALLOON_WAIT_FOR_PLAYERS = 2,
	KRUSTY_BALLOON_FALL_AND_LAND = 3,
};

/* krusty_balloon_knocked_up: object.krusty_balloon.step */
enum
{
	KRUSTY_BALLOON_FLY_UP = 0,
	KRUSTY_BALLOON_KNOCKED_UP_STOMP = 1,
};

/* krusty_balloon_come_in: object.krusty_balloon.step */
enum
{
	KRUSTY_BALLOON_APPEAR = 0,
	KRUSTY_BALLOON_RISE = 1,
	KRUSTY_BALLOON_DRIFT_AWAY = 2,
	KRUSTY_BALLOON_DRIFT_BACK = 3,
	KRUSTY_BALLOON_LAND = 4,
	KRUSTY_BALLOON_BOUNCE_UP = 5,
};

/* krusty_balloon_bounce_up: object.krusty_balloon.squash_step */
enum
{
	KRUSTY_BALLOON_REBOUND = 0,
	KRUSTY_BALLOON_REBOUND_END = 1,
};

/* krusty_balloon_attack: object.krusty_balloon.step */
enum
{
	KRUSTY_BALLOON_ATTACK_START = 0,
	KRUSTY_BALLOON_ATTACK_HIT = 1,
	KRUSTY_BALLOON_ATTACK_END = 2,
};

/* krusty_balloon_volley: object.krusty_balloon.step */
enum
{
	KRUSTY_BALLOON_VOLLEY_TAKE_POSITION = 0,
	KRUSTY_BALLOON_VOLLEY_THROW = 1,
	KRUSTY_BALLOON_VOLLEY_PAUSE = 2,
	KRUSTY_BALLOON_VOLLEY_WAIT = 3,
	KRUSTY_BALLOON_VOLLEY_SHRINK = 4,
};

/* krusty_balloon_stomping: object.krusty_balloon.step */
enum
{
	KRUSTY_BALLOON_STOMP_LAND = 0,
	KRUSTY_BALLOON_STOMP_BOUNCE = 1,
};

/* krusty_balloon_throw: object.krusty_balloon.throw_side */
enum
{
	KRUSTY_BALLOON_THROW_RIGHT = 0,
	KRUSTY_BALLOON_THROW_SPREAD = 1,
	KRUSTY_BALLOON_THROW_LEFT = 2,
};

/* krusty_balloon_wobble: object.krusty_balloon.squash_step */
enum
{
	KRUSTY_BALLOON_WOBBLE_WIDEN = 0,
	KRUSTY_BALLOON_WOBBLE_NARROW = 1,
	KRUSTY_BALLOON_WOBBLE_STRETCH = 2,
	KRUSTY_BALLOON_WOBBLE_RESTORE = 3,
};

/* stage_1_title_card: ram.title_card_step */
enum
{
	STAGE_1_TITLE_SOUND = 0,
	STAGE_1_TITLE_SHOW = 1,
	TITLE_CARD_COUNT_FRAMES = 2,
};

/* stage_2_title_card: ram.title_card_step */
enum
{
	TITLE_CARD_READY_SCREEN = 0,
	STAGE_2_TITLE_SHOW = 1,
	STAGE_2_TITLE_PICTURE_SOUND = 2,
};

/* stage_3_title_card: ram.title_card_step */
enum
{
	STAGE_3_TITLE_READY_SCREEN = 0,
	STAGE_3_TITLE_SHOW = 1,
	STAGE_3_TITLE_PICTURE_SOUND = 2,
};

/* stage_4_title_card: ram.title_card_step */
enum
{
	STAGE_4_TITLE_SHOW = 1,
	STAGE_4_TITLE_PICTURE_SOUND = 2,
};

/* stage_5_title_card: ram.title_card_step */
enum
{
	STAGE_5_TITLE_READY_SCREEN = 0,
	STAGE_5_TITLE_SHOW = 1,
};

/* stage_6_title_card: ram.title_card_step */
enum
{
	STAGE_6_TITLE_SOUND = 0,
	STAGE_6_TITLE_SHOW = 1,
};

/* stage_7_title_card: ram.title_card_step */
enum
{
	STAGE_7_TITLE_SOUND = 0,
	STAGE_7_TITLE_SHOW = 1,
	STAGE_7_TITLE_SECOND_PICTURE = 2,
	STAGE_7_TITLE_CARD_COUNT_FRAMES = 3,
};

/* stage_8_title_card: ram.title_card_step */
enum
{
	STAGE_8_TITLE_SOUND = 0,
	STAGE_8_TITLE_SHOW = 1,
};

/* story_1_rise: ram.scene_substate */
enum
{
	STORY_1_RISE_START = 0,
	STORY_1_RISE_SLOW_DOWN = 1,
	STORY_1_RISE_COAST = 2,
};

/* story_1_pan: ram.scene_substate */
enum
{
	STORY_1_PAN_RIGHT = 0,
	STORY_1_PAN_WAIT = 1,
};

/* story_1_end: ram.scene_substate */
enum
{
	STORY_1_END_START = 0,
	STORY_1_END_SOUNDS = 1,
	STORY_1_HIDE_TEXT = 2,
	STORY_1_SHOW_TEXT = 3,
	STORY_1_HIDE_TEXT_2 = 4,
	STORY_1_SHOW_TEXT_2 = 5,
	STORY_1_HIDE_TEXT_3 = 6,
	STORY_1_SHOW_TEXT_3 = 7,
	STORY_1_HIDE_TEXT_4 = 8,
	STORY_1_SHOW_TEXT_4 = 9,
	STORY_1_FINISH = 10,
};

/* story_1_family: what it is asked for */
enum
{
	STORY_1_MARGE = 0,
	STORY_1_HOMER = 1,
	STORY_1_BART = 2,
	STORY_1_LISA = 3,
};

/* story_1_marge: object.type */
enum
{
	STORY_1_MARGE_WALKS_IN = 0,
};

/* story_1_homer: object.type */
enum
{
	STORY_1_HOMER_WALKS_IN = 0,
};

/* story_1_bart: object.type */
enum
{
	STORY_1_BART_WALKS_IN = 0,
};

/* story_1_lisa: object.type */
enum
{
	STORY_1_LISA_WALKS_IN = 0,
};

/* story_1_runners: what it is asked for */
enum
{
	STORY_1_SMITHERS = 0,
	STORY_1_FIRST_GOON = 1,
	STORY_1_SECOND_GOON = 2,
};

/* story_1_smithers: object.type */
enum
{
	STORY_1_SMITHERS_RUNS_IN = 0,
};

/* story_1_first_goon: object.type */
enum
{
	STORY_1_FIRST_GOON_APPEARS = 0,
};

/* story_1_second_goon: object.type */
enum
{
	STORY_1_SECOND_GOON_APPEARS = 0,
};

/* story_1_text: object.type */
enum
{
	STORY_1_TEXT_APPEARS = 0,
	STORY_1_TEXT_SOUND = 1,
	STORY_1_TEXT_GOES = 2,
	STORY_1_TEXT_GONE = 3,
};

/* story_1_dropped_object: object.type */
enum
{
	STORY_1_DROPPED_OBJECT_FALL = 0,
	STORY_1_DROPPED_OBJECT_GONE = 1,
};

/* stage_7_scroll: ram.stage_scroll_step */
enum
{
	STAGE_7_NEXT_PART = 0,
	STAGE_7_SCROLL_END = 1,
};

/* bomb_goon: object.state */
enum
{
	BOMB_GOON_START = 0,
	ENEMY_THINK = 2,
	ENEMY_ACT = 3,
	ENEMY_REACT = 4,
	ENEMY_CLIMB = 5,
};

/* goon_wait_then_strike: object.action_step */
enum
{
	GOON_WAIT_FOR_TARGET_ON_FLOOR = 0,
	GOON_WAIT_THEN_STRIKE_SWING = 1,
	GOON_STRIKE_HIT = 2,
	GOON_STRIKE_RECOVER = 3,
	GOON_ACTION_END = 4,
};

/* goon_wait_then_strike_2: object.action_step */
enum
{
	GOON_WAIT_THEN_STRIKE_2_SWING = 1,
};

/* goon_quick_strike: object.action_step */
enum
{
	GOON_QUICK_STRIKE_SWING = 0,
	GOON_QUICK_STRIKE_HIT = 1,
	GOON_QUICK_STRIKE_RECOVER = 2,
	GOON_QUICK_STRIKE_ACTION_END = 3,
};

/* goon_quick_strike_2: object.action_step */
enum
{
	GOON_QUICK_STRIKE_2_SWING = 0,
	GOON_QUICK_STRIKE_2_HIT = 1,
	GOON_QUICK_STRIKE_2_STRIKE_RECOVER = 2,
	GOON_QUICK_STRIKE_2_ACTION_END = 3,
};

/* goon_jump_attack: object.action_step */
enum
{
	GOON_JUMP_OR_RUN = 0,
	GOON_JUMP_ATTACK_LEAP = 1,
	GOON_JUMP_ATTACK_FALL = 2,
	GOON_JUMP_ATTACK_LAND = 3,
	GOON_JUMP_ATTACK_RUN_END = 4,
};

/* goon_jump_up_or_grab: object.action_step */
enum
{
	GOON_JUMP_UP_LEAP = 1,
};

/* goon_bomb_run_in: object.state */
enum
{
	GOON_BOMB_RUN_IN_SET_UP = 0,
	GOON_BOMB_RUN_IN_STEP = 1,
};

/* goon_bomb: object.state */
enum
{
	GOON_BOMB_SET_UP = 0,
	GOON_BOMB_FLY = 1,
	GOON_BOMB_EXPLODE = 2,
	GOON_BOMB_EXPLOSION_END = 3,
};

/* goon_close_grabber: object.state */
enum
{
	GOON_CLOSE_GRABBER_START = 0,
};

/* goon_striker: object.state */
enum
{
	GOON_STRIKER_START = 0,
};

/* goon_from_timed_list: object.state */
enum
{
	GOON_START = 0,
};

/* goon_descent: object.state */
enum
{
	GOON_DESCENT_SET_UP = 0,
	GOON_DESCENT_STEP = 1,
};

/* goon_rush_in: object.state */
enum
{
	GOON_RUSH_IN_SET_UP = 0,
	GOON_RUSH_IN_STEP = 1,
};

/* goon_from_back: object.state */
enum
{
	GOON_FROM_BACK_SET_UP = 0,
	GOON_FROM_BACK_STEP = 1,
};

/* hat_goon_step_out: object.state */
enum
{
	HAT_GOON_STEP_OUT_SET_UP = 0,
	GOON_STEP_OUT_STEP = 1,
};

/* bomb_goon_throw: object.action_step */
enum
{
	BOMB_GOON_THROW_START = 0,
	BOMB_GOON_THROW_RELEASE = 1,
	BOMB_GOON_THROW_ARMED_GOON_ACTION_END = 2,
};

/* shovel_goon_close_strike: object.action_step */
enum
{
	SHOVEL_GOON_WAIT_FOR_TARGET = 0,
	SHOVEL_GOON_CLOSE_SWING = 1,
	SHOVEL_GOON_CLOSE_HIT = 2,
	ARMED_GOON_STRIKE_RECOVER = 3,
	ARMED_GOON_ACTION_END = 4,
};

/* goon_jump_in: object.state */
enum
{
	GOON_JUMP_IN_SET_UP = 0,
	GOON_JUMP_IN_STEP = 1,
};

/* goon_from_below: object.state */
enum
{
	GOON_FROM_BELOW_SET_UP = 0,
	GOON_FROM_BELOW_STEP = 1,
};

/* goon_striker_jump_in: object.state */
enum
{
	GOON_STRIKER_JUMP_IN_SET_UP = 0,
};

/* goon_walk_up: object.state */
enum
{
	GOON_STEP_OUT_SET_UP = 0,
	GOON_WALK_UP_STEP = 1,
};

/* goon_grab: object.action_step */
enum
{
	GOON_GRAB_APPROACH = 0,
	GOON_GRAB_TRY = 1,
	GOON_GRAB_HOLD = 2,
	GOON_GRAB_SQUEEZE = 3,
};

/* goon_walk_in: object.state */
enum
{
	GOON_WALK_IN_SET_UP = 0,
	GOON_WALK_IN_STEP = 1,
};

/* goon_balloon: object.state */
enum
{
	GOON_BALLOON_SET_UP = 0,
	GOON_BALLOON_CARRIED = 1,
	GOON_BALLOON_LET_GO = 2,
	GOON_BALLOON_RISE = 3,
};

/* goon_run_in: object.state */
enum
{
	GOON_RUN_IN_SET_UP = 0,
	GOON_RUN_IN_STEP = 1,
};

/* hat_goon_jump_in: object.state */
enum
{
	HAT_GOON_JUMP_IN_SET_UP = 0,
	HAT_GOON_JUMP_IN_STEP = 1,
};

/* hat_goon_waiting: object.state */
enum
{
	HAT_GOON_WAITING_SET_UP = 0,
	HAT_GOON_WAITING_STEP = 1,
};

/* goon_delayed: object.state */
enum
{
	GOON_DELAYED_SET_UP = 0,
	GOON_DELAYED_STEP = 1,
};

/* goon_drop: object.state */
enum
{
	GOON_DROP_SET_UP = 0,
	GOON_DROP_STEP = 1,
};

/* goon_keep_distance: object.action_step */
enum
{
	GOON_KEEP_DISTANCE_START = 0,
	GOON_KEEP_DISTANCE_CHECK = 1,
	GOON_KEEP_DISTANCE_CLOSING = 2,
	GOON_KEEP_DISTANCE_BACKING = 3,
};

/* cemetery_umbrella_goon: object.state */
enum
{
	CEMETERY_UMBRELLA_GOON_SET_UP = 0,
	CEMETERY_UMBRELLA_GOON_FLOAT_DOWN = 1,
};

/* goon_keeps_away: object.state */
enum
{
	GOON_KEEPS_AWAY_START = 0,
};

/* umbrella_goon_float_down: object.state */
enum
{
	UMBRELLA_GOON_FLOAT_DOWN_SET_UP = 0,
	UMBRELLA_GOON_FLOAT_DOWN_STEP = 1,
};

/* hat_goon_run_across: object.state */
enum
{
	HAT_GOON_RUN_ACROSS_SET_UP = 0,
	HAT_GOON_RUN_ACROSS_STEP = 1,
};

/* shovel_goon_step_out: object.state */
enum
{
	SHOVEL_GOON_STEP_OUT_SET_UP = 0,
	SHOVEL_GOON_STEP_OUT_STEP = 1,
};

/* goon_striker_rush_in: object.state */
enum
{
	GOON_STRIKER_RUSH_IN_SET_UP = 0,
};

/* hat_goon: object.state */
enum
{
	HAT_GOON_START = 0,
};

/* umbrella_goon: object.state */
enum
{
	UMBRELLA_GOON_START = 0,
};

/* shovel_goon: object.state */
enum
{
	SHOVEL_GOON_START = 0,
};

/* hat_goon_brawler: object.state */
enum
{
	HAT_GOON_BRAWLER_START = 0,
};

/* hat_goon_throw_hat: object.action_step */
enum
{
	HAT_GOON_THROW_START = 0,
	HAT_GOON_THROW_RELEASE = 1,
	HAT_GOON_THROW_WAIT = 2,
	HAT_GOON_THROW_END = 3,
};

/* umbrella_goon_strike: object.action_step */
enum
{
	UMBRELLA_GOON_SWING = 0,
	UMBRELLA_GOON_HIT = 1,
	UMBRELLA_GOON_STRIKE_ARMED_GOON_STRIKE_RECOVER = 2,
	UMBRELLA_GOON_STRIKE_ARMED_GOON_ACTION_END = 3,
};

/* umbrella_goon_charge: object.action_step */
enum
{
	UMBRELLA_GOON_CHARGE_START = 0,
	UMBRELLA_GOON_CHARGE_HIT = 1,
	GOON_RUN_THROUGH_END = 2,
};

/* umbrella_goon_long_strike: object.action_step */
enum
{
	UMBRELLA_GOON_LONG_SWING = 0,
	UMBRELLA_GOON_LONG_HIT = 1,
	UMBRELLA_GOON_LONG_RECOVER = 2,
	UMBRELLA_GOON_LONG_END = 3,
};

/* shovel_goon_strike: object.action_step */
enum
{
	SHOVEL_GOON_SWING = 1,
	SHOVEL_GOON_HIT = 2,
};

/* shovel_goon_far_strike: object.action_step */
enum
{
	SHOVEL_GOON_FAR_WAIT = 0,
	SHOVEL_GOON_FAR_SWING = 1,
	SHOVEL_GOON_FAR_HIT = 2,
};

/* goon_from_side: object.state */
enum
{
	GOON_FROM_SIDE_SET_UP = 0,
	GOON_FROM_SIDE_STEP = 1,
};

/* shovel_goon_rush_in: object.state */
enum
{
	SHOVEL_GOON_RUSH_IN_SET_UP = 0,
	SHOVEL_GOON_RUSH_IN_STEP = 1,
};

/* umbrella_goon_rush_in: object.state */
enum
{
	UMBRELLA_GOON_RUSH_IN_SET_UP = 0,
};

/* goon_striker_from_side: object.state */
enum
{
	GOON_STRIKER_FROM_SIDE_SET_UP = 0,
};

/* goon_back_off: object.action_step */
enum
{
	GOON_BACK_OFF_START = 0,
	GOON_BACK_OFF_WALK = 1,
};

/* goon_strike_and_run: object.action_step */
enum
{
	GOON_STRIKE_AND_RUN_SWING = 0,
	GOON_STRIKE_AND_RUN_HIT = 1,
};

/* umbrella_goon_quick_strike: object.action_step */
enum
{
	UMBRELLA_GOON_QUICK_SWING = 0,
	UMBRELLA_GOON_QUICK_HIT = 1,
	UMBRELLA_GOON_QUICK_STRIKE_ARMED_GOON_STRIKE_RECOVER = 2,
	UMBRELLA_GOON_QUICK_STRIKE_ARMED_GOON_ACTION_END = 3,
};

/* goon_dash_strike: object.action_step */
enum
{
	GOON_DASH_START = 0,
	GOON_DASH_UNTIL_CLOSE = 1,
	GOON_DASH_STRIKE_HIT = 2,
};

/* goon_approach_strike: object.action_step */
enum
{
	GOON_APPROACH_UNTIL_CLOSE = 1,
	GOON_APPROACH_STRIKE_HIT = 2,
	GOON_APPROACH_STRIKE_RECOVER = 3,
	GOON_APPROACH_STRIKE_RECOVER_2 = 4,
	GOON_APPROACH_STRIKE_ACTION_END = 5,
};

/* goon_descent_step: object.action_step */
enum
{
	GOON_DESCENT_FLOAT = 0,
	GOON_DESCENT_LAND = 1,
};

/* hat_goon_run_across_step: object.action_step */
enum
{
	HAT_GOON_RUN_ACROSS_POSE = 0,
	HAT_GOON_RUN_ACROSS_WAIT = 1,
	HAT_GOON_RUN_ACROSS_RUN = 2,
	HAT_GOON_RUN_ACROSS_RUNNING = 3,
};

/* shovel_goon_rush_in_step: object.action_step */
enum
{
	SHOVEL_GOON_RUSH_IN_START = 0,
	SHOVEL_GOON_RUSH_IN_SWING = 1,
};

/* goon_rush_in_step: object.action_step */
enum
{
	GOON_RUSH_IN_START = 0,
	GOON_RUSH_IN_RUN = 1,
};

/* goon_from_back_step: object.action_step */
enum
{
	GOON_FROM_BACK_PLACE = 0,
	GOON_FROM_BACK_REACH_FLOOR = 1,
	GOON_FROM_BACK_WAIT = 2,
};

/* hat_goon_waiting_step: object.action_step */
enum
{
	HAT_GOON_WAITING_SHOW = 0,
	HAT_GOON_WAITING_FOR_SCROLL = 1,
	HAT_GOON_WAITING_STEP_FORWARD = 2,
	HAT_GOON_WAITING_GOON_REACH_FLOOR_LEVEL = 3,
	HAT_GOON_WAITING_GOON_ENTRANCE_END = 4,
};

/* goon_walk_in_step: object.action_step */
enum
{
	GOON_WALK_IN_WAIT_FOR_SCROLL = 0,
	GOON_WALK_IN_GO = 1,
	GOON_REACH_FLOOR_LEVEL = 2,
	GOON_ENTRANCE_END = 3,
};

/* goon_delayed_step: object.action_step */
enum
{
	GOON_DELAYED_START = 0,
	GOON_DELAYED_REACH_FLOOR_LEVEL = 1,
	GOON_DELAYED_ENTRANCE_END = 2,
};

/* shovel_goon_step_out_step: object.action_step */
enum
{
	SHOVEL_GOON_STEP_OUT_SHOW = 0,
	SHOVEL_GOON_STEP_OUT_WALK = 1,
	SHOVEL_GOON_STEP_OUT_PAUSE = 3,
	SHOVEL_GOON_STEP_OUT_ARM = 4,
};

/* goon_step_out_step: object.action_step */
enum
{
	GOON_STEP_OUT_CHECK = 0,
	GOON_STEP_OUT_POSE = 1,
	GOON_STEP_OUT_POSE_END = 2,
	GOON_STEP_OUT_WALK_UP_START = 3,
	GOON_STEP_OUT_REACH_FLOOR_LEVEL = 4,
	GOON_STEP_OUT_ENTRANCE_END = 5,
};

/* goon_walk_up_step: object.action_step */
enum
{
	GOON_WALK_UP_SHOW = 0,
	GOON_WALK_UP_START = 1,
	GOON_WALK_UP_REACH_FLOOR = 2,
};

/* goon_from_side_step: object.action_step */
enum
{
	GOON_FROM_SIDE_WALK = 0,
	GOON_REACH_FLOOR = 1,
	GOON_WAIT_ON_FLOOR = 2,
};

/* goon_run_in_step: object.action_step */
enum
{
	GOON_RUN_IN_GO = 0,
};

/* hat_goon_jump_in_step: object.action_step */
enum
{
	GOON_WAIT_FOR_SCROLL = 0,
	HAT_GOON_JUMP_IN_SHOW = 1,
	HAT_GOON_JUMP_IN_LEAP = 2,
	HAT_GOON_JUMP_IN_FLY = 3,
	HAT_GOON_JUMP_IN_GOON_STOP_AND_FALL = 4,
	HAT_GOON_JUMP_IN_GOON_FALL_TO_FLOOR = 5,
};

/* goon_drop_step: object.action_step */
enum
{
	GOON_DROP_SHOW = 1,
	GOON_DROP_STOP_AND_FALL = 2,
	GOON_DROP_FALL_TO_FLOOR = 3,
};

/* umbrella_goon_float_down_step: object.action_step */
enum
{
	UMBRELLA_GOON_FLOAT_DOWN_FACE = 0,
	UMBRELLA_GOON_FLOAT_DOWN_FALL = 1,
	UMBRELLA_GOON_FLOAT_DOWN_LAND = 2,
};

/* goon_bomb_broken: object.action_step */
enum
{
	GOON_BOMB_BREAK = 0,
	GOON_BOMB_BREAK_END = 1,
};

/* goon_bomb_run_in_step: object.action_step */
enum
{
	GOON_BOMB_RUN_IN_STOP = 0,
	GOON_BOMB_RUN_IN_THROW = 1,
	GOON_BOMB_RUN_IN_END = 2,
};

/* goon_jump_in_step: object.action_step */
enum
{
	GOON_JUMP_IN_LEAP = 0,
	GOON_JUMP_IN_LAND = 1,
};

/* goon_from_below_step: object.action_step */
enum
{
	GOON_FROM_BELOW_LEAP = 0,
	GOON_FROM_BELOW_LAND = 1,
};

/* fat_goon_grabber_update: object.state */
enum
{
	FAT_GOON_GRABBER_START = 0,
};

/* mallet_goon_update: object.state */
enum
{
	MALLET_GOON_START = 0,
};

/* police_car_update: object.state */
enum
{
	POLICE_CAR_START = 0,
	POLICE_CAR_DRIVE_IN = 1,
	POLICE_CAR_STOPPED = 2,
	POLICE_CAR_WAIT = 3,
	POLICE_CAR_LEAVE = 4,
	POLICE_CAR_DRIVING_OFF = 5,
	POLICE_CAR_HIT_STEPS = 254,
	POLICE_CAR_HIT_STEPS_2 = 255,
};

/* fat_goon_walk_up_strike_update: object.action_step */
enum
{
	FAT_GOON_WALK_UP = 0,
	FAT_GOON_WALK_UP_TO_TARGET = 1,
	FAT_GOON_WALK_UP_SWING = 2,
	FAT_GOON_WALK_UP_HIT = 3,
	FAT_GOON_WALK_UP_STRIKE_RECOVER = 4,
	FAT_GOON_WALK_UP_STRIKE_END = 5,
};

/* fat_goon_body_slam_update: object.action_step */
enum
{
	FAT_GOON_BODY_SLAM_WIND_UP = 0,
	FAT_GOON_BODY_SLAM_JUMP = 1,
	FAT_GOON_BODY_SLAM_FALL = 2,
	FAT_GOON_BODY_SLAM_BOUNCE = 3,
	FAT_GOON_BODY_SLAM_END = 4,
};

/* fat_goon_strike_update: object.action_step */
enum
{
	FAT_GOON_STRIKE_WIND_UP = 0,
	FAT_GOON_STRIKE_SWING = 1,
	FAT_GOON_STRIKE_HIT = 2,
	FAT_GOON_STRIKE_RECOVER = 3,
	FAT_GOON_STRIKE_END = 4,
};

/* fat_goon_reach_strike_update: object.action_step */
enum
{
	FAT_GOON_REACH_STRIKE_SWING = 1,
	FAT_GOON_REACH_STRIKE_HIT = 2,
};

/* fat_goon_thrower_update: object.state */
enum
{
	FAT_GOON_THROWER_START = 0,
	FAT_GOON_THROWER_STEPS = 1,
};

/* fat_goon_descent_update: object.state */
enum
{
	FAT_GOON_DESCENT_START = 0,
	FAT_GOON_DESCENT_STEPS = 1,
};

/* descent_balloon_update: object.state */
enum
{
	DESCENT_BALLOON_START = 0,
	DESCENT_BALLOON_WAIT = 1,
	DESCENT_BALLOON_RELEASE = 2,
	DESCENT_BALLOON_FLY_AWAY = 3,
};

/* fat_goon_walk_in_update: object.state */
enum
{
	FAT_GOON_WALK_IN_START = 0,
	FAT_GOON_WALK_IN_STEPS = 1,
};

/* fat_goon_delayed_update: object.state */
enum
{
	FAT_GOON_DELAYED_START = 0,
	FAT_GOON_DELAYED_STEPS = 1,
};

/* fat_goon_from_back_update: object.state */
enum
{
	FAT_GOON_FROM_BACK_START = 0,
	FAT_GOON_FROM_BACK_STEPS = 1,
};

/* fat_goon_bump_update: object.action_step */
enum
{
	FAT_GOON_BUMP_WIND_UP = 0,
	FAT_GOON_BUMP_MOVE = 1,
	FAT_GOON_BUMP_STOP = 2,
	FAT_GOON_BUMP_END = 3,
};

/* fat_goon_heavy_strike_update: object.action_step */
enum
{
	FAT_GOON_HEAVY_STRIKE_SWING = 0,
	FAT_GOON_HEAVY_STRIKE_HIT = 1,
	FAT_GOON_HEAVY_STRIKE_RECOVER = 2,
	FAT_GOON_HEAVY_STRIKE_END = 3,
};

/* fat_goon_entrance_update: object.state */
enum
{
	FAT_GOON_ENTRANCE_START = 0,
	FAT_GOON_ENTRANCE_STEPS = 1,
};

/* fat_goon_drop_update: object.state */
enum
{
	FAT_GOON_DROP_START = 0,
	FAT_GOON_DROP_ROUTE_UPDATE = 1,
};

/* prop_update: object.state */
enum
{
	PROP_START = 0,
	PROP_LEAVE = 1,
};

/* caged_gorilla_leaper_update: object.state */
enum
{
	CAGED_GORILLA_LEAPER_START = 0,
	CAGED_GORILLA_LEAPER_JUMP = 1,
	CAGED_GORILLA_LEAPER_FALL = 2,
	CAGED_GORILLA_LEAPER_CRASH = 3,
	CAGED_GORILLA_LEAPER_WAIT = 4,
	CAGED_GORILLA_LEAPER_VANISH = 5,
	CAGED_GORILLA_LEAPER_IDLE = 6,
};

/* krustyland_door_update: object.state */
enum
{
	KRUSTYLAND_DOOR_START = 0,
	KRUSTYLAND_DOOR_WAIT_CAMERA = 1,
	KRUSTYLAND_DOOR_OPEN = 2,
	KRUSTYLAND_DOOR_OPENED = 3,
	KRUSTYLAND_DOOR_CLOSE = 4,
	KRUSTYLAND_DOOR_CLOSED = 5,
};

/* fat_goon_entrance_to_floor_update: object.state */
enum
{
	FAT_GOON_ENTRANCE_TO_FLOOR_STEPS = 1,
};

/* drink_vendor_update: object.state */
enum
{
	DRINK_VENDOR_START = 0,
	DRINK_VENDOR_WAIT_HIT = 1,
	DRINK_VENDOR_LET_OUT = 2,
	DRINK_VENDOR_WAIT_CHILD = 3,
	DRINK_VENDOR_REST = 4,
	DRINK_VENDOR_DONE = 5,
};

/* burger_eater_update: object.state */
enum
{
	BURGER_EATER_START = 0,
	BURGER_EATER_WAIT = 1,
	BURGER_EATER_DROP_FOOD = 2,
	BURGER_EATER_DONE = 3,
};

/* fat_goon_waiting_update: object.state */
enum
{
	FAT_GOON_WAITING_START = 0,
	FAT_GOON_WAITING = 1,
};

/* fat_goon_grab_update: object.action_step */
enum
{
	FAT_GOON_GRAB_APPROACH = 0,
	FAT_GOON_GRAB = 1,
	FAT_GOON_SQUEEZE = 2,
	FAT_GOON_SQUEEZE_AGAIN = 3,
};

/* fat_goon_puncher_update: object.state */
enum
{
	FAT_GOON_PUNCHER_START = 0,
};

/* fat_goon_update: object.state */
enum
{
	FAT_GOON_START = 0,
};

/* fat_goon_jump_in_update: object.state */
enum
{
	FAT_GOON_JUMP_IN_START = 0,
	FAT_GOON_JUMP_IN_STEPS = 1,
};

/* fat_goon_from_below_update: object.state */
enum
{
	FAT_GOON_FROM_BELOW_START = 0,
	FAT_GOON_FROM_BELOW_STEPS = 1,
};

/* scroll_lock_update: object.state */
enum
{
	SCROLL_LOCK_START = 0,
	SCROLL_LOCK = 1,
};

/* enemy_waves_update: object.state */
enum
{
	ENEMY_WAVES_START = 0,
	ENEMY_WAVES_SPAWN = 1,
	ENEMY_WAVES_NEXT = 2,
	ENEMY_WAVES_END = 3,
};

/* cleared_wave_update: object.state */
enum
{
	CLEARED_WAVE_START = 0,
	CLEARED_WAVE_WAIT = 1,
};

/* cemetery_piece_update: object.state */
enum
{
	CEMETERY_PIECE_START = 0,
	CEMETERY_PIECE_BOB = 1,
};

/* poster_update: object.state */
enum
{
	POSTER_START = 0,
	POSTER_IDLE = 1,
};

/* poster_pair_update: object.state */
enum
{
	POSTER_PAIR_START = 0,
	POSTER_PAIR_LEAVE = 1,
};

/* bleeding_gums_murphy_update: object.state */
enum
{
	BLEEDING_GUMS_MURPHY_START = 0,
	BLEEDING_GUMS_MURPHY_WAIT_HIT = 1,
	BLEEDING_GUMS_MURPHY_HIT_END = 2,
	BLEEDING_GUMS_MURPHY_REST = 3,
	BLEEDING_GUMS_MURPHY_DONE = 4,
};

/* dream_ball_fling_update: object.state */
enum
{
	DREAM_BALL_FLING_START = 0,
	DREAM_BALL_FLING_SHRINK = 1,
};

/* floor_blocker_update: object.state */
enum
{
	FLOOR_BLOCKER_START = 0,
	FLOOR_BLOCKER_STEPS = 1,
	FLOOR_BLOCKER_WAIT = 2,
};

/* goon_hat_update: object.state */
enum
{
	GOON_HAT_THROW_START = 0,
	GOON_HAT_TURN_BACK = 1,
	GOON_HAT_RETURN = 2,
	GOON_HAT_DONE = 3,
};

/* fat_goon_jumper_update: object.state */
enum
{
	FAT_GOON_JUMPER_START = 0,
};

/* fat_goon_back_off_update: object.action_step */
enum
{
	FAT_GOON_BACK_OFF = 0,
	FAT_GOON_BACK_OFF_END = 1,
};

/* moe_spawner_update: object.state */
enum
{
	MOE_SPAWNER_START = 0,
	MOE_SPAWNER_PUT_IN_OBJECT = 1,
	MOE_SPAWNER_WAIT = 2,
};

/* fat_goon_drop_route_update: object.action_step */
enum
{
	FAT_GOON_DROP_FALL = 0,
	FAT_GOON_DROP_TAKE_ROUTE = 1,
	FAT_GOON_DROP_WALK_UP_LEFT = 2,
	FAT_GOON_DROP_WALK_TO_FLOOR = 3,
	FAT_GOON_DROP_WALK_RIGHT = 4,
	FAT_GOON_DROP_STOP = 5,
	FAT_GOON_DROP_FALL_AGAIN = 6,
	FAT_GOON_DROP_WALK_UP = 7,
	FAT_GOON_DROP_WALK_TO_FLOOR_2 = 8,
};

/* fat_goon_entrance_to_floor_steps: object.action_step */
enum
{
	FAT_GOON_ENTRANCE_SHOW = 0,
	FAT_GOON_ENTRANCE_TO_FLOOR_WALK_OUT = 1,
	FAT_GOON_REACH_ANY_FLOOR = 2,
	FAT_GOON_ENTRANCE_TO_FLOOR_END = 3,
};

/* fat_goon_entrance_steps: object.action_step */
enum
{
	FAT_GOON_ENTRANCE_APPEAR = 0,
	FAT_GOON_ENTRANCE_POSE = 1,
	FAT_GOON_ENTRANCE_POSE_END = 2,
	FAT_GOON_ENTRANCE_WALK_OUT = 3,
	FAT_GOON_ENTRANCE_REACH_GROUND = 4,
	FAT_GOON_ENTRANCE_END = 5,
};

/* fat_goon_walk_in_steps: object.action_step */
enum
{
	FAT_GOON_WALK_IN_GO = 0,
	FAT_GOON_WALK_IN_END = 1,
};

/* fat_goon_from_back_steps: object.action_step */
enum
{
	FAT_GOON_FROM_BACK_PLACE = 0,
	FAT_GOON_FROM_BACK_WALK = 1,
	FAT_GOON_FROM_BACK_WAIT = 2,
};

/* fat_goon_thrower_steps: object.action_step */
enum
{
	FAT_GOON_THROWER_PICK_UP = 0,
	FAT_GOON_THROWER_CARRY = 1,
	FAT_GOON_THROWER_THROW = 2,
	FAT_GOON_THROWER_END = 3,
};

/* fat_goon_delayed_steps: object.action_step */
enum
{
	FAT_GOON_DELAYED_APPEAR = 0,
	FAT_GOON_DELAYED_REACH_GROUND = 1,
	FAT_GOON_DELAYED_ENTRANCE_END = 2,
};

/* fat_goon_descent_steps: object.action_step */
enum
{
	FAT_GOON_DESCENT_FALL = 0,
	FAT_GOON_DESCENT_LAND = 1,
};

/* fat_goon_jump_in_steps: object.action_step */
enum
{
	FAT_GOON_JUMP_IN_JUMP = 0,
	FAT_GOON_JUMP_IN_LAND = 1,
};

/* fat_goon_from_below_steps: object.action_step */
enum
{
	FAT_GOON_FROM_BELOW_RISE = 0,
	FAT_GOON_FROM_BELOW_LAND = 1,
};

/* floor_blocker_steps: object.floor_blocker.part */
enum
{
	FLOOR_BLOCKER_FIRST_PART = 0,
	FLOOR_BLOCKER_SECOND_PART = 1,
	FLOOR_BLOCKER_LAST_PART = 2,
	FLOOR_BLOCKER_PART_WAIT = 3,
};

/* goon_hat_burst_steps: object.action_step */
enum
{
	GOON_HAT_BURST = 0,
	GOON_HAT_BURST_END = 1,
};

/* police_car_hit_steps: object.action_step */
enum
{
	POLICE_CAR_HIT = 0,
	POLICE_CAR_DRIVE_OFF = 1,
	POLICE_CAR_HIT_WAIT = 2,
};

/* solid_scenery_update: object.state */
enum
{
	SOLID_SCENERY_START = 0,
	SOLID_SCENERY_IDLE = 1,
};

/* police_car_door_update: object.state */
enum
{
	POLICE_CAR_DOOR_START = 0,
	POLICE_CAR_DOOR_WAIT_CAR = 1,
	POLICE_CAR_DOOR_OPEN = 2,
	POLICE_CAR_DOOR_VANISH = 3,
	POLICE_CAR_DOOR_IDLE = 4,
};

/* carried_obstacle_update: object.state */
enum
{
	CARRIED_OBSTACLE_START = 0,
	CARRIED_OBSTACLE_HELD = 1,
	CARRIED_OBSTACLE_THROWN = 2,
	CARRIED_OBSTACLE_FLY = 3,
	CARRIED_OBSTACLE_BOUNCE = 4,
	CARRIED_OBSTACLE_LAND = 5,
	CARRIED_OBSTACLE_SLIDE = 6,
	CARRIED_OBSTACLE_BREAK_STEPS = 7,
	CARRIED_OBSTACLE_DROP_STEPS = 8,
};

/* charging_scenery_update: object.state */
enum
{
	CHARGING_SCENERY_START = 0,
	CHARGING_SCENERY_WAIT_SHAPE = 1,
	CHARGING_SCENERY_WAIT_TARGET = 2,
	CHARGING_SCENERY_CHARGE = 3,
};

/* charging_scenery_update: object.charging_scenery.part */
enum
{
	CHARGING_SCENERY_FIRST_PART = 0,
	CHARGING_SCENERY_SECOND_PART = 1,
	CHARGING_SCENERY_LAST_PART = 2,
	CHARGING_SCENERY_PART_WAIT = 3,
};

/* scenery_debris_update: object.state */
enum
{
	SCENERY_DEBRIS_START = 0,
	SCENERY_DEBRIS_BOUNCE = 1,
	SCENERY_DEBRIS_LAND = 2,
	SCENERY_DEBRIS_IDLE = 3,
};

/* obstacle_update: object.state */
enum
{
	OBSTACLE_START = 0,
	OBSTACLE_SETTLE = 1,
	OBSTACLE_LIE = 2,
	OBSTACLE_PICK_UP = 3,
	OBSTACLE_THROW = 4,
	OBSTACLE_FLY = 5,
	OBSTACLE_REBOUND = 6,
	OBSTACLE_REBOUND_RISE = 7,
	OBSTACLE_REBOUND_FALL = 8,
};

/* throwable_update: object.state */
enum
{
	THROWABLE_START = 0,
	THROWABLE_LIE = 1,
	THROWABLE_LIE_2 = 2,
	THROWABLE_PICK_UP = 3,
	THROWABLE_THROW = 4,
	THROWABLE_HURT_ENEMIES = 5,
	THROWABLE_REBOUND = 6,
	THROWABLE_FALL = 7,
};

/* platform_scenery_update: object.state */
enum
{
	PLATFORM_SCENERY_START = 0,
	PLATFORM_SCENERY_IDLE = 1,
	PLATFORM_SCENERY_REACT = 2,
	PLATFORM_SCENERY_CLEAR_FLOOR = 3,
	PLATFORM_SCENERY_LAUNCH = 4,
	PLATFORM_SCENERY_CRASH = 5,
	PLATFORM_SCENERY_CRASH_WAIT = 6,
	PLATFORM_SCENERY_VANISH = 7,
};

/* platform_scenery_update: object.platform_scenery.part */
enum
{
	PLATFORM_SCENERY_SECOND_PART = 0,
	PLATFORM_SCENERY_THIRD_PART = 1,
	PLATFORM_SCENERY_FOURTH_PART = 2,
	PLATFORM_SCENERY_LAST_PART = 3,
	PLATFORM_SCENERY_PART_WAIT = 4,
	PLATFORM_SCENERY_FIRST_PART = 255,
};

/* shaken_bit_update: object.state */
enum
{
	SHAKEN_BIT_START = 0,
	SHAKEN_BIT_FALL = 1,
};

/* shaking_scenery_update: object.state */
enum
{
	SHAKING_SCENERY_START = 0,
	SHAKING_SCENERY_IDLE = 1,
	SHAKING_SCENERY_HIT_FROM_ABOVE_STEPS = 253,
};

/* heavy_obstacle_update: object.state */
enum
{
	HEAVY_OBSTACLE_START = 0,
	HEAVY_OBSTACLE_IDLE = 1,
	HEAVY_OBSTACLE_HIT_STEPS = 2,
	HEAVY_OBSTACLE_HIT_STEPS_2 = 3,
};

/* woman_in_apron_update: object.state */
enum
{
	WOMAN_IN_APRON_START = 0,
	WOMAN_IN_APRON_STOP = 1,
	WOMAN_IN_APRON_WANDER = 2,
	WOMAN_IN_APRON_RUN_TO_DEVICE = 3,
	WOMAN_IN_APRON_REACH_DEVICE = 4,
	WOMAN_IN_APRON_BEHIND_DEVICE = 5,
	WOMAN_IN_APRON_COME_BACK = 6,
	WOMAN_IN_APRON_BACK = 7,
};

/* rabbit_update: object.state */
enum
{
	RABBIT_START = 0,
	RABBIT_STAND = 1,
	RABBIT_WAIT = 253,
};

/* woman_in_apron_device_update: object.state */
enum
{
	WOMAN_IN_APRON_DEVICE_START = 0,
	WOMAN_IN_APRON_DEVICE_WAIT_HIT = 1,
	WOMAN_IN_APRON_DEVICE_IDLE = 2,
	WOMAN_IN_APRON_DEVICE_STRIKE = 3,
	WOMAN_IN_APRON_DEVICE_STRIKE_END = 4,
	WOMAN_IN_APRON_DEVICE_RESET = 5,
	WOMAN_IN_APRON_DEVICE_RESET_END = 6,
	WOMAN_IN_APRON_DEVICE_REST = 7,
};

/* timed_throwable_update: object.state */
enum
{
	TIMED_THROWABLE_WAIT = 1,
	TIMED_THROWABLE_IDLE = 2,
	TIMED_THROWABLE_THROW = 4,
	TIMED_THROWABLE_FALL = 7,
	TIMED_THROWABLE_SMASH_END = 8,
};

/* cemetery_obstacle_update: object.state */
enum
{
	CEMETERY_OBSTACLE_START = 0,
	CEMETERY_OBSTACLE_RAISE_FLOOR = 1,
	CEMETERY_OBSTACLE_WAIT_BOSS = 2,
	CEMETERY_OBSTACLE_IDLE = 3,
};

/* bird_item_update: object.state */
enum
{
	BIRD_ITEM_START = 0,
	BIRD_ITEM_RISE = 1,
	BIRD_ITEM_FLUTTER = 2,
	BIRD_ITEM_LAND = 3,
};

/* rising_scenery_update: object.state */
enum
{
	RISING_SCENERY_START = 0,
	RISING_SCENERY_WAIT_CAMERA = 1,
	RISING_SCENERY_RISE = 2,
};

/* tossed_obstacle_update: object.state */
enum
{
	TOSSED_OBSTACLE_HELD = 1,
	TOSSED_OBSTACLE_TOSS = 2,
};

/* moes_street_scenery_dropper_update: object.state */
enum
{
	MOES_STREET_SCENERY_DROPPER_START = 0,
	MOES_STREET_SCENERY_DROPPER_WAIT = 1,
	MOES_STREET_SCENERY_DROPPER_COME_DOWN = 2,
	MOES_STREET_SCENERY_DROPPER_LAND = 3,
	MOES_STREET_SCENERY_DROPPER_IDLE = 4,
};

/* moes_street_scenery_riser_update: object.state */
enum
{
	MOES_STREET_SCENERY_RISER_START = 0,
	MOES_STREET_SCENERY_RISER_WAIT_BOSS = 1,
	MOES_STREET_SCENERY_RISER_RISE_SLOWLY = 2,
	MOES_STREET_SCENERY_RISER_RISE_FASTER = 3,
	MOES_STREET_SCENERY_RISER_STOP = 4,
	MOES_STREET_SCENERY_RISER_IDLE = 5,
};

/* running_animal_update: object.state */
enum
{
	RUNNING_ANIMAL_START = 0,
	RUNNING_ANIMAL_RUN = 1,
	RUNNING_ANIMAL_STOP = 2,
	RUNNING_ANIMAL_PICKED_UP = 3,
	RUNNING_ANIMAL_THROWN = 4,
	RUNNING_ANIMAL_HURT_ENEMIES = 5,
	RUNNING_ANIMAL_LAND = 6,
	RUNNING_ANIMAL_IDLE = 7,
	RUNNING_ANIMAL_HIT_STEPS = 254,
	RUNNING_ANIMAL_HIT_STEPS_2 = 255,
};

/* gorge_rock_update: object.state */
enum
{
	GORGE_ROCK_START = 0,
	GORGE_ROCK_WAIT_HIT = 1,
	GORGE_ROCK_BREAK_END = 2,
};

/* boulder_update: object.state */
enum
{
	BOULDER_START = 0,
	BOULDER_WAIT = 1,
	BOULDER_FALL = 2,
	BOULDER_BOUNCE = 3,
	BOULDER_FALL_IN_FRONT = 4,
};

/* bouncing_throwable_update: object.state */
enum
{
	BOUNCING_THROWABLE_START = 0,
	BOUNCING_THROWABLE_LIE = 1,
	BOUNCING_THROWABLE_LIE_2 = 2,
	BOUNCING_THROWABLE_PICK_UP = 3,
	BOUNCING_THROWABLE_THROW = 4,
	BOUNCING_THROWABLE_FLY = 5,
};

/* shaken_object_update: object.state */
enum
{
	SHAKEN_OBJECT_START = 0,
	SHAKEN_OBJECT_WAIT = 1,
	SHAKEN_OBJECT_FALL = 2,
	SHAKEN_OBJECT_LAND = 3,
};

/* dreamland_obstacle_update: object.state */
enum
{
	DREAMLAND_OBSTACLE_START = 0,
	DREAMLAND_OBSTACLE_DROP_STEPS = 1,
	DREAMLAND_OBSTACLE_IDLE = 2,
	DREAMLAND_OBSTACLE_PICK_UP = 3,
};

/* cemetery_obstacle_broken_steps: object.action_step */
enum
{
	CEMETERY_OBSTACLE_BREAK = 0,
	CEMETERY_OBSTACLE_VANISH = 1,
	CEMETERY_OBSTACLE_FOOD_FALL = 2,
};

/* heavy_obstacle_hit_steps: object.action */
enum
{
	OBSTACLE_SMASH = 0,
	OBSTACLE_SMASH_END = 1,
};

/* carried_obstacle_break_steps: object.action */
enum
{
	CARRIED_OBSTACLE_BREAK = 0,
	CARRIED_OBSTACLE_BREAK_END = 1,
};

/* carried_obstacle_drop_steps: object.action */
enum
{
	OBSTACLE_FALL_AND_BREAK = 0,
	CARRIED_OBSTACLE_DROP_OBSTACLE_BREAK = 1,
	CARRIED_OBSTACLE_DROP_OBSTACLE_BREAK_END = 2,
	THROWABLE_STOP_STEPS = 3,
	THROWABLE_STOP_STEPS_2 = 4,
};

/* throwable_stop_steps: object.action */
enum
{
	THROWABLE_STOP = 0,
	THROWABLE_STOP_END = 1,
};

/* platform_scenery_react_steps: object.action */
enum
{
	PLATFORM_SCENERY_REACT_IDLE = 0,
	PLATFORM_SCENERY_SETTLE = 1,
	PLATFORM_SCENERY_PRESS = 2,
};

/* obstacle_smashed_steps: object.action_step */
enum
{
	OBSTACLE_SMASHED = 0,
	OBSTACLE_SMASHED_END = 1,
};

/* obstacle_knocked_steps: object.action */
enum
{
	OBSTACLE_KNOCKED = 0,
	OBSTACLE_KNOCKED_FALL = 1,
};

/* shaking_scenery_shake_steps: object.action_step */
enum
{
	SHAKING_SCENERY_SHAKE = 0,
	SHAKING_SCENERY_SHAKE_SECOND = 1,
	SHAKING_SCENERY_SHAKE_THIRD = 2,
	SHAKING_SCENERY_SHAKE_FOURTH = 3,
	SHAKING_SCENERY_SHAKE_END = 4,
};

/* shaking_scenery_hit_from_above_steps: object.action */
enum
{
	SHAKING_SCENERY_DROP_BIT = 0,
	SHAKING_SCENERY_RECOVER = 1,
};

/* shaking_scenery_hit_steps: object.action */
enum
{
	SHAKING_SCENERY_DROP_FOOD = 0,
};

/* running_animal_hit_steps: object.action_step */
enum
{
	RUNNING_ANIMAL_KNOCKED = 0,
	RUNNING_ANIMAL_KNOCKED_AWAY = 1,
	RUNNING_ANIMAL_KNOCKED_BACK = 2,
	RUNNING_ANIMAL_GONE = 3,
};

/* dreamland_obstacle_drop_steps: object.action_step */
enum
{
	DREAMLAND_OBSTACLE_THROW_IN = 0,
	DREAMLAND_OBSTACLE_LAND = 1,
	DREAMLAND_OBSTACLE_SETTLE = 2,
};

/* rabbit_hit_steps: object.action_step */
enum
{
	RABBIT_HIT = 0,
	RABBIT_HIT_END = 1,
};

/* looping_scenery_update: object.state */
enum
{
	LOOPING_SCENERY_START = 0,
	LOOPING_SCENERY_WRAP = 1,
};

/* food_update: object.state */
enum
{
	FOOD_START = 0,
	FOOD_LIE = 1,
	FOOD_EATEN = 2,
	FOOD_EATEN_SHRINK = 3,
	FOOD_EATEN_VANISH = 4,
};

/* food_jump_out_update: object.state */
enum
{
	FOOD_JUMP_OUT_START = 0,
	FOOD_JUMP_OUT_BOUNCE = 1,
	FOOD_JUMP_OUT_EATEN_SHRINK = 3,
	FOOD_JUMP_OUT_EATEN_VANISH = 4,
	FOOD_JUMP_OUT_EXPIRE = 5,
	FOOD_JUMP_OUT_VANISH = 6,
};

/* fireman_goon_update: object.state */
enum
{
	FIREMAN_GOON_SETUP = 0,
	FIREMAN_GOON_ENTRANCE_STEPS = 1,
	ENEMY_HURT = 4,
};

/* fireman_goon_throw_update: object.action_step */
enum
{
	FIREMAN_GOON_THROW_WIND_UP = 0,
	FIREMAN_GOON_THROW = 1,
	FIREMAN_GOON_THROW_END = 2,
};

/* fireman_goon_missile_update: object.state */
enum
{
	FIREMAN_GOON_MISSILE_START = 0,
	FIREMAN_GOON_MISSILE_FLY = 1,
	FIREMAN_GOON_MISSILE_SPENT = 2,
	FIREMAN_GOON_MISSILE_END = 3,
};

/* one_eared_rabbit_update: object.state */
enum
{
	ONE_EARED_RABBIT_START = 0,
	ONE_EARED_RABBIT_ENTRANCE_STEPS = 1,
};

/* bystander_update: object.state */
enum
{
	BYSTANDER_START = 0,
	BYSTANDER_WAIT_CAR = 1,
	BYSTANDER_FLEE = 2,
	BYSTANDER_GONE = 3,
};

/* one_eared_rabbit_strike_update: object.action_step */
enum
{
	ONE_EARED_RABBIT_STRIKE_SWING = 0,
	ONE_EARED_RABBIT_STRIKE_HIT = 1,
	ONE_EARED_RABBIT_STRIKE_RECOVER = 2,
	ONE_EARED_RABBIT_STRIKE_END = 3,
};

/* clown_on_ball_update: object.state */
enum
{
	CLOWN_ON_BALL_START = 0,
	CLOWN_ON_BALL_POSE = 1,
};

/* clown_on_ball_strike_update: object.action_step */
enum
{
	CLOWN_ON_BALL_STRIKE_SWING = 0,
	CLOWN_ON_BALL_STRIKE = 1,
};

/* clown_ball_update: object.state */
enum
{
	CLOWN_BALL_START = 0,
	CLOWN_BALL_FALL = 1,
	CLOWN_BALL_FALL_2 = 2,
	CLOWN_BALL_VANISH = 3,
};

/* unused_homer_object_update: object.state */
enum
{
	UNUSED_HOMER_OBJECT_START = 0,
	UNUSED_HOMER_OBJECT_WAIT_NEAR = 1,
	UNUSED_HOMER_OBJECT_WAIT_HIT = 2,
	UNUSED_HOMER_OBJECT_RELEASE = 3,
	UNUSED_HOMER_OBJECT_REST = 4,
	UNUSED_HOMER_OBJECT_HOLD = 5,
};

/* clown_on_ball_jump_update: object.action_step */
enum
{
	CLOWN_ON_BALL_JUMP = 0,
	CLOWN_ON_BALL_JUMP_FALL = 1,
};

/* random_pose_figure_update: object.state */
enum
{
	RANDOM_POSE_FIGURE_START = 0,
	RANDOM_POSE_FIGURE_POSE = 1,
};

/* teacup_goon_update: object.state */
enum
{
	TEACUP_GOON_START = 0,
	TEACUP_GOON_WAIT_RIDE = 1,
	TEACUP_GOON_SHOWN_ON_RIDE = 2,
	TEACUP_GOON_RIDING = 3,
	TEACUP_GOON_LEAP_OFF = 4,
	TEACUP_GOON_LEAP_LAND = 5,
	TEACUP_GOON_READY = 6,
	TEACUP_GOON_READY_WAIT = 7,
	TEACUP_GOON_FIGHT_STEPS = 8,
	TEACUP_GOON_HOP_LAND = 9,
	TEACUP_GOON_HOP_WAIT = 10,
};

/* teacup_goon_ride_update: object.state */
enum
{
	TEACUP_GOON_RIDE_START = 0,
	TEACUP_GOON_RIDE_PUT_IN_ARMS = 1,
	TEACUP_GOON_RIDE_WAIT_SIGNAL = 2,
	TEACUP_GOON_RIDE_WAIT = 3,
	TEACUP_GOON_RIDE_WAIT_ENEMIES = 4,
	TEACUP_GOON_RIDE_END = 5,
};

/* teacup_goon_ride_arm_update: object.state */
enum
{
	TEACUP_GOON_RIDE_ARM_START = 0,
	TEACUP_GOON_RIDE_ARM_WAIT_START = 1,
	TEACUP_GOON_RIDE_ARM_TURN = 2,
	TEACUP_GOON_RIDE_ARM_TURN_FOR_TIME = 3,
	TEACUP_GOON_RIDE_ARM_TURN_UNTIL_EMPTY = 4,
};

/* clown_on_ball_charge_update: object.action_step */
enum
{
	CLOWN_ON_BALL_CHARGE_WIND_UP = 0,
	CLOWN_ON_BALL_CHARGE = 1,
	CLOWN_ON_BALL_CHARGE_TURN = 2,
	CLOWN_ON_BALL_CHARGE_END = 3,
};

/* clown_on_ball_pause_update: object.action_step */
enum
{
	CLOWN_ON_BALL_PAUSE = 0,
	CLOWN_ON_BALL_PAUSE_END = 1,
};

/* teacup_goon_piece_update: object.state */
enum
{
	TEACUP_GOON_PIECE_START = 0,
	TEACUP_GOON_PIECE_FALL = 1,
	TEACUP_GOON_PIECE_BLINK = 2,
};

/* bluebird_update: object.state */
enum
{
	BLUEBIRD_START = 0,
	BLUEBIRD_ENTER = 1,
	BLUEBIRD_LAND = 2,
	BLUEBIRD_SIT = 3,
	BLUEBIRD_SIT_FOR_TIME = 4,
	BLUEBIRD_JUMP = 5,
	BLUEBIRD_RUN_OFF = 6,
	BLUEBIRD_SPEED_UP = 7,
	BLUEBIRD_WAIT_LAUNCH = 8,
	BLUEBIRD_LAUNCH_FLY = 9,
	BLUEBIRD_SIT_ON_SCENERY = 10,
};

/* buzzing_chaser_update: object.state */
enum
{
	BUZZING_CHASER_START = 0,
	BUZZING_CHASER_RISE = 1,
	BUZZING_CHASER_SPIRAL_END = 2,
	BUZZING_CHASER_CHASE = 3,
	BUZZING_CHASER_FLY_OFF = 4,
	BUZZING_CHASER_IDLE = 5,
};

/* dropped_food_update: object.state */
enum
{
	DROPPED_FOOD_START = 0,
	DROPPED_FOOD_EATEN = 1,
	DROPPED_FOOD_EATEN_SHRINK = 2,
	DROPPED_FOOD_EATEN_VANISH = 3,
};

/* girl_with_food_update: object.state */
enum
{
	GIRL_WITH_FOOD_START = 0,
	GIRL_WITH_FOOD_WALK_IN = 1,
	GIRL_WITH_FOOD_DROP_FOOD = 2,
	GIRL_WITH_FOOD_AFTER_DROP = 3,
	GIRL_WITH_FOOD_WALKING = 4,
	GIRL_WITH_FOOD_TURN = 5,
	GIRL_WITH_FOOD_WAIT = 6,
};

/* caged_gorilla_update: object.state */
enum
{
	CAGED_GORILLA_START = 0,
	CAGED_GORILLA_IDLE = 1,
	CAGED_GORILLA_HIT = 2,
	CAGED_GORILLA_HIT_WAIT = 3,
	CAGED_GORILLA_RECOVER = 4,
	CAGED_GORILLA_RECOVER_END = 5,
};

/* krustyland_bear_update: object.state */
enum
{
	KRUSTYLAND_BEAR_START = 0,
	KRUSTYLAND_BEAR_WAIT_CAMERA = 1,
	KRUSTYLAND_BEAR_WAKE = 2,
	KRUSTYLAND_BEAR_START_OFF = 3,
	KRUSTYLAND_BEAR_RIDE = 4,
	KRUSTYLAND_BEAR_IDLE = 5,
};

/* item_update: object.state */
enum
{
	ITEM_START = 0,
	ITEM_LIE = 1,
	ITEM_LIE_2 = 2,
	ITEM_TAKEN = 3,
};

/* sideshow_bob_update: object.state */
enum
{
	SIDESHOW_BOB_START = 0,
	SIDESHOW_BOB_WALK_IN = 1,
	SIDESHOW_BOB_DROP_FOOD = 2,
	SIDESHOW_BOB_LEAVE = 3,
	SIDESHOW_BOB_WALKING = 4,
	SIDESHOW_BOB_PAUSE = 5,
	SIDESHOW_BOB_PAUSE_END = 6,
};

/* item_carrier_update: object.state */
enum
{
	ITEM_CARRIER_START = 0,
	ITEM_CARRIER_WALK_IN = 1,
	ITEM_CARRIER_PUT_DOWN = 2,
	ITEM_CARRIER_LEAVE = 3,
	ITEM_CARRIER_WALKING = 4,
	ITEM_CARRIER_PAUSE = 5,
	ITEM_CARRIER_PAUSE_END = 6,
};

/* carried_item_update: object.state */
enum
{
	CARRIED_ITEM_START = 0,
	CARRIED_ITEM_POP = 1,
	CARRIED_ITEM_FOOD_EATEN_SHRINK = 2,
	CARRIED_ITEM_FOOD_EATEN_VANISH = 3,
};

/* clown_on_ball_hop_update: object.action_step */
enum
{
	CLOWN_ON_BALL_HOP_AWAY = 0,
	CLOWN_ON_BALL_HOP = 1,
};

/* one_eared_rabbit_step_back_update: object.action_step */
enum
{
	ONE_EARED_RABBIT_STEP_BACK = 0,
	ONE_EARED_RABBIT_STEP_BACK_END = 1,
};

/* looping_scenery_leaving_update: object.state */
enum
{
	LOOPING_SCENERY_WRAP_UNTIL_CAMERA = 1,
	LOOPING_SCENERY_LEAVE = 2,
};

/* unused_walking_donut_update: object.state */
enum
{
	UNUSED_WALKING_DONUT_START = 0,
	UNUSED_WALKING_DONUT_BOUNCE = 1,
	UNUSED_WALKING_DONUT_LAND = 2,
	UNUSED_WALKING_DONUT_SPEED_UP = 3,
};

/* kent_brockman_update: object.state */
enum
{
	KENT_BROCKMAN_START = 0,
	KENT_BROCKMAN_WAIT_HIT = 1,
	KENT_BROCKMAN_HIT_END = 2,
	KENT_BROCKMAN_REST = 3,
	KENT_BROCKMAN_BROKEN = 4,
};

/* unused_obstacle_update: what it is asked for */
enum
{
	UNUSED_OBSTACLE_START = 0,
	UNUSED_OBSTACLE_IDLE = 1,
	UNUSED_OBSTACLE_BREAK_STEPS = 254,
	UNUSED_OBSTACLE_BREAK_STEPS_2 = 255,
};

/* unused_obstacle_break_steps: object.action_step */
enum
{
	UNUSED_OBSTACLE_BREAK = 0,
	UNUSED_OBSTACLE_BREAK_END = 1,
};

/* fireman_goon_entrance_steps: object.action_step */
enum
{
	FIREMAN_GOON_WAIT_CAMERA = 0,
	FIREMAN_GOON_WALK_OUT = 1,
	FIREMAN_GOON_FIND_FLOOR = 2,
	FIREMAN_GOON_LAND = 3,
};

/* teacup_goon_hit_steps: object.action_step */
enum
{
	TEACUP_GOON_KNOCKED = 0,
	TEACUP_GOON_KNOCKED_FALL = 1,
	TEACUP_GOON_KNOCKED_WAIT = 2,
};

/* teacup_goon_fight_steps: object.action_step */
enum
{
	TEACUP_GOON_SWITCH_SIDE = 0,
	TEACUP_GOON_APPROACH = 1,
	TEACUP_GOON_CHARGE = 2,
	TEACUP_GOON_CHARGE_HIT = 3,
};

/* one_eared_rabbit_entrance_steps: object.action_step */
enum
{
	ONE_EARED_RABBIT_ENTRANCE_SHOW = 0,
	ONE_EARED_RABBIT_ENTRANCE_NEXT = 1,
	ONE_EARED_RABBIT_ENTRANCE_WAIT = 2,
	ONE_EARED_RABBIT_ENTRANCE_WALK = 3,
	ONE_EARED_RABBIT_ENTRANCE_REACH_FLOOR = 4,
};

/* clown_ball_burst_steps: object.action */
enum
{
	CLOWN_BALL_BURST = 0,
	CLOWN_BALL_BURST_END = 1,
};

/* barney_bystander_update: object.state */
enum
{
	BARNEY_BYSTANDER_SETUP = 0,
	BARNEY_BYSTANDER_POSE = 1,
	BARNEY_BYSTANDER_LEAVE = 253,
};

/* woman_in_green_carrier_update: object.state */
enum
{
	WOMAN_IN_GREEN_CARRIER_SETUP = 0,
	WOMAN_IN_GREEN_CARRIER_PICK_UP = 1,
	WOMAN_IN_GREEN_CARRIER_CARRY = 2,
	WOMAN_IN_GREEN_CARRIER_SET_DOWN = 3,
	WOMAN_IN_GREEN_CARRIER_STRAIGHTEN = 4,
	WOMAN_IN_GREEN_CARRIER_DONE = 5,
};

/* zombie_update: object.state */
enum
{
	ZOMBIE_SETUP = 0,
	ZOMBIE_COME_OUT = 1,
};

/* ghost_on_rope_update: object.state */
enum
{
	GHOST_ON_ROPE_SETUP = 0,
	GHOST_ON_ROPE_WAIT_MODE = 1,
	GHOST_ON_ROPE_WATCH = 2,
	GHOST_ON_ROPE_DROP = 3,
	GHOST_ON_ROPE_HANG = 4,
	GHOST_ON_ROPE_CLIMB = 5,
};

/* rising_zombie_update: object.state */
enum
{
	RISING_ZOMBIE_SETUP = 0,
	RISING_ZOMBIE_WAIT = 1,
	RISING_ZOMBIE_CLIMB_OUT = 2,
	RISING_ZOMBIE_AIM = 3,
	RISING_ZOMBIE_STAND = 4,
	RISING_ZOMBIE_RISE_UP = 5,
	RISING_ZOMBIE_SET_OFF = 6,
	RISING_ZOMBIE_DRIFT = 7,
	RISING_ZOMBIE_COUNT_DOWN = 8,
	RISING_ZOMBIE_SLOW_DOWN = 9,
	RISING_ZOMBIE_WAIT_2 = 10,
	RISING_ZOMBIE_CLIMB_OUT_2 = 11,
	RISING_ZOMBIE_CLIMB_OUT_AGAIN = 12,
	RISING_ZOMBIE_STAND_AGAIN = 13,
	RISING_ZOMBIE_WALK_OFF = 14,
};

/* zombie_swipe_action: object.action_step */
enum
{
	ZOMBIE_SWIPE_START = 0,
	ZOMBIE_SWIPE_HIT = 1,
	ZOMBIE_SWIPE_RECOVER = 2,
	ZOMBIE_SWIPE_STEP_BACK = 3,
	ZOMBIE_SWIPE_END = 4,
	GHOST_ON_ROPE_FALL = 5,
	GHOST_ON_ROPE_HURT = 6,
};

/* walking_woman_in_apron_update: object.state */
enum
{
	WALKING_WOMAN_IN_APRON_SETUP = 0,
	WALKING_WOMAN_IN_APRON_WAIT = 1,
	WALKING_WOMAN_IN_APRON_STEP_OUT = 2,
	WALKING_WOMAN_IN_APRON_STOP = 3,
	WALKING_WOMAN_IN_APRON_WALK_OFF = 4,
	WALKING_WOMAN_IN_APRON_RUN_OFF = 5,
	WALKING_WOMAN_IN_APRON_RUNNING = 6,
};

/* belly_dancer_watcher_update: object.state */
enum
{
	BELLY_DANCER_WATCHER_SETUP = 0,
	BELLY_DANCER_WATCHER_STAND = 1,
	BELLY_DANCER_WATCHER_WAIT_SIGNAL = 2,
	BELLY_DANCER_WATCHER_WAIT_HIT = 3,
};

/* moe_update: object.state */
enum
{
	MOE_SETUP = 0,
	MOE_STOP = 1,
	MOE_WAIT_POSE = 2,
	MOE_WAIT_FOR_SCROLL = 3,
	MOE_SHOW_PARENT = 4,
	MOE_WALK_RIGHT = 5,
	MOE_WANDER = 6,
	MOE_PACE = 7,
	MOE_LEAVE = 8,
	MOE_REMOVE_AT_EDGE = 9,
};

/* wandering_zombie_update: object.state */
enum
{
	WANDERING_ZOMBIE_SETUP = 0,
	WANDERING_ZOMBIE_WAIT = 1,
	WANDERING_ZOMBIE_SET_OFF = 2,
	WANDERING_ZOMBIE_WALK = 3,
	WANDERING_ZOMBIE_REMOVE_WHEN_GONE = 4,
};

/* zombie_burrow_action: object.action_step */
enum
{
	ZOMBIE_BURROW_START = 0,
	ZOMBIE_BURROW_MOVE = 1,
	ZOMBIE_BURROW_SURFACE = 2,
	ZOMBIE_BURROW_END = 3,
};

/* belly_dancer_thrower_update: object.state */
enum
{
	BELLY_DANCER_THROWER_SETUP = 0,
	BELLY_DANCER_THROWER_WAIT = 1,
	BELLY_DANCER_THROWER_WIND_UP = 2,
	BELLY_DANCER_THROWER_THROW = 3,
	BELLY_DANCER_THROWER_FOLLOW_THROUGH = 4,
	BELLY_DANCER_THROWER_REPEAT = 5,
	BELLY_DANCER_THROWER_HURT = 255,
};

/* spark_shot_update: object.state */
enum
{
	SPARK_SHOT_SETUP = 0,
	SPARK_SHOT_FLY = 1,
	SPARK_SHOT_BURST = 254,
	SPARK_SHOT_BURST_2 = 255,
};

/* zombie_leap_action: object.action_step */
enum
{
	ZOMBIE_LEAP_START = 0,
	ZOMBIE_LEAP_TAKE_OFF = 1,
	ZOMBIE_LEAP_RISE = 2,
	ZOMBIE_LEAP_FALL = 3,
	ZOMBIE_LEAP_TURN = 4,
	ZOMBIE_LEAP_END = 5,
};

/* lumberjack_update: object.state */
enum
{
	LUMBERJACK_SETUP = 0,
	LUMBERJACK_JUMP_IN = 1,
};

/* lumberjack_axe_action: object.action_step */
enum
{
	LUMBERJACK_AXE_START = 0,
	LUMBERJACK_AXE_SWING = 1,
	LUMBERJACK_AXE_RECOVER = 2,
	ENEMY_END_ACTION_WITH_ANIMATION = 3,
	LUMBERJACK_AXE_REST = 4,
	LUMBERJACK_AXE_PAUSE = 5,
	LUMBERJACK_AXE_WAIT = 6,
};

/* gorilla_update: object.state */
enum
{
	GORILLA_SETUP = 0,
	GORILLA_COME_IN = 1,
};

/* gorilla_punch_action: object.action_step */
enum
{
	GORILLA_PUNCH_START = 0,
	GORILLA_PUNCH_HIT = 1,
	GORILLA_PUNCH_END = 2,
};

/* grabbing_zombie_update: object.state */
enum
{
	GRABBING_ZOMBIE_SETUP = 0,
	GRABBING_ZOMBIE_COME_OUT = 1,
};

/* zombie_grab_action: object.action_step */
enum
{
	ZOMBIE_GRAB_START = 0,
	ZOMBIE_GRAB_REACH = 1,
	ZOMBIE_GRAB_HOLD = 2,
	ZOMBIE_GRAB_HOLD_LOOP = 3,
};

/* gorilla_leap_action: object.action_step */
enum
{
	GORILLA_LEAP_TAKE_OFF = 0,
	GORILLA_LEAP_RISE = 1,
	GORILLA_LEAP_FALL = 2,
};

/* gorilla_back_off_action: object.action_step */
enum
{
	GORILLA_BACK_OFF_START = 0,
	GORILLA_BACK_OFF_END = 1,
};

/* knight_update: object.state */
enum
{
	KNIGHT_SETUP = 0,
	KNIGHT_COME_IN = 1,
	KNIGHT_LOSE_FIRST_FORM = 255,
};

/* knight_strike_action: object.action_step */
enum
{
	KNIGHT_STRIKE_START = 0,
	KNIGHT_STRIKE_HIT = 1,
	KNIGHT_STRIKE_END = 2,
};

/* cloud_devil_update: object.state */
enum
{
	CLOUD_DEVIL_SETUP = 0,
	CLOUD_DEVIL_COME_IN = 1,
	CLOUD_DEVIL_FLY = 2,
	CLOUD_DEVIL_STOP_TO_SHOOT = 3,
	CLOUD_DEVIL_DROP_BOLT = 4,
	CLOUD_DEVIL_RESUME = 5,
};

/* lightning_bolt_update: object.state */
enum
{
	LIGHTNING_BOLT_SETUP = 0,
	LIGHTNING_BOLT_END = 1,
};

/* wandering_zombie_hit: object.action */
enum
{
	WANDERING_ZOMBIE_START_SINKING = 0,
	WANDERING_ZOMBIE_REMOVE_WHEN_SUNK = 1,
};

/* zombie_come_out: object.action */
enum
{
	ZOMBIE_START_COMING_OUT = 0,
	ZOMBIE_FINISH_RISING = 1,
	ZOMBIE_FINISH_CLIMBING = 2,
	ZOMBIE_REMOVE_WHEN_SUNK = 3,
	ZOMBIE_WALK_IN = 4,
};

/* ghost_on_rope_hurt: object.action_step */
enum
{
	GHOST_ON_ROPE_HURT_START = 0,
	GHOST_ON_ROPE_HURT_FLASH = 1,
};

/* grabbing_zombie_come_out: object.action_step */
enum
{
	GRABBING_ZOMBIE_PLACE = 0,
	GRABBING_ZOMBIE_RISE = 1,
	GRABBING_ZOMBIE_JOIN_FIGHT = 2,
};

/* lumberjack_jump_in: object.action_step */
enum
{
	LUMBERJACK_WALK_IN = 0,
	LUMBERJACK_JUMP_DOWN = 1,
	LUMBERJACK_LAND = 2,
};

/* gorilla_come_in: object.action_step */
enum
{
	GORILLA_ENTRANCE_SETUP = 0,
	GORILLA_WAIT_FOR_PLACE = 1,
	GORILLA_STEP_FORWARD = 2,
	GORILLA_REACH_FLOOR = 3,
	GORILLA_WALK_RIGHT_IN = 4,
	GORILLA_STOP = 5,
	GORILLA_TURN_TO_FRONT = 6,
	GORILLA_REACH_FLOOR_2 = 7,
	GORILLA_WALK_LEFT_IN = 8,
	GORILLA_STOP_2 = 9,
	GORILLA_TURN_TO_FRONT_2 = 10,
	GORILLA_REACH_FLOOR_3 = 11,
};

/* knight_lose_first_form: object.action_step */
enum
{
	KNIGHT_FALL = 0,
	KNIGHT_GET_UP = 1,
};

/* knight_come_in: object.action_step */
enum
{
	KNIGHT_CHOOSE_ENTRANCE = 0,
	KNIGHT_JUMP_IN = 1,
	KNIGHT_JUMP_RISE = 2,
	KNIGHT_JUMP_LAND = 3,
	KNIGHT_WALK_IN_START = 4,
	KNIGHT_WALK_IN = 5,
	KNIGHT_WALK_IN_END = 6,
	KNIGHT_JUMP_IN_STRAIGHT = 7,
	KNIGHT_JUMP_RISE_2 = 8,
	KNIGHT_JUMP_LAND_2 = 9,
	KNIGHT_LEAP_IN = 10,
	KNIGHT_LEAP_RISE = 11,
	KNIGHT_LEAP_LAND = 12,
};

/* cloud_devil_come_in: object.action_step */
enum
{
	CLOUD_DEVIL_APPEAR = 0,
	CLOUD_DEVIL_START_FLYING = 1,
	CLOUD_DEVIL_WAIT_TO_FLY = 2,
};

/* cloud_devil_hurt: object.action_step */
enum
{
	CLOUD_DEVIL_HURT_START = 0,
	CLOUD_DEVIL_HURT_SHAKE = 1,
};

/* cloud_devil_die: object.action_step */
enum
{
	CLOUD_DEVIL_DIE_START = 0,
	CLOUD_DEVIL_DIE_FALL = 1,
	CLOUD_DEVIL_DIE_END = 2,
};

/* spark_shot_burst: object.action_step */
enum
{
	SPARK_SHOT_BURST_START = 0,
	SPARK_SHOT_REMOVE = 1,
};

/* belly_dancer_thrower_hurt: object.action_step */
enum
{
	BELLY_DANCER_THROWER_RUN_OFF = 0,
	BELLY_DANCER_THROWER_RUNNING = 1,
};

/* unused_belly_dancer_thrower_run_step: object.action_step */
enum
{
	BELLY_DANCER_THROWER_STAGGER = 0,
	BELLY_DANCER_THROWER_RECOVER = 1,
};

/* barney_bystander_leave: object.action */
enum
{
	BARNEY_BYSTANDER_TURN_AWAY = 0,
	BARNEY_BYSTANDER_WALK_OFF = 1,
	BARNEY_BYSTANDER_WALKING = 2,
};

/* barney_bystander_hurt: object.action */
enum
{
	BARNEY_BYSTANDER_REEL = 0,
};

/* woman_in_green_carrier_hurt: object.action */
enum
{
	WOMAN_IN_GREEN_CARRIER_RUN_OFF = 0,
	WOMAN_IN_GREEN_CARRIER_RUNNING = 1,
};

/* robot_update: object.state */
enum
{
	ROBOT_SETUP = 0,
	ROBOT_HIT_REACTION = 4,
};

/* robot_near_shock_action: object.action_step */
enum
{
	ROBOT_NEAR_SHOCK_START = 0,
	ROBOT_NEAR_SHOCK_SPARKS = 1,
	ROBOT_ATTACK_END = 2,
};

/* robot_far_shock_action: object.action_step */
enum
{
	ROBOT_FAR_SHOCK_START = 0,
	ROBOT_FAR_SHOCK_SPARKS = 1,
};

/* robot_punch_action: object.action_step */
enum
{
	ROBOT_PUNCH_START = 0,
	ROBOT_PUNCH_FIRST_HIT = 1,
	ROBOT_PUNCH_RECOVER = 2,
	ROBOT_PUNCH_SECOND_HIT = 3,
	ROBOT_PUNCH_RECOVER_AGAIN = 4,
	ROBOT_PUNCH_ATTACK_END_WITH_ANIMATION = 5,
};

/* robot_combo_action: object.action_step */
enum
{
	ROBOT_COMBO_WIND_UP = 0,
	ROBOT_COMBO_READY = 1,
	ROBOT_NEAR_SHOCK_BEGIN = 2,
	ROBOT_COMBO_NEAR_SHOCK_SPARKS = 3,
	ROBOT_FAR_SHOCK_BEGIN = 4,
	ROBOT_COMBO_FAR_SHOCK_SPARKS = 5,
	ROBOT_COMBO_PAUSE = 6,
	ROBOT_COMBO_READY_2 = 7,
	ROBOT_COMBO_TURN = 8,
	ROBOT_NEAR_SHOCK_BEGIN_2 = 9,
	ROBOT_COMBO_NEAR_SHOCK_SPARKS_2 = 10,
	ROBOT_FAR_SHOCK_BEGIN_2 = 11,
	ROBOT_COMBO_FAR_SHOCK_SPARKS_2 = 12,
	ROBOT_COMBO_ATTACK_END_WITH_ANIMATION = 13,
};

/* robot_launch_part_action: object.action_step */
enum
{
	ROBOT_LAUNCH_PART_START = 0,
	ROBOT_LAUNCH_PART_RELEASE = 1,
	ROBOT_LAUNCH_PART_WAIT = 2,
	ROBOT_LAUNCH_PART_ATTACK_END_WITH_ANIMATION = 3,
};

/* ninja_update: object.state */
enum
{
	NINJA_SETUP = 0,
	NINJA_COME_IN = 1,
	NINJA_LEAVE = 6,
};

/* ninja_crouch_strike_action: object.action_step */
enum
{
	NINJA_CROUCH = 0,
	NINJA_CROUCH_STRIKE_START = 1,
	NINJA_CROUCH_STRIKE_HIT = 2,
	NINJA_CROUCH_STRIKE_ATTACK_RECOVER = 3,
	NINJA_CROUCH_STRIKE_ATTACK_END = 4,
};

/* robot_part_update: object.state */
enum
{
	ROBOT_PART_SETUP = 0,
	ROBOT_PART_LAUNCH = 1,
	ROBOT_PART_FLY_AWAY = 2,
};

/* ninja_slash_action: object.action_step */
enum
{
	NINJA_SLASH_START = 0,
	NINJA_SLASH_HIT = 1,
	NINJA_ATTACK_RECOVER = 2,
	NINJA_ATTACK_END = 3,
};

/* ninja_throw_action: object.action_step */
enum
{
	NINJA_THROW_START = 0,
	NINJA_THROW_RELEASE = 1,
	NINJA_THROW_ATTACK_END = 2,
};

/* ninja_star_update: object.state */
enum
{
	NINJA_STAR_SETUP = 0,
	NINJA_STAR_FLY = 1,
};

/* robot_piece_update: object.state */
enum
{
	ROBOT_PIECE_SETUP = 0,
	ROBOT_PIECE_WAIT = 1,
	ROBOT_PIECE_FALL = 2,
	ROBOT_PIECE_BOUNCE = 3,
	ROBOT_PIECE_BURST = 4,
};

/* ninja_jump_attack_action: object.action_step */
enum
{
	NINJA_JUMP_ATTACK_START = 0,
	NINJA_JUMP_ATTACK_TAKE_OFF = 1,
	NINJA_JUMP_ATTACK_SPIN = 2,
	NINJA_JUMP_ATTACK_DIVE = 3,
	NINJA_JUMP_ATTACK_FALL = 4,
};

/* ninja_rush_action: object.action_step */
enum
{
	NINJA_RUSH_START = 0,
	NINJA_RUSH_RUN = 1,
	NINJA_RUSH_LEAP = 2,
	NINJA_RUSH_END = 3,
};

/* ninja_hop_strike_action: object.action_step */
enum
{
	NINJA_HOP_STRIKE_START = 0,
	NINJA_HOP_STRIKE_HIT = 1,
};

/* ninja_fighter_update: object.state */
enum
{
	NINJA_FIGHTER_SETUP = 0,
};

/* goon_lift_update: object.state */
enum
{
	GOON_LIFT_SETUP = 0,
	GOON_LIFT_ARRIVE = 1,
	GOON_LIFT_STOP = 2,
	GOON_LIFT_DESCEND = 3,
	GOON_LIFT_SETTLE = 4,
	GOON_LIFT_OPEN = 5,
	GOON_LIFT_RISE = 6,
	GOON_LIFT_REMOVE = 7,
};

/* goon_lift_part_update: object.state */
enum
{
	GOON_LIFT_PART_SETUP = 0,
	GOON_LIFT_PART_WAIT_FOR_LIFT = 1,
	GOON_LIFT_PART_CHANGE = 2,
	GOON_LIFT_PART_IDLE = 3,
};

/* ninja_vanish_action: object.action_step */
enum
{
	NINJA_VANISH_START = 0,
	NINJA_VANISH_PUFF = 1,
	NINJA_VANISH_MOVE = 2,
	NINJA_VANISH_REAPPEAR = 3,
	NINJA_VANISH_SOLID = 4,
	NINJA_VANISH_END = 5,
};

/* bouncing_prop_update: object.state */
enum
{
	BOUNCING_PROP_SETUP = 0,
	BOUNCING_PROP_FOLLOW = 1,
	BOUNCING_PROP_FOLLOW_2 = 2,
	BOUNCING_PROP_STOP = 3,
	BOUNCING_PROP_BOUNCE_START = 4,
	BOUNCING_PROP_BOUNCE = 5,
	BOUNCING_PROP_KNOCKED = 6,
	BOUNCING_PROP_LEAVE = 254,
	BOUNCING_PROP_FALL_IN = 255,
};

/* robot_spark_update: object.state */
enum
{
	ROBOT_SPARK_SETUP = 0,
	ROBOT_SPARK_FADE = 1,
};

/* robot_scrap_update: object.state */
enum
{
	ROBOT_SCRAP_SETUP = 0,
	ROBOT_SCRAP_LIE = 1,
	ROBOT_SCRAP_LIE_2 = 2,
	ROBOT_SCRAP_PICK_UP = 3,
	ROBOT_SCRAP_THROW = 4,
	ROBOT_SCRAP_FLY = 5,
	ROBOT_SCRAP_DROP = 6,
	ROBOT_SCRAP_DROP_LAND = 7,
};

/* ninja_thrower_update: object.state */
enum
{
	NINJA_THROWER_SETUP = 0,
};

/* donut_update: object.state */
enum
{
	DONUT_SETUP = 0,
	DONUT_COME_IN = 1,
};

/* flying_saxophone_update: object.state */
enum
{
	FLYING_SAXOPHONE_SETUP = 0,
	FLYING_SAXOPHONE_COME_IN = 1,
	FLYING_SAXOPHONE_FLY = 2,
	FLYING_SAXOPHONE_VOLLEY = 3,
	FLYING_SAXOPHONE_SINGLE_THROW = 4,
};

/* robot_advance_shock_action: object.action_step */
enum
{
	ROBOT_ADVANCE_SHOCK_START = 0,
	ROBOT_ADVANCE_SHOCK_SPARKS = 1,
};

/* donut_roll_action: object.action_step */
enum
{
	DONUT_ROLL_START = 0,
	DONUT_ROLL_GO = 1,
	DONUT_ROLL_END = 2,
};

/* donut_throw_action: object.action_step */
enum
{
	DONUT_THROW_START = 0,
	DONUT_THROW_RELEASE = 1,
	DONUT_THROW_END = 2,
};

/* donut_shot_update: object.state */
enum
{
	DONUT_SHOT_SETUP = 0,
	DONUT_SHOT_FLY = 1,
};

/* flying_saxophone_shot_update: object.state */
enum
{
	FLYING_SAXOPHONE_SHOT_SETUP = 0,
	FLYING_SAXOPHONE_SHOT_FALL = 1,
	FLYING_SAXOPHONE_SHOT_BURST = 2,
	FLYING_SAXOPHONE_SHOT_REMOVE = 3,
};

/* bouncing_prop_leave: object.action_step */
enum
{
	BOUNCING_PROP_LEAVE_START = 0,
	BOUNCING_PROP_FLY_AWAY = 1,
	BOUNCING_PROP_SHRINK_AWAY = 2,
	BOUNCING_PROP_RISE_OUT = 3,
};

/* bouncing_prop_bounce: object.action_step */
enum
{
	BOUNCING_PROP_BOUNCE_OFF_EDGE = 0,
	BOUNCING_PROP_LAND = 1,
};

/* ninja_leave: object.action_step */
enum
{
	NINJA_LEAVE_START = 0,
	NINJA_LEAVE_END = 1,
};

/* ninja_come_in: object.action_step */
enum
{
	NINJA_CHOOSE_ENTRANCE = 0,
	NINJA_RUN_IN = 1,
	NINJA_RUN_IN_END = 2,
	NINJA_APPEAR = 3,
	NINJA_APPEAR_END = 4,
	NINJA_DROP_IN = 5,
	NINJA_DROP_FORWARD = 6,
	NINJA_DROP_LAND = 7,
	NINJA_LEAP_IN = 8,
	NINJA_LEAP_FORWARD = 9,
	NINJA_LEAP_STOP_FORWARD = 10,
	NINJA_LEAP_LAND = 11,
	NINJA_RUN_AND_JUMP_IN = 12,
	NINJA_JUMP_ONTO_LEDGE = 13,
	NINJA_JUMP_BACK = 14,
	NINJA_LEAP_STOP_FORWARD_2 = 15,
	NINJA_LEAP_LAND_2 = 16,
	NINJA_APPEAR_2 = 17,
	NINJA_SPLIT = 18,
	NINJA_SPLIT_MOVE = 19,
	NINJA_SPLIT_FLICKER = 20,
	NINJA_SPLIT_COPY = 21,
	NINJA_WAIT_TO_STEP_OUT = 22,
	NINJA_STEP_OUT = 23,
	NINJA_STEP_OUT_END = 24,
	NINJA_DASH_IN = 25,
	NINJA_DASH_IN_END = 26,
	NINJA_FALL_IN = 27,
	NINJA_FALL_IN_LAND = 28,
};

/* robot_scrap_burst: object.action */
enum
{
	ROBOT_SCRAP_BURST_START = 0,
	ROBOT_SCRAP_REMOVE = 1,
};

/* robot_hit_reaction: object.action_step */
enum
{
	ROBOT_HIT_LAND = 0,
	ROBOT_HIT_STRIKE_BACK = 1,
	ROBOT_HIT_STRIKE_BACK_RECOVER = 2,
	ROBOT_HIT_STRIKE_BACK_SECOND = 3,
	ROBOT_HIT_CHOOSE_ACTION = 4,
	ROBOT_BREAK_DOWN = 5,
	ROBOT_EXPLODE = 6,
};

/* donut_come_in: object.action_step */
enum
{
	DONUT_CHOOSE_ENTRANCE = 0,
	DONUT_FALL_IN_START = 1,
	DONUT_FLY_ACROSS = 2,
	DONUT_FLY_INTO_DISTANCE = 3,
	DONUT_DROP_DOWN = 4,
	DONUT_DROP_SLOW = 5,
	DONUT_LAND = 6,
	DONUT_WALK_IN = 7,
	DONUT_WALK_IN_END = 8,
};

/* flying_saxophone_come_in: object.action_step */
enum
{
	FLYING_SAXOPHONE_LEAP_IN = 0,
	FLYING_SAXOPHONE_DESCEND = 1,
	FLYING_SAXOPHONE_HOVER = 2,
	FLYING_SAXOPHONE_RISE = 3,
	FLYING_SAXOPHONE_TAKE_OFF = 4,
};

/* flying_saxophone_hurt: object.action_step */
enum
{
	FLYING_SAXOPHONE_HURT_START = 0,
	FLYING_SAXOPHONE_HURT_SHAKE = 1,
};

/* flying_saxophone_die: object.action_step */
enum
{
	FLYING_SAXOPHONE_DIE_START = 0,
	FLYING_SAXOPHONE_DIE_FALL = 1,
	FLYING_SAXOPHONE_DIE_END = 2,
};

/* dreamland_boss_shadow_update: object.state */
enum
{
	DREAMLAND_BOSS_SHADOW_SETUP = 0,
	DREAMLAND_BOSS_SHADOW_FOLLOW = 1,
};

/* dreamland_boss_chain_update: object.state */
enum
{
	DREAMLAND_BOSS_CHAIN_SETUP = 0,
	DREAMLAND_BOSS_CHAIN_LEAD = 1,
	DREAMLAND_BOSS_CHAIN_LINK_SETUP = 2,
	DREAMLAND_BOSS_CHAIN_LINK_ORDER = 3,
	DREAMLAND_BOSS_CHAIN_LINK_FOLLOW = 4,
	DREAMLAND_BOSS_CHAIN_POP = 254,
	DREAMLAND_BOSS_CHAIN_POP_2 = 255,
};

/* dreamland_boss_chain_head_update: object.state */
enum
{
	DREAMLAND_BOSS_CHAIN_HEAD_SETUP = 0,
	DREAMLAND_BOSS_CHAIN_HEAD_FOLLOW_PATH = 1,
	DREAMLAND_BOSS_CHAIN_HEAD_CHOOSE_LASH = 2,
	DREAMLAND_BOSS_CHAIN_HEAD_LASH = 3,
	DREAMLAND_BOSS_CHAIN_HEAD_WITHDRAW = 4,
	DREAMLAND_BOSS_CHAIN_HEAD_RETRACT = 5,
};

/* chain_holder_update: object.state */
enum
{
	CHAIN_HOLDER_SETUP = 0,
	CHAIN_HOLDER_PUT_OUT_CHAIN = 1,
	CHAIN_HOLDER_WATCH = 2,
};

/* boss_ball_update: object.state */
enum
{
	BOSS_BALL_SETUP = 0,
	BOSS_BALL_FLY_OUT = 1,
	BOSS_BALL_HOME_IN = 2,
	BOSS_BALL_LAND = 3,
	BOSS_BALL_BURST_OUT = 4,
	BOSS_BALL_REMOVE = 5,
	BOSS_BALL_BURST = 6,
	BOSS_BALL_BURST_OUT_2 = 7,
	BOSS_BALL_REMOVE_2 = 8,
};

/* boss_ball_trail_update: object.state */
enum
{
	BOSS_BALL_TRAIL_SETUP = 0,
	BOSS_BALL_TRAIL_FADE = 1,
};

/* dreamland_boss_run_step: object.state */
enum
{
	DREAMLAND_BOSS_SETUP = 0,
	DREAMLAND_BOSS_ENTRANCE = 1,
	DREAMLAND_BOSS_FLINCH = 2,
	DREAMLAND_BOSS_CHASE = 3,
	DREAMLAND_BOSS_CHARGE = 4,
	DREAMLAND_BOSS_FIRST_FORM_HIT = 5,
	DREAMLAND_BOSS_CHANGE_TO_SECOND_FORM = 6,
	DREAMLAND_BOSS_POSE_ROUND = 7,
	DREAMLAND_BOSS_LEAP = 8,
	DREAMLAND_BOSS_SECOND_FORM_HIT = 9,
	DREAMLAND_BOSS_CHANGE_TO_THIRD_FORM = 10,
	DREAMLAND_BOSS_THIRD_FORM_WALK = 11,
	DREAMLAND_BOSS_SPIT = 12,
	DREAMLAND_BOSS_THIRD_FORM_HIT = 13,
	DREAMLAND_BOSS_CHANGE_TO_LAST_FORM = 14,
	DREAMLAND_BOSS_WOBBLE = 15,
	DREAMLAND_BOSS_CREEP = 16,
	DREAMLAND_BOSS_LASH = 17,
	DREAMLAND_BOSS_FLINCH_2 = 18,
	DREAMLAND_BOSS_DEFEAT = 19,
};

/* dreamland_boss_entrance: object.dreamland_boss.routine_step */
enum
{
	DREAMLAND_BOSS_APPEAR = 0,
	DREAMLAND_BOSS_DROP_IN = 1,
	DREAMLAND_BOSS_BOUNCE_IN = 2,
	DREAMLAND_BOSS_SETTLE = 3,
	DREAMLAND_BOSS_GROW = 4,
	DREAMLAND_BOSS_ENTRANCE_POSE = 5,
	DREAMLAND_BOSS_ENTRANCE_POSE_END = 6,
	DREAMLAND_BOSS_START_FIGHT = 7,
};

/* dreamland_boss_flinch: object.action_step */
enum
{
	DREAMLAND_BOSS_FLINCH_START = 0,
	DREAMLAND_BOSS_FLINCH_END = 1,
};

/* dreamland_boss_chase: object.dreamland_boss.routine_step */
enum
{
	DREAMLAND_BOSS_CHASE_START = 0,
	DREAMLAND_BOSS_CHASE_LEG = 1,
	DREAMLAND_BOSS_CHASE_RUN = 2,
	DREAMLAND_BOSS_CHASE_NEXT_LEG = 3,
	DREAMLAND_BOSS_CHASE_REST = 4,
	DREAMLAND_BOSS_CHASE_REST_END = 5,
};

/* dreamland_boss_charge: object.dreamland_boss.routine_step */
enum
{
	DREAMLAND_BOSS_CHARGE_WIND_UP = 0,
	DREAMLAND_BOSS_CHARGE_DASH = 1,
	DREAMLAND_BOSS_CHARGE_END = 2,
};

/* dreamland_boss_change_to_second_form: object.dreamland_boss.change_step */
enum
{
	DREAMLAND_BOSS_SECOND_CHANGE_START = 0,
	DREAMLAND_BOSS_SECOND_CHANGE_FLASH = 1,
	DREAMLAND_BOSS_SECOND_FORM_START = 2,
};

/* dreamland_boss_first_form_hit: object.action_step */
enum
{
	DREAMLAND_BOSS_FIRST_FORM_HIT_START = 0,
	DREAMLAND_BOSS_KNOCKED_UP = 1,
	DREAMLAND_BOSS_KNOCKED_RISE = 2,
	DREAMLAND_BOSS_KNOCKED_FALL = 3,
	DREAMLAND_BOSS_KNOCKED_LAND = 4,
	DREAMLAND_BOSS_KNOCKED_GET_UP = 5,
	DREAMLAND_BOSS_FIRST_FORM_FLASH_END = 254,
	DREAMLAND_BOSS_FIRST_FORM_FLASH_END_CHARGE = 255,
};

/* dreamland_boss_pose_round: object.dreamland_boss.routine_step */
enum
{
	DREAMLAND_BOSS_NEXT_POSE = 0,
	DREAMLAND_BOSS_HOLD_POSE = 1,
};

/* dreamland_boss_leap: object.dreamland_boss.routine_step */
enum
{
	DREAMLAND_BOSS_LEAP_CROUCH = 0,
	DREAMLAND_BOSS_LEAP_TAKE_OFF = 1,
	DREAMLAND_BOSS_LEAP_RISE = 2,
	DREAMLAND_BOSS_LEAP_FALL = 3,
	DREAMLAND_BOSS_LEAP_REBOUND = 4,
	DREAMLAND_BOSS_LEAP_LAND = 5,
};

/* dreamland_boss_second_form_hit: object.action_step */
enum
{
	DREAMLAND_BOSS_SECOND_FORM_HIT_START = 0,
	DREAMLAND_BOSS_SECOND_FORM_REEL = 1,
	DREAMLAND_BOSS_SECOND_FORM_RECOVER = 2,
	DREAMLAND_BOSS_SECOND_FORM_FLASH_END = 255,
};

/* dreamland_boss_change_to_third_form: object.dreamland_boss.change_step */
enum
{
	DREAMLAND_BOSS_THIRD_CHANGE_START = 0,
	DREAMLAND_BOSS_THIRD_CHANGE_LAND = 1,
	DREAMLAND_BOSS_THIRD_CHANGE_FLASH = 2,
	DREAMLAND_BOSS_THIRD_CHANGE_KIND = 3,
	DREAMLAND_BOSS_THIRD_FORM_START = 4,
};

/* dreamland_boss_third_form_walk: object.dreamland_boss.routine_step */
enum
{
	DREAMLAND_BOSS_THIRD_FORM_WALK_START = 0,
	DREAMLAND_BOSS_THIRD_FORM_APPROACH = 1,
	DREAMLAND_BOSS_THIRD_FORM_CLOSE_IN = 2,
};

/* dreamland_boss_spit: object.dreamland_boss.routine_step */
enum
{
	DREAMLAND_BOSS_SPIT_START = 0,
	DREAMLAND_BOSS_SPIT_BALL = 1,
	DREAMLAND_BOSS_SPIT_END = 2,
};

/* dreamland_boss_third_form_hit: object.action_step */
enum
{
	DREAMLAND_BOSS_THIRD_FORM_HIT_START = 0,
	DREAMLAND_BOSS_THIRD_FORM_REEL = 1,
	DREAMLAND_BOSS_THIRD_FORM_REEL_ON = 2,
	DREAMLAND_BOSS_THIRD_FORM_REEL_MORE = 3,
	DREAMLAND_BOSS_THIRD_FORM_RECOVER = 4,
	DREAMLAND_BOSS_THIRD_FORM_FLASH_END = 254,
	DREAMLAND_BOSS_THIRD_FORM_FLASH_END_SPIT = 255,
};

/* dreamland_boss_change_to_last_form: object.dreamland_boss.change_step */
enum
{
	DREAMLAND_BOSS_LAST_CHANGE_START = 0,
	DREAMLAND_BOSS_LAST_CHANGE_POSE = 1,
	DREAMLAND_BOSS_LAST_CHANGE_KIND = 2,
	DREAMLAND_BOSS_LAST_FORM_START = 3,
};

/* dreamland_boss_wobble: object.dreamland_boss.routine_step */
enum
{
	DREAMLAND_BOSS_WOBBLE_START = 0,
	DREAMLAND_BOSS_STRETCH_TALL = 1,
	DREAMLAND_BOSS_SQUASH_SHORT = 2,
	DREAMLAND_BOSS_STRETCH_WIDE = 3,
	DREAMLAND_BOSS_SQUASH_NARROW = 4,
	DREAMLAND_BOSS_WOBBLE_WAIT = 5,
	DREAMLAND_BOSS_PUT_OUT_CHAIN = 6,
	DREAMLAND_BOSS_LAST_FORM_FIGHT = 7,
};

/* dreamland_boss_creep: object.dreamland_boss.routine_step */
enum
{
	DREAMLAND_BOSS_CREEP_START = 0,
	DREAMLAND_BOSS_CREEP_END = 1,
};

/* dreamland_boss_lash: object.dreamland_boss.routine_step */
enum
{
	DREAMLAND_BOSS_LASH_START = 0,
	DREAMLAND_BOSS_LASH_END = 1,
};

/* dreamland_boss_defeat: object.action_step */
enum
{
	DREAMLAND_BOSS_DEFEAT_START = 0,
	DREAMLAND_BOSS_DEFEAT_REACH_MIDDLE = 1,
	DREAMLAND_BOSS_DEFEAT_POP_CHAIN = 2,
	DREAMLAND_BOSS_DEFEAT_BURST = 3,
	DREAMLAND_BOSS_DEFEAT_RELEASE = 4,
	DREAMLAND_BOSS_DEFEAT_BOUNCE = 5,
	DREAMLAND_BOSS_DEFEAT_LAND = 6,
	DREAMLAND_BOSS_DEFEAT_VANISH = 7,
};

/* dreamland_boss_chain_pop: object.action_step */
enum
{
	DREAMLAND_BOSS_CHAIN_POP_START = 0,
	DREAMLAND_BOSS_CHAIN_POP_NEXT = 1,
	DREAMLAND_BOSS_CHAIN_POP_END = 2,
};

/* door_street_run: object.state */
enum
{
	STREET_DOOR_START = 0,
	DOOR_WAIT_FOR_PLACE = 1,
	STREET_DOOR_OPEN = 2,
	STREET_DOOR_LET_OUT_ENEMIES = 3,
	DOOR_WAIT_FOR_ANIMATION = 4,
	STREET_DOOR_CLOSE = 5,
	DOOR_IDLE = 6,
};

/* door_shop_run: object.state */
enum
{
	SHOP_DOOR_START = 0,
	SHOP_DOOR_OPEN = 2,
	SHOP_DOOR_LET_OUT_ENEMIES = 3,
	SHOP_DOOR_FINISH = 4,
	SHOP_DOOR_IDLE = 5,
};

/* door_glass_run: object.state */
enum
{
	GLASS_DOOR_START = 0,
	GLASS_DOOR_OPEN = 2,
	GLASS_DOOR_LET_OUT_ENEMIES = 3,
	GLASS_DOOR_CLOSE = 5,
};

/* kid_in_sunglasses_run: object.state */
enum
{
	KID_IN_SUNGLASSES_START = 0,
	KID_IN_SUNGLASSES_WAIT_FOR_SCROLL = 1,
	KID_IN_SUNGLASSES_RUN_IN = 2,
	KID_IN_SUNGLASSES_TURN_AWAY = 3,
	KID_IN_SUNGLASSES_WAIT_FOR_FLOOR = 4,
	KID_IN_SUNGLASSES_WALK_DOWN = 5,
	KID_IN_SUNGLASSES_STOP = 6,
	KID_IN_SUNGLASSES_WALK_LEFT = 7,
	KID_IN_SUNGLASSES_DASH_LEFT = 8,
	KID_IN_SUNGLASSES_STAND = 9,
	KID_IN_SUNGLASSES_WALK_LEFT_2 = 10,
	KID_IN_SUNGLASSES_IDLE = 11,
};

/* car_doors_run: object.state */
enum
{
	CAR_DOORS_START = 0,
	CAR_DOORS_WAIT_FOR_SCROLL = 1,
	CAR_DOORS_WAIT = 2,
	CAR_DOORS_OPEN = 3,
	CAR_DOORS_HOLD_OPEN = 4,
	CAR_DOORS_WAIT_FOR_ANIMATION = 5,
	CAR_DOORS_SHAKE_AND_UNLOAD = 6,
	CAR_DOORS_CLOSE = 7,
	CAR_DOORS_CLOSED = 8,
	CAR_DOORS_WAIT_FOR_ANIMATION_2 = 9,
	CAR_DOORS_SHAKE = 10,
	CAR_DOORS_IDLE = 11,
};

/* player_run_state: object.player.player_state */
enum
{
	PLAYER_STAND = 0,
	PLAYER_HOLDS_BALLOON = 1,
	PLAYER_JUMP = 2,
	PLAYER_FALL = 3,
	PLAYER_THROW_THROWABLE = 4,
	PLAYER_THROW_OBSTACLE = 5,
	PLAYER_BROOM_SWING = 6,
	PLAYER_HAMMER_SWING = 7,
	PLAYER_SLINGSHOT_SHOT = 8,
	PLAYER_ATTACK_1 = 9,
	PLAYER_ATTACK_2 = 10,
	PLAYER_ATTACK_3 = 11,
	PLAYER_ATTACK_FINISH = 12,
	PLAYER_JUMP_KICK = 13,
	PLAYER_DROP_AFTER_CRASH = 14,
	PLAYER_FLUNG_BACK = 15,
	PLAYER_WAIT_FOR_ANIMATION = 16,
	PLAYER_SQUASHED = 17,
	PLAYER_WAIT_FOR_ANIMATION_2 = 18,
	PLAYER_WAIT_FOR_ANIMATION_3 = 19,
	PLAYER_KNOCKED_FLYING = 20,
	PLAYER_KNOCKED_DOWN = 21,
	PLAYER_LYING_DOWN = 22,
	PLAYER_CRASHED = 23,
	PLAYER_KNOCKED_UP = 24,
	PLAYER_KNOCKED_UP_2 = 25,
	PLAYER_STUNNED = 26,
	PLAYER_STUNNED_2 = 27,
	PLAYER_HELD = 28,
	PLAYER_PICKS_UP = 29,
	PLAYER_WAIT_FOR_ANIMATION_4 = 30,
	PLAYER_LOSE_LIFE = 31,
	PLAYER_GAME_OVER_START = 32,
	PLAYER_GAME_OVER_RISE = 33,
	PLAYER_GAME_OVER_END = 34,
	PLAYER_WAIT_FOR_ANIMATION_5 = 35,
	PLAYER_WAIT_FOR_ANIMATION_6 = 36,
	PLAYER_IDLE = 37,
	PLAYER_JUMP_IN = 38,
	PLAYER_DROP_IN = 39,
	PLAYER_DROP_AFTER_CRASH_2 = 40,
	PLAYER_CHOOSE_ATTACK = 41,
	PLAYER_HOLD_POSE = 42,
	PLAYER_THROW_WEAPON_AWAY = 43,
	PLAYER_WORK_HEAVY_OBJECT = 44,
	PLAYER_HEAVE_HEAVY_OBJECT = 45,
	PLAYER_KEEP_LIFE = 46,
	PLAYER_END_ON_ANIMATION = 47,
	PLAYER_TEAM_READY = 48,
	PLAYER_TEAM_START = 49,
	PLAYER_TEAM_MOVE = 50,
	PLAYER_TEAM_JUMP = 51,
	PLAYER_TEAM_FALL = 52,
	PLAYER_ATTACK_FALL = 53,
	PLAYER_ATTACK_FALL_2 = 54,
	PLAYER_TEAM_THROWN = 55,
	PLAYER_TEAM_ATTACK_HOMER = 56,
	PLAYER_KEEP_LIFE_2 = 57,
	PLAYER_GRABBED_AND_HIT = 58,
	PLAYER_ESCAPE = 59,
	PLAYER_STUCK_ON_BACK = 60,
	PLAYER_SLIDE_DOWN_BACK = 61,
	PLAYER_PEEL_OFF_BACK = 62,
	PLAYER_KEEP_LIFE_3 = 63,
	PLAYER_NEXT_STATE_AT_ANIMATION_END = 64,
	PLAYER_LAND_AT_ANIMATION_END = 65,
};

/* player_use_held: what it is asked for */
enum
{
	PLAYER_START_THROW_THROWABLE = 0,
	PLAYER_START_THROW = 1,
	PLAYER_START_BROOM_SWING = 2,
	PLAYER_START_SWING = 3,
	PLAYER_START_SLINGSHOT_SHOT = 4,
};

/* stage_8_boss_run: object.stage_8_boss.phase */
enum
{
	STAGE_8_BOSS_START = 0,
	STAGE_8_BOSS_WAIT_TO_ENTER = 1,
	STAGE_8_BOSS_TIMED_STATE = 2,
	STAGE_8_BOSS_SPEAK = 3,
	STAGE_8_BOSS_SPEAK_2 = 4,
	STAGE_8_BOSS_START_MUSIC = 5,
	STAGE_8_BOSS_TIMED_STATE_2 = 6,
	STAGE_8_BOSS_OPENING_THROW = 7,
	STAGE_8_BOSS_TIMED_STATE_3 = 8,
	STAGE_8_BOSS_FIGHT = 9,
	STAGE_8_BOSS_IDLE = 10,
	STAGE_8_BOSS_THROW = 11,
	STAGE_8_BOSS_THROW_2 = 12,
	STAGE_8_BOSS_RUN_AROUND = 13,
	STAGE_8_BOSS_WALK_AND_BOMB = 14,
	STAGE_8_BOSS_KEEP_AWAY = 15,
	STAGE_8_BOSS_JUMP = 16,
	STAGE_8_BOSS_ATTACK = 17,
	STAGE_8_BOSS_ATTACK_2 = 18,
	STAGE_8_BOSS_LAUGH = 19,
	STAGE_8_BOSS_DASH = 20,
	STAGE_8_BOSS_REEL = 21,
	STAGE_8_BOSS_FALL_DOWN = 22,
	STAGE_8_BOSS_TIMED_STATE_4 = 23,
	STAGE_8_BOSS_TIMED_STATE_5 = 24,
	STAGE_8_BOSS_DEFEAT_BLAST = 25,
	STAGE_8_BOSS_DEFEAT_BLAST_2 = 26,
	STAGE_8_BOSS_DEFEAT_WAIT = 27,
	STAGE_8_BOSS_VANISH = 28,
	STAGE_8_BOSS_ATTACK_WIND_UP = 29,
};

/* stage_8_boss_bomb_run: object.stage_8_boss_bomb.phase */
enum
{
	STAGE_8_BOSS_BOMB_THROW = 0,
	STAGE_8_BOSS_BOMB_FLY = 1,
	STAGE_8_BOSS_BOMB_BLAST = 2,
	STAGE_8_BOSS_BOMB_BOUNCE = 3,
};

/* burns_robot_run: object.state */
enum
{
	BURNS_ROBOT_ENTRANCE = 0,
	BURNS_ROBOT_WALK_FORM_0 = 1,
	BURNS_ROBOT_WALK_FORM_1 = 2,
	BURNS_ROBOT_WALK_LATE_FORMS = 3,
	BURNS_ROBOT_WALK_LATE_FORMS_2 = 4,
	BURNS_ROBOT_WALK_LATE_FORMS_3 = 5,
	BURNS_ROBOT_SWING = 6,
	BURNS_ROBOT_SWING_2 = 7,
	BURNS_ROBOT_SWING_3 = 8,
	BURNS_ROBOT_VOLLEY = 9,
	BURNS_ROBOT_LUNGE = 10,
	BURNS_ROBOT_PART_ATTACK = 11,
	BURNS_ROBOT_LOB_BOMBS = 12,
	BURNS_ROBOT_GLOAT = 13,
	BURNS_ROBOT_FINAL_DEFEAT = 250,
	BURNS_ROBOT_FORM_3_BROKEN = 251,
	BURNS_ROBOT_FORM_2_BROKEN = 252,
	BURNS_ROBOT_FORM_1_BROKEN = 253,
	BURNS_ROBOT_FORM_0_BROKEN = 254,
	BURNS_ROBOT_HURT = 255,
};

/* burns_breakout_run: object.state */
enum
{
	BURNS_BREAKOUT_START = 0,
	BURNS_BREAKOUT_WAIT = 1,
	BURNS_BREAKOUT_BREAK_WALL = 2,
	BURNS_BREAKOUT_END = 3,
};

/* burns_tossed_part_run: object.state */
enum
{
	BURNS_TOSSED_PART_LAUNCH = 0,
	BURNS_TOSSED_PART_FLY = 1,
};

/* burns_debris_run: object.state */
enum
{
	BURNS_DEBRIS_BOUNCE = 0,
	BURNS_DEBRIS_BOUNCE_2 = 1,
	BURNS_DEBRIS_BOUNCE_3 = 2,
	BURNS_DEBRIS_BLINK = 3,
};

/* rescued_maggie_run: object.state */
enum
{
	RESCUED_MAGGIE_WAIT = 0,
	RESCUED_MAGGIE_DROP = 1,
	RESCUED_MAGGIE_FALL = 2,
	RESCUED_MAGGIE_BOUNCE = 3,
	RESCUED_MAGGIE_BOUNCE_2 = 4,
	RESCUED_MAGGIE_BOUNCE_3 = 5,
	RESCUED_MAGGIE_BOUNCE_4 = 6,
	RESCUED_MAGGIE_STOP = 7,
	RESCUED_MAGGIE_POSE = 8,
	RESCUED_MAGGIE_POSE_2_B = 9,
	RESCUED_MAGGIE_CRAWL = 10,
	RESCUED_MAGGIE_SOUND_THEN_STOP = 11,
	RESCUED_MAGGIE_POSE_2 = 12,
	RESCUED_MAGGIE_POSE_2_C = 13,
	RESCUED_MAGGIE_CRAWL_2 = 14,
	RESCUED_MAGGIE_CRAWL_TO_BURNS = 15,
	RESCUED_MAGGIE_FINISH = 16,
};

/* burns_bomb_run: object.state */
enum
{
	BURNS_BOMB_FALL = 0,
	BURNS_BOMB_FUSE = 1,
	BURNS_BOMB_BLAST = 2,
	BURNS_BOMB_PART_VANISH = 3,
};

/* burns_shot_run: object.state */
enum
{
	BURNS_SHOT_ARM = 0,
	BURNS_SHOT_FLY = 1,
	BURNS_SHOT_PART_VANISH = 255,
};

/* mr_burns_run: object.state */
enum
{
	MR_BURNS_APPEAR = 0,
	MR_BURNS_WAIT_FOR_BLOW = 1,
	MR_BURNS_BEATEN = 2,
	MR_BURNS_RELEASE_MAGGIE = 3,
	MR_BURNS_SEE_MAGGIE = 4,
	MR_BURNS_DONE = 5,
};

/* stage_8_boss_fight: object.stage_8_boss.phases_left */
enum
{
	STAGE_8_BOSS_PHASE_3 = 0,
	STAGE_8_BOSS_PHASE_2 = 1,
	STAGE_8_BOSS_PHASE_1 = 2,
};

/* burns_robot_final_defeat: object.burns_robot.step */
enum
{
	BURNS_ROBOT_DROP_MAGGIE = 0,
	BURNS_ROBOT_WALK_TO_MAGGIE = 1,
	BURNS_ROBOT_STOP_AT_MAGGIE = 2,
	BURNS_ROBOT_LET_BURNS_OUT = 3,
	BURNS_ROBOT_LEAVE = 4,
};

/* burns_robot_form_3_broken: object.burns_robot.step */
enum
{
	BURNS_ROBOT_START_BREAKING = 0,
	BURNS_ROBOT_SHED_FORM_3 = 1,
};

/* burns_robot_form_2_broken: object.burns_robot.step */
enum
{
	BURNS_ROBOT_SHED_FORM_2 = 1,
};

/* burns_robot_form_1_broken: object.burns_robot.step */
enum
{
	BURNS_ROBOT_BROKEN_SHAKE = 0,
	BURNS_ROBOT_BROKEN_CRY = 1,
	BURNS_ROBOT_SHED_FORM_1 = 2,
	BURNS_ROBOT_FALL_DOWN = 3,
	BURNS_ROBOT_LIE_BROKEN = 4,
	BURNS_ROBOT_RISE_AS_NEXT_FORM = 5,
	BURNS_ROBOT_START_FORM = 6,
};

/* burns_robot_form_0_broken: object.burns_robot.step */
enum
{
	BURNS_ROBOT_SHED_FORM_0 = 2,
};

/* burns_robot_hurt: object.burns_robot.step */
enum
{
	BURNS_ROBOT_HURT_FLASH = 0,
	BURNS_ROBOT_HURT_END = 1,
};

/* burns_robot_entrance: object.burns_robot.step */
enum
{
	BURNS_ROBOT_PLACE = 0,
	BURNS_ROBOT_WAIT_FOR_STORY = 1,
	BURNS_ROBOT_APPEAR = 2,
	BURNS_ROBOT_STEP_UP = 3,
	BURNS_ROBOT_SPEAK = 4,
	BURNS_ROBOT_TOSS_PART = 5,
	BURNS_ROBOT_START_FIGHT = 6,
	BURNS_ROBOT_READY = 7,
};

/* burns_robot_swing: object.burns_robot.step */
enum
{
	BURNS_ROBOT_STOP_AND_WIND_UP = 0,
	BURNS_ROBOT_SWING_HIT = 1,
	BURNS_ROBOT_SWING_WALK_ON = 2,
};

/* burns_robot_volley: object.burns_robot.step */
enum
{
	BURNS_ROBOT_FIRE_SHOT = 1,
	BURNS_ROBOT_VOLLEY_NEXT = 2,
	BURNS_ROBOT_VOLLEY_END = 3,
};

/* burns_robot_lunge: object.burns_robot.step */
enum
{
	BURNS_ROBOT_SLOW_DOWN_STEP = 0,
	BURNS_ROBOT_WIND_UP = 1,
	BURNS_ROBOT_LUNGE_SWING_HIT = 2,
	BURNS_ROBOT_LUNGE_WALK_ON = 3,
};

/* burns_robot_part_attack: object.burns_robot.step */
enum
{
	BURNS_ROBOT_PART_ATTACK_START = 0,
	BURNS_ROBOT_PART_ATTACK_RAISE = 1,
	BURNS_ROBOT_PART_ATTACK_HOLD = 2,
	BURNS_ROBOT_PART_ATTACK_CARRY = 3,
};

/* burns_robot_lob_bombs: object.burns_robot.step */
enum
{
	BURNS_ROBOT_LOB_AIM = 0,
	BURNS_ROBOT_LOB_THROW = 1,
	BURNS_ROBOT_LOB_RECOVER = 2,
	BURNS_ROBOT_LOB_END = 3,
};

/* burns_robot_gloat: object.burns_robot.step */
enum
{
	BURNS_ROBOT_GLOAT_UNTIL_PLAYER = 0,
	BURNS_ROBOT_GLOAT_END = 1,
};

/* football_player: object.football_player.phase */
enum
{
	FOOTBALL_PLAYER_START = 0,
	FOOTBALL_PLAYER_WAIT_CUE = 1,
	FOOTBALL_PLAYER_STAND = 2,
	FOOTBALL_PLAYER_RUN_AT_TARGET = 3,
	FOOTBALL_PLAYER_WANDER = 4,
	FOOTBALL_PLAYER_APPEAR = 5,
	FOOTBALL_PLAYER_READY = 6,
	FOOTBALL_PLAYER_TACKLE = 7,
	FOOTBALL_PLAYER_REST = 8,
	FOOTBALL_PLAYER_THROW = 9,
	FOOTBALL_PLAYER_THROWING = 10,
	FOOTBALL_PLAYER_CHARGE_WINDUP = 11,
	FOOTBALL_PLAYER_CHARGE = 12,
	FOOTBALL_PLAYER_HURT_POSE = 13,
	FOOTBALL_PLAYER_HURT_POSE_WAIT = 14,
	FOOTBALL_PLAYER_FLINCH = 15,
	FOOTBALL_PLAYER_KNOCKED_BACK = 16,
	FOOTBALL_PLAYER_KNOCKED_OUT = 17,
	FOOTBALL_PLAYER_DEFEATED = 18,
	FOOTBALL_PLAYER_STAND_2 = 19,
	FOOTBALL_PLAYER_START_TACKLE = 20,
};

/* bear: object.bear.phase */
enum
{
	BEAR_START = 0,
	BEAR_WAIT_ENTRANCE = 1,
	BEAR_STIR = 2,
	BEAR_BREAK_OUT = 3,
	BEAR_STEP_OUT = 4,
	BEAR_ROAR = 5,
	BEAR_CHOOSE_TARGET = 6,
	BEAR_WALK = 7,
	BEAR_SWIPE = 8,
	BEAR_START_CHARGE = 9,
	BEAR_CHARGE = 10,
	BEAR_RECOVER = 11,
	BEAR_KNOCKED_DOWN = 12,
	BEAR_CHANGE = 13,
	BEAR_CHANGED = 14,
	BEAR_LONG_GET_UP = 15,
	BEAR_GET_UP = 16,
	BEAR_ATTACK_WAIT = 17,
	BEAR_RECOVER_2 = 18,
	BEAR_DEFEATED = 19,
};

/* hurry_up: object.hurry_up.step */
enum
{
	HURRY_UP_ENTER = 0,
	HURRY_UP_ENTER_2 = 1,
	HURRY_UP_ENTER_3 = 2,
	HURRY_UP_NEXT_PLAYER = 3,
	HURRY_UP_NEXT_PLAYER_2 = 4,
	HURRY_UP_GO_TO_PLAYER = 5,
	HURRY_UP_HIT = 6,
	HURRY_UP_VANISH = 7,
};

/* stage_3_boss: object.stage_3_boss.phase */
enum
{
	STAGE_3_BOSS_START = 0,
	STAGE_3_BOSS_ENTER = 1,
	STAGE_3_BOSS_ARRIVE = 2,
	STAGE_3_BOSS_WAIT = 3,
	STAGE_3_BOSS_WALK = 4,
	STAGE_3_BOSS_LEAP = 5,
	STAGE_3_BOSS_ATTACK = 6,
	STAGE_3_BOSS_STRIKE = 7,
	STAGE_3_BOSS_FOLLOW_UP = 8,
	STAGE_3_BOSS_REACH_PARTNER = 9,
	STAGE_3_BOSS_FOLLOW_PARTNER = 10,
	STAGE_3_BOSS_JOIN = 11,
	STAGE_3_BOSS_JUMP_ON = 12,
	STAGE_3_BOSS_TOGETHER = 13,
	STAGE_3_BOSS_STRIKE_2 = 14,
	STAGE_3_BOSS_PARTNER_READY = 15,
	STAGE_3_BOSS_PAUSE = 16,
	STAGE_3_BOSS_FLINCH = 17,
	STAGE_3_BOSS_KNOCKED = 18,
	STAGE_3_BOSS_DOWN = 19,
	STAGE_3_BOSS_DEFEATED = 20,
	STAGE_3_BOSS_PUSH = 21,
};

/* marge_cloud: object.marge_cloud.phase */
enum
{
	MARGE_CLOUD_START = 0,
	MARGE_CLOUD_WAIT_FOR_PLAYER = 1,
	MARGE_CLOUD_WANDER = 2,
	MARGE_CLOUD_APPEAR = 3,
	MARGE_CLOUD_WAIT = 4,
	MARGE_CLOUD_WAIT_2 = 5,
	MARGE_CLOUD_LOOK = 6,
	MARGE_CLOUD_WINDUP = 7,
	MARGE_CLOUD_ATTACK = 8,
	MARGE_CLOUD_IDLE = 9,
	MARGE_CLOUD_ACT = 10,
	MARGE_CLOUD_LEAVE = 11,
	MARGE_CLOUD_FLINCH = 12,
	MARGE_CLOUD_VANISH = 13,
};

/* scripted_object_run_script: what it is asked for */
enum
{
	SCRIPTED_OBJECT_SET_ATTRIBUTES = 0,
	SCRIPTED_OBJECT_WAIT = 1,
	SCRIPTED_OBJECT_END = 2,
	SCRIPTED_OBJECT_SET_KIND = 3,
	SCRIPTED_OBJECT_SET_ANIMATION = 4,
	SCRIPTED_OBJECT_SET_PLACE = 5,
	SCRIPTED_OBJECT_SET_SPEEDS = 6,
	SCRIPTED_OBJECT_SET_ACCELERATIONS = 7,
	SCRIPTED_OBJECT_TOGGLE_AIRBORNE = 8,
	SCRIPTED_OBJECT_SET_SHADOW = 9,
	SCRIPTED_OBJECT_WAIT_LANDING = 10,
	SCRIPTED_OBJECT_PLAY_SOUND = 11,
	SCRIPTED_OBJECT_SET_ZOOM = 12,
	SCRIPTED_OBJECT_SET_ZOOM_STEP = 13,
	SCRIPTED_OBJECT_STOP = 14,
	SCRIPTED_OBJECT_WAIT_X = 15,
};

/* story_actor_next_operation: what it is asked for */
enum
{
	STORY_ACTOR_SET_KIND = 0,
	STORY_ACTOR_SET_ANIMATION = 1,
	STORY_ACTOR_SET_PLACE = 2,
	STORY_ACTOR_SET_SPEEDS = 3,
	STORY_ACTOR_SET_ACCELERATIONS = 4,
	STORY_ACTOR_WALK_TO = 5,
	STORY_ACTOR_PUT_IN = 6,
	STORY_ACTOR_WAIT = 7,
	STORY_ACTOR_SET_ACCELERATIONS_XY = 8,
	STORY_ACTOR_LINE_UP_PLAYERS = 9,
	STORY_ACTOR_SET_HIT_BOX = 10,
	STORY_ACTOR_PLAY_SOUND = 11,
	STORY_ACTOR_HALT = 12,
	STORY_ACTOR_SET_ATTRIBUTES = 13,
	STORY_ACTOR_TOGGLE_AIRBORNE = 14,
	STORY_ACTOR_WALK_TO_PARTNER = 15,
	STORY_ACTOR_WAIT_FOR_OBJECT = 16,
	STORY_ACTOR_WAIT_FOR_PLAYERS = 17,
	STORY_ACTOR_RANDOM_PLAYER_FACES = 18,
	STORY_ACTOR_SET_PLAYERS_ANIMATION = 19,
	STORY_ACTOR_FACE_OBJECT = 20,
	STORY_ACTOR_WAIT_FOR_HEIGHT = 21,
	STORY_ACTOR_PUT_IN_CHILD = 22,
	STORY_ACTOR_WAIT_FOR_CAMERA = 23,
	STORY_ACTOR_SET_VARIABLE = 24,
	STORY_ACTOR_DROP_PLAYERS_HELD = 25,
	STORY_ACTOR_WALK_TO_WITHOUT_TURNING = 26,
	STORY_ACTOR_WAIT_FOR_X = 27,
	STORY_ACTOR_PLACE_PLAYERS = 28,
	STORY_ACTOR_START_ABSENT_PLAYERS = 29,
	STORY_ACTOR_PLAY_KIND_SOUND = 30,
	STORY_ACTOR_WAIT_FOR_FLOOR = 31,
	STORY_ACTOR_PLAY_SOUND_IF_PLAYER = 32,
	STORY_ACTOR_PLAYER_SPEAKS = 33,
	STORY_ACTOR_TOGGLE_REPEAT_SOUND = 34,
	STORY_ACTOR_TOGGLE_FLAG = 35,
	STORY_ACTOR_WAIT_OR_PRESSES = 36,
	STORY_ACTOR_STOP = 37,
};

/* player_second_sprite_run: object.parameter */
enum
{
	PLAYER_UPDATE_CLASS = 0,
	PLAYER_SECOND_SPRITE_BALLOON = 1,
	PLAYER_SECOND_SPRITE_START_BALLOON = 2,
	PLAYER_SECOND_SPRITE_BLINK = 3,
	PLAYER_SECOND_SPRITE_PROMPT = 4,
	PLAYER_SECOND_SPRITE_START_PROMPT = 5,
	PLAYER_SECOND_SPRITE_WAIT_ANIMATION = 6,
	PLAYER_SECOND_SPRITE_FLY = 7,
	PLAYER_SECOND_SPRITE_THROW_FAST = 8,
	PLAYER_SECOND_SPRITE_FALL = 9,
	PLAYER_SECOND_SPRITE_THROW_SLOW = 10,
	PLAYER_UPDATE_CLASS_2 = 11,
	PLAYER_SECOND_SPRITE_OVERHEAD = 12,
	PLAYER_SECOND_SPRITE_OFF = 13,
};

/* attract_opening: ram.step_phase */
enum
{
	ATTRACT_OPENING_START = 0,
	ATTRACT_OPENING_ZOOM = 1,
};

/* attract_opening_end: ram.step_phase */
enum
{
	ATTRACT_OPENING_END_START = 0,
	ATTRACT_OPENING_END_SCROLL = 1,
	ATTRACT_OPENING_END_WAIT = 2,
};

/* attract_bart: ram.step_phase */
enum
{
	ATTRACT_BART_SCENE_START = 0,
	ATTRACT_BART_SCENE_MOVE = 1,
	ATTRACT_BART_SCENE_WAIT = 2,
	ATTRACT_BART_PROFILE_START = 3,
	ATTRACT_BART_PROFILE_TYPE = 4,
	ATTRACT_BART_PROFILE_END = 5,
};

/* attract_homer: ram.step_phase */
enum
{
	ATTRACT_HOMER_SCENE_START = 0,
	ATTRACT_HOMER_SCENE_WAIT = 1,
	ATTRACT_HOMER_SCENE_END = 2,
	ATTRACT_HOMER_PROFILE_START = 3,
	ATTRACT_HOMER_PROFILE_TYPE = 4,
	ATTRACT_HOMER_PROFILE_END = 5,
};

/* attract_lisa: ram.step_phase */
enum
{
	ATTRACT_LISA_SCENE_START = 0,
	ATTRACT_LISA_SCENE_WALK = 1,
	ATTRACT_LISA_SCENE_PLAY = 2,
	ATTRACT_LISA_PROFILE_START = 3,
	ATTRACT_LISA_PROFILE_TYPE = 4,
	ATTRACT_LISA_PROFILE_END = 5,
};

/* attract_marge: ram.step_phase */
enum
{
	ATTRACT_MARGE_SCENE_START = 0,
	ATTRACT_MARGE_SCENE_WAIT = 1,
	ATTRACT_MARGE_SCENE_POSE = 2,
	ATTRACT_MARGE_SCENE_END = 3,
	ATTRACT_MARGE_PROFILE_START = 4,
	ATTRACT_MARGE_PROFILE_TYPE = 5,
	ATTRACT_MARGE_PROFILE_END = 6,
};

/* attract_leap: ram.step_phase */
enum
{
	ATTRACT_LEAP_START = 0,
	ATTRACT_LEAP_RISE = 1,
	ATTRACT_LEAP_FALL = 2,
	ATTRACT_LEAP_LAND = 3,
	ATTRACT_LEAP_END = 4,
};

/* attract_last_screen: ram.step_phase */
enum
{
	ATTRACT_LAST_SCREEN_START = 0,
	ATTRACT_LAST_SCREEN_WAIT = 1,
};

/* attract_profile_move: object.attract_profile.move_step */
enum
{
	ATTRACT_PROFILE_MOVE_OUT = 0,
	ATTRACT_PROFILE_MOVE_STOP = 1,
	ATTRACT_PROFILE_MOVE_PAUSE = 2,
	ATTRACT_PROFILE_MOVE_BACK = 3,
	ATTRACT_PROFILE_MOVE_STOP_2 = 4,
	ATTRACT_PROFILE_MOVE_DONE = 5,
};

/* test_run_page: ram.test_page */
enum
{
	TEST_EXIT = 0,
	TEST_OPTIONS_PAGE = 8,
	TEST_EXIT_2 = 9,
	TEST_COIN_SETTING_PAGE = 10,
	TEST_PLAYERS_PAGE = 11,
	TEST_PLAYERS_PAGE_2 = 12,
	TEST_DIFFICULTY_PAGE = 13,
	TEST_ATTRACT_SOUND_PAGE = 14,
	TEST_SCREEN_FLIP_PAGE = 15,
	TEST_SOUND_OUTPUT_PAGE = 16,
	TEST_FACTORY_SETTING_PAGE = 17,
	TEST_PREMIUM_START_PAGE = 18,
	TEST_COINAGE_PAGE = 19,
	TEST_PREMIUM_COINS_PAGE = 20,
	TEST_PREMIUM_COINAGE_PAGE = 21,
	TEST_MENU_OPEN = 22,
};

/* game_start_portraits: ram.step_subphase */
enum
{
	GAME_START_DRAW_PORTRAITS = 0,
	GAME_START_RUN_PORTRAITS = 1,
};

/* test_options_page: ram.test_page_step */
enum
{
	TEST_OPTIONS_OPEN = 0,
	TEST_MENU_UPDATE = 1,
};

/* test_choose_setting: ram.test_page_step */
enum
{
	TEST_CHOOSE_SETTING_OPEN = 0,
	TEST_CHOOSE_SETTING_RUN = 1,
};

/* test_factory_setting_page: ram.test_page_step */
enum
{
	TEST_FACTORY_SETTING_APPLY = 0,
	TEST_FACTORY_SETTING_WAIT = 1,
};

/* portrait_run: object.portrait.step */
enum
{
	PORTRAIT_START = 0,
	PORTRAIT_WAIT_JOIN = 1,
	PORTRAIT_WAIT = 2,
	PORTRAIT_COME_ALIVE = 3,
	PORTRAIT_BLINK_NOW_AND_THEN = 4,
	PORTRAIT_WAIT_ANIMATION = 5,
};

/* enemy_react_with_pits: object.action */
enum
{
	ENEMY_FLINCH_FROM_BEHIND = 0,
	ENEMY_FLINCH_HARD = 1,
	ENEMY_KNOCKED_FORWARD = 2,
	ENEMY_KNOCKED_BACK = 3,
	ENEMY_GET_UP = 4,
	ENEMY_DIE = 5,
	ENEMY_DROP = 6,
	ENEMY_SENT_FLYING = 7,
	ENEMY_SPIN_BACKWARD = 8,
	ENEMY_FLINCH = 9,
	ENEMY_DEFEATED_FORWARD = 10,
	ENEMY_DEFEATED_BACKWARD = 11,
	ENEMY_PIT = 12,
};

/* enemy_hurt: object.action_step */
enum
{
	ENEMY_HURT_START = 0,
	ENEMY_HURT_RECOVER = 1,
	ENEMY_HURT_FALL_DEFEATED = 2,
	ENEMY_HURT_LIE_DEFEATED = 3,
	ENEMY_HURT_VANISH = 4,
	ENEMY_HURT_FALL = 5,
	ENEMY_HURT_GET_UP = 6,
};

/* boot: what it is asked for */
enum
{
	JOB_CLEAR_SCREEN = 0,
	JOB_PRINT_GAME_TEXT = 1,
	JOB_SET_TEXT_COLOUR = 2,
	JOB_ADD_MARGE_SCORE = 3,
	JOB_ADD_HOMER_SCORE = 4,
	JOB_ADD_BART_SCORE = 5,
	JOB_ADD_LISA_SCORE = 6,
	JOB_NONE = 7,
	JOB_NONE_2 = 8,
	JOB_NONE_3 = 9,
	JOB_NONE_4 = 10,
	JOB_NONE_5 = 11,
	JOB_NONE_6 = 12,
	JOB_NONE_7 = 13,
	JOB_NONE_8 = 14,
	JOB_NONE_9 = 15,
};

/* test_mode: ram.mode_step */
enum
{
	TEST_MODE_START = 0,
	TEST_MODE_RUN = 1,
};

/* job_clear_screen: queued_job.job */
enum
{
	JOB_CLEAR_ALL_LAYERS = 0,
	JOB_CLEAR_TEXT_LAYER = 1,
	JOB_CLEAR_LAYER_A = 2,
	JOB_CLEAR_LAYER_B = 3,
};

/* attract: ram.mode_step */
enum
{
	ATTRACT_OPENING_SCENE = 0,
	ATTRACT_DEMO = 1,
	ATTRACT_TITLE = 2,
	ATTRACT_HIGH_SCORES = 3,
	ATTRACT_WARNING = 4,
	ATTRACT_COIN_TITLE = 5,
};

/* attract_opening_scene: ram.mode_phase */
enum
{
	ATTRACT_CLEAR_SCREEN = 0,
	ATTRACT_WAIT_CLEAR = 1,
	ATTRACT_OPENING_RUN = 2,
	ATTRACT_NEXT_SCENE = 3,
};

/* attract_opening_run: ram.game_step */
enum
{
	ATTRACT_OPENING = 0,
	ATTRACT_OPENING_END = 1,
	ATTRACT_BART = 2,
	ATTRACT_HOMER = 3,
	ATTRACT_LISA = 4,
	ATTRACT_MARGE = 5,
	ATTRACT_LEAP = 6,
	ATTRACT_LAST_SCREEN = 7,
};

/* attract_title: ram.mode_phase */
enum
{
	ATTRACT_TITLE_CLEAR = 0,
	ATTRACT_TITLE_WAIT = 1,
	TITLE_SHOW_NOTICES = 2,
	TITLE_END = 3,
};

/* attract_demo: ram.mode_phase */
enum
{
	DEMO_START = 0,
	DEMO_PLAY = 1,
};

/* attract_high_scores: ram.mode_phase */
enum
{
	HIGH_SCORES_START = 0,
	HIGH_SCORES_DRAW_BACKGROUND = 1,
	HIGH_SCORES_SHOW = 2,
	HIGH_SCORES_CLOSE = 3,
};

/* high_scores_show: ram.game_step */
enum
{
	HIGH_SCORES_SET_UP = 0,
	HIGH_SCORES_SHOW_FIRST = 1,
	HIGH_SCORES_WAVE_OUT = 2,
	HIGH_SCORES_CLEAR_SPRITES = 3,
	HIGH_SCORES_SHOW_SECOND = 4,
	HIGH_SCORES_WAVE_OUT_2 = 5,
	HIGH_SCORES_FADE_OUT = 6,
	HIGH_SCORES_END = 7,
};

/* attract_warning: ram.mode_phase */
enum
{
	WARNING_SKIP = 0,
	WARNING_FIRST_PAGE = 1,
	WARNING_SECOND_PAGE = 2,
	WARNING_END = 3,
};

/* attract_coin_title: ram.mode_phase */
enum
{
	COIN_TITLE_START = 0,
	COIN_TITLE_DRAW = 1,
	COIN_TITLE_BLINK = 2,
};

/* game_mode_frame: ram.mode_phase */
enum
{
	GAME_START_PHASE = 0,
	GAME_RUN_STEP = 1,
	GAME_CONTINUE_PHASE = 2,
	GAME_OVER_PHASE = 3,
	NAME_ENTRY_PHASE = 4,
};

/* game_start_phase: ram.game_step */
enum
{
	GAME_START_CLEAR = 0,
	GAME_START_PALETTES = 1,
};

/* stage_scroll: ram.game_step */
enum
{
	STEP_PORTRAITS = 0,
	STEP_STORY_1 = 1,
	STEP_STAGE_1 = 2,
	STEP_BONUS_1 = 3,
	STEP_STAGE_2 = 4,
	STEP_STORY_2 = 5,
	STEP_STAGE_3_FOREST = 6,
	STEP_STAGE_3_CEMETERY = 7,
	STEP_STAGE_4 = 8,
	STEP_STAGE_5 = 9,
	STEP_STORY_3 = 10,
	STEP_STAGE_6 = 11,
	STEP_BONUS_2 = 12,
	STEP_STAGE_7 = 13,
	STEP_STORY_4 = 14,
	STEP_STAGE_8 = 15,
	STEP_ENDING = 16,
};

/* step_portraits: ram.step_phase */
enum
{
	PORTRAITS_START = 0,
	PORTRAITS_RUN = 1,
	PORTRAITS_WAIT = 2,
};

/* step_story_1: ram.step_phase */
enum
{
	STORY_1_START = 0,
	STORY_1_WAIT_LAYERS = 1,
	STORY_1_RUN = 2,
};

/* step_stage_1: ram.step_phase */
enum
{
	STAGE_1_SETUP = 0,
	STAGE_1_TITLE = 1,
	STAGE_1_BEGIN = 2,
	STAGE_1_OPENING = 3,
	STAGE_1_PLAY = 4,
	STAGE_1_OVER = 5,
	STAGE_1_EXIT = 6,
	STAGE_1_END_PHASE = 7,
};

/* step_bonus_1: ram.step_phase */
enum
{
	BONUS_1_SETUP = 0,
	BONUS_1_DRAW = 1,
	BONUS_1_INTRO_PHASE = 2,
	BONUS_1_RUN = 3,
	BONUS_1_END_PHASE = 4,
};

/* step_stage_2: ram.step_phase */
enum
{
	STAGE_2_SETUP = 0,
	STAGE_2_TITLE = 1,
	STAGE_2_BEGIN = 2,
	STAGE_2_OPENING = 3,
	STAGE_2_PLAY = 4,
	STAGE_2_AFTER_BOSS = 5,
	STAGE_2_CLOSING_SCENE = 6,
	STAGE_2_END_PHASE = 7,
};

/* step_stage_3_forest: ram.step_phase */
enum
{
	STAGE_3_FOREST_SETUP = 0,
	STAGE_3_FOREST_TITLE = 1,
	STAGE_3_FOREST_BEGIN = 2,
	STAGE_3_FOREST_OPENING = 3,
	STAGE_3_FOREST_PLAY = 4,
	STAGE_3_FOREST_CLEARED = 5,
	STAGE_3_FOREST_OVER = 6,
	STAGE_3_FOREST_EXIT = 7,
	STAGE_3_FOREST_END_PHASE = 8,
};

/* step_stage_3_cemetery: ram.step_phase */
enum
{
	STAGE_3_CEMETERY_SETUP = 0,
	STAGE_3_CEMETERY_BEGIN = 1,
	STAGE_3_CEMETERY_OPENING = 2,
	STAGE_3_CEMETERY_PLAY = 3,
	STAGE_3_CEMETERY_OVER = 4,
	STAGE_3_CEMETERY_EXIT = 5,
	STAGE_3_CEMETERY_END_PHASE = 6,
};

/* step_stage_4: ram.step_phase */
enum
{
	STAGE_4_SETUP = 0,
	STAGE_4_TITLE = 1,
	STAGE_4_BEGIN = 2,
	STAGE_4_OPENING = 3,
	STAGE_4_PLAY = 4,
	STAGE_4_OVER = 5,
	STAGE_4_EXIT = 6,
	STAGE_4_END_PHASE = 7,
};

/* step_stage_5: ram.step_phase */
enum
{
	STAGE_5_SETUP = 0,
	STAGE_5_TITLE = 1,
	STAGE_5_BEGIN = 2,
	STAGE_5_OPENING = 3,
	STAGE_5_PLAY = 4,
	STAGE_5_OVER = 5,
	STAGE_5_EXIT = 6,
	STAGE_5_CLOSING_SCENE = 7,
	STAGE_5_END_PHASE = 8,
};

/* step_stage_6: ram.step_phase */
enum
{
	STAGE_6_SETUP = 0,
	STAGE_6_TITLE = 1,
	STAGE_6_BEGIN = 2,
	STAGE_6_OPENING = 3,
	STAGE_6_PLAY = 4,
	STAGE_6_OVER = 5,
	STAGE_6_EXIT = 6,
	STAGE_6_CLOSING_SCENE = 7,
	STAGE_6_END_PHASE = 8,
};

/* step_bonus_2: ram.step_phase */
enum
{
	BONUS_2_SETUP = 0,
	BONUS_2_DRAW = 1,
	BONUS_2_INTRO_PHASE = 2,
	BONUS_2_RUN = 3,
	BONUS_2_WAIT = 4,
	BONUS_2_END_PHASE = 5,
};

/* step_stage_7: ram.step_phase */
enum
{
	STAGE_7_SETUP = 0,
	STAGE_7_TITLE = 1,
	STAGE_7_BEGIN = 2,
	STAGE_7_OPENING = 3,
	STAGE_7_PLAY = 4,
	STAGE_7_OVER = 5,
	STAGE_7_EXIT = 6,
	STAGE_7_CLOSING_SCENE = 7,
	STAGE_7_END_PHASE = 8,
};

/* step_stage_8: ram.step_phase */
enum
{
	STAGE_8_SETUP = 0,
	STAGE_8_TITLE = 1,
	STAGE_8_ENTRANCE = 2,
	STAGE_8_BEGIN = 3,
	STAGE_8_OPENING = 4,
	STAGE_8_PLAY = 5,
	STAGE_8_FIRST_PART_EXIT = 6,
	STAGE_8_STORY = 7,
	STAGE_8_ROBOT_ENTRANCE = 8,
	STAGE_8_FINAL_FIGHT = 9,
	STAGE_8_OVER = 10,
	STAGE_8_EXIT = 11,
	STAGE_8_CLOSING_SCENE = 12,
	STAGE_8_OBJECTS_WAIT = 13,
	STAGE_8_END_PHASE = 14,
};

/* step_ending: ram.step_phase */
enum
{
	ENDING_SETUP = 0,
	ENDING_RUN = 1,
	ENDING_END = 2,
};

/* game_over_phase: ram.game_step */
enum
{
	GAME_OVER_START = 0,
	GAME_OVER_SHOW = 1,
	GAME_OVER_WAIT = 2,
};

/* name_entry_phase: ram.game_step */
enum
{
	NAME_ENTRY_START = 0,
	NAME_ENTRY_RUN = 1,
	NAME_ENTRY_END = 2,
};

/* update_players: byte_variable.value */
enum
{
	PLAYER_OUT = 0,
	PLAYER_JOIN = 1,
	PLAYER_PLAYING = 2,
	PLAYER_CONTINUE_COUNTDOWN = 3,
	PLAYER_GAME_OVER = 4,
	PLAYER_JOIN_AGAIN = 5,
};

/* run_palette_jobs: palette_job.kind */
enum
{
	PALETTE_JOB_NONE = 0,
	PALETTE_JOB_LOAD_SETS = 1,
	PALETTE_JOB_EFFECT = 2,
	PALETTE_JOB_BACKGROUND_COLOUR = 3,
	PALETTE_JOB_DARKEN = 4,
	PALETTE_JOB_BRIGHTEN = 5,
	PALETTE_JOB_WHITE_FLASH = 6,
	PALETTE_JOB_CLEAR = 7,
};

/* palette_job_effect: palette_job.effect.direction */
enum
{
	PALETTE_EFFECT_FORWARD = 0,
	PALETTE_EFFECT_BACKWARD = 1,
};

/* palette_effect_command: what it is asked for */
enum
{
	PALETTE_EFFECT_STOP = 0,
	PALETTE_EFFECT_REVERSE = 1,
	PALETTE_EFFECT_REPEAT = 2,
};

/* palette_job_fade: ram.palette_fade_brightens */
enum
{
	DARKEN_COLOUR = 0,
	BRIGHTEN_COLOUR = 1,
};

/* draw_scrolled_layer_edges: what it is asked for */
enum
{
	DRAW_FLOOR_MAP_COLUMN = 0,
	DRAW_LAYER_B_COLUMN = 1,
	DRAW_LAYER_A_COLUMN = 2,
	DRAW_FLOOR_MAP_COLUMN_2 = 3,
};

/* draw_scrolled_layer_edges: what it is asked for */
enum
{
	DRAW_FLOOR_MAP_ROW = 0,
	DRAW_LAYER_B_ROW = 1,
	DRAW_LAYER_A_ROW = 2,
	DRAW_FLOOR_MAP_ROW_2 = 3,
};

/* find_map_block: ram.map_layer */
enum
{
	FIND_LAYER_A_BLOCK = 0,
	FIND_LAYER_B_BLOCK = 1,
};

/* run_enemies: object.type */
enum
{
	ENEMY_TYPE_GOON = 0,
	ENEMY_TYPE_HAT_GOON = 1,
	ENEMY_TYPE_FIREMAN_GOON = 2,
	ENEMY_TYPE_GOON_CLOSE_GRABBER = 3,
	ENEMY_TYPE_NOTHING = 4,
	ENEMY_TYPE_KRUSTY_BALLOON = 5,
	ENEMY_TYPE_HAT_GOON_WAITING = 6,
	ENEMY_TYPE_ONE_EARED_RABBIT = 7,
	ENEMY_TYPE_UMBRELLA_GOON_FLOAT_DOWN = 8,
	ENEMY_TYPE_CLOWN_ON_BALL = 9,
	ENEMY_TYPE_UMBRELLA_GOON = 10,
	ENEMY_TYPE_BEAR_PART = 11,
	ENEMY_TYPE_GOON_STRIKER = 12,
	ENEMY_TYPE_SHOVEL_GOON = 13,
	ENEMY_TYPE_FAT_GOON = 14,
	ENEMY_TYPE_MALLET_GOON = 15,
	ENEMY_TYPE_ZOMBIE = 16,
	ENEMY_TYPE_GHOST_ON_ROPE = 17,
	ENEMY_TYPE_FAT_GOON_THROWER = 18,
	ENEMY_TYPE_FAT_GOON_DROP = 19,
	ENEMY_TYPE_GRABBING_ZOMBIE = 20,
	ENEMY_TYPE_GOON_WALK_IN = 21,
	ENEMY_TYPE_GOON_STEP_OUT = 22,
	ENEMY_TYPE_GOON_RUN_IN = 23,
	ENEMY_TYPE_HAT_GOON_JUMP_IN = 24,
	ENEMY_TYPE_FOOTBALL_PLAYER = 25,
	ENEMY_TYPE_TEACUP_GOON = 26,
	ENEMY_TYPE_SHOVEL_GOON_STEP_OUT = 27,
	ENEMY_TYPE_GOON_FROM_TIMED_LIST = 28,
	ENEMY_TYPE_GOON_DELAYED = 29,
	ENEMY_TYPE_GOON_DROP = 30,
	ENEMY_TYPE_WRESTLER = 31,
	ENEMY_TYPE_BEAR = 32,
	ENEMY_TYPE_WOMAN_IN_GREEN_CARRIER = 33,
	ENEMY_TYPE_BARNEY_BYSTANDER = 34,
	ENEMY_TYPE_WANDERING_ZOMBIE = 35,
	ENEMY_TYPE_BELLY_DANCER_THROWER = 36,
	ENEMY_TYPE_GOON_RUSH_IN = 37,
	ENEMY_TYPE_GOON_FROM_BACK = 38,
	ENEMY_TYPE_HAT_GOON_RUN_ACROSS = 39,
	ENEMY_TYPE_FAT_GOON_WALK_IN = 40,
	ENEMY_TYPE_SHOVEL_GOON_RUSH_IN = 41,
	ENEMY_TYPE_UMBRELLA_GOON_RUSH_IN = 42,
	ENEMY_TYPE_GOON_DESCENT = 43,
	ENEMY_TYPE_FAT_GOON_DELAYED = 44,
	ENEMY_TYPE_FAT_GOON_FROM_BACK = 45,
	ENEMY_TYPE_GOON_BOMB_RUN_IN = 46,
	ENEMY_TYPE_LUMBERJACK = 47,
	ENEMY_TYPE_ROBOT = 48,
	ENEMY_TYPE_GORILLA = 49,
	ENEMY_TYPE_NINJA = 50,
	ENEMY_TYPE_NINJA_FIGHTER = 51,
	ENEMY_TYPE_GOON_STRIKER_RUSH_IN = 52,
	ENEMY_TYPE_FAT_GOON_DESCENT = 53,
	ENEMY_TYPE_FAT_GOON_ENTRANCE = 54,
	ENEMY_TYPE_STAGE_7_BOSS = 55,
	ENEMY_TYPE_FAT_GOON_ENTRANCE_TO_FLOOR = 56,
	ENEMY_TYPE_GOON_WALK_UP = 57,
	ENEMY_TYPE_FAT_GOON_WAITING = 58,
	ENEMY_TYPE_BOMB_GOON = 59,
	ENEMY_TYPE_HAT_GOON_STEP_OUT = 60,
	ENEMY_TYPE_NINJA_THROWER = 61,
	ENEMY_TYPE_STAGE_3_BOSS = 62,
	ENEMY_TYPE_GOON_FROM_SIDE = 63,
	ENEMY_TYPE_UNUSED_WALKING_DONUT = 101,
	ENEMY_TYPE_FAT_GOON_JUMPER = 102,
	ENEMY_TYPE_HAT_GOON_BRAWLER = 103,
	ENEMY_TYPE_SCRIPTED_OBJECT = 104,
	ENEMY_TYPE_POLICE_CAR = 105,
	ENEMY_TYPE_BURNS_HELD_PART = 106,
	ENEMY_TYPE_GOON_KEEPS_AWAY = 107,
	ENEMY_TYPE_BURNS_ROBOT = 108,
	ENEMY_TYPE_CEMETERY_UMBRELLA_GOON = 109,
	ENEMY_TYPE_GOON_STRIKER_JUMP_IN = 110,
	ENEMY_TYPE_FAT_GOON_JUMP_IN = 111,
	ENEMY_TYPE_FAT_GOON_FROM_BELOW = 112,
	ENEMY_TYPE_GOON_FROM_BELOW = 113,
	ENEMY_TYPE_CLOUD_DEVIL = 114,
	ENEMY_TYPE_GOON_JUMP_IN = 115,
	ENEMY_TYPE_GOON_STRIKER_FROM_SIDE = 116,
	ENEMY_TYPE_KNIGHT = 117,
	ENEMY_TYPE_STAGE_8_BOSS = 118,
	ENEMY_TYPE_CHAIN_HOLDER = 119,
	ENEMY_TYPE_DREAMLAND_BOSS = 120,
	ENEMY_TYPE_MARGE_CLOUD = 121,
	ENEMY_TYPE_FAT_GOON_PUNCHER = 122,
	ENEMY_TYPE_FAT_GOON_GRABBER = 123,
	ENEMY_TYPE_FLYING_SAXOPHONE = 124,
	ENEMY_TYPE_DONUT = 125,
	ENEMY_TYPE_DREAMLAND_BOSS_CHAIN_HEAD = 126,
	ENEMY_TYPE_DREAMLAND_BOSS_CHAIN = 127,
};

/* run_list_1_objects: object.type */
enum
{
	OBJECT_TYPE_OBSTACLE = 0,
	OBJECT_TYPE_THROWABLE = 1,
	OBJECT_TYPE_UNUSED_HOMER_OBJECT = 2,
	OBJECT_TYPE_RUNNING_ANIMAL = 3,
	OBJECT_TYPE_FIREMAN_GOON_EFFECT = 4,
	OBJECT_TYPE_PLATFORM_SCENERY = 5,
	OBJECT_TYPE_SHAKING_SCENERY = 6,
	OBJECT_TYPE_FLOOR_BLOCKER = 7,
	OBJECT_TYPE_WOMAN_IN_APRON = 8,
	OBJECT_TYPE_RABBIT = 9,
	OBJECT_TYPE_NOTHING = 10,
	OBJECT_TYPE_SHOP_DOOR = 11,
	OBJECT_TYPE_STREET_DOOR = 12,
	OBJECT_TYPE_GOON_BALLOON = 13,
	OBJECT_TYPE_BEAR_PART = 14,
	OBJECT_TYPE_TEACUP_GOON_RIDE = 15,
	OBJECT_TYPE_SOLID_SCENERY = 17,
	OBJECT_TYPE_CAR_DOORS = 18,
	OBJECT_TYPE_NOTHING_2 = 19,
	OBJECT_TYPE_NOTHING_3 = 20,
	OBJECT_TYPE_RANDOM_POSE_FIGURE = 21,
	OBJECT_TYPE_RISING_SCENERY = 22,
	OBJECT_TYPE_TOSSED_OBSTACLE = 23,
	OBJECT_TYPE_RISING_ZOMBIE = 24,
	OBJECT_TYPE_NOTHING_4 = 25,
	OBJECT_TYPE_POLICE_CAR_DOOR = 26,
	OBJECT_TYPE_CHARGING_SCENERY = 27,
	OBJECT_TYPE_BLUEBIRD = 28,
	OBJECT_TYPE_WALKING_WOMAN_IN_APRON = 29,
	OBJECT_TYPE_STORY_MARKER = 30,
	OBJECT_TYPE_MOES_STREET_SCENERY_DROPPER = 31,
	OBJECT_TYPE_BELLY_DANCER_WATCHER = 32,
	OBJECT_TYPE_MOES_STREET_SCENERY_RISER = 33,
	OBJECT_TYPE_MOE = 34,
	OBJECT_TYPE_SHAKEN_BIT = 35,
	OBJECT_TYPE_NOTHING_5 = 36,
	OBJECT_TYPE_LOOPING_SCENERY = 37,
	OBJECT_TYPE_WOMAN_IN_APRON_DEVICE = 38,
	OBJECT_TYPE_FOOD = 39,
	OBJECT_TYPE_CARRIED_OBSTACLE = 40,
	OBJECT_TYPE_BYSTANDER = 41,
	OBJECT_TYPE_KID_IN_SUNGLASSES = 42,
	OBJECT_TYPE_GORGE_ROCK = 43,
	OBJECT_TYPE_BOULDER = 44,
	OBJECT_TYPE_BOUNCING_THROWABLE = 45,
	OBJECT_TYPE_BIRD_ITEM = 46,
	OBJECT_TYPE_SHAKEN_OBJECT = 47,
	OBJECT_TYPE_GIRL_WITH_FOOD = 48,
	OBJECT_TYPE_KRUSTY_BALLOON_SHOT = 49,
	OBJECT_TYPE_KENT_BROCKMAN = 50,
	OBJECT_TYPE_ROBOT_PIECE = 51,
	OBJECT_TYPE_DESCENT_BALLOON = 52,
	OBJECT_TYPE_BEAR_BOULDER = 53,
	OBJECT_TYPE_BEAR_CHANGE_EFFECT = 54,
	OBJECT_TYPE_STAGE_7_BOSS_HELPER = 55,
	OBJECT_TYPE_GLASS_DOOR = 56,
	OBJECT_TYPE_GOON_LIFT = 57,
	OBJECT_TYPE_GOON_LIFT_PART = 58,
	OBJECT_TYPE_UNUSED_GOON = 59,
	OBJECT_TYPE_CAGED_GORILLA = 60,
	OBJECT_TYPE_PROP = 61,
	OBJECT_TYPE_CAGED_GORILLA_LEAPER = 62,
	OBJECT_TYPE_KRUSTYLAND_BEAR = 63,
	OBJECT_TYPE_MOE_SPAWNER = 93,
	OBJECT_TYPE_DONUT_SHOT = 94,
	OBJECT_TYPE_CEMETERY_OBSTACLE = 95,
	OBJECT_TYPE_HEAVY_OBSTACLE = 96,
	OBJECT_TYPE_TIMED_THROWABLE = 97,
	OBJECT_TYPE_MR_BURNS = 98,
	OBJECT_TYPE_DREAMLAND_BOSS_SHADOW = 99,
	OBJECT_TYPE_BURNS_TOSSED_PART = 100,
	OBJECT_TYPE_BURNS_DEBRIS = 101,
	OBJECT_TYPE_BURNS_DEBRIS_2 = 102,
	OBJECT_TYPE_RESCUED_MAGGIE = 103,
	OBJECT_TYPE_LOOPING_SCENERY_LEAVING = 104,
	OBJECT_TYPE_SCRIPTED_OBJECT = 105,
	OBJECT_TYPE_BOSS_BALL_TRAIL = 106,
	OBJECT_TYPE_BLEEDING_GUMS_MURPHY = 107,
	OBJECT_TYPE_POLICE_CAR = 108,
	OBJECT_TYPE_BOSS_DOOR = 109,
	OBJECT_TYPE_POSTER_PAIR = 110,
	OBJECT_TYPE_POSTER = 111,
	OBJECT_TYPE_CEMETERY_PIECE = 112,
	OBJECT_TYPE_STAGE_8_BOSS_BOMB = 113,
	OBJECT_TYPE_DREAMLAND_OBSTACLE = 114,
	OBJECT_TYPE_FLYING_SAXOPHONE_SHOT = 115,
	OBJECT_TYPE_NOTHING_6 = 116,
	OBJECT_TYPE_ROBOT_SCRAP = 117,
	OBJECT_TYPE_ROBOT_SPARK = 118,
	OBJECT_TYPE_BURGER_EATER = 119,
	OBJECT_TYPE_DRINK_VENDOR = 120,
	OBJECT_TYPE_ITEM_CARRIER = 121,
	OBJECT_TYPE_SIDESHOW_BOB = 122,
	OBJECT_TYPE_BOUNCING_PROP = 123,
	OBJECT_TYPE_ITEM = 124,
	OBJECT_TYPE_KRUSTYLAND_DOOR = 125,
	OBJECT_TYPE_DREAMLAND_BOSS_CHAIN_HEAD = 126,
	OBJECT_TYPE_DREAMLAND_BOSS_CHAIN = 127,
};

/* run_child_objects: object.type */
enum
{
	CHILD_TYPE_NOTHING = 0,
	CHILD_TYPE_BEAR_PART = 1,
	CHILD_TYPE_GOON_HAT = 2,
	CHILD_TYPE_NOTHING_5 = 3,
	CHILD_TYPE_NOTHING_6 = 4,
	CHILD_TYPE_FOOTBALL_THROWN = 5,
	CHILD_TYPE_FOOTBALL_LINE_PIECE = 6,
	CHILD_TYPE_STORY_EXTRA_ACTOR = 7,
	CHILD_TYPE_HURRY_UP = 8,
	CHILD_TYPE_CLOWN_BALL = 9,
	CHILD_TYPE_FIREMAN_GOON_MISSILE = 10,
	CHILD_TYPE_TEACUP_GOON_PIECE = 11,
	CHILD_TYPE_STORY_NOTED_ACTOR = 12,
	CHILD_TYPE_SCENERY_DEBRIS = 13,
	CHILD_TYPE_FOOD_JUMP_OUT = 14,
	CHILD_TYPE_STORY_FOLLOWER = 15,
	CHILD_TYPE_KRUSTY_BALLOON_SHOT = 16,
	CHILD_TYPE_SPARK_SHOT = 17,
	CHILD_TYPE_DROPPED_FOOD = 18,
	CHILD_TYPE_FIREMAN_GOON_EFFECT = 19,
	CHILD_TYPE_STORY_EXTRA_ACTOR_2 = 20,
	CHILD_TYPE_STORY_EXTRA_ACTOR_3 = 21,
	CHILD_TYPE_GOON_BOMB = 22,
	CHILD_TYPE_ROBOT_PART = 23,
	CHILD_TYPE_BUZZING_CHASER = 24,
	CHILD_TYPE_NINJA_STAR = 25,
	CHILD_TYPE_CARRIED_ITEM = 26,
	CHILD_TYPE_BOSS_SPEECH_BALLOON = 28,
	CHILD_TYPE_STAGE_8_BOSS_BOMB = 29,
	CHILD_TYPE_TEACUP_GOON_RIDE_ARM = 30,
	CHILD_TYPE_BOSS_DOOR_STAGE_8 = 31,
	CHILD_TYPE_BOSS_BALL = 32,
	CHILD_TYPE_BURNS_BREAKOUT = 33,
	CHILD_TYPE_NOTHING_2 = 34,
	CHILD_TYPE_NOTHING_3 = 35,
	CHILD_TYPE_NOTHING_4 = 36,
	CHILD_TYPE_BURNS_SHOT = 37,
	CHILD_TYPE_BURNS_BOMB = 38,
	CHILD_TYPE_DREAM_BALL_FLING = 39,
	CHILD_TYPE_LIGHTNING_BOLT = 40,
	CHILD_TYPE_SPEECH_BALLOON = 41,
	CHILD_TYPE_SCRIPTED_OBJECT = 42,
	CHILD_TYPE_DREAMLAND_BOSS_CHAIN_HEAD = 126,
	CHILD_TYPE_DREAMLAND_BOSS_CHAIN = 127,
};

/* run_stage_event: object.type */
enum
{
	STAGE_EVENT_SCROLL_LOCK = 0,
	STAGE_EVENT_ENEMY_WAVES = 1,
	STAGE_EVENT_NOTHING = 2,
	STAGE_EVENT_ACTOR = 3,
	STAGE_EVENT_CLEARED_WAVE = 4,
};

/* enemy_goon_run: object.state */
enum
{
	ENEMY_GOON_ENTER = 0,
	ENEMY_ATTACK = 3,
};

/* enemy_do_move: object.action */
enum
{
	ENEMY_WALK_TO_TARGET = 0,
	ENEMY_LINE_UP_WITH_TARGET = 1,
	ENEMY_KEEP_DISTANCE = 2,
	ENEMY_BACK_OFF = 3,
	ENEMY_STAND_STILL = 4,
	ENEMY_STEP_TOWARD_TARGET = 5,
	ENEMY_CIRCLE_TARGET = 6,
	ENEMY_RUSH_AT_TARGET = 7,
	ENEMY_LINE_UP_AND_PACE = 8,
	ENEMY_WAIT_WHILE_TARGET_DOWN = 9,
	ENEMY_LINE_UP_NEAR_TARGET = 10,
	ENEMY_WANDER = 11,
	ENEMY_WALK_TO_TARGET_SIDE = 12,
	ENEMY_GET_AROUND = 13,
};

/* enemy_attack: object.action */
enum
{
	ATTACK_GOON_WAIT_THEN_STRIKE = 0,
	ATTACK_GOON_WAIT_THEN_STRIKE_2 = 1,
	ATTACK_GOON_QUICK_STRIKE = 2,
	ATTACK_GOON_QUICK_STRIKE_2 = 3,
	ATTACK_GOON_JUMP_ATTACK = 4,
	ATTACK_GOON_JUMP_UP_OR_GRAB = 5,
	ATTACK_HAT_GOON_THROW_HAT = 6,
	ATTACK_GOON_STRIKE_AND_RUN = 7,
	ATTACK_FIREMAN_GOON_THROW = 8,
	ATTACK_FAT_GOON_WALK_UP_STRIKE = 9,
	ATTACK_FAT_GOON_BODY_SLAM = 10,
	ATTACK_FAT_GOON_STRIKE = 11,
	ATTACK_FAT_GOON_REACH_STRIKE = 12,
	ATTACK_FAT_GOON_IDLE_ACTION = 13,
	ATTACK_FAT_GOON_HEAVY_STRIKE = 14,
	ATTACK_GOON_GRAB = 15,
	ATTACK_ONE_EARED_RABBIT_STRIKE = 16,
	ATTACK_UMBRELLA_GOON_STRIKE = 17,
	ATTACK_UMBRELLA_GOON_CHARGE = 18,
	ATTACK_UMBRELLA_GOON_LONG_STRIKE = 19,
	ATTACK_SHOVEL_GOON_STRIKE = 20,
	ATTACK_SHOVEL_GOON_FAR_STRIKE = 21,
	ATTACK_UMBRELLA_GOON_QUICK_STRIKE = 22,
	ATTACK_GOON_DASH_STRIKE = 23,
	ATTACK_GOON_KEEP_DISTANCE = 24,
	ATTACK_NOTHING = 25,
	ATTACK_ZOMBIE_SWIPE = 26,
	ATTACK_BOMB_GOON_THROW = 27,
	ATTACK_CLOWN_ON_BALL_STRIKE = 28,
	ATTACK_ZOMBIE_BURROW = 29,
	ATTACK_CLOWN_ON_BALL_JUMP = 30,
	ATTACK_CLOWN_ON_BALL_CHARGE = 31,
	ATTACK_CLOWN_ON_BALL_PAUSE = 32,
	ATTACK_ZOMBIE_LEAP = 33,
	ATTACK_LUMBERJACK_AXE = 34,
	ATTACK_ROBOT_NEAR_SHOCK = 35,
	ATTACK_ROBOT_FAR_SHOCK = 36,
	ATTACK_ROBOT_PUNCH = 37,
	ATTACK_GORILLA_PUNCH = 38,
	ATTACK_GOON_APPROACH_STRIKE = 39,
	ATTACK_ROBOT_COMBO = 40,
	ATTACK_FAT_GOON_BUMP = 41,
	ATTACK_ROBOT_LAUNCH_PART = 42,
	ATTACK_NINJA_SLASH = 43,
	ATTACK_GORILLA_LEAP = 44,
	ATTACK_NINJA_THROW = 45,
	ATTACK_NINJA_JUMP_ATTACK = 46,
	ATTACK_NINJA_RUSH = 47,
	ATTACK_NINJA_HOP_STRIKE = 48,
	ATTACK_ZOMBIE_GRAB = 49,
	ATTACK_NINJA_VANISH = 50,
	ATTACK_SHOVEL_GOON_CLOSE_STRIKE = 51,
	ATTACK_CLOWN_ON_BALL_HOP = 52,
	ATTACK_GORILLA_BACK_OFF = 53,
	ATTACK_ONE_EARED_RABBIT_STEP_BACK = 54,
	ATTACK_NINJA_CROUCH_STRIKE = 55,
	ATTACK_FAT_GOON_GRAB = 56,
	ATTACK_ROBOT_ADVANCE_SHOCK = 57,
	ATTACK_DONUT_ROLL = 58,
	ATTACK_DONUT_THROW = 59,
	ATTACK_KNIGHT_STRIKE = 60,
	ATTACK_GOON_BACK_OFF = 61,
	ATTACK_FAT_GOON_BACK_OFF = 62,
};

/* enemy_climb: object.action */
enum
{
	ENEMY_CLIMB_UP_FRONT = 0,
	ENEMY_CLIMB_UP_BACK = 1,
	ENEMY_CLIMB_UP_LEFT = 2,
	ENEMY_CLIMB_UP_RIGHT = 3,
	ENEMY_HOP_DOWN_FRONT = 4,
	ENEMY_HOP_DOWN_BACK = 5,
	ENEMY_HOP_DOWN_LEFT = 6,
	ENEMY_HOP_DOWN_RIGHT = 7,
};

/* enemy_climb_up_front: object.action_step */
enum
{
	ENEMY_CLIMB_UP_FRONT_START = 0,
	ENEMY_MOVE_FRONT_UNTIL_LANDED = 1,
	ENEMY_BACK_TO_THINKING_AFTER_WAIT = 2,
};

/* enemy_climb_up_back: object.action_step */
enum
{
	ENEMY_CLIMB_UP_BACK_START = 0,
	ENEMY_MOVE_BACK_UNTIL_LANDED = 1,
};

/* enemy_climb_up_left: object.action_step */
enum
{
	ENEMY_CLIMB_UP_LEFT_START = 0,
	ENEMY_MOVE_LEFT_UNTIL_LANDED = 1,
};

/* enemy_climb_up_right: object.action_step */
enum
{
	ENEMY_CLIMB_UP_RIGHT_START = 0,
	ENEMY_MOVE_RIGHT_UNTIL_LANDED = 1,
};

/* enemy_hop_down_front: object.action_step */
enum
{
	ENEMY_HOP_START = 0,
};

/* enemy_hop_down_back: object.action_step */
enum
{
	ENEMY_HOP_BACK_START = 0,
};

/* enemy_get_around: object.action_step */
enum
{
	ENEMY_GET_AROUND_START = 0,
	ENEMY_GET_AROUND_STEP = 1,
	ENEMY_GO_STRAIGHT = 2,
};

/* enemy_walk_to_target_side: object.action_step */
enum
{
	ENEMY_WALK_START_IN_TURN = 0,
	ENEMY_WALK_TO_TARGET_SIDE_STEP = 1,
};

/* enemy_line_up_near_target: object.action_step */
enum
{
	ENEMY_LINE_UP_NEAR_START = 0,
	ENEMY_LINE_UP_NEAR_IN_DEPTH = 1,
	ENEMY_LINE_UP_NEAR_IN_X = 2,
};

/* enemy_walk_to_target: object.action_step */
enum
{
	ENEMY_WALK_TO_TARGET_STEP = 1,
	ENEMY_WALK_TO_TARGET_LINE_UP_START = 2,
	ENEMY_WALK_TO_TARGET_LINE_UP_IN_DEPTH = 3,
	ENEMY_WALK_TO_TARGET_LINE_UP_IN_X = 4,
	ENEMY_WALK_TO_TARGET_KEEP_DISTANCE_START = 5,
	ENEMY_WALK_TO_TARGET_KEEP_DISTANCE_STEP = 6,
	ENEMY_WALK_TO_TARGET_KEEP_DISTANCE_BACK_OFF = 7,
	ENEMY_WALK_TO_TARGET_KEEP_DISTANCE_CLOSE_IN = 8,
	ENEMY_WALK_TO_TARGET_WAIT_START = 9,
	ENEMY_WALK_TO_TARGET_WAIT_FOR_TARGET_TO_STAND = 10,
	ENEMY_WALK_TO_TARGET_BACK_OFF_START = 11,
	ENEMY_WALK_TO_TARGET_BACK_OFF_STEP = 12,
	ENEMY_WALK_TO_TARGET_WAIT_FOR_TARGET_TO_STAND_2 = 13,
};

/* enemy_line_up_with_target: object.action_step */
enum
{
	ENEMY_LINE_UP_START = 0,
	ENEMY_LINE_UP_IN_DEPTH = 1,
	ENEMY_LINE_UP_WITH_TARGET_IN_X = 2,
};

/* enemy_keep_distance: object.action_step */
enum
{
	ENEMY_KEEP_DISTANCE_START = 0,
	ENEMY_KEEP_DISTANCE_STEP = 1,
	ENEMY_KEEP_DISTANCE_BACK_OFF = 2,
	ENEMY_KEEP_DISTANCE_CLOSE_IN = 3,
};

/* enemy_wait_while_target_down: object.action_step */
enum
{
	ENEMY_WAIT_WHILE_TARGET_DOWN_START = 0,
	ENEMY_WAIT_WHILE_TARGET_DOWN_FOR_TARGET_TO_STAND = 1,
};

/* enemy_back_off: object.action_step */
enum
{
	ENEMY_BACK_OFF_START = 0,
	ENEMY_BACK_OFF_STEP = 1,
	ENEMY_BACK_OFF_WAIT_FOR_TARGET_TO_STAND = 2,
};

/* enemy_step_toward_target: object.action_step */
enum
{
	ENEMY_STEP_TOWARD_TARGET_START = 0,
	ENEMY_STEP_TOWARD_TARGET_STEP = 1,
};

/* enemy_circle_target: object.action_step */
enum
{
	ENEMY_CIRCLE_TARGET_START = 0,
	ENEMY_CIRCLE_TARGET_STEP = 1,
};

/* enemy_wander: object.action_step */
enum
{
	ENEMY_WANDER_START = 0,
	ENEMY_WANDER_WALK = 1,
	ENEMY_WANDER_REST = 2,
};

/* enemy_rush_at_target: object.action_step */
enum
{
	ENEMY_RUSH_START = 0,
	ENEMY_RUSH_STEP = 1,
	ENEMY_RUSH_SLOW_DOWN = 2,
};

/* enemy_line_up_and_pace: object.action_step */
enum
{
	ENEMY_PACE_START = 2,
	ENEMY_PACE_STEP = 3,
	ENEMY_PACE_END = 4,
};

/* enemy_flinch_from_behind: object.action_step */
enum
{
	ENEMY_FLINCH_FROM_BEHIND_START = 0,
	ENEMY_BACK_TO_THINKING_AFTER_ANIMATION = 1,
};

/* enemy_flinch_from_third_move: object.action_step */
enum
{
	ENEMY_FLINCH_HARD_START = 0,
};

/* enemy_flinch_from_first_move: object.action_step */
enum
{
	ENEMY_FLINCH_START = 0,
};

/* enemy_knocked_forward: object.action_step */
enum
{
	ENEMY_KNOCKED_FORWARD_START = 0,
	ENEMY_KNOCKED_FALL = 1,
};

/* enemy_knocked_back: object.action_step */
enum
{
	ENEMY_KNOCKED_BACK_START = 0,
	ENEMY_KNOCKED_BACK_FALL = 1,
	ENEMY_LIE_THEN_GET_UP = 2,
};

/* enemy_get_up: object.action_step */
enum
{
	ENEMY_GET_UP_START = 0,
};

/* enemy_die: object.action_step */
enum
{
	ENEMY_DIE_BLINK = 1,
};

/* enemy_sent_flying: object.action_step */
enum
{
	ENEMY_SENT_FLYING_START = 0,
	ENEMY_SENT_FLYING_STEP = 1,
	ENEMY_SPIN_LAND = 2,
};

/* enemy_spin_backward: object.action_step */
enum
{
	ENEMY_SPIN_BACKWARD_START = 0,
};

/* enemy_defeated_forward: object.action_step */
enum
{
	ENEMY_DEFEATED_SHRINK = 2,
};

/* enemy_pit: object.action_step */
enum
{
	ENEMY_PIT_FALL = 1,
};

/* fireman_goon_effect: object.state */
enum
{
	FIREMAN_GOON_EFFECT_START = 0,
	FIREMAN_GOON_EFFECT_WAIT = 1,
};
/* the colour of an object's sprites, in its attributes, when OBJECT_OWN_COLOUR says it has one */
#define OBJECT_COLOUR 0x0F

/* so many pixels in a speed or in a place with its fraction: they count 256ths of a pixel */
#define PIXELS(n) ((n) * 256)
/* so many pixels a frame in a speed given with its direction: it counts 16ths of a pixel */
#define WALK_PIXELS(n) ((n) * 16)
/* a whole turn, in the directions: 0 is to the right */
#define TURN 256
/* the zoom of what is drawn as big as its picture */
#define NORMAL_SIZE 64

/* the game's structures */
#pragma pack(push, 1)
struct animation_set
{
#if GAME_BIG_ENDIAN
	uint8_t bank;
	uint8_t index;
#else
	uint8_t index;
	uint8_t bank;
#endif
};

struct shadow_sprite
{
#if GAME_BIG_ENDIAN
	uint8_t attributes;
	uint16_t code;
	uint8_t pad_03[0x1];
#else
	uint8_t pad_00[0x1];
	uint16_t code;
	uint8_t attributes;
#endif
};

struct layer_map
{
#if GAME_BIG_ENDIAN
	uint16_t tiles;
	uint16_t scroll_x;
	uint16_t scroll_y;
	uint16_t maps;
	uint16_t last_scroll_y;
	uint16_t offset_x;
	uint16_t offset_y;
	uint16_t offset_y2;
	uint16_t maps_high;
#else
	uint16_t maps_high;
	uint16_t offset_y2;
	uint16_t offset_y;
	uint16_t offset_x;
	uint16_t last_scroll_y;
	uint16_t maps;
	uint16_t scroll_y;
	uint16_t scroll_x;
	uint16_t tiles;
#endif
};

struct palette_load
{
#if GAME_BIG_ENDIAN
	uint16_t source;
	uint16_t destination;
	uint8_t palettes;
#else
	uint8_t palettes;
	uint16_t destination;
	uint16_t source;
#endif
};

struct spawn
{
#if GAME_BIG_ENDIAN
	uint16_t x;
	int8_t y;
	uint8_t depth;
	uint8_t flags;
	uint8_t state;
	uint8_t level;
	int8_t kind;
#else
	int8_t kind;
	uint8_t level;
	uint8_t state;
	uint8_t flags;
	uint8_t depth;
	int8_t y;
	uint16_t x;
#endif
};

struct tile_picture_place
{
#if GAME_BIG_ENDIAN
	uint8_t bank;
	uint16_t tiles;
	uint16_t picture;
#else
	uint16_t picture;
	uint16_t tiles;
	uint8_t bank;
#endif
};

struct test_menu_line
{
#if GAME_BIG_ENDIAN
	uint16_t cursor;
	uint8_t action;
#else
	uint8_t action;
	uint16_t cursor;
#endif
};

struct path_step
{
#if GAME_BIG_ENDIAN
	int8_t direction;
	uint8_t speed;
#else
	uint8_t speed;
	int8_t direction;
#endif
};

struct path_start
{
#if GAME_BIG_ENDIAN
	uint16_t path;
	uint8_t wait;
	uint8_t lash_time;
#else
	uint8_t lash_time;
	uint8_t wait;
	uint16_t path;
#endif
};

struct demo_input
{
#if GAME_BIG_ENDIAN
	uint8_t controls;
	uint8_t frames;
#else
	uint8_t frames;
	uint8_t controls;
#endif
};

struct test_palette
{
#if GAME_BIG_ENDIAN
	uint16_t destination;
	uint16_t colours;
	uint8_t pad_04[0x1E];
#else
	uint8_t pad_00[0x1E];
	uint16_t colours;
	uint16_t destination;
#endif
};

struct vector
{
#if GAME_BIG_ENDIAN
	uint8_t opcode;
	int16_t offset;
#else
	int16_t offset;
	uint8_t opcode;
#endif
};

struct enemy_behaviour
{
#if GAME_BIG_ENDIAN
	uint8_t states;
	uint8_t pad_01[0x27];
	uint8_t ranges;
	uint8_t pad_29[0x2F];
#else
	uint8_t pad_00[0x2F];
	uint8_t ranges;
	uint8_t pad_30[0x27];
	uint8_t states;
#endif
};

struct behaviour_choice
{
#if GAME_BIG_ENDIAN
	uint8_t state;
	uint8_t flags;
	uint16_t behaviour;
#else
	uint16_t behaviour;
	uint8_t flags;
	uint8_t state;
#endif
};

struct gauge_player
{
#if GAME_BIG_ENDIAN
	uint8_t bit;
	uint8_t number;
	uint16_t counters;
	uint16_t unused_04;
	uint16_t lives;
	uint16_t lives_tiles;
	uint16_t continue_tiles;
	uint16_t health;
	uint16_t gauge_tiles;
	uint8_t unused_10;
	uint8_t unused_11;
	uint16_t score;
	uint16_t score_tiles;
	uint16_t status;
#else
	uint16_t status;
	uint16_t score_tiles;
	uint16_t score;
	uint8_t unused_11;
	uint8_t unused_10;
	uint16_t gauge_tiles;
	uint16_t health;
	uint16_t continue_tiles;
	uint16_t lives_tiles;
	uint16_t lives;
	uint16_t unused_04;
	uint16_t counters;
	uint8_t number;
	uint8_t bit;
#endif
};

struct test_player
{
#if GAME_BIG_ENDIAN
	uint16_t lives;
	uint8_t kind;
	uint8_t animation;
	uint16_t x;
	int16_t z;
	uint8_t shadow_kind;
	uint8_t shadow_animation;
	uint16_t shadow_x;
	uint8_t palette_set;
	uint16_t palette_effect;
	uint16_t sound;
	uint8_t button;
#else
	uint8_t button;
	uint16_t sound;
	uint16_t palette_effect;
	uint8_t palette_set;
	uint16_t shadow_x;
	uint8_t shadow_animation;
	uint8_t shadow_kind;
	int16_t z;
	uint16_t x;
	uint8_t animation;
	uint8_t kind;
	uint16_t lives;
#endif
};

struct placement
{
#if GAME_BIG_ENDIAN
	uint16_t object;
	uint8_t kind;
	uint8_t animation;
	uint16_t x;
	int16_t z;
#else
	int16_t z;
	uint16_t x;
	uint8_t animation;
	uint8_t kind;
	uint16_t object;
#endif
};

struct player_kind
{
#if GAME_BIG_ENDIAN
	uint8_t bit;
	uint16_t kind;
	uint8_t filler;
#else
	uint8_t filler;
	uint16_t kind;
	uint8_t bit;
#endif
};

struct stage_slot
{
#if GAME_BIG_ENDIAN
	uint16_t record;
	uint8_t filler;
#else
	uint8_t filler;
	uint16_t record;
#endif
};

struct hit_box
{
#if GAME_BIG_ENDIAN
	uint8_t damage;
	uint8_t attack;
	uint8_t box_width;
	uint8_t box_depth;
	uint8_t box_height;
	int8_t box_dx;
	int8_t box_dy;
	uint8_t box_dz;
#else
	uint8_t box_dz;
	int8_t box_dy;
	int8_t box_dx;
	uint8_t box_height;
	uint8_t box_depth;
	uint8_t box_width;
	uint8_t attack;
	uint8_t damage;
#endif
};

struct part
{
#if GAME_BIG_ENDIAN
	uint8_t dx;
	int8_t dy;
	int8_t dz;
	int8_t type;
	uint8_t kind;
	uint8_t animation;
	uint16_t unused;
#else
	uint16_t unused;
	uint8_t animation;
	uint8_t kind;
	int8_t type;
	int8_t dz;
	int8_t dy;
	uint8_t dx;
#endif
};

struct pattern_start
{
#if GAME_BIG_ENDIAN
	uint16_t pattern;
	uint8_t kind;
	uint8_t animation;
#else
	uint8_t animation;
	uint8_t kind;
	uint16_t pattern;
#endif
};

struct part_offset
{
#if GAME_BIG_ENDIAN
	int8_t dx;
	int8_t dy;
	int8_t dz;
#else
	int8_t dz;
	int8_t dy;
	int8_t dx;
#endif
};

struct bonus_player
{
#if GAME_BIG_ENDIAN
	uint16_t presses;
	uint8_t bit;
	uint16_t controls_pressed;
	uint16_t object;
#else
	uint16_t object;
	uint16_t controls_pressed;
	uint8_t bit;
	uint16_t presses;
#endif
};

struct xz_offset
{
#if GAME_BIG_ENDIAN
	int8_t dx;
	int8_t dz;
#else
	int8_t dz;
	int8_t dx;
#endif
};

struct name_entry_player
{
#if GAME_BIG_ENDIAN
	uint16_t sprites;
	uint16_t high_score_entry;
	uint16_t controls_pressed;
	uint16_t initials;
	uint16_t score;
	uint16_t controls_held;
	uint16_t tiles;
	uint16_t repeat_wait;
	uint16_t place_x;
	uint16_t place_y;
	uint16_t score_x;
	uint16_t score_y;
	uint8_t colour;
#else
	uint8_t colour;
	uint16_t score_y;
	uint16_t score_x;
	uint16_t place_y;
	uint16_t place_x;
	uint16_t repeat_wait;
	uint16_t tiles;
	uint16_t controls_held;
	uint16_t score;
	uint16_t initials;
	uint16_t controls_pressed;
	uint16_t high_score_entry;
	uint16_t sprites;
#endif
};

struct place_suffix
{
#if GAME_BIG_ENDIAN
	uint8_t first;
	uint8_t second;
#else
	uint8_t second;
	uint8_t first;
#endif
};

struct name_entry_block
{
#if GAME_BIG_ENDIAN
	uint16_t tiles;
	uint8_t width;
	uint8_t height;
	uint8_t colour;
#else
	uint8_t colour;
	uint8_t height;
	uint8_t width;
	uint16_t tiles;
#endif
};

struct name_entry_column
{
#if GAME_BIG_ENDIAN
	int8_t column;
	uint8_t palette;
#else
	uint8_t palette;
	int8_t column;
#endif
};

struct helper_start
{
#if GAME_BIG_ENDIAN
	uint8_t animation;
	uint16_t x;
	uint8_t slot;
#else
	uint8_t slot;
	uint16_t x;
	uint8_t animation;
#endif
};

struct exit_speed
{
#if GAME_BIG_ENDIAN
	int16_t x_speed;
	int16_t y_speed;
#else
	int16_t y_speed;
	int16_t x_speed;
#endif
};

struct player_blank
{
#if GAME_BIG_ENDIAN
	uint8_t width;
	uint8_t height;
	uint8_t tile;
	uint8_t colour;
	uint16_t marge_place;
	uint16_t homer_place;
	uint16_t bart_place;
	uint16_t lisa_place;
#else
	uint16_t lisa_place;
	uint16_t bart_place;
	uint16_t homer_place;
	uint16_t marge_place;
	uint8_t colour;
	uint8_t tile;
	uint8_t height;
	uint8_t width;
#endif
};

struct shake_step
{
#if GAME_BIG_ENDIAN
	int8_t pixels;
	uint8_t fraction;
#else
	uint8_t fraction;
	int8_t pixels;
#endif
};

struct layer_scroll
{
#if GAME_BIG_ENDIAN
	uint16_t x;
	uint16_t y;
#else
	uint16_t y;
	uint16_t x;
#endif
};

struct layer_offset_step
{
#if GAME_BIG_ENDIAN
	int16_t until;
	int16_t offset_y;
#else
	int16_t offset_y;
	int16_t until;
#endif
};

struct goon_entrance
{
#if GAME_BIG_ENDIAN
	uint8_t wait;
	uint8_t attributes;
#else
	uint8_t attributes;
	uint8_t wait;
#endif
};

struct descent_start
{
#if GAME_BIG_ENDIAN
	uint16_t x;
	int16_t x_speed;
#else
	int16_t x_speed;
	uint16_t x;
#endif
};

struct waiting_hat_goon_start
{
#if GAME_BIG_ENDIAN
	uint16_t trigger_x;
	uint8_t attributes;
	uint8_t flags;
#else
	uint8_t flags;
	uint8_t attributes;
	uint16_t trigger_x;
#endif
};

struct goon_walk_in_start
{
#if GAME_BIG_ENDIAN
	uint8_t flags;
	uint8_t trigger_x;
	uint8_t wait;
	uint8_t floor_wait;
#else
	uint8_t floor_wait;
	uint8_t wait;
	uint8_t trigger_x;
	uint8_t flags;
#endif
};

struct delayed_start
{
#if GAME_BIG_ENDIAN
	uint8_t wait;
	uint8_t floor_wait;
	uint8_t direction;
	uint8_t speed;
#else
	uint8_t speed;
	uint8_t direction;
	uint8_t floor_wait;
	uint8_t wait;
#endif
};

struct goon_side_entry
{
#if GAME_BIG_ENDIAN
	uint8_t attributes;
	uint8_t floor_wait;
#else
	uint8_t floor_wait;
	uint8_t attributes;
#endif
};

struct goon_run_in_start
{
#if GAME_BIG_ENDIAN
	uint8_t trigger_x;
	uint8_t floor_wait;
#else
	uint8_t floor_wait;
	uint8_t trigger_x;
#endif
};

struct hat_goon_jump_in_start
{
#if GAME_BIG_ENDIAN
	uint16_t trigger_x;
	uint8_t wait;
	uint8_t unused;
#else
	uint8_t unused;
	uint8_t wait;
	uint16_t trigger_x;
#endif
};

struct fat_goon_drop_route
{
#if GAME_BIG_ENDIAN
	uint8_t next_step;
	uint8_t floor;
	uint8_t wait;
	uint8_t unused;
#else
	uint8_t unused;
	uint8_t wait;
	uint8_t floor;
	uint8_t next_step;
#endif
};

struct timed_spawn
{
#if GAME_BIG_ENDIAN
	uint8_t time;
	uint8_t x;
	uint8_t y;
	uint8_t z;
	uint8_t players;
	uint8_t flags;
	uint8_t state;
	int8_t type;
#else
	int8_t type;
	uint8_t state;
	uint8_t flags;
	uint8_t players;
	uint8_t z;
	uint8_t y;
	uint8_t x;
	uint8_t time;
#endif
};

struct door_release
{
#if GAME_BIG_ENDIAN
	uint8_t players;
	uint8_t wait;
#else
	uint8_t wait;
	uint8_t players;
#endif
};

struct krustyland_door
{
#if GAME_BIG_ENDIAN
	uint8_t wait;
	uint8_t trigger_x;
	uint16_t releases;
#else
	uint16_t releases;
	uint8_t trigger_x;
	uint8_t wait;
#endif
};

struct prop
{
#if GAME_BIG_ENDIAN
	uint8_t kind;
	uint8_t animation;
	uint8_t attributes;
	uint8_t leave_x;
#else
	uint8_t leave_x;
	uint8_t attributes;
	uint8_t animation;
	uint8_t kind;
#endif
};

struct dream_ball_fling
{
#if GAME_BIG_ENDIAN
	int16_t x_speed;
	int16_t z_speed;
#else
	int16_t z_speed;
	int16_t x_speed;
#endif
};

struct cemetery_piece
{
#if GAME_BIG_ENDIAN
	int16_t z;
	uint8_t animation;
	uint8_t unused;
#else
	uint8_t unused;
	uint8_t animation;
	int16_t z;
#endif
};

struct police_car_arrival
{
#if GAME_BIG_ENDIAN
	int16_t x_speed;
	uint8_t frames;
	uint8_t kind;
#else
	uint8_t kind;
	uint8_t frames;
	int16_t x_speed;
#endif
};

struct police_car_door
{
#if GAME_BIG_ENDIAN
	uint8_t players;
	uint8_t trigger_x;
	uint8_t wait;
	uint8_t releases;
#else
	uint8_t releases;
	uint8_t wait;
	uint8_t trigger_x;
	uint8_t players;
#endif
};

struct car_door_release
{
#if GAME_BIG_ENDIAN
	uint8_t players;
	int16_t dx;
	int16_t dy;
	uint8_t dz;
	uint8_t flags;
	uint8_t state;
	uint8_t type;
#else
	uint8_t type;
	uint8_t state;
	uint8_t flags;
	uint8_t dz;
	int16_t dy;
	int16_t dx;
	uint8_t players;
#endif
};

struct floor_column
{
#if GAME_BIG_ENDIAN
	uint8_t row_0;
	uint8_t row_1;
	uint8_t row_2;
	uint8_t row_3;
	uint8_t row_4;
	uint8_t row_5;
#else
	uint8_t row_5;
	uint8_t row_4;
	uint8_t row_3;
	uint8_t row_2;
	uint8_t row_1;
	uint8_t row_0;
#endif
};

struct boulder_drop
{
#if GAME_BIG_ENDIAN
	uint8_t bounces;
	uint8_t floor;
	uint8_t wait;
	uint8_t unused;
#else
	uint8_t unused;
	uint8_t wait;
	uint8_t floor;
	uint8_t bounces;
#endif
};

struct shaking_scenery_animation_run
{
#if GAME_BIG_ENDIAN
	uint8_t first;
	uint8_t second;
	uint8_t third;
	uint8_t fourth;
#else
	uint8_t fourth;
	uint8_t third;
	uint8_t second;
	uint8_t first;
#endif
};

struct running_animal
{
#if GAME_BIG_ENDIAN
	uint8_t kind;
	uint8_t animation;
	uint8_t attributes;
	uint8_t quiet;
#else
	uint8_t quiet;
	uint8_t attributes;
	uint8_t animation;
	uint8_t kind;
#endif
};

struct running_animal_timing
{
#if GAME_BIG_ENDIAN
	uint8_t wait;
	uint8_t fast;
#else
	uint8_t fast;
	uint8_t wait;
#endif
};

struct obstacle_drop
{
#if GAME_BIG_ENDIAN
	uint8_t animation;
	uint8_t wait;
	uint16_t x;
#else
	uint16_t x;
	uint8_t wait;
	uint8_t animation;
#endif
};

struct looping_scenery_move
{
#if GAME_BIG_ENDIAN
	int16_t x_speed;
	uint8_t animation;
	uint8_t attributes;
#else
	uint8_t attributes;
	uint8_t animation;
	int16_t x_speed;
#endif
};

struct food_move
{
#if GAME_BIG_ENDIAN
	uint8_t animation;
	uint8_t hit_kind;
	uint16_t gravity;
	int16_t x_speed;
	int16_t z_speed;
#else
	int16_t z_speed;
	int16_t x_speed;
	uint16_t gravity;
	uint8_t hit_kind;
	uint8_t animation;
#endif
};

struct bystander_animation_set
{
#if GAME_BIG_ENDIAN
	uint8_t waiting;
	uint8_t startled;
	uint8_t fleeing;
#else
	uint8_t fleeing;
	uint8_t startled;
	uint8_t waiting;
#endif
};

struct bystander
{
#if GAME_BIG_ENDIAN
	uint8_t kind;
	uint8_t place;
	uint16_t animations;
#else
	uint16_t animations;
	uint8_t place;
	uint8_t kind;
#endif
};

struct fireman_goon_start
{
#if GAME_BIG_ENDIAN
	uint16_t x;
	uint8_t wait;
	uint8_t throws;
#else
	uint8_t throws;
	uint8_t wait;
	uint16_t x;
#endif
};

struct clown_pose
{
#if GAME_BIG_ENDIAN
	uint8_t animation;
	uint8_t attributes;
#else
	uint8_t attributes;
	uint8_t animation;
#endif
};

struct bluebird_entry
{
#if GAME_BIG_ENDIAN
	int16_t z_speed;
	int16_t x_speed;
	uint16_t x;
	uint8_t frames;
	uint8_t unused;
#else
	uint8_t unused;
	uint8_t frames;
	uint16_t x;
	int16_t x_speed;
	int16_t z_speed;
#endif
};

struct bluebird_launch
{
#if GAME_BIG_ENDIAN
	int16_t x_speed;
	int16_t y_speed;
	int16_t z_speed;
	uint16_t parent_x;
#else
	uint16_t parent_x;
	int16_t z_speed;
	int16_t y_speed;
	int16_t x_speed;
#endif
};

struct random_pose_figure
{
#if GAME_BIG_ENDIAN
	uint8_t kind;
	uint8_t attributes;
	uint16_t poses;
#else
	uint16_t poses;
	uint8_t attributes;
	uint8_t kind;
#endif
};

struct child_object
{
#if GAME_BIG_ENDIAN
	int16_t dx;
	int16_t dy;
	uint8_t dz;
	uint8_t list;
	uint8_t state;
	int8_t type;
#else
	int8_t type;
	uint8_t state;
	uint8_t list;
	uint8_t dz;
	int16_t dy;
	int16_t dx;
#endif
};

struct velocity
{
#if GAME_BIG_ENDIAN
	int16_t x_speed;
	int16_t y_speed;
#else
	int16_t y_speed;
	int16_t x_speed;
#endif
};

struct timed_move
{
#if GAME_BIG_ENDIAN
	uint8_t delay;
	uint8_t travel;
	uint8_t direction;
	uint8_t animation;
#else
	uint8_t animation;
	uint8_t direction;
	uint8_t travel;
	uint8_t delay;
#endif
};

struct drop_start
{
#if GAME_BIG_ENDIAN
	int16_t x_offset;
	uint8_t unused;
	uint8_t mode;
#else
	uint8_t mode;
	uint8_t unused;
	int16_t x_offset;
#endif
};

struct appearance
{
#if GAME_BIG_ENDIAN
	uint8_t wait;
	uint8_t flags;
	uint8_t step;
	uint8_t unused;
#else
	uint8_t unused;
	uint8_t step;
	uint8_t flags;
	uint8_t wait;
#endif
};

struct timed_spot
{
#if GAME_BIG_ENDIAN
	uint8_t wait;
	uint8_t x;
#else
	uint8_t x;
	uint8_t wait;
#endif
};

struct gorilla_entrance
{
#if GAME_BIG_ENDIAN
	uint8_t flags;
	uint8_t x;
	uint8_t step;
	uint8_t animation;
#else
	uint8_t animation;
	uint8_t step;
	uint8_t x;
	uint8_t flags;
#endif
};

struct knight_entrance
{
#if GAME_BIG_ENDIAN
	uint8_t wait;
	uint8_t entrance_kind;
	uint8_t kind;
	uint8_t x;
#else
	uint8_t x;
	uint8_t kind;
	uint8_t entrance_kind;
	uint8_t wait;
#endif
};

struct knight_entrance_style
{
#if GAME_BIG_ENDIAN
	uint8_t step;
	uint8_t slowdown;
#else
	uint8_t slowdown;
	uint8_t step;
#endif
};

struct pose
{
#if GAME_BIG_ENDIAN
	uint8_t flags;
	uint8_t animation;
#else
	uint8_t animation;
	uint8_t flags;
#endif
};

struct robot_piece
{
#if GAME_BIG_ENDIAN
	uint8_t rise;
	uint8_t wait;
	uint8_t animation;
	uint8_t direction;
#else
	uint8_t direction;
	uint8_t animation;
	uint8_t wait;
	uint8_t rise;
#endif
};

struct channel_6_scenery_part
{
#if GAME_BIG_ENDIAN
	uint8_t parent_step;
	uint8_t wait;
	uint8_t unused;
	uint8_t height;
#else
	uint8_t height;
	uint8_t unused;
	uint8_t wait;
	uint8_t parent_step;
#endif
};

struct timed_step
{
#if GAME_BIG_ENDIAN
	uint8_t wait;
	uint8_t step;
#else
	uint8_t step;
	uint8_t wait;
#endif
};

struct launch
{
#if GAME_BIG_ENDIAN
	uint8_t speed;
	uint8_t time;
#else
	uint8_t time;
	uint8_t speed;
#endif
};

struct chain_link
{
#if GAME_BIG_ENDIAN
	uint8_t animation;
	int8_t box_y_offset;
#else
	int8_t box_y_offset;
	uint8_t animation;
#endif
};

struct door_spawn
{
#if GAME_BIG_ENDIAN
	uint8_t players;
	int16_t dx;
	int16_t dy;
	uint8_t dz;
	uint8_t list;
	uint8_t state;
	uint8_t type;
#else
	uint8_t type;
	uint8_t state;
	uint8_t list;
	uint8_t dz;
	int16_t dy;
	int16_t dx;
	uint8_t players;
#endif
};

struct door_opening
{
#if GAME_BIG_ENDIAN
	uint16_t x;
	uint8_t wait;
	uint8_t list;
#else
	uint8_t list;
	uint8_t wait;
	uint16_t x;
#endif
};

struct player_move
{
#if GAME_BIG_ENDIAN
	uint8_t state;
	uint8_t animation;
	uint16_t hit;
#else
	uint16_t hit;
	uint8_t animation;
	uint8_t state;
#endif
};

struct attack_box
{
#if GAME_BIG_ENDIAN
	uint8_t width;
	int8_t x_offset;
#else
	int8_t x_offset;
	uint8_t width;
#endif
};

struct team_move
{
#if GAME_BIG_ENDIAN
	int8_t move;
	uint8_t first_object;
	int8_t direction;
	uint8_t second_object;
	uint16_t sound;
	uint8_t facing_second_right;
	uint8_t facing_second_left;
#else
	uint8_t facing_second_left;
	uint8_t facing_second_right;
	uint16_t sound;
	uint8_t second_object;
	int8_t direction;
	uint8_t first_object;
	int8_t move;
#endif
};

struct state_start
{
#if GAME_BIG_ENDIAN
	uint8_t wait;
	uint8_t animation;
#else
	uint8_t animation;
	uint8_t wait;
#endif
};

struct line_piece
{
#if GAME_BIG_ENDIAN
	uint8_t animation;
	int8_t dx;
#else
	int8_t dx;
	uint8_t animation;
#endif
};

struct part_flight
{
#if GAME_BIG_ENDIAN
	int16_t speed_x;
	int8_t speed_y;
	uint8_t speed_z;
#else
	uint8_t speed_z;
	int8_t speed_y;
	int16_t speed_x;
#endif
};

struct profile_move
{
#if GAME_BIG_ENDIAN
	int16_t speed_x;
	int16_t speed_y;
	uint8_t frames;
#else
	uint8_t frames;
	int16_t speed_y;
	int16_t speed_x;
#endif
};

struct gauge_column
{
#if GAME_BIG_ENDIAN
	int8_t column;
	uint8_t colour;
#else
	uint8_t colour;
	int8_t column;
#endif
};

struct big_digit
{
#if GAME_BIG_ENDIAN
	uint8_t attribute;
	uint8_t top;
	uint8_t bottom;
	uint8_t unused;
#else
	uint8_t unused;
	uint8_t bottom;
	uint8_t top;
	uint8_t attribute;
#endif
};

struct gauge_step
{
#if GAME_BIG_ENDIAN
	uint8_t top;
	uint8_t bottom;
#else
	uint8_t bottom;
	uint8_t top;
#endif
};

struct portrait_area
{
#if GAME_BIG_ENDIAN
	uint16_t tiles;
	uint8_t colour;
	uint8_t unused;
#else
	uint8_t unused;
	uint8_t colour;
	uint16_t tiles;
#endif
};

struct player
{
#if GAME_BIG_ENDIAN
	uint16_t pressed;
	uint16_t credit_given;
	uint16_t lives;
	uint8_t bit;
	uint16_t countdown;
	uint16_t score;
	uint8_t initial_1;
	uint8_t initial_2;
	uint8_t initial_3;
	uint8_t number;
	uint16_t life;
	uint16_t controls;
	uint16_t object_life;
	uint16_t object_kind;
	uint16_t state;
	uint16_t play_status;
#else
	uint16_t play_status;
	uint16_t state;
	uint16_t object_kind;
	uint16_t object_life;
	uint16_t controls;
	uint16_t life;
	uint8_t number;
	uint8_t initial_3;
	uint8_t initial_2;
	uint8_t initial_1;
	uint16_t score;
	uint16_t countdown;
	uint8_t bit;
	uint16_t lives;
	uint16_t credit_given;
	uint16_t pressed;
#endif
};

struct score_addition
{
#if GAME_BIG_ENDIAN
	uint8_t high;
	uint8_t low;
#else
	uint8_t low;
	uint8_t high;
#endif
};

struct demo
{
#if GAME_BIG_ENDIAN
	uint8_t players;
	uint16_t frames;
	uint8_t step;
	uint16_t marge_inputs;
	uint16_t homer_inputs;
	uint16_t bart_inputs;
	uint16_t lisa_inputs;
#else
	uint16_t lisa_inputs;
	uint16_t bart_inputs;
	uint16_t homer_inputs;
	uint16_t marge_inputs;
	uint8_t step;
	uint16_t frames;
	uint8_t players;
#endif
};

struct scene_routine
{
#if GAME_BIG_ENDIAN
	uint8_t bank;
	uint16_t routine;
	uint8_t spare;
#else
	uint8_t spare;
	uint16_t routine;
	uint8_t bank;
#endif
};

struct palette_effect
{
#if GAME_BIG_ENDIAN
	uint8_t stop;
	uint8_t spare;
	uint8_t extra_colours;
	uint8_t delay;
#else
	uint8_t delay;
	uint8_t extra_colours;
	uint8_t spare;
	uint8_t stop;
#endif
};

struct palette_effect_step
{
#if GAME_BIG_ENDIAN
	uint16_t address;
	uint16_t colour;
#else
	uint16_t colour;
	uint16_t address;
#endif
};

struct fade_range
{
#if GAME_BIG_ENDIAN
	uint8_t colours;
	uint16_t address;
	uint8_t spare;
#else
	uint8_t spare;
	uint16_t address;
	uint8_t colours;
#endif
};

struct palette_clear
{
#if GAME_BIG_ENDIAN
	uint16_t extra_bytes;
	uint16_t address;
#else
	uint16_t address;
	uint16_t extra_bytes;
#endif
};

struct hurt_effect_row
{
#if GAME_BIG_ENDIAN
	uint16_t normal;
	uint16_t fifth_left;
	uint16_t two_fifths_left;
	uint16_t three_fifths_left;
	uint16_t four_fifths_left;
	uint16_t all_left;
#else
	uint16_t all_left;
	uint16_t four_fifths_left;
	uint16_t three_fifths_left;
	uint16_t two_fifths_left;
	uint16_t fifth_left;
	uint16_t normal;
#endif
};

struct scene_area
{
#if GAME_BIG_ENDIAN
	uint16_t address;
	uint8_t bank;
	uint8_t spare;
#else
	uint8_t spare;
	uint8_t bank;
	uint16_t address;
#endif
};

struct layer_mode
{
#if GAME_BIG_ENDIAN
	uint8_t tile_banks_01;
	uint8_t tile_banks_23;
#else
	uint8_t tile_banks_23;
	uint8_t tile_banks_01;
#endif
};

struct tile_picture
{
#if GAME_BIG_ENDIAN
	uint8_t width;
	uint8_t height;
	uint8_t colour;
#else
	uint8_t colour;
	uint8_t height;
	uint8_t width;
#endif
};

struct object
{
#if GAME_BIG_ENDIAN
	uint8_t flags;
	union
	{
		struct
		{
			int8_t type;
			uint8_t state;
			uint8_t pad_03[0x1];
			uint8_t kind;
			uint8_t animation;
			uint8_t animation_flags;
			uint8_t frame;
			uint8_t frame_time;
			uint8_t attributes;
			uint8_t zoom_x;
			uint8_t zoom_y;
			uint16_t x;
			uint8_t x_fraction;
			int16_t x_speed;
			int16_t y;
			uint8_t y_fraction;
			int16_t y_speed;
			int16_t z;
			uint8_t z_fraction;
			int16_t z_speed;
			uint8_t vitality;
			uint8_t damage;
			uint8_t attack;
			uint8_t hit;
			uint8_t box_width;
			uint8_t box_depth;
			uint8_t box_height;
			int8_t box_dx;
			int8_t box_dy;
			uint8_t box_dz;
			uint16_t hit_by;
			uint8_t points;
			uint8_t action;
			uint8_t action_step;
			uint16_t behaviour;
			uint16_t target_dx;
			uint16_t target_dy;
			uint8_t parameter;
			uint8_t blocked;
			uint8_t per_kind_32;
			uint8_t hit_from_behind;
			uint8_t per_kind_34;
			uint8_t per_kind_35;
			uint8_t target_direction;
			uint8_t per_kind_37;
			uint16_t target;
			uint8_t retarget_time;
			uint8_t timer;
			uint8_t per_kind_3C;
			uint8_t carried;
			uint8_t per_kind_3E;
			uint8_t per_kind_3F;
			uint16_t parent;
			int8_t enemy_class;
			uint8_t per_kind_43;
			uint8_t per_kind_44;
			uint8_t per_kind_45;
			uint8_t floor_cell;
			uint8_t next_floor_cell;
			uint16_t hit_box;
			uint8_t pad_4A[0x1];
			uint16_t per_kind_4B;
			uint8_t per_kind_4D;
			uint8_t per_kind_4E;
			uint8_t per_kind_4F;
			uint8_t per_kind_50;
			uint8_t per_kind_51;
			uint8_t per_kind_52;
			uint8_t per_kind_53;
			uint16_t per_kind_54;
			uint8_t per_kind_56;
			uint8_t entrance_pending;
			uint8_t per_kind_58;
			uint16_t sprites;
			uint8_t shadow_player;
			int16_t floor_z;
			uint16_t draw_next;
		};
		struct
		{
			uint8_t pad_01[0x28];
			uint16_t palette_effect_job;
		} attract_marge_profile;
		struct
		{
			uint8_t pad_01[0x27];
			uint16_t zoom;
		} attract_opening;
		struct
		{
			uint8_t move_step;
			uint8_t pad_02[0x26];
			uint8_t move_frames;
		} attract_profile;
		struct
		{
			uint8_t pad_01[0x3B];
			uint8_t pose;
		} barney_bystander;
		struct
		{
			uint8_t pad_01[0x2D];
			uint8_t phase;
			uint8_t wait;
			uint8_t pad_30[0x4];
			uint16_t chase_target;
			uint8_t charged;
			uint8_t pad_37[0x3];
			uint8_t charge_timer;
			uint8_t pad_3B[0x4];
			uint8_t bounces;
			uint8_t pad_40[0x6];
			uint8_t flinch_health;
			uint8_t attack_health;
		} bear;
		struct
		{
			uint8_t pad_01[0x2D];
			uint8_t landed;
			uint8_t wait;
			uint8_t pad_30[0x4];
			uint16_t chase_target;
			uint8_t charged;
			uint8_t pad_37[0x3];
			uint8_t charge_timer;
			uint8_t pad_3B[0x4];
			uint8_t bounces;
			uint8_t pad_40[0x6];
			uint8_t flinch_health;
			uint8_t attack_health;
		} bear_boulder;
		struct
		{
			uint8_t pad_01[0x2C];
			uint8_t number;
			uint8_t phase;
			uint8_t wait;
			uint8_t pad_30[0x4];
			uint16_t chase_target;
			uint8_t charged;
			uint8_t pad_37[0x3];
			uint8_t charge_timer;
			uint8_t pad_3B[0x4];
			uint8_t bounces;
			uint8_t pad_40[0x6];
			uint8_t flinch_health;
			uint8_t attack_health;
			uint8_t pad_48[0x8];
			uint16_t rest_x;
			int16_t rest_y;
			int16_t rest_height;
		} bear_part;
		struct
		{
			uint8_t pad_01[0x3C];
			uint8_t carried;
		} bird_item;
		struct
		{
			uint8_t pad_01[0x3B];
			uint8_t hits_left;
		} bleeding_gums_murphy;
		struct
		{
			uint8_t pad_01[0x3D];
			uint16_t parent_x;
		} bluebird;
		struct
		{
			uint8_t pad_01[0x28];
			uint16_t width_zoom;
			uint16_t height_zoom;
			int16_t growth;
			uint8_t pad_2F[0x1];
			uint16_t size;
			uint8_t growing;
			uint16_t flyer;
			uint16_t middle_part;
			uint16_t blower;
			uint8_t pad_39[0x4];
			uint8_t lift_time;
			uint8_t in_game;
			uint8_t too_small;
			uint8_t lie_time;
			uint8_t press_wait;
			uint8_t press_rate;
			uint8_t flight;
			uint8_t flight_step;
		} bonus_1;
		struct
		{
			uint16_t level;
			uint8_t pad_03[0x2D];
			uint8_t reaction;
			uint8_t reaction_time;
			uint8_t pad_32[0xD];
			uint8_t quiet_frames;
			uint8_t pad_40[0x3];
			uint8_t sign_kept_animation;
			uint8_t pad_44[0x1];
			uint8_t result_place;
		} bonus_2;
		struct
		{
			uint8_t pad_01[0x2E];
			uint8_t look;
			uint8_t pad_30[0x10];
			uint16_t text_cursor;
			int8_t text_wait;
			uint16_t text;
			uint8_t place;
			uint8_t points_shown;
			uint8_t hop;
			uint8_t no_points;
		} bonus_results;
		struct
		{
			uint8_t pad_01[0x3D];
			uint8_t heading;
			uint8_t turn;
		} boss_ball;
		struct
		{
			uint8_t pad_01[0x27];
			uint16_t other_half;
			uint8_t open;
		} boss_door;
		struct
		{
			uint8_t pad_01[0x52];
			uint8_t shade_level;
			uint16_t shade_job;
			uint8_t full_vitality;
		} boss_shade;
		struct
		{
			uint8_t pad_01[0x2E];
			uint8_t frames_left;
		} boss_speech_balloon;
		struct
		{
			uint8_t pad_01[0x3C];
			int8_t wait_count;
		} boulder;
		struct
		{
			uint8_t pad_01[0x29];
			uint16_t owner;
			uint8_t pad_2C[0xB];
			uint8_t done;
			uint8_t pad_38[0x4];
			uint8_t bounces_left;
			uint8_t pad_3D[0x1B];
			uint8_t carrier_kind;
		} bouncing_prop;
		struct
		{
			uint8_t pad_01[0x3B];
			uint8_t flight_count;
			uint8_t carried;
			uint8_t pad_3E[0x1A];
			uint8_t carrier_kind;
		} bouncing_throwable;
		struct
		{
			uint8_t pad_01[0x3A];
			uint8_t fuse;
		} burns_bomb;
		struct
		{
			uint8_t pad_01[0x27];
			uint16_t piece;
		} burns_breakout;
		struct
		{
			uint8_t pad_01[0x27];
			uint8_t blink_frames;
		} burns_debris;
		struct
		{
			uint8_t pad_01[0x28];
			uint16_t robot;
		} burns_held_part;
		struct
		{
			uint8_t pad_01[0x27];
			uint8_t step;
			uint8_t wait_frames;
			uint8_t target_frames;
			uint16_t target_player;
			uint8_t aim;
			uint8_t target_heading;
			uint8_t health_mark;
			uint8_t form_base;
			uint8_t walk_direction;
			uint8_t pad_32[0x2];
			uint8_t form_extra;
			uint8_t attack_choice;
			uint8_t pad_36[0x2];
			uint16_t maggie;
			uint8_t pad_3A[0x1];
			int16_t lob_frames;
			uint8_t bombs_lobbed;
			int16_t volley_frames;
			uint8_t shots_fired;
			int16_t part_frames;
			uint8_t holding_part;
			uint16_t held_part;
			uint16_t walk_frames;
		} burns_robot;
		struct
		{
			uint8_t pad_01[0x28];
			uint8_t arm_frames;
		} burns_shot;
		struct
		{
			uint8_t pad_01[0x27];
			uint8_t flight_frames;
		} burns_tossed_part;
		struct
		{
			uint8_t pad_01[0x3B];
			uint8_t chases_left;
			uint8_t speed;
			uint8_t direction;
			uint8_t turn;
		} buzzing_chaser;
		struct
		{
			uint8_t pad_01[0x29];
			uint16_t animations;
			uint8_t pad_2C[0x12];
			uint16_t trigger_x;
		} bystander;
		struct
		{
			uint8_t pad_01[0x3C];
			uint8_t idle_number;
			uint8_t pad_3E[0x6];
			uint8_t idle_frames;
		} caged_gorilla;
		struct
		{
			uint8_t pad_01[0x2F];
			uint8_t spawn_list;
			uint8_t pad_31[0x9];
			uint8_t spawned;
			uint8_t timer;
		} car_doors;
		struct
		{
			uint8_t pad_01[0x3C];
			uint8_t carried;
		} carried_obstacle;
		struct
		{
			uint8_t pad_01[0x32];
			uint8_t floor_cell;
			uint8_t floor_column;
			uint8_t pad_35[0x3];
			uint16_t floor_row;
			uint8_t pad_3A[0xA];
			uint8_t holds_food;
		} cemetery_obstacle;
		struct
		{
			uint8_t pad_01[0x29];
			uint16_t floor_start;
			uint8_t pad_2C[0x7];
			uint8_t floor_cell;
			uint8_t floor_column;
			uint8_t pad_35[0x2];
			uint8_t part;
			uint16_t floor_row;
		} charging_scenery;
		struct
		{
			uint8_t pad_01[0x2B];
			uint16_t stay_time;
			uint16_t heading;
			uint8_t pad_30[0x7];
			uint8_t bob_phase;
			uint8_t pad_38[0x2];
			uint8_t sweep_rate;
			uint8_t pad_3B[0x2];
			uint8_t sweep_way;
			uint8_t pad_3E[0x12];
			int16_t kept_height;
		} cloud_devil;
		struct
		{
			uint8_t pad_01[0x3B];
			uint8_t hops_left;
			uint8_t pad_3D[0x6];
			uint8_t vanishes;
			uint8_t setup_count;
		} clown_on_ball;
		struct
		{
			uint8_t pad_01[0x42];
			uint8_t vanishes;
		} donut;
		struct
		{
			uint8_t pad_01[0x2F];
			uint8_t spawn_list;
			uint8_t pad_31[0x9];
			uint8_t spawned;
			uint8_t timer;
			uint8_t pad_3C[0x2];
			uint16_t open_x;
		} door;
		struct
		{
			uint8_t pad_01[0x30];
			uint8_t phase;
			uint8_t pad_32[0x5];
			uint8_t side_flip;
			uint8_t pad_38[0x4];
			uint8_t legs_left;
			uint8_t pad_3D[0x3];
			uint16_t chain;
			uint8_t pad_42[0x1];
			uint8_t keeps_acting;
			uint8_t leap_distance;
			uint8_t resume_step;
			uint8_t pad_46[0x8];
			uint8_t change_step;
			uint8_t hit_count;
			uint8_t bounced_across;
			uint8_t bounced_in_depth;
			uint8_t routine_step;
			uint8_t flash_time;
		} dreamland_boss;
		struct
		{
			uint8_t pad_01[0x29];
			uint16_t chain_base;
			uint16_t next_link;
			uint16_t previous_link;
			uint8_t pad_30[0x1];
			uint8_t phase;
			uint8_t link_index;
			uint8_t pad_33[0x1];
			uint8_t lead_attributes;
			int8_t queued_direction;
			uint8_t pad_36[0x1];
			int8_t direction;
			uint8_t pad_38[0x4];
			uint8_t path_wait;
			uint8_t pad_3D[0x1];
			int8_t next_direction;
			uint8_t next_distance;
			uint16_t chain_head;
			uint8_t pad_42[0x1];
			uint8_t keeps_acting;
			int8_t leap_distance;
			uint8_t resume_step;
			uint8_t pad_46[0x8];
			uint8_t change_step;
			uint8_t hit_count;
			int16_t next_dx;
			int16_t next_dz;
		} dreamland_boss_chain;
		struct
		{
			uint8_t pad_01[0x29];
			uint16_t chain_base;
			uint16_t path;
			uint16_t previous_link;
			uint8_t pad_30[0x1];
			uint8_t phase;
			uint8_t link_index;
			int8_t path_loops;
			uint8_t lead_attributes;
			uint8_t queued_direction;
			uint8_t pad_36[0x1];
			uint8_t direction;
			uint8_t pad_38[0x2];
			uint8_t lash_time;
			uint8_t pad_3B[0x1];
			uint8_t path_wait;
			uint8_t pad_3D[0x1];
			uint8_t next_direction;
			uint8_t next_distance;
			uint16_t chain_head;
			uint8_t pad_42[0x1];
			uint8_t keeps_acting;
			uint8_t leap_distance;
			uint8_t resume_step;
			uint8_t pad_46[0x1];
			uint8_t holder_attributes;
			uint8_t pad_48[0x6];
			uint8_t change_step;
			uint8_t sound_time;
			uint8_t lash_index;
			uint8_t bounced_in_depth;
			int16_t next_dz;
		} dreamland_boss_chain_head;
		struct
		{
			uint8_t pad_01[0x31];
			uint8_t drop_animation;
		} dreamland_obstacle;
		struct
		{
			uint8_t pad_01[0x3B];
			uint8_t let_outs_left;
			uint8_t child_out;
		} drink_vendor;
		struct
		{
			uint8_t pad_01[0x31];
			uint8_t not_behind_target;
			uint8_t pad_33[0x1];
			uint8_t walk_quarter;
			uint8_t aimed_direction;
			uint8_t pad_36[0x1];
			uint8_t side;
			uint8_t pad_38[0x4];
			uint8_t count;
			uint8_t way_round;
			uint8_t pad_3E[0x7];
			uint8_t step_level;
		} enemy;
		struct
		{
			uint8_t pad_01[0x31];
			uint8_t not_behind_target;
			uint8_t pad_33[0x1];
			uint8_t walk_quarter;
			uint8_t aimed_direction;
			uint8_t pad_36[0x1];
			uint8_t side;
			uint8_t pad_38[0x4];
			uint8_t count;
			uint8_t way_round;
			uint8_t pad_3E[0x5];
			uint8_t vanishes;
			uint8_t pad_44[0x1];
			uint8_t step_level;
			uint8_t pad_46[0x1];
			uint8_t kept_attributes;
			uint8_t pad_48[0x4];
			uint16_t frame_sound;
		} enemy_hurt;
		struct
		{
			uint8_t pad_01[0x31];
			uint8_t not_behind_target;
			uint8_t pad_33[0x1];
			uint8_t walk_quarter;
			uint8_t aimed_direction;
			uint8_t pad_36[0x1];
			uint8_t side;
			uint8_t pad_38[0x4];
			uint8_t count;
			uint8_t way_round;
			int16_t slow_down;
			uint8_t pad_40[0x5];
			uint8_t step_level;
		} enemy_rush;
		struct
		{
			uint8_t pad_01[0x31];
			uint8_t not_behind_target;
			uint8_t pad_33[0x1];
			uint8_t walk_quarter;
			uint8_t aimed_direction;
			uint8_t pad_36[0x1];
			uint8_t side;
			uint8_t pad_38[0x4];
			uint8_t count;
			uint8_t way_round;
			int16_t flight_x_speed;
			uint8_t pad_40[0x5];
			uint8_t step_level;
		} enemy_sent_flying;
		struct
		{
			uint8_t pad_01[0x31];
			uint8_t not_behind_target;
			uint8_t pad_33[0x1];
			uint8_t walk_quarter;
			uint8_t aimed_direction;
			uint8_t pad_36[0x1];
			uint8_t side;
			uint8_t pad_38[0x4];
			uint8_t count;
			uint8_t way_round;
			int16_t spin_x_speed;
			uint8_t pad_40[0x5];
			uint8_t step_level;
		} enemy_spin;
		struct
		{
			uint8_t pad_01[0x31];
			uint8_t not_behind_target;
			uint8_t pad_33[0x1];
			uint8_t walk_quarter;
			uint8_t aimed_direction;
			uint8_t pad_36[0x1];
			uint8_t side;
			uint8_t pad_38[0x4];
			uint8_t count;
			uint8_t way_round;
			uint8_t wander_direction;
			uint8_t pad_3F[0x6];
			uint8_t step_level;
		} enemy_wander;
		struct
		{
			uint8_t pad_01[0x27];
			uint8_t wave;
			uint8_t pad_29[0x1];
			uint16_t spawns;
			uint8_t pad_2C[0x4];
			uint8_t next_wave_enemies;
			uint8_t pad_31[0x1];
			uint8_t not_behind_target;
			uint8_t pad_33[0x1];
			uint8_t walk_quarter;
			uint8_t aimed_direction;
			uint8_t pad_36[0x1];
			uint8_t side;
			uint8_t pad_38[0x4];
			uint8_t count;
			uint8_t end_enemies;
			uint8_t pad_3E[0x7];
			uint8_t step_level;
		} enemy_waves;
		struct
		{
			uint8_t pad_01[0x3C];
			uint8_t route_floor;
			int8_t direction;
			uint8_t speed;
			uint16_t carried_object;
			uint8_t pad_42[0x16];
			uint8_t squeeze_step;
		} fat_goon;
		struct
		{
			uint8_t pad_01[0x3B];
			uint8_t appear_wait;
			uint8_t route_floor;
			uint8_t direction;
			uint8_t speed;
			uint16_t carried_object;
			uint8_t pad_42[0x16];
			uint8_t squeeze_step;
		} fat_goon_delayed;
		struct
		{
			uint8_t pad_01[0x3B];
			uint8_t route_wait;
			uint8_t route_floor;
			uint8_t direction;
			uint8_t speed;
			uint16_t carried_object;
			uint8_t pad_42[0x16];
			uint8_t squeeze_step;
		} fat_goon_drop;
		struct
		{
			uint8_t pad_01[0x3B];
			uint8_t entrance_wait;
			uint8_t route_floor;
			uint8_t direction;
			uint8_t speed;
			uint16_t carried_object;
			uint8_t pad_42[0x16];
			uint8_t squeeze_step;
		} fat_goon_entrance;
		struct
		{
			uint8_t pad_01[0x3B];
			uint8_t carry_time;
			uint8_t route_floor;
			uint8_t direction;
			uint8_t speed;
			uint16_t carried_object;
			uint8_t pad_42[0x3];
			uint8_t start_cell;
			uint8_t pad_46[0x12];
			uint8_t squeeze_step;
		} fat_goon_thrower;
		struct
		{
			uint8_t pad_01[0x3B];
			uint8_t throws_left;
			uint8_t pad_3D[0x1];
			uint16_t start_x;
			uint8_t pad_40[0x3];
			uint8_t vanishes;
		} fireman_goon;
		struct
		{
			uint8_t pad_01[0x29];
			uint16_t floor_start;
			uint8_t pad_2C[0x7];
			uint8_t floor_cell;
			uint8_t floor_column;
			uint8_t pad_35[0x2];
			uint8_t part;
			uint16_t floor_row;
		} floor_blocker;
		struct
		{
			uint8_t pad_01[0x2B];
			uint16_t stay_time;
			uint16_t heading;
			uint8_t pad_30[0x7];
			uint8_t bob_phase;
			uint8_t pad_38[0x2];
			uint8_t sweep_rate;
			uint8_t pad_3B[0x1];
			uint8_t shots_left;
			uint8_t sweep_way;
			uint16_t descent_slowdown;
			uint8_t pad_40[0x8];
			uint8_t throw_count;
			uint8_t pad_49[0x7];
			int16_t kept_height;
			int16_t descent_y_speed;
		} flying_saxophone;
		struct
		{
			uint8_t pad_01[0x29];
			uint16_t source;
			uint8_t pad_2C[0x10];
			uint8_t bounces_left;
			uint8_t pad_3D[0x1];
			uint16_t bounce_speed;
		} food_jump_out;
		struct
		{
			uint8_t pad_01[0x2E];
			int8_t steps;
			uint8_t pad_30[0xF];
			uint8_t life_frames;
		} football_line_piece;
		struct
		{
			uint8_t pad_01[0x2D];
			union
			{
				uint16_t phase_and_wait;
				uint8_t phase;
				struct
				{
					uint8_t pad_2E[0x1];
					uint8_t wait;
				};
			};
			uint8_t pad_30[0x2];
			uint8_t direction;
			int8_t turn;
			uint16_t chase_target;
			uint8_t speed;
			uint8_t wrong_way;
			uint8_t pad_38[0x4];
			uint8_t runs_to_rest;
			uint8_t pad_3D[0x1];
			uint8_t hurt_pose;
			uint8_t charge_wait;
			uint8_t pad_40[0x1];
			uint8_t throw_wait;
			uint8_t pad_42[0x3];
			uint8_t flinch_health;
			uint8_t attack_health;
		} football_player;
		struct
		{
			uint8_t pad_01[0x3E];
			uint8_t flight_frames;
		} football_thrown;
		struct
		{
			uint8_t pad_01[0x29];
			uint16_t stage_x;
			uint8_t pad_2C[0x11];
			uint8_t drop_unused;
			int16_t drop_x_offset;
		} ghost_on_rope;
		struct
		{
			uint8_t pad_01[0x3C];
			uint8_t food_dropped;
		} girl_with_food;
		struct
		{
			uint8_t pad_01[0x31];
			int8_t not_behind_target;
			uint8_t pad_33[0x9];
			uint8_t entrance_wait;
			uint8_t pad_3D[0x1];
			uint16_t trigger_x;
			uint8_t pad_40[0x18];
			uint8_t squeeze_step;
		} goon;
		struct
		{
			uint8_t pad_01[0x31];
			uint8_t not_behind_target;
			uint8_t pad_33[0x9];
			uint8_t entrance_wait;
			uint8_t pad_3D[0x1];
			uint16_t heading;
			uint8_t pad_40[0x18];
			uint8_t squeeze_step;
		} goon_delayed;
		struct
		{
			uint8_t pad_01[0x31];
			uint8_t not_behind_target;
			uint8_t pad_33[0x9];
			uint8_t entrance_wait;
			uint8_t pad_3D[0x1];
			uint16_t trigger_x;
			uint16_t balloon;
			uint8_t pad_42[0x16];
			uint8_t squeeze_step;
		} goon_descent;
		struct
		{
			uint8_t pad_01[0x30];
			uint8_t flight;
			uint8_t not_behind_target;
			uint8_t pad_33[0x9];
			uint8_t entrance_wait;
			uint8_t pad_3D[0x1];
			uint16_t trigger_x;
			uint8_t pad_40[0x18];
			uint8_t squeeze_step;
		} goon_hat;
		struct
		{
			uint8_t pad_01[0x31];
			uint8_t not_behind_target;
			uint8_t pad_33[0x9];
			uint8_t wait;
			uint8_t lift_step;
			uint16_t trigger_x;
			uint8_t pad_40[0x18];
			uint8_t squeeze_step;
		} goon_lift_part;
		struct
		{
			uint8_t pad_01[0x3D];
			uint16_t entrance_x;
			uint8_t pad_40[0x3];
			uint8_t vanishes;
		} gorilla;
		struct
		{
			uint8_t pad_01[0x57];
			uint8_t squeeze_step;
		} grabber;
		struct
		{
			uint8_t pad_01[0x42];
			uint8_t vanishes;
			uint8_t pad_44[0x8];
			uint16_t frame_sound;
		} grabbing_zombie;
		struct
		{
			uint8_t pad_01[0x3B];
			uint8_t entrance_wait;
			uint8_t pad_3D[0x1];
			uint16_t trigger_x;
		} hat_goon;
		struct
		{
			uint8_t pad_01[0x3B];
			uint8_t entrance_wait;
			uint8_t pad_3D[0x1];
			uint16_t trigger_x;
			uint16_t hat;
		} hat_goon_throw;
		struct
		{
			uint8_t pad_01[0x3B];
			uint8_t entrance_wait;
			uint8_t start_flags;
			uint16_t trigger_x;
		} hat_goon_waiting;
		struct
		{
			uint8_t pad_01[0x32];
			uint8_t floor_cell;
			uint8_t floor_column;
			uint8_t pad_35[0x3];
			uint16_t floor_row;
		} heavy_obstacle;
		struct
		{
			uint8_t pad_01[0x27];
			uint8_t tries;
			uint16_t scroll_x;
			uint16_t player;
			uint8_t step;
			uint16_t time;
			uint8_t pad_30[0x2];
			int16_t player_y;
			int16_t player_height;
		} hurry_up;
		struct
		{
			uint8_t pad_01[0x3C];
			uint8_t food_dropped;
		} item_carrier;
		struct
		{
			uint8_t pad_01[0x3B];
			uint8_t hits_left;
		} kent_brockman;
		struct
		{
			uint8_t pad_01[0x3A];
			uint8_t timer;
		} kid_in_sunglasses;
		struct
		{
			uint8_t pad_01[0x3D];
			uint16_t entrance_slowdown;
			uint8_t pad_40[0x3];
			uint8_t vanishes;
			uint8_t first_form;
			uint8_t pad_45[0xB];
			uint8_t fighting_kind;
		} knight;
		struct
		{
			uint8_t pad_01[0x27];
			uint8_t step;
			uint8_t balloon_timer;
			uint8_t target_time;
			uint16_t target;
			uint8_t direction;
			uint8_t target_heading;
			uint8_t last_attack_health;
			uint8_t hits;
			uint8_t throws;
			uint8_t throw_side;
			uint8_t saved_state;
			uint8_t saved_step;
			uint8_t squash_step;
			uint8_t volleys;
			uint8_t pad_37[0x1];
			uint16_t attack_object;
		} krusty_balloon;
		struct
		{
			uint8_t pad_01[0x27];
			uint8_t shot_timer;
			uint16_t thrower;
			uint16_t target;
			uint8_t direction;
			uint8_t target_heading;
			uint8_t last_attack_health;
			uint8_t hits;
			uint8_t throws;
			uint8_t throw_side;
			uint8_t saved_state;
			uint8_t saved_step;
			uint8_t squash_step;
			uint8_t volleys;
			uint8_t pad_37[0x1];
			uint16_t attack_object;
		} krusty_balloon_shot;
		struct
		{
			uint8_t pad_01[0x29];
			uint16_t release;
			uint8_t pad_2C[0xC];
			uint16_t released_object;
			uint8_t pad_3A[0x2];
			uint8_t open_time;
			uint8_t list_ended;
			uint16_t trigger_x;
		} krustyland_door;
		struct
		{
			uint8_t pad_01[0x3B];
			uint8_t pause_loops;
			uint8_t swings;
			uint8_t pad_3E[0x5];
			uint8_t vanishes;
		} lumberjack;
		struct
		{
			uint8_t pad_01[0x2D];
			uint8_t phase;
			uint8_t wait;
			uint8_t pad_30[0x2];
			uint8_t actions;
			int16_t wander_x;
		} marge_cloud;
		struct
		{
			uint8_t pad_01[0x3C];
			uint8_t stopped;
		} moe;
		struct
		{
			uint8_t pad_01[0x29];
			uint16_t floor_start;
			uint8_t pad_2C[0x7];
			uint8_t floor_cell;
			uint8_t floor_column;
			uint8_t pad_35[0x3];
			uint16_t floor_row;
		} moes_street_scenery_dropper;
		struct
		{
			uint8_t pad_01[0x3B];
			uint8_t rise_steps;
		} moes_street_scenery_riser;
		struct
		{
			uint8_t pad_01[0x28];
			uint16_t maggie;
			uint8_t wait_frames;
			uint8_t pad_2C[0xE];
			uint8_t maggie_landed;
		} mr_burns;
		struct
		{
			uint8_t pad_01[0x34];
			uint8_t jump_direction;
			uint8_t pad_36[0x6];
			uint8_t loops;
			uint8_t bounced;
			uint8_t pad_3E[0x5];
			uint8_t vanishes;
		} ninja;
		struct
		{
			uint8_t pad_01[0x30];
			uint8_t floor_raised;
			uint8_t pad_32[0x1];
			uint8_t floor_cell;
			uint8_t floor_column;
			uint8_t pad_35[0x3];
			uint16_t floor_row;
			uint8_t pad_3A[0x3];
			uint8_t carried;
			uint8_t pad_3E[0x9];
			uint8_t height;
		} obstacle;
		struct
		{
			uint8_t pad_01[0x42];
			uint8_t vanishes;
			uint8_t setup_count;
		} one_eared_rabbit;
		struct
		{
			uint8_t pad_01[0x29];
			uint16_t floor_start;
			uint8_t pad_2C[0x7];
			uint8_t floor_cell;
			uint8_t floor_column;
			uint8_t pad_35[0x2];
			uint8_t part;
			uint16_t floor_row;
			uint8_t pad_3A[0x3];
			uint8_t held_up;
		} platform_scenery;
		struct
		{
			uint8_t pad_01[0x29];
			int8_t blow_landed;
			uint8_t swings;
			int8_t blows_taken;
			uint8_t attack_facing;
			uint8_t controls;
			uint8_t controls_pressed;
			uint8_t player_state;
			int8_t state_timer;
			uint16_t partner;
			uint8_t status;
			int8_t team_move_number;
			int8_t team_direction;
			uint8_t team_spare;
			uint8_t state_frames;
			int8_t teamed;
			uint8_t pad_3A[0x2];
			uint8_t attack_started;
			uint8_t hold_presses;
			uint8_t blink_frames;
			uint16_t held;
			int8_t heavy_object_presses;
			uint16_t move_hit;
			uint8_t pose_animation;
			int8_t attackers;
			uint8_t sides_taken;
			uint8_t pad_47[0x2];
			uint16_t object_hit;
			uint16_t holder;
			uint8_t combo_step;
			uint8_t jump_attack;
			int8_t frames_since_press;
			uint8_t quick_presses;
			uint8_t pad_51[0x1];
			uint8_t last_life;
			uint16_t attack_gravity;
			uint8_t voice_timer;
		} player;
		struct
		{
			uint8_t pad_01[0x29];
			uint8_t blow_landed;
			uint8_t swings;
			uint8_t blows_taken;
			uint8_t attack_facing;
			uint8_t controls;
			uint8_t controls_pressed;
			uint8_t player_state;
			uint8_t state_timer;
			uint16_t partner;
			uint8_t status;
			uint8_t team_move_number;
			uint8_t team_direction;
			uint8_t team_spare;
			uint8_t state_frames;
			uint8_t teamed;
			uint8_t pad_3A[0x2];
			uint8_t attack_started;
			uint8_t prompt_frames;
			uint8_t blink_frames;
			uint16_t held;
			uint8_t heavy_object_presses;
			uint16_t move_hit;
			uint8_t pose_animation;
			uint8_t attackers;
			uint8_t sides_taken;
			uint8_t pad_47[0x2];
			uint16_t object_hit;
			uint16_t holder;
			uint8_t combo_step;
			uint8_t jump_attack;
			uint8_t frames_since_press;
			uint8_t quick_presses;
			uint8_t pad_51[0x1];
			uint8_t last_life;
			uint16_t attack_gravity;
			uint8_t voice_timer;
		} player_second_sprite;
		struct
		{
			uint8_t pad_01[0x3D];
			uint16_t trigger_x;
		} police_car_door;
		struct
		{
			uint8_t step;
			uint8_t pad_02[0x26];
			uint8_t frame_wait;
			uint8_t portrait_frame;
			uint8_t pad_2A[0x6];
			uint8_t wait;
		} portrait;
		struct
		{
			uint8_t pad_01[0x3D];
			uint16_t leave_x;
		} prop;
		struct
		{
			uint8_t pad_01[0x29];
			uint16_t poses;
		} random_pose_figure;
		struct
		{
			uint8_t pad_01[0x28];
			uint8_t wait_frames;
			uint16_t burns;
		} rescued_maggie;
		struct
		{
			uint8_t pad_01[0x3D];
			uint16_t trigger_x;
		} rising_scenery;
		struct
		{
			uint8_t pad_01[0x3D];
			uint8_t direction;
			uint8_t pad_3F[0x1];
			uint16_t drift_target;
		} rising_zombie;
		struct
		{
			uint8_t pad_01[0x3B];
			uint8_t spare_count;
			uint8_t hit_round;
			uint8_t pad_3E[0x5];
			uint8_t flashing;
		} robot;
		struct
		{
			uint8_t pad_01[0x30];
			uint8_t lying;
			uint8_t pad_32[0xA];
			uint8_t spare_count;
			uint8_t carried;
			uint8_t pad_3E[0x5];
			uint8_t flashing;
		} robot_scrap;
		struct
		{
			uint8_t pad_01[0x2B];
			uint16_t look;
			uint8_t pad_2E[0xE];
			uint8_t stops_left;
			uint8_t carried;
			int16_t run_speed;
			uint8_t pad_40[0x4];
			uint8_t quiet;
			uint8_t pad_45[0xB];
			uint8_t stop_frames;
			uint8_t fast;
		} running_animal;
		struct
		{
			uint8_t pad_01[0x29];
			uint16_t floor_start;
			uint8_t pad_2C[0x7];
			uint8_t floor_cell;
			uint8_t floor_column;
			uint8_t pad_35[0x3];
			uint16_t floor_row;
		} scenery;
		struct
		{
			uint8_t pad_01[0x31];
			uint16_t script;
			uint8_t wait;
			uint8_t pad_35[0x1];
			int16_t acceleration_x;
			int16_t acceleration_y;
			int16_t acceleration_z;
			int8_t landing_floor;
			uint8_t zoom_flags;
			int8_t zoom_step;
			uint8_t pad_3F[0x3];
			int16_t wait_x;
		} scripted_object;
		struct
		{
			uint8_t pad_01[0x2F];
			uint8_t enemies_left;
		} scroll_lock;
		struct
		{
			uint8_t pad_01[0x3B];
			uint8_t food_left;
			uint8_t standing_animation;
			uint16_t pattern;
			uint8_t pad_40[0x7];
			uint8_t food_flags;
			uint8_t pad_48[0x8];
			uint8_t shake_animation_1;
			uint8_t shake_animation_2;
			uint8_t shake_animation_3;
			uint8_t shake_animation_4;
			uint8_t kept_animation;
		} shaking_scenery;
		struct
		{
			uint8_t pad_01[0x3B];
			uint8_t entrance_wait;
		} shovel_goon;
		struct
		{
			uint8_t pad_01[0x3C];
			uint8_t food_dropped;
		} sideshow_bob;
		struct
		{
			uint8_t pad_01[0x27];
			uint8_t time;
			uint16_t speaker;
		} speech_balloon;
		struct
		{
			uint8_t pad_01[0x2D];
			uint8_t phase;
			uint8_t wait;
			uint8_t second;
			uint8_t pad_31[0x1];
			uint8_t direction;
			uint8_t pad_33[0x1];
			uint16_t chase_target;
			uint8_t walk_time;
			uint8_t pad_37[0x3];
			uint8_t apart_time;
			uint8_t pad_3B[0x5];
			uint8_t join_wait;
			uint16_t partner;
			uint8_t together;
		} stage_3_boss;
		struct
		{
			uint8_t pad_01[0x29];
			uint8_t target_wait;
			uint16_t target;
			uint8_t side_direction;
			uint8_t direction;
			uint8_t last_health;
			uint8_t hits;
			uint8_t pad_31[0x1];
			uint8_t charge_direction;
			uint16_t helper_3;
			uint16_t helper_1;
			uint16_t helper_2;
			uint16_t helper_4;
			int16_t throw_wait;
			int16_t walk_time;
			uint16_t charge_time;
		} stage_7_boss;
		struct
		{
			uint8_t pad_01[0x28];
			uint16_t distance;
			uint8_t distance_fraction;
			uint8_t pad_2C[0x1];
			uint8_t side_direction;
			uint8_t direction;
			uint8_t last_health;
			uint8_t hits;
			uint8_t pad_31[0x1];
			uint8_t charge_direction;
			uint16_t helper_3;
			uint16_t helper_1;
			uint16_t helper_2;
			uint16_t helper_4;
			uint16_t throw_wait;
			uint16_t walk_time;
			uint16_t charge_time;
		} stage_7_boss_helper;
		struct
		{
			uint8_t pad_01[0x27];
			uint16_t pair;
			uint16_t next_link;
		} stage_7_link;
		struct
		{
			uint8_t pad_01[0x2C];
			uint8_t phases_left;
			union
			{
				uint16_t phase_and_timer;
				uint8_t phase;
				struct
				{
					uint8_t pad_2E[0x1];
					uint8_t state_timer;
				};
			};
			uint8_t pad_30[0x2];
			uint8_t count_down;
			uint8_t count;
			uint8_t steps_left;
			uint8_t phase_1_hits;
			uint8_t run_speed;
			uint8_t pad_37[0x1];
			uint16_t random;
			uint16_t marked_player;
			uint8_t laugh_frames;
			uint8_t health_mark;
			uint8_t steps;
		} stage_8_boss;
		struct
		{
			uint8_t pad_01[0x2C];
			uint8_t phases_left;
			union
			{
				uint16_t phase_and_timer;
				uint8_t phase;
				struct
				{
					uint8_t pad_2E[0x1];
					uint8_t state_timer;
				};
			};
			uint8_t pad_30[0x2];
			uint8_t count_down;
			uint8_t count;
			uint8_t steps_left;
			uint8_t phase_1_hits;
			uint8_t run_speed;
			uint8_t pad_37[0x1];
			uint16_t random;
			uint16_t marked_player;
			uint8_t laugh_frames;
			uint8_t health_mark;
			uint8_t steps;
			uint8_t pad_3F[0x1];
			uint16_t thrower;
		} stage_8_boss_bomb;
		struct
		{
			uint8_t pad_01[0x29];
			uint8_t actor_wait;
			uint16_t stop_offset;
			uint8_t actor_player;
		} stage_8_end;
		struct
		{
			uint8_t pad_01[0x2D];
			union
			{
				uint16_t phase_and_wait;
				uint8_t phase;
				struct
				{
					uint8_t pad_2E[0x1];
					uint8_t wait;
				};
			};
		} stage_boss;
		struct
		{
			uint8_t pad_01[0x30];
			uint8_t jump_wait;
			uint8_t jumper_player;
			uint8_t legs_flown;
		} stage_end_jumper;
		struct
		{
			uint8_t pad_01[0x2C];
			uint8_t wait;
			uint16_t script;
			uint8_t script_number;
			int16_t acceleration_x;
			int16_t acceleration_y;
			int16_t acceleration_z;
			uint16_t script_target;
			int8_t target_margin;
			uint8_t walk_speed;
			uint8_t landing_height;
			int16_t camera_wait;
			int16_t x_wait;
			uint8_t pad_40[0x2];
			uint8_t script_flags;
			uint16_t child_actor_1;
			uint16_t child_actor_2;
			uint16_t child_actor_3;
			uint16_t child_actor_4;
			uint16_t child_actor_5;
			uint16_t child_actor_6;
			uint16_t child_actor_7;
			uint16_t child_actor_8;
			uint16_t child_actor_9;
			uint16_t child_actor_10;
			uint16_t child_actor_11;
		} story_actor;
		struct
		{
			uint8_t pad_01[0x29];
			uint16_t hub;
			uint8_t pad_2C[0x6];
			uint8_t frame_offset;
			uint8_t pad_33[0x4];
			uint8_t approach_side;
			uint8_t pad_38[0x5];
			uint8_t leave_turn;
			uint8_t angle;
			uint8_t radius;
		} teacup_goon;
		struct
		{
			uint8_t pad_01[0x29];
			uint16_t hub;
			uint8_t pad_2C[0x6];
			uint8_t frame_offset;
			uint8_t pad_33[0x4];
			uint8_t approach_side;
			uint8_t pad_38[0x5];
			uint8_t second_look;
			uint8_t angle;
			uint8_t radius;
		} teacup_goon_piece;
		struct
		{
			uint8_t pad_01[0x29];
			uint16_t hub;
			uint8_t pad_2C[0x5];
			uint8_t riders_out;
			uint8_t frame_offset;
			uint8_t pad_33[0x4];
			uint8_t approach_side;
			uint8_t pad_38[0x2];
			uint8_t arms;
			uint8_t pad_3B[0x2];
			uint8_t too_many_out;
			uint8_t angle;
			uint8_t radius;
		} teacup_goon_ride;
		struct
		{
			uint8_t pad_01[0x29];
			uint16_t hub;
			uint8_t pad_2C[0x4];
			uint8_t riders_on;
			uint8_t riders_out;
			uint8_t frame_offset;
			uint8_t pad_33[0x4];
			uint8_t approach_side;
			uint16_t ride_hub;
			uint8_t riders;
			uint8_t pad_3B[0x1];
			uint8_t turn_time;
			uint8_t too_many_out;
			uint8_t angle;
			uint8_t radius;
		} teacup_goon_ride_arm;
		struct
		{
			uint8_t pad_01[0x3C];
			uint8_t carried;
			uint8_t pad_3E[0x1A];
			uint8_t carrier_kind;
		} throwable;
		struct
		{
			uint8_t pad_01[0x3C];
			uint8_t carried;
		} timed_throwable;
		struct
		{
			uint8_t pad_01[0x3B];
			uint8_t wait;
			uint8_t pad_3D[0x1];
			uint8_t direction;
		} wandering_zombie;
		struct
		{
			uint8_t pad_01[0x3D];
			uint16_t home_x;
			uint16_t device;
		} woman_in_apron;
		struct
		{
			uint8_t pad_01[0x3B];
			uint8_t strike_frames;
			uint8_t pad_3D[0x1];
			uint16_t home_x;
			uint16_t keeper;
		} woman_in_apron_device;
		struct
		{
			uint8_t pad_01[0x3F];
			uint16_t carried_goon;
		} woman_in_green_carrier;
		struct
		{
			uint8_t pad_01[0x29];
			uint8_t target_wait;
			uint16_t target;
			uint8_t side_direction;
			uint8_t direction;
			uint8_t last_health;
			uint8_t hits;
			uint8_t pad_31[0x2];
			uint16_t partner;
		} wrestler;
		struct
		{
			uint8_t pad_01[0x42];
			uint8_t vanishes;
		} zombie;
		struct
		{
			uint8_t pad_01[0x42];
			uint8_t vanishes;
			uint8_t pad_44[0x14];
			uint8_t squeeze_step;
		} zombie_grab;
	};
#else
	union
	{
		struct
		{
			uint16_t draw_next;
			int16_t floor_z;
			uint8_t shadow_player;
			uint16_t sprites;
			uint8_t per_kind_58;
			uint8_t entrance_pending;
			uint8_t per_kind_56;
			uint16_t per_kind_54;
			uint8_t per_kind_53;
			uint8_t per_kind_52;
			uint8_t per_kind_51;
			uint8_t per_kind_50;
			uint8_t per_kind_4F;
			uint8_t per_kind_4E;
			uint8_t per_kind_4D;
			uint16_t per_kind_4B;
			uint8_t pad_15[0x1];
			uint16_t hit_box;
			uint8_t next_floor_cell;
			uint8_t floor_cell;
			uint8_t per_kind_45;
			uint8_t per_kind_44;
			uint8_t per_kind_43;
			int8_t enemy_class;
			uint16_t parent;
			uint8_t per_kind_3F;
			uint8_t per_kind_3E;
			uint8_t carried;
			uint8_t per_kind_3C;
			uint8_t timer;
			uint8_t retarget_time;
			uint16_t target;
			uint8_t per_kind_37;
			uint8_t target_direction;
			uint8_t per_kind_35;
			uint8_t per_kind_34;
			uint8_t hit_from_behind;
			uint8_t per_kind_32;
			uint8_t blocked;
			uint8_t parameter;
			uint16_t target_dy;
			uint16_t target_dx;
			uint16_t behaviour;
			uint8_t action_step;
			uint8_t action;
			uint8_t points;
			uint16_t hit_by;
			uint8_t box_dz;
			int8_t box_dy;
			int8_t box_dx;
			uint8_t box_height;
			uint8_t box_depth;
			uint8_t box_width;
			uint8_t hit;
			uint8_t attack;
			uint8_t damage;
			uint8_t vitality;
			int16_t z_speed;
			uint8_t z_fraction;
			int16_t z;
			int16_t y_speed;
			uint8_t y_fraction;
			int16_t y;
			int16_t x_speed;
			uint8_t x_fraction;
			uint16_t x;
			uint8_t zoom_y;
			uint8_t zoom_x;
			uint8_t attributes;
			uint8_t frame_time;
			uint8_t frame;
			uint8_t animation_flags;
			uint8_t animation;
			uint8_t kind;
			uint8_t pad_5C[0x1];
			uint8_t state;
			int8_t type;
		};
		struct
		{
			uint8_t pad_00[0x35];
			uint16_t palette_effect_job;
		} attract_marge_profile;
		struct
		{
			uint8_t pad_00[0x36];
			uint16_t zoom;
		} attract_opening;
		struct
		{
			uint8_t pad_00[0x37];
			uint8_t move_frames;
			uint8_t pad_38[0x26];
			uint8_t move_step;
		} attract_profile;
		struct
		{
			uint8_t pad_00[0x23];
			uint8_t pose;
		} barney_bystander;
		struct
		{
			uint8_t pad_00[0x18];
			uint8_t attack_health;
			uint8_t flinch_health;
			uint8_t pad_1A[0x6];
			uint8_t bounces;
			uint8_t pad_21[0x4];
			uint8_t charge_timer;
			uint8_t pad_26[0x3];
			uint8_t charged;
			uint16_t chase_target;
			uint8_t pad_2C[0x4];
			uint8_t wait;
			uint8_t phase;
		} bear;
		struct
		{
			uint8_t pad_00[0x18];
			uint8_t attack_health;
			uint8_t flinch_health;
			uint8_t pad_1A[0x6];
			uint8_t bounces;
			uint8_t pad_21[0x4];
			uint8_t charge_timer;
			uint8_t pad_26[0x3];
			uint8_t charged;
			uint16_t chase_target;
			uint8_t pad_2C[0x4];
			uint8_t wait;
			uint8_t landed;
		} bear_boulder;
		struct
		{
			uint8_t pad_00[0xA];
			int16_t rest_height;
			int16_t rest_y;
			uint16_t rest_x;
			uint8_t pad_10[0x8];
			uint8_t attack_health;
			uint8_t flinch_health;
			uint8_t pad_1A[0x6];
			uint8_t bounces;
			uint8_t pad_21[0x4];
			uint8_t charge_timer;
			uint8_t pad_26[0x3];
			uint8_t charged;
			uint16_t chase_target;
			uint8_t pad_2C[0x4];
			uint8_t wait;
			uint8_t phase;
			uint8_t number;
		} bear_part;
		struct
		{
			uint8_t pad_00[0x22];
			uint8_t carried;
		} bird_item;
		struct
		{
			uint8_t pad_00[0x23];
			uint8_t hits_left;
		} bleeding_gums_murphy;
		struct
		{
			uint8_t pad_00[0x20];
			uint16_t parent_x;
		} bluebird;
		struct
		{
			uint8_t pad_00[0x1B];
			uint8_t flight_step;
			uint8_t flight;
			uint8_t press_rate;
			uint8_t press_wait;
			uint8_t lie_time;
			uint8_t too_small;
			uint8_t in_game;
			uint8_t lift_time;
			uint8_t pad_23[0x4];
			uint16_t blower;
			uint16_t middle_part;
			uint16_t flyer;
			uint8_t growing;
			uint16_t size;
			uint8_t pad_30[0x1];
			int16_t growth;
			uint16_t height_zoom;
			uint16_t width_zoom;
		} bonus_1;
		struct
		{
			uint8_t pad_00[0x1A];
			uint8_t result_place;
			uint8_t pad_1B[0x1];
			uint8_t sign_kept_animation;
			uint8_t pad_1D[0x3];
			uint8_t quiet_frames;
			uint8_t pad_21[0xD];
			uint8_t reaction_time;
			uint8_t reaction;
			uint8_t pad_30[0x2D];
			uint16_t level;
		} bonus_2;
		struct
		{
			uint8_t pad_00[0x17];
			uint8_t no_points;
			uint8_t hop;
			uint8_t points_shown;
			uint8_t place;
			uint16_t text;
			int8_t text_wait;
			uint16_t text_cursor;
			uint8_t pad_20[0x10];
			uint8_t look;
		} bonus_results;
		struct
		{
			uint8_t pad_00[0x20];
			uint8_t turn;
			uint8_t heading;
		} boss_ball;
		struct
		{
			uint8_t pad_00[0x35];
			uint8_t open;
			uint16_t other_half;
		} boss_door;
		struct
		{
			uint8_t pad_00[0x9];
			uint8_t full_vitality;
			uint16_t shade_job;
			uint8_t shade_level;
		} boss_shade;
		struct
		{
			uint8_t pad_00[0x30];
			uint8_t frames_left;
		} boss_speech_balloon;
		struct
		{
			uint8_t pad_00[0x22];
			int8_t wait_count;
		} boulder;
		struct
		{
			uint8_t pad_00[0x7];
			uint8_t carrier_kind;
			uint8_t pad_08[0x1B];
			uint8_t bounces_left;
			uint8_t pad_24[0x4];
			uint8_t done;
			uint8_t pad_29[0xB];
			uint16_t owner;
		} bouncing_prop;
		struct
		{
			uint8_t pad_00[0x7];
			uint8_t carrier_kind;
			uint8_t pad_08[0x1A];
			uint8_t carried;
			uint8_t flight_count;
		} bouncing_throwable;
		struct
		{
			uint8_t pad_00[0x24];
			uint8_t fuse;
		} burns_bomb;
		struct
		{
			uint8_t pad_00[0x36];
			uint16_t piece;
		} burns_breakout;
		struct
		{
			uint8_t pad_00[0x37];
			uint8_t blink_frames;
		} burns_debris;
		struct
		{
			uint8_t pad_00[0x35];
			uint16_t robot;
		} burns_held_part;
		struct
		{
			uint8_t pad_00[0x18];
			uint16_t walk_frames;
			uint16_t held_part;
			uint8_t holding_part;
			int16_t part_frames;
			uint8_t shots_fired;
			int16_t volley_frames;
			uint8_t bombs_lobbed;
			int16_t lob_frames;
			uint8_t pad_25[0x1];
			uint16_t maggie;
			uint8_t pad_28[0x2];
			uint8_t attack_choice;
			uint8_t form_extra;
			uint8_t pad_2C[0x2];
			uint8_t walk_direction;
			uint8_t form_base;
			uint8_t health_mark;
			uint8_t target_heading;
			uint8_t aim;
			uint16_t target_player;
			uint8_t target_frames;
			uint8_t wait_frames;
			uint8_t step;
		} burns_robot;
		struct
		{
			uint8_t pad_00[0x36];
			uint8_t arm_frames;
		} burns_shot;
		struct
		{
			uint8_t pad_00[0x37];
			uint8_t flight_frames;
		} burns_tossed_part;
		struct
		{
			uint8_t pad_00[0x20];
			uint8_t turn;
			uint8_t direction;
			uint8_t speed;
			uint8_t chases_left;
		} buzzing_chaser;
		struct
		{
			uint8_t pad_00[0x20];
			uint16_t trigger_x;
			uint8_t pad_22[0x12];
			uint16_t animations;
		} bystander;
		struct
		{
			uint8_t pad_00[0x1B];
			uint8_t idle_frames;
			uint8_t pad_1C[0x6];
			uint8_t idle_number;
		} caged_gorilla;
		struct
		{
			uint8_t pad_00[0x24];
			uint8_t timer;
			uint8_t spawned;
			uint8_t pad_26[0x9];
			uint8_t spawn_list;
		} car_doors;
		struct
		{
			uint8_t pad_00[0x22];
			uint8_t carried;
		} carried_obstacle;
		struct
		{
			uint8_t pad_00[0x1B];
			uint8_t holds_food;
			uint8_t pad_1C[0xA];
			uint16_t floor_row;
			uint8_t pad_28[0x3];
			uint8_t floor_column;
			uint8_t floor_cell;
		} cemetery_obstacle;
		struct
		{
			uint8_t pad_00[0x26];
			uint16_t floor_row;
			uint8_t part;
			uint8_t pad_29[0x2];
			uint8_t floor_column;
			uint8_t floor_cell;
			uint8_t pad_2D[0x7];
			uint16_t floor_start;
		} charging_scenery;
		struct
		{
			uint8_t pad_00[0xE];
			int16_t kept_height;
			uint8_t pad_10[0x12];
			uint8_t sweep_way;
			uint8_t pad_23[0x2];
			uint8_t sweep_rate;
			uint8_t pad_26[0x2];
			uint8_t bob_phase;
			uint8_t pad_29[0x7];
			uint16_t heading;
			uint16_t stay_time;
		} cloud_devil;
		struct
		{
			uint8_t pad_00[0x1B];
			uint8_t setup_count;
			uint8_t vanishes;
			uint8_t pad_1D[0x6];
			uint8_t hops_left;
		} clown_on_ball;
		struct
		{
			uint8_t pad_00[0x1C];
			uint8_t vanishes;
		} donut;
		struct
		{
			uint8_t pad_00[0x20];
			uint16_t open_x;
			uint8_t pad_22[0x2];
			uint8_t timer;
			uint8_t spawned;
			uint8_t pad_26[0x9];
			uint8_t spawn_list;
		} door;
		struct
		{
			uint8_t pad_00[0xC];
			uint8_t flash_time;
			uint8_t routine_step;
			uint8_t bounced_in_depth;
			uint8_t bounced_across;
			uint8_t hit_count;
			uint8_t change_step;
			uint8_t pad_12[0x8];
			uint8_t resume_step;
			uint8_t leap_distance;
			uint8_t keeps_acting;
			uint8_t pad_1D[0x1];
			uint16_t chain;
			uint8_t pad_20[0x3];
			uint8_t legs_left;
			uint8_t pad_24[0x4];
			uint8_t side_flip;
			uint8_t pad_29[0x5];
			uint8_t phase;
		} dreamland_boss;
		struct
		{
			uint8_t pad_00[0xC];
			int16_t next_dz;
			int16_t next_dx;
			uint8_t hit_count;
			uint8_t change_step;
			uint8_t pad_12[0x8];
			uint8_t resume_step;
			int8_t leap_distance;
			uint8_t keeps_acting;
			uint8_t pad_1D[0x1];
			uint16_t chain_head;
			uint8_t next_distance;
			int8_t next_direction;
			uint8_t pad_22[0x1];
			uint8_t path_wait;
			uint8_t pad_24[0x4];
			int8_t direction;
			uint8_t pad_29[0x1];
			int8_t queued_direction;
			uint8_t lead_attributes;
			uint8_t pad_2C[0x1];
			uint8_t link_index;
			uint8_t phase;
			uint8_t pad_2F[0x1];
			uint16_t previous_link;
			uint16_t next_link;
			uint16_t chain_base;
		} dreamland_boss_chain;
		struct
		{
			uint8_t pad_00[0xC];
			int16_t next_dz;
			uint8_t bounced_in_depth;
			uint8_t lash_index;
			uint8_t sound_time;
			uint8_t change_step;
			uint8_t pad_12[0x6];
			uint8_t holder_attributes;
			uint8_t pad_19[0x1];
			uint8_t resume_step;
			uint8_t leap_distance;
			uint8_t keeps_acting;
			uint8_t pad_1D[0x1];
			uint16_t chain_head;
			uint8_t next_distance;
			uint8_t next_direction;
			uint8_t pad_22[0x1];
			uint8_t path_wait;
			uint8_t pad_24[0x1];
			uint8_t lash_time;
			uint8_t pad_26[0x2];
			uint8_t direction;
			uint8_t pad_29[0x1];
			uint8_t queued_direction;
			uint8_t lead_attributes;
			int8_t path_loops;
			uint8_t link_index;
			uint8_t phase;
			uint8_t pad_2F[0x1];
			uint16_t previous_link;
			uint16_t path;
			uint16_t chain_base;
		} dreamland_boss_chain_head;
		struct
		{
			uint8_t pad_00[0x2D];
			uint8_t drop_animation;
		} dreamland_obstacle;
		struct
		{
			uint8_t pad_00[0x22];
			uint8_t child_out;
			uint8_t let_outs_left;
		} drink_vendor;
		struct
		{
			uint8_t pad_00[0x1A];
			uint8_t step_level;
			uint8_t pad_1B[0x7];
			uint8_t way_round;
			uint8_t count;
			uint8_t pad_24[0x4];
			uint8_t side;
			uint8_t pad_29[0x1];
			uint8_t aimed_direction;
			uint8_t walk_quarter;
			uint8_t pad_2C[0x1];
			uint8_t not_behind_target;
		} enemy;
		struct
		{
			uint8_t pad_00[0x12];
			uint16_t frame_sound;
			uint8_t pad_14[0x4];
			uint8_t kept_attributes;
			uint8_t pad_19[0x1];
			uint8_t step_level;
			uint8_t pad_1B[0x1];
			uint8_t vanishes;
			uint8_t pad_1D[0x5];
			uint8_t way_round;
			uint8_t count;
			uint8_t pad_24[0x4];
			uint8_t side;
			uint8_t pad_29[0x1];
			uint8_t aimed_direction;
			uint8_t walk_quarter;
			uint8_t pad_2C[0x1];
			uint8_t not_behind_target;
		} enemy_hurt;
		struct
		{
			uint8_t pad_00[0x1A];
			uint8_t step_level;
			uint8_t pad_1B[0x5];
			int16_t slow_down;
			uint8_t way_round;
			uint8_t count;
			uint8_t pad_24[0x4];
			uint8_t side;
			uint8_t pad_29[0x1];
			uint8_t aimed_direction;
			uint8_t walk_quarter;
			uint8_t pad_2C[0x1];
			uint8_t not_behind_target;
		} enemy_rush;
		struct
		{
			uint8_t pad_00[0x1A];
			uint8_t step_level;
			uint8_t pad_1B[0x5];
			int16_t flight_x_speed;
			uint8_t way_round;
			uint8_t count;
			uint8_t pad_24[0x4];
			uint8_t side;
			uint8_t pad_29[0x1];
			uint8_t aimed_direction;
			uint8_t walk_quarter;
			uint8_t pad_2C[0x1];
			uint8_t not_behind_target;
		} enemy_sent_flying;
		struct
		{
			uint8_t pad_00[0x1A];
			uint8_t step_level;
			uint8_t pad_1B[0x5];
			int16_t spin_x_speed;
			uint8_t way_round;
			uint8_t count;
			uint8_t pad_24[0x4];
			uint8_t side;
			uint8_t pad_29[0x1];
			uint8_t aimed_direction;
			uint8_t walk_quarter;
			uint8_t pad_2C[0x1];
			uint8_t not_behind_target;
		} enemy_spin;
		struct
		{
			uint8_t pad_00[0x1A];
			uint8_t step_level;
			uint8_t pad_1B[0x6];
			uint8_t wander_direction;
			uint8_t way_round;
			uint8_t count;
			uint8_t pad_24[0x4];
			uint8_t side;
			uint8_t pad_29[0x1];
			uint8_t aimed_direction;
			uint8_t walk_quarter;
			uint8_t pad_2C[0x1];
			uint8_t not_behind_target;
		} enemy_wander;
		struct
		{
			uint8_t pad_00[0x1A];
			uint8_t step_level;
			uint8_t pad_1B[0x7];
			uint8_t end_enemies;
			uint8_t count;
			uint8_t pad_24[0x4];
			uint8_t side;
			uint8_t pad_29[0x1];
			uint8_t aimed_direction;
			uint8_t walk_quarter;
			uint8_t pad_2C[0x1];
			uint8_t not_behind_target;
			uint8_t pad_2E[0x1];
			uint8_t next_wave_enemies;
			uint8_t pad_30[0x4];
			uint16_t spawns;
			uint8_t pad_36[0x1];
			uint8_t wave;
		} enemy_waves;
		struct
		{
			uint8_t pad_00[0x7];
			uint8_t squeeze_step;
			uint8_t pad_08[0x16];
			uint16_t carried_object;
			uint8_t speed;
			int8_t direction;
			uint8_t route_floor;
		} fat_goon;
		struct
		{
			uint8_t pad_00[0x7];
			uint8_t squeeze_step;
			uint8_t pad_08[0x16];
			uint16_t carried_object;
			uint8_t speed;
			uint8_t direction;
			uint8_t route_floor;
			uint8_t appear_wait;
		} fat_goon_delayed;
		struct
		{
			uint8_t pad_00[0x7];
			uint8_t squeeze_step;
			uint8_t pad_08[0x16];
			uint16_t carried_object;
			uint8_t speed;
			uint8_t direction;
			uint8_t route_floor;
			uint8_t route_wait;
		} fat_goon_drop;
		struct
		{
			uint8_t pad_00[0x7];
			uint8_t squeeze_step;
			uint8_t pad_08[0x16];
			uint16_t carried_object;
			uint8_t speed;
			uint8_t direction;
			uint8_t route_floor;
			uint8_t entrance_wait;
		} fat_goon_entrance;
		struct
		{
			uint8_t pad_00[0x7];
			uint8_t squeeze_step;
			uint8_t pad_08[0x12];
			uint8_t start_cell;
			uint8_t pad_1B[0x3];
			uint16_t carried_object;
			uint8_t speed;
			uint8_t direction;
			uint8_t route_floor;
			uint8_t carry_time;
		} fat_goon_thrower;
		struct
		{
			uint8_t pad_00[0x1C];
			uint8_t vanishes;
			uint8_t pad_1D[0x3];
			uint16_t start_x;
			uint8_t pad_22[0x1];
			uint8_t throws_left;
		} fireman_goon;
		struct
		{
			uint8_t pad_00[0x26];
			uint16_t floor_row;
			uint8_t part;
			uint8_t pad_29[0x2];
			uint8_t floor_column;
			uint8_t floor_cell;
			uint8_t pad_2D[0x7];
			uint16_t floor_start;
		} floor_blocker;
		struct
		{
			uint8_t pad_00[0xC];
			int16_t descent_y_speed;
			int16_t kept_height;
			uint8_t pad_10[0x7];
			uint8_t throw_count;
			uint8_t pad_18[0x8];
			uint16_t descent_slowdown;
			uint8_t sweep_way;
			uint8_t shots_left;
			uint8_t pad_24[0x1];
			uint8_t sweep_rate;
			uint8_t pad_26[0x2];
			uint8_t bob_phase;
			uint8_t pad_29[0x7];
			uint16_t heading;
			uint16_t stay_time;
		} flying_saxophone;
		struct
		{
			uint8_t pad_00[0x20];
			uint16_t bounce_speed;
			uint8_t pad_22[0x1];
			uint8_t bounces_left;
			uint8_t pad_24[0x10];
			uint16_t source;
		} food_jump_out;
		struct
		{
			uint8_t pad_00[0x20];
			uint8_t life_frames;
			uint8_t pad_21[0xF];
			int8_t steps;
		} football_line_piece;
		struct
		{
			uint8_t pad_00[0x19];
			uint8_t attack_health;
			uint8_t flinch_health;
			uint8_t pad_1B[0x3];
			uint8_t throw_wait;
			uint8_t pad_1F[0x1];
			uint8_t charge_wait;
			uint8_t hurt_pose;
			uint8_t pad_22[0x1];
			uint8_t runs_to_rest;
			uint8_t pad_24[0x4];
			uint8_t wrong_way;
			uint8_t speed;
			uint16_t chase_target;
			int8_t turn;
			uint8_t direction;
			uint8_t pad_2E[0x2];
			union
			{
				uint16_t phase_and_wait;
				uint8_t wait;
				struct
				{
					uint8_t pad_30[0x1];
					uint8_t phase;
				};
			};
		} football_player;
		struct
		{
			uint8_t pad_00[0x20];
			uint8_t flight_frames;
		} football_thrown;
		struct
		{
			uint8_t pad_00[0x20];
			int16_t drop_x_offset;
			uint8_t drop_unused;
			uint8_t pad_23[0x11];
			uint16_t stage_x;
		} ghost_on_rope;
		struct
		{
			uint8_t pad_00[0x22];
			uint8_t food_dropped;
		} girl_with_food;
		struct
		{
			uint8_t pad_00[0x7];
			uint8_t squeeze_step;
			uint8_t pad_08[0x18];
			uint16_t trigger_x;
			uint8_t pad_22[0x1];
			uint8_t entrance_wait;
			uint8_t pad_24[0x9];
			int8_t not_behind_target;
		} goon;
		struct
		{
			uint8_t pad_00[0x7];
			uint8_t squeeze_step;
			uint8_t pad_08[0x18];
			uint16_t heading;
			uint8_t pad_22[0x1];
			uint8_t entrance_wait;
			uint8_t pad_24[0x9];
			uint8_t not_behind_target;
		} goon_delayed;
		struct
		{
			uint8_t pad_00[0x7];
			uint8_t squeeze_step;
			uint8_t pad_08[0x16];
			uint16_t balloon;
			uint16_t trigger_x;
			uint8_t pad_22[0x1];
			uint8_t entrance_wait;
			uint8_t pad_24[0x9];
			uint8_t not_behind_target;
		} goon_descent;
		struct
		{
			uint8_t pad_00[0x7];
			uint8_t squeeze_step;
			uint8_t pad_08[0x18];
			uint16_t trigger_x;
			uint8_t pad_22[0x1];
			uint8_t entrance_wait;
			uint8_t pad_24[0x9];
			uint8_t not_behind_target;
			uint8_t flight;
		} goon_hat;
		struct
		{
			uint8_t pad_00[0x7];
			uint8_t squeeze_step;
			uint8_t pad_08[0x18];
			uint16_t trigger_x;
			uint8_t lift_step;
			uint8_t wait;
			uint8_t pad_24[0x9];
			uint8_t not_behind_target;
		} goon_lift_part;
		struct
		{
			uint8_t pad_00[0x1C];
			uint8_t vanishes;
			uint8_t pad_1D[0x3];
			uint16_t entrance_x;
		} gorilla;
		struct
		{
			uint8_t pad_00[0x7];
			uint8_t squeeze_step;
		} grabber;
		struct
		{
			uint8_t pad_00[0x12];
			uint16_t frame_sound;
			uint8_t pad_14[0x8];
			uint8_t vanishes;
		} grabbing_zombie;
		struct
		{
			uint8_t pad_00[0x20];
			uint16_t trigger_x;
			uint8_t pad_22[0x1];
			uint8_t entrance_wait;
		} hat_goon;
		struct
		{
			uint8_t pad_00[0x1E];
			uint16_t hat;
			uint16_t trigger_x;
			uint8_t pad_22[0x1];
			uint8_t entrance_wait;
		} hat_goon_throw;
		struct
		{
			uint8_t pad_00[0x20];
			uint16_t trigger_x;
			uint8_t start_flags;
			uint8_t entrance_wait;
		} hat_goon_waiting;
		struct
		{
			uint8_t pad_00[0x26];
			uint16_t floor_row;
			uint8_t pad_28[0x3];
			uint8_t floor_column;
			uint8_t floor_cell;
		} heavy_obstacle;
		struct
		{
			uint8_t pad_00[0x2A];
			int16_t player_height;
			int16_t player_y;
			uint8_t pad_2E[0x2];
			uint16_t time;
			uint8_t step;
			uint16_t player;
			uint16_t scroll_x;
			uint8_t tries;
		} hurry_up;
		struct
		{
			uint8_t pad_00[0x22];
			uint8_t food_dropped;
		} item_carrier;
		struct
		{
			uint8_t pad_00[0x23];
			uint8_t hits_left;
		} kent_brockman;
		struct
		{
			uint8_t pad_00[0x24];
			uint8_t timer;
		} kid_in_sunglasses;
		struct
		{
			uint8_t pad_00[0xF];
			uint8_t fighting_kind;
			uint8_t pad_10[0xB];
			uint8_t first_form;
			uint8_t vanishes;
			uint8_t pad_1D[0x3];
			uint16_t entrance_slowdown;
		} knight;
		struct
		{
			uint8_t pad_00[0x26];
			uint16_t attack_object;
			uint8_t pad_28[0x1];
			uint8_t volleys;
			uint8_t squash_step;
			uint8_t saved_step;
			uint8_t saved_state;
			uint8_t throw_side;
			uint8_t throws;
			uint8_t hits;
			uint8_t last_attack_health;
			uint8_t target_heading;
			uint8_t direction;
			uint16_t target;
			uint8_t target_time;
			uint8_t balloon_timer;
			uint8_t step;
		} krusty_balloon;
		struct
		{
			uint8_t pad_00[0x26];
			uint16_t attack_object;
			uint8_t pad_28[0x1];
			uint8_t volleys;
			uint8_t squash_step;
			uint8_t saved_step;
			uint8_t saved_state;
			uint8_t throw_side;
			uint8_t throws;
			uint8_t hits;
			uint8_t last_attack_health;
			uint8_t target_heading;
			uint8_t direction;
			uint16_t target;
			uint16_t thrower;
			uint8_t shot_timer;
		} krusty_balloon_shot;
		struct
		{
			uint8_t pad_00[0x20];
			uint16_t trigger_x;
			uint8_t list_ended;
			uint8_t open_time;
			uint8_t pad_24[0x2];
			uint16_t released_object;
			uint8_t pad_28[0xC];
			uint16_t release;
		} krustyland_door;
		struct
		{
			uint8_t pad_00[0x1C];
			uint8_t vanishes;
			uint8_t pad_1D[0x5];
			uint8_t swings;
			uint8_t pause_loops;
		} lumberjack;
		struct
		{
			uint8_t pad_00[0x2B];
			int16_t wander_x;
			uint8_t actions;
			uint8_t pad_2E[0x2];
			uint8_t wait;
			uint8_t phase;
		} marge_cloud;
		struct
		{
			uint8_t pad_00[0x22];
			uint8_t stopped;
		} moe;
		struct
		{
			uint8_t pad_00[0x26];
			uint16_t floor_row;
			uint8_t pad_28[0x3];
			uint8_t floor_column;
			uint8_t floor_cell;
			uint8_t pad_2D[0x7];
			uint16_t floor_start;
		} moes_street_scenery_dropper;
		struct
		{
			uint8_t pad_00[0x23];
			uint8_t rise_steps;
		} moes_street_scenery_riser;
		struct
		{
			uint8_t pad_00[0x25];
			uint8_t maggie_landed;
			uint8_t pad_26[0xE];
			uint8_t wait_frames;
			uint16_t maggie;
		} mr_burns;
		struct
		{
			uint8_t pad_00[0x1C];
			uint8_t vanishes;
			uint8_t pad_1D[0x5];
			uint8_t bounced;
			uint8_t loops;
			uint8_t pad_24[0x6];
			uint8_t jump_direction;
		} ninja;
		struct
		{
			uint8_t pad_00[0x18];
			uint8_t height;
			uint8_t pad_19[0x9];
			uint8_t carried;
			uint8_t pad_23[0x3];
			uint16_t floor_row;
			uint8_t pad_28[0x3];
			uint8_t floor_column;
			uint8_t floor_cell;
			uint8_t pad_2D[0x1];
			uint8_t floor_raised;
		} obstacle;
		struct
		{
			uint8_t pad_00[0x1B];
			uint8_t setup_count;
			uint8_t vanishes;
		} one_eared_rabbit;
		struct
		{
			uint8_t pad_00[0x22];
			uint8_t held_up;
			uint8_t pad_23[0x3];
			uint16_t floor_row;
			uint8_t part;
			uint8_t pad_29[0x2];
			uint8_t floor_column;
			uint8_t floor_cell;
			uint8_t pad_2D[0x7];
			uint16_t floor_start;
		} platform_scenery;
		struct
		{
			uint8_t pad_00[0xA];
			uint8_t voice_timer;
			uint16_t attack_gravity;
			uint8_t last_life;
			uint8_t pad_0E[0x1];
			uint8_t quick_presses;
			int8_t frames_since_press;
			uint8_t jump_attack;
			uint8_t combo_step;
			uint16_t holder;
			uint16_t object_hit;
			uint8_t pad_17[0x2];
			uint8_t sides_taken;
			int8_t attackers;
			uint8_t pose_animation;
			uint16_t move_hit;
			int8_t heavy_object_presses;
			uint16_t held;
			uint8_t blink_frames;
			uint8_t hold_presses;
			uint8_t attack_started;
			uint8_t pad_24[0x2];
			int8_t teamed;
			uint8_t state_frames;
			uint8_t team_spare;
			int8_t team_direction;
			int8_t team_move_number;
			uint8_t status;
			uint16_t partner;
			int8_t state_timer;
			uint8_t player_state;
			uint8_t controls_pressed;
			uint8_t controls;
			uint8_t attack_facing;
			int8_t blows_taken;
			uint8_t swings;
			int8_t blow_landed;
		} player;
		struct
		{
			uint8_t pad_00[0xA];
			uint8_t voice_timer;
			uint16_t attack_gravity;
			uint8_t last_life;
			uint8_t pad_0E[0x1];
			uint8_t quick_presses;
			uint8_t frames_since_press;
			uint8_t jump_attack;
			uint8_t combo_step;
			uint16_t holder;
			uint16_t object_hit;
			uint8_t pad_17[0x2];
			uint8_t sides_taken;
			uint8_t attackers;
			uint8_t pose_animation;
			uint16_t move_hit;
			uint8_t heavy_object_presses;
			uint16_t held;
			uint8_t blink_frames;
			uint8_t prompt_frames;
			uint8_t attack_started;
			uint8_t pad_24[0x2];
			uint8_t teamed;
			uint8_t state_frames;
			uint8_t team_spare;
			uint8_t team_direction;
			uint8_t team_move_number;
			uint8_t status;
			uint16_t partner;
			uint8_t state_timer;
			uint8_t player_state;
			uint8_t controls_pressed;
			uint8_t controls;
			uint8_t attack_facing;
			uint8_t blows_taken;
			uint8_t swings;
			uint8_t blow_landed;
		} player_second_sprite;
		struct
		{
			uint8_t pad_00[0x20];
			uint16_t trigger_x;
		} police_car_door;
		struct
		{
			uint8_t pad_00[0x2F];
			uint8_t wait;
			uint8_t pad_30[0x6];
			uint8_t portrait_frame;
			uint8_t frame_wait;
			uint8_t pad_38[0x26];
			uint8_t step;
		} portrait;
		struct
		{
			uint8_t pad_00[0x20];
			uint16_t leave_x;
		} prop;
		struct
		{
			uint8_t pad_00[0x34];
			uint16_t poses;
		} random_pose_figure;
		struct
		{
			uint8_t pad_00[0x34];
			uint16_t burns;
			uint8_t wait_frames;
		} rescued_maggie;
		struct
		{
			uint8_t pad_00[0x20];
			uint16_t trigger_x;
		} rising_scenery;
		struct
		{
			uint8_t pad_00[0x1E];
			uint16_t drift_target;
			uint8_t pad_20[0x1];
			uint8_t direction;
		} rising_zombie;
		struct
		{
			uint8_t pad_00[0x1C];
			uint8_t flashing;
			uint8_t pad_1D[0x5];
			uint8_t hit_round;
			uint8_t spare_count;
		} robot;
		struct
		{
			uint8_t pad_00[0x1C];
			uint8_t flashing;
			uint8_t pad_1D[0x5];
			uint8_t carried;
			uint8_t spare_count;
			uint8_t pad_24[0xA];
			uint8_t lying;
		} robot_scrap;
		struct
		{
			uint8_t pad_00[0xE];
			uint8_t fast;
			uint8_t stop_frames;
			uint8_t pad_10[0xB];
			uint8_t quiet;
			uint8_t pad_1C[0x4];
			int16_t run_speed;
			uint8_t carried;
			uint8_t stops_left;
			uint8_t pad_24[0xE];
			uint16_t look;
		} running_animal;
		struct
		{
			uint8_t pad_00[0x26];
			uint16_t floor_row;
			uint8_t pad_28[0x3];
			uint8_t floor_column;
			uint8_t floor_cell;
			uint8_t pad_2D[0x7];
			uint16_t floor_start;
		} scenery;
		struct
		{
			uint8_t pad_00[0x1C];
			int16_t wait_x;
			uint8_t pad_1E[0x3];
			int8_t zoom_step;
			uint8_t zoom_flags;
			int8_t landing_floor;
			int16_t acceleration_z;
			int16_t acceleration_y;
			int16_t acceleration_x;
			uint8_t pad_2A[0x1];
			uint8_t wait;
			uint16_t script;
		} scripted_object;
		struct
		{
			uint8_t pad_00[0x2F];
			uint8_t enemies_left;
		} scroll_lock;
		struct
		{
			uint8_t pad_00[0xB];
			uint8_t kept_animation;
			uint8_t shake_animation_4;
			uint8_t shake_animation_3;
			uint8_t shake_animation_2;
			uint8_t shake_animation_1;
			uint8_t pad_10[0x8];
			uint8_t food_flags;
			uint8_t pad_19[0x7];
			uint16_t pattern;
			uint8_t standing_animation;
			uint8_t food_left;
		} shaking_scenery;
		struct
		{
			uint8_t pad_00[0x23];
			uint8_t entrance_wait;
		} shovel_goon;
		struct
		{
			uint8_t pad_00[0x22];
			uint8_t food_dropped;
		} sideshow_bob;
		struct
		{
			uint8_t pad_00[0x35];
			uint16_t speaker;
			uint8_t time;
		} speech_balloon;
		struct
		{
			uint8_t pad_00[0x1C];
			uint8_t together;
			uint16_t partner;
			uint8_t join_wait;
			uint8_t pad_20[0x5];
			uint8_t apart_time;
			uint8_t pad_26[0x3];
			uint8_t walk_time;
			uint16_t chase_target;
			uint8_t pad_2C[0x1];
			uint8_t direction;
			uint8_t pad_2E[0x1];
			uint8_t second;
			uint8_t wait;
			uint8_t phase;
		} stage_3_boss;
		struct
		{
			uint8_t pad_00[0x1F];
			uint16_t charge_time;
			int16_t walk_time;
			int16_t throw_wait;
			uint16_t helper_4;
			uint16_t helper_2;
			uint16_t helper_1;
			uint16_t helper_3;
			uint8_t charge_direction;
			uint8_t pad_2E[0x1];
			uint8_t hits;
			uint8_t last_health;
			uint8_t direction;
			uint8_t side_direction;
			uint16_t target;
			uint8_t target_wait;
		} stage_7_boss;
		struct
		{
			uint8_t pad_00[0x1F];
			uint16_t charge_time;
			uint16_t walk_time;
			uint16_t throw_wait;
			uint16_t helper_4;
			uint16_t helper_2;
			uint16_t helper_1;
			uint16_t helper_3;
			uint8_t charge_direction;
			uint8_t pad_2E[0x1];
			uint8_t hits;
			uint8_t last_health;
			uint8_t direction;
			uint8_t side_direction;
			uint8_t pad_33[0x1];
			uint8_t distance_fraction;
			uint16_t distance;
		} stage_7_boss_helper;
		struct
		{
			uint8_t pad_00[0x34];
			uint16_t next_link;
			uint16_t pair;
		} stage_7_link;
		struct
		{
			uint8_t pad_00[0x21];
			uint8_t steps;
			uint8_t health_mark;
			uint8_t laugh_frames;
			uint16_t marked_player;
			uint16_t random;
			uint8_t pad_28[0x1];
			uint8_t run_speed;
			uint8_t phase_1_hits;
			uint8_t steps_left;
			uint8_t count;
			uint8_t count_down;
			uint8_t pad_2E[0x2];
			union
			{
				uint16_t phase_and_timer;
				uint8_t state_timer;
				struct
				{
					uint8_t pad_30[0x1];
					uint8_t phase;
				};
			};
			uint8_t phases_left;
		} stage_8_boss;
		struct
		{
			uint8_t pad_00[0x1E];
			uint16_t thrower;
			uint8_t pad_20[0x1];
			uint8_t steps;
			uint8_t health_mark;
			uint8_t laugh_frames;
			uint16_t marked_player;
			uint16_t random;
			uint8_t pad_28[0x1];
			uint8_t run_speed;
			uint8_t phase_1_hits;
			uint8_t steps_left;
			uint8_t count;
			uint8_t count_down;
			uint8_t pad_2E[0x2];
			union
			{
				uint16_t phase_and_timer;
				uint8_t state_timer;
				struct
				{
					uint8_t pad_30[0x1];
					uint8_t phase;
				};
			};
			uint8_t phases_left;
		} stage_8_boss_bomb;
		struct
		{
			uint8_t pad_00[0x32];
			uint8_t actor_player;
			uint16_t stop_offset;
			uint8_t actor_wait;
		} stage_8_end;
		struct
		{
			uint8_t pad_00[0x30];
			union
			{
				uint16_t phase_and_wait;
				uint8_t wait;
				struct
				{
					uint8_t pad_30[0x1];
					uint8_t phase;
				};
			};
		} stage_boss;
		struct
		{
			uint8_t pad_00[0x2C];
			uint8_t legs_flown;
			uint8_t jumper_player;
			uint8_t jump_wait;
		} stage_end_jumper;
		struct
		{
			uint8_t pad_00[0x7];
			uint16_t child_actor_11;
			uint16_t child_actor_10;
			uint16_t child_actor_9;
			uint16_t child_actor_8;
			uint16_t child_actor_7;
			uint16_t child_actor_6;
			uint16_t child_actor_5;
			uint16_t child_actor_4;
			uint16_t child_actor_3;
			uint16_t child_actor_2;
			uint16_t child_actor_1;
			uint8_t script_flags;
			uint8_t pad_1E[0x2];
			int16_t x_wait;
			int16_t camera_wait;
			uint8_t landing_height;
			uint8_t walk_speed;
			int8_t target_margin;
			uint16_t script_target;
			int16_t acceleration_z;
			int16_t acceleration_y;
			int16_t acceleration_x;
			uint8_t script_number;
			uint16_t script;
			uint8_t wait;
		} story_actor;
		struct
		{
			uint8_t pad_00[0x20];
			uint8_t radius;
			uint8_t angle;
			uint8_t leave_turn;
			uint8_t pad_23[0x5];
			uint8_t approach_side;
			uint8_t pad_29[0x4];
			uint8_t frame_offset;
			uint8_t pad_2E[0x6];
			uint16_t hub;
		} teacup_goon;
		struct
		{
			uint8_t pad_00[0x20];
			uint8_t radius;
			uint8_t angle;
			uint8_t second_look;
			uint8_t pad_23[0x5];
			uint8_t approach_side;
			uint8_t pad_29[0x4];
			uint8_t frame_offset;
			uint8_t pad_2E[0x6];
			uint16_t hub;
		} teacup_goon_piece;
		struct
		{
			uint8_t pad_00[0x20];
			uint8_t radius;
			uint8_t angle;
			uint8_t too_many_out;
			uint8_t pad_23[0x2];
			uint8_t arms;
			uint8_t pad_26[0x2];
			uint8_t approach_side;
			uint8_t pad_29[0x4];
			uint8_t frame_offset;
			uint8_t riders_out;
			uint8_t pad_2F[0x5];
			uint16_t hub;
		} teacup_goon_ride;
		struct
		{
			uint8_t pad_00[0x20];
			uint8_t radius;
			uint8_t angle;
			uint8_t too_many_out;
			uint8_t turn_time;
			uint8_t pad_24[0x1];
			uint8_t riders;
			uint16_t ride_hub;
			uint8_t approach_side;
			uint8_t pad_29[0x4];
			uint8_t frame_offset;
			uint8_t riders_out;
			uint8_t riders_on;
			uint8_t pad_30[0x4];
			uint16_t hub;
		} teacup_goon_ride_arm;
		struct
		{
			uint8_t pad_00[0x7];
			uint8_t carrier_kind;
			uint8_t pad_08[0x1A];
			uint8_t carried;
		} throwable;
		struct
		{
			uint8_t pad_00[0x22];
			uint8_t carried;
		} timed_throwable;
		struct
		{
			uint8_t pad_00[0x21];
			uint8_t direction;
			uint8_t pad_22[0x1];
			uint8_t wait;
		} wandering_zombie;
		struct
		{
			uint8_t pad_00[0x1E];
			uint16_t device;
			uint16_t home_x;
		} woman_in_apron;
		struct
		{
			uint8_t pad_00[0x1E];
			uint16_t keeper;
			uint16_t home_x;
			uint8_t pad_22[0x1];
			uint8_t strike_frames;
		} woman_in_apron_device;
		struct
		{
			uint8_t pad_00[0x1E];
			uint16_t carried_goon;
		} woman_in_green_carrier;
		struct
		{
			uint8_t pad_00[0x2B];
			uint16_t partner;
			uint8_t pad_2D[0x2];
			uint8_t hits;
			uint8_t last_health;
			uint8_t direction;
			uint8_t side_direction;
			uint16_t target;
			uint8_t target_wait;
		} wrestler;
		struct
		{
			uint8_t pad_00[0x1C];
			uint8_t vanishes;
		} zombie;
		struct
		{
			uint8_t pad_00[0x7];
			uint8_t squeeze_step;
			uint8_t pad_08[0x14];
			uint8_t vanishes;
		} zombie_grab;
	};
	uint8_t flags;
#endif
};

struct object_setup
{
#if GAME_BIG_ENDIAN
	uint8_t kind;
	uint8_t animation;
	uint16_t box;
	uint8_t life;
	uint8_t points;
#else
	uint8_t points;
	uint8_t life;
	uint16_t box;
	uint8_t animation;
	uint8_t kind;
#endif
};

struct palette_job
{
#if GAME_BIG_ENDIAN
	uint8_t kind;
	union
	{
		struct
		{
			uint8_t per_kind_01;
			uint16_t per_kind_02;
			uint8_t per_kind_04;
			uint16_t per_kind_05;
			uint8_t per_kind_07;
		};
		struct
		{
			uint16_t colour;
		} background;
		struct
		{
			uint8_t ranges;
		} clearing;
		struct
		{
			uint8_t direction;
			uint16_t step;
			uint8_t frames_waited;
			uint8_t delay;
			uint8_t extra_colours;
			uint8_t repeats;
		} effect;
		struct
		{
			uint16_t ranges;
			uint16_t frames_left;
			uint16_t ranges_left;
			uint8_t range;
		} fade;
		struct
		{
			uint8_t flash_layers;
			uint8_t frames_left;
			uint8_t background_sprites_text;
			uint8_t layers_a_b;
		} flash;
		struct
		{
			uint8_t loads;
			uint8_t set;
		} sets;
	};
#else
	union
	{
		struct
		{
			uint8_t per_kind_07;
			uint16_t per_kind_05;
			uint8_t per_kind_04;
			uint16_t per_kind_02;
			uint8_t per_kind_01;
		};
		struct
		{
			uint8_t pad_00[0x5];
			uint16_t colour;
		} background;
		struct
		{
			uint8_t pad_00[0x6];
			uint8_t ranges;
		} clearing;
		struct
		{
			uint8_t repeats;
			uint8_t extra_colours;
			uint8_t delay;
			uint8_t frames_waited;
			uint16_t step;
			uint8_t direction;
		} effect;
		struct
		{
			uint8_t range;
			uint16_t ranges_left;
			uint16_t frames_left;
			uint16_t ranges;
		} fade;
		struct
		{
			uint8_t pad_00[0x3];
			uint8_t layers_a_b;
			uint8_t background_sprites_text;
			uint8_t frames_left;
			uint8_t flash_layers;
		} flash;
		struct
		{
			uint8_t pad_00[0x5];
			uint8_t set;
			uint8_t loads;
		} sets;
	};
	uint8_t kind;
#endif
};

struct sprite_entry
{
#if GAME_BIG_ENDIAN
	uint8_t flags;
	uint8_t depth;
	uint16_t code;
	uint16_t y;
	uint16_t x;
	union
	{
		uint16_t zoom_y_word;
		struct
		{
			uint8_t pad_08[0x1];
			uint8_t zoom_y;
		};
	};
	union
	{
		uint16_t zoom_x_word;
		struct
		{
			uint8_t pad_0A[0x1];
			uint8_t zoom_x;
		};
	};
	union
	{
		uint16_t priority_and_colour;
		struct
		{
			uint8_t pad_0C[0x1];
			uint8_t colour;
		};
	};
	uint16_t borrowed_object;
#else
	uint16_t borrowed_object;
	union
	{
		uint16_t priority_and_colour;
		uint8_t colour;
	};
	union
	{
		uint16_t zoom_x_word;
		uint8_t zoom_x;
	};
	union
	{
		uint16_t zoom_y_word;
		uint8_t zoom_y;
	};
	uint16_t x;
	uint16_t y;
	uint16_t code;
	uint8_t depth;
	uint8_t flags;
#endif
};

struct queued_job
{
#if GAME_BIG_ENDIAN
	union
	{
		uint16_t job;
		uint8_t kind;
	};
#else
	union
	{
		uint16_t job;
		struct
		{
			uint8_t pad_00[0x1];
			uint8_t kind;
		};
	};
#endif
};

struct player_input
{
#if GAME_BIG_ENDIAN
	uint8_t now;
	uint8_t last;
	uint8_t pressed;
	uint8_t held;
#else
	uint8_t held;
	uint8_t pressed;
	uint8_t last;
	uint8_t now;
#endif
};

struct shape_column
{
#if GAME_BIG_ENDIAN
	uint8_t top_cell;
	uint8_t pad_01[0x3];
	uint8_t middle_cell;
	uint8_t pad_05[0x3];
	uint8_t bottom_cell;
#else
	uint8_t bottom_cell;
	uint8_t pad_01[0x3];
	uint8_t middle_cell;
	uint8_t pad_05[0x3];
	uint8_t top_cell;
#endif
};

struct boss_box
{
#if GAME_BIG_ENDIAN
	uint8_t width;
	uint8_t depth;
	uint8_t height;
	int8_t dx;
#else
	int8_t dx;
	uint8_t height;
	uint8_t depth;
	uint8_t width;
#endif
};

struct attack_range
{
#if GAME_BIG_ENDIAN
	uint8_t most_dy;
	uint8_t least_dx;
	uint8_t most_dx;
	uint8_t chance;
	uint8_t actions;
	uint8_t pad_05[0x3];
	uint8_t action_chances;
	uint8_t pad_09[0x3];
#else
	uint8_t pad_00[0x3];
	uint8_t action_chances;
	uint8_t pad_04[0x3];
	uint8_t actions;
	uint8_t chance;
	uint8_t most_dx;
	uint8_t least_dx;
	uint8_t most_dy;
#endif
};

struct player_values
{
#if GAME_BIG_ENDIAN
	uint16_t lives;
	uint8_t kept_life;
	uint8_t entry_status;
	uint16_t score;
	int8_t grab_hints;
	uint8_t state;
#else
	uint8_t state;
	int8_t grab_hints;
	uint16_t score;
	uint8_t entry_status;
	uint8_t kept_life;
	uint16_t lives;
#endif
};

struct coin_slot
{
#if GAME_BIG_ENDIAN
	uint16_t own_credits;
	uint8_t coins;
	uint8_t counter_pulses;
	uint8_t counter_time;
	uint8_t coins_per_credit;
	uint8_t credits_per_coins;
	uint8_t credit_given;
#else
	uint8_t credit_given;
	uint8_t credits_per_coins;
	uint8_t coins_per_credit;
	uint8_t counter_time;
	uint8_t counter_pulses;
	uint8_t coins;
	uint16_t own_credits;
#endif
};

struct player_counters
{
#if GAME_BIG_ENDIAN
	uint8_t seconds;
	uint8_t frames;
	uint8_t gauge_step;
	uint8_t gauge_delay;
	uint8_t pad_04[0x3];
#else
	uint8_t pad_00[0x3];
	uint8_t gauge_delay;
	uint8_t gauge_step;
	uint8_t frames;
	uint8_t seconds;
#endif
};

struct demo_playback
{
#if GAME_BIG_ENDIAN
	uint16_t input;
	uint8_t frames;
	uint8_t controls;
	uint8_t controls_inverted;
	uint8_t pad_05[0xB];
#else
	uint8_t pad_00[0xB];
	uint8_t controls_inverted;
	uint8_t controls;
	uint8_t frames;
	uint16_t input;
#endif
};

struct attract_picture
{
#if GAME_BIG_ENDIAN
	uint8_t animation;
	uint16_t x;
	int16_t y;
#else
	int16_t y;
	uint16_t x;
	uint8_t animation;
#endif
};

struct story_object_start
{
#if GAME_BIG_ENDIAN
	uint16_t object;
	uint8_t kind;
	uint8_t animation;
	uint16_t x;
	int16_t y;
	int16_t z;
#else
	int16_t z;
	int16_t y;
	uint16_t x;
	uint8_t animation;
	uint8_t kind;
	uint16_t object;
#endif
};

struct camera_entry
{
#if GAME_BIG_ENDIAN
	uint16_t x;
	uint16_t data;
#else
	uint16_t data;
	uint16_t x;
#endif
};

struct camera_check
{
#if GAME_BIG_ENDIAN
	uint8_t kind;
	union
	{
		int16_t place;
		uint8_t ratio;
		struct
		{
			uint8_t pad_01[0x1];
			uint8_t place_low;
		};
	};
#else
	union
	{
		int16_t place;
		uint8_t place_low;
		struct
		{
			uint8_t pad_00[0x1];
			uint8_t ratio;
		};
	};
	uint8_t kind;
#endif
};

struct byte_variable
{
#if GAME_BIG_ENDIAN
	uint8_t value;
#else
	uint8_t value;
#endif
};

struct word_variable
{
#if GAME_BIG_ENDIAN
	uint16_t value;
#else
	uint16_t value;
#endif
};

struct bcd_word
{
#if GAME_BIG_ENDIAN
	uint8_t high;
	uint8_t low;
#else
	uint8_t low;
	uint8_t high;
#endif
};

struct floor_cell
{
#if GAME_BIG_ENDIAN
	uint8_t value;
#else
	uint8_t value;
#endif
};

struct name_initials
{
#if GAME_BIG_ENDIAN
	uint8_t initial_1;
	uint8_t initial_2;
	uint8_t initial_3;
#else
	uint8_t initial_3;
	uint8_t initial_2;
	uint8_t initial_1;
#endif
};

struct name_entry_rank
{
#if GAME_BIG_ENDIAN
	uint8_t player;
	int8_t place;
#else
	int8_t place;
	uint8_t player;
#endif
};

struct name_entry_slot
{
#if GAME_BIG_ENDIAN
	uint8_t place;
	uint16_t sprites;
	int8_t initial;
#else
	int8_t initial;
	uint16_t sprites;
	uint8_t place;
#endif
};

struct carried_offset
{
#if GAME_BIG_ENDIAN
	int8_t x;
	int8_t height;
#else
	int8_t height;
	int8_t x;
#endif
};

struct path_loop
{
#if GAME_BIG_ENDIAN
	uint16_t again;
	uint16_t next;
	uint8_t loops;
#else
	uint8_t loops;
	uint16_t next;
	uint16_t again;
#endif
};

struct cage_part_offset
{
#if GAME_BIG_ENDIAN
	int8_t dx;
	int8_t dy;
	int8_t dz;
#else
	int8_t dz;
	int8_t dy;
	int8_t dx;
#endif
};

struct high_score_record
{
#if GAME_BIG_ENDIAN
	uint8_t initial_1;
	uint8_t initial_2;
	uint8_t initial_3;
	uint16_t score;
	uint8_t icon;
	uint8_t pad_06[0x2];
#else
	uint8_t pad_00[0x2];
	uint8_t icon;
	uint16_t score;
	uint8_t initial_3;
	uint8_t initial_2;
	uint8_t initial_1;
#endif
};

struct story_operation
{
#if GAME_BIG_ENDIAN
	uint8_t operation;
#else
	uint8_t operation;
#endif
};

struct story_kind_operands
{
#if GAME_BIG_ENDIAN
	uint8_t kind;
	uint8_t animation;
#else
	uint8_t animation;
	uint8_t kind;
#endif
};

struct story_animation_operands
{
#if GAME_BIG_ENDIAN
	uint8_t animation;
#else
	uint8_t animation;
#endif
};

struct story_place_operands
{
#if GAME_BIG_ENDIAN
	uint16_t x;
	uint16_t y;
	uint16_t z;
#else
	uint16_t z;
	uint16_t y;
	uint16_t x;
#endif
};

struct story_speed_operands
{
#if GAME_BIG_ENDIAN
	uint16_t x_speed;
	uint16_t y_speed;
	uint16_t z_speed;
#else
	uint16_t z_speed;
	uint16_t y_speed;
	uint16_t x_speed;
#endif
};

struct story_acceleration_operands
{
#if GAME_BIG_ENDIAN
	uint16_t acceleration_x;
	uint16_t acceleration_y;
	uint16_t acceleration_z;
#else
	uint16_t acceleration_z;
	uint16_t acceleration_y;
	uint16_t acceleration_x;
#endif
};

struct story_acceleration_xy_operands
{
#if GAME_BIG_ENDIAN
	uint16_t acceleration_x;
	uint16_t acceleration_y;
#else
	uint16_t acceleration_y;
	uint16_t acceleration_x;
#endif
};

struct object_variable
{
#if GAME_BIG_ENDIAN
	uint16_t object;
#else
	uint16_t object;
#endif
};

struct story_variable_operands
{
#if GAME_BIG_ENDIAN
	uint16_t variable;
#else
	uint16_t variable;
#endif
};

struct story_face_operands
{
#if GAME_BIG_ENDIAN
	uint8_t animation;
	uint16_t variable;
#else
	uint16_t variable;
	uint8_t animation;
#endif
};

struct story_target_operands
{
#if GAME_BIG_ENDIAN
	uint8_t margin;
	uint8_t walk_speed;
#else
	uint8_t walk_speed;
	uint8_t margin;
#endif
};

struct story_wait_operands
{
#if GAME_BIG_ENDIAN
	uint8_t wait;
#else
	uint8_t wait;
#endif
};

struct story_hit_box_operands
{
#if GAME_BIG_ENDIAN
	uint8_t width;
	uint8_t depth;
	uint8_t height;
#else
	uint8_t height;
	uint8_t depth;
	uint8_t width;
#endif
};

struct story_line_up_operands
{
#if GAME_BIG_ENDIAN
	uint16_t x;
	uint16_t y;
	uint16_t z;
	int8_t x_step;
	uint8_t z_step;
#else
	uint8_t z_step;
	int8_t x_step;
	uint16_t z;
	uint16_t y;
	uint16_t x;
#endif
};

struct story_sound_if_player_operands
{
#if GAME_BIG_ENDIAN
	uint16_t sound;
	uint8_t player;
#else
	uint8_t player;
	uint16_t sound;
#endif
};

struct story_sound_operands
{
#if GAME_BIG_ENDIAN
	uint16_t command;
#else
	uint16_t command;
#endif
};

struct story_attributes_operands
{
#if GAME_BIG_ENDIAN
	uint8_t attributes;
#else
	uint8_t attributes;
#endif
};

struct story_players_animation_operands
{
#if GAME_BIG_ENDIAN
	uint8_t when_animation;
	uint8_t new_animation;
#else
	uint8_t new_animation;
	uint8_t when_animation;
#endif
};

struct story_height_operands
{
#if GAME_BIG_ENDIAN
	uint8_t height;
#else
	uint8_t height;
#endif
};

struct story_camera_operands
{
#if GAME_BIG_ENDIAN
	uint16_t target_camera_x;
#else
	uint16_t target_camera_x;
#endif
};

struct story_set_variable_operands
{
#if GAME_BIG_ENDIAN
	uint16_t variable;
	uint8_t value;
#else
	uint8_t value;
	uint16_t variable;
#endif
};

struct story_x_operands
{
#if GAME_BIG_ENDIAN
	uint16_t x;
#else
	uint16_t x;
#endif
};

struct story_place_players_operands
{
#if GAME_BIG_ENDIAN
	uint16_t x;
	uint16_t y;
	uint8_t run_in;
#else
	uint8_t run_in;
	uint16_t y;
	uint16_t x;
#endif
};

struct story_floor_operands
{
#if GAME_BIG_ENDIAN
	uint8_t floor;
#else
	uint8_t floor;
#endif
};

struct story_wait_or_presses_operands
{
#if GAME_BIG_ENDIAN
	uint8_t frames;
	uint8_t step;
#else
	uint8_t step;
	uint8_t frames;
#endif
};

struct story_child_slot
{
#if GAME_BIG_ENDIAN
	uint16_t child;
#else
	uint16_t child;
#endif
};

struct story_player_offset
{
#if GAME_BIG_ENDIAN
	uint16_t x;
	uint16_t y;
#else
	uint16_t y;
	uint16_t x;
#endif
};

struct queued_sound
{
#if GAME_BIG_ENDIAN
	uint16_t command;
#else
	uint16_t command;
#endif
};

struct camera_scroll
{
#if GAME_BIG_ENDIAN
	uint8_t main_layer;
	uint8_t ratio;
	uint8_t layer_a_edges;
	uint8_t layer_b_edges;
	uint8_t columns;
	uint8_t rows;
	uint8_t scrolls;
#else
	uint8_t scrolls;
	uint8_t rows;
	uint8_t columns;
	uint8_t layer_b_edges;
	uint8_t layer_a_edges;
	uint8_t ratio;
	uint8_t main_layer;
#endif
};

struct scroll_part
{
#if GAME_BIG_ENDIAN
	int16_t start_camera_x;
	uint16_t command;
#else
	uint16_t command;
	int16_t start_camera_x;
#endif
};

struct scroll_axis
{
#if GAME_BIG_ENDIAN
	uint16_t position;
	uint8_t fraction;
#else
	uint8_t fraction;
	uint16_t position;
#endif
};

struct map_offset
{
#if GAME_BIG_ENDIAN
	uint16_t value;
#else
	uint16_t value;
#endif
};

struct floor_map_cell
{
#if GAME_BIG_ENDIAN
	uint8_t value;
#else
	uint8_t value;
#endif
};

struct depth_row
{
#if GAME_BIG_ENDIAN
	uint16_t first;
#else
	uint16_t first;
#endif
};

struct palette_effect_repeat_step
{
#if GAME_BIG_ENDIAN
	uint8_t command;
	uint8_t repeats;
	uint16_t target;
#else
	uint16_t target;
	uint8_t repeats;
	uint8_t command;
#endif
};

struct test_page_menu
{
#if GAME_BIG_ENDIAN
	uint8_t length;
	uint16_t cursor_variable;
#else
	uint16_t cursor_variable;
	uint8_t length;
#endif
};

struct tile_block_picture
{
#if GAME_BIG_ENDIAN
	uint16_t size;
	uint8_t colour;
#else
	uint8_t colour;
	uint16_t size;
#endif
};

struct profile_text_head
{
#if GAME_BIG_ENDIAN
	uint16_t count_address;
#else
	uint16_t count_address;
#endif
};

struct profile_text_place
{
#if GAME_BIG_ENDIAN
	uint16_t place;
#else
	uint16_t place;
#endif
};

struct layer_block
{
#if GAME_BIG_ENDIAN
	uint8_t colour;
	uint8_t pattern;
	uint8_t tiles;
	uint8_t pad_03[0xF];
#else
	uint8_t pad_00[0xF];
	uint8_t tiles;
	uint8_t pattern;
	uint8_t colour;
#endif
};

struct animation_frame
{
#if GAME_BIG_ENDIAN
	uint8_t sprites;
	uint8_t time;
	uint16_t list;
#else
	uint16_t list;
	uint8_t time;
	uint8_t sprites;
#endif
};

struct animation_end
{
#if GAME_BIG_ENDIAN
	uint8_t flags;
	uint8_t argument;
	uint16_t address;
#else
	uint16_t address;
	uint8_t argument;
	uint8_t flags;
#endif
};

struct listed_sprite
{
#if GAME_BIG_ENDIAN
	int16_t code;
	uint8_t colour;
	uint8_t attributes;
	int8_t x;
	int8_t y;
#else
	int8_t y;
	int8_t x;
	uint8_t attributes;
	uint8_t colour;
	int16_t code;
#endif
};

#pragma pack(pop)

_Static_assert(sizeof(struct animation_set) == 0x2, "struct animation_set has the size of the program ROM's records");
_Static_assert(sizeof(struct shadow_sprite) == 0x4, "struct shadow_sprite has the size of the program ROM's records");
_Static_assert(sizeof(struct layer_map) == 0x12, "struct layer_map has the size of the program ROM's records");
_Static_assert(sizeof(struct palette_load) == 0x5, "struct palette_load has the size of the program ROM's records");
_Static_assert(sizeof(struct spawn) == 0x8, "struct spawn has the size of the program ROM's records");
_Static_assert(sizeof(struct tile_picture_place) == 0x5, "struct tile_picture_place has the size of the program ROM's records");
_Static_assert(sizeof(struct test_menu_line) == 0x3, "struct test_menu_line has the size of the program ROM's records");
_Static_assert(sizeof(struct path_step) == 0x2, "struct path_step has the size of the program ROM's records");
_Static_assert(sizeof(struct path_start) == 0x4, "struct path_start has the size of the program ROM's records");
_Static_assert(sizeof(struct demo_input) == 0x2, "struct demo_input has the size of the program ROM's records");
_Static_assert(sizeof(struct test_palette) == 0x22, "struct test_palette has the size of the program ROM's records");
_Static_assert(sizeof(struct vector) == 0x3, "struct vector has the size of the program ROM's records");
_Static_assert(sizeof(struct enemy_behaviour) == 0x58, "struct enemy_behaviour has the size of the program ROM's records");
_Static_assert(sizeof(struct behaviour_choice) == 0x4, "struct behaviour_choice has the size of the program ROM's records");
_Static_assert(sizeof(struct gauge_player) == 0x18, "struct gauge_player has the size of the program ROM's records");
_Static_assert(sizeof(struct test_player) == 0x12, "struct test_player has the size of the program ROM's records");
_Static_assert(sizeof(struct placement) == 0x8, "struct placement has the size of the program ROM's records");
_Static_assert(sizeof(struct player_kind) == 0x4, "struct player_kind has the size of the program ROM's records");
_Static_assert(sizeof(struct stage_slot) == 0x3, "struct stage_slot has the size of the program ROM's records");
_Static_assert(sizeof(struct hit_box) == 0x8, "struct hit_box has the size of the program ROM's records");
_Static_assert(sizeof(struct part) == 0x8, "struct part has the size of the program ROM's records");
_Static_assert(sizeof(struct pattern_start) == 0x4, "struct pattern_start has the size of the program ROM's records");
_Static_assert(sizeof(struct part_offset) == 0x3, "struct part_offset has the size of the program ROM's records");
_Static_assert(sizeof(struct bonus_player) == 0x7, "struct bonus_player has the size of the program ROM's records");
_Static_assert(sizeof(struct xz_offset) == 0x2, "struct xz_offset has the size of the program ROM's records");
_Static_assert(sizeof(struct name_entry_player) == 0x19, "struct name_entry_player has the size of the program ROM's records");
_Static_assert(sizeof(struct place_suffix) == 0x2, "struct place_suffix has the size of the program ROM's records");
_Static_assert(sizeof(struct name_entry_block) == 0x5, "struct name_entry_block has the size of the program ROM's records");
_Static_assert(sizeof(struct name_entry_column) == 0x2, "struct name_entry_column has the size of the program ROM's records");
_Static_assert(sizeof(struct helper_start) == 0x4, "struct helper_start has the size of the program ROM's records");
_Static_assert(sizeof(struct exit_speed) == 0x4, "struct exit_speed has the size of the program ROM's records");
_Static_assert(sizeof(struct player_blank) == 0xC, "struct player_blank has the size of the program ROM's records");
_Static_assert(sizeof(struct shake_step) == 0x2, "struct shake_step has the size of the program ROM's records");
_Static_assert(sizeof(struct layer_scroll) == 0x4, "struct layer_scroll has the size of the program ROM's records");
_Static_assert(sizeof(struct layer_offset_step) == 0x4, "struct layer_offset_step has the size of the program ROM's records");
_Static_assert(sizeof(struct goon_entrance) == 0x2, "struct goon_entrance has the size of the program ROM's records");
_Static_assert(sizeof(struct descent_start) == 0x4, "struct descent_start has the size of the program ROM's records");
_Static_assert(sizeof(struct waiting_hat_goon_start) == 0x4, "struct waiting_hat_goon_start has the size of the program ROM's records");
_Static_assert(sizeof(struct goon_walk_in_start) == 0x4, "struct goon_walk_in_start has the size of the program ROM's records");
_Static_assert(sizeof(struct delayed_start) == 0x4, "struct delayed_start has the size of the program ROM's records");
_Static_assert(sizeof(struct goon_side_entry) == 0x2, "struct goon_side_entry has the size of the program ROM's records");
_Static_assert(sizeof(struct goon_run_in_start) == 0x2, "struct goon_run_in_start has the size of the program ROM's records");
_Static_assert(sizeof(struct hat_goon_jump_in_start) == 0x4, "struct hat_goon_jump_in_start has the size of the program ROM's records");
_Static_assert(sizeof(struct fat_goon_drop_route) == 0x4, "struct fat_goon_drop_route has the size of the program ROM's records");
_Static_assert(sizeof(struct timed_spawn) == 0x8, "struct timed_spawn has the size of the program ROM's records");
_Static_assert(sizeof(struct door_release) == 0x2, "struct door_release has the size of the program ROM's records");
_Static_assert(sizeof(struct krustyland_door) == 0x4, "struct krustyland_door has the size of the program ROM's records");
_Static_assert(sizeof(struct prop) == 0x4, "struct prop has the size of the program ROM's records");
_Static_assert(sizeof(struct dream_ball_fling) == 0x4, "struct dream_ball_fling has the size of the program ROM's records");
_Static_assert(sizeof(struct cemetery_piece) == 0x4, "struct cemetery_piece has the size of the program ROM's records");
_Static_assert(sizeof(struct police_car_arrival) == 0x4, "struct police_car_arrival has the size of the program ROM's records");
_Static_assert(sizeof(struct police_car_door) == 0x4, "struct police_car_door has the size of the program ROM's records");
_Static_assert(sizeof(struct car_door_release) == 0x9, "struct car_door_release has the size of the program ROM's records");
_Static_assert(sizeof(struct floor_column) == 0x6, "struct floor_column has the size of the program ROM's records");
_Static_assert(sizeof(struct boulder_drop) == 0x4, "struct boulder_drop has the size of the program ROM's records");
_Static_assert(sizeof(struct shaking_scenery_animation_run) == 0x4, "struct shaking_scenery_animation_run has the size of the program ROM's records");
_Static_assert(sizeof(struct running_animal) == 0x4, "struct running_animal has the size of the program ROM's records");
_Static_assert(sizeof(struct running_animal_timing) == 0x2, "struct running_animal_timing has the size of the program ROM's records");
_Static_assert(sizeof(struct obstacle_drop) == 0x4, "struct obstacle_drop has the size of the program ROM's records");
_Static_assert(sizeof(struct looping_scenery_move) == 0x4, "struct looping_scenery_move has the size of the program ROM's records");
_Static_assert(sizeof(struct food_move) == 0x8, "struct food_move has the size of the program ROM's records");
_Static_assert(sizeof(struct bystander_animation_set) == 0x3, "struct bystander_animation_set has the size of the program ROM's records");
_Static_assert(sizeof(struct bystander) == 0x4, "struct bystander has the size of the program ROM's records");
_Static_assert(sizeof(struct fireman_goon_start) == 0x4, "struct fireman_goon_start has the size of the program ROM's records");
_Static_assert(sizeof(struct clown_pose) == 0x2, "struct clown_pose has the size of the program ROM's records");
_Static_assert(sizeof(struct bluebird_entry) == 0x8, "struct bluebird_entry has the size of the program ROM's records");
_Static_assert(sizeof(struct bluebird_launch) == 0x8, "struct bluebird_launch has the size of the program ROM's records");
_Static_assert(sizeof(struct random_pose_figure) == 0x4, "struct random_pose_figure has the size of the program ROM's records");
_Static_assert(sizeof(struct child_object) == 0x8, "struct child_object has the size of the program ROM's records");
_Static_assert(sizeof(struct velocity) == 0x4, "struct velocity has the size of the program ROM's records");
_Static_assert(sizeof(struct timed_move) == 0x4, "struct timed_move has the size of the program ROM's records");
_Static_assert(sizeof(struct drop_start) == 0x4, "struct drop_start has the size of the program ROM's records");
_Static_assert(sizeof(struct appearance) == 0x4, "struct appearance has the size of the program ROM's records");
_Static_assert(sizeof(struct timed_spot) == 0x2, "struct timed_spot has the size of the program ROM's records");
_Static_assert(sizeof(struct gorilla_entrance) == 0x4, "struct gorilla_entrance has the size of the program ROM's records");
_Static_assert(sizeof(struct knight_entrance) == 0x4, "struct knight_entrance has the size of the program ROM's records");
_Static_assert(sizeof(struct knight_entrance_style) == 0x2, "struct knight_entrance_style has the size of the program ROM's records");
_Static_assert(sizeof(struct pose) == 0x2, "struct pose has the size of the program ROM's records");
_Static_assert(sizeof(struct robot_piece) == 0x4, "struct robot_piece has the size of the program ROM's records");
_Static_assert(sizeof(struct channel_6_scenery_part) == 0x4, "struct channel_6_scenery_part has the size of the program ROM's records");
_Static_assert(sizeof(struct timed_step) == 0x2, "struct timed_step has the size of the program ROM's records");
_Static_assert(sizeof(struct launch) == 0x2, "struct launch has the size of the program ROM's records");
_Static_assert(sizeof(struct chain_link) == 0x2, "struct chain_link has the size of the program ROM's records");
_Static_assert(sizeof(struct door_spawn) == 0x9, "struct door_spawn has the size of the program ROM's records");
_Static_assert(sizeof(struct door_opening) == 0x4, "struct door_opening has the size of the program ROM's records");
_Static_assert(sizeof(struct player_move) == 0x4, "struct player_move has the size of the program ROM's records");
_Static_assert(sizeof(struct attack_box) == 0x2, "struct attack_box has the size of the program ROM's records");
_Static_assert(sizeof(struct team_move) == 0x8, "struct team_move has the size of the program ROM's records");
_Static_assert(sizeof(struct state_start) == 0x2, "struct state_start has the size of the program ROM's records");
_Static_assert(sizeof(struct line_piece) == 0x2, "struct line_piece has the size of the program ROM's records");
_Static_assert(sizeof(struct part_flight) == 0x4, "struct part_flight has the size of the program ROM's records");
_Static_assert(sizeof(struct profile_move) == 0x5, "struct profile_move has the size of the program ROM's records");
_Static_assert(sizeof(struct gauge_column) == 0x2, "struct gauge_column has the size of the program ROM's records");
_Static_assert(sizeof(struct big_digit) == 0x4, "struct big_digit has the size of the program ROM's records");
_Static_assert(sizeof(struct gauge_step) == 0x2, "struct gauge_step has the size of the program ROM's records");
_Static_assert(sizeof(struct portrait_area) == 0x4, "struct portrait_area has the size of the program ROM's records");
_Static_assert(sizeof(struct player) == 0x1B, "struct player has the size of the program ROM's records");
_Static_assert(sizeof(struct score_addition) == 0x2, "struct score_addition has the size of the program ROM's records");
_Static_assert(sizeof(struct demo) == 0xC, "struct demo has the size of the program ROM's records");
_Static_assert(sizeof(struct scene_routine) == 0x4, "struct scene_routine has the size of the program ROM's records");
_Static_assert(sizeof(struct palette_effect) == 0x4, "struct palette_effect has the size of the program ROM's records");
_Static_assert(sizeof(struct palette_effect_step) == 0x4, "struct palette_effect_step has the size of the program ROM's records");
_Static_assert(sizeof(struct fade_range) == 0x4, "struct fade_range has the size of the program ROM's records");
_Static_assert(sizeof(struct palette_clear) == 0x4, "struct palette_clear has the size of the program ROM's records");
_Static_assert(sizeof(struct hurt_effect_row) == 0xC, "struct hurt_effect_row has the size of the program ROM's records");
_Static_assert(sizeof(struct scene_area) == 0x4, "struct scene_area has the size of the program ROM's records");
_Static_assert(sizeof(struct layer_mode) == 0x2, "struct layer_mode has the size of the program ROM's records");
_Static_assert(sizeof(struct tile_picture) == 0x3, "struct tile_picture has the size of the program ROM's records");
_Static_assert(sizeof(struct object) == 0x60, "struct object has the size of the game's blocks");
_Static_assert(sizeof(struct object_setup) == 0x6, "struct object_setup has the size of the program ROM's records");
_Static_assert(sizeof(struct palette_job) == 0x8, "struct palette_job has the size of the game's blocks");
_Static_assert(sizeof(struct sprite_entry) == 0x10, "struct sprite_entry has the size of the game's blocks");
_Static_assert(sizeof(struct queued_job) == 0x2, "struct queued_job has the size of the game's blocks");
_Static_assert(sizeof(struct player_input) == 0x4, "struct player_input has the size of the game's blocks");
_Static_assert(sizeof(struct shape_column) == 0x9, "struct shape_column has the size of the program ROM's records");
_Static_assert(sizeof(struct boss_box) == 0x4, "struct boss_box has the size of the program ROM's records");
_Static_assert(sizeof(struct attack_range) == 0xC, "struct attack_range has the size of the program ROM's records");
_Static_assert(sizeof(struct player_values) == 0x8, "struct player_values has the size of the game's blocks");
_Static_assert(sizeof(struct coin_slot) == 0x8, "struct coin_slot has the size of the game's blocks");
_Static_assert(sizeof(struct player_counters) == 0x7, "struct player_counters has the size of the game's blocks");
_Static_assert(sizeof(struct demo_playback) == 0x10, "struct demo_playback has the size of the game's blocks");
_Static_assert(sizeof(struct attract_picture) == 0x5, "struct attract_picture has the size of the program ROM's records");
_Static_assert(sizeof(struct story_object_start) == 0xA, "struct story_object_start has the size of the program ROM's records");
_Static_assert(sizeof(struct camera_entry) == 0x4, "struct camera_entry has the size of the program ROM's records");
_Static_assert(sizeof(struct camera_check) == 0x3, "struct camera_check has the size of the program ROM's records");
_Static_assert(sizeof(struct byte_variable) == 0x1, "struct byte_variable has the size of the game's blocks");
_Static_assert(sizeof(struct word_variable) == 0x2, "struct word_variable has the size of the game's blocks");
_Static_assert(sizeof(struct bcd_word) == 0x2, "struct bcd_word has the size of the game's blocks");
_Static_assert(sizeof(struct floor_cell) == 0x1, "struct floor_cell has the size of the game's blocks");
_Static_assert(sizeof(struct name_initials) == 0x3, "struct name_initials has the size of the game's blocks");
_Static_assert(sizeof(struct name_entry_rank) == 0x2, "struct name_entry_rank has the size of the game's blocks");
_Static_assert(sizeof(struct name_entry_slot) == 0x4, "struct name_entry_slot has the size of the game's blocks");
_Static_assert(sizeof(struct carried_offset) == 0x2, "struct carried_offset has the size of the program ROM's records");
_Static_assert(sizeof(struct path_loop) == 0x5, "struct path_loop has the size of the program ROM's records");
_Static_assert(sizeof(struct cage_part_offset) == 0x3, "struct cage_part_offset has the size of the program ROM's records");
_Static_assert(sizeof(struct high_score_record) == 0x8, "struct high_score_record has the size of the game's blocks");
_Static_assert(sizeof(struct story_operation) == 0x1, "struct story_operation has the size of the program ROM's records");
_Static_assert(sizeof(struct story_kind_operands) == 0x2, "struct story_kind_operands has the size of the program ROM's records");
_Static_assert(sizeof(struct story_animation_operands) == 0x1, "struct story_animation_operands has the size of the program ROM's records");
_Static_assert(sizeof(struct story_place_operands) == 0x6, "struct story_place_operands has the size of the program ROM's records");
_Static_assert(sizeof(struct story_speed_operands) == 0x6, "struct story_speed_operands has the size of the program ROM's records");
_Static_assert(sizeof(struct story_acceleration_operands) == 0x6, "struct story_acceleration_operands has the size of the program ROM's records");
_Static_assert(sizeof(struct story_acceleration_xy_operands) == 0x4, "struct story_acceleration_xy_operands has the size of the program ROM's records");
_Static_assert(sizeof(struct object_variable) == 0x2, "struct object_variable has the size of the game's blocks");
_Static_assert(sizeof(struct story_variable_operands) == 0x2, "struct story_variable_operands has the size of the program ROM's records");
_Static_assert(sizeof(struct story_face_operands) == 0x3, "struct story_face_operands has the size of the program ROM's records");
_Static_assert(sizeof(struct story_target_operands) == 0x2, "struct story_target_operands has the size of the program ROM's records");
_Static_assert(sizeof(struct story_wait_operands) == 0x1, "struct story_wait_operands has the size of the program ROM's records");
_Static_assert(sizeof(struct story_hit_box_operands) == 0x3, "struct story_hit_box_operands has the size of the program ROM's records");
_Static_assert(sizeof(struct story_line_up_operands) == 0x8, "struct story_line_up_operands has the size of the program ROM's records");
_Static_assert(sizeof(struct story_sound_if_player_operands) == 0x3, "struct story_sound_if_player_operands has the size of the program ROM's records");
_Static_assert(sizeof(struct story_sound_operands) == 0x2, "struct story_sound_operands has the size of the program ROM's records");
_Static_assert(sizeof(struct story_attributes_operands) == 0x1, "struct story_attributes_operands has the size of the program ROM's records");
_Static_assert(sizeof(struct story_players_animation_operands) == 0x2, "struct story_players_animation_operands has the size of the program ROM's records");
_Static_assert(sizeof(struct story_height_operands) == 0x1, "struct story_height_operands has the size of the program ROM's records");
_Static_assert(sizeof(struct story_camera_operands) == 0x2, "struct story_camera_operands has the size of the program ROM's records");
_Static_assert(sizeof(struct story_set_variable_operands) == 0x3, "struct story_set_variable_operands has the size of the program ROM's records");
_Static_assert(sizeof(struct story_x_operands) == 0x2, "struct story_x_operands has the size of the program ROM's records");
_Static_assert(sizeof(struct story_place_players_operands) == 0x5, "struct story_place_players_operands has the size of the program ROM's records");
_Static_assert(sizeof(struct story_floor_operands) == 0x1, "struct story_floor_operands has the size of the program ROM's records");
_Static_assert(sizeof(struct story_wait_or_presses_operands) == 0x2, "struct story_wait_or_presses_operands has the size of the program ROM's records");
_Static_assert(sizeof(struct story_child_slot) == 0x2, "struct story_child_slot has the size of the game's blocks");
_Static_assert(sizeof(struct story_player_offset) == 0x4, "struct story_player_offset has the size of the program ROM's records");
_Static_assert(sizeof(struct queued_sound) == 0x2, "struct queued_sound has the size of the game's blocks");
_Static_assert(sizeof(struct camera_scroll) == 0x7, "struct camera_scroll has the size of the program ROM's records");
_Static_assert(sizeof(struct scroll_part) == 0x4, "struct scroll_part has the size of the program ROM's records");
_Static_assert(sizeof(struct scroll_axis) == 0x3, "struct scroll_axis has the size of the game's blocks");
_Static_assert(sizeof(struct map_offset) == 0x2, "struct map_offset has the size of the game's blocks");
_Static_assert(sizeof(struct floor_map_cell) == 0x1, "struct floor_map_cell has the size of the game's blocks");
_Static_assert(sizeof(struct depth_row) == 0x2, "struct depth_row has the size of the game's blocks");
_Static_assert(sizeof(struct palette_effect_repeat_step) == 0x4, "struct palette_effect_repeat_step has the size of the program ROM's records");
_Static_assert(sizeof(struct test_page_menu) == 0x3, "struct test_page_menu has the size of the program ROM's records");
_Static_assert(sizeof(struct tile_block_picture) == 0x3, "struct tile_block_picture has the size of the program ROM's records");
_Static_assert(sizeof(struct profile_text_head) == 0x2, "struct profile_text_head has the size of the program ROM's records");
_Static_assert(sizeof(struct profile_text_place) == 0x2, "struct profile_text_place has the size of the program ROM's records");
_Static_assert(sizeof(struct layer_block) == 0x12, "struct layer_block has the size of the program ROM's records");
_Static_assert(sizeof(struct animation_frame) == 0x4, "struct animation_frame has the size of the program ROM's records");
_Static_assert(sizeof(struct animation_end) == 0x4, "struct animation_end has the size of the program ROM's records");
_Static_assert(sizeof(struct listed_sprite) == 0x6, "struct listed_sprite has the size of the program ROM's records");

#define ANIMATION_SET(address) ((const struct animation_set *)data_record((address), sizeof(struct animation_set)))
#define SHADOW_SPRITE(address) ((const struct shadow_sprite *)data_record((address), sizeof(struct shadow_sprite)))
#define LAYER_MAP(address) ((const struct layer_map *)data_record((address), sizeof(struct layer_map)))
#define PALETTE_LOAD(address) ((const struct palette_load *)data_record((address), sizeof(struct palette_load)))
#define SPAWN(address) ((const struct spawn *)data_record((address), sizeof(struct spawn)))
#define TILE_PICTURE_PLACE(address) ((const struct tile_picture_place *)data_record((address), sizeof(struct tile_picture_place)))
#define TEST_MENU_LINE(address) ((const struct test_menu_line *)data_record((address), sizeof(struct test_menu_line)))
#define PATH_STEP(address) ((const struct path_step *)data_record((address), sizeof(struct path_step)))
#define PATH_START(address) ((const struct path_start *)data_record((address), sizeof(struct path_start)))
#define DEMO_INPUT(address) ((const struct demo_input *)data_record((address), sizeof(struct demo_input)))
#define TEST_PALETTE(address) ((const struct test_palette *)data_record((address), sizeof(struct test_palette)))
#define VECTOR(address) ((const struct vector *)data_record((address), sizeof(struct vector)))
#define ENEMY_BEHAVIOUR(address) ((const struct enemy_behaviour *)data_record((address), sizeof(struct enemy_behaviour)))
#define BEHAVIOUR_CHOICE(address) ((const struct behaviour_choice *)data_record((address), sizeof(struct behaviour_choice)))
#define GAUGE_PLAYER(address) ((const struct gauge_player *)data_record((address), sizeof(struct gauge_player)))
#define TEST_PLAYER(address) ((const struct test_player *)data_record((address), sizeof(struct test_player)))
#define PLACEMENT(address) ((const struct placement *)data_record((address), sizeof(struct placement)))
#define PLAYER_KIND(address) ((const struct player_kind *)data_record((address), sizeof(struct player_kind)))
#define STAGE_SLOT(address) ((const struct stage_slot *)data_record((address), sizeof(struct stage_slot)))
#define HIT_BOX(address) ((const struct hit_box *)data_record((address), sizeof(struct hit_box)))
#define PART(address) ((const struct part *)data_record((address), sizeof(struct part)))
#define PATTERN_START(address) ((const struct pattern_start *)data_record((address), sizeof(struct pattern_start)))
#define PART_OFFSET(address) ((const struct part_offset *)data_record((address), sizeof(struct part_offset)))
#define BONUS_PLAYER(address) ((const struct bonus_player *)data_record((address), sizeof(struct bonus_player)))
#define XZ_OFFSET(address) ((const struct xz_offset *)data_record((address), sizeof(struct xz_offset)))
#define NAME_ENTRY_PLAYER(address) ((const struct name_entry_player *)data_record((address), sizeof(struct name_entry_player)))
#define SCORE_ADDRESS(address) (*(const uint16_t *)data_record((address), 2))
#define SCORE_ADDRESS_8(address) (*(const uint8_t *)data_record((address), 1))
#define SCORE_ADDRESS_32(address) (*(const uint32_t *)data_record((address), 4))
#define PLACE_SUFFIX(address) ((const struct place_suffix *)data_record((address), sizeof(struct place_suffix)))
#define NAME_ENTRY_BLOCK(address) ((const struct name_entry_block *)data_record((address), sizeof(struct name_entry_block)))
#define NAME_ENTRY_COLUMN(address) ((const struct name_entry_column *)data_record((address), sizeof(struct name_entry_column)))
#define HIGH_SCORE_ICON(address) (*(const uint8_t *)data_record((address), 1))
#define HIGH_SCORE_ICON_16(address) (*(const uint16_t *)data_record((address), 2))
#define HIGH_SCORE_ICON_32(address) (*(const uint32_t *)data_record((address), 4))
#define CHARGE_WAIT(address) (*(const uint16_t *)data_record((address), 2))
#define CHARGE_WAIT_8(address) (*(const uint8_t *)data_record((address), 1))
#define CHARGE_WAIT_32(address) (*(const uint32_t *)data_record((address), 4))
#define HELPER_START(address) ((const struct helper_start *)data_record((address), sizeof(struct helper_start)))
#define HELPER_DISTANCE(address) (*(const uint16_t *)data_record((address), 2))
#define HELPER_DISTANCE_8(address) (*(const uint8_t *)data_record((address), 1))
#define HELPER_DISTANCE_32(address) (*(const uint32_t *)data_record((address), 4))
#define GAME_TEXT_ENTRY(address) (*(const uint16_t *)data_record((address), 2))
#define GAME_TEXT_ENTRY_8(address) (*(const uint8_t *)data_record((address), 1))
#define GAME_TEXT_ENTRY_32(address) (*(const uint32_t *)data_record((address), 4))
#define EXIT_SPEED(address) ((const struct exit_speed *)data_record((address), sizeof(struct exit_speed)))
#define PLAYER_BLANK(address) ((const struct player_blank *)data_record((address), sizeof(struct player_blank)))
#define WAVE_COSINE(address) (*(const uint8_t *)data_record((address), 1))
#define WAVE_COSINE_16(address) (*(const uint16_t *)data_record((address), 2))
#define WAVE_COSINE_32(address) (*(const uint32_t *)data_record((address), 4))
#define SHAKE_STEP(address) ((const struct shake_step *)data_record((address), sizeof(struct shake_step)))
#define LAYER_SCROLL(address) ((const struct layer_scroll *)data_record((address), sizeof(struct layer_scroll)))
#define LAYER_OFFSET_STEP(address) ((const struct layer_offset_step *)data_record((address), sizeof(struct layer_offset_step)))
#define LAYER_STEP_WORD(address) (*(const uint16_t *)data_record((address), 2))
#define LAYER_STEP_WORD_8(address) (*(const uint8_t *)data_record((address), 1))
#define LAYER_STEP_WORD_32(address) (*(const uint32_t *)data_record((address), 4))
#define GOON_ENTRANCE(address) ((const struct goon_entrance *)data_record((address), sizeof(struct goon_entrance)))
#define DESCENT_START(address) ((const struct descent_start *)data_record((address), sizeof(struct descent_start)))
#define WAITING_HAT_GOON_START(address) ((const struct waiting_hat_goon_start *)data_record((address), sizeof(struct waiting_hat_goon_start)))
#define GOON_WALK_IN_START(address) ((const struct goon_walk_in_start *)data_record((address), sizeof(struct goon_walk_in_start)))
#define DELAYED_START(address) ((const struct delayed_start *)data_record((address), sizeof(struct delayed_start)))
#define GOON_SIDE_ENTRY(address) ((const struct goon_side_entry *)data_record((address), sizeof(struct goon_side_entry)))
#define GOON_RUN_IN_START(address) ((const struct goon_run_in_start *)data_record((address), sizeof(struct goon_run_in_start)))
#define HAT_GOON_JUMP_IN_START(address) ((const struct hat_goon_jump_in_start *)data_record((address), sizeof(struct hat_goon_jump_in_start)))
#define FAT_GOON_DROP_ROUTE(address) ((const struct fat_goon_drop_route *)data_record((address), sizeof(struct fat_goon_drop_route)))
#define TIMED_SPAWN(address) ((const struct timed_spawn *)data_record((address), sizeof(struct timed_spawn)))
#define DOOR_RELEASE(address) ((const struct door_release *)data_record((address), sizeof(struct door_release)))
#define KRUSTYLAND_DOOR(address) ((const struct krustyland_door *)data_record((address), sizeof(struct krustyland_door)))
#define PROP(address) ((const struct prop *)data_record((address), sizeof(struct prop)))
#define DREAM_BALL_FLING(address) ((const struct dream_ball_fling *)data_record((address), sizeof(struct dream_ball_fling)))
#define CEMETERY_PIECE(address) ((const struct cemetery_piece *)data_record((address), sizeof(struct cemetery_piece)))
#define POLICE_CAR_ARRIVAL(address) ((const struct police_car_arrival *)data_record((address), sizeof(struct police_car_arrival)))
#define POLICE_CAR_DOOR(address) ((const struct police_car_door *)data_record((address), sizeof(struct police_car_door)))
#define CAR_DOOR_RELEASE(address) ((const struct car_door_release *)data_record((address), sizeof(struct car_door_release)))
#define FLOOR_COLUMN(address) ((const struct floor_column *)data_record((address), sizeof(struct floor_column)))
#define BOULDER_DROP(address) ((const struct boulder_drop *)data_record((address), sizeof(struct boulder_drop)))
#define SHAKING_SCENERY_ANIMATION_RUN(address) ((const struct shaking_scenery_animation_run *)data_record((address), sizeof(struct shaking_scenery_animation_run)))
#define RUNNING_ANIMAL(address) ((const struct running_animal *)data_record((address), sizeof(struct running_animal)))
#define RUNNING_ANIMAL_TIMING(address) ((const struct running_animal_timing *)data_record((address), sizeof(struct running_animal_timing)))
#define OBSTACLE_DROP(address) ((const struct obstacle_drop *)data_record((address), sizeof(struct obstacle_drop)))
#define LOOPING_SCENERY_MOVE(address) ((const struct looping_scenery_move *)data_record((address), sizeof(struct looping_scenery_move)))
#define FOOD_MOVE(address) ((const struct food_move *)data_record((address), sizeof(struct food_move)))
#define BYSTANDER_ANIMATION_SET(address) ((const struct bystander_animation_set *)data_record((address), sizeof(struct bystander_animation_set)))
#define BYSTANDER(address) ((const struct bystander *)data_record((address), sizeof(struct bystander)))
#define FIREMAN_GOON_START(address) ((const struct fireman_goon_start *)data_record((address), sizeof(struct fireman_goon_start)))
#define TEACUP_GOON_ATTRIBUTES(address) (*(const uint8_t *)data_record((address), 1))
#define TEACUP_GOON_ATTRIBUTES_16(address) (*(const uint16_t *)data_record((address), 2))
#define TEACUP_GOON_ATTRIBUTES_32(address) (*(const uint32_t *)data_record((address), 4))
#define CLOWN_POSE(address) ((const struct clown_pose *)data_record((address), sizeof(struct clown_pose)))
#define BLUEBIRD_ENTRY(address) ((const struct bluebird_entry *)data_record((address), sizeof(struct bluebird_entry)))
#define BLUEBIRD_LAUNCH(address) ((const struct bluebird_launch *)data_record((address), sizeof(struct bluebird_launch)))
#define RANDOM_POSE_FIGURE(address) ((const struct random_pose_figure *)data_record((address), sizeof(struct random_pose_figure)))
#define CHILD_OBJECT(address) ((const struct child_object *)data_record((address), sizeof(struct child_object)))
#define VELOCITY(address) ((const struct velocity *)data_record((address), sizeof(struct velocity)))
#define BOB_HEIGHT(address) (*(const int8_t *)data_record((address), 1))
#define BOB_HEIGHT_16(address) (*(const uint16_t *)data_record((address), 2))
#define BOB_HEIGHT_32(address) (*(const uint32_t *)data_record((address), 4))
#define TIMED_MOVE(address) ((const struct timed_move *)data_record((address), sizeof(struct timed_move)))
#define DROP_START(address) ((const struct drop_start *)data_record((address), sizeof(struct drop_start)))
#define APPEARANCE(address) ((const struct appearance *)data_record((address), sizeof(struct appearance)))
#define TIMED_SPOT(address) ((const struct timed_spot *)data_record((address), sizeof(struct timed_spot)))
#define GORILLA_ENTRANCE(address) ((const struct gorilla_entrance *)data_record((address), sizeof(struct gorilla_entrance)))
#define KNIGHT_ENTRANCE(address) ((const struct knight_entrance *)data_record((address), sizeof(struct knight_entrance)))
#define KNIGHT_ENTRANCE_STYLE(address) ((const struct knight_entrance_style *)data_record((address), sizeof(struct knight_entrance_style)))
#define POSE(address) ((const struct pose *)data_record((address), sizeof(struct pose)))
#define ROBOT_PIECE(address) ((const struct robot_piece *)data_record((address), sizeof(struct robot_piece)))
#define CHANNEL_6_SCENERY_PART(address) ((const struct channel_6_scenery_part *)data_record((address), sizeof(struct channel_6_scenery_part)))
#define TIMED_STEP(address) ((const struct timed_step *)data_record((address), sizeof(struct timed_step)))
#define DREAMLAND_BOSS_VITALITY_LEVEL(address) (*(const uint8_t *)data_record((address), 1))
#define DREAMLAND_BOSS_VITALITY_LEVEL_16(address) (*(const uint16_t *)data_record((address), 2))
#define DREAMLAND_BOSS_VITALITY_LEVEL_32(address) (*(const uint32_t *)data_record((address), 4))
#define LAUNCH(address) ((const struct launch *)data_record((address), sizeof(struct launch)))
#define CHAIN_LINK(address) ((const struct chain_link *)data_record((address), sizeof(struct chain_link)))
#define DOOR_SPAWN(address) ((const struct door_spawn *)data_record((address), sizeof(struct door_spawn)))
#define DOOR_OPENING(address) ((const struct door_opening *)data_record((address), sizeof(struct door_opening)))
#define PLAYER_MOVE(address) ((const struct player_move *)data_record((address), sizeof(struct player_move)))
#define ATTACK_BOX(address) ((const struct attack_box *)data_record((address), sizeof(struct attack_box)))
#define TEAM_MOVE(address) ((const struct team_move *)data_record((address), sizeof(struct team_move)))
#define SECOND_OBJECT_FACING(address) (*(const uint8_t *)data_record((address), 1))
#define SECOND_OBJECT_FACING_16(address) (*(const uint16_t *)data_record((address), 2))
#define SECOND_OBJECT_FACING_32(address) (*(const uint32_t *)data_record((address), 4))
#define STATE_START(address) ((const struct state_start *)data_record((address), sizeof(struct state_start)))
#define BEATEN_HEALTH(address) (*(const uint8_t *)data_record((address), 1))
#define BEATEN_HEALTH_16(address) (*(const uint16_t *)data_record((address), 2))
#define BEATEN_HEALTH_32(address) (*(const uint32_t *)data_record((address), 4))
#define QUICK_ATTACK_CHANCE(address) (*(const uint8_t *)data_record((address), 1))
#define QUICK_ATTACK_CHANCE_16(address) (*(const uint16_t *)data_record((address), 2))
#define QUICK_ATTACK_CHANCE_32(address) (*(const uint32_t *)data_record((address), 4))
#define WALK_SPEED(address) (*(const uint8_t *)data_record((address), 1))
#define WALK_SPEED_16(address) (*(const uint16_t *)data_record((address), 2))
#define WALK_SPEED_32(address) (*(const uint32_t *)data_record((address), 4))
#define LINE_PIECE(address) ((const struct line_piece *)data_record((address), sizeof(struct line_piece)))
#define PART_FLIGHT(address) ((const struct part_flight *)data_record((address), sizeof(struct part_flight)))
#define PROFILE_MOVE(address) ((const struct profile_move *)data_record((address), sizeof(struct profile_move)))
#define GAUGE_COLUMN(address) ((const struct gauge_column *)data_record((address), sizeof(struct gauge_column)))
#define BIG_DIGIT(address) ((const struct big_digit *)data_record((address), sizeof(struct big_digit)))
#define GAUGE_STEP(address) ((const struct gauge_step *)data_record((address), sizeof(struct gauge_step)))
#define RANK_AMOUNT(address) (*(const uint8_t *)data_record((address), 1))
#define RANK_AMOUNT_16(address) (*(const uint16_t *)data_record((address), 2))
#define RANK_AMOUNT_32(address) (*(const uint32_t *)data_record((address), 4))
#define PORTRAIT_AREA(address) ((const struct portrait_area *)data_record((address), sizeof(struct portrait_area)))
#define SOUND_TEST_COMMAND(address) (*(const uint16_t *)data_record((address), 2))
#define SOUND_TEST_COMMAND_8(address) (*(const uint8_t *)data_record((address), 1))
#define SOUND_TEST_COMMAND_32(address) (*(const uint32_t *)data_record((address), 4))
#define PLAYER(address) ((const struct player *)data_record((address), sizeof(struct player)))
#define SCORE_ADDITION(address) ((const struct score_addition *)data_record((address), sizeof(struct score_addition)))
#define DEMO(address) ((const struct demo *)data_record((address), sizeof(struct demo)))
#define SCENE_ROUTINE(address) ((const struct scene_routine *)data_record((address), sizeof(struct scene_routine)))
#define PALETTE_EFFECT(address) ((const struct palette_effect *)data_record((address), sizeof(struct palette_effect)))
#define PALETTE_EFFECT_STEP(address) ((const struct palette_effect_step *)data_record((address), sizeof(struct palette_effect_step)))
#define PALETTE_SET(address) (*(const uint16_t *)data_record((address), 2))
#define PALETTE_SET_8(address) (*(const uint8_t *)data_record((address), 1))
#define PALETTE_SET_32(address) (*(const uint32_t *)data_record((address), 4))
#define FADE_RANGE(address) ((const struct fade_range *)data_record((address), sizeof(struct fade_range)))
#define PALETTE_CLEAR(address) ((const struct palette_clear *)data_record((address), sizeof(struct palette_clear)))
#define HURT_EFFECT_ROW(address) ((const struct hurt_effect_row *)data_record((address), sizeof(struct hurt_effect_row)))
#define ANIMATION_SET_INDEX(address) (*(const uint16_t *)data_record((address), 2))
#define ANIMATION_SET_INDEX_8(address) (*(const uint8_t *)data_record((address), 1))
#define ANIMATION_SET_INDEX_32(address) (*(const uint32_t *)data_record((address), 4))
#define ANIMATION_TABLE(address) (*(const uint16_t *)data_record((address), 2))
#define ANIMATION_TABLE_8(address) (*(const uint8_t *)data_record((address), 1))
#define ANIMATION_TABLE_32(address) (*(const uint32_t *)data_record((address), 4))
#define SCENE_AREA(address) ((const struct scene_area *)data_record((address), sizeof(struct scene_area)))
#define SCENE_AREA_LIST(address) (*(const uint16_t *)data_record((address), 2))
#define SCENE_AREA_LIST_8(address) (*(const uint8_t *)data_record((address), 1))
#define SCENE_AREA_LIST_32(address) (*(const uint32_t *)data_record((address), 4))
#define LAYER_MODE(address) ((const struct layer_mode *)data_record((address), sizeof(struct layer_mode)))
#define LAYER_MODE_LIST(address) (*(const uint16_t *)data_record((address), 2))
#define LAYER_MODE_LIST_8(address) (*(const uint8_t *)data_record((address), 1))
#define LAYER_MODE_LIST_32(address) (*(const uint32_t *)data_record((address), 4))
#define TILE_PICTURE(address) ((const struct tile_picture *)data_record((address), sizeof(struct tile_picture)))
#define TILE_PICTURE_ENTRY(address) (*(const uint16_t *)data_record((address), 2))
#define TILE_PICTURE_ENTRY_8(address) (*(const uint8_t *)data_record((address), 1))
#define TILE_PICTURE_ENTRY_32(address) (*(const uint32_t *)data_record((address), 4))
#define HIT_ANIMATION(address) (*(const uint8_t *)data_record((address), 1))
#define HIT_ANIMATION_16(address) (*(const uint16_t *)data_record((address), 2))
#define HIT_ANIMATION_32(address) (*(const uint32_t *)data_record((address), 4))
#define OBJECT(address) ((struct object *)ram_at((address), sizeof(struct object)))
#define OBJECT_SETUP(address) ((const struct object_setup *)data_record((address), sizeof(struct object_setup)))
#define PALETTE_JOB(address) ((struct palette_job *)ram_at((address), sizeof(struct palette_job)))
#define SPRITE_ENTRY(address) ((struct sprite_entry *)ram_at((address), sizeof(struct sprite_entry)))
#define QUEUED_JOB(address) ((struct queued_job *)ram_at((address), sizeof(struct queued_job)))
#define PLAYER_INPUT(address) ((struct player_input *)ram_at((address), sizeof(struct player_input)))
#define SHAPE_COLUMN(address) ((const struct shape_column *)data_record((address), sizeof(struct shape_column)))
#define FIGURE_POSE(address) (*(const uint8_t *)data_record((address), 1))
#define FIGURE_POSE_16(address) (*(const uint16_t *)data_record((address), 2))
#define FIGURE_POSE_32(address) (*(const uint32_t *)data_record((address), 4))
#define BOSS_BOX(address) ((const struct boss_box *)data_record((address), sizeof(struct boss_box)))
#define GAUGE_HEALTH(address) (*(const uint8_t *)data_record((address), 1))
#define GAUGE_HEALTH_16(address) (*(const uint16_t *)data_record((address), 2))
#define GAUGE_HEALTH_32(address) (*(const uint32_t *)data_record((address), 4))
#define ATTACK_RANGE(address) ((const struct attack_range *)data_record((address), sizeof(struct attack_range)))
#define PLAYER_VALUES(address) ((struct player_values *)ram_at((address), sizeof(struct player_values)))
#define COIN_SLOT(address) ((struct coin_slot *)ram_at((address), sizeof(struct coin_slot)))
#define PLAYER_COUNTERS(address) ((struct player_counters *)ram_at((address), sizeof(struct player_counters)))
#define DEMO_PLAYBACK(address) ((struct demo_playback *)ram_at((address), sizeof(struct demo_playback)))
#define ATTRACT_PICTURE(address) ((const struct attract_picture *)data_record((address), sizeof(struct attract_picture)))
#define STORY_OBJECT_START(address) ((const struct story_object_start *)data_record((address), sizeof(struct story_object_start)))
#define CAMERA_ENTRY(address) ((const struct camera_entry *)data_record((address), sizeof(struct camera_entry)))
#define CAMERA_CHECK(address) ((const struct camera_check *)data_record((address), sizeof(struct camera_check)))
#define BEHAVIOUR_CHANCE(address) (*(const uint8_t *)data_record((address), 1))
#define BEHAVIOUR_CHANCE_16(address) (*(const uint16_t *)data_record((address), 2))
#define BEHAVIOUR_CHANCE_32(address) (*(const uint32_t *)data_record((address), 4))
#define BEHAVIOUR_ACTION(address) (*(const uint8_t *)data_record((address), 1))
#define BEHAVIOUR_ACTION_16(address) (*(const uint16_t *)data_record((address), 2))
#define BEHAVIOUR_ACTION_32(address) (*(const uint32_t *)data_record((address), 4))
#define BYTE_VARIABLE(address) ((struct byte_variable *)ram_at((address), sizeof(struct byte_variable)))
#define WORD_VARIABLE(address) ((struct word_variable *)ram_at((address), sizeof(struct word_variable)))
#define BCD_WORD(address) ((struct bcd_word *)ram_at((address), sizeof(struct bcd_word)))
#define FLOOR_CELL(address) ((struct floor_cell *)ram_at((address), sizeof(struct floor_cell)))
#define NAME_INITIALS(address) ((struct name_initials *)ram_at((address), sizeof(struct name_initials)))
#define NAME_ENTRY_RANK(address) ((struct name_entry_rank *)ram_at((address), sizeof(struct name_entry_rank)))
#define NAME_ENTRY_SLOT(address) ((struct name_entry_slot *)ram_at((address), sizeof(struct name_entry_slot)))
#define CARRIED_OFFSET(address) ((const struct carried_offset *)data_record((address), sizeof(struct carried_offset)))
#define SINE(address) (*(const uint8_t *)data_record((address), 1))
#define SINE_16(address) (*(const uint16_t *)data_record((address), 2))
#define SINE_32(address) (*(const uint32_t *)data_record((address), 4))
#define BCD_BIT_VALUE(address) (*(const uint8_t *)data_record((address), 1))
#define BCD_BIT_VALUE_16(address) (*(const uint16_t *)data_record((address), 2))
#define BCD_BIT_VALUE_32(address) (*(const uint32_t *)data_record((address), 4))
#define HIT_LIMIT(address) (*(const uint8_t *)data_record((address), 1))
#define HIT_LIMIT_16(address) (*(const uint16_t *)data_record((address), 2))
#define HIT_LIMIT_32(address) (*(const uint32_t *)data_record((address), 4))
#define FOOD_PATTERN(address) (*(const uint8_t *)data_record((address), 1))
#define FOOD_PATTERN_16(address) (*(const uint16_t *)data_record((address), 2))
#define FOOD_PATTERN_32(address) (*(const uint32_t *)data_record((address), 4))
#define JUMP_ATTACK_SETTING(address) (*(const uint16_t *)data_record((address), 2))
#define JUMP_ATTACK_SETTING_8(address) (*(const uint8_t *)data_record((address), 1))
#define JUMP_ATTACK_SETTING_32(address) (*(const uint32_t *)data_record((address), 4))
#define HIT_SPARK_HEIGHT(address) (*(const uint8_t *)data_record((address), 1))
#define HIT_SPARK_HEIGHT_16(address) (*(const uint16_t *)data_record((address), 2))
#define HIT_SPARK_HEIGHT_32(address) (*(const uint32_t *)data_record((address), 4))
#define SCRIPT_COMMAND(address) (*(const uint8_t *)data_record((address), 1))
#define SCRIPT_COMMAND_16(address) (*(const uint16_t *)data_record((address), 2))
#define SCRIPT_COMMAND_32(address) (*(const uint32_t *)data_record((address), 4))
#define DOOR_SPAWN_LIST(address) (*(const uint16_t *)data_record((address), 2))
#define DOOR_SPAWN_LIST_8(address) (*(const uint8_t *)data_record((address), 1))
#define DOOR_SPAWN_LIST_32(address) (*(const uint32_t *)data_record((address), 4))
#define SPAWN_LIST(address) (*(const uint16_t *)data_record((address), 2))
#define SPAWN_LIST_8(address) (*(const uint8_t *)data_record((address), 1))
#define SPAWN_LIST_32(address) (*(const uint32_t *)data_record((address), 4))
#define BONUS_PLAYER_RECORD(address) (*(const uint16_t *)data_record((address), 2))
#define BONUS_PLAYER_RECORD_8(address) (*(const uint8_t *)data_record((address), 1))
#define BONUS_PLAYER_RECORD_32(address) (*(const uint32_t *)data_record((address), 4))
#define SPRITE_CODE(address) (*(const uint16_t *)data_record((address), 2))
#define SPRITE_CODE_8(address) (*(const uint8_t *)data_record((address), 1))
#define SPRITE_CODE_32(address) (*(const uint32_t *)data_record((address), 4))
#define FLOOR_TEMPLATE_CELL(address) (*(const uint8_t *)data_record((address), 1))
#define FLOOR_TEMPLATE_CELL_16(address) (*(const uint16_t *)data_record((address), 2))
#define FLOOR_TEMPLATE_CELL_32(address) (*(const uint32_t *)data_record((address), 4))
#define PATH_LOOP(address) ((const struct path_loop *)data_record((address), sizeof(struct path_loop)))
#define CAGE_PART_OFFSET(address) ((const struct cage_part_offset *)data_record((address), sizeof(struct cage_part_offset)))
#define SCRIPT_OPERAND(address) (*(const uint8_t *)data_record((address), 1))
#define SCRIPT_OPERAND_16(address) (*(const uint16_t *)data_record((address), 2))
#define SCRIPT_OPERAND_32(address) (*(const uint32_t *)data_record((address), 4))
#define HIGH_SCORE_RECORD(address) ((struct high_score_record *)ram_at((address), sizeof(struct high_score_record)))
#define STORY_OPERATION(address) ((const struct story_operation *)data_record((address), sizeof(struct story_operation)))
#define STORY_KIND_OPERANDS(address) ((const struct story_kind_operands *)data_record((address), sizeof(struct story_kind_operands)))
#define STORY_ANIMATION_OPERANDS(address) ((const struct story_animation_operands *)data_record((address), sizeof(struct story_animation_operands)))
#define STORY_PLACE_OPERANDS(address) ((const struct story_place_operands *)data_record((address), sizeof(struct story_place_operands)))
#define STORY_SPEED_OPERANDS(address) ((const struct story_speed_operands *)data_record((address), sizeof(struct story_speed_operands)))
#define STORY_ACCELERATION_OPERANDS(address) ((const struct story_acceleration_operands *)data_record((address), sizeof(struct story_acceleration_operands)))
#define STORY_ACCELERATION_XY_OPERANDS(address) ((const struct story_acceleration_xy_operands *)data_record((address), sizeof(struct story_acceleration_xy_operands)))
#define OBJECT_VARIABLE(address) ((struct object_variable *)ram_at((address), sizeof(struct object_variable)))
#define STORY_VARIABLE_OPERANDS(address) ((const struct story_variable_operands *)data_record((address), sizeof(struct story_variable_operands)))
#define STORY_FACE_OPERANDS(address) ((const struct story_face_operands *)data_record((address), sizeof(struct story_face_operands)))
#define STORY_TARGET_OPERANDS(address) ((const struct story_target_operands *)data_record((address), sizeof(struct story_target_operands)))
#define STORY_WAIT_OPERANDS(address) ((const struct story_wait_operands *)data_record((address), sizeof(struct story_wait_operands)))
#define STORY_HIT_BOX_OPERANDS(address) ((const struct story_hit_box_operands *)data_record((address), sizeof(struct story_hit_box_operands)))
#define STORY_LINE_UP_OPERANDS(address) ((const struct story_line_up_operands *)data_record((address), sizeof(struct story_line_up_operands)))
#define STORY_SOUND_IF_PLAYER_OPERANDS(address) ((const struct story_sound_if_player_operands *)data_record((address), sizeof(struct story_sound_if_player_operands)))
#define STORY_SOUND_OPERANDS(address) ((const struct story_sound_operands *)data_record((address), sizeof(struct story_sound_operands)))
#define STORY_ATTRIBUTES_OPERANDS(address) ((const struct story_attributes_operands *)data_record((address), sizeof(struct story_attributes_operands)))
#define STORY_PLAYERS_ANIMATION_OPERANDS(address) ((const struct story_players_animation_operands *)data_record((address), sizeof(struct story_players_animation_operands)))
#define STORY_HEIGHT_OPERANDS(address) ((const struct story_height_operands *)data_record((address), sizeof(struct story_height_operands)))
#define STORY_CAMERA_OPERANDS(address) ((const struct story_camera_operands *)data_record((address), sizeof(struct story_camera_operands)))
#define STORY_SET_VARIABLE_OPERANDS(address) ((const struct story_set_variable_operands *)data_record((address), sizeof(struct story_set_variable_operands)))
#define STORY_X_OPERANDS(address) ((const struct story_x_operands *)data_record((address), sizeof(struct story_x_operands)))
#define STORY_PLACE_PLAYERS_OPERANDS(address) ((const struct story_place_players_operands *)data_record((address), sizeof(struct story_place_players_operands)))
#define STORY_FLOOR_OPERANDS(address) ((const struct story_floor_operands *)data_record((address), sizeof(struct story_floor_operands)))
#define STORY_WAIT_OR_PRESSES_OPERANDS(address) ((const struct story_wait_or_presses_operands *)data_record((address), sizeof(struct story_wait_or_presses_operands)))
#define PLAYER_VOICE(address) (*(const uint16_t *)data_record((address), 2))
#define PLAYER_VOICE_8(address) (*(const uint8_t *)data_record((address), 1))
#define PLAYER_VOICE_32(address) (*(const uint32_t *)data_record((address), 4))
#define STORY_CHILD_SLOT(address) ((struct story_child_slot *)ram_at((address), sizeof(struct story_child_slot)))
#define STORY_PLAYER_OFFSET(address) ((const struct story_player_offset *)data_record((address), sizeof(struct story_player_offset)))
#define LINE_UP_ORDER(address) (*(const uint8_t *)data_record((address), 1))
#define LINE_UP_ORDER_16(address) (*(const uint16_t *)data_record((address), 2))
#define LINE_UP_ORDER_32(address) (*(const uint32_t *)data_record((address), 4))
#define EEPROM_SIGNAL(address) (*(const uint8_t *)data_record((address), 1))
#define EEPROM_SIGNAL_16(address) (*(const uint16_t *)data_record((address), 2))
#define EEPROM_SIGNAL_32(address) (*(const uint32_t *)data_record((address), 4))
#define QUEUED_SOUND(address) ((struct queued_sound *)ram_at((address), sizeof(struct queued_sound)))
#define CAMERA_SCROLL(address) ((const struct camera_scroll *)data_record((address), sizeof(struct camera_scroll)))
#define SCROLL_PART(address) ((const struct scroll_part *)data_record((address), sizeof(struct scroll_part)))
#define SCROLL_AXIS(address) ((struct scroll_axis *)ram_at((address), sizeof(struct scroll_axis)))
#define MAP_OFFSET(address) ((struct map_offset *)ram_at((address), sizeof(struct map_offset)))
#define BLOCK_TILE(address) (*(const uint8_t *)data_record((address), 1))
#define BLOCK_TILE_16(address) (*(const uint16_t *)data_record((address), 2))
#define BLOCK_TILE_32(address) (*(const uint32_t *)data_record((address), 4))
#define BLOCK_TILE_FLAG(address) (*(const uint8_t *)data_record((address), 1))
#define BLOCK_TILE_FLAG_16(address) (*(const uint16_t *)data_record((address), 2))
#define BLOCK_TILE_FLAG_32(address) (*(const uint32_t *)data_record((address), 4))
#define FLOOR_MAP_CELL(address) ((struct floor_map_cell *)ram_at((address), sizeof(struct floor_map_cell)))
#define DEPTH_ROW(address) ((struct depth_row *)ram_at((address), sizeof(struct depth_row)))
#define PALETTE_EFFECT_REPEAT_STEP(address) ((const struct palette_effect_repeat_step *)data_record((address), sizeof(struct palette_effect_repeat_step)))
#define SCENE_MUSIC_ADDRESS(address) (*(const uint16_t *)data_record((address), 2))
#define SCENE_MUSIC_ADDRESS_8(address) (*(const uint8_t *)data_record((address), 1))
#define SCENE_MUSIC_ADDRESS_32(address) (*(const uint32_t *)data_record((address), 4))
#define SCENE_MUSIC_COMMAND(address) (*(const uint16_t *)data_record((address), 2))
#define SCENE_MUSIC_COMMAND_8(address) (*(const uint8_t *)data_record((address), 1))
#define SCENE_MUSIC_COMMAND_32(address) (*(const uint32_t *)data_record((address), 4))
#define TEST_PAGE_MENU(address) ((const struct test_page_menu *)data_record((address), sizeof(struct test_page_menu)))
#define TILE_BLOCK_PICTURE(address) ((const struct tile_block_picture *)data_record((address), sizeof(struct tile_block_picture)))
#define PICTURE_TILE(address) (*(const uint8_t *)data_record((address), 1))
#define PICTURE_TILE_16(address) (*(const uint16_t *)data_record((address), 2))
#define PICTURE_TILE_32(address) (*(const uint32_t *)data_record((address), 4))
#define SCREEN_TEXT_BYTE(address) (*(const uint8_t *)data_record((address), 1))
#define SCREEN_TEXT_BYTE_16(address) (*(const uint16_t *)data_record((address), 2))
#define SCREEN_TEXT_BYTE_32(address) (*(const uint32_t *)data_record((address), 4))
#define FACTORY_SETTING_BYTE(address) (*(const uint8_t *)data_record((address), 1))
#define FACTORY_SETTING_BYTE_16(address) (*(const uint16_t *)data_record((address), 2))
#define FACTORY_SETTING_BYTE_32(address) (*(const uint32_t *)data_record((address), 4))
#define BIG_TEXT_BYTE(address) (*(const uint8_t *)data_record((address), 1))
#define BIG_TEXT_BYTE_16(address) (*(const uint16_t *)data_record((address), 2))
#define BIG_TEXT_BYTE_32(address) (*(const uint32_t *)data_record((address), 4))
#define TEST_TEXT_BYTE(address) (*(const uint8_t *)data_record((address), 1))
#define TEST_TEXT_BYTE_16(address) (*(const uint16_t *)data_record((address), 2))
#define TEST_TEXT_BYTE_32(address) (*(const uint32_t *)data_record((address), 4))
#define PRINTED_TEXT_BYTE(address) (*(const uint8_t *)data_record((address), 1))
#define PRINTED_TEXT_BYTE_16(address) (*(const uint16_t *)data_record((address), 2))
#define PRINTED_TEXT_BYTE_32(address) (*(const uint32_t *)data_record((address), 4))
#define TEST_MENU_LINE_BYTE(address) (*(const uint8_t *)data_record((address), 1))
#define TEST_MENU_LINE_BYTE_16(address) (*(const uint16_t *)data_record((address), 2))
#define TEST_MENU_LINE_BYTE_32(address) (*(const uint32_t *)data_record((address), 4))
#define PROFILE_TEXT_HEAD(address) ((const struct profile_text_head *)data_record((address), sizeof(struct profile_text_head)))
#define PROFILE_TEXT_PLACE(address) ((const struct profile_text_place *)data_record((address), sizeof(struct profile_text_place)))
#define PROFILE_LETTER(address) (*(const uint8_t *)data_record((address), 1))
#define PROFILE_LETTER_16(address) (*(const uint16_t *)data_record((address), 2))
#define PROFILE_LETTER_32(address) (*(const uint32_t *)data_record((address), 4))
#define LAYER_MAP_CELL(address) (*(const uint16_t *)data_record((address), 2))
#define LAYER_MAP_CELL_8(address) (*(const uint8_t *)data_record((address), 1))
#define LAYER_MAP_CELL_32(address) (*(const uint32_t *)data_record((address), 4))
#define MAP_STRIP(address) (*(const uint16_t *)data_record((address), 2))
#define MAP_STRIP_8(address) (*(const uint8_t *)data_record((address), 1))
#define MAP_STRIP_32(address) (*(const uint32_t *)data_record((address), 4))
#define LAYER_BLOCK(address) ((const struct layer_block *)data_record((address), sizeof(struct layer_block)))
#define ROM_PALETTE_COLOUR(address) (*(const uint16_t *)data_record((address), 2))
#define ROM_PALETTE_COLOUR_8(address) (*(const uint8_t *)data_record((address), 1))
#define ROM_PALETTE_COLOUR_32(address) (*(const uint32_t *)data_record((address), 4))
#define DEFAULT_HIGH_SCORE_BYTE(address) (*(const uint8_t *)data_record((address), 1))
#define DEFAULT_HIGH_SCORE_BYTE_16(address) (*(const uint16_t *)data_record((address), 2))
#define DEFAULT_HIGH_SCORE_BYTE_32(address) (*(const uint32_t *)data_record((address), 4))
#define DEMO_INPUT_ENTRY(address) (*(const uint16_t *)data_record((address), 2))
#define DEMO_INPUT_ENTRY_8(address) (*(const uint8_t *)data_record((address), 1))
#define DEMO_INPUT_ENTRY_32(address) (*(const uint32_t *)data_record((address), 4))
#define ANIMATION_FRAME(address) ((const struct animation_frame *)data_record((address), sizeof(struct animation_frame)))
#define ANIMATION_END(address) ((const struct animation_end *)data_record((address), sizeof(struct animation_end)))
#define LISTED_SPRITE(address) ((const struct listed_sprite *)data_record((address), sizeof(struct listed_sprite)))
#define ZOOM_STEP_VALUE(address) (*(const uint16_t *)data_record((address), 2))
#define ZOOM_STEP_VALUE_8(address) (*(const uint8_t *)data_record((address), 1))
#define ZOOM_STEP_VALUE_32(address) (*(const uint32_t *)data_record((address), 4))
#define UNUSED_HANDLER_ADDRESS(address) (*(const uint16_t *)data_record((address), 2))
#define UNUSED_HANDLER_ADDRESS_8(address) (*(const uint8_t *)data_record((address), 1))
#define UNUSED_HANDLER_ADDRESS_32(address) (*(const uint32_t *)data_record((address), 4))

/* the program ROM's tables of records, by name: name[i].field */
extern const void *bonus_1_players_data;
#define bonus_1_players ((const struct bonus_player *)(bonus_1_players_data))
extern const void *bonus_placement_records_data;
#define bonus_placement_records ((const struct placement *)(bonus_placement_records_data))
extern const void *bonus_2_level_object_offsets_data;
#define bonus_2_level_object_offsets ((const struct xz_offset *)(bonus_2_level_object_offsets_data))
extern const void *wrestler_hit_boxes_data;
#define wrestler_hit_boxes ((const struct hit_box *)(wrestler_hit_boxes_data))
extern const void *place_suffixes_data;
#define place_suffixes ((const struct place_suffix *)(place_suffixes_data))
extern const void *name_entry_players_data;
#define name_entry_players ((const struct name_entry_player *)(name_entry_players_data))
extern const void *name_entry_columns_data;
#define name_entry_columns ((const struct name_entry_column *)(name_entry_columns_data))
extern const void *ending_placements_data;
#define ending_placements ((const struct placement *)(ending_placements_data))
extern const void *stage_7_boss_hit_boxes_data;
#define stage_7_boss_hit_boxes ((const struct hit_box *)(stage_7_boss_hit_boxes_data))
extern const void *stage_7_boss_helper_starts_data;
#define stage_7_boss_helper_starts ((const struct helper_start *)(stage_7_boss_helper_starts_data))
extern const void *scene_placements_data;
#define scene_placements ((const struct placement *)(scene_placements_data))
extern const void *unused_player_kind_list_data;
#define unused_player_kind_list ((const struct player_kind *)(unused_player_kind_list_data))
extern const void *stage_end_exit_speeds_data;
#define stage_end_exit_speeds ((const struct exit_speed *)(stage_end_exit_speeds_data))
extern const void *stage_slots_data;
#define stage_slots ((const struct stage_slot *)(stage_slots_data))
extern const void *screen_shake_steps_data;
#define screen_shake_steps ((const struct shake_step *)(screen_shake_steps_data))
extern const void *layer_scrolls_data;
#define layer_scrolls ((const struct layer_scroll *)(layer_scrolls_data))
extern const void *stage_3_part_2_layer_offsets_data;
#define stage_3_part_2_layer_offsets ((const struct layer_offset_step *)(stage_3_part_2_layer_offsets_data))
extern const void *krusty_balloon_hit_boxes_data;
#define krusty_balloon_hit_boxes ((const struct hit_box *)(krusty_balloon_hit_boxes_data))
extern const void *stage_title_placements_data;
#define stage_title_placements ((const struct placement *)(stage_title_placements_data))
extern const void *goon_jump_table_spare_slots_data;
#define goon_jump_table_spare_slots ((const struct vector *)(goon_jump_table_spare_slots_data))
extern const void *goon_jump_table_spare_slot_data;
#define goon_jump_table_spare_slot ((const struct vector *)(goon_jump_table_spare_slot_data))
extern const void *goon_actions_jump_table_spare_slot_data;
#define goon_actions_jump_table_spare_slot ((const struct vector *)(goon_actions_jump_table_spare_slot_data))
extern const void *goon_descent_starts_data;
#define goon_descent_starts ((const struct descent_start *)(goon_descent_starts_data))
extern const void *waiting_hat_goon_starts_data;
#define waiting_hat_goon_starts ((const struct waiting_hat_goon_start *)(waiting_hat_goon_starts_data))
extern const void *goon_walk_in_starts_data;
#define goon_walk_in_starts ((const struct goon_walk_in_start *)(goon_walk_in_starts_data))
extern const void *delayed_goon_starts_data;
#define delayed_goon_starts ((const struct delayed_start *)(delayed_goon_starts_data))
extern const void *goon_entrances_data;
#define goon_entrances ((const struct goon_entrance *)(goon_entrances_data))
extern const void *goon_side_entries_data;
#define goon_side_entries ((const struct goon_side_entry *)(goon_side_entries_data))
extern const void *goon_run_in_starts_data;
#define goon_run_in_starts ((const struct goon_run_in_start *)(goon_run_in_starts_data))
extern const void *hat_goon_jump_in_starts_data;
#define hat_goon_jump_in_starts ((const struct hat_goon_jump_in_start *)(hat_goon_jump_in_starts_data))
extern const void *fat_goon_drop_routes_data;
#define fat_goon_drop_routes ((const struct fat_goon_drop_route *)(fat_goon_drop_routes_data))
extern const void *fat_goon_entrances_data;
#define fat_goon_entrances ((const struct goon_entrance *)(fat_goon_entrances_data))
extern const void *delayed_fat_goon_starts_data;
#define delayed_fat_goon_starts ((const struct delayed_start *)(delayed_fat_goon_starts_data))
extern const void *fat_goon_descent_starts_data;
#define fat_goon_descent_starts ((const struct descent_start *)(fat_goon_descent_starts_data))
extern const void *krustyland_doors_data;
#define krustyland_doors ((const struct krustyland_door *)(krustyland_doors_data))
extern const void *props_data;
#define props ((const struct prop *)(props_data))
extern const void *dream_ball_flings_data;
#define dream_ball_flings ((const struct dream_ball_fling *)(dream_ball_flings_data))
extern const void *cemetery_pieces_data;
#define cemetery_pieces ((const struct cemetery_piece *)(cemetery_pieces_data))
extern const void *police_car_arrivals_data;
#define police_car_arrivals ((const struct police_car_arrival *)(police_car_arrivals_data))
extern const void *scenery_jump_table_spare_slots_data;
#define scenery_jump_table_spare_slots ((const struct vector *)(scenery_jump_table_spare_slots_data))
extern const void *scenery_jump_table_spare_slot_data;
#define scenery_jump_table_spare_slot ((const struct vector *)(scenery_jump_table_spare_slot_data))
extern const void *moes_street_scenery_edge_floor_cells_data;
#define moes_street_scenery_edge_floor_cells ((const struct floor_column *)(moes_street_scenery_edge_floor_cells_data))
extern const void *moes_street_scenery_floor_cells_data;
#define moes_street_scenery_floor_cells ((const struct floor_column *)(moes_street_scenery_floor_cells_data))
extern const void *police_car_doors_data;
#define police_car_doors ((const struct police_car_door *)(police_car_doors_data))
extern const void *boulder_drops_data;
#define boulder_drops ((const struct boulder_drop *)(boulder_drops_data))
extern const void *shaking_scenery_kinds_data;
#define shaking_scenery_kinds ((const struct pattern_start *)(shaking_scenery_kinds_data))
extern const void *shaking_scenery_animation_runs_data;
#define shaking_scenery_animation_runs ((const struct shaking_scenery_animation_run *)(shaking_scenery_animation_runs_data))
extern const void *running_animals_data;
#define running_animals ((const struct running_animal *)(running_animals_data))
extern const void *running_animal_timings_data;
#define running_animal_timings ((const struct running_animal_timing *)(running_animal_timings_data))
extern const void *dreamland_obstacle_drops_data;
#define dreamland_obstacle_drops ((const struct obstacle_drop *)(dreamland_obstacle_drops_data))
extern const void *looping_scenery_moves_data;
#define looping_scenery_moves ((const struct looping_scenery_move *)(looping_scenery_moves_data))
extern const void *food_moves_data;
#define food_moves ((const struct food_move *)(food_moves_data))
extern const void *bystanders_data;
#define bystanders ((const struct bystander *)(bystanders_data))
extern const void *bystander_animation_sets_data;
#define bystander_animation_sets ((const struct bystander_animation_set *)(bystander_animation_sets_data))
extern const void *fireman_goon_starts_data;
#define fireman_goon_starts ((const struct fireman_goon_start *)(fireman_goon_starts_data))
extern const void *clown_on_ball_poses_data;
#define clown_on_ball_poses ((const struct clown_pose *)(clown_on_ball_poses_data))
extern const void *bluebird_entries_data;
#define bluebird_entries ((const struct bluebird_entry *)(bluebird_entries_data))
extern const void *bluebird_launches_data;
#define bluebird_launches ((const struct bluebird_launch *)(bluebird_launches_data))
extern const void *random_pose_figures_data;
#define random_pose_figures ((const struct random_pose_figure *)(random_pose_figures_data))
extern const void *wandering_zombie_moves_data;
#define wandering_zombie_moves ((const struct timed_move *)(wandering_zombie_moves_data))
extern const void *zombie_behaviours_data;
#define zombie_behaviours ((const struct behaviour_choice *)(zombie_behaviours_data))
extern const void *ghost_on_rope_drop_starts_data;
#define ghost_on_rope_drop_starts ((const struct drop_start *)(ghost_on_rope_drop_starts_data))
extern const void *rising_zombie_appearances_data;
#define rising_zombie_appearances ((const struct appearance *)(rising_zombie_appearances_data))
extern const void *grabbing_zombie_entrances_data;
#define grabbing_zombie_entrances ((const struct timed_spot *)(grabbing_zombie_entrances_data))
extern const void *gorilla_entrances_data;
#define gorilla_entrances ((const struct gorilla_entrance *)(gorilla_entrances_data))
extern const void *knight_entrances_data;
#define knight_entrances ((const struct knight_entrance *)(knight_entrances_data))
extern const void *knight_entrance_styles_data;
#define knight_entrance_styles ((const struct knight_entrance_style *)(knight_entrance_styles_data))
extern const void *cloud_devil_slow_velocities_data;
#define cloud_devil_slow_velocities ((const struct velocity *)(cloud_devil_slow_velocities_data))
extern const void *cloud_devil_fast_velocities_data;
#define cloud_devil_fast_velocities ((const struct velocity *)(cloud_devil_fast_velocities_data))
extern const void *unused_figure_hit_box_data;
#define unused_figure_hit_box ((const struct hit_box *)(unused_figure_hit_box_data))
extern const void *belly_dancer_poses_data;
#define belly_dancer_poses ((const struct pose *)(belly_dancer_poses_data))
extern const void *stage_7_objects_jump_table_spare_slot_data;
#define stage_7_objects_jump_table_spare_slot ((const struct vector *)(stage_7_objects_jump_table_spare_slot_data))
extern const void *robot_pieces_data;
#define robot_pieces ((const struct robot_piece *)(robot_pieces_data))
extern const void *robot_piece_children_data;
#define robot_piece_children ((const struct child_object *)(robot_piece_children_data))
extern const void *channel_6_scenery_parts_data;
#define channel_6_scenery_parts ((const struct channel_6_scenery_part *)(channel_6_scenery_parts_data))
extern const void *walking_donut_entrances_data;
#define walking_donut_entrances ((const struct timed_step *)(walking_donut_entrances_data))
extern const void *flying_saxophone_velocities_data;
#define flying_saxophone_velocities ((const struct velocity *)(flying_saxophone_velocities_data))
extern const void *dreamland_jump_table_spare_slots_data;
#define dreamland_jump_table_spare_slots ((const struct vector *)(dreamland_jump_table_spare_slots_data))
extern const void *unused_dreamland_spawn_list_data;
#define unused_dreamland_spawn_list ((const struct spawn *)(unused_dreamland_spawn_list_data))
extern const void *dreamland_boss_launches_data;
#define dreamland_boss_launches ((const struct launch *)(dreamland_boss_launches_data))
extern const void *dreamland_boss_chain_links_data;
#define dreamland_boss_chain_links ((const struct chain_link *)(dreamland_boss_chain_links_data))
extern const void *dreamland_boss_lash_paths_data;
#define dreamland_boss_lash_paths ((const struct path_start *)(dreamland_boss_lash_paths_data))
extern const void *door_spawns_data;
#define door_spawns ((const struct door_spawn *)(door_spawns_data))
extern const void *door_glass_openings_data;
#define door_glass_openings ((const struct door_opening *)(door_glass_openings_data))
extern const void *door_shop_openings_data;
#define door_shop_openings ((const struct door_opening *)(door_shop_openings_data))
extern const void *door_street_openings_data;
#define door_street_openings ((const struct door_opening *)(door_street_openings_data))
extern const void *player_combo_moves_data;
#define player_combo_moves ((const struct player_move *)(player_combo_moves_data))
extern const void *team_moves_data;
#define team_moves ((const struct team_move *)(team_moves_data))
extern const void *player_walk_velocities_data;
#define player_walk_velocities ((const struct velocity *)(player_walk_velocities_data))
extern const void *player_attack_boxes_data;
#define player_attack_boxes ((const struct attack_box *)(player_attack_boxes_data))
extern const void *stage_8_boss_state_starts_data;
#define stage_8_boss_state_starts ((const struct state_start *)(stage_8_boss_state_starts_data))
extern const void *burns_robot_boxes_data;
#define burns_robot_boxes ((const struct hit_box *)(burns_robot_boxes_data))
extern const void *burns_robot_part_records_data;
#define burns_robot_part_records ((const struct part *)(burns_robot_part_records_data))
extern const void *football_player_line_pieces_data;
#define football_player_line_pieces ((const struct line_piece *)(football_player_line_pieces_data))
extern const void *bear_part_offsets_data;
#define bear_part_offsets ((const struct part_offset *)(bear_part_offsets_data))
extern const void *bear_part_flights_data;
#define bear_part_flights ((const struct part_flight *)(bear_part_flights_data))
extern const void *marge_cloud_state_starts_data;
#define marge_cloud_state_starts ((const struct state_start *)(marge_cloud_state_starts_data))
extern const void *profile_move_records_data;
#define profile_move_records ((const struct profile_move *)(profile_move_records_data))
extern const void *gauge_players_data;
#define gauge_players ((const struct gauge_player *)(gauge_players_data))
extern const void *gauge_step_tiles_data;
#define gauge_step_tiles ((const struct gauge_step *)(gauge_step_tiles_data))
extern const void *gauge_player_columns_data;
#define gauge_player_columns ((const struct gauge_column *)(gauge_player_columns_data))
extern const void *big_digits_data;
#define big_digits ((const struct big_digit *)(big_digits_data))
#define test_mode_palettes_ADDRESS 0x7B6Cu    /* 05FB6C */
extern const void *test_mode_palettes_data;
#define test_mode_palettes ((const struct test_palette *)(test_mode_palettes_data))
extern const void *test_players_data;
#define test_players ((const struct test_player *)(test_players_data))
extern const void *portrait_areas_data;
#define portrait_areas ((const struct portrait_area *)(portrait_areas_data))
extern const void *vector_to_dead_dispatch_data;
#define vector_to_dead_dispatch ((const struct vector *)(vector_to_dead_dispatch_data))
extern const void *fixed_jump_table_spare_slot_data;
#define fixed_jump_table_spare_slot ((const struct vector *)(fixed_jump_table_spare_slot_data))
extern const void *fixed_jump_table_spare_slot_2_data;
#define fixed_jump_table_spare_slot_2 ((const struct vector *)(fixed_jump_table_spare_slot_2_data))
extern const void *fixed_jump_table_spare_slot_3_data;
#define fixed_jump_table_spare_slot_3 ((const struct vector *)(fixed_jump_table_spare_slot_3_data))
extern const void *score_additions_data;
#define score_additions ((const struct score_addition *)(score_additions_data))
extern const void *shadow_sprites_data;
#define shadow_sprites ((const struct shadow_sprite *)(shadow_sprites_data))
extern const void *animation_sets_data;
#define animation_sets ((const struct animation_set *)(animation_sets_data))
extern const void *animation_sets_high_data;
#define animation_sets_high ((const struct animation_set *)(animation_sets_high_data))
extern const void *scene_routines_data;
#define scene_routines ((const struct scene_routine *)(scene_routines_data))
extern const void *player_variable_records_data;
#define player_variable_records ((const struct player *)(player_variable_records_data))
extern const void *fade_ranges_data;
#define fade_ranges ((const struct fade_range *)(fade_ranges_data))
extern const void *palette_clears_data;
#define palette_clears ((const struct palette_clear *)(palette_clears_data))
extern const void *layers_data;
#define layers ((const struct layer_map *)(layers_data))
extern const void *goon_hit_box_data;
#define goon_hit_box ((const struct hit_box *)(goon_hit_box_data))
extern const void *goon_behaviour_data;
#define goon_behaviour ((const struct enemy_behaviour *)(goon_behaviour_data))
extern const void *goon_setup_data;
#define goon_setup ((const struct object_setup *)(goon_setup_data))
#define OBJECT_ADDRESS(n) (0x4A40 + (n) * 0x60)    /* the 33 of them, from 0 */

/* the program's data the game loads by name: records, one or from it on */
extern const void *bonus_result_text_data;
#define bonus_result_text ((const uint8_t *)bonus_result_text_data)
extern const void *bonus_result_player_text_data;
#define bonus_result_player_text ((const uint8_t *)bonus_result_player_text_data)
extern const void *bonus_result_absent_text_data;
#define bonus_result_absent_text ((const uint8_t *)bonus_result_absent_text_data)
extern const void *bonus_result_box_tiles_data;
#define bonus_result_box_tiles ((const uint8_t *)bonus_result_box_tiles_data)
extern const void *wrestler_animations_data;
#define wrestler_animations ((const struct story_kind_operands *)wrestler_animations_data)
extern const void *stage_7_boss_animations_data;
#define stage_7_boss_animations ((const struct story_kind_operands *)stage_7_boss_animations_data)
extern const void *stage_7_boss_order_throw_child_data;
#define stage_7_boss_order_throw_child ((const struct child_object *)stage_7_boss_order_throw_child_data)
extern const void *stage_5_scroll_parts_data;
#define stage_5_scroll_parts ((const uint16_t *)stage_5_scroll_parts_data)
extern const void *krusty_balloon_knocked_up_actions_data;
#define krusty_balloon_knocked_up_actions ((const uint8_t *)krusty_balloon_knocked_up_actions_data)
extern const void *krusty_balloon_volley_actions_data;
#define krusty_balloon_volley_actions ((const uint8_t *)krusty_balloon_volley_actions_data)
extern const void *krusty_balloon_animations_data;
#define krusty_balloon_animations ((const struct story_kind_operands *)krusty_balloon_animations_data)
extern const void *stage_1_title_text_data;
#define stage_1_title_text ((const uint8_t *)stage_1_title_text_data)
extern const void *stage_2_title_text_data;
#define stage_2_title_text ((const uint8_t *)stage_2_title_text_data)
extern const void *stage_3_title_text_data;
#define stage_3_title_text ((const uint8_t *)stage_3_title_text_data)
extern const void *stage_4_title_text_data;
#define stage_4_title_text ((const uint8_t *)stage_4_title_text_data)
extern const void *stage_5_title_text_data;
#define stage_5_title_text ((const uint8_t *)stage_5_title_text_data)
extern const void *stage_6_title_text_data;
#define stage_6_title_text ((const uint8_t *)stage_6_title_text_data)
extern const void *stage_7_title_text_data;
#define stage_7_title_text ((const uint8_t *)stage_7_title_text_data)
extern const void *stage_8_title_text_data;
#define stage_8_title_text ((const uint8_t *)stage_8_title_text_data)
extern const void *story_1_marge_start_data;
#define story_1_marge_start ((const struct story_object_start *)story_1_marge_start_data)
extern const void *story_1_homer_start_data;
#define story_1_homer_start ((const struct story_object_start *)story_1_homer_start_data)
extern const void *story_1_bart_start_data;
#define story_1_bart_start ((const struct story_object_start *)story_1_bart_start_data)
extern const void *story_1_lisa_start_data;
#define story_1_lisa_start ((const struct story_object_start *)story_1_lisa_start_data)
extern const void *story_1_text_start_data;
#define story_1_text_start ((const struct story_object_start *)story_1_text_start_data)
extern const void *story_1_smithers_start_data;
#define story_1_smithers_start ((const struct story_object_start *)story_1_smithers_start_data)
extern const void *story_1_first_goon_start_data;
#define story_1_first_goon_start ((const struct story_object_start *)story_1_first_goon_start_data)
extern const void *story_1_second_goon_start_data;
#define story_1_second_goon_start ((const struct story_object_start *)story_1_second_goon_start_data)
extern const void *story_1_street_object_start_1_data;
#define story_1_street_object_start_1 ((const struct story_object_start *)story_1_street_object_start_1_data)
extern const void *story_1_street_object_start_2_data;
#define story_1_street_object_start_2 ((const struct story_object_start *)story_1_street_object_start_2_data)
extern const void *story_1_street_text_start_data;
#define story_1_street_text_start ((const struct story_object_start *)story_1_street_text_start_data)
extern const void *story_1_redraw_text_start_data;
#define story_1_redraw_text_start ((const struct story_object_start *)story_1_redraw_text_start_data)
extern const void *story_1_pan_text_start_data;
#define story_1_pan_text_start ((const struct story_object_start *)story_1_pan_text_start_data)
extern const void *story_1_last_view_text_start_data;
#define story_1_last_view_text_start ((const struct story_object_start *)story_1_last_view_text_start_data)
extern const void *story_1_smithers_drop_start_data;
#define story_1_smithers_drop_start ((const struct story_object_start *)story_1_smithers_drop_start_data)
extern const void *goon_close_grabber_set_up_enemy_behaviour_data;
#define goon_close_grabber_set_up_enemy_behaviour ((const uint8_t *)goon_close_grabber_set_up_enemy_behaviour_data)
extern const void *goon_striker_set_up_enemy_behaviour_data;
#define goon_striker_set_up_enemy_behaviour ((const uint8_t *)goon_striker_set_up_enemy_behaviour_data)
extern const void *goon_keeps_away_set_up_enemy_behaviour_data;
#define goon_keeps_away_set_up_enemy_behaviour ((const uint8_t *)goon_keeps_away_set_up_enemy_behaviour_data)
extern const void *hat_goon_brawler_set_up_enemy_behaviour_data;
#define hat_goon_brawler_set_up_enemy_behaviour ((const uint8_t *)hat_goon_brawler_set_up_enemy_behaviour_data)
extern const void *goon_base_object_setup_data;
#define goon_base_object_setup ((const struct object_setup *)goon_base_object_setup_data)
extern const void *goon_entrance_body_box_data;
#define goon_entrance_body_box ((const struct hit_box *)goon_entrance_body_box_data)
extern const void *hat_goon_entrance_box_data;
#define hat_goon_entrance_box ((const struct hit_box *)hat_goon_entrance_box_data)
extern const void *shovel_goon_rush_in_swing_box_data;
#define shovel_goon_rush_in_swing_box ((const struct hit_box *)shovel_goon_rush_in_swing_box_data)
extern const void *goon_balloon_setup_data;
#define goon_balloon_setup ((const struct object_setup *)goon_balloon_setup_data)
extern const void *goon_descent_child_data;
#define goon_descent_child ((const struct child_object *)goon_descent_child_data)
extern const void *goon_walk_in_setup_data;
#define goon_walk_in_setup ((const struct object_setup *)goon_walk_in_setup_data)
extern const void *goon_strike_hit_box_data;
#define goon_strike_hit_box ((const struct hit_box *)goon_strike_hit_box_data)
extern const void *goon_action_body_box_data;
#define goon_action_body_box ((const struct hit_box *)goon_action_body_box_data)
extern const void *goon_quick_strike_hit_box_data;
#define goon_quick_strike_hit_box ((const struct hit_box *)goon_quick_strike_hit_box_data)
extern const void *goon_quick_strike_2_hit_box_data;
#define goon_quick_strike_2_hit_box ((const struct hit_box *)goon_quick_strike_2_hit_box_data)
extern const void *goon_jump_attack_fall_box_data;
#define goon_jump_attack_fall_box ((const struct hit_box *)goon_jump_attack_fall_box_data)
extern const void *goon_dash_strike_hit_box_data;
#define goon_dash_strike_hit_box ((const struct hit_box *)goon_dash_strike_hit_box_data)
extern const void *goon_approach_strike_hit_box_data;
#define goon_approach_strike_hit_box ((const struct hit_box *)goon_approach_strike_hit_box_data)
extern const void *bomb_goon_set_up_enemy_behaviour_data;
#define bomb_goon_set_up_enemy_behaviour ((const uint8_t *)bomb_goon_set_up_enemy_behaviour_data)
extern const void *hat_goon_set_up_enemy_behaviour_data;
#define hat_goon_set_up_enemy_behaviour ((const uint8_t *)hat_goon_set_up_enemy_behaviour_data)
extern const void *umbrella_goon_set_up_enemy_behaviour_data;
#define umbrella_goon_set_up_enemy_behaviour ((const uint8_t *)umbrella_goon_set_up_enemy_behaviour_data)
extern const void *shovel_goon_set_up_enemy_behaviour_data;
#define shovel_goon_set_up_enemy_behaviour ((const uint8_t *)shovel_goon_set_up_enemy_behaviour_data)
extern const void *bomb_goon_setup_data;
#define bomb_goon_setup ((const struct object_setup *)bomb_goon_setup_data)
extern const void *hat_goon_setup_data;
#define hat_goon_setup ((const struct object_setup *)hat_goon_setup_data)
extern const void *umbrella_goon_setup_data;
#define umbrella_goon_setup ((const struct object_setup *)umbrella_goon_setup_data)
extern const void *shovel_goon_setup_data;
#define shovel_goon_setup ((const struct object_setup *)shovel_goon_setup_data)
extern const void *armed_goon_body_box_data;
#define armed_goon_body_box ((const struct hit_box *)armed_goon_body_box_data)
extern const void *shovel_goon_close_hit_box_data;
#define shovel_goon_close_hit_box ((const struct hit_box *)shovel_goon_close_hit_box_data)
extern const void *shovel_goon_hit_box_data;
#define shovel_goon_hit_box ((const struct hit_box *)shovel_goon_hit_box_data)
extern const void *shovel_goon_far_hit_box_data;
#define shovel_goon_far_hit_box ((const struct hit_box *)shovel_goon_far_hit_box_data)
extern const void *goon_strike_and_run_hit_box_data;
#define goon_strike_and_run_hit_box ((const struct hit_box *)goon_strike_and_run_hit_box_data)
extern const void *umbrella_goon_hit_box_data;
#define umbrella_goon_hit_box ((const struct hit_box *)umbrella_goon_hit_box_data)
extern const void *umbrella_goon_charge_hit_box_data;
#define umbrella_goon_charge_hit_box ((const struct hit_box *)umbrella_goon_charge_hit_box_data)
extern const void *umbrella_goon_quick_hit_box_data;
#define umbrella_goon_quick_hit_box ((const struct hit_box *)umbrella_goon_quick_hit_box_data)
extern const void *umbrella_goon_long_hit_box_data;
#define umbrella_goon_long_hit_box ((const struct hit_box *)umbrella_goon_long_hit_box_data)
extern const void *bomb_goon_throw_release_child_data;
#define bomb_goon_throw_release_child ((const struct child_object *)bomb_goon_throw_release_child_data)
extern const void *hat_goon_throw_release_child_data;
#define hat_goon_throw_release_child ((const struct child_object *)hat_goon_throw_release_child_data)
extern const void *goon_bomb_fly_box_data;
#define goon_bomb_fly_box ((const struct hit_box *)goon_bomb_fly_box_data)
extern const void *goon_bomb_setup_data;
#define goon_bomb_setup ((const struct object_setup *)goon_bomb_setup_data)
extern const void *goon_bomb_run_in_throw_child_data;
#define goon_bomb_run_in_throw_child ((const struct child_object *)goon_bomb_run_in_throw_child_data)
extern const void *goon_from_below_body_box_data;
#define goon_from_below_body_box ((const struct hit_box *)goon_from_below_body_box_data)
extern const void *goon_from_below_entrance_box_data;
#define goon_from_below_entrance_box ((const struct hit_box *)goon_from_below_entrance_box_data)
extern const void *fat_goon_behaviour_data;
#define fat_goon_behaviour ((const uint8_t *)fat_goon_behaviour_data)
extern const void *fat_goon_object_setup_data;
#define fat_goon_object_setup ((const struct object_setup *)fat_goon_object_setup_data)
extern const void *fat_goon_grabber_setup_enemy_behaviour_data;
#define fat_goon_grabber_setup_enemy_behaviour ((const uint8_t *)fat_goon_grabber_setup_enemy_behaviour_data)
extern const void *fat_goon_puncher_setup_enemy_behaviour_data;
#define fat_goon_puncher_setup_enemy_behaviour ((const uint8_t *)fat_goon_puncher_setup_enemy_behaviour_data)
extern const void *fat_goon_jumper_setup_enemy_behaviour_data;
#define fat_goon_jumper_setup_enemy_behaviour ((const uint8_t *)fat_goon_jumper_setup_enemy_behaviour_data)
extern const void *mallet_goon_setup_enemy_behaviour_data;
#define mallet_goon_setup_enemy_behaviour ((const uint8_t *)mallet_goon_setup_enemy_behaviour_data)
extern const void *fat_goon_base_object_setup_data;
#define fat_goon_base_object_setup ((const struct object_setup *)fat_goon_base_object_setup_data)
extern const void *fat_goon_thrower_pick_up_child_data;
#define fat_goon_thrower_pick_up_child ((const struct child_object *)fat_goon_thrower_pick_up_child_data)
extern const void *fat_goon_descent_child_data;
#define fat_goon_descent_child ((const struct child_object *)fat_goon_descent_child_data)
extern const void *descent_balloon_setup_data;
#define descent_balloon_setup ((const struct object_setup *)descent_balloon_setup_data)
extern const void *fat_goon_body_box_data;
#define fat_goon_body_box ((const struct hit_box *)fat_goon_body_box_data)
extern const void *fat_goon_bump_move_box_data;
#define fat_goon_bump_move_box ((const struct hit_box *)fat_goon_bump_move_box_data)
extern const void *fat_goon_walk_up_hit_box_data;
#define fat_goon_walk_up_hit_box ((const struct hit_box *)fat_goon_walk_up_hit_box_data)
extern const void *fat_goon_body_slam_fall_box_data;
#define fat_goon_body_slam_fall_box ((const struct hit_box *)fat_goon_body_slam_fall_box_data)
extern const void *fat_goon_strike_hit_box_data;
#define fat_goon_strike_hit_box ((const struct hit_box *)fat_goon_strike_hit_box_data)
extern const void *fat_goon_reach_strike_hit_box_data;
#define fat_goon_reach_strike_hit_box ((const struct hit_box *)fat_goon_reach_strike_hit_box_data)
extern const void *fat_goon_heavy_strike_hit_box_data;
#define fat_goon_heavy_strike_hit_box ((const struct hit_box *)fat_goon_heavy_strike_hit_box_data)
extern const void *cleared_wave_child_1_data;
#define cleared_wave_child_1 ((const struct child_object *)cleared_wave_child_1_data)
extern const void *cleared_wave_child_2_data;
#define cleared_wave_child_2 ((const struct child_object *)cleared_wave_child_2_data)
extern const void *cleared_wave_child_3_data;
#define cleared_wave_child_3 ((const struct child_object *)cleared_wave_child_3_data)
extern const void *cleared_wave_child_4_data;
#define cleared_wave_child_4 ((const struct child_object *)cleared_wave_child_4_data)
extern const void *moe_spawner_setup_data;
#define moe_spawner_setup ((const struct object_setup *)moe_spawner_setup_data)
extern const void *moe_spawner_object_child_data;
#define moe_spawner_object_child ((const struct child_object *)moe_spawner_object_child_data)
extern const void *burger_eater_setup_data;
#define burger_eater_setup ((const struct object_setup *)burger_eater_setup_data)
extern const void *burger_eater_drop_food_child_data;
#define burger_eater_drop_food_child ((const struct child_object *)burger_eater_drop_food_child_data)
extern const void *drink_vendor_setup_data;
#define drink_vendor_setup ((const struct object_setup *)drink_vendor_setup_data)
extern const void *drink_vendor_let_out_child_data;
#define drink_vendor_let_out_child ((const struct child_object *)drink_vendor_let_out_child_data)
extern const void *krustyland_door_setup_data;
#define krustyland_door_setup ((const struct object_setup *)krustyland_door_setup_data)
extern const void *caged_gorilla_leaper_child_data;
#define caged_gorilla_leaper_child ((const struct child_object *)caged_gorilla_leaper_child_data)
extern const void *caged_gorilla_leaper_setup_data;
#define caged_gorilla_leaper_setup ((const struct object_setup *)caged_gorilla_leaper_setup_data)
extern const void *prop_setup_data;
#define prop_setup ((const struct object_setup *)prop_setup_data)
extern const void *poster_setup_data;
#define poster_setup ((const struct object_setup *)poster_setup_data)
extern const void *poster_pair_setup_data;
#define poster_pair_setup ((const struct object_setup *)poster_pair_setup_data)
extern const void *poster_pair_child_data;
#define poster_pair_child ((const struct child_object *)poster_pair_child_data)
extern const void *bleeding_gums_murphy_setup_data;
#define bleeding_gums_murphy_setup ((const struct object_setup *)bleeding_gums_murphy_setup_data)
extern const void *dream_ball_fling_setup_data;
#define dream_ball_fling_setup ((const struct object_setup *)dream_ball_fling_setup_data)
extern const void *cemetery_piece_setup_data;
#define cemetery_piece_setup ((const struct object_setup *)cemetery_piece_setup_data)
extern const void *floor_blocker_setup_data;
#define floor_blocker_setup ((const struct object_setup *)floor_blocker_setup_data)
extern const void *floor_blocker_shape_1_data;
#define floor_blocker_shape_1 ((const uint8_t *)floor_blocker_shape_1_data)
extern const void *floor_blocker_shape_2_data;
#define floor_blocker_shape_2 ((const uint8_t *)floor_blocker_shape_2_data)
extern const void *floor_blocker_shape_3_data;
#define floor_blocker_shape_3 ((const uint8_t *)floor_blocker_shape_3_data)
extern const void *goon_hat_throw_setup_data;
#define goon_hat_throw_setup ((const struct object_setup *)goon_hat_throw_setup_data)
extern const void *police_car_setup_data;
#define police_car_setup ((const struct object_setup *)police_car_setup_data)
extern const void *obstacle_settle_box_data;
#define obstacle_settle_box ((const struct hit_box *)obstacle_settle_box_data)
extern const void *obstacle_knocked_box_data;
#define obstacle_knocked_box ((const struct hit_box *)obstacle_knocked_box_data)
extern const void *carried_obstacle_fly_box_data;
#define carried_obstacle_fly_box ((const struct hit_box *)carried_obstacle_fly_box_data)
extern const void *throwable_throw_box_data;
#define throwable_throw_box ((const struct hit_box *)throwable_throw_box_data)
extern const void *throwable_rebound_box_data;
#define throwable_rebound_box ((const struct hit_box *)throwable_rebound_box_data)
extern const void *timed_throwable_throw_box_data;
#define timed_throwable_throw_box ((const struct hit_box *)timed_throwable_throw_box_data)
extern const void *obstacle_smash_box_data;
#define obstacle_smash_box ((const struct hit_box *)obstacle_smash_box_data)
extern const void *platform_scenery_launch_box_data;
#define platform_scenery_launch_box ((const struct hit_box *)platform_scenery_launch_box_data)
extern const void *running_animal_thrown_box_data;
#define running_animal_thrown_box ((const struct hit_box *)running_animal_thrown_box_data)
extern const void *bouncing_throwable_throw_box_data;
#define bouncing_throwable_throw_box ((const struct hit_box *)bouncing_throwable_throw_box_data)
extern const void *cemetery_obstacle_break_child_data;
#define cemetery_obstacle_break_child ((const struct child_object *)cemetery_obstacle_break_child_data)
extern const void *cemetery_obstacle_setup_data;
#define cemetery_obstacle_setup ((const struct object_setup *)cemetery_obstacle_setup_data)
extern const void *moes_street_scenery_riser_setup_data;
#define moes_street_scenery_riser_setup ((const struct object_setup *)moes_street_scenery_riser_setup_data)
extern const void *moes_street_scenery_dropper_setup_data;
#define moes_street_scenery_dropper_setup ((const struct object_setup *)moes_street_scenery_dropper_setup_data)
extern const void *police_car_door_setup_data;
#define police_car_door_setup ((const struct object_setup *)police_car_door_setup_data)
extern const void *carried_obstacle_setup_data;
#define carried_obstacle_setup ((const struct object_setup *)carried_obstacle_setup_data)
extern const void *throwable_setup_data;
#define throwable_setup ((const struct object_setup *)throwable_setup_data)
extern const void *platform_scenery_setup_data;
#define platform_scenery_setup ((const struct object_setup *)platform_scenery_setup_data)
extern const void *platform_scenery_shape_1_data;
#define platform_scenery_shape_1 ((const uint8_t *)platform_scenery_shape_1_data)
extern const void *platform_scenery_shape_2_data;
#define platform_scenery_shape_2 ((const uint8_t *)platform_scenery_shape_2_data)
extern const void *platform_scenery_shape_3_data;
#define platform_scenery_shape_3 ((const uint8_t *)platform_scenery_shape_3_data)
extern const void *platform_scenery_shape_4_data;
#define platform_scenery_shape_4 ((const uint8_t *)platform_scenery_shape_4_data)
extern const void *platform_scenery_shape_5_data;
#define platform_scenery_shape_5 ((const uint8_t *)platform_scenery_shape_5_data)
extern const void *platform_scenery_crash_debris_1_data;
#define platform_scenery_crash_debris_1 ((const struct child_object *)platform_scenery_crash_debris_1_data)
extern const void *platform_scenery_crash_debris_2_data;
#define platform_scenery_crash_debris_2 ((const struct child_object *)platform_scenery_crash_debris_2_data)
extern const void *scenery_debris_setup_data;
#define scenery_debris_setup ((const struct object_setup *)scenery_debris_setup_data)
extern const void *charging_scenery_shape_1_data;
#define charging_scenery_shape_1 ((const uint8_t *)charging_scenery_shape_1_data)
extern const void *charging_scenery_shape_2_data;
#define charging_scenery_shape_2 ((const uint8_t *)charging_scenery_shape_2_data)
extern const void *charging_scenery_shape_3_data;
#define charging_scenery_shape_3 ((const uint8_t *)charging_scenery_shape_3_data)
extern const void *plain_floor_shape_data;
#define plain_floor_shape ((const uint8_t *)plain_floor_shape_data)
extern const void *charging_scenery_setup_data;
#define charging_scenery_setup ((const struct object_setup *)charging_scenery_setup_data)
extern const void *charging_scenery_goon_left_data;
#define charging_scenery_goon_left ((const struct child_object *)charging_scenery_goon_left_data)
extern const void *charging_scenery_goon_right_data;
#define charging_scenery_goon_right ((const struct child_object *)charging_scenery_goon_right_data)
extern const void *heavy_obstacle_setup_data;
#define heavy_obstacle_setup ((const struct object_setup *)heavy_obstacle_setup_data)
extern const void *solid_scenery_setup_data;
#define solid_scenery_setup ((const struct object_setup *)solid_scenery_setup_data)
extern const void *boulder_setup_data;
#define boulder_setup ((const struct object_setup *)boulder_setup_data)
extern const void *gorge_rock_setup_data;
#define gorge_rock_setup ((const struct object_setup *)gorge_rock_setup_data)
extern const void *shaken_bit_setup_data;
#define shaken_bit_setup ((const struct object_setup *)shaken_bit_setup_data)
extern const void *shaken_object_setup_data;
#define shaken_object_setup ((const struct object_setup *)shaken_object_setup_data)
extern const void *shaken_object_land_child_data;
#define shaken_object_land_child ((const struct child_object *)shaken_object_land_child_data)
extern const void *shaking_scenery_child_1_data;
#define shaking_scenery_child_1 ((const struct child_object *)shaking_scenery_child_1_data)
extern const void *shaking_scenery_child_2_data;
#define shaking_scenery_child_2 ((const struct child_object *)shaking_scenery_child_2_data)
extern const void *shaking_scenery_child_3_data;
#define shaking_scenery_child_3 ((const struct child_object *)shaking_scenery_child_3_data)
extern const void *shaking_scenery_child_4_data;
#define shaking_scenery_child_4 ((const struct child_object *)shaking_scenery_child_4_data)
extern const void *shaking_scenery_setup_data;
#define shaking_scenery_setup ((const struct object_setup *)shaking_scenery_setup_data)
extern const void *shaking_scenery_bit_1_data;
#define shaking_scenery_bit_1 ((const struct child_object *)shaking_scenery_bit_1_data)
extern const void *shaking_scenery_bit_2_data;
#define shaking_scenery_bit_2 ((const struct child_object *)shaking_scenery_bit_2_data)
extern const void *shaking_scenery_drop_food_child_data;
#define shaking_scenery_drop_food_child ((const struct child_object *)shaking_scenery_drop_food_child_data)
extern const void *running_animal_setup_data;
#define running_animal_setup ((const struct object_setup *)running_animal_setup_data)
extern const void *bouncing_throwable_setup_data;
#define bouncing_throwable_setup ((const struct object_setup *)bouncing_throwable_setup_data)
extern const void *dreamland_obstacle_setup_data;
#define dreamland_obstacle_setup ((const struct object_setup *)dreamland_obstacle_setup_data)
extern const void *bird_item_setup_data;
#define bird_item_setup ((const struct object_setup *)bird_item_setup_data)
extern const void *woman_in_apron_body_box_data;
#define woman_in_apron_body_box ((const struct hit_box *)woman_in_apron_body_box_data)
extern const void *woman_in_apron_device_strike_box_data;
#define woman_in_apron_device_strike_box ((const struct hit_box *)woman_in_apron_device_strike_box_data)
extern const void *rising_scenery_setup_data;
#define rising_scenery_setup ((const struct object_setup *)rising_scenery_setup_data)
extern const void *woman_in_apron_device_setup_data;
#define woman_in_apron_device_setup ((const struct object_setup *)woman_in_apron_device_setup_data)
extern const void *woman_in_apron_child_data;
#define woman_in_apron_child ((const struct child_object *)woman_in_apron_child_data)
extern const void *woman_in_apron_setup_data;
#define woman_in_apron_setup ((const struct object_setup *)woman_in_apron_setup_data)
extern const void *rabbit_setup_data;
#define rabbit_setup ((const struct object_setup *)rabbit_setup_data)
extern const void *looping_scenery_setup_data;
#define looping_scenery_setup ((const struct object_setup *)looping_scenery_setup_data)
extern const void *unused_walking_donut_setup_data;
#define unused_walking_donut_setup ((const struct object_setup *)unused_walking_donut_setup_data)
extern const void *unused_obstacle_setup_data;
#define unused_obstacle_setup ((const struct object_setup *)unused_obstacle_setup_data)
extern const void *food_jump_out_setup_data;
#define food_jump_out_setup ((const struct object_setup *)food_jump_out_setup_data)
extern const void *food_setup_data;
#define food_setup ((const struct object_setup *)food_setup_data)
extern const void *girl_with_food_setup_data;
#define girl_with_food_setup ((const struct object_setup *)girl_with_food_setup_data)
extern const void *sideshow_bob_setup_data;
#define sideshow_bob_setup ((const struct object_setup *)sideshow_bob_setup_data)
extern const void *sideshow_bob_drop_food_child_data;
#define sideshow_bob_drop_food_child ((const struct child_object *)sideshow_bob_drop_food_child_data)
extern const void *carried_item_setup_data;
#define carried_item_setup ((const struct object_setup *)carried_item_setup_data)
extern const void *bystander_setup_data;
#define bystander_setup ((const struct object_setup *)bystander_setup_data)
extern const void *fireman_goon_setup_enemy_behaviour_data;
#define fireman_goon_setup_enemy_behaviour ((const uint8_t *)fireman_goon_setup_enemy_behaviour_data)
extern const void *fireman_goon_object_setup_data;
#define fireman_goon_object_setup ((const struct object_setup *)fireman_goon_object_setup_data)
extern const void *fireman_goon_put_in_missile_child_data;
#define fireman_goon_put_in_missile_child ((const struct child_object *)fireman_goon_put_in_missile_child_data)
extern const void *fireman_goon_missile_setup_data;
#define fireman_goon_missile_setup ((const struct object_setup *)fireman_goon_missile_setup_data)
extern const void *kent_brockman_setup_data;
#define kent_brockman_setup ((const struct object_setup *)kent_brockman_setup_data)
extern const void *one_eared_rabbit_body_box_data;
#define one_eared_rabbit_body_box ((const struct hit_box *)one_eared_rabbit_body_box_data)
extern const void *one_eared_rabbit_strike_hit_box_data;
#define one_eared_rabbit_strike_hit_box ((const struct hit_box *)one_eared_rabbit_strike_hit_box_data)
extern const void *clown_on_ball_body_box_data;
#define clown_on_ball_body_box ((const struct hit_box *)clown_on_ball_body_box_data)
extern const void *clown_on_ball_strike_box_data;
#define clown_on_ball_strike_box ((const struct hit_box *)clown_on_ball_strike_box_data)
extern const void *teacup_goon_body_box_data;
#define teacup_goon_body_box ((const struct hit_box *)teacup_goon_body_box_data)
extern const void *teacup_goon_leap_off_box_data;
#define teacup_goon_leap_off_box ((const struct hit_box *)teacup_goon_leap_off_box_data)
extern const void *one_eared_rabbit_behaviour_data;
#define one_eared_rabbit_behaviour ((const uint8_t *)one_eared_rabbit_behaviour_data)
extern const void *clown_on_ball_start_enemy_behaviour_data;
#define clown_on_ball_start_enemy_behaviour ((const uint8_t *)clown_on_ball_start_enemy_behaviour_data)
extern const void *teacup_goon_ride_put_in_arms_child_data;
#define teacup_goon_ride_put_in_arms_child ((const struct child_object *)teacup_goon_ride_put_in_arms_child_data)
extern const void *teacup_goon_ride_end_child_data;
#define teacup_goon_ride_end_child ((const struct child_object *)teacup_goon_ride_end_child_data)
extern const void *teacup_goon_ride_setup_data;
#define teacup_goon_ride_setup ((const struct object_setup *)teacup_goon_ride_setup_data)
extern const void *teacup_goon_ride_arm_put_in_riders_child_data;
#define teacup_goon_ride_arm_put_in_riders_child ((const struct child_object *)teacup_goon_ride_arm_put_in_riders_child_data)
extern const void *teacup_goon_piece_setup_data;
#define teacup_goon_piece_setup ((const struct object_setup *)teacup_goon_piece_setup_data)
extern const void *teacup_goon_beaten_child_data;
#define teacup_goon_beaten_child ((const struct child_object *)teacup_goon_beaten_child_data)
extern const void *teacup_goon_setup_data;
#define teacup_goon_setup ((const struct object_setup *)teacup_goon_setup_data)
extern const void *one_eared_rabbit_setup_data;
#define one_eared_rabbit_setup ((const struct object_setup *)one_eared_rabbit_setup_data)
extern const void *clown_ball_setup_data;
#define clown_ball_setup ((const struct object_setup *)clown_ball_setup_data)
extern const void *clown_on_ball_setup_data;
#define clown_on_ball_setup ((const struct object_setup *)clown_on_ball_setup_data)
extern const void *caged_gorilla_body_box_data;
#define caged_gorilla_body_box ((const struct hit_box *)caged_gorilla_body_box_data)
extern const void *caged_gorilla_hit_box_data;
#define caged_gorilla_hit_box ((const struct hit_box *)caged_gorilla_hit_box_data)
extern const void *krustyland_bear_setup_data;
#define krustyland_bear_setup ((const struct object_setup *)krustyland_bear_setup_data)
extern const void *caged_gorilla_setup_data;
#define caged_gorilla_setup ((const struct object_setup *)caged_gorilla_setup_data)
extern const void *buzzing_chaser_setup_data;
#define buzzing_chaser_setup ((const struct object_setup *)buzzing_chaser_setup_data)
extern const void *bluebird_setup_data;
#define bluebird_setup ((const struct object_setup *)bluebird_setup_data)
extern const void *random_pose_figure_setup_data;
#define random_pose_figure_setup ((const struct object_setup *)random_pose_figure_setup_data)
extern const void *unused_homer_object_setup_data;
#define unused_homer_object_setup ((const struct object_setup *)unused_homer_object_setup_data)
extern const void *cloud_devil_drop_bolt_child_data;
#define cloud_devil_drop_bolt_child ((const struct child_object *)cloud_devil_drop_bolt_child_data)
extern const void *zombie_body_box_data;
#define zombie_body_box ((const struct hit_box *)zombie_body_box_data)
extern const void *zombie_swipe_hit_box_data;
#define zombie_swipe_hit_box ((const struct hit_box *)zombie_swipe_hit_box_data)
extern const void *zombie_leap_rise_box_data;
#define zombie_leap_rise_box ((const struct hit_box *)zombie_leap_rise_box_data)
extern const void *ghost_on_rope_body_box_data;
#define ghost_on_rope_body_box ((const struct hit_box *)ghost_on_rope_body_box_data)
extern const void *ghost_on_rope_drop_box_data;
#define ghost_on_rope_drop_box ((const struct hit_box *)ghost_on_rope_drop_box_data)
extern const void *zombie_behaviour_data;
#define zombie_behaviour ((const uint8_t *)zombie_behaviour_data)
extern const void *wandering_zombie_object_setup_data;
#define wandering_zombie_object_setup ((const struct object_setup *)wandering_zombie_object_setup_data)
extern const void *zombie_object_setup_data;
#define zombie_object_setup ((const struct object_setup *)zombie_object_setup_data)
extern const void *ghost_on_rope_object_setup_data;
#define ghost_on_rope_object_setup ((const struct object_setup *)ghost_on_rope_object_setup_data)
extern const void *rising_zombie_object_setup_data;
#define rising_zombie_object_setup ((const struct object_setup *)rising_zombie_object_setup_data)
extern const void *grabbing_zombie_behaviour_data;
#define grabbing_zombie_behaviour ((const uint8_t *)grabbing_zombie_behaviour_data)
extern const void *grabbing_zombie_object_setup_data;
#define grabbing_zombie_object_setup ((const struct object_setup *)grabbing_zombie_object_setup_data)
extern const void *lumberjack_body_box_data;
#define lumberjack_body_box ((const struct hit_box *)lumberjack_body_box_data)
extern const void *lumberjack_axe_swing_box_data;
#define lumberjack_axe_swing_box ((const struct hit_box *)lumberjack_axe_swing_box_data)
extern const void *gorilla_body_box_data;
#define gorilla_body_box ((const struct hit_box *)gorilla_body_box_data)
extern const void *gorilla_punch_hit_box_data;
#define gorilla_punch_hit_box ((const struct hit_box *)gorilla_punch_hit_box_data)
extern const void *gorilla_leap_rise_box_data;
#define gorilla_leap_rise_box ((const struct hit_box *)gorilla_leap_rise_box_data)
extern const void *lumberjack_behaviour_data;
#define lumberjack_behaviour ((const uint8_t *)lumberjack_behaviour_data)
extern const void *gorilla_behaviour_data;
#define gorilla_behaviour ((const uint8_t *)gorilla_behaviour_data)
extern const void *lumberjack_object_setup_data;
#define lumberjack_object_setup ((const struct object_setup *)lumberjack_object_setup_data)
extern const void *gorilla_object_setup_data;
#define gorilla_object_setup ((const struct object_setup *)gorilla_object_setup_data)
extern const void *knight_body_box_data;
#define knight_body_box ((const struct hit_box *)knight_body_box_data)
extern const void *knight_strike_hit_box_data;
#define knight_strike_hit_box ((const struct hit_box *)knight_strike_hit_box_data)
extern const void *knight_behaviour_data;
#define knight_behaviour ((const uint8_t *)knight_behaviour_data)
extern const void *knight_fall_child_data;
#define knight_fall_child ((const struct child_object *)knight_fall_child_data)
extern const void *knight_object_setup_data;
#define knight_object_setup ((const struct object_setup *)knight_object_setup_data)
extern const void *lightning_bolt_object_setup_data;
#define lightning_bolt_object_setup ((const struct object_setup *)lightning_bolt_object_setup_data)
extern const void *cloud_devil_object_setup_data;
#define cloud_devil_object_setup ((const struct object_setup *)cloud_devil_object_setup_data)
extern const void *spark_shot_object_setup_data;
#define spark_shot_object_setup ((const struct object_setup *)spark_shot_object_setup_data)
extern const void *belly_dancer_thrower_object_setup_data;
#define belly_dancer_thrower_object_setup ((const struct object_setup *)belly_dancer_thrower_object_setup_data)
extern const void *belly_dancer_thrower_throw_child_data;
#define belly_dancer_thrower_throw_child ((const struct child_object *)belly_dancer_thrower_throw_child_data)
extern const void *walking_woman_in_apron_object_setup_data;
#define walking_woman_in_apron_object_setup ((const struct object_setup *)walking_woman_in_apron_object_setup_data)
extern const void *moe_object_setup_data;
#define moe_object_setup ((const struct object_setup *)moe_object_setup_data)
extern const void *belly_dancer_watcher_object_setup_data;
#define belly_dancer_watcher_object_setup ((const struct object_setup *)belly_dancer_watcher_object_setup_data)
extern const void *barney_bystander_object_setup_data;
#define barney_bystander_object_setup ((const struct object_setup *)barney_bystander_object_setup_data)
extern const void *woman_in_green_carrier_object_setup_data;
#define woman_in_green_carrier_object_setup ((const struct object_setup *)woman_in_green_carrier_object_setup_data)
extern const void *woman_in_green_carrier_pick_up_child_data;
#define woman_in_green_carrier_pick_up_child ((const struct child_object *)woman_in_green_carrier_pick_up_child_data)
extern const void *bouncing_prop_bounce_off_edge_box_data;
#define bouncing_prop_bounce_off_edge_box ((const struct hit_box *)bouncing_prop_bounce_off_edge_box_data)
extern const void *bouncing_prop_bounce_start_box_data;
#define bouncing_prop_bounce_start_box ((const struct hit_box *)bouncing_prop_bounce_start_box_data)
extern const void *bouncing_prop_object_setup_data;
#define bouncing_prop_object_setup ((const struct object_setup *)bouncing_prop_object_setup_data)
extern const void *ninja_body_box_data;
#define ninja_body_box ((const struct hit_box *)ninja_body_box_data)
extern const void *ninja_hop_strike_hit_box_data;
#define ninja_hop_strike_hit_box ((const struct hit_box *)ninja_hop_strike_hit_box_data)
extern const void *ninja_jump_attack_dive_box_data;
#define ninja_jump_attack_dive_box ((const struct hit_box *)ninja_jump_attack_dive_box_data)
extern const void *ninja_crouch_strike_hit_box_data;
#define ninja_crouch_strike_hit_box ((const struct hit_box *)ninja_crouch_strike_hit_box_data)
extern const void *ninja_fighter_behaviour_data;
#define ninja_fighter_behaviour ((const uint8_t *)ninja_fighter_behaviour_data)
extern const void *ninja_behaviour_data;
#define ninja_behaviour ((const uint8_t *)ninja_behaviour_data)
extern const void *ninja_thrower_behaviour_data;
#define ninja_thrower_behaviour ((const uint8_t *)ninja_thrower_behaviour_data)
extern const void *ninja_object_setup_data;
#define ninja_object_setup ((const struct object_setup *)ninja_object_setup_data)
extern const void *ninja_split_child_data;
#define ninja_split_child ((const struct child_object *)ninja_split_child_data)
extern const void *ninja_throw_release_child_data;
#define ninja_throw_release_child ((const struct child_object *)ninja_throw_release_child_data)
extern const void *ninja_star_object_setup_data;
#define ninja_star_object_setup ((const struct object_setup *)ninja_star_object_setup_data)
extern const void *robot_scrap_throw_box_data;
#define robot_scrap_throw_box ((const struct hit_box *)robot_scrap_throw_box_data)
extern const void *robot_piece_object_setup_data;
#define robot_piece_object_setup ((const struct object_setup *)robot_piece_object_setup_data)
extern const void *robot_body_box_data;
#define robot_body_box ((const struct hit_box *)robot_body_box_data)
extern const void *robot_punch_first_hit_box_data;
#define robot_punch_first_hit_box ((const struct hit_box *)robot_punch_first_hit_box_data)
extern const void *robot_punch_second_hit_box_data;
#define robot_punch_second_hit_box ((const struct hit_box *)robot_punch_second_hit_box_data)
extern const void *robot_behaviour_data;
#define robot_behaviour ((const uint8_t *)robot_behaviour_data)
extern const void *robot_spark_object_setup_data;
#define robot_spark_object_setup ((const struct object_setup *)robot_spark_object_setup_data)
extern const void *robot_object_setup_data;
#define robot_object_setup ((const struct object_setup *)robot_object_setup_data)
extern const void *robot_launch_part_release_child_data;
#define robot_launch_part_release_child ((const struct child_object *)robot_launch_part_release_child_data)
extern const void *robot_part_object_setup_data;
#define robot_part_object_setup ((const struct object_setup *)robot_part_object_setup_data)
extern const void *goon_lift_object_setup_data;
#define goon_lift_object_setup ((const struct object_setup *)goon_lift_object_setup_data)
extern const void *goon_lift_part_child_1_data;
#define goon_lift_part_child_1 ((const struct child_object *)goon_lift_part_child_1_data)
extern const void *goon_lift_part_child_2_data;
#define goon_lift_part_child_2 ((const struct child_object *)goon_lift_part_child_2_data)
extern const void *goon_lift_goon_1_data;
#define goon_lift_goon_1 ((const struct child_object *)goon_lift_goon_1_data)
extern const void *goon_lift_goon_2_data;
#define goon_lift_goon_2 ((const struct child_object *)goon_lift_goon_2_data)
extern const void *goon_lift_part_object_setup_data;
#define goon_lift_part_object_setup ((const struct object_setup *)goon_lift_part_object_setup_data)
extern const void *donut_body_box_data;
#define donut_body_box ((const struct hit_box *)donut_body_box_data)
extern const void *donut_roll_go_box_data;
#define donut_roll_go_box ((const struct hit_box *)donut_roll_go_box_data)
extern const void *donut_behaviour_data;
#define donut_behaviour ((const uint8_t *)donut_behaviour_data)
extern const void *donut_object_setup_data;
#define donut_object_setup ((const struct object_setup *)donut_object_setup_data)
extern const void *donut_throw_release_child_data;
#define donut_throw_release_child ((const struct child_object *)donut_throw_release_child_data)
extern const void *donut_shot_object_setup_data;
#define donut_shot_object_setup ((const struct object_setup *)donut_shot_object_setup_data)
extern const void *flying_saxophone_object_setup_data;
#define flying_saxophone_object_setup ((const struct object_setup *)flying_saxophone_object_setup_data)
extern const void *flying_saxophone_shot_object_setup_data;
#define flying_saxophone_shot_object_setup ((const struct object_setup *)flying_saxophone_shot_object_setup_data)
extern const void *dreamland_boss_body_box_data;
#define dreamland_boss_body_box ((const struct hit_box *)dreamland_boss_body_box_data)
extern const void *dreamland_boss_attack_box_data;
#define dreamland_boss_attack_box ((const struct hit_box *)dreamland_boss_attack_box_data)
extern const void *dreamland_boss_defeat_burst_box_data;
#define dreamland_boss_defeat_burst_box ((const struct hit_box *)dreamland_boss_defeat_burst_box_data)
extern const void *boss_ball_land_box_data;
#define boss_ball_land_box ((const struct hit_box *)boss_ball_land_box_data)
extern const void *dreamland_boss_object_setup_data;
#define dreamland_boss_object_setup ((const struct object_setup *)dreamland_boss_object_setup_data)
extern const void *dreamland_boss_second_change_flash_child_data;
#define dreamland_boss_second_change_flash_child ((const struct child_object *)dreamland_boss_second_change_flash_child_data)
extern const void *dreamland_boss_spit_ball_child_data;
#define dreamland_boss_spit_ball_child ((const struct child_object *)dreamland_boss_spit_ball_child_data)
extern const void *dreamland_boss_put_out_chain_child_data;
#define dreamland_boss_put_out_chain_child ((const struct child_object *)dreamland_boss_put_out_chain_child_data)
extern const void *boss_ball_object_setup_data;
#define boss_ball_object_setup ((const struct object_setup *)boss_ball_object_setup_data)
extern const void *boss_ball_fly_out_child_data;
#define boss_ball_fly_out_child ((const struct child_object *)boss_ball_fly_out_child_data)
extern const void *boss_ball_trail_object_setup_data;
#define boss_ball_trail_object_setup ((const struct object_setup *)boss_ball_trail_object_setup_data)
extern const void *dreamland_boss_shadow_object_setup_data;
#define dreamland_boss_shadow_object_setup ((const struct object_setup *)dreamland_boss_shadow_object_setup_data)
extern const void *chain_holder_put_out_chain_child_data;
#define chain_holder_put_out_chain_child ((const struct child_object *)chain_holder_put_out_chain_child_data)
extern const void *chain_holder_object_setup_data;
#define chain_holder_object_setup ((const struct object_setup *)chain_holder_object_setup_data)
extern const void *dreamland_boss_chain_object_setup_data;
#define dreamland_boss_chain_object_setup ((const struct object_setup *)dreamland_boss_chain_object_setup_data)
extern const void *dreamland_boss_chain_link_parameters_data;
#define dreamland_boss_chain_link_parameters ((const uint8_t *)dreamland_boss_chain_link_parameters_data)
extern const void *dreamland_boss_chain_head_object_setup_data;
#define dreamland_boss_chain_head_object_setup ((const struct object_setup *)dreamland_boss_chain_head_object_setup_data)
extern const void *dreamland_boss_first_lash_path_data;
#define dreamland_boss_first_lash_path ((const uint16_t *)dreamland_boss_first_lash_path_data)
extern const void *dreamland_boss_dive_path_data;
#define dreamland_boss_dive_path ((const uint16_t *)dreamland_boss_dive_path_data)
extern const void *kid_in_sunglasses_setup_data;
#define kid_in_sunglasses_setup ((const struct object_setup *)kid_in_sunglasses_setup_data)
extern const void *car_doors_setup_data;
#define car_doors_setup ((const struct object_setup *)car_doors_setup_data)
extern const void *door_glass_setup_data;
#define door_glass_setup ((const struct object_setup *)door_glass_setup_data)
extern const void *door_glass_enemy_lists_data;
#define door_glass_enemy_lists ((const uint8_t **)door_glass_enemy_lists_data)
extern const void *door_shop_setup_data;
#define door_shop_setup ((const struct object_setup *)door_shop_setup_data)
extern const void *door_shop_enemy_lists_data;
#define door_shop_enemy_lists ((const uint8_t **)door_shop_enemy_lists_data)
extern const void *door_street_setup_data;
#define door_street_setup ((const struct object_setup *)door_street_setup_data)
extern const void *door_street_enemy_lists_data;
#define door_street_enemy_lists ((const uint8_t **)door_street_enemy_lists_data)
extern const void *carry_offsets_picking_up_data;
#define carry_offsets_picking_up ((const struct carried_offset *)carry_offsets_picking_up_data)
extern const void *player_jump_attack_settings_data;
#define player_jump_attack_settings ((const uint16_t *)player_jump_attack_settings_data)
extern const void *carry_offsets_throwing_data;
#define carry_offsets_throwing ((const struct carried_offset *)carry_offsets_throwing_data)
extern const void *throw_release_offsets_data;
#define throw_release_offsets ((const struct carried_offset *)throw_release_offsets_data)
extern const void *hit_spark_height_data;
#define hit_spark_height ((const uint8_t *)hit_spark_height_data)
extern const void *hit_spark_height_in_air_data;
#define hit_spark_height_in_air ((const uint8_t *)hit_spark_height_in_air_data)
extern const void *carry_offsets_still_data;
#define carry_offsets_still ((const struct xz_offset *)carry_offsets_still_data)
extern const void *carry_offsets_walking_data;
#define carry_offsets_walking ((const struct xz_offset *)carry_offsets_walking_data)
extern const void *team_walk_velocities_data;
#define team_walk_velocities ((const struct velocity *)team_walk_velocities_data)
extern const void *stage_8_boss_speak_child_data;
#define stage_8_boss_speak_child ((const struct child_object *)stage_8_boss_speak_child_data)
extern const void *stage_8_boss_throw_child_1_data;
#define stage_8_boss_throw_child_1 ((const struct child_object *)stage_8_boss_throw_child_1_data)
extern const void *stage_8_boss_throw_child_2_data;
#define stage_8_boss_throw_child_2 ((const struct child_object *)stage_8_boss_throw_child_2_data)
extern const void *stage_8_boss_throw_child_3_data;
#define stage_8_boss_throw_child_3 ((const struct child_object *)stage_8_boss_throw_child_3_data)
extern const void *stage_8_boss_box_data;
#define stage_8_boss_box ((const struct boss_box *)stage_8_boss_box_data)
extern const void *stage_8_boss_wind_up_box_data;
#define stage_8_boss_wind_up_box ((const struct boss_box *)stage_8_boss_wind_up_box_data)
extern const void *stage_8_boss_bomb_blast_box_data;
#define stage_8_boss_bomb_blast_box ((const struct boss_box *)stage_8_boss_bomb_blast_box_data)
extern const void *burns_robot_animations_data;
#define burns_robot_animations ((const struct story_kind_operands *)burns_robot_animations_data)
extern const void *football_player_child_data;
#define football_player_child ((const struct child_object *)football_player_child_data)
extern const void *football_player_box_data;
#define football_player_box ((const struct boss_box *)football_player_box_data)
extern const void *football_player_beaten_vitality_data;
#define football_player_beaten_vitality ((const uint8_t *)football_player_beaten_vitality_data)
extern const void *football_player_gauge_healths_data;
#define football_player_gauge_healths ((const uint8_t *)football_player_gauge_healths_data)
extern const void *football_player_throw_child_data;
#define football_player_throw_child ((const struct child_object *)football_player_throw_child_data)
extern const void *football_player_charge_child_data;
#define football_player_charge_child ((const struct child_object *)football_player_charge_child_data)
extern const void *football_box_data;
#define football_box ((const struct boss_box *)football_box_data)
extern const void *football_line_piece_box_data;
#define football_line_piece_box ((const struct boss_box *)football_line_piece_box_data)
extern const void *football_line_piece_child_data;
#define football_line_piece_child ((const struct child_object *)football_line_piece_child_data)
extern const void *bear_start_child_1_data;
#define bear_start_child_1 ((const struct child_object *)bear_start_child_1_data)
extern const void *bear_start_child_2_data;
#define bear_start_child_2 ((const struct child_object *)bear_start_child_2_data)
extern const void *bear_start_child_3_data;
#define bear_start_child_3 ((const struct child_object *)bear_start_child_3_data)
extern const void *bear_box_data;
#define bear_box ((const struct boss_box *)bear_box_data)
extern const void *bear_boulder_child_1_data;
#define bear_boulder_child_1 ((const struct child_object *)bear_boulder_child_1_data)
extern const void *bear_boulder_child_2_data;
#define bear_boulder_child_2 ((const struct child_object *)bear_boulder_child_2_data)
extern const void *bear_beaten_vitality_data;
#define bear_beaten_vitality ((const uint8_t *)bear_beaten_vitality_data)
extern const void *bear_gauge_healths_data;
#define bear_gauge_healths ((const uint8_t *)bear_gauge_healths_data)
extern const void *bear_walk_speeds_data;
#define bear_walk_speeds ((const uint8_t *)bear_walk_speeds_data)
extern const void *bear_charge_box_data;
#define bear_charge_box ((const struct boss_box *)bear_charge_box_data)
extern const void *bear_change_child_data;
#define bear_change_child ((const struct child_object *)bear_change_child_data)
extern const void *stage_3_boss_child_data;
#define stage_3_boss_child ((const struct child_object *)stage_3_boss_child_data)
extern const void *stage_3_boss_arrive_child_data;
#define stage_3_boss_arrive_child ((const struct child_object *)stage_3_boss_arrive_child_data)
extern const void *stage_3_boss_box_data;
#define stage_3_boss_box ((const struct boss_box *)stage_3_boss_box_data)
extern const void *stage_3_boss_attack_box_data;
#define stage_3_boss_attack_box ((const struct boss_box *)stage_3_boss_attack_box_data)
extern const void *stage_3_bosses_joined_box_data;
#define stage_3_bosses_joined_box ((const struct boss_box *)stage_3_bosses_joined_box_data)
extern const void *stage_3_boss_strike_box_data;
#define stage_3_boss_strike_box ((const struct boss_box *)stage_3_boss_strike_box_data)
extern const void *stage_3_boss_beaten_vitality_data;
#define stage_3_boss_beaten_vitality ((const uint8_t *)stage_3_boss_beaten_vitality_data)
extern const void *stage_3_boss_walk_speeds_1_data;
#define stage_3_boss_walk_speeds_1 ((const uint8_t *)stage_3_boss_walk_speeds_1_data)
extern const void *stage_3_boss_walk_speeds_2_data;
#define stage_3_boss_walk_speeds_2 ((const uint8_t *)stage_3_boss_walk_speeds_2_data)
extern const void *marge_cloud_box_data;
#define marge_cloud_box ((const struct boss_box *)marge_cloud_box_data)
extern const void *marge_cloud_windup_box_data;
#define marge_cloud_windup_box ((const struct boss_box *)marge_cloud_windup_box_data)
extern const void *marge_cloud_beaten_vitality_data;
#define marge_cloud_beaten_vitality ((const uint8_t *)marge_cloud_beaten_vitality_data)
extern const void *player_line_up_orders_data;
#define player_line_up_orders ((const uint8_t *)player_line_up_orders_data)
extern const void *story_player_place_offsets_data;
#define story_player_place_offsets ((const struct story_player_offset *)story_player_place_offsets_data)
extern const void *story_scene_settings_data;
#define story_scene_settings ((const uint8_t *)story_scene_settings_data)
extern const void *attract_opening_picture_data;
#define attract_opening_picture ((const struct attract_picture *)attract_opening_picture_data)
extern const void *attract_bart_scene_picture_data;
#define attract_bart_scene_picture ((const struct attract_picture *)attract_bart_scene_picture_data)
extern const void *attract_homer_scene_picture_data;
#define attract_homer_scene_picture ((const struct attract_picture *)attract_homer_scene_picture_data)
extern const void *attract_lisa_scene_picture_1_data;
#define attract_lisa_scene_picture_1 ((const struct attract_picture *)attract_lisa_scene_picture_1_data)
extern const void *attract_lisa_scene_picture_2_data;
#define attract_lisa_scene_picture_2 ((const struct attract_picture *)attract_lisa_scene_picture_2_data)
extern const void *attract_marge_scene_picture_2_data;
#define attract_marge_scene_picture_2 ((const struct attract_picture *)attract_marge_scene_picture_2_data)
extern const void *attract_marge_scene_picture_1_data;
#define attract_marge_scene_picture_1 ((const struct attract_picture *)attract_marge_scene_picture_1_data)
extern const void *attract_marge_scene_moving_picture_data;
#define attract_marge_scene_moving_picture ((const struct attract_picture *)attract_marge_scene_moving_picture_data)
extern const void *attract_leap_picture_2_data;
#define attract_leap_picture_2 ((const struct attract_picture *)attract_leap_picture_2_data)
extern const void *attract_marge_scene_picture_3_data;
#define attract_marge_scene_picture_3 ((const struct attract_picture *)attract_marge_scene_picture_3_data)
extern const void *attract_marge_scene_picture_4_data;
#define attract_marge_scene_picture_4 ((const struct attract_picture *)attract_marge_scene_picture_4_data)
extern const void *attract_leap_picture_1_data;
#define attract_leap_picture_1 ((const struct attract_picture *)attract_leap_picture_1_data)
extern const void *attract_leap_picture_3_data;
#define attract_leap_picture_3 ((const struct attract_picture *)attract_leap_picture_3_data)
extern const void *attract_bart_profile_pictures_data;
#define attract_bart_profile_pictures ((const struct attract_picture *)attract_bart_profile_pictures_data)
extern const void *attract_homer_profile_pictures_data;
#define attract_homer_profile_pictures ((const struct attract_picture *)attract_homer_profile_pictures_data)
extern const void *attract_lisa_profile_pictures_data;
#define attract_lisa_profile_pictures ((const struct attract_picture *)attract_lisa_profile_pictures_data)
extern const void *attract_marge_profile_pictures_data;
#define attract_marge_profile_pictures ((const struct attract_picture *)attract_marge_profile_pictures_data)
extern const void *attract_maggie_profile_pictures_data;
#define attract_maggie_profile_pictures ((const struct attract_picture *)attract_maggie_profile_pictures_data)
extern const void *continue_count_blank_picture_data;
#define continue_count_blank_picture ((const uint8_t *)continue_count_blank_picture_data)
extern const void *continue_picture_data;
#define continue_picture ((const uint8_t *)continue_picture_data)
extern const void *game_over_picture_data;
#define game_over_picture ((const uint8_t *)game_over_picture_data)
extern const void *credit_picture_data;
#define credit_picture ((const uint8_t *)credit_picture_data)
extern const void *bcd_bit_values_data;
#define bcd_bit_values ((const uint8_t *)bcd_bit_values_data)
extern const void *palette_sets_0_1_data;
#define palette_sets_0_1 ((const uint16_t *)palette_sets_0_1_data)
extern const void *palette_sets_0_2_data;
#define palette_sets_0_2 ((const uint16_t *)palette_sets_0_2_data)
extern const void *palette_sets_0_0_data;
#define palette_sets_0_0 ((const uint16_t *)palette_sets_0_0_data)
extern const void *palette_sets_0_3_data;
#define palette_sets_0_3 ((const uint16_t *)palette_sets_0_3_data)
extern const void *test_text_player_data;
#define test_text_player ((const uint8_t *)test_text_player_data)
extern const void *test_text_coin_data;
#define test_text_coin ((const uint8_t *)test_text_coin_data)
extern const void *test_text_credit_data;
#define test_text_credit ((const uint8_t *)test_text_credit_data)
extern const void *test_text_normal_data;
#define test_text_normal ((const uint8_t *)test_text_normal_data)
extern const void *test_text_monaural_data;
#define test_text_monaural ((const uint8_t *)test_text_monaural_data)
extern const void *test_text_stereo_data;
#define test_text_stereo ((const uint8_t *)test_text_stereo_data)
extern const void *test_text_factory_setting_data;
#define test_text_factory_setting ((const uint8_t *)test_text_factory_setting_data)
extern const void *test_text_upside_down_data;
#define test_text_upside_down ((const uint8_t *)test_text_upside_down_data)
extern const void *test_text_on_data;
#define test_text_on ((const uint8_t *)test_text_on_data)
extern const void *test_text_off_data;
#define test_text_off ((const uint8_t *)test_text_off_data)
extern const void *eeprom_factory_settings_data;
#define eeprom_factory_settings ((const uint8_t *)eeprom_factory_settings_data)
extern const void *default_high_scores_data;
#define default_high_scores ((const uint8_t *)default_high_scores_data)
extern const void *stage_music_lists_data;
#define stage_music_lists ((const uint16_t **)stage_music_lists_data)
extern const void *resumed_stage_music_lists_data;
#define resumed_stage_music_lists ((const uint16_t **)resumed_stage_music_lists_data)
extern const void *fireman_goon_effect_setup_data;
#define fireman_goon_effect_setup ((const struct object_setup *)fireman_goon_effect_setup_data)
extern const void *fireman_goon_effect_child_data;
#define fireman_goon_effect_child ((const struct child_object *)fireman_goon_effect_child_data)

/* the game's variables and its objects, in the order of their places (1840-5FFF); a pad is what no
   variable of its own is at. A little-endian computer has them the other way round (game/memory.h).
   Where the game gives some bytes several uses, each use is a member of a union, under the routines
   it is of */
#pragma pack(push, 1)
struct work_ram
{
#if GAME_BIG_ENDIAN
	union
	{
		uint8_t stage_run_variables[32];    /* 1840 */
		struct
		{
			uint16_t bonus_2_state_and_timer;    /* 1840 */
			uint16_t bonus_results_state_and_timer;    /* 1842 */
			uint8_t results_last_result;    /* 1844 */
			uint8_t results_boxes_placed;    /* 1845 */
			uint8_t results_place;    /* 1846 */
			uint8_t pad_1[0x1];
			uint16_t running_player_values;    /* 1848 */
			uint8_t object_group_count;    /* 184A */
			uint8_t players_stop_request;    /* 184B */
			uint8_t players_idle_count;    /* 184C */
			int8_t heavy_object_workers;    /* 184D */
			uint8_t players_all_idle;    /* 184E */
			uint8_t pad_2[0x1];
			uint8_t unused_stage_flag;    /* 1850 */
			uint8_t pad_3[0x1];
			uint16_t stage_kept_object;    /* 1852 */
			uint16_t stage_kept_object_2;    /* 1854 */
			uint16_t unread_kept_word;    /* 1856 */
			uint16_t player_drop_x;    /* 1858 */
			uint8_t player_balloons_off;    /* 185A */
		};
		struct
		{
			uint8_t bonus_2_state;    /* 1840 */
			uint8_t bonus_2_timer;    /* 1841 */
			uint8_t bonus_results_state;    /* 1842 */
			uint8_t bonus_results_timer;    /* 1843 */
		};
		/* player_request_scroll */
		struct
		{
			int16_t lower_scroll_line_y;    /* 1840 */
			int16_t upper_scroll_line_y;    /* 1842 */
			int16_t upper_others_line_y;    /* 1844 */
			int16_t lower_others_line_y;    /* 1846 */
		};
		/* stage_8_boss */
		struct
		{
			uint8_t pad_4[0x12];
			int16_t stage_8_boss_bomb_random;    /* 1852 */
		};
		/* stage_8_events */
		struct
		{
			uint8_t pad_5[0x14];
			uint8_t stage_8_events_wait;    /* 1854 */
		};
	};
	union
	{
		uint8_t object_run_variables[128];    /* 1860 */
		struct
		{
			uint8_t pad_6[0x10];
			uint16_t least_attacked_player;    /* 1870 */
			uint16_t nearest_player_found;    /* 1872 */
			uint8_t stage_player_count;    /* 1874 */
			uint8_t pad_7[0x1];
			uint8_t enemies_present;    /* 1876 */
			uint8_t attackers_per_player_limit;    /* 1877 */
			uint8_t walk_delay_turn;    /* 1878 */
			uint8_t list_1_objects_in_play;    /* 1879 */
			uint8_t child_objects_in_play;    /* 187A */
			uint8_t knockdown_turn;    /* 187B */
			uint8_t girl_with_food_drop_count;    /* 187C */
			uint8_t girl_with_food_leave_count;    /* 187D */
			uint8_t ninjas_dismissed;    /* 187E */
			uint8_t rising_scenery_cue;    /* 187F */
			uint8_t enemies_present_last_frame;    /* 1880 */
			uint8_t unread_teacup_byte;    /* 1881 */
			uint8_t pad_8[0x1];
			uint8_t enemies_entered;    /* 1883 */
			uint8_t police_car_stop_signal;    /* 1884 */
			uint8_t enemies_allowed;    /* 1885 */
			int16_t enemy_walk_speed;    /* 1886 */
			uint16_t dreamland_chain_x_offset;    /* 1888 */
			uint8_t pad_9[0x1];
			uint8_t floor_raise_height;    /* 188B */
			uint8_t dreamland_boss_phase_vitality;    /* 188C */
			uint8_t pad_10[0xF];
			uint8_t hold_both_scrolls;    /* 189C */
			uint8_t pad_11[0x1];
			uint8_t enemy_random_number;    /* 189E */
		};
	};
	union
	{
		uint8_t scene_variables[32];    /* 18E0 */
		struct
		{
			uint8_t scene_state;    /* 18E0 */
			uint8_t scene_substate;    /* 18E1 */
			uint16_t scene_wait;    /* 18E2 */
			uint16_t scene_palette_effect;    /* 18E4 */
			uint16_t scene_second_palette_effect;    /* 18E6 */
			uint8_t bonus_1_presses[4];    /* 18E8 */
			uint8_t dream_wave_step;    /* 18EC */
			uint8_t dream_wave_size;    /* 18ED */
			uint8_t dream_wave_line_size;    /* 18EE */
			uint16_t bonus_title_frames;    /* 18EF */
			uint8_t bonus_title_step;    /* 18F1 */
			uint16_t chain_end_link;    /* 18F2 */
			uint16_t reunion_spot_x;    /* 18F4 */
			int16_t reunion_spot_y;    /* 18F6 */
			uint16_t reunion_camera_x;    /* 18F8 */
			uint16_t reunion_camera_y;    /* 18FA */
			uint8_t maggie_rescuer;    /* 18FC */
		};
		struct
		{
			uint8_t pad_12[0x2];
			uint8_t scene_countdown;    /* 18E2 */
			uint8_t scene_short_wait;    /* 18E3 */
			uint8_t pad_13[0x1];
			int16_t scene_layer_a_speed;    /* 18E5 */
			uint16_t scene_second_wait;    /* 18E7 */
			uint8_t pad_14[0x7];
			uint16_t chain_lead_link;    /* 18F0 */
			uint8_t pad_15[0x1];
			uint8_t dream_wave_hold_frames;    /* 18F3 */
		};
		/* bonus_1 */
		struct
		{
			uint8_t pad_16[0x4];
			uint8_t bonus_1_flight_waits;    /* 18E4 */
			uint8_t pad_17[0x7];
			uint8_t bonus_1_balloons_gone;    /* 18EC */
			uint8_t bonus_1_press_sound_frames;    /* 18ED */
			uint8_t bonus_1_intro_player;    /* 18EE */
		};
		/* dream_wave */
		struct
		{
			uint8_t pad_18[0xA];
			uint8_t dream_wave_line;    /* 18EA */
			uint8_t dream_wave_phase;    /* 18EB */
			uint8_t pad_19[0x5];
			uint16_t dream_wave_unread_word;    /* 18F1 */
		};
		/* ending */
		struct
		{
			uint8_t pad_20[0x4];
			uint8_t staff_roll_wait;    /* 18E4 */
			uint8_t pad_21[0x1];
			uint8_t staff_roll_line;    /* 18E6 */
			uint16_t ending_family_frames;    /* 18E7 */
			uint8_t ending_family_step;    /* 18E9 */
			uint8_t ending_scroll_wait;    /* 18EA */
		};
		/* stage_1_end */
		struct
		{
			uint8_t pad_22[0x1];
			uint16_t police_car_part_1;    /* 18E1 */
			uint16_t police_car_part_2;    /* 18E3 */
			uint16_t police_car_part_3;    /* 18E5 */
		};
		/* stage_7_scene */
		struct
		{
			uint8_t pad_23[0xD];
			uint8_t chain_links_moved;    /* 18ED */
			uint16_t chain_spacing;    /* 18EE */
		};
		/* stage_7_scene, stage_8_start */
		struct
		{
			uint8_t pad_24[0xB];
			int16_t scene_layer_b_speed;    /* 18EB */
		};
		/* story_1 */
		struct
		{
			uint8_t pad_25[0x7];
			uint16_t story_1_palette_effect;    /* 18E7 */
		};
	};
	uint8_t pad_26[0x1F40];
	union
	{
		uint8_t name_entry_variables[48];    /* 3840 */
		struct
		{
			uint8_t name_entry_state;    /* 3840 */
			uint8_t pad_27[0x1];
			uint8_t name_entry_records[16];    /* 3842 */
			uint8_t name_entry_initials[12];    /* 3852 */
			int16_t name_entry_time;    /* 385E */
			uint8_t name_entry_ranking[8];    /* 3860 */
		};
	};
	uint8_t pad_28[0x390];
	struct palette_job palette_job_slots[64];    /* 3C00 */
	uint8_t pad_29[0x200];
	uint8_t floor_map[2048];    /* 4000 */
	uint8_t game_mode;    /* 4800 */
	uint8_t mode_step;    /* 4801 */
	uint8_t mode_phase;    /* 4802 */
	uint8_t game_step;    /* 4803 */
	uint8_t step_phase;    /* 4804 */
	uint8_t step_subphase;    /* 4805 */
	uint8_t step_countdown;    /* 4806 */
	uint16_t unused_mode_word;    /* 4807 */
	uint8_t attract_timer;    /* 4809 */
	union
	{
		uint16_t scene_timer;    /* 480A */
		struct
		{
			uint8_t page_wait;    /* 480A */
			uint16_t step_timer;    /* 480B */
		};
		struct
		{
			uint8_t pad_30[0x1];
			uint8_t step_wait;    /* 480B */
		};
	};
	uint8_t unused_mode_byte;    /* 480D */
	uint8_t window_bank;    /* 480E */
	uint8_t pad_31[0x1];
	uint8_t cabinet_outputs;    /* 4810 */
	uint8_t in_attract;    /* 4811 */
	uint8_t frame_busy;    /* 4812 */
	uint8_t attract_sound;    /* 4813 */
	uint8_t difficulty_setting;    /* 4814 */
	uint16_t frame_count;    /* 4815 */
	uint16_t slot_credits;    /* 4817 */
	uint8_t slot_1_coins;    /* 4819 */
	uint8_t slot_1_counter_pulses;    /* 481A */
	uint8_t slot_1_counter_time;    /* 481B */
	uint8_t slot_1_coins_per_credit;    /* 481C */
	uint8_t slot_1_credits_per_coins;    /* 481D */
	uint8_t slot_1_credit_given;    /* 481E */
	uint16_t slot_2_credits;    /* 481F */
	uint8_t pad_32[0x1];
	uint8_t slot_2_counter_pulses;    /* 4822 */
	uint8_t slot_2_counter_time;    /* 4823 */
	uint8_t slot_2_coins_per_credit;    /* 4824 */
	uint8_t slot_2_credits_per_coins;    /* 4825 */
	uint8_t pad_33[0x1];
	uint16_t slot_3_credits;    /* 4827 */
	uint8_t pad_34[0x6];
	uint16_t slot_4_credits;    /* 482F */
	uint8_t pad_35[0x6];
	uint16_t credits;    /* 4837 */
	uint8_t four_coin_slots;    /* 4839 */
	uint8_t first_credit_extra_coins;    /* 483A */
	uint8_t separate_coin_slots;    /* 483B */
	uint8_t pad_36[0x1];
	uint8_t coin_inputs;    /* 483D */
	uint8_t coin_inputs_last;    /* 483E */
	uint8_t coin_inputs_before;    /* 483F */
	uint8_t player_controls[16];    /* 4840 */
	uint8_t players_playing;    /* 4850 */
	uint8_t coins_inserted;    /* 4851 */
	uint8_t pad_37[0x4];
	uint8_t sprites_pending;    /* 4856 */
	uint8_t player_count;    /* 4857 */
	union
	{
		uint8_t random_number;    /* 4858 */
		/* next_random */
		int16_t random_state;    /* 4858 */
	};
	uint8_t lives_per_credit;    /* 485A */
	uint8_t players_joined;    /* 485B */
	uint8_t pad_38[0x1];
	uint8_t layer_clear_pending;    /* 485D */
	uint8_t demo_number;    /* 485E */
	uint8_t flip_screen;    /* 485F */
	union
	{
		uint8_t play_variables[160];    /* 4860 */
		struct
		{
			uint8_t pad_39[0x1];
			uint8_t rank;    /* 4861 */
			uint8_t rank_time_step;    /* 4862 */
			uint16_t rank_frames;    /* 4863 */
			uint16_t camera_wait_frames;    /* 4865 */
			uint8_t scene;    /* 4867 */
			uint8_t pad_40[0x2];
			uint8_t gauges_shown;    /* 486A */
			uint8_t difficulty;    /* 486B */
			uint8_t pad_41[0x4];
			uint8_t stage_variables[144];    /* 4870 */
		};
		struct
		{
			uint8_t pad_42[0x11];
			uint8_t text_colour;    /* 4871 */
			uint8_t scene_running;    /* 4872 */
			uint16_t spawn_next;    /* 4873 */
			uint8_t map_scene;    /* 4875 */
			uint8_t map_area;    /* 4876 */
			uint8_t title_card_step;    /* 4877 */
			uint8_t skip_wait;    /* 4878 */
			uint8_t objects_frozen;    /* 4879 */
			uint8_t bonus_seconds;    /* 487A */
			uint8_t bonus_frames;    /* 487B */
			uint8_t boss_arrived;    /* 487C */
			uint8_t boss_beaten;    /* 487D */
			uint8_t palette_request_kind;    /* 487E */
			uint8_t palette_jobs_left;    /* 487F */
			uint8_t stage_part;    /* 4880 */
			uint8_t stage_cue;    /* 4881 */
			uint8_t stage_cue_timer;    /* 4882 */
			uint8_t profile_typed;    /* 4883 */
			uint8_t profile_alias_typed;    /* 4884 */
			uint8_t players_present;    /* 4885 */
			uint16_t sprite_scroll_x;    /* 4886 */
			uint8_t sprite_scroll_x_pad;    /* 4888 */
			uint16_t sprite_scroll_y;    /* 4889 */
			uint8_t sprite_scroll_y_pad;    /* 488B */
			uint8_t pad_43[0x1];
			uint8_t in_cemetery;    /* 488D */
			uint8_t cemetery_layer_offset_step;    /* 488E */
			uint8_t hurry_up_out;    /* 488F */
			uint16_t hurry_up_object;    /* 4890 */
			uint8_t stage_scrolls_on;    /* 4892 */
			uint16_t hurry_up_frames;    /* 4893 */
			uint8_t screen_shake_frame;    /* 4895 */
			uint8_t screen_shake_step;    /* 4896 */
			uint8_t screen_shake_on;    /* 4897 */
			uint8_t screen_shake_kind;    /* 4898 */
			uint8_t draw_all_layer_edges;    /* 4899 */
			uint8_t layer_columns_to_draw;    /* 489A */
			uint8_t layer_rows_to_draw;    /* 489B */
			uint8_t layer_columns_on;    /* 489C */
			uint8_t layer_rows_on;    /* 489D */
			uint8_t map_bank;    /* 489E */
			uint16_t entry_start_camera_y;    /* 489F */
			int8_t floor_pattern_offset;    /* 48A1 */
			uint8_t floor_pattern;    /* 48A2 */
			uint8_t block_cells_left;    /* 48A3 */
			uint16_t stage_record_entry;    /* 48A4 */
			uint8_t camera_main_layer;    /* 48A6 */
			uint8_t camera_x_held;    /* 48A7 */
			uint8_t camera_y_held;    /* 48A8 */
			uint8_t layer_a_edges_on;    /* 48A9 */
			uint8_t layer_b_edges_on;    /* 48AA */
			uint8_t stage_scroll_step;    /* 48AB */
			uint16_t camera_x;    /* 48AC */
			uint8_t camera_x_fraction;    /* 48AE */
			uint16_t last_stage_scroll_x;    /* 48AF */
			uint8_t last_stage_scroll_x_fraction;    /* 48B1 */
			uint16_t camera_y;    /* 48B2 */
			uint8_t camera_y_fraction;    /* 48B4 */
			uint16_t last_stage_scroll_y;    /* 48B5 */
			uint8_t last_stage_scroll_y_fraction;    /* 48B7 */
			uint16_t cemetery_scroll;    /* 48B8 */
			uint8_t cemetery_scroll_fraction;    /* 48BA */
			uint16_t last_cemetery_scroll;    /* 48BB */
			uint8_t last_cemetery_scroll_fraction;    /* 48BD */
			uint16_t layer_a_scroll_x;    /* 48BE */
			uint8_t layer_a_scroll_x_fraction;    /* 48C0 */
			uint16_t layer_a_last_scroll_x;    /* 48C1 */
			uint16_t layer_a_offset_x;    /* 48C3 */
			uint16_t layer_a_scroll_y;    /* 48C5 */
			uint8_t layer_a_scroll_y_fraction;    /* 48C7 */
			uint16_t layer_a_last_scroll_y;    /* 48C8 */
			int16_t layer_a_offset_y;    /* 48CA */
			uint16_t layer_a_offset_y2;    /* 48CC */
			uint16_t layer_b_scroll_x;    /* 48CE */
			uint8_t layer_b_scroll_x_fraction;    /* 48D0 */
			uint16_t layer_b_last_scroll_x;    /* 48D1 */
			uint16_t layer_b_offset_x;    /* 48D3 */
			uint16_t layer_b_scroll_y;    /* 48D5 */
			uint8_t layer_b_scroll_y_fraction;    /* 48D7 */
			uint16_t layer_b_last_scroll_y;    /* 48D8 */
			uint16_t layer_b_offset_y;    /* 48DA */
			uint8_t pad_44[0x2];
			int16_t camera_x_speed;    /* 48DE */
			int16_t camera_y_speed;    /* 48E0 */
			int16_t cemetery_scroll_speed;    /* 48E2 */
			int16_t players_push_x;    /* 48E4 */
			int16_t players_push_y;    /* 48E6 */
		};
		/* attract_type_profile_text */
		struct
		{
			uint8_t pad_45[0x90];
			uint8_t profile_letter_colour;    /* 48F0 */
			uint16_t profile_letter_place;    /* 48F1 */
			uint16_t profile_count_address;    /* 48F3 */
		};
		/* award_enemy_points */
		struct
		{
			uint8_t pad_46[0x90];
			uint8_t points_objects_left;    /* 48F0 */
			uint8_t enemy_points;    /* 48F1 */
		};
		/* bear_boulder */
		struct
		{
			uint8_t pad_47[0x93];
			int16_t boulder_bounce_speed;    /* 48F3 */
		};
		/* bear_put_parts, bear_start */
		struct
		{
			uint8_t pad_48[0x90];
			uint8_t cage_parts_left;    /* 48F0 */
			int8_t cage_part_number;    /* 48F1 */
			uint8_t pad_49[0x6];
			uint16_t cage_part_offsets;    /* 48F8 */
		};
		/* bear_walk, burns_robot_decide, burns_robot_target, football_player, football_player_run, marge_cloud, stage_8_boss_check_close_player, stage_8_boss_player_is_close, stage_boss_player_is_near */
		struct
		{
			uint8_t pad_50[0x98];
			int16_t reach_x;    /* 48F8 */
			int16_t reach_y;    /* 48FA */
		};
		/* blank_absent_player */
		struct
		{
			uint8_t pad_51[0x88];
			uint8_t blank_width;    /* 48E8 */
			uint8_t blank_columns_left;    /* 48E9 */
			uint8_t blank_rows_left;    /* 48EA */
			uint8_t blank_player;    /* 48EB */
		};
		/* bonus_1_blow */
		struct
		{
			uint8_t pad_52[0x93];
			uint8_t blowing_player;    /* 48F3 */
		};
		/* bonus_1_blow, bonus_1_stretch */
		struct
		{
			uint8_t pad_53[0x92];
			uint8_t balloon_growing;    /* 48F2 */
		};
		/* bonus_1_blow_all */
		struct
		{
			uint8_t pad_54[0x91];
			uint8_t blowing_player_number;    /* 48F1 */
		};
		/* bonus_1_blow_until_done, bonus_1_contest, bonus_2, bonus_2_show_portraits, bonus_show_player_portraits, bonus_timer_tick, unused_bonus */
		struct
		{
			uint8_t pad_55[0x98];
			uint16_t bonus_draw_x;    /* 48F8 */
			int16_t bonus_draw_y;    /* 48FA */
		};
		/* bonus_1_contest, bonus_2_show_portraits, bonus_show_player_portraits */
		struct
		{
			uint8_t pad_56[0x90];
			uint8_t portrait_animation;    /* 48F0 */
		};
		/* bonus_1_intro_set_up */
		struct
		{
			uint8_t pad_57[0x91];
			uint8_t intro_player_number;    /* 48F1 */
			uint8_t intro_player_shown;    /* 48F2 */
		};
		/* bonus_1_put_players */
		struct
		{
			uint8_t pad_58[0x90];
			uint8_t balloon_player_number;    /* 48F0 */
			uint8_t balloon_part;    /* 48F1 */
		};
		/* bonus_1_results */
		struct
		{
			uint8_t pad_59[0x90];
			uint8_t results_places;    /* 48F0 */
		};
		/* bonus_1_set_absent_rates */
		struct
		{
			uint8_t pad_60[0x90];
			uint8_t absent_player_seen;    /* 48F0 */
		};
		/* bonus_1_top_up_balloons */
		struct
		{
			uint8_t pad_61[0x90];
			uint8_t balloons_growing;    /* 48F0 */
		};
		/* bonus_2 */
		struct
		{
			uint8_t pad_62[0x91];
			uint8_t bonus_2_player_bits;    /* 48F1 */
		};
		/* bonus_2, bonus_2_player */
		struct
		{
			uint8_t pad_63[0x90];
			uint8_t bonus_2_player_number;    /* 48F0 */
			uint8_t pad_64[0x1];
			int8_t bonus_2_meter_offset;    /* 48F2 */
		};
		/* bonus_2_move_player */
		struct
		{
			uint8_t pad_65[0x98];
			uint16_t bonus_2_move_amount;    /* 48F8 */
		};
		/* bonus_2_player */
		struct
		{
			uint8_t pad_66[0x91];
			uint8_t bonus_2_player_bit;    /* 48F1 */
			uint8_t pad_67[0x6];
			uint16_t bonus_2_player_variables;    /* 48F8 */
		};
		/* bonus_first_player_in_game */
		struct
		{
			uint8_t pad_68[0x90];
			uint8_t first_player_slots_left;    /* 48F0 */
		};
		/* bonus_results_animate */
		struct
		{
			uint8_t pad_69[0x91];
			uint8_t results_typed_boxes_left;    /* 48F1 */
		};
		/* bonus_results_animate, bonus_results_type_text */
		struct
		{
			uint8_t pad_70[0x90];
			uint8_t results_number;    /* 48F0 */
		};
		/* bonus_results_count_points */
		struct
		{
			uint8_t pad_71[0x91];
			uint8_t results_counts_done;    /* 48F1 */
		};
		/* bonus_results_count_points, bonus_results_print_number, bonus_results_start, bonus_results_type_text */
		struct
		{
			uint8_t pad_72[0x98];
			uint16_t results_print_place;    /* 48F8 */
		};
		/* bonus_results_count_points, bonus_results_start */
		struct
		{
			uint8_t pad_73[0x90];
			uint8_t results_boxes_left;    /* 48F0 */
		};
		/* bonus_results_place_next */
		struct
		{
			uint8_t pad_74[0x90];
			uint8_t placed_count;    /* 48F0 */
			uint8_t placed_result;    /* 48F1 */
			uint8_t pad_75[0x6];
			uint16_t placed_sign;    /* 48F8 */
		};
		/* bonus_results_read_places */
		struct
		{
			uint8_t pad_76[0x90];
			uint8_t results_marge_place;    /* 48F0 */
			uint8_t results_homer_place;    /* 48F1 */
			uint8_t results_bart_place;    /* 48F2 */
			uint8_t results_lisa_place;    /* 48F3 */
		};
		/* bonus_show_player_portraits */
		struct
		{
			uint8_t pad_77[0x91];
			uint8_t bonus_portrait_player;    /* 48F1 */
		};
		/* boss_shade_by_vitality */
		struct
		{
			uint8_t pad_78[0x88];
			uint16_t shade_arguments;    /* 48E8 */
			uint8_t shade_new_level;    /* 48EA */
			uint8_t pad_79[0x3];
			uint8_t shade_vitality_over;    /* 48EE */
		};
		struct
		{
			uint8_t pad_80[0x88];
			uint8_t shade_vitality_step;    /* 48E8 */
			uint8_t shade_effect_row;    /* 48E9 */
		};
		/* boxes_overlap */
		struct
		{
			uint8_t pad_81[0x94];
			int16_t box_x_offset;    /* 48F4 */
			uint16_t box_distance;    /* 48F6 */
		};
		/* brighten_colour, darken_colour */
		struct
		{
			uint8_t pad_82[0x88];
			uint16_t fade_steps;    /* 48E8 */
			uint16_t fade_colour;    /* 48EA */
		};
		struct
		{
			uint8_t pad_83[0x88];
			uint8_t fade_steps_high;    /* 48E8 */
			uint8_t fade_steps_low;    /* 48E9 */
			uint8_t fade_colour_high;    /* 48EA */
			uint8_t fade_colour_low;    /* 48EB */
		};
		/* burns_breakout_break_wall */
		struct
		{
			uint8_t pad_84[0x90];
			uint8_t wall_rows_left;    /* 48F0 */
			uint8_t wall_tiles_left;    /* 48F1 */
		};
		/* burns_held_part_run */
		struct
		{
			uint8_t pad_85[0x90];
			int16_t held_part_dx;    /* 48F0 */
		};
		/* burns_robot_decide, burns_robot_start_attack */
		struct
		{
			uint8_t pad_86[0x90];
			uint8_t chosen_attack;    /* 48F0 */
		};
		/* burns_robot_fire_shot */
		struct
		{
			uint8_t pad_87[0x90];
			int16_t shot_speed;    /* 48F0 */
		};
		/* burns_robot_lob_throw */
		struct
		{
			uint8_t pad_88[0x92];
			int16_t lob_speed;    /* 48F2 */
		};
		/* burns_robot_place_part */
		struct
		{
			uint8_t pad_89[0x88];
			int8_t placed_part_number;    /* 48E8 */
			uint8_t pad_90[0x1];
			int16_t part_dx;    /* 48EA */
		};
		struct
		{
			uint8_t pad_91[0x8B];
			uint8_t part_dx_low;    /* 48EB */
		};
		/* burns_robot_run */
		struct
		{
			uint8_t pad_92[0x90];
			int16_t wall_probe_dx;    /* 48F0 */
		};
		/* burns_robot_run, floor */
		struct
		{
			uint8_t pad_93[0x98];
			int16_t floor_probe_dx;    /* 48F8 */
			int16_t floor_probe_dy;    /* 48FA */
		};
		/* burns_robot_walk_to_maggie */
		struct
		{
			uint8_t pad_94[0x90];
			int16_t stagger_speed;    /* 48F0 */
		};
		/* camera */
		struct
		{
			uint8_t pad_95[0x90];
			int16_t camera_scaled_move;    /* 48F0 */
			uint8_t pad_96[0xC];
			uint8_t camera_entry_advance;    /* 48FE */
		};
		/* camera, layer_scroll_move */
		struct
		{
			uint8_t pad_97[0x92];
			int16_t layer_move_x;    /* 48F2 */
			int16_t layer_move_y;    /* 48F4 */
		};
		/* cap_fall_and_land, dreamland_boss_fall */
		struct
		{
			uint8_t pad_98[0x88];
			uint16_t land_at_height;    /* 48E8 */
		};
		/* carried_obstacle_check_floor, robot_scrap_keep_on_floor, throwable_follow_floor */
		struct
		{
			uint8_t pad_99[0x90];
			uint8_t thrown_cell_here;    /* 48F0 */
			uint8_t thrown_cell_ahead;    /* 48F1 */
			uint8_t thrown_cell_priority;    /* 48F2 */
		};
		/* cemetery_scroll_slow_down */
		struct
		{
			uint8_t pad_100[0x90];
			uint8_t cemetery_floor_rows_left;    /* 48F0 */
			uint8_t cemetery_floor_cells_left;    /* 48F1 */
		};
		/* chain_link_offset */
		struct
		{
			uint8_t pad_101[0x88];
			uint8_t chain_link_dx_high;    /* 48E8 */
			uint8_t chain_link_dx_low;    /* 48E9 */
			uint8_t chain_link_dz_high;    /* 48EA */
			uint8_t chain_link_dz_low;    /* 48EB */
			uint16_t chain_direction_and_distance;    /* 48EC */
			uint8_t pad_102[0x1];
			uint8_t chain_quarter_direction;    /* 48EF */
		};
		struct
		{
			uint8_t pad_103[0x8C];
			uint8_t chain_direction;    /* 48EC */
			uint8_t chain_distance;    /* 48ED */
		};
		/* chain_link_offset, dreamland_boss_chain_lead */
		struct
		{
			uint8_t pad_104[0x88];
			int16_t chain_link_dx;    /* 48E8 */
			int16_t chain_link_dz;    /* 48EA */
		};
		/* charging_scenery_start, moes_street_scenery_dropper_start, platform_scenery */
		struct
		{
			uint8_t pad_105[0x90];
			uint8_t scenery_floor_column;    /* 48F0 */
		};
		/* check_floor */
		struct
		{
			uint8_t pad_106[0x90];
			uint8_t floor_cell_here;    /* 48F0 */
			uint8_t floor_cell_ahead;    /* 48F1 */
			uint8_t floor_cell_probe;    /* 48F2 */
		};
		/* check_hits_with_enemies, collide_players_with_enemies */
		struct
		{
			uint8_t pad_107[0x91];
			uint8_t hit_check_enemies_left;    /* 48F1 */
		};
		/* check_skip */
		struct
		{
			uint8_t pad_108[0x90];
			uint8_t skip_player;    /* 48F0 */
		};
		/* clear_child_objects, clear_enemy_objects, clear_list_1_objects */
		struct
		{
			uint8_t pad_109[0x88];
			uint8_t cleared_objects_left;    /* 48E8 */
			uint8_t cleared_object_words_left;    /* 48E9 */
		};
		/* clear_object_sprites */
		struct
		{
			uint8_t pad_110[0x88];
			uint8_t clear_slots_left;    /* 48E8 */
		};
		/* clear_objects */
		struct
		{
			uint8_t pad_111[0x88];
			uint8_t cleared_words_left;    /* 48E8 */
		};
		/* cloud_devil_steer, flying_saxophone_steer */
		struct
		{
			uint8_t pad_112[0x90];
			int8_t steer_dy_high;    /* 48F0 */
		};
		/* collide_players_with_child_objects */
		struct
		{
			uint8_t pad_113[0x93];
			uint8_t hit_check_children_left;    /* 48F3 */
		};
		/* collide_players_with_child_objects, collide_players_with_enemies, collide_players_with_list_1_objects, collide_players_with_players */
		struct
		{
			uint8_t pad_114[0x90];
			uint8_t hit_check_players_left;    /* 48F0 */
		};
		/* collide_players_with_list_1_objects, unused_collide_with_list_1_objects */
		struct
		{
			uint8_t pad_115[0x92];
			uint8_t hit_check_list_1_left;    /* 48F2 */
		};
		/* demo */
		struct
		{
			uint8_t pad_116[0x90];
			uint8_t demo_player;    /* 48F0 */
			uint8_t demo_player_bits;    /* 48F1 */
		};
		/* descent_balloon_release, fat_goon_jump_in_jump, fat_goon_reach, fat_goon_walk_in_steps, fireman_goon, goon_balloon_set_up, goon_follow_floor, goon_hat_floor_priority, goon_reach_floor_level, goon_walk_in_set_up, goon_walk_up_reach_floor, hat_goon_jump_in_fly, stage_8_boss_move, stage_boss_follow_floor, umbrella_goon_float_down_set_up, zombie_setup */
		struct
		{
			uint8_t pad_117[0x90];
			uint8_t priority_bits;    /* 48F0 */
		};
		/* direction_to */
		struct
		{
			uint8_t pad_118[0x88];
			uint16_t direction_dx;    /* 48E8 */
			uint16_t direction_dy;    /* 48EA */
			int8_t direction_dx_sign;    /* 48EC */
			int8_t direction_dy_sign;    /* 48ED */
		};
		struct
		{
			uint8_t pad_119[0x88];
			uint8_t direction_dx_high;    /* 48E8 */
			uint8_t direction_dx_low;    /* 48E9 */
			uint8_t direction_dy_high;    /* 48EA */
			uint8_t direction_dy_low;    /* 48EB */
		};
		/* draw_map_column, draw_map_row, fill_floor_map_column, fill_floor_map_row, find_layer_column, find_layer_row */
		struct
		{
			uint8_t pad_120[0x98];
			uint16_t map_draw_scroll;    /* 48F8 */
		};
		/* draw_map_column, fill_floor_map_column */
		struct
		{
			uint8_t pad_121[0x90];
			uint8_t map_column_blocks_left;    /* 48F0 */
			uint8_t block_tile_column;    /* 48F1 */
			uint16_t column_map_cell;    /* 48F2 */
		};
		/* draw_map_row, fill_floor_map_row */
		struct
		{
			uint8_t pad_122[0x90];
			uint8_t block_tile_row;    /* 48F0 */
			uint8_t map_row_blocks_left;    /* 48F1 */
			uint8_t pad_123[0x2];
			uint16_t map_next_scroll;    /* 48F4 */
		};
		/* draw_map_row, fill_floor_map_row, find_layer_row */
		struct
		{
			uint8_t pad_124[0x9C];
			uint16_t map_strip_step;    /* 48FC */
		};
		/* draw_object */
		struct
		{
			uint8_t pad_125[0x91];
			uint8_t frame_marked;    /* 48F1 */
			uint8_t pad_126[0x4];
			uint8_t drawn_animation_flags;    /* 48F6 */
		};
		/* draw_object, write_object_sprites */
		struct
		{
			uint8_t pad_127[0x92];
			int8_t frame_sprites_left;    /* 48F2 */
			uint8_t sprite_slot;    /* 48F3 */
			uint8_t frame_attributes;    /* 48F4 */
			uint8_t pad_128[0x2];
			uint8_t draw_shadow_sprite;    /* 48F7 */
		};
		/* draw_tile_picture */
		struct
		{
			uint8_t pad_129[0x90];
			uint8_t picture_width;    /* 48F0 */
			uint8_t picture_columns_left;    /* 48F1 */
			uint8_t picture_rows_left;    /* 48F2 */
			uint8_t picture_colour;    /* 48F3 */
			uint8_t picture_blank;    /* 48F4 */
		};
		/* dreamland_boss_chain_head_choose_lash */
		struct
		{
			uint8_t pad_130[0x90];
			uint8_t lash_number;    /* 48F0 */
		};
		/* dreamland_boss_chain_head_follow_path */
		struct
		{
			uint8_t pad_131[0x91];
			uint8_t path_distance;    /* 48F1 */
		};
		/* dreamland_boss_chain_setup */
		struct
		{
			uint8_t pad_132[0x92];
			uint16_t chain_head_link;    /* 48F2 */
			uint8_t chain_pieces_left;    /* 48F4 */
		};
		/* dreamland_boss_chain_shift_offset */
		struct
		{
			uint8_t pad_133[0x90];
			uint16_t chain_offset_biased;    /* 48F0 */
		};
		/* eeprom */
		struct
		{
			uint8_t pad_134[0x90];
			uint16_t eeprom_total;    /* 48F0 */
			uint8_t eeprom_sum_address;    /* 48F2 */
		};
		struct
		{
			uint8_t pad_135[0x90];
			uint8_t eeprom_total_high;    /* 48F0 */
			uint8_t eeprom_total_low;    /* 48F1 */
		};
		/* end_game */
		struct
		{
			uint8_t pad_136[0x90];
			uint8_t players_going_on;    /* 48F0 */
		};
		/* enemy_look_at_target */
		struct
		{
			uint8_t pad_137[0x90];
			uint8_t target_left_bit;    /* 48F0 */
		};
		/* enemy_target_nearest_player, find_nearest_player */
		struct
		{
			uint8_t pad_138[0x8C];
			uint16_t nearest_player_distance;    /* 48EC */
		};
		/* enemy_think */
		struct
		{
			uint8_t pad_139[0x90];
			uint16_t previous_target;    /* 48F0 */
		};
		/* fat_goon_grab, goon_grab_try, zombie_grab_reach */
		struct
		{
			uint8_t pad_140[0x90];
			uint8_t grab_facing;    /* 48F0 */
		};
		/* fat_goon_reach, fat_goon_walk_in_steps, goon_follow_floor, goon_reach_floor_level, goon_walk_up_reach_floor */
		struct
		{
			uint8_t pad_141[0x91];
			uint8_t cell_seen;    /* 48F1 */
		};
		/* fill_floor_map_column, fill_floor_map_row, find_layer_column, find_layer_row */
		struct
		{
			uint8_t pad_142[0x9A];
			uint16_t floor_map_place;    /* 48FA */
		};
		/* find_free_object_from_4d40, take_free_object */
		struct
		{
			uint8_t pad_143[0x88];
			uint16_t free_slot_sprites;    /* 48E8 */
		};
		/* find_layer_a_block, find_layer_b_block, find_map_block */
		struct
		{
			uint8_t pad_144[0x9E];
			uint16_t map_block;    /* 48FE */
		};
		/* find_layer_column */
		struct
		{
			uint8_t pad_145[0x9C];
			uint16_t map_column_cell;    /* 48FC */
		};
		/* find_layer_column, find_layer_row */
		struct
		{
			uint8_t pad_146[0x90];
			uint16_t map_place_offset;    /* 48F0 */
		};
		/* find_layer_column, find_layer_row, find_map_block */
		struct
		{
			uint8_t pad_147[0x88];
			uint8_t map_layer;    /* 48E8 */
		};
		/* find_nearest_player */
		struct
		{
			uint8_t pad_148[0x8C];
			uint8_t nearest_player_distance_high;    /* 48EC */
		};
		/* floor */
		struct
		{
			uint8_t pad_149[0x89];
			int8_t floor_offset_x_pixels;    /* 48E9 */
			uint8_t floor_offset_x_fraction;    /* 48EA */
			uint8_t pad_150[0x2];
			int8_t floor_offset_y_pixels;    /* 48ED */
			uint8_t floor_offset_y_fraction;    /* 48EE */
		};
		/* floor, floor_cell_at */
		struct
		{
			uint8_t pad_151[0x89];
			int16_t floor_offset_x;    /* 48E9 */
			uint8_t pad_152[0x2];
			int16_t floor_offset_y;    /* 48ED */
		};
		/* floor_blocker_write_cells, moes_street_scenery_dropper_write_floor, obstacle_raise_floor, obstacle_restore_floor, platform_scenery, scenery_block_floor */
		struct
		{
			uint8_t pad_153[0x94];
			uint8_t floor_columns_left;    /* 48F4 */
		};
		/* floor_cell_at */
		struct
		{
			uint8_t pad_154[0x88];
			uint16_t floor_cell_column;    /* 48E8 */
			uint8_t pad_155[0x2];
			uint16_t floor_place_y;    /* 48EC */
		};
		struct
		{
			uint8_t pad_156[0x88];
			uint8_t floor_offset_x_sign;    /* 48E8 */
			uint8_t floor_cell_column_low;    /* 48E9 */
			uint8_t pad_157[0x2];
			uint8_t floor_offset_y_sign;    /* 48EC */
		};
		/* football_player_run, football_player_start_charge */
		struct
		{
			uint8_t pad_158[0x90];
			uint8_t players_share;    /* 48F0 */
		};
		/* game_finish */
		struct
		{
			uint8_t pad_159[0x90];
			uint8_t finish_scores_left;    /* 48F0 */
		};
		/* game_start_draw_portraits */
		struct
		{
			uint8_t pad_160[0x90];
			uint8_t portrait_number;    /* 48F0 */
			uint8_t portrait_columns_left;    /* 48F1 */
			uint8_t portrait_rows_left;    /* 48F2 */
		};
		/* game_start_join_players */
		struct
		{
			uint8_t pad_161[0x90];
			uint8_t join_bit_or_slots;    /* 48F0 */
			uint8_t join_slot_bit;    /* 48F1 */
		};
		/* game_start_portraits */
		struct
		{
			uint8_t pad_162[0x91];
			uint8_t portrait_players_left;    /* 48F1 */
		};
		/* game_start_portraits, game_start_run_portraits */
		struct
		{
			uint8_t pad_163[0x90];
			uint8_t portrait_player_bit;    /* 48F0 */
		};
		/* give_hit */
		struct
		{
			uint8_t pad_164[0x88];
			uint8_t hit_damage;    /* 48E8 */
		};
		/* heavy_obstacle_update, obstacle_update */
		struct
		{
			uint8_t pad_165[0x90];
			uint8_t points_player_bits;    /* 48F0 */
		};
		/* high_score_rank */
		struct
		{
			uint8_t pad_166[0x88];
			uint16_t ranked_score;    /* 48E8 */
			uint8_t high_score_place_found;    /* 48EA */
		};
		/* high_scores_print_entries */
		struct
		{
			uint8_t pad_167[0x90];
			uint8_t table_place;    /* 48F0 */
			uint8_t table_entries_left;    /* 48F1 */
			uint8_t table_characters_left;    /* 48F2 */
			uint8_t table_digit_shown;    /* 48F3 */
		};
		/* high_scores_print_entries, name_entry_edit_initials, name_entry_set_up, name_entry_type_initials, put_sprite */
		struct
		{
			uint8_t pad_168[0x98];
			uint16_t sprite_text_x;    /* 48F8 */
		};
		/* high_scores_print_entries, name_entry_set_up, name_entry_type_initials, put_sprite */
		struct
		{
			uint8_t pad_169[0x9A];
			uint16_t sprite_text_y;    /* 48FA */
		};
		/* high_scores_wave_out */
		struct
		{
			uint8_t pad_170[0x90];
			uint8_t wave_lines_left;    /* 48F0 */
			uint8_t table_wave_offset;    /* 48F1 */
		};
		/* insert_high_score */
		struct
		{
			uint8_t pad_171[0x88];
			int8_t new_high_score_place;    /* 48E8 */
			int8_t high_score_moved_place;    /* 48E9 */
			uint8_t high_score_words_left;    /* 48EA */
		};
		/* insert_high_score, name_entry_save, player_join */
		struct
		{
			uint8_t pad_172[0x90];
			uint16_t new_high_score;    /* 48F0 */
		};
		/* krusty_balloon_keep_in_arena_x, stage_7_boss_keep_in_x, wrestler_keep_in_area */
		struct
		{
			uint8_t pad_173[0x90];
			uint16_t area_next_x;    /* 48F0 */
			uint8_t area_next_x_fraction;    /* 48F2 */
		};
		struct
		{
			uint8_t pad_174[0x91];
			uint16_t area_next_stage_x_low;    /* 48F1 */
		};
		/* krusty_balloon_keep_in_arena_y */
		struct
		{
			uint8_t pad_175[0x90];
			uint16_t area_next_y;    /* 48F0 */
			uint8_t area_next_y_fraction;    /* 48F2 */
		};
		struct
		{
			uint8_t pad_176[0x91];
			uint16_t area_next_screen_y_low;    /* 48F1 */
		};
		/* layer_scroll_move */
		struct
		{
			uint8_t pad_177[0x92];
			int8_t layer_move_x_high;    /* 48F2 */
			uint8_t pad_178[0x1];
			int8_t layer_move_y_high;    /* 48F4 */
		};
		/* load_palettes */
		struct
		{
			uint8_t pad_179[0x88];
			uint8_t palettes_to_load;    /* 48E8 */
			uint8_t palette_colours_left;    /* 48E9 */
		};
		/* move_objects */
		struct
		{
			uint8_t pad_180[0x90];
			int16_t camera_move_x;    /* 48F0 */
			int16_t camera_move_y;    /* 48F2 */
			uint8_t pad_181[0x2];
			uint8_t move_slots_left;    /* 48F6 */
			uint8_t pad_182[0x5];
			int16_t sprite_move;    /* 48FC */
			int16_t shadow_move_y;    /* 48FE */
		};
		/* name_entry_edit_initials */
		struct
		{
			uint8_t pad_183[0x91];
			uint8_t initials_left;    /* 48F1 */
		};
		/* name_entry_edit_initials, name_entry_set_up */
		struct
		{
			uint8_t pad_184[0x9C];
			uint16_t entry_player_record;    /* 48FC */
		};
		/* name_entry_rank_players */
		struct
		{
			uint8_t pad_185[0x88];
			uint8_t rank_place;    /* 48E8 */
			uint8_t rank_other_place;    /* 48E9 */
			uint16_t rank_other_score;    /* 48EA */
		};
		/* name_entry_save, player_join */
		struct
		{
			uint8_t pad_186[0x90];
			uint8_t new_high_score_initial_1;    /* 48F0 */
			uint8_t new_high_score_initial_2;    /* 48F1 */
			uint8_t new_high_score_initial_3;    /* 48F2 */
			uint16_t new_high_score_points;    /* 48F3 */
			uint8_t new_high_score_player;    /* 48F5 */
		};
		/* name_entry_set_up */
		struct
		{
			uint8_t pad_187[0x91];
			uint8_t entry_digit_state;    /* 48F1 */
			uint16_t maggie_x_offset;    /* 48F2 */
			uint8_t players_ranked;    /* 48F4 */
			uint8_t pad_188[0x9];
			uint16_t entry_score;    /* 48FE */
		};
		/* name_entry_set_up, name_entry_type_initials */
		struct
		{
			uint8_t pad_189[0x90];
			uint8_t entry_player;    /* 48F0 */
		};
		/* obstacle_raise_floor */
		struct
		{
			uint8_t pad_190[0x95];
			uint8_t floor_raise_steps;    /* 48F5 */
		};
		/* obstacle_rebound_fall */
		struct
		{
			uint8_t pad_191[0x90];
			int8_t rebound_x_speed_high;    /* 48F0 */
		};
		/* orbit_offset */
		struct
		{
			uint8_t pad_192[0x88];
			uint8_t orbit_x_offset_high;    /* 48E8 */
			uint8_t orbit_x_offset_low;    /* 48E9 */
			uint8_t orbit_y_offset_high;    /* 48EA */
			uint8_t orbit_y_offset_low;    /* 48EB */
			uint16_t orbit_angle_and_radius;    /* 48EC */
			uint8_t pad_193[0x1];
			uint8_t orbit_quarter_angle;    /* 48EF */
		};
		struct
		{
			uint8_t pad_194[0x8C];
			uint8_t orbit_angle;    /* 48EC */
			uint8_t orbit_radius;    /* 48ED */
		};
		/* orbit_offset, teacup_goon */
		struct
		{
			uint8_t pad_195[0x88];
			int16_t orbit_x_offset;    /* 48E8 */
			int16_t orbit_y_offset;    /* 48EA */
		};
		/* palette_effect */
		struct
		{
			uint8_t pad_196[0x90];
			uint8_t palette_effect_colours_left;    /* 48F0 */
		};
		/* palette_job */
		struct
		{
			uint8_t pad_197[0x90];
			uint8_t palette_fade_brightens;    /* 48F0 */
			uint8_t palette_fade_colours_left;    /* 48F1 */
		};
		/* palette_job_clear */
		struct
		{
			uint8_t pad_198[0x90];
			uint8_t palette_clear_range;    /* 48F0 */
			uint8_t palette_clear_bits;    /* 48F1 */
		};
		/* palette_job_load_sets */
		struct
		{
			uint8_t pad_199[0x90];
			uint8_t palette_loads_wanted;    /* 48F0 */
			uint8_t palette_loads_left;    /* 48F1 */
		};
		/* place_child_object */
		struct
		{
			uint8_t pad_200[0x88];
			int16_t child_dx;    /* 48E8 */
		};
		/* player_check_motion */
		struct
		{
			uint8_t pad_201[0x98];
			int16_t player_x_limit;    /* 48F8 */
		};
		/* player_check_motion, player_floor_against_height */
		struct
		{
			uint8_t pad_202[0x92];
			uint8_t player_floor_priority;    /* 48F2 */
		};
		/* player_check_screen_edges */
		struct
		{
			uint8_t pad_203[0x90];
			uint8_t edge_floor_priority;    /* 48F0 */
			uint8_t pad_204[0x7];
			int16_t screen_left_edge;    /* 48F8 */
			int16_t screen_right_edge;    /* 48FA */
		};
		/* player_find_entry_floor */
		struct
		{
			uint8_t pad_205[0x92];
			uint8_t entry_places_left;    /* 48F2 */
		};
		/* player_find_entry_floor, player_run, player_start_jump_in */
		struct
		{
			uint8_t pad_206[0x93];
			int8_t entry_floor_height;    /* 48F3 */
		};
		/* player_next_height_against_floor */
		struct
		{
			uint8_t pad_207[0x92];
			int8_t z_speed_sign;    /* 48F2 */
		};
		/* player_run, player_start_drop_in */
		struct
		{
			uint8_t pad_208[0x91];
			uint8_t entry_tries_left;    /* 48F1 */
		};
		/* player_team */
		struct
		{
			uint8_t pad_209[0x92];
			uint8_t team_animation_base;    /* 48F2 */
		};
		/* player_team_walk */
		struct
		{
			uint8_t pad_210[0x90];
			uint8_t team_attack_pressed;    /* 48F0 */
		};
		/* player_walk */
		struct
		{
			uint8_t pad_211[0x93];
			uint8_t walk_facing;    /* 48F3 */
		};
		/* players_update_second_sprites */
		struct
		{
			uint8_t pad_212[0x90];
			uint8_t second_sprites_left;    /* 48F0 */
		};
		/* post_bonus_2_scene_show, stage_end_show_players */
		struct
		{
			uint8_t pad_213[0x90];
			uint8_t shown_player;    /* 48F0 */
			uint8_t shown_player_bit;    /* 48F1 */
		};
		/* print_game_text */
		struct
		{
			uint8_t pad_214[0x88];
			uint8_t game_text_colour;    /* 48E8 */
		};
		/* print_sprite_letter, put_sprite, unused_print_sprite_code */
		struct
		{
			uint8_t pad_215[0x88];
			uint16_t sprite_text_code;    /* 48E8 */
		};
		/* request */
		struct
		{
			uint8_t pad_216[0x8A];
			uint8_t palette_request_saved_bank;    /* 48EA */
		};
		/* request, request_palette_fade, request_white_flash */
		struct
		{
			uint8_t pad_217[0x88];
			uint16_t palette_request_word;    /* 48E8 */
		};
		struct
		{
			uint8_t pad_218[0x88];
			uint8_t palette_request_bits;    /* 48E8 */
			uint8_t palette_request_argument;    /* 48E9 */
		};
		/* request_palette_fade */
		struct
		{
			uint8_t pad_219[0x8A];
			uint16_t palette_fade_ranges;    /* 48EA */
		};
		struct
		{
			uint8_t pad_220[0x8A];
			uint8_t palette_fade_ranges_high;    /* 48EA */
			uint8_t palette_fade_ranges_low;    /* 48EB */
		};
		/* request_white_flash */
		struct
		{
			uint8_t pad_221[0x8A];
			uint16_t white_flash_priorities;    /* 48EA */
		};
		struct
		{
			uint8_t pad_222[0x8A];
			uint8_t white_flash_priorities_high;    /* 48EA */
			uint8_t white_flash_priorities_low;    /* 48EB */
		};
		/* robot_put_in_pieces */
		struct
		{
			uint8_t pad_223[0x94];
			uint8_t robot_pieces_left;    /* 48F4 */
		};
		/* scaled_sine_from_table, walk_sine_from_table */
		struct
		{
			uint8_t pad_224[0x8C];
			int8_t sine_direction;    /* 48EC */
		};
		/* set_object_priority, set_step_sprite_priority */
		struct
		{
			uint8_t pad_225[0x9A];
			uint8_t step_sprite_priority;    /* 48FA */
		};
		/* set_object_priority, write_object_sprites, write_shadow_sprite */
		struct
		{
			uint8_t pad_226[0x9B];
			uint8_t object_sprite_priority;    /* 48FB */
		};
		/* shaking_scenery_drop_food */
		struct
		{
			uint8_t pad_227[0x90];
			uint8_t food_state;    /* 48F0 */
		};
		/* sort_objects_by_depth */
		struct
		{
			uint8_t pad_228[0x90];
			uint8_t depth_rows_left;    /* 48F0 */
			uint8_t next_sprite_number;    /* 48F1 */
			uint8_t sort_slots_left;    /* 48F2 */
		};
		/* stage_2_end_players_look_around, stage_2_end_put_players, stage_end_put_jumpers */
		struct
		{
			uint8_t pad_229[0x90];
			uint8_t scene_player_bit;    /* 48F0 */
			uint8_t scene_player;    /* 48F1 */
		};
		/* stage_3_boss_move, stage_boss_turn_toward */
		struct
		{
			uint8_t pad_230[0x90];
			uint8_t turning_direction;    /* 48F0 */
		};
		/* stage_7_boss_keep_in_y */
		struct
		{
			uint8_t pad_231[0x90];
			uint8_t area_next_y_high;    /* 48F0 */
			uint16_t area_next_y_low;    /* 48F1 */
		};
		struct
		{
			uint8_t pad_232[0x91];
			uint8_t area_next_y_pixels;    /* 48F1 */
		};
		/* stage_7_boss_order_throws */
		struct
		{
			uint8_t pad_233[0x90];
			uint8_t throw_helper;    /* 48F0 */
			uint8_t helper_throws_left;    /* 48F1 */
		};
		/* stage_7_boss_put_in */
		struct
		{
			uint8_t pad_234[0x90];
			uint8_t boss_helper_number;    /* 48F0 */
		};
		/* stage_7_end_board, stage_7_end_take_off, stage_8_start_show */
		struct
		{
			uint8_t pad_235[0x90];
			uint8_t scene_riders_left;    /* 48F0 */
			uint8_t rider_bits;    /* 48F1 */
		};
		/* stage_7_end_move_riders, stage_7_end_zoom_riders, stage_8_start_descend, stage_8_start_stop */
		struct
		{
			uint8_t pad_236[0x90];
			uint8_t scene_objects_left;    /* 48F0 */
		};
		/* stage_7_scene_lift */
		struct
		{
			uint8_t pad_237[0x90];
			uint8_t lift_items_left;    /* 48F0 */
		};
		/* stage_7_scene_move_chain, stage_7_scene_put_chain */
		struct
		{
			uint8_t pad_238[0x90];
			uint8_t chain_links_left;    /* 48F0 */
		};
		/* stage_7_scene_put_chain */
		struct
		{
			uint8_t pad_239[0x9A];
			uint16_t chain_last_link;    /* 48FA */
		};
		/* stage_7_scene_set_up */
		struct
		{
			uint8_t pad_240[0x90];
			int16_t scene_x_offset;    /* 48F0 */
		};
		/* stage_8_boss_bomb_throw */
		struct
		{
			uint8_t pad_241[0x90];
			int8_t bomb_spread;    /* 48F0 */
			uint8_t pad_242[0x7];
			int16_t bomb_distance;    /* 48F8 */
		};
		/* stage_8_boss_run_around, stage_8_boss_throw */
		struct
		{
			uint8_t pad_243[0x90];
			uint8_t bombs_left;    /* 48F0 */
		};
		/* stage_8_end_reunion */
		struct
		{
			uint8_t pad_244[0x90];
			uint8_t reunion_player;    /* 48F0 */
			uint8_t reunion_player_bits;    /* 48F1 */
			uint8_t pad_245[0x6];
			uint16_t reunion_standing_x;    /* 48F8 */
			uint16_t reunion_walker_x;    /* 48FA */
			uint16_t reunion_walker_stop_offset;    /* 48FC */
		};
		/* stage_8_start_show */
		struct
		{
			uint8_t pad_246[0x92];
			uint8_t rider_kind;    /* 48F2 */
		};
		/* stage_end_put_jumpers */
		struct
		{
			uint8_t pad_247[0x92];
			uint8_t jumper_order;    /* 48F2 */
		};
		/* start_object_from_setup */
		struct
		{
			uint8_t pad_248[0x90];
			uint8_t setup_attributes;    /* 48F0 */
		};
		/* story */
		struct
		{
			uint8_t pad_249[0x90];
			uint8_t story_players_left;    /* 48F0 */
			uint8_t story_player_bits;    /* 48F1 */
		};
		/* story_actor_place_players */
		struct
		{
			uint8_t pad_250[0x98];
			uint16_t place_players_x;    /* 48F8 */
			uint16_t place_players_y;    /* 48FA */
		};
		/* story_actor_run */
		struct
		{
			uint8_t pad_251[0x98];
			uint16_t actor_reach;    /* 48F8 */
			uint16_t actor_reach_centre_x;    /* 48FA */
		};
		/* teacup_goon */
		struct
		{
			uint8_t pad_252[0x90];
			uint8_t ride_parts_left;    /* 48F0 */
			uint8_t ride_part_angle;    /* 48F1 */
		};
		/* test_options_open, test_print_coinage */
		struct
		{
			uint8_t pad_253[0x90];
			uint8_t test_coinage_line;    /* 48F0 */
		};
		/* unused_print_sprite_code */
		struct
		{
			uint8_t pad_254[0x8A];
			uint8_t sprite_code_index;    /* 48EA */
		};
		/* unused_show_debug_values */
		struct
		{
			uint8_t pad_255[0x90];
			uint16_t debug_value;    /* 48F0 */
		};
		struct
		{
			uint8_t pad_256[0x90];
			uint8_t debug_value_high;    /* 48F0 */
			uint8_t debug_value_low;    /* 48F1 */
		};
		/* unused_take_floor_height_and_priority, unused_take_floor_priority */
		struct
		{
			uint8_t pad_257[0x88];
			uint8_t floor_priority_bits;    /* 48E8 */
		};
		/* wave_sine */
		struct
		{
			uint8_t pad_258[0x88];
			uint8_t wave_sine_angle;    /* 48E8 */
			uint8_t wave_sine_size;    /* 48E9 */
			uint8_t wave_sine_quarter;    /* 48EA */
			uint8_t pad_259[0x1];
			int16_t wave_sine_value;    /* 48EC */
		};
		struct
		{
			uint8_t pad_260[0x8C];
			uint8_t wave_sine_high;    /* 48EC */
			uint8_t wave_sine_low;    /* 48ED */
		};
		/* wrestler_approach */
		struct
		{
			uint8_t pad_261[0x90];
			uint8_t attack_roll;    /* 48F0 */
		};
		/* write_object_sprites */
		struct
		{
			uint8_t pad_262[0x89];
			uint16_t zoomed_object;    /* 48E9 */
			uint8_t zoom_offset;    /* 48EB */
			uint8_t pad_263[0x4];
			uint8_t zoom_offset_negative;    /* 48F0 */
			uint8_t pad_264[0x4];
			uint8_t sprite_flipped;    /* 48F5 */
			uint8_t pad_265[0x8];
			uint16_t zoomed_offset;    /* 48FE */
		};
	};
	uint16_t sound_queue_write;    /* 4900 */
	uint16_t sound_queue_read;    /* 4902 */
	uint16_t sound_queue[30];    /* 4904 */
	uint16_t job_queue_write;    /* 4940 */
	uint16_t job_queue_read;    /* 4942 */
	uint16_t job_queue[30];    /* 4944 */
	uint8_t high_scores[80];    /* 4980 */
	union
	{
		uint16_t marge_lives;    /* 49D0 */
		uint8_t player_variables;    /* 49D0 */
	};
	uint8_t pad_266[0x1];
	uint8_t marge_entry_status;    /* 49D3 */
	uint16_t marge_score;    /* 49D4 */
	uint8_t marge_grab_hints;    /* 49D6 */
	uint8_t marge_state;    /* 49D7 */
	uint16_t homer_lives;    /* 49D8 */
	uint8_t pad_267[0x1];
	uint8_t homer_entry_status;    /* 49DB */
	uint16_t homer_score;    /* 49DC */
	uint8_t homer_grab_hints;    /* 49DE */
	uint8_t homer_state;    /* 49DF */
	uint16_t bart_lives;    /* 49E0 */
	uint8_t pad_268[0x1];
	uint8_t bart_entry_status;    /* 49E3 */
	uint16_t bart_score;    /* 49E4 */
	uint8_t bart_grab_hints;    /* 49E6 */
	uint8_t bart_state;    /* 49E7 */
	uint16_t lisa_lives;    /* 49E8 */
	uint8_t pad_269[0x1];
	uint8_t lisa_entry_status;    /* 49EB */
	uint16_t lisa_score;    /* 49EC */
	uint8_t lisa_grab_hints;    /* 49EE */
	uint8_t lisa_state;    /* 49EF */
	uint8_t marge_play_status;    /* 49F0 */
	uint8_t homer_play_status;    /* 49F1 */
	uint8_t bart_play_status;    /* 49F2 */
	uint8_t lisa_play_status;    /* 49F3 */
	uint8_t pad_270[0xE];
	uint8_t marge_gauge_step;    /* 4A02 */
	uint8_t marge_gauge_delay;    /* 4A03 */
	uint16_t unused_marge_word_2;    /* 4A04 */
	uint8_t unused_marge_byte;    /* 4A06 */
	uint8_t pad_271[0x2];
	uint8_t homer_gauge_step;    /* 4A09 */
	uint8_t homer_gauge_delay;    /* 4A0A */
	uint16_t unused_homer_word_2;    /* 4A0B */
	uint8_t unused_homer_byte;    /* 4A0D */
	uint8_t pad_272[0x2];
	uint8_t bart_gauge_step;    /* 4A10 */
	uint8_t bart_gauge_delay;    /* 4A11 */
	uint16_t unused_bart_word_2;    /* 4A12 */
	uint8_t unused_bart_byte;    /* 4A14 */
	uint8_t pad_273[0x2];
	uint8_t lisa_gauge_step;    /* 4A17 */
	uint8_t lisa_gauge_delay;    /* 4A18 */
	uint16_t unused_lisa_word_2;    /* 4A19 */
	uint8_t unused_lisa_byte;    /* 4A1B */
	uint8_t continue_seconds;    /* 4A1C */
	uint8_t continue_player;    /* 4A1D */
	uint8_t pad_274[0x3];
	uint8_t continue_seconds_heard;    /* 4A21 */
	uint8_t continue_frames;    /* 4A22 */
	uint8_t pad_275[0x1D];
	struct object objects[33];    /* 4A40 */
	uint8_t pad_276[0x160];
	union
	{
		uint8_t demo_variables[256];    /* 5800 */
		struct
		{
			uint16_t demo_frames;    /* 5800 */
			uint8_t pad_277[0x11];
			uint8_t marge_demo_controls;    /* 5813 */
			uint8_t pad_278[0xF];
			uint8_t homer_demo_controls;    /* 5823 */
			uint8_t pad_279[0xF];
			uint8_t bart_demo_controls;    /* 5833 */
			uint8_t pad_280[0xF];
			uint8_t lisa_demo_controls;    /* 5843 */
		};
	};
	union
	{
		uint8_t test_mode_variables[240];    /* 5900 */
		struct
		{
			uint8_t pad_281[0x8];
			uint8_t test_page;    /* 5908 */
			uint8_t test_page_step;    /* 5909 */
			int8_t test_menu_length;    /* 590A */
			uint16_t test_menu_cursor_variable;    /* 590B */
			uint16_t test_menu_lines;    /* 590D */
			uint8_t pad_282[0x3];
			uint8_t test_check_cursor;    /* 5912 */
			uint8_t test_cursor;    /* 5913 */
			uint8_t test_cursor_repeat;    /* 5914 */
			uint8_t pad_283[0x5];
			uint8_t test_print_down;    /* 591A */
			uint8_t test_premium_start;    /* 591B */
			uint8_t test_premium_coins;    /* 591C */
		};
	};
	uint8_t pad_284[0x1];
	uint8_t coin_setting;    /* 59F1 */
	uint8_t pad_285[0x2];
	uint8_t difficulty_option;    /* 59F4 */
	uint8_t lives_option;    /* 59F5 */
	uint8_t attract_sound_option;    /* 59F6 */
	uint8_t screen_flip_option;    /* 59F7 */
	uint8_t coin_slots_setting;    /* 59F8 */
	uint8_t sound_output_option;    /* 59F9 */
	uint8_t first_credit_coins_option;    /* 59FA */
	uint8_t pad_286[0x5];
	uint8_t eeprom_address;    /* 5A00 */
	uint8_t eeprom_data;    /* 5A01 */
	uint8_t eeprom_read_data;    /* 5A02 */
	uint8_t pad_287[0x5FD];
#else
	uint8_t pad_1[0x5FD];
	uint8_t eeprom_read_data;    /* 5A02 */
	uint8_t eeprom_data;    /* 5A01 */
	uint8_t eeprom_address;    /* 5A00 */
	uint8_t pad_2[0x5];
	uint8_t first_credit_coins_option;    /* 59FA */
	uint8_t sound_output_option;    /* 59F9 */
	uint8_t coin_slots_setting;    /* 59F8 */
	uint8_t screen_flip_option;    /* 59F7 */
	uint8_t attract_sound_option;    /* 59F6 */
	uint8_t lives_option;    /* 59F5 */
	uint8_t difficulty_option;    /* 59F4 */
	uint8_t pad_3[0x2];
	uint8_t coin_setting;    /* 59F1 */
	uint8_t pad_4[0x1];
	union
	{
		uint8_t test_mode_variables[240];    /* 5900 */
		struct
		{
			uint8_t pad_5[0xD3];
			uint8_t test_premium_coins;    /* 591C */
			uint8_t test_premium_start;    /* 591B */
			uint8_t test_print_down;    /* 591A */
			uint8_t pad_6[0x5];
			uint8_t test_cursor_repeat;    /* 5914 */
			uint8_t test_cursor;    /* 5913 */
			uint8_t test_check_cursor;    /* 5912 */
			uint8_t pad_7[0x3];
			uint16_t test_menu_lines;    /* 590D */
			uint16_t test_menu_cursor_variable;    /* 590B */
			int8_t test_menu_length;    /* 590A */
			uint8_t test_page_step;    /* 5909 */
			uint8_t test_page;    /* 5908 */
		};
	};
	union
	{
		uint8_t demo_variables[256];    /* 5800 */
		struct
		{
			uint8_t pad_8[0xBC];
			uint8_t lisa_demo_controls;    /* 5843 */
			uint8_t pad_9[0xF];
			uint8_t bart_demo_controls;    /* 5833 */
			uint8_t pad_10[0xF];
			uint8_t homer_demo_controls;    /* 5823 */
			uint8_t pad_11[0xF];
			uint8_t marge_demo_controls;    /* 5813 */
			uint8_t pad_12[0x11];
			uint16_t demo_frames;    /* 5800 */
		};
	};
	uint8_t pad_13[0x160];
	struct object objects[33];    /* 4A40 */
	uint8_t pad_14[0x1D];
	uint8_t continue_frames;    /* 4A22 */
	uint8_t continue_seconds_heard;    /* 4A21 */
	uint8_t pad_15[0x3];
	uint8_t continue_player;    /* 4A1D */
	uint8_t continue_seconds;    /* 4A1C */
	uint8_t unused_lisa_byte;    /* 4A1B */
	uint16_t unused_lisa_word_2;    /* 4A19 */
	uint8_t lisa_gauge_delay;    /* 4A18 */
	uint8_t lisa_gauge_step;    /* 4A17 */
	uint8_t pad_16[0x2];
	uint8_t unused_bart_byte;    /* 4A14 */
	uint16_t unused_bart_word_2;    /* 4A12 */
	uint8_t bart_gauge_delay;    /* 4A11 */
	uint8_t bart_gauge_step;    /* 4A10 */
	uint8_t pad_17[0x2];
	uint8_t unused_homer_byte;    /* 4A0D */
	uint16_t unused_homer_word_2;    /* 4A0B */
	uint8_t homer_gauge_delay;    /* 4A0A */
	uint8_t homer_gauge_step;    /* 4A09 */
	uint8_t pad_18[0x2];
	uint8_t unused_marge_byte;    /* 4A06 */
	uint16_t unused_marge_word_2;    /* 4A04 */
	uint8_t marge_gauge_delay;    /* 4A03 */
	uint8_t marge_gauge_step;    /* 4A02 */
	uint8_t pad_19[0xE];
	uint8_t lisa_play_status;    /* 49F3 */
	uint8_t bart_play_status;    /* 49F2 */
	uint8_t homer_play_status;    /* 49F1 */
	uint8_t marge_play_status;    /* 49F0 */
	uint8_t lisa_state;    /* 49EF */
	uint8_t lisa_grab_hints;    /* 49EE */
	uint16_t lisa_score;    /* 49EC */
	uint8_t lisa_entry_status;    /* 49EB */
	uint8_t pad_20[0x1];
	uint16_t lisa_lives;    /* 49E8 */
	uint8_t bart_state;    /* 49E7 */
	uint8_t bart_grab_hints;    /* 49E6 */
	uint16_t bart_score;    /* 49E4 */
	uint8_t bart_entry_status;    /* 49E3 */
	uint8_t pad_21[0x1];
	uint16_t bart_lives;    /* 49E0 */
	uint8_t homer_state;    /* 49DF */
	uint8_t homer_grab_hints;    /* 49DE */
	uint16_t homer_score;    /* 49DC */
	uint8_t homer_entry_status;    /* 49DB */
	uint8_t pad_22[0x1];
	uint16_t homer_lives;    /* 49D8 */
	uint8_t marge_state;    /* 49D7 */
	uint8_t marge_grab_hints;    /* 49D6 */
	uint16_t marge_score;    /* 49D4 */
	uint8_t marge_entry_status;    /* 49D3 */
	uint8_t pad_23[0x1];
	union
	{
		uint16_t marge_lives;    /* 49D0 */
		struct
		{
			uint8_t pad_24[0x1];
			uint8_t player_variables;    /* 49D0 */
		};
	};
	uint8_t high_scores[80];    /* 4980 */
	uint16_t job_queue[30];    /* 4944 */
	uint16_t job_queue_read;    /* 4942 */
	uint16_t job_queue_write;    /* 4940 */
	uint16_t sound_queue[30];    /* 4904 */
	uint16_t sound_queue_read;    /* 4902 */
	uint16_t sound_queue_write;    /* 4900 */
	union
	{
		uint8_t play_variables[160];    /* 4860 */
		struct
		{
			uint8_t stage_variables[144];    /* 4870 */
			uint8_t pad_25[0x4];
			uint8_t difficulty;    /* 486B */
			uint8_t gauges_shown;    /* 486A */
			uint8_t pad_26[0x2];
			uint8_t scene;    /* 4867 */
			uint16_t camera_wait_frames;    /* 4865 */
			uint16_t rank_frames;    /* 4863 */
			uint8_t rank_time_step;    /* 4862 */
			uint8_t rank;    /* 4861 */
		};
		struct
		{
			uint8_t pad_27[0x18];
			int16_t players_push_y;    /* 48E6 */
			int16_t players_push_x;    /* 48E4 */
			int16_t cemetery_scroll_speed;    /* 48E2 */
			int16_t camera_y_speed;    /* 48E0 */
			int16_t camera_x_speed;    /* 48DE */
			uint8_t pad_28[0x2];
			uint16_t layer_b_offset_y;    /* 48DA */
			uint16_t layer_b_last_scroll_y;    /* 48D8 */
			uint8_t layer_b_scroll_y_fraction;    /* 48D7 */
			uint16_t layer_b_scroll_y;    /* 48D5 */
			uint16_t layer_b_offset_x;    /* 48D3 */
			uint16_t layer_b_last_scroll_x;    /* 48D1 */
			uint8_t layer_b_scroll_x_fraction;    /* 48D0 */
			uint16_t layer_b_scroll_x;    /* 48CE */
			uint16_t layer_a_offset_y2;    /* 48CC */
			int16_t layer_a_offset_y;    /* 48CA */
			uint16_t layer_a_last_scroll_y;    /* 48C8 */
			uint8_t layer_a_scroll_y_fraction;    /* 48C7 */
			uint16_t layer_a_scroll_y;    /* 48C5 */
			uint16_t layer_a_offset_x;    /* 48C3 */
			uint16_t layer_a_last_scroll_x;    /* 48C1 */
			uint8_t layer_a_scroll_x_fraction;    /* 48C0 */
			uint16_t layer_a_scroll_x;    /* 48BE */
			uint8_t last_cemetery_scroll_fraction;    /* 48BD */
			uint16_t last_cemetery_scroll;    /* 48BB */
			uint8_t cemetery_scroll_fraction;    /* 48BA */
			uint16_t cemetery_scroll;    /* 48B8 */
			uint8_t last_stage_scroll_y_fraction;    /* 48B7 */
			uint16_t last_stage_scroll_y;    /* 48B5 */
			uint8_t camera_y_fraction;    /* 48B4 */
			uint16_t camera_y;    /* 48B2 */
			uint8_t last_stage_scroll_x_fraction;    /* 48B1 */
			uint16_t last_stage_scroll_x;    /* 48AF */
			uint8_t camera_x_fraction;    /* 48AE */
			uint16_t camera_x;    /* 48AC */
			uint8_t stage_scroll_step;    /* 48AB */
			uint8_t layer_b_edges_on;    /* 48AA */
			uint8_t layer_a_edges_on;    /* 48A9 */
			uint8_t camera_y_held;    /* 48A8 */
			uint8_t camera_x_held;    /* 48A7 */
			uint8_t camera_main_layer;    /* 48A6 */
			uint16_t stage_record_entry;    /* 48A4 */
			uint8_t block_cells_left;    /* 48A3 */
			uint8_t floor_pattern;    /* 48A2 */
			int8_t floor_pattern_offset;    /* 48A1 */
			uint16_t entry_start_camera_y;    /* 489F */
			uint8_t map_bank;    /* 489E */
			uint8_t layer_rows_on;    /* 489D */
			uint8_t layer_columns_on;    /* 489C */
			uint8_t layer_rows_to_draw;    /* 489B */
			uint8_t layer_columns_to_draw;    /* 489A */
			uint8_t draw_all_layer_edges;    /* 4899 */
			uint8_t screen_shake_kind;    /* 4898 */
			uint8_t screen_shake_on;    /* 4897 */
			uint8_t screen_shake_step;    /* 4896 */
			uint8_t screen_shake_frame;    /* 4895 */
			uint16_t hurry_up_frames;    /* 4893 */
			uint8_t stage_scrolls_on;    /* 4892 */
			uint16_t hurry_up_object;    /* 4890 */
			uint8_t hurry_up_out;    /* 488F */
			uint8_t cemetery_layer_offset_step;    /* 488E */
			uint8_t in_cemetery;    /* 488D */
			uint8_t pad_29[0x1];
			uint8_t sprite_scroll_y_pad;    /* 488B */
			uint16_t sprite_scroll_y;    /* 4889 */
			uint8_t sprite_scroll_x_pad;    /* 4888 */
			uint16_t sprite_scroll_x;    /* 4886 */
			uint8_t players_present;    /* 4885 */
			uint8_t profile_alias_typed;    /* 4884 */
			uint8_t profile_typed;    /* 4883 */
			uint8_t stage_cue_timer;    /* 4882 */
			uint8_t stage_cue;    /* 4881 */
			uint8_t stage_part;    /* 4880 */
			uint8_t palette_jobs_left;    /* 487F */
			uint8_t palette_request_kind;    /* 487E */
			uint8_t boss_beaten;    /* 487D */
			uint8_t boss_arrived;    /* 487C */
			uint8_t bonus_frames;    /* 487B */
			uint8_t bonus_seconds;    /* 487A */
			uint8_t objects_frozen;    /* 4879 */
			uint8_t skip_wait;    /* 4878 */
			uint8_t title_card_step;    /* 4877 */
			uint8_t map_area;    /* 4876 */
			uint8_t map_scene;    /* 4875 */
			uint16_t spawn_next;    /* 4873 */
			uint8_t scene_running;    /* 4872 */
			uint8_t text_colour;    /* 4871 */
		};
		/* attract_type_profile_text */
		struct
		{
			uint8_t pad_30[0xB];
			uint16_t profile_count_address;    /* 48F3 */
			uint16_t profile_letter_place;    /* 48F1 */
			uint8_t profile_letter_colour;    /* 48F0 */
		};
		/* award_enemy_points */
		struct
		{
			uint8_t pad_31[0xE];
			uint8_t enemy_points;    /* 48F1 */
			uint8_t points_objects_left;    /* 48F0 */
		};
		/* bear_boulder */
		struct
		{
			uint8_t pad_32[0xB];
			int16_t boulder_bounce_speed;    /* 48F3 */
		};
		/* bear_put_parts, bear_start */
		struct
		{
			uint8_t pad_33[0x6];
			uint16_t cage_part_offsets;    /* 48F8 */
			uint8_t pad_34[0x6];
			int8_t cage_part_number;    /* 48F1 */
			uint8_t cage_parts_left;    /* 48F0 */
		};
		/* bear_walk, burns_robot_decide, burns_robot_target, football_player, football_player_run, marge_cloud, stage_8_boss_check_close_player, stage_8_boss_player_is_close, stage_boss_player_is_near */
		struct
		{
			uint8_t pad_35[0x4];
			int16_t reach_y;    /* 48FA */
			int16_t reach_x;    /* 48F8 */
		};
		/* blank_absent_player */
		struct
		{
			uint8_t pad_36[0x14];
			uint8_t blank_player;    /* 48EB */
			uint8_t blank_rows_left;    /* 48EA */
			uint8_t blank_columns_left;    /* 48E9 */
			uint8_t blank_width;    /* 48E8 */
		};
		/* bonus_1_blow */
		struct
		{
			uint8_t pad_37[0xC];
			uint8_t blowing_player;    /* 48F3 */
		};
		/* bonus_1_blow, bonus_1_stretch */
		struct
		{
			uint8_t pad_38[0xD];
			uint8_t balloon_growing;    /* 48F2 */
		};
		/* bonus_1_blow_all */
		struct
		{
			uint8_t pad_39[0xE];
			uint8_t blowing_player_number;    /* 48F1 */
		};
		/* bonus_1_blow_until_done, bonus_1_contest, bonus_2, bonus_2_show_portraits, bonus_show_player_portraits, bonus_timer_tick, unused_bonus */
		struct
		{
			uint8_t pad_40[0x4];
			int16_t bonus_draw_y;    /* 48FA */
			uint16_t bonus_draw_x;    /* 48F8 */
		};
		/* bonus_1_contest, bonus_2_show_portraits, bonus_show_player_portraits */
		struct
		{
			uint8_t pad_41[0xF];
			uint8_t portrait_animation;    /* 48F0 */
		};
		/* bonus_1_intro_set_up */
		struct
		{
			uint8_t pad_42[0xD];
			uint8_t intro_player_shown;    /* 48F2 */
			uint8_t intro_player_number;    /* 48F1 */
		};
		/* bonus_1_put_players */
		struct
		{
			uint8_t pad_43[0xE];
			uint8_t balloon_part;    /* 48F1 */
			uint8_t balloon_player_number;    /* 48F0 */
		};
		/* bonus_1_results */
		struct
		{
			uint8_t pad_44[0xF];
			uint8_t results_places;    /* 48F0 */
		};
		/* bonus_1_set_absent_rates */
		struct
		{
			uint8_t pad_45[0xF];
			uint8_t absent_player_seen;    /* 48F0 */
		};
		/* bonus_1_top_up_balloons */
		struct
		{
			uint8_t pad_46[0xF];
			uint8_t balloons_growing;    /* 48F0 */
		};
		/* bonus_2 */
		struct
		{
			uint8_t pad_47[0xE];
			uint8_t bonus_2_player_bits;    /* 48F1 */
		};
		/* bonus_2, bonus_2_player */
		struct
		{
			uint8_t pad_48[0xD];
			int8_t bonus_2_meter_offset;    /* 48F2 */
			uint8_t pad_49[0x1];
			uint8_t bonus_2_player_number;    /* 48F0 */
		};
		/* bonus_2_move_player */
		struct
		{
			uint8_t pad_50[0x6];
			uint16_t bonus_2_move_amount;    /* 48F8 */
		};
		/* bonus_2_player */
		struct
		{
			uint8_t pad_51[0x6];
			uint16_t bonus_2_player_variables;    /* 48F8 */
			uint8_t pad_52[0x6];
			uint8_t bonus_2_player_bit;    /* 48F1 */
		};
		/* bonus_first_player_in_game */
		struct
		{
			uint8_t pad_53[0xF];
			uint8_t first_player_slots_left;    /* 48F0 */
		};
		/* bonus_results_animate */
		struct
		{
			uint8_t pad_54[0xE];
			uint8_t results_typed_boxes_left;    /* 48F1 */
		};
		/* bonus_results_animate, bonus_results_type_text */
		struct
		{
			uint8_t pad_55[0xF];
			uint8_t results_number;    /* 48F0 */
		};
		/* bonus_results_count_points */
		struct
		{
			uint8_t pad_56[0xE];
			uint8_t results_counts_done;    /* 48F1 */
		};
		/* bonus_results_count_points, bonus_results_print_number, bonus_results_start, bonus_results_type_text */
		struct
		{
			uint8_t pad_57[0x6];
			uint16_t results_print_place;    /* 48F8 */
		};
		/* bonus_results_count_points, bonus_results_start */
		struct
		{
			uint8_t pad_58[0xF];
			uint8_t results_boxes_left;    /* 48F0 */
		};
		/* bonus_results_place_next */
		struct
		{
			uint8_t pad_59[0x6];
			uint16_t placed_sign;    /* 48F8 */
			uint8_t pad_60[0x6];
			uint8_t placed_result;    /* 48F1 */
			uint8_t placed_count;    /* 48F0 */
		};
		/* bonus_results_read_places */
		struct
		{
			uint8_t pad_61[0xC];
			uint8_t results_lisa_place;    /* 48F3 */
			uint8_t results_bart_place;    /* 48F2 */
			uint8_t results_homer_place;    /* 48F1 */
			uint8_t results_marge_place;    /* 48F0 */
		};
		/* bonus_show_player_portraits */
		struct
		{
			uint8_t pad_62[0xE];
			uint8_t bonus_portrait_player;    /* 48F1 */
		};
		/* boss_shade_by_vitality */
		struct
		{
			uint8_t pad_63[0x11];
			uint8_t shade_vitality_over;    /* 48EE */
			uint8_t pad_64[0x3];
			uint8_t shade_new_level;    /* 48EA */
			uint16_t shade_arguments;    /* 48E8 */
		};
		struct
		{
			uint8_t pad_65[0x16];
			uint8_t shade_effect_row;    /* 48E9 */
			uint8_t shade_vitality_step;    /* 48E8 */
		};
		/* boxes_overlap */
		struct
		{
			uint8_t pad_66[0x8];
			uint16_t box_distance;    /* 48F6 */
			int16_t box_x_offset;    /* 48F4 */
		};
		/* brighten_colour, darken_colour */
		struct
		{
			uint8_t pad_67[0x14];
			uint16_t fade_colour;    /* 48EA */
			uint16_t fade_steps;    /* 48E8 */
		};
		struct
		{
			uint8_t pad_68[0x14];
			uint8_t fade_colour_low;    /* 48EB */
			uint8_t fade_colour_high;    /* 48EA */
			uint8_t fade_steps_low;    /* 48E9 */
			uint8_t fade_steps_high;    /* 48E8 */
		};
		/* burns_breakout_break_wall */
		struct
		{
			uint8_t pad_69[0xE];
			uint8_t wall_tiles_left;    /* 48F1 */
			uint8_t wall_rows_left;    /* 48F0 */
		};
		/* burns_held_part_run */
		struct
		{
			uint8_t pad_70[0xE];
			int16_t held_part_dx;    /* 48F0 */
		};
		/* burns_robot_decide, burns_robot_start_attack */
		struct
		{
			uint8_t pad_71[0xF];
			uint8_t chosen_attack;    /* 48F0 */
		};
		/* burns_robot_fire_shot */
		struct
		{
			uint8_t pad_72[0xE];
			int16_t shot_speed;    /* 48F0 */
		};
		/* burns_robot_lob_throw */
		struct
		{
			uint8_t pad_73[0xC];
			int16_t lob_speed;    /* 48F2 */
		};
		/* burns_robot_place_part */
		struct
		{
			uint8_t pad_74[0x14];
			int16_t part_dx;    /* 48EA */
			uint8_t pad_75[0x1];
			int8_t placed_part_number;    /* 48E8 */
		};
		struct
		{
			uint8_t pad_76[0x14];
			uint8_t part_dx_low;    /* 48EB */
		};
		/* burns_robot_run */
		struct
		{
			uint8_t pad_77[0xE];
			int16_t wall_probe_dx;    /* 48F0 */
		};
		/* burns_robot_run, floor */
		struct
		{
			uint8_t pad_78[0x4];
			int16_t floor_probe_dy;    /* 48FA */
			int16_t floor_probe_dx;    /* 48F8 */
		};
		/* burns_robot_walk_to_maggie */
		struct
		{
			uint8_t pad_79[0xE];
			int16_t stagger_speed;    /* 48F0 */
		};
		/* camera */
		struct
		{
			uint8_t pad_80[0x1];
			uint8_t camera_entry_advance;    /* 48FE */
			uint8_t pad_81[0xC];
			int16_t camera_scaled_move;    /* 48F0 */
		};
		/* camera, layer_scroll_move */
		struct
		{
			uint8_t pad_82[0xA];
			int16_t layer_move_y;    /* 48F4 */
			int16_t layer_move_x;    /* 48F2 */
		};
		/* cap_fall_and_land, dreamland_boss_fall */
		struct
		{
			uint8_t pad_83[0x16];
			uint16_t land_at_height;    /* 48E8 */
		};
		/* carried_obstacle_check_floor, robot_scrap_keep_on_floor, throwable_follow_floor */
		struct
		{
			uint8_t pad_84[0xD];
			uint8_t thrown_cell_priority;    /* 48F2 */
			uint8_t thrown_cell_ahead;    /* 48F1 */
			uint8_t thrown_cell_here;    /* 48F0 */
		};
		/* cemetery_scroll_slow_down */
		struct
		{
			uint8_t pad_85[0xE];
			uint8_t cemetery_floor_cells_left;    /* 48F1 */
			uint8_t cemetery_floor_rows_left;    /* 48F0 */
		};
		/* chain_link_offset */
		struct
		{
			uint8_t pad_86[0x10];
			uint8_t chain_quarter_direction;    /* 48EF */
			uint8_t pad_87[0x1];
			uint16_t chain_direction_and_distance;    /* 48EC */
			uint8_t chain_link_dz_low;    /* 48EB */
			uint8_t chain_link_dz_high;    /* 48EA */
			uint8_t chain_link_dx_low;    /* 48E9 */
			uint8_t chain_link_dx_high;    /* 48E8 */
		};
		struct
		{
			uint8_t pad_88[0x12];
			uint8_t chain_distance;    /* 48ED */
			uint8_t chain_direction;    /* 48EC */
		};
		/* chain_link_offset, dreamland_boss_chain_lead */
		struct
		{
			uint8_t pad_89[0x14];
			int16_t chain_link_dz;    /* 48EA */
			int16_t chain_link_dx;    /* 48E8 */
		};
		/* charging_scenery_start, moes_street_scenery_dropper_start, platform_scenery */
		struct
		{
			uint8_t pad_90[0xF];
			uint8_t scenery_floor_column;    /* 48F0 */
		};
		/* check_floor */
		struct
		{
			uint8_t pad_91[0xD];
			uint8_t floor_cell_probe;    /* 48F2 */
			uint8_t floor_cell_ahead;    /* 48F1 */
			uint8_t floor_cell_here;    /* 48F0 */
		};
		/* check_hits_with_enemies, collide_players_with_enemies */
		struct
		{
			uint8_t pad_92[0xE];
			uint8_t hit_check_enemies_left;    /* 48F1 */
		};
		/* check_skip */
		struct
		{
			uint8_t pad_93[0xF];
			uint8_t skip_player;    /* 48F0 */
		};
		/* clear_child_objects, clear_enemy_objects, clear_list_1_objects */
		struct
		{
			uint8_t pad_94[0x16];
			uint8_t cleared_object_words_left;    /* 48E9 */
			uint8_t cleared_objects_left;    /* 48E8 */
		};
		/* clear_object_sprites */
		struct
		{
			uint8_t pad_95[0x17];
			uint8_t clear_slots_left;    /* 48E8 */
		};
		/* clear_objects */
		struct
		{
			uint8_t pad_96[0x17];
			uint8_t cleared_words_left;    /* 48E8 */
		};
		/* cloud_devil_steer, flying_saxophone_steer */
		struct
		{
			uint8_t pad_97[0xF];
			int8_t steer_dy_high;    /* 48F0 */
		};
		/* collide_players_with_child_objects */
		struct
		{
			uint8_t pad_98[0xC];
			uint8_t hit_check_children_left;    /* 48F3 */
		};
		/* collide_players_with_child_objects, collide_players_with_enemies, collide_players_with_list_1_objects, collide_players_with_players */
		struct
		{
			uint8_t pad_99[0xF];
			uint8_t hit_check_players_left;    /* 48F0 */
		};
		/* collide_players_with_list_1_objects, unused_collide_with_list_1_objects */
		struct
		{
			uint8_t pad_100[0xD];
			uint8_t hit_check_list_1_left;    /* 48F2 */
		};
		/* demo */
		struct
		{
			uint8_t pad_101[0xE];
			uint8_t demo_player_bits;    /* 48F1 */
			uint8_t demo_player;    /* 48F0 */
		};
		/* descent_balloon_release, fat_goon_jump_in_jump, fat_goon_reach, fat_goon_walk_in_steps, fireman_goon, goon_balloon_set_up, goon_follow_floor, goon_hat_floor_priority, goon_reach_floor_level, goon_walk_in_set_up, goon_walk_up_reach_floor, hat_goon_jump_in_fly, stage_8_boss_move, stage_boss_follow_floor, umbrella_goon_float_down_set_up, zombie_setup */
		struct
		{
			uint8_t pad_102[0xF];
			uint8_t priority_bits;    /* 48F0 */
		};
		/* direction_to */
		struct
		{
			uint8_t pad_103[0x12];
			int8_t direction_dy_sign;    /* 48ED */
			int8_t direction_dx_sign;    /* 48EC */
			uint16_t direction_dy;    /* 48EA */
			uint16_t direction_dx;    /* 48E8 */
		};
		struct
		{
			uint8_t pad_104[0x14];
			uint8_t direction_dy_low;    /* 48EB */
			uint8_t direction_dy_high;    /* 48EA */
			uint8_t direction_dx_low;    /* 48E9 */
			uint8_t direction_dx_high;    /* 48E8 */
		};
		/* draw_map_column, draw_map_row, fill_floor_map_column, fill_floor_map_row, find_layer_column, find_layer_row */
		struct
		{
			uint8_t pad_105[0x6];
			uint16_t map_draw_scroll;    /* 48F8 */
		};
		/* draw_map_column, fill_floor_map_column */
		struct
		{
			uint8_t pad_106[0xC];
			uint16_t column_map_cell;    /* 48F2 */
			uint8_t block_tile_column;    /* 48F1 */
			uint8_t map_column_blocks_left;    /* 48F0 */
		};
		/* draw_map_row, fill_floor_map_row */
		struct
		{
			uint8_t pad_107[0xA];
			uint16_t map_next_scroll;    /* 48F4 */
			uint8_t pad_108[0x2];
			uint8_t map_row_blocks_left;    /* 48F1 */
			uint8_t block_tile_row;    /* 48F0 */
		};
		/* draw_map_row, fill_floor_map_row, find_layer_row */
		struct
		{
			uint8_t pad_109[0x2];
			uint16_t map_strip_step;    /* 48FC */
		};
		/* draw_object */
		struct
		{
			uint8_t pad_110[0x9];
			uint8_t drawn_animation_flags;    /* 48F6 */
			uint8_t pad_111[0x4];
			uint8_t frame_marked;    /* 48F1 */
		};
		/* draw_object, write_object_sprites */
		struct
		{
			uint8_t pad_112[0x8];
			uint8_t draw_shadow_sprite;    /* 48F7 */
			uint8_t pad_113[0x2];
			uint8_t frame_attributes;    /* 48F4 */
			uint8_t sprite_slot;    /* 48F3 */
			int8_t frame_sprites_left;    /* 48F2 */
		};
		/* draw_tile_picture */
		struct
		{
			uint8_t pad_114[0xB];
			uint8_t picture_blank;    /* 48F4 */
			uint8_t picture_colour;    /* 48F3 */
			uint8_t picture_rows_left;    /* 48F2 */
			uint8_t picture_columns_left;    /* 48F1 */
			uint8_t picture_width;    /* 48F0 */
		};
		/* dreamland_boss_chain_head_choose_lash */
		struct
		{
			uint8_t pad_115[0xF];
			uint8_t lash_number;    /* 48F0 */
		};
		/* dreamland_boss_chain_head_follow_path */
		struct
		{
			uint8_t pad_116[0xE];
			uint8_t path_distance;    /* 48F1 */
		};
		/* dreamland_boss_chain_setup */
		struct
		{
			uint8_t pad_117[0xB];
			uint8_t chain_pieces_left;    /* 48F4 */
			uint16_t chain_head_link;    /* 48F2 */
		};
		/* dreamland_boss_chain_shift_offset */
		struct
		{
			uint8_t pad_118[0xE];
			uint16_t chain_offset_biased;    /* 48F0 */
		};
		/* eeprom */
		struct
		{
			uint8_t pad_119[0xD];
			uint8_t eeprom_sum_address;    /* 48F2 */
			uint16_t eeprom_total;    /* 48F0 */
		};
		struct
		{
			uint8_t pad_120[0xE];
			uint8_t eeprom_total_low;    /* 48F1 */
			uint8_t eeprom_total_high;    /* 48F0 */
		};
		/* end_game */
		struct
		{
			uint8_t pad_121[0xF];
			uint8_t players_going_on;    /* 48F0 */
		};
		/* enemy_look_at_target */
		struct
		{
			uint8_t pad_122[0xF];
			uint8_t target_left_bit;    /* 48F0 */
		};
		/* enemy_target_nearest_player, find_nearest_player */
		struct
		{
			uint8_t pad_123[0x12];
			uint16_t nearest_player_distance;    /* 48EC */
		};
		/* enemy_think */
		struct
		{
			uint8_t pad_124[0xE];
			uint16_t previous_target;    /* 48F0 */
		};
		/* fat_goon_grab, goon_grab_try, zombie_grab_reach */
		struct
		{
			uint8_t pad_125[0xF];
			uint8_t grab_facing;    /* 48F0 */
		};
		/* fat_goon_reach, fat_goon_walk_in_steps, goon_follow_floor, goon_reach_floor_level, goon_walk_up_reach_floor */
		struct
		{
			uint8_t pad_126[0xE];
			uint8_t cell_seen;    /* 48F1 */
		};
		/* fill_floor_map_column, fill_floor_map_row, find_layer_column, find_layer_row */
		struct
		{
			uint8_t pad_127[0x4];
			uint16_t floor_map_place;    /* 48FA */
		};
		/* find_free_object_from_4d40, take_free_object */
		struct
		{
			uint8_t pad_128[0x16];
			uint16_t free_slot_sprites;    /* 48E8 */
		};
		/* find_layer_a_block, find_layer_b_block, find_map_block */
		uint16_t map_block;    /* 48FE */
		/* find_layer_column */
		struct
		{
			uint8_t pad_129[0x2];
			uint16_t map_column_cell;    /* 48FC */
		};
		/* find_layer_column, find_layer_row */
		struct
		{
			uint8_t pad_130[0xE];
			uint16_t map_place_offset;    /* 48F0 */
		};
		/* find_layer_column, find_layer_row, find_map_block */
		struct
		{
			uint8_t pad_131[0x17];
			uint8_t map_layer;    /* 48E8 */
		};
		/* find_nearest_player */
		struct
		{
			uint8_t pad_132[0x13];
			uint8_t nearest_player_distance_high;    /* 48EC */
		};
		/* floor */
		struct
		{
			uint8_t pad_133[0x11];
			uint8_t floor_offset_y_fraction;    /* 48EE */
			int8_t floor_offset_y_pixels;    /* 48ED */
			uint8_t pad_134[0x2];
			uint8_t floor_offset_x_fraction;    /* 48EA */
			int8_t floor_offset_x_pixels;    /* 48E9 */
		};
		/* floor, floor_cell_at */
		struct
		{
			uint8_t pad_135[0x11];
			int16_t floor_offset_y;    /* 48ED */
			uint8_t pad_136[0x2];
			int16_t floor_offset_x;    /* 48E9 */
		};
		/* floor_blocker_write_cells, moes_street_scenery_dropper_write_floor, obstacle_raise_floor, obstacle_restore_floor, platform_scenery, scenery_block_floor */
		struct
		{
			uint8_t pad_137[0xB];
			uint8_t floor_columns_left;    /* 48F4 */
		};
		/* floor_cell_at */
		struct
		{
			uint8_t pad_138[0x12];
			uint16_t floor_place_y;    /* 48EC */
			uint8_t pad_139[0x2];
			uint16_t floor_cell_column;    /* 48E8 */
		};
		struct
		{
			uint8_t pad_140[0x13];
			uint8_t floor_offset_y_sign;    /* 48EC */
			uint8_t pad_141[0x2];
			uint8_t floor_cell_column_low;    /* 48E9 */
			uint8_t floor_offset_x_sign;    /* 48E8 */
		};
		/* football_player_run, football_player_start_charge */
		struct
		{
			uint8_t pad_142[0xF];
			uint8_t players_share;    /* 48F0 */
		};
		/* game_finish */
		struct
		{
			uint8_t pad_143[0xF];
			uint8_t finish_scores_left;    /* 48F0 */
		};
		/* game_start_draw_portraits */
		struct
		{
			uint8_t pad_144[0xD];
			uint8_t portrait_rows_left;    /* 48F2 */
			uint8_t portrait_columns_left;    /* 48F1 */
			uint8_t portrait_number;    /* 48F0 */
		};
		/* game_start_join_players */
		struct
		{
			uint8_t pad_145[0xE];
			uint8_t join_slot_bit;    /* 48F1 */
			uint8_t join_bit_or_slots;    /* 48F0 */
		};
		/* game_start_portraits */
		struct
		{
			uint8_t pad_146[0xE];
			uint8_t portrait_players_left;    /* 48F1 */
		};
		/* game_start_portraits, game_start_run_portraits */
		struct
		{
			uint8_t pad_147[0xF];
			uint8_t portrait_player_bit;    /* 48F0 */
		};
		/* give_hit */
		struct
		{
			uint8_t pad_148[0x17];
			uint8_t hit_damage;    /* 48E8 */
		};
		/* heavy_obstacle_update, obstacle_update */
		struct
		{
			uint8_t pad_149[0xF];
			uint8_t points_player_bits;    /* 48F0 */
		};
		/* high_score_rank */
		struct
		{
			uint8_t pad_150[0x15];
			uint8_t high_score_place_found;    /* 48EA */
			uint16_t ranked_score;    /* 48E8 */
		};
		/* high_scores_print_entries */
		struct
		{
			uint8_t pad_151[0xC];
			uint8_t table_digit_shown;    /* 48F3 */
			uint8_t table_characters_left;    /* 48F2 */
			uint8_t table_entries_left;    /* 48F1 */
			uint8_t table_place;    /* 48F0 */
		};
		/* high_scores_print_entries, name_entry_edit_initials, name_entry_set_up, name_entry_type_initials, put_sprite */
		struct
		{
			uint8_t pad_152[0x6];
			uint16_t sprite_text_x;    /* 48F8 */
		};
		/* high_scores_print_entries, name_entry_set_up, name_entry_type_initials, put_sprite */
		struct
		{
			uint8_t pad_153[0x4];
			uint16_t sprite_text_y;    /* 48FA */
		};
		/* high_scores_wave_out */
		struct
		{
			uint8_t pad_154[0xE];
			uint8_t table_wave_offset;    /* 48F1 */
			uint8_t wave_lines_left;    /* 48F0 */
		};
		/* insert_high_score */
		struct
		{
			uint8_t pad_155[0x15];
			uint8_t high_score_words_left;    /* 48EA */
			int8_t high_score_moved_place;    /* 48E9 */
			int8_t new_high_score_place;    /* 48E8 */
		};
		/* insert_high_score, name_entry_save, player_join */
		struct
		{
			uint8_t pad_156[0xE];
			uint16_t new_high_score;    /* 48F0 */
		};
		/* krusty_balloon_keep_in_arena_x, stage_7_boss_keep_in_x, wrestler_keep_in_area */
		struct
		{
			uint8_t pad_157[0xD];
			uint16_t area_next_stage_x_low;    /* 48F1 */
		};
		struct
		{
			uint8_t pad_158[0xD];
			uint8_t area_next_x_fraction;    /* 48F2 */
			uint16_t area_next_x;    /* 48F0 */
		};
		/* krusty_balloon_keep_in_arena_y */
		struct
		{
			uint8_t pad_159[0xD];
			uint16_t area_next_screen_y_low;    /* 48F1 */
		};
		struct
		{
			uint8_t pad_160[0xD];
			uint8_t area_next_y_fraction;    /* 48F2 */
			uint16_t area_next_y;    /* 48F0 */
		};
		/* layer_scroll_move */
		struct
		{
			uint8_t pad_161[0xB];
			int8_t layer_move_y_high;    /* 48F4 */
			uint8_t pad_162[0x1];
			int8_t layer_move_x_high;    /* 48F2 */
		};
		/* load_palettes */
		struct
		{
			uint8_t pad_163[0x16];
			uint8_t palette_colours_left;    /* 48E9 */
			uint8_t palettes_to_load;    /* 48E8 */
		};
		/* move_objects */
		struct
		{
			int16_t shadow_move_y;    /* 48FE */
			int16_t sprite_move;    /* 48FC */
			uint8_t pad_164[0x5];
			uint8_t move_slots_left;    /* 48F6 */
			uint8_t pad_165[0x2];
			int16_t camera_move_y;    /* 48F2 */
			int16_t camera_move_x;    /* 48F0 */
		};
		/* name_entry_edit_initials */
		struct
		{
			uint8_t pad_166[0xE];
			uint8_t initials_left;    /* 48F1 */
		};
		/* name_entry_edit_initials, name_entry_set_up */
		struct
		{
			uint8_t pad_167[0x2];
			uint16_t entry_player_record;    /* 48FC */
		};
		/* name_entry_rank_players */
		struct
		{
			uint8_t pad_168[0x14];
			uint16_t rank_other_score;    /* 48EA */
			uint8_t rank_other_place;    /* 48E9 */
			uint8_t rank_place;    /* 48E8 */
		};
		/* name_entry_save, player_join */
		struct
		{
			uint8_t pad_169[0xA];
			uint8_t new_high_score_player;    /* 48F5 */
			uint16_t new_high_score_points;    /* 48F3 */
			uint8_t new_high_score_initial_3;    /* 48F2 */
			uint8_t new_high_score_initial_2;    /* 48F1 */
			uint8_t new_high_score_initial_1;    /* 48F0 */
		};
		/* name_entry_set_up */
		struct
		{
			uint16_t entry_score;    /* 48FE */
			uint8_t pad_170[0x9];
			uint8_t players_ranked;    /* 48F4 */
			uint16_t maggie_x_offset;    /* 48F2 */
			uint8_t entry_digit_state;    /* 48F1 */
		};
		/* name_entry_set_up, name_entry_type_initials */
		struct
		{
			uint8_t pad_171[0xF];
			uint8_t entry_player;    /* 48F0 */
		};
		/* obstacle_raise_floor */
		struct
		{
			uint8_t pad_172[0xA];
			uint8_t floor_raise_steps;    /* 48F5 */
		};
		/* obstacle_rebound_fall */
		struct
		{
			uint8_t pad_173[0xF];
			int8_t rebound_x_speed_high;    /* 48F0 */
		};
		/* orbit_offset */
		struct
		{
			uint8_t pad_174[0x10];
			uint8_t orbit_quarter_angle;    /* 48EF */
			uint8_t pad_175[0x1];
			uint16_t orbit_angle_and_radius;    /* 48EC */
			uint8_t orbit_y_offset_low;    /* 48EB */
			uint8_t orbit_y_offset_high;    /* 48EA */
			uint8_t orbit_x_offset_low;    /* 48E9 */
			uint8_t orbit_x_offset_high;    /* 48E8 */
		};
		struct
		{
			uint8_t pad_176[0x12];
			uint8_t orbit_radius;    /* 48ED */
			uint8_t orbit_angle;    /* 48EC */
		};
		/* orbit_offset, teacup_goon */
		struct
		{
			uint8_t pad_177[0x14];
			int16_t orbit_y_offset;    /* 48EA */
			int16_t orbit_x_offset;    /* 48E8 */
		};
		/* palette_effect */
		struct
		{
			uint8_t pad_178[0xF];
			uint8_t palette_effect_colours_left;    /* 48F0 */
		};
		/* palette_job */
		struct
		{
			uint8_t pad_179[0xE];
			uint8_t palette_fade_colours_left;    /* 48F1 */
			uint8_t palette_fade_brightens;    /* 48F0 */
		};
		/* palette_job_clear */
		struct
		{
			uint8_t pad_180[0xE];
			uint8_t palette_clear_bits;    /* 48F1 */
			uint8_t palette_clear_range;    /* 48F0 */
		};
		/* palette_job_load_sets */
		struct
		{
			uint8_t pad_181[0xE];
			uint8_t palette_loads_left;    /* 48F1 */
			uint8_t palette_loads_wanted;    /* 48F0 */
		};
		/* place_child_object */
		struct
		{
			uint8_t pad_182[0x16];
			int16_t child_dx;    /* 48E8 */
		};
		/* player_check_motion */
		struct
		{
			uint8_t pad_183[0x6];
			int16_t player_x_limit;    /* 48F8 */
		};
		/* player_check_motion, player_floor_against_height */
		struct
		{
			uint8_t pad_184[0xD];
			uint8_t player_floor_priority;    /* 48F2 */
		};
		/* player_check_screen_edges */
		struct
		{
			uint8_t pad_185[0x4];
			int16_t screen_right_edge;    /* 48FA */
			int16_t screen_left_edge;    /* 48F8 */
			uint8_t pad_186[0x7];
			uint8_t edge_floor_priority;    /* 48F0 */
		};
		/* player_find_entry_floor */
		struct
		{
			uint8_t pad_187[0xD];
			uint8_t entry_places_left;    /* 48F2 */
		};
		/* player_find_entry_floor, player_run, player_start_jump_in */
		struct
		{
			uint8_t pad_188[0xC];
			int8_t entry_floor_height;    /* 48F3 */
		};
		/* player_next_height_against_floor */
		struct
		{
			uint8_t pad_189[0xD];
			int8_t z_speed_sign;    /* 48F2 */
		};
		/* player_run, player_start_drop_in */
		struct
		{
			uint8_t pad_190[0xE];
			uint8_t entry_tries_left;    /* 48F1 */
		};
		/* player_team */
		struct
		{
			uint8_t pad_191[0xD];
			uint8_t team_animation_base;    /* 48F2 */
		};
		/* player_team_walk */
		struct
		{
			uint8_t pad_192[0xF];
			uint8_t team_attack_pressed;    /* 48F0 */
		};
		/* player_walk */
		struct
		{
			uint8_t pad_193[0xC];
			uint8_t walk_facing;    /* 48F3 */
		};
		/* players_update_second_sprites */
		struct
		{
			uint8_t pad_194[0xF];
			uint8_t second_sprites_left;    /* 48F0 */
		};
		/* post_bonus_2_scene_show, stage_end_show_players */
		struct
		{
			uint8_t pad_195[0xE];
			uint8_t shown_player_bit;    /* 48F1 */
			uint8_t shown_player;    /* 48F0 */
		};
		/* print_game_text */
		struct
		{
			uint8_t pad_196[0x17];
			uint8_t game_text_colour;    /* 48E8 */
		};
		/* print_sprite_letter, put_sprite, unused_print_sprite_code */
		struct
		{
			uint8_t pad_197[0x16];
			uint16_t sprite_text_code;    /* 48E8 */
		};
		/* request */
		struct
		{
			uint8_t pad_198[0x15];
			uint8_t palette_request_saved_bank;    /* 48EA */
		};
		/* request, request_palette_fade, request_white_flash */
		struct
		{
			uint8_t pad_199[0x16];
			uint16_t palette_request_word;    /* 48E8 */
		};
		struct
		{
			uint8_t pad_200[0x16];
			uint8_t palette_request_argument;    /* 48E9 */
			uint8_t palette_request_bits;    /* 48E8 */
		};
		/* request_palette_fade */
		struct
		{
			uint8_t pad_201[0x14];
			uint16_t palette_fade_ranges;    /* 48EA */
		};
		struct
		{
			uint8_t pad_202[0x14];
			uint8_t palette_fade_ranges_low;    /* 48EB */
			uint8_t palette_fade_ranges_high;    /* 48EA */
		};
		/* request_white_flash */
		struct
		{
			uint8_t pad_203[0x14];
			uint16_t white_flash_priorities;    /* 48EA */
		};
		struct
		{
			uint8_t pad_204[0x14];
			uint8_t white_flash_priorities_low;    /* 48EB */
			uint8_t white_flash_priorities_high;    /* 48EA */
		};
		/* robot_put_in_pieces */
		struct
		{
			uint8_t pad_205[0xB];
			uint8_t robot_pieces_left;    /* 48F4 */
		};
		/* scaled_sine_from_table, walk_sine_from_table */
		struct
		{
			uint8_t pad_206[0x13];
			int8_t sine_direction;    /* 48EC */
		};
		/* set_object_priority, set_step_sprite_priority */
		struct
		{
			uint8_t pad_207[0x5];
			uint8_t step_sprite_priority;    /* 48FA */
		};
		/* set_object_priority, write_object_sprites, write_shadow_sprite */
		struct
		{
			uint8_t pad_208[0x4];
			uint8_t object_sprite_priority;    /* 48FB */
		};
		/* shaking_scenery_drop_food */
		struct
		{
			uint8_t pad_209[0xF];
			uint8_t food_state;    /* 48F0 */
		};
		/* sort_objects_by_depth */
		struct
		{
			uint8_t pad_210[0xD];
			uint8_t sort_slots_left;    /* 48F2 */
			uint8_t next_sprite_number;    /* 48F1 */
			uint8_t depth_rows_left;    /* 48F0 */
		};
		/* stage_2_end_players_look_around, stage_2_end_put_players, stage_end_put_jumpers */
		struct
		{
			uint8_t pad_211[0xE];
			uint8_t scene_player;    /* 48F1 */
			uint8_t scene_player_bit;    /* 48F0 */
		};
		/* stage_3_boss_move, stage_boss_turn_toward */
		struct
		{
			uint8_t pad_212[0xF];
			uint8_t turning_direction;    /* 48F0 */
		};
		/* stage_7_boss_keep_in_y */
		struct
		{
			uint8_t pad_213[0xD];
			uint16_t area_next_y_low;    /* 48F1 */
			uint8_t area_next_y_high;    /* 48F0 */
		};
		struct
		{
			uint8_t pad_214[0xE];
			uint8_t area_next_y_pixels;    /* 48F1 */
		};
		/* stage_7_boss_order_throws */
		struct
		{
			uint8_t pad_215[0xE];
			uint8_t helper_throws_left;    /* 48F1 */
			uint8_t throw_helper;    /* 48F0 */
		};
		/* stage_7_boss_put_in */
		struct
		{
			uint8_t pad_216[0xF];
			uint8_t boss_helper_number;    /* 48F0 */
		};
		/* stage_7_end_board, stage_7_end_take_off, stage_8_start_show */
		struct
		{
			uint8_t pad_217[0xE];
			uint8_t rider_bits;    /* 48F1 */
			uint8_t scene_riders_left;    /* 48F0 */
		};
		/* stage_7_end_move_riders, stage_7_end_zoom_riders, stage_8_start_descend, stage_8_start_stop */
		struct
		{
			uint8_t pad_218[0xF];
			uint8_t scene_objects_left;    /* 48F0 */
		};
		/* stage_7_scene_lift */
		struct
		{
			uint8_t pad_219[0xF];
			uint8_t lift_items_left;    /* 48F0 */
		};
		/* stage_7_scene_move_chain, stage_7_scene_put_chain */
		struct
		{
			uint8_t pad_220[0xF];
			uint8_t chain_links_left;    /* 48F0 */
		};
		/* stage_7_scene_put_chain */
		struct
		{
			uint8_t pad_221[0x4];
			uint16_t chain_last_link;    /* 48FA */
		};
		/* stage_7_scene_set_up */
		struct
		{
			uint8_t pad_222[0xE];
			int16_t scene_x_offset;    /* 48F0 */
		};
		/* stage_8_boss_bomb_throw */
		struct
		{
			uint8_t pad_223[0x6];
			int16_t bomb_distance;    /* 48F8 */
			uint8_t pad_224[0x7];
			int8_t bomb_spread;    /* 48F0 */
		};
		/* stage_8_boss_run_around, stage_8_boss_throw */
		struct
		{
			uint8_t pad_225[0xF];
			uint8_t bombs_left;    /* 48F0 */
		};
		/* stage_8_end_reunion */
		struct
		{
			uint8_t pad_226[0x2];
			uint16_t reunion_walker_stop_offset;    /* 48FC */
			uint16_t reunion_walker_x;    /* 48FA */
			uint16_t reunion_standing_x;    /* 48F8 */
			uint8_t pad_227[0x6];
			uint8_t reunion_player_bits;    /* 48F1 */
			uint8_t reunion_player;    /* 48F0 */
		};
		/* stage_8_start_show */
		struct
		{
			uint8_t pad_228[0xD];
			uint8_t rider_kind;    /* 48F2 */
		};
		/* stage_end_put_jumpers */
		struct
		{
			uint8_t pad_229[0xD];
			uint8_t jumper_order;    /* 48F2 */
		};
		/* start_object_from_setup */
		struct
		{
			uint8_t pad_230[0xF];
			uint8_t setup_attributes;    /* 48F0 */
		};
		/* story */
		struct
		{
			uint8_t pad_231[0xE];
			uint8_t story_player_bits;    /* 48F1 */
			uint8_t story_players_left;    /* 48F0 */
		};
		/* story_actor_place_players */
		struct
		{
			uint8_t pad_232[0x4];
			uint16_t place_players_y;    /* 48FA */
			uint16_t place_players_x;    /* 48F8 */
		};
		/* story_actor_run */
		struct
		{
			uint8_t pad_233[0x4];
			uint16_t actor_reach_centre_x;    /* 48FA */
			uint16_t actor_reach;    /* 48F8 */
		};
		/* teacup_goon */
		struct
		{
			uint8_t pad_234[0xE];
			uint8_t ride_part_angle;    /* 48F1 */
			uint8_t ride_parts_left;    /* 48F0 */
		};
		/* test_options_open, test_print_coinage */
		struct
		{
			uint8_t pad_235[0xF];
			uint8_t test_coinage_line;    /* 48F0 */
		};
		/* unused_print_sprite_code */
		struct
		{
			uint8_t pad_236[0x15];
			uint8_t sprite_code_index;    /* 48EA */
		};
		/* unused_show_debug_values */
		struct
		{
			uint8_t pad_237[0xE];
			uint16_t debug_value;    /* 48F0 */
		};
		struct
		{
			uint8_t pad_238[0xE];
			uint8_t debug_value_low;    /* 48F1 */
			uint8_t debug_value_high;    /* 48F0 */
		};
		/* unused_take_floor_height_and_priority, unused_take_floor_priority */
		struct
		{
			uint8_t pad_239[0x17];
			uint8_t floor_priority_bits;    /* 48E8 */
		};
		/* wave_sine */
		struct
		{
			uint8_t pad_240[0x12];
			int16_t wave_sine_value;    /* 48EC */
			uint8_t pad_241[0x1];
			uint8_t wave_sine_quarter;    /* 48EA */
			uint8_t wave_sine_size;    /* 48E9 */
			uint8_t wave_sine_angle;    /* 48E8 */
		};
		struct
		{
			uint8_t pad_242[0x12];
			uint8_t wave_sine_low;    /* 48ED */
			uint8_t wave_sine_high;    /* 48EC */
		};
		/* wrestler_approach */
		struct
		{
			uint8_t pad_243[0xF];
			uint8_t attack_roll;    /* 48F0 */
		};
		/* write_object_sprites */
		struct
		{
			uint16_t zoomed_offset;    /* 48FE */
			uint8_t pad_244[0x8];
			uint8_t sprite_flipped;    /* 48F5 */
			uint8_t pad_245[0x4];
			uint8_t zoom_offset_negative;    /* 48F0 */
			uint8_t pad_246[0x4];
			uint8_t zoom_offset;    /* 48EB */
			uint16_t zoomed_object;    /* 48E9 */
		};
	};
	uint8_t flip_screen;    /* 485F */
	uint8_t demo_number;    /* 485E */
	uint8_t layer_clear_pending;    /* 485D */
	uint8_t pad_247[0x1];
	uint8_t players_joined;    /* 485B */
	uint8_t lives_per_credit;    /* 485A */
	union
	{
		struct
		{
			uint8_t pad_248[0x1];
			uint8_t random_number;    /* 4858 */
		};
		/* next_random */
		int16_t random_state;    /* 4858 */
	};
	uint8_t player_count;    /* 4857 */
	uint8_t sprites_pending;    /* 4856 */
	uint8_t pad_249[0x4];
	uint8_t coins_inserted;    /* 4851 */
	uint8_t players_playing;    /* 4850 */
	uint8_t player_controls[16];    /* 4840 */
	uint8_t coin_inputs_before;    /* 483F */
	uint8_t coin_inputs_last;    /* 483E */
	uint8_t coin_inputs;    /* 483D */
	uint8_t pad_250[0x1];
	uint8_t separate_coin_slots;    /* 483B */
	uint8_t first_credit_extra_coins;    /* 483A */
	uint8_t four_coin_slots;    /* 4839 */
	uint16_t credits;    /* 4837 */
	uint8_t pad_251[0x6];
	uint16_t slot_4_credits;    /* 482F */
	uint8_t pad_252[0x6];
	uint16_t slot_3_credits;    /* 4827 */
	uint8_t pad_253[0x1];
	uint8_t slot_2_credits_per_coins;    /* 4825 */
	uint8_t slot_2_coins_per_credit;    /* 4824 */
	uint8_t slot_2_counter_time;    /* 4823 */
	uint8_t slot_2_counter_pulses;    /* 4822 */
	uint8_t pad_254[0x1];
	uint16_t slot_2_credits;    /* 481F */
	uint8_t slot_1_credit_given;    /* 481E */
	uint8_t slot_1_credits_per_coins;    /* 481D */
	uint8_t slot_1_coins_per_credit;    /* 481C */
	uint8_t slot_1_counter_time;    /* 481B */
	uint8_t slot_1_counter_pulses;    /* 481A */
	uint8_t slot_1_coins;    /* 4819 */
	uint16_t slot_credits;    /* 4817 */
	uint16_t frame_count;    /* 4815 */
	uint8_t difficulty_setting;    /* 4814 */
	uint8_t attract_sound;    /* 4813 */
	uint8_t frame_busy;    /* 4812 */
	uint8_t in_attract;    /* 4811 */
	uint8_t cabinet_outputs;    /* 4810 */
	uint8_t pad_255[0x1];
	uint8_t window_bank;    /* 480E */
	uint8_t unused_mode_byte;    /* 480D */
	union
	{
		struct
		{
			uint16_t step_timer;    /* 480B */
			uint8_t page_wait;    /* 480A */
		};
		struct
		{
			uint8_t pad_256[0x1];
			uint16_t scene_timer;    /* 480A */
		};
		struct
		{
			uint8_t pad_257[0x1];
			uint8_t step_wait;    /* 480B */
		};
	};
	uint8_t attract_timer;    /* 4809 */
	uint16_t unused_mode_word;    /* 4807 */
	uint8_t step_countdown;    /* 4806 */
	uint8_t step_subphase;    /* 4805 */
	uint8_t step_phase;    /* 4804 */
	uint8_t game_step;    /* 4803 */
	uint8_t mode_phase;    /* 4802 */
	uint8_t mode_step;    /* 4801 */
	uint8_t game_mode;    /* 4800 */
	uint8_t floor_map[2048];    /* 4000 */
	uint8_t pad_258[0x200];
	struct palette_job palette_job_slots[64];    /* 3C00 */
	uint8_t pad_259[0x390];
	union
	{
		uint8_t name_entry_variables[48];    /* 3840 */
		struct
		{
			uint8_t pad_260[0x8];
			uint8_t name_entry_ranking[8];    /* 3860 */
			int16_t name_entry_time;    /* 385E */
			uint8_t name_entry_initials[12];    /* 3852 */
			uint8_t name_entry_records[16];    /* 3842 */
			uint8_t pad_261[0x1];
			uint8_t name_entry_state;    /* 3840 */
		};
	};
	uint8_t pad_262[0x1F40];
	union
	{
		uint8_t scene_variables[32];    /* 18E0 */
		struct
		{
			uint8_t pad_263[0x3];
			uint8_t maggie_rescuer;    /* 18FC */
			uint16_t reunion_camera_y;    /* 18FA */
			uint16_t reunion_camera_x;    /* 18F8 */
			int16_t reunion_spot_y;    /* 18F6 */
			uint16_t reunion_spot_x;    /* 18F4 */
			uint16_t chain_end_link;    /* 18F2 */
			uint16_t chain_lead_link;    /* 18F0 */
			uint8_t pad_264[0x1];
			uint8_t dream_wave_line_size;    /* 18EE */
			uint8_t dream_wave_size;    /* 18ED */
			uint8_t dream_wave_step;    /* 18EC */
			uint8_t bonus_1_presses[4];    /* 18E8 */
			uint16_t scene_second_palette_effect;    /* 18E6 */
			uint16_t scene_palette_effect;    /* 18E4 */
			uint16_t scene_wait;    /* 18E2 */
			uint8_t scene_substate;    /* 18E1 */
			uint8_t scene_state;    /* 18E0 */
		};
		struct
		{
			uint8_t pad_265[0xC];
			uint8_t dream_wave_hold_frames;    /* 18F3 */
			uint8_t pad_266[0x1];
			uint8_t bonus_title_step;    /* 18F1 */
			uint16_t bonus_title_frames;    /* 18EF */
			uint8_t pad_267[0x6];
			uint16_t scene_second_wait;    /* 18E7 */
			int16_t scene_layer_a_speed;    /* 18E5 */
			uint8_t pad_268[0x1];
			uint8_t scene_short_wait;    /* 18E3 */
			uint8_t scene_countdown;    /* 18E2 */
		};
		/* bonus_1 */
		struct
		{
			uint8_t pad_269[0x11];
			uint8_t bonus_1_intro_player;    /* 18EE */
			uint8_t bonus_1_press_sound_frames;    /* 18ED */
			uint8_t bonus_1_balloons_gone;    /* 18EC */
			uint8_t pad_270[0x7];
			uint8_t bonus_1_flight_waits;    /* 18E4 */
		};
		/* dream_wave */
		struct
		{
			uint8_t pad_271[0xD];
			uint16_t dream_wave_unread_word;    /* 18F1 */
			uint8_t pad_272[0x5];
			uint8_t dream_wave_phase;    /* 18EB */
			uint8_t dream_wave_line;    /* 18EA */
		};
		/* ending */
		struct
		{
			uint8_t pad_273[0x15];
			uint8_t ending_scroll_wait;    /* 18EA */
			uint8_t ending_family_step;    /* 18E9 */
			uint16_t ending_family_frames;    /* 18E7 */
			uint8_t staff_roll_line;    /* 18E6 */
			uint8_t pad_274[0x1];
			uint8_t staff_roll_wait;    /* 18E4 */
		};
		/* stage_1_end */
		struct
		{
			uint8_t pad_275[0x19];
			uint16_t police_car_part_3;    /* 18E5 */
			uint16_t police_car_part_2;    /* 18E3 */
			uint16_t police_car_part_1;    /* 18E1 */
		};
		/* stage_7_scene */
		struct
		{
			uint8_t pad_276[0x10];
			uint16_t chain_spacing;    /* 18EE */
			uint8_t chain_links_moved;    /* 18ED */
		};
		/* stage_7_scene, stage_8_start */
		struct
		{
			uint8_t pad_277[0x13];
			int16_t scene_layer_b_speed;    /* 18EB */
		};
		/* story_1 */
		struct
		{
			uint8_t pad_278[0x17];
			uint16_t story_1_palette_effect;    /* 18E7 */
		};
	};
	union
	{
		uint8_t object_run_variables[128];    /* 1860 */
		struct
		{
			uint8_t pad_279[0x41];
			uint8_t enemy_random_number;    /* 189E */
			uint8_t pad_280[0x1];
			uint8_t hold_both_scrolls;    /* 189C */
			uint8_t pad_281[0xF];
			uint8_t dreamland_boss_phase_vitality;    /* 188C */
			uint8_t floor_raise_height;    /* 188B */
			uint8_t pad_282[0x1];
			uint16_t dreamland_chain_x_offset;    /* 1888 */
			int16_t enemy_walk_speed;    /* 1886 */
			uint8_t enemies_allowed;    /* 1885 */
			uint8_t police_car_stop_signal;    /* 1884 */
			uint8_t enemies_entered;    /* 1883 */
			uint8_t pad_283[0x1];
			uint8_t unread_teacup_byte;    /* 1881 */
			uint8_t enemies_present_last_frame;    /* 1880 */
			uint8_t rising_scenery_cue;    /* 187F */
			uint8_t ninjas_dismissed;    /* 187E */
			uint8_t girl_with_food_leave_count;    /* 187D */
			uint8_t girl_with_food_drop_count;    /* 187C */
			uint8_t knockdown_turn;    /* 187B */
			uint8_t child_objects_in_play;    /* 187A */
			uint8_t list_1_objects_in_play;    /* 1879 */
			uint8_t walk_delay_turn;    /* 1878 */
			uint8_t attackers_per_player_limit;    /* 1877 */
			uint8_t enemies_present;    /* 1876 */
			uint8_t pad_284[0x1];
			uint8_t stage_player_count;    /* 1874 */
			uint16_t nearest_player_found;    /* 1872 */
			uint16_t least_attacked_player;    /* 1870 */
		};
	};
	union
	{
		uint8_t stage_run_variables[32];    /* 1840 */
		struct
		{
			uint8_t pad_285[0x5];
			uint8_t player_balloons_off;    /* 185A */
			uint16_t player_drop_x;    /* 1858 */
			uint16_t unread_kept_word;    /* 1856 */
			uint16_t stage_kept_object_2;    /* 1854 */
			uint16_t stage_kept_object;    /* 1852 */
			uint8_t pad_286[0x1];
			uint8_t unused_stage_flag;    /* 1850 */
			uint8_t pad_287[0x1];
			uint8_t players_all_idle;    /* 184E */
			int8_t heavy_object_workers;    /* 184D */
			uint8_t players_idle_count;    /* 184C */
			uint8_t players_stop_request;    /* 184B */
			uint8_t object_group_count;    /* 184A */
			uint16_t running_player_values;    /* 1848 */
			uint8_t pad_288[0x1];
			uint8_t results_place;    /* 1846 */
			uint8_t results_boxes_placed;    /* 1845 */
			uint8_t results_last_result;    /* 1844 */
			uint16_t bonus_results_state_and_timer;    /* 1842 */
			uint16_t bonus_2_state_and_timer;    /* 1840 */
		};
		struct
		{
			uint8_t pad_289[0x1C];
			uint8_t bonus_results_timer;    /* 1843 */
			uint8_t bonus_results_state;    /* 1842 */
			uint8_t bonus_2_timer;    /* 1841 */
			uint8_t bonus_2_state;    /* 1840 */
		};
		/* player_request_scroll */
		struct
		{
			uint8_t pad_290[0x18];
			int16_t lower_others_line_y;    /* 1846 */
			int16_t upper_others_line_y;    /* 1844 */
			int16_t upper_scroll_line_y;    /* 1842 */
			int16_t lower_scroll_line_y;    /* 1840 */
		};
		/* stage_8_boss */
		struct
		{
			uint8_t pad_291[0xC];
			int16_t stage_8_boss_bomb_random;    /* 1852 */
		};
		/* stage_8_events */
		struct
		{
			uint8_t pad_292[0xB];
			uint8_t stage_8_events_wait;    /* 1854 */
		};
	};
#endif
};
#pragma pack(pop)

_Static_assert(sizeof(struct work_ram) == 0x47C0, "struct work_ram is the game's memory from its first variable on");

#define ram (*(struct work_ram *)memory_at(MEMORY_RAM_START, MEMORY_RAM_SIZE))
#define OBJECT_NUMBER(n) (&ELEMENT(ram.objects, (n)))    /* one of them, from 0 */

/* ---- links: a record that holds where another one is ----
   The game keeps a link as the 16-bit place of the record, which its state has byte for byte, and only what is here knows:
   X_of(record) is the record a link leads to, set_X(record, other) makes it lead to another. A link to none is 0, a place
   as any other to the game, which follows it now and then: NO_X, and not NULL. */

#define NO_OBJECT OBJECT(0)
#define NO_PALETTE_JOB PALETTE_JOB(0)
#define COIN_SLOT_NUMBER(n) AFTER(COIN_SLOT(ADDRESS(&ram.slot_credits)), (n))    /* one of the coin slots, from 0 */
#define DEMO_PLAYBACK_NUMBER(n) AFTER(DEMO_PLAYBACK(ADDRESS(&ram.demo_frames)), (n))    /* the controls a demo plays */
#define DEPTH_ROW_NUMBER(n) AFTER(DEPTH_ROW(MEMORY_DEPTH_ROWS), (n))    /* what is drawn from two lines of depth, from 0 */
#define FLOOR_MAP_CELL_NUMBER(n) AFTER(FLOOR_MAP_CELL(ADDRESS(&ram.floor_map)), (n))    /* a cell of the floor's map, from 0 */
#define HIGH_SCORE_RECORD_NUMBER(n) AFTER(HIGH_SCORE_RECORD(ADDRESS(&ram.high_scores)), (n))    /* a line of the high scores, from 0 */
#define NAME_ENTRY_RANK_NUMBER(n) AFTER(NAME_ENTRY_RANK(ADDRESS(&ram.name_entry_ranking)), (n))    /* a player by the score, from 0, the best */
#define NAME_ENTRY_SLOT_NUMBER(n) AFTER(NAME_ENTRY_SLOT(ADDRESS(&ram.name_entry_records)), (n))    /* a player's name entry, from 0 */
#define NAME_INITIALS_NUMBER(n) AFTER(NAME_INITIALS(ADDRESS(&ram.name_entry_initials)), (n))    /* the initials a player types, from 0 */
#define PALETTE_JOB_NUMBER(n) AFTER(PALETTE_JOB(palette_jobs), (n))    /* one of the palettes' jobs, from 0 */
#define PLAYER_INPUT_NUMBER(n) AFTER(PLAYER_INPUT(ADDRESS(&ram.player_controls)), (n))    /* the controls of a player, from 0 */
#define PLAYER_VALUES_NUMBER(n) AFTER(PLAYER_VALUES(ADDRESS(&ram.player_variables)), (n))    /* the variables of a player, from 0 */
#define QUEUED_JOB_NUMBER(n) AFTER(QUEUED_JOB(ADDRESS(&ram.job_queue)), (n))    /* a job of the queue, from 0 */
#define QUEUED_SOUND_NUMBER(n) AFTER(QUEUED_SOUND(ADDRESS(&ram.sound_queue)), (n))    /* a sound command of the queue, from 0 */
#define SPRITE_ENTRY_NUMBER(n) AFTER(SPRITE_ENTRY(MEMORY_SPRITES), (n))    /* one of the sprites, from 0 */

/* Which one of theirs a record is, from 0; -1 of one before them */
static inline int object_number(const struct object *object)
{
	const uint16_t place = ADDRESS(object), first = ADDRESS(OBJECT_NUMBER(0));

	return place < first ? -1 : (place - first) / (int)sizeof *object;
}

/* Which one of theirs a record is, from 0; -1 of one before them */
static inline int queued_job_number(const struct queued_job *queued_job)
{
	const uint16_t place = ADDRESS(queued_job), first = ADDRESS(QUEUED_JOB_NUMBER(0));

	return place < first ? -1 : (place - first) / (int)sizeof *queued_job;
}

/* Which one of theirs a record is, from 0; -1 of one before them */
static inline int queued_sound_number(const struct queued_sound *queued_sound)
{
	const uint16_t place = ADDRESS(queued_sound), first = ADDRESS(QUEUED_SOUND_NUMBER(0));

	return place < first ? -1 : (place - first) / (int)sizeof *queued_sound;
}

/* Whether an object is one of the enemies' */
static inline int is_enemy(const struct object *object)
{
	return object_number(object) >= 14 && object_number(object) < 22;
}

/* Whether an object is one of the players', whose second sprites are among them */
static inline int is_player(const struct object *object)
{
	return object_number(object) >= 0 && object_number(object) < 8;
}

/* The whole record to 0 */
static inline void clear_object(struct object *object)
{
	fill_words(ADDRESS(object), 0u, 0x30u);
}

/* Whether what a player holds is an object: a weapon of theirs is held as its number */
static inline int holds_object(const struct object *object)
{
	return (object->player.held >> 8) != 0u;
}

static inline void set_bonus_2_player_variables(const struct player_values *player_values)
{
	ram.bonus_2_player_variables = ADDRESS(player_values);
}

static inline struct object *chain_end_link(void)
{
	return OBJECT(ram.chain_end_link);
}

static inline void set_chain_end_link(const struct object *object)
{
	ram.chain_end_link = ADDRESS(object);
}

static inline struct object *chain_head_link(void)
{
	return OBJECT(ram.chain_head_link);
}

static inline void set_chain_head_link(const struct object *object)
{
	ram.chain_head_link = ADDRESS(object);
}

static inline struct object *chain_last_link(void)
{
	return OBJECT(ram.chain_last_link);
}

static inline void set_chain_last_link(const struct object *object)
{
	ram.chain_last_link = ADDRESS(object);
}

static inline struct object *chain_lead_link(void)
{
	return OBJECT(ram.chain_lead_link);
}

static inline void set_chain_lead_link(const struct object *object)
{
	ram.chain_lead_link = ADDRESS(object);
}

static inline struct floor_map_cell *floor_map_place(void)
{
	return FLOOR_MAP_CELL(ram.floor_map_place);
}

static inline void set_floor_map_place(const struct floor_map_cell *floor_map_cell)
{
	ram.floor_map_place = ADDRESS(floor_map_cell);
}

static inline struct sprite_entry *free_slot_sprites(void)
{
	return SPRITE_ENTRY(ram.free_slot_sprites);
}

static inline void set_free_slot_sprites(const struct sprite_entry *sprite_entry)
{
	ram.free_slot_sprites = ADDRESS(sprite_entry);
}

static inline struct object *hurry_up_object(void)
{
	return OBJECT(ram.hurry_up_object);
}

static inline void set_hurry_up_object(const struct object *to)
{
	ram.hurry_up_object = ADDRESS(to);
}

static inline struct queued_job *job_queue_read(void)
{
	return QUEUED_JOB(ram.job_queue_read);
}

static inline void set_job_queue_read(const struct queued_job *queued_job)
{
	ram.job_queue_read = ADDRESS(queued_job);
}

static inline struct queued_job *job_queue_write(void)
{
	return QUEUED_JOB(ram.job_queue_write);
}

static inline void set_job_queue_write(const struct queued_job *queued_job)
{
	ram.job_queue_write = ADDRESS(queued_job);
}

static inline struct object *least_attacked_player(void)
{
	return OBJECT(ram.least_attacked_player);
}

static inline void set_least_attacked_player(const struct object *object)
{
	ram.least_attacked_player = ADDRESS(object);
}

static inline struct object *nearest_player_found(void)
{
	return OBJECT(ram.nearest_player_found);
}

static inline void set_nearest_player_found(const struct object *object)
{
	ram.nearest_player_found = ADDRESS(object);
}

static inline struct object *police_car_part_1(void)
{
	return OBJECT(ram.police_car_part_1);
}

static inline void set_police_car_part_1(const struct object *object)
{
	ram.police_car_part_1 = ADDRESS(object);
}

static inline struct object *police_car_part_2(void)
{
	return OBJECT(ram.police_car_part_2);
}

static inline void set_police_car_part_2(const struct object *object)
{
	ram.police_car_part_2 = ADDRESS(object);
}

static inline struct object *police_car_part_3(void)
{
	return OBJECT(ram.police_car_part_3);
}

static inline void set_police_car_part_3(const struct object *object)
{
	ram.police_car_part_3 = ADDRESS(object);
}

static inline struct object *previous_target(void)
{
	return OBJECT(ram.previous_target);
}

static inline void set_previous_target(const struct object *object)
{
	ram.previous_target = ADDRESS(object);
}

static inline struct byte_variable *profile_count_address(void)
{
	return BYTE_VARIABLE(ram.profile_count_address);
}

static inline struct player_values *running_player_values(void)
{
	return PLAYER_VALUES(ram.running_player_values);
}

static inline void set_running_player_values(const struct player_values *to)
{
	ram.running_player_values = ADDRESS(to);
}

static inline struct palette_job *scene_palette_effect(void)
{
	return PALETTE_JOB(ram.scene_palette_effect);
}

static inline void set_scene_palette_effect(const struct palette_job *palette_job)
{
	ram.scene_palette_effect = ADDRESS(palette_job);
}

static inline struct palette_job *scene_second_palette_effect(void)
{
	return PALETTE_JOB(ram.scene_second_palette_effect);
}

static inline void set_scene_second_palette_effect(const struct palette_job *palette_job)
{
	ram.scene_second_palette_effect = ADDRESS(palette_job);
}

static inline struct queued_sound *sound_queue_read(void)
{
	return QUEUED_SOUND(ram.sound_queue_read);
}

static inline void set_sound_queue_read(const struct queued_sound *queued_sound)
{
	ram.sound_queue_read = ADDRESS(queued_sound);
}

static inline struct queued_sound *sound_queue_write(void)
{
	return QUEUED_SOUND(ram.sound_queue_write);
}

static inline void set_sound_queue_write(const struct queued_sound *queued_sound)
{
	ram.sound_queue_write = ADDRESS(queued_sound);
}

static inline struct object *stage_kept_object(void)
{
	return OBJECT(ram.stage_kept_object);
}

static inline void set_stage_kept_object(const struct object *to)
{
	ram.stage_kept_object = ADDRESS(to);
}

static inline struct object *stage_kept_object_2(void)
{
	return OBJECT(ram.stage_kept_object_2);
}

static inline void set_stage_kept_object_2(const struct object *to)
{
	ram.stage_kept_object_2 = ADDRESS(to);
}

static inline struct palette_job *story_1_palette_effect(void)
{
	return PALETTE_JOB(ram.story_1_palette_effect);
}

static inline void set_story_1_palette_effect(const struct palette_job *palette_job)
{
	ram.story_1_palette_effect = ADDRESS(palette_job);
}

static inline struct byte_variable *test_menu_cursor_variable(void)
{
	return BYTE_VARIABLE(ram.test_menu_cursor_variable);
}

static inline struct object *zoomed_object(void)
{
	return OBJECT(ram.zoomed_object);
}

static inline void set_zoomed_object(const struct object *to)
{
	ram.zoomed_object = ADDRESS(to);
}

static inline struct byte_variable *bonus_player_controls_pressed_of(const struct bonus_player *bonus_player)
{
	return BYTE_VARIABLE(bonus_player->controls_pressed);
}

static inline struct object *bonus_player_object_of(const struct bonus_player *bonus_player)
{
	return OBJECT(bonus_player->object);
}

static inline struct byte_variable *bonus_player_presses_of(const struct bonus_player *bonus_player)
{
	return BYTE_VARIABLE(bonus_player->presses);
}

static inline struct object *first_object_of(const struct depth_row *depth_row)
{
	return OBJECT(depth_row->first);
}

static inline void set_first_object(struct depth_row *depth_row, const struct object *object)
{
	depth_row->first = ADDRESS(object);
}

static inline struct player_counters *gauge_player_counters_of(const struct gauge_player *gauge_player)
{
	return PLAYER_COUNTERS(gauge_player->counters);
}

static inline struct byte_variable *gauge_player_health_of(const struct gauge_player *gauge_player)
{
	return BYTE_VARIABLE(gauge_player->health);
}

static inline struct player_values *gauge_player_lives_of(const struct gauge_player *gauge_player)
{
	return PLAYER_VALUES(gauge_player->lives);
}

static inline struct word_variable *gauge_player_score_of(const struct gauge_player *gauge_player)
{
	return WORD_VARIABLE(gauge_player->score);
}

static inline struct byte_variable *gauge_player_status_of(const struct gauge_player *gauge_player)
{
	return BYTE_VARIABLE(gauge_player->status);
}

static inline struct map_offset *layer_map_offset_x_of(const struct layer_map *layer_map)
{
	return MAP_OFFSET(layer_map->offset_x);
}

static inline struct map_offset *layer_map_offset_y_of(const struct layer_map *layer_map)
{
	return MAP_OFFSET(layer_map->offset_y);
}

static inline struct map_offset *layer_map_offset_y2_of(const struct layer_map *layer_map)
{
	return MAP_OFFSET(layer_map->offset_y2);
}

static inline struct scroll_axis *layer_map_scroll_x_of(const struct layer_map *layer_map)
{
	return SCROLL_AXIS(layer_map->scroll_x);
}

static inline struct scroll_axis *layer_map_scroll_y_of(const struct layer_map *layer_map)
{
	return SCROLL_AXIS(layer_map->scroll_y);
}

static inline struct scroll_axis *layer_scroll_x_of(const struct layer_scroll *layer_scroll)
{
	return SCROLL_AXIS(layer_scroll->x);
}

static inline struct scroll_axis *layer_scroll_y_of(const struct layer_scroll *layer_scroll)
{
	return SCROLL_AXIS(layer_scroll->y);
}

static inline struct byte_variable *name_entry_player_controls_held_of(const struct name_entry_player *name_entry_player)
{
	return BYTE_VARIABLE(name_entry_player->controls_held);
}

static inline struct byte_variable *name_entry_player_controls_pressed_of(const struct name_entry_player *name_entry_player)
{
	return BYTE_VARIABLE(name_entry_player->controls_pressed);
}

static inline struct name_initials *name_entry_player_initials_of(const struct name_entry_player *name_entry_player)
{
	return NAME_INITIALS(name_entry_player->initials);
}

static inline struct byte_variable *name_entry_player_repeat_wait_of(const struct name_entry_player *name_entry_player)
{
	return BYTE_VARIABLE(name_entry_player->repeat_wait);
}

static inline struct word_variable *name_entry_player_score_of(const struct name_entry_player *name_entry_player)
{
	return WORD_VARIABLE(name_entry_player->score);
}

static inline struct sprite_entry *name_entry_player_sprites_of(const struct name_entry_player *name_entry_player)
{
	return SPRITE_ENTRY(name_entry_player->sprites);
}

static inline void set_name_entry_slot_sprites(struct name_entry_slot *name_entry_slot, const struct sprite_entry *sprite_entry)
{
	name_entry_slot->sprites = ADDRESS(sprite_entry);
}

static inline struct palette_job *palette_effect_job_of(const struct object *object)
{
	return PALETTE_JOB(object->attract_marge_profile.palette_effect_job);
}

static inline void set_palette_effect_job(struct object *object, const struct palette_job *palette_job)
{
	object->attract_marge_profile.palette_effect_job = ADDRESS(palette_job);
}

static inline struct object *bear_chase_target_of(const struct object *object)
{
	return OBJECT(object->bear.chase_target);
}

static inline void set_bear_chase_target(struct object *object, const struct object *to)
{
	object->bear.chase_target = ADDRESS(to);
}

static inline struct object *blower_of(const struct object *object)
{
	return OBJECT(object->bonus_1.blower);
}

static inline struct object *flyer_of(const struct object *object)
{
	return OBJECT(object->bonus_1.flyer);
}

static inline struct object *middle_part_of(const struct object *object)
{
	return OBJECT(object->bonus_1.middle_part);
}

static inline struct object *other_half_of(const struct object *object)
{
	return OBJECT(object->boss_door.other_half);
}

static inline void set_other_half(struct object *object, const struct object *to)
{
	object->boss_door.other_half = ADDRESS(to);
}

static inline struct palette_job *shade_job_of(const struct object *object)
{
	return PALETTE_JOB(object->boss_shade.shade_job);
}

static inline void set_shade_job(struct object *object, const struct palette_job *palette_job)
{
	object->boss_shade.shade_job = ADDRESS(palette_job);
}

static inline struct object *owner_of(const struct object *object)
{
	return OBJECT(object->bouncing_prop.owner);
}

static inline struct object *piece_of(const struct object *object)
{
	return OBJECT(object->burns_breakout.piece);
}

static inline void set_piece(struct object *object, const struct object *to)
{
	object->burns_breakout.piece = ADDRESS(to);
}

static inline struct object *robot_of(const struct object *object)
{
	return OBJECT(object->burns_held_part.robot);
}

static inline void set_robot(struct object *object, const struct object *to)
{
	object->burns_held_part.robot = ADDRESS(to);
}

static inline struct object *held_part_of(const struct object *object)
{
	return OBJECT(object->burns_robot.held_part);
}

static inline void set_held_part(struct object *object, const struct object *to)
{
	object->burns_robot.held_part = ADDRESS(to);
}

static inline struct object *burns_robot_maggie_of(const struct object *object)
{
	return OBJECT(object->burns_robot.maggie);
}

static inline void set_burns_robot_maggie(struct object *object, const struct object *to)
{
	object->burns_robot.maggie = ADDRESS(to);
}

static inline struct object *target_player_of(const struct object *object)
{
	return OBJECT(object->burns_robot.target_player);
}

static inline void set_target_player(struct object *object, const struct object *to)
{
	object->burns_robot.target_player = ADDRESS(to);
}

static inline struct object *draw_next_of(const struct object *object)
{
	return OBJECT(object->draw_next);
}

static inline void set_draw_next(struct object *object, const struct object *to)
{
	object->draw_next = ADDRESS(to);
}

static inline struct object *chain_of(const struct object *object)
{
	return OBJECT(object->dreamland_boss.chain);
}

static inline void set_chain(struct object *object, const struct object *to)
{
	object->dreamland_boss.chain = ADDRESS(to);
}

static inline void set_chain_base(struct object *object, const struct object *to)
{
	object->dreamland_boss_chain.chain_base = ADDRESS(to);
}

static inline struct object *chain_head_of(const struct object *object)
{
	return OBJECT(object->dreamland_boss_chain.chain_head);
}

static inline void set_chain_head(struct object *object, const struct object *to)
{
	object->dreamland_boss_chain.chain_head = ADDRESS(to);
}

static inline struct object *dreamland_boss_chain_next_link_of(const struct object *object)
{
	return OBJECT(object->dreamland_boss_chain.next_link);
}

static inline void set_dreamland_boss_chain_next_link(struct object *object, const struct object *to)
{
	object->dreamland_boss_chain.next_link = ADDRESS(to);
}

static inline struct object *previous_link_of(const struct object *object)
{
	return OBJECT(object->dreamland_boss_chain.previous_link);
}

static inline void set_previous_link(struct object *object, const struct object *to)
{
	object->dreamland_boss_chain.previous_link = ADDRESS(to);
}

static inline struct object *chain_head_base_of(const struct object *object)
{
	return OBJECT(object->dreamland_boss_chain_head.chain_base);
}

static inline struct object *fat_goon_carried_object_of(const struct object *object)
{
	return OBJECT(object->fat_goon.carried_object);
}

static inline void set_fat_goon_carried_object(struct object *object, const struct object *to)
{
	object->fat_goon.carried_object = ADDRESS(to);
}

static inline struct object *fat_goon_thrower_carried_object_of(const struct object *object)
{
	return OBJECT(object->fat_goon_thrower.carried_object);
}

static inline void set_fat_goon_thrower_carried_object(struct object *object, const struct object *to)
{
	object->fat_goon_thrower.carried_object = ADDRESS(to);
}

static inline struct object *source_of(const struct object *object)
{
	return OBJECT(object->food_jump_out.source);
}

static inline void set_source(struct object *object, const struct object *to)
{
	object->food_jump_out.source = ADDRESS(to);
}

static inline struct object *football_player_chase_target_of(const struct object *object)
{
	return OBJECT(object->football_player.chase_target);
}

static inline void set_football_player_chase_target(struct object *object, const struct object *to)
{
	object->football_player.chase_target = ADDRESS(to);
}

static inline struct object *balloon_of(const struct object *object)
{
	return OBJECT(object->goon_descent.balloon);
}

static inline void set_balloon(struct object *object, const struct object *to)
{
	object->goon_descent.balloon = ADDRESS(to);
}

static inline struct object *hat_of(const struct object *object)
{
	return OBJECT(object->hat_goon_throw.hat);
}

static inline void set_hat(struct object *object, const struct object *to)
{
	object->hat_goon_throw.hat = ADDRESS(to);
}

static inline struct object *hitter_of(const struct object *object)
{
	return OBJECT(object->hit_by);
}

static inline void set_hitter(struct object *object, const struct object *to)
{
	object->hit_by = ADDRESS(to);
}

static inline struct object *player_of(const struct object *object)
{
	return OBJECT(object->hurry_up.player);
}

static inline void set_player(struct object *object, const struct object *to)
{
	object->hurry_up.player = ADDRESS(to);
}

static inline struct object *attack_object_of(const struct object *object)
{
	return OBJECT(object->krusty_balloon.attack_object);
}

static inline void set_attack_object(struct object *object, const struct object *to)
{
	object->krusty_balloon.attack_object = ADDRESS(to);
}

static inline struct object *krusty_balloon_target_of(const struct object *object)
{
	return OBJECT(object->krusty_balloon.target);
}

static inline void set_krusty_balloon_target(struct object *object, const struct object *to)
{
	object->krusty_balloon.target = ADDRESS(to);
}

static inline void set_krusty_balloon_shot_thrower(struct object *object, const struct object *to)
{
	object->krusty_balloon_shot.thrower = ADDRESS(to);
}

static inline struct object *mr_burns_maggie_of(const struct object *object)
{
	return OBJECT(object->mr_burns.maggie);
}

static inline void set_mr_burns_maggie(struct object *object, const struct object *to)
{
	object->mr_burns.maggie = ADDRESS(to);
}

static inline struct object *parent_of(const struct object *object)
{
	return OBJECT(object->parent);
}

static inline void set_parent(struct object *object, const struct object *to)
{
	object->parent = ADDRESS(to);
}

static inline struct object *held_object_of(const struct object *object)
{
	return OBJECT(object->player.held);
}

static inline void set_held_object(struct object *object, const struct object *to)
{
	object->player.held = ADDRESS(to);
}

static inline struct object *holder_of(const struct object *object)
{
	return OBJECT(object->player.holder);
}

static inline void set_holder(struct object *object, const struct object *to)
{
	object->player.holder = ADDRESS(to);
}

static inline struct object *object_hit_by(const struct object *object)
{
	return OBJECT(object->player.object_hit);
}

static inline void set_object_hit(struct object *object, const struct object *to)
{
	object->player.object_hit = ADDRESS(to);
}

static inline struct object *player_partner_of(const struct object *object)
{
	return OBJECT(object->player.partner);
}

static inline void set_player_partner(struct object *object, const struct object *to)
{
	object->player.partner = ADDRESS(to);
}

static inline struct object *burns_of(const struct object *object)
{
	return OBJECT(object->rescued_maggie.burns);
}

static inline void set_burns(struct object *object, const struct object *to)
{
	object->rescued_maggie.burns = ADDRESS(to);
}

static inline struct object *drift_target_of(const struct object *object)
{
	return OBJECT(object->rising_zombie.drift_target);
}

static inline void set_drift_target(struct object *object, const struct object *to)
{
	object->rising_zombie.drift_target = ADDRESS(to);
}

static inline struct object *speaker_of(const struct object *object)
{
	return OBJECT(object->speech_balloon.speaker);
}

static inline void set_speaker(struct object *object, const struct object *to)
{
	object->speech_balloon.speaker = ADDRESS(to);
}

static inline struct sprite_entry *sprites_of(const struct object *object)
{
	return SPRITE_ENTRY(object->sprites);
}

static inline void set_sprites(struct object *object, const struct sprite_entry *sprite_entry)
{
	object->sprites = ADDRESS(sprite_entry);
}

static inline struct object *stage_3_boss_chase_target_of(const struct object *object)
{
	return OBJECT(object->stage_3_boss.chase_target);
}

static inline void set_stage_3_boss_chase_target(struct object *object, const struct object *to)
{
	object->stage_3_boss.chase_target = ADDRESS(to);
}

static inline struct object *stage_3_boss_partner_of(const struct object *object)
{
	return OBJECT(object->stage_3_boss.partner);
}

static inline void set_stage_3_boss_partner(struct object *object, const struct object *to)
{
	object->stage_3_boss.partner = ADDRESS(to);
}

static inline struct object *helper_1_of(const struct object *object)
{
	return OBJECT(object->stage_7_boss.helper_1);
}

static inline struct object *helper_2_of(const struct object *object)
{
	return OBJECT(object->stage_7_boss.helper_2);
}

static inline struct object *helper_3_of(const struct object *object)
{
	return OBJECT(object->stage_7_boss.helper_3);
}

static inline struct object *helper_4_of(const struct object *object)
{
	return OBJECT(object->stage_7_boss.helper_4);
}

static inline struct object *stage_7_boss_target_of(const struct object *object)
{
	return OBJECT(object->stage_7_boss.target);
}

static inline void set_stage_7_boss_target(struct object *object, const struct object *to)
{
	object->stage_7_boss.target = ADDRESS(to);
}

static inline struct object *stage_7_link_next_link_of(const struct object *object)
{
	return OBJECT(object->stage_7_link.next_link);
}

static inline void set_stage_7_link_next_link(struct object *object, const struct object *to)
{
	object->stage_7_link.next_link = ADDRESS(to);
}

static inline struct object *pair_of(const struct object *object)
{
	return OBJECT(object->stage_7_link.pair);
}

static inline void set_pair(struct object *object, const struct object *to)
{
	object->stage_7_link.pair = ADDRESS(to);
}

static inline struct object *marked_player_of(const struct object *object)
{
	return OBJECT(object->stage_8_boss.marked_player);
}

static inline void set_marked_player(struct object *object, const struct object *to)
{
	object->stage_8_boss.marked_player = ADDRESS(to);
}

static inline struct object *stage_8_boss_bomb_thrower_of(const struct object *object)
{
	return OBJECT(object->stage_8_boss_bomb.thrower);
}

static inline struct object *child_actor_1_of(const struct object *object)
{
	return OBJECT(object->story_actor.child_actor_1);
}

static inline struct object *child_actor_2_of(const struct object *object)
{
	return OBJECT(object->story_actor.child_actor_2);
}

static inline void set_child_actor_2(struct object *object, const struct object *to)
{
	object->story_actor.child_actor_2 = ADDRESS(to);
}

static inline struct object *child_actor_3_of(const struct object *object)
{
	return OBJECT(object->story_actor.child_actor_3);
}

static inline struct object *script_target_of(const struct object *object)
{
	return OBJECT(object->story_actor.script_target);
}

static inline void set_script_target(struct object *object, const struct object *to)
{
	object->story_actor.script_target = ADDRESS(to);
}

static inline struct object *target_of(const struct object *object)
{
	return OBJECT(object->target);
}

static inline void set_target(struct object *object, const struct object *to)
{
	object->target = ADDRESS(to);
}

static inline struct object *hub_of(const struct object *object)
{
	return OBJECT(object->teacup_goon.hub);
}

static inline void set_hub(struct object *object, const struct object *to)
{
	object->teacup_goon.hub = ADDRESS(to);
}

static inline struct object *ride_hub_of(const struct object *object)
{
	return OBJECT(object->teacup_goon_ride_arm.ride_hub);
}

static inline void set_ride_hub(struct object *object, const struct object *to)
{
	object->teacup_goon_ride_arm.ride_hub = ADDRESS(to);
}

static inline struct object *device_of(const struct object *object)
{
	return OBJECT(object->woman_in_apron.device);
}

static inline void set_device(struct object *object, const struct object *to)
{
	object->woman_in_apron.device = ADDRESS(to);
}

static inline struct object *keeper_of(const struct object *object)
{
	return OBJECT(object->woman_in_apron_device.keeper);
}

static inline struct object *carried_goon_of(const struct object *object)
{
	return OBJECT(object->woman_in_green_carrier.carried_goon);
}

static inline void set_carried_goon(struct object *object, const struct object *to)
{
	object->woman_in_green_carrier.carried_goon = ADDRESS(to);
}

static inline struct object *wrestler_partner_of(const struct object *object)
{
	return OBJECT(object->wrestler.partner);
}

static inline void set_wrestler_partner(struct object *object, const struct object *to)
{
	object->wrestler.partner = ADDRESS(to);
}

static inline struct object *wrestler_target_of(const struct object *object)
{
	return OBJECT(object->wrestler.target);
}

static inline void set_wrestler_target(struct object *object, const struct object *to)
{
	object->wrestler.target = ADDRESS(to);
}

static inline struct object *object_in(const struct object_variable *object_variable)
{
	return OBJECT(object_variable->object);
}

static inline void set_object_in(struct object_variable *object_variable, const struct object *to)
{
	object_variable->object = ADDRESS(to);
}

static inline struct object *placement_object_of(const struct placement *placement)
{
	return OBJECT(placement->object);
}

static inline struct player_counters *player_countdown_of(const struct player *player)
{
	return PLAYER_COUNTERS(player->countdown);
}

static inline struct byte_variable *player_credit_given_of(const struct player *player)
{
	return BYTE_VARIABLE(player->credit_given);
}

static inline struct byte_variable *player_life_of(const struct player *player)
{
	return BYTE_VARIABLE(player->life);
}

static inline struct byte_variable *player_lives_of(const struct player *player)
{
	return BYTE_VARIABLE(player->lives);
}

static inline struct byte_variable *player_object_kind_of(const struct player *player)
{
	return BYTE_VARIABLE(player->object_kind);
}

static inline struct byte_variable *player_object_life_of(const struct player *player)
{
	return BYTE_VARIABLE(player->object_life);
}

static inline struct byte_variable *player_play_status_of(const struct player *player)
{
	return BYTE_VARIABLE(player->play_status);
}

static inline struct byte_variable *player_pressed_of(const struct player *player)
{
	return BYTE_VARIABLE(player->pressed);
}

static inline struct word_variable *player_score_of(const struct player *player)
{
	return WORD_VARIABLE(player->score);
}

static inline struct byte_variable *player_state_of(const struct player *player)
{
	return BYTE_VARIABLE(player->state);
}

static inline struct object *borrowed_object_of(const struct sprite_entry *sprite_entry)
{
	return OBJECT(sprite_entry->borrowed_object);
}

static inline void set_borrowed_object(struct sprite_entry *sprite_entry, const struct object *to)
{
	sprite_entry->borrowed_object = ADDRESS(to);
}

static inline struct object *child_in(const struct story_child_slot *story_child_slot)
{
	return OBJECT(story_child_slot->child);
}

static inline void set_child_in(struct story_child_slot *story_child_slot, const struct object *object)
{
	story_child_slot->child = ADDRESS(object);
}

static inline struct object *story_object_start_object_of(const struct story_object_start *story_object_start)
{
	return OBJECT(story_object_start->object);
}

#endif
