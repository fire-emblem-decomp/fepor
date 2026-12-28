#!/usr/bin/env python3
# repoint importer manifests at the dtk auto object that now holds their data
# a merge that takes part of a data section renames the neighbouring auto_NN_ADDR_sec.o objects
# usage: tools/repoint_auto.py [-n]   (run after configure.py so splits are current)
import re, sys, glob, json, bisect
DRY = '-n' in sys.argv
SYM = {}
for L in open('config/GFEP01/symbols.txt'):
  M = re.match(r'^(\S+) = (\S+):0x([0-9A-Fa-f]+);', L)
  if M: SYM[M.group(1)] = int(M.group(3), 16)
CFG = json.load(open('build/GFEP01/config.json'))
AUTO = {}
for U in CFG['units']:
  M = re.search(r'/(auto_(\d+)_([0-9A-F]{8})_(\w+))\.o$', U['object'])
  if M: AUTO.setdefault((M.group(2), M.group(4)), []).append((int(M.group(3), 16), M.group(1)))
for V in AUTO.values(): V.sort()
SECNO = {}
for (NO, SEC) in AUTO: SECNO[SEC] = NO
SYMSEC = {}
for L in open('config/GFEP01/symbols.txt'):
  M = re.match(r'^(\S+) = \.(\w+):0x', L)
  if M: SYMSEC[M.group(1)] = M.group(2)
for P in sorted(glob.glob('config/GFEP01/symbol_aliases/*.json')):
  T = open(P).read(); NEW = T
  REFS = set(re.findall(r'auto_(\d+)_([0-9A-F]{8})_(\w+)\.o', T))
  if not REFS: continue
  for N in sorted(set(re.findall(r'\b(?:lbl|jumptable)_[0-9A-F]{8}\b', T))):
    if N not in SYM or SYMSEC.get(N) not in SECNO: continue
    SEC = SYMSEC[N]; V = AUTO[(SECNO[SEC], SEC)]
    K = bisect.bisect_right(V, (SYM[N], '~')) - 1
    # a name inside a compiled unit's range has no auto owner
    if K < 0 or (K + 1 < len(V) and False): continue
    OWNER = V[K][1]
    if OWNER + '.o' in NEW: continue
    # the mentioned auto object of this section with the nearest lower start used to hold the name
    CAND = sorted((int(A, 16), 'auto_%s_%s_%s' % (NO, A, S)) for NO, A, S in REFS if S == SEC and int(A, 16) <= SYM[N])
    if not CAND: continue
    OLD = CAND[-1][1]
    if OLD + '.o' not in NEW: continue
    NEW = NEW.replace(OLD + '.o', OWNER + '.o'); print('%s: %s -> %s (%s)' % (P, OLD, OWNER, N))
  if NEW != T and not DRY: open(P, 'w').write(NEW)
