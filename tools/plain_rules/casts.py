# license:BSD-3-Clause
# copyright-holders:Sebastian Toyos
"""
Name:        plain_rules/casts.py
Description: what only the game can tell decompiler/casts.py
Version:     0.1.0
Created:     30-12-2026
Modified:    30-12-2026
Author:      Sebastian Toyos
"""
from pathlib import Path

INCLUDE = Path(__file__).resolve().parents[2] / "runtime" / "include" / "game"
# what the C uses besides its own: the runtime's functions and macros
HEADERS = [INCLUDE / "screen.h", INCLUDE / "memory.h", INCLUDE / "support.h"]
# the least and the most a number can be, where the C it is read in does not say it
RANGES = {
    # how much more than the arcade's a port's screen shows at a side (support.h)
    "SCREEN_MORE_LEFT": (0, 0x1000), "SCREEN_MORE_RIGHT": (0, 0x1000),
    # one for each of the four bits of players_playing, and 1 where there is none (count_players_in_game: no one else writes it)
    "work_ram.player_count": (0, 4),
    # every write is one of these numbers (0 to 4), all of them constants
    "work_ram.map_area": (0, 4),
    # the four players, one after another (bonus_2_contest, bonus_2_set_up_players, bonus_2_intro_set_up)
    "work_ram.bonus_2_player_number": (0, 4),
}
