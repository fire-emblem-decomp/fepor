#!/usr/bin/env python3
# object identity gate for source clean-up: an edit passes when every touched unit's final object
# (after ninja's alias post-processing) equals its snapshot in section order, bytes, relocations with
# target names, symbols and the .comment marks. only compiler-numbered @N names are ignored
# usage: tools/unit_gate.py snapshot              (copy every built object to build/gate_snapshot/)
#        tools/unit_gate.py check [--name-map names.tsv] [<src.c> ...]
#                                               (rebuild those objects with ninja and compare, without a name every unit's)
#        tools/unit_gate.py diff <a.o> <b.o>       (compare two objects)
import csv, functools, sys, os, re, shutil, subprocess
from game_symbols import rename_identifier
from libsync.elfdol import Elf
from unit_paths import game_sources, old_names

SNAP = 'build/gate_snapshot'
OBJDIR = 'build/GFEP01'
SKIP = {'', '.symtab', '.strtab', '.shstrtab', '.comment', '.mwcats.text'}

def obj_of(SRC):
  return os.path.join(OBJDIR, os.path.splitext(SRC)[0] + '.o')

def snapshot_of(SRC):
  # the snapshot object of a source. one from before a rename holds it under an older name (docs/unit-names.tsv), wherever it lay
  O = os.path.join(SNAP, os.path.splitext(SRC)[0] + '.o')
  if os.path.exists(O): return O
  for OLD in older_names().get(SRC, []):
    if OLD in snapshot_files(): return snapshot_files()[OLD]
  return O

@functools.lru_cache(None)
def older_names():
  OUT = {}
  for OLD, NEW in old_names().items(): OUT.setdefault(NEW, []).append(OLD)
  return OUT

@functools.lru_cache(None)
def snapshot_files():
  return {os.path.splitext(F)[0]: os.path.join(D, F) for D, _, FS in os.walk(os.path.join(SNAP, 'src/game')) for F in FS if F.endswith('.o')}

def sinit(PATH):
  # what mwcc calls the static initialiser of a file
  return '__sinit_%s_c' % os.path.splitext(os.path.basename(PATH))[0]

def canon(PATH, NAMES=None):
  NAMES = NAMES or {}
  E = Elf(PATH)
  def symname(Y):
    if Y['type'] == 3: return '<sec %s>' % E.secs[Y['shndx']]['name']
    if Y['name'].startswith('@'): return '<@ %s+%#x>' % (E.secs[Y['shndx']]['name'] if Y['shndx'] < len(E.secs) else Y['shndx'], Y['value'])
    # a static inside a function has a number of the compiler behind its name
    NAME = re.sub(r'\$\d+$', '$', Y['name'])
    return rename_identifier(NAME, NAMES) if NAMES else NAME
  SECS = []
  for I, S in enumerate(E.secs):
    if S['name'] in SKIP or S['type'] in (2, 3, 4) or S['name'].startswith('.rela'): continue
    DATA = None if S['type'] == 8 else E.sec_bytes(I)
    RELS = sorted((OFF, TYP, symname(E.syms[SI]), ADD) for OFF, TYP, SI, ADD in E.rels.get(I, []))
    SECS.append((S['name'], S['type'], S['size'], S['align'], DATA, tuple(RELS)))
  SYMS = sorted((symname(Y), Y['bind'], Y['type'], E.secs[Y['shndx']]['name'] if 0 < Y['shndx'] < len(E.secs) else Y['shndx'], Y['value'], Y['size'])
                for Y in E.syms if Y['type'] not in (3, 4) and Y['name'] and not Y['name'].startswith('@'))
  return SECS, SYMS

def comment(PATH, NAMES=None):
  # the head of .comment and the mark of each symbol. mwcc orders the symbols by their first mention, so an include that moves changes the order
  E = Elf(PATH)
  OUT = []
  for I, S in enumerate(E.secs):
    if S['name'] != '.comment': continue
    B = E.sec_bytes(I)
    NAME = lambda Y: '' if Y['type'] == 4 else re.sub(r'\$\d+$', '$', '@' if Y['name'].startswith('@') else rename_identifier(Y['name'], NAMES or {}))
    OUT.append((B[:44], sorted((NAME(Y), B[44 + 8 * K:52 + 8 * K]) for K, Y in enumerate(E.syms)), B[44 + 8 * len(E.syms):]))
  return OUT

def compare(A, B, NAMES=None):
  SA, YA = canon(A, NAMES); SB, YB = canon(B)
  OUT = []
  if [S[:4] for S in SA] != [S[:4] for S in SB]:
    OUT.append('sections differ: %s vs %s' % ([S[:3] for S in SA], [S[:3] for S in SB]))
  else:
    for X, Y in zip(SA, SB):
      if X[4] != Y[4]:
        K = next(i for i in range(min(len(X[4]), len(Y[4]))) if X[4][i] != Y[4][i]) if X[4] and Y[4] else 0
        OUT.append('%s bytes differ at %#x' % (X[0], K))
      if X[5] != Y[5]:
        D = sorted(set(X[5]) ^ set(Y[5]))[:4]
        OUT.append('%s relocations differ: %s' % (X[0], D))
  if YA != YB:
    D = sorted(set(YA) ^ set(YB))[:6]
    OUT.append('symbols differ: %s' % D)
  # the linker drops an unforced object or keeps it by the marks in .comment
  if not OUT and comment(A, NAMES) != comment(B): OUT.append('.comment differs, a force_active mark moved')
  return OUT

def main():
  if sys.argv[1] == 'snapshot':
    if os.path.exists(SNAP): shutil.rmtree(SNAP)
    N = 0
    for R, _, FS in os.walk(os.path.join(OBJDIR, 'src')):
      for F in FS:
        if F.endswith('.o'):
          P = os.path.join(R, F); Q = os.path.join(SNAP, os.path.relpath(P, OBJDIR))
          os.makedirs(os.path.dirname(Q), exist_ok=True); shutil.copy2(P, Q); N += 1
    print('snapshot', N, 'objects')
  elif sys.argv[1] == 'diff':
    D = compare(sys.argv[2], sys.argv[3]); print('IDENTICAL' if not D else '\n'.join(D)); sys.exit(1 if D else 0)
  elif sys.argv[1] == 'check':
    # each object is compiled into a private dir with its exact ninja command, so several workers can
    # check at once without running ninja on the shared build dir
    TMP = os.path.join('build', 'gate_tmp', str(os.getpid()))
    ARGS = sys.argv[2:]
    NAMES = {}
    if ARGS and ARGS[0] == '--name-map':
      with open(ARGS[1], newline='') as FILE:
        ROWS = list(csv.DictReader(FILE, delimiter='	'))
      NAMES = {R['current']: R['proposed'] for R in ROWS}
      if len(ROWS) != len(NAMES) or len(NAMES) != len(set(NAMES.values())):
        sys.exit('name map must be one to one')
      ARGS = ARGS[2:]
    BAD = 0
    for S in ARGS or game_sources():
      O = obj_of(S); BASE = os.path.splitext(O)[0]
      SNAPO = snapshot_of(S)
      if not os.path.exists(SNAPO): print('NEW  %s: no snapshot' % S); BAD += 1; continue
      CMD = subprocess.run(['ninja', '-t', 'commands', O], capture_output=True, text=True).stdout.strip().splitlines()
      if not CMD: print('FAIL %s: no ninja command' % S); BAD += 1; continue
      if os.path.exists(TMP): shutil.rmtree(TMP)
      os.makedirs(TMP)
      C = CMD[-1].replace(BASE + '.', os.path.join(TMP, os.path.basename(BASE)) + '.').replace('-o ' + os.path.dirname(O) + ' ', '-o ' + TMP + ' ')
      C = re.sub(r'&& "?[^&]*transform_dep\.py"?[^&]*', '', C)
      R = subprocess.run(C, shell=True, capture_output=True, text=True)
      NEWO = os.path.join(TMP, os.path.basename(O))
      if R.returncode or not os.path.exists(NEWO):
        print('FAIL %s: %s' % (S, (R.stdout + R.stderr).strip()[-400:])); BAD += 1; continue
      D = compare(SNAPO, NEWO, {**NAMES, sinit(SNAPO): sinit(O)} if sinit(SNAPO) != sinit(O) else NAMES)
      print(('OK   %s' % S) if not D else ('DIFF %s: %s' % (S, '; '.join(D))))
      BAD += bool(D)
    if os.path.exists(TMP): shutil.rmtree(TMP)
    sys.exit(1 if BAD else 0)

if __name__ == '__main__':
  main()
