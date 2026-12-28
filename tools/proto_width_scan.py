#!/usr/bin/env python3
# finds host-visible declarations whose integer widths or register classes disagree with a game function in a way x64 feels.
# on powerpc every result and argument is a whole 32-bit register. on x64 msvc leaves the bits above a narrow type
# undefined, so the host goes wrong where
#   void-result: a caller uses the result of a void function (it reads whatever rax holds)
#   return-width: a caller declares a wider result than the definition (u8 defined, s32 declared) and uses it whole
#   param-width: a caller declares a narrower parameter than the definition (s16 passed, s32 read)
#   param-class: a caller passes an integer or pointer where the definition reads a float, or the reverse. x64 passes
#     them in different registers by position, so an extra leading word shifts every float (ppc numbers them apart)
#   missing-arg: a call passes fewer arguments than the host definition has parameters and the body reads a missing one.
#     x64 leaves that register undefined. on powerpc it often still holds a value the caller had, so the original works.
#     a variadic definition is skipped and a hidden record return is not a parameter. the row names the parameters read
#     a cast that only stores the function (a table or field) counts with the cast's own parameter list, a bare () cast, a
#     comparison and a cast handed to another call are skipped. a host inline overload or a second host definition with the
#     call's parameter count is what a call resolves to, so such names are skipped.
# a pointer against a 32-bit integer counts as a width difference in both directions, sptr and uptr are 8 bytes.
# a call that discards the result, casts it to the definition's width or stores it in a variable of that width or
# narrower is harmless and not reported. the reference is the host-visible definition, else the proto header.
# shares the parser of tools/proto_value_scan.py. only what the port build sees is checked: __MWERKS__ and
# PORT_GAME_SDK undefined, PORT_AURORA and FEPOR_RUNTIME defined (port/CMakeLists.txt), other macros either way.
# usage: tools/proto_width_scan.py [--check] [--tsv FILE] [--allow FILE] [--extra FILE ...]
#   --check exits 1 when a finding is not in the allow file. allow rows: function, file, kind, reason (tab separated)
#   --extra adds files to the scan, for planted tests
import argparse, collections, os, re, sys
import proto_value_scan as V
from game_symbols import IDENTIFIER, game_functions

ALLOW = 'tools/proto_width_allow.tsv'
# host widths in bytes (msvc x64: long is 4, pointers 8)
WIDTHS = {'char': 1, 's8': 1, 'u8': 1, 'bool': 1, 'short': 2, 's16': 2, 'u16': 2, 'int': 4, 'long': 4, 's32': 4,
          'u32': 4, 'unsigned': 4, 'signed': 4, 's64': 8, 'u64': 8, '__int64': 8, 'sptr': 8, 'uptr': 8, 'size_t': 8,
          'intptr_t': 8, 'uintptr_t': 8, 'ptrdiff_t': 8, 'wchar_t': 2, '_Bool': 1}
FLOATS = {'f32': 'F', 'float': 'F', 'f64': 'D', 'double': 'D'}
SIGNED_HINT = {'unsigned', 'signed'}


PORT_DEFINED = ('PORT_AURORA', 'FEPOR_RUNTIME')
PORT_UNDEFINED = ('PORT_GAME_SDK',)


def port_view(RAW):
  # the conditions the port build settles, then the host view of proto_value_scan.py
  for M, V_ in [(X, '1') for X in PORT_DEFINED] + [(X, '0') for X in PORT_UNDEFINED]:
    RAW = re.sub(rf'(?m)^([ \t]*#[ \t]*)ifdef[ \t]+{M}\b', rf'\1if {V_}', RAW)
    RAW = re.sub(rf'(?m)^([ \t]*#[ \t]*)ifndef[ \t]+{M}\b', rf'\1if {"0" if V_ == "1" else "1"}', RAW)
    RAW = re.sub(rf'defined\s*\(\s*{M}\s*\)|defined\s+{M}\b', V_, RAW)
  return V.host_view(RAW)


def enums_in(S):
  NAMES = set(re.findall(r'\benum\s+(\w+)\s*(?::[^{;]*)?\{', S))
  for M in re.finditer(r'\btypedef\s+enum\s*\w*\s*(?::[^{;]*)?\{[^}]*\}\s*(\w+)\s*;', S):
    NAMES.add(M.group(1))
  return NAMES


def arrays_in(S):
  # array typedefs (Mtx) decay to pointers as parameters
  return set(re.findall(r'\btypedef\s+[^;{}()]*?\b(\w+)\s*\[[^;]*\]\s*;', S))


def fptypes_in(S):
  # typedef RET (*NAME)(PARAMS) gives {NAME: (RET, PARAMS)}
  return {M.group(2): (M.group(1), M.group(3)) for M in
          re.finditer(r'\btypedef\s+([A-Za-z_][\w \t\*]*?)\s*\(\s*\*\s*(\w+)\s*\)\s*\(([^()]*)\)\s*;', S)}


def macros_in(S):
  # object-like macros that stand for a type (#define RESULT char *)
  return {M.group(1): M.group(2).strip() for M in re.finditer(r'(?m)^[ \t]*#\s*define\s+(\w+)[ \t]+([A-Za-z_][\w \t\*]*)$', S)}


class Types:
  def __init__(self):
    GR, GP, GA = V.collect_types()
    self.GLOBAL = (GR, GP, GA)
    self.ENUMS, self.ARRAYS, self.MACROS = set(), set(), {}
    for F in V.TYPE_SOURCES:
      try: S = V.strip_comments(open(F, errors='replace').read())
      except OSError: continue
      self.ENUMS |= enums_in(S)
      self.ARRAYS |= arrays_in(S)

  def for_file(self, S):
    RECORDS, POINTERS = V.file_types(S, self.GLOBAL)
    ALIASES = dict(self.GLOBAL[2]); ALIASES.update(V.types_in(S)[2])
    MACROS = dict(self.MACROS)
    MACROS.update(macros_in(S))
    return FileTypes(RECORDS, POINTERS | self.ARRAYS | arrays_in(S), ALIASES, self.ENUMS | enums_in(S), MACROS)


class FileTypes:
  def __init__(self, RECORDS, POINTERS, ALIASES, ENUMS, MACROS):
    self.RECORDS, self.POINTERS, self.ALIASES, self.ENUMS, self.MACROS = RECORDS, POINTERS, ALIASES, ENUMS, MACROS

  def base(self, T):
    SEEN = set()
    while T not in WIDTHS and T not in FLOATS and T in self.ALIASES and T not in SEEN:
      SEEN.add(T)
      T = self.ALIASES[T]
    return T

  def kind(self, P, NAMED=True):
    # ('V',) void, ('I', width) integer, ('P', 8) pointer, ('F',)/('D',) float, ('R', name) record, ('?', name), None
    P = re.sub(r'[A-Za-z_]\w*', lambda M: self.MACROS.get(M.group(0), M.group(0)), P).strip()
    C = V.classify(P, self.RECORDS, self.POINTERS, NAMED)
    if C is None:
      # V.classify drops signed and unsigned, so a bare "unsigned" ends up here
      W = [X for X in re.findall(r'[A-Za-z_]\w*', P) if X in ('unsigned', 'signed')]
      return ('I', 4) if W and re.fullmatch(r'[\w\s]*', P) else None
    if C == '': return ('V',)
    if C == 'V': return ('...',)
    if C == 'P': return ('P', 8)
    if C.startswith('R:'): return ('R', C[2:])
    if C in ('F', 'D'): return (C,)
    TOKS = [X for X in re.findall(r'[A-Za-z_]\w*', P) if X not in V.QUALIFIERS or X in SIGNED_HINT]
    if NAMED and len(TOKS) > 1 and TOKS[-1] not in WIDTHS and TOKS[-1] not in SIGNED_HINT:
      TOKS = TOKS[:-1]
    if [X for X in TOKS if X not in SIGNED_HINT] == ['void']: return ('V',)
    WS = []
    for T in TOKS:
      B = self.base(T)
      if B in FLOATS: return (FLOATS[B],)
      if B in WIDTHS: WS.append(WIDTHS[B])
      elif T in self.ENUMS or B in self.ENUMS: WS.append(4)
    if not WS:
      return ('?', TOKS[0] if TOKS else P)
    # long long and unsigned char: the widest named part wins, a bare signed or unsigned is only a hint
    if 'long' in TOKS and TOKS.count('long') > 1: return ('I', 8)
    NAMED_W = [WIDTHS[self.base(T)] for T in TOKS if self.base(T) in WIDTHS and T not in SIGNED_HINT]
    return ('I', max(NAMED_W) if NAMED_W else max(WS))


def params(PARAMS, FT, NAMED=True):
  PARAMS = PARAMS.strip()
  if PARAMS in ('', 'void'): return []
  OUT = []
  for P in V.split_params(PARAMS):
    K = FT.kind(P, NAMED and bool(re.search(r'\w\s*[\s\*&]\s*\w+\s*(\[[^\]]*\])?\s*$', P)))
    if K is None: return None
    OUT.append(K)
  return OUT


def wider(A, B):
  # True when a register declared A carries bits a reader of B does not define (A wider than B)
  if A[0] == 'I' and B[0] == 'I': return A[1] > B[1]
  if A[0] == 'P' and B[0] == 'I': return B[1] < 8
  if A[0] == 'I' and B[0] == 'P': return False
  return False


def show(K):
  if K[0] == 'I': return f'int{K[1] * 8}'
  if K[0] == 'P': return 'pointer'
  if K[0] == 'V': return 'void'
  if K[0] in ('R', '?'): return f'{K[0]}:{K[1]}'
  return K[0]


def matching(S, I, OPEN='(', CLOSE=')'):
  # index after the bracket that closes the one at I
  DEPTH = 0
  for J in range(I, len(S)):
    if S[J] == OPEN: DEPTH += 1
    elif S[J] == CLOSE:
      DEPTH -= 1
      if DEPTH == 0: return J + 1
  return len(S)


def opening(S, J):
  # index of the bracket that opens the one closing at J
  DEPTH = 0
  for I in range(J, -1, -1):
    if S[I] == ')': DEPTH += 1
    elif S[I] == '(':
      DEPTH -= 1
      if DEPTH == 0: return I
  return 0


def prev_nonspace(S, I):
  I -= 1
  while I >= 0 and S[I].isspace(): I -= 1
  return I


def next_nonspace(S, I):
  while I < len(S) and S[I].isspace(): I += 1
  return I


def split_args(S):
  # top level comma separated arguments of a call, brackets, braces and strings kept whole
  OUT, CUR, DEPTH, Q, I = [], '', 0, None, 0
  while I < len(S):
    C = S[I]
    if Q:
      CUR += C
      if C == '\\' and I + 1 < len(S): CUR += S[I + 1]; I += 1
      elif C == Q: Q = None
    elif C in '"\'': Q = C; CUR += C
    elif C in '([{': DEPTH += 1; CUR += C
    elif C in ')]}': DEPTH -= 1; CUR += C
    elif C == ',' and DEPTH == 0: OUT.append(CUR); CUR = ''
    else: CUR += C
    I += 1
  OUT.append(CUR)
  return [X.strip() for X in OUT] if any(X.strip() for X in OUT) else []


def param_names(PARAMS):
  # declared names of a parameter list in order, None for an unnamed one, [] for () and (void), False for variadic
  PARAMS = PARAMS.strip()
  if PARAMS in ('', 'void'): return []
  OUT = []
  for P in V.split_params(PARAMS):
    if P == '...': return False
    M = re.search(r'\(\s*\*\s*(\w+)\s*\)', P)
    if M: OUT.append(M.group(1)); continue
    P = re.sub(r'\[[^\]]*\]', '', P)
    TOKS = [X for X in re.findall(r'[A-Za-z_]\w*', P) if X not in V.QUALIFIERS]
    OUT.append(TOKS[-1] if len(TOKS) > 1 and TOKS[-1] not in WIDTHS and TOKS[-1] not in FLOATS else None)
  return OUT


def function_start(S, POS):
  # where the function around POS begins: after the last closing brace in column 0
  return S.rfind('\n}', 0, POS) + 1


def variable_kind(S, POS, NAME, FT):
  # the declared type of a plain variable, from its last declaration before POS in the same function
  BEST = None
  for M in re.finditer(rf'(?:^|[;{{(,])\s*((?:[A-Za-z_]\w*\s+)*?[A-Za-z_]\w*)\s+\b{re.escape(NAME)}\s*(?=[;=,)\[])', S[function_start(S, POS):POS]):
    BEST = M
  if not BEST: return None
  T = BEST.group(1)
  if re.search(r'\b(return|goto|case|else)\b', T): return None
  return FT.kind(T + ' X')


def fits(K, REF):
  return bool(K) and K[0] == 'I' and REF[0] == 'I' and K[1] <= REF[1]


def enclosing_call(S, START):
  # (name, argument index) of the call whose argument list holds S[START], else None
  DEPTH, INDEX = 0, 0
  for I in range(START - 1, max(-1, START - 4000), -1):
    C = S[I]
    if C in ')]': DEPTH += 1
    elif C in '([':
      if DEPTH == 0:
        if C == '[': return None
        M = re.search(r'([A-Za-z_]\w*)\s*$', S[:I])
        return (M.group(1), INDEX) if M else None
      DEPTH -= 1
    elif C == ',' and DEPTH == 0: INDEX += 1
    elif C in ';{}' and DEPTH == 0: return None
  return None


def call_use(S, START, END, REF, FT, PROTO=None):
  # how the call S[START:END] uses its result: 'discarded', 'narrowed' or 'used'
  A = prev_nonspace(S, START)
  B = next_nonspace(S, END)
  # the whole argument of another call whose prototype takes the definition's width or less
  if PROTO and A >= 0 and S[A] in '(,' and B < len(S) and S[B] in ',)':
    OUTER = enclosing_call(S, START)
    if OUTER:
      PS = PROTO(OUTER[0])
      if PS and OUTER[1] < len(PS) and fits(PS[OUTER[1]], REF): return 'narrowed'
  # returned from a function of the definition's width or less
  if re.search(r'\breturn$', S[:A + 1]) and B < len(S) and S[B] == ';':
    DEFS = list(re.finditer(r'(?m)^([A-Za-z_][\w \t\*]*?)\b[A-Za-z_]\w*\s*\([^;{}]*\)\s*\{', S[function_start(S, START):START]))
    if DEFS:
      T = re.sub(r'\b(static|inline|extern|PORT_C_ENTRY)\b', '', DEFS[-1].group(1))
      if fits(FT.kind(T + ' X'), REF): return 'narrowed'
  CAST = re.search(r'\(\s*([A-Za-z_][\w\s]*?)\s*\)\s*$', S[:START])
  if CAST and not re.search(r'\b(if|while|for|switch|return|sizeof)\s*$', S[:CAST.start()]):
    T = CAST.group(1)
    if T.strip() == 'void': return 'discarded'
    K = FT.kind(T + ' X')
    if K and K[0] == 'I' and REF[0] == 'I' and K[1] <= REF[1]: return 'narrowed'
    return 'used'
  END_OK = B < len(S) and S[B] == ';'
  if END_OK and A >= 0:
    C = S[A]
    if C in ';{}': return 'discarded'
    if C == ':' and not re.search(r'\?[^;{}]*:$', S[max(0, A - 200):A + 1]): return 'discarded'
    if re.search(r'\belse$', S[:A + 1]): return 'discarded'
    if C == ')':
      O = opening(S, A)
      if re.search(r'\b(if|while|for)\s*$', S[:O]): return 'discarded'
  if END_OK and A >= 0 and S[A] == '=' and S[A - 1] not in '=!<>+-*/%&|^':
    L = prev_nonspace(S, A)
    M = re.search(r'(?<![\w.>])([A-Za-z_]\w*)$', S[:L + 1])
    if M:
      # a declaration with an initialiser (u8 X = f()) or an earlier declaration of X
      K = variable_kind(S[:M.end()] + ';', M.end() + 1, M.group(1), FT) or variable_kind(S, M.start(), M.group(1), FT)
      if K and K[0] == 'I' and REF[0] == 'I' and K[1] <= REF[1]: return 'narrowed'
  return 'used'


def caller_name(S, POS):
  # the function the call at POS sits in
  CHUNK = S[function_start(S, POS):POS]
  DEFS = list(re.finditer(r'(?m)^[A-Za-z_][^\n;{}=]*?\b([A-Za-z_~][\w:~]*)\s*\([^;{}]*\)\s*(?:const\s*)?\{', CHUNK))
  return DEFS[-1].group(1) if DEFS else '?'


def stored_cast(S, POS):
  # a function pointer cast that is stored (assignment, initialiser, return), not compared or handed to another call
  BEFORE = S[max(0, POS - 200):POS]
  CASTS = (r'\(\s*[A-Za-z_][\w \t\*]*\(\s*\*\s*\)\s*\([^()]*\)\s*\)\s*$', r'\(\s*[A-Za-z_][\w \t\*]*\)\s*$', r'&\s*$', r'\(\s*\*\s*$', r'(?<![\w)])\(\s*$')
  while True:
    for R in CASTS:
      B = re.sub(R, '', BEFORE)
      if B != BEFORE: BEFORE = B; break
    else: break
  BEFORE = BEFORE.rstrip()
  if BEFORE.endswith(('==', '!=')): return False
  if BEFORE.endswith(('(', ',')): return False
  return True


def missing_args(SITES, CALLS, FILES, site, OVERLOAD_PARAMS):
  # calls that pass fewer arguments than the host definition declares, where the body reads a missing parameter
  OUT = []
  for NAME, ROWS in sorted(SITES.items()):
    DEFS = [X for X in ROWS if X['kind'] == 'def']
    if not DEFS or DEFS[0]['names'] is False: continue
    REF = DEFS[0]
    NAMES = REF['names']
    if not NAMES: continue
    USES = [(F, C, None) for F in FILES for C in CALLS[(F, NAME)]]
    for X in ROWS:
      if X['kind'] == 'cast': USES += [(X['file'], C, X) for C in X['calls']]
      # a cast that only passes the function on: whoever calls the pointer passes what the cast declares
      if X['kind'] == 'cast' and not X['calls'] and not X['bare'] and stored_cast(FILES[X['file']][0], X['pos']):
        USES.append((X['file'], (X['pos'], X['pos']), X))
    for F, (A, B), CAST in USES:
      S = FILES[F][0]
      if A == B: N = len(CAST['params'])
      else:
        O = opening(S, B - 1)
        N = len(split_args(S[O + 1:B - 1]))
      # a record result goes through a hidden pointer the definition declares as its first parameter
      VIS = CAST or site(F, NAME)
      if VIS and VIS['ret'][0] == 'R' and REF['ret'][0] == 'V': N += 1
      # a host inline overload or a second definition with this many parameters is what the call resolves to
      if N >= len(NAMES) or N in OVERLOAD_PARAMS[NAME] or N in {len(D['params']) for D in DEFS}: continue
      READ = [P for P in NAMES[N:] if P and re.search(rf'(?<![\w.>])\b{P}\b', REF['body'])]
      if not READ: continue
      LN = S.count('\n', 0, A) + 1
      TEXT = S[A:B].replace('\n', ' ') if A != B else S[max(0, A - 60):A + len(NAME)].replace('\n', ' ')
      OUT.append((NAME, 'missing-arg', 'call' if A != B else 'cast-pass', F, LN, f'{N} of {len(NAMES)} arguments, the body reads {" ".join(READ)}',
                  f'{REF["file"]}:{REF["line"]}', f'in {caller_name(S, A)}: {re.sub(chr(32) + "+", chr(32), TEXT)[:100]}'))
  return OUT


def scan(EXTRA=()):
  FUNCTIONS = game_functions()
  TYPES = Types()
  SIG = re.compile(rf'(?m)^[ \t]*((?:[A-Za-z_"][\w \t\*"&]*?)?)\b({IDENTIFIER})\s*\(([^()]*(?:\([^()]*\)[^()]*)*)\)\s*(?:const\s*)?([;{{,)])')
  TYPED_CAST = re.compile(rf'\(\s*([A-Za-z_]\w*)\s*\)\s*&?\s*({IDENTIFIER})\b')
  FPTYPES = {}
  for F in V.TYPE_SOURCES:
    try: FPTYPES.update(fptypes_in(V.strip_comments(open(F, errors='replace').read())))
    except OSError: pass
  FNCAST = re.compile(r'\(\s*[A-Za-z_][\w \t\*]*\(\s*\*\s*\)\s*\([^()]*\)\s*\)$')
  CAST = re.compile(rf'\(\s*([A-Za-z_][\w \t\*]*?)\s*\(\s*\*\s*\)\s*\(([^()]*)\)\s*\)\s*&?\s*({IDENTIFIER})\b')
  SITES = collections.defaultdict(list)
  OVERLOADS = collections.defaultdict(set)
  OVERLOAD_PARAMS = collections.defaultdict(set)
  FILES = {}
  UNKNOWN = collections.Counter()
  for F in list(V.SOURCES) + list(EXTRA):
    try: RAW = open(F, errors='replace').read()
    except OSError: continue
    # a message such as "GAnimSetFlags():..." names a function and calls nothing
    S = re.sub(r"'(?:\\.|[^'\\\n])'|" + r'"(?:\\.|[^"\\\n])*"', lambda M: M[0] if M[0] in ('"C"', '"C++"') or M[0][0] == "'" else '"' + ' ' * (len(M[0]) - 2) + '"',
      V.strip_comments(port_view(RAW)))
    FT = TYPES.for_file(S)
    LINES = RAW.split('\n')
    INCLUDES = set(re.findall(r'#\s*include\s*"([^"]+)"', S))
    DECLPOS = set()
    for M in SIG.finditer(S):
      RET, NAME, PARAMS, END = M.groups()
      if NAME not in FUNCTIONS: continue
      RW = re.findall(r'[A-Za-z_]\w*', RET)
      if not RW or RW[-1] in V.NOT_TYPES or RW[0] in V.NOT_TYPES: continue
      if END in ',)': continue
      R = FT.kind(RET.replace('"C"', '') + ' X')
      PC = params(PARAMS, FT)
      if R is None or PC is None: continue
      DECLPOS.add(M.start(2))
      if 'inline' in RW:
        OVERLOADS[NAME].add(F)
        OVERLOAD_PARAMS[NAME].add(len(PC))
        continue
      LN = S.count('\n', 0, M.start(2)) + 1
      KIND = 'def' if END == '{' else ('header' if F.startswith('include/game/proto/') else 'decl')
      SITES[NAME].append(dict(kind=KIND, ret=R, params=PC, file=F, line=LN, text=LINES[LN - 1].strip(),
                              includes=INCLUDES, calls=[], names=param_names(PARAMS),
                              body=S[M.end():matching(S, M.end() - 1, '{', '}')] if END == '{' else ''))
    CASTS = []
    # function pointer typedefs: (Reader)fn casts like (T (*)(P))fn
    FP = dict(FPTYPES)
    FP.update(fptypes_in(S))
    FOUND = [(M, M.group(1), M.group(2), M.group(3), M.start(3)) for M in CAST.finditer(S)]
    for M in TYPED_CAST.finditer(S):
      if M.group(1) in FP: FOUND.append((M, FP[M.group(1)][0], FP[M.group(1)][1], M.group(2), M.start(2)))
    for M, RET, PARAMS, NAME, NPOS in FOUND:
      if NAME not in FUNCTIONS: continue
      R = FT.kind(RET + ' X')
      PC = params(PARAMS, FT)
      if R is None or PC is None: continue
      # the call around the cast: ((T (*)(P))NAME)(args) or (*(T (*)(P))&(*(T (*)(P))&NAME))(args)
      START, J = M.start(), next_nonspace(S, M.end())
      while True:
        A = prev_nonspace(S, START)
        if A < 0: break
        if S[A] in '&*':
          START = A
        elif S[A] == ')' and FNCAST.search(S[max(0, opening(S, A) - 1):A + 1]):
          START = opening(S, A)
        elif S[A] == '(' and J < len(S) and S[J] == ')':
          START, J = A, next_nonspace(S, J + 1)
        else:
          break
      CALLS = []
      if J < len(S) and S[J] == '(':
        CALLS.append((START, matching(S, J)))
      DECLPOS.add(NPOS)
      LN = S.count('\n', 0, NPOS) + 1
      SITES[NAME].append(dict(kind='cast', ret=R, params=PC, file=F, line=LN, text=LINES[LN - 1].strip(),
                              includes=INCLUDES, calls=CALLS, pos=NPOS, bare=not PARAMS.strip()))
      CASTS.append((M.start(), M.end()))
    FILES[F] = (S, FT, INCLUDES, DECLPOS, CASTS)
  # plain calls in each file
  CALLS = collections.defaultdict(list)  # (file, name) -> [(start, end)]
  NAMES = re.compile(rf'(?<![\w.>&])({IDENTIFIER})\s*\(')
  for F, (S, FT, INCLUDES, DECLPOS, CASTS) in FILES.items():
    for M in NAMES.finditer(S):
      N = M.group(1)
      if N not in SITES or M.start() in DECLPOS: continue
      if any(A <= M.start() < B for A, B in CASTS): continue
      CALLS[(F, N)].append((M.start(), matching(S, M.end() - 1)))
  BYFILE = {}
  for NAME, ROWS in SITES.items():
    for X in ROWS:
      if X['kind'] in ('decl', 'def', 'header'): BYFILE.setdefault((X['file'], NAME), X)

  def site(F, N):
    # the declaration a call to N in F compiles against: a local line, an included header, else the definition
    X = BYFILE.get((F, N))
    if not X:
      for H in FILES[F][2]:
        X = BYFILE.get(('include/' + H, N))
        if X: break
    if not X:
      X = next((Y for Y in SITES.get(N, []) if Y['kind'] == 'def'), None)
    return X

  def proto(F, N):
    X = site(F, N)
    return X['params'] if X else None

  FINDINGS = []
  for NAME, ROWS in sorted(SITES.items()):
    REFS = [X for X in ROWS if X['kind'] == 'def'] or [X for X in ROWS if X['kind'] == 'header']
    if not REFS: continue
    REF = REFS[0]
    if NAME == os.environ.get('WIDTH_SCAN_DEBUG'):
      for X in ROWS: print('debug', X['kind'], X['file'], X['line'], X['ret'], X['params'], file=sys.stderr)
    for X in REFS[1:]:
      if (X['ret'], X['params']) != (REF['ret'], REF['params']) and X['kind'] == 'def':
        print(f'{NAME}: host definitions disagree, {REF["file"]}:{REF["line"]} and {X["file"]}:{X["line"]}', file=sys.stderr)
    LOCAL = {X['file'] for X in ROWS if X['kind'] in ('decl', 'def')}
    for X in ROWS:
      if X is REF or (X['kind'] == 'def' and REF['kind'] == 'def'): continue
      for K in (X['ret'], *X['params'], REF['ret'], *REF['params']):
        if K[0] == '?': UNKNOWN[K[1]] += 1
      BAD = []
      # results
      RK = None
      # a record result is a hidden pointer, tools/proto_value_scan.py checks those
      if REF['ret'][0] == 'V' and X['ret'][0] not in ('V', 'R', '?'):
        RK = 'void-result'
      elif wider(X['ret'], REF['ret']) or (X['ret'][0] == 'I' and X['ret'][1] < 8 and REF['ret'][0] == 'P'):
        RK = 'return-width'
      if RK:
        if X['kind'] == 'cast': USES = X['calls']
        elif X['kind'] == 'header':
          H = X['file'][len('include/'):]
          USES = [(F, C) for F in FILES if H in FILES[F][2] and F not in LOCAL for C in CALLS[(F, NAME)]]
        else: USES = [(X['file'], C) for C in CALLS[(X['file'], NAME)]]
        if X['kind'] == 'cast': USES = [(X['file'], C) for C in USES]
        HOW = collections.Counter()
        for F, (A, B) in USES:
          S, FT = FILES[F][0], FILES[F][1]
          HOW[call_use(S, A, B, REF['ret'], FT, lambda N, F=F: proto(F, N))] += 1
        if HOW['used']:
          BAD.append((RK, f'result {show(REF["ret"])} read as {show(X["ret"])} by {HOW["used"]} of {sum(HOW.values())} calls'))
      # parameters. a cast that is never called here only passes the function on, the caller's own type applies there
      for I in range(min(len(X['params']), len(REF['params'])) if X['kind'] != 'cast' or X['calls'] else 0):
        A, B = X['params'][I], REF['params'][I]
        if wider(B, A) or (A[0] == 'P' and B[0] == 'I' and B[1] < 8):
          BAD.append(('param-width', f'param {I + 1} {show(B)} passed as {show(A)}'))
        # x64 passes integers and pointers in rcx, rdx, r8, r9 and floats in xmm0 to xmm3 by position
        elif {A[0], B[0]} & {'F', 'D'} and {A[0], B[0]} & {'I', 'P'}:
          BAD.append(('param-class', f'param {I + 1} {show(B)} passed as {show(A)}'))
      for KIND, WHAT in BAD:
        FINDINGS.append((NAME, KIND, X['kind'], X['file'], X['line'], WHAT, f'{REF["file"]}:{REF["line"]}', X['text']))
  FINDINGS += missing_args(SITES, CALLS, FILES, site, OVERLOAD_PARAMS)
  if UNKNOWN:
    print('type names with no known width (not compared):', ' '.join(f'{K}({V_})' for K, V_ in UNKNOWN.most_common(20)), file=sys.stderr)
  return FINDINGS


def main():
  AP = argparse.ArgumentParser()
  AP.add_argument('--check', action='store_true')
  AP.add_argument('--tsv')
  AP.add_argument('--allow', default=ALLOW)
  AP.add_argument('--extra', nargs='*', default=[])
  A = AP.parse_args()
  ALLOWED = {}
  try:
    for LINE in open(A.allow):
      if not LINE.strip() or LINE.startswith('#'): continue
      COLS = LINE.rstrip('\n').split('\t')
      if len(COLS) < 4 or not COLS[3].strip():
        sys.exit(f'{A.allow}: row without a reason: {LINE.strip()}')
      ALLOWED[(COLS[0], COLS[1], COLS[2])] = COLS[3]
  except FileNotFoundError:
    pass
  FINDINGS = scan(A.extra)
  BAD = [X for X in FINDINGS if (X[0], X[3], X[1]) not in ALLOWED]
  for NAME, KIND, SITE, F, LN, WHAT, REF, TEXT in BAD:
    print(f'{NAME}\t{KIND}\t{SITE}\t{F}:{LN}\t{WHAT}\t{REF}\t{TEXT}')
  USED = {(X[0], X[3], X[1]) for X in FINDINGS}
  for K in ALLOWED:
    if K not in USED:
      print(f'allow row matches nothing: {chr(9).join(K)}', file=sys.stderr)
  if A.tsv:
    with open(A.tsv, 'w') as OUT:
      OUT.write('function\tkind\tsite\tfile\tmismatch\treference\ttext\tallowed\n')
      for NAME, KIND, SITE, F, LN, WHAT, REF, TEXT in FINDINGS:
        OUT.write(f'{NAME}\t{KIND}\t{SITE}\t{F}:{LN}\t{WHAT}\t{REF}\t{TEXT}\t{ALLOWED.get((NAME, F, KIND), "")}\n')
  C = collections.Counter(X[1] for X in BAD)
  print(f'host declarations that disagree about integer width or register class: {len(BAD)} ({len(FINDINGS) - len(BAD)} allowed)'
        f' void-result {C["void-result"]} return-width {C["return-width"]} param-width {C["param-width"]} param-class {C["param-class"]} missing-arg {C["missing-arg"]}', file=sys.stderr)
  sys.exit(1 if A.check and BAD else 0)


if __name__ == '__main__':
  main()
