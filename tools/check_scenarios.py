"""
Name:        check_scenarios.py
Description: runs the shared core's check_scenarios.py (tools/core) for this game: runs every control script on the reference and on the game, frame by frame, and checks the static analysis
Version:     0.1.0
Created:     05-11-2026
Modified:    30-12-2026
Author:      Sebastian Toyos

The script is the core's (arcade-decomp, which tools/core holds); tools/game_profile.py tells it about this game.
Its usage is the core's, but for --sound: the game's sound program plays on its own sound layer (docs/native_sound.md), whose samples and
state are not the reference's board's, so --sound goes only with --reference-only (the reference's own sound and the Z80
addresses it runs). It is checked by tools/check_native_sound.py, the emulated board by
tools/check_sound_board.py.

The state hashes (game/state.h, docs/native_video.md) changed on 30-12-2026: they are of the memory by the game's places,
the settings and the screen in the game's terms, no longer of the board's registers. The runs go to
build/scenarios_game_state/ (tools/game_profile.py: SCENARIOS_RESULTS); what build/scenarios/ keeps of earlier runs
compares with nothing now and is left as it is. The first run has no reference yet: run it without --native-only, which
makes them. The hashes of the pictures (--video) are what they were.
"""
import runpy
import sys
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
sys.path[:0] = [str(TOOLS / "core"), str(TOOLS)]
if "--sound" in sys.argv[1:] and "--reference-only" not in sys.argv[1:]:
    raise SystemExit("--sound: the game's sound is its own synthesizer's and sampler's and has no hashes to compare with the reference's; "
                     "tools/check_native_sound.py checks it (--sound goes with --reference-only)")
runpy.run_path(str(TOOLS / "core" / "check_scenarios.py"), run_name="__main__")
