#!/usr/bin/env python3
# GXBegin batch audit. the original code never calls GXEnd, Aurora's GXBegin stops on a second begin without one when its
# check is compiled in (it is compiled out under NDEBUG, the port builds RelWithDebInfo). every batch writes GX_BATCH_END()
# (game/gx_batch.h, empty under mwcc) after its last vertex. this tool preprocesses each src/game unit for the host with the
# aurora headers and walks the tokens of every top-level scope: GXBegin and GXEnd calls must alternate, begin first and end last
#   --check   fail on a begin without an end before the next begin or the end of the scope, and on an end without a begin
#   --list    print every batch (file, line of the begin and of the end)
import os, re, sys, glob, argparse
from concurrent.futures import ThreadPoolExecutor

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import bitfield_scan as BF
from unit_paths import game_sources

ROOT = BF.ROOT


def scan_unit(SRC):
  TEXT, RC = BF.preprocess(SRC, True)
  if RC != 0:
    return SRC, None, RC
  DEPTH = 0
  EVENTS = []
  BATCHES = []
  PROBLEMS = []
  PREV = ''
  TOKENS = list(BF.tokens(TEXT))
  for I, (T, F, L) in enumerate(TOKENS):
    NEXT = TOKENS[I + 1][0] if I + 1 < len(TOKENS) else ''
    if T == '{':
      DEPTH += 1
    elif T == '}':
      DEPTH -= 1
      if DEPTH == 0:
        PROBLEMS += close_scope(EVENTS, BATCHES)
        EVENTS = []
    elif DEPTH > 0 and T in ("GXBegin", "GXEnd") and NEXT == "(" and PREV not in ("void", "s32", "u32", "int"):
      EVENTS.append((T, F, L))
    PREV = T
  PROBLEMS += close_scope(EVENTS, BATCHES)
  return SRC, (BATCHES, PROBLEMS), 0


def close_scope(EVENTS, BATCHES):
  OUT = []
  OPEN = None
  for T, F, L in EVENTS:
    if T == 'GXBegin':
      if OPEN:
        OUT.append('%s:%d: GXBegin has no GXEnd before the GXBegin at line %d' % (OPEN[1], OPEN[2], L))
      OPEN = (T, F, L)
    else:
      if not OPEN:
        OUT.append('%s:%d: GXEnd without a GXBegin' % (F, L))
      else:
        BATCHES.append((OPEN[1], OPEN[2], L))
      OPEN = None
  if OPEN:
    OUT.append('%s:%d: GXBegin has no GXEnd before the end of its function' % (OPEN[1], OPEN[2]))
  return OUT


def main():
  A = argparse.ArgumentParser()
  A.add_argument('--check', action='store_true')
  A.add_argument('--list', action='store_true')
  A.add_argument('--jobs', type=int, default=4)
  A.add_argument('files', nargs='*')
  O = A.parse_args()
  os.chdir(ROOT)
  FILES = O.files
  if not FILES:
    for P in game_sources():
      if re.search(r'\bGX(Begin|End)\b', open(P, errors='replace').read()):
        FILES.append(P)
  PROBLEMS = []
  TOTAL = 0
  with ThreadPoolExecutor(O.jobs) as EX:
    for SRC, RES, RC in EX.map(scan_unit, FILES):
      if RES is None:
        PROBLEMS.append('%s: the host preprocessor run failed' % SRC)
        continue
      BATCHES, PROBS = RES
      TOTAL += len(BATCHES)
      PROBLEMS += PROBS
      if O.list:
        for F, B, E in BATCHES:
          print('%s\t%d\t%d' % (F, B, E))
  for P in PROBLEMS:
    print(P)
  print('gx_scan: %d batches in %d units, %d findings' % (TOTAL, len(FILES), len(PROBLEMS)))
  if O.check and PROBLEMS:
    sys.exit(1)


main()
