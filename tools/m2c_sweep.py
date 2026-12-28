#!/usr/bin/env python3
# decompile every game function with m2c, compile it alone, and compare against main.dol
# matching c is saved to build/m2c_sweep/ok/<function>.c; results to build/m2c_sweep/results.json
# usage: tools/m2c_sweep.py <path to m2c.py> [jobs] [start] [end]
import sys, os, re, glob, json, shlex, subprocess, tempfile, concurrent.futures as CF
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), 'libsync'))
from elfdol import Dol, Elf, masked, equal_masked

ARGS = [A for A in sys.argv[1:] if not A.startswith('--')]
RETRY = '--retry' in sys.argv
M2C = ARGS[0]
JOBS = int(ARGS[1]) if len(ARGS) > 1 else 16
START = int(ARGS[2], 16) if len(ARGS) > 2 else 0x800056A0
END = int(ARGS[3], 16) if len(ARGS) > 3 else 0x8020C2D0
# first entry is the default; --retry walks the rest for functions that did not match
VARIANTS = [
  ('default', [], ''),
  ('fpc', [], '-fp_contract on'),
  ('noandor', ['--no-andor'], ''),
  ('regvars', ['--reg-vars', 'saved'], ''),
  ('noswitch', ['--no-switches'], ''),
  ('inline_deferred', [], '-inline deferred'),
  ('noandor_fpc', ['--no-andor'], '-fp_contract on'),
  ('array_extern', [], 'ARRAY'),
]
OUTDIR = 'build/m2c_sweep'
os.makedirs(OUTDIR + '/ok', exist_ok=True)
os.makedirs(OUTDIR + '/all', exist_ok=True)
CFLAGS = '-nodefaults -proc gekko -align powerpc -enum int -fp hardware -Cpp_exceptions off -RTTI off -str reuse -maxerrors 1 -nosyspath -i include -O4,p -inline auto'
CC = 'build/compilers/GC/2.7/mwcceppc.exe'

# split dtk asm into per-function chunks
RE_FN = re.compile(r'^\.fn (\S+?),')
RE_ADDR = re.compile(r'^# \.text:0x[0-9A-Fa-f]+ \| 0x([0-9A-Fa-f]+) \| size: 0x([0-9A-Fa-f]+)')
CHUNKS = []
for PATH in sorted(glob.glob('build/GFEP01/asm/auto_*text.s')):
  LINES = open(PATH).read().split('\n')
  i = 0
  while i < len(LINES):
    M = RE_ADDR.match(LINES[i])
    if M and i + 1 < len(LINES) and RE_FN.match(LINES[i + 1]):
      A, SZ = int(M.group(1), 16), int(M.group(2), 16)
      NAME = RE_FN.match(LINES[i + 1]).group(1)
      j = i + 1
      while j < len(LINES) and not LINES[j].startswith('.endfn'): j += 1
      if START <= A < END:
        CHUNKS.append((A, SZ, NAME, '\n'.join(LINES[i + 1:j + 1])))
      i = j
    i += 1

# stale asm files from earlier splits repeat functions; keep one copy of each
SEEN_NAMES = set(); UNIQUE = []
for C in CHUNKS:
  if C[2] not in SEEN_NAMES: SEEN_NAMES.add(C[2]); UNIQUE.append(C)
CHUNKS = UNIQUE

DOL = Dol('orig/GFEP01/sys/main.dol')

RE_PROTO = re.compile(r'^(.*?\b[A-Za-z_]\w*)\(([^;]*)\);(\s*/\* (?:extern|static) \*/)$', re.M)
def LOOSEN(CODE):
  # second attempt for compile errors: byte-addressed char pointers and unprototyped callees
  CODE = re.sub(r'\bvoid \*', 'char *', CODE)
  CODE = RE_PROTO.sub(lambda M: M.group(1) + '();' + M.group(3), CODE)
  return CODE

RE_UNK_EXTERN = re.compile(r'^extern M2C_UNK (lbl_[0-9A-F]{8});', re.M)
def ARRAYIFY(CODE):
  # externs addressed with lis/addi want array declarations: extern u8 lbl_X[]; and no &
  NAMES = RE_UNK_EXTERN.findall(CODE)
  for N in NAMES:
    CODE = CODE.replace('extern M2C_UNK %s;' % N, 'extern u8 %s[];' % N)
    CODE = re.sub(r'&' + N + r'\b', N, CODE)
  return CODE

PROTOS = ''
if os.environ.get('M2C_CONTEXT'):
  # m2c leaves out declarations it found in the context, so the compile needs them too
  PROTOS = ''.join(L for L in open(os.environ['M2C_CONTEXT']) if not L.startswith('typedef'))

RE_PROTO_NAME = re.compile(r'\b(fn_[0-9A-F]{8})\(')

def DECLARED(CODE):
  # context prototypes, minus names the draft already declares or defines (avoids clashes)
  OWN = set(re.findall(r'^[^/\n]*?\b(fn_[0-9A-F]{8})\(', CODE, re.M))
  OUT = []
  for L in PROTOS.splitlines(True):
    M = RE_PROTO_NAME.search(L)
    if M and M.group(1) not in OWN: OUT.append(L)
  return ''.join(OUT)

def COMPILE(TMP, CODE, EXTRA=''):
  if EXTRA == 'ARRAY':
    CODE = ARRAYIFY(CODE); EXTRA = ''
  if PROTOS: CODE = DECLARED(CODE) + CODE
  C = os.path.join(TMP, 'f.c'); open(C, 'w').write('#include "m2c/m2c_prelude.h"\n' + CODE)
  O = os.path.join(TMP, 'f.o')
  P = subprocess.run(['build/tools/wibo', CC] + shlex.split(CFLAGS + ' ' + EXTRA) + ['-c', C, '-o', O], capture_output=True, text=True, timeout=120)
  return O, P

def ONE(CH):
  if not RETRY:
    return ONE_VARIANT(CH, VARIANTS[0])
  BEST = None
  for V in VARIANTS[0 if os.environ.get('M2C_CONTEXT') else 1:]:
    R = ONE_VARIANT(CH, V)
    if R['status'] == 'match': return R
    if BEST is None or R.get('score', -1) > BEST.get('score', -1): BEST = R
  return BEST

def ONE_VARIANT(CH, VARIANT):
  A, SZ, NAME, ASM = CH
  LABEL, M2C_EXTRA, CC_EXTRA = VARIANT
  TMP = tempfile.mkdtemp(prefix='m2c_')
  try:
    S = os.path.join(TMP, 'f.s'); open(S, 'w').write('.text\n' + ASM + '\n')
    CTX = ['--context', os.environ['M2C_CONTEXT']] if os.environ.get('M2C_CONTEXT') else []
    P = subprocess.run(['python3', M2C, '--target', 'ppc-mwcc-c', '--valid-syntax'] + CTX + M2C_EXTRA + [S], capture_output=True, text=True, timeout=120)
    CODE = P.stdout
    if LABEL == 'default' and CODE.strip() and not P.returncode:
      open(os.path.join(OUTDIR, 'all', NAME + '.c'), 'w').write(CODE)
    if P.returncode or 'M2C_ERROR' in CODE or not CODE.strip():
      return dict(addr=A, name=NAME, size=SZ, status='m2c_error' if P.returncode or not CODE.strip() else 'm2c_partial')
    O, P = COMPILE(TMP, CODE, CC_EXTRA)
    if P.returncode:
      CODE = LOOSEN(CODE)
      O, P = COMPILE(TMP, CODE, CC_EXTRA)
    if P.returncode:
      return dict(addr=A, name=NAME, size=SZ, status='compile_error', err=(P.stdout + P.stderr)[-200:])
    E = Elf(O)
    for TI in E.sec_index('.text'):
      for F in E.funcs(TI):
        if F['name'] != NAME: continue
        CB, MK = masked(E.sec_bytes(TI), E.rels.get(TI, []), F['value'], F['size'])
        T = DOL.read(A, SZ)
        if F['size'] == SZ and equal_masked(bytes(CB), T, MK):
          open(os.path.join(OUTDIR, 'ok', NAME + '.c'), 'w').write(ARRAYIFY(CODE) if CC_EXTRA == 'ARRAY' else CODE)
          return dict(addr=A, name=NAME, size=SZ, status='match', variant=LABEL, cflags='' if CC_EXTRA == 'ARRAY' else CC_EXTRA)
        N = min(F['size'], SZ)
        W = sum(1 for k in range(0, N - 3, 4) if all((T[k + x] & MK[k + x]) == (CB[k + x] & MK[k + x]) for x in range(4)))
        return dict(addr=A, name=NAME, size=SZ, status='mismatch', got=F['size'], score=round(W * 4 * 100 / max(SZ, 1)))
    return dict(addr=A, name=NAME, size=SZ, status='no_function')
  except subprocess.TimeoutExpired:
    return dict(addr=A, name=NAME, size=SZ, status='timeout')
  finally:
    subprocess.run(['rm', '-rf', TMP])

PREV = {}
if RETRY:
  PREV = {R['name']: R for R in json.load(open(OUTDIR + '/results.json'))}
  CHUNKS = [C for C in CHUNKS if PREV.get(C[2], {}).get('status') in ('mismatch', 'compile_error')]
  print('retrying', len(CHUNKS), file=sys.stderr)
RES = []
with CF.ThreadPoolExecutor(JOBS) as EX:
  for i, R in enumerate(EX.map(ONE, CHUNKS)):
    RES.append(R)
    if i % 500 == 0: print(i, '/', len(CHUNKS), file=sys.stderr); sys.stderr.flush()
if RETRY:
  NEWM = sum(1 for R in RES if R['status'] == 'match')
  print('retry matched', NEWM, 'more', file=sys.stderr)
  for R in RES:
    if R['status'] == 'match' or R.get('score', -1) > PREV[R['name']].get('score', -1): PREV[R['name']] = R
  RES = list(PREV.values())
json.dump(RES, open(OUTDIR + '/results.json', 'w'), indent=0)
import collections
C = collections.Counter(R['status'] for R in RES)
B = collections.Counter()
for R in RES: B[R['status']] += R['size']
for K, V in C.most_common(): print('%-14s %5d funcs %8d bytes' % (K, V, B[K]))
