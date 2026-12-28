# add candidate library units one at a time on top of the current (matching) state
# keeps a unit only if the build still produces a byte-identical main.dol
# usage (from repo root): try_add.py <autosplit.json> <ref_libs.json> <refobjroot> [unit-substring ...]
import sys, os, re, json, shutil, subprocess, tempfile

AUTO, REF, REFOBJ = sys.argv[1:4]
FILTERS = sys.argv[4:]
HERE = os.path.dirname(os.path.abspath(__file__))
CFG = 'config/GFEP01'
FILES = ['symbols.txt', 'splits.txt', 'libs.json']
ENV = dict(os.environ, PATH=os.path.expanduser('~/.local/bin') + ':' + os.environ['PATH'])

def RUN(*A):
  return subprocess.run(list(A), capture_output=True, text=True, env=ENV)

def SNAPSHOT():
  D = tempfile.mkdtemp(prefix='tryadd_')
  for F in FILES:
    if os.path.exists(os.path.join(CFG, F)): shutil.copy(os.path.join(CFG, F), D)
  return D

def RESTORE(D):
  for F in FILES:
    if os.path.exists(os.path.join(D, F)): shutil.copy(os.path.join(D, F), os.path.join(CFG, F))

def BUILD_OK():
  RUN('build/tools/dtk', 'dol', 'split', CFG + '/config.yml', 'build/GFEP01')
  P = RUN('python3', 'configure.py')
  if P.returncode: return False, P.stderr[-300:]
  P = RUN('ninja', 'build/GFEP01/ok')
  OUT = P.stdout + P.stderr
  if P.returncode == 0: return True, ''
  M = re.findall(r"(undefined: '[^']+'|multiply-defined: '[^']+'|main\.dol: FAILED|Caused by:\n\s+[^\n]+|Error: [^\n]+)", OUT)
  return False, '; '.join(M[:3]) or OUT[-300:]

# candidate entries via gen_libs on a scratch copy
TMP = tempfile.mkdtemp(prefix='tryadd_gen_')
shutil.copy(os.path.join(CFG, 'splits.txt'), os.path.join(TMP, 'splits.txt'))
RUN('python3', '-I', os.path.join(HERE, 'gen_libs.py'), AUTO, REF, os.path.join(TMP, 'splits.txt'), os.path.join(TMP, 'libs.json'), os.path.join(CFG, 'symbols.txt'))
CANDS = json.load(open(os.path.join(TMP, 'libs.json'))) if os.path.exists(os.path.join(TMP, 'libs.json')) else []
TXT = open(os.path.join(TMP, 'splits.txt')).read()
REFS = json.load(open(REF))
KEPT = 0
for E in CANDS:
  if FILTERS and not any(F in E['name'] for F in FILTERS): continue
  M = re.search(r'\n' + re.escape(E['name']) + r':\n((?:\t[^\n]*\n?)*)', TXT)
  if not M: continue
  for R in REFS:
    if R['name'] == E['name']: E['ref_src_dir'], E['ref_name'] = R['src_dir'], R['name']
  SNAP = SNAPSHOT()
  with open(os.path.join(CFG, 'splits.txt'), 'a') as F:
    F.write('\n' + E['name'] + ':\n' + M.group(1).rstrip('\n') + '\n')
  L = json.load(open(os.path.join(CFG, 'libs.json'))); L.append(E)
  json.dump(L, open(os.path.join(CFG, 'libs.json'), 'w'), indent=1)
  # sync names for this unit only
  ONE = os.path.join(SNAP, 'one.json'); json.dump([E], open(ONE, 'w'))
  RUN('python3', os.path.join(HERE, 'namesync.py'), 'orig/GFEP01/sys/main.dol', CFG + '/symbols.txt', CFG + '/splits.txt', ONE, REFOBJ)
  RUN('python3', os.path.join(HERE, 'fix_overlaps.py'), CFG + '/symbols.txt')
  OK, WHY = BUILD_OK()
  if OK:
    KEPT += 1; print('kept', E['name']); sys.stdout.flush()
  else:
    RESTORE(SNAP); print('rejected', E['name'], '-', WHY[:200]); sys.stdout.flush()
  shutil.rmtree(SNAP, ignore_errors=True)
OK, WHY = BUILD_OK()
print('kept', KEPT, '| final build', 'OK' if OK else 'BROKEN ' + WHY)
