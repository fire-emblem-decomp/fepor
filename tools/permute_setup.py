#!/usr/bin/env python3
# set up a decomp-permuter directory for one function: build/permute/<fn>/ with base.c (preprocessed,
# other functions stripped), target.o (the original asm assembled with gc-wii binutils), compile.sh
# (mwcc gc/2.7 through wibo, same flags as try_func.py) and settings.toml
# usage: tools/permute_setup.py <fn> <file.c>
#        tools/permute_setup.py <fn> <file.c> --apply <output dir>   (writes build/drafts/<fn>.c from <file.c>
#        with the function replaced by the permuter's version, and removes <file.c> if it was in fail/;
#        on a mismatch build/drafts/<fn>.c is restored to what it held before)
#   then: PATH=build/binutils:$PATH ~/git/decomp-permuter/.venv/bin/python ~/git/decomp-permuter/permuter.py build/permute/<fn> -j8
import sys, os, re, glob, subprocess

PERMUTER = os.path.expanduser('~/git/decomp-permuter')
NAME, SRC = sys.argv[1], sys.argv[2]
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

def fn_span(TEXT):
  # start and end offsets of the function's definition: header line through its closing brace
  M = re.search(r'^[^\n;#/]*\b%s\s*\([^;{]*\)\s*\{' % re.escape(NAME), TEXT, re.M)
  if not M: sys.exit('definition of %s not found' % NAME)
  DEPTH = 0
  for I in range(M.end() - 1, len(TEXT)):
    DEPTH += {'{': 1, '}': -1}.get(TEXT[I], 0)
    if DEPTH == 0: return M.start(), I + 1
  sys.exit('unbalanced braces in ' + NAME)

if '--apply' in sys.argv:
  NEW = open(os.path.join(sys.argv[sys.argv.index('--apply') + 1], 'source.c')).read()
  ORIG = open(SRC).read()
  # drop a fail note on line 1; the result goes through try_func again before integration
  if ORIG.startswith('//') and 'fail' in SRC: ORIG = ORIG.split('\n', 1)[1]
  A, B = fn_span(ORIG); C, E = fn_span(NEW)
  OUT = os.path.join(ROOT, 'build/drafts', NAME + '.c')
  PREV = open(OUT).read() if os.path.exists(OUT) else None
  open(OUT, 'w').write(ORIG[:A] + NEW[C:E] + ORIG[B:])
  R = subprocess.run(['python3', os.path.join(ROOT, 'tools/try_func.py'), NAME, OUT], capture_output=True, text=True, cwd=ROOT)
  if not R.stdout.startswith('MATCH'):
    # the permuter can also change declarations (e.g. making an extern volatile), which splicing the
    # function body drops. fall back to its whole preprocessed source
    open(OUT, 'w').write('// permuter output, preprocessed; declarations differ from ' + os.path.basename(SRC) + '\n' + NEW)
    R = subprocess.run(['python3', os.path.join(ROOT, 'tools/try_func.py'), NAME, OUT], capture_output=True, text=True, cwd=ROOT)
  print(R.stdout.splitlines()[0] if R.stdout else R.stderr)
  if R.stdout.startswith('MATCH') and os.path.abspath(SRC) != OUT and '/fail/' in os.path.abspath(SRC): os.remove(SRC)
  elif not R.stdout.startswith('MATCH'):
    # put back whatever was there (often <file.c> itself), so a failed apply never loses a draft
    if PREV is None: os.remove(OUT)
    else: open(OUT, 'w').write(PREV)
  sys.exit()
D = os.path.join(ROOT, 'build/permute', NAME)
os.makedirs(D, exist_ok=True)
AS = os.path.join(ROOT, 'build/binutils/powerpc-eabi-as')

# original asm for the function from dtk's output
ORIG = None
for P in glob.glob(os.path.join(ROOT, 'build/GFEP01/asm/**/*.s'), recursive=True):
  T = open(P).read()
  M = re.search(r'^\.fn ' + re.escape(NAME) + r',.*?^\.endfn ' + re.escape(NAME) + r'$', T, re.M | re.S)
  if M:
    ORIG = M.group(0); break
if ORIG is None: sys.exit('function not found in build/GFEP01/asm: ' + NAME)
# jump tables live in .data and aren't part of the function's text, so they stay external
open(os.path.join(D, 'target.s'), 'w').write('.include "macros.inc"\n.section .text, "ax"\n' + ORIG + '\n')
subprocess.run([AS, '-mgekko', '-I', os.path.join(ROOT, 'build/GFEP01/include'), '-o', os.path.join(D, 'target.o'), os.path.join(D, 'target.s')], check=True)

# preprocess for pycparser: mwcc pragmas stay as lines, gcc keywords become no-ops
C = subprocess.run(['cpp', '-P', '-undef', '-I', os.path.join(ROOT, 'include'), '-D__MWERKS__=1', '-D__attribute__(x)=', '-D__declspec(x)=', SRC],
                   capture_output=True, text=True, check=True).stdout
open(os.path.join(D, 'base.c'), 'w').write(C)
# keep the target and every inline helper (they're inlined, so they never reach the object and the
# target's shape depends on them); other function bodies become prototypes, as strip_other_fns.py does
def strip(TEXT):
  OUT = []; REST = TEXT
  RE = re.compile(r'^.*\s+\**(\w+)\(.*\)\s*?{', re.M)
  while True:
    M = RE.search(REST)
    if not M: OUT.append(REST); break
    DEPTH = 0
    for I in range(M.end() - 1, len(REST)):
      DEPTH += {'{': 1, '}': -1}.get(REST[I], 0)
      if DEPTH == 0: break
    HEAD = REST[M.start():M.end()]
    if M.group(1) == NAME or M.group(1).startswith('PERM') or re.search(r'\binline\b', HEAD):
      OUT.append(REST[:I + 1])
    else:
      OUT.append(REST[:M.end() - 1].rstrip() + ';')
    REST = REST[I + 1:]
  return ''.join(OUT)
open(os.path.join(D, 'base.c'), 'w').write(strip(C))

open(os.path.join(D, 'compile.sh'), 'w').write('''#!/bin/bash
# invoked by the permuter as: compile.sh input.c -o output.o
cd %s
exec build/tools/wibo build/compilers/GC/2.7/mwcceppc.exe -nodefaults -proc gekko -align powerpc -enum int \\
  -fp hardware -Cpp_exceptions off -RTTI off -str reuse -maxerrors 1 -nosyspath -i include -fp_contract on \\
  -O4,p -inline auto -c "$1" -o "$3"
''' % ROOT)
os.chmod(os.path.join(D, 'compile.sh'), 0o755)
open(os.path.join(D, 'settings.toml'), 'w').write('func_name = "%s"\ncompiler_type = "mwcc"\n' % NAME)
print(D)
