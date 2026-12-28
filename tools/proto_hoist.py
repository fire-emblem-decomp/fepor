#!/usr/bin/env python3
# move proto includes that only the host sees (#ifndef __MWERKS__, or the #else of #ifdef __MWERKS__) out of
# their host block so mwcc includes the header too, and drop the local declarations the header now covers
#
# usage: tools/proto_hoist.py survey [--reasons] [--out FILE] [FILE ...]
#          list every host-only proto include with the local declarations that disagree with its header.
#          --reasons also tries each include on a scratch copy and records why it stays (slow, restores files)
#        tools/proto_hoist.py apply [--dry] FILE ...
#          hoist the includes of each unit. four placements are tried per include (before the host block,
#          in place with the block split, at the first local declaration the header covers, before the
#          whole native and host pair) and the one that
#          deletes the most declarations and passes every check is kept. the file is restored on failure
#        tools/proto_hoist.py collapse FILE ...
#          hoist, then drop the native branch of each '#ifdef __MWERKS__ native #else host #endif' that holds
#          a compile error, so mwcc compiles the typed host body
#
# every kept change passes: unit_gate.py check (object identical), a require_prototypes compile (no call may
# lose its prototype, a byte gate alone misses that), host diagnostics against the file before (gcc 32 and 64
# bit, c++ when the unit is C, the Aurora headers) and for collapse rule_check.py --scan (no new [match] row).
# a header that is weaker than the unit's typed local view (a bare void * or char * where the unit names a
# type) is refused, retype the header first. run from the repo root with ninja on the PATH
import argparse, collections, csv, glob, os, pathlib, re, shutil, subprocess, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from game_symbols import IDENTIFIER
from proto_table import DECL, sig_classes
import proto_headers as PH
from unit_paths import game_sources

AURORA = 'ref/ext/portres/aurora'
TMP = 'build/proto_hoist'
INC = re.compile(r'^\s*#\s*include\s*"(game/proto/[^"]+)"\s*$')
SENT = '\0DEL'
CPPP = re.compile(r'^#if defined\(__cplusplus\) && !defined\(\w+_CPP\)$', re.M)
COND = re.compile(r'\s*#\s*(if|ifdef|ifndef|elif|else|endif)\b\s*(.*)')


# scanning

def stack_scan(LINES):
  # (line index, conditional stack) for each game/proto include
  STACK = []; OUT = []
  for I, L in enumerate(LINES):
    S = L.strip()
    M = re.match(r'#\s*(if|ifdef|ifndef|elif|else|endif)\b\s*(.*)', S)
    if M:
      K, A = M.groups()
      if K in ('if', 'ifdef', 'ifndef'): STACK.append((K, A.strip()))
      elif K == 'endif': STACK.pop()
      elif K == 'else': STACK[-1] = ('else', STACK[-1])
      elif K == 'elif': STACK[-1] = ('elif', A)
    elif re.match(r'#\s*include\s*"game/proto/', S):
      OUT.append((I, tuple(STACK)))
  return OUT


def hostonly(ST):
  def host(E):
    K, A = E
    if K == 'ifndef' and A == '__MWERKS__': return True
    if K == 'else' and A[0] == 'ifdef' and A[1] == '__MWERKS__': return True
    if K == 'else' and A[0] == 'if' and A[1] == 'defined(__MWERKS__)': return True
    return False
  return any(host(E) for E in ST)


def hostincs(TEXT):
  # the includes this tool moves: directly in an #ifndef or in the #else of an #ifdef (nested forms are left)
  R = []
  for I, ST in stack_scan(TEXT.split('\n')):
    if hostonly(ST) and ST in ((('ifndef', '__MWERKS__'),), (('else', ('ifdef', '__MWERKS__')),)): R.append(I)
  return R


def mwcc_visible(TEXT):
  # evaluates only __MWERKS__ conditionals as mwcc sees them and keeps every other conditional's text
  OUT = []; STACK = []  # each: [evaluated, branch active, branch active for the evaluated kind]
  def active(): return all(S[2] for S in STACK)
  for L in TEXT.split('\n'):
    M = COND.match(L.strip())
    if M:
      K, A = M.groups(); A = A.strip()
      if K in ('if', 'ifdef', 'ifndef'):
        V = None
        if K == 'ifdef' and A == '__MWERKS__': V = True
        elif K == 'ifndef' and A == '__MWERKS__': V = False
        elif K == 'if' and A.replace(' ', '') == 'defined(__MWERKS__)': V = True
        elif K == 'if' and A.replace(' ', '') == '!defined(__MWERKS__)': V = False
        STACK.append([V is not None, V if V is not None else True, V is not None])
        OUT.append(L if V is None and active() else ''); continue
      if K == 'else':
        S = STACK[-1]
        if S[0]: S[1] = not S[1]
        OUT.append(''); continue
      if K == 'elif':
        OUT.append(''); continue
      if K == 'endif':
        S = STACK.pop(); OUT.append(L if not S[0] and active() else ''); continue
    OUT.append(L if all(S[1] for S in STACK) else '')
  return '\n'.join(OUT)


def strip_comments(T):
  T = re.sub(r'/\*.*?\*/', lambda M: '\n' * M.group(0).count('\n'), T, flags=re.S)
  return re.sub(r'//[^\n]*', '', T)


def cpp_mode(LINES, I):
  # true when mwcc is in c++ mode at line I (#pragma cplusplus on before it)
  MODE = False
  for L in LINES[:I]:
    if re.match(r'\s*#\s*pragma\s+cplusplus\s+on\b', L): MODE = True
    elif re.match(r'\s*#\s*pragma\s+cplusplus\s+(off|reset)\b', L): MODE = False
  return MODE


HCACHE = {}


def header_decls(H, CPP=True):
  # name -> [(text, abi class)] from the mwcc-visible text of the header and its nested proto includes.
  # CPP false keeps only the C part (before the c++ guard)
  if (H, CPP) in HCACHE: return HCACHE[H, CPP]
  P = 'include/' + H; OUT = collections.defaultdict(list)
  if not os.path.exists(P): return OUT
  T = strip_comments(mwcc_visible(open(P, errors='replace').read()))
  if not CPP:
    M = CPPP.search(T)
    if M: T = T[:M.start()]
  for M in DECL.finditer(T):
    if M.group(6) != ';': continue
    N = M.group(4); RET = M.group(3).strip()
    if RET.startswith(('return', 'typedef')) or RET in ('else', 'if'): continue
    OUT[N].append((re.sub(r'\s+', ' ', M.group(0).strip()), sig_classes(RET, M.group(5))))
  for I in re.findall(r'#\s*include\s*"(game/proto/[^"]+)"', T):
    for N, V in header_decls(I, CPP).items(): OUT[N] += V
  HCACHE[H, CPP] = OUT
  return OUT


def local_decls(T):
  OUT = collections.defaultdict(list)
  for M in DECL.finditer(T):
    if M.group(6) != ';': continue
    N = M.group(4); RET = M.group(3).strip()
    if RET.startswith(('return', 'typedef')) or RET in ('else', 'if'): continue
    OUT[N].append((re.sub(r'\s+', ' ', M.group(0).strip()), sig_classes(RET, M.group(5)), T.count('\n', 0, M.start()) + 1))
  return OUT


def relation(L, H):
  def norm(S):
    S = re.sub(r'\bextern\s+("C"\s+)?', '', S); S = re.sub(r'\b(PORT_C_ENTRY|struct|const)\b', '', S)
    return re.sub(r'\s+', '', S)
  if norm(L[0]) == norm(H[0]): return 'same'
  return 'spelling' if L[1] == H[1] else 'code'


def weaker(LOCAL, HEADER):
  # true when the header gives a bare void pointer where the local view names a type
  try: L = PH.signature(LOCAL.strip().rstrip(';')); H = PH.signature(HEADER.strip().rstrip(';'))
  except Exception: return False
  if not L or not H or len(L) != len(H): return False
  def isvoid(T): return [X for X in T if X not in ('const', 'volatile')] == ['void', '*']
  def typed(T): return '*' in T and not isvoid(T) and (T.count('*') > 1 or any(X not in ('const', 'volatile', '*', 'u8', 's8', 'char', 's32', 'u32') for X in T))
  return any(isvoid(H_) and typed(L_) for L_, H_ in zip(L, H))


# survey

def survey_rows(FILES=None):
  ROWS = []
  for F in FILES or game_sources('.c', '.cpp'):
    TEXT = open(F, errors='replace').read(); LINES = TEXT.split('\n')
    INCS = [(I, ST) for I, ST in stack_scan(LINES) if hostonly(ST)]
    if not INCS: continue
    LD = local_decls(strip_comments(mwcc_visible(TEXT)))
    for I, ST in INCS:
      H = re.search(r'"(game/proto/[^"]+)"', LINES[I])[1]
      HD = header_decls(H, cpp_mode(LINES, I))
      FORM = 'ifndef' if ST == (('ifndef', '__MWERKS__'),) else 'else' if ST == (('else', ('ifdef', '__MWERKS__')),) else 'other'
      CONF = []; KINDS = set()
      for N, HS in HD.items():
        for L in LD.get(N, []):
          for X in HS:
            R = relation(L, X)
            if R != 'same': CONF.append(f'{N}[{R}] local: {L[0]} | header: {X[0]}'); KINDS.add(R)
            break
      CLASS = 'clean' if not CONF else ('spelling' if KINDS == {'spelling'} else 'code')
      ROWS.append([F, str(I + 1), H, FORM, CLASS, ' ;; '.join(CONF)])
  return ROWS


def reason_of(R, FORM):
  # one reason line per failed attempt result
  if FORM == 'other': return 'nested guard form, not touched'
  if R.startswith('WEAK '): return "header type weaker than the unit's typed local view (" + R[5:] + ')'
  if R.startswith('COMPILE '):
    M = R[8:]
    if 'does not match' in M or 'illegal implicit conversion' in M: return 'callers pass other types than the header declares: ' + M[:140]
    if 'redeclared' in M or 'overloading' in M: return 'unit definition or local declaration differs from the header: ' + M[:140]
    if 'redefined' in M: return 'unit keeps a private type that the header chain also defines: ' + M[:140]
    if 'undefined identifier' in M: return 'a declaration the unit relies on is not in the header at mwcc include position: ' + M[:140]
    return 'other compile error: ' + M[:140]
  if R.startswith('REQ '): return 'a call would lose its prototype under mwcc (the declaration is in the header C++ part and the unit is C under mwcc)'
  if R.startswith('HOST '): return 'host diagnostics worsen: ' + R[5:]
  if R.startswith('RULES '): return 'rule_check finds new steering: ' + R[6:]
  return 'compiles but code changes: ' + R.split('\n')[0][:140]


# compiling and checks

def compile_cmd(F):
  O = 'build/GFEP01/' + os.path.splitext(F)[0] + '.o'
  CMD = subprocess.run(['ninja', '-t', 'commands', O], capture_output=True, text=True).stdout.strip().splitlines()[-1]
  return CMD.split(' && ')[0].replace(' -MMD', '').replace('-maxerrors 1', '-maxerrors 100')


def compile_errors(F, EXTRA=''):
  # compile one unit with its exact ninja command into a private dir. returns (rc, output)
  D = f'{TMP}/{os.getpid()}'; shutil.rmtree(D, ignore_errors=True); os.makedirs(D)
  R = subprocess.run(re.sub(r'-o \S+', '-o ' + D, compile_cmd(F)) + EXTRA, shell=True, capture_output=True, text=True)
  shutil.rmtree(D, ignore_errors=True)
  return R.returncode, R.stdout + R.stderr


def parse_errors(T):
  # (line, source text, message) for each error
  OUT = []
  for M in re.finditer(r'#\s+(\d+): ([^\n]*)\n#\s+(Error|Warning):[^\n]*\n((?:#   [^\n]*\n?)+)', T):
    if M[3] == 'Error': OUT.append((int(M[1]), M[2], re.sub(r'\s+', ' ', M[4].replace('#', ' '))))
  return OUT


def req_calls(F):
  # calls without a prototype under #pragma require_prototypes on (an implicit int f())
  RC, T = compile_errors(F, ' -pragma "require_prototypes on"')
  return RC, re.findall(r'#\s+\d+:\s*([^\n]*)\n#\s+Error:[^\n]*\n#\s+function has no prototype', T)


def gate(F):
  R = subprocess.run(['python3', 'tools/unit_gate.py', 'check', F], capture_output=True, text=True)
  return (R.stdout + R.stderr).strip()


def host_baseline(F):
  return {M: (FAIL, DS) for M, FAIL, DS in PH.host_diagnostics(pathlib.Path(F), AURORA)}


def host_worse(F, BASE):
  for M, FAIL, DS in PH.host_diagnostics(pathlib.Path(F), AURORA):
    WAS, BEFORE = BASE[M]
    NEW = DS - BEFORE
    if (FAIL and not WAS) or NEW: return 'HOST ' + str(list(NEW.elements())[:1])[:160]
  return None


def rule_findings(F):
  R = subprocess.run(['python3', 'tools/rule_check.py', '--scan', F, '--no-write'], capture_output=True, text=True)
  M = re.search(r'(\d+) \[match\] findings', R.stdout)
  return int(M[1]) if M else 0


class Checks:
  # baselines of the file as it is now: host diagnostics, calls lacking a prototype, rule findings
  def __init__(self, F, RULES=False):
    self.F = F; self.HOST = host_baseline(F); self.REQ = req_calls(F)[1]
    self.RULES = rule_findings(F) if RULES else None

  def run(self, TEXT, SAVED, RULES=False):
    # TEXT is already written to the file. returns 'OK' or the failure text
    RC, T = compile_errors(self.F)
    if RC:
      E = parse_errors(T)
      return 'COMPILE ' + (E[0][1] + ' => ' + E[0][2] if E else T[-200:].replace('\n', ' '))
    R = gate(self.F)
    if not R.startswith('OK'): return R
    H = host_worse(self.F, self.HOST)
    if H: return H
    RC, CALLS = req_calls(self.F)
    NEW = [C for C in CALLS if C not in self.REQ]
    if RC or NEW: return 'REQ ' + str(NEW[:1])[:150]
    if RULES:
      N = rule_findings(self.F)
      if N > self.RULES: return 'RULES %d new finding(s), an unused local would steer the frame' % (N - self.RULES)
    return 'OK'


# editing

def guard_block(LINES, I):
  # the innermost conditional around line I: (start, else or None, end)
  DEPTH = 0; S = None
  for J in range(I, -1, -1):
    M = re.match(r'\s*#\s*(if|ifdef|ifndef|else|elif|endif)\b', LINES[J])
    if M:
      if M[1] == 'endif': DEPTH += 1
      elif M[1] in ('if', 'ifdef', 'ifndef'):
        if DEPTH == 0: S = J; break
        DEPTH -= 1
  DEPTH = 0; E = None; EL = None
  for J in range(S + 1, len(LINES)):
    M = re.match(r'\s*#\s*(if|ifdef|ifndef|else|elif|endif)\b', LINES[J])
    if M:
      if M[1] in ('if', 'ifdef', 'ifndef'): DEPTH += 1
      elif M[1] == 'endif':
        if DEPTH == 0: E = J; break
        DEPTH -= 1
      elif M[1] == 'else' and DEPTH == 0: EL = J
  return S, EL, E


def decl_spans(TEXT, NAMES):
  # (first line, last line, name) of each local prototype statement of NAMES that owns its lines
  VIS = strip_comments(mwcc_visible(TEXT)); OUT = []
  LINES = TEXT.split('\n')
  for M in DECL.finditer(VIS):
    if M.group(6) != ';' or M.group(4) not in NAMES: continue
    RET = M.group(3).strip()
    if RET.startswith(('return', 'typedef')) or RET in ('else', 'if'): continue
    A = VIS.count('\n', 0, M.start()); B = A + M.group(0).count('\n')
    JOINED = re.sub(r'\s+', '', ' '.join(LINES[A:B + 1])); WANT = re.sub(r'\s+', '', M.group(0))
    if JOINED != WANT and not JOINED.startswith(WANT): continue
    OUT.append((A, B, M.group(4)))
  return OUT


def tidy(L):
  # drop wrappers and guards that only held deleted declarations, then the sentinels
  def blank(X): return X == SENT or not X.strip()
  CH = True
  while CH:
    CH = False; OUT = []; J = 0
    while J < len(L):
      X = L[J]
      OP = re.match(r'\s*(extern "C" \{|PORT_C_BEGIN|#\s*ifdef\s+__MWERKS__)\s*$', X)
      if OP:
        K = J + 1; DELS = False
        while K < len(L) and blank(L[K]): DELS |= L[K] == SENT; K += 1
        if DELS and K < len(L):
          CL = {'extern "C" {': r'\}\s*$', 'PORT_C_BEGIN': r'PORT_C_END\s*$'}.get(OP[1].strip(), r'#\s*(endif|else)\b')
          if re.match(CL, L[K].strip()):
            if OP[1].startswith('#') and re.match(r'#\s*else\b', L[K].strip()):
              OUT.append('#ifndef __MWERKS__'); J = K + 1; CH = True; continue
            J = K + 1; CH = True; continue
      OUT.append(X); J += 1
    L = OUT
  # sentinels: drop one blank neighbour when both sides are blank
  OUT = []
  for J, X in enumerate(L):
    if X == SENT:
      if OUT and not OUT[-1].strip() and J + 1 < len(L) and not L[J + 1].strip() and L[J + 1] != SENT: L[J + 1] = SENT
      continue
    OUT.append(X)
  return OUT


def edit(TEXT, INCS, PLACE):
  # hoist the includes at the 0-based lines INCS. PLACE: 'front' (before the host block), 'place' (in place,
  # the block is split), 'early' (at the first top-level local declaration the header covers) or 'top'
  # (before the whole '#ifdef __MWERKS__ native #else host' pair, so native code sees the header too).
  # returns (text, number of deleted declaration lines, names whose header type is weaker than the local one)
  LINES = TEXT.split('\n')
  HDR = lambda I: INC.match(LINES[I])[1]
  ALLN = set()
  for I in INCS: ALLN |= set(header_decls(HDR(I), True).keys())
  SPANS = decl_spans(TEXT, ALLN)
  GD = []; D = 0
  for L in LINES:
    M = re.match(r'\s*#\s*(if|ifdef|ifndef|endif)\b', L)
    if M and M[1] == 'endif': D -= 1
    GD.append(D)
    if M and M[1] != 'endif': D += 1
  POS = {}; EARLY = {}; ALL = set()
  for I in INCS:
    if PLACE == 'front': POS[I] = guard_block(LINES, I)[0]
    elif PLACE == 'early':
      C = [A for A, B, N in SPANS if A < I and GD[A] == 0 and LINES[A][:1] not in (' ', '\t') and N in header_decls(HDR(I), cpp_mode(LINES, A))]
      POS[I] = min(C) if C else I
      if C and LINES[I] not in EARLY.get(min(C), []): EARLY.setdefault(min(C), []).append(LINES[I])
      if C: ALL.add(LINES[I])
    else: POS[I] = I
  NAMES = set()
  for I in INCS: NAMES |= set(header_decls(HDR(I), cpp_mode(LINES, POS[I])).keys())
  DEL = set(); WEAK = []
  for A, B, N in SPANS:
    if N in NAMES:
      for J in range(A, B + 1): DEL.add(J)
      HD = None
      for I in INCS:
        HD = header_decls(HDR(I), cpp_mode(LINES, POS[I])).get(N)
        if HD: break
      if HD and weaker(' '.join(LINES[A:B + 1]), HD[0][0]): WEAK.append(N)
  INCS = set(INCS)
  BLOCKS = {}
  for I in INCS:
    S, EL, E = guard_block(LINES, I); BLOCKS.setdefault((S, EL, E), []).append(I)
  REPL = {}
  for (S, EL, E), IS in BLOCKS.items():
    IS = sorted(IS)
    if EL: A = [LINES[J] for J in range(S + 1, EL) if J not in DEL]; B = [(J, LINES[J]) for J in range(EL + 1, E)]
    else: A = None; B = [(J, LINES[J]) for J in range(S + 1, E)]
    NEW = []
    if EL:
      HOISTED = [LINES[J] for J in IS if not (PLACE == 'early' and LINES[J] in ALL)]
      if PLACE == 'top': NEW += HOISTED
      if any(L.strip() for L in A): NEW += [LINES[S]] + A + ['#endif']
      if PLACE != 'top': NEW += HOISTED
      REST = [L for J, L in B if J not in IS]
      if any(L.strip() for L in REST): NEW += ['#ifndef __MWERKS__'] + REST + ['#endif']
    else:
      CUR = []
      if PLACE == 'front': NEW.extend(LINES[J] for J in IS)
      for J, L in B:
        if J in IS and PLACE == 'front': continue
        if J in IS and PLACE == 'early' and LINES[J] in ALL: continue
        if J in IS:
          if any(X.strip() for X in CUR): NEW.extend([LINES[S]] + CUR + ['#endif'])
          CUR = []; NEW.append(L)
        elif J not in DEL: CUR.append(L)
      if any(X.strip() for X in CUR): NEW.extend([LINES[S]] + CUR + ['#endif'])
    REPL[S] = (E, NEW)
  OUT = []; J = 0
  while J < len(LINES):
    if J in REPL:
      E, NEW = REPL[J]; OUT += NEW; J = E + 1; continue
    if J in EARLY: OUT.extend(EARLY[J])
    if J in DEL: OUT.append(SENT); J += 1; continue
    OUT.append(LINES[J]); J += 1
  return '\n'.join(tidy(OUT)), len(DEL), WEAK


def trial(F, TEXT, INCS, CK, PREF=None):
  # try the four placements. returns (new text, result, deleted lines) of the best passing one, else the failure
  # of placement PREF (the last one tried when PREF is None)
  BEST = None; LAST = (TEXT, 'none', 0); FAILS = {}
  for PLACE in ('front', 'place', 'early', 'top'):
    NEW, ND, WEAK = edit(TEXT, INCS, PLACE)
    if WEAK: FAILS[PLACE] = LAST = (NEW, 'WEAK ' + ','.join(WEAK)[:150], ND); continue
    open(F, 'w').write(NEW)
    try: R = CK.run(NEW, TEXT)
    finally: open(F, 'w').write(TEXT)
    if R == 'OK' and (BEST is None or ND > BEST[2]): BEST = (NEW, R, ND)
    FAILS[PLACE] = LAST = (NEW, R, ND)
  return BEST or FAILS.get(PREF) or LAST


def apply_file(F, DRY=False):
  # returns [(file, include, result)]. everything at once first, then one include at a time
  T0 = open(F, errors='replace').read(); INCS = hostincs(T0)
  if not INCS: return []
  CK = Checks(F); LOG = []
  NEW, R, _ = trial(F, T0, set(INCS), CK)
  if R == 'OK':
    if not DRY: open(F, 'w').write(NEW)
    return [(F, 'all', 'OK')]
  CUR = T0; SEEN = []
  while True:
    PICKED = False
    for I in hostincs(CUR):
      KEY = CUR.split('\n')[I].strip()
      if KEY in SEEN: continue
      SEEN.append(KEY)
      NEW, R, _ = trial(F, CUR, {I}, CK)
      LOG.append((F, KEY, R.split('\n')[0][:200]))
      if R == 'OK': CUR = NEW; PICKED = True; break
    if not PICKED: break
  if CUR != T0 and not DRY: open(F, 'w').write(CUR)
  return LOG


# collapse

def collapse_text(TEXT, ERRLINES):
  # replace each '#ifdef __MWERKS__ native #else host #endif' that holds an error line by its host branch
  LINES = TEXT.split('\n'); MARK = {}
  for LN in ERRLINES:
    I = LN - 1
    if not (0 <= I < len(LINES)): continue
    D = 0
    for J in range(I, -1, -1):
      M = re.match(r'\s*#\s*(if|ifdef|ifndef|else|elif|endif)\b', LINES[J])
      if M:
        if M[1] == 'endif': D += 1
        elif M[1] in ('if', 'ifdef', 'ifndef'):
          if D == 0:
            if re.match(r'\s*#\s*ifdef\s+__MWERKS__\s*$', LINES[J]):
              _, EL, E = guard_block(LINES, J)
              if EL and J < I < EL: MARK[J] = (EL, E); break
            continue
          D -= 1
  if not MARK: return None
  KEEP = {S: V for S, V in MARK.items() if not any(O < S < MARK[O][1] for O in MARK if O != S)}
  OUT = []; J = 0
  while J < len(LINES):
    if J in KEEP:
      EL, E = KEEP[J]; OUT += LINES[EL + 1:E]; J = E + 1; continue
    OUT.append(LINES[J]); J += 1
  return '\n'.join(OUT)


def collapse_one(F, KEY):
  # hoist the include line KEY and collapse native branches until it compiles. 'OK' keeps the file changed
  T0 = open(F, errors='replace').read()
  IDX = [I for I in hostincs(T0) if KEY in T0.split('\n')[I]]
  if not IDX: return 'gone'
  H = INC.match(T0.split('\n')[IDX[0]])[1]
  LD = local_decls(strip_comments(mwcc_visible(T0)))
  for N, HS in header_decls(H, cpp_mode(T0.split('\n'), IDX[0])).items():
    for L in LD.get(N, []):
      if weaker(L[0], HS[0][0]): return 'WEAK ' + N
  CK = Checks(F, RULES=True)
  CAND = edit(T0, {IDX[0]}, 'front')[0]
  try:
    for _ in range(8):
      open(F, 'w').write(CAND)
      RC, T = compile_errors(F)
      if RC == 0: break
      E = parse_errors(T)
      NXT = collapse_text(CAND, [X[0] for X in E])
      if not NXT or NXT == CAND: return 'stuck: ' + (E[0][2][:100] if E else T[-100:].replace('\n', ' '))
      CAND = NXT
    else: return 'too many rounds'
    R = CK.run(CAND, T0)
    if R != 'OK':
      return R.split('\n')[0][:200]
    # the dropped native branch must not leave an unused local that now only steers the frame
    N1 = rule_findings(F)
    if N1 > CK.RULES: return 'RULES %d new finding(s)' % (N1 - CK.RULES)
    return 'OK'
  except BaseException:
    open(F, 'w').write(T0)
    raise


def collapse_file(F):
  T0 = open(F, errors='replace').read(); KEYS = []
  for I in hostincs(T0):
    M = INC.match(T0.split('\n')[I]); KEYS.append(M[0].strip() if M else None)
  for K in dict.fromkeys(KEYS):
    if not K: continue
    BEFORE = open(F, errors='replace').read()
    R = collapse_one(F, K)
    if R != 'OK': open(F, 'w').write(BEFORE)
    print(F, K, R[:200], sep='\t', flush=True)


# commands

def cmd_survey(ARGS):
  ROWS = survey_rows(ARGS.files or None)
  HEAD = ['file', 'line', 'header', 'form', 'conflict class', 'local declarations that disagree with the header']
  OUT = open(ARGS.out, 'w', newline='') if ARGS.out else sys.stdout
  W = csv.writer(OUT, delimiter='\t', quoting=csv.QUOTE_NONE, escapechar=chr(92), lineterminator='\n')
  if not ARGS.reasons:
    W.writerow(HEAD)
    for R in ROWS: W.writerow(R)
    print(f'{len(ROWS)} proto includes only the host sees in {len({R[0] for R in ROWS})} sources', file=sys.stderr)
    return 0
  # a repeated include of one header is matched by header, so each repeat gets the result of its own turn
  W.writerow(HEAD + ['why it stays'])
  COUNT = collections.Counter()
  for F in sorted({R[0] for R in ROWS}):
    T0 = open(F, errors='replace').read(); CK = Checks(F)
    BYHDR = collections.defaultdict(list)
    for I in hostincs(T0): BYHDR[INC.match(T0.split('\n')[I])[1]].append(I)
    for R in [R for R in ROWS if R[0] == F]:
      if R[3] == 'other': W.writerow(R + [reason_of('', 'other')]); continue
      IDX = BYHDR[R[2]]; N = COUNT[F, R[2]]; COUNT[F, R[2]] += 1
      I = IDX[min(N, len(IDX) - 1)]
      NEW, RES, _ = trial(F, T0, {I}, CK, 'top' if R[3] == 'else' else 'front')
      W.writerow(R + [('passes alone, run apply' if RES == 'OK' else reason_of(RES, R[3]))])
      OUT.flush()
  return 0


def cmd_apply(ARGS):
  for F in ARGS.files:
    for L in apply_file(F, ARGS.dry): print(*L, sep='\t', flush=True)
  return 0


def cmd_collapse(ARGS):
  for F in ARGS.files: collapse_file(F)
  return 0


def main():
  AP = argparse.ArgumentParser(description='hoist host-only proto includes so mwcc sees the prototypes (see the top of the file)')
  SUB = AP.add_subparsers(dest='cmd', required=True)
  S = SUB.add_parser('survey', help='list the includes only the host sees')
  S.add_argument('--reasons', action='store_true', help='try each include and record why it stays (slow)')
  S.add_argument('--out', help='write the table here instead of stdout')
  S.add_argument('files', nargs='*', help='limit to these sources, default every src/game unit')
  A = SUB.add_parser('apply', help='hoist, drop covered declarations, check, revert on failure')
  A.add_argument('--dry', action='store_true', help='report only, leave the files unchanged')
  A.add_argument('files', nargs='+')
  C = SUB.add_parser('collapse', help='hoist and drop native branches that conflict with the header')
  C.add_argument('files', nargs='+')
  ARGS = AP.parse_args()
  os.makedirs(TMP, exist_ok=True)
  return {'survey': cmd_survey, 'apply': cmd_apply, 'collapse': cmd_collapse}[ARGS.cmd](ARGS)


if __name__ == '__main__':
  sys.exit(main())
