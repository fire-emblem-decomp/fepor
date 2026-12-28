# rename/add symbols.txt entries so they agree with compiled library objects
# usage: namesync.py <main.dol> <symbols.txt> <splits.txt> <libs.json> <objroot>
# objroot holds compiled objects at <objroot>/<unit without ext>.o
import sys, os, json, collections
sys.path.insert(0, os.path.dirname(__file__))
from elfdol import Dol, Elf, masked, equal_masked, decode_targets, read_splits, RE_SYMLINE

DOL_PATH, SYMS_PATH, SPLITS_PATH, LIBS_PATH, OBJROOT = sys.argv[1:6]
DOL = Dol(DOL_PATH)
UNITS = read_splits(SPLITS_PATH)
LIBS = json.load(open(LIBS_PATH))

# section of an address, from the dol-wide sections in splits.txt is unknown here; derive from existing symbols
WANTS = collections.defaultdict(dict)  # addr -> name -> meta
CONFLICTS = []
REPORT = []

def AUTO(NAME):
  return NAME.startswith(('fn_', 'lbl_', 'jumptable_', 'gap_', 'func_', 'dtor_', 'ctor_'))

def WANT(ADDR, NAME, KIND, SIZE, LOCAL, WHY):
  if not NAME or NAME.startswith(('@', '.')) or '$' in NAME: return
  WANTS[ADDR].setdefault(NAME, dict(kind=KIND, size=SIZE, local=LOCAL, why=WHY))

for E in LIBS:
  U = E['name']
  if U not in UNITS: continue
  OBJ = os.path.join(OBJROOT, os.path.splitext(U)[0] + '.o')
  if not os.path.exists(OBJ):
    # reference build layout: <objroot>/<ref src_dir>/<ref name>.o
    OBJ = os.path.join(OBJROOT, E.get('ref_src_dir', E['src_dir']), os.path.splitext(E.get('ref_name', U))[0] + '.o')
  if not os.path.exists(OBJ):
    REPORT.append((U, 'no object')); continue
  ELF = Elf(OBJ)
  RANGES = UNITS[U]
  FUNC_AT = {}
  for TI in ELF.sec_index('.text'):
    if '.text' not in RANGES: continue
    CODE = ELF.sec_bytes(TI); RELS = ELF.rels.get(TI, [])
    CUR, END = RANGES['.text']
    for F in ELF.funcs(TI):
      C, M = masked(CODE, RELS, F['value'], F['size'])
      for PAD in (0, 4, 8, 12):
        A = CUR + PAD
        if A + F['size'] > END: break
        T = DOL.read(A, F['size'])
        if T and equal_masked(bytes(C), T, M):
          FUNC_AT[id(F)] = A; WANT(A, F['name'], 'function', F['size'], F['bind'] == 0, U); CUR = A + F['size']; break
    # zero-size labels inside text (e.g. __RAS_*_begin/_end) placed relative to their function
    for L in ELF.syms:
      if L['shndx'] == TI and L['type'] == 0 and L['size'] == 0 and L['name']:
        for F in ELF.funcs(TI):
          A = FUNC_AT.get(id(F))
          if A is not None and F['value'] <= L['value'] <= F['value'] + F['size']:
            WANT(A + L['value'] - F['value'], L['name'], 'label', 0, L['bind'] == 0, U + ' label'); break
  PLACE = {}
  for I, S in enumerate(ELF.secs):
    if S['name'] in RANGES and S['name'] != '.text':
      PLACE[I] = RANGES[S['name']][0]
  for SYM in ELF.syms:
    if SYM['shndx'] in PLACE and SYM['type'] in (0, 1) and SYM['name'] and SYM['size']:
      WANT(PLACE[SYM['shndx']] + SYM['value'], SYM['name'], 'object', SYM['size'], SYM['bind'] == 0, U + ' data')
  for TI in ELF.sec_index('.text'):
    RELS = ELF.rels.get(TI, [])
    for F in ELF.funcs(TI):
      A = FUNC_AT.get(id(F))
      if A is None: continue
      for SYMI, ADD, TGT, TYPE in decode_targets(DOL, A, F['value'], RELS, F['size']):
        S = ELF.syms[SYMI]
        if S['shndx'] == 0 and S['name']:
          WANT(TGT - ADD, S['name'], 'function' if TYPE == 10 else None, None, False, U + ' ext')
  REPORT.append((U, '%d/%d' % (len(FUNC_AT), sum(len(ELF.funcs(t)) for t in ELF.sec_index('.text')))))

# global names must map to one address
GLOBAL_AT = collections.defaultdict(set)
for A, NS in WANTS.items():
  for N, META in NS.items():
    if not META['local']: GLOBAL_AT[N].add(A)
BAD_GLOBALS = {N for N, AS in GLOBAL_AT.items() if len(AS) > 1}
for N in BAD_GLOBALS: CONFLICTS.append(('global at several addresses', N, sorted(hex(A) for A in GLOBAL_AT[N])))

LINES = open(SYMS_PATH).read().split('\n')
AT = collections.defaultdict(list)
NAME_ADDR = collections.defaultdict(set)
SECTION_AT = {}
for i, L in enumerate(LINES):
  M = RE_SYMLINE.match(L)
  if M:
    A = int(M.group(3), 16); AT[A].append(i); NAME_ADDR[M.group(1)].add(A); SECTION_AT[A] = M.group(2)
SORTED_ADDRS = sorted(SECTION_AT)
import bisect
def SECTION_FOR(A):
  K = bisect.bisect_right(SORTED_ADDRS, A) - 1
  return SECTION_AT[SORTED_ADDRS[K]] if K >= 0 else None

RENAMED = ADDED = 0
NEW_LINES = []
for A, NS in sorted(WANTS.items()):
  for N, META in NS.items():
    if N in BAD_GLOBALS: continue
    IDX = AT.get(A, [])
    NAMES_HERE = [RE_SYMLINE.match(LINES[i]).group(1) for i in IDX]
    if N in NAMES_HERE:
      if META['local']:
        i = IDX[NAMES_HERE.index(N)]
        if 'scope:local' not in LINES[i]:
          LINES[i] = LINES[i].replace('scope:global', 'scope:local')
      continue
    if not META['local'] and NAME_ADDR.get(N) and A not in NAME_ADDR[N]:
      # name already used elsewhere; rename that copy only if it is a stale dtk guess
      CONFLICTS.append(('name used elsewhere', N, hex(A), sorted(hex(X) for X in NAME_ADDR[N]))); continue
    # pick an auto-named line of the right kind to rename
    TARGET = None
    for i in IDX:
      NM = RE_SYMLINE.match(LINES[i]).group(1)
      if META['kind'] != 'label' and (AUTO(NM) or (NS.get(NM, {}).get('kind') == 'label' and 'type:function' in LINES[i])):
        TARGET = i; break
    if TARGET is not None:
      OLD = RE_SYMLINE.match(LINES[TARGET]).group(1)
      LINES[TARGET] = N + LINES[TARGET][len(OLD):]
      if META['local']: LINES[TARGET] = LINES[TARGET].replace('scope:global', 'scope:local')
      if META['size']:
        # trust the reference object's size (dtk may have merged neighbours)
        import re as _re
        LINES[TARGET] = _re.sub(r'size:0x[0-9A-Fa-f]+', 'size:0x%X' % META['size'], LINES[TARGET])
      NAME_ADDR[N].add(A); RENAMED += 1
    elif META['kind'] in ('function', 'object', 'label') and (META['size'] is not None):
      SEC = SECTION_FOR(A)
      if SEC is None: continue
      if META['kind'] == 'label' or not META['size']:
        TXT = '%s = %s:0x%08X; // type:label scope:%s' % (N, SEC, A, 'local' if META['local'] else 'global')
      else:
        TXT = '%s = %s:0x%08X; // type:%s size:0x%X scope:%s' % (N, SEC, A, META['kind'], META['size'], 'local' if META['local'] else 'global')
      NEW_LINES.append(TXT); NAME_ADDR[N].add(A); ADDED += 1
    else:
      CONFLICTS.append(('no auto symbol at address', N, hex(A), NAMES_HERE))
open(SYMS_PATH, 'w').write('\n'.join([L for L in LINES if L != ''] + NEW_LINES) + '\n')
print('renamed', RENAMED, 'added', ADDED, 'conflicts', len(CONFLICTS))
for C in CONFLICTS[:60]: print(' ', C)
