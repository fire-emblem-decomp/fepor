#!/usr/bin/env python3
# turn m2c sweep matches that touch no literal pool into single-function game units
# writes <fn>.c into the folder of its neighbour under src/game, appends .text splits, and records units in config/GFEP01/game.json
import json, re, glob, os, sys, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from codeonly import code_only
from ctors import ctor_names
from unit_paths import folder_at
CTORS = ctor_names()
SYM = {}; STRINGS = set(); EXISTING = set()
for L in open('config/GFEP01/symbols.txt'):
  M = re.match(r'^(\S+) = (\S+):0x([0-9A-Fa-f]+);', L)
  if M:
    SYM[M.group(1)] = M.group(2)
    if 'data:string' in L: STRINGS.add(M.group(1))
SPLITS = open('config/GFEP01/splits.txt').read()
REFS = collections.defaultdict(set); CUR = None
RE_REF = re.compile(r'([A-Za-z_@$.][\w@$.]*?)(?:\+0x[0-9A-Fa-f]+)?@(?:ha|h|l|sda21)\b')
for F in glob.glob('build/GFEP01/asm/auto_*text.s'):
  for L in open(F):
    if L.startswith('.fn '): CUR = L.split()[1].rstrip(','); continue
    if L.startswith('.endfn'): CUR = None; continue
    if CUR:
      for N in RE_REF.findall(L): REFS[CUR].add(N)
GAME = json.load(open('config/GFEP01/game.json')) if os.path.exists('config/GFEP01/game.json') else []
HAVE = set(E['name'] for E in GAME)
ADD = []
for R in json.load(open('build/m2c_sweep/results.json')):
  if R['status'] != 'match': continue
  if R['name'] in CTORS: continue
  UNIT = '%s/%s.c' % (folder_at(R['addr'])[4:], R['name'])
  if UNIT in HAVE or ('\n' + UNIT + ':') in SPLITS: continue
  if ('\t.text       start:0x%08X ' % R['addr']) in SPLITS: continue
  CODE = open('build/m2c_sweep/ok/%s.c' % R['name']).read()
  TMPC = 'build/m2c_sweep/tmp_%s.c' % R['name']
  open(TMPC, 'w').write('#include "m2c/m2c_prelude.h"\n' + CODE)
  OK = code_only(TMPC, R['name']); os.remove(TMPC)
  if not OK: continue
  open('src/' + UNIT, 'w').write('#include "m2c/m2c_prelude.h"\n\n' + CODE)
  ADD.append('%s:\n\t.text       start:0x%08X end:0x%08X' % (UNIT, R['addr'], R['addr'] + R['size']))
  GAME.append(dict(name=UNIT, matching=True))
open('config/GFEP01/splits.txt', 'a').write('\n' + '\n\n'.join(ADD) + '\n')
json.dump(GAME, open('config/GFEP01/game.json', 'w'), indent=0)
print('added', len(ADD))
