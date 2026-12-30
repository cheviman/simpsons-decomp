# The work RAM (4000-5FFF): inventory

Written by `python tools/ram_inventory.py` from `symbols.txt` and the C as it was before the work RAM
became a structure; no address here was read from the ROM. Offsets and addresses are hexadecimal.

## Totals

| What | How many |
|---|---|
| Macros over an address of the work RAM in `ram.h` | 893 |
| Different names among them | 599 |
| ... the whole program's | 243 |
| ... of a family of functions only (`scoped global`) | 357 |
| ... with no name yet (`unk_`) | 0 |
| Uses of a variable by its name in the C | 4629 |
| Uses of a variable's address (`NAME_ADDRESS`) | 90 |

## Records and objects

`uses` counts the C's accesses through the record's macro (`OBJECT(address)->field`); `odd words` are the 16-bit
fields at an odd offset, in the record itself and in the views each family of functions has of it.

| Record | Size | Uses | Views | Links to records | Odd words | Odd words in views |
|---|---|---|---|---|---|---|
| `object` | 60 | 14335 | 136 | 5 | 5 | 51 |
| `palette_job` | 08 | 87 | 6 | 0 | 0 | 4 |
| `sprite_entry` | 10 | 56 | 0 | 1 | 0 | 0 |
| `queued_job` | 02 | 4 | 0 | 0 | 0 | 0 |
| `player_input` | 04 | 13 | 0 | 0 | 0 | 0 |
| `player_values` | 08 | 26 | 0 | 0 | 0 | 0 |
| `coin_slot` | 08 | 22 | 0 | 0 | 0 | 0 |
| `player_counters` | 07 | 36 | 0 | 0 | 0 | 0 |
| `demo_playback` | 10 | 11 | 0 | 1 | 0 | 0 |
| `byte_variable` | 01 | 104 | 0 | 0 | 0 | 0 |
| `word_variable` | 02 | 33 | 0 | 0 | 0 | 0 |
| `bcd_word` | 02 | 4 | 0 | 0 | 0 | 0 |
| `floor_cell` | 01 | 21 | 0 | 0 | 0 | 0 |
| `name_initials` | 03 | 3 | 0 | 0 | 0 | 0 |
| `name_entry_rank` | 02 | 12 | 0 | 0 | 0 | 0 |
| `name_entry_slot` | 04 | 16 | 0 | 0 | 1 | 0 |
| `object_variable` | 02 | 7 | 0 | 1 | 0 | 0 |
| `story_child_slot` | 02 | 6 | 0 | 1 | 0 | 0 |
| `queued_sound` | 02 | 3 | 0 | 0 | 0 | 0 |
| `scroll_axis` | 03 | 27 | 0 | 0 | 0 | 0 |
| `map_offset` | 02 | 18 | 0 | 0 | 0 | 0 |
| `floor_map_cell` | 01 | 3 | 0 | 0 | 0 | 0 |
| `depth_row` | 02 | 2 | 0 | 1 | 0 | 0 |

`object`'s own: `x_speed` (0F), `y` (11), `z_speed` (19), `hit_by` (25), `sprites` (59).
`name_entry_slot`'s own: `sprites` (01).

`object`'s in the views, by offset: 01 `level`; 29 `distance`, `maggie`, `palette_effect_job`, `robot`, `scroll_x`, `speaker`, `width_zoom`; 2B `height_zoom`, `player`, `stop_offset`, `target`, `target_player`; 2D `growth`; 31 `acceleration_x`; 33 `acceleration_y`, `flyer`, `helper_3`, `partner`, `wander_x`; 35 `acceleration_z`, `helper_1`, `middle_part`; 37 `blower`, `helper_2`, `script_target`; 39 `helper_4`; 3B `lob_frames`, `throw_wait`; 3D `walk_time`; 3F `charge_time`, `held`; 41 `part_frames`, `partner`; 43 `child_actor_1`, `text`; 45 `child_actor_2`; 47 `child_actor_3`; 49 `child_actor_4`, `object_hit`; 4B `child_actor_5`, `holder`; 4D `child_actor_6`; 4F `child_actor_7`; 51 `child_actor_8`; 53 `attack_gravity`, `child_actor_9`; 55 `child_actor_10`; 57 `child_actor_11`.
`palette_job`'s in the views, by offset: 01 `colour`, `ranges`; 03 `frames_left`; 05 `ranges_left`.

The objects are 33 records of 60 bytes from 4A40 to 56A0 (`STRUCT_ARRAYS` in `tools/game_profile.py`). The ones the C
reaches by their number (466 uses): 0 (78), 1 (3), 2 (29), 3 (1), 4 (29), 5 (1), 6 (29), 7 (1), 8 (50), 9 (16), 10 (10), 11 (2), 12 (1), 14 (97), 15 (6), 16 (3), 18 (7), 20 (1), 22 (10), 26 (8), 27 (1), 29 (8), 30 (13), 31 (8), 32 (54).

Accesses a constant distance from the address a variable holds:

| Record | Distance | Uses | Whole records |
|---|---|---|---|
| `depth_row` | - 0x2u | 1 | yes |
| `floor_cell` | + 0x100u | 1 | yes |
| `floor_cell` | + 0x140u | 1 | yes |
| `floor_cell` | + 0x40u | 5 | yes |
| `floor_cell` | + 0x80u | 1 | yes |
| `floor_cell` | + 0xC0u | 1 | yes |
| `floor_cell` | - 0x40u | 3 | yes |
| `object` | + 0x540u | 2 | yes |
| `object` | + 0x60u | 182 | yes |
| `object` | + 0x840u | 22 | yes |
| `object` | - 0x540u | 5 | yes |
| `object` | - 0x60u | 7 | yes |
| `player_counters` | + 0x7u | 1 | yes |
| `player_counters` | + 0xEu | 1 | yes |
| `sprite_entry` | + 0x70u | 3 | yes |
| `sprite_entry` | - 0x10u | 10 | yes |
| `story_child_slot` | - 0x2u | 1 | yes |
| `word_variable` | + 0x60u | 1 | yes |
| `word_variable` | + 0x840u | 1 | yes |
| `word_variable` | - 0x8u | 1 | yes |

## Places with two uses

Bytes more than one name of `ram.h` covers, as runs. In the first list both names are the whole program's (a word and
its bytes, a field and the block it is in); in the second, families of functions give the same bytes a meaning each.

### The whole program's

| From | To | Names |  |
|---|---|---|---|
| 480B | 480B | 2 | `scene_timer`, `step_timer` |

### The families'

| From | To | Names |  |
|---|---|---|---|
| 4858 | 4858 | 2 | `random_number`, `random_state` |
| 48E8 | 48FF | 356 | `blank_width`, `chain_link_dx`, `chain_link_dx_high`, `child_dx`, `clear_slots_left`, `cleared_objects_left`, `cleared_words_left`, `direction_dx`, `direction_dx_high`, `fade_steps`, `fade_steps_high`, `floor_cell_column`, `floor_offset_x_sign`, `floor_priority_bits`, `free_slot_sprites`, `game_text_colour`, `hit_damage`, `land_at_height`, `map_layer`, `new_high_score_place`, `orbit_x_offset`, `orbit_x_offset_high`, `palette_request_bits`, `palette_request_word`, `palettes_to_load`, `placed_part_number`, `rank_place`, `ranked_score`, `shade_arguments`, `shade_vitality_step`, `sprite_text_code`, `tile_rom_pages_left`, `wave_sine_angle`, `blank_columns_left`, `chain_link_dx_low`, `cleared_object_words_left`, `direction_dx_low`, `fade_steps_low`, `floor_cell_column_low`, `floor_offset_x`, `floor_offset_x_pixels`, `high_score_moved_place`, `orbit_x_offset_low`, `palette_colours_left`, `palette_request_argument`, `rank_other_place`, `shade_effect_row`, `wave_sine_size`, `zoomed_object`, `blank_rows_left`, `chain_link_dz`, `chain_link_dz_high`, `direction_dy`, `direction_dy_high`, `fade_colour`, `fade_colour_high`, `floor_offset_x_fraction`, `high_score_place_found`, `high_score_words_left`, `orbit_y_offset`, `orbit_y_offset_high`, `palette_fade_ranges`, `palette_fade_ranges_high`, `palette_request_saved_bank`, `part_dx`, `rank_other_score`, `shade_new_level`, `sprite_code_index`, `wave_sine_quarter`, `white_flash_priorities`, `white_flash_priorities_high`, `blank_player`, `chain_link_dz_low`, `direction_dy_low`, `fade_colour_low`, `orbit_y_offset_low`, `palette_fade_ranges_low`, `part_dx_low`, `white_flash_priorities_low`, `zoom_offset`, `chain_direction`, `chain_direction_and_distance`, `direction_dx_sign`, `floor_offset_y_sign`, `floor_place_y`, `nearest_player_distance`, `nearest_player_distance_high`, `orbit_angle`, `orbit_angle_and_radius`, `sine_direction`, `wave_sine_high`, `wave_sine_value`, `chain_distance`, `direction_dy_sign`, `floor_offset_y`, `floor_offset_y_pixels`, `orbit_radius`, `wave_sine_low`, `floor_offset_y_fraction`, `shade_vitality_over`, `chain_quarter_direction`, `orbit_quarter_angle`, `absent_player_seen`, `area_next_x`, `area_next_y`, `area_next_y_high`, `attack_roll`, `balloon_player_number`, `balloons_growing`, `block_tile_row`, `bomb_spread`, `bombs_left`, `bonus_2_player_number`, `boss_helper_number`, `cage_parts_left`, `camera_move_x`, `camera_scaled_move`, `cemetery_floor_rows_left`, `chain_links_left`, `chain_offset_biased`, `chosen_attack`, `colour_blocks_left`, `debug_value`, `debug_value_high`, `demo_player`, `depth_rows_left`, `edge_floor_priority`, `eeprom_test_address`, `eeprom_total`, `eeprom_total_high`, `entry_player`, `finish_scores_left`, `first_player_slots_left`, `floor_cell_here`, `food_state`, `grab_facing`, `held_part_dx`, `hex_colour`, `hit_check_players_left`, `join_bit_or_slots`, `lash_number`, `lift_items_left`, `map_column_blocks_left`, `map_place_offset`, `new_high_score`, `new_high_score_initial_1`, `palette_clear_range`, `palette_effect_colours_left`, `palette_fade_brightens`, `palette_loads_wanted`, `picture_width`, `placed_count`, `players_going_on`, `players_share`, `points_objects_left`, `points_player_bits`, `portrait_animation`, `portrait_number`, `portrait_player_bit`, `previous_target`, `priority_bits`, `profile_letter_colour`, `ramp_colours_left`, `rebound_x_speed_high`, `result_letters_left`, `results_boxes_left`, `results_marge_place`, `results_number`, `results_places`, `reunion_player`, `ride_parts_left`, `scene_objects_left`, `scene_player_bit`, `scene_riders_left`, `scene_x_offset`, `scenery_floor_column`, `second_sprites_left`, `setup_attributes`, `shot_speed`, `shown_player`, `skip_player`, `sprite_rom_passes_left`, `stagger_speed`, `steer_dy_high`, `story_players_left`, `table_place`, `target_left_bit`, `team_attack_pressed`, `test_coin_bits`, `test_coinage_line`, `throw_helper`, `thrown_cell_here`, `turning_direction`, `wall_probe_dx`, `wall_rows_left`, `wave_lines_left`, `zoom_offset_negative`, `area_next_screen_y_low`, `area_next_stage_x_low`, `area_next_y_low`, `area_next_y_pixels`, `balloon_part`, `block_tile_column`, `blowing_player_number`, `bonus_2_player_bit`, `bonus_2_player_bits`, `bonus_portrait_player`, `cage_part_number`, `cell_seen`, `cemetery_floor_cells_left`, `colour_block_rows_left`, `debug_value_low`, `demo_player_bits`, `eeprom_total_low`, `enemy_points`, `entry_digit_state`, `entry_tries_left`, `floor_cell_ahead`, `frame_marked`, `helper_throws_left`, `hit_check_enemies_left`, `initials_left`, `intro_player_number`, `join_slot_bit`, `map_row_blocks_left`, `new_high_score_initial_2`, `next_sprite_number`, `palette_clear_bits`, `palette_fade_colours_left`, `palette_loads_left`, `path_distance`, `picture_columns_left`, `placed_result`, `portrait_columns_left`, `portrait_players_left`, `profile_letter_place`, `ramp_rows_left`, `results_counts_done`, `results_homer_place`, `results_typed_boxes_left`, `reunion_player_bits`, `ride_part_angle`, `rider_bits`, `scene_player`, `shown_player_bit`, `story_player_bits`, `table_entries_left`, `table_wave_offset`, `test_io_unread_byte`, `thrown_cell_ahead`, `wall_tiles_left`, `area_next_x_fraction`, `area_next_y_fraction`, `balloon_growing`, `bonus_2_meter_offset`, `camera_move_y`, `chain_head_link`, `check_wait_loops`, `colour_block_tiles_left`, `column_map_cell`, `eeprom_sum_address`, `entry_places_left`, `floor_cell_probe`, `frame_sprites_left`, `hit_check_list_1_left`, `intro_player_shown`, `jumper_order`, `layer_move_x`, `layer_move_x_high`, `lob_speed`, `maggie_x_offset`, `new_high_score_initial_3`, `picture_rows_left`, `player_floor_priority`, `portrait_rows_left`, `results_bart_place`, `rider_kind`, `sort_slots_left`, `table_characters_left`, `team_animation_base`, `thrown_cell_priority`, `z_speed_sign`, `blowing_player`, `boulder_bounce_speed`, `entry_floor_height`, `hit_check_children_left`, `new_high_score_points`, `picture_colour`, `profile_count_address`, `results_lisa_place`, `sprite_slot`, `table_digit_shown`, `walk_facing`, `box_x_offset`, `chain_pieces_left`, `floor_columns_left`, `frame_attributes`, `layer_move_y`, `layer_move_y_high`, `map_next_scroll`, `picture_blank`, `players_ranked`, `robot_pieces_left`, `sprite_rom_address`, `sprite_rom_address_high`, `floor_raise_steps`, `new_high_score_player`, `sprite_flipped`, `sprite_rom_address_low`, `sprite_rom_address_middle`, `box_distance`, `drawn_animation_flags`, `move_slots_left`, `sprite_rom_address_bottom`, `draw_shadow_sprite`, `actor_reach`, `bomb_distance`, `bonus_2_move_amount`, `bonus_2_player_variables`, `bonus_draw_x`, `cage_part_offsets`, `floor_probe_dx`, `map_draw_scroll`, `place_players_x`, `placed_sign`, `player_x_limit`, `reach_x`, `results_print_place`, `reunion_standing_x`, `screen_left_edge`, `sprite_text_x`, `tile_rom_address`, `tile_rom_page`, `actor_reach_centre_x`, `bonus_draw_y`, `chain_last_link`, `floor_map_place`, `floor_probe_dy`, `place_players_y`, `reach_y`, `reunion_walker_x`, `rom_sum`, `screen_right_edge`, `sprite_text_y`, `step_sprite_priority`, `object_sprite_priority`, `entry_player_record`, `map_column_cell`, `map_strip_step`, `reunion_walker_stop_offset`, `sprite_move`, `camera_entry_advance`, `entry_score`, `map_block`, `shadow_move_y`, `zoomed_offset` |

Variables in the objects' area (4A40-569F): none.

## 16-bit values at odd addresses

37 variables. A 16-bit read or write at an odd address stops an SH-2 (address error).

| Address | Variable | Uses | Whose |
|---|---|---|---|
| 4807 | `unused_mode_word` | 1 | the program's |
| 480B | `step_timer` | 120 | the program's |
| 4815 | `frame_count` | 71 | the program's |
| 4817 | `slot_credits` | 1 | the program's |
| 481F | `slot_2_credits` | 1 | the program's |
| 4827 | `slot_3_credits` | 1 | the program's |
| 482F | `slot_4_credits` | 1 | the program's |
| 4837 | `credits` | 10 | the program's |
| 4863 | `rank_frames` | 5 | the program's |
| 4865 | `camera_wait_frames` | 5 | the program's |
| 4873 | `spawn_next` | 6 | the program's |
| 4889 | `sprite_scroll_y` | 9 | the program's |
| 4893 | `hurry_up_frames` | 11 | the program's |
| 489F | `entry_start_camera_y` | 2 | the program's |
| 48AF | `last_stage_scroll_x` | 6 | the program's |
| 48B5 | `last_stage_scroll_y` | 6 | the program's |
| 48C1 | `layer_a_last_scroll_x` | 4 | the program's |
| 48C3 | `layer_a_offset_x` | 7 | the program's |
| 48C5 | `layer_a_scroll_y` | 40 | the program's |
| 48D1 | `layer_b_last_scroll_x` | 6 | the program's |
| 48D3 | `layer_b_offset_x` | 9 | the program's |
| 48D5 | `layer_b_scroll_y` | 28 | the program's |
| 48E9 | `floor_offset_x` | 6 | 2 families' |
| 48E9 | `zoomed_object` | 4 | 1 families' |
| 48ED | `floor_offset_y` | 6 | 2 families' |
| 48F1 | `area_next_screen_y_low` | 1 | 1 families' |
| 48F1 | `area_next_stage_x_low` | 3 | 3 families' |
| 48F1 | `area_next_y_low` | 2 | 1 families' |
| 48F1 | `profile_letter_place` | 3 | 1 families' |
| 48F3 | `boulder_bounce_speed` | 3 | 1 families' |
| 48F3 | `new_high_score_points` | 2 | 2 families' |
| 48F3 | `profile_count_address` | 3 | 1 families' |
| 48F5 | `sprite_rom_address_low` | 2 | 1 families' |
| 4A0B | `unused_homer_word_2` | 1 | the program's |
| 4A19 | `unused_lisa_word_2` | 1 | the program's |
| 590B | `test_menu_cursor_variable` | 7 | the program's |
| 590D | `test_menu_lines` | 2 | the program's |

Accesses of 16 bits across two variables, or a variable and a byte with no name (`AT16`):

| Variable | Host offset | Uses |
|---|---|---|
| `OBJECT(child)->state` | -1 | 1 |
| `OBJECT(spawned)->state` | -1 | 1 |
| `PLAYER_COUNTERS(player_counters + 0xEu)->gauge_delay` | -1 | 1 |
| `last_stage_scroll_x` | -1 | 1 |
| `last_stage_scroll_y` | -1 | 1 |
| `player_variables` | -1 | 1 |

## Work RAM reached by an address

Calls of the bus helpers in the C, whatever they reach (the board's devices go through `io_read8` and the like):

| Helper | Calls |
|---|---|
| `mem_read8` | 4 |
| `mem_read16` | 1 |
| `mem_write8` | 4 |
| `mem_write16` | 1 |

## Arrays

| Address | Variable | Element | Elements | Uses |
|---|---|---|---|---|
| 4840 | `player_controls` | 8 bits | 16 | 22 |
| 4904 | `sound_queue` | 16 bits | 30 | 0 |
| 4944 | `job_queue` | 16 bits | 30 | 0 |
| 4980 | `high_scores` | 8 bits | 80 | 0 |
| 5A12 | `rom_check_tile_sums` | 16 bits | 4 | 4 |

## Every variable

| Address | Variable | Type | Uses | Address taken | Families |
|---|---|---|---|---|---|
| 4000 | `floor_map` | u8 | 1 | 6 |  |
| 4800 | `game_mode` | u8 | 8 | 0 |  |
| 4801 | `mode_step` | u8 | 18 | 0 |  |
| 4802 | `mode_phase` | u8 | 39 | 0 |  |
| 4803 | `game_step` | u8 | 63 | 0 |  |
| 4804 | `step_phase` | u8 | 149 | 0 |  |
| 4805 | `step_subphase` | u8 | 65 | 0 |  |
| 4806 | `step_countdown` | u8 | 44 | 0 |  |
| 4807 | `unused_mode_word` | u16 | 1 | 0 |  |
| 4809 | `attract_timer` | u8 | 12 | 0 |  |
| 480A | `scene_timer` | u16 | 30 | 0 |  |
| 480B | `step_timer` | u16 | 120 | 0 |  |
| 480D | `unused_mode_byte` | u8 | 1 | 0 |  |
| 480E | `window_bank` | u8 | 280 | 0 |  |
| 480F | `board_control` | u8 | 136 | 0 |  |
| 4810 | `board_output` | u8 | 18 | 0 |  |
| 4811 | `in_attract` | u8 | 13 | 0 |  |
| 4812 | `irq_busy` | u8 | 4 | 0 |  |
| 4813 | `attract_sound` | u8 | 2 | 0 |  |
| 4814 | `difficulty_setting` | u8 | 3 | 0 |  |
| 4815 | `frame_count` | u16 | 71 | 0 |  |
| 4817 | `slot_credits` | u16 | 1 | 3 |  |
| 4819 | `slot_1_coins` | u8 | 0 | 0 |  |
| 481A | `slot_1_counter_pulses` | u8 | 3 | 0 |  |
| 481B | `slot_1_counter_time` | u8 | 4 | 0 |  |
| 481C | `slot_1_coins_per_credit` | u8 | 2 | 0 |  |
| 481D | `slot_1_credits_per_coins` | u8 | 2 | 0 |  |
| 481E | `slot_1_credit_given` | u8 | 0 | 0 |  |
| 481F | `slot_2_credits` | u16 | 1 | 1 |  |
| 4822 | `slot_2_counter_pulses` | u8 | 2 | 0 |  |
| 4823 | `slot_2_counter_time` | u8 | 4 | 0 |  |
| 4824 | `slot_2_coins_per_credit` | u8 | 1 | 0 |  |
| 4825 | `slot_2_credits_per_coins` | u8 | 1 | 0 |  |
| 4827 | `slot_3_credits` | u16 | 1 | 1 |  |
| 482F | `slot_4_credits` | u16 | 1 | 1 |  |
| 4837 | `credits` | u16 | 10 | 0 |  |
| 4839 | `four_coin_slots` | u8 | 4 | 0 |  |
| 483A | `first_credit_extra_coins` | u8 | 2 | 0 |  |
| 483B | `separate_coin_slots` | u8 | 12 | 0 |  |
| 483D | `coin_inputs` | u8 | 4 | 0 |  |
| 483E | `coin_inputs_last` | u8 | 3 | 0 |  |
| 483F | `coin_inputs_before` | u8 | 2 | 0 |  |
| 4840 | `player_controls` | u8[] | 22 | 11 |  |
| 4850 | `players_playing` | u8 | 30 | 0 |  |
| 4851 | `coins_inserted` | u8 | 4 | 0 |  |
| 4855 | `sprite_chip_control` | u8 | 16 | 0 |  |
| 4856 | `dma_pending` | u8 | 8 | 0 |  |
| 4857 | `player_count` | u8 | 82 | 0 |  |
| 4858 | `random_number` | u8 | 89 | 0 |  |
| 4858 | `random_state` | u16 | 7 | 0 | next_random |
| 485A | `lives_per_credit` | u8 | 4 | 0 |  |
| 485B | `players_joined` | u8 | 6 | 0 |  |
| 485D | `layer_clear_pending` | u8 | 29 | 0 |  |
| 485E | `demo_number` | u8 | 4 | 0 |  |
| 485F | `flip_screen` | u8 | 4 | 0 |  |
| 4860 | `play_variables` | u8 | 0 | 1 |  |
| 4861 | `rank` | u8 | 38 | 0 |  |
| 4862 | `rank_time_step` | u8 | 6 | 0 |  |
| 4863 | `rank_frames` | u16 | 5 | 0 |  |
| 4865 | `camera_wait_frames` | u16 | 5 | 0 |  |
| 4867 | `scene` | u8 | 24 | 0 |  |
| 486A | `gauges_shown` | u8 | 33 | 0 |  |
| 486B | `difficulty` | u8 | 6 | 0 |  |
| 4870 | `stage_variables` | u8 | 0 | 1 |  |
| 4871 | `text_colour` | u8 | 2 | 0 |  |
| 4872 | `scene_running` | u8 | 66 | 0 |  |
| 4873 | `spawn_next` | u16 | 6 | 0 |  |
| 4875 | `map_scene` | u8 | 38 | 0 |  |
| 4876 | `map_area` | u8 | 53 | 0 |  |
| 4877 | `title_card_step` | u8 | 18 | 0 |  |
| 4878 | `skip_wait` | u8 | 8 | 0 |  |
| 4879 | `objects_frozen` | u8 | 5 | 0 |  |
| 487A | `bonus_seconds` | u8 | 10 | 0 |  |
| 487B | `bonus_frames` | u8 | 10 | 0 |  |
| 487C | `boss_arrived` | u8 | 35 | 0 |  |
| 487D | `boss_beaten` | u8 | 16 | 0 |  |
| 487E | `palette_request_kind` | u8 | 128 | 0 |  |
| 487F | `palette_jobs_left` | u8 | 6 | 0 |  |
| 4880 | `stage_part` | u8 | 17 | 0 |  |
| 4881 | `stage_cue` | u8 | 7 | 0 |  |
| 4882 | `stage_cue_timer` | u8 | 5 | 0 |  |
| 4883 | `profile_typed` | u8 | 5 | 0 |  |
| 4884 | `profile_alias_typed` | u8 | 4 | 0 |  |
| 4885 | `players_present` | u8 | 27 | 0 |  |
| 4886 | `sprite_scroll_x` | u16 | 7 | 0 |  |
| 4888 | `sprite_scroll_x_pad` | u8 | 2 | 0 |  |
| 4889 | `sprite_scroll_y` | u16 | 9 | 0 |  |
| 488B | `sprite_scroll_y_pad` | u8 | 2 | 0 |  |
| 488D | `in_cemetery` | u8 | 4 | 0 |  |
| 488E | `cemetery_layer_offset_step` | u8 | 2 | 0 |  |
| 488F | `hurry_up_out` | u8 | 5 | 0 |  |
| 4890 | `hurry_up_object` | u16 | 2 | 0 |  |
| 4892 | `stage_scrolls_on` | u8 | 10 | 0 |  |
| 4893 | `hurry_up_frames` | u16 | 11 | 0 |  |
| 4895 | `screen_shake_frame` | u8 | 4 | 0 |  |
| 4896 | `screen_shake_step` | u8 | 4 | 0 |  |
| 4897 | `screen_shake_on` | u8 | 14 | 0 |  |
| 4898 | `screen_shake_kind` | u8 | 11 | 0 |  |
| 4899 | `draw_all_layer_edges` | u8 | 8 | 0 |  |
| 489A | `layer_columns_to_draw` | u8 | 6 | 0 |  |
| 489B | `layer_rows_to_draw` | u8 | 6 | 0 |  |
| 489C | `layer_columns_on` | u8 | 6 | 0 |  |
| 489D | `layer_rows_on` | u8 | 8 | 0 |  |
| 489E | `map_bank` | u8 | 6 | 0 |  |
| 489F | `entry_start_camera_y` | u16 | 2 | 0 |  |
| 48A1 | `floor_pattern_offset` | u8 | 3 | 0 |  |
| 48A2 | `floor_pattern` | u8 | 4 | 0 |  |
| 48A3 | `block_cells_left` | u8 | 12 | 0 |  |
| 48A4 | `stage_record_entry` | u16 | 14 | 0 |  |
| 48A6 | `camera_main_layer` | u8 | 9 | 0 |  |
| 48A7 | `camera_x_held` | u8 | 27 | 0 |  |
| 48A8 | `camera_y_held` | u8 | 8 | 0 |  |
| 48A9 | `layer_a_edges_on` | u8 | 8 | 0 |  |
| 48AA | `layer_b_edges_on` | u8 | 3 | 0 |  |
| 48AB | `stage_scroll_step` | u8 | 15 | 0 |  |
| 48AC | `camera_x` | u16 | 66 | 0 |  |
| 48AE | `camera_x_fraction` | u8 | 12 | 0 |  |
| 48AF | `last_stage_scroll_x` | u16 | 6 | 0 |  |
| 48B2 | `camera_y` | u16 | 43 | 0 |  |
| 48B4 | `camera_y_fraction` | u8 | 11 | 0 |  |
| 48B5 | `last_stage_scroll_y` | u16 | 6 | 0 |  |
| 48B8 | `cemetery_scroll` | u16 | 10 | 0 |  |
| 48BA | `cemetery_scroll_fraction` | u8 | 3 | 0 |  |
| 48BB | `last_cemetery_scroll_high` | u8 | 1 | 0 |  |
| 48BC | `last_cemetery_scroll_low` | u16 | 1 | 0 |  |
| 48BE | `layer_a_scroll_x` | u16 | 41 | 0 |  |
| 48C0 | `layer_a_scroll_x_fraction` | u8 | 12 | 0 |  |
| 48C1 | `layer_a_last_scroll_x` | u16 | 4 | 0 |  |
| 48C3 | `layer_a_offset_x` | u16 | 7 | 0 |  |
| 48C5 | `layer_a_scroll_y` | u16 | 40 | 0 |  |
| 48C7 | `layer_a_scroll_y_fraction` | u8 | 11 | 0 |  |
| 48C8 | `layer_a_last_scroll_y` | u16 | 4 | 0 |  |
| 48CA | `layer_a_offset_y` | u16 | 9 | 0 |  |
| 48CC | `layer_a_offset_y2` | u16 | 1 | 0 |  |
| 48CE | `layer_b_scroll_x` | u16 | 35 | 0 |  |
| 48D0 | `layer_b_scroll_x_fraction` | u8 | 8 | 0 |  |
| 48D1 | `layer_b_last_scroll_x` | u16 | 6 | 0 |  |
| 48D3 | `layer_b_offset_x` | u16 | 9 | 0 |  |
| 48D5 | `layer_b_scroll_y` | u16 | 28 | 0 |  |
| 48D7 | `layer_b_scroll_y_fraction` | u8 | 9 | 0 |  |
| 48D8 | `layer_b_last_scroll_y` | u16 | 4 | 0 |  |
| 48DA | `layer_b_offset_y` | u16 | 5 | 0 |  |
| 48DE | `camera_x_speed` | s16 | 23 | 0 |  |
| 48E0 | `camera_y_speed` | s16 | 23 | 0 |  |
| 48E2 | `cemetery_scroll_speed` | u16 | 15 | 0 |  |
| 48E4 | `players_push_x` | s16 | 10 | 0 |  |
| 48E6 | `players_push_y` | s16 | 18 | 0 |  |
| 48E8 | `blank_width` | u8 | 3 | 0 | blank_absent_player |
| 48E8 | `chain_link_dx` | s16 | 4 | 0 | chain_link_offset, dreamland_boss_chain_lead |
| 48E8 | `chain_link_dx_high` | u8 | 1 | 0 | chain_link_offset |
| 48E8 | `child_dx` | s16 | 4 | 0 | place_child_object |
| 48E8 | `clear_slots_left` | u8 | 4 | 0 | clear_object_sprites |
| 48E8 | `cleared_objects_left` | u8 | 9 | 0 | clear_child_objects, clear_enemy_objects, clear_list_1_objects |
| 48E8 | `cleared_words_left` | u8 | 3 | 0 | clear_objects |
| 48E8 | `direction_dx` | u16 | 18 | 0 | direction_to |
| 48E8 | `direction_dx_high` | u8 | 2 | 0 | direction_to |
| 48E8 | `fade_steps` | u16 | 4 | 0 | brighten_colour, darken_colour |
| 48E8 | `fade_steps_high` | u8 | 2 | 0 | brighten_colour, darken_colour |
| 48E8 | `floor_cell_column` | u16 | 1 | 0 | floor_cell_at |
| 48E8 | `floor_offset_x_sign` | u8 | 5 | 0 | floor_cell_at |
| 48E8 | `floor_priority_bits` | u8 | 5 | 0 | unused_take_floor_height_and_priority, unused_take_floor_priority |
| 48E8 | `free_slot_sprites` | u16 | 4 | 0 | find_free_object_from_4d40, take_free_object |
| 48E8 | `game_text_colour` | u8 | 2 | 0 | print_game_text |
| 48E8 | `hit_damage` | u8 | 2 | 0 | give_hit |
| 48E8 | `land_at_height` | u16 | 4 | 0 | cap_fall_and_land, dreamland_boss_fall |
| 48E8 | `map_layer` | u8 | 3 | 0 | find_layer_column, find_layer_row, find_map_block |
| 48E8 | `new_high_score_place` | u8 | 2 | 0 | insert_high_score |
| 48E8 | `orbit_x_offset` | s16 | 4 | 0 | orbit_offset, teacup_goon |
| 48E8 | `orbit_x_offset_high` | u8 | 1 | 0 | orbit_offset |
| 48E8 | `palette_request_bits` | u8 | 8 | 0 | request, request_palette_fade, request_white_flash |
| 48E8 | `palette_request_word` | u16 | 11 | 0 | request, request_palette_fade, request_white_flash |
| 48E8 | `palettes_to_load` | u8 | 3 | 0 | load_palettes |
| 48E8 | `placed_part_number` | u8 | 2 | 0 | burns_robot_place_part |
| 48E8 | `rank_place` | u8 | 4 | 0 | name_entry_rank_players |
| 48E8 | `ranked_score` | u16 | 2 | 0 | high_score_rank |
| 48E8 | `shade_arguments` | u16 | 1 | 0 | boss_shade_by_vitality |
| 48E8 | `shade_vitality_step` | u8 | 2 | 0 | boss_shade_by_vitality |
| 48E8 | `sprite_text_code` | u16 | 3 | 0 | print_sprite_letter, put_sprite, unused_print_sprite_code |
| 48E8 | `tile_rom_pages_left` | u8 | 3 | 0 | test_sum_tile_rom |
| 48E8 | `wave_sine_angle` | u8 | 3 | 0 | wave_sine |
| 48E9 | `blank_columns_left` | u8 | 3 | 0 | blank_absent_player |
| 48E9 | `chain_link_dx_low` | u8 | 3 | 0 | chain_link_offset |
| 48E9 | `cleared_object_words_left` | u8 | 9 | 0 | clear_child_objects, clear_enemy_objects, clear_list_1_objects |
| 48E9 | `direction_dx_low` | u8 | 2 | 0 | direction_to |
| 48E9 | `fade_steps_low` | u8 | 4 | 0 | brighten_colour, darken_colour |
| 48E9 | `floor_cell_column_low` | u8 | 1 | 0 | floor_cell_at |
| 48E9 | `floor_offset_x` | s16 | 6 | 0 | floor, floor_cell_at |
| 48E9 | `floor_offset_x_pixels` | s8 | 1 | 0 | floor |
| 48E9 | `high_score_moved_place` | u8 | 4 | 0 | insert_high_score |
| 48E9 | `orbit_x_offset_low` | u8 | 3 | 0 | orbit_offset |
| 48E9 | `palette_colours_left` | u8 | 3 | 0 | load_palettes |
| 48E9 | `palette_request_argument` | u8 | 1 | 0 | request, request_palette_fade, request_white_flash |
| 48E9 | `rank_other_place` | u8 | 3 | 0 | name_entry_rank_players |
| 48E9 | `shade_effect_row` | u8 | 3 | 0 | boss_shade_by_vitality |
| 48E9 | `wave_sine_size` | u8 | 2 | 0 | wave_sine |
| 48E9 | `zoomed_object` | u16 | 4 | 0 | write_object_sprites |
| 48EA | `blank_rows_left` | u8 | 3 | 0 | blank_absent_player |
| 48EA | `chain_link_dz` | s16 | 4 | 0 | chain_link_offset, dreamland_boss_chain_lead |
| 48EA | `chain_link_dz_high` | u8 | 1 | 0 | chain_link_offset |
| 48EA | `direction_dy` | u16 | 16 | 0 | direction_to |
| 48EA | `direction_dy_high` | u8 | 2 | 0 | direction_to |
| 48EA | `fade_colour` | u16 | 4 | 0 | brighten_colour, darken_colour |
| 48EA | `fade_colour_high` | u8 | 2 | 0 | brighten_colour, darken_colour |
| 48EA | `floor_offset_x_fraction` | u8 | 1 | 0 | floor |
| 48EA | `high_score_place_found` | u8 | 5 | 0 | high_score_rank |
| 48EA | `high_score_words_left` | u8 | 6 | 0 | insert_high_score |
| 48EA | `orbit_y_offset` | s16 | 10 | 0 | orbit_offset, teacup_goon |
| 48EA | `orbit_y_offset_high` | u8 | 1 | 0 | orbit_offset |
| 48EA | `palette_fade_ranges` | u16 | 2 | 0 | request_palette_fade |
| 48EA | `palette_fade_ranges_high` | u8 | 2 | 0 | request_palette_fade |
| 48EA | `palette_request_saved_bank` | u8 | 6 | 0 | request |
| 48EA | `part_dx` | s16 | 2 | 0 | burns_robot_place_part |
| 48EA | `rank_other_score` | u16 | 2 | 0 | name_entry_rank_players |
| 48EA | `shade_new_level` | u8 | 8 | 0 | boss_shade_by_vitality |
| 48EA | `sprite_code_index` | u8 | 1 | 0 | unused_print_sprite_code |
| 48EA | `wave_sine_quarter` | u8 | 3 | 0 | wave_sine |
| 48EA | `white_flash_priorities` | u16 | 2 | 0 | request_white_flash |
| 48EA | `white_flash_priorities_high` | u8 | 2 | 0 | request_white_flash |
| 48EB | `blank_player` | u8 | 2 | 0 | blank_absent_player |
| 48EB | `chain_link_dz_low` | u8 | 3 | 0 | chain_link_offset |
| 48EB | `direction_dy_low` | u8 | 2 | 0 | direction_to |
| 48EB | `fade_colour_low` | u8 | 4 | 0 | brighten_colour, darken_colour |
| 48EB | `orbit_y_offset_low` | u8 | 3 | 0 | orbit_offset |
| 48EB | `palette_fade_ranges_low` | u8 | 4 | 0 | request_palette_fade |
| 48EB | `part_dx_low` | u8 | 1 | 0 | burns_robot_place_part |
| 48EB | `white_flash_priorities_low` | u8 | 2 | 0 | request_white_flash |
| 48EB | `zoom_offset` | u8 | 4 | 0 | write_object_sprites |
| 48EC | `chain_direction` | u8 | 3 | 0 | chain_link_offset |
| 48EC | `chain_direction_and_distance` | u16 | 1 | 0 | chain_link_offset |
| 48EC | `direction_dx_sign` | s8 | 4 | 0 | direction_to |
| 48EC | `floor_offset_y_sign` | u8 | 4 | 0 | floor_cell_at |
| 48EC | `floor_place_y` | u16 | 1 | 0 | floor_cell_at |
| 48EC | `nearest_player_distance` | u16 | 6 | 0 | enemy_target_nearest_player, find_nearest_player |
| 48EC | `nearest_player_distance_high` | u8 | 1 | 0 | find_nearest_player |
| 48EC | `orbit_angle` | u8 | 3 | 0 | orbit_offset |
| 48EC | `orbit_angle_and_radius` | u16 | 1 | 0 | orbit_offset |
| 48EC | `sine_direction` | u8 | 4 | 0 | scaled_sine_from_table, walk_sine_from_table |
| 48EC | `wave_sine_high` | u8 | 1 | 0 | wave_sine |
| 48EC | `wave_sine_value` | s16 | 3 | 0 | wave_sine |
| 48ED | `chain_distance` | u8 | 1 | 0 | chain_link_offset |
| 48ED | `direction_dy_sign` | s8 | 6 | 0 | direction_to |
| 48ED | `floor_offset_y` | s16 | 6 | 0 | floor, floor_cell_at |
| 48ED | `floor_offset_y_pixels` | s8 | 1 | 0 | floor |
| 48ED | `orbit_radius` | u8 | 1 | 0 | orbit_offset |
| 48ED | `wave_sine_low` | u8 | 1 | 0 | wave_sine |
| 48EE | `floor_offset_y_fraction` | u8 | 1 | 0 | floor |
| 48EE | `shade_vitality_over` | u8 | 6 | 0 | boss_shade_by_vitality |
| 48EF | `chain_quarter_direction` | u8 | 2 | 0 | chain_link_offset |
| 48EF | `orbit_quarter_angle` | u8 | 2 | 0 | orbit_offset |
| 48F0 | `absent_player_seen` | u8 | 3 | 0 | bonus_1_set_absent_rates |
| 48F0 | `area_next_x` | u16 | 3 | 0 | krusty_balloon_keep_in_arena_x, stage_7_boss_keep_in_x, wrestler_keep_in_area |
| 48F0 | `area_next_y` | u16 | 1 | 0 | krusty_balloon_keep_in_arena_y |
| 48F0 | `area_next_y_high` | u8 | 1 | 0 | stage_7_boss_keep_in_y |
| 48F0 | `attack_roll` | u8 | 2 | 0 | wrestler_approach |
| 48F0 | `balloon_player_number` | u8 | 4 | 0 | bonus_1_put_players |
| 48F0 | `balloons_growing` | u8 | 3 | 0 | bonus_1_top_up_balloons |
| 48F0 | `block_tile_row` | u8 | 3 | 0 | draw_map_row, fill_floor_map_row |
| 48F0 | `bomb_spread` | s8 | 2 | 0 | stage_8_boss_bomb_throw |
| 48F0 | `bombs_left` | u8 | 5 | 0 | stage_8_boss_run_around, stage_8_boss_throw |
| 48F0 | `bonus_2_player_number` | u8 | 13 | 0 | bonus_2, bonus_2_player |
| 48F0 | `boss_helper_number` | u8 | 4 | 0 | stage_7_boss_put_in |
| 48F0 | `cage_parts_left` | u8 | 5 | 0 | bear_put_parts, bear_start |
| 48F0 | `camera_move_x` | s16 | 3 | 0 | move_objects |
| 48F0 | `camera_scaled_move` | s16 | 9 | 0 | camera |
| 48F0 | `cemetery_floor_rows_left` | u8 | 3 | 0 | cemetery_scroll_slow_down |
| 48F0 | `chain_links_left` | u8 | 9 | 0 | stage_7_scene_move_chain, stage_7_scene_put_chain |
| 48F0 | `chain_offset_biased` | u16 | 3 | 0 | dreamland_boss_chain_shift_offset |
| 48F0 | `chosen_attack` | u8 | 8 | 0 | burns_robot_decide, burns_robot_start_attack |
| 48F0 | `colour_blocks_left` | u8 | 3 | 0 | test_color_check_draw |
| 48F0 | `debug_value` | u16 | 2 | 0 | unused_show_debug_values |
| 48F0 | `debug_value_high` | u8 | 2 | 0 | unused_show_debug_values |
| 48F0 | `demo_player` | u8 | 10 | 0 | demo |
| 48F0 | `depth_rows_left` | u8 | 3 | 0 | sort_objects_by_depth |
| 48F0 | `edge_floor_priority` | u8 | 2 | 0 | player_check_screen_edges |
| 48F0 | `eeprom_test_address` | u8 | 3 | 0 | eeprom_test |
| 48F0 | `eeprom_total` | u16 | 4 | 0 | eeprom |
| 48F0 | `eeprom_total_high` | u8 | 1 | 0 | eeprom |
| 48F0 | `entry_player` | u8 | 28 | 0 | name_entry_set_up, name_entry_type_initials |
| 48F0 | `finish_scores_left` | u8 | 3 | 0 | game_finish |
| 48F0 | `first_player_slots_left` | u8 | 4 | 0 | bonus_first_player_in_game |
| 48F0 | `floor_cell_here` | u8 | 8 | 0 | check_floor |
| 48F0 | `food_state` | u8 | 2 | 0 | shaking_scenery_drop_food |
| 48F0 | `grab_facing` | u8 | 6 | 0 | fat_goon_grab, goon_grab_try, zombie_grab_reach |
| 48F0 | `held_part_dx` | s16 | 4 | 0 | burns_held_part_run |
| 48F0 | `hex_colour` | u8 | 6 | 0 | print_hex_word, print_rom_sum, test_print_rom |
| 48F0 | `hit_check_players_left` | u8 | 15 | 0 | collide_players_with_child_objects, collide_players_with_enemies, collide_players_with_list_1_objects, collide_players_with_players |
| 48F0 | `join_bit_or_slots` | u8 | 7 | 0 | game_start_join_players |
| 48F0 | `lash_number` | u8 | 2 | 0 | dreamland_boss_chain_head_choose_lash |
| 48F0 | `lift_items_left` | u8 | 6 | 0 | stage_7_scene_lift |
| 48F0 | `map_column_blocks_left` | u8 | 6 | 0 | draw_map_column, fill_floor_map_column |
| 48F0 | `map_place_offset` | u16 | 8 | 0 | find_layer_column, find_layer_row |
| 48F0 | `new_high_score` | u16 | 2 | 1 | insert_high_score, name_entry_save, player_join |
| 48F0 | `new_high_score_initial_1` | u8 | 0 | 0 | name_entry_save, player_join |
| 48F0 | `palette_clear_range` | u8 | 4 | 0 | palette_job_clear |
| 48F0 | `palette_effect_colours_left` | u8 | 6 | 0 | palette_effect |
| 48F0 | `palette_fade_brightens` | u8 | 3 | 0 | palette_job |
| 48F0 | `palette_loads_wanted` | u8 | 4 | 0 | palette_job_load_sets |
| 48F0 | `picture_width` | u8 | 3 | 0 | draw_tile_picture |
| 48F0 | `placed_count` | u8 | 6 | 0 | bonus_results_place_next |
| 48F0 | `players_going_on` | u8 | 3 | 0 | end_game |
| 48F0 | `players_share` | u8 | 9 | 0 | football_player_run, football_player_start_charge |
| 48F0 | `points_objects_left` | u8 | 3 | 0 | award_enemy_points |
| 48F0 | `points_player_bits` | u8 | 4 | 0 | heavy_obstacle_update, obstacle_update |
| 48F0 | `portrait_animation` | u8 | 4 | 0 | bonus_1_contest, bonus_2_show_portraits, bonus_show_player_portraits |
| 48F0 | `portrait_number` | u8 | 4 | 0 | game_start_draw_portraits |
| 48F0 | `portrait_player_bit` | u8 | 7 | 0 | game_start_portraits, game_start_run_portraits |
| 48F0 | `previous_target` | u16 | 3 | 0 | enemy_think |
| 48F0 | `priority_bits` | u8 | 51 | 0 | descent_balloon_release, fat_goon_jump_in_jump, fat_goon_reach, fat_goon_walk_in_steps, fireman_goon, goon_balloon_set_up, goon_follow_floor, goon_hat_floor_priority, goon_reach_floor_level, goon_walk_in_set_up, goon_walk_up_reach_floor, hat_goon_jump_in_fly, stage_8_boss_move, stage_boss_follow_floor, umbrella_goon_float_down_set_up, zombie_setup |
| 48F0 | `profile_letter_colour` | u8 | 2 | 0 | attract_type_profile_text |
| 48F0 | `ramp_colours_left` | u8 | 3 | 0 | test_color_check_draw_ramp |
| 48F0 | `rebound_x_speed_high` | s8 | 2 | 0 | obstacle_rebound_fall |
| 48F0 | `result_letters_left` | u8 | 3 | 0 | print_check_result |
| 48F0 | `results_boxes_left` | u8 | 6 | 0 | bonus_results_count_points, bonus_results_start |
| 48F0 | `results_marge_place` | u8 | 1 | 0 | bonus_results_read_places |
| 48F0 | `results_number` | u8 | 2 | 0 | bonus_results_animate, bonus_results_type_text |
| 48F0 | `results_places` | u8 | 0 | 1 | bonus_1_results |
| 48F0 | `reunion_player` | u8 | 16 | 0 | stage_8_end_reunion |
| 48F0 | `ride_parts_left` | u8 | 8 | 0 | teacup_goon |
| 48F0 | `scene_objects_left` | u8 | 12 | 0 | stage_7_end_move_riders, stage_7_end_zoom_riders, stage_8_start_descend, stage_8_start_stop |
| 48F0 | `scene_player_bit` | u8 | 12 | 0 | stage_2_end_players_look_around, stage_2_end_put_players, stage_end_put_jumpers |
| 48F0 | `scene_riders_left` | u8 | 10 | 0 | stage_7_end_board, stage_7_end_take_off, stage_8_start_show |
| 48F0 | `scene_x_offset` | s16 | 2 | 0 | stage_7_scene_set_up |
| 48F0 | `scenery_floor_column` | u8 | 9 | 0 | charging_scenery_start, moes_street_scenery_dropper_start, platform_scenery |
| 48F0 | `second_sprites_left` | u8 | 3 | 0 | players_update_second_sprites |
| 48F0 | `setup_attributes` | u8 | 2 | 0 | start_object_from_setup |
| 48F0 | `shot_speed` | s16 | 4 | 0 | burns_robot_fire_shot |
| 48F0 | `shown_player` | u8 | 9 | 0 | post_bonus_2_scene_show, stage_end_show_players |
| 48F0 | `skip_player` | u8 | 4 | 0 | check_skip |
| 48F0 | `sprite_rom_passes_left` | u8 | 3 | 0 | test_rom_check_sum_sprites |
| 48F0 | `stagger_speed` | s16 | 4 | 0 | burns_robot_walk_to_maggie |
| 48F0 | `steer_dy_high` | s8 | 4 | 0 | cloud_devil_steer, flying_saxophone_steer |
| 48F0 | `story_players_left` | u8 | 15 | 0 | story |
| 48F0 | `table_place` | u8 | 5 | 0 | high_scores_print_entries |
| 48F0 | `target_left_bit` | u8 | 4 | 0 | enemy_look_at_target |
| 48F0 | `team_attack_pressed` | u8 | 2 | 0 | player_team_move |
| 48F0 | `test_coin_bits` | u8 | 3 | 0 | test_io_check_run |
| 48F0 | `test_coinage_line` | u8 | 3 | 0 | test_options_open, test_print_coinage |
| 48F0 | `throw_helper` | u8 | 3 | 0 | stage_7_boss_order_throws |
| 48F0 | `thrown_cell_here` | u8 | 10 | 0 | carried_obstacle_check_floor, robot_scrap_keep_on_floor, throwable_follow_floor |
| 48F0 | `turning_direction` | u8 | 5 | 0 | stage_3_boss_move, stage_boss_turn_toward |
| 48F0 | `wall_probe_dx` | s16 | 2 | 0 | burns_robot_run |
| 48F0 | `wall_rows_left` | u8 | 3 | 0 | burns_breakout_break_wall |
| 48F0 | `wave_lines_left` | u8 | 3 | 0 | high_scores_wave_out |
| 48F0 | `zoom_offset_negative` | u8 | 6 | 0 | write_object_sprites |
| 48F1 | `area_next_screen_y_low` | u16 | 1 | 0 | krusty_balloon_keep_in_arena_y |
| 48F1 | `area_next_stage_x_low` | u16 | 3 | 0 | krusty_balloon_keep_in_arena_x, stage_7_boss_keep_in_x, wrestler_keep_in_area |
| 48F1 | `area_next_y_low` | u16 | 2 | 0 | stage_7_boss_keep_in_y |
| 48F1 | `area_next_y_pixels` | u8 | 1 | 0 | stage_7_boss_keep_in_y |
| 48F1 | `balloon_part` | u8 | 6 | 0 | bonus_1_put_players |
| 48F1 | `block_tile_column` | u8 | 4 | 0 | draw_map_column, fill_floor_map_column |
| 48F1 | `blowing_player_number` | u8 | 5 | 0 | bonus_1_blow_all |
| 48F1 | `bonus_2_player_bit` | u8 | 1 | 0 | bonus_2_player |
| 48F1 | `bonus_2_player_bits` | u8 | 4 | 0 | bonus_2 |
| 48F1 | `bonus_portrait_player` | u8 | 7 | 0 | bonus_show_player_portraits |
| 48F1 | `cage_part_number` | u8 | 4 | 0 | bear_put_parts, bear_start |
| 48F1 | `cell_seen` | u8 | 12 | 0 | fat_goon_reach, fat_goon_walk_in_steps, goon_follow_floor, goon_reach_floor_level, goon_walk_up_reach_floor |
| 48F1 | `cemetery_floor_cells_left` | u8 | 3 | 0 | cemetery_scroll_slow_down |
| 48F1 | `colour_block_rows_left` | u8 | 3 | 0 | test_color_check_draw |
| 48F1 | `debug_value_low` | u8 | 2 | 0 | unused_show_debug_values |
| 48F1 | `demo_player_bits` | u8 | 7 | 0 | demo |
| 48F1 | `eeprom_total_low` | u8 | 1 | 0 | eeprom |
| 48F1 | `enemy_points` | u8 | 2 | 0 | award_enemy_points |
| 48F1 | `entry_digit_state` | u8 | 12 | 0 | name_entry_set_up |
| 48F1 | `entry_tries_left` | u8 | 9 | 0 | player_run |
| 48F1 | `floor_cell_ahead` | u8 | 7 | 0 | check_floor |
| 48F1 | `frame_marked` | u8 | 3 | 0 | draw_object |
| 48F1 | `helper_throws_left` | u8 | 3 | 0 | stage_7_boss_order_throws |
| 48F1 | `hit_check_enemies_left` | u8 | 6 | 0 | check_hits_with_enemies, collide_players_with_enemies |
| 48F1 | `initials_left` | u8 | 4 | 0 | name_entry_edit_initials |
| 48F1 | `intro_player_number` | u8 | 4 | 0 | bonus_1_intro_set_up |
| 48F1 | `join_slot_bit` | u8 | 4 | 0 | game_start_join_players |
| 48F1 | `map_row_blocks_left` | u8 | 6 | 0 | draw_map_row, fill_floor_map_row |
| 48F1 | `new_high_score_initial_2` | u8 | 0 | 0 | name_entry_save, player_join |
| 48F1 | `next_sprite_number` | u8 | 3 | 0 | sort_objects_by_depth |
| 48F1 | `palette_clear_bits` | u8 | 4 | 0 | palette_job_clear |
| 48F1 | `palette_fade_colours_left` | u8 | 3 | 0 | palette_job |
| 48F1 | `palette_loads_left` | u8 | 3 | 0 | palette_job_load_sets |
| 48F1 | `path_distance` | u8 | 4 | 0 | dreamland_boss_chain_head_follow_path |
| 48F1 | `picture_columns_left` | u8 | 3 | 0 | draw_tile_picture |
| 48F1 | `placed_result` | u8 | 7 | 0 | bonus_results_place_next |
| 48F1 | `portrait_columns_left` | u8 | 3 | 0 | game_start_draw_portraits |
| 48F1 | `portrait_players_left` | u8 | 3 | 0 | game_start_portraits |
| 48F1 | `profile_letter_place` | u16 | 3 | 0 | attract_type_profile_text |
| 48F1 | `ramp_rows_left` | u8 | 3 | 0 | test_color_check_draw_ramp |
| 48F1 | `results_counts_done` | u8 | 3 | 0 | bonus_results_count_points |
| 48F1 | `results_homer_place` | u8 | 1 | 0 | bonus_results_read_places |
| 48F1 | `results_typed_boxes_left` | u8 | 3 | 0 | bonus_results_animate |
| 48F1 | `reunion_player_bits` | u8 | 7 | 0 | stage_8_end_reunion |
| 48F1 | `ride_part_angle` | u8 | 6 | 0 | teacup_goon |
| 48F1 | `rider_bits` | u8 | 12 | 0 | stage_7_end_board, stage_7_end_take_off, stage_8_start_show |
| 48F1 | `scene_player` | u8 | 13 | 0 | stage_2_end_players_look_around, stage_2_end_put_players, stage_end_put_jumpers |
| 48F1 | `shown_player_bit` | u8 | 8 | 0 | post_bonus_2_scene_show, stage_end_show_players |
| 48F1 | `story_player_bits` | u8 | 11 | 0 | story |
| 48F1 | `table_entries_left` | u8 | 3 | 0 | high_scores_print_entries |
| 48F1 | `table_wave_offset` | u8 | 5 | 0 | high_scores_wave_out |
| 48F1 | `test_io_unread_byte` | u8 | 1 | 0 | test_io_check_draw_bit |
| 48F1 | `thrown_cell_ahead` | u8 | 9 | 0 | carried_obstacle_check_floor, robot_scrap_keep_on_floor, throwable_follow_floor |
| 48F1 | `wall_tiles_left` | u8 | 3 | 0 | burns_breakout_break_wall |
| 48F2 | `area_next_x_fraction` | u8 | 3 | 0 | krusty_balloon_keep_in_arena_x, stage_7_boss_keep_in_x, wrestler_keep_in_area |
| 48F2 | `area_next_y_fraction` | u8 | 1 | 0 | krusty_balloon_keep_in_arena_y |
| 48F2 | `balloon_growing` | u8 | 4 | 0 | bonus_1_blow, bonus_1_stretch |
| 48F2 | `bonus_2_meter_offset` | s8 | 4 | 0 | bonus_2, bonus_2_player |
| 48F2 | `camera_move_y` | s16 | 3 | 0 | move_objects |
| 48F2 | `chain_head_link` | u16 | 5 | 0 | dreamland_boss_chain_setup |
| 48F2 | `check_wait_loops` | u8 | 3 | 0 | ram_rom_check |
| 48F2 | `colour_block_tiles_left` | u8 | 3 | 0 | test_color_check_draw |
| 48F2 | `column_map_cell` | u16 | 4 | 0 | draw_map_column, fill_floor_map_column |
| 48F2 | `eeprom_sum_address` | u8 | 4 | 0 | eeprom |
| 48F2 | `entry_places_left` | u8 | 3 | 0 | player_find_entry_floor |
| 48F2 | `floor_cell_probe` | u8 | 10 | 0 | check_floor |
| 48F2 | `frame_sprites_left` | u8 | 5 | 0 | draw_object, write_object_sprites |
| 48F2 | `hit_check_list_1_left` | u8 | 6 | 0 | collide_players_with_list_1_objects, unused_collide_with_list_1_objects |
| 48F2 | `intro_player_shown` | u8 | 3 | 0 | bonus_1_intro_set_up |
| 48F2 | `jumper_order` | u8 | 3 | 0 | stage_end_put_jumpers |
| 48F2 | `layer_move_x` | s16 | 3 | 0 | camera, layer_scroll_move |
| 48F2 | `layer_move_x_high` | s8 | 1 | 0 | layer_scroll_move |
| 48F2 | `lob_speed` | s16 | 4 | 0 | burns_robot_lob_throw |
| 48F2 | `maggie_x_offset` | u16 | 4 | 0 | name_entry_set_up |
| 48F2 | `new_high_score_initial_3` | u8 | 2 | 0 | name_entry_save, player_join |
| 48F2 | `picture_rows_left` | u8 | 3 | 0 | draw_tile_picture |
| 48F2 | `player_floor_priority` | u8 | 4 | 0 | player_check_motion, player_floor_against_height |
| 48F2 | `portrait_rows_left` | u8 | 3 | 0 | game_start_draw_portraits |
| 48F2 | `results_bart_place` | u8 | 1 | 0 | bonus_results_read_places |
| 48F2 | `rider_kind` | u8 | 3 | 0 | stage_8_start_show |
| 48F2 | `sort_slots_left` | u8 | 4 | 0 | sort_objects_by_depth |
| 48F2 | `table_characters_left` | u8 | 7 | 0 | high_scores_print_entries |
| 48F2 | `team_animation_base` | u8 | 18 | 0 | player_attack_end, player_team, player_team_move, player_walk |
| 48F2 | `thrown_cell_priority` | u8 | 6 | 0 | carried_obstacle_check_floor, robot_scrap_keep_on_floor, throwable_follow_floor |
| 48F2 | `z_speed_sign` | s8 | 1 | 0 | player_next_height_against_floor |
| 48F3 | `blowing_player` | u8 | 1 | 0 | bonus_1_blow |
| 48F3 | `boulder_bounce_speed` | s16 | 3 | 0 | bear_boulder |
| 48F3 | `entry_floor_height` | s8 | 5 | 0 | player_find_entry_floor, player_run |
| 48F3 | `hit_check_children_left` | u8 | 3 | 0 | collide_players_with_child_objects |
| 48F3 | `new_high_score_points` | u16 | 2 | 0 | name_entry_save, player_join |
| 48F3 | `picture_colour` | u8 | 2 | 0 | draw_tile_picture |
| 48F3 | `profile_count_address` | u16 | 3 | 0 | attract_type_profile_text |
| 48F3 | `results_lisa_place` | u8 | 1 | 0 | bonus_results_read_places |
| 48F3 | `sprite_slot` | u8 | 9 | 0 | draw_object, write_object_sprites |
| 48F3 | `table_digit_shown` | u8 | 3 | 0 | high_scores_print_entries |
| 48F3 | `walk_facing` | u8 | 3 | 0 | player_walk |
| 48F4 | `box_x_offset` | s16 | 6 | 0 | boxes_overlap |
| 48F4 | `chain_pieces_left` | u8 | 6 | 0 | dreamland_boss_chain_setup |
| 48F4 | `floor_columns_left` | u8 | 25 | 0 | floor_blocker_write_cells, moes_street_scenery_dropper_write_floor, obstacle_raise_floor, obstacle_restore_floor, platform_scenery, scenery_block_floor |
| 48F4 | `frame_attributes` | u8 | 5 | 0 | draw_object, write_object_sprites |
| 48F4 | `layer_move_y` | s16 | 3 | 0 | camera, layer_scroll_move |
| 48F4 | `layer_move_y_high` | s8 | 1 | 0 | layer_scroll_move |
| 48F4 | `map_next_scroll` | u16 | 4 | 0 | draw_map_row, fill_floor_map_row |
| 48F4 | `picture_blank` | u8 | 2 | 0 | draw_tile_picture |
| 48F4 | `players_ranked` | u8 | 4 | 0 | name_entry_set_up |
| 48F4 | `robot_pieces_left` | u8 | 3 | 0 | robot_put_in_pieces |
| 48F4 | `sprite_rom_address` | u16 | 1 | 0 | test_rom_check_sum_sprites, test_sum_sprite_rom |
| 48F4 | `sprite_rom_address_high` | u8 | 2 | 0 | test_sum_sprite_rom |
| 48F5 | `floor_raise_steps` | u8 | 2 | 0 | obstacle_raise_floor |
| 48F5 | `new_high_score_player` | u8 | 2 | 0 | name_entry_save, player_join |
| 48F5 | `sprite_flipped` | u8 | 3 | 0 | write_object_sprites |
| 48F5 | `sprite_rom_address_low` | u16 | 2 | 0 | test_sum_sprite_rom |
| 48F5 | `sprite_rom_address_middle` | u8 | 1 | 0 | test_sum_sprite_rom |
| 48F6 | `box_distance` | u16 | 12 | 0 | boxes_overlap |
| 48F6 | `drawn_animation_flags` | u8 | 1 | 0 | draw_object |
| 48F6 | `move_slots_left` | u8 | 8 | 0 | move_objects |
| 48F6 | `sprite_rom_address_bottom` | u8 | 2 | 0 | test_rom_check_sum_sprites, test_sum_sprite_rom |
| 48F7 | `draw_shadow_sprite` | u8 | 4 | 0 | draw_object, write_object_sprites |
| 48F8 | `actor_reach` | u16 | 6 | 0 | story_actor_run |
| 48F8 | `bomb_distance` | u16 | 5 | 0 | stage_8_boss_bomb_throw |
| 48F8 | `bonus_2_move_amount` | u16 | 4 | 0 | bonus_2_move_player |
| 48F8 | `bonus_2_player_variables` | u16 | 1 | 0 | bonus_2_player |
| 48F8 | `bonus_draw_x` | u16 | 21 | 0 | bonus_1_blow_until_done, bonus_1_contest, bonus_2, bonus_2_show_portraits, bonus_show_player_portraits, bonus_timer_tick, unused_bonus |
| 48F8 | `cage_part_offsets` | u16 | 3 | 0 | bear_put_parts, bear_start |
| 48F8 | `floor_probe_dx` | s16 | 3 | 0 | burns_robot_run, floor |
| 48F8 | `map_draw_scroll` | u16 | 15 | 0 | draw_map_column, draw_map_row, fill_floor_map_column, fill_floor_map_row, find_layer_column, find_layer_row |
| 48F8 | `place_players_x` | u16 | 2 | 0 | story_actor_place_players |
| 48F8 | `placed_sign` | u16 | 2 | 0 | bonus_results_place_next |
| 48F8 | `player_x_limit` | u16 | 4 | 0 | player_check_motion |
| 48F8 | `reach_x` | s16 | 18 | 0 | bear_walk, burns_robot_decide, burns_robot_target, football_player, football_player_run, marge_cloud, stage_8_boss_check_close_player, stage_8_boss_player_is_close, stage_boss_player_is_near |
| 48F8 | `results_print_place` | u16 | 5 | 0 | bonus_results_count_points, bonus_results_print_number, bonus_results_start, bonus_results_type_text |
| 48F8 | `reunion_standing_x` | u16 | 4 | 0 | stage_8_end_reunion |
| 48F8 | `screen_left_edge` | u16 | 2 | 0 | player_check_screen_edges |
| 48F8 | `sprite_text_x` | u16 | 31 | 0 | high_scores_print_entries, name_entry_edit_initials, name_entry_set_up, name_entry_type_initials, put_sprite |
| 48F8 | `tile_rom_address` | u16 | 2 | 0 | test_rom_check_sum_tiles, test_sum_tile_rom |
| 48F8 | `tile_rom_page` | u8 | 2 | 0 | test_sum_tile_rom |
| 48FA | `actor_reach_centre_x` | u16 | 3 | 0 | story_actor_run |
| 48FA | `bonus_draw_y` | u16 | 15 | 0 | bonus_1_blow_until_done, bonus_1_contest, bonus_2, bonus_2_show_portraits, bonus_show_player_portraits, bonus_timer_tick, unused_bonus |
| 48FA | `chain_last_link` | u16 | 3 | 0 | stage_7_scene_put_chain |
| 48FA | `floor_map_place` | u16 | 6 | 0 | fill_floor_map_column, fill_floor_map_row, find_layer_column, find_layer_row |
| 48FA | `floor_probe_dy` | s16 | 3 | 0 | burns_robot_run, floor |
| 48FA | `place_players_y` | u16 | 2 | 0 | story_actor_place_players |
| 48FA | `reach_y` | s16 | 19 | 0 | bear_walk, burns_robot_decide, burns_robot_target, football_player, football_player_run, marge_cloud, stage_8_boss_check_close_player, stage_8_boss_player_is_close, stage_boss_player_is_near |
| 48FA | `reunion_walker_x` | u16 | 8 | 0 | stage_8_end_reunion |
| 48FA | `rom_sum` | u16 | 13 | 0 | add_fixed_bytes, add_rom_bytes, print_rom_sum, ram_rom_check |
| 48FA | `screen_right_edge` | u16 | 2 | 0 | player_check_screen_edges |
| 48FA | `sprite_text_y` | u16 | 7 | 0 | high_scores_print_entries, name_entry_set_up, name_entry_type_initials, put_sprite |
| 48FA | `step_sprite_priority` | u8 | 2 | 0 | set_object_priority, set_step_sprite_priority |
| 48FB | `object_sprite_priority` | u8 | 5 | 0 | set_object_priority, write_object_sprites, write_shadow_sprite |
| 48FC | `entry_player_record` | u16 | 4 | 0 | name_entry_edit_initials, name_entry_set_up |
| 48FC | `map_column_cell` | u16 | 1 | 0 | find_layer_column |
| 48FC | `map_strip_step` | u16 | 5 | 0 | draw_map_row, fill_floor_map_row, find_layer_row |
| 48FC | `reunion_walker_stop_offset` | u16 | 7 | 0 | stage_8_end_reunion |
| 48FC | `sprite_move` | s16 | 4 | 0 | move_objects |
| 48FE | `camera_entry_advance` | u8 | 2 | 0 | camera |
| 48FE | `entry_score` | u16 | 5 | 0 | name_entry_set_up |
| 48FE | `map_block` | u16 | 7 | 0 | find_layer_a_block, find_layer_b_block, find_map_block |
| 48FE | `shadow_move_y` | s16 | 3 | 0 | move_objects |
| 48FE | `zoomed_offset` | u16 | 6 | 0 | write_object_sprites |
| 4900 | `sound_queue_write` | u16 | 4 | 0 |  |
| 4902 | `sound_queue_read` | u16 | 3 | 0 |  |
| 4904 | `sound_queue` | u16[] | 0 | 8 |  |
| 4940 | `job_queue_write` | u16 | 3 | 1 |  |
| 4942 | `job_queue_read` | u16 | 3 | 0 |  |
| 4944 | `job_queue` | u16[] | 0 | 6 |  |
| 4980 | `high_scores` | u8[] | 0 | 7 |  |
| 49D0 | `player_variables` | u8 | 1 | 7 |  |
| 49D3 | `marge_entry_status` | u8 | 2 | 0 |  |
| 49D4 | `marge_score` | u16 | 2 | 2 |  |
| 49D6 | `marge_grab_hints` | u8 | 1 | 0 |  |
| 49D7 | `marge_state` | u8 | 2 | 0 |  |
| 49D8 | `homer_lives` | u16 | 1 | 3 |  |
| 49DB | `homer_entry_status` | u8 | 2 | 0 |  |
| 49DC | `homer_score` | u16 | 2 | 1 |  |
| 49DE | `homer_grab_hints` | u8 | 1 | 0 |  |
| 49DF | `homer_state` | u8 | 2 | 0 |  |
| 49E0 | `bart_lives` | u16 | 1 | 3 |  |
| 49E3 | `bart_entry_status` | u8 | 2 | 0 |  |
| 49E4 | `bart_score` | u16 | 2 | 1 |  |
| 49E6 | `bart_grab_hints` | u8 | 1 | 0 |  |
| 49E7 | `bart_state` | u8 | 2 | 0 |  |
| 49E8 | `lisa_lives` | u16 | 1 | 3 |  |
| 49EB | `lisa_entry_status` | u8 | 2 | 0 |  |
| 49EC | `lisa_score` | u16 | 2 | 1 |  |
| 49EE | `lisa_grab_hints` | u8 | 1 | 0 |  |
| 49EF | `lisa_state` | u8 | 2 | 0 |  |
| 49F0 | `marge_play_status` | u8 | 2 | 1 |  |
| 49F1 | `homer_play_status` | u8 | 2 | 0 |  |
| 49F2 | `bart_play_status` | u8 | 2 | 0 |  |
| 49F3 | `lisa_play_status` | u8 | 2 | 0 |  |
| 4A02 | `marge_gauge_step` | u8 | 1 | 0 |  |
| 4A03 | `marge_gauge_delay` | u8 | 1 | 0 |  |
| 4A04 | `unused_marge_word_2` | u16 | 1 | 0 |  |
| 4A06 | `unused_marge_byte` | u8 | 1 | 0 |  |
| 4A09 | `homer_gauge_step` | u8 | 1 | 0 |  |
| 4A0A | `homer_gauge_delay` | u8 | 1 | 0 |  |
| 4A0B | `unused_homer_word_2` | u16 | 1 | 0 |  |
| 4A0D | `unused_homer_byte` | u8 | 1 | 0 |  |
| 4A10 | `bart_gauge_step` | u8 | 1 | 0 |  |
| 4A11 | `bart_gauge_delay` | u8 | 1 | 0 |  |
| 4A12 | `unused_bart_word_2` | u16 | 1 | 0 |  |
| 4A14 | `unused_bart_byte` | u8 | 1 | 0 |  |
| 4A17 | `lisa_gauge_step` | u8 | 1 | 0 |  |
| 4A18 | `lisa_gauge_delay` | u8 | 1 | 0 |  |
| 4A19 | `unused_lisa_word_2` | u16 | 1 | 0 |  |
| 4A1B | `unused_lisa_byte` | u8 | 1 | 0 |  |
| 4A1C | `continue_seconds` | u8 | 13 | 0 |  |
| 4A1D | `continue_player` | u8 | 4 | 0 |  |
| 4A21 | `continue_seconds_heard` | u8 | 4 | 0 |  |
| 4A22 | `continue_frames` | u8 | 5 | 0 |  |
| 5800 | `demo_frames` | u16 | 3 | 1 |  |
| 5813 | `marge_demo_controls` | u8 | 2 | 1 |  |
| 5823 | `homer_demo_controls` | u8 | 2 | 1 |  |
| 5833 | `bart_demo_controls` | u8 | 2 | 1 |  |
| 5843 | `lisa_demo_controls` | u8 | 2 | 1 |  |
| 5900 | `test_mode_variables` | u8 | 0 | 1 |  |
| 5908 | `test_page` | u8 | 9 | 0 |  |
| 5909 | `test_page_step` | u8 | 21 | 0 |  |
| 590A | `test_menu_length` | u8 | 3 | 0 |  |
| 590B | `test_menu_cursor_variable` | u16 | 7 | 1 |  |
| 590D | `test_menu_lines` | u16 | 2 | 1 |  |
| 5912 | `test_check_cursor` | u8 | 1 | 0 |  |
| 5913 | `test_cursor` | u8 | 4 | 0 |  |
| 5914 | `test_cursor_repeat` | u8 | 5 | 0 |  |
| 5915 | `test_music_number` | u8 | 1 | 1 |  |
| 5916 | `test_sound_number` | u8 | 1 | 2 |  |
| 5917 | `test_sound_timer` | u8 | 5 | 0 |  |
| 591A | `test_print_down` | u8 | 5 | 0 |  |
| 591B | `test_premium_start` | u8 | 2 | 1 |  |
| 591C | `test_premium_coins` | u8 | 1 | 1 |  |
| 59F1 | `coin_setting` | u8 | 1 | 1 |  |
| 59F4 | `difficulty_option` | u8 | 1 | 0 |  |
| 59F5 | `lives_option` | u8 | 1 | 0 |  |
| 59F6 | `attract_sound_option` | u8 | 1 | 0 |  |
| 59F7 | `screen_flip_option` | u8 | 1 | 0 |  |
| 59F8 | `coin_slots_setting` | u8 | 1 | 0 |  |
| 59F9 | `sound_output_option` | u8 | 1 | 0 |  |
| 59FA | `first_credit_coins_option` | u8 | 1 | 0 |  |
| 5A00 | `eeprom_address` | u8 | 3 | 0 |  |
| 5A01 | `eeprom_data` | u8 | 2 | 0 |  |
| 5A02 | `eeprom_read_data` | u8 | 5 | 0 |  |
| 5A10 | `rom_check_step` | u8 | 12 | 1 |  |
| 5A11 | `rom_check_chip` | u8 | 6 | 0 |  |
| 5A12 | `rom_check_tile_sums` | u16[] | 4 | 1 |  |
| 5A1A | `rom_check_line` | u8 | 3 | 0 |  |
| 5A1B | `rom_check_no_sound_cpu` | u8 | 3 | 0 |  |
| 5D00 | `ram_test_start` | u16 | 6 | 3 |  |
| 5D02 | `check_failed` | u8 | 4 | 0 |  |
| 5D03 | `check_11f` | u8 | 2 | 0 |  |
| 5D04 | `check_1j` | u8 | 2 | 0 |  |
| 5D05 | `check_16g` | u8 | 3 | 0 |  |
| 5D06 | `check_16f` | u8 | 4 | 0 |  |
| 5D07 | `check_9g` | u8 | 2 | 0 |  |
| 5D08 | `check_8g` | u8 | 2 | 0 |  |
| 5D09 | `check_12c` | u8 | 2 | 0 |  |
