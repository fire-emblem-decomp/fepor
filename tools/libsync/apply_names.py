# rename auto-named fn_ symbols in symbols.txt using unique global sigmatch hits
import sys, json, re, collections
SIG, SYMS = sys.argv[1:3]
R = json.load(open(SIG))
BY_ADDR = collections.defaultdict(set)
NAME_ADDRS = collections.defaultdict(set)
for E in R:
  if len(E['hits']) != 1 or E['bind'] != 1: continue
  A = int(E['hits'][0][0], 16)
  BY_ADDR[A].add(E['func']); NAME_ADDRS[E['func']].add(A)
LINES = open(SYMS).read().split('\n')
EXISTING = set(L.split(' = ')[0] for L in LINES if ' = ' in L)
RE_FN = re.compile(r'^(fn_[0-9A-F]{8}) = \.text:0x([0-9A-F]{8});')
N = 0
for i, L in enumerate(LINES):
  M = RE_FN.match(L)
  if not M: continue
  A = int(M.group(2), 16)
  NAMES = BY_ADDR.get(A)
  if not NAMES or len(NAMES) != 1: continue
  NM = next(iter(NAMES))
  if len(NAME_ADDRS[NM]) != 1 or NM in EXISTING: continue
  LINES[i] = NM + L[len(M.group(1)):]
  EXISTING.add(NM); N += 1
open(SYMS, 'w').write('\n'.join(LINES))
print('renamed', N)
