#!/usr/bin/env python3
"""symbolise and merge game-function coverage from the port.

a coverage exe (FEPOR_COVERAGE_BUILD=1 tools/port_build.sh) writes one `rva<TAB>symbol` file per run when
FEPOR_COVERAGE=<path> is set. this script reads the link map beside that exe, so each recorded function keeps its
object file (unit), merges any number of runs and reports, per unit, the functions in it, the ones that ran and the
names that never did.

usage: tools/port_coverage.py --map fepor.map --out DIR [--src src/game] [--symbols config/GFEP01/symbols.txt] RUN...
  RUN is a coverage .tsv or a directory searched for coverage.tsv files (a replay results dir)
writes in DIR: functions.tsv (one row per game function), units.tsv, never.txt, runs.tsv, libs.tsv, builtins.tsv, procs.tsv (process scripts and the runs whose stdout.log shows them starting) and refs.tsv
  refs.tsv lists, for every function that never ran, the functions and tables in the sources that name it
"""
import argparse
import collections
import os
import re
import subprocess
import sys

MAP_ROW = re.compile(r'^\s*([0-9a-f]{4}):([0-9a-f]{8})\s+(\S+)\s+([0-9a-f]{16})\s+(f\s+i|f|i|)\s+(\S+)\s*$', re.I)
SYM_ROW = re.compile(r'^(\S+) = \.text:0x([0-9A-F]+); // type:function size:0x([0-9A-F]+)')


def read_map(PATH):
  """functions of the map: list of dict(rva, name, obj, inline)"""
  BASE = None
  ROWS = []
  for LINE in open(PATH, errors='replace'):
    if BASE is None:
      M = re.match(r'\s*Preferred load address is ([0-9a-f]+)', LINE)
      if M:
        BASE = int(M.group(1), 16)
      continue
    M = MAP_ROW.match(LINE)
    if not M or not M.group(5).startswith('f'):
      continue
    ROWS.append(dict(rva=int(M.group(4), 16) - BASE, name=M.group(3), obj=M.group(6), inline='i' in M.group(5)))
  if BASE is None:
    sys.exit('port_coverage: %s has no preferred load address' % PATH)
  ROWS.sort(key=lambda R: R['rva'])
  for I, R in enumerate(ROWS):
    R['span'] = (ROWS[I + 1]['rva'] - R['rva']) if I + 1 < len(ROWS) else 0
  return ROWS


# compiler-made exception funclets and thunks sit in the map as functions but are never entered on their own
FUNCLET = re.compile(r'^\??(dtor|catch|filt|fin|try_end)\$|^\$|^__catch\$|^__unwind\$|^__ehhandler\$|^\?\?_[CGEFRS]|^\?\?__[EF]')


def demangle(NAMES):
  """readable names for the msvc-mangled ones, through llvm-undname"""
  OUT = {}
  MANGLED = sorted({N for N in NAMES if N.startswith('?')})
  for I in range(0, len(MANGLED), 200):
    CHUNK = MANGLED[I:I + 200]
    try:
      RES = subprocess.run(['llvm-undname'] + CHUNK, capture_output=True, text=True, check=False).stdout.split('\n')
    except OSError:
      return OUT
    # llvm-undname prints the mangled name, then its demangling, or nothing useful when it fails
    KNOWN = set(CHUNK)
    for J, LINE in enumerate(RES[:-1]):
      if LINE in KNOWN and RES[J + 1] not in KNOWN and RES[J + 1] and not RES[J + 1].startswith('error'):
        SHORT = re.search(r'((?:[\w$]+::)*~?[\w$]+)\(', RES[J + 1])
        OUT[LINE] = SHORT.group(1) if SHORT else RES[J + 1]
  return OUT


def game_stems(SRC):
  """unit stem -> its source, in whatever folder. a map file names objects without their folder, and no two units share a name"""
  return {os.path.splitext(F)[0]: os.path.join(D, F) for D, _, FS in os.walk(SRC) for F in FS if F.endswith('.c')}


def musyx_stems(PATH):
  OUT = set()
  for D, _, FS in os.walk(PATH):
    OUT |= {os.path.splitext(F)[0] for F in FS if F.endswith('.c')}
  return OUT - {'dsp_import'}


def unit_of(OBJ, STEMS, MUSYX=()):
  """unit stem for an object of the game library, else None"""
  M = re.match(r'fepor_game:(.+)\.(c|cpp)\.obj$', OBJ)
  if M and M.group(1) in STEMS:
    return M.group(1)
  if M and M.group(1) in MUSYX:
    return 'musyx:' + M.group(1)
  return None


def read_runs(ARGS):
  FILES = []
  for A in ARGS:
    if os.path.isdir(A):
      for D, _, FS in os.walk(A):
        FILES += [os.path.join(D, F) for F in FS if F == 'coverage.tsv']
    else:
      FILES.append(A)
  RUNS = {}
  for F in sorted(set(FILES), key=lambda X: (os.path.getmtime(X), X)):
    ROWS = set()
    with open(F, errors='replace') as FH:
      next(FH, None)
      for LINE in FH:
        P = LINE.rstrip('\n').split('\t')
        if len(P) >= 2 and re.fullmatch(r'[0-9a-f]+', P[0]):
          ROWS.add(int(P[0], 16))
    if ROWS:
      RUNS[os.path.basename(os.path.dirname(os.path.abspath(F))) if os.path.basename(F) == 'coverage.tsv' else F] = ROWS
  return RUNS


def read_symbols(PATH):
  OUT = {}
  if not os.path.exists(PATH):
    return OUT
  for LINE in open(PATH):
    M = SYM_ROW.match(LINE)
    if M:
      OUT[M.group(1)] = (int(M.group(2), 16), int(M.group(3), 16))
  return OUT


def strip_c(TEXT):
  """blank comments and string or char literals but keep the layout"""
  OUT = []
  I = 0
  N = len(TEXT)
  while I < N:
    C = TEXT[I]
    if C == '/' and I + 1 < N and TEXT[I + 1] == '/':
      J = TEXT.find('\n', I)
      J = N if J < 0 else J
      OUT.append(' ' * (J - I))
      I = J
    elif C == '/' and I + 1 < N and TEXT[I + 1] == '*':
      J = TEXT.find('*/', I + 2)
      J = N if J < 0 else J + 2
      OUT.append(re.sub(r'[^\n]', ' ', TEXT[I:J]))
      I = J
    elif C in '"\'':
      J = I + 1
      while J < N and TEXT[J] != C:
        J += 2 if TEXT[J] == '\\' else 1
      J = min(J + 1, N)
      OUT.append(C + ' ' * (J - I - 2) + C if J - I >= 2 else C)
      I = J
    else:
      OUT.append(C)
      I += 1
  return ''.join(OUT)


IDENT = re.compile(r'[A-Za-z_][A-Za-z0-9_]*')
# what the msvc port build defines, enough to pick the live side of the #ifdef pairs in the game sources
DEFINED = {'PORT_AURORA', 'FEPOR_RUNTIME', 'VERSION_GFEP01', '_MSC_VER', '_WIN32', '_M_X64', 'NDEBUG', 'TARGET_PC', 'AURORA',
           'VERSION', 'BUILD_VERSION', '__STDC__', '_USE_MATH_DEFINES'}


def cond_true(EXPR):
  EXPR = re.sub(r'defined\s*\(?\s*(\w+)\s*\)?', lambda M: '1' if M.group(1) in DEFINED else '0', EXPR)
  EXPR = IDENT.sub(lambda M: '1' if M.group(0) in DEFINED else '0', EXPR)
  EXPR = EXPR.replace('&&', ' and ').replace('||', ' or ')
  EXPR = re.sub(r'!(?!=)', ' not ', EXPR)
  try:
    return bool(eval(EXPR, {'__builtins__': {}}, {}))
  except Exception:
    return True


def live_lines(TEXT):
  """blank the lines the port build does not compile, following #if, #ifdef, #else, #elif and #endif"""
  OUT = []
  STACK = []
  for LINE in TEXT.split('\n'):
    M = re.match(r'\s*#\s*(ifdef|ifndef|if|elif|else|endif)\b(.*)', LINE)
    if M:
      KW, REST = M.group(1), M.group(2)
      if KW == 'ifdef':
        C = REST.strip() in DEFINED
        STACK.append([C, C])
      elif KW == 'ifndef':
        C = REST.strip() not in DEFINED
        STACK.append([C, C])
      elif KW == 'if':
        C = cond_true(REST)
        STACK.append([C, C])
      elif KW == 'elif' and STACK:
        C = (not STACK[-1][1]) and cond_true(REST)
        STACK[-1] = [C, STACK[-1][1] or C]
      elif KW == 'else' and STACK:
        STACK[-1] = [not STACK[-1][1], True]
      elif KW == 'endif' and STACK:
        STACK.pop()
      OUT.append(LINE if all(X[0] for X in STACK) or KW in ('endif',) else ' ' * len(LINE))
      continue
    OUT.append(LINE if all(X[0] for X in STACK) else ' ' * len(LINE))
  return '\n'.join(OUT)


MACRO = re.compile(r'^(PORT_|__|M2C_|sizeof$|if$|while$|for$|switch$)')
TRANSPARENT = re.compile(r'(\bextern\s*"\s*"\s*$|\b(class|struct|union|namespace)\b[^=;()]*$)')
PROC_NAME = re.compile(r'0x0*2003,\s*\(ProcWord\)\(?\s*(?:"([^"]+)"|&?(STRING_AT_[0-9A-F]+)\(\s*(0x[0-9A-Fa-f]+)|&?lbl_([0-9A-F]{8})\b)')


class Dol:
  """string reader over the original main.dol, to name process scripts whose name is a pool address"""

  def __init__(self, PATH):
    self.secs = []
    if PATH and os.path.exists(PATH):
      self.data = open(PATH, 'rb').read()
      for I in range(18):
        OFF, ADDR, SIZE = (int.from_bytes(self.data[O + 4 * I:O + 4 * I + 4], 'big') for O in (0, 0x48, 0x90))
        if SIZE:
          self.secs.append((ADDR, OFF, SIZE))

  def string(self, ADDR):
    for A, OFF, SIZE in self.secs:
      if A <= ADDR < A + SIZE:
        END = self.data.find(b'\0', OFF + ADDR - A)
        TXT = self.data[OFF + ADDR - A:END].decode('latin-1')
        return TXT if TXT.isprintable() and TXT else None
    return None


DOL = Dol(None)


def proc_name(RAW_SEG):
  M = PROC_NAME.search(RAW_SEG)
  if not M:
    return None
  if M.group(1):
    return M.group(1)
  if M.group(2):
    return DOL.string(int(M.group(2)[len('STRING_AT_'):], 16) + int(M.group(3), 16))
  return DOL.string(int(M.group(4), 16))


def func_name(HEAD):
  """name of the function a definition head declares, or None when the head is not one"""
  TAIL = HEAD.rstrip()
  if not TAIL.endswith(')') and not re.search(r'\)\s*(const|\w+)$', TAIL):
    return None
  if TAIL.endswith('=') or re.search(r'\b(struct|union|enum|class|namespace)\s*\w*$', TAIL):
    return None
  for M in re.finditer(r'([A-Za-z_][\w:~]*)\s*\(', HEAD):
    if not MACRO.match(M.group(1)):
      return M.group(1)
  return None


def source_refs(STEMS, NAMES):
  """name -> set of 'function F in unit' or 'table T[process] in unit' that mention it, from a brace scan of each
  source. also returns function -> its first string literals"""
  REFS = collections.defaultdict(set)
  STRINGS = {}
  for STEM in sorted(STEMS):
    RAW = open(STEMS[STEM], errors='replace').read()
    TEXT = live_lines(strip_c(RAW))
    DEPTH = 0
    START = 0
    BODY_START = 0
    HEAD = ''
    I = 0
    N = len(TEXT)
    while I < N:
      C = TEXT[I]
      if C == '#' and (I == 0 or TEXT[I - 1] == '\n'):
        J = I
        while J < N and not (TEXT[J] == '\n' and TEXT[J - 1] != '\\'):
          J += 1
        I = J
        if DEPTH == 0:
          START = I
        continue
      if C == '{' and DEPTH == 0 and TRANSPARENT.search(TEXT[START:I]):
        # extern "C" blocks, namespaces and class bodies only wrap the definitions the scan is after. their closing
        # brace is often a PORT_C_END macro, so a brace that closes nothing is skipped instead of counted
        START = I + 1
      elif C == '}' and DEPTH == 0:
        START = I + 1
      elif C == '{':
        if DEPTH == 0:
          HEAD = TEXT[START:I]
          BODY_START = I
        DEPTH += 1
      elif C == '}':
        DEPTH -= 1
        if DEPTH == 0:
          BODY = TEXT[BODY_START:I]
          FN = func_name(HEAD)
          if FN:
            for W in set(IDENT.findall(BODY)):
              if W != FN and W in NAMES:
                REFS[W].add('function %s in %s' % (FN, STEM))
            if FN in NAMES:
              LITS = re.findall(r'"([^"\\\n]{3,40})"', RAW[BODY_START:I])
              STRINGS[FN] = ' | '.join(LITS[:3])
          else:
            LABEL = (IDENT.findall(HEAD.split('=')[0]) or ['?'])[-1]
            PN = proc_name(RAW[START:I + 1])
            OWNER = 'table %s%s' % (LABEL, '[%s]' % PN if PN else '')
            for W in set(IDENT.findall(HEAD + BODY)):
              if W in NAMES:
                REFS[W].add('%s in %s' % (OWNER, STEM))
          START = I + 1
      elif C == ';' and DEPTH == 0:
        SEG = TEXT[START:I]
        if '=' in SEG:
          OWNER = 'table %s' % (IDENT.findall(SEG.split('=')[0]) or ['?'])[-1]
          for W in set(IDENT.findall(SEG.split('=', 1)[1])):
            if W in NAMES:
              REFS[W].add('%s in %s' % (OWNER, STEM))
        START = I + 1
        HEAD = ''
      I += 1
  return REFS, STRINGS


def asm_refs(ASM_DIR, NAMES, REFS):
  """function pointers still held by dtk assembly data (.4byte fn_X inside an .obj block)"""
  if not ASM_DIR or not os.path.isdir(ASM_DIR):
    return
  for F in sorted(os.listdir(ASM_DIR)):
    if not F.endswith('.s'):
      continue
    OBJ = '?'
    for LINE in open(os.path.join(ASM_DIR, F), errors='replace'):
      if LINE.startswith('.obj '):
        OBJ = LINE.split()[1].rstrip(',')
      elif '.4byte' in LINE:
        for W in IDENT.findall(LINE):
          if W in NAMES:
            REFS[W].add('table %s in asm:%s' % (OBJ, F[:-2]))


BUILTIN = re.compile(r'VmAddBuiltin\(\s*"([^"]+)"\s*,\s*\(sptr\)\s*(\w+)\s*,\s*(\d+)')


def builtins(STEMS):
  """event script builtins as the game registers them: function -> (script name, argument count)"""
  OUT = {}
  for STEM in sorted(STEMS):
    for M in BUILTIN.finditer(open(STEMS[STEM], errors='replace').read()):
      OUT[M.group(2)] = (M.group(1), M.group(3))
  return OUT


PROC_TABLE = re.compile(r'\b(lbl_[0-9A-F]{8})\s*\[[^\]]*\]\s*=\s*\{(?=\s*0x0*2003\b)')
PROC_START = re.compile(r'proc start frame \d+ (lbl_[0-9A-F]{8})')


def proc_tables(STEMS):
  """process script tables with a name, as label -> (name, unit)"""
  OUT = {}
  for STEM in sorted(STEMS):
    RAW = open(STEMS[STEM], errors='replace').read()
    for M in PROC_TABLE.finditer(RAW):
      NAME = proc_name(RAW[M.end():M.end() + 400])
      if NAME:
        OUT[M.group(1)] = (NAME, STEM)
  return OUT


def started_procs(RUNS):
  """label -> number of runs whose stdout.log shows the process script starting"""
  OUT = collections.Counter()
  for PATH in RUNS:
    if not os.path.isdir(PATH):
      continue
    for D, _, FS in os.walk(PATH):
      if 'stdout.log' in FS:
        TEXT = open(os.path.join(D, 'stdout.log'), errors='replace').read()
        for LABEL in set(PROC_START.findall(TEXT)):
          OUT[LABEL] += 1
  return OUT


def main():
  AP = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
  AP.add_argument('--map', required=True)
  AP.add_argument('--out', required=True)
  AP.add_argument('--src', default='src/game')
  AP.add_argument('--symbols', default='config/GFEP01/symbols.txt')
  AP.add_argument('--musyx', default='libs/musyx/src/musyx/runtime', help='musyx sources, reported apart in libs.tsv')
  AP.add_argument('--dol', default='orig/GFEP01/sys/main.dol', help='original dol, names process scripts by pool string')
  AP.add_argument('--asm', default='build/GFEP01/asm', help='dtk assembly that still holds data tables')
  AP.add_argument('--no-refs', action='store_true')
  AP.add_argument('runs', nargs='+')
  A = AP.parse_args()

  global DOL
  DOL = Dol(A.dol)
  ROWS = read_map(A.map)
  STEMS = game_stems(A.src)
  MSTEMS = musyx_stems(A.musyx) if os.path.isdir(A.musyx) else set()
  RUNS = read_runs(A.runs)
  if not RUNS:
    sys.exit('port_coverage: no coverage rows found in %s' % ' '.join(A.runs))
  SYMS = read_symbols(A.symbols)

  FUNCS = []
  BY_RVA = {}
  for R in ROWS:
    UNIT = unit_of(R['obj'], STEMS, MSTEMS)
    if UNIT is None or FUNCLET.search(R['name']) or '@std@@' in R['name']:
      continue
    R['unit'] = UNIT
    R['size'] = SYMS.get(R['name'], (0, 0))[1] or R['span']
    R['count'] = 0
    FUNCS.append(R)
    BY_RVA[R['rva']] = R
  # one rva can carry a function in more than one unit when the linker folds them, the first row keeps it
  SEEN = set()
  for NAME, RVAS in RUNS.items():
    HIT = set()
    for RVA in RVAS:
      R = BY_RVA.get(RVA)
      if R is not None:
        HIT.add(RVA)
    for RVA in HIT:
      BY_RVA[RVA]['count'] += 1
    SEEN |= HIT
  os.makedirs(A.out, exist_ok=True)
  LIBS = [F for F in FUNCS if F['unit'].startswith('musyx:') and not F['inline']]
  FUNCS = [F for F in FUNCS if not F['unit'].startswith('musyx:')]
  with open(os.path.join(A.out, 'libs.tsv'), 'w') as FH:
    FH.write('unit\tname\tsize\truns\n')
    for F in LIBS:
      FH.write('%s\t%s\t%d\t%d\n' % (F['unit'], F['name'], F['size'], F['count']))
  DM = demangle(F['name'] for F in FUNCS)
  for F in FUNCS:
    F['show'] = DM.get(F['name'], F['name'])
    F['orig'] = int(F['show'] in SYMS)
    # port helpers are the host's address and byte-order accessors and the seed functions that order literals
    F['port'] = int(not F['orig'] and bool(re.match(r'(port_|SEED_|PORT_)', F['show'].split('::')[-1])))
  REAL = [F for F in FUNCS if not F['inline'] and not F['port']]
  with open(os.path.join(A.out, 'functions.tsv'), 'w') as FH:
    FH.write('unit\tname\trva\tsize\tinline\truns\torig\tport\n')
    for F in FUNCS:
      FH.write('%s\t%s\t%x\t%d\t%d\t%d\t%d\t%d\n' % (F['unit'], F['show'], F['rva'], F['size'], int(F['inline']), F['count'], F['orig'], F['port']))
  PER = collections.OrderedDict()
  for F in REAL:
    U = PER.setdefault(F['unit'], dict(total=0, ran=0, never=[], orig=0, orig_ran=0))
    U['total'] += 1
    U['orig'] += F['orig']
    if F['count']:
      U['ran'] += 1
      U['orig_ran'] += F['orig']
    else:
      U['never'].append(F['show'].replace(' ', '_'))
  with open(os.path.join(A.out, 'units.tsv'), 'w') as FH:
    FH.write('unit\tfunctions\texecuted\tnever\tdol_functions\tdol_executed\tnever_names\n')
    for UNIT, U in sorted(PER.items()):
      FH.write('%s\t%d\t%d\t%d\t%d\t%d\t%s\n' % (UNIT, U['total'], U['ran'], len(U['never']), U['orig'], U['orig_ran'], ' '.join(U['never'])))
  NEVER = [F for F in REAL if not F['count']]
  with open(os.path.join(A.out, 'never.txt'), 'w') as FH:
    for F in NEVER:
      FH.write('%s\t%s\t%d\t%d\n' % (F['unit'], F['show'], F['size'], F['orig']))
  with open(os.path.join(A.out, 'runs.tsv'), 'w') as FH:
    FH.write('run\tgame_functions\tnew_over_previous\n')
    CUM = set()
    for NAME, RVAS in RUNS.items():
      HIT = {R for R in RVAS if R in BY_RVA and not BY_RVA[R]['inline']}
      FH.write('%s\t%d\t%d\n' % (NAME, len(HIT), len(HIT - CUM)))
      CUM |= HIT
  TOTAL = len(REAL)
  RAN = TOTAL - len(NEVER)
  print('port_coverage: musyx %d functions, %d executed' % (len(LIBS), sum(1 for F in LIBS if F['count'])))
  print('port_coverage: %d runs, %d game functions in %d units, %d executed (%.1f%%), %d never ran' %
        (len(RUNS), TOTAL, len(PER), RAN, 100.0 * RAN / max(TOTAL, 1), len(NEVER)))
  ORIGINAL = [F for F in REAL if F['orig']]
  print('port_coverage: of those %d are named in symbols.txt (original functions), %d executed, %d bytes never ran' %
        (len(ORIGINAL), sum(1 for F in ORIGINAL if F['count']), sum(F['size'] for F in ORIGINAL if not F['count'])))
  if not A.no_refs:
    NAMES = {F['show'] for F in NEVER}
    REFS, STRINGS = source_refs(STEMS, NAMES)
    asm_refs(A.asm, NAMES, REFS)
    RAN_NAMES = {F['show'] for F in REAL if F['count']}
    STARTED = started_procs(A.runs)
    with open(os.path.join(A.out, 'procs.tsv'), 'w') as FH:
      FH.write('label\tprocess\tunit\tcases_started\n')
      for LABEL, (PNAME, PUNIT) in sorted(proc_tables(STEMS).items(), key=lambda KV: KV[1][0].lower()):
        FH.write('%s\t%s\t%s\t%d\n' % (LABEL, PNAME, PUNIT, STARTED.get(LABEL, 0)))
    with open(os.path.join(A.out, 'builtins.tsv'), 'w') as FH:
      FH.write('builtin\tfunction\targs\truns\n')
      COUNT = {F['show']: F['count'] for F in REAL}
      for FN, (BNAME, ARGS) in sorted(builtins(STEMS).items(), key=lambda KV: KV[1][0].lower()):
        FH.write('%s\t%s\t%s\t%d\n' % (BNAME, FN, ARGS, COUNT.get(FN, 0)))
    with open(os.path.join(A.out, 'refs.tsv'), 'w') as FH:
      FH.write('unit\tname\tsize\tcallers_ran\tcallers_never\ttables\tstrings\n')
      for F in NEVER:
        R = REFS.get(F['show'], set())
        FNS = {X.split()[1] for X in R if X.startswith('function ')}
        TABS = sorted(X for X in R if X.startswith('table '))
        FH.write('%s\t%s\t%d\t%s\t%s\t%s\t%s\n' % (
            F['unit'], F['show'], F['size'],
            ' '.join(sorted(FNS & RAN_NAMES)), ' '.join(sorted(FNS - RAN_NAMES)), '; '.join(TABS), STRINGS.get(F['show'], '')))


if __name__ == '__main__':
  main()
