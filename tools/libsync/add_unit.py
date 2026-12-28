# add one reference unit to splits.txt and libs.json (NonMatching unless --matching), then sync names
# usage (from repo root): add_unit.py <autosplit.json> <ref_libs.json> <refobjroot> <unit name> [--matching]
import sys, os, re, json, bisect, subprocess
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from elfdol import RE_SYMLINE

AUTO, REF, REFOBJ, UNIT = sys.argv[1:5]
MATCHING = '--matching' in sys.argv
HERE = os.path.dirname(os.path.abspath(__file__))
CFG = 'config/GFEP01'

R = next((X for X in json.load(open(REF)) if X['name'] == UNIT), None)
if R is None: sys.exit('unit not in reference list: ' + UNIT)
KEY = os.path.splitext(os.path.join(R['src_dir'], R['name']))[0] + '.o'
A = next((X for X in json.load(open(AUTO)) if X['obj'] == KEY), None)
if A is None or '.text' not in A['sections']: sys.exit('no autosplit placement for ' + KEY)

# symbol extents for snapping range ends
EXT = []
for L in open(CFG + '/symbols.txt'):
  M = RE_SYMLINE.match(L.rstrip('\n'))
  SZ = re.search(r'size:0x([0-9A-Fa-f]+)', L)
  if M and SZ:
    S = int(M.group(3), 16); EXT.append((S, S + int(SZ.group(1), 16)))
STARTS = sorted(set(S for S, _ in EXT))
def SNAP(E):
  for S, X in EXT:
    if S < E < X: E = X
  K = bisect.bisect_left(STARTS, E)
  if K < len(STARTS) and STARTS[K] - E < 16: E = STARTS[K]
  return (E + 3) & ~3

LINES = [UNIT + ':']
for SEC in ['.init', '.text', '.ctors', '.dtors', '.rodata', '.data', '.bss', '.sdata', '.sbss', '.sdata2', '.sbss2']:
  if SEC in A['sections']:
    S, E = A['sections'][SEC]
    if E > S: LINES.append('\t%-11s start:0x%08X end:0x%08X' % (SEC, S, SNAP(E)))
open(CFG + '/splits.txt', 'a').write('\n' + '\n'.join(LINES) + '\n')

SOURCE = R['name']
if not os.path.exists(os.path.join(R['src_dir'], SOURCE)) and '/' in SOURCE:
  SOURCE = SOURCE.split('/', 1)[1]
ENTRY = dict(lib=R['lib'], name=UNIT, source=SOURCE, src_dir=R['src_dir'], mw_version=R['mw_version'],
             cflags=R['cflags'], matching=MATCHING, ref_src_dir=R['src_dir'], ref_name=R['name'])
L = [X for X in json.load(open(CFG + '/libs.json')) if X['name'] != UNIT] + [ENTRY]
json.dump(L, open(CFG + '/libs.json', 'w'), indent=1)
ONE = os.path.join('build', 'add_unit_one.json')
os.makedirs('build', exist_ok=True)
json.dump([ENTRY], open(ONE, 'w'))
print(subprocess.run(['python3', os.path.join(HERE, 'namesync.py'), 'orig/GFEP01/sys/main.dol', CFG + '/symbols.txt', CFG + '/splits.txt', ONE, REFOBJ], capture_output=True, text=True).stdout.strip())
print(subprocess.run(['python3', os.path.join(HERE, 'fix_overlaps.py'), CFG + '/symbols.txt'], capture_output=True, text=True).stdout.strip())
print('\n'.join(LINES))
