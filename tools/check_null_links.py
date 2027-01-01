"""
Name:        check_null_links.py
Description: names every link of the game's state that the C follows where nothing on the way shows that it is set
Version:     0.1.0
Created:     31-12-2026
Modified:    31-12-2026
Author:      Sebastian Toyos

A link that is 0 leads the original to place 0, where it finds the colours of the text's first tiles and goes on. In the C it is NULL,
and the game would stop. The C is read, not run:

- Each kind of object is followed from the state it is put in with, frame after frame and through the functions its handler calls, each
  way of it by what the object is at by then: its state, its steps, and which of its links are set. It is put in with none, but for its
  parent (where neither a list of the stages nor the C puts it in alone) and the target that run_enemies sees to. Where another object
  gives it its state, it is followed from there with every set of links it was seen to have. The players are followed so too.
- What an object was hit by is set where it was hit: check_collisions clears both marks of every object, and sets them together.
- Of the rest of the program, each link that is followed with nothing in the function, nor in whoever calls it, that shows it is set.

The tables of below have the ones that are set by something this does not see, or that are none and have it seen to, each with its why.
One that nothing needs any more is named, and so is a function that no longer sets what the table says it does. The links of the
program's data are not looked at: check_loaded_data.py sees that each leads where the ROM's does. A place that is not named was not seen
to be reached with none, and that is as much as this says: the plays with NULLS=FILE (docs/ram_design.md) say it of what they run.
"""
import argparse
import ctypes
import gc
import re
import sys
import time
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path[:0] = [str(ROOT / "tools"), str(ROOT / "tools/core")]
import check_shared_bytes  # noqa: E402
import data_names  # noqa: E402
from decompiler import c_text  # noqa: E402
from decompiler.copies import bare, said  # noqa: E402

NULL = ("num", 0)
SOME = ("some",)                                            # (a number that nobody follows)
DEEPEST = 3
# {a variable that leads somewhere from the start of the game on: who sets it}
ALWAYS = {**{name: "empty_queues" for name in ("sound_queue_write", "sound_queue_read", "job_queue_write", "job_queue_read")},
          "nearest_player_found": "enemy_target_nearest_player", "least_attacked_player": "find_least_attacked_player"}
# (where the game starts from: what they ask for nobody gives)
ROOTS = ("game_entry", "run_frame")
STEPS = ("state", "action", "action_step")
WAYS, PLACES = 48, 1500
# (what is kept of the functions seen: fields of their states, about 100 bytes each; and the memory it may take in all, where it stops)
KEPT, MOST = 5_000_000, 2.5e9
FREE = {"take_free_object", "find_free_object_from_4d40"}                       # (they clear a record that is free: no other's link changes)
# {(a kind's handler, a link of its object): (the function that sets it, why the object does not go by it before)}
MADE = "whoever takes the object from the free ones sets it at once"
FIRST = "its first state sets it, and the others come after"
GIVEN = {
    ("bouncing_prop_update", "bouncing_prop.owner"): ("cleared_wave_start", MADE),
    ("burns_held_part_run", "burns_held_part.robot"): ("burns_robot_part_attack_hold", MADE),
    ("buzzing_chaser_update", "target"): ("enemy_target_nearest_player", "its time is 1 when it starts to chase, and it takes a target when that ends"),
    ("dreamland_boss_chain_head_update", "dreamland_boss_chain_head.chain_base"): ("dreamland_boss_chain_tie_link", MADE),
    ("food_jump_out_update", "food_jump_out.source"): ("shaking_scenery_drop_food", "the scenery lets it out when it is hit, and it is who hit it"),
    ("fat_goon_thrower_update", "fat_goon_thrower.carried_object"): ("fat_goon_thrower_pick_up", "the step before sets it, or goes back to thinking"),
    ("mr_burns_run", "mr_burns.maggie"): ("burns_robot_let_burns_out", MADE),
    ("rescued_maggie_run", "rescued_maggie.burns"): ("burns_robot_let_burns_out", "Mr. Burns comes out before he tells her to go on"),
    ("scripted_object", "scripted_object.script"): ("scripted_object", "its kind is 0 as it is put in, and that frame gives it its script"),
    ("shaking_scenery_update", "shaking_scenery.pattern"): ("shaking_scenery_start", "the one with none stays in its first state, where nothing hits it"),
    ("speech_balloon_update", "speech_balloon.speaker"): ("burns_robot_speak", MADE),
    ("stage_3_boss", "stage_3_boss.partner"): ("stage_3_boss_start", "the first boss puts the second in in its first state, and sets the two"),
    ("stage_7_boss_update", "stage_7_boss.doors[]"): ("stage_7_boss_put_in", FIRST),
    ("teacup_goon_ride_arm_update", "teacup_goon_ride_arm.ride_hub"): ("teacup_goon_ride_put_in_arms", MADE),
    ("teacup_goon_update", "teacup_goon.hub"): ("teacup_goon_start", FIRST),
    ("wrestler_update", "wrestler.partner"): ("wrestler_put_in", "nothing hits it before that shows it"),
}
# (the kinds that nothing puts in)
UNUSED = {"unused_homer_object_update", "goon_walk_in"}
STORY = "story_actor.script", ("story_actor_start_script", "what runs a script starts it the first time")
# {why: {a function: what it follows, one after the other}}, of the players
PLAYERS = {
    "of a player who is teamed, by 'teamed' or by its state: player_take_team_offer gives the two their partner with them, and only a new start takes it away": {
        "player_attack_end": "teammate->animation teammate->attributes teammate->flags teammate->player teammate->z",
        "player_break_team": "partner->animation partner->flags partner->player partner->vitality",
        "player_check_motion": "mover->x_speed mover->y_speed", "player_check_screen_edges": "player->vitality",
        "player_eat_food": "partner->vitality partner->x_speed partner->y_speed partner->z_speed player->vitality",
        "player_play_voice": "player->kind", "player_run": "partner_object->player", "player_show_balloon": "player",
        "player_stand_on_floor": "mover->x_speed", "player_start_walking": "teammate->player", "player_stop_at_edges": "mover->y_speed",
        "player_team_attack_homer": "partner->flags", "player_team_fall": "teammate->player teammate->z teammate->z_fraction",
        "player_team_follow": "partner->x_speed", "player_team_go_on": "teammate->flags teammate->kind teammate->x_speed teammate->y_speed",
        "player_team_jump": "teammate->player", "player_team_move": "teammate->player", "player_team_ready": "teammate->flags teammate->player",
        "player_team_release": "partner->flags partner->floor_z partner->kind partner->player partner->shadow_player partner->timer",
        "player_team_split": "partner->animation partner->player", "player_team_start": "teammate->action teammate->action_step",
        "player_team_walk": "teammate->player", "player_walk": "teammate->attributes"},
    "of a player who is held: enemy_hold_player says who holds it together with the hit of a grab, which nothing else gives": {
        "player_get_free": "holder->grabber", "player_get_grabbed": "player->player.holder->grabber", "player_grabbed": "grabber->grabber",
        "player_grabbed_and_hit": "grabber->animation_flags", "player_struggle": "holder->state player->player.holder->grabber"},
    "after holds_object, here or in who calls": {
        "player_let_go": "held->attack held->state held->x_speed held->y_speed",
        "player_set_animation": "held->animation held->attributes held->kind held->x player->player.held->flags",
        "player_stop_held": "held->x_speed held->y_speed held->z_speed", "player_use_held": "held->kind"},
    "a weapon is of kind 6 to 8 (player_pick_up_weapon, player_stand_attack), and this is what is done with kind 4": {
        "player_start_throw_throwable": "held->animation held->kind"},
    "of a player at work on a heavy object, who lets it go and the state together; the one script that empties the hands (32) is of a stage with no heavy object": {
        "player_face_heavy_object": "player->player.held->x", "player_heave_heavy_object": "held_object->state",
        "player_work_heavy_object": "player->player.held->action"},
    "a hit of FF is of what touched it: take_hit_from, give_hit and players_touch set the two together": {
        "player_stand_attack": "picked_up->attack picked_up->carried picked_up->kind picked_up->parent picked_up->shadow_player picked_up->state picked_up->throwable"},
    "a blow that landed is told with the one that took it": {"player_show_hit_spark": "player->player.object_hit->x"},
}
# {(a function, what it follows): why it is never NULL there, or what is done when it is}
SETTLED = {
    **{(function, link): why for why, functions in PLAYERS.items() for function, links in functions.items() for link in links.split()},
    ("bluebird_wait_launch", "object->parent->x"): "bluebird_start hides so only the shaking scenery's: the stages' lists have it with 0 and 80",
    ("bluebird_launch_fly", "object->parent->state"): "after bluebird_wait_launch",
    ("bluebird_sit_on_scenery", "scenery->flags"): "after bluebird_launch_fly",
    ("bluebird_sit_on_scenery", "scenery->state"): "after bluebird_launch_fly",
    ("bluebird_sit_on_scenery", "scenery->x"): "after bluebird_launch_fly",
    ("dreamland_boss_chain_set_links", "previous_piece->dreamland_boss_chain"): "dreamland_boss_chain_build has tied them, to the head",
    ("drink_vendor_wait_child", "object->parent->state"): "child_out is 1 only with the one let out in parent",
    ("hat_goon_throw_wait", "object->hat_goon_throw.hat->flags"): "the step before sets it, or goes back to thinking",
    **dict.fromkeys((("bonus_put_placement", "placed->flags"), ("scene_put_placement", "object->flags")),
                    "the data has an object, or who calls gives one (PLACEMENTS)"),
    **dict.fromkeys((("palette_job_effect", "step->address"), ("palette_effect_forward", "palette_job->effect.step->address"),
                     ("palette_effect_backward", "palette_job->effect.step->address")), "a job is of this kind from start_palette_effect on, which gives it its steps"),
    ("player_run_all", "player->player.held->flags"): "after holds_object",
    ("players_update_second_sprites", "held_object->state"): "of a player at work on a heavy object, who lets it go and the state together",
    ("player_second_sprite_balloon", "player->player.partner->kind"): "of a player who is teamed, which is set with the partner",
    ("player_second_sprite_start_balloon", "partner"): "the balloon 3 is that of two who are teamed",
    **dict.fromkeys((("stage_7_scene_move_chain", "link->x"), ("stage_7_scene_move_chain", "link->x_speed"), ("stage_7_scene_move_chain", "game.chain_end_link->x"),
                     ("stage_7_scene_move_chain", "link->stage_7_link.pair->x_speed"), ("stage_7_scene_stop_chain", "link->x_speed"),
                     ("stage_7_scene_stop_chain", "link->stage_7_link.pair->x_speed")), "stage_7_scene_put_chain, the step before, ties the six in a ring, each with its pair"),
    ("stage_8_events", "game.stage_kept_object->boss_door"): "the script has something to say to the door once boss_door_stage_8_set_up has kept it",
    **dict.fromkeys((("stage_2_events", "child->shadow_player"), ("stage_2_events", "child->z")),
                    "the script 20 puts the three in with its first operations, before a frame ends, and the lists have room"),
    ("story_actor_next_operation", "script"): "story_actor_run starts the script of who is hidden, as every actor is put in; a player that the story has not put in yet "
                                              "waits, its count from 0 on, and is put in long before the 255 frames",
    ("story_actor_face_object", "object_named(data_word(script))->x"): "script 17 faces the police car's first part, which the end of stage 1 has put in",
    ("story_actor_random_player_faces", "object_named(data_word(script + 1))->x"): "script 16 faces that part too, and 36 the second actor it has just put in",
    ("story_follower", "object->parent->kind"): "it is hidden only as another actor puts it in, which is its parent",
    **dict.fromkeys((("teacup_goon_beaten", "hub->teacup_goon_ride"), ("teacup_goon_leap_off", "hub->teacup_goon_ride")),
                    "teacup_goon_start takes it from its arm, who has it from teacup_goon_ride_put_in_arms"),
    **dict.fromkeys((("find_layer_column", "map_strips"), ("find_layer_row", "map_strips")), "find_map_strips gives a table of the program's data"),
}
# {a table of the program's data whose records have an object: those that have none, for whom the C that asks for them gives one}
PLACEMENTS = {"scene_placements": {40, 41}, "bonus_placement_records": {16, 17, 18, 19}, "ending_placements": set(), "stage_title_placements": set()}
GIVES = {"stage_7_scene_put_link": "scene_put_placement(new_object, record_number)", "bonus_1_put_players": "bonus_put_placement(balloon, 16)"}
# {a link that no kind's life shows: (the function that sets it, why nothing goes by it before)}
BEFORE = "the step before sets it"
BALLOONS = "the first of the bonus's steps puts the four players' in"
ELSEWHERE = {
    "attract_marge_profile.palette_effect_job": ("attract_marge_profile_start", BEFORE),
    "bonus_1.blower": ("bonus_1_put_players", BALLOONS), "bonus_1.flyer": ("bonus_1_put_players", BALLOONS), "bonus_1.middle_part": ("bonus_1_put_players", BALLOONS),
    "bonus_results.text": ("bonus_results_show_place", BEFORE),
    "hurry_up_object": ("hurry_up_timer", "it is set with hurry_up_out, which is asked first"),
    "input": ("demo_start", "the four of a demo, before it plays"),
    "police_car_part_1": ("stage_1_end_put_police_car", BEFORE), "police_car_part_2": ("stage_1_end_put_police_car", BEFORE),
    "police_car_part_3": ("stage_1_end_put_police_car", BEFORE),
    "scene_palette_effect": ("stage_5_end_set_up", "each end's first step sets its own, stage 6's by stage_6_end_effect"),
    "scene_second_palette_effect": ("stage_5_end_set_up", BEFORE),
    "spawn_next": ("start_stage_objects", "each stage's first step"),
    "stage_kept_object": ("mr_burns_beaten", "stage 8's end comes once Mr. Burns is beaten"),
    "stage_record_entry": ("stage_1_setup", "each stage's first step sets its own"),
    "story_1_palette_effect": ("story_1_street", BEFORE),
    "test_menu_cursor_variable": ("test_open_page", "a page is opened before it is run"), "test_menu_lines": ("test_open_page", "the same"),
}
PLAYER = "player_run"
LOOPS = ("run_enemies", "run_list_1_objects", "run_child_objects", "run_stage_event")       # (what runs each object, by its kind)


COUNTERS = ctypes.c_size_t * 10


class NullError(Exception):
    """What the check cannot look at"""


def memory():
    """The bytes the process has taken"""
    if sys.platform != "win32":
        import resource
        return resource.getrusage(resource.RUSAGE_SELF).ru_maxrss * 1024
    counters = COUNTERS()                                                       # (PROCESS_MEMORY_COUNTERS_EX: two words of 32 bits, then sizes)
    if not ctypes.windll.kernel32.K32GetProcessMemoryInfo(ctypes.c_void_p(-1), counters, ctypes.sizeof(counters)):
        raise NullError("the memory the process has taken cannot be read")
    return counters[9]


def shown(value):
    """Whether a value is no NULL"""
    kind = value[0]
    if kind == "num":
        return value[1] != 0
    return kind in ("set", "at", "game") or kind == "of" and shown(value[1])


def plain(value):
    return value[1] if value[0] == "set" else ("of", plain(value[1])) if value[0] == "of" else value


def told(value):
    """A value as the C would have it"""
    kind = value[0]
    if kind == "game":
        return "game"
    if kind == "field":
        base = told(value[1])
        return f"{base}.{value[2]}" if value[1][0] in ("game", "of") else f"{base}->{value[2]}"
    if kind == "of":
        return told(value[1]) + "[]"
    if kind in ("set", "at", "parameter"):
        return told(value[1]) if kind == "set" else str(value[1])
    if kind == "num":
        return "NULL" if value[1] == 0 else str(value[1])
    if kind == "result":
        return f"what {value[1]} gives"
    if kind == "left":
        return f"what {value[1]} leaves in {value[2]}"
    return kind


def root_of(value):
    while value[0] in ("field", "of", "set"):
        value = value[1]
    return value


def depth(value):
    return 1 + depth(value[1]) if value[0] in ("field", "of", "set") else 0


def without_comments(text):
    """The text without its comments nor what a line has of blanks before one"""
    return re.sub(r"[ \t]*/\*.*?\*/", "", text, flags=re.S)


class Layout:
    """What the structures of ram.h have: which fields are links, which are arrays, and in which order they are"""

    def __init__(self, text):
        self.arrays, self.links, self.records, self.order = set(), defaultdict(set), {}, {}
        self.alias = {}
        for found in re.finditer(r"^(?:typedef )?struct (\w+)\n\{\n(.*?)^\}", text, re.S | re.M):
            self.read(found[1], found[2])

    def read(self, struct, body):
        order, view, stack = [], None, []
        lines = body.split("\n")
        # (a view's fields go by its name, which comes after them)
        views, starts = {}, []
        for at, line in enumerate(lines):
            if line.strip() == "{":
                starts.append(at)
            closed = re.match(r"\s*\}\s*(\w*);", line)
            if closed and starts:
                first = starts.pop()
                if closed[1]:
                    for inner in range(first, at):
                        views[inner] = closed[1] + "." + views.get(inner, "")
        for at, line in enumerate(lines):
            said = re.match(r"\s*((?:const |struct )*\w+) (.*);\s*$", line)
            if not said and not re.match(r"\s*(#.*|[{}]|\}\s*\w*(\[[^\]]*\])*;|(const )?(struct|union)( \w+)?)?\s*$", line):
                raise NullError(f"struct {struct}: a line that is not read: {line.strip()}")
            for said_ in [said] if said else ():
                if said_[1] in ("struct", "union"):
                    continue
                for one in said_[2].split(","):
                    found = re.match(r"\s*(\**)(\w+)((?:\[[^\]]*\])*)(?: : \d+)?$", one)
                    if not found or found[2].startswith("pad_"):
                        continue
                    name = views.get(at, "") + found[2]
                    order.append(name)
                    if found[3]:
                        self.arrays.add((struct, name))
                        self.arrays.add(name.split(".")[-1])
                        if said_[1].startswith(("struct", "const struct")) and not found[1]:
                            self.records[found[2]] = said_[1].split()[-1]
                    if found[1]:
                        self.links[struct].add(name)
        self.order[struct] = order


class State:
    """What a place of the function knows: 'names' {a variable of its own: its values}, 'fields' {(record, field): its values} and
    'left' {field: the values that any record's may have besides}"""
    __slots__ = ("names", "fields", "left")

    def __init__(self, names=None, fields=None, left=None):
        self.names, self.fields, self.left = names or {}, fields or {}, left or {}

    def copy(self):
        return State(dict(self.names), dict(self.fields), dict(self.left))

    def __eq__(self, other):
        return self.names == other.names and self.fields == other.fields and self.left == other.left

    def field(self, key):
        found = self.fields.get(key)
        if found is None:
            base, name = key
            found = frozenset({("field", base, name) if depth(base) < DEEPEST else ("deep",)}) | self.left.get(name, frozenset())
        return found


def join(one, other):
    if one is None or other is None:
        return one or other
    new = State()
    for name in one.names.keys() | other.names.keys():
        new.names[name] = one.names.get(name, frozenset()) | other.names.get(name, frozenset())
    for key in one.fields.keys() | other.fields.keys():
        new.fields[key] = one.field(key) | other.field(key)
    for name in one.left.keys() | other.left.keys():
        new.left[name] = one.left.get(name, frozenset()) | other.left.get(name, frozenset())
    return new


class Summary:
    """What a function asks of whoever calls it, and what it leaves"""

    def __init__(self):
        self.needs, self.gives, self.after, self.problems = {}, frozenset(), None, {}

    def key(self):
        return self.needs, self.gives, self.after and (self.after.fields, self.after.left), self.problems


class Follower:
    """One function, followed through all its ways"""

    def __init__(self, program, function):
        self.program, self.function, self.name = program, function, function.name
        self.summary = Summary()
        self.parameters = [name for _, _, name, *_ in function.params]
        self.loops, self.numbers = [], program.numbers

    def run(self):
        start = State({name: frozenset({("parameter", name)}) for name in self.parameters})
        self.ends = None
        after = self.block(self.function.body, start)
        self.end(after)
        if self.ends is not None:
            self.ends = State({}, {key: self.in_short(values, key[1]) for key, values in self.ends.fields.items()
                                   if root_of(key[0])[0] in ("parameter", "game", "at") and depth(key[0]) < 2},
                              {field: self.in_short(values, field) for field, values in self.ends.left.items()})
        self.summary.after = self.ends
        self.summary.gives = self.in_short(self.summary.gives, "what it gives")
        return self.summary

    def in_short(self, values, field):
        """The values a caller has to know of: one for all that are something, and of the others those it can say itself"""
        some = {value for value in values if shown(value)}
        others = values - some
        theirs = {value for value in others if value == NULL or value == SOME or root_of(value)[0] in ("parameter", "game")}
        if len(theirs) > 6:
            theirs = set()
        left = {("left", self.name, field)} if others - theirs else set()
        first = {("set", ("result", self.name))} if some else set()
        return frozenset(first | theirs | left)

    def end(self, state):
        if state is not None:
            self.ends = join(self.ends, state)

    # ---- what is followed ----

    def follow(self, values, node, state, by=None):
        """A pointer of these values is gone through: what has to be asked of the caller, and what is wrong here"""
        for value in values:
            if shown(value) or value == SOME:
                continue
            where = by or (self.name, said(node))
            if value != NULL and root_of(value)[0] in ("parameter", "game", "at"):
                self.summary.needs.setdefault(value, set()).add(where)
            else:
                self.summary.problems.setdefault(value, set()).add(where)
        self.make(node, values, state, lambda value: ("set", value) if not shown(value) and value != SOME else value)

    def make(self, node, values, state, change):
        """What is known now of a value: of the variable or field that has it, and of the others that have the same"""
        new = frozenset(change(value) for value in values if value != NULL)
        if not new:
            return
        node = bare(node)
        place = self.place(node, state, quiet=True)
        if place is not None:
            self.store(place, new, state, same=True)
        if len(values) == 1:
            value, = values
            if value[0] in ("num", "set", "some"):
                return
            to, = new
            for name, held in list(state.names.items()):
                if value in held:
                    state.names[name] = held - {value} | {to}
            for key, held in list(state.fields.items()):
                if value in held:
                    state.fields[key] = held - {value} | {to}

    # ---- places ----

    def place(self, node, state, quiet=False):
        """Where a value is: ("name", a variable) or ("field", the records it may be of, the field); None of what is no place"""
        node = bare(node)
        kind = node.kind
        if kind == "name":
            return ("name", node.value) if node.value in state.names else None
        if kind == "member":
            inner = bare(node.parts[0])
            if node.value.startswith("->"):
                values = self.value(inner, state, quiet)
                if not quiet:
                    self.follow(values, inner, state, (self.name, said(node)))
                return "field", frozenset(plain(value) for value in values if value not in (NULL, SOME)), node.value[2:]
            if inner.kind == "name" and inner.value == "game":
                return "field", frozenset({("game",)}), node.value[1:]
            base = self.place(inner, state, quiet)
            if base is None:
                return None
            if base[0] == "name":
                return "field", frozenset({("at", base[1])}), node.value[1:]
            return "field", base[1], (base[2] + "." if base[2] else "") + node.value[1:]
        if kind == "index":
            inner = bare(node.parts[0])
            at = self.value(node.parts[1], state, quiet)
            if self.is_array(inner, state):
                base = self.place(inner, state, quiet)
                if base is None:
                    return None
                last = base[2].split(".")[-1] if base[0] == "field" else base[1]
                if last in self.program.layout.records:
                    return "field", frozenset({self.element(("at", last), at)}), ""
                return ("field", base[1], base[2] + "[]") if base[0] == "field" else ("field", frozenset({("at", base[1])}), "[]")
            values = self.value(inner, state, quiet)
            if not quiet:
                self.follow(values, inner, state)
            return "field", frozenset(self.element(plain(value), at) for value in values if value not in (NULL, SOME)), ""
        if kind == "unary" and node.value == "*":
            values = self.value(node.parts[0], state, quiet)
            if not quiet:
                self.follow(values, node.parts[0], state)
            return "field", frozenset(plain(value) for value in values if value not in (NULL, SOME)), ""
        return None

    @staticmethod
    def element(base, at):
        if len(at) == 1:
            value, = at
            if value == NULL:
                return base if base[0] != "at" else ("at", f"{base[1]}[0]")
            if value[0] == "num" and base[0] == "at":
                return "at", f"{base[1]}[{value[1]}]"
        return base if base[0] == "of" else ("of", base)

    def is_array(self, node, state):
        node = bare(node)
        if node.kind == "member":
            return node.value.lstrip("->.") in self.program.layout.arrays
        return node.kind == "name" and node.value not in state.names

    def store(self, place, values, state, same=False):
        if place[0] == "name":
            state.names[place[1]] = values
            return
        _, bases, field = place
        if field.split(".")[-1].rstrip("[]") not in self.program.followed:
            return
        field = self.program.alias(field)
        many = len(bases) != 1 or any(base[0] == "of" for base in bases) or "[]" in field
        for base in bases:
            key = base, field
            state.fields[key] = (state.field(key) | values) if many and not same else values
        if same:
            return
        # (another record that is the same one under another name)
        maybe = frozenset(value for value in values if not shown(value) and value != SOME)
        if maybe and any(base[0] not in ("game",) for base in bases):
            for key in list(state.fields):
                if key[1] == field and key[0] not in bases and not self.apart(key[0], bases):
                    state.fields[key] |= maybe
            state.left[field] = state.left.get(field, frozenset()) | maybe

    @staticmethod
    def apart(one, others):
        return one[0] == "game" or one[0] == "at" and all(other[0] == "at" for other in others)

    def load(self, place, state):
        if place[0] == "name":
            return state.names[place[1]]
        _, bases, field = place
        if field == "":
            return frozenset(("field", base, "*") for base in bases)
        if field.split(".")[-1].rstrip("[]") not in self.program.followed:
            return frozenset({SOME})
        if bases == {("game",)} and field in ALWAYS:
            return frozenset({("at", f"game.{field}")})
        if bases and all(root_of(base)[1:] and str(root_of(base)[1]).split("[")[0] in self.program.data for base in bases):
            return frozenset({SOME})                        # (a link of the program's data: check_loaded_data.py sees that each leads where the ROM's)
        field = self.program.alias(field)
        return frozenset().union(*(state.field((base, field)) for base in bases)) if bases else frozenset({SOME})

    # ---- values ----

    def value(self, node, state, quiet=False):
        node = bare(node)
        kind = node.kind
        if kind == "number":
            return frozenset({("num", int(node.value.rstrip("uUlL"), 0))})
        if kind == "text":
            return frozenset({("at", node.value)})
        if kind == "name":
            name = node.value
            if name in state.names:
                return state.names[name]
            if name == "NULL":
                return frozenset({NULL})
            if name in self.numbers:
                return frozenset({("num", self.numbers[name])})
            return frozenset({("game",) if name == "game" else ("at", name)})
        if kind == "cast":
            return self.value(node.parts[0], state, quiet)
        if kind in ("member", "index") or kind == "unary" and node.value == "*":
            place = self.place(node, state, quiet)
            if place is None:
                return frozenset({SOME})
            if kind in ("member", "index") and self.is_array(node, state):
                return frozenset({("at", place[2].split(".")[-1] if place[0] == "field" else place[1])})
            return self.load(place, state)
        if kind == "unary" and node.value == "&":
            place = self.place(node.parts[0], state, quiet)
            if place is None or place[0] == "name":
                return frozenset({("at", said(node.parts[0]))})
            if place[2] == "":
                return frozenset(("set", base) if not shown(base) else base for base in place[1]) or frozenset({SOME})
            return frozenset({("at", said(node))})
        if kind == "unary" and node.value in ("++", "--") or kind == "postfix":
            place = self.place(node.parts[0], state, quiet)
            if place is None:
                return frozenset({SOME})
            was = self.load(place, state)
            new = frozenset(self.moved(value, 1 if node.value == "++" else -1) for value in was)
            if not quiet:
                self.fresh(new, state)
                self.store(place, new, state)
            return was if kind == "postfix" else new
        if kind == "unary":
            inner = self.value(node.parts[0], state, quiet)
            if node.value == "!":
                return frozenset({("num", 0), ("num", 1)})
            if node.value == "-" and all(value[0] == "num" for value in inner):
                return frozenset(("num", -value[1]) for value in inner)
            return frozenset({SOME})
        if kind == "binary":
            if node.value in ("&&", "||"):
                self.condition(node, state, quiet)
                return frozenset({("num", 0), ("num", 1)})
            left, right = (self.value(part, state, quiet) for part in node.parts)
            if node.value in ("+", "-"):
                if len(right) == 1 and next(iter(right))[0] == "num":
                    by = next(iter(right))[1] * (1 if node.value == "+" else -1)
                    return frozenset(self.moved(value, by) for value in left)
                return frozenset(("of", value) if value[0] in ("at", "set", "of", "parameter", "field", "result", "left") else SOME for value in left)
            if node.value in ("==", "!=", "<", ">", "<=", ">="):
                return frozenset({("num", 0), ("num", 1)})
            return frozenset({SOME})
        if kind == "ternary":
            yes, no = self.condition(node.parts[0], state, quiet)
            one = self.value(node.parts[1], yes, quiet) if yes else frozenset()
            other = self.value(node.parts[2], no, quiet) if no else frozenset()
            after = join(yes, no)
            if after is not None and not quiet:
                state.names, state.fields, state.left = after.names, after.fields, after.left
            return one | other
        if kind == "assign":
            return self.assign(node, state, quiet)
        if kind == "call":
            return frozenset({SOME}) if quiet else self.call(node, state)
        raise c_text.CTextError(f"{self.name}: {kind} {said(node)}")

    @staticmethod
    def moved(value, by):
        if value[0] == "num":
            return ("num", value[1] + by) if abs(value[1]) < 1000 else SOME
        if by == 0 or value == SOME:
            return value
        return value if value[0] == "of" else ("of", value)

    def fresh(self, values, state):
        """A pointer that goes on to another record of its array: what was known of the one before is not of this one"""
        for value in values:
            if value[0] == "of":
                for key in [key for key in state.fields if key[0] == plain(value)]:
                    del state.fields[key]

    def assign(self, node, state, quiet):
        left, right = node.parts
        if node.value == "=":
            values = self.value(right, state, quiet)
        else:
            self.value(right, state, quiet)
            was = self.value(left, state, quiet)
            by = self.value(right, state, True)
            if node.value in ("+=", "-=") and len(by) == 1 and next(iter(by))[0] == "num":
                values = frozenset(self.moved(value, next(iter(by))[1] * (1 if node.value == "+=" else -1)) for value in was)
            elif node.value in ("+=", "-="):
                values = frozenset(("of", value) if value[0] not in ("num", "some", "of") else value if value[0] == "of" else SOME for value in was)
            else:
                values = frozenset({SOME})
        if quiet:
            return values
        place = self.place(left, state)
        if place is not None and place[0] == "field" and place[2] == "":
            return values                                   # (a number through a pointer, or a whole record: nobody's link by its name)
        if place is not None:
            if len(values) > 12:
                values = frozenset(value for value in values if value[0] != "num" or value[1] == 0) | {SOME}
            self.fresh(values, state) if place[0] == "name" else None
            self.store(place, values, state)
        return values

    # ---- conditions ----

    def condition(self, node, state, quiet=False):
        """The state where it is so, and where it is not (None: never)"""
        yes, no = self.asked(node, state, quiet)
        self.hit(node, yes, no)
        return yes, no

    def hit(self, node, yes, no):
        """(an object that was hit has who hit it: check_collisions clears both marks of every object and sets them with the link)"""
        text = said(node).strip("()")
        found = re.fullmatch(r"([\w>.\-]+)->(?:flags & OBJECT_WAS_HIT|hit (==|!=) HIT_NONE)", text)
        state = found and (no if found[2] == "==" else yes)
        if not state:
            return
        while node.kind != "member":
            node = bare(node.parts[0])
        for value in self.value(node.parts[0], state, True) - {NULL, SOME}:
            state.fields[plain(value), "hit_by"] = frozenset({("set", ("field", plain(value), "hit_by"))})

    def asked(self, node, state, quiet):
        node = bare(node)
        if node.kind == "unary" and node.value == "!":
            yes, no = self.condition(node.parts[0], state, quiet)
            return no, yes
        if node.kind == "binary" and node.value in ("&&", "||"):
            yes, no = self.condition(node.parts[0], state, quiet)
            if node.value == "&&":
                if yes is None:
                    return None, no
                one, other = self.condition(node.parts[1], yes, quiet)
                return one, join(no, other)
            if no is None:
                return yes, None
            one, other = self.condition(node.parts[1], no, quiet)
            return join(yes, one), other
        if node.kind == "binary" and node.value in ("==", "!="):
            left, right = node.parts
            a, b = self.value(left, state, quiet), self.value(right, state, quiet)
            if len(a) == 1 and next(iter(a))[0] == "num" and not (len(b) == 1 and next(iter(b))[0] == "num"):
                left, right, a, b = right, left, b, a
            same, other = state.copy(), state.copy()
            if len(b) == 1 and next(iter(b))[0] == "num":
                number, = b
                if all(value[0] == "num" for value in a):
                    same = self.only(left, a & b, same)
                    other = self.only(left, a - b, other)
                elif number == NULL:
                    same = self.only(left, frozenset({NULL}) if any(not shown(value) for value in a) else frozenset(), same)
                    self.make(left, a, other, lambda value: value if shown(value) or value == SOME else ("set", value))
                else:
                    same = self.only(left, b, same)
                    other = self.only(left, a - b, other)
            elif all(shown(value) for value in b):
                self.make(left, a, same, lambda value: value if shown(value) or value == SOME else ("set", value))
            return (same, other) if node.value == "==" else (other, same)
        values = self.value(node, state, quiet)
        if all(value[0] == "num" for value in values):
            numbers = {value[1] != 0 for value in values}
            return state.copy() if True in numbers else None, state.copy() if False in numbers else None
        yes, no = state.copy(), state.copy()
        if self.place(node, state, True) is not None:
            self.make(node, values, yes, lambda value: value if shown(value) or value == SOME else ("set", value))
        return yes, no

    def only(self, node, values, state):
        """The state where a place has only these values; None if there is none"""
        if not values:
            return None
        place = self.place(node, state, True)
        if place is not None and (place[0] == "name" or len(place[1]) == 1):
            self.store(place, values, state, same=True)
        return state

    # ---- calls ----

    def call(self, node, state):
        name = bare(node.parts[0]).value
        given = node.parts[1:]
        if name in ("CLEAR_FIELDS", "CLEAR_FROM", "memset"):
            self.clear(name, given, state)
            return frozenset({SOME})
        if name == "COPY_FIELDS":
            for part in given[:2]:
                self.follow(self.value(part, state), part, state)
            return frozenset({SOME})
        if name == "sizeof" or name == "offsetof":
            return frozenset({SOME})
        values = [self.value(part, state) for part in given]
        summary = self.program.summaries.get(name)
        if summary is None:
            if name not in self.program.functions:
                self.program.outside[name] += 1
                for part, value in zip(given, values):      # (the runtime's go through what they are handed)
                    if any(one[0] in ("field", "result", "left") for one in value) or bare(part).value == "NULL":
                        self.follow(value, part, state)
            return frozenset({("set", ("result", name))}) if name not in self.program.functions else frozenset()
        parameters = self.program.parameters[name]
        handed = dict(zip(parameters, values))
        before = state.copy()

        def here(value):
            return self.as_here(value, name, handed, before)

        for value, wheres in summary.needs.items():
            mine = here(value)
            for where in wheres:
                self.follow_by(mine, where)
        if summary.after is not None:
            for (base, field), leaves in summary.after.fields.items():
                bases = frozenset(plain(one) for one in here(base) if one not in (NULL, SOME))
                new = frozenset().union(*map(here, leaves))
                if bases and new:
                    if new == frozenset().union(*(before.field((one, field)) for one in bases)):
                        continue
                    self.store(("field", bases, field), new, state)
            for field, leaves in summary.after.left.items():
                new = frozenset().union(*map(here, leaves))
                maybe = frozenset(value for value in new if not shown(value) and value != SOME)
                state.left[field] = state.left.get(field, frozenset()) | maybe
        else:
            return frozenset({SOME})
        given_back = frozenset().union(*map(here, summary.gives)) if summary.gives else frozenset({SOME})
        return given_back

    def as_here(self, value, name, handed, before):
        """A value of a function that is called, as this one has it"""
        kind = value[0]
        if kind == "parameter":
            return handed.get(value[1], frozenset({SOME}))
        if kind == "field":
            bases = {plain(one) for one in self.as_here(value[1], name, handed, before) if one not in (NULL, SOME)}
            return frozenset().union(*(before.field((one, value[2])) for one in bases)) if bases else frozenset({SOME})
        if kind == "set":
            return (frozenset(one if shown(one) else ("set", one) for one in self.as_here(value[1], name, handed, before) if one != NULL) or
                    frozenset({("set", ("result", name))}))
        if kind == "of":
            return frozenset(one if one[0] in ("of", "some") else NULL if one == NULL else ("of", one) for one in self.as_here(value[1], name, handed, before))
        return frozenset({value})

    def follow_by(self, values, where):
        for value in values:
            if shown(value) or value == SOME:
                continue
            if value != NULL and root_of(value)[0] in ("parameter", "game", "at"):
                self.summary.needs.setdefault(value, set()).add(where)
            else:
                self.summary.problems.setdefault(value, set()).add((*where[:2], self.name))

    def clear(self, name, given, state):
        layout = self.program.layout
        record = bare(given[0])
        whole = record.kind == "unary" and record.value == "&" and bare(record.parts[0]).value == "game"
        if whole:
            bases, struct = frozenset({("game",)}), "game"
        else:
            values = self.value(record, state)
            if name != "memset" or record.kind == "name":
                self.follow(values, record, state)
            bases = frozenset(plain(value) for value in values if value not in (NULL, SOME))
            struct = next((one for one in self.program.kinds.get((self.name, record.value), ())), None) if record.kind == "name" else None
        if struct is None:
            return
        order = layout.order[struct]
        tops = [one.split(".")[0] for one in order]
        first = tops.index(given[1].value) if name != "memset" else 0
        last = len(order) - 1 - tops[::-1].index(given[2].value) if name == "CLEAR_FIELDS" else len(order) - 1
        for field in order[first:last + 1]:
            self.store(("field", bases, field), frozenset({NULL}), state)

    # ---- statements ----

    def block(self, statements, state):
        for statement in statements:
            if state is None:
                return None
            state = self.step(statement, state)
        return state

    def step(self, statement, state):
        kind = statement.kind
        if kind == "declare":
            for name, stars, value in statement.names:
                if value is not None:
                    values = self.value(value, state)
                    self.fresh(values, state)
                    state.names[name] = values
                else:
                    state.names[name] = frozenset({SOME})
            return state
        if kind == "expression":
            self.value(statement.expressions[0], state)
            return state
        if kind == "return":
            for value in statement.expressions:
                self.summary.gives |= self.value(value, state)
            self.end(state)
            return None
        if kind == "block":
            return self.block(statement.body, state)
        if kind == "jump":
            if statement.value is None:
                return state
            if statement.value not in ("break", "continue"):
                raise c_text.CTextError(f"{self.name}: {statement.value}")
            for loop in reversed(self.loops):
                if statement.value == "break" or not loop["switch"]:
                    loop[statement.value] = join(loop[statement.value], state)
                    break
            return None
        if kind == "if":
            yes, no = self.condition(statement.expressions[0], state)
            yes = self.block(statement.body, yes)
            no = self.block(statement.other, no) if statement.other else no
            return join(yes, no)
        if kind == "switch":
            return self.switch(statement, state)
        if kind in ("do", "while", "for"):
            return self.loop(statement, state)
        raise c_text.CTextError(f"{self.name}: {kind}")

    def switch(self, statement, state):
        node = statement.expressions[0]
        values = self.value(node, state)
        self.loops.append({"switch": True, "break": None, "continue": None})
        now, default, waiting, seen = None, False, [], set()
        inside = statement.body[0].body
        cases = {self.number(inner.expressions[0]) for inner in inside if inner.kind == "case" and inner.expressions}
        for inner in inside:
            if inner.kind == "case":
                if not inner.expressions:
                    default = True
                    here = self.kept(node, values, None, cases, state)
                else:
                    here = self.kept(node, values, self.number(inner.expressions[0]), cases, state)
                now = join(now, here)
            elif now is not None:
                now = self.step(inner, now)
        loop = self.loops.pop()
        after = join(now, loop["break"])
        return after if default else join(after, self.kept(node, values, None, cases, state))

    def number(self, node):
        found = self.value(node, State(), True)
        value = next(iter(found))
        return value[1] if value[0] == "num" else said(node)

    def kept(self, node, values, number, cases, state):
        """The state in a case: None if no value leads there"""
        if number is None:
            left = frozenset(value for value in values if value[0] != "num" or value[1] not in cases)
            return self.only(node, left, state.copy()) if left else None
        if ("num", number) in values or any(value[0] != "num" for value in values):
            return self.only(node, frozenset({("num", number)}), state.copy())
        return None

    def loop(self, statement, state):
        if statement.kind == "for" and statement.other:
            state = self.step(statement.other[0], state)
        top, after = state, None
        for turn in range(12):
            self.loops.append({"switch": False, "break": None, "continue": None})
            now, out = top.copy(), None
            if statement.kind != "do" and statement.expressions:
                now, out = self.condition(statement.expressions[0], now)
            now = self.block(statement.body, now)
            loop = self.loops.pop()
            now = join(now, loop["continue"])
            if now is not None:
                if statement.kind == "do":
                    now, out = self.condition(statement.expressions[0], now)
                elif statement.kind == "for" and len(statement.expressions) > 1:
                    self.value(statement.expressions[1], now)
            after = join(out, loop["break"])
            new = join(top, now)
            if turn > 2:                                    # (a count: any number)
                for name, values in new.names.items():
                    if values != top.names.get(name) and all(value[0] in ("num", "some") for value in values):
                        new.names[name] = frozenset({SOME})
            if new == top:
                break
            top = new
        else:
            self.program.endless.add(self.name)
        return after


class Program:
    """All the functions of a version, each with what it asks and leaves"""

    def __init__(self, folder):
        ram = without_comments((folder / "ram.h").read_text(encoding="ascii"))
        self.layout = Layout(ram)
        self.numbers = {name: int(value, 0) for name, value in re.findall(
            r"^(?:\t|#define )(\w+)(?: = |\s+)\(?(-?(?:0x[0-9A-Fa-f]+|\d+))u?\)?,?$", ram, re.M)}
        self.numbers.update(true=1, false=0)
        self.data = set(re.findall(r"^#define (\w+) \(\(const [\w ]+ \*+\)\(?\w+_data\)+$", ram, re.M))
        self.followed = {name.split(".")[-1] for names in self.layout.links.values() for name in names}
        self.functions, self.where, self.kinds, self.unread = {}, {}, {}, {}
        self.outside, self.endless = defaultdict(int), set()
        self.aliases = self.same_storage(folder)
        for path in [folder / "ram.h", *sorted(folder.rglob("*.c"))]:
            if {"board", "sound"} & set(path.relative_to(folder).parts):
                continue
            text = without_comments(path.read_text(encoding="ascii"))
            for found in re.finditer(r"^((?:static inline |static )?)(\w[\w* ]*?\b\w+\([^;\n]*\)\n\{\n.*?^\}\n)", text, re.S | re.M):
                name = re.search(r"(\w+)\(", found[2])[1]
                if "#if" in found[2]:
                    found_ = re.sub(r"^#if.*?\n(.*?)^#else\n.*?^#endif\n", r"\1", found[2], flags=re.S | re.M)
                else:
                    found_ = found[2]
                try:
                    self.functions[name], = c_text.parse(found_)
                except (c_text.CTextError, ValueError) as error:
                    self.unread[name] = str(error)
                    continue
                self.where[name] = path.relative_to(folder).as_posix()
                for kind, pointer in re.findall(r"struct (\w+) \*(\w+)", found[2]):
                    self.kinds.setdefault((name, pointer), []).append(kind)
        self.parameters = {name: [one[2] for one in function.params] for name, function in self.functions.items()}
        self.summaries = {}
        self.solve()

    @staticmethod
    def same_storage(folder):
        """{a field of an object: the first of the names its storage has}"""
        fields = check_shared_bytes.Fields(folder)
        first = {}
        return {name: first.setdefault(at, name) for name, at in sorted(fields.storage.items(), key=lambda one: ("." in one[0], one[0]))}

    def forget(self):
        """Lets go of what was seen of the functions"""
        self.known, self.same, self.weight = {}, {}, 0

    def names_of(self, field):
        return [name for name, first in self.aliases.items() if first == field] or [field]

    def alias(self, field):
        return self.aliases.get(field, field)

    def calls(self, name):
        found = set()
        for statement in self.functions[name].body:
            for one in statement.walk():
                for node in [value for _, _, value in one.names if value is not None] + one.expressions:
                    for inner in node.walk():
                        if inner.kind == "call" and inner.parts[0].value in self.functions:
                            found.add(inner.parts[0].value)
        return found

    def around(self, name):
        """What is left of the variables by a function that runs the objects: what each asks for is said of each (kinds)"""
        summary = Summary()
        summary.after = State()
        for each in self.reached(name):
            after = self.summaries[each].after if each in self.summaries else None
            for (base, field), leaves in after.fields.items() if after else ():
                if base == ("game",):
                    had = summary.after.fields.get((base, field), frozenset({("field", base, field)}))
                    summary.after.fields[base, field] = had | {one if one == NULL or shown(one) else ("left", each, field) for one in leaves
                                                               if one != ("field", base, field)}
        return summary

    def reached(self, *names):
        seen, left = set(), list(names)
        while left:
            one = left.pop()
            for each in self.called[one] - seen:
                seen.add(each)
                left.append(each)
        return seen

    def solve(self):
        called = {name: self.calls(name) for name in self.functions}
        self.called = called
        order, seen = [], set()

        def visit(name):
            stack = [(name, iter(sorted(called[name])))]
            seen.add(name)
            while stack:
                top, rest = stack[-1]
                one = next((one for one in rest if one not in seen), None)
                if one is None:
                    order.append(top)
                    stack.pop()
                else:
                    seen.add(one)
                    stack.append((one, iter(sorted(called[one]))))
        for name in sorted(self.functions):
            if name not in seen:
                visit(name)
        self.rounds = 0
        last = set(self.functions)
        while True:
            self.rounds += 1
            changed, now = 0, set()
            for name in order:
                if name in self.summaries and not called[name] & last:
                    continue
                if name in LOOPS:
                    self.summaries[name] = self.around(name)
                    continue
                follower = Follower(self, self.functions[name])
                new = follower.run()
                if name not in self.summaries or self.summaries[name].key() != new.key():
                    changed += 1
                    now.add(name)
                    last.add(name)
                    self.summaries[name] = new
            last = now
            if not changed or self.rounds > 8:
                break


class Life(Follower):
    """A kind of object's handler, followed from its first state on through the functions it calls: each way by what the object is at by then"""

    def __init__(self, program, function, chain=()):
        super().__init__(program, function)
        self.chain, self.gives, self.result = chain, [], (None, None)

    def of_free(self):
        """Whether what is stored is of a record just taken, which nobody goes by"""
        return bool(FREE & {self.name, *self.chain})

    # ---- the ways ----

    def at(self, state):
        """What keeps two ways apart: the object's state and steps, and which of its links are set"""
        found = []
        for (base, field), values in state.fields.items():
            if base != ("parameter", self.program.me):
                continue
            if field in STEPS or field in self.program.steps:
                found.append((field, values))
            elif field == "flags":
                found.append((field, values == frozenset({NULL})))
            elif field in self.program.own:
                found.append((field, all(shown(value) for value in values)))
        return frozenset(found)

    def merge(self, states):
        ways = {}
        for state in states:
            at = self.at(state)
            ways[at] = join(ways[at], state) if at in ways else state
        if len(ways) <= WAYS:
            return list(ways.values())
        one = None
        for state in ways.values():
            one = join(one, state)
        return [one]

    def ways(self, state):
        """[(what it gives, the state it leaves)]"""
        self.gives = []
        self.gives += [(frozenset(), after) for after in self.many(self.function.body, [state])]
        return self.gives

    def many(self, statements, states):
        for statement in statements:
            if not states:
                return []
            states = self.merge([after for state in states for after in self.one(statement, state)])
        return states

    def inside(self, node):
        """The program's function a node calls, or None"""
        return node.parts[0].value if node.kind == "call" and node.parts[0].value in self.program.functions else None

    def split(self, node, state):
        """The states where a condition is so, and those where it is not"""
        node = bare(node)
        if node.kind == "unary" and node.value == "!":
            yes, no = self.split(node.parts[0], state)
            return no, yes
        if node.kind == "binary" and node.value in ("&&", "||"):
            yes, no = self.split(node.parts[0], state)
            more, less = [], []
            for each in yes if node.value == "&&" else no:
                one, other = self.split(node.parts[1], each)
                more += one
                less += other
            return (more, no + less) if node.value == "&&" else (yes + more, less)
        if self.inside(node):
            yes, no = [], []
            for values, after in self.called(node, state):
                if not values or any(value != NULL for value in values):
                    yes.append(after.copy())
                if not values or any(value[0] not in ("num", "set", "at") or value == NULL for value in values):
                    no.append(after)
            return yes, no
        yes, no = self.condition(node, state)
        return [yes] if yes else [], [no] if no else []

    def kept_call(self, statement):
        """The call whose result a statement does nothing but keep, or None"""
        node = None
        if statement.kind == "declare" and len(statement.names) == 1 and statement.names[0][2] is not None:
            node = bare(statement.names[0][2])
        elif statement.kind == "expression" and bare(statement.expressions[0]).kind == "assign" and bare(statement.expressions[0]).value == "=":
            node = bare(bare(statement.expressions[0]).parts[1])
        return node if node is not None and self.inside(node) else None

    def one(self, statement, state):
        kind = statement.kind
        kept = self.kept_call(statement)
        if kept is not None:
            out = []
            for values, after in self.called(kept, state):
                self.result = kept, values or frozenset({SOME})
                out.append(super().step(statement, after))
            self.result = None, None
            return out
        if kind == "expression":
            node = bare(statement.expressions[0])
            if self.inside(node):
                return [after for _, after in self.called(node, state)]
            self.value(node, state)
            return [state]
        if kind == "return":
            node = bare(statement.expressions[0]) if statement.expressions else None
            if node is not None and self.inside(node):
                self.gives += self.called(node, state)
            else:
                self.gives.append((self.value(node, state) if node is not None else frozenset(), state))
            return []
        if kind == "block":
            return self.many(statement.body, [state])
        if kind == "jump":
            if statement.value is None:
                return [state]
            for loop in reversed(self.loops):
                if statement.value == "break" or not loop["switch"]:
                    loop[statement.value].append(state)
                    break
            return []
        if kind == "if":
            yes, no = self.split(statement.expressions[0], state)
            yes = self.many(statement.body, self.merge(yes))
            return yes + (self.many(statement.other, self.merge(no)) if statement.other else no)
        if kind == "switch":
            return self.cases(statement, state)
        if kind in ("do", "while", "for"):
            return self.around(statement, state)
        return [super().step(statement, state)]

    def cases(self, statement, state):
        node = statement.expressions[0]
        values = self.value(node, state)
        self.loops.append({"switch": True, "break": [], "continue": []})
        now, default, inside = [], False, statement.body[0].body
        numbers = {self.number(one.expressions[0]) for one in inside if one.kind == "case" and one.expressions}
        for one in inside:
            if one.kind == "case":
                number = self.number(one.expressions[0]) if one.expressions else None
                default |= number is None
                here = self.kept(node, values, number, numbers, state)
                if here is not None:
                    now = self.merge(now + [here])
            elif now:
                now = self.merge([after for each in now for after in self.one(one, each)])
        out = now + self.loops.pop()["break"]
        if not default:
            here = self.kept(node, values, None, numbers, state)
            if here is not None:
                out.append(here)
        return out

    def around(self, statement, state):
        if statement.kind == "for" and statement.other:
            Follower.step(self, statement.other[0], state)
        top, out = [state], []
        for turn in range(12):
            self.loops.append({"switch": False, "break": [], "continue": []})
            now, done = [each.copy() for each in top], []
            if statement.kind != "do" and statement.expressions:
                now, done = self.split_all(statement.expressions[0], now)
            now = self.many(statement.body, self.merge(now))
            loop = self.loops.pop()
            now = self.merge(now + loop["continue"])
            if statement.kind == "do":
                now, less = self.split_all(statement.expressions[0], now)
                done += less
            elif statement.kind == "for" and len(statement.expressions) > 1:
                for each in now:
                    self.value(statement.expressions[1], each)
            out = done + loop["break"]
            new = self.merge([each.copy() for each in top] + now)
            for each in new if turn > 2 else ():                                # (a count that goes on is any number)
                for name, values in each.names.items():
                    if len(values) > 2 and all(value[0] in ("num", "some") for value in values):
                        each.names[name] = frozenset({SOME})
            if len(new) == len(top) and all(one == other for one, other in zip(new, top)):
                break
            top = new
        return out

    def split_all(self, node, states):
        yes, no = [], []
        for state in states:
            one, other = self.split(node, state)
            yes += one
            no += other
        return yes, no

    # ---- calls ----

    def call(self, node, state):
        if node is self.result[0]:
            return self.result[1]
        if not self.inside(node):
            return super().call(node, state)
        given, one = frozenset(), None
        for values, after in self.called(node, state):
            given |= values
            one = join(one, after)
        if one is not None:
            state.names, state.fields, state.left = one.names, one.fields, one.left
        return given or frozenset({SOME})

    def called(self, node, state):
        """[(what the function gives, the state after)], each way of it apart"""
        name, program = node.parts[0].value, self.program
        if name in self.chain or name not in program.matter or len(self.chain) > 25:
            values = super().call(node, state)
            return [(values, state)]
        given, back = [], {}
        for part in node.parts[1:]:
            inner = bare(part)
            own = bare(inner.parts[0]).value if inner.kind == "unary" and inner.value == "&" and bare(inner.parts[0]).kind == "name" else None
            if own in state.names or own is not None and own != "game" and own not in self.numbers:
                back[own] = ("at", f"&{len(self.chain)}{own}")                  # (a variable of its own that the function sets)
                state.fields[back[own], "*"] = state.names.get(own, frozenset({SOME}))
                given.append(frozenset({back[own]}))
            else:
                given.append(self.value(part, state))
        handed = dict(zip(program.parameters[name], given))
        same = program.same.setdefault
        key = name, frozenset(handed.items()), frozenset(same(one, one) for one in state.fields.items()), frozenset(state.left.items())
        if key not in program.known:
            program.found.append({})
            follower = Life(program, program.functions[name], (*self.chain, self.name))
            ways = {}
            for values, after in follower.ways(State(handed, dict(state.fields), dict(state.left))):
                after.names = {}
                at = follower.at(after), frozenset(value != NULL for value in values)
                ways[at] = (values | ways[at][0], join(ways[at][1], after)) if at in ways else (values, after)
            for _, after in ways.values():
                after.fields = {place: same(values, values) for place, values in after.fields.items()}
                program.weight += len(after.fields)
            program.weight += len(key[2])
            if program.weight > KEPT:                                           # (it is found again if it is asked for)
                program.forget()
            program.known[key] = list(ways.values()), program.found.pop()
            if memory() > MOST:
                raise NullError(f"over {MOST / 1e9:.1f} GB in {' < '.join((name, self.name, *reversed(self.chain)))}")
        ways, found = program.known[key]
        for value, wheres in found.items():
            program.found[-1].setdefault(value, set()).update(wheres)
        out = []
        for values, after in ways:
            names, fields = dict(state.names), dict(after.fields)
            for own, at in back.items():
                names[own] = fields.pop((at, "*"), frozenset({SOME}))
            out.append((values, State(names, fields, dict(after.left))))
        for at in back.values():
            state.fields.pop((at, "*"), None)
        return out

    def handed_at(self, node, state):
        """The caller's variable a pointer leads to, or None"""
        values = self.value(node.parts[0], state, True) if node.kind == "unary" and node.value == "*" else ()
        one = next(iter(values)) if len(values) == 1 else SOME
        return one if one[0] == "at" and one[1].startswith("&") and (one, "*") in state.fields else None

    def assign(self, node, state, quiet):
        at = None if quiet or node.value != "=" else self.handed_at(bare(node.parts[0]), state)
        if at is None:
            return super().assign(node, state, quiet)
        values = state.fields[at, "*"] = self.value(node.parts[1], state)
        return values

    def load(self, place, state):
        if place[0] == "field" and place[2] == "" and len(place[1]) == 1:
            values = state.fields.get((next(iter(place[1])), "*"))
            if values is not None:
                return values
        return super().load(place, state)

    def store(self, place, values, state, same=False):
        if same or place[0] != "field" or not self.of_free():
            super().store(place, values, state, same)
            return
        fields, left = dict(state.fields), dict(state.left)
        super().store(place, values, state, same)
        mine = {(base, self.program.alias(place[2])) for base in place[1]}
        state.fields.update({key: had for key, had in fields.items() if key not in mine})
        state.left = left

    # ---- what is found ----

    def follow(self, values, node, state, by=None):
        self.follow_by(values, by or (self.name, said(node)))
        self.make(node, values, state, lambda value: ("set", value) if not shown(value) and value != SOME else value)

    def follow_by(self, values, where):
        for value in values:
            if not shown(value) and value != SOME:
                self.program.found[-1].setdefault(value, set()).add(where[:2])


class Kinds:
    """The kinds of object of a version, each with the links it follows with none"""

    def __init__(self, program, folder, data):
        self.program = program
        bodies = check_shared_bytes.functions_of(folder, check_shared_bytes.Fields(folder))
        self.handlers = defaultdict(list)
        self.told = set()                                                       # (those the loop hands the object's state)
        for key, (handler, case) in check_shared_bytes.handlers_of(bodies, check_shared_bytes.constants(folder)).items():
            self.handlers[handler].append(key)
            if f"{handler}(object, state)" in case:
                self.told.add(handler)
        self.bodies = {name: one.body for name, one in bodies.items()}
        self.fatherless = self.put_in_alone(data)
        children = {(said_[at + 5], said_[at + 7] & 0x7F) for said_ in check_shared_bytes.bytes_of(data, "child object").values() for at in range(0, len(said_) - 7, 8)}
        # (what the tables name has to be there: by an older name it would say nothing)
        links = program.layout.links["object"] | {name.split("[")[0] for name in program.layout.links["object"]}
        for handler, link in GIVEN:
            if handler not in self.handlers or link.replace("[]", "") not in links:
                raise NullError(f"GIVEN says {link} of {handler}, and the C has no such kind or no such link")
        for handler in UNUSED:
            if (self.fatherless | children) & set(self.handlers[handler]):
                raise NullError(f"{handler} is put in, and UNUSED says that nothing does")
        self.handlers[PLAYER].append(PLAYER)                                    # (the players are no kind of a list's, and are followed as one)
        self.targets = self.given_targets(folder)
        if not self.sets("place_child_object", "parent"):
            raise NullError("place_child_object does not give a child its parent")
        self.prepare()

    def put_in_alone(self, data):
        """The kinds that something puts in with no parent: the stages' lists, the waves of enemies, and the C itself"""
        found = set()
        for name, records in re.findall(r"^\[(\w+)\] spawn list\n((?:record spawn .*\n)+)", (data / "spawns.txt").read_text(encoding="utf-8"), re.M):
            for record in records.splitlines():
                numbers = record.split()[2:]
                if numbers[0] != "FFFF":
                    found.add((0 if name.startswith("enemy_wave") else (int(numbers[3], 16) & 0xC) >> 2, int(numbers[6], 16) & 0x7F))
        for body in self.bodies.values():
            for variable, number in re.findall(r"take_free_object\(&(\w+), (\d)\)", body):
                found |= {(int(number), int(kind) & 0x7F) for kind in re.findall(rf"\b{variable}->type = (-?\d+);", body)}
        return found

    def given_targets(self, folder):
        """{a kind of enemy: the link that run_enemies gives nobody's object when it has none}; with None for the kinds it does not name"""
        loop = self.bodies["run_enemies"]
        if "*target = &game.nobody;" not in loop:
            return {}
        ram = (folder / "ram.h").read_text(encoding="ascii")
        chooser = re.search(r"\*\*enemy_target\(.*?\n\{\n(.*?)^\}", ram, re.S | re.M)
        if "enemy_target(object)" not in loop or chooser is None:
            return {None: "target"}
        named = re.findall(r"(?:case (\w+)|default):\s+return &object->([\w.]+);", chooser[1])
        return {self.program.numbers[kind] if kind else None: self.program.alias(link) for kind, link in named}

    def prepare(self):
        """Which functions have to do with links, steps or states: only those are followed way by way"""
        program = self.program
        self.switched = {name: {found[1] for statement in function.body for one in statement.walk() if one.kind == "switch"
                                for found in [re.fullmatch(r"\(*\w+->([\w.]+)\)*", said(one.expressions[0]))] if found}
                         for name, function in program.functions.items()}
        program.followed |= {*STEPS, "flags"} | {field.split(".")[-1] for fields in self.switched.values() for field in fields}
        direct = set()
        for name, function in program.functions.items():
            for statement in function.body:
                for one in statement.walk():
                    for node in [value for _, _, value in one.names if value is not None] + one.expressions:
                        for inner in node.walk():
                            if (inner.kind == "member" and inner.value.lstrip("->.") in program.followed or
                                    inner.kind == "call" and inner.parts[0].value in ("CLEAR_FROM", "CLEAR_FIELDS", "memset")):
                                direct.add(name)
        program.matter = direct | {name for name in program.functions if program.reached(name) & direct}
        program.found, program.apart = [], None
        program.forget()

    def state_names(self, handler):
        """What a handler calls the state that the loop hands it"""
        return self.program.parameters[handler][1:] if handler in self.told else []

    def me(self, handler):
        """The parameter that is its object"""
        return next(name for name in self.program.parameters[handler] if "object" in self.program.kinds.get((handler, name), ()))

    def links_of(self, handler):
        """{a link of its object that the kind follows: how the object comes with it}"""
        program = self.program
        me = self.me(handler)
        links = {value[2] for value in program.summaries[handler].needs if value[0] == "field" and value[1] == ("parameter", me)}
        keys = self.handlers[handler]
        given = {self.targets.get(key[1], self.targets.get(None)) for key in keys if key != PLAYER and key[0] == 0}
        found = {}
        for link in sorted(links):
            born, _ = next((given for (kind, name), given in GIVEN.items() if kind == handler and program.alias(name) == program.alias(link)),
                           STORY[1] if program.alias(link) == program.alias(STORY[0]) else (None, None))
            if born is not None and not self.sets(born, link):
                raise NullError(f"{born} does not give {handler} its {link}")
            found[link] = "set" if (born or link == "parent" and not self.fatherless & set(keys) or
                                    given == {link}) else "none"
        return found

    def sets(self, function, link):
        """Whether a function gives a link, by any of its names, something that is not NULL"""
        return any(re.search(rf"[.>]{re.escape(name).replace(re.escape('[]'), r'\[.*?\]')} = (?!NULL)", self.bodies.get(function, ""))
                   for name in self.program.names_of(link))

    def steps_of(self, handler):
        """The fields of its object, besides its state, that say what a kind does next"""
        near = self.program.reached(handler) | {handler}
        if "enemy_think" in near:                                               # (the shared fight's actions are the same for all: by its state is enough)
            return ()
        return tuple(sorted({self.program.alias(field) for name in near for field in self.switched[name]} - {"state"}))

    def in_order(self):
        """The handlers to look at, those with the same links and steps together: what is seen of a function for one is so for the next"""
        return sorted((name for name in self.handlers if self.program.parameters[name] and name not in UNUSED),
                      key=lambda name: (sorted(self.links_of(name)), self.steps_of(name), name))

    def life(self, handler):
        """{(function, expression): the states in which it follows NULL}"""
        program = self.program
        links, me, steps = self.links_of(handler), self.me(handler), self.steps_of(handler)
        if not links:
            return {}, 0
        program.me, program.steps, program.own = me, set(steps), set(links)
        if program.apart != (program.own, steps):                               # (what was seen of a function is for kinds with the same links and steps)
            program.apart = program.own, steps
            program.forget()
        states = {self.number(one) for statement in program.functions[handler].body for inner in statement.walk()
                  if inner.kind == "switch" and said(bare(inner.expressions[0])) in (*self.state_names(handler), f"{me}->state") for one in inner.body[0].body if one.kind == "case" and one.expressions}
        found, done, after, unknown = defaultdict(set), set(), set(), False
        work = [(0, (0,) * len(steps), tuple(sorted(links.items())))]
        while work:
            entry = work.pop()
            if entry in done:
                continue
            done.add(entry)
            for state, now, has in self.frame(handler, steps, entry, found):
                after.add((now, has))
                unknown |= state is None
                if state is not None:
                    work.append((state, now, has))
            if not work:                                                        # (and the states that nothing on the way gives: another object does)
                missing = states if unknown else states - {state for state, _, _ in done}
                work = [(state, now, has) for state in missing for now, has in after if (state, now, has) not in done]
            if len(done) > PLACES:
                raise NullError(f"{handler} has more than {PLACES} places")
        return found, len(done)

    def number(self, statement):
        return Life(self.program, next(iter(self.program.functions.values()))).number(statement.expressions[0])

    def frame(self, handler, steps, entry, found):
        """What the object is at after a frame that finds it at an entry; what it follows with none goes to 'found'"""
        program = self.program
        state, now, links = entry
        mine = ("parameter", program.me)
        fields = {(mine, "state"): frozenset({("num", state)})}
        fields.update({(mine, step): frozenset({SOME if number is None else ("num", number)}) for step, number in zip(steps, now)})
        for link, has in links:
            there = ("set", ("field", mine, link))
            fields[mine, link] = frozenset({"none": {NULL}, "set": {there}, "maybe": {NULL, there}}[has])
        names = {name: frozenset({("parameter", name)}) for name in program.parameters[handler]}
        names[program.me] = frozenset({("set", mine)})
        for name in self.state_names(handler):
            names[name] = frozenset({("num", state)})
        program.found = [{}]
        out = set()
        for _, after in Life(program, program.functions[handler]).ways(State(names, fields)):
            if after.fields.get((mine, "flags")) == frozenset({NULL}):
                continue                                                        # (it is an object no more)
            has = []
            for link, _ in links:
                values = after.field((mine, link))
                none = [value for value in values if not shown(value) and value != SOME]
                has.append((link, "set" if not none else "none" if len(none) == len(values) else "maybe"))
            numbers = [()]
            for step in steps:
                values = after.field((mine, step))
                may = [value[1] for value in values] if len(values) < 4 and all(value[0] == "num" for value in values) else [None]
                numbers = [(*one, number) for one in numbers for number in may]
            out |= {(value[1] & 0xFF if value[0] == "num" else None, one, tuple(has)) for value in after.field((mine, "state")) for one in numbers}
        for value, wheres in program.found[0].items():
            if value == NULL:
                for where in wheres:
                    found[where].add(state)
        return out


def elsewhere(program, near, folder):
    """{(function, expression): the links it may be} of what the functions that no kind of object reaches follow with nothing to show it is set. An
    array of pointers, but for the state's own, and a link of a record that is not of the state's, are the program's data"""
    found = defaultdict(set)
    states = set(check_shared_bytes.rows_of(folder))
    text = (folder / "state_places.c").read_text(encoding="ascii")
    states |= set(re.findall(r"sizeof\(struct (\w+)\)", text))
    if "object" not in states or "palette_job" not in states:
        raise NullError(f"the state's records are not found: {sorted(states)}")
    links = program.layout.links
    data = {"*"} | {name for struct, names in links.items() if struct not in states for name in names} - \
        {name for struct, names in links.items() if struct in states for name in names}

    def link(value):
        kind = value[0]
        return "NULL" if value == NULL else value[2] if kind in ("field", "left") else link(value[1]) if kind in ("of", "set") else kind
    for name, summary in program.summaries.items():
        if name in LOOPS:
            continue
        for value, wheres in [*summary.problems.items(), *(summary.needs.items() if name in ROOTS else ())]:
            for where in wheres:
                if where[0] not in near and link(value) not in data:
                    found[where[:2]].add(link(value))
    return found


def placements(folder, bodies):
    """What is wrong of PLACEMENTS and GIVES, by the data and the C; and how many records it looked at"""
    wrong, looked = [], 0
    text = (folder / "tables.txt").read_text(encoding="utf-8")
    records = {name: re.findall(r"^record placement (\w+)", re.search(rf"^\[{name}\][^\n]*\n((?:[^\[\n].*\n|\n)*)", text, re.M)[1], re.M)
               for name in PLACEMENTS}
    records["object start"] = re.findall(r"^record story_object_start (\w+)", (folder / "objects.txt").read_text(encoding="utf-8"), re.M)
    for name, found in records.items():
        looked += len(found)
        none = {number for number, one in enumerate(found) if one == data_names.CALLERS}         # (the others are an object's number: data_assets.py)
        if not found or none != PLACEMENTS.get(name, set()):
            wrong.append(f"{name}: {len(found)} records, and those with no object are {sorted(none)}")
    wrong += [f"{name} does not say {said_}" for name, said_ in GIVES.items() if said_ not in bodies.get(name, "")]
    return wrong, looked


def main():
    parser = argparse.ArgumentParser(description=__doc__.strip().split("\n")[2], formatter_class=argparse.RawDescriptionHelpFormatter,
                                     epilog="\n".join(__doc__.strip().split("\n")[7:]))
    parser.add_argument("source", nargs="?", default=ROOT / "src", type=Path)
    parser.add_argument("--data", default=ROOT / "assets/data", type=Path)
    parser.add_argument("--only", nargs="+", help="only these handlers")
    parser.add_argument("--all", action="store_true", help="and what is settled, with its why")
    options = parser.parse_args()
    sys.setrecursionlimit(20000)
    gc.disable()                                                                # (nothing of what is read goes until the end)
    start = time.time()
    program = Program(options.source)
    if program.unread:
        raise NullError(f"not read: {program.unread}")
    kinds = Kinds(program, options.source, options.data)
    gc.freeze()
    gc.enable()
    print(f"{len(program.functions)} functions read in {time.time() - start:.0f} s", flush=True)
    follows, places, looked = defaultdict(set), 0, 0
    for handler in options.only or kinds.in_order():
        found, many = kinds.life(handler)
        looked += many > 0
        places += many
        for where, states in found.items():
            follows[where].add((handler, tuple(sorted(states))))
    near = set(kinds.handlers) | program.reached(*kinds.handlers)
    others = {} if options.only else elsewhere(program, near, options.source)
    used, (wrong, records) = set(), placements(options.data, kinds.bodies)
    for where, by in sorted(follows.items()):
        why = SETTLED.get(where)
        used.add(where)
        text = f"{where[0]} follows {where[1]}: {', '.join(f'{handler} in state {states}' for handler, states in sorted(by)[:3])}{f' and {len(by) - 3} more' if len(by) > 3 else ''}"
        if why is None:
            wrong.append(text)
        elif options.all:
            print(f"  {text}: {why}")
    for where, links in sorted(others.items()):
        whys = {link: SETTLED.get(where) or link in ELSEWHERE and kinds.sets(ELSEWHERE[link][0], link) and ELSEWHERE[link][1] or None for link in links}
        used |= {where, *links}
        for link, why in sorted(whys.items()):
            if why is None:
                wrong.append(f"{where[0]} follows {where[1]}, which may be {link}")
            elif options.all:
                print(f"  {where[0]} follows {where[1]}, {link}: {why}")
    if not options.only:
        wrong += [f"nothing follows {one} any more, and it has a why" for one in [*SETTLED, *ELSEWHERE] if one not in used]
    for line in wrong:
        print(line)
    print(f"{memory() / 1e9:.1f} GB at the end")
    print(f"check_null_links: {len(wrong)} wrong; {looked} kinds of object that follow links of theirs, {places} places of theirs, {len(follows)} places in the C "
          f"followed with none; {len(others)} more elsewhere; {records} records of the data that put an object in; {time.time() - start:.0f} s")
    return 1 if wrong else 0


if __name__ == "__main__":
    sys.exit(main())
