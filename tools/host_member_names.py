#!/usr/bin/env python3
# finishes a member rename on the host side: a method of a host class names its own members without an object, so a renamer that
# follows "no such member" misses them. compiles the host survey and renames what gcc no longer finds, until nothing is left
# usage: host_member_names.py MEMBERS.tsv   (columns address, current, proposed. a name with two proposals is left to the reader)
import csv
import json
import re
import subprocess
import sys

UNKNOWN = re.compile(r"‘(\w+)’ was not declared in this scope")
MISSING = re.compile(r"‘(?:const )?(?:struct |class )?(\w+)’ (?:\{aka [^}]*\} )?has no member named ‘(\w+)’")


def main():
  if len(sys.argv) != 2:
    sys.exit("usage: host_member_names.py MEMBERS.tsv")
  NAMES = {}
  OWN = {}
  for ROW in csv.DictReader(open(sys.argv[1], newline=""), delimiter="\t"):
    NAMES.setdefault(ROW["current"], set()).add(ROW["proposed"])
    OWN[ROW["address"], ROW["current"]] = ROW["proposed"]
  for ROUND in range(1, 40):
    # the 32 bit build has layout checks of its own
    UNITS = []
    for ARGS, OUT in ((["--bits", "64"], "m64"), ([], "m32"), (["--cxx"], "m32_cxx")):
      subprocess.run([sys.executable, "tools/host_survey.py", *ARGS], stdout=subprocess.DEVNULL, check=False)
      UNITS += json.load(open(f"build/host_survey/{OUT}.json"))
    FOUND = {}
    LEFT = set()
    for UNIT in UNITS:
      for D in UNIT["diags"]:
        M = UNKNOWN.search(D["msg"]) if D["sev"] == "error" else None
        N = MISSING.search(D["msg"]) if D["sev"] == "error" else None
        if M and len(NAMES.get(M[1], ())) == 1:
          FOUND.setdefault(D["file"], set()).add((D["line"], r"(?<![.>\w])" + M[1], next(iter(NAMES[M[1]]))))
        elif N and N.groups() in OWN:
          FOUND.setdefault(D["file"], set()).add((D["line"], r"(?:(?<=[.>])|(?<=" + N[1] + ", ))" + N[2], OWN[N.groups()]))
        elif D["sev"] == "error":
          LEFT.add(f"{D['file']}:{D['line']}: {D['msg']}")
    if not FOUND:
      print("\n".join(sorted(LEFT)) or f"clean after {ROUND} compiles")
      sys.exit(1 if LEFT else 0)
    for PATH, PLACES in FOUND.items():
      LINES = open(PATH, encoding="latin1", newline="").read().split("\n")
      for LINE, WORD, NEW in PLACES:
        LINES[LINE - 1] = re.sub(WORD + r"\b", NEW, LINES[LINE - 1])
      open(PATH, "w", encoding="latin1", newline="").write("\n".join(LINES))
    print(f"round {ROUND}: {sum(map(len, FOUND.values()))} places in {len(FOUND)} files")
  sys.exit("no end after 40 rounds")


main()
