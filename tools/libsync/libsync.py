# end-to-end: from a baseline symbols/splits, add verified library units and iterate until main.dol matches
# usage (from repo root): libsync.py <workdir> <autosplit.json> <ref_libs.json> <refobjroot>
# <workdir>/bak/symbols.txt and <workdir>/bak/splits.txt hold the baseline to start from
import sys, os, re, json, shutil, subprocess
SCR, AUTO, REF, REFOBJ = sys.argv[1:5]
T = os.path.dirname(os.path.abspath(__file__))
SYMS, SPLITS, LIBS = 'config/GFEP01/symbols.txt', 'config/GFEP01/splits.txt', 'config/GFEP01/libs.json'
ENV = dict(os.environ, PATH=os.path.expanduser('~/.local/bin') + ':' + os.environ['PATH'])
def RUN(*A, **K):
  return subprocess.run(list(A), capture_output=True, text=True, env=ENV, **K)

def SYNC():
  print(RUN('python3', os.path.join(T, 'namesync.py'), 'orig/GFEP01/sys/main.dol', SYMS, SPLITS, LIBS, REFOBJ).stdout.strip().split('\n')[0])
  print(RUN('python3', os.path.join(T, 'fix_overlaps.py'), SYMS).stdout.strip())

def RESYNC():
  shutil.copy(os.path.join(SCR, 'bak', 'symbols.txt'), SYMS)
  SYNC()

def DROP(UNIT, WHY):
  TXT = open(SPLITS).read()
  TXT2 = re.sub(r'\n' + re.escape(UNIT) + r':\n(?:\t[^\n]*\n?)*', '\n', TXT)
  open(SPLITS, 'w').write(TXT2)
  json.dump([E for E in json.load(open(LIBS)) if E['name'] != UNIT], open(LIBS, 'w'), indent=1)
  print('drop', UNIT, '-', WHY[:150]); sys.stdout.flush()
  RESYNC()

# baseline
shutil.copy(os.path.join(SCR, 'bak', 'symbols.txt'), SYMS)
shutil.copy(os.path.join(SCR, 'bak', 'splits.txt'), SPLITS)
if os.path.exists(LIBS): os.remove(LIBS)
print(RUN('python3', '-I', os.path.join(T, 'gen_libs.py'), AUTO, REF, SPLITS, LIBS, SYMS).stdout.strip())
# remember the reference object locations for namesync
REFS = {os.path.splitext(os.path.join(L['src_dir'], L['name']))[0]: L for L in json.load(open(REF))}
L = json.load(open(LIBS))
for E in L:
  for K, R in REFS.items():
    if R['name'] == E['name']:
      E['ref_src_dir'], E['ref_name'] = R['src_dir'], R['name']
json.dump(L, open(LIBS, 'w'), indent=1)

SYNC()
for ITER in range(300):
  P = RUN('build/tools/dtk', 'dol', 'split', 'config/GFEP01/config.yml', 'build/GFEP01')
  if P.returncode != 0:
    ERR = P.stdout + P.stderr
    M = re.search(r'Split (\S+) ', ERR)
    if M and not M.group(1).startswith('auto_'):
      DROP(M.group(1), ERR.strip().splitlines()[-1]); continue
    AM = re.search(r'Split auto_\S+ \S+ \(0x([0-9A-F]+)\.\.0x([0-9A-F]+)\)', ERR)
    if AM:
      TXT = open(SPLITS).read()
      OWN = re.search(r'\n(\S[^\n]*):\n(?:\t[^\n]*\n)*?\t\S+\s+start:0x' + AM.group(2) + r' ', TXT)
      if OWN: DROP(OWN.group(1), ERR.strip().splitlines()[-1]); continue
    SM = re.search(r'Symbol (\S+) \(0x[0-9A-F]+\.\.0x[0-9A-F]+\) overlaps with symbol (\S+)', ERR)
    if SM:
      print(RUN('python3', os.path.join(T, 'fix_overlaps.py'), SYMS).stdout.strip())
      # still overlapping two named symbols: drop the newer added one
      # still overlapping two named symbols: demote the second one to an auto name instead of deleting it
      LINES = open(SYMS).read().split('\n')
      for K, X in enumerate(LINES):
        if X.startswith(SM.group(2) + ' = '):
          AM2 = re.match(r'^\S+ = \S+:0x([0-9A-Fa-f]+);', X)
          LINES[K] = 'lbl_' + AM2.group(1).upper() + X[len(SM.group(2)):]
      open(SYMS, 'w').write('\n'.join(LINES)); print('demoted symbol', SM.group(2)); continue
    print(ERR[-1500:]); sys.exit(1)
  RUN('python3', 'configure.py')
  P = RUN('ninja', 'build/GFEP01/main.dol')
  OUT = P.stdout + P.stderr
  if P.returncode != 0:
    # map link errors to units
    BAD = None
    M = re.search(r"multiply-defined: '([^']+)' in (\S+)\.o\n#\s+Previously defined in (\S+)\.o", OUT)
    if M:
      OBJ = M.group(2) if not M.group(2).startswith('auto_') else M.group(3)
      CANDS = [E['name'] for E in json.load(open(LIBS)) if os.path.splitext(os.path.basename(E['name']))[0] == OBJ]
      if CANDS: BAD = (CANDS[0], 'multiply-defined ' + M.group(1))
    if not BAD:
      M = re.search(r"undefined: '([^']+)'\n#\s+Referenced from '[^']+' in (\S+)\.o", OUT)
      if M:
        OBJ = M.group(2)
        CANDS = [E['name'] for E in json.load(open(LIBS)) if os.path.splitext(os.path.basename(E['name']))[0] == OBJ]
        if CANDS: BAD = (CANDS[0], 'undefined ' + M.group(1))
        else:
          # an asm unit needs a symbol a compiled unit no longer exports under that name
          SYM = M.group(1)
          OWNER = None
          for E in json.load(open(LIBS)):
            O = os.path.join('build/GFEP01/src', os.path.splitext(E['name'])[0] + '.o')
            if os.path.exists(O) and RUN('grep', '-c', SYM, O).stdout.strip() not in ('', '0'):
              OWNER = E['name']; break
          if OWNER: BAD = (OWNER, 'asm needs ' + SYM)
    if not BAD:
      M = re.search(r"FAILED: \S*build/GFEP01/src/(\S+)\.o", OUT)
      if M:
        CANDS = [E['name'] for E in json.load(open(LIBS)) if os.path.splitext(E['name'])[0] == M.group(1)]
        if CANDS: BAD = (CANDS[0], 'compile error')
    if BAD:
      DROP(*BAD); continue
    print(OUT[-2500:]); sys.exit(1)
  P = RUN('ninja', 'build/GFEP01/ok')
  if P.returncode == 0: break
  # hash mismatch: attribute differing words to units and drop them
  sys.path.insert(0, T)
  from elfdol import Dol, read_splits
  A_, B_ = Dol('build/GFEP01/main.dol'), Dol('orig/GFEP01/sys/main.dol')
  UN = read_splits(SPLITS)
  BADU = set(); FIRST = None
  for i in range(18):
    if not B_.SIZES[i]: continue
    X = A_.D[A_.OFFS[i]:A_.OFFS[i] + A_.SIZES[i]]; Y = B_.D[B_.OFFS[i]:B_.OFFS[i] + B_.SIZES[i]]
    for j in range(0, min(len(X), len(Y)), 4):
      if X[j:j + 4] != Y[j:j + 4]:
        AD = B_.ADDRS[i] + j
        for N, R in UN.items():
          if any(s <= AD < e for s, e in R.values()):
            BADU.add(N)
            if N in set(E['name'] for E in json.load(open(LIBS))) and (FIRST is None or AD < FIRST[0]): FIRST = (AD, N)
  NAMES = set(E['name'] for E in json.load(open(LIBS)))
  BADU &= NAMES
  if FIRST is None:
    print('hash mismatch not attributable to a unit'); sys.exit(1)
  # one bad unit shifts everything after it, so drop only the earliest
  DROP(FIRST[1], 'bytes differ after link at ' + hex(FIRST[0]))
# final check
P = RUN('ninja')
OUT = P.stdout + P.stderr
print('\n'.join(L for L in OUT.split('\n') if ': OK' in L or 'FAILED' in L or 'Code:' in L))
