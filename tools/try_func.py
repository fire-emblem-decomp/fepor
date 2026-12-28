#!/usr/bin/env python3
# compile a c file and compare one function against the original dol
# prints MATCH, or a unified diff of instructions (relocated operands normalised)
# usage: tools/try_func.py <fn_name> <file.c> [extra cflags]
#   the c file should #include "m2c/m2c_prelude.h" (or its own types)
import sys, os, re, glob, shlex, difflib, subprocess, tempfile
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), 'libsync'))
from elfdol import Dol, Elf, masked, equal_masked

NAME, SRC = sys.argv[1], sys.argv[2]
EXTRA = sys.argv[3] if len(sys.argv) > 3 else ''
CFLAGS = ('-nodefaults -proc gekko -align powerpc -enum int -fp hardware -Cpp_exceptions off -RTTI off '
          '-str reuse -maxerrors 1 -nosyspath -i include -fp_contract on -O4,p -inline auto ' + EXTRA)

# original asm for the function from dtk's output
ORIG = None
for P in glob.glob('build/GFEP01/asm/**/*.s', recursive=True):
  T = open(P).read()
  M = re.search(r'^\.fn ' + re.escape(NAME) + r',.*?^\.endfn ' + re.escape(NAME) + r'$', T, re.M | re.S)
  if M:
    ORIG = M.group(0); break
if ORIG is None: sys.exit('function not found in build/GFEP01/asm: ' + NAME)
HDR = re.search(r'/\* ([0-9A-F]{8}) ', ORIG)
ADDR = int(HDR.group(1), 16)
SIZE = len(re.findall(r'^/\* [0-9A-F]{8} ', ORIG, re.M)) * 4

TMP = tempfile.mkdtemp(prefix='tryfn_')
# removed on exit: permuter runs call this thousands of times and once filled /tmp
import atexit, shutil
atexit.register(shutil.rmtree, TMP, True)
O = os.path.join(TMP, 'f.o')
P = subprocess.run(['build/tools/wibo', 'build/compilers/GC/2.7/mwcceppc.exe'] + shlex.split(CFLAGS) + ['-c', SRC, '-o', O], capture_output=True, text=True)
if P.returncode:
  print('COMPILE ERROR'); print('\n'.join(L for L in (P.stdout + P.stderr).split('\n') if L.startswith('#'))[:3000]); sys.exit(1)
E = Elf(O)
F = None
for TI in E.sec_index('.text'):
  for X in E.funcs(TI):
    if X['name'] == NAME: F = (TI, X)
if not F: sys.exit('function %s not in compiled object' % NAME)
TI, X = F
C, M = masked(E.sec_bytes(TI), E.rels.get(TI, []), X['value'], X['size'])
DOL = Dol('orig/GFEP01/sys/main.dol')
# symbols referenced by each original instruction, keyed by offset in the function
ORIG_SYMS = {}
for L in ORIG.split('\n'):
  MO = re.match(r'^/\* ([0-9A-F]{8}) ', L)
  if not MO: continue
  OFF = int(MO.group(1), 16) - ADDR
  BODY = L.split('*/', 1)[1]
  NM = re.findall(r'([A-Za-z_@$.][\w@$.]*?)(?:\+0x[0-9A-Fa-f]+)?@(?:ha|h|l|sda21)\b', BODY)
  NM += re.findall(r'\b(?:bl|b)\s+([A-Za-z_][\w@$.]*)', BODY)
  if NM: ORIG_SYMS[OFF] = set(NM)
BADSYMS = []
for ROFF, TYPE, SYMI, ADD in E.rels.get(TI, []):
  if not (X['value'] <= ROFF < X['value'] + X['size']): continue
  SN = E.syms[SYMI]['name']
  if not SN or SN.startswith('@') or SN.startswith('.') or E.syms[SYMI]['type'] == 3: continue
  OFF = (ROFF - X['value']) & ~3
  if OFF in ORIG_SYMS and SN not in ORIG_SYMS[OFF]:
    BADSYMS.append('0x%x: ours %s, original %s' % (OFF, SN, '/'.join(sorted(ORIG_SYMS[OFF]))))
if X['size'] == SIZE and equal_masked(bytes(C), DOL.read(ADDR, SIZE), M):
  if not BADSYMS:
    print('MATCH', NAME, hex(SIZE)); sys.exit(0)
  print('MISMATCH %s: code matches but symbols differ:' % NAME)
  for B in BADSYMS: print('  ' + B)
  sys.exit(1)

# disassemble ours with dtk and compare instruction text
S = os.path.join(TMP, 'f.s')
subprocess.run(['build/tools/dtk', 'elf', 'disasm', O, S], capture_output=True)
MINE = open(S).read()
MM = re.search(r'^\.fn ' + re.escape(NAME) + r',.*?^\.endfn ' + re.escape(NAME) + r'$', MINE, re.M | re.S)
def NORM(TXT):
  OUT = []
  for L in TXT.split('\n'):
    L2 = re.sub(r'^/\* [0-9A-F]{8} [0-9A-F]{8}  ([0-9A-F]{2} ){4}\*/\t', '', L)
    if L2 == L and not L.startswith('.L'): continue
    L2 = re.sub(r'\.L_[0-9A-F]+', '.L', L2)
    # relocated operands differ only by symbol naming
    L2 = re.sub(r'[\w@$."+]+@(ha|h|l|sda21)', r'SYM@\1', L2)
    L2 = re.sub(r'\b(bl|b) [A-Za-z_@$."][\w@$."]*', r'\1 FUNC', L2)
    OUT.append(L2)
  return OUT
A, B = NORM(ORIG), NORM(MM.group(0) if MM else '')
print('MISMATCH %s: original 0x%x bytes, ours 0x%x bytes' % (NAME, SIZE, X['size']))
for L in difflib.unified_diff(A, B, 'original', 'ours', lineterm='', n=2): print(L)
if A == B and X['size'] == SIZE:
  # the text diff hides branch targets (labels are normalised): show the words that differ
  OB = DOL.read(ADDR, SIZE)
  for OFF in range(0, SIZE, 4):
    if any((C[I] & M[I]) != (OB[I] & M[I]) for I in range(OFF, OFF + 4)):
      print('  0x%x: original %s, ours %s (same text: likely a branch target)' % (OFF, OB[OFF:OFF + 4].hex(), bytes(C[OFF:OFF + 4]).hex()))
sys.exit(1)
