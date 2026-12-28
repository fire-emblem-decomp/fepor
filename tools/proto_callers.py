#!/usr/bin/env python3
# caller step after retyping definitions: every file that still declares a changed or newly exported prototype locally
# gets tools/call_casts.py with those functions and their headers. changes are measured against git HEAD.
# --all takes every exported prototype, for callers a header type clash blocked while their prototype was unchanged
# usage: tools/proto_callers.py TAG [--dry] [--all] [--only FILE ...]   (logs in build/proto_callers/)
import re, os, sys, json, glob, subprocess, collections
from game_symbols import IDENTIFIER, game_functions
from unit_paths import game_sources
FUNCTIONS = game_functions()
TAG = sys.argv[1]; DRY = '--dry' in sys.argv; ALL = '--all' in sys.argv
P = 'build/proto_callers'; os.makedirs(P, exist_ok=True)
def protos(T): return {M.group(1): re.sub(r'\s+', ' ', M.group(0)) for M in re.finditer(rf'[^;\n{{}}]*\b({IDENTIFIER})\s*\([^;{{}}]*\)\s*;', T)}
CHG = {}
for H in glob.glob('include/game/proto/*.h'):
  NEW = protos(open(H).read())
  R = subprocess.run(['git', 'show', 'HEAD:' + H], capture_output=True, text=True)
  OLD = protos(R.stdout) if R.returncode == 0 and not ALL else {}
  for N, D in NEW.items():
    if N in FUNCTIONS and OLD.get(N) != D: CHG[N] = H[len('include/'):]
print('changed or new prototypes', len(CHG))
DEFRE = {}
JOBS = collections.defaultdict(set)
for F in game_sources():
  T = open(F, errors='replace').read()
  for N in set(re.findall(rf'\b({IDENTIFIER})\s*\(', T)) & set(CHG):
    for M in re.finditer(r'^[ \t]*(?:extern\s+(?:"[^"\n]*"\s+)?)?(?:static\s+)?([A-Za-z_][\w \t\*]*?)\b%s\s*\([^;{}]*\)\s*;' % N, T, re.M):
      if not M.group(1).strip().startswith(('return', 'else', 'do')): JOBS[F].add(N); break
ONLY = sys.argv[sys.argv.index('--only') + 1:] if '--only' in sys.argv else None
if ONLY: JOBS = {F: V for F, V in JOBS.items() if F in ONLY}
print('files', len(JOBS))
# group files by (protos, headers) so one call_casts run covers many files
G = collections.defaultdict(list)
for F, NS in JOBS.items():
  G[(tuple(sorted(NS)), tuple(sorted({CHG[N] for N in NS})))].append(F)
OK = 0; RES = {}
for I, ((NS, HS), FS) in enumerate(sorted(G.items())):
  LOG = '%s/cc_%s_%d.json' % (P, TAG, I)
  CMD = ['python3', 'tools/call_casts.py', '--protos', ','.join(NS), '--include', ','.join(HS), '--log', LOG,
    '--tmp', P + '/tmp', '--orig', '%s/orig_%s' % (P, TAG)] + (['--dry'] if DRY else []) + FS
  subprocess.run(CMD, capture_output=True, text=True)
  for X in json.load(open(LOG)):
    RES[X['file']] = X['status']
print(collections.Counter(V.split(':')[0][:40] for V in RES.values()))
json.dump(RES, open('%s/callers_%s.json' % (P, TAG), 'w'), indent=1)
