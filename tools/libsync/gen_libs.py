# turn autosplit results into splits.txt entries and a libs.json for configure.py
# usage: gen_libs.py <autosplit.json> <ref_libs.json> <splits.txt> <libs.json>
import sys, os, json, re

AUTO, REF, SPLITS, LIBS_OUT, SYMS = sys.argv[1:6]
# fe9 symbol extents, used to snap range ends past partially covered symbols
EXTENTS = []
for L in open(SYMS):
  M = re.match(r'^\S+ = (\S+):0x([0-9A-Fa-f]+); // type:\w+(?: size:0x([0-9A-Fa-f]+))?', L)
  if M and M.group(3):
    A = int(M.group(2), 16); EXTENTS.append((A, A + int(M.group(3), 16)))
STARTS = sorted(set(A for A, _ in EXTENTS))
import bisect
def SNAP(S, E):
  for A, B in EXTENTS:
    if A < E < B: E = B
  # absorb trailing alignment padding up to the next symbol
  K = bisect.bisect_left(STARTS, E)
  if K < len(STARTS) and STARTS[K] - E < 16: E = STARTS[K]
  return S, (E + 3) & ~3
OK = [R for R in json.load(open(AUTO)) if R['ok']]
REFS = {}
for L in json.load(open(REF)):
  REFS[os.path.splitext(os.path.join(L['src_dir'], L['name']))[0]] = L

# existing units in splits.txt
SPLIT_TEXT = open(SPLITS).read()
EXISTING_UNITS = set(re.findall(r'^(\S[^\n]*):$', SPLIT_TEXT, re.M))
EXISTING_RANGES = []
for UNIT, BODY in re.findall(r'^(\S[^\n]*):\n((?:\t[^\n]*\n?)*)', SPLIT_TEXT, re.M):
  for SEC, S, E in re.findall(r'\t(\S+)\s+start:0x([0-9A-Fa-f]+) end:0x([0-9A-Fa-f]+)', BODY):
    EXISTING_RANGES.append((int(S, 16), int(E, 16), UNIT))

def UNIT_NAME(REF_ENTRY):
  return REF_ENTRY['name']

CANDS = []
for R in OK:
  KEY = os.path.splitext(R['obj'])[0]
  if KEY not in REFS: continue
  REF_ENTRY = REFS[KEY]
  U = UNIT_NAME(REF_ENTRY)
  if U in EXISTING_UNITS: continue
  RANGES = [(S, E) for S, E in R['sections'].values() if E > S]
  CANDS.append((R, REF_ENTRY, U, RANGES))

# drop overlaps: against existing splits, then pairwise keeping the larger text
def OVERLAP(A, B):
  return A[0] < B[1] and B[0] < A[1]
KEEP = []
for C in sorted(CANDS, key=lambda C: -(C[0]['sections']['.text'][1] - C[0]['sections']['.text'][0])):
  if any(OVERLAP(RG, (S, E)) for RG in C[3] for S, E, _ in EXISTING_RANGES): continue
  if any(OVERLAP(RG, RK) for RG in C[3] for K in KEEP for RK in K[3]): continue
  KEEP.append(C)
KEEP.sort(key=lambda C: C[0]['sections']['.text'][0])

ORDER = ['.text', '.ctors', '.dtors', '.rodata', '.data', '.bss', '.sdata', '.sbss', '.sdata2', '.sbss2']
ADD = []
LIBS = []
for R, REF_ENTRY, U, _ in KEEP:
  LINES = [U + ':']
  for SEC in ORDER:
    if SEC in R['sections']:
      S, E = SNAP(*R['sections'][SEC])
      if E > S:
        LINES.append('\t%-11s start:0x%08X end:0x%08X' % (SEC, S, E))
  ADD.append('\n'.join(LINES))
  SRC_DIR = REF_ENTRY['src_dir']
  SOURCE = REF_ENTRY['name']
  if not os.path.exists(os.path.join(SRC_DIR, SOURCE)) and '/' in SOURCE:
    SOURCE = SOURCE.split('/', 1)[1]
  LIBS.append(dict(lib=REF_ENTRY['lib'], name=U, source=SOURCE, src_dir=SRC_DIR,
                   mw_version=REF_ENTRY['mw_version'], cflags=REF_ENTRY['cflags'], matching=True))

with open(SPLITS, 'a') as F:
  F.write('\n\n' + '\n\n'.join(ADD) + '\n')
OLD = json.load(open(LIBS_OUT)) if os.path.exists(LIBS_OUT) else []
json.dump(OLD + LIBS, open(LIBS_OUT, 'w'), indent=1)
print('added', len(KEEP), 'of', len(CANDS), 'candidates')
