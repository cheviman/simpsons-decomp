# What the original program has and the game's C does not

Every function of the 053248's program is decompiled. 3626 were in the C that the 25 scenarios verified (`9053c56c`);
these are the ones that are not in the game's C by themselves, with the reason of each group. Nothing else was taken out: what the
original's other functions do is in `src/`, and where the C has functions that the original does not, it is because what
several had in common was written once.

## Gone: 79

**77 jumps between banks.** The program's window shows one bank of 8 KB at a time, so a routine of another bank is reached
by a slot at the bank's start that jumps to it. They did nothing else; the C calls the routine by its name.

57 the program used:

`vector_enemy_take_special_hit`, `vector_enemy_score_and_release`, `vector_enemy_leave_side`, `vector_print_text`,
`vector_object_setup`, `vector_apply_gravity`, `vector_set_hit_box`, `vector_remove_past_right_edge`,
`vector_stop_at_screen_edges`, `vector_print_game_text`, `vector_clear_list_1_objects`, `vector_face_direction`,
`vector_choose_walk_animation`, `vector_goon_start`, `vector_enemy_think`, `vector_enemy_act`, `vector_enemy_react`,
`vector_enemy_climb`, `vector_enemy_hurt_become_goon`, `vector_goon_setup`, `vector_ask_sound_cpu_check`,
`vector_set_speed_by_direction`, `vector_direction_to`, `vector_choose_nearest_player`, `vector_next_random_byte`,
`vector_measure_target`, `vector_spawn_child`, `vector_floor_at_offset`, `vector_floor_ahead`, `vector_floor_ahead_x`,
`vector_floor_ahead_y`, `vector_check_skip`, `vector_queue_job`, `vector_reset_sound`, `vector_check_landing`,
`vector_set_walk_speed_by_direction`, `vector_direction_to_offset`, `vector_palette_request`, `vector_find_free_slot`,
`vector_queue_sound`, `vector_queue_sound_unless_attract`, `vector_clear_objects`, `vector_clear_sprites`,
`vector_print_hex_word`, `vector_clear_layer_a`, `vector_clear_layer_b`, `vector_clear_text_layer`,
`vector_queue_sound_always`, `vector_insert_high_score`, `vector_high_score_rank`, `vector_find_free_slot_by_flags`,
`vector_draw_layer_strips`, `vector_set_layer_modes`, `vector_erase_text`, `vector_play_scene_music`,
`vector_set_scroll_x`, `vector_set_scroll_y`

20 it never did:

`unused_vector_hat_goon_set_up`, `unused_vector_umbrella_goon_set_up`, `unused_vector_shovel_goon_set_up`,
`unused_story_vector_no_op_1`, `unused_story_vector_no_op_2`, `unused_vector_eeprom_write_sum`,
`unused_vector_enemy_leave_side`, `unused_vector_print_hex_byte`, `unused_vector_no_op_1`,
`unused_vector_enemy_on_screen`, `unused_vector_enemy_pick_walk_animation`, `unused_vector_enemy_become_goon`,
`unused_vector_kind_90_effect`, `unused_vector_no_op_2`, `unused_vector_scaled_sine`,
`unused_vector_enemy_find_attack_range`, `unused_vector_enemy_start_climbing`, `unused_vector_take_floor_priority`,
`unused_vector_no_op_3`, `unused_vector_collide_with_list_1_objects`

**2 that were no code of their own.** Where an entry past the end of a table of code would lead, the middle of another routine.
The tables have their real length since, and the game never goes there: `palette_effects_overrun`, `story_1_bart_steps_overrun`.

## With no function of their own any more: 105

**104 that only did what another one does.** The original reaches some of its routines by more than one place: a kind's step that jumps
to the routine of every kind, a second copy of the same code, or a stage's step that is the same in all of them. Their place in the tables of
steps leads to the function that does it (`tools/core/decompiler/second_names.py`); each is still named, with its place, in `symbols.txt`.
The names are those of the verified C (`9053c56c`).

| What does it | What came to it |
|---|---|
| `stage_run` (`stages/stage_1.c`) | `stage_1_play`, `stage_2_play`, `stage_3_cemetery_play`, `stage_4_play`, `stage_5_play`, `stage_6_play`, `stage_7_play`, `stage_8_final_fight`, `stage_8_play` |
| `enemy_end_action_with_animation` (`enemies/lumberjack.c`) | `armed_goon_action_end`, `donut_throw_end`, `fat_goon_strike_end`, `goon_action_end`, `hat_goon_throw_end`, `ninja_attack_end`, `ninja_rush_end`, `ninja_vanish_end` |
| `stage_title_card` (`stages/title_cards.c`) | `stage_1_title`, `stage_2_title`, `stage_3_forest_title`, `stage_4_title`, `stage_5_title`, `stage_6_title`, `stage_7_title`, `stage_8_title` |
| `enemy_end_action_with_time` (`enemies/goon_actions.c`) | `fat_goon_back_off_end`, `fat_goon_body_slam_end`, `fat_goon_thrower_end`, `goon_back_off_walk`, `goon_jump_attack_run_end`, `gorilla_back_off_end`, `one_eared_rabbit_step_forward_end` |
| `stage_opening` (`stages/stage.c`) | `stage_1_opening`, `stage_2_opening`, `stage_3_cemetery_opening`, `stage_3_forest_opening`, `stage_4_opening`, `stage_5_opening`, `stage_7_opening` |
| `stage_over` (`stages/stage.c`) | `stage_1_over`, `stage_3_cemetery_over`, `stage_4_over`, `stage_5_over`, `stage_7_over`, `stage_8_over` |
| `stage_players_exit` (`stages/stage.c`) | `stage_1_exit`, `stage_3_cemetery_exit`, `stage_4_exit`, `stage_8_exit` |
| `check_hits_with_enemies` (`objects/collisions.c`) | `robot_scrap_fly`, `running_animal_hurt_enemies`, `throwable_hurt_enemies` |
| `player_attack_move` (`players/states.c`) | `player_attack_3`, `player_attack_finish`, `player_swing_6` |
| `story_actor_run` (`scenes/story_actor.c`) | `story_extra_actor`, `story_extra_actor_2`, `story_extra_actor_3` |
| `burns_robot_throw_piece` (`bosses/burns_robot.c`) | `burns_robot_throw_piece_2`, `burns_robot_throw_piece_4` |
| `enemy_climb_up_aside_start` (`enemies/enemy_climbing.c`) | `enemy_climb_up_left_start`, `enemy_climb_up_right_start` |
| `enemy_start_grab` (`enemies/grabbing_zombie.c`) | `fat_goon_grab_approach`, `zombie_grab_start` |
| `goon_jump_in_land` (`enemies/goons.c`) | `fat_goon_from_below_land`, `fat_goon_jump_in_land` |
| `player_attack_walking` (`players/states.c`) | `player_attack_1`, `player_attack_2` |
| `attract_restart` (`attract/warning.c`) | `warning_skip` |
| `burns_debris_run` (`bosses/burns_robot_parts.c`) | `burns_debris_run_e6` |
| `camera_update` (`stages/scroll.c`) | `stage_follow_camera` |
| `clear_layer_a` (`video/clear.c`) | `job_clear_layer_a` |
| `clear_layer_b` (`video/clear.c`) | `job_clear_layer_b` |
| `clear_text_layer` (`video/clear.c`) | `job_clear_text_layer` |
| `clear_tile_layers` (`video/clear.c`) | `job_clear_all_layers` |
| `dreamland_boss_run_step` (`bosses/dreamland_boss.c`) | `dreamland_boss_update` |
| `dreamland_boss_third_change_flash` (`bosses/dreamland_boss.c`) | `dreamland_boss_last_change_kind` |
| `enemy_back_to_thinking_after_animation` (`enemies/enemy_hit_reactions.c`) | `enemy_hurt_recover` |
| `goon_back_off_start` (`enemies/goon_actions.c`) | `fat_goon_back_off` |
| `goon_from_below_leap` (`enemies/goons.c`) | `fat_goon_from_below_rise` |
| `goon_rush_in_start` (`enemies/goons.c`) | `fat_goon_walk_in_go` |
| `krusty_balloon_run_rebound` (`bosses/krusty_balloon.c`) | `krusty_balloon_stomp_bounce` |
| `platform_scenery_react_steps` (`objects/floor_scenery.c`) | `platform_scenery_react` |
| `player_keep_life` (`players/motion.c`) | `player_idle` |
| `player_team_together` (`players/states.c`) | `player_team_resume` |
| `player_throw_throwable` (`players/states.c`) | `player_throw_carried_5` |
| `police_car_take_hits` (`objects/police_car.c`) | `police_car_driving_off` |
| `robot_punch_recover` (`enemies/robot.c`) | `robot_hit_strike_back_recover` |
| `robot_punch_second_hit` (`enemies/robot.c`) | `robot_hit_strike_back_second` |
| `stage_3_boss_head_to_partner` (`bosses/stage_3_boss.c`) | `stage_3_boss_follow_partner` |
| `stage_7_boss_recover` (`bosses/stage_7_boss.c`) | `stage_7_boss_charge_end` |
| `stage_8_boss_face_motion` (`bosses/stage_8_boss.c`) | `unused_stage_boss_face_motion` |
| `stage_boss_any_player_down` (`bosses/stage_bosses.c`) | `stage_8_boss_player_down` |
| `stage_boss_move_on_screen` (`bosses/stage_bosses.c`) | `stage_3_boss_jump_on` |
| `stage_boss_next_player_slot` (`bosses/stage_bosses.c`) | `stage_8_boss_next_player` |
| `stage_boss_player_is_near` (`bosses/stage_bosses.c`) | `stage_8_boss_player_is_close` |
| `stage_boss_set_hit_box` (`bosses/stage_bosses.c`) | `stage_8_boss_set_box` |
| `start_player_colour_cycles` (`stages/title_cards.c`) | `stage_start_colour_cycles` |
| `story_actor_next_operation` (`scenes/story_actor.c`) | `story_actor_continue` |
| `take_hit_box` (`objects/object_setup.c`) | `set_hit_box` |
| `test_colour_row` (`test_mode/menu.c`) | `test_unmark_row` |
| `test_menu_update` (`test_mode/menu.c`) | `test_factory_setting_wait` |
| `test_run_page` (`test_mode/menu.c`) | `test_mode_run` |
| `throwable_stop` (`objects/obstacles.c`) | `robot_scrap_burst_start` |

**`palette_request`**, which only chose one of the palette's requests by a number the caller had just put in a variable: the caller calls the
one it wants (`request_palette_sets`, `request_palette_effect`, `request_background_colour`, `request_palette_fade`, `request_white_flash`,
`request_palette_clear`; `tools/core/decompiler/requests.py`).

**4 that the verified C did not have by themselves either.** `player_throw_obstacle`, whose code is that of `player_throw_throwable` over
again, and three that only jump: `player_broom_swing` to `player_attack_move`, `burns_debris_run_other` to `burns_debris_run`, and
`unused_vector_fireman_goon_effect`, which nothing calls, to `beaten_enemy_effect`.

## Decompiled, kept to be read, and not built: 78

`src/board/` holds what only the arcade's board needs. The owner of the project had them taken out of the game on
30-12-2026: a computer has no such memories, chips nor coin doors to test.

| File | Functions | What for |
|---|---|---|
| `boot.c` | 13 | the power-on test of the board's memories, its ROMs and its sound program |
| `checks.c` | 13 | the test mode's ROM, screen, colour and I/O checks |
| `eeprom.c` | 16 | the EEPROM's wires, a bit at a time; the settings are `game_settings` |
| `menu.c` | 2 | the test mode's page runner, for the pages above |
| `options.c` | 2 | the start buttons and the coin options of the cabinet |
| `rom_check.c` | 17 | the test mode's ROM check |
| `sound_test.c` | 14 | the test mode's sound test, which asks the arcade's sound program |
| `text.c` | 1 | the text those screens print |

`boot.c`: `check_work_ram`, `ram_rom_check`, `set_check_colours`, `print_rom_sum`, `test_ram_words`, `test_ram_bytes`,
`add_bank_bytes`, `add_fixed_bytes`, `add_rom_bytes`, `print_check_result`, `ask_sound_cpu_check`,
`read_sound_rom_sum`, `send_sound_command_and_wait`

`checks.c`: `test_rom_check_page`, `test_rom_check_open`, `unused_test_rom_check_next_step`, `test_rom_check_run`,
`test_screen_check_page`, `test_screen_check_draw`, `test_color_check_page`, `test_color_check_draw`,
`test_color_check_draw_ramp`, `test_io_check_page`, `test_io_check_open`, `test_io_check_run`,
`test_io_check_draw_bit`

`eeprom.c`: `eeprom_test`, `eeprom_reset_settings`, `eeprom_verify`, `eeprom_write`, `eeprom_read`, `eeprom_send_unlock`,
`eeprom_send_write`, `eeprom_send_address`, `eeprom_send_data`, `eeprom_deselect`, `eeprom_wait_ready`,
`eeprom_send_lock`, `eeprom_send_read`, `eeprom_receive_data`, `unused_eeprom_send_ones`, `eeprom_delay`

`menu.c`: `test_menu_page`, `unused_test_print_hex_word`

`options.c`: `test_start_buttons_page`, `test_back_to_menu`

`rom_check.c`: `test_rom_check_step`, `test_rom_check_start`, `test_rom_check_sum_tiles`, `test_rom_check_tiles_result`,
`test_rom_check_sum_sprites`, `test_rom_check_1f`, `test_rom_check_1d`, `test_rom_check_done`, `test_sum_tile_rom`,
`test_sum_sprite_rom`, `test_check_rom_sum`, `test_print_rom_ok`, `test_print_rom_bad`, `start_sample_rom_check`,
`check_sample_rom_1f`, `check_sample_rom_1d`, `sample_rom_check_answered`

`sound_test.c`: `test_music_page`, `test_music_first_choice`, `test_music_choice`, `test_music_open`, `test_music_replay`,
`test_music_play`, `test_sound_test_next`, `test_sound_test_first_press`, `test_sound_page`,
`test_sound_first_choice`, `test_sound_choice`, `test_sound_open`, `test_sound_replay`, `test_sound_play`

`text.c`: `print_hex_word`

## Decompiled, and the runtime's own in their place: 5

| Function | Program | Why |
|---|---|---|
| `eeprom_write`, `eeprom_read` | 053248 | a setting sent bit by bit to the chip that keeps them; here `game_settings` (`runtime/replaced.txt`) |
| `sound_reset` | Z80 | the reset's test, which writes and reads back every byte of the Z80's memory; the game's needs none, so it takes the time the test took (`runtime/sound_replaced.txt`) |
| `check_rom` | Z80 | adds up the sound program's ROM, which the game does not have; it takes the time good chips take, and answers their sum |
| `check_samples` | Z80 | adds up the samples' ROMs, for the arcade's test mode; the game's samples are sound files, so it answers the sums of good chips |

What the three of the sound program were is in `src/sound/self_test.c`, to be read; the game does not build it.

**5 more of the sound program that the game has not by themselves** (`docs/native_sound.md`). Four were the arcade's chips, and with
`--timed` they are written, for the reference: `write_fm_register` and `write_fm_channel_register`, which sent a value to the YM2151 when
it was ready; `restart_pass_timer`, which started its timer again; and `nmi_return`, the end of a wait for the K053260. The game asks the
layer instead (`runtime/include/sound/layer.h`), and `runtime/src/sound_schedule.c` says when a pass comes. The fifth,
`start_music_channel`, took the next track of a song's header: it is a turn of the loop of who starts a song (`src/sound/main.c`).
