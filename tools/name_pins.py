"""Re-pin weak-suffix objects after proving that only approved names changed."""

import json
from pathlib import Path
import shlex
import subprocess

from libsync.elfdol import Elf
from mwcc_aliases import read_object
from weak_suffix import PROFILES, digest, filter_object, transform


def compile_raw(UNIT, OUTPUT, FLAGS=()):
  OBJ = f"build/GFEP01/src/{UNIT.removesuffix('.c')}.o"
  LINES = subprocess.check_output(["ninja", "-t", "commands", OBJ], text=True).splitlines()
  CMD = shlex.split(LINES[-1].split(" && ", 1)[0])
  OUTPUT.mkdir(parents=True, exist_ok=True)
  CMD[CMD.index("-o") + 1] = str(OUTPUT.resolve())
  subprocess.run(CMD + list(FLAGS), check=True, capture_output=True, text=True)
  return OUTPUT / Path(OBJ).name


def check_objects(BEFORE, AFTER, NAMES):
  A, AH, ASYMS, _, _ = read_object(BEFORE)
  B, BH, BSYMS, _, _ = read_object(AFTER)
  if len(AH) != len(BH) or A.rels != B.rels:
    raise ValueError(f"{AFTER}: section or relocation table changed")
  for i, (LEFT, RIGHT) in enumerate(zip(AH, BH)):
    SEC = A.secs[i]["name"]
    if SEC != B.secs[i]["name"] or LEFT[:4] != RIGHT[:4] or LEFT[6:] != RIGHT[6:]:
      raise ValueError(f"{AFTER}: {SEC} section metadata changed")
    if SEC not in {".symtab", ".strtab"} and A.sec_bytes(i) != B.sec_bytes(i):
      raise ValueError(f"{AFTER}: {SEC} section bytes changed")
  OLD_META = A.sec_bytes(ASYMS)
  NEW_META = B.sec_bytes(BSYMS)
  if len(OLD_META) != len(NEW_META) or any(
      OLD_META[i + 4:i + 16] != NEW_META[i + 4:i + 16] for i in range(0, len(OLD_META), 16)):
    raise ValueError(f"{AFTER}: symbol entry metadata changed")
  EXPECTED = [dict(S, name=NAMES.get(S["name"], S["name"])) for S in A.syms]
  if EXPECTED != B.syms:
    raise ValueError(f"{AFTER}: symbol table has changes outside the approved names")


def rebase(MANIFEST, BEFORE, AFTER, NAMES, DIRECTORY):
  OLD = json.loads(MANIFEST)
  OLD_PRIMARY = OLD["weak_suffix"]["primary"]
  BASELINE = DIRECTORY / "baseline.o"
  transform(BEFORE, BASELINE, OLD)
  check_objects(BEFORE, AFTER, NAMES)
  NEW_PRIMARY = NAMES.get(OLD_PRIMARY, OLD_PRIMARY)
  # the profile in weak_suffix.py gets the new names with this rename, so the loaded one follows for the new object
  KEPT = dict(PROFILES)
  PROFILES[NEW_PRIMARY] = (KEPT[OLD_PRIMARY][0], [NAMES.get(N, N) for N in KEPT[OLD_PRIMARY][1]], *KEPT[OLD_PRIMARY][2:])
  try:
    DATA = filter_object(AFTER, NEW_PRIMARY)
    UPDATED = {"weak_suffix": {
      "primary": NEW_PRIMARY,
      "raw_sha256": digest(AFTER.read_bytes(), NEW_PRIMARY, 8),
      "output_sha256": digest(DATA, NEW_PRIMARY),
    }}
    FILTERED = DIRECTORY / "filtered.o"
    transform(AFTER, FILTERED, UPDATED)
    check_objects(BASELINE, FILTERED, NAMES)
  finally:
    PROFILES.clear()
    PROFILES.update(KEPT)
  return json.dumps(UPDATED, indent=2) + "\n"


def affected_profiles(FILES, NAMES):
  if not NAMES:
    return {}
  CONFIG = Path("config/GFEP01/game.json")
  AFFECTED = {}
  for ENTRY in json.loads(FILES[CONFIG]):
    MANIFEST = Path(ENTRY.get("symbol_aliases") or ".")
    if MANIFEST not in FILES:
      continue
    ALIASES = json.loads(FILES[MANIFEST])
    # a manifest of several import steps is a list and never holds a weak suffix profile
    PROFILE = ALIASES.get("weak_suffix") if isinstance(ALIASES, dict) else None
    if not PROFILE:
      continue
    UNIT = ENTRY["name"]
    OBJ = Path("build/GFEP01/src") / (UNIT.removesuffix(".c") + ".o")
    if not OBJ.is_file():
      raise ValueError(f"build {OBJ} before checking pinned object names")
    # the filtered object doesn't hold the removed names any more
    if any(N in NAMES for N in [S["name"] for S in Elf(OBJ).syms] + PROFILES[PROFILE["primary"]][1]):
      AFFECTED[MANIFEST] = UNIT
  return AFFECTED
