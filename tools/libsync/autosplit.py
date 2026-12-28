# propose dtk splits for reference objects located by sigmatch.py
# usage: autosplit.py <main.dol> <symbols.txt> <sig.json> <objdir> <out.json> [--per-symbol]
import sys, os, struct, json, re, collections

DOL_PATH, SYMS_PATH, SIG_PATH, OBJDIR, OUT_PATH = sys.argv[1:6]
# --per-symbol: place data symbol by symbol (survives dead-stripped data) instead of whole sections
PER_SYMBOL = '--per-symbol' in sys.argv
SDA_BASE, SDA2_BASE = 0x8037D040, 0x8037EE60

DOL = open(DOL_PATH, 'rb').read()
OFFS = struct.unpack('>18I', DOL[0:72]); ADDRS = struct.unpack('>18I', DOL[72:144]); SIZES = struct.unpack('>18I', DOL[144:216])
def READ(ADDR, N):
  for i in range(18):
    if SIZES[i] and ADDRS[i] <= ADDR and ADDR + N <= ADDRS[i] + SIZES[i]:
      O = OFFS[i] + ADDR - ADDRS[i]
      return DOL[O:O + N]
  return None
def WORD(ADDR):
  return struct.unpack('>I', READ(ADDR, 4))[0]
def SEXT16(V):
  return V - 0x10000 if V & 0x8000 else V

# fe9 section map from symbols.txt / dtk sections
FE9_FUNCS = []
RE_SYM = re.compile(r'^(\S+) = (\S+):0x([0-9A-Fa-f]+); // type:(\w+)(?: size:0x([0-9A-Fa-f]+))?')
for L in open(SYMS_PATH):
  M = RE_SYM.match(L)
  if M and M.group(2) == '.text' and M.group(4) == 'function':
    FE9_FUNCS.append((int(M.group(3), 16), int(M.group(5) or '0', 16), M.group(1)))
FE9_FUNCS.sort()

def ELF(PATH):
  D = open(PATH, 'rb').read()
  SHOFF = struct.unpack('>I', D[0x20:0x24])[0]
  SHNUM, SHSTRNDX = struct.unpack('>HH', D[0x30:0x34])
  SECS = []
  for i in range(SHNUM):
    F = struct.unpack('>10I', D[SHOFF + i * 40:SHOFF + i * 40 + 40])
    SECS.append(dict(name=F[0], type=F[1], off=F[4], size=F[5], link=F[6], info=F[7], align=F[8]))
  def STR(TAB, O):
    S = TAB['off'] + O
    return D[S:D.index(b'\0', S)].decode('latin1')
  for S in SECS: S['name'] = STR(SECS[SHSTRNDX], S['name'])
  SYMS = []
  for S in SECS:
    if S['type'] == 2:
      for j in range(S['size'] // 16):
        NM, VAL, SZ, INFO, _, SHNDX = struct.unpack('>IIIBBH', D[S['off'] + j * 16:S['off'] + j * 16 + 16])
        SYMS.append(dict(name=STR(SECS[S['link']], NM), value=VAL, size=SZ, type=INFO & 0xf, bind=INFO >> 4, shndx=SHNDX))
  RELS = collections.defaultdict(list)
  for S in SECS:
    if S['type'] == 4:
      for j in range(S['size'] // 12):
        OFF, INFO, ADD = struct.unpack('>IIi', D[S['off'] + j * 12:S['off'] + j * 12 + 12])
        RELS[S['info']].append((OFF, INFO & 0xff, INFO >> 8, ADD))
  return D, SECS, SYMS, RELS

MASKS = {1: 0xFFFFFFFF, 4: 0x0000FFFF, 5: 0x0000FFFF, 6: 0x0000FFFF, 10: 0x03FFFFFC, 11: 0x0000FFFC, 109: 0x001FFFFF}
DATA_SECS = ('.data', '.rodata', '.sdata', '.sbss', '.bss', '.sdata2', '.sbss2')

SIG = json.load(open(SIG_PATH))
BY_OBJ = collections.defaultdict(dict)
for E in SIG:
  if len(E['hits']) == 1:
    BY_OBJ[E['obj']][E['func']] = int(E['hits'][0][0], 16)

OUT = []
for OBJ, HITS in sorted(BY_OBJ.items()):
  D, SECS, SYMS, RELS = ELF(os.path.join(OBJDIR, OBJ))
  RESULT = dict(obj=OBJ, ok=False, why='', sections={})
  TEXT_IDX = [i for i, S in enumerate(SECS) if S['name'] == '.text']
  if len(TEXT_IDX) != 1:
    RESULT['why'] = 'no single .text'; OUT.append(RESULT); continue
  TI = TEXT_IDX[0]
  FUNCS = sorted([S for S in SYMS if S['type'] == 2 and S['shndx'] == TI and S['size']], key=lambda S: S['value'])
  # anchor on unique hits, then walk neighbours by masked comparison (dead-stripped ones are skipped)
  CODE = D[SECS[TI]['off']:SECS[TI]['off'] + SECS[TI]['size']]
  TRELS = RELS.get(TI, [])
  def MASKED(F):
    C = bytearray(CODE[F['value']:F['value'] + F['size']]); M = bytearray(b'\xff' * F['size'])
    for OFF, TYPE, _, _ in TRELS:
      if F['value'] <= OFF < F['value'] + F['size']:
        W = (OFF - F['value']) & ~3; MK = MASKS.get(TYPE, 0xFFFFFFFF)
        for k in range(4):
          if W + k < F['size']: M[W + k] &= ~((MK >> (24 - 8 * k)) & 0xff) & 0xff
    return C, M
  def FITS(F, A):
    C, M = MASKED(F); T = READ(A, F['size'])
    return T is not None and all((T[i] & M[i]) == (C[i] & M[i]) for i in range(F['size']))
  ADDR_OF = {}
  for i, F in enumerate(FUNCS):
    if F['name'] in HITS: ADDR_OF[i] = HITS[F['name']]
  ANCH = sorted(ADDR_OF.items())
  if not ANCH or [A for _, A in ANCH] != sorted(A for _, A in ANCH):
    RESULT['why'] = 'hits out of order'; OUT.append(RESULT); continue
  # forward from each anchor
  for K, (i0, A0) in enumerate(ANCH):
    CUR = A0 + FUNCS[i0]['size']
    LIMIT = ANCH[K + 1][0] if K + 1 < len(ANCH) else len(FUNCS)
    for i in range(i0 + 1, LIMIT):
      # bare blr stubs are too ambiguous to place by walking
      if FUNCS[i]['size'] <= 4: continue
      for PAD in (0, 4, 8, 12):
        if FITS(FUNCS[i], CUR + PAD):
          ADDR_OF[i] = CUR + PAD; CUR = CUR + PAD + FUNCS[i]['size']; break
  # backward from the first anchor
  i0, CUR = ANCH[0]
  for i in range(i0 - 1, -1, -1):
    if FUNCS[i]['size'] <= 4: continue
    for PAD in (0, 4, 8, 12):
      A = CUR - PAD - FUNCS[i]['size']
      if FITS(FUNCS[i], A):
        ADDR_OF[i] = A; CUR = A; break
  if PER_SYMBOL:
    # place skipped stubs right next to a placed neighbour when fe9 has a function of that size there
    STARTS = {A: S for A, S, _ in FE9_FUNCS}
    for i, F in enumerate(FUNCS):
      if i in ADDR_OF or F['size'] > 4: continue
      # nearest placed neighbours (functions in between were dead-stripped)
      P = max((k for k in ADDR_OF if k < i), default=None); N = min((k for k in ADDR_OF if k > i), default=None)
      for A in ([ADDR_OF[P] + FUNCS[P]['size']] if P is not None else []) + ([ADDR_OF[N] - F['size']] if N is not None else []):
        if STARTS.get(A) == F['size'] and FITS(F, A):
          ADDR_OF[i] = A; break
  PLACED = [(F, ADDR_OF.get(i)) for i, F in enumerate(FUNCS)]
  ADDRS_IN = [A for _, A in PLACED if A is not None]
  if ADDRS_IN != sorted(ADDRS_IN):
    RESULT['why'] = 'placement out of order'; OUT.append(RESULT); continue
  START = ADDRS_IN[0]
  LAST_F = [F for F, A in PLACED if A is not None][-1]
  END = ADDRS_IN[-1] + LAST_F['size']
  INSIDE = [F for F in FE9_FUNCS if START <= F[0] < END]
  if any(F[0] not in ADDRS_IN for F in INSIDE):
    RESULT['why'] = 'unmatched fe9 function inside range'; OUT.append(RESULT); continue
  RESULT['sections']['.text'] = [START, END]
  # resolve data symbol placements from relocations in matched functions
  PLACE = collections.defaultdict(collections.Counter)
  SYMPLACE = collections.defaultdict(collections.Counter)
  for F, A in PLACED:
    if A is None: continue
    RL = [R for R in RELS.get(TI, []) if F['value'] <= R[0] < F['value'] + F['size']]
    HA = {}
    for OFF, TYPE, SYMI, ADD in RL:
      FA = A + (OFF & ~3) - F['value']
      if TYPE == 6:
        HA[(SYMI, ADD)] = (WORD(FA) & 0xffff) << 16
    for OFF, TYPE, SYMI, ADD in RL:
      FA = A + (OFF & ~3) - F['value']
      TGT = None
      if TYPE == 4 and (SYMI, ADD) in HA:
        TGT = (HA[(SYMI, ADD)] + SEXT16(WORD(FA) & 0xffff)) & 0xffffffff
      elif TYPE == 109:
        W = WORD(FA); RA = (W >> 16) & 0x1f
        BASE = {13: SDA_BASE, 2: SDA2_BASE, 0: 0}.get(RA)
        if BASE is not None: TGT = (BASE + SEXT16(W & 0xffff)) & 0xffffffff
      if TGT is None: continue
      S = SYMS[SYMI]
      if S['shndx'] >= len(SECS): continue
      SN = SECS[S['shndx']]['name']
      if SN not in DATA_SECS: continue
      PLACE[S['shndx']][TGT - ADD - S['value']] += 1
      if S['name'] and S['type'] != 3: SYMPLACE[SYMI][TGT - ADD] += 1
  if PER_SYMBOL:
    # the linker strips unreferenced data symbols (math.h's sqrtf statics, literals of stripped functions),
    # so place each referenced symbol on its own, follow pointers in kept data, and take the span
    BAD = False; DONE = {}
    WORK = list(SYMPLACE.items())
    while WORK:
      SYMI, CNT = WORK.pop()
      if SYMI in DONE: continue
      if len(CNT) > 1:
        RESULT['why'] = 'inconsistent placement for ' + SYMS[SYMI]['name']; BAD = True; break
      DONE[SYMI] = A = next(iter(CNT))
      S = SYMS[SYMI]; SI = S['shndx']
      for OFF, TYPE, TI2, ADD in RELS.get(SI, []):
        if TYPE != 1 or not S['value'] <= OFF < S['value'] + S['size']: continue
        T = SYMS[TI2]
        if T['shndx'] < len(SECS) and SECS[T['shndx']]['name'] in DATA_SECS and T['name'] and T['type'] != 3:
          WORK.append((TI2, collections.Counter([WORD(A + OFF - S['value']) - ADD])))
    SPANS = collections.defaultdict(list)
    for SYMI, A in DONE.items():
      S = SYMS[SYMI]; SI = S['shndx']
      if SECS[SI]['type'] != 8 and S['size']:
        MINE = bytearray(D[SECS[SI]['off'] + S['value']:SECS[SI]['off'] + S['value'] + S['size']])
        THEIRS = READ(A, S['size'])
        if THEIRS is None:
          RESULT['why'] = S['name'] + ' outside dol'; BAD = True; break
        THEIRS = bytearray(THEIRS)
        for OFF, TYPE, _, _ in RELS.get(SI, []):
          for k in range(4):
            O = OFF + k - S['value']
            if 0 <= O < S['size']: MINE[O] = THEIRS[O] = 0
        if MINE != THEIRS:
          RESULT['why'] = SECS[SI]['name'] + ' bytes differ at ' + S['name']; BAD = True; break
      SPANS[SECS[SI]['name']].append((A, A + max(S['size'], 1)))
    if BAD: OUT.append(RESULT); continue
    for SN, L in SPANS.items():
      RESULT['sections'][SN] = [min(X for X, _ in L), max(Y for _, Y in L)]
    RESULT['ok'] = True; OUT.append(RESULT); continue
  BAD = False
  for SI, CNT in PLACE.items():
    SN = SECS[SI]['name']
    BASE, VOTES = CNT.most_common(1)[0]
    if len(CNT) > 1:
      RESULT['why'] = 'inconsistent placement for ' + SN + ' (dead-stripped data?)'; BAD = True; break
    SIZE = SECS[SI]['size']
    if SECS[SI]['type'] != 8:
      # compare initialised bytes, masking words touched by data relocations
      MINE = bytearray(D[SECS[SI]['off']:SECS[SI]['off'] + SIZE])
      THEIRS = READ(BASE, SIZE)
      for OFF, TYPE, SYMI, ADD in RELS.get(SI, []):
        for k in range(4):
          if OFF + k < SIZE: MINE[OFF + k] = 0
      if THEIRS is None:
        RESULT['why'] = SN + ' outside dol'; BAD = True; break
      THEIRS = bytearray(THEIRS)
      for OFF, TYPE, SYMI, ADD in RELS.get(SI, []):
        for k in range(4):
          if OFF + k < SIZE: THEIRS[OFF + k] = 0
      if MINE != THEIRS:
        RESULT['why'] = SN + ' bytes differ'; BAD = True; break
    RESULT['sections'][SN] = [BASE, BASE + SIZE]
  if BAD: OUT.append(RESULT); continue
  # sections present in the object but never referenced from matched code
  UNPLACED = [SECS[i]['name'] for i, S in enumerate(SECS) if S['name'] in DATA_SECS and S['size'] and i not in PLACE]
  if UNPLACED:
    RESULT['why'] = 'unplaced sections: ' + ','.join(UNPLACED); OUT.append(RESULT); continue
  RESULT['ok'] = True
  OUT.append(RESULT)

json.dump(OUT, open(OUT_PATH, 'w'), indent=1)
C = collections.Counter('ok' if R['ok'] else R['why'].split(' (')[0].split(':')[0] for R in OUT)
for K, V in C.most_common(): print(V, K)
