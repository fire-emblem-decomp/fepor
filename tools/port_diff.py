#!/usr/bin/env python3
"""Compare event-ordered state dumps from the original and the host port."""

import argparse
from collections import Counter
from dataclasses import asdict, dataclass
import json
from pathlib import Path
import sys


@dataclass(frozen=True)
class Difference:
  checkpoint: str
  field: str
  dolphin: str | None
  port: str | None
  cause: str | None = None


def add_battle_strikes(FIELDS):
  if "battle.event_count" not in FIELDS:
    return
  COUNT = int(FIELDS["battle.event_count"])
  if not 0 <= COUNT < 256:
    raise ValueError(f"invalid battle event count {COUNT}")
  EVENTS = [tuple(map(int, FIELDS[f"battle.event.{i}"].split(","))) for i in range(COUNT)]
  HP = [int(FIELDS[f"battle.side.{i}.hp"]) for i in range(2)]
  FAULT = int(FIELDS.pop("battle.fault_damage_delta", "0"))
  INDEX = 0
  STRIKE = 0
  while INDEX < COUNT:
    OPCODE, LENGTH = EVENTS[INDEX]
    INDEX += 1
    if OPCODE not in (0x55, 0x56, 0x57):
      continue
    if not 0 <= LENGTH <= COUNT - INDEX:
      raise ValueError(f"invalid battle event group length {LENGTH}")
    GROUP = EVENTS[INDEX:INDEX + LENGTH]
    INDEX += LENGTH
    if OPCODE == 0x55:
      for CODE, VALUE in GROUP:
        if CODE in (4, 0x10):
          HP[int(CODE == 0x10)] = VALUE
    if OPCODE != 0x57:
      continue
    CHANGES = [(int(CODE == 0x15), VALUE) for CODE, VALUE in GROUP if CODE in (9, 0x15)]
    RESULTS = [CODE for CODE, _ in GROUP if CODE in (0x50, 0x51, 0x52)]
    if not CHANGES or not RESULTS:
      continue
    if len(RESULTS) != 1:
      raise ValueError(f"battle strike {STRIKE + 1} has {len(RESULTS)} results")
    for SIDE, CHANGE in CHANGES:
      HP[SIDE] += CHANGE
    SIDE, CHANGE = CHANGES[-1]
    STRIKE += 1
    KEY = f"battle.strike.{STRIKE:03}."
    FIELDS[KEY + "target"] = str(SIDE)
    FIELDS[KEY + "hit"] = str(int(RESULTS[0] != 0x52))
    FIELDS[KEY + "crit"] = str(int(RESULTS[0] == 0x51))
    FIELDS[KEY + "damage"] = str(max(-CHANGE, 0) + (FAULT if STRIKE == 1 else 0))
    FIELDS[KEY + "hp.0"] = str(HP[0])
    FIELDS[KEY + "hp.1"] = str(HP[1])
  FIELDS["battle.strike.count"] = str(STRIKE)
  if FAULT and STRIKE == 0:
    raise ValueError("battle damage fault did not reach a strike")


def read_dump(PATH):
  CHECKPOINTS = {}
  CURRENT = None
  COUNTS = Counter()
  for i, LINE in enumerate(PATH.read_text(encoding="utf-8").splitlines(), 1):
    ROW = LINE.split("\t")
    if len(ROW) == 2 and ROW[0] == "checkpoint" and ROW[1]:
      BASE = ROW[1]
      COUNTS[BASE] += 1
      CURRENT = BASE if COUNTS[BASE] == 1 else f"{BASE}#{COUNTS[BASE]}"
      if CURRENT in CHECKPOINTS:
        raise ValueError(f"{PATH}:{i} has duplicate checkpoint {CURRENT}")
      CHECKPOINTS[CURRENT] = {}
    elif len(ROW) == 3 and ROW[0] == "value" and ROW[1] and CURRENT is not None:
      _, KEY, VALUE = ROW
      if KEY in CHECKPOINTS[CURRENT]:
        raise ValueError(f"{PATH}:{i} repeats {CURRENT} field {KEY}")
      CHECKPOINTS[CURRENT][KEY] = VALUE
    else:
      raise ValueError(f"{PATH}:{i} has an invalid dump row")
  if not CHECKPOINTS or any(not FIELDS for FIELDS in CHECKPOINTS.values()):
    raise ValueError(f"{PATH} has an empty dump or checkpoint")
  for NAME, FIELDS in CHECKPOINTS.items():
    try:
      add_battle_strikes(FIELDS)
    except (KeyError, ValueError) as ERROR:
      raise ValueError(f"{PATH} {NAME} has invalid battle state: {ERROR}") from ERROR
  return CHECKPOINTS


def read_waivers(PATH):
  WAIVERS = {}
  if PATH is None:
    return WAIVERS
  for i, LINE in enumerate(PATH.read_text(encoding="utf-8").splitlines(), 1):
    if not LINE or LINE.startswith("#"):
      continue
    ROW = LINE.split("\t")
    if len(ROW) != 5 or not (ROW[0] and ROW[1] and ROW[4]):
      raise ValueError(f"{PATH}:{i} needs checkpoint, field, both values and cause")
    CHECKPOINT, FIELD, DOLPHIN, PORT, CAUSE = ROW
    KEY = (CHECKPOINT, FIELD, None if DOLPHIN == "<missing>" else DOLPHIN,
      None if PORT == "<missing>" else PORT)
    if KEY in WAIVERS:
      raise ValueError(f"{PATH}:{i} repeats a waiver for {CHECKPOINT} {FIELD}")
    WAIVERS[KEY] = CAUSE
  return WAIVERS


def compare(DOLPHIN, PORT, WAIVERS):
  DIFFERENCES = []
  for i, (LEFT, RIGHT) in enumerate(zip(DOLPHIN, PORT)):
    if LEFT != RIGHT:
      DIFFERENCES.append(Difference(f"#{i + 1}", "checkpoint", LEFT, RIGHT))
      return DIFFERENCES
    DOLPHIN_FIELDS = DOLPHIN[LEFT]
    PORT_FIELDS = PORT[RIGHT]
    for KEY in sorted(DOLPHIN_FIELDS.keys() | PORT_FIELDS.keys()):
      BEFORE = DOLPHIN_FIELDS.get(KEY)
      AFTER = PORT_FIELDS.get(KEY)
      if BEFORE != AFTER:
        CAUSE = WAIVERS.get((LEFT, KEY, BEFORE, AFTER))
        if KEY.startswith("rng.") and i == 0:
          CAUSE = None
        DIFFERENCES.append(Difference(LEFT, KEY, BEFORE, AFTER, CAUSE))
  LEFT_ONLY = list(DOLPHIN)[len(PORT):]
  RIGHT_ONLY = list(PORT)[len(DOLPHIN):]
  if LEFT_ONLY or RIGHT_ONLY:
    DIFFERENCES.append(Difference(
      f"#{min(len(DOLPHIN), len(PORT)) + 1}", "checkpoint",
      LEFT_ONLY[0] if LEFT_ONLY else None, RIGHT_ONLY[0] if RIGHT_ONLY else None,
    ))
  return DIFFERENCES


def main():
  PARSER = argparse.ArgumentParser(description=__doc__)
  PARSER.add_argument("dolphin", type=Path)
  PARSER.add_argument("port", type=Path)
  PARSER.add_argument("--known", type=Path)
  PARSER.add_argument("--expect", action="append", default=[])
  PARSER.add_argument("--report", type=Path)
  PARSER.add_argument("--require-rng", action="store_true")
  ARGS = PARSER.parse_args()
  try:
    DOLPHIN = read_dump(ARGS.dolphin)
    PORT = read_dump(ARGS.port)
    if ARGS.require_rng:
      for PATH, DUMP in ((ARGS.dolphin, DOLPHIN), (ARGS.port, PORT)):
        FIELDS = next(iter(DUMP.values()))
        if not {"rng.0", "rng.1", "rng.2", "rng.aux"} <= FIELDS.keys():
          raise ValueError(f"{PATH} lacks complete RNG state at the first checkpoint")
    WAIVERS = read_waivers(ARGS.known)
    DIFFERENCES = compare(DOLPHIN, PORT, WAIVERS)
    MISSING = [NAME for NAME in ARGS.expect if NAME not in DOLPHIN or NAME not in PORT]
    FIRST = next((ROW for ROW in DIFFERENCES if ROW.cause is None), None)
    if ARGS.report:
      ARGS.report.write_text(json.dumps({
        "dolphin": list(DOLPHIN),
        "port": list(PORT),
        "differences": [asdict(ROW) for ROW in DIFFERENCES],
        "missing": MISSING,
      }, indent=2) + "\n", encoding="utf-8")
  except (OSError, UnicodeError, ValueError) as ERROR:
    print(ERROR, file=sys.stderr)
    return 2
  print(f"Dolphin reached {', '.join(DOLPHIN)}")
  print(f"Port reached {', '.join(PORT)}")
  if DIFFERENCES:
    EARLIEST = DIFFERENCES[0]
    print(f"{EARLIEST.checkpoint} {EARLIEST.field} differs: Dolphin={EARLIEST.dolphin!r}, port={EARLIEST.port!r}")
    if FIRST and FIRST != EARLIEST:
      print(f"First unexpected difference is {FIRST.checkpoint} {FIRST.field}: Dolphin={FIRST.dolphin!r}, port={FIRST.port!r}")
  if MISSING:
    print(f"Missing required checkpoints: {', '.join(MISSING)}")
  if FIRST or MISSING:
    return 1
  if DIFFERENCES:
    print(f"{len(DOLPHIN)} checkpoints compared with {len(DIFFERENCES)} known differences")
  else:
    print(f"identical up to checkpoint {len(DOLPHIN)} ({next(reversed(DOLPHIN))})")
  return 0


if __name__ == "__main__":
  sys.exit(main())
