#!/usr/bin/env python3
# where the game units are. their sources lie in folders by subject under src/game, and a file name says what the unit does,
# not where it is: the addresses are in config/GFEP01/splits.txt. every tool that walks the units or looks one up goes through here
import bisect, functools, os, re

GAME = 'src/game'
SPLITS = 'config/GFEP01/splits.txt'
SYMBOLS = 'config/GFEP01/symbols.txt'
NAMES = 'docs/unit-names.tsv'
HEADERS = 'include/game'
HEADER_NAMES = 'docs/header-names.tsv'

@functools.lru_cache(None)
def spans(ROOT='.'):
  # source -> (start, end) of its code, in the order of the binary
  OUT = {}; UNIT = None
  if not os.path.exists(os.path.join(ROOT, SPLITS)): return OUT
  with open(os.path.join(ROOT, SPLITS)) as F:
    for L in F:
      if L[:1] not in ' \t\n' and L.rstrip().endswith(':'): UNIT = L.rstrip()[:-1]
      elif UNIT and UNIT.startswith('game/') and (M := re.match(r'\s+\.text\s+start:0x(\w+) end:0x(\w+)', L)):
        OUT['src/' + UNIT] = (int(M[1], 16), int(M[2], 16))
  return dict(sorted(OUT.items(), key=lambda E: E[1]))

@functools.lru_cache(None)
def functions(ROOT='.'):
  # sorted (address, name) of every function
  if not os.path.exists(os.path.join(ROOT, SYMBOLS)): return []
  with open(os.path.join(ROOT, SYMBOLS)) as F:
    return sorted((int(M[2], 16), M[1]) for M in re.finditer(r'(?m)^(\S+) = \.\w+:0x([0-9A-Fa-f]+); // type:function', F.read()))

def functions_of(PATH, ROOT='.'):
  # the names of a unit's functions in address order
  START, END = spans(ROOT).get(PATH, (0, 0)); FNS = functions(ROOT)
  return [N for _, N in FNS[bisect.bisect_left(FNS, (START, '')):bisect.bisect_left(FNS, (END, ''))]]

def is_merged(PATH, ROOT='.'):
  # a unit of several functions. a source without addresses is one when tools/tu_units.py has named it
  if PATH not in spans(ROOT): return os.path.basename(PATH).startswith('tu_')
  return len(functions_of(PATH, ROOT)) > 1

def unit_at(ADDRESS, ROOT='.'):
  # the source with the code at an address, None for library code and data
  UNITS = list(spans(ROOT).items()); K = bisect.bisect_right([S for _, (S, _) in UNITS], ADDRESS) - 1
  return UNITS[K][0] if K >= 0 and ADDRESS < UNITS[K][1][1] else None

def folder_at(ADDRESS, ROOT='.'):
  # the folder a new unit goes to: that of the unit before it in the binary
  UNITS = list(spans(ROOT).items()); K = bisect.bisect_right([S for _, (S, _) in UNITS], ADDRESS) - 1
  return os.path.dirname(UNITS[max(K, 0)][0]) if UNITS else GAME

def game_sources(*SUFFIXES, ROOT='.'):
  # the files under src/game with one of these suffixes (default .c), as paths from ROOT: the units in the order of the
  # binary, then what has no code there by name. neither names nor folders change the order
  SUFFIXES = SUFFIXES or ('.c',); FOUND = []
  for DIR, _, FILES in os.walk(os.path.join(ROOT, GAME)):
    FOUND += [os.path.relpath(os.path.join(DIR, F), ROOT).replace(os.sep, '/') for F in FILES if F.endswith(SUFFIXES)]
  AT = spans(ROOT)
  return sorted(FOUND, key=lambda P: (P not in AT, AT.get(P, (0, 0)), P))

@functools.lru_cache(None)
def old_names(ROOT='.'):
  # base name a unit had before the folders -> its source now
  PATH = os.path.join(ROOT, NAMES)
  if not os.path.exists(PATH): return {}
  with open(PATH) as F:
    ROWS = [L.rstrip('\n').split('\t') for L in F if not L.startswith('#')]
  return {os.path.splitext(os.path.basename(R[0]))[0]: 'src/' + R[1] for R in ROWS if len(R) > 1}

def find_unit(NAME, ROOT='.'):
  # the source for a path, a file name with or without its suffix, a name from before the folders, an address or a function.
  # None when nothing goes by that name
  STEM = re.sub(r'\.(c|o|s|inc|json)$', '', os.path.basename(NAME))
  SOURCES = game_sources('.c', '.inc', ROOT=ROOT)
  for P in SOURCES:
    if P == NAME or os.path.splitext(os.path.basename(P))[0] == STEM: return P
  if STEM in old_names(ROOT): return old_names(ROOT)[STEM]
  for A, N in functions(ROOT):
    if N == STEM: return unit_at(A, ROOT)
  if M := re.fullmatch(r'(?:0x|(?:fn|tu)_)?(80[0-9A-Fa-f]{6})', STEM): return unit_at(int(M[1], 16), ROOT)
  return None

def game_headers(PROTO=False, ROOT='.'):
  # the headers of include/game with its folders, as paths from ROOT and in the order of their names, which are there once.
  # those of include/game/proto, one for each unit's prototypes, only when asked for
  FOUND = []
  for DIR, DIRS, FILES in os.walk(os.path.join(ROOT, HEADERS)):
    if not PROTO and 'proto' in DIRS: DIRS.remove('proto')
    FOUND += [os.path.relpath(os.path.join(DIR, F), ROOT).replace(os.sep, '/') for F in FILES if F.endswith('.h')]
  return sorted(FOUND, key=lambda P: (os.path.basename(P), P))

def find_header(NAME, ROOT='.'):
  # the header for a path or a file name, one from before the folders, too. None when nothing goes by that name
  BASE = os.path.basename(NAME); FOUND = game_headers(True, ROOT)
  for P in FOUND:
    if P == NAME or P == 'include/' + NAME: return P
  if os.path.dirname(NAME) in ('', 'proto', 'game/proto', 'include/game/proto'):
    for P in FOUND:
      if os.path.basename(P) == BASE: return P
  if os.path.exists(os.path.join(ROOT, HEADER_NAMES)):
    with open(os.path.join(ROOT, HEADER_NAMES)) as F:
      ROWS = [L.rstrip('\n').split('\t') for L in F if not L.startswith('#')]
    for R in ROWS:
      if len(R) > 1 and (NAME in (R[0], 'include/' + R[0]) or (NAME == BASE and os.path.basename(R[0]) == BASE)): return 'include/' + R[1]
  return None
