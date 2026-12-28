# names of c++ static-initialiser functions listed in .ctors (they must stay with their tu)
import os, re, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), 'libsync'))
from elfdol import Dol
def ctor_names(SYMBOLS_PATH='config/GFEP01/symbols.txt'):
  NAMES = {}
  with open(SYMBOLS_PATH) as INPUT:
    for LINE in INPUT:
      MATCH = re.match(r'^(\S+) = \.text:0x([0-9A-Fa-f]+);.*\btype:function\b', LINE)
      if MATCH:
        NAMES.setdefault(int(MATCH[2], 16), set()).add(MATCH[1])
  D = Dol('orig/GFEP01/sys/main.dol')
  OUT = set()
  for i in range(256):
    W = D.word(0x802707E0 + 4 * i)
    if not W: break
    CANDIDATES = NAMES.get(W, set())
    if len(CANDIDATES) > 1:
      raise ValueError('ambiguous constructor symbol at %#x' % W)
    OUT.add(next(iter(CANDIDATES)) if CANDIDATES else 'fn_%08X' % W)
  return OUT
