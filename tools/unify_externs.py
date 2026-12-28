#!/usr/bin/env python3
# make a tu group's sources agree on the type of each global they declare extern. the original was
# one file with one declaration per global; per-function sources often pick different types (s8 vs
# u8, f32 vs const f32), and tools/tu_units.py then has to cast, which can change code generation.
# for each scalar extern declared with more than one type, every candidate type is tried in every
# file that declares it, and the first one with which all those files' functions still MATCH
# (tools/try_func.py) is written back. the previous version of each changed file is kept in
# build/unify_backup/
# usage: tools/unify_externs.py <group start> [<end>] [-n]   (-n: report only; <end> for a widened range)
import sys, os, re, json, bisect, shutil, subprocess, tempfile, collections
from unit_paths import is_merged, unit_at

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
os.chdir(ROOT)
DRY = '-n' in sys.argv
HEX = [int(A, 16) for A in sys.argv[1:] if not A.startswith('-')]
START = HEX[0]
# an explicit end address covers a widened range that isn't one tu_split group
G = {'start': START, 'end': HEX[1]} if len(HEX) > 1 else next(X for X in json.load(open('build/tu_split.json')) if X['start'] == START)
TEXT = {}
for L in open('config/GFEP01/symbols.txt'):
  M = re.match(r'^(\S+) = \.text:0x([0-9A-Fa-f]+);', L)
  if M: TEXT[int(M.group(2), 16)] = M.group(1)
TA = sorted(TEXT)
FNS = [TEXT[A] for A in TA[bisect.bisect_left(TA, G['start']):bisect.bisect_left(TA, G['end'])]]
def source(F):
  # a function of a merged unit has no source of its own
  P = unit_at(next(A for A in TA if TEXT[A] == F))
  if P and not is_merged(P): return P
  if os.path.exists('build/drafts/%s.c' % F): return 'build/drafts/%s.c' % F
SRCS = {F: P for F in FNS if (P := source(F))}

DECL = re.compile(r'(?m)^(extern\s+)((?:const\s+|volatile\s+|unsigned\s+|signed\s+)*\w+(?:\s*\*+)?)\s*(lbl_[0-9A-F]{8})\s*;')
TYPES = collections.defaultdict(lambda: collections.defaultdict(list))
for F, P in SRCS.items():
  for M in DECL.finditer(open(P).read()):
    TYPES[M.group(3)][' '.join(M.group(2).split())].append(F)

def matches(F, PATH):
  R = subprocess.run(['python3', 'tools/try_func.py', F, PATH], capture_output=True, text=True)
  return R.stdout.startswith('MATCH')

TMP = tempfile.mkdtemp(prefix='unify_')
CHANGED = {}
for N, BY in sorted(TYPES.items()):
  if len(BY) < 2: continue
  USERS = sorted({F for FS in BY.values() for F in FS})
  CANDS = sorted(BY, key=lambda T: -len(BY[T]))
  OK = None
  for T in CANDS:
    GOOD = True
    for F in USERS:
      BODY = CHANGED.get(SRCS[F], open(SRCS[F]).read())
      BODY = DECL.sub(lambda M: M.group(1) + T + ' ' + N + ';' if M.group(3) == N else M.group(0), BODY)
      P = os.path.join(TMP, os.path.basename(SRCS[F]))
      open(P, 'w').write(BODY)
      if not matches(F, P): GOOD = False; break
    if GOOD: OK = T; break
  print('%s: %s -> %s' % (N, ', '.join('%s (%d)' % (T, len(BY[T])) for T in CANDS), OK or 'no type works for every file'))
  if OK:
    for F in USERS:
      BODY = CHANGED.get(SRCS[F], open(SRCS[F]).read())
      CHANGED[SRCS[F]] = DECL.sub(lambda M: M.group(1) + OK + ' ' + N + ';' if M.group(3) == N else M.group(0), BODY)
shutil.rmtree(TMP, True)
for P, BODY in CHANGED.items():
  if BODY == open(P).read(): continue
  print('rewrite' if not DRY else 'would rewrite', P)
  if not DRY:
    os.makedirs('build/unify_backup', exist_ok=True)
    B = os.path.join('build/unify_backup', P.replace('/', '_'))
    if not os.path.exists(B): shutil.copy(P, B)
    open(P, 'w').write(BODY)
