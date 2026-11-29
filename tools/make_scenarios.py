"""
Name:        make_scenarios.py
Description: writes the control scripts of tests/controls: the attract mode, the EEPROM's factory reset, each page
             of the test mode, games of one and four players, a continue, the story before the first stage
             untouched, and a four-player game in each of the eight stages and the two bonus games, to its
             boss's end and, in the last, the ending; and the 2 players version's (tests/controls/simpsons2p)
Version:     0.1.0
Created:     05-11-2026
Modified:    25-11-2026
Author:      Sebastian Toyos

Usage: python tools/make_scenarios.py [simpsons2p | simpsons2pj]

The players do what a script can do without looking: each one walks right, attacks every ATTACK_EVERY frames,
jumps every JUMP_EVERY, and walks down and up the street in turn. A game starts with a coin and the start button
in a seat: Marge in the first, then Homer, Bart and Lisa. The first player's attack button skips the story before
the first stage.

Places of the work RAM that make the rest of the game reachable (found by kref's ROM reads of the stage names,
the code that reads them, and the RAM of games losing their lives):
  - the game's mode, at 4800: 0 in the attract mode, 2 while a game is played (1 as it ends);
  - the game's step, at 4803: 1 the story before the first stage, then the stages and what is between them
    (STEPS), and its stage within the step, at 4804, which a step's handler starts from 0 (the step's setup:
    the stage's script from bank 13, its scene, 4867, the table at E88D's entry for it, BA87: LDX #$E88D;
    LDA <$03; LDA A,X; STA <$67). The game goes on to the next step as the program does at a step's end (A75E:
    INC <$03, then 4804-4806 cleared): pokes of 4804-4806 to 0 and of 4803 to a step, while the first stage is
    played, start that step whole (a poke of the step alone, during the story, loads its stage's place but not
    its script: the players walk and nothing comes);
  - each player's lives, at 49D1 + 8 x the player's character (Marge 0, Homer 1, Bart 2, Lisa 3: in the 4 players
    version, the seat; 2 at the start): a poke every LIVES_EVERY frames keeps them up, so a game goes on as long as
    the script says (TMNT keeps them the same way, 060101 + 8 x player).
The test switch held from the power-on resets the EEPROM's settings ("EEP ROM TEST OK, RECOMMAND SET COMPLETE");
pressed during the attract mode it opens the test mode's menu, which the first player's joystick and attack button
go through.

The 2 players World version (simpsons2p; its RAM places are the same) has two seats, and a game starts with a
character select (PLAYER SELECT, about ten seconds): the first player's cursor starts on Marge, the second's on
Homer, a push of the joystick moves it to the next character no one has, and the attack button picks; when the
time runs out, each one gets the character under the cursor. Its test mode's menu takes a move of the cursor every
MENU_STEP_2P frames (at MENU_STEP, one move in two is lost); its item 7 is the coin mechanism (two independent coin
slots, or two slots for common credits), and its coin and game options open a page for each setting, the cursor on
EXIT: up takes it to the setting's last choice, the attack button picks it, and down brings it back to EXIT.
"""
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
CONTROLS = ROOT / "tests" / "controls"

STEP = 0x4803
STEP_STAGE = 0x4804             # the stage within the step, then two bytes the step's handler clears with it
LIVES = 0x49D1                  # the first player's; each other player's 8 bytes further
COIN_AT = 700                   # the attract mode's title is on by then
START_AT = 760
SKIP_STORY_AT = 1600
STEP_POKE_AT = 2500             # the first stage is played by then
PLAY_FROM = 1700
ATTACK_EVERY = 8
JUMP_EVERY = 240
LIVES_EVERY = 300
WANDER_EVERY = 480              # down for WANDER_STEP frames, then up as long, in each of these
WANDER_STEP = 60
# the frame the next step starts at in each step's game, these players beating its boss (measured on build/bin/kref,
# within 1000 frames): their games go on PAST_THE_END frames past it, for the boss's end and the next step's start.
# Stage 3's game plays its step 7 too (the cemetery's second part, which a poke alone leaves without its graphics)
STEP_ENDS = {2: 11000, 3: 4000, 4: 18000, 6: 29000, 8: 25000, 9: 25000, 11: 24000, 12: 5000, 13: 34000, 15: 34000}
PAST_THE_END = 1500
# stage 8: the players let go once Mr. Burns falls (about frame 34500; a button skips the ending as it does the
# stories), and the ending runs: the family (step 16, from about 35000), the staff roll, THANK YOU FOR PLAYING, the
# game round again from stage 1 (step 2, about 40000), where no one plays, the continue countdowns, the game's end
# (its mode 1 about 45000) and the attract mode
ENDING_LAST = 50000
# a one-player game's player who does nothing after the story: her lives run out about frames 3100 and 4100
CONTINUE_AT = 4600              # and the continue countdown runs until about 5700
BUY_IN_AT = 3000                # a coin while she plays: a life more
SERVICE_AT = 700                # the test mode's menu opens with the test switch pressed in the attract mode
MENU_STEP = 60                  # the frames between two moves of the menu's cursor

# the game's steps (4803) and what they are
STEPS = {
    2: "stage 1, Downtown Springfield",
    3: "the first bonus game (the Krusty dolls blown up)",
    4: "stage 2, Krustyland",
    6: "stage 3, the night forest and the cemetery",
    8: "stage 4, the street of Moe's Tavern",
    9: "stage 5, the gorge and its cave",
    11: "stage 6, Dreamland",
    12: "the second bonus game",
    13: "stage 7, Channel 6",
    15: "stage 8, the Springfield Nuclear Power Plant",
}

# the test mode's menu: its items, from the top
TEST_PAGES = ["rom", "screen", "color", "io", "music", "sound", "start", "options"]

# The 2 players version: its menu's items, the frames between two moves of its cursor, and the frame the next step
# starts at in each step's game of two players (measured on build/bin/kref with the version's ROM, within 500 frames;
# in stage 8's, Mr. Burns falls about frame 30000, and the ending starts by 30250)
TEST_PAGES_2P = ["rom", "screen", "color", "io", "music", "sound", "coin_mechanism", "options"]
MENU_STEP_2P = 120
STEP_ENDS_2P = {2: 11500, 3: 4000, 4: 17500, 6: 26000, 8: 22500, 9: 25000, 11: 24500, 12: 4500, 13: 26000,
                15: 29750}
# The 2 players Japan version (simpsons2pj) is the 2 players World one's game with its own texts and balance: the
# same select screen and test mode, its steps' ends its own (measured as the World one's, within 250 frames; in stage
# 8's, Mr. Burns falls and the ending starts about frame 39100)
STEP_ENDS_2PJ = {2: 11000, 3: 4000, 4: 17750, 6: 25750, 8: 21000, 9: 25750, 11: 24500, 12: 4000, 13: 25750,
                 15: 38750}
TWO_PLAYER_STEP_ENDS = {"simpsons2p": STEP_ENDS_2P, "simpsons2pj": STEP_ENDS_2PJ}
# its enemies hurt more: a character can lose two lives between two of LIVES_EVERY's pokes, and its seat leaves the
# game (stage 8's first seat, about frame 18000: 4A38 FF), so its stages keep them up more often
TWO_PLAYER_LIVES_EVERY = {"simpsons2p": LIVES_EVERY, "simpsons2pj": 40}
# and in stage 4's pool room the man in pink waits with his arms crossed, the stage held, until a player walks down
# the room (in the World version the players' wander takes them there; here it does not, and an attack stops a walk):
# from frame 8000 to 9500 they stop attacking and the first walks down, he says "Ha, ha, made you look!" and the
# stage goes on
TWO_PLAYER_RESTS = {"simpsons2p": {}, "simpsons2pj": {8: (8000, 9500, "down1")}}
# its select screen: the presses that pick the characters, from PICK_AT, PICK_STEP frames apart. The second player
# moves first, so that the first one's cursor goes past the character the second took
PICK_AT = 800
PICK_STEP = 30
CHARACTERS = ["marge", "homer", "bart", "lisa"]
PICKS_2P = {
    ("marge", "homer"): ["attack1", "attack2"],
    ("bart", "lisa"): ["right2", "right2", "attack2", "right1", "right1", "attack1"],
}
# the characters of each step's game: each pair plays every other stage and one bonus game
PAIRS_2P = {2: ("marge", "homer"), 3: ("marge", "homer"), 4: ("bart", "lisa"), 6: ("marge", "homer"),
            8: ("bart", "lisa"), 9: ("marge", "homer"), 11: ("bart", "lisa"), 12: ("bart", "lisa"),
            13: ("marge", "homer"), 15: ("bart", "lisa")}
# its options: the settings in the page's list (the first one has a row for each seat), the factory setting, EXIT
OPTION_ROWS_2P = 7


def start(lines, players):
    """a coin and the start button in each seat"""
    for player in players:
        lines.append(f"{COIN_AT + 10 * (player - 1)} press coin{player}")
    for player in players:
        lines.append(f"{START_AT + 10 * (player - 1)} press start{player}")


def pick(lines, characters):
    """the 2 players version's select screen: the presses that give the seats these characters (one character: the
    first player's cursor moved to it from Marge); the frame after the last"""
    if len(characters) == 1:
        presses = ["right1"] * CHARACTERS.index(characters[0]) + ["attack1"]
    else:
        presses = PICKS_2P[tuple(characters)]
    frame = PICK_AT
    for index, press in enumerate(presses):
        lines.append(f"{frame} press {press} 6")
        # (the two seats keeping the characters their cursors start on pick at once)
        if presses[index + 1:index + 2] != ["attack2"] or press != "attack1":
            frame += PICK_STEP
    return frame


def play(lines, players, first, last, keep_lives=False, characters=None, lives_every=LIVES_EVERY, rest=None):
    """the players walk right, attack and jump from frame 'first' to 'last', and walk down and up the street in
    turn (WANDER_EVERY frames, each player a quarter of it later), so that an enemy above or below them is in
    reach too; with keep_lives, the lives of their characters (CHARACTERS' names; the seat's by default) kept up
    every 'lives_every' frames (a multiple of ATTACK_EVERY); in 'rest' (from, to, held), they stand still but for
    the button held (as 'down1')"""
    start = len(lines)
    lives = [CHARACTERS.index(name) for name in characters] if characters else [player - 1 for player in players]
    for player in players:
        lines.append(f"{first} hold right{player}")
    for frame in range(first, last - WANDER_EVERY, WANDER_EVERY):
        for player in players:
            begin = frame + (player - 1) * WANDER_EVERY // 4
            lines += [f"{begin} hold down{player}", f"{begin + WANDER_STEP} release down{player}",
                      f"{begin + WANDER_EVERY // 2} hold up{player}",
                      f"{begin + WANDER_EVERY // 2 + WANDER_STEP} release up{player}"]
    for frame in range(first, last, ATTACK_EVERY):
        for player in players:
            lines.append(f"{frame} press attack{player} 2")
        if (frame - first) % JUMP_EVERY == JUMP_EVERY // 2:
            for player in players:
                lines.append(f"{frame} press jump{player} 2")
        if keep_lives and (frame - first) % lives_every == 0:
            for character in lives:
                lines.append(f"{frame} poke {LIVES + 8 * character:04X} 02")
    for player in players:
        lines.append(f"{last} release right{player}")
    if rest:
        begin, end, held = rest
        kept = [line for line in lines[start:] if not begin <= int(line.split()[0]) < end or " poke " in line]
        lines[start:] = kept + [f"{begin} release {press}{player}" for player in players
                                for press in ("right", "up", "down")] + [f"{begin} hold {held}", f"{end} release {held}"]             + [f"{end} hold right{player}" for player in players]


def test_page(lines, item, step=MENU_STEP):
    """the test mode's menu, its cursor down to item 'item' (from 1), and the page opened: the frame it opens at"""
    lines.append(f"{SERVICE_AT} press service 10")
    frame = SERVICE_AT + 200
    for _ in range(item - 1):
        lines.append(f"{frame} press down1 6")
        frame += step
    lines.append(f"{frame} press attack1 6")
    return frame + step


def write(folder, name, header, lines):
    text = "\n".join([f"# {line}" for line in header] + lines) + "\n"
    (folder / f"{name}.txt").write_text(text, encoding="ascii", newline="\n")


def common(folder, pages, step, seats):
    """the scripts every version has: the attract mode, the EEPROM's reset and the test mode's pages but its I/O
    check and the version's own pages"""
    write(folder, "attract", ["The attract mode from power-on, no input: the RAM and ROM check (the Z80's own test too), "
                              "the", "title, the family's profiles, the demo game, and the attract mode again"],
          ["7200 end"])

    write(folder, "eeprom_reset", ["The test switch held from power-on: the EEPROM's settings back to the recommended "
                                   "ones", "(EEP ROM TEST OK, RECOMMAND SET COMPLETE), then the switch let go"],
          ["0 hold service", "900 release service", "2400 end"])

    # the test mode's pages, one script each
    lines = []
    frame = test_page(lines, pages.index("rom") + 1, step)
    lines.append(f"{frame + 12000} end")
    write(folder, "test_rom", ["The test mode's ROM check: the tile, sprite and sample ROMs read through their chips"],
          lines)

    for name, what in (("screen", "the screen check's patterns"), ("color", "the color check's bars")):
        lines = []
        frame = test_page(lines, pages.index(name) + 1, step)
        for press in range(8):
            lines.append(f"{frame + 120 * press} press attack1 6    # the next one, or the page's exit")
        lines.append(f"{frame + 120 * 8 + 300} end")
        write(folder, f"test_{name}", [f"The test mode's {name} check: {what}, the attack button pressed in turn"],
              lines)

    lines = []
    frame = test_page(lines, pages.index("io") + 1, step)
    for player in range(1, seats + 1):
        for control in ("left", "right", "up", "down", "attack", "jump", "start"):
            if (player, control) != (1, "attack"):
                lines.append(f"{frame} press {control}{player} 8")
                frame += 15
    for seat in range(1, seats + 1):
        lines.append(f"{frame} press coin{seat} 8")
        frame += 15
    lines += [f"{frame + 60} press attack1 6    # the page's exit", f"{frame + 400} end"]
    header = (["The test mode's I/O check: every input of the four players and the four coin slots pressed in",
               "turn, then its exit"] if seats == 4 else
              ["The test mode's I/O check: every input of the two players and the two coin slots pressed in turn, "
               "then its exit"])
    write(folder, "test_io", header, lines)

    for name, count, every in (("music", 48, 240), ("sound", 160, 40)):
        lines = []
        frame = test_page(lines, pages.index(name) + 1, step)
        for press in range(count):
            lines.append(f"{frame + every * press} press attack1 4    # the next {name}")
        lines.append(f"{frame + every * count + 300} end")
        write(folder, f"test_{name}", [f"The test mode's {name} check: the attack button plays the next {name}, "
                                       f"{count} of them,", f"{every} frames each"], lines)


def base():
    CONTROLS.mkdir(parents=True, exist_ok=True)
    common(CONTROLS, TEST_PAGES, MENU_STEP, 4)

    lines = []
    frame = test_page(lines, 7)
    lines += [f"{frame} press down1 6    # with start buttons", f"{frame + MENU_STEP} press attack1 6",
              f"{frame + 3 * MENU_STEP} press down1 6", f"{frame + 4 * MENU_STEP} press attack1 6    # the page's exit",
              f"{frame + 600} end"]
    write(CONTROLS, "test_start", ["The test mode's start button page: games with start buttons chosen, then its exit"],
          lines)

    lines = []
    frame = test_page(lines, 8)
    for _ in range(7):
        for _ in range(3):
            lines.append(f"{frame} press right1 6    # the setting changed")
            frame += MENU_STEP
        lines.append(f"{frame} press down1 6    # the next setting")
        frame += MENU_STEP
    lines += [f"{frame} press attack1 6    # the factory setting", f"{frame + 600} end"]
    write(CONTROLS, "test_options", ["The test mode's coin and game options: each setting changed three times, then "
                                     "the factory", "setting chosen (the EEPROM written)"], lines)

    lines = []
    start(lines, [1])
    lines.append(f"{SKIP_STORY_AT} press attack1 8    # the story skipped")
    lines.append("9000 end")
    write(CONTROLS, "one_player", ["A one-player game: a coin and the start button, the story skipped, then Marge does "
                                   "nothing:", "her lives run out, the continue countdown runs out (about frame 5700), "
                                   "and the attract mode", "comes back"], lines)

    lines = []
    start(lines, [1])
    play(lines, [1], 3600, 7000)
    lines.append("8000 end")
    write(CONTROLS, "story_untouched", ["A one-player game in which no button is pressed through the story before the "
                                        "first", "stage, to its end, then Marge plays a while"], lines)

    lines = []
    start(lines, [1])
    lines.append(f"{SKIP_STORY_AT} press attack1 8    # the story skipped")
    lines += [f"{CONTINUE_AT} press coin1    # during the continue countdown", f"{CONTINUE_AT + 60} press start1"]
    play(lines, [1], CONTINUE_AT + 200, 9000)
    lines.append("11000 end")
    write(CONTROLS, "continue", ["A one-player game that continues: Marge does nothing after the story, her lives run "
                                 "out, and", "a coin and the start button during the continue countdown bring her "
                                 "back"], lines)

    lines = []
    start(lines, [1])
    lines.append(f"{SKIP_STORY_AT} press attack1 8    # the story skipped")
    play(lines, [1], PLAY_FROM, BUY_IN_AT)
    lines += [f"{BUY_IN_AT} press coin1    # while she plays: a life more", f"{BUY_IN_AT + 60} press start1"]
    play(lines, [1], BUY_IN_AT + 200, 9000)
    lines.append("11000 end")
    write(CONTROLS, "buy_in", ["A one-player game in which a coin and the start button, while Marge plays, buy her a "
                               "life"], lines)

    lines = []
    start(lines, [1, 2, 3, 4])
    lines.append(f"{SKIP_STORY_AT} press attack1 8    # the story skipped")
    play(lines, [1, 2, 3, 4], PLAY_FROM, 7000)
    lines.append("9000 end")
    write(CONTROLS, "four_players", ["A four-player game: a coin and the start button in every seat (Marge, Homer, "
                                     "Bart, Lisa),", "all of them walking right and attacking until their lives run "
                                     "out"], lines)

    stages(CONTROLS, [1, 2, 3, 4], STEP_ENDS, lambda lines, step: None, "a four-player game")


def stages(folder, players, ends, choose, players_text, lives_every=LIVES_EVERY, rests=None):
    """a game in each step of STEPS, the step poked in during the first stage; 'choose' adds what picks the
    characters, if anything"""
    last_step = max(STEPS)
    for step, place in STEPS.items():
        lines = []
        start(lines, players)
        chosen = choose(lines, step)
        lines.append(f"{SKIP_STORY_AT} press attack1 8    # the story skipped")
        if step != 2:
            lines += [f"{STEP_POKE_AT} poke {STEP_STAGE + offset:04X} 00" for offset in range(3)]
            lines.append(f"{STEP_POKE_AT} poke {STEP:04X} {step:02X}    # the game goes on at step {step}")
        if step == last_step:
            play(lines, players, PLAY_FROM, ends[step], keep_lives=True, characters=chosen,
                 lives_every=lives_every, rest=(rests or {}).get(step))
            last = ENDING_LAST + ends[step] - STEP_ENDS[step]
        else:
            last = ends[step] + PAST_THE_END
            play(lines, players, PLAY_FROM, last, keep_lives=True, characters=chosen,
                 lives_every=lives_every, rest=(rests or {}).get(step))
        lines.append(f"{last + 100} end")
        name = place.split(",")[0].replace(" ", "")
        if "bonus" in place:
            name = "bonus1" if step == 3 else "bonus2"
        game = players_text + (f" ({' and '.join(name.capitalize() for name in chosen)})" if chosen else "")
        header = [f"Step {step}, {place}: {game}" + ("," if step == 2 else " that goes on there from the first stage:")]
        if step != 2:
            header.append(f"at frame {STEP_POKE_AT} the step poked at {STEP:04X} and its stage at "
                          f"{STEP_STAGE:04X}-{STEP_STAGE + 2:04X} cleared, as a step's end does;")
        ending = ([f"until Mr. Burns falls; then they let go (frame {ends[step]}) and the ending runs: the family, "
                   "the staff roll,", "THANK YOU FOR PLAYING, the game round again where no one plays, its end and "
                   "the attract mode"] if step == last_step else
                  [f"until its boss falls and the next step starts, about frame {ends[step]}"])
        write(folder, name, header + ["the players walking right and attacking, their lives kept up,"] + ending, lines)


def two_players(set_name):
    """a 2 players version's scripts (tests/controls/SET)"""
    folder = CONTROLS / set_name
    folder.mkdir(parents=True, exist_ok=True)
    common(folder, TEST_PAGES_2P, MENU_STEP_2P, 2)

    lines = []
    frame = test_page(lines, TEST_PAGES_2P.index("coin_mechanism") + 1, MENU_STEP_2P)
    for press, why in (("down1", "two independent coin slots"), ("attack1", "chosen"),
                       ("down1", "two slots for common credits"), ("attack1", "chosen"), ("down1", "the exit"),
                       ("attack1", "the page left")):
        lines.append(f"{frame} press {press} 6    # {why}")
        frame += MENU_STEP_2P
    lines.append(f"{frame + 300} end")
    write(folder, "test_coin_mechanism", ["The test mode's coin mechanism: two independent coin slots chosen, then "
                                          "two slots for", "common credits (the factory one), then its exit"], lines)

    lines = []
    frame = test_page(lines, TEST_PAGES_2P.index("options") + 1, MENU_STEP_2P)
    for row in range(OPTION_ROWS_2P + 1):
        if row == OPTION_ROWS_2P:
            lines.append(f"{frame} press attack1 6    # the factory setting")
            frame += MENU_STEP_2P
            break
        for press, why in (("attack1", "the setting's page"), ("up1", "its last choice"), ("attack1", "chosen"),
                           ("down1", "the page's exit"), ("attack1", "back to the list"),
                           ("down1", "the next setting")):
            lines.append(f"{frame} press {press} 6    # {why}")
            frame += MENU_STEP_2P
    lines += [f"{frame} press down1 6    # the exit", f"{frame + MENU_STEP_2P} press attack1 6",
              f"{frame + MENU_STEP_2P + 600} end"]
    write(folder, "test_options", ["The test mode's coin and game options: each setting's page opened and its last "
                                   "choice taken,", "then the factory setting (the EEPROM written) and the exit"],
          lines)

    lines = []
    start(lines, [1])
    lines.append(f"{SKIP_STORY_AT} press attack1 8    # the story skipped")
    lines.append("9000 end")
    write(folder, "one_player", ["A one-player game: a coin and the start button, no character picked (the select's "
                                 "time runs", "out on Marge), the story skipped, then she does nothing: her lives run "
                                 "out, the continue", "countdown runs out and the attract mode comes back"], lines)

    for character in CHARACTERS[1:]:
        lines = []
        start(lines, [1])
        pick(lines, [character])
        lines.append(f"{SKIP_STORY_AT} press attack1 8    # the story skipped")
        play(lines, [1], PLAY_FROM, 7000)
        lines.append("9000 end")
        write(folder, f"one_player_{character}", [f"A one-player game: {character.capitalize()} picked on the select "
                                                  "screen, the story skipped, then", "the player walks right and "
                                                  "attacks until the lives run out"], lines)

    lines = []
    start(lines, [1])
    play(lines, [1], 3600, 7000)
    lines.append("8000 end")
    write(folder, "story_untouched", ["A one-player game in which no button is pressed through the select screen and "
                                      "the story", "before the first stage, to its end, then Marge plays a while"],
          lines)

    lines = []
    start(lines, [1])
    lines.append(f"{SKIP_STORY_AT} press attack1 8    # the story skipped")
    lines += [f"{CONTINUE_AT} press coin1    # during the continue countdown", f"{CONTINUE_AT + 60} press start1"]
    play(lines, [1], CONTINUE_AT + 200, 9000)
    lines.append("11000 end")
    write(folder, "continue", ["A one-player game that continues: Marge does nothing after the story, her lives run "
                               "out, and", "a coin and the start button during the continue countdown bring her back"],
          lines)

    lines = []
    start(lines, [1])
    pick(lines, ["lisa"])
    lines.append(f"{SKIP_STORY_AT} press attack1 8    # the story skipped")
    play(lines, [1], PLAY_FROM, BUY_IN_AT)
    lines += [f"{BUY_IN_AT} press coin1    # while she plays: a life more", f"{BUY_IN_AT + 60} press start1"]
    play(lines, [1], BUY_IN_AT + 200, 9000)
    lines.append("11000 end")
    write(folder, "buy_in", ["A one-player game in which a coin and the start button, while Lisa plays, buy her a "
                             "life"], lines)

    lines = []
    start(lines, [1])
    pick(lines, ["bart"])
    lines.append(f"{SKIP_STORY_AT} press attack1 8    # the story skipped")
    play(lines, [1], PLAY_FROM, BUY_IN_AT)
    lines += [f"{BUY_IN_AT} press coin2    # the second player joins", f"{BUY_IN_AT + 60} press start2"]
    play(lines, [1, 2], BUY_IN_AT + 200, 9000)
    lines.append("11000 end")
    write(folder, "join", ["A one-player game that a second player joins: Bart plays, then a coin and the start "
                           "button in the", "second seat (no character picked: the time runs out), and both play "
                           "until their lives run out"], lines)

    lines = []
    start(lines, [1, 2])
    pick(lines, ["bart", "lisa"])
    lines.append(f"{SKIP_STORY_AT} press attack1 8    # the story skipped")
    play(lines, [1, 2], PLAY_FROM, 7000)
    lines.append("9000 end")
    write(folder, "two_players", ["A two-player game: Bart and Lisa picked, both walking right and attacking until "
                                  "their lives", "run out"], lines)

    def choose(lines, step):
        pick(lines, list(PAIRS_2P[step]))
        return list(PAIRS_2P[step])

    stages(folder, [1, 2], TWO_PLAYER_STEP_ENDS[set_name], choose, "a two-player game",
           TWO_PLAYER_LIVES_EVERY[set_name], TWO_PLAYER_RESTS[set_name])


def main():
    if len(sys.argv) == 2 and sys.argv[1] in TWO_PLAYER_STEP_ENDS:
        two_players(sys.argv[1])
    elif not sys.argv[1:]:
        base()
    else:
        raise SystemExit(__doc__)


if __name__ == "__main__":
    main()
