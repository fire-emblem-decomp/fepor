#!/usr/bin/env python3
# prints the source of a game unit by the name it had before the folders, an address or a function, and a header by its old name
# usage: tools/unit_name.py NAME ...       tu_80006C58.c, tu_80006C58, 80006C58, 0x80006C60 or Gfx2DSetNumber
#        tools/unit_name.py NAME.h ...     g8033BD00_slot.h, or game/map_battle.h where proto/ has a header of that name, too
# a name that is a best guess (docs/guessed-names.tsv) gets a line about it on stderr
#        tools/unit_name.py --stem NAME .. the path without src/game/ and .c, for scripts that build it themselves
#        tools/unit_name.py --list         every unit with the addresses of its code, in the order of the binary
import os, re, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from unit_paths import find_header, find_unit, functions_of, game_sources, spans

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ARGS = sys.argv[1:]
if not ARGS or ARGS[0] in ('-h', '--help'): sys.exit('usage: unit_name.py [--stem] NAME ... | --list')
if ARGS[0] == '--list':
  for P in game_sources(ROOT=ROOT): print('%08X %08X %s' % (*spans(ROOT).get(P, (0, 0)), P))
  sys.exit()
def guess(NAME, PATH):
  # (name, confidence) when the function asked for, or the only one of the file, has a name out of docs/guessed-names.tsv
  WORD = re.sub(r'\.\w+$', '', os.path.basename(NAME))
  A = re.fullmatch(r'(?:0x|(?:fn|tu)_)?(80[0-9A-Fa-f]{6})', WORD); FNS = functions_of(PATH, ROOT)
  TABLE = os.path.join(ROOT, 'docs/guessed-names.tsv')
  for L in open(TABLE) if os.path.isfile(TABLE) else ():
    R = L.rstrip('\n').split('\t')
    if not L.startswith('#') and (R[1] == WORD or (A and int(A[1], 16) == int(R[0], 16)) or (len(FNS) == 1 and FNS[0] == R[1])): return R[1], R[2]

STEM = ARGS[0] == '--stem'; BAD = 0
for NAME in ARGS[STEM:]:
  if NAME.endswith('.h'): PATH = find_header(NAME, ROOT)
  else: PATH = find_unit(NAME, ROOT)
  if PATH is None: print('%s: no game unit or header goes by that name' % NAME, file=sys.stderr); BAD = 1
  elif NAME.endswith('.h'): print(PATH)
  else:
    print(PATH[len('src/game/'):].rsplit('.', 1)[0] if STEM else PATH)
    if not STEM and (G := guess(NAME, PATH)): print('%s is a best guess, confidence %s' % G, file=sys.stderr)
sys.exit(BAD)
