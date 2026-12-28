#!/usr/bin/env python3
# prototype audit for the clean-up phase: each game function's definition signature and every caller
# prototype, compared by abi class per position (pointer, integer width and sign, float, double, by value)
# usage: tools/proto_table.py [--json out.json]   (prints the conflict buckets)
import re, glob, sys, json, collections
from game_symbols import IDENTIFIER, game_functions
from unit_paths import game_sources

INTS = {'s8': 's8', 'u8': 'u8', 'char': 's8', 'signed char': 's8', 'unsigned char': 'u8', 'bool': 'u8', 'BOOL': 's32',
  's16': 's16', 'u16': 'u16', 'short': 's16', 'unsigned short': 'u16', 's32': 's32', 'u32': 'u32', 'int': 's32',
  'unsigned int': 'u32', 'unsigned': 'u32', 'long': 's32', 'unsigned long': 'u32', 'M2C_UNK': 's32', 'M2C_UNK32': 's32',
  'M2C_UNK8': 's8', 'M2C_UNK16': 's16', 's64': 's64', 'u64': 'u64', 'long long': 's64', 'unsigned long long': 'u64',
  'M2C_UNK64': 's64', 'size_t': 'u32', 'GXColor': 'byval'}
FLOATS = {'f32': 'f32', 'float': 'f32', 'f64': 'f64', 'double': 'f64'}

def split_params(P):
  OUT, DEPTH, CUR = [], 0, ''
  for C in P:
    if C in '([': DEPTH += 1
    if C in ')]': DEPTH -= 1
    if C == ',' and DEPTH == 0: OUT.append(CUR); CUR = ''
    else: CUR += C
  if CUR.strip(): OUT.append(CUR)
  return [X.strip() for X in OUT]

def klass(T):
  T = re.sub(r'\b(const|volatile|register|struct|union|enum|class)\b', ' ', T)
  T = re.sub(r'\s+', ' ', T).strip()
  if T == '...': return '...'
  if '(' in T or '*' in T or '[' in T or '&' in T: return 'ptr'
  W = T.split(' ')
  # drop a trailing parameter name when what is left is still a type
  for CAND in (T, ' '.join(W[:-1])):
    if CAND in INTS: return INTS[CAND]
    if CAND in FLOATS: return FLOATS[CAND]
  if T in ('void', ''): return 'void'
  return 'byval:' + (W[0] if len(W) < 3 else T)

def sig_classes(RET, PARAMS):
  PS = split_params(PARAMS)
  if PS in ([], ['void']): PL = []
  else: PL = [klass(P) for P in PS]
  return klass(RET), PL

DECL = re.compile(rf'^[ \t]*(extern\s+(?:"C"\s+)?)?((?:static\s+|inline\s+)*)([A-Za-z_][\w \*]*?)\b({IDENTIFIER})\s*\(([^;{{]*?)\)\s*(;|\{{)', re.M)

def scan(FUNCTIONS=None):
  FUNCTIONS = game_functions() if FUNCTIONS is None else FUNCTIONS
  DEFS, CALLS = {}, collections.defaultdict(list)
  for F in game_sources():
    T = open(F, errors='replace').read()
    T = re.sub(r'/\*.*?\*/', lambda M: '\n' * M.group(0).count('\n'), T, flags=re.S)
    T = re.sub(r'//[^\n]*', '', T)
    for M in DECL.finditer(T):
      RET, NAME, PARAMS, END = M.group(3).strip(), M.group(4), M.group(5), M.group(6)
      if NAME not in FUNCTIONS: continue
      if RET.startswith('return') or RET in ('else', 'if'): continue
      LINE = T.count('\n', 0, M.start()) + 1
      ENTRY = dict(file=F, line=LINE, text=re.sub(r'\s+', ' ', M.group(0).strip().rstrip('{;').strip()), cls=sig_classes(RET, PARAMS))
      # another unit can hold a copy of its own, the one with the function's address counts
      if END == '{' and 'static' not in M.group(2):
        if NAME not in DEFS or F == 'src/' + FUNCTIONS[NAME][1]: DEFS[NAME] = ENTRY
      elif END == ';': CALLS[NAME].append(ENTRY)
  return DEFS, CALLS

def compare(D, C):
  (DR, DP), (CR, CP) = D, C
  KINDS = set()
  if CP == [] and C != D and '()' in '': pass
  if len(DP) != len(CP) and '...' not in DP + CP: KINDS.add('arity')
  for A, B in zip(DP, CP):
    if A == B: continue
    if A == '...' or B == '...': KINDS.add('variadic'); continue
    if {A, B} <= {'ptr', 's32', 'u32'}: KINDS.add('ptr/word'); continue
    if A.startswith('byval') or B.startswith('byval'): KINDS.add('byval'); continue
    if 'f32' in (A, B) or 'f64' in (A, B): KINDS.add('float'); continue
    KINDS.add('int width/sign')
  if DR != CR:
    if {DR, CR} <= {'ptr', 's32', 'u32'}: KINDS.add('ret ptr/word')
    elif 'void' in (DR, CR): KINDS.add('ret void')
    else: KINDS.add('ret width/sign/float')
  return KINDS

if __name__ == '__main__':
  DEFS, CALLS = scan()
  B = collections.Counter(); FREE = 0; SAME = 0; NODEF = 0; ROWS = []
  for N, CS in CALLS.items():
    if N not in DEFS: NODEF += len(CS); continue
    for C in CS:
      K = compare(DEFS[N]['cls'], C['cls'])
      if C['file'] == DEFS[N]['file']: K.add('same file')
      if not K - {'same file'}: SAME += 1
      for X in K: B[X] += 1
      ROWS.append(dict(fn=N, caller=C, definition=DEFS[N], kinds=sorted(K)))
  print('definitions', len(DEFS), 'caller prototypes', sum(len(V) for V in CALLS.values()), 'without a definition', NODEF)
  print('caller prototypes that already agree with the definition by abi class:', SAME)
  for K, V in B.most_common(): print('  %-22s %d' % (K, V))
  if '--json' in sys.argv: json.dump(ROWS, open(sys.argv[sys.argv.index('--json') + 1], 'w'))
