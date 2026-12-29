"""
Name:        check_scenarios.py
Description: runs the shared core's check_scenarios.py (tools/core) for this game: runs every control script on the reference and on the game, frame by frame, and checks the static analysis
Version:     0.1.0
Created:     05-11-2026
Modified:    29-12-2026
Author:      Sebastian Toyos

The script is the core's (arcade-decomp, which tools/core holds); tools/game_profile.py tells it about this game.
Its usage is the core's, but for --sound: the game's sound is its own engine (docs/native_sound.md), whose samples and
state are not the reference's board's, so --sound goes only with --reference-only (the reference's own sound and the Z80
addresses it runs). The engine is checked by tools/check_native_sound.py, the emulated board by
tools/check_sound_board.py.
"""
import runpy
import sys
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
sys.path[:0] = [str(TOOLS / "core"), str(TOOLS)]
if "--sound" in sys.argv[1:] and "--reference-only" not in sys.argv[1:]:
    raise SystemExit("--sound: the game's sound is its own engine and has no hashes to compare with the reference's; "
                     "tools/check_native_sound.py checks it (--sound goes with --reference-only)")
runpy.run_path(str(TOOLS / "core" / "check_scenarios.py"), run_name="__main__")
