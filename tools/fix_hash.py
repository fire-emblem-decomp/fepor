#!/usr/bin/env python3
# map differing words between build/GFEP01/main.dol and the original to compiled units
# --drop removes those units (game.json entries become NonMatching; libs.json entries too)
import sys, os, json
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), 'libsync'))
from elfdol import Dol, read_splits
A, B = Dol('build/GFEP01/main.dol'), Dol('orig/GFEP01/sys/main.dol')
UNITS = read_splits('config/GFEP01/splits.txt')
RANGES = sorted((S, E, N) for N, R in UNITS.items() for S, E in R.values())
import bisect
STARTS = [R[0] for R in RANGES]
BAD = {}
NDIFF = 0
for i in range(18):
  if not B.SIZES[i]: continue
  if A.SIZES[i] != B.SIZES[i] or A.ADDRS[i] != B.ADDRS[i]: print('section', i, 'size/addr differs')
  X = A.D[A.OFFS[i]:A.OFFS[i] + A.SIZES[i]]; Y = B.D[B.OFFS[i]:B.OFFS[i] + B.SIZES[i]]
  for j in range(0, min(len(X), len(Y)), 4):
    if X[j:j + 4] != Y[j:j + 4]:
      NDIFF += 1
      AD = B.ADDRS[i] + j
      K = bisect.bisect_right(STARTS, AD) - 1
      while K >= 0 and RANGES[K][0] <= AD:
        if AD < RANGES[K][1]: BAD.setdefault(RANGES[K][2], AD)
        K -= 1
print('differing words', NDIFF, 'units', len(BAD))
for N, AD in sorted(BAD.items(), key=lambda X: X[1])[:30]: print(hex(AD), N)
if '--drop' in sys.argv:
  for P in ('config/GFEP01/game.json', 'config/GFEP01/libs.json'):
    L = json.load(open(P)); N = 0
    for E in L:
      if E['name'] in BAD and E['matching']: E['matching'] = False; N += 1
    json.dump(L, open(P, 'w'), indent=0 if 'game' in P else 1)
    print(P, 'set', N, 'to NonMatching')
