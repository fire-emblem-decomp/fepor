#!/usr/bin/env python3
"""Finds raw copies of save fields wider than a byte (sc1).

A memory card holds the bytes the original game writes, big-endian. The port copies a few things as raw host memory unless
the save code converts them, so a new raw copy shows up on the next card the original wrote. This scan lists the places
that move bytes or words of a card without a conversion:

  raw-block   a call of the raw stream block functions (StreamPutBytes, StreamGetBytes, StreamPutText, StreamFill) in a game source.
              A field wider than a byte goes through save_put_u32s and the other calls of include/game/save/save_wire.h, a byte
              array or string is allowed here with its reason
  card-word   a line that tests or stores a card or system magic or version without PORT_RD32 or PORT_WR32, which means a
              private record reads the block header as host words
  card-time   a read or write of the header tick count as one host value instead of SAVE_TIME_RD and SAVE_TIME_WR

usage: save_scan.py [--check] [--list] [--files FILE ...]
--check exits 1 for a finding that has no row in tools/save_allow.tsv and for a row that matches nothing
"""
import argparse
import re
import sys
from pathlib import Path
from unit_paths import game_headers, game_sources

ROOT = Path(__file__).resolve().parent.parent
ALLOW = ROOT / "tools" / "save_allow.tsv"
RAW_CALLS = ("StreamPutBytes", "StreamGetBytes", "StreamPutText", "StreamFill")
CARD_CONSTANTS = re.compile(r"0x46453858|0x20050801|0x53595346|0x20050201|0x12345678|0x20041216|\b(?:SAVE|SYSTEM)_(?:MAGIC|FORMAT)\b|\bSAVE_SUM_SKIP\b")
CARD_OK = re.compile(r"PORT_RD32|PORT_WR32|PORT_RD16|PORT_WR16|PORT_WIRE_")
TIME_RAW = re.compile(r"\b(?:[Pp]58|TIME)\s*\.\s*v\b")
KEYWORDS = {"if", "for", "while", "switch", "catch", "return", "sizeof"}
# files that define the conversion itself
EXEMPT = {"include/game/save/save_wire.h", "include/game/port_wire.h", "include/game/save/save_slot.h"}


def strip(TEXT):
  # blank out comments and string and character literals, keeping the length and the newlines
  OUT = []
  I = 0
  N = len(TEXT)
  while I < N:
    C = TEXT[I]
    if TEXT.startswith("//", I):
      J = TEXT.find("\n", I)
      J = N if J < 0 else J
      OUT.append(" " * (J - I))
      I = J
    elif TEXT.startswith("/*", I):
      J = TEXT.find("*/", I + 2)
      J = N if J < 0 else J + 2
      OUT.append(re.sub(r"[^\n]", " ", TEXT[I:J]))
      I = J
    elif C in "\"'":
      J = I + 1
      while J < N and TEXT[J] != C:
        J += 2 if TEXT[J] == "\\" else 1
      J = min(J + 1, N)
      OUT.append(C + " " * (J - I - 2) + C if J - I >= 2 else C)
      I = J
    else:
      OUT.append(C)
      I += 1
  return "".join(OUT)


def functions(CLEAN):
  # the enclosing function name at every offset, from the brace that follows a parameter list
  STACK = []
  NAMES = [None] * len(CLEAN)
  CURRENT = None
  for I, C in enumerate(CLEAN):
    if C == "{":
      HEAD = CLEAN[:I].rstrip()
      NAME = None
      if HEAD.endswith(")"):
        DEPTH = 0
        J = len(HEAD) - 1
        while J >= 0:
          if HEAD[J] == ")":
            DEPTH += 1
          elif HEAD[J] == "(":
            DEPTH -= 1
            if DEPTH == 0:
              break
          J -= 1
        M = re.search(r"([A-Za-z_]\w*)\s*$", HEAD[:J])
        if M and M.group(1) not in KEYWORDS:
          NAME = M.group(1)
      STACK.append(CURRENT)
      if NAME is not None and CURRENT is None:
        CURRENT = NAME
    elif C == "}":
      if STACK:
        CURRENT = STACK.pop()
    NAMES[I] = CURRENT
  return NAMES


def calls(CLEAN, NAME):
  for M in re.finditer(r"\b" + NAME + r"\s*\(", CLEAN):
    DEPTH = 1
    J = M.end()
    ARGS = []
    START = J
    while J < len(CLEAN) and DEPTH:
      C = CLEAN[J]
      if C in "([{":
        DEPTH += 1
      elif C in ")]}":
        DEPTH -= 1
        if DEPTH == 0:
          ARGS.append(CLEAN[START:J])
      elif C == "," and DEPTH == 1:
        ARGS.append(CLEAN[START:J])
        START = J + 1
      J += 1
    yield M.start(), [re.sub(r"\s+", " ", A).strip() for A in ARGS]


def sources():
  FILES = [ROOT / P for P in game_sources(".c", ".cpp", ROOT=ROOT)]
  FILES += [ROOT / P for P in game_headers(ROOT=ROOT)]
  FILES += sorted((ROOT / "port" / "src").rglob("*.c")) + sorted((ROOT / "port" / "src").rglob("*.cpp"))
  return FILES


def scan(PATH):
  REL = str(PATH.resolve().relative_to(ROOT)) if PATH.resolve().is_relative_to(ROOT) else str(PATH)
  if REL in EXEMPT:
    return []
  RAW = PATH.read_text(errors="replace")
  CLEAN = strip(RAW)
  FINDINGS = []
  NAMES = None
  for CALL in RAW_CALLS:
    for OFFSET, ARGS in calls(CLEAN, CALL):
      if re.search(r"^\s*(?:void|s32|u8|u32)\b[^;{]*\b" + CALL + r"\s*\(", CLEAN[CLEAN.rfind("\n", 0, OFFSET) + 1:OFFSET + len(CALL) + 1]):
        continue
      if NAMES is None:
        NAMES = functions(CLEAN)
      FINDINGS.append(("raw-block", REL, NAMES[OFFSET] or "-", CALL + "(" + ", ".join(ARGS[1:]) + ")"))
  LINES = CLEAN.splitlines()
  for N, LINE in enumerate(LINES, 1):
    if CARD_CONSTANTS.search(LINE) and not CARD_OK.search(LINE) and not LINE.lstrip().startswith("#"):
      if NAMES is None:
        NAMES = functions(CLEAN)
      OFFSET = sum(len(L) + 1 for L in LINES[:N - 1])
      FINDINGS.append(("card-word", REL, NAMES[OFFSET] or "-", re.sub(r"\s+", " ", LINE).strip()))
    if TIME_RAW.search(LINE):
      if NAMES is None:
        NAMES = functions(CLEAN)
      OFFSET = sum(len(L) + 1 for L in LINES[:N - 1])
      FINDINGS.append(("card-time", REL, NAMES[OFFSET] or "-", re.sub(r"\s+", " ", LINE).strip()))
  return FINDINGS


def allowed():
  # rule, file, text, reason
  ROWS = []
  if ALLOW.exists():
    for LINE in ALLOW.read_text().splitlines():
      if LINE.strip() and not LINE.startswith("#"):
        FIELDS = LINE.split("\t")
        ROWS.append((FIELDS + [""] * 4)[:4])
  return [tuple(R) for R in ROWS]


def main():
  PARSER = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
  PARSER.add_argument("--check", action="store_true")
  PARSER.add_argument("--list", action="store_true")
  PARSER.add_argument("--files", nargs="+", type=Path)
  ARGS = PARSER.parse_args()
  FILES = ARGS.files or sources()
  FINDINGS = []
  for PATH in FILES:
    FINDINGS.extend(scan(PATH))
  if ARGS.list:
    for F in FINDINGS:
      print("\t".join(F))
    return 0
  ROWS = allowed()
  KEYS = {R[:3] for R in ROWS}
  SEEN = {(F[0], F[1], F[3]) for F in FINDINGS}
  NEW = [F for F in FINDINGS if (F[0], F[1], F[3]) not in KEYS]
  STALE = [] if ARGS.files else [R for R in ROWS if R[:3] not in SEEN]
  for F in NEW:
    print("finding   %-9s %s %s: %s" % F)
  for R in STALE:
    print("stale row %-9s %s: %s" % R[:3])
  print("save scan: %d findings, %d allowed, %d new, %d stale rows" % (len(FINDINGS), len(FINDINGS) - len(NEW), len(NEW), len(STALE)))
  if ARGS.check and (NEW or STALE):
    if NEW:
      print("a field wider than a byte goes through the calls of include/game/save/save_wire.h and PORT_RD32, PORT_WR32 or "
            "SAVE_TIME_RD, SAVE_TIME_WR. Byte arrays and runtime records need a row in tools/save_allow.tsv with the reason")
    return 1
  return 0


if __name__ == "__main__":
  sys.exit(main())
