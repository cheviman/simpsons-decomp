# license:BSD-3-Clause
# copyright-holders:Sebastian Toyos
"""
Name:        plain_rules/bytes.py
Description: what only the game can tell decompiler/bytes.py
Version:     0.1.0
Created:     30-12-2026
Modified:    30-12-2026
Author:      Sebastian Toyos
"""
from pathlib import Path

INCLUDE = Path(__file__).resolve().parents[2] / "runtime/include/game"
HEADERS = [INCLUDE / "screen.h", INCLUDE / "memory.h", INCLUDE / "support.h"]
