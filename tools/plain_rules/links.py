# license:BSD-3-Clause
# copyright-holders:Sebastian Toyos
"""
Name:        plain_rules/links.py
Description: what only the game can tell decompiler/links.py
Version:     0.1.0
Created:     30-12-2026
Modified:    30-12-2026
Author:      Sebastian Toyos
"""
# the record whose links go by the field's own name: "target_of(object)", and not "object_target_of(object)"
PLAIN = "object"

# {"record.field" or "ram.variable": the structure}: the links the names file does not tell
LINKS = {
    "placement.object": "object",
    "ram.bonus_2_player_variables": "player_values",
}

# {"record.field": the name its functions have, or the names of both}, where the field's own says it badly
NAMES = {
    "object.hit_by": "hitter",
    "object.player.held": "held_object",
    "object.player.object_hit": ("object_hit_by", "set_object_hit"),
    "object.dreamland_boss_chain.chain_base": "chain_base",
    "object.dreamland_boss_chain_head.chain_base": "chain_head_base",
    "depth_row.first": "first_object",
    "object_variable.object": ("object_in", "set_object_in"),
    "sprite_entry.borrowed_object": "borrowed_object",
    "story_child_slot.child": ("child_in", "set_child_in"),
}

# {structure: (where its array starts, how many, what one is)}
ARRAYS = {
    "player_values": ("player_variables", 4, "the variables of a player, from 0"),
    "player_input": ("player_controls", 4, "the controls of a player, from 0"),
    "coin_slot": ("slot_credits", 4, "one of the coin slots, from 0"),
    "name_entry_rank": ("name_entry_ranking", 4, "a player by the score, from 0, the best"),
    "name_entry_slot": ("name_entry_records", 4, "a player's name entry, from 0"),
    "name_initials": ("name_entry_initials", 4, "the initials a player types, from 0"),
    "high_score_record": ("high_scores", 10, "a line of the high scores, from 0"),
    "queued_job": ("job_queue", 30, "a job of the queue, from 0"),
    "queued_sound": ("sound_queue", 30, "a sound command of the queue, from 0"),
    "demo_playback": ("demo_frames", 5, "the controls a demo plays"),
    "floor_map_cell": ("floor_map", 0x800, "a cell of the floor's map, from 0"),
    "palette_job": ("palette_jobs", 0x40, "one of the palettes' jobs, from 0"),
    "sprite_entry": ("MEMORY_SPRITES", 0x100, "one of the sprites, from 0"),
    "depth_row": ("MEMORY_DEPTH_ROWS", 0xC0, "what is drawn from two lines of depth, from 0"),
}

# {the test's name: (structure, the first of its array, the one after the last, what it says)}
GROUPS = {
    "is_player": ("object", 0, 8, "Whether an object is one of the players', whose second sprites are among them"),
    "is_enemy": ("object", 14, 22, "Whether an object is one of the enemies'"),
}

# {"record.field": (the test's name, what it says)}: a link that holds a number below 0x100 where it is no place
TESTS = {
    "object.player.held": ("holds_object", "Whether what a player holds is an object: a weapon of theirs is held as its number"),
}

# {function: {parameter: as it is declared}}
HEADS = {
    "story_clear_player": {"fields": "struct object *player"},
}

FUNCTIONS = {
    "story_clear_player": [
        ("fill_bytes(fields, 0u, 0x2Fu);", "fill_bytes(ADDRESS(player) + 0x28u, 0u, 0x2Fu);", "the player's fields")],
    "story_actor_run": [
        (f"story_clear_player(ADDRESS(OBJECT_NUMBER({one})) + 0x28u);", f"story_clear_player(OBJECT_NUMBER({one}));",
         "the player") for one in (0, 2, 4, 6)],
    "bonus_put_placement": [
        ("ADDRESS(placed) == 0xFFFFu", "placement_record->object == 0xFFFFu", "the record's mark, not a place")],
    "scene_put_placement": [
        ("ADDRESS(object) == 0xFFFFu", "placement_record->object == 0xFFFFu", "the record's mark, not a place")],
    "hurry_up": [
        ("player_offset = (ram.random_number & 3u) * 0xC0u; "
         "object->hurry_up.player = player_offset + ADDRESS(OBJECT_NUMBER(0));",
         "object->hurry_up.player = ADDRESS(OBJECT_NUMBER((ram.random_number & 3u) * 2u));", "a player, by its number")],
    # (team_moves has 0, 30, 60 and 90 there: a quarter of the bytes from the first player to the one meant)
    "player_take_touches": [
        ("OBJECT(ADDRESS(OBJECT_NUMBER(0)) + (move_record->first_object << 2))",
         "OBJECT_NUMBER(move_record->first_object / 24u)", "a player, by its number"),
        ("OBJECT(ADDRESS(OBJECT_NUMBER(0)) + (move_record->second_object << 2))",
         "OBJECT_NUMBER(move_record->second_object / 24u)", "a player, by its number")],
    # (the chances' place went in the register the target had been in)
    "burns_robot_start_attack": [
        ("target = OBJECT(burns_robot_quick_attack_chances[robot->burns_robot.form_extra + robot->burns_robot.form_base]);",
         "uint16_t chances = 0; "
         "chances = burns_robot_quick_attack_chances[robot->burns_robot.form_extra + robot->burns_robot.form_base];",
         "chances, not an object"),
        ("QUICK_ATTACK_CHANCE(ADDRESS(target) + ram.player_count - 1)", "QUICK_ATTACK_CHANCE(chances + ram.player_count - 1)",
         "chances, not an object")],
}
