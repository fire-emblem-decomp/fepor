#!/usr/bin/env python3
# finds host-visible declarations that disagree with a game function about records passed or returned by value.
# mwcc passes a record argument by reference, so a caller that declares `void f(GXColor *)` and passes `&c` makes the
# same code as the by-value definition. on x64 a small record travels in a register, so the callee reads the low bytes
# of a stack address as the record. the link is silent because game functions have C linkage.
# a parameter or return mismatches when one side is a record by value and the other is a pointer, an integer, a float
# or another record. the reference is the definition (or the proto header when no host definition is visible).
# only what a host build can see is checked: __MWERKS__ is undefined, other macros may go either way.
# usage: tools/proto_value_scan.py [--check] [--tsv FILE] [--allow FILE]
#   --check exits 1 when a finding is not in the allow file. allow rows: function, file, reason (tab separated)
import argparse, collections, glob, re, sys
from game_symbols import IDENTIFIER, game_functions
from unit_paths import game_sources

ALLOW = 'tools/proto_value_allow.tsv'
SOURCES = sorted(set(game_sources('.c', '.inc', '.cpp')
                     + glob.glob('include/game/**/*.h', recursive=True)
                     + glob.glob('port/src/**/*.c', recursive=True) + glob.glob('port/src/**/*.cpp', recursive=True)
                     + glob.glob('port/src/**/*.h', recursive=True) + glob.glob('port/include/**/*.h', recursive=True)))
# headers that only define types
TYPE_SOURCES = sorted(set(glob.glob('include/**/*.h', recursive=True) + glob.glob('libs/dolphin/include/**/*.h', recursive=True)))
QUALIFIERS = {'const', 'volatile', 'struct', 'union', 'class', 'enum', 'register', 'signed', 'unsigned', 'static',
              'inline', 'extern', 'PORT_C_ENTRY', 'PORT_WEAK', 'asm', 'C', '__declspec', 'virtual', 'typename'}
NOT_TYPES = {'return', 'else', 'do', 'case', 'goto', 'sizeof', 'new', 'delete', 'throw', 'if', 'while', 'for', 'switch'}


def strip_comments(S):
  S = re.sub(r'/\*.*?\*/', lambda m: re.sub(r'[^\n]', ' ', m.group(0)), S, flags=re.S)
  S = re.sub(r'//[^\n]*', '', S)
  return S


def evaluate(EXPR):
  # three-valued: True, False or None when the host build may go either way
  EXPR = re.sub(r'defined\s*\(\s*(\w+)\s*\)', r'defined_\1', EXPR)
  EXPR = re.sub(r'defined\s+(\w+)', r'defined_\1', EXPR)
  TOKENS = re.findall(r'&&|\|\||!|\(|\)|[\w]+|\S', EXPR)
  POS = [0]

  def peek():
    return TOKENS[POS[0]] if POS[0] < len(TOKENS) else None

  def take():
    POS[0] += 1
    return TOKENS[POS[0] - 1]

  def atom():
    T = take()
    if T == '!':
      V = atom()
      return None if V is None else not V
    if T == '(':
      V = orexpr()
      if peek() == ')': take()
      return V
    if T in ('defined___MWERKS__', '__MWERKS__'): return False
    if T == '0': return False
    if T == '1': return True
    return None

  def andexpr():
    V = atom()
    while peek() == '&&':
      take()
      W = atom()
      V = False if (V is False or W is False) else (True if (V and W) else None)
    return V

  def orexpr():
    V = andexpr()
    while peek() == '||':
      take()
      W = andexpr()
      V = True if (V is True or W is True) else (False if (V is False and W is False) else None)
    return V

  try:
    V = orexpr()
    return V if POS[0] == len(TOKENS) else None
  except IndexError:
    return None


def host_view(S):
  # blank every line a host build can never see, keeping line numbers
  OUT = []
  STACK = []  # per level: (value of the current branch, whether an earlier branch was surely taken)
  JOIN = S.replace('\\\n', '\x01')
  for LINE in JOIN.split('\n'):
    T = LINE.strip()
    M = re.match(r'#\s*(ifdef|ifndef|if|elif|else|endif)\b(.*)', T)
    if M:
      KIND, REST = M.group(1), M.group(2).replace('\x01', ' ')
      REST = re.sub(r'/\*.*?\*/|//.*', '', REST).strip()
      if KIND == 'ifdef': STACK.append([evaluate(f'defined({REST})'), False])
      elif KIND == 'ifndef': STACK.append([evaluate(f'!defined({REST})'), False])
      elif KIND == 'if': STACK.append([evaluate(REST), False])
      elif STACK and KIND in ('elif', 'else'):
        PREV, TAKEN = STACK[-1]
        TAKEN = TAKEN or PREV is True
        NEW = True if KIND == 'else' else evaluate(REST)
        if TAKEN: NEW = False
        elif PREV is None and NEW is True: NEW = None
        elif KIND == 'else' and PREV is None: NEW = None
        STACK[-1] = [NEW, TAKEN]
      elif KIND == 'endif' and STACK: STACK.pop()
      OUT.append('\n' * LINE.count('\x01'))
      continue
    OUT.append('\n' * LINE.count('\x01') if any(V is False for V, _ in STACK) else LINE.replace('\x01', '\\\n'))
  return '\n'.join(OUT)


def split_params(P):
  PARTS, CUR, DEPTH = [], '', 0
  for CH in P:
    if CH in '([<': DEPTH += 1
    if CH in ')]>': DEPTH -= 1
    if CH == ',' and DEPTH == 0:
      PARTS.append(CUR); CUR = ''
    else: CUR += CH
  PARTS.append(CUR)
  return [X.strip() for X in PARTS]


def types_in(S):
  RECORDS, POINTERS, ALIASES = set(), set(), {}
  for M in re.finditer(r'\b(?:struct|union|class)\s+(\w+)\s*(?::[^;{()]*)?\{', S):
    RECORDS.add(M.group(1))
  # forward declarations name records too
  for M in re.finditer(r'(?m)^\s*(?:struct|union|class)\s+(\w+)\s*;', S):
    RECORDS.add(M.group(1))
  # typedef struct/union [tag] { ... } NAME[, *PNAME];
  for M in re.finditer(r'\btypedef\s+(?:struct|union)\s*(\w+)?\s*\{', S):
    DEPTH, I = 0, M.end() - 1
    while I < len(S):
      if S[I] == '{': DEPTH += 1
      elif S[I] == '}':
        DEPTH -= 1
        if DEPTH == 0: break
      I += 1
    TAIL = S[I + 1:S.find(';', I)]
    for NAME in split_params(TAIL):
      N = re.findall(r'\w+', NAME)
      if not N: continue
      if '*' in NAME or '(' in NAME: POINTERS.add(N[-1])
      elif '[' not in NAME: RECORDS.add(N[0])
    if M.group(1): RECORDS.add(M.group(1))
  for M in re.finditer(r'\btypedef\s+([^;{}()]*?)\s*(\**)\s*(\w+)\s*(\[[^;]*\])?\s*;', S):
    BASE, STAR, NAME, ARRAY = M.groups()
    if ARRAY: continue
    if STAR: POINTERS.add(NAME); continue
    W = [X for X in re.findall(r'\w+', BASE) if X not in QUALIFIERS]
    if re.match(r'\s*(struct|union)\b', BASE): RECORDS.add(NAME)
    elif len(W) == 1: ALIASES[NAME] = W[0]
  # function pointer typedefs
  for M in re.finditer(r'\btypedef\s+[^;{}]*?\(\s*\*\s*(\w+)\s*\)\s*\(', S):
    POINTERS.add(M.group(1))
  return RECORDS, POINTERS, ALIASES


def resolve(RECORDS, POINTERS, ALIASES):
  for _ in range(5):
    for NAME, BASE in ALIASES.items():
      if BASE in RECORDS: RECORDS.add(NAME)
      if BASE in POINTERS: POINTERS.add(NAME)
  return RECORDS, POINTERS


def collect_types():
  # shared types come from the headers, a source's own definitions win over them inside that source
  RECORDS, POINTERS, ALIASES = set(), set(), {}
  for F in TYPE_SOURCES:
    try: S = strip_comments(open(F, errors='replace').read())
    except OSError: continue
    R, P, A = types_in(S)
    RECORDS |= R; POINTERS |= P; ALIASES.update(A)
  RECORDS, POINTERS = resolve(RECORDS, POINTERS, ALIASES)
  BOTH = RECORDS & POINTERS
  if BOTH:
    print('header names that are both a record and a pointer type (taken as records):', ' '.join(sorted(BOTH)), file=sys.stderr)
  return RECORDS, POINTERS - BOTH, ALIASES


def file_types(S, GLOBAL):
  GR, GP, GA = GLOBAL
  R, P, A = types_in(S)
  ALIASES = dict(GA); ALIASES.update(A)
  RECORDS = (GR - P) | R
  POINTERS = (GP - R) | P
  RECORDS, POINTERS = resolve(RECORDS, POINTERS, ALIASES)
  FINAL = RECORDS - P
  # a typedef of a record is the same record
  CANON = {}
  for NAME in FINAL:
    BASE, SEEN = NAME, set()
    while ALIASES.get(BASE) in FINAL and BASE not in SEEN:
      SEEN.add(BASE)
      BASE = ALIASES[BASE]
    CANON[NAME] = BASE
  return CANON, POINTERS - (R - P)


def classify(P, RECORDS, POINTERS, NAMED=True):
  # P: R:<type> record by value, P pointer or reference, F float, I integer, V variadic, None not a declaration
  P = P.strip()
  if P == '...': return 'V'
  if not P or P == 'void': return ''
  if re.search(r'->|\.(?!\.\.)|"|^[&\-+!~(]|[=+/%?]|^\d', P): return None
  if '(*' in P or '*' in P or '[' in P or '&' in P: return 'P'
  TOKS = [X for X in re.findall(r'[A-Za-z_]\w*', P) if X not in QUALIFIERS]
  if not TOKS: return None
  if NAMED and len(TOKS) > 1: TOKS = TOKS[:-1]
  for T in TOKS:
    if T in POINTERS: return 'P'
    if T in RECORDS: return 'R:' + RECORDS[T]
  if any(X in ('f32', 'float') for X in TOKS): return 'F'
  if any(X in ('f64', 'double') for X in TOKS): return 'D'
  return 'I'


def param_classes(PARAMS, RECORDS, POINTERS):
  PARAMS = PARAMS.strip()
  if PARAMS in ('', 'void'): return []
  OUT = []
  for P in split_params(PARAMS):
    C = classify(P, RECORDS, POINTERS)
    if C is None: return None
    OUT.append(C)
  return OUT


def scan():
  FUNCTIONS = game_functions()
  GLOBAL = collect_types()
  SIG = re.compile(rf'(?m)^[ \t]*((?:[A-Za-z_"][\w \t\*"&]*?)?)\b({IDENTIFIER})\s*\(([^()]*(?:\([^()]*\)[^()]*)*)\)\s*(?:const\s*)?([;{{,)])')
  CAST = re.compile(rf'\(\s*([A-Za-z_][\w \t\*]*?)\s*\(\s*\*\s*\)\s*\(([^()]*)\)\s*\)\s*&?\s*({IDENTIFIER})\b')
  VIEW = re.compile(r'\btypedef\s+([A-Za-z_][\w \t\*]*?)\s*\(\s*\*\s*(\w+)\s*\)\s*\(([^()]*)\)\s*;')
  VIEW_CAST = re.compile(rf'\(\s*(\w+)\s*\)\s*&?\s*({IDENTIFIER})\b')
  SITES = collections.defaultdict(list)  # name -> (kind, ret, params, file, line, text)
  OVERLOADS = collections.defaultdict(set)
  for F in SOURCES:
    try: RAW = open(F, errors='replace').read()
    except OSError: continue
    S = strip_comments(host_view(RAW))
    RECORDS, POINTERS = file_types(S, GLOBAL)
    LINES = RAW.split('\n')
    INCLUDES = set(re.findall(r'#\s*include\s*"([^"]+)"', S))
    for M in SIG.finditer(S):
      RET, NAME, PARAMS, END = M.groups()
      if NAME not in FUNCTIONS: continue
      RW = re.findall(r'[A-Za-z_]\w*', RET)
      if not RW or RW[-1] in NOT_TYPES or RW[0] in NOT_TYPES: continue
      if END in ',)': continue
      R = classify(RET.replace('"C"', '') + ' X', RECORDS, POINTERS)
      PC = param_classes(PARAMS, RECORDS, POINTERS)
      if R is None or PC is None: continue
      # an inline function with a game name is a host c++ overload wrapper, not the c-linkage function
      if 'inline' in RW:
        OVERLOADS[NAME].add((R, tuple(PC), F[len('include/'):] if F.startswith('include/') else F))
        continue
      LN = S.count('\n', 0, M.start(2)) + 1
      KIND = 'def' if END == '{' else ('header' if F.startswith('include/game/proto/') else 'decl')
      SITES[NAME].append((KIND, R, PC, F, LN, LINES[LN - 1].strip(), INCLUDES))
    # a cast to a function pointer typedef counts as the type it names, ((MATERIAL_VIEW)GXCacheMatColor)(4, &c)
    VIEWS = {M.group(2): (M.group(1), M.group(3)) for M in VIEW.finditer(S)}
    CASTS = [(M.group(1), M.group(2), M.group(3), M.start(3)) for M in CAST.finditer(S)]
    CASTS += [(*VIEWS[M.group(1)], M.group(2), M.start(2)) for M in VIEW_CAST.finditer(S) if M.group(1) in VIEWS]
    for RET, PARAMS, NAME, AT in CASTS:
      if NAME not in FUNCTIONS: continue
      R = classify(RET + ' X', RECORDS, POINTERS)
      PC = []
      for P in split_params(PARAMS) if PARAMS.strip() not in ('', 'void') else []:
        C = classify(P, RECORDS, POINTERS, NAMED=bool(re.search(r'\w+\s+\**\s*\w+\s*$', P)))
        if C is None: PC = None; break
        PC.append(C)
      if R is None or PC is None: continue
      LN = S.count('\n', 0, AT) + 1
      SITES[NAME].append(('cast', R, PC, F, LN, LINES[LN - 1].strip(), INCLUDES))
  FINDINGS, NOREF = [], []
  for NAME in SITES:
    # a redeclaration or cast that names a host overload refers to the overload, where the overload is visible
    SITES[NAME] = [X[:6] for X in SITES[NAME]
                   if not any((X[1], tuple(X[2])) == (R, PC) and (H in X[6] or H == X[3]) for R, PC, H in OVERLOADS[NAME])]
  for NAME, ROWS in sorted(SITES.items()):
    def has_record(X): return X[1].startswith('R:') or any(C.startswith('R:') for C in X[2])
    if not any(has_record(X) for X in ROWS): continue
    REFS = [X for X in ROWS if X[0] == 'def'] or [X for X in ROWS if X[0] == 'header']
    if not REFS:
      NOREF.append(NAME)
      continue
    REF = REFS[0]
    for X in REFS[1:]:
      if (X[1], X[2]) != (REF[1], REF[2]):
        print(f'{NAME}: host definitions disagree, {REF[3]}:{REF[4]} and {X[3]}:{X[4]}', file=sys.stderr)
    for X in ROWS:
      if X is REF: continue
      KIND, R, PC, F, LN, TEXT = X
      BAD = []
      if (R.startswith('R:') or REF[1].startswith('R:')) and R != REF[1]:
        BAD.append(f'return {REF[1]} vs {R}')
      for I in range(max(len(PC), len(REF[2]))):
        A = REF[2][I] if I < len(REF[2]) else '-'
        B = PC[I] if I < len(PC) else '-'
        if (A.startswith('R:') or B.startswith('R:')) and A != B:
          BAD.append(f'param {I + 1} {A} vs {B}')
      if BAD:
        assert NAME in TEXT, (F, LN, TEXT)
        FINDINGS.append((NAME, KIND, F, LN, '; '.join(BAD), f'{REF[3]}:{REF[4]}', TEXT))
  if NOREF:
    print('record sites with no host definition or header to compare:', ' '.join(NOREF), file=sys.stderr)
  return FINDINGS


def main():
  AP = argparse.ArgumentParser()
  AP.add_argument('--check', action='store_true')
  AP.add_argument('--tsv')
  AP.add_argument('--allow', default=ALLOW)
  A = AP.parse_args()
  ALLOWED = {}
  try:
    for LINE in open(A.allow):
      if not LINE.strip() or LINE.startswith('#'): continue
      COLS = LINE.rstrip('\n').split('\t')
      if len(COLS) < 3 or not COLS[2].strip():
        sys.exit(f'{A.allow}: row without a reason: {LINE.strip()}')
      ALLOWED[(COLS[0], COLS[1])] = COLS[2]
  except FileNotFoundError:
    pass
  FINDINGS = scan()
  BAD = [X for X in FINDINGS if (X[0], X[2]) not in ALLOWED]
  for NAME, KIND, F, LN, WHAT, REF, TEXT in BAD:
    print(f'{NAME}\t{KIND}\t{F}:{LN}\t{WHAT}\t{REF}\t{TEXT}')
  if A.tsv:
    with open(A.tsv, 'w') as OUT:
      OUT.write('function\tkind\tsite\tmismatch\treference\ttext\tallowed\n')
      for NAME, KIND, F, LN, WHAT, REF, TEXT in FINDINGS:
        OUT.write(f'{NAME}\t{KIND}\t{F}:{LN}\t{WHAT}\t{REF}\t{TEXT}\t{ALLOWED.get((NAME, F), "")}\n')
  print(f'host declarations that disagree about a record by value: {len(BAD)} ({len(FINDINGS) - len(BAD)} allowed)', file=sys.stderr)
  sys.exit(1 if A.check and BAD else 0)


if __name__ == '__main__':
  main()
