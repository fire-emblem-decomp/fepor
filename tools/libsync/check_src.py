#!/usr/bin/env python3
# compile one library source with a libs.json unit's flags and compare each function with the dol (relocations masked)
# usage (from repo root): tools/libsync/check_src.py <source.c> [--unit <libs.json name>] [NAME=fn_XXXXXXXX ...]
#   --unit picks the compiler and flags (default: the first dolphin unit, GC/1.2.5n)
#   NAME=fn_X compares a function the dol still calls by its placeholder name
import sys, os, re, json, shlex, subprocess, tempfile, shutil
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from elfdol import Elf, Dol

ARGS = sys.argv[1:]
SRC = ARGS.pop(0)
UNIT = None
if '--unit' in ARGS:
  I = ARGS.index('--unit'); UNIT = ARGS[I + 1]; del ARGS[I:I + 2]
ALIAS = dict(A.split('=', 1) for A in ARGS)

LIBS = json.load(open('config/GFEP01/libs.json'))
E0 = next(E for E in LIBS if (E['name'] == UNIT if UNIT else 'dolphin/' in E['name']))
ADDR = {}
for L in open('config/GFEP01/symbols.txt'):
  if 'type:function' not in L: continue
  T = L.split()
  ADDR[T[0]] = (int(T[2].split(':')[1].rstrip(';'), 16), int(L.split('size:')[1].split()[0], 16))

D = tempfile.mkdtemp(prefix='checksrc_')
try:
  OBJ = os.path.join(D, 'out.o')
  P = subprocess.run(['build/tools/wibo', 'build/compilers/%s/mwcceppc.exe' % E0['mw_version']] + shlex.split(' '.join(E0['cflags'])) + ['-c', SRC, '-o', OBJ], capture_output=True, text=True)
  if P.returncode: sys.exit(P.stdout + P.stderr)
  E = Elf(OBJ); DOL = Dol('orig/GFEP01/sys/main.dol')
  TI = next(i for i, S in enumerate(E.secs) if S['name'] == '.text')
  B = E.sec_bytes(TI); REL = [O for O, _, _, _ in E.rels[TI]]
  # symbol each original instruction references, from dtk's asm (only for code not yet linked)
  ASM = {}
  for ROOT, _, FILES in os.walk('build/GFEP01/asm'):
    for F in FILES:
      if not F.endswith('.s'): continue
      for L in open(os.path.join(ROOT, F), encoding='latin1'):
        M = re.match(r'/\* ([0-9A-F]{8}) [0-9A-F]+ +(?:[0-9A-F]{2} ){4}\*/\s+\S+\s+(.*)', L)
        if M:
          R = re.search(r'([A-Za-z_$@.][\w$.]*)(?:[+-]0x[0-9A-Fa-f]+)?(?:@(?:ha|h|l|sda21))?\s*(?:\(|,|$)', M.group(2).split(',')[-1].strip() + ' ')
          if R and not re.fullmatch(r'r\d+|f\d+|cr\d', R.group(1)): ASM[int(M.group(1), 16)] = R.group(1)
  REVERSE = {V: K for K, V in ALIAS.items()}
  for S in E.syms:
    if S['shndx'] != TI or S['type'] != 2: continue
    N = S['name']; A = ADDR.get(ALIAS.get(N, N))
    if not A: print('%-32s %#x not in symbols.txt' % (N, S['size'])); continue
    if A[1] != S['size']: print('%-32s size %#x, dol %#x' % (N, S['size'], A[1])); continue
    OFF = S['value']; X = B[OFF:OFF + A[1]]; O = DOL.read(A[0], A[1])
    BAD = sum(1 for i in range(0, A[1], 4) if X[i:i + 4] != O[i:i + 4] and not any(OFF + i <= R < OFF + i + 4 for R in REL))
    # relocation targets that name a different symbol than the original references
    WRONG = []
    for RO, _, SI, _ in E.rels[TI]:
      if not OFF <= RO < OFF + A[1]: continue
      T = E.syms[SI]['name']; WANT = ASM.get(A[0] + ((RO - OFF) & ~3))
      if not T or not WANT or WANT.startswith(('lbl_', 'fn_', '@', 'jumptable_', 'gap_')) or T.startswith(('@', '...')): continue
      if ALIAS.get(T, T) != WANT and REVERSE.get(WANT) != T: WRONG.append('%s->%s' % (T, WANT))
    print('%-32s %#x %s%s' % (N, A[1], 'OK' if not BAD else '%d words differ' % BAD, ('  wrong targets: ' + ' '.join(WRONG)) if WRONG else ''))
finally:
  shutil.rmtree(D, True)
