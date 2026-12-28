#!/usr/bin/env python3
# write a compilable m2c first draft for one function
# finds the asm, runs m2c with build/m2c_context.h (falls back to no context on error), then adds the
# prelude include and the context prototypes for every callee m2c used but didn't declare
# switches: dtk's jump tables point at fn+offset with no label there, so the function and its tables are
# copied to a temp dir with labels added, which lets m2c write the switch instead of failing
# usage: tools/m2c_draft.py <fn_name> [out.c] [-f]
#   out.c defaults to build/drafts/<fn_name>.c; an existing file is kept unless -f is given
#   m2c path comes from $M2C, default ~/git/m2c/m2c.py
import sys, os, re, glob, shutil, subprocess, tempfile

ARGS = [A for A in sys.argv[1:] if A != '-f']
FORCE = '-f' in sys.argv[1:]
if not ARGS: sys.exit(__doc__ or 'usage: tools/m2c_draft.py <fn_name> [out.c] [-f]')
NAME = ARGS[0]
OUT = ARGS[1] if len(ARGS) > 1 else 'build/drafts/%s.c' % NAME
M2C = os.environ.get('M2C', os.path.expanduser('~/git/m2c/m2c.py'))
CTX = 'build/m2c_context.h'
if os.path.exists(OUT) and not FORCE: sys.exit('%s exists, pass -f to overwrite' % OUT)

# asm file: prefer dtk's auto_* split, newest first
TEXTS = {}
for P in glob.glob('build/GFEP01/asm/**/*.s', recursive=True):
  with open(P) as FH: TEXTS[P] = FH.read()
HITS = [P for P, T in TEXTS.items() if re.search(r'^\.fn ' + re.escape(NAME) + r',', T, re.M)]
if not HITS: sys.exit('function not found in build/GFEP01/asm: ' + NAME)
HITS.sort(key=lambda P: (os.path.basename(P).startswith('auto_'), os.path.getmtime(P)), reverse=True)
ASM = HITS[0]
INPUTS = [ASM]

FN = re.search(r'^\.fn ' + re.escape(NAME) + r',.*?^\.endfn ' + re.escape(NAME) + r'$', TEXTS[ASM], re.M | re.S).group(0)
JTS = sorted(set(re.findall(r'\b(jumptable_[0-9A-F]{8})@', FN)))
if JTS:
  TMP = tempfile.mkdtemp(prefix='m2cdraft_')
  TABLES = ''
  for J in JTS:
    PAT = r'^\.obj ' + J + r',.*?^\.endobj ' + J + r'$'
    M = next((re.search(PAT, T, re.M | re.S) for T in TEXTS.values() if re.search(PAT, T, re.M | re.S)), None)
    if not M: continue
    TABLES += re.sub(r'\b' + re.escape(NAME) + r'\+0x([0-9A-Fa-f]+)', lambda X: '.L_%08X' % (int(FN.split('/* ', 1)[1][:8], 16) + int(X.group(1), 16)), M.group(0)) + '\n'
  TARGETS = set(re.findall(r'\.L_([0-9A-F]{8})', TABLES)) - set(re.findall(r'^\.L_([0-9A-F]{8}):', FN, re.M))
  FN2 = re.sub(r'^(/\* ([0-9A-F]{8}) )', lambda M: ('.L_%s:\n' % M.group(2) if M.group(2) in TARGETS else '') + M.group(1), FN, flags=re.M)
  with open(os.path.join(TMP, 'fn.s'), 'w') as FH: FH.write('.include "macros.inc"\n.section .text, "ax"\n' + FN2 + '\n')
  with open(os.path.join(TMP, 'jt.s'), 'w') as FH: FH.write('.section .data\n' + TABLES)
  INPUTS = [os.path.join(TMP, 'fn.s'), os.path.join(TMP, 'jt.s')]

def RUN(USE_CTX):
  CMD = ['python3', M2C, '--target', 'ppc-mwcc-c', '--valid-syntax']
  if USE_CTX: CMD += ['--context', CTX]
  return subprocess.run(CMD + ['-f', NAME] + INPUTS, capture_output=True, text=True)

USE_CTX = os.path.exists(CTX)
P = RUN(USE_CTX)
if P.returncode and USE_CTX:
  print('m2c failed with context, retrying without: ' + (P.stderr.strip().split('\n') or [''])[-1][:200], file=sys.stderr)
  USE_CTX = False
  P = RUN(False)
# m2c reports decompilation failures (missing jump tables...) on stdout
if JTS: shutil.rmtree(TMP, ignore_errors=True)
if P.returncode: sys.exit('m2c failed:\n' + (P.stdout + P.stderr).strip()[-2000:])
BODY = P.stdout

# m2c leaves out prototypes for functions it found in the context (called or passed as pointers),
# so copy them back in
PROTOS = []
if USE_CTX:
  # pointer params become void * so m2c's M2C_UNK externs (s32) still convert; return types stay
  def LOOSE(PROTO):
    HEAD, PL = PROTO.split('(', 1)
    PL = re.sub(r'[^,()]*\*\s*(\w+)?(?=\s*[,)])', lambda M: ' void *' + (M.group(1) or ''), PL)
    return HEAD + '(' + PL.lstrip()
  CTXP = {}
  for L in open(CTX):
    M = re.match(r'^[^(]*?\b(\w+)\(.*\);$', L.strip())
    if M: CTXP[M.group(1)] = L.strip()
  DECLARED = set(re.findall(r'^[^\s{}#/][^;{:=]*?\b(\w+)\s*\([^;{]*\);', BODY, re.M))
  for C in dict.fromkeys(re.findall(r'\b([A-Za-z_]\w*)\b', BODY)):
    if C != NAME and C not in DECLARED and C in CTXP:
      # library declarations keep their verified pointer qualifiers.
      PROTOS.append(LOOSE(CTXP[C]) if re.fullmatch(r'fn_[0-9A-F]{8}', C) else CTXP[C])

os.makedirs(os.path.dirname(OUT) or '.', exist_ok=True)
with open(OUT, 'w') as FH:
  FH.write('#include "m2c/m2c_prelude.h"\n')
  if PROTOS: FH.write('\n'.join(PROTOS) + '\n')
  FH.write(BODY)
print('%s: %s, %d prototypes from context%s%s' % (OUT, os.path.basename(ASM), len(PROTOS), '' if USE_CTX else ' (no context)',
  ', %d jump table(s)' % len(JTS) if JTS else ''))
