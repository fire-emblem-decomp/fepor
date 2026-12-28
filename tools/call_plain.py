#!/usr/bin/env python3
# turns cast-call shapes into plain calls: (*(T (*)(A))&fn_X)(args) becomes fn_X(args) and a callback shape
# (*(T (*)(A))&fn_X) becomes fn_X. each file is compiled into a private dir, the casts that mwcc asks for are
# added to the arguments, the result or the callback, and the object is compared with the gate snapshot.
# a shape stays when no cast resolves the error, when its argument count differs from the declaration (the
# original's own call), when the declaration has no prototype or when the plain call changes the object
# (a typed form with the shape's own return and parameter types is tried first and logged as typed)
# usage: tools/call_plain.py [--jobs N] [--dry] [--log OUT.json] [--orig DIR] [--tmp DIR] FILE.c ...
#        tools/call_casts.py --protos fn_A,fn_B --include game/proto/UNIT.h[,game/proto/FOLDER_functions.h] FILE.c ...
#        (record workflow: drops the local prototypes of those functions, includes the headers, same fixer)
# every written file passes tools/unit_gate.py check or is put back as it was. DIR (default build/call_plain/orig) keeps the
# first original of each file the tool ever wrote
# needs build/gate_snapshot (tools/unit_gate.py snapshot). compiles only into private dirs, never build/GFEP01
# the log lists every shape kept (file, line, function, callee, reason) and every cast added
import re, os, sys, json, glob, shutil, subprocess, bisect, argparse, collections, threading, itertools
from concurrent.futures import ThreadPoolExecutor
from unit_paths import game_headers
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import unit_gate

PRIMW = {'void', 's8', 'u8', 's16', 'u16', 's32', 'u32', 's64', 'u64', 'f32', 'f64', 'char', 'int', 'short', 'long',
  'unsigned', 'signed', 'float', 'double', 'const', 'volatile', 'struct', 'union', 'enum', 'class', 'BOOL', 'bool', 'size_t'}
SPELL = [(r'\bunsigned long\b', 'u32'), (r'\bsigned long\b', 's32'), (r'\bunsigned int\b', 'u32'), (r'\bunsigned short\b', 'u16'),
  (r'\bunsigned char\b', 'u8'), (r'\bsigned char\b', 's8'), (r'\blong\b', 's32'), (r'\bint\b', 's32'), (r'\bshort\b', 's16'),
  (r'\bfloat\b', 'f32'), (r'\bdouble\b', 'f64'), (r'\bM2C_UNK(?:32)?\b', 's32'), (r'\bM2C_UNK8\b', 's8'), (r'\bM2C_UNK16\b', 's16'),
  (r'\bM2C_UNK64\b', 's64')]
BLANK = re.compile(r'/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'', re.S)
DECL = re.compile(r'^[ \t]*(?:extern\s+(?:"[^"\n]*"\s+)?)?((?:static\s+|inline\s+)*)([A-Za-z_][\w \t\*]*?)\b([A-Za-z_]\w*)\s*\(([^;{}]*?)\)\s*(;|\{)', re.M)
GENDEF = re.compile(r'^[A-Za-z_][\w \t\*:~<>,&"]*?\b([A-Za-z_~]\w*)\s*\([^;{}]*\)\s*(?:const\s*)?\{', re.M)
TYPESET = set()
ANON = set()
TYPES_LOCK = threading.Lock()
DEFTAB = {}
DEF_LOCK = threading.Lock()

# ---- text helpers ------------------------------------------------------------------------------------------------

def blank(T, STRINGS=True):
  # same length as T, comments (and string contents when STRINGS) turned into spaces, newlines kept
  def fn(M):
    S = M.group(0)
    if S[0] in '"\'':
      return S[0] + ' ' * (len(S) - 2) + S[-1] if STRINGS else S
    return re.sub(r'[^\n]', ' ', S)
  return BLANK.sub(fn, T)

def match_fwd(B, I):
  D = 0
  while I < len(B):
    C = B[I]
    if C in '([{': D += 1
    elif C in ')]}':
      D -= 1
      if D == 0: return I
    I += 1
  return -1

def match_back(B, J):
  D = 0
  while J >= 0:
    C = B[J]
    if C in ')]}': D += 1
    elif C in '([{':
      D -= 1
      if D == 0: return J
    J -= 1
  return -1

def split_top(S):
  OUT, D, CUR = [], 0, ''
  for C in S:
    if C in '([{': D += 1
    elif C in ')]}': D -= 1
    if C == ',' and D == 0: OUT.append(CUR); CUR = ''
    else: CUR += C
  if CUR.strip() or OUT: OUT.append(CUR)
  return [X.strip() for X in OUT]

def split_ranges(B, A, E):
  if not B[A:E].strip(): return []
  OUT, D, S = [], 0, A
  for I in range(A, E):
    C = B[I]
    if C in '([{': D += 1
    elif C in ')]}': D -= 1
    elif C == ',' and D == 0: OUT.append((S, I)); S = I + 1
  OUT.append((S, E))
  return OUT

def norm_ty(T):
  T = re.sub(r'\b(struct|class|union|enum|const|volatile|register)\b', ' ', T)
  T = re.sub(r'\(\s*\*\s*\w+\s*\)', '(*)', T)
  for A, B in SPELL: T = re.sub(A, B, T)
  return re.sub(r'\s+', '', T)

def param_type(P):
  # a parameter declaration without its name
  P = P.strip()
  if P in ('...', ''): return P
  if re.search(r'\(\s*\*\s*\w+\s*\)', P): return re.sub(r'\(\s*\*\s*\w+\s*\)', '(*)', P)
  M = re.match(r'^(.*?[\s\*])(\w+)$', P, re.S)
  if M and M.group(1).strip() and M.group(2) not in PRIMW and M.group(2) not in TYPESET: return M.group(1).strip()
  return P

def fnptr(TY):
  # 'T (*)(A, B)' -> (T, [A, B])
  M = re.match(r'^(.*?)\(\s*\*\s*\)\s*\((.*)\)\s*$', TY, re.S)
  if not M: return None
  PS = split_top(M.group(2))
  return M.group(1).strip(), ([] if PS in ([], ['void']) else [param_type(X) for X in PS])

def anon_names(B):
  # typedef names of anonymous structs and unions (mwcc prints their pointers as 'struct  *')
  OUT = set()
  for M in re.finditer(r'typedef\s+(?:struct|union)\s*\{', B):
    J = match_fwd(B, M.end() - 1)
    N = re.match(r'\s*(\w+)\s*;', B[J + 1:J + 80]) if J > 0 else None
    if N: OUT.add(N.group(1))
  return OUT

def is_type_text(X):
  X = X.strip()
  if not X or X[0] == '*': return False
  if X.endswith('*') or re.search(r'\(\s*\*\s*\)', X): return bool(re.fullmatch(r'[\w\s\*\(\)\[\],]+', X))
  return all(W in PRIMW or W in TYPESET for W in X.split())

def is_atom(B, A, E):
  # true when B[A:E] has no top-level binary operator, so a cast in front applies to all of it
  I = A; PREV = False
  while I < E:
    C = B[I]
    if C.isspace(): I += 1; continue
    if C in '([{':
      J = match_fwd(B, I)
      if J < 0: return False
      I = J + 1; PREV = True; continue
    if C == '"' or C == "'":
      J = B.find(C, I + 1); I = J + 1 if J > 0 else E; PREV = True; continue
    if C.isalnum() or C == '_':
      while I < E and (B[I].isalnum() or B[I] in '_.'): I += 1
      PREV = True; continue
    if B[I:I + 2] == '->': I += 2; PREV = False; continue
    if B[I:I + 2] in ('++', '--'): I += 2; continue
    if C == '.': I += 1; PREV = False; continue
    if C in '+-*/%&|^<>=!?:~':
      if PREV and not (C in '!~' and B[I + 1:I + 2] != '='): return False
      I += 1; PREV = False; continue
    I += 1
  return True

# ---- declarations ------------------------------------------------------------------------------------------------

HDRCACHE = {}
def header_decls(PATH, SEEN=None):
  # fn_ prototypes of a header and of the headers it includes: name -> (ret, params text)
  if PATH in HDRCACHE: return HDRCACHE[PATH]
  SEEN = SEEN if SEEN is not None else set()
  OUT = {}
  if PATH in SEEN or not os.path.exists(PATH): return OUT
  SEEN.add(PATH)
  T = open(PATH, errors='replace').read(); C = blank(T, False); B = blank(T)
  for M in re.finditer(r'^[ \t]*#\s*include\s+"([^"]+)"', C, re.M):
    for P in ('include/' + M.group(1), 'src/' + M.group(1)):
      if os.path.exists(P): OUT.update(header_decls(P, SEEN)); break
  for M in DECL.finditer(B):
    if M.group(3).startswith('fn_') and M.group(5) == ';' and not M.group(2).strip().startswith(('return', 'else')):
      OUT[M.group(3)] = (re.sub(r'\s+', ' ', M.group(2)).strip(), re.sub(r'\s+', ' ', M.group(4)).strip())
  HDRCACHE[PATH] = OUT
  return OUT

def load_defs():
  # parameter classes of every game function definition (tools/proto_table.py), read once
  with DEF_LOCK:
    if not DEFTAB:
      import proto_table
      D, _ = proto_table.scan()
      for N, E in D.items(): DEFTAB[N] = E['cls'][1]
      DEFTAB[''] = []

def load_types():
  with TYPES_LOCK:
    if TYPESET: return
    for H in game_headers():
      T = open(H, errors='replace').read()
      for M in re.finditer(r'\}\s*(\w+)\s*;|typedef\s+[^;{(]*?\b(\w+)\s*(?:\[[^\]]*\]\s*)*;|typedef[^;{]*\(\s*\*\s*(\w+)\s*\)|\b(?:struct|union|class)\s+(\w+)\s*(?::[^{;]*)?\{', T):
        TYPESET.add(M.group(1) or M.group(2) or M.group(3) or M.group(4))
      ANON.update(anon_names(blank(T)))

# ---- shapes and sites --------------------------------------------------------------------------------------------

class Site:
  pass

def find_shapes(B):
  OUT = []
  for M in re.finditer(r'&(fn_[0-9A-F]{8})\)', B):
    I = M.start()
    if I < 1 or B[I - 1] != ')': continue
    O = match_back(B, I - 1)
    if O < 2 or B[O - 2:O] != '(*': continue
    START = O - 2; E = M.end(); TY = (O + 1, I - 1)
    # unwrap (*(T)&(*(T)&...fn)) to any depth, the outermost type is the one the call uses
    while START >= 2 and B[START - 1] == '&' and B[START - 2] == ')':
      O2 = match_back(B, START - 2)
      if O2 >= 2 and B[O2 - 2:O2] == '(*' and E < len(B) and B[E] == ')':
        TY = (O2 + 1, START - 2); START = O2 - 2; E += 1
      else: break
    OUT.append((START, E, M.group(1), TY))
  return OUT

def build_sites(T, B, PLAIN=None):
  # record mode passes a set of functions whose shapes and ordinary calls both become sites
  SITES = []
  for START, E, NAME, TYR in find_shapes(B):
    if PLAIN is not None and NAME not in PLAIN: continue
    S = Site(); S.name = NAME; S.start = START; S.hend = E; S.shape = True; S.tys = T[TYR[0]:TYR[1]]
    SITES.append(S)
  if PLAIN:
    for M in re.finditer(r'(?<![\w&.>])(%s)\s*\(' % '|'.join(sorted(PLAIN)), B):
      LS = B.rfind('\n', 0, M.start()) + 1
      PRE = B[LS:M.start()].strip()
      # a dereference after an operator and a cast are calls too, a pointer return type before a name is a declaration
      if PRE and not re.search(r'([=(,;!&|?:+\-/<>{}\[\]%^)]|\breturn|\belse|\bcase)$', PRE) \
          and not re.search(r'(^|[=(,;!&|?:+\-/<>{}\[\]%^]|\breturn)\s*\*$', PRE): continue
      S = Site(); S.name = M.group(1); S.start = M.start(1); S.hend = M.end(1); S.shape = False; S.tys = None
      SITES.append(S)
  SITES.sort(key=lambda S: S.start)
  for N, S in enumerate(SITES):
    S.id = N
    S.fp = fnptr(S.tys) if S.tys else None
    if S.shape: S.call = B[S.hend:S.hend + 1] == '('
    else: S.call = True
    if S.call:
      S.cparen = B.index('(', S.hend)
      S.close = match_fwd(B, S.cparen)
      if S.close < 0: S.call = False
    S.multiline = '\n' in T[S.start:S.hend]
    S.args = split_ranges(B, S.cparen + 1, S.close) if S.call else []
    S.line = T.count('\n', 0, S.start) + 1
    S.endline = T.count('\n', 0, S.close if S.call else S.hend) + 1
    S.end = S.close + 1 if S.call else S.hend
    S.rcol = None
  STACK = []
  for S in SITES:
    while STACK and STACK[-1].end <= S.start: STACK.pop()
    S.depth = len(STACK)
    STACK.append(S)
  return SITES

class Plan:
  def __init__(P):
    P.kept = None; P.casts = {}; P.typed = None
  def copy(P):
    Q = Plan(); Q.kept = P.kept; Q.casts = dict(P.casts); Q.typed = P.typed
    return Q

# ---- the per-file job --------------------------------------------------------------------------------------------

class Err:
  pass

class Failed(Exception):
  pass

class Job:
  def __init__(J, F, OPTS):
    J.F = F; J.O = OPTS
    J.T0 = open(F, errors='surrogateescape').read()
    J.OBJ = unit_gate.obj_of(F)
    J.SNAP = os.path.join(unit_gate.SNAP, os.path.relpath(J.OBJ, unit_gate.OBJDIR))
    J.CMD = None; J.NCOMP = 0; J.hard = None
    J.tmpdir = os.path.join(OPTS.tmp, '%s_%d' % (os.path.basename(F)[:-2], os.getpid()))
    J.log = dict(file=F, status='', shapes=0, plain=0, typed=0, kept=0, kept_list=[], casts=[], passes=0, compiles=0)

  # ---- compiling
  def command(J):
    # the exact ninja command chain (compile, then the alias post-processing), without the dep step
    if J.CMD is None:
      CMD = subprocess.run(['ninja', '-t', 'commands', J.OBJ], capture_output=True, text=True).stdout.strip().splitlines()
      if not CMD: raise Failed('no ninja command')
      J.CMD = re.sub(r'&& "?[^&]*transform_dep\.py"?[^&]*', '', CMD[-1])
    return J.CMD

  def compile(J, TEXT, MAXERR=1):
    J.NCOMP += 1
    D = J.tmpdir
    shutil.rmtree(D, ignore_errors=True); os.makedirs(D)
    SRC = os.path.join(D, os.path.basename(J.F))
    open(SRC, 'w', errors='surrogateescape').write(TEXT)
    BASE = os.path.splitext(J.OBJ)[0]
    C = J.command().replace(BASE + '.', os.path.join(D, os.path.basename(BASE)) + '.').replace('-o ' + os.path.dirname(J.OBJ) + ' ', '-o ' + D + ' ')
    C = C.replace('-maxerrors 1', '-maxerrors %d' % MAXERR)
    C = re.sub(r'-c \S+', lambda M: '-c ' + SRC, C, count=1)
    C = C.replace('mwcceppc.exe ', 'mwcceppc.exe -pragma "require_prototypes on" ', 1)
    R = subprocess.run(C, shell=True, capture_output=True, text=True, errors='replace')
    OBJ = os.path.join(D, os.path.basename(J.OBJ))
    return (R.returncode == 0 and os.path.exists(OBJ)), (R.stdout + R.stderr).replace('\r', ''), OBJ

  def identical(J, TEXT):
    OK, OUT, OBJ = J.compile(TEXT)
    if not OK: return 'fail'
    D = unit_gate.compare(J.SNAP, OBJ)
    return 'same' if not D else D

  # ---- declarations visible at a position
  def setup_decls(J):
    J.B = blank(J.T0); J.C = blank(J.T0, False)
    J.anon = ANON | anon_names(J.B)
    J.decls = collections.defaultdict(list)
    for M in re.finditer(r'^[ \t]*#\s*include\s+"([^"]+)"', J.C, re.M):
      for P in ('include/' + M.group(1), 'src/' + M.group(1)):
        if os.path.exists(P):
          for N, (R, PA) in header_decls(P).items(): J.decls[N].append((M.start(), R, PA))
          break
    for M in DECL.finditer(J.B):
      N = M.group(3)
      if N.startswith('fn_') and not M.group(2).strip().startswith(('return', 'else')):
        J.decls[N].append((M.start(), re.sub(r'\s+', ' ', M.group(2)).strip(), re.sub(r'\s+', ' ', M.group(4)).strip()))
    for N in J.decls: J.decls[N].sort(key=lambda X: X[0])
    DEFS = [(M.start(), M.group(1)) for M in GENDEF.finditer(J.B) if M.group(1) not in ('if', 'while', 'for', 'switch')]
    J.defpos = [X[0] for X in DEFS]; J.defname = [X[1] for X in DEFS]

  def decl_at(J, NAME, POS):
    L = J.decls.get(NAME)
    if not L: return None
    BEST = L[0]
    for X in L:
      if X[0] < POS: BEST = X
    PS = BEST[2]
    return BEST[1], ([] if PS in ('', 'void') else [param_type(X) for X in split_top(PS)]), '...' in PS

  def func_at(J, POS):
    I = bisect.bisect_right(J.defpos, POS) - 1
    return J.defname[I] if I >= 0 else ''

  # ---- rendering a plan
  def render(J, PLAN, WANTMAP=False):
    T0 = J.T0; B = J.B; ED = []
    for S in J.sites:
      P = PLAN[S.id]
      if P.kept: continue
      if S.shape:
        ED.append((S.start, S.hend, 2, 0, '(%s)%s' % (P.casts[('c',)], S.name) if ('c',) in P.casts else S.name))
      if not S.call: continue
      for K, CT in P.casts.items():
        if K[0] == 'a' and K[1] < len(S.args): ED += J.arg_edits(S, K[1], CT)
      if ('r',) in P.casts:
        PAR = B[S.close + 1:S.close + 41].lstrip().startswith(('->', '.', '['))
        ED.append((S.start, S.start, 1, S.depth, ('((%s)' if PAR else '(%s)') % P.casts[('r',)]))
        if PAR: ED.append((S.close + 1, S.close + 1, 0, -S.depth, ')'))
    ED.sort(key=lambda E: (E[0], E[2], E[3]))
    OUT = []; CUR = 0
    for A, E, ORD, KEY, TX in ED:
      if A < CUR: raise Failed('overlapping edits at %d' % A)
      OUT.append(T0[CUR:A]); OUT.append(TX); CUR = E
    OUT.append(T0[CUR:])
    TEXT = ''.join(OUT)
    if not WANTMAP: return TEXT
    POS = [E[0] for E in ED]; CUM = list(itertools.accumulate(len(E[4]) - (E[1] - E[0]) for E in ED))
    def rpos(P, STRICT=False):
      K = bisect.bisect_left(POS, P) if STRICT else bisect.bisect_right(POS, P)
      return P + (CUM[K - 1] if K else 0)
    for S in J.sites:
      S.rcol = None
      if S.call and not PLAN[S.id].kept:
        S.rcol = rpos(S.close) - rpos(J.T0.rfind('\n', 0, S.close) + 1, True)
    return TEXT

  def arg_edits(J, S, I, CT):
    T0 = J.T0; B = J.B
    A, E = S.args[I]
    while A < E and T0[A] in ' \t\n': A += 1
    while E > A and T0[E - 1] in ' \t\n': E -= 1
    if A >= E: return []
    if B[A] == '(':
      JJ = match_fwd(B, A)
      if 0 < JJ < E - 1 and is_type_text(B[A + 1:JJ]) and is_atom(B, JJ + 1, E):
        if norm_ty(B[A + 1:JJ]) == norm_ty(CT): return []
        return [(A, JJ + 1, 2, 0, '(%s)' % CT)]
    if is_atom(B, A, E): return [(A, A, 1, S.depth, '(%s)' % CT)]
    return [(A, A, 1, S.depth, '(%s)(' % CT), (E, E, 0, -S.depth, ')')]

  # ---- reading mwcc errors
  def parse_errors(J, OUT, RENDERED):
    LINES = RENDERED.split('\n'); ERRS = []
    L = OUT.split('\n'); CUR = None
    for I, X in enumerate(L):
      if X.startswith('#    File:'): CUR = X
      M = re.match(r'(#\s+(\d+): )(.*)$', X)
      if not (M and I + 1 < len(L) and re.match(r'#\s+Error:', L[I + 1])): continue
      if CUR is not None and os.path.basename(J.F) not in CUR: continue
      E = Err(); E.line = int(M.group(2)); E.echo = M.group(3).strip()
      CI = L[I + 1].find('^')
      E.col = CI - len(M.group(1)) if CI >= 0 else None
      MSG = []
      for Y in L[I + 2:I + 8]:
        if Y.startswith('###') or re.match(r'#\s+\d+: ', Y) or not Y.startswith('#'): break
        MSG.append(Y[1:].strip())
      E.msg = ' '.join(MSG)
      RL = LINES[E.line - 1] if 0 < E.line <= len(LINES) else ''
      # mwcc echoes a window of a long line, so find it in the rendered line
      IDX = RL.find(E.echo) if E.echo else -1
      E.ok = E.col is not None and IDX >= 0
      E.abscol = IDX + E.col if E.ok else None
      ERRS.append(E)
    return ERRS

  # ---- main
  def run(J):
    load_types(); load_defs()
    J.setup_decls()
    J.protos = list(J.O.protos)
    if J.protos:
      # every other function of the included headers that this file still declares locally moves to the header too,
      # or its old prototype clashes with the header's
      for H in J.O.include:
        HP = 'include/' + H
        if not os.path.exists(HP): continue
        for N in sorted(set(re.findall(r'\b(fn_[0-9A-F]{8})\s*\(', open(HP).read())) - set(J.protos)):
          for M in re.finditer(r'^[ \t]*(?:extern\s+(?:"[^"\n]*"\s+)?)?(?:static\s+)?([A-Za-z_][\w \t\*]*?)\b%s\s*\([^;{}]*\)\s*;' % N, J.B, re.M):
            if not M.group(1).strip().startswith(('return', 'else', 'do')): J.protos.append(N); break
      J.log['protos'] = J.protos
      J.T0 = J.prep_protos(); J.setup_decls()
    J.sites = build_sites(J.T0, J.B, set(J.protos) if J.protos else None)
    for S in J.sites:
      if not S.shape and S.name in getattr(J, 'oldproto', {}): S.fp = J.oldproto[S.name]
    J.log['shapes'] = sum(1 for S in J.sites if S.shape)
    if not J.sites: J.log['status'] = 'no sites'; return J.log
    J.PLAN = {S.id: Plan() for S in J.sites}
    J.pre_filter()
    try:
      if J.arity: raise Failed('; '.join(J.arity[:3]) + (' (keep these prototypes or fix the call)' if J.arity else ''))
      if not J.fix_loop(): raise Failed(J.hard or 'fix loop did not converge')
      J.prune()
      J.log['casts_after_prune'] = sum(len(J.PLAN[S.id].casts) for S in J.active())
      J.gate_stage()
      J.finalize()
    except Failed as X:
      J.log['status'] = 'failed: %s' % X
    J.log['compiles'] = J.NCOMP
    shutil.rmtree(J.tmpdir, ignore_errors=True)
    return J.log

  def prep_protos(J):
    # record mode: drop the local prototypes of the functions and include their headers (a second include after
    # `#pragma cplusplus on` brings in the c++ part of a header)
    T = J.T0; OUT = []; DROPPED = False; J.oldproto = {}
    DECLRE = re.compile(r'^([ \t]*)((?:extern\s+(?:"[^"\n]*"\s+)?)?(?:static\s+)?[A-Za-z_][\w \t\*]*?\b(?:%s)\s*\([^;{}]*\)\s*;)[ \t]*' % '|'.join(sorted(J.protos)))
    for L, X in zip(T.split('\n'), J.B.split('\n')):
      CHANGED = False
      while True:
        M = DECLRE.match(X)
        if not M or M.group(2).lstrip().startswith(('return', 'else')): break
        D = re.match(r'(?:extern\s+(?:"[^"\n]*"\s+)?)?(?:static\s+)?(.*?)\b(fn_[0-9A-F]{8})\s*\((.*)\)\s*;', L[:M.end()].strip(), re.S)
        if D:
          PS = split_top(D.group(3))
          J.oldproto.setdefault(D.group(2), (D.group(1).strip(), [] if PS in ([], ['void']) else [param_type(Q) for Q in PS]))
        L = L[M.end():]; X = X[M.end():]; CHANGED = True
      if CHANGED:
        DROPPED = True
        if not L.strip(): continue
      if L.strip() == '}' and DROPPED and len(OUT) > 0 and OUT[-1].strip() == 'extern "C" {': OUT.pop(); continue
      OUT.append(L)
    T = '\n'.join(OUT)
    for H in J.O.include:
      INC = '#include "%s"' % H
      if INC not in T:
        K = 0
        for M in re.finditer(r'^#include "[^"\n]*"[ \t]*\n', T, re.M):
          if K and M.start() != K: break
          K = M.end()
        T = T[:K] + INC + '\n' + T[K:]
      HP = 'include/' + H
      if os.path.exists(HP) and '_CPP' in open(HP).read():
        M = re.search(r'^#pragma cplusplus on[^\n]*\n', T, re.M)
        if M and INC not in T[M.end():]: T = T[:M.end()] + INC + '\n' + T[M.end():]
    return T

  def pre_filter(J):
    J.arity = []
    for S in J.sites:
      P = J.PLAN[S.id]
      S.decl = J.decl_at(S.name, S.start)
      if S.multiline: P.kept = 'multiline shape'; continue
      DP = DEFTAB.get(S.name)
      if S.call and DP is not None and '...' not in DP and len(S.args) != len(DP):
        WHY = 'argument count differs from the definition (call %d, definition %d)' % (len(S.args), len(DP))
        if S.shape: P.kept = WHY
        else: J.arity.append('%s line %d: %s' % (S.name, S.line, WHY))
        continue
      if S.decl is None:
        if S.shape: P.kept = 'no prototype (no declaration found)'
        continue
      if S.call and not S.decl[2] and len(S.args) != len(S.decl[1]):
        WHY = 'argument count differs from the in-scope prototype (call %d, prototype %d)' % (len(S.args), len(S.decl[1]))
        if S.shape: P.kept = WHY
        else: J.arity.append('%s line %d: %s' % (S.name, S.line, WHY))

  def active(J):
    return [S for S in J.sites if not J.PLAN[S.id].kept]

  def keep(J, S, WHY):
    if S.shape: J.PLAN[S.id].kept = WHY; return 1
    J.hard = WHY
    return 0

  # ---- fix loop: one compile per pass, every mapped error gets its next candidate cast
  def fix_loop(J):
    for PASS in range(80):
      J.log['passes'] = PASS + 1
      TEXT = J.render(J.PLAN, True)
      OK, OUT, OBJ = J.compile(TEXT, 500)
      if OK: return True
      ERRS = J.parse_errors(OUT, TEXT)
      SM = {(S.endline, S.rcol): S for S in J.active() if S.call}
      CHG = 0; SEEN = set()
      for E in ERRS:
        if not E.ok: continue
        K = (E.line, E.abscol, E.msg)
        if K in SEEN: continue
        SEEN.add(K)
        S = SM.get((E.line, E.abscol))
        CHG += J.handle(E, S)
      if CHG == 0 and not J.rescue():
        J.hard = J.hard or 'no cast resolves: ' + '; '.join('line %d: %s' % (E.line, E.msg[:90]) for E in ERRS[:3])
        return False
    return False

  def ty_eq(J, D, M):
    # a declared type against a type as mwcc prints it
    if norm_ty(D) == norm_ty(M): return True
    A = re.fullmatch(r'(?:const\s+)?struct\s*(\*+)', M.strip())
    if A:
      BASE = re.sub(r'\b(const|volatile)\b|\*', '', D).strip()
      return BASE in J.anon and D.count('*') == len(A.group(1))
    return False

  def ret_cand(J, S):
    P = J.PLAN[S.id]
    return ('r',) not in P.casts and S.fp is not None and S.decl is not None and norm_ty(S.fp[0]) != norm_ty(S.decl[0]) and norm_ty(S.fp[0]) != 'void'

  def arg_cands(J, S, Y):
    P = J.PLAN[S.id]
    if not S.decl: return []
    return [I for I, PT in enumerate(S.decl[1]) if I < len(S.args) and ('a', I) not in P.casts and '&' not in PT and J.ty_eq(PT, Y)]

  def incompatible(J, A, Q):
    NA, NQ = norm_ty(A), norm_ty(Q)
    if re.search(r'\bconst\b', A) and not re.search(r'\bconst\b', Q) and '*' in A: return True
    if NA == NQ: return False
    PA, PQ = '*' in NA or '(' in NA or '[' in NA, '*' in NQ or '(' in NQ
    if PA and PQ:
      return NQ != 'void*' and (NA.rstrip('*') != NQ.rstrip('*') or NA.count('*') != NQ.count('*'))
    return PA != PQ

  def handle(J, E, S):
    MSG = E.msg
    M = re.match(r"function call '(\w+)\((.*)\)' does not\s+match\s+'\w+\((.*)\)'", MSG)
    if M and S is not None and S.name == M.group(1):
      P = J.PLAN[S.id]
      AT = split_top(M.group(2)); QT = split_top(M.group(3))
      if len(AT) != len(QT): return J.keep(S, 'argument count differs (call %d, declaration %d)' % (len(AT), len(QT)))
      N = 0
      for I, (A, Q) in enumerate(zip(AT, QT)):
        if ('a', I) in P.casts or I >= len(S.args) or not S.decl or I >= len(S.decl[1]) or not J.incompatible(A, Q): continue
        if '&' in S.decl[1][I]: return J.keep(S, 'reference parameter in the declaration (%s)' % S.decl[1][I])
        P.casts[('a', I)] = S.decl[1][I]; N += 1
      if N: return 1
      if J.ret_cand(S): P.casts[('r',)] = S.fp[0]; return 1
      return J.keep(S, 'unresolved: ' + MSG[:110])
    if M and S is None:
      # a call of a function that is not a site: the mismatching arguments are results of sites nested in it
      AT = split_top(M.group(2)); QT = split_top(M.group(3)); N = 0
      for I, (A, Q) in enumerate(zip(AT, QT)):
        if len(AT) == len(QT) and J.incompatible(A, Q):
          for T in J.active():
            if T.call and T.line <= E.line <= T.endline and J.ret_cand(T) and J.ty_eq(T.decl[0], A):
              J.PLAN[T.id].casts[('r',)] = T.fp[0]; N += 1; break
      if N: return N
    M = re.match(r"illegal explicit conversion from '([^']*)' to\s+'([^']*)'", MSG)
    if M:
      for T in J.active():
        if T.shape and T.line <= E.line <= T.endline and any(norm_ty(CT) == norm_ty(M.group(2)) for CT in J.PLAN[T.id].casts.values()):
          return J.keep(T, 'unresolved: ' + MSG[:110])
    M = re.match(r"illegal implicit conversion from '([^']*)' to\s+'([^']*)'", MSG)
    if M:
      X, Y = M.group(1), M.group(2)
      if S is not None:
        C = J.arg_cands(S, Y)
        if C: J.PLAN[S.id].casts[('a', C[0])] = S.decl[1][C[0]]; return 1
        if J.ret_cand(S): J.PLAN[S.id].casts[('r',)] = S.fp[0]; return 1
      return J.line_fix(E, X, Y)
    if 'function has no prototype' in MSG and S is not None: return J.keep(S, 'no prototype')
    M = re.match(r"undefined identifier '(\w+)'", MSG)
    if M:
      for T in J.active():
        if T.shape and T.line <= E.line <= T.endline and any(re.search(r'\b%s\b' % M.group(1), CT) for CT in J.PLAN[T.id].casts.values()):
          return J.keep(T, 'unresolved: type %s is not visible at the call' % M.group(1))
    M = re.match(r"type mismatch '([^']*)' and\s+'([^']*)'", MSG)
    if M:
      for T in J.active():
        if T.call and T.line <= E.line <= T.endline and J.ret_cand(T) and (J.ty_eq(T.decl[0], M.group(1)) or J.ty_eq(T.decl[0], M.group(2))):
          J.PLAN[T.id].casts[('r',)] = T.fp[0]; return 1
    if re.search(r"expression syntax error|struct/union/class|pointer/array required|illegal operand|illegal type|' expected|not an lvalue", MSG):
      VS = [T for T in J.active() if T.shape and T.call and T.line <= E.line <= T.endline and T.decl and norm_ty(T.decl[0]) == 'void' and T.fp and norm_ty(T.fp[0]) != 'void']
      B = J.site_before(E)
      if VS and (B is None or B in VS) and 'illegal operand' in MSG:
        for T in VS: J.PLAN[T.id].kept = 'void result used (the declaration returns void, the call reads r3)'
        return len(VS)
      if B is not None:
        if J.ret_cand(B): J.PLAN[B.id].casts[('r',)] = B.fp[0]; return 1
        if B.decl and norm_ty(B.decl[0]) == 'void': return J.keep(B, 'void result used (declaration returns void)')
        return J.keep(B, 'unresolved: ' + MSG[:110])
      if S is not None and S.decl and norm_ty(S.decl[0]) == 'void': return J.keep(S, 'void result used (declaration returns void)')
    return J.line_revert(E, MSG)

  def site_before(J, E):
    for S in J.active():
      if S.call and S.endline == E.line and S.rcol is not None and 0 <= E.abscol - S.rcol <= 4: return S
    return None

  def line_fix(J, E, X, Y):
    CB = [S for S in J.active() if S.shape and not S.call and S.line <= E.line <= S.endline and ('c',) not in J.PLAN[S.id].casts]
    if CB and '(' in X and '(*)' not in X:
      for S in CB:
        FT = '%s (%s)' % (S.decl[0], ', '.join(S.decl[1])) if S.decl else None
        if len(CB) == 1 or (FT and norm_ty(FT) == norm_ty(X)):
          TY = Y
          for A, B in (('unsigned long', 'u32'), ('long', 's32'), ('unsigned char', 'u8'), ('signed char', 's8'), ('unsigned short', 'u16'), ('short', 's16')):
            TY = re.sub(r'\b%s\b' % A, B, TY)
          TY = re.sub(r'\*\s+\(', '*(', TY)
          if re.search(r'struct\s+[\*\)]|struct\s*$', TY): J.PLAN[S.id].kept = 'callback type not spellable (%s)' % Y[:60]; return 1
          J.PLAN[S.id].casts[('c',)] = TY; return 1
    for S in J.active():
      if S.call and S.line <= E.line <= S.endline and S.decl and J.ty_eq(S.decl[0], X) and J.ret_cand(S):
        J.PLAN[S.id].casts[('r',)] = S.fp[0]; return 1
    return J.line_revert(E, 'conversion %s to %s' % (X[:40], Y[:40]))

  def line_revert(J, E, MSG):
    N = 0
    for S in J.active():
      if S.shape and S.line <= E.line <= S.endline: J.PLAN[S.id].kept = 'unresolved: ' + MSG[:110]; N += 1
    return N

  def rescue(J):
    # no mapped error left: find the first shape whose plain call breaks the compile
    ACT = [S for S in J.active() if S.shape]
    def ok(N):
      PL = {K: V.copy() for K, V in J.PLAN.items()}
      for S in ACT[N:]: PL[S.id].kept = 'x'
      return J.compile(J.render(PL), 500)[0]
    if not ACT or not ok(0): return False
    LO, HI = 0, len(ACT)
    if ok(HI): return True
    while HI - LO > 1:
      MID = (LO + HI) // 2
      if ok(MID): LO = MID
      else: HI = MID
    J.PLAN[ACT[HI - 1].id].kept = 'unresolved: no cast resolves the compile error'
    return True

  # ---- minimise the casts
  def nested(J, S):
    return [T for T in J.sites if T is not S and S.call and S.cparen < T.start and T.end <= S.close + 1]

  def hit_sites(J, PL):
    # None when the plan compiles, else the set of site ids the errors point at (False when an error maps to nothing)
    TEXT = J.render(PL, True)
    OK, OUT, OBJ = J.compile(TEXT, 500)
    if OK: return None
    HIT = set(); J.err_lines = set()
    for E in J.parse_errors(OUT, TEXT):
      J.err_lines.add(E.line)
      if not E.ok: continue
      EX = [S for S in J.active() if S.call and S.endline == E.line and S.rcol is not None and 0 <= E.abscol - S.rcol <= 4]
      if EX:
        for S in EX: HIT.add(S.id); HIT.update(T.id for T in J.nested(S))
      else:
        HIT.update(S.id for S in J.active() if S.line <= E.line <= S.endline)
    return HIT

  def prune(J):
    # removes the casts the compile did not need. mwcc reports one error per call, so the sites that error are
    # given their casts back and the trial repeats until it compiles
    BASE = {K: V.copy() for K, V in J.PLAN.items()}
    WITH = [S for S in J.active() if J.PLAN[S.id].casts]
    J.log['casts_before_prune'] = sum(len(J.PLAN[S.id].casts) for S in WITH)
    if not WITH: return
    IDS = {S.id for S in WITH}; REST = set()
    def plan(KEEP):
      PL = {K: V.copy() for K, V in BASE.items()}
      for S in WITH: PL[S.id].casts = dict(KEEP.get(S.id, {}))
      return PL
    for ROUND in range(14):
      HIT = J.hit_sites(plan({I: BASE[I].casts for I in REST}))
      if HIT is None: break
      NEW = (HIT & IDS) - REST
      if not NEW: NEW = {S.id for S in J.active() if any(S.line <= L <= S.endline for L in J.err_lines)} & IDS - REST
      if not NEW: J.log['prune'] = 'skipped (an error maps to no site)'; return
      REST |= NEW
    else:
      J.log['prune'] = 'skipped (no convergence)'; return
    KEEP = {I: dict(BASE[I].casts) for I in REST}
    J.PLAN = plan(KEEP)
    # sites with several casts: try dropping each one in turn
    MULTI = [I for I in REST if len(BASE[I].casts) > 1]
    if not MULTI: return
    CUR = {I: dict(KEEP[I]) for I in KEEP}
    for R in range(max(len(BASE[I].casts) for I in MULTI)):
      TRY = {I: list(BASE[I].casts.items())[R] for I in MULTI if len(BASE[I].casts) > R}
      TRIAL = {I: dict(V) for I, V in CUR.items()}
      for I, (K, V) in TRY.items(): TRIAL[I].pop(K, None)
      HIT = J.hit_sites(plan(TRIAL))
      if HIT is None: CUR = TRIAL; continue
      for I, (K, V) in TRY.items():
        if I not in HIT: CUR[I].pop(K, None)
    PL = plan(CUR)
    if J.hit_sites(PL) is None: J.PLAN = PL
    else: J.log['prune'] = 'multi-cast pass skipped (it did not compile)'

  # ---- identity with the snapshot
  def render_subset(J, ON, OV=None):
    PL = {K: V.copy() for K, V in J.PLAN.items()}
    for S in J.sites:
      if S.id not in ON: PL[S.id].kept = PL[S.id].kept or 'off'
    for I, P in (OV or {}).items(): PL[I] = P
    return J.render(PL)

  def whole_same(J, ON, OV=None):
    OK, OUT, OBJ = J.compile(J.render_subset(set(ON), OV))
    return OK and not unit_gate.compare(J.SNAP, OBJ)

  def object_same(J):
    R = J.compile(J.render(J.PLAN))
    return R[0] and not unit_gate.compare(J.SNAP, R[2])

  def find_bad(J):
    # the sites (in order) whose plain form changes the object: the smallest failing prefix names the next one
    ALL = [S.id for S in J.active()]
    BAD = []; LO = 0; N = len(ALL)
    while True:
      REST = [I for I in ALL if I not in BAD]
      if J.whole_same(REST) or not REST or LO >= N: return BAD
      LO2, HI = LO, N
      while HI - LO2 > 1:
        MID = (LO2 + HI) // 2
        if J.whole_same([I for I in ALL[:MID] if I not in BAD]): LO2 = MID
        else: HI = MID
      BAD.append(ALL[HI - 1]); LO = HI
      if len(BAD) > 150: raise Failed('too many sites change the object')

  def typed_variant(J, S, OLD, VAR):
    # the shape's own types: VAR 'ret' casts the result to the shape's return type, 'args' also casts the arguments
    # whose integer or float type differs. a pointer argument cast would only restate the caller's own type,
    # so pointer differences are never cast (that shape stays)
    P = OLD.copy(); P.kept = None; P.typed = VAR
    if norm_ty(S.fp[0]) != norm_ty(S.decl[0]) and norm_ty(S.fp[0]) != 'void': P.casts[('r',)] = S.fp[0]
    if VAR == 'args':
      for I, (A, Q) in enumerate(zip(S.fp[1], S.decl[1])):
        if I < len(S.args) and norm_ty(A) != norm_ty(Q) and not re.search(r'[\*\(&\[]', A + Q): P.casts[('a', I)] = A
    return P if P.casts != OLD.casts else None

  def minimise_typed(J, C, P):
    # keep only the typed argument casts the object needs
    for K in [K for K in list(P.casts) if K[0] == 'a']:
      Q = P.copy(); del Q.casts[K]
      if J.whole_same([X.id for X in J.active()] + [C], {C: Q}): P = Q
    return P

  def gate_stage(J):
    if not os.path.exists(J.SNAP): raise Failed('no snapshot object')
    for ROUND in range(4):
      if J.object_same(): return
      BAD = J.find_bad()
      for C in BAD: J.PLAN[C].kept = 'changes code'
      # for each site that changes code with a plain call, try the shape's own return type, then its parameter types
      for C in BAD:
        S = J.sites[C]; OLD = J.PLAN[C]
        if S.fp is not None and S.decl is not None and S.call:
          for VAR in ('ret', 'args'):
            P = J.typed_variant(S, OLD, VAR)
            if P is not None and J.whole_same([X.id for X in J.active()] + [C], {C: P}): J.PLAN[C] = J.minimise_typed(C, P); break
          else: J.PLAN[C] = Plan(); J.PLAN[C].kept = 'changes code (plain call and typed casts both change the object)'
        else:
          J.PLAN[C] = Plan(); J.PLAN[C].kept = 'changes code (plain call changes the object)'
    if not J.object_same(): raise Failed('object differs after the bisect')

  def finalize(J):
    ACT = J.active()
    J.log['plain'] = sum(1 for S in ACT if S.shape and not J.PLAN[S.id].typed)
    J.log['typed'] = sum(1 for S in ACT if S.shape and J.PLAN[S.id].typed)
    for S in J.sites:
      P = J.PLAN[S.id]
      if P.kept and S.shape:
        J.log['kept'] += 1
        J.log['kept_list'].append(dict(line=S.line, fn=J.func_at(S.start), name=S.name, kind='call' if S.call else 'callback', reason=P.kept, ty=S.tys, decl=(S.decl[0], S.decl[1]) if S.decl else None, nargs=len(S.args)))
      elif not P.kept:
        for K, CT in P.casts.items():
          J.log['casts'].append(dict(line=S.line, name=S.name, kind={'a': 'arg', 'r': 'ret', 'c': 'callback'}[K[0]], idx=K[1] if K[0] == 'a' else None,
                                      text=CT, typed=P.typed, fn=J.func_at(S.start)))
    TEXT = J.render(J.PLAN)
    if J.O.dry: J.log['status'] = 'ok (dry)'; return
    if TEXT == J.ORIGTEXT: J.log['status'] = 'unchanged'; return
    OD = J.O.orig; os.makedirs(OD, exist_ok=True)
    SAVE = os.path.join(OD, os.path.basename(J.F))
    if not os.path.exists(SAVE): shutil.copy(J.F, SAVE)
    open(J.F, 'w', errors='surrogateescape').write(TEXT)
    R = subprocess.run(['python3', 'tools/unit_gate.py', 'check', J.F], capture_output=True, text=True)
    if R.returncode or not R.stdout.startswith('OK'):
      open(J.F, 'w', errors='surrogateescape').write(J.ORIGTEXT)
      raise Failed('final gate: ' + R.stdout.strip()[:300])
    J.log['status'] = 'ok'

def run_file(F, OPTS):
  J = Job(F, OPTS)
  J.ORIGTEXT = J.T0
  try:
    return J.run()
  except Exception as X:
    J.log['status'] = 'error: %s: %s' % (type(X).__name__, X)
    return J.log

def parse_args(ARGV=None, RECORD=False):
  A = argparse.ArgumentParser()
  A.add_argument('files', nargs='+')
  A.add_argument('--jobs', type=int, default=12)
  A.add_argument('--dry', action='store_true')
  A.add_argument('--log')
  A.add_argument('--orig', default='build/call_plain/orig')
  A.add_argument('--tmp', default='build/call_plain/tmp')
  A.add_argument('--protos', default=None)
  A.add_argument('--include', default=None, help='header(s) under include/, comma separated')
  O = A.parse_args(ARGV)
  O.protos = [X for X in O.protos.split(',') if X] if O.protos else []
  O.include = [X for X in O.include.split(',') if X] if O.include else []
  if O.protos and not O.include: A.error('--protos needs --include')
  if RECORD and not O.protos: A.error('--protos is required')
  return O

def main(ARGV=None, RECORD=False):
  O = parse_args(ARGV, RECORD)
  os.makedirs(O.tmp, exist_ok=True)
  LOGS = []
  with ThreadPoolExecutor(O.jobs) as EX:
    for L in EX.map(lambda F: run_file(F, O), O.files):
      LOGS.append(L)
      print('%-8s %s shapes %d plain %d typed %d kept %d casts %d passes %d compiles %d' % (
        L['status'][:60], L['file'], L['shapes'], L['plain'], L['typed'], L['kept'], len(L['casts']), L['passes'], L['compiles']), flush=True)
  if O.log: json.dump(LOGS, open(O.log, 'w'), indent=1)
  return 0 if all(L['status'].startswith(('ok', 'unchanged', 'no sites')) for L in LOGS) else 1

if __name__ == '__main__':
  sys.exit(main())
