"""
Name:        merge_versions.py
Description: runs the shared core's merge_versions.py (tools/core) for this game: src/, the C of the versions in one
Version:     0.1.0
Created:     27-11-2026
Modified:    28-11-2026
Author:      Sebastian Toyos

The script is the core's (arcade-decomp, which tools/core holds); tools/game_profile.py tells it about this game: the
versions' trees (each decompiled on its own: tools/decompile.py and decompile_sound.py, with --set for another
version), their suffixes and the expression that picks one (MERGE_VERSIONS, MERGE_SELECTOR, MERGE_UNIONS). Its usage is the
core's: with no arguments it writes src/.
"""
import runpy
import sys
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
sys.path[:0] = [str(TOOLS / "core"), str(TOOLS)]
runpy.run_module("merge_versions", run_name="__main__")
