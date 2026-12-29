"""
Name:        check_wide_sums.py
Description: runs the shared core's check_wide_sums.py (tools/core) for this game: checks, from random states, that the sums decompiler/wide_sums.py makes one do what the original's parts do
Version:     0.1.0
Created:     29-12-2026
Modified:    29-12-2026
Author:      Sebastian Toyos

The script is the core's (arcade-decomp, which tools/core holds); tools/game_profile.py tells it about this game.
Its usage is the core's: python tools/check_wide_sums.py [--runs N] [--part N/M].
"""
import runpy
import sys
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
sys.path[:0] = [str(TOOLS / "core"), str(TOOLS)]
runpy.run_path(str(TOOLS / "core" / "check_wide_sums.py"), run_name="__main__")
