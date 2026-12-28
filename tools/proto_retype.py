#!/usr/bin/env python3
# clean-up stage p1: rewrite caller prototypes in place to the definition's signature where the abi
# classes say the change should not alter code (pointer versus word, an ignored return), then gate each
# file and back out the prototypes that changed its object
# usage: tools/proto_retype.py [-n] [--kinds k1,k2] [--jobs N] [file.c ...]
import re, os, sys, json, glob, subprocess, collections
from concurrent.futures import ThreadPoolExecutor
from unit_paths import game_headers
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from proto_table import scan, compare

DRY = '-n' in sys.argv
ARGS = [A for A in sys.argv[1:] if not A.startswith('-')]
KINDS = {'ptr/word', 'ret ptr/word', 'ret void'}
if '--kinds' in sys.argv: KINDS = set(sys.argv[sys.argv.index('--kinds') + 1].split(','))
JOBS = int(sys.argv[sys.argv.index('--jobs') + 1]) if '--jobs' in sys.argv else 8
ARGS = [A for A in ARGS if A.endswith('.c')]
PRIM = {'void', 's8', 'u8', 's16', 'u16', 's32', 'u32', 's64', 'u64', 'f32', 'f64', 'char', 'int', 'short', 'long',
  'unsigned', 'signed', 'float', 'double', 'const', 'volatile', 'struct', 'union', 'enum', 'BOOL', 'bool',
  'size_t', 'M2C_UNK', 'M2C_UNK8', 'M2C_UNK16', 'M2C_UNK32', 'M2C_UNK64', 'extern', 'inline', 'static'}

# type name -> header that defines it (only shared headers count)
TYPES = {}
for H in game_headers():
  T = open(H, errors='replace').read()
  for M in re.finditer(r'\}\s*(\w+)\s*;|typedef\s+[^;{]*?\b(\w+)\s*;|\b(?:struct|union|class)\s+(\w+)\s*(?::[^{;]*)?\{', T):
    N = M.group(1) or M.group(2) or M.group(3)
    TYPES.setdefault(N, H[len('include/'):])

def def_signature(D, NAME):
  # the definition's own text up to the parameter list, without linkage or storage words
  T = re.sub(r'^\s*(extern\s+"C"\s+)?', '', D['text'])
  T = re.sub(r'\b(static|inline)\s+', '', T)
  return T.strip()

def needed_headers(SIG, NAME):
  NEED = set()
  for TOK in re.findall(r'[A-Za-z_]\w*', SIG.replace(NAME, ' ')):
    if TOK in PRIM: continue
    H = TYPES.get(TOK)
    if H: NEED.add(H)
    elif re.search(r'\b%s\s*[\*&]' % re.escape(TOK), SIG) or re.search(r'\b%s\s+\w' % re.escape(TOK), SIG):
      # a type no shared header defines: a private name, blocked until it has one
      return None
  return NEED

def gate(F):
  R = subprocess.run(['python3', 'tools/unit_gate.py', 'check', F], capture_output=True, text=True)
  return R.stdout.startswith('OK')

def add_includes(T, NEED):
  for H in sorted(NEED):
    if '#include "%s"' % H in T: continue
    T = T.replace('#include "m2c/m2c_prelude.h"\n', '#include "m2c/m2c_prelude.h"\n#include "%s"\n' % H, 1)
  return T

def edit(F, PLANS):
  ORIG = open(F).read()
  LINES = ORIG.split('\n')
  def apply(SUBSET):
    L = list(LINES)
    for P in SUBSET:
      I = P['line'] - 1
      OLD = L[I]
      M = re.search(r'([A-Za-z_][\w \*]*?\b%s\s*\([^;{]*?\)\s*;)' % P['fn'], OLD)
      if not M: continue
      L[I] = OLD[:M.start(1)] + P['new'] + ';' + OLD[M.end(1):]
    NEED = set().union(*[P['need'] for P in SUBSET]) if SUBSET else set()
    return add_includes('\n'.join(L), NEED)
  # whole file first, then one prototype at a time when the whole set changes the object
  # a prototype split over several lines is not rewritten (it stays in the kept list)
  PLANS = [P for P in PLANS if re.search(r'\b%s\s*\([^;{]*?\)\s*;' % P['fn'], LINES[P['line'] - 1])]
  if not PLANS: return F, [], []
  T = apply(PLANS)
  open(F, 'w').write(T)
  if gate(F): return F, PLANS, []
  KEEP = []
  for P in PLANS:
    T = apply(KEEP + [P])
    if T is None: continue
    open(F, 'w').write(T)
    if gate(F): KEEP.append(P)
  T = apply(KEEP) if KEEP else ORIG
  open(F, 'w').write(T)
  if KEEP and not gate(F):
    open(F, 'w').write(ORIG); return F, [], PLANS
  return F, KEEP, [P for P in PLANS if P not in KEEP]

def main():
  DEFS, CALLS = scan()
  PLAN = collections.defaultdict(list); BLOCKED = collections.Counter()
  for N, CS in CALLS.items():
    if N not in DEFS: continue
    SIG = def_signature(DEFS[N], N)
    for C in CS:
      K = compare(DEFS[N]['cls'], C['cls']) - {'same file'}
      if not K or not K <= KINDS: continue
      if ARGS and C['file'] not in ARGS: continue
      NEED = needed_headers(SIG, N)
      if NEED is None: BLOCKED['type without a shared header'] += 1; continue
      PLAN[C['file']].append(dict(fn=N, line=C['line'], old=C['text'], new=SIG, need=NEED))
  print('files', len(PLAN), 'prototypes', sum(len(V) for V in PLAN.values()), 'blocked', dict(BLOCKED))
  if DRY:
    for F in list(PLAN)[:3]:
      for P in PLAN[F][:3]: print(F, P['line'], P['old'], '->', P['new'], sorted(P['need']))
    return
  DONE = []; LEFT = []
  with ThreadPoolExecutor(JOBS) as EX:
    for F, KEEP, MISS in EX.map(lambda F: edit(F, PLAN[F]), sorted(PLAN)):
      DONE += [(F, P['fn']) for P in KEEP]; LEFT += [(F, P['fn'], P['old'], P['new']) for P in MISS]
  print('rewritten', len(DONE), 'kept (object changed or no match)', len(LEFT))
  json.dump(dict(done=DONE, left=LEFT), open('build/proto_retype_last.json', 'w'), indent=0)

if __name__ == '__main__':
  main()
