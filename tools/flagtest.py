#!/usr/bin/env python3
# compile a c file under several flag sets and compare each function against main.dol
# usage: tools/flagtest.py <file.c> <compiler e.g. GC/2.7> "<flags 1>" ["<flags 2>" ...]
# function names must be fn_XXXXXXXX (address taken from the name) or present in symbols.txt
import sys, os, re, shlex, subprocess, tempfile
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), 'libsync'))
from elfdol import Dol, Elf, masked, equal_masked

SRC, CC = sys.argv[1], sys.argv[2]
VARIANTS = sys.argv[3:]
DOL = Dol('orig/GFEP01/sys/main.dol')
SYMS = {}
for L in open('config/GFEP01/symbols.txt'):
  M = re.match(r'^(\S+) = \.text:0x([0-9A-Fa-f]+);', L)
  if M: SYMS[M.group(1)] = int(M.group(2), 16)
for V in VARIANTS:
  OUT = tempfile.mktemp(suffix='.o')
  CMD = ['build/tools/wibo', 'build/compilers/%s/mwcceppc.exe' % CC] + shlex.split(V) + ['-c', SRC, '-o', OUT]
  P = subprocess.run(CMD, capture_output=True, text=True)
  if P.returncode:
    print('[%s] compile error: %s' % (V, (P.stdout + P.stderr)[-400:])); continue
  E = Elf(OUT)
  RES = []
  for TI in E.sec_index('.text'):
    CODE = E.sec_bytes(TI); RELS = E.rels.get(TI, [])
    for F in E.funcs(TI):
      A = SYMS.get(F['name'])
      if A is None and F['name'].startswith('fn_'): A = int(F['name'][3:], 16)
      C, M = masked(CODE, RELS, F['value'], F['size'])
      T = DOL.read(A, F['size']) if A else None
      OK = T is not None and equal_masked(bytes(C), T, M)
      # count matching words for a rough score
      if T is None: SCORE = 0
      else:
        W = F['size'] // 4
        SCORE = sum(1 for i in range(0, F['size'], 4) if all((T[i+k] & M[i+k]) == (C[i+k] & M[i+k]) for k in range(4))) * 100 // max(W, 1)
      RES.append('%s:%s' % (F['name'], 'OK' if OK else '%d%%(size %s)' % (SCORE, hex(F['size']))))
  print('[%s] %s' % (V, ' '.join(RES)))
  os.remove(OUT)
