# license:BSD-3-Clause
# copyright-holders:Sebastian Toyos
"""
Name:        plain_rules/declared.py
Description: what only the game can tell decompiler/declared.py
Version:     0.1.0
Created:     30-12-2026
Modified:    30-12-2026
Author:      Sebastian Toyos
"""
import runpy
from pathlib import Path

# the runtime's functions that write nothing of the game's memory, and its macros that read the data by the bank chosen
CALM, BANKS = (runpy.run_path(str(Path(__file__).with_name("loops.py")))[name] for name in ("CALM", "BANKS"))

# what a variable is called where nothing it is read from or goes to says it, or says it badly: {(function, variable): name}
NAMES = {
    ("bonus_show_go", "type_2"): "type_and_state",
    # (each is one of the players' objects, which they go through)
    ("wrestler_surrounded", "object_2"): "player",
    ("find_nearest_player", "object_2"): "player",
    ("enemy_target_nearest_player", "object_2"): "player",
    # (the field's value, against the way to the target)
    ("stage_7_boss_charging", "charge_direction"): "direction",
    ("stage_7_boss_charging", "charge_direction_2"): "charge_direction",
    ("stage_7_end_slow_down", "z_speed_2"): "old_z_speed",
    ("stage_7_end_take_off", "object_2"): "placed_object",
    ("stage_7_title_second_picture", "object_2"): "picture",
    ("stage_7_boss_approach", "object_2"): "target",
    # (the two bytes of the path's next address, which is kept right after)
    ("dreamland_boss_chain_head_follow_path", "direction_2"): "path_high",
    ("dreamland_boss_chain_head_follow_path", "speed"): "path_low",
    ("scaled_sine_from_table", "sine_2"): "product_high",
    # (only whether the setting is off is looked at)
}

# the things one variable held, in the order they come: {(function, variable): (name, ...)}
PARTS = {
    ("bonus_2_level", "random_bits"): ("random_number", "random_bits"),
}
