#!/usr/bin/env python3
# offline mwcc register allocation diagnosis for a register-only near miss
# usage: tools/regalloc_sim.py <fn> <source.c> [options]
#   compiles the candidate under cadmic's mwcc-debugger (gdb + wibo, compiler 2.6), reads the
#   interference graph, replays the colouring, maps the original function's registers
#   onto the webs and searches vreg orderings that reproduce the original assignment
# model (all of it is heuristic, see the printed assumptions):
#   webs are pushed in ascending vreg sweeps while they have < k neighbours (k=29 for gprs)
#   and coloured in reverse push order. when stuck, push the lowest cost per remaining neighbour.
#   each web takes the lowest free
#   register of (volatiles + callee-saved regs already handed out) or the next callee-saved
#   register counting down from r31. vreg numbers: params, caller locals in reverse
#   declaration order, then temps. the search only reorders vregs, it never edits the graph
# checked against the compiler's own source (docs/mwcc-internals.md): stuck ties go to the highest
#   vreg, and a physical register written by an asm statement leaves the colour set and lowers k by
#   one (--pins, detected from the source by default). GC/2.6 and GC/2.7 allocate identically
import argparse, collections, difflib, glob, os, re, shutil, subprocess, sys, tempfile, time

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SKIP_OPS = {'bl', 'stmw', 'lmw', 'mflr', 'mtlr', 'mtctr', 'bctr', 'bctrl', 'blr', 'b', 'nop'}


def die(MSG):
  sys.exit('regalloc_sim: ' + MSG)


# ---- compiler and debugger

def find_debugger(ARG):
  CANDS = [ARG] if ARG else []
  CANDS += [os.environ.get('MWCC_DEBUGGER', ''),
            os.path.join(ROOT, 'ref/ext/mwcc-debugger/mwcc_debugger.py')]
  for C in CANDS:
    if C and os.path.exists(C):
      return os.path.abspath(C)
  die('mwcc_debugger.py not found (use --debugger or MWCC_DEBUGGER)')


def cflags(EXTRA, SRCDIR, VER):
  return ('-nodefaults -proc gekko -align powerpc -enum int -fp hardware -Cpp_exceptions off -RTTI off '
          '-str reuse -maxerrors 1 -nosyspath -i include -i %s -fp_contract on -O4,p -inline auto %s'
          % (SRCDIR, EXTRA)).split()


def compile_obj(SRC, OUT, VER, EXTRA):
  CMD = ['build/tools/wibo', 'build/compilers/GC/%s/mwcceppc.exe' % VER] + cflags(EXTRA, os.path.dirname(os.path.abspath(SRC)), VER)
  CMD += ['-c', os.path.abspath(SRC), '-o', OUT]
  P = subprocess.run(CMD, cwd=ROOT, capture_output=True, text=True)
  if P.returncode:
    die('compile failed (%s):\n%s' % (VER, '\n'.join(L for L in (P.stdout + P.stderr).split('\n') if L.startswith('#'))[:2000]))


def run_debugger(SRC, CNAME, OUTDIR, DEBUGGER, VER, EXTRA):
  os.makedirs(OUTDIR, exist_ok=True)
  FLAGS = ' '.join(cflags(EXTRA, os.path.dirname(os.path.abspath(SRC)), VER))
  OBJ = os.path.join(OUTDIR, 'dbg.o')
  CMD = ['gdb', '-batch', '-nx', '-ex', 'py FUNCTION_NAME = "%s"; OUTPUT_DIR = "%s"' % (CNAME, OUTDIR),
         '-ex', 'set args build/compilers/GC/%s/mwcceppc.exe %s -c %s -o %s' % (VER, FLAGS, os.path.abspath(SRC), OBJ),
         '-x', DEBUGGER, 'build/tools/wibo']
  P = subprocess.run(CMD, cwd=ROOT, capture_output=True, text=True)
  OUT = P.stdout + P.stderr
  if not glob.glob(os.path.join(OUTDIR, 'regalloc-*-pass-1-assigned.txt')):
    SEEN = re.findall(r'Skipping function (\S+)', OUT)
    die('debugger produced no register allocation dump for "%s". functions seen: %s\n%s'
        % (CNAME, ', '.join(SEEN) or 'none', '\n'.join(OUT.split('\n')[-8:])))
  return OUT


def dtk_disasm(OBJ, FN, ANYNAME):
  S = OBJ + '.s'
  subprocess.run([os.path.join(ROOT, 'build/tools/dtk'), 'elf', 'disasm', OBJ, S], capture_output=True)
  if not os.path.exists(S):
    die('dtk disasm failed for ' + OBJ)
  TXT = open(S).read()
  NAMES = re.findall(r'^\.fn (\S+?),', TXT, re.M)
  NAME = FN if FN in NAMES else None
  if not NAME:
    HITS = [N for N in NAMES if N.startswith(ANYNAME) or ANYNAME in N]
    if len(HITS) >= 1:
      NAME = HITS[0]
  if not NAME:
    die('function %s not in object (has: %s)' % (FN, ', '.join(NAMES)))
  M = re.search(r'^\.fn ' + re.escape(NAME) + r',.*?^\.endfn ' + re.escape(NAME) + r'$', TXT, re.M | re.S)
  return M.group(0)


def orig_asm(FN):
  for P in glob.glob(os.path.join(ROOT, 'build/GFEP01/asm/**/*.s'), recursive=True):
    T = open(P).read()
    M = re.search(r'^\.fn ' + re.escape(FN) + r',.*?^\.endfn ' + re.escape(FN) + r'$', T, re.M | re.S)
    if M:
      return M.group(0)
  die('original function %s not found in build/GFEP01/asm' % FN)


def parse_dtk(TXT):
  OUT = []
  for L in TXT.split('\n'):
    M = re.match(r'^/\* [0-9A-F]{8} [0-9A-F]{8}\s+(?:[0-9A-F]{2} ){4}\*/\t(\S+)\s*(.*)$', L)
    if not M:
      M = re.match(r'^/\* [0-9A-F]{8} [0-9A-F]{8}  (?:[0-9A-F]{2} ){4}\*/\t(\S+)\s*(.*)$', L)
    if M:
      OUT.append((M.group(1), M.group(2).split('#')[0].strip()))
  return OUT


def mask_ops(OPS):
  S = re.sub(r'"(?:\\.|[^"\\])*"', 'S', OPS)
  S = re.sub(r'\b[rf]\d+\b', 'R', S)
  S = re.sub(r'\.L_[0-9A-Fa-f]+', '.L', S)
  S = re.sub(r'0x[0-9a-fA-F]+|[A-Za-z_@$.][\w@$.]*', lambda M: M.group(0) if re.fullmatch(r'R|cr\d|0x[0-9a-fA-F]+', M.group(0)) else 'S', S)
  return S


# ---- debugger dump parsing

def parse_pcode(PATH):
  OUT = []
  for L in open(PATH):
    if L.startswith(':{') or re.match(r'^B\d+:', L) or not L.strip():
      continue
    M = re.match(r'^\s+(?:(\d+)\s+)?([a-z][\w.]*)\s*(.*?)\s*$', L)
    if M:
      OUT.append({'line': int(M.group(1)) if M.group(1) else None, 'op': M.group(2), 'ops': M.group(3)})
  return OUT


def regs(OPS, LET):
  return re.findall(r'(?<![A-Za-z0-9_@])%s(\d+)\b' % LET, OPS)


def pass_file(DIR, PAT):
  F = sorted(glob.glob(os.path.join(DIR, PAT)))
  return F[0] if F else None


def load_graph(PATH, LET):
  NODES = {}
  CUR = None
  with open(PATH) as FILE:
    LINES = FILE.readlines()
  for L in LINES:
    L = L.rstrip()
    M = re.match(r'^%s(\d+) -> %s(\d+)\s*(.*)$' % (LET, LET), L)
    if M:
      CUR = int(M.group(1))
      NODES[CUR] = {'phys': int(M.group(2)), 'name': M.group(3), 'nb': [], 'flags': '', 'cost': 0}
      continue
    M = re.match(r'^\s+neighbors: \d+ \((.*)\)', L)
    if M and CUR is not None:
      NODES[CUR]['nb'] = [int(X[1:]) for X in M.group(1).split()]
    M = re.match(r'^\s+flags:(.*)', L)
    if M and CUR is not None:
      NODES[CUR]['flags'] = M.group(1)
    M = re.match(r'^\s+cost:\s*(\d+)$', L)
    if M and CUR is not None:
      NODES[CUR]['cost'] = int(M.group(1))
  return NODES


def load_assigned(PATH, LET):
  return [int(M.group(1)) for M in re.finditer(r'^%s(\d+) ->' % LET, open(PATH).read(), re.M)]


def is_alias(NODE):
  return 'fCoalesced' in NODE['flags'] and 'fCoalescedInto' not in NODE['flags']


def base_order(NODES):
  return [V for V in sorted(NODES) if V >= 32 and not is_alias(NODES[V])]


# ---- asm register pins

# mnemonics whose first operand is written (the compiler pins any physical register an asm statement writes)
ASM_WRITERS = set('mr li lis addi addis add subf subfic neg or ori oris and andi andis xor xori xoris nor '
                  'slw srw sraw srawi slwi srwi rlwinm rlwimi rlwnm extsb extsh cntlzw mulli mullw divw divwu '
                  'lwz lbz lhz lha lwzx lbzx lhzx lhax mfspr mflr mfctr mfcr mftb fmr fadd fsub fmul fdiv '
                  'lfs lfd lfsx lfdx fabs fneg frsp fctiwz fmadd fmsub fnmadd fnmsub fsel'.split())


def function_body(TEXT, NAME):
  # text of the first definition of NAME, or the whole file when it cannot be found
  for M in re.finditer(r'\b' + re.escape(NAME) + r'\s*\([^;{}]*\)\s*\{', TEXT):
    DEPTH = 0
    for I in range(M.end() - 1, len(TEXT)):
      DEPTH += (TEXT[I] == '{') - (TEXT[I] == '}')
      if DEPTH == 0:
        return TEXT[M.start():I + 1]
  return TEXT


def detect_pins(TEXT, LET):
  # registers written by plain asm { } statements in the candidate source. lwzu style updates also write
  # the base register, which this does not model
  PINS = set()
  for M in re.finditer(r'\basm\b\s*\{([^{}]*)\}', TEXT):
    for STMT in re.split(r'[;\n]', M.group(1)):
      STMT = STMT.split('//')[0].strip()
      T = re.match(r'^([a-z][\w.]*)\s+(.*)$', STMT)
      if not T or T.group(1).rstrip('.') not in ASM_WRITERS:
        continue
      D = re.match(r'^%s(\d+)\b' % LET, T.group(2).strip())
      if D and (LET == 'f' or int(D.group(1)) not in (1, 2, 13)):
        PINS.add(int(D.group(1)))
  return PINS


# ---- colouring model

class Model:
  def __init__(SELF, NODES, CLS, K, PINS=()):
    SELF.NODES = NODES
    SELF.K = K
    SELF.PINS = set(PINS)
    SELF.VOLMASK = 0
    for R in ([0] + list(range(3, 13)) if CLS == 'gpr' else range(0, 14)):
      if R not in SELF.PINS:
        SELF.VOLMASK |= 1 << R
    SELF.NBV = {V: [N for N in NODES[V]['nb'] if N >= 32 and N in NODES and not is_alias(NODES[N])] for V in NODES}
    SELF.NBP = {V: sum(1 << N for N in NODES[V]['nb'] if N < 32) for V in NODES}
    SELF.DEG0 = {V: len(NODES[V]['nb']) for V in NODES}
    SELF.NBALL = {V: NODES[V]['nb'] for V in NODES}

  def colour(SELF, ORDER, WANT_SEQ=False):
    DEG = dict(SELF.DEG0)
    DONE = set()
    PUSHED = []
    REM = list(ORDER)
    K = SELF.K
    NBALL = SELF.NBALL
    while REM:
      CH = False
      NEW = []
      for V in REM:
        if DEG[V] < K:
          for N in NBALL[V]:
            if N in DEG:
              DEG[N] -= 1
          PUSHED.append(V)
          CH = True
        else:
          NEW.append(V)
      REM = NEW
      if not CH and REM:
        # compiler scans its list newest vreg first and keeps the first minimum, so ties go to the highest vreg
        V = min(REM, key=lambda X: (SELF.NODES[X]['cost'] / max(1, DEG[X]), -X))
        for N in NBALL[V]:
          if N in DEG:
            DEG[N] -= 1
        PUSHED.append(V)
        REM.remove(V)
        SELF.stuck = getattr(SELF, 'stuck', 0) + 1
    SEQ = PUSHED[::-1]
    COL = {}
    NV = SELF.VOLMASK
    NEXT = 31
    NBV = SELF.NBV
    NBP = SELF.NBP
    for V in SEQ:
      USED = NBP[V]
      for N in NBV[V]:
        C = COL.get(N)
        if C is not None:
          USED |= 1 << C
      AV = NV & ~USED
      if AV:
        C = (AV & -AV).bit_length() - 1
      else:
        while NEXT in SELF.PINS:
          NEXT -= 1
        C = NEXT
        NV |= 1 << NEXT
        NEXT -= 1
      COL[V] = C
    return SEQ, COL

  def stuck_set(SELF, ORDER):
    DEG = dict(SELF.DEG0)
    DONE = set()
    while True:
      CH = False
      for V in ORDER:
        if V in DONE or DEG[V] >= SELF.K:
          continue
        for N in SELF.NBALL[V]:
          if N in DEG:
            DEG[N] -= 1
        DONE.add(V)
        CH = True
      if not CH:
        break
    return [V for V in ORDER if V not in DONE]


# ---- original register mapping

def align_seq(KA, KB):
  # exact-text diff first, then leftovers by nearest position (scheduling moves instructions)
  SM = difflib.SequenceMatcher(None, KA, KB, autojunk=False)
  MAP = {}
  for A, B, N in SM.get_matching_blocks():
    for X in range(N):
      MAP[A + X] = B + X
  USEDB = set(MAP.values())
  BYKEY = collections.defaultdict(list)
  for J, K in enumerate(KB):
    if J not in USEDB:
      BYKEY[K].append(J)
  for I, K in enumerate(KA):
    if I in MAP:
      continue
    C = BYKEY.get(K)
    if C:
      J = min(C, key=lambda X: abs(X - I))
      C.remove(J)
      MAP[I] = J
  return MAP


SHAPE_CLASS = [(r'^(bf|bt|bne|beq|blt|bgt|ble|bge|bdnz|bdz|bc)', 'bc'), (r'^(cmp|fcmp)', 'cmp'),
               (r'^(rlwinm|rlwimi|rlwnm|clrlwi|clrrwi|slwi|srwi|extlwi|extrwi|rotlwi|rotrwi)', 'rot'),
               (r'^(addi|subi)$', 'addi'), (r'^(addis|subis|lis)$', 'addis'), (r'^(crxor|crclr|crset)', 'crx'),
               (r'^(ori|oris|nop)$', 'ori'), (r'^(or|mr)$', 'mr')]


def shape(OP, OPS):
  if OP == 'bl':
    M = re.match(r'^0\((\S+?)\)', OPS)
    return ('bl', M.group(1) if M else OPS.split(',')[0].split('@')[0].strip())
  for PAT, CLS in SHAPE_CLASS:
    if re.match(PAT, OP):
      OP = CLS
      break
  return (OP, tuple(re.findall(r'(?<![A-Za-z0-9_@])[rf]\d+\b', OPS)))


def align_chain(DIR, ORIGI, OURSI, LET, WARN):
  PRE = parse_pcode(pass_file(DIR, 'backend-*-before-regalloc.txt'))
  POST = parse_pcode(pass_file(DIR, 'backend-*-after-regalloc.txt'))
  FIN = parse_pcode(sorted(glob.glob(os.path.join(DIR, 'backend-*-after-scheduling.txt*')))[-1])
  # dead register moves vanish after allocation, so pre and post are matched on line and opcode
  M1 = align_seq([(A['line'], A['op']) for A in PRE], [(B['line'], B['op']) for B in POST])
  M2 = align_seq([A['op'] + ' ' + A['ops'] for A in POST], [B['op'] + ' ' + B['ops'] for B in FIN])
  MAP = {I: M2[J] for I, J in M1.items() if J in M2}
  if len(OURSI) != len(ORIGI):
    WARN.append('instruction counts differ (ours %d, original %d), no register mapping' % (len(OURSI), len(ORIGI)))
    return None
  # the last dumped pass is not the final listing (peephole, branch and mnemonic differences): match on shape
  M3 = align_seq([shape(X['op'], X['ops']) for X in FIN], [shape(X[0], X[1]) for X in OURSI])
  VOTES = collections.defaultdict(collections.Counter)
  BAD = 0
  UNALIGNED = 0
  for I in range(len(PRE)):
    if PRE[I]['op'] in SKIP_OPS or not any(int(X) >= 32 for X in regs(PRE[I]['ops'], LET)):
      continue
    if I not in MAP or MAP[I] not in M3:
      # dead register moves vanish after allocation, anything else is a real hole in the mapping
      if PRE[I]['op'] not in ('mr', 'fmr'):
        UNALIGNED += 1
      continue
    J = MAP[I]
    K = M3[J]
    TP = regs(PRE[I]['ops'], LET)
    TF = regs(FIN[J]['ops'], LET)
    TO = regs(ORIGI[K][1], LET)
    TU = regs(OURSI[K][1], LET)
    if not (len(TP) == len(TF) == len(TO) == len(TU)) or TF != TU:
      BAD += 1
      continue
    for P, O in zip(TP, TO):
      if int(P) >= 32:
        VOTES[int(P)][int(O)] += 1
  if BAD + UNALIGNED:
    WARN.append('%d of %d instructions with virtual registers could not be aligned between the dump and the listing '
                '(%d register-count mismatches), the mapping may miss webs' % (BAD + UNALIGNED, len(PRE), BAD))
  return VOTES


# ---- roles and labels

def signature_params(TEXT, NAMES, CTOR):
  # identifiers in the parameter lists of the target function (or of every constructor for __ct)
  OUT = set()
  for M in re.finditer(r'\b([A-Za-z_]\w*)\s*\(([^(){};]*)\)\s*(?::[^{;]*)?\{', TEXT):
    if M.group(1) in NAMES or (CTOR and M.group(1) not in ('if', 'for', 'while', 'switch', 'return')):
      for ITEM in M.group(2).split(','):
        T = re.search(r'([A-Za-z_]\w*)\s*(?:\[\s*\w*\s*\])?\s*(?:=.*)?$', ITEM.strip())
        if T and ITEM.strip() not in ('void', ''):
          OUT.add(T.group(1))
  return OUT


def classify(NODES, PRE, LET, PNAMES):
  PARAMS = set()
  FIRSTDEF = {}
  for I in PRE:
    OPS = I['ops'].split(',')
    if OPS and not re.match(r'^(st|cmp|fcmp|b|mt|dcb|icb|psq_st)', I['op']) and re.fullmatch(LET + r'\d+', OPS[0].strip()):
      V = int(OPS[0].strip()[1:])
      if V >= 32 and V not in FIRSTDEF:
        FIRSTDEF[V] = I['line']
  # params: mr vn, argreg before the first call
  for I in PRE:
    if I['op'] in ('bl', 'bctrl'):
      break
    M = re.match(r'^(%s)(\d+),\s*%s(\d+)$' % (LET, LET), I['ops'])
    if I['op'] in ('mr', 'fmr') and M and int(M.group(2)) >= 32 and int(M.group(3)) < 11:
      PARAMS.add(int(M.group(2)))
  ROLE = {}
  for V, N in NODES.items():
    if V < 32:
      continue
    NM = N['name']
    if V in PARAMS or (NM in PNAMES):
      ROLE[V] = 'param'
    elif re.fullmatch(r'[A-Za-z_]\w*', NM or ''):
      ROLE[V] = 'local'
    elif (NM or '').startswith('@'):
      ROLE[V] = 'temp'
    else:
      ROLE[V] = 'be'
  return ROLE, FIRSTDEF


def frontend_types(DIR):
  F = pass_file(DIR, 'frontend-*-ast-final-code.txt')
  TYPES = {}
  if F:
    for M in re.finditer(r'EOBJREF \[(@\d+)\] (.*)$', open(F).read(), re.M):
      T = M.group(2).strip()
      if T.startswith('pointer(') and T.endswith(')'):
        T = T[8:-1]
      TYPES.setdefault(M.group(1), T)
  return TYPES


# ---- search

def search_targets(NODES, ORDER, ORIGREG, EXACT_VOLATILES=False):
  ACTIVE = set(ORDER)
  TARGET = {}
  for V, R in ORIGREG.items():
    if V in NODES and V in ACTIVE:
      TARGET[V] = ('exact', R) if EXACT_VOLATILES or R >= 14 or NODES[V]['phys'] >= 14 else ('vol', None)
  return TARGET


def kendall(ORDER, BASE):
  # pairs of webs whose relative order differs from the base order
  POS = {V: I for I, V in enumerate(BASE)}
  L = [POS[V] for V in ORDER if V in POS]
  return sum(1 for I in range(len(L)) for J in range(I + 1, len(L)) if L[I] > L[J])


def search(MODEL, ORDER0, ROLE, TARGET, MAXMOVES, BUDGET, TOPN):
  # target: {vreg: ('exact', reg) or ('vol', None)}
  FULL = len(TARGET)
  T0 = time.time()
  CACHE = {}
  SAT = set()

  def ev(ORDER):
    K = tuple(ORDER)
    if K not in CACHE:
      COL = MODEL.colour(ORDER)[1]
      S = 0
      for V, (KIND, R) in TARGET.items():
        C = COL.get(V)
        if C is not None and ((C == R) if KIND == 'exact' else (C < 14)):
          S += 1
          SAT.add(V)
      CACHE[K] = S
    return CACHE[K]

  BASE = ev(ORDER0)
  SEEN = {tuple(ORDER0): ()}
  FRONT = [(list(ORDER0), frozenset(V for V in ORDER0 if ROLE.get(V) == 'local'), ())]
  RESULTS = []
  TRUNC = False
  for DEPTH in range(1, MAXMOVES + 1):
    NEXT = []
    for ORDER, NSET, MOVES in FRONT:
      NPOS = [I for I, V in enumerate(ORDER) if V in NSET]
      NWEBS = [ORDER[I] for I in NPOS]
      CANDS = []
      # reorder caller locals (declaration order)
      for I0, A in enumerate(NWEBS):
        for J in range(len(NWEBS)):
          if J == I0:
            continue
          NEW = NWEBS[:I0] + NWEBS[I0 + 1:]
          NEW.insert(J, A)
          O2 = list(ORDER)
          for P, W in zip(NPOS, NEW):
            O2[P] = W
          CANDS.append((O2, NSET, MOVES + (('move', A, J),)))
      # promote a temp to a caller local (named-local numbering)
      for W in ORDER:
        if ROLE.get(W) not in ('temp',) or W in NSET:
          continue
        for J in range(len(NWEBS) + 1):
          NEW = NWEBS[:J] + [W] + NWEBS[J:]
          INS = (NPOS[0] if NPOS else 0) - (1 if NPOS and ORDER.index(W) < NPOS[0] else 0)
          O2 = [X for X in ORDER if X != W and X not in NSET]
          O2[INS:INS] = NEW
          CANDS.append((O2, NSET | {W}, MOVES + (('promote', W, J),)))
      for O2, NS2, MV in CANDS:
        K = tuple(O2)
        if K in SEEN:
          continue
        SEEN[K] = MV
        S = ev(O2)
        NEXT.append((S, O2, NS2, MV))
        if S == FULL:
          RESULTS.append((S, MV, O2))
        if time.time() - T0 > BUDGET:
          TRUNC = True
          break
      if TRUNC:
        break
    if TRUNC or RESULTS:
      break
    NEXT.sort(key=lambda X: -X[0])
    FRONT = [(X[1], X[2], X[3]) for X in NEXT[:150]]
    if not FRONT:
      break
  if not RESULTS:
    ALL = [(CACHE[K], SEEN[K], list(K)) for K in CACHE if SEEN.get(K) and CACHE[K] > BASE]
    RESULTS = sorted(ALL, key=lambda X: -X[0])[:200]

  def cost(R):
    return (-R[0], sum(1 if M[0] == 'move' else 2 for M in R[1]), kendall(R[2], ORDER0))
  RESULTS.sort(key=cost)
  return {'base': BASE, 'full': FULL, 'results': RESULTS, 'nsim': len(CACHE), 'trunc': TRUNC, 'sat': SAT}


# ---- main

def main():
  AP = argparse.ArgumentParser(description='mwcc register allocation simulator for register-only near misses')
  AP.add_argument('fn', help='original function name (fn_XXXXXXXX)')
  AP.add_argument('source', help='candidate source file')
  AP.add_argument('--cname', help='function name inside the object and the debugger (default: fn)')
  AP.add_argument('--cls', choices=['gpr', 'fpr'], default='gpr')
  AP.add_argument('--k', type=int, help='colouring threshold (default 29 for gpr, 32 for fpr, minus the pinned registers)')
  AP.add_argument('--pins', help='physical registers pinned by asm writes, eg r11,r12 (default: detected from the source)')
  AP.add_argument('--compiler', default='2.6', help='GC compiler version for the debugger run (default 2.6)')
  AP.add_argument('--cflags', default='', help='extra compiler flags')
  AP.add_argument('--debugger', help='path to mwcc_debugger.py')
  AP.add_argument('--keep', help='keep the dumps in this directory')
  AP.add_argument('--max-moves', type=int, default=3)
  AP.add_argument('--budget', type=float, default=60.0, help='search time budget in seconds')
  AP.add_argument('--top', type=int, default=8)
  AP.add_argument('--all', action='store_true', help='list volatile webs in the colour order too')
  AP.add_argument('--exact-volatiles', action='store_true', help='require the exact original volatile register for every unambiguous mapped web')
  AP.add_argument('--want', default='', help='manual original registers, eg r41=31,name=29 (vreg or web name)')
  AP.add_argument('--no-search', action='store_true')
  A = AP.parse_args()

  LET = 'r' if A.cls == 'gpr' else 'f'
  CNAME = A.cname or A.fn
  WARN = []
  DIR = os.path.abspath(A.keep) if A.keep else tempfile.mkdtemp(prefix='regsim_')
  MARK = os.path.join(DIR, '.regalloc_sim')
  if A.keep and os.path.isdir(DIR) and os.listdir(DIR):
    if not os.path.exists(MARK):
      die('--keep directory %s exists and was not created by this tool' % DIR)
    for F in glob.glob(os.path.join(DIR, '*')):
      if os.path.isfile(F):
        os.remove(F)
  os.makedirs(DIR, exist_ok=True)
  open(MARK, 'w').close()
  try:
    DEBUGGER = find_debugger(A.debugger)
    run_debugger(A.source, CNAME, DIR, DEBUGGER, A.compiler, A.cflags)
    OBJ = os.path.join(DIR, 'ours.o')
    compile_obj(A.source, OBJ, A.compiler, A.cflags)
    OURS = parse_dtk(dtk_disasm(OBJ, A.fn, CNAME))
    OURS_TXT = [X for X in OURS]
    if A.compiler != '2.7':
      OBJ7 = os.path.join(DIR, 'ours27.o')
      try:
        compile_obj(A.source, OBJ7, '2.7', A.cflags)
        if parse_dtk(dtk_disasm(OBJ7, A.fn, CNAME)) != OURS:
          WARN.append('GC/2.7 (the project compiler) emits different code than GC/%s, dumps may not apply' % A.compiler)
      except SystemExit:
        WARN.append('could not cross-check against GC/2.7')
    ORIG = parse_dtk(orig_asm(A.fn))

    GF = pass_file(DIR, 'regalloc-%s-pass-1-all.txt' % A.cls)
    AF = pass_file(DIR, 'regalloc-%s-pass-1-assigned.txt' % A.cls)
    if not GF:
      die('no %s allocation dump (function has no %s webs?)' % (A.cls, A.cls))
    if glob.glob(os.path.join(DIR, 'regalloc-%s-pass-2-all.txt' % A.cls)):
      WARN.append('%s allocation ran more than one pass (spills), the model covers pass 1 only' % A.cls)
    NODES = load_graph(GF, LET)
    ACTUAL = load_assigned(AF, LET)
    if A.pins is not None:
      PINS = {int(X.strip().lstrip(LET)) for X in A.pins.split(',') if X.strip()}
    else:
      PINS = detect_pins(function_body(open(A.source).read(), CNAME), LET)
    K = A.k or ((29 if A.cls == 'gpr' else 32) - len(PINS))
    MODEL = Model(NODES, A.cls, K, PINS)
    ORDER0 = base_order(NODES)
    SEQ0, COL0 = MODEL.colour(ORDER0)
    DIFFS = [V for V in ORDER0 if COL0[V] != NODES[V]['phys']]
    FIDELITY = SEQ0 == [V for V in ACTUAL if V in set(ORDER0)] and not DIFFS
    STUCK = MODEL.stuck_set(ORDER0)

    # code comparison and register mapping
    NONREG = 0
    if len(OURS) == len(ORIG):
      for (OA, XA), (OB, XB) in zip(OURS, ORIG):
        if OA != OB or mask_ops(XA) != mask_ops(XB):
          NONREG += 1
    REGONLY = len(OURS) == len(ORIG) and NONREG == 0
    PRE = parse_pcode(pass_file(DIR, 'backend-*-before-regalloc.txt'))
    SRCLINES = open(A.source).read().split('\n')
    PNAMES = signature_params('\n'.join(SRCLINES), {A.fn, CNAME}, CNAME.startswith('__ct'))
    ROLE, FIRSTDEF = classify(NODES, PRE, LET, PNAMES)
    TYPES = frontend_types(DIR)

    ORIGREG = {}
    if not REGONLY:
      WARN.append('not a register-only near miss: %s (instructions ours %d, original %d, %d differ beyond registers)'
                  % ('sizes differ' if len(OURS) != len(ORIG) else 'code differs', len(OURS), len(ORIG), NONREG))
    VOTES = align_chain(DIR, ORIG, OURS, LET, WARN) if len(OURS) == len(ORIG) else None
    AMBIG = {}
    if VOTES is not None and (REGONLY or NONREG <= max(2, len(ORIG) // 50)):
      for V, C in VOTES.items():
        if V not in NODES or is_alias(NODES[V]):
          continue
        if len(C) == 1:
          ORIGREG[V] = next(iter(C))
        else:
          AMBIG[V] = C
    if A.want:
      BYNAME = {N['name']: V for V, N in NODES.items() if N['name']}
      for ITEM in A.want.split(','):
        KEY, VAL = ITEM.split('=')
        V = int(KEY[1:]) if re.fullmatch(LET + r'\d+', KEY) else BYNAME.get(KEY)
        if V is None:
          die('--want: unknown web ' + KEY)
        ORIGREG[V] = int(VAL.lstrip(LET))
        AMBIG.pop(V, None)

    def label(V):
      N = NODES[V]['name'] or ''
      if N.startswith('@') and N in TYPES:
        N += ' (' + TYPES[N] + ')'
      LN = FIRSTDEF.get(V)
      return '%s%d %s%s' % (LET, V, N or '-', (' L%d' % LN) if LN else '')

    # ---- report
    print('== %s  %s  (class %s, K=%d, GC/%s debugger)' % (A.fn, A.source, A.cls, K, A.compiler))
    print('assumptions:')
    if PINS:
      print('  - asm pins %s: removed from the colour set, k lowered to %d' % (', '.join('%s%d' % (LET, X) for X in sorted(PINS)), K))
    print('  - webs pushed in ascending vreg sweeps while < K neighbours, coloured in reverse push order')
    print('  - lowest free register of volatiles + callee-saved regs already used, else next callee-saved from r31')
    print('  - search only reorders vregs: graph (live ranges) is held fixed, so promote/declare edits are predictions')
    print('  - original registers come from aligning the dump with the DOL asm instruction by instruction')
    if len(STUCK) > 1:
      print('  - %d stuck webs: removal uses the lowest raw cost per remaining neighbour' % len(STUCK))
    for W in WARN:
      print('WARNING: ' + W)
    print('model fidelity: %s (%d webs, %d stuck: %s)' % (
        'colour order and registers reproduce the compiler exactly' if FIDELITY else
        'MODEL DOES NOT REPRODUCE the compiler (%d webs differ), search results unreliable' % len(DIFFS),
        len(ORDER0), len(STUCK), ' '.join('r%d' % V for V in STUCK) or 'none'))
    print('code: %s; mapped %d webs to original registers, %d ambiguous'
          % ('register-only difference' if REGONLY else 'NOT register-only', len(ORIGREG), len(AMBIG)))
    UNMAPPED = [V for V in ORDER0 if NODES[V]['phys'] >= 14 and V not in ORIGREG]
    if UNMAPPED and ORIGREG:
      print('WARNING: %d callee-saved webs have no original register, a mismatch may hide there: %s'
            % (len(UNMAPPED), ', '.join(label(V) for V in UNMAPPED)))

    print('\n(1) colour order (first coloured first), callee-saved webs and mismatches')
    print('  %-4s %-44s %-7s %4s %5s %5s' % ('pos', 'web', 'role', 'nbrs', 'ours', 'orig'))
    HIDDEN = 0
    for I, V in enumerate(SEQ0):
      OURSC = NODES[V]['phys']
      OC = ORIGREG.get(V)
      MIS = OC is not None and OC != OURSC
      if OURSC < 14 and not MIS and not A.all and not (OC is not None and OC >= 14):
        HIDDEN += 1
        continue
      print('  %-4d %-44s %-7s %4d %5s %5s %s' % (I, label(V)[:44], ROLE.get(V, '?'), len(NODES[V]['nb']),
            '%s%d' % (LET, OURSC), ('%s%d' % (LET, OC)) if OC is not None else '?', '<-- differs' if MIS else ''))
    print('  (%d volatile webs not shown, use --all)' % HIDDEN)

    MISM = [V for V in ORIGREG if V in NODES and ORIGREG[V] != NODES[V]['phys'] and V in set(ORDER0)]
    print('\n(2) webs in a different register than the original: %s' % (len(MISM) if ORIGREG else 'unknown (no mapping)'))
    for V in sorted(MISM):
      print('  %s: ours %s%d, original %s%d [%s]' % (label(V), LET, NODES[V]['phys'], LET, ORIGREG[V], ROLE.get(V)))
    for V, C in AMBIG.items():
      print('  note: %s has conflicting original registers %s, ignored' % (label(V), dict(C)))

    print('\n(3) vreg ordering search')
    if A.no_search:
      print('  skipped')
      return
    if not ORIGREG:
      print('  cannot decide: no original register mapping (code not aligned). rerun with --want.')
      return
    if not MISM and FIDELITY:
      print('  nothing to do: every mapped web already matches the original')
      return
    TARGET = search_targets(NODES, ORDER0, ORIGREG, A.exact_volatiles)
    R = search(MODEL, ORDER0, ROLE, TARGET, A.max_moves, A.budget, A.top)
    BASE, FULL, RESULTS = R['base'], R['full'], R['results']
    TARGET_MODE = 'all mapped registers exact' if A.exact_volatiles else 'callee-saved exact, volatile as any volatile'
    print('  targets %d (%s), baseline score %d/%d, %d orderings simulated%s'
          % (FULL, TARGET_MODE, BASE, FULL, R['nsim'], ', BUDGET HIT' if R['trunc'] else ''))
    NEVER = [V for V in TARGET if V not in R['sat'] and TARGET[V][0] == 'exact' and NODES[V]['phys'] != TARGET[V][1]]
    for V in NEVER:
      CROSS = (MODEL.NBP[V] & MODEL.VOLMASK) == MODEL.VOLMASK
      print('  never reproduced by any simulated ordering: %s wants %s%d%s' % (
          label(V), LET, TARGET[V][1],
          ' (a volatile register for a web that crosses calls: not a colouring outcome, look for a live range or '
          'post-allocation rewrite difference)' if TARGET[V][1] < 14 and CROSS else
          ' (volatile where ours is callee-saved: the original web is shorter or a post-allocation pass rewrote it)'
          if TARGET[V][1] < 14 else ' (likely a graph difference, not vreg order)'))
    if not RESULTS:
      print('  cannot decide: no reordering of the movable webs improves on the baseline score')
      return
    PERFECT = [X for X in RESULTS if X[0] == FULL]
    if not PERFECT:
      print('  no ordering within %d moves reproduces the original assignment. best partial results:' % A.max_moves)
    SHOWN = 0
    SEENKEYS = set()
    for S, MV, O2 in RESULTS:
      NK = tuple(O2)
      if NK in SEENKEYS:
        continue
      SEENKEYS.add(NK)
      SHOWN += 1
      if SHOWN > A.top:
        break
      print('  #%d score %d/%d, %d move(s):' % (SHOWN, S, FULL, len(MV)))
      for M in MV:
        LN = FIRSTDEF.get(M[1])
        SNIP = ('  | ' + SRCLINES[LN - 1].strip()[:60]) if LN and 0 < LN <= len(SRCLINES) else ''
        if M[0] == 'move':
          print('      reorder caller local %s%s' % (label(M[1]), SNIP))
        else:
          print('      promote %s to a caller local (bind to a named local, or pass its address into the inline)%s' % (label(M[1]), SNIP))
      LOCALS = [V for V in O2 if ROLE.get(V) == 'local' or any(M[0] == 'promote' and M[1] == V for M in MV)]
      # declaration order is the reverse of ascending vreg
      print('      declare caller locals in this order: ' + ', '.join(
          '%s(%s)' % (NODES[V]['name'], TYPES[NODES[V]['name']]) if NODES[V]['name'] in TYPES else (NODES[V]['name'] or 'r%d' % V)
          for V in reversed(LOCALS)))
  finally:
    if not A.keep:
      shutil.rmtree(DIR, True)


if __name__ == '__main__':
  main()
