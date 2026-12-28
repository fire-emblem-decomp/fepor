#!/usr/bin/env python3
"""Delete the typedef of a mimic record from a header once nothing names it any more.

usage: mimic_drop.py [-n] NAME [NAME ...]    the typedef is looked for in include/game, a name still used in src/ or in
another header (or in a proto header) is reported and left alone
"""
import re
import subprocess
import sys
from pathlib import Path
from unit_paths import game_headers

sys.path.insert(0, str(Path(__file__).resolve().parent))
from mimic_rewrite import find_definition, mask
from port_offsets import ROOT


def uses(NAME, SKIP):
  R = subprocess.run(["grep", "-rlw", NAME, "src", "include", "port"], cwd=ROOT, capture_output=True, text=True)
  return [F for F in R.stdout.split() if F != SKIP]


def main():
  DRY = "-n" in sys.argv
  for NAME in [A for A in sys.argv[1:] if A != "-n"]:
    HEADERS = [H for H in [ROOT / P for P in game_headers(ROOT=ROOT)] if re.search(r"\b" + re.escape(NAME) + r"\b", H.read_text(errors="replace"))]
    DEFS = []
    for H in HEADERS:
      T = H.read_text()
      D = find_definition(T, mask(T), NAME)
      if D:
        DEFS.append((H, T, D))
    if len(DEFS) != 1:
      print(f"{NAME}: {len(DEFS)} definitions in headers, skipped")
      continue
    H, T, D = DEFS[0]
    REL = H.relative_to(ROOT).as_posix()
    # the definition's own text may name NAME (a self pointer), everything else is a use
    BODY = T[:D[0]] + T[D[1]:]
    OTHER = uses(NAME, REL)
    if re.search(r"\b" + re.escape(NAME) + r"\b", BODY) or OTHER:
      print(f"{NAME}: still used in {REL if re.search(chr(92) + 'b' + re.escape(NAME) + chr(92) + 'b', BODY) else ''} {' '.join(OTHER[:4])}")
      continue
    A, B = D[0], D[1]
    while A > 0 and T[A - 1] in " \t":
      A -= 1
    if T[B:B + 1] == "\n":
      B += 1
    NEW = T[:A] + T[B:]
    NEW = re.sub(r"\n\n\n+", "\n\n", NEW)
    print(f"{NAME}: dropped from {REL}")
    if not DRY:
      H.write_text(NEW)


main()
