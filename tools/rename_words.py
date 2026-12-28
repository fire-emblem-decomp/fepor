#!/usr/bin/env python3
# gives test programs and fixtures outside the source tree the names of a map (current and proposed name per line), as whole words
# a word before .c, .h, .o and the like is a file and stays, and shell scripts, which name units by address, are left alone.
# a name behind the \b of a pattern in a python script counts as a word, too
# usage: rename_words.py MAP.tsv PATH...   folders are walked, output folders and binary files are left alone
import re
import sys
from pathlib import Path

SUFFIXES = {".c", ".cc", ".cpp", ".h", ".hpp", ".inc", ".py", ".tsv", ".txt", ".expect", ".route"}


def main():
  if len(sys.argv) < 3:
    sys.exit("usage: rename_words.py MAP.tsv PATH...")
  NAMES = dict(L.split("\t")[:2] for L in Path(sys.argv[1]).read_text().splitlines()[1:] if "\t" in L)
  WORD = re.compile(r"(?:\b|(?<=\\b))(" + "|".join(sorted(NAMES, key=len, reverse=True)) + r")\b(?!\.(?:c|cpp|h|hpp|inc|o|s)\b)")
  for ROOT in map(Path, sys.argv[2:]):
    for PATH in [ROOT] if ROOT.is_file() else sorted(ROOT.rglob("*")):
      if PATH.suffix not in SUFFIXES or not PATH.is_file() or any(P == "out" or P.startswith("out.") for P in PATH.parts):
        continue
      TEXT = PATH.read_bytes().decode("latin1")
      NEW, COUNT = WORD.subn(lambda M: NAMES[M[1]], TEXT)
      if COUNT:
        PATH.write_bytes(NEW.encode("latin1"))
        print(f"{PATH}: {COUNT}")


main()
