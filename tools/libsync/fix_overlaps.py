# shrink auto-named symbols in symbols.txt that overlap the start of another symbol
import sys, re
sys.path.insert(0, __import__('os').path.dirname(__file__))
from elfdol import RE_SYMLINE
PATH = sys.argv[1]
LINES = open(PATH).read().rstrip('\n').split('\n')
ENTRIES = []
for i, L in enumerate(LINES):
  M = RE_SYMLINE.match(L)
  if not M: continue
  SZ = re.search(r'size:0x([0-9A-Fa-f]+)', L)
  ENTRIES.append((M.group(2), int(M.group(3), 16), int(SZ.group(1), 16) if SZ else 0, i, M.group(1)))
STARTS = {}
for SEC, A, SZ, i, N in ENTRIES:
  STARTS.setdefault(SEC, set()).add(A)
FIXED = 0
for SEC, A, SZ, i, N in ENTRIES:
  if not SZ or not N.startswith(('lbl_', 'fn_', 'jumptable_', 'gap_')): continue
  INSIDE = [S for S in STARTS[SEC] if A < S < A + SZ]
  if INSIDE:
    NEW = min(INSIDE) - A
    LINES[i] = re.sub(r'size:0x[0-9A-Fa-f]+', 'size:0x%X' % NEW, LINES[i]); FIXED += 1
# drop auto symbols that start inside a named (non-auto) symbol
NAMED = [(SEC, A, A + SZ) for SEC, A, SZ, i, N in ENTRIES if SZ and not N.startswith(('lbl_', 'fn_', 'jumptable_', 'gap_'))]
DROP = set()
for SEC, A, SZ, i, N in ENTRIES:
  if N.startswith(('lbl_', 'jumptable_', 'gap_')) and any(S2 == SEC and B < A < E for S2, B, E in NAMED):
    DROP.add(i)
LINES = [L for i, L in enumerate(LINES) if i not in DROP]
open(PATH, 'w').write('\n'.join(LINES) + '\n')
print('shrunk', FIXED, 'dropped', len(DROP))
