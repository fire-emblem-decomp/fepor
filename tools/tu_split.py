#!/usr/bin/env python3
# propose translation-unit boundaries for game code from data adjacency
# each tu's data is contiguous and in link order, so the finest grouping of consecutive
# functions whose per-section data ranges never interleave is a superset of the real tu splits
# usage: tools/tu_split.py [start] [end] > build/tu_split.txt   (run after ninja so asm exists)
# TU_POOLS=1 also groups on .data/.rodata string pools and jump tables (tu-private, like .sdata2
# literals). more accurate tus but fewer complete groups, and a few false merges (ctor check)
import sys, os, re, glob, json, bisect, struct

START = int(sys.argv[1], 16) if len(sys.argv) > 1 else 0x800056A0
END = int(sys.argv[2], 16) if len(sys.argv) > 2 else 0x8020C2D0
DATA_SECS = ('.sdata2',)

# symbol -> (section, address)
SYM = {}
STRINGS = set()
POOLS = set()
RE_LINE = re.compile(r'^(\S+) = (\S+):0x([0-9A-Fa-f]+);')
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), 'libsync'))
from elfdol import Dol
DOLF = Dol('orig/GFEP01/sys/main.dol')
def is_pool(A, SIZE):
  # string pools and jump tables are private to their tu, like .sdata2 literals
  B = DOLF.read(A, SIZE)
  if not B or 0 not in B: return False
  TXT = sum(1 for X in B if 0x20 <= X < 0x7F or X >= 0x81)
  return all(X == 0 or X in (9, 10, 13) or 0x20 <= X < 0x7F or X >= 0x81 for X in B) and TXT >= 2
for L in open('config/GFEP01/symbols.txt'):
  M = RE_LINE.match(L)
  if M:
    SYM.setdefault(M.group(1), (M.group(2), int(M.group(3), 16)))
    if 'data:string' in L: STRINGS.add(M.group(1))
    MS = re.search(r'size:0x([0-9A-Fa-f]+)', L)
    if os.environ.get('TU_POOLS') and M.group(2) in ('.data', '.rodata') and MS:
      if M.group(1).startswith('jumptable_') or is_pool(int(M.group(3), 16), int(MS.group(1), 16)):
        POOLS.add(M.group(1))

# function -> referenced data addresses per section, from dtk asm
RE_FN = re.compile(r'^\.fn (\S+?),')
RE_REF = re.compile(r'([A-Za-z_@$.][\w@$.]*?)(?:\+0x([0-9A-Fa-f]+))?@(?:ha|h|l|sda21)\b')
FUNCS = {}
for PATH in glob.glob('build/GFEP01/asm/**/*.s', recursive=True):
  CUR = None
  for L in open(PATH):
    M = RE_FN.match(L)
    if M:
      N = M.group(1)
      if N in SYM and SYM[N][0] == '.text' and START <= SYM[N][1] < END:
        CUR = FUNCS.setdefault(SYM[N][1], {'name': N, 'refs': {}})
      else:
        CUR = None
      continue
    if L.startswith('.endfn'):
      CUR = None; continue
    if CUR is None: continue
    for NM, ADD in RE_REF.findall(L):
      if NM in SYM and (SYM[NM][0] in DATA_SECS or NM in POOLS or (NM in STRINGS and os.environ.get('TU_STRINGS'))):
        SEC, A = SYM[NM]
        if NM in POOLS: SEC = 'pool' + SEC
        elif NM in STRINGS: SEC = 'str' + SEC
        CUR['refs'].setdefault(SEC, set()).add(A + (int(ADD, 16) if ADD else 0))

ADDRS = sorted(FUNCS)
# data referenced from code spread over more than SPAN bytes is a shared global, not a tu-local literal
SPAN = int(os.environ.get('TU_SPAN', '0x20000'), 16)
USERS = {}
for A, F in FUNCS.items():
  for S, V in F['refs'].items():
    for X in V: USERS.setdefault((S, X), []).append(A)
GLOBAL = {K for K, V in USERS.items() if max(V) - min(V) > SPAN}
for F in FUNCS.values():
  for S in list(F['refs']):
    F['refs'][S] = {X for X in F['refs'][S] if (S, X) not in GLOBAL}
    if not F['refs'][S]: del F['refs'][S]
print('excluded shared data refs:', len(GLOBAL), file=sys.stderr)
# monotonic-stack merge: groups hold [lo, hi] per section; a new function whose refs fall at or
# below a previous group's hi in any section is merged with everything back to that group
GROUPS = []
for A in ADDRS:
  R = {S: (min(V), max(V)) for S, V in FUNCS[A]['refs'].items()}
  G = {'start': A, 'funcs': [A], 'rng': dict(R)}
  # find the earliest group whose range in any shared section reaches this function's lowest ref
  CUT = len(GROUPS)
  for K in range(len(GROUPS) - 1, -1, -1):
    if any(S in GROUPS[K]['rng'] and G['rng'][S][0] <= GROUPS[K]['rng'][S][1] for S in G['rng']):
      CUT = K
  # merging can widen ranges, so repeat until stable
  while CUT < len(GROUPS):
    for TOP in reversed(GROUPS[CUT:]):
      for S, (LO, HI) in TOP['rng'].items():
        if S in G['rng']: G['rng'][S] = (min(LO, G['rng'][S][0]), max(HI, G['rng'][S][1]))
        else: G['rng'][S] = (LO, HI)
      G['funcs'] = TOP['funcs'] + G['funcs']; G['start'] = TOP['start']
    del GROUPS[CUT:]
    CUT = len(GROUPS)
    for K in range(len(GROUPS) - 1, -1, -1):
      if any(S in GROUPS[K]['rng'] and G['rng'][S][0] <= GROUPS[K]['rng'][S][1] for S in G['rng']):
        CUT = K
  GROUPS.append(G)

# c++ static initialisers (.ctors) end their tu
D = DOLF
CTORS = set()
for i in range(0x100):
  W = D.word(0x802707E0 + 4 * i)
  if not W: break
  CTORS.add(W)

def FEND(A):
  # function end from symbols size (approximate via next function)
  K = bisect.bisect_right(ADDRS, A)
  return ADDRS[K] if K < len(ADDRS) else END

OUT = []
for G in GROUPS:
  E = FEND(G['funcs'][-1])
  HAS_CTOR = any(F in CTORS for F in G['funcs'])
  OUT.append(dict(start=G['start'], end=E, nfuncs=len(G['funcs']), ctor=HAS_CTOR,
                  data={S: [hex(LO), hex(HI)] for S, (LO, HI) in sorted(G['rng'].items())}))
json.dump(OUT, open('build/tu_split.json', 'w'), indent=1)
SIZES = sorted(G['end'] - G['start'] for G in OUT)
print('functions', len(ADDRS), 'groups', len(OUT), 'with data refs', sum(1 for G in OUT if G['data']))
print('group size bytes: median', hex(SIZES[len(SIZES) // 2]), 'max', hex(SIZES[-1]))
print('ctor functions not at a group end:', sum(1 for C in CTORS if START <= C < END and not any(G['funcs'][-1] == C for G in GROUPS)))
