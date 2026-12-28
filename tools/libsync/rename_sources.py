#!/usr/bin/env python3
# carry symbol renames between two symbols.txt versions into source files (whole-word replace)
# usage (from repo root): tools/libsync/rename_sources.py <old symbols.txt> <new symbols.txt> [-n] [dir ...]
#   default dirs: src build/drafts; -n only prints the renames and file counts
import sys, os, re

ARGS = sys.argv[1:]
DRY = '-n' in ARGS
ARGS = [A for A in ARGS if A != '-n']
OLD, NEW = ARGS[0], ARGS[1]
DIRS = ARGS[2:] or ['src', 'build/drafts']
RE_SYM = re.compile(r'^(\S+) = (\S+):0x([0-9A-Fa-f]+);')

def load(P):
  M = {}
  for L in open(P):
    X = RE_SYM.match(L)
    if X: M[(X.group(2), int(X.group(3), 16))] = X.group(1)
  return M

A, B = load(OLD), load(NEW)
NEWNAMES = set(B.values())
REN = {}
for K, N in A.items():
  M = B.get(K)
  # an old name still used by another symbol would be ambiguous in source
  if M and M != N and N not in NEWNAMES: REN[N] = M
for K in sorted(REN): print('%s -> %s' % (K, REN[K]))
if not REN: sys.exit()
PAT = re.compile(r'\b(' + '|'.join(re.escape(K) for K in sorted(REN, key=len, reverse=True)) + r')\b')
COUNT = 0
for D in DIRS:
  for ROOT, _, FILES in os.walk(D):
    for F in FILES:
      if not F.endswith(('.c', '.cpp', '.cp', '.h')): continue
      P = os.path.join(ROOT, F)
      T = open(P, encoding='latin1').read()
      U = PAT.sub(lambda X: REN[X.group(1)], T)
      if U != T:
        COUNT += 1
        if not DRY: open(P, 'w', encoding='latin1').write(U)
print('%d renames, %d files %s' % (len(REN), COUNT, 'would change' if DRY else 'changed'))
