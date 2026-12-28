"""Resolve game symbols without deriving a link name from a source filename."""

from bisect import bisect_right
from collections import defaultdict
from functools import lru_cache
from pathlib import Path
import re

from libsync.elfdol import read_splits, read_symbols

CONFIG = Path("config/GFEP01")
IDENTIFIER = r"[A-Za-z_]\w*"
CODE = {".text", ".init"}


@lru_cache(maxsize=1)
def symbol_rows():
  return [
    (NAME, SECTION, int(ADDRESS, 16), ATTRS)
    for _, MATCH in read_symbols(CONFIG / "symbols.txt") if MATCH
    for NAME, SECTION, ADDRESS, ATTRS in (MATCH.groups(),)
  ]


def game_functions():
  if not (CONFIG / "symbols.txt").is_file():
    return {}
  OWNERS = sorted(
    (START, END, UNIT)
    for UNIT, RANGES in read_splits(CONFIG / "splits.txt").items()
    if UNIT.startswith("game/")
    for SECTION, (START, END) in RANGES.items() if SECTION in CODE
  )
  NAMES = defaultdict(set)
  for NAME, SECTION, ADDRESS, ATTRS in symbol_rows():
    if SECTION in CODE and "type:function" in ATTRS and re.fullmatch(IDENTIFIER, NAME):
      NAMES[NAME].add(ADDRESS)
  STARTS = [START for START, _, _ in OWNERS]
  FOUND = {}
  for NAME, ADDRESSES in NAMES.items():
    if len(ADDRESSES) != 1:
      continue
    ADDRESS, = ADDRESSES
    INDEX = bisect_right(STARTS, ADDRESS) - 1
    if INDEX >= 0 and ADDRESS < OWNERS[INDEX][1]:
      FOUND[NAME] = ADDRESS, OWNERS[INDEX][2]
  return FOUND


def name_at(ADDRESS, SECTION=None):
  NAMES = {NAME for NAME, SEC, ADDR, _ in symbol_rows()
           if ADDR == ADDRESS and (SECTION is None or SEC == SECTION)}
  if len(NAMES) != 1:
    raise ValueError(f"{ADDRESS:#010x} has {len(NAMES)} symbol names: {sorted(NAMES)}")
  return NAMES.pop()


def rename_identifier(NAME, NAMES):
  if NAME in NAMES:
    return NAMES[NAME]
  for PREFIX in ("", "thunk_", "host_", "port_", "wrap_"):
    if not NAME.startswith(PREFIX):
      continue
    SYMBOL = NAME[len(PREFIX):]
    if SYMBOL in NAMES:
      return PREFIX + NAMES[SYMBOL]
    for MATCH in re.finditer(r"__(?=\w)", SYMBOL):
      BASE = SYMBOL[:MATCH.start()]
      if BASE in NAMES:
        return PREFIX + NAMES[BASE] + SYMBOL[MATCH.start():]
  return NAME
